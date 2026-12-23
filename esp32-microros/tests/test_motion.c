#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "car_motion.h"

static float left, right;

void Motor_Set_Speed(float a, float b, float c, float d)
{
    assert(b == 0 && d == 0);
    left = a;
    right = c;
}

void Motor_Get_Speed(float *a, float *b, float *c, float *d)
{
    *a = left;
    *c = right;
    *b = *d = 9; // 人为加入无效反馈，确认正解忽略它
}

void Motor_Stop(uint8_t brake) { (void)brake; left = right = 0; }

static void check(float v, float w, float l, float r)
{
    car_motion_t car;
    Motion_Ctrl(v, 0, w);
    assert(fabsf(left-l) < 1e-6f && fabsf(right-r) < 1e-6f);
    Motion_Get_Speed(&car);
    assert(fabsf(car.Vx-v) < 1e-6f && car.Vy == 0 && fabsf(car.Wz-w) < 1e-6f);
}

int main(void)
{
    check(0, 0, 0, 0);
    check(.1f, 0, .1f, .1f);
    check(-.1f, 0, -.1f, -.1f);
    check(0, 1, -.0675f, .0675f);
    check(.2f, 1, .1325f, .2675f);
    check(.2f, -1, .2675f, .1325f);
    puts("6 motion cases passed");
}
