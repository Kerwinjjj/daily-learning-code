# 第13次课-2轮小车模型的运动！

[返回课程目录](README.md) · 综合设计 I 课堂讲义正文（公开节选）

> 原文中的图示、附件和个人配置已省略。课堂示例与本项目的测试结果请分开阅读。

例程：/home/yahboom/esp/Samples/esp32\_samples/car\_motion

这个例程，包括了电机驱动、编码器读取，PID控制，以及4轮运动模型！

简单修改例程，小车设定0.5m/s的线速度前进1s，在2π/5 弧度/s的角速度原地转圈4s，在0.3m/s，2π/30 弧度/s的线速度+角速度组合运动3s。注意：直线和转圈的刹车控制语句Motion\_Stop(STOP\_COAST)被注释。下面是monitor打印的运行情况：

（运行截图）

……

    I (2457) MAIN: Read Motion:0.25, 0.00, -0.03

……

    I (6457) MAIN: Read Motion:0.00, 0.00, 0.63

……

    I (9457) MAIN: Read Motion:0.15, 0.00, 0.09

\<car\_motion-1.log\>

从图中可以看出

（1）实际线速度0.25m/s，0.63 弧度/s，比代码设置速度减半。运动模型问题？

（2）无论是线速度、角速度，在PID控制下，都有建立时间（一般稳定需要0.5s）。这个稳定时间，要影响行驶的实际距离。代码有刹车控制（停止、惯性），需要具体研究。

修改原来的运动模型为2驱模型。备份原来的代码：版本管理？代码回退?

   main/main.c 不修改

   components/car\_motion.c修改Motion\_Ctrl函数！

    // Control car motion by 2-driver model

    // Control car motion by 2-driver model

    void Motion_Ctrl(float V_x, float V_y, float V_z)

    {

    line\_v = V\_x;

    angular\_v = V\_z;

        speed_L1_setup = line_v - angular_v * ROBOT_APB;    //ROBOT_APB=0.115 m

                                       // turning with a radius R= line_v/angular_v

        speed_L2_setup = 0;

        speed_R1_setup = line_v + angular_v * ROBOT_APB;

                                       // turning with a radius R= line_v/angular_v

        speed_R2_setup = 0;

        Motor_Set_Speed(speed_L1_setup, speed_L2_setup, speed_R1_setup, speed_R2_setup);

    }

    // Control car motion by 2-driver model

    void Motion_Ctrl(float V_x, float V_y, float V_z)

    {

    line\_v = V\_x;

    angular\_v = V\_z;

        speed_L1_setup = line_v - angular_v * ROBOT_APB;    //ROBOT_APB=0.115 m

                                       // turning with a radius R= line_v/angular_v

        speed_L2_setup = 0;

        speed_R1_setup = line_v + angular_v * ROBOT_APB;

                                       // turning with a radius R= line_v/angular_v

        speed_R2_setup = 0;

        Motor_Set_Speed(speed_L1_setup, speed_L2_setup, speed_R1_setup, speed_R2_setup);

    }

    // Control car motion by 2-driver model

    // Control car motion by 2-driver model

    void Motion_Get_Speed(car_motion_t* car)

    {

        float speed_m1 = 0, speed_m2 = 0, speed_m3 = 0, speed_m4 = 0;

        Motor_Get_Speed(&speed_m1, &speed_m2, &speed_m3, &speed_m4);

        car->Vx = (speed_m1 + speed_m3 ) / 2.0f;    // for 2-driver

        car->Vy = 0;

        car->Wz = -(speed_m1 - speed_m3 ) / 2.0f / ROBOT_APB;   // for 2-driver

        if(car->Wz == 0) car->Wz = 0;

    }

    // Control car motion by 2-driver model

    void Motion_Get_Speed(car_motion_t* car)

    {

        float speed_m1 = 0, speed_m2 = 0, speed_m3 = 0, speed_m4 = 0;

        Motor_Get_Speed(&speed_m1, &speed_m2, &speed_m3, &speed_m4);

        car->Vx = (speed_m1 + speed_m3 ) / 2.0f;    // for 2-driver

        car->Vy = 0;

        car->Wz = -(speed_m1 - speed_m3 ) / 2.0f / ROBOT_APB;   // for 2-driver

        if(car->Wz == 0) car->Wz = 0;

    }

按照这个模型，若Motion\_Ctrl（Vx,0,Vz），小车应该做圆周运动：其角速度为Vz,半径为Vx/Vz

预计效果：（main.c） 小车设定0.5m/s的线速度前进1s，在2π/5 弧度/s的角速度原地转圈5s，在0.3m/s，2π/30 弧度/s运动应该是R=1.43m的半径，运动3s，转动1/10圈，36°

下面是monitor打印的运行情况：

（运行截图）

……

    I (2257) MAIN: Read Motion:0.50, 0.00, -0.06

    I (2357) MAIN: Read Motion:0.49, 0.00, 0.00

    I (2457) MAIN: Read Motion:0.51, 0.00, 0.00

……

    I (6257) MAIN: Read Motion:0.00, 0.00, 1.26

    I (6357) MAIN: Read Motion:-0.01, 0.00, 1.20

    I (6457) MAIN: Read Motion:-0.01, 0.00, 1.32

……

    I (9357) MAIN: Read Motion:0.30, 0.00, 0.19

    I (9457) MAIN: Read Motion:0.30, 0.00, 0.25

\<car\_motion-2.log\>

课后：

与实际运行对比，发行线速度正常，但角速度不正常。检查原因，应该是代码中使用的小车两个轮子的距离一半（W/2）这个与实际不符合。

测量一下，W/2=0.065 m （测量）

修改代码，原地转圈2π(一圈)，方便检查！

终极修改代码1，速度0.5m/s前进1m（2s），半径0.1m右转半圈（若线速度0.5m/s，则角0.4/0.2 = 2弧度/s，运行时间3.1415926/2=1.571 s），再在前进1m，半径0.1m右转半期，再前进1m，应该回到起点。  线速度有点快，转弯不到半圈？

终极修改代码2，速度0.3m/s前进0.9m（3s），半径0.2m左转半圈（若线速度0.2m/s，则角0.2/0.2 = 1弧度/s，运行时间3.1415926/1=3.14 s），再在前进0.9m，半径0.2m左转半圈，应该回到起点。  重复2次？有偏移？

\< car\_motion.zip\>
