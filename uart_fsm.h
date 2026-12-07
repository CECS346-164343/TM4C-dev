#ifndef UART_FSM_H
#define UART_FSM_H

#include <stdbool.h>
#include <stdint.h>

bool UART_FSM_Init(uint32_t systemClockHz);
void UART_FSM_Run(void);

#endif