#ifndef systick
#define systick

#include <stdint.h>

#define NVIC_ST_CTRL_R       (*((volatile uint32_t *)0xE000E010U))
#define NVIC_ST_RELOAD_R     (*((volatile uint32_t *)0xE000E014U))
#define NVIC_ST_CURRENT_R    (*((volatile uint32_t *)0xE000E018U))

#define NVIC_SYS_PRI3_R 		 (*((volatile uint32_t *)0xE000ED20U))
	

#define half_sec 8000000-1U

		/**
     * @brief initializes everything systick with priority
     * 
     * @param void into oblivion
     *  
     */
void systick_init(void);

		/**
     * @brief partitions the timer so that it waits 0.25 seconds per summon
     * 
     * @param void blah blah place name 6767
     *  
     */
void systick_half_sec(void);

		/**
     * @brief repeats systick_quart so that it can be modular to the timing needed
     * 
     * @param repeat determines how many times the partition needs to be repeated.
     *  
     */
void systick_wait(uint32_t repeat);



#endif