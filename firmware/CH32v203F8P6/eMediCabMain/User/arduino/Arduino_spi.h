#ifndef ARDUINO_SPI_H
#define ARDUINO_SPI_H

#include <stdint.h>
#include <stddef.h>
#include "spi.h"

// §°§á§â§Ö§Õ§Ö§Ý§ñ§Ö§Þ §Ü§à§ß§ã§ä§Ñ§ß§ä§í §Ü§Ñ§Ü §Ó Arduino
#define SPI_MODE0 0x00
#define SPI_MODE1 0x01
#define SPI_MODE2 0x02
#define SPI_MODE3 0x03
#define MSBFIRST 1
#define LSBFIRST 0

typedef struct {
    uint8_t spi_num;
    uint8_t initialized;
} CSPI;

void SPI_begin(CSPI* spi);
void SPI_end(CSPI* spi);
void SPI_beginTransaction(CSPI* spi, uint32_t clock, uint8_t bitOrder, uint8_t dataMode);
void SPI_endTransaction(CSPI* spi);
uint8_t SPI_transfer(CSPI* spi, uint8_t data);
void SPI_transfer_buffer(CSPI* spi, uint8_t* buffer, size_t size);
void SPI_setClockDivider(CSPI* spi, uint32_t divider);

#endif // ARDUINO_SPI_H
