#include "Arduino_wrapper.h"
#include "ch32v20x.h"


void millis_init(void) {
    HAL_InitTick(1000);
}
