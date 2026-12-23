/**
 * @file    gpio.c
 * @author  Sourabh B Sthavaramath
 * @brief   GPIO driver implementation for STM32F401RBT6.
 * @details Register-level GPIO configuration without STM32 HAL.
 */

#include "gpio.h"
#include "stm32f401rbt6.h"

/*==========================================================
 *                  PRIVATE HELPER FUNCTIONS
 *==========================================================*/

/**
 * @brief  Get the base address of the selected GPIO port.
 * @param  port GPIO port (PORTA, PORTB or PORTC).
 * @return GPIO base address or zero for an invalid port.
 */
static uintptr_t port_base(int port)
{
    switch (port)
    {
        case PORTA:
            return GPIOA_BASEADDR;

        case PORTB:
            return GPIOB_BASEADDR;

        case PORTC:
            return GPIOC_BASEADDR;

        default:
            return 0u;
    }
}

/**
 * @brief  Validate GPIO port and pin number.
 * @return 1 for valid parameters, otherwise 0.
 */
static int valid_pin(uintptr_t base, int pin)
{
    return (base != 0u && pin >= 0 && pin < 16);
}

/*==========================================================
 *                  GPIO CLOCK INITIALIZATION
 *==========================================================*/

/**
 * @brief Enable the peripheral clock for a GPIO port.
 */
void KM_GPIO_Init(int port)
{
    if (port_base(port) == 0u)
    {
        return;
    }

    /* Enable GPIO peripheral clock on AHB1 bus */
    RCC_AHB1ENR |= (1u << port);

    /* Read back to allow clock activation */
    (void)RCC_AHB1ENR;
}

/*==========================================================
 *                  GPIO PIN CONFIGURATION
 *==========================================================*/

/**
 * @brief Configure GPIO input, output, analog or
 *        alternate function mode.
 */
void KM_GPIO_Pin_Mode(int port, int pin, int mode)
{
    const uintptr_t base = port_base(port);

    if (!valid_pin(base, pin))
    {
        return;
    }

    uint32_t bits;

    switch (mode)
    {
        case IN:
            bits = 0u;
            break;

        case OUT:
            bits = 1u;
            break;

        case AT:
            bits = 2u;
            break;

        case AN:
            bits = 3u;
            break;

        default:
            return;
    }

    const unsigned shift = 2u * (unsigned)pin;
    const uint32_t mask = 3u << shift;
    const uint32_t pull = (mode == IN) ? 1u : 0u;

    /* Configure pull-up for input mode */
    GPIO_PUPDR(base) = (GPIO_PUPDR(base) & ~mask)
                      | (pull << shift);

    /* Configure GPIO operating mode */
    GPIO_MODER(base) = (GPIO_MODER(base) & ~mask)
                      | (bits << shift);
}

/*==========================================================
 *                  GPIO WRITE FUNCTION
 *==========================================================*/

/**
 * @brief Set or reset a GPIO pin using the BSRR register.
 */
void KM_GPIO_Write_Pin(int port, int pin, int data)
{
    const uintptr_t base = port_base(port);

    if (!valid_pin(base, pin))
    {
        return;
    }

    if (data)
    {
        /* Set the selected GPIO pin */
        GPIO_BSRR(base) = (1u << pin);
    }
    else
    {
        /* Reset the selected GPIO pin */
        GPIO_BSRR(base) = (1u << (pin + 16));
    }
}

/*==========================================================
 *                  GPIO READ FUNCTION
 *==========================================================*/

/**
 * @brief  Read the current GPIO input state.
 * @return 0 for LOW, 1 for HIGH, -1 for invalid arguments.
 */
int KM_GPIO_Read_Pin(int port, int pin)
{
    const uintptr_t base = port_base(port);

    if (!valid_pin(base, pin))
    {
        return -1;
    }

    /* Extract the selected pin state from IDR */
    return (int)((GPIO_IDR(base) >> pin) & 1u);
}

/*==========================================================
 *                  GPIO TOGGLE FUNCTION
 *==========================================================*/

/**
 * @brief Toggle the selected GPIO output pin.
 * @note  Concurrent toggles require synchronization.
 */
void KM_GPIO_Toggle(int port, int pin)
{
    const uintptr_t base = port_base(port);

    if (!valid_pin(base, pin))
    {
        return;
    }

    /* Read the existing output state */
    const int was_low = (GPIO_ODR(base) & (1u << pin)) == 0u;

    /* Write the opposite output state */
    KM_GPIO_Write_Pin(port, pin, was_low);
}

/*==========================================================
 *               ALTERNATE FUNCTION CONFIGURATION
 *==========================================================*/

/**
 * @brief Configure alternate functions for GPIO pins 0-15.
 */
void KM_GPIO_Set_AF(int port, int pin, int function)
{
    const uintptr_t base = port_base(port);

    if (!valid_pin(base, pin) ||
        function < 0 || function > 15)
    {
        return;
    }

    volatile uint32_t *afr;

    /* Select alternate function register */
    if (pin < 8)
    {
        afr = &GPIO_AFRL(base);
    }
    else
    {
        afr = &GPIO_AFRH(base);
    }

    /* Each GPIO alternate function occupies four bits */
    const unsigned shift = 4u * ((unsigned)pin % 8u);

    /* Clear existing configuration and assign new AF */
    *afr = (*afr & ~(0xFu << shift))
         | ((uint32_t)function << shift);
}

/**
 * @brief Configure alternate functions for GPIO pins 0-7.
 */
void KM_GPIO_AFRL(int port, int pin, int function)
{
    if (pin < 8)
    {
        KM_GPIO_Set_AF(port, pin, function);
    }
}

/*====================== END OF FILE ======================*/
