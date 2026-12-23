/**
 * @file    stm32f401rbt6.h
 * @author  Sourabh B Sthavaramath
 * @brief   STM32F401RBT6 peripheral register definitions.
 */

#ifndef KM_STM32F401RBT6_H
#define KM_STM32F401RBT6_H

#include <stdint.h>

/*==========================================================
 *                 PERIPHERAL BASE ADDRESSES
 *==========================================================*/

#define RCC_BASEADDR       0x40023800u
#define GPIOA_BASEADDR     0x40020000u
#define GPIOB_BASEADDR     0x40020400u
#define GPIOC_BASEADDR     0x40020800u

/*==========================================================
 *                 REGISTER ACCESS MACRO
 *==========================================================*/

#ifndef KM_REG32
#define KM_REG32(address) \
    (*(volatile uint32_t *)(uintptr_t)(address))
#endif

/*==========================================================
 *                 RCC REGISTERS
 *==========================================================*/

#define RCC_AHB1ENR        KM_REG32(RCC_BASEADDR + 0x30u)

/*==========================================================
 *                 GPIO REGISTERS
 *==========================================================*/

#define GPIO_MODER(base)   KM_REG32((base) + 0x00u)
#define GPIO_PUPDR(base)   KM_REG32((base) + 0x0Cu)
#define GPIO_IDR(base)     KM_REG32((base) + 0x10u)
#define GPIO_ODR(base)     KM_REG32((base) + 0x14u)
#define GPIO_BSRR(base)    KM_REG32((base) + 0x18u)
#define GPIO_AFRL(base)    KM_REG32((base) + 0x20u)
#define GPIO_AFRH(base)    KM_REG32((base) + 0x24u)

#endif /* KM_STM32F401RBT6_H */
