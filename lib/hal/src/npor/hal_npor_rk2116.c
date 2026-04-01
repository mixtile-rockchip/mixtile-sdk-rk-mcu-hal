/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(RKMCU_RK2116) && defined(HAL_NPOR_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup NPOR
 *  @{
 */

/** @defgroup NPOR_How_To_Use How To Use
 *  @{

 The NPOR driver can be used as follows:

 @} */

/** @defgroup NPOR_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/
/** @defgroup NPOR_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief  Check NPOR detect source power state.
 * @return HAL_Check
 */
HAL_SECTION_SRAM_DATA HAL_Check HAL_NPOR_IsPowergood(void)
{
    return (READ_REG(PMU_GRF->SOC_STATUS0) & PMU_GRF_SOC_STATUS0_NPOR_POWERGOOD_MASK);
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_NPOR_MODULE_ENABLED */
