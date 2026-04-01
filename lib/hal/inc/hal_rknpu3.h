/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

 #ifdef HAL_RKNPU3_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKNPU3
 *  @{
 */

#ifndef _HAL_RKNPU3_H_
#define _HAL_RKNPU3_H_

#include "hal_def.h"

/***************************** MACRO Definition ******************************/
/** @defgroup RKNPU3_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/* 核心数量定义 */
#define RKNPU_GLOBAL_CORE_NUM 8
#ifdef RT_USING_RKNPU_MULTI_VRV
#define RKNPU_VRV_NODE_NUM   2
#define RKNPU_LOCAL_CORE_NUM 4 /* 每个节点管理的核心数量 */
/* 核心ID基址定义 */
#if defined(NODE2_RV)
#define RKNPU_CORE_ID_BASE 0
#elif defined(NODE4_RV)
#define RKNPU_CORE_ID_BASE 4
#else
#define RKNPU_CORE_ID_BASE 0 /* 默认为NODE2_RV */
#endif
#else
#define RKNPU_VRV_NODE_NUM   1
#define RKNPU_LOCAL_CORE_NUM 8 /* 每个节点管理的核心数量 */
#define RKNPU_CORE_ID_BASE   0
#endif

/***************************** Structure Definition **************************/

/**
 * @brief RKNPU Driver Configuration Structure
 */
struct HAL_RKNPU3_CONFIG {
    uint32_t bwPriorityAddr;
    uint32_t bwPriorityLength;
    uint32_t dmaMask;
    uint32_t pcDataAmountScale;
    uint32_t pcTaskNumberBits;
    uint32_t pcTaskNumberMask;
    uint32_t pcTaskStatusOffset;
    uint32_t pcDmaCtrl;
    uint32_t bwEnable;
    uint32_t numIrqs;
    uint32_t nbufPhyaddr;
    uint32_t nbufSize;
    uint32_t maxSubmitNumber;
    uint32_t coreMask;
};

/**
 * @brief RKNPU Core Status Information Structure
 */
struct HAL_RKNPU3_CORE_STATUS_INFO {
    uint64_t baseAddr;        /* 核心基地址 */
    uint32_t pc;              /* 程序计数器 */
    uint32_t entryPointAddr;  /* 入口点地址 */
    uint32_t status;          /* 状态寄存器 */
    uint32_t rawStatus;       /* 原始状态寄存器 */
    uint32_t softintStatus;   /* 软中断状态寄存器 */
};

/**
 * @brief RKNPU Device Structure
 */
struct HAL_RKNPU3_DEV {
    struct RKNPU_REG *pCoreRegs[RKNPU_GLOBAL_CORE_NUM];     /* NPU CORE寄存器基地址数组 */
    struct RKNPU_NRV_REG *pNrvRegs[RKNPU_GLOBAL_CORE_NUM];  /* NRV寄存器地址 */
    uint32_t irqNums[RKNPU_GLOBAL_CORE_NUM];                /* 中断号 */
    struct HAL_RKNPU3_CONFIG config;                        /* 动态配置参数 */
    uint32_t aclkGateId;                                    /* ACLK时钟门控ID */
    uint32_t pclkGateId;                                    /* PCLK时钟门控ID */
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup RKNPU3_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Status HAL_RKNPU3_Init(struct HAL_RKNPU3_DEV *dev, struct HAL_RKNPU3_CONFIG *config);
HAL_Status HAL_RKNPU3_DeInit(struct HAL_RKNPU3_DEV *dev);
HAL_Status HAL_RKNPU3_Reset(struct HAL_RKNPU3_DEV *dev, uint32_t coreId);
HAL_Status HAL_RKNPU3_ClearIrq(struct HAL_RKNPU3_DEV *dev, uint32_t coreId);
HAL_Status HAL_RKNPU3_SubmitTask(struct HAL_RKNPU3_DEV *dev, uint32_t coreId, uint32_t entryAddr);
HAL_Status HAL_RKNPU3_GetIrqNum(struct HAL_RKNPU3_DEV *dev, uint32_t coreId, uint32_t *irqNum);
HAL_Status HAL_RKNPU3_ClearSoftIrq(struct HAL_RKNPU3_DEV *dev, uint32_t coreId);
HAL_Status HAL_RKNPU3_CoreStop(struct HAL_RKNPU3_DEV *dev, uint32_t coreId);
HAL_Status HAL_RKNPU3_GetCoreStatus(uint32_t coreId, struct HAL_RKNPU3_CORE_STATUS_INFO *statusInfo);
HAL_Status HAL_RKNPU3_PowerOn(struct HAL_RKNPU3_DEV *dev);
HAL_Status HAL_RKNPU3_PowerOff(struct HAL_RKNPU3_DEV *dev);

/** @} */

#endif

/** @} */

/** @} */

#endif