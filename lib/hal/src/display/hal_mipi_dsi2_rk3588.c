/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_MIPI_DSI2_MODULE_ENABLED) && (defined(SOC_RK3588) || defined(SOC_RK3576))

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup MIPI_DSI2
 *  @{
 */

/** @defgroup MIPI_DSI2_How_To_Use How To Use
 *  @{
 @} */

/** @defgroup MIPI_DSI2_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#ifndef GENMASK
#define GENMASK(h, l) \
  (((~0UL) - (1UL << (l)) + 1) & (~0UL >> (32 - 1 - (h))))
#endif

#ifndef UPDATE
#define UPDATE(v, h, l) ((unsigned int)((v) << (l)) & GENMASK((h), (l)))
#endif

#ifndef BIT
#define BIT(nr) (1UL << (nr))
#endif

/* DSI2_PWR_UP              0x000c */
#define RESET          0
#define POWER_UP       BIT(0)
#define CMD_TX_MODE(x) UPDATE(x,  24,  24)
/* DSI2_SOFT_RESET          0x0010 */
#define SYS_RSTN BIT(2)
#define PHY_RSTN BIT(1)
#define IPI_RSTN BIT(0)
/* DSI2_CORE_STATUS         0x0020 */
#define PRI_RD_DATA_AVAIL    BIT(26)
#define PRI_FIFOS_NOT_EMPTY  BIT(25)
#define PRI_BUSY             BIT(24)
#define CRI_RD_DATA_AVAIL    BIT(18)
#define CRT_FIFOS_NOT_EMPTY  BIT(17)
#define CRI_BUSY             BIT(16)
#define IPI_FIFOS_NOT_EMPTY  BIT(9)
#define IPI_BUSY             BIT(8)
#define CORE_FIFOS_NOT_EMPTY BIT(1)
#define CORE_BUSY            BIT(0)
/* MANUAL_MODE_CFG          0x0024 */
#define MANUAL_MODE_EN BIT(0)
/* DSI2_TIMEOUT_HSTX_CFG        0x0048 */
#define TO_HSTX(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_HSTXRDY_CFG     0x004c */
#define TO_HSTXRDY(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_LPRX_CFG        0x0050 */
#define TO_LPRXRDY(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_LPTXRDY_CFG     0x0054 */
#define TO_LPTXRDY(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_LPTXTRIG_CFG        0x0058 */
#define TO_LPTXTRIG(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_LPTXULPS_CFG        0x005c */
#define TO_LPTXULPS(x) UPDATE(x, 15, 0)
/* DSI2_TIMEOUT_BTA_CFG         0x60 */
#define TO_BTA(x) UPDATE(x, 15, 0)
/* DSI2_PHY_MODE_CFG            0x0100 */
#define PPI_WIDTH(x) UPDATE(x, 9, 8)
#define PHY_LANES(x) UPDATE(x - 1, 5, 4)
#define PHY_TYPE(x)  UPDATE(x, 0, 0)
/* DSI2_PHY_CLK_CFG         0X0104 */
#define PHY_LPTX_CLK_MASK   GENMASK(12, 8)
#define PHY_LPTX_CLK_DIV(x) UPDATE(x, 12, 8)
#define CLK_TYPE_MASK       BIT(0)
#define NON_CONTINUOUS_CLK  BIT(0)
#define CONTIUOUS_CLK       0
/* DSI2_PHY_LP2HS_MAN_CFG       0x010c */
#define PHY_LP2HS_TIME(x) UPDATE(x, 28, 0)
/* DSI2_PHY_HS2LP_MAN_CFG       0x0114 */
#define PHY_HS2LP_TIME(x) UPDATE(x, 28, 0)
/* DSI2_PHY_MAX_RD_T_MAN_CFG        0x011c */
#define PHY_MAX_RD_TIME(x) UPDATE(x, 26, 0)
/* DSI2_PHY_ESC_CMD_T_MAN_CFG       0x0124 */
#define PHY_ESC_CMD_TIME(x) UPDATE(x, 28, 0)
/* DSI2_PHY_ESC_BYTE_T_MAN_CFG      0x012c */
#define PHY_ESC_BYTE_TIME(x) UPDATE(x, 28, 0)

/* DSI2_PHY_IPI_RATIO_MAN_CFG       0x0134 */
#define PHY_IPI_RATIO(x) UPDATE(x, 21, 0)
/* DSI2_PHY_SYS_RATIO_MAN_CFG       0x013C */
#define PHY_SYS_RATIO(x) UPDATE(x, 16, 0)

/* DSI2_DSI_GENERAL_CFG         0x0200 */
#define BTA_EN     BIT(1)
#define EOTP_TX_EN BIT(0)
/* DSI2_DSI_VCID_CFG            0x0204 */
#define TX_VCID(x) UPDATE(x, 1, 0)
/* DSI2_DSI_SCRAMBLING_CFG      0x0208 */
#define SCRAMBLING_SEED(x) UPDATE(x, 31, 16)
#define SCRAMBLING_EN      BIT(0)
/* DSI2_DSI_VID_TX_CFG          0x020c */
#define LPDT_DISPLAY_CMD_EN BIT(20)
#define BLK_VFP_HS_EN       BIT(14)
#define BLK_VBP_HS_EN       BIT(13)
#define BLK_VSA_HS_EN       BIT(12)
#define BLK_HFP_HS_EN       BIT(6)
#define BLK_HBP_HS_EN       BIT(5)
#define BLK_HSA_HS_EN       BIT(4)
#define VID_MODE_TYPE(x)    UPDATE(x, 1, 0)
/* DSI2_CRI_TX_HDR          0x02c0 */
#define CMD_TX_MODE(x) UPDATE(x, 24, 24)

/* DSI2_IPI_COLOR_MAN_CFG       0x0300 */
#define IPI_DEPTH(x)         UPDATE(x, 7, 4)
#define IPI_DEPTH_5_6_5_BITS 0x02
#define IPI_DEPTH_6_BITS     0x03
#define IPI_DEPTH_8_BITS     0x05
#define IPI_DEPTH_10_BITS    0x06
#define IPI_FORMAT(x)        UPDATE(x, 3, 0)
#define IPI_FORMAT_RGB       0x0
#define IPI_FORMAT_DSC       0x0b
/* DSI2_IPI_VID_HSA_MAN_CFG     0x0304 */
#define VID_HSA_TIME(x) UPDATE(x, 29, 0)
/* DSI2_IPI_VID_HBP_MAN_CFG     0x030c */
#define VID_HBP_TIME(x) UPDATE(x, 29, 0)
/* DSI2_IPI_VID_HACT_MAN_CFG        0x0314 */
#define VID_HACT_TIME(x) UPDATE(x, 29, 0)
/* DSI2_IPI_VID_HLINE_MAN_CFG       0x031c */
#define VID_HLINE_TIME(x) UPDATE(x, 29, 0)
/* DSI2_IPI_VID_VSA_MAN_CFG     0x0324 */
#define VID_VSA_LINES(x) UPDATE(x, 9, 0)
/* DSI2_IPI_VID_VBP_MAN_CFG     0X032C */
#define VID_VBP_LINES(x) UPDATE(x, 9, 0)
/* DSI2_IPI_VID_VACT_MAN_CFG        0X0334 */
#define VID_VACT_LINES(x) UPDATE(x, 13, 0)
/* DSI2_IPI_VID_VFP_MAN_CFG     0X033C */
#define VID_VFP_LINES(x) UPDATE(x, 9, 0)
/* DSI2_IPI_PIX_PKT_CFG         0x0344 */
#define MAX_PIX_PKT(x) UPDATE(x, 15, 0)

#define KHZ_PER_HZ                1000U
#define USEC_PER_MSEC             1000U
#define USEC_PER_SEC              1000000ULL
#define MODE_STATUS_TIMEOUT_US    10 * USEC_PER_MSEC
#define CMD_PKT_STATUS_TIMEOUT_US 20 * USEC_PER_MSEC

#define GRF_IPI_COLOR_DEPTH_MSK GENMASK(11, 8)
#define GRF_IPI_FORMAT_MSK      GENMASK(7,  4)
#define GRF_IPI_COLOR_DEPTH(x)  UPDATE(x, 11, 8)
#define GRF_IPI_FORMAT(x)       UPDATE(x, 7, 4)

#define HAL_DSI2READPOLLTIMEOUT(ops, val, cond, timeoutUs, args...) \
({                                                                  \
    uint8_t i;                                                      \
    uint8_t delayCount =  timeoutUs / USEC_PER_MSEC;                \
    for (i = 0; i < delayCount; i++) {                              \
        HAL_DelayUs(USEC_PER_MSEC);                                 \
        val = ops(args);                                            \
        if (cond)                                                   \
            break;                                                  \
    }                                                               \
    cond ? HAL_OK : HAL_TIMEOUT;                                    \
})

#define DSI2_READL(reg) \
({                      \
    READ_REG(reg);      \
})

#define DSI2_WRITEL(reg, val) \
({                            \
    WRITE_REG(reg, val);      \
})

#define DSI2_UPDATE_BITS(reg, mask, val) \
({                                       \
    uint32_t tmp = READ_REG(reg);        \
    tmp &= ~mask;                        \
    tmp |= val;                          \
    WRITE_REG(reg, tmp);                 \
})

#define GRF_FIELD_UPDATE_BITS(reg, mask, val) \
({                                            \
    uint32_t tmp = READ_REG(reg);             \
    tmp &= ~mask;                             \
    tmp |= mask << 16 | val;                  \
    WRITE_REG(reg, tmp);                      \
})

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/********************* Public Function Definition ***************************/
/**
 * @brief  MIPI DSI2 Cri Fifo Wait Available.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval HAL_Status.
 */
HAL_Status HAL_MIPI_DSI2_CriFifoWaitAvail(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;
    uint32_t sts, mask;
    HAL_Status ret;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    mask = CRI_BUSY | CRT_FIFOS_NOT_EMPTY;

    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, sts, !(sts & mask),
                                  CMD_PKT_STATUS_TIMEOUT_US, pReg->CORE_STATUS);
    if (ret) {
        HAL_DBG_ERR("command interface is busy\n");
    }

    return ret;
}

