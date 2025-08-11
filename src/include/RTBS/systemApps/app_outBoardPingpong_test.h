// Prevent double definition
#ifndef TEST_OUTBOARDPINGPONG_H
#define TEST_OUTBOARDPINGPONG_H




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
typedef struct OutBoardPingpong_states_struct
{

    // Radio instances
    NRF24L01P* radio0;
    NRF24L01P* radio1;

    // ssd1306 display instance
    SSD1306* display;

    // Radio states
    bool r0_rx;
    bool r0_tx;
    bool rOB_rx;
    bool rOB_tx;

} OutBoardPingpongStates;




/* Configure the Ping Pong Test App */
#define APP_OUTBOARD_PINGPONG_TEST_CONTROLLER_DELAY_TIME 100  // Delay time in milliseconds for the controller
#define APP_OUTBOARD_PINGPONG_TEST_RADIO_CONTROL_DELAY_TIME 100  // Delay time in milliseconds for the radio control
#define APP_OUTBOARD_PINGPONG_TEST_UI_DELAY_TIME 100  // Delay time in milliseconds for the UI




/* Ping Pong App Functions */

// Ping Pong controller setup function
void outBoardPingpong_controllerSetup();

// Ping Pong run function
void outBoardPingpong_controllerRun();

// Ping Pong end function
void outBoardPingpong_controllerEnd();

// Ping Pong radio setup function
void outBoardPingpong_radioControlSetup();

// Ping Pong radio control function
void outBoardPingpong_radioControlRun();

// Ping Pong radio end function
void outBoardPingpong_radioControlEnd();

// Ping Pong UI setup function
void outBoardPingpong_UISetup();

// Ping Pong UI function
void outBoardPingpong_UIRun();

// Ping Pong UI end function
void outBoardPingpong_UIEnd();



/* Auxiliary Functions */

// Function to configure the ping pong radios
void outBoardPingpong_configureRadios(NRF24L01P *radio);

// Function to configure the display
void outBoardPingpong_configureDisplay(SSD1306 *display);




#endif // TEST_OUTBOARDPINGPONG_H