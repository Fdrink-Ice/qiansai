#ifndef __USER_MPU6050__
#define __USER_MPU6050__
#include "main.h"
#include "inv_mpu.h"

uint8_t read_mpu6050id(void);
void mpu6050_init(void);
#define read_mpu6050 mpu_dmp_get_data 
uint8_t read_DMP_accel_gyro(short * accelx,short * accely,short * accelz,short * gyrox,short * gyroy,short * gyroz);

//读取原始值函数 具体实现请跳转
//第一个参数 存放三个short型的数组名，第二个参数用不到，传入NULL
//int mpu_get_accel_reg(short *data, unsigned long *timestamp)
//int mpu_get_gyro_reg(short *data, unsigned long *timestamp)

#endif

