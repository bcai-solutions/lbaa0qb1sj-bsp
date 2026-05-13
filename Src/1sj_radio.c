/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    1sj_radio.c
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
  * \copyright Revised BSD License, see section \ref LICENSE.
  *
  * \code
  *                ______                              _
  *               / _____)             _              | |
  *              ( (____  _____ ____ _| |_ _____  ____| |__
  *               \____ \| ___ |    (_   _) ___ |/ ___)  _ \
  *               _____) ) ____| | | || |_| ____( (___| | | |
  *              (______/|_____)_|_|_| \__)_____)\____)_| |_|
  *              (C)2013-2017 Semtech
  *
  * \endcode
  *
  * \author    Miguel Luis ( Semtech )
  *
  * \author    Gregory Cristian ( Semtech )
	*
	* \file      muratasx126xmodule.c
	*
	* \brief     Target board Murata Type-1SJ driver implementation
	*
	* \copyright Murata
	*
	* \author    Haitao Dong (haitao.dong@murata.com)
	*
	******************************************************************************
	* @file    muratasx126xmodule.c
	* @author  Murata/SyChip Team
	* @brief   driver Murata SX126x module board
	******************************************************************************
	* @attention
	*
	* <h2><center>&copy; Copyright (c) 2018 STMicroelectronics; Copyright (c) 2021 Murata.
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

/**
 * Private Includes
 */

#include "1sj_radio.h"
#include "1sj_errno.h"
#include "1sj_bus.h"
#include "1sj_conf.h"


/**
 * Exported / External Variables
 */

EXTI_HandleTypeDef hexti_dio;

BSP_RADIO_Init_t RADIO_io =
{
	.BusInit 			    = BSP_RADIO_BUS_INIT,
	.BusDeInit 			  = BSP_RADIO_BUS_DEINIT,
	.BusSendRecv 		  = BSP_RADIO_BUS_SENDRECV,

	.RFSwitchPort 	  = BSP_RADIO_RFSwitch_PORT,
	.RFSwitchPin 		  = BSP_RADIO_RFSwitch_PIN,

	.RadioBusyPort 	  = BSP_RADIO_RadioBusy_PORT,
	.RadioBusyPin 	  = BSP_RADIO_RadioBusy_PIN,

	.nChipSelectPort 	= BSP_RADIO_nChipSelect_PORT,
	.nChipSelectPin 	= BSP_RADIO_nChipSelect_PIN,

	.nResetPort			  = BSP_RADIO_nReset_PORT,
	.nResetPin			  = BSP_RADIO_nReset_PIN,

	.DioPort 			    = BSP_RADIO_DIO_PORT,
	.DioPin				    = BSP_RADIO_DIO_PIN,
	.Dio_IRQ 			    = BSP_RADIO_DIO_IRQn,
	.Dio_EXTI_Line 		= BSP_RADIO_DIO_EXTI_LINE
}; /* should be defined in pfei_ml1x_conf.h */

BSP_RADIO_Common_Drv_t BSP_RADIO_COMMON_Driver =
{
#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
  BSP_RADIO_RegisterDefaultCallbacks,
  BSP_RADIO_RegisterCallbacks,
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */
  BSP_RADIO_Init,
  BSP_RADIO_DeInit,
	BSP_RADIO_IRQ_Handler,
	BSP_RADIO_SendRecvCmd
};

BSP_RADIO_Sx126x_Drv_t BSP_RADIO_Sx126x_Driver =
{
	BSP_RADIO_Sx126x_Reset,
  BSP_RADIO_Sx126x_Enable,
  BSP_RADIO_Sx126x_Disable,
	BSP_RADIO_Sx126x_IRQEnable,
	BSP_RADIO_Sx126x_IRQHandler,
	BSP_RADIO_Sx126x_WaitOnBusy,
	BSP_RADIO_Sx126x_WakeUp,
	BSP_RADIO_Sx126x_ChipSelect,
	BSP_RADIO_Sx126x_GetWakeTime,
	BSP_RADIO_Sx126x_tcxoAvailable,
	BSP_RADIO_Sx126x_GetPwrAmpSelect,
	BSP_RADIO_Sx126x_CheckRFCapabilities
};

BSP_RADIO_LED_Drv_t BSP_RADIO_LED_Driver =
{
	BSP_RADIO_LED_Enable,
	BSP_RADIO_LED_Disable,
	BSP_RADIO_LED_SetTx,
	BSP_RADIO_LED_SetRx
};

