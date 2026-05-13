/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    1sj_conf.h
  * @date    Aug 7, 2024
  * @author  BCAi Solutions Pty Ltd (joshuatucker)
  * @brief
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 BCAi Solutions Pty Ltd.
  * All rights reserved.
  *
  * BSD licence
  *
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef DRIVERS_BSP_1SJ_CONF_H_
#define DRIVERS_BSP_1SJ_CONF_H_

/**
 * Includes
 */

#include "stm32l0xx_hal.h"
#include "1sj_bus.h"
#include "1sj_errno.h"


/**
 * Exported Defines
 */

//#define USE_BSP_EXTI_REGISTER_CALLBACKS 			1U

// RADIO IO Configuration
#define BSP_RADIO_BUS_INIT					BSP_SPI2_Init
#define BSP_RADIO_BUS_DEINIT				BSP_SPI2_DeInit
#define BSP_RADIO_BUS_SENDRECV				BSP_SPI2_SendRecv

#define BSP_RADIO_RFSwitch_PORT				GPIOA
#define BSP_RADIO_RFSwitch_PIN				GPIO_PIN_15
#define BSP_RADIO_RFSwitch_CLK_ENABLE() 	__HAL_RCC_GPIOA_CLK_ENABLE()

#define BSP_RADIO_RadioBusy_PORT			GPIOC
#define BSP_RADIO_RadioBusy_PIN				GPIO_PIN_2
#define BSP_RADIO_RadioBusy_CLK_ENABLE() 	__HAL_RCC_GPIOC_CLK_ENABLE()

#define BSP_RADIO_nChipSelect_PORT						GPIOB
#define BSP_RADIO_nChipSelect_PIN							GPIO_PIN_12
#define BSP_RADIO_nChipSelect_CLK_ENABLE()	__HAL_RCC_GPIOB_CLK_ENABLE()

#define BSP_RADIO_nReset_PORT				GPIOB
#define BSP_RADIO_nReset_PIN				GPIO_PIN_1
#define BSP_RADIO_RESET_CLK_ENABLE()		__HAL_RCC_GPIOB_CLK_ENABLE()

#define BSP_RADIO_DIO_PORT					GPIOB
#define BSP_RADIO_DIO_PIN					GPIO_PIN_0
#define BSP_RADIO_DIO_IRQn					EXTI0_1_IRQn
#define BSP_RADIO_DIO_EXTI_LINE				EXTI_LINE_0
#define BSP_RADIO_DIO_IRQ_PRIORITY			0U
#define BSP_RADIO_DIO_CLK_ENABLE() 			__HAL_RCC_GPIOB_CLK_ENABLE()

/* SPIx Bus Pin mapping */
#define BSP_RADIO_SPI_SCK_GPIO_PIN           BUS_SPI2_SCK_GPIO_PIN
#define BSP_RADIO_SPI_MISO_GPIO_PIN          BUS_SPI2_MISO_GPIO_PIN
#define BSP_RADIO_SPI_MOSI_GPIO_PIN          BUS_SPI2_MOSI_GPIO_PIN
#define BSP_RADIO_SPI_SCK_GPIO_PORT          BUS_SPI2_SCK_GPIO_PORT
#define BSP_RADIO_SPI_MISO_GPIO_PORT         BUS_SPI2_MISO_GPIO_PORT
#define BSP_RADIO_SPI_MOSI_GPIO_PORT         BUS_SPI2_MOSI_GPIO_PORT
#define BSP_RADIO_SPI_SCK_GPIO_AF            BUS_SPI2_SCK_GPIO_AF
#define BSP_RADIO_SPI_MOSI_GPIO_AF           BUS_SPI2_MOSI_GPIO_AF
#define BSP_RADIO_SPI_MISO_GPIO_AF           BUS_SPI2_MISO_GPIO_AF
#define BSP_RADIO_SPI_SCK_GPIO_CLK_ENABLE()  BUS_SPI2_SCK_GPIO_CLK_ENABLE()
#define BSP_RADIO_SPI_MOSI_GPIO_CLK_ENABLE() BUS_SPI2_MOSI_GPIO_CLK_ENABLE()
#define BSP_RADIO_SPI_MISO_GPIO_CLK_ENABLE() BUS_SPI2_MISO_GPIO_CLK_ENABLE()

/**
 * Exported Constants
 */


#endif /* DRIVERS_BSP_1SJ_CONF_H_ */