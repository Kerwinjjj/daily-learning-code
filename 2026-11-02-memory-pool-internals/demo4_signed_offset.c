/* demo4_signed_offset.c —— 把 uintptr_t 换成有符号，池的范围校验就破了 */
#include <stdio.h>
#include <stdint.h>

#define BLK 32
#define CNT 8

static unsigned char gmem[BLK * CNT];

int main(void) {
    unsigned char *mem = gmem;
    uintptr_t offu = (uintptr_t)(mem - 32) - (uintptr_t)mem;
    long long offs = (long long)(uintptr_t)(mem - 32) - (long long)(uintptr_t)mem;

    printf("ptr = mem - 32（正好块首对齐的池外地址）\n");
    printf("  无符号 off = %zu   范围校验 off >= %d ? %s\n",
           (size_t)offu, BLK * CNT,
           (size_t)offu >= (size_t)(BLK * CNT) ? "拒绝" : "放行");
    printf("  有符号 off = %lld    范围校验 off >= %d ? %s\n",
           offs, BLK * CNT, offs >= BLK * CNT ? "拒绝" : "放行");
    printf("  off %% 32 结果：无符号 %zu，有符号 %lld -> 都等于 0，都判为“块首”\n",
           (size_t)offu % BLK, offs % BLK);

    return 0;
}
