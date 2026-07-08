
# ADS1X15 STM32 HAL Library

A lightweight STM32 HAL driver for the **Texas Instruments ADS1x15** family of I²C Analog-to-Digital Converters (ADCs). The library provides an easy-to-use API for device initialization, configuration, single-ended and differential measurements, voltage conversion, and comparator management.

---

## Supported Devices

* ADS1013
* ADS1014
* ADS1015
* ADS1113
* ADS1114
* ADS1115

---

## Features

* STM32 HAL-based implementation
* Compatible with STM32CubeIDE
* I²C communication
* Supports ADS101x (12-bit)
* Supports ADS111x (16-bit)
* Single-ended ADC readings
* Differential ADC readings
* Single-shot conversion mode
* Continuous conversion mode
* Configurable data rate
* Programmable Gain Amplifier (PGA)
* Comparator support
* Blocking and non-blocking conversions
* Raw ADC readings
* Voltage conversion helper
* Error handling API
* Portable across STM32 families

---

## Directory Structure

```text
ADS1X15/
├── ADS1X15.h
├── ADS1X15.c
└── README.md
```

---

## Requirements

* STM32 HAL Drivers
* STM32CubeIDE
* I²C peripheral enabled

The library is written using the STM32 HAL and is portable across most STM32 MCU families, including:

* STM32G0
* STM32F0
* STM32F1
* STM32F3
* STM32F4
* STM32L4
* STM32H7

---

## I²C Device Address

The device address depends on the **ADDR** pin configuration.

| ADDR Pin | I²C Address |
| -------- | ------------ |
| GND      | `0x48`     |
| VDD      | `0x49`     |
| SDA      | `0x4A`     |
| SCL      | `0x4B`     |

---

# Quick Start

## Include the Library

```c
#include "ADS1X15.h"
```

---

## Create a Device Handle

```c
ADS1X15_HandleTypeDef ads1115;
```

---

## Initialize the Device

```c
ADS1115_Init(
    &ads1115,
    &hi2c1,
    ADS1115_ADDRESS
);
```

---

## Verify Communication

```c
if (ADS1X15_Begin(&ads1115))
{
    // Device found
}
```

---

# Reading a Single Channel

```c
ADS1X15_SetGain(
    &ads1115,
    ADS1X15_GAIN_4096MV
);

ADS1X15_SetMode(
    &ads1115,
    ADS1X15_MODE_SINGLE
);

ADS1X15_SetDataRate(
    &ads1115,
    ADS1X15_DATARATE_4
);

int16_t raw =
    ADS1X15_ReadADC(&ads1115, 0);

float voltage =
    ADS1X15_ToVoltage(&ads1115, raw);
```

---

# Reading Differential Inputs

Example:

**AIN0 − AIN1**

```c
int16_t raw =
    ADS1X15_ReadADC_Differential_0_1(&ads1115);

float voltage =
    ADS1X15_ToVoltage(&ads1115, raw);
```

Additional differential input APIs:

```c
ADS1X15_ReadADC_Differential_0_3();
ADS1X15_ReadADC_Differential_1_3();
ADS1X15_ReadADC_Differential_2_3();
ADS1X15_ReadADC_Differential_0_2();
ADS1X15_ReadADC_Differential_1_2();
```

---

# Non-Blocking Conversion

Request a conversion:

```c
ADS1X15_RequestADC(&ads1115, 0);
```

Wait until conversion completes:

```c
while (ADS1X15_IsBusy(&ads1115));
```

Read the result:

```c
int16_t value =
    ADS1X15_GetValue(&ads1115);
```

---

# Gain Settings

| Macro                   | Full Scale Range |
| ----------------------- | ---------------- |
| `ADS1X15_GAIN_6144MV` | ±6.144 V        |
| `ADS1X15_GAIN_4096MV` | ±4.096 V        |
| `ADS1X15_GAIN_2048MV` | ±2.048 V        |
| `ADS1X15_GAIN_1024MV` | ±1.024 V        |
| `ADS1X15_GAIN_0512MV` | ±0.512 V        |
| `ADS1X15_GAIN_0256MV` | ±0.256 V        |

Example:

```c
ADS1X15_SetGain(
    &ads1115,
    ADS1X15_GAIN_2048MV
);
```

---

