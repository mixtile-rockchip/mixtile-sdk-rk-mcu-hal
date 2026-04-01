/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_MIPI_DSIDPHY_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup MIPI_DSIDPHY
 *  @{
 */

#ifndef _HAL_MIPI_DSIDPHY_H_
#define _HAL_MIPI_DSIDPHY_H_

/***************************** MACRO Definition ******************************/
/** @defgroup MIPI_DSIDPHY_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/

struct HAL_MIPI_DSIDPHY_DEV {
    struct MIPI_TX_PHY_REG *pReg;
    uint16_t lanes;
};

struct MIPI_DSIDPHY_HANDLE {
    struct MIPI_TX_PHY_REG *pReg;
    uint16_t lanes;
};

typedef enum {
    RV1108_MIPI_DSIDPHY,
    RK1808_MIPI_DSIDPHY,
    RK3506_MIPI_DSIDPHY,
    RK3568_MIPI_DSIDPHY
} eMIPI_DSIDPHY_socType;

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup MIPI_DSIDPHY_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_MIPI_DSIDPHY_BgpdEnable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_DaPwrokEnable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_PllLdoEnable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_LaneEnable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_Reset(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_TimingInit(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy, unsigned int laneMbps, eMIPI_DSIDPHY_socType socType);
HAL_Status HAL_MIPI_DSIDPHY_LaneDisable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_PllLdoDisable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_DaPwrokDisable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_BgpdDisable(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy);
HAL_Status HAL_MIPI_DSIDPHY_SetPll(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy, uint16_t fbDiv, uint8_t preDiv, eMIPI_DSIDPHY_socType socType);
HAL_Status HAL_MIPI_DSIDPHY_Init(struct MIPI_DSIDPHY_HANDLE *pMipiDsiDphy, const struct HAL_MIPI_DSIDPHY_DEV *dev);

/** @} */
#endif

/** @} */

/** @} */

#endif /* HAL_MIPI_DSIDPHY_MODULE_ENABLED */
