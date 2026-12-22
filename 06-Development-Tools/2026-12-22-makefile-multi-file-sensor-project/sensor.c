#include <stdio.h>       // 引入标准输入输出库
#include "sensor.h"      // 引入传感器头文件，使用其中的函数声明

// 定义一个静态全局变量，模拟传感器数据
static int sensor_value = 20;

// 传感器初始化函数
void sensor_init(void)
{
    printf("Sensor Init OK!\n");
    // 打印初始化成功信息
}

// 传感器数据读取函数
int sensor_read(void)
{
    sensor_value += 2;
    // 模拟传感器数据发生变化，每次增加 2

    return sensor_value;
    // 返回当前传感器数据
}
