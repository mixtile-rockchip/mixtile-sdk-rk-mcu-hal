/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

/* for dsp simple cru driver */
#if defined(RKMCU_RK2116) && defined(HAL_DSP_CORE) && defined(HAL_CRU_MODULE_ENABLED)

static uint32_t s_gpllFreq;
static uint32_t s_vpll0Freq;
static uint32_t s_vpll1Freq;
static uint32_t s_clkRcFreq = 4000000;
static uint32_t s_fracUart0Freq;
static uint32_t s_fracUart1Freq;
static uint32_t s_fracVoice0Freq;
static uint32_t s_fracVoice1Freq;
static uint32_t s_fracVoice2Freq;
static uint32_t s_fracCom0Freq;
static uint32_t s_intVoice0Freq;
static uint32_t s_intVoice1Freq;
static uint32_t s_intVoice2Freq;
static uint32_t s_sai0MclkIoIn;
static uint32_t s_sai1MclkIoIn;
static uint32_t s_sai2MclkIoIn;
static uint32_t s_sai3MclkIoIn;
static uint32_t s_sai4MclkIoIn;
static uint32_t s_sai5MclkIoIn;
static uint32_t s_sai6MclkIoIn;
static uint32_t s_sai7MclkIoIn;

static struct PLL_CONFIG PLL_TABLE_24M[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1350000000, 4, 225, 1, 1, 1, 0),
    RK_PLL_RATE(1179648000, 1, 49, 1, 1, 0, 2550137),
    RK_PLL_RATE(1000000000, 3, 125, 1, 1, 1, 0),
    RK_PLL_RATE(993484800, 1, 41, 1, 1, 0, 6630355),
    RK_PLL_RATE(983040000, 1, 40, 1, 1, 0, 16106127),
    RK_PLL_RATE(903168000, 1, 75, 2, 1, 0, 4429185),
    RK_PLL_RATE(800000000, 3, 200, 2, 1, 1, 0),
    { 0 /* sentinel */ },
};

static struct PLL_SETUP GPLL = {
    .conOffset0 = &(PMU_CRU->GPLL_CON[0]),
    .conOffset1 = &(PMU_CRU->GPLL_CON[1]),
    .conOffset2 = &(PMU_CRU->GPLL_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 0,
    .lockShift = 10,
    .modeMask = 0x3 << 0,
    .rateTable = PLL_TABLE_24M,
};

static struct PLL_SETUP VPLL0 = {
    .conOffset0 = &(PMU_CRU->VPLL0_CON[0]),
    .conOffset1 = &(PMU_CRU->VPLL0_CON[1]),
    .conOffset2 = &(PMU_CRU->VPLL0_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 2,
    .lockShift = 10,
    .modeMask = 0x3 << 2,
    .rateTable = PLL_TABLE_24M,
};

static struct PLL_SETUP VPLL1 = {
    .conOffset0 = &(PMU_CRU->VPLL1_CON[0]),
    .conOffset1 = &(PMU_CRU->VPLL1_CON[1]),
    .conOffset2 = &(PMU_CRU->VPLL1_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 4,
    .lockShift = 10,
    .modeMask = 0x3 << 4,
    .rateTable = PLL_TABLE_24M,
};

#define CRU_READ(r)           (*(volatile uint32_t *)((uintptr_t)(r)))
#define CRU_WRITE(r, b, w, v) (*(volatile uint32_t *)((uintptr_t)(r)) = ((w) << (16) | (v) << (b)))

static const struct HAL_CRU_DEV *CRU_GetInfo(void)
{
    return &g_cruDev;
}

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
    uint32_t n, m, pRate, n_h, m_h;

