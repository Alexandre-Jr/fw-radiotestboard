// Prevent double definition
#ifndef UI_H
#define UI_H




// Includes FreeRTOS and task management
#include "FreeRTOS.h"
#include "task.h"

// Raspberry Pi Pico SDK includes
#include "pico/stdlib.h"

// Includes standard libraries
#include <stdbool.h>

// Include system controller
#include "systemController.h"

// Include UI parts
#include "UI_pins.h"
#include "UI_types.h"

// Include SSD1306 library
#include "ssd1306.h"




// User Interface Configuration
#define UI_TASK_STACK_SIZE 1024     // Stack size for the user interface task
#define UI_TASK_PRIORITY 5          // Priority for the user interface task
#define UI_DISPLAY_I2C_CHANNEL 1            // I2C channel for the SSD1306 display




/* Public User Interface Functions */

bool UI_config(void);

bool UI_setTaskHandler(void);

void UI_taskFunction(void * pvParameters);


/* Buttons functions */

void UI_configButtons(void);

bool UI_getButtonState(uint8_t button);


/* App Functions */

SSD1306* UI_getDisplayInstance(void);


#endif // UI_H