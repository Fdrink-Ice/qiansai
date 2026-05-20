#include "main.h"
#include "usart.h"
#include "gpio.h"
#include "stdio.h"
#include "iic.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
/*
cubemx配置
配置两根GPIO为正常IIC通信引脚 调整iic.h中引脚宏定义

导入mpu6050所需文件

*/

uint8_t read_mpu6050id(void)
{
	uint8_t recv = 0x00;
	IICSoft_ReadBuffer(0x68,0x75,1,&recv);
	if (recv == 0x68)
	{
		printf("mpu6050 ID Read: OK at 0x68\r\n");
	}
	else
	{
		printf("Err mpu id:0x%x\r\n", recv);
	}
	return recv;
}

void mpu6050_init(void)
{
	while (mpu_dmp_init())
	{
		HAL_Delay(200); 
    }
}



/*
读取数据函数 read_mpu6050
#define read_mpu6050 mpu_dmp_get_data 
函数原型
//得到dmp处理后的数据(注意,本函数需要比较多堆栈,局部变量有点多)
//pitch:俯仰角 精度:0.1°   范围:-90.0° <---> +90.0°
//roll:横滚角  精度:0.1°   范围:-180.0°<---> +180.0°
//yaw:航向角   精度:0.1°   范围:-180.0°<---> +180.0°
//返回值:0,正常
//    其他,失败
u8 mpu_dmp_get_data(float *pitch, float *roll, float *yaw)
*/


uint8_t read_DMP_accel_gyro(short * accelx,short * accely,short * accelz,short * gyrox,short * gyroy,short * gyroz)
{
	unsigned long sensor_timestamp;
    short gyro[3], accel[3], sensors;
    unsigned char more;
    long quat[4];
    if (dmp_read_fifo(gyro, accel, quat, &sensor_timestamp, &sensors, &more))
        return 1;
	*accelx=accel[0];
	*accely=accel[1];
	*accelz=accel[2];
	*gyrox=gyro[0];
	*gyroy=gyro[1];
	*gyroz=gyro[2];
	return 0;
}


//读取原始值函数 具体实现请跳转
//第一个参数 存放三个short型的数组名，第二个参数用不到，传入NULL
//int mpu_get_accel_reg(short *data, unsigned long *timestamp)
//int mpu_get_gyro_reg(short *data, unsigned long *timestamp)







