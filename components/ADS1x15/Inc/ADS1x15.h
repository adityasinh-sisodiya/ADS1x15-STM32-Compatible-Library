/*
 * ADS1115.h
 *
 * Created on: Jul 8, 2026
 * Author: Adityasinh Sisodiya
 */

#ifndef INC_ADS1x15_H_
#define INC_ADS1x15_H_

#include "main.h"
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*==============================================================================
 * Library Version
 *============================================================================*/

#define ADS1X15_LIB_VERSION "1.0.0_STM32"

/*==============================================================================
 * Device I2C Addresses
 *============================================================================*/

#define ADS1015_ADDRESS 0x48
#define ADS1115_ADDRESS 0x48

/*==============================================================================
 * Error Codes
 *============================================================================*/

#define ADS1X15_OK 0

#define ADS1X15_INVALID_VOLTAGE -100
#define ADS1X15_ERROR_TIMEOUT -101
#define ADS1X15_ERROR_I2C -102

#define ADS1X15_INVALID_GAIN 0xFF
#define ADS1X15_INVALID_MODE 0xFE

/*==============================================================================
 * Operating Modes
 *============================================================================*/

#define ADS1X15_MODE_CONTINUOUS 0x00
#define ADS1X15_MODE_SINGLE 0x01

/*==============================================================================
 * Data Rate
 *============================================================================*/

#define ADS1X15_DATARATE_0 0x00
#define ADS1X15_DATARATE_1 0x01
#define ADS1X15_DATARATE_2 0x02
#define ADS1X15_DATARATE_3 0x03
#define ADS1X15_DATARATE_4 0x04
#define ADS1X15_DATARATE_5 0x05
#define ADS1X15_DATARATE_6 0x06
#define ADS1X15_DATARATE_7 0x07

/*==============================================================================
 * PGA Gain Settings
 *============================================================================*/

#define ADS1X15_GAIN_6144MV 0x00
#define ADS1X15_GAIN_4096MV 0x01
#define ADS1X15_GAIN_2048MV 0x02
#define ADS1X15_GAIN_1024MV 0x04
#define ADS1X15_GAIN_0512MV 0x08
#define ADS1X15_GAIN_0256MV 0x10

/*==============================================================================
 * Comparator Settings
 *============================================================================*/

#define ADS1x15_COMP_MODE_TRADITIONAL 0x00
#define ADS1x15_COMP_MODE_WINDOW 0x01

#define ADS1x15_COMP_POL_FALLING_EDGE 0x00
#define ADS1x15_COMP_POL_RISING_EDGE 0x01

#define ADS1x15_COMP_POL_NOLATCH 0x00
#define ADS1x15_COMP_POL_LATCH 0x01

#define ADS1x15_COMP_QUE_CONV_TRIGGER_1 0x00
#define ADS1x15_COMP_QUE_CONV_TRIGGER_2 0x01
#define ADS1x15_COMP_QUE_CONV_TRIGGER_4 0x02
#define ADS1x15_COMP_QUE_CONV_DISABLE 0x03

/*==============================================================================
 * Full Scale Voltage Ranges
 *============================================================================*/

#define ADS1x15_GAIN_6144MV_FSRANGE_V 6.144f
#define ADS1x15_GAIN_4096MV_FSRANGE_V 4.096f
#define ADS1x15_GAIN_2048MV_FSRANGE_V 2.048f
#define ADS1x15_GAIN_1024MV_FSRANGE_V 1.024f
#define ADS1x15_GAIN_0512MV_FSRANGE_V 0.512f
#define ADS1x15_GAIN_0256MV_FSRANGE_V 0.256f

/*==============================================================================
 * Register Addresses
 *============================================================================*/

#define ADS1X15_REG_CONVERT 0x00
#define ADS1X15_REG_CONFIG 0x01
#define ADS1X15_REG_LOW_THRESHOLD 0x02
#define ADS1X15_REG_HIGH_THRESHOLD 0x03

/*==============================================================================
 * Configuration Register Bits
 *============================================================================*/

#define ADS1X15_OS_BUSY 0x0000
#define ADS1X15_OS_NOT_BUSY 0x8000
#define ADS1X15_OS_START_SINGLE 0x8000

