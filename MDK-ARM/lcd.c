#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;


static uint8_t LcdBackLightState = LCD_BACKLIGHT;

void LCD_Write(uint8_t data) {
    uint8_t packet = data | LcdBackLightState;

    if (xMutex_I2C != NULL) {
        if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(50)) == pdTRUE) {
            HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &packet, 1, HAL_MAX_DELAY);
            xSemaphoreGive(xMutex_I2C);
        }
    } else {
        HAL_I2C_Master_Transmit(&hi2c1, LCD_ADDR, &packet, 1, HAL_MAX_DELAY);
    }
}

void LCD_SendCommand(uint8_t cmd) {
    uint8_t data;
    data = (cmd & 0xF0);
    LCD_Write(data | 0x04); // EN=1, RS=0
    vTaskDelay(pdMS_TO_TICKS(1));
    LCD_Write(data);        // EN=0

    data = (cmd << 4) & 0xF0;
    LCD_Write(data | 0x04);
    vTaskDelay(pdMS_TO_TICKS(1));
    LCD_Write(data);
}

void LCD_SendData(uint8_t data) {
    uint8_t data_h, data_l;
    data_h = (data & 0xF0);
    LCD_Write(data_h | 0x05); // EN=1, RS=1
    vTaskDelay(pdMS_TO_TICKS(1));
    LCD_Write(data_h | 0x01); // EN=0

    data_l = (data << 4) & 0xF0;
    LCD_Write(data_l | 0x05);
    vTaskDelay(pdMS_TO_TICKS(1));
    LCD_Write(data_l | 0x01);
}

void LCD_Init(void) {
    vTaskDelay(pdMS_TO_TICKS(50));
    LCD_SendCommand(0x02); // 4-bit mode
    LCD_SendCommand(0x28); // 2 lines, 5x8 font
    LCD_SendCommand(0x0C); // Display ON, cursor off
    LCD_SendCommand(0x06); // Entry mode set
    LCD_SendCommand(0x01); // Clear display
    vTaskDelay(pdMS_TO_TICKS(5));
}

void LCD_SendString(char *str) {
    while (*str) {
        LCD_SendData(*str++);
    }
}

void LCD_SetCursor(uint8_t row, uint8_t col) {
    uint8_t address = 0;
    switch (row) {
        case 0: address = col; break;
        case 1: address = col + 0x40; break;
        case 2: address = col + 0x14; break;
        case 3: address = col + 0x54; break;
        default: return;
    }
    LCD_SendCommand(address | 0x80);
}

void LCD_SetBackLight(uint8_t state) {
    LcdBackLightState = (state) ? LCD_BACKLIGHT : 0x00;
}

// Task s? d?ng LCD (gi? nguyên, không c?n s?a mutex ? dây)
void TaskLcd(void *argument)
{
    LCD_Init();
    LCD_SetBackLight(1);
    char line1Str[16];
    char line2Str[16];

    for (;;)
    {
			snprintf(line2Str,sizeof(line2Str),"H:%d%d%d%d C:%d%d%d", adc_humidity_raw/1000%10, adc_humidity_raw/100%10, adc_humidity_raw/10%10,adc_humidity_raw%10,humidity_percent/100%10,humidity_percent/10%10,humidity_percent%10);
			snprintf(line1Str,sizeof(line1Str),"Time: %02d:%02d:%02d",g_AppData.current_time.hours,g_AppData.current_time.minutes,g_AppData.current_time.seconds);
        LCD_SetCursor(0, 0);
        LCD_SendString(line1Str);

        LCD_SetCursor(1, 0);
        LCD_SendString(line2Str);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
