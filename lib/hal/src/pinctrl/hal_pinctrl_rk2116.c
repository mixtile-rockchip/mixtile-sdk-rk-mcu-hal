
/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(HAL_PINCTRL_MODULE_ENABLED) && defined(RKMCU_RK2116)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup PINCTRL
 *  @{
 */

/** @defgroup PINCTRL_How_To_Use How To Use
 *  @{

 The pinctrl setting registers actually is bus grf registers, which include
 iomux, drive strength, pull mode, slew rate and schmitt trigger.

 The pinctrl driver provides APIs:
   - HAL_PINCTRL_SetIOMUX() to set pin iomux
   - HAL_PINCTRL_SetParam() to set pin iomux/pull/drive strength/schmitt trigger

 Example:

     HAL_PINCTRL_SetIOMUX(GPIO_BANK2,
                          GPIO_PIN_A5,  // UART5_TX_M2
                          PIN_CONFIG_MUX_FUNC9);

     HAL_PINCTRL_SetParam(GPIO_BANK2,
                          GPIO_PIN_A5,  // UART5_TX_M2
                          PIN_CONFIG_MUX_FUNC9 |
                          PIN_CONFIG_PUL_UP |
                          PIN_CONFIG_DRV_LEVEL2);
 @} */

/** @defgroup PINCTRL_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define _TO_MASK(w)          ((1U << (w)) - 1U)
#define _TO_OFFSET(gp, w)    ((gp) * (w))
#define RK_GEN_VAL(gp, v, w) ((_TO_MASK(w) << (_TO_OFFSET(gp, w) + 16)) | (((v) & _TO_MASK(w)) << _TO_OFFSET(gp, w)))
#define PIN_NUM_PER_GROUP    8

#define PARAM_TO_MUX_VAL(PARAM) ((PARAM & MASK_MUX) >> SHIFT_MUX)
#define PARAM_TO_DRV_VAL(PARAM) ((PARAM & MASK_DRV) >> SHIFT_DRV)
#define PARAM_TO_PUL_VAL(PARAM) ((PARAM & MASK_PUL) >> SHIFT_PUL)
#define PARAM_TO_SMT_VAL(PARAM) ((PARAM & MASK_SMT) >> SHIFT_SMT)
#define PARAM_TO_SRT_VAL(PARAM) ((PARAM & MASK_SRT) >> SHIFT_SRT)
#define PARAM_TO_IE_VAL(PARAM)  ((PARAM & MASK_IE) >> SHIFT_IE)
/*
 * Use HAL_DBG("pinctrl: write val = 0x%lx to register %p\n", VAL, &REG);
 * and HAL_DBG("pinctrl: readback register %p = 0x%lx\n", &REG, REG);
 * for debug
 */
#define _PINCTRL_WRITE(REG, VAL) \
{                                \
    REG = VAL;                   \
}

#define IOMUX_4_BIT_PER_PIN    (4)
#define IOMUX_4_PIN_PER_REG    (4)
#define IOMUX_N(__B, __G, __N) (GPIO##__B##_IOC->GPIO##__B##__G##_IOMUX_SEL_##__N)
#define SET_IOMUX_0(_B, _G, _GP, _V, _W)                        \
do {                                                            \
    _PINCTRL_WRITE(IOMUX_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
} while (0)
#define SET_IOMUX_1(_B, _G, _N, _GP, _V, _W)                        \
do {                                                                \
    if (_N == 0)                                                    \
        _PINCTRL_WRITE(IOMUX_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 1)                                               \
        _PINCTRL_WRITE(IOMUX_N(_B, _G, 1), RK_GEN_VAL(_GP, _V, _W)) \
    else                                                            \
        HAL_DBG("unknown IOMUX_SEL_%d \n", _N);                     \
} while (0)

#define PULL_2_BIT_PER_PIN (2)
#define PULL_8_PIN_PER_REG (8)
#define PULL(__B, __G)     (GPIO##__B##_IOC->GPIO##__B##__G##_PULL)
#define SET_PULL(_B, _G, _GP, _V, _W)                     \
do {                                                      \
    _PINCTRL_WRITE(PULL(_B, _G), RK_GEN_VAL(_GP, _V, _W)) \
} while (0)

#define DRV_8_BIT_PER_PIN    (8)
#define DRV_2_PIN_PER_REG    (2)
#define DRV_N(__B, __G, __N) (GPIO##__B##_IOC->GPIO##__B##__G##_DS_##__N)
#define SET_DRV_0(_B, _G, _N, _GP, _V, _W)                        \
do {                                                              \
    if (_N == 0)                                                  \
        _PINCTRL_WRITE(DRV_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
    else                                                          \
        HAL_DBG("unknown DS_%d \n", _N);                          \
} while (0)
#define SET_DRV_1(_B, _G, _N, _GP, _V, _W)                        \
do {                                                              \
    if (_N == 0)                                                  \
        _PINCTRL_WRITE(DRV_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 1)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 1), RK_GEN_VAL(_GP, _V, _W)) \
    else                                                          \
        HAL_DBG("unknown DS_%d \n", _N);                          \
} while (0)
#define SET_DRV_2(_B, _G, _N, _GP, _V, _W)                        \
do {                                                              \
    if (_N == 0)                                                  \
        _PINCTRL_WRITE(DRV_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 1)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 1), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 2)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 2), RK_GEN_VAL(_GP, _V, _W)) \
    else                                                          \
        HAL_DBG("unknown DS_%d \n", _N);                          \
} while (0)
#define SET_DRV_3(_B, _G, _N, _GP, _V, _W)                        \
do {                                                              \
    if (_N == 0)                                                  \
        _PINCTRL_WRITE(DRV_N(_B, _G, 0), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 1)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 1), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 2)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 2), RK_GEN_VAL(_GP, _V, _W)) \
    else if (_N == 3)                                             \
        _PINCTRL_WRITE(DRV_N(_B, _G, 3), RK_GEN_VAL(_GP, _V, _W)) \
    else                                                          \
        HAL_DBG("unknown DS_%d \n", _N);                          \
} while (0)

