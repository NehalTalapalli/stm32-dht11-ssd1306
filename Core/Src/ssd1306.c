/*
 * ssd1306.c
 *
 *  Created on: 12-Jul-2026
 *      Author: nehal
 */
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "main.h"
#include "ssd1306_font.h"
#include "ssd1306.h"

static uint8_t screen_buf[1024] = { 0 };
static I2C_HandleTypeDef * hi2c1;

bool ssd1306_Init(I2C_HandleTypeDef * i2c_Handler){
	hi2c1 = i2c_Handler;
	return screen_init();
}

bool refresh_screen() {
	uint8_t data_buf[1025];
	data_buf[0] = 0x40;

	for (int i = 1; i <= 1024; i++) {
		data_buf[i] = screen_buf[i - 1];
	}

	if (HAL_I2C_Master_Transmit(hi2c1, 0x3C << 1, (uint8_t*) data_buf, 1025,
	HAL_MAX_DELAY) != HAL_OK) {
		return false;
	}

	return true;
}

bool write_commands(const uint8_t *cmds, uint8_t len) {
	uint8_t data_buf[len + 1];
	data_buf[0] = 0x00;

	for (int i = 1; i <= len; i++) {
		data_buf[i] = cmds[i - 1];
	}

	if (HAL_I2C_Master_Transmit(hi2c1, 0x3C << 1, (uint8_t*) data_buf, len + 1,
	HAL_MAX_DELAY) != HAL_OK) {
		return false;
	}

	return true;
}

bool write_data(const uint8_t *data, uint8_t len) {
	uint8_t data_buf[len + 1];
	data_buf[0] = 0x40;

	for (int i = 1; i <= len; i++) {
		data_buf[i] = data[i - 1];
	}

	if (HAL_I2C_Master_Transmit(hi2c1, 0x3C << 1, (uint8_t*) data_buf, len + 1,
	HAL_MAX_DELAY) != HAL_OK) {
		return false;
	}

	return true;
}

void clear_screen_buf() {
	memset(screen_buf, 0, 1024);
}

bool screen_init() {

	if(!write_commands((uint8_t[] ) { 0xAE }, 1)) return false; //Display off
	if(!write_commands((uint8_t[] ) { 0x8D, 0x14 }, 2)) return false; //charge voltage pumps
	if(!write_commands((uint8_t[] ) { 0xA4 }, 1)) return false; //output follows GDDRAM
	if(!write_commands((uint8_t[] ) { 0x20, 0X00 }, 2)) return false; //set addressing mode as horizontal
	if(!write_commands((uint8_t[] ) { 0x21, 0x00, 0x7F }, 3)) return false; //set column start and end address
	if(!write_commands((uint8_t[] ) { 0x22, 0x00, 0x07 }, 3)) return false; //set page start and end address
	if(!write_commands((uint8_t[] ) { 0xA1, 0xC8 }, 2)) return false; //set display remapping
	if(!write_commands((uint8_t[] ) { 0xAF }, 1)) return false; //turn on display

	return true;
}

void turn_pixel_on(uint8_t row, uint8_t column) {
	if (row > 63 || column > 127)
		return;

	uint8_t data_byte = 0x01;
	data_byte <<= row % 8;

	uint16_t byte_address = (row / 8 * 128) + column;

	screen_buf[byte_address] |= data_byte;
}

uint8_t write_letter(char c, uint8_t page, uint8_t column) {
	if (c < 'A' || c > 'Z')
		return 0;

	uint8_t letter_num = c - 'A';
	uint8_t letter_width = letter_lengths[letter_num];

	if (page > 7)
		return 0;
	if (column > 128 - letter_width)
		return 0;

	uint16_t byte_address = (page * 128) + column;

	for (uint8_t i = 0; i < letter_width; i++) {
		screen_buf[byte_address + i] = letters[letter_num][i];
	}

	return letter_width;
}

uint8_t write_number(char c, uint8_t page, uint8_t column) {
	if (c < '0' || c > '9')
		return 0;

	uint8_t num = c - '0';
	uint8_t num_width = number_lengths[num];

	if (page > 7)
		return 0;
	if (column > 128 - num_width)
		return 0;

	uint16_t byte_address = (page * 128) + column;

	for (uint8_t i = 0; i < num_width; i++) {
		screen_buf[byte_address + i] = numbers[num][i];
	}

	return num_width;
}

uint8_t write_space(uint8_t length, uint8_t page, uint8_t column) {
	if (page > 7)
		return 0;
	if (column + length > 128)
		return 0;

	uint16_t byte_address = (page * 128) + column;

	for (uint8_t i = 0; i < length; i++) {
		screen_buf[byte_address + i] = 0x00;
	}

	return length;
}

uint8_t write_special_char(char c, uint8_t page, uint8_t column) {

	if (page > 7)
		return 0;
	if (column > 128 - 3)
		return 0;
	if (c != '!' && c != ':' && c != '.')
		return 0;

	uint16_t byte_address = (page * 128) + column;

	const uint8_t *glyph;

	if (c == '!') {
		glyph = exclamation;
	} else if (c == ':') {
		glyph = colon;
	} else if (c == '.') {
		glyph = fullstop;
	} else {
		return 0;
	}

	for (uint8_t i = 0; i < 3; i++) {
		screen_buf[byte_address + i] = glyph[i];
	}

	return 3;
}

uint16_t write_string(const char *str, uint8_t page, uint8_t col) {
	if (str == NULL || *str == '\0')
		return 0;
	if (page > 7)
		return 0;
	if (col > 127)
		return 0;

	uint8_t row = page;
	uint8_t column = col;

	char c;
	uint16_t length_written = 0;
	uint8_t char_length;

	do {
		c = *str;

		if(column > 127){
			row++;
			column = 0;
		}

		if (c >= 'A' && c <= 'Z') {
			if (column + letter_lengths[c - 'A'] > 128) {
				row++;
				column = 0;
			}

			if (row > 7)
				return length_written;

			char_length = write_letter(c, row, column);

			column += char_length;
			length_written += char_length;

		}
		else if (c >= '0' && c <= '9') {
			if (column + number_lengths[c - '0'] > 128) {
				row++;
				column = 0;
			}

			if (row > 7)
				return length_written;

			char_length = write_number(c, row, column);
			column += char_length;
			length_written += char_length;
		}
		else if (c == ' ') {
			if (column + 4 > 128) {
				row++;
				column = 0;
				continue;
			}

			if (row > 7)
				return length_written;

			char_length = write_space(4, row, column);

			column += char_length;
			length_written += char_length;
		}
		else if(c == '\n'){
			char_length = write_space((128 - column), row, column);

			column += char_length;
			length_written += char_length;
		}
		else {
			if (column + 3 > 128) {
				row++;
				column = 0;
			}

			if (row > 7)
				return length_written;

			char_length = write_special_char(c, row, column);

			column += char_length;
			length_written += char_length;
		}

		str++;

	} while (row < 8 && *str != '\0');

	return length_written;
}
