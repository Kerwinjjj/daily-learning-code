/* demo3_volatile.c —— 缺少 volatile 时，编译器会把"反复读寄存器"优化掉 */
#include <stdint.h>

uint32_t          g_plain;   /* 普通全局变量，编译器认为它不会自己变 */
volatile uint32_t g_vol;     /* 告诉编译器：每次都必须真的去读 */

int wait_plain(void) { while ((g_plain & 1u) == 0) { } return 1; }
int wait_vol(void)   { while ((g_vol   & 1u) == 0) { } return 1; }
