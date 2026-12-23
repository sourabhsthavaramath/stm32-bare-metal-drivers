/**
 * @file    main.c
 * @author  Sourabh B Sthavaramath
 * @brief   GPIO input and output demonstration.
 * @details Controls an LED using a push button through
 *          register-level GPIO driver functions.
 *
 * Microcontroller : STM32F401RBT6
 * Board           : Raayan Mini
 * Language        : Embedded C
 *
 * Hardware Connections:
 * --------------------------------------------------------
 * Peripheral       GPIO Pin       Configuration
 * --------------------------------------------------------
 * RED LED          PB13           Output (Active LOW)
 * Push Button      PC8            Input with Pull-up
 * --------------------------------------------------------
 */

#include "gpio.h"

/*==========================================================
 *                   PIN DEFINITIONS
 *==========================================================*/

#define RED_LED_PIN      13
#define BUTTON_PIN        8

/*==========================================================
 *                   MAIN APPLICATION
 *==========================================================*/

int main(void)
{
    int button_state;

    /* Enable GPIO peripheral clocks */
    KM_GPIO_Init(PORTB);
    KM_GPIO_Init(PORTC);

    /* Set initial LED state to OFF */
    KM_GPIO_Write_Pin(PORTB, RED_LED_PIN, 1);

    /* Configure RED LED as output */
    KM_GPIO_Pin_Mode(PORTB, RED_LED_PIN, OUT);

    /* Configure push button as input with pull-up */
    KM_GPIO_Pin_Mode(PORTC, BUTTON_PIN, IN);

    /*======================================================
     *                 INFINITE SUPERLOOP
     *======================================================*/

    while (1)
    {
        /* Read the current push button state */
        button_state = KM_GPIO_Read_Pin(PORTC, BUTTON_PIN);

        if (button_state == 0)
        {
            /* Button pressed: Turn ON RED LED */
            KM_GPIO_Write_Pin(PORTB, RED_LED_PIN, 0);
        }
        else
        {
            /* Button released: Turn OFF RED LED */
            KM_GPIO_Write_Pin(PORTB, RED_LED_PIN, 1);
        }
    }
}

/*====================== END OF FILE ======================*/
