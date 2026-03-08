/**
 * @file dht11.h
 * @brief DHT11 Temperature and Humidity Sensor Driver
 *
 * The DHT11 single-wire protocol is read using precise microsecond
 * timing (polling within the read function). Reads are triggered
 * by TIM2 interrupt every 2 seconds — no main-loop polling.
 *
 * Implements a moving average filter over the last 5 readings.
 *
 * Hardware: DHT11 DATA pin connected to PA4 with 10kΩ pull-up to 3.3V
 */

#ifndef DHT11_H
#define DHT11_H

#include "stm32f1xx_hal.h"

/* ======================== Configuration ======================== */

#define DHT11_PORT          GPIOA
#define DHT11_PIN           GPIO_PIN_4

/* Moving average filter depth */
#define DHT11_FILTER_SIZE   5

/* ======================== Data Structures ======================== */

/**
 * @brief DHT11 reading result
 */
typedef struct {
    uint8_t humidity_int;       /**< Humidity integer part */
    uint8_t humidity_dec;       /**< Humidity decimal part */
    uint8_t temperature_int;    /**< Temperature integer part */
    uint8_t temperature_dec;    /**< Temperature decimal part */
    uint8_t checksum;           /**< Checksum byte */
    uint8_t valid;              /**< 1 if checksum passed, 0 otherwise */
} DHT11_Data_t;

/**
 * @brief Filtered (averaged) sensor values
 */
typedef struct {
    float temperature;          /**< Averaged temperature in °C */
    float humidity;             /**< Averaged humidity in %RH */
    uint8_t ready;              /**< 1 if at least one valid reading exists */
} DHT11_Filtered_t;

/* ======================== Public Functions ======================== */

/**
 * @brief Initialize the DHT11 driver
 * @param htim Pointer to TIM handle used for microsecond timing (TIM1)
 */
void DHT11_Init(TIM_HandleTypeDef *htim);

/**
 * @brief Perform a complete DHT11 read (call from main loop when flag is set)
 * @return 1 if valid data was read, 0 if read failed
 *
 * This function takes ~25ms to complete (18ms start + ~5ms data).
 * Call it when the TIM2 interrupt sets a flag, not in a polling loop.
 */
uint8_t DHT11_Read(void);

/**
 * @brief Get the latest raw reading
 * @return DHT11_Data_t structure with raw sensor data
 */
DHT11_Data_t DHT11_GetRawData(void);

/**
 * @brief Get the filtered (moving average) sensor values
 * @return DHT11_Filtered_t structure with averaged temperature and humidity
 */
DHT11_Filtered_t DHT11_GetFilteredData(void);

#endif /* DHT11_H */
