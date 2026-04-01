/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_HDPTXPHY_MODULE_ENABLED) && defined(SOC_RK3576)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup HDPTXPHY
 *  @{
 */

/** @defgroup HDPTXPHY_How_To_Use How To Use
 *  @{

 - Initialize the HDPTX phy:
     - Invoke HAL_HDPTXPHY_Init() to initialize global parameters

 - Power control:
     - Invoke HAL_HDPTXPHY_PowerOn() / HAL_HDPTXPHY_PowerOff() to enable/disable HDPTX phy module.

 - Configurate:
     - Invoke HAL_HDPTXPHY_VerifyConfig() to verify the configuration parameters.
     - Invoke HAL_HDPTXPHY_SetRate() to set the link rate.
     - Invoke HAL_HDPTXPHY_SetLanes() to set the lane count.
     - Invoke HAL_HDPTXPHY_SetVoltages() to set the voltage swing and pre-emphasis.

 @} */

/** @defgroup HDPTXPHY_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define __bf_shf(x) (__builtin_ffsll(x) - 1)

#define FIELD_PREP(_mask, _val)                                   \
    ({                                                            \
        ((__typeof__(_mask))(_val) << __bf_shf(_mask)) & (_mask); \
    })

#define FIELD_GET(_mask, _reg)                                      \
    ({                                                              \
        (__typeof__(_mask))(((_reg) & (_mask)) >> __bf_shf(_mask)); \
    })

/* cmn_reg0008 */
#define OVRD_LCPLL_EN HAL_BIT(7)
#define LCPLL_EN      HAL_BIT(6)

/* cmn_reg003C */
#define ANA_LCPLL_RESERVED7 HAL_BIT(7)

/* cmn_reg003D */
#define OVRD_ROPLL_EN HAL_BIT(7)
#define ROPLL_EN      HAL_BIT(6)

/* cmn_reg0046 */
#define ROPLL_ANA_CPP_CTRL_COARSE HAL_GENMASK(7, 4)
#define ROPLL_ANA_CPP_CTRL_FINE   HAL_GENMASK(3, 0)

/* cmn_reg0047 */
#define ROPLL_ANA_LPF_C_SEL_COARSE HAL_GENMASK(5, 3)
#define ROPLL_ANA_LPF_C_SEL_FINE   HAL_GENMASK(2, 0)

/* cmn_reg004E */
#define ANA_ROPLL_PI_EN HAL_BIT(5)

/* cmn_reg0051 */
#define ROPLL_PMS_MDIV HAL_GENMASK(7, 0)

/* cmn_reg0055 */
#define ROPLL_PMS_MDIV_AFC HAL_GENMASK(7, 0)

/* cmn_reg0059 */
#define ANA_ROPLL_PMS_PDIV   HAL_GENMASK(7, 4)
#define ANA_ROPLL_PMS_REFDIV HAL_GENMASK(3, 0)

/* cmn_reg005A */
#define ROPLL_PMS_SDIV_RBR HAL_GENMASK(7, 4)
#define ROPLL_PMS_SDIV_HBR HAL_GENMASK(3, 0)

/* cmn_reg005B */
#define ROPLL_PMS_SDIV_HBR2 HAL_GENMASK(7, 4)
#define ROPLL_PMS_SDIV_HBR3 HAL_GENMASK(3, 0)

/* cmn_reg005D */
#define OVRD_ROPLL_REF_CLK_SEL HAL_BIT(5)
#define ROPLL_REF_CLK_SEL      HAL_GENMASK(4, 3)

/* cmn_reg005E */
#define ANA_ROPLL_SDM_EN             HAL_BIT(6)
#define OVRD_ROPLL_SDM_RSTN          HAL_BIT(5)
#define ROPLL_SDM_RSTN               HAL_BIT(4)
#define ROPLL_SDC_FRACTIONAL_EN_RBR  HAL_BIT(3)
#define ROPLL_SDC_FRACTIONAL_EN_HBR  HAL_BIT(2)
#define ROPLL_SDC_FRACTIONAL_EN_HBR2 HAL_BIT(1)
#define ROPLL_SDC_FRACTIONAL_EN_HBR3 HAL_BIT(0)

/* cmn_reg005F */
#define OVRD_ROPLL_SDC_RSTN HAL_BIT(5)
#define ROPLL_SDC_RSTN      HAL_BIT(4)

/* cmn_reg0060 */
#define ROPLL_SDM_DENOMINATOR HAL_GENMASK(7, 0)

/* cmn_reg0064 */
#define ROPLL_SDM_NUMERATOR_SIGN_RBR  HAL_BIT(3)
#define ROPLL_SDM_NUMERATOR_SIGN_HBR  HAL_BIT(2)
#define ROPLL_SDM_NUMERATOR_SIGN_HBR2 HAL_BIT(1)
#define ROPLL_SDM_NUMERATOR_SIGN_HBR3 HAL_BIT(0)

/* cmn_reg0065 */
#define ROPLL_SDM_NUMERATOR HAL_GENMASK(7, 0)

/* cmn_reg0069 */
#define ROPLL_SDC_N_RBR HAL_GENMASK(2, 0)

/* cmn_reg006A */
#define ROPLL_SDC_N_HBR  HAL_GENMASK(5, 3)
#define ROPLL_SDC_N_HBR2 HAL_GENMASK(2, 0)

/* cmn_reg006B */
#define ROPLL_SDC_N_HBR3 HAL_GENMASK(3, 1)

/* cmn_reg006C */
#define ROPLL_SDC_NUMERATOR HAL_GENMASK(5, 0)

/* cmn_reg0070 */
#define ROPLL_SDC_DENOMINATOR HAL_GENMASK(5, 0)

/* cmn_reg0074 */
#define OVRD_ROPLL_SDC_NDIV_RSTN HAL_BIT(3)
#define ROPLL_SDC_NDIV_RSTN      HAL_BIT(2)
#define OVRD_ROPLL_SSC_EN        HAL_BIT(1)
#define ROPLL_SSC_EN             HAL_BIT(0)

/* cmn_reg0075 */
#define ANA_ROPLL_SSC_FM_DEVIATION HAL_GENMASK(5, 0)

/* cmn_reg0076 */
#define ANA_ROPLL_SSC_FM_FREQ HAL_GENMASK(6, 2)

/* cmn_reg0077 */
#define ANA_ROPLL_SSC_CLK_DIV_SEL HAL_GENMASK(6, 3)

/* cmn_reg0081 */
#define ANA_PLL_CD_TX_SER_RATE_SEL HAL_BIT(3)
#define ANA_PLL_CD_HSCLK_WEST_EN   HAL_BIT(1)
#define ANA_PLL_CD_HSCLK_EAST_EN   HAL_BIT(0)

/* cmn_reg0082 */
#define ANA_PLL_CD_VREG_GAIN_CTRL HAL_GENMASK(3, 0)

/* cmn_reg0083 */
#define ANA_PLL_CD_VREG_ICTRL HAL_GENMASK(6, 5)

/* cmn_reg0084 */
#define PLL_LCRO_CLK_SEL HAL_BIT(5)

/* cmn_reg0085 */
#define ANA_PLL_SYNC_LOSS_DET_MODE HAL_GENMASK(1, 0)

/* cmn_reg0087 */
#define ANA_PLL_TX_HS_CLK_EN HAL_BIT(2)

/* cmn_reg0095 */
#define DP_TX_LINK_BW HAL_GENMASK(1, 0)

/* cmn_reg0097 */
#define DIG_CLK_SEL HAL_BIT(1)

/* cmn_reg0099 */
#define SSC_EN               HAL_GENMASK(7, 6)
#define CMN_ROPLL_ALONE_MODE HAL_BIT(2)

/* cmn_reg009A */
#define HS_SPEED_SEL HAL_BIT(0)

/* cmn_reg009B */
#define LS_SPEED_SEL HAL_BIT(4)

/* sb_reg0102 */
#define OVRD_SB_RXTERM_EN   HAL_BIT(5)
#define SB_RXRERM_EN        HAL_BIT(4)
#define ANA_SB_RXTERM_OFFSP HAL_GENMASK(3, 0)

/* sb_reg0103 */
#define ANA_SB_RXTERM_OFFSN    HAL_GENMASK(6, 3)
#define OVRD_SB_RX_RESCAL_DONE HAL_BIT(1)
#define SB_RX_RESCAL_DONE      HAL_BIT(0)

/* sb_reg0104 */
#define OVRD_SB_EN     HAL_BIT(5)
#define SB_EN          HAL_BIT(4)
#define OVRD_SB_AUX_EN HAL_BIT(1)
#define SB_AUX_EN      HAL_BIT(0)

/* sb_reg0105 */
#define ANA_SB_TX_HLVL_PROG HAL_GENMASK(2, 0)

/* sb_reg0106 */
#define ANA_SB_TX_LLVL_PROG HAL_GENMASK(6, 4)

/* sb_reg010D */
#define ANA_SB_DMRX_LPBK_DATA HAL_BIT(4)

/* sb_reg010F */
#define OVRD_SB_VREG_EN       HAL_BIT(7)
#define SB_VREG_EN            HAL_BIT(6)
#define ANA_SB_VREG_GAIN_CTRL HAL_GENMASK(3, 0)

/* sb_reg0110 */
#define ANA_SB_VREG_OUT_SEL HAL_BIT(1)
#define ANA_SB_VREG_REF_SEL HAL_BIT(0)

/* sb_reg0113 */
#define SB_RX_RCAL_OPT_CODE HAL_GENMASK(5, 4)
#define SB_RX_RTERM_CTRL    HAL_GENMASK(3, 0)

/* sb_reg0114 */
#define SB_TG_SB_EN_DELAY_TIME     HAL_GENMASK(5, 3)
#define SB_TG_RXTERN_EN_DELAY_TIME HAL_GENMASK(2, 0)

/* sb_reg0115 */
#define SB_READY_DELAY_TIME     HAL_GENMASK(5, 3)
#define SB_TG_OSC_EN_DELAY_TIME HAL_GENMASK(2, 0)

/* sb_reg0116 */
#define SB_TG_OSC_EN_TO_AFC_RSTN_DELAT_TIME HAL_GENMASK(6, 4)

/* sb_reg0117 */
#define SB_TG_PLL_CD_VREG_FAST_PULSE_TIME HAL_GENMASK(3, 0)

/* sb_reg0118 */
#define SB_TG_EARC_DMRX_RECVRD_CLK_CNT HAL_GENMASK(7, 0)

/* sb_reg011A */
#define SB_TG_CNT_RUN_NO_7_0 HAL_GENMASK(7, 0)

/* sb_reg011B */
#define SB_EARC_SIG_DET_BYPASS HAL_BIT(4)
#define SB_AFC_TOL             HAL_GENMASK(3, 0)

/* sb_reg011C */
#define SB_AFC_STB_NUM HAL_GENMASK(3, 0)

/* sb_reg011D */
#define SB_TG_OSC_CNT_MIN HAL_GENMASK(7, 0)

/* sb_reg011E */
#define SB_TG_OSC_CNT_MAX HAL_GENMASK(7, 0)

/* sb_reg011F */
#define SB_PWM_AFC_CTRL HAL_GENMASK(7, 2)
#define SB_RCAL_RSTN    HAL_BIT(1)

/* sb_reg0120 */
#define SB_AUX_EN_IN HAL_BIT(7)

/* sb_reg0123 */
#define OVRD_SB_READY HAL_BIT(5)
#define SB_READY      HAL_BIT(4)

/* lntop_reg0200 */
#define PROTOCOL_SEL HAL_BIT(2)

/* lntop_reg0206 */
#define DATA_BUS_WIDTH HAL_GENMASK(2, 1)
#define BUS_WIDTH_SEL  HAL_BIT(0)

/* lntop_reg0207 */
#define LANE_EN HAL_GENMASK(3, 0)

/* lane_reg0301 */
#define OVRD_LN_TX_DRV_EI_EN HAL_BIT(7)
#define LN_TX_DRV_EI_EN      HAL_BIT(6)

/* lane_reg0303 */
#define OVRD_LN_TX_DRV_LVL_CTRL HAL_BIT(5)
#define LN_TX_DRV_LVL_CTRL      HAL_GENMASK(4, 0)

/* lane_reg0304 */
#define OVRD_LN_TX_DRV_POST_LVL_CTRL HAL_BIT(4)
#define LN_TX_DRV_POST_LVL_CTRL      HAL_GENMASK(3, 0)

/* lane_reg0305 */
#define OVRD_LN_TX_DRV_PRE_LVL_CTRL HAL_BIT(6)
#define LN_TX_DRV_PRE_LVL_CTRL      HAL_GENMASK(5, 2)

/* lane_reg0306 */
#define LN_ANA_TX_DRV_IDRV_IDN_CTRL HAL_GENMASK(7, 5)
#define LN_ANA_TX_DRV_IDRV_IUP_CTRL HAL_GENMASK(4, 2)
#define LN_ANA_TX_DRV_ACCDRV_EN     HAL_BIT(0)

/* lane_reg0307 */
#define LN_ANA_TX_DRV_ACCDRV_POL_SEL HAL_BIT(6)
#define LN_ANA_TX_DRV_ACCDRV_CTRL    HAL_GENMASK(5, 3)

/* lane_reg030A */
#define LN_ANA_TX_JEQ_EN        HAL_BIT(4)
#define LN_TX_JEQ_EVEN_CTRL_RBR HAL_GENMASK(3, 0)

/* lane_reg030B */
#define LN_TX_JEQ_EVEN_CTRL_HBR  HAL_GENMASK(7, 4)
#define LN_TX_JEQ_EVEN_CTRL_HBR2 HAL_GENMASK(3, 0)

/* lane_reg030C */
#define LN_TX_JEQ_EVEN_CTRL_HBR3 HAL_GENMASK(7, 4)
#define LN_TX_JEQ_ODD_CTRL_RBR   HAL_GENMASK(3, 0)

/* lane_reg030D */
#define LN_TX_JEQ_ODD_CTRL_HBR  HAL_GENMASK(7, 4)
#define LN_TX_JEQ_ODD_CTRL_HBR2 HAL_GENMASK(3, 0)

/* lane_reg030E */
#define LN_TX_JEQ_ODD_CTRL_HBR3 HAL_GENMASK(7, 4)

/* lane_reg0310 */
#define LN_ANA_TX_SYNC_LOSS_DET_MODE HAL_GENMASK(1, 0)

/* lane_reg0311 */
#define LN_TX_SER_40BIT_EN_RBR  HAL_BIT(3)
#define LN_TX_SER_40BIT_EN_HBR  HAL_BIT(2)
#define LN_TX_SER_40BIT_EN_HBR2 HAL_BIT(1)
#define LN_TX_SER_40BIT_EN_HBR3 HAL_BIT(0)

/* lane_reg0316 */
#define LN_ANA_TX_SER_VREG_GAIN_CTRL HAL_GENMASK(3, 0)

/* lane_reg031B */
#define LN_ANA_TX_RESERVED HAL_GENMASK(7, 0)

/* lane_reg031E */
#define LN_POLARITY_INV HAL_BIT(2)
#define LN_LANE_MODE    HAL_BIT(1)

#define LANE_REG(lane, offset) (0x400 * (lane) + (offset))

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/
static const struct TX_DRV_CTRL txDrvCtrlRbr[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x2, 0x0, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x4, 0x3, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x7, 0x6, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0xc, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x4, 0x0, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x9, 0x5, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xc, 0x8, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x8, 0x0, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xc, 0x5, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0xb, 0x0, 0x7, 0x7, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlHbr[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x2, 0x0, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x5, 0x4, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x9, 0x8, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0xc, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x6, 0x1, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xa, 0x6, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xc, 0x8, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x9, 0x1, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xd, 0x6, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0xc, 0x1, 0x7, 0x7, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlHbr2[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x2, 0x1, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x5, 0x4, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x9, 0x8, 0x4, 0x6, 0x1, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0xc, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x6, 0x1, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xb, 0x7, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0x9, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x8, 0x1, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xc, 0x6, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0xb, 0x0, 0x7, 0x7, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlR216R243[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x0, 0x1, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x1, 0x2, 0x4, 0x4, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x1, 0x3, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x3, 0x5, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x1, 0x1, 0x4, 0x4, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x2, 0x3, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x3, 0x4, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x1, 0x1, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x1, 0x2, 0x7, 0x7, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0x3, 0x2, 0x2, 0x2, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlR324[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x1, 0x2, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x2, 0x3, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x2, 0x4, 0x5, 0x5, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x4, 0x6, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x2, 0x2, 0x4, 0x4, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x2, 0x3, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x4, 0x5, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x2, 0x2, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x4, 0x4, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0x3, 0x2, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlR432[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x1, 0x2, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x2, 0x3, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x2, 0x4, 0x6, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x4, 0x6, 0x6, 0x6, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x2, 0x2, 0x4, 0x4, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x3, 0x4, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x5, 0x6, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x2, 0x2, 0x4, 0x4, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x4, 0x4, 0x4, 0x4, 0x0, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0x5, 0x3, 0x1, 0x1, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlRbrDpMode[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x2, 0x0, 0x2, 0x2, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x4, 0x3, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x7, 0x6, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0xb, 0x1, 0x1, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x4, 0x0, 0x4, 0x4, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x9, 0x5, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xc, 0x9, 0x2, 0x2, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x8, 0x0, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xc, 0x5, 0x3, 0x3, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0xb, 0x0, 0x7, 0x7, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
    }
};

static const struct TX_DRV_CTRL txDrvCtrlHbrDpMode[4][4] = {
    /* voltage swing 0, pre-emphasis 0->3 */
    {
        { 0x2, 0x0, 0x1, 0x1, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0x5, 0x4, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0x9, 0x8, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xd, 0xc, 0x1, 0x1, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 1, pre-emphasis 0->2 */
    {
        { 0x6, 0x1, 0x2, 0x2, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xa, 0x6, 0x4, 0x6, 0x0, 0x4, 0x0, 0x1, 0x7, 0x7 },
        { 0xc, 0x9, 0x2, 0x2, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 2, pre-emphasis 0->1 */
    {
        { 0x9, 0x1, 0x4, 0x6, 0x0, 0x4, 0x1, 0x1, 0x7, 0x7 },
        { 0xd, 0x6, 0x3, 0x3, 0x1, 0x7, 0x0, 0x1, 0x7, 0x7 },
    },

    /* voltage swing 3, pre-emphasis 0 */
    {
        { 0xc, 0x1, 0x7, 0x7, 0x1, 0x4, 0x1, 0x1, 0x7, 0x7 },
    }
};

/* pll configurations for link rate R216/R243/R324/R432 */
static const struct TX_PLL_CTRL txPllCtrlExtra[4] = {
    { 0x5a, 0x01, 0x32, 0x00, 0x00, 0x00, 0x01, 0x04, 0x0d, 0x1d }, /* R216 */
    { 0x65, 0x01, 0x60, 0x00, 0x10, 0x01, 0x13, 0x18, 0x1c, 0x0d }, /* R243 */
    { 0x87, 0x01, 0x21, 0x00, 0x00, 0x02, 0x03, 0x08, 0x0d, 0x1c }, /* R324 */
    { 0x5a, 0x00, 0x32, 0x00, 0x00, 0x01, 0x01, 0x01, 0x0e, 0x1a }, /* R432 */
};

/********************* Private Function Definition ***************************/
static inline void HDPTXPHY_UpdateBits(struct HDPTXPHY_REG *pReg, uint32_t reg, uint32_t mask, uint32_t val)
{
    __IO uint32_t *dst;
    uint32_t tmp;

    dst = (__IO uint32_t *)(((uintptr_t)pReg) + reg);

    tmp = READ_REG(*dst);
    tmp &= ~mask;
    tmp |= val;

    WRITE_REG(*dst, tmp);
}

static inline void HDPTXPHY_GrfWrite(__IO uint32_t *hwReg, uint32_t mask, uint32_t val)
{
    uint32_t tmp;

    tmp = (mask << 16) | (val & mask);

    WRITE_REG(*hwReg, tmp);
}

static inline void HDPTXPHY_Write(__IO uint32_t *hwReg, uint32_t val)
{
    WRITE_REG(*hwReg, val);
}

static void HAL_HDPTXPHY_SetVoltage(struct HDPTXPHY_HANDLE *pHDPTX,
                                    uint8_t lane, uint32_t rateMBps,
                                    unsigned int *voltage, unsigned int *pre, HAL_Check dpMode)
{
    const struct TX_DRV_CTRL *ctrl;
    struct HDPTXPHY_REG *pReg = pHDPTX->pReg;

    switch (rateMBps) {
    case 1620:
        if (pHDPTX->dpMode) {
            ctrl = &txDrvCtrlRbrDpMode[voltage[lane]][pre[lane]];
        } else {
            ctrl = &txDrvCtrlRbr[voltage[lane]][pre[lane]];
        }
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_RBR,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_RBR, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c28),
                            LN_TX_JEQ_EVEN_CTRL_RBR,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_RBR, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c30),
                            LN_TX_JEQ_ODD_CTRL_RBR,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_RBR, ctrl->txJeqOddCtrl));
        break;
    case 2160:
    case 2430:
        ctrl = &txDrvCtrlR216R243[voltage[lane]][pre[lane]];
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_HBR,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_HBR, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c2c),
                            LN_TX_JEQ_EVEN_CTRL_HBR,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_HBR, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c34),
                            LN_TX_JEQ_ODD_CTRL_HBR,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_HBR, ctrl->txJeqOddCtrl));
        break;
    case 2700:
        if (pHDPTX->dpMode) {
            ctrl = &txDrvCtrlHbrDpMode[voltage[lane]][pre[lane]];
        } else {
            ctrl = &txDrvCtrlHbr[voltage[lane]][pre[lane]];
        }
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_HBR,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_HBR, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c2c),
                            LN_TX_JEQ_EVEN_CTRL_HBR,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_HBR, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c34),
                            LN_TX_JEQ_ODD_CTRL_HBR,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_HBR, ctrl->txJeqOddCtrl));
        break;
    case 3240:
        ctrl = &txDrvCtrlR324[voltage[lane]][pre[lane]];
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_HBR2,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_HBR2, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c2c),
                            LN_TX_JEQ_EVEN_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_HBR2, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c34),
                            LN_TX_JEQ_ODD_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_HBR2, ctrl->txJeqOddCtrl));
        break;
    case 4320:
        ctrl = &txDrvCtrlR432[voltage[lane]][pre[lane]];
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_HBR2,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_HBR2, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c2c),
                            LN_TX_JEQ_EVEN_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_HBR2, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c34),
                            LN_TX_JEQ_ODD_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_HBR2, ctrl->txJeqOddCtrl));
        break;
    case 5400:
    default:
        ctrl = &txDrvCtrlHbr2[voltage[lane]][pre[lane]];
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c44),
                            LN_TX_SER_40BIT_EN_HBR2,
                            FIELD_PREP(LN_TX_SER_40BIT_EN_HBR2, 0x1));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c2c),
                            LN_TX_JEQ_EVEN_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_EVEN_CTRL_HBR2, ctrl->txJeqEvenCtrl));
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c34),
                            LN_TX_JEQ_ODD_CTRL_HBR2,
                            FIELD_PREP(LN_TX_JEQ_ODD_CTRL_HBR2, ctrl->txJeqOddCtrl));
        break;
    }

    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c0c),
                        OVRD_LN_TX_DRV_LVL_CTRL | LN_TX_DRV_LVL_CTRL,
                        FIELD_PREP(OVRD_LN_TX_DRV_LVL_CTRL, 0x1) |
                        FIELD_PREP(LN_TX_DRV_LVL_CTRL,
                                   ctrl->txDrvLvlCtrl));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c10),
                        OVRD_LN_TX_DRV_POST_LVL_CTRL |
                        LN_TX_DRV_POST_LVL_CTRL,
                        FIELD_PREP(OVRD_LN_TX_DRV_POST_LVL_CTRL, 0x1) |
                        FIELD_PREP(LN_TX_DRV_POST_LVL_CTRL,
                                   ctrl->txDrvPostLvlCtrl));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c14),
                        OVRD_LN_TX_DRV_PRE_LVL_CTRL |
                        LN_TX_DRV_PRE_LVL_CTRL,
                        FIELD_PREP(OVRD_LN_TX_DRV_PRE_LVL_CTRL, 0x1) |
                        FIELD_PREP(LN_TX_DRV_PRE_LVL_CTRL,
                                   ctrl->txDrvPreLvlCtrl));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c18),
                        LN_ANA_TX_DRV_IDRV_IDN_CTRL |
                        LN_ANA_TX_DRV_IDRV_IUP_CTRL |
                        LN_ANA_TX_DRV_ACCDRV_EN,
                        FIELD_PREP(LN_ANA_TX_DRV_IDRV_IDN_CTRL,
                                   ctrl->anaTxDrvIdrvIdnCtrl) |
                        FIELD_PREP(LN_ANA_TX_DRV_IDRV_IUP_CTRL,
                                   ctrl->anaTxDrvIdrvIupCtrl) |
                        FIELD_PREP(LN_ANA_TX_DRV_ACCDRV_EN,
                                   ctrl->anaTxDrvAccdrvEn));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c1c),
                        LN_ANA_TX_DRV_ACCDRV_POL_SEL |
                        LN_ANA_TX_DRV_ACCDRV_CTRL,
                        FIELD_PREP(LN_ANA_TX_DRV_ACCDRV_POL_SEL, 0x1) |
                        FIELD_PREP(LN_ANA_TX_DRV_ACCDRV_CTRL,
                                   ctrl->anaTxDrvAccdrvCtrl));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c28),
                        LN_ANA_TX_JEQ_EN,
                        FIELD_PREP(LN_ANA_TX_JEQ_EN, ctrl->anaTxJeqEn));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c6c),
                        LN_ANA_TX_RESERVED,
                        FIELD_PREP(LN_ANA_TX_RESERVED, 0x1));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c58),
                        LN_ANA_TX_SER_VREG_GAIN_CTRL,
                        FIELD_PREP(LN_ANA_TX_SER_VREG_GAIN_CTRL, 0x2));
    HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c40),
                        LN_ANA_TX_SYNC_LOSS_DET_MODE,
                        FIELD_PREP(LN_ANA_TX_SYNC_LOSS_DET_MODE, 0x3));
}

