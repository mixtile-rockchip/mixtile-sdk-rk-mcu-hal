/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_HDPTXPHY_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup HDPTXPHY
 *  @{
 */

#ifndef _HAL_HDPTXPHY_RK3588_H_
#define _HAL_HDPTXPHY_RK3588_H_

/***************************** MACRO Definition ******************************/
/** @defgroup HDPTXPHY_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/
/**
  * @brief HDPTXPHY link rate type
  */
typedef enum {
    DP_BW_RBR,
    DP_BW_HBR,
    DP_BW_HBR2,
    DP_BW_HBR3,
} eHDPTXPHY_linkRateType;

/**
  * @brief HDPTXPHY extra link rate type
  */
typedef enum {
    EDP_BW_2_16,
    EDP_BW_2_43,
    EDP_BW_3_24,
    EDP_BW_4_32,
} eHDPTXPHY_extraLinkRateType;

/**
  * @brief HDPTXPHY TX driver configuration structure definition
  */
struct TX_DRV_CTRL {
    uint8_t txDrvLvlCtrl;
    uint8_t txDrvPostLvlCtrl;
    uint8_t anaTxDrvIdrvIdnCtrl;
    uint8_t anaTxDrvIdrvIupCtrl;
    uint8_t anaTxDrvAccdrvEn;
    uint8_t anaTxDrvAccdrvCtrl;
    uint8_t txDrvPreLvlCtrl;
    uint8_t anaTxJeqEn;
    uint8_t txJeqEvenCtrl;
    uint8_t txJeqOddCtrl;
};

/**
  * @brief  HDPTXPHY pll configuration structure definition
  */
struct TX_PLL_CTRL {
    uint8_t mdiv;
    uint8_t sdiv;
    uint8_t sdmDenominator;
    uint8_t sdmNumeratorSign;
    uint8_t sdmNumerator;
    uint8_t sdcClockDiv;
    uint8_t sdcNumerator;
    uint8_t sdcDenominator;
    uint8_t sscDeviation;
    uint8_t sscFreq;
};

/**
  * @brief  HDPTXPHY handle structure definition
  */
struct HDPTXPHY_HANDLE {
    struct HDPTXPHY_REG *pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg;
    HAL_Check dpMode;
    uint32_t apbClkReset;
    uint32_t initClkReset;
    uint32_t cmnClkReset;
    uint32_t laneClkReset;
};

/**
  * @brief HDPTXPHY HW information definition
  */
struct HAL_HDPTXPHY_DEV {
    struct HDPTXPHY_REG *pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg;
    uint32_t apbClkReset;
    uint32_t initClkReset;
    uint32_t cmnClkReset;
    uint32_t laneClkReset;
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup HDPTXPHY_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_HDPTXPHY_PowerOn(struct HDPTXPHY_HANDLE *pHDPTX);
HAL_Status HAL_HDPTXPHY_PowerOff(struct HDPTXPHY_HANDLE *pHDPTX);
HAL_Status HAL_HDPTXPHY_VerifyConfig(struct HDPTXPHY_HANDLE *pHDPTX,
                                     HAL_Check setRate, HAL_Check setLane, HAL_Check setVoltages,
                                     uint32_t rate, uint32_t lanes,
                                     unsigned int *voltage, unsigned int *pre);
HAL_Status HAL_HDPTXPHY_SetRate(struct HDPTXPHY_HANDLE *pHDPTX,
                                uint32_t rate, HAL_Check ssc);
HAL_Status HAL_HDPTXPHY_SetLanes(struct HDPTXPHY_HANDLE *pHDPTX, uint32_t lanes);
HAL_Status HAL_HDPTXPHY_SetVoltages(struct HDPTXPHY_HANDLE *pHDPTX,
                                    uint32_t rate, uint32_t lanes,
                                    unsigned int *voltage, unsigned int *pre,
                                    HAL_Check dpMode);
HAL_Status HAL_HDPTXPHY_Init(struct HDPTXPHY_HANDLE *pHDPTX, const struct HAL_HDPTXPHY_DEV *dev);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_HDPTXPHY_MODULE_ENABLED */
