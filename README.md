
# STM32 Bare-Metal Drivers

![Embedded C](https://img.shields.io/badge/Embedded_C-00599C?style=for-the-badge&logo=c&logoColor=white)
![STM32](https://img.shields.io/badge/STM32-03234B?style=for-the-badge&logo=stmicroelectronics&logoColor=white)
![ARM Cortex-M4](https://img.shields.io/badge/ARM_Cortex--M4-0091BD?style=for-the-badge&logo=arm&logoColor=white)

Bare-metal peripheral drivers for the STM32F401RBT6 microcontroller, developed using Embedded C and direct register manipulation without STM32 HAL.

This repository demonstrates register-level programming, peripheral interfacing, interrupt handling and modular embedded firmware development.

## Development Environment

- **Board:** Raayan Mini (STM32F401RBT6)
- **Architecture:** ARM Cortex-M4
- **Language:** Embedded C
- **IDE:** Keil µVision
- **Debugger:** ST-Link V2
- **Serial Terminal:** Docklight

## Drivers

| Peripheral | Features | Status |
|---|---|---|
| GPIO | Input, output, toggle and alternate functions | Implemented |
| SysTick | Polling and interrupt-based delays | Implemented |
| UART | Serial transmission and reception | Implemented |
| ADC | Analog-to-digital conversion | Implemented |
| SPI | Serial peripheral communication | Implemented |
| LCD | 16x2 character LCD with 4-bit interfacing | Implemented |
| EXTI | External interrupt handling | Implemented |
| Timer | Hardware timer configuration | Implemented |
| PWM | Duty cycle generation using TIM1 | Implemented |

## Repository Structure

- `Inc/` — Header files and peripheral register definitions
- `Src/` — Peripheral driver implementations
- `Examples/` — Individual peripheral demonstration programs
- `README.md` — Repository documentation

## Examples

| Peripheral | Demonstration |
|---|---|
| GPIO | Push-button (PC8) controls red LED (PB13) |
| SysTick | Millisecond and microsecond delay generation |
| UART | Serial communication |
| ADC | Analog signal acquisition |
| SPI | Serial data transfer |
| LCD | Character and string display |
| EXTI | External interrupt handling |
| Timer | Hardware timing |
| PWM | DC fan speed control using TIM1_CH1 (PA8) |

The PWM example demonstrates four duty cycle levels: 0%, 25%, 50% and 90%.

## Technical Concepts

- Bare-metal Embedded C programming
- Memory-mapped I/O
- Direct register manipulation
- Peripheral clock configuration
- Bitwise operations
- Interrupt handling and NVIC
- Polling-based communication
- Hardware timers and PWM
- Modular driver development

## Build and Run

1. Create an STM32F401RBT6 project in Keil µVision.
2. Add the required driver source files from the `Src/` directory.
3. Add the `Inc/` directory to the compiler include path.
4. Select the required example from `Examples/`.
5. Configure the hardware connections according to the example.
6. Build the project and flash the firmware using ST-Link V2.

Compile one example at a time, as each contains its own `main()` function.

## Documentation

- [Hardware Connections](Docs/Hardware_Connections.md)
- [Driver API Reference](Docs/Driver_API.md)



## References

- STM32F401 Reference Manual (RM0368)
- STM32F401RBT6 Datasheet
- ARM Cortex-M4 Technical Reference Manual

## Author

**Sourabh B Sthavaramath**

Electrical and Electronics Engineering Graduate

[LinkedIn](https://www.linkedin.com/in/sourabh-sthavaramath-a32774260/) | [GitHub](https://github.com/sourabhsthavaramath)
