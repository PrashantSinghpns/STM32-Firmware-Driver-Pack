# Integration boundaries

CubeMX owns startup, clocks, pin multiplexing, NVIC configuration and HAL handles. Applications pass initialized handles to the wrappers. The drivers allocate no heap memory and do not lock shared buses.

| Failure | Contract |
|---|---|
| Missing transfer handle, buffer or zero length | ERROR before bus access |
| HAL_BUSY | BUSY, caller decides when to retry |
| HAL_TIMEOUT | TIMEOUT, avoid unbounded retry loops |
| ADC poll fails | Stop attempted, original failure preserved |
| ADC stop fails after a successful poll | Return stop error, leave caller output unchanged |

GPIO writes and toggles ignore a null port or zero mask. An invalid read returns RESET and cannot be distinguished from a low pin. Validate the board mapping at initialization.

Use blocking calls from task context. Coordinate shared buses with a mutex covering the full transaction. The [DMA example](../Examples/06_adc_dma_read/) uses the HAL callback interface directly.
