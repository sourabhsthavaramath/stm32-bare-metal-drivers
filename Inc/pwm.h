/*
 * pwm.h
 * PWM generation using TIM1 Channel 1
 */

#ifndef KM_PWM_H
#define KM_PWM_H

#include <stdint.h>

/* Configure PWM frequency */

void KM_PWM_Init(uint16_t prescaler,
                 uint16_t auto_reload);

/* Set duty cycle from 0 to 100% */

void KM_PWM_Set_Duty(uint8_t percent);

/* Stop PWM output */

void KM_PWM_Stop(void);

#endif /* KM_PWM_H */
