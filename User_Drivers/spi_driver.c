#include "spi_driver.h"

static SPI_DriverStatus_t result(HAL_StatusTypeDef status)
{
    switch (status) {
        case HAL_OK:      return SPI_DRIVER_OK;
        case HAL_BUSY:    return SPI_DRIVER_BUSY;
        case HAL_TIMEOUT: return SPI_DRIVER_TIMEOUT;
        default:          return SPI_DRIVER_ERROR;
    }
}

SPI_DriverStatus_t SPI_Driver_Transmit(SPI_HandleTypeDef *hspi,
                                       uint8_t *data,
                                       uint16_t size,
                                       uint32_t timeout)
{
    if (!hspi || !data || !size) return SPI_DRIVER_ERROR;
    return result(HAL_SPI_Transmit(hspi, data, size, timeout));
}

SPI_DriverStatus_t SPI_Driver_Receive(SPI_HandleTypeDef *hspi,
                                      uint8_t *data,
                                      uint16_t size,
                                      uint32_t timeout)
{
    if (!hspi || !data || !size) return SPI_DRIVER_ERROR;
    return result(HAL_SPI_Receive(hspi, data, size, timeout));
}

SPI_DriverStatus_t SPI_Driver_TransmitReceive(SPI_HandleTypeDef *hspi,
                                              uint8_t *tx_data,
                                              uint8_t *rx_data,
                                              uint16_t size,
                                              uint32_t timeout)
{
    if (!hspi || !tx_data || !rx_data || !size) return SPI_DRIVER_ERROR;
    return result(HAL_SPI_TransmitReceive(hspi, tx_data, rx_data, size, timeout));
}

void SPI_Driver_CS_Low(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    if (GPIOx && GPIO_Pin)
    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, GPIO_PIN_RESET);
}

void SPI_Driver_CS_High(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    if (GPIOx && GPIO_Pin)
    HAL_GPIO_WritePin(GPIOx, GPIO_Pin, GPIO_PIN_SET);
}
