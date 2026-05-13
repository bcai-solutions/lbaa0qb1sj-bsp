/*
 * 1sj_radio_if.c
 *
 *  Created on: Aug 26, 2024
 *      Author: joshuatucker
 */

/**
 * Private Includes
 */

#include "1sj_radio_if.h"


/**
 * External Variables
 */


/**
 * Private Type Def
 */


/**
 * Private Defines
 */


/**
 * Private Macro
 */


/**
 * Private Variables
 */


/**
 * Private Function Prototypes
 */


/**
 * Exported Functions
 */

void BSP_RADIO_IF_IRQInit(BSP_RADIO_Cb_t *cb)
{
  BSP_RADIO_RegisterCallbacks(cb);
  BSP_RADIO_Sx126x_IRQEnable();
}

uint16_t BSP_RADIO_IF_SendRecvCmd(uint16_t pData)
{
	uint16_t recv;

	BSP_RADIO_SendRecvCmd(pData, &recv);

	return recv;
}

bool BSP_RADIO_IF_CheckRFCapabilities(uint32_t frequency)
{
	uint8_t ret;

	BSP_RADIO_Sx126x_CheckRFCapabilities(frequency, &ret);

	return (bool)ret;
}

uint32_t BSP_RADIO_IF_GetWakeTime(void)
{
	uint32_t ret;

	BSP_RADIO_Sx126x_GetWakeTime(&ret);

	return ret;
}

uint8_t BSP_RADIO_IF_GetPwrAmpSelect(uint32_t channel)
{
	uint8_t ret;

	BSP_RADIO_Sx126x_GetPwrAmpSelect(channel, &ret);

	return ret;
}

bool BSP_RADIO_IF_tcxoAvailable(void)
{
	uint8_t ret;

	BSP_RADIO_Sx126x_tcxoAvailable(&ret);

	return (bool)ret;
}
