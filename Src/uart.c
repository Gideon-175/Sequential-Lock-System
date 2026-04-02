#include "uart.h"
#include <string.h>

static char uart_buffer[UART_BUFFER_SIZE];
static volatile uint8_t buffer_index = 0;
static volatile uint8_t data_ready = 0;

void UART_Init(void)
{
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    // Configure PA2 (TX) and PA3 (RX) for USART2
    // PA2 - Alternate Function 7 (USART2_TX)
    GPIOA->MODER &= ~(3 << (2 * 2));  // Clear mode
    GPIOA->MODER |= (2 << (2 * 2));   // Alternate function
    GPIOA->AFR[0] |= (7 << (2 * 4));  // AF7 for USART2

    // PA3 - Alternate Function 7 (USART2_RX)
    GPIOA->MODER &= ~(3 << (3 * 2));  // Clear mode
    GPIOA->MODER |= (2 << (3 * 2));   // Alternate function
    GPIOA->AFR[0] |= (7 << (3 * 4));  // AF7 for USART2

    // Configure USART2
    USART2->BRR = 139;  // 16MHz / 115200 = 139
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE | USART_CR1_RXNEIE;

    // Enable USART2 interrupt in NVIC
    NVIC_EnableIRQ(USART2_IRQn);
    NVIC_SetPriority(USART2_IRQn, 1);
}

void USART2_IRQHandler(void)
{
    if (USART2->SR & USART_SR_RXNE)
    {
        char received_char = USART2->DR;

        if (received_char == '\r' || received_char == '\n')
        {
            // End of sequence
            if (buffer_index > 0)
            {
                uart_buffer[buffer_index] = '\0';
                data_ready = 1;
            }
        }
        else if (buffer_index < UART_BUFFER_SIZE - 1)
        {
            // Store character
            uart_buffer[buffer_index++] = received_char;
        }
    }
}

void UART_SendChar(char c)
{
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = c;
}

void UART_SendString(const char* str)
{
    while (*str)
    {
        UART_SendChar(*str++);
    }
}

uint8_t UART_DataAvailable(void)
{
    return data_ready;
}

const char* UART_GetBuffer(void)
{
    return uart_buffer;
}

void UART_ClearBuffer(void)
{
    buffer_index = 0;
    data_ready = 0;
    memset(uart_buffer, 0, UART_BUFFER_SIZE);
}
