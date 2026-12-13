#include <assert.h>
#include <math.h>
#include <stddef.h>
#include "adc_driver.h"
#include "gpio_driver.h"
#include "i2c_driver.h"
#include "spi_driver.h"
#include "uart_driver.h"

HAL_StatusTypeDef bus, start, poll_result, stop_result;
unsigned calls, stops;
GPIO_PinState pin_state;
GPIO_InitTypeDef config;
uint16_t address, reg, width, length;
uint32_t deadline;

static void test_adc(void)
{
    ADC_HandleTypeDef adc = {0};
    uint32_t sample = 99;
    start = HAL_BUSY;
    assert(ADC_Driver_ReadPolling(&adc, &sample, 10) == ADC_DRIVER_BUSY);
    assert(stops == 0);
    start = HAL_OK;
    poll_result = HAL_TIMEOUT;
    assert(ADC_Driver_ReadPolling(&adc, &sample, 10) == ADC_DRIVER_TIMEOUT);
    assert(sample == 99 && stops == 1 && deadline == 10);
    poll_result = HAL_OK;
    stop_result = HAL_ERROR;
    assert(ADC_Driver_ReadPolling(&adc, &sample, 10) == ADC_DRIVER_ERROR);
    assert(sample == 99 && stops == 2);
    stop_result = HAL_OK;
    assert(ADC_Driver_ReadPolling(&adc, &sample, 10) == ADC_DRIVER_OK);
    assert(sample == 1234 && stops == 3);
    assert(ADC_Driver_ConvertToVoltage(4095, 3.3f, 12) == 3.3f);
    assert(ADC_Driver_ConvertToVoltage(UINT32_MAX, 1, 32) == 1);
    assert(isnan(ADC_Driver_ConvertToVoltage(4096, 3.3f, 12)));
    assert(isnan(ADC_Driver_ConvertToVoltage(1, 3.3f, 0)));
    assert(isnan(ADC_Driver_ConvertToVoltage(1, 3.3f, 33)));
}

int main(void)
{
    UART_HandleTypeDef uart = {0};
    SPI_HandleTypeDef spi = {0};
    I2C_HandleTypeDef i2c = {0};
    GPIO_TypeDef port = {0};
    uint8_t data = 0;
    test_adc();
    assert(UART_Driver_Print(&uart, NULL) == UART_DRIVER_ERROR);
    assert(SPI_Driver_TransmitReceive(&spi, &data, NULL, 1, 5) == SPI_DRIVER_ERROR);
    assert(I2C_Driver_ReadRegister(&i2c, 0xd0, 256, &data, 1, 5) == I2C_DRIVER_ERROR);
    assert(UART_Driver_Transmit(&uart, &data, 0, 5) == UART_DRIVER_ERROR);
    assert(calls == 0);
    bus = HAL_TIMEOUT;
    assert(UART_Driver_Print(&uart, "abc") == UART_DRIVER_TIMEOUT);
    assert(length == 3 && deadline == 1000);
    bus = HAL_BUSY;
    assert(SPI_Driver_Receive(&spi, &data, 1, 7) == SPI_DRIVER_BUSY);
    bus = HAL_OK;
    assert(I2C_Driver_ReadRegister(&i2c, 0xd0, 0x75, &data, 1, 50) == I2C_DRIVER_OK);
    assert(address == 0xd0 && reg == 0x75 && width == I2C_MEMADD_SIZE_8BIT);
    assert(length == 1 && deadline == 50 && calls == 3);
    GPIO_Driver_Init(&port, 4, GPIO_DRIVER_MODE_OUTPUT, GPIO_DRIVER_PULLUP, GPIO_DRIVER_SPEED_LOW);
    assert(config.Mode == GPIO_MODE_OUTPUT_PP && config.Pin == 4 && config.Pull == GPIO_PULLUP);
    SPI_Driver_CS_High(&port, 4);
    assert(GPIO_Driver_ReadPin(&port, 4) == GPIO_PIN_SET);
    GPIO_Driver_TogglePin(&port, 4);
    assert(pin_state == GPIO_PIN_RESET);
    return 0;
}
