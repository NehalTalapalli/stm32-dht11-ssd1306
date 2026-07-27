/*
 * dht11.c
 *
 *  Created on: 12-Jul-2026
 *      Author: nehal
 */
#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "dht11.h"

#define DHT11_TIMEOUT 10000U
#define DHT11_BIT_THRESHOLD 50U

static TIM_HandleTypeDef * htim2;
static GPIO_TypeDef * dht11_port;
static uint16_t dht11_pin;

void dht11_Init(TIM_HandleTypeDef * tim_handler, GPIO_TypeDef * port, uint16_t data_pin){

	htim2 = tim_handler;
	dht11_port = port;
	dht11_pin = data_pin;
}

void micro_sec_delay(uint32_t delay) {
	uint32_t start_val = htim2->Instance->CNT;

	while ((htim2->Instance->CNT - start_val) < delay);
}

void set_output() {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	GPIO_InitStruct.Pin = dht11_pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(dht11_port, &GPIO_InitStruct);
}

void set_input() {
	GPIO_InitTypeDef GPIO_InitStruct = { 0 };

	GPIO_InitStruct.Pin = dht11_pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(dht11_port, &GPIO_InitStruct);
}

bool byte_input(uint8_t *var) {
	uint32_t high_length;
	uint32_t start_val;

	*var = 0;

	for (int i = 0; i < 8; i++) {

		start_val = htim2->Instance->CNT;

		while (HAL_GPIO_ReadPin(dht11_port, dht11_pin) == GPIO_PIN_RESET) {
			if ((htim2->Instance->CNT - start_val) > DHT11_TIMEOUT) {
				return false;
			}
		}

		start_val = htim2->Instance->CNT;

		while (HAL_GPIO_ReadPin(dht11_port, dht11_pin) == GPIO_PIN_SET) {
			if ((htim2->Instance->CNT - start_val) > DHT11_TIMEOUT) {
				return false;
			}
		}

		high_length = htim2->Instance->CNT - start_val;

		*var <<= 1;

		if (high_length > DHT11_BIT_THRESHOLD) {
			*var |= 1;
		}
	}

	return true;
}

bool DHT11_Read(uint8_t output[5]) {

	//declare and initialize variables
	for (int i = 0; i < 5; i++)
		output[i] = 0;

	uint32_t start_val;

	//set PA0 as output and set it to IDLE(HIGH) state
	set_output();
	HAL_GPIO_WritePin(dht11_port, dht11_pin, GPIO_PIN_SET);
	HAL_Delay(250);

	//send start signal by pulling data line LOW for 18 milliseconds
	HAL_GPIO_WritePin(dht11_port, dht11_pin, GPIO_PIN_RESET);
	HAL_Delay(18);

	//release data line by pulling it HIGH for 30 microseconds and configuring it to input
	HAL_GPIO_WritePin(dht11_port, dht11_pin, GPIO_PIN_SET);
	micro_sec_delay(30);
	set_input();

	//wait until DHT11 pulls Data line HIGH
	start_val = htim2->Instance->CNT;

	while (HAL_GPIO_ReadPin(dht11_port, dht11_pin) != GPIO_PIN_SET) {
		if ((htim2->Instance->CNT - start_val) > DHT11_TIMEOUT) {
			return false;
		}
	}

	//DHT11 acknowledgment signal ~80 microseconds of Data line LOW
	start_val = htim2->Instance->CNT;

	while (HAL_GPIO_ReadPin(dht11_port, dht11_pin) != GPIO_PIN_RESET) {
		if ((htim2->Instance->CNT - start_val) > DHT11_TIMEOUT) {
			return false;
		}
	}

	//DHT11 acknowledgment signal ~80 microseconds of data line HIGH
	start_val = htim2->Instance->CNT;

	while (HAL_GPIO_ReadPin(dht11_port, dht11_pin) != GPIO_PIN_SET) {
		if ((htim2->Instance->CNT - start_val) > DHT11_TIMEOUT) {
			return false;
		}
	}
	//humidity integer input

	for (int i = 0; i < 5; i++) {
		if(!byte_input(&output[i])){
			return false;
		}
	}

	return true;
}
