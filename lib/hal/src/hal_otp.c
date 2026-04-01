/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_OTP_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup OTP
 *  @{
 */

/** @defgroup OTP_How_To_Use How To Use
 *  @{

 The OTP driver can be used as follows:

 - invoke otp functions to read data form otp.

 @} */

/** @defgroup OTP_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/
/** @defgroup OTP_Exported_Functions_Group3 IO Functions
 *  @{
 */

static HAL_Status HAL_OTP_EccEnable(struct OTPC_REG *reg, bool isEnable)
{
    HAL_Status ret = HAL_OK;
    uint32_t start, timeoutMs = 10;
    volatile uint32_t *cmd_base = &(reg->SBPI_CMD_BASE);

    /* device id */
    WRITE_REG_MASK_WE(reg->SBPI_CTRL, OTPC_SBPI_CTRL_SBPI_DEVICE_ID_MASK,
                      0x02 << OTPC_SBPI_CTRL_SBPI_DEVICE_ID_SHIFT);
    /* sbpi valid number */
    WRITE_REG_MASK_WE(reg->SBPI_CMD_VALID_PRELOAD,
                      OTPC_SBPI_CMD_VALID_PRELOAD_OTPC_SBPI_CMD_VALID_PRELOAD_MASK,
                      0x01 << OTPC_SBPI_CMD_VALID_PRELOAD_OTPC_SBPI_CMD_VALID_PRELOAD_SHIFT);
    /* sbpi cmd */
    WRITE_REG(*cmd_base, 0xfa);
    if (isEnable) {
        WRITE_REG(*(cmd_base + 1), 0x00);
    } else {
        WRITE_REG(*(cmd_base + 1), 0x09);
    }
    /* sbpi enable */
    WRITE_REG_MASK_WE(reg->SBPI_CTRL, OTPC_SBPI_CTRL_SBPI_ENABLE_MASK,
                      0x01 << OTPC_SBPI_CTRL_SBPI_ENABLE_SHIFT);

    start = HAL_GetTick();
    while (!(READ_REG(reg->INT_STATUS) &
             (0x1 << OTPC_INT_STATUS_SBPI_DONE_INT_STATUS_SHIFT))) {
        if ((HAL_GetTick() - start) > timeoutMs) {
            HAL_DBG_ERR("timeout during read sbpi done st\n");
            ret = HAL_TIMEOUT;
            break;
        }
    }

    WRITE_REG(reg->INT_STATUS, 0x1 << OTPC_INT_STATUS_SBPI_DONE_INT_STATUS_SHIFT);

    return ret;
}

/*
 * @brief  read data from otp.
 * @param  reg: otp base address.
 * @param  addr: data addr in otp.
 * @param  value: output data from otp.
 * @param  isEnable: is ecc required to be enabled.
 * @return HAL_Status.
 */
static HAL_Status HAL_OTP_ReadEcc(struct OTPC_REG *reg, uint32_t addr, uint32_t *value, bool isEnable)
{
    HAL_Status ret = HAL_OK;
    uint32_t start, timeoutMs = 10;
    uint32_t qp;

#ifdef OTPC_LOCK_CTRL_LOCK_CTRL_SHIFT
    WRITE_REG_MASK_WE(reg->LOCK_CTRL, OTPC_LOCK_CTRL_LOCK_CTRL_MASK,
                      0x1 << OTPC_LOCK_CTRL_LOCK_CTRL_SHIFT);
#endif

    WRITE_REG_MASK_WE(reg->USER_CTRL, OTPC_USER_CTRL_USER_DCTRL_MASK, 0);
    if (HAL_OTP_EccEnable(reg, isEnable)) {
        HAL_DBG_ERR("failed to enable or disable ecc\n");
        ret = HAL_ERROR;
        goto out;
    }

    WRITE_REG_MASK_WE(reg->USER_CTRL, OTPC_USER_CTRL_USER_DCTRL_MASK,
                      0x1 << OTPC_USER_CTRL_USER_DCTRL_SHIFT);
    HAL_CPUDelayUs(5);
    WRITE_REG_MASK_WE(reg->USER_ADDR, OTPC_USER_ADDR_OTPC_USER_ADDR_MASK,
                      addr << OTPC_USER_ADDR_OTPC_USER_ADDR_SHIFT);
    WRITE_REG_MASK_WE(reg->USER_ENABLE, OTPC_USER_ENABLE_OTPC_USER_ENABLE_MASK,
                      0x1 << OTPC_USER_ENABLE_OTPC_USER_ENABLE_SHIFT);

    start = HAL_GetTick();
    while (!(READ_REG(reg->INT_STATUS) &
             (0x1 << OTPC_INT_STATUS_USER_DONE_INT_STATUS_SHIFT))) {
        if ((HAL_GetTick() - start) > timeoutMs) {
            HAL_DBG_ERR("timeout during read user done st\n");
            ret = HAL_TIMEOUT;
            goto out;
        }
    }
    WRITE_REG(reg->INT_STATUS, 0x1 << OTPC_INT_STATUS_USER_DONE_INT_STATUS_SHIFT);

    if (isEnable) {
        qp = READ_REG(reg->USER_QP);
        if (((qp & 0xc0) == 0xc0) || (qp & 0x20)) {
            HAL_DBG_ERR("ecc check error\n");
            ret = HAL_ERROR;
            goto out;
        }
    }

    *value = READ_REG(reg->USER_Q);

out:
    WRITE_REG_MASK_WE(reg->USER_CTRL, OTPC_USER_CTRL_USER_DCTRL_MASK, 0);

#ifdef OTPC_LOCK_CTRL_LOCK_CTRL_SHIFT
    WRITE_REG_MASK_WE(reg->LOCK_CTRL, OTPC_LOCK_CTRL_LOCK_CTRL_MASK, 0);
#endif

    return ret;
}

/**
 * @brief  read data from otp with ecc.
 * @param  reg: otp base address.
 * @param  addr: data addr in otp.
 * @param  value: output data from otp.
 * @return HAL_Status.
 */
HAL_Status HAL_OTP_Read(struct OTPC_REG *reg, uint32_t addr, uint32_t *value)
{
    return HAL_OTP_ReadEcc(reg, addr, value, true);
}

/**
 * @brief  read data from otp wihtout ecc.
 * @param  reg: otp base address.
 * @param  addr: data addr in otp.
 * @param  value: output data from otp.
 * @return HAL_Status.
 */
HAL_Status HAL_OTP_ReadNoEcc(struct OTPC_REG *reg, uint32_t addr, uint32_t *value)
{
    return HAL_OTP_ReadEcc(reg, addr, value, false);
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_OTP_MODULE_ENABLED */
