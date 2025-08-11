// Avoid double definition
#ifndef NRF24L01PMCUINTERFACE_H
#define NRF24L01PMCUINTERFACE_H




// Includes nrf24l01p core
#include "nrf24l01p_core.h"

// Include raspberry pi pico dependencies
#include "pico/stdlib.h"
#include "hardware/spi.h"

// Include FreeRTOS dependencies
#include "FreeRTOS.h"
#include "task.h"



/* MCU Interface functions */

// SPI initialization (all pins and spi module)
void NRF24L01P_MCUI_spiInit(NRF24L01P * nrf24l01p);

// SPI write
void NRF24L01P_MCUI_spiWrite(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width);

// SPI write and read
void NRF24L01P_MCUI_spiWriteRead(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width);

// Set CSN pin
void NRF24L01P_MCUI_setCSNPin(NRF24L01P * nrf24l01p, bool status);

// IRQ pin functions
#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
// Configure IRQ pin
void NRF24L01P_MCUI_configIrqPin(NRF24L01P * nrf24l01p);

// Read IRQ pin
bool NRF24L01P_MCUI_readIrqPin(NRF24L01P * nrf24l01p);
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

// Configure CE pin
void NRF24L01P_MCUI_configCePin(NRF24L01P * nrf24l01p);

// Set CE pin
void NRF24L01P_MCUI_setCePin(NRF24L01P * nrf24l01p, bool status);




#endif // NRF24L01PMCUINTERFACE_H