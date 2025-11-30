/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"


/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
I2C_HandleTypeDef hi2c1;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;

osThreadId defaultTaskHandle;
uint16_t LoRa_status;
uint16_t count = 0;
/* USER CODE BEGIN PV */

uint8_t rx1_byte;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_RTC_Init(void);
static void MX_USART1_UART_Init(void);
void StartDefaultTask(void const * argument);
SemaphoreHandle_t xMutex_I2C;
SemaphoreHandle_t buttonSemaphore;
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */


#define RX_BUFFER1_SIZE 64
char rx1_buffer[RX_BUFFER1_SIZE];
volatile uint8_t rx1_index = 0;
volatile uint8_t command1_ready = 0;

SemaphoreHandle_t lora_semaphore=NULL;
uint8_t lora_flag=1;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	xMutex_I2C=xSemaphoreCreateMutex();
	buttonSemaphore=xSemaphoreCreateBinary();
	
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
  MX_I2C1_Init();
  MX_SPI1_Init();
  MX_USART2_UART_Init();
  
  //MX_RTC_Init();
  MX_USART1_UART_Init();
	 Humidity_ADC_Init();
	 HAL_UART_Receive_IT(&huart1, &rx1_byte, 1);
  /* USER CODE BEGIN 2 */
	/*
	myLoRa = newLoRa();
	myLoRa.CS_port         = NSS_GPIO_Port;
	myLoRa.CS_pin          = NSS_Pin;
	myLoRa.reset_port      = RST_GPIO_Port;
	myLoRa.reset_pin       = RST_Pin;
	myLoRa.DIO0_port       = DIO_GPIO_Port;
	myLoRa.DIO0_pin        = DIO_Pin;
	myLoRa.hSPIx           = &hspi1;
	
	myLoRa.frequency             = 434;             // default = 433 MHz
	myLoRa.spredingFactor        = SF_7;            // default = SF_7
	myLoRa.bandWidth             = BW_125KHz;       // default = BW_125KHz
	myLoRa.crcRate               = CR_4_5;          // default = CR_4_5
	myLoRa.power                 = POWER_20db;      // default = 20db
	myLoRa.overCurrentProtection = 100;             // default = 100 mA
	myLoRa.preamble              = 8;              // default = 8;

	
	*/
  /* USER CODE END 2 */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  //xTaskCreate(Task3,"TaskLed",256,NULL,5,NULL);
	
	xTaskCreate(TaskNode,"TaskNode",512,NULL,1,NULL);
	
	xTaskCreate(TaskHienThi,"TaskHienThi",256,NULL,1,NULL);
	xTaskCreate(TaskXuat595,"TaskXuat595",256,NULL,1,NULL);
	
	
	xTaskCreate(TaskHieuUngLED_Don,"TaskHieuUngLED_Don",256,NULL,5,NULL);
	xTaskCreate(TaskUart,"TaskUart",256,NULL,5,NULL);
	xTaskCreate(TaskLcd,"TaskLcd",256,NULL,5,NULL);
	xTaskCreate(TaskDS18B20,"TaskDS18B20",256,NULL,5,NULL);
	xTaskCreate(DS1307_Task,"TaskDS1307",256,NULL,5,NULL);
	xTaskCreate(Humidity_ADC_Task, "HUMID_TASK", 256, NULL, 5, NULL);
	xTaskCreate(Task4,"Task4",256,NULL,5,NULL); 
//	xTaskCreate(TaskRelay,"TaskRelay",128,NULL,5,NULL);
	
	//xTaskCreate(TaskLoraReceive,"TaskLoraReceive",512,NULL,5,NULL);
	//xTaskCreate(TaskUartReceive, "TaskUartReceiv", 256, NULL, 5, NULL);
	//xTaskCreate(TaskSd,"TaskSd",256,NULL,5,NULL);
	//xTaskCreate(TaskButton,"TaskButton",256,NULL,5,NULL);
  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Start scheduler */
  vTaskStartScheduler();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 0x0;
  sTime.Minutes = 0x0;
  sTime.Seconds = 0x0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  sDate.WeekDay = RTC_WEEKDAY_MONDAY;
  sDate.Month = RTC_MONTH_JANUARY;
  sDate.Date = 0x1;
  sDate.Year = 0x0;

  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */
	 HAL_NVIC_SetPriority(USART1_IRQn, 0, 0);
   HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, RST_Pin|NSS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, DS_Pin|SH_CP_Pin|ST_CP_Pin|NSS2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : LED_Pin */
  GPIO_InitStruct.Pin = LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(LED_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : RST_Pin DS_Pin SH_CP_Pin ST_CP_Pin
                           NSS_Pin */
  GPIO_InitStruct.Pin = RST_Pin|DS_Pin|SH_CP_Pin|ST_CP_Pin
                          |NSS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : DIO_Pin */
  GPIO_InitStruct.Pin = DIO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(DIO_GPIO_Port, &GPIO_InitStruct);

	
  /*Configure GPIO pin : DIO_Pin */
  GPIO_InitStruct.Pin = BT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(BT_GPIO_Port, &GPIO_InitStruct);

  

  /*Configure GPIO pin : NSS2_Pin */
  GPIO_InitStruct.Pin = NSS2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(NSS2_GPIO_Port, &GPIO_InitStruct);
	
	
  
	
	HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);  // Uu tiên cho EXTI10-15, ch?nh l?i tùy chân
	HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}

