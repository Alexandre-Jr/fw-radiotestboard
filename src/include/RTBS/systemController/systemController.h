// Prevent double definition
#ifndef SYSTEMCONTROLLER_H
#define SYSTEMCONTROLLER_H




// FreeRTOS includes
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"

// Standard includes
#include <stdbool.h>

// Include dependencies
#include "systemApp.h"
#include "systemController_types.h"

// Include system apps
#include "app_pingpong_test.h"
#include "app_outBoardPingpong_test.h"
#include "app_testSelector.h"
#include "app_packageLoss_test.h"




// System Controller Configuration
#define SYSTEMCONTROLLER_TASK_STACK_SIZE 1024       // Stack size for the system controller task
#define SYSTEMCONTROLLER_TASK_PRIORITY 4            // Priority for the system controller task (lowr than UI and radio control, the controller only may change the current app, when the UI and radio control are not running)




/* System Controller Functions */

bool systemController_config(int startAppIndex);

bool systemController_setTaskHandler(void);

void systemController_taskFunction(void * pvParameters);

void systemController_setupCurrentApp_controller(void);
void systemController_runCurrentApp_controller(void);
void systemController_endCurrentApp_controller(void);



/* Apps Functions */

void systemController_changeCurrentApp(uint8_t APP_INDEX);

App * systemController_getAppList(void);



/* Modules Functions */

App systemController_getCurrentApp(void);

bool systemController_currentAppChanged(App * oldCurrentApp);

void systemController_takeRadioControlMutex(void);

void systemController_giveRadioControlMutex(void);

void systemController_takeUIMutex(void);

void systemController_giveUIMutex(void);




#endif // SYSTEMCONTROLLER_H