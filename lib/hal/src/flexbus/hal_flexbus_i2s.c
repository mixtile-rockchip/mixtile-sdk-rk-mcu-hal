/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_FLEXBUS_MODULE_ENABLED) && defined(HAL_FLEXBUS_I2S_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup FLEXBUS_I2S
 *  @{
 */

/** @defgroup FLEXBUS_I2S_How_To_Use How To Use
 *  @{

 The FLEXBUS I2S driver can be used as follows:

 - Invoke HAL_FLEXBUS_I2S_Probe() to initialize FLEXBUS I2S common configuration.

 - Invoke HAL_FLEXBUS_I2S_Init() to initialize FLEXBUS I2S master or slave mode.

 - Invoke HAL_FLEXBUS_I2S_DeInit() to deinitialize the FLEXBUS I2S.

 - Invoke HAL_FLEXBUS_I2S_Config() to config audio format.

 - Invoke HAL_FLEXBUS_I2S_Enable() to enable FLEXBUS I2S transfer.

 - Invoke HAL_FLEXBUS_I2S_Disable() to disable FLEXBUS I2S transfer.

 - Invoke HAL_FLEXBUS_I2S_Prepare() to prepare dma buffer address.

 - Invoke HAL_FLEXBUS_I2S_IrqHandler() to handle FLEXBUS I2S interrupt.

 @} */

/** @defgroup FLEXBUS_I2S_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define FLEXBUS_I2S_COM_MST_MODE_SLAVE         (0x0 << FLEXBUS_LS_CH_COM_MST_MODE_SHIFT)
#define FLEXBUS_I2S_COM_MST_MODE_MASTER        (0x1 << FLEXBUS_LS_CH_COM_MST_MODE_SHIFT)
#define FLEXBUS_I2S_COM_TRX_SHARE_INDEPENDENCE (0x0 << FLEXBUS_LS_CH_COM_TRX_SHARE_SHIFT)
#define FLEXBUS_I2S_COM_TRX_SHARE_TOGETHER     (0x1 << FLEXBUS_LS_CH_COM_TRX_SHARE_SHIFT)
#define FLEXBUS_I2S_COM_FLT_DISABLE            (0x0 << FLEXBUS_LS_CH_COM_FLT_EN_SHIFT)
#define FLEXBUS_I2S_COM_FLT_ENABLE             (0x1 << FLEXBUS_LS_CH_COM_FLT_EN_SHIFT)

#define FLEXBUS_I2S_S0_CFG_POL_UNCHANGED    (0x0 << FLEXBUS_LS_CH_S0_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S0_CFG_POL_REVERSE      (0x1 << FLEXBUS_LS_CH_S0_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S0_CFG_DIRCT_INPUT      (0x0 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S0_CFG_DIRCT_OPEN_DRAIN (0x1 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S0_CFG_DIRCT_OUTPUT     (0x3 << FLEXBUS_LS_CH_S0_CFG_DIRCT_SHIFT)

#define FLEXBUS_I2S_S1_CFG_POL_UNCHANGED    (0x0 << FLEXBUS_LS_CH_S1_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S1_CFG_POL_REVERSE      (0x1 << FLEXBUS_LS_CH_S1_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S1_CFG_DIRCT_INPUT      (0x0 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S1_CFG_DIRCT_OPEN_DRAIN (0x1 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S1_CFG_DIRCT_OUTPUT     (0x3 << FLEXBUS_LS_CH_S1_CFG_DIRCT_SHIFT)

#define FLEXBUS_I2S_S2_CFG_POL_UNCHANGED    (0x0 << FLEXBUS_LS_CH_S2_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S2_CFG_POL_REVERSE      (0x1 << FLEXBUS_LS_CH_S2_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S2_CFG_DIRCT_INPUT      (0x0 << FLEXBUS_LS_CH_S2_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S2_CFG_DIRCT_OPEN_DRAIN (0x1 << FLEXBUS_LS_CH_S2_CFG_DIRCT_SHIFT)
#define FLEXBUS_I2S_S2_CFG_DIRCT_OUTPUT     (0x3 << FLEXBUS_LS_CH_S2_CFG_DIRCT_SHIFT)

#define FLEXBUS_I2S_SCLK_BAUD_CFG_DIV_L(x) ((x) << FLEXBUS_LS_CH_SCLK_BAUD_CFG_DIV_L_SHIFT)
#define FLEXBUS_I2S_SCLK_BAUD_CFG_DIV_H(x) ((x) << FLEXBUS_LS_CH_SCLK_BAUD_CFG_DIV_H_SHIFT)

#define FLEXBUS_I2S_S0_SCLK_CFG_POL_PHASE_180    (0x0 << FLEXBUS_LS_CH_S0_SCLK_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S0_SCLK_CFG_POL_PHASE_0      (0x1 << FLEXBUS_LS_CH_S0_SCLK_CFG_POL_SHIFT)
#define FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_DIS (0x0 << FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_SHIFT)
#define FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_EN  (0x1 << FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_SHIFT)

#define FLEXBUS_I2S_TIM0_CTRL_TX_EN             (0x0 << FLEXBUS_LS_CH_TIM0_CTRL_SHIFT)
#define FLEXBUS_I2S_TIM0_CTRL_SIGNAL2_FALL_EDGE (0x7 << FLEXBUS_LS_CH_TIM0_CTRL_SHIFT)

#define FLEXBUS_I2S_TIM1_CTRL_RX_EN             (0x0 << FLEXBUS_LS_CH_TIM1_CTRL_SHIFT)
#define FLEXBUS_I2S_TIM1_CTRL_SIGNAL2_FALL_EDGE (0x8 << FLEXBUS_LS_CH_TIM1_CTRL_SHIFT)

#define FLEXBUS_I2S_SHF_LEN_TX_LEN(x) ((x) << FLEXBUS_LS_CH_SHF_LEN_TX_LEN_SHIFT)
#define FLEXBUS_I2S_SHF_LEN_RX_LEN(x) ((x) << FLEXBUS_LS_CH_SHF_LEN_RX_LEN_SHIFT)

#define FLEXBUS_I2S_SHF_FRAME_SDW(x) (((x) - 1) << FLEXBUS_LS_CH_SHF_FRAME_SDW_SHIFT)
#define FLEXBUS_I2S_SHF_FRAME_VDW(x) (((x) - 1) << FLEXBUS_LS_CH_SHF_FRAME_VDW_SHIFT)

#define FLEXBUS_I2S_S1_SHF0_CFG_CONT_SINGLE   (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_CONT_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_CONT_CONTINUE (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_CONT_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_MSB           (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_LSB_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_LSB           (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_LSB_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_VDJ_LEFT      (0x0 << FLEXBUS_LS_CH_S1_SHF0_CFG_VDJ_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_VDJ_RIGHT     (0x1 << FLEXBUS_LS_CH_S1_SHF0_CFG_VDJ_SHIFT)
#define FLEXBUS_I2S_S1_SHF0_CFG_CTL_PHASE(x)  (((x) / 45) << FLEXBUS_LS_CH_S1_SHF0_CFG_CTL_SHIFT)

#define FLEXBUS_I2S_S3_SHF1_CFG_CONT_SINGLE   (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_CONT_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_CONT_CONTINUE (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_CONT_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_MSB           (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_LSB_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_LSB           (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_LSB_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_BYPASS_DIS    (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_BYPASS_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_BYPASS_EN     (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_BYPASS_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_VDJ_LEFT      (0x0 << FLEXBUS_LS_CH_S3_SHF1_CFG_VDJ_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_VDJ_RIGHT     (0x1 << FLEXBUS_LS_CH_S3_SHF1_CFG_VDJ_SHIFT)
#define FLEXBUS_I2S_S3_SHF1_CFG_CTL_PHASE(x)  (((x) / 45) << FLEXBUS_LS_CH_S3_SHF1_CFG_CTL_SHIFT)

#define FLEXBUS_I2S_CSN_CFG_MODE_OUTPUT_LOW  (0x0 << FLEXBUS_LS_CH_CSN_CFG_MODE_SHIFT)
#define FLEXBUS_I2S_CSN_CFG_MODE_CSN         (0x1 << FLEXBUS_LS_CH_CSN_CFG_MODE_SHIFT)
#define FLEXBUS_I2S_CSN_CFG_MODE_OUTPUT_HIGH (0x2 << FLEXBUS_LS_CH_CSN_CFG_MODE_SHIFT)
#define FLEXBUS_I2S_CSN_CFG_MODE_LRCLK       (0x3 << FLEXBUS_LS_CH_CSN_CFG_MODE_SHIFT)

#define FLEXBUS_I2S_FSC_CON_FW(x)         (((x) - 1) << FLEXBUS_LS_CH_FSC_CON_FW_SHIFT)
#define FLEXBUS_I2S_FSC_CON_FPW(x)        (((x) - 1) << FLEXBUS_LS_CH_FSC_CON_FPW_SHIFT)
#define FLEXBUS_I2S_FSC_CON_LVL_ST_CFG(x) ((x) << FLEXBUS_LS_CH_FSC_CON_LVL_ST_CFG_SHIFT)
#define FLEXBUS_I2S_FSC_CON_TX_DLY(x)     ((x) << FLEXBUS_LS_CH_FSC_CON_TX_DLY_SHIFT)
#define FLEXBUS_I2S_FSC_CON_RX_DLY(x)     ((x) << FLEXBUS_LS_CH_FSC_CON_RX_DLY_SHIFT)

#define FLEXBUS_I2S_TXFIFO_DMA_MODE_CPU (0x0 << FLEXBUS_LS_CH_DMA_MODE_DMA_WR_SHIFT)
#define FLEXBUS_I2S_TXFIFO_DMA_MODE_DMA (0x1 << FLEXBUS_LS_CH_DMA_MODE_DMA_WR_SHIFT)
#define FLEXBUS_I2S_RXFIFO_DMA_MODE_CPU (0x0 << FLEXBUS_LS_CH_DMA_MODE_DMA_RD_SHIFT)
#define FLEXBUS_I2S_RXFIFO_DMA_MODE_DMA (0x1 << FLEXBUS_LS_CH_DMA_MODE_DMA_RD_SHIFT)

#define FLEXBUS_I2S_WATLINE_TXFIFO_WAT(x) ((((x) / 4) - 1) << FLEXBUS_LS_CH_WATLINE_TXFIFO_WAT_SHIFT)
#define FLEXBUS_I2S_WATLINE_RXFIFO_WAT(x) (((x) / 4) << FLEXBUS_LS_CH_WATLINE_RXFIFO_WAT_SHIFT)

/********************* Private Function Definition ***************************/

/**
 * @brief  Set the FLEXBUS I2S rmio.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  pI2SDev: FLEXBUS I2S device handler.
 * @return HAL_Status.
 */
static HAL_Status FLEXBUS_I2S_SetRmio(struct FLEXBUS_I2S_HANDLE *pI2S, const struct HAL_FLEXBUS_I2S_DEV *pI2SDev)
{
    if (pI2SDev->lsCh == 0) {
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig0RmioSel, 1)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig0 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig1RmioSel, 2)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig1 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig2RmioSel, 3)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig2 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig3RmioSel, 4)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch0_sig3 failed\n");

            return HAL_INVAL;
        }
    } else if (pI2SDev->lsCh == 1) {
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig0RmioSel, 5)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig0 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig1RmioSel, 6)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig1 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig2RmioSel, 7)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig2 failed\n");

            return HAL_INVAL;
        }
        if (HAL_FLEXBUS_SetRmio(pI2S->fb, pI2SDev->sig3RmioSel, 8)) {
            HAL_DBG_ERR("HAL_FLEXBUS_SetRmio ch1_sig3 failed\n");

            return HAL_INVAL;
        }
    } else {
        HAL_DBG_ERR("FLEXBUS I2S channel is invalid\n");

        return HAL_INVAL;
    }

    return HAL_OK;
}

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup FLEXBUS_I2S_Exported_Functions_Group3 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief  Disable the FLEXBUS I2S transfer.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  stream: Audio stream type.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_Disable(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream)
{
    HAL_ASSERT(pI2S != NULL);

    if (stream == AUDIO_STREAM_PLAYBACK) {
        MODIFY_REG(pI2S->pLsReg->STOP, FLEXBUS_LS_CH_STOP_TX_STOP_MASK, FLEXBUS_LS_CH_STOP_TX_STOP_MASK);
    } else {
        MODIFY_REG(pI2S->pLsReg->STOP, FLEXBUS_LS_CH_STOP_RX_STOP_MASK, FLEXBUS_LS_CH_STOP_RX_STOP_MASK);
    }

    return HAL_OK;
}