#define SRT_2_BIT_PER_PIN (2)
#define SRT_8_PIN_PER_REG (8)
#define SRT(__B, __G)     (GPIO##__B##_IOC->GPIO##__B##__G##_SL)
#define SET_SRT(_B, _G, _GP, _V, _W)                     \
do {                                                     \
    _PINCTRL_WRITE(SRT(_B, _G), RK_GEN_VAL(_GP, _V, _W)) \
} while (0)

#define SMT_1_BIT_PER_PIN (1)
#define SMT_8_PIN_PER_REG (8)
#define SMT(__B, __G)     (GPIO##__B##_IOC->GPIO##__B##__G##_SMT)
#define SET_SMT(_B, _G, _GP, _V, _W)                     \
do {                                                     \
    _PINCTRL_WRITE(SMT(_B, _G), RK_GEN_VAL(_GP, _V, _W)) \
} while (0)

#define IE_1_BIT_PER_PIN (1)
#define IE_8_PIN_PER_REG (8)
#define IE(__B, __G)     (GPIO##__B##_IOC->GPIO##__B##__G##_IE)
#define SET_IE(_B, _G, _GP, _V, _W)                     \
do {                                                    \
    _PINCTRL_WRITE(IE(_B, _G), RK_GEN_VAL(_GP, _V, _W)) \
} while (0)

