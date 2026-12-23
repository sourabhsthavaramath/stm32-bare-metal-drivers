/*
 * adc.h
 * ADC driver for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#ifndef KM_ADC_H
#define KM_ADC_H

#include <stdint.h>

/* ADC1 Channel 10 - PC0 (LM35) */

#define ADC_RESOLUTION    4096U
#define ADC_VREF_MV       3300U
#define LM35_MV_PER_C     10U

/* Initialize ADC1 */
void ADC_Init(void);

/* Read temperature in degree Celsius */
int ADC_TEMP(void);

#endif /* KM_ADC_H */
