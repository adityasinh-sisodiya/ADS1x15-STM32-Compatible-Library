/*
 * ADS1115.c
 *
 * Created on: Jul 8, 2026
 * Author: Firmware Team
 */

#include "ADS1x15.h"
#include <math.h>

/*==============================================================================
 * Private Definitions
 *============================================================================*/

#define ADS1015_CONVERSION_DELAY 1
#define ADS1115_CONVERSION_DELAY 8

/*==============================================================================
 * Private Function Prototypes
 *============================================================================*/

static int16_t _readADC(ADS1X15_HandleTypeDef *ads, uint16_t readmode);
static void _requestADC(ADS1X15_HandleTypeDef *ads, uint16_t readmode);
static bool _writeRegister(ADS1X15_HandleTypeDef *ads,
                           uint8_t address,
                           uint8_t reg,
                           uint16_t value);
static uint16_t _readRegister(ADS1X15_HandleTypeDef *ads,
                              uint8_t address,
                              uint8_t reg);
static uint32_t _getTick(void);

/*==============================================================================
 * Private Functions
 *============================================================================*/

static uint32_t _getTick(void)
{
    return HAL_GetTick();
}

static bool _writeRegister(ADS1X15_HandleTypeDef *ads,
                           uint8_t address,
                           uint8_t reg,
                           uint16_t value)
{
    uint8_t data[3];

    data[0] = reg;
    data[1] = (uint8_t)(value >> 8);
    data[2] = (uint8_t)(value & 0xFF);

    HAL_StatusTypeDef status =
        HAL_I2C_Master_Transmit(
            ads->hi2c,
            address << 1,
            data,
            3,
            100);

    if (status != HAL_OK)
    {
        ads->error = ADS1X15_ERROR_I2C;
        return false;
    }

    return true;
}

static uint16_t _readRegister(ADS1X15_HandleTypeDef *ads,
                              uint8_t address,
                              uint8_t reg)
{
    uint8_t data[2];

    HAL_StatusTypeDef status =
        HAL_I2C_Master_Transmit(
            ads->hi2c,
            address << 1,
            &reg,
            1,
            100);

    if (status != HAL_OK)
    {
        ads->error = ADS1X15_ERROR_I2C;
        return 0;
    }

    status =
        HAL_I2C_Master_Receive(
            ads->hi2c,
            address << 1,
            data,
            2,
            100);

    if (status != HAL_OK)
    {
        ads->error = ADS1X15_ERROR_I2C;
        return 0;
    }

    return ((uint16_t)data[0] << 8) | data[1];
}

static void _requestADC(ADS1X15_HandleTypeDef *ads,
                        uint16_t readmode)
{
    uint16_t config = ADS1X15_OS_START_SINGLE;

    config |= readmode;
    config |= ads->gain;
    config |= ads->mode;
    config |= ads->datarate;

    if (ads->compMode)
    {
        config |= ADS1X15_COMP_MODE_WINDOW;
    }
    else
    {
        config |= ADS1X15_COMP_MODE_TRADITIONAL;
    }

    if (ads->compPol)
    {
        config |= ADS1X15_COMP_POL_ACTIV_HIGH;
    }
    else
    {
        config |= ADS1X15_COMP_POL_ACTIV_LOW;
    }

    if (ads->compLatch)
    {
        config |= ADS1X15_COMP_LATCH;
    }
    else
    {
        config |= ADS1X15_COMP_NON_LATCH;
    }

    config |= ads->compQueConvert;

    _writeRegister(
        ads,
        ads->address,
        ADS1X15_REG_CONFIG,
        config);

    ads->lastRequest = readmode;
}

static int16_t _readADC(ADS1X15_HandleTypeDef *ads,
                        uint16_t readmode)
{
    _requestADC(ads, readmode);

    if (ads->mode == ADS1X15_MODE_ONCE)
    {
        uint32_t start = _getTick();
        uint8_t timeout = (128 >> (ads->datarate >> 5)) + 10;

        while (ADS1X15_IsBusy(ads))
        {
            if ((_getTick() - start) > timeout)
            {
                ads->error = ADS1X15_ERROR_TIMEOUT;
                return ADS1X15_ERROR_TIMEOUT;
            }
        }
    }
    else
    {
        HAL_Delay(ads->conversionDelay);
    }

    return ADS1X15_GetValue(ads);
}

/*==============================================================================
 * Public Functions
 *============================================================================*/

