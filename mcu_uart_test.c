#include "mcu_uart_test.h"

#ifdef MCU_UART_TEST

#include "uart.h"
#include "led.h"

#define MAX_TEST_LINE_LENGTH 256u

void MCU_UART_Test_Run(void)
{
	char line[MAX_TEST_LINE_LENGTH];
	uint32_t lineLength = 0u;
	bool lineTooLong = false;
	bool skipNextLF = false;
	uint8_t received;

	LED_SetColor(LED_WHITE);
	UART0_sendString("\r\nMCU-only UART0 test ready.\r\n");
	UART0_sendString("Type a line and press Enter; the MCU will return it.\r\n");

	while (1)
	{
		if (!UART0_tryReceiveByte(&received))
		{
			continue;
		}

		if (skipNextLF)
		{
			skipNextLF = false;
			if (received == '\n')
			{
				continue;
			}
		}

		if ((received == '\r') || (received == '\n'))
		{
			if (received == '\r')
			{
				skipNextLF = true;
			}

			if (lineTooLong)
			{
				LED_SetColor(LED_RED);
				UART0_sendString("\r\nFAIL: line exceeds 256 characters.\r\n");
			}
			else
			{
				LED_SetColor(LED_GREEN);
				UART0_sendString("\r\nMCU UART0 PASS: ");
				UART0_sendBuffer((const uint8_t *)line, lineLength);
				UART0_sendString("\r\n");
			}

			lineLength = 0u;
			lineTooLong = false;
			LED_SetColor(LED_WHITE);
			UART0_sendString("Type another line and press Enter.\r\n");
		}
		else if (!lineTooLong)
		{
			if (lineLength < MAX_TEST_LINE_LENGTH)
			{
				line[lineLength++] = (char)received;
			}
			else
			{
				lineTooLong = true;
			}
		}
	}
}

#endif
