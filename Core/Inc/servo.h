/**
 * @file servo.h
 * @brief Servo Motor PWM Control Driver
 *
 * Controls a standard servo motor via TIM3 Channel 1 (PA6).
 * PWM at 50 Hz (20ms period):
 *   - 1ms pulse (CCR = 1000)  → 0°   (window closed)
 *   - 1.5ms pulse (CCR = 1500) → 90°  (window half-open)
 *   - 2ms pulse (CCR = 2000)  → 180° (window fully open)
 *
 * Timer config: Prescaler = 71, Period = 19999 → 72MHz/72 = 1MHz, 1MHz/20000 = 50Hz
 * Each CCR unit = 1 microsecond of pulse width
 */

#ifndef SERVO_H
#define SERVO_H

#include "stm32f1xx_hal.h"

/* ======================== Configuration ======================== */

/** @brief Pulse width for 0° position (window closed) in CCR units */
#define SERVO_POS_CLOSED    500     /* was 1000 */
#define SERVO_POS_HALF      1500
#define SERVO_POS_OPEN      2500    /* was 2000 */
/* ======================== Public Functions ======================== */

/**
 * @brief Initialize servo motor PWM output
 * @param htim Pointer to TIM3 handle (configured in PWM mode, CH1)
 */
void Servo_Init(TIM_HandleTypeDef *htim);

/**
 * @brief Set the servo angle by specifying pulse width
 * @param pulse_us Pulse width in microseconds (1000 = 0°, 1500 = 90°, 2000 = 180°)
 */
void Servo_SetPulse(uint16_t pulse_us);

/**
 * @brief Move servo to closed position (0°)
 */
void Servo_Close(void);

/**
 * @brief Move servo to half-open position (90°)
 */
void Servo_HalfOpen(void);

/**
 * @brief Move servo to fully open position (180°)
 */
void Servo_Open(void);

/**
 * @brief Update servo based on humidity value
 * @param humidity Current humidity reading in %RH
 * @param threshold Humidity threshold above which the window opens
 *
 * If humidity > threshold: servo opens (180°)
 * If humidity <= threshold: servo closes (0°)
 */
void Servo_UpdateByHumidity(float humidity, float threshold);

#endif /* SERVO_H */