static HAL_Check HAL_HDPTXPHY_isExtraRecommendedLinkRate(uint32_t rateMBps)
{
    switch (rateMBps) {
    case 2160:
    case 2430:
    case 3240:
    case 4320:
        return HAL_TRUE;
    }

    return HAL_FALSE;
}

static void HAL_HDPTXPHY_DpPllInit(struct HDPTXPHY_HANDLE *pHDPTX)
{
    struct HDPTXPHY_REG *pReg = pHDPTX->pReg;

    HDPTXPHY_UpdateBits(pReg, 0x0020, OVRD_LCPLL_EN | LCPLL_EN,
                        FIELD_PREP(OVRD_LCPLL_EN, 0x1) |
                        FIELD_PREP(LCPLL_EN, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x00f4, OVRD_ROPLL_EN | ROPLL_EN,
                        FIELD_PREP(OVRD_ROPLL_EN, 0x1) |
                        FIELD_PREP(ROPLL_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0138, ANA_ROPLL_PI_EN,
                        FIELD_PREP(ANA_ROPLL_PI_EN, 0x1));
    HDPTXPHY_Write(&pReg->CMN_REG0051, FIELD_PREP(ROPLL_PMS_MDIV, 0x87));
    HDPTXPHY_Write(&pReg->RESERVED0148, FIELD_PREP(ROPLL_PMS_MDIV, 0x71));
    HDPTXPHY_Write(&pReg->CMN_REG0053, FIELD_PREP(ROPLL_PMS_MDIV, 0x71));
    HDPTXPHY_Write(&pReg->CMN_REG0055,
                   FIELD_PREP(ROPLL_PMS_MDIV_AFC, 0x87));
    HDPTXPHY_Write(&pReg->RESERVED0158[0],
                   FIELD_PREP(ROPLL_PMS_MDIV_AFC, 0x71));
    HDPTXPHY_Write(&pReg->RESERVED0158[1],
                   FIELD_PREP(ROPLL_PMS_MDIV_AFC, 0x71));
    HDPTXPHY_Write(&pReg->RESERVED0158[3],
                   FIELD_PREP(ANA_ROPLL_PMS_PDIV, 0x1) |
                   FIELD_PREP(ANA_ROPLL_PMS_REFDIV, 0x1));
    HDPTXPHY_Write(&pReg->CMN_REG005A,
                   FIELD_PREP(ROPLL_PMS_SDIV_RBR, 0x3) |
                   FIELD_PREP(ROPLL_PMS_SDIV_HBR, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x016c, ROPLL_PMS_SDIV_HBR2,
                        FIELD_PREP(ROPLL_PMS_SDIV_HBR2, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x0178, ANA_ROPLL_SDM_EN,
                        FIELD_PREP(ANA_ROPLL_SDM_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0178,
                        OVRD_ROPLL_SDM_RSTN | ROPLL_SDM_RSTN,
                        FIELD_PREP(OVRD_ROPLL_SDM_RSTN, 0x1) |
                        FIELD_PREP(ROPLL_SDM_RSTN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0178, ROPLL_SDC_FRACTIONAL_EN_RBR,
                        FIELD_PREP(ROPLL_SDC_FRACTIONAL_EN_RBR, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0178, ROPLL_SDC_FRACTIONAL_EN_HBR,
                        FIELD_PREP(ROPLL_SDC_FRACTIONAL_EN_HBR, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0178, ROPLL_SDC_FRACTIONAL_EN_HBR2,
                        FIELD_PREP(ROPLL_SDC_FRACTIONAL_EN_HBR2, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x017c,
                        OVRD_ROPLL_SDC_RSTN | ROPLL_SDC_RSTN,
                        FIELD_PREP(OVRD_ROPLL_SDC_RSTN, 0x1) |
                        FIELD_PREP(ROPLL_SDC_RSTN, 0x1));
    HDPTXPHY_Write(&pReg->CMN_REG0060,
                   FIELD_PREP(ROPLL_SDM_DENOMINATOR, 0x21));
    HDPTXPHY_Write(&pReg->RESERVED0184[0],
                   FIELD_PREP(ROPLL_SDM_DENOMINATOR, 0x27));
    HDPTXPHY_Write(&pReg->RESERVED0184[1],
                   FIELD_PREP(ROPLL_SDM_DENOMINATOR, 0x27));
    HDPTXPHY_UpdateBits(pReg, 0x0190,
                        ROPLL_SDM_NUMERATOR_SIGN_RBR |
                        ROPLL_SDM_NUMERATOR_SIGN_HBR |
                        ROPLL_SDM_NUMERATOR_SIGN_HBR2,
                        FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_RBR, 0x0) |
                        FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_HBR, 0x1) |
                        FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_HBR2, 0x1));
    HDPTXPHY_Write(&pReg->CMN_REG0065,
                   FIELD_PREP(ROPLL_SDM_NUMERATOR, 0x0));
    HDPTXPHY_Write(&pReg->RESERVED0198[0],
                   FIELD_PREP(ROPLL_SDM_NUMERATOR, 0xd));
    HDPTXPHY_Write(&pReg->RESERVED0198[1],
                   FIELD_PREP(ROPLL_SDM_NUMERATOR, 0xd));
    HDPTXPHY_UpdateBits(pReg, 0x01a4, ROPLL_SDC_N_RBR,
                        FIELD_PREP(ROPLL_SDC_N_RBR, 0x2));
    HDPTXPHY_UpdateBits(pReg, 0x01a8,
                        ROPLL_SDC_N_HBR | ROPLL_SDC_N_HBR2,
                        FIELD_PREP(ROPLL_SDC_N_HBR, 0x2) |
                        FIELD_PREP(ROPLL_SDC_N_HBR2, 0x2));
    HDPTXPHY_Write(&pReg->CMN_REG006C,
                   FIELD_PREP(ROPLL_SDC_NUMERATOR, 0x3));
    HDPTXPHY_Write(&pReg->RESERVED01B4[0],
                   FIELD_PREP(ROPLL_SDC_NUMERATOR, 0x7));
    HDPTXPHY_Write(&pReg->RESERVED01B4[1],
                   FIELD_PREP(ROPLL_SDC_NUMERATOR, 0x7));
    HDPTXPHY_Write(&pReg->CMN_REG0070,
                   FIELD_PREP(ROPLL_SDC_DENOMINATOR, 0x8));
    HDPTXPHY_Write(&pReg->RESERVED01C4[0],
                   FIELD_PREP(ROPLL_SDC_DENOMINATOR, 0x18));
    HDPTXPHY_Write(&pReg->RESERVED01C4[1],
                   FIELD_PREP(ROPLL_SDC_DENOMINATOR, 0x18));
    HDPTXPHY_UpdateBits(pReg, 0x01d0,
                        OVRD_ROPLL_SDC_NDIV_RSTN | ROPLL_SDC_NDIV_RSTN,
                        FIELD_PREP(OVRD_ROPLL_SDC_NDIV_RSTN, 0x1) |
                        FIELD_PREP(ROPLL_SDC_NDIV_RSTN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x01dc, ANA_ROPLL_SSC_CLK_DIV_SEL,
                        FIELD_PREP(ANA_ROPLL_SSC_CLK_DIV_SEL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0118,
                        ROPLL_ANA_CPP_CTRL_COARSE | ROPLL_ANA_CPP_CTRL_FINE,
                        FIELD_PREP(ROPLL_ANA_CPP_CTRL_COARSE, 0xe) |
                        FIELD_PREP(ROPLL_ANA_CPP_CTRL_FINE, 0xe));
    HDPTXPHY_UpdateBits(pReg, 0x011c,
                        ROPLL_ANA_LPF_C_SEL_COARSE |
                        ROPLL_ANA_LPF_C_SEL_FINE,
                        FIELD_PREP(ROPLL_ANA_LPF_C_SEL_COARSE, 0x4) |
                        FIELD_PREP(ROPLL_ANA_LPF_C_SEL_FINE, 0x4));
    HDPTXPHY_UpdateBits(pReg, 0x0204, ANA_PLL_CD_TX_SER_RATE_SEL,
                        FIELD_PREP(ANA_PLL_CD_TX_SER_RATE_SEL, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x025c, DIG_CLK_SEL,
                        FIELD_PREP(DIG_CLK_SEL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x021c, ANA_PLL_TX_HS_CLK_EN,
                        FIELD_PREP(ANA_PLL_TX_HS_CLK_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0204,
                        ANA_PLL_CD_HSCLK_EAST_EN | ANA_PLL_CD_HSCLK_WEST_EN,
                        FIELD_PREP(ANA_PLL_CD_HSCLK_EAST_EN, 0x1) |
                        FIELD_PREP(ANA_PLL_CD_HSCLK_WEST_EN, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x0264, CMN_ROPLL_ALONE_MODE,
                        FIELD_PREP(CMN_ROPLL_ALONE_MODE, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0208, ANA_PLL_CD_VREG_GAIN_CTRL,
                        FIELD_PREP(ANA_PLL_CD_VREG_GAIN_CTRL, 0x4));
    HDPTXPHY_UpdateBits(pReg, 0x00f0, ANA_LCPLL_RESERVED7,
                        FIELD_PREP(ANA_LCPLL_RESERVED7, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x020c, ANA_PLL_CD_VREG_ICTRL,
                        FIELD_PREP(ANA_PLL_CD_VREG_ICTRL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0214, ANA_PLL_SYNC_LOSS_DET_MODE,
                        FIELD_PREP(ANA_PLL_SYNC_LOSS_DET_MODE, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x0210, PLL_LCRO_CLK_SEL,
                        FIELD_PREP(PLL_LCRO_CLK_SEL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0268, HS_SPEED_SEL,
                        FIELD_PREP(HS_SPEED_SEL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x026c, LS_SPEED_SEL,
                        FIELD_PREP(LS_SPEED_SEL, 0x1));
}

static HAL_Status HAL_HDPTXPHY_DpAuxInit(struct HDPTXPHY_HANDLE *pHDPTX)
{
    struct HDPTXPHY_REG *pReg = pHDPTX->pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg = pHDPTX->pGrfReg;
    HAL_Status ret;
    uint32_t status;

    HDPTXPHY_UpdateBits(pReg, 0x0414, ANA_SB_TX_HLVL_PROG,
                        FIELD_PREP(ANA_SB_TX_HLVL_PROG, 0x7));
    HDPTXPHY_UpdateBits(pReg, 0x0418, ANA_SB_TX_LLVL_PROG,
                        FIELD_PREP(ANA_SB_TX_LLVL_PROG, 0x7));
    HDPTXPHY_UpdateBits(pReg, 0x044c,
                        SB_RX_RCAL_OPT_CODE | SB_RX_RTERM_CTRL,
                        FIELD_PREP(SB_RX_RCAL_OPT_CODE, 0x1) |
                        FIELD_PREP(SB_RX_RTERM_CTRL, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x0450,
                        SB_TG_SB_EN_DELAY_TIME | SB_TG_RXTERN_EN_DELAY_TIME,
                        FIELD_PREP(SB_TG_SB_EN_DELAY_TIME, 0x2) |
                        FIELD_PREP(SB_TG_RXTERN_EN_DELAY_TIME, 0x2));
    HDPTXPHY_UpdateBits(pReg, 0x0454,
                        SB_READY_DELAY_TIME | SB_TG_OSC_EN_DELAY_TIME,
                        FIELD_PREP(SB_READY_DELAY_TIME, 0x2) |
                        FIELD_PREP(SB_TG_OSC_EN_DELAY_TIME, 0x2));
    HDPTXPHY_UpdateBits(pReg, 0x0458,
                        SB_TG_OSC_EN_TO_AFC_RSTN_DELAT_TIME,
                        FIELD_PREP(SB_TG_OSC_EN_TO_AFC_RSTN_DELAT_TIME, 0x2));
    HDPTXPHY_UpdateBits(pReg, 0x045c,
                        SB_TG_PLL_CD_VREG_FAST_PULSE_TIME,
                        FIELD_PREP(SB_TG_PLL_CD_VREG_FAST_PULSE_TIME, 0x4));
    HDPTXPHY_UpdateBits(pReg, 0x0460,
                        SB_TG_EARC_DMRX_RECVRD_CLK_CNT,
                        FIELD_PREP(SB_TG_EARC_DMRX_RECVRD_CLK_CNT, 0xa));
    HDPTXPHY_UpdateBits(pReg, 0x0468, SB_TG_CNT_RUN_NO_7_0,
                        FIELD_PREP(SB_TG_CNT_RUN_NO_7_0, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x046c,
                        SB_EARC_SIG_DET_BYPASS | SB_AFC_TOL,
                        FIELD_PREP(SB_EARC_SIG_DET_BYPASS, 0x1) |
                        FIELD_PREP(SB_AFC_TOL, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x0470, SB_AFC_STB_NUM,
                        FIELD_PREP(SB_AFC_STB_NUM, 0x4));
    HDPTXPHY_UpdateBits(pReg, 0x0474, SB_TG_OSC_CNT_MIN,
                        FIELD_PREP(SB_TG_OSC_CNT_MIN, 0x67));
    HDPTXPHY_UpdateBits(pReg, 0x0478, SB_TG_OSC_CNT_MAX,
                        FIELD_PREP(SB_TG_OSC_CNT_MAX, 0x6a));
    HDPTXPHY_UpdateBits(pReg, 0x047c, SB_PWM_AFC_CTRL,
                        FIELD_PREP(SB_PWM_AFC_CTRL, 0x5));
    HDPTXPHY_UpdateBits(pReg, 0x0434, ANA_SB_DMRX_LPBK_DATA,
                        FIELD_PREP(ANA_SB_DMRX_LPBK_DATA, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0440,
                        ANA_SB_VREG_OUT_SEL | ANA_SB_VREG_REF_SEL,
                        FIELD_PREP(ANA_SB_VREG_OUT_SEL, 0x1) |
                        FIELD_PREP(ANA_SB_VREG_REF_SEL, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x043c, ANA_SB_VREG_GAIN_CTRL,
                        FIELD_PREP(ANA_SB_VREG_GAIN_CTRL, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x0408, ANA_SB_RXTERM_OFFSP,
                        FIELD_PREP(ANA_SB_RXTERM_OFFSP, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x040c, ANA_SB_RXTERM_OFFSN,
                        FIELD_PREP(ANA_SB_RXTERM_OFFSN, 0x3));
    HDPTXPHY_UpdateBits(pReg, 0x047c, SB_RCAL_RSTN,
                        FIELD_PREP(SB_RCAL_RSTN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0410, SB_AUX_EN,
                        FIELD_PREP(SB_AUX_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0480, SB_AUX_EN_IN,
                        FIELD_PREP(SB_AUX_EN_IN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x040c, OVRD_SB_RX_RESCAL_DONE,
                        FIELD_PREP(OVRD_SB_RX_RESCAL_DONE, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0410, OVRD_SB_EN,
                        FIELD_PREP(OVRD_SB_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0408, OVRD_SB_RXTERM_EN,
                        FIELD_PREP(OVRD_SB_RXTERM_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x043c, OVRD_SB_VREG_EN,
                        FIELD_PREP(OVRD_SB_VREG_EN, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0410, OVRD_SB_AUX_EN,
                        FIELD_PREP(OVRD_SB_AUX_EN, 0x1));

    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_BGR_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_BGR_EN_MASK, 0x1));
    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_BIAS_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_BIAS_EN_MASK, 0x1));
    HAL_DelayUs(20);

    HAL_CRU_ClkResetDeassert(pHDPTX->initClkReset);
    HAL_DelayUs(20);
    HAL_CRU_ClkResetDeassert(pHDPTX->cmnClkReset);
    HAL_DelayUs(20);

    HDPTXPHY_UpdateBits(pReg, 0x040c, SB_RX_RESCAL_DONE,
                        FIELD_PREP(SB_RX_RESCAL_DONE, 0x1));
    HAL_DelayUs(100);
    HDPTXPHY_UpdateBits(pReg, 0x0410, SB_EN,
                        FIELD_PREP(SB_EN, 0x1));
    HAL_DelayUs(100);
    HDPTXPHY_UpdateBits(pReg, 0x0408, SB_RXRERM_EN,
                        FIELD_PREP(SB_RXRERM_EN, 0x1));
    HAL_DelayUs(20);
    HDPTXPHY_UpdateBits(pReg, 0x043c, SB_VREG_EN,
                        FIELD_PREP(SB_VREG_EN, 0x1));
    HAL_DelayUs(20);
    HDPTXPHY_UpdateBits(pReg, 0x0410, SB_AUX_EN,
                        FIELD_PREP(SB_AUX_EN, 0x1));
    HAL_DelayUs(100);

    ret = HAL_ReadRegPollTimeoutAtomic(pGrfReg->STATUS0, status,
                                       FIELD_GET(HDPTXPHY_GRF_STATUS0_O_SB_RDY_MASK, status),
                                       50, 1000);
    if (ret) {
        HAL_DBG_ERR("timeout waiting for sb_rdy\n");

        return ret;
    }

    return HAL_OK;
}

static void HAL_HDPTXPHY_Reset(struct HDPTXPHY_HANDLE *pHDPTX)
{
    struct HDPTXPHY_REG *pReg = pHDPTX->pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg = pHDPTX->pGrfReg;
    uint32_t lane;

    HAL_CRU_ClkResetAssert(pHDPTX->laneClkReset);
    HAL_CRU_ClkResetAssert(pHDPTX->cmnClkReset);
    HAL_CRU_ClkResetAssert(pHDPTX->initClkReset);

    HAL_CRU_ClkResetAssert(pHDPTX->apbClkReset);
    HAL_DelayUs(10);
    HAL_CRU_ClkResetDeassert(pHDPTX->apbClkReset);

    for (lane = 0; lane < 4; lane++) {
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c04),
                            OVRD_LN_TX_DRV_EI_EN | LN_TX_DRV_EI_EN,
                            FIELD_PREP(OVRD_LN_TX_DRV_EI_EN, 1) |
                            FIELD_PREP(LN_TX_DRV_EI_EN, 0));
    }

    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_PLL_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_PLL_EN_MASK, 0));
    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_BIAS_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_BIAS_EN_MASK, 0));
    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_BGR_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_BGR_EN_MASK, 0));
}

/********************* Public Function Definition ***************************/
/**
 * @brief  Power on.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_PowerOn(struct HDPTXPHY_HANDLE *pHDPTX)
{
    struct HDPTXPHY_REG *pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg;
    uint32_t lane;

    HAL_ASSERT(pHDPTX != NULL);

    pReg = pHDPTX->pReg;
    pGrfReg = pHDPTX->pGrfReg;

    HAL_HDPTXPHY_Reset(pHDPTX);

    for (lane = 0; lane < 4; lane++) {
        HDPTXPHY_UpdateBits(pReg, LANE_REG(lane, 0x0c78),
                            LN_LANE_MODE,
                            FIELD_PREP(LN_LANE_MODE, 1));
    }

    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_HDPTX_MODE_SEL_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_HDPTX_MODE_SEL_MASK, 0x1));

    HDPTXPHY_UpdateBits(pReg, 0x0800, PROTOCOL_SEL,
                        FIELD_PREP(PROTOCOL_SEL, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x0818, DATA_BUS_WIDTH,
                        FIELD_PREP(DATA_BUS_WIDTH, 0x1));
    HDPTXPHY_UpdateBits(pReg, 0x0818, BUS_WIDTH_SEL,
                        FIELD_PREP(BUS_WIDTH_SEL, 0x0));

    HAL_HDPTXPHY_DpPllInit(pHDPTX);
    HAL_HDPTXPHY_DpAuxInit(pHDPTX);

    return HAL_OK;
}

/**
 * @brief  Power off.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_PowerOff(struct HDPTXPHY_HANDLE *pHDPTX)
{
    HAL_ASSERT(pHDPTX != NULL);

    HAL_HDPTXPHY_Reset(pHDPTX);

    return HAL_OK;
}

/**
 * @brief  Verify configurations.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @param  setRate: check wether to set link rate
 * @param  setLane: check wether to set lane count
 * @param  setVoltages: check wether to set pe/vs
 * @param  rateMBps: specific link rate in MByte per second
 * @param  lanes: specific lane count
 * @param  voltage: specific voltage swing configurations
 * @param  pre: specific pre-emphasis configurations
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_VerifyConfig(struct HDPTXPHY_HANDLE *pHDPTX,
                                     HAL_Check setRate, HAL_Check setLane, HAL_Check setVoltages,
                                     uint32_t rateMBps, uint32_t lanes,
                                     unsigned int *voltage, unsigned int *pre)
{
    int i;

    HAL_ASSERT(pHDPTX != NULL);

    if (setRate) {
        switch (rateMBps) {
        case 1620:
        case 2160:
        case 2430:
        case 2700:
        case 3240:
        case 4320:
        case 5400:
            break;
        default:
            return HAL_INVAL;
        }
    }

    if (setLane) {
        switch (lanes) {
        case 1:
        case 2:
        case 4:
            break;
        default:
            return HAL_INVAL;
        }
    }

    if (setVoltages) {
        HAL_ASSERT(voltage != NULL);
        HAL_ASSERT(pre != NULL);

        for (i = 0; i < lanes; i++) {
            if (voltage[i] > 3 || pre[i] > 3) {
                return HAL_INVAL;
            }

            if (voltage[i] + pre[i] > 3) {
                return HAL_INVAL;
            }
        }
    }

    return HAL_OK;
}

/**
 * @brief  Set link rate.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @param  rateMBps: specific link rate in MByte per second
 * @param  ssc: ssc is enabled or not
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_SetRate(struct HDPTXPHY_HANDLE *pHDPTX,
                                uint32_t rateMBps, HAL_Check ssc)
{
    struct HDPTXPHY_REG *pReg;
    struct HDPTXPHY_GRF_REG *pGrfReg;
    HAL_Status ret;
    uint32_t bw, status;
    uint32_t bwExtra = 0;

    HAL_ASSERT(pHDPTX != NULL);

    pReg = pHDPTX->pReg;
    pGrfReg = pHDPTX->pGrfReg;

    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_PLL_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_PLL_EN_MASK, 0x0));

    switch (rateMBps) {
    case 1620:
        bw = DP_BW_RBR;
        break;
    case 2160:
        bwExtra = EDP_BW_2_16;
        bw = DP_BW_HBR;
        break;
    case 2430:
        bwExtra = EDP_BW_2_43;
        bw = DP_BW_HBR;
        break;
    case 2700:
        bw = DP_BW_HBR;
        break;
    case 3240:
        bwExtra = EDP_BW_3_24;
        bw = DP_BW_HBR2;
        break;
    case 4320:
        bwExtra = EDP_BW_4_32;
        bw = DP_BW_HBR2;
        break;
    case 5400:
        bw = DP_BW_HBR2;
        break;
    default:
        return HAL_INVAL;
    }

    if (HAL_HDPTXPHY_isExtraRecommendedLinkRate(rateMBps)) {
        const struct TX_PLL_CTRL *pllCtrl = &txPllCtrlExtra[bwExtra];

        if (bw == DP_BW_RBR) {
            HDPTXPHY_Write(&pReg->CMN_REG0051,
                           FIELD_PREP(ROPLL_PMS_MDIV, pllCtrl->mdiv));
            HDPTXPHY_Write(&pReg->CMN_REG0060,
                           FIELD_PREP(ROPLL_SDM_DENOMINATOR, pllCtrl->sdmDenominator));
            HDPTXPHY_Write(&pReg->CMN_REG0065,
                           FIELD_PREP(ROPLL_SDM_NUMERATOR, pllCtrl->sdmNumerator));
            HDPTXPHY_Write(&pReg->CMN_REG006C,
                           FIELD_PREP(ROPLL_SDC_NUMERATOR, pllCtrl->sdcNumerator));
            HDPTXPHY_Write(&pReg->CMN_REG0070,
                           FIELD_PREP(ROPLL_SDC_DENOMINATOR, pllCtrl->sdcDenominator));

            HDPTXPHY_UpdateBits(pReg, 0x0168, ROPLL_PMS_SDIV_RBR,
                                FIELD_PREP(ROPLL_PMS_SDIV_RBR, pllCtrl->sdiv));
            HDPTXPHY_UpdateBits(pReg, 0x0190, ROPLL_SDM_NUMERATOR_SIGN_RBR,
                                FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_RBR,
                                           pllCtrl->sdmNumeratorSign));
            HDPTXPHY_UpdateBits(pReg, 0x01a4, ROPLL_SDC_N_RBR,
                                FIELD_PREP(ROPLL_SDC_N_RBR, pllCtrl->sdcClockDiv));
        } else if (bw == DP_BW_HBR) {
            HDPTXPHY_Write(&pReg->RESERVED0148,
                           FIELD_PREP(ROPLL_PMS_MDIV, pllCtrl->mdiv));
            HDPTXPHY_Write(&pReg->RESERVED0184[0],
                           FIELD_PREP(ROPLL_SDM_DENOMINATOR, pllCtrl->sdmDenominator));
            HDPTXPHY_Write(&pReg->RESERVED0198[0],
                           FIELD_PREP(ROPLL_SDM_NUMERATOR, pllCtrl->sdmNumerator));
            HDPTXPHY_Write(&pReg->RESERVED01B4[0],
                           FIELD_PREP(ROPLL_SDC_NUMERATOR, pllCtrl->sdcNumerator));
            HDPTXPHY_Write(&pReg->RESERVED01C4[0],
                           FIELD_PREP(ROPLL_SDC_DENOMINATOR, pllCtrl->sdcDenominator));

            HDPTXPHY_UpdateBits(pReg, 0x0168, ROPLL_PMS_SDIV_HBR,
                                FIELD_PREP(ROPLL_PMS_SDIV_HBR, pllCtrl->sdiv));
            HDPTXPHY_UpdateBits(pReg, 0x0190, ROPLL_SDM_NUMERATOR_SIGN_HBR,
                                FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_HBR,
                                           pllCtrl->sdmNumeratorSign));
            HDPTXPHY_UpdateBits(pReg, 0x01a8, ROPLL_SDC_N_HBR,
                                FIELD_PREP(ROPLL_SDC_N_HBR, pllCtrl->sdcClockDiv));
        } else {
            HDPTXPHY_Write(&pReg->CMN_REG0053,
                           FIELD_PREP(ROPLL_PMS_MDIV, pllCtrl->mdiv));
            HDPTXPHY_Write(&pReg->RESERVED0184[1],
                           FIELD_PREP(ROPLL_SDM_DENOMINATOR, pllCtrl->sdmDenominator));
            HDPTXPHY_Write(&pReg->RESERVED0198[1],
                           FIELD_PREP(ROPLL_SDM_NUMERATOR, pllCtrl->sdmNumerator));
            HDPTXPHY_Write(&pReg->RESERVED01B4[1],
                           FIELD_PREP(ROPLL_SDC_NUMERATOR, pllCtrl->sdcNumerator));
            HDPTXPHY_Write(&pReg->RESERVED01C4[1],
                           FIELD_PREP(ROPLL_SDC_DENOMINATOR, pllCtrl->sdcDenominator));

            HDPTXPHY_UpdateBits(pReg, 0x016c, ROPLL_PMS_SDIV_HBR2,
                                FIELD_PREP(ROPLL_PMS_SDIV_HBR2, pllCtrl->sdiv));
            HDPTXPHY_UpdateBits(pReg, 0x0190, ROPLL_SDM_NUMERATOR_SIGN_HBR2,
                                FIELD_PREP(ROPLL_SDM_NUMERATOR_SIGN_HBR2,
                                           pllCtrl->sdmNumeratorSign));
            HDPTXPHY_UpdateBits(pReg, 0x01a8, ROPLL_SDC_N_HBR2,
                                FIELD_PREP(ROPLL_SDC_N_HBR2, pllCtrl->sdcClockDiv));
        }
    }

    HDPTXPHY_UpdateBits(pReg, 0x0254, DP_TX_LINK_BW,
                        FIELD_PREP(DP_TX_LINK_BW, bw));

    if (ssc) {
        HDPTXPHY_UpdateBits(pReg, 0x01d0,
                            OVRD_ROPLL_SSC_EN | ROPLL_SSC_EN,
                            FIELD_PREP(OVRD_ROPLL_SSC_EN, 0x1) |
                            FIELD_PREP(ROPLL_SSC_EN, 0x1));
        if (HAL_HDPTXPHY_isExtraRecommendedLinkRate(rateMBps)) {
            const struct TX_PLL_CTRL *pllCtrl = &txPllCtrlExtra[bwExtra];

            HDPTXPHY_Write(&pReg->RESERVED01D4[0],
                           FIELD_PREP(ANA_ROPLL_SSC_FM_DEVIATION,
                                      pllCtrl->sscDeviation));
            HDPTXPHY_UpdateBits(pReg, 0x01d8,
                                ANA_ROPLL_SSC_FM_FREQ,
                                FIELD_PREP(ANA_ROPLL_SSC_FM_FREQ,
                                           pllCtrl->sscFreq));
        } else {
            HDPTXPHY_Write(&pReg->RESERVED01D4[0],
                           FIELD_PREP(ANA_ROPLL_SSC_FM_DEVIATION, 0xc));
            HDPTXPHY_UpdateBits(pReg, 0x01d8,
                                ANA_ROPLL_SSC_FM_FREQ,
                                FIELD_PREP(ANA_ROPLL_SSC_FM_FREQ, 0x1f));
        }
        HDPTXPHY_UpdateBits(pReg, 0x0264, SSC_EN,
                            FIELD_PREP(SSC_EN, 0x2));
    } else {
        HDPTXPHY_UpdateBits(pReg, 0x01d0,
                            OVRD_ROPLL_SSC_EN | ROPLL_SSC_EN,
                            FIELD_PREP(OVRD_ROPLL_SSC_EN, 0x1) |
                            FIELD_PREP(ROPLL_SSC_EN, 0x0));
        HDPTXPHY_UpdateBits(pReg, 0x01d4,
                            ANA_ROPLL_SSC_FM_DEVIATION,
                            FIELD_PREP(ANA_ROPLL_SSC_FM_DEVIATION, 0x20));
        HDPTXPHY_UpdateBits(pReg, 0x01d8,
                            ANA_ROPLL_SSC_FM_FREQ,
                            FIELD_PREP(ANA_ROPLL_SSC_FM_FREQ, 0xc));
        HDPTXPHY_UpdateBits(pReg, 0x0264, SSC_EN,
                            FIELD_PREP(SSC_EN, 0x0));
    }

    HDPTXPHY_UpdateBits(pReg, 0x0020, OVRD_LCPLL_EN | LCPLL_EN,
                        FIELD_PREP(OVRD_LCPLL_EN, 0x1) |
                        FIELD_PREP(LCPLL_EN, 0x0));
    HDPTXPHY_UpdateBits(pReg, 0x00f4, OVRD_ROPLL_EN | ROPLL_EN,
                        FIELD_PREP(OVRD_ROPLL_EN, 0x1) |
                        FIELD_PREP(ROPLL_EN, 0x1));

    HDPTXPHY_GrfWrite(&pGrfReg->CON0, HDPTXPHY_GRF_CON0_PLL_EN_MASK,
                      FIELD_PREP(HDPTXPHY_GRF_CON0_PLL_EN_MASK, 0x1));

    ret = HAL_ReadRegPollTimeoutAtomic(pGrfReg->STATUS0, status,
                                       FIELD_GET(HDPTXPHY_GRF_STATUS0_O_PLL_LOCK_DONE_MASK, status),
                                       50, 1000);
    if (ret) {
        HAL_DBG_ERR("timeout waiting for pll_lock_done\n");

        return ret;
    }

    return HAL_OK;
}

/**
 * @brief  Set link lane count.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @param  lanes: specific lane number
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_SetLanes(struct HDPTXPHY_HANDLE *pHDPTX, uint32_t lanes)
{
    struct HDPTXPHY_REG *pReg;

    HAL_ASSERT(pHDPTX != NULL);

    pReg = pHDPTX->pReg;

    HDPTXPHY_UpdateBits(pReg, 0x081c, LANE_EN,
                        FIELD_PREP(LANE_EN, HAL_GENMASK(lanes - 1, 0)));

    return HAL_OK;
}

/**
 * @brief  Set voltages.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @param  rateMBps: specific link rate in MByte per second
 * @param  lanes: specific lane number
 * @param  voltage: specific voltage swing configurations
 * @param  pre: specific pre-emphasis configurations
 * @param  dpMode: dp mode is enabled or not
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_SetVoltages(struct HDPTXPHY_HANDLE *pHDPTX,
                                    uint32_t rateMBps, uint32_t lanes,
                                    unsigned int *voltage, unsigned int *pre,
                                    HAL_Check dpMode)
{
    struct HDPTXPHY_GRF_REG *pGrfReg;
    HAL_Status ret;
    uint8_t lane;
    uint32_t status;

    HAL_ASSERT(pHDPTX != NULL);
    HAL_ASSERT(voltage != NULL);
    HAL_ASSERT(pre != NULL);

    pGrfReg = pHDPTX->pGrfReg;

    for (lane = 0; lane < lanes; lane++) {
        HAL_HDPTXPHY_SetVoltage(pHDPTX, lane, rateMBps, voltage, pre, dpMode);
    }

    HAL_CRU_ClkResetDeassert(pHDPTX->laneClkReset);

    ret = HAL_ReadRegPollTimeoutAtomic(pGrfReg->STATUS0, status,
                                       FIELD_GET(HDPTXPHY_GRF_STATUS0_O_PHY_RDY_MASK, status),
                                       50, 5000);
    if (ret) {
        HAL_DBG_ERR("timeout waiting for phy_rdy\n");

        return ret;
    }

    return HAL_OK;
}

/**
 * @brief  Global initialization.
 * @param  pHDPTX: pointer to a HDPTXPHY_HANDLE structure.
 * @param  dev: pointer to a HAL_HDPTXPHY_DEV structure.
 * @retval HAL status
 */
HAL_Status HAL_HDPTXPHY_Init(struct HDPTXPHY_HANDLE *pHDPTX, const struct HAL_HDPTXPHY_DEV *dev)
{
    HAL_ASSERT(pHDPTX != NULL);
    HAL_ASSERT(dev != NULL);
    HAL_ASSERT(IS_HDPTXPHY_INSTANCE(dev->pReg));
    HAL_ASSERT(IS_HDPTXPHY_GRF_INSTANCE(dev->pGrfReg));

    pHDPTX->pReg = dev->pReg;
    pHDPTX->pGrfReg = dev->pGrfReg;
    pHDPTX->apbClkReset = dev->apbClkReset;
    pHDPTX->initClkReset = dev->initClkReset;
    pHDPTX->cmnClkReset = dev->cmnClkReset;
    pHDPTX->laneClkReset = dev->laneClkReset;

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_HDPTXPHY_MODULE_ENABLED */
