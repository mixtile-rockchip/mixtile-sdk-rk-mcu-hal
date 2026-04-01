/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_FLEXBUS_MODULE_ENABLED) && defined(HAL_FLEXBUS_I2C_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup FLEXBUS_I2C
 *  @{
 */

/** @defgroup FLEXBUS_I2C_How_To_Use How To Use
 *  @{

 The FLEXBUS I2C driver can be used as follows:

 - Invoke HAL_FLEXBUS_I2C_Init() to initialize master or slave mode.

 - Invoke HAL_FLEXBUS_I2C_ConfigureMode() to set device address and register address.

 - Invoke HAL_FLEXBUS_I2C_Setup() to set dma buffer address and R/W mode.

 - Invoke HAL_FLEXBUS_I2C_Transfer() to enable transmission.

 - Invoke HAL_FLEXBUS_I2C_ForceStop() to stop transmission.

 - Invoke HAL_FLEXBUS_I2C_SetSlaveAddr() to set slave addr.

 - Invoke HAL_FLEXBUS_I2C_SetSlaveBuf() to set slave dma buffer.

 - Invoke HAL_FLEXBUS_I2C_SetSlaveRxCb() to set slave rx callback.

 - Invoke HAL_FLEXBUS_I2C_SetSlaveTxCb() to set slave tx callback.

 - Invoke HAL_FLEXBUS_I2C_EnableSlave() to enable slave transmission.

 - Invoke HAL_FLEXBUS_I2C_DisableSlave() to disable slave transmission.

 - Invoke HAL_FLEXBUS_I2C_DeInit() to deinitialize the FLEXBUS I2C.

 - Invoke HAL_FLEXBUS_I2C_IrqHandler() to handle FLEXBUS I2C interrupt.

 @} */

/** @defgroup FLEXBUS_I2C_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define FLEXBUS_I2C_COM_MST_MODE_SLAVE         (0x0 << FLEXBUS_LS_CH_COM_MST_MODE_SHIFT)
#define FLEXBUS_I2C_COM_MST_MODE_MASTER        (0x1 << FLEXBUS_LS_CH_COM_MST_MODE_SHIFT)
#define FLEXBUS_I2C_COM_TRX_SHARE_INDEPENDENCE (0x0 << FLEXBUS_LS_CH_COM_TRX_SHARE_SHIFT)
#define FLEXBUS_I2C_COM_TRX_SHARE_TOGETHER     (0x1 << FLEXBUS_LS_CH_COM_TRX_SHARE_SHIFT)
#define FLEXBUS_I2C_COM_MONITOR_DISABLE        (0x0 << FLEXBUS_LS_CH_COM_MONITOR_SHIFT)
#define FLEXBUS_I2C_COM_MONITOR_ENABLE         (0x1 << FLEXBUS_LS_CH_COM_MONITOR_SHIFT)
#define FLEXBUS_I2C_COM_FLT_EN_DISABLE         (0x0 << FLEXBUS_LS_CH_COM_FLT_EN_SHIFT)
#define FLEXBUS_I2C_COM_FLT_EN_ENABLE          (0x1 << FLEXBUS_LS_CH_COM_FLT_EN_SHIFT)

#define FLEXBUS_I2C_S0_CFG_POL_UNCHANGED    (0x0 << FLEXBUS_LS_CH_S0_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S0_CFG_POL_REVERSE      (0x1 << FLEXBUS_LS_CH_S0_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S0_CFG_DIRCT_INPUT      (0x0 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2C_S0_CFG_DIRCT_OPEN_DRAIN (0x1 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2C_S0_CFG_DIRCT_OUTPUT     (0x3 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)

#define FLEXBUS_I2C_S1_CFG_POL_UNCHANGED    (0x0 << FLEXBUS_LS_CH_S1_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S1_CFG_POL_REVERSE      (0x1 << FLEXBUS_LS_CH_S1_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S1_CFG_DIRCT_INPUT      (0x0 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2C_S1_CFG_DIRCT_OPEN_DRAIN (0x1 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2C_S1_CFG_DIRCT_OUTPUT     (0x3 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)

#define FLEXBUS_I2C_SCLK_BAUD_CFG_DIV_L(x) ((x) << FLEXBUS_LS_CH_SCLK_BAUD_CFG_DIV_L_SHIFT)
#define FLEXBUS_I2C_SCLK_BAUD_CFG_DIV_H(x) ((x) << FLEXBUS_LS_CH_SCLK_BAUD_CFG_DIV_H_SHIFT)

#define FLEXBUS_I2C_S0_SCLK_CFG_POL_PHASE_180 (0x0 << FLEXBUS_LS_CH_S0_SCLK_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S0_SCLK_CFG_POL_PHASE_0   (0x1 << FLEXBUS_LS_CH_S0_SCLK_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S0_SCLK_CFG_HOLD_CHK_DIS  (0x0 << FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_HOLD_CHK_SHIFT)
#define FLEXBUS_I2C_S0_SCLK_CFG_HOLD_CHK_EN   (0x1 << FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_HOLD_CHK_SHIFT)
#define FLEXBUS_I2C_S0_SCLK_CFG_STOP_BAUD(x)  ((x) << FLEXBUS_LS_CH_S0_SCLK_CFG_STOP_BAUD_SHIFT)

#define FLEXBUS_I2C_TIM0_CTRL_TX_EN            (0x0 << FLEXBUS_LS_CH_TIM0_CTRL_SHIFT)
#define FLEXBUS_I2C_TIM0_CTRL_RX_TIMER_STOP    (0x6 << FLEXBUS_LS_CH_TIM0_CTRL_SHIFT)
#define FLEXBUS_I2C_TIM0_START_EN_DISABLE      (0x0 << FLEXBUS_LS_CH_TIM0_START_EN_SHIFT)
#define FLEXBUS_I2C_TIM0_START_EN_ENABLE       (0x1 << FLEXBUS_LS_CH_TIM0_START_EN_SHIFT)
#define FLEXBUS_I2C_TIM0_START_SEL_SHIFT_CLOCK (0x0 << FLEXBUS_LS_CH_TIM0_START_SEL_SHIFT)
#define FLEXBUS_I2C_TIM0_START_SEL_START_LVL   (0x1 << FLEXBUS_LS_CH_TIM0_START_SEL_SHIFT)
#define FLEXBUS_I2C_TIM0_START_LVL(x)          ((x) << FLEXBUS_LS_CH_TIM0_START_LVL_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_EN_DISABLE       (0x0 << FLEXBUS_LS_CH_TIM0_STOP_EN_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_EN_ENABLE        (0x1 << FLEXBUS_LS_CH_TIM0_STOP_EN_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_SEL_SHIFT_CLOCK  (0x0 << FLEXBUS_LS_CH_TIM0_STOP_SEL_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_SEL_STOP_LVL     (0x1 << FLEXBUS_LS_CH_TIM0_STOP_SEL_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_LVL(x)           ((x) << FLEXBUS_LS_CH_TIM0_STOP_LVL_SHIFT)
#define FLEXBUS_I2C_TIM0_STOP_LEN(x)           ((x) << FLEXBUS_LS_CH_TIM0_STOP_LEN_SHIFT)

#define FLEXBUS_I2C_TIM1_CTRL_RX_EN               (0x0 << FLEXBUS_LS_CH_TIM1_CTRL_SHIFT)
#define FLEXBUS_I2C_TIM1_CTRL_ID_FINISH           (0x4 << FLEXBUS_LS_CH_TIM1_CTRL_SHIFT)
#define FLEXBUS_I2C_TIM1_CTRL_SIG1_FALL_SIG0_HIGH (0x7 << FLEXBUS_LS_CH_TIM1_CTRL_SHIFT)

#define FLEXBUS_I2C_SHF_LEN_TX_LEN(x) ((x) << FLEXBUS_LS_CH_SHF_LEN_TX_LEN_SHIFT)
#define FLEXBUS_I2C_SHF_LEN_RX_LEN(x) ((x) << FLEXBUS_LS_CH_SHF_LEN_RX_LEN_SHIFT)

#define FLEXBUS_I2C_SHF_FRAME_SDW(x) (((x) - 1) << FLEXBUS_LS_CH_SHF_FRAME_SDW_SHIFT)
#define FLEXBUS_I2C_SHF_FRAME_VDW(x) (((x) - 1) << FLEXBUS_LS_CH_SHF_FRAME_VDW_SHIFT)

#define FLEXBUS_I2C_S1_SHF0_CFG_CONT_SINGLE        (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_CONT_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_CONT_CONTINUE      (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_CONT_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_MSB                (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_LSB_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_LSB                (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_LSB_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_ACK_EN_DISABLE     (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_ACK_EN_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_ACK_EN_ENABLE      (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_ACK_EN_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_IG_NACK_DIS        (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_IG_NACK_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_IG_NACK_EN         (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_IG_NACK_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_CTL_PHASE(x)       (((x) / 45) << FLEXBUS_LS_CH_S1_SHF0_CFG_CTL_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_POL_INVERT_DIS     (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_POL_INVERT_EN      (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_POL_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_START_BIT(x)       ((x) << FLEXBUS_LS_CH_S1_SHF0_CFG_START_BIT_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_STOP_SEL_LAST_DATA (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_STOP_SEL_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_STOP_SEL_STOP_BIT  (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_STOP_SEL_SHIFT)
#define FLEXBUS_I2C_S1_SHF0_CFG_STOP_BIT(x)        ((x) << FLEXBUS_LS_CH_S1_SHF0_CFG_STOP_BIT_SHIFT)

#define FLEXBUS_I2C_S3_SHF1_CFG_CONT_SINGLE        (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_CONT_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_CONT_CONTINUE      (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_CONT_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_MSB                (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_LSB_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_LSB                (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_LSB_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_ACK_EN_DISABLE     (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_ACK_EN_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_ACK_EN_ENABLE      (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_ACK_EN_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_CTL_PHASE(x)       (((x) / 45) << FLEXBUS_LS_CH_S3_SHF1_CFG_CTL_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_START_MSK_EN       (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_START_MSK_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_START_MSK_DIS      (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_START_MSK_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_STOP_MSK_EN        (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_STOP_MSK_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_STOP_MSK_DIS       (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_STOP_MSK_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_SDA_UPD(x)         ((x) << FLEXBUS_LS_CH_S3_SHF1_CFG_SDA_UPD_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_FIXED  (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_OFFSET (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_UPDATE (0x2 << FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_LAST_BYTE_NACK     (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_LAST_BYTE_ACK_SHIFT)
#define FLEXBUS_I2C_S3_SHF1_CFG_LAST_BYTE_ACK      (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_LAST_BYTE_ACK_SHIFT)

#define FLEXBUS_I2C_SCL_HOLD_TH_SCL_HOLD(x) ((x) << FLEXBUS_LS_CH_SCL_HOLD_TH_SCL_HOLD_SHIFT)

#define FLEXBUS_I2C_ID_LEN(x)   ((x) << FLEXBUS_LS_CH_I2C_LEN_ID_LEN_SHIFT)
#define FLEXBUS_I2C_ADDR_LEN(x) ((x) << FLEXBUS_LS_CH_I2C_LEN_ADDR_LEN_SHIFT)

#define FLEXBUS_I2C_TXFIFO_DMA_MODE_CPU (0x0 << FLEXBUS_LS_CH_DMA_MODE_DMA_WR_SHIFT)
#define FLEXBUS_I2C_TXFIFO_DMA_MODE_DMA (0x1 << FLEXBUS_LS_CH_DMA_MODE_DMA_WR_SHIFT)
#define FLEXBUS_I2C_RXFIFO_DMA_MODE_CPU (0x0 << FLEXBUS_LS_CH_DMA_MODE_DMA_RD_SHIFT)
#define FLEXBUS_I2C_RXFIFO_DMA_MODE_DMA (0x1 << FLEXBUS_LS_CH_DMA_MODE_DMA_RD_SHIFT)

#define FLEXBUS_I2C_WATLINE_TXFIFO_WAT(x) ((((x) / 4) - 1) << FLEXBUS_LS_CH_WATLINE_TXFIFO_WAT_SHIFT)
#define FLEXBUS_I2C_WATLINE_RXFIFO_WAT(x) (((x) / 4) << FLEXBUS_LS_CH_WATLINE_RXFIFO_WAT_SHIFT)

/********************* Private Function Definition ***************************/

/**
 * @brief  Set the FLEXBUS I2C rmio.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  pI2CDev: FLEXBUS I2C device handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_SetRmio(struct FLEXBUS_I2C_HANDLE *pI2C, const struct HAL_FLEXBUS_I2C_DEV *pI2CDev)
{
    if (pI2CDev->lsCh == 0) {
        if (HAL_FLEXBUS_SetRmio(pI2C->fb, pI2CDev->sig0RmioSel, 1)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig0 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2C->fb, pI2CDev->sig1RmioSel, 2)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig1 failed\n");

            return HAL_INVAL;
        }
    } else if (pI2CDev->lsCh == 1) {
        if (HAL_FLEXBUS_SetRmio(pI2C->fb, pI2CDev->sig0RmioSel, 5)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig0 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2C->fb, pI2CDev->sig1RmioSel, 6)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig1 failed\n");

            return HAL_INVAL;
        }
    } else {
        HAL_DBG_ERR("FLEXBUS I2C channel is invalid\n");

        return HAL_INVAL;
    }

    return HAL_OK;
}

/**
 * @brief  Init FLEXBUS I2C master/slave mode common part.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_CommonInit(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;

    /* enable interrupt */
    WRITE_REG(pLsReg->INTEN,
              FLEXBUS_LS_CH_INTEN_TX_DONE_INTEN_MASK | FLEXBUS_LS_CH_INTEN_TX_ERR_INTEN_MASK |
              FLEXBUS_LS_CH_INTEN_SLV_ADDREXT_INTEN_MASK | FLEXBUS_LS_CH_INTEN_SLV_RIDEXT_INTEN_MASK |
              FLEXBUS_LS_CH_INTEN_RX_DONE_INTEN_MASK | FLEXBUS_LS_CH_INTEN_RX_ERR_INTEN_MASK |
              FLEXBUS_LS_CH_INTEN_TXFIFO_WAT_INTEN_MASK | FLEXBUS_LS_CH_INTEN_RXFIFO_WAT_INTEN_MASK);
    WRITE_REG(pLsReg->IMR,
              FLEXBUS_LS_CH_IMR_TX_DONE_MSK_MASK | FLEXBUS_LS_CH_IMR_TX_ERR_MSK_MASK |
              FLEXBUS_LS_CH_IMR_SLV_ADDREXT_MSK_MASK | FLEXBUS_LS_CH_IMR_SLV_RIDEXT_MSK_MASK |
              FLEXBUS_LS_CH_IMR_RX_DONE_MSK_MASK | FLEXBUS_LS_CH_IMR_RX_ERR_MSK_MASK |
              FLEXBUS_LS_CH_IMR_TXFIFO_WAT_MSK_MASK | FLEXBUS_LS_CH_IMR_RXFIFO_WAT_MSK_MASK);

    /* dma mode and water line */
    if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
        WRITE_REG(pLsReg->DMA_MODE, FLEXBUS_I2C_TXFIFO_DMA_MODE_DMA | FLEXBUS_I2C_RXFIFO_DMA_MODE_DMA);
    } else {
        WRITE_REG(pLsReg->DMA_MODE, FLEXBUS_I2C_TXFIFO_DMA_MODE_CPU | FLEXBUS_I2C_RXFIFO_DMA_MODE_CPU);
    }

    WRITE_REG(pLsReg->WATLINE, FLEXBUS_I2C_WATLINE_TXFIFO_WAT(8) | FLEXBUS_I2C_WATLINE_RXFIFO_WAT(8));
    pI2C->waterLine = 8;

    /* singal 0 and signal 1 configure */
    WRITE_REG(pLsReg->S0_CFG, FLEXBUS_I2C_S0_CFG_POL_UNCHANGED | FLEXBUS_I2C_S0_CFG_DIRCT_OPEN_DRAIN);
    WRITE_REG(pLsReg->S1_CFG, FLEXBUS_I2C_S1_CFG_POL_UNCHANGED | FLEXBUS_I2C_S1_CFG_DIRCT_OPEN_DRAIN);

    return HAL_OK;
}

