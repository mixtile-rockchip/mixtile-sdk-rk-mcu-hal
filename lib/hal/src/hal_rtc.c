/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_RTC_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RTC
 *  @{
 */

/** @defgroup RTC_How_To_Use How To Use
 *  @{

 The RTC driver can be used as follows:

 - Init: set init config: HAL_RTC_Init()

 - Config: clamp en/dis: HAL_RTC_ClampEnable() / HAL_RTC_ClampDisable()

 - SetTime: set rtc time: HAL_RTC_SetTime()

 - ReadTime: read rtc time: HAL_RTC_ReadTime()

 - SetAlarm: set alarm time: HAL_RTC_SetAlarmTime()

 - ReadAlarm: get alarm time: HAL_RTC_ReadAlarmTime()

 - AlarmIrqClr: clean alarm irq: HAL_RTC_AlarmIrqClr()

 - PeriIrqEn: periodic timer irq enable: HAL_RTC_PeriTimerEn()

 @} */

/** @defgroup RTC_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
/********************* Private Structure Definition **************************/
/********************* Private Variable Definition ***************************/
#define SECONDS_REG_MSK 0x7F
#define MINUTES_REG_MAK 0x7F
#define HOURS_REG_MSK   0x3F
#define DAYS_REG_MSK    0x3F
#define MONTHS_REG_MSK  0x1F
#define YEARS_REG_MSK   0xFF
#define WEEKS_REG_MSK   0x7

#define RTC_MASK       0xFF
#define RTC_WRITE_MASK 0xc4522900
#define BCD2BIN(n)     (((((n) >> 4) & 0x0F) * 10) + ((n) & 0x0F))
#define BIN2BCD(n)     ((((n) / 10) << 4) | ((n) % 10))

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup RTC_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief RTC clamp enable.
 * @param  pReg: rtc base
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_ClampEnable(struct RTC_REG *pReg)
{
    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

#if defined(SOC_RV1126B)
    GRF_PMU->SOC_CON0 = VAL_MASK_WE(GRF_PMU_SOC_CON0_GRF_CON_RTC_CLAMP_EN_MASK, 0 << GRF_PMU_SOC_CON0_GRF_CON_RTC_CLAMP_EN_SHIFT);
#endif

    return HAL_OK;
}

/**
 * @brief RTC clamp disable.
 * @param  pReg: rtc base
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_ClampDisable(struct RTC_REG *pReg)
{
    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

#if defined(SOC_RV1126B)
    GRF_PMU->SOC_CON0 = VAL_MASK_WE(GRF_PMU_SOC_CON0_GRF_CON_RTC_CLAMP_EN_MASK, 1 << GRF_PMU_SOC_CON0_GRF_CON_RTC_CLAMP_EN_SHIFT);
#endif

    return HAL_OK;
}

/**
 * @brief RTC init.
 * @param  pReg: rtc base
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_Init(struct RTC_REG *pReg)
{
    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

#if defined(SOC_RV1126B)
    pReg->LDO_CTRL = (pReg->LDO_CTRL & ~RTC_LDO_CTRL_D2A_RESERVE_MASK) | RTC_LDO_CTRL_D2A_RESERVE_MASK | RTC_WRITE_MASK;
    pReg->XO_TRIM0 = (pReg->XO_TRIM0 & ~RTC_XO_TRIM0_D2A_XO_EN_MASK) | RTC_XO_TRIM0_D2A_XO_EN_MASK | RTC_WRITE_MASK;
    pReg->ANALOG_EN = (pReg->ANALOG_EN & ~RTC_ANALOG_EN_D2A_CLK_OUT_EN_MASK) | RTC_ANALOG_EN_D2A_CLK_OUT_EN_MASK | RTC_WRITE_MASK;
    pReg->XO_TRIM1 = (pReg->XO_TRIM1 & ~RTC_XO_TRIM1_D2A_XO_CUR_SEL_MASK) | (2 << RTC_XO_TRIM1_D2A_XO_CUR_SEL_SHIFT) | RTC_WRITE_MASK;
    pReg->CTRL = (pReg->CTRL & ~(RTC_CTRL_RTC_READ_SEL_MASK | RTC_CTRL_START_RTC_MASK)) | RTC_CTRL_RTC_READ_SEL_MASK | RTC_CTRL_START_RTC_MASK | RTC_WRITE_MASK;
    pReg->STATUS0 = RTC_MASK | RTC_WRITE_MASK;
    pReg->STATUS0 = 0x0 | RTC_WRITE_MASK;
    pReg->INT1_EN = RTC_WRITE_MASK;
#endif

    return HAL_OK;
}

/**
 * @brief RTC set time.
 *
 * RTC set time need wait status:
 *
 *     Stop rtc
 *     Wait status for rtc stop(3~5 cycle 32K)
 *     Config rtc
 *     Start rtc
 *     Wait status for rtc start(3~5 cycle 32K)
 *
 * @param  pReg: rtc base
 * @param  rtcTime: rtc time: tmSec,tmMin,tmHour,tmMday,tmMon,tmYear,tmWday
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_SetTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime)
{
    uint32_t rtcData[8];
    int yearl, yearh;
    int delay = 24000000;

    HAL_ASSERT(IS_RTC_INSTANCE(pReg));
    HAL_ASSERT(rtcTime != NULL);
    HAL_ASSERT(IS_RTC_SEC(rtcTime->tmSec));
    HAL_ASSERT(IS_RTC_MIN(rtcTime->tmMin));
    HAL_ASSERT(IS_RTC_HOUR(rtcTime->tmHour));
    HAL_ASSERT(IS_RTC_MDAY(rtcTime->tmMday));
    HAL_ASSERT(IS_RTC_MON(rtcTime->tmMon));
    HAL_ASSERT(IS_RTC_YEAR(rtcTime->tmYear));
    HAL_ASSERT(IS_RTC_WDAY(rtcTime->tmWday));

    rtcData[0] = BIN2BCD(rtcTime->tmSec);
    rtcData[1] = BIN2BCD(rtcTime->tmMin);
    rtcData[2] = BIN2BCD(rtcTime->tmHour);
    rtcData[3] = BIN2BCD(rtcTime->tmMday);
    rtcData[4] = BIN2BCD(rtcTime->tmMon + 1);
    if (rtcTime->tmYear > 199) {
        yearh = (rtcTime->tmYear - 100) / 100;
        yearl = rtcTime->tmYear - 100 - yearh * 100;
    } else {
        yearh = 0;
        yearl = rtcTime->tmYear - 100 - yearh * 100;
    }
    rtcData[5] = BIN2BCD(yearl);
    rtcData[6] = BIN2BCD(yearh);
    rtcData[7] = BIN2BCD(rtcTime->tmWday);

    /* Stop RTC while updating the RTC registers */
    pReg->CTRL = RTC_WRITE_MASK;
    while (delay > 0) {
        if ((pReg->STATUS1 & RTC_CTRL_START_RTC_MASK) == 0) {
            break;
        }
        delay--;
    }

    pReg->SET_SECONDS = rtcData[0] | RTC_WRITE_MASK;
    pReg->SET_MINUTES = rtcData[1] | RTC_WRITE_MASK;
    pReg->SET_HOURS = rtcData[2] | RTC_WRITE_MASK;
    pReg->SET_DAYS = rtcData[3] | RTC_WRITE_MASK;
    pReg->SET_MONTHS = rtcData[4] | RTC_WRITE_MASK;
    pReg->SET_YEARSL = rtcData[5] | RTC_WRITE_MASK;
    pReg->SET_YEARSH = rtcData[6] | RTC_WRITE_MASK;
    pReg->SET_WEEKS = rtcData[7] | RTC_WRITE_MASK;
    pReg->CTRL = (pReg->CTRL & ~(RTC_CTRL_RTC_READ_SEL_MASK | RTC_CTRL_START_RTC_MASK)) | RTC_CTRL_RTC_READ_SEL_MASK | RTC_CTRL_START_RTC_MASK | RTC_WRITE_MASK;
    delay = 24000000;
    while (delay > 0) {
        if (pReg->STATUS1 & RTC_CTRL_START_RTC_MASK) {
            break;
        }
        delay--;
    }

    return HAL_OK;
}

