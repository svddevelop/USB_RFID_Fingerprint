#include "fingerprint.h"
#include <string.h>
#include <stdbool.h>
#include "../uart2/uart2.h"
#include "../stm32wrap/stm32wrap.h"

// §±§â§Ú§Ó§Ñ§ä§ß§í§Ö §Þ§Ñ§Ü§â§à§ã§í §Õ§Ý§ñ §â§Ñ§Ò§à§ä§í §ã §á§Ñ§Ü§Ö§ä§Ñ§Þ§Ú
/*

 #define GET_CMD_PACKET(...) \
    uint8_t data[] = {__VA_ARGS__}; \
    Adafruit_Fingerprint_Packet packet = { \
        .start_code = FINGERPRINT_STARTCODE, \
        .type = FINGERPRINT_COMMANDPACKET, \
        .length = sizeof(data), \
        .address = {0xFF, 0xFF, 0xFF, 0xFF} \
    }; \
    memcpy(packet.data, data, sizeof(data)); \
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet); \
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK) \
        return FINGERPRINT_PACKETRECIEVEERR; \
    if (packet.type != FINGERPRINT_ACKPACKET) \
        return FINGERPRINT_PACKETRECIEVEERR;

#define SEND_CMD_PACKET(...) \
    GET_CMD_PACKET(__VA_ARGS__); \
    return packet.data[0];

*/

void serial_write(Adafruit_Fingerprint *fp, uint8_t sendData){

    //UART_Transmit(fp->UART2, &sendData, 1, 500);
    USART_WriteByte(fp->UART2, sendData);

}

uint8_t serial_read(Adafruit_Fingerprint *fp){

    return USART_ReadByte(fp->UART2);
}

bool serial_available(Adafruit_Fingerprint *fp){

    return (USART_available(fp->UART2) /*== 0*/);

}

/***************************************************************************
 PUBLIC FUNCTIONS
 ***************************************************************************/

void Adafruit_Fingerprint_init(Adafruit_Fingerprint *fp,
                             //void (*write_func)(uint8_t),
                             //int (*available_func)(void),
                             //int (*read_func)(void),
                             //void (*begin_func)(uint32_t),
                             uint32_t password) {
    fp->UART2 = USART2;
    fp->thePassword = password;
    fp->theAddress = 0xFFFFFFFF;

    //fp->serial_write = write_func;
    //fp->serial_available = available_func;
    //fp->serial_read = read_func;
    //fp->serial_begin = begin_func;

    // §ª§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ §á§Ö§â§Ö§Þ§Ö§ß§ß§í§ç §ã§à§ã§ä§à§ñ§ß§Ú§ñ
    fp->fingerID = 0;
    fp->confidence = 0;
    fp->templateCount = 0;
    fp->status_reg = 0x0;
    fp->system_id = 0x0;
    fp->capacity = 64;
    fp->security_level = 0;
    fp->device_addr = 0xFFFFFFFF;
    fp->packet_len = 64;
    fp->baud_rate = 57600;
}

void Adafruit_Fingerprint_begin(Adafruit_Fingerprint *fp, uint32_t baudrate) {
    //if (fp->serial_begin) {
    //    fp->serial_begin(baudrate);
    //}
    // §©§Ñ§Õ§Ö§â§Ø§Ü§Ñ §Õ§Ý§ñ §Ú§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§Ú §ã§Ö§ß§ã§à§â§Ñ
    //for (volatile int i = 0; i < 1000000; i++); // §±§â§Ú§Þ§Ö§â§ß§Ñ§ñ §Ù§Ñ§Õ§Ö§â§Ø§Ü§Ñ 1 §ã§Ö§Ü§å§ß§Õ§Ñ
    init_uart2();
    Delay_Ms(1000);

}

bool Adafruit_Fingerprint_verifyPassword(Adafruit_Fingerprint *fp) {
    return Adafruit_Fingerprint_checkPassword(fp) == FINGERPRINT_OK;
}


/*
 * GET_CMD_PACKET(FINGERPRINT_VERIFYPASSWORD,
 *             (uint8_t)(fp->thePassword >> 24),
 *             (uint8_t)(fp->thePassword >> 16),
 *             (uint8_t)(fp->thePassword >> 8),
 *             (uint8_t)(fp->thePassword & 0xFF));
              */


uint8_t Adafruit_Fingerprint_checkPassword(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  (fp->thePassword >> 24),
                        (fp->thePassword >> 16),
                        (fp->thePassword >> 8),
                        (fp->thePassword & 0xFF)
                        };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;


    if (packet.data[0] == FINGERPRINT_OK)
        return FINGERPRINT_OK;
    else
        return FINGERPRINT_PACKETRECIEVEERR;
}

