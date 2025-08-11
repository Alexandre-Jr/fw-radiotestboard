// Prevent double definition
#ifndef RTBSPRIVATE_H
#define RTBSPRIVATE_H




// Include 3rd party libraries
#include "FreeRTOS.h"
#include "task.h"

// Include raspberry pi pico libraries
#include "pico/stdlib.h"
#include "hardware/spi.h"

// Include standard libraries
#include <stdio.h>
#include <stdbool.h>

// Include modules of RTBS
#include "radioControl.h"
#include "UI.h"
#include "systemController.h"




/* Defines */

#define STABILIZATION_TIME 100              // Time in milliseconds to allow the system to stabilize before starting
#define DEBUG_LED_PIN 25                    // Onboard LED pin for Raspberry Pi Pico used for debugging (always on when the system is running and blinking when there is a warning)
#define WARNING_BLINKING_TIME 500           // Time in milliseconds for the warning LED to blink
#define PIN_ON 1                            // On state for GPIO pins (1 = high, 0 = low)
#define PIN_OFF 0                           // Off state for GPIO pins (1 = high, 0 = low)
#define START_APP_INDEX APP_TEST_SELECTOR   // Default app to start with, can be changed in the RTBS_config function


/* Radio Test Board System Functions */

static bool RTBS_config(void);

static void RTBS_startTasks(void);


/* Debug Functions */

static void RTBS_setOnStartupLED(void);

static void RTBS_setWarningBlinkLED(void);

static void RTBS_setWarningBlinkLED(void);

static void RTBS_warningBlinkLEDForever(void);


/* FreeRTOS Functions */

void vApplicationMallocFailedHook(void);

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);

void vApplicationTickHook(void);




#endif // RTBSPRIVATE_H