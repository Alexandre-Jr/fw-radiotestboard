// Avoid double definition
#ifndef SSD1306_DISPLAY_H
#define SSD1306_DISPLAY_H




// Include dependencies
#include "ssd1306_types.h"
#include "ssd1306_commands.h"
#include "ssd1306_core.h"




/* Display Functions */

// Clear the display
void SSD1306_clearDisplay(SSD1306 *ssd1306);

// Set cursor position
void SSD1306_setCursor(SSD1306 *ssd1306, uint8_t x, uint8_t y);

// Draw a string
void SSD1306_drawString(SSD1306 *ssd1306, uint8_t x, uint8_t y, const char *str);

// Draw a Int32
void SSD1306_drawInt(SSD1306 *ssd1306, uint8_t x, uint8_t y, int32_t value);

// Draw an image
void SSD1306_drawImage(SSD1306 *ssd1306, uint8_t x, uint8_t y, const uint8_t *image, uint8_t width, uint8_t height);




#endif // SSD1306_DISPLAY_H