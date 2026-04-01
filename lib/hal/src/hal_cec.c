/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_CEC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup CEC
 *  @{
 */

/** @defgroup CEC_How_To_Use How To Use
 *  @{

 The CEC driver can be used as follows:

 - Initial cec by calling HAL_CEC_Init().
 - Setting cec logical address before cec communication HAL_CEC_SetLoigcAddr().
 - Sending cec message by calling HAL_CEC_SendMsg().
 - When cec irq is triggered, HAL_CEC_IrqHandler() is called for irq handling.
 - When standby, HAL_CEC_Standy() will be called.
 - When wake up, HAL_CEC_Wake() will be called.

 @} */

/** @defgroup CEC_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

/********************* Private Structure Definition **************************/
typedef enum {
    CEC_CTRL_RETRY  = 0 << 1,
    CEC_CTRL_NORMAL = 1 << 1,
    CEC_CTRL_IMMED  = 2 << 1,
} eCEC_FrameType;

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup CEC_Exported_Functions_Group2 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief  CEC init
 * @param  pReg: CEC reg base.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_Init(struct CEC_REG *pReg)
{
    HAL_ASSERT(IS_CEC_INSTANCE(pReg));

    WRITE_REG(pReg->TXBITTIME0, 0x1432947c);
    HAL_DBG("%s TXBITTIME0:0x%lx\n", __func__, READ_REG(pReg->TXBITTIME0));

    WRITE_REG(pReg->WAKE_CTRL, 0);
    WRITE_REG(pReg->INTR_STAT, 0xff);
    WRITE_REG(pReg->INTR_EN, 0xff);
    WRITE_REG(pReg->INTR_MASK, 0);
    PMU_GRF->SOC_CON6 = PMU_GRF->SOC_CON6 | (0x10001 << PMU_GRF_SOC_CON6_HDMI_HDP_INT_CLR_SHIFT);
    PMU_GRF->SOC_CON6 = PMU_GRF->SOC_CON6 | (0x10000 << PMU_GRF_SOC_CON6_HDMI_HPD_INT_MASK_MASK);

    return HAL_OK;
}

/**
 * @brief  CEC Standby.
 * @param  pReg: CEC reg base.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_Standy(struct CEC_REG *pReg)
{
    HAL_ASSERT(IS_CEC_INSTANCE(pReg));
    HAL_DBG("%s\n", __func__);
    WRITE_REG(pReg->LOCK, 0);

    /* add wake up opcode here */
    WRITE_REG(pReg->WAKE_CTRL_C0, 0x04);
    WRITE_REG(pReg->WAKE_CTRL_C1, 0x0d);
    WRITE_REG(pReg->WAKE_CTRL_C2, 0x41);
    WRITE_REG(pReg->WAKE_CTRL_C3, 0x42);
    WRITE_REG(pReg->WAKE_CTRL_C4, 0x44);
    WRITE_REG(pReg->WAKE_CTRL_C5, 0x70);
    WRITE_REG(pReg->WAKE_CTRL_C6, 0x83);
    WRITE_REG(pReg->WAKE_CTRL_C7, 0x86);
    WRITE_REG(pReg->WAKE_CTRL, 0xff);
    WRITE_REG(pReg->INTR_EN, CEC_INTR_EN_WAKEUP_MASK);
    WRITE_REG(pReg->INTR_MASK, 0);
    WRITE_REG(pReg->CTRL, CEC_CTRL_STANDBY_MASK | CEC_CTRL_BC_NACK_MASK);

    return HAL_OK;
}