/**
 * @brief  Enable the FLEXBUS I2S transfer.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  stream: Audio stream type.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_Enable(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream)
{
    HAL_ASSERT(pI2S != NULL);

    MODIFY_REG(pI2S->pLsReg->S0_SCLK_CFG,
               FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_MASK, FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_EN);

    if (stream == AUDIO_STREAM_PLAYBACK) {
        HAL_DCACHE_CleanByRange((uint32_t)pI2S->txBuf.buffer, pI2S->txBuf.periodSize);
        WRITE_REG_MASK_WE(pI2S->pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK, FLEXBUS_LS_CH_TRX_TX_EN_MASK);
    } else {
        HAL_DCACHE_InvalidateByRange((uint32_t)pI2S->rxBuf.buffer, pI2S->rxBuf.periodSize);
        WRITE_REG_MASK_WE(pI2S->pLsReg->TRX, FLEXBUS_LS_CH_TRX_RX_EN_MASK, FLEXBUS_LS_CH_TRX_RX_EN_MASK);
    }

    return HAL_OK;
}

/**
 * @brief  Set the FLEXBUS I2S audio format.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  stream: Audio stream type.
 * @param  params: Audio parameters.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_Config(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream, struct AUDIO_PARAMS *params)
{
    uint32_t sbw = 32, vdw, slots;
    uint32_t fw, fpw, lrckStartLevel, txDelay, rxDelay;
    uint32_t mclkRate, sclkRate, divSclk;

    HAL_ASSERT(pI2S != NULL);
    HAL_ASSERT(params != NULL);

    vdw = params->sampleBits;
    slots = params->channels;
    fw = sbw * slots;

    WRITE_REG(pI2S->pLsReg->SHF_LEN, FLEXBUS_I2S_SHF_LEN_TX_LEN(slots) | FLEXBUS_I2S_SHF_LEN_RX_LEN(slots));
    WRITE_REG(pI2S->pLsReg->SHF_FRAME, FLEXBUS_I2S_SHF_FRAME_SDW(sbw) | FLEXBUS_I2S_SHF_FRAME_VDW(vdw));

    switch (pI2S->format) {
    case AUDIO_FMT_I2S:
    case AUDIO_FMT_TDM_I2S:
        fpw = fw / 2;
        lrckStartLevel = 0;
        txDelay = 1;
        rxDelay = 1;
        break;
    case AUDIO_FMT_LEFT_J:
    case AUDIO_FMT_TDM_LEFT_J:
    case AUDIO_FMT_RIGHT_J:
    case AUDIO_FMT_TDM_RIGHT_J:
        fpw = fw / 2;
        lrckStartLevel = 1;
        txDelay = 0;
        rxDelay = 0;
        break;
    case AUDIO_FMT_DSP_A:
    case AUDIO_FMT_TDM_DSP_A:
        fpw = 1;
        lrckStartLevel = 1;
        txDelay = 1;
        rxDelay = 1;
        break;
    case AUDIO_FMT_DSP_B:
    case AUDIO_FMT_TDM_DSP_B:
        fpw = 1;
        lrckStartLevel = 1;
        txDelay = 0;
        rxDelay = 0;
        break;
    default:
        HAL_DBG_ERR("%s: Invalid Audio Format\n", __func__);

        return HAL_INVAL;
    }

    WRITE_REG(pI2S->pLsReg->FSC_CON,
              FLEXBUS_I2S_FSC_CON_FW(fw) |
              FLEXBUS_I2S_FSC_CON_FPW(fpw) |
              FLEXBUS_I2S_FSC_CON_LVL_ST_CFG(lrckStartLevel) |
              FLEXBUS_I2S_FSC_CON_TX_DLY(txDelay) |
              FLEXBUS_I2S_FSC_CON_RX_DLY(rxDelay));

    if (pI2S->isMaster) {
        if (params->sampleRate % AUDIO_SAMPLERATE_8000 == 0 ||
            params->sampleRate % AUDIO_SAMPLERATE_12000 == 0) {
            mclkRate = 49152000;
        } else if (params->sampleRate % AUDIO_SAMPLERATE_11025 == 0) {
            mclkRate = 45158400;
        } else {
            HAL_DBG_ERR("%s: Invalid Audio SampleRate\n", __func__);

            return HAL_INVAL;
        }
        HAL_CRU_ClkSetFreq(pI2S->mclk, mclkRate);
        sclkRate = fw * params->sampleRate;
        HAL_ASSERT(sclkRate != 0);
        divSclk = HAL_DivRoundClosest(mclkRate, sclkRate);
        WRITE_REG(pI2S->pLsReg->SCLK_BAUD_CFG,
                  FLEXBUS_I2S_SCLK_BAUD_CFG_DIV_L(divSclk / 2) | FLEXBUS_I2S_SCLK_BAUD_CFG_DIV_H(divSclk / 2));
    } else {
        HAL_CRU_ClkSetFreq(pI2S->mclk, 200000000);
    }

    return HAL_OK;
}

/**
 * @brief  Prepare the FLEXBUS I2S dma buffer.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  stream: Audio stream type.
 * @param  buf: FLEXBUS I2S buffer.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_Prepare(struct FLEXBUS_I2S_HANDLE *pI2S, eAUDIO_streamType stream, struct FLEXBUS_I2S_BUF *buf)
{
    HAL_ASSERT(pI2S != NULL);
    HAL_ASSERT(buf != NULL);

    if (stream == AUDIO_STREAM_PLAYBACK) {
        pI2S->txBuf = *buf;
        HAL_ASSERT(pI2S->txBuf.periodSize >= 4);
        WRITE_REG(pI2S->pLsReg->SRC_SIZE, pI2S->txBuf.periodSize);

        pI2S->txBuf.periodIndex = 0;
        WRITE_REG(pI2S->pLsReg->SRC0_ADDR,
                  ((uintptr_t)(pI2S->txBuf.buffer + pI2S->txBuf.periodIndex * pI2S->txBuf.periodSize)) >> 2);
        pI2S->txBuf.periodIndex++;
        pI2S->txBuf.periodIndex %= pI2S->txBuf.periodCount;

        WRITE_REG(pI2S->pLsReg->SRC1_ADDR,
                  ((uintptr_t)(pI2S->txBuf.buffer + pI2S->txBuf.periodIndex * pI2S->txBuf.periodSize)) >> 2);
        pI2S->txBuf.periodIndex++;
        pI2S->txBuf.periodIndex %= pI2S->txBuf.periodCount;
    } else {
        pI2S->rxBuf = *buf;
        HAL_ASSERT(pI2S->rxBuf.periodSize >= 4);
        WRITE_REG(pI2S->pLsReg->DST_SIZE, pI2S->rxBuf.periodSize);

        pI2S->rxBuf.periodIndex = 0;
        WRITE_REG(pI2S->pLsReg->DST0_ADDR,
                  ((uintptr_t)(pI2S->rxBuf.buffer + pI2S->rxBuf.periodIndex * pI2S->rxBuf.periodSize)) >> 2);
        pI2S->rxBuf.periodIndex++;
        pI2S->rxBuf.periodIndex %= pI2S->rxBuf.periodCount;

        WRITE_REG(pI2S->pLsReg->DST1_ADDR,
                  ((uintptr_t)(pI2S->rxBuf.buffer + pI2S->rxBuf.periodIndex * pI2S->rxBuf.periodSize)) >> 2);
        pI2S->rxBuf.periodIndex++;
        pI2S->rxBuf.periodIndex %= pI2S->rxBuf.periodCount;
    }

    return HAL_OK;
}

/** @} */

