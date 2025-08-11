// Link to the header file
#include "systemController.h"




// Global variable for the system controller
SystemController systemController = {
    .currentApp = (App){0},
    .appList = {
        [APP_TEST_SELECTOR] = {
            .appID = APP_TEST_SELECTOR,
            .name = "Test Selector",
            .controllerSetup = testSelector_controllerSetup,
            .controllerRun = testSelector_controllerRun,
            .controllerEnd = testSelector_controllerEnd,
            .radioControlSetup = testSelector_radioControlSetup,
            .radioControlRun = testSelector_radioControlRun,
            .radioControlEnd = testSelector_radioControlEnd,
            .UISetup = testSelector_UISetup,
            .UIRun = testSelector_UIRun,
            .UIEnd = testSelector_UIEnd,
            .mainDelayTime = APP_TEST_SELECTOR_CONTROLLER_DELAY_TIME,
            .radioControlDelayTime = APP_TEST_SELECTOR_RADIO_CONTROL_DELAY_TIME,
            .UIDelayTime = APP_TEST_SELECTOR_UI_DELAY_TIME
        },
        [APP_PING_PONG_TEST] = {
            .appID = APP_PING_PONG_TEST,
            .name = "Ping Pong Test",
            .controllerSetup = pingpong_controllerSetup,
            .controllerRun = pingpong_controllerRun,
            .controllerEnd = pingpong_controllerEnd,
            .radioControlSetup = pingpong_radioControlSetup,
            .radioControlRun = pingpong_radioControlRun,
            .radioControlEnd = pingpong_radioControlEnd,
            .UISetup = pingpong_UISetup,
            .UIRun = pingpong_UIRun,
            .UIEnd = pingpong_UIEnd,
            .mainDelayTime = APP_PING_PONG_TEST_CONTROLLER_DELAY_TIME,
            .radioControlDelayTime = APP_PING_PONG_TEST_RADIO_CONTROL_DELAY_TIME,
            .UIDelayTime = APP_PING_PONG_TEST_UI_DELAY_TIME
        },
        [APP_PACKAGE_LOSS_TEST] = {
            .appID = APP_PACKAGE_LOSS_TEST,
            .name = "Package Loss Test",
            .controllerSetup = packageLoss_controllerSetup,
            .controllerRun = packageLoss_controllerRun,
            .controllerEnd = packageLoss_controllerEnd,
            .radioControlSetup = packageLoss_radioControlSetup,
            .radioControlRun = packageLoss_radioControlRun,
            .radioControlEnd = packageLoss_radioControlEnd,
            .UISetup = packageLoss_UISetup,
            .UIRun = packageLoss_UIRun,
            .UIEnd = packageLoss_UIEnd,
            .mainDelayTime = APP_PACKAGE_LOSS_TEST_CONTROLLER_DELAY_TIME,
            .radioControlDelayTime = APP_PACKAGE_LOSS_TEST_RADIO_CONTROL_DELAY_TIME,
            .UIDelayTime = APP_PACKAGE_LOSS_TEST_UI_DELAY_TIME
        },
        [APP_OUTBOARD_PINGPONG_TEST] = {
            .appID = APP_OUTBOARD_PINGPONG_TEST,
            .name = "OB Ping Pong Test",
            .controllerSetup = outBoardPingpong_controllerSetup,
            .controllerRun = outBoardPingpong_controllerRun,
            .controllerEnd = outBoardPingpong_controllerEnd,
            .radioControlSetup = outBoardPingpong_radioControlSetup,
            .radioControlRun = outBoardPingpong_radioControlRun,
            .radioControlEnd = outBoardPingpong_radioControlEnd,
            .UISetup = outBoardPingpong_UISetup,
            .UIRun = outBoardPingpong_UIRun,
            .UIEnd = outBoardPingpong_UIEnd,
            .mainDelayTime = APP_OUTBOARD_PINGPONG_TEST_CONTROLLER_DELAY_TIME,
            .radioControlDelayTime = APP_OUTBOARD_PINGPONG_TEST_RADIO_CONTROL_DELAY_TIME,
            .UIDelayTime = APP_OUTBOARD_PINGPONG_TEST_UI_DELAY_TIME
        }
    }
};




