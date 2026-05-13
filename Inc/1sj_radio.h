/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    1sj_radio.h
  * @date    Aug 15, 2024
  * @author  BCAi Solutions Pty Ltd (joshuatucker)
  * @brief   
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 BCAi Solutions Pty Ltd.
  * All rights reserved.
  *
  * BSD licence
  *
  ******************************************************************************
	* \file      muratasx126xmodule.c
	*
	* \brief     Target board Murata SX126x driver implementation
	*
	* \copyright Murata
	*
	* \author    Haitao Dong (haitao.dong@murata.com)
	*
  ******************************************************************************
  * @file    muratasx126xmodule.c
  * @author  Murata/SyChip Team
  * @brief   This file contains definitions shared IO definitions for SX126x
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy;  Copyright (c) 2018 STMicroelectronics; Copyright (c) 2021 Murata.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */


#ifndef DRIVERS_BSP_RADIO_H_
#define DRIVERS_BSP_RADIO_H_

/**
 * Includes
 */

#include "1sj_conf.h"

/**
 * Exported Defines
 */

#define USE_BSP_RADIO_REGISTER_CALLBACKS 1U


/**
 * Exported Types
 */


#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
typedef struct
{
  void (*Sx126x_IRQHandler)(void);
} BSP_RADIO_Cb_t;
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */

typedef struct
{
	int32_t (*BusInit)(void);
	int32_t (*BusDeInit)(void);
	int32_t (*BusSendRecv)(uint8_t *, uint8_t *, uint16_t);
	GPIO_TypeDef 	*RFSwitchPort;
	uint32_t 			 RFSwitchPin;
	GPIO_TypeDef 	*RadioBusyPort;
	uint32_t 			 RadioBusyPin;
	GPIO_TypeDef 	*nChipSelectPort;
	uint32_t 			 nChipSelectPin;
	GPIO_TypeDef 	*nResetPort;
	uint32_t 			 nResetPin;
	GPIO_TypeDef 	*DioPort;
	uint32_t 			 DioPin;
	IRQn_Type 		 Dio_IRQ;
	uint32_t 			 Dio_EXTI_Line;
} BSP_RADIO_Init_t;

typedef struct
{
//#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
//  BSP_RADIO_Cb_t        	Cb;
//#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */
  BSP_RADIO_Init_t	      *IO;
  uint8_t									is_initialised;
  uint8_t									Sx126x_is_enabled;
  uint8_t									RfSwitch_is_enabled;
  uint8_t									LED_is_enabled;
  uint32_t                IsCbValid;
} BSP_RADIO_Ctx_t;

typedef struct
{
#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
  int32_t 	(*RegisterDefaultCallbacks)(void);
  int32_t 	(*RegisterCallbacks)(BSP_RADIO_Cb_t *);
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */
  int32_t (*Init)(void);
  int32_t (*DeInit)(void);
  int32_t (*IRQHandler)(void);
  int32_t (*SendRecvCmd)(uint16_t, uint16_t *);
} BSP_RADIO_Common_Drv_t;

typedef struct
{
  int32_t (*Reset)(void);
  int32_t (*Enable)(void);
  int32_t (*Disable)(void);
  int32_t (*IRQEnable)(void);
  int32_t (*IRQHandler)(void);
  int32_t (*WaitOnBusy)(void);
  int32_t (*WakeUp)(void);
  int32_t (*ChipSelect)(GPIO_PinState);
  int32_t (*GetWakeTime)(uint32_t *);
  int32_t (*tcxoAvailable)(uint8_t *);
  int32_t (*GetPwrAmpSelect)(uint32_t, uint8_t *);
  int32_t (*CheckRFCapabilities)(uint32_t, uint8_t *);
} BSP_RADIO_Sx126x_Drv_t;

typedef struct
{
  int32_t 	(*Enable)(void);
  int32_t 	(*Disable)(void);
  int32_t 	(*SetTx)(GPIO_PinState);
  int32_t 	(*SetRx)(GPIO_PinState);
} BSP_RADIO_LED_Drv_t;

typedef struct
{
  int32_t 	(*Enable)(void);
  int32_t 	(*Disable)(void);
  int32_t 	(*Set)(GPIO_PinState);
} BSP_RADIO_RFSwitch_Drv_t;


