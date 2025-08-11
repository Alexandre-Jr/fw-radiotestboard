// Link to the header file
#include "app_pingpong_test.h"




// Global variable for the ping pong states
PingPongStates pingpongVariables = {
    .radio0 = NULL,
    .radio1 = NULL,
    .display = NULL,
    .r0_rx = false,
    .r0_tx = false,
    .r1_rx = false,
    .r1_tx = false,
};




/* Ping Pong App Functions */

void pingpong_controllerSetup()
{


}

void pingpong_controllerRun()
{

    // Check if any button is pressed to return to the test selector
    if (UI_getButtonState(LEFTBUTTON) == 1 || UI_getButtonState(RIGHTBUTTON) == 1 || UI_getButtonState(CENTERBUTTON) == 1)
    {

        // Set the current app to the test selector
        systemController_changeCurrentApp(APP_TEST_SELECTOR);

    }

}

void pingpong_controllerEnd()
{


}

void pingpong_radioControlSetup()
{

    // Get the radio instances
    pingpongVariables.radio0 = radioControl_getRadioInstance(0);
    pingpongVariables.radio1 = radioControl_getRadioInstance(1);

    // Configure the radios
    pingpong_configureRadios(pingpongVariables.radio0);
    pingpong_configureRadios(pingpongVariables.radio1);

}

void pingpong_radioControlRun()
{
    
    /* R0 to R1 */

    // Reset data array
    uint8_t data[4] = {0, 0, 0, 0};
    
    // Set R1 to RX mode
    NRF24L01P_setRxMode(pingpongVariables.radio1, true);
    NRF24L01P_setCePin(pingpongVariables.radio1, true);

    // Send the payload
    NRF24L01P_setTxMode(pingpongVariables.radio0, true);
    NRF24L01P_sendPayload(pingpongVariables.radio0, (uint8_t[]){'R', '0', '0'}, 3, (uint8_t[]){'P', 'I', 'N', 'G'}, 4, false);
    
    // Check if the payload was sent (by TX DS flag)
    if (NRF24L01P_getTxDs(pingpongVariables.radio0))
    {
    
        // Set state R0 Tx to true
        pingpongVariables.r0_tx = true;

        // Clear the TX_DS flag
        NRF24L01P_clearTxDs(pingpongVariables.radio0);
    
    } else 
    {

        // Set state R0 Tx to false
        pingpongVariables.r0_tx = false;

    } 

    // Wait for the payload to be received
    vTaskDelay(10);

    // Read the payload if available
    if (!NRF24L01P_isRxEmpty(pingpongVariables.radio1))
    {
        // Read the received payload
        NRF24L01P_readRxPayload(pingpongVariables.radio1, data, 4);

        // Check if the payload is valid (recived ping)
        if (data[0] == 'P' || data[1] == 'I' || data[2] == 'N' || data[3] == 'G')
        {
            
            // Set state R1 Rx to true
            pingpongVariables.r1_rx = true;

            // Clear the RX_DR flag and set CE pin low
            NRF24L01P_clearRxDr(pingpongVariables.radio1);

        } 
        else 
        {

            // Set state R1 Rx to false
            pingpongVariables.r1_rx = false;
        
        }
    } else 
    {

        // Set state R1 Rx to false
        pingpongVariables.r1_rx = false;

    }

    // Set R1 to TX mode
    NRF24L01P_setCePin(pingpongVariables.radio1, false);

    // Reset data array
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    data[3] = 0;


    /* R1 to R0 */

    // Set R0 to RX mode
    NRF24L01P_setRxMode(pingpongVariables.radio0, true);
    NRF24L01P_setCePin(pingpongVariables.radio0, true);

    // Send the payload
    NRF24L01P_setTxMode(pingpongVariables.radio1, true);
    NRF24L01P_sendPayload(pingpongVariables.radio1, (uint8_t[]){'R', '0', '0'}, 3, (uint8_t[]){'P', 'O', 'N', 'G'}, 4, false);

    // Check if the payload was sent (by TX DS flag)
    if (NRF24L01P_getTxDs(pingpongVariables.radio1))
    {
    
        // Set state R1 Tx to true
        pingpongVariables.r1_tx = true;

        // Clear the TX_DS flag
        NRF24L01P_clearTxDs(pingpongVariables.radio1);
    
    }
    else 
    {

        // Set state R1 Tx to false
        pingpongVariables.r1_tx = false;

    }

    // Wait for the payload to be received
    vTaskDelay(10);

    // Read the payload if available
    if (!NRF24L01P_isRxEmpty(pingpongVariables.radio0))
    {
        // Read the received payload
        NRF24L01P_readRxPayload(pingpongVariables.radio0, data, 4);

        // Check if the payload is valid (recived pong)
        if (data[0] == 'P' || data[1] == 'O' || data[2] == 'N' || data[3] == 'G')
        {
            
            // Set state R0 Rx to true
            pingpongVariables.r0_rx = true;

            // Clear the RX_DR flag and set CE pin low
            NRF24L01P_clearRxDr(pingpongVariables.radio0);

        } else 
        {

            // Set state R0 Rx to false
            pingpongVariables.r0_rx = false;

        }
    }  else 
    {

        // Set state R1 Rx to false
        pingpongVariables.r0_rx = false;

    }

    // Set R0 to TX mode
    NRF24L01P_setCePin(pingpongVariables.radio0, false);

    // Reset data array
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
    data[3] = 0;

    // Try to reset the radio and reconfigure it
    if (pingpongVariables.r0_rx == false && pingpongVariables.r0_tx == false)
    {

        // Reset the radio 0
        NRF24L01P_reset(pingpongVariables.radio0);
        pingpong_configureRadios(pingpongVariables.radio0);

    }
    if (pingpongVariables.r1_rx == false && pingpongVariables.r1_tx == false)
    {

        // Reset the radio 1
        NRF24L01P_reset(pingpongVariables.radio1);
        pingpong_configureRadios(pingpongVariables.radio1);

    }

}

