#include "adc_driver.h"

static uint32_t samples[64];

HAL_StatusTypeDef start_stream(ADC_HandleTypeDef *adc)
{
    if (!adc || !adc->DMA_Handle) return HAL_ERROR;
    return HAL_ADC_Start_DMA(adc, samples, 64);
}

void HAL_ADC_ConvHalfCpltCallback(ADC_HandleTypeDef *adc)
{
    if (adc->Instance == ADC1) {
        // Signal the consumer for samples[0..31] here.
    }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *adc)
{
    if (adc->Instance == ADC1) {
        // Signal the consumer for samples[32..63] here.
    }
}
