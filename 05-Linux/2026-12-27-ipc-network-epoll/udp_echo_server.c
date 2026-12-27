#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8081
#define BUFFER_SIZE 1024

/*
 * UDP 不需要 listen 和 accept。
 * 每个数据报都携带发送方地址，使用 recvfrom/sendto 收发。
 */
int main(void)
{
    int sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(sock_fd);
        return EXIT_FAILURE;
    }

    printf("UDP server listening on port %d\n", SERVER_PORT);

    while (1) {
        char buffer[BUFFER_SIZE];
        struct sockaddr_in client_addr = {0};
        socklen_t client_len = sizeof(client_addr);

        ssize_t count = recvfrom(sock_fd, buffer, sizeof(buffer), 0,
                                 (struct sockaddr *)&client_addr, &client_len);
        if (count == -1) {
            perror("recvfrom");
            break;
        }

        sendto(sock_fd, buffer, (size_t)count, 0,
               (struct sockaddr *)&client_addr, client_len);
    }

    close(sock_fd);
    return EXIT_SUCCESS;
}