/**
 * @brief  Init FLEXBUS I2C master mode part.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  i2cSpeed: FLEXBUS I2C speed.
 * @param  sclkRate: FLEXBUS I2C sclk rate.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_MasterInit(struct FLEXBUS_I2C_HANDLE *pI2C, uint32_t i2cSpeed, uint32_t sclkRate)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    uint32_t divSclk;

    /* master mode */
    MODIFY_REG(pLsReg->COM,
               FLEXBUS_LS_CH_COM_MST_MODE_MASK | FLEXBUS_LS_CH_COM_FLT_EN_MASK,
               FLEXBUS_I2C_COM_MST_MODE_MASTER | FLEXBUS_I2C_COM_FLT_EN_ENABLE);
    /* bourate */
    divSclk = HAL_DivRoundClosest(sclkRate, i2cSpeed);
    WRITE_REG(pLsReg->SCLK_BAUD_CFG,
              FLEXBUS_I2C_SCLK_BAUD_CFG_DIV_L(divSclk / 2) | FLEXBUS_I2C_SCLK_BAUD_CFG_DIV_H(divSclk / 2));
    WRITE_REG(pLsReg->S0_SCLK_CFG,
              FLEXBUS_I2C_S0_SCLK_CFG_POL_PHASE_0 | FLEXBUS_I2C_S0_SCLK_CFG_HOLD_CHK_EN |
              FLEXBUS_I2C_S0_SCLK_CFG_STOP_BAUD(divSclk));
    /* frame valid data width */
    WRITE_REG(pLsReg->SHF_FRAME, FLEXBUS_I2C_SHF_FRAME_VDW(8));
    /* tx timer configure */
    WRITE_REG(pLsReg->TIM0,
              FLEXBUS_I2C_TIM0_CTRL_TX_EN | FLEXBUS_I2C_TIM0_START_EN_ENABLE |
              FLEXBUS_I2C_TIM0_START_SEL_START_LVL | FLEXBUS_I2C_TIM0_START_LVL(0) |
              FLEXBUS_I2C_TIM0_STOP_EN_ENABLE | FLEXBUS_I2C_TIM0_STOP_SEL_SHIFT_CLOCK |
              FLEXBUS_I2C_TIM0_STOP_LEN(1));
    /* S1_SHF0_CFG */
    WRITE_REG(pLsReg->S1_SHF0_CFG,
              FLEXBUS_I2C_S1_SHF0_CFG_CONT_SINGLE | FLEXBUS_I2C_S1_SHF0_CFG_MSB |
              FLEXBUS_I2C_S1_SHF0_CFG_ACK_EN_ENABLE | FLEXBUS_I2C_S1_SHF0_CFG_IG_NACK_DIS |
              FLEXBUS_I2C_S1_SHF0_CFG_CTL_PHASE(45) | FLEXBUS_I2C_S1_SHF0_CFG_POL_INVERT_EN |
              FLEXBUS_I2C_S1_SHF0_CFG_START_BIT(0) | FLEXBUS_I2C_S1_SHF0_CFG_STOP_SEL_STOP_BIT |
              FLEXBUS_I2C_S1_SHF0_CFG_STOP_BIT(0));
    /* S3_SHF1_CFG */
    WRITE_REG(pLsReg->S3_SHF1_CFG,
              FLEXBUS_I2C_S3_SHF1_CFG_CONT_SINGLE | FLEXBUS_I2C_S3_SHF1_CFG_MSB |
              FLEXBUS_I2C_S3_SHF1_CFG_ACK_EN_ENABLE | FLEXBUS_I2C_S3_SHF1_CFG_CTL_PHASE(270) |
              FLEXBUS_I2C_S3_SHF1_CFG_START_MSK_EN | FLEXBUS_I2C_S3_SHF1_CFG_STOP_MSK_EN |
              FLEXBUS_I2C_S3_SHF1_CFG_SDA_UPD(1) | FLEXBUS_I2C_S3_SHF1_CFG_LAST_BYTE_NACK);
    /* scl extension threshold */
    WRITE_REG(pLsReg->SCL_HOLD_TH, FLEXBUS_I2C_SCL_HOLD_TH_SCL_HOLD(6));

    return HAL_OK;
}

