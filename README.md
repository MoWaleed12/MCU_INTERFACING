# AVR Microcontroller Interfacing Projects

A collection of independent AVR embedded C examples covering keypad input, seven-segment output, temperature sensing, displays, serial communication, and non-volatile storage.

## Projects

| Project | Location | Summary |
| --- | --- | --- |
| 4×4 Keypad Calculator | Hello.X/ | A single-digit calculator that reads a matrix keypad and displays output on a common-cathode seven-segment display. |
| Vaccine Fridge Monitor | vaccine-fridge/ | A temperature-monitoring prototype with LCD, status indicators, EEPROM logging, and UART reporting. |

These are separate examples and are not linked into one firmware image.

## 4×4 Keypad Calculator

The MPLAB X project in Hello.X/ accepts one digit for each operand and supports addition, subtraction, multiplication, and division. Press = to calculate. The display can show a single digit; results above 9 are represented by a fixed segment pattern rather than multiple digits. Negative subtraction results currently display as 0, and division by zero is not handled explicitly. The . key resets the input state and clears the display.

### Project modules

- main.c — calculator state and operation flow.
- KEYPADMO.c and KEYPADMO.h — keypad scanning and key input.
- Segments.c and Segments.h — seven-segment display functions.
- GPIO_interface.h and GPIO_program.c — GPIO interface and implementation.
- STD_TYPES.h and BIT_MATH.h — shared type and bit-operation helpers.
- nbproject/ and Makefile — MPLAB X project configuration and generated build rules.

### Build

1. Install MPLAB X IDE and the AVR toolchain that matches the project configuration.
2. Open Hello.X/ as an existing project.
3. Build the project in MPLAB X, then program the target hardware using the matching device and wiring configuration.

The firmware defines F_CPU as 16 MHz in Hello.X/main.c. The hardware setup requires a 4×4 keypad and a common-cathode, single-digit seven-segment display.

## Vaccine Fridge Monitor

The source is in vaccine-fridge/main.c. It is intended to read a temperature sensor, show the reading on an LCD, indicate status with LEDs and a buzzer, log events to EEPROM, and report readings over UART. The repository also includes the wiring reference and system schematic below.

![Vaccine fridge wiring and pinout](./Screenshot%202026-10-05%20105412.png)

![Vaccine fridge system schematic](./Screenshot%202026-10-05%20135743.png)

**Prototype status:** This example is not build-ready or validated for real cold-chain monitoring. Its external driver headers and bit-operation helpers are not included (including uart.h, spi.h, i2c.h, hal_eeprom.h, hal_lcd.h, and hal_temp.h). The temperature-state and EEPROM logging logic also need review before use.

## Repository notes

- The calculator project includes an MPLAB X Makefile; no automated build or hardware tests are included.
- No license file is provided yet.
