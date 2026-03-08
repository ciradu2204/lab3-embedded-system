/**
 * @file servo.c
 * @brief Servo Motor PWM Control Driver
 *
 * Uses TIM3 Channel 1 (PA6) to generate a 50 Hz PWM signal.
 * The Compare/Capture Register (CCR1) value directly sets the
 * pulse width in microseconds (since the timer ticks at 1 MHz).
 */

#include "servo.h"

/* ======================== Private Variables ======================== */

static TIM_HandleTypeDef *pServoTimer = NULL;

/* ======================== Public Functions ======================== */

void Servo_Init(TIM_HandleTypeDef *htim)
{
    pServoTimer = htim;
    HAL_TIM_PWM_Start(pServoTimer, TIM_CHANNEL_1);

    /* Start at closed position */
    Servo_Close();
}

void Servo_SetPulse(uint16_t pulse_us)
{
    if (pServoTimer == NULL) return;

    /* Clamp to safe range */
    if (pulse_us < 500)  pulse_us = 500;
    if (pulse_us > 2500) pulse_us = 2500;

    __HAL_TIM_SET_COMPARE(pServoTimer, TIM_CHANNEL_1, pulse_us);
}

void Servo_Close(void)
{
    Servo_SetPulse(SERVO_POS_CLOSED);
}

void Servo_HalfOpen(void)
{
    Servo_SetPulse(SERVO_POS_HALF);
}

void Servo_Open(void)
{
    Servo_SetPulse(SERVO_POS_OPEN);
}

void Servo_UpdateByHumidity(float humidity, float threshold)
{
    if (humidity > threshold) {
        Servo_Open();
    } else {
        Servo_Close();
    }
}
