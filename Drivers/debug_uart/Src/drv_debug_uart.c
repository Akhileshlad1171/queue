/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : drv_debug_uart.c
  * @brief          : 
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 Yulu Bikes Pvt Ltd.
  * All rights reserved.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "drv_debug_uart.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DEBUG_UART_INSTANCE         USART1
#define DEBUG_UART_BAUDRATE         115200

#define DEBUG_MSG_BUF_LENGTH        200
#define DEBUG_UART_TX_TIMEOUT       100
/* USER CODE END PD */
/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* USART1 Handle */
static UART_HandleTypeDef debug_huart1;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief
  * @param None
  * @retval MCS_Status_t
  */
MCS_Status_t DEBUG_UART_InIt(void)
{
  MCS_Status_t status = MCS_STATUS_DEFAULT;
  
  /* USER CODE END USART2_Init 1 */
  debug_huart1.Instance = DEBUG_UART_INSTANCE;
  debug_huart1.Init.BaudRate = DEBUG_UART_BAUDRATE;
  debug_huart1.Init.WordLength = UART_WORDLENGTH_8B;
  debug_huart1.Init.StopBits = UART_STOPBITS_1;
  debug_huart1.Init.Parity = UART_PARITY_NONE;
  debug_huart1.Init.Mode = UART_MODE_TX_RX;
  debug_huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  debug_huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  debug_huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  debug_huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  debug_huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&debug_huart1) != HAL_OK)
  {
    status = MCS_STATUS_ERROR;
  }else
  {
    if (HAL_UARTEx_SetTxFifoThreshold(&debug_huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
    {
      Error_Handler();
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&debug_huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
    {
      Error_Handler();
    }
    if (HAL_UARTEx_DisableFifoMode(&debug_huart1) != HAL_OK)
    {
      Error_Handler();
    }    
    status = MCS_STATUS_OK;
  }
  
  return status;
}

/**
  * @brief
  * @param None
  * @retval MCS_Status_t
  */
MCS_Status_t DEBUG_UART_DeInIt(void)
{
  MCS_Status_t status = MCS_STATUS_DEFAULT;
  
  if (HAL_UART_DeInit(&debug_huart1) != HAL_OK)
  {
    status = MCS_STATUS_ERROR;
  }else
  {
    status = MCS_STATUS_OK;
  }
  
  return status;
}


#ifdef DEBUG_ENABLE
/**
  * @brief Print(s) Data to UART, if the computed buffer size is less than the DEBUG_MSG_BUF_LENGTH
  * @param None
  * 
  * @retval Status_t
  */
void DebugMsg(char *msg, ...)
{
  va_list args;
  char msg_buf[DEBUG_MSG_BUF_LENGTH];
  uint8_t buffer_length = 0;
  
  va_start(args, msg);
  vsprintf(msg_buf, msg, args);
  buffer_length = strlen(msg_buf);

  if(buffer_length < DEBUG_MSG_BUF_LENGTH)
  {
    HAL_UART_Transmit(&debug_huart1,(uint8_t*)&msg_buf[0],buffer_length,DEBUG_UART_TX_TIMEOUT);
  }else
  {
    //assert_failed(__FILE__,__LINE__);
  }
}

/**
  * @brief
  * @param None
  * @retval Status_t
  */
void DebugMsgln(char *msg, ...)
{
  va_list args;
  char msgln_buf[DEBUG_MSG_BUF_LENGTH+1]; /* 1-charecter to hold the end of line */
  uint8_t buffer_length = 0;
  
  va_start(args, msg);
  vsprintf(msgln_buf, msg, args);
  buffer_length = strlen(msgln_buf);

  if(buffer_length < DEBUG_MSG_BUF_LENGTH)
  {
    msgln_buf[buffer_length++] = '\n';
    HAL_UART_Transmit(&debug_huart1,(uint8_t*)&msgln_buf[0],buffer_length,DEBUG_UART_TX_TIMEOUT);
  }else
  {
    //assert_failed(__FILE__,__LINE__);
  }
}
#endif