/**
 * @brief  Init FLEXBUS I2C slave mode part.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_SlaveInit(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;

    /* slave mode */
    WRITE_REG(pLsReg->COM,
              FLEXBUS_I2C_COM_MST_MODE_SLAVE | FLEXBUS_I2C_COM_TRX_SHARE_TOGETHER |
              FLEXBUS_I2C_COM_MONITOR_ENABLE | FLEXBUS_I2C_COM_FLT_EN_ENABLE);
    /* frame valid data width */
    WRITE_REG(pLsReg->SHF_FRAME, FLEXBUS_I2C_SHF_FRAME_VDW(8));
    WRITE_REG(pLsReg->SHF_LEN,
              FLEXBUS_I2C_SHF_LEN_TX_LEN(0xffff) | FLEXBUS_I2C_SHF_LEN_RX_LEN(0xffff));
    /* tx timer configure */
    WRITE_REG(pLsReg->TIM0, FLEXBUS_I2C_TIM0_CTRL_RX_TIMER_STOP);
    /* rx timer configure */
    WRITE_REG(pLsReg->TIM1, FLEXBUS_I2C_TIM1_CTRL_SIG1_FALL_SIG0_HIGH);
    /* S1_SHF0_CFG */
    WRITE_REG(pLsReg->S1_SHF0_CFG,
              FLEXBUS_I2C_S1_SHF0_CFG_CONT_CONTINUE | FLEXBUS_I2C_S1_SHF0_CFG_MSB |
              FLEXBUS_I2C_S1_SHF0_CFG_ACK_EN_ENABLE | FLEXBUS_I2C_S1_SHF0_CFG_CTL_PHASE(45) |
              FLEXBUS_I2C_S1_SHF0_CFG_POL_INVERT_EN);
    /* S3_SHF1_CFG */
    WRITE_REG(pLsReg->S3_SHF1_CFG,
              FLEXBUS_I2C_S3_SHF1_CFG_CONT_CONTINUE | FLEXBUS_I2C_S3_SHF1_CFG_MSB |
              FLEXBUS_I2C_S3_SHF1_CFG_ACK_EN_ENABLE | FLEXBUS_I2C_S3_SHF1_CFG_CTL_PHASE(270) |
              FLEXBUS_I2C_S3_SHF1_CFG_SDA_UPD(1));
    /* dma address mode */
    if (pI2C->config->dmaAddrMode == FLEXBUS_I2C_DMA_ADDR_FIX) {
        MODIFY_REG(pLsReg->S3_SHF1_CFG,
                   FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_MASK, FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_FIXED);
    } else if (pI2C->config->dmaAddrMode == FLEXBUS_I2C_DMA_ADDR_OFFSET) {
        MODIFY_REG(pLsReg->S3_SHF1_CFG,
                   FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_MASK, FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_OFFSET);
    } else if (pI2C->config->dmaAddrMode == FLEXBUS_I2C_DMA_ADDR_UPDATE) {
        MODIFY_REG(pLsReg->S3_SHF1_CFG,
                   FLEXBUS_LS_CH_S3_SHF1_CFG_SLV_UP_MODE_MASK, FLEXBUS_I2C_S3_SHF1_CFG_SLV_UP_MODE_UPDATE);
    }

    return HAL_OK;
}

