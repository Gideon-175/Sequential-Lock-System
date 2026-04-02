#ifndef SYSTICK_H
#define SYSTICK_H

#include "main.h"

// Function declarations
void SysTick_Init(void);
void Delay_ms(uint32_t ms);
uint32_t Get_Tick(void);

#endif
