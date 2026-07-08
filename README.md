# ADS1x15 STM32 HAL Library

A lightweight, easy-to-use STM32 HAL library for the Texas Instruments ADS1x15 family of I²C Analog-to-Digital Converters (ADCs). The library supports both 12-bit (ADS101x) and 16-bit (ADS111x) devices with configurable gain, data rate, single-ended and differential inputs, comparator functions, and both blocking and non-blocking conversions.

## Features

- STM32 HAL based
- CMake build system
- Compatible with Visual Studio Code and STM32CubeMX-generated projects
- Supports ADS1013, ADS1014, ADS1015
- Supports ADS1113, ADS1114, ADS1115
- Single-ended and differential input modes
- Single-shot and continuous conversion modes
- Configurable PGA (Programmable Gain Amplifier)
- Configurable data rate
- Comparator support
- Blocking and non-blocking ADC conversions
- Raw ADC and voltage conversion helper
- Portable across STM32 families

## Library Structure

The library is organized as follows:

```text
components/
└── ADS1x15/
    ├── Inc/
    │   └── ADS1X15.h
    └── Src/
        └── ADS1X15.c
```

Include the header directory in your project and compile the source file as part of your application.

## Tested Environment

The library has been tested with the following setup:

| Component | Details |
|----------|---------|
| Board | STM32 NUCLEO-G071RB |
| MCU | STM32G071RB |
| Framework | STM32 HAL |
| Build System | CMake |
| IDE | Visual Studio Code |
| Project Generator | STM32CubeMX |

Although validated on the STM32 NUCLEO-G071RB, the library is designed to be portable across STM32 devices that use the STM32 HAL and an I²C peripheral.
