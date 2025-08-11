// Link to the header file
#include "nrf24l01p_core.h"




/* NRF24L01P Functions */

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
                    uint8_t spiChannel)
{

    // Initialize the NRF24L01P core structure
    nrf24l01p->spiInit = spiInit;
    nrf24l01p->spiWrite = spiWrite;
    nrf24l01p->spiWriteRead = spiWriteRead;
    nrf24l01p->setCSNPin = setCSNPin;
    nrf24l01p->configCePin = configCePin;
    nrf24l01p->setCePin = setCePin;
    nrf24l01p->configIrqPin = configIrqPin;
    nrf24l01p->readIrqPin = readIrqPin;
    nrf24l01p->delayMs = delayMs;

    // Set the pins
    nrf24l01p->sckPin = sckPin;
    nrf24l01p->misoPin = misoPin;
    nrf24l01p->mosiPin = mosiPin;
    nrf24l01p->csnPin = csnPin;
    nrf24l01p->irqPin = irqPin;
    nrf24l01p->cePin = cePin;
    nrf24l01p->spiChannel = spiChannel;

}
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
                    uint8_t spiChannel)
{

    // Initialize the NRF24L01P core structure
    nrf24l01p->spiInit = spiInit;
    nrf24l01p->spiWrite = spiWrite;
    nrf24l01p->spiWriteRead = spiWriteRead;
    nrf24l01p->setCSNPin = setCSNPin;
    nrf24l01p->configCePin = configCePin;
    nrf24l01p->setCePin = setCePin;
    nrf24l01p->delayMs = delayMs;

    // Set the pins
    nrf24l01p->sckPin = sckPin;
    nrf24l01p->misoPin = misoPin;
    nrf24l01p->mosiPin = mosiPin;
    nrf24l01p->csnPin = csnPin;
    nrf24l01p->cePin = cePin;
    nrf24l01p->spiChannel = spiChannel;

}
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

void NRF24L01P_config(NRF24L01P * nrf24l01p)
{

    // Initialize SPI
    NRF24L01P_spiInit(nrf24l01p);

    // Initialize function pins
    NRF24L01P_functionPinsInit(nrf24l01p);

    // Clear registers and FIFOs
    NRF24L01P_clearRegAndFIFOs(nrf24l01p);

}

void NRF24L01P_reset(NRF24L01P * nrf24l01p)
{
    
    // Reset the NRF24L01P by clearing registers and FIFOs
    NRF24L01P_clearRegAndFIFOs(nrf24l01p);

    // Reset registers to default values
    NRF24L01P_resetRegisters(nrf24l01p);

}

void NRF24L01P_setCePin(NRF24L01P * nrf24l01p, bool status)
{

    // Set the CE pin to the specified status
    nrf24l01p->setCePin(nrf24l01p, status);

}

#if NRF24L01P_IRQ_PIN_IS_AVAILABLE
bool NRF24L01P_readIrqPin(NRF24L01P * nrf24l01p)
{

    // Read the IRQ pin and return its status
    return nrf24l01p->readIrqPin(nrf24l01p);

}
#endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

void NRF24L01P_spiInit(NRF24L01P * nrf24l01p)
{

    // Initialize the SPI instance
    nrf24l01p->spiInit(nrf24l01p);

    // Set CSN pin high (inactive)
    nrf24l01p->setCSNPin(nrf24l01p, true); // Set CSN pin high (inactive)

}

void NRF24L01P_functionPinsInit(NRF24L01P * nrf24l01p)
{

    // Initialize CE pin
    nrf24l01p->configCePin(nrf24l01p);
    NRF24L01P_setCePin(nrf24l01p, false); // Set CE pin low (inactive)

    // Initialize IRQ pin
    #if NRF24L01P_IRQ_PIN_IS_AVAILABLE

    nrf24l01p->configIrqPin(nrf24l01p, nrf24l01p->irqPin);

    #endif // NRF24L01P_IRQ_PIN_IS_AVAILABLE

}

