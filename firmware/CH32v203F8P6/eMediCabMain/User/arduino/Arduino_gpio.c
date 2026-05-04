#include <Arduino_gpio.h>
#include "ch32v20x.h"

/*
void l_memcpy(uint8_t* dest, const uint8_t* src, size_t len) {
    while(len--) {
        *dest++ = *src++;
    }
}
*/

/*
// §±§â§Ö§à§Ò§â§Ñ§Ù§à§Ó§Ñ§ß§Ú§Ö §ß§à§Þ§Ö§â§Ñ §á§Ú§ß§Ñ (Arduino-style) §Ó CH32V203 (PA0, PA1, ... PB0, PB1, ...)
static GPIO_TypeDef* _get_port(uint8_t pin) {
    if (pin >= PA0 && pin <= PA15) return GPIOA;
    if (pin >= PB0 && pin <= PB15) return GPIOB;
    if (pin >= PC0 && pin <= PC15) return GPIOC;
    if (pin >= PD0 && pin <= PD15) return GPIOD;
    return NULL;
}

static uint16_t _get_pin(uint8_t pin) {
    return 1 << (pin % 16);
}*/

// §±§â§Ö§à§Ò§â§Ñ§Ù§à§Ó§Ñ§ß§Ú§Ö §ß§à§Þ§Ö§â§Ñ §á§Ú§ß§Ñ §Ó §á§à§â§ä §Ú §Þ§Ñ§ã§Ü§å
static GPIO_TypeDef* _get_port(uint8_t pin) {
    // §°§á§â§Ö§Õ§Ö§Ý§ñ§Ö§Þ §á§à§â§ä §á§à §ã§ä§Ñ§â§ê§Ú§Þ §Ò§Ú§ä§Ñ§Þ §ß§à§Þ§Ö§â§Ñ §á§Ú§ß§Ñ
    uint8_t port_num = pin >> 4;  // §¢§Ú§ä 4-7: §ß§à§Þ§Ö§â §á§à§â§ä§Ñ (0=PA, 1=PB §Ú §ä.§Õ.)
    uint8_t pin_num = pin & 0x0F; // §¢§Ú§ä 0-3: §ß§à§Þ§Ö§â §á§Ú§ß§Ñ (0-15)

    switch(port_num) {
        case 0: return GPIOA;
        case 1: return GPIOB;
        case 2: return GPIOC;
        case 3: return GPIOD;
        default: return NULL;
    }
}

static uint16_t _get_pin(uint8_t pin) {
    return 1 << (pin & 0x0F);  // §±§à§Ý§å§é§Ñ§Ö§Þ §Þ§Ñ§ã§Ü§å §á§Ú§ß§Ñ (0-15)
}

// §ª§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§ñ GPIO
void gpio_init(void) {
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB |
                           RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD, ENABLE);
}

// §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §â§Ö§Ø§Ú§Þ§Ñ §á§Ú§ß§Ñ (§Ñ§ß§Ñ§Ý§à§Ô pinMode)
void pinMode(uint8_t pin, uint8_t mode) {
    GPIO_TypeDef* port = _get_port(pin);
    if (!port) return;

    uint16_t gpio_pin = _get_pin(pin);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    switch (mode) {
        case INPUT:
            GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
            break;
        case OUTPUT:
            GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
            GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
            break;
        case INPUT_PULLUP:
            GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
            break;
        case INPUT_PULLDOWN:
            GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;
            break;
        default:
            return; // §¯§Ö§Ü§à§â§â§Ö§Ü§ä§ß§í§Û §â§Ö§Ø§Ú§Þ
    }

    GPIO_InitStruct.GPIO_Pin = gpio_pin;
    GPIO_Init(port, &GPIO_InitStruct);
}

// §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §å§â§à§Ó§ß§ñ (§Ñ§ß§Ñ§Ý§à§Ô digitalWrite)
void digitalWrite8(uint8_t pin, uint8_t value) {
    GPIO_TypeDef* port = _get_port(pin);
    if (!port) return;

    uint16_t gpio_pin = _get_pin(pin);
    if (value == HIGH) {
        GPIO_SetBits(port, gpio_pin);
    } else {
        GPIO_ResetBits(port, gpio_pin);
    }
}

