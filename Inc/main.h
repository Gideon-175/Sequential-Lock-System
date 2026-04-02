#ifndef MAIN_H
#define MAIN_H

// Include CMSIS
#include <stdint.h>

// Include module headers
#include "gpio.h"
#include "systick.h"
#include "exti.h"
#include "uart.h"
#include "sequencer.h"
#include "../../../../F446RE/Project001/CMSIS/Device/ST/STM32F4xx/Include/stm32f4xx.h"

// Function declarations
void SystemClock_Config(void);

#endif