void ADS1X15_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address,
                  ADS_DeviceType device)
{
    ads->hi2c = hi2c;
    ads->address = address;
    ads->device_type = device;

    ads->clockSpeed = 100000;
    ads->error = ADS1X15_OK;
    ads->lastRequest = 0xFFFF;

    /*----------------------------------------------------------
     * Configure device-specific parameters
     *---------------------------------------------------------*/

    switch (device)
    {
    case ADS_DEVICE_1013:

        ads->config = ADS_CONF_NOCOMP |
                      ADS_CONF_NOGAIN |
                      ADS_CONF_RES_12 |
                      ADS_CONF_CHAN_1;

        ads->conversionDelay = ADS1015_CONVERSION_DELAY;
        ads->bitShift = 4;
        ads->maxPorts = 1;
        ads->gain = ADS1X15_PGA_2_048V;
        break;

    case ADS_DEVICE_1014:

        ads->config = ADS_CONF_COMP |
                      ADS_CONF_GAIN |
                      ADS_CONF_RES_12 |
                      ADS_CONF_CHAN_1;

        ads->conversionDelay = ADS1015_CONVERSION_DELAY;
        ads->bitShift = 4;
        ads->maxPorts = 1;
        break;

    case ADS_DEVICE_1015:

        ads->config = ADS_CONF_COMP |
                      ADS_CONF_GAIN |
                      ADS_CONF_RES_12 |
                      ADS_CONF_CHAN_4;

        ads->conversionDelay = ADS1015_CONVERSION_DELAY;
        ads->bitShift = 4;
        ads->maxPorts = 4;
        break;

    case ADS_DEVICE_1113:

        ads->config = ADS_CONF_NOCOMP |
                      ADS_CONF_NOGAIN |
                      ADS_CONF_RES_16 |
                      ADS_CONF_CHAN_1;

        ads->conversionDelay = ADS1115_CONVERSION_DELAY;
        ads->bitShift = 0;
        ads->maxPorts = 1;
        ads->gain = ADS1X15_PGA_2_048V;
        break;

    case ADS_DEVICE_1114:

        ads->config = ADS_CONF_COMP |
                      ADS_CONF_GAIN |
                      ADS_CONF_RES_16 |
                      ADS_CONF_CHAN_1;

        ads->conversionDelay = ADS1115_CONVERSION_DELAY;
        ads->bitShift = 0;
        ads->maxPorts = 1;
        break;

    case ADS_DEVICE_1115:

        ads->config = ADS_CONF_COMP |
                      ADS_CONF_GAIN |
                      ADS_CONF_RES_16 |
                      ADS_CONF_CHAN_4;

        ads->conversionDelay = ADS1115_CONVERSION_DELAY;
        ads->bitShift = 0;
        ads->maxPorts = 4;
        break;
    }

    ADS1X15_Reset(ads);
}

/*==============================================================================
 * Reset Device Configuration
 *============================================================================*/

void ADS1X15_Reset(ADS1X15_HandleTypeDef *ads)
{
    ADS1X15_SetGain(ads, 0);
    ADS1X15_SetMode(ads, 1);
    ADS1X15_SetDataRate(ads, 4);

    ads->compMode = 0;
    ads->compPol = 1;
    ads->compLatch = 0;
    ads->compQueConvert = 3;

    ads->lastRequest = 0xFFFF;
}

/*==============================================================================
 * Initialize Device
 *============================================================================*/

bool ADS1X15_Begin(ADS1X15_HandleTypeDef *ads)
{
    if ((ads->address < 0x48) || (ads->address > 0x4B))
    {
        return false;
    }

    if (ads->hi2c == NULL)
    {
        return false;
    }

    if (!ADS1X15_IsConnected(ads))
    {
        return false;
    }

    return true;
}

/*==============================================================================
 * Check Device Connection
 *============================================================================*/

bool ADS1X15_IsConnected(ADS1X15_HandleTypeDef *ads)
{
    if (ads->hi2c == NULL)
    {
        return false;
    }

    HAL_StatusTypeDef status =
        HAL_I2C_IsDeviceReady(
            ads->hi2c,
            ads->address << 1,
            2,
            100);

    return (status == HAL_OK);
}

/*==============================================================================
 * Gain Functions
 *============================================================================*/

