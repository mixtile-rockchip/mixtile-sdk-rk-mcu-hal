/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_RTC_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup RTC
 *  @{
 */

#ifndef _HAL_RTC_H_
#define _HAL_RTC_H_

#include "hal_def.h"

#define IS_RTC_SEC(SEC)   (((SEC) >= 0) && ((SEC) <= 59))
#define IS_RTC_MIN(MIN)   (((MIN) >= 0) && ((MIN) <= 59))
#define IS_RTC_HOUR(HOUR) (((HOUR) >= 0) && ((HOUR) <= 23))
#define IS_RTC_MDAY(MDAY) (((MDAY) >= 1) && (MDAY) <= 31))
#define IS_RTC_MON(MON)   (((MON) >= 0) && ((MON) <= 11))
#define IS_RTC_WDAY(WDAY) (((WDAY) >= 0) && ((WDAY) <= 6))
#define IS_RTC_YEAR(YEAR) (((YEAR) >= 0) && ((YEAR) <= 199))

/*************************** MACRO Definition ****************************/
/** @defgroup RTC_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/**
  * @brief  RTC HW information definition on a soc
  */
struct HAL_RTC_DEV {
    /* registers base address */
    struct RTC_REG *pReg;
    eCLOCK_Name sclkID;
    uint32_t sclkGateID;
    uint32_t pclkGateID;
    IRQn_Type irqNum;
};

struct HAL_RTC_TIME {
    /**
     * the number of seconds after the minute, normally in the range
     * 0 to 59, but can be up to 60 to allow for leap seconds
     */
    int tmSec;
    /** the number of minutes after the hour, in the range 0 to 59 */
    int tmMin;
    /** the number of hours past midnight, in the range 0 to 23 */
    int tmHour;
    /** the day of the month, in the range 1 to 31 */
    int tmMday;
    /** the number of months since January, in the range 0 to 11 */
    int tmMon;
    /** the number of years since 1900 */
    int tmYear;
    /** the number of days since Sunday, in the range 0 to 6 */
    int tmWday;
    /** the number of days since January 1, in the range 0 to 365 */
    int tmYday;
    /** the number of is dst, in the range 0 to 1 */
    int tmIsdst;
    /** the number of alarm enable, in the range 0 to 1 */
    bool almEnabled;
};

/***************************** Structure Definition **************************/

/** @} */
/***************************** Function Declare ******************************/
/** @defgroup RTC_Public_Function_Declare Public Function Declare
 *  @{
 */
HAL_Status HAL_RTC_ClampEnable(struct RTC_REG *pReg);
HAL_Status HAL_RTC_ClampDisable(struct RTC_REG *pReg);
HAL_Status HAL_RTC_Init(struct RTC_REG *pReg);
HAL_Status HAL_RTC_SetTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime);
HAL_Status HAL_RTC_ReadTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime);
HAL_Status HAL_RTC_SetAlarmTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime);
HAL_Status HAL_RTC_ReadAlarmTime(struct RTC_REG *pReg, struct HAL_RTC_TIME *rtcTime);
uint32_t HAL_RTC_AlarmIrqClr(struct RTC_REG *pReg);
HAL_Status HAL_RTC_PeriTimerEn(struct RTC_REG *pReg, int type);

/** @} */

#endif

/** @} */

/** @} */

#endif /* HAL_RTC_MODULE_ENABLED */
