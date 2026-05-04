#include "stm32wrap.h"

static volatile uint32_t systick_counter = 0;

void SysTick_Handler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void SysTick_Handler(void) {
    systick_counter++;
}

uint32_t HAL_GetTick(void) {
    return systick_counter;
}

void HAL_InitTick(uint32_t tick_rate) {
    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ SysTick §ß§Ñ 1ms
    SysTick->CTLR = 0;
    SysTick->SR = 0;
    SysTick->CNT = 0;
    SysTick->CMP = SystemCoreClock / tick_rate - 1;
    SysTick->CTLR = 0xF;

    NVIC_EnableIRQ(SysTicK_IRQn);
}
