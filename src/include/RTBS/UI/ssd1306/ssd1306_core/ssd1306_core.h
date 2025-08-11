#ifndef SSD1306_CORE_H
#define SSD1306_CORE_H




// Include dependencies
#include "ssd1306_types.h"
#include "ssd1306_commands.h"




// Configure the SSD1306 OLED display
#define SSD1306_I2C_ADDRESS 0x3C // Default I2C address for SSD1306 OLED display
#define SSD1306_I2C_BAUDRATE 400000 // 400kHz I2C speed




/* SSD1306 Functions */

// Initialize the SSD1306
void SSD1306_core_init(SSD1306 *ssd1306, 
                  uint8_t sdaPin, 
                  uint8_t sclPin, 
                  uint8_t i2cChannel,
                  void (*i2cInit)(SSD1306 *ssd1306), 
                  void (*i2cWrite)(SSD1306 *ssd1306, uint8_t *data, size_t length));

// Configure the SSD1306
void SSD1306_config(SSD1306 *ssd1306);


/* I2C functions */

// Send a simple command to the SSD1306
void SSD1306_sendSimpleCommand(SSD1306 *ssd1306, uint8_t command);

// Send a command with data to the SSD1306
void SSD1306_sendCommand(SSD1306 *ssd1306, uint8_t command, uint8_t *data, size_t length);

// Send data to the SSD1306
void SSD1306_sendData(SSD1306 *ssd1306, uint8_t *data, size_t length);


/* Command functions - Fundamental commands */

// Set the display contrast
void SSD1306_setContrast(SSD1306 *ssd1306, uint8_t contrast);

// Set the display to all on resume mode
void SSD1306_setDisplayAllOnResume(SSD1306 *ssd1306);

// Set the display to all off resume mode
void SSD1306_setDisplayAllOffResume(SSD1306 *ssd1306);

// Set the display to normal mode
void SSD1306_setDisplayNormal(SSD1306 *ssd1306);

// Set the display to inverse mode
void SSD1306_setDisplayInverse(SSD1306 *ssd1306);

// Turn the display off
void SSD1306_setDisplayOff(SSD1306 *ssd1306);

// Turn the display on
void SSD1306_setDisplayOn(SSD1306 *ssd1306);


/* Scrolling commands */

// Scroll the display to the right
void SSD1306_scrollRight(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage);

// Scroll the display to the left
void SSD1306_scrollLeft(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage);

// Scroll the display vertically and to the right
void SSD1306_scrollVerticalAndRight(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage, uint8_t verticalScrollingOffset);

// Scroll the display vertically and to the left
void SSD1306_scrollVerticalAndLeft(SSD1306 *ssd1306, uint8_t startPage, uint8_t intervalOfFrames, uint8_t endPage, uint8_t verticalScrollingOffset);

// Deactivate scrolling
void SSD1306_deactivateScroll(SSD1306 *ssd1306);

// Activate scrolling
void SSD1306_activateScroll(SSD1306 *ssd1306);

// Set the vertical scroll area
void SSD1306_setVerticalScrollArea(SSD1306 *ssd1306, uint8_t topFixedArea, uint8_t scrollArea);


/* Addressing commands */

// Set the memory addressing mode
// mode: 0x00 - Horizontal, 0x01 - Vertical, 0x02 - Page
void SSD1306_setMemoryAddressingMode(SSD1306 *ssd1306, uint8_t mode);

// Set the column address
void SSD1306_setColumnAddress(SSD1306 *ssd1306, uint8_t startColumn, uint8_t endColumn);

// Set the page address
void SSD1306_setPageAddress(SSD1306 *ssd1306, uint8_t startPage, uint8_t endPage);

// (Only for page addressing mode)

// Set the lower column start address
void SSD1306_setLowerColumnStartAddress(SSD1306 *ssd1306, uint8_t address);

// Set the higher column start address
void SSD1306_setHigherColumnStartAddress(SSD1306 *ssd1306, uint8_t address);

// Set the page start address
void SSD1306_setPageStartAddress(SSD1306 *ssd1306, uint8_t address);


/* Hardware configuration commands */

// Set the start line
void SSD1306_setStartLine(SSD1306 *ssd1306, uint8_t line);

// Set the segment remap
void SSD1306_setSegmentRemap(SSD1306 *ssd1306, bool remap);

// Set the multiplex ratio
void SSD1306_setMultiplexRatio(SSD1306 *ssd1306, uint8_t ratio);

// Set the COM output scan direction
void SSD1306_setComOutputScanDirection(SSD1306 *ssd1306, bool remap);

// Set the display offset
void SSD1306_setDisplayOffset(SSD1306 *ssd1306, uint8_t offset);

// Set the COM pins hardware configuration
void SSD1306_setComPinsHardwareConfiguration(SSD1306 *ssd1306, uint8_t configuration);


/* Timing and driving scheme commands */

// Set the display clock divide ratio and oscillator frequency
void SSD1306_setDisplayClockDivideRatio(SSD1306 *ssd1306, uint8_t divideRatio, 
                                        uint8_t oscillatorFrequency);

// Set the pre-charge period
void SSD1306_setPreChargePeriod(SSD1306 *ssd1306, uint8_t periodPhase1, 
                                uint8_t periodPhase2);

// Set the VCOMH deselect level
void SSD1306_setVcomhDeselectLevel(SSD1306 *ssd1306, uint8_t level);


/* Miscellaneous commands */

// Send a no-operation command
void SSD1306_sendNoOperation(SSD1306 *ssd1306);


/* Charge pump command */

// Set the charge pump
void SSD1306_setChargePump(SSD1306 *ssd1306, bool enable);


#endif // SSD1306_CORE_H