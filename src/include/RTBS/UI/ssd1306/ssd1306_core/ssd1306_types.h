#ifndef SSD1306_TYPES_H
#define SSD1306_TYPES_H



// Include Types
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>




// SSD1306 struct
typedef struct SSD1306_struct
{

    /* SSD1306 pins */

    // I2C pins
    uint8_t sdaPin;     // Serial Data pin
    uint8_t sclPin;     // Serial Clock pin

    /* I2C variables */

    uint8_t i2cChannel; // I2C channel

    /* SSD1306 MCU functions */

    // Communicator functions
    void (*communicatorInit)(struct SSD1306_struct *ssd1306);                           
    void (*communicatorWrite)(struct SSD1306_struct *ssd1306, uint8_t *data, size_t length);     

} SSD1306;




#endif // SSD1306_TYPES_H