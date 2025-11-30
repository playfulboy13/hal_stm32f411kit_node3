#include "ds1307.h"


AppData_t g_AppData;
uint8_t eeprom_buffer[32];
DS1307_Handle_t ds1307;

// Extern mutex dùng chung cho I2C
extern SemaphoreHandle_t xMutex_I2C;

uint8_t BCD_To_Dec(uint8_t bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

uint8_t Dec_To_BCD(uint8_t dec) {
    return ((dec / 10) << 4) | (dec % 10);
}

bool DS1307_ReadTime(DS1307_Handle_t *ds, DS1307_Time_t *time) {
    uint8_t buffer[7];
    uint8_t start_addr = 0x00;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        if (HAL_I2C_Master_Transmit(ds->hi2c, DS1307_ADDRESS, &start_addr, 1, 100) != HAL_OK ||
            HAL_I2C_Master_Receive(ds->hi2c, DS1307_ADDRESS, buffer, 7, 100) != HAL_OK) {
            xSemaphoreGive(xMutex_I2C);
            return false;
        }

        time->seconds = BCD_To_Dec(buffer[0] & 0x7F);
        time->minutes = BCD_To_Dec(buffer[1]);
        time->hours   = BCD_To_Dec(buffer[2] & 0x3F);
        time->day     = BCD_To_Dec(buffer[3]);
        time->date    = BCD_To_Dec(buffer[4]);
        time->month   = BCD_To_Dec(buffer[5]);
        time->year    = BCD_To_Dec(buffer[6]);

        xSemaphoreGive(xMutex_I2C);
        return true;
    }

    return false;
}

void DS1307_StartClock(DS1307_Handle_t *ds) {
    uint8_t sec_reg = 0;
    uint8_t start_addr = 0x00;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        if (HAL_I2C_Master_Transmit(ds->hi2c, DS1307_ADDRESS, &start_addr, 1, 100) == HAL_OK &&
            HAL_I2C_Master_Receive(ds->hi2c, DS1307_ADDRESS, &sec_reg, 1, 100) == HAL_OK) {

            sec_reg &= 0x7F;
            HAL_I2C_Mem_Write(ds->hi2c, DS1307_ADDRESS, 0x00, 1, &sec_reg, 1, 100);
        }
        xSemaphoreGive(xMutex_I2C);
    }
}

void DS1307_EnableSquareWave_1Hz(DS1307_Handle_t *ds) {
    uint8_t ctrl_reg = 0x10;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        HAL_I2C_Mem_Write(ds->hi2c, DS1307_ADDRESS, 0x07, 1, &ctrl_reg, 1, 100);
        xSemaphoreGive(xMutex_I2C);
    }
}

void DS1307_Task(void *params) {
    ds1307.hi2c = &hi2c1;

    DS1307_StartClock(&ds1307);
    DS1307_EnableSquareWave_1Hz(&ds1307);
	
	 		DS1307_Time_t initial_time = {
        .seconds = 00,
        .minutes = 27,
        .hours   = 12,
        .day     = 22,   // Ch? Nh?t (Sunday)
        .date    = 3,
        .month   = 7,
        .year    = 25   // tuong duong 2025
    };
    //DS1307_SetTime(&ds1307, &initial_time);  
			

    while (1) {
        if (DS1307_ReadTime(&ds1307, &g_AppData.current_time)) {
            // x? lý th?i gian n?u c?n
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

bool DS1307_SetTime(DS1307_Handle_t *ds, DS1307_Time_t *time) {
    uint8_t buffer[8];
    buffer[0] = 0x00;

    buffer[1] = Dec_To_BCD(time->seconds) & 0x7F;
    buffer[2] = Dec_To_BCD(time->minutes);
    buffer[3] = Dec_To_BCD(time->hours) & 0x3F;
    buffer[4] = Dec_To_BCD(time->day);
    buffer[5] = Dec_To_BCD(time->date);
    buffer[6] = Dec_To_BCD(time->month);
    buffer[7] = Dec_To_BCD(time->year);

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool result = HAL_I2C_Master_Transmit(ds->hi2c, DS1307_ADDRESS, buffer, 8, 100) == HAL_OK;
        xSemaphoreGive(xMutex_I2C);
        return result;
    }

    return false;
}

bool EEPROM24C32_WriteByte(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint8_t data) {
    uint8_t buf[3];
    buf[0] = (mem_addr >> 8) & 0xFF;
    buf[1] = mem_addr & 0xFF;
    buf[2] = data;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool result = HAL_I2C_Master_Transmit(hi2c, EEPROM_ADDRESS, buf, 3, HAL_MAX_DELAY) == HAL_OK;
        vTaskDelay(pdMS_TO_TICKS(5));
        xSemaphoreGive(xMutex_I2C);
        return result;
    }

    return false;
}

bool EEPROM24C32_ReadByte(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint8_t *data) {
    uint8_t addr_buf[2];
    addr_buf[0] = (mem_addr >> 8) & 0xFF;
    addr_buf[1] = mem_addr & 0xFF;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool result = HAL_I2C_Master_Transmit(hi2c, EEPROM_ADDRESS, addr_buf, 2, HAL_MAX_DELAY) == HAL_OK &&
                      HAL_I2C_Master_Receive(hi2c, EEPROM_ADDRESS, data, 1, HAL_MAX_DELAY) == HAL_OK;
        xSemaphoreGive(xMutex_I2C);
        return result;
    }

    return false;
}