void pingpong_radioControlEnd()
{

    // Reset the radio regs
    NRF24L01P_reset(pingpongVariables.radio0);
    NRF24L01P_reset(pingpongVariables.radio1);

}

void pingpong_UISetup()
{

    // Initialize the SSD1306 display
    pingpongVariables.display = UI_getDisplayInstance();

    // Configure the display
    pingpong_configureDisplay(pingpongVariables.display);

    // Clear the display
    SSD1306_clearDisplay(pingpongVariables.display);

    // Put standard page on the display
    SSD1306_drawString(pingpongVariables.display, 22, 0, "Ping Pong Test");
    SSD1306_drawString(pingpongVariables.display, 10, 3, "R0TX:");
    SSD1306_drawString(pingpongVariables.display, 10, 5, "R0RX:");
    SSD1306_drawString(pingpongVariables.display, 74, 3, "R1TX:");
    SSD1306_drawString(pingpongVariables.display, 74, 5, "R1RX:");

}

void pingpong_UIRun()
{

    // Update the display with the current states
    SSD1306_drawString(pingpongVariables.display, 40, 3, pingpongVariables.r0_tx ? "YES" : "NO ");
    SSD1306_drawString(pingpongVariables.display, 40, 5, pingpongVariables.r0_rx ? "YES" : "NO ");
    SSD1306_drawString(pingpongVariables.display, 104, 3, pingpongVariables.r1_tx ? "YES" : "NO ");
    SSD1306_drawString(pingpongVariables.display, 104, 5, pingpongVariables.r1_rx ? "YES" : "NO ");

}

void pingpong_UIEnd()
{

    // Clear the display
    SSD1306_clearDisplay(pingpongVariables.display);

}



/* Auxiliary Functions */

void pingpong_configureRadios(NRF24L01P *radio)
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
        NRF24L01P_setRxAddr(radio, 0, (uint8_t *)"R00", 3);     // Set RX address for pipe 0 for radio 0
        NRF24L01P_setRxAddr(radio, 1, (uint8_t *)"R00", 3);     // Set RX address for pipe 1 for radio 0

        return;

    }

    NRF24L01P_setRxAddr(radio, 0, (uint8_t *)"R00", 3);     // Set RX address for pipe 0 for radio 0
    NRF24L01P_setRxAddr(radio, 1, (uint8_t *)"R00", 3);     // Set RX address for pipe 1 for radio 0

}

void pingpong_configureDisplay(SSD1306 *display)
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