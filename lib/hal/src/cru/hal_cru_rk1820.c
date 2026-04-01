/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"
#include "hal_bsp.h"

#if defined(SUBSOC_RV) && defined(HAL_CRU_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup CRU
 *  @{
 */

/** @defgroup CRU_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define MAX_LEN 63
#define RK1820_PVTPLL(_rate, _ring, _length) \
    {                                        \
        .rate = _rate##U,                    \
        .ring = _ring,                       \
        .length = _length,                   \
    }

/********************* Private Structure Definition **************************/

struct PVTPLL_CONFIG {
    uint32_t rate;
    uint32_t ring;
    uint32_t length;
};

static struct PVTPLL_CONFIG s_pvtVrvTable[] = {
    /* rate_hz, ring_sel, length */
    RK1820_PVTPLL(1310000000, 0, 52),
    RK1820_PVTPLL(1300000000, 0, 52),
    RK1820_PVTPLL(1200000000, 0, 52),
    RK1820_PVTPLL(1100000000, 0, 52),
    { /* sentinel */ },
};

#if defined(CRU_NPU_CLK_USE_NNS)
static struct PVTPLL_CONFIG s_pvtNnsTable[] = {
    /* rate_hz, ring_sel, length */
    RK1820_PVTPLL(1010000000, 0, 44),
    RK1820_PVTPLL(1000000000, 0, 44),
    RK1820_PVTPLL(950000000, 0, 44),
    RK1820_PVTPLL(930000000, 0, 44),
    RK1820_PVTPLL(900000000, 0, 44),
    RK1820_PVTPLL(850000000, 0, 44),
    RK1820_PVTPLL(800000000, 0, 44),
    RK1820_PVTPLL(700000000, 0, 44),
    RK1820_PVTPLL(600000000, 0, 44),
    RK1820_PVTPLL(500000000, 0, 44),
    { /* sentinel */ },
};

#else
static struct PVTPLL_CONFIG s_pvtNpuTable[] = {
    /* rate_hz, ring_sel, length */
    RK1820_PVTPLL(1010000000, 0, 44),
    RK1820_PVTPLL(1000000000, 0, 44),
    RK1820_PVTPLL(950000000, 0, 44),
    RK1820_PVTPLL(930000000, 0, 44),
    RK1820_PVTPLL(900000000, 0, 44),
    RK1820_PVTPLL(850000000, 0, 44),
    RK1820_PVTPLL(800000000, 0, 44),
    RK1820_PVTPLL(700000000, 0, 44),
    RK1820_PVTPLL(600000000, 0, 44),
    RK1820_PVTPLL(500000000, 0, 44),
    { /* sentinel */ },
};

#endif

static struct PVTPLL_CONFIG s_pvtSrvTable[] = {
    /* rate_hz, ring_sel, length */
    RK1820_PVTPLL(1310000000, 0, 52),
    RK1820_PVTPLL(1300000000, 0, 52),
    RK1820_PVTPLL(1200000000, 0, 52),
    RK1820_PVTPLL(1100000000, 0, 52),
    { /* sentinel */ },
};

static struct PLL_CONFIG PLL_TABLE[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1500000000, 1, 125, 2, 1, 1, 0),
    RK_PLL_RATE(1200000000, 1, 100, 2, 1, 1, 0),
    RK_PLL_RATE(1188000000, 1, 99, 2, 1, 1, 0),
    RK_PLL_RATE(1000000000, 3, 250, 2, 1, 1, 0),
    RK_PLL_RATE(800000000, 3, 200, 2, 1, 1, 0),
    RK_PLL_RATE(750000000, 2, 125, 2, 1, 1, 0),
    RK_PLL_RATE(700000000, 3, 175, 2, 1, 1, 0),
    { /* sentinel */ },
};

static struct PLL_SETUP GPLL = {
    .conOffset0 = &(SUBSYS_CRU->GPLL_CON[0]),
    .conOffset1 = &(SUBSYS_CRU->GPLL_CON[1]),
    .conOffset2 = &(SUBSYS_CRU->GPLL_CON[2]),
    .conOffset3 = &(SUBSYS_CRU->GPLL_CON[3]),
    .modeOffset = &(SUBSYS_CRU->MODE_CON[0]),
    .modeShift = 2,
    .lockShift = 10,
    .modeMask = 0x3 << 2,
    .rateTable = PLL_TABLE,
};

static struct PLL_SETUP DPLL = {
    .conOffset0 = &(SUBSYS_CRU->DPLL_CON[0]),
    .conOffset1 = &(SUBSYS_CRU->DPLL_CON[1]),
    .conOffset2 = &(SUBSYS_CRU->DPLL_CON[2]),
    .conOffset3 = &(SUBSYS_CRU->DPLL_CON[3]),
    .modeOffset = &(SUBSYS_CRU->MODE_CON[1]),
    .modeShift = 2,
    .lockShift = 10,
    .modeMask = 0x3 << 2,
    .rateTable = PLL_TABLE,
};

static struct PLL_SETUP MPLL = {
    .conOffset0 = &(SUBSYS_CRU->MPLL_CON[0]),
    .conOffset1 = &(SUBSYS_CRU->MPLL_CON[1]),
    .conOffset2 = &(SUBSYS_CRU->MPLL_CON[2]),
    .conOffset3 = &(SUBSYS_CRU->MPLL_CON[3]),
    .modeOffset = &(SUBSYS_CRU->MODE_CON[1]),
    .modeShift = 0,
    .lockShift = 10,
    .modeMask = 0x3 << 0,
    .rateTable = PLL_TABLE,
};

static struct PLL_SETUP L0PLL = {
    .conOffset0 = &(SUBSYS_CRU->L0PLL_CON[0]),
    .conOffset1 = &(SUBSYS_CRU->L0PLL_CON[1]),
    .conOffset2 = &(SUBSYS_CRU->L0PLL_CON[2]),
    .conOffset3 = &(SUBSYS_CRU->L0PLL_CON[3]),
    .modeOffset = &(SUBSYS_CRU->CLKSEL_CON[0]),
    .modeShift = 5,
    .lockShift = 10,
    .modeMask = 0x1 << 5,
    .rateTable = PLL_TABLE,
};

static uint32_t s_gpllFreq;
static uint32_t s_mpllFreq;
static uint32_t s_l0pllFreq;
static uint32_t s_dpllFreq;
static uint32_t s_fracUart0Freq;
static uint32_t s_fracUart1Freq;
static uint32_t s_fracUart2Freq;
static uint32_t s_fracVoice0Freq;
static uint32_t s_saiMclkInFreq;
static uint32_t s_gmacPtpRefFreq;

