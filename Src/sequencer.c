#include "sequencer.h"
#include <string.h>

static State_t current_state = STATE_IDLE;
static uint32_t state_timer = 0;
static uint8_t sequence_entered = 0;

void Sequencer_Init(void)
{
    current_state = STATE_IDLE;
    state_timer = 0;
    sequence_entered = 0;

    // Initial state: LED1 ON, others OFF
    LED_On(1);
    LED_Off(2);
    LED_Off(3);
    LED_Off(4);
}

void Sequencer_Run(void)
{
    static uint32_t last_blink = 0;
    uint32_t current_tick = Get_Tick();

    switch(current_state)
    {
        case STATE_IDLE:
            // LED1 solid ON - waiting for button press
            LED_On(1);
            LED_Off(2);
            LED_Off(3);
            LED_Off(4);
            break;

        case STATE_WAIT_SEQUENCE:
            // LED2 blinking (keep LED1 OFF)
            LED_Off(1);
            LED_Off(3);
            LED_Off(4);

            if (current_tick - last_blink >= 250)  // Fast blink
            {
                last_blink = current_tick;
                LED_Toggle(2);
            }

            // Check timeout (10 seconds)
            if (current_tick - state_timer >= SEQUENCE_TIMEOUT)
            {
                current_state = STATE_FAILURE;
                state_timer = current_tick;
                UART_SendString("Timeout! Sequence not entered.\r\n");
            }
            break;

        case STATE_VALIDATE:
            // LED3 solid ON for 2 seconds - validating sequence
            LED_Off(1);
            LED_Off(2);
            LED_On(3);  // LED3 SOLID ON during validation
            LED_Off(4);

            // Stay in validation for 2 seconds, then check result
            if (current_tick - state_timer >= VALIDATION_TIME)
            {
                if (sequence_entered)
                {
                    // Check if sequence matches
                	if (strcmp(UART_GetBuffer(), CORRECT_SEQUENCE) == 0)
                	{
                	    // Correct sequence
                	    current_state = STATE_SUCCESS;
                	    state_timer = current_tick;
                	    UART_SendString(">>> ACCESS GRANTED <<<\r\n");
                	    UART_SendString("System unlocked.\r\n");
                	}
                	else
                	{
                	    // Wrong sequence
                	    current_state = STATE_FAILURE;
                	    state_timer = current_tick;
                	    UART_SendString(">>> ACCESS DENIED <<<\r\n");
                	    UART_SendString("Invalid security code.\r\n");
                	}
                    UART_ClearBuffer();
                }
            }
            break;

        case STATE_SUCCESS:
            // LED4 solid ON for 3 seconds, then back to IDLE
            LED_Off(1);
            LED_Off(2);
            LED_Off(3);
            LED_On(4);  // LED4 SOLID ON for success

            if (current_tick - state_timer >= SUCCESS_TIME)
            {
                current_state = STATE_IDLE;
                Sequencer_Init();  // Reset to initial state
                UART_SendString("Lock reset to IDLE state.\r\n");
            }
            break;

        case STATE_FAILURE:
            // LED3 blinking rapidly for 3 seconds, then back to IDLE
            LED_Off(1);
            LED_Off(2);
            LED_Off(4);

            // Rapid blinking for LED3 (every 100ms)
            if (current_tick - last_blink >= 100)
            {
                last_blink = current_tick;
                LED_Toggle(3);
            }

            if (current_tick - state_timer >= FAILURE_TIME)
            {
                current_state = STATE_IDLE;
                Sequencer_Init();  // Reset to initial state
                UART_SendString("Lock reset to IDLE state.\r\n");
            }
            break;
    }
}

void Sequencer_ProcessButton(void)
{
    if (current_state == STATE_IDLE)
    {
        // Button pressed in IDLE state - start sequence entry
        current_state = STATE_WAIT_SEQUENCE;
        state_timer = Get_Tick();
        sequence_entered = 0;

        UART_SendString("\r\n=== SEQUENCE ENTRY MODE ===\r\n");
        UART_SendString("Enter access code and press ENTER:\r\n");
        UART_SendString("Timeout in 10 seconds...\r\n");
    }
}

void Sequencer_ProcessUART(void)
{
    if (current_state == STATE_WAIT_SEQUENCE && UART_DataAvailable())
    {
        // Move to validation state
        current_state = STATE_VALIDATE;
        sequence_entered = 1;
        state_timer = Get_Tick();  // Start validation timer

        UART_SendString("Code received. Verifying...\r\n");
    }
}
