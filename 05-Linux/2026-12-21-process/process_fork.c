#include <stdio.h>      // printf()、perror()
#include <stdlib.h>     // EXIT_SUCCESS、EXIT_FAILURE
#include <sys/types.h>  // pid_t
#include <sys/wait.h>   // waitpid()
#include <unistd.h>     // fork()、getpid()、getppid()

int main(void)
{
    pid_t child_pid = fork();  // 创建子进程；父子进程都会从这里继续执行

    if (child_pid < 0)         // fork() 返回负数，表示创建失败
    {
        perror("fork failed"); // 打印系统错误原因
        return EXIT_FAILURE;   // 异常退出
    }
    else if (child_pid == 0)   // 返回 0，说明当前代码正在子进程中执行
    {
        printf("我是子进程\n");
        printf("子进程 PID: %d\n", (int)getpid());   // 获取当前子进程 PID
        printf("父进程 PID: %d\n", (int)getppid());  // 获取父进程 PID
        return EXIT_SUCCESS;   // 子进程结束
    }
    else                       // 返回值大于 0，说明当前代码正在父进程中执行
    {
        printf("我是父进程\n");
        printf("父进程 PID: %d\n", (int)getpid());   // 获取当前父进程 PID
        printf("子进程 PID: %d\n", (int)child_pid);  // fork() 返回的就是子进程 PID

        waitpid(child_pid, NULL, 0); // 等待这个子进程结束
        printf("父进程：子进程已经结束\n");
    }

    return EXIT_SUCCESS;       // 父进程正常退出
}
