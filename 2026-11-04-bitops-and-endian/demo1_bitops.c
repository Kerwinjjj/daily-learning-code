/* demo1_bitops.c —— 寄存器封装、置位清位、W1C 坑、大小端 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* ============================================================
 * 1) 基本宏
 * ============================================================ */
#define BIT(n)          (1UL << (n))          /* 第 n 位为 1，其余 0 */
#define MASK(n)         (BIT(n) - 1)          /* 低 n 位全 1 */
#define SET_BIT(r, n)   ((r) |=  BIT(n))      /* 置位 */
#define CLR_BIT(r, n)   ((r) &= ~BIT(n))      /* 清位 */
#define TGL_BIT(r, n)   ((r) ^=  BIT(n))      /* 翻转 */
#define GET_BIT(r, n)   (((r) >> (n)) & 1U)   /* 取一位的值，结果是 0/1 */
/* 多字段修改：先按 mask 清空那几位，再填入新值 */
#define MODIFY_FIELD(r, mask, val) ((r) = ((r) & ~(mask)) | ((val) & (mask)))

/* ============================================================
 * 2) 寄存器封装：两种主流写法
 * ============================================================ */

/* 写法一：结构体映射（STM32 HAL / CMSIS 的做法） */
typedef struct {
    volatile uint32_t MODER;   /* 每 2 位管一个引脚的方向 */
    volatile uint32_t ODR;     /* 输出数据寄存器 */
    volatile uint32_t IDR;     /* 输入数据寄存器（只读） */
    volatile uint32_t BSRR;    /* 写 1 置位，写高位区 1 则清位 */
} fake_gpio_t;

static fake_gpio_t g_gpio;     /* 假装它位于 0x4002 0000 */

/* 写法二：宏按绝对地址访问（裸机常用） */
#define REG32(addr)  (*(volatile uint32_t *)(addr))

/* ---------- 打印 32 位二进制 ---------- */
static void print_bin(const char *tag, uint32_t v)
{
    printf("  %-12s ", tag);
    for (int i = 31; i >= 0; i--) {
        printf("%d", (v >> i) & 1U);
        if (i % 8 == 0 && i) printf(" ");
    }
    printf("  = 0x%08X\n", v);
}

/* ============================================================
 * 3) 模拟"写 1 清 0"的硬件状态寄存器
 * ============================================================ */
static uint32_t g_flag_reg;

/* 硬件行为：往某位写 1 -> 该位清零；写 0 -> 该位不变 */
static void hw_flag_write(uint32_t v)
{
    printf("    [硬件] 收到写入值 0x%08X，执行 flag &= ~写入值\n", v);
    g_flag_reg &= ~v;
}

/* ============================================================
 * 4) 大小端
 * ============================================================ */
static int is_little_union(void)
{
    union { uint32_t u; uint8_t b[4]; } x;
    x.u = 0x11223344u;
    return x.b[0] == 0x44;          /* 低字节排在低地址 = 小端 */
}

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define HOST_ENDIAN "小端(little-endian)"
#elif defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define HOST_ENDIAN "大端(big-endian)"
#else
#define HOST_ENDIAN "未知"
#endif

