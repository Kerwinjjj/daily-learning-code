/* demo2_rmw.c —— 证明 |= 是"读-改-写"，而 = 只有一条写 */
#include <stdint.h>

void or_bit(volatile uint32_t *reg)   { *reg |= 8u;  }   /* 置位 */
void clr_bit(volatile uint32_t *reg)  { *reg &= ~8u; }   /* 清位 */
void set_all(volatile uint32_t *reg)  { *reg = 8u;   }   /* 直接写 */