static uint32_t s_vrvPvtFreq;

#if defined(CRU_NPU_CLK_USE_NNS)
static uint32_t s_nnsPvtFreq;

#else
static uint32_t s_npuPvtFreq;

#endif
static uint32_t s_srvPvtFreq;
/********************* Private Variable Definition ***************************/

#define CRU_READ(r)           (*(volatile uint32_t *)((uintptr_t)(r)))
#define CRU_WRITE(r, b, w, v) (*(volatile uint32_t *)((uintptr_t)(r)) = ((w) << (16) | (v) << (b)))
#define PVTPLL_READ(r)        (*(volatile uint32_t *)((uintptr_t)(r)))
#define PVTPLL_WRITE(r, v)    (*(volatile uint32_t *)((uintptr_t)(r)) = (v))

/********************* Private Function Definition ***************************/
/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup CRU_Exported_Functions_Group5 Other Functions
 *  @{
 */

#if defined(CRU_CLK_USE_CON_BANK) && defined(CRU_CLK_USE_MESH)
static const struct HAL_CRU_DEV *CRU_GetInfo(void)
{
    return &g_cruDev;
}

HAL_Check HAL_CRU_ClkIsEnabled(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_GATE_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_GATE_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;
    HAL_Check ret;

    if (bank == 0) {
        reg = ctrl->banks[0].cruBase + ctrl->banks[0].gateOffset + index * 4;
        ret = (HAL_Check)(!(CRU_READ(reg) & (1 << shift)) >> shift);
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].gateOffset + index * 4;
        ret = (HAL_Check)(!((CRU_READ(reg) & (1 << shift)) >> shift));
    }

    return ret;
}

HAL_SECTION_SRAM_CODE
HAL_Status HAL_CRU_ClkEnable(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_GATE_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_GATE_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;

    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].gateOffset + index * 4;
            CRU_WRITE(reg, shift, 1U << shift, 0U);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].gateOffset + index * 4;
        CRU_WRITE(reg, shift, 1U << shift, 0U);
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkDisable(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_GATE_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_GATE_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;

    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].gateOffset + index * 4;
            CRU_WRITE(reg, shift, 1U << shift, 1U);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].gateOffset + index * 4;
        CRU_WRITE(reg, shift, 1U << shift, 1U);
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkDisableUnused(uint32_t bank, uint32_t index, uint32_t val)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t reg;

    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].gateOffset + index * 4;
            CRU_WRITE(reg, 0, 0, val);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].gateOffset + index * 4;
        CRU_WRITE(reg, 0, 0, val);
    }

    return HAL_OK;
}

HAL_Check HAL_CRU_ClkIsReset(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_GATE_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_GATE_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;
    HAL_Check ret;

    if (bank == 0) {
        reg = ctrl->banks[0].cruBase + ctrl->banks[0].softOffset + index * 4;
        ret = (HAL_Check)((CRU_READ(reg) & (1 << shift)) >> shift);
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].softOffset + index * 4;
        ret = (HAL_Check)((CRU_READ(reg) & (1 << shift)) >> shift);
    }

    return ret;
}

HAL_Status HAL_CRU_ClkResetAssert(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_RESET_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_RESET_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;

    HAL_ASSERT(shift < 16);
    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].softOffset + index * 4;
            CRU_WRITE(reg, shift, 1U << shift, 1U);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].softOffset + index * 4;
        CRU_WRITE(reg, shift, 1U << shift, 1U);
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkResetDeassert(uint32_t clk)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_RESET_GET_REG_OFFSET(clk);
    uint32_t shift = CLK_RESET_GET_BITS_SHIFT(clk);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clk);
    uintptr_t reg;

    HAL_ASSERT(shift < 16);
    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].softOffset + index * 4;
            CRU_WRITE(reg, shift, 1U << shift, 0U);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].softOffset + index * 4;
        CRU_WRITE(reg, shift, 1U << shift, 0U);
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkResetSyncAssert(int numClks, uint32_t *clks)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_RESET_GET_REG_OFFSET(clks[0]);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clks[0]);
    uint32_t val = 0;
    uintptr_t reg;
    int i;

    for (i = 0; i < numClks; i++) {
        val |= HAL_BIT(CLK_RESET_GET_BITS_SHIFT(clks[i]));
        if (index != CLK_RESET_GET_REG_OFFSET(clks[i])) {
            return HAL_ERROR;
        }
    }

    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].softOffset + index * 4;
            CRU_WRITE(reg, 0, val, val);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].softOffset + index * 4;
        CRU_WRITE(reg, 0, val, val);
    }

    HAL_DBG("%s: index: 0x%" PRIx32 ", val: 0x%" PRIx32 "\n", __func__, index, val);

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkResetSyncDeassert(int numClks, uint32_t *clks)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t index = CLK_RESET_GET_REG_OFFSET(clks[0]);
    uint32_t bank = CLK_GATE_GET_REG_BANK(clks[0]);
    uint32_t val = 0;
    uintptr_t reg;
    int i;

    for (i = 0; i < numClks; i++) {
        val |= HAL_BIT(CLK_RESET_GET_BITS_SHIFT(clks[i]));
        if (index != CLK_RESET_GET_REG_OFFSET(clks[i])) {
            return HAL_ERROR;
        }
    }

    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].softOffset + index * 4;
            CRU_WRITE(reg, 0, val, 0);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].softOffset + index * 4;
        CRU_WRITE(reg, 0, val, 0);
    }

    HAL_DBG("%s: index: 0x%" PRIx32 ", val: 0x%" PRIx32 "\n", __func__, index, val);

    return HAL_OK;
}

HAL_SECTION_SRAM_CODE
HAL_Status HAL_CRU_ClkSetDiv(uint32_t divName, uint32_t divValue)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t shift, mask, index, bank, maxDiv;
    uintptr_t reg;

    index = CLK_DIV_GET_REG_OFFSET(divName);
    shift = CLK_DIV_GET_BITS_SHIFT(divName);
    HAL_ASSERT(shift < 16);
    mask = CLK_DIV_GET_MASK(divName);
    maxDiv = CLK_DIV_GET_MAXDIV(divName) + 1;
    if (divValue > maxDiv) {
        divValue = maxDiv;
    }

    bank = CLK_DIV_GET_BANK(divName);
    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].selOffset + index * 4;
            CRU_WRITE(reg, shift, mask, (divValue - 1U));
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        CRU_WRITE(reg, shift, mask, (divValue - 1U));
    }

    return HAL_OK;
}