BSP_RADIO_RFSwitch_Drv_t BSP_RADIO_RFSwitch_Driver =
{
	BSP_RADIO_RFSwitch_Enable,
	BSP_RADIO_RFSwitch_Disable,
	BSP_RADIO_RFSwitch_Set,
};


/**
 * Private Type Def
 */


/**
 * Private Defines
 */

#define BSP_RADIO_PA_CONF_SX1261 		1
#define BSP_RADIO_PA_CONF_SX1262 		2

#define BSP_RADIO_PA_CONF						BSP_RADIO_PA_CONF_SX1262
#define BSP_RADIO_USE_TCXO					1U //TCXO available
#define BSP_RADIO_WAKEUP_TIME  			5 // no TCXO
#define BSP_RADIO_CHANNEL_MASK 			0xFFFFFFFF // All channels available

#define BSP_RADIO_CMD_GET_STATUS		0xC0
#define BSP_RADIO_CMD_RESET_STATS		0x00


/**
 * Private Macro
 */


/**
 * Private Variables
 */

static BSP_RADIO_Ctx_t RADIO_ctx;


/**
 * Private Function Prototypes
 */

void RADIO_MspInit(void);
void RADIO_MspDeInit(void);
void MX_RADIO_Init(void);
void MX_RADIO_ClockConfig(void); // Not Used
int32_t BSP_RADIO_RegisterIO(BSP_RADIO_Ctx_t *, BSP_RADIO_Init_t *);
static void BSP_RADIO_SPI_MspInit(SPI_HandleTypeDef *spiHandle);
static void BSP_RADIO_SPI_MspDeInit(void);


/**
 * Exported Functions
 */

