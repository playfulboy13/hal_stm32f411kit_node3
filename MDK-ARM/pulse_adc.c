#include "pulse_adc.h"

// Bi?n toàn c?c ch?a giá tr? ADC
volatile uint16_t adc_humidity_raw = 0;

volatile uint8_t humidity_percent = 0;

// Handle
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim1;

// Hàm n?i b?
static void MX_ADC1_Init(void);
static void MX_TIM1_Init(void);
static void MX_GPIO_Init(void);

// Hàm kh?i t?o toàn b? h? th?ng do d? ?m (PWM + ADC)
void Humidity_ADC_Init(void) {
    MX_GPIO_Init();
    MX_TIM1_Init();
    MX_ADC1_Init();

    // Start PWM trên TIM1_CH1 (PA8)
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);

    // Start ADC liên t?c
    HAL_ADC_Start(&hadc1);
}

void Humidity_ADC_Task(void *argument) {
    const uint16_t adc_min = 128;
    const uint16_t adc_max = 2080;

    // Moving average buffer
    #define MA_WINDOW_SIZE 5
    static uint16_t ma_buffer[MA_WINDOW_SIZE] = {0};
    static uint8_t ma_index = 0;
    static uint8_t ma_count = 0;

    for (;;) {
        // 1. B?t PWM (n?u chua b?t liên t?c)
        

        // 2. Ch? ?n d?nh
        vTaskDelay(pdMS_TO_TICKS(10)); // delay 10ms

        // 3. Ð?c ADC khi PWM dang ch?y
        if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
            adc_humidity_raw = HAL_ADC_GetValue(&hadc1);

            // 4. Tính ph?n tram d? ?m vào bi?n t?m
            uint16_t temp_percent = 0;

            if (adc_humidity_raw < adc_min)
                temp_percent = 100;
            else if (adc_humidity_raw > adc_max)
                temp_percent = 0;
            else
                temp_percent = (adc_max - adc_humidity_raw) * 100 / (adc_max - adc_min);

            // 5. Ch? tính n?u temp_percent > 0
            if (temp_percent > 0) {
                // Thêm giá tr? m?i vào buffer
                ma_buffer[ma_index++] = temp_percent;
                if (ma_index >= MA_WINDOW_SIZE) ma_index = 0;

                if (ma_count < MA_WINDOW_SIZE) ma_count++;

                // Tính trung bình
                uint32_t sum = 0;
                for (uint8_t i = 0; i < ma_count; i++) {
                    sum += ma_buffer[i];
                }

                humidity_percent = sum / ma_count;
            }

            // N?u temp_percent = 0 ? gi? nguyên humidity_percent hi?n t?i
        }

        // 6. Ðo m?i 1 giây (ho?c nhanh hon n?u mu?n ph?n ?ng nhanh hon)
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}





// ------------------------- GPIO Init ---------------------------
static void MX_GPIO_Init(void) {
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // PA8: TIM1_CH1 (PWM Output)
    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF1_TIM1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // PA4: ADC1_IN4
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

// ------------------------- TIM1 PWM Init ---------------------------
static void MX_TIM1_Init(void) {
    __HAL_RCC_TIM1_CLK_ENABLE();

    TIM_OC_InitTypeDef sConfigOC = {0};

    htim1.Instance = TIM1;
    htim1.Init.Prescaler = 84 - 1;             // 1 MHz (84MHz / 84)
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = 1000 - 1;              // 1 kHz PWM
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    HAL_TIM_PWM_Init(&htim1);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 500;                     // 50% duty cycle
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_1);

    // ?? Kh?i d?ng PWM LUÔN t?i dây — không c?n g?i l?i trong task
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
}

// ------------------------- ADC1 Init ---------------------------
static void MX_ADC1_Init(void) {
    __HAL_RCC_ADC1_CLK_ENABLE();

    hadc1.Instance = ADC1;
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.ScanConvMode = DISABLE;
    hadc1.Init.ContinuousConvMode = ENABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
	
    HAL_ADC_Init(&hadc1);

    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = ADC_CHANNEL_4;          // PA4
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
		
}
