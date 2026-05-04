#pragma once

#define UART2_RX_BUFFER_SIZE  128

extern  uint8_t UART2_RxBuffer[UART2_RX_BUFFER_SIZE];
extern  uint16_t UART2_RxIndex;
extern  uint8_t UART2_RxFlag;

USART_InitTypeDef init_uart2();

inline void init_uart2_with_irq(uint32_t baudrate);

inline void UART2_Enable_RX_Interrupt(void);

inline void USART1_Remap_Init(uint32_t baudrate);

void USART1_SendString(const char *str);

void USART1_SendBuffer(const uint8_t *buf, uint16_t len);

void USART2_SendString(const char *str);

void USART2_SendBuffer(const uint8_t *buf, uint16_t len);

void UART_Transmit(USART_TypeDef *usart,uint8_t *pData, uint16_t Size, uint32_t Timeout);

uint8_t UART_Receive(USART_TypeDef *usart, uint8_t *pData, uint16_t Size, uint32_t Timeout);

uint8_t USART_ReadByte(USART_TypeDef *usart);

uint8_t USART_available(USART_TypeDef *usart);

void USART_WriteByte(USART_TypeDef *usart, uint8_t data);

#define UART1_RX_BUFFER_SIZE  128  // §²§Ñ§Ù§Þ§Ö§â §Ò§å§æ§Ö§â§Ñ (§Þ§à§Ø§ß§à §Ú§Ù§Þ§Ö§ß§Ú§ä§î)

// §¬§à§Ý§î§è§Ö§Ó§à§Û §Ò§å§æ§Ö§â §Õ§Ý§ñ §á§â§Ú§×§Þ§Ñ §Õ§Ñ§ß§ß§í§ç
extern uint8_t UART1_RxBuffer[UART1_RX_BUFFER_SIZE];
extern uint16_t UART1_RxHead ;  // §ª§ß§Õ§Ö§Ü§ã §Ù§Ñ§á§Ú§ã§Ú
extern uint16_t UART1_RxTail ;  // §ª§ß§Õ§Ö§Ü§ã §é§ä§Ö§ß§Ú§ñ
extern uint8_t UART1_RxFlag ;   // §¶§Ý§Ñ§Ô §ß§à§Ó§í§ç §Õ§Ñ§ß§ß§í§ç


