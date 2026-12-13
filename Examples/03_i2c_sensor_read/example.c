#include "i2c_driver.h"

I2C_DriverStatus_t read_identity(I2C_HandleTypeDef *i2c, uint8_t *id)
{
    return I2C_Driver_ReadRegister(i2c, 0x68U << 1, 0x75, id, 1, 50);
}
