#include "gpio.h"

void GPIO_Init(void)
{
    // Enable GPIO clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;  // Enable GPIOA
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;  // Enable GPIOB
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;  // Enable GPIOC

    // Configure LEDs as output
    // LED1 (PA5), LED2 (PA6), LED3 (PA7), LED4 (PA9)
    GPIOA->MODER |= (1 << (LED1_PIN * 2));  // Output mode
    GPIOA->MODER |= (1 << (LED2_PIN * 2));
    GPIOA->MODER |= (1 << (LED3_PIN * 2));
    GPIOA->MODER |= (1 << (LED4_PIN * 2));  // PA9 as output

    // Configure Button (PC13) as input with pull-up
    GPIOC->MODER &= ~(3 << (BUTTON_PIN * 2));  // Input mode
    GPIOC->PUPDR &= ~(3 << (BUTTON_PIN * 2));  // Clear pull-up/down
    GPIOC->PUPDR |= (1 << (BUTTON_PIN * 2));   // Pull-up
}

void LED_On(uint8_t led_num)
{
    switch(led_num)
    {
        case 1: GPIOA->BSRR = (1 << LED1_PIN); break;
        case 2: GPIOA->BSRR = (1 << LED2_PIN); break;
        case 3: GPIOA->BSRR = (1 << LED3_PIN); break;
        case 4: GPIOA->BSRR = (1 << LED4_PIN); break;  // Now PA9
    }
}

void LED_Off(uint8_t led_num)
{
    switch(led_num)
    {
        case 1: GPIOA->BSRR = (1 << (LED1_PIN + 16)); break;
        case 2: GPIOA->BSRR = (1 << (LED2_PIN + 16)); break;
        case 3: GPIOA->BSRR = (1 << (LED3_PIN + 16)); break;
        case 4: GPIOA->BSRR = (1 << (LED4_PIN + 16)); break;  // Now PA9
    }
}

void LED_Toggle(uint8_t led_num)
{
    switch(led_num)
    {
        case 1: GPIOA->ODR ^= (1 << LED1_PIN); break;
        case 2: GPIOA->ODR ^= (1 << LED2_PIN); break;
        case 3: GPIOA->ODR ^= (1 << LED3_PIN); break;
        case 4: GPIOA->ODR ^= (1 << LED4_PIN); break;  // Now PA9
    }
}
