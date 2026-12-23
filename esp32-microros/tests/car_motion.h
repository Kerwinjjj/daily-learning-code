// 仅供主机测试，不能复制到固件目录
#include <stdint.h>
#define ROBOT_APB (0.135f / 2.0f)
#define ROBOT_SPIN_SCALE 5.0f
enum { MOTION_STOP, MOTION_RUN, MOTION_BACK, MOTION_LEFT, MOTION_RIGHT,
       MOTION_SPIN_LEFT, MOTION_SPIN_RIGHT, MOTION_BRAKE };
enum { STOP_COAST, STOP_BRAKE };
typedef struct { float Vx, Vy, Wz; } car_motion_t;
void Motor_Set_Speed(float, float, float, float);
void Motor_Get_Speed(float *, float *, float *, float *);
void Motor_Stop(uint8_t);
void Motion_Ctrl(float, float, float);
void Motion_Get_Speed(car_motion_t *);
