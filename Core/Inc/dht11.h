/*
 * dht11.h
 *
 *  Created on: 12-Jul-2026
 *      Author: nehal
 */

#ifndef INC_DHT11_H_
#define INC_DHT11_H_

#include <stdint.h>
#include <stdbool.h>
#include "main.h"

void dht11_Init(TIM_HandleTypeDef * tim_handler, GPIO_TypeDef * port, uint16_t data_pin);
void micro_sec_delay(uint32_t delay);
void set_output();
void set_input();
bool byte_input(uint8_t *var);
bool DHT11_Read(uint8_t output[5]);

#endif /* INC_DHT11_H_ */