/**
 * @brief FLEXBUS I2C tx done isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_TxDoneIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;

    WRITE_REG_MASK_WE(pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
    if (!pI2C->isMaster) {
        pI2C->txCurPos = 0;
        pI2C->getOffset = false;
        WRITE_REG_MASK_WE(pLsReg->TRX,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);
    }
    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_DONE_MASK, FLEXBUS_LS_CH_ICR_CTX_DONE_MASK);

    HAL_DBG("tx done interrupt\n");

    return HAL_OK;
}

/**
 * @brief FLEXBUS I2C rx done isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_RxDoneIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    uint32_t len = 0, remain = 0, recvedLen = 0;

    len = (READ_REG(pLsReg->RX_SHF1_ST)) / 8;
    if (pI2C->isMaster) {
        if (len >= pI2C->rxCurPos) {
            remain = len - pI2C->rxCurPos;
        } else {
            remain = 0;
        }
    } else {
        if (pI2C->addrError) {
            goto out;
        }
        if (READ_REG(pLsReg->RX_SHF1_ST) == 0) {
            goto out;
        }
        if (!pI2C->getOffset) {
            pI2C->offset = READ_REG(pLsReg->SLV_ADDR_ST);
            pI2C->rxCurPos = pI2C->offset;
            pI2C->getOffset = true;
        }
        recvedLen = 1 + pI2C->config->regLen + (pI2C->rxCurPos - pI2C->offset);
        if (len >= recvedLen) {
            remain = len - recvedLen;
        } else {
            remain = 0;
        }
    }

    if (pI2C->config->dataMode == FLEXBUS_I2C_CPU) {
        if (remain > 0) {
            uint32_t quotient = remain / 4;
            uint32_t remainder = remain % 4;
            uint32_t *data = (uint32_t *)(pI2C->buf + pI2C->rxCurPos);

            for (int i = 0; i < quotient; i++) {
                data[i] = READ_REG(pLsReg->RXFIFO);
            }
            pI2C->rxCurPos += 4 * quotient;

            if (remainder) {
                uint32_t val = READ_REG(pLsReg->RXFIFO);
                uint8_t *remainData = pI2C->buf + pI2C->rxCurPos;

                for (int i = 0; i < remainder; i++) {
                    remainData[i] = (val >> (i * 8)) & 0xff;
                }
                pI2C->rxCurPos += remainder;
            }
        }
    } else {
        HAL_DCACHE_InvalidateByRange((uintptr_t)pI2C->buf, pI2C->bufSize);
    }
out:
    WRITE_REG_MASK_WE(pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
    if (!pI2C->isMaster) {
        pI2C->rxCurPos = 0;
        pI2C->getOffset = false;
        pI2C->addrError = false;

        if (pI2C->rxCb && len > 1 + pI2C->config->regLen) {
            pI2C->rxCb(pI2C->offset, len - 1 - pI2C->config->regLen);
        }

        WRITE_REG_MASK_WE(pLsReg->TRX,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);
    }
    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_DONE_MASK, FLEXBUS_LS_CH_ICR_CRX_DONE_MASK);

    HAL_DBG("rx done interrupt\n");

    return HAL_OK;
}

/**
 * @brief FLEXBUS I2C tx error isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_TxErrorIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;

    WRITE_REG_MASK_WE(pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
    if (!pI2C->isMaster) {
        pI2C->txCurPos = 0;
        pI2C->getOffset = false;
        WRITE_REG_MASK_WE(pLsReg->TRX,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);
    }
    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_ERR_MASK, FLEXBUS_LS_CH_ICR_CTX_ERR_MASK);

    HAL_DBG("tx error interrupt\n");

    return HAL_ERROR;
}

/**
 * @brief FLEXBUS I2C rx error isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_RxErrorIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    HAL_Status ret = HAL_ERROR;
    uint32_t err = READ_REG(pLsReg->ERR_ST);

    if (!pI2C->isMaster) {
        if (err & FLEXBUS_LS_CH_ERR_ST_ERR_ADDRESS_MASK) {
            pI2C->rxCurPos = 0;
            pI2C->getOffset = false;
            WRITE_REG_MASK_WE(pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
            WRITE_REG_MASK_WE(pLsReg->TRX,
                              FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                              FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);
            HAL_DBG_ERR("rx error interrupt: reg addr error\n");
        } else if (err & FLEXBUS_LS_CH_ERR_ST_ID_ERR_MASK) {
            WRITE_REG(pLsReg->DMA_MODE, FLEXBUS_I2C_TXFIFO_DMA_MODE_CPU | FLEXBUS_I2C_RXFIFO_DMA_MODE_CPU);
            READ_REG(pLsReg->RXFIFO);
            if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
                WRITE_REG(pLsReg->DMA_MODE, FLEXBUS_I2C_TXFIFO_DMA_MODE_DMA | FLEXBUS_I2C_RXFIFO_DMA_MODE_DMA);
            }
            ret = HAL_BUSY;
        } else {
            ret = HAL_BUSY;
        }
    } else {
        WRITE_REG_MASK_WE(pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
        HAL_DBG_ERR("rx error interrupt\n");
    }
    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_ERR_MASK, FLEXBUS_LS_CH_ICR_CRX_ERR_MASK);

    return ret;
}

/**
 * @brief FLEXBUS I2C txfifo waterline isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_TxWaterLineIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    uint32_t val = 0;
    uint32_t *data = NULL;

    if (!pI2C->isMaster && !pI2C->getOffset) {
        pI2C->offset = READ_REG(pLsReg->SLV_ADDR_ST);
        pI2C->txCurPos = pI2C->offset;
        pI2C->getOffset = true;
    }

    val = READ_REG(pLsReg->TXFIFO_DNUM);
    data = (uint32_t *)(pI2C->buf + pI2C->txCurPos);

    if (val > (pI2C->bufSize - pI2C->txCurPos + 3) / 4) {
        uint32_t quotient = (pI2C->bufSize - pI2C->txCurPos) / 4;
        uint32_t remainder = (pI2C->bufSize - pI2C->txCurPos) % 4;

        for (int i = 0; i < quotient; i++) {
            WRITE_REG(pLsReg->TXFIFO, data[i]);
        }
        pI2C->txCurPos += 4 * quotient;

        if (remainder) {
            uint32_t lastData = 0;

            memcpy(&lastData, pI2C->buf + pI2C->txCurPos, remainder);
            WRITE_REG(pLsReg->TXFIFO, lastData);
            pI2C->txCurPos += remainder;
        }
    } else {
        for (int i = 0; i < val; i++) {
            WRITE_REG(pLsReg->TXFIFO, data[i]);
        }
        pI2C->txCurPos += 4 * val;
    }

    if (pI2C->txCurPos >= pI2C->bufSize) {
        pI2C->txCurPos = 0;
    }

    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTXFIFO_WAT_MASK, FLEXBUS_LS_CH_ICR_CTXFIFO_WAT_MASK);

    HAL_DBG("txfifo waterline interrupt\n");

    return HAL_BUSY;
}

/**
 * @brief FLEXBUS I2C rxfifo waterline isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_RxWaterLineIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    uint32_t *data = NULL;

    if (!pI2C->isMaster && !pI2C->getOffset) {
        pI2C->offset = READ_REG(pLsReg->SLV_ADDR_ST);
        pI2C->rxCurPos = pI2C->offset;
        pI2C->getOffset = true;
    }

    data = (uint32_t *)(pI2C->buf + pI2C->rxCurPos);
    for (int i = 0; i < pI2C->waterLine - 1; i++) {
        data[i] = READ_REG(pLsReg->RXFIFO);
    }
    pI2C->rxCurPos += 4 * (pI2C->waterLine - 1);

    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRXFIFO_WAT_MASK, FLEXBUS_LS_CH_ICR_CRXFIFO_WAT_MASK);

    HAL_DBG("rxfifo waterline interrupt\n");

    return HAL_BUSY;
}

/**
 * @brief FLEXBUS I2C slave recive reg addr isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_RecvRegAddrIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;
    uint32_t offset = READ_REG(pLsReg->SLV_ADDR_ST);

    if (offset >= pI2C->bufSize) {
        HAL_DBG("received reg addr invaild\n");
        pI2C->getOffset = false;
        pI2C->txCurPos = 0;
        pI2C->rxCurPos = 0;
        pI2C->addrError = true;

        MODIFY_REG(pLsReg->STOP, FLEXBUS_LS_CH_STOP_TX_STOP_MASK, FLEXBUS_LS_CH_STOP_TX_STOP_MASK);
        MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CSLV_ADDREXT_MASK, FLEXBUS_LS_CH_ICR_CSLV_ADDREXT_MASK);
        WRITE_REG(pLsReg->UPDATE, 1);

        return HAL_ERROR;
    }

    if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
        HAL_ASSERT((pI2C->bufSize - pI2C->offset) >= 4);
        WRITE_REG(pLsReg->DST0_ADDR, ((uintptr_t)(pI2C->buf + pI2C->offset)) >> 2);
        WRITE_REG(pLsReg->DST_SIZE, pI2C->bufSize - pI2C->offset);
        WRITE_REG(pLsReg->SRC0_ADDR, ((uintptr_t)(pI2C->buf + pI2C->offset)) >> 2);
        WRITE_REG(pLsReg->SRC_SIZE, pI2C->bufSize - pI2C->offset);
    }

    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CSLV_ADDREXT_MASK, FLEXBUS_LS_CH_ICR_CSLV_ADDREXT_MASK);
    WRITE_REG(pLsReg->UPDATE, 1);

    HAL_DBG("received reg addr interrupt\n");

    return HAL_BUSY;
}

/**
 * @brief FLEXBUS I2C slave read id isr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2C_ReadIdIsr(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    struct FLEXBUS_LS_CH_REG *pLsReg = pI2C->pLsReg;

    if (pI2C->txCb) {
        pI2C->txCb(READ_REG(pLsReg->SLV_ADDR_ST));
        HAL_DCACHE_CleanByRange((uintptr_t)pI2C->buf, pI2C->bufSize);
    }

    MODIFY_REG(pLsReg->ICR, FLEXBUS_LS_CH_ICR_CSLV_IDEXT_MASK, FLEXBUS_LS_CH_ICR_CSLV_IDEXT_MASK);
    WRITE_REG(pLsReg->UPDATE, 1);

    HAL_DBG("read id interrupt\n");

    return HAL_BUSY;
}

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup FLEXBUS_I2C_Exported_Functions_Group3 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief  Stop the FLEXBUS I2C transfer.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2C_ForceStop(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_ASSERT(pI2C != NULL);

    WRITE_REG_MASK_WE(pI2C->pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);

    return HAL_OK;
}

/**
 * @brief  Enable the FLEXBUS I2C transfer.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2C_Transfer(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_ASSERT(pI2C != NULL);

    if (pI2C->rwMode == FLEXBUS_I2C_WRITE_REG) {
        WRITE_REG_MASK_WE(pI2C->pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK, FLEXBUS_LS_CH_TRX_TX_EN_MASK);
    } else {
        WRITE_REG_MASK_WE(pI2C->pLsReg->TRX,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                          FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);
    }

    return HAL_OK;
}

/**
 * @brief  Set dma buffer address and configure FLEXBUS I2C R/W mode.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  buf: pointer to the src/dst buffer.
 * @param  len: length of the buffer.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_Setup(struct FLEXBUS_I2C_HANDLE *pI2C, uint8_t *buf, uint16_t len)
{
    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(buf != NULL);
    HAL_ASSERT(pI2C->config != NULL);

    if (pI2C->rwMode == FLEXBUS_I2C_WRITE_REG) {
        if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
            HAL_ASSERT(len >= 4);
            HAL_DCACHE_CleanByRange((uintptr_t)buf, len);
            WRITE_REG(pI2C->pLsReg->SRC0_ADDR, ((uintptr_t)buf) >> 2);
            WRITE_REG(pI2C->pLsReg->SRC_SIZE, len);
        }
        WRITE_REG(pI2C->pLsReg->SHF_LEN, FLEXBUS_I2C_SHF_LEN_TX_LEN(len));
        MODIFY_REG(pI2C->pLsReg->TIM1, FLEXBUS_LS_CH_TIM1_CTRL_MASK, FLEXBUS_I2C_TIM1_CTRL_RX_EN);
        MODIFY_REG(pI2C->pLsReg->COM, FLEXBUS_LS_CH_COM_TRX_SHARE_MASK, FLEXBUS_I2C_COM_TRX_SHARE_INDEPENDENCE);
    } else {
        if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
            HAL_ASSERT(len >= 4);
            HAL_DCACHE_CleanByRange((uintptr_t)buf, len);
            WRITE_REG(pI2C->pLsReg->DST0_ADDR, ((uintptr_t)buf) >> 2);
            WRITE_REG(pI2C->pLsReg->DST_SIZE, len);
        }
        WRITE_REG(pI2C->pLsReg->SHF_LEN, FLEXBUS_I2C_SHF_LEN_RX_LEN(len));
        MODIFY_REG(pI2C->pLsReg->TIM1, FLEXBUS_LS_CH_TIM1_CTRL_MASK, FLEXBUS_I2C_TIM1_CTRL_ID_FINISH);
        MODIFY_REG(pI2C->pLsReg->COM, FLEXBUS_LS_CH_COM_TRX_SHARE_MASK, FLEXBUS_I2C_COM_TRX_SHARE_TOGETHER);
    }

    pI2C->buf = buf;
    pI2C->bufSize = len;
    pI2C->txCurPos = 0;
    pI2C->rxCurPos = 0;

    return HAL_OK;
}

/**
 * @brief  Set device address and register address.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  mode: FLEXBUS I2C R/W mode.
 * @param  addr: device address.
 * @param  regAddr: register address.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_ConfigureMode(struct FLEXBUS_I2C_HANDLE *pI2C, eFLEXBUS_I2C_RWMode mode, uint32_t addr, uint32_t regAddr)
{
    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(pI2C->config != NULL);

    WRITE_REG(pI2C->pLsReg->I2C_ID, addr);
    WRITE_REG(pI2C->pLsReg->I2C_ADDR, regAddr);

    if (mode == FLEXBUS_I2C_READ_REG) {
        WRITE_REG(pI2C->pLsReg->I2C_LEN, FLEXBUS_I2C_ID_LEN(1) | FLEXBUS_I2C_ADDR_LEN(pI2C->config->regLen));
    } else {
        WRITE_REG(pI2C->pLsReg->I2C_LEN, FLEXBUS_I2C_ID_LEN(1) | FLEXBUS_I2C_ADDR_LEN(0)); // quick read mode: addr len = 0
    }

    pI2C->rwMode = mode;

    return HAL_OK;
}

/**
 * @brief  Set FLEXBUS I2C Slave Addr.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  addr: FLEXBUS I2C salve addr.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_SetSlaveAddr(struct FLEXBUS_I2C_HANDLE *pI2C, uint32_t addr)
{
    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(pI2C->config != NULL);

    /* the support slave addr range is 0x0~0x76 */
    if (addr > 0x76) {
        HAL_DBG_ERR("flexbus i2c slave addr %lu is not support!\n", addr);

        return HAL_ERROR;
    }

    /* id(slave addr), id/register addr len */
    WRITE_REG(pI2C->pLsReg->I2C_ID, addr << 1);
    WRITE_REG(pI2C->pLsReg->I2C_LEN, FLEXBUS_I2C_ID_LEN(1) | FLEXBUS_I2C_ADDR_LEN(pI2C->config->regLen));

    return HAL_OK;
}

