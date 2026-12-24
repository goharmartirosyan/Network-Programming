#define _DEFAULT_SOURCE
#define _POSIX_C_SOURCE 200809L

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define PORT 23425
#define BACKLOG 5
#define BUFFER_SIZE 512

static volatile sig_atomic_t stopping = 0;
static volatile sig_atomic_t listening_fd = -1;

/* Ctrl+C sends SIGINT. A signal handler should do very little. */
static void on_sigint(int signum)
{
    int saved_errno = errno;
    const char message[] = "\nSIGINT caught\n";
    int fd;

    (void)signum;

    stopping = 1;

    fd = (int)listening_fd;
    listening_fd = -1;

    if (fd >= 0) {
        (void)close(fd);
    }

    (void)write(STDERR_FILENO, message, sizeof(message) - 1);

    errno = saved_errno;
}

/* Collect children that have exited, so they do not remain zombies. */
static void on_sigchld(int signum)
{
    int saved_errno = errno;

    (void)signum;

    while (waitpid(-1, NULL, WNOHANG) > 0) {
    }

    errno = saved_errno;
}

/*
 * Bonus version:
 * Keep reading and replying until the client disconnects.
 */
static void serve_client(int client_fd)
{
    char buffer[BUFFER_SIZE];
    ssize_t n;

    while (1) {
        n = read(client_fd, buffer, sizeof(buffer) - 1);

        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }

            perror("read");
            return;
        }

        if (n == 0) {
            /*
             * read() returning 0 means the client has disconnected.
             */
            return;
        }

        buffer[n] = '\0';

        (void)dprintf(
            client_fd,
            "child %ld received: %s",
            (long)getpid(),
            buffer
        );
    }
}

int main(void)
{
    struct sockaddr_in address;
    int server_fd;
    int client_fd;
    int reuse = 1;
    int result = 0;
    pid_t pid;

    /* Register the function that handles Ctrl+C. */
    if (signal(SIGINT, on_sigint) == SIG_ERR) {
        perror("signal SIGINT");
        return 1;
    }

    /* Reap dead children so they do not become zombies. */
    if (signal(SIGCHLD, on_sigchld) == SIG_ERR) {
        perror("signal SIGCHLD");
        return 1;
    }

    /* Create an IPv4 TCP socket. */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    if (setsockopt(
            server_fd,
            SOL_SOCKET,
            SO_REUSEADDR,
            &reuse,
            sizeof(reuse)
        ) < 0) {
        perror("setsockopt");
        close(server_fd);
        return 1;
    }

    memset(&address, 0, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

    /* Bind the socket to 127.0.0.1:PORT. */
    if (bind(
            server_fd,
            (struct sockaddr *)&address,
            sizeof(address)
        ) < 0) {
        perror("bind");
        close(server_fd);
        return 1;
    }

    /* Start listening for clients. */
    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen");
        close(server_fd);
        return 1;
    }

    printf(
        "parent %ld listening on 127.0.0.1:%d\n",
        (long)getpid(),
        PORT
    );

    fflush(stdout);

    listening_fd = server_fd;

    while (!stopping) {

        /* Wait for a client connection. */
        client_fd = accept(server_fd, NULL, NULL);

        /*
         * SIGINT may have arrived while accept() was waiting.
         */
        if (stopping) {
            if (client_fd >= 0) {
                close(client_fd);
            }

            break;
        }

        if (client_fd < 0) {
            if (errno == EINTR) {
                continue;
            }

            perror("accept");
            result = 1;
            break;
        }

        /* Create one child process for this client. */
        pid = fork();

        if (pid < 0) {
            perror("fork");
            close(client_fd);
            continue;
        }

        if (pid == 0) {
            /*
             * Child process.
             *
             * Ctrl+C should use the normal/default behavior in the child.
             */
            signal(SIGINT, SIG_DFL);

            /*
             * The child handles only its connected client.
             * It does not need the listening socket.
             */
            close(server_fd);

            /*
             * Bonus:
             * serve_client() now continues until the client disconnects.
             */
            serve_client(client_fd);

            close(client_fd);

            _exit(0);
        }

        /*
         * Parent process.
         * The child owns this client connection.
         */
        printf(
            "parent: started child %ld\n",
            (long)pid
        );

        fflush(stdout);

        close(client_fd);
    }

    /*
     * SIGINT normally already closed the listening socket.
     * Close it here if it is still open.
     */
    if (listening_fd >= 0) {
        listening_fd = -1;
        close(server_fd);
    }

    printf(
        "parent: listening socket closed, server exiting\n"
    );

    return result;
}