#define RMIO_5_BIT_PER_PIN          (5)
#define RMIO_7_BIT_PER_PIN          (7)
#define RM_N_IO(__N, __B, __G, __P) (RM##__N##_IO->RM##__N##_GPIO##__B##__G##__P##_SEL)
#define SET_RM_N_IO_PIN_0_7(_N, _B, _G, _P, _V, _W)                   \
do {                                                                  \
    if (_P == 0)                                                      \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 0), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 1)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 1), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 2)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 2), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 3)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 3), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 4)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 4), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 5)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 5), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 6)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 6), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 7)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 7), RK_GEN_VAL(0, _V, _W)) \
} while (0)
#define SET_RM_N_IO_PIN_0_3(_N, _B, _G, _P, _V, _W)                   \
do {                                                                  \
    if (_P == 0)                                                      \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 0), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 1)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 1), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 2)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 2), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 3)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 3), RK_GEN_VAL(0, _V, _W)) \
} while (0)
#define SET_RM_N_IO_PIN_4_7(_N, _B, _G, _P, _V, _W)                   \
do {                                                                  \
    if (_P == 4)                                                      \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 4), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 5)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 5), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 6)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 6), RK_GEN_VAL(0, _V, _W)) \
    else if (_P == 7)                                                 \
        _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, 7), RK_GEN_VAL(0, _V, _W)) \
} while (0)
#define SET_RM_N_IO_ONE_PIN(_N, _B, _G, _P, _V, _W)                \
do {                                                               \
    _PINCTRL_WRITE(RM_N_IO(_N, _B, _G, _P), RK_GEN_VAL(0, _V, _W)) \
} while (0)

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/**
 * @brief  Private function to set pin iomux.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetIOMUX(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_IOMUX_1(0, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IOMUX_1(0, B, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_IOMUX_0(0, C, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_IOMUX_1(1, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_IOMUX_0(1, B, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_IOMUX_1(2, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_IOMUX_1(2, B, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_IOMUX_1(3, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IOMUX_1(3, B, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_IOMUX_0(3, C, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_IOMUX_1(4, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_IOMUX_0(4, B, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_IOMUX_1(5, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IOMUX_1(5, B, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_IOMUX_0(5, C, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (pin < 8) {
            SET_IOMUX_1(6, A, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IOMUX_1(6, B, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_IOMUX_1(6, C, pin % PIN_NUM_PER_GROUP / IOMUX_4_PIN_PER_REG, pin % IOMUX_4_PIN_PER_REG, val, IOMUX_4_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin pull.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetPULL(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_PULL(0, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 11) {
            SET_PULL(0, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin == 15) {
            if (val == PARAM_TO_PUL_VAL(PIN_CONFIG_PUL_NORMAL) ||
                val == PARAM_TO_PUL_VAL(PIN_CONFIG_PUL_UP)) {
                SET_PULL(0, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
            } else {
                HAL_DBG("invalid pull value %lu for gpio %d pin %d\n", val, bank, pin);
            }
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_PULL(1, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_PULL(1, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_PULL(2, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_PULL(2, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_PULL(3, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_PULL(3, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_PULL(3, C, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_PULL(4, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_PULL(4, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_PULL(5, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_PULL(5, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_PULL(5, C, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (pin < 8) {
            SET_PULL(6, A, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_PULL(6, B, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_PULL(6, C, pin % PULL_8_PIN_PER_REG, val, PULL_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin drive strength.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetDRV(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_DRV_3(0, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 11) {
            SET_DRV_3(0, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 13) {
            if (val <= 1) {
                SET_DRV_3(0, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
            } else {
                HAL_DBG("invalid drive strength value %lu for gpio %d pin %d\n", val, bank, pin);
            }
        } else if (pin == 15) {
            if (val <= 3) {
                SET_DRV_3(0, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
            } else {
                HAL_DBG("invalid drive strength value %lu for gpio %d pin %d\n", val, bank, pin);
            }
        } else if (pin == 16) {
            if (val <= 1) {
                SET_DRV_0(0, C, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
            } else {
                HAL_DBG("invalid drive strength value %lu for gpio %d pin %d\n", val, bank, pin);
            }
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_DRV_3(1, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_DRV_1(1, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_DRV_3(2, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_DRV_3(2, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_DRV_3(3, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_DRV_3(3, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_DRV_0(3, C, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_DRV_3(4, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_DRV_1(4, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_DRV_3(5, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_DRV_3(5, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_DRV_0(5, C, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (val >= 4) {
            HAL_DBG("invalid drive strength value %lu for gpio %d pin %d\n", val, bank, pin);
        }
        if (pin < 8) {
            SET_DRV_3(6, A, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_DRV_3(6, B, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_DRV_3(6, C, pin % PIN_NUM_PER_GROUP / DRV_2_PIN_PER_REG, pin % DRV_2_PIN_PER_REG, val, DRV_8_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin slew rate.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetSRT(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_SRT(0, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 11) {
            SET_SRT(0, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_SRT(1, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_SRT(1, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_SRT(2, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_SRT(2, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_SRT(3, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SRT(3, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_SRT(3, C, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_SRT(4, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_SRT(4, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_SRT(5, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SRT(5, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_SRT(5, C, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (pin < 8) {
            SET_SRT(6, A, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SRT(6, B, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_SRT(6, C, pin % SRT_8_PIN_PER_REG, val, SRT_2_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin schmitt trigger.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetSMT(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_SMT(0, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 11) {
            SET_SMT(0, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_SMT(1, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_SMT(1, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_SMT(2, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_SMT(2, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_SMT(3, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SMT(3, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_SMT(3, C, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_SMT(4, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_SMT(4, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_SMT(5, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SMT(5, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_SMT(5, C, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (pin < 8) {
            SET_SMT(6, A, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_SMT(6, B, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_SMT(6, C, pin % SMT_8_PIN_PER_REG, val, SMT_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin input enable.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  val: value to write.
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetIE(eGPIO_bankId bank, uint8_t pin, uint32_t val)
{
    switch (bank) {
    case GPIO_BANK0:
        if (pin < 8) {
            SET_IE(0, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IE(0, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_IE(0, C, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK1:
        if (pin < 8) {
            SET_IE(1, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_IE(1, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK2:
        if (pin < 8) {
            SET_IE(2, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 15) {
            SET_IE(2, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK3:
        if (pin < 8) {
            SET_IE(3, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IE(3, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin == 16) {
            SET_IE(3, C, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK4:
        if (pin < 8) {
            SET_IE(4, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 12) {
            SET_IE(4, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK5:
        if (pin < 8) {
            SET_IE(5, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IE(5, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 18) {
            SET_IE(5, C, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    case GPIO_BANK6:
        if (pin < 8) {
            SET_IE(6, A, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 16) {
            SET_IE(6, B, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else if (pin < 24) {
            SET_IE(6, C, pin % IE_8_PIN_PER_REG, val, IE_1_BIT_PER_PIN);
        } else {
            HAL_DBG("unknown gpio %d pin %d\n", bank, pin);
        }
        break;
    default:
        HAL_DBG("unknown gpio%d\n", bank);
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Private function to set pin parameter.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  param: multi parameters defined in @ref ePINCTRL_configParam,
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetPinParam(eGPIO_bankId bank, uint8_t pin, uint32_t param)
{
    HAL_Status rc = HAL_OK;

    if (param & FLAG_MUX) {
        rc |= PINCTRL_SetIOMUX(bank, pin, PARAM_TO_MUX_VAL(param));
    }

    if (param & FLAG_PUL) {
        rc |= PINCTRL_SetPULL(bank, pin, PARAM_TO_PUL_VAL(param));
    }

    if (param & FLAG_DRV) {
        rc |= PINCTRL_SetDRV(bank, pin, PARAM_TO_DRV_VAL(param));
    }

    if (param & FLAG_SRT) {
        rc |= PINCTRL_SetSRT(bank, pin, PARAM_TO_SRT_VAL(param));
    }

    if (param & FLAG_SMT) {
        rc |= PINCTRL_SetSMT(bank, pin, PARAM_TO_SMT_VAL(param));
    }

    if (param & FLAG_IE) {
        rc |= PINCTRL_SetIE(bank, pin, PARAM_TO_IE_VAL(param));
    }

    return rc;
}

/**
 * @brief  Private function to set Rockchip Matrix IO for one pin.
 * @param  bank: pin bank.
 * @param  pin: bank pin number 0~31.
 * @param  func: RMIO function defined in @ref eRMIO_Name,
 * @return HAL_Status.
 */
