/* demo1_bitfield.c —— 位域的两个硬限制：不能取地址、赋值超范围静默回绕 */
struct flags { unsigned ready : 1; unsigned mode : 2; };
int main(void) {
    struct flags f;
    unsigned* p = &f.ready;      /* 位域没有地址 */
    f.mode = 4;                  /* 2 位放不下 4：存进去是 0，只有警告 */
    return 0;
}
