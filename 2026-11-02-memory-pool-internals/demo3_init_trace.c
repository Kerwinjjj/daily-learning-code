/* demo3_init_trace.c —— 逐轮观察 pool_init 到底把内存改成了什么样子 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define BLK_SZ 32
#define N      16

typedef struct {
    uint8_t *mem;
    size_t   block_size;
    size_t   block_count;
    void    *free_list;
    size_t   used;
} pool_t;

static uint8_t g_pool[BLK_SZ * N];

/* ---------- 原版：倒着串 ---------- */
static void init_desc(pool_t *p, uint8_t *mem, size_t block_size,
                      size_t block_count, int trace)
{
    p->mem         = mem;
    p->block_size  = block_size;
    p->block_count = block_count;
    p->used        = 0;
    p->free_list   = NULL;

    for (size_t i = block_count; i > 0; i--) {
        uint8_t *blk = mem + (i - 1) * block_size;
        *(void **)blk = p->free_list;
        p->free_list  = blk;
        if (trace && (i > block_count - 3 || i == 3 || i == 2 || i == 1))
            printf("  第%2zu轮: i=%2zu  blk=blk%-2zu (%p)  next 写入 %-18p  新头改成 blk 自己\n",
                   block_count - i + 1, i, i - 1, (void *)blk, *(void **)blk);
    }
}

/* ---------- 改成正着串，用来对照 ---------- */
static void init_asc(pool_t *p, uint8_t *mem, size_t block_size, size_t block_count)
{
    p->mem = mem; p->block_size = block_size; p->block_count = block_count;
    p->used = 0; p->free_list = NULL;
    for (size_t i = 0; i < block_count; i++) {
        uint8_t *blk = mem + i * block_size;
        *(void **)blk = p->free_list;
        p->free_list  = blk;
    }
}

/* ---------- 遍历打印整条链 ---------- */
static size_t print_chain(const pool_t *p, int limit)
{
    size_t k = 0;
    for (void *cur = p->free_list; cur; cur = *(void **)cur) {
        if ((int)k < limit) {
            size_t idx = ((uintptr_t)cur - (uintptr_t)p->mem) / p->block_size;
            printf("  node%-2zu -> blk%-2zu addr=%p  next=%p\n",
                   k, idx, cur, *(void **)cur);
        }
        if (++k > 40) { printf("  ... 链长超过 40，可能有环\n"); break; }
    }
    return k;
}

int main(void)
{
    pool_t p1, p2;

    printf("池起点 g_pool = %p，共 %zu 字节 = %d 块 x %d 字节\n\n",
           (void *)g_pool, sizeof g_pool, N, BLK_SZ);

    printf("=== 1) 倒着串：前 3 轮 + 最后 3 轮 ===\n");
    init_desc(&p1, g_pool, BLK_SZ, 6, 1);            /* 只用 6 块，输出短一点 */

    printf("\n=== 2) 6 块时的完整链表 ===\n");
    size_t len = print_chain(&p1, 6);
    printf("  链长=%zu   used=%zu   used+链长=%zu   block_count=%zu\n",
           len, p1.used, p1.used + len, p1.block_count);
    printf("  链尾的 next = %p（必须是 NULL，这是 free_list 判空的依据）\n",
           *(void **)((uint8_t *)p1.mem + (p1.block_count - 1) * BLK_SZ));
    printf("  块大小 %zu，总 %zu 字节\n", p1.block_size, p1.block_size * p1.block_count);

    printf("\n=== 3) 改成 16 块，看完整地址 ===\n");
    init_desc(&p1, g_pool, BLK_SZ, N, 0);
    len = print_chain(&p1, N);
    printf("  链长=%zu   used=%zu   不变量 used+链长=%zu == block_count %zu ? %s\n",
           len, p1.used, p1.used + len, p1.block_count,
           (p1.used + len == p1.block_count) ? "成立" : "不成立");

    printf("\n=== 4) 正着串（i=0..N-1）会怎样 ===\n");
    init_asc(&p2, g_pool, BLK_SZ, N);
    printf("  正着串的头 5 个节点：\n");
    print_chain(&p2, 5);
    printf("  倒着串的头 5 个节点：\n");
    print_chain(&p1, 5);

    printf("\n=== 5) 两种写法第一次 alloc 各拿到谁 ===\n");
    printf("  倒着串: 第一次 alloc 拿到 %p（blk0，最低地址）\n", p1.free_list);
    printf("  正着串: 第一次 alloc 拿到 %p（blk%zu，最高地址）\n",
           p2.free_list, ((uintptr_t)p2.free_list - (uintptr_t)p2.mem) / BLK_SZ);

    printf("\n=== 6) size_t 倒数循环的陷阱 ===\n");
    size_t s = 0;
    s--;
    printf("  size_t 变量 0 递减一次 = %zu（SIZE_MAX），不是 -1\n", s);
    printf("  所以 for (size_t i = n-1; i >= 0; i--) 条件恒真 -> 死循环 + 越界\n");
    printf("  安全写法: for (size_t i = n; i-- > 0; )  ，等价于原版\n");

    printf("\n=== 7) i-- > 0 是否等价 ===\n");
    pool_t p3;
    init_desc(&p3, g_pool, BLK_SZ, 4, 0);
    p3.free_list = NULL; p3.used = 0;
    for (size_t i = 4; i-- > 0; ) {
        uint8_t *blk = g_pool + i * BLK_SZ;
        *(void **)blk = p3.free_list;
        p3.free_list = blk;
    }
    printf("  i-- > 0 版本链长 = ");
    { size_t k = 0; for (void *c = p3.free_list; c; c = *(void **)c) k++; printf("%zu\n", k); }

    return 0;
}
