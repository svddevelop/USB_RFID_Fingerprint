//
//  https://forum.arduino.cc/t/fingerprint-sensor-as608-with-uno/1118222
//

#ifndef ADAFRUIT_FINGERPRINT_H
#define ADAFRUIT_FINGERPRINT_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "ch32v20x.h"

// §°§á§â§Ö§Õ§Ö§Ý§Ö§ß§Ú§ñ §ã§ä§Ñ§ä§å§ã§à§Ó
#define FINGERPRINT_OK 0x00
#define FINGERPRINT_PACKETRECIEVEERR 0x01
#define FINGERPRINT_NOFINGER 0x02
#define FINGERPRINT_IMAGEFAIL 0x03
#define FINGERPRINT_IMAGEMESS 0x06
#define FINGERPRINT_FEATUREFAIL 0x07
#define FINGERPRINT_NOMATCH 0x08
#define FINGERPRINT_NOTFOUND 0x09
#define FINGERPRINT_ENROLLMISMATCH 0x0A
#define FINGERPRINT_BADLOCATION 0x0B
#define FINGERPRINT_DBRANGEFAIL 0x0C
#define FINGERPRINT_UPLOADFEATUREFAIL 0x0D
#define FINGERPRINT_PACKETRESPONSEFAIL 0x0E
#define FINGERPRINT_UPLOADFAIL 0x0F
#define FINGERPRINT_DELETEFAIL 0x10
#define FINGERPRINT_DBCLEARFAIL 0x11
#define FINGERPRINT_PASSFAIL 0x13
#define FINGERPRINT_INVALIDIMAGE 0x15
#define FINGERPRINT_FLASHERR 0x18
#define FINGERPRINT_INVALIDREG 0x1A
#define FINGERPRINT_ADDRCODE 0x20
#define FINGERPRINT_PASSVERIFY 0x21
#define FINGERPRINT_STARTCODE 0xEF01

// §´§Ú§á§í §á§Ñ§Ü§Ö§ä§à§Ó
#define FINGERPRINT_COMMANDPACKET 0x1
#define FINGERPRINT_DATAPACKET 0x2
#define FINGERPRINT_ACKPACKET 0x7
#define FINGERPRINT_ENDDATAPACKET 0x8

// §¬§à§Õ§í §à§ê§Ú§Ò§à§Ü
#define FINGERPRINT_TIMEOUT 0xFF
#define FINGERPRINT_BADPACKET 0xFE

// §¬§à§Þ§Ñ§ß§Õ§í
#define FINGERPRINT_GETIMAGE 0x01
#define FINGERPRINT_IMAGE2TZ 0x02
#define FINGERPRINT_SEARCH 0x04
#define FINGERPRINT_REGMODEL 0x05
#define FINGERPRINT_STORE 0x06
#define FINGERPRINT_LOAD 0x07
#define FINGERPRINT_UPLOAD 0x08
#define FINGERPRINT_DELETE 0x0C
#define FINGERPRINT_EMPTY 0x0D
#define FINGERPRINT_READSYSPARAM 0x0F
#define FINGERPRINT_SETPASSWORD 0x12
#define FINGERPRINT_VERIFYPASSWORD 0x13
#define FINGERPRINT_HISPEEDSEARCH 0x1B
#define FINGERPRINT_TEMPLATECOUNT 0x1D
#define FINGERPRINT_AURALEDCONFIG 0x35
#define FINGERPRINT_LEDON 0x50
#define FINGERPRINT_LEDOFF 0x51

// §¯§Ñ§ã§ä§â§à§Û§Ü§Ú LED
#define FINGERPRINT_LED_BREATHING 0x01
#define FINGERPRINT_LED_FLASHING 0x02
#define FINGERPRINT_LED_ON 0x03
#define FINGERPRINT_LED_OFF 0x04
#define FINGERPRINT_LED_GRADUAL_ON 0x05
#define FINGERPRINT_LED_GRADUAL_OFF 0x06
#define FINGERPRINT_LED_RED 0x01
#define FINGERPRINT_LED_BLUE 0x02
#define FINGERPRINT_LED_PURPLE 0x03

