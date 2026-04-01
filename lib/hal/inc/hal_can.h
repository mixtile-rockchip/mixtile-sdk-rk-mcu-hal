/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_CAN_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup CAN
 *  @{
 */

#ifndef _HAL_CAN_H_
#define _HAL_CAN_H_

#include "hal_def.h"

/*************************** MACRO Definition ****************************/
/** @defgroup CAN_Exported_Definition_Group1 Basic Definition
 *  @{
 */

#define CAN_ID_STANDARD 0
#define CAN_ID_EXTENDED 1
#define CAN_RTR_DATA    0
#define CAN_RTR_REMOTE  1
#define CAN_FORMAT      0

/**
  * @brief  CAN HW information definition on a soc
  */
struct HAL_CAN_DEV {
    /* registers base address */
    struct CAN_REG *pReg;
    eCLOCK_Name sclkID;
    uint32_t sclkGateID;
    uint32_t pclkGateID;
    IRQn_Type irqNum;
};

typedef enum {
    CAN_BPS_8MBAUD = 1,
    CAN_BPS_7MBAUD,
    CAN_BPS_6MBAUD,
    CAN_BPS_5MBAUD,
    CAN_BPS_4MBAUD,
    CAN_BPS_3MBAUD,
    CAN_BPS_2MBAUD,
    CAN_BPS_1MBAUD,
    CAN_BPS_800KBAUD,
    CAN_BPS_500KBAUD,
    CAN_BPS_250KBAUD,
    CAN_BPS_200KBAUD,
    CAN_BPS_125KBAUD,
    CAN_BPS_100KBAUD,
    CAN_BPS_50KBAUD,
} eCAN_Bps;

typedef enum {
    CAN_INT_ERR = 1,
    CAN_INT_RX_OF,
    CAN_INT_TX_FINISH,
    CAN_INT_RX_FINISH,
} eCAN_IntType;

typedef enum {
    CAN_MODE_LOOPBACK       = 0x1,
    CAN_MODE_LISTENONLY     = 0x2,
    CAN_MODE_3_SAMPLES      = 0x4,
    CAN_MODE_ONE_SHOT       = 0x8,
    CAN_MODE_BERR_REPORTING = 0x10,
    CAN_MODE_PRESUME_ACK    = 0x40,
} eCAN_Mode;

struct CAN_BPS {
    uint32_t sjw;
    uint32_t brq;
    uint32_t tseg1;
    uint32_t tseg2;
    uint32_t tdc;
};

struct CAN_CONFIG {
    uint32_t canMode;
    uint32_t canFilterId[5];
    eCAN_Bps bps;
};

struct CAN_MSG {
    uint16_t stdId;
    uint32_t extId;
    uint8_t ide;
    uint8_t rtr;
    uint8_t fdf;
    uint8_t dlc;
    uint8_t data[64];
};

/***************************** Structure Definition **************************/

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup CAN_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_CAN_Config(struct CAN_REG *pReg, eCAN_Bps nbps, eCAN_Bps dbps);
HAL_Status HAL_CAN_Init(struct CAN_REG *pReg, struct CAN_CONFIG *initStrust);
HAL_Status HAL_CAN_Start(struct CAN_REG *pReg);
HAL_Status HAL_CAN_Stop(struct CAN_REG *pReg);
HAL_Status HAL_CAN_SetNBps(struct CAN_REG *pReg, eCAN_Bps bsp);
HAL_Status HAL_CAN_SetDBps(struct CAN_REG *pReg, eCAN_Bps bps);
HAL_Status HAL_CAN_Transmit(struct CAN_REG *pReg, struct CAN_MSG *TxMsg);
HAL_Status HAL_CAN_Receive(struct CAN_REG *pReg, struct CAN_MSG *RxMsg);
uint32_t HAL_CAN_GetInterrupt(struct CAN_REG *pReg);
uint32_t HAL_CAN_GetErrInterruptMaskCombin(eCAN_IntType type);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_CAN_MODULE_ENABLED */
