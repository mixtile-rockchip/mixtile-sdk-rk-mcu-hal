/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_PMU_MODULE_ENABLED

#ifdef __riscv

/** @addtogroup RK_HAL_Driver
  *  @{
  */

/** @defgroup PMU PMU
  * @brief The pmu event driver for RISC-V
  * @{
  */

/** @defgroup PMU_How_To_Use How To Use
  * @{

- The PMU event is usually used for CPU performance analysis as follows :

  ```
   // Init PMU driver
   HAL_PMU_Init();

   // Config event list you want capture
   HAL_PMU_ConfigCounter(3, event0_id);
   HAL_PMU_ConfigCounter(4, event1_id);

   // Start event counter
   HAL_PMU_StartCounter(3);
   HAL_PMU_StartCounter(4);
   HAL_PMU_StartCycleCounter();

   // Call the function you want to analysis performance
   func();

   // Stop event counter
   HAL_PMU_StopCycleCounter();
   HAL_PMU_StopCounter(4);
   HAL_PMU_StopCounter(3);

   // Read the event counter
   cycles = HAL_PMU_ReadCycleCounter();
   event0 = HAL_PMU_ReadCounter(3);
   event1 = HAL_PMU_ReadCounter(4);

  ```

@} */

/***************************** MACRO Definition ******************************/

/***************************** Structure Definition **************************/

/********************* Public Function Definition ****************************/
/** @defgroup PMU_Exported_Functions_Group5 API Functions
 *  @{
 */

/**
 * @brief  Disable and reset all PMU counter.
 * @return  HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_Init(void)
{
    /* disable all pmu counter, and reset the values */
    __asm volatile ("li t0, 0xffffffff          \n"
                    "csrw mcountinhibit, x3     \n"
                    "csrw mcycle, x0            \n"
                    "csrw minstret, x0          \n"
                    "csrw mhpmcounter3, x0      \n"
                    "csrw mhpmcounter4, x0      \n"
                    "csrw mhpmcounter5, x0      \n"
                    "csrw mhpmcounter6, x0      \n"
                    "csrw mhpmcounter7, x0      \n"
                    "csrw mhpmcounter8, x0      \n"
                    "csrw mhpmcounter9, x0      \n"
                    "csrw mhpmcounter10, x0     \n"
                    "csrw mhpmcounter11, x0     \n"
                    "csrw mhpmcounter12, x0     \n"
                    "csrw mhpmcounter13, x0     \n"
                    "csrw mhpmcounter14, x0     \n"
                    "csrw mhpmcounter15, x0     \n"
                    "csrw mhpmcounter16, x0     \n"
                    "csrw mhpmcounter17, x0     \n"
                    "csrw mhpmcounter18, x0     \n"
                    : : : "t0"
                    );

    return HAL_OK;
}

