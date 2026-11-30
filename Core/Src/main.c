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
#include "OLED.h"
#include <stdint.h>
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
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);

  OLED_Init();
  OLED_Clear();
uint8_t realNum;
uint8_t uartRcvd;
uint16_t S1now_ccr = 500;
uint16_t S2now_ccr = 500;
uint16_t S3now_ccr = 500;
uint16_t S4now_ccr = 500;
uint8_t ButtonCache=0;
uint8_t type=1;
uint16_t ButtonOutput=0;
uint8_t change = 0; 
/*转向，串口，按钮所需全局变量初始化*/
 __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 500);
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 500);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 500);
  __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 500);//初始电机复位到0度

 
 void S1_turn(int16_t S1target_angle)
{uint16_t S1target_ccr = 0;
  uint16_t S1now_angle;
    if(S1target_angle>180)
  {
    S1target_angle=180;
  }
  if(S1target_angle<0)
  {
    S1target_angle=0;
  }//目标角度限位0-180
  S1target_ccr=500+S1target_angle*11;
  while(S1now_ccr!=S1target_ccr)
    {
    if(S1now_ccr<S1target_ccr)
      {
        if(S1target_ccr-S1now_ccr>15)
        {
          S1now_ccr += 15;
        }
        else
        {
          S1now_ccr = S1target_ccr;
        }//给最后一步限幅，防循环卡死
      }//单步ccr加15
    else 
      {
        if(S1now_ccr-S1target_ccr>15)
        {
          S1now_ccr -= 15;
        }
        else
        {
          S1now_ccr = S1target_ccr;      
        }
      }
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, S1now_ccr);
  S1now_angle = (S1now_ccr-500)/11;
  OLED_ShowNum(3,1,S1now_ccr,4);
  OLED_ShowNum(3,7,S1now_angle,4);//实时反馈ccr和角度
  HAL_Delay(1);//每步延迟1ms
    }
}//底座舵机转向

void S2_turn(int16_t S2target_angle)
{uint16_t S2target_ccr = 0;
  uint16_t S2now_angle;
    if(S2target_angle>180)
  {
    S2target_angle=180;
  }
  if(S2target_angle<0)
  {
    S2target_angle=0;
  }//目标角度限位0-180
  S2target_ccr=500+S2target_angle*11;
  while(S2now_ccr!=S2target_ccr)
    {
      if(S2now_ccr<S2target_ccr)
      {
        if(S2target_ccr-S2now_ccr>15)
        {
          S2now_ccr += 15;
        }
        else
        {
          S2now_ccr = S2target_ccr;
        }//给最后一步限幅，防循环卡死
      }//单步ccr加15
    else 
      {
        if(S2now_ccr-S2target_ccr>15)
        {
          S2now_ccr -= 15;
        }
        else
        {
          S2now_ccr = S2target_ccr;      
        }
      }
  __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, S2now_ccr);
  S2now_angle = (S2now_ccr-500)/11;
  OLED_ShowNum(3,1,S2now_ccr,4);
  OLED_ShowNum(3,7,S2now_angle,4);
  HAL_Delay(1);
    }
}//手臂舵机转向

void S3_turn(int16_t S3target_angle)
{uint16_t S3target_ccr = 0;  
  uint16_t S3now_angle;
    if(S3target_angle>180)
  {
    S3target_angle=180;
  }
  if(S3target_angle<0)
  {
    S3target_angle=0;
  }//目标角度限位0-180
  S3target_ccr=500+S3target_angle*11;
  while(S3now_ccr!=S3target_ccr)
    {
      if(S3now_ccr<S3target_ccr)
      {
        if(S3target_ccr-S3now_ccr>15)
        {
          S3now_ccr += 15;
        }
        else
        {
          S3now_ccr = S3target_ccr;
        }//给最后一步限幅，防循环卡死
      }//单步ccr加15
    else 
      {
        if(S3now_ccr-S3target_ccr>15)
        {
          S3now_ccr -= 15;
        }
        else
        {
          S3now_ccr = S3target_ccr;      
        }
      }
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, S3now_ccr);
  S3now_angle = (S3now_ccr-500)/11;
  OLED_ShowNum(3,1,S3now_ccr,4);
  OLED_ShowNum(3,7,S3now_angle,4);
  HAL_Delay(1);
    }
}//肘部舵机转向

void S4_turn(int16_t S4target_angle)
{uint16_t S4target_ccr = 0; 
  uint16_t S4now_angle;
   if(S4target_angle>180)
  {
    S4target_angle=180;
  }
  if(S4target_angle<0)
  {
    S4target_angle=0;
  }//目标角度限位0-180
  S4target_ccr=500+S4target_angle*11;
 while(S4now_ccr!=S4target_ccr)
    {
      if(S4now_ccr<S4target_ccr)
      {
        if(S4target_ccr-S4now_ccr>15)
        {
          S4now_ccr += 15;
        }
        else
        {
          S4now_ccr = S4target_ccr;
        }//给最后一步限幅，防循环卡死
      }//单步ccr加15
    else 
      {
        if(S4now_ccr-S4target_ccr>15)
        {
          S4now_ccr -= 15;
        }
        else
        {
          S4now_ccr = S4target_ccr;      
        }
      }
  __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, S4now_ccr);
  S4now_angle = (S4now_ccr-500)/11;
  OLED_ShowNum(3,1,S4now_ccr,4);
  OLED_ShowNum(3,7,S4now_angle,4);
  HAL_Delay(1);
    }
}//爪部舵机转向