#define ADS1X15_MUX_DIFF_0_1 0x0000
#define ADS1X15_MUX_DIFF_0_3 0x1000
#define ADS1X15_MUX_DIFF_1_3 0x2000
#define ADS1X15_MUX_DIFF_2_3 0x3000

#define ADS1X15_READ_0 0x4000
#define ADS1X15_READ_1 0x5000
#define ADS1X15_READ_2 0x6000
#define ADS1X15_READ_3 0x7000

#define ADS1X15_PGA_6_144V 0x0000
#define ADS1X15_PGA_4_096V 0x0200
#define ADS1X15_PGA_2_048V 0x0400
#define ADS1X15_PGA_1_024V 0x0600
#define ADS1X15_PGA_0_512V 0x0800
#define ADS1X15_PGA_0_256V 0x0A00

#define ADS1X15_MODE_CONTINUE 0x0000
#define ADS1X15_MODE_ONCE 0x0100

#define ADS1X15_COMP_MODE_TRADITIONAL 0x0000
#define ADS1X15_COMP_MODE_WINDOW 0x0010

#define ADS1X15_COMP_POL_ACTIV_LOW 0x0000
#define ADS1X15_COMP_POL_ACTIV_HIGH 0x0008

#define ADS1X15_COMP_NON_LATCH 0x0000
#define ADS1X15_COMP_LATCH 0x0004

#define ADS1X15_COMP_QUE_1_CONV 0x0000
#define ADS1X15_COMP_QUE_2_CONV 0x0001
#define ADS1X15_COMP_QUE_4_CONV 0x0002
#define ADS1X15_COMP_QUE_NONE 0x0003

#define ADS1X15_COMPARATOR_OFF 0xFFF7

/*==============================================================================
 * Device Configuration Flags
 *============================================================================*/

#define ADS_CONF_CHAN_1 0x00
#define ADS_CONF_CHAN_4 0x01

#define ADS_CONF_RES_12 0x00
#define ADS_CONF_RES_16 0x04

#define ADS_CONF_NOGAIN 0x00
#define ADS_CONF_GAIN 0x10

#define ADS_CONF_NOCOMP 0x00
#define ADS_CONF_COMP 0x20

/*==============================================================================
 * Device Types
 *============================================================================*/

typedef enum
{
    ADS_DEVICE_1013,
    ADS_DEVICE_1014,
    ADS_DEVICE_1015,
    ADS_DEVICE_1113,
    ADS_DEVICE_1114,
    ADS_DEVICE_1115

} ADS_DeviceType;

/*==============================================================================
 * Device Handle
 *============================================================================*/

typedef struct
{
    I2C_HandleTypeDef *hi2c;

    uint8_t address;
    uint8_t device_type;

    uint8_t config;
    uint8_t maxPorts;
    uint8_t conversionDelay;
    uint8_t bitShift;

    uint16_t gain;
    uint16_t mode;
    uint16_t datarate;

    uint8_t compMode;
    uint8_t compPol;
    uint8_t compLatch;
    uint8_t compQueConvert;

    uint16_t lastRequest;

    int8_t error;

    uint32_t clockSpeed;

} ADS1X15_HandleTypeDef;

/*==============================================================================
 * Core Functions
 *============================================================================*/

void ADS1X15_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address,
    ADS_DeviceType device);

void ADS1X15_Reset(
    ADS1X15_HandleTypeDef *ads);

bool ADS1X15_Begin(
    ADS1X15_HandleTypeDef *ads);

