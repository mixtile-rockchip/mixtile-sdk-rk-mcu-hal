/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_RKNPU3_MODULE_ENABLED
#if defined(NODE2_RV) || (defined(NODE4_RV) && defined(RT_USING_RKNPU_MULTI_VRV))

#include "hal_rknpu3.h"
#include "hal_bsp.h"

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKNPU3
 *  @{
 */

/** @defgroup RKNPU3_How_To_Use How To Use
 *  @{

The RKNPU3 driver can be used as follows:

1. Initialize the RKNPU3 device:
   - Call HAL_RKNPU3_Init() to initialize the RKNPU device with configuration
   - The driver will automatically initialize address lookup tables for all cores

2. Core management:
   - Call HAL_RKNPU3_Reset() to reset a specific RKNPU core
   - Call HAL_RKNPU3_CoreStop() to stop a specific NPU core
   - Use HAL_RKNPU3_GetCoreStatus() to get core status information

3. Task submission:
   - Call HAL_RKNPU3_SubmitTask() to submit tasks to specific RKNPU cores
   - Tasks will be automatically routed to the correct hardware addresses

4. Interrupt handling:
   - Use HAL_RKNPU3_GetIrqNum() to get the interrupt number for a specific core
   - Call HAL_RKNPU3_ClearIrq() or HAL_RKNPU3_ClearSoftIrq() to clear interrupt status

5. Cleanup:
   - Call HAL_RKNPU3_DeInit() to deinitialize the device

@} */

/** @defgroup RKNPU3_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/* RKNPU基地址掩码：bit[0-29]=0x1C00000, bit[34-35]=0x3 */
 #define RKNPU_BASE_MASK 0xC01C00000ULL
/* RKNPU复位地址掩码：bit[0-29]=0x400A18, bit[34-35]=0x3 */
 #define RKNPU_RESET_MASK 0xC00400A18UL
/* RKNPU hprc地址掩码：bit[0-29]=0x800000, bit[34-35]=0x3 */
 #define RKNPU_HPRC_MASK 0xC00800000ULL

/* RKNPU核心ID位偏移 */
 #define RKNPU_CORE_ID_SHIFT 30

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/* RKNPU地址表 */
static const uintptr_t rknpuBaseAddr[RKNPU_GLOBAL_CORE_NUM] = {
    [0] = RKNPU_BASE_MASK | ((uint64_t)0 << RKNPU_CORE_ID_SHIFT),
    [1] = RKNPU_BASE_MASK | ((uint64_t)1 << RKNPU_CORE_ID_SHIFT),
    [2] = RKNPU_BASE_MASK | ((uint64_t)2 << RKNPU_CORE_ID_SHIFT),
    [3] = RKNPU_BASE_MASK | ((uint64_t)3 << RKNPU_CORE_ID_SHIFT),
    [4] = RKNPU_BASE_MASK | ((uint64_t)4 << RKNPU_CORE_ID_SHIFT),
    [5] = RKNPU_BASE_MASK | ((uint64_t)5 << RKNPU_CORE_ID_SHIFT),
    [6] = RKNPU_BASE_MASK | ((uint64_t)6 << RKNPU_CORE_ID_SHIFT),
    [7] = RKNPU_BASE_MASK | ((uint64_t)7 << RKNPU_CORE_ID_SHIFT),
};

static const uintptr_t rknpuResetAddr[RKNPU_GLOBAL_CORE_NUM] = {
    [0] = RKNPU_RESET_MASK | ((uint64_t)0 << RKNPU_CORE_ID_SHIFT),
    [1] = RKNPU_RESET_MASK | ((uint64_t)1 << RKNPU_CORE_ID_SHIFT),
    [2] = RKNPU_RESET_MASK | ((uint64_t)2 << RKNPU_CORE_ID_SHIFT),
    [3] = RKNPU_RESET_MASK | ((uint64_t)3 << RKNPU_CORE_ID_SHIFT),
    [4] = RKNPU_RESET_MASK | ((uint64_t)4 << RKNPU_CORE_ID_SHIFT),
    [5] = RKNPU_RESET_MASK | ((uint64_t)5 << RKNPU_CORE_ID_SHIFT),
    [6] = RKNPU_RESET_MASK | ((uint64_t)6 << RKNPU_CORE_ID_SHIFT),
    [7] = RKNPU_RESET_MASK | ((uint64_t)7 << RKNPU_CORE_ID_SHIFT),
};

static const uintptr_t rknpuHprcAddr[RKNPU_GLOBAL_CORE_NUM] = {
    [0] = RKNPU_HPRC_MASK | ((uint64_t)0 << RKNPU_CORE_ID_SHIFT),
    [1] = RKNPU_HPRC_MASK | ((uint64_t)1 << RKNPU_CORE_ID_SHIFT),
    [2] = RKNPU_HPRC_MASK | ((uint64_t)2 << RKNPU_CORE_ID_SHIFT),
    [3] = RKNPU_HPRC_MASK | ((uint64_t)3 << RKNPU_CORE_ID_SHIFT),
    [4] = RKNPU_HPRC_MASK | ((uint64_t)4 << RKNPU_CORE_ID_SHIFT),
    [5] = RKNPU_HPRC_MASK | ((uint64_t)5 << RKNPU_CORE_ID_SHIFT),
    [6] = RKNPU_HPRC_MASK | ((uint64_t)6 << RKNPU_CORE_ID_SHIFT),
    [7] = RKNPU_HPRC_MASK | ((uint64_t)7 << RKNPU_CORE_ID_SHIFT),
};

/********************* Private Function Definition ***************************/

/** @} */

/********************* Public Function Definition ****************************/

/** @defgroup RKNPU3_Exported_Functions_Group1 Init and DeInit

  This section provides functions allowing to init and deinit the module:

  *  @{
  */

/**
 * @brief Initialize RKNPU Hardware
 * @param dev RKNPU Device
 * @param config Configuration Parameters
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_Init(struct HAL_RKNPU3_DEV *dev, struct HAL_RKNPU3_CONFIG *config)
{
    uint32_t i;

    if (dev == NULL || config == NULL) {
        return HAL_INVAL;
    }

    /* 复制配置 */
    memcpy(&dev->config, config, sizeof(struct HAL_RKNPU3_CONFIG));

    /* 初始化中断号数组 */
    for (i = 0; i < RKNPU_GLOBAL_CORE_NUM; i++) {
        dev->irqNums[i] = LOC_RKNN_INTR_0_IRQn + i;
    }

    /* 初始化时钟门控ID */
    dev->aclkGateId = ACLK_RKNN_ROOT_SRC_GATE;
    dev->pclkGateId = 0;

    return HAL_OK;
}