/**
 * @brief  Set FLEXBUS I2C Slave dma buffer.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  buf: FLEXBUS I2C dma buffer.
 * @param  bufSize: FLEXBUS I2C dma buffer size.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_SetSlaveBuf(struct FLEXBUS_I2C_HANDLE *pI2C, uint8_t *buf, uint32_t bufSize)
{
    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(buf != NULL);
    HAL_ASSERT(pI2C->config != NULL);
    HAL_ASSERT(bufSize > 0);

    if (pI2C->config->dataMode == FLEXBUS_I2C_DMA) {
        HAL_ASSERT(bufSize >= 4);
        HAL_DCACHE_CleanByRange((uintptr_t)buf, bufSize);
        WRITE_REG(pI2C->pLsReg->DST0_ADDR, ((uintptr_t)(buf)) >> 2);
        WRITE_REG(pI2C->pLsReg->DST_SIZE, bufSize);
        WRITE_REG(pI2C->pLsReg->SRC0_ADDR, ((uintptr_t)(buf)) >> 2);
        WRITE_REG(pI2C->pLsReg->SRC_SIZE, bufSize);
    }

    /* slave mode: I2C_ADDR -> monitor offset addr */
    WRITE_REG(pI2C->pLsReg->I2C_ADDR, bufSize - 1);

    pI2C->buf = buf;
    pI2C->bufSize = bufSize;

    return HAL_OK;
}

