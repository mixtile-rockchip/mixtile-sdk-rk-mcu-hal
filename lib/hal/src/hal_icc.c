/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"
#include "hal_bsp.h"

#ifdef HAL_ICC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup ICC
 *  @{
 */

/** @defgroup ICC_How_To_Use How To Use
 *  @{

 The ICC driver can be used as follows:
- init master's config
   - use HAL_ICC_Init()
- suspend and resume
   - use HAL_ICC_Suspend() and HAL_ICC_Resume()
- only set a master's priority
   - use HAL_ICC_SetPrio()
- only get a master's priority
   - use HAL_ICC_GetPrio()
- only set a master's shaping (not all platform support)
   - use HAL_ICC_SetShaping()
- only get a master's shaping (not all platform support)
   - use HAL_ICC_GetShaping()
- set all config of a master
   - use HAL_ICC_SetConfig()
- get all config of a master
   - use HAL_ICC_GetConfig()

 @} */

/** @defgroup ICC_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
/* PRIORITY */
#define QOSGENERATOR_PRIORITY_OFFSET   (0x8U)
#define QOSGENERATOR_PRIORITY_P0_SHIFT (0U)
#define QOSGENERATOR_PRIORITY_P0_MASK  (0x7U << QOSGENERATOR_PRIORITY_P0_SHIFT)                              /* 0x00000007 */
#define QOSGENERATOR_PRIORITY_P1_SHIFT (8U)
#define QOSGENERATOR_PRIORITY_P1_MASK  (0x7U << QOSGENERATOR_PRIORITY_P1_SHIFT)                              /* 0x00000700 */
/* MODE */
#define QOSGENERATOR_MODE_OFFSET     (0xCU)
#define QOSGENERATOR_MODE_MODE_SHIFT (0U)
#define QOSGENERATOR_MODE_MODE_MASK  (0x3U << QOSGENERATOR_MODE_MODE_SHIFT)                                  /* 0x00000003 */
/* BANDWIDTH */
#define QOSGENERATOR_BANDWIDTH_OFFSET          (0x10U)
#define QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT (0U)
#define QOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK  (0xFFFU << QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)            /* 0x00000FFF */
/* SATURATION */
#define QOSGENERATOR_SATURATION_OFFSET           (0x14U)
#define QOSGENERATOR_SATURATION_SATURATION_SHIFT (0U)
#define QOSGENERATOR_SATURATION_SATURATION_MASK  (0x3FFU << QOSGENERATOR_SATURATION_SATURATION_SHIFT)        /* 0x000003FF */
/* EXTCONTROL */
#define QOSGENERATOR_EXTCONTROL_OFFSET            (0x18U)
#define QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT (0U)
#define QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK  (0x1U << QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)        /* 0x00000001 */

/********************* Private Structure Definition **************************/
/* QOSGENERATOR Register Structure Define */
struct QOSGENERATOR_REG {
    __I uint32_t RESERVED0000;                   /* Address Offset: 0x0000 */
    __I uint32_t RESERVED0004;                   /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                      /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                          /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                     /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                    /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                    /* Address Offset: 0x0018 */
};

/********************* Private Variable Definition ***************************/
struct HAL_ICC_CONFIG g_iccSave[ICC_ID_MAX];

/********************* Private Function Definition ***************************/

/** @} */

/********************* Public Function Definition ****************************/
/** @defgroup ICC_Exported_Functions_Group1 Suspend and Resume Functions

 This section provides functions allowing to suspend and resume the module:

 *  @{
 */

/**
 * @brief  save all interconnect setting for suspend
 * @return HAL_Status
 */
HAL_Status HAL_ICC_Suspend(void)
{
    uint32_t id;

    for (id = 0; id < ICC_ID_MAX; id++) {
        HAL_ICC_GetConfig(id, &g_iccSave[id]);
    }

    return HAL_OK;
}

/**
 * @brief  resume all interconnect setting
 * @return HAL_Status
 */
HAL_Status HAL_ICC_Resume(void)
{
    uint32_t id;

    for (id = 0; id < ICC_ID_MAX; id++) {
        HAL_ICC_SetConfig(id, &g_iccSave[id]);
    }

    return HAL_OK;
}

/** @} */

/** @defgroup ICC_Exported_Functions_Group2 State and Errors Functions

 This section provides functions allowing to get the status of the module:

 *  @{
 */

/**
 * @brief  get master's priority,mode,bandwidth,saturation,external prioriy,shaping
 * @param  id: master's interconnect id
 * @param  pCfg: output param to get result of config
 * @return HAL_Status
 */
HAL_Status HAL_ICC_GetConfig(eICC_Id id, struct HAL_ICC_CONFIG *pCfg)
{
    struct QOSGENERATOR_REG *pReg;
    void *pShaping;

    HAL_ASSERT(id < ICC_ID_MAX);
    HAL_ASSERT(pCfg != NULL);

    pReg = (struct QOSGENERATOR_REG *)g_iccDev[id].reg.pQos;
    pShaping = g_iccDev[id].reg.pShaping;

    if (pReg != NULL) {
        HAL_ASSERT(IS_VALID_QOSGENERATOR(pReg));

        pCfg->p0 = (pReg->PRIORITY & QOSGENERATOR_PRIORITY_P0_MASK) >> QOSGENERATOR_PRIORITY_P0_SHIFT;
        pCfg->p1 = (pReg->PRIORITY & QOSGENERATOR_PRIORITY_P1_MASK) >> QOSGENERATOR_PRIORITY_P1_SHIFT;
        pCfg->mode = (pReg->MODE & QOSGENERATOR_MODE_MODE_MASK) >> QOSGENERATOR_MODE_MODE_SHIFT;
        pCfg->bandwidth = (pReg->BANDWIDTH & QOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK) >> QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT;
        pCfg->saturation = (pReg->SATURATION & QOSGENERATOR_SATURATION_SATURATION_MASK) >> QOSGENERATOR_SATURATION_SATURATION_SHIFT;
        pCfg->extPrio = (pReg->EXTCONTROL & QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK) >> QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT;
    } else {
        memset(pCfg, 0, sizeof(struct HAL_ICC_CONFIG));
    }
    if (pShaping != NULL) {
        HAL_ASSERT(IS_VALID_SHAPING(pShaping));

        pCfg->shaping = READ_REG(*(uint32_t *)pShaping);
    } else {
        pCfg->shaping = 0;
    }

    return HAL_OK;
}

/**
 * @brief  only get master's priority
 * @param  id: master's interconnect id
 * @param  p0: in Fixed/Limiter mode, it's write priority;
 *             in Regulator mode, it's low priority.
 * @param  p1: in Fixed/Limiter mode, it's read priority;
 *             in Regulator mode, it's high priority.
 * @return HAL_Status
 */
HAL_Status HAL_ICC_GetPrio(eICC_Id id, uint32_t *p0, uint32_t *p1)
{
    uint32_t val = 0;
    struct QOSGENERATOR_REG *pReg;

    HAL_ASSERT(id < ICC_ID_MAX);
    HAL_ASSERT((p0 != NULL) && (p1 != NULL));

    pReg = (struct QOSGENERATOR_REG *)g_iccDev[id].reg.pQos;

    if (pReg != NULL) {
        HAL_ASSERT(IS_VALID_QOSGENERATOR(pReg));

        val = READ_REG(pReg->PRIORITY);
    }
    if (p0 != NULL) {
        *p0 = (val & QOSGENERATOR_PRIORITY_P0_MASK) >> QOSGENERATOR_PRIORITY_P0_SHIFT;
    }
    if (p1 != NULL) {
        *p1 = (val & QOSGENERATOR_PRIORITY_P1_MASK) >> QOSGENERATOR_PRIORITY_P1_SHIFT;
    }

    return HAL_OK;
}

/**
 * @brief  only get master's shaping
 * @param  id: master's interconnect id
 * @param  pSh: the shaping value to set
 * @return HAL_Status
 */
HAL_Status HAL_ICC_GetShaping(eICC_Id id, uint32_t *pSh)
{
    void *pShaping;

    HAL_ASSERT(id < ICC_ID_MAX);
    HAL_ASSERT(pSh != NULL);

    pShaping = g_iccDev[id].reg.pShaping;

    if (pShaping != NULL) {
        HAL_ASSERT(IS_VALID_SHAPING(pShaping));

        *pSh = READ_REG(*(uint32_t *)pShaping);
    } else {
        *pSh = 0;
    }

    return HAL_OK;
}

/** @} */

/** @defgroup ICC_Exported_Functions_Group4 Init and DeInit Functions

 This section provides functions allowing to init and deinit the module:

 *  @{
 */

/**
 * @brief  init master's config in icc_inits
 * @param  icc_inits: inits settings of need master
 * @return HAL_Status
 */
HAL_Status HAL_ICC_Init(struct HAL_ICC_INIT *icc_inits)
{
    struct HAL_ICC_INIT *inits = icc_inits;
    struct HAL_ICC_CONFIG cfg;

    while (inits->id != ICC_ID_MAX) {
        HAL_ASSERT(inits->id < ICC_ID_MAX);

        HAL_ICC_GetConfig(inits->id, &cfg);
        if (inits->valid.p0 == 1) {
            cfg.p0 = inits->init.p0;
        }
        if (inits->valid.p1 == 1) {
            cfg.p1 = inits->init.p1;
        }
        if (inits->valid.mode == 1) {
            cfg.mode = inits->init.mode;
        }
        if (inits->valid.bandwidth == 1) {
            cfg.bandwidth = inits->init.bandwidth;
        }
        if (inits->valid.saturation == 1) {
            cfg.saturation = inits->init.saturation;
        }
        if (inits->valid.extPrio == 1) {
            cfg.extPrio = inits->init.extPrio;
        }
        if (inits->valid.shaping == 1) {
            cfg.shaping = inits->init.shaping;
        }
        HAL_ICC_SetConfig(inits->id, &cfg);
        inits++;
    }

    return HAL_OK;
}

/** @} */

/** @defgroup ICC_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief  set master's priority,mode,bandwidth,saturation,external prioriy,shaping
 * @param  id: master's interconnect id
 * @param  pCfg: input param include config to set
 * @return HAL_Status
 * @attention all setting in the pCfg will be set to regiser, if only modify some setting
 *            need HAL_ICC_GetConfig(), then modify the config, and call this function
 */
HAL_Status HAL_ICC_SetConfig(eICC_Id id, struct HAL_ICC_CONFIG *pCfg)
{
    struct QOSGENERATOR_REG *pReg;
    void *pShaping;

    HAL_ASSERT(id < ICC_ID_MAX);
    HAL_ASSERT(pCfg != NULL);
    HAL_ASSERT(pCfg->p0 < ICC_PRIO_MAX);
    HAL_ASSERT(pCfg->p1 < ICC_PRIO_MAX);
    HAL_ASSERT(pCfg->mode < ICC_MODE_MAX);

    pReg = (struct QOSGENERATOR_REG *)g_iccDev[id].reg.pQos;
    pShaping = g_iccDev[id].reg.pShaping;

    if (pReg != NULL) {
        HAL_ASSERT(IS_VALID_QOSGENERATOR(pReg));

        MODIFY_REG(pReg->PRIORITY, QOSGENERATOR_PRIORITY_P0_MASK | QOSGENERATOR_PRIORITY_P1_MASK,
                   (pCfg->p0 << QOSGENERATOR_PRIORITY_P0_SHIFT) |
                   (pCfg->p1 << QOSGENERATOR_PRIORITY_P1_SHIFT));
        MODIFY_REG(pReg->MODE, QOSGENERATOR_MODE_MODE_MASK, pCfg->mode << QOSGENERATOR_MODE_MODE_SHIFT);
        MODIFY_REG(pReg->BANDWIDTH, QOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK, pCfg->bandwidth << QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT);
        MODIFY_REG(pReg->SATURATION, QOSGENERATOR_SATURATION_SATURATION_MASK, pCfg->saturation << QOSGENERATOR_SATURATION_SATURATION_SHIFT);
        MODIFY_REG(pReg->EXTCONTROL, QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK, pCfg->extPrio << QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT);
    }
    if (pShaping != NULL) {
        HAL_ASSERT(IS_VALID_SHAPING(pShaping));

        WRITE_REG(*(uint32_t *)pShaping, pCfg->shaping);
    }

    return HAL_OK;
}

/**
 * @brief  only set master's priority
 * @param  id: master's interconnect id
 * @param  p0: in Fixed/Limiter mode, it's write priority;
 *             in Regulator mode, it's low priority.
 * @param  p1: in Fixed/Limiter mode, it's read priority;
 *             in Regulator mode, it's high priority.
 * @return HAL_Status
 */
HAL_Status HAL_ICC_SetPrio(eICC_Id id, uint32_t p0, uint32_t p1)
{
    struct QOSGENERATOR_REG *pReg;

    HAL_ASSERT(id < ICC_ID_MAX);
    HAL_ASSERT(p0 < ICC_PRIO_MAX);
    HAL_ASSERT(p1 < ICC_PRIO_MAX);

    pReg = (struct QOSGENERATOR_REG *)g_iccDev[id].reg.pQos;

    if (pReg != NULL) {
        HAL_ASSERT(IS_VALID_QOSGENERATOR(pReg));

        MODIFY_REG(pReg->PRIORITY, QOSGENERATOR_PRIORITY_P0_MASK | QOSGENERATOR_PRIORITY_P1_MASK,
                   (p0 << QOSGENERATOR_PRIORITY_P0_SHIFT) |
                   (p1 << QOSGENERATOR_PRIORITY_P1_SHIFT));
    }

    return HAL_OK;
}

/**
 * @brief  only set master's shaping
 * @param  id: master's interconnect id
 * @param  shaping: the shaping value to set
 * @return HAL_Status
 */
HAL_Status HAL_ICC_SetShaping(eICC_Id id, uint32_t shaping)
{
    void *pShaping;

    HAL_ASSERT(id < ICC_ID_MAX);

    pShaping = g_iccDev[id].reg.pShaping;

    if (pShaping != NULL) {
        HAL_ASSERT(IS_VALID_SHAPING(pShaping));

        WRITE_REG(*(uint32_t *)pShaping, shaping);
    }

    return HAL_OK;
}

/**
 * @brief  get Id from master's name
 * @param  name: master's name
 * @return eICC_Id, if name not match, return ICC_ID_MAX
 */
eICC_Id HAL_ICC_NameToId(char *name)
{
    uint32_t id = ICC_ID_MAX;

    HAL_ASSERT(name != NULL);

    for (id = 0; id < ICC_ID_MAX; id++) {
        if (0 == strcmp(g_iccDev[id].name, name)) {
            break;
        }
    }

    return id;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_ICC_MODULE_ENABLED */