    switch (clockName) {
    case CLK_FRAC_VOICE0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE0);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE0);
        break;
    case CLK_FRAC_VOICE1:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE1);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE1);
        break;
    case CLK_FRAC_VOICE2:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE2);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE2);
        break;
    case CLK_FRAC_COMMON0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_COMMON0);
        divFrac = CLK_GET_DIV(CLK_FRAC_COMMON0);
        break;
    case CLK_32K_FRAC:
        divFrac = CLK_GET_DIV(CLK_32K_FRAC);
        pRate = PLL_INPUT_OSC_RATE;
        break;
    default:

        return HAL_INVAL;
    }

    switch (clockName) {
    case CLK_FRAC_COMMON0:
        pRate = HAL_CRU_MuxGetFreq4(muxSrc, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        HAL_CRU_ClkGetFracDiv(divFrac, &n, &m);
        freq = pRate / m * n;

        return freq;
    case CLK_FRAC_VOICE0:
    case CLK_FRAC_VOICE1:
    case CLK_FRAC_VOICE2:
        pRate = HAL_CRU_MuxGetFreq4(muxSrc, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        HAL_CRU_ClkGetFracDiv(divFrac, &n, &m);
        n_h = (CRU->CLKSEL_CON[CLK_DIV_GET_REG_OFFSET(divFrac) + 1] & 0xff00) >> 8;
        m_h = (CRU->CLKSEL_CON[CLK_DIV_GET_REG_OFFSET(divFrac) + 1] & 0xff);
        n = (n_h << 16) | n;
        m = (m_h << 16) | m;
        freq = pRate / m * n;

        return freq;
    case CLK_32K_FRAC:
        pRate = PLL_INPUT_OSC_RATE;
        n = (PMU_CRU->CLKSEL_CON[2] & 0xffff0000) >> 16;
        m = (PMU_CRU->CLKSEL_CON[2] & 0xffff);
        freq = pRate / m * n;

        return freq;
    default:

        return HAL_INVAL;
    }
}

static uint32_t HAL_CRU_ClkGetOtherFreq(eCLOCK_Name clockName)
{
    uint32_t clkMux = CLK_GET_MUX(clockName);
    uint32_t clkDiv = CLK_GET_DIV(clockName);
    uint32_t pRate = s_gpllFreq, freq;
    uint32_t table[16];
    uint32_t voiceTable0[17] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                                 s_fracCom0Freq, s_sai0MclkIoIn, s_sai1MclkIoIn, s_sai2MclkIoIn, s_sai3MclkIoIn, s_sai4MclkIoIn, s_sai5MclkIoIn, s_sai6MclkIoIn, s_sai7MclkIoIn };
    uint32_t flexTable[12] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                               s_fracCom0Freq, s_fracUart0Freq, s_fracUart1Freq, 200000000, 150000000 };

    switch (clockName) {
    case CLK_FRAC_VOICE0:
    case CLK_FRAC_VOICE1:
    case CLK_FRAC_VOICE2:
    case CLK_FRAC_COMMON0:
    case CLK_32K_FRAC:
        return HAL_CRU_ClkFracGetFreq(clockName);
    case MCLK_PDM:
    case CLKOUT_PDM:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;

    case SCLK_SAI0:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI0);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI1:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI1);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI2:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI2);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI3:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI3);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI4:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI4);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI5:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI5);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI6:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI6);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI7:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI7);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case MCLK_OUT_SAI0:
    case MCLK_OUT_SAI1:
    case MCLK_OUT_SAI2:
    case MCLK_OUT_SAI3:
    case MCLK_OUT_SAI4:
    case MCLK_OUT_SAI5:
    case MCLK_OUT_SAI6:
    case MCLK_OUT_SAI7:
    case MCLK_SPDIFTX:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 16);
        break;
    case MCLK_ASRC0:
    case MCLK_ASRC1:
    case MCLK_ASRC2:
    case MCLK_ASRC3:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 16);
        break;
    case LRCK_ASRC0_SRC:
    case LRCK_ASRC1_SRC:
    case LRCK_ASRC2_SRC:
    case LRCK_ASRC3_SRC:
    case LRCK_ASRC0_DST:
    case LRCK_ASRC1_DST:
    case LRCK_ASRC2_DST:
    case LRCK_ASRC3_DST:
    case LRCK_ASRC4_SRC:
    case LRCK_ASRC5_SRC:
    case LRCK_ASRC6_SRC:
    case LRCK_ASRC7_SRC:
    case LRCK_ASRC4_DST:
    case LRCK_ASRC5_DST:
    case LRCK_ASRC6_DST:
    case LRCK_ASRC7_DST:
        table[0] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC0);
        table[1] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC1);
        table[2] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC2);
        table[3] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC3);
        table[4] = HAL_CRU_ClkGetFreq(MCLK_SPDIFTX);
        table[5] = HAL_CRU_ClkGetFreq(MCLK_SPDIFRX);
        table[6] = HAL_CRU_ClkGetOtherFreq(CLKOUT_PDM);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, table, 15);
        break;
    case CLK_FLEXBUS_LS0:
    case CLK_FLEXBUS_LS1:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, flexTable, 12);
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
    uint32_t table[16];
    uint32_t voiceTable0[17] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                                 s_fracCom0Freq, s_sai0MclkIoIn, s_sai1MclkIoIn, s_sai2MclkIoIn, s_sai3MclkIoIn, s_sai4MclkIoIn, s_sai5MclkIoIn, s_sai6MclkIoIn, s_sai7MclkIoIn };
    uint32_t flexTable[12] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                               s_fracCom0Freq, s_fracUart0Freq, s_fracUart1Freq, 200000000, 150000000 };

    switch (clockName) {
    case MCLK_PDM:
    case CLKOUT_PDM:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 1);
        break;

    case SCLK_SAI0:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI0);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI1:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI1);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI2:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI2);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI3:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI3);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI4:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI4);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI5:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI5);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI6:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI6);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI7:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI7);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case MCLK_OUT_SAI0:
    case MCLK_OUT_SAI1:
    case MCLK_OUT_SAI2:
    case MCLK_OUT_SAI3:
    case MCLK_OUT_SAI4:
    case MCLK_OUT_SAI5:
    case MCLK_OUT_SAI6:
    case MCLK_OUT_SAI7:
    case MCLK_SPDIFTX:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 16, &pRate, 1);
        break;
    case MCLK_ASRC0:
    case MCLK_ASRC1:
    case MCLK_ASRC2:
    case MCLK_ASRC3:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 16, &pRate, 0);
        break;
    case LRCK_ASRC0_SRC:
    case LRCK_ASRC1_SRC:
    case LRCK_ASRC2_SRC:
    case LRCK_ASRC3_SRC:
    case LRCK_ASRC0_DST:
    case LRCK_ASRC1_DST:
    case LRCK_ASRC2_DST:
    case LRCK_ASRC3_DST:
    case LRCK_ASRC4_SRC:
    case LRCK_ASRC5_SRC:
    case LRCK_ASRC6_SRC:
    case LRCK_ASRC7_SRC:
    case LRCK_ASRC4_DST:
    case LRCK_ASRC5_DST:
    case LRCK_ASRC6_DST:
    case LRCK_ASRC7_DST:
        table[0] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC0);
        table[1] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC1);
        table[2] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC2);
        table[3] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC3);
        table[4] = HAL_CRU_ClkGetFreq(MCLK_SPDIFTX);
        table[5] = HAL_CRU_ClkGetFreq(MCLK_SPDIFRX);
        table[6] = HAL_CRU_ClkGetOtherFreq(CLKOUT_PDM);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, table, 15, &pRate, 0);
        break;
    case CLK_FLEXBUS_LS0:
    case CLK_FLEXBUS_LS1:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, flexTable, 12, &pRate, 0);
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
    s_gpllFreq = HAL_CRU_GetPllFreq(&GPLL);
    s_vpll0Freq = HAL_CRU_GetPllFreq(&VPLL0);
    s_vpll1Freq = HAL_CRU_GetPllFreq(&VPLL1);
    s_fracVoice0Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_VOICE0);
    s_fracVoice1Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_VOICE1);
    s_fracVoice2Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_VOICE2);
    s_fracCom0Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_COMMON0);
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

    if (!s_gpllFreq) {
        CRU_Init();
        s_intVoice0Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE0);
        s_intVoice1Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE1);
        s_intVoice2Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE2);
    }
    switch (clockName) {
    case CLK_INT_VOICE0:
    case CLK_INT_VOICE2:
        pRate = s_vpll0Freq;
        break;
    case CLK_INT_VOICE1:
        pRate = s_vpll1Freq;
        break;

    case MCLK_SPDIFRX:
    case CLK_ASRC_ROOT:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, s_gpllFreq, s_vpll0Freq, s_vpll1Freq);
        break;

    case TCLK_WDT1:
    case TCLK_WDT2:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, s_gpllFreq, PLL_INPUT_OSC_RATE);
        break;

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
    uint32_t pRate;

    if (!s_gpllFreq) {
        CRU_Init();
        s_intVoice0Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE0);
        s_intVoice1Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE1);
        s_intVoice2Freq = HAL_CRU_ClkGetFreq(CLK_INT_VOICE2);
    }

    switch (clockName) {
    case MCLK_SPDIFRX:
    case CLK_ASRC_ROOT:
        mux = HAL_CRU_RoundFreqGetMux3(rate, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, &pRate);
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
        mask = CRU_GLB_RST_CON2_CRU_WDT0_CON_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT0_CON_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT0_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT0_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT1:
        mask = CRU_GLB_RST_CON2_CRU_WDT1_EN_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT1_EN_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT1_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT1_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT2:
        mask = CRU_GLB_RST_CON2_CRU_WDT2_EN_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT2_EN_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT2_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT2_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT0:
        mask = CRU_GLB_RST_CON2_CRU_WDT0_CON_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT0_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT0_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT1:
        mask = CRU_GLB_RST_CON2_CRU_WDT1_EN_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT1_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT1_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT2:
        mask = CRU_GLB_RST_CON2_CRU_WDT2_EN_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT2_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT2_EN_SHIFT);
        break;

    default:

        return HAL_INVAL;
    }

    CRU->GLB_RST_CON1 = VAL_MASK_WE(mask_en, val_en);
    CRU->GLB_RST_CON2 = VAL_MASK_WE(mask, val);

    return HAL_OK;
}

