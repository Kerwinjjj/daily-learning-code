/*
 * seg.c —— 段错误（SIGSEGV）最小复现样例
 *
 * 编译：gcc -g -Wall -O0 seg.c -o seg
 * 调试：gdb ./seg  然后 run / bt / p p
 */

#include <stdio.h>

int main(void)
{
    int *p = NULL;   /* p 指向地址 0，属于用户态禁止访问的地址 */
    *p = 100;        /* 解引用空指针 → 内核发送 SIGSEGV，程序崩溃 */
    return 0;
}
