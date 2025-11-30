#ifndef __DS18B20_H__
#define __DS18B20_H__

#include "main.h"  // ho?c stm32f4xx_hal.h tùy dòng chip


#define DS18B20_PORT        GPIOA
#define DS18B20_PIN         GPIO_PIN_15

extern float DS18B20_Temperature;

void DS18B20_Init(void);
uint8_t DS18B20_ReadTemperature(float *temperature);
void TaskDS18B20(void *argument);

#endif /* __DS18B20_H__ */