/**
 * @brief  MIPI DSI2 Read CRI RX HDR.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  pDSITX: pointer to a uint8_t structure.
 * @retval int.
 */
int HAL_MIPI_DSI2_ReadCriRxHdr(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t *val)
{
    struct DSI_REG *pReg;
    uint32_t sts;
    HAL_Status ret;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, sts, sts & CRI_RD_DATA_AVAIL,
                                  50 * USEC_PER_MSEC, pReg->CORE_STATUS);
    if (ret) {
        HAL_DBG_ERR("CRI has no available read data\n");

        return HAL_TIMEOUT;
    }

    *val = DSI2_READL(pReg->CRI_RX_HDR);

    return 0;
}

/**
 * @brief  MIPI DSI2 Read CRI RX PLD.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  pDSITX: pointer to a uint8_t structure.
 * @retval int.
 */
int HAL_MIPI_DSI2_ReadCriRxPld(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t *val)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    *val = DSI2_READL(pReg->CRI_RX_PLD);

    return 0;
}

/**
 * @brief  MIPI DSI2 Write CRI TX HDR.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  pDSITX: pointer to a uint8_t structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_WriteCriTxHdr(struct MIPI_DSI2_HANDLE *pDSITX, bool lp, uint32_t val)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->CRI_TX_HDR, CMD_TX_MODE(lp ? 1 : 0) | val);
}

/**
 * @brief  MIPI DSI2 Write CRI TX PLD.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  pDSITX: pointer to a uint8_t structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_WriteCriTxPld(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t val)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->CRI_TX_PLD, val);
}

void HAL_MIPI_DSI2_VidTxCfgLpdtDisplayCmdEm(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_UPDATE_BITS(pReg->DSI_VID_TX_CFG, DSI_DSI_VID_TX_CFG_LPDT_DISPLAY_CMD_EN_MASK,
                     enable ? LPDT_DISPLAY_CMD_EN : 0);
}

/**
 * @brief  DSI2 Host Soft Reset Assert.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostSoftRstAssert(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_WRITEL(pReg->SOFT_RESET, 0x0);
}

/**
 * @brief  DSI2 Host Soft Reset Dessert.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostSoftRstDessert(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_WRITEL(pReg->SOFT_RESET, SYS_RSTN | PHY_RSTN | IPI_RSTN);
}

/**
 * @brief  DSI2 HOST POWER UP.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostPowerUp(struct MIPI_DSI2_HANDLE *pDSITX, bool on)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    if (!on) {
        DSI2_WRITEL(pReg->PWR_UP, RESET);
    } else {
        DSI2_WRITEL(pReg->PWR_UP, POWER_UP);
    }
}

/**
 * @brief  DSI2 Host Manual Mode Enable.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostManualModeEnable(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;

    if (pDSITX->autoCalcMode) {
        return;
    }

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_WRITEL(pReg->MANUAL_MODE_CFG, MANUAL_MODE_EN);
}

/**
 * @brief  DSI2 HOST OPTION SET.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostOptionSet(struct MIPI_DSI2_HANDLE *pDSITX,
                                 bool eotp_en,
                                 uint8_t channel)
{
    struct DSI_REG *pReg;
    uint32_t val;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    val = BTA_EN | EOTP_TX_EN;
    if (eotp_en) {
        val &= ~EOTP_TX_EN;
    }

    DSI2_WRITEL(pReg->DSI_GENERAL_CFG, val);
    DSI2_WRITEL(pReg->DSI_VCID_CFG, TX_VCID(channel));
}

/**
 * @brief  DSI2 HOST IRQ ENABLE.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_IrqEnable(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;

    if (enable) {
        DSI2_WRITEL(pReg->INT_MASK_PHY, 0x1);
        DSI2_WRITEL(pReg->INT_MASK_TO, 0xf);
        DSI2_WRITEL(pReg->INT_MASK_ACK, 0x1);
        DSI2_WRITEL(pReg->INT_MASK_IPI, 0x1);
        DSI2_WRITEL(pReg->INT_MASK_FIFO, 0x1);
        DSI2_WRITEL(pReg->INT_MASK_PRI, 0x1);
        DSI2_WRITEL(pReg->INT_MASK_CRI, 0x1);
    } else {
        DSI2_WRITEL(pReg->INT_MASK_PHY, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_TO, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_ACK, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_IPI, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_FIFO, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_PRI, 0x0);
        DSI2_WRITEL(pReg->INT_MASK_CRI, 0x0);
    }
}

/**
 * @brief  DSI2 HOST SET CMD MODE.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetCmdMode(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;
    uint32_t sts;
    int ret;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_WRITEL(pReg->MODE_CTRL, COMMAND_MODE);
    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, sts, (sts == COMMAND_MODE),
                                  MODE_STATUS_TIMEOUT_US, pReg->MODE_STATUS);
    if (ret) {
        HAL_DBG_ERR("failed to enter cmd mode");
    }
}

/**
 * @brief  DSI2 HOST IPI PKT CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_IpiPixPktCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t val)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    DSI2_WRITEL(pReg->IPI_PIX_PKT_CFG, MAX_PIX_PKT(val));
}

/**
 * @brief  DSI2 HOST IPI PKT CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_IpiColorCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t color_depth, bool dsc_enable)
{
    struct DSI_REG *pReg;
    struct VO0_GRF_REG *pGrfReg;
    uint32_t val;

    HAL_ASSERT(pDSITX != NULL);

    pReg = pDSITX->pReg;
    pGrfReg = pDSITX->pGrfReg;

    val = IPI_DEPTH(color_depth) |
          IPI_FORMAT(dsc_enable ? IPI_FORMAT_DSC : IPI_FORMAT_RGB);
    DSI2_WRITEL(pReg->IPI_COLOR_MAN_CFG, val);
    GRF_FIELD_UPDATE_BITS(pGrfReg->SOC_CON10, GRF_IPI_COLOR_DEPTH_MSK, GRF_IPI_COLOR_DEPTH(color_depth));

    if (dsc_enable) {
        GRF_FIELD_UPDATE_BITS(pGrfReg->SOC_CON10, GRF_IPI_FORMAT_MSK, GRF_IPI_FORMAT(IPI_FORMAT_DSC));
    }
}

/**
 * @brief  DSI2 HOST IPI LINE CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_IpiLineCfg(struct MIPI_DSI2_HANDLE *pDSITX, struct DISPLAY_MODE_INFO *info,
                              bool video_mode, bool c_option, uint64_t lane_hs_rate)
{
    struct DSI_REG *pReg;
    uint32_t hline, hsa, hbp, hact;
    uint64_t hline_time, hsa_time, hbp_time, hact_time, tmp;
    uint64_t pixel_clk, phy_hs_clk;
    uint32_t vact, vsa, vfp, vbp;

    if (pDSITX->autoCalcMode) {
        return;
    }

    /*
     * if the controller is intended to operate in data stream mode,
     * no more steps are required.
     */
    if (!video_mode) {
        return;
    }

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    vact = info->vdisplay;
    vsa = info->vsyncEnd - info->vsyncStart;
    vfp = info->vsyncStart - info->vdisplay;
    vbp = info->vtotal - info->vsyncEnd;
    hact = info->hdisplay;
    hsa = info->hsyncEnd - info->hsyncStart;
    hbp = info->htotal - info->hsyncEnd;
    hline = info->htotal;

    pixel_clk = info->clock * KHZ_PER_HZ;
    if (c_option) {
        phy_hs_clk = lane_hs_rate * KHZ_PER_HZ / 7;
    } else {
        phy_hs_clk = lane_hs_rate * KHZ_PER_HZ / 16;
    }

    tmp = hsa * phy_hs_clk;
    hsa_time = (tmp << 16) / pixel_clk;
    DSI2_WRITEL(pReg->IPI_VID_HSA_MAN_CFG, VID_HSA_TIME(hsa_time));

    tmp = hbp * phy_hs_clk;
    hbp_time = (tmp << 16) / pixel_clk;
    DSI2_WRITEL(pReg->IPI_VID_HBP_MAN_CFG, VID_HBP_TIME(hbp_time));

    tmp = hact * phy_hs_clk;
    hact_time = (tmp << 16) / pixel_clk;
    DSI2_WRITEL(pReg->IPI_VID_HACT_MAN_CFG, VID_HACT_TIME(hact_time));

    tmp = hline * phy_hs_clk;
    hline_time = (tmp << 16) / pixel_clk;
    DSI2_WRITEL(pReg->IPI_VID_HLINE_MAN_CFG, VID_HLINE_TIME(hline_time));

    WRITE_REG(pReg->IPI_VID_VSA_MAN_CFG, VID_VSA_LINES(vsa));
    DSI2_WRITEL(pReg->IPI_VID_VBP_MAN_CFG, VID_VBP_LINES(vbp));
    DSI2_WRITEL(pReg->IPI_VID_VACT_MAN_CFG, VID_VACT_LINES(vact));
    DSI2_WRITEL(pReg->IPI_VID_VFP_MAN_CFG, VID_VFP_LINES(vfp));
}

