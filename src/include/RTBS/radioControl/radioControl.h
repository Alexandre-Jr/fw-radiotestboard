// Prevent double definition
#ifndef RADIOCONTROL_H
#define RADIOCONTROL_H




// Includes dependecies
#include "FreeRTOS.h"
#include "task.h"

// Include standard libraries
#include <stdio.h>
#include <stdbool.h>

// Include systemController
#include "systemController.h"

// Include radio tester parts
#include "radioControl_pins.h"
#include "radioControl_types.h"

// Include nrf24l01p library
#include "nrf24l01p.h"




// Radio Control Configuration
#define RADIOCONTROL_TASK_STACK_SIZE 1024   // Stack size for the radio control task
#define RADIOCONTROL_TASK_PRIORITY 5        // Priority for the radio control task
#define RADIO0_SPI_CHANNEL 0                // SPI channel for the first NRF24L01P radio
#define RADIO1_SPI_CHANNEL 1                // SPI channel for the second NRF24L01P radio





/* Radio Control functions */

bool radioControl_config(void);

bool radioControl_setTaskHandler(void);

void radioControl_taskFunction(void * pvParameters);


/* App Functions */

NRF24L01P* radioControl_getRadioInstance(uint8_t index);




#endif  // RADIOCONTROL_H

