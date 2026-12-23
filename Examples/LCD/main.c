/*
 * main.c
 * 16x2 LCD interfacing in 4-bit mode
 * Board: Raayan Mini
 */

#include <stdio.h>
#include "gpio.h"
#include "lcd.h"
#include "systick.h"

unsigned int count = 0;
char lcd_buff[17];


/*
 * Displays the welcome message on both
 * lines of the LCD.
 */
void Display_Message(void)
{
    KM_Lcd_Write_Cmd(0x80);
    KM_LCD_Write_String("STM32F401RBT6");

    KM_Lcd_Write_Cmd(0xC0);
    KM_LCD_Write_String("LCD Interfacing");

    KM_Mdelay(2000);

    KM_Lcd_Write_Cmd(0x01);
}


/*
 * Converts the counter value into a string
 * and displays it on the second line.
 */
void Display_Count(unsigned int value)
{
    snprintf(lcd_buff, sizeof(lcd_buff),
             "Count:%10u", value);

    KM_Lcd_Write_Cmd(0xC0);

    KM_LCD_Write_String(lcd_buff);
}


/*
 * Initializes the LCD and updates
 * the counter continuously.
 */
int main(void)
{
    KM_Systick_Init();

    KM_Lcd_Init();

    Display_Message();

    KM_Lcd_Write_Cmd(0x80);
    KM_LCD_Write_String("4-Bit LCD Mode");

    while (1)
    {
        Display_Count(count);

        count++;

        KM_Mdelay(1000);
    }
}