//    GET_CMD_PACKET(FINGERPRINT_READSYSPARAM);
uint8_t Adafruit_Fingerprint_getParameters(Adafruit_Fingerprint *fp) {
    uint8_t data[] = {  FINGERPRINT_READSYSPARAM };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;



    fp->status_reg = ((uint16_t)packet.data[1] << 8) | packet.data[2];
    fp->system_id = ((uint16_t)packet.data[3] << 8) | packet.data[4];
    fp->capacity = ((uint16_t)packet.data[5] << 8) | packet.data[6];
    fp->security_level = ((uint16_t)packet.data[7] << 8) | packet.data[8];
    fp->device_addr = ((uint32_t)packet.data[9] << 24) |
                     ((uint32_t)packet.data[10] << 16) |
                     ((uint32_t)packet.data[11] << 8) |
                     (uint32_t)packet.data[12];
    fp->packet_len = ((uint16_t)packet.data[13] << 8) | packet.data[14];

    // §±§â§Ö§à§Ò§â§Ñ§Ù§à§Ó§Ñ§ß§Ú§Ö §â§Ñ§Ù§Þ§Ö§â§Ñ §á§Ñ§Ü§Ö§ä§Ñ
    if (fp->packet_len == 0) {
        fp->packet_len = 32;
    } else if (fp->packet_len == 1) {
        fp->packet_len = 64;
    } else if (fp->packet_len == 2) {
        fp->packet_len = 128;
    } else if (fp->packet_len == 3) {
        fp->packet_len = 256;
    }

    fp->baud_rate = (((uint16_t)packet.data[15] << 8) | packet.data[16]) * 9600;

    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_GETIMAGE);
uint8_t Adafruit_Fingerprint_getImage(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_GETIMAGE };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];

}

//SEND_CMD_PACKET(FINGERPRINT_IMAGE2TZ, slot);
uint8_t Adafruit_Fingerprint_image2Tz(Adafruit_Fingerprint *fp, uint8_t slot) {


    uint8_t data[] = {  FINGERPRINT_IMAGE2TZ, slot };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_REGMODEL);
uint8_t Adafruit_Fingerprint_createModel(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_REGMODEL };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_STORE, 0x01, (uint8_t)(location >> 8),
//               (uint8_t)(location & 0xFF));
uint8_t Adafruit_Fingerprint_storeModel(Adafruit_Fingerprint *fp, uint16_t location) {

    uint8_t data[] = {  FINGERPRINT_STORE, 0x01, (uint8_t)(location >> 8),
            (uint8_t)(location & 0xFF) };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_LOAD, 0x01, (uint8_t)(location >> 8),
//               (uint8_t)(location & 0xFF));
uint8_t Adafruit_Fingerprint_loadModel(Adafruit_Fingerprint *fp, uint16_t location) {

    uint8_t data[] = {  FINGERPRINT_LOAD, 0x01, ((uint8_t)(location >> 8)),
            ((uint8_t)(location & 0xFF)) };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_UPLOAD, 0x01);
uint8_t Adafruit_Fingerprint_getModel(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_UPLOAD, 0x01 };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_DELETE, (uint8_t)(location >> 8),
//               (uint8_t)(location & 0xFF), 0x00, 0x01);
uint8_t Adafruit_Fingerprint_deleteModel(Adafruit_Fingerprint *fp, uint16_t location) {

    uint8_t data[] = {  FINGERPRINT_DELETE, (uint8_t)(location >> 8),
                           (uint8_t)(location & 0xFF), 0x00, 0x01 };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_EMPTY);
uint8_t Adafruit_Fingerprint_emptyDatabase(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_EMPTY };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//    GET_CMD_PACKET(FINGERPRINT_HISPEEDSEARCH, 0x01, 0x00, 0x00, 0x00, 0xA3);
uint8_t Adafruit_Fingerprint_fingerFastSearch(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_HISPEEDSEARCH, 0x01, 0x00, 0x00, 0x00, 0xA3 };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;

    fp->fingerID = 0xFFFF;
    fp->confidence = 0xFFFF;

    fp->fingerID = packet.data[1];
    fp->fingerID <<= 8;
    fp->fingerID |= packet.data[2];

    fp->confidence = packet.data[3];
    fp->confidence <<= 8;
    fp->confidence |= packet.data[4];

    return packet.data[0];
}

