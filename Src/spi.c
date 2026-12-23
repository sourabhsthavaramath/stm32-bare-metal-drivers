/*
 * spi.c
 * SPI1 communication using register-level programming
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "spi.h"


/*
 * Configures PA4 to PA7 for SPI1 communication
 * using alternate function AF5.
 */
void MUX_Init(void)
{
    KM_GPIO_Init(PORTA);

    KM_GPIO_Pin_Mode(PORTA, 4, AT);    // NSS
    KM_GPIO_Pin_Mode(PORTA, 5, AT);    // SCK
    KM_GPIO_Pin_Mode(PORTA, 6, AT);    // MISO
    KM_GPIO_Pin_Mode(PORTA, 7, AT);    // MOSI

    KM_GPIO_AFRL(PORTA, 4, 5);
    KM_GPIO_AFRL(PORTA, 5, 5);
    KM_GPIO_AFRL(PORTA, 6, 5);
    KM_GPIO_AFRL(PORTA, 7, 5);
}


/*
 * Enables the SPI1 peripheral clock and
 * configures SPI1 in master mode.
 */
void SPI1_Init(void)
{
    RCC_APB2ENR |= (1u << 12);
    (void)RCC_APB2ENR;

    SPI1_CR2 |= (1u << 2);    // Enable NSS output

    SPI1_CR1 |= (1u << 2);    // Master mode

    SPI1_CR1 |= (1u << 6);    // Enable SPI1
}


/*
 * Transmits a single byte through SPI1.
 * Waits until the transmit buffer is empty.
 */
void SPI1_OutChar(unsigned char ch)
{
    while (!(SPI1_SR & (1u << 1)))
    {
    }

    SPI1_DR = ch;
}


/*
 * Waits for the RXNE flag and returns
 * the received byte from the data register.
 */
unsigned char SPI1_InChar(void)
{
    while (!(SPI1_SR & 1u))
    {
    }

    return (unsigned char)(SPI1_DR & 0xFFu);
}


/*
 * Blocking receive function used in
 * the SPI loopback application.
 */
unsigned char SPI1_InChar_Block(void)
{
    return SPI1_InChar();
}
