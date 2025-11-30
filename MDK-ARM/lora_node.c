#include "lora_node.h"

#include "LoRa.h"


#define FRAME_START   0xAA
#define FRAME_END     0x55

#define CMD_READ_REQ  0x00
#define CMD_READ_ACK  0x01


uint8_t relay_state;

char debug[256];

LoRa myLoRa;
int g_count = 0;
float g_temp = 0.0f;
int rssi = 0;

uint8_t counter;

void lora_init_config(void)
{
		myLoRa = newLoRa();
    myLoRa.CS_port         = NSS_GPIO_Port;
    myLoRa.CS_pin          = NSS_Pin;
    myLoRa.reset_port      = RST_GPIO_Port;
    myLoRa.reset_pin       = RST_Pin;
    myLoRa.DIO0_port       = DIO_GPIO_Port;
    myLoRa.DIO0_pin        = DIO_Pin;
    myLoRa.hSPIx           = &hspi1;

    myLoRa.frequency             = 435;
    myLoRa.spredingFactor        = SF_7;
    myLoRa.bandWidth             = BW_125KHz;
    myLoRa.crcRate               = CR_4_5;
    myLoRa.power                 = POWER_20db;
    myLoRa.overCurrentProtection = 100;
    myLoRa.preamble              = 8;

    LoRa_init(&myLoRa);
}


