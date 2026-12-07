#ifndef LED_H
#define LED_H

#include <stdint.h>
//PF1 red, PF2 blue, PF3 green
#define LED_RED    0x02u  // PF1
#define LED_BLUE   0x04u  // PF2
#define LED_GREEN  0x08u  // PF3
#define LED_WHITE  (LED_RED | LED_BLUE | LED_GREEN)

void LED_Init(void);
void LED_SetColor(uint8_t color);

#endif