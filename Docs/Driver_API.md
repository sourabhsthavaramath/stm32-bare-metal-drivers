
# Driver API Reference

This document describes the main functions provided by the STM32F401RBT6 bare-metal peripheral drivers.

## GPIO

| Function | Description |
|---|---|
| `KM_GPIO_Init(port)` | Enables the GPIO peripheral clock |
| `KM_GPIO_Pin_Mode(port, pin, mode)` | Configures the pin mode |
| `KM_GPIO_Write_Pin(port, pin, data)` | Writes a digital output |
| `KM_GPIO_Read_Pin(port, pin)` | Reads the digital input state |
| `KM_GPIO_Toggle(port, pin)` | Toggles the output state |
| `KM_GPIO_Set_AF(port, pin, function)` | Configures an alternate function |

## SysTick

| Function | Description |
|---|---|
| `KM_Systick_Init()` | Initializes the SysTick timer |
| `KM_Mdelay(ms)` | Generates a millisecond delay |
| `KM_Udelay(us)` | Generates a microsecond delay |
| `KM_Mdelay_IT(ms)` | Generates a delay using SysTick interrupts |
| `SysTick_Handler()` | Handles the SysTick interrupt |

## UART

| Function | Description |
|---|---|
| `UART1_Init()` | Initializes USART1 |
| `UART2_Init()` | Initializes USART2 |
| `UART6_Init()` | Configures USART6 pins and clock |
| `UART6_Config()` | Configures USART6 communication |
| `UART2_outchar(ch)` | Transmits a character through USART2 |
| `UART2_Inchar()` | Receives a character using blocking mode |
| `USART2_InChar_NonBlock()` | Receives data using non-blocking polling |
| `UART6_OutChar(ch)` | Transmits a character through USART6 |
| `KM_UART6_Out_String(str)` | Transmits a string through USART6 |
| `UART1_RX_IT_Init()` | Enables USART1 receive interrupts |
| `UART2_RX_IT_Init()` | Enables USART2 receive interrupts |
| `UART6_RX_IT_Init()` | Enables USART6 receive interrupts |

## ADC

| Function | Description |
|---|---|
| `ADC_Init()` | Initializes ADC1 and the analog input |
| `ADC_TEMP()` | Reads the LM35 and calculates temperature |
| `ADC_Start_IT()` | Starts interrupt-based ADC conversion |
| `ADC_IRQHandler()` | Handles ADC conversion completion |

## SPI

| Function | Description |
|---|---|
| `MUX_Init()` | Configures SPI alternate function pins |
| `SPI1_Init()` | Initializes SPI1 |
| `SPI1_OutChar(ch)` | Transmits a byte |
| `SPI1_InChar()` | Receives a byte |
| `SPI1_InChar_Block()` | Receives a byte using blocking mode |

## LCD

| Function | Description |
|---|---|
| `KM_Lcd_Init()` | Initializes the LCD in 4-bit mode |
| `KM_Lcd_Write_Cmd(ch)` | Sends an LCD command |
| `KM_Lcd_Write_Data(ch)` | Displays a character |
| `KM_LCD_Write_String(str)` | Displays a string |

## EXTI

| Function | Description |
|---|---|
| `KM_Switches_Init_IT()` | Configures external switch interrupts |
| `EXTI9_5_IRQHandler()` | Handles EXTI lines 8 and 9 used by the switches |

## Timer

| Function | Description |
|---|---|
| `KM_TIM2_Init(prescaler, auto_reload)` | Configures TIM2 |
| `KM_TIM2_Start()` | Starts the timer counter |
| `KM_TIM2_Stop()` | Stops the timer counter |

## PWM

| Function | Description |
|---|---|
| `KM_PWM_Init(prescaler, auto_reload)` | Initializes TIM1 PWM generation |
| `KM_PWM_Set_Duty(percent)` | Sets the PWM duty cycle from 0 to 100 percent |
| `KM_PWM_Stop()` | Stops PWM generation |

## Usage Notes

- Initialize the required peripherals before using their functions.
- Configure the GPIO pins according to the hardware connections document.
- Refer to the corresponding header files for complete function declarations and parameter types.
- Timing and baud rate calculations depend on the configured system and peripheral clocks.
- Refer to the Examples directory for individual driver usage.
