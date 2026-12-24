#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "143.244.212.63"
#define SERVER_PORT 80
#define BUFFER_SIZE 8192

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_received;

    // Step 1: Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("Error: Cannot create socket");
        exit(1);
    }

    // Step 2: Set up server address
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Error: Invalid IP address");
        close(sock);
        exit(1);
    }

    // Step 3: Connect to server
    printf("Connecting to %s:%d...\n", SERVER_IP, SERVER_PORT);
    fflush(stdout);

    if (connect(sock,
                (struct sockaddr *)&server_addr,
                sizeof(server_addr)) < 0) {
        perror("Error: Cannot connect to server");
        close(sock);
        exit(1);
    }

    printf("Connected to mozz.us\n");

    // Step 4: Send HTTP request
    const char *request =
        "GET / HTTP/1.1\r\n"
        "Host: mozz.us\r\n"
        "Connection: close\r\n"
        "\r\n";

    if (write(sock, request, strlen(request)) < 0) {
        perror("Error: Cannot write to socket");
        close(sock);
        exit(1);
    }

    printf("HTTP request sent\n\n");

    // Step 5: Receive response
    while ((bytes_received =
            read(sock, buffer, BUFFER_SIZE - 1)) > 0) {

        buffer[bytes_received] = '\0';
        printf("%s", buffer);
    }

    if (bytes_received < 0) {
        perror("Error: Cannot read from socket");
    }

    // Step 6: Close socket
    close(sock);

    return 0;
}
