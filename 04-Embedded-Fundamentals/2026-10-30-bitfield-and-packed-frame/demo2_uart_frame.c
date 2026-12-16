/* demo2_uart_frame.c —— packed 串口帧的字节布局 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define FRAME_HEADER 0xAA

typedef struct {
    uint8_t  header;
    float    angle;
    uint16_t checksum;
} __attribute__((packed)) uart_frame_t;

/* 前 5 字节累加，取低 16 位 */
static uint16_t frame_checksum(const uint8_t *buf, size_t len)
{
    uint16_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum = (uint16_t)(sum + buf[i]);
    }
    return sum;
}

static void dump_hex(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

int main(void)
{
    uart_frame_t frame;
    uart_frame_t decoded;

    memset(&frame, 0, sizeof frame);
    frame.header = FRAME_HEADER;
    frame.angle  = 12.5f;
    frame.checksum = frame_checksum((const uint8_t *)&frame,
                                    offsetof(uart_frame_t, checksum));

    printf("=== 帧结构 ===\n");
    printf("sizeof(uart_frame_t)   = %zu 字节（packed 后 7 字节）\n", sizeof frame);
    printf("不打包应该是 12 字节（1 + 3 填充 + 4 + 2）\n");
    printf("offset(header)   = %zu\n", offsetof(uart_frame_t, header));
    printf("offset(angle)    = %zu  <- 非 4 的倍数，非对齐！\n", offsetof(uart_frame_t, angle));
    printf("offset(checksum) = %zu\n", offsetof(uart_frame_t, checksum));

    printf("\n=== 内存里的字节（小端）===\n  ");
    dump_hex((const uint8_t *)&frame, sizeof frame);

    printf("\n=== 模拟接收端解析 ===\n");
    const uint8_t *raw = (const uint8_t *)&frame;
    memcpy(&decoded, raw, sizeof decoded);   /* 按字节整帧拷贝，避免非对齐 */
    float angle;
    memcpy(&angle, raw + offsetof(uart_frame_t, angle), sizeof angle);

    printf("header   = 0x%02X（%s）\n", decoded.header,
           decoded.header == FRAME_HEADER ? "合法" : "非法");
    printf("angle    = %.2f\n", angle);

    uint16_t calc = frame_checksum(raw, offsetof(uart_frame_t, checksum));
    printf("checksum = 0x%04X（计算值 0x%04X，%s）\n",
           decoded.checksum, calc, decoded.checksum == calc ? "校验通过" : "校验失败");

    printf("\n=== 注意 ===\n");
    printf("1) float 在 packed 结构里偏移 1，Cortex-M0 上直接取地址会 HardFault\n");
    printf("2) 解析时用 memcpy 或按字节拼，不要直接 *(float*)&raw[1]\n");
    printf("3) 跨平台通信要约定字节序，x86/STM32 都是小端，但协议要写清楚\n");
    return 0;
}
