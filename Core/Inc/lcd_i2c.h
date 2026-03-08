/**
 * @file lcd_i2c.h
 * @brief 16x2 LCD Driver via PCF8574 I2C Backpack
 *
 * Drives an HD44780-compatible 16x2 LCD through a PCF8574 I2C
 * I/O expander in 4-bit mode.
 *
 * PCF8574 bit mapping:
 *   Bit 7-4 : D7-D4 (HD44780 data bus, upper nibble)
 *   Bit 3   : Backlight control (1 = ON)
 *   Bit 2   : Enable (E) pin
 *   Bit 1   : Read/Write (R/W) pin (always 0 for write)
 *   Bit 0   : Register Select (RS) — 0 = command, 1 = data
 *
 * Hardware: SDA → PB7, SCL → PB6 (I2C1)
 */

#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "stm32f1xx_hal.h"

/* ======================== Configuration ======================== */

/** @brief PCF8574 I2C address (7-bit: 0x27 is most common, shifted left for HAL) */
#define LCD_I2C_ADDR        (0x27 << 1)

/** @brief Backlight control bit */
#define LCD_BACKLIGHT       0x08

/** @brief Enable pin bit */
#define LCD_ENABLE          0x04

/** @brief Register Select bit: 0 = command, 1 = data */
#define LCD_RS              0x01

/* HD44780 Commands */
#define LCD_CMD_CLEAR       0x01    /**< Clear display */
#define LCD_CMD_HOME        0x02    /**< Return cursor home */
#define LCD_CMD_ENTRY_MODE  0x06    /**< Entry mode: increment, no shift */
#define LCD_CMD_DISPLAY_ON  0x0C    /**< Display ON, cursor OFF, blink OFF */
#define LCD_CMD_FUNC_SET    0x28    /**< 4-bit mode, 2 lines, 5x8 font */
#define LCD_CMD_SET_DDRAM   0x80    /**< Set DDRAM address (OR with address) */

/** @brief Row start addresses for 16x2 LCD */
#define LCD_ROW0_ADDR       0x00
#define LCD_ROW1_ADDR       0x40

/* ======================== Public Functions ======================== */

/**
 * @brief Initialize the LCD in 4-bit mode via I2C
 * @param hi2c Pointer to I2C handle (I2C1)
 */
void LCD_Init(I2C_HandleTypeDef *hi2c);

/**
 * @brief Clear the LCD display
 */
void LCD_Clear(void);

/**
 * @brief Set the cursor position
 * @param row Row number (0 or 1)
 * @param col Column number (0 to 15)
 */
void LCD_SetCursor(uint8_t row, uint8_t col);

/**
 * @brief Write a single character at the current cursor position
 * @param ch Character to write
 */
void LCD_WriteChar(char ch);

/**
 * @brief Write a null-terminated string at the current cursor position
 * @param str Pointer to the string
 */
void LCD_WriteString(const char *str);

/**
 * @brief Display temperature and humidity on both LCD lines
 * @param temp Temperature in °C
 * @param hum  Humidity in %RH
 *
 * Line 1: "Temp: XX.X C"
 * Line 2: "Humidity: XX.X%"
 */
void LCD_DisplayReadings(float temp, float hum);

#endif /* LCD_I2C_H */
