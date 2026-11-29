#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* demo1_pool.c —— 简易固定块内存池 */
#define POOL_BLOCK_SIZE   32          /* 每块 32 字节 */
#define POOL_MEM_SIZE     512         /* 池共 512 字节 -> 16 块 */

typedef struct {
    uint8_t* mem;        /* 池起点 */
    size_t   block_size;
    size_t   block_count;
    void*    free_list;  /* 空闲链表头，节点就存放在空闲块内部 */
    size_t   used;       /* 已用块数 */
} pool_t;

_Static_assert(POOL_BLOCK_SIZE >= sizeof(void*), "块太小，存不下链表指针");
_Static_assert(POOL_BLOCK_SIZE % 8 == 0, "块大小要对齐");

static uint8_t g_pool_mem[POOL_MEM_SIZE];   /* 静态内存，链接期就确定占用 */

static void pool_init(pool_t* p, uint8_t* mem, size_t mem_size,
                      size_t block_size, size_t block_count) {
    p->mem         = mem;
    p->block_size  = block_size;
    p->block_count = block_count;
    p->used        = 0;
    p->free_list   = NULL;

    /* 把每个块的头部当地存 next 指针，倒着串成链表 */
    for (size_t i = block_count; i > 0; i--) {
        uint8_t* blk = mem + (i - 1) * block_size;
        *(void**)blk = p->free_list;
        p->free_list = blk;
    }
    (void)mem_size;
}

static void* pool_alloc(pool_t* p) {
    if (!p->free_list) return NULL;       /* 耗尽 */
    void* blk = p->free_list;
    p->free_list = *(void**)blk;          /* 取头，链表前移 */
    p->used++;
    return blk;
}

static int pool_free(pool_t* p, void* ptr) {
    if (!ptr) return 1;                                  /* free(NULL) 合法 */
    uintptr_t off = (uintptr_t)ptr - (uintptr_t)p->mem;
    if (off >= p->block_size * p->block_count) return 0; /* 不是池里的内存 */
    if (off % p->block_size) return 0;                   /* 不是块首 */
    *(void**)ptr = p->free_list;                         /* 头插回去 */
    p->free_list = ptr;
    p->used--;
    return 1;
}

static void pool_stats(const pool_t* p, const char* tag) {
    printf("%-24s used=%2zu/%zu  free_list=%p\n",
           tag, p->used, p->block_count, p->free_list);
}

int main(void) {
    pool_t pool;
    pool_init(&pool, g_pool_mem, POOL_MEM_SIZE, POOL_BLOCK_SIZE,
              POOL_MEM_SIZE / POOL_BLOCK_SIZE);
    pool_stats(&pool, "init");

    void* a = pool_alloc(&pool);
    void* b = pool_alloc(&pool);
    void* c = pool_alloc(&pool);
    pool_stats(&pool, "alloc 3 blocks");
    printf("  a=%p  b=%p  c=%p  step=%zu bytes\n",
           a, b, c, (size_t)((uint8_t*)b - (uint8_t*)a));

    printf("\n-- 空闲块开头存的是下一块的地址 --\n  block a 前 8 字节: ");
    uint8_t* blk = (uint8_t*)a;
    for (int i = 0; i < 8; i++) printf("%02X ", blk[i]);
    printf("\n");

    printf("\n-- free(b) 再 alloc 一次 --\n");
    pool_free(&pool, b);
    pool_stats(&pool, "after free(b)");
    void* d = pool_alloc(&pool);
    printf("  new=%p  old b=%p  same=%s  (LIFO reuse)\n",
           d, b, (d == b) ? "yes" : "no");

    printf("\n-- 非法释放被拒绝 --\n");
    int local = 0;
    printf("  pool_free(&local) = %d  (0=reject)\n", pool_free(&pool, &local));
    printf("  pool_free(a+1)    = %d  (0=reject)\n", pool_free(&pool, (uint8_t*)a + 1));

    printf("\n-- 直到耗尽 --\n");
    void* arr[64]; size_t n = 0;
    while ((arr[n] = pool_alloc(&pool)) != NULL) n++;
    pool_stats(&pool, "exhausted");
    printf("  got %zu blocks, allocation #%zu returned NULL\n", n, n + 1);
    return 0;
}