void ADS1X15_SetGain(ADS1X15_HandleTypeDef *ads, uint8_t gain)
{
    if (!(ads->config & ADS_CONF_GAIN))
    {
        gain = 0;
    }

    switch (gain)
    {
    default:
    case 0:
        ads->gain = ADS1X15_PGA_6_144V;
        break;

    case 1:
        ads->gain = ADS1X15_PGA_4_096V;
        break;

    case 2:
        ads->gain = ADS1X15_PGA_2_048V;
        break;

    case 4:
        ads->gain = ADS1X15_PGA_1_024V;
        break;

    case 8:
        ads->gain = ADS1X15_PGA_0_512V;
        break;

    case 16:
        ads->gain = ADS1X15_PGA_0_256V;
        break;
    }
}

uint8_t ADS1X15_GetGain(ADS1X15_HandleTypeDef *ads)
{
    if (!(ads->config & ADS_CONF_GAIN))
    {
        return 0;
    }

    switch (ads->gain)
    {
    case ADS1X15_PGA_6_144V:
        return 0;

    case ADS1X15_PGA_4_096V:
        return 1;

    case ADS1X15_PGA_2_048V:
        return 2;

    case ADS1X15_PGA_1_024V:
        return 4;

    case ADS1X15_PGA_0_512V:
        return 8;

    case ADS1X15_PGA_0_256V:
        return 16;
    }

    ads->error = ADS1X15_INVALID_GAIN;
    return ads->error;
}

/*==============================================================================
 * Voltage Functions
 *============================================================================*/

float ADS1X15_ToVoltage(ADS1X15_HandleTypeDef *ads, float value)
{
    if (value == 0)
    {
        return 0;
    }

    float volts = ADS1X15_GetMaxVoltage(ads);

    if (volts < 0)
    {
        return volts;
    }

    volts *= value;

    if (ads->config & ADS_CONF_RES_16)
    {
        /* volts / 32767 */
        volts *= 3.0518509475997e-5f;
    }
    else
    {
        /* volts / 2047 */
        volts *= 4.8851978505129e-4f;
    }

    return volts;
}

float ADS1X15_GetMaxVoltage(ADS1X15_HandleTypeDef *ads)
{
    switch (ads->gain)
    {
    case ADS1X15_PGA_6_144V:
        return ADS1x15_GAIN_6144MV_FSRANGE_V;

    case ADS1X15_PGA_4_096V:
        return ADS1x15_GAIN_4096MV_FSRANGE_V;

    case ADS1X15_PGA_2_048V:
        return ADS1x15_GAIN_2048MV_FSRANGE_V;

    case ADS1X15_PGA_1_024V:
        return ADS1x15_GAIN_1024MV_FSRANGE_V;

    case ADS1X15_PGA_0_512V:
        return ADS1x15_GAIN_0512MV_FSRANGE_V;

    case ADS1X15_PGA_0_256V:
        return ADS1x15_GAIN_0256MV_FSRANGE_V;
    }

    ads->error = ADS1X15_INVALID_VOLTAGE;
    return ads->error;
}

/*==============================================================================
 * Mode Functions
 *============================================================================*/

void ADS1X15_SetMode(ADS1X15_HandleTypeDef *ads, uint8_t mode)
{
    switch (mode)
    {
    case 0:
        ads->mode = ADS1X15_MODE_CONTINUE;
        break;

    default:
    case 1:
        ads->mode = ADS1X15_MODE_ONCE;
        break;
    }
}

uint8_t ADS1X15_GetMode(ADS1X15_HandleTypeDef *ads)
{
    switch (ads->mode)
    {
    case ADS1X15_MODE_CONTINUE:
        return 0;

    case ADS1X15_MODE_ONCE:
        return 1;
    }

    ads->error = ADS1X15_INVALID_MODE;
    return ads->error;
}

/*==============================================================================
 * Data Rate Functions
 *============================================================================*/

void ADS1X15_SetDataRate(ADS1X15_HandleTypeDef *ads, uint8_t dataRate)
{
    ads->datarate = dataRate;

    if (ads->datarate > 7)
    {
        ads->datarate = 4;
    }

    ads->datarate <<= 5;
}

uint8_t ADS1X15_GetDataRate(ADS1X15_HandleTypeDef *ads)
{
    return (ads->datarate >> 5) & 0x07;
}

/*==============================================================================
 * ADC Functions
 *============================================================================*/