/**
 * @brief  Set FLEXBUS I2C Slave rx callback.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  rxCb: FLEXBUS I2C slave rx callback.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_SetSlaveRxCb(struct FLEXBUS_I2C_HANDLE *pI2C, void (*rxCb)(uint32_t regAddr, uint32_t len))
{
    HAL_ASSERT(pI2C != NULL);

    pI2C->rxCb = rxCb;

    return HAL_OK;
}

/**
 * @brief  Set FLEXBUS I2C Slave tx callback.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  txCb: FLEXBUS I2C slave tx callback.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_SetSlaveTxCb(struct FLEXBUS_I2C_HANDLE *pI2C, void (*txCb)(uint32_t regAddr))
{
    HAL_ASSERT(pI2C != NULL);

    pI2C->txCb = txCb;

    return HAL_OK;
}

/**
 * @brief  Enable the FLEXBUS I2C slave transfer.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2C_EnableSlave(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_ASSERT(pI2C != NULL);

    pI2C->txCurPos = 0;
    pI2C->rxCurPos = 0;
    pI2C->getOffset = false;
    pI2C->addrError = false;

    /*enalble tx and rx */
    WRITE_REG_MASK_WE(pI2C->pLsReg->TRX,
                      FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK,
                      FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK);

    return HAL_OK;
}

