
# Hardware Connections

## Development Board

- Board: Raayan Mini
- Microcontroller: STM32F401RBT6
- Architecture: ARM Cortex-M4

## GPIO

| Component | STM32 Pin | Configuration |
|---|---|---|
| Red LED | PB13 | Output, active-low |
| Push button | PC8 | Input with pull-up |

## UART

| Peripheral | Signal | STM32 Pin |
|---|---|---|
| USART2 | TX | PA2 |
| USART2 | RX | PA3 |
| USART6 | TX | PC6 |
| USART6 | RX | PC7 |

## ADC

| Component | STM32 Pin | Configuration |
|---|---|---|
| LM35 temperature sensor | PC0 | ADC1 Channel 10 |

## SPI

| Signal | STM32 Pin |
|---|---|
| SPI1 NSS | PA4 |
| SPI1 SCK | PA5 |
| SPI1 MISO | PA6 |
| SPI1 MOSI | PA7 |

## LCD

The 16x2 character LCD operates in 4-bit mode.

| LCD Signal | STM32 Pin |
|---|---|
| D4 | PB0 |
| D5 | PB1 |
| D6 | PB2 |
| D7 | PB3 |
| RS | PB4 |
| RW | PB5 |
| EN | PB8 |

## External Interrupts (EXTI)

| Component | STM32 Pin | Interrupt |
|---|---|---|
| UP switch | PC8 | EXTI8 |
| DOWN switch | PC9 | EXTI9 |

Both switches use falling-edge detection and the EXTI9_5 interrupt handler.

## SysTick

The Cortex-M4 internal SysTick timer is used for delay generation. No external pin is required.

## Timer

TIM2 is used for internal hardware timing. No external pin is required for the internal timing example.

## PWM

| Signal | STM32 Pin | Configuration |
|---|---|---|
| PWM output | PA8 | TIM1 Channel 1, AF1 |

The PWM example demonstrates DC fan speed control at duty cycles of 0%, 25%, 50% and 90%.

## Hardware Notes

- Use compatible signal voltage levels.
- Ensure a common ground between interfaced devices.
- Use a suitable motor driver for the DC fan.
- Pin configurations are specific to individual examples.
