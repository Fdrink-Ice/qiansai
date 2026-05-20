/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "servo4.h"
#include "servo1.h"
#include "servo2.h"
#include "servo3.h"
#include "servo5.h"
#include "servo6.h"
#include "fun.h"
#include "math.h"
#include "transfer.h"
#include "infrared.h"
#include "jy61p.h"
#include <stdio.h>
#include "iic.h"
#include "mpu6050.h"
#include "inv_mpu.h"
#include "user_mpu6050.h"
#include "inv_mpu_dmp_motion_driver.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PI 3.141592f
int st1 = 0;  //03
int st2 = 0;

int st3 = 0;  //06
int st4 = 0;

int st5 = 0;  //04
int st6 = 0;

int st7 = 0;   //01
int st8 = 0;

int st9 = 0;  //02
int st10 = 0;

int st11 = 0;  //05
int st12 = 0;
float jy_Roll,jy_Pitch,jy_Yaw;
float jy_gyrox,jy_gyroy,jy_gyroz;
float p_pitch, p_roll, p_yaw;
int low = 0; //??????????
int high = 0;	//??????????
uint8_t rxbuff[30];
uint8_t mpu_id;
 static uint32_t uwtick=0;
 uint32_t adc_get[1];
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_USART3_UART_Init();
  MX_ADC1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_11,GPIO_PIN_RESET);
	
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,GPIO_PIN_RESET);
//	HAL_ADCEx_Calibration_Start(&hadc1,ADC_SINGLE_ENDED);
  HAL_ADC_Start_DMA(&hadc1,adc_get,1);
   mpu_id = read_mpu6050id();
//    if (mpu_id != MPU_ADDR)
//    {
//        while (1) 
//        {
//            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13); 
//            HAL_Delay(500);
//        }
//    }

    // 6. ???MPU6050 DMP
    while (mpu_dmp_init()) // ???????,??
    {
        HAL_Delay(200);
    }
		HAL_UART_Receive_DMA(&huart2, (uint8_t*)rxbuff,22);


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
		uwtick=HAL_GetTick();
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	if(HAL_GetTick()-uwtick>2)
	{
		mpu_dmp_get_data(&p_pitch, &p_roll, &p_yaw);
		
		Contorl_six_Init(p_yaw);
//		Contorl_five_Init(p_roll);
//     Contorl_four_Init(p_roll);
//		Contorl_three_Init(-jy_Roll);//���Ŷ��״̬���	
	  Contorl_two_Init(jy_Pitch);
//		Contorl_one_Init(adc_get[0]);//һ�Ŷ��״̬�����
//		Contorl_two_Init(jy_Pitch);//���Ŷ��״̬���
		
		

//		Contorl_four_Init(-jy_Roll);//�ĺŶ��״̬���
//		Contorl_five_Init(-jy_Roll);//��Ŷ��״̬���
//		Contorl_six_Init(jy_Yaw);//���Ŷ��״̬���	
		
	  Contorl_date();
		printf("PitchPitch111RollRoll1YawYaw111:%.02f,%.02f,%.02f,%.02f,%.02f,%.02f \r\n",jy_Pitch,p_pitch ,jy_Roll,p_roll, jy_Yaw, p_yaw);
//		printf("Pitch111:%.02f Roll1:%.02f Yaw111:%.02f \r\n",p_pitch ,p_roll, p_yaw);
//		printf("adc:%d\n\r",adc_get[0]);
//		printf("adc:%d\n\r",adc_get[0]);
		uwtick=HAL_GetTick();
////			
//  Control_Single_Servo_Test();
			
	}			
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART2)
  {
    for(uint8_t x = 0; x < 22; x++)
    {
      jy61p_ReceiveData(rxbuff[x]);
    }
//    printf("2pitch:%f,roll:%f,yaw:%f,%f,%f,%f\r\n",jy_Pitch,jy_Roll,jy_Yaw,gyrox,gyroy,gyroz);
////   HAL_UART_Receive_DMA(&huart2,(uint8_t*)rxbuff,22);
////		    jy61p_ReceiveData(temp_byte);
//    
    // ????????????????
//    HAL_UART_Receive_IT(&huart2, &temp_byte, 1);
  }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
