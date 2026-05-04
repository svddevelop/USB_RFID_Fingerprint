#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#include "fp/Adafruit_Fingerprint.h"
#include "fp/fp_custom.h"

#ifndef __code
#define __code const __attribute__((section(".rodata")))
#endif

bool ifcmdexec(char *a_buf, int buf_len);


#ifdef __cplusplus
}
#endif
