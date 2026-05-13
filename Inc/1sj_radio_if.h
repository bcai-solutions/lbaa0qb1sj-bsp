/*
 * 1sj_radio_if.h
 *
 *  Created on: Aug 26, 2024
 *      Author: joshuatucker
 */

#ifndef DRIVERS_BSP_1SJ_RADIO_IF_H_
#define DRIVERS_BSP_1SJ_RADIO_IF_H_

/**
 * Includes
 */

#include "1sj_conf.h"
#include "1sj_radio.h"
#include <stdbool.h>


/**
 * Exported Types
 */


/**
 * Exported Constants
 */


/**
 * Exported Macros
 */


/**
 * Exported Function Prototypes
 */

void BSP_RADIO_IF_IRQInit(BSP_RADIO_Cb_t *cb);
uint16_t BSP_RADIO_IF_SendRecvCmd(uint16_t pData);
bool BSP_RADIO_IF_CheckRFCapabilities(uint32_t frequency);
uint32_t BSP_RADIO_IF_GetWakeTime(void);
uint8_t BSP_RADIO_IF_GetPwrAmpSelect(uint32_t channel);
bool BSP_RADIO_IF_tcxoAvailable(void);


/**
 * Exported Defines
 */

#define Sx_Board_IoInit            BSP_RADIO_Init
#define Sx_Board_IoDeInit          BSP_RADIO_DeInit
#define Sx_Board_IoIrqInit         BSP_RADIO_IF_IRQInit
#define Sx_Board_SendRecv          BSP_RADIO_IF_SendRecvCmd
#define Sx_Board_ChipSelect        BSP_RADIO_Sx126x_ChipSelect
#define Sx_Board_CheckRfFrequency  BSP_RADIO_IF_CheckRFCapabilities
#define Sx_Board_Reset             BSP_RADIO_Sx126x_Reset
#define Sx_Board_SetXO             NULL
#define Sx_Board_GetWakeUpTime     BSP_RADIO_IF_GetWakeTime
#define Sx_Board_GetPaSelect       BSP_RADIO_IF_GetPwrAmpSelect
#define Sx_Board_SetAntSw          BSP_RADIO_RFSwitch_Set
#define Sx_Board_Bus_Init          BSP_SPI2_Init
#define Sx_Board_Bus_deInit        BSP_SPI2_DeInit
#define Sx_Board_WaitOnBusy        BSP_RADIO_Sx126x_WaitOnBusy
#define Sx_Board_WakeUp            BSP_RADIO_Sx126x_WakeUp
#define Sx_Board_IsTcxo            BSP_RADIO_IF_tcxoAvailable
#define Sx_Board_SetLedRx          BSP_RADIO_LED_SetRx
#define Sx_Board_SetLedTx          BSP_RADIO_LED_SetTx


#endif /* DRIVERS_BSP_1SJ_RADIO_IF_H_ */