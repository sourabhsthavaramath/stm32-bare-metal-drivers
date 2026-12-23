/**
 * @file stm32f401rbt6.h
 * @brief Peripheral registers used by the STM32F401 drivers.
 *
 * Based on Sourabh B Sthavaramath's Embedded Assignments register header.
 * See STM32F401 reference manual RM0368, peripheral register maps.
 */
#ifndef KM_STM32F401RBT6_H
#define KM_STM32F401RBT6_H

#include <stdint.h>

#define RCC_BASEADDR    0x40023800u
#define GPIOA_BASEADDR  0x40020000u
#define GPIOB_BASEADDR  0x40020400u
#define GPIOC_BASEADDR  0x40020800u

/* The host test substitutes memory-backed registers for device addresses. */
#ifndef KM_REG32
#define KM_REG32(address) (*(volatile uint32_t *)(uintptr_t)(address))
#endif

#define RCC_AHB1ENR      KM_REG32(RCC_BASEADDR + 0x30u)
#define GPIO_MODER(base) KM_REG32((base) + 0x00u)
#define GPIO_OTYPER(base)  KM_REG32((base) + 0x04u)
#define GPIO_OSPEEDR(base) KM_REG32((base) + 0x08u)
#define GPIO_PUPDR(base) KM_REG32((base) + 0x0Cu)
#define GPIO_IDR(base)   KM_REG32((base) + 0x10u)
#define GPIO_ODR(base)   KM_REG32((base) + 0x14u)
#define GPIO_BSRR(base)  KM_REG32((base) + 0x18u)
#define GPIO_AFRL(base)  KM_REG32((base) + 0x20u)
#define GPIO_AFRH(base)  KM_REG32((base) + 0x24u)

#define RCC_APB1ENR       KM_REG32(RCC_BASEADDR + 0x40u)
#define RCC_APB2ENR       KM_REG32(RCC_BASEADDR + 0x44u)

/* Cortex-M4 SysTick */
#define STK_BASEADDR      0xE000E010u
#define STK_CTRL          KM_REG32(STK_BASEADDR + 0x00u)
#define STK_LOAD          KM_REG32(STK_BASEADDR + 0x04u)
#define STK_VAL           KM_REG32(STK_BASEADDR + 0x08u)
#define STK_CALIB         KM_REG32(STK_BASEADDR + 0x0Cu)

/* External interrupts and GPIO routing */
#define EXTI_BASEADDR     0x40013C00u
#define SYSCFG_BASEADDR   0x40013800u
#define SYSCFG_EXTICR1    KM_REG32(SYSCFG_BASEADDR + 0x08u)
#define SYSCFG_EXTICR2    KM_REG32(SYSCFG_BASEADDR + 0x0Cu)
#define SYSCFG_EXTICR3    KM_REG32(SYSCFG_BASEADDR + 0x10u)
#define SYSCFG_EXTICR4    KM_REG32(SYSCFG_BASEADDR + 0x14u)
#define EXTI_IMR          KM_REG32(EXTI_BASEADDR + 0x00u)
#define EXTI_EMR          KM_REG32(EXTI_BASEADDR + 0x04u)
#define EXTI_RTSR         KM_REG32(EXTI_BASEADDR + 0x08u)
#define EXTI_FTSR         KM_REG32(EXTI_BASEADDR + 0x0Cu)
#define EXTI_SWIER        KM_REG32(EXTI_BASEADDR + 0x10u)
#define EXTI_PR           KM_REG32(EXTI_BASEADDR + 0x14u)
#define NVIC_BASEADDR     0xE000E100u
#define NVIC_ISER0        KM_REG32(0xE000E100u)
#define NVIC_ISER1        KM_REG32(0xE000E104u)
#define NVIC_ISER2        KM_REG32(0xE000E108u)

/* USART1 */
#define USART1_BASEADDR   0x40011000u
#define USART1_SR         KM_REG32(USART1_BASEADDR + 0x00u)
#define USART1_DR         KM_REG32(USART1_BASEADDR + 0x04u)
#define USART1_BRR        KM_REG32(USART1_BASEADDR + 0x08u)
#define USART1_CR1        KM_REG32(USART1_BASEADDR + 0x0Cu)
#define USART1_CR2        KM_REG32(USART1_BASEADDR + 0x10u)
#define USART1_CR3        KM_REG32(USART1_BASEADDR + 0x14u)
#define USART1_GTPR       KM_REG32(USART1_BASEADDR + 0x18u)

/* USART2 */
#define USART2_BASEADDR   0x40004400u
#define USART2_SR         KM_REG32(USART2_BASEADDR + 0x00u)
#define USART2_DR         KM_REG32(USART2_BASEADDR + 0x04u)
#define USART2_BRR        KM_REG32(USART2_BASEADDR + 0x08u)
#define USART2_CR1        KM_REG32(USART2_BASEADDR + 0x0Cu)
#define USART2_CR2        KM_REG32(USART2_BASEADDR + 0x10u)
#define USART2_CR3        KM_REG32(USART2_BASEADDR + 0x14u)
#define USART2_GTPR       KM_REG32(USART2_BASEADDR + 0x18u)

