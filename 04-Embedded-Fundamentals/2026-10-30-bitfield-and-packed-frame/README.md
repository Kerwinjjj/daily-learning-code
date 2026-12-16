# 2026-10-30 · 位域（bit-field）与 packed 串口帧

## 今天学了什么

1. 位域的分配单元由**基本类型**决定，不是"用了几个位就占几个字节"
2. 位域的两个硬限制：不能取地址、赋值超范围会静默回绕
3. `__attribute__((packed))` 把结构体压到无填充，代价是非对齐访问

## demo1_bitfield.c：位域的两个限制

```bash
gcc -Wall -Wextra demo1_bitfield.c -o demo1
```

编译会报两条错，这就是位域的骨头：

```
error: cannot take address of bit-field 'ready'
warning: overflow in conversion from 'int' to 'unsigned int:2' changes value from '4' to '0'
```

- `&f.ready` 没有意义：位域可能跨字节、和邻居共享分配单元，CPU 没有"位地址"
- `f.mode = 4` 而 `mode` 只有 2 位 → 存进去的是 0，**不报错只报警告**

## 位域到底占几个字节

```c
struct BF_u  { unsigned      ready:1, mode:2, err:1, id:4; };   /* sizeof = 4 */
struct BF_uc { unsigned char ready:1, mode:2, err:1, id:4; };   /* sizeof = 1 */
struct BF_us { unsigned short ready:1, mode:2, err:1, id:4; };  /* sizeof = 2 */
```

四个字段共 8 位，但 `unsigned` 版本占 **4 字节** —— 因为整个分配单元就是 4 字节，只用了 8 位、浪费 24 位。想真省到 1 字节，必须把基本类型换成 `unsigned char`。

实测 `ready=1, mode=2, err=1, id=10` 的 4 字节内容：

```
AD 00 00 00
bit0=ready(1)  bit1..2=mode(10b)  bit3=err(1)  bit4..7=id(1010b)
```

低位先放，但**位序没有标准保证**，换编译器/换架构就可能变。

## demo2_uart_frame.c：packed 串口帧

```c
typedef struct {
    uint8_t  header;      /* offset 0 */
    float    angle;       /* offset 1 ← 非对齐 */
    uint16_t checksum;    /* offset 5 */
} __attribute__((packed)) uart_frame_t;
```

不加 packed 是 12 字节，加了是 7 字节。实测输出：

```
sizeof = 7，offset(header)=0 offset(angle)=1 offset(checksum)=5
angle = 12.5f 的内存字节：00 00 48 41
整帧：AA 00 00 48 41 33 01
checksum = 0x0133
```

`12.5f → 00 00 48 41` 是因为 x86 和 STM32 都是小端（`12.5 = 0x41480000`）。

## 两个坑

1. **packed 结构里取成员地址会非对齐**，gcc 报 `taking address of packed member ... may result in an unaligned pointer value`；Cortex-M0 上直接解引用会 HardFault。解析一律 `memcpy` 到局部变量。
2. **`__attribute__((packed))` 压不动位域**：位域结构加 packed 仍是 4 字节（只是 align 变 1），只能改基本类型。

## 口述题

- 为什么 `struct { unsigned a:1; ... }` 四个小位域是 4 字节？→ 分配单元是 `unsigned` 的 4 字节。
- 协议帧为什么不用位域而用 `mask + shift`？→ 位序不可移植、不能取地址。
- packed 结构体什么时候安全、什么时候危险？→ 读写成员安全（编译器拆字节），取成员地址危险。