/** @defgroup FLEXBUS_I2S_Exported_Functions_Group4 Init and DeInit Functions

 This section provides functions allowing to init and deinit module as follows:

 *  @{
 */

/**
 * @brief  Initialize FLEXBUS I2S common configuration.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  pI2SDev: FLEXBUS I2S device handler.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2S_Probe(struct FLEXBUS_I2S_HANDLE *pI2S, const struct HAL_FLEXBUS_I2S_DEV *pI2SDev)
{
    HAL_ASSERT(pI2S != NULL);
    HAL_ASSERT(pI2SDev != NULL);

    if (FLEXBUS_I2S_SetRmio(pI2S, pI2SDev)) {
        return HAL_INVAL;
    }

    if (pI2S->fb->pOpMode->opModeLs[pI2SDev->lsCh] != FLEXBUS_LS_OPMODE_I2S) {
        HAL_DBG_ERR("FLEXBUS_LS_OPMODE is not I2S\n");

        return HAL_INVAL;
    }

    if (HAL_FLEXBUS_SetFifoRegion(pI2S->fb, pI2SDev->lsCh, true, true)) {
        HAL_DBG_ERR("HAL_FLEXBUS_SetFifoRegion failed\n");

        return HAL_INVAL;
    }

    pI2S->pLsReg = pI2SDev->pLsReg;
    pI2S->mclk = pI2SDev->lsclkID;

    /* enable interrupt */
    WRITE_REG(pI2S->pLsReg->INTEN,
              FLEXBUS_LS_CH_INTEN_TX_DONE_INTEN_MASK | FLEXBUS_LS_CH_INTEN_RX_DONE_INTEN_MASK |
              FLEXBUS_LS_CH_INTEN_TX_ERR_INTEN_MASK | FLEXBUS_LS_CH_INTEN_RX_ERR_INTEN_MASK |
              FLEXBUS_LS_CH_INTEN_TXBUF_INTEN_MASK | FLEXBUS_LS_CH_INTEN_RXBUF_INTEN_MASK);
    WRITE_REG(pI2S->pLsReg->IMR,
              FLEXBUS_LS_CH_IMR_TX_DONE_MSK_MASK | FLEXBUS_LS_CH_IMR_RX_DONE_MSK_MASK |
              FLEXBUS_LS_CH_IMR_TX_ERR_MSK_MASK | FLEXBUS_LS_CH_IMR_RX_ERR_MSK_MASK |
              FLEXBUS_LS_CH_IMR_TXBUF0_MSK_MASK | FLEXBUS_LS_CH_IMR_RXBUF0_MSK_MASK |
              FLEXBUS_LS_CH_IMR_TXBUF1_MSK_MASK | FLEXBUS_LS_CH_IMR_RXBUF1_MSK_MASK);

    /* dma mode and water line */
    WRITE_REG(pI2S->pLsReg->DMA_MODE, FLEXBUS_I2S_TXFIFO_DMA_MODE_DMA | FLEXBUS_I2S_RXFIFO_DMA_MODE_DMA);
    WRITE_REG(pI2S->pLsReg->WATLINE, FLEXBUS_I2S_WATLINE_TXFIFO_WAT(8) | FLEXBUS_I2S_WATLINE_RXFIFO_WAT(8));

    /* csn mode*/
    MODIFY_REG(pI2S->pLsReg->CSN_CFG, FLEXBUS_LS_CH_CSN_CFG_MODE_MASK, FLEXBUS_I2S_CSN_CFG_MODE_LRCLK);

    /* sclk config */
    MODIFY_REG(pI2S->pLsReg->S0_SCLK_CFG,
               FLEXBUS_LS_CH_S0_SCLK_CFG_POL_MASK | FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_MASK,
               FLEXBUS_I2S_S0_SCLK_CFG_POL_PHASE_180 | FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_DIS);

    HAL_DBG("HAL_FLEXBUS_I2S_Probe success !\n");

    return HAL_OK;
}

