# UART logging

Configure UART TX for 115200 baud, 8N1. Call once after initialization. Expect one Ready line on the matching terminal. Print accepts a terminated string, skips the terminator and uses a 1000 ms timeout. Use Transmit for binary buffers or a custom deadline.

[Example source](example.c) · [Integration guide](../../README.md)
