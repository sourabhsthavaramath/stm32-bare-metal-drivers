/*
 * timer.c
 * General-purpose timer configuration using TIM2
 */

#include "stm32f401rbt6.h"
#include "timer.h"


/*
 * Initializes TIM2 in up-counting mode.
 * The prescaler and auto-reload values determine
 * the timer overflow period.
 */
void KM_TIM2_Init(uint16_t prescaler, uint32_t auto_reload)
{
    /* Enable TIM2 clock on APB1 */
    RCC_APB1ENR |= (1u << 0);
    (void)RCC_APB1ENR;

    TIM2_CR1 = 0u;
    TIM2_DIER = 0u;

    /* Configure prescaler and auto-reload */
    TIM2_PSC = prescaler;
    TIM2_ARR = auto_reload;

    TIM2_CNT = 0u;

    /* Load the prescaler value immediately */
    TIM2_EGR = (1u << 0);

    /* Clear pending flags */
    TIM2_SR = 0u;
}


/*
 * Starts TIM2 by setting the counter enable bit.
 */
void KM_TIM2_Start(void)
{
    TIM2_CR1 |= (1u << 0);
}


/*
 * Stops TIM2 without clearing the current count.
 */
void KM_TIM2_Stop(void)
{
    TIM2_CR1 &= ~(1u << 0);
}
