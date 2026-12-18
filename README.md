# Vehicle Smoke Alert Prototype

An embedded demonstrator that tracks smoke-sensor readings, shows the current condition on an LCD, and signals an alert when the measurement crosses a threshold.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete Vehicle Smoke Alert Prototype guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/vehicle-smoke-alert-prototype/).

**Stage** · Prototype firmware

## System overview

```mermaid
flowchart TD
    n0["Smoke sensor readings"] --> n1["Signal smoothing and threshold check"]
    n1["Signal smoothing and threshold check"] --> n2["Prototype state logic"]
    n2["Prototype state logic"] --> n3["LCD and buzzer"]
    n3["LCD and buzzer"] --> n4["Blynk alert"]
```

## Project notes

- The firmware smooths sensor readings before updating the state.
- A buzzer and Blynk notifications report a change in condition. The firmware pairs that alert with motor-control output for the demonstrator.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32 DevKit | Samples smoke-sensor voltage and controls prototype outputs | PlatformIO esp32dev target. |
| Analog smoke sensor module | Reports the sensor response to the controller | Analog input in code. Exact sensor model is undocumented. |
| 16 × 2 character LCD | Shows normal and alert states | I²C address 0x27. |
| Buzzer | Provides a local audible alert | Single controller output. |
| Bench motor and driver | Demonstrates a response to the alert state | Two driver logic inputs in the sketch. |
| Blynk | Provides optional prototype alert and status integration | Requires the builder's own configuration. |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32 DevKit | Smoke sensor analog output | GPIO34 | Analog sensor input. |
| ESP32 DevKit | Prototype motor driver IN1 | GPIO18 | Bench demonstrator motor control. |
| ESP32 DevKit | Prototype motor driver IN2 | GPIO19 | Bench demonstrator motor control. |
| ESP32 DevKit | Buzzer | GPIO5 | Local audible alert. |

## Setup and verification

1. Use the pin map to review the low-voltage bench demonstrator. Start with the prototype motor disconnected while checking sensor readings and LCD status.
2. Exercise both the normal and alert paths with controlled sensor inputs. Confirm the alert indication before enabling the demonstrator motor.
3. Treat the motor output as a bench demo only. Evaluate the notification path through a separate clean configuration if needed.

## Configuration notes

- Pin reference: src/main.cpp, SHA-256 prefix d52b2bcd6237. Its display is a 16×2 I²C LCD at 0x27 using the default board bus. Bus GPIOs are not explicitly configured.
- Original firmware requires project-specific connectivity settings. No raw network configuration is included.

## Release notes

- Prototype logic and bench motor outputs are documented. The project record does not establish suitability for real vehicle use.
- The example firmware configuration contains placeholders. To test network alerts, copy include/project_config.example.h to include/project_config.h and enter credentials for your own demo setup.

## Source files

- [source/firmware/.gitignore](source/firmware/.gitignore)
- [source/firmware/include/project_config.example.h](source/firmware/include/project_config.example.h)
- [source/firmware/platformio.ini](source/firmware/platformio.ini)
- [source/firmware/src/main.cpp](source/firmware/src/main.cpp)

## Project images

![Still from the original bench demonstration showing the sensor, prototype motor, and status LCD.](assets/docs/smoke-alert-demo-frame.webp)
*Still from the original bench demonstration showing the sensor, prototype motor, and status LCD.*

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
