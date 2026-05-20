#ifndef __JY61P_H
#define __JY61P_H

#include "main.h" 

void jy61p_ReceiveData(uint8_t RxData);

extern float jy_Roll,jy_Pitch,jy_Yaw;
extern float jy_gyrox,jy_gyroy,jy_gyroz;
#endif
