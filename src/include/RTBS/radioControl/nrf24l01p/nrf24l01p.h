// Avoid double definition
#ifndef NRF24L01P_H
#define NRF24L01P_H




// Includes nrf24l01p core
#include "nrf24l01p_core.h"

// Include nrf24l01p mcu interface
#include "nrf24l01p_mcuInterface.h"




// NRF24L01P MCU Interface initialization
#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
void NRF24L01P_init(NRF24L01P * nrf24l01p, 
                     uint8_t sckPin, 
                     uint8_t misoPin, 
                     uint8_t mosiPin, 
                     uint8_t csnPin, 
                     uint8_t irqPin,
                     uint8_t cePin,
                     uint8_t spiChannel,
                     void (*delayMs)(uint32_t ms));
#else
void NRF24L01P_init(NRF24L01P * nrf24l01p, 
                     uint8_t sckPin, 
                     uint8_t misoPin, 
                     uint8_t mosiPin, 
                     uint8_t csnPin, 
                     uint8_t cePin,
                     uint8_t spiChannel,
                     void (*delayMs)(uint32_t ms));
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE




#endif // NRF24L01P_H