// §²§Ö§Ô§Ú§ã§ä§â§í
#define FINGERPRINT_REG_ADDR_ERROR 0x1A
#define FINGERPRINT_WRITE_REG 0x0E
#define FINGERPRINT_BAUD_REG_ADDR 0x4
#define FINGERPRINT_SECURITY_REG_ADDR 0x5
#define FINGERPRINT_PACKET_REG_ADDR 0x6

// §¯§Ñ§ã§ä§â§à§Û§Ü§Ú §ã§Ü§à§â§à§ã§ä§Ú §á§Ö§â§Ö§Õ§Ñ§é§Ú
#define FINGERPRINT_BAUDRATE_9600 0x1
#define FINGERPRINT_BAUDRATE_19200 0x2
#define FINGERPRINT_BAUDRATE_28800 0x3
#define FINGERPRINT_BAUDRATE_38400 0x4
#define FINGERPRINT_BAUDRATE_48000 0x5
#define FINGERPRINT_BAUDRATE_57600 0x6
#define FINGERPRINT_BAUDRATE_67200 0x7
#define FINGERPRINT_BAUDRATE_76800 0x8
#define FINGERPRINT_BAUDRATE_86400 0x9
#define FINGERPRINT_BAUDRATE_96000 0xA
#define FINGERPRINT_BAUDRATE_105600 0xB
#define FINGERPRINT_BAUDRATE_115200 0xC

// §µ§â§à§Ó§ß§Ú §Ò§Ö§Ù§à§á§Ñ§ã§ß§à§ã§ä§Ú
#define FINGERPRINT_SECURITY_LEVEL_1 0X1
#define FINGERPRINT_SECURITY_LEVEL_2 0X2
#define FINGERPRINT_SECURITY_LEVEL_3 0X3
#define FINGERPRINT_SECURITY_LEVEL_4 0X4
#define FINGERPRINT_SECURITY_LEVEL_5 0X5

// §²§Ñ§Ù§Þ§Ö§â§í §á§Ñ§Ü§Ö§ä§à§Ó
#define FINGERPRINT_PACKET_SIZE_32 0X0
#define FINGERPRINT_PACKET_SIZE_64 0X1
#define FINGERPRINT_PACKET_SIZE_128 0X2
#define FINGERPRINT_PACKET_SIZE_256 0X3

#define DEFAULTTIMEOUT 1000

// §³§ä§â§å§Ü§ä§å§â§Ñ §á§Ñ§Ü§Ö§ä§Ñ
typedef struct {
    uint16_t start_code;
    uint8_t address[4];
    uint8_t type;
    uint16_t length;
    uint8_t data[64];
} Adafruit_Fingerprint_Packet;

// §³§ä§â§å§Ü§ä§å§â§Ñ §Õ§Ý§ñ §ç§â§Ñ§ß§Ö§ß§Ú§ñ §ã§à§ã§ä§à§ñ§ß§Ú§ñ §Õ§Ñ§ä§é§Ú§Ü§Ñ
typedef struct {
    // §±§å§Ò§Ý§Ú§é§ß§í§Ö §á§Ö§â§Ö§Þ§Ö§ß§ß§í§Ö §ã§à§ã§ä§à§ñ§ß§Ú§ñ
    uint16_t fingerID;
    uint16_t confidence;
    uint16_t templateCount;

    uint16_t status_reg;
    uint16_t system_id;
    uint16_t capacity;
    uint16_t security_level;
    uint32_t device_addr;
    uint16_t packet_len;
    uint16_t baud_rate;

    // §±§â§Ú§Ó§Ñ§ä§ß§í§Ö §á§Ö§â§Ö§Þ§Ö§ß§ß§í§Ö
    uint32_t thePassword;
    uint32_t theAddress;
    uint8_t recvPacket[20];


    USART_TypeDef * UART2;

    // §µ§Ü§Ñ§Ù§Ñ§ä§Ö§Ý§Ú §ß§Ñ §æ§å§ß§Ü§è§Ú§Ú §Õ§Ý§ñ §â§Ñ§Ò§à§ä§í §ã UART
    //void (*serial_write)(uint8_t);
    //int (*serial_available)(void);
    //int (*serial_read)(void);
    //void (*serial_begin)(uint32_t);
} Adafruit_Fingerprint;

