/*
 * exti.h
 * External interrupt configuration
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_EXTI_H
#define KM_EXTI_H

#include <stdint.h>

/* Push button connections - GPIOC */

#define UP_SW    8
#define DN_SW    9

/* Switch interrupt flags */

extern volatile uint8_t up_flag;
extern volatile uint8_t dw_flag;

/* Function declarations */

void KM_Switches_Init_IT(void);

void EXTI9_5_IRQHandler(void);

#endif /* KM_EXTI_H */
