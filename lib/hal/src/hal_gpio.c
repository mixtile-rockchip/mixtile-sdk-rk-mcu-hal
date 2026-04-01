/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"
#include <limits.h>

#ifdef HAL_GPIO_MODULE_ENABLED

/** Since RK2116 does not have GPIO6 but has GPIO6_IOC for controlling psram, it
  * is necessary to undef GPIO6 in the gpio driver.
  */
#if defined(RKMCU_RK2116)
#undef GPIO6
#endif

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup GPIO
 *  @{
 */

/** @defgroup GPIO_How_To_Use How To Use
 *  @{

 The GPIO driver can be used as follows:

 APIs for GPIO io read write:

   1. HAL_GPIO_GetPinLevel() to get EXT port level.
   2. HAL_GPIO_SetPinLevel() to set io level.
   3. HAL_GPIO_SetPinDirection() to set io direction.

 APIs for GPIO IRQ:

   1. HAL_GPIO_EnableIRQ() to enable a GPIO IRQ.
   2. HAL_GPIO_DisableIRQ() to disable a GPIO IRQ.
   3. HAL_GPIO_IRQHandler() to handle GPIO IRQ isr.
   4. HAL_GPIO_IRQDispatch() to dispatch GPIO IRQ, should be implemented by User.

 Please open the macro definition HAL_GPIO_VIRTUAL_MODEL_FEATURE_ENABLED to support

 APIs for GPIO virtual model:

   1. HAL_GPIO_EnableVirtualModel() to enable a GPIO virtual model.
   2. HAL_GPIO_DisableVirtualModel() to disable a GPIO virtual model.
   3. HAL_GPIO_SetVirtualModel() to configure GPIO pins virtual model.

 @} */

/** @defgroup GPIO_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define UNUSED(X) (void)(X)      /* To avoid gcc/g++ warnings */

#if defined(GPIO0_EXP3)
#define GPIO_BANK_INFO(_x) \
    {GPIO##_x, _x},        \
    {GPIO##_x##_EXP1, _x}, \
    {GPIO##_x##_EXP2, _x}, \
    {GPIO##_x##_EXP3, _x}
#elif defined(GPIO0_EXP)
#define GPIO_BANK_INFO(_x) \
    {GPIO##_x, _x},        \
    {GPIO##_x##_EXP, _x}
#elif defined(GPIO0)
#define GPIO_BANK_INFO(_x) \
    {GPIO##_x, _x}
#endif

#ifdef HAL_MCU_CORE
#define GPIO_REG(g, offset) (*(volatile uint32_t*)((uint8_t*)g + offset))
#define GPIO_WRITE(REG, VAL) \
do {                         \
    REG = VAL;               \
} while (0)
#define GPIO_VIRT_MODE_OFFSET    0x108
#define GPIO_VIRT_MODE_ENABLED   0x10001
#define GPIO_VIRT_MODE_DISABLED  0x10000
#define GPIO_VIRT_MODE_REG(g)    GPIO_REG(g, GPIO_VIRT_MODE_OFFSET)
#define GPIO_VIRT_MODE_CFG(g, v) GPIO_WRITE(GPIO_VIRT_MODE_REG(g), v)
#define GPIO_VIRT_OFFSET(gp)     (gp ? 0x108 + gp * 0x8 : 0x100)
#define GPIO_VIRT_REG_H(g, gp)   GPIO_REG(g, (GPIO_VIRT_OFFSET(gp) + 0x4))
#define GPIO_VIRT_REG_L(g, gp)   GPIO_REG(g, GPIO_VIRT_OFFSET(gp))
#define GPIO_VIRT_VAL(p, gp, v)  (gp == v ? p | (p >> 16) : p)
#define GPIO_VIRT_PIN_H(p)       (p & 0xffff0000)
#define GPIO_VIRT_PIN_L(p)       ((p & 0xffff) << 16)
#define GPIO_VIRT_CFG_OS(g, p, gp, os)                                             \
do {                                                                               \
    GPIO_WRITE(GPIO_VIRT_REG_H(g, os), GPIO_VIRT_VAL(GPIO_VIRT_PIN_H(p), gp, os)); \
    GPIO_WRITE(GPIO_VIRT_REG_L(g, os), GPIO_VIRT_VAL(GPIO_VIRT_PIN_L(p), gp, os)); \
} while (0)
#define GPIO_VIRT_CFG(g, p, gp)                          \
do {                                                     \
    GPIO_VIRT_CFG_OS(g, p, gp, GPIO_VIRTUAL_MODEL_OS_A); \
    GPIO_VIRT_CFG_OS(g, p, gp, GPIO_VIRTUAL_MODEL_OS_B); \
    GPIO_VIRT_CFG_OS(g, p, gp, GPIO_VIRTUAL_MODEL_OS_C); \
    GPIO_VIRT_CFG_OS(g, p, gp, GPIO_VIRTUAL_MODEL_OS_D); \
} while (0)
#endif

/***************************** Structure Definition **************************/
/** GPIO bank info definition */
struct GPIO_BankInfo {
    struct GPIO_REG *base_addr;
    uint32_t bank_id;
};

/********************* Private Variable Definition ***************************/
static const struct GPIO_BankInfo gpio_banks[] = {
#ifdef GPIO0
    GPIO_BANK_INFO(0),
#endif
#ifdef GPIO1
    GPIO_BANK_INFO(1),
#endif
#ifdef GPIO2
    GPIO_BANK_INFO(2),
#endif
#ifdef GPIO3
    GPIO_BANK_INFO(3),
#endif
#ifdef GPIO4
    GPIO_BANK_INFO(4),
#endif
#ifdef GPIO5
    GPIO_BANK_INFO(5),
#endif
#ifdef GPIO6
    GPIO_BANK_INFO(6),
#endif
#ifdef GPIO7
    GPIO_BANK_INFO(7),
#endif
};

static struct GPIO_REG *gpio_addrs[] = {
#ifdef GPIO0
    GPIO0,
#endif
#ifdef GPIO1
    GPIO1,
#endif
#ifdef GPIO2
    GPIO2,
#endif
#ifdef GPIO3
    GPIO3,
#endif
#ifdef GPIO4
    GPIO4,
#endif
#ifdef GPIO5
    GPIO5,
#endif
#ifdef GPIO6
    GPIO6,
#endif
#ifdef GPIO7
    GPIO7,
#endif
};
#define GPIO_MAX_NUM HAL_ARRAY_SIZE(gpio_addrs)

/********************* Private Function Definition ***************************/

/**
 * @brief  Set the GPIO IRQ end of interrupt(EOI).
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 */
static void GPIO_SetEOI(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->PORT_EOI_H = pin | (pin >> 16);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->PORT_EOI_L = pin | (pin << 16);
    }
#else
    {
        pGPIO->PORTA_EOI = pin;
    }
#endif
}

/**
 * @brief  Get GPIO all pins irq type.
 * @param  pGPIO: the GPIO struct.
 * @return uint32_t: type value.
 */
static uint32_t GPIO_GetIntType(struct GPIO_REG *pGPIO)
{
    uint32_t type;

#if (GPIO_VER_ID >= 0x01000C2BU)
    type = (pGPIO->INT_TYPE_L & 0xffff);
    type |= ((pGPIO->INT_TYPE_H & 0xffff) << 16);
    type |= (pGPIO->INT_BOTHEDGE_L & 0xffff);
    type |= ((pGPIO->INT_BOTHEDGE_H & 0xffff) << 16);
#else
    type = pGPIO->INTTYPE_LEVEL;
    #ifdef GPIO_INT_BOTHEDGE_OFFSET
    type |= pGPIO->INT_BOTHEDGE;
    #endif
#endif

    return type;
}

/**
 * @brief  Get GPIO all pins irq status.
 * @param  pGPIO: the GPIO struct.
 * @return uint32_t: status value.
 */
static uint32_t GPIO_GetIntStatus(struct GPIO_REG *pGPIO)
{
    return pGPIO->INT_STATUS;
}

/**
 * @brief  Get GPIO bank id.
 * @param  pGPIO: the GPIO struct.
 * @return uint32_t: GPIO bank id.
 */
HAL_UNUSED static uint32_t GPIO_GetBankID(struct GPIO_REG *pGPIO)
{
    for (size_t i = 0; i < HAL_ARRAY_SIZE(gpio_banks); i++) {
        if (pGPIO == gpio_banks[i].base_addr) {
            return gpio_banks[i].bank_id;
        }
    }

    return UINT_MAX;
}

/**
 * @brief  Get GPIO base address.
 * @param  pGPIO: the GPIO struct.
 * @return struct GPIO_REG *: GPIO base address.
 */
HAL_UNUSED static struct GPIO_REG *GPIO_GetBaseAddr(struct GPIO_REG *pGPIO)
{
    uint32_t bank_id = GPIO_GetBankID(pGPIO);

    HAL_ASSERT(bank_id < GPIO_MAX_NUM);

    return gpio_addrs[bank_id];
}

/** @} */
/********************* Public Function Definition ***************************/

/** @defgroup GPIO_Exported_Functions_Group1 State and Errors Functions

 This section provides functions allowing to get the status of the module:

 *  @{
 */

/**
 * @brief  GPIO Configure IRQ trigger type.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @param  mode: The value defined in @ref eGPIO_intType.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_SetIntType(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin, eGPIO_intType mode)
{
    uint32_t both = 0, type = 0, plar = 0;

    UNUSED(both);

    switch (mode) {
    case GPIO_INT_TYPE_EDGE_RISING:
        type = 1;
        plar = 1;
        both = 0;
        break;
    case GPIO_INT_TYPE_EDGE_FALLING:
        type = 1;
        plar = 0;
        both = 0;
        break;
    case GPIO_INT_TYPE_LEVEL_HIGH:
        type = 0;
        plar = 1;
        both = 0;
        break;
    case GPIO_INT_TYPE_LEVEL_LOW:
        type = 0;
        plar = 0;
        both = 0;
        break;
    case GPIO_INT_TYPE_EDGE_BOTH:
        type = 0;
        plar = 0;
        both = 1;
        break;
    default:

        return HAL_INVAL;
    }

#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->INT_TYPE_H = (type) ? (pin | (pin >> 16)) : (pin);
        pGPIO->INT_POLARITY_H = (plar) ? (pin | (pin >> 16)) : (pin);
        pGPIO->INT_BOTHEDGE_H = (both) ? (pin | (pin >> 16)) : (pin);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->INT_TYPE_L = (type) ? (pin | (pin << 16)) : (pin << 16);
        pGPIO->INT_POLARITY_L = (plar) ? (pin | (pin << 16)) : (pin << 16);
        pGPIO->INT_BOTHEDGE_L = (both) ? (pin | (pin << 16)) : (pin << 16);
    }
#else
    {
        pGPIO->INTTYPE_LEVEL = (type) ? (pin) : (pGPIO->INTTYPE_LEVEL & ~(pin));
        pGPIO->INT_POLARITY = (plar) ? (pin) : (pGPIO->INT_POLARITY & ~(pin));
        #ifdef GPIO_INT_BOTHEDGE_OFFSET
        pGPIO->INT_BOTHEDGE = (both) ? (pin) : (pGPIO->INT_BOTHEDGE & ~(pin));
        #endif
    }
#endif

    return HAL_OK;
}

/**
 * @brief  Set GPIO direction.
 * @param  pGPIO: the GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @param  direction: direction value defined in @ref eGPIO_pinDirection.
 * @return HAL_Status: HAL_OK if success.
 */
HAL_Status HAL_GPIO_SetPinDirection(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin, eGPIO_pinDirection direction)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->SWPORT_DDR_H = (direction == GPIO_OUT) ? (pin | (pin >> 16)) : (pin);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->SWPORT_DDR_L = (direction == GPIO_OUT) ? (pin | (pin << 16)) : (pin << 16);
    }
#else
    if (direction == GPIO_OUT) {
        pGPIO->SWPORTA_DDR |= pin;
    } else {
        pGPIO->SWPORTA_DDR &= ~pin;
    }
#endif

    return HAL_OK;
}

/**
 * @brief  Set GPIO direction.
 * @param  pGPIO: the GPIO struct.
 * @param  mPins: The pins defined in @ref ePINCTRL_GPIO_PINS.
 * @param  direction: value defined in @ref eGPIO_pinDirection.
 * @return HAL_Status: HAL_OK if success.
 */
HAL_Status HAL_GPIO_SetPinsDirection(struct GPIO_REG *pGPIO, uint32_t mPins, eGPIO_pinDirection direction)
{
    uint8_t pin;
    HAL_Status rc;

    HAL_ASSERT(IS_GPIO_OR_GPIO_EXP_INSTANCE(pGPIO));

    for (pin = 0; pin < 32; pin++) {
        if (mPins & (1 << pin)) {
            rc = HAL_GPIO_SetPinDirection(pGPIO, (1 << pin), direction);
            if (rc) {
                return rc;
            }
        }
    }

    return HAL_OK;
}

/**
 * @brief  Get GPIO Pin data direction value.
 * @param  pGPIO: the GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @retval eGPIO_pinDirection: data direction value.
 */
eGPIO_pinDirection HAL_GPIO_GetPinDirection(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
    eGPIO_pinDirection direction;
    uint32_t value;

#if (GPIO_VER_ID >= 0x01000C2BU)
    value = IS_GPIO_HIGH_PIN(pin) ? (pGPIO->SWPORT_DDR_H & (pin >> 16)) : (pGPIO->SWPORT_DDR_L & pin);
#else
    value = pGPIO->SWPORTA_DDR & pin;
#endif

    if (value != (uint32_t)GPIO_IN) {
        direction = GPIO_OUT;
    } else {
        direction = GPIO_IN;
    }

    return direction;
}

/**
 * @brief  Set GPIO pin level.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @param  level: The level defined in @ref eGPIO_pinLevel.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_SetPinLevel(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin, eGPIO_pinLevel level)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->SWPORT_DR_H = (level == GPIO_HIGH) ? (pin | (pin >> 16)) : (pin);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->SWPORT_DR_L = (level == GPIO_HIGH) ? (pin | (pin << 16)) : (pin << 16);
    }
#else
    if (level == GPIO_HIGH) {
        pGPIO->SWPORTA_DR |= pin;
    } else {
        pGPIO->SWPORTA_DR &= ~pin;
    }
#endif

    return HAL_OK;
}

/**
 * @brief  Set GPIO pin level.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  mPins: The pins defined in @ref ePINCTRL_GPIO_PINS.
 * @param  level: The level defined in @ref eGPIO_pinLevel.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_SetPinsLevel(struct GPIO_REG *pGPIO, uint32_t mPins, eGPIO_pinLevel level)
{
    uint8_t pin;
    HAL_Status rc;

    HAL_ASSERT(IS_GPIO_OR_GPIO_EXP_INSTANCE(pGPIO));

    for (pin = 0; pin < 32; pin++) {
        if (mPins & (1 << pin)) {
            rc = HAL_GPIO_SetPinLevel(pGPIO, (1 << pin), level);
            if (rc) {
                return rc;
            }
        }
    }

    return HAL_OK;
}

/** @} */

/** @defgroup GPIO_Exported_Functions_Group2 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief  Get GPIO Pin data value.
 * @param  pGPIO: the GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @retval eGPIO_pinLevel: data value.
 */
eGPIO_pinLevel HAL_GPIO_GetPinData(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
    eGPIO_pinLevel level;
    uint32_t value;

#if (GPIO_VER_ID >= 0x01000C2BU)
    value = IS_GPIO_HIGH_PIN(pin) ? (pGPIO->SWPORT_DR_H & (pin >> 16)) : (pGPIO->SWPORT_DR_L & pin);
#else
    value = pGPIO->SWPORTA_DR & pin;
#endif

    if (value != (uint32_t)GPIO_LOW) {
        level = GPIO_HIGH;
    } else {
        level = GPIO_LOW;
    }

    return level;
}

/**
 * @brief  Get GPIO Pin ext bank level.
 * @param  pGPIO: the GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @retval GPIO_PinState: ext bank value.
 */
eGPIO_pinLevel HAL_GPIO_GetPinLevel(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
    uint32_t value;

#if (GPIO_VER_ID >= 0x01000C2BU)
    value = (pGPIO->EXT_PORT & pin);
#else
    value = (pGPIO->EXT_PORTA & pin);
#endif

    return (value == (uint32_t)GPIO_LOW) ? GPIO_LOW : GPIO_HIGH;
}

/**
 * @brief  Get GPIO Pin ext bank level.
 * @param  pGPIO: the GPIO struct.
 * @retval uint32_t: ext bank value.
 */
uint32_t HAL_GPIO_GetBankLevel(struct GPIO_REG *pGPIO)
{
    uint32_t value;

#if (GPIO_VER_ID >= 0x01000C2BU)
    value = (pGPIO->EXT_PORT);
#else
    value = (pGPIO->EXT_PORTA);
#endif

    return value;
}

/**
 * @brief  Get GPIO Pin store state.
 * @param  pGPIO: the GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @retval eGPIO_pinStoreState: the pin store state.
 */
eGPIO_pinStoreState HAL_GPIO_GetPinStoreState(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#ifdef GPIO_STORE_ST_L_OFFSET
    eGPIO_pinStoreState state;
    uint32_t value;

    value = IS_GPIO_HIGH_PIN(pin) ? (pGPIO->STORE_ST_H & (pin >> 16)) : (pGPIO->STORE_ST_L & pin);

    if (value == (uint32_t)GPIO_STORE_STATE_LOW) {
        state = GPIO_STORE_STATE_LOW;
    } else {
        state = GPIO_STORE_STATE_HIGH;
    }

    return state;
#else

    return GPIO_STORE_STATE_LOW;
#endif
}
/** @} */

/** @defgroup GPIO_Exported_Functions_Group3 Other Functions
 *  @{
 */

/**
 * @brief  Mask GPIO irq.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 */
void HAL_GPIO_MaskIRQ(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->INT_MASK_H = pin | (pin >> 16);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->INT_MASK_L = pin | (pin << 16);
    }
#else
    pGPIO->INTMASK |= pin;
#endif
}

/**
 * @brief  Unmask GPIO irq.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 */
void HAL_GPIO_UnmaskIRQ(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->INT_MASK_H = pin;
    } else {
        pin &= 0x0000FFFF;
        pGPIO->INT_MASK_L = pin << 16;
    }
#else
    pGPIO->INTMASK &= ~pin;
#endif
}

/**
 * @brief  Set GPIO irq enable.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 */
void HAL_GPIO_EnableIRQ(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
#ifndef HAL_GPIO_IRQ_GROUP_MODULE_ENABLED
    HAL_GPIO_UnmaskIRQ(pGPIO, pin);
#endif
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->INT_EN_H = pin | (pin >> 16);
    } else {
        pin &= 0x0000FFFF;
        pGPIO->INT_EN_L = pin | (pin << 16);
    }
#else
    pGPIO->INTEN |= pin;
    HAL_GPIO_UnmaskIRQ(pGPIO, pin);
#endif
}

/**
 * @brief  Set GPIO irq disable.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 */
void HAL_GPIO_DisableIRQ(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
    if (IS_GPIO_HIGH_PIN(pin)) {
        pin &= 0xFFFF0000;
        pGPIO->INT_EN_H = pin;
    } else {
        pin &= 0x0000FFFF;
        pGPIO->INT_EN_L = pin << 16;
    }
#ifndef HAL_GPIO_IRQ_GROUP_MODULE_ENABLED
    HAL_GPIO_MaskIRQ(pGPIO, pin);
#endif
#else
    pGPIO->INTEN &= ~pin;
    HAL_GPIO_MaskIRQ(pGPIO, pin);
#endif
}

/**
 * @brief  GPIO IRQ callbacks.
 * @param  bank: The bank id.
 * @param  pin: The true pin index, 0~31.
 * NOTE: This function Should not be modified, when the callback is needed,
 *       the HAL_GPIO_IRQDispatch could be implemented in the user file.
 */
__WEAK void HAL_GPIO_IRQDispatch(eGPIO_bankId bank, uint32_t pin)
{
    UNUSED(bank);
    UNUSED(pin);
}

/**
 * @brief  GPIO IRQ hanlder.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  bank: The bank id.
 */
void HAL_GPIO_IRQHandler(struct GPIO_REG *pGPIO, eGPIO_bankId bank)
{
    uint32_t stat, type, clear;
    uint32_t i;
    uint32_t pin;

    stat = GPIO_GetIntStatus(pGPIO);
    type = GPIO_GetIntType(pGPIO);

    /* Then process each pending GPIO interrupt */
    for (i = 0x0U; i < PIN_NUMBER_PER_BANK && stat != 0; i++) {
        clear = 0x1U << i;
        pin = HAL_BIT(i);

        if ((stat & clear) != 0x0U) {
            /* If gpio is Edge-sensitive triggered, clear eoi */
            if (type & clear) {
                GPIO_SetEOI(pGPIO, pin);
            }

            /* Remove the pending interrupt bit from the clear */
            stat &= ~clear;

            /* And disptach the GPIO interrupt to the handler */
            HAL_GPIO_IRQDispatch(bank, i);
        }
    }
}

#ifdef HAL_GPIO_VIRTUAL_MODEL_FEATURE_ENABLED

/**
 * @brief  GPIO virtual model enable.
 * @param  pGPIO: The pointer of GPIO struct.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_EnableVirtualModel(struct GPIO_REG *pGPIO)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
#ifdef HAL_SMCCC_MODULE_ENABLED
    struct SMCCC_PARAM smcArgs;

    smcArgs.a0 = SIP_GPIO_CFG;
    smcArgs.a1 = SIP_GPIO_SET_VIRT_EN;
    smcArgs.a2 = GPIO_GetBankID(pGPIO);
    if (smcArgs.a2 >= GPIO_MAX_NUM) {
        return HAL_ERROR;
    }

    smcArgs.a3 = 1;
    HAL_SMCCC_Call(&smcArgs);
    if (smcArgs.a0) {
        return HAL_ERROR;
    }

    return HAL_OK;
#elif defined(GPIO_VIRT_MODE_CFG)
    GPIO_VIRT_MODE_CFG(GPIO_GetBaseAddr(pGPIO), GPIO_VIRT_MODE_ENABLED);

    return HAL_OK;
#endif
#endif

    return HAL_ERROR;
}

/**
 * @brief  GPIO virtual model disable.
 * @param  pGPIO: The pointer of GPIO struct.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_DisableVirtualModel(struct GPIO_REG *pGPIO)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
#ifdef HAL_SMCCC_MODULE_ENABLED
    struct SMCCC_PARAM smcArgs;

    smcArgs.a0 = SIP_GPIO_CFG;
    smcArgs.a1 = SIP_GPIO_SET_VIRT_EN;
    smcArgs.a2 = GPIO_GetBankID(pGPIO);
    if (smcArgs.a2 >= GPIO_MAX_NUM) {
        return HAL_ERROR;
    }

    smcArgs.a3 = 0;
    HAL_SMCCC_Call(&smcArgs);
    if (smcArgs.a0) {
        return HAL_ERROR;
    }

    return HAL_OK;
#elif defined(GPIO_VIRT_MODE_CFG)
    GPIO_VIRT_MODE_CFG(GPIO_GetBaseAddr(pGPIO), GPIO_VIRT_MODE_DISABLED);

    return HAL_OK;
#endif
#endif

    return HAL_ERROR;
}

/**
 * @brief  GPIO Configure pins for virtual model.
 * @param  pGPIO: The pointer of GPIO struct.
 * @param  pin: The pin bit defined in @ref ePINCTRL_GPIO_PINS.
 * @param  vmodel: The value defined in @ref eGPIO_VirtualModel.
 * @return HAL_Status.
 */
HAL_Status HAL_GPIO_SetVirtualModel(struct GPIO_REG *pGPIO, ePINCTRL_GPIO_PINS pin, eGPIO_VirtualModel vmodel)
{
#if (GPIO_VER_ID >= 0x01000C2BU)
#ifdef HAL_SMCCC_MODULE_ENABLED
    struct SMCCC_PARAM smcArgs;

    smcArgs.a0 = SIP_GPIO_CFG;
    smcArgs.a1 = SIP_GPIO_SET_GROUP_INFO;
    smcArgs.a2 = GPIO_GetBankID(pGPIO);
    if (smcArgs.a2 >= GPIO_MAX_NUM) {
        return HAL_ERROR;
    }

    smcArgs.a3 = vmodel;
    smcArgs.a4 = pin;
    HAL_SMCCC_Call(&smcArgs);
    if (smcArgs.a0) {
        return HAL_ERROR;
    }

    return HAL_OK;
#elif defined(GPIO_VIRT_CFG)
    GPIO_VIRT_CFG(GPIO_GetBaseAddr(pGPIO), pin, vmodel);

    return HAL_OK;
#endif
#endif

    return HAL_ERROR;
}

#endif /* HAL_GPIO_VIRTUAL_MODEL_FEATURE_ENABLED */

/** @} */

/** @} */

/** @} */

#endif /* HAL_GPIO_MODULE_ENABLED */
