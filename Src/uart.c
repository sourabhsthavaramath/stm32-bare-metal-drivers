/* STM32F401 UART driver. Baud rates assume 16 MHz peripheral clocks. */
#include "stm32f401rbt6.h"
#include "gpio.h"
#include "uart.h"
#include "systick.h"

#define UART_RXNE   (1u << 5)
#define UART_TXE    (1u << 7)
#define UART_ORE    (1u << 3)
#define UART_RXNEIE (1u << 5)

/* USART1: PA9 TX, PA10 RX, AF7, 9600 baud */
volatile unsigned char ch1 = 0u;
volatile uint8_t uart1_rx_flag = 0u;

/* Set up the pins and enable USART1 at 9600 baud. */
void UART1_Init(void)
{
    KM_GPIO_Init(PORTA);
    KM_GPIO_Pin_Mode(PORTA, 9, AT);
    KM_GPIO_Pin_Mode(PORTA, 10, AT);
    KM_GPIO_Set_AF(PORTA, 9, 7u);
    KM_GPIO_Set_AF(PORTA, 10, 7u);

    RCC_APB2ENR |= (1u << 4);
    (void)RCC_APB2ENR;
    USART1_BRR = 0x683u;
    USART1_CR1 |= (1u << 13);
    USART1_CR1 |= (3u << 2);
}

/* Wait for space in the transmit register, then write one byte. */
void UART1_OutChar(unsigned char ch)
{
    while (!(USART1_SR & UART_TXE))
    {
    }
    USART1_DR = ch;
}

/* Wait for a byte and return it. */
unsigned char USART1_InChar_Block(void)
{
    while (!(USART1_SR & UART_RXNE))
    {
    }
    return (unsigned char)(USART1_DR & 0xFFu);
}

/* Return immediately if the receive register is empty. */
unsigned char USART1_InChar_NonBlock(void)
{
    if (USART1_SR & UART_RXNE)
    {
        return (unsigned char)(USART1_DR & 0xFFu);
    }
    return NO_DATA;
}

/* Send a null-terminated string. */
void KM_UART1_Out_String(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        UART1_OutChar((unsigned char)str[i]);
    }
}

/* Enable receive interrupts on IRQ 37. */
void UART1_RX_IT_Init(void)
{
    USART1_CR1 |= UART_RXNEIE;
    NVIC_ISER1 = (1u << 5);
}

/* Save the latest byte. Reading SR followed by DR clears an overrun. */
void USART1_IRQHandler(void)
{
    uint32_t status = USART1_SR;

    if (status & UART_RXNE)
    {
        ch1 = (unsigned char)(USART1_DR & 0xFFu);
        uart1_rx_flag = 1u;
    }
    else if (status & UART_ORE)
    {
        (void)USART1_DR;
    }
}

/* USART2: PA2 TX, PA3 RX, AF7, 9600 baud */
volatile unsigned char ch2 = 0u;
volatile uint8_t uart2_rx_flag = 0u;

/* Set up the pins and enable USART2 at 9600 baud. */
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

/* Wait for space in the transmit register, then write one byte. */
void UART2_outchar(unsigned char ch)
{
    while (!(USART2_SR & UART_TXE))
    {
    }
    USART2_DR = ch;
}

/* Wait for a byte and return it. */
unsigned char UART2_Inchar(void)
{
    while (!(USART2_SR & UART_RXNE))
    {
    }
    return (unsigned char)(USART2_DR & 0xFFu);
}

/* Return immediately if the receive register is empty. */
int USART2_InChar_NonBlock(void)
{
    if (USART2_SR & UART_RXNE)
    {
        return (int)(USART2_DR & 0xFFu);
    }
    return NO_DATA;
}

/* Send a null-terminated string, keeping the original 10 ms delay per byte. */
void KM_Write_String_(unsigned char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        UART2_outchar((unsigned char)str[i]);
        KM_Mdelay(10);
    }
}

/* Enable receive interrupts on IRQ 38. */
void UART2_RX_IT_Init(void)
{
    USART2_CR1 |= UART_RXNEIE;
    NVIC_ISER1 = (1u << 6);
}

/* Save the latest byte. Reading SR followed by DR clears an overrun. */
void USART2_IRQHandler(void)
{
    uint32_t status = USART2_SR;

    if (status & UART_RXNE)
    {
        ch2 = (unsigned char)(USART2_DR & 0xFFu);
        uart2_rx_flag = 1u;
    }
    else if (status & UART_ORE)
    {
        (void)USART2_DR;
    }
}

/* USART6: PC6 TX, PC7 RX, AF8, 115200 baud */
volatile unsigned char ch6 = 0u;
volatile uint8_t uart6_rx_flag = 0u;

/* Set up the pins and clock. Call UART6_Config() next. */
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

/* Enable the transmitter and receiver at 115200 baud. */
void UART6_Config(void)
{
    USART6_BRR = 0x8Bu;
    USART6_CR1 |= (1u << 13);
    USART6_CR1 |= (3u << 2);
}

/* Wait for space in the transmit register, then write one byte. */
void UART6_OutChar(unsigned char ch)
{
    while (!(USART6_SR & UART_TXE))
    {
    }
    USART6_DR = ch;
}

/* Wait for a byte and return it. */
unsigned char USART6_InChar_Block(void)
{
    while (!(USART6_SR & UART_RXNE))
    {
    }
    return (unsigned char)(USART6_DR & 0xFFu);
}

/* Return immediately if the receive register is empty. */
unsigned char USART6_InChar_NonBlock(void)
{
    if (USART6_SR & UART_RXNE)
    {
        return (unsigned char)(USART6_DR & 0xFFu);
    }
    return NO_DATA;
}

/* Send a null-terminated string. */
void KM_UART6_Out_String(char str[])
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        UART6_OutChar((unsigned char)str[i]);
    }
}

/* Enable receive interrupts on IRQ 71. */
void UART6_RX_IT_Init(void)
{
    USART6_CR1 |= UART_RXNEIE;
    NVIC_ISER2 = (1u << 7);
}

/* Save the latest byte. Reading SR followed by DR clears an overrun. */
void USART6_IRQHandler(void)
{
    uint32_t status = USART6_SR;

    if (status & UART_RXNE)
    {
        ch6 = (unsigned char)(USART6_DR & 0xFFu);
        uart6_rx_flag = 1u;
    }
    else if (status & UART_ORE)
    {
        (void)USART6_DR;
    }
}
