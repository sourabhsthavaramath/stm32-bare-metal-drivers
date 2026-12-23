/*
 * main.c
 * LED control using external interrupts
 * Board: Raayan Mini
 */

#include "gpio.h"
#include "exti.h"

#define RED_LED      13
#define GREEN_LED    14


/*
 * Configures PB13 and PB14 as output pins
 * and turns off both LEDs initially.
 */
void LED_Init(void)
{
    KM_GPIO_Init(PORTB);

    KM_GPIO_Write_Pin(PORTB, RED_LED, 1);
    KM_GPIO_Write_Pin(PORTB, GREEN_LED, 1);

    KM_GPIO_Pin_Mode(PORTB, RED_LED, OUT);
    KM_GPIO_Pin_Mode(PORTB, GREEN_LED, OUT);
}


/*
 * Turns on the red LED when the UP switch
 * is pressed and the green LED when the
 * DOWN switch is pressed.
 */
void Switch_Operation(void)
{
    if (up_flag == 1)
    {
        up_flag = 0;

        KM_GPIO_Write_Pin(PORTB, RED_LED, 0);
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 1);
    }

    if (dw_flag == 1)
    {
        dw_flag = 0;

        KM_GPIO_Write_Pin(PORTB, RED_LED, 1);
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 0);
    }
}


/*
 * Initializes the LEDs and external interrupts.
 * Checks the flags updated by the interrupt handler.
 */
int main(void)
{
    LED_Init();

    KM_Switches_Init_IT();

    while (1)
    {
        Switch_Operation();
    }
}
