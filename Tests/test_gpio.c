/*
 * test_gpio.c
 * GPIO driver tests using simulated registers.
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/* Use an array instead of accessing hardware registers. */
static volatile uint32_t registers[0x4000u / sizeof(uint32_t)];

#define KM_REG32(addr) \
    registers[((addr) - 0x40020000u) / sizeof(uint32_t)]

#include "../Src/gpio.c"

static void test_gpio_clock(void)
{
    KM_GPIO_Init(PORTA);
    KM_GPIO_Init(PORTB);
    KM_GPIO_Init(PORTC);

    assert((RCC_AHB1ENR & 0x07u) == 0x07u);

    printf("GPIO clock test passed\n");
}

static void test_gpio_mode(void)
{
    KM_GPIO_Pin_Mode(PORTB, 13, OUT);

    assert(((GPIO_MODER(GPIOB_BASEADDR) >> 26) & 3u) == 1u);

    KM_GPIO_Pin_Mode(PORTC, 8, IN);

    assert(((GPIO_MODER(GPIOC_BASEADDR) >> 16) & 3u) == 0u);
    assert(((GPIO_PUPDR(GPIOC_BASEADDR) >> 16) & 3u) == 1u);

    KM_GPIO_Pin_Mode(PORTC, 0, AN);

    assert((GPIO_MODER(GPIOC_BASEADDR) & 3u) == 3u);

    printf("GPIO mode test passed\n");
}

static void test_gpio_write(void)
{
    GPIO_ODR(GPIOB_BASEADDR) = 0u;

    KM_GPIO_Write_Pin(PORTB, 13, 1);

    assert((GPIO_ODR(GPIOB_BASEADDR) & (1u << 13)) != 0u);

    KM_GPIO_Write_Pin(PORTB, 13, 0);

    assert((GPIO_ODR(GPIOB_BASEADDR) & (1u << 13)) == 0u);

    printf("GPIO write test passed\n");
}

static void test_gpio_read(void)
{
    /* Simulate the switch being released and pressed. */
    GPIO_IDR(GPIOC_BASEADDR) = (1u << 8);

    assert(KM_GPIO_Read_Pin(PORTC, 8) == 1);

    GPIO_IDR(GPIOC_BASEADDR) = 0u;

    assert(KM_GPIO_Read_Pin(PORTC, 8) == 0);

    printf("GPIO read test passed\n");
}

static void test_gpio_toggle(void)
{
    GPIO_ODR(GPIOB_BASEADDR) = 0u;

    KM_GPIO_Toggle(PORTB, 13);

    assert((GPIO_ODR(GPIOB_BASEADDR) & (1u << 13)) != 0u);

    KM_GPIO_Toggle(PORTB, 13);

    assert((GPIO_ODR(GPIOB_BASEADDR) & (1u << 13)) == 0u);

    printf("GPIO toggle test passed\n");
}

static void test_alternate_function(void)
{
    /* PA2 uses AF7 for USART2 TX. */
    KM_GPIO_Pin_Mode(PORTA, 2, AT);
    KM_GPIO_Set_AF(PORTA, 2, 7);

    assert(((GPIO_AFRL(GPIOA_BASEADDR) >> 8) & 0xFu) == 7u);

    /* Check the higher alternate function register as well. */
    KM_GPIO_Set_AF(PORTA, 10, 7);

    assert(((GPIO_AFRH(GPIOA_BASEADDR) >> 8) & 0xFu) == 7u);

    printf("Alternate function test passed\n");
}

static void test_invalid_inputs(void)
{
    assert(KM_GPIO_Read_Pin(PORTA, 16) == -1);
    assert(KM_GPIO_Read_Pin(PORTB, -1) == -1);
    assert(KM_GPIO_Read_Pin(5, 0) == -1);

    printf("Invalid input test passed\n");
}

int main(void)
{
    test_gpio_clock();
    test_gpio_mode();
    test_gpio_write();
    test_gpio_read();
    test_gpio_toggle();
    test_alternate_function();
    test_invalid_inputs();

    printf("\nAll GPIO tests passed\n");

    return 0;
}
