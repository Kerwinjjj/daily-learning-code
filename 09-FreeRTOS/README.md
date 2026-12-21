# FreeRTOS 学习实验

本目录整理任务创建与调度、Queue、Semaphore、Mutex 的基础示例。

## 学习目录
- [01-Task-Basics](01-Task-Basics/task_create_and_delay.c)：创建任务、优先级和延时。
- [02-Queue](02-Queue/queue_producer_consumer.c)：生产者任务通过 Queue 向消费者任务传递数据。
- [03-Semaphore](03-Semaphore/binary_semaphore.c)：二值信号量的 Give/Take。
- [04-Mutex](04-Mutex/mutex_shared_resource.c)：互斥锁保护共享资源。

## 关键概念
- Task：任务是 FreeRTOS 的基本执行单元。
- Priority：就绪任务按优先级参与调度；同优先级任务可按配置进行时间片轮转。
- Queue：传递数据，也能让接收任务在队列为空时阻塞。
- Semaphore：用于事件通知或资源计数；二值信号量常用于同步。
- Mutex：用于保护共享资源，具有优先级继承机制；不要在 ISR 中使用 Mutex。

## 验证状态
这些是独立学习示例，不是用户已经完成的综合项目。请放入 ESP-IDF 工程的 main 组件中，并按工程配置编译。用户此前暂停的 UART + Queue 综合项目不包含在本目录，也不标记为已完成。