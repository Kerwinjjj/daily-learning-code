#include <stdio.h>       // 引入标准输入输出库
#include "sensor.h"      // 引入传感器头文件，使用其中的函数声明

int main(void)            // 主函数，程序从这里开始执行
{
    sensor_init();        // 调用传感器初始化函数

    while (1)             // 循环执行
    {
        int value = sensor_read();  // 读取传感器数据

        printf("Sensor Value: %d\n", value);
        // 打印传感器读取到的数据

        break;            // 本次实验只读取一次，然后退出循环
    }

    return 0;             // 程序正常结束
}
