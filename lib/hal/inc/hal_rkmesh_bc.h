/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_RKMESH_BC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKMESH_BC
 *  @{
 */

#ifndef _HAL_RKMESH_BC_H_
#define _HAL_RKMESH_BC_H_

#include "hal_def.h"

/***************************** MACRO Definition ******************************/
/** @defgroup RKMESH_BC_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/** convert target address to the broadcast address */
#define HAL_RKMESH_BC_TO_BCAST_ADDR(addr) ((addr & (~(0x1dfUL << 30))) | (0x1UL << 39))

/***************************** Structure Definition **************************/

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup RKMESH_BC_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_RKMESH_BC_Enable(uint32_t rkmeshId, uint32_t targetNodeMask);
HAL_Status HAL_RKMESH_BC_Disable(uint32_t rkmeshId);
HAL_Status HAL_RKMESH_BC_SetNodeOffset(uint32_t targetNodeId, uint32_t size4k);
HAL_Status HAL_RKMESH_BC_SetAllNodeOffset(uint32_t size4k);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_RKMESH_BC_MODULE_ENABLED */
