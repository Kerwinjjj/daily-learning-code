# Linux pthread：线程、互斥锁与条件变量

本专题整理此前学习的三个实验，代码均带有中文注释。

## 文件说明
- `pthread_test.c`：创建两个线程，观察线程函数并发执行，并使用 `pthread_join()` 等待线程结束。
- `pthread_mutex.c`：两个线程分别对共享变量执行 1,000,000 次累加，通过互斥锁保护临界区。
- `pthread_cond.c`：单槽缓冲区的生产者/消费者模型，使用互斥锁和两个条件变量协调生产与消费。

## 编译与运行

### 1. 两线程基础
```bash
gcc -Wall -Wextra pthread_test.c -o pthread_test -pthread
./pthread_test
```

### 2. 互斥锁保护共享计数器
```bash
gcc -Wall -Wextra pthread_mutex.c -o pthread_mutex -pthread
./pthread_mutex
```
预期最终输出：`最终 count = 2000000`。

### 3. 条件变量与生产者消费者
```bash
gcc -Wall -Wextra pthread_cond.c -o pthread_cond -pthread
./pthread_cond
```
应看到生产数据和消费数据从 1 到 5 配对出现。线程调度可能影响打印的细节，但消费者只会在缓冲区有数据时读取。

## 核心概念

### pthread_create 与 pthread_join
- `pthread_create()` 创建新线程并指定线程入口函数。
- `pthread_join()` 等待指定线程结束，确保主线程不会过早退出。

### 互斥锁 Mutex
互斥锁保护共享资源。线程进入临界区前调用 `pthread_mutex_lock()`，离开临界区后调用 `pthread_mutex_unlock()`。如果线程 B 申请时线程 A 仍持有锁，B 会阻塞等待，直到锁被释放。

### 条件变量 Condition Variable
条件变量用于线程等待某个共享状态发生变化，并由其他线程发出通知。它通常与互斥锁一起使用：
- `pthread_cond_wait()` 会原子地释放互斥锁并等待；被唤醒后会重新获得互斥锁。
- `pthread_cond_signal()` 通知至少一个等待线程。
- 必须用 `while` 检查条件，而不是只用 `if`，因为线程被唤醒后仍需重新确认共享状态。

### 生产者与消费者
- 生产者在缓冲区为空时放入数据，并通知消费者。
- 消费者在缓冲区为空时等待；有数据时读取并通知生产者。
- 互斥锁保护 `data` 和 `has_data`，条件变量负责等待与通知。

## 面试回答：互斥锁与条件变量有什么区别？
互斥锁用于保护共享资源，避免多个线程同时修改共享数据；条件变量用于线程之间的等待和通知，等待线程在条件不满足时休眠，其他线程改变共享状态后通知它继续执行。条件变量通常需要配合互斥锁使用。

## 学习状态
用户已完成两线程、互斥锁和生产者/消费者概念学习。条件变量示例代码曾在教学中讲解；这些文件作为可复现的学习示例整理，不代表已在用户虚拟机逐个重新编译验证。