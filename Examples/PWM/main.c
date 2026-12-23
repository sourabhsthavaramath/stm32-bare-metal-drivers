/*
 * main.c
 * DC fan speed control using PWM
 * Board: Raayan Mini
 * PWM Output: TIM1_CH1 (PA8)
 */

#include "gpio.h"
#include "pwm.h"
#include "systick.h"

#define FAN_OFF       0
#define FAN_LOW       25
#define FAN_MEDIUM    50
#define FAN_HIGH      90


/*
 * Changes the fan speed by varying the PWM
 * duty cycle at two-second intervals.
 */
void Fan_Speed_Control(void)
{
    KM_PWM_Set_Duty(FAN_OFF);
    KM_Mdelay(2000);

    KM_PWM_Set_Duty(FAN_LOW);
    KM_Mdelay(2000);

    KM_PWM_Set_Duty(FAN_MEDIUM);
    KM_Mdelay(2000);

    KM_PWM_Set_Duty(FAN_HIGH);
    KM_Mdelay(2000);
}


/*
 * Initializes TIM1 Channel 1 for 1 kHz PWM
 * assuming a timer input clock of 16 MHz.
 */
int main(void)
{
    KM_Systick_Init();

    KM_PWM_Init(15, 999);

    while (1)
    {
        Fan_Speed_Control();
    }
}
