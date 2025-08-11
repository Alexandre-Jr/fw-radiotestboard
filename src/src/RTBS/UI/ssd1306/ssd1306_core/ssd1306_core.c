// Link to the header file
#include "ssd1306_core.h"



/* SSD1306 Functions */

void SSD1306_core_init(SSD1306 *ssd1306, 
                  uint8_t sdaPin, 
                  uint8_t sclPin, 
                  uint8_t i2cChannel,
                  void (*communicatorInit)(SSD1306 *ssd1306), 
                  void (*communicatorWrite)(SSD1306 *ssd1306, uint8_t *data, size_t length))
{

    // Set the I2C pins
    ssd1306->sdaPin = sdaPin;
    ssd1306->sclPin = sclPin;

    // Set the I2C channel
    ssd1306->i2cChannel = i2cChannel;

    // Set the communicator functions
    ssd1306->communicatorInit = communicatorInit;
    ssd1306->communicatorWrite = communicatorWrite;

}

void SSD1306_config(SSD1306 *ssd1306)
{

    // Initialize the I2C interface
    ssd1306->communicatorInit(ssd1306);

}


/* I2C functions */

void SSD1306_sendSimpleCommand(SSD1306 *ssd1306, uint8_t command)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = 0x00; // Command mode
    buffer[1] = command; // Command byte

    // Send the command to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, 2);

}

void SSD1306_sendCommand(SSD1306 *ssd1306, uint8_t command, uint8_t *data, size_t length)
{

    // Command buffer
    uint8_t buffer[length + 2];

    // Set the command byte
    buffer[0] = 0x00; // Command mode
    buffer[1] = command; // Command byte

    // Copy the data to the buffer
    for (size_t i = 0; i < length; i++)
    {
        buffer[i + 2] = data[i];
    }

    // Send the command and data to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, length + 2);

}

void SSD1306_sendData(SSD1306 *ssd1306, uint8_t *data, size_t length)
{

    // Data buffer
    uint8_t buffer[length + 1];

    // Set the data byte
    buffer[0] = 0x40; // Data mode

    // Copy the data to the buffer
    for (size_t i = 0; i < length; i++)
    {
        buffer[i + 1] = data[i];
    }

    // Send the data to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, length + 1);

}


/* Command functions - Fundamental commands */

void SSD1306_setContrast(SSD1306 *ssd1306, uint8_t contrast)
{

    // Send the contrast command
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_CONTRAST, &contrast, 1);

}

void SSD1306_setDisplayAllOnResume(SSD1306 *ssd1306)
{

    // Send the all on resume command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_ALL_ON_RESUME);

}

void SSD1306_setDisplayAllOffResume(SSD1306 *ssd1306)
{

    // Send the all off resume command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_ALL_OFF_RESUME);

}

void SSD1306_setDisplayNormal(SSD1306 *ssd1306)
{

    // Send the normal display command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_NORMAL);

}

void SSD1306_setDisplayInverse(SSD1306 *ssd1306)
{

    // Send the inverse display command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_INVERSE);

}

void SSD1306_setDisplayOff(SSD1306 *ssd1306)
{

    // Send the display off command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_OFF);

}

void SSD1306_setDisplayOn(SSD1306 *ssd1306)
{

    // Send the display on command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DISPLAY_ON);

}


/* Scrolling commands */

void SSD1306_scrollRight(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage)
{

    // Command buffer
    uint8_t buffer[6];

    // Set the command byte
    buffer[0] = 0x00;       // Dummy byte for command mode
    buffer[1] = startPage; // Start page address
    buffer[2] = intervalOfFrames; // Interval of frames
    buffer[3] = endPage;   // End page address
    buffer[4] = 0x00;       // Dummy byte for command mode
    buffer[5] = 0xFF;       // Dummy byte for command mode

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SCROLL_RIGHT, buffer, 6);

}

void SSD1306_scrollLeft(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage)
{

    // Command buffer
    uint8_t buffer[6];

    // Set the command byte
    buffer[0] = 0x00;       // Dummy byte for command mode
    buffer[1] = startPage; // Start page address
    buffer[2] = intervalOfFrames; // Interval of frames
    buffer[3] = endPage;   // End page address
    buffer[4] = 0x00;       // Dummy byte for command mode
    buffer[5] = 0xFF;       // Dummy byte for command mode

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SCROLL_LEFT, buffer, 6);    

}

