// Prevent double definition
#ifndef APP_TESTSELECTOR_H
#define APP_TESTSELECTOR_H



/* FreeRTOS includes */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

/* Include types */
#include "systemApp.h"
#include "systemApps_index.h"
#include "systemController.h"

/* RTBS includes */
#include "radioControl.h"
#include "nrf24l01p.h"
#include "UI.h"
#include "ssd1306.h"

/* Raspberry pi pico libraries */
#include "pico/stdlib.h"
#include <stdio.h>




/* Test Selection App Constants */
#define APP_TEST_SELECTOR_CONTROLLER_DELAY_TIME 150  // Delay time in milliseconds for the controller
#define APP_TEST_SELECTOR_RADIO_CONTROL_DELAY_TIME 100  // Delay time in milliseconds for the radio control
#define APP_TEST_SELECTOR_UI_DELAY_TIME 100  // Delay time in milliseconds for the UI




/* PingPong Types */

// Ping Pong states
typedef struct TestSelector_states_struct
{

    // Radio instances
    NRF24L01P *radio0;  // Radio instance for radio 0
    NRF24L01P *radio1;  // Radio instance for radio 1

    // ssd1306 display instance
    SSD1306 *display;  // Display instance for the SSD1306 display

    // Radio states
    bool r0_isConnected;
    bool r1_isConnected;

    // Test selector
    uint8_t testIndexSelected;  // Index of the selected test

    // App list
    App *appList;  // Pointer to the app list

} TestSelectorStates;




/* Test Selection App Functions */

// Test Selection controller setup function
void testSelector_controllerSetup(void);

// Test Selection run function
void testSelector_controllerRun(void);

// Test Selection end function
void testSelector_controllerEnd(void);

// Test Selection radio setup function
void testSelector_radioControlSetup(void);

// Test Selection radio control function
void testSelector_radioControlRun(void);

// Test Selection radio end function
void testSelector_radioControlEnd(void);

// Test Selection UI setup function
void testSelector_UISetup(void);

// Test Selection UI function
void testSelector_UIRun(void);

// Test Selection UI end function
void testSelector_UIEnd(void);



/* Auxiliary Functions */

// Function to check if the test selector is connected to the radios
bool testSelector_isConnectedToRadio(NRF24L01P *radio);

// Function to configure the display
void testSelector_configureDisplay(SSD1306 *display);




#endif // APP_TESTSELECTOR_H