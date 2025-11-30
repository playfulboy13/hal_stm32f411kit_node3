#include "user_task.h"
void TaskLed(void *pvParameters)
{
	while(1)
	{
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
}

void TaskUart(void *pvParameters)
{
		char buffer[128];
		const char* node_id = "NODE:A1"; // Ð?a ch? node gi? d?nh
    while (1)
    {
			snprintf(buffer, sizeof(buffer),
				"%s, CNT: %d, TEMP: %.1fC Time*%02d:%02d:%02d*, Soil:%d \r\n", node_id, count, 
			DS18B20_Temperature,g_AppData.current_time.hours,
			g_AppData.current_time.minutes,g_AppData.current_time.seconds,humidity_percent);
        HAL_UART_Transmit(&huart1, (uint8_t *)buffer, strlen(buffer), HAL_MAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void TaskUartReceive(void *arg)
{
    char rx_buffer[32] = {0};   // Dùng d? ch?a chu?i nh?n
    uint8_t rx_data;
    uint8_t index = 0;
		
		// Bi?n toàn c?c d? luu th?i gian
		uint8_t g_hour = 0, g_minute = 0, g_second = 0;
		uint8_t g_day = 1, g_month = 1;
		uint16_t g_year = 25;

    while (1)
    {
        if (HAL_UART_Receive(&huart1, &rx_data, 1, HAL_MAX_DELAY) == HAL_OK)
        {
            if (rx_data == '\n' || rx_data == '\r')
            {
                rx_buffer[index] = '\0';  // K?t thúc chu?i

                // ==== X? lý l?nh ====
                if (strcmp(rx_buffer, "RELAYA_ON") == 0)
                {
                   RELAY_QA_ON();
                    char *msg = "RELAY A IS ON\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                else if (strcmp(rx_buffer, "RELAYA_OFF") == 0)
                {
									RELAY_QA_OFF();
                   
                    char *msg = "RELAY A IS OFF\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
								
								else if (strcmp(rx_buffer, "RELAYB_ON") == 0)
                {
                   RELAY_QB_ON();
                    char *msg = "RELAY B IS ON\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                else if (strcmp(rx_buffer, "RELAYB_OFF") == 0)
                {
									RELAY_QB_OFF();
                   
                    char *msg = "RELAY B IS OFF\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
								/////////////////////////////////////////////////////////////////////////////////
								
									else if (strcmp(rx_buffer, "RELAYC_ON") == 0)
                {
                   RELAY_QC_ON();
                    char *msg = "RELAY C IS ON\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                else if (strcmp(rx_buffer, "RELAYC_OFF") == 0)
                {
									RELAY_QC_OFF();
                    
                    char *msg = "RELAY C IS OFF\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
								///////////////////////
                	else if (strcmp(rx_buffer, "RELAYD_ON") == 0)
                {
                   RELAY_QD_ON();
                    char *msg = "RELAY D IS ON\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                else if (strcmp(rx_buffer, "RELAYD_OFF") == 0)
                {
									RELAY_QD_OFF();
                    
                    char *msg = "RELAY D IS OFF\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
								//////////////////////////////////////////
								
								else if (strncmp(rx_buffer, "SETTIME:", 8) == 0)
								{
										int hh, mm, ss, dow, dd, mo, yy;
										// Ð?nh d?ng: SETTIME:HH:MM:SS:DOW:DD:MM:YY
										// DOW (day of week) = 1 (Monday) ... 7 (Sunday)
										if (sscanf(rx_buffer + 8, "%d:%d:%d:%d:%d:%d:%d", 
															 &hh, &mm, &ss, &dow, &dd, &mo, &yy) == 7)
										{
												// Luu bi?n toàn c?c
												g_hour = (uint8_t)hh;
												g_minute = (uint8_t)mm;
												g_second = (uint8_t)ss;
												g_day = (uint8_t)dow;
												g_month = (uint8_t)mo;
												g_year = 2000 + (uint8_t)yy;   // Chuy?n thành nam d?y d?

												// Chu?n b? struct DS1307 (DS1307 ch? luu 2 s? cu?i)
												DS1307_Time_t new_time = {
														.seconds = g_second,
														.minutes = g_minute,
														.hours   = g_hour,
														.day     = g_day,    // Th? (1-7)
														.date    = dd,       // Ngày trong tháng (1-31)
														.month   = g_month,
														.year    = (uint8_t)yy
												};

												// Ghi vào DS1307
												DS1307_SetTime(&ds1307, &new_time);

												// Ph?n h?i xác nh?n (hi?n th? nam d?y d?)
												char msg[80];
												snprintf(msg, sizeof(msg),
																 "TIME SET %02d:%02d:%02d DOW:%d %02d/%02d/%04d\r\n",
																 g_hour, g_minute, g_second, g_day, dd, g_month, g_year);
												HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
										}
										else
										{
												char *msg = "Invalid format. Use SETTIME:HH:MM:SS:DOW:DD:MM:YY\r\n";
												HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
										}
								}
								///////////////////////////////////////////////
                else
                {
                    char *msg = "Unknown command\r\n";
                    HAL_UART_Transmit(&huart1, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
                }
                // Reset b? d?m
                index = 0;
                memset(rx_buffer, 0, sizeof(rx_buffer));
            }
            else
            {
                if (index < sizeof(rx_buffer) - 1)
                {
                    rx_buffer[index++] = rx_data;
                }
                else
                {
                    // Tránh tràn buffer
                    index = 0;
                    memset(rx_buffer, 0, sizeof(rx_buffer));
                }
            }
        }
				vTaskDelay(pdMS_TO_TICKS(100));
    }
}

