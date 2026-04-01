/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_RKDMA_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKDMA
 *  @{
 */

#ifndef _HAL_RKDMA_H
#define _HAL_RKDMA_H

#include "hal_def.h"

/** @defgroup RKDMA_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** MACRO Definition ******************************/

typedef enum {
    DMA_MT_TRANSFER_CONTIGUOUS,
    DMA_MT_TRANSFER_AUTO_RELOAD,
    DMA_MT_TRANSFER_LINK_LIST,
} eDMA_XFER_TYPE;

typedef enum {
    DMA_BURST_WIDTH_1_BYTE,
    DMA_BURST_WIDTH_2_BYTES,
    DMA_BURST_WIDTH_4_BYTES,
    DMA_BURST_WIDTH_8_BYTES,
    DMA_BURST_WIDTH_16_BYTES,
} eDMA_BURST_WIDTH;

/***************************** Structure Definition **************************/

/**
 * DMA_LLI - Linked List Item; a.k.a. DMA block descriptor
 */
struct DMA_LLI {
    uint32_t trfCtl0;
    uint32_t trfCtl1;
    uint32_t sar;
    uint32_t dar;
    uint32_t blockTs;
    uint32_t llpNxt;
    uint16_t sarHigh;
    uint16_t darHigh;
    uint16_t llpNxtHigh;
    uint16_t lliIdx;
} __ALIGNED(32);

/**
 * DMA_CMD - DMA CMD Entry
 */
struct DMA_CMD {
    struct DMA_LLI lli;
    uint32_t trfCfg;
    uint32_t blockCs;
    uint32_t sarReload;
    uint32_t darReload;
    uint16_t sarReloadHigh;
    uint16_t darReloadHigh;
    uint8_t strideChNum;
    uint8_t strideChSize;
    uint16_t rsv0;
    uint32_t strideInc;
    uint32_t rsv1;
} __ALIGNED(64);

struct HAL_RKDMA_CONFIG {
    struct DMA_LLI *lli;
    uint16_t lliCnt;
    uint32_t lliBytes;
    uintptr_t sar;
    uintptr_t dar;
    eDMA_TRANSFER_DIRECTION dir;
    eDMA_SLAVE_BUSWIDTH brstSz;
    eDMA_XFER_FLAG flag;
    uint8_t brstLen;
    DMA_Callback callback;
    void *cparam;
};

/**
 * HAL_RKDMA_CHAN - DMA Channel.
 */
struct HAL_RKDMA_CHAN {
    struct DMA_CMD cmd;
    struct DMA_LCH *lch;
    struct DMA_LLI *lli;

    uintptr_t fifoAddr;
    eDMA_TRANSFER_DIRECTION dir;
    eDMA_XFER_FLAG flag;

    DMA_ToDmaAddrFunc toDmaAddrFunc;

    DMA_Callback callback;
    void *cparam;
};

/**
 * HAL_RKDMA_DEV - DMA Dev.
 */
struct HAL_RKDMA_DEV {
    struct DMA_REG *pReg;
    IRQn_Type irqNum;
    uint64_t irqMask;
};
/** @} */

/***************************** Function Declare ******************************/
/** @defgroup RKDMA_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Status HAL_RKDMA_Init(struct DMA_REG *pReg);
HAL_Status HAL_RKDMA_DeInit(struct DMA_REG *pReg);

HAL_Status HAL_RKDMA_Prepare(struct HAL_RKDMA_CHAN *ch, struct HAL_RKDMA_CONFIG *cfg);
HAL_Status HAL_RKDMA_Start(struct HAL_RKDMA_CHAN *ch);
HAL_Status HAL_RKDMA_Stop(struct HAL_RKDMA_CHAN *ch);

uint64_t HAL_RKDMA_GetPosition(struct HAL_RKDMA_CHAN *ch);
uint32_t HAL_RKDMA_IrqHandler(struct HAL_RKDMA_CHAN *ch);

HAL_Status HAL_RKDMA_EnableSharedIrq(struct DMA_REG *pReg, uint64_t irqBits);
uint64_t HAL_RKDMA_SharedIrqHandler(struct DMA_REG *pReg);

uint32_t HAL_RKDMA_GetMaxBusWidth(struct DMA_REG *pReg);
uint32_t HAL_RKDMA_GetMaxBurst(struct DMA_REG *pReg);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_RKDMA_MODULE_ENABLED */
