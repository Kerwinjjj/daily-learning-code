#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

/*
 * 匿名管道示例
 *
 * 管道本质上是内核中的一块缓冲区。
 * pipe_fd[0] 是读端，pipe_fd[1] 是写端。
 * fork 之后，父子进程都会继承这两个文件描述符。
 */
int main(void)
{
    int pipe_fd[2];

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /* 子进程只负责读取，所以关闭写端。 */
        close(pipe_fd[1]);

        char buffer[128] = {0};
        ssize_t count = read(pipe_fd[0], buffer, sizeof(buffer) - 1);
        if (count == -1) {
            perror("child read");
            close(pipe_fd[0]);
            return EXIT_FAILURE;
        }

        buffer[count] = '\0';
        printf("child received: %s\n", buffer);
        close(pipe_fd[0]);
        return EXIT_SUCCESS;
    }

    /* 父进程只负责写入，所以关闭读端。 */
    close(pipe_fd[0]);

    const char *message = "hello from parent";
    if (write(pipe_fd[1], message, strlen(message)) == -1) {
        perror("parent write");
        close(pipe_fd[1]);
        waitpid(pid, NULL, 0);
        return EXIT_FAILURE;
    }

    close(pipe_fd[1]);
    waitpid(pid, NULL, 0);
    return EXIT_SUCCESS;
}
