#include <stdio.h>    // printf()
#include <pthread.h>  // 线程、互斥锁、条件变量接口
#include <unistd.h>   // sleep()

// ==================== 共享数据 ====================

int data = 0;       // 单槽缓冲区：保存生产者放入的数据
int has_data = 0;   // 0 表示缓冲区为空，1 表示缓冲区有数据

// ==================== 同步对象 ====================

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
// 互斥锁：保护 data 和 has_data，防止并发访问冲突

pthread_cond_t cond_not_empty = PTHREAD_COND_INITIALIZER;
// 条件变量：缓冲区有数据时，通知消费者

pthread_cond_t cond_not_full = PTHREAD_COND_INITIALIZER;
// 条件变量：缓冲区被消费后，通知生产者可以继续生产


// ==================== 生产者线程 ====================

void *Producer(void *arg)
{
    (void)arg;  // 本例不使用线程参数

    for (int i = 1; i <= 5; i++)  // 总共生产五个数据
    {
        pthread_mutex_lock(&mutex);  // 加锁，准备访问共享缓冲区

        while (has_data)  // 缓冲区已有数据，生产者必须等待消费者取走
        {
            pthread_cond_wait(&cond_not_full, &mutex);
            // wait 会原子地释放 mutex 并进入等待；
            // 被唤醒后会重新获得 mutex，再检查 has_data
        }

        data = i;      // 把新数据放入缓冲区
        has_data = 1;  // 标记缓冲区现在有数据

        printf("生产数据：%d\n", data);

        pthread_cond_signal(&cond_not_empty);
        // 通知等待数据的消费者：现在可以尝试消费

        pthread_mutex_unlock(&mutex);  // 解锁，释放共享缓冲区

        sleep(1);  // 模拟生产过程需要时间
    }

    return NULL;  // 生产者线程结束
}


// ==================== 消费者线程 ====================

void *Consumer(void *arg)
{
    (void)arg;  // 本例不使用线程参数

    for (int i = 1; i <= 5; i++)  // 总共消费五个数据
    {
        pthread_mutex_lock(&mutex);  // 加锁，准备访问共享缓冲区

        while (!has_data)  // 缓冲区为空，消费者不能读取
        {
            pthread_cond_wait(&cond_not_empty, &mutex);
            // 等待生产者通知；被唤醒后重新获得 mutex
            // while 会再次检查条件，避免虚假唤醒导致错误读取
        }

        printf("消费数据：%d\n", data);  // 读取并处理缓冲区中的数据

        has_data = 0;  // 标记缓冲区已空，生产者可以放入下一个数据

        pthread_cond_signal(&cond_not_full);
        // 通知等待空位的生产者：现在可以继续生产

        pthread_mutex_unlock(&mutex);  // 解锁，释放共享缓冲区
    }

    return NULL;  // 消费者线程结束
}


// ==================== 主线程 ====================

int main(void)
{
    pthread_t producer;  // 保存生产者线程 ID
    pthread_t consumer;  // 保存消费者线程 ID

    int ret = pthread_create(&producer, NULL, Producer, NULL);
    // 创建生产者线程
    if (ret != 0)
    {
        fprintf(stderr, "创建生产者线程失败，错误码：%d\n", ret);
        return 1;
    }

    ret = pthread_create(&consumer, NULL, Consumer, NULL);
    // 创建消费者线程
    if (ret != 0)
    {
        fprintf(stderr, "创建消费者线程失败，错误码：%d\n", ret);
        pthread_join(producer, NULL);  // 等待已经创建的生产者线程结束
        return 1;
    }

    pthread_join(producer, NULL);  // 等待生产者完成五次生产
    pthread_join(consumer, NULL);  // 等待消费者完成五次消费

    pthread_cond_destroy(&cond_not_empty);  // 销毁条件变量
    pthread_cond_destroy(&cond_not_full);   // 销毁条件变量
    pthread_mutex_destroy(&mutex);          // 销毁互斥锁

    return 0;  // 主程序正常退出
}
