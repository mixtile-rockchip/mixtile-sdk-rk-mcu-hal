/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd
 */

#include "hal_base.h"

#if defined(SOC_RK1820) && defined(SUBSOC_RV) && defined(HAL_PCIE_COMBPHY_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup PCI
 *  @{
 */

/** @defgroup PCIE_COMBPHY_How_To_Use How To Use

 *  @{

 The PCI driver is the core code file for PCI device driver.

 This driver providing basic support for the PCIe combophy configuration.

 - Configuration:
     - Initialize rc mode combophy by calling HAL_PCIE_COMBPHY_InitRcMode()
     - Initialize ep mode combophy by calling HAL_PCIE_COMBPHY_InitEpMode()

 @} */

/** @defgroup PCI_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define SRAM_INIT_DONE(reg) ((reg & 0x1) == 1)

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

static inline void writel(uint32_t value, uintptr_t address)
{
    *((volatile uint32_t *)address) = value;
}

static inline uint32_t readl(uintptr_t address)
{
    return *((volatile uint32_t *)address);
}

static HAL_Status PCIE_COMBPHY0_EPModeInit(struct HAL_PCIE_COMBPHY_DEV *phy)
{
    uint32_t val, i, timeout, phy0_status0, t0;

    /* controller reset assert */
    writel(0x2800280, phy->cruBase + 0xa78);

    /* controller clk_bulk_prepare_enable */
    writel(0x0f800000, phy->cruBase + 0x878);

    /* Phy Softrst assert */
    writel(0x20002, phy->cruBase + 0xa48);

    /* Phy clk_bulk_prepare_enable */
    writel(0xf0000, phy->cruBase + 0x848);

    /* Phy refclk disabled */
    writel(0x20002, phy->cruBase + 0x848);

    /* Phy Basic Configuration */
    writel(0xffff1010, phy->phyGrfBase + 0x0000);
    writel(0xffff4000, phy->phyGrfBase + 0x0004);
    writel(0xffff0101, phy->phyGrfBase + 0x0008);
    writel(0xffff0100, phy->phyGrfBase + 0x000c);

    /* Phy case 100000000: */
    /* gate_tx_pck_sel length select work for L1SS */
    val = readl(phy->phyBase + (0x1d << 2));
    val |= 0x80;
    writel(val, phy->phyBase + (0x1d << 2));

    /*
     * PLL charge pump current adjust = 111
     * PLL LPF R1 adjust = 1001
     * PLL KVCO adjust = 000 (min)
     * PLL KVCO fine tuning signals = 01
     * CKRCV termination resister adjust Hi-Z = 11
     * CKRCV amp input common voltage adjust 660mV = 11
     */
    val = readl(phy->phyBase + (0xa << 2));
    val &= ~0x7;
    val |= 0xf << 4;
    writel(val, phy->phyBase + (0xa << 2));

    val = readl(phy->phyBase + (0xb << 2));
    val &= ~0x7;
    val |= 0x4;
    writel(val, phy->phyBase + (0xb << 2));

    val = readl(phy->phyBase + (0x20 << 2));
    val &= ~0x1c;
    val |= 0x2 << 2;
    writel(val, phy->phyBase + (0x20 << 2));

    val = readl(phy->phyBase + (0xc << 2));
    val |= 0x3 << 4 | 0x1 << 7;
    writel(val, phy->phyBase + (0xc << 2));

    val = readl(phy->phyBase + (0xd << 2));
    val |= 0x1;
    writel(val, phy->phyBase + (0xd << 2));

    /* Phy force detect */
    val = readl(phy->phyBase + (0x19 << 2));
    val |= HAL_BIT(5);
    writel(val, phy->phyBase + (0x19 << 2));

    /* Phy Softrst de-assert */
    writel(0x20000, phy->cruBase + 0xa48);

    /* controller set ep mode */
    writel(0xf00000, phy->pcieApbBase);

    /* controller reset de-assert */
    writel(0x2800000, phy->cruBase + 0xa78);

    t0 = 0;
    timeout = 10000; // 10000 * 10us
    for (i = 0; i < timeout; i++) {
        phy0_status0 = readl(phy->phyBase + (0x27 << 2));

        if (phy0_status0 != t0) {
            HAL_DBG("LOCK=%x\n", phy0_status0);
            HAL_DelayUs(10);

            t0 = phy0_status0;
            if (SRAM_INIT_DONE(phy0_status0)) {
                break;
            }
        }

        HAL_DelayUs(10);
    }
    if (i >= timeout) {
        HAL_DBG("lock fail\n");

        return HAL_TIMEOUT;
    }
    HAL_DBG("phy locked\n");

    return HAL_OK;
}

