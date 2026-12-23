/*
 * main.c
 * Temperature measurement using LM35 and ADC1
 * Board: Raayan Mini
 */

#include <stdio.h>
#include "gpio.h"
#include "adc.h"
#include "lcd.h"
#include "systick.h"

#define INTERRUPT_MODE    1

int temperature;
char lcd_buff[16];


/*
 * Reads the temperature using polling
 * or interrupt-based ADC conversion.
 */
int Read_Temperature(void)
{
#if INTERRUPT_MODE

    ADC_Start_IT();

    while (adc_ready == 0)
    {
    }

    return adc_temp_c;

#else

    return ADC_TEMP();

#endif
}


/*
 * Displays the measured temperature
 * on the second line of the LCD.
 */
void Display_Temperature(int temp)
{
    KM_Lcd_Write_Cmd(0xC0);

    snprintf(lcd_buff, sizeof(lcd_buff),
             "Temp: %3d", temp);

    KM_LCD_Write_String(lcd_buff);

    KM_Lcd_Write_Data(0xDF);
    KM_Lcd_Write_Data('C');
}


/*
 * Initializes ADC1 and LCD.
 * Reads and displays the temperature periodically.
 */
int main(void)
{
    KM_Systick_Init();

    KM_Lcd_Init();

    ADC_Init();

    KM_Lcd_Write_Cmd(0x80);

    KM_LCD_Write_String("LM35 Sensor");

    while (1)
    {
        temperature = Read_Temperature();

        Display_Temperature(temperature);

        KM_Mdelay(1000);
    }
}