uint8_t Adafruit_Fingerprint_LEDcontrol(Adafruit_Fingerprint *fp, bool on) {
    if (on) {
        //SEND_CMD_PACKET(FINGERPRINT_LEDON);

        uint8_t data[] = {  FINGERPRINT_LEDON };
        Adafruit_Fingerprint_Packet packet = {
            .start_code = FINGERPRINT_STARTCODE,
            .type = FINGERPRINT_COMMANDPACKET,
            .length = sizeof(data),
            .address = {0xFF, 0xFF, 0xFF, 0xFF}
        };
        memcpy(packet.data, data, sizeof(data));
        Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
        if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
            return FINGERPRINT_PACKETRECIEVEERR;
        if (packet.type != FINGERPRINT_ACKPACKET)
            return FINGERPRINT_PACKETRECIEVEERR;
        return packet.data[0];

    } else {
        //SEND_CMD_PACKET(FINGERPRINT_LEDOFF);

        uint8_t data[] = {  FINGERPRINT_LEDOFF };
        Adafruit_Fingerprint_Packet packet = {
            .start_code = FINGERPRINT_STARTCODE,
            .type = FINGERPRINT_COMMANDPACKET,
            .length = sizeof(data),
            .address = {0xFF, 0xFF, 0xFF, 0xFF}
        };
        memcpy(packet.data, data, sizeof(data));
        Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
        if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
            return FINGERPRINT_PACKETRECIEVEERR;
        if (packet.type != FINGERPRINT_ACKPACKET)
            return FINGERPRINT_PACKETRECIEVEERR;
        return packet.data[0];

    }
}

//SEND_CMD_PACKET(FINGERPRINT_AURALEDCONFIG, control, speed, coloridx, count);
uint8_t Adafruit_Fingerprint_LEDcontrol_ex(Adafruit_Fingerprint *fp, uint8_t control,
                                         uint8_t speed, uint8_t coloridx, uint8_t count) {

    uint8_t data[] = {  FINGERPRINT_AURALEDCONFIG, control, speed, coloridx, count };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];

}

//GET_CMD_PACKET(FINGERPRINT_SEARCH, slot, 0x00, 0x00,
//              (uint8_t)(fp->capacity >> 8), (uint8_t)(fp->capacity & 0xFF));
uint8_t Adafruit_Fingerprint_fingerSearch(Adafruit_Fingerprint *fp, uint8_t slot) {

    uint8_t data[] = {  FINGERPRINT_SEARCH, slot, 0x00, 0x00,
            (uint8_t)(fp->capacity >> 8), (uint8_t)(fp->capacity & 0xFF) };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;


    fp->fingerID = 0xFFFF;
    fp->confidence = 0xFFFF;

    fp->fingerID = packet.data[1];
    fp->fingerID <<= 8;
    fp->fingerID |= packet.data[2];

    fp->confidence = packet.data[3];
    fp->confidence <<= 8;
    fp->confidence |= packet.data[4];

    return packet.data[0];
}

