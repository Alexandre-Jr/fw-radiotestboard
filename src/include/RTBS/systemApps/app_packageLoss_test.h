// Prevent double definition
#ifndef PACKAGELOSS_TEST_H
#define PACKAGELOSS_TEST_H




/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Include types */
#include "systemApp.h"
#include "systemController.h"

/* RTBS includes */
#include "radioControl.h"
#include "nrf24l01p.h"
#include "UI.h"
#include "ssd1306.h"

/* raspberry pi pico libraries */
#include "pico/stdlib.h"
#include <stdio.h>



/* packageLoss Types */

// Package Loss states
typedef struct packageLoss_states_struct
{

    // Radio instances
    NRF24L01P* radio0;
    NRF24L01P* radio1;

    // ssd1306 display instance
    SSD1306* display;

    // Radio states
    uint16_t radio0_packageSendCount;       // Package send count for radio 0 
    uint16_t radio0_packageReceivedCount;   // Package received count for radio 0
    uint16_t radio1_packageSendCount;       // Package send count for radio 1 
    uint16_t radio1_packageReceivedCount;   // Package received count for radio 1
    bool radioInTest;                       // Flag to indicate which radio is currently in test (0 for radio 0, 1 for radio 1)
    bool packageLossTestRunning;            // Flag to indicate if the package loss test is running

} PackageLossStates;




/* Configure the Package Loss Test App */
#define APP_PACKAGE_LOSS_TEST_CONTROLLER_DELAY_TIME 100  // Delay time in milliseconds for the controller
#define APP_PACKAGE_LOSS_TEST_RADIO_CONTROL_DELAY_TIME 1  // Delay time in milliseconds for the radio control
#define APP_PACKAGE_LOSS_TEST_UI_DELAY_TIME 10  // Delay time in milliseconds for the UI

#define APP_PACKAGE_LOSS_MAX_PACKAGE_SEND_COUNT 999  // Maximum number of packages to send in the package loss test
#define APP_PACKAGE_LOSS_WAITING_RECIEVE_TIME 2 // Time in milliseconds to wait for a package to be received before considering it lost

/* Package Loss App Functions */

// Package Loss controller setup function
void packageLoss_controllerSetup();

// Package Loss run function
void packageLoss_controllerRun();

// Package Loss end function
void packageLoss_controllerEnd();

// Package Loss radio setup function
void packageLoss_radioControlSetup();

// Package Loss radio control function
void packageLoss_radioControlRun();

// Package Loss radio end function
void packageLoss_radioControlEnd();

// Package Loss UI setup function
void packageLoss_UISetup();

// Package Loss UI function
void packageLoss_UIRun();

// Package Loss UI end function
void packageLoss_UIEnd();



/* Auxiliary Functions */

// Function to configure the Package Loss radios
void packageLoss_configureRadios(NRF24L01P *radio);

// Function to run the package loss test
void packageLoss_packageLossTest(NRF24L01P *radioTx, NRF24L01P *radioRx);

// Function to configure the display
void packageLoss_configureDisplay(SSD1306 *display);




#endif // PACKAGELOSS_TEST_H