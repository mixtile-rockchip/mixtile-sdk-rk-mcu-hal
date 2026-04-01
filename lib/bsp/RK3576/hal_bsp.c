/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2023 Rockchip Electronics Co., Ltd.
 */

#include "hal_bsp.h"

#ifdef HAL_CAN_MODULE_ENABLED
const struct HAL_CAN_DEV g_can0Dev =
{
    .pReg = CAN0,
    .sclkID = CLK_CAN0,
    .sclkGateID = CLK_CAN0_GATE,
    .pclkGateID = HCLK_CAN0_GATE,
    .irqNum = CAN0_IRQn,
};

const struct HAL_CAN_DEV g_can1Dev =
{
    .pReg = CAN1,
    .sclkID = CLK_CAN1,
    .sclkGateID = CLK_CAN1_GATE,
    .pclkGateID = HCLK_CAN1_GATE,
    .irqNum = CAN1_IRQn,
};
#endif

#ifdef HAL_CRU_MODULE_ENABLED
static struct CRU_BANK_INFO cruBanks[] = {
    CRU_BANK_CFG_FLAGS(CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(PHPTOPCRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(SECURECRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(PMU1CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(DDR0CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(DDR1CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(BIGCORECRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(LITCORECRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(CCICRU_BASE, 0x300, 0x800, 0xa00),
};

struct HAL_CRU_DEV g_cruDev = {
    .banks = cruBanks,
    .banksNum = HAL_ARRAY_SIZE(cruBanks),
};
#endif

#ifdef HAL_EDPTX_MODULE_ENABLED
const struct HAL_EDPTX_DEV g_edptx0Dev = {
    .pReg = EDPTX,
    .clkReset = SRST_RESETN_EDP0_24M,
    .apbClkReset = SRST_PRESETN_EDP0,
};
#endif

#ifdef HAL_DSMC_HOST_MODULE_ENABLED
struct HAL_DSMC_HOST g_dsmcHostDev =
{
    .pReg = DSMC,
    .clkGate = CLK_DSMC_SYS_GATE,
    .aclkGate = ACLK_DSMC_GATE,
    .pClkGate = PCLK_DSMC_GATE,
    .sclkID = CLK_DSMC,
    .sclkRootID = CLK_ROOT_DSMC,
    .maxFreq = 100000000,
    .arst = SRST_ARESETN_DSMC,
    .prst = SRST_PRESETN_DSMC,
    .irqNum = DSMC_IRQn,
    .regionMem = {
        .regionBase = 0x10000000,
        .regionSize = 0x02000000,
    },
    .dmaReq[0] = {
        .brstSize = DMA_SLAVE_BUSWIDTH_8_BYTES,
        .brstLen = 16,
        .dmaReqCh = DMA_REQ_DSMC_DMA0,
        .dmac = DMA0,
    },
    .dmaReq[1] = {
        .brstSize = DMA_SLAVE_BUSWIDTH_8_BYTES,
        .brstLen = 16,
        .dmaReqCh = DMA_REQ_DSMC_DMA1,
        .dmac = DMA0,
    },
    .dsmcHostDev = {
        .type = DEV_DSMC_LB,
        .clkMode = 0,
        .ioWidth = MCR_IOWIDTH_X8,
        .wrapSize = DSMC_BURST_WRAPSIZE_32CLK,
        .dmaReqMuxOffset = 0,
        .ChipSelCfg[0] = {
            .deviceType = DEV_DSMC_LB,
            .intEn = 0,
            .rcshi = 1,
            .wcshi = 0,
            .rcss = 0,
            .wcss = 0,
            .rcsh = 0,
            .wcsh = 0,
            .rdLatency = 2,
            .wrLatency = 2,
            .dqsDLL = {
                .rxDLLDQS[0] = 0x40,
                .rxDLLDQS[1] = 0x40,
            },
            .slvRgn[0] = {
                .attribute = RGNX_ATTR_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = true,
            },
            .slvRgn[1] = {
                .attribute = RGNX_ATTR_NO_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[2] = {
                .attribute = RGNX_ATTR_DPRA,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[3] = {
                .attribute = RGNX_ATTR_REG,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = true,
            },
        },
        .ChipSelCfg[1] = {
            .deviceType = DEV_UNKNOWN,
            .intEn = 1,
            .rcshi = 1,
            .wcshi = 0,
            .rcss = 0,
            .wcss = 0,
            .rcsh = 0,
            .wcsh = 0,
            .rdLatency = 2,
            .wrLatency = 2,
            .dqsDLL = {
                .rxDLLDQS[0] = 0x40,
                .rxDLLDQS[1] = 0x40,
            },
            .slvRgn[0] = {
                .attribute = RGNX_ATTR_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[1] = {
                .attribute = RGNX_ATTR_NO_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[2] = {
                .attribute = RGNX_ATTR_DPRA,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[3] = {
                .attribute = RGNX_ATTR_REG,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
        },
        .ChipSelCfg[2] = {
            .deviceType = DEV_UNKNOWN,
            .intEn = 2,
            .rcshi = 1,
            .wcshi = 0,
            .rcss = 0,
            .wcss = 0,
            .rcsh = 0,
            .wcsh = 0,
            .rdLatency = 2,
            .wrLatency = 2,
            .dqsDLL = {
                .rxDLLDQS[0] = 0x40,
                .rxDLLDQS[1] = 0x40,
            },
            .slvRgn[0] = {
                .attribute = RGNX_ATTR_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[1] = {
                .attribute = RGNX_ATTR_NO_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[2] = {
                .attribute = RGNX_ATTR_DPRA,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[3] = {
                .attribute = RGNX_ATTR_REG,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
        },
        .ChipSelCfg[3] = {
            .deviceType = DEV_UNKNOWN,
            .intEn = 3,
            .rcshi = 1,
            .wcshi = 0,
            .rcss = 0,
            .wcss = 0,
            .rcsh = 0,
            .wcsh = 0,
            .rdLatency = 2,
            .wrLatency = 2,
            .dqsDLL = {
                .rxDLLDQS[0] = 0x40,
                .rxDLLDQS[1] = 0x40,
            },
            .slvRgn[0] = {
                .attribute = RGNX_ATTR_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[1] = {
                .attribute = RGNX_ATTR_NO_MERGE_FIFO,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[2] = {
                .attribute = RGNX_ATTR_DPRA,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
            .slvRgn[3] = {
                .attribute = RGNX_ATTR_REG,
                .caAddrWidth = 0,
                .dummyClkNum = 1,
                .cs0BeCtrled = 0,
                .cs0Ctrl = 0,
                .status = false,
            },
        },
    },
};
#endif  /* End of HAL_DSMC_HOST_MODULE_ENABLED */

#ifdef HAL_FLEXBUS_MODULE_ENABLED
const struct HAL_FLEXBUS_DEV g_flexbusDev =
{
    .pReg = FLEXBUS,
    .txclkID = CLK_HSGPIO_TX,
    .rxclkID = CLK_HSGPIO_RX,
    .txclkGateID = CLK_FLEXBUS_TX_GATE,
    .rxclkGateID = CLK_FLEXBUS_RX_GATE,
    .aclkGateID = ACLK_FLEXBUS_GATE,
    .hclkGateID = HCLK_FLEXBUS_GATE,
    .irqNum = FLEXBUS_IRQn,
    .opMode = {
#if defined(HAL_FLEXBUS_DAC_MODULE_ENABLED)
        .opMode0 = FLEXBUS0_OPMODE_DAC,
#elif defined(HAL_FLEXBUS_SPI_MODULE_ENABLED)
        .opMode0 = FLEXBUS0_OPMODE_SPI,
#endif
#if defined(HAL_FLEXBUS_ADC_MODULE_ENABLED)
        .opMode1 = FLEXBUS1_OPMODE_ADC,
#endif
    },
};

#ifdef HAL_FLEXBUS_ADC_MODULE_ENABLED
const struct HAL_FLEXBUS_ADC_DEV g_flexbusADCDev =
{
    .refclkID = REF_CLK1_OUT_PLL,
    .refclkGateID = REF_CLK1_OUT_PLL_GATE,
};
#endif
#endif

#ifdef HAL_FSPI_MODULE_ENABLED
struct HAL_FSPI_HOST g_fspi0Dev =
{
    .instance = FSPI0,
    .sclkGate = SCLK_FSPI_X2_GATE,
    .hclkGate = HCLK_FSPI_GATE,
    .xipClkGate = 0,
    .sclkID = SCLK_FSPI_X2,
    .irqNum = FSPI0_IRQn,
    .xipMemCode = 0,
    .xipMemData = 0,
    .maxDllCells = 0xFF,
    .xmmcDev[0] =
    {
        .type = DEV_NOR,
    },
};

struct HAL_FSPI_HOST g_fspi1Dev =
{
    .instance = FSPI1,
    .sclkGate = SCLK_FSPI1_X2_GATE,
    .hclkGate = HCLK_FSPI1_GATE,
    .xipClkGate = 0,
    .sclkID = SCLK_FSPI1_X2,
    .irqNum = FSPI1_IRQn,
    .xipMemCode = 0,
    .xipMemData = 0,
    .maxDllCells = 0xFF,
    .xmmcDev[0] =
    {
        .type = DEV_NOR,
    },
};
#endif

#ifdef HAL_GMAC_MODULE_ENABLED
const struct HAL_GMAC_DEV g_gmac0Dev =
{
    .pReg = GMAC0,
    .clkID125M = CLK_GMAC0_125M_SRC,
    .clkID50M = CLK_GMAC0_RMII_CRU,
    .clkGateID125M = CLK_MATRIX_GMAC0_125M_SRC_GATE,
    .clkGateID50M = CLK_GMAC0_RMII_CRU_GATE,
    .pclkID = PCLK_BUS_ROOT,
    .pclkGateID = PCLK_GMAC0_GATE,
#ifdef HAL_GMAC_PTP_FEATURE_ENABLED
    .ptpClkID = CLK_GMAC0_PTP_REF,
    .ptpClkGateID = CLK_GMAC0_PTP_REF_GATE,
#endif
    .irqNum = GMAC0_IRQn,
};

const struct HAL_GMAC_DEV g_gmac1Dev =
{
    .pReg = GMAC1,
    .clkID125M = CLK_GMAC1_125M_SRC,
    .clkID50M = CLK_GMAC1_RMII_CRU,
    .clkGateID125M = CLK_MATRIX_GMAC1_125M_SRC_GATE,
    .clkGateID50M = CLK_GMAC1_RMII_CRU_GATE,
    .pclkID = PCLK_BUS_ROOT,
    .pclkGateID = PCLK_GMAC1_GATE,
#ifdef HAL_GMAC_PTP_FEATURE_ENABLED
    .ptpClkID = CLK_GMAC1_PTP_REF,
    .ptpClkGateID = CLK_GMAC1_PTP_REF_GATE,
#endif
    .irqNum = GMAC1_IRQn,
};
#endif

#ifdef HAL_HDPTXPHY_MODULE_ENABLED
const struct HAL_HDPTXPHY_DEV g_hdptxphy0Dev = {
    .pReg = HDPTXPHY,
    .pGrfReg = HDPTXPHY_GRF,
    .apbClkReset = SRST_PRESETN_HDPTX_APB,
    .initClkReset = SRST_RESETN_HDPTX_INIT,
    .cmnClkReset = SRST_RESETN_HDPTX_CMN,
    .laneClkReset = SRST_RESETN_HDPTX_LANE,
};
#endif

#ifdef HAL_I2C_MODULE_ENABLED
const struct HAL_I2C_DEV g_i2c0Dev =
{
    .pReg = I2C0,
    .irqNum = I2C0_IRQn,
    .clkID = CLK_I2C0,
    .clkGateID = CLK_I2C0_GATE,
    .pclkGateID = PCLK_I2C0_GATE,
};

const struct HAL_I2C_DEV g_i2c1Dev =
{
    .pReg = I2C1,
    .irqNum = I2C1_IRQn,
    .clkID = CLK_I2C1,
    .clkGateID = CLK_I2C1_GATE,
    .pclkGateID = PCLK_I2C1_GATE,
};

const struct HAL_I2C_DEV g_i2c2Dev =
{
    .pReg = I2C2,
    .irqNum = I2C2_IRQn,
    .clkID = CLK_I2C2,
    .clkGateID = CLK_I2C2_GATE,
    .pclkGateID = PCLK_I2C2_GATE,
};

const struct HAL_I2C_DEV g_i2c3Dev =
{
    .pReg = I2C3,
    .irqNum = I2C3_IRQn,
    .clkID = CLK_I2C3,
    .clkGateID = CLK_I2C3_GATE,
    .pclkGateID = PCLK_I2C3_GATE,
};

const struct HAL_I2C_DEV g_i2c4Dev =
{
    .pReg = I2C4,
    .irqNum = I2C4_IRQn,
    .clkID = CLK_I2C4,
    .clkGateID = CLK_I2C4_GATE,
    .pclkGateID = PCLK_I2C4_GATE,
};

const struct HAL_I2C_DEV g_i2c5Dev =
{
    .pReg = I2C5,
    .irqNum = I2C5_IRQn,
    .clkID = CLK_I2C5,
    .clkGateID = CLK_I2C5_GATE,
    .pclkGateID = PCLK_I2C5_GATE,
};

const struct HAL_I2C_DEV g_i2c6Dev =
{
    .pReg = I2C6,
    .irqNum = I2C6_IRQn,
    .clkID = CLK_I2C6,
    .clkGateID = CLK_I2C6_GATE,
    .pclkGateID = PCLK_I2C6_GATE,
};

const struct HAL_I2C_DEV g_i2c7Dev =
{
    .pReg = I2C7,
    .irqNum = I2C7_IRQn,
    .clkID = CLK_I2C7,
    .clkGateID = CLK_I2C7_GATE,
    .pclkGateID = PCLK_I2C7_GATE,
};

const struct HAL_I2C_DEV g_i2c8Dev =
{
    .pReg = I2C8,
    .irqNum = I2C8_IRQn,
    .clkID = CLK_I2C8,
    .clkGateID = CLK_I2C8_GATE,
    .pclkGateID = PCLK_I2C8_GATE,
};

const struct HAL_I2C_DEV g_i2c9Dev =
{
    .pReg = I2C9,
    .irqNum = I2C9_IRQn,
    .clkID = CLK_I2C9,
    .clkGateID = CLK_I2C9_GATE,
    .pclkGateID = PCLK_I2C9_GATE,
};
#endif /* HAL_I2C_MODULE_ENABLED */

#ifdef HAL_MIPI_DCPHY_MODULE_ENABLED
const struct HAL_MIPI_DCPHY_DEV g_mipi_dcphy0Dev = {
    .pReg = DCPHY,
    .pGrfReg = DCPHY_GRF,
    .apbClkReset = SRST_PRESETN_MIPI_DCPHY,
    .mphyClkReset = SRST_MRESETN_MIPI_DCPHY,
    .maxCphyBw = 1700000000ULL,
    .maxDphyBw = 2500000000ULL,
};
#endif /* HAL_MIPI_DCPHY_MODULE_ENABLE*/

#ifdef HAL_MIPI_DSI2_MODULE_ENABLED
const struct HAL_MIPI_DSI2_DEV g_dsi2_tx0Dev = {
    .pReg = DSI2,
    .pGrfReg = VO0_GRF,
    .clkReset = SRST_RESETN_DSIHOST0,
    .apbClkReset = SRST_PRESETN_DSIHOST0,
    .autoCalcMode = true,
    .sysClk = 234000000ULL,
    .dphyMaxBitRatePerLane = 2500000000ULL,
    .cphyMaxSymbolRatePerLane = 1700000000ULL,
};
#endif /* HAL_MIPI_DSI2_MODULE_ENABLED */

#ifdef HAL_PCIE_MODULE_ENABLED
struct HAL_PCIE_DEV g_pcie0Dev =
{
    .apbBase = PCIE0_APB_BASE,
    .dbiBase = PCIE0_DBI_BASE,
    .cfgBase = 0x20000000,
    .lanes = 1,
    .gen = 2,
    .firstBusNo = 0x0,
#if defined(HAL_AP_CORE)
    .legacyIrqNum = PCIE0_LEGACY_IRQn,
#else
    .legacyIrqNum = 0,
#endif
};

struct HAL_PCIE_DEV g_pcie1Dev =
{
    .apbBase = PCIE1_APB_BASE,
    .dbiBase = PCIE1_DBI_BASE,
    .cfgBase = 0x21000000,
    .lanes = 1,
    .gen = 2,
    .firstBusNo = 0x20,
#if defined(HAL_AP_CORE)
    .legacyIrqNum = PCIE1_LEGACY_IRQn,
#else
    .legacyIrqNum = 0,
#endif
};
#endif

#ifdef HAL_PDM_MODULE_ENABLED
struct HAL_PDM_DEV g_pdm0Dev =
{
    .pReg = PDM0,
    .mclk = MCLK_PDM0,
    .clkOut = CLK_PDM0_OUT,
    .clkOutRate = 2400000,
    .gain = 0xaf,
};
#endif

#ifdef HAL_PL330_MODULE_ENABLED
struct HAL_PL330_DEV g_pl330Dev0 =
{
    .pReg = DMA0,
    .peripReqType = BURST,
    .irq[0] = DMAC0_IRQn,
    .irq[1] = DMAC0_ABORT_IRQn,
    .clkGate = ACLK_DMAC0_GATE,
    .pd = 0,
};

struct HAL_PL330_DEV g_pl330Dev1 =
{
    .pReg = DMA1,
    .peripReqType = BURST,
    .irq[0] = DMAC1_IRQn,
    .irq[1] = DMAC1_ABORT_IRQn,
    .clkGate = ACLK_DMAC1_GATE,
    .pd = 0,
};

struct HAL_PL330_DEV g_pl330Dev2 =
{
    .pReg = DMA2,
    .peripReqType = BURST,
    .irq[0] = DMAC2_IRQn,
    .irq[1] = DMAC2_ABORT_IRQn,
    .clkGate = ACLK_DMAC2_GATE,
    .pd = 0,
};
#endif

#ifdef HAL_PWM_MODULE_ENABLED
const struct HAL_PWM_DEV g_pwm0Dev =
{
    .pReg = PWM0,
    .clkID = CLK_PMU1PWM,
    .clkGateID = CLK_PMU1PWM_GATE,
    .pclkGateID = PCLK_PMU1PWM_GATE,
#if defined(HAL_AP_CORE) || defined(HAL_BUS_MCU_CORE)
    .irqNum[0] = PWM0_CH0_IRQn,
    .irqNum[1] = PWM0_CH1_IRQn,
#else
    .irqNum[0] = PWM_CH0_IRQn,
    .irqNum[1] = PWM_CH1_IRQn,
#endif
};

#if defined(HAL_AP_CORE) || defined(HAL_BUS_MCU_CORE)
const struct HAL_PWM_DEV g_pwm1Dev =
{
    .pReg = PWM1,
    .clkID = CLK_PWM1,
    .clkGateID = CLK_PWM1_GATE,
    .pclkGateID = PCLK_PWM1_GATE,
    .irqNum[0] = PWM1_CH0_IRQn,
    .irqNum[1] = PWM1_CH1_IRQn,
    .irqNum[2] = PWM1_CH2_IRQn,
    .irqNum[3] = PWM1_CH3_IRQn,
    .irqNum[4] = PWM1_CH4_IRQn,
    .irqNum[5] = PWM1_CH5_IRQn,
};

const struct HAL_PWM_DEV g_pwm2Dev =
{
    .pReg = PWM2,
    .clkID = CLK_PWM2,
    .clkGateID = CLK_PWM2_GATE,
    .pclkGateID = PCLK_PWM2_GATE,
    .irqNum[0] = PWM2_CH0_IRQn,
    .irqNum[1] = PWM2_CH1_IRQn,
    .irqNum[2] = PWM2_CH2_IRQn,
    .irqNum[3] = PWM2_CH3_IRQn,
    .irqNum[4] = PWM2_CH4_IRQn,
    .irqNum[5] = PWM2_CH5_IRQn,
    .irqNum[6] = PWM2_CH6_IRQn,
    .irqNum[7] = PWM2_CH7_IRQn,
};
#endif
#endif

#ifdef HAL_SPI_MODULE_ENABLED
const struct HAL_SPI_DEV g_spi0Dev = {
    .base = SPI0_BASE,
    .clkId = CLK_SPI0,
    .clkGateID = CLK_SPI0_GATE,
    .pclkGateID = PCLK_SPI0_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI0_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA_REQ_SPI0_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI0_BASE + 0x400,
        .dmac = DMA0,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI0_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI0_BASE + 0x800,
        .dmac = DMA0,
    },
};

const struct HAL_SPI_DEV g_spi1Dev = {
    .base = SPI1_BASE,
    .clkId = CLK_SPI1,
    .clkGateID = CLK_SPI1_GATE,
    .pclkGateID = PCLK_SPI1_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI1_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA_REQ_SPI1_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI1_BASE + 0x400,
        .dmac = DMA0,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI1_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI1_BASE + 0x800,
        .dmac = DMA0,
    },
};

const struct HAL_SPI_DEV g_spi2Dev = {
    .base = SPI2_BASE,
    .clkId = CLK_SPI2,
    .clkGateID = CLK_SPI2_GATE,
    .pclkGateID = PCLK_SPI2_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI2_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA_REQ_SPI2_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI2_BASE + 0x400,
        .dmac = DMA1,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI2_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI2_BASE + 0x800,
        .dmac = DMA1,
    },
};

const struct HAL_SPI_DEV g_spi3Dev = {
    .base = SPI3_BASE,
    .clkId = CLK_SPI3,
    .clkGateID = CLK_SPI3_GATE,
    .pclkGateID = PCLK_SPI3_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI3_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA_REQ_SPI3_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI3_BASE + 0x400,
        .dmac = DMA1,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI3_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI3_BASE + 0x800,
        .dmac = DMA1,
    },
};

const struct HAL_SPI_DEV g_spi4Dev = {
    .base = SPI4_BASE,
    .clkId = CLK_SPI4,
    .clkGateID = CLK_SPI4_GATE,
    .pclkGateID = PCLK_SPI4_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI4_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA_REQ_SPI4_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI4_BASE + 0x400,
        .dmac = DMA2,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI4_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI4_BASE + 0x800,
        .dmac = DMA2,
    },
};
#endif

#ifdef HAL_UART_MODULE_ENABLED
const struct HAL_UART_DEV g_uart0Dev =
{
    .pReg = UART0,
    .irqNum = UART0_IRQn,
    .sclkID = SCLK_UART0,
    .sclkGateID = SCLK_UART0_GATE,
    .pclkGateID = PCLK_UART0_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart1Dev =
{
    .pReg = UART1,
    .irqNum = UART1_IRQn,
    .sclkID = SCLK_UART1,
    .sclkGateID = SCLK_UART1_GATE,
    .pclkGateID = PCLK_UART1_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart2Dev =
{
    .pReg = UART2,
    .irqNum = UART2_IRQn,
    .sclkID = SCLK_UART2,
    .sclkGateID = SCLK_UART2_GATE,
    .pclkGateID = PCLK_UART2_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart3Dev =
{
    .pReg = UART3,
    .irqNum = UART3_IRQn,
    .sclkID = SCLK_UART3,
    .sclkGateID = SCLK_UART3_GATE,
    .pclkGateID = PCLK_UART3_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart4Dev =
{
    .pReg = UART4,
    .irqNum = UART4_IRQn,
    .sclkID = SCLK_UART4,
    .sclkGateID = SCLK_UART4_GATE,
    .pclkGateID = PCLK_UART4_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart5Dev =
{
    .pReg = UART5,
    .irqNum = UART5_IRQn,
    .sclkID = SCLK_UART5,
    .sclkGateID = SCLK_UART5_GATE,
    .pclkGateID = PCLK_UART5_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart6Dev =
{
    .pReg = UART6,
    .irqNum = UART6_IRQn,
    .sclkID = SCLK_UART6,
    .sclkGateID = SCLK_UART6_GATE,
    .pclkGateID = PCLK_UART6_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart7Dev =
{
    .pReg = UART7,
    .irqNum = UART7_IRQn,
    .sclkID = SCLK_UART7,
    .sclkGateID = SCLK_UART7_GATE,
    .pclkGateID = PCLK_UART7_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart8Dev =
{
    .pReg = UART8,
    .irqNum = UART8_IRQn,
    .sclkID = SCLK_UART8,
    .sclkGateID = SCLK_UART8_GATE,
    .pclkGateID = PCLK_UART8_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart9Dev =
{
    .pReg = UART9,
    .irqNum = UART9_IRQn,
    .sclkID = SCLK_UART9,
    .sclkGateID = SCLK_UART9_GATE,
    .pclkGateID = PCLK_UART9_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart10Dev =
{
    .pReg = UART10,
    .irqNum = UART10_IRQn,
    .sclkID = SCLK_UART10,
    .sclkGateID = SCLK_UART10_GATE,
    .pclkGateID = PCLK_UART10_GATE,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart11Dev =
{
    .pReg = UART11,
    .irqNum = UART11_IRQn,
    .sclkID = SCLK_UART11,
    .sclkGateID = SCLK_UART11_GATE,
    .pclkGateID = PCLK_UART11_GATE,
    .isAutoFlow = false,
};
#endif

#ifdef HAL_VDMA_MODULE_ENABLED
struct HAL_VDMA_DEV g_vdma0Dev =
{
    .pReg = VDMA,
    .vsAddr = PDM0_BASE + PDM_INCR_RXDR_OFFSET,
};
#endif

#ifdef HAL_VOP2_MODULE_ENABLED
const struct HAL_VOP2_DEV g_vop2Dev =
{
    .irqNum = VOP_SYS_IRQn,
    .vpIrqNum[0] = VOP_VP0_IRQn,
    .vpIrqNum[1] = VOP_VP1_IRQn,
    .vpIrqNum[2] = VOP_VP2_IRQn,
};
#endif

#ifdef HAL_TRNG_MODULE_ENABLED
const struct HAL_TRNG_DEV g_trngnsDev =
{
    .pReg = TRNG0,
};

const struct HAL_TRNG_DEV g_trngsDev =
{
    .pReg = TRNG1,
};
#endif

void BSP_Init(void)
{
#ifdef HAL_TRNG_MODULE_ENABLED
    HAL_TRNG_Init(&g_trngnsDev);
#endif
}

void BSP_SetLoaderFlag(void)
{
}