/* USART6 */
#define USART6_BASEADDR   0x40011400u
#define USART6_SR         KM_REG32(USART6_BASEADDR + 0x00u)
#define USART6_DR         KM_REG32(USART6_BASEADDR + 0x04u)
#define USART6_BRR        KM_REG32(USART6_BASEADDR + 0x08u)
#define USART6_CR1        KM_REG32(USART6_BASEADDR + 0x0Cu)
#define USART6_CR2        KM_REG32(USART6_BASEADDR + 0x10u)
#define USART6_CR3        KM_REG32(USART6_BASEADDR + 0x14u)
#define USART6_GTPR       KM_REG32(USART6_BASEADDR + 0x18u)

/* ADC1 */
#define ADC_BASEADDR      0x40012000u
#define ADC_SR            KM_REG32(ADC_BASEADDR + 0x00u)
#define ADC_CR1           KM_REG32(ADC_BASEADDR + 0x04u)
#define ADC_CR2           KM_REG32(ADC_BASEADDR + 0x08u)
#define ADC_SMPR1         KM_REG32(ADC_BASEADDR + 0x0Cu)
#define ADC_SMPR2         KM_REG32(ADC_BASEADDR + 0x10u)
#define ADC_HTR           KM_REG32(ADC_BASEADDR + 0x24u)
#define ADC_LTR           KM_REG32(ADC_BASEADDR + 0x28u)
#define ADC_SQR1          KM_REG32(ADC_BASEADDR + 0x2Cu)
#define ADC_SQR2          KM_REG32(ADC_BASEADDR + 0x30u)
#define ADC_SQR3          KM_REG32(ADC_BASEADDR + 0x34u)
#define ADC_DR            KM_REG32(ADC_BASEADDR + 0x4Cu)

/* SPI1 */
#define SPI1_BASEADDR     0x40013000u
#define SPI1_CR1          KM_REG32(SPI1_BASEADDR + 0x00u)
#define SPI1_CR2          KM_REG32(SPI1_BASEADDR + 0x04u)
#define SPI1_SR           KM_REG32(SPI1_BASEADDR + 0x08u)
#define SPI1_DR           KM_REG32(SPI1_BASEADDR + 0x0Cu)

#define SPI1_CRCPR        KM_REG32(SPI1_BASEADDR + 0x10u)
#define SPI1_RXCRCR       KM_REG32(SPI1_BASEADDR + 0x14u)
#define SPI1_TXCRCR       KM_REG32(SPI1_BASEADDR + 0x18u)

/* TIM2 */
#define TIM2_BASEADDR     0x40000000u
#define TIM2_CR1          KM_REG32(TIM2_BASEADDR + 0x00u)
#define TIM2_CR2          KM_REG32(TIM2_BASEADDR + 0x04u)
#define TIM2_SMCR         KM_REG32(TIM2_BASEADDR + 0x08u)
#define TIM2_DIER         KM_REG32(TIM2_BASEADDR + 0x0Cu)
#define TIM2_SR           KM_REG32(TIM2_BASEADDR + 0x10u)
#define TIM2_EGR          KM_REG32(TIM2_BASEADDR + 0x14u)
#define TIM2_CCMR1        KM_REG32(TIM2_BASEADDR + 0x18u)
#define TIM2_CCMR2        KM_REG32(TIM2_BASEADDR + 0x1Cu)
#define TIM2_CCER         KM_REG32(TIM2_BASEADDR + 0x20u)
#define TIM2_CNT          KM_REG32(TIM2_BASEADDR + 0x24u)
#define TIM2_PSC          KM_REG32(TIM2_BASEADDR + 0x28u)
#define TIM2_ARR          KM_REG32(TIM2_BASEADDR + 0x2Cu)

#define TIM2_CCR1         KM_REG32(TIM2_BASEADDR + 0x34u)

/* TIM1 */
#define TIM1_BASEADDR     0x40010000u
#define TIM1_CR1          KM_REG32(TIM1_BASEADDR + 0x00u)
#define TIM1_CR2          KM_REG32(TIM1_BASEADDR + 0x04u)
#define TIM1_SMCR         KM_REG32(TIM1_BASEADDR + 0x08u)
#define TIM1_DIER         KM_REG32(TIM1_BASEADDR + 0x0Cu)
#define TIM1_SR           KM_REG32(TIM1_BASEADDR + 0x10u)
#define TIM1_EGR          KM_REG32(TIM1_BASEADDR + 0x14u)
#define TIM1_CCMR1        KM_REG32(TIM1_BASEADDR + 0x18u)
#define TIM1_CCMR2        KM_REG32(TIM1_BASEADDR + 0x1Cu)
#define TIM1_CCER         KM_REG32(TIM1_BASEADDR + 0x20u)
#define TIM1_CNT          KM_REG32(TIM1_BASEADDR + 0x24u)
#define TIM1_PSC          KM_REG32(TIM1_BASEADDR + 0x28u)
#define TIM1_ARR          KM_REG32(TIM1_BASEADDR + 0x2Cu)
#define TIM1_RCR          KM_REG32(TIM1_BASEADDR + 0x30u)
#define TIM1_CCR1         KM_REG32(TIM1_BASEADDR + 0x34u)
#define TIM1_BDTR         KM_REG32(TIM1_BASEADDR + 0x44u)

#endif /* KM_STM32F401RBT6_H */
