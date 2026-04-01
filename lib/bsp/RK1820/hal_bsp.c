/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_bsp.h"

#if defined(HAL_CRU_MODULE_ENABLED)
static struct CRU_BANK_INFO cruBanks[] = {
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 0, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 1, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 2, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 3, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 4, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 5, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 6, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(LOCSYS_CRU_BASE, 7, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(SUBSYS_CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(PVTPLLRISCV_BASE, 2, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(INT_ADDR_TO_MESH_ADDR(PVTPLLRISCV_BASE, 4, 1), 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(PVTPLLNNS_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(PVTPLLCPU_BASE, 0x300, 0x800, 0xa00),
};

struct HAL_CRU_DEV g_cruDev = {
    .banks = cruBanks,
    .banksNum = HAL_ARRAY_SIZE(cruBanks),
};
#endif

#ifdef HAL_FSPI_MODULE_ENABLED
struct HAL_FSPI_HOST g_fspi0Dev =
{
    .instance = FSPI,
    .sclkGate = SCLK_FSPI_X2_GATE,
    .hclkGate = HCLK_FSPI_GATE,
    .xipClkGate = 0,
    .sclkID = SCLK_FSPI_X2,
    .irqNum = FSPI_IRQn,
    .xipMemCode = 0,
    .xipMemData = 0,
    .maxDllCells = 0x17F,
    .txDllCells[0] = 0xa,
    .txDllCells[1] = 0x7,
    .xmmcDev[0] =
    {
        .type = DEV_NOR,
    },
};
#endif

#ifdef HAL_GMAC_MODULE_ENABLED
const struct HAL_GMAC_DEV g_gmac0Dev =
{
    .pReg = GMAC,
    .clkID125M = CLK_GMAC_125M,
    .clkID50M = CLK_GMAC_125M,
    .clkGateID125M = CLK_MATRIX_GMAC_125M_SRC_GATE,
    .clkGateID50M = CLK_MATRIX_GMAC_125M_SRC_GATE,
    .pclkID = PCLK_PERI_ROOT,
    .pclkGateID = PCLK_GMAC_GATE,
    #ifdef HAL_GMAC_PTP_FEATURE_ENABLED
    .ptpClkID = CLK_GMAC_PTP_REF,
    .ptpClkGateID = CLK_GMAC_PTP_REF_SRC_GATE,
    #endif
    .irqNum = GMAC0_SBD_IRQn,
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
    .runtimeID = PM_RUNTIME_ID_I2C0,
};

const struct HAL_I2C_DEV g_i2c1Dev =
{
    .pReg = I2C1,
    .irqNum = I2C1_IRQn,
    .clkID = CLK_I2C1,
    .clkGateID = CLK_I2C1_GATE,
    .pclkGateID = PCLK_I2C1_GATE,
    .runtimeID = PM_RUNTIME_ID_I2C1,
};

const struct HAL_I2C_DEV g_i2c2Dev =
{
    .pReg = I2C2,
    .irqNum = I2C2_IRQn,
    .clkID = CLK_I2C2,
    .clkGateID = CLK_I2C2_GATE,
    .pclkGateID = PCLK_I2C2_GATE,
    .runtimeID = PM_RUNTIME_ID_I2C2,
};

const struct HAL_I2C_DEV g_i2c3Dev =
{
    .pReg = I2C3,
    .irqNum = I2C3_IRQn,
    .clkID = CLK_I2C3,
    .clkGateID = CLK_I2C3_GATE,
    .pclkGateID = PCLK_I2C3_GATE,
    .runtimeID = PM_RUNTIME_ID_I2C3,
};

const struct HAL_I2C_DEV g_i2c4Dev =
{
    .pReg = I2C4,
    .irqNum = I2C4_IRQn,
    .clkID = CLK_I2C4,
    .clkGateID = CLK_I2C4_GATE,
    .pclkGateID = PCLK_I2C4_GATE,
    .runtimeID = PM_RUNTIME_ID_I2C4,
};
#endif

#ifdef HAL_ICC_MODULE_ENABLED
#define ICC_DEV(NAME, ID, QOS, SHAPING, P0, P1) \
    [ID] = { .name = NAME, .id = ID, .reg = { .pQos = QOS, .pShaping = SHAPING}, .defP0 = P0, .defP1 = P1 }

const struct HAL_ICC_DEV g_iccDev[] =
{
    ICC_DEV("FSPI", ICC_FSPI, FSPI_QOSGENERATOR, FSPI_SHAPING, 4, 4),
    ICC_DEV("GMAC", ICC_GMAC, GMAC_QOSGENERATOR, GMAC_SHAPING, 4, 4),
    ICC_DEV("PCIE2_0", ICC_PCIE2_0, PCIE2_0_QOSGENERATOR, PCIE2_0_SHAPING, 1, 1),
    ICC_DEV("PCIE2_1", ICC_PCIE2_1, PCIE2_1_QOSGENERATOR, PCIE2_1_SHAPING, 1, 1),
    ICC_DEV("RGA", ICC_RGA, RGA_QOSGENERATOR, RGA_SHAPING, 2, 2),
    ICC_DEV("SRV_M0", ICC_SRV_M0, SRV_M0_QOSGENERATOR, SRV_M0_SHAPING, 3, 3),
    ICC_DEV("SRV_MP", ICC_SRV_MP, SRV_MP_QOSGENERATOR, SRV_MP_SHAPING, 3, 3),
    ICC_DEV("RKCE", ICC_RKCE, RKCE_QOSGENERATOR, RKCE_SHAPING, 0, 0),
    ICC_DEV("RKDMA", ICC_RKDMA, RKDMA_QOSGENERATOR, RKDMA_SHAPING, 0, 0),
    ICC_DEV("RKJPEG", ICC_RKJPEG, RKJPEG_QOSGENERATOR, RKJPEG_SHAPING, 2, 2),
    ICC_DEV("SDMMC", ICC_SDMMC, SDMMC_QOSGENERATOR, SDMMC_SHAPING, 4, 4),
    ICC_DEV("USB2", ICC_USB2, USB2_QOSGENERATOR, USB2_SHAPING, 4, 4),
    ICC_DEV("USB3", ICC_USB3, USB3_QOSGENERATOR, USB3_SHAPING, 4, 4),
    ICC_DEV("VRV_M0_N2", ICC_VRV_M0_N2, VRV_M0_N2_QOSGENERATOR, VRV_M0_N2_SHAPING, 3, 3),
    ICC_DEV("VRV_M0_N4", ICC_VRV_M0_N4, VRV_M0_N4_QOSGENERATOR, VRV_M0_N4_SHAPING, 3, 3),
    ICC_DEV("VRV_MP_N2", ICC_VRV_MP_N2, VRV_MP_N2_QOSGENERATOR, VRV_MP_N2_SHAPING, 3, 3),
    ICC_DEV("VRV_MP_N4", ICC_VRV_MP_N4, VRV_MP_N4_QOSGENERATOR, VRV_MP_N4_SHAPING, 3, 3),
    ICC_DEV("NPU_M0_N0", ICC_NPU_M0_N0, NPU_M0_QOSGENERATOR(0), NPU_M0_SHAPING(0), 1, 1),
    ICC_DEV("NPU_M0_N1", ICC_NPU_M0_N1, NPU_M0_QOSGENERATOR(1), NPU_M0_SHAPING(1), 1, 1),
    ICC_DEV("NPU_M0_N2", ICC_NPU_M0_N2, NPU_M0_QOSGENERATOR(2), NPU_M0_SHAPING(2), 1, 1),
    ICC_DEV("NPU_M0_N3", ICC_NPU_M0_N3, NPU_M0_QOSGENERATOR(3), NPU_M0_SHAPING(3), 1, 1),
    ICC_DEV("NPU_M0_N4", ICC_NPU_M0_N4, NPU_M0_QOSGENERATOR(4), NPU_M0_SHAPING(4), 1, 1),
    ICC_DEV("NPU_M0_N5", ICC_NPU_M0_N5, NPU_M0_QOSGENERATOR(5), NPU_M0_SHAPING(5), 1, 1),
    ICC_DEV("NPU_M0_N6", ICC_NPU_M0_N6, NPU_M0_QOSGENERATOR(6), NPU_M0_SHAPING(6), 1, 1),
    ICC_DEV("NPU_M0_N7", ICC_NPU_M0_N7, NPU_M0_QOSGENERATOR(7), NPU_M0_SHAPING(7), 1, 1),
    ICC_DEV("NPU_M1_N0", ICC_NPU_M1_N0, NPU_M1_QOSGENERATOR(0), NPU_M1_SHAPING(0), 1, 1),
    ICC_DEV("NPU_M1_N1", ICC_NPU_M1_N1, NPU_M1_QOSGENERATOR(1), NPU_M1_SHAPING(1), 1, 1),
    ICC_DEV("NPU_M1_N2", ICC_NPU_M1_N2, NPU_M1_QOSGENERATOR(2), NPU_M1_SHAPING(2), 1, 1),
    ICC_DEV("NPU_M1_N3", ICC_NPU_M1_N3, NPU_M1_QOSGENERATOR(3), NPU_M1_SHAPING(3), 1, 1),
    ICC_DEV("NPU_M1_N4", ICC_NPU_M1_N4, NPU_M1_QOSGENERATOR(4), NPU_M1_SHAPING(4), 1, 1),
    ICC_DEV("NPU_M1_N5", ICC_NPU_M1_N5, NPU_M1_QOSGENERATOR(5), NPU_M1_SHAPING(5), 1, 1),
    ICC_DEV("NPU_M1_N6", ICC_NPU_M1_N6, NPU_M1_QOSGENERATOR(6), NPU_M1_SHAPING(6), 1, 1),
    ICC_DEV("NPU_M1_N7", ICC_NPU_M1_N7, NPU_M1_QOSGENERATOR(7), NPU_M1_SHAPING(7), 1, 1),
    ICC_DEV("NPU_M2_N0", ICC_NPU_M2_N0, NPU_M2_QOSGENERATOR(0), NPU_M2_SHAPING(0), 1, 1),
    ICC_DEV("NPU_M2_N1", ICC_NPU_M2_N1, NPU_M2_QOSGENERATOR(1), NPU_M2_SHAPING(1), 1, 1),
    ICC_DEV("NPU_M2_N2", ICC_NPU_M2_N2, NPU_M2_QOSGENERATOR(2), NPU_M2_SHAPING(2), 1, 1),
    ICC_DEV("NPU_M2_N3", ICC_NPU_M2_N3, NPU_M2_QOSGENERATOR(3), NPU_M2_SHAPING(3), 1, 1),
    ICC_DEV("NPU_M2_N4", ICC_NPU_M2_N4, NPU_M2_QOSGENERATOR(4), NPU_M2_SHAPING(4), 1, 1),
    ICC_DEV("NPU_M2_N5", ICC_NPU_M2_N5, NPU_M2_QOSGENERATOR(5), NPU_M2_SHAPING(5), 1, 1),
    ICC_DEV("NPU_M2_N6", ICC_NPU_M2_N6, NPU_M2_QOSGENERATOR(6), NPU_M2_SHAPING(6), 1, 1),
    ICC_DEV("NPU_M2_N7", ICC_NPU_M2_N7, NPU_M2_QOSGENERATOR(7), NPU_M2_SHAPING(7), 1, 1),
    ICC_DEV("NPU_M3_N0", ICC_NPU_M3_N0, NPU_M3_QOSGENERATOR(0), NULL, 1, 1),
    ICC_DEV("NPU_M3_N1", ICC_NPU_M3_N1, NPU_M3_QOSGENERATOR(1), NULL, 1, 1),
    ICC_DEV("NPU_M3_N2", ICC_NPU_M3_N2, NPU_M3_QOSGENERATOR(2), NULL, 1, 1),
    ICC_DEV("NPU_M3_N3", ICC_NPU_M3_N3, NPU_M3_QOSGENERATOR(3), NULL, 1, 1),
    ICC_DEV("NPU_M3_N4", ICC_NPU_M3_N4, NPU_M3_QOSGENERATOR(4), NULL, 1, 1),
    ICC_DEV("NPU_M3_N5", ICC_NPU_M3_N5, NPU_M3_QOSGENERATOR(5), NULL, 1, 1),
    ICC_DEV("NPU_M3_N6", ICC_NPU_M3_N6, NPU_M3_QOSGENERATOR(6), NULL, 1, 1),
    ICC_DEV("NPU_M3_N7", ICC_NPU_M3_N7, NPU_M3_QOSGENERATOR(7), NULL, 1, 1),
    ICC_DEV("RKMESH_N0", ICC_RKMESH_N0, NULL, RKMESH_SHAPING(0), 0, 0),
    ICC_DEV("RKMESH_N1", ICC_RKMESH_N1, NULL, RKMESH_SHAPING(1), 0, 0),
    ICC_DEV("RKMESH_N2", ICC_RKMESH_N2, NULL, RKMESH_SHAPING(2), 0, 0),
    ICC_DEV("RKMESH_N3", ICC_RKMESH_N3, NULL, RKMESH_SHAPING(3), 0, 0),
    ICC_DEV("RKMESH_N4", ICC_RKMESH_N4, NULL, RKMESH_SHAPING(4), 0, 0),
    ICC_DEV("RKMESH_N5", ICC_RKMESH_N5, NULL, RKMESH_SHAPING(5), 0, 0),
    ICC_DEV("RKMESH_N6", ICC_RKMESH_N6, NULL, RKMESH_SHAPING(6), 0, 0),
    ICC_DEV("RKMESH_N7", ICC_RKMESH_N7, NULL, RKMESH_SHAPING(7), 0, 0),
};
#endif /* HAL_ICC_MODULE_ENABLED */

#ifdef HAL_PCIE_COMBPHY_MODULE_ENABLED
static struct HAL_PCIE_COMBPHY_DEV g_pcie0PhyDev =
{
    .phyBase = COMB_PIPE_PHY0_BASE,
    .cruBase = SUBSYS_CRU_BASE,
    .phyGrfBase = COMB_PIPE_PHY0_GRF_BASE,
    .pcieApbBase = PCIE0_APB_BASE,
    .isRC = false,
};

static struct HAL_PCIE_COMBPHY_DEV g_pcie1PhyDev =
{
    .phyBase = COMB_PIPE_PHY1_BASE,
    .cruBase = SUBSYS_CRU_BASE,
    .phyGrfBase = COMB_PIPE_PHY1_GRF_BASE,
    .pcieApbBase = PCIE1_APB_BASE,
    .isRC = true,
};
#endif

#ifdef HAL_PCIE_MODULE_ENABLED
struct HAL_PCIE_DEV g_pcie0Dev =
{
    .apbBase = PCIE0_APB_BASE,
    .dbiBase = PCIE0_DBI_BASE,
    .lanes = 1,
    .gen = 2,
    .legacyIrqNum = PCIE0_LEGACY_IRQn,
    .sysIrqNum = PCIE0_SYS_IRQn,
    .rasdesBase = 0x1a0,
    .resbarBase = 0x2b8,
#ifdef HAL_PCIE_COMBPHY_MODULE_ENABLED
    .phy = &g_pcie0PhyDev,
#endif
};

struct HAL_PCIE_DEV g_pcie1Dev =
{
    .apbBase = PCIE1_APB_BASE,
    .dbiBase = PCIE1_DBI_BASE,
    .mmioLow = PCIE1_SLV_BASE,
    .mmioHigh = PCIE1_SLV_HIGH_MEM_BASE,
    .lanes = 1,
    .gen = 2,
    .legacyIrqNum = PCIE1_LEGACY_IRQn,
    .sysIrqNum = PCIE1_SYS_IRQn,
    .rasdesBase = 0x1a0,
    .resbarBase = 0x2b8,
#ifdef HAL_PCIE_COMBPHY_MODULE_ENABLED
    .phy = &g_pcie1PhyDev,
#endif
};
#endif

#ifdef HAL_PINCTRL_MODULE_ENABLED
static struct PINCTRL_BANK_INFO pinBanks[] = {
    { .iocBase = GPIO0_IOC_BASE, },
    { .iocBase = GPIO1_IOC_BASE, },
};

const struct HAL_PINCTRL_DEV g_pinDev = {
    .banks = pinBanks,
    .banksNum = HAL_ARRAY_SIZE(pinBanks),
};
#endif

#ifdef HAL_PWM_MODULE_ENABLED
const struct HAL_PWM_DEV g_pwm0Dev =
{
    .pReg = PWM0,
    .clkID = CLK_PWM,
    .clkGateID = CLK_PWM_GATE,
    .pclkGateID = PCLK_PWM_GATE,
    .irqNum[0] = PWM_INT0_IRQn,
    .irqNum[1] = PWM_INT1_IRQn,
    .irqNum[2] = PWM_INT2_IRQn,
    .irqNum[3] = PWM_INT3_IRQn,
    .irqNum[4] = PWM_INT4_IRQn,
    .irqNum[5] = PWM_INT5_IRQn,
    .irqNum[6] = PWM_INT6_IRQn,
    .irqNum[7] = PWM_INT7_IRQn,
};
#endif

#ifdef HAL_RKDMA_MODULE_ENABLED
struct HAL_RKDMA_DEV g_rkdma0Dev =
{
    .pReg = DMA,
    .irqNum = DMAC_IRQn,
    .irqMask = HAL_GENMASK_ULL(23, 0),
};
#endif

#ifdef HAL_SAI_MODULE_ENABLED
struct HAL_SAI_DEV g_sai0Dev =
{
    .pReg = SAI,
    .mclk = MCLK_SAI_SRC,
    .mclkGate = MCLK_SAI_GATE,
    .bclkFs = 64,
    .rxDmaData =
    {
        .addr = SAI_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA_REQ_SAI_RX,
        .dmac = DMA,
    },
    .txDmaData =
    {
        .addr = SAI_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA_REQ_SAI_TX,
        .dmac = DMA,
    },
};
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
        .dmac = DMA,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI0_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI0_BASE + 0x800,
        .dmac = DMA,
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
        .dmac = DMA,
    },
    .rxDma = {
        .channel = DMA_REQ_SPI1_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI1_BASE + 0x800,
        .dmac = DMA,
    },
};
#endif  /* End of HAL_SPI_MODULE_ENABLED */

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

#ifdef HAL_UART_MODULE_ENABLED
struct HAL_UART_DEV g_uart0Dev =
{
    .pReg = UART0,
    .sclkID = SCLK_UART0,
    .sclkGateID = SCLK_UART0_GATE,
    .pclkGateID = PCLK_UART0_GATE,
#if defined(SUBSOC_RV)
    .irqNum = UART0_IRQn,
#else
    .irqNum = DUMMAY_UART_IRQn,
#endif
    .isAutoFlow = false,
};

#if defined(SUBSOC_RV)
struct HAL_UART_DEV g_uart1Dev =
{
    .pReg = UART1,
    .sclkID = SCLK_UART1,
    .sclkGateID = SCLK_UART1_GATE,
    .pclkGateID = PCLK_UART1_GATE,
    .irqNum = UART1_IRQn,
    .isAutoFlow = true,
};

struct HAL_UART_DEV g_uart2Dev =
{
    .pReg = UART2,
    .sclkID = SCLK_UART2,
    .sclkGateID = SCLK_UART2_GATE,
    .pclkGateID = PCLK_UART2_GATE,
    .irqNum = UART2_IRQn,
    .isAutoFlow = true,
};
#endif
#endif

#ifdef HAL_USB_DRD_MODULE_ENABLED
const struct HAL_USBDRD_DEV g_usbdrdDev =
{
    .pReg = USB3DRD,
    .irqNum = USB3OTG_IRQn,
    .busGateID = ACLK_USB3OTG0_GATE,
    .refGateID = CLK_REF_USB3OTG0_GATE,
    .suspendGateID = CLK_SUSPEND_USB3OTG0_GATE,
    .arstID = SRST_ARESETN_USB3OTG0,
    .cfg =
    {
        .drMode = USB_DR_MODE_PERIPHERAL,
        .hsphyMode = USBPHY_INTERFACE_MODE_UTMIW,
        .maximumSpeed = DRD_USB_SPEED_SUPER,
        .hsphyId = 0,
        .ssphyId = 1,
        .hasAwidth64 = 1,
        .disDelPhyPowerChgQuirk = 1,
        .disEnblslpmQuirk = 1,
        .disRxdetInp3Quirk = 1,
        .disTxIpGapLinecheckQuirk = 1,
        .disU1u2Quirk = 1,
        .disU2SusphyQuirk = 1,
        .disU2FreeclkExistsQuirk = 1,
        .disU3SusphyQuirk = 1,
        .parkmodeDisableHsQuirk = 1,
        .parkmodeDisableSsQuirk = 1,
        .u2lpmDisable = 1,
    },
};
#endif

#ifdef HAL_XHCI_MODULE_ENABLED
const struct HAL_USBXHCI_DEV g_usbxhciDev =
{
    .pReg = USB2DRD,
    .irqNum = USB2OTG_IRQn,
    .busGateID = ACLK_USB2OTG_GATE,
    .refGateID = CLK_REF_USB2OTG_GATE,
    .arstID = SRST_ARESETN_USB2OTG,
    .cfg =
    {
        .drMode = USB_DR_MODE_HOST,
        .hsphyMode = USBPHY_INTERFACE_MODE_UTMIW,
        .maximumSpeed = DRD_USB_SPEED_HIGH,
        .hsphyId = 0,
        .hasAwidth64 = 1,
        .disDelPhyPowerChgQuirk = 1,
        .disEnblslpmQuirk = 1,
        .disRxdetInp3Quirk = 1,
        .disTxIpGapLinecheckQuirk = 1,
        .disU1u2Quirk = 1,
        .disU2SusphyQuirk = 1,
        .disU2FreeclkExistsQuirk = 1,
        .disU3SusphyQuirk = 1,
        .parkmodeDisableHsQuirk = 1,
        .parkmodeDisableSsQuirk = 1,
        .u2lpmDisable = 1,
    },
};
#endif

void BSP_Init(void)
{
}

uint32_t BSP_GetMasterID(void)
{
    uint32_t id = 0;

#if defined(SUBSOC_RV)
    id = SRV;
#elif defined(NODE2_RV)
    id = VRV0;
#elif defined(NODE4_RV)
    id = VRV1;
#endif

    return id;
}

void BSP_SetLoaderFlag(void)
{
    PMU_GRF->OS_REG0 = SYS_UPGRADE_FLAG;
}
