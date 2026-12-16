#include <stdio.h>
#include <stdlib.h>

/* demo2_sorted_squares.c —— LeetCode 977：错误做法（原地返回入参） vs 正解（malloc + 双指针） */

/* 1) 错误做法：平方 + 冒泡交换，把入参数组当结果返回 */
int* sortedSquares_inplace(int* nums, int numsSize, int* returnSize) {
    for (int i = 0; i < numsSize; i++) nums[i] = nums[i] * nums[i];
    int t = 0;
    for (int a = 0; a < numsSize; a++) {
        for (int b = a + 1; b < numsSize; b++) {
            if (nums[a] > nums[b]) { t = nums[a]; nums[a] = nums[b]; nums[b] = t; }
        }
    }
    *returnSize = numsSize;
    return nums;                    /* 栈上的入参，判题器 free 它会崩 */
}

/* 2) 正解：双指针从两端往中间比，结果数组 malloc */
int* sortedSquares(int* nums, int numsSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (size_t)(numsSize ? numsSize : 1));
    if (!res) { *returnSize = 0; return NULL; }
    *returnSize = numsSize;
    int l = 0, r = numsSize - 1, k = numsSize - 1;
    while (l <= r) {
        int lv = nums[l] * nums[l];
        int rv = nums[r] * nums[r];
        if (lv > rv) { res[k--] = lv; l++; }
        else         { res[k--] = rv; r--; }
    }
    return res;
}

static void run2(int* a, int n, const char* t) {
    int rs = -1;
    int* r = sortedSquares(a, n, &rs);
    printf("%-18s returnSize=%d → ", t, rs);
    for (int i = 0; i < rs; i++) printf("%d ", r[i]);
    printf("\n");
    free(r);
}

int main(void) {
    int a1[5]={-4,-1,0,3,10}, b1[5]={-4,-1,0,3,10};
    int a2[5]={-7,-3,2,3,11}, b2[5]={-7,-3,2,3,11};
    int b3[1]={-5};
    int b4[2]={0,0};
    int rs;

    printf("--- 错误做法（原地返回入参）---\n");
    int* p = sortedSquares_inplace(a1, 5, &rs);
    printf("[-4,-1,0,3,10] → "); for (int i=0;i<rs;i++) printf("%d ", p[i]); printf("\n");
    p = sortedSquares_inplace(a2, 5, &rs);
    printf("[-7,-3,2,3,11] → "); for (int i=0;i<rs;i++) printf("%d ", p[i]); printf("\n");

    printf("--- 正解（malloc 新数组）---\n");
    run2(b1,5,"[-4,-1,0,3,10]");
    run2(b2,5,"[-7,-3,2,3,11]");
    run2(b3,1,"[-5]");
    run2(b4,2,"[0,0]");

    /* 下面这段故意演示：判题器拿到栈上地址去 free，会在 free 里崩掉 */
    printf("--- 模拟判题器 free() 返回值（它其实是栈上的入参）---\n");
    fflush(stdout);
    int a5[3]={-2,1,3};
    int* q = sortedSquares_inplace(a5, 3, &rs);
    free(q);
    printf("这行不会被执行到\n");
    return 0;
}