void NRF24L01P_clearRegAndFIFOs(NRF24L01P * nrf24l01p)
{

    // Flush TX FIFO
    NRF24L01P_flushTxFIFO(nrf24l01p);

    // Flush RX FIFO
    NRF24L01P_flushRxFIFO(nrf24l01p);

    // Clear status flags
    NRF24L01P_clearMaxRt(nrf24l01p);
    NRF24L01P_clearRxDr(nrf24l01p);
    NRF24L01P_clearTxDs(nrf24l01p);
}

void NRF24L01P_sendPayload(NRF24L01P * nrf24l01p, uint8_t * txAddres, uint8_t addressWidth, uint8_t *data, uint8_t widthData, bool ack)
{

    // Set the address
    NRF24L01P_setTxAddr(nrf24l01p, txAddres, addressWidth);

    if (ack)
    {

        // Write the payload with ACK
        NRF24L01P_writeTxPayload(nrf24l01p, data, widthData);

    } else {

        // Write the payload without ACK
        NRF24L01P_writeTxPayloadNoAck(nrf24l01p, data, widthData);

    }
    
    // Set the CE pin high
    NRF24L01P_setCePin(nrf24l01p, true);
    
    // Timeout
    nrf24l01p->delayMs(10); // Wait for 10 microseconds to allow the transmission to start

    // Set the CE pin low
    NRF24L01P_setCePin(nrf24l01p, false);

}



/* SPI elementary functions */

void NRF24L01P_spiWrite(NRF24L01P * nrf24l01p, uint8_t * data, uint8_t width)
{

    // Send data over SPI
    nrf24l01p->setCSNPin(nrf24l01p, false);                                    // Set CSN low (active)
    nrf24l01p->spiWrite(nrf24l01p, data, width);                             // Write data
    nrf24l01p->setCSNPin(nrf24l01p, true);                                     // Set CSN high (inactive)

}

void NRF24L01P_spiWriteRead(NRF24L01P * nrf24l01p, uint8_t * data, uint8_t width)
{

    // Write and Read data over SPI
    nrf24l01p->setCSNPin(nrf24l01p, false);                                    // Set CSN low (active)
    nrf24l01p->spiWriteRead(nrf24l01p, data, width);                          // Write and read data
    nrf24l01p->setCSNPin(nrf24l01p, true);                                     // Set CSN high (inactive)

}


/* Commands Functions */

void NRF24L01P_readReg(NRF24L01P * nrf24l01p, uint8_t reg, uint8_t * data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_R_REGISTER | reg;                // Set the read command with the register address

    // Send the command and read the data
    NRF24L01P_spiWriteRead(nrf24l01p, command, 1 + width);  // Write command and read data

    // Fill data
    for (int i = 0; i < width; i++)
    {

        data[i] = command[i + 1];

    }
    

}

void NRF24L01P_writeReg(NRF24L01P * nrf24l01p, uint8_t reg, uint8_t * data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_W_REGISTER | reg;                // Set the write command with the register address

    // Fill data
    for (int i = 0; i < width; i++)
    {

        command[i + 1] = data[i];

    }

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1 + width);      // Write command and data

}

void NRF24L01P_readRxPayload(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_R_RX_PAYLOAD;                    // Set the read RX payload command

    // Send the command and read the data
    NRF24L01P_spiWriteRead(nrf24l01p, command, 1 + width);  // Write command and read data

    // Fill data
    for (int i = 0; i < width; i++)
    {

        data[i] = command[i + 1];

    }

}

void NRF24L01P_writeTxPayload(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_W_TX_PAYLOAD;                // Set the write TX payload command

    // Fill data
    for (int i = 0; i < width; i++)
    {

        command[i + 1] = data[i];

    }

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1 + width);  // Write command and data

}

void NRF24L01P_flushTxFIFO(NRF24L01P * nrf24l01p)
{

    // Command buffer
    uint8_t command[1];
    command[0] = NRF24L01P_CMD_FLUSH_TX;            // Set the flush TX command

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1);  // Write command

}