/* System Controller Functions */

bool systemController_config(int startAppIndex)
{

    // Create a mutex for the system controller
    systemController.systemControllerRadioControlMutex = xSemaphoreCreateMutex();
    systemController.systemControllerUIMutex = xSemaphoreCreateMutex();

    // Initialize the system controller
    systemController.currentApp = systemController.appList[startAppIndex];  // Initialize current app to zero

    // Set task handler for the system controller
    int status = systemController_setTaskHandler();

    return status;
    
}

bool systemController_setTaskHandler(void)
{

    // Create the system controller task
    int status = xTaskCreate(
        systemController_taskFunction,         
        "SystemControllerTask",                 
        SYSTEMCONTROLLER_TASK_STACK_SIZE,       
        NULL,                                   
        SYSTEMCONTROLLER_TASK_PRIORITY,        
        NULL                                   
    );

    if (!status) return false;

    return true;

}

void systemController_taskFunction(void * pvParameters)
{

    (void) pvParameters;

    // Set up current app
    systemController_setupCurrentApp_controller();

    // Main loop for the system controller
    for(;;)
    {

        // Run the current app controller
        systemController_runCurrentApp_controller();

        // Task delay for the main app controller
        vTaskDelay(pdMS_TO_TICKS(systemController.currentApp.mainDelayTime));


    }
}



/* Apps Functions */

void systemController_changeCurrentApp(uint8_t APP_INDEX)
{

    // Check if the app index is valid
    if (APP_INDEX < APP_NUMBER)
    {

        // End the current app if it exists
        systemController_endCurrentApp_controller();

        // Lock the mutex to ensure thread safety
        xSemaphoreTake(systemController.systemControllerRadioControlMutex, portMAX_DELAY);
        xSemaphoreTake(systemController.systemControllerUIMutex, portMAX_DELAY);

        // Change the current app
        systemController.currentApp = systemController.appList[APP_INDEX];

        // Unlock the mutex
        xSemaphoreGive(systemController.systemControllerRadioControlMutex);
        xSemaphoreGive(systemController.systemControllerUIMutex);

        // Setup the current app
        systemController_setupCurrentApp_controller();

    }

}

App * systemController_getAppList(void)
{

    // Return the app list
    return systemController.appList;

}

/* Modules Functions */

void systemController_setupCurrentApp_controller(void)
{

    // Check if the current app is set
    if (systemController.currentApp.controllerSetup != NULL)
    {

        // Call the controller setup function of the current app
        systemController.currentApp.controllerSetup();

    }
    
}

void systemController_runCurrentApp_controller(void)
{

    // Check if the current app is set
    if (systemController.currentApp.controllerRun != NULL)
    {

        // Call the controller run function of the current app
        systemController.currentApp.controllerRun();

    }

}

void systemController_endCurrentApp_controller(void)
{

    // Check if the current app is set
    if (systemController.currentApp.controllerEnd != NULL)
    {

        // Call the controller end function of the current app
        systemController.currentApp.controllerEnd();

    }

}

App systemController_getCurrentApp(void)
{

    // Return the current app
    return systemController.currentApp;

}

bool systemController_currentAppChanged(App * oldCurrentApp)
{

    // Check if the current app is different from the old current app
    if (systemController.currentApp.appID != oldCurrentApp->appID)
    {

        // Return true to indicate that the current app changed
        return true;

    }

    // Return false to indicate that the current app did not change
    return false;

}

void systemController_takeRadioControlMutex(void)
{

    // Take the radio control mutex
    xSemaphoreTake(systemController.systemControllerRadioControlMutex, portMAX_DELAY);

}

void systemController_giveRadioControlMutex(void)
{

    // Give the radio control mutex
    xSemaphoreGive(systemController.systemControllerRadioControlMutex);

}

void systemController_takeUIMutex(void)
{

    // Take the UI mutex
    xSemaphoreTake(systemController.systemControllerUIMutex, portMAX_DELAY);

}

void systemController_giveUIMutex(void)
{

    // Give the UI mutex
    xSemaphoreGive(systemController.systemControllerUIMutex);

}