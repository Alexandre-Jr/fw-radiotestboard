// Link to the header file
#include "UI.h"



// Global variable for the user interface
UI ui;



/* Public User Interface Functions */

bool UI_config(void)
{

    // Initialize the SSD1306 display
    SSD1306_init(&ui.display, UI_I2C_SDA_PIN, UI_I2C_SCL_PIN, UI_DISPLAY_I2C_CHANNEL);   
    SSD1306_config(&ui.display);                                    
    SSD1306_clearDisplay(&ui.display);                              

    // Config the buttons
    UI_configButtons();

    // Set the task handler for the user interface
    int status = UI_setTaskHandler();

    return status;

}

bool UI_setTaskHandler(void)
{

    // Add the task handler to the user interface
    int status = xTaskCreate(
        UI_taskFunction,                
        "UITask",                       
        UI_TASK_STACK_SIZE,             
        NULL,                           
        UI_TASK_PRIORITY,               
        NULL                            
    );

    if (status != true) return false; 

    return true;

}

void UI_taskFunction(void * pvParameters)
{

    (void) pvParameters; 

    // Set up the current app
    App currentApp = systemController_getCurrentApp();

    // Set up the radio control for the current app
    if (currentApp.UISetup != NULL)
    {
        currentApp.UISetup();
    }

    // Loop forever
    while (1)
    {
        
        // Check if the current app changed
        if (systemController_currentAppChanged(&currentApp))
        {
            
            // End the radio control for the current app
            if (currentApp.UIEnd != NULL)
            {
                currentApp.UIEnd();
            }

            // Update the current app
            currentApp = systemController_getCurrentApp();

            // Setup the radio control for the new app
            if (currentApp.UISetup != NULL)
            {
                currentApp.UISetup();
            }

        }

        // Take semaphore for the UI
        systemController_takeUIMutex();
        
        // Run the radio control for the current app
        if (currentApp.UIRun != NULL)
        {
            currentApp.UIRun();
        }

        // Give semaphore for the UI
        systemController_giveUIMutex();

        // Delay for a while to avoid busy waiting
        vTaskDelay(pdMS_TO_TICKS(currentApp.UIDelayTime));

    }

}


/* Buttons functions */

void UI_configButtons(void)
{

    // Initialize the buttons
    gpio_init(LEFTBUTTON);
    gpio_set_dir(LEFTBUTTON, GPIO_IN);
    gpio_pull_up(LEFTBUTTON);

    gpio_init(RIGHTBUTTON);
    gpio_set_dir(RIGHTBUTTON, GPIO_IN);
    gpio_pull_up(RIGHTBUTTON);

    gpio_init(CENTERBUTTON);
    gpio_set_dir(CENTERBUTTON, GPIO_IN);
    gpio_pull_up(CENTERBUTTON);

}

bool UI_getButtonState(uint8_t button)
{

    // Check the button state
    switch (button)
    {
        case LEFTBUTTON:
            return !gpio_get(LEFTBUTTON);      
        case RIGHTBUTTON:
            return !gpio_get(RIGHTBUTTON);     
        case CENTERBUTTON:
            return !gpio_get(CENTERBUTTON);    
        default:
            return false;                       
    }

}


/* App Functions */

SSD1306* UI_getDisplayInstance(void)
{

    // Return the display instance
    return &ui.display;

}