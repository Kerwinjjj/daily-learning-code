# I2C 主机通信学习示例

## 学习目标
- 认识 SDA（数据线）和 SCL（时钟线）。
- 理解 Master/Slave、设备地址和寄存器地址。
- 熟悉 ESP-IDF 5.1.2 传统 I2C master API。

## 文件
- `i2c_master_legacy_example.c`：初始化 I2C、扫描设备、按寄存器写入和读取数据。

## 示例参数
示例 SDA=GPIO4、SCL=GPIO5、频率 100kHz；这些只是演示配置，实际引脚要按板卡调整。I2C 总线通常需要上拉电阻。

## 验证状态
用户没有 I2C OLED 或传感器模块，因此本例仅用于读代码和理解 API，未进行硬件验证。设备地址和寄存器地址均为示例值。