// §±§â§à§ä§à§ä§Ú§á§í §æ§å§ß§Ü§è§Ú§Û
void Adafruit_Fingerprint_init(Adafruit_Fingerprint *fp,
                              //void (*write_func)(uint8_t),
                              //int (*available_func)(void),
                              //int (*read_func)(void),
                              //void (*begin_func)(uint32_t),
                              uint32_t password);

void Adafruit_Fingerprint_begin(Adafruit_Fingerprint *fp, uint32_t baud);
bool Adafruit_Fingerprint_verifyPassword(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_getParameters(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_getImage(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_image2Tz(Adafruit_Fingerprint *fp, uint8_t slot);
uint8_t Adafruit_Fingerprint_createModel(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_emptyDatabase(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_storeModel(Adafruit_Fingerprint *fp, uint16_t id);
uint8_t Adafruit_Fingerprint_loadModel(Adafruit_Fingerprint *fp, uint16_t id);
uint8_t Adafruit_Fingerprint_getModel(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_deleteModel(Adafruit_Fingerprint *fp, uint16_t id);
uint8_t Adafruit_Fingerprint_fingerFastSearch(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_fingerSearch(Adafruit_Fingerprint *fp, uint8_t slot);
uint8_t Adafruit_Fingerprint_getTemplateCount(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_setPassword(Adafruit_Fingerprint *fp, uint32_t password);
uint8_t Adafruit_Fingerprint_LEDcontrol(Adafruit_Fingerprint *fp, bool on);
uint8_t Adafruit_Fingerprint_LEDcontrol_ex(Adafruit_Fingerprint *fp, uint8_t control,
                                         uint8_t speed, uint8_t coloridx, uint8_t count);
uint8_t Adafruit_Fingerprint_setBaudRate(Adafruit_Fingerprint *fp, uint8_t baudrate);
uint8_t Adafruit_Fingerprint_setSecurityLevel(Adafruit_Fingerprint *fp, uint8_t level);
uint8_t Adafruit_Fingerprint_setPacketSize(Adafruit_Fingerprint *fp, uint8_t size);
void Adafruit_Fingerprint_writeStructuredPacket(Adafruit_Fingerprint *fp,
                                              const Adafruit_Fingerprint_Packet *p);
uint8_t Adafruit_Fingerprint_getStructuredPacket(Adafruit_Fingerprint *fp,
                                               Adafruit_Fingerprint_Packet *p,
                                               uint16_t timeout);

// §±§â§Ú§Ó§Ñ§ä§ß§í§Ö §æ§å§ß§Ü§è§Ú§Ú (§Õ§à§Ý§Ø§ß§í §Ò§í§ä§î §à§á§â§Ö§Õ§Ö§Ý§Ö§ß§í §Ó .c §æ§Ñ§Û§Ý§Ö)
uint8_t Adafruit_Fingerprint_checkPassword(Adafruit_Fingerprint *fp);
uint8_t Adafruit_Fingerprint_writeRegister(Adafruit_Fingerprint *fp, uint8_t regAdd, uint8_t value);
uint8_t Adafruit_Fingerprint_writeRegister(Adafruit_Fingerprint *fp, uint8_t regAdd, uint8_t value);
uint8_t Adafruit_Fingerprint_setBaudRate(Adafruit_Fingerprint *fp, uint8_t baudrate);
uint8_t Adafruit_Fingerprint_setSecurityLevel(Adafruit_Fingerprint *fp, uint8_t level);
uint8_t Adafruit_Fingerprint_setPacketSize(Adafruit_Fingerprint *fp, uint8_t size);

#endif // ADAFRUIT_FINGERPRINT_H
