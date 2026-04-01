/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_MIPI_DSI_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup MIPI_DSI
 *  @{
 */

#ifndef _HAL_MIPI_DSI_H_
#define _HAL_MIPI_DSI_H_

/***************************** MACRO Definition ******************************/
/** @defgroup MIPI_DSI_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/

struct HAL_MIPI_DSI_DEV {
    struct MIPI_DSI_REG *pReg;
    struct GRF_REG *pGrfReg;
    uint8_t lanes;
};

struct MIPI_DSI_HANDLE {
    struct MIPI_DSI_REG *pReg;
    struct GRF_REG *pGrfReg;
    uint8_t lanes;
};

typedef enum {
    MIPI_DSI_DCS_COMPRESSION_MODE        = 0x07,
    MIPI_DSI_GENERIC_SHORT_WRITE_0_PARAM = 0x03,
    MIPI_DSI_GENERIC_SHORT_WRITE_1_PARAM = 0x13,
    MIPI_DSI_GENERIC_SHORT_WRITE_2_PARAM = 0x23,
    MIPI_DSI_DCS_SHORT_WRITE             = 0x05,
    MIPI_DSI_DCS_SHORT_WRITE_PARAM       = 0x15,
    MIPI_DSI_NULL_PACKET                 = 0x09,
    MIPI_DSI_BLANKING_PACKET             = 0x19,
    MIPI_DSI_GENERIC_LONG_WRITE          = 0x29,
    MIPI_DSI_DCS_LONG_WRITE              = 0x39,
    MIPI_DSI_PPS_LONG_WRITE              = 0x0A,
} eMIPI_DSI_dataType;

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup DSI_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_MIPI_DSI_DphyTimingConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                         struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_DsiInit(struct MIPI_DSI_HANDLE *pMipiDsi, unsigned int laneMbps);
HAL_Status HAL_MIPI_DSI_MsgHsModeConfig(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_MsgLpModeConfig(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_Enable(struct MIPI_DSI_HANDLE *pMipiDsi,
                               struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_Disable(struct MIPI_DSI_HANDLE *pMipiDsi,
                                struct DISPLAY_MODE_INFO *pModeInfo);

HAL_Status HAL_MIPI_DSI_SendPacket(struct MIPI_DSI_HANDLE *pMipiDsi, eMIPI_DSI_dataType dataType,
                                   uint8_t payloadLen, const uint8_t *payload);
HAL_Status HAL_MIPI_DSI_ModeConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                   struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_PacketHandlerConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                            struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_VerticalTimingConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                             struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_DpiConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                  struct DISPLAY_MODE_INFO *pModeInfo,
                                  uint16_t busFormat);
HAL_Status HAL_MIPI_DSI_LineTimerConfig(struct MIPI_DSI_HANDLE *pMipiDsi,
                                        unsigned int laneMbps,
                                        struct DISPLAY_MODE_INFO *pModeInfo);
HAL_Status HAL_MIPI_DSI_UpdateLineTimer(struct MIPI_DSI_HANDLE *pMipiDsi,
                                        unsigned int laneMbps,
                                        struct DISPLAY_MODE_INFO *pModeInfo,
                                        struct DISPLAY_RECT *pDisplayRect);
HAL_Status HAL_MIPI_DSI_PhyInit(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_PhyPowerOn(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_PhyPowerOff(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_ClrErr(struct MIPI_DSI_HANDLE *pMipiDsi);
HAL_Status HAL_MIPI_DSI_Init(struct MIPI_DSI_HANDLE *pMipiDsi, const struct HAL_MIPI_DSI_DEV *dev);
/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_MIPI_DSI_MODULE_ENABLED */