/**
 * @brief  Disable the FLEXBUS I2C slave transfer.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2C_DisableSlave(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_ASSERT(pI2C != NULL);

    /*disable tx and rx */
    WRITE_REG_MASK_WE(pI2C->pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK | FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);

    return HAL_OK;
}

/** @} */

/** @defgroup FLEXBUS_I2C_Exported_Functions_Group4 Init and DeInit Functions

 This section provides functions allowing to init and deinit module as follows:

 *  @{
 */

/**
 * @brief  Initialize FLEXBUS I2C mode.
 * @param  pI2C: FLEXBUS I2C handler.
 * @param  pI2CDev: FLEXBUS I2C device handler.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_Init(struct FLEXBUS_I2C_HANDLE *pI2C, const struct HAL_FLEXBUS_I2C_DEV *pI2CDev)
{
    uint32_t i2cSpeed = 0, sclkRate = 0;

    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(pI2CDev != NULL);
    HAL_ASSERT(pI2C->config != NULL);

    if (FLEXBUS_I2C_SetRmio(pI2C, pI2CDev)) {
        return HAL_INVAL;
    }

    if (pI2C->fb->pOpMode->opModeLs[pI2CDev->lsCh] != FLEXBUS_LS_OPMODE_I2C) {
        HAL_DBG_ERR("FLEXBUS_LS_OPMODE is not I2C\n");

        return HAL_INVAL;
    }

    if (HAL_FLEXBUS_SetFifoRegion(pI2C->fb, pI2CDev->lsCh, true, true)) {
        HAL_DBG_ERR("HAL_FLEXBUS_SetFifoRegion failed\n");

        return HAL_INVAL;
    }

    HAL_CRU_ClkSetFreq(pI2CDev->lsclkID, 200000000);
    if (pI2C->config->mode == FLEXBUS_I2C_MASTER) {
        pI2C->isMaster = true;
        sclkRate = HAL_CRU_ClkGetFreq(pI2CDev->lsclkID);
        switch (pI2C->config->speed) {
        case FLEXBUS_I2C_100K:
            i2cSpeed = 100000;
            break;
        case FLEXBUS_I2C_400K:
            i2cSpeed = 400000;
            break;
        case FLEXBUS_I2C_1000K:
            i2cSpeed = 1000000;
            break;
        default:
            HAL_DBG_ERR("FLEXBUS Speed INVALID\n");

            return HAL_INVAL;
        }
    } else {
        pI2C->isMaster = false;
    }

    pI2C->pLsReg = pI2CDev->pLsReg;
    pI2C->txCurPos = 0;
    pI2C->rxCurPos = 0;
    pI2C->getOffset = false;
    pI2C->addrError = false;

    FLEXBUS_I2C_CommonInit(pI2C);
    if (pI2C->isMaster) {
        FLEXBUS_I2C_MasterInit(pI2C, i2cSpeed, sclkRate);
    } else {
        FLEXBUS_I2C_SlaveInit(pI2C);
    }

    HAL_DBG("HAL_FLEXBUS_I2C_Init success !\n");

    return HAL_OK;
}

/**
 * @brief  DeInitialize FLEXBUS I2C mode.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2C_DeInit(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_ASSERT(pI2C != NULL);

    return HAL_OK;
}

/** @} */

