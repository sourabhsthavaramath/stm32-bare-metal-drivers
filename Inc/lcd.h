/*
 * lcd.h
 * 16x2 LCD interfacing in 4-bit mode
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_LCD_H
#define KM_LCD_H

#include <stdint.h>

/* LCD connections - GPIOB */

#define LCD_D4    0
#define LCD_D5    1
#define LCD_D6    2
#define LCD_D7    3
#define LCD_RS    4
#define LCD_RW    5
#define LCD_EN    8

/* LCD initialization */

void KM_Lcd_Pin_Init(int port, int d4, int d5,
                     int d6, int d7, int rs,
                     int rw, int en);

void KM_Lcd_Init(void);

/* Command and data transfer */

void KM_Lcd_Write_Cmd(unsigned char command);

void KM_Lcd_Write_Data(unsigned char data);

void KM_LCD_Write_String(char *str);

/* 4-bit data transfer */

void write_low_nibble(unsigned char data);

void write_high_nibble(unsigned char data);

#endif /* KM_LCD_H */
