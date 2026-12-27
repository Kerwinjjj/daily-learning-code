# Daily Learning Code · 日常学习代码

面向 C/C++、嵌入式和 Linux 系统编程的学习记录。按知识主题分类，保留原始专题日期与代码内容。

## 分类索引

### 01-C-Language · C 语言基础

- [2026-10-22-pointer-basics](01-C-Language/2026-10-22-pointer-basics/README.md)
- [2026-10-23-pointer-advanced](01-C-Language/2026-10-23-pointer-advanced/README.md)
- [2026-10-24-const-extern-volatile](01-C-Language/2026-10-24-const-extern-volatile/README.md)
- [2026-10-26-struct-align](01-C-Language/2026-10-26-struct-align/README.md)
- [2026-10-27-func-pointer-cmd-table](01-C-Language/2026-10-27-func-pointer-cmd-table/README.md)
- [2026-10-29-macro-conditional-typedef](01-C-Language/2026-10-29-macro-conditional-typedef/README.md)

### 02-Memory-Management · 内存管理

- [2026-10-21-memory-four-regions-static](02-Memory-Management/2026-10-21-memory-four-regions-static/README.md)
- [2026-10-25-malloc-free-heap](02-Memory-Management/2026-10-25-malloc-free-heap/README.md)
- [2026-11-01-memory-pool](02-Memory-Management/2026-11-01-memory-pool/README.md)
- [2026-11-02-memory-pool-internals](02-Memory-Management/2026-11-02-memory-pool-internals/README.md)
- [2026-11-05-overflow-silent-corruption](02-Memory-Management/2026-11-05-overflow-silent-corruption/README.md)

### 03-Algorithms · 算法练习

- [2026-10-31-leetcode-array-inplace](03-Algorithms/2026-10-31-leetcode-array-inplace/README.md)

### 04-Embedded-Fundamentals · 嵌入式基础

- [2026-10-30-bitfield-and-packed-frame](04-Embedded-Fundamentals/2026-10-30-bitfield-and-packed-frame/README.md)
- [2026-11-04-bitops-and-endian](04-Embedded-Fundamentals/2026-11-04-bitops-and-endian/README.md)
- [2026-12-27-can-dma](04-Embedded-Fundamentals/2026-12-27-can-dma/README.md)（CAN 帧、过滤器与 DMA 数据搬运）

### 05-Linux · Linux 系统编程与调试

- [2026-11-30-file-io](05-Linux/2026-11-30-file-io/README.md)
- [2026-11-30-linux-cmd-and-gdb](05-Linux/2026-11-30-linux-cmd-and-gdb/README.md)
- [2026-12-21-process](05-Linux/2026-12-21-process/README.md)（fork 父子进程）
- [2026-12-21-pthread](05-Linux/2026-12-21-pthread/README.md)（线程、互斥锁、条件变量与生产者消费者）
- [2026-12-27-ipc-network-epoll](05-Linux/2026-12-27-ipc-network-epoll/README.md)（管道、FIFO、共享内存、TCP/UDP 与 epoll）

### 06-Development-Tools · 工程构建与开发工具

- [2026-10-28-multi-file-module](06-Development-Tools/2026-10-28-multi-file-module/README.md)
- [2026-11-03-build-stages-and-makefile](06-Development-Tools/2026-11-03-build-stages-and-makefile/README.md)
- [2026-12-22-makefile-multi-file-sensor-project](06-Development-Tools/2026-12-22-makefile-multi-file-sensor-project/README.md)（已验证 make 编译；运行与 clean 待确认）

### 07-Review · 综合复习

- [2026-11-06-review-four-topics](07-Review/2026-11-06-review-four-topics/README.md)

### 08-ESP32 · ESP-IDF 开发板实验

- [GPIO 点灯与闪烁](08-ESP32/01-GPIO-LED/README.md)（已实际运行）
- [UART 串口收发回环](08-ESP32/02-UART-Echo/README.md)（已实际验证）
- [PWM 舵机控制](08-ESP32/03-PWM-Servo/README.md)（学习示例）
- [GPTimer 定时器](08-ESP32/04-GPTimer/README.md)（学习示例）
- [GPIO 外部中断](08-ESP32/05-GPIO-Interrupt/README.md)（学习示例）
- [I2C 主机通信](08-ESP32/06-I2C/README.md)（未连接硬件验证）
- [SPI 主机通信](08-ESP32/07-SPI/README.md)（未连接硬件验证）

### 09-FreeRTOS · 实时操作系统

- [任务创建与延时](09-FreeRTOS/01-Task-Basics/task_create_and_delay.c)
- [Queue 生产者/消费者](09-FreeRTOS/02-Queue/queue_producer_consumer.c)
- [二值信号量](09-FreeRTOS/03-Semaphore/binary_semaphore.c)
- [Mutex 共享资源保护](09-FreeRTOS/04-Mutex/mutex_shared_resource.c)

## 原始学习记录

[重组前的 README](README-original.md) 保留了原始学习顺序、命令和注意事项，其中旧的相对路径应以本页分类索引为准。

部分示例用于演示内存越界或未定义行为，请阅读专题 README 再运行。ESP32 与 FreeRTOS 示例按学习状态区分：已运行验证、学习整理、尚未硬件验证。UART + Queue 综合项目目前仍处于暂停状态，不作为已完成项目展示。
