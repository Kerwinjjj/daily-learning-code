#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

/*
 * 最基础的阻塞式 TCP Echo Server。
 * 该示例一次处理一个客户端，用来理解 socket 的基本生命周期。
 */
int main(void)
{
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    int reuse = 1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    if (listen(listen_fd, 16) == -1) {
        perror("listen");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    printf("TCP server listening on port %d\n", SERVER_PORT);

    while (1) {
        int client_fd = accept(listen_fd, NULL, NULL);
        if (client_fd == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("accept");
            break;
        }

        char buffer[BUFFER_SIZE];
        ssize_t count;
        while ((count = read(client_fd, buffer, sizeof(buffer))) > 0) {
            /* Echo 的含义是把客户端数据原样发回去。 */
            ssize_t sent = 0;
            while (sent < count) {
                ssize_t n = write(client_fd, buffer + sent, (size_t)(count - sent));
                if (n == -1) {
                    perror("write");
                    break;
                }
                sent += n;
            }
        }

        close(client_fd);
    }

    close(listen_fd);
    return EXIT_SUCCESS;
}
