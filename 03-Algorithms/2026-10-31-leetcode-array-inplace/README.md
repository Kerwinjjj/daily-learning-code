# 2026-10-31 · LeetCode 数组原地修改五题

## 今天学了什么

这类题（删除/去重/移动）共性只有一条：**写指针**。`i` 负责读，`k` 负责写，`k` 永远不超过 `i`，所以原地写不会盖掉还没读的元素。

```c
int k = 0;
for (int i = 0; i < n; i++)
    if (满足条件) nums[k++] = nums[i];
return k;
```

## demo1_remove_duplicates.cpp：LC26

```bash
g++ -Wall demo1_remove_duplicates.cpp -o demo1
```

要点：`k` 从 1 起（第一个元素天然保留），比较对象是 `nums[k-1]` 而不是 `nums[i-1]`。

实测：`[0,0,1,1,1,2,2,3,3,4]` → `k = 5`，前 5 个是 `0 1 2 3 4`。

## demo2_sorted_squares.c：LC977（两次踩坑）

坑 1：**平方后排序用了冒泡交换，交换方向写反**——实测 `[-7,-3,2,3,11]` 输出 `9 4 9 121 49`（没排好）。

坑 2：**把入参 `nums` 当结果返回**。LeetCode 的 C 版判题器会 `free` 返回值，而 `nums` 是栈上的：

```
退出码 0xC0000374（HEAP_CORRUPTION）
```

正解：双指针从两端比，取平方大的倒着填，结果数组 `malloc`：

```c
int *res = malloc(sizeof(int) * (size_t)(numsSize ? numsSize : 1));
if (!res) { *returnSize = 0; return NULL; }
```

实测四组输入全对：`[-4,-1,0,3,10] → 0 1 9 16 100`、`[-7,-3,2,3,11] → 4 9 9 49 121`、`[-5] → 25`、`[0,0] → 0 0`。

## 其他三题的一句话记法

| 题 | 记法 |
|---|---|
| LC27 移除元素 | 同 26，条件换成 `nums[i] != val` |
| LC283 移动零 | 先把非零搬前面，尾巴 `for (; k < n; k++) nums[k] = 0;` |
| LC88 合并有序数组 | **从后往前**填，`nums2` 剩下的一定要补完，`nums1` 剩余的已在原位 |

## 四个自己踩过的坑

1. `while (val == nums[i])` 内层搬移不带边界 → 末尾元素等于 val 时死循环（`i < numsSize` 每轮要重新求值）
2. `nums[numsSize]` 越界写（应为 `numsSize-1`）
3. `sizeof(vector)` 不等于元素数（C++ 里用 `nums.size()`）
4. 空数组时 `nums.size()-1` 是 `size_t` 下溢，变天文数字

## 口述题

- LC977 为什么必须 malloc？→ 返回的是新数组，判题器会 free；返回入参就是 free 栈地址。
- LC88 为什么要倒着填？→ 正着填会盖掉 nums1 里还没比较的元素。
- LC26 的 k 为什么从 1 开始？→ 第一个元素无需比较，天然保留。
