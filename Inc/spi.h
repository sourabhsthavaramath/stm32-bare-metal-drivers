/*
 * spi.h
 * SPI1 driver for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_SPI_H
#define KM_SPI_H

#include <stdint.h>

/* GPIO and SPI1 initialization */

void MUX_Init(void);
void SPI1_Init(void);

/* Blocking transmission and reception */

void SPI1_OutChar(unsigned char ch);
unsigned char SPI1_InChar(void);
unsigned char SPI1_InChar_Block(void);

#endif /* KM_SPI_H */
