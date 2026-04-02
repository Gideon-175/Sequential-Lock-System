#ifndef GPIO_H
#define GPIO_H

#include "main.h"

// LED Definitions - UPDATED LED4 to PA9
#define LED1_PIN    5  // PA5 (D13)
#define LED2_PIN    6  // PA6 (D12)
#define LED3_PIN    7  // PA7 (D11)
#define LED4_PIN    9  // PA9 (D8)

// Button Definition
#define BUTTON_PIN  13 // PC13 (D2)

// Function declarations
void GPIO_Init(void);
void LED_On(uint8_t led_num);
void LED_Off(uint8_t led_num);
void LED_Toggle(uint8_t led_num);

#endif
