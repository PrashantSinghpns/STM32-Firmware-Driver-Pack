#include "adc_driver.h"
#include <math.h>

static ADC_DriverStatus_t result(HAL_StatusTypeDef status)
{
    switch (status) {
        case HAL_OK:      return ADC_DRIVER_OK;
        case HAL_BUSY:    return ADC_DRIVER_BUSY;
        case HAL_TIMEOUT: return ADC_DRIVER_TIMEOUT;
        default:          return ADC_DRIVER_ERROR;
    }
}

ADC_DriverStatus_t ADC_Driver_Start(ADC_HandleTypeDef *hadc)
{
    if (!hadc) return ADC_DRIVER_ERROR;
    return result(HAL_ADC_Start(hadc));
}

ADC_DriverStatus_t ADC_Driver_Stop(ADC_HandleTypeDef *hadc)
{
    if (!hadc) return ADC_DRIVER_ERROR;
    return result(HAL_ADC_Stop(hadc));
}

ADC_DriverStatus_t ADC_Driver_ReadPolling(ADC_HandleTypeDef *hadc,
                                          uint32_t *adc_value,
                                          uint32_t timeout)
{
    if (!hadc || !adc_value) return ADC_DRIVER_ERROR;
    HAL_StatusTypeDef status = HAL_ADC_Start(hadc);
    if (status != HAL_OK) return result(status);

    status = HAL_ADC_PollForConversion(hadc, timeout);
    uint32_t sample = 0;
    if (status == HAL_OK) sample = HAL_ADC_GetValue(hadc);
    HAL_StatusTypeDef stopped = HAL_ADC_Stop(hadc);
    if (status != HAL_OK) return result(status);
    if (stopped != HAL_OK) return result(stopped);
    *adc_value = sample;
    return ADC_DRIVER_OK;
}

float ADC_Driver_ConvertToVoltage(uint32_t adc_value,
                                  float reference_voltage,
                                  uint32_t adc_resolution)
{
    if (!isfinite(reference_voltage) || reference_voltage <= 0.0f ||
        adc_resolution == 0 || adc_resolution > 32) return NAN;
    uint32_t full_scale = UINT32_MAX >> (32U - adc_resolution);
    if (adc_value > full_scale) return NAN;
    return ((float)adc_value / (float)full_scale) * reference_voltage;
}