/**
 * @brief  Initialize FLEXBUS I2S master or slave mode.
 * @param  pI2S: FLEXBUS I2S handler.
 * @param  config: Audio init configuration.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_Init(struct FLEXBUS_I2S_HANDLE *pI2S, struct AUDIO_INIT_CONFIG *config)
{
    bool isMaster;

    HAL_ASSERT(pI2S != NULL);
    HAL_ASSERT(config != NULL);

    isMaster = config->master;

    if (isMaster) {
        MODIFY_REG(pI2S->pLsReg->COM,
                   FLEXBUS_LS_CH_COM_MST_MODE_MASK | FLEXBUS_LS_CH_COM_TRX_SHARE_MASK,
                   FLEXBUS_I2S_COM_MST_MODE_MASTER | FLEXBUS_I2S_COM_TRX_SHARE_INDEPENDENCE);
        MODIFY_REG(pI2S->pLsReg->TIM0, FLEXBUS_LS_CH_TIM0_CTRL_MASK, FLEXBUS_I2S_TIM0_CTRL_TX_EN);
        MODIFY_REG(pI2S->pLsReg->TIM1, FLEXBUS_LS_CH_TIM1_CTRL_MASK, FLEXBUS_I2S_TIM1_CTRL_RX_EN);
        WRITE_REG(pI2S->pLsReg->S0_CFG, FLEXBUS_I2S_S0_CFG_POL_UNCHANGED | FLEXBUS_I2S_S0_CFG_DIRCT_OUTPUT);
        WRITE_REG(pI2S->pLsReg->S1_CFG, FLEXBUS_I2S_S1_CFG_POL_UNCHANGED | FLEXBUS_I2S_S1_CFG_DIRCT_OUTPUT);
        WRITE_REG(pI2S->pLsReg->S2_CFG, FLEXBUS_I2S_S2_CFG_POL_UNCHANGED | FLEXBUS_I2S_S2_CFG_DIRCT_OUTPUT);
    } else {
        MODIFY_REG(pI2S->pLsReg->COM,
                   FLEXBUS_LS_CH_COM_MST_MODE_MASK | FLEXBUS_LS_CH_COM_TRX_SHARE_MASK,
                   FLEXBUS_I2S_COM_MST_MODE_SLAVE | FLEXBUS_I2S_COM_TRX_SHARE_INDEPENDENCE |
                   FLEXBUS_I2S_COM_FLT_ENABLE);
        MODIFY_REG(pI2S->pLsReg->TIM0, FLEXBUS_LS_CH_TIM0_CTRL_MASK, FLEXBUS_I2S_TIM0_CTRL_SIGNAL2_FALL_EDGE);
        MODIFY_REG(pI2S->pLsReg->TIM1, FLEXBUS_LS_CH_TIM1_CTRL_MASK, FLEXBUS_I2S_TIM1_CTRL_SIGNAL2_FALL_EDGE);
        WRITE_REG(pI2S->pLsReg->S0_CFG, FLEXBUS_I2S_S0_CFG_POL_UNCHANGED | FLEXBUS_I2S_S0_CFG_DIRCT_INPUT);
        WRITE_REG(pI2S->pLsReg->S1_CFG, FLEXBUS_I2S_S1_CFG_POL_UNCHANGED | FLEXBUS_I2S_S1_CFG_DIRCT_OUTPUT);
        if (config->format == AUDIO_FMT_I2S || config->format == AUDIO_FMT_TDM_I2S) {
            WRITE_REG(pI2S->pLsReg->S2_CFG, FLEXBUS_I2S_S2_CFG_POL_UNCHANGED | FLEXBUS_I2S_S2_CFG_DIRCT_INPUT);
        } else {
            WRITE_REG(pI2S->pLsReg->S2_CFG, FLEXBUS_I2S_S2_CFG_POL_REVERSE | FLEXBUS_I2S_S2_CFG_DIRCT_INPUT);
        }
    }

    WRITE_REG(pI2S->pLsReg->S1_SHF0_CFG,
              FLEXBUS_I2S_S1_SHF0_CFG_CONT_CONTINUE | FLEXBUS_I2S_S1_SHF0_CFG_MSB | FLEXBUS_I2S_S1_SHF0_CFG_CTL_PHASE(45));

    WRITE_REG(pI2S->pLsReg->S3_SHF1_CFG,
              FLEXBUS_I2S_S3_SHF1_CFG_CONT_CONTINUE | FLEXBUS_I2S_S3_SHF1_CFG_MSB |
              FLEXBUS_I2S_S3_SHF1_CFG_BYPASS_EN | FLEXBUS_I2S_S3_SHF1_CFG_CTL_PHASE(270));

    if (config->format == AUDIO_FMT_RIGHT_J || config->format == AUDIO_FMT_TDM_RIGHT_J) {
        MODIFY_REG(pI2S->pLsReg->S1_SHF0_CFG, FLEXBUS_LS_CH_S1_SHF0_CFG_VDJ_MASK, FLEXBUS_I2S_S1_SHF0_CFG_VDJ_RIGHT);
        MODIFY_REG(pI2S->pLsReg->S3_SHF1_CFG, FLEXBUS_LS_CH_S3_SHF1_CFG_VDJ_MASK, FLEXBUS_I2S_S3_SHF1_CFG_VDJ_RIGHT);
    } else {
        MODIFY_REG(pI2S->pLsReg->S1_SHF0_CFG, FLEXBUS_LS_CH_S1_SHF0_CFG_VDJ_MASK, FLEXBUS_I2S_S1_SHF0_CFG_VDJ_LEFT);
        MODIFY_REG(pI2S->pLsReg->S3_SHF1_CFG, FLEXBUS_LS_CH_S3_SHF1_CFG_VDJ_MASK, FLEXBUS_I2S_S3_SHF1_CFG_VDJ_LEFT);
    }

    pI2S->isMaster = isMaster;
    pI2S->format = config->format;

    return HAL_OK;
}

/**
 * @brief  DeInitialize FLEXBUS I2S mode.
 * @param  pI2S: FLEXBUS I2S handler.
 * @return HAL status.
 */