static HAL_Status PINCTRL_SetRMIO(eGPIO_bankId bank, uint8_t pin, uint32_t func)
{
    HAL_Status ret = HAL_OK;

    if (func < RM1_IO_NO_FUNCTION) {
        switch (bank) {
        case GPIO_BANK0:
            if (pin < 8) {
                SET_RM_N_IO_PIN_0_7(0, 0, A, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 8) {
                SET_RM_N_IO_ONE_PIN(0, 0, B, 0, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK1:
            if (pin >= 8 && pin < 12) {
                SET_RM_N_IO_PIN_0_3(0, 1, B, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK2:
            if (pin < 8) {
                SET_RM_N_IO_PIN_0_7(0, 2, A, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 8) {
                SET_RM_N_IO_ONE_PIN(0, 2, B, 0, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 9) {
                SET_RM_N_IO_ONE_PIN(0, 2, B, 1, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        default:
            ret = HAL_INVAL;
            break;
        }

        if (ret != HAL_OK) {
            HAL_DBG("unknown rm0_io bank%d pin-%d\n", bank, pin);
        }
    } else if (func < RM2_IO_NO_FUNCTION) {
        func -= RM1_IO_NO_FUNCTION;
        switch (bank) {
        case GPIO_BANK3:
            if (pin >= 4 && pin < 8) {
                SET_RM_N_IO_PIN_4_7(1, 3, A, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else if (pin >= 8 && pin < 16) {
                SET_RM_N_IO_PIN_0_7(1, 3, B, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 16) {
                SET_RM_N_IO_ONE_PIN(1, 3, C, 0, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK4:
            if (pin == 6) {
                SET_RM_N_IO_ONE_PIN(1, 4, A, 6, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 7) {
                SET_RM_N_IO_ONE_PIN(1, 4, A, 7, func, RMIO_5_BIT_PER_PIN);
            } else if (pin >= 8 && pin < 12) {
                SET_RM_N_IO_PIN_0_3(1, 4, B, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK5:
            if (pin < 4) {
                SET_RM_N_IO_PIN_0_3(1, 5, A, pin % PIN_NUM_PER_GROUP, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 4) {
                SET_RM_N_IO_ONE_PIN(1, 5, A, 4, func, RMIO_5_BIT_PER_PIN);
            } else if (pin == 5) {
                SET_RM_N_IO_ONE_PIN(1, 5, A, 5, func, RMIO_5_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        default:
            ret = HAL_INVAL;
            break;
        }
        if (ret != HAL_OK) {
            HAL_DBG("unknown rm1_io bank%d pin-%d\n", bank, pin);
        }
    } else {
        func -= RM2_IO_NO_FUNCTION;
        switch (bank) {
        case GPIO_BANK1:
            if (pin < 8) {
                SET_RM_N_IO_PIN_0_7(2, 1, A, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else if (pin < 12) {
                SET_RM_N_IO_PIN_0_3(2, 1, B, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK2:
            if (pin == 10) {
                SET_RM_N_IO_ONE_PIN(2, 2, B, 2, func, RMIO_7_BIT_PER_PIN);
            } else if (pin == 11) {
                SET_RM_N_IO_ONE_PIN(2, 2, B, 3, func, RMIO_7_BIT_PER_PIN);
            } else if (pin == 12) {
                SET_RM_N_IO_ONE_PIN(2, 2, B, 4, func, RMIO_7_BIT_PER_PIN);
            } else if (pin == 13) {
                SET_RM_N_IO_ONE_PIN(2, 2, B, 5, func, RMIO_7_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK3:
            if (pin < 8) {
                SET_RM_N_IO_PIN_0_7(2, 3, A, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK4:
            if (pin < 8) {
                SET_RM_N_IO_PIN_0_7(2, 4, A, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else if (pin < 12) {
                SET_RM_N_IO_PIN_0_3(2, 4, B, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        case GPIO_BANK5:
            if (pin == 3) {
                SET_RM_N_IO_ONE_PIN(2, 5, A, 3, func, RMIO_7_BIT_PER_PIN);
            } else if (pin >= 4 && pin < 8) {
                SET_RM_N_IO_PIN_4_7(2, 5, A, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else if (pin >= 8 && pin < 16) {
                SET_RM_N_IO_PIN_0_7(2, 5, B, pin % PIN_NUM_PER_GROUP, func, RMIO_7_BIT_PER_PIN);
            } else if (pin == 16) {
                SET_RM_N_IO_ONE_PIN(2, 5, C, 0, func, RMIO_7_BIT_PER_PIN);
            } else if (pin == 17) {
                SET_RM_N_IO_ONE_PIN(2, 5, C, 1, func, RMIO_7_BIT_PER_PIN);
            } else {
                ret = HAL_INVAL;
            }
            break;
        default:
            ret = HAL_INVAL;
            break;
        }
        if (ret != HAL_OK) {
            HAL_DBG("unknown rm2_io bank%d pin-%d\n", bank, pin);
        }
    }

    return ret;
}
/** @} */

/********************* Public Function Definition ****************************/

/** @defgroup PINCTRL_Exported_Functions_Group1 Suspend and Resume Functions

 This section provides functions allowing to suspend and resume the module:

 *  @{
 */

/** @} */

/** @defgroup PINCTRL_Exported_Functions_Group2 Init and DeInit Functions

 This section provides functions allowing to init and deinit the module:

 *  @{
 */
HAL_Status HAL_PINCTRL_Init(void)
{
    return HAL_OK;
}

HAL_Status HAL_PINCTRL_DeInit(void)
{
    return HAL_OK;
}
/** @} */

/** @defgroup PINCTRL_Exported_Functions_Group3 IO Functions

 *  @{
 */

/**
 * @brief  Public function to set pin parameter for multi pins.
 * @param  bank: pin bank.
 * @param  mPins: multi pins defined in @ref ePINCTRL_GPIO_PINS.
 * @param  param: multi parameters defined in @ref ePINCTRL_configParam,
 * @return HAL_Status.
 */
HAL_Status HAL_PINCTRL_SetParam(eGPIO_bankId bank, uint32_t mPins, ePINCTRL_configParam param)
{
    uint8_t pin;
    uint32_t remainPins = mPins;
    HAL_Status rc;

    HAL_ASSERT(bank < GPIO_BANK_NUM);

    if (!(param & (FLAG_MUX | FLAG_PUL | FLAG_DRV | FLAG_SRT | FLAG_SMT | FLAG_IE))) {
        HAL_DBG("pinctrl: no parameter!\n");

        return HAL_ERROR;
    }

    while (remainPins) {
        pin = __builtin_ffs(remainPins) - 1;
        rc = PINCTRL_SetPinParam(bank, pin, param);
        if (rc) {
            return rc;
        }
        remainPins &= ~(1 << pin);
    }

    return HAL_OK;
}

/**
 * @brief  Public function to set pin iomux for multi pins.
 * @param  bank: pin bank.
 * @param  mPins: multi pins defined in @ref ePINCTRL_GPIO_PINS.
 * @param  param: multi parameters defined in @ref ePINCTRL_configParam,
 * @return HAL_Status.
 */
HAL_Status HAL_PINCTRL_SetIOMUX(eGPIO_bankId bank, uint32_t mPins, ePINCTRL_configParam param)
{
    return HAL_PINCTRL_SetParam(bank, mPins, param);
}

/**
 * @brief  Public function to set Rockchip Matrix IO for one pin.
 * @param  bank: pin bank.
 * @param  rmioPin: pin defined in @ref ePINCTRL_GPIO_PINS.
 * @param  rmioFunc: RMIO function defined in @ref eRMIO_Name,
 * @return HAL_Status.
 */
HAL_Status HAL_PINCTRL_SetRMIO(eGPIO_bankId bank, uint32_t rmioPin, eRMIO_Name rmioFunc)
{
    uint8_t pin;
    uint32_t remainPins = rmioPin;
    uint32_t rmio_mux;
    HAL_Status rc;

    HAL_ASSERT(bank < GPIO_BANK_NUM);

    pin = __builtin_ffs(remainPins) - 1;
    remainPins &= ~(1 << pin);
    if (remainPins) {
        HAL_DBG("pinctrl: set one RMIO pin at a time!\n");

        return HAL_INVAL;
    }

    /* find RK2116 RMIO IOC function and check if bank is valid*/
    if (rmioFunc < RM1_IO_NO_FUNCTION) {
        if (bank == GPIO_BANK0 || bank == GPIO_BANK2) {
            rmio_mux = 5;
        } else if (bank == GPIO_BANK1) {
            rmio_mux = 4;
        } else {
            HAL_DBG("can't find rm0_io in bank%d\n", bank);

            return HAL_INVAL;
        }
    } else if (rmioFunc < RM2_IO_NO_FUNCTION) {
        if (bank == GPIO_BANK3 || bank == GPIO_BANK4 || bank == GPIO_BANK5) {
            rmio_mux = 4;
        } else {
            HAL_DBG("can't find rm1_io in bank%d\n", bank);

            return HAL_INVAL;
        }
    } else if (rmioFunc < RMIO_FUNCTION_MAX) {
        if (bank >= GPIO_BANK1 && bank <= GPIO_BANK5) {
            rmio_mux = 5;
        } else {
            HAL_DBG("can't find rm2_io in bank%d\n", bank);

            return HAL_INVAL;
        }
    } else {
        HAL_DBG("can't find rmioFunc%d\n", rmioFunc);

        return HAL_INVAL;
    }

    rc = PINCTRL_SetRMIO(bank, pin, rmioFunc);
    if (rc) {
        return rc;
    }

    rc = PINCTRL_SetIOMUX(bank, pin, rmio_mux);
    if (rc) {
        return rc;
    }

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_PINCTRL_MODULE_ENABLED */
