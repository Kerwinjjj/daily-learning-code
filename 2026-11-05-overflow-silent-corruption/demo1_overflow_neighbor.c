/* demo1_overflow_neighbor.c —— 越界写为什么不立刻崩 */
#include <stdio.h>
#include <string.h>

typedef struct {
    int arr[4];      /* 偏移 0  */
    int neighbor;    /* 偏移 16，紧跟在后面 */
    int flag;        /* 偏移 20 */
} blob_t;

int main(void)
{
    blob_t b;
    memset(&b, 0, sizeof b);
    b.arr[0] = 1; b.arr[1] = 2; b.arr[2] = 3; b.arr[3] = 4;
    b.neighbor = 100;
    b.flag = 1;

    printf("sizeof(blob_t) = %zu，arr 占 0..15，neighbor 在 16\n\n", sizeof b);
    printf("越界前: arr = %d %d %d %d   neighbor = %d   flag = %d\n",
           b.arr[0], b.arr[1], b.arr[2], b.arr[3], b.neighbor, b.flag);

    b.arr[4] = 0x66;          /* 只越界一格，其余元素保持原值 */

    printf("越界后: arr = %d %d %d %d   neighbor = %d   flag = %d\n",
           b.arr[0], b.arr[1], b.arr[2], b.arr[3], b.neighbor, b.flag);
    printf("程序没崩、没报警、退出码 0 —— 但 neighbor 已经从 100 变成 %d\n",
           b.neighbor);

    if (b.flag == 1)
        printf("如果后面有代码靠 neighbor 做判断，现在会走到完全错误的分支\n");
    return 0;
}