/**
 * @brief  Config event for the specified counter.
 * @param index: index for the specified counter, the range between HAL_PMU_COUNTER_START and HAL_PMU_COUNTER_END.
 * @param event: event ID you want to capture, you can find them in TRM.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_ConfigCounter(uint32_t index, uint64_t event)
{
    HAL_ASSERT(index >= HAL_PMU_COUNTER_START);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);

    switch (index) {
    case 3:
        __asm volatile ("csrw mhpmevent3, %0" : : "r" (event) :);
        break;
    case 4:
        __asm volatile ("csrw mhpmevent4, %0" : : "r" (event) :);
        break;
    case 5:
        __asm volatile ("csrw mhpmevent5, %0" : : "r" (event) :);
        break;
    case 6:
        __asm volatile ("csrw mhpmevent6, %0" : : "r" (event) :);
        break;
    case 7:
        __asm volatile ("csrw mhpmevent7, %0" : : "r" (event) :);
        break;
    case 8:
        __asm volatile ("csrw mhpmevent8, %0" : : "r" (event) :);
        break;
    case 9:
        __asm volatile ("csrw mhpmevent9, %0" : : "r" (event) :);
        break;
    case 10:
        __asm volatile ("csrw mhpmevent10, %0" : : "r" (event) :);
        break;
    case 11:
        __asm volatile ("csrw mhpmevent11, %0" : : "r" (event) :);
        break;
    case 12:
        __asm volatile ("csrw mhpmevent12, %0" : : "r" (event) :);
        break;
    case 13:
        __asm volatile ("csrw mhpmevent13, %0" : : "r" (event) :);
        break;
    case 14:
        __asm volatile ("csrw mhpmevent14, %0" : : "r" (event) :);
        break;
    case 15:
        __asm volatile ("csrw mhpmevent15, %0" : : "r" (event) :);
        break;
    case 16:
        __asm volatile ("csrw mhpmevent16, %0" : : "r" (event) :);
        break;
    case 17:
        __asm volatile ("csrw mhpmevent17, %0" : : "r" (event) :);
        break;
    case 18:
        __asm volatile ("csrw mhpmevent18, %0" : : "r" (event) :);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Get event ID for the specified counter.
 * @param index: index for the specified counter, the range between HAL_PMU_COUNTER_START and HAL_PMU_COUNTER_END.
 * @param event: the pointer stored event ID for specified counter when success.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_GetCounterEvent(uint32_t index, uint64_t *event)
{
    uint64_t value = 0;

    HAL_ASSERT(index >= HAL_PMU_COUNTER_START);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);
    HAL_ASSERT(event);

    switch (index) {
    case 3:
        __asm volatile ("csrr %0, mhpmevent3" : "=r" (value) : :);
        break;
    case 4:
        __asm volatile ("csrr %0, mhpmevent4" : "=r" (value) : :);
        break;
    case 5:
        __asm volatile ("csrr %0, mhpmevent5" : "=r" (value) : :);
        break;
    case 6:
        __asm volatile ("csrr %0, mhpmevent6" : "=r" (value) : :);
        break;
    case 7:
        __asm volatile ("csrr %0, mhpmevent7" : "=r" (value) : :);
        break;
    case 8:
        __asm volatile ("csrr %0, mhpmevent8" : "=r" (value) : :);
        break;
    case 9:
        __asm volatile ("csrr %0, mhpmevent9" : "=r" (value) : :);
        break;
    case 10:
        __asm volatile ("csrr %0, mhpmevent10" : "=r" (value) : :);
        break;
    case 11:
        __asm volatile ("csrr %0, mhpmevent11" : "=r" (value) : :);
        break;
    case 12:
        __asm volatile ("csrr %0, mhpmevent12" : "=r" (value) : :);
        break;
    case 13:
        __asm volatile ("csrr %0, mhpmevent13" : "=r" (value) : :);
        break;
    case 14:
        __asm volatile ("csrr %0, mhpmevent14" : "=r" (value) : :);
        break;
    case 15:
        __asm volatile ("csrr %0, mhpmevent15" : "=r" (value) : :);
        break;
    case 16:
        __asm volatile ("csrr %0, mhpmevent16" : "=r" (value) : :);
        break;
    case 17:
        __asm volatile ("csrr %0, mhpmevent17" : "=r" (value) : :);
        break;
    case 18:
        __asm volatile ("csrr %0, mhpmevent18" : "=r" (value) : :);
        break;
    }
    *event = value;

    return HAL_OK;
}

/**
 * @brief  Start the specified counter.
 * @param index: index for the specified counter, the range between HAL_PMU_COUNTER_START and HAL_PMU_COUNTER_END.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_StartCounter(uint32_t index)
{
    uint32_t value, ret;

    HAL_ASSERT(index >= HAL_PMU_COUNTER_START);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);

    value = 1 << index;
    __asm volatile ("csrrc %0, mcountinhibit, %1" : "=r" (ret) : "r" (value) :);

    return HAL_OK;
}

/**
 * @brief  Stop the specified counter.
 * @param index: index for the specified counter, the range between HAL_PMU_COUNTER_START and HAL_PMU_COUNTER_END.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_StopCounter(uint32_t index)
{
    uint32_t value, ret;

    HAL_ASSERT(index >= HAL_PMU_COUNTER_START);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);

    value = 1 << index;
    __asm volatile ("csrrs %0, mcountinhibit, %1" : "=r" (ret) : "r" (value) :);

    return HAL_OK;
}

/**
 * @brief  Reset the value of specified counter to zero.
 * @param index: index for the specified counter, the range is HAL_PMU_COUNTER_START - HAL_PMU_COUNTER_END, also include 0(for cycle) and 2(for instruction).
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_ResetCounter(uint32_t index)
{
    HAL_ASSERT(index != 1);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);

    switch (index) {
    case 0:
        __asm volatile ("csrw mcycle, x0");
        break;
    case 2:
        __asm volatile ("csrw minstret, x0");
        break;
    case 3:
        __asm volatile ("csrw mhpmcounter3, x0");
        break;
    case 4:
        __asm volatile ("csrw mhpmcounter4, x0");
        break;
    case 5:
        __asm volatile ("csrw mhpmcounter5, x0");
        break;
    case 6:
        __asm volatile ("csrw mhpmcounter6, x0");
        break;
    case 7:
        __asm volatile ("csrw mhpmcounter7, x0");
        break;
    case 8:
        __asm volatile ("csrw mhpmcounter8, x0");
        break;
    case 9:
        __asm volatile ("csrw mhpmcounter9, x0");
        break;
    case 10:
        __asm volatile ("csrw mhpmcounter10, x0");
        break;
    case 11:
        __asm volatile ("csrw mhpmcounter11, x0");
        break;
    case 12:
        __asm volatile ("csrw mhpmcounter12, x0");
        break;
    case 13:
        __asm volatile ("csrw mhpmcounter13, x0");
        break;
    case 14:
        __asm volatile ("csrw mhpmcounter14, x0");
        break;
    case 15:
        __asm volatile ("csrw mhpmcounter15, x0");
        break;
    case 16:
        __asm volatile ("csrw mhpmcounter16, x0");
        break;
    case 17:
        __asm volatile ("csrw mhpmcounter17, x0");
        break;
    case 18:
        __asm volatile ("csrw mhpmcounter18, x0");
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Read the value of specified counter.
 * @param index: index for the specified counter, the range between HAL_PMU_COUNTER_START and HAL_PMU_COUNTER_END.
 * @param result: the value of specified counter when success.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_ReadCounter(uint32_t index, uint64_t *result)
{
    uint64_t value = 0;

    HAL_ASSERT(index >= HAL_PMU_COUNTER_START);
    HAL_ASSERT(index <= HAL_PMU_COUNTER_END);
    HAL_ASSERT(result);

    switch (index) {
    case 3:
        __asm volatile ("csrr %0, mhpmcounter3" : "=r" (value) : :);
        break;
    case 4:
        __asm volatile ("csrr %0, mhpmcounter4" : "=r" (value) : :);
        break;
    case 5:
        __asm volatile ("csrr %0, mhpmcounter5" : "=r" (value) : :);
        break;
    case 6:
        __asm volatile ("csrr %0, mhpmcounter6" : "=r" (value) : :);
        break;
    case 7:
        __asm volatile ("csrr %0, mhpmcounter7" : "=r" (value) : :);
        break;
    case 8:
        __asm volatile ("csrr %0, mhpmcounter8" : "=r" (value) : :);
        break;
    case 9:
        __asm volatile ("csrr %0, mhpmcounter9" : "=r" (value) : :);
        break;
    case 10:
        __asm volatile ("csrr %0, mhpmcounter10" : "=r" (value) : :);
        break;
    case 11:
        __asm volatile ("csrr %0, mhpmcounter11" : "=r" (value) : :);
        break;
    case 12:
        __asm volatile ("csrr %0, mhpmcounter12" : "=r" (value) : :);
        break;
    case 13:
        __asm volatile ("csrr %0, mhpmcounter13" : "=r" (value) : :);
        break;
    case 14:
        __asm volatile ("csrr %0, mhpmcounter14" : "=r" (value) : :);
        break;
    case 15:
        __asm volatile ("csrr %0, mhpmcounter15" : "=r" (value) : :);
        break;
    case 16:
        __asm volatile ("csrr %0, mhpmcounter16" : "=r" (value) : :);
        break;
    case 17:
        __asm volatile ("csrr %0, mhpmcounter17" : "=r" (value) : :);
        break;
    case 18:
        __asm volatile ("csrr %0, mhpmcounter18" : "=r" (value) : :);
        break;
    }
    *result = value;

    return HAL_OK;
}

/**
 * @brief  Start counting for cycle counter.
 * @retval HAL_OK: success
 *
 */
