/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_MIPI_DSI2_MODULE_ENABLED
/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup MIPI_DSI2
 *  @{
 */

#ifndef _HAL_MIPI_DSI2_RK3588_H_
#define _HAL_MIPI_DSI2_RK3588_H_

/***************************** MACRO Definition ******************************/
/** @defgroup MIPI_DSI2_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/
/**
  * @brief MIPI_DSI2 handle structure definition
  */
struct MIPI_DSI2_HANDLE {
    struct DSI_REG *pReg;
    struct VO0_GRF_REG *pGrfReg;
    uint32_t clkReset;
    uint32_t apbClkReset;
    bool autoCalcMode;
    uint64_t sysClk; /* in Hz */
    uint64_t dphyMaxBitRatePerLane;
    uint64_t cphyMaxSymbolRatePerLane;
};

/**
  * @brief MIPI_DSI2 HW information definition
  */
struct HAL_MIPI_DSI2_DEV {
    struct DSI_REG *pReg;
    struct VO0_GRF_REG *pGrfReg;
    uint32_t clkReset;
    uint32_t apbClkReset;
    bool autoCalcMode;
    uint64_t sysClk; /* in Hz */
    uint64_t dphyMaxBitRatePerLane;
    uint64_t cphyMaxSymbolRatePerLane;
};

/**
  * @brief mipi dsi2 work mode definition
  */
typedef enum {
    IDLE_MODE = 0,
    AUTOCALC_MODE,
    COMMAND_MODE,
    VIDEO_MODE,
    DATA_STREAM_MODE,
    VIDEO_TEST_MODE,
    DATA_STREAM_TEST_MODE,
} DSI2_modeCtrl;

/**
  * @brief mipi dsi2 video mode definition
  */
typedef enum {
    VID_MODE_TYPE_NON_BURST_SYNC_PULSES,
    VID_MODE_TYPE_NON_BURST_SYNC_EVENTS,
    VID_MODE_TYPE_BURST,
} DSI2_videoModeType;

/**
  * @brief mipi dsi2 phy mode definition
  */
typedef enum {
    DPHY,
    CPHY,
} DSI2_phyType;

/**
  * @brief mipi dsi2  ppi width definition
  */
typedef enum {
    PPI_WIDTH_8_BITS,
    PPI_WIDTH_16_BITS,
    PPI_WIDTH_32_BITS,
} DSI2_ppiWidth;

/**
  * @brief mipi dsi2  ipi depth definition
  */
typedef enum {
    IPI_DEPTH_5_6_5_BITS = 0x02,
    IPI_DEPTH_6_BITS     = 0x03,
    IPI_DEPTH_8_BITS     = 0x05,
    IPI_DEPTH_10_BITS    = 0x06,
} DSI2_ipiDepth;

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup MIPI_DSI2_Public_Function_Declare Public Function Declare
 *  @{
 */
int HAL_MIPI_DSI2_ReadCriRxHdr(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t *val);
int HAL_MIPI_DSI2_ReadCriRxPld(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t *val);
void HAL_MIPI_DSI2_WriteCriTxHdr(struct MIPI_DSI2_HANDLE *pDSITX, bool lp, uint32_t val);
void HAL_MIPI_DSI2_WriteCriTxPld(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t val);
void HAL_MIPI_DSI2_Lp2HsManCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t val);
void HAL_MIPI_DSI2_Hs2LpManCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t val);
HAL_Status HAL_MIPI_DSI2_CriFifoWaitAvail(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_HostAutoCalculationTraining(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_PhyIpiRatioCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t ratio);
void HAL_MIPI_DSI2_PhySysRatioCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t ratio);
void HAL_MIPI_DSI2_PhyClkSetNoContinuous(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
void HAL_MIPI_DSI2_PhyClkModeCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t esc_clk_div);
void HAL_MIPI_DSI2_PhyModeCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint8_t lanes, bool c_option);
void HAL_MIPI_DSI2_SetHfpHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
void HAL_MIPI_DSI2_SetHbpHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
void HAL_MIPI_DSI2_SetHsaHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
void HAL_MIPI_DSI2_SetVidMode(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t video_mode);
void HAL_MIPI_DSI2_SetDataStreamMode(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_IpiLineCfg(struct MIPI_DSI2_HANDLE *pDSITX, struct DISPLAY_MODE_INFO *info,
                              bool video_mode, bool c_option, uint64_t lane_hs_rate);
void HAL_MIPI_DSI2_IpiColorCfg(struct MIPI_DSI2_HANDLE *pDSITX,
                               uint32_t color_depth, bool dsc_enable);
void HAL_MIPI_DSI2_IpiPixPktCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t val);
void HAL_MIPI_DSI2_HostSoftRstAssert(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_HostSoftRstDessert(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_HostPowerUp(struct MIPI_DSI2_HANDLE *pDSITX, bool on);
void HAL_MIPI_DSI2_HostManualModeEnable(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_HostOptionSet(struct MIPI_DSI2_HANDLE *pDSITX,
                                 bool eotp_en, uint8_t channel);
void HAL_MIPI_DSI2_IrqEnable(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
void HAL_MIPI_DSI2_SetCmdMode(struct MIPI_DSI2_HANDLE *pDSITX);
void HAL_MIPI_DSI2_VidTxCfgLpdtDisplayCmdEm(struct MIPI_DSI2_HANDLE *pDSITX, bool enable);
HAL_Status HAL_MIPI_DSI2_Init(struct MIPI_DSI2_HANDLE *pDSITX,
                              const struct HAL_MIPI_DSI2_DEV *dev);
/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_MIPI_DSI2_MODULE_ENABLED */
