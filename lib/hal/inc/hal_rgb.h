/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_RGB_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RGB
 *  @{
 */

#ifndef _HAL_RGB_H_
#define _HAL_RGB_H_

/***************************** MACRO Definition ******************************/
/** @defgroup RGB_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/
/**
  * @brief RGB handle structure definition
  */
struct RGB_HANDLE {
#if defined(SOC_RK3562)
    struct GPIO4_IOC_REG *pReg;
#endif
};

/**
  * @brief RGB HW information definition
  */
struct HAL_RGB_DEV {
#if defined(SOC_RK3562)
    struct GPIO4_IOC_REG *pReg;
#endif
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup RGB_Public_Function_Declare Public Function Declare
 *  @{
 */
void HAL_RGB_EnableMcuMode(struct RGB_HANDLE *pRGB);
void HAL_RGB_DisableMcuMode(struct RGB_HANDLE *pRGB);
HAL_Status HAL_RGB_Init(struct RGB_HANDLE *pRGB, const struct HAL_RGB_DEV *dev);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_RGB_MODULE_ENABLED */
