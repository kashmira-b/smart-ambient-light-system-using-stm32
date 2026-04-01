# Automatic Backlight Control System (STM32L476RG Simulation)

This project implements an automatic backlight control system for the STM32L476RG (NUCLEO-L476RG). It is designed to work in a simulated environment where ambient light sensor values and I2C communication are mocked.

> [!IMPORTANT]
> **Sensor values are simulated for demonstration.** This project does not require physical hardware to run the logic, but the code structure follows production-grade STM32 HAL conventions.

## Features
- **Simulated I2C Sensor**: Mocks `HAL_I2C_Mem_Read_IT` with interrupt-driven callbacks.
- **Moving Average Filter**: Smooths out sensor noise with a configurable buffer (size 10).
- **Brightness Mapping**: Dynamically adjusts backlight duty cycle (0-100%) based on ambient lux.
- **Structured UART Logging**: [INFO], [WARN], and [ERROR] level logging.
- **Low Power Simulation**: Simulates periodic wake-up and sleep states.

## Architecture
- `sensor_sim.c`: Generates synthetic lux data and simulates I2C peripheral behavior.
- `filter.c`: Implements the moving average digital signal processing.
- `brightness.c`: Maps filtered lux values to display brightness levels.
- `uart_log.c`: Provides a robust logging interface for debugging and monitoring.
- `main.c`: Coordinates the system flow and power management.

## Project Structure
```text
Core/
├── Inc/
│   ├── brightness.h
│   ├── filter.h
│   ├── main.h
│   ├── sensor_sim.h
│   ├── stm32l4xx_hal.h (Mock)
│   └── uart_log.h
└── Src/
    ├── brightness.c
    ├── filter.c
    ├── main.c
    ├── sensor_sim.c
    └── uart_log.c
```

## Simulation Logic
Hardware interactions are replaced by:
1. **Interrupts**: Simulated by direct calls to HAL-style callbacks (`HAL_I2C_MemRxCpltCallback`).
2. **Timers**: Simulated using logical delays or state machine transitions in the main loop.
3. **Power Modes**: `HAL_PWR_EnterSLEEPMode` is mocked to log transition and "pause" execution.
4. **Persistent Logging**: All UART logs are mirrored to `sim_log.txt` in the project root for post-run analysis.
