#include "ch32v20x.h"
#include "uart2.h"
#include "../stm32wrap/stm32wrap.h"

//volatile
uint8_t UART2_RxBuffer[UART2_RX_BUFFER_SIZE];
//volatile
uint16_t UART2_RxIndex = 0;
//volatile
uint8_t UART2_RxFlag = 0;

inline void UART2_Enable_RX_Interrupt(void) {

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §á§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §á§à §á§â§Ú§Ö§Þ§å §Õ§Ñ§ß§ß§í§ç
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ NVIC §Õ§Ý§ñ UART2
    NVIC_InitTypeDef NVIC_InitStructure = {0};
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

}

// §ª§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ UART2 (115200, 8N1, §á§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §á§à §á§â§Ú§×§Þ§å)
inline void init_uart2_with_irq(uint32_t baudrate) {

    GPIO_InitTypeDef GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};
    NVIC_InitTypeDef NVIC_InitStructure = {0};

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§Ö UART2 §Ú GPIOA
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ TX (PA2) §Ú RX (PA3)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;  // TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;  // RX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ UART (115200, 8N1, §Ò§Ö§Ù §Ñ§á§á§Ñ§â§Ñ§ä§ß§à§Ô§à §å§á§â§Ñ§Ó§Ý§Ö§ß§Ú§ñ §á§à§ä§à§Ü§à§Þ)
    USART_InitStructure.USART_BaudRate = baudrate;//115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // §£§Ñ§Ø§ß§à!
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART2, &USART_InitStructure);

    /*
    // §²§Ñ§Ù§â§Ö§ê§Ñ§Ö§Þ §á§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §á§à §á§â§Ú§×§Þ§å §Õ§Ñ§ß§ß§í§ç
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ NVIC §Õ§Ý§ñ UART2 (§á§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §á§à §á§â§Ú§×§Þ§å)
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    */
    UART2_Enable_RX_Interrupt();

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ UART2
    USART_Cmd(USART2, ENABLE);
}



// §°§Ò§â§Ñ§Ò§à§ä§é§Ú§Ü §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ UART2
void USART2_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void USART2_IRQHandler(void) {

    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
        uint8_t data = USART_ReceiveData(USART2);  // §¹§Ú§ä§Ñ§Ö§Þ §á§â§Ú§ß§ñ§ä§í§Û §Ò§Ñ§Û§ä

        if (UART2_RxIndex < UART2_RX_BUFFER_SIZE - 1) {
            UART2_RxBuffer[UART2_RxIndex++] = data;  // §³§à§ç§â§Ñ§ß§ñ§Ö§Þ §Ó §Ò§å§æ§Ö§â
        } else {
            UART2_RxIndex = 0;  // §±§Ö§â§Ö§á§à§Ý§ß§Ö§ß§Ú§Ö §Ò§å§æ§Ö§â§Ñ - §ã§Ò§â§à§ã
        }

        // §®§à§Ø§ß§à §Õ§à§Ò§Ñ§Ó§Ú§ä§î §å§ã§Ý§à§Ó§Ú§Ö §à§Ü§à§ß§é§Ñ§ß§Ú§ñ §á§Ñ§Ü§Ö§ä§Ñ (§ß§Ñ§á§â§Ú§Þ§Ö§â, §á§à §ã§Ú§Þ§Ó§à§Ý§å '\n')
        if (data == '\n') {
            UART2_RxBuffer[UART2_RxIndex] = '\0';  // §¥§à§Ò§Ñ§Ó§Ý§ñ§Ö§Þ §Ù§Ñ§Ó§Ö§â§ê§Ñ§ð§ë§Ú§Û §ß§à§Ý§î
            UART2_RxFlag = 1;  // §¶§Ý§Ñ§Ô §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú §Õ§Ñ§ß§ß§í§ç
            UART2_RxIndex = 0;  // §³§Ò§â§à§ã §Ú§ß§Õ§Ö§Ü§ã§Ñ
        }

        USART_ClearITPendingBit(USART2, USART_IT_RXNE);  // §³§Ò§â§Ñ§ã§í§Ó§Ñ§Ö§Þ §æ§Ý§Ñ§Ô §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ
    }
}


