// Prevent double definition
#ifndef UITYPES_H
#define UITYPES_H




/* Includes */

// Includes dependecies
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

// Include raspberry pi pico libraries
#include "pico/stdlib.h"
#include "hardware/i2c.h"

// Include SSD1306 library
#include "ssd1306.h"




/* User Interface State Types */

// UI type
typedef struct UI_struct
{

    // SSD1306 display instance
    SSD1306 display;                // SSD1306 display instance

} UI;




#endif // UITYPES_H