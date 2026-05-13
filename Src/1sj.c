/**
  ******************************************************************************
  * @file    1sj.c
  * @author  MCD Application Team
  * @brief   This file contains definitions for:
  *          - LEDs
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2018 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * Updated by: BCA Engineers Pty Ltd (Joshua Tucker)
  * Updated on: June 2024
  */


/* Includes ------------------------------------------------------------------*/
#include "1sj.h"
#include <stdint.h>

/**
 * BSP Private Defines
 */
 
#define __1SJ_BSP_VERSION_MAIN   (0x01) /*!< [31:24] main version */
#define __1SJ_BSP_VERSION_SUB1   (0x00) /*!< [23:16] sub1 version */
#define __1SJ_BSP_VERSION_SUB2   (0x00) /*!< [15:8]  sub2 version */
#define __1SJ_BSP_VERSION_RC     (0x00) /*!< [7:0]  release candidate */
#define __1SJ_BSP_VERSION        ((__1SJ_BSP_VERSION_MAIN << 24)\
                                |(__1SJ_BSP_VERSION_SUB1 << 16)\
                                |(__1SJ_BSP_VERSION_SUB2 << 8 )\
                                |(__1SJ_BSP_VERSION_RC))


/**
 * BSP Functions
 */

/**
  * @brief  This method returns the 1SJ BSP Driver revision
  * @param  None
  * @retval version : 0xXYZR (8bits for each decimal, R for RC)
  */
uint32_t BSP_GetVersion(void)
{
  return __1SJ_BSP_VERSION;
}


/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/