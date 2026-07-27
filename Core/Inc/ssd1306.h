/*
 * ssd1306.h
 *
 *  Created on: 12-Jul-2026
 *      Author: nehal
 */

#ifndef INC_SSD1306_H_
#define INC_SSD1306_H_

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "main.h"
#include "ssd1306_font.h"


bool ssd1306_Init(I2C_HandleTypeDef * i2c_Handler);
bool refresh_screen();
bool write_commands(const uint8_t *cmds, uint8_t len);
bool write_data(const uint8_t *data, uint8_t len);
void clear_screen_buf();
bool screen_init();
void turn_pixel_on(uint8_t row, uint8_t column);
uint8_t write_letter(char c, uint8_t page, uint8_t column);
uint8_t write_number(char c, uint8_t page, uint8_t column);
uint8_t write_space(uint8_t length, uint8_t page, uint8_t column);
uint8_t write_special_char(char c, uint8_t page, uint8_t column);
uint16_t write_string(const char *str, uint8_t row, uint8_t column);


#endif /* INC_SSD1306_H_ */