// §¹§ä§Ö§ß§Ú§Ö §å§â§à§Ó§ß§ñ (§Ñ§ß§Ñ§Ý§à§Ô digitalRead)
bool digitalRead(uint8_t pin) {
    GPIO_TypeDef* port = _get_port(pin);
    if (!port) return LOW;

    uint16_t gpio_pin = _get_pin(pin);
    return GPIO_ReadInputDataBit(port, gpio_pin) == Bit_SET ? HIGH : LOW;
}

void digitalWrite16(GPIO_TypeDef* a_port, uint16_t a_pin, uint8_t a_state){

        if (a_state) {
            GPIO_SetBits(a_port, a_pin);  // §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §Ó 1
        } else {
            GPIO_ResetBits(a_port, a_pin);  // §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §Ó 0
        }

}

void pinMode16(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIOMode_TypeDef mode, GPIOSpeed_TypeDef speed) {
    // §£§Ü§Ý§ð§é§Ö§ß§Ú§Ö §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§ñ §ã§à§à§ä§Ó§Ö§ä§ã§ä§Ó§å§ð§ë§Ö§Ô§à §á§à§â§ä§Ñ
    uint32_t RCC_APB2Periph;

    if(GPIOx == GPIOA) RCC_APB2Periph = RCC_APB2Periph_GPIOA;
    else if(GPIOx == GPIOB) RCC_APB2Periph = RCC_APB2Periph_GPIOB;
    else if(GPIOx == GPIOC) RCC_APB2Periph = RCC_APB2Periph_GPIOC;
    else if(GPIOx == GPIOD) RCC_APB2Periph = RCC_APB2Periph_GPIOD;
    else return; // §¯§Ö§Ü§à§â§â§Ö§Ü§ä§ß§í§Û §á§à§â§ä

    RCC_APB2PeriphClockCmd(RCC_APB2Periph, ENABLE);

    // §³§à§ç§â§Ñ§ß§ñ§Ö§Þ §ä§Ö§Ü§å§ë§Ö§Ö §ã§à§ã§ä§à§ñ§ß§Ú§Ö §á§Ú§ß§Ñ
    uint8_t pin_state = GPIO_ReadOutputDataBit(GPIOx, GPIO_Pin);

    // §¢§Ö§Ù§à§á§Ñ§ã§ß§à§Ö §á§Ö§â§Ö§Ü§Ý§ð§é§Ö§ß§Ú§Ö (§Õ§Ý§ñ §Ó§í§ç§à§Õ§Ñ -> §Ó§ç§à§Õ)
    if((GPIOx->CFGLR & (0xF << (4*(GPIO_Pin & 0x0F)))) == GPIO_Mode_Out_PP) {
        GPIO_WriteBit(GPIOx, GPIO_Pin, (BitAction)pin_state);
    }

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ §ß§à§Ó§à§Ô§à §â§Ö§Ø§Ú§Þ§Ñ
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin;
    GPIO_InitStruct.GPIO_Mode = mode;

    // §µ§ã§ä§Ñ§ß§Ñ§Ó§Ý§Ú§Ó§Ñ§Ö§Þ §ã§Ü§à§â§à§ã§ä§î §ä§à§Ý§î§Ü§à §Õ§Ý§ñ §Ó§í§ç§à§Õ§ß§í§ç §â§Ö§Ø§Ú§Þ§à§Ó
    if(mode == GPIO_Mode_Out_PP || mode == GPIO_Mode_Out_OD) {
        GPIO_InitStruct.GPIO_Speed = speed;
    }

    GPIO_Init(GPIOx, &GPIO_InitStruct);

    // §£§à§ã§ã§ä§Ñ§ß§Ñ§Ó§Ý§Ú§Ó§Ñ§Ö§Þ §ã§à§ã§ä§à§ñ§ß§Ú§Ö §Õ§Ý§ñ §Ó§í§ç§à§Õ§ß§í§ç §â§Ö§Ø§Ú§Þ§à§Ó
    if(mode == GPIO_Mode_Out_PP || mode == GPIO_Mode_Out_OD) {
        GPIO_WriteBit(GPIOx, GPIO_Pin, (BitAction)pin_state);
    }
}