/**
 * Exported Constants
 */

extern BSP_RADIO_Common_Drv_t  	BSP_RADIO_COMMON_Driver;
extern BSP_RADIO_Sx126x_Drv_t  	BSP_RADIO_Sx126x_Driver;
extern BSP_RADIO_LED_Drv_t 			BSP_RADIO_LED_Driver;
extern BSP_RADIO_RFSwitch_Drv_t  BSP_RADIO_RFSwitch_Driver;


/**
 * Exported Macros
 */


/**
 * Exported Function Prototypes
 */

#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )

/**
 * @brief Register IRQ callbacks to default handlers.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_RegisterDefaultCallbacks(void);

/**
 * @brief Register/Assign all IRQ callbacks.
 * @param BSP_RADIO_Cb_t Callbacks.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_RegisterCallbacks(BSP_RADIO_Cb_t *);
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */

/**
 * @brief Initialises radio bus and gpio pins.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Init(void);

/**
 * @brief EXTI Handler for use in stm32xx_it.c.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_DeInit(void);

/**
 * @brief Initialises radio bus.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_IRQ_Handler(void);

/**
 * @brief Send a command that write and read data to the radio.
 * @param uint16_t TxData Data to send on bus.
 * @param uint16_t *RxData Variable to return recived data.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_SendRecvCmd(uint16_t TxData, uint16_t *RxData);


/**
 * @brief Hardware reset the Sx126x module.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_Reset(void);

/**
 * @brief Configure Sx126x Bus and GPIO.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_Enable(void);

/**
 * @brief Configure Sx126x for low power mode.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_Disable(void);

/**
 * @brief Configure and enable Sx126x interrupt.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_IRQEnable(void);

/**
 * @brief Weak default callback function for Sx126x interrupt.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_IRQHandler(void);

/**
 * @brief Loops until Busy Pin returns to SET state.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_WaitOnBusy(void);

/**
 * @brief Wakes up the Sx126x.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_WakeUp(void);

/**
 * @brief Enable/Disable Bus communications to Sx126x.
 * @param GPIO_PinSate state enable: RESET, disable: SET.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_ChipSelect(GPIO_PinState state);

/**
 * @brief Get propogation delay of Sx126x startup.
 * @param uint32_t* time delay in mS.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_GetWakeTime(uint32_t *time);

/**
 * @brief Checks if Sx126x uses external TXCO occilator.
 * @param uint8_t* isAvailable present: 1, unavailable 0.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_tcxoAvailable(uint8_t *isAvailable);

/**
 * @brief Gets Radio Board Power Amp Configuration.
 * @param uint32_t channel radio frequency in Hz.
 * @param uint8_t* config RegPaConfig PaSelect value.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_GetPwrAmpSelect(uint32_t channel, uint8_t *config);

/**
 * @brief Gets Radio frquency capbailities.
 * @param uint32_t channel radio frequency in Hz.
 * @param uint8_t* isSupported channel-supported:1, channel-not-supported 0.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_Sx126x_CheckRFCapabilities(uint32_t channel, uint8_t *isSupported);


/**
 * @brief Configure and Initialise LED Peripherals.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_LED_Enable(void);

/**
 * @brief DeInitialise LED Peripherals.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_LED_Disable(void);

/**
 * @brief Set Transmit LED.
 * @param GPIO_PinState state on: SET, off: RESET.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_LED_SetTx(GPIO_PinState state);

/**
 * @brief Set Receive LED.
 * @param GPIO_PinState state on: SET, off: RESET.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_LED_SetRx(GPIO_PinState state);


/**
 * @brief Configure and Initialise RF Switch pin.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_RFSwitch_Enable(void);

/**
 * @brief DeInitialise RF Switch pin.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_RFSwitch_Disable(void);

/**
 * @brief Set RF Switch.
 * @param GPIO_PinState state recieve: SET, transmit/block: RESET.
 * @retval BSP Error or State value.
 */
int32_t BSP_RADIO_RFSwitch_Set(GPIO_PinState state);


/**
 * Exported Defines
 */


#endif /* DRIVERS_BSP_RADIO_H_ */