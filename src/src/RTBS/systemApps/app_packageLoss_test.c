// Link to the header file
#include "app_packageLoss_test.h"




// Global variable for the package loss states
PackageLossStates packageLossVariables = {

    .radio0 = NULL,
    .radio1 = NULL,
    .display = NULL,
    .radio0_packageSendCount = 0,
    .radio0_packageReceivedCount = 0,
    .radio1_packageSendCount = 0,
    .radio1_packageReceivedCount = 0,
    .radioInTest = 0,
    .packageLossTestRunning = false

};




/* Package Loss App Functions */

void packageLoss_controllerSetup()
{


}

void packageLoss_controllerRun()
{

    // Check if any button is pressed to return to the test selector
    if (UI_getButtonState(LEFTBUTTON) == 1 || UI_getButtonState(RIGHTBUTTON) == 1 || UI_getButtonState(CENTERBUTTON) == 1)
    {

        // Set the current app to the test selector
        systemController_changeCurrentApp(APP_TEST_SELECTOR);

    }

}

void packageLoss_controllerEnd()
{


}

void packageLoss_radioControlSetup()
{

    // Get the radio instances
    packageLossVariables.radio0 = radioControl_getRadioInstance(0);
    packageLossVariables.radio1 = radioControl_getRadioInstance(1);

    // Configure the radios
    packageLoss_configureRadios(packageLossVariables.radio0);
    packageLoss_configureRadios(packageLossVariables.radio1);

    // Config package loss test variables
    packageLossVariables.radio0_packageSendCount = 0;
    packageLossVariables.radio0_packageReceivedCount = 0;
    packageLossVariables.radio1_packageSendCount = 0;
    packageLossVariables.radio1_packageReceivedCount = 0;
    packageLossVariables.radioInTest = 0;
    packageLossVariables.packageLossTestRunning = true;

}

void packageLoss_radioControlRun()
{

    // Check if the package loss test is running   
    if (packageLossVariables.packageLossTestRunning == false)
    {

        // If the package loss test is running, return
        return;

    }

    // Check if the radio in test is 0
    if (packageLossVariables.radioInTest == 0)
    {

        // Run the package loss test for radio 0
        packageLoss_packageLossTest(packageLossVariables.radio1, packageLossVariables.radio0);

        if (packageLossVariables.radio1_packageSendCount >= APP_PACKAGE_LOSS_MAX_PACKAGE_SEND_COUNT)
        {

            // If the maximum package send count is reached, stop the test
            packageLossVariables.packageLossTestRunning = true;

            // Set the radio in test to 1
            packageLossVariables.radioInTest = 1;

        }

        return;

    } 

    // Run the package loss test for radio 1
    packageLoss_packageLossTest(packageLossVariables.radio0, packageLossVariables.radio1);

    if (packageLossVariables.radio0_packageSendCount >= APP_PACKAGE_LOSS_MAX_PACKAGE_SEND_COUNT)
    {

        // If the maximum package send count is reached, stop the test
        packageLossVariables.packageLossTestRunning = false;

        // Set the radio in test to 0
        packageLossVariables.radioInTest = 0;

    }

}

void packageLoss_radioControlEnd()
{

    // Reset the radio regs
    NRF24L01P_reset(packageLossVariables.radio0);
    NRF24L01P_reset(packageLossVariables.radio1);

    // Reset the package loss and send variables
    packageLossVariables.radio0_packageSendCount = 0;
    packageLossVariables.radio0_packageReceivedCount = 0;
    packageLossVariables.radio1_packageSendCount = 0;
    packageLossVariables.radio1_packageReceivedCount = 0;
    packageLossVariables.radioInTest = 0;
    packageLossVariables.packageLossTestRunning = true;

}

void packageLoss_UISetup()
{

    // Initialize the SSD1306 display
    packageLossVariables.display = UI_getDisplayInstance();

    // Configure the display
    pingpong_configureDisplay(packageLossVariables.display);

    // Clear the display
    SSD1306_clearDisplay(packageLossVariables.display);

    // Put standard page on the display
    SSD1306_drawString(packageLossVariables.display, 12, 0, "Package Loss Test");

    SSD1306_drawString(packageLossVariables.display, 0, 4, "R0:");
    SSD1306_drawString(packageLossVariables.display, 0, 6, "R1:");

    SSD1306_drawString(packageLossVariables.display, 20, 4, "Send: ");
    SSD1306_drawString(packageLossVariables.display, 74, 4, "Recv: ");
    SSD1306_drawString(packageLossVariables.display, 20, 6, "Send: ");
    SSD1306_drawString(packageLossVariables.display, 74, 6, "Recv: ");

}

void packageLoss_UIRun()
{

    // Update the display with the current states
    
    // Test running status
    if (packageLossVariables.packageLossTestRunning)
    {

        // Draw the running status
        SSD1306_drawString(packageLossVariables.display, 30, 1, "Running...");

        if (packageLossVariables.radioInTest == 0)
        {

            // Draw the radio in test status
            SSD1306_drawString(packageLossVariables.display, 15, 2, "Radio 0 in test");

        } else 
        {

            // Draw the radio in test status
            SSD1306_drawString(packageLossVariables.display, 15, 2, "Radio 1 in test");

        }

    } else 
    {

        // Draw the finished status
    
        SSD1306_drawString(packageLossVariables.display, 30, 1, "Finished! ");

    }

    // Draw the package loss test status
    SSD1306_drawInt(packageLossVariables.display, 50, 4, packageLossVariables.radio0_packageSendCount);
    SSD1306_drawInt(packageLossVariables.display, 104, 4, packageLossVariables.radio0_packageReceivedCount);
    SSD1306_drawInt(packageLossVariables.display, 50, 6, packageLossVariables.radio1_packageSendCount);
    SSD1306_drawInt(packageLossVariables.display, 104, 6, packageLossVariables.radio1_packageReceivedCount);
    

}

