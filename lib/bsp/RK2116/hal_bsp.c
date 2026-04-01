/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_bsp.h"

#ifdef HAL_ASRC_MODULE_ENABLED
struct HAL_ASRC_DEV g_asrc0Dev =
{
    .pReg = ASRC0,
    .lrckTX = LRCK_ASRC0_DST,
    .lrckRX = LRCK_ASRC0_SRC,
    .maxChannels = 8,
    .spinLockId = ASRC0_LOCK_ID,
    .irqNum = ASRC0_IRQn,
    .hrst = SRST_HRESETN_ASRC0,
    .txDmaData =
    {
        .addr = ASRC0_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC0_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC0_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC0_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc1Dev =
{
    .pReg = ASRC1,
    .lrckTX = LRCK_ASRC1_DST,
    .lrckRX = LRCK_ASRC1_SRC,
    .maxChannels = 4,
    .spinLockId = ASRC1_LOCK_ID,
    .irqNum = ASRC1_IRQn,
    .hrst = SRST_HRESETN_ASRC1,
    .txDmaData =
    {
        .addr = ASRC1_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC1_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC1_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC1_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc2Dev =
{
    .pReg = ASRC2,
    .lrckTX = LRCK_ASRC2_DST,
    .lrckRX = LRCK_ASRC2_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC2_LOCK_ID,
    .irqNum = ASRC2_IRQn,
    .hrst = SRST_HRESETN_ASRC2,
    .txDmaData =
    {
        .addr = ASRC2_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC2_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC2_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC2_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc3Dev =
{
    .pReg = ASRC3,
    .lrckTX = LRCK_ASRC3_DST,
    .lrckRX = LRCK_ASRC3_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC3_LOCK_ID,
    .irqNum = ASRC3_IRQn,
    .hrst = SRST_HRESETN_ASRC3,
    .txDmaData =
    {
        .addr = ASRC3_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC3_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC3_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC3_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc4Dev =
{
    .pReg = ASRC4,
    .lrckTX = LRCK_ASRC4_DST,
    .lrckRX = LRCK_ASRC4_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC4_LOCK_ID,
    .irqNum = ASRC4_IRQn,
    .hrst = SRST_HRESETN_ASRC4,
    .txDmaData =
    {
        .addr = ASRC4_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC4_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC4_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC4_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc5Dev =
{
    .pReg = ASRC5,
    .lrckTX = LRCK_ASRC5_DST,
    .lrckRX = LRCK_ASRC5_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC5_LOCK_ID,
    .irqNum = ASRC5_IRQn,
    .hrst = SRST_HRESETN_ASRC5,
    .txDmaData =
    {
        .addr = ASRC5_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC5_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC5_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC5_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc6Dev =
{
    .pReg = ASRC6,
    .lrckTX = LRCK_ASRC6_DST,
    .lrckRX = LRCK_ASRC6_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC6_LOCK_ID,
    .irqNum = ASRC6_IRQn,
    .hrst = SRST_HRESETN_ASRC6,
    .txDmaData =
    {
        .addr = ASRC6_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC6_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC6_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC6_RX,
        .dmac = DMA1,
    },
};

struct HAL_ASRC_DEV g_asrc7Dev =
{
    .pReg = ASRC7,
    .lrckTX = LRCK_ASRC7_DST,
    .lrckRX = LRCK_ASRC7_SRC,
    .maxChannels = 2,
    .spinLockId = ASRC7_LOCK_ID,
    .irqNum = ASRC7_IRQn,
    .hrst = SRST_HRESETN_ASRC7,
    .txDmaData =
    {
        .addr = ASRC7_BASE + ASRC_FIFO_IN_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC7_TX,
        .dmac = DMA1,
    },
    .rxDmaData =
    {
        .addr = ASRC7_BASE + ASRC_FIFO_OUT_FIXED_DR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 4,
        .dmaReqCh = DMA1_REQ_ASRC7_RX,
        .dmac = DMA1,
    },
};
#endif

#ifdef HAL_CRU_MODULE_ENABLED
static struct CRU_BANK_INFO cruBanks[] = {
    CRU_BANK_CFG_FLAGS(CRU_BASE, 0x300, 0x800, 0xa00),
    CRU_BANK_CFG_FLAGS(SCRU_BASE, 0x0, 0x28, 0x50),
    CRU_BANK_CFG_FLAGS(PMU_CRU_BASE, 0x300, 0x800, 0xa00),
};

HAL_SECTION_SRAM_DATA
struct HAL_CRU_DEV g_cruDev = {
    .banks = cruBanks,
    .banksNum = HAL_ARRAY_SIZE(cruBanks),
};
#endif

#ifdef HAL_CAN_MODULE_ENABLED
const struct HAL_CAN_DEV g_can0Dev =
{
    .pReg = CAN,
    .sclkID = CLK_CAN,
    .sclkGateID = CLK_CAN_GATE,
    .pclkGateID = HCLK_CAN_GATE,
    .irqNum = CAN_IRQn,
};
#endif

#ifdef HAL_FLEXBUS_MODULE_ENABLED
const struct HAL_FLEXBUS_DEV g_flexbusDev =
{
    .pReg = FLEXBUS,
    .txclkID = CLK_FLEXBUS_TX,
    .rxclkID = CLK_INVALID,
    .txclkGateID = CLK_FLEXBUS_TX_GATE,
    .irqNum = FLEXBUS_HS_IRQn,
    .opMode = {
#if defined(HAL_FLEXBUS_DAC_MODULE_ENABLED)
        .opMode0 = FLEXBUS0_OPMODE_DAC,
#elif defined(HAL_FLEXBUS_SPI_MODULE_ENABLED)
        .opMode0 = FLEXBUS0_OPMODE_SPI,
#endif
#if defined(HAL_FLEXBUS_ADC_MODULE_ENABLED)
        .opMode1 = FLEXBUS1_OPMODE_ADC,
#endif
        .opModeLs[0] = FLEXBUS_LS_OPMODE_NULL,
        .opModeLs[1] = FLEXBUS_LS_OPMODE_NULL,
    },
    .cfg = {
        .fifoExpand = FLEXBUS_NO_FIFO_EXPAND,
        .txUseRx = 0,
        .sclkShare = 1,
    },
};

#ifdef HAL_FLEXBUS_ADC_MODULE_ENABLED
const struct HAL_FLEXBUS_ADC_DEV g_flexbusADCDev =
{
    .refclkID = CLK_INVALID,
};
#endif  /* End of HAL_FLEXBUS_ADC_MODULE_ENABLED */

#ifdef HAL_FLEXBUS_I2C_MODULE_ENABLED
const struct HAL_FLEXBUS_I2C_DEV g_flexbusI2CDev =
{
    .pLsReg = FLEXBUS_LS_CH0,
    .lsclkID = CLK_FLEXBUS_LS0,
    .lsclkGateID = CLK_FLEXBUS_LS0_GATE,
    .irqNumLs = FLEXBUS_LS_CH0_IRQn,
    .lsCh = 0,
    .sig0RmioSel = 0,  /* SCL */
    .sig1RmioSel = 1,  /* SDA */
};
#endif  /* End of HAL_FLEXBUS_I2C_MODULE_ENABLED */

#ifdef HAL_FLEXBUS_I2S_MODULE_ENABLED
const struct HAL_FLEXBUS_I2S_DEV g_flexbusI2SDev =
{
    .pLsReg = FLEXBUS_LS_CH1,
    .lsclkID = CLK_FLEXBUS_LS1,
    .lsclkGateID = CLK_FLEXBUS_LS1_GATE,
    .irqNumLs = FLEXBUS_LS_CH1_IRQn,
    .lsCh = 1,
    .sig0RmioSel = 0,  /* SCLK */
    .sig1RmioSel = 2,  /* SDO */
    .sig2RmioSel = 1,  /* LRCK */
    .sig3RmioSel = 3,  /* SDI */
};
#endif  /* End of HAL_FLEXBUS_I2S_MODULE_ENABLED */
#endif  /* End of HAL_FLEXBUS_MODULE_ENABLED */

#ifdef HAL_FSPI_MODULE_ENABLED
struct HAL_FSPI_HOST g_fspi0Dev =
{
    .instance = FSPI0,
    .sclkGate = 0,
    .hclkGate = 0,
    .xipClkGate = 0,
    .sclkID = SCLK_SFC,
    .irqNum = FSPI_IRQn,
    .xipMemCode = XIP_MAP0_BASE0,
    .xipMemData = XIP_MAP0_BASE0,
    .maxDllCells = 0x17F,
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
    .clkID125M = CLK_MAC_ROOT,
    .clkID50M = CLK_MAC_ROOT,
    .clkGateID125M = CLK_MAC_ROOT_GATE,
    .clkGateID50M = CLK_MAC_ROOT_GATE,
    .pclkID = ACLK_PERIB,
    .pclkGateID = PCLK_MAC_GATE,
#ifdef HAL_GMAC_PTP_FEATURE_ENABLED
    .ptpClkID = CLK_MAC_PTP_ROOT,
    .ptpClkGateID = CLK_MAC_PTP_ROOT_GATE,
#endif
    .irqNum = MAC_SBD_IRQn,
};
#endif

#ifdef HAL_HCD_MODULE_ENABLED
const struct HAL_USB_DEV g_usbotgh0Dev =
{
    .pReg = USB_OTG,
    .hclkGateID = HCLK_USBOTG_GATE,
    .utmiclkGateID = PCLK_USBPHY_GATE,
    .irqNum = OTG_IRQn,
    .BvalidIrqNum = OTG_BVALID_IRQn,
    .cfg =
    {
        .phyif = USB_PHY_UTMI_WIDTH_16,
        .speed = USB_OTG_SPEED_HIGH,
        .hcNum = 8,
        .dmaEnable = true,
        .sofEnable = false,
        .lpmEnable = false,
        .suspendEnable = true,
    },
};
#endif

#ifdef HAL_I2C_MODULE_ENABLED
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
#endif /* HAL_I2C_MODULE_ENABLED */

#ifdef HAL_ICC_MODULE_ENABLED
#define ICC_DEV(NAME, ID, QOS, SHAPING, P0, P1) \
    [ID] = { .name = NAME, .id = ID, .reg = { .pQos = QOS, .pShaping = SHAPING}, .defP0 = P0, .defP1 = P1 }

const struct HAL_ICC_DEV g_iccDev[] =
{
    ICC_DEV("DSP0", ICC_DSP0, DSP0QOSGENERATOR, NULL, 2, 2),
    ICC_DEV("DSP1", ICC_DSP1, DSP1QOSGENERATOR, NULL, 2, 2),
    ICC_DEV("COREMST", ICC_COREMST, CORESMSTQOSGENERATOR, NULL, 2, 2),
    ICC_DEV("CRYPTO", ICC_CRYPTO, CRYPTOQOSGENERATOR, NULL, 1, 1),
    ICC_DEV("DFT2APB", ICC_DFT2APB, DFT2APBQOSGENERATOR, NULL, 1, 1),
    ICC_DEV("FLEXBUS", ICC_FLEXBUS, FLEXBUSQOSGENERATOR, NULL, 4, 4),
    ICC_DEV("I2C2APB", ICC_I2C2APB, I2C2APBQOSGENERATOR, NULL, 1, 1),
    ICC_DEV("SPI2APB", ICC_SPI2APB, SPI2APBQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("USB", ICC_USB, USBQOSGENERATOR, NULL, 4, 4),
    ICC_DEV("VOP", ICC_VOP, VOPQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("DMACPERIA", ICC_DMACPERIA, DMACPERIAQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("SDMMC", ICC_SDMMC, SDMMCQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("DMACPERIB", ICC_DMACPERIB, DMACPERIBQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("FSPI", ICC_FSPI, FSPIQOSGENERATOR, NULL, 3, 3),
    ICC_DEV("MAC", ICC_MAC, MACQOSGENERATOR, NULL, 3, 3),
};

#endif /* HAL_ICC_MODULE_ENABLED */

#ifdef HAL_PCD_MODULE_ENABLED
const struct HAL_USB_DEV g_usbdDev =
{
    .pReg = USB_OTG,
    .hclkGateID = HCLK_USBOTG_GATE,
    .utmiclkGateID = PCLK_USBPHY_GATE,
    .irqNum = OTG_IRQn,
    .BvalidIrqNum = OTG_BVALID_IRQn,
    .cfg =
    {
        .epNum = 10,
        .ep0Mps = USB_OTG_MAX_EP0_SIZE,
        .phyif = USB_PHY_UTMI_WIDTH_16,
        .speed = USB_OTG_SPEED_HIGH,
        .dmaEnable = true,
        .sofEnable = false,
        .lpmEnable = false,
        .vbusSensingEnable = true,
        .suspendEnable = true,
    },
};
#endif

#ifdef HAL_PDM_MODULE_ENABLED
struct HAL_PDM_DEV g_pdm0Dev =
{
    .pReg = PDM0,
    .mclk = MCLK_PDM,
    .clkOut = CLKOUT_PDM,
    .clkOutRate = 2048000,
    .gain = 0xaf,
    .dataShift0 = 0x0a0a0a0a,
    .dataShift1 = 0x0a0a0a0a,
    .rxDmaData =
    {
        .addr = PDM0_BASE + PDM_RXFIFO_DATA_REG_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_PDM_RX,
        .dmac = DMA0,
    },
};
#endif

#ifdef HAL_PWM_MODULE_ENABLED
const struct HAL_PWM_DEV g_pwm0Dev =
{
    .pReg = PWM0,
    .clkID = CLK_PWM0,
    .clkGateID = 0,
    .pclkGateID = 0,
    .irqNum[0] = PWM0_CH0_IRQn,
    .irqNum[1] = PWM0_CH1_IRQn,
    .irqNum[2] = PWM0_CH2_IRQn,
    .irqNum[3] = PWM0_CH3_IRQn,
};

const struct HAL_PWM_DEV g_pwm1Dev =
{
    .pReg = PWM1,
    .clkID = CLK_PWM1,
    .clkGateID = 0,
    .pclkGateID = 0,
    .freqMeterClkID = CLK_FREQ_PWM1,
    .freqMeterClkRcSel = CLK_FREQ_PWM1_SEL_CLK_RC,
    .irqNum[0] = PWM1_CH0_IRQn,
    .irqNum[1] = PWM1_CH1_IRQn,
    .irqNum[2] = PWM1_CH2_IRQn,
    .irqNum[3] = PWM1_CH3_IRQn,
    .txDma[0] = {
        .channel = DMA1_REQ_PWM1_CH0,
        .direction = DMA_MEM_TO_DEV,
        .addr = PWM1_BASE + PWM_DMA_FIFO_OFFSET,
        .dmac = DMA1,
    },
    .txDma[1] = {
        .channel = DMA1_REQ_PWM1_CH1,
        .direction = DMA_MEM_TO_DEV,
        .addr = PWM1_BASE + PWM_CHANNEL_OFFSET + PWM_DMA_FIFO_OFFSET,
        .dmac = DMA1,
    },
    .txDma[2] = {
        .channel = DMA1_REQ_PWM1_CH2,
        .direction = DMA_MEM_TO_DEV,
        .addr = PWM1_BASE + 2 * PWM_CHANNEL_OFFSET + PWM_DMA_FIFO_OFFSET,
        .dmac = DMA1,
    },
};
#endif

#if defined(HAL_RKDMA_MODULE_ENABLED) && defined(HAL_MCU_CORE)
const struct HAL_RKDMA_DEV g_rkdma0Dev =
{
    .pReg = DMA0,
    .irqNum = DMAC0_COM_IRQn,
    .irqMask = HAL_GENMASK_ULL(30, 19),
};

const struct HAL_RKDMA_DEV g_rkdma1Dev =
{
    .pReg = DMA1,
    .irqNum = DMAC1_COM_IRQn,
    .irqMask = HAL_GENMASK_ULL(32, 18) | HAL_BIT64(16),
};
#endif

#ifdef HAL_SAI_MODULE_ENABLED
struct HAL_SAI_DEV g_sai0Dev =
{
    .pReg = SAI0,
    .mclk = SCLK_SAI0,
    .mclkGate = SCLK_SAI0_GATE,
    .maxLanes = 4,
    .bclkFs = 64,
    .irqNum = SAI0_IRQn,
    .rxDmaData =
    {
        .addr = SAI0_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI0_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI0_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI0_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai1Dev =
{
    .pReg = SAI1,
    .mclk = SCLK_SAI1,
    .mclkGate = SCLK_SAI1_GATE,
    .maxLanes = 2,
    .bclkFs = 64,
    .irqNum = SAI1_IRQn,
    .rxDmaData =
    {
        .addr = SAI1_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI1_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI1_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI1_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai2Dev =
{
    .pReg = SAI2,
    .mclk = SCLK_SAI2,
    .mclkGate = SCLK_SAI2_GATE,
    .maxLanes = 2,
    .bclkFs = 64,
    .irqNum = SAI2_IRQn,
    .rxDmaData =
    {
        .addr = SAI2_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI2_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI2_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI2_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai3Dev =
{
    .pReg = SAI3,
    .mclk = SCLK_SAI3,
    .mclkGate = SCLK_SAI3_GATE,
    .maxLanes = 2,
    .bclkFs = 64,
    .irqNum = SAI3_IRQn,
    .rxDmaData =
    {
        .addr = SAI3_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI3_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI3_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI3_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai4Dev =
{
    .pReg = SAI4,
    .mclk = SCLK_SAI4,
    .mclkGate = SCLK_SAI4_GATE,
    .maxLanes = 1,
    .bclkFs = 64,
    .irqNum = SAI4_IRQn,
    .rxDmaData =
    {
        .addr = SAI4_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI4_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI4_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI4_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai5Dev =
{
    .pReg = SAI5,
    .mclk = SCLK_SAI5,
    .mclkGate = SCLK_SAI5_GATE,
    .maxLanes = 1,
    .bclkFs = 64,
    .irqNum = SAI5_IRQn,
    .rxDmaData =
    {
        .addr = SAI5_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI5_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI5_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI5_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai6Dev =
{
    .pReg = SAI6,
    .mclk = SCLK_SAI6,
    .mclkGate = SCLK_SAI6_GATE,
    .maxLanes = 1,
    .bclkFs = 64,
    .irqNum = SAI6_IRQn,
    .rxDmaData =
    {
        .addr = SAI6_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI6_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI6_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI6_TX,
        .dmac = DMA0,
    },
};

struct HAL_SAI_DEV g_sai7Dev =
{
    .pReg = SAI7,
    .mclk = SCLK_SAI7,
    .mclkGate = SCLK_SAI7_GATE,
    .maxLanes = 1,
    .bclkFs = 64,
    .irqNum = SAI7_IRQn,
    .rxDmaData =
    {
        .addr = SAI7_BASE + SAI_RXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI7_RX,
        .dmac = DMA0,
    },
    .txDmaData =
    {
        .addr = SAI7_BASE + SAI_TXDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SAI7_TX,
        .dmac = DMA0,
    },
};
#endif

#ifdef HAL_SPDIFRX_MODULE_ENABLED
struct HAL_SPDIFRX_DEV g_spdifrx0Dev =
{
    .pReg = SPDIFRX0,
    .mclk = MCLK_SPDIFRX,
    .mclkGate = MCLK_SPDIFRX_GATE,
    .rst = SRST_RESETN_SPDIFRX,
    .irqNum = SPDIF_RX_IRQn,
    .rxDmaData =
    {
        .addr = SPDIFRX0_BASE + SPDIFRX_SMPDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SPDIF_RX,
        .dmac = DMA0,
    },
};
#endif

#ifdef HAL_SPDIFTX_MODULE_ENABLED
struct HAL_SPDIFTX_DEV g_spdiftx0Dev =
{
    .pReg = SPDIFTX0,
    .mclk = MCLK_SPDIFTX,
    .mclkGate = MCLK_SPDIFTX_GATE,
    .irqNum = SPDIF_TX_IRQn,
    .txDmaData =
    {
        .addr = SPDIFTX0_BASE + SPDIFTX_SMPDR_OFFSET,
        .addrWidth = DMA_SLAVE_BUSWIDTH_4_BYTES,
        .maxBurst = 8,
        .dmaReqCh = DMA0_REQ_SPDIF_TX,
        .dmac = DMA0,
    },
};
#endif

#ifdef HAL_SPI_MODULE_ENABLED
const struct HAL_SPI_DEV g_spi1Dev = {
    .base = SPI1_BASE,
    .clkId = CLK_SPI1,
    .clkGateID = CLK_SPI1_GATE,
    .pclkGateID = PCLK_SPI1_GATE,
    .maxFreq = 200000000,
    .irqNum = SPI1_IRQn,
    .isSlave = false,
    .txDma = {
        .channel = DMA0_REQ_SPI1_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI1_BASE + 0x400,
        .dmac = DMA0,
    },
    .rxDma = {
        .channel = DMA0_REQ_SPI1_RX,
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
        .channel = DMA1_REQ_SPI2_TX,
        .direction = DMA_MEM_TO_DEV,
        .addr = SPI2_BASE + 0x400,
        .dmac = DMA1,
    },
    .rxDma = {
        .channel = DMA1_REQ_SPI2_RX,
        .direction = DMA_DEV_TO_MEM,
        .addr = SPI2_BASE + 0x800,
        .dmac = DMA1,
    },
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

#ifdef HAL_UART_MODULE_ENABLED
const struct HAL_UART_DEV g_uart0Dev =
{
    .pReg = UART0,
    .sclkID = CLK_UART0,
    .sclkGateID = SCLK_UART0_SRC_GATE,
    .pclkGateID = PCLK_UART0_GATE,
    .irqNum = UART0_IRQn,
    .isAutoFlow = false,
};

const struct HAL_UART_DEV g_uart1Dev =
{
    .pReg = UART1,
    .sclkID = CLK_UART1,
    .sclkGateID = SCLK_UART1_SRC_GATE,
    .pclkGateID = PCLK_UART1_GATE,
    .irqNum = UART1_IRQn,
    .isAutoFlow = true,
};

const struct HAL_UART_DEV g_uart2Dev =
{
    .pReg = UART2,
    .sclkID = CLK_UART2,
    .sclkGateID = SCLK_UART2_SRC_GATE,
    .pclkGateID = PCLK_UART2_GATE,
    .irqNum = UART2_IRQn,
    .isAutoFlow = true,
};

const struct HAL_UART_DEV g_uart3Dev =
{
    .pReg = UART3,
    .sclkID = CLK_UART3,
    .sclkGateID = SCLK_UART3_SRC_GATE,
    .pclkGateID = PCLK_UART3_GATE,
    .irqNum = UART3_IRQn,
    .isAutoFlow = true,
};
#endif

static void BSP_U2PHY_Init(void)
{
    /* Assert Reset USB PHY */
    WRITE_REG_MASK_WE(CRU->SOFTRST_CON[9],
                      CRU_SOFTRST_CON09_RESETN_USBPHY_POR_MASK,
                      1 << CRU_SOFTRST_CON09_RESETN_USBPHY_POR_SHIFT);
    /* Disable PHY PLL bypass function */
    CLEAR_BIT(*(uint32_t *)(USB_PHY_APB_BASE + 0x0114U), HAL_BIT(0));
    /* Disable Tx Bias */
    CLEAR_BIT(*(uint32_t *)(USB_PHY_APB_BASE + 0x001CU), HAL_BIT(4));
    /* Disable vbus voltage detection */
    SET_BIT(*(uint32_t *)(USB_PHY_APB_BASE + 0x0108U), HAL_BIT(3));
}

void BSP_Init(void)
{
    BSP_U2PHY_Init();
}

void BSP_SetLoaderFlag(void)
{
    PMU_GRF->OS_REG9 = SYS_UPGRADE_FLAG;
}
