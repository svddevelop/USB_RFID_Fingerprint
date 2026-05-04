/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : SVDDevelop
 * Version            : V1.0.0
 * Date               : 2025/08/15
 * Description        : The USB-CDC with RC522 and FPM10A
*********************************************************************************


//simple example for usbserial on ch32v203
/*
// SPI1 (PA5=SCK, PA6=MISO, PA7=MOSI)
RFID:
NSS         PA4     10
SCK         PA5     11
MOSI        PA7     13
MISO        PA6     12
RST         PA1     7
GND         VSS     15
3V3         VDD     16

UART2:
UART2_TX    PA2     8
UART2_RX    PA3     9

UART1:
UART1_TX    PB6     none
UART1_RX    PB7     none
 */



/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 *
 * https://github.com/guuuuus/ch32v20x_usbSerial/tree/main
 *
 * https://github.com/libdriver/as608/tree/main
 * https://github.com/libdriver/as608/blob/main/project/raspberrypi4b/src/main.c
 *
 * more information about call of the functions need
 *   to look at https://github.com/libdriver/as608/blob/main/project/raspberrypi4b/README.md
 *
 * https://circuitdigest.com/microcontroller-projects/fingerprint-sensor-interfacing-with-pic-microcontroller
 *
 *
 */

//#include "Arduino.h"
#include <Arduino_spi.h>
#include "debug.h"
#include "usb_serial.h"
#include "arduino/spi.h"
#include "uart2/uart2.h"
#include "Arduino_gpio.h"
#include <stdlib.h>


#include "rfid/rc522_gpio.h"

//#define AS608_

#ifdef AS608_
    #include "as608/as608_stm.h"
#endif

#define FINGERPRINT_
#ifdef FINGERPRINT_
    #include "fingerprint.h"
#endif


#ifdef MFRC1_
    #include "rfid/mfrc522.h"
#endif


#define RC2_
#ifdef RC2_
    #include "rfid/rc522.h"
#endif

uint32_t aa;

#ifdef MFRC1_
    MFRC522Ptr_t mfrc;
#endif

#define RFID_NOTHING    0
#define RFID_READERR    -1
#define RFID_SUCCESS    1

int8_t read_RFID(){
#ifdef MFRC1_
    for (int i = 0; i < 10; i++)
        mfrc->uid.uidByte[i] = 0;

    if (!PICC_IsNewCardPresent(mfrc))
//        return RFID_NOTHING
        ;


    PICC_ReadCardSerial(mfrc);

    //Show UID on serial monitor
    //printf("PICC dump: \n\r");
    //PICC_DumpToSerial(mfrc, &(mfrc->uid));
#endif
    return RFID_SUCCESS;
}

//*****************************************
static /*volatile*/ uint32_t systick_counter = 0;

/*void SysTick_Handler(void) {
    systick_counter++;
}*/

void systick_init(void) {
    SysTick->CTLR = 0;
    SysTick->SR = 0;
    SysTick->CNT = 0;
    SysTick->CMP = SystemCoreClock / 1000 - 1; // 1ms §Ú§ß§ä§Ö§â§Ó§Ñ§Ý
    SysTick->CTLR = 0xB; // §£§Ü§Ý§ð§é§Ú§ä§î §ã §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ§Þ§Ú
    NVIC_EnableIRQ(SysTicK_IRQn);
}

/*uint32_t systick_get_ms(void) {
    return systick_counter;
}*/

