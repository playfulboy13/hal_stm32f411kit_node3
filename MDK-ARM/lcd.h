#ifndef __LCD_H
#define __LCD_H

#include "main.h"
#include "18b20.h"
#include "ds1307.h"
#include "pulse_adc.h"
#define LCD_ADDR         (0x4E) // (PCF8574 << 1)
#define LCD_BACKLIGHT    0x08

void LCD_Init(void);
void LCD_SendCommand(uint8_t cmd);
void LCD_SendData(uint8_t data);
void LCD_SendString(char *str);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_SetBackLight(uint8_t state);
void TaskLcd(void *argument);



#endif
