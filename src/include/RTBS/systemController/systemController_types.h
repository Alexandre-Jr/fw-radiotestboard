// Prevent multiple inclusions of this header file
#ifndef SYSTEMCONTROLLER_TYPES_H
#define SYSTEMCONTROLLER_TYPES_H




/* Includes */
#include "systemApps_index.h"




// System Controller type
typedef struct systemController_struct
{
    
    App currentApp;                                         // Current app being run
    App appList[APP_NUMBER];                                // List of apps available in the system controller
    SemaphoreHandle_t systemControllerRadioControlMutex;    // Mutex for radio control
    SemaphoreHandle_t systemControllerUIMutex;              // Mutex for UI

} SystemController;




#endif // SYSTEMCONTROLLER_TYPES_H