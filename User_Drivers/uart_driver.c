#include "uart_driver.h"
#include <string.h>

static UART_DriverStatus_t result(HAL_StatusTypeDef status)
{
    switch (status) {
        case HAL_OK:      return UART_DRIVER_OK;
        case HAL_BUSY:    return UART_DRIVER_BUSY;
        case HAL_TIMEOUT: return UART_DRIVER_TIMEOUT;
        default:          return UART_DRIVER_ERROR;
    }
}

UART_DriverStatus_t UART_Driver_Transmit(UART_HandleTypeDef *huart,
                                         uint8_t *data,
                                         uint16_t size,
                                         uint32_t timeout)
{
    if (!huart || !data || !size) return UART_DRIVER_ERROR;
    return result(HAL_UART_Transmit(huart, data, size, timeout));
}

UART_DriverStatus_t UART_Driver_Receive(UART_HandleTypeDef *huart,
                                        uint8_t *data,
                                        uint16_t size,
                                        uint32_t timeout)
{
    if (!huart || !data || !size) return UART_DRIVER_ERROR;
    return result(HAL_UART_Receive(huart, data, size, timeout));
}

UART_DriverStatus_t UART_Driver_Print(UART_HandleTypeDef *huart,
                                      const char *message)
{
    if (!huart || !message) return UART_DRIVER_ERROR;
    size_t length = strlen(message);
    if (length > UINT16_MAX) return UART_DRIVER_ERROR;
    if (!length) return UART_DRIVER_OK;
    return UART_Driver_Transmit(huart, (uint8_t *)message, (uint16_t)length, 1000U);
}
