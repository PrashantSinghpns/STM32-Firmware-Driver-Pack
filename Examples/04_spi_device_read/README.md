# SPI device ID

Use a flash chip supporting the 0x9F JEDEC ID command. Configure 8-bit full-duplex SPI and an idle-high software chip select. Match mode and clock to the device. Ignore the first received byte. Release chip select on both success and error. Serialize the entire transaction if sharing the bus.

[Example source](example.c) · [Integration guide](../../README.md)
