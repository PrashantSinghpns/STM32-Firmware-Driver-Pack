# GPIO blink

Enable the port clock and configure a push-pull LED output in CubeMX. Call `blink_once` repeatedly from the main loop. Two calls give a one-second period. Do not call the blocking delay from an interrupt.

[Public API](../User_Drivers/gpio_driver.h) · [Source](../User_Drivers/gpio_driver.c) · [Example](../Examples/01_gpio_led_blink/example.c)
