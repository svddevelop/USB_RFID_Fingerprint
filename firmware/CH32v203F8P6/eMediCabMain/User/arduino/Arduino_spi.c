#include "Arduino_spi.h"
#include "ch32v20x_spi.h" // §©§Ñ§Ô§à§Ý§à§Ó§à§é§ß§í§Û §æ§Ñ§Û§Ý §Õ§Ý§ñ §â§Ñ§Ò§à§ä§í §ã SPI §Ó CH32

void SPI_begin(CSPI* spi) {
//    if(spi->spi_num == 1) {
        SPI1_Init();
//    }
    spi->initialized = 1;
}

void SPI_end(CSPI* spi) {
//    if(spi->spi_num == 1) {
        SPI_Cmd(SPI1, DISABLE);
        RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, DISABLE);
//    }
    spi->initialized = 0;
}

void SPI_beginTransaction(CSPI* spi, uint32_t clock, uint8_t bitOrder, uint8_t dataMode) {
    if(!spi->initialized) SPI_begin(spi);
/*
    SPI_InitTypeDef SPI_InitStructure;
    if(spi->spi_num == 1) {
        SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
        SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
        SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;

        switch(dataMode) {
            case SPI_MODE0:
                SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
                SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
                break;
            case SPI_MODE1:
                SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
                SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
                break;
            case SPI_MODE2:
                SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
                SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
                break;
            case SPI_MODE3:
                SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
                SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
                break;
        }

        SPI_InitStructure.SPI_FirstBit = (bitOrder == LSBFIRST) ? SPI_FirstBit_LSB : SPI_FirstBit_MSB;

        if(clock <= 1000000) {
            SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_256;
        } else if(clock <= 4000000) {
            SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_64;
        } else {
            SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;
        }

        SPI_Init(SPI1, &SPI_InitStructure);
        SPI_Cmd(SPI1, ENABLE);
    }
    */
}

void SPI_endTransaction(CSPI* spi) {
    SPI_end(spi);
}

uint8_t SPI_transfer(CSPI* spi, uint8_t data) {
//    if(spi->spi_num == 1) {
        return SPI1_TransmitReceive(data);
//    }
//    return 0;
}

void SPI_transfer_buffer(CSPI* spi, uint8_t* buffer, size_t size) {
    for(size_t i = 0; i < size; i++) {
        buffer[i] = SPI_transfer(spi, buffer[i]);
    }
}

void SPI_setClockDivider(CSPI* spi, uint32_t divider) {
    if(!spi->initialized) return;

    SPI_InitTypeDef SPI_InitStructure;
    if(spi->spi_num == 1) {
        SPI_StructInit(&SPI_InitStructure); // §©§Ñ§Þ§Ö§ß§ñ§Ö§Þ SPI_GetInitConfig
        SPI_InitStructure.SPI_BaudRatePrescaler = divider;
        SPI_Init(SPI1, &SPI_InitStructure);
    }
}
