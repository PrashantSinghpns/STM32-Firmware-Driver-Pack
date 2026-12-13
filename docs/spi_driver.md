# SPI device ID

Use a flash chip supporting the 0x9F JEDEC ID command. Configure 8-bit full-duplex SPI and an idle-high software chip select. Match mode and clock to the device. Ignore the first received byte. Release chip select on both success and error. Serialize the entire transaction if sharing the bus.

[Public API](../User_Drivers/spi_driver.h) · [Source](../User_Drivers/spi_driver.c) · [Example](../Examples/04_spi_device_read/example.c)
