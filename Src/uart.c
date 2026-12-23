/*
 * uart.c
 * USART2 and USART6 communication
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "uart.h"
#include "systick.h"


/*
 * Initializes USART2 with a baud rate of 9600.
 * Configures PA2 as TX and PA3 as RX using AF7.
 */
void UART2_Init(void)
{
    KM_GPIO_Init(PORTA);

    KM_GPIO_Pin_Mode(PORTA, 2, AT);
    KM_GPIO_Pin_Mode(PORTA, 3, AT);

    KM_GPIO_AFRL(PORTA, 2, 7u);
    KM_GPIO_AFRL(PORTA, 3, 7u);

    RCC_APB1ENR |= (1u << 17);
    (void)RCC_APB1ENR;

    USART2_BRR = 0x683u;

    USART2_CR1 |= (1u << 13);
    USART2_CR1 |= (3u << 2);
}


/*
 * Transmits a single character through USART2.
 * Waits until the transmit data register is empty.
 */
void UART2_outchar(unsigned char ch)
{
    while (!(USART2_SR & (1u << 7)))
    {
    }

    USART2_DR = ch;
}


/*
 * Receives a character through USART2.
 * Waits until data is available and returns the received byte.
 */
unsigned char UART2_Inchar(void)
{
    while (!(USART2_SR & (1u << 5)))
    {
    }

    return (unsigned char)(USART2_DR & 0xFFu);
}


/*
 * Transmits a null-terminated string through USART2
 * with a 10 ms delay between characters.
 */
void KM_Write_String_(unsigned char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        UART2_outchar(str[i]);
        KM_Mdelay(10);
    }
}


/*
 * Checks whether USART2 has received any data.
 * Returns the received byte if available, otherwise NO_DATA.
 */
int USART2_InChar_NonBlock(void)
{
    if (USART2_SR & (1u << 5))
    {
        return (int)(USART2_DR & 0xFFu);
    }

    return NO_DATA;
}


/*
 * Enables the USART6 peripheral clock.
 * Configures PC6 as TX and PC7 as RX using AF8.
 */
void UART6_Init(void)
{
    KM_GPIO_Init(PORTC);

    KM_GPIO_Pin_Mode(PORTC, 6, AT);
    KM_GPIO_Pin_Mode(PORTC, 7, AT);

    KM_GPIO_AFRL(PORTC, 6, 8u);
    KM_GPIO_AFRL(PORTC, 7, 8u);

    RCC_APB2ENR |= (1u << 5);
    (void)RCC_APB2ENR;
}


/*
 * Configures USART6 for 115200 baud at a 16 MHz clock.
 * Enables both transmission and reception.
 */
void UART6_Config(void)
{
    USART6_BRR = 0x8Bu;

    USART6_CR1 |= (1u << 13);
    USART6_CR1 |= (3u << 2);
}


/*
 * Transmits a single character through USART6
 * once the transmit data register is empty.
 */
void UART6_OutChar(unsigned char ch)
{
    while (!(USART6_SR & (1u << 7)))
    {
    }

    USART6_DR = ch;
}


/*
 * Waits for incoming data on USART6 and
 * returns the received character.
 */
unsigned char USART6_InChar_Block(void)
{
    while (!(USART6_SR & (1u << 5)))
    {
    }

    return (unsigned char)(USART6_DR & 0xFFu);
}


/*
 * Reads USART6 data without blocking execution.
 * Returns NO_DATA if no character is available.
 */
unsigned char USART6_InChar_NonBlock(void)
{
    if (USART6_SR & (1u << 5))
    {
        return (unsigned char)(USART6_DR & 0xFFu);
    }

    return NO_DATA;
}


/*
 * Transmits a null-terminated string through USART6.
 * Used to send AT commands to the ESP8266 module.
 */
void KM_UART6_Out_String(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        UART6_OutChar((unsigned char)str[i]);
    }
}


/*
 * Enables the receive interrupt for USART2.
 * USART2 uses IRQ number 38 in the NVIC.
 */
void UART2_RX_IT_Init(void)
{
    USART2_CR1 |= (1u << 5);

    NVIC_ISER1 = (1u << 6);
}


/*
 * Called when USART2 receives a byte.
 * Stores the received data and sets the receive flag.
 */
void USART2_IRQHandler(void)
{
    uint32_t status = USART2_SR;

    if (status & (1u << 5))
    {
        ch2 = (unsigned char)(USART2_DR & 0xFFu);

        uart2_rx_flag = 1;
    }
    else if (status & (1u << 3))
    {
        /* Clear overrun after reading the status register */
        (void)USART2_DR;
    }
}

/*
 * Enables the receive interrupt for USART6.
 * USART6 uses IRQ number 71 in the NVIC.
 */
void UART6_RX_IT_Init(void)
{
    USART6_CR1 |= (1u << 5);

    NVIC_ISER2 = (1u << 7);
}


/*
 * Reads the received byte from USART6
 * and sets the receive flag.
 */
void USART6_IRQHandler(void)
{
    uint32_t status = USART6_SR;

    if (status & (1u << 5))
    {
        ch6 = (unsigned char)(USART6_DR & 0xFFu);

        uart6_rx_flag = 1;
    }
    else if (status & (1u << 3))
    {
        /* Clear overrun flag */
        (void)USART6_DR;
    }
}
