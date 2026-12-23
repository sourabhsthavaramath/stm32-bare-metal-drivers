/*
 * systick.c
 * SysTick timer implementation for STM32F401RBT6
 * Author: Sourabh B Sthavaramath
 */

#include "stm32f401rbt6.h"
#include "systick.h"

#define STK_ENABLE       (1u << 0)
#define STK_TICKINT      (1u << 1)
#define STK_CLKSOURCE    (1u << 2)
#define STK_COUNTFLAG    (1u << 16)

#define TICKS_PER_MS     (SYSTICK_CLOCK_HZ / 1000u)
#define TICKS_PER_US     (SYSTICK_CLOCK_HZ / 1000000u)

static volatile uint32_t delay_count = 0;


/* Initialize SysTick with the processor clock */

void KM_Systick_Init(void)
{
    STK_CTRL = 0u;
    STK_LOAD = TICKS_PER_MS - 1u;
    STK_VAL  = 0u;

    STK_CTRL = STK_CLKSOURCE | STK_ENABLE;
}


/* Millisecond delay using polling */

void KM_Mdelay(int ms)
{
    if (ms <= 0)
    {
        return;
    }

    STK_CTRL = 0u;
    STK_LOAD = TICKS_PER_MS - 1u;
    STK_VAL  = 0u;

    STK_CTRL = STK_CLKSOURCE | STK_ENABLE;

    while (ms > 0)
    {
        while (!(STK_CTRL & STK_COUNTFLAG))
        {
        }

        ms--;
    }

    STK_CTRL = 0u;
}


/* Microsecond delay using polling */

void KM_Udelay(int us)
{
    if (us <= 0)
    {
        return;
    }

    while (us > 0)
    {
        /* Keep the reload value within 24 bits. */
        uint32_t chunk = (us > 1000) ? 1000u : (uint32_t)us;

        STK_CTRL = 0u;
        STK_LOAD = (TICKS_PER_US * chunk) - 1u;
        STK_VAL  = 0u;

        STK_CTRL = STK_CLKSOURCE | STK_ENABLE;

        while (!(STK_CTRL & STK_COUNTFLAG))
        {
        }

        STK_CTRL = 0u;

        us -= (int)chunk;
    }
}


/* Millisecond delay using SysTick interrupts */

void KM_Mdelay_IT(int ms)
{
    if (ms <= 0)
    {
        return;
    }

    STK_CTRL = 0u;
    delay_count = (uint32_t)ms;

    STK_LOAD = TICKS_PER_MS - 1u;
    STK_VAL  = 0u;

    STK_CTRL = STK_CLKSOURCE | STK_TICKINT | STK_ENABLE;

    while (delay_count != 0u)
    {
    }
}


/* Called every millisecond in interrupt mode */

void SysTick_Handler(void)
{
    if (delay_count > 0u)
    {
        delay_count--;

        if (delay_count == 0u)
        {
            STK_CTRL = 0u;
        }
    }
}
