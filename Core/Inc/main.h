/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_adc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdarg.h>


#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "timers.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>


#include "user_task.h"

#include "7seg.h"
#include "lcd.h"
#include "18b20.h"
#include "ds1307.h"
#include "button.h"
#include "pulse_adc.h"

#include "lora_node.h"

extern SPI_HandleTypeDef hspi1;
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED_Pin GPIO_PIN_13
#define LED_GPIO_Port GPIOC
#define RST_Pin GPIO_PIN_10
#define RST_GPIO_Port GPIOB
#define DIO_Pin GPIO_PIN_12
#define DIO_GPIO_Port GPIOB
#define BT_Pin GPIO_PIN_0
#define BT_GPIO_Port GPIOA
#define DS_Pin GPIO_PIN_3
#define DS_GPIO_Port GPIOB
#define SH_CP_Pin GPIO_PIN_4
#define SH_CP_GPIO_Port GPIOB
#define ST_CP_Pin GPIO_PIN_5
#define ST_CP_GPIO_Port GPIOB
#define NSS_Pin GPIO_PIN_8
#define NSS_GPIO_Port GPIOB
#define NSS2_Pin GPIO_PIN_9
#define NSS2_GPIO_Port GPIOB

#define BUTTON_Pin GPIO_PIN_15
#define BUTTON_GPIO_Port GPIOB
/* USER CODE BEGIN Private defines */
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart1;
void Task3(void *pvParameters);
void Task4(void *pvParameters);
void TaskLoraReceive(void *pvParameters);
extern uint16_t count;
extern I2C_HandleTypeDef hi2c1;

extern SemaphoreHandle_t xMutex_I2C;
extern SemaphoreHandle_t buttonSemaphore;
extern uint8_t set;

extern ADC_HandleTypeDef hadc1;


extern uint8_t rx1_byte;


extern uint8_t lora_flag;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
