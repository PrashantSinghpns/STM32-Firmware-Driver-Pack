#include "adc_driver.h"

ADC_DriverStatus_t read_volts(ADC_HandleTypeDef *adc, float *volts)
{
    if (!volts) return ADC_DRIVER_ERROR;
    uint32_t raw;
    ADC_DriverStatus_t status = ADC_Driver_ReadPolling(adc, &raw, 50);
    if (status == ADC_DRIVER_OK)
        *volts = ADC_Driver_ConvertToVoltage(raw, 3.3f, 12);
    return status;
}
