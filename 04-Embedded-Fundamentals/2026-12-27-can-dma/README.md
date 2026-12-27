# CAN 与 DMA 基础学习

这组代码放在嵌入式基础分类中，用于记录 CAN 帧结构、过滤思路和 DMA 数据搬运的学习内容。

## 文件说明

- `can_frame_demo.c`：定义 CAN 数据帧，演示帧打包、解析和简单 ID 过滤。
- `dma_transfer_demo.c`：用 C 语言模拟 DMA 内存到内存搬运，以及传输完成回调。
- `Makefile`：编译两个示例。

## 编译运行

```bash
make
./can_frame_demo
./dma_transfer_demo
make clean
```

## 学习重点

### CAN

- CAN 报文通常包含标识符、数据长度和数据区。
- 标准帧常用 11 位 ID，扩展帧使用更长的 ID。
- 接收过滤器可以让控制器只接收关注的报文。
- CAN 总线是多主机总线，节点发送前需要竞争总线。

### DMA

- DMA 让外设或内存之间的数据搬运由 DMA 控制器完成。
- CPU 主要负责配置源地址、目标地址、传输长度和传输完成中断。
- DMA 传输完成后要检查状态并处理回调。
- 实际 STM32、ESP32 等芯片的 DMA API 由具体芯片 SDK 决定，本目录代码用于理解基本流程。
