/* Polling and interrupt-driven reception for USART1, USART2 and USART6. */
#ifndef KM_UART_H
#define KM_UART_H

#include <stdint.h>

#define NO_DATA  0
#define DATA_REC 1

/* Call the port initialization functions before enabling RX interrupts.
 * Use either polling or interrupts for reception on a given port.
 * A polling return of NO_DATA is indistinguishable from a received NUL.
 * Interrupts retain only the latest byte. Clear the flag after reading it.
 */

/* USART1: PA9 TX, PA10 RX, AF7, 9600 baud */
extern volatile unsigned char ch1;
extern volatile uint8_t uart1_rx_flag;

void UART1_Init(void);
void UART1_OutChar(unsigned char ch);
unsigned char USART1_InChar_Block(void);
unsigned char USART1_InChar_NonBlock(void);
void KM_UART1_Out_String(char str[]);
void UART1_RX_IT_Init(void);
void USART1_IRQHandler(void);

/* USART2: PA2 TX, PA3 RX, AF7, 9600 baud */
extern volatile unsigned char ch2;
extern volatile uint8_t uart2_rx_flag;

void UART2_Init(void);
void UART2_outchar(unsigned char ch);
unsigned char UART2_Inchar(void);
int USART2_InChar_NonBlock(void);
void KM_Write_String_(unsigned char str[]);
void UART2_RX_IT_Init(void);
void USART2_IRQHandler(void);

/* USART6: PC6 TX, PC7 RX, AF8, 115200 baud */
extern volatile unsigned char ch6;
extern volatile uint8_t uart6_rx_flag;

void UART6_Init(void);
void UART6_Config(void);
void UART6_OutChar(unsigned char ch);
unsigned char USART6_InChar_Block(void);
unsigned char USART6_InChar_NonBlock(void);
void KM_UART6_Out_String(char str[]);
void UART6_RX_IT_Init(void);
void USART6_IRQHandler(void);

#endif /* KM_UART_H */
