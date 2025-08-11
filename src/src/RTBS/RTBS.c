// Link to the headerfile: /System/system.h
#include "RTBS.h"
#include "RTBS_private.h"




/* Public Radio Test Board System Functions */

void RTBS_start(void)
{

    // Delay to allow the system to stabilize
    sleep_ms(STABILIZATION_TIME);

    // Check if the configuration is successful and start the tasks
    if(!RTBS_config())
    {

        RTBS_warningBlinkLEDForever();

    }

    RTBS_startTasks();

}



/* Private Radio Test Board System Functions */

static bool RTBS_config(void)
{

    // Initialize stdio of raspberry pi pico
    stdio_init_all();

    // Configure the system modules
    if (!radioControl_config()) return false;
    if (!UI_config()) return false;
    if (!systemController_config(START_APP_INDEX)) return false; 

    return true;

}

static void RTBS_startTasks(void)
{

    // Set the onboard LED to indicate that the system is starting
    RTBS_setOnStartupLED();

    // Start the FreeRTOS scheduler
    vTaskStartScheduler();

}


/* Debug Functions */

static void RTBS_setOnStartupLED(void)
{

    // Set the onboard LED to indicate that the system is starting
    gpio_init(DEBUG_LED_PIN);
    gpio_set_dir(DEBUG_LED_PIN, GPIO_OUT);
    gpio_put(DEBUG_LED_PIN, PIN_ON); 

}

static void RTBS_setWarningBlinkLED(void)
{

    // Blink the onboard LED to indicate a warning
    gpio_put(DEBUG_LED_PIN, PIN_OFF);
    sleep_ms(WARNING_BLINKING_TIME);
    gpio_put(DEBUG_LED_PIN, PIN_ON);
    sleep_ms(WARNING_BLINKING_TIME);

}

static void RTBS_warningBlinkLEDForever(void)
{

    while(1)
    {

        RTBS_setWarningBlinkLED();

    }

}


/* FreeRTOS Functions */

void vApplicationMallocFailedHook(void) 
{
    for(;;)
    {

        RTBS_setWarningBlinkLED();

    }
}

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName) 
{
    (void) xTask;
    (void) pcTaskName;

    for(;;)
    {

        RTBS_setWarningBlinkLED();

    }
}

void vApplicationTickHook(void) 
{
    
    
}
