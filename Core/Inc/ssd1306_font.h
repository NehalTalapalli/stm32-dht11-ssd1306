/*
 * ssd1306_font.h
 *
 *  Created on: 12-Jul-2026
 *      Author: nehal
 */

#ifndef INC_SSD1306_FONT_H_
#define INC_SSD1306_FONT_H_

#include <stdint.h>

extern const uint8_t * const letters[26];
extern const uint8_t letter_lengths[26];

extern const uint8_t * const numbers[10];
extern const uint8_t number_lengths[10];

extern const uint8_t exclamation[3];
extern const uint8_t fullstop[3];
extern const uint8_t colon[3];

#endif /* INC_SSD1306_FONT_H_ */
