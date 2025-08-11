// Prevent double definition
#ifndef TEST_PINGPONG_H
#define TEST_PINGPONG_H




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



/* PingPong Types */

// Ping Pong states
typedef struct pingpong_states_struct
{

    // Radio instances
    NRF24L01P* radio0;
    NRF24L01P* radio1;

    // ssd1306 display instance
    SSD1306* display;

    // Radio states
    bool r0_rx;
    bool r0_tx;
    bool r1_rx;
    bool r1_tx;
    bool r0_isConnected;
    bool r1_isConnected;

} PingPongStates;




/* Configure the Ping Pong Test App */
#define APP_PING_PONG_TEST_CONTROLLER_DELAY_TIME 100  // Delay time in milliseconds for the controller
#define APP_PING_PONG_TEST_RADIO_CONTROL_DELAY_TIME 100  // Delay time in milliseconds for the radio control
#define APP_PING_PONG_TEST_UI_DELAY_TIME 100  // Delay time in milliseconds for the UI




/* Ping Pong App Functions */

// Ping Pong controller setup function
void pingpong_controllerSetup();

// Ping Pong run function
void pingpong_controllerRun();

// Ping Pong end function
void pingpong_controllerEnd();

// Ping Pong radio setup function
void pingpong_radioControlSetup();

// Ping Pong radio control function
void pingpong_radioControlRun();

// Ping Pong radio end function
void pingpong_radioControlEnd();

// Ping Pong UI setup function
void pingpong_UISetup();

// Ping Pong UI function
void pingpong_UIRun();

// Ping Pong UI end function
void pingpong_UIEnd();



/* Auxiliary Functions */

// Function to configure the ping pong radios
void pingpong_configureRadios(NRF24L01P *radio);

// Function to configure the display
void pingpong_configureDisplay(SSD1306 *display);




#endif // TEST_PINGPONG_H