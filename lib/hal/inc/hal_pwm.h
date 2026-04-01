/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_PWM_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
  * @{
  */

/** @addtogroup PWM
  * @{
  */

#ifndef __HAL_PWM_H
#define __HAL_PWM_H

#include "hal_def.h"

/***************************** MACRO Definition ******************************/
/** @defgroup PWM_Exported_Definition_Group1 Basic Definition
 *  @{
 */

#define PWM_MAIN_VERSION_SHIFT 24
#define PWM_MAIN_VERSION_MASK  0xff
#define PWM_MAIN_VERSION(v)    ((v >> PWM_MAIN_VERSION_SHIFT) & PWM_MAIN_VERSION_MASK)

#define PWM_MINOR_VERSION_SHIFT 16
#define PWM_MINOR_VERSION_MASK  0xff
#define PWM_MINOR_VERSION(v)    ((v >> PWM_MINOR_VERSION_SHIFT) & PWM_MINOR_VERSION_MASK)

#ifndef PWM_VERSION_ID
#define PWM_VERSION_ID (0x01000000)
#endif

#if (PWM_MAIN_VERSION(PWM_VERSION_ID) >= 4)
#define PWM_PWRMATCH_MAX_COUNT (16)
#define PWM_CHANNEL_MAX        (8)
#if (PWM_MINOR_VERSION(PWM_VERSION_ID) < 1)
#define PWM_CHANNEL_OFFSET (0x1000)
#else
#define PWM_CHANNEL_OFFSET (0x10000)
#endif
#define PWM_WAVE_TABEL_MAX (0x300)
#else
#define HAL_PWM_NUM_CHANNELS   (HAL_ARRAY_SIZE(((struct PWM_REG *)0)->CHANNELS))
#define PWM_PWRMATCH_MAX_COUNT (10)
#define PWM_CHANNEL_MAX        (1)
#endif

/***************************** Structure Definition **************************/

struct PWM_HANDLE;

/**
  * @brief  PWM operation mode definition
  */
typedef enum {
    HAL_PWM_ONE_SHOT = 0, /**< one-shot mode generates configured periods */
    HAL_PWM_CONTINUOUS,   /**< continuous mode generates periods in series */
    HAL_PWM_CAPTURE,      /**< capture mode supports to measure input waveform */
} ePWM_Mode;

/**
  * @brief  PWM capture interrupt mode definition
  */
typedef enum {
    HAL_PWM_CAP_LPR_INT = 1, /**< enable LPR interrupt in capture mode */
    HAL_PWM_CAP_HPR_INT,     /**< enable HPR interrupt in capture mode */
} ePWM_captureIntMode;

/**
  * @brief  PWM aligned mode definition
  */
typedef enum {
    HAL_PWM_LEFT_ALIGNED = 1, /**< set waveform to left-aligned mode */
    HAL_PWM_CENTER_ALIGNED,   /**< set waveform to center-aligned mode */
    HAL_PWM_UNALIGNED,        /**< set waveform to unaligned mode */
} ePWM_alignedMode;

/**
  * @brief PWM wave table element width
  */
typedef enum {
    HAL_PWM_WAVE_TABLE_8BITS_WIDTH,  /**< each element in table is 8bits */
    HAL_PWM_WAVE_TABLE_16BITS_WIDTH, /**< each element in table is 16bits */
} ePWM_waveTableWidthMode;

/**
 * @brief PWM wave generator update mode
 */
typedef enum {
    /**
      * The wave table address will wrap back to minimum address when increase to
      * maximum and then increase again.
      */
    HAL_PWM_WAVE_INCREASING,
    /**
      * The wave table address will change to decreasing when increasing to the maximum
      * address. it will return to increasing when decrease to the minimum value.
      */
    HAL_PWM_WAVE_INCREASING_THEN_DECREASING,
} ePWM_waveUpdateMode;

/**
  * @brief PWM biphasic counter mode
  */
typedef enum {
    PWM_BIPHASIC_COUNTER_SINGLE_PHASE_INCREASE,             /**< single phase increase mode with A-phase */
    PWM_BIPHASIC_COUNTER_SINGLE_PHASE_INCREASE_OR_DECREASE, /**< single phase increase/decrease mode with A-phase */
    PWM_BIPHASIC_COUNTER_DUAL_PHASE,                        /**< dual phase with A/B-phase mode */
    PWM_BIPHASIC_COUNTER_DUAL_PHASE_TWICE,                  /**< dual phase with A/B-phase 2 times frequency mode */
    PWM_BIPHASIC_COUNTER_DUAL_PHASE_FOUR_TIMES,             /**< dual phase with A/B-phase 4 times frequency mode */
} ePWM_biphasicCouterMode;

/**
  * @brief PWM counter mode
  */
typedef enum {
    HAL_PWM_COUNTER_CONTINOUS,    /**< get counter result while the input wave is running */
    HAL_PWM_COUNTER_DISCONTINOUS, /**< get raw counter result after the input wave stops */
} ePWM_CouterMode;

/**
  * @brief PWM Ledc work mode
  */
typedef enum {
    HAL_PWM_LEDC_UNKNOW_MODE,
    /*
     * Oneshot mode: configure the number of bits per frame, the number of
     * frames, and the amount of data transferred by DMA (in words). An
     * interrupt will be triggered after the transfer is complete, and the
     * enable will be cleared.
     */
    HAL_PWM_LEDC_DMA_ONE_SHOT_MODE,
    /*
     * Continuous mode: only need to configure the number of bits per frame.
     * Ledc will keep sending data. There are two stop modes: one is to wait
     * for the current frame to finish after disabling, the other is to stop
     * immediately after disabling.
     */
    HAL_PWM_LEDC_DMA_CONTINOUS_MODE,
} ePWM_LedcMode;

/**
  * @brief PWM frequency meter input source selection
  */
typedef enum {
    HAL_PWM_FREQ_METER_INPUT_FROM_IO, /**< select PWM IO external input */
    HAL_PWM_FREQ_METER_INPUT_FROM_RC, /**< select RC internal clock */
} ePWM_freqMeterInputSel;

/**
  * @brief PWM clock source selection
  */
typedef enum {
    HAL_PWM_SELECT_CLK_PWM,     /**< select clk_pwm as clock source */
    HAL_PWM_SELECT_CLK_PWM_OSC, /**< select clk_pwm_osc as clock source */
    HAL_PWM_SELECT_CLK_PWM_RC,  /**< select clk_pwm_rc as clock source */
} ePWM_clkSrcSel;

/**
  * @brief PWM pwrkey polarity mode
  */
typedef enum {
    HAL_PWM_PWRKEY_POLARITY_POSITIVE,     /**< set pwrkey polarity positive */
    HAL_PWM_PWRKEY_POLARITY_NEGATIVE,     /**< set pwrkey polarity negative */
} ePWM_pwrKeyPolarity;

/**
  * @brief PWM pwrkey capture ctrl mode
  */
typedef enum {
    HAL_PWM_PWRKEY_CAPTURE_INTERRUPT_MODE,     /**< capture the value after interrupt */
    HAL_PWM_PWRKEY_CAPTURE_DIRECTLY_MODE,      /**< capture the value directly */
} ePWM_pwrKeyCaptureCtrlMode;

/**
  * @brief PWM pwrkey int ctrl mode
  */
typedef enum {
    HAL_PWM_PWRKEY_INT_WITH_PWRKEY_MATCH_MODE,     /**< Assert interrupt after key capture with power key match */
    HAL_PWM_PWRKEY_INT_WITHOUT_PWRKEY_MATCH_MODE,  /**< Assert interrupt after key capture without power key match */
} ePWM_pwrKeyIntCtrlMode;

/**
  * @brief PWM Ledc timing config
  *
  * Typical timing diagram:
  *
  *   code 0:
  *   ┌─────────────┐
  *   │  <--T0H-->  │     <--T0L-->     │
  *                 └───────────────────┘
  *
  *   code 1:
  *   ┌───────────────────┐
  *   │     <--T1H-->     │  <--T1L-->  │
  *                       └─────────────┘
  *
  *   reset code:
  *
  *   │       <------Treset------>      │
  *   └─────────────────────────────────┘
  */
struct PWM_LEDC_TIMING_CONFIG {
    uint16_t t0hNs;
    uint16_t t0lNs;
    uint16_t t1hNs;
    uint16_t t1lNs;
    uint32_t resetNs;
};

/**
  * @brief PWM Ledc polarity config
  * @param  idlePol: output polarity of idle
  * @param  thPol: output polarity of TX high
  * @param  tlPol: output polarity of TX low
  * @param  resetPol: output polarity of reset code
  */
struct PWM_LEDC_POL_CONFIG {
    bool idlePol;
    bool thPol;
    bool tlPol;
    bool resetPol;
};

/**
  * @brief PWM Ledc config
  * @param  bitNum: bit num in one frame
  * @param  frameNum: transmitted frame num, use in one shot mode
  * @param  workMode: Ledc working mode
  * @param  timing: timing config of output waveform
  * @param  pol: polarity config of output waveform
  */
struct HAL_PWM_LEDC_CONFIG {
    uint16_t bitNum;
    uint16_t frameNum;
    ePWM_LedcMode workMode;
    struct PWM_LEDC_TIMING_CONFIG timing;
    struct PWM_LEDC_POL_CONFIG pol;
};

/**
  * @brief PWM DMA info
  */
struct HAL_PWM_DMA_INFO {
    uint8_t channel;
    uint8_t direction;
    uintptr_t addr;
    struct DMA_REG *dmac; /**< dmac reg base ptr */
};

/**
  * @brief PWM interrupt handler
  */
typedef void (*PWM_IrqHandler)(struct PWM_HANDLE *pPWM, uint8_t channel);

/**
  * @brief  PWM HW information definition
  */
struct HAL_PWM_DEV {
    struct PWM_REG *pReg;
    struct HAL_PWM_DMA_INFO txDma[PWM_CHANNEL_MAX];
    eCLOCK_Name clkID;
    eCLOCK_Name freqMeterClkID;
    uint32_t clkGateID;
    uint32_t pclkGateID;
    uint32_t freqMeterClkRcSel;
    IRQn_Type irqNum[PWM_CHANNEL_MAX];
};

/**
  * @brief  PWM handle Structure definition
  */
struct HAL_PWM_CONFIG {
    uint8_t channel;
    uint32_t periodNS;
    uint32_t dutyNS;
    bool polarity;
    ePWM_alignedMode alignedMode;
};

/**
  * @brief  PWM capture data
  */
struct PWM_CAPTURE {
    uint32_t period;
    uint32_t posCycles;
    uint32_t negCycles;
    bool pol;
    bool active;
};

/**
  * @brief  PWM match data
  */
struct PWM_MATCH {
    uint32_t match[PWM_PWRMATCH_MAX_COUNT];
    uint8_t matchCount;
    uint16_t lpreMin;
    uint16_t lpreMax;
    uint16_t hpreMin;
    uint16_t hpreMax;
    uint16_t ldMin;
    uint16_t ldMax;
    uint16_t hdZeroMin;
    uint16_t hdZeroMax;
    uint16_t hdOneMin;
    uint16_t hdOneMax;
};

/**
  * @brief  PWM match ctrl
  */
struct PWM_MATCH_CTRL {
    ePWM_pwrKeyPolarity polarity;
    ePWM_pwrKeyCaptureCtrlMode captureCtrlMode;
    ePWM_pwrKeyIntCtrlMode intCtrlMode;
};

#if (PWM_MAIN_VERSION(PWM_VERSION_ID) >= 4)
/**
  * @brief  PWM channel handle structure definition
  */
struct PWM_CHANNEL_HANDLE {
    struct PWM_REG *pReg;
    struct PWM_CAPTURE result;
    ePWM_Mode mode;
    ePWM_LedcMode ledcWorkMode;
    bool freqMeterSupport;
    bool counterSupport;
    bool waveSupport;
    bool filterSupport;
    bool biphasicCounterSupport;
    bool ledcSupport;
    bool freqMeterResValid;
    bool ledcTxDone;
    uint32_t ledcTxFrameDoneCnt;
    uint32_t scaler;
};

/**
  * @brief  PWM handle structure definition
  */
struct PWM_HANDLE {
    struct PWM_CHANNEL_HANDLE pChHandle[PWM_CHANNEL_MAX];
    eCLOCK_Name clkID;
    eCLOCK_Name freqMeterClkID;
    uint32_t freq;
    uint32_t channelNum;
    uint32_t freqMeterClkRcSel;
    uint8_t globalGrantMask;
    uint8_t globalMask;
    PWM_IrqHandler oneshotIrqHandler[PWM_CHANNEL_MAX];
};
#else
/**
  * @brief  PWM Handle Structure definition
  */
struct PWM_HANDLE {
    struct PWM_REG *pReg;
    uint32_t freq;
    uint32_t scaler;
    eCLOCK_Name clkID;
    ePWM_Mode mode[HAL_PWM_NUM_CHANNELS];
    struct PWM_CAPTURE result[HAL_PWM_NUM_CHANNELS];
    PWM_IrqHandler oneshotIrqHandler[PWM_CHANNEL_MAX];
};
#endif

/**
  * @brief  PWM wave table config Structure definition
  * @param  offset: the offset of wave table to set
  * @param  len: the length of wave table to set
  * @param  data: the data of wave table to set
  */
struct PWM_WAVE_TABLE {
    uint16_t offset;
    uint16_t len;
    uint64_t *data;
};

/**
  * @brief  PWM wave generator config Structure definition
  * @param  dutyTable: the wave table config of duty
  * @param  periodTable: the wave table config of period
  * @param  enable: enable or disable wave generator
  * @param  dutyEnable: to update duty by duty table or not
  * @param  periodEnable: to update period by period table or not
  * @param  rpt: the number of repeated effective periods
  * @param  widthMode: the width mode of wave table
  * @param  updateMode: the update mode of wave generator
  * @param  dutyMax: the maximum address of duty table
  * @param  dutyMin: the minimum address of duty table
  * @param  periodMax: the maximum address of period table
  * @param  periodMin: the minimum address of period table
  * @param  offset: the initial offset address of duty and period
  * @param  middle: the middle address of duty and period
  * @param  maxHold: the time to stop at maximum address
  * @param  minHold: the time to stop at minimum address
  * @param  middleHold: the time to stop at middle address
  * @param  clkRate: the dclk rate in wave generator mode
  */
struct PWM_WAVE_CONFIG {
    struct PWM_WAVE_TABLE *dutyTable;
    struct PWM_WAVE_TABLE *periodTable;
    bool enable;
    bool dutyEnable;
    bool periodEnable;
    uint16_t rpt;
    uint32_t widthMode;
    uint32_t updateMode;
    uint32_t dutyMax;
    uint32_t dutyMin;
    uint32_t periodMax;
    uint32_t periodMin;
    uint32_t offset;
    uint32_t middle;
    uint32_t maxHold;
    uint32_t minHold;
    uint32_t middleHold;
    uint64_t clkRate;
};

/**
  * @}
  */

/***************************** Function Declare ******************************/
/** @defgroup PWM_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Status HAL_PWM_IRQHandler(struct PWM_HANDLE *pPWM);
HAL_Status HAL_PWM_ChannelIRQHandler(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_SetConfig(struct PWM_HANDLE *pPWM, uint8_t channel,
                             const struct HAL_PWM_CONFIG *config);
HAL_Status HAL_PWM_GetConfig(struct PWM_HANDLE *pPWM, uint8_t channel,
                             struct HAL_PWM_CONFIG *config);
HAL_Status HAL_PWM_SetOneshot(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t count);
HAL_Status HAL_PWM_SetOneshotIrqHandler(struct PWM_HANDLE *pPWM, uint8_t channel,
                                        PWM_IrqHandler oneshotIrqHandler);
#if defined(HAL_CRU_MODULE_ENABLED) && !defined(CRU_CLK_USE_MESH)
HAL_Status HAL_PWM_SetChannelClkFreq(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_clkSrcSel clkSrc, uint32_t freq);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetChannelClkFreq(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_clkSrcSel clkSrc, uint32_t freq)
{
    return HAL_OK;
}
#endif
HAL_Status HAL_PWM_SetPwrKeyMatch(struct PWM_HANDLE *pPWM, uint8_t channel, const struct PWM_MATCH *data);
uint32_t HAL_PWM_GetPwrKeyCaptureValue(struct PWM_HANDLE *pPWM, uint8_t channel);
uint64_t HAL_PWM_GetCaptureHighNs(struct PWM_HANDLE *pPWM, uint8_t channel);
uint64_t HAL_PWM_GetCaptureLowNs(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Check HAL_PWM_GetStatus(struct PWM_HANDLE *pPWM, uint8_t channel);
#if defined(PWM_FILTER_CTRL_OFFSET)
HAL_Status HAL_PWM_SetFilter(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t filterWindowNs);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetFilter(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t filterWindowNs)
{
    return HAL_OK;
}
#endif
#if defined(PWM_PWM0_OFFSET_OFFSET) || defined(PWM_OFFSET_OFFSET)
HAL_Status HAL_PWM_SetOutputOffset(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t offsetNS);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetOutputOffset(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t offsetNS)
{
    return HAL_OK;
}
#endif
#if defined(PWM_FILTER_CTRL_PWM0_GLOBAL_LOCK_SHIFT) || defined(PWM_GLOBAL_CTRL_OFFSET)
HAL_Status HAL_PWM_GlobalLock(struct PWM_HANDLE *pPWM, uint8_t channelMask);
HAL_Status HAL_PWM_GlobalUnlock(struct PWM_HANDLE *pPWM, uint8_t channelMask);
#else
__STATIC_INLINE HAL_Status HAL_PWM_GlobalLock(struct PWM_HANDLE *pPWM, uint8_t channelMask)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GlobalUnlock(struct PWM_HANDLE *pPWM, uint8_t channelMask)
{
    return HAL_OK;
}
#endif
#if defined(PWM_PWM0_CAPTURE_CNT_EN_OFFSET) || defined(PWM_COUNTER_CTRL_OFFSET)
HAL_Status HAL_PWM_EnableCounter(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_DisableCounter(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_ClearCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_GetCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t *cntRes);
#else
__STATIC_INLINE HAL_Status HAL_PWM_EnableCounter(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisableCounter(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_ClearCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t *cntRes)
{
    return HAL_OK;
}
#endif
ePWM_Mode HAL_PWM_GetMode(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_Enable(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_Mode mode);
HAL_Status HAL_PWM_Disable(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_Init(struct PWM_HANDLE *pPWM, const struct HAL_PWM_DEV *pDev, uint32_t freq);
HAL_Status HAL_PWM_DeInit(struct PWM_HANDLE *pPWM);
#if (PWM_MAIN_VERSION(PWM_VERSION_ID) >= 4)
HAL_Status HAL_PWM_EnableCaptureInt(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_captureIntMode mode);
HAL_Status HAL_PWM_DisableCaptureInt(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_EnablePwrKeyMatch(struct PWM_HANDLE *pPWM, uint8_t channel, const struct PWM_MATCH_CTRL *matchCtrl);
HAL_Status HAL_PWM_DisablePwrKeyMatch(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_EnablePwrKeyInt(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_DisablePwrKeyInt(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_GlobalUpdate(struct PWM_HANDLE *pPWM);
HAL_Status HAL_PWM_GlobalEnable(struct PWM_HANDLE *pPWM);
HAL_Status HAL_PWM_GlobalDisable(struct PWM_HANDLE *pPWM);
HAL_Status HAL_PWM_EnableFreqMeter(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t delayMs);
HAL_Status HAL_PWM_DisableFreqMeter(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_GetFreqMeterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *freqHz);
#if defined(HAL_CRU_MODULE_ENABLED) && !defined(CRU_CLK_USE_MESH)
HAL_Status HAL_PWM_SetFreqMeterInput(struct PWM_HANDLE *pPWM, uint8_t channel,
                                     ePWM_freqMeterInputSel inputSel);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetFreqMeterInput(struct PWM_HANDLE *pPWM, uint8_t channel,
                                                     ePWM_freqMeterInputSel inputSel)
{
    return HAL_OK;
}
#endif
#ifdef PWM_WAVE_MEM_ARBITER_WAVE_MEM_GRANT_SHIFT
HAL_Status HAL_PWM_SetWaveTable(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_TABLE *table,
                                ePWM_waveTableWidthMode widthMode, uint64_t clkRate);
HAL_Status HAL_PWM_SetWave(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_CONFIG *config);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetWaveTable(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_TABLE *table,
                                                ePWM_waveTableWidthMode widthMode, uint64_t clkRate)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_SetWave(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_CONFIG *config)
{
    return HAL_OK;
}
#endif
#ifdef PWM_COUNTER_LOW_RAW_COUNTER_LOW_BITS_RAW_SHIFT
HAL_Status HAL_PWM_SetCounterMode(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_CouterMode mode);
HAL_Status HAL_PWM_GetCounterRawRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t *cntRes);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetCounterMode(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_CouterMode mode)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetCounterRawRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t *cntRes)
{
    return HAL_INVAL;
}
#endif
#ifdef PWM_BIPHASIC_COUNTER_CTRL0_BIPHASIC_COUNTER_EN_SHIFT
HAL_Status HAL_PWM_EnableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel,
                                         ePWM_biphasicCouterMode biphasicMode, uint32_t delayMs);
HAL_Status HAL_PWM_DisableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_GetBiphasicCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes);
HAL_Status HAL_PWM_GetBiphasicCounterResSync(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes);
#else
__STATIC_INLINE HAL_Status HAL_PWM_EnableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel,
                                                         ePWM_biphasicCouterMode biphasicMode, uint32_t delayMs)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetBiphasicCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes)
{
    return HAL_INVAL;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetBiphasicCounterResSync(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes)
{
    return HAL_INVAL;
}
#endif
#ifdef PWM_LEDC_CTRL0_LEDC_EN_SHIFT
HAL_Status HAL_PWM_SetLedc(struct PWM_HANDLE *pPWM, uint8_t channel, const struct HAL_PWM_LEDC_CONFIG *config);
HAL_Status HAL_PWM_EnableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Status HAL_PWM_DisableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel);
uint32_t HAL_PWM_CalculateLedcXferTimeout(struct PWM_HANDLE *pPWM, uint8_t channel);
HAL_Check HAL_PWM_GetLedcStatus(struct PWM_HANDLE *pPWM, uint8_t channel);
#else
__STATIC_INLINE HAL_Status HAL_PWM_SetLedc(struct PWM_HANDLE *pPWM, uint8_t channel, const struct HAL_PWM_LEDC_CONFIG *config)
{
    return HAL_INVAL;
}

__STATIC_INLINE HAL_Status HAL_PWM_EnableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_INVAL;
}

__STATIC_INLINE HAL_Status HAL_PWM_DisableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_INVAL;
}

__STATIC_INLINE uint32_t HAL_PWM_CalculateLedcXferTimeout(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return 0;
}

__STATIC_INLINE HAL_Check HAL_PWM_GetLedcStatus(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_FALSE;
}
#endif
#else
__STATIC_INLINE HAL_Status HAL_PWM_EnableCaptureInt(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_captureIntMode mode)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisableCaptureInt(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_EnablePwrKeyMatch(struct PWM_HANDLE *pPWM, uint8_t channel, const struct PWM_MATCH_CTRL *matchCtrl)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisablePwrKeyMatch(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_EnablePwrKeyInt(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisablePwrKeyInt(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GlobalUpdate(struct PWM_HANDLE *pPWM)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GlobalEnable(struct PWM_HANDLE *pPWM)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GlobalDisable(struct PWM_HANDLE *pPWM)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_EnableFreqMeter(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t delayMs)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisableFreqMeter(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetFreqMeterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *freqHz)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_SetFreqMeterInput(struct PWM_HANDLE *pPWM, uint8_t channel,
                                                     ePWM_freqMeterInputSel inputSel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_SetWaveTable(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_TABLE *table,
                                                ePWM_waveTableWidthMode widthMode, uint64_t clkRate)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_SetWave(struct PWM_HANDLE *pPWM, uint8_t channel, struct PWM_WAVE_CONFIG *config)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_SetCounterMode(struct PWM_HANDLE *pPWM, uint8_t channel, ePWM_CouterMode mode)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetCounterRawRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint64_t *cntRes)
{
    return HAL_INVAL;
}
__STATIC_INLINE HAL_Status HAL_PWM_EnableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel,
                                                         ePWM_biphasicCouterMode biphasicMode, uint32_t delayMs)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_DisableBiphasicCounter(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_OK;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetBiphasicCounterRes(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes)
{
    return HAL_INVAL;
}
__STATIC_INLINE HAL_Status HAL_PWM_GetBiphasicCounterResSync(struct PWM_HANDLE *pPWM, uint8_t channel, uint32_t *cntRes)
{
    return HAL_INVAL;
}

__STATIC_INLINE HAL_Status HAL_PWM_SetLedc(struct PWM_HANDLE *pPWM, uint8_t channel, const struct HAL_PWM_LEDC_CONFIG *config)
{
    return HAL_INVAL;
}

__STATIC_INLINE HAL_Status HAL_PWM_EnableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_INVAL;
}

__STATIC_INLINE HAL_Status HAL_PWM_DisableLedcXfer(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_INVAL;
}

__STATIC_INLINE uint32_t HAL_PWM_CalculateLedcXferTimeout(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return 0;
}

__STATIC_INLINE HAL_Check HAL_PWM_GetLedcStatus(struct PWM_HANDLE *pPWM, uint8_t channel)
{
    return HAL_FALSE;
}
#endif

/** @} */

#endif

/**
  * @}
  */

/**
  * @}
  */

#endif /* HAL_PWM_MODULE_ENABLED */