inline USART_InitTypeDef init_uart2(){

    GPIO_InitTypeDef GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§Ö UART2 §Ú GPIO
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ TX (PA2) §Ú RX (PA3)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;  // TX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;  // RX
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ UART (§Ò§Ö§Ù §Ñ§á§á§Ñ§â§Ñ§ä§ß§à§Ô§à §å§á§â§Ñ§Ó§Ý§Ö§ß§Ú§ñ §á§à§ä§à§Ü§à§Þ!)
    USART_InitStructure.USART_BaudRate = 57600;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // §£§Ñ§Ø§ß§à!
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART2, &USART_InitStructure);
    USART_Cmd(USART2, ENABLE);
    return USART_InitStructure;

}

uint8_t UART1_RxBuffer[UART1_RX_BUFFER_SIZE];
uint16_t UART1_RxHead = 0;  // §ª§ß§Õ§Ö§Ü§ã §Ù§Ñ§á§Ú§ã§Ú
uint16_t UART1_RxTail = 0;  // §ª§ß§Õ§Ö§Ü§ã §é§ä§Ö§ß§Ú§ñ
uint8_t UART1_RxFlag = 0;   // §¶§Ý§Ñ§Ô §ß§à§Ó§í§ç §Õ§Ñ§ß§ß§í§ç


inline void USART1_Remap_Init(uint32_t baudrate) {

    GPIO_InitTypeDef GPIO_InitStruct = {0};
    USART_InitTypeDef USART_InitStruct = {0};

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§Ö USART1, GPIOB §Ú AFIO (§Õ§Ý§ñ §â§Ö§Þ§Ñ§á§Ñ)
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ §â§Ö§Þ§Ñ§á USART1 §ß§Ñ PB6 (TX) §Ú PB7 (RX)
    GPIO_PinRemapConfig(GPIO_Remap_USART1, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ PB6 (TX) §Ü§Ñ§Ü §Ñ§Ý§î§ä§Ö§â§ß§Ñ§ä§Ú§Ó§ß§Ñ§ñ §æ§å§ß§Ü§è§Ú§ñ Push-Pull
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ PB7 (RX) §Ü§Ñ§Ü §Ó§ç§à§Õ §ã §á§Ý§Ñ§Ó§Ñ§ð§ë§Ú§Þ §ã§à§ã§ä§à§ñ§ß§Ú§Ö§Þ
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    // §¬§à§ß§æ§Ú§Ô§å§â§Ñ§è§Ú§ñ USART1
    USART_InitStruct.USART_BaudRate = baudrate;
    USART_InitStruct.USART_WordLength = USART_WordLength_8b;
    USART_InitStruct.USART_StopBits = USART_StopBits_1;
    USART_InitStruct.USART_Parity = USART_Parity_No;
    USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStruct);

    // §£§Ü§Ý§ð§é§Ñ§Ö§Þ USART1
    USART_Cmd(USART1, ENABLE);
}

void USART1_Interrupt_Init(void) {
    NVIC_InitTypeDef NVIC_InitStruct = {0};

    // §²§Ñ§Ù§â§Ö§ê§Ñ§Ö§Þ §á§â§Ö§â§í§Ó§Ñ§ß§Ú§Ö §á§à §á§â§Ú§×§Þ§å §Õ§Ñ§ß§ß§í§ç (RXNE)
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    // §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ NVIC §Õ§Ý§ñ USART1
    NVIC_InitStruct.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}