void NRF24L01P_flushRxFIFO(NRF24L01P * nrf24l01p)
{

    // Command buffer
    uint8_t command[1];
    command[0] = NRF24L01P_CMD_FLUSH_RX;            // Set the flush RX command

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1);  // Write command

}

void NRF24L01P_reuseTxPayload(NRF24L01P * nrf24l01p)
{

    // Command buffer
    uint8_t command[1];
    command[0] = NRF24L01P_CMD_REUSE_TX_PL;         // Set the reuse TX payload command

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1);  // Write command

}

uint8_t NRF24L01P_readRxPlayloadWidth(NRF24L01P * nrf24l01p)
{

    // Command buffer
    uint8_t command[1];
    command[0] = NRF24L01P_CMD_R_RX_PL_WID;         // Set the read RX payload width command

    // Send the command and read the data
    NRF24L01P_spiWrite(nrf24l01p, command, 1);  // Write command

    return command[0];                          // Return the payload width

}

void NRF24L01P_writeAckPayload(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t *data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_W_ACK_PAYLOAD | (pipe & 0x07);   // Set the write ACK payload command with the pipe number

    // Fill data
    for (int i = 0; i < width; i++)
    {

        command[i + 1] = data[i];

    }

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1 + width);      // Write command and data

}

void NRF24L01P_writeTxPayloadNoAck(NRF24L01P * nrf24l01p, uint8_t *data, uint8_t width)
{

    // Command buffer
    uint8_t command[1 + width];
    command[0] = NRF24L01P_CMD_W_TX_PAYLOAD_NOACK;              // Set the write TX payload no ACK command

    // Fill data
    for (int i = 0; i < width; i++)
    {

        command[i + 1] = data[i];

    }

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1 + width);      // Write command and data

}

void NRF24L01P_nop(NRF24L01P * nrf24l01p)
{

    // Command buffer
    uint8_t command[1];
    command[0] = NRF24L01P_CMD_NOP;                             // Set the NOP command

    // Send the command
    NRF24L01P_spiWrite(nrf24l01p, command, 1);              // Write command

}



/* Read and Write register Functions*/