void packageLoss_UIEnd()
{

    // Clear the display
    SSD1306_clearDisplay(packageLossVariables.display);

}



/* Auxiliary Functions */

void packageLoss_configureRadios(NRF24L01P *radio)
{

    // Configure the NRF24L01P radio register settings
    
    NRF24L01P_setMaskTxDs(radio, false);      
    NRF24L01P_setMaskRxDr(radio, false);   
    NRF24L01P_setMaskMaxRt(radio, false);      
    NRF24L01P_setEnCrc(radio, true);                // Enable CRC
    NRF24L01P_setCrcO(radio, false);                // Set CRC to 1 byte
    NRF24L01P_powerUp(radio, true);                 // Power up the radio
    
    NRF24L01P_setEnAutoAck(radio, 0, true);         // Enable auto acknowledgment for pipe 0
    NRF24L01P_setEnAutoAck(radio, 1, true);         // Enable auto acknowledgment for pipe 1

    NRF24L01P_setEnRxAddr(radio, 0, true);          // Enable RX address for pipe 0
    NRF24L01P_setEnRxAddr(radio, 1, true);          // Enable RX address for pipe 1

    NRF24L01P_setAddressWidth(radio, 3);            // Set address width to 5 bytes

    NRF24L01P_setAutoRetransmitDelay(radio, 0x0F);  // Set auto retransmit delay to 15 * 250us = 3.75ms
    NRF24L01P_setAutoRetransmitCount(radio, 0x00);  // Set auto retransmit count to 15

    NRF24L01P_setRfChannel(radio, 76);              // Set RF channel to 76 (2.476GHz)
    
    NRF24L01P_setRfDataRate(radio, 0x00);           // Set data rate to 1Mbps
    NRF24L01P_setRfOutputPower(radio, 0x00);        // Set RF power to -18dBm
    
    NRF24L01P_setRxPayloadWidth(radio, 0, 4);       // Set RX payload width for pipe 0 to 32 bytes
    NRF24L01P_setRxPayloadWidth(radio, 1, 4);       // Set RX payload width for pipe 1 to 32 bytes

    NRF24L01P_enableNoAckPayload(radio, true);      // Enable no ACK payload
    
    if (radio->spiChannel == 0)
    {

        // Set adress for radio 0
        NRF24L01P_setRxAddr(radio, 0, (uint8_t *)"R01", 3);     // Set RX address for pipe 0 for radio 0
        NRF24L01P_setRxAddr(radio, 1, (uint8_t *)"R01", 3);     // Set RX address for pipe 1 for radio 0

        return;

    }

    NRF24L01P_setRxAddr(radio, 0, (uint8_t *)"R01", 3);     // Set RX address for pipe 0 for radio 0
    NRF24L01P_setRxAddr(radio, 1, (uint8_t *)"R01", 3);     // Set RX address for pipe 1 for radio 0

}

void packageLoss_packageLossTest(NRF24L01P *radioTx, NRF24L01P *radioRx)
{

    // Reset data array
    uint8_t data[4] = {0, 0, 0, 0};
    
    // Set R1 to RX mode
    NRF24L01P_setRxMode(radioRx, true);
    NRF24L01P_setCePin(radioRx, true);

    // Send the payload
    NRF24L01P_setTxMode(radioTx, true);
    NRF24L01P_sendPayload(radioTx, (uint8_t[]){'R', '0', '1'}, 3, (uint8_t[]){'P', 'I', 'N', 'G'}, 4, false);
    
    // Check if the payload was sent (by TX DS flag)
    if (NRF24L01P_getTxDs(radioTx))
    {
        
        // Increment the packege set count for radio in tx
        if (packageLossVariables.radioInTest == 1)
        {

            // Increment the package send count for radio 0
            packageLossVariables.radio0_packageSendCount++;

        } else 
        {

            // Increment the package send count for radio 1
            packageLossVariables.radio1_packageSendCount++;

        }

        // Clear the TX_DS flag
        NRF24L01P_clearTxDs(radioTx);
    
    } else
    {

        NRF24L01P_reset(radioTx);
        packageLoss_configureRadios(radioTx);

    }

    // Wait for the payload to be received
    vTaskDelay(APP_PACKAGE_LOSS_WAITING_RECIEVE_TIME);

    // Read the payload if available
    if (!NRF24L01P_isRxEmpty(radioRx))
    {
        // Read the received payload
        NRF24L01P_readRxPayload(radioRx, data, 4);

        // Check if the payload is valid (recived ping)
        if (data[0] == 'P' || data[1] == 'I' || data[2] == 'N' || data[3] == 'G')
        {
            
            // Increment the package received count for the radio in test
            if (packageLossVariables.radioInTest == 1)
            {

                // Increment the package received count for radio 1
                packageLossVariables.radio1_packageReceivedCount++;

            } else 
            {

                // Increment the package received count for radio 0
                packageLossVariables.radio0_packageReceivedCount++;

            }

            // Clear the RX_DR flag and set CE pin low
            NRF24L01P_clearRxDr(radioRx);

        }
    } else 
    {
            
        NRF24L01P_reset(radioRx);
        packageLoss_configureRadios(radioRx); 
        printf("Error: Payload not recived!\n");

    }

    // Set R1 to TX mode
    NRF24L01P_setCePin(radioRx, false);

    // Reset data array
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    data[3] = 0;

}


void packageLoss_configureDisplay(SSD1306 *display)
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