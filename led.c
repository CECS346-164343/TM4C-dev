#include "led.h"
#include "tm4c123gh6pm.h"

#define LED_RGB (LED_RED | LED_BLUE | LED_GREEN)

void LED_Init(void)
{
	SYSCTL_RCGCGPIO_R |= 0x20u;
	while ((SYSCTL_PRGPIO_R & 0x20u) == 0u) {}
	GPIO_PORTF_AFSEL_R &= ~LED_RGB;
	GPIO_PORTF_AMSEL_R &= ~LED_RGB;
	GPIO_PORTF_PCTL_R &= ~0x0000FFF0u;
	GPIO_PORTF_DIR_R |= LED_RGB;
	GPIO_PORTF_DEN_R |= LED_RGB;
	GPIO_PORTF_DATA_R &= ~LED_RGB;
}

void LED_SetColor(uint8_t color)
{
	GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~LED_RGB) | (color & LED_RGB);
}