// Reset registers
void NRF24L01P_resetRegisters(NRF24L01P * nrf24l01p)
{

    // 0x00: CONFIG
    uint8_t defaultValue = NRF24L01P_REG_CONFIG_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &defaultValue, 1);

    // 0x01: EN_AA
    defaultValue = NRF24L01P_REG_EN_AA_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_EN_AA, &defaultValue, 1);

    // 0x02: EN_RXADDR
    defaultValue = NRF24L01P_REG_EN_RXADDR_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_EN_RXADDR, &defaultValue, 1);

    // 0x03: SETUP_AW
    defaultValue = NRF24L01P_REG_SETUP_AW_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_SETUP_AW, &defaultValue, 1);

    // 0x04: SETUP_RETR
    defaultValue = NRF24L01P_REG_SETUP_RETR_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_SETUP_RETR, &defaultValue, 1);

    // 0x05: RF_CH
    defaultValue = NRF24L01P_REG_RF_CH_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_CH, &defaultValue, 1);

    // 0x06: RF_SETUP
    defaultValue = NRF24L01P_REG_RF_SETUP_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &defaultValue, 1);

    // 0x07: STATUS
    defaultValue = NRF24L01P_REG_STATUS_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_STATUS, &defaultValue, 1);

    // 0x08: OBSERVE_TX
    defaultValue = NRF24L01P_REG_OBSERVE_TX_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_OBSERVE_TX, &defaultValue, 1);

    // 0x09: CD
    defaultValue = NRF24L01P_REG_CD_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CD, &defaultValue, 1);

    // 0x0A: RX_ADDR_P0
    uint8_t rxAddrP0[NRF24L01P_REG_RX_ADDR_DEFAULT_WIDTH] = {
        NRF24L01P_REG_RX_ADDR_P0_DEFAULT_VALUE, // First byte
        NRF24L01P_REG_RX_ADDR_P0_DEFAULT_VALUE, // Second byte
        NRF24L01P_REG_RX_ADDR_P0_DEFAULT_VALUE, // Third byte
        NRF24L01P_REG_RX_ADDR_P0_DEFAULT_VALUE, // Fourth byte
        NRF24L01P_REG_RX_ADDR_P0_DEFAULT_VALUE  // Fifth byte
    };
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P0, rxAddrP0, NRF24L01P_REG_RX_ADDR_DEFAULT_WIDTH);

    // 0x0B: RX_ADDR_P1
    uint8_t rxAddrP1[NRF24L01P_REG_RX_ADDR_DEFAULT_WIDTH] = {
        NRF24L01P_REG_RX_ADDR_P1_DEFAULT_VALUE, // First byte
        NRF24L01P_REG_RX_ADDR_P1_DEFAULT_VALUE, // Second byte
        NRF24L01P_REG_RX_ADDR_P1_DEFAULT_VALUE, // Third byte
        NRF24L01P_REG_RX_ADDR_P1_DEFAULT_VALUE, // Fourth byte
        NRF24L01P_REG_RX_ADDR_P1_DEFAULT_VALUE  // Fifth byte
    };
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P1, rxAddrP1, NRF24L01P_REG_RX_ADDR_DEFAULT_WIDTH);

    // 0x0C: RX_ADDR_P2
    defaultValue = NRF24L01P_REG_RX_ADDR_P2_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P2, &defaultValue, 1);

    // 0x0D: RX_ADDR_P3
    defaultValue = NRF24L01P_REG_RX_ADDR_P3_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P3, &defaultValue, 1);

    // 0x0E: RX_ADDR_P4
    defaultValue = NRF24L01P_REG_RX_ADDR_P4_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P4, &defaultValue, 1);

    // 0x0F: RX_ADDR_P5
    defaultValue = NRF24L01P_REG_RX_ADDR_P5_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P5, &defaultValue, 1);

    // 0x10: TX_ADDR
    uint8_t txAddr[NRF24L01P_REG_TX_ADDR_DEFAULT_WIDTH] = {
        NRF24L01P_REG_TX_ADDR_DEFAULT_VALUE, // First byte
        NRF24L01P_REG_TX_ADDR_DEFAULT_VALUE, // Second byte
        NRF24L01P_REG_TX_ADDR_DEFAULT_VALUE, // Third byte
        NRF24L01P_REG_TX_ADDR_DEFAULT_VALUE, // Fourth byte
        NRF24L01P_REG_TX_ADDR_DEFAULT_VALUE  // Fifth byte
    };
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_TX_ADDR, txAddr, NRF24L01P_REG_TX_ADDR_DEFAULT_WIDTH);

    // 0x11: RX_PW_P0
    defaultValue = NRF24L01P_REG_RX_PW_P0_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P0, &defaultValue, 1);

    // 0x12: RX_PW_P1
    defaultValue = NRF24L01P_REG_RX_PW_P1_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P1, &defaultValue, 1);

    // 0x13: RX_PW_P2
    defaultValue = NRF24L01P_REG_RX_PW_P2_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P2, &defaultValue, 1);

    // 0x14: RX_PW_P3
    defaultValue = NRF24L01P_REG_RX_PW_P3_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P3, &defaultValue, 1);

    // 0x15: RX_PW_P4
    defaultValue = NRF24L01P_REG_RX_PW_P4_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P4, &defaultValue, 1);

    // 0x16: RX_PW_P5
    defaultValue = NRF24L01P_REG_RX_PW_P5_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P5, &defaultValue, 1);

    // 0x17: FIFO_STATUS
    defaultValue = NRF24L01P_REG_FIFO_STATUS_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_FIFO_STATUS, &defaultValue, 1);

    // 0x1C: DYNPD
    defaultValue = NRF24L01P_REG_DYNPD_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_DYNPD, &defaultValue, 1);

    // 0x1D: FEATURE
    defaultValue = NRF24L01P_REG_FEATURE_DEFAULT_VALUE;
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_FEATURE, &defaultValue, 1);
}

