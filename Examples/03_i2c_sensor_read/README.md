# I²C register read

This example targets an MPU-6050 at 7-bit address 0x68. Pass the shifted HAL address exactly once. Register helpers use 8-bit register addresses and reject values above 0xFF. Check the status before inspecting WHO_AM_I. Adjust the address for your device and verify SDA/SCL pull-ups.

[Example source](example.c) · [Integration guide](../../README.md)
