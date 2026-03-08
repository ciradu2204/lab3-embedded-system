/**
 * @file lcd_i2c.c
 * @brief 16x2 LCD Driver via PCF8574 I2C Backpack
 *
 * Fixed initialization with longer delays for reliability.
 */

#include "lcd_i2c.h"
#include <stdio.h>
#include <string.h>

static I2C_HandleTypeDef *pLcdI2C = NULL;

/**
 * @brief Send a single byte to the PCF8574 via I2C
 */
static void LCD_I2C_Write(uint8_t data)
{
    HAL_I2C_Master_Transmit(pLcdI2C, LCD_I2C_ADDR, &data, 1, HAL_MAX_DELAY);
}

/**
 * @brief Pulse the Enable pin
 */
static void LCD_PulseEnable(uint8_t data)
{
    LCD_I2C_Write(data | LCD_ENABLE);
    HAL_Delay(2);
    LCD_I2C_Write(data & ~LCD_ENABLE);
    HAL_Delay(2);
}

/**
 * @brief Send a 4-bit nibble
 */
static void LCD_SendNibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = (nibble & 0xF0) | LCD_BACKLIGHT | rs;
    LCD_I2C_Write(data);
    LCD_PulseEnable(data);
}

/**
 * @brief Send a full byte as two nibbles
 */
static void LCD_SendByte(uint8_t byte, uint8_t rs)
{
    LCD_SendNibble(byte & 0xF0, rs);
    LCD_SendNibble((byte << 4) & 0xF0, rs);
}

static void LCD_SendCommand(uint8_t cmd)
{
    LCD_SendByte(cmd, 0);
    if (cmd == LCD_CMD_CLEAR || cmd == LCD_CMD_HOME) {
        HAL_Delay(5);
    } else {
        HAL_Delay(1);
    }
}

static void LCD_SendData(uint8_t data)
{
    LCD_SendByte(data, LCD_RS);
}

void LCD_Init(I2C_HandleTypeDef *hi2c)
{
    pLcdI2C = hi2c;

    /* Wait for LCD controller to power up fully */
    HAL_Delay(100);

    /* Send backlight ON, all other bits low */
    LCD_I2C_Write(LCD_BACKLIGHT);
    HAL_Delay(100);

    /**
     * HD44780 requires specific init sequence to reliably enter 4-bit mode.
     * Three 0x03 commands in 8-bit nibble form, then 0x02 to switch to 4-bit.
     * Each needs generous delays.
     */

    /* First: send 0x03 (8-bit mode) */
    LCD_SendNibble(0x30, 0);
    HAL_Delay(10);

    /* Second: send 0x03 again */
    LCD_SendNibble(0x30, 0);
    HAL_Delay(10);

    /* Third: send 0x03 again */
    LCD_SendNibble(0x30, 0);
    HAL_Delay(10);

    /* Now switch to 4-bit mode */
    LCD_SendNibble(0x20, 0);
    HAL_Delay(10);

    /* Configure: 4-bit, 2 lines, 5x8 font */
    LCD_SendCommand(0x28);
    HAL_Delay(5);

    /* Display OFF */
    LCD_SendCommand(0x08);
    HAL_Delay(5);

    /* Clear display */
    LCD_SendCommand(0x01);
    HAL_Delay(5);

    /* Entry mode: increment, no shift */
    LCD_SendCommand(0x06);
    HAL_Delay(5);

    /* Display ON, cursor OFF, blink OFF */
    LCD_SendCommand(0x0C);
    HAL_Delay(5);
}

void LCD_Clear(void)
{
    LCD_SendCommand(LCD_CMD_CLEAR);
    HAL_Delay(5);
}

void LCD_SetCursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? LCD_ROW0_ADDR : LCD_ROW1_ADDR;
    addr += col;
    LCD_SendCommand(LCD_CMD_SET_DDRAM | addr);
}

void LCD_WriteChar(char ch)
{
    LCD_SendData((uint8_t)ch);
}

void LCD_WriteString(const char *str)
{
    while (*str) {
        LCD_SendData((uint8_t)*str);
        str++;
    }
}

void LCD_DisplayReadings(float temp, float hum)
{
    char line1[17];
    char line2[17];

    int temp_int = (int)temp;
    int temp_dec = (int)((temp - (float)temp_int) * 10.0f);
    if (temp_dec < 0) temp_dec = -temp_dec;

    int hum_int = (int)hum;
    int hum_dec = (int)((hum - (float)hum_int) * 10.0f);

    snprintf(line1, sizeof(line1), "Temp: %d.%d C", temp_int, temp_dec);
    snprintf(line2, sizeof(line2), "Humidity: %d.%d%%", hum_int, hum_dec);

    LCD_SetCursor(0, 0);
    LCD_WriteString("                ");
    LCD_SetCursor(0, 0);
    LCD_WriteString(line1);

    LCD_SetCursor(1, 0);
    LCD_WriteString("                ");
    LCD_SetCursor(1, 0);
    LCD_WriteString(line2);
}
