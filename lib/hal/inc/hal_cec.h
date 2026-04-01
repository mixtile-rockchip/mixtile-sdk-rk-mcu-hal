/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_CEC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup CEC
 *  @{
 */

#ifndef _HAL_CEC_H_
#define _HAL_CEC_H_

#include "hal_def.h"
#include "hal_base.h"

/***************************** MACRO Definition ******************************/
/** @defgroup CEC_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/

typedef enum {
    CEC_TRANS_STATUS_DONE = 1,
    CEC_TRANS_STATUS_NACK,
    CEC_TRANS_STATUS_TIMEOUT,
    CEC_TRANS_STATUS_ERROR,
} eCEC_TransStatus;

typedef enum {
    CEC_SIGNAL_FREE_TIME_RETRY,
    CEC_SIGNAL_FREE_TIME_NEW_INITIATOR,
    CEC_SIGNAL_FREE_TIME_NEXT_XFER,
} eCEC_FreeTime;

typedef enum {
    CEC_TV_DEVICE,
    CEC_RECORDING_DEVICE,
    CEC_RESERVED_DEVICE,
    CEC_TUNER_DEVICE,
    CEC_PLAYBACK_DEVICE,
    CEC_AUDIO_SYSTEM_DEVICE,
    CEC_PURE_CEC_SWITCH_DEVICE,
    CEC_VIDEO_PROCESSOR_DEVICE,
} eCEC_DeviceType;

typedef enum {
    CEC_TV,
    CEC_RECORDING_DEVICE_1,
    CEC_RECORDING_DEVICE_2,
    CEC_TUNER_1,
    CEC_PLAYBACK_DEVICE_1,
    CEC_AUDIO_SYSTEM,
    CEC_TUNER_2,
    CEC_TUNER_3,
    CEC_PLAYBACK_DEVICE_2,
    CEC_RECORDING_DEVICE_3,
    CEC_TUNER_4,
    CEC_PLAYBACK_DEVICE_3,
    CEC_RESERVED_1,
    CEC_RESERVED_2,
    CEC_SPECIFIC_USE,
    CEC_UNREGISTERD_BROADCAST,
} eCEC_LogicalAddress;

#define CEC_MAX_MSG_SIZE 16

struct CEC_MSG {
    uint32_t len;
    uint8_t msg[CEC_MAX_MSG_SIZE];
    uint8_t rxStatus;
    uint8_t txStatus;
    uint8_t signalFreeTime;
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup CEC_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_CEC_Init(struct CEC_REG *pReg);
HAL_Status HAL_CEC_SendMsg(struct CEC_REG *pReg, struct CEC_MSG *pCecMsg);
HAL_Status HAL_CEC_ReadMsg(struct CEC_REG *pReg, struct CEC_MSG *pCecMsg);
HAL_Status HAL_CEC_SetLoigcAddr(struct CEC_REG *pReg, uint8_t la);
HAL_Status HAL_CEC_IrqHandler(struct CEC_REG *pReg, struct CEC_MSG *pCecMsg);
HAL_Status HAL_CEC_Standy(struct CEC_REG *pReg);
HAL_Status HAL_CEC_Wake(struct CEC_REG *pReg);
HAL_Status HAL_CEC_HPDIrqMute(bool mute);
bool HAL_CEC_GetHPDStatus(void);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_CEC_MODULE_ENABLED */
