#pragma once


#include "ch32v20x.h"

#define HAL_OK              0

void HAL_InitTick(uint32_t tick_rate);
uint32_t HAL_GetTick(void);
