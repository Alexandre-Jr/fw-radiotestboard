// Prevent double definition
#ifndef NRF24L01PTYPES_H
#define NRF24L01PTYPES_H




// Include Types
#include <string.h>
#include <stdbool.h>
#include <stdint.h>




// NRF24L01P struct
typedef struct NRF24L01P_struct
{

    /* NRF24l01P pins */

    // SPI pins
    uint8_t sckPin;     // Serial Clock pin
    uint8_t misoPin;    // Master In Slave Out pin
    uint8_t mosiPin;    // Master Out Slave In pin
    uint8_t csnPin;     // Chip Select Not pin

    // Function pins
    uint8_t cePin;      // Chip Enable pin
    #if NRF24L01P_IRQ_PIN_IS_AVAILABLE
    uint8_t irqPin;     // Interrupt Request pin
    #endif              // NRF24L01P_IRQ_PIN_IS_AVAILABLE

    /* SPI variables */

    uint8_t spiChannel; // SPI channel

    /* NRF24L01P MCU functions */

    // SPI functions
    void (*spiInit)(struct NRF24L01P_struct *nrf24l01p);                                        // Initialize SPI
    void (*spiWrite)(struct NRF24L01P_struct *nrf24l01p, uint8_t *data, uint8_t width);         // Write data to SPI
    void (*spiWriteRead)(struct NRF24L01P_struct *nrf24l01p, uint8_t *data, uint8_t width);     // Write and read data from SPI
    void (*setCSNPin)(struct NRF24L01P_struct *nrf24l01p, bool status);                         // Set CSN pin status

    // IRQ pin functions
    #if NRF24L01P_IRQ_PIN_IS_AVAILABLE
    void (*configIrqPin)(struct NRF24L01P_struct *nrf24l01p);                                   // Configure IRQ pin
    bool (*readIrqPin)(struct NRF24L01P_struct *nrf24l01p);                                     // Read IRQ pin status
    #endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

    // NRF24L01P functions
    void (*configCePin)(struct NRF24L01P_struct *nrf24l01p);                                    // Configure CE pin
    void (*setCePin)(struct NRF24L01P_struct *nrf24l01p, bool status);                          // Set CE pin status

    // Delay function
    void (*delayMs)(uint32_t ms);

} NRF24L01P;

#endif // NRF24L01PTYPES_H