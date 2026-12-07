#ifndef UART_H
#define UART_H 

#include <stdbool.h>
#include <stdint.h>
#include "systick.h"

#define UART0_RX  0x01u  // PA0
#define UART0_TX  0x02u  // PA1
#define UART0_PINS (UART0_RX | UART0_TX)

#define UART0_FR_RXFE 0x10u  // receive FIFO empty
#define UART0_FR_TXFF 0x20u  // transmit FIFO full

#define UART0_CTL_UARTEN 0x00000001u
#define UART0_CTL_TXE    0x00000100u
#define UART0_CTL_RXE    0x00000200u

#define UART0_NO_PARITY 		0x70u	 // No parity
#define UART0_EVEN_PARITY  	0x76u  // 8 data bits, even parity, 1 stop bit
#define UART0_ODD_PARITY  	0x72u // 8 data bits, odd parity, 1 stop bit

//initialize uart with clock and baud
bool UART_Init(uint32_t systemClockHz, uint32_t baudRate);
//sends a byte (8bits)
void sendByte(uint8_t data);
//send sequence of bytes
void sendBuffer(const uint8_t *data, uint32_t length);
//send string
void sendString(const char *text);
//recieve functions
uint8_t receiveByte(void);
bool tryReceiveByte(uint8_t *data);

#endif 