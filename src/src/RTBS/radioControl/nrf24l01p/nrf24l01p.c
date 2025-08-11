// Link to the header file
#include "nrf24l01p.h"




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
                     void (*delayMs)(uint32_t ms))
{

    // Initialize the NRF24L01P core
    NRF24L01P_core_init(nrf24l01p, 
                        NRF24L01P_MCUI_spiInit,
                        NRF24L01P_MCUI_spiWrite,
                        NRF24L01P_MCUI_spiWriteRead,
                        NRF24L01P_MCUI_setCePin,
                        NRF24L01P_MCUI_configCePin,
                        NRF24L01P_MCUI_setCSNPin,
                        NRF24L01P_MCUI_configIrqPin,
                        NRF24L01P_MCUI_readIrqPin,
                        delayMs,
                        sckPin, misoPin, mosiPin, csnPin, irqPin, cePin, spiChannel);

}
#else
void NRF24L01P_init(NRF24L01P * nrf24l01p, 
                     uint8_t sckPin, 
                     uint8_t misoPin, 
                     uint8_t mosiPin, 
                     uint8_t csnPin, 
                     uint8_t cePin,
                     uint8_t spiChannel,
                     void (*delayMs)(uint32_t ms))
{

    // Initialize the NRF24L01P core
    NRF24L01P_core_init(nrf24l01p, 
                        NRF24L01P_MCUI_spiInit,
                        NRF24L01P_MCUI_spiWrite,
                        NRF24L01P_MCUI_spiWriteRead,
                        NRF24L01P_MCUI_setCSNPin,
                        NRF24L01P_MCUI_configCePin,
                        NRF24L01P_MCUI_setCePin,
                        delayMs,
                        sckPin, misoPin, mosiPin, csnPin, cePin, spiChannel);

}
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE