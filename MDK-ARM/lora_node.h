#ifndef _LORA_NODE_H
#define _LORA_NODE_H

#include "main.h"

#include "7seg.h"

extern uint8_t relay_state;

extern int rssi;
extern char debug[256];
extern uint8_t counter;

void lora_init_config(void);


void TaskNode(void *pvParameters);
void TaskRelay(void *pvParameters);

#endif