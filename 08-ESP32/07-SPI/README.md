# SPI 主机通信学习示例

## 学习目标
- 认识 SCLK、MOSI、MISO、CS 四根常见信号线。
- 理解 SPI host、device、片选和全双工传输。
- 熟悉 ESP-IDF 5.1.2 SPI master API。

## 文件
- `spi_master_example.c`：初始化 SPI 总线、添加设备，并演示一次收发事务。

## 示例参数
示例时钟 1MHz、Mode 0，GPIO 引脚仅用于说明；必须按实际板卡和外设连接修改。

## 验证状态
用户没有 SPI 从设备，因此本例只用于理解代码和 API，未进行硬件验证。未连接从设备时，接收内容没有有效意义。