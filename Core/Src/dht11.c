/**
 * @file dht11.c
 * @brief DHT11/DHT22 Temperature and Humidity Sensor Driver
 *
 * Supports both DHT11 (8-bit) and DHT22 (16-bit) format.
 * DHT22 encodes values as: (byte0 << 8 | byte1) / 10.0
 * Auto-detects format: if byte1 > 9, it's DHT22 format.
 */

#include "dht11.h"

static TIM_HandleTypeDef *pMicroTimer = NULL;
static DHT11_Data_t last_reading = {0};

static float temp_buffer[DHT11_FILTER_SIZE] = {0};
static float hum_buffer[DHT11_FILTER_SIZE] = {0};
static uint8_t filter_index = 0;
static uint8_t filter_count = 0;

static void DHT11_SetPinOutput(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin   = DHT11_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    g.Pull  = GPIO_NOPULL;
    HAL_GPIO_Init(DHT11_PORT, &g);
}

static void DHT11_SetPinInput(void)
{
    GPIO_InitTypeDef g = {0};
    g.Pin   = DHT11_PIN;
    g.Mode  = GPIO_MODE_INPUT;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT11_PORT, &g);
}

static void Delay_us(uint32_t us)
{
    __HAL_TIM_SET_COUNTER(pMicroTimer, 0);
    while (__HAL_TIM_GET_COUNTER(pMicroTimer) < us);
}

static uint8_t DHT11_ReadPin(void)
{
    return (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET) ? 1 : 0;
}

static uint8_t DHT11_WaitFor(uint8_t level, uint16_t timeout_us)
{
    __HAL_TIM_SET_COUNTER(pMicroTimer, 0);
    while (DHT11_ReadPin() != level) {
        if (__HAL_TIM_GET_COUNTER(pMicroTimer) > timeout_us) {
            return 0;
        }
    }
    return 1;
}

static void DHT11_UpdateFilter(float temp, float hum)
{
    temp_buffer[filter_index] = temp;
    hum_buffer[filter_index]  = hum;
    filter_index = (filter_index + 1) % DHT11_FILTER_SIZE;
    if (filter_count < DHT11_FILTER_SIZE) {
        filter_count++;
    }
}

void DHT11_Init(TIM_HandleTypeDef *htim)
{
    pMicroTimer = htim;
    HAL_TIM_Base_Start(pMicroTimer);

    DHT11_SetPinOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

    filter_count = 0;
    filter_index = 0;
}

uint8_t DHT11_Read(void)
{
    uint8_t raw_bytes[5] = {0};
    uint8_t i, j;

    /* Step 1: Send 18ms start signal */
    DHT11_SetPinOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);

    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    Delay_us(30);

    DHT11_SetPinInput();

    /* Step 2: Wait for sensor response */
    if (!DHT11_WaitFor(0, 200)) goto fail;
    if (!DHT11_WaitFor(1, 200)) goto fail;
    if (!DHT11_WaitFor(0, 200)) goto fail;

    /* Step 3: Read 40 data bits */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 8; j++) {
            if (!DHT11_WaitFor(1, 100)) goto fail;

            Delay_us(40);

            raw_bytes[i] <<= 1;
            if (DHT11_ReadPin()) {
                raw_bytes[i] |= 1;
                if (!DHT11_WaitFor(0, 100)) goto fail;
            }
        }
    }

    /* Step 4: Return pin to idle */
    DHT11_SetPinOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);

    /* Step 5: Store raw bytes */
    last_reading.humidity_int    = raw_bytes[0];
    last_reading.humidity_dec    = raw_bytes[1];
    last_reading.temperature_int = raw_bytes[2];
    last_reading.temperature_dec = raw_bytes[3];
    last_reading.checksum        = raw_bytes[4];

    /* Step 6: Validate checksum */
    uint8_t sum = raw_bytes[0] + raw_bytes[1] + raw_bytes[2] + raw_bytes[3];
    if (sum == raw_bytes[4]) {
        last_reading.valid = 1;

        /*
         * DHT22 (AM2302) format: 16-bit values
         * Humidity    = (byte0 << 8 | byte1) / 10.0
         * Temperature = (byte2 << 8 | byte3) / 10.0
         *
         * Example: bytes 2, 130, 1, 6
         *   Humidity = (2*256 + 130) / 10 = 64.2%
         *   Temperature = (1*256 + 6) / 10 = 26.2°C
         */
        uint16_t raw_hum  = ((uint16_t)raw_bytes[0] << 8) | raw_bytes[1];
        uint16_t raw_temp = ((uint16_t)raw_bytes[2] << 8) | raw_bytes[3];

        float hum  = (float)raw_hum / 10.0f;
        float temp = (float)raw_temp / 10.0f;

        /* DHT22 uses bit 15 of temperature for negative sign */
        if (raw_temp & 0x8000) {
            temp = -((float)(raw_temp & 0x7FFF) / 10.0f);
        }

        DHT11_UpdateFilter(temp, hum);
        return 1;
    } else {
        last_reading.valid = 0;
        return 0;
    }

fail:
    DHT11_SetPinOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    last_reading.valid = 0;
    return 0;
}

DHT11_Data_t DHT11_GetRawData(void)
{
    return last_reading;
}

DHT11_Filtered_t DHT11_GetFilteredData(void)
{
    DHT11_Filtered_t result = {0};

    if (filter_count == 0) {
        result.ready = 0;
        return result;
    }

    float temp_sum = 0.0f;
    float hum_sum  = 0.0f;
    for (uint8_t i = 0; i < filter_count; i++) {
        temp_sum += temp_buffer[i];
        hum_sum  += hum_buffer[i];
    }
    result.temperature = temp_sum / (float)filter_count;
    result.humidity    = hum_sum  / (float)filter_count;
    result.ready       = 1;

    return result;
}
