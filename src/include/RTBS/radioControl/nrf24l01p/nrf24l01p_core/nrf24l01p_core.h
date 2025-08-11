// Prevent double definition
#ifndef NRF24L01PCORE_H
#define NRF24L01PCORE_H




// Includes dependecies
#include "nrf24l01p_registerMap.h"
#include "nrf24l01p_commands.h"
#include "nrf24l01p_types.h"




// NRF24L01P Lib configuration
#define NRF24L01P_SPI_BAUDRATE 4000000     // 4 MHz of baudrate for SPI communication
#define NRF24L01P_IRQ_PIN_IS_AVAILABLE 0    // Set to 1 if IRQ pin is available, otherwise set to 0




/* NRF24L01P Functions */

// Initialize the NRF24L01P
#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
void NRF24L01P_core_init(NRF24L01P * nrf24l01p, 
                    void (*spiInit)(NRF24L01P *nrf24l01p),
                    void (*spiWrite)(NRF24L01P *nrf24l01p, uint8_t *data, uint8_t width),
                    void (*spiWriteRead)(NRF24L01P *nrf24l01p, uint8_t *data, uint8_t width),
                    void (*setCePin)(NRF24L01P *nrf24l01p, bool status),
                    void (*configCePin)(NRF24L01P *nrf24l01p),
                    void (*setCSNPin)(NRF24L01P *nrf24l01p, bool status),
                    void (*configIrqPin)(NRF24L01P *nrf24l01p),
                    bool (*readIrqPin)(NRF24L01P *nrf24l01p),
                    void (*delayMs)(uint32_t ms),
                    uint8_t sckPin,
                    uint8_t misoPin,
                    uint8_t mosiPin,
                    uint8_t csnPin,
                    uint8_t irqPin,
                    uint8_t cePin,
                    uint8_t spiChannel);
#else 
void NRF24L01P_core_init(NRF24L01P * nrf24l01p, 
                    void (*spiInit)(NRF24L01P *nrf24l01p),
                    void (*spiWrite)(NRF24L01P *nrf24l01p, uint8_t *data, uint8_t width),
                    void (*spiWriteRead)(NRF24L01P *nrf24l01p, uint8_t *data, uint8_t width),
                    void (*setCSNPin)(NRF24L01P *nrf24l01p, bool status),
                    void (*configCePin)(NRF24L01P *nrf24l01p),
                    void (*setCePin)(NRF24L01P *nrf24l01p, bool status),
                    void (*delayMs)(uint32_t ms),
                    uint8_t sckPin,
                    uint8_t misoPin,
                    uint8_t mosiPin,
                    uint8_t csnPin,
                    uint8_t cePin,
                    uint8_t spiChannel);
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

// Configure the NRF24L01P
void NRF24L01P_config(NRF24L01P * nrf24l01p);

// Reset the NRF24L01P
void NRF24L01P_reset(NRF24L01P * nrf24l01p);

// Set the CE pin
void NRF24L01P_setCePin(NRF24L01P * nrf24l01p, bool status);

// Read IRQ pin
#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
bool NRF24L01P_readIrqPin(NRF24L01P * nrf24l01p);
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

// SPI initialization
void NRF24L01P_spiInit(NRF24L01P * nrf24l01p);

// Set SPI function pins
void NRF24L01P_functionPinsInit(NRF24L01P * nrf24l01p);

// Clear registers and FIFOs
void NRF24L01P_clearRegAndFIFOs(NRF24L01P * nrf24l01p);

// Send payload
void NRF24L01P_sendPayload(NRF24L01P * nrf24l01p, uint8_t * txAddres, uint8_t adressWidth, uint8_t *data, uint8_t widthData, bool ack);




/* SPI elemetrary functions */

// Write SPI
void NRF24L01P_spiWrite(NRF24L01P * nrf24l01p, uint8_t * data, uint8_t width);

// Write and Read SPI
void NRF24L01P_spiWriteRead(NRF24L01P * nrf24l01p, uint8_t * data, uint8_t width);



/* Commands Functions */

// 0x00: R_REGISTER
void NRF24L01P_readReg(NRF24L01P * nrf24l01p, uint8_t reg, uint8_t * data, uint8_t width);

// 0x20: W_REGISTER
void NRF24L01P_writeReg(NRF24L01P * nrf24l01p, uint8_t reg, uint8_t * data, uint8_t width);

// 0x61: R_RX_PAYLOAD
void NRF24L01P_readRxPayload(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width);

// 0xA0: W_TX_PAYLOAD
void NRF24L01P_writeTxPayload(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width);

// 0xE1: FLUSH_TX
void NRF24L01P_flushTxFIFO(NRF24L01P * nrf24l01p);

// 0xE2: FLUSH_RX
void NRF24L01P_flushRxFIFO(NRF24L01P * nrf24l01p);

// 0xE3: REUSE_TX_PL
void NRF24L01P_reuseTxPayload(NRF24L01P * nrf24l01p);

