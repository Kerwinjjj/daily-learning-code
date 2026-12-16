#ifndef UART_FRAME_H
#define UART_FRAME_H

#include <stdint.h>
#include <stddef.h>

#define FRAME_HEADER 0xAA

typedef struct {
    uint8_t  header;
    float    angle;
    uint16_t checksum;
} __attribute__((packed)) uart_frame_t;

/* 头文件只放声明，不放定义 */
uint16_t frame_checksum(const uint8_t *buf, size_t len);
void     frame_pack(uart_frame_t *f, float angle);
int      frame_parse(const uint8_t *raw, size_t len, float *angle_out);

#endif /* UART_FRAME_H */