/**
  * @brief  §¹§Ú§ä§Ñ§Ö§ä §ã§à§ã§ä§à§ñ§ß§Ú§Ö GPIO §á§Ú§ß§Ñ §Ó §Ó§ç§à§Õ§ß§à§Þ §â§Ö§Ø§Ú§Þ§Ö
  * @param  GPIOx: §±§à§â§ä GPIO (GPIOA, GPIOB, etc.)
  * @param  GPIO_Pin: §¯§à§Þ§Ö§â §á§Ú§ß§Ñ (GPIO_Pin_0..GPIO_Pin_15)
  * @retval 0 (LOW) §Ú§Ý§Ú 1 (HIGH)
  */
uint8_t digitalRead16(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) {
    // §±§â§à§Ó§Ö§â§Ü§Ñ §Ó§Ñ§Ý§Ú§Õ§ß§à§ã§ä§Ú §á§Ñ§â§Ñ§Þ§Ö§ä§â§à§Ó
    if(GPIOx == NULL || GPIO_Pin == 0 || GPIO_Pin > GPIO_Pin_15) {
        return 0;
    }

    // §£§Ü§Ý§ð§é§Ö§ß§Ú§Ö §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§ñ §á§à§â§ä§Ñ (§ß§Ñ §ã§Ý§å§é§Ñ§Û §Ö§ã§Ý§Ú §Ö§ë§Ö §ß§Ö §Ó§Ü§Ý§ð§é§Ö§ß§à)
    uint32_t RCC_APB2Periph;

    if(GPIOx == GPIOA)       RCC_APB2Periph = RCC_APB2Periph_GPIOA;
    else if(GPIOx == GPIOB)  RCC_APB2Periph = RCC_APB2Periph_GPIOB;
    else if(GPIOx == GPIOC)  RCC_APB2Periph = RCC_APB2Periph_GPIOC;
    else if(GPIOx == GPIOD)  RCC_APB2Periph = RCC_APB2Periph_GPIOD;
    else return 0; // §¯§Ö§Ü§à§â§â§Ö§Ü§ä§ß§í§Û §á§à§â§ä

    RCC_APB2PeriphClockCmd(RCC_APB2Periph, ENABLE);

    // §±§â§à§Ó§Ö§â§Ü§Ñ §é§ä§à §á§Ú§ß §Õ§Ö§Û§ã§ä§Ó§Ú§ä§Ö§Ý§î§ß§à §ß§Ñ§ã§ä§â§à§Ö§ß §Ü§Ñ§Ü §Ó§ç§à§Õ
    uint8_t pin_pos = 0;
    while(GPIO_Pin != (1 << pin_pos)) {
        pin_pos++;
    }

    uint32_t mode_bits = (GPIOx->CFGLR >> (pin_pos * 4)) & 0x0F;

    // §±§â§à§Ó§Ö§â§ñ§Ö§Þ §é§ä§à §á§Ú§ß §Ó §à§Õ§ß§à§Þ §Ú§Ù §Ó§ç§à§Õ§ß§í§ç §â§Ö§Ø§Ú§Þ§à§Ó
    if((mode_bits != GPIO_Mode_IN_FLOATING) &&
       (mode_bits != GPIO_Mode_IPU) &&
       (mode_bits != GPIO_Mode_IPD)) {
        return 0; // §±§Ú§ß §ß§Ö §Ó §Ó§ç§à§Õ§ß§à§Þ §â§Ö§Ø§Ú§Þ§Ö
    }

    // §¹§ä§Ö§ß§Ú§Ö §ã§à§ã§ä§à§ñ§ß§Ú§ñ §á§Ú§ß§Ñ
    return GPIO_ReadInputDataBit(GPIOx, GPIO_Pin);
}

// §¡§Ý§î§ä§Ö§â§ß§Ñ§ä§Ú§Ó§ß§Ñ§ñ §å§á§â§à§ë§Ö§ß§ß§Ñ§ñ §Ó§Ö§â§ã§Ú§ñ §Ò§Ö§Ù §á§â§à§Ó§Ö§â§à§Ü
uint8_t digitalRead16fast(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin) {
    return GPIO_ReadInputDataBit(GPIOx, GPIO_Pin);
}