// §°§Ò§â§Ñ§Ò§à§ä§é§Ú§Ü §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ USART1
void USART1_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void USART1_IRQHandler(void) {
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) {
        uint8_t data = USART_ReceiveData(USART1);  // §¹§Ú§ä§Ñ§Ö§Þ §á§â§Ú§ß§ñ§ä§í§Û §Ò§Ñ§Û§ä
        USART_SendData(USART1, data);  // §¿§ç§à-§à§ä§Ó§Ö§ä (§à§á§è§Ú§à§ß§Ñ§Ý§î§ß§à)
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);  // §³§Ò§â§à§ã §æ§Ý§Ñ§Ô§Ñ
    }
}

// §°§ä§á§â§Ñ§Ó§Ü§Ñ §ã§ä§â§à§Ü§Ú
void USART1_SendString(const char *str) {
    while (*str) {
        while (!USART_GetFlagStatus(USART1, USART_FLAG_TXE));  // §¨§Õ§×§Þ §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú TX
        USART_SendData(USART1, *str++);
    }
}

// §°§ä§á§â§Ñ§Ó§Ü§Ñ §Ò§å§æ§Ö§â§Ñ
void USART1_SendBuffer(const uint8_t *buf, uint16_t len) {
    /*
    for (uint16_t i = 0; i < len; i++) {
        while (!USART_GetFlagStatus(USART1, USART_FLAG_TXE));
        USART_SendData(USART1, buf[i]);
    }
    */
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) {
        // §¹§Ú§ä§Ñ§Ö§Þ §á§â§Ú§ß§ñ§ä§í§Û §Ò§Ñ§Û§ä
        uint8_t data = USART_ReceiveData(USART1);

        // §©§Ñ§á§Ú§ã§í§Ó§Ñ§Ö§Þ §Ó §Ò§å§æ§Ö§â
        uint16_t nextHead = (UART1_RxHead + 1) % UART1_RX_BUFFER_SIZE;

        // §¦§ã§Ý§Ú §Ò§å§æ§Ö§â §ß§Ö §á§Ö§â§Ö§á§à§Ý§ß§Ö§ß
        if (nextHead != UART1_RxTail) {
            UART1_RxBuffer[UART1_RxHead] = data;
            UART1_RxHead = nextHead;
            UART1_RxFlag = 1;  // §¶§Ý§Ñ§Ô §ß§à§Ó§í§ç §Õ§Ñ§ß§ß§í§ç
        }

        // §³§Ò§â§Ñ§ã§í§Ó§Ñ§Ö§Þ §æ§Ý§Ñ§Ô §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

// §°§ä§á§â§Ñ§Ó§Ü§Ñ §ã§ä§â§à§Ü§Ú
void USART2_SendString(const char *str) {
    while (*str) {
        while (!USART_GetFlagStatus(USART2, USART_FLAG_TXE));  // §¨§Õ§×§Þ §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú TX
        USART_SendData(USART2, *str++);
    }
}

// §°§ä§á§â§Ñ§Ó§Ü§Ñ §Ò§å§æ§Ö§â§Ñ
void USART2_SendBuffer(const uint8_t *buf, uint16_t len) {
    /*
    for (uint16_t i = 0; i < len; i++) {
        while (!USART_GetFlagStatus(USART1, USART_FLAG_TXE));
        USART_SendData(USART1, buf[i]);
    }
    */
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
        // §¹§Ú§ä§Ñ§Ö§Þ §á§â§Ú§ß§ñ§ä§í§Û §Ò§Ñ§Û§ä
        uint8_t data = USART_ReceiveData(USART2);

        // §©§Ñ§á§Ú§ã§í§Ó§Ñ§Ö§Þ §Ó §Ò§å§æ§Ö§â
        uint16_t nextHead = (UART1_RxHead + 1) % UART1_RX_BUFFER_SIZE;

        // §¦§ã§Ý§Ú §Ò§å§æ§Ö§â §ß§Ö §á§Ö§â§Ö§á§à§Ý§ß§Ö§ß
        if (nextHead != UART1_RxTail) {
            UART1_RxBuffer[UART1_RxHead] = data;
            UART1_RxHead = nextHead;
            UART1_RxFlag = 1;  // §¶§Ý§Ñ§Ô §ß§à§Ó§í§ç §Õ§Ñ§ß§ß§í§ç
        }

        // §³§Ò§â§Ñ§ã§í§Ó§Ñ§Ö§Þ §æ§Ý§Ñ§Ô §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ
        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}

void UART_Transmit(USART_TypeDef * usart, uint8_t *pData, uint16_t Size, uint32_t Timeout) {
    uint32_t tickstart = HAL_GetTick();

    while(Size > 0) {
        // §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú §á§Ö§â§Ö§Õ§Ñ§ä§é§Ú§Ü§Ñ
        while(!(usart->STATR & USART_FLAG_TXE)) {
            if((HAL_GetTick() - tickstart) > Timeout) {
                return; // §´§Ñ§Û§Þ§Ñ§å§ä
            }
        }

        // §±§Ö§â§Ö§Õ§Ñ§é§Ñ §Ò§Ñ§Û§ä§Ñ
        //usart->DATAR = (uint8_t)(*pData & (uint16_t)0x01FF);
        uint8_t data = (uint8_t)(*pData & 0xFF);
        usart->DATAR = (uint8_t)data ; //Achtung: die Register DATAR ist 16bit !
        pData++;
        Size--;
    }

    // §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §Ù§Ñ§Ó§Ö§â§ê§Ö§ß§Ú§ñ §á§Ö§â§Ö§Õ§Ñ§é§Ú
    tickstart = HAL_GetTick();
    while(!(usart->STATR & USART_FLAG_TC)) {
        if((HAL_GetTick() - tickstart) > Timeout) {
            return; // §´§Ñ§Û§Þ§Ñ§å§ä
        }
    }
}

void HAL_UART_Transmit(USART_TypeDef *usart, uint8_t *pData, uint16_t Size, uint32_t Timeout)
    __attribute__((weak, alias("UART_Transmit")));


uint8_t UART_Receive(USART_TypeDef *usart, uint8_t *pData, uint16_t Size, uint32_t Timeout) {
    uint32_t tickstart = HAL_GetTick();

    while(Size > 0) {

        while(!(usart->STATR & USART_FLAG_RXNE)) {
            if((HAL_GetTick() - tickstart) > Timeout) {
                return 1; // §´§Ñ§Û§Þ§Ñ§å§ä
            }
        }


        *pData = (uint8_t)(usart->DATAR & (uint16_t)0x01FF);
        pData++;
        Size--;
    }

    return 0; // §µ§ã§á§Ö§ç
}

uint8_t HAL_UART_Receive(USART_TypeDef *usart, uint8_t *pData, uint16_t Size, uint32_t Timeout)
    __attribute__((weak, alias("UART_Receive")));


uint8_t USART_ReadByte(USART_TypeDef *usart) {
    // §°§Ø§Ú§Õ§Ñ§Ö§Þ §å§ã§ä§Ñ§ß§à§Ó§Ü§Ú §æ§Ý§Ñ§Ô§Ñ RXNE (Receive Data Register Not Empty)
    while (!(usart->STATR & USART_STATR_RXNE));

    // §¹§Ú§ä§Ñ§Ö§Þ §Õ§Ñ§ß§ß§í§Ö §Ú§Ù §â§Ö§Ô§Ú§ã§ä§â§Ñ §Õ§Ñ§ß§ß§í§ç
    return (uint8_t)(usart->DATAR & 0xFF);
}

uint8_t USART_available(USART_TypeDef *usart){
    //return !(usart->STATR & USART_STATR_RXNE);
    uint32_t status = USART2->STATR;
    return (status & USART_STATR_RXNE) &&
              !(status & (USART_STATR_FE | USART_STATR_ORE | USART_STATR_NE));
}

void USART_WriteByte(USART_TypeDef *usart, uint8_t data) {

    //while (!(usart->STATR & USART_STATR_TXE));
    while (!(usart->STATR & USART_FLAG_TXE));

    usart->DATAR = data;
}
