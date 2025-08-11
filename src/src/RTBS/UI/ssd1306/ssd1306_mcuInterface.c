// Link to the header file
#include "ssd1306_mcuInterface.h"




/* SSD1306 MCU Interface Functions */

// Configure the I2C interface for the SSD1306
void SSD1306_MCUI_i2cConfig(SSD1306 *ssd1306)
{

    // Initialize the I2C interface for the SSD1306 OLED display
    if (ssd1306->i2cChannel == 0)
    {
        i2c_init(i2c0, SSD1306_I2C_BAUDRATE);
    } else {
        i2c_init(i2c1, SSD1306_I2C_BAUDRATE);
    }


    gpio_set_function(ssd1306->sdaPin, GPIO_FUNC_I2C); // Set SDA pin to I2C function
    gpio_set_function(ssd1306->sclPin, GPIO_FUNC_I2C); // Set SCL pin to I2C function
    gpio_pull_up(ssd1306->sdaPin); // Enable pull-up resistor on SDA pin
    gpio_pull_up(ssd1306->sclPin); // Enable pull-up resistor on SCL pin

}

// Write data to the SSD1306 over I2C
void SSD1306_MCUI_i2cWrite(SSD1306 *ssd1306, uint8_t *data, size_t length)
{

    // Write data to the SSD1306 OLED display over I2C
    if (ssd1306->i2cChannel == 0)
    {
        i2c_write_blocking(i2c0, SSD1306_I2C_ADDRESS, data, length, false);
    } else {
        i2c_write_blocking(i2c1, SSD1306_I2C_ADDRESS, data, length, false);
    }

}
