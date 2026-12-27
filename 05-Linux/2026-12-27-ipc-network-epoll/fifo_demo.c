#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define FIFO_PATH "/tmp/linux_learning_fifo"

/*
 * FIFO 是有名字的管道。
 * 它会在文件系统中出现，因此没有亲缘关系的进程也能通过同一路径通信。
 */
int main(void)
{
    unlink(FIFO_PATH);

    if (mkfifo(FIFO_PATH, 0666) == -1) {
        perror("mkfifo");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        unlink(FIFO_PATH);
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /* 读取端 open 会等待写入端打开 FIFO。 */
        int fd = open(FIFO_PATH, O_RDONLY);
        if (fd == -1) {
            perror("child open fifo");
            return EXIT_FAILURE;
        }

        char buffer[128] = {0};
        ssize_t count = read(fd, buffer, sizeof(buffer) - 1);
        if (count == -1) {
            perror("child read fifo");
            close(fd);
            return EXIT_FAILURE;
        }

        buffer[count] = '\0';
        printf("fifo received: %s\n", buffer);
        close(fd);
        return EXIT_SUCCESS;
    }

    int fd = open(FIFO_PATH, O_WRONLY);
    if (fd == -1) {
        perror("parent open fifo");
        waitpid(pid, NULL, 0);
        unlink(FIFO_PATH);
        return EXIT_FAILURE;
    }

    const char *message = "hello through FIFO";
    if (write(fd, message, strlen(message)) == -1) {
        perror("parent write fifo");
        close(fd);
        waitpid(pid, NULL, 0);
        unlink(FIFO_PATH);
        return EXIT_FAILURE;
    }

    close(fd);
    waitpid(pid, NULL, 0);
    unlink(FIFO_PATH);
    return EXIT_SUCCESS;
}
