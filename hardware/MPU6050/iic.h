#ifndef _IIC_H
#define _IIC_H

#include "stdio.h"
#include "stm32G4xx_hal.h"
#include "main.h"


void IIC_Write_One_Byte(unsigned char SlaveAddress, unsigned char REG_Address, unsigned char REG_data);
unsigned char IIC_Read_One_Byte(unsigned char SlaveAddress, unsigned char REG_Address);
unsigned short int IIC_Read_Two_Bytes(unsigned char SlaveAddress, unsigned char REG_Address);
uint8_t IICSoft_WriteBuffer(uint8_t slave, uint8_t addr, uint8_t len, uint8_t *buf);
uint8_t IICSoft_ReadBuffer(uint8_t slave, uint8_t addr, uint8_t len, uint8_t *buf);

// ================== MPU6050 DMP ==================

int i2c_write(unsigned char slave_addr, unsigned char reg_addr, unsigned char length, unsigned char *data);
int i2c_read(unsigned char slave_addr, unsigned char reg_addr, unsigned char length, unsigned char *data);

#endif
