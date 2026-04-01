/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(RKMCU_RK2116) && defined(HAL_FLEXBUS_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup FLEXBUS
 *  @{
 */

/** @defgroup FLEXBUS_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup FLEXBUS_Exported_Functions_Group5 Other Functions

 *  @{
 */

/**
 * @brief  Platform-related Initial Configuration.
 * @param  pFB: pointer to a FLEXBUS_HANDLE structure that contains
 *              the configuration information for FLEXBUS module.
 */
void HAL_FLEXBUS_InitConfig(struct FLEXBUS_HANDLE *pFB)
{
    HAL_ASSERT(pFB != NULL);

    pFB->txFifoNum = 256;
    pFB->rxFifoNum = 128;
}

/**
 * @brief  Platform-related Grf Configuration.
 * @param  pFB: pointer to a FLEXBUS_HANDLE structure that contains
 *              the configuration information for FLEXBUS module.
 * @param  slaveMode: slave mode of FLEXBUS rx
 * @param  cPol: clock polarity of FLEXBUS rx
 * @param  cPha: clock phase of FLEXBUS rx
 */
void HAL_FLEXBUS_GrfConfig(struct FLEXBUS_HANDLE *pFB, bool slaveMode, bool cPol, bool cPha)
{
    HAL_ASSERT(pFB != NULL);

    if (slaveMode) {
        HAL_DBG_WRN("RK2116 FLEXBUS Rx cannot support slaveMode.\n");
    }
}

/** @} */

/** @} */

/** @} */

#endif  /* RKMCU_RK2116 && HAL_FLEXBUS_MODULE_ENABLED */
