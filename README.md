# Vehicle Smoke Alert Prototype

An embedded demonstrator that tracks smoke-sensor readings, shows the current condition on an LCD, and signals an alert when the measurement crosses a threshold.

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
