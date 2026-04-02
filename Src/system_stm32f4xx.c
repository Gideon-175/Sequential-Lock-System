#include <stdint.h>
#include "../../../../F446RE/Project001/CMSIS/Device/ST/STM32F4xx/Include/stm32f4xx.h"

uint32_t SystemCoreClock = 16000000; // 16 MHz default

void SystemInit(void)
{
    // Enable FPU if needed
    #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));  /* set CP10 and CP11 Full Access */
    #endif

    // Set HSION bit
    RCC->CR |= RCC_CR_HSION;

    // Reset CFGR register
    RCC->CFGR = 0;

    // Reset HSEON, CSSON and PLLON bits
    RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_CSSON | RCC_CR_PLLON);

    // Reset PLLCFGR register
    RCC->PLLCFGR = 0x24003010;

    // Disable all interrupts
    RCC->CIR = 0;

    // Configure flash prefetch, instruction cache, data cache, wait state
    FLASH->ACR = FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_2WS;
}