/*

void Task3(void *pvParameters)
{
    LoRa_status = LoRa_init(&myLoRa);

    uint8_t tx_buffer[32];
    uint8_t node_id = 0xA1;  // Node ID
    float temp = 25.0f;
    float humidity = 60.0f;  // Gi? l?p d? ?m ban d?u

    while (1)
    {
        
        humidity += ((rand() % 100) - 50) / 200.0f;
        if (humidity < 40.0f) humidity = 40.0f;
        if (humidity > 90.0f) humidity = 90.0f;

        // Ðóng gói
        tx_buffer[0] = 0xAA;         // Start
        tx_buffer[1] = node_id;      // Node ID
        tx_buffer[2] = count;        // Counter

        memcpy(&tx_buffer[3], &DS18B20_Temperature, sizeof(float));       // Nhi?t d?
        memcpy(&tx_buffer[7], &humidity, sizeof(float));   // Ð? ?m

        tx_buffer[11] = g_AppData.current_time.hours;
        tx_buffer[12] = g_AppData.current_time.minutes;
        tx_buffer[13] = g_AppData.current_time.seconds;

        // Checksum XOR t? byte 1 ? 13
        uint8_t checksum = 0;
        for (int i = 1; i <= 13; i++)
            checksum ^= tx_buffer[i];
        tx_buffer[14] = checksum;

        tx_buffer[15] = 0x55;        // End

        // G?i qua LoRa
        if (LoRa_transmit(&myLoRa, tx_buffer, 16, 100) == 1) {
            HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
        }

        count++;
        if (count > 255) count = 0;

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

*/


void Task4(void *pvParameters)
{
    for (;;)
    {
        if (command1_ready)
        {
            command1_ready = 0;

            // X? lý l?nh t? rx1_buffer
            if (strcmp(rx1_buffer, "RELAYA_ON") == 0)
            {
                RELAY_QA_ON();
                char *msg = "RELAY A IS ON\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
            else if (strcmp(rx1_buffer, "RELAYA_OFF") == 0)
            {
                RELAY_QA_OFF();
                char *msg = "RELAY A IS OFF\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
						/////////////////////////
						 if (strcmp(rx1_buffer, "RELAYB_ON") == 0)
            {
                RELAY_QB_ON();
                char *msg = "RELAY B IS ON\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
            else if (strcmp(rx1_buffer, "RELAYB_OFF") == 0)
            {
                RELAY_QB_OFF();
                char *msg = "RELAY B IS OFF\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
						///////////////////////////////
						 if (strcmp(rx1_buffer, "RELAYC_ON") == 0)
            {
                RELAY_QC_ON();
                char *msg = "RELAY C IS ON\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
            else if (strcmp(rx1_buffer, "RELAYC_OFF") == 0)
            {
                RELAY_QC_OFF();
                char *msg = "RELAY C IS OFF\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
						/////////////////////////////////
						
						 if (strcmp(rx1_buffer, "RELAYD_ON") == 0)
            {
                RELAY_QD_ON();
                char *msg = "RELAY D IS ON\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
            else if (strcmp(rx1_buffer, "RELAYD_OFF") == 0)
            {
                RELAY_QD_OFF();
                char *msg = "RELAY D IS OFF\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
						
						////////////////////////////////////////////////////
            else if (strncmp(rx1_buffer, "SETTIME:", 8) == 0)
            {
                int hh, mm, ss, dow, dd, mo, yy;
                if (sscanf(rx1_buffer + 8, "%d:%d:%d:%d:%d:%d:%d",
                           &hh, &mm, &ss, &dow, &dd, &mo, &yy) == 7)
                {
                    DS1307_Time_t new_time = {
                        .seconds = (uint8_t)ss,
                        .minutes = (uint8_t)mm,
                        .hours   = (uint8_t)hh,
                        .day     = (uint8_t)dow,
                        .date    = (uint8_t)dd,
                        .month   = (uint8_t)mo,
                        .year    = (uint8_t)yy  // DS1307 ch? luu 2 s? cu?i
                    };
                    DS1307_SetTime(&ds1307, &new_time);

                    char msg[80];
                    snprintf(msg, sizeof(msg),
                             "TIME SET %02d:%02d:%02d DOW:%d %02d/%02d/20%02d\r\n",
                             hh, mm, ss, dow, dd, mo, yy);
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                else
                {
                    char *msg = "Invalid SETTIME format\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
            }
            else
            {
                char *msg = "Unknown command\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));  // tránh chi?m CPU
    }
}
/*

void TaskLoraReceive(void *pvParameters)
{
		LoRa_init(&myLoRa);
	

    uint8_t rx_buf[100];
    char uart_buffer[128];

    for (;;)
    {
        
            LoRa_startReceiving(&myLoRa);
            memset(rx_buf, 0, sizeof(rx_buf));

            uint8_t size = LoRa_receive(&myLoRa, rx_buf, sizeof(rx_buf));
			if(size>0)
			{
				HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
			}
            
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
*/



/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM2 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM2) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

uint8_t set=0;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	BaseType_t xHigherPriorityTaskWoken=pdFALSE;
	/*
	if(GPIO_Pin==BT_Pin)
	{
		//xSemaphoreGiveFromISR(buttonSemaphore,&xHigherPriorityTaskWoken);
		portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
	}*/
	
	if (GPIO_Pin == DIO_Pin)
  {
   // GPIOC->ODR ^= LED_Pin; // blink LED
    lora_flag = 1;         // ch? dánh d?u s? ki?n
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        if (rx1_byte == '\r' || rx1_byte == '\n')  // K?t thúc chu?i
        {
            rx1_buffer[rx1_index] = '\0';
            command1_ready = 1;
            rx1_index = 0;
        }
        else
        {
            if (rx1_index < RX_BUFFER1_SIZE - 1)
                rx1_buffer[rx1_index++] = rx1_byte;
        }
        // Luôn nh?n ti?p byte ti?p theo
        HAL_UART_Receive_IT(&huart1, &rx1_byte, 1);
    }
}

void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    // Không s? d?ng ch?c nang injected, d? tr?ng
}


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
