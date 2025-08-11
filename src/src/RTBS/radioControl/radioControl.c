// Link to the header file
#include "radioControl.h"




// Global variable for the radio control
RadioControl radioControl;




/* Radio Control setup functions */

bool radioControl_config(void)
{

    // Initialize the radio control
    NRF24L01P_init(&radioControl.radio0, 
                   RADIO0_SPI_SCK_PIN, 
                   RADIO0_SPI_MISO_PIN, 
                   RADIO0_SPI_MOSI_PIN, 
                   RADIO0_SPI_CSN_PIN, 
                   RADIO0_CE_PIN, 
                   RADIO0_SPI_CHANNEL,
                   vTaskDelay); 
    
    NRF24L01P_init(&radioControl.radio1,
                   RADIO1_SPI_SCK_PIN, 
                   RADIO1_SPI_MISO_PIN, 
                   RADIO1_SPI_MOSI_PIN, 
                   RADIO1_SPI_CSN_PIN, 
                   RADIO1_CE_PIN, 
                   RADIO1_SPI_CHANNEL,
                   vTaskDelay); 

    // Configure the radios
    NRF24L01P_config(&radioControl.radio0);
    NRF24L01P_config(&radioControl.radio1);

    // Set task handler for the radio control
    bool status = radioControl_setTaskHandler();

    // Check if the task handler was set successfully
    return status;

}

bool radioControl_setTaskHandler(void)
{

    // Add the task handler to the radio control
    int status = xTaskCreate(
        radioControl_taskFunction,          
        "RadioControlTask",                 
        RADIOCONTROL_TASK_STACK_SIZE,       
        NULL,                               
        RADIOCONTROL_TASK_PRIORITY,         
        NULL                                
    );

    if (status != true)
    {
        return false;
    }

    return true;
    
}


void radioControl_taskFunction(void * pvParameters)
{

    (void) pvParameters;

    // Set up the current app
    App currentApp = systemController_getCurrentApp();
    
    // Set up the radio control for the current app
    if (currentApp.radioControlSetup != NULL)
    {
        currentApp.radioControlSetup();
    }

    // Loop forever
    while (1)
    {
        
        // Check if the current app changed
        if (systemController_currentAppChanged(&currentApp))
        {
            
            // End the radio control for the current app
            if (currentApp.radioControlEnd != NULL)
            {
                currentApp.radioControlEnd();
            }

            // Update the current app
            currentApp = systemController_getCurrentApp();

            // Setup the radio control for the new app
            if (currentApp.radioControlSetup != NULL)
            {
                currentApp.radioControlSetup();
            }

        }

        // Take semaphore for the radio control
        systemController_takeRadioControlMutex();
        
        // Run the radio control for the current app
        if (currentApp.radioControlRun != NULL)
        {
            currentApp.radioControlRun();
        }

        // Give semaphore for the radio control
        systemController_giveRadioControlMutex();

        // Delay for a while to avoid busy waiting
        vTaskDelay(pdMS_TO_TICKS(currentApp.radioControlDelayTime));

    }

}


/* App Functions */

NRF24L01P* radioControl_getRadioInstance(uint8_t index)
{

    // Check the index and return the corresponding radio instance
    if (index == 0)
    {
        return &radioControl.radio0;
    }
    else if (index == 1)
    {
        return &radioControl.radio1;
    }
    
    // Return NULL if the index is invalid
    return NULL;

}