/**
  * @brief  §°§Ø§Ú§Õ§Ñ§ß§Ú§Ö §å§ã§Ý§à§Ó§Ú§ñ §ã §ä§Ñ§Û§Þ§Ñ§å§ä§à§Þ
  * @param  check_func: §µ§Ü§Ñ§Ù§Ñ§ä§Ö§Ý§î §ß§Ñ §æ§å§ß§Ü§è§Ú§ð-§á§â§Ö§Õ§Ú§Ü§Ñ§ä §Õ§Ý§ñ §á§â§à§Ó§Ö§â§Ü§Ú
  * @param  interval_ms: §ª§ß§ä§Ö§â§Ó§Ñ§Ý §á§â§à§Ó§Ö§â§Ü§Ú §Ó §Þ§Ú§Ý§Ý§Ú§ã§Ö§Ü§å§ß§Õ§Ñ§ç
  * @param  timeout_ms: §®§Ñ§Ü§ã§Ú§Þ§Ñ§Ý§î§ß§à§Ö §Ó§â§Ö§Þ§ñ §à§Ø§Ú§Õ§Ñ§ß§Ú§ñ §Ó §Þ§Ú§Ý§Ý§Ú§ã§Ö§Ü§å§ß§Õ§Ñ§ç
  * @retval 0 - §å§ã§Ý§à§Ó§Ú§Ö §Ó§í§á§à§Ý§ß§Ö§ß§à (check_func §Ó§Ö§â§ß§å§Ý != 0),
  *         1 - §ä§Ñ§Û§Þ§Ñ§å§ä
  */
uint8_t wait_for_condition(uint8_t (*check_func)(void), uint32_t interval_ms, uint32_t timeout_ms) {

    uint32_t start_time
            //= systick_get_ms(); // §¶§å§ß§Ü§è§Ú§ñ §á§à§Ý§å§é§Ö§ß§Ú§ñ §Ó§â§Ö§Þ§Ö§ß§Ú
            = systick_counter; // §¶§å§ß§Ü§è§Ú§ñ §á§à§Ý§å§é§Ö§ß§Ú§ñ §Ó§â§Ö§Þ§Ö§ß§Ú
    uint32_t last_check = start_time;
    uint8_t check_result;

    while(1) {
        uint32_t current_time //= systick_get_ms();
                                = systick_counter;

        // §±§â§à§Ó§Ö§â§Ü§Ñ §ä§Ñ§Û§Þ§Ñ§å§ä§Ñ
        if((current_time - start_time) >= timeout_ms) {
            return RFID_NOTHING; // §´§Ñ§Û§Þ§Ñ§å§ä
        }

        // §±§â§à§Ó§Ö§â§Ü§Ñ §å§ã§Ý§à§Ó§Ú§ñ §á§à §Ú§ß§ä§Ö§â§Ó§Ñ§Ý§å
        if((current_time - last_check) >= interval_ms) {
            check_result = check_func();
            if(check_result != RFID_NOTHING) {
               return check_result; // §µ§ã§Ý§à§Ó§Ú§Ö §Ó§í§á§à§Ý§ß§Ö§ß§à
            }
            last_check = current_time;
        }

        // §¿§ß§Ö§â§Ô§à§ï§æ§æ§Ö§Ü§ä§Ú§Ó§ß§à§Ö §à§Ø§Ú§Õ§Ñ§ß§Ú§Ö
        __WFI(); // §²§Ö§Ø§Ú§Þ §à§Ø§Ú§Õ§Ñ§ß§Ú§ñ §á§â§Ö§â§í§Ó§Ñ§ß§Ú§ñ
    }
}

/*
 * // §¨§Õ§Ö§Þ §ß§Ñ§Ø§Ñ§ä§Ú§ñ §Ü§ß§à§á§Ü§Ú §ã §á§â§à§Ó§Ö§â§Ü§à§Û §Ü§Ñ§Ø§Õ§í§Ö 50§Þ§ã §Ú §ä§Ñ§Û§Þ§Ñ§å§ä§à§Þ 5 §ã§Ö§Ü§å§ß§Õ
 * if(wait_for_condition(check_button_pressed, 50, 5000)) {
 *   // §´§Ñ§Û§Þ§Ñ§å§ä - §Ü§ß§à§á§Ü§Ñ §ß§Ö §ß§Ñ§Ø§Ñ§ä§Ñ
 *   printf("Timeout waiting for button press!\n");
 * } else {
 *   // §¬§ß§à§á§Ü§Ñ §ß§Ñ§Ø§Ñ§ä§Ñ
 *   printf("Button pressed!\n");
 * }
 */


//*****************************************