/**
 * @brief  DSI2 Host Auto Calculation Training.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_HostAutoCalculationTraining(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;
    uint32_t mode;
    HAL_Status ret;

    if (!pDSITX->autoCalcMode) {
        return;
    }

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_UPDATE_BITS(pReg->DSI_GENERAL_CFG, BTA_EN, 0);

    DSI2_WRITEL(pReg->MODE_CTRL, AUTOCALC_MODE);
    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, mode, mode == IDLE_MODE,
                                  MODE_STATUS_TIMEOUT_US, pReg->MODE_STATUS);
    if (ret) {
        HAL_DBG_ERR("auto calculation training failed\n");
    }

    DSI2_UPDATE_BITS(pReg->DSI_GENERAL_CFG, BTA_EN, BTA_EN);
}

/**
 * @brief  DSI2 HOST Set HFP HS EN.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  enable: enable or disable.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetHfpHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (enable) {
        DSI2_UPDATE_BITS(pReg->DSI_VID_TX_CFG, BLK_HFP_HS_EN, BLK_HFP_HS_EN);
    }
}

/**
 * @brief  DSI2 HOST Set HBP HS EN.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  enable: enable or disable.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetHbpHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (enable) {
        DSI2_UPDATE_BITS(pReg->DSI_VID_TX_CFG, BLK_HBP_HS_EN, BLK_HBP_HS_EN);
    }
}

/**
 * @brief  DSI2 HOST Set HSA HS EN.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  enable: enable or disable.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetHsaHsEn(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (enable) {
        DSI2_UPDATE_BITS(pReg->DSI_VID_TX_CFG, BLK_HSA_HS_EN, BLK_HSA_HS_EN);
    }
}

/**
 * @brief  DSI2 HOST Set Video Mode.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetVidMode(struct MIPI_DSI2_HANDLE *pDSITX, uint32_t video_mode)
{
    struct DSI_REG *pReg;
    uint32_t sts;
    HAL_Status ret;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->DSI_VID_TX_CFG, video_mode);
    DSI2_WRITEL(pReg->MODE_CTRL, VIDEO_MODE);
    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, sts, sts & VIDEO_MODE,
                                  MODE_STATUS_TIMEOUT_US, pReg->MODE_STATUS);
    if (ret) {
        HAL_DBG_ERR("failed to enter video mode\n");
    }
}

/**
 * @brief  DSI2 HOST Set Data Stream Mode.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_SetDataStreamMode(struct MIPI_DSI2_HANDLE *pDSITX)
{
    struct DSI_REG *pReg;
    uint32_t mode;
    HAL_Status ret;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->MODE_CTRL, DATA_STREAM_MODE);
    ret = HAL_DSI2READPOLLTIMEOUT(DSI2_READL, mode, mode & DATA_STREAM_MODE,
                                  MODE_STATUS_TIMEOUT_US, pReg->MODE_STATUS);
    if (ret) {
        HAL_DBG_ERR("failed to enter data stream mode\n");
    }
}

/**
 * @brief  DSI2 Host Set PHY Mode.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_PhyModeCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint8_t lanes, bool c_option)
{
    struct DSI_REG *pReg;
    uint32_t val = 0;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    /* PPI width is fixed to 16 bits in DCPHY */
    val |= (uint32_t)PPI_WIDTH(PPI_WIDTH_16_BITS) | (uint32_t)PHY_LANES(lanes);
    val |= (uint32_t)PHY_TYPE(c_option ? CPHY : DPHY);
    DSI2_WRITEL(pReg->PHY_MODE_CFG, val);
}

