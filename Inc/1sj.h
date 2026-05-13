/**
  ******************************************************************************
  * @file    1sj.h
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

/* Define to prevent recursive inclusion */
#ifndef __1SJ_H
#define __1SJ_H

#ifdef __cplusplus
extern "C" {
#endif


/**
 * BSP dependencies
 */

// #include "stm32l0xx_hal.h"
#include <stdint.h>

/**
 * BSP Export Typedef
 */

/**
 * BSP Export Defines
 */


/**
 * BSP Export Functions
 */

uint32_t BSP_GetVersion(void);

#ifdef __cplusplus
}
#endif

#endif /* __1SJ_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
