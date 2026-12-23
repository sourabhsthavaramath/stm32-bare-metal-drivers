/*
 * uart.h
 * UART driver for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_UART_H
#define KM_UART_H

#include <stdint.h>

#define NO_DATA     0
#define DATA_REC    1

/* USART2 - PA2 (TX), PA3 (RX) */

void UART2_Init(void);

void UART2_outchar(unsigned char ch);

unsigned char UART2_Inchar(void);

void KM_Write_String_(unsigned char str[]);

/* Non-blocking receive */
int USART2_InChar_NonBlock(void);


/* USART6 - PC6 (TX), PC7 (RX) */

void UART6_Init(void);

void UART6_Config(void);

void UART6_OutChar(unsigned char ch);

unsigned char USART6_InChar_Block(void);

unsigned char USART6_InChar_NonBlock(void);

void KM_UART6_Out_String(char str[]);

#endif /* KM_UART_H */
