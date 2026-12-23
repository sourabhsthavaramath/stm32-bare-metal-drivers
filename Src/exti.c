/*
 * exti.c
 * External interrupt handling using PC8 and PC9
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "exti.h"

#define SWITCH_MASK ((1u << UP_SW) | (1u << DN_SW))

volatile uint8_t up_flag = 0;
volatile uint8_t dw_flag = 0;


/*
 * Configures PC8 and PC9 as inputs with pull-up.
 * Enables falling-edge interrupts for both switches.
 */
void KM_Switches_Init_IT(void)
{
    EXTI_IMR &= ~SWITCH_MASK;

    KM_GPIO_Init(PORTC);

    KM_GPIO_Pin_Mode(PORTC, UP_SW, IN);
    KM_GPIO_Pin_Mode(PORTC, DN_SW, IN);

    /* Enable SYSCFG clock */
    RCC_APB2ENR |= (1u << 14);
    (void)RCC_APB2ENR;

    /* Map EXTI8 and EXTI9 to GPIOC */
    SYSCFG_EXTICR3 &= ~0xFFu;
    SYSCFG_EXTICR3 |= 0x22u;

    /* Configure falling-edge trigger */
    EXTI_RTSR &= ~SWITCH_MASK;
    EXTI_FTSR |= SWITCH_MASK;

    /* Clear pending interrupts before enabling */
    EXTI_PR = SWITCH_MASK;

    EXTI_IMR |= SWITCH_MASK;

    /* Enable EXTI9_5 interrupt in NVIC */
    NVIC_ISER0 = (1u << 23);
}


/*
 * Handles interrupts from the UP and DOWN switches.
 * Sets the corresponding flag for the main application.
 */
void EXTI9_5_IRQHandler(void)
{
    uint32_t pending = EXTI_PR & SWITCH_MASK;

    EXTI_PR = pending;

    if (pending & (1u << UP_SW))
    {
        up_flag = 1;
    }

    if (pending & (1u << DN_SW))
    {
        dw_flag = 1;
    }
}
