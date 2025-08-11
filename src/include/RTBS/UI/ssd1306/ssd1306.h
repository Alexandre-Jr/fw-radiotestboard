#ifndef SSD1306_H
#define SSD1306_H




// Include SSD1306 core
#include "ssd1306_core.h"
#include "ssd1306_display.h"

// Include SSD1306 MCU interface
#include "ssd1306_mcuInterface.h"




// Initialize the SSD1306 using MCU interface
void SSD1306_init(SSD1306 *ssd1306, 
                  uint8_t sdaPin, 
                  uint8_t sclPin, 
                  uint8_t i2cChannel);




#endif // SSD1306_H