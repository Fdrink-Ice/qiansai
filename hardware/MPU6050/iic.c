#include "iic.h"
#include "main.h"

// ================== ??????? ==================
// 1. ????I2C??(?CubeMX?????,??hi2c1/hi2c2)
extern I2C_HandleTypeDef hi2c1; 
// 2. ??????(??ms,??100ms??)
#define I2C_TIMEOUT  100

// ================== ???????(?????I2C) ==================

/*******************************************************************************
* ???  : IIC_Write_One_Byte
* ??    : ?????1???
* ??    : SlaveAddress(7?????,?MPU6050?0x68)?REG_Address(?????)?REG_data(??)
* ??    : ?
*******************************************************************************/
void IIC_Write_One_Byte(unsigned char SlaveAddress, unsigned char REG_Address, unsigned char REG_data)
{
    // HAL_I2C_Mem_Write:??I2C????(??????/??/ACK)
    HAL_I2C_Mem_Write(&hi2c1, SlaveAddress << 1, REG_Address, 
                       I2C_MEMADD_SIZE_8BIT, &REG_data, 1, I2C_TIMEOUT);
}

/*******************************************************************************
* ???  : IIC_Read_One_Byte
* ??    : ?????1???
* ??    : SlaveAddress(7?????)?REG_Address(?????)
* ??    : ?????
*******************************************************************************/
unsigned char IIC_Read_One_Byte(unsigned char SlaveAddress, unsigned char REG_Address)
{
    unsigned char REG_data;
    HAL_I2C_Mem_Read(&hi2c1, SlaveAddress << 1, REG_Address, 
                      I2C_MEMADD_SIZE_8BIT, &REG_data, 1, I2C_TIMEOUT);
    return REG_data;
}

/*******************************************************************************
* ???  : IIC_Read_Two_Bytes
* ??    : ???2???(16???,?MPU6050????/???????)
* ??    : SlaveAddress(7?????)?REG_Address(???????)
* ??    : 16???(?8???)
*******************************************************************************/
unsigned short int IIC_Read_Two_Bytes(unsigned char SlaveAddress, unsigned char REG_Address)
{
    unsigned char buf[2];
    // ???2???(??2?1??????)
    HAL_I2C_Mem_Read(&hi2c1, SlaveAddress << 1, REG_Address, 
                      I2C_MEMADD_SIZE_8BIT, buf, 2, I2C_TIMEOUT);
    return ( (unsigned short int)buf[0] << 8 | buf[1] );
}

/*******************************************************************************
* ???  : IICSoft_WriteBuffer
* ??    : ???????
* ??    : slave(7?????)?addr(???????)?len(????)?buf(????)
* ??    : 0-??,1-??
*******************************************************************************/
uint8_t IICSoft_WriteBuffer(uint8_t slave, uint8_t addr, uint8_t len, uint8_t *buf)
{
    if (HAL_I2C_Mem_Write(&hi2c1, slave << 1, addr, 
                           I2C_MEMADD_SIZE_8BIT, buf, len, I2C_TIMEOUT) == HAL_OK) {
        return 0;
    } else {
        return 1;
    }
}

/*******************************************************************************
* ???  : IICSoft_ReadBuffer
* ??    : ???????
* ??    : slave(7?????)?addr(???????)?len(????)?buf(????)
* ??    : 0-??,1-??
*******************************************************************************/
uint8_t IICSoft_ReadBuffer(uint8_t slave, uint8_t addr, uint8_t len, uint8_t *buf)
{
    if (HAL_I2C_Mem_Read(&hi2c1, slave << 1, addr, 
                          I2C_MEMADD_SIZE_8BIT, buf, len, I2C_TIMEOUT) == HAL_OK) {
        return 0;
    } else {
        return 1;
    }
}

// ================== MPU6050 DMP???????(???!) ==================
// ??DMP?????????,??????I2C
// slave_addr:7?????(DMP???)
// reg_addr:?????
// length:????
// data:????
// ???:0-??,-1-??

int i2c_write(unsigned char slave_addr, unsigned char reg_addr, unsigned char length, unsigned char *data)
{
    if (HAL_I2C_Mem_Write(&hi2c1, slave_addr << 1, reg_addr, 
                           I2C_MEMADD_SIZE_8BIT, data, length, I2C_TIMEOUT) == HAL_OK) {
        return 0;
    } else {
        return -1;
    }
}

int i2c_read(unsigned char slave_addr, unsigned char reg_addr, unsigned char length, unsigned char *data)
{
    if (HAL_I2C_Mem_Read(&hi2c1, slave_addr << 1, reg_addr, 
                          I2C_MEMADD_SIZE_8BIT, data, length, I2C_TIMEOUT) == HAL_OK) {
        return 0;
    } else {
        return -1;
    }
}
