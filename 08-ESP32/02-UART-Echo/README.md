# ESP32-S3 UART0 串口回环（ESP-IDF）

来源：亚博智能 microROS 控制板 UART 教程，以及用户在学习过程中贴出的 UART 代码。**这里只存放学习摘录，非原始完整工程，不可单独编译。**

## 实验验证

- 用户已在 ESP32-S3 烧录并启动 UART 工程，日志显示 UART0、UART1 接收任务启动。
- Windows 串口助手使用 **COM3 / 115200 / 8N1**，发送 `666`，接收窗口显示 `666`，符合 Echo 回环实验预期。
- UART0 TX = GPIO43、RX = GPIO44；板载 CP2102 实现 USB 与 UART 通信（根据亚博教程）。

## 代码重点

- `uart_driver_install()`：安装 UART 驱动。
- `uart_param_config()`：设置波特率、数据位等。
- `uart_read_bytes()`：从 UART 接收驱动读入临时缓冲区。
- `RingBuffer_Push()`：把接收到的每个字节暂存到应用层环形缓冲区。
- `Uart0_Available()`：查询缓冲区已存字节数。
- `Uart0_Read()`：从环形缓冲区取出一个字节。
- `Uart0_Send_Byte()`：将取出的字节回传电脑。

数据路径：电脑 → CP2102 → UART0 RX → `uart_read_bytes()` → RingBuffer → `Uart0_Read()` → `uart_write_bytes()` → 电脑。

## 重要说明

`uart0_study_excerpt.c` 和 `app_main_excerpt.c` 保留了用户提供的代码结构，但相关代码放在注释中，避免误当成可直接编译的应用。原工程的 RingBuffer 实现、头文件、CMake、UART1 驱动未由用户上传。原代码还有 `malloc` 判空、任务优先级范围、无限循环后的资源释放和 Tick 整数除法问题，后续移植需处理。

如需上传**完整可独立构建工程**，应从虚拟机打包 `~/esp/Samples/esp32_samples/uart` 原项目，排除 `build/` 等生成文件后再提交。

教程：https://www.yahboom.com/build?id=9278&cid=630