char* printHexCompact(uint8_t value) {
    static char result[3];  // "0xXX\0" (4 §ã§Ú§Þ§Ó§à§Ý§Ñ + §ß§å§Ý§î-§ä§Ö§â§Þ§Ú§ß§Ñ§ä§à§â)
    char nibble;

    // §¶§à§â§Þ§Ú§â§å§Ö§Þ §ã§ä§â§à§Ü§å
    //result[0] = '0';
    //result[1] = 'x';

    // §³§ä§Ñ§â§ê§Ú§Û §á§à§Ý§å§Ò§Ñ§Û§ä
    nibble = (value >> 4) & 0x0F;
    result[0] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    // §®§Ý§Ñ§Õ§ê§Ú§Û §á§à§Ý§å§Ò§Ñ§Û§ä
    nibble = value & 0x0F;
    result[1] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    result[2] = '\0';  // §¯§å§Ý§î-§ä§Ö§â§Þ§Ú§ß§Ñ§ä§à§â

    return result;
}

uint8_t testRC522(){
#define RC522_CMD_READ 0x80

uint8_t RC522_ReadReg(uint8_t reg) {
    uint8_t value;
    //GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_RESET);  // CS = LOW
    digitalWrite16(GPIOA, GPIO_Pin_4, 0);
    SPI1_TransmitReceive(reg | RC522_CMD_READ);  // §°§ä§á§â§Ñ§Ó§Ü§Ñ §Ü§à§Þ§Ñ§ß§Õ§í §é§ä§Ö§ß§Ú§ñ
    value = SPI1_TransmitReceive(0x00);         // §¹§ä§Ö§ß§Ú§Ö §Ù§ß§Ñ§é§Ö§ß§Ú§ñ
    //GPIO_WriteBit(GPIOA, GPIO_Pin_4, Bit_SET);   // CS = HIGH
    digitalWrite16(GPIOA, GPIO_Pin_4, 1);
    return value;
}

// §±§â§à§Ó§Ö§â§Ü§Ñ §Ó§Ö§â§ã§Ú§Ú RC522 (§Õ§à§Ý§Ø§ß§à §Ó§Ö§â§ß§å§ä§î 0x92 §Ú§Ý§Ú 0x88)
uint8_t version = RC522_ReadReg(0x37);
if (version == 0x92 || version == 0x88) {
    // §³§Ó§ñ§Ù§î §å§ã§ä§Ñ§ß§à§Ó§Ý§Ö§ß§Ñ!
    return 1;
}
return 0;
}

//***************************************

#ifdef FINGERPRINT_

void finger_update(){
    /*
    char temp[30];
    snprintf(temp, 30, "Set Fingerprint");
    LCD_SetCursor(0, 0);
    LCD_Printf(temp);

    snprintf(temp, 30, "Enter to Start");
    LCD_SetCursor(0, 0);
    LCD_Printf(temp);

    if(fingerprint_mode >= 0){

        snprintf(temp, 30, "Finger %s", fingerprint_mode == 0? "Recorded" : "Error");
        LCD_SetCursor(0, 0);
        LCD_Printf(temp);
    }

    uint16_t template_num = get_template_number();
    snprintf(temp, 30, template_num == 0 ? "No Finger Saved" : "Finger Saved");
    LCD_SetCursor(0, 0);
    LCD_Printf(temp);
    */
}

#endif

//***************************************
#define _END_OF_NUM(x)    (x+5)
#define _BEGIN_OF_NUM(x)  (x)

#include "bildvers.h"
uint64_convert_t buildversion;