/** @defgroup FLEXBUS_I2C_Exported_Functions_Group5 Other Functions

 This section provides functions allowing to do other:

 *  @{
 */

/**
 * @brief  Handle FLEXBUS I2C interrupt.
 * @param  pI2C: FLEXBUS I2C handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2C_IrqHandler(struct FLEXBUS_I2C_HANDLE *pI2C)
{
    HAL_Status ret = HAL_BUSY;
    uint32_t isr;

    HAL_ASSERT(pI2C != NULL);
    HAL_ASSERT(pI2C->config != NULL);

    isr = READ_REG(pI2C->pLsReg->ISR);

    if (isr & FLEXBUS_LS_CH_ISR_TXFIFO_WAT_ISR_MASK) {
        ret = FLEXBUS_I2C_TxWaterLineIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_RXFIFO_WAT_ISR_MASK) {
        ret = FLEXBUS_I2C_RxWaterLineIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_SLV_ADDREXT_ISR_MASK) {
        ret = FLEXBUS_I2C_RecvRegAddrIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_SLV_RIDEXT_ISR_MASK) {
        ret = FLEXBUS_I2C_ReadIdIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_TX_DONE_ISR_MASK) {
        ret = FLEXBUS_I2C_TxDoneIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_RX_DONE_ISR_MASK) {
        ret = FLEXBUS_I2C_RxDoneIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_TX_ERR_ISR_MASK) {
        ret = FLEXBUS_I2C_TxErrorIsr(pI2C);
    }

    if (isr & FLEXBUS_LS_CH_ISR_RX_ERR_ISR_MASK) {
        ret = FLEXBUS_I2C_RxErrorIsr(pI2C);
    }

    return ret;
}

/** @} */

/** @} */

/** @} */

#endif  /* HAL_FLEXBUS_MODULE_ENABLED && HAL_FLEXBUS_I2C_MODULE_ENABLED */