/**
 * @brief Destroy RKNPU Hardware
 * @param dev RKNPU Device
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_DeInit(struct HAL_RKNPU3_DEV *dev)
{
    if (dev == NULL) {
        return HAL_INVAL;
    }

    return HAL_OK;
}

/** @} */

/** @defgroup RKNPU3_Exported_Functions_Group2 Core Control

  This section provides functions for controlling RKNPU cores:

  *  @{
  */

/**
 * @brief Reset RKNPU Core
 * @param dev RKNPU Device
 * @param coreId Core ID
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_Reset(struct HAL_RKNPU3_DEV *dev, uint32_t coreId)
{
    HAL_ASSERT(dev != NULL);

    /* 检查核心ID是否在当前节点管理范围内 */
    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    // uint64_t reset_addr = g_rknpu_reset_addr[core_id];

    // *(volatile uint32_t *)reset_addr = 0x000c000c;
    // *(volatile uint32_t *)reset_addr = 0x000c0000;

    // /* 清除中断 */
    // *(volatile uint32_t *)(g_rknpu_base_addr[core_id] + 0x60) = 0x0;

    return HAL_OK;
}

/**
 * @brief Stop NPU Core
 * @param dev RKNPU Device
 * @param coreId Core ID
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_CoreStop(struct HAL_RKNPU3_DEV *dev, uint32_t coreId)
{
    HAL_ASSERT(dev != NULL);

    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    uint64_t resetAddr = rknpuResetAddr[coreId];

    *(volatile uint32_t *)resetAddr = 0x000c000c;
    *(volatile uint32_t *)resetAddr = 0x000c0000;

    return HAL_OK;
}

/** @} */

/** @defgroup RKNPU3_Exported_Functions_Group3 Task Management

  This section provides functions for RKNPU task submission and management:

  *  @{
  */

/**
 * @brief Submit Task to RKNPU Hardware
 * @param dev RKNPU Device
 * @param coreId Local Core ID
 * @param entry_addr Entry Address (Local Address + Entry Point Offset)
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_SubmitTask(struct HAL_RKNPU3_DEV *dev, uint32_t coreId, uint32_t entry_addr)
{
    HAL_ASSERT(dev != NULL);

    /* 检查核心ID是否在当前节点管理范围内 */
    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    uint64_t baseAddr = rknpuBaseAddr[coreId];
    uint64_t hprcAddr = rknpuHprcAddr[coreId];
    uint64_t resetAddr = rknpuResetAddr[coreId];

    *(volatile uint32_t *)resetAddr = 0x000c000c;
    /* 设置HPRC地址 */
    *(volatile uint32_t *)hprcAddr = 0x20002;
    /* 重置NPU */
    *(volatile uint32_t *)resetAddr = 0x000c0000;

    /* 设置入口点 */
    *(volatile uint32_t *)(baseAddr + 0x2608) = 0;  // 所有NRV代码都从0x00000000开始执行

    /* 启动NPU */
    *(volatile uint32_t *)(baseAddr + 0x2600) = 0x1;

    return HAL_OK;
}

