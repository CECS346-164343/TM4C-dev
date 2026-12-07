#ifndef LED_H
#define LED_H

#include <stdint.h>

/* TM4C123 LaunchPad RGB LED: PF1 red, PF2 blue, PF3 green. */
#define LED_RED    0x02u
#define LED_BLUE   0x04u
#define LED_GREEN  0x08u
#define LED_WHITE  (LED_RED | LED_BLUE | LED_GREEN)
#define LED_RGB_MASK (LED_RED | LED_BLUE | LED_GREEN)

void LED_Init(void);
void LED_SetColor(uint8_t color);
void LED_Off(void);

#endif
