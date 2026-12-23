/*
 * timer.h
 * General-purpose timer driver for STM32F401RBT6
 */

#ifndef KM_TIMER_H
#define KM_TIMER_H

#include <stdint.h>

/* TIM2 configuration */

void KM_TIM2_Init(uint16_t prescaler,
                  uint32_t auto_reload);

/* Start and stop the timer */

void KM_TIM2_Start(void);

void KM_TIM2_Stop(void);

#endif /* KM_TIMER_H */
