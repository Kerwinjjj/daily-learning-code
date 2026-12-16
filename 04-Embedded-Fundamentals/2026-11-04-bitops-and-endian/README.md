# 2026-11-04 · 位操作、volatile 与大小端

## 位操作基础宏

```c
#define BIT(n)          (1UL << (n))
#define MASK(n)         (BIT(n) - 1)
#define SET_BIT(r, n)   ((r) |=  BIT(n))
#define CLR_BIT(r, n)   ((r) &= ~BIT(n))
#define TGL_BIT(r, n)   ((r) ^=  BIT(n))
#define GET_BIT(r, n)   (((r) >> (n)) & 1U)
#define MODIFY_FIELD(r, mask, val) ((r) = ((r) & ~(mask)) | ((val) & (mask)))
```

`MODIFY_FIELD` 里 `(val) & (mask)` 不能省，否则超范围的值会溢出到相邻字段。

## demo1_bitops.c：寄存器封装与 W1C

```bash
gcc -Wall -Wextra demo1_bitops.c -o demo1
```

两种寄存器访问写法（字节、行为完全一样）：

```c
typedef struct { volatile uint32_t MODER, ODR, IDR, BSRR; } fake_gpio_t;
#define REG32(addr) (*(volatile uint32_t *)(addr))
```

实测：置 0/3/7 → `0x00000089`；清 3 → `0x00000081`；翻转 7 → `0x00000001`；
`MODIFY_FIELD` 把 pin5 设 01 → `0x00000400`，设 10 → `0x00000800`；`sizeof(fake_gpio_t) = 16`。

### 最大的坑：W1C（写 1 清 0）

硬件规定标志位“写 1 清 0，写 0 无效”，所以通用 `CLR_BIT` 在这里是**错的**：

```
flag = 0xFF
用 flag &= ~BIT(0)（实际写入 0xFE，bit0 是 0） -> 结果仍是 0x01，bit0 没清掉
直接写 BIT(0)（写入 0x01，bit0 是 1）        -> 结果 0x00，清掉
```

手册里看到 `rc_w1` / `write 1 to clear` 就要单独写一个清标志函数。

## demo2_rmw.c：读改写不原子

```c
void or_bit(volatile uint32_t *reg) { *reg |= 8u; }   /* 读-改-写 */
void set_all(volatile uint32_t *reg) { *reg = 8u; }   /* 纯写 */
```

x86 反汇编：

```
or_bit:   orl  $0x8,(%rcx)     ← 单条（内存操作数）
set_all:  movl $0x8,(%rcx)     ← 纯写一条
```

**但 Cortex-M 上是三条**：`LDR` → `ORR` → `STR`，中间可被中断打断。ISR 与主循环同时 `|=` 同一寄存器会丢更新。解法：临界区，或用 BSRR 这种“写 1 置位/写 1 清位”的硬件寄存器。

## demo3_volatile.c：循环被优化掉

```c
uint32_t          g_plain;   /* 普通 */
volatile uint32_t g_vol;     /* 每次都真读 */
int wait_plain(void) { while ((g_plain & 1u) == 0) { } return 1; }
int wait_vol(void)   { while ((g_vol   & 1u) == 0) { } return 1; }
```

`-O2` 反汇编对比：

| 版本 | 行为 |
|---|---|
| 无 `volatile` | 只 `testb` 一次，`je` **往前跳**（循环被删） |
| 有 `volatile` | `je` **回跳到自身**，每轮重新读内存 |

所以等标志、中断改变量、DMA 缓冲必须 `volatile`；但它**不保证原子性、不保证顺序**。

## 大小端

```
uint32_t v = 0x11223344   ->  内存字节 44 33 22 11（小端）
float    f = 12.5f        ->  内存字节 00 00 48 41（12.5 = 0x41480000）
```

三种判断法：union / 指针读首字节 / 编译期 `__BYTE_ORDER__`（最推荐）。翻转用 `__builtin_bswap32`：`0x11223344 → 0x44332211`。

**结论：不许假设字节序**。x86 和 STM32 都是小端，但协议里必须写清楚，换大端 MCU / 网络字节序就要翻。

## 口述题

- 为什么 `|=` 在寄存器上危险？→ 读-改-写三步，不是原子操作。
- W1C 寄存器用什么清标志？→ 直接写 1，不能用 `&= ~BIT`。
- `volatile` 保证什么、不保证什么？→ 保证不被优化掉；不保证原子、不保证顺序。