HAL_Status HAL_FLEXBUS_I2S_DeInit(struct FLEXBUS_I2S_HANDLE *pI2S)
{
    HAL_ASSERT(pI2S != NULL);

    return HAL_OK;
}

/** @} */

/** @defgroup FLEXBUS_I2S_Exported_Functions_Group5 Other Functions

 This section provides functions allowing to do other:

 *  @{
 */

/**
 * @brief  Handle FLEXBUS I2S interrupt.
 * @param  pI2S: FLEXBUS I2S handler.
 * @return HAL_Status.
 */
HAL_Status HAL_FLEXBUS_I2S_IrqHandler(struct FLEXBUS_I2S_HANDLE *pI2S)
{
    HAL_Status ret = HAL_OK;
    uint32_t isr;

    HAL_ASSERT(pI2S != NULL);

    isr = READ_REG(pI2S->pLsReg->ISR);

    if (isr & FLEXBUS_LS_CH_ISR_TX_DONE_ISR_MASK) {
        if ((READ_REG(pI2S->pLsReg->TRX) & FLEXBUS_LS_CH_TRX_RX_EN_MASK) == 0) {
            MODIFY_REG(pI2S->pLsReg->S0_SCLK_CFG,
                       FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_MASK, FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_DIS);
        }
        WRITE_REG_MASK_WE(pI2S->pLsReg->TRX, FLEXBUS_LS_CH_TRX_TX_EN_MASK, 0x0);
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_DONE_MASK, FLEXBUS_LS_CH_ICR_CTX_DONE_MASK);
        HAL_DBG("tx done interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_RX_DONE_ISR_MASK) {
        if ((READ_REG(pI2S->pLsReg->TRX) & FLEXBUS_LS_CH_TRX_TX_EN_MASK) == 0) {
            MODIFY_REG(pI2S->pLsReg->S0_SCLK_CFG,
                       FLEXBUS_LS_CH_S0_SCLK_CFG_SCLK_FREE_RUNNING_MASK, FLEXBUS_I2S_S0_SCLK_CFG_FREE_RUNNING_DIS);
        }
        WRITE_REG_MASK_WE(pI2S->pLsReg->TRX, FLEXBUS_LS_CH_TRX_RX_EN_MASK, 0x0);
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_DONE_MASK, FLEXBUS_LS_CH_ICR_CRX_DONE_MASK);
        HAL_DBG("rx done interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_TXBUF0_ISR_MASK) {
        HAL_ASSERT(pI2S->txBuf.callback != NULL);
        pI2S->txBuf.callback(pI2S->txBuf.cbParam);
        WRITE_REG(pI2S->pLsReg->SRC0_ADDR,
                  ((uintptr_t)(pI2S->txBuf.buffer + pI2S->txBuf.periodIndex * pI2S->txBuf.periodSize)) >> 2);
        pI2S->txBuf.periodIndex++;
        pI2S->txBuf.periodIndex %= pI2S->txBuf.periodCount;
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_BUF0_MASK, FLEXBUS_LS_CH_ICR_CTX_BUF0_MASK);
        HAL_DBG("Tx buffer0 interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_TXBUF1_ISR_MASK) {
        HAL_ASSERT(pI2S->txBuf.callback != NULL);
        pI2S->txBuf.callback(pI2S->txBuf.cbParam);
        WRITE_REG(pI2S->pLsReg->SRC1_ADDR,
                  ((uintptr_t)(pI2S->txBuf.buffer + pI2S->txBuf.periodIndex * pI2S->txBuf.periodSize)) >> 2);
        pI2S->txBuf.periodIndex++;
        pI2S->txBuf.periodIndex %= pI2S->txBuf.periodCount;
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_BUF1_MASK, FLEXBUS_LS_CH_ICR_CTX_BUF1_MASK);
        HAL_DBG("Tx buffer1 interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_RXBUF0_ISR_MASK) {
        HAL_ASSERT(pI2S->rxBuf.callback != NULL);
        pI2S->rxBuf.callback(pI2S->rxBuf.cbParam);
        WRITE_REG(pI2S->pLsReg->DST0_ADDR,
                  ((uintptr_t)(pI2S->rxBuf.buffer + pI2S->rxBuf.periodIndex * pI2S->rxBuf.periodSize)) >> 2);
        pI2S->rxBuf.periodIndex++;
        pI2S->rxBuf.periodIndex %= pI2S->rxBuf.periodCount;
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_BUF0_MASK, FLEXBUS_LS_CH_ICR_CRX_BUF0_MASK);
        HAL_DBG("Rx buffer0 interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_RXBUF1_ISR_MASK) {
        HAL_ASSERT(pI2S->rxBuf.callback != NULL);
        pI2S->rxBuf.callback(pI2S->rxBuf.cbParam);
        WRITE_REG(pI2S->pLsReg->DST1_ADDR,
                  ((uintptr_t)(pI2S->rxBuf.buffer + pI2S->rxBuf.periodIndex * pI2S->rxBuf.periodSize)) >> 2);
        pI2S->rxBuf.periodIndex++;
        pI2S->rxBuf.periodIndex %= pI2S->rxBuf.periodCount;
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_BUF1_MASK, FLEXBUS_LS_CH_ICR_CRX_BUF1_MASK);
        HAL_DBG("Rx buffer1 interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_TX_ERR_ISR_MASK) {
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CTX_ERR_MASK, FLEXBUS_LS_CH_ICR_CTX_ERR_MASK);
        ret = HAL_ERROR;
        HAL_DBG_ERR("tx error interrupt\n");
    }

    if (isr & FLEXBUS_LS_CH_ISR_RX_ERR_ISR_MASK) {
        MODIFY_REG(pI2S->pLsReg->ICR, FLEXBUS_LS_CH_ICR_CRX_ERR_MASK, FLEXBUS_LS_CH_ICR_CRX_ERR_MASK);
        ret = HAL_ERROR;
        HAL_DBG_ERR("rx error interrupt\n");
    }

    return ret;
}

/** @} */

/** @} */

/** @} */

#endif  /* HAL_FLEXBUS_MODULE_ENABLED && HAL_FLEXBUS_I2S_MODULE_ENABLED */