uint32_t HAL_CRU_ClkGetDiv(uint32_t divName)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t shift, mask, index, divValue, bank;
    uintptr_t reg;

    index = CLK_DIV_GET_REG_OFFSET(divName);
    shift = CLK_DIV_GET_BITS_SHIFT(divName);
    HAL_ASSERT(shift < 16);
    mask = CLK_DIV_GET_MASK(divName);
    bank = CLK_DIV_GET_BANK(divName);
    if (bank == 0) {
        reg = ctrl->banks[0].cruBase + ctrl->banks[0].selOffset + index * 4;
        divValue = ((CRU_READ(reg) & mask) >> shift) + 1;
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        divValue = ((CRU_READ(reg) & mask) >> shift) + 1;
    }

    return divValue;
}

HAL_SECTION_SRAM_CODE
HAL_Status HAL_CRU_ClkSetMux(uint32_t muxName, uint32_t muxValue)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t shift, mask, index, bank;
    uintptr_t reg;

    index = CLK_MUX_GET_REG_OFFSET(muxName);
    shift = CLK_MUX_GET_BITS_SHIFT(muxName);
    HAL_ASSERT(shift < 16);
    mask = CLK_MUX_GET_MASK(muxName);
    bank = CLK_MUX_GET_BANK(muxName);
    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].selOffset + index * 4;
            CRU_WRITE(reg, shift, mask, muxValue);
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        CRU_WRITE(reg, shift, mask, muxValue);
    }

    return HAL_OK;
}

HAL_SECTION_SRAM_CODE
uint32_t HAL_CRU_ClkGetMux(uint32_t muxName)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint32_t shift, mask, index, muxValue, bank;
    uintptr_t reg;

    index = CLK_MUX_GET_REG_OFFSET(muxName);
    shift = CLK_MUX_GET_BITS_SHIFT(muxName);
    HAL_ASSERT(shift < 16);
    mask = CLK_MUX_GET_MASK(muxName);
    bank = CLK_MUX_GET_BANK(muxName);
    if (bank == 0) {
        reg = ctrl->banks[0].cruBase + ctrl->banks[0].selOffset + index * 4;
        muxValue = ((CRU_READ(reg) & mask) >> shift);
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        muxValue = ((CRU_READ(reg) & mask) >> shift);
    }

    return muxValue;
}

HAL_Status HAL_CRU_ClkSetFracDiv(uint32_t fracDivName,
                                 uint32_t numerator,
                                 uint32_t denominator)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint64_t reg;
    uint32_t index, bank;

    index = CLK_DIV_GET_REG_OFFSET(fracDivName);
    bank = CLK_DIV_GET_BANK(fracDivName);
    if (bank == 0) {
        for (int i = 0; i < 8; i++) {
            reg = ctrl->banks[i].cruBase + ctrl->banks[i].selOffset + index * 4;
            CRU_WRITE(reg, 0, 0, ((numerator << 16) | denominator));
        }
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        CRU_WRITE(reg, 0, 0, ((numerator << 16) | denominator));
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_ClkGetFracDiv(uint32_t fracDivName,
                                 uint32_t *numerator,
                                 uint32_t *denominator)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint64_t reg;
    uint32_t index, bank;
    uint32_t val;

    index = CLK_DIV_GET_REG_OFFSET(fracDivName);
    bank = CLK_DIV_GET_BANK(fracDivName);
    if (bank == 0) {
        reg = ctrl->banks[0].cruBase + ctrl->banks[0].selOffset + index * 4;
        val = CRU_READ(reg);
    } else {
        reg = ctrl->banks[8].cruBase + ctrl->banks[8].selOffset + index * 4;
        val = CRU_READ(reg);
    }

    *numerator = (val & 0xffff0000) >> 16;
    *denominator = (val & 0x0000ffff);

    return HAL_OK;
}

static HAL_Status HAL_CRU_L0pllSetMode(uint32_t mode)
{
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uint64_t reg;

    for (int i = 0; i < 8; i++) {
        reg = ctrl->banks[i].cruBase + 0x280;
        CRU_WRITE(reg, 0, 0x3, mode);
    }

    return HAL_OK;
}

static uint32_t HAL_CRU_ClkGetVrvFreq(eCLOCK_Name clockName)
{
    if (s_vrvPvtFreq &&
        HAL_CRU_ClkGetMux(CLK_GET_MUX(clockName))) {
        return s_vrvPvtFreq;
    }

    return HAL_CRU_ClkGetFreq(CLK_CORE_SRC_LOCSYS);
}

static struct PVTPLL_CONFIG *HAL_CRU_PVTGetSettings(uint32_t rate, struct PVTPLL_CONFIG *pvtTable)
{
    uint32_t i = 0;

    for (i = 0; pvtTable[i].rate; i++) {
        if (rate == pvtTable[i].rate) {
            return pvtTable + i;
        }
    }

    return NULL;
}

static HAL_Status HAL_CRU_ClkSetVrvFreq(eCLOCK_Name clockName, uint32_t rate)
{
    const struct PVTPLL_CONFIG *pConfig = NULL;
    HAL_Status error = HAL_OK;
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uintptr_t pvtBase = ctrl->banks[9].cruBase;
    uint32_t clkMux = CLK_GET_MUX(clockName);

    pConfig = HAL_CRU_PVTGetSettings(rate, s_pvtVrvTable);
    if (!pConfig) {
        error = HAL_CRU_ClkSetFreq(CLK_CORE_SRC_LOCSYS, rate);
        if (error == HAL_OK) {
            HAL_CRU_ClkSetMux(clkMux, CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL_CLK_CORE_SRC_OUT_LOCSYS);
        }

        return error;
    }

    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_SEL_MASK,
                                             pConfig->ring << PVTPLL_GCK_LEN_GCK_RING_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_MASK,
                                             pConfig->length << PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_MODE_MASK | PVTPLL_GCK_CFG_GCK_EN_MASK,
                                             (0x1U << PVTPLL_GCK_CFG_GCK_MODE_SHIFT) |
                                             (0x1U << PVTPLL_GCK_CFG_GCK_EN_SHIFT)));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_START_MASK,
                                             0x1U << PVTPLL_GCK_CFG_GCK_START_SHIFT));
    pvtBase = ctrl->banks[10].cruBase;
    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_SEL_MASK,
                                             pConfig->ring << PVTPLL_GCK_LEN_GCK_RING_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_MASK,
                                             pConfig->length << PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_MODE_MASK | PVTPLL_GCK_CFG_GCK_EN_MASK,
                                             (0x1U << PVTPLL_GCK_CFG_GCK_MODE_SHIFT) |
                                             (0x1U << PVTPLL_GCK_CFG_GCK_EN_SHIFT)));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_START_MASK,
                                             0x1U << PVTPLL_GCK_CFG_GCK_START_SHIFT));

    /* Set clk_core_src_locsys_pvtpll_src_sel to pvtpll */
    HAL_CRU_ClkSetMux(CLK_GET_MUX(CLK_CORE_PVTPLL_SRC_LOCSYS), CLK_CORE_PVTPLL_SRC_LOCSYS_SEL_CLK_CORE_PVTPLL_I_LOCSYS);
    /* Set clk_core_src_locsys_pvtmux_sel to pvtpll */
    HAL_CRU_ClkSetMux(clkMux, CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL_CLK_CORE_PVTPLL_SRC_LOCSYS);

    s_vrvPvtFreq = rate;

    return HAL_OK;
}