//GET_CMD_PACKET(FINGERPRINT_TEMPLATECOUNT);
uint8_t Adafruit_Fingerprint_getTemplateCount(Adafruit_Fingerprint *fp) {

    uint8_t data[] = {  FINGERPRINT_TEMPLATECOUNT };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;

    fp->templateCount = packet.data[1];
    fp->templateCount <<= 8;
    fp->templateCount |= packet.data[2];

    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_SETPASSWORD,
//               (uint8_t)(password >> 24),
//               (uint8_t)(password >> 16),
//               (uint8_t)(password >> 8),
//               (uint8_t)password & 0xFF);
uint8_t Adafruit_Fingerprint_setPassword(Adafruit_Fingerprint *fp, uint32_t password) {

    uint8_t data[] = {  FINGERPRINT_SETPASSWORD,
            (uint8_t)(password >> 24),
            (uint8_t)(password >> 16),
            (uint8_t)(password >> 8),
            (uint8_t)password & 0xFF };
    Adafruit_Fingerprint_Packet packet = {
        .start_code = FINGERPRINT_STARTCODE,
        .type = FINGERPRINT_COMMANDPACKET,
        .length = sizeof(data),
        .address = {0xFF, 0xFF, 0xFF, 0xFF}
    };
    memcpy(packet.data, data, sizeof(data));
    Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
    if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
        return FINGERPRINT_PACKETRECIEVEERR;
    if (packet.type != FINGERPRINT_ACKPACKET)
        return FINGERPRINT_PACKETRECIEVEERR;
    return packet.data[0];
}

//SEND_CMD_PACKET(FINGERPRINT_WRITE_REG, regAdd, value);
uint8_t Adafruit_Fingerprint_writeRegister(Adafruit_Fingerprint *fp, uint8_t regAdd, uint8_t value) {

  uint8_t data[] = {  FINGERPRINT_WRITE_REG, regAdd, value };
  Adafruit_Fingerprint_Packet packet = {
      .start_code = FINGERPRINT_STARTCODE,
      .type = FINGERPRINT_COMMANDPACKET,
      .length = sizeof(data),
      .address = {0xFF, 0xFF, 0xFF, 0xFF}
  };
  memcpy(packet.data, data, sizeof(data));
  Adafruit_Fingerprint_writeStructuredPacket(fp, &packet);
  if (Adafruit_Fingerprint_getStructuredPacket(fp, &packet, DEFAULTTIMEOUT) != FINGERPRINT_OK)
      return FINGERPRINT_PACKETRECIEVEERR;
  if (packet.type != FINGERPRINT_ACKPACKET)
      return FINGERPRINT_PACKETRECIEVEERR;
  return packet.data[0];

}

/**************************************************************************/
/*!
    @brief   Change UART baudrate
    @param   baudrate 8-bit Uart baudrate
    @returns <code>FINGERPRINT_OK</code> on success
    @returns <code>FINGERPRINT_PACKETRECIEVEERR</code> on communication error
*/
/**************************************************************************/
uint8_t Adafruit_Fingerprint_setBaudRate(Adafruit_Fingerprint *fp, uint8_t baudrate) {

  return (writeRegister(FINGERPRINT_BAUD_REG_ADDR, baudrate));
}

/**************************************************************************/
/*!
    @brief   Change security level
    @param   level 8-bit security level
    @returns <code>FINGERPRINT_OK</code> on success
    @returns <code>FINGERPRINT_PACKETRECIEVEERR</code> on communication error
*/
/**************************************************************************/
uint8_t Adafruit_Fingerprint_setSecurityLevel(Adafruit_Fingerprint *fp, uint8_t level) {

  return (writeRegister(FINGERPRINT_SECURITY_REG_ADDR, level));
}

/**************************************************************************/
/*!
    @brief   Change packet size
    @param   size 8-bit packet size
    @returns <code>FINGERPRINT_OK</code> on success
    @returns <code>FINGERPRINT_PACKETRECIEVEERR</code> on communication error
*/
/**************************************************************************/
uint8_t Adafruit_Fingerprint_setPacketSize(Adafruit_Fingerprint *fp, uint8_t size) {

  return (writeRegister(FINGERPRINT_PACKET_REG_ADDR, size));
}


void Adafruit_Fingerprint_writeStructuredPacket(Adafruit_Fingerprint *fp,
                                              const Adafruit_Fingerprint_Packet *p) {
    serial_write(fp, (uint8_t)(p->start_code >> 8));
    serial_write(fp, (uint8_t)(p->start_code & 0xFF));
    serial_write(fp, p->address[0]);
    serial_write(fp, p->address[1]);
    serial_write(fp, p->address[2]);
    serial_write(fp, p->address[3]);
    serial_write(fp, p->type);

    uint16_t wire_length = p->length + 2;
    serial_write(fp, (uint8_t)(wire_length >> 8));
    serial_write(fp, (uint8_t)(wire_length & 0xFF));

    uint16_t sum = ((wire_length) >> 8) + ((wire_length)&0xFF) + p->type;
    for (uint8_t i = 0; i < p->length; i++) {
        serial_write(fp, p->data[i]);
        sum += p->data[i];
    }

    serial_write(fp, (uint8_t)(sum >> 8));
    serial_write(fp, (uint8_t)(sum & 0xFF));
}

uint8_t Adafruit_Fingerprint_getStructuredPacket(Adafruit_Fingerprint *fp,
                                               Adafruit_Fingerprint_Packet *p,
                                               uint16_t timeout) {
    uint8_t byte;
    uint16_t idx = 0, timer = 0;

    while (true) {
        while (! serial_available( fp )) {
            // §±§â§à§ã§ä§Ñ§ñ §Ù§Ñ§Õ§Ö§â§Ø§Ü§Ñ
            //for (volatile int i = 0; i < 1000; i++);
            Delay_Ms(1);
            timer++;
            if (timer >= timeout) {
                return FINGERPRINT_TIMEOUT;
            }
        }
        byte = serial_read(fp);

        switch (idx) {
            case 0:
                if (byte != (FINGERPRINT_STARTCODE >> 8))
                    continue;
                p->start_code = (uint16_t)byte << 8;
                break;
            case 1:
                p->start_code |= byte;
                if (p->start_code != FINGERPRINT_STARTCODE)
                    return FINGERPRINT_BADPACKET;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                p->address[idx - 2] = byte;
                break;
            case 6:
                p->type = byte;
                break;
            case 7:
                p->length = (uint16_t)byte << 8;
                break;
            case 8:
                p->length |= byte;
                break;
            default:
                p->data[idx - 9] = byte;
                if ((idx - 8) == p->length) {
                    return FINGERPRINT_OK;
                }
                break;
        }
        idx++;
        if ((idx + 9) >= sizeof(p->data)) {
          return FINGERPRINT_BADPACKET;
        }
    }
    return FINGERPRINT_BADPACKET;
}
