/*
 * pwm.c
 * PWM generation using TIM1 Channel 1
 * STM32F401RBT6
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "pwm.h"


/*
 * Configures PA8 as TIM1 Channel 1 using AF1.
 * Initializes the timer in PWM mode 1 with
 * an initial duty cycle of zero.
 */
void KM_PWM_Init(uint16_t prescaler, uint16_t auto_reload)
{
    KM_GPIO_Init(PORTA);

    KM_GPIO_Set_AF(PORTA, 8, 1);
    KM_GPIO_Pin_Mode(PORTA, 8, AT);

    /* Enable TIM1 clock */
    RCC_APB2ENR |= (1u << 0);
    (void)RCC_APB2ENR;

    TIM1_CR1 = 0u;
    TIM1_CCER = 0u;

    TIM1_PSC = prescaler;
    TIM1_ARR = auto_reload;

    TIM1_CCR1 = 0u;

    /* PWM mode 1 with preload enabled */
    TIM1_CCMR1 = (6u << 4) | (1u << 3);

    TIM1_EGR = 1u;
    TIM1_SR = 0u;

    /* Enable channel 1 output */
    TIM1_CCER |= (1u << 0);

    /* Enable main output */
    TIM1_BDTR |= (1u << 15);

    /* Start the timer */
    TIM1_CR1 |= (1u << 0);
}


/*
 * Updates the PWM duty cycle based on the
 * percentage passed by the application.
 * Valid range: 0 to 100.
 */
void KM_PWM_Set_Duty(uint8_t percent)
{
    if (percent > 100u)
    {
        return;
    }

    uint32_t period = TIM1_ARR + 1u;

    uint32_t pulse = (period * percent) / 100u;

    /* Handle 100% duty at maximum timer period */
    if (pulse > 0xFFFFu)
    {
        TIM1_CCMR1 = (5u << 4) | (1u << 3);
        return;
    }

    TIM1_CCR1 = pulse;

    TIM1_CCMR1 = (6u << 4) | (1u << 3);
}


/*
 * Forces the PWM output low and stops
 * the timer counter.
 */
void KM_PWM_Stop(void)
{
    TIM1_CCMR1 = (4u << 4) | (1u << 3);

    TIM1_CR1 &= ~1u;

    TIM1_CCR1 = 0u;

    TIM1_EGR = 1u;
    TIM1_SR = 0u;
}