#if defined(CRU_NPU_CLK_USE_NNS)
static uint32_t HAL_CRU_ClkGetNnsFreq(eCLOCK_Name clockName)
{
    if (s_nnsPvtFreq &&
        HAL_CRU_ClkGetMux(CLK_GET_MUX(clockName))) {
        return s_nnsPvtFreq;
    }

    return HAL_CRU_ClkGetFreq(ACLK_RKNN_ROOT_LOCSYS);
}

static HAL_Status HAL_CRU_ClkSetNnsFreq(eCLOCK_Name clockName, uint32_t rate)
{
    const struct PVTPLL_CONFIG *pConfig = NULL;
    HAL_Status error = HAL_OK;
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uintptr_t pvtBase = ctrl->banks[11].cruBase;
    uint32_t clkMux = CLK_GET_MUX(clockName);

    pConfig = HAL_CRU_PVTGetSettings(rate, s_pvtNnsTable);
    if (!pConfig) {
        error = HAL_CRU_ClkSetFreq(ACLK_RKNN_ROOT_LOCSYS, rate);
        if (error == HAL_OK) {
            HAL_CRU_ClkSetMux(clkMux, ACLK_RKNN_ROOT_SRC_SEL_ACLK_RKNN_ROOT_LOCSYS);
        }

        return error;
    }

    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_SEL_MASK,
                                             pConfig->ring << PVTPLL_GCK_LEN_GCK_RING_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_MASK,
                                             pConfig->length << PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_MODE_MASK | PVTPLL_GCK_CFG_GCK_EN_MASK,
                                             (0x1U << PVTPLL_GCK_CFG_GCK_MODE_SHIFT) |
                                             (0x1U << PVTPLL_GCK_CFG_GCK_EN_SHIFT)));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_START_MASK,
                                             0x1U << PVTPLL_GCK_CFG_GCK_START_SHIFT));

    /* Set clk_core_src_locsys_pvtpll_src_sel to pvtpll */
    HAL_CRU_ClkSetMux(CLK_GET_MUX(CLK_NPU_PVTPLL_SRC_LOCSYS), CLK_NPU_PVTPLL_SRC_LOCSYS_SEL_CLK_NNS_PVTPLL);
    /* Set clk_core_src_locsys_pvtmux_sel to pvtpll */
    HAL_CRU_ClkSetMux(clkMux, ACLK_RKNN_ROOT_SRC_SEL_CLK_NPU_PVTPLL_SRC_LOCSYS);

    s_nnsPvtFreq = rate;

    return HAL_OK;
}
#endif

static uint32_t HAL_CRU_ClkGetSrvFreq(eCLOCK_Name clockName)
{
    if (s_srvPvtFreq &&
        HAL_CRU_ClkGetMux(CLK_GET_MUX(clockName))) {
        return s_srvPvtFreq;
    }

    return HAL_CRU_ClkGetFreq(CLK_CORE_SRC);
}

static HAL_Status HAL_CRU_ClkSetSrvFreq(eCLOCK_Name clockName, uint32_t rate)
{
    const struct PVTPLL_CONFIG *pConfig = NULL;
    HAL_Status error = HAL_OK;
    const struct HAL_CRU_DEV *ctrl = CRU_GetInfo();
    uintptr_t pvtBase = ctrl->banks[12].cruBase;
    uint32_t clkMux = CLK_GET_MUX(clockName);

    pConfig = HAL_CRU_PVTGetSettings(rate, s_pvtSrvTable);
    if (!pConfig) {
        error = HAL_CRU_ClkSetFreq(CLK_CORE_SRC, rate);
        if (error == HAL_OK) {
            HAL_CRU_ClkSetMux(clkMux, CLK_PLL_CPU_CORE_SEL_CLK_CORE_SRC_OUT);
        }

        return error;
    }

    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_SEL_MASK,
                                             pConfig->ring << PVTPLL_GCK_LEN_GCK_RING_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x24, VAL_MASK_WE(PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_MASK,
                                             pConfig->length << PVTPLL_GCK_LEN_GCK_RING_LEN_SEL_SHIFT));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_MODE_MASK | PVTPLL_GCK_CFG_GCK_EN_MASK,
                                             (0x1U << PVTPLL_GCK_CFG_GCK_MODE_SHIFT) |
                                             (0x1U << PVTPLL_GCK_CFG_GCK_EN_SHIFT)));
    PVTPLL_WRITE(pvtBase + 0x20, VAL_MASK_WE(PVTPLL_GCK_CFG_GCK_START_MASK,
                                             0x1U << PVTPLL_GCK_CFG_GCK_START_SHIFT));

    /* Set clk_core_src_subsys_pvtpll_src_sel to pvtpll */
    HAL_CRU_ClkSetMux(CLK_GET_MUX(CLK_CORE_PVTPLL_SRC), CLK_CORE_PVTPLL_SRC_SEL_CLK_CORE_PVTPLL);
    /* Set clk_core_src_subsys_pvtmux_sel to pvtpll */
    HAL_CRU_ClkSetMux(clkMux, CLK_PLL_CPU_CORE_SEL_CLK_CORE_PVTPLL_SRC);

    s_srvPvtFreq = rate;

    return HAL_OK;
}

#endif /* CRU_CLK_USE_CON_BANK && CRU_CLK_USE_MESH*/

/**
 * @brief Get frac clk freq.
 * @param  clockName: CLOCK_Name id
 * @return clk rate.
 * How to calculate the Frac clk divider:
 *     numerator is frac register[31:16]
 *     denominator is frac register[15:0]
 *     clk rate = pRate * numerator / denominator
 *     for a better jitter, pRate > 20 * rate
 */
