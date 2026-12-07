#include "uart.h"
#include "system_TM4C123.h"
#include "systick.h"

#define clock  		16000000u  // this doesnt work 
#define baudRate 	115200u

static void UART_Test(void)
{
	uint8_t received;

	sendString("UART test: type a char to display\r\n");

	while(1)
	{
		if (tryReceiveByte(&received))
		{
			if (received == '\r')
			{
					sendString("\r\n");
			}
			else if (received != '\n')
			{
					sendByte(received);
			}
		}			
	}
}

int main(void)
{
	const uint8_t message[] = { 'H', 'i', '\r', '\n' };
	systick_init();
	SystemCoreClockUpdate();
	UART_Init(SystemCoreClock, 115200u);
//	UART_Init(clock, baudRate);
  sendString("hello world\r\n");
	sendBuffer(message, sizeof(message));
	while(1)
	{
		sendString("hello world\r\n");
	}
//	UART_Test();
}