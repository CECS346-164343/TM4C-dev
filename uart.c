#include "uart.h"
#include "tm4c123gh6pm.h"

bool UART_Init(uint32_t systemClockHz, uint32_t baudRate)
{
	uint64_t divisor;
	uint32_t integerDivisor;
	if ((systemClockHz == 0u) || (baudRate == 0u))
	{
		return false;
	}
	// Baud divisor calculator
	divisor = (((uint64_t)systemClockHz * 4u) + (baudRate / 2u)) / baudRate;
	integerDivisor = (uint32_t)(divisor / 64u);
	if ((integerDivisor == 0u) || (integerDivisor > 0xFFFFu))
	{
		return false;
	}
	// Enable clocks for UART0 and GPIOA
	SYSCTL_RCGCUART_R |= 0x01u;
	SYSCTL_RCGCGPIO_R |= 0x01u;
	// wait
	while ((SYSCTL_PRUART_R & 0x01u) == 0u) {}
	while ((SYSCTL_PRGPIO_R & 0x01u) == 0u) {}
	// assign PA0 and PA1 to uart
	GPIO_PORTA_AFSEL_R |= UART0_PINS;
	GPIO_PORTA_DEN_R   |= UART0_PINS;
	GPIO_PORTA_AMSEL_R &= ~UART0_PINS;
	GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & ~0x000000FFu) | 0x00000011u;
	GPIO_PORTA_DIR_R = (GPIO_PORTA_DIR_R & ~UART0_RX) | UART0_TX;
	//uart config
	UART0_CTL_R = 0u;
	UART0_IBRD_R = integerDivisor;
	UART0_FBRD_R = (uint32_t)(divisor % 64u);
	UART0_CC_R = 0u;  
	UART0_LCRH_R = UART0_NO_PARITY;
	// Enable uart transmit and receiver
	UART0_CTL_R = UART0_CTL_UARTEN | UART0_CTL_TXE | UART0_CTL_RXE;
	return true;
}

void sendByte(uint8_t data)
{
	while ((UART0_FR_R & UART0_FR_TXFF) != 0u) {}
	UART0_DR_R = data;
}

void sendBuffer(const uint8_t *data, uint32_t length)
{
	uint32_t i;
	if (data == 0)
	{
			return;
	}
	for (i = 0u; i < length; i++)
	{
			sendByte(data[i]);
	}
}

void sendString(const char *text)
{
	if (text == 0)
	{
			return;
	}
	while (*text != '\0')
	{
			sendByte((uint8_t)*text);
			text++;
	}
}

uint8_t receiveByte(void)
{
	while ((UART0_FR_R & UART0_FR_RXFE) != 0u) {}
	return (uint8_t)(UART0_DR_R & 0xFFu);
}

bool tryReceiveByte(uint8_t *data)
{
	if (data == 0)
	{
			return false;
	}
	if ((UART0_FR_R & UART0_FR_RXFE) != 0u)
	{
			return false;
	}
	*data = (uint8_t)(UART0_DR_R & 0xFFu);
	return true;
}