#ifndef ARDUINO_GPIO_H
#define ARDUINO_GPIO_H

#include <stdint.h>
#include <stdbool.h>
#include "ch32v20x_gpio.h"
#include "ch32v20x_rcc.h"

// §²§Ö§Ø§Ú§Þ§í §á§Ú§ß§à§Ó (§Ñ§ß§Ñ§Ý§à§Ô§Ú Arduino)
#define INPUT             0x00
#define OUTPUT            0x01
#define INPUT_PULLUP      0x02
#define INPUT_PULLDOWN    0x03

// §µ§â§à§Ó§ß§Ú §ã§Ú§Ô§ß§Ñ§Ý§Ñ
#define LOW     0
#define HIGH    1

// §ª§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ GPIO (§à§á§è§Ú§à§ß§Ñ§Ý§î§ß§à, §Þ§à§Ø§ß§à §Ó§í§Ù§í§Ó§Ñ§ä§î §Ñ§Ó§ä§à§Þ§Ñ§ä§Ú§é§Ö§ã§Ü§Ú §Ó pinMode)
void gpio_init(void);

// §¡§ß§Ñ§Ý§à§Ô§Ú Arduino-§æ§å§ß§Ü§è§Ú§Û
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite8(uint8_t pin, uint8_t value);
void digitalWrite16(GPIO_TypeDef* a_port, uint16_t a_pin, uint8_t a_state);
bool digitalRead(uint8_t pin);

#define GPIO_MODE_INPUT          GPIO_Mode_IN_FLOATING
#define GPIO_MODE_OUTPUT_PP      GPIO_Mode_Out_PP
#define GPIO_MODE_OUTPUT_OD      GPIO_Mode_Out_OD
#define GPIO_MODE_INPUT_PU       GPIO_Mode_IPU
#define GPIO_MODE_INPUT_PD       GPIO_Mode_IPD
#define GPIO_SPEED_50MHz         GPIO_Speed_50MHz

void pinMode16(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIOMode_TypeDef mode, GPIOSpeed_TypeDef speed);

uint8_t digitalRead16(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
uint8_t digitalRead16fast(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

//void l_memcpy(uint8_t* dest, const uint8_t* src, size_t len);

#endif // ARDUINO_GPIO_H
