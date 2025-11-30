#ifndef _7SEG_H
#define _7SEG_H
#include "main.h"
#include "lora_node.h"

#define DS(x) HAL_GPIO_WritePin(DS_GPIO_Port,DS_Pin,(x)?(GPIO_PIN_SET):(GPIO_PIN_RESET))
#define SH_CP(x) HAL_GPIO_WritePin(SH_CP_GPIO_Port,SH_CP_Pin,(x)?(GPIO_PIN_SET):(GPIO_PIN_RESET))
#define ST_CP(x) HAL_GPIO_WritePin(SH_CP_GPIO_Port,ST_CP_Pin,(x)?(GPIO_PIN_SET):(GPIO_PIN_RESET))
#define XUNG_DICH() {SH_CP(1);SH_CP(0);}
#define XUNG_CHOT() {ST_CP(1),ST_CP(0);}

#define RELAY_QA_ON()   (relay_byte |=  0x01) 
#define RELAY_QB_ON()   (relay_byte |=  0x02) 
#define RELAY_QC_ON()   (relay_byte |=  0x04)  
#define RELAY_QD_ON()   (relay_byte |=  0x08)  

// T?t relay
#define RELAY_QA_OFF()  (relay_byte &= ~0x01)
#define RELAY_QB_OFF()  (relay_byte &= ~0x02)
#define RELAY_QC_OFF()  (relay_byte &= ~0x04)
#define RELAY_QD_OFF()  (relay_byte &= ~0x08)

extern uint8_t led_don_byte;  
extern uint8_t relay_byte;  


extern const uint8_t ma7doan[];
extern uint8_t led_7dq[];
extern uint8_t tt8led;
void xuat_1_byte(uint8_t x);
void xuat_8led_7doan(uint8_t cot_hthi,uint8_t so_hthi);
void tat_8led_7doan(void);
void TaskHienThi(void *pvParameters)__attribute__((noreturn));
void xuat_4byte(uint8_t led_don, uint8_t relay, uint8_t cot_led7, uint8_t data_led7);
void TaskHieuUngLED_Don(void *pvParameters);
void TaskXuat595(void *pvParameters);
void giai_ma_quet(void);
void giai_ma_quet_2(void);
#endif