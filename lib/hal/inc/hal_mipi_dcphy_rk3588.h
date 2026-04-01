/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_MIPI_DCPHY_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup MIPI_DCPHY
 *  @{
 */

#ifndef _HAL_MIPI_DCPHY_RK3588_H_
#define _HAL_MIPI_DCPHY_RK3588_H_

/***************************** MACRO Definition ******************************/
/** @defgroup MIPI_DCPHY_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/

/**
  * @brief  MIPI DCPHY handle structure definition
  */
struct MIPI_DCPHY_HANDLE {
    struct DCPHY_REG *pReg;
    struct DCPHY_GRF_REG *pGrfReg;
    uint32_t apbClkReset;
    uint32_t mphyClkReset;
    uint64_t maxCphyBw;
    uint64_t maxDphyBw;
};

/**
  * @brief MIPI_DCPHY HW information definition
  */
struct HAL_MIPI_DCPHY_DEV {
    struct DCPHY_REG *pReg;
    struct DCPHY_GRF_REG *pGrfReg;
    uint32_t apbClkReset;
    uint32_t mphyClkReset;
    uint64_t maxCphyBw;
    uint64_t maxDphyBw;
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup MIPI_DCPHY_Public_Function_Declare Public Function Declare
 *  @{
 */
void HAL_MIPI_CphyLaneEnable(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_CphyTimingInit(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY, uint64_t rate);
void HAL_MIPI_DcphyHsVregAmpConfig(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_CphyModeEnable(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_DphyClkLaneTimingInit(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY, uint64_t rate);
void HAL_MIPI_DphyDataLaneTimingInit(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY, uint64_t rate);
void HAL_MIPI_DcphyPllEnable(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_DphyLaneEnable(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY, uint8_t lanes);
void HAL_MIPI_DcphyPllConfigure(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY,
                                uint8_t prediv, uint16_t fbdiv, int32_t dsm,
                                uint8_t scaler, bool sscEn, uint8_t mfr, uint8_t mrr);
void HAL_MIPI_DcphyResetAssert(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_DcphyResetDeassert(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY);
void HAL_MIPI_DcphyBiasBlockEnable(struct MIPI_DCPHY_HANDLE *pMIPI_DCPHY, bool c_option);
HAL_Status HAL_MIPI_DcphyInit(struct MIPI_DCPHY_HANDLE *pDCPHYTX, const struct HAL_MIPI_DCPHY_DEV *dev);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_MIPI_DCPHY_MODULE_ENABLED */
