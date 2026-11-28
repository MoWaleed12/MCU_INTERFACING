# Microcontroller Interfacing Projects

A collection of embedded systems projects, from AVR peripheral interfacing to ESP32-based predictive maintenance. Each project is maintained as a separate firmware application.

## Projects

| Project | Directory | Platform | Overview |
| --- | --- | --- | --- |
| 4×4 Keypad Calculator | [Hello.X/](Hello.X/) | AVR, MPLAB X | Single-digit calculator using a matrix keypad and a common-cathode seven-segment display. |
| PredictEdge | [PredictEdge/](PredictEdge/) | ESP32, PlatformIO | Industrial equipment monitoring prototype combining temperature, current, and vibration signals with a local risk estimate and an optional webhook path. |

## PredictEdge

PredictEdge monitors equipment signals with an ESP32 and displays readings and risk information on an OLED. The firmware integrates a MAX6675 thermocouple interface, ACS712 current sensor, MPU6050 accelerometer/gyroscope, and an SSD1306 display. It includes a lightweight generated model and a persistent outbox for queued events.

The project is a curated copy of work from [maro340ahmed-glitch/PredictEdge](https://github.com/maro340ahmed-glitch/PredictEdge). Team attribution is documented in the project README.

### Build

1. Install PlatformIO Core or the VS Code PlatformIO extension.
2. Open the PredictEdge/ directory as the PlatformIO project.
3. Set your Wi-Fi values in src/main.cpp and review the sensor pins for your hardware.
4. Build and upload to an ESP32 DevKit V1 using PlatformIO.

Network credentials and webhook settings in this repository are placeholders. Webhook delivery is disabled by default. Configure any endpoint and credentials locally; do not commit secrets.

### Model and validation notes

- The included training script generates a model from synthetic data unless a dataset is supplied, so its metrics are not evidence of field performance.
- The training script summarizes at a different interval from the firmware. Align these settings and validate with representative equipment data before relying on the score.
- This is a prototype and has not been validated as a safety system or for unattended industrial control.
- The upstream repository also contains an automation export with an exposed credential. That export is intentionally excluded from this copy. The credential should be rotated by its owner.

## 4×4 Keypad Calculator

The MPLAB X project in Hello.X/ accepts one digit for each operand and supports addition, subtraction, multiplication, and division. Press = to calculate. The display shows a single digit; results above 9 use a fixed segment pattern rather than multiple digits. Negative subtraction results currently display as 0, and division by zero is not handled explicitly. The . key resets the input state and clears the display.

### Build

1. Install MPLAB X IDE and the AVR toolchain matching the project configuration.
2. Open Hello.X/ as an existing project.
3. Build in MPLAB X and program the target using the matching device and wiring configuration.

The firmware defines F_CPU as 16 MHz. Hardware requires a 4×4 keypad and a common-cathode, single-digit seven-segment display.

## Repository notes

- The projects are independent and are not linked into one firmware image.
- No automated build or hardware tests are included.
- No license file is provided; all rights remain with the respective contributors unless a license is added.
