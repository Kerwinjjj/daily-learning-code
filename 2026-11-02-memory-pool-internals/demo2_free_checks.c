/* demo2_free_checks.c —— 拆解 pool_free 的每一道校验 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define BLK 32
#define CNT 8

typedef struct {
    uint8_t *mem;
    size_t   block_size;
    size_t   block_count;
    void    *free_list;
    size_t   used;
} pool_t;

static uint8_t gmem[BLK * CNT];

static void pinit(pool_t *p)
{
    p->mem = gmem; p->block_size = BLK; p->block_count = CNT;
    p->used = 0; p->free_list = NULL;
    for (size_t i = p->block_count; i > 0; i--) {
        uint8_t *b = gmem + (i - 1) * p->block_size;
        *(void **)b = p->free_list;
        p->free_list = b;
    }
}

static void *palloc(pool_t *p)
{
    if (!p->free_list) return NULL;
    void *b = p->free_list;
    p->free_list = *(void **)b;
    p->used++;
    return b;
}

/* ===== 原版函数，逐字照抄 ===== */
static int pool_free(pool_t *p, void *ptr)
{
    if (!ptr) return 1;
    uintptr_t off = (uintptr_t)ptr - (uintptr_t)p->mem;
    if (off >= p->block_size * p->block_count) return 0;
    if (off % p->block_size) return 0;
    *(void **)ptr = p->free_list;
    p->free_list = ptr;
    p->used--;
    return 1;
}

static size_t chain(const pool_t *p)
{
    size_t k = 0;
    for (void *c = p->free_list; c; c = *(void **)c) {
        if (++k > p->block_count) return (size_t)-1;   /* 成环防护 */
    }
    return k;
}

static void dump(const char *tag, const void *b, size_t n)
{
    const uint8_t *u = (const uint8_t *)b;
    printf("  %-14s ", tag);
    for (size_t i = 0; i < n; i++) printf("%02X ", u[i]);
    printf("\n");
}

/* 只做算术检查，不真的执行，用来演示两道校验的边界 */
static void inspect(const pool_t *p, const void *q, const char *tag)
{
    uintptr_t off = (uintptr_t)q - (uintptr_t)p->mem;
    int in_range = off < p->block_size * p->block_count;
    int at_start = in_range && (off % p->block_size == 0);
    printf("  %-22s off=%-24zu 范围=%d 块首=%d -> %s\n",
           tag, (size_t)off, in_range, at_start,
           (in_range && at_start) ? "接受" : "拒绝");
}

int main(void)
{
    pool_t p;
    pinit(&p);

    printf("池: mem=%p  %zu 字节 = %d 块 x %d 字节\n\n",
           (void *)gmem, sizeof gmem, CNT, BLK);

    /* ---------- A. NULL ---------- */
    int r = pool_free(&p, NULL);
    printf("=== A) 第一道: !ptr ===\n");
    printf("  free(NULL) = %d   used=%zu 链长=%zu（什么都没动，合法空操作）\n\n",
           r, p.used, chain(&p));

    /* ---------- B. 正常释放 ---------- */
    printf("=== B) 正常释放：块首 8 字节被改写成“旧链表头” ===\n");
    void *b0 = palloc(&p);          /* 拿到 blk0 */
    memset(b0, 0x5A, BLK);          /* 假装写满业务数据 */
    printf("  alloc 后 used=%zu 链长=%zu\n", p.used, chain(&p));
    dump("free 前 blk0", b0, 16);
    uintptr_t off_b0 = (uintptr_t)b0 - (uintptr_t)p.mem;
    printf("  off = %zu（第 0 块，32 的整数倍）\n", (size_t)off_b0);
    r = pool_free(&p, b0);
    dump("free 后 blk0", b0, 16);
    printf("  free 返回 %d  used=%zu 链长=%zu\n", r, p.used, chain(&p));
    printf("  -> 前 8 字节变成 %p（旧链表头），后面 24 字节的 5A 都还在\n\n",
           *(void **)b0);

    /* ---------- C. 两道校验的边界 ---------- */
    printf("=== C) 八个地址，逐个过两道算术校验 ===\n");
    int a = 1;
    inspect(&p, &a, "栈上 int a");
    inspect(&p, (void *)(gmem - 8), "mem - 8（低于池）");
    inspect(&p, (void *)(gmem + 1), "mem + 1");
    inspect(&p, (void *)(gmem + 24), "mem + 24");
    inspect(&p, (void *)(gmem + 224), "mem + 224（blk7 起始）");
    inspect(&p, (void *)(gmem + 255), "mem + 255");
    inspect(&p, (void *)(gmem + 256), "mem + 256（一过末尾）");
    inspect(&p, (void *)(gmem + 512), "mem + 512");
    printf("  -> 越界和“不是块首”两类野指针都被纯算术挡下；低于池的地址靠无符号回绕变成天文数字\n\n");

    /* ---------- D. 双重释放 ---------- */
    printf("=== D) 它挡不住的东西：重复释放 ===\n");
    pinit(&p);
    void *x = palloc(&p);
    printf("  alloc 一块 x=%p，used=%zu 链长=%zu\n", x, p.used, chain(&p));
    int r1 = pool_free(&p, x);
    printf("  第一次 free(x) = %d  used=%zu 链长=%zu\n", r1, p.used, chain(&p));
    int r2 = pool_free(&p, x);
    printf("  第二次 free(x) = %d  used=%zu 链长=%zu\n", r2, p.used, chain(&p));
    printf("  <- 两次都返回 1，没有任何人报警；used 变成 %zu（下溢）\n", p.used);

    void *h = p.free_list;
    printf("  链表头=%p，它自己的 next=%p -> %s\n",
           h, *(void **)h, (h == *(void **)h) ? "自环！" : "正常");

    void *a1 = palloc(&p);
    void *a2 = palloc(&p);
    printf("  再 alloc 两次: %p 和 %p -> %s\n", a1, a2,
           (a1 == a2) ? "同一个地址！两个对象共用一块内存" : "不同地址");

    /* ---------- E. 清空再测下溢 ---------- */
    printf("\n=== E) used 是 size_t，减到 0 以下会回绕 ===\n");
    pinit(&p);
    void *y = palloc(&p);
    p.used = 0;                       /* 人为制造“账本先归零”的错位 */
    printf("  账本 used=0，但手上还有一块 y=%p 没还\n", y);
    r = pool_free(&p, y);
    printf("  free(y) 返回 %d，used 变成 %zu（SIZE_MAX）\n", r, p.used);
    printf("  -> 之后任何基于 used 的判断全错，而且不会崩，只会乱\n");

    return 0;
}
