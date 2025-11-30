#ifndef _USER_TASK_H
#define _USER_TASK_H
#include "main.h"
#include "ds1307.h"
#include "18b20.h"
#include "pulse_adc.h"
#include "7seg.h"

void TaskLed(void *pvParameters);
void TaskUart(void *pvParameters);


void TaskUartReceive(void *arg);



#endif