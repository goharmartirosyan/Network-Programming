#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <errno.h>
#include <signal.h>

#define PORT 12346
#define MAX_CLIENTS FD_SETSIZE
#define BUFFER_SIZE 1024
#define XOR_KEY 42

static volatile sig_atomic_t stop_requested = 0;
static volatile sig_atomic_t listening_fd = -1;

static void on_sigint(int signum)
{
    int saved_errno = errno;
    (void)signum;

    stop_requested = 1;
    if (listening_fd >= 0) {
        int fd = (int)listening_fd;
        listening_fd = -1;
        close(fd); /* async-signal-safe; may wake select() */
    }

    errno = saved_errno;
}

int main(void)
{
    int listen_fd, new_fd, max_fd, i;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    unsigned char buffer[BUFFER_SIZE];
    int client_sockets[MAX_CLIENTS];
    fd_set read_fds;
    struct sigaction sa;
    int exit_status = EXIT_SUCCESS;

    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = on_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; /* do not restart select() after SIGINT */
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    /* Dragon #1: 0 selects the default protocol (TCP for SOCK_STREAM). */
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }
    listening_fd = listen_fd;

    int reuse = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        perror("setsockopt");
        exit_status = EXIT_FAILURE;
        goto cleanup_listen;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    /* Dragon #2: port must be in network byte order. */
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        if (!stop_requested) perror("bind");
        exit_status = stop_requested ? EXIT_SUCCESS : EXIT_FAILURE;
        goto cleanup_listen;
    }
    if (listen(listen_fd, 5) < 0) {
        if (!stop_requested) perror("listen");
        exit_status = stop_requested ? EXIT_SUCCESS : EXIT_FAILURE;
        goto cleanup_listen;
    }

    for (i = 0; i < MAX_CLIENTS; i++)
        client_sockets[i] = -1;

    printf("Server listening on 127.0.0.1:%d\n", PORT);
    fflush(stdout);

    /* Dragon #4: leave the event loop when SIGINT requests shutdown. */
    while (!stop_requested) {
        FD_ZERO(&read_fds);
        /* Handler may have closed listen_fd just before this point. */
        if (stop_requested) break;
        FD_SET(listen_fd, &read_fds);
        max_fd = listen_fd;

        for (i = 0; i < MAX_CLIENTS; i++) {
            int sd = client_sockets[i];
            if (sd >= 0) {
                FD_SET(sd, &read_fds);
                if (sd > max_fd) max_fd = sd;
            }
        }

        int activity = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
        if (activity < 0) {
            /* select() can be interrupted, or see EBADF after close(). */
            if (stop_requested) break;
            if (errno == EINTR) continue;
            perror("select");
            exit_status = EXIT_FAILURE;
            break;
        }
        if (stop_requested) break; /* never inspect failed/stale fd sets */

        if (FD_ISSET(listen_fd, &read_fds)) {
            addr_len = sizeof(client_addr);
            new_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_len);
            if (stop_requested) {
                if (new_fd >= 0) close(new_fd);
                break;
            }
            if (new_fd < 0) {
                if (errno != EINTR) perror("accept");
            } else if (new_fd >= FD_SETSIZE) {
                fprintf(stderr, "Client fd too large for select; rejecting.\n");
                close(new_fd);
            } else {
                for (i = 0; i < MAX_CLIENTS; i++) {
                    if (client_sockets[i] == -1) {
                        client_sockets[i] = new_fd;
                        printf("New connection accepted (fd=%d)\n", new_fd);
                        break;
                    }
                }
                if (i == MAX_CLIENTS) {
                    fprintf(stderr, "Max clients reached; rejecting.\n");
                    close(new_fd);
                }
            }
        }

        if (stop_requested) break;
        for (i = 0; i < MAX_CLIENTS && !stop_requested; i++) {
            int sd = client_sockets[i];
            if (sd < 0 || !FD_ISSET(sd, &read_fds)) continue;

            ssize_t bytes_read = recv(sd, buffer, sizeof(buffer), 0);
            if (bytes_read <= 0) {
                if (bytes_read == 0)
                    printf("Client (fd=%d) disconnected.\n", sd);
                else if (errno != EINTR)
                    perror("recv");
                if (bytes_read == 0 || errno != EINTR) {
                    close(sd);
                    client_sockets[i] = -1;
                }
            } else {
                printf("Encrypted data (fd=%d, %zd bytes): ", sd, bytes_read);
                for (ssize_t j = 0; j < bytes_read; j++)
                    printf("%02X ", buffer[j]);
                putchar('\n');

                /* Dragon #3: decrypt exactly the bytes received. */
                for (ssize_t j = 0; j < bytes_read; j++)
                    buffer[j] ^= XOR_KEY;
                printf("Decrypted data (fd=%d, %zd bytes): ", sd, bytes_read);
                fwrite(buffer, 1, (size_t)bytes_read, stdout);
                putchar('\n');
                fflush(stdout);
            }
        }
    }

    for (i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] >= 0) {
            close(client_sockets[i]);
            client_sockets[i] = -1;
        }
    }

cleanup_listen:
    /* Do not close twice: the handler sets listening_fd to -1 first. */
    if (listening_fd >= 0) {
        int fd = (int)listening_fd;
        listening_fd = -1;
        close(fd);
    }
    if (stop_requested)
        puts("Server: SIGINT caught; sockets closed, exiting");
    return exit_status;
}