void SSD1306_scrollVerticalAndRight(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage, uint8_t verticalScrollingOffset)
{

    // Command buffer
    uint8_t buffer[5];

    // Set the command byte
    buffer[0] = 0x00;       // Dummy byte for command mode
    buffer[1] = startPage; // Start page address
    buffer[2] = intervalOfFrames; // Interval of frames
    buffer[3] = endPage;   // End page address
    buffer[4] = verticalScrollingOffset; // Vertical scrolling offset

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SCROLL_VERTICAL_AND__RIGHT, buffer, 5);

}

void SSD1306_scrollVerticalAndLeft(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage, uint8_t verticalScrollingOffset)
{

    // Command buffer
    uint8_t buffer[5];

    // Set the command byte
    buffer[0] = 0x00;       // Dummy byte for command mode
    buffer[1] = startPage; // Start page address
    buffer[2] = intervalOfFrames; // Interval of frames
    buffer[3] = endPage;   // End page address
    buffer[4] = verticalScrollingOffset; // Vertical scrolling offset

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SCROLL_VERTICAL_AND__LEFT, buffer, 5);

}

void SSD1306_deactivateScroll(SSD1306 *ssd1306)
{

    // Send the deactivate scroll command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_DEACTIVATE_SCROLL);

}

void SSD1306_activateScroll(SSD1306 *ssd1306)
{

    // Send the activate scroll command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_ACTIVATE_SCROLL);

}

void SSD1306_setVerticalScrollArea(SSD1306 *ssd1306, uint8_t topFixedArea, uint8_t scrollArea);


/* Addressing commands */

void SSD1306_setMemoryAddressingMode(SSD1306 *ssd1306, uint8_t mode)
{

    // Send the memory addressing mode command
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_MEMORY_ADDRESSING_MODE, &mode, 1);

}

void SSD1306_setColumnAddress(SSD1306 *ssd1306, uint8_t startColumn, uint8_t endColumn)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = startColumn; // Start column address
    buffer[1] = endColumn; // End column address

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_COLUMN_ADDRESS, buffer, 2);
}

void SSD1306_setPageAddress(SSD1306 *ssd1306, uint8_t startPage, uint8_t endPage)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = startPage; // Start page address
    buffer[1] = endPage; // End page address

    // Send the command to the SSD1306 OLED display
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_PAGE_ADDRESS, buffer, 2);

}

// (Only for page addressing mode)

void SSD1306_setLowerColumnStartAddress(SSD1306 *ssd1306, uint8_t address)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_LOWER_COLUMN_START_ADDRESS_0 | (address & 0x0F);

    // Send the command to the SSD1306 OLED display
    SSD1306_sendSimpleCommand(ssd1306, buffer[0]);

}

void SSD1306_setHigherColumnStartAddress(SSD1306 *ssd1306, uint8_t address)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_HIGHER_COLUMN_START_ADDRESS_0 | (address & 0x0F);

    // Send the command to the SSD1306 OLED display
    SSD1306_sendSimpleCommand(ssd1306, buffer[0]);

}

void SSD1306_setPageStartAddress(SSD1306 *ssd1306, uint8_t address)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_PAGE_START_ADDRESS_0 | (address & 0x07);

    // Send the command to the SSD1306 OLED display
    SSD1306_sendSimpleCommand(ssd1306, buffer[0]);

}


/* Hardware configuration commands */

void SSD1306_setStartLine(SSD1306 *ssd1306, uint8_t line)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_START_LINE | line;

    // Send the command to the SSD1306 OLED display
    SSD1306_sendSimpleCommand(ssd1306, buffer[0]);

}

void SSD1306_setSegmentRemap(SSD1306 *ssd1306, bool remap)
{

    // Command buffer
    uint8_t command = remap ? SSD1306_CMD_SET_SEGMENT_REMAP_1 : SSD1306_CMD_SET_SEGMENT_REMAP;

    // Send the segment remap command
    SSD1306_sendSimpleCommand(ssd1306, command);

}

