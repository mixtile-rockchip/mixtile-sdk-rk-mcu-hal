/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef _HAL_PMU_H_
#define _HAL_PMU_H_

#include "hal_conf.h"

#ifdef HAL_PMU_MODULE_ENABLED

#include "hal_def.h"

#if defined(__riscv)
#ifdef __THEAD_VERSION__
#define HAL_PMU_COUNTER_START 3U
#define HAL_PMU_COUNTER_END   18U
#else
#define HAL_PMU_COUNTER_START 3U
#define HAL_PMU_COUNTER_END   31U
#endif
#elif defined(__ARM_ARCH)
#define HAL_PMU_COUNTER_START 0U
#define HAL_PMU_COUNTER_END   5U
#endif

typedef enum {
    HAL_PMU_TRIGGER_MATCHED,            // counter start if pc is matched with start, stop when pc is matched end
    HAL_PMU_TRIGGER_RANGE               // counter start when pc run into the range of start and end, stop when out of the range
} eHAL_pmuTriggerMode;

HAL_Status HAL_PMU_Init(void);
HAL_Status HAL_PMU_ConfigCounter(uint32_t index, uint64_t event);
HAL_Status HAL_PMU_GetCounterEvent(uint32_t index, uint64_t *event);
HAL_Status HAL_PMU_StartCounter(uint32_t index);
HAL_Status HAL_PMU_StopCounter(uint32_t index);
HAL_Status HAL_PMU_ResetCounter(uint32_t index);
HAL_Status HAL_PMU_ReadCounter(uint32_t index, uint64_t *result);
HAL_Status HAL_PMU_StartCycleCounter(void);
HAL_Status HAL_PMU_StopCycleCounter(void);
HAL_Status HAL_PMU_ReadCycleCounter(uint64_t *result);
HAL_Status HAL_PMU_StartInstCounter(void);
HAL_Status HAL_PMU_StopInstCounter(void);
HAL_Status HAL_PMU_ReadInstCounter(uint64_t *result);
HAL_Status HAL_PMU_SetCounterTrigger(uintptr_t start, uintptr_t end, eHAL_pmuTriggerMode mode);
HAL_Check HAL_PMU_IsTriggering(void);
HAL_Status HAL_PMU_DestoryTrigger(void);

#endif

#endif