static HAL_Status PCIE_COMBPHY1_RCModeInit(struct HAL_PCIE_COMBPHY_DEV *phy)
{
    uint32_t val, i, timeout, phy0_status0, t0;

    /* controller reset assert */
    writel(0x50005000, phy->cruBase + 0xa78);

    /* controller clk_bulk_prepare_enable */
    writel(0xf0800000, phy->cruBase + 0x878);

    /* Phy Softrst assert */
    writel(0x20002, phy->cruBase + 0xa4c);

    /* Phy clk_bulk_prepare_enable */
    writel(0xf0000, phy->cruBase + 0x84c);

    /* Phy refclk enable */
    writel(0x20000, phy->cruBase + 0x84c);

    /* Phy Basic Configuration */
    writel(0xffff1010, phy->phyGrfBase + 0x0000);
    writel(0xffff4000, phy->phyGrfBase + 0x0004);
    writel(0xffff0101, phy->phyGrfBase + 0x0008);
    writel(0xffff0200, phy->phyGrfBase + 0x000c);

    /* Phy case 100000000: */
    /* gate_tx_pck_sel length select work for L1SS */
    val = readl(phy->phyBase + (0x1d << 2));
    val |= 0x80;
    writel(val, phy->phyBase + (0x1d << 2));

    /*
     * PLL charge pump current adjust = 111
     * PLL LPF R1 adjust = 1001
     * PLL KVCO adjust = 000 (min)
     * PLL KVCO fine tuning signals = 01
     * CKRCV termination resister adjust Hi-Z = 11
     * CKRCV amp input common voltage adjust 660mV = 11
     */
    val = readl(phy->phyBase + (0xa << 2));
    val &= ~0x7;
    val |= 0xf << 4;
    writel(val, phy->phyBase + (0xa << 2));

    val = readl(phy->phyBase + (0xb << 2));
    val &= ~0x7;
    val |= 0x4;
    writel(val, phy->phyBase + (0xb << 2));

    val = readl(phy->phyBase + (0x20 << 2));
    val &= ~0x1c;
    val |= 0x2 << 2;
    writel(val, phy->phyBase + (0x20 << 2));

    val = readl(phy->phyBase + (0xd << 2));
    val |= 0x1;
    writel(val, phy->phyBase + (0xd << 2));

    /* Phy force detect */
    val = readl(phy->phyBase + (0x19 << 2));
    val |= HAL_BIT(5);
    writel(val, phy->phyBase + (0x19 << 2));

    /* Phy Softrst de-assert */
    writel(0x20000, phy->cruBase + 0xa4c);

    /* controller set ep mode */
    writel(0xf00040, phy->pcieApbBase);

    /* controller reset de-assert */
    writel(0x50000000, phy->cruBase + 0xa78);

    t0 = 0;
    timeout = 10000; // 10000 * 10us
    for (i = 0; i < timeout; i++) {
        phy0_status0 = readl(phy->phyBase + (0x27 << 2));

        if (phy0_status0 != t0) {
            HAL_DBG("LOCK=%x\n", phy0_status0);
            HAL_DelayUs(10);

            t0 = phy0_status0;
            if (SRAM_INIT_DONE(phy0_status0)) {
                break;
            }
        }

        HAL_DelayUs(10);
    }
    if (i >= timeout) {
        HAL_DBG("lock fail\n");

        return HAL_TIMEOUT;
    }
    HAL_DBG("phy locked\n");

    return HAL_OK;
}
/********************* Public Function Definition ****************************/

/**
 * @brief Initialize the PCIE COMBPHY device under RC mode.
 *
 * @param pcie Pointer to the HAL_PCIE_COMBPHY_DEV structure.
 * @return HAL_Status Status of the operation.
 */
HAL_Status HAL_PCIE_COMBPHY_InitRcMode(struct HAL_PCIE_COMBPHY_DEV *pcie)
{
    if (!pcie->isRC) {
        return HAL_INVAL;
    }

    return PCIE_COMBPHY1_RCModeInit(pcie);
}

/**
 * @brief Initialize the PCIE COMBPHY device under EP mode.
 *
 * @param pcie Pointer to the HAL_PCIE_COMBPHY_DEV structure.
 * @return HAL_Status Status of the operation.
 */
HAL_Status HAL_PCIE_COMBPHY_InitEpMode(struct HAL_PCIE_COMBPHY_DEV *pcie)
{
    if (pcie->isRC) {
        return HAL_INVAL;
    }

    return PCIE_COMBPHY0_EPModeInit(pcie);
}

/** @} */

/** @} */

/** @} */

#endif /* #if defined(SOC_RK1820) && defined(SUBSOC_RV) && defined(HAL_PCIE_COMBPHY_MODULE_ENABLED) */
