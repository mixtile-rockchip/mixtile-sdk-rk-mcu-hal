/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_ICC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup ICC
 *  @{
 */

#ifndef _HAL_ICC_H_
#define _HAL_ICC_H_

#include "hal_def.h"

/***************************** MACRO Definition ******************************/

/** @defgroup ICC_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/
/**
 * @brief  work mode definition
 */
typedef enum {
    ICC_FIXED     = 0,
    ICC_LIMITER   = 1,
    ICC_BYPASS    = 2,
    ICC_REGULATOR = 3,
    ICC_MODE_MAX,
} eICC_Mode;

/**
 * @brief interconnect related registers
 */
struct HAL_ICC_REG {
    void *pQos;
    void *pShaping;
};

/**
 * @brief master's interconnect device
 */
struct HAL_ICC_DEV {
    char *name;
    eICC_Id id;
    struct HAL_ICC_REG reg;
    /** default p0/p1 used for icc_test() */
    uint32_t defP0;
    uint32_t defP1;
};

/**
 * @brief the config can set to a master's interconnect
 *        in Fixed/Limiter mode, p0 is write priority; p1 is read priority;
 *        in Regulator mode, p0 is low priority; p1 is high priority;
 */
struct HAL_ICC_CONFIG {
    uint32_t p0;
    uint32_t p1;
    eICC_Mode mode;
    uint32_t bandwidth;
    uint32_t saturation;
    uint32_t extPrio;
    uint32_t shaping;
};

/**
 * @brief master's interconnect seting
 */
struct HAL_ICC_INIT {
    eICC_Id id;
    struct HAL_ICC_CONFIG init;
    struct HAL_ICC_CONFIG valid;
};

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup ICC_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_ICC_Init(struct HAL_ICC_INIT *icc_inits);
HAL_Status HAL_ICC_Suspend(void);
HAL_Status HAL_ICC_Resume(void);
HAL_Status HAL_ICC_GetConfig(eICC_Id id, struct HAL_ICC_CONFIG *pCfg);
HAL_Status HAL_ICC_SetConfig(eICC_Id id, struct HAL_ICC_CONFIG *pCfg);
HAL_Status HAL_ICC_GetPrio(eICC_Id id, uint32_t *p0, uint32_t *p1);
HAL_Status HAL_ICC_SetPrio(eICC_Id id, uint32_t p0, uint32_t p1);
HAL_Status HAL_ICC_GetShaping(eICC_Id id, uint32_t *pSh);
HAL_Status HAL_ICC_SetShaping(eICC_Id id, uint32_t shaping);
eICC_Id HAL_ICC_NameToId(char *name);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_ICC_MODULE_ENABLED */
