// 亚博 twist_subscriber 的两轮改写版。配合原工程 car_motion.h 使用。
// 头文件中设 ROBOT_APB = ROBOT_WIDTH / 2.0f，长度单位为米。
#include "car_motion.h"

car_motion_t micro_car;

void Motion_Stop(uint8_t brake)
{
    Motor_Stop(brake);
}

// M1 左轮，M3 右轮。正角速度对应左转。
void Motion_Ctrl(float V_x, float V_y, float V_z)
{
    (void)V_y;
    const float left  = V_x - V_z * ROBOT_APB;
    const float right = V_x + V_z * ROBOT_APB;
    Motor_Set_Speed(left, 0.0f, right, 0.0f);
}

// 只使用实际接线的两个编码器，避免未接通道把平均速度拉低。
void Motion_Get_Speed(car_motion_t *car)
{
    float m1, m2, m3, m4;
    Motor_Get_Speed(&m1, &m2, &m3, &m4);
    car->Vx = (m1 + m3) / 2.0f;
    car->Vy = 0.0f;
    car->Wz = (m3 - m1) / (2.0f * ROBOT_APB);
}

void Motion_Ctrl_State(uint8_t state, float speed)
{
    if (speed < 0) speed = -speed;
    if (speed > 1.0f) speed = 1.0f;
    const float spin = speed * ROBOT_SPIN_SCALE;
    switch (state) {
    case MOTION_STOP:       Motion_Stop(STOP_COAST); break;
    case MOTION_BRAKE:      Motion_Stop(STOP_BRAKE); break;
    case MOTION_RUN:        Motion_Ctrl(speed, 0, 0); break;
    case MOTION_BACK:       Motion_Ctrl(-speed, 0, 0); break;
    case MOTION_LEFT:       Motion_Ctrl(speed, 0, spin); break;
    case MOTION_RIGHT:      Motion_Ctrl(speed, 0, -spin); break;
    case MOTION_SPIN_LEFT:  Motion_Ctrl(0, 0, spin); break;
    case MOTION_SPIN_RIGHT: Motion_Ctrl(0, 0, -spin); break;
    default: break;
    }
}
