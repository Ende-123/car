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
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Motor.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
#define FRAME_HEADER 0xAA
#define FRAME_TAILER 0x55
#define MAX_FRAME_LEN 6

uint8_t rxByte;
uint8_t FrameBuf[MAX_FRAME_LEN];
uint8_t frameIndex = 0; 	
uint8_t frameReceiving = 0;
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
	uint8_t X1=0;
	uint8_t X2=0;
	uint8_t X3=0;
	uint8_t X4=0;
	int8_t MOTOR1_Speed=0;
	int8_t MOTOR2_Speed=0;
	uint16_t ADC_Buffer[2];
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
  MX_TIM1_Init();
  MX_USART2_UART_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	



MOTOR_Init();
HAL_UART_Receive_IT(&huart1, &rxByte, 1);

	
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {

		X1 = HAL_GPIO_ReadPin(X1_GPIO_Port, X1_Pin);
    X2 = HAL_GPIO_ReadPin(X2_GPIO_Port, X2_Pin);
    X3 = HAL_GPIO_ReadPin(X3_GPIO_Port, X3_Pin);
    X4 = HAL_GPIO_ReadPin(X4_GPIO_Port, X4_Pin);

//		HAL_UART_Transmit_IT(&huart2,FrameBuf,6);
//		HAL_Delay(500);

//    if (X1 == 0 && X2 == 0 && X3 == 1 && X4 == 1)
//    {
//      
//        Motor1_SetSpeed(0);
//        Motor2_SetSpeed(0);
//        HAL_Delay(100);

//        Motor1_SetSpeed(50); 
//        Motor2_SetSpeed(-50);  

//        while (1)
//        {
//            X2 = HAL_GPIO_ReadPin(X2_GPIO_Port, X2_Pin);
//            X3 = HAL_GPIO_ReadPin(X3_GPIO_Port, X3_Pin);
//            if (X2==1||X3==1 ) 
//            {
//                break; 
//            }
//        }
//    }
//   
//    else if (X1 == 1 && X2 == 1&& X3 == 0 && X4 == 0)
//    {
//       
//        Motor1_SetSpeed(0);
//        Motor2_SetSpeed(0);
//        HAL_Delay(100);

//      
//        Motor1_SetSpeed(50);
//        Motor2_SetSpeed(-50);

//        while (1)
//        {
//            X2 = HAL_GPIO_ReadPin(X2_GPIO_Port, X2_Pin);
//            X3 = HAL_GPIO_ReadPin(X3_GPIO_Port, X3_Pin);
//            if (X2 == 0 || X3 == 0)
//            {
//                break;
//            }
//        }
//    }
//    else
//    {
//       
//        MOTOR1_Speed = -X1 * 20 - X2 * 15 + X3 * 15 + X4 * 20 + 40;
//        MOTOR2_Speed =  X1 * 20 + X2 * 15 - X3 * 15 - X4 * 20 + 40;

//        Motor1_SetSpeed(MOTOR1_Speed);
//        Motor2_SetSpeed(MOTOR2_Speed);
//    }

// 
ADC_Buffer[0]=FrameBuf[1]*100+FrameBuf[2];
ADC_Buffer[1]=FrameBuf[3]*100+FrameBuf[4];
	
	
	if (ADC_Buffer[0] > 1000 && ADC_Buffer[0] < 3000 && ADC_Buffer[1] < 1000)
{
    Motor1_SetSpeed(20);
    Motor2_SetSpeed(-20);
}
else if (ADC_Buffer[0] > 3000 && ADC_Buffer[0] < 1000 && ADC_Buffer[1] > 3000)
{
    Motor1_SetSpeed(-20);
    Motor2_SetSpeed(20);
}
else if (ADC_Buffer[0] > 3000 && ADC_Buffer[1] > 1000 && ADC_Buffer[1] < 3000)
{
    Motor1_SetSpeed(50);
    Motor2_SetSpeed(50);
}
else if (ADC_Buffer[0] < 1000 && ADC_Buffer[1] > 1000 && ADC_Buffer[1] < 3000)
{
    Motor1_SetSpeed(-50);
    Motor2_SetSpeed(-50);
}
else
{
    Motor1_SetSpeed(0); // ????1
    Motor2_SetSpeed(0); // ????2
}
		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
   if (huart->Instance == USART1)
    {
     
        if (!frameReceiving) 
        {
            if (rxByte == FRAME_HEADER) 
            {
                frameReceiving = 1;
              
                frameIndex = 0;
                FrameBuf[frameIndex++] = rxByte;
            }
        }
        else 
        {
            FrameBuf[frameIndex++] = rxByte; 

           
            if (rxByte == FRAME_TAILER)
            {
                
                HAL_UART_Transmit(&huart2, FrameBuf, frameIndex, 100);
                frameIndex = 0;      
                frameReceiving = 0;    
            }
           
            else if (frameIndex >= MAX_FRAME_LEN)
            {
                frameIndex = 0;      
                frameReceiving = 0;    
            }
        }
     
        HAL_UART_Receive_IT(&huart1, &rxByte, 1);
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
