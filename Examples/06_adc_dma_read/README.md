# ADC circular DMA

Use ADC1 with continuous conversions and continuous DMA requests. Configure a linked circular DMA stream with word alignment on both ends, memory increment and IRQ forwarding. Start once after initialization. Merge callback bodies if your project already defines them. Inspect the buffer in a debugger or notify a task to copy each completed half before the next half completes. Stop with HAL_ADC_Stop_DMA. This example calls HAL directly.

[Example source](example.c) · [Integration guide](../../README.md)
