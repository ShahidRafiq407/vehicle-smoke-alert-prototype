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
