#ifndef SSD1306_MCUINTERFACE_H
#define SSD1306_MCUINTERFACE_H



// Include ssd1306 core
#include "ssd1306_core.h"

// Raspberry Pi Pico SDK includes
#include "pico/stdlib.h"
#include "hardware/i2c.h"




/* SSD1306 MCU Interface Functions */

// Configure the I2C interface for the SSD1306
void SSD1306_MCUI_i2cConfig(SSD1306 *ssd1306);

// Write data to the SSD1306 over I2C
void SSD1306_MCUI_i2cWrite(SSD1306 *ssd1306, uint8_t *data, size_t length);




#endif // SSD1306_MCUINTERFACE_H