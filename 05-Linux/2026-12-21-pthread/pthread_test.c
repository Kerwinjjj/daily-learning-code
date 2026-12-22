#include <stdio.h>    // printf()
#include <pthread.h>  // pthread_create()、pthread_join()
#include <unistd.h>   // sleep()

// 线程 A 的入口函数；pthread 线程函数必须返回 void *
void *Task_A(void *arg)
{
    (void)arg;  // 本例不使用传入参数，避免编译器警告

    for (int i = 0; i < 3; i++)  // 线程 A 循环打印三次
    {
        printf("线程 A：第 %d 次运行\n", i + 1);
        sleep(1);  // 暂停一秒，便于观察两个线程交替获得 CPU
    }

    return NULL;  // 线程 A 执行结束
}

// 线程 B 的入口函数
void *Task_B(void *arg)
{
    (void)arg;  // 本例不使用传入参数

    for (int i = 0; i < 3; i++)  // 线程 B 循环打印三次
    {
        printf("线程 B：第 %d 次运行\n", i + 1);
        sleep(1);  // 暂停一秒，模拟线程执行中的等待
    }

    return NULL;  // 线程 B 执行结束
}

int main(void)
{
    pthread_t thread_a;  // 保存线程 A 的标识
    pthread_t thread_b;  // 保存线程 B 的标识

    // 创建线程 A，让它从 Task_A() 开始执行
    int ret = pthread_create(&thread_a, NULL, Task_A, NULL);
    if (ret != 0)  // pthread 函数返回 0 表示成功
    {
        fprintf(stderr, "创建线程 A 失败，错误码：%d\n", ret);
        return 1;
    }

    // 创建线程 B，让它从 Task_B() 开始执行
    ret = pthread_create(&thread_b, NULL, Task_B, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "创建线程 B 失败，错误码：%d\n", ret);
        pthread_join(thread_a, NULL);  // 等待已成功创建的线程 A 结束
        return 1;
    }

    pthread_join(thread_a, NULL);  // 主线程等待线程 A 结束
    pthread_join(thread_b, NULL);  // 主线程等待线程 B 结束

    printf("两个线程都已经结束\n");
    return 0;  // 主程序正常退出
}