static uint32_t HAL_CRU_ClkFracGetFreq(eCLOCK_Name clockName)
{
    uint32_t freq = 0;
    uint32_t muxSrc = 0, divFrac = 0;
    uint32_t n, m, pRate;
    uint32_t rateTable[5] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE };

    switch (clockName) {
    case CLK_AUDIO_FRAC0:
        muxSrc = CLK_GET_MUX(CLK_AUDIO_FRAC0);
        divFrac = CLK_GET_DIV(CLK_AUDIO_FRAC0);
        break;
    case CLK_UART_FRAC0:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC0);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC0);
        break;
    case CLK_UART_FRAC1:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC1);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC1);
        break;
    case CLK_UART_FRAC2:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC2);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC2);
        break;
    default:

        return HAL_INVAL;
    }

    pRate = HAL_CRU_MuxGetFreqArray(muxSrc, rateTable, 5);
    HAL_CRU_ClkGetFracDiv(divFrac, &n, &m);
    freq = pRate / m * n;

    return freq;
}

/**
 * @brief Set frac clk freq.
 * @param  clockName: CLOCK_Name id.
 * @param  rate: clk set rate
 * @return HAL_Status.
 * How to calculate the Frac clk divider:
 *     if pRate > 20 * rate, select frac divider
 *     else select normal divider, but the clk rate may be not accurate
 */
static HAL_Status HAL_CRU_ClkFracSetFreq(eCLOCK_Name clockName, uint32_t rate)
{
    uint32_t muxSrc, divFrac, mux;
    uint32_t n = 0, m = 0, pRate = s_gpllFreq;

    switch (clockName) {
    case CLK_AUDIO_FRAC0:
        muxSrc = CLK_GET_MUX(CLK_AUDIO_FRAC0);
        divFrac = CLK_GET_DIV(CLK_AUDIO_FRAC0);
        break;
    case CLK_UART_FRAC0:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC0);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC0);
        break;
    case CLK_UART_FRAC1:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC1);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC1);
        break;
    case CLK_UART_FRAC2:
        muxSrc = CLK_GET_MUX(CLK_UART_FRAC2);
        divFrac = CLK_GET_DIV(CLK_UART_FRAC2);
        break;
    default:

        return HAL_INVAL;
    }

    if ((!(PLL_INPUT_OSC_RATE % rate))) {
        pRate = PLL_INPUT_OSC_RATE;
        mux = 4;
    } else if (!(s_l0pllFreq % rate)) {
        pRate = s_l0pllFreq;
        mux = 3;
    } else if (!(s_mpllFreq % rate)) {
        pRate = s_mpllFreq;
        mux = 1;
    } else {
        pRate = s_gpllFreq;
        mux = 0;
    }
    HAL_CRU_FracdivGetConfig(rate, pRate, &n, &m);
    HAL_CRU_ClkSetMux(muxSrc, mux);
    HAL_CRU_ClkSetFracDiv(divFrac, n, m);

    return HAL_OK;
}

static uint32_t HAL_CRU_ClkGetOtherFreq(eCLOCK_Name clockName)
{
    uint32_t clkMux = CLK_GET_MUX(clockName);
    uint32_t clkDiv = CLK_GET_DIV(clockName);
    uint32_t pRate = s_gpllFreq, freq;
    uint32_t uartTable[6] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE, s_fracUart0Freq };
    uint32_t voiceTable0[6] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE, s_fracVoice0Freq };
    uint32_t macTable[5] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, s_gmacPtpRefFreq };

    switch (clockName) {
    case CLK_UART_FRAC0:
    case CLK_UART_FRAC1:
    case CLK_UART_FRAC2:
    case CLK_AUDIO_FRAC0:
        return HAL_CRU_ClkFracGetFreq(clockName);
    case SCLK_UART0:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC0);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, uartTable, 6);
        break;
    case SCLK_UART1:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC1);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, uartTable, 6);
        break;
    case SCLK_UART2:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC2);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, uartTable, 6);
        break;
    case MCLK_SAI_SRC:
        voiceTable0[5] = HAL_CRU_ClkFracGetFreq(CLK_AUDIO_FRAC0);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 6);
        break;
    case CLK_GMAC_PTP_REF:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, macTable, 5);
        break;

    default:
        break;
    }
    if (clkDiv) {
        freq = pRate / (HAL_CRU_ClkGetDiv(clkDiv));
    } else {
        freq = pRate;
    }

    return freq;
}

static HAL_Status HAL_CRU_ClkSetOtherFreq(eCLOCK_Name clockName, uint32_t rate)
{
    uint32_t clkMux = CLK_GET_MUX(clockName);
    uint32_t clkDiv = CLK_GET_DIV(clockName);
    uint32_t pRate = s_gpllFreq, mux = 0, div;
    uint32_t uartTable[6] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE, s_fracUart0Freq };
    uint32_t voiceTable0[6] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE, s_fracVoice0Freq };
    uint32_t macTable[5] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, s_gmacPtpRefFreq };

    switch (clockName) {
    case CLK_UART_FRAC0:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracUart0Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_UART_FRAC1:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracUart1Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_UART_FRAC2:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracUart2Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_AUDIO_FRAC0:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracVoice0Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;

    case SCLK_UART0:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC0);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, uartTable, 6, &pRate, 1);
        break;
    case SCLK_UART1:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC1);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, uartTable, 6, &pRate, 1);
        break;
    case SCLK_UART2:
        uartTable[5] = HAL_CRU_ClkFracGetFreq(CLK_UART_FRAC2);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, uartTable, 6, &pRate, 1);
        break;
    case MCLK_SAI_SRC:
        voiceTable0[5] = HAL_CRU_ClkFracGetFreq(CLK_AUDIO_FRAC0);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 6, &pRate, 1);
        break;
    case CLK_GMAC_PTP_REF:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, macTable, 5, &pRate, 1);
        break;

    default:
        break;
    }

    div = HAL_DIV_ROUND_UP(pRate, rate);
    if (clkMux) {
        HAL_CRU_ClkSetMux(clkMux, mux);
    }
    if (clkDiv) {
        HAL_CRU_ClkSetDiv(clkDiv, div);
    }

    return HAL_OK;
}

