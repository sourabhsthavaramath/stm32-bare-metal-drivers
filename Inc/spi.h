/*
 * spi.h
 * SPI1 driver for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_SPI_H
#define KM_SPI_H

#include <stdint.h>

/* SPI1 blocking communication */

void SPI1_OutChar(unsigned char ch);

unsigned char SPI1_InChar(void);

#endif /* KM_SPI_H */
