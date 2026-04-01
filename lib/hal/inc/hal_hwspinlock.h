/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_HWSPINLOCK_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup HWSPINLOCK
 *  @{
 */

#ifndef _HAL_HWSPINLOCK_H_
#define _HAL_HWSPINLOCK_H_

#include "hal_def.h"

/***************************** MACRO Definition ******************************/

#if defined(SPINLOCK_BASE)
#define HWSPINLOCK_REVISION 0x100U
#define SPINLOCK0_BASE      SPINLOCK_BASE

#elif (SPINLOCK1_BASE - SPINLOCK0_BASE == 0x1000U)
#define HWSPINLOCK_REVISION  0x200U
#define HWSPINLOCK_CHAN_SPAN 0x1000U

#elif (SPINLOCK1_BASE - SPINLOCK0_BASE == 0x10000U)
#define HWSPINLOCK_CHAN_SPAN 0x10000U

#if defined(SPINLOCK_VERSION_OFFSET)
#define HWSPINLOCK_REVISION ((SPINLOCK_VERSION & SPINLOCK_VERSION_VERSION_MASK) >> SPINLOCK_VERSION_VERSION_SHIFT)
#else
#define HWSPINLOCK_REVISION 0x210U
#endif

#else
#error "HWSPINLOCK_REVISION is required"
#endif

#if (HWSPINLOCK_REVISION < 0x200U)
#define HWSPINLOCK_LOCK_CNT 64U

#elif !defined(HWSPINLOCK_LOCK_CNT) /* Can overwrite in soc.h */
#define HWSPINLOCK_LOCK_CNT 32U
#endif

#if (HWSPINLOCK_REVISION <= 0x210U)
#define HWSPINLOCK_USER_CNT 0xFU

#else
#define HWSPINLOCK_USER_CNT 0x3FU
#endif

/***************************** Function Declare ******************************/
/** @defgroup HWSPINLOCK_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Check HAL_HWSPINLOCK_TryLock(uint32_t lockID);
void HAL_HWSPINLOCK_Unlock(uint32_t lockID);
uint32_t HAL_HWSPINLOCK_GetOwner(uint32_t lockID);
uint32_t HAL_HWSPINLOCK_GetPLockOwner(uint32_t lockID);
void HAL_HWSPINLOCK_ClrPLock(uint32_t lockID);
HAL_Check HAL_HWSPINLOCK_IsPLockMode(struct SPINLOCK_REG *hwlock);
HAL_Status HAL_HWSPINLOCK_EnablePLockMode(struct SPINLOCK_REG *hwlock);
HAL_Status HAL_HWSPINLOCK_DisablePLockMode(struct SPINLOCK_REG *hwlock);
HAL_Status HAL_HWSPINLOCK_Init(uint32_t ownerID);
HAL_Status HAL_HWSPINLOCK_SetBaseAddr(uint32_t index, void *addr);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_HWSPINLOCK_MODULE_ENABLED */
