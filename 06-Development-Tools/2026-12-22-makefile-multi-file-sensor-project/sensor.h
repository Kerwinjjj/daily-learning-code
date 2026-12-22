#ifndef SENSOR_H
// 检查 SENSOR_H 是否还没有定义

#define SENSOR_H
// 定义 SENSOR_H，防止头文件被重复包含

void sensor_init(void);
// 声明传感器初始化函数
// void 表示不需要返回值
// void 表示不需要传入参数

int sensor_read(void);
// 声明传感器读取函数
// int 表示函数返回一个整数
// void 表示不需要传入参数

#endif
// 结束条件编译
