# STM32F4 peripheral drivers

[![Firmware checks](https://github.com/PrashantSinghpns/STM32-Firmware-Driver-Pack/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/PrashantSinghpns/STM32-Firmware-Driver-Pack/actions/workflows/ci.yml)

![STM32F4 HAL and drivers connecting GPIO, UART, I²C, SPI and ADC devices](docs/system.png)

*AI-generated concept illustration. The build target is NUCLEO-F401RE. Board markings and peripherals are illustrative.*

Small Embedded C wrappers around STM32CubeF4 HAL for GPIO, UART, I²C, SPI and ADC. The examples cover a complete SPI chip-select transaction, polling cleanup and a separate ADC circular DMA setup.

## Build and integrate

1. Run `pio run` with PlatformIO Core to compile the drivers and six examples against STM32Cube for NUCLEO-F401RE. [The link harness](Tests/link.c) deliberately idles. It does not configure a board demo.
2. In STM32CubeIDE, generate a project for your STM32F4 board. Enable the relevant peripherals and clocks in CubeMX.
3. Add the required [driver source and header pairs](User_Drivers/) to the build and add their directory to the include path. Keep [the fake HAL](Tests/fake/) out of the target build.
4. Copy the desired example function into application code and call it after peripheral initialization. Check the returned status before using received data.

## Example sources

| Example | Setup or behaviour |
|---|---|
| [GPIO blink](Examples/01_gpio_led_blink/example.c) | Enable the port clock and configure a push-pull LED output in CubeMX. |
| [UART logging](Examples/02_uart_logging/example.c) | Configure UART TX for 115200 baud, 8N1. |
| [I²C register read](Examples/03_i2c_sensor_read/example.c) | This example targets an MPU-6050 at 7-bit address 0x68. |
| [SPI device ID](Examples/04_spi_device_read/example.c) | Use a flash chip supporting the 0x9F JEDEC ID command. |
| [ADC polling](Examples/05_adc_polling_read/example.c) | Configure one right-aligned 12-bit channel, software trigger and single conversion. |
| [ADC circular DMA](Examples/06_adc_dma_read/example.c) | Use ADC1 with continuous conversions and continuous DMA requests. |

## Design and verification

The wrappers preserve HAL busy and timeout outcomes. UART, SPI and I²C transfers are blocking. Callers own handles, buffers and bus locking. See [error contracts](docs/architecture.md), [debugging notes](docs/debugging_notes.md) and the [hardware test plan](Tests/test_plan.md).

Host tests inject HAL responses and check register addressing, GPIO configuration, transfer lengths, ADC cleanup and conversion limits. Electrical behaviour, DMA timing and board pin assignments still require bench validation.

[MIT license](LICENSE)

## Run the host tests

From the repository root with GCC installed

```sh
gcc -std=c11 -Wall -Wextra -Werror -ITests/fake -IUser_Drivers User_Drivers/*.c Tests/test.c -o check.out
./check.out
```
