#include "uart.h"
#include "led.h"
#include "uart_fsm.h"
#include "system_TM4C123.h"
#include "systick.h"
#ifdef MCU_UART_TEST
#include "mcu_uart_test.h"
#endif

#define baudRate 115200u

int main(void)
{
	SystemCoreClockUpdate();
	LED_Init();
#ifdef MCU_UART_TEST
	if (!UART0_Init(SystemCoreClock, baudRate))
	{
		LED_SetColor(LED_RED);
		while (1) {}
	}
	MCU_UART_Test_Run();
#else
	if (!UART0_Init(SystemCoreClock, baudRate) ||
		!UART_Init(SystemCoreClock, baudRate))
	{
		LED_SetColor(LED_RED);
		while (1) {}
	}

	if (!UART_FSM_Init(SystemCoreClock))
	{
		LED_SetColor(LED_RED);
		while (1) {}
	}

	while (1)
	{
		UART_FSM_Run();
	}
#endif
}