HAL_Status HAL_PMU_StartCycleCounter(void)
{
    uint32_t value;

    __asm volatile ("csrrci %0, mcountinhibit, 0x1" : "=r" (value) : :);

    return HAL_OK;
}

/**
 * @brief  Stop counting for cycle counter.
 * @retval HAL_OK: success
 *
 */
HAL_Status HAL_PMU_StopCycleCounter(void)
{
    uint32_t value;

    __asm volatile ("csrrsi %0, mcountinhibit, 0x1" : "=r" (value) : :);

    return HAL_OK;
}

/**
 * @brief  Read the value of cycle counter.
 * @param result: the pointer stored value of cycle counter.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_ReadCycleCounter(uint64_t *result)
{
    uint64_t value;

    HAL_ASSERT(result);

    __asm volatile ("csrr %0, mcycle" : "=r" (value) : :);

    *result = value;

    return HAL_OK;
}

/**
 * @brief  Start counting for instruction counter.
 * @retval HAL_OK: success
 *
 */
HAL_Status HAL_PMU_StartInstCounter(void)
{
    uint32_t value;

    __asm volatile ("csrrci %0, mcountinhibit, 0x4" : "=r" (value) : :);

    return HAL_OK;
}

/**
 * @brief  Stop counting for instruction counter.
 * @retval HAL_OK: success
 *
 */
