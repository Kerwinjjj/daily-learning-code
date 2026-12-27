#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8081
#define BUFFER_SIZE 1024

int main(void)
{
    int sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    char buffer[BUFFER_SIZE];
    printf("type a UDP message, Ctrl+D to exit.\n");

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t length = strlen(buffer);

        if (sendto(sock_fd, buffer, length, 0,
                   (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("sendto");
            break;
        }

        ssize_t count = recvfrom(sock_fd, buffer, sizeof(buffer) - 1, 0, NULL, NULL);
        if (count == -1) {
            perror("recvfrom");
            break;
        }

        buffer[count] = '\0';
        printf("server reply: %s", buffer);
    }

    close(sock_fd);
    return EXIT_SUCCESS;
}
