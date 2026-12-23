/*
 * main.c
 * SPI1 loopback communication
 * Board: Raayan Mini
 *
 * Connect PA7 (MOSI) to PA6 (MISO).
 */

#include "gpio.h"
#include "spi.h"
#include "systick.h"

#define RED_LED      13
#define GREEN_LED    14

unsigned char tx_data = 'A';
volatile unsigned char rx_data;

volatile unsigned int count = 0;


/*
 * Configures PB13 and PB14 as output pins
 * to indicate the SPI transfer status.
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
 * Compares the transmitted and received data.
 * Increments the count for every successful transfer.
 */
void Check_Data(void)
{
    if (tx_data == rx_data)
    {
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 0);
        KM_GPIO_Write_Pin(PORTB, RED_LED, 1);

        count++;
    }
    else
    {
        KM_GPIO_Write_Pin(PORTB, GREEN_LED, 1);
        KM_GPIO_Write_Pin(PORTB, RED_LED, 0);
    }
}


/*
 * Initializes SPI1 in master mode and performs
 * continuous loopback communication.
 */
int main(void)
{
    KM_Systick_Init();

    LED_Init();

    MUX_Init();

    SPI1_Init();

    while (1)
    {
        SPI1_OutChar(tx_data);

        rx_data = SPI1_InChar_Block();

        Check_Data();

        KM_Mdelay(500);
    }
}
