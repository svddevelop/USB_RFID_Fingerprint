// ===================================================================================
// Project:   Example for CH32X035/X034/X033
// Version:   v1.0
// Year:      2025
// Author:    SVDDevelop, based on Stefan Wagner's code
// Github:    https://github.com/svddevelop/USB_RFID_Fingerprint#
// License:   http://creativecommons.org/licenses/by-sa/3.0/
// ===================================================================================
//
// -------------------------
// - Make sure GCC toolchain (gcc-riscv64-unknown-elf, newlib) and Python3 with
//   chprog and rvprog (via pip) are installed. In addition, Linux requires access
//   rights to the USB bootloader.
// - Press the BOOT button on the MCU board and keep it pressed while connecting it
//   via USB to your PC.
// - Run 'make flash'.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================

/*              PIN CONNECTION x033F8P6
 *
 * {7}          GND
 * {9}          Vdd
 *
 * {5} PC16/11  UDM
 * {6} PC17/10  UDP
 *
 * {8} PC18     SWDIO
 * {18}PC19     SWSCK
 *
 * {16}PA2      TX2
 * {17}PA3      RX2
 *
 * {2}PB0       TX4
 * {3}PB1       RX4
 *
 *
 251110 - §ã§à§Ù§Õ§Ñ§Ý §ã§ç§Ö§Þ§å §ã §á§Ú§ä§Ñ§ß§Ú§Ö§Þ mc 5§Ó§à§Ý§î§ä. §å§â§à§Ó§Ö§ß§î §ã§Ú§Ô§ß§Ñ§Ý§Ñ §Ó §ß§à§â§Þ§Ö §Ú §ã§Ö§ß§ã§à§â §Ó §ä§Ñ§Ü§à§Þ §Ó§Ñ§â§Ú§Ñ§ß§ä§Ö §à§ä§Ó§Ö§é§Ñ§Ö§ä.
 §±§Ñ§â§Ñ§Ý§Ý§Ö§Ý§î§ß§à §ß§à§Ø§Ü§Ö 17 (FP_TX - mcu RX2) §Ó§Ú§ã§Ú§ä §Ö§ë§Ö §à§Õ§Ú§ß §Ñ§Õ§Ñ§á§ä§Ö§â, §Ü§à§ä§à§â§í§Û §á§â§Ú§ß§Ú§Þ§Ñ§Ö§ä (!) §±§²§¡§£§ª§­§¾§¯§½§¦ §¬§°§¥§½.

 §ß§à Adafruit_Fingerprint::getStructuredPacket() §á§à§é§Ö§Þ§å§ä§à §á§â§Ú§ß§Ú§Þ§Ñ§Ö§ä §ß§Ö§Ó§Ö§â§ß§í§Ö §Õ§Ñ§ß§ß§í§Ö.
 §±§â§à§Ò§à§Ó§Ñ§Ý §ã §á§Ñ§â§Ñ§Ý§Ý§Ö§Ý§î§ß§í§Þ §Ñ§Õ§Ñ§á§ä§Ö§â§à§Þ §á§Ö§â§Ö§ã§í§Ý§Ñ§ä§î §Ò§Ñ§Û§ä§í - §á§â§Ú§ç§à§Õ§ñ§ä §ß§à§â§Þ§Ñ§Ý§î§ß§à. §ß§à §á§à §à§Õ§ß§à§Þ§å §Ò§Ñ§Û§ä§å §á§Ö§â§Ö§Õ§Ñ§Ö§ä§ã§ñ.
 
 *
 */

#define FP_ACTIVE

#include "system.h"                               // system functions
#include "gpio.h"                                 // GPIO functions
#include "USB/usb_cdc.h"
#include "uart/uart.h"

#include "fp/Adafruit_Fingerprint.h"
#include "fp/fp_custom.h"
#include "cmd/cdc_cmd.h"

#define RC2_

#include "rfid/rc522.h"
#include "rfid/rc522_gpio.h"
#include "spi/spi.h"



#define PIN_LED PB1                               // define LED pin

static char cdc_buffer[256];
static int cdc_buffer_len = 0;

#ifndef __code
#define __code const __attribute__((section(".rodata")))
#endif

__code char c_msg_fp_warn1[]          = "\r\nSensor doesn't contain any fingerprint data. Please run the 'enroll' example.\r\n";
__code char c_fpmsg_2[]               = "Did not find fingerprint sensor!";
__code char c_fpmsg_1[]               = "Found fingerprint sensor!";
//__code char ppp[] = "abc";

static char do_tickinfo = 0; 
void printTimestamp(){

  CDC_writeDec(((int32_t)(STK->CNTL)));
  CDC_write('\r');
  CDC_write('\n');

}

uint32_t get_tickCount(){

    return ((int32_t)(STK->CNTL));
}

void printTimestampBetween(uint32_t a_s, uint32_t a_e){

  CDC_writeDec((a_e - a_s ));
  CDC_write('\r');
  CDC_write('\n');

}

