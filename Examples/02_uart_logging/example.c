#include "uart_driver.h"

UART_DriverStatus_t log_ready(UART_HandleTypeDef *uart)
{
    return UART_Driver_Print(uart, "Ready\r\n");
}
