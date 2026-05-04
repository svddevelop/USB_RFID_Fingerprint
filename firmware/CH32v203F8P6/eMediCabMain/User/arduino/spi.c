#include "spi.h"

uint16_t SPI_ERROR = SPI_ERR_NONE;

#include "ch32v20x.h"
#include "usb_serial.h"


void SPI1_Init(void) {
    SPI_ERROR = SPI_ERR_NONE;
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    SPI_InitTypeDef SPI_InitStructure = {0};

    // §£§Ü§Ý§ð§é§Ö§ß§Ú§Ö §ä§Ñ§Ü§ä§Ú§â§à§Ó§Ñ§ß§Ú§ñ SPI1 §Ú GPIO
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1 | RCC_APB2Periph_GPIOA, ENABLE);

    // SPI1 (PA5=SCK, PA6=MISO, PA7=MOSI)
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    //GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    //GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);


    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;          // §±§à§Ý§ñ§â§ß§à§ã§ä§î §ä§Ñ§Ü§ä§à§Ó§à§Ô§à §ã§Ú§Ô§ß§Ñ§Ý§Ñ
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;        // §¶§Ñ§Ù§Ñ §ä§Ñ§Ü§ä§à§Ó§à§Ô§à §ã§Ú§Ô§ß§Ñ§Ý§Ñ
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;           // §±§â§à§Ô§â§Ñ§Þ§Þ§ß§à§Ö §å§á§â§Ñ§Ó§Ý§Ö§ß§Ú§Ö NSS
    //SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;  // §³§Ü§à§â§à§ã§ä§î SPI 3MHz
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_64;  // §³§Ü§à§â§à§ã§ä§î SPI 1,5MHz
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;  // §±§Ö§â§Ó§í§Þ §á§Ö§â§Ö§Õ§Ñ§Ö§ä§ã§ñ §ã§ä§Ñ§â§ê§Ú§Û §Ò§Ú§ä
    SPI_Init(SPI1, &SPI_InitStructure);

    // §£§Ü§Ý§ð§é§Ö§ß§Ú§Ö SPI1
    SPI_Cmd(SPI1, ENABLE);
}

uint8_t SPI1_TransmitReceive(uint8_t data) {

    SPI_ERROR = SPI_ERR_NONE;
    uint32_t start_time = SysTick->CNT;
    uint32_t timeout = SPI_TIMEOUT;

    // §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §Ô§à§ä§à§Ó§ß§à§ã§ä§Ú SPI §Ü §á§Ö§â§Ö§Õ§Ñ§é§Ö
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);/*{
        if (timeout > 0 && ((SysTick->CNT - start_time) >= (timeout * (SystemCoreClock / 1000)))){

            SPI_ERROR = SPI_ERR_TIMEOUT;
            return 0xFF;  // §´§Ñ§Û§Þ§Ñ§å§ä
        }
    }*/

    // §°§ä§á§â§Ñ§Ó§Ü§Ñ §Õ§Ñ§ß§ß§í§ç
    SPI_I2S_SendData(SPI1, data);
    //Delay_Ms(100);

    // §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §á§â§Ú§Ö§Þ§Ñ §Õ§Ñ§ß§ß§í§ç
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);
    // §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §á§â§Ú§Ö§Þ§Ñ §Õ§Ñ§ß§ß§í§ç (RXNE)
//        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);
    /* {
            if (timeout > 0 && ((SysTick->CNT - start_time) >= (timeout * (SystemCoreClock / 1000)))){

                SPI_ERROR = SPI_ERR_TIMEOUT;
                return 0xFF;  // §´§Ñ§Û§Þ§Ñ§å§ä
            }
        }
        */
    // §£§à§Ù§Ó§â§Ñ§ä §á§â§Ú§ß§ñ§ä§í§ç §Õ§Ñ§ß§ß§í§ç
    return SPI_I2S_ReceiveData(SPI1);
}

void SPI1_Test(void) {
    // §´§Ö§ã§ä §Ó §â§Ö§Ø§Ú§Þ§Ö loopback (§ß§å§Ø§ß§à §Ù§Ñ§Þ§Ü§ß§å§ä§î MOSI §ß§Ñ MISO)
    uint8_t tx_data = 0xAA;
    uint8_t rx_data = SPI1_TransmitReceive(tx_data);

    // §±§â§à§Ó§Ö§â§Ü§Ñ §á§à§Ý§å§é§Ö§ß§ß§í§ç §Õ§Ñ§ß§ß§í§ç (§Ö§ã§Ý§Ú MOSI §ã§à§Ö§Õ§Ú§ß§Ö§ß §ã MISO)
    if (rx_data != tx_data) {
        // §°§ê§Ú§Ò§Ü§Ñ §á§Ö§â§Ö§Õ§Ñ§é§Ú (§Þ§à§Ø§ß§à §Õ§à§Ò§Ñ§Ó§Ú§ä§î §à§Ò§â§Ñ§Ò§à§ä§Ü§å)
        //while (1);  // §©§Ñ§Ó§Ú§ã§Ñ§ß§Ú§Ö §á§â§Ú §à§ê§Ú§Ò§Ü§Ö (§Õ§Ý§ñ §à§ä§Ý§Ñ§Õ§Ü§Ú)
        usbSerial_println_s("SPI ERROR!");
    }

    // §¥§à§á§à§Ý§ß§Ú§ä§Ö§Ý§î§ß§í§Ö §ä§Ö§ã§ä§à§Ó§í§Ö §á§Ö§â§Ö§Õ§Ñ§é§Ú
    for (uint8_t i = 0; i < 10; i++) {
        SPI1_TransmitReceive(i);
    }
}

void spi_transfer_blocking(SPI_TypeDef *spi, uint8_t *sendData, uint8_t *getData, uint32_t length)
{
    uint32_t loop = 0;
    for(loop = 0; loop < length; loop++)
    {
        //Send SPI Byte
        while( SPI_I2S_GetFlagStatus( spi, SPI_I2S_FLAG_TXE ) == RESET ); // wait while flag is zero or TX buffer not empty
        SPI_I2S_SendData( spi, sendData[loop] );

        //Receive SPI Byte
        while(SPI_I2S_GetFlagStatus( spi, SPI_I2S_FLAG_RXNE ) == RESET ); // wait while flag is zero or RX buffer is empty
        getData[loop] = SPI_I2S_ReceiveData( spi );

    }
}
void spi_write_blocking(SPI_TypeDef *spi,const uint8_t *sendData, uint32_t length)
{
    uint32_t loop = 0;
    for(loop = 0; loop < length; loop++)
    {
        //Send SPI Byte
        while( SPI_I2S_GetFlagStatus( spi, SPI_I2S_FLAG_TXE ) == RESET ); // wait while flag is zero or TX buffer not empty
        SPI_I2S_SendData( spi, sendData[loop] );

    }
}
void spi_read_blocking(SPI_TypeDef *spi, uint8_t repeated_tx_data, uint8_t *getData, uint32_t length)
{
    uint32_t loop = 0;
    for(loop = 0; loop < length; loop++)
    {
        //Receive SPI Byte
        while(SPI_I2S_GetFlagStatus( spi, SPI_I2S_FLAG_RXNE ) == RESET ); // wait while flag is zero or RX buffer is empty
        SPI_I2S_SendData( spi, repeated_tx_data );
        getData[loop] = SPI_I2S_ReceiveData( spi );

    }
}