#elif defined(RKMCU_RK2116) && defined(HAL_CRU_MODULE_ENABLED)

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
#define RK2116_PVTPLL(_rate, _ring, _length) \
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

static struct PVTPLL_CONFIG s_pvtDspTable[] = {
    /* rate_hz, ring_sel, length */
    RK2116_PVTPLL(600000000, 1, 29),
    RK2116_PVTPLL(700000000, 1, 28),
    RK2116_PVTPLL(800000000, 1, 28),
    { /* sentinel */ },
};

static struct PLL_CONFIG PLL_TABLE_24M[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1350000000, 4, 225, 1, 1, 1, 0),
    RK_PLL_RATE(1179648000, 1, 49, 1, 1, 0, 2550137),
    RK_PLL_RATE(1000000000, 3, 125, 1, 1, 1, 0),
    RK_PLL_RATE(993484800, 1, 41, 1, 1, 0, 6630355),
    RK_PLL_RATE(983040000, 1, 40, 1, 1, 0, 16106127),
    RK_PLL_RATE(903168000, 1, 75, 2, 1, 0, 4429185),
    RK_PLL_RATE(800000000, 3, 200, 2, 1, 1, 0),
    { 0 /* sentinel */ },
};

static struct PLL_CONFIG PLL_TABLE_24P576M[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1350000000, 1, 54, 1, 1, 0, 15630336),
    RK_PLL_RATE(1179648000, 1, 48, 1, 1, 1, 0),
    RK_PLL_RATE(1000000000, 1, 40, 1, 1, 0, 11578026),
    RK_PLL_RATE(993484800, 1, 40, 1, 1, 0, 7130316),
    RK_PLL_RATE(983040000, 1, 40, 1, 1, 1, 0),
    RK_PLL_RATE(903168000, 2, 147, 2, 1, 1, 0),
    RK_PLL_RATE(800000000, 1, 65, 2, 1, 0, 1747626),
    { 0 /* sentinel */ },
};

static struct PLL_CONFIG PLL_TABLE_12P288M[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1179648000, 1, 96, 1, 1, 1, 0),
    RK_PLL_RATE(993484800, 1, 80, 1, 1, 0, 14260532),
    RK_PLL_RATE(983040000, 1, 80, 1, 1, 1, 0),
    RK_PLL_RATE(903168000, 1, 147, 2, 1, 1, 0),
    { 0 /* sentinel */ },
};

static struct PLL_CONFIG PLL_TABLE_25M[] = {
    /* _mhz, _refDiv, _fbDiv, _postdDv1, _postDiv2, _dsmpd, _frac */
    RK_PLL_RATE(1179648000, 1, 47, 1, 1, 0, 3119219),
    RK_PLL_RATE(993484800, 1, 79, 2, 1, 0, 8032662),
    RK_PLL_RATE(983040000, 1, 78, 2, 1, 0, 10791105),
    RK_PLL_RATE(903168000, 1, 72, 2, 1, 0, 4252017),
    { 0 /* sentinel */ },
};

static uint32_t s_dspPvtFreq;
static uint32_t s_gpllFreq;
static uint32_t s_vpll0Freq;
static uint32_t s_vpll1Freq;
static uint32_t s_clkRcFreq = 4000000;
static uint32_t s_fracUart0Freq;
static uint32_t s_fracUart1Freq;
static uint32_t s_fracVoice0Freq;
static uint32_t s_fracVoice1Freq;
static uint32_t s_fracVoice2Freq;
static uint32_t s_fracCom0Freq;
static uint32_t s_intVoice0Freq;
static uint32_t s_intVoice1Freq;
static uint32_t s_intVoice2Freq;
static uint32_t s_sai0MclkIoIn;
static uint32_t s_sai1MclkIoIn;
static uint32_t s_sai2MclkIoIn;
static uint32_t s_sai3MclkIoIn;
static uint32_t s_sai4MclkIoIn;
static uint32_t s_sai5MclkIoIn;
static uint32_t s_sai6MclkIoIn;
static uint32_t s_sai7MclkIoIn;

