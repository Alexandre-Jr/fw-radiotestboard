// Prevent double definition
#ifndef SYSTEMAPPS_H
#define SYSTEMAPPS_H




// App type
typedef struct app_struct
{

    // App ID
    uint8_t appID;

    // App name
    char name[20];

    // App setup main function pointer
    void (*controllerSetup)(void);

    // App main function pointer
    void (*controllerRun)(void);

    // App end main function pointer
    void (*controllerEnd)(void);

    // main delay time in milliseconds
    uint32_t mainDelayTime;

    // App setup radio control function pointer
    void (*radioControlSetup)(void);

    // App radio control function pointer
    void (*radioControlRun)(void);

    // App end radio control function pointer
    void (*radioControlEnd)(void);

    // radio control delay time in milliseconds
    uint32_t radioControlDelayTime;

    // UI setup function pointer
    void (*UISetup)(void);

    // UI function pointer
    void (*UIRun)(void);

    // UI end function pointer
    void (*UIEnd)(void);

    // UI delay time in milliseconds
    uint32_t UIDelayTime;

} App;




#endif // SYSTEMAPPS_H