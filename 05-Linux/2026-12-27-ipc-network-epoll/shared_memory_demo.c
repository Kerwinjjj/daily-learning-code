#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <unistd.h>

#define SHARED_SIZE 128

/*
 * 共享内存允许多个进程直接访问同一块物理内存。
 * 优点是数据交换速度快，缺点是需要额外的同步机制。
 * 本示例只演示基本读写，没有加入信号量。
 */
int main(void)
{
    int shmid = shmget(IPC_PRIVATE, SHARED_SIZE, IPC_CREAT | 0600);
    if (shmid == -1) {
        perror("shmget");
        return EXIT_FAILURE;
    }

    char *shared = shmat(shmid, NULL, 0);
    if (shared == (void *)-1) {
        perror("shmat");
        shmctl(shmid, IPC_RMID, NULL);
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        shmdt(shared);
        shmctl(shmid, IPC_RMID, NULL);
        return EXIT_FAILURE;
    }

    if (pid == 0) {
        /* 子进程读取父进程写入的共享数据。 */
        sleep(1);
        printf("child read shared memory: %s\n", shared);
        shmdt(shared);
        return EXIT_SUCCESS;
    }

    snprintf(shared, SHARED_SIZE, "hello from shared memory");
    waitpid(pid, NULL, 0);

    /* 父进程分离并删除共享内存。 */
    shmdt(shared);
    shmctl(shmid, IPC_RMID, NULL);
    return EXIT_SUCCESS;
}