/**
 * @brief RTC get time.
 * @param  pReg: rtc base
 * @param  rtcTime: rtc time
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_ReadTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime)
{
    int yearl, yearh;
    int cnt;

    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

    /* No shadowed registers, need read time three time to update time */
    for (cnt = 0; cnt < 3; cnt++) {
        rtcTime->tmSec = BCD2BIN(pReg->SET_SECONDS & SECONDS_REG_MSK);
        rtcTime->tmMin = BCD2BIN(pReg->SET_MINUTES & MINUTES_REG_MAK);
        rtcTime->tmHour = BCD2BIN(pReg->SET_HOURS & HOURS_REG_MSK);
        rtcTime->tmMday = BCD2BIN(pReg->SET_DAYS & DAYS_REG_MSK);
        rtcTime->tmMon = (BCD2BIN(pReg->SET_MONTHS & MONTHS_REG_MSK)) - 1;
        yearl = (BCD2BIN(pReg->SET_YEARSL & YEARS_REG_MSK));
        yearh = (BCD2BIN(pReg->SET_YEARSH & YEARS_REG_MSK));
        rtcTime->tmYear = yearh * 100 + yearl + 100;
        rtcTime->tmWday = BCD2BIN(pReg->SET_WEEKS & WEEKS_REG_MSK);
    }

    return HAL_OK;
}