/** @} */

/** @defgroup RKNPU3_Exported_Functions_Group4 Interrupt Management

  This section provides functions for RKNPU interrupt handling:

  *  @{
  */

/**
 * @brief Clear Interrupt Status
 * @param dev RKNPU Device
 * @param coreId Local Core ID
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_ClearIrq(struct HAL_RKNPU3_DEV *dev, uint32_t coreId)
{
    HAL_ASSERT(dev != NULL);

    /* 检查核心ID是否在当前节点管理范围内 */
    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    *(volatile uint32_t *)(rknpuBaseAddr[coreId] + 0x60) = 0x0;

    return HAL_OK;
}

/**
 * @brief Get Core Interrupt Number
 * @param dev RKNPU Device
 * @param coreId Local Core ID
 * @param irqNum Interrupt Number Pointer
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_GetIrqNum(struct HAL_RKNPU3_DEV *dev, uint32_t coreId, uint32_t *irqNum)
{
    HAL_ASSERT(dev != NULL);
    HAL_ASSERT(irqNum != NULL);

    /* 检查核心ID是否在当前节点管理范围内 */
    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    /* 获取中断号 */
    *irqNum = dev->irqNums[coreId];

    return HAL_OK;
}

/**
 * @brief Clear Soft Interrupt Status
 * @param dev RKNPU Device
 * @param coreId Local Core ID
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_ClearSoftIrq(struct HAL_RKNPU3_DEV *dev, uint32_t coreId)
{
    HAL_ASSERT(dev != NULL);

    /* 检查核心ID是否在当前节点管理范围内 */
    if (coreId >= RKNPU_GLOBAL_CORE_NUM) {
        return HAL_INVAL;
    }

    *(volatile uint32_t *)(rknpuBaseAddr[coreId] + 0x60) = 0x0;

    return HAL_OK;
}

/** @} */

/** @defgroup RKNPU3_Exported_Functions_Group5 Status and Information

  This section provides functions for getting RKNPU status and information:

  *  @{
  */

/**
 * @brief Get Core Status Information
 * @param coreId Global Core ID
 * @param statusInfo Status Information Structure Pointer
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_GetCoreStatus(uint32_t coreId, struct HAL_RKNPU3_CORE_STATUS_INFO *statusInfo)
{
    if (coreId >= RKNPU_GLOBAL_CORE_NUM || statusInfo == NULL) {
        return HAL_INVAL;
    }

    uint64_t baseAddr = rknpuBaseAddr[coreId];

    statusInfo->baseAddr = baseAddr;
    statusInfo->pc = *(volatile uint32_t *)(baseAddr + 0x268c);
    statusInfo->entryPointAddr = *(volatile uint32_t *)(baseAddr + 0x2608);
    statusInfo->status = *(volatile uint32_t *)(baseAddr + 0x44);
    statusInfo->rawStatus = *(volatile uint32_t *)(baseAddr + 0x48);
    statusInfo->softintStatus = *(volatile uint32_t *)(baseAddr + 0x60);

    return HAL_OK;
}

/** @} */

/** @defgroup RKNPU3_Exported_Functions_Group6 Power Management

  This section provides functions for RKNPU power management:

  *  @{
  */

/**
 * @brief Power on RKNPU
 * @param dev RKNPU Device
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_PowerOn(struct HAL_RKNPU3_DEV *dev)
{
    HAL_ASSERT(dev != NULL);

#ifdef HAL_CRU_MODULE_ENABLED
    if (dev->aclkGateId != 0) {
        HAL_CRU_ClkEnable(dev->aclkGateId);
    }

    if (dev->pclkGateId != 0) {
        HAL_CRU_ClkEnable(dev->pclkGateId);
    }
#endif

    return HAL_OK;
}

/**
 * @brief Power off RKNPU
 * @param dev RKNPU Device
 * @return HAL_Status
 */
HAL_Status HAL_RKNPU3_PowerOff(struct HAL_RKNPU3_DEV *dev)
{
    HAL_ASSERT(dev != NULL);

#ifdef HAL_CRU_MODULE_ENABLED
    if (dev->pclkGateId != 0) {
        HAL_CRU_ClkDisable(dev->pclkGateId);
    }

    if (dev->aclkGateId != 0) {
        HAL_CRU_ClkDisable(dev->aclkGateId);
    }
#endif

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif
#endif /* HAL_RKNPU3_MODULE_ENABLED */