# Operating Modes

### Single-Shot Mode

```c
ADS1X15_SetMode(
    &ads1115,
    ADS1X15_MODE_SINGLE
);
```

### Continuous Mode

```c
ADS1X15_SetMode(
    &ads1115,
    ADS1X15_MODE_CONTINUOUS
);
```

---

# Data Rate

```c
ADS1X15_SetDataRate(
    &ads1115,
    ADS1X15_DATARATE_0
);

// ...

ADS1X15_SetDataRate(
    &ads1115,
    ADS1X15_DATARATE_7
);
```

> **Note:** The actual samples per second (SPS) depend on the selected ADS1x15 device.

---

# Voltage Conversion

Convert a raw ADC reading into volts.

```c
float voltage =
    ADS1X15_ToVoltage(&ads1115, raw);
```

Retrieve the currently configured full-scale voltage:

```c
float fs =
    ADS1X15_GetMaxVoltage(&ads1115);
```

---

# Comparator Functions

Configure the built-in comparator.

```c
ADS1X15_SetComparatorMode();
ADS1X15_SetComparatorPolarity();
ADS1X15_SetComparatorLatch();
ADS1X15_SetComparatorQueConvert();
ADS1X15_SetComparatorThresholdLow();
ADS1X15_SetComparatorThresholdHigh();
```

Disable the comparator:

```c
ADS1X15_SetComparatorOff();
```

---

# Error Handling

Retrieve the last library error:

```c
int8_t err =
    ADS1X15_GetError(&ads1115);
```

### Error Codes

| Error                       | Description               |
| --------------------------- | ------------------------- |
| `ADS1X15_OK`              | No error                  |
| `ADS1X15_ERROR_I2C`       | I²C communication failed |
| `ADS1X15_ERROR_TIMEOUT`   | Conversion timeout        |
| `ADS1X15_INVALID_GAIN`    | Invalid gain selected     |
| `ADS1X15_INVALID_MODE`    | Invalid operating mode    |
| `ADS1X15_INVALID_VOLTAGE` | Voltage conversion error  |

---

# API Reference

## Initialization

```c
ADS1X15_Init();
ADS1013_Init();
ADS1014_Init();
ADS1015_Init();
ADS1113_Init();
ADS1114_Init();
ADS1115_Init();
```

---

## ADC Operations

```c
ADS1X15_ReadADC();
ADS1X15_RequestADC();
ADS1X15_GetValue();
ADS1X15_IsBusy();
ADS1X15_IsReady();
```

---

## Differential Measurements

```c
ADS1X15_ReadADC_Differential_0_1();
ADS1X15_ReadADC_Differential_0_3();
ADS1X15_ReadADC_Differential_1_3();
ADS1X15_ReadADC_Differential_2_3();
ADS1X15_ReadADC_Differential_0_2();
ADS1X15_ReadADC_Differential_1_2();
```

---

## Configuration

```c
ADS1X15_SetGain();
ADS1X15_SetMode();
ADS1X15_SetDataRate();

ADS1X15_GetGain();
ADS1X15_GetMode();
ADS1X15_GetDataRate();
```

---

## Utility Functions

```c
ADS1X15_ToVoltage();
ADS1X15_GetMaxVoltage();
ADS1X15_IsConnected();
ADS1X15_GetError();
```

---

# Complete Example

```c
#include "ADS1X15.h"

ADS1X15_HandleTypeDef ads1115;

ADS1115_Init(
    &ads1115,
    &hi2c1,
    ADS1115_ADDRESS
);

if (ADS1X15_Begin(&ads1115))
{
    ADS1X15_SetGain(
        &ads1115,
        ADS1X15_GAIN_4096MV
    );

    ADS1X15_SetMode(
        &ads1115,
        ADS1X15_MODE_SINGLE
    );

    ADS1X15_SetDataRate(
        &ads1115,
        ADS1X15_DATARATE_4
    );

    int16_t raw =
        ADS1X15_ReadADC(&ads1115, 0);

    float voltage =
        ADS1X15_ToVoltage(
            &ads1115,
            raw
        );
}
```

---

# License

This project is released under an open-source license. You are free to use, modify, and distribute it in both commercial and non-commercial STM32 projects.

---

# Version

**Current Version:** `1.0.0_STM32`
