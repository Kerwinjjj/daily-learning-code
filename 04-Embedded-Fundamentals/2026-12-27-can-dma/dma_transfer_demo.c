#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 16

typedef void (*dma_callback_t)(void *context);

/*
 * 用结构体模拟一个 DMA 通道。
 * 真实芯片中的 DMA 控制器会直接访问总线，硬件寄存器配置由 SDK 完成。
 */
typedef struct {
    const uint8_t *source;   /* 源地址 */
    uint8_t *destination;    /* 目标地址 */
    size_t length;           /* 需要搬运的字节数 */
    dma_callback_t callback; /* 传输完成后的回调 */
    void *context;           /* 传给回调函数的用户数据 */
} dma_channel_t;

/*
 * 启动一次模拟 DMA 传输。
 * 这里用 memcpy 代替硬件搬运，重点是理解 DMA 配置流程。
 */
static int dma_start(dma_channel_t *channel)
{
    if (channel == NULL || channel->source == NULL
        || channel->destination == NULL || channel->length == 0) {
        return -1;
    }

    memcpy(channel->destination, channel->source, channel->length);

    /* 真实项目中，这里通常对应 DMA 传输完成中断。 */
    if (channel->callback != NULL) {
        channel->callback(channel->context);
    }

    return 0;
}

static void dma_complete_callback(void *context)
{
    int *completed = (int *)context;
    *completed = 1;
    printf("DMA 传输完成回调已执行\n");
}

static void print_buffer(const char *name, const uint8_t *buffer, size_t length)
{
    printf("%s: ", name);
    for (size_t i = 0; i < length; ++i) {
        printf("%02X ", buffer[i]);
    }
    putchar('\n');
}

int main(void)
{
    uint8_t source[BUFFER_SIZE];
    uint8_t destination[BUFFER_SIZE] = {0};
    int completed = 0;

    for (size_t i = 0; i < BUFFER_SIZE; ++i) {
        source[i] = (uint8_t)(i + 1);
    }

    dma_channel_t channel = {
        .source = source,
        .destination = destination,
        .length = BUFFER_SIZE,
        .callback = dma_complete_callback,
        .context = &completed
    };

    print_buffer("传输前目标缓冲区", destination, BUFFER_SIZE);

    if (dma_start(&channel) != 0) {
        fprintf(stderr, "DMA 参数错误\n");
        return 1;
    }

    print_buffer("传输后目标缓冲区", destination, BUFFER_SIZE);
    printf("completed=%d\n", completed);
    return 0;
}