static struct PLL_SETUP GPLL = {
    .conOffset0 = &(PMU_CRU->GPLL_CON[0]),
    .conOffset1 = &(PMU_CRU->GPLL_CON[1]),
    .conOffset2 = &(PMU_CRU->GPLL_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 0,
    .lockShift = 10,
    .modeMask = 0x3 << 0,
    .rateTable = PLL_TABLE_24M,
};

static struct PLL_SETUP VPLL0 = {
    .conOffset0 = &(PMU_CRU->VPLL0_CON[0]),
    .conOffset1 = &(PMU_CRU->VPLL0_CON[1]),
    .conOffset2 = &(PMU_CRU->VPLL0_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 2,
    .lockShift = 10,
    .modeMask = 0x3 << 2,
    .rateTable = PLL_TABLE_24M,
};

static struct PLL_SETUP VPLL1 = {
    .conOffset0 = &(PMU_CRU->VPLL1_CON[0]),
    .conOffset1 = &(PMU_CRU->VPLL1_CON[1]),
    .conOffset2 = &(PMU_CRU->VPLL1_CON[2]),
    .modeOffset = &(CRU->MODE_CON[0]),
    .modeShift = 4,
    .lockShift = 10,
    .modeMask = 0x3 << 4,
    .rateTable = PLL_TABLE_24M,
};
/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/
/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup CRU_Exported_Functions_Group5 Other Functions
 *  @{
 */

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
    uint32_t n, m, pRate, n_h, m_h;

    switch (clockName) {
    case CLK_FRAC_UART0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_UART0);
        divFrac = CLK_GET_DIV(CLK_FRAC_UART0);
        break;
    case CLK_FRAC_UART1:
        muxSrc = CLK_GET_MUX(CLK_FRAC_UART1);
        divFrac = CLK_GET_DIV(CLK_FRAC_UART1);
        break;
    case CLK_FRAC_VOICE0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE0);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE0);
        break;
    case CLK_FRAC_VOICE1:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE1);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE1);
        break;
    case CLK_FRAC_VOICE2:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE2);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE2);
        break;
    case CLK_FRAC_COMMON0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_COMMON0);
        divFrac = CLK_GET_DIV(CLK_FRAC_COMMON0);
        break;
    case CLK_32K_FRAC:
        divFrac = CLK_GET_DIV(CLK_32K_FRAC);
        pRate = PLL_INPUT_OSC_RATE;
        break;
    default:

        return HAL_INVAL;
    }

    switch (clockName) {
    case CLK_FRAC_UART0:
    case CLK_FRAC_UART1:
    case CLK_FRAC_COMMON0:
        pRate = HAL_CRU_MuxGetFreq4(muxSrc, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        HAL_CRU_ClkGetFracDiv(divFrac, &n, &m);
        freq = pRate / m * n;

        return freq;
    case CLK_FRAC_VOICE0:
    case CLK_FRAC_VOICE1:
    case CLK_FRAC_VOICE2:
        pRate = HAL_CRU_MuxGetFreq4(muxSrc, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        HAL_CRU_ClkGetFracDiv(divFrac, &n, &m);
        n_h = (CRU->CLKSEL_CON[CLK_DIV_GET_REG_OFFSET(divFrac) + 1] & 0xff00) >> 8;
        m_h = (CRU->CLKSEL_CON[CLK_DIV_GET_REG_OFFSET(divFrac) + 1] & 0xff);
        n = (n_h << 16) | n;
        m = (m_h << 16) | m;
        freq = pRate / m * n;

        return freq;
    case CLK_32K_FRAC:
        pRate = PLL_INPUT_OSC_RATE;
        n = (PMU_CRU->CLKSEL_CON[2] & 0xffff0000) >> 16;
        m = (PMU_CRU->CLKSEL_CON[2] & 0xffff);
        freq = pRate / m * n;

        return freq;
    default:

        return HAL_INVAL;
    }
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
    case CLK_FRAC_UART0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_UART0);
        divFrac = CLK_GET_DIV(CLK_FRAC_UART0);
        break;
    case CLK_FRAC_UART1:
        muxSrc = CLK_GET_MUX(CLK_FRAC_UART1);
        divFrac = CLK_GET_DIV(CLK_FRAC_UART1);
        break;
    case CLK_FRAC_VOICE0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE0);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE0);
        break;
    case CLK_FRAC_VOICE1:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE1);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE1);
        break;
    case CLK_FRAC_VOICE2:
        muxSrc = CLK_GET_MUX(CLK_FRAC_VOICE2);
        divFrac = CLK_GET_DIV(CLK_FRAC_VOICE2);
        break;
    case CLK_FRAC_COMMON0:
        muxSrc = CLK_GET_MUX(CLK_FRAC_COMMON0);
        divFrac = CLK_GET_DIV(CLK_FRAC_COMMON0);
        break;
    case CLK_32K_FRAC:
        muxSrc = CLK_GET_MUX(CLK_32K);
        divFrac = CLK_GET_DIV(CLK_32K_FRAC);
        pRate = PLL_INPUT_OSC_RATE;
        break;
    default:

        return HAL_INVAL;
    }

    switch (clockName) {
    case CLK_FRAC_UART0:
    case CLK_FRAC_UART1:
    case CLK_FRAC_COMMON0:
        if ((!(PLL_INPUT_OSC_RATE % rate))) {
            pRate = PLL_INPUT_OSC_RATE;
            mux = 3;
        } else if (!(s_vpll0Freq % rate)) {
            pRate = s_vpll0Freq;
            mux = 1;
        } else if (!(s_vpll1Freq % rate)) {
            pRate = s_vpll1Freq;
            mux = 2;
        } else {
            pRate = s_gpllFreq;
            mux = 0;
        }
        HAL_CRU_FracdivGetConfig(rate, pRate, &n, &m);
        HAL_CRU_ClkSetMux(muxSrc, mux);
        HAL_CRU_ClkSetFracDiv(divFrac, n, m);

        return HAL_OK;
    case CLK_FRAC_VOICE0:
    case CLK_FRAC_VOICE1:
    case CLK_FRAC_VOICE2:
        if ((!(PLL_INPUT_OSC_RATE % rate))) {
            pRate = PLL_INPUT_OSC_RATE;
            mux = 3;
        } else if (!(s_vpll0Freq % rate)) {
            pRate = s_vpll0Freq;
            mux = 1;
        } else if (!(s_vpll1Freq % rate)) {
            pRate = s_vpll1Freq;
            mux = 2;
        } else {
            pRate = s_gpllFreq;
            mux = 0;
        }
        HAL_CRU_FracdivGetConfigV2(rate, pRate, &n, &m);
        HAL_CRU_ClkSetMux(muxSrc, mux);
        CRU->CLKSEL_CON[CLK_DIV_GET_REG_OFFSET(divFrac) + 1] = (((n & 0xff0000) >> 16) << 8) | ((m & 0xff0000) >> 16);
        HAL_CRU_ClkSetFracDiv(divFrac, n & 0xffff, m & 0xffff);

        return HAL_OK;
    case CLK_32K_FRAC:
        HAL_CRU_FracdivGetConfig(rate, PLL_INPUT_OSC_RATE, &n, &m);
        PMU_CRU->CLKSEL_CON[2] = (n << 16) | m;
        HAL_CRU_ClkSetMux(muxSrc, 2);

        return HAL_OK;
    default:

        return HAL_INVAL;
    }
}

static struct PVTPLL_CONFIG *HAL_CRU_PVTGetSettings(uint32_t rate)
{
    uint32_t rateCount = HAL_ARRAY_SIZE(s_pvtDspTable);
    uint32_t i = 0;

    for (i = 0; i < rateCount; i++) {
        if (rate == s_pvtDspTable[i].rate) {
            return &s_pvtDspTable[i];
        }
    }

    return NULL;
}

static uint32_t HAL_CRU_ClkGetDspFreq(void)
{
    if (s_dspPvtFreq &&
        (CRU->CLKSEL_CON[15] & CRU_CLKSEL_CON15_CLK_DSP_SRC_PVTMUX_SEL_MASK)) {
        return s_dspPvtFreq;
    }

    return HAL_CRU_ClkGetFreq(CLK_DSP_SRC);
}

