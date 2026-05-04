
#ifndef rcc522_GPIO_H
#define rcc522_GPIO_H

//#include "ch32v20x.h"
#include "ch32x035.h"
#include "gpio.h"

#define GPIO_RC522_NSS  PA4
#define GPIO_RC522_RST  PA0

// §ª§ß§Ú§è§Ú§Ñ§Ý§Ú§Ù§Ñ§è§Ú§ñ PA3 §Ú PA4 §Ü§Ñ§Ü §Ó§í§ç§à§Õ§à§Ó
void GPIO_PA3_PA4_Init(void);

// §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §ã§à§ã§ä§à§ñ§ß§Ú§ñ §á§Ú§ß§Ñ PA3 (0 §Ú§Ý§Ú 1)
void GPIO_PA3_Set(uint8_t state);

// §µ§ã§ä§Ñ§ß§à§Ó§Ü§Ñ §ã§à§ã§ä§à§ñ§ß§Ú§ñ §á§Ú§ß§Ñ PA4 (0 §Ú§Ý§Ú 1)
void GPIO_PA4_Set(uint8_t state);

// §±§Ö§â§Ö§Ü§Ý§ð§é§Ö§ß§Ú§Ö PA3 (§Ö§ã§Ý§Ú §Ò§í§Ý 1 ¡ú §ã§ä§Ñ§ß§Ö§ä 0, §Ú §ß§Ñ§à§Ò§à§â§à§ä)
void GPIO_PA3_Toggle(void);

// §±§Ö§â§Ö§Ü§Ý§ð§é§Ö§ß§Ú§Ö PA4 (§Ö§ã§Ý§Ú §Ò§í§Ý 1 ¡ú §ã§ä§Ñ§ß§Ö§ä 0, §Ú §ß§Ñ§à§Ò§à§â§à§ä)
void GPIO_PA4_Toggle(void);

#endif // GPIO_H
