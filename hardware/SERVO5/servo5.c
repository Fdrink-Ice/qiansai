#include "servo5.h"

//05 舵机控制  对应参数 roll  st11 st12

//映射关系  

//线性拟合函数 y= kx+b    拟合函数计算出的Y值 取整  即为角度位置参数


extern void transfer(int a);
extern int st11 ;  
extern int st12 ;


extern int low ;
extern int high ;

void Contorl_five_Init(float x)
{
	int state = 0;
	int angle = 0 ;//定义舵机位置状态参数

	state = x * 10 ;
	state =state/10;//陀螺仪状态参数（已经取整）
	
if (state >= 0 && state <= 55) {
	angle =-6.741*state;//将陀螺仪状态参数转化为舵机位置参数
	angle =angle +1214.774;
	angle = angle * 10 ;
	angle =angle/10;   //转化后的参数取整
	

	transfer(angle); //转化赋值
	st11= low;  //赋值
	st12= high; //赋值

	}

	else if (state >= -55&& state < 0){
	

	angle =-12.241*state;//将陀螺仪状态参数转化为舵机位置参数
	angle =angle +1213.776;
	angle = angle * 10 ;
	angle =angle/10;   //转化后的参数取整
	

	transfer(angle); //转化赋值
	st11= low;  //赋值
	st12= high; //赋值		
		
		
		
	}
	
	
	else {}//空语句
}

//void Contorl_five_Init(float x)
//{
//	int state = 0;
//	int angle = 0 ;//??????????

//    // ==========================================
//    // ?????:?????????,????????90????
//    // ??????????,?? offset ??(???? 500 ? 800)
//    // ??????????,?? offset ????(???? -500 ? -800)
//    // ==========================================
//    int offset = 600; // ??????????,??????????

//	state = x * 10 ;
//	state =state/10;//???????(????)
//	
//	if (state >= 0 && state <= 55) {
//		angle =-6.741*state;
//		// ??? 1214.774 ?? offset ???
//		angle =angle + 1214.774 + offset; 
//		angle = angle * 10 ;
//		angle =angle/10;   //????????
//		
//		transfer(angle); //????
//		st11= low;  //??
//		st12= high; //??
//	}
//	else if (state >= -55&& state < 0){
//		
//		angle =-3.241*state;
//		// ??? 1213.776 ?? offset ???
//		angle =angle + 1213.776 + offset; 
//		angle = angle * 10 ;
//		angle =angle/10;   //????????
//		
//		transfer(angle); //????
//		st11= low;  //??
//		st12= high; //??		
//	}
//	else {}//???
//}