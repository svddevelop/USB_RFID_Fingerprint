#include "rc522_gpio.h"

void GPIO_PA3_PA4_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§Ö §á§à§â§ä§Ñ A
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ PA3 §Ú PA4 §Ü§Ñ§Ü §Ó§í§ç§à§Õ§à§Ó Push-Pull
    GPIO_InitStruct.GPIO_Pin = GPIO_RC522_NSS | GPIO_RC522_RST;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;  // §²§Ö§Ø§Ú§Þ Push-Pull
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz; // §®§Ñ§Ü§ã§Ú§Þ§Ñ§Ý§î§ß§Ñ§ñ §ã§Ü§à§â§à§ã§ä§î
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // §±§à §å§Þ§à§Ý§é§Ñ§ß§Ú§ð §å§ã§ä§Ñ§ß§Ñ§Ó§Ý§Ú§Ó§Ñ§Ö§Þ 0
    GPIO_ResetBits(GPIOA, GPIO_RC522_NSS | GPIO_RC522_RST);
}

void GPIO_PA3_Set(uint8_t state) {
    if (state) {
        GPIO_SetBits(GPIOA, GPIO_RC522_NSS);  // §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §Ó 1
    } else {
        GPIO_ResetBits(GPIOA, GPIO_RC522_NSS);  // §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §Ó 0
    }
}

void GPIO_PA4_Set(uint8_t state) {
    if (state) {
        GPIO_SetBits(GPIOA, GPIO_RC522_RST);
    } else {
        GPIO_ResetBits(GPIOA, GPIO_RC522_RST);
    }
}

void GPIO_PA3_Toggle(void) {
    GPIO_WriteBit(GPIOA, GPIO_RC522_NSS,
                 (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOA, GPIO_RC522_NSS)));
}

void GPIO_PA4_Toggle(void) {
    GPIO_WriteBit(GPIOA, GPIO_RC522_RST,
                 (BitAction)(1 - GPIO_ReadOutputDataBit(GPIOA, GPIO_RC522_RST)));
}
