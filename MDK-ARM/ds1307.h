#ifndef _DS1307_H
#define _DS1307_H
#include "main.h"

#define DS1307_ADDRESS     (0x68 << 1)
#define EEPROM_ADDRESS     0xA0 // 24C32 có d?a ch? 0x50 << 1 = 0xA0

typedef struct {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;
} DS1307_Time_t;

typedef struct {
    DS1307_Time_t current_time;
} AppData_t;

extern AppData_t g_AppData;
extern uint8_t eeprom_buffer[32];

typedef struct {
    I2C_HandleTypeDef *hi2c;
} DS1307_Handle_t;

extern DS1307_Handle_t ds1307;

// Mutex dùng chung cho I2C
extern SemaphoreHandle_t xMutex_I2C;

bool DS1307_ReadTime(DS1307_Handle_t *ds, DS1307_Time_t *time);
uint8_t BCD_To_Dec(uint8_t bcd);
uint8_t Dec_To_BCD(uint8_t dec);
void DS1307_Task(void *params);
void DS1307_StartClock(DS1307_Handle_t *ds);
bool DS1307_SetTime(DS1307_Handle_t *ds, DS1307_Time_t *time);

bool EEPROM24C32_WriteByte(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint8_t data);
bool EEPROM24C32_ReadByte(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint8_t *data);
bool EEPROM24C32_WriteUInt16(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint16_t value);
bool EEPROM24C32_ReadUInt16(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint16_t *value);

bool EEPROM24C32_WriteFloat(DS1307_Handle_t *ds, uint16_t mem_addr, float value);
bool EEPROM24C32_ReadFloat(DS1307_Handle_t *ds, uint16_t mem_addr, float *value);

#endif
