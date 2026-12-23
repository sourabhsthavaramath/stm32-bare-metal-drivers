/*
 * main.c
 * USART2 loopback communication
 * Board: Raayan Mini
 *
 * Connect PA2 (TX) to PA3 (RX).
 */

#include "gpio.h"
#include "uart.h"
#include "systick.h"

#define RED_LED        13
#define GREEN_LED      14

#define INTERRUPT_MODE  1

unsigned char tx_data = 'A';
volatile unsigned char rx_data;


/*
 * Configures the LEDs to indicate
 * successful and failed data transfers.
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
 * Compares the transmitted and received bytes.
 * Green indicates a match and red indicates a mismatch.
 */
void Check_Data(void)
{
    if (tx_data == rx_data)
    {
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 0);
        KM_GPIO_Write_Pin(PORTB, RED_LED, 1);
    }
    else
    {
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 1);
        KM_GPIO_Write_Pin(PORTB, RED_LED, 0);
    }
}


/*
 * Transmits a character and reads it back
 * using polling or interrupt-based reception.
 */
int main(void)
{
    LED_Init();

    KM_Systick_Init();

    UART2_Init();

#if INTERRUPT_MODE
    UART2_RX_IT_Init();
#endif

    while (1)
    {
#if INTERRUPT_MODE

        uart2_rx_flag = 0;

        UART2_outchar(tx_data);

        while (uart2_rx_flag == 0)
        {
        }

        rx_data = ch2;

#else

        UART2_outchar(tx_data);

        rx_data = UART2_Inchar();

#endif

        Check_Data();

        KM_Mdelay(500);
    }
}
