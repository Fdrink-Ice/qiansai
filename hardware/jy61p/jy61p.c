//#include "jy61p.h"

//static uint8_t RxBuffer[11];
//static volatile uint8_t RxState = 0;
//static uint8_t RxIndex = 0;

//void jy61p_ReceiveData(uint8_t RxData)
//{
//	uint8_t i, sum = 0;
//	
//	if (RxState == 0)	
//	{
//		// 1. ??? 0x55
//		if (RxData == 0x55)
//		{
//			RxBuffer[0] = RxData;
//			RxState = 1;
//			RxIndex = 1;	
//		}
//	}
//	else if (RxState == 1)
//	{
//		// 2. ?????
//		if (RxData == 0x52)	
//		{
//			// ????
//			RxBuffer[1] = RxData;
//			RxState = 3;
//			RxIndex = 2;	
//		}
//		else if (RxData == 0x53)	
//		{
//			// ???
//			RxBuffer[1] = RxData;
//			RxState = 2;
//			RxIndex = 2;	
//		}
//		else 
//		{
//			// ????????? 0x51 ??????,????!
//			RxState = 0;
//			RxIndex = 0;
//		}
//	}
//	else if (RxState == 2)	// 3. ????? (0x53)
//	{
//		RxBuffer[RxIndex++] = RxData;
//		if(RxIndex == 11)	
//		{
//			// ???
//			for(i=0; i<10; i++) sum += RxBuffer[i];	
//			
//			if(sum == RxBuffer[10])		
//			{
//				jy_Roll  = ((int16_t)(RxBuffer[3] << 8 | RxBuffer[2])) / 32768.0f * 180.0f;
//				jy_Pitch = ((int16_t)(RxBuffer[5] << 8 | RxBuffer[4])) / 32768.0f * 180.0f;
//				jy_Yaw   = ((int16_t)(RxBuffer[7] << 8 | RxBuffer[6])) / 32768.0f * 180.0f;
//			}
//			
//			// ????,?????
//			RxState = 0;
//			RxIndex = 0;	
//		}
//	}	
//	else if (RxState == 3)	// 4. ?????? (0x52)
//	{
//		RxBuffer[RxIndex++] = RxData;
//		if(RxIndex == 11)	
//		{
//			// ???
//			for(i=0; i<10; i++) sum += RxBuffer[i];	
//			
//			if(sum == RxBuffer[10])		
//			{
//				gyrox = ((int16_t)(RxBuffer[3] << 8 | RxBuffer[2])) / 32768.0f * 2000.0f;
//				gyroy = ((int16_t)(RxBuffer[5] << 8 | RxBuffer[4])) / 32768.0f * 2000.0f;
//				gyroz = ((int16_t)(RxBuffer[7] << 8 | RxBuffer[6])) / 32768.0f * 2000.0f;
//			}
//			
//			// ????,?????
//			RxState = 0;
//			RxIndex = 0;	
//		}
//	}
//    else
//    {
//        // ??????
//        RxState = 0;
//        RxIndex = 0;
//    }
//}
#include "jy61p.h"
#include <math.h>


// ??????????
static uint8_t RxBuffer[11];
static uint8_t RxIndex = 0;


// ==========================================================
// 1. ??????????
// ==========================================================
#define PI 3.14159265358979323846f


// ?????????????? (w, x, y, z)
float q0 = 1.0f; // ???? w=1, ???0,??????
float q1 = 0.0f;
float q2 = 0.0f;
float q3 = 0.0f;

// ==========================================================
// 2. ??????????? (???????)
// ==========================================================
void Quaternion_To_Euler(void)
{
    // 1. ????? (Roll) - ? X ?
    jy_Roll = atan2(2.0f * (q0 * q1 + q2 * q3), 1.0f - 2.0f * (q1 * q1 + q2 * q2));
    
    // 2. ????? (Pitch) - ? Y ?
    // ???????????? [-1, 1] ??,????????????? NaN ????
    float temp = 2.0f * (q0 * q2 - q3 * q1);
    if (temp > 1.0f) temp = 1.0f;
    if (temp < -1.0f) temp = -1.0f;
    jy_Pitch = asin(temp);
    
    // 3. ????? (Yaw) - ? Z ?
    jy_Yaw = atan2(2.0f * (q0 * q3 + q1 * q2), 1.0f - 2.0f * (q2 * q2 + q3 * q3));
    
    // 4. ??? (Radian) ????? (Degree)
    jy_Roll  = jy_Roll  * 180.0f / PI;
    jy_Pitch = jy_Pitch * 180.0f / PI;
    jy_Yaw   = jy_Yaw   * 180.0f / PI;
}
// ???????????????????(?????)???
// float gyrox, gyroy, gyroz;
// float jy_Pitch, jy_Roll, jy_Yaw;

// ??????????????,??????
void jy61p_ReceiveData(uint8_t RxData)
{
    uint8_t i, sum = 0;
    
    // 1. ??????? (0x55)
    if (RxIndex == 0)    
    {
        if (RxData == 0x55)
        {
            RxBuffer[0] = RxData;
            RxIndex = 1;    
        }
        // ???? 0x55,?????,??????
        return; 
    }
    
    // 2. ??????,?????????????
    RxBuffer[RxIndex++] = RxData;
    
    // 3. ??? 11 ????,????????,????
    if (RxIndex == 11)    
    {
        // ?????:?? 10 ??????
        for (i = 0; i < 10; i++) 
        {
            sum += RxBuffer[i];    
        }
        
        // ???????? sum ???????? 11 ???????
        if (sum == RxBuffer[10])        
        {
            // ????!??? 11 ???????????
            // ???? 2 ???(RxBuffer[1]),???????????
            switch (RxBuffer[1])
            {
                case 0x52: // ??? 0x52:??????
                    jy_gyrox = ((int16_t)(RxBuffer[3] << 8 | RxBuffer[2])) / 32768.0f * 2000.0f;
                    jy_gyroy = ((int16_t)(RxBuffer[5] << 8 | RxBuffer[4])) / 32768.0f * 2000.0f;
                    jy_gyroz = ((int16_t)(RxBuffer[7] << 8 | RxBuffer[6])) / 32768.0f * 2000.0f;
                    break;
                    
//                case 0x53: // ??? 0x53:?????
//                    jy_Roll  = ((int16_t)(RxBuffer[3] << 8 | RxBuffer[2])) / 32768.0f * 180.0f;
//                    jy_Pitch = ((int16_t)(RxBuffer[5] << 8 | RxBuffer[4])) / 32768.0f * 180.0f;
//                    jy_Yaw   = ((int16_t)(RxBuffer[7] << 8 | RxBuffer[6])) / 32768.0f * 180.0f;
//                    break;
                    
                case 0x59: // ?????
										// ????????,??? 32768.0 ???
										q0 = ((int16_t)(RxBuffer[3] << 8 | RxBuffer[2])) / 32768.0f;
										q1 = ((int16_t)(RxBuffer[5] << 8 | RxBuffer[4])) / 32768.0f;
										q2 = ((int16_t)(RxBuffer[7] << 8 | RxBuffer[6])) / 32768.0f;
										q3 = ((int16_t)(RxBuffer[9] << 8 | RxBuffer[8])) / 32768.0f;
										Quaternion_To_Euler();
										// ?????????????				
                    break;
            }
        }
        
        // 4. ???????:??????????????,
        // ??? 11 ????,???????,??????? 0x55 ??
        RxIndex = 0;    
    }
}