# Sequential-Lock-System
**Sequential Lock System using STM32F446RE**

**Overview**
This project implements a Sequential Lock System using the STM32F446RE microcontroller. It is an embedded security system where a user must enter a predefined passcode via UART within a time limit to gain access.

**Features**
Interrupt-driven button input (EXTI)
UART-based passcode entry
Finite State Machine (FSM) design
Non-blocking timing using SysTick
LED-based system status indication
Timeout handling

**Working Principle**
According to the project design:
  Button press triggers EXTI interrupt
  System enters sequence input mode
  User enters passcode via UART
  System validates input

**States:**
  IDLE → Waiting for button
  WAIT_SEQUENCE → Await input (10s timeout)
  VALIDATE → Checking input
  SUCCESS → Access granted
  FAILURE → Access denied

**Hardware Used**
STM32F446RE (Nucleo Board)
Push Button (PC13)
LEDs (PA5, PA6, PA7, PA9)
UART (USART2)

**Software Architecture**
**Modular driver-based design:**
  GPIO → LED control
  EXTI → Button interrupt
  UART → Serial communication
  SysTick → Timing
  Sequencer → FSM logic

**Default Passcode**
  Sh17

**How to Run**
  Open project in STM32CubeIDE
  Compile the project
  Flash to STM32F446RE
  Open serial terminal (PuTTY)

**UART Config:**
  Baud Rate: 115200
  Data Bits: 8
  Stop Bits: 1
  Parity: None
  
**Output Behavior**
  Correct code → LED4 ON (Access Granted)
  Wrong code → LED3 blinking (Access Denied)
  Timeout → Reset to IDLE
