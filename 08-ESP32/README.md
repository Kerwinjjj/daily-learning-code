# ESP32 学习实验（ESP-IDF）

## 已实际运行验证
- [01-GPIO-LED](01-GPIO-LED/README.md)：GPIO 初始化、LED 计数闪烁（用户已实际运行）。
- [02-UART-Echo](02-UART-Echo/README.md)：UART0/1 接收任务与 RingBuffer 回环（UART0 串口助手已验证）。

## 学习整理示例（尚未独立硬件验证）
- [03-PWM-Servo](03-PWM-Servo/README.md)：MCPWM Timer、Operator、Comparator、Generator 与舵机角度映射。
- [04-GPTimer](04-GPTimer/README.md)：GPTimer alarm callback 与任务通知。
- [05-GPIO-Interrupt](05-GPIO-Interrupt/README.md)：GPIO 下降沿中断、ISR 与 task notification。
- [06-I2C](06-I2C/README.md)：I2C master 初始化、扫描、寄存器读写（用户目前没有 I2C 模块）。
- [07-SPI](07-SPI/README.md)：SPI master 初始化与全双工事务（用户目前没有 SPI 从设备）。

## 说明
本目录中的学习整理示例不等于亚博智能原始完整工程。硬件引脚、外设资源和工程配置应以实际开发板为准。I2C/SPI 示例尚未连接硬件验证；PWM、GPTimer、GPIO 中断示例也尚未在用户开发板上独立编译验证。原始 LED/UART 学习记录保留不重复上传。