bool ADS1X15_IsConnected(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Gain Functions
 *============================================================================*/

void ADS1X15_SetGain(
    ADS1X15_HandleTypeDef *ads,
    uint8_t gain);

uint8_t ADS1X15_GetGain(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Voltage Functions
 *============================================================================*/

float ADS1X15_ToVoltage(
    ADS1X15_HandleTypeDef *ads,
    float value);

float ADS1X15_GetMaxVoltage(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Mode Functions
 *============================================================================*/

void ADS1X15_SetMode(
    ADS1X15_HandleTypeDef *ads,
    uint8_t mode);

uint8_t ADS1X15_GetMode(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Data Rate Functions
 *============================================================================*/

void ADS1X15_SetDataRate(
    ADS1X15_HandleTypeDef *ads,
    uint8_t dataRate);

uint8_t ADS1X15_GetDataRate(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * ADC Functions
 *============================================================================*/

int16_t ADS1X15_ReadADC(
    ADS1X15_HandleTypeDef *ads,
    uint8_t pin);

int16_t ADS1X15_ReadADC_Differential_0_1(
    ADS1X15_HandleTypeDef *ads);

int16_t ADS1X15_GetValue(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_RequestADC(
    ADS1X15_HandleTypeDef *ads,
    uint8_t pin);

void ADS1X15_RequestADC_Differential_0_1(
    ADS1X15_HandleTypeDef *ads);

bool ADS1X15_IsBusy(
    ADS1X15_HandleTypeDef *ads);

bool ADS1X15_IsReady(
    ADS1X15_HandleTypeDef *ads);

uint8_t ADS1X15_LastRequest(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Comparator Functions
 *============================================================================*/

void ADS1X15_SetComparatorMode(
    ADS1X15_HandleTypeDef *ads,
    uint8_t mode);

uint8_t ADS1X15_GetComparatorMode(
    ADS1X15_HandleTypeDef *ads);

bool ADS1X15_SetComparatorOff(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetComparatorPolarity(
    ADS1X15_HandleTypeDef *ads,
    uint8_t pol);

uint8_t ADS1X15_GetComparatorPolarity(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetComparatorLatch(
    ADS1X15_HandleTypeDef *ads,
    uint8_t latch);

uint8_t ADS1X15_GetComparatorLatch(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetComparatorQueConvert(
    ADS1X15_HandleTypeDef *ads,
    uint8_t mode);

uint8_t ADS1X15_GetComparatorQueConvert(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetComparatorThresholdLow(
    ADS1X15_HandleTypeDef *ads,
    int16_t lo);

int16_t ADS1X15_GetComparatorThresholdLow(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetComparatorThresholdHigh(
    ADS1X15_HandleTypeDef *ads,
    int16_t hi);

int16_t ADS1X15_GetComparatorThresholdHigh(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Utility Functions
 *============================================================================*/

int8_t ADS1X15_GetError(
    ADS1X15_HandleTypeDef *ads);

void ADS1X15_SetWireClock(
    ADS1X15_HandleTypeDef *ads,
    uint32_t clockSpeed);

uint32_t ADS1X15_GetWireClock(
    ADS1X15_HandleTypeDef *ads);

uint16_t ADS1X15_GetMaxRegValue(
    ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * Device Initialization Functions
 *============================================================================*/

void ADS1013_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

void ADS1014_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

void ADS1015_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

void ADS1113_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

void ADS1114_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

void ADS1115_Init(
    ADS1X15_HandleTypeDef *ads,
    I2C_HandleTypeDef *hi2c,
    uint8_t address);

/*==============================================================================
 * ADS1015 Differential Functions
 *============================================================================*/

int16_t ADS1015_ReadADC_Differential_0_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1015_ReadADC_Differential_1_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1015_ReadADC_Differential_2_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1015_ReadADC_Differential_0_2(ADS1X15_HandleTypeDef *ads);
int16_t ADS1015_ReadADC_Differential_1_2(ADS1X15_HandleTypeDef *ads);

void ADS1015_RequestADC_Differential_0_3(ADS1X15_HandleTypeDef *ads);
void ADS1015_RequestADC_Differential_1_3(ADS1X15_HandleTypeDef *ads);
void ADS1015_RequestADC_Differential_2_3(ADS1X15_HandleTypeDef *ads);

/*==============================================================================
 * ADS1115 Differential Functions
 *============================================================================*/

int16_t ADS1115_ReadADC_Differential_0_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1115_ReadADC_Differential_1_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1115_ReadADC_Differential_2_3(ADS1X15_HandleTypeDef *ads);
int16_t ADS1115_ReadADC_Differential_0_2(ADS1X15_HandleTypeDef *ads);
int16_t ADS1115_ReadADC_Differential_1_2(ADS1X15_HandleTypeDef *ads);

void ADS1115_RequestADC_Differential_0_3(ADS1X15_HandleTypeDef *ads);
void ADS1115_RequestADC_Differential_1_3(ADS1X15_HandleTypeDef *ads);
void ADS1115_RequestADC_Differential_2_3(ADS1X15_HandleTypeDef *ads);

#endif /* INC_ADS1x15_H_ */