int16_t ADS1X15_ReadADC(ADS1X15_HandleTypeDef *ads, uint8_t pin)
{
    if (pin >= ads->maxPorts)
    {
        return 0;
    }

    uint16_t mode = ((4 + pin) << 12);

    return _readADC(ads, mode);
}

int16_t ADS1X15_ReadADC_Differential_0_1(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_0_1);
}

int16_t ADS1X15_GetValue(ADS1X15_HandleTypeDef *ads)
{
    int16_t raw =
        _readRegister(
            ads,
            ads->address,
            ADS1X15_REG_CONVERT);

    if (ads->bitShift)
    {
        raw >>= ads->bitShift;
    }

    return raw;
}

void ADS1X15_RequestADC(ADS1X15_HandleTypeDef *ads, uint8_t pin)
{
    if (pin >= ads->maxPorts)
    {
        return;
    }

    uint16_t mode = ((4 + pin) << 12);

    _requestADC(ads, mode);
}

void ADS1X15_RequestADC_Differential_0_1(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_0_1);
}

bool ADS1X15_IsBusy(ADS1X15_HandleTypeDef *ads)
{
    return !ADS1X15_IsReady(ads);
}

bool ADS1X15_IsReady(ADS1X15_HandleTypeDef *ads)
{
    uint16_t value =
        _readRegister(
            ads,
            ads->address,
            ADS1X15_REG_CONFIG);

    return ((value & ADS1X15_OS_NOT_BUSY) > 0);
}

uint8_t ADS1X15_LastRequest(ADS1X15_HandleTypeDef *ads)
{
    switch (ads->lastRequest)
    {
    case ADS1X15_READ_0:
        return 0x00;

    case ADS1X15_READ_1:
        return 0x01;

    case ADS1X15_READ_2:
        return 0x02;

    case ADS1X15_READ_3:
        return 0x03;

    case ADS1X15_MUX_DIFF_0_1:
        return 0x10;

    case ADS1X15_MUX_DIFF_0_3:
        return 0x30;

    case ADS1X15_MUX_DIFF_1_3:
        return 0x31;

    case ADS1X15_MUX_DIFF_2_3:
        return 0x32;
    }

    return 0xFF;
}

/*==============================================================================
 * Comparator Functions
 *============================================================================*/

void ADS1X15_SetComparatorMode(ADS1X15_HandleTypeDef *ads,
                               uint8_t mode)
{
    ads->compMode = (mode == 0) ? 0 : 1;
}

uint8_t ADS1X15_GetComparatorMode(ADS1X15_HandleTypeDef *ads)
{
    return ads->compMode;
}

bool ADS1X15_SetComparatorOff(ADS1X15_HandleTypeDef *ads)
{
    uint16_t config =
        _readRegister(
            ads,
            ads->address,
            ADS1X15_REG_CONFIG);

    config &= ADS1X15_COMPARATOR_OFF;

    return _writeRegister(
        ads,
        ads->address,
        ADS1X15_REG_CONFIG,
        config);
}

void ADS1X15_SetComparatorPolarity(ADS1X15_HandleTypeDef *ads,
                                   uint8_t pol)
{
    ads->compPol = (pol == 0) ? 0 : 1;
}

uint8_t ADS1X15_GetComparatorPolarity(ADS1X15_HandleTypeDef *ads)
{
    return ads->compPol;
}

void ADS1X15_SetComparatorLatch(ADS1X15_HandleTypeDef *ads,
                                uint8_t latch)
{
    ads->compLatch = (latch == 0) ? 0 : 1;
}

uint8_t ADS1X15_GetComparatorLatch(ADS1X15_HandleTypeDef *ads)
{
    return ads->compLatch;
}

void ADS1X15_SetComparatorQueConvert(ADS1X15_HandleTypeDef *ads,
                                     uint8_t mode)
{
    ads->compQueConvert = (mode < 3) ? mode : 3;
}

uint8_t ADS1X15_GetComparatorQueConvert(ADS1X15_HandleTypeDef *ads)
{
    return ads->compQueConvert;
}

void ADS1X15_SetComparatorThresholdLow(ADS1X15_HandleTypeDef *ads,
                                       int16_t lo)
{
    _writeRegister(
        ads,
        ads->address,
        ADS1X15_REG_LOW_THRESHOLD,
        lo);
}

int16_t ADS1X15_GetComparatorThresholdLow(ADS1X15_HandleTypeDef *ads)
{
    return _readRegister(
        ads,
        ads->address,
        ADS1X15_REG_LOW_THRESHOLD);
}

