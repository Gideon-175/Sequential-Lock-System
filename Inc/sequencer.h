#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "main.h"

#define CORRECT_SEQUENCE "Sh17"
#define SEQUENCE_TIMEOUT 10000  // 10 seconds
#define VALIDATION_TIME 2000    // 2 seconds validation display
#define SUCCESS_TIME 3000       // 3 seconds success display
#define FAILURE_TIME 3000       // 3 seconds failure display

// State definitions
typedef enum {
    STATE_IDLE,
    STATE_WAIT_SEQUENCE,
    STATE_VALIDATE,
    STATE_SUCCESS,
    STATE_FAILURE
} State_t;

// Function declarations
void Sequencer_Init(void);
void Sequencer_Run(void);
void Sequencer_ProcessButton(void);
void Sequencer_ProcessUART(void);

#endif
