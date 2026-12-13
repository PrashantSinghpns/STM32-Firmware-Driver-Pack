#include "gpio_driver.h"

void blink_once(GPIO_TypeDef *port, uint16_t pin)
{
    GPIO_Driver_TogglePin(port, pin);
    HAL_Delay(500);
}
