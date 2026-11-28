# PredictEdge — Industrial Predictive Maintenance

PredictEdge is an ESP32-based prototype that monitors temperature, electrical current, and vibration, estimates equipment risk, and presents live status on an OLED. It can queue state changes locally and optionally deliver alerts to a configured webhook.

**Source project:** [maro340ahmed-glitch/PredictEdge](https://github.com/maro340ahmed-glitch/PredictEdge)  
**Platform:** ESP32 DevKit V1 · PlatformIO · Arduino framework

## Features

- MAX6675 thermocouple temperature readings
- ACS712 current sensing
- MPU6050 vibration and motion measurements
- SSD1306 OLED status display
- Lightweight model inference with hysteresis thresholds
- Persistent event outbox stored in ESP32 NVS
- Optional webhook delivery, disabled by default

## Project layout

- platformio.ini — PlatformIO target and library dependencies
- src/main.cpp — ESP32 firmware and sensor integration
- include/PredictEdgeModel.h — model parameters and inference function
- include/PersistentOutbox.h — NVS-backed event queue
- train_model.py — model training and export utility
- requirements.txt — Python training dependencies

## Build and flash

1. Install PlatformIO Core or the PlatformIO IDE extension.
2. Open this directory as a PlatformIO project.
3. In src/main.cpp, replace the Wi-Fi placeholders with local values. Review pin assignments and sensor wiring against your board.
4. Leave webhook delivery disabled unless you have configured and secured an endpoint.
5. Run the PlatformIO build, then upload to the ESP32 DevKit V1.
6. Open the serial monitor at 115200 baud for diagnostics.

Do not commit Wi-Fi credentials, webhook URLs, tokens, or other secrets. The checked-in firmware uses placeholders and keeps webhook delivery off.

## Train the model

Python 3 is required. Install the packages from requirements.txt, then run:

    python train_model.py --generate

By default the script creates synthetic training data. For a real dataset, pass its path with --csv. Review the script's command-line help before training with a custom dataset. The generated model and evaluation artifacts should be reviewed before use.

## Model and validation limits

The model in this repository was generated from synthetic data. The training script uses a 100-second summary interval while firmware inference summarizes on an 8-second interval; those windows must be aligned before retraining or interpreting results. The model is a prototype signal and is not validated for any specific machine, fault class, or safety function. Validate with representative labeled data and hardware measurements before operational use.

## Team

- Mohamed Waleed — Electrical Engineering and Hardware Design
- Mohamed Mostafa — AI Automation and Workflow Integration
- Youssef Mohamed — Backend and Database Architecture
- Marwan Mohamed — Embedded Software and Firmware Implementation

## Security note

The upstream repository currently includes an automation export containing a live credential. That export is deliberately not copied here. The credential owner should revoke and rotate it, then review any associated logs or access.

## Attribution and licensing

This repository copy preserves attribution to the PredictEdge team and links to the upstream project. No license file was present in the source repository, so no license is added here. Contact the contributors before redistributing or using the project beyond the permissions they have granted.