/**
 * @brief RTC set alarm time.
 * @param  pReg: rtc base
 * @param  rtcTime: rtc time
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_SetAlarmTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime)
{
    uint8_t alrmData[7];
    int yearl, yearh;

    HAL_ASSERT(IS_RTC_INSTANCE(pReg));
    HAL_ASSERT(rtcTime != NULL);
    HAL_ASSERT(IS_RTC_SEC(rtcTime->tmSec));
    HAL_ASSERT(IS_RTC_MIN(rtcTime->tmMin));
    HAL_ASSERT(IS_RTC_HOUR(rtcTime->tmHour));
    HAL_ASSERT(IS_RTC_MDAY(rtcTime->tmMday));
    HAL_ASSERT(IS_RTC_MON(rtcTime->tmMon));
    HAL_ASSERT(IS_RTC_YEAR(rtcTime->tmYear));

    pReg->INT0_EN = RTC_WRITE_MASK;

    alrmData[0] = BIN2BCD(rtcTime->tmSec);
    alrmData[1] = BIN2BCD(rtcTime->tmMin);
    alrmData[2] = BIN2BCD(rtcTime->tmHour);
    alrmData[3] = BIN2BCD(rtcTime->tmMday);
    alrmData[4] = BIN2BCD(rtcTime->tmMon + 1);
    if (rtcTime->tmYear > 199) {
        yearh = (rtcTime->tmYear - 100) / 100;
        yearl = rtcTime->tmYear - 100 - yearh * 100;
    } else {
        yearh = 0;
        yearl = rtcTime->tmYear - 100 - yearh * 100;
    }
    alrmData[5] = BIN2BCD(yearl);
    alrmData[6] = BIN2BCD(yearh);

    /* Stop RTC while updating the RTC registers */
    pReg->ALARM_SECONDS = alrmData[0] | RTC_WRITE_MASK;
    pReg->ALARM_MINUTES = alrmData[1] | RTC_WRITE_MASK;
    pReg->ALARM_HOURS = alrmData[2] | RTC_WRITE_MASK;
    pReg->ALARM_DAYS = alrmData[3] | RTC_WRITE_MASK;
    pReg->ALARM_MONTHS = alrmData[4] | RTC_WRITE_MASK;
    pReg->ALARM_YEARSL = alrmData[5] | RTC_WRITE_MASK;
    pReg->ALARM_YEARSH = alrmData[6] | RTC_WRITE_MASK;
    pReg->STATUS0 = RTC_MASK | RTC_WRITE_MASK;
    pReg->STATUS0 = 0x0 | RTC_WRITE_MASK;
    pReg->INT0_EN = RTC_MASK | RTC_WRITE_MASK;

    return HAL_OK;
}

/**
 * @brief RTC read alarm time.
 * @param  pReg: rtc base
 * @param  rtcTime: rtc time
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_ReadAlarmTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime)
{
    int yearl, yearh;

    rtcTime->tmSec = BCD2BIN(pReg->ALARM_SECONDS & SECONDS_REG_MSK);
    rtcTime->tmMin = BCD2BIN(pReg->ALARM_MINUTES & MINUTES_REG_MAK);
    rtcTime->tmHour = BCD2BIN(pReg->ALARM_HOURS & HOURS_REG_MSK);
    rtcTime->tmMday = BCD2BIN(pReg->ALARM_DAYS & DAYS_REG_MSK);
    rtcTime->tmMon = (BCD2BIN(pReg->ALARM_MONTHS & MONTHS_REG_MSK)) - 1;
    yearl = (BCD2BIN(pReg->ALARM_YEARSL & YEARS_REG_MSK));
    yearh = (BCD2BIN(pReg->ALARM_YEARSH & YEARS_REG_MSK));
    rtcTime->tmYear = yearh * 100 + yearl + 100;

    rtcTime->almEnabled = (pReg->INT0_EN & RTC_MASK) ? 1 : 0;

    return HAL_OK;
}

/**
 * @brief RTC clr interrupt.
 * @param  pReg: rtc base
 * @return interrupt status.
 */
uint32_t HAL_RTC_AlarmIrqClr(struct RTC_REG *pReg)
{
    uint32_t isr;

    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

    isr = pReg->STATUS0;
    pReg->STATUS0 = isr | RTC_WRITE_MASK;

    return isr;
}

/**
 * @brief RTC periodic interrupt enable.
 * @param  pReg: rtc base
 * @param  type: erery sec,erery min,every hour,every day
 * @return HAL_OK.
 */
HAL_Status HAL_RTC_PeriTimerEn(struct RTC_REG *pReg, int type)
{
    HAL_ASSERT(IS_RTC_INSTANCE(pReg));

    pReg->INT1_EN = type | RTC_INT1_EN_PER_TIMER_EN_MASK | RTC_WRITE_MASK;

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif
