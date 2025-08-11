// Link to the header file
#include "nrf24l01p_mcuInterface.h"




/* NRF24L01P MCU Interface functions */

void NRF24L01P_MCUI_spiInit(NRF24L01P * nrf24l01p)
{

    // SPI module
    if (nrf24l01p->spiChannel == 0)
    {

        // Initialize SPI0
        spi_init(spi0, NRF24L01P_SPI_BAUDRATE); // Set SPI frequency
        spi_set_format(spi0, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST); // Set SPI format
    }
    else if (nrf24l01p->spiChannel == 1)
    {
        // Initialize SPI1
        spi_init(spi1, NRF24L01P_SPI_BAUDRATE); // Set SPI frequency
        spi_set_format(spi1, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST); // Set SPI format

    }

    // Set SPI pins
    gpio_set_function(nrf24l01p->sckPin, GPIO_FUNC_SPI); // Set SCK pin to SPI function
    gpio_set_function(nrf24l01p->misoPin, GPIO_FUNC_SPI); // Set MISO pin to SPI function
    gpio_set_function(nrf24l01p->mosiPin, GPIO_FUNC_SPI); // Set MOSI pin to SPI function
    gpio_init(nrf24l01p->csnPin); // Initialize CSN pin
    gpio_set_dir(nrf24l01p->csnPin, GPIO_OUT); // Set CSN pin as output

}

void NRF24L01P_MCUI_spiWrite(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width)
{

    // Write data over SPI
    if (nrf24l01p->spiChannel == 0)
    {
        spi_write_blocking(spi0, data, width); // Write data to SPI0
    }
    else if (nrf24l01p->spiChannel == 1)
    {
        spi_write_blocking(spi1, data, width); // Write data to SPI1
    }

}

void NRF24L01P_MCUI_spiWriteRead(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width)
{

    // Write and read data over SPI
    if (nrf24l01p->spiChannel == 0)
    {
        spi_write_read_blocking(spi0, data, data, width); // Write and read data to/from SPI0
    }
    else if (nrf24l01p->spiChannel == 1)
    {
        spi_write_read_blocking(spi1, data, data, width); // Write and read data to/from SPI1
    }

}

void NRF24L01P_MCUI_setCSNPin(NRF24L01P * nrf24l01p, bool status)
{

    // Set CSN pin status
    gpio_put(nrf24l01p->csnPin, status); // Set CSN pin low (active) or high (inactive)

}

#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
void NRF24L01P_MCUI_configIrqPin(NRF24L01P * nrf24l01p)
{

    // Initialize IRQ pin
    gpio_init(nrf24l01p->irqPin); // Initialize IRQ pin
    gpio_set_dir(nrf24l01p->irqPin, GPIO_IN); // Set IRQ pin as input

}

bool NRF24L01P_MCUI_readIrqPin(NRF24L01P * nrf24l01p)
{

    // Read IRQ pin status
    return gpio_get(nrf24l01p->irqPin); // Return the status of the IRQ pin (true if high, false if low)

}
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

void NRF24L01P_MCUI_configCePin(NRF24L01P * nrf24l01p)
{

    // Initialize CE pin
    gpio_init(nrf24l01p->cePin); // Initialize CE pin
    gpio_set_dir(nrf24l01p->cePin, GPIO_OUT); // Set CE pin as output
    NRF24L01P_MCUI_setCePin(nrf24l01p, false); // Set CE pin low (inactive)

}

void NRF24L01P_MCUI_setCePin(NRF24L01P * nrf24l01p, bool status)
{

    // Set CE pin status
    gpio_put(nrf24l01p->cePin, status); // Set CE pin low (inactive) or high (active)

}

void NRF24L01P_MCUI_delayMs(uint32_t ms)
{

    // Delay for the specified number of milliseconds
    //vTaskDelay(pdMS_TO_TICKS(ms)); // Use FreeRTOS delay function to wait for the specified time
    sleep_ms(ms); // Use sleep function to wait for the specified time

}