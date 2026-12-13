#include "spi_driver.h"

SPI_DriverStatus_t read_jedec(SPI_HandleTypeDef *spi, GPIO_TypeDef *port,
                              uint16_t pin, uint8_t id[3])
{
    if (!spi || !port || !pin || !id) return SPI_DRIVER_ERROR;
    uint8_t tx[4] = {0x9f, 0, 0, 0};
    uint8_t rx[4] = {0};
    SPI_Driver_CS_Low(port, pin);
    SPI_DriverStatus_t status = SPI_Driver_TransmitReceive(spi, tx, rx, 4, 50);
    SPI_Driver_CS_High(port, pin);
    if (status == SPI_DRIVER_OK) {
        for (unsigned i = 0; i < 3; ++i) id[i] = rx[i + 1];
    }
    return status;
}
