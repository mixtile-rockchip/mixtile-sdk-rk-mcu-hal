/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_RKDMA_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RKDMA
 *  @{
 */

/** @defgroup RKDMA_How_To_Use How To Use
 *  @{

 The RKDMA driver can be used as follows:

 - Invoke HAL_RKDMA_Init() to initialize dma.
 - Invoke HAL_RKDMA_Prepare() to prepare a dma transfer.
 - Invoke HAL_RKDMA_Start() to start a ready dma transfer.
 - Invoke HAL_RKDMA_Stop() to stop the dma channel.
 - Invoke HAL_RKDMA_DeInit() to deinitialize dma.
 - More details refer to APIs' descriptions as below.

 @} */

/** @defgroup RKDMA_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#ifndef RKDMA_MAXBURST
#define RKDMA_MAXBURST 16
#endif

#define DMA_MAX_SIZE             (0x1000000)
#define LLI_BLOCK_SIZE           (SZ_4K)
#define RK_DMA_VER(major, minor) (((major) << 16) | ((minor) << 0))
#define RK_MAX_BURST_LEN         16

#define HIWORD_UPDATE(v, h, l) (((v) << (l)) | (HAL_GENMASK((h), (l)) << 16))
#define RK_DMA_ADDR64(h, l)    ((uint64_t)(h) << 32 | (l))

/* CMN_VER */
#define CMN_VER_MAJOR(v) HAL_GENVAL(v, 31, 16)
#define CMN_VER_MINOR(v) HAL_GENVAL(v, 15, 0)

/* CMN_CFG */
#define CMN_CFG_EN     HIWORD_UPDATE(1, 0, 0)
#define CMN_CFG_DIS    HIWORD_UPDATE(0, 0, 0)
#define CMN_CFG_SRST   HIWORD_UPDATE(1, 1, 1)
#define CMN_CFG_IE_EN  HIWORD_UPDATE(1, 2, 2)
#define CMN_CFG_IE_DIS HIWORD_UPDATE(0, 2, 2)

/* CMN_AXICTL */
#define CMN_AXICTL_AWLOCK_MASK  HAL_GENMASK(1, 0)
#define CMN_AXICTL_AWCACHE_MASK HAL_GENMASK(5, 2)
#define CMN_AXICTL_AWPROT_MASK  HAL_GENMASK(8, 6)
#define CMN_AXICTL_ARLOCK_MASK  HAL_GENMASK(17, 16)
#define CMN_AXICTL_ARCACHE_MASK HAL_GENMASK(21, 18)
#define CMN_AXICTL_ARPROT_MASK  HAL_GENMASK(24, 22)

/* CMN_DYNCTL */
#define CMN_DYNCTL_LCH_DYNEN_MASK HAL_BIT(0)
#define CMN_DYNCTL_LCH_DYNEN_EN   HAL_BIT(0)
#define CMN_DYNCTL_LCH_DYNEN_DIS  0
#define CMN_DYNCTL_PCH_DYNEN_MASK HAL_BIT(1)
#define CMN_DYNCTL_PCH_DYNEN_EN   HAL_BIT(1)
#define CMN_DYNCTL_PCH_DYNEN_DIS  0
#define CMN_DYNCTL_AXI_DYNEN_MASK HAL_BIT(2)
#define CMN_DYNCTL_AXI_DYNEN_EN   HAL_BIT(2)
#define CMN_DYNCTL_AXI_DYNEN_DIS  0
#define CMN_DYNCTL_ARB_DYNEN_MASK HAL_BIT(3)
#define CMN_DYNCTL_ARB_DYNEN_EN   HAL_BIT(3)
#define CMN_DYNCTL_ARB_DYNEN_DIS  0
#define CMN_DYNCTL_MEM_DYNEN_MASK HAL_BIT(4)
#define CMN_DYNCTL_MEM_DYNEN_EN   HAL_BIT(4)
#define CMN_DYNCTL_MEM_DYNEN_DIS  0

/* CMN_CAP0 */
#define CMN_LCH_NUM(v)    (HAL_GENVAL(v, 5, 0) + 1)
#define CMN_PCH_NUM(v)    (HAL_GENVAL(v, 11, 6) + 1)
#define CMN_STATIC_SUP    HAL_BIT(12)
#define CMN_STRIDE_SUP    HAL_BIT(13)
#define CMN_TT_SUP_M2M    HAL_BIT(14)
#define CMN_TT_SUP_M2P    HAL_BIT(15)
#define CMN_TT_SUP_P2M    HAL_BIT(16)
#define CMN_TT_SUP_P2P    HAL_BIT(17)
#define CMN_MB_SUP_CONT   HAL_BIT(18)
#define CMN_MB_SUP_RELOAD HAL_BIT(19)
#define CMN_MB_SUP_LLI    HAL_BIT(20)
#define CMN_BUF_DEPTH(v)  (HAL_GENVAL(v, 31, 21) + 1)

/* CMN_CAP1 */
#define CMN_AXI_SIZE(v)       (1 << HAL_GENVAL(v, 2, 0))
#define CMN_AXI_LEN(v)        (HAL_GENVAL(v, 10, 3) + 1)
#define CMN_AXBURST_SUP_FIXED HAL_BIT(11)
#define CMN_AXBURST_SUP_INCR  HAL_BIT(12)
#define CMN_AXBURST_SUP_WRAP  HAL_BIT(13)
#define CMN_AXADDR_WIDTH(v)   (32 + HAL_GENVAL(v, 18, 14) - 3)
#define CMN_AXOSR_SUP(v)      (HAL_GENVAL(v, 23, 19) + 1)

/* CMN_PCH_EN */
#define CMN_PCH_EN(n)  HIWORD_UPDATE(1, (n), (n))
#define CMN_PCH_DIS(n) HIWORD_UPDATE(0, (n), (n))

/* CMN_PCH_SEN */
#define CMN_PCH_S_EN(n)  HIWORD_UPDATE(1, (n), (n))
#define CMN_PCH_S_DIS(n) HIWORD_UPDATE(0, (n), (n))

/* LCH_CTL0 */
#define LCH_CTL0_CH_EN_MASK HAL_BIT(0)
#define LCH_CTL0_CH_EN      HAL_BIT(0)
#define LCH_CTL0_CH_DIS     0

/* LCH_CTL1 */
#define LCH_CTL1_WFE_ID_MASK      HAL_GENMASK(5, 0)
#define LCH_CTL1_WFE_ID(x)        ((x) << 0)
#define LCH_CTL1_SEV_ID_MASK      HAL_GENMASK(11, 6)
#define LCH_CTL1_SEV_ID(x)        ((x) << 6)
#define LCH_CTL1_BIND_PIDX_S_MASK HAL_GENMASK(19, 16)
#define LCH_CTL1_BIND_PIDX_S(x)   ((x) << 16)
#define LCH_CTL1_WFE_EN_MASK      HAL_BIT(24)
#define LCH_CTL1_WFE_EN           HAL_BIT(24)
#define LCH_CTL1_WFE_DIS          0
#define LCH_CTL1_SEV_EN_MASK      HAL_BIT(25)
#define LCH_CTL1_SEV_EN           HAL_BIT(25)
#define LCH_CTL1_SEV_DIS          0
#define LCH_CTL1_BIND_S_EN_MASK   HAL_BIT(26)
#define LCH_CTL1_BIND_S_EN        HAL_BIT(26)
#define LCH_CTL1_BIND_S_DIS       0

/* LCH_TRF_CMD */
#define LCH_TRF_CMD_DMA_START  HIWORD_UPDATE(1, 0, 0)
#define LCH_TRF_CMD_DMA_KILL   HIWORD_UPDATE(1, 1, 1)
#define LCH_TRF_CMD_DMA_RESUME HIWORD_UPDATE(1, 2, 2)
#define LCH_TRF_CMD_DMA_FLUSH  HIWORD_UPDATE(1, 3, 3)
#define LCH_TRF_CMD_SRC_MT(x)  HIWORD_UPDATE(x, 11, 10)
#define LCH_TRF_CMD_DST_MT(x)  HIWORD_UPDATE(x, 13, 12)
#define LCH_TRF_CMD_TT_FC(x)   HIWORD_UPDATE(x, 15, 14)

/* LCH_IS */
#define LCH_IS_DMA_DONE_IS        HAL_BIT(0)
#define LCH_IS_BLOCK_DONE_IS      HAL_BIT(1)
#define LCH_IS_SRC_BTRANS_DONE_IS HAL_BIT(2)
#define LCH_IS_DST_BTRANS_DONE_IS HAL_BIT(3)
#define LCH_IS_SRC_STRANS_DONE_IS HAL_BIT(4)
#define LCH_IS_DST_STRANS_DONE_IS HAL_BIT(5)
#define LCH_IS_SRC_RD_ERR_IS      HAL_BIT(6)
#define LCH_IS_DST_WR_ERR_IS      HAL_BIT(7)
#define LCH_IS_CMD_RD_ERR_IS      HAL_BIT(8)
#define LCH_IS_CMD_WR_ERR_IS      HAL_BIT(9)
#define LCH_IS_LLI_RD_ERR_IS      HAL_BIT(10)
#define LCH_IS_LLI_INVALID_IS     HAL_BIT(11)
#define LCH_IS_LLI_WAIT_IS        HAL_BIT(12)

/* LCH_IE */
#define LCH_IE_DMA_DONE_IE_MASK        HAL_BIT(0)
#define LCH_IE_DMA_DONE_IE_EN          HAL_BIT(0)
#define LCH_IE_DMA_DONE_IE_DIS         0
#define LCH_IE_BLOCK_DONE_IE_MASK      HAL_BIT(1)
#define LCH_IE_BLOCK_DONE_IE_EN        HAL_BIT(1)
#define LCH_IE_BLOCK_DONE_IE_DIS       0
#define LCH_IE_SRC_BTRANS_DONE_IE_MASK HAL_BIT(2)
#define LCH_IE_SRC_BTRANS_DONE_IE_EN   HAL_BIT(2)
#define LCH_IE_SRC_BTRANS_DONE_IE_DIS  0
#define LCH_IE_DST_BTRANS_DONE_IE_MASK HAL_BIT(3)
#define LCH_IE_DST_BTRANS_DONE_IE_EN   HAL_BIT(3)
#define LCH_IE_DST_BTRANS_DONE_IE_DIS  0
#define LCH_IE_SRC_STRANS_DONE_IE_MASK HAL_BIT(4)
#define LCH_IE_SRC_STRANS_DONE_IE_EN   HAL_BIT(4)
#define LCH_IE_SRC_STRANS_DONE_IE_DIS  0
#define LCH_IE_DST_STRANS_DONE_IE_MASK HAL_BIT(5)
#define LCH_IE_DST_STRANS_DONE_IE_EN   HAL_BIT(5)
#define LCH_IE_DST_STRANS_DONE_IE_DIS  0
#define LCH_IE_SRC_RD_ERR_IE_MASK      HAL_BIT(6)
#define LCH_IE_SRC_RD_ERR_IE_EN        HAL_BIT(6)
#define LCH_IE_SRC_RD_ERR_IE_DIS       0
#define LCH_IE_DST_WR_ERR_IE_MASK      HAL_BIT(7)
#define LCH_IE_DST_WR_ERR_IE_EN        HAL_BIT(7)
#define LCH_IE_DST_WR_ERR_IE_DIS       0
#define LCH_IE_CMD_RD_ERR_IE_MASK      HAL_BIT(8)
#define LCH_IE_CMD_RD_ERR_IE_EN        HAL_BIT(8)
#define LCH_IE_CMD_RD_ERR_IE_DIS       0
#define LCH_IE_CMD_WR_ERR_IE_MASK      HAL_BIT(9)
#define LCH_IE_CMD_WR_ERR_IE_EN        HAL_BIT(9)
#define LCH_IE_CMD_WR_ERR_IE_DIS       0
#define LCH_IE_LLI_RD_ERR_IE_MASK      HAL_BIT(10)
#define LCH_IE_LLI_RD_ERR_IE_EN        HAL_BIT(10)
#define LCH_IE_LLI_RD_ERR_IE_DIS       0
#define LCH_IE_LLI_INVALID_IE_MASK     HAL_BIT(11)
#define LCH_IE_LLI_INVALID_IE_EN       HAL_BIT(11)
#define LCH_IE_LLI_INVALID_IE_DIS      0
#define LCH_IE_LLI_WAIT_IE_MASK        HAL_BIT(12)
#define LCH_IE_LLI_WAIT_IE_EN          HAL_BIT(12)
#define LCH_IE_LLI_WAIT_IE_DIS         0

/* LCH_DBGS0 */
#define LCH_DBGS0_DMA_CS(v)        HAL_GENVAL(v, 3, 0)
#define LCH_DBGS0_DMA_CS_IDLE      0
#define LCH_DBGS0_DMA_CS_WFE       1
#define LCH_DBGS0_DMA_CS_BLK_START 2
#define LCH_DBGS0_DMA_CS_PERI_WAIT 3
#define LCH_DBGS0_DMA_CS_BIND      4
#define LCH_DBGS0_DMA_CS_TRANS     5
#define LCH_DBGS0_DMA_CS_REL       6
#define LCH_DBGS0_DMA_CS_PERI_ACK  7
#define LCH_DBGS0_DMA_CS_PERI_FNSH 8
#define LCH_DBGS0_DMA_CS_SEV       9
#define LCH_DBGS0_DMA_CS_BLK_DONE  10
#define LCH_DBGS0_DMA_CS_SUSPD     11
#define LCH_DBGS0_DMA_CS_ERR       12
#define LCH_DBGS0_DMA_CS_DONE      13
#define LCH_DBGS0_BIND_VLD         HAL_BIT(11)
#define LCH_DBGS0_BIND_PIDX(v)     HAL_GENVAL(v, 15, 12)

/* LCH_DBGC0 */
#define LCH_DBGC0_SOFT_SEV HAL_BIT(24)

/* LCH_LLI_CNT */
#define LCH_LLI_CNT(v) HAL_GENVAL(v, 15, 0)

/* CMD Entry Memory Structure Define */
/* TRF_CTL0 */
#define TRF_CTL0_LLI_VALID_MASK HAL_BIT(0)
#define TRF_CTL0_LLI_VALID      HAL_BIT(0)
#define TRF_CTL0_LLI_INVALID    0
#define TRF_CTL0_LLI_LAST_MASK  HAL_BIT(1)
#define TRF_CTL0_LLI_LAST       HAL_BIT(1)
#define TRF_CTL0_LLI_WAIT_MASK  HAL_BIT(2)
#define TRF_CTL0_LLI_WAIT_EN    HAL_BIT(2)
#define TRF_CTL0_IOC_MASK       HAL_BIT(3)
#define TRF_CTL0_IOC_EN         HAL_BIT(3)
#define TRF_CTL0_CNT_CLR        HAL_BIT(4)
#define TRF_CTL0_MSIZE_MASK     HAL_GENMASK(31, 15)
#define TRF_CTL0_MSIZE(x)       ((x) << 15)

/* TRF_CTL1 */
#define TRF_CTL1_ARBURST_MASK  HAL_BIT(0)
#define TRF_CTL1_ARBURST_INCR  HAL_BIT(0)
#define TRF_CTL1_ARBURST_FIXED 0
#define TRF_CTL1_ARSIZE_MASK   HAL_GENMASK(4, 2)
#define TRF_CTL1_ARSIZE(x)     ((x) << 2)
#define TRF_CTL1_ARLEN_MASK    HAL_GENMASK(10, 5)
#define TRF_CTL1_ARLEN(x)      ((x - 1) << 5)
#define TRF_CTL1_AROSR_MASK    HAL_GENMASK(14, 11)
#define TRF_CTL1_AROSR(x)      ((x) << 11)
#define TRF_CTL1_AWBURST_MASK  HAL_BIT(16)
#define TRF_CTL1_AWBURST_INCR  HAL_BIT(16)
#define TRF_CTL1_AWBURST_FIXED 0
#define TRF_CTL1_AWSIZE_MASK   HAL_GENMASK(20, 18)
#define TRF_CTL1_AWSIZE(x)     ((x) << 18)
#define TRF_CTL1_AWLEN_MASK    HAL_GENMASK(26, 21)
#define TRF_CTL1_AWLEN(x)      ((x - 1) << 21)
#define TRF_CTL1_AWOSR_MASK    HAL_GENMASK(30, 27)
#define TRF_CTL1_AWOSR(x)      ((x) << 27)

/* BLOCK_TS */
#define BLOCK_TS_MASK HAL_GENMASK(24, 0)
#define BLOCK_TS(x)   ((x) & HAL_GENMASK(24, 0))
#define BLOCK_ON      HAL_BIT(31)

/* TRF_CFG */
#define TRF_CFG_SRC_MT_MASK       HAL_GENMASK(1, 0)
#define TRF_CFG_SRC_MT(x)         ((x) << 0)
#define TRF_CFG_DST_MT_MASK       HAL_GENMASK(5, 4)
#define TRF_CFG_DST_MT(x)         ((x) << 4)
#define TRF_CFG_TT_FC_MASK        HAL_GENMASK(9, 8)
#define TRF_CFG_TT_FC(x)          ((x) << 8)
#define TRF_CFG_STRIDE_EN_MASK    HAL_BIT(12)
#define TRF_CFG_STRIDE_EN         HAL_BIT(12)
#define TRF_CFG_STRIDE_DIS        0
#define TRF_CFG_STRIDE_MODE_MASK  HAL_GENMASK(14, 13)
#define TRF_CFG_STRIDE_MODE_TRANS (0 << 13)
#define TRF_CFG_STRIDE_MODE_SRC   (1 << 13)
#define TRF_CFG_STRIDE_MODE_DST   (2 << 13)

/* BLOCK_CS */
#define BLOCK_CS_MASK HAL_GENMASK(24, 0)
#define BLOCK_CS(x)   ((x) & HAL_GENMASK(24, 0))

/* STRIDE_CH */
#define STRIDE_CH_SIZE_MASK HAL_GENMASK(11, 8)
#define STRIDE_CH_SIZE(x)   ((x) << 8)
#define STRIDE_CH_NUM_MASK  HAL_GENMASK(7, 0)
#define STRIDE_CH_NUM(x)    ((x) << 0)

/* STRIDE_INC */
#define STRIDE_INC_MASK HAL_GENMASK(23, 0)
#define STRIDE_INC(x)   ((x) << 0)

#define RKDMA_CTL0(msize)       (TRF_CTL0_LLI_VALID | TRF_CTL0_MSIZE(msize))
#define RKDMA_CTL1(bLen, bSize) ({                                     \
        uint8_t len = (bLen > RKDMA_MAXBURST) ? RKDMA_MAXBURST : bLen; \
        (TRF_CTL1_AROSR(4) | TRF_CTL1_AWOSR(4)                         \
         | TRF_CTL1_ARLEN(len) | TRF_CTL1_AWLEN(len)                   \
         | TRF_CTL1_ARSIZE(bSize) | TRF_CTL1_AWSIZE(bSize));           \
        })

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