int32_t BSP_RADIO_Init()
{
  if (RADIO_ctx.is_initialised == 1)
  {
    return BSP_ALREADY_INITIALISED;
  }
  RADIO_ctx.is_initialised = 1;

  if (BSP_ERROR_NONE != BSP_RADIO_RegisterIO(&RADIO_ctx, &RADIO_io))
  {
    return BSP_ERROR_WRONG_PARAM;
  }

  /* LED Pin Init */
  BSP_RADIO_LED_Enable();
  /* RFSwitch Pin Init */
  BSP_RADIO_RFSwitch_Enable();
  /* Sx126x GPIO Pin Init */
  RADIO_MspInit();

  /* GPIO Init State */
  MX_RADIO_Init();

  /* RFSwitch default State */
  if (BSP_ERROR_NONE != BSP_RADIO_RFSwitch_Set(RESET))
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  /* BUS INIT */
  if (BSP_ERROR_NONE != RADIO_ctx.IO->BusInit())
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

	SPI_HandleTypeDef dummy_hspi;

	/* SPI IO Init */
	/*@Murata Normally done by the HAL_MSP callback but not for this applic */
	BSP_RADIO_SPI_MspInit(&dummy_hspi);


#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
  if (RADIO_ctx.IsCbValid == 0)
  {
    BSP_RADIO_RegisterDefaultCallbacks();
  }
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */

//  MX_PPPx_ClockConfig();

  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_DeInit()
{
  int32_t ret = BSP_ERROR_NONE;

#if ( defined(BSP_RADIO_FULLSTOP_MODE) && (BSP_RADIO_FULLSTOP_MODE == 1) )
  /* LED Pin DeInit */
  BSP_RADIO_LED_Disable();
  /* RFSwitch Pin DeInit */
  BSP_RADIO_RFSwitch_Disable();
  /* Sx126x GPIO Pin DeInit */
  RADIO_MspDeInit();
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */

  if (BSP_ERROR_NONE != RADIO_ctx.IO->BusDeInit())
  {
  	return BSP_ERROR_BUS_FAILURE;
  }

  /* @Murata timing workaround */
  BSP_RADIO_SPI_MspDeInit();

  return ret;
}

int32_t BSP_RADIO_SendRecvCmd(uint16_t TxData, uint16_t *RxData)
{
	return RADIO_ctx.IO->BusSendRecv((uint8_t *) &TxData, (uint8_t *) RxData, 1U);
}

__weak int32_t BSP_RADIO_IRQ_Handler()
{
#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
	HAL_EXTI_IRQHandler(&hexti_dio);
#else
	HAL_GPIO_EXTI_IRQHandler(RADIO_ctx.IO->DioPin);
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */

	return BSP_ERROR_NONE;
}

#if ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) )
int32_t BSP_RADIO_RegisterDefaultCallbacks(void)
{
  HAL_EXTI_RegisterCallback(&hexti_dio, HAL_EXTI_COMMON_CB_ID, (void *)BSP_RADIO_Sx126x_IRQHandler);
  RADIO_ctx.IsCbValid = 1;

  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_RegisterCallbacks(BSP_RADIO_Cb_t *CallBacks)
{
	HAL_EXTI_RegisterCallback(&hexti_dio, HAL_EXTI_COMMON_CB_ID, (void *)CallBacks->Sx126x_IRQHandler);
  RADIO_ctx.IsCbValid = 1;

  return BSP_ERROR_NONE;
}
#else
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if (GPIO_Pin == RADIO_ctx.IO->DioPin) BSP_RADIO_Sx126x_IRQHandler();
}
#endif /* ( defined(USE_BSP_RADIO_REGISTER_CALLBACKS) && (USE_BSP_RADIO_REGISTER_CALLBACKS == 1) ) */


int32_t BSP_RADIO_Sx126x_Reset()
{
	GPIO_InitTypeDef initStruct = {
		.Pin 		= RADIO_ctx.IO->nResetPin,
		.Pull 	= GPIO_NOPULL,
		.Speed 	= GPIO_SPEED_HIGH
	};

	BSP_RADIO_RESET_CLK_ENABLE( ) ;

	// @Murata Wait 10 ms
	HAL_Delay(10);

	// Set nReset pin to 0
	initStruct.Mode = GPIO_MODE_OUTPUT_PP;
	HAL_GPIO_Init(RADIO_ctx.IO->nResetPort, &initStruct);
	HAL_GPIO_WritePin(RADIO_ctx.IO->nResetPort, RADIO_ctx.IO->nResetPin, GPIO_PIN_RESET);

	// @Murata Wait 20 ms
	HAL_Delay(20);

	// Configure nReset as input
	initStruct.Mode = GPIO_MODE_ANALOG;
	HAL_GPIO_Init(RADIO_ctx.IO->nResetPort, &initStruct);
	HAL_GPIO_WritePin(RADIO_ctx.IO->nResetPort, RADIO_ctx.IO->nResetPin, GPIO_PIN_RESET);  // internal pull-up

	// @Murata Wait 10 ms
	HAL_Delay(10);

  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_Enable()
{
  if (RADIO_ctx.Sx126x_is_enabled == 1)
  {
    return BSP_ERROR_NONE;
  }

	if (BSP_ERROR_NONE != BSP_RADIO_Sx126x_ChipSelect(RESET))
  {
    return BSP_ERROR_PERIPH_FAILURE;
  }

  RADIO_ctx.Sx126x_is_enabled = 1;
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_Disable()
{
  if (RADIO_ctx.Sx126x_is_enabled == 0)
  {
    return BSP_ERROR_NONE;
  }

  if (BSP_ERROR_NONE != BSP_RADIO_Sx126x_ChipSelect(SET))
    {
      return BSP_ERROR_PERIPH_FAILURE;
    }

  RADIO_ctx.Sx126x_is_enabled = 0;
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_IRQEnable()
{
	HAL_EXTI_GetHandle(&hexti_dio, RADIO_ctx.IO->Dio_EXTI_Line);
	HAL_NVIC_SetPriority(RADIO_ctx.IO->Dio_IRQ, BSP_RADIO_DIO_IRQ_PRIORITY, 0U);
	HAL_NVIC_EnableIRQ(RADIO_ctx.IO->Dio_IRQ);

	return BSP_ERROR_NONE;
}

__weak int32_t BSP_RADIO_Sx126x_IRQHandler()
{
	/**
	 * When using HAL_GPIO style interrupt,
	 * return implementation error if not overwritten
	 */
	return BSP_ERROR_FEATURE_NOT_SUPPORTED;
}

int32_t BSP_RADIO_Sx126x_WaitOnBusy()
{
	/* Loop while Radio is busy. Failure to exit busy state is a hard fault */
	while (HAL_GPIO_ReadPin(RADIO_ctx.IO->RadioBusyPort, RADIO_ctx.IO->RadioBusyPin) == GPIO_PIN_SET);

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_WakeUp()
{
	int32_t ret = BSP_ERROR_NONE;
	uint16_t cmd;
	uint16_t result;

	BSP_RADIO_Sx126x_ChipSelect(RESET);

	cmd= BSP_RADIO_CMD_GET_STATUS;
	ret = BSP_RADIO_SendRecvCmd(cmd, &result);
	if (ret < BSP_ERROR_NONE)
	{
		return ret;
	}

	cmd = BSP_RADIO_CMD_RESET_STATS;
	BSP_RADIO_SendRecvCmd(cmd, &result);

	BSP_RADIO_Sx126x_ChipSelect(SET);

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_ChipSelect(GPIO_PinState state)
{
	HAL_GPIO_WritePin(RADIO_ctx.IO->nChipSelectPort, RADIO_ctx.IO->nChipSelectPin, state);

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_GetWakeTime(uint32_t *time)
{
	/* Measured delay in mS to prevent timeouts or races */
	*time = BSP_RADIO_WAKEUP_TIME;

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_tcxoAvailable(uint8_t *isAvailable)
{
	*isAvailable = BSP_RADIO_USE_TCXO;

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_GetPwrAmpSelect(uint32_t channel, uint8_t *config)
{
	/* I still cannot workout what the hell this function is meant to do so i'm just copying Murata */
	*config = BSP_RADIO_PA_CONF;

	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_Sx126x_CheckRFCapabilities(uint32_t channel, uint8_t *isSupported)
{
	*isSupported = ( 0U != (channel & BSP_RADIO_CHANNEL_MASK) );

	return BSP_ERROR_NONE;
}


int32_t BSP_RADIO_LED_Enable()
{
#if (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1))
  if (RADIO_ctx.LED_is_enabled == 1)
  {
    return BSP_ERROR_NONE;
  }

  /* TODO: replace LED enable function */

  RADIO_ctx.LED_is_enabled = 1;
#endif /* (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1)) */
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_LED_Disable()
{
#if (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1))
  if (RADIO_ctx.LED_is_enabled == 0)
  {
    return BSP_ERROR_NONE;
  }

  /* TODO: replace LED disable function */


  RADIO_ctx.LED_is_enabled = 0;
#endif /* (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1)) */
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_LED_SetTx(GPIO_PinState state)
{
#if (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1))

	/* TODO: replace LED SetTx function */

#endif /* (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1)) */
	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_LED_SetRx(GPIO_PinState state)
{
#if (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1))

	/* TODO: replace LED SetRx function */

#endif /* (defined(BSP_RADIO_USE_COMPONENT_LED) && (BSP_RADIO_USE_COMPONENT_LED == 1)) */
	return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_RFSwitch_Enable()
{
  if (RADIO_ctx.RfSwitch_is_enabled == 1)
  {
    return BSP_ERROR_NONE;
  }

  BSP_RADIO_RFSwitch_CLK_ENABLE( ) ;
  GPIO_InitTypeDef gpioInit = { 0 };
  gpioInit.Pin 		= RADIO_ctx.IO->RFSwitchPin;
	gpioInit.Pull 	= GPIO_NOPULL;
	gpioInit.Mode  	= GPIO_MODE_OUTPUT_PP;
  HAL_GPIO_Init(RADIO_ctx.IO->RFSwitchPort, &gpioInit);
  HAL_GPIO_WritePin(RADIO_ctx.IO->RFSwitchPort, RADIO_ctx.IO->RFSwitchPin, SET);

  RADIO_ctx.RfSwitch_is_enabled = 1;
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_RFSwitch_Disable()
{
  if (RADIO_ctx.RfSwitch_is_enabled == 0)
  {
    return BSP_ERROR_NONE;
  }

  GPIO_InitTypeDef gpioInit = { 0 };
  gpioInit.Pin 		= RADIO_ctx.IO->RFSwitchPin;
  gpioInit.Mode  	= GPIO_MODE_ANALOG;
	HAL_GPIO_Init(RADIO_ctx.IO->RFSwitchPort, &gpioInit);
	HAL_GPIO_WritePin(RADIO_ctx.IO->RFSwitchPort, RADIO_ctx.IO->RFSwitchPin, RESET);

  RADIO_ctx.RfSwitch_is_enabled = 0;
  return BSP_ERROR_NONE;
}

int32_t BSP_RADIO_RFSwitch_Set(GPIO_PinState state)
{
  HAL_GPIO_WritePin(RADIO_ctx.IO->RFSwitchPort, RADIO_ctx.IO->RFSwitchPin, state);

  return BSP_ERROR_NONE;
}

/**
 * Private Functions
 */

void RADIO_MspInit()
{
	GPIO_InitTypeDef initStruct = {0};

	BSP_RADIO_DIO_CLK_ENABLE( ) ;
	initStruct.Pin 		= RADIO_ctx.IO->DioPin;
	initStruct.Pull 	= GPIO_NOPULL;
	initStruct.Mode 	= GPIO_MODE_IT_RISING;
	initStruct.Speed 	= GPIO_SPEED_HIGH;
	HAL_GPIO_Init(RADIO_ctx.IO->DioPort, &initStruct);

	BSP_RADIO_RadioBusy_CLK_ENABLE( ) ;
	initStruct.Pin 		= RADIO_ctx.IO->RadioBusyPin;
	initStruct.Mode 	= GPIO_MODE_INPUT;
	initStruct.Pull 	= GPIO_NOPULL;
	HAL_GPIO_Init(RADIO_ctx.IO->RadioBusyPort, &initStruct);

	BSP_RADIO_nChipSelect_CLK_ENABLE( ) ;
	initStruct.Pin 		= RADIO_ctx.IO->nChipSelectPin;
	initStruct.Mode 	= GPIO_MODE_OUTPUT_PP;
	initStruct.Pull 	= GPIO_NOPULL;
	HAL_GPIO_Init(RADIO_ctx.IO->nChipSelectPort,  &initStruct);
}

void RADIO_MspDeInit()
{
	GPIO_InitTypeDef initStruct =
	{
		.Pull 	= GPIO_NOPULL,
		.Mode 	= GPIO_MODE_ANALOG
	};

	initStruct.Pin 		= RADIO_ctx.IO->DioPin;
	HAL_GPIO_Init(RADIO_ctx.IO->DioPort, &initStruct);

	initStruct.Pin 		= RADIO_ctx.IO->RadioBusyPin;
	HAL_GPIO_Init(RADIO_ctx.IO->RadioBusyPort, &initStruct);

	initStruct.Pin 		= RADIO_ctx.IO->nChipSelectPin;
	HAL_GPIO_Init(RADIO_ctx.IO->nChipSelectPort,  &initStruct);
}

void MX_RADIO_Init()
{
	HAL_GPIO_WritePin(RADIO_ctx.IO->nChipSelectPort, RADIO_ctx.IO->nChipSelectPin,  GPIO_PIN_SET);
}

void MX_RADIO_ClockConfig()
{
  /* TODO: Peripheral PPPx Clock Config */
}

int32_t BSP_RADIO_RegisterIO(BSP_RADIO_Ctx_t *ctx, BSP_RADIO_Init_t *io)
{
	ctx->IO = io;

	return BSP_ERROR_NONE;
}

/**
 * @brief 	@Murata Override HAL and BUS MspInit functions as a timing workaround
 */
static void BSP_RADIO_SPI_MspInit(SPI_HandleTypeDef *spiHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  BSP_RADIO_SPI_SCK_GPIO_CLK_ENABLE();
  BSP_RADIO_SPI_MOSI_GPIO_CLK_ENABLE();
  BSP_RADIO_SPI_MISO_GPIO_CLK_ENABLE();

  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

  GPIO_InitStruct.Alternate = BSP_RADIO_SPI_MOSI_GPIO_AF;
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_MOSI_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_MOSI_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Alternate = BSP_RADIO_SPI_MISO_GPIO_AF;
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_MISO_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_MISO_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Alternate = BSP_RADIO_SPI_SCK_GPIO_AF;
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_SCK_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_SCK_GPIO_PORT, &GPIO_InitStruct);
}

/**
 * @brief 	@Murata Override HAL and BUS MspDeInit functions as a timing workaround
 */
static void BSP_RADIO_SPI_MspDeInit(void)
{
  GPIO_InitTypeDef GPIO_InitStruct;

  /* Peripheral clock disable */
  /* no need to call SPI1_CLK_DISABLE() because going in LowPower it gets disabled automatically */

  /* DeInitialize Peripheral GPIOs */
  /* Instead of using HAL_GPIO_DeInit() which set ANALOG mode
     it's preferred to set in OUTPUT_PP mode, with the pins set to 0 */

  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_MOSI_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_MOSI_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_MISO_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_MISO_GPIO_PORT, &GPIO_InitStruct);
  GPIO_InitStruct.Pin = BSP_RADIO_SPI_SCK_GPIO_PIN;
  HAL_GPIO_Init(BSP_RADIO_SPI_SCK_GPIO_PORT, &GPIO_InitStruct);


  HAL_GPIO_WritePin(BSP_RADIO_SPI_MOSI_GPIO_PORT, BSP_RADIO_SPI_MOSI_GPIO_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(BSP_RADIO_SPI_MISO_GPIO_PORT, BSP_RADIO_SPI_MISO_GPIO_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(BSP_RADIO_SPI_SCK_GPIO_PORT, BSP_RADIO_SPI_SCK_GPIO_PIN, GPIO_PIN_RESET);
}
