#include "i2c_driver.h"

static I2C_DriverStatus_t result(HAL_StatusTypeDef status)
{
    switch (status) {
        case HAL_OK:      return I2C_DRIVER_OK;
        case HAL_BUSY:    return I2C_DRIVER_BUSY;
        case HAL_TIMEOUT: return I2C_DRIVER_TIMEOUT;
        default:          return I2C_DRIVER_ERROR;
    }
}

I2C_DriverStatus_t I2C_Driver_MasterTransmit(I2C_HandleTypeDef *hi2c,
                                             uint16_t device_address,
                                             uint8_t *data,
                                             uint16_t size,
                                             uint32_t timeout)
{
    if (!hi2c || !data || !size) return I2C_DRIVER_ERROR;
    return result(HAL_I2C_Master_Transmit(hi2c, device_address, data, size, timeout));
}

I2C_DriverStatus_t I2C_Driver_MasterReceive(I2C_HandleTypeDef *hi2c,
                                            uint16_t device_address,
                                            uint8_t *data,
                                            uint16_t size,
                                            uint32_t timeout)
{
    if (!hi2c || !data || !size) return I2C_DRIVER_ERROR;
    return result(HAL_I2C_Master_Receive(hi2c, device_address, data, size, timeout));
}

I2C_DriverStatus_t I2C_Driver_WriteRegister(I2C_HandleTypeDef *hi2c,
                                            uint16_t device_address,
                                            uint16_t register_address,
                                            uint8_t *data,
                                            uint16_t size,
                                            uint32_t timeout)
{
    if (!hi2c || !data || !size || register_address > 0xffU) return I2C_DRIVER_ERROR;
    return result(HAL_I2C_Mem_Write(hi2c, device_address, register_address, I2C_MEMADD_SIZE_8BIT, data, size, timeout));
}

I2C_DriverStatus_t I2C_Driver_ReadRegister(I2C_HandleTypeDef *hi2c,
                                           uint16_t device_address,
                                           uint16_t register_address,
                                           uint8_t *data,
                                           uint16_t size,
                                           uint32_t timeout)
{
    if (!hi2c || !data || !size || register_address > 0xffU) return I2C_DRIVER_ERROR;
    return result(HAL_I2C_Mem_Read(hi2c, device_address, register_address, I2C_MEMADD_SIZE_8BIT, data, size, timeout));
}
