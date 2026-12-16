/* demo1_review.c —— C 语言底层四主题复习自测（内存四区 / 指针 / 结构体 / 内存池） */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* ========== A. 用于观察段的全局/静态对象 ========== */
int          g_init  = 42;      /* .data  D */
int          g_zero;            /* .bss   B */
const int    cg      = 7;       /* .rodata R */
static int   s_init  = 1;       /* .data  d */
static int   s_zero;            /* .bss   b */
volatile int v_flag;            /* .bss   B */

/* ========== C. 结构体族 ========== */
struct S1 { char c; int i; short s; };
struct S2 { char c; double d; };
struct S3 { char c; short s; int i; };
struct S4 { char c; int i; double d; };
struct S5 { int i; char c; };
struct Inner { char c; int i; };
struct Outer { char c; struct Inner in; short s; };

struct P1 { char c; int i; short s; } __attribute__((packed));
#pragma pack(push, 1)
struct P2 { char c; int i; short s; };
#pragma pack(pop)
struct AL { char c; } __attribute__((aligned(16)));

struct BF_u  { unsigned       ready:1; unsigned       mode:2; unsigned       err:1; unsigned       id:4; };
struct BF_uc { unsigned char  ready:1; unsigned char  mode:2; unsigned char  err:1; unsigned char  id:4; };
struct BF_us { unsigned short ready:1; unsigned short mode:2; unsigned short err:1; unsigned short id:4; };

/* ========== D. 简易固定块池 ========== */
#define BLK 32
#define CNT 8
typedef struct { uint8_t *mem; size_t bs, n; void *fl; size_t used; } pool_t;
static uint8_t gmem[BLK * CNT];

static void pinit(pool_t *p)
{
    p->mem = gmem; p->bs = BLK; p->n = CNT; p->used = 0; p->fl = NULL;
    for (size_t i = p->n; i > 0; i--) {
        uint8_t *b = gmem + (i - 1) * p->bs;
        *(void **)b = p->fl;
        p->fl = b;
    }
}
static void *palloc(pool_t *p)
{
    if (!p->fl) return NULL;
    void *b = p->fl;
    p->fl = *(void **)b;
    p->used++;
    return b;
}
static int pfree(pool_t *p, void *q)
{
    if (!q) return 1;
    uintptr_t off = (uintptr_t)q - (uintptr_t)p->mem;
    if (off >= p->bs * p->n) return 0;
    if (off % p->bs) return 0;
    *(void **)q = p->fl;
    p->fl = q;
    p->used--;
    return 1;
}
static size_t plen(const pool_t *p)
{
    size_t k = 0;
    for (void *c = p->fl; c; c = *(void **)c) k++;
    return k;
}

/* ========== 工具 ========== */
static void dump(const char *tag, const void *b, size_t n)
{
    const uint8_t *u = (const uint8_t *)b;
    printf("  %-14s ", tag);
    for (size_t i = 0; i < n; i++) printf("%02X ", u[i]);
    printf("\n");
}

/* 函数指针 */
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
typedef int (*binop_t)(int, int);

/* 二级指针 */
static void alloc_ok(int **out, int v) { static int box; box = v; *out = &box; }