/**
 * @brief  DSI2 Host Set CLK No Continuous.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  enable: enable or disable.
 * @retval void.
 */
void HAL_MIPI_DSI2_PhyClkSetNoContinuous(struct MIPI_DSI2_HANDLE *pDSITX, bool enable)
{
    struct DSI_REG *pReg;;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (enable) {
        DSI2_UPDATE_BITS(pReg->PHY_CLK_CFG, NON_CONTINUOUS_CLK, NON_CONTINUOUS_CLK);
    }
}

/**
 * @brief  DSI2 Host Set CLK Mode.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
void HAL_MIPI_DSI2_PhyClkModeCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t esc_clk_div)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_UPDATE_BITS(pReg->PHY_CLK_CFG, PHY_LPTX_CLK_MASK, PHY_LPTX_CLK_DIV(esc_clk_div));
}

/**
 * @brief  DSI2 Host PHY IPI RATIO CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  ratio: IPI ratio.
 * @retval void.
 */
void HAL_MIPI_DSI2_PhyIpiRatioCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t ratio)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (pDSITX->autoCalcMode) {
        return;
    }

    DSI2_WRITEL(pReg->PHY_IPI_RATIO_MAN_CFG, PHY_IPI_RATIO(ratio));
}

/**
 * @brief  DSI2 Host PHY SYS RATIO CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  ratio: IPI ratio.
 * @retval void.
 */
