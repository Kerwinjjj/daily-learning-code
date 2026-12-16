# 2026-11-06 · 四主题自测：一页跑完并核对期望值

`demo1_review.c` 把「内存四区 / 指针 / 结构体 / 内存池」四块的关键结论压在**一个程序**里，跑一次就能全部核对。数值对不上，说明记忆里有一条是错的。

```bash
gcc -std=c11 -Wall -Wextra -O2 demo1_review.c -o demo1
./demo1
```

## 期望值对照表

### 内存四区

```
int a            栈
int b            栈，与 a 相差 4 字节
static s_local   数据段（.bss）   ← 函数里的 static，不在栈
const int cg     只读段（.rodata）
"hello"          只读段（.rodata）
*hp(100 int)     堆
main             代码段
```

判据：静态/全局地址连成一片且远低于栈；栈最高；堆在中间。

### 指针步长

```
char*   +1 -> +1 字节
int*    +1 -> +4 字节
double* +1 -> +8 字节
int**   +1 -> +8 字节（指向前 8 字节的指针，不是 4！）
S1*     +1 -> +12 字节（跨整个结构体）
sizeof(arr) = 20   sizeof(p) = 8
&arr + 1 跨 20     arr + 1 跨 4
```

`int**` 那行是最高频错点：**步长看“去掉一个 `*` 之后剩下的类型”**。

### 结构体

| 类型 | sizeof | align |
|---|---|---|
| `S1{char,int,short}` | 12 | 4 |
| `S2{char,double}` | 16 | 8 |
| `S3{char,short,int}` | 8 | 4 |
| `S4{char,int,double}` | 16 | 8 |
| `S5{int,char}` | 8 | 4 |
| `Outer` | 16 | 4 |
| `packed` | 7 | 1 |
| `#pragma pack(1)` | 7 | 1 |
| `aligned(16)` | 16 | 16 |

位域：`unsigned` 版 4 字节 / `unsigned char` 版 1 字节 / `unsigned short` 版 2 字节；
`ready=1,mode=2,err=1,id=10` 的字节是 `AD 00 00 00`。

### 内存池

```
init 后:          used=0 链长=8  used+链长=8 成立
alloc 3 次:        地址升序，每块差 32
free(x[1]) 再 alloc: LIFO 复用
free(x[0]+1):     返回 0（不是块首）
free(栈地址):      返回 0
耗尽后 alloc:      NULL
```

## 三个“答不上来说明没吃透”的自问

1. `int** p; p+1` 跨几字节？ → **8**。答 4 就是把“指针自身大小”和“步长”混了。
2. `unsigned` 位域 8 位用满，sizeof 是几？ → **4**。分配单元是整个 4 字节。
3. `pool_free` 两道算术校验都过了，为什么还可能坏？ → 重复释放。地址合法 ≠ 这块现在该被释放。

## 怎么用

隔两周重跑一次，逐行对上面四块。哪一行和自己预期不一致，就回去翻对应那天的笔记。

## 这套自测覆盖不到的地方

- 编译链接四阶段与 Makefile（需真实多文件工程，看 2026-11-03）
- 位操作与大小端、`volatile` 优化（需看反汇编，看 2026-11-04）
