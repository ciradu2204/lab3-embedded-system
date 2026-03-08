/**
 * @file led_indicator.h
 * @brief RGB LED Temperature Zone Indicator
 *
 * Controls three separate LEDs (Red, Green, Yellow) to indicate
 * the current temperature zone:
 *   - GREEN  (PC1): Comfortable zone (27°C – 30°C)
 *   - YELLOW (PB0): Caution zone (31°C – 35°C)
 *   - RED    (PC0): Danger zone (below 27°C or above 35°C)
 *
 * Custom thresholds can be adjusted via the constants below.
 * Wiring: Each LED shorter leg → 220Ω resistor → GPIO pin.
 *         All longer legs (anodes) → GND rail.
 *
 * Note: LEDs are active-HIGH — GPIO HIGH turns the LED ON.
 * If your LEDs have longer leg to GND, they are active-HIGH
 * (current flows from GPIO through LED to GND).
 */

#ifndef LED_INDICATOR_H
#define LED_INDICATOR_H

#include "stm32f1xx_hal.h"

/* ======================== Pin Definitions ======================== */

#define LED_RED_PORT        GPIOC
#define LED_RED_PIN         GPIO_PIN_0      /**< PC0 — Red LED */

#define LED_GREEN_PORT      GPIOC
#define LED_GREEN_PIN       GPIO_PIN_1      /**< PC1 — Green LED */

#define LED_YELLOW_PORT     GPIOB
#define LED_YELLOW_PIN      GPIO_PIN_0      /**< PB0 — Yellow LED */

/* ======================== Temperature Thresholds ======================== */

/**
 * Custom temperature thresholds (justification in lab report):
 *
 * Since simulating exact temperatures in-lab is difficult (DHT11 typically
 * reads ~24-28°C at room temperature), thresholds are set to make all
 * three zones demonstrable by breathing on the sensor or using a heat source.
 *
 * GREEN  zone: 24°C to 28°C  (normal room temperature)
 * YELLOW zone: 29°C to 32°C  (slightly elevated, reachable by breathing on sensor)
 * RED    zone: below 24°C or above 32°C (cold or hot extremes)
 */
#define TEMP_COMFORTABLE_LOW    24.0f   /**< Lower bound of green/comfortable zone */
#define TEMP_COMFORTABLE_HIGH   28.0f   /**< Upper bound of green/comfortable zone */
#define TEMP_CAUTION_HIGH       32.0f   /**< Upper bound of yellow/caution zone */

/* Anything below COMFORTABLE_LOW or above CAUTION_HIGH → RED (danger) */

/* ======================== Zone Enumeration ======================== */

typedef enum {
    ZONE_COMFORTABLE,   /**< Green LED — normal temperature */
    ZONE_CAUTION,       /**< Yellow LED — warm / caution */
    ZONE_DANGER         /**< Red LED — too cold or too hot */
} TempZone_t;

/* ======================== Public Functions ======================== */

/**
 * @brief Initialize LED GPIO pins (ensure clocks are enabled in CubeMX)
 */
void LED_Init(void);

/**
 * @brief Turn all LEDs off
 */
void LED_AllOff(void);

/**
 * @brief Set a specific LED on, turning others off
 * @param zone The temperature zone to indicate
 */
void LED_SetZone(TempZone_t zone);

/**
 * @brief Determine the zone and update LEDs based on temperature
 * @param temperature Current temperature in °C
 * @return The determined temperature zone
 */
TempZone_t LED_UpdateByTemperature(float temperature);

#endif /* LED_INDICATOR_H */
