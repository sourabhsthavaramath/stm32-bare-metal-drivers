/*
 * adc.c
 * LM35 temperature sensing using ADC1
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "gpio.h"
#include "systick.h"
#include "adc.h"

volatile int adc_temp_c;
volatile uint8_t adc_ready;


/*
 * Converts the 12-bit ADC reading into degree Celsius.
 * LM35 provides 10 mV for every degree Celsius.
 */
static int to_celsius(uint32_t raw)
{
    return (int)((raw * ADC_VREF_MV) /
                 (ADC_RESOLUTION * LM35_MV_PER_C));
}


/*
 * Configures PC0 as an analog input and selects
 * ADC1 channel 10 for temperature measurement.
 */
void ADC_Init(void)
{
    KM_GPIO_Init(PORTC);
    KM_GPIO_Pin_Mode(PORTC, 0, AN);

    /* Enable ADC1 clock */
    RCC_APB2ENR |= (1u << 8);
    (void)RCC_APB2ENR;

    ADC_CR1 = 0u;
    ADC_CR2 = 0u;

    /* Single conversion on channel 10 */
    ADC_SQR1 = 0u;
    ADC_SQR3 = 10u;

    /* Set sampling time to 84 cycles */
    ADC_SMPR1 = (ADC_SMPR1 & ~7u) | 4u;

    ADC_SR = 0u;
    adc_ready = 0u;

    /* Enable ADC and allow stabilization */
    ADC_CR2 |= 1u;
    KM_Udelay(10);
}


/*
 * Starts ADC conversion and waits for the EOC flag.
 * Returns the measured temperature in degree Celsius.
 */
int ADC_TEMP(void)
{
    ADC_CR2 |= (1u << 30);

    while (!(ADC_SR & (1u << 1)))
    {
    }

    return to_celsius(ADC_DR & 0xFFFu);
}


/*
 * Starts a single ADC conversion in interrupt mode.
 * ADC1 uses IRQ number 18 in the NVIC.
 */
void ADC_Start_IT(void)
{
    adc_ready = 0u;

    NVIC_ISER0 = (1u << 18);

    ADC_CR1 |= (1u << 5);

    ADC_CR2 |= (1u << 30);
}


/*
 * Reads the ADC result after conversion completes
 * and updates the temperature and data-ready flag.
 */
void ADC_IRQHandler(void)
{
    if (ADC_SR & (1u << 1))
    {
        adc_temp_c = to_celsius(ADC_DR & 0xFFFu);

        ADC_CR1 &= ~(1u << 5);

        adc_ready = 1u;
    }
}