// 0x00: CONFIG
void NRF24L01P_setMaskRxDr(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 6) : reg & ~(1 << 6);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setMaskTxDs(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 5) : reg & ~(1 << 5);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setMaskMaxRt(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 4) : reg & ~(1 << 4);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setEnCrc(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 3) : reg & ~(1 << 3);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setCrcO(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 2) : reg & ~(1 << 2);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_powerUp(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | (1 << 1) : reg & ~(1 << 1);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setRxMode(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg | ( 1 << 0) : reg & ~( 1 << 0);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}

void NRF24L01P_setTxMode(NRF24L01P * nrf24l01p, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

    // Set the mask
    reg = status ? reg & ~( 1 << 0) : reg | ( 1 << 0);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_CONFIG, &reg, 1);

}


// 0x01: EN_AA
void NRF24L01P_setEnAutoAck(NRF24L01P * nrf24l01p, uint8_t pipe, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_EN_AA, &reg, 1);

    // Set the mask
    reg = status ? reg | ( 1 << pipe) : reg & ~( 1 << pipe);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_EN_AA, &reg, 1);

}

// 0x02: EN_RXADDR
void NRF24L01P_setEnRxAddr(NRF24L01P * nrf24l01p, uint8_t pipe, bool status)
{

    // Get the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_EN_RXADDR, &reg, 1);

    // Set the mask
    reg = status ? reg | ((uint8_t) 1 << pipe) : reg & ~((uint8_t) 1 << pipe);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_EN_RXADDR, &reg, 1);

}

// 0x03: SETUP_AW
void NRF24L01P_setAddressWidth(NRF24L01P * nrf24l01p, uint8_t width)
{

    // Check the width
    if (width < 3 || width > 5)
    {
        return;
    }

    // Set the width code
    width = 0x01 + (width - 3);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_SETUP_AW, &width, 1);

}

// 0x04: SETUP_RETR
void NRF24L01P_setAutoRetransmitDelay(NRF24L01P * nrf24l01p, uint8_t delay)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_SETUP_RETR, &reg, 1);

    // Set the delay
    reg = (reg & 0x0F) | (delay << 4);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_SETUP_RETR, &reg, 1);

}

void NRF24L01P_setAutoRetransmitCount(NRF24L01P * nrf24l01p, uint8_t count)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_SETUP_RETR, &reg, 1);

    // Set the count
    reg = (reg & 0xF0) | count;

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_SETUP_RETR, &reg, 1);    

}

// 0x05: RF_CH
void NRF24L01P_setRfChannel(NRF24L01P * nrf24l01p, uint8_t channel)
{

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_CH, &channel, 1);

}

// 0x06: RF_SETUP

void NRF24L01P_setContWaveMode(NRF24L01P * nrf24l01p, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

    // Set the mode
    reg = status ? reg | (1 << 7) : reg & ~(1 << 7);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

}

void NRF24L01P_setRfDataRateLow(NRF24L01P * nrf24l01p, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

    // Set the data rate low
    reg = status ? reg | (1 << 5) : reg & ~(1 << 5);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

}

void NRF24L01P_setRfDataRate(NRF24L01P * nrf24l01p, uint8_t rate)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

    // Set the rate
    reg = (reg & 0xD7) | ((rate & 0x01) << 3 | (rate & 0x02) << 5);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

}

void NRF24L01P_setRfOutputPower(NRF24L01P * nrf24l01p, uint8_t power)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

    // Set the power
    reg = (reg & 0xF8) | ((power) << 1);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RF_SETUP, &reg, 1);

}

// 0x07: STATUS
void NRF24L01P_clearRxDr(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Set the status
    reg = reg | (1 << 6);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

}

void NRF24L01P_clearTxDs(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Set the status
    reg = reg | (1 << 5);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

}

