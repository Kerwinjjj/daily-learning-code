#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CAN_DATA_MAX 8

/*
 * 一个简化的 CAN 数据帧。
 * 实际控制器还会包含 RTR、IDE、CRC、ACK 等硬件字段。
 */
typedef struct {
    uint32_t id;                  /* 报文标识符 */
    uint8_t dlc;                  /* 数据长度，经典 CAN 最大为 8 */
    uint8_t data[CAN_DATA_MAX];   /* 数据区 */
} can_frame_t;

/*
 * 将一个简单的速度控制命令写入 CAN 数据区。
 *
 * data[0] 和 data[1] 保存 int16_t 速度值的低字节和高字节。
 * 嵌入式通信中必须提前约定字节序，否则双方解析出来的数值会不同。
 */
static void can_pack_speed(can_frame_t *frame, int16_t speed)
{
    frame->id = 0x101;
    frame->dlc = 2;
    frame->data[0] = (uint8_t)(speed & 0xFF);
    frame->data[1] = (uint8_t)((speed >> 8) & 0xFF);
}

/* 从 CAN 数据区解析出 int16_t 速度值。 */
static int16_t can_unpack_speed(const can_frame_t *frame)
{
    uint16_t raw = (uint16_t)frame->data[0]
                 | ((uint16_t)frame->data[1] << 8);
    return (int16_t)raw;
}

/*
 * 简单接收过滤器。
 * 实际 CAN 外设通常可以配置硬件过滤器，减少 CPU 需要处理的报文。
 */
static int can_accept(const can_frame_t *frame)
{
    return frame->id == 0x101 || frame->id == 0x201;
}

static void print_frame(const can_frame_t *frame)
{
    printf("CAN ID=0x%03X DLC=%u DATA=", frame->id, frame->dlc);
    for (uint8_t i = 0; i < frame->dlc; ++i) {
        printf("%02X ", frame->data[i]);
    }
    putchar('\n');
}

int main(void)
{
    can_frame_t tx_frame = {0};
    can_pack_speed(&tx_frame, 1500);

    printf("发送帧：\n");
    print_frame(&tx_frame);

    if (can_accept(&tx_frame)) {
        printf("接收帧通过过滤器，解析速度=%d\n",
               can_unpack_speed(&tx_frame));
    } else {
        printf("接收帧被过滤器丢弃\n");
    }

    /* 复制一份帧，模拟接收缓冲区中的原始数据。 */
    can_frame_t rx_frame = {0};
    memcpy(&rx_frame, &tx_frame, sizeof(rx_frame));
    printf("接收帧：\n");
    print_frame(&rx_frame);

    return 0;
}
