/*
 * main.c
 * LED blinking using SysTick delays
 * Board: Raayan Mini
 */

#include "gpio.h"
#include "systick.h"

#define RED_LED      13
#define GREEN_LED    14


/*
 * Configures PB13 and PB14 as outputs.
 * Both LEDs are active low.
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
 * Blinks the red LED using polling and
 * the green LED using SysTick interrupts.
 */
int main(void)
{
    LED_Init();

    KM_Systick_Init();

    while (1)
    {
        /* Polling-based delay */
        KM_GPIO_Write_Pin(PORTB, RED_LED, 0);
        KM_Mdelay(500);

        KM_GPIO_Write_Pin(PORTB, RED_LED, 1);
        KM_Mdelay(500);

        /* Interrupt-based delay */
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 0);
        KM_Mdelay_IT(500);

        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 1);
        KM_Mdelay_IT(500);
    }
}
