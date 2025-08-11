// Link to the header file
#include "app_testSelector.h"




// Global variable for the test selector states
TestSelectorStates testSelectorVariables = {
    .r0_isConnected = false,
    .r1_isConnected = false,
    .testIndexSelected = 1,  // Default to the first test
};



// Icons
const uint8_t icon_connected_8x8[] = {
    0x70, 0x88, 0x84, 0x82, 0x41, 0x21, 0x11, 0x0E
};

const uint8_t icon_disconnected_8x8[] = {
    0x70, 0x9A, 0x84, 0xC8, 0x13, 0x21, 0x59, 0x0E
};



/* Test Selection App Functions */

void testSelector_controllerSetup()
{



}

void testSelector_controllerRun()
{
    
    // Read left button
    if (UI_getButtonState(LEFTBUTTON) == 1)
    {
        // Decrease the test index
        if (testSelectorVariables.testIndexSelected > 1)
        {
            testSelectorVariables.testIndexSelected--;
        } else
        {

            // If the test index is 0, set it to the last test
            testSelectorVariables.testIndexSelected = APP_NUMBER - 1;

        }
    }

    // Read right button
    if (UI_getButtonState(RIGHTBUTTON) == 1)
    {
        // Increase the test index
        if (testSelectorVariables.testIndexSelected < APP_NUMBER - 1)
        {
            testSelectorVariables.testIndexSelected++;
        } else
        {

            // If the test index is the last test, set it to 1
            testSelectorVariables.testIndexSelected = 1;

        }
    }

    // Read center button
    if (UI_getButtonState(CENTERBUTTON) == 1)
    {
        systemController_changeCurrentApp(testSelectorVariables.testIndexSelected);
    }

}

void testSelector_controllerEnd()
{

    

}

void testSelector_radioControlSetup()
{

    // Get the radio instances
    testSelectorVariables.radio0 = radioControl_getRadioInstance(0);
    testSelectorVariables.radio1 = radioControl_getRadioInstance(1);

}

void testSelector_radioControlRun()
{

    // Check if the radio 0 is connected
    testSelectorVariables.r0_isConnected = testSelector_isConnectedToRadio(testSelectorVariables.radio0);

    // Check if the radio 1 is connected
    testSelectorVariables.r1_isConnected = testSelector_isConnectedToRadio(testSelectorVariables.radio1);
    
}

void testSelector_radioControlEnd()
{

    // Reset the radio regs
    NRF24L01P_reset(testSelectorVariables.radio0);
    NRF24L01P_reset(testSelectorVariables.radio1);

}

void testSelector_UISetup()
{

    // Initialize the SSD1306 display
    testSelectorVariables.display = UI_getDisplayInstance();

    // Get app list
    testSelectorVariables.appList = systemController_getAppList();

    // Configure the display
    testSelector_configureDisplay(testSelectorVariables.display);

    // Clear the display
    SSD1306_clearDisplay(testSelectorVariables.display);

    // Set the static text

    // Radio connected text
    SSD1306_drawString(testSelectorVariables.display, 20, 0, "R0");
    SSD1306_drawString(testSelectorVariables.display, 84, 0, "R1");


    // Test selector - tests options
    // Start with 1 because 0 is always the test selector
    for (uint8_t i = 1; i < APP_NUMBER; i++)
    {
        
        // Draw the test name
        SSD1306_drawString(testSelectorVariables.display, 6*3, i + 1, testSelectorVariables.appList[i].name);

    }
    
}

void testSelector_UIRun()
{

    // Update the display with the current states

    if (testSelectorVariables.r0_isConnected)
    {
        SSD1306_drawImage(testSelectorVariables.display, 40, 0, icon_connected_8x8, 8, 8);
    }
    else
    {
        SSD1306_drawImage(testSelectorVariables.display, 40, 0, icon_disconnected_8x8, 8, 8);
    }

    if (testSelectorVariables.r1_isConnected)
    {
        SSD1306_drawImage(testSelectorVariables.display, 104, 0, icon_connected_8x8, 8, 8);
    }
    else
    {
        SSD1306_drawImage(testSelectorVariables.display, 104, 0, icon_disconnected_8x8, 8, 8);
    }

    // Test selector - pointer and clear previous pointer

    for (uint8_t i = 1; i < APP_NUMBER; i++)
    {

        // Clear the previous pointer
        SSD1306_drawString(testSelectorVariables.display, 0, i + 1, " ");

        // Draw the pointer for the selected test
        if (i == testSelectorVariables.testIndexSelected)
        {
            SSD1306_drawString(testSelectorVariables.display, 0, i + 1, ">");
        }

    }



}

void testSelector_UIEnd()
{

    // Clear the display
    SSD1306_clearDisplay(testSelectorVariables.display);

}



/* Auxiliary Functions */

bool testSelector_isConnectedToRadio(NRF24L01P *radio)
{

    // Turn on the radio
    NRF24L01P_powerUp(radio, true);

    // Check if the radio is on
    uint8_t config;
    NRF24L01P_readReg(radio, NRF24L01P_REG_CONFIG, &config, 1);

    return (config & 0x02) == 0x02;

}

void testSelector_configureDisplay(SSD1306 *display)
{

    // Fundamental display configuration
    SSD1306_setContrast(display, 0xFF);                                             // Set contrast to maximum (0xFF)
    SSD1306_setDisplayAllOnResume(display);                                         // Set display to all on resume mode
    SSD1306_setDisplayNormal(display);                                              // Set display to normal mode
    SSD1306_setDisplayOn(display);                                                  // Turn the display off

    // Scrolling configuration
    SSD1306_deactivateScroll(display);                                              // Disable scrolling
    
    // Hardware Configuration
    SSD1306_setStartLine(display, 0x00);                                            // Set the start line to 0
    SSD1306_setSegmentRemap(display, true);                                         // Set segment remap to 0
    SSD1306_setMultiplexRatio(display, 0x3F);                                       // Set multiplex ratio to 63 (0x3F)
    SSD1306_setComOutputScanDirection(display, true);                               // Set COM output scan direction to normal
    SSD1306_setDisplayOffset(display, 0x00);                                        // Set display offset to 0
    SSD1306_setDisplayClockDivideRatio(display, 0x00, 0x08);                        // Set display clock divide ratio to 0x00 and oscillator frequency to 0x08
    SSD1306_setVcomhDeselectLevel(display, SSD1306_VALUE_VCOMH_DESELECT_LEVEL_0);   // Set VCOMH deselect level to 0.77
    SSD1306_setPreChargePeriod(display, 0x01, 0x0F);                                // Set pre-charge period to 15 (0xF1)


    // Charge Pump Configuration
    SSD1306_setChargePump(display, true); // Enable charge pump

}