void SSD1306_setMultiplexRatio(SSD1306 *ssd1306, uint8_t ratio)
{

    // Command buffer
    uint8_t buffer[1];

    buffer[0] = ratio;

    // Send the multiplex ratio command
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_MULTIPLEX_RATIO, buffer, 1);

}

void SSD1306_setComOutputScanDirection(SSD1306 *ssd1306, bool remap)
{

    // Command buffer
    uint8_t command = remap ? SSD1306_CMD_SET_COM_OUTPUT_SCAN_DIRECTION_REMAP : SSD1306_CMD_SET_COM_OUTPUT_SCAN_DIRECTION;

    // Send the COM output scan direction command
    SSD1306_sendSimpleCommand(ssd1306, command);

}

void SSD1306_setDisplayOffset(SSD1306 *ssd1306, uint8_t offset)
{

    // Command buffer
    uint8_t buffer[1];

    buffer[0] = offset;

    // Send the display offset command
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_DISPLAY_OFFSET, buffer, 1);

}

void SSD1306_setComPinsHardwareConfiguration(SSD1306 *ssd1306, uint8_t configuration)
{

    // Command buffer
    uint8_t buffer[1];

    buffer[0] = configuration;

    // Send the COM pins hardware configuration command
    SSD1306_sendCommand(ssd1306, SSD1306_CMD_SET_COM_PINS_HARDWARE_CONFIGURATION, buffer, 1);
    
}


/* Timing and driving scheme commands */

void SSD1306_setDisplayClockDivideRatio(SSD1306 *ssd1306, uint8_t divideRatio, 
                                        uint8_t oscillatorFrequency)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_DISPLAY_CLOCK_DIVIDE_RATIO_OSCILLATOR_FREQUENCY; // Command mode
    buffer[1] = (divideRatio << 4) | (oscillatorFrequency & 0x0F); // Combine divide ratio and oscillator frequency

    // Send the command to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, 2);

}

void SSD1306_setPreChargePeriod(SSD1306 *ssd1306, uint8_t periodPhase1, 
                                uint8_t periodPhase2)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_PRECHARGE_PERIOD; // Command mode
    buffer[1] = (periodPhase1 << 4) | (periodPhase2 & 0x0F); // Combine phase 1 and phase 2 periods

    // Send the command to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, 2);
    
}

void SSD1306_setVcomhDeselectLevel(SSD1306 *ssd1306, uint8_t level)
{

    // Command buffer
    uint8_t buffer[2];

    // Set the command byte
    buffer[0] = SSD1306_CMD_SET_VCOMH_DESELECT_LEVEL; // Command mode
    if (level == SSD1306_VALUE_VCOMH_DESELECT_LEVEL_0)
    {
        buffer[1] = SSD1306_VALUE_VCOMH_DESELECT_LEVEL_0; // 0.65 * Vcc
    }
    else if (level == SSD1306_VALUE_VCOMH_DESELECT_LEVEL_1)
    {
        buffer[1] = SSD1306_VALUE_VCOMH_DESELECT_LEVEL_1; // 0.77 * Vcc
    }
    else if (level == SSD1306_VALUE_VCOMH_DESELECT_LEVEL_2)
    {
        buffer[1] = SSD1306_VALUE_VCOMH_DESELECT_LEVEL_2; // 0.83 * Vcc
    }
    else
    {
        return; // Invalid level, do nothing
    }

    // Send the command to the SSD1306 OLED display
    ssd1306->communicatorWrite(ssd1306, buffer, 2);

}


/* Miscellaneous commands */

void SSD1306_sendNoOperation(SSD1306 *ssd1306)
{

    // Send the no-operation command
    SSD1306_sendSimpleCommand(ssd1306, SSD1306_CMD_NOP);

}


/* Charge pump command */

void SSD1306_setChargePump(SSD1306 *ssd1306, bool enable)
{

    // Command buffer
    uint8_t command = enable ? 0x8D : 0x8E; // 0x8D - Enable charge pump, 0x8E - Disable charge pump

    // Send the charge pump command
    SSD1306_sendSimpleCommand(ssd1306, command);

    // Set the charge pump to enable or disable
    SSD1306_sendSimpleCommand(ssd1306, enable ? 0x14 : 0x10);

}

