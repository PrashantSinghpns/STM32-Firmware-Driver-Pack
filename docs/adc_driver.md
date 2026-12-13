# ADC polling

Configure one right-aligned 12-bit channel, software trigger and single conversion. Substitute your measured reference for 3.3 V. The output changes only after a successful poll and stop. Conversion returns NaN for invalid resolution, reference or sample range.

[Public API](../User_Drivers/adc_driver.h) · [Source](../User_Drivers/adc_driver.c) · [Example](../Examples/05_adc_polling_read/example.c)
