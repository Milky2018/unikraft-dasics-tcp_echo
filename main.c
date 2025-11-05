#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    printf("TCP Echo Server starting...\n");

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        printf("Error: Failed to create socket\n");
        return -1;
    }
    printf("Socket created successfully\n");

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Failed to bind socket\n");
        close(server_fd);
        return -1;
    }
    printf("Socket bound to port %d\n", PORT);

    // Listen for connections
    if (listen(server_fd, 5) < 0) {
        printf("Error: Failed to listen on socket\n");
        close(server_fd);
        return -1;
    }
    printf("Listening for connections on port %d...\n", PORT);

    // Accept and handle connections
    while (1) {
        client_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);

        if (client_fd < 0) {
            printf("Error: Failed to accept connection\n");
            continue;
        }

        unsigned char *ip = (unsigned char *)&client_addr.sin_addr.s_addr;
        printf("Client connected from %d.%d.%d.%d:%d\n",
               ip[0], ip[1], ip[2], ip[3],
               ntohs(client_addr.sin_port));

        // Echo loop for this client
        while ((bytes_read = recv(client_fd, buffer, BUFFER_SIZE - 1, 0)) > 0) {
            buffer[bytes_read] = '\0';
            printf("Received %d bytes: %s", bytes_read, buffer);

            // Echo back to client
            if (send(client_fd, buffer, bytes_read, 0) < 0) {
                printf("Error: Failed to send data\n");
                break;
            }
        }

        printf("Client disconnected\n");
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
