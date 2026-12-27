#define _GNU_SOURCE

#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_EVENTS 64
#define BUFFER_SIZE 1024

static int set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

static void close_client(int epoll_fd, int client_fd)
{
    /* 关闭客户端前先从 epoll 监控集合中删除。 */
    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client_fd, NULL);
    close(client_fd);
}

/*
 * epoll ET Echo Server
 *
 * ET 是边沿触发。事件到来后必须循环 read，直到返回 EAGAIN。
 * 如果只读取一次，缓冲区里剩余的数据可能不会再次触发事件。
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

    if (set_nonblocking(listen_fd) == -1) {
        perror("set_nonblocking");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    if (listen(listen_fd, 128) == -1) {
        perror("listen");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    int epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) {
        perror("epoll_create1");
        close(listen_fd);
        return EXIT_FAILURE;
    }

    struct epoll_event event = {0};
    event.events = EPOLLIN | EPOLLET;
    event.data.fd = listen_fd;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listen_fd, &event) == -1) {
        perror("epoll_ctl listen");
        close(epoll_fd);
        close(listen_fd);
        return EXIT_FAILURE;
    }

    struct epoll_event events[MAX_EVENTS];
    printf("epoll server listening on port %d\n", SERVER_PORT);

    while (1) {
        int ready = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        if (ready == -1) {
            if (errno == EINTR) {
                continue;
            }
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < ready; ++i) {
            int current_fd = events[i].data.fd;

            if (current_fd == listen_fd) {
                /* ET 模式下持续 accept，直到返回 EAGAIN。 */
                while (1) {
                    int client_fd = accept(listen_fd, NULL, NULL);
                    if (client_fd == -1) {
                        if (errno == EAGAIN || errno == EWOULDBLOCK) {
                            break;
                        }
                        perror("accept");
                        break;
                    }

                    if (set_nonblocking(client_fd) == -1) {
                        close(client_fd);
                        continue;
                    }

                    struct epoll_event client_event = {0};
                    client_event.events = EPOLLIN | EPOLLET;
                    client_event.data.fd = client_fd;
                    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_fd, &client_event);
                    printf("client connected, fd=%d\n", client_fd);
                }
                continue;
            }

            if (events[i].events & (EPOLLERR | EPOLLHUP)) {
                close_client(epoll_fd, current_fd);
                continue;
            }

            if (events[i].events & EPOLLIN) {
                while (1) {
                    char buffer[BUFFER_SIZE];
                    ssize_t count = read(current_fd, buffer, sizeof(buffer));

                    if (count > 0) {
                        ssize_t sent = 0;
                        while (sent < count) {
                            ssize_t n = write(current_fd, buffer + sent,
                                              (size_t)(count - sent));
                            if (n == -1) {
                                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                                    /* 正式项目应保存剩余数据并监听 EPOLLOUT。 */
                                    break;
                                }
                                close_client(epoll_fd, current_fd);
                                break;
                            }
                            sent += n;
                        }
                        continue;
                    }

                    if (count == 0) {
                        close_client(epoll_fd, current_fd);
                        break;
                    }

                    if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        break;
                    }

                    close_client(epoll_fd, current_fd);
                    break;
                }
            }
        }
    }

    close(epoll_fd);
    close(listen_fd);
    return EXIT_SUCCESS;
}
