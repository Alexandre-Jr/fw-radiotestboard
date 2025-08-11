// Prevent double definition
#ifndef RADIOCONTROLTYPES_H
#define RADIOCONTROLTYPES_H




// Include nrf24l01p library
#include "nrf24l01p.h"




// Radio control type
typedef struct RadioControl_struct
{

    // Radio 0 NRF24L01+ instance
    NRF24L01P radio0;

    // Radio 1 NRF24L01+ instance
    NRF24L01P radio1;

} RadioControl;




#endif  // RADIOCONTROLTYPES_H

