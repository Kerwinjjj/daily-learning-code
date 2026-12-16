# 2026-11-01 · 手写固定块内存池

## 为什么不用 malloc

嵌入式上 malloc 有三个问题：

1. **耗时不可控**（可能要遍历一遍空闲块）
2. **失败时机不可控**（取决于历史碎片形状，见 demo 尾部实验）
3. **堆碎片**跑久了无法回收大块

固定块池的思路：一开始就把一块静态内存切成 N 个等宽块，空闲块用**块内前 8 字节**当链表指针串起来。alloc = 摘链表头，free = 头插回去，**都是 O(1)，不遍历**。

## demo1_pool.c：基础版

```bash
gcc -Wall -Wextra demo1_pool.c -o demo1
```

结构：

```c
typedef struct {
    uint8_t* mem;        /* 池起点 */
    size_t   block_size; /* 每块 32 字节 */
    size_t   block_count;/* 512/32 = 16 块 */
    void*    free_list;  /* 空闲链表头，节点就存在空闲块内部 */
    size_t   used;
} pool_t;
```

核心一句：

```c
*(void**)blk = p->free_list;   /* 往块首 8 字节写一个指针 */
p->free_list = blk;            /* 自己变成新链表头 */
```

## 必须背下来的不变量

\[ \text{used} + \text{链长} = \text{block\_count} \]

实测 `init` 后 `0 + 16 = 16`，`alloc 3` 后 `3 + 13 = 16`，`free(b)` 后 `2 + 14 = 16`。不成立就说明有块被分配两次或丢了。

## 实测输出要点

```
init                      used= 0/16
alloc 3 blocks            used= 3/16
  a..b step = 32 bytes
free(b) 再 alloc          same = yes（LIFO 复用刚释放的那块）
pool_free(&local) = 0     栈地址被拒
pool_free(a+1)    = 0     非块首被拒
耗尽后第 17 次           NULL
```

## demo2_pool_bitmap.c：修掉重复释放

基础版有一个致命缺陷：**同一个指针 free 两次，两次都返回 1**。后果：

```
链表头 = x，它自己的 next = x   → 自环
再 alloc 两次 → 同一个地址，两个对象共用内存
used 减到 0 以下 → 回绕成 18446744073709551615
```

修法：加一层占用位图，free 前先问"这块现在到底在用没用"：

```c
size_t idx = (size_t)off / p->block_size;
if (!p->in_use[idx]) return 0;   /* 双重释放防护 */
p->in_use[idx] = 0;
```

实测：第一次 free 返回 1，第二次返回 0。

## 三个易错点

1. **块数不要交给调用方传**，要自己算 `mem_size / block_size`，否则容易块数 × 块大小 > 池大小，越界
2. **块大小必须 ≥ `sizeof(void*)` 且对齐**，用 `_Static_assert` 卡死
3. **不是线程/中断安全的**：`读头 → 写块首 → 写头 → 减 used` 四步，中断插进来就坏

## 口述题

- 空闲块的 next 存在哪？→ 块内前 8 字节（overlay），分配后就是用户数据。
- 为什么 alloc 是 O(1)？→ 只摘链表头，不遍历。
- 池的失败时机为什么可控？→ 失败只取决于"现在还剩几块"，与释放顺序无关。
- used 为什么要和链长对一下？→ 这是最便宜的自检，不等就说明账本早乱了。
