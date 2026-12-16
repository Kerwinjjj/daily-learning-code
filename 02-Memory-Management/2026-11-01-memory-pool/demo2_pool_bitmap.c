#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

/* demo2_pool_bitmap.c —— 加占用位图，堵住重复释放 */
#define POOL_BLOCK_SIZE   32
#define POOL_MEM_SIZE     512
#define POOL_BLOCK_COUNT  (POOL_MEM_SIZE / POOL_BLOCK_SIZE)

typedef struct {
    uint8_t* mem;
    size_t   block_size;
    size_t   block_count;
    void*    free_list;
    size_t   used;
    uint8_t  in_use[POOL_BLOCK_COUNT];   /* 占用位图，用来抓重复释放 */
} pool_t;

static uint8_t g_pool_mem[POOL_MEM_SIZE];

static void pool_init(pool_t* p, uint8_t* mem, size_t block_size, size_t block_count) {
    p->mem = mem; p->block_size = block_size; p->block_count = block_count;
    p->used = 0; p->free_list = NULL;
    memset(p->in_use, 0, sizeof p->in_use);
    for (size_t i = block_count; i > 0; i--) {
        uint8_t* blk = mem + (i - 1) * block_size;
        *(void**)blk = p->free_list;
        p->free_list = blk;
    }
}

static void* pool_alloc(pool_t* p) {
    if (!p->free_list) return NULL;
    void* blk = p->free_list;
    p->free_list = *(void**)blk;
    size_t idx = (size_t)((uint8_t*)blk - p->mem) / p->block_size;
    p->in_use[idx] = 1;
    p->used++;
    return blk;
}

static int pool_free(pool_t* p, void* ptr) {
    if (!ptr) return 1;
    uintptr_t off = (uintptr_t)ptr - (uintptr_t)p->mem;
    if (off >= p->block_size * p->block_count) return 0;
    if (off % p->block_size) return 0;
    size_t idx = (size_t)off / p->block_size;
    if (!p->in_use[idx]) return 0;          /* 双重释放防护：这块本来就不在用 */
    p->in_use[idx] = 0;
    *(void**)ptr = p->free_list;
    p->free_list = ptr;
    p->used--;
    return 1;
}

static size_t chain_len(const pool_t* p) {
    size_t n = 0;
    void* cur = p->free_list;
    while (cur && n <= p->block_count) { cur = *(void**)cur; n++; }
    return n;
}

int main(void) {
    pool_t pool;
    pool_init(&pool, g_pool_mem, POOL_BLOCK_SIZE, POOL_BLOCK_COUNT);

    printf("=== 1) 不变量：free_list 链长 + used == block_count ===\n");
    printf("  init 后: used=%zu chain=%zu count=%zu\n", pool.used, chain_len(&pool), pool.block_count);

    void* a = pool_alloc(&pool);
    void* b = pool_alloc(&pool);
    printf("  alloc 2 块: used=%zu chain=%zu  (2+14=16 成立)\n", pool.used, chain_len(&pool));

    printf("\n=== 2) 关闭位图检查的双重释放会怎样 ===\n");
    pool_free(&pool, a);
    /* 故意绕过位图，模拟没有防护时的后果 */
    pool.in_use[(size_t)((uint8_t*)a - g_pool_mem) / POOL_BLOCK_SIZE] = 1;
    *(void**)a = pool.free_list;      /* 再挂一次，形成自环 */
    pool.free_list = a;
    printf("  现在 free_list 头 = %p，它的 next = %p  -> %s\n",
           pool.free_list, *(void**)a, (pool.free_list == *(void**)a) ? "自环！" : "正常");
    void* x = pool_alloc(&pool);
    void* y = pool_alloc(&pool);
    printf("  连续 alloc 两次得到 %p 和 %p -> %s\n", x, y, (x == y) ? "同一块！两个对象共用内存" : "不同块");

    printf("\n=== 3) 有位图时，重复释放被拒绝 ===\n");
    pool_t p2; uint8_t* m2 = (uint8_t*)calloc(1, 64);
    pool_init(&p2, m2, 32, 2);
    void* q = pool_alloc(&p2);
    printf("  第一次 free: %d\n", pool_free(&p2, q));
    printf("  第二次 free: %d  <- 0 表示检测到重复释放\n", pool_free(&p2, q));
    free(m2);

    printf("\n=== 4) used 显示的占用 vs 实际链长 ===\n");
    printf("  p2: used=%zu chain=%zu\n", p2.used, chain_len(&p2));
    (void)b;
    return 0;
}
