#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080
#define BUFFER_SIZE 256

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
    server_addr.sin_family = AF_INET;

    // htons = host-to-network-short
    // converts the port number to network byte order
    server_addr.sin_port = htons(SERVER_PORT);

    // Converts "127.0.0.1" from text form to binary IPv4 form
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Error: Invalid IP address");
        close(sock);
        exit(1);
    }

    // Step 3: Connect to the server
    if (connect(sock, (struct sockaddr*)&server_addr,
                sizeof(server_addr)) < 0) {
        perror("Error: Cannot connect to server");
        close(sock);
        exit(1);
    }

    printf("Connected to server\n");

    // Step 4: Send data
    strcpy(buffer, "Hello Server");

    if (write(sock, buffer, strlen(buffer)) < 0) {
        perror("Error: Cannot write to socket");
        close(sock);
        exit(1);
    }

    printf("Sent: %s\n", buffer);

    // Step 5: Receive response
    bytes_received = read(sock, buffer, BUFFER_SIZE - 1);

    if (bytes_received < 0) {
        perror("Error: Cannot read from socket");
    }
    else if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        printf("Received: %s\n", buffer);
    }

    // Step 6: Close socket
    close(sock);

    return 0;
}