static HAL_Status HAL_CRU_ClkSetDspFreq(uint32_t rate)
{
    const struct PVTPLL_CONFIG *pConfig = NULL;
    HAL_Status error = HAL_OK;

    pConfig = HAL_CRU_PVTGetSettings(rate);
    if (!pConfig) {
        error = HAL_CRU_ClkSetFreq(CLK_DSP_SRC, rate);
        if (error == HAL_OK) {
            CRU->CLKSEL_CON[15] = VAL_MASK_WE(CRU_CLKSEL_CON15_CLK_DSP_SRC_PVTMUX_SEL_MASK, 0);
        }

        return error;
    }

    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_OSC_RING_SEL_MASK,
                                         pConfig->ring << DSP_GRF_PVTPLL_CON0_L_OSC_RING_SEL_SHIFT);
    DSP_GRF->PVTPLL_CON0_H = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_H_RING_LENGTH_SEL_MASK,
                                         pConfig->length << DSP_GRF_PVTPLL_CON0_H_RING_LENGTH_SEL_SHIFT);
    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_OSC_EN_MASK,
                                         0x1U << DSP_GRF_PVTPLL_CON0_L_OSC_EN_SHIFT);
    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_START_MASK,
                                         0x1U << DSP_GRF_PVTPLL_CON0_L_START_SHIFT);
    CRU->CLKSEL_CON[15] = VAL_MASK_WE(CRU_CLKSEL_CON15_CLK_DSP_PVTPLL_SRC_SEL_MASK,
                                      0x1U << CRU_CLKSEL_CON15_CLK_DSP_PVTPLL_SRC_SEL_SHIFT);
    CRU->CLKSEL_CON[15] = VAL_MASK_WE(CRU_CLKSEL_CON15_CLK_DSP_SRC_PVTMUX_SEL_MASK,
                                      0x1U << CRU_CLKSEL_CON15_CLK_DSP_SRC_PVTMUX_SEL_SHIFT);

    s_dspPvtFreq = rate;

    return HAL_OK;
}