S1_turn(0);
S2_turn(0);
S3_turn(0);
S4_turn(0);
void multi_linkage()
{   char uart_rx_buf[3] ;
    uint16_t ccr_now[4];
    uint16_t ccr_tar[4];
    uint16_t step[4];

    int ang;
    uint16_t n;
    uint16_t i;
    for (n = 0; n < 4; n++)
    {
      for (i = 0; i < 3; i++)
      {
        HAL_UART_Receive(&huart2, &uartRcvd,1,HAL_MAX_DELAY);
        uart_rx_buf[i]= uartRcvd;   
      }
      ang = (uart_rx_buf[0]-'0')*100 + (uart_rx_buf[1]-'0')*10 + (uart_rx_buf[2]-'0');
      if(ang>180)
      {
      ang=180;
      }
      if(ang<0)
      {
      ang=0;
      }
      ccr_tar[n]=500 +ang*11;  
    }//将四轴的现角度/ccr和目标角度/ccr写进数组
      OLED_ShowNum(1,1,ccr_tar[0],4);
      OLED_ShowNum(2,1,ccr_tar[1],4);
      OLED_ShowNum(3,1,ccr_tar[2],4);
      OLED_ShowNum(4,1,ccr_tar[3],4);
   
      ccr_now[0] = __HAL_TIM_GET_COMPARE(&htim1, TIM_CHANNEL_1);
      ccr_now[1] = __HAL_TIM_GET_COMPARE(&htim2, TIM_CHANNEL_1);
      ccr_now[2] = __HAL_TIM_GET_COMPARE(&htim3, TIM_CHANNEL_1);
      ccr_now[3] = __HAL_TIM_GET_COMPARE(&htim4, TIM_CHANNEL_1);
        
    for (int t = 0; t < 200; t++)
    { 
      if(ccr_now[0]<ccr_tar[0])  
      {
        step[0]=(ccr_tar[0]-ccr_now[0])/50;   
        if (step[0] == 0) step[0] = 1;//向上取整 
      if(ccr_tar[0]-ccr_now[0]>step[0])
        {
          ccr_now[0] += step[0];
        }
        else
        {
          ccr_now[0] = ccr_tar[0];
        }
      }
  else
     {
      step[0]=(ccr_now[0]-ccr_tar[0])/50;
      if(ccr_now[0]-ccr_tar[0]>step[0])
        {
          ccr_now[0] -= step[0];
        }
        else
        {
          ccr_now[0] = ccr_tar[0];
        }
      }
      HAL_Delay(1);
      __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1,ccr_now[0]);
      //舵机1转动，每个舵机分50步完成转向，依次完成
      if(ccr_now[1]<ccr_tar[1])  
      {
        step[1]=(ccr_tar[1]-ccr_now[1])/50;
        if (step[1] == 0) step[1] = 1;//向上取整 
      if(ccr_tar[1]-ccr_now[1]>step[1])
        {
          ccr_now[1] += step[1];
        }
        else
        {
          ccr_now[1] = ccr_tar[1];
        }
      }
  else
     {
      step[1]=(ccr_now[1]-ccr_tar[1])/50;
      if(ccr_now[1]-ccr_tar[1]>step[1])
        {
          ccr_now[1] -= step[1];
        }
        else
        {
          ccr_now[1] = ccr_tar[1];
        }
      }
      HAL_Delay(1);
      __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1,ccr_now[1]);
      //舵机2转动，每个舵机分50步完成转向，依次完成
      if(ccr_now[2]<ccr_tar[2])  
      {
        step[2]=(ccr_tar[2]-ccr_now[2])/50;
        if (step[2] == 0) step[2] = 1;//向上取整 
      if(ccr_tar[2]-ccr_now[2]>step[2])
        {
          ccr_now[2] += step[2];
        }
        else
        {
          ccr_now[2] = ccr_tar[2];
        }
      }
  else
     {
      step[2]=(ccr_now[2]-ccr_tar[2])/50;
      if(ccr_now[2]-ccr_tar[2]>step[2])
        {
          ccr_now[2] -= step[2];
        }
        else
        {
          ccr_now[2] = ccr_tar[2];
        }
      }
      HAL_Delay(1);
      __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1,ccr_now[2]);
      //舵机3转动，每个舵机分50步完成转向，依次完成
      if(ccr_now[3]<ccr_tar[3])  
      {
        step[3]=(ccr_tar[3]-ccr_now[3])/50;
        if (step[3] == 0) step[3] = 1;//向上取整 
      if(ccr_tar[3]-ccr_now[3]>step[3])
        {
          ccr_now[3] += step[3];
        }
        else
        {
          ccr_now[3] = ccr_tar[3];
        }
      }
  else
     {
      step[3]=(ccr_now[3]-ccr_tar[3])/50;
      if(ccr_now[3]-ccr_tar[3]>step[3])
        {
          ccr_now[3] -= step[3];
        }
        else
        {
          ccr_now[3] = ccr_tar[3];
        }
        
      }
      HAL_Delay(1);
      __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1,ccr_now[3]);
      //舵机4转动，每个舵机分50步完成转向，依次完成
    }
  }

    uint16_t ButtonEnter()
  { HAL_Delay(100);
    if(type==1)
    { OLED_ShowNum(3,16,type,1);
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_9)==GPIO_PIN_RESET)
      {
    ButtonCache+=1;
      }
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10)==GPIO_PIN_RESET)
      {
    ButtonCache-=1;
      }
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11)==GPIO_PIN_RESET)
      {
        HAL_Delay(100);
        type+=1;
      }
    }

    if(type==2)
    { OLED_ShowNum(3,16,type,1);
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_9)==GPIO_PIN_RESET)
      {
    ButtonCache+=10;
      }
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10)==GPIO_PIN_RESET)
      {
    ButtonCache-=10;
      }
      if( HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_11)==GPIO_PIN_RESET)
      {
        HAL_Delay(100);
        type-=1;
      }  
    }
      OLED_ShowString(4, 1, "Button mode:");
      OLED_ShowNum(4,13,ButtonCache,3); 
      
      ButtonOutput=ButtonCache; 

      return ButtonOutput;
  }////按钮输入数字
   
     