void ADS1X15_SetComparatorThresholdHigh(ADS1X15_HandleTypeDef *ads,
                                        int16_t hi)
{
    _writeRegister(
        ads,
        ads->address,
        ADS1X15_REG_HIGH_THRESHOLD,
        hi);
}

int16_t ADS1X15_GetComparatorThresholdHigh(ADS1X15_HandleTypeDef *ads)
{
    return _readRegister(
        ads,
        ads->address,
        ADS1X15_REG_HIGH_THRESHOLD);
}

/*==============================================================================
 * Utility Functions
 *============================================================================*/

int8_t ADS1X15_GetError(ADS1X15_HandleTypeDef *ads)
{
    int8_t rv = ads->error;

    ads->error = ADS1X15_OK;

    return rv;
}

void ADS1X15_SetWireClock(ADS1X15_HandleTypeDef *ads,
                          uint32_t clockSpeed)
{
    ads->clockSpeed = clockSpeed;

    if (ads->hi2c != NULL)
    {
        /*
         * STM32 HAL does not support changing the I2C peripheral
         * clock after initialization.
         *
         * Reinitialize the I2C peripheral if a different clock
         * speed is required.
         */
    }
}

uint32_t ADS1X15_GetWireClock(ADS1X15_HandleTypeDef *ads)
{
    return ads->clockSpeed;
}

uint16_t ADS1X15_GetMaxRegValue(ADS1X15_HandleTypeDef *ads)
{
    return (ads->config & ADS_CONF_RES_16) ? 32767 : 2047;
}

/*==============================================================================
 * Device-Specific Initialization Functions
 *============================================================================*/

void ADS1013_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1013);
}

void ADS1014_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1014);
}

void ADS1015_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1015);
}

void ADS1113_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1113);
}

void ADS1114_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1114);
}

void ADS1115_Init(ADS1X15_HandleTypeDef *ads,
                  I2C_HandleTypeDef *hi2c,
                  uint8_t address)
{
    ADS1X15_Init(ads, hi2c, address, ADS_DEVICE_1115);
}

/*==============================================================================
 * ADS1015 Differential Functions
 *============================================================================*/

int16_t ADS1015_ReadADC_Differential_0_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_0_3);
}

int16_t ADS1015_ReadADC_Differential_1_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_1_3);
}

int16_t ADS1015_ReadADC_Differential_2_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_2_3);
}

int16_t ADS1015_ReadADC_Differential_0_2(ADS1X15_HandleTypeDef *ads)
{
    return ADS1X15_ReadADC(ads, 0) -
           ADS1X15_ReadADC(ads, 2);
}

int16_t ADS1015_ReadADC_Differential_1_2(ADS1X15_HandleTypeDef *ads)
{
    return ADS1X15_ReadADC(ads, 1) -
           ADS1X15_ReadADC(ads, 2);
}

void ADS1015_RequestADC_Differential_0_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_0_3);
}

void ADS1015_RequestADC_Differential_1_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_1_3);
}

void ADS1015_RequestADC_Differential_2_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_2_3);
}

/*==============================================================================
 * ADS1115 Differential Functions
 *============================================================================*/

int16_t ADS1115_ReadADC_Differential_0_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_0_3);
}

int16_t ADS1115_ReadADC_Differential_1_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_1_3);
}

int16_t ADS1115_ReadADC_Differential_2_3(ADS1X15_HandleTypeDef *ads)
{
    return _readADC(ads, ADS1X15_MUX_DIFF_2_3);
}

int16_t ADS1115_ReadADC_Differential_0_2(ADS1X15_HandleTypeDef *ads)
{
    return ADS1X15_ReadADC(ads, 0) -
           ADS1X15_ReadADC(ads, 2);
}

int16_t ADS1115_ReadADC_Differential_1_2(ADS1X15_HandleTypeDef *ads)
{
    return ADS1X15_ReadADC(ads, 1) -
           ADS1X15_ReadADC(ads, 2);
}

void ADS1115_RequestADC_Differential_0_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_0_3);
}

void ADS1115_RequestADC_Differential_1_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_1_3);
}

void ADS1115_RequestADC_Differential_2_3(ADS1X15_HandleTypeDef *ads)
{
    _requestADC(ads, ADS1X15_MUX_DIFF_2_3);
}