/**
 * @brief  CEC wake up.
 * @param  pReg: CEC reg base.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_Wake(struct CEC_REG *pReg)
{
    HAL_ASSERT(IS_CEC_INSTANCE(pReg));

    HAL_SYSLOG("%s WAKE_STAT:0x%lx\n", __func__, READ_REG(pReg->WAKE_STAT));
    WRITE_REG(pReg->WAKE_CTRL, 0);
    WRITE_REG(pReg->INTR_STAT, 0xff);
    WRITE_REG(pReg->LOCK, 0);
    WRITE_REG_MASK_WE(pReg->INTR_MASK, CEC_INTR_MASK_WAKEUP_MASK, CEC_INTR_MASK_WAKEUP_MASK);
    WRITE_REG_MASK_WE(pReg->CTRL, CEC_CTRL_STANDBY_MASK | CEC_CTRL_BC_NACK_MASK, 0);
    WRITE_REG(pReg->INTR_EN, 0xff);

    return HAL_OK;
}

/**
 * @brief  Set CEC logical address.
 * @param  pReg: CEC reg base.
 * @param  la: CEC logical address.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_SetLoigcAddr(struct CEC_REG *pReg, uint8_t la)
{
    uint32_t val = CEC_LADDR_CEC_ADDR_15_MASK | (1 << la);

    HAL_ASSERT(IS_CEC_INSTANCE(pReg));

    HAL_DBG("%s la:0x%lx\n", __func__, val);
    WRITE_REG(pReg->LADDR, val);

    return HAL_OK;
}

/**
 * @brief  Send CEC Message.
 * @param  pReg: CEC reg base.
 * @param  pCecMsg: CEC msg data.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_SendMsg(struct CEC_REG *pReg, struct CEC_MSG *pCecMsg)
{
    uint8_t i, ctrl;
    uint32_t val = 0;

    HAL_ASSERT(IS_CEC_INSTANCE(pReg));

    if (!pCecMsg) {
        return HAL_INVAL;
    }

    HAL_DBG("%s len:%ld\n", __func__, pCecMsg->len);

    switch (pCecMsg->signalFreeTime) {
    case CEC_SIGNAL_FREE_TIME_RETRY:
        ctrl = CEC_CTRL_RETRY;
        break;
    case CEC_SIGNAL_FREE_TIME_NEW_INITIATOR:
        ctrl = CEC_CTRL_NORMAL;
        break;
    case CEC_SIGNAL_FREE_TIME_NEXT_XFER:
        ctrl = CEC_CTRL_IMMED;
        break;
    default:
        ctrl = CEC_CTRL_NORMAL;
        break;
    }

    for (i = 0; i < pCecMsg->len; i++) {
        HAL_DBG("%s msg[%d]:0x%02x\n", __func__, i, pCecMsg->msg[i]);
        if ((i % 4) == 0) {
            val = pCecMsg->msg[i];
        } else {
            val |= (pCecMsg->msg[i] << (i % 4 * 8));
        }

        if ((i % 4) == 3 || (i == (pCecMsg->len - 1))) {
            HAL_DBG("%s %d:0x%lx\n", __func__, i / 4, val);
            if ((i / 4) == 0) {
                WRITE_REG(pReg->TX_DATA0, val);
            }
            if ((i / 4) == 1) {
                WRITE_REG(pReg->TX_DATA1, val);
            }
            if ((i / 4) == 2) {
                WRITE_REG(pReg->TX_DATA2, val);
            }
            if ((i / 4) == 3) {
                WRITE_REG(pReg->TX_DATA3, val);
            }
        }
    }

    WRITE_REG(pReg->TX_CNT, pCecMsg->len);
    WRITE_REG_MASK_WE(pReg->CTRL, CEC_CTRL_FRAME_TYP_MASK, ctrl | CEC_CTRL_SEND_MASK);

    return HAL_OK;
}

/**
 * @brief  CEC Interrupt Handler.
 * @param  pReg: CEC reg base.
 * @param  pCecMsg: CEC msg data.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_IrqHandler(struct CEC_REG *pReg, struct CEC_MSG *pCecMsg)
{
    uint32_t intrStat, val = 0;

    HAL_ASSERT(IS_CEC_INSTANCE(pReg));

    if (!pCecMsg) {
        return HAL_INVAL;
    }

    pCecMsg->txStatus = 0;
    pCecMsg->rxStatus = 0;

    intrStat = READ_REG(pReg->INTR_STAT);

    if (!intrStat) {
        return HAL_INVAL;
    }

    WRITE_REG(pReg->INTR_STAT, intrStat);

    if (intrStat & (CEC_INTR_STAT_ARB_LOST_MASK | CEC_INTR_STAT_ERROR_INITI_MASK |
                    CEC_INTR_STAT_ERROR_FLOW_MASK)) {
        HAL_DBG_ERR("CEC transmit error 0x%lx\n", intrStat);
        pCecMsg->txStatus = CEC_TRANS_STATUS_ERROR;

        return HAL_OK;
    }

    if (intrStat & CEC_INTR_STAT_NACK_MASK) {
        pCecMsg->txStatus = CEC_TRANS_STATUS_NACK;

        return HAL_OK;
    }

    if (intrStat & CEC_INTR_STAT_DONE_MASK) {
        pCecMsg->txStatus = CEC_TRANS_STATUS_DONE;

        return HAL_OK;
    }

    if (intrStat & CEC_INTR_STAT_EOM_MASK) {
        uint32_t len, i, offset;

        len = READ_REG(pReg->RX_CNT);
        pCecMsg->len = len;

        for (i = 0; i < len; i++) {
            if ((i % 4) == 0) {
                if ((i / 4) == 0) {
                    val = READ_REG(pReg->RX_DATA0);
                }
                if ((i / 4) == 1) {
                    val = READ_REG(pReg->RX_DATA1);
                }
                if ((i / 4) == 2) {
                    val = READ_REG(pReg->RX_DATA2);
                }
                if ((i / 4) == 3) {
                    val = READ_REG(pReg->RX_DATA3);
                }
            }
            offset = i % 4 * 8;
            pCecMsg->msg[i] = (val & (0xff << offset)) >> offset;
        }

        WRITE_REG(pReg->LOCK, 0);
        pCecMsg->rxStatus = 1;
    }

    return HAL_OK;
}

/**
 * @brief  CEC HPD irq mute
 * @param  mute: Whether to mute HPD irq.
 * @return HAL_Status.
 */
HAL_Status HAL_CEC_HPDIrqMute(bool mute)
{
    WRITE_REG_MASK_WE(PMU_GRF->SOC_CON6,
                      PMU_GRF_SOC_CON6_HDMI_HPD_INT_MASK_MASK | PMU_GRF_SOC_CON6_HDMI_HDP_INT_CLR_MASK,
                      (mute << PMU_GRF_SOC_CON6_HDMI_HPD_INT_MASK_SHIFT) |
                      (mute << PMU_GRF_SOC_CON6_HDMI_HDP_INT_CLR_SHIFT));

    return HAL_OK;
}

/**
 * @brief  CEC get HPD status
 * @return Whether hdmi is connect.
 */
bool HAL_CEC_GetHPDStatus(void)
{
    return READ_REG(PMU_GRF->SOC_STATUS0) & 0x800;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_CEC_MODULE_ENABLED */