uint16_t crc16_ccitt(const uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFF;

    for (uint16_t i = 0; i < length; i++)
    {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t j = 0; j < 8; j++)
        {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}

void float_to_bytes(float f, uint8_t *buf)
{
    union {
        float f;
        uint8_t b[4];
    } u;
    u.f = f;
    memcpy(buf, u.b, 4);
}

float bytes_to_float(uint8_t *buf)
{
    union {
        float f;
        uint8_t b[4];
    } u;
    memcpy(u.b, buf, 4);
    return u.f;
}

/*

#define CMD_ACK        0xA1
#define CMD_RELAY_CTRL 0xB1

void TaskNode(void *pvParameters)
{
    lora_init_config();

    uint8_t rx_buf[32];
    uint8_t size;

    uint8_t node_id = 0x03;

    float sensor[8] = {
        12.34, 56.78, 90.12, 34.56,
        78.90, 11.22, 33.44, 55.66
    };

    uint8_t custom_param = 0x55;

    uint8_t relay_byte = 0x00; // tr?ng thái relay hi?n t?i
    static uint8_t last_relay_state = 0xFF; // tránh spam debug relay

    LoRa_startReceiving(&myLoRa);

    while (1)
    {
        if (lora_flag)
        {
            lora_flag = 0;
					
            size = LoRa_receive(&myLoRa, rx_buf, sizeof(rx_buf));
            rssi = LoRa_getRSSI(&myLoRa);

            // ================================
            // 1) X? LÝ L?NH ÐI?U KHI?N RELAY
            // ================================
            if (size == 5 &&
                rx_buf[0] == FRAME_START &&
                rx_buf[1] == node_id &&
                rx_buf[2] == CMD_RELAY_CTRL &&
                rx_buf[4] == FRAME_END)
            {
                relay_state = rx_buf[3];

            
                // Debug UART ch? khi thay d?i state
                if (relay_state != last_relay_state)
                {
                    last_relay_state = relay_state;
                    char debug[64];
                    sprintf(debug, "NODE %02X RELAY CMD: state=0x%02X, relay_byte=0x%02X\r\n",
                            node_id, relay_state, relay_byte);
                    HAL_UART_Transmit(&huart1, (uint8_t*)debug, strlen(debug), 50);
                }

                LoRa_startReceiving(&myLoRa);
                vTaskDelay(pdMS_TO_TICKS(5));
                continue; // b? qua ph?n x? lý CMD_READ_REQ
            }

            // ================================
            // 2) X? LÝ L?NH Ð?C SENSOR (gi? nguyên)
            // ================================
            if (size >= 4 &&
                rx_buf[0] == FRAME_START &&
                rx_buf[1] == node_id &&
                rx_buf[2] == CMD_READ_REQ &&
                rx_buf[3] == FRAME_END)
            {
                HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);

                // C?p nh?t sensor
                memcpy(&sensor[0], &DS18B20_Temperature, sizeof(float)); // 18B20 TEMP
                sensor[1] = humidity_percent; // HUMIDITY
                sensor[2] = rssi;
                sensor[3] = g_AppData.current_time.hours;
                sensor[4] = g_AppData.current_time.minutes;
                sensor[5] = g_AppData.current_time.seconds;

                // Build reply
                uint8_t reply[64];
                uint8_t idx = 0;

                reply[idx++] = FRAME_START;
                reply[idx++] = node_id;
                reply[idx++] = 34; // LEN_DATA

                for (int i = 0; i < 8; i++)
                {
                    float_to_bytes(sensor[i], &reply[idx]);
                    idx += 4;
                }

                reply[idx++] = counter++;
                reply[idx++] = custom_param;

                uint16_t crc = crc16_ccitt(&reply[1], 1 + 1 + 34);
                reply[idx++] = (crc >> 8) & 0xFF;
                reply[idx++] = crc & 0xFF;

                reply[idx++] = FRAME_END;

                // G?i reply
                LoRa_transmit(&myLoRa, reply, idx, 100);

                // G?i ACK
                uint8_t ack[4] = {FRAME_START, node_id, CMD_ACK, FRAME_END};
                LoRa_transmit(&myLoRa, ack, 4, 50);

                LoRa_startReceiving(&myLoRa);
                vTaskDelay(pdMS_TO_TICKS(5));
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

*/


#define CMD_RELAY_CTRL   0xB1
#define CMD_ACK          0xA1

void TaskNode(void *pvParameters)
{
    lora_init_config();

    uint8_t rx_buf[32];
    uint8_t size;

    uint8_t node_id = 0x03;

    float sensor[8] = {
        12.34, 56.78, 90.12, 34.56,
        78.90, 11.22, 33.44, 55.66
    };

    uint8_t custom_param = 0x55;

    LoRa_startReceiving(&myLoRa);

    while (1)
    {
        if (lora_flag)
        {
            lora_flag = 0;

            size = LoRa_receive(&myLoRa, rx_buf, sizeof(rx_buf));
            rssi = LoRa_getRSSI(&myLoRa);

            // Khung không h?p l?
            if (size < 4 || rx_buf[0] != FRAME_START || rx_buf[size-1] != FRAME_END)
                goto CONTINUE_RECEIVE;

            // ======================================
            //      1) X? LÝ L?NH ÐI?U KHI?N RELAY
            // ======================================
            if (size >= 7 &&
                rx_buf[1] == node_id &&
                rx_buf[2] == CMD_RELAY_CTRL)
            {
                relay_state = rx_buf[3];

                // tính CRC: node_id + CMD + relay_state
                uint16_t crc_recv = (rx_buf[4] << 8) | rx_buf[5];
                uint16_t crc_calc = crc16_ccitt(&rx_buf[1], 3);

                if (crc_recv == crc_calc)
                {
                    char debug[64];
                    sprintf(debug,
                            "NODE %02X RELAY CMD: state=0x%02X\r\n",
                            node_id, relay_state);
                    HAL_UART_Transmit(&huart1,
                                      (uint8_t*)debug, strlen(debug), 50);
                }
                else
                {
                    HAL_UART_Transmit(&huart1,
                        (uint8_t*)"NODE RELAY CMD CRC ERROR\r\n",
                        28, 50);
                }

                goto CONTINUE_RECEIVE;
            }

            // ======================================
            //      2) X? LÝ L?NH Ð?C SENSOR
            // ======================================
            if (size == 4 &&
                rx_buf[1] == node_id &&
                rx_buf[2] == CMD_READ_REQ)
            {
                HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);

                // C?p nh?t sensor
                memcpy(&sensor[0], &DS18B20_Temperature, sizeof(float)); // 18B20 TEMP
                sensor[1] = humidity_percent; // HUMIDITY
                sensor[2] = rssi;
                sensor[3] = g_AppData.current_time.hours;
                sensor[4] = g_AppData.current_time.minutes;
                sensor[5] = g_AppData.current_time.seconds;

                uint8_t reply[64];
                uint8_t idx = 0;

                reply[idx++] = FRAME_START;
                reply[idx++] = node_id;
                reply[idx++] = 34; // LEN DATA

                for (int i = 0; i < 8; i++)
                {
                    float_to_bytes(sensor[i], &reply[idx]);
                    idx += 4;
                }

                reply[idx++] = counter++;
                reply[idx++] = custom_param;

                uint16_t crc = crc16_ccitt(&reply[1], 1 + 1 + 34);
                reply[idx++] = (crc >> 8) & 0xFF;
                reply[idx++] = crc & 0xFF;

                reply[idx++] = FRAME_END;

                // G?i DATA FRAME
                LoRa_transmit(&myLoRa, reply, idx, 100);

                // G?i ACK FRAME
                uint8_t ack[4] = {FRAME_START, node_id, CMD_ACK, FRAME_END};
                LoRa_transmit(&myLoRa, ack, 4, 50);

                LoRa_startReceiving(&myLoRa);
                vTaskDelay(pdMS_TO_TICKS(5));

                goto CONTINUE_RECEIVE;
            }

CONTINUE_RECEIVE:
            LoRa_startReceiving(&myLoRa);
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void TaskRelay(void *pvParameters)
{
	while(1)
	{
		relay_byte=relay_state;
		vTaskDelay(pdMS_TO_TICKS(200));
	}
}