char* printHexCompact(uint8_t value) {

    static char result[3];  
    
    char nibble;

    nibble = (value >> 4) & 0x0F;
    result[0] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    nibble = value & 0x0F;
    result[1] = (nibble > 9) ? (nibble - 10 + 'A') : (nibble + '0');

    result[2] = '\0';  

    return result;
}

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  // Setup

  CLK_init();
  HSI_enable();
  

  PIN_output(PIN_LED);                            // set LED pin to output
  
  CDC_init();
  UART2_init();
 
  finger.begin(57600);    

  //================ RFID =====================================
        SPI_init();

        uint8_t str[MAX_LEN]; // Max_LEN = 16
        uint8_t sNum[5];


        RC_MFRC522_Init();
        /*
        uint8_t rc_v = 0;
        if ( MFRC522_Read(VersionReg, &rc_v) == MI_OK){

            CDC_writeString("<rfid version=\""); //(0x91/0x92 = §Ü§Ý§à§ß§Ö, 0x88 = §à§â§Ú§Ô§Ú§ß§Ñ§Ý)\n
            CDC_writeHex(rc_v, 2);
            CDC_writeLine("\"/>");
        }
        */


  //============================================================
  


  //// Loop
  //while(1) {
    //PIN_toggle(PIN_LED);                          // toggle LED
    DLY_ms(5);
//    IWDG_start(3500);  
    
    
    //************** FP ********************
      #ifdef FP_ACTIVE
      while (1) 
      {
        if (finger.verifyPassword()) {

          FPMessage(120, c_fpmsg_1);
          break;

        } else {
          FPMessage(121, c_fpmsg_2);
          //while (1) { DLY_ms(1); }
          DLY_ms(1000);


        }
        CDC_flush();
      }
      CDC_flush();
      #endif


      IWDG_feed();

      // CDC_writeLine("Reading sensor parameters\r\n");
      // finger.getParameters();
      // CDC_writeString("Status: 0x"); CDC_writeHex(finger.status_reg, 8);
      // CDC_writeString("\r\nSys ID: 0x"); CDC_writeHex(finger.system_id, 8);
      // CDC_writeString("\r\nCapacity: "); CDC_writeDec(finger.capacity);
      // CDC_writeString("\r\nSecurity level: "); CDC_writeDec(finger.security_level);
      // CDC_writeString("\r\nDevice address: "); CDC_writeHex(finger.device_addr, 8);
      // CDC_writeString("\r\nPacket len: "); CDC_writeDec(finger.packet_len);
      // CDC_writeString("\r\nBaud rate: "); CDC_writeDec(finger.baud_rate);

      #ifdef FP_ACTIVE
      finger.getTemplateCount();

      if (finger.templateCount == 0) {
        FPMessage(122, c_msg_fp_warn1);
      }
      else {
        //CDC_writeLine("Waiting for valid finger...\r\n");
        //CDC_writeString("Sensor contains "); CDC_writeDec(finger.templateCount); CDC_writeLine(" templates\r\n");
        //break;
      }
      #endif


    //**********************************                                    // wait a bit
  // Loop
  // Loop
  while(1) {
    //PIN_toggle(PIN_LED);                          // toggle LED
    //DLY_ms(1);                                      // wait a bit

    //printTimestamp();
    IWDG_feed();

    int count = CDC_available();
    if (count ){

        if ( count > sizeof(cdc_buffer))
            count = sizeof(cdc_buffer);


        for (int i = 0; i < count; i++){
            cdc_buffer[i] = CDC_read();

        }
        cdc_buffer_len = count;

        if ( ifcmdexec(cdc_buffer, cdc_buffer_len ) ){

            count = 0;
            for(int i = 0; i < sizeof(cdc_buffer); i++ )
                cdc_buffer[i] = 0;

        }


        if ( count > 0 ){

            /*for (int i = 0; i < count; i++){


                char ch = cdc_buffer[i];
                UART2_write( ch );
                //CDC_write( ch ); // for test of buffer

                //UART4_write( ch );
            }*/

            //process_cdc( &global_conf, cdc_buffer, &cdc_buffer_len );

        }
        CDC_flush();

    }

    uint32_t tick_start, tick_end;
    tick_start = get_tickCount();
    //printTimestamp();

    #ifdef FP_ACTIVE
    uint16_t fp_confidence = 0;
    uint8_t fp_scan_id = getFingerprintIDez( &fp_confidence );
    if ( (fp_scan_id > 0) & (fp_scan_id < 128) ){

      CDC_writeString("<fp_scan confidence=\"");CDC_writeDec(fp_confidence);
      CDC_writeString("\" scanid=\"");
      CDC_writeDec(fp_scan_id);CDC_writeLine("\" />");
      CDC_flush();

    }
    #endif

    //printTimestamp();
    tick_end = get_tickCount();
    //printTimestampBetween(tick_start, tick_end);
    tick_start = get_tickCount();

    IWDG_feed();

    //***************  RFID *******************

                        

                        for (int i = 0; i < sizeof(str); i++)
                            str[i] = 0;
                        uchar status1 = MFRC522_Request(PICC_REQIDL, str);
                        //CDC_writeDec(status1);
                        uchar status2 = MFRC522_Anticoll(str);
                        //CDC_writeDec(status2);

                        if (( status1 == MI_OK) & ( status2 == MI_OK))
                        {

                          memcpy(sNum, str, 5);
                          CDC_writeString("<rfid UID=\"");
                          for (int i = 0; i < 5; i++)
                              CDC_writeString( printHexCompact( sNum[i] ) );

                          //mfrc522_uid.
                          CDC_writeLine("\">");
                        }
                        CDC_flush();
                        //DLY_ms(300);
                        DLY_ms(10);

                  
                    
 

    //**********************************                                    // wait a bit    

    //printTimestamp();
    tick_end = get_tickCount();
    //printTimestampBetween(tick_start, tick_end);


  }


}