HAL_Status HAL_PMU_StopInstCounter(void)
{
    uint32_t value;

    __asm volatile ("csrrsi %0, mcountinhibit, 0x4" : "=r" (value) : :);

    return HAL_OK;
}

/**
 * @brief  Read the value of instruction counter.
 * @param result: the pointer stored value of instruction counter.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_ReadInstCounter(uint64_t *result)
{
    uint64_t value;

    HAL_ASSERT(result);

    __asm volatile ("csrr %0, minstret" : "=r" (value) : :);

    *result = value;

    return value;
}

/**
 * @brief  Set trigger mode
 * @param start: the start address of function you want to capture
 * @param end: the end address of function you want to capture
 * @param mode: HAL_PMU_TRIGGER_MATCHED: The counter starts counting when the pc address matches the start address,
 *              and ends counting when the pc address matches the end address.
 *              HAL_PMU_TRIGGER_RANGE: The counter starts counting when the pc address enters between start and end,
 *              and stops counting when it run out of start and end.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_SetCounterTrigger(uintptr_t start, uintptr_t end, eHAL_pmuTriggerMode mode)
{
#ifdef __THEAD_VERSION__
    uint64_t value;

    __asm volatile ("csrw mhpmsr, %1           \n"
                    "csrw mhpmer, %2           \n"
                    "csrr %0, mhpmcr           \n"
                    : "=r" (value) : "r" (start), "r" (end) :);

    value &= ~0x3;
    if (mode == HAL_PMU_TRIGGER_MATCHED) {
        value |= 0x1;          // TME = 1
    } else {
        value |= 0x2;          // TME = 2
    }
    __asm volatile ("csrw mhpmcr, %0" : : "r" (value) :);

    return HAL_OK;
#else

    return HAL_NOSYS;
#endif
}

/**
 * @brief  Check the trigger state.
 * @retval HAL_TRUE: triggering, has been triggered, and the counter has not yet ended.
 * @retval HAL_FALSE: not triggering, has not been triggered, or the trigger has ended.
 *
 */
HAL_Check HAL_PMU_IsTriggering(void)
{
#ifdef __THEAD_VERSION__
    uint64_t value;

    __asm volatile ("csrr %0, mhpmcr          \n"
                    "srli %0, %0, 63          \n"
                    : "=r" (value) : :);

    if (value) {
        return HAL_TRUE;
    } else {
        return HAL_FALSE;
    }
#else

    return HAL_FALSE;
#endif
}

/**
 * @brief  Destory the trigger.
 * @retval HAL_OK: success.
 *
 */
HAL_Status HAL_PMU_DestoryTrigger(void)
{
#ifdef __THEAD_VERSION__
    uint64_t value, mask;

    mask = ~0x3;
    __asm volatile ("csrr %0, mhpmcr          \n"
                    "and %0, %0, %1           \n"
                    "csrw mhpmcr, %0          \n"
                    : "=r" (value) : "r" (mask) :);

    return HAL_OK;
#else

    return HAL_NOSYS;
#endif
}

/** @} */

/** @} */

/** @} */
#else

HAL_Status HAL_PMU_Init(void)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_ConfigCounter(uint32_t index, uint64_t event)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_GetCounterEvent(uint32_t index, uint64_t *event)
{
    return 0;
}

HAL_Status HAL_PMU_StartCounter(uint32_t index)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_StopCounter(uint32_t index)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_ResetCounter(uint32_t index)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_ReadCounter(uint32_t index, uint64_t *result)
{
    return 0;
}

HAL_Status HAL_PMU_StartCycleCounter(void)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_StopCycleCounter(void)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_ReadCycleCounter(uint64_t *result)
{
    return 0;
}

HAL_Status HAL_PMU_StartInstCounter(void)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_StopInstCounter(void)
{
    return HAL_OK;
}

HAL_Status HAL_PMU_ReadInstCounter(uint64_t *result)
{
    return 0;
}

HAL_Status HAL_PMU_SetCounterTrigger(uintptr_t start, uintptr_t end, eHAL_pmuTriggerMode mode)
{
    return HAL_NOSYS;
}

HAL_Check HAL_PMU_IsTriggering(void)
{
    return HAL_FALSE;
}

HAL_Status HAL_PMU_DestoryTrigger(void)
{
    return HAL_NOSYS;
}

#endif /* __riscv */

#endif /* HAL_PMU_MODULE_ENABLED */
