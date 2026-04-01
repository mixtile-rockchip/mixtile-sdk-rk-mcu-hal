/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_HWSPINLOCK_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup HWSPINLOCK
 *  @{
 */

/** @defgroup HWSPINLOCK_How_To_Use How To Use
 *  @{

 The HWSpinlock HAL can be used as follows:

 1. General usage

    - Users invoke HAL_HWSPINLOCK_Init() to assign the owner ID of locks at init stage;
    - Users pass lock ID and invoke HAL_HWSPINLOCK_TryLock() to try lock. The
      timeout mechanism is recommended to be implemented in the users' driver.
    - Users invoke HAL_HWSPINLOCK_Unlock() to release the lock after using it.

 2. Advanced usage for Pending lock

    Starting from version 2.20, the IP has introduced the pending lock which can
    alleviate the lock starvation problem to some extent. Note, the steps below
    only support from version 2.20.

    - Users invoke HAL_HWSPINLOCK_EnablePLockMode() to enable the feature close
      on the heels of HAL_HWSPINLOCK_Init(), users can first invoke
      HAL_HWSPINLOCK_IsPLockMode() to check the mode has been enabled or not.
    - Users pass lock ID and invoke HAL_HWSPINLOCK_ClrPLock() to clear the pending
      lock when do try the lock timeout in the user's driver.

 3. Lock starvation Debug
    For Pending lock using, when one or more users fail to acquire the lock for
    a long time, it's possible that one of the users forgot to clear the PLOCK.
    When this occurs, the users that cannot acquire the lock can invoke
    HAL_HWSPINLOCK_IsPLockMode() to check whether the mode is enabled or not
    first. If it is confirmed that the PLOCK mode is enabled, then invoke
    HAL_HWSPINLOCK_GetPlockOwner() to find out who has taken the PLOCK and not
    cleared it.

 4. Set HWSPINLOCK Base Address
    Users can invoke HAL_HWSPINLOCK_SetBaseAddr() to set the base address of
    HWSPINLOCK IP at init stage.

 @} */

/** @defgroup HWSPINLOCK_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define HWSPINLOCK_STATUS_MASK (HWSPINLOCK_USER_CNT << 0U)
#define HWSPINLOCK_PLOCK_MASK  (HWSPINLOCK_USER_CNT << 0U)
#define IS_VALID_LOCKID(n)     ((uint32_t)(n) < HWSPINLOCK_LOCK_CNT)
#define IS_VALID_OWNERID(n)    ((n) > 0U && (n) <= HWSPINLOCK_USER_CNT)
#define HWSPINLOCK_INSTANCES   (HWSPINLOCK_LOCK_CNT >> 5U)

#if (HWSPINLOCK_REVISION >= 0x200U)
#define HWSPINLOCK_BASE(n) \
    ((struct SPINLOCK_REG *)(g_hwlockBaseAddr[(n) >> 5U] + (((n) >> 3U) & 3U) * HWSPINLOCK_CHAN_SPAN))

#define SPINLOCK_STATUS(n) \
    (HWSPINLOCK_BASE(n)->STATUS[(n) & 7U])

#if (HWSPINLOCK_REVISION >= 0x220U)
#define SPINLOCK_PLOCK(n) \
    (HWSPINLOCK_BASE(n)->PLOCK[(n) & 7U])
#endif

#else /* HWSPINLOCK_REVISION < 0x200U */
#define HWSPINLOCK_BASE(n) \
    ((struct SPINLOCK_REG *)(g_hwlockBaseAddr[0]))

#define SPINLOCK_STATUS(n) \
    (HWSPINLOCK_BASE(n)->STATUS[(n)])
#endif

/********************* Private Variable Definition ***************************/

/*
 * g_ownerID variable *MUST* be initialized by invoking HAL_HWSPINLOCK_Init()
 * before using HWSPINLOCK.
 */
static uint32_t g_ownerID;

static uintptr_t g_hwlockBaseAddr[HWSPINLOCK_INSTANCES] = {
    SPINLOCK0_BASE,
#if (HWSPINLOCK_REVISION >= 0x200U) && (HWSPINLOCK_INSTANCES > 1U)
    SPINLOCK4_BASE,
#endif
};

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup HWSPINLOCK_Exported_Functions_Group1 TryLock and Unlock Functions

This section provides functions allowing to Trylock and Unlock HWSPINLOCK:

*  @{
*/

/**
 * @brief  HWSPINLOCK Try to Lock API.
 * @param  lockID: The Lock ID which try to lock.
 * @return The lock status, 1 means locked and 0 is not.
 */
HAL_Check HAL_HWSPINLOCK_TryLock(uint32_t lockID)
{
    HAL_ASSERT(IS_VALID_LOCKID(lockID));

    /** Force to check Owner ID is initialized or not */
    if (!IS_VALID_OWNERID(g_ownerID)) {
        return HAL_FALSE;
    }

    WRITE_REG(SPINLOCK_STATUS(lockID), g_ownerID);

    /*
     * Read and compare the Owner ID,
     * if equal, we attempt to acquire the lock, otherwise,
     * someone else has it.
     */
    return (g_ownerID == (HWSPINLOCK_STATUS_MASK &
                          READ_REG(SPINLOCK_STATUS(lockID))));
}

/**
 * @brief  HWSPINLOCK Unlock API
 * @param  lockID: The Lock ID which try to unlock.
 */
void HAL_HWSPINLOCK_Unlock(uint32_t lockID)
{
    uint32_t owner;

    HAL_ASSERT(IS_VALID_LOCKID(lockID));

    owner = READ_REG(SPINLOCK_STATUS(lockID)) & HWSPINLOCK_STATUS_MASK;
    if (g_ownerID != owner) {
        return;
    }

    /* Release the lock by writing 0 to it */
    WRITE_REG(SPINLOCK_STATUS(lockID), 0);
}

/**
 * @brief  HWSPINLOCK Get Owner API
 * @param  lockID: The Lock ID which get owner.
 * @return The current owner of the lockID.
 */
uint32_t HAL_HWSPINLOCK_GetOwner(uint32_t lockID)
{
    HAL_ASSERT(IS_VALID_LOCKID(lockID));

    return (HWSPINLOCK_STATUS_MASK &
            READ_REG(SPINLOCK_STATUS(lockID)));
}

/**
 * @brief  HWSPINLOCK Get Pending lock Owner API
 * @param  lockID: The Lock ID which get owner.
 * @return The current owner of the Pending lock.
 */
uint32_t HAL_HWSPINLOCK_GetPLockOwner(uint32_t lockID)
{
#if (HWSPINLOCK_REVISION >= 0x220U)
    HAL_ASSERT(IS_VALID_LOCKID(lockID));

    return (HWSPINLOCK_PLOCK_MASK & READ_REG(SPINLOCK_PLOCK(lockID)));
#else

    return 0;
#endif
}

/**
 * @brief  HWSPINLOCK Clear Pending Lock API
 * @param  lockID: The Lock ID which want to clear.
 */
void HAL_HWSPINLOCK_ClrPLock(uint32_t lockID)
{
#if (HWSPINLOCK_REVISION >= 0x220U)
    HAL_ASSERT(IS_VALID_LOCKID(lockID));

    /* Clear the plock by writing owner ID */
    WRITE_REG(SPINLOCK_PLOCK(lockID), g_ownerID);
#endif
}

/**
 * @brief  HWSPINLOCK Pending Lock Mode Check
 * @param  hwlock: Spinlock base addr.
 * @return HAL_Check
 */
HAL_Check HAL_HWSPINLOCK_IsPLockMode(struct SPINLOCK_REG *hwlock)
{
#if (HWSPINLOCK_REVISION >= 0x220U)
    HAL_ASSERT(IS_SPINLOCK_INSTANCE(hwlock));

    return !!hwlock->CONFIG;
#else

    return HAL_FALSE;
#endif
}

/**
 * @brief  HWSPINLOCK Enable Pending Lock Mode
 * @param  hwlock: Spinlock base addr.
 * @return HAL_Status
 */
HAL_Status HAL_HWSPINLOCK_EnablePLockMode(struct SPINLOCK_REG *hwlock)
{
#if (HWSPINLOCK_REVISION >= 0x220U)
    HAL_ASSERT(IS_SPINLOCK_INSTANCE(hwlock));

    hwlock->CONFIG = 1;

    return HAL_OK;
#else

    return HAL_INVAL;
#endif
}

/**
 * @brief  HWSPINLOCK Disable Pending Lock Mode
 * @param  hwlock: Spinlock base addr.
 * @return HAL_Status
 */
HAL_Status HAL_HWSPINLOCK_DisablePLockMode(struct SPINLOCK_REG *hwlock)
{
#if (HWSPINLOCK_REVISION >= 0x220U)
    HAL_ASSERT(IS_SPINLOCK_INSTANCE(hwlock));

    hwlock->CONFIG = 0;

    return HAL_OK;
#else

    return HAL_INVAL;
#endif
}

/**
 * @brief  HWSPINLOCK Init API
 * @param  ownerID: The Owner ID wanna set.
 * @return HAL_Status
 */
HAL_Status HAL_HWSPINLOCK_Init(uint32_t ownerID)
{
    if (!IS_VALID_OWNERID(ownerID)) {
        return HAL_INVAL;
    }

    if (g_ownerID) {
        return g_ownerID == ownerID ? HAL_OK : HAL_INVAL;
    }

    g_ownerID = ownerID;

    return HAL_OK;
}

/**
 * @brief  HWSPINLOCK Set Base Address API
 * @param  index: HWSPINLOCK IP index.
 * @param  addr: Base address associated with IP index.
 * @return HAL_Status.
 */
HAL_Status HAL_HWSPINLOCK_SetBaseAddr(uint32_t index, void *addr)
{
    if (addr == NULL || index >= HWSPINLOCK_INSTANCES) {
        return HAL_INVAL;
    }

    g_hwlockBaseAddr[index] = (uintptr_t)addr;

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_HWSPINLOCK_MODULE_ENABLED */
