#pragma once

// https://github.com/offpic/FINGERPRINT-AS608-STM32-LCD-4-BIT-STM32F407/blob/main/FINGERPRINT%20AS608%20STM32%20LCD%204%20BIT%20STM32F407.rar

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "ch32v20x_gpio.h"
//
//  https://forum.arduino.cc/t/fingerprint-sensor-as608-with-uno/1118222
//

#include "ch32v20x_rcc.h"
#include "ch32v20x.h"

 #define FP_OK              0x00
 #define FP_ERROR           0xFE
 #define FP_NOFINGER        0x02
 #define FP_FINGER_NOTMATCH 0x0A
 #define FP_FINGER_NOTMATCH 0x0A
 #define FP_FINGER_NOTFOUND 0x09





extern uint8_t IDFromFinger;
extern uint8_t CurrentNumberFinger;

uint8_t RegistryNewFinger(uint16_t LocationID);

uint8_t GetNumberOfFinger();

uint8_t DeleteAllFinger();

uint8_t deleteFinger(uint16_t id);

uint8_t CheckFinger();

void as608_init();

//static void MX_GPIO_Init(void);
//static void MX_UART5_Init(void);