__STATIC_INLINE uint64_t HAL_RKDMA_ToDmaAddr(struct HAL_RKDMA_CHAN *ch, uintptr_t memAddr)
{
    if (ch->toDmaAddrFunc) {
        return ch->toDmaAddrFunc(memAddr);
    }

    return memAddr;
}

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup RKDMA_Exported_Functions_Group2 State and Errors Functions

 This section provides functions allowing to get the status of the module:

 *  @{
 */

/** @} */

/** @defgroup RKDMA_Exported_Functions_Group4 Init and DeInit Functions

 This section provides functions allowing to init and deinit the module:

 *  @{
 */

/**
 * @brief Initializes dma.
 *
 * @param pReg: the handle of DMA_REG.
 *
 * @return
 *        - HAL_OK on success.
 *        - HAL_ERROR on fail.
 */
HAL_Status HAL_RKDMA_Init(struct DMA_REG *pReg)
{
    HAL_ASSERT(IS_DMA_INSTANCE(pReg));

    WRITE_REG(pReg->DMAC_CFG, CMN_CFG_EN | CMN_CFG_IE_EN);
    WRITE_REG(pReg->DMAC_DYNCTL, 0xffffffff);
    WRITE_REG(pReg->DMAC_IS0, 0xffffffff);
    WRITE_REG(pReg->DMAC_IS1, 0xffffffff);
    WRITE_REG(pReg->DMAC_PCH_EN, 0xffffffff);

    return HAL_OK;
}

/**
 * @brief DeInitializes dma.
 *
 * @param pReg: the handle of DMA_REG.
 *
 * @return
 *        - HAL_OK on success.
 *        - HAL_ERROR on fail.
 */
HAL_Status HAL_RKDMA_DeInit(struct DMA_REG *pReg)
{
    HAL_ASSERT(IS_DMA_INSTANCE(pReg));

    return HAL_OK;
}

/** @} */

/** @defgroup RKDMA_Exported_Functions_Group3 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief Start to run the dma chan.
 *
 * @param ch: the handle of dma chan.
 *
 * @return
 *        - HAL_OK on success
 *        - HAL_BUSY if chan is busy
 *        - HAL_ERROR on other failures
 */
HAL_Status HAL_RKDMA_Start(struct HAL_RKDMA_CHAN *ch)
{
    uint64_t p;

    HAL_ASSERT(ch);

    if (READ_REG(ch->lch->LCH_CTL0)) {
        HAL_DBG_ERR("dmach-%p: %s: busy\n", ch->lch, __func__);

        return HAL_BUSY;
    }

    p = HAL_RKDMA_ToDmaAddr(ch, (uintptr_t)ch->lli);
    ch->cmd.lli.llpNxt = HAL_LOWER_32_BITS(p);
    ch->cmd.lli.llpNxtHigh = HAL_UPPER_32_BITS(p);
    ch->cmd.lli.sar = ch->lli[0].sar;
    ch->cmd.lli.dar = ch->lli[0].dar;
    ch->cmd.lli.sarHigh = ch->lli[0].sarHigh;
    ch->cmd.lli.darHigh = ch->lli[0].darHigh;
    ch->cmd.trfCfg = TRF_CFG_TT_FC(ch->dir) |
                     TRF_CFG_DST_MT(DMA_MT_TRANSFER_LINK_LIST) |
                     TRF_CFG_SRC_MT(DMA_MT_TRANSFER_LINK_LIST);

    if (ch->cmd.strideInc) {
        ch->cmd.trfCfg |= TRF_CFG_STRIDE_EN | TRF_CFG_STRIDE_MODE_TRANS;
    }

    WRITE_REG(ch->lch->LCH_CTL0, LCH_CTL0_CH_EN);

    if (ch->flag & DMA_XFER_NO_IRQ) {
        WRITE_REG(ch->lch->LCH_IE, 0x0);
    } else if (ch->flag & DMA_XFER_CYCLIC) {
        WRITE_REG(ch->lch->LCH_IE, LCH_IE_BLOCK_DONE_IE_EN);
    } else {
        WRITE_REG(ch->lch->LCH_IE, LCH_IE_DMA_DONE_IE_EN);
    }

    HAL_ASSERT(HAL_IS_CACHELINE_ALIGNED(&ch->cmd));
    HAL_DCACHE_CleanByRange((uintptr_t)&ch->cmd, sizeof(ch->cmd));

    p = HAL_RKDMA_ToDmaAddr(ch, (uintptr_t)&ch->cmd);
    WRITE_REG(ch->lch->LCH_CMDBA, HAL_LOWER_32_BITS(p));
    WRITE_REG(ch->lch->LCH_CMDBA_HIGH, HAL_UPPER_32_BITS(p));

    WRITE_REG(ch->lch->LCH_TRF_CMD,
              LCH_TRF_CMD_DST_MT(DMA_MT_TRANSFER_LINK_LIST) |
              LCH_TRF_CMD_SRC_MT(DMA_MT_TRANSFER_LINK_LIST) |
              LCH_TRF_CMD_TT_FC(ch->dir) | LCH_TRF_CMD_DMA_START);

    return HAL_OK;
}

/**
 * @brief Stop the dma chan.
 *
 * @param ch: the handle of dma chan.
 *
 * @return
 *        - HAL_OK on success
 *        - HAL_ERROR on other failures
 */
HAL_Status HAL_RKDMA_Stop(struct HAL_RKDMA_CHAN *ch)
{
    HAL_ASSERT(ch);

    WRITE_REG(ch->lch->LCH_CTL0, LCH_CTL0_CH_DIS);
    WRITE_REG(ch->lch->LCH_IE, 0x0);
    WRITE_REG(ch->lch->LCH_IS, READ_REG(ch->lch->LCH_IS));

    return HAL_OK;
}

/**
 * @brief dma per-ch IrqHandler
 *
 * @param ch: the handle of dma chan.
 *
 * @return raw irq status
 */
uint32_t HAL_RKDMA_IrqHandler(struct HAL_RKDMA_CHAN *ch)
{
    uint32_t status = 0;

    HAL_ASSERT(ch);

    status = READ_REG(ch->lch->LCH_IS);

    WRITE_REG(ch->lch->LCH_IS, status);

    return status;
}

/**
 * @brief dma shared IrqHandler
 *
 * @param pReg: the handle of dma.
 *
 * @return raw irq status
 */
uint64_t HAL_RKDMA_SharedIrqHandler(struct DMA_REG *pReg)
{
    uint32_t is0, is1, i, max;
    uint64_t is, raw;

    HAL_ASSERT(IS_DMA_INSTANCE(pReg));

    max = HAL_ARRAY_SIZE(pReg->LCH);
    is0 = READ_REG(pReg->DMAC_IS0) & READ_REG(pReg->DMAC_IE0);
    is1 = READ_REG(pReg->DMAC_IS1) & READ_REG(pReg->DMAC_IE1);

    raw = (uint64_t)is1 << 32 | is0;
    is = raw;

    while (is) {
        i = __builtin_ffsll(is) - 1;
        is &= ~HAL_BIT64(i);
        if (i >= max) {
            break;
        }
        WRITE_REG(pReg->LCH[i].LCH_IS, READ_REG(pReg->LCH[i].LCH_IS));
    }

    WRITE_REG(pReg->DMAC_IS0, is0);
    WRITE_REG(pReg->DMAC_IS1, is1);

    return raw;
}

HAL_Status HAL_RKDMA_EnableSharedIrq(struct DMA_REG *pReg, uint64_t irqBits)
{
#ifdef DMA_DMAC_IE0_OFFSET
    WRITE_REG(pReg->DMAC_IE0, READ_REG(pReg->DMAC_IE0) | HAL_LOWER_32_BITS(irqBits));
    WRITE_REG(pReg->DMAC_IE1, READ_REG(pReg->DMAC_IE1) | HAL_UPPER_32_BITS(irqBits));
#endif

    return HAL_OK;
}

HAL_Status HAL_RKDMA_Prepare(struct HAL_RKDMA_CHAN *ch, struct HAL_RKDMA_CONFIG *cfg)
{
    struct DMA_LLI *lli, *cur, *last = NULL;
    uint32_t ctl0, ctl1, lliCnt, lliBytes;
    uint64_t p;
    uintptr_t sar, dar;
    int msize, i;

    HAL_ASSERT(ch);
    HAL_ASSERT(cfg);
    HAL_ASSERT(cfg->lli);
    HAL_ASSERT(cfg->lliCnt);
    HAL_ASSERT((cfg->brstLen * cfg->brstSz) != 0);

    lli = cfg->lli;
    lliCnt = cfg->lliCnt;
    lliBytes = cfg->lliBytes;
    sar = cfg->sar;
    dar = cfg->dar;

    memset(lli, 0x0, sizeof(*lli) * lliCnt);

    ch->dir = cfg->dir;
    ch->flag = cfg->flag;
    ch->lli = lli;
    ch->callback = cfg->callback;
    ch->cparam = cfg->cparam;

    msize = cfg->dir == DMA_MEM_TO_MEM ? 0 : cfg->brstLen * cfg->brstSz;

    ctl0 = RKDMA_CTL0(msize);
    ctl1 = RKDMA_CTL1(cfg->brstLen, __builtin_ffs(cfg->brstSz) - 1);
    if (ch->flag & DMA_XFER_CYCLIC) {
        ctl0 |= TRF_CTL0_IOC_EN;
    }

    if (ch->cmd.strideInc) {
        lliBytes = (cfg->lliBytes / msize) * (msize + ch->cmd.strideInc);
    }

    for (i = 0; i < lliCnt; i++) {
        cur = &lli[i];
        cur->blockTs = cfg->lliBytes;

        switch (cfg->dir) {
        case DMA_MEM_TO_MEM:
            ctl1 |= TRF_CTL1_ARBURST_INCR | TRF_CTL1_AWBURST_INCR;

            cur->sar = HAL_LOWER_32_BITS(sar + (i * lliBytes));
            cur->dar = HAL_LOWER_32_BITS(dar + (i * lliBytes));
            cur->sarHigh = HAL_UPPER_32_BITS(sar + (i * lliBytes));
            cur->darHigh = HAL_UPPER_32_BITS(dar + (i * lliBytes));
            break;
        case DMA_MEM_TO_DEV:
            ctl1 |= TRF_CTL1_ARBURST_INCR | TRF_CTL1_AWBURST_FIXED;

            cur->sar = HAL_LOWER_32_BITS(sar + (i * lliBytes));
            cur->dar = HAL_LOWER_32_BITS(dar);
            cur->sarHigh = HAL_UPPER_32_BITS(sar + (i * lliBytes));
            cur->darHigh = HAL_UPPER_32_BITS(dar);
            break;
        case DMA_DEV_TO_MEM:
            ctl1 |= TRF_CTL1_ARBURST_FIXED | TRF_CTL1_AWBURST_INCR;

            cur->sar = HAL_LOWER_32_BITS(sar);
            cur->dar = HAL_LOWER_32_BITS(dar + (i * lliBytes));
            cur->sarHigh = HAL_UPPER_32_BITS(sar);
            cur->darHigh = HAL_UPPER_32_BITS(dar + (i * lliBytes));
            break;

        default:
            break;
        }

        cur->trfCtl0 = ctl0;
        cur->trfCtl1 = ctl1;

        if (last) {
            p = HAL_RKDMA_ToDmaAddr(ch, (uintptr_t)cur);
            last->llpNxt = HAL_LOWER_32_BITS(p);
            last->llpNxtHigh = HAL_UPPER_32_BITS(p);
        }

        last = cur;
    }

    if (ch->flag & DMA_XFER_CYCLIC) {
        p = HAL_RKDMA_ToDmaAddr(ch, (uintptr_t)&lli[0]);
        last->llpNxt = HAL_LOWER_32_BITS(p);
        last->llpNxtHigh = HAL_UPPER_32_BITS(p);
    } else {
        last->trfCtl0 |= TRF_CTL0_LLI_LAST;
    }

    HAL_ASSERT(HAL_IS_CACHELINE_ALIGNED(lli));
    HAL_DCACHE_CleanByRange((uintptr_t)lli, sizeof(*lli) * lliCnt);

    return HAL_OK;
}

/**
 * @brief get the position
 *
 * @param ch: the handle of struct HAL_RKDMA_CHAN.
 *
 * @return the position releated to the buf base.
 * @note currently, it is used for continuous buffer.
 */
uint64_t HAL_RKDMA_GetPosition(struct HAL_RKDMA_CHAN *ch)
{
    uint64_t base, cur;

    HAL_DCACHE_InvalidateByRange((uintptr_t)&ch->cmd, sizeof(ch->cmd));

    if (ch->dir == DMA_MEM_TO_DEV) {
        base = RK_DMA_ADDR64(ch->lli[0].sarHigh, ch->lli[0].sar);
        cur = RK_DMA_ADDR64(ch->cmd.lli.sarHigh, ch->cmd.lli.sar);
    } else {
        base = RK_DMA_ADDR64(ch->lli[0].darHigh, ch->lli[0].dar);
        cur = RK_DMA_ADDR64(ch->cmd.lli.darHigh, ch->cmd.lli.dar);
    }

    return (cur - base);
}

/**
 * @brief get the max buswidth
 *
 * @param pReg: the handle of DMA_REG.
 *
 * @return the max buswidth (bytes).
 */
uint32_t HAL_RKDMA_GetMaxBusWidth(struct DMA_REG *pReg)
{
    HAL_ASSERT(IS_DMA_INSTANCE(pReg));

    return CMN_AXI_SIZE(READ_REG(pReg->DMAC_CAP1));
}

/**
 * @brief get the max burst
 *
 * @param pReg: the handle of DMA_REG.
 *
 * @return the max burst.
 */
uint32_t HAL_RKDMA_GetMaxBurst(struct DMA_REG *pReg)
{
    HAL_ASSERT(IS_DMA_INSTANCE(pReg));

    return CMN_AXI_LEN(READ_REG(pReg->DMAC_CAP1));
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_RKDMA_MODULE_ENABLED */