int main(void)
{
    /* ---------- 块 1：置位 / 清位 / 翻转 ---------- */
    printf("=== 1) 置位、清位、翻转、取位 ===\n");
    uint32_t r = 0;
    print_bin("初始", r);

    SET_BIT(r, 0);  SET_BIT(r, 3);  SET_BIT(r, 7);
    print_bin("置 0,3,7", r);

    CLR_BIT(r, 3);
    print_bin("清掉 3", r);

    TGL_BIT(r, 7);
    print_bin("翻转 7", r);

    printf("  GET_BIT(0)=%u  GET_BIT(1)=%u  GET_BIT(7)=%u\n",
           GET_BIT(r, 0), GET_BIT(r, 1), GET_BIT(r, 7));

    /* ---------- 块 2：一个寄存器塞多个字段 ---------- */
    printf("\n=== 2) 多字段修改：每 2 位一个引脚方向 ===\n");
    printf("  00=输入 01=输出 10=复用 11=模拟\n");
    uint32_t moder = 0;
    /* 把引脚 5 改成输出（01），其它引脚不动 */
    MODIFY_FIELD(moder, MASK(2) << (2 * 5), 1UL << (2 * 5));
    print_bin("MODER", moder);
    printf("  pin5 方向位 = %u\n", (moder >> 10) & 3U);

    /* 把引脚 5 改成复用（10） */
    MODIFY_FIELD(moder, MASK(2) << (2 * 5), 2UL << (2 * 5));
    print_bin("MODER", moder);
    printf("  pin5 方向位 = %u\n", (moder >> 10) & 3U);

    /* ---------- 块 3：结构体映射 vs 绝对地址 ---------- */
    printf("\n=== 3) 两种寄存器访问写法，效果完全一样 ===\n");
    REG32((uintptr_t)&g_gpio.ODR) = 0x00FF00F0UL;
    printf("  REG32(&ODR) 写入后，g_gpio.ODR = 0x%08X\n", g_gpio.ODR);
    g_gpio.ODR |= BIT(9);                    /* bit9 原本是 0，置位后应可见变化 */
    printf("  g_gpio.ODR |= BIT(9) 之后      = 0x%08X\n", g_gpio.ODR);
    printf("  sizeof(fake_gpio_t) = %zu（4 个 32 位寄存器）\n",
           sizeof(fake_gpio_t));

    /* ---------- 块 4：写 1 清 0 的坑 ---------- */
    printf("\n=== 4) 写 1 清 0（W1C）：&= ~BIT 在这里是错的 ===\n");
    g_flag_reg = 0xFF;
    printf("  初始 flag = 0x%02X（8 个标志全置位）\n", g_flag_reg);

    printf("  错误写法：想清 bit0，用 flag &= ~BIT(0)\n");
    hw_flag_write(g_flag_reg & ~BIT(0));     /* 读到 0xFF，写入 0xFE */
    printf("  结果 flag = 0x%02X  bit0 还是 1（因为写进去的是 0）\n\n",
           g_flag_reg);

    printf("  正确写法：直接写 BIT(0)\n");
    hw_flag_write(BIT(0));                    /* 写 1 到 bit0 */
    printf("  结果 flag = 0x%02X  bit0 被清掉了\n", g_flag_reg);

    /* ---------- 块 5：大小端 ---------- */
    printf("\n=== 5) 大小端 ===\n");
    printf("  编译期宏判断：这台机器是 %s\n", HOST_ENDIAN);

    union { uint32_t u; uint8_t b[4]; } x;
    x.u = 0x11223344u;
    printf("  union 运行期判断：%s（b[0] = 0x%02X）\n",
           is_little_union() ? "小端" : "大端", x.b[0]);
    printf("  0x11223344 在内存里：%02X %02X %02X %02X\n",
           x.b[0], x.b[1], x.b[2], x.b[3]);
    printf("  指针法读字节：");
    uint32_t v = 0x11223344u;
    const uint8_t *p = (const uint8_t *)&v;
    for (int i = 0; i < 4; i++) printf("%02X ", p[i]);
    printf("\n");

    float angle = 12.5f;
    const uint8_t *fp = (const uint8_t *)&angle;
    printf("  float 12.5f 在内存里：%02X %02X %02X %02X（这就是串口帧要发的 4 字节）\n",
           fp[0], fp[1], fp[2], fp[3]);

    /* ---------- 块 6：字节序转换 ---------- */
    printf("\n=== 6) 跨平台通信要显式约定字节序 ===\n");
    uint32_t val = 0x11223344u;
    uint32_t sw  = __builtin_bswap32(val);
    printf("  原值       0x%08X\n", val);
    printf("  翻转字节后 0x%08X\n", sw);
    printf("  小端机器发 0x%08X 时，线上字节顺序是 %02X %02X %02X %02X\n",
           val, ((uint8_t*)&val)[0], ((uint8_t*)&val)[1],
                ((uint8_t*)&val)[2], ((uint8_t*)&val)[3]);

    return 0;
}
