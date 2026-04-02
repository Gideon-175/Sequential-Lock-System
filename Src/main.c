#include "main.h"

int main(void)
{
    // Initialize all modules
    SystemClock_Config();
    GPIO_Init();
    SysTick_Init();
    EXTI_Init();
    UART_Init();
    Sequencer_Init();

    UART_SendString("\r\n**********************************\r\n");
    UART_SendString("    SEQUENTIAL LOCK SYSTEM v1.0\r\n");
    UART_SendString("**********************************\r\n");
    UART_SendString("Status: System ARMED\r\n");
    UART_SendString("Press USER button to enter access code\r\n");
    UART_SendString("----------------------------------\r\n");

    // Main loop
    while(1)
    {
        // Check if button was pressed
        if (Get_Button_Press())
        {
            Clear_Button_Press();
            Sequencer_ProcessButton();
        }

        // Check if UART data received
        if (UART_DataAvailable())
        {
            Sequencer_ProcessUART();
        }

        // Run the state machine
        Sequencer_Run();
    }
}

void SystemClock_Config(void)
{
    // Using default HSI 16MHz clock
}
