// Link to the header file
#include "ssd1306.h"



// Initialize the SSD1306 using MCU interface
void SSD1306_init(SSD1306 *ssd1306, 
                  uint8_t sdaPin, 
                  uint8_t sclPin,  
                  uint8_t i2cChannel)
{

    SSD1306_core_init(ssd1306, 
                      sdaPin, 
                      sclPin,  
                      i2cChannel, 
                      SSD1306_MCUI_i2cConfig, 
                      SSD1306_MCUI_i2cWrite);

}
