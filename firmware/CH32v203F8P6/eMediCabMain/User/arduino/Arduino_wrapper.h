#pragma once

#include <stdint.h>
#include "rc522_gpio.h"
#include "../stm32wrap/stm32wrap.h"

//#define digitalWrite(x,y)

void millis_init(void);
//uint32_t millis(void); // see in the define below
#define millis          HAL_GetTick

