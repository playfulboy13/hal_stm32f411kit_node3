#ifndef __PULSE_ADC_H
#define __PULSE_ADC_H

#include "main.h"

// Bi?n toàn c?c luu giá tr? ADC
extern volatile uint16_t adc_humidity_raw;
extern volatile uint8_t humidity_percent;
// Kh?i t?o ch?c nang do d? ?m
void Humidity_ADC_Init(void);

// Task x? lý do ADC
void Humidity_ADC_Task(void *argument);

#endif
