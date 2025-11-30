#include "18b20.h"

float DS18B20_Temperature = -1000.0f;

// === DWT Delay (c?n DWT du?c kích ho?t) ===
void DWT_Init(void) {
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk))
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void DWT_Delay_us(uint32_t us) {
    uint32_t cycles = (HAL_RCC_GetHCLKFreq() / 1000000L) * us;
    uint32_t start = DWT->CYCCNT;
    while ((DWT->CYCCNT - start) < cycles);
}

// === GPIO Control ===
static void DS18B20_SetPinOutput(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DS18B20_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DS18B20_PORT, &GPIO_InitStruct);
}

static void DS18B20_SetPinInput(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DS18B20_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DS18B20_PORT, &GPIO_InitStruct);
}

// === 1-Wire Basic ===
static void DS18B20_WriteBit(uint8_t bit) {
    DS18B20_SetPinOutput();
    HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
    if (bit) {
        DWT_Delay_us(6);
        DS18B20_SetPinInput();
        DWT_Delay_us(64);
    } else {
        DWT_Delay_us(60);
        DS18B20_SetPinInput();
        DWT_Delay_us(10);
    }
}

static uint8_t DS18B20_ReadBit(void) {
    uint8_t bit = 0;
    DS18B20_SetPinOutput();
    HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
    DWT_Delay_us(6);
    DS18B20_SetPinInput();
    DWT_Delay_us(9);
    bit = HAL_GPIO_ReadPin(DS18B20_PORT, DS18B20_PIN);
    DWT_Delay_us(55);
    return bit;
}

static void DS18B20_WriteByte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        DS18B20_WriteBit(data & 0x01);
        data >>= 1;
    }
}

static uint8_t DS18B20_ReadByte(void) {
    uint8_t value = 0;
    for (uint8_t i = 0; i < 8; i++) {
        value |= (DS18B20_ReadBit() << i);
    }
    return value;
}

static uint8_t DS18B20_Reset(void) {
    uint8_t presence = 0;
    DS18B20_SetPinOutput();
    HAL_GPIO_WritePin(DS18B20_PORT, DS18B20_PIN, GPIO_PIN_RESET);
    DWT_Delay_us(480);
    DS18B20_SetPinInput();
    DWT_Delay_us(70);
    presence = HAL_GPIO_ReadPin(DS18B20_PORT, DS18B20_PIN);
    DWT_Delay_us(410);
    return (presence == GPIO_PIN_RESET);
}

// === API ===
void DS18B20_Init(void) {
    DWT_Init();
    DS18B20_Reset();  // c?n d? kh?i d?ng c?m bi?n
}

uint8_t DS18B20_ReadTemperature(float *temperature) {
    if (!DS18B20_Reset()) return 0;

    // Ch? h? tr? 1 c?m bi?n duy nh?t => dùng SKIP ROM
    DS18B20_WriteByte(0xCC);  // SKIP ROM
    DS18B20_WriteByte(0x44);  // CONVERT T
    vTaskDelay(pdMS_TO_TICKS(750));  // Ð?i chuy?n d?i xong

    if (!DS18B20_Reset()) return 0;
    DS18B20_WriteByte(0xCC);  // SKIP ROM
    DS18B20_WriteByte(0xBE);  // READ SCRATCHPAD

    uint8_t temp_LSB = DS18B20_ReadByte();
    uint8_t temp_MSB = DS18B20_ReadByte();
    int16_t temp_raw = (temp_MSB << 8) | temp_LSB;

    // L?c các giá tr? l?i ho?c chua có nhi?t d? h?p l?
    float temp = (float)temp_raw / 16.0f;
    if (temp_raw == 0 || temp == 85.0f || temp == -127.0f || temp < -55.0f || temp > 125.0f) {
        return 0;  // Không h?p l?
    }

    // N?u n?m trong kho?ng g?n 0, làm tròn v? 0.0f
    if (temp > -0.2f && temp < 0.2f) {
        temp = 0.0f;
    }

    *temperature = temp;
    return 1;
}


// === Task s? d?ng v?i FreeRTOS ===
typedef enum { DS18B20_START_CONVERT, DS18B20_READ_TEMP } DS18B20_State_t;
DS18B20_State_t state = DS18B20_START_CONVERT;

void TaskDS18B20(void *argument) {
    DS18B20_Init();
    while (1) {
        taskENTER_CRITICAL();  // Ð?m b?o timing
        if (state == DS18B20_START_CONVERT) {
            DS18B20_Reset();
            DS18B20_WriteByte(0xCC);
            DS18B20_WriteByte(0x44);
            state = DS18B20_READ_TEMP;
        } else {
            float temp;
            if (DS18B20_ReadTemperature(&temp)) {
							if(temp>0&&temp<100)
							{
								DS18B20_Temperature = temp;
							}
                
            }
            state = DS18B20_START_CONVERT;
        }
        taskEXIT_CRITICAL();
        vTaskDelay(pdMS_TO_TICKS(750));
    }
}