static uint32_t HAL_CRU_ClkGetOtherFreq(eCLOCK_Name clockName)
{
    uint32_t clkMux = CLK_GET_MUX(clockName);
    uint32_t clkDiv = CLK_GET_DIV(clockName);
    uint32_t pRate = s_gpllFreq, freq;
    uint32_t table[16];
    uint32_t uartTable[6] = { PLL_INPUT_OSC_RATE, s_gpllFreq, PLL_INPUT_OSC_RATE, s_fracUart0Freq, s_fracUart1Freq, s_fracCom0Freq };
    uint32_t voiceTable0[17] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                                 s_fracCom0Freq, s_sai0MclkIoIn, s_sai1MclkIoIn, s_sai2MclkIoIn, s_sai3MclkIoIn, s_sai4MclkIoIn, s_sai5MclkIoIn, s_sai6MclkIoIn, s_sai7MclkIoIn };
    uint32_t flexTable[12] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                               s_fracCom0Freq, s_fracUart0Freq, s_fracUart1Freq, 200000000, 150000000 };

    switch (clockName) {
    case CLK_FRAC_UART0:
    case CLK_FRAC_UART1:
    case CLK_FRAC_VOICE0:
    case CLK_FRAC_VOICE1:
    case CLK_FRAC_VOICE2:
    case CLK_FRAC_COMMON0:
    case CLK_32K_FRAC:
        return HAL_CRU_ClkFracGetFreq(clockName);
    case CLK_UART0:
    case CLK_UART1:
    case CLK_UART2:
    case CLK_UART3:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, uartTable, 8);
        break;
    case MCLK_PDM:
    case CLKOUT_PDM:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;

    case SCLK_SAI0:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI0);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI1:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI1);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI2:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI2);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI3:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI3);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI4:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI4);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI5:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI5);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI6:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI6);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case SCLK_SAI7:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI7);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 17);
        break;
    case MCLK_OUT_SAI0:
    case MCLK_OUT_SAI1:
    case MCLK_OUT_SAI2:
    case MCLK_OUT_SAI3:
    case MCLK_OUT_SAI4:
    case MCLK_OUT_SAI5:
    case MCLK_OUT_SAI6:
    case MCLK_OUT_SAI7:
    case MCLK_SPDIFTX:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 16);
        break;
    case MCLK_ASRC0:
    case MCLK_ASRC1:
    case MCLK_ASRC2:
    case MCLK_ASRC3:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, voiceTable0, 16);
        break;
    case LRCK_ASRC0_SRC:
    case LRCK_ASRC1_SRC:
    case LRCK_ASRC2_SRC:
    case LRCK_ASRC3_SRC:
    case LRCK_ASRC0_DST:
    case LRCK_ASRC1_DST:
    case LRCK_ASRC2_DST:
    case LRCK_ASRC3_DST:
    case LRCK_ASRC4_SRC:
    case LRCK_ASRC5_SRC:
    case LRCK_ASRC6_SRC:
    case LRCK_ASRC7_SRC:
    case LRCK_ASRC4_DST:
    case LRCK_ASRC5_DST:
    case LRCK_ASRC6_DST:
    case LRCK_ASRC7_DST:
        table[0] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC0);
        table[1] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC1);
        table[2] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC2);
        table[3] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC3);
        table[4] = HAL_CRU_ClkGetFreq(MCLK_SPDIFTX);
        table[5] = HAL_CRU_ClkGetFreq(MCLK_SPDIFRX);
        table[6] = HAL_CRU_ClkGetOtherFreq(CLKOUT_PDM);
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, table, 15);
        break;
    case CLK_FLEXBUS_LS0:
    case CLK_FLEXBUS_LS1:
        pRate = HAL_CRU_MuxGetFreqArray(clkMux, flexTable, 12);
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
    uint32_t table[16];
    uint32_t uartTable[6] = { PLL_INPUT_OSC_RATE, s_gpllFreq, PLL_INPUT_OSC_RATE, s_fracUart0Freq, s_fracUart1Freq, s_fracCom0Freq };
    uint32_t voiceTable0[17] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                                 s_fracCom0Freq, s_sai0MclkIoIn, s_sai1MclkIoIn, s_sai2MclkIoIn, s_sai3MclkIoIn, s_sai4MclkIoIn, s_sai5MclkIoIn, s_sai6MclkIoIn, s_sai7MclkIoIn };
    uint32_t flexTable[12] = { PLL_INPUT_OSC_RATE, s_intVoice0Freq, s_intVoice1Freq, s_intVoice2Freq, s_fracVoice0Freq, s_fracVoice1Freq, s_fracVoice2Freq,
                               s_fracCom0Freq, s_fracUart0Freq, s_fracUart1Freq, 200000000, 150000000 };

    switch (clockName) {
    case CLK_FRAC_UART0:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracUart0Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_FRAC_UART1:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracUart1Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_FRAC_VOICE0:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracVoice0Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_FRAC_VOICE1:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracVoice1Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_FRAC_VOICE2:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracVoice2Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;

    case CLK_FRAC_COMMON0:
        HAL_CRU_ClkFracSetFreq(clockName, rate);
        s_fracCom0Freq = HAL_CRU_ClkFracGetFreq(clockName);

        return HAL_OK;
    case CLK_32K_FRAC:
        return HAL_CRU_ClkFracSetFreq(clockName, rate);

    case CLK_UART0:
    case CLK_UART1:
    case CLK_UART2:
    case CLK_UART3:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, uartTable, 6, &pRate, 1);
        break;
    case MCLK_PDM:
    case CLKOUT_PDM:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 1);
        break;

    case SCLK_SAI0:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI0);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI1:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI1);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI2:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI2);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI3:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI3);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI4:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI4);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI5:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI5);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI6:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI6);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case SCLK_SAI7:
        voiceTable0[16] = HAL_CRU_ClkGetOtherFreq(MCLK_OUT_SAI7);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 17, &pRate, 0);
        break;
    case MCLK_OUT_SAI0:
    case MCLK_OUT_SAI1:
    case MCLK_OUT_SAI2:
    case MCLK_OUT_SAI3:
    case MCLK_OUT_SAI4:
    case MCLK_OUT_SAI5:
    case MCLK_OUT_SAI6:
    case MCLK_OUT_SAI7:
    case MCLK_SPDIFTX:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 16, &pRate, 1);
        break;
    case MCLK_ASRC0:
    case MCLK_ASRC1:
    case MCLK_ASRC2:
    case MCLK_ASRC3:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, voiceTable0, 16, &pRate, 0);
        break;
    case LRCK_ASRC0_SRC:
    case LRCK_ASRC1_SRC:
    case LRCK_ASRC2_SRC:
    case LRCK_ASRC3_SRC:
    case LRCK_ASRC0_DST:
    case LRCK_ASRC1_DST:
    case LRCK_ASRC2_DST:
    case LRCK_ASRC3_DST:
    case LRCK_ASRC4_SRC:
    case LRCK_ASRC5_SRC:
    case LRCK_ASRC6_SRC:
    case LRCK_ASRC7_SRC:
    case LRCK_ASRC4_DST:
    case LRCK_ASRC5_DST:
    case LRCK_ASRC6_DST:
    case LRCK_ASRC7_DST:
        table[0] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC0);
        table[1] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC1);
        table[2] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC2);
        table[3] = HAL_CRU_ClkGetOtherFreq(MCLK_ASRC3);
        table[4] = HAL_CRU_ClkGetFreq(MCLK_SPDIFTX);
        table[5] = HAL_CRU_ClkGetFreq(MCLK_SPDIFRX);
        table[6] = HAL_CRU_ClkGetOtherFreq(CLKOUT_PDM);
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, table, 15, &pRate, 0);
        break;
    case CLK_FLEXBUS_LS0:
    case CLK_FLEXBUS_LS1:
        mux = HAL_CRU_RoundFreqGetMuxArray(rate, flexTable, 12, &pRate, 0);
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
    s_gpllFreq = HAL_CRU_GetPllFreq(&GPLL);
    s_vpll0Freq = HAL_CRU_GetPllFreq(&VPLL0);
    s_vpll1Freq = HAL_CRU_GetPllFreq(&VPLL1);
    s_fracUart0Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_UART0);
    s_fracUart1Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_UART1);
    s_fracVoice0Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_VOICE0);
    s_fracVoice1Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_VOICE1);
    s_fracCom0Freq = HAL_CRU_ClkGetOtherFreq(CLK_FRAC_COMMON0);

    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_OSC_RING_SEL_MASK,
                                         0x1U << DSP_GRF_PVTPLL_CON0_L_OSC_RING_SEL_SHIFT);
    DSP_GRF->PVTPLL_CON0_H = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_H_RING_LENGTH_SEL_MASK,
                                         0x20U << DSP_GRF_PVTPLL_CON0_H_RING_LENGTH_SEL_SHIFT);
    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_OSC_EN_MASK,
                                         0x1U << DSP_GRF_PVTPLL_CON0_L_OSC_EN_SHIFT);
    DSP_GRF->PVTPLL_CON0_L = VAL_MASK_WE(DSP_GRF_PVTPLL_CON0_L_START_MASK,
                                         0x1U << DSP_GRF_PVTPLL_CON0_L_START_SHIFT);
    CRU->CLKSEL_CON[15] = VAL_MASK_WE(CRU_CLKSEL_CON15_CLK_DSP_PVTPLL_SRC_SEL_MASK,
                                      0x1U << CRU_CLKSEL_CON15_CLK_DSP_PVTPLL_SRC_SEL_SHIFT);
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

    if (PLL_INPUT_OSC_RATE == 24576000) {
        GPLL.rateTable = PLL_TABLE_24P576M;
        VPLL0.rateTable = PLL_TABLE_24P576M;
        VPLL1.rateTable = PLL_TABLE_24P576M;
    }
    if (!s_gpllFreq) {
        CRU_Init();
    }
    switch (clockName) {
    case PLL_GPLL:
        freq = HAL_CRU_GetPllFreq(&GPLL);
        s_gpllFreq = freq;

        return freq;
    case PLL_VPLL0:
        freq = HAL_CRU_GetPllFreq(&VPLL0);
        s_vpll0Freq = freq;

        return freq;
    case PLL_VPLL1:
        freq = HAL_CRU_GetPllFreq(&VPLL1);
        s_vpll1Freq = freq;

        return freq;
    case CLK_MAC_ROOT:
    case CLK_MAC_OUT:
        pRate = s_gpllFreq;
        break;
    case CLK_INT_VOICE0:
    case CLK_INT_VOICE2:
        pRate = s_vpll0Freq;
        break;
    case CLK_INT_VOICE1:
        pRate = s_vpll1Freq;
        break;

    case CLK_INT_COM_50M:
    case CLK_INT_COM_100M:
    case CLK_INT_COM_150M:
    case CLK_INT_COM_200M:
    case CLK_FLEXBUS_TX:
    case DCLK_VOP:
    case ACLK_PERIA:
    case ACLK_PERIB:
    case SCLK_SFC:
    case CLK_CAN:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        break;

    case CLK_TSADC:
    case CLK_TSADC_TSEN:
    case SSTCLK_N320:
        pRate = PLL_INPUT_OSC_RATE;
        break;

    case TCLK_WDT0:
    case TCLK_WDT1:
    case TCLK_WDT2:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, s_gpllFreq, PLL_INPUT_OSC_RATE);
        break;

    case CLK_DSP:
        return HAL_CRU_ClkGetDspFreq();

    case CLK_DSP_SRC:
    case ACLK_BUS:
    case MCLK_SPDIFRX:
    case CLK_ASRC_ROOT:
    case CLK_MAC_PTP_ROOT:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, s_gpllFreq, s_vpll0Freq, s_vpll1Freq);
        break;

    case HCLK_PERIA:
    case HCLK_PERIB:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_150M), PLL_INPUT_OSC_RATE);
        break;

    case PCLK_DSP:
    case HCLK_BUS:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_150M), HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE);
        break;

    case CLK_SPI1:
    case CLK_SPI2:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_200M), HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE);
        break;

    case CLK_PWM0:
    case CLK_PWM1:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), PLL_INPUT_OSC_RATE);
        break;

    case CLK_I2C1:
    case CLK_I2C2:
    case CLK_I2C3:
    case CLK_I2C4:
    case CLK_I2C5:
    case CLK_I2C6:
        pRate = HAL_CRU_MuxGetFreq2(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_200M), PLL_INPUT_OSC_RATE);
        break;

    case CCLK_SDMMC:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE);
        break;
    case CLK_REF_OUT:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, PLL_INPUT_OSC_RATE, s_gpllFreq, s_vpll0Freq, s_vpll1Freq);
        break;
    case DBCLK_GPIO0:
    case DBCLK_GPIO1:
    case DBCLK_GPIO2:
    case DBCLK_GPIO3:
    case DBCLK_GPIO4:
    case DBCLK_GPIO5:
    case CLK_SARADC:
        return HAL_CRU_MuxGetFreq3(clkMux, PLL_INPUT_OSC_RATE, s_clkRcFreq, 32768);

    case PCLK_PMU:
        pRate = HAL_CRU_MuxGetFreq3(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE);
        break;

    case CLK_RKTIMER0_CH0:
    case CLK_RKTIMER0_CH1:
    case CLK_RKTIMER0_CH2:
    case CLK_RKTIMER0_CH3:
    case CLK_RKTIMER1_CH0:
    case CLK_RKTIMER1_CH1:
    case CLK_RKTIMER1_CH2:
    case CLK_RKTIMER1_CH3:
        pRate = HAL_CRU_MuxGetFreq4(clkMux, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE, 32768);
        break;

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
    uint32_t pRate;

    if (PLL_INPUT_OSC_RATE == 24576000) {
        GPLL.rateTable = PLL_TABLE_24P576M;
        VPLL0.rateTable = PLL_TABLE_24P576M;
        VPLL1.rateTable = PLL_TABLE_24P576M;
    }

    if (!s_gpllFreq) {
        CRU_Init();
    }

    switch (clockName) {
    case PLL_GPLL:
        error = HAL_CRU_SetPllFreq(&GPLL, rate);
        s_gpllFreq = HAL_CRU_GetPllFreq(&GPLL);

        return error;
    case PLL_VPLL0:
        error = HAL_CRU_SetPllFreq(&VPLL0, rate);
        s_vpll0Freq = HAL_CRU_GetPllFreq(&VPLL0);

        return error;
    case PLL_VPLL1:
        error = HAL_CRU_SetPllFreq(&VPLL1, rate);
        s_vpll1Freq = HAL_CRU_GetPllFreq(&VPLL1);

        return error;
    case CLK_MAC_ROOT:
    case CLK_MAC_OUT:
        pRate = s_gpllFreq;
        break;
    case CLK_INT_VOICE0:
        pRate = s_vpll0Freq;
        div = HAL_DIV_ROUND_UP(pRate, rate);
        HAL_CRU_ClkSetDiv(clkDiv, div);
        s_intVoice0Freq = HAL_CRU_ClkGetFreq(clockName);

        return HAL_OK;
    case CLK_INT_VOICE2:
        pRate = s_vpll0Freq;
        div = HAL_DIV_ROUND_UP(pRate, rate);
        HAL_CRU_ClkSetDiv(clkDiv, div);
        s_intVoice2Freq = HAL_CRU_ClkGetFreq(clockName);

        return HAL_OK;
    case CLK_INT_VOICE1:
        pRate = s_vpll1Freq;
        div = HAL_DIV_ROUND_UP(pRate, rate);
        HAL_CRU_ClkSetDiv(clkDiv, div);
        s_intVoice1Freq = HAL_CRU_ClkGetFreq(clockName);

        return HAL_OK;
    case CLK_INT_COM_50M:
    case CLK_INT_COM_100M:
    case CLK_INT_COM_150M:
    case CLK_INT_COM_200M:
    case CLK_FLEXBUS_TX:
    case DCLK_VOP:
    case ACLK_PERIA:
    case ACLK_PERIB:
    case SCLK_SFC:
    case CLK_CAN:
        mux = HAL_CRU_RoundFreqGetMux4(rate, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_TSADC:
    case CLK_TSADC_TSEN:
    case SSTCLK_N320:
        pRate = PLL_INPUT_OSC_RATE;
        break;

    case TCLK_WDT0:
    case TCLK_WDT1:
    case TCLK_WDT2:
        mux = HAL_CRU_RoundFreqGetMux2(rate, s_gpllFreq, PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_DSP:
        return HAL_CRU_ClkSetDspFreq(rate);

    case CLK_DSP_SRC:
    case ACLK_BUS:
    case MCLK_SPDIFRX:
    case CLK_ASRC_ROOT:
    case CLK_MAC_PTP_ROOT:
        mux = HAL_CRU_RoundFreqGetMux3(rate, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, &pRate);
        break;
    case HCLK_PERIA:
    case HCLK_PERIB:
        mux = HAL_CRU_RoundFreqGetMux2(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_150M), PLL_INPUT_OSC_RATE, &pRate);
        break;
    case PCLK_DSP:
    case HCLK_BUS:
        mux = HAL_CRU_RoundFreqGetMux4(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_150M), HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_SPI1:
    case CLK_SPI2:
        mux = HAL_CRU_RoundFreqGetMux4(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_200M), HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_PWM0:
    case CLK_PWM1:
        mux = HAL_CRU_RoundFreqGetMux2(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_I2C1:
    case CLK_I2C2:
    case CLK_I2C3:
    case CLK_I2C4:
    case CLK_I2C5:
    case CLK_I2C6:
        mux = HAL_CRU_RoundFreqGetMux2(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_200M), PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CCLK_SDMMC:
        mux = HAL_CRU_RoundFreqGetMux4(rate, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, PLL_INPUT_OSC_RATE, &pRate);
        break;
    case CLK_REF_OUT:
        mux = HAL_CRU_RoundFreqGetMux4(rate, PLL_INPUT_OSC_RATE, s_gpllFreq, s_vpll0Freq, s_vpll1Freq, &pRate);
        break;
    case DBCLK_GPIO0:
    case DBCLK_GPIO1:
    case DBCLK_GPIO2:
    case DBCLK_GPIO3:
    case DBCLK_GPIO4:
    case DBCLK_GPIO5:
    case CLK_SARADC:
        mux = HAL_CRU_RoundFreqGetMux3(rate, PLL_INPUT_OSC_RATE, s_clkRcFreq, 32768, &pRate);
        break;

    case PCLK_PMU:
        mux = HAL_CRU_RoundFreqGetMux3(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE, &pRate);
        break;

    case CLK_RKTIMER0_CH0:
    case CLK_RKTIMER0_CH1:
    case CLK_RKTIMER0_CH2:
    case CLK_RKTIMER0_CH3:
    case CLK_RKTIMER1_CH0:
    case CLK_RKTIMER1_CH1:
    case CLK_RKTIMER1_CH2:
    case CLK_RKTIMER1_CH3:
        mux = HAL_CRU_RoundFreqGetMux4(rate, HAL_CRU_ClkGetFreq(CLK_INT_COM_100M), HAL_CRU_ClkGetFreq(CLK_INT_COM_50M), PLL_INPUT_OSC_RATE, 32768, &pRate);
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

/**
 * @brief vpll io in.
 * @param  clockName: CLOCK_Name id.
 * @param  ioRate: io input rate
 * @param  rate: pll output rate
 * @return HAL_Status.
 * @attention these APIs allow direct use in the HAL layer.
 */
HAL_Status HAL_CRU_PllIoIn(eCLOCK_Name clockName, uint32_t ioRate, uint32_t rate)
{
    HAL_Status error = HAL_OK;

    switch (ioRate) {
    case 12288000:
        if (clockName == PLL_VPLL0) {
            VPLL0.rateTable = PLL_TABLE_12P288M;
        } else if (clockName == PLL_VPLL1) {
            VPLL1.rateTable = PLL_TABLE_12P288M;
        }
        break;
    case 24576000:
        if (clockName == PLL_VPLL0) {
            VPLL0.rateTable = PLL_TABLE_24P576M;
        } else if (clockName == PLL_VPLL1) {
            VPLL1.rateTable = PLL_TABLE_24P576M;
        }
        break;
    case 25000000:
        if (clockName == PLL_VPLL0) {
            VPLL0.rateTable = PLL_TABLE_25M;
        } else if (clockName == PLL_VPLL1) {
            VPLL1.rateTable = PLL_TABLE_25M;
        }
        break;
    default:

        return HAL_INVAL;
    }

    switch (clockName) {
    case PLL_VPLL0:
        PMU_CRU->CLKSEL_CON[6] = VAL_MASK_WE(PMU_CRU_CLKSEL_CON06_CLK_V0PLL_REF_SEL_MASK, PMU_CRU_CLKSEL_CON06_CLK_V0PLL_REF_SEL_MASK);
        error = HAL_CRU_SetPllFreq(&VPLL0, rate);
        s_vpll0Freq = HAL_CRU_GetPllFreq(&VPLL0);

        return error;
    case PLL_VPLL1:
        PMU_CRU->CLKSEL_CON[6] = VAL_MASK_WE(PMU_CRU_CLKSEL_CON06_CLK_V1PLL_REF_SEL_MASK, PMU_CRU_CLKSEL_CON06_CLK_V1PLL_REF_SEL_MASK);
        error = HAL_CRU_SetPllFreq(&VPLL1, rate);
        s_vpll1Freq = HAL_CRU_GetPllFreq(&VPLL1);

        return error;
    default:

        return HAL_INVAL;
    }
}

HAL_Status HAL_CRU_PvtConfig(struct HAL_PVT_CFG *pvtCfg)
{
    struct PVTPLL_CONFIG *pConfig = NULL;
    uint32_t rateCount = 0, i = 0;

    if (!pvtCfg) {
        return HAL_OK;
    }

    if (pvtCfg->clk == CLK_DSP) {
        rateCount = HAL_ARRAY_SIZE(s_pvtDspTable);
        for (i = 0; i < rateCount; i++) {
            pConfig = &s_pvtDspTable[i];
            if (pConfig->rate == pvtCfg->rate) {
                pConfig->length = pvtCfg->length;
            }
        }

        if (s_dspPvtFreq && (s_dspPvtFreq == pvtCfg->rate) &&
            (CRU->CLKSEL_CON[15] & CRU_CLKSEL_CON15_CLK_DSP_SRC_PVTMUX_SEL_MASK)) {
            HAL_CRU_ClkSetDspFreq(s_dspPvtFreq);
        }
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
        mask = CRU_GLB_RST_CON2_CRU_WDT0_CON_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT0_CON_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT0_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT0_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT1:
        mask = CRU_GLB_RST_CON2_CRU_WDT1_EN_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT1_EN_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT1_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT1_EN_SHIFT);
        break;
    case GLB_RST_FST_WDT2:
        mask = CRU_GLB_RST_CON2_CRU_WDT2_EN_MASK;
        val = (1 << CRU_GLB_RST_CON2_CRU_WDT2_EN_SHIFT);
        mask_en = CRU_GLB_RST_CON1_CRU_WDT2_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT2_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT0:
        mask = CRU_GLB_RST_CON2_CRU_WDT0_CON_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT0_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT0_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT1:
        mask = CRU_GLB_RST_CON2_CRU_WDT1_EN_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT1_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT1_EN_SHIFT);
        break;
    case GLB_RST_SND_WDT2:
        mask = CRU_GLB_RST_CON2_CRU_WDT2_EN_MASK;
        mask_en = CRU_GLB_RST_CON1_CRU_WDT2_EN_MASK;
        val_en = (1 << CRU_GLB_RST_CON1_CRU_WDT2_EN_SHIFT);
        break;

    default:

        return HAL_INVAL;
    }

    CRU->GLB_RST_CON1 = VAL_MASK_WE(mask_en, val_en);
    CRU->GLB_RST_CON2 = VAL_MASK_WE(mask, val);

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* RKMCU_RK2116 && HAL_CRU_MODULE_ENABLED */
