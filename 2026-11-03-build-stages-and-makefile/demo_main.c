#include <stdio.h>
#include <string.h>
#include "uart_frame.h"

/* demo_main.c —— 通过 Makefile 与 demo_uart_frame.c 一起链接 */
int main(void)
{
    uart_frame_t tx, rx;
    float angle = 0.0f;

    frame_pack(&tx, 12.5f);
    printf("帧长 = %zu 字节，校验 = 0x%04X\n", sizeof tx, tx.checksum);

    memcpy(&rx, &tx, sizeof rx);
    int ok = frame_parse((const uint8_t *)&rx, sizeof rx, &angle);
    printf("解析 = %s，angle = %.2f\n", ok ? "OK" : "FAIL", angle);

    return 0;
}