void NRF24L01P_clearMaxRt(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Set the status
    reg = reg | (1 << 4);

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

}

bool NRF24L01P_getRxDr(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x40) == 0x40);

}

bool NRF24L01P_getTxDs(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x20) == 0x20);

}

bool NRF24L01P_getMaxRt(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x10) == 0x10);

}

uint8_t NRF24L01P_getRxPNo(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Return the status
    return (reg & 0x0E) >> 1;

}

bool NRF24L01P_getTxFull(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_STATUS, &reg, 1);

    // Return the status
    return (reg & 0x01) == 0x01;

}

// 0x08: OBSERVE_TX
uint8_t NRF24L01P_getPlosCnt(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_OBSERVE_TX, &reg, 1);

    // Return the status
    return (reg & 0xF0) >> 4;

}

uint8_t NRF24L01P_getArcCnt(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_OBSERVE_TX, &reg, 1);

    // Return the status
    return (reg & 0x0F);

}

// 0x09: CD
bool NRF24L01P_getCd(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_CD, &reg, 1);

    // Return the status
    return (reg & 0x01) == 0x01;

}

// 0x0A
void NRF24L01P_setRxAddr(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t *address, uint8_t width)
{

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_ADDR_P0 + pipe, address, width);

}

// 0x10
void NRF24L01P_setTxAddr(NRF24L01P * nrf24l01p, uint8_t *address, uint8_t width)
{

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_TX_ADDR, address, width);

}

// 0x11 - 0x16
void NRF24L01P_setRxPayloadWidth(NRF24L01P * nrf24l01p, uint8_t pipe, uint8_t width)
{

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_RX_PW_P0 + pipe, &width, 1);

}

// 0x17
bool NRF24L01P_isTxEmpty(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FIFO_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x10) == 0x10);

}

bool NRF24L01P_isTxFull(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FIFO_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x20) == 0x20);

}

bool NRF24L01P_isRxEmpty(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FIFO_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x01) == 0x01);

}

bool NRF24L01P_isRxFull(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FIFO_STATUS, &reg, 1);

    // Return the status
    return ((reg & 0x02) == 0x02);

}

// 0x1C
void NRF24l01P_enableDynamicPayload(NRF24L01P * nrf24l01p, uint8_t lenghDataPipe, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_DYNPD, &reg, 1);

    // Set the mask
    if (status)
    {
        reg |= (1 << lenghDataPipe);
    }
    else
    {
        reg &= ~(1 << lenghDataPipe);
    }

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_DYNPD, &reg, 1);

}

// 0x1D
void NRF24l01P_enableDynamicPayloadLength(NRF24L01P * nrf24l01p, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Set the mask
    if (status)
    {
        reg |= (1 << 2);
    }
    else
    {
        reg &= ~(1 << 2);
    }

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

}

void NRF24L01P_enablePayloadWithAck(NRF24L01P * nrf24l01p, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Set the mask
    if (status)
    {
        reg |= (1 << 1);
    }
    else
    {
        reg &= ~(1 << 1);
    }

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

}

void NRF24L01P_enableNoAckPayload(NRF24L01P * nrf24l01p, bool status)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Set the mask
    if (status)
    {
        reg |= (1 << 0);
    }
    else
    {
        reg &= ~(1 << 0);
    }

    // Write the register
    NRF24L01P_writeReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

}

bool NRF24L01P_isDynamicPayloadEnabled(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Return the status
    return ((reg & 0x04) == 0x04);

}

bool NRF24L01P_isDynamicPayloadLengthEnabled(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Return the status
    return ((reg & 0x02) == 0x02);

}

bool NRF24L01P_isPayloadWithAckEnabled(NRF24L01P * nrf24l01p)
{

    // Read the register
    uint8_t reg;
    NRF24L01P_readReg(nrf24l01p, NRF24L01P_REG_FEATURE, &reg, 1);

    // Return the status
    return ((reg & 0x01) == 0x01);

}

