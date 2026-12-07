#ifndef UART_H
#define UART_H 

#include <stdbool.h>
#include <stdint.h>
#include "systick.h"

#define UART1_RX  0x10u  // PC4
#define UART1_TX  0x20u  // PC5
#define UART1_PINS (UART1_RX | UART1_TX)

#define UART1_FR_RXFE 0x10u  // receive FIFO empty
#define UART1_FR_TXFF 0x20u  // transmit FIFO full

#define UART1_CTL_UARTEN 0x00000001u
#define UART1_CTL_TXE    0x00000100u
#define UART1_CTL_RXE    0x00000200u

#define UART1_NO_PARITY 		0x70u	 // No parity
#define UART1_EVEN_PARITY  	0x76u  // 8 data bits, even parity, 1 stop bit
#define UART1_ODD_PARITY  	0x72u // 8 data bits, odd parity, 1 stop bit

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