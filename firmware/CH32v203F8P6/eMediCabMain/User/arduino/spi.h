#ifndef SPI_H
#define SPI_H

#include "ch32v20x.h"

extern uint16_t SPI_ERROR;

#define SPI_ERR_NONE                0
#define SPI_ERR_TIMEOUT             1
#define SPI_TIMEOUT                 100

typedef struct {
    uint8_t spi_num;
    uint8_t initialized;
} spi_inst_t;


// §¯§Ñ§ã§ä§â§à§Û§Ü§Ñ SPI (§â§Ö§Ø§Ú§Þ, §ã§Ü§à§â§à§ã§ä§î §Ú §ä. §Õ.)
void SPI1_Init(void);

// §°§ä§á§â§Ñ§Ó§Ü§Ñ §Õ§Ñ§ß§ß§í§ç §é§Ö§â§Ö§Ù SPI
uint8_t SPI1_TransmitReceive(uint8_t data);

// §´§Ö§ã§ä§à§Ó§Ñ§ñ §æ§å§ß§Ü§è§Ú§ñ §Õ§Ý§ñ §á§â§à§Ó§Ö§â§Ü§Ú SPI (§ß§Ñ§á§â§Ú§Þ§Ö§â, §à§Ò§Þ§Ö§ß §Õ§Ñ§ß§ß§í§Þ§Ú §Ó §â§Ö§Ø§Ú§Þ§Ö loopback)
void SPI1_Test(void);

void spi_read_blocking(SPI_TypeDef *spi, uint8_t repeated_tx_data, uint8_t *getData, uint32_t length);
void spi_write_blocking(SPI_TypeDef *spi,const uint8_t *sendData, uint32_t length);
void spi_transfer_blocking(SPI_TypeDef *spi, uint8_t *sendData, uint8_t *getData, uint32_t length);

#endif // SPI_H
