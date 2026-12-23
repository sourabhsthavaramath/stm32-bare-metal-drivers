/**
 * @file    gpio.h
 * @author  Sourabh B Sthavaramath
 * @brief   GPIO driver declarations for STM32F401RBT6.
 * @details Supports GPIO initialization, pin configuration,
 *          input, output, toggle and alternate functions.
 */

#ifndef KM_GPIO_H
#define KM_GPIO_H

/*==========================================================
 *                 GPIO PORT DEFINITIONS
 *==========================================================*/

enum
{
    PORTA = 0,
    PORTB = 1,
    PORTC = 2
};

/*==========================================================
 *                 GPIO MODE DEFINITIONS
 *==========================================================*/

enum
{
    OUT = 0,     /* Output mode             */
    IN  = 1,     /* Input mode with pull-up */
    AN  = 2,     /* Analog mode             */
    AT  = 3      /* Alternate function mode */
};

/*==========================================================
 *                 FUNCTION DECLARATIONS
 *==========================================================*/

/**
 * @brief Enable the clock for the selected GPIO port.
 * @param port GPIO port (PORTA, PORTB or PORTC).
 */
void KM_GPIO_Init(int port);

/**
 * @brief Configure the operating mode of a GPIO pin.
 * @param port GPIO port (PORTA, PORTB or PORTC).
 * @param pin  Pin number (0-15).
 * @param mode Operating mode (IN, OUT, AN or AT).
 */
void KM_GPIO_Pin_Mode(int port, int pin, int mode);

/**
 * @brief Set or reset a GPIO output pin.
 * @param port GPIO port.
 * @param pin  Pin number (0-15).
 * @param data Zero for LOW, non-zero for HIGH.
 */
void KM_GPIO_Write_Pin(int port, int pin, int data);

/**
 * @brief Read the input state of a GPIO pin.
 * @param port GPIO port.
 * @param pin  Pin number (0-15).
 * @return 0 for LOW, 1 for HIGH, -1 for invalid arguments.
 */
int KM_GPIO_Read_Pin(int port, int pin);

/**
 * @brief Toggle the output state of a GPIO pin.
 * @param port GPIO port.
 * @param pin  Pin number (0-15).
 */
void KM_GPIO_Toggle(int port, int pin);

/**
 * @brief Configure the alternate function of a GPIO pin.
 * @param port     GPIO port.
 * @param pin      Pin number (0-15).
 * @param function Alternate function number (0-15).
 */
void KM_GPIO_Set_AF(int port, int pin, int function);

/**
 * @brief Configure alternate functions for pins 0-7.
 * @param port     GPIO port.
 * @param pin      Pin number (0-7).
 * @param function Alternate function number (0-15).
 */
void KM_GPIO_AFRL(int port, int pin, int function);

#endif /* KM_GPIO_H */