static void CRU_Init(void)
{
    GPLL.conOffset0 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x60);
    GPLL.conOffset1 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x64);
    GPLL.conOffset2 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x68);
    GPLL.conOffset3 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x6c);
    GPLL.modeOffset = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x280);

    MPLL.conOffset0 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x00);
    MPLL.conOffset1 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x04);
    MPLL.conOffset2 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x08);
    MPLL.conOffset3 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x0c);
    MPLL.modeOffset = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x284);

    L0PLL.conOffset0 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x80);
    L0PLL.conOffset1 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x84);
    L0PLL.conOffset2 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x88);
    L0PLL.conOffset3 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x8c);
    L0PLL.modeOffset = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x300);

    DPLL.conOffset0 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x40);
    DPLL.conOffset1 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x44);
    DPLL.conOffset2 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x48);
    DPLL.conOffset3 = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x4c);
    DPLL.modeOffset = (__IO uint32_t *)(g_cruDev.banks[8].cruBase + 0x284);

    s_gpllFreq = HAL_CRU_GetPllFreq(&GPLL);
    s_mpllFreq = HAL_CRU_GetPllFreq(&MPLL);
    s_l0pllFreq = HAL_CRU_GetPllFreq(&L0PLL) / 2;
    s_dpllFreq = HAL_CRU_GetPllFreq(&DPLL);
    s_fracUart0Freq = HAL_CRU_ClkGetOtherFreq(CLK_UART_FRAC0);
    s_fracUart1Freq = HAL_CRU_ClkGetOtherFreq(CLK_UART_FRAC1);
    s_fracUart2Freq = HAL_CRU_ClkGetOtherFreq(CLK_UART_FRAC2);
    s_fracVoice0Freq = HAL_CRU_ClkGetOtherFreq(CLK_AUDIO_FRAC0);
}

/**
 * @brief Get clk freq.
 * @param  clockName: CLOCK_Name id.
 * @return rate.
 * @attention these APIs allow direct use in the HAL layer.
 */
uint32_t HAL_CRU_ClkGetFreq(eCLOCK_Name clockName)
{
    uint32_t freq;
    uint32_t clkMux = CLK_GET_MUX(clockName);
    uint32_t clkDiv = CLK_GET_DIV(clockName);
    uint32_t pRate = s_gpllFreq;
    uint32_t rateTable[5] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE };

    if (!s_gpllFreq) {
        CRU_Init();
    }
    switch (clockName) {
    case PLL_GPLL:
        freq = HAL_CRU_GetPllFreq(&GPLL);
        s_gpllFreq = freq;

        return freq;
    case PLL_MPLL:
        freq = HAL_CRU_GetPllFreq(&MPLL);
        s_mpllFreq = freq;

        return freq;
    case PLL_L0PLL:
        freq = HAL_CRU_GetPllFreq(&L0PLL);
        s_l0pllFreq = freq / 2;

        return freq;
    case CLK_CORE:
        freq = HAL_CRU_ClkGetSrvFreq(clockName);

        return freq;
    case ACLK_RKNN_LOCSYS:
#if defined(CRU_NPU_CLK_USE_NNS)
        freq = HAL_CRU_ClkGetNnsFreq(clockName);
#else
        freq = HAL_CRU_ClkGetNpuFreq(clockName);
#endif

        return freq;
    case CLK_CORE_LOCSYS:
        freq = HAL_CRU_ClkGetVrvFreq(clockName);

        return freq;

    case CLK_DRAM_REFRESH:
    case CLK_MATRIX_50M:
    case CLK_MATRIX_100M:
    case CLK_MATRIX_200M:
    case CLK_MATRIX_400M:
    case SCLK_APB2ASB_MST_IP3:
    case ACLK_PERI_ROOT:
    case CLK_CORE_SRC:
    case PCLK_CORE_ROOT:
    case SCLK_APB2ASB_MST:
    case CLK_PIC_CORE:
    case ACLK_VIDEO_ROOT:
    case CLK_CORE_RGA2E:
    case ACLK_PHP_ROOT:
    case ACLK_CE_ROOT:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq);
        break;
    case SCLK_APB2ASB_SLV_IP3:
    case CLK_GMAC_125M:
    case REFCLKO25M_GMAC_OUT:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, s_gpllFreq, s_mpllFreq, s_dpllFreq);
        break;
    case ACLK_TOP_ROOT:
    case CLK_TSADC:
    case CCLK_SRC_SDMMC0:
    case SCLK_FSPI_X2:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, rateTable, 5);
        break;
    case PCLK_TOP_ROOT:
    case PCLK_PERI_ROOT:
    case CLK_PWM:
    case PCLK_PHP_ROOT:
    case PCLK_CE_ROOT:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE);
        break;
    case HCLK_TOP_ROOT:
    case HCLK_PERI_ROOT:
    case CLK_SMBUS:
    case CLK_I2C0:
    case CLK_I2C1:
    case CLK_I2C2:
    case CLK_I2C3:
    case CLK_I2C4:
    case HCLK_VIDEO_ROOT:
    case HCLK_CE_ROOT:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_dpllFreq / 4, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE);
        break;
    case MCLK_SAI:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(MCLK_SAI_SRC), s_saiMclkInFreq);
        break;
    case CLK_SPI0:
    case CLK_SPI1:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, s_dpllFreq / 4, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;
    case CLK_TIMER0_ROOT:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;

    case CLK_PCIE0_100M_SRC:
    case CLK_PCIE1_100M_SRC:
        pRate = s_gpllFreq;
        break;
    case CLK_REF_PCIE0_INNER_PHY:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(CLK_PCIE0_100M_SRC), PLL_INPUT_OSC_RATE);
        break;
    case CLK_REF_PCIE1_INNER_PHY:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(CLK_PCIE1_100M_SRC), PLL_INPUT_OSC_RATE);
        break;
    case PCLK_PMU_ROOT:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE, 32768);
        break;
    case CLK_PMU:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, PLL_INPUT_OSC_RATE, 32768);
        break;
    case CLK_PKA_CRYPTO_S:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_dpllFreq / 2, s_dpllFreq / 4, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;

    case ACLK_NBCT_ROOT:
    case PCLK_ROOT_LOCSYS:
    case LCLK_SUBTOLOC:
    case ACLK_RKSDRC_ROOT_LOCSYS:
    case LCLK_RKSDRC_BIU:
    case PCLK_RKSDRC_ROOT:
    case ACLK_RKNN_ROOT_LOCSYS:
    case PCLK_RKNN_ROOT:
    case CLK_PIC_CORE_LOCSYS:
    case CLK_CORE_SRC_LOCSYS:
    case SCLK_APB2ASB_SLV_LOCSYS:
    case LCLK_BRIDGE_BIU:
    case ACLK_BRIDGE_BIU:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_mpllFreq, s_dpllFreq, s_l0pllFreq, s_gpllFreq);
        break;
    case CLK_RKSDRC_LOCSYS_ROOT:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_mpllFreq / 2, s_dpllFreq / 2, s_l0pllFreq, s_gpllFreq);
        break;
    case TCLK_WDT:
    case TCLK_WDT_LOCSYS:
        return PLL_INPUT_OSC_RATE;
    default:

        return HAL_CRU_ClkGetOtherFreq(clockName);
    }
    if ((clkMux == 0) && (clkDiv == 0)) {
        return 0;
    }

    if (clkDiv) {
        freq = pRate / (HAL_CRU_ClkGetDiv(clkDiv));
    } else {
        freq = pRate;
    }

    return freq;
}

