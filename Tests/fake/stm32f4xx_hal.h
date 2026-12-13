#pragma once
#include <stdint.h>

// Host-only interface. The target build uses the vendor headers.
typedef enum { HAL_OK, HAL_ERROR, HAL_BUSY, HAL_TIMEOUT } HAL_StatusTypeDef;
typedef enum { GPIO_PIN_RESET, GPIO_PIN_SET } GPIO_PinState;
typedef struct { int id; } GPIO_TypeDef;
typedef struct { int id; } UART_HandleTypeDef;
typedef struct { int id; } I2C_HandleTypeDef;
typedef struct { int id; } SPI_HandleTypeDef;
typedef struct { int id; } ADC_HandleTypeDef;
typedef struct { uint32_t Pin, Mode, Pull, Speed; } GPIO_InitTypeDef;
enum {
    GPIO_MODE_INPUT, GPIO_MODE_OUTPUT_PP, GPIO_MODE_ANALOG,
    GPIO_MODE_IT_RISING, GPIO_MODE_IT_FALLING, GPIO_MODE_IT_RISING_FALLING,
    GPIO_NOPULL, GPIO_PULLUP, GPIO_PULLDOWN, GPIO_SPEED_FREQ_LOW,
    GPIO_SPEED_FREQ_MEDIUM, GPIO_SPEED_FREQ_HIGH, GPIO_SPEED_FREQ_VERY_HIGH,
    I2C_MEMADD_SIZE_8BIT
};

extern HAL_StatusTypeDef bus, start, poll_result, stop_result;
extern unsigned calls, stops;
extern GPIO_PinState pin_state;
extern GPIO_InitTypeDef config;
extern uint16_t address, reg, width, length;
extern uint32_t deadline;

#define HAL_GPIO_Init(port, init) (config = *(init))
#define HAL_GPIO_WritePin(port, pin, value) (pin_state = (value))
#define HAL_GPIO_TogglePin(port, pin) (pin_state = pin_state ? GPIO_PIN_RESET : GPIO_PIN_SET)
#define HAL_GPIO_ReadPin(port, pin) (pin_state)
#define HAL_ADC_Start(h) (start)
#define HAL_ADC_Stop(h) (++stops, stop_result)
#define HAL_ADC_PollForConversion(h, t) (deadline = (t), poll_result)
#define HAL_ADC_GetValue(h) 1234U
#define TRANSFER(n, t) (++calls, length = (n), deadline = (t), bus)
#define HAL_UART_Transmit(h, p, n, t) TRANSFER(n, t)
#define HAL_UART_Receive(h, p, n, t) TRANSFER(n, t)
#define HAL_SPI_Transmit(h, p, n, t) TRANSFER(n, t)
#define HAL_SPI_Receive(h, p, n, t) TRANSFER(n, t)
#define HAL_SPI_TransmitReceive(h, tx, rx, n, t) TRANSFER(n, t)
#define HAL_I2C_Master_Transmit(h, a, p, n, t) (address = (a), TRANSFER(n, t))
#define HAL_I2C_Master_Receive(h, a, p, n, t) (address = (a), TRANSFER(n, t))
#define HAL_I2C_Mem_Read(h, a, r, w, p, n, t) \
    (address = (a), reg = (r), width = (w), TRANSFER(n, t))
#define HAL_I2C_Mem_Write HAL_I2C_Mem_Read
