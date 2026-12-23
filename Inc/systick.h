/*
 * systick.h
 * SysTick delay functions for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_SYSTICK_H
#define KM_SYSTICK_H

#include <stdint.h>

/* Default system clock: 16 MHz */
#ifndef SYSTICK_CLOCK_HZ
#define SYSTICK_CLOCK_HZ    16000000UL
#endif

/* SysTick initialization */
void KM_Systick_Init(void);

/* Polling-based delays */
void KM_Mdelay(int ms);
void KM_Udelay(int us);

/* Interrupt-based millisecond delay */
void KM_Mdelay_IT(int ms);

/* SysTick interrupt handler */
void SysTick_Handler(void);

#endif /* KM_SYSTICK_H */
