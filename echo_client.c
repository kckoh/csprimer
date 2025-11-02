#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *server_ip = "127.0.0.1";

    if (argc > 1) {
        server_ip = argv[1];
    }

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("invalid address");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to server. Type messages (Ctrl+D to quit):\n");

    // Read from stdin and send to server
    while (fgets(buffer, BUFFER_SIZE, stdin) != NULL) {
        // Send to server
        if (write(sock_fd, buffer, strlen(buffer)) < 0) {
            perror("write failed");
            break;
        }

        // Read echo response
        ssize_t bytes_read = read(sock_fd, buffer, BUFFER_SIZE - 1);
        if (bytes_read < 0) {
            perror("read failed");
            break;
        }
        if (bytes_read == 0) {
            printf("Server disconnected\n");
            break;
        }

        buffer[bytes_read] = '\0';
        printf("Echo: %s", buffer);
    }

    close(sock_fd);
    return 0;
}
