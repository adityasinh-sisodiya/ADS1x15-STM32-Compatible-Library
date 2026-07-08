# ADS1x15 STM32 HAL Library

A lightweight, easy-to-use STM32 HAL library for the Texas Instruments ADS1x15 family of I²C Analog-to-Digital Converters (ADCs). The library provides support for both 12-bit (ADS101x) and 16-bit (ADS111x) devices with configurable gain, data rate, single-ended and differential inputs, comparator functions, and both blocking and non-blocking conversions.

## Features

- STM32 HAL based
- Compatible with STM32CubeIDE
- Supports ADS1013, ADS1014, ADS1015
- Supports ADS1113, ADS1114, ADS1115
- Single-ended and differential input modes
- Single-shot and continuous conversion modes
- Configurable PGA (Programmable Gain Amplifier)
- Configurable data rate
- Comparator support
- Blocking and non-blocking ADC conversions
- Raw ADC and voltage conversion helpers
- Portable across STM32 families

## Library Location

The library is organized as follows:

```text
components/
└── ADS1x15/
    ├── Inc/
    │   └── ADS1X15.h
    └── Src/
        └── ADS1X15.c
```

Add the following directories to your project's include and source paths:

- `components/ADS1x15/Inc`
- `components/ADS1x15/Src`

## Tested Hardware

This library has been developed and tested using:

- **Board:** STM32 NUCLEO-G071RB
- **MCU:** STM32G071RB
- **IDE:** STM32CubeIDE
- **Framework:** STM32 HAL Drivers

Although tested on the STM32G071RB, the library is designed to be portable and should work with other STM32 families that support the STM32 HAL and an I²C peripheral.