int UARTr()
{    
    char uart_rx_buf[3] ;
    uint16_t num;
    int i=0;  
    HAL_UART_Receive(&huart2, &uartRcvd,1,HAL_MAX_DELAY);
     realNum = uartRcvd -'0'; 
     if(realNum==0)
      {   OLED_Clear();
        OLED_ShowString(2,1,"angleInput_mode");
        while(i<3)
      {
        HAL_UART_Receive(&huart2, &uartRcvd,1,HAL_MAX_DELAY);
        uart_rx_buf[i]= uartRcvd;
        i++;     
      }
      num = (uart_rx_buf[0]-'0')*100 + (uart_rx_buf[1]-'0')*10 + (uart_rx_buf[2]-'0');
    }
    if(realNum==1)
    { OLED_Clear();
      OLED_ShowString(2,1,"ServoChange_mode");
      HAL_UART_Receive(&huart2, &uartRcvd,1,HAL_MAX_DELAY);
      num = uartRcvd -'0';
      }
    if(realNum==2)
    { OLED_Clear();
      OLED_ShowString(2,1,"multi_linkage");
      OLED_ShowString(3,1,"mode");
      multi_linkage();
      }
      return num;
    
    
}/////////////////////////////////////////////串口收发处理

void servoChange(uint8_t choice)
{ 
  if(choice==1)
  { OLED_Clear();
    OLED_ShowString(1,1,"Now_Choose:S1");
    OLED_ShowString(2,1,"please enter '0'");
    OLED_ShowString(3,1,"to input angle");
    S1_turn(UARTr());
    HAL_Delay(1000);
    OLED_Clear();
    OLED_ShowString(1,1,"Enter a Servo");
    OLED_ShowString(2,1,"Address ");
    
  }
  if(choice==2)
  { OLED_ShowString(1,1,"Now_Choose:S2");
   OLED_ShowString(2,1,"please enter '0'");
    OLED_ShowString(3,1,"to input angle");
    S2_turn(UARTr());
    HAL_Delay(1000);
    OLED_Clear();
    OLED_ShowString(1,1,"Enter a Servo");
    OLED_ShowString(2,1,"Address ");
  }
  if(choice==3)
  { OLED_ShowString(1,1,"Now_Choose:S3");
   OLED_ShowString(2,1,"please enter '0'");
    OLED_ShowString(3,1,"to input angle");
    S3_turn(UARTr());
    HAL_Delay(1000);
    OLED_Clear();
    OLED_ShowString(1,1,"Enter a Servo ");
    OLED_ShowString(2,1,"Address ");
  }
  if(choice==4)
  { OLED_ShowString(1,1,"Now_Choose:S4");
  OLED_ShowString(2,1,"please enter '0'");
    OLED_ShowString(3,1,"to input angle");
    S4_turn(UARTr());
    HAL_Delay(1000);
    OLED_Clear();
    OLED_ShowString(1,1,"Enter a Servo");
    OLED_ShowString(2,1,"Address ");
  }
}///////////////舵机选择界面



 


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    servoChange(UARTr());

     
     
  


  

  


  
    
    
    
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
#ifdef USE_FULL_ASSERT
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
