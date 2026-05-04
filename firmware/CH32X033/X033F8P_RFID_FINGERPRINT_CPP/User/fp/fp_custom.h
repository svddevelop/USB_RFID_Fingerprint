#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __code
#define __code const __attribute__((section(".rodata")))
#endif

#include "Adafruit_Fingerprint.h"

void FPMessage(const int a_msg_id, const char *a_msg);
void ep_enroll_loop() ;
uint8_t getFingerprintEnroll();
uint8_t getFingerprintID();
int getFingerprintIDez(uint16_t *a_fp_confidence);
uint8_t deleteFingerprint(uint8_t id);

#ifdef __cplusplus
};
#endif