int main(void)
{
    printf("========== A. 内存四区 ==========\n");
    int a = 1, b = 2;
    static int s_local = 3;
    int *hp = (int *)malloc(sizeof(int) * 100);
    *hp = 4;

    printf("  %-16s %p   <- 栈（局部）\n", "int a", (void *)&a);
    printf("  %-16s %p   <- 栈，与 a 相差 %ld 字节\n", "int b", (void *)&b,
           (long)((uintptr_t)&a > (uintptr_t)&b ? (uintptr_t)&a - (uintptr_t)&b
                                                : (uintptr_t)&b - (uintptr_t)&a));
    printf("  %-16s %p   <- 数据段（.data, static）\n", "static s_init", (void *)&s_init);
    printf("  %-16s %p   <- 数据段（.bss, static）\n", "static s_zero", (void *)&s_zero);
    printf("  %-16s %p   <- 数据段（.bss, static 局部）\n", "static s_local", (void *)&s_local);
    printf("  %-16s %p   <- 数据段（.data）\n", "int g_init", (void *)&g_init);
    printf("  %-16s %p   <- 数据段（.bss）\n", "int g_zero", (void *)&g_zero);
    printf("  %-16s %p   <- 只读数据段（.rodata）\n", "const int cg", (void *)&cg);
    printf("  %-16s %p   <- 只读数据段（字符串字面量）\n", "\"hello\"", (void *)"hello");
    printf("  %-16s %p   <- 堆（malloc）\n", "*hp(100 int)", (void *)hp);
    printf("  %-16s %p   <- 代码段（函数）\n", "main", (void *)main);
    free(hp);

    printf("\n  --> 静态/全局都在低地址连续区；栈最高；堆在中间且随分配变化\n");
    printf("  --> static 局部变量 = 换了存储期的局部名字，地址在数据段，不在栈\n");
    printf("  --> const 全局在只读段，写它 = 段错误；const 局部仍在栈，只是编译器不让写\n");

    printf("\n========== B. 指针 ==========\n");
    printf("  指针自身一律 %zu 字节，步长由所指类型决定：\n", sizeof(void *));
    {
        char     c;  char     *pc  = &c;
        int      i;  int      *pi  = &i;
        double   d;  double   *pd  = &d;
        int     *pp0; int     **pp = &pp0;
        struct S1 s; struct S1 *ps = &s;

        printf("    char*   +1 -> %+ld 字节\n", (long)((uintptr_t)(pc + 1) - (uintptr_t)pc));
        printf("    int*    +1 -> %+ld 字节\n", (long)((uintptr_t)(pi + 1) - (uintptr_t)pi));
        printf("    double* +1 -> %+ld 字节\n", (long)((uintptr_t)(pd + 1) - (uintptr_t)pd));
        printf("    int**   +1 -> %+ld 字节（指向前 8 字节的指针，不是 4！）\n",
               (long)((uintptr_t)(pp + 1) - (uintptr_t)pp));
        printf("    S1*     +1 -> %+ld 字节（跨整个结构体）\n",
               (long)((uintptr_t)(ps + 1) - (uintptr_t)ps));
        printf("    void*   不能 +1（gcc 按扩展当 1 字节，标准里是错误）\n");
    }

    printf("\n  数组 vs 指针：\n");
    {
        int arr[5] = {1, 2, 3, 4, 5};
        int *p = arr;
        printf("    sizeof(arr) = %zu（整个数组）\n", sizeof arr);
        printf("    sizeof(p)   = %zu（就是个指针，传参退化后也是这个值）\n", sizeof p);
        printf("    &arr + 1 跨 %ld 字节；arr + 1 跨 %ld 字节\n",
               (long)((uintptr_t)(&arr + 1) - (uintptr_t)&arr),
               (long)((uintptr_t)(arr + 1) - (uintptr_t)arr));
        printf("    arr[2]=%d  *(arr+2)=%d  p[2]=%d  *(p+2)=%d  —— 四种写法完全等价\n",
               arr[2], *(arr + 2), p[2], *(p + 2));
    }

    printf("\n  二级指针（能改调用方的指针本身）：\n");
    {
        int *out = NULL;
        alloc_ok(&out, 99);
        printf("    alloc_ok(&out, 99) 之后 *out = %d\n", *out);
    }

    printf("\n  函数指针与回调：\n");
    {
        int (*fp)(int, int) = add;              /* 不带 & 也对，函数名退化 */
        binop_t tab[2] = {add, mul};             /* typedef 让数组好写 */
        printf("    fp(2,3) = %d ；tab[1](2,3) = %d ；(*fp)(2,3) = %d\n",
               fp(2, 3), tab[1](2, 3), (*fp)(2, 3));
        printf("    sizeof(fp) = %zu（指针），sizeof(add) 非法（函数无大小）\n", sizeof fp);
    }

    printf("\n========== C. 结构体 ==========\n");
    printf("  %-12s %-6s %-7s\n", "类型", "sizeof", "align");
    printf("  %-12s %-6zu %-7zu\n", "S1{c,i,s}", sizeof(struct S1), _Alignof(struct S1));
    printf("  %-12s %-6zu %-7zu\n", "S2{c,d}", sizeof(struct S2), _Alignof(struct S2));
    printf("  %-12s %-6zu %-7zu\n", "S3{c,s,i}", sizeof(struct S3), _Alignof(struct S3));
    printf("  %-12s %-6zu %-7zu\n", "S4{c,i,d}", sizeof(struct S4), _Alignof(struct S4));
    printf("  %-12s %-6zu %-7zu\n", "S5{i,c}", sizeof(struct S5), _Alignof(struct S5));
    printf("  %-12s %-6zu %-7zu\n", "Outer", sizeof(struct Outer), _Alignof(struct Outer));
    printf("  %-12s %-6zu %-7zu\n", "P1 packed", sizeof(struct P1), _Alignof(struct P1));
    printf("  %-12s %-6zu %-7zu\n", "P2 pragma1", sizeof(struct P2), _Alignof(struct P2));
    printf("  %-12s %-6zu %-7zu\n", "AL aligned16", sizeof(struct AL), _Alignof(struct AL));

    printf("\n  S1 的成员偏移：c=%zu i=%zu s=%zu（c 后补 3 字节才能放 int）\n",
           offsetof(struct S1, c), offsetof(struct S1, i), offsetof(struct S1, s));
    printf("  P1 的成员偏移：c=%zu i=%zu s=%zu（packed 无填充）\n",
           offsetof(struct P1, c), offsetof(struct P1, i), offsetof(struct P1, s));

    printf("\n  位域（分配单元由基本类型决定）：\n");
    printf("    unsigned      : sizeof=%zu align=%zu\n", sizeof(struct BF_u), _Alignof(struct BF_u));
    printf("    unsigned char : sizeof=%zu align=%zu\n", sizeof(struct BF_uc), _Alignof(struct BF_uc));
    printf("    unsigned short: sizeof=%zu align=%zu\n", sizeof(struct BF_us), _Alignof(struct BF_us));
    {
        struct BF_u f;
        memset(&f, 0, sizeof f);
        f.ready = 1; f.mode = 2; f.err = 1; f.id = 10;   /* 1 | 2<<1 | 1<<3 | 10<<4 = 0xAD */
        dump("BF_u 字节", &f, sizeof f);
        printf("    位序：低位先放 ready；0xAD = 1010 1101\n");
        printf("    bit0=ready(1)  bit1..2=mode(10b=2)  bit3=err(1)  bit4..7=id(1010b=10)\n");
        printf("    &f.ready 会报错：cannot take address of bit-field\n");
    }

    printf("\n========== D. 内存池 ==========\n");
    {
        pool_t pool;
        pinit(&pool);
        printf("  init 之后: used=%zu 链长=%zu  used+链长=%zu == %d ? %s\n",
               pool.used, plen(&pool), pool.used + plen(&pool),
               CNT, (pool.used + plen(&pool) == (size_t)CNT) ? "成立" : "不成立");

        void *x[3];
        for (int i = 0; i < 3; i++) x[i] = palloc(&pool);
        printf("  连续 alloc 3 次: %p %p %p（地址升序，每块差 %d）\n",
               x[0], x[1], x[2], BLK);
        printf("  此时 used=%zu 链长=%zu  used+链长=%zu\n", pool.used, plen(&pool), pool.used + plen(&pool));

        int ok1 = pfree(&pool, x[1]);
        void *re = palloc(&pool);
        printf("  free(x[1]) 返回 %d，再 alloc 拿到 %p（LIFO，复用刚释放的那块）\n",
               ok1, re);
        printf("  释放非块首 (x[0]+1) 返回 %d（被拒绝）\n", pfree(&pool, (uint8_t *)x[0] + 1));
        printf("  释放栈地址返回 %d（被拒绝）\n", pfree(&pool, (void *)&a));

        pool.used = 0; pool.fl = NULL; pinit(&pool);
        for (int i = 0; i < CNT; i++) palloc(&pool);
        printf("  耗尽后 alloc 再要一次: %p（NULL = 上限可见、时机可预测）\n", palloc(&pool));
    }

    return 0;
}
