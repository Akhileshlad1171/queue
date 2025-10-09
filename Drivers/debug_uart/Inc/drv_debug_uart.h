/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : drv_debug_uart.h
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
#ifndef __DRV_DEBUG_UART_H
#define __DRV_DEBUG_UART_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
//#include "drv_mcs_utils.h"
/* includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
 typedef enum _MCS_Status_t
{
  MCS_STATUS_DEFAULT    = 0x00,
  MCS_STATUS_OK         = 0x01,
  MCS_STATUS_ERROR    	= 0x02,
}MCS_Status_t;
/* USER CODE END PTD */

/* define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#ifdef DEBUG_ENABLE
  #define DEBUG_TRACE(fmt, ...)     DebugMsg(fmt, ##__VA_ARGS__)
  #define DEBUG_TRACEln(fmt, ...)   DebugMsgln(fmt, ##__VA_ARGS__)
#else
  #define DEBUG_TRACE(...)
  #define DEBUG_TRACEln(...)
#endif

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
 
/******************** UART InIt and De InIt functions *************************/
MCS_Status_t DEBUG_UART_InIt(void);
MCS_Status_t DEBUG_UART_DeInIt(void);

/****************** UART Blocking mode functions ******************************/
#ifdef DEBUG_ENABLE
void DebugMsg(char *msg, ...);
void DebugMsgln(char *msg, ...);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __DRV_DEBUG_UART_H */
