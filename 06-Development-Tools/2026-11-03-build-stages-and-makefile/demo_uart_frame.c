#include "uart_frame.h"
#include <string.h>

/* demo_uart_frame.c —— 帧打包/解析的实现，提供符号供 demo_main.o 链接 */
uint16_t frame_checksum(const uint8_t *buf, size_t len)
{
    uint16_t sum = 0;
    for (size_t i = 0; i < len; i++)
        sum = (uint16_t)(sum + buf[i]);
    return sum;
}

void frame_pack(uart_frame_t *f, float angle)
{
    memset(f, 0, sizeof *f);
    f->header = FRAME_HEADER;
    f->angle  = angle;
    f->checksum = frame_checksum((const uint8_t *)f,
                                 offsetof(uart_frame_t, checksum));
}

int frame_parse(const uint8_t *raw, size_t len, float *angle_out)
{
    if (len < sizeof(uart_frame_t)) return 0;

    uart_frame_t tmp;
    memcpy(&tmp, raw, sizeof tmp);
    if (tmp.header != FRAME_HEADER) return 0;

    uint16_t calc = frame_checksum(raw, offsetof(uart_frame_t, checksum));
    if (tmp.checksum != calc) return 0;

    memcpy(angle_out, raw + offsetof(uart_frame_t, angle), sizeof(float));
    return 1;
}
