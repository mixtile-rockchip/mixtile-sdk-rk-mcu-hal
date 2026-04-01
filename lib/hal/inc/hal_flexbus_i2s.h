/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#if defined(HAL_FLEXBUS_MODULE_ENABLED) && defined(HAL_FLEXBUS_I2S_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup FLEXBUS_I2S
 *  @{
 */

#ifndef __HAL_FLEXBUS_I2S_H
#define __HAL_FLEXBUS_I2S_H

#include "hal_def.h"
#include "hal_base.h"
#include "hal_audio.h"

/***************************** MACRO Definition ******************************/
/** @defgroup FLEXBUS_I2S_Exported_Definition_Group1 Basic Definition
 *  @{
 */

typedef void (*dmaCallback)(void *param);

/***************************** Structure Definition **************************/

/** @brief  FLEXBUS I2S HW information Structure definition */
struct HAL_FLEXBUS_I2S_DEV {
    struct FLEXBUS_LS_CH_REG *pLsReg;
    eCLOCK_Name lsclkID;
    uint32_t lsclkGateID;
    IRQn_Type irqNumLs;
    int lsCh;
    int sig0RmioSel;
    int sig1RmioSel;
    int sig2RmioSel;
    int sig3RmioSel;
};

/** @brief  FLEXBUS I2S buffer Structure definition */
struct FLEXBUS_I2S_BUF {
    uint8_t *buffer;
    uint32_t periodSize;
    uint32_t periodCount;
    uint32_t periodIndex;
    dmaCallback callback;
    void *cbParam;
};

/** @brief  FLEXBUS I2S handle Structure definition */
struct FLEXBUS_I2S_HANDLE {
    struct FLEXBUS_HANDLE *fb;
    struct FLEXBUS_LS_CH_REG *pLsReg;
    struct FLEXBUS_I2S_BUF rxBuf;
    struct FLEXBUS_I2S_BUF txBuf;
    bool isMaster;
    eAUDIO_fmtType format;
    eCLOCK_Name mclk;
};

/** @} */

/***************************** Function Declare ******************************/
/** @defgroup FLEXBUS_I2S_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Status HAL_FLEXBUS_I2S_Probe(struct FLEXBUS_I2S_HANDLE *pI2S, const struct HAL_FLEXBUS_I2S_DEV *pI2SDev);
HAL_Status HAL_FLEXBUS_I2S_Init(struct FLEXBUS_I2S_HANDLE *pI2S, struct AUDIO_INIT_CONFIG *config);
HAL_Status HAL_FLEXBUS_I2S_DeInit(struct FLEXBUS_I2S_HANDLE *pI2S);
HAL_Status HAL_FLEXBUS_I2S_Config(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream, struct AUDIO_PARAMS *params);
HAL_Status HAL_FLEXBUS_I2S_Enable(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream);
HAL_Status HAL_FLEXBUS_I2S_Disable(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream);
HAL_Status HAL_FLEXBUS_I2S_Prepare(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream, struct FLEXBUS_I2S_BUF *buf);
HAL_Status HAL_FLEXBUS_I2S_IrqHandler(struct FLEXBUS_I2S_HANDLE *pI2S);

/** @} */

#endif

/** @} */

/** @} */

#endif  /* HAL_FLEXBUS_MODULE_ENABLED && HAL_FLEXBUS_I2S_MODULE_ENABLED */
