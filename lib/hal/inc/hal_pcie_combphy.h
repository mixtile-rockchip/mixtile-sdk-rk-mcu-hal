
/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2023 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_PCIE_COMBPHY_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup PCIE_COMBPHY

 *  @{
 */

#ifndef _HAL_PCIE_COMBPHY_H_
#define _HAL_PCIE_COMBPHY_H_

#include "hal_def.h"

/***************************** MACRO Definition ******************************/
/** @defgroup PCIE_COMBPHY_Exported_Definition_Group1 Basic Definition
 *  @{
 */

struct HAL_PCIE_COMBPHY_DEV {
    uintptr_t phyBase;
    uintptr_t cruBase;
    uintptr_t phyGrfBase;
    uintptr_t pcieApbBase;
    uint8_t isRC;
};
/***************************** Structure Definition **************************/

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup PCIE_COMBPHY_Public_Function_Declare Public Function Declare

 *  @{
 */

HAL_Status HAL_PCIE_COMBPHY_InitRcMode(struct HAL_PCIE_COMBPHY_DEV *pcie);
HAL_Status HAL_PCIE_COMBPHY_InitEpMode(struct HAL_PCIE_COMBPHY_DEV *pcie);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_PCIE_COMBPHY_MODULE_ENABLED */
