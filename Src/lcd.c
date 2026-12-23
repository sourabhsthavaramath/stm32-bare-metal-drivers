/*
 * lcd.c
 * 16x2 LCD interfacing in 4-bit mode
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "lcd.h"


/*
 * Configures the LCD data and control pins
 * as GPIO outputs.
 */
void KM_Lcd_Pin_Init(int port, int d4, int d5,
                     int d6, int d7, int rs,
                     int rw, int en)
{
    KM_GPIO_Pin_Mode(port, d4, OUT);
    KM_GPIO_Pin_Mode(port, d5, OUT);
    KM_GPIO_Pin_Mode(port, d6, OUT);
    KM_GPIO_Pin_Mode(port, d7, OUT);

    KM_GPIO_Pin_Mode(port, rs, OUT);
    KM_GPIO_Pin_Mode(port, rw, OUT);
    KM_GPIO_Pin_Mode(port, en, OUT);
}


/*
 * Initializes the LCD in 4-bit mode,
 * enables the display and clears the screen.
 */
void KM_Lcd_Init(void)
{
    KM_GPIO_Init(PORTB);

    KM_GPIO_Write_Pin(PORTB, LCD_EN, 0);
    KM_GPIO_Write_Pin(PORTB, LCD_RW, 0);

    KM_Lcd_Pin_Init(PORTB, LCD_D4, LCD_D5,
                    LCD_D6, LCD_D7, LCD_RS,
                    LCD_RW, LCD_EN);

    KM_Mdelay(50);

    KM_Lcd_Write_Cmd(0x33);
    KM_Lcd_Write_Cmd(0x32);

    KM_Lcd_Write_Cmd(0x28);    // 4-bit mode, two lines
    KM_Lcd_Write_Cmd(0x0C);    // Display ON, cursor OFF
    KM_Lcd_Write_Cmd(0x01);    // Clear display
    KM_Lcd_Write_Cmd(0x06);    // Increment cursor
}


/*
 * Sends a command to the LCD by setting RS low.
 * The higher nibble is transmitted first.
 */
void KM_Lcd_Write_Cmd(unsigned char ch)
{
    KM_GPIO_Write_Pin(PORTB, LCD_RS, 0);
    KM_GPIO_Write_Pin(PORTB, LCD_RW, 0);

    write_high_nibble(ch);
    write_low_nibble(ch);
}


/*
 * Sends a character to the LCD
 * by setting RS high.
 */
void KM_Lcd_Write_Data(unsigned char ch)
{
    KM_GPIO_Write_Pin(PORTB, LCD_RS, 1);
    KM_GPIO_Write_Pin(PORTB, LCD_RW, 0);

    write_high_nibble(ch);
    write_low_nibble(ch);
}


/*
 * Writes the upper four bits of the byte
 * to PB0-PB3 and generates an enable pulse.
 */
void write_high_nibble(unsigned char ch)
{
    GPIO_ODR(GPIOB_BASEADDR) &= ~0x0Fu;

    GPIO_ODR(GPIOB_BASEADDR) |= ((uint32_t)ch >> 4);

    GPIO_ODR(GPIOB_BASEADDR) |= (1u << LCD_EN);

    KM_Udelay(1);

    GPIO_ODR(GPIOB_BASEADDR) &= ~(1u << LCD_EN);

    KM_Mdelay(10);
}


/*
 * Writes the lower four bits of the byte
 * to PB0-PB3 and generates an enable pulse.
 */
void write_low_nibble(unsigned char ch)
{
    GPIO_ODR(GPIOB_BASEADDR) &= ~0x0Fu;

    GPIO_ODR(GPIOB_BASEADDR) |= (ch & 0x0Fu);

    GPIO_ODR(GPIOB_BASEADDR) |= (1u << LCD_EN);

    KM_Udelay(1);

    GPIO_ODR(GPIOB_BASEADDR) &= ~(1u << LCD_EN);

    KM_Mdelay(10);
}


/*
 * Displays a null-terminated string on the LCD.
 * Moves the cursor to the second line after
 * displaying 16 characters.
 */
void KM_LCD_Write_String(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        KM_Lcd_Write_Data((unsigned char)str[i]);

        KM_Mdelay(10);

        if (i == 15)
        {
            KM_Lcd_Write_Cmd(0xC0);
        }
    }
}
