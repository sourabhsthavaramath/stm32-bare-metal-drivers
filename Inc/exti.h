/*
 * exti.h
 * External interrupt configuration for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_EXTI_H
#define KM_EXTI_H

#include <stdint.h>

/* Push button connections - GPIOC */

#define UP_SW    8
#define DN_SW    9

/* Configure falling-edge interrupts for PC8 and PC9 */

void KM_Switches_Init_IT(void);

/* Shared interrupt handler for EXTI lines 5 to 9 */

void EXTI9_5_IRQHandler(void);

#endif /* KM_EXTI_H */
