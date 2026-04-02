#include "systick.h"

static volatile uint32_t tick_counter = 0;

void SysTick_Init(void)
{
    // Configure SysTick to generate interrupt every 1ms
    // SystemCoreClock = 16MHz, so 16000 cycles = 1ms
    SysTick->LOAD = 16000 - 1;  // Reload value
    SysTick->VAL = 0;           // Clear current value
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |  // Use processor clock
                    SysTick_CTRL_TICKINT_Msk |    // Enable interrupt
                    SysTick_CTRL_ENABLE_Msk;      // Enable SysTick
}

void SysTick_Handler(void)
{
    tick_counter++;
}

void Delay_ms(uint32_t ms)
{
    uint32_t start_tick = tick_counter;
    while((tick_counter - start_tick) < ms)
    {
        // Wait until specified milliseconds have passed
    }
}

uint32_t Get_Tick(void)
{
    return tick_counter;
}