// 0x60: R_RX_PL_WID
uint8_t NRF24L01P_readRxPlayloadWidth(NRF24L01P * nrf24l01p);

// 0xA8: W_ACK_PAYLOAD
void NRF24L01P_writeAckPayload(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t *data, uint8_t width);

// 0xB0: W_TX_PAYLOAD_NOACK
void NRF24L01P_writeTxPayloadNoAck(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width);

// 0xFF: NOP
void NRF24L01P_nop(NRF24L01P * nrf24l01p);



/* Read and Write register Functions */

// Reset registers
void NRF24L01P_resetRegisters(NRF24L01P * nrf24l01p);

// 0x00: CONFIG
void NRF24L01P_setMaskRxDr(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_setMaskTxDs(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_setMaskMaxRt(NRF24L01P * nrf24l01p, bool status);

void NRF24L01P_setEnCrc(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_setCrcO(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_powerUp(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_setRxMode(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_setTxMode(NRF24L01P * nrf24l01p, bool status);

// 0x01: EN_AA
void NRF24L01P_setEnAutoAck(NRF24L01P * nrf24l01p, uint8_t pipe, bool status);

// 0x02: EN_RXADDR
void NRF24L01P_setEnRxAddr(NRF24L01P * nrf24l01p, uint8_t pipe, bool status);

// 0x03: SETUP_AW
void NRF24L01P_setAddressWidth(NRF24L01P * nrf24l01p, uint8_t width);

// 0x04: SETUP_RETR
void NRF24L01P_setAutoRetransmitDelay(NRF24L01P * nrf24l01p, uint8_t delay);
void NRF24L01P_setAutoRetransmitCount(NRF24L01P * nrf24l01p, uint8_t count);

// 0x05: RF_CH
void NRF24L01P_setRfChannel(NRF24L01P * nrf24l01p, uint8_t channel);

// 0x06: RF_SETUP

void NRF24L01P_setContWaveMode(NRF24L01P * nrf24l01p, bool status);

void NRF24L01P_setRfDataRateLow(NRF24L01P * nrf24l01p, bool status);

void NRF24L01P_setRfDataRate(NRF24L01P * nrf24l01p, uint8_t rate);

// 0 => -18 dBm
// 1 => -12 dBm
// 2 => -6 dBm
// 3 => 0 dBm
void NRF24L01P_setRfOutputPower(NRF24L01P * nrf24l01p, uint8_t power);

// 0x07: STATUS
void NRF24L01P_clearRxDr(NRF24L01P * nrf24l01p);
void NRF24L01P_clearTxDs(NRF24L01P * nrf24l01p);
void NRF24L01P_clearMaxRt(NRF24L01P * nrf24l01p);

bool NRF24L01P_getRxDr(NRF24L01P * nrf24l01p);
bool NRF24L01P_getTxDs(NRF24L01P * nrf24l01p);
bool NRF24L01P_getMaxRt(NRF24L01P * nrf24l01p);

uint8_t NRF24L01P_getRxPNo(NRF24L01P * nrf24l01p);
bool NRF24L01P_getTxFull(NRF24L01P * nrf24l01p);

// 0x08: OBSERVE_TX
uint8_t NRF24L01P_getPlosCnt(NRF24L01P * nrf24l01p);
uint8_t NRF24L01P_getArcCnt(NRF24L01P * nrf24l01p);

// 0x09: CD
bool NRF24L01P_getCd(NRF24L01P * nrf24l01p);

// 0x0A
void NRF24L01P_setRxAddr(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t *address, uint8_t width);

// 0x10
void NRF24L01P_setTxAddr(NRF24L01P * nrf24l01p, uint8_t *address, uint8_t width);

// 0x11
void NRF24L01P_setRxPayloadWidth(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t width);

// 0x17
bool NRF24L01P_isTxEmpty(NRF24L01P * nrf24l01p);
bool NRF24L01P_isTxFull(NRF24L01P * nrf24l01p);
bool NRF24L01P_isRxEmpty(NRF24L01P * nrf24l01p);
bool NRF24L01P_isRxFull(NRF24L01P * nrf24l01p);

// 0x1C
void NRF24l01P_enableDynamicPayload(NRF24L01P * nrf24l01p, uint8_t lenghDataPipe, bool status);

// 0x1D
void NRF24l01P_enableDynamicPayloadLength(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_enablePayloadWithAck(NRF24L01P * nrf24l01p, bool status);
void NRF24L01P_enableNoAckPayload(NRF24L01P * nrf24l01p, bool status);

bool NRF24L01P_isDynamicPayloadEnabled(NRF24L01P * nrf24l01p);
bool NRF24L01P_isDynamicPayloadLengthEnabled(NRF24L01P * nrf24l01p);
bool NRF24L01P_isPayloadWithAckEnabled(NRF24L01P * nrf24l01p);





#endif // NRF24L01PCORE_H