/**
 * @brief Set clk freq.
 * @param  clockName: CLOCK_Name id.
 * @param  rate: clk rate.
 * @return HAL_Status.
 * @attention these APIs allow direct use in the HAL layer.
 */

HAL_SECTION_SRAM_CODE
HAL_Status HAL_CRU_ClkSetFreq(eCLOCK_Name clockName, uint32_t rate)
{
    HAL_Status error = HAL_OK;
    uint32_t clkMux = CLK_GET_MUX(clockName), mux = 0;
    uint32_t clkDiv = CLK_GET_DIV(clockName), div = 0;
    uint32_t pRate = 0;
    uint32_t rateTable[5] = { s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, PLL_INPUT_OSC_RATE };

    if (!s_gpllFreq) {
        CRU_Init();
    }

    switch (clockName) {
    case PLL_GPLL:
        error = HAL_CRU_SetPllFreq(&GPLL, rate);
        s_gpllFreq = HAL_CRU_GetPllFreq(&GPLL);

        return error;
    case PLL_MPLL:
        error = HAL_CRU_SetPllFreq(&MPLL, rate);
        s_mpllFreq = HAL_CRU_GetPllFreq(&MPLL);

        return error;
    case PLL_L0PLL:
        HAL_CRU_L0pllSetMode(0);
        error = HAL_CRU_SetPllFreq(&L0PLL, rate);
        HAL_CRU_L0pllSetMode(1);
        s_l0pllFreq = HAL_CRU_GetPllFreq(&L0PLL) / 2;

        return error;
    case CLK_CORE:
        error = HAL_CRU_ClkSetSrvFreq(clockName, rate);

        return error;
    case ACLK_RKNN_LOCSYS:
#if defined(CRU_NPU_CLK_USE_NNS)
        error = HAL_CRU_ClkSetNnsFreq(clockName, rate);
#else
        error = HAL_CRU_ClkSetNpuFreq(clockName, rate);
#endif

        return error;
    case CLK_CORE_LOCSYS:
        error = HAL_CRU_ClkSetVrvFreq(clockName, rate);

        return error;

    case CLK_DRAM_REFRESH:
    case CLK_MATRIX_50M:
    case CLK_MATRIX_100M:
    case CLK_MATRIX_200M:
    case CLK_MATRIX_400M:
    case SCLK_APB2ASB_MST_IP3:
    case ACLK_PERI_ROOT:
    case CLK_CORE_SRC:
    case PCLK_CORE_ROOT:
    case SCLK_APB2ASB_MST:
    case CLK_PIC_CORE:
    case ACLK_VIDEO_ROOT:
    case CLK_CORE_RGA2E:
    case ACLK_PHP_ROOT:
    case ACLK_CE_ROOT:
        mux = HAL_CRU_RoundFreqGetMux4(rate, s_gpllFreq, s_mpllFreq, s_dpllFreq, s_l0pllFreq, &pRate);
        break;
    case SCLK_APB2ASB_SLV_IP3:
    case CLK_GMAC_125M:
    case REFCLKO25M_GMAC_OUT:
        mux = HAL_CRU_RoundFreqGetMux3(rate, s_gpllFreq, s_mpllFreq, s_dpllFreq, &pRate);
        break;

    case ACLK_TOP_ROOT:
    case CLK_TSADC:
    case CCLK_SRC_SDMMC0:
    case SCLK_FSPI_X2:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, rateTable, 5, &pRate, 1);
        break;
    case PCLK_TOP_ROOT:
    case PCLK_PERI_ROOT:
    case CLK_PWM:
    case PCLK_PHP_ROOT:
    case PCLK_CE_ROOT:
        mux = HAL_CRU_FreqGetMux3(rate, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE);
        break;
    case HCLK_TOP_ROOT:
    case HCLK_PERI_ROOT:
    case CLK_SMBUS:
    case CLK_I2C0:
    case CLK_I2C1:
    case CLK_I2C2:
    case CLK_I2C3:
    case CLK_I2C4:
    case HCLK_VIDEO_ROOT:
    case HCLK_CE_ROOT:
        mux = HAL_CRU_FreqGetMux4(rate, s_dpllFreq / 4, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE);
        break;
    case MCLK_SAI:
        mux = HAL_CRU_FreqGetMux2(rate, HAL_CRU_ClkGetFreq(MCLK_SAI_SRC), s_saiMclkInFreq);
        break;
    case CLK_SPI0:
    case CLK_SPI1:
        mux = HAL_CRU_FreqGetMux3(rate, s_dpllFreq / 4, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;
    case CLK_TIMER0_ROOT:
        mux = HAL_CRU_FreqGetMux2(rate, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;
    case CLK_PCIE0_100M_SRC:
    case CLK_PCIE1_100M_SRC:
        pRate = s_gpllFreq;
        break;
    case CLK_REF_PCIE0_INNER_PHY:
        mux = HAL_CRU_FreqGetMux2(rate, HAL_CRU_ClkGetFreq(CLK_PCIE0_100M_SRC), PLL_INPUT_OSC_RATE);
        break;
    case CLK_REF_PCIE1_INNER_PHY:
        mux = HAL_CRU_FreqGetMux2(rate, HAL_CRU_ClkGetFreq(CLK_PCIE1_100M_SRC), PLL_INPUT_OSC_RATE);
        break;
    case PCLK_PMU_ROOT:
        mux = HAL_CRU_FreqGetMux4(rate, s_gpllFreq / 10, s_gpllFreq / 20, PLL_INPUT_OSC_RATE, 32768);
        break;
    case CLK_PMU:
        mux = HAL_CRU_FreqGetMux2(rate, PLL_INPUT_OSC_RATE, 32768);
        break;
    case CLK_PKA_CRYPTO_S:
        mux = HAL_CRU_FreqGetMux4(rate, s_dpllFreq / 2, s_dpllFreq / 4, s_gpllFreq / 10, PLL_INPUT_OSC_RATE);
        break;

    case ACLK_NBCT_ROOT:
    case PCLK_ROOT_LOCSYS:
    case LCLK_SUBTOLOC:
    case ACLK_RKSDRC_ROOT_LOCSYS:
    case LCLK_RKSDRC_BIU:
    case PCLK_RKSDRC_ROOT:
    case ACLK_RKNN_ROOT_LOCSYS:
    case PCLK_RKNN_ROOT:
    case CLK_PIC_CORE_LOCSYS:
    case CLK_CORE_SRC_LOCSYS:
    case SCLK_APB2ASB_SLV_LOCSYS:
    case LCLK_BRIDGE_BIU:
    case ACLK_BRIDGE_BIU:
        mux = HAL_CRU_RoundFreqGetMux4(rate, s_mpllFreq, s_dpllFreq, s_l0pllFreq, s_gpllFreq, &pRate);
        break;
    case CLK_RKSDRC_LOCSYS_ROOT:
        mux = HAL_CRU_RoundFreqGetMux4(rate, s_mpllFreq / 2, s_dpllFreq / 2, s_l0pllFreq, s_gpllFreq, &pRate);
        break;
    default:

        return HAL_CRU_ClkSetOtherFreq(clockName, rate);
    }

    if ((clkMux == 0) && (clkDiv == 0)) {
        return HAL_INVAL;
    }

    div = HAL_DIV_ROUND_UP(pRate, rate);
    if (clkMux) {
        HAL_CRU_ClkSetMux(clkMux, mux);
    }
    if (clkDiv) {
        HAL_CRU_ClkSetDiv(clkDiv, div);
    }

    return HAL_OK;
}

HAL_Status HAL_CRU_PvtConfig(struct HAL_PVT_CFG *pvtCfg)
{
    HAL_Status (*setFreq)(eCLOCK_Name clockName, uint32_t rate);

    struct PVTPLL_CONFIG *pvtTable;
    uint32_t curFreq, i = 0;

    if (!pvtCfg) {
        return HAL_OK;
    }

    switch (pvtCfg->clk) {
    case CLK_CORE:
        pvtTable = s_pvtSrvTable;
        curFreq = s_srvPvtFreq;
        setFreq = HAL_CRU_ClkSetSrvFreq;
        break;
    case CLK_CORE_LOCSYS:
        pvtTable = s_pvtVrvTable;
        curFreq = s_vrvPvtFreq;
        setFreq = HAL_CRU_ClkSetVrvFreq;
        break;
    case ACLK_RKNN_LOCSYS:
#if defined(CRU_NPU_CLK_USE_NNS)
        pvtTable = s_pvtNnsTable;
        curFreq = s_nnsPvtFreq;
        setFreq = HAL_CRU_ClkSetNnsFreq;
        break;
#else
        pvtTable = s_pvtNpuTable;
        curFreq = s_npuPvtFreq;
        setFreq = HAL_CRU_ClkSetNpuFreq;
        break;
#endif
    default:

        return HAL_INVAL;
    }

    for (i = 0; pvtTable[i].rate; i++) {
        if (pvtTable[i].rate == pvtCfg->rate) {
            pvtTable[i].length = pvtCfg->length;
            break;
        }
    }

    if (curFreq && (curFreq == pvtCfg->rate) &&
        HAL_CRU_ClkGetMux(CLK_GET_MUX(pvtCfg->clk))) {
        setFreq(pvtCfg->clk, curFreq);
    }

    return HAL_OK;
}

/**
 * @brief wdt glbrst enable.
 * @param  wdtType: wdt reset type.
 * @return HAL_OK.
 * @attention these APIs allow direct use in the HAL layer.
 */
HAL_Status HAL_CRU_WdtGlbRstEnable(eCRU_WdtRstType wdtType)
{
    uint32_t mask = 0, val = 0, mask_en = 0, val_en = 0;

    switch (wdtType) {
    case GLB_RST_FST_WDT0:
        mask = SUBSYS_CRU_GLB_RST_CON2_SUBSOC_WDT_TRIG_GLBRST_SEL_MASK;
        val = (1 << SUBSYS_CRU_GLB_RST_CON2_SUBSOC_WDT_TRIG_GLBRST_SEL_SHIFT);
        mask_en = SUBSYS_CRU_GLB_RST_CON1_SUBSOC_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_SUBSOC_WDT_TRIG_GLBRST_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT0:
        mask = SUBSYS_CRU_GLB_RST_CON2_SUBSOC_WDT_TRIG_GLBRST_SEL_MASK;
        mask_en = SUBSYS_CRU_GLB_RST_CON1_SUBSOC_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_SUBSOC_WDT_TRIG_GLBRST_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT1:
        mask = SUBSYS_CRU_GLB_RST_CON2_VRV0_WDT_TRIG_GLBRST_SEL_MASK;
        val = (1 << SUBSYS_CRU_GLB_RST_CON2_VRV0_WDT_TRIG_GLBRST_SEL_SHIFT);
        mask_en = SUBSYS_CRU_GLB_RST_CON1_VRV0_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_VRV0_WDT_TRIG_GLBRST_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT1:
        mask = SUBSYS_CRU_GLB_RST_CON2_VRV0_WDT_TRIG_GLBRST_SEL_MASK;
        mask_en = SUBSYS_CRU_GLB_RST_CON1_VRV0_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_VRV0_WDT_TRIG_GLBRST_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT2:
        mask = SUBSYS_CRU_GLB_RST_CON2_VRV1_WDT_TRIG_GLBRST_SEL_MASK;
        val = (1 << SUBSYS_CRU_GLB_RST_CON2_VRV1_WDT_TRIG_GLBRST_SEL_SHIFT);
        mask_en = SUBSYS_CRU_GLB_RST_CON1_VRV1_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_VRV1_WDT_TRIG_GLBRST_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT2:
        mask = SUBSYS_CRU_GLB_RST_CON2_VRV1_WDT_TRIG_GLBRST_SEL_MASK;
        mask_en = SUBSYS_CRU_GLB_RST_CON1_VRV1_WDT_TRIG_GLBRST_EN_MASK;
        val_en = (1 << SUBSYS_CRU_GLB_RST_CON1_VRV1_WDT_TRIG_GLBRST_EN_SHIFT);
        break;

    default:

        return HAL_INVAL;
    }
    CRU_WRITE(g_cruDev.banks[8].cruBase + 0xc1c, mask_en, 0, val_en);
    CRU_WRITE(g_cruDev.banks[8].cruBase + 0xc20, mask, 0, val);

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* RKMCU_RK1820 && HAL_CRU_MODULE_ENABLED */
