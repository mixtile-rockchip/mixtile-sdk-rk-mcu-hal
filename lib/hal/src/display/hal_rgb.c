/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_RGB_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RGB
 *  @{
 */

/** @defgroup RGB_How_To_Use How To Use
 *  @{

 @} */

/** @defgroup RGB_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/********************* Public Function Definition ***************************/
/**
 * @brief  Enable the MCU interface mode.
 * @param  pRGB: pointer to a RGB_HANDLE structure.
 * @retval void.
 */
void HAL_RGB_EnableMcuMode(struct RGB_HANDLE *pRGB)
{
#if defined(SOC_RK3562)
    struct GPIO4_IOC_REG *pReg;
#endif

    HAL_ASSERT(pRGB != NULL);

    pReg = pRGB->pReg;

#if defined(SOC_RK3562)
    WRITE_REG_MASK_WE(pReg->VO_IO_CON, GPIO4_IOC_VO_IO_CON_RGB_BYPASS_MASK, true);
#endif
}

/**
 * @brief  Disable the MCU interface mode.
 * @param  pRGB: pointer to a RGB_HANDLE structure.
 * @retval void.
 */
void HAL_RGB_DisableMcuMode(struct RGB_HANDLE *pRGB)
{
#if defined(SOC_RK3562)
    struct GPIO4_IOC_REG *pReg;
#endif

    HAL_ASSERT(pRGB != NULL);

    pReg = pRGB->pReg;

#if defined(SOC_RK3562)
    WRITE_REG_MASK_WE(pReg->VO_IO_CON, GPIO4_IOC_VO_IO_CON_RGB_BYPASS_MASK, false);
#endif
}

/**
 * @brief  Global initialization.
 * @param  pRGB: pointer to a RGB_HANDLE structure.
 * @retval void.
 */
HAL_Status HAL_RGB_Init(struct RGB_HANDLE *pRGB, const struct HAL_RGB_DEV *dev)
{
    HAL_ASSERT(pRGB != NULL);
    HAL_ASSERT(dev != NULL);

#if defined(SOC_RK3562)
    HAL_ASSERT(IS_GPIO4_IOC_INSTANCE(dev->pReg));
#endif

    pRGB->pReg = dev->pReg;

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_RGB_MODULE_ENABLED */