void HAL_MIPI_DSI2_PhySysRatioCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t ratio)
{
    struct DSI_REG *pReg;

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    if (pDSITX->autoCalcMode) {
        return;
    }

    DSI2_WRITEL(pReg->PHY_SYS_RATIO_MAN_CFG, PHY_SYS_RATIO(ratio));
}

/**
 * @brief  DSI2 Host Set LP2HS MAN CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  val: LP2HS time.
 * @retval void.
 */
void HAL_MIPI_DSI2_Lp2HsManCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t val)
{
    struct DSI_REG *pReg;

    if (pDSITX->autoCalcMode) {
        return;
    }

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->PHY_LP2HS_MAN_CFG, PHY_LP2HS_TIME(val));
}

/**
 * @brief  DSI2 Host Set HS2LP MAN CFG.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @param  val: HS2LP time.
 * @retval void.
 */
void HAL_MIPI_DSI2_Hs2LpManCfg(struct MIPI_DSI2_HANDLE *pDSITX, uint64_t val)
{
    struct DSI_REG *pReg;

    if (pDSITX->autoCalcMode) {
        return;
    }

    HAL_ASSERT(pDSITX != NULL);
    pReg = pDSITX->pReg;

    DSI2_WRITEL(pReg->PHY_HS2LP_MAN_CFG, PHY_HS2LP_TIME(val));
}

/**
 * @brief  Global initialization.
 * @param  pDSITX: pointer to a MIPI_DSI2_HANDLE structure.
 * @retval void.
 */
HAL_Status
HAL_MIPI_DSI2_Init(struct MIPI_DSI2_HANDLE *pDSITX, const struct HAL_MIPI_DSI2_DEV *dev)
{
    HAL_ASSERT(pDSITX != NULL);
    HAL_ASSERT(dev != NULL);
    HAL_ASSERT(IS_DSI_INSTANCE(dev->pReg));

    pDSITX->pReg = dev->pReg;
    pDSITX->pGrfReg = dev->pGrfReg;
    pDSITX->clkReset = dev->clkReset;
    pDSITX->apbClkReset = dev->apbClkReset;
    pDSITX->autoCalcMode = dev->autoCalcMode;
    pDSITX->sysClk = dev->sysClk;
    pDSITX->dphyMaxBitRatePerLane = dev->dphyMaxBitRatePerLane;
    pDSITX->cphyMaxSymbolRatePerLane = dev->cphyMaxSymbolRatePerLane;

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_MIPI_DSI2_MODULE_ENABLED */
