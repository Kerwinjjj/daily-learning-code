/*
 * nonblock_stdin.c —— 用 fcntl 把 stdin 改成非阻塞，观察 read 的三种返回
 *
 * 编译：gcc -g -Wall -O0 nonblock_stdin.c -o nonblock_stdin
 *
 * 对照实验：
 *   ./nonblock_stdin < /dev/null                 -> read 返回 0（EOF）
 *   (sleep 4; echo hi) | ./nonblock_stdin        -> -1, errno = EAGAIN
 *   sleep 4 | ./阻塞版本                          -> 一直挂着，被 timeout 杀死(124)
 */

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

static int set_nonblock(int fd)
{
    int flags = fcntl(fd, F_GETFL);      /* 先取，别覆盖原有标志 */
    if (flags < 0) {
        return -1;
    }
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

int main(void)
{
    char buf[128];

    if (set_nonblock(STDIN_FILENO) < 0) {
        perror("fcntl");
        return 1;
    }

    printf("stdin 已设为非阻塞，每 0.5 秒试读一次\n");

    for (int i = 0; i < 6; i++) {
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n > 0) {
            printf("[%d] 读到 %zd 字节: %.*s", i, n, (int)n, buf);
        } else if (n == 0) {
            printf("[%d] read 返回 0（EOF）\n", i);
        } else {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                printf("[%d] 没有数据可读，read 返回 -1, errno=EAGAIN，立刻返回\n", i);
            } else if (errno == EINTR) {
                printf("[%d] 被信号打断 EINTR\n", i);
            } else {
                printf("[%d] read 出错: %s\n", i, strerror(errno));
            }
        }
        usleep(500 * 1000);
    }

    printf("结束\n");
    return 0;
}
