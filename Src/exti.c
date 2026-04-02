#include "exti.h"

static volatile uint8_t button_pressed = 0;

void EXTI_Init(void)
{
    // Enable SYSCFG clock
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    // Configure PC13 for EXTI13
    SYSCFG->EXTICR[3] |= SYSCFG_EXTICR4_EXTI13_PC;  // EXTI13 source = PC13

    // Configure EXTI13
    EXTI->IMR |= EXTI_IMR_IM13;   // Enable interrupt mask
    EXTI->FTSR |= EXTI_FTSR_TR13; // Falling edge trigger (button press to GND)

    // Configure NVIC for EXTI15_10
    NVIC_EnableIRQ(EXTI15_10_IRQn);
    NVIC_SetPriority(EXTI15_10_IRQn, 0);
}

void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR13)
    {
        // Clear pending bit
        EXTI->PR = EXTI_PR_PR13;
        // Set button pressed flag
        button_pressed = 1;
    }
}

uint8_t Get_Button_Press(void)
{
    return button_pressed;
}

void Clear_Button_Press(void)
{
    button_pressed = 0;
}
