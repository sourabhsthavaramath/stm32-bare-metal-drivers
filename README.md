# STM32 Bare-Metal Drivers

![C](https://img.shields.io/badge/Embedded_C-00599C?style=for-the-badge&logo=c&logoColor=white)
![STM32](https://img.shields.io/badge/STM32-03234B?style=for-the-badge&logo=stmicroelectronics&logoColor=white)
![ARM](https://img.shields.io/badge/ARM_Cortex--M4-0091BD?style=for-the-badge&logo=arm&logoColor=white)

Peripheral drivers for the STM32F401RBT6 microcontroller,
developed using Embedded C and direct register manipulation
without STM32 HAL.

## Development Environment

- Board: Raayan Mini (STM32F401RBT6)
- Architecture: ARM Cortex-M4
- IDE: Keil uVision
- Debugger: ST-Link V2

## Drivers

| Peripheral | Features | Status |
|------------|----------|--------|
| GPIO | Input, output, toggle, alternate functions | Implemented |
| SysTick | Millisecond and microsecond delays | Planned |
| UART | Serial communication | Planned |
| ADC | Analog-to-digital conversion | Planned |
| SPI | Serial communication | Planned |
| LCD | 4-bit interfacing | Planned |

## Repository Structure

- `Inc/` — Header files and register definitions
- `Src/` — Peripheral driver implementations
- `Examples/` — Application examples
- `Tests/` — Host-based driver tests

## GPIO Example

Push button (PC8) controls the red LED (PB13)
using GPIO polling and internal pull-up configuration.

## Build

Create an STM32F401RBT6 project in Keil uVision,
add the Inc directory to the include path and compile
the required driver and example source files.

## References

- STM32F401 Reference Manual (RM0368)
- STM32F401RBT6 Datasheet

## Author

**Sourabh B Sthavaramath**

[LinkedIn](https://www.linkedin.com/in/sourabh-sthavaramath-a32774260/) |
[GitHub](https://github.com/sourabhsthavaramath)