bool EEPROM24C32_WriteUInt16(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint16_t value) {
    uint8_t buf[4];
    buf[0] = (mem_addr >> 8) & 0xFF;
    buf[1] = mem_addr & 0xFF;
    buf[2] = (value >> 8) & 0xFF;
    buf[3] = value & 0xFF;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool result = HAL_I2C_Master_Transmit(hi2c, EEPROM_ADDRESS, buf, 4, HAL_MAX_DELAY) == HAL_OK;
        vTaskDelay(pdMS_TO_TICKS(5));
        xSemaphoreGive(xMutex_I2C);
        return result;
    }

    return false;
}

bool EEPROM24C32_ReadUInt16(I2C_HandleTypeDef *hi2c, uint16_t mem_addr, uint16_t *value) {
    uint8_t addr_buf[2];
    uint8_t data_buf[2];

    addr_buf[0] = (mem_addr >> 8) & 0xFF;
    addr_buf[1] = mem_addr & 0xFF;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool ok = HAL_I2C_Master_Transmit(hi2c, EEPROM_ADDRESS, addr_buf, 2, HAL_MAX_DELAY) == HAL_OK &&
                  HAL_I2C_Master_Receive(hi2c, EEPROM_ADDRESS, data_buf, 2, HAL_MAX_DELAY) == HAL_OK;

        if (ok) {
            *value = ((uint16_t)data_buf[0] << 8) | data_buf[1];
        }

        xSemaphoreGive(xMutex_I2C);
        return ok;
    }

    return false;
}

bool EEPROM24C32_WriteFloat(DS1307_Handle_t *ds, uint16_t mem_addr, float value) {
    uint8_t buf[6];
    uint8_t *float_ptr = (uint8_t *)&value;

    buf[0] = (mem_addr >> 8) & 0xFF;
    buf[1] = mem_addr & 0xFF;
    buf[2] = float_ptr[0];
    buf[3] = float_ptr[1];
    buf[4] = float_ptr[2];
    buf[5] = float_ptr[3];

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool result = HAL_I2C_Master_Transmit(ds->hi2c, EEPROM_ADDRESS, buf, 6, HAL_MAX_DELAY) == HAL_OK;
        vTaskDelay(pdMS_TO_TICKS(5));
        xSemaphoreGive(xMutex_I2C);
        return result;
    }

    return false;
}

bool EEPROM24C32_ReadFloat(DS1307_Handle_t *ds, uint16_t mem_addr, float *value) {
    uint8_t addr_buf[2];
    uint8_t data_buf[4];

    addr_buf[0] = (mem_addr >> 8) & 0xFF;
    addr_buf[1] = mem_addr & 0xFF;

    if (xSemaphoreTake(xMutex_I2C, pdMS_TO_TICKS(100)) == pdTRUE) {
        bool ok = (HAL_I2C_Master_Transmit(ds->hi2c, EEPROM_ADDRESS, addr_buf, 2, HAL_MAX_DELAY) == HAL_OK) &&
                  (HAL_I2C_Master_Receive(ds->hi2c, EEPROM_ADDRESS, data_buf, 4, HAL_MAX_DELAY) == HAL_OK);

        if (ok) {
            memcpy(value, data_buf, 4);
        }

        xSemaphoreGive(xMutex_I2C);
        return ok;
    }

    return false;
}
