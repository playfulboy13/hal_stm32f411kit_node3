#include "7seg.h"


const uint8_t ma7doan[] = {0xc0, 0xf9, 0xa4, 0xb0, 0x99, 0x92, 0x82, 0xf8, 0x80, 0x90};

// Bi?n toàn c?c dùng chung
uint8_t led_7dq[4] = {0xff, 0xff, 0xff, 0xff}; 
uint8_t led_don_byte = 0xFF;  
uint8_t relay_byte   = 0x00;  





void xuat_1_byte(uint8_t x)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        DS((x & 0x80) != 0);
        x <<= 1;
        XUNG_DICH();
    }
}

void xuat_4byte(uint8_t led_don, uint8_t relay, uint8_t cot_led7, uint8_t data_led7)
{
    xuat_1_byte(led_don);     
    xuat_1_byte(relay);       
    xuat_1_byte(cot_led7);    
    xuat_1_byte(data_led7);   
    XUNG_CHOT();
}


void giai_ma_quet(void)
{
	uint16_t rssi_1=abs(rssi);
				led_7dq[0] = 0xbf;
        led_7dq[1] = ma7doan[rssi_1/100%10];
        led_7dq[2] = ma7doan[rssi_1/10%10];
        led_7dq[3] = ma7doan[rssi_1%10];
    
}



void TaskHieuUngLED_Don(void *pvParameters) 
{
    uint8_t i = 0;
    int8_t direction = 1;
    uint8_t effect_mode = 0;
    uint16_t tick_count = 0;
    uint8_t led_state = 0;
    const uint8_t EFFECT_COUNT = 6;

    while (1)
    {
        switch (effect_mode)
        {
            case 0: // LED ch?y trái -> ph?i
                led_state = (1 << i);
                i++;
                if (i >= 8) i = 0;
                break;

            case 1: // Ping-pong
                led_state = (1 << i);
                i += direction;
                if (i == 7) direction = -1;
                if (i == 0) direction = 1;
                break;

            case 2: // Nh?p nháy toàn b?
                // Dùng static d? nh? tr?ng thái ch?p
                static uint8_t blink = 0;
                blink = !blink;
                led_state = blink ? 0xFF : 0x00;
                break;

            case 3: // D?n vào gi?a
                led_state = (1 << i) | (1 << (7 - i));
                i++;
                if (i >= 4) i = 0;
                break;

            case 4: // T?a ra t? gi?a
                led_state = (1 << (3 - i)) | (1 << (4 + i));
                i++;
                if (i >= 4) i = 0;
                break;

            case 5: // B?t d?n t?ng LED, r?i t?t toàn b?
                if (i < 8) {
                    led_state |= (1 << i);
                    i++;
                } else {
                    vTaskDelay(pdMS_TO_TICKS(300));
                    led_state = 0x00;
                    i = 0;
                }
                break;

            default:
                led_state = 0x00;
                break;
        }

        led_don_byte = led_state;

        tick_count++;
        if (tick_count >= 33) // ~5 giây
        {
            tick_count = 0;
            effect_mode = (effect_mode + 1) % EFFECT_COUNT;
            i = 0;
            direction = 1;
            led_state = 0x00;
        }

        vTaskDelay(pdMS_TO_TICKS(150));
    }
}




void TaskHienThi(void *pvParameters)
{
    while (1)
    {
        giai_ma_quet();

        taskENTER_CRITICAL();
        //RELAY_QA_OFF();
       // RELAY_QB_OFF();
       // RELAY_QC_OFF();
        //RELAY_QD_OFF();
		//	relay_byte=0x00;
        taskEXIT_CRITICAL();

        vTaskDelay(pdMS_TO_TICKS(200)); 
    }
}



void TaskXuat595(void *pvParameters)
{
    uint8_t cot = 0;
    uint8_t relay_copy;
    uint8_t led_don_copy;

    while (1)
    {
			
        taskENTER_CRITICAL();
        relay_byte = relay_byte;
        led_don_copy = led_don_byte;
        taskEXIT_CRITICAL();

        xuat_4byte(led_don_byte, relay_state, ~(1 << cot), led_7dq[cot]);

        cot = (cot + 1) % 4;
        vTaskDelay(pdMS_TO_TICKS(5));  
    }
}

