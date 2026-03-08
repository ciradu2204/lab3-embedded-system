/**
 * @file led_indicator.c
 * @brief RGB LED Temperature Zone Indicator
 *
 * Drives three LEDs based on temperature thresholds.
 * Only one LED is active at a time to clearly indicate the current zone.
 */

#include "led_indicator.h"

/* ======================== Public Functions ======================== */

void LED_Init(void)
{
    /* GPIO clocks and pin configuration are handled by CubeMX-generated
     * MX_GPIO_Init(). This function ensures all LEDs start OFF. */
    LED_AllOff();
}

void LED_AllOff(void)
{
    HAL_GPIO_WritePin(LED_RED_PORT,    LED_RED_PIN,    GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_GREEN_PORT,  LED_GREEN_PIN,  GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_YELLOW_PORT, LED_YELLOW_PIN, GPIO_PIN_RESET);
}

void LED_SetZone(TempZone_t zone)
{
    LED_AllOff();

    switch (zone) {
    case ZONE_COMFORTABLE:
        HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_SET);
        break;

    case ZONE_CAUTION:
        HAL_GPIO_WritePin(LED_YELLOW_PORT, LED_YELLOW_PIN, GPIO_PIN_SET);
        break;

    case ZONE_DANGER:
        HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, GPIO_PIN_SET);
        break;

    default:
        break;
    }
}

TempZone_t LED_UpdateByTemperature(float temperature)
{
    TempZone_t zone;

    if (temperature >= TEMP_COMFORTABLE_LOW && temperature <= TEMP_COMFORTABLE_HIGH) {
        zone = ZONE_COMFORTABLE;
    } else if (temperature > TEMP_COMFORTABLE_HIGH && temperature <= TEMP_CAUTION_HIGH) {
        zone = ZONE_CAUTION;
    } else {
        zone = ZONE_DANGER;
    }

    LED_SetZone(zone);
    return zone;
}
