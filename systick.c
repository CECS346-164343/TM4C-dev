#include "systick.h"

void systick_init(void){
	NVIC_ST_CTRL_R = 0U;
	NVIC_SYS_PRI3_R = (NVIC_SYS_PRI3_R & 0x00FFFFFFU) | 0x60000000U;
	NVIC_ST_RELOAD_R = half_sec;
	NVIC_ST_CURRENT_R = 0U;
}
	
void systick_half_sec(void){
	NVIC_ST_RELOAD_R = half_sec;
  NVIC_ST_CURRENT_R = 0U;
  NVIC_ST_CTRL_R = 0x07U; //counter, interrupt, clk
  while ((NVIC_ST_CTRL_R & 0x10000U) == 0U) {}
  NVIC_ST_CTRL_R = 0U;
}

void systick_wait(uint32_t repeat){
	uint16_t i;
	for (i = 0U; i < repeat; i++){
		systick_half_sec();
	}
}