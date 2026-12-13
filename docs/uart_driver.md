# UART logging

Configure UART TX for 115200 baud, 8N1. Call once after initialization. Expect one Ready line on the matching terminal. Print accepts a terminated string, skips the terminator and uses a 1000 ms timeout. Use Transmit for binary buffers or a custom deadline.

[Public API](../User_Drivers/uart_driver.h) · [Source](../User_Drivers/uart_driver.c) · [Example](../Examples/02_uart_logging/example.c)
