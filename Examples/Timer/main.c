/*
 * main.c
 * LED blinking using TIM2
 * Board: Raayan Mini
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "timer.h"

#define RED_LED    13


/*
 * Configures PB13 as an output pin
 * and turns off the red LED initially.
 */
void LED_Init(void)
{
    KM_GPIO_Init(PORTB);

    KM_GPIO_Write_Pin(PORTB, RED_LED, 1);

    KM_GPIO_Pin_Mode(PORTB, RED_LED, OUT);
}


/*
 * Configures TIM2 for a 1-second overflow
 * assuming a timer input clock of 16 MHz.
 * Toggles the LED on every overflow.
 */
int main(void)
{
    LED_Init();

    KM_TIM2_Init(15999, 999);

    KM_TIM2_Start();

    while (1)
    {
        /* Check the update interrupt flag */
        if (TIM2_SR & (1u << 0))
        {
            TIM2_SR = 0u;

            KM_GPIO_Toggle(PORTB, RED_LED);
        }
    }
}
