#include <stdio.h>    // printf()
#include <pthread.h>  // pthread 线程和互斥锁接口

#define LOOP_COUNT 1000000  // 每个线程累加一百万次

int count = 0;  // 两个线程共享的计数器

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
// 静态初始化互斥锁，用来保护共享变量 count

// 两个线程都执行这个函数
void *count_worker(void *arg)
{
    (void)arg;  // 本例不使用线程参数

    for (int i = 0; i < LOOP_COUNT; i++)
    {
        pthread_mutex_lock(&mutex);
        // 加锁：进入临界区，避免其他线程同时修改 count

        count++;
        // 对共享计数器加一

        pthread_mutex_unlock(&mutex);
        // 解锁：离开临界区，允许另一个线程获得锁
    }

    return NULL;  // 当前线程执行结束
}

int main(void)
{
    pthread_t thread_a;  // 线程 A 的标识
    pthread_t thread_b;  // 线程 B 的标识

    // 创建线程 A
    int ret = pthread_create(&thread_a, NULL, count_worker, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "创建线程 A 失败，错误码：%d\n", ret);
        return 1;
    }

    // 创建线程 B
    ret = pthread_create(&thread_b, NULL, count_worker, NULL);
    if (ret != 0)
    {
        fprintf(stderr, "创建线程 B 失败，错误码：%d\n", ret);
        pthread_join(thread_a, NULL);  // 等待线程 A 结束
        return 1;
    }

    pthread_join(thread_a, NULL);  // 等待线程 A 完成一百万次累加
    pthread_join(thread_b, NULL);  // 等待线程 B 完成一百万次累加

    printf("最终 count = %d\n", count);
    // 两个线程各累加一百万次，正确结果应为 2000000

    pthread_mutex_destroy(&mutex);  // 销毁不再使用的互斥锁
    return 0;
}