int main(void)
{

    //buildversion  = *get_buildversion();
    uint16_t loc_id; //local id
    uint8_t fpr; //fingerprint result

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

    SystemCoreClockUpdate();

    static unsigned char rx_buffer[255];
    static uint8_t rx_len = 0;

    /*
init_uart2();
//UART_Transmit(USART2, 51, 1, 1000);
USART_WriteByte(USART2, 55);
uint8_t ca = USART_available(USART2);
if ( ca )
    fpr = USART_ReadByte(USART2);
*/

    usbSerial_begin();

    Delay_Init();

    //******************
    while (!usbSerial_connected())
       ;

    usbSerial_println_s("GPIOINIT\n");
    usbSerial_flush();
    Delay_Ms(50);

    //SPI1_Init();

    //********************************
    //*  §©§Ñ§á§å§ã§Ü §ä§Ö§ã§ä§Ñ SPI            *
    //********************************
    //while (1) //SPI1_Test();
    //    SPI1_TransmitReceive(0xA5);
    //********************************


    // DOES NOT EXIST IN F6P6
    //usbSerial_println_s("UART1_INIT\r");
    //USART1_Remap_Init(9600);

//    usbSerial_println_s("UART2_INIT\r");
//    init_uart2_with_irq(57600);

//    GPIO_PA3_PA4_Init();

    usbSerial_println_s("SPIINIT\r");
    usbSerial_flush();
    Delay_Ms(50);

    #ifdef MFRC1_
        mfrc = MFRC522_Init();
        PCD_Init(mfrc, SPI1);
    #endif
    #ifdef RC2_
        uint8_t status;
        uint8_t str[MAX_LEN]; // Max_LEN = 16
        uint8_t sNum[5];
        // USER CODE END PV
          // USER CODE BEGIN 2
          RC_MFRC522_Init();
    #endif

    usbSerial_println_s("PCDINIT\r");
    usbSerial_flush();
    Delay_Ms(50);


    #ifdef AS608_
        as608_init();

    #endif

    #ifdef FINGERPRINT_

        Adafruit_Fingerprint FP;
        Adafruit_Fingerprint_init(&FP, 0x0);
        Adafruit_Fingerprint_begin(&FP, 57600);





        if ( Adafruit_Fingerprint_verifyPassword(&FP) ) {
            usbSerial_println_s("RFID sensor found.\n");
          } else {
              usbSerial_println_s("sensor RFID does not found!\r\n");
          }
        usbSerial_flush();

    #endif // FINGERPRINT_

    usbSerial_println_s("AS608\r");
    usbSerial_flush();
    Delay_Ms(50);

//    PCD_Init();

    usbSerial_println_s("MAIN\r");
    usbSerial_flush();
    Delay_Ms(50);
    //******************

    unsigned short counter = 0;
    rx_len = 0;
    // wait for connection
    while (!usbSerial_connected())
       ;
    // wait a bit
    Delay_Ms(500);

    /*usbSerial_println_s("VERSION:");
    Str s = String(printHexCompact( (TOBYTE(BUILD_YEAR_CH2,BUILD_YEAR_CH3) ) ));

    usbSerial_print_s( printHexCompact( (TOBYTE(BUILD_YEAR_CH2,BUILD_YEAR_CH3) ) ) );
    usbSerial_print_s( printHexCompact( (TOBYTE(BUILD_MONTH_CH0,BUILD_MONTH_CH1) ) ) );
    usbSerial_print_s( printHexCompact( (TOBYTE(BUILD_DAY_CH0,BUILD_DAY_CH1) ) ) );
    usbSerial_print_s( printHexCompact( (TOBYTE(BUILD_HOUR_CH0,BUILD_HOUR_CH1)) ) );
    //usbSerial_print_s( printHexCompact(  ) );
    //usbSerial_print_s( printHexCompact(  ) );*/


    usbSerial_println_s("\r\nMAIN ready!\r");
    usbSerial_flush();
    while (1)
    {
        unsigned char incommingData[255];
        unsigned short len = 0;
        if (usbSerial_available())
        {
            while (usbSerial_available())
            {
                incommingData[len] = usbSerial_read();

                if ( incommingData[len] == 0x0D ){

                    rx_buffer[rx_len] = incommingData[len];
                    usbSerial_print_s("\r\n<");
                    usbSerial_print_s( rx_buffer );
                    usbSerial_println_s(">\r\n");

                    if
                          ( memcmp(rx_buffer, "<rfidscan>", 10) == 0)

                    {

                    #ifdef RC2_
                        for (int i = 0; i < sizeof(str); i++)
                            str[i] = 0;
                        status = MFRC522_Request(PICC_REQIDL, str);
                        status = MFRC522_Anticoll(str);
                        memcpy(sNum, str, 5);
                        usbSerial_print_s("<UID=");
                        for (int i = 0; i < 5; i++)
                            usbSerial_print_s( printHexCompact( sNum[i] ) );

                        //mfrc522_uid.
                        usbSerial_println_s(">");
                        usbSerial_flush();
                        Delay_Ms(100);

                    #endif  //RC2_
                    }//rfidscan


                    #ifdef AS608_


                        if (memcmp(rx_buffer, "<fprint>", 8) == 0)
                        if (
                                ( CheckFinger() == FP_OK)
                            ){
                            usbSerial_print_s(">>>");
                            fpr = GetNumberOfFinger();

                            usbSerial_print_s("finger:");

                            usbSerial_print_i(fpr);

                            usbSerial_println_s(" \r\n");
                            usbSerial_print_s("idfromfinger:");

                            usbSerial_print_i(IDFromFinger);

                            usbSerial_println_s(" \r\n");
                        }//fprint


                       if (
                               (memcmp(rx_buffer, "<fpclearall>", 12) == 0)

                           ){
                           fpr = DeleteAllFinger();
                       }//fpclearall

                       if (
                               (memcmp(rx_buffer, "<fpdel", 6) == 0)

                           ){

                               rx_buffer[_END_OF_NUM(6)] = 0;
                               loc_id = atoi(&rx_buffer[_BEGIN_OF_NUM(6)]);

                               usbSerial_print_s("delete(");

                               usbSerial_print_i(loc_id);

                               usbSerial_print_s(") \r\n");

                               fpr = deleteFinger(loc_id);

                               usbSerial_print_s("<fpdel ret=\"");

                               usbSerial_print_i(fpr);

                               usbSerial_println_s("\"/>\r\n");



                       }//fpdel

                       if (
                               (memcmp(rx_buffer, "<fpenroll", 9) == 0)

                           ){

                               rx_buffer[_END_OF_NUM(9)] = 0;
                               loc_id = atoi(&rx_buffer[_BEGIN_OF_NUM(9)]);

                               usbSerial_print_s("enroll(");

                               usbSerial_print_i(loc_id);

                               usbSerial_print_s(") \r\n");

                               fpr = RegistryNewFinger(loc_id);
                               usbSerial_print_s("<fpenroll ret=\"");

                               usbSerial_print_i(fpr);

                               usbSerial_println_s("\"/>\r\n");

                       }//fpenroll

                    #endif  //AS608_


                    #ifdef FINGERPRINT_
                       if (memcmp(rx_buffer, "<fprint>", 8) == 0){

 //                          fpr = check_fingerprint();
                           usbSerial_print_s("<fprint ret=\"");

                           usbSerial_print_i(fpr);

                           usbSerial_println_s("\"/>\r\n");
                           usbSerial_flush();
                       }

                       if (
                            (memcmp(rx_buffer, "<fpenroll", 9) == 0)

                           ){

                                  rx_buffer[_END_OF_NUM(9)] = 0;
                                  loc_id = atoi(&rx_buffer[_BEGIN_OF_NUM(9)]);

                                  usbSerial_print_s("enroll(");

                                  usbSerial_print_i(loc_id);

                                  usbSerial_print_s(") \r\n");
                                  usbSerial_flush();

//                                  fpr = save_fingerprint(loc_id);
                                  usbSerial_print_s("<fpenroll ret=\"");

                                  usbSerial_print_i(fpr);

                                  usbSerial_println_s("\"/>\r\n");

                                              }//fpenroll
                    #endif // FINGERPRINT_



                    rx_len = 255; ///!! Achtung !!

                } else {

                  if ( rx_len > sizeof(rx_buffer)-2 )
                      rx_len = 0;

                  rx_buffer[rx_len] = incommingData[len];
                }
                rx_len++;

                len++;
            }
            usbSerial_writeP(incommingData, len);
        }
        //usbSerial_println_i(counter);

        usbSerial_flush();
        counter++;
        Delay_Ms(100);
    }
    //*/
}

