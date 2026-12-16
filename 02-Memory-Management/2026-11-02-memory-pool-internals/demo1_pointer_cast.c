/* demo1_pointer_cast.c —— 拆解 *(void**)blk = p->free_list; */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static void dump(const uint8_t *b, size_t n)
{
    for (size_t i = 0; i < n; i++) printf("%02X ", b[i]);
    printf("\n");
}

typedef struct free_node { struct free_node *next; } free_node_t;

int main(void)
{
    uint8_t mem[64];
    memset(mem, 0xEE, sizeof mem);

    uint8_t *blk  = mem;         /* 假装这是一块 32 字节内存的起点 */
    void    *next = mem + 32;    /* 假装这是原来 free_list 的头 */

    printf("=== 0) 先看尺寸 ===\n");
    printf("sizeof(uint8_t*) = %zu\n", sizeof(uint8_t *));
    printf("sizeof(void*)    = %zu\n", sizeof(void *));
    printf("sizeof(void**)   = %zu   <- 三者一样大，转型不改变宽度\n\n",
           sizeof(void **));

    printf("=== 1) 写之前（整块填 0xEE 当哨兵）===\n");
    printf("blk  = %p\n", (void *)blk);
    printf("next = %p\n", next);
    printf("mem[0..15] : "); dump(mem, 16);

    *(void **)blk = next;

    printf("\n=== 2) 执行 *(void**)blk = next 之后 ===\n");
    printf("mem[0..15] : "); dump(mem, 16);
    printf("mem[8..31] : "); dump(mem + 8, 24);
    printf("只有前 %zu 个字节被改写，后面还是 EE\n", sizeof(void *));

    void *back = *(void **)blk;
    printf("读回来 *(void**)blk = %p  %s next\n\n",
           back, back == next ? "== 完全相等，" : "!= 不相等");

    printf("=== 3) 如果写成 *blk（uint8_t，只写 1 字节）===\n");
    uint8_t *blk2 = mem + 32;
    memset(blk2, 0xEE, 16);
    *blk2 = 0x34;
    printf("mem[32..47]: "); dump(blk2, 16);
    printf("只改了 1 个字节，指针剩下 7 个字节无处安放\n\n");

    printf("=== 4) 加一，各跨多少字节 ===\n");
    printf("blk + 1         = %p   步长 %zu 字节\n",
           (void *)(blk + 1), (size_t)sizeof(*blk));
    printf("(void**)blk + 1 = %p   步长 %zu 字节\n\n",
           (void *)((void **)blk + 1), (size_t)sizeof(void *));

    printf("=== 5) 换成结构体写法，字节完全一样 ===\n");
    memset(mem, 0x00, 16);
    ((free_node_t *)blk)->next = (free_node_t *)(mem + 32);
    printf("mem[0..7] : "); dump(mem, 8);
    printf("((free_node_t*)blk)->next = %p\n\n",
           (void *)((free_node_t *)blk)->next);

    printf("=== 6) memcpy 写法（最严谨）===\n");
    memset(mem, 0x00, 16);
    void *n2 = mem + 32;
    memcpy(blk, &n2, sizeof n2);
    printf("mem[0..7] : "); dump(mem, 8);
    printf("读回 *(void**)blk = %p\n", *(void **)blk);

    return 0;
}
