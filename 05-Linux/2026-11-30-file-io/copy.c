/*
 * copy.c —— open/read/write 实现文件拷贝（处理短读、短写、EINTR）
 *
 * 编译：gcc -g -Wall -O0 copy.c -o copy
 * 运行：./copy src.bin dst.bin
 * 跟踪：strace -e trace=openat,read,write ./copy src.bin dst.bin
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s <src> <dst>\n", argv[0]);
        return 1;
    }

    int fd_in = open(argv[1], O_RDONLY);
    if (fd_in < 0) {
        fprintf(stderr, "open %s: %s\n", argv[1], strerror(errno));
        return 1;
    }

    int fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out < 0) {
        fprintf(stderr, "open %s: %s\n", argv[2], strerror(errno));
        close(fd_in);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t n_read;

    while (1) {
        n_read = read(fd_in, buf, BUF_SIZE);
        if (n_read < 0) {
            if (errno == EINTR) {
                continue;          /* 被信号打断，重试 */
            }
            perror("read");
            break;
        }
        if (n_read == 0) {
            break;                 /* EOF */
        }

        ssize_t written = 0;
        while (written < n_read) {
            ssize_t n = write(fd_out, buf + written, (size_t)(n_read - written));
            if (n < 0) {
                if (errno == EINTR) {
                    continue;      /* 短写 / 被打断，继续补齐 */
                }
                perror("write");
                close(fd_in);
                close(fd_out);
                return 1;
            }
            written += n;
        }
    }

    close(fd_in);
    close(fd_out);
    return 0;
}
