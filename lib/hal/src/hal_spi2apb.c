/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2020-2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_SPI2APB_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup SPI2APB
 *  @{
 */

/** @defgroup SPI2APB_How_To_Use How To Use
 *  @{

 The SPI2APB driver can be used as follows:

 - Invoke HAL_SPI2APB_Configurate() to configurate it.
 - Invoke HAL_SPI2APB_ReadStatus() to query status.
 - Invoke HAL_SPI2APB_UnmaskIrq() to mask/unmask irq.
 - Invoke HAL_SPI2APB_MaskIrqCPIM() to mask/unmask cpim irq.
 - Invoke HAL_SPI2APB_CleanIrq() to clean irq.
 - Invoke HAL_SPI2APB_ReadReg0() to read reg0.
 - Invoke HAL_SPI2APB_ReadReg1() to read reg1.
 - Invoke HAL_SPI2APB_WriteReg2() to write value into reg2.
 - Invoke HAL_SPI2APB_SetBypassAddr() to set bypass address.
 - Invoke HAL_SPI2APB_Transfer() to transfer data.
 - Invoke HAL_SPI2APB_IrqHandler() to handle irq.
 - Invoke HAL_SPI2APB_Suspend() to stored reg value while suspend
 - Invoke HAL_SPI2APB_Resume() to resume reg value while resume

 @} */

/** @defgroup SPI2APB_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#if (SPI2APB_VER >= 4)
#define SPI2APB_IMR_UNMASK   (SPI2APB_IMR_QWIM_MASK | SPI2APB_IMR_WEIM_MASK | SPI2APB_IMR_REIM_MASK | \
                            SPI2APB_IMR_WERIM_MASK | SPI2APB_IMR_WOIM_MASK | SPI2APB_IMR_TCIM_MASK |  \
                            SPI2APB_IMR_RERIM_MASK | SPI2APB_IMR_RUIM_MASK | SPI2APB_IMR_RPEIM_MASK | \
                            SPI2APB_IMR_ENTSTMIM_MASK | SPI2APB_IMR_EXTSTMIM_MASK | SPI2APB_IMR_CPIM_MASK)
#define SPI2APB_IRQ_ERR_MASK (SPI2APB_IMR_WERIM_MASK | SPI2APB_IMR_WOIM_MASK | SPI2APB_IMR_TCIM_MASK | \
                              SPI2APB_IMR_RERIM_MASK | SPI2APB_IMR_RUIM_MASK)
#else
#define SPI2APB_IMR_UNMASK   SPI2APB_IMR_QWIM_MASK
#define SPI2APB_IRQ_ERR_MASK 0
#endif

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/
/** @defgroup SPI2APB_Exported_Functions_Group1 Suspend and Resume Functions

 This section provides functions allowing to suspend and resume the module:

 *  @{
 */

/**
 * @brief SPI2APB Suspend
 * @param pReg: pointer to a SPI2APB register base.
 * @param regTbl: use for save reg value, the size is two 32bits.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_Suspend(struct SPI2APB_REG *pReg, uint32_t *regTbl)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg) && regTbl);

    regTbl[0] = READ_REG(pReg->CTRL0);
    regTbl[1] = READ_REG(pReg->IMR);

    return HAL_OK;
}

/**
 * @brief SPI2APB Resume
 * @param pReg: pointer to a SPI2APB register base.
 * @param regTbl: use for restore the reg value, the size is two 32bits.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_Resume(struct SPI2APB_REG *pReg, uint32_t *regTbl)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg) && regTbl);

    WRITE_REG(pReg->CTRL0, regTbl[0]);
    WRITE_REG(pReg->IMR, regTbl[1]);

    return HAL_OK;
}

/** @} */

/** @defgroup SPI2APB_Exported_Functions_Group3 IO Functions

 This section provides functions allowing to IO controlling:

 *  @{
 */

/**
 * @brief SPI2APB Configuration
 * @param pReg: pointer to a SPI2APB register base.
 * @param ctrl: configuration for SPI2APB.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_Configurate(struct SPI2APB_REG *pReg, uint32_t ctrl)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    WRITE_REG(pReg->CTRL0, ctrl);

    return HAL_OK;
}

/**
 * @brief SPI2APB Read Status
 * @param pReg: pointer to a SPI2APB register base.
 * @return HAL_Status
 */
uint32_t HAL_SPI2APB_ReadStatus(struct SPI2APB_REG *pReg)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    return READ_REG(pReg->SR);
}

/**
 * @brief SPI2APB Unmask Irq
 * @param pReg: pointer to a SPI2APB register base.
 * @param unmask: unmask or mask.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_UnmaskIrq(struct SPI2APB_REG *pReg, bool unmask)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    if (unmask) {
        WRITE_REG(pReg->IMR, SPI2APB_IMR_UNMASK);
    } else {
        WRITE_REG(pReg->IMR, 0x0);
    }

    return HAL_OK;
}

/**
 * @brief SPI2APB Mask CPIM
 * @param pReg: pointer to a SPI2APB register base.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_MaskIrqCPIM(struct SPI2APB_REG *pReg)
{
#if (SPI2APB_VER >= 4)
    uint32_t val;

    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    val = READ_REG(pReg->IMR);
    val &= ~(SPI2APB_IMR_CPIM_MASK);
    WRITE_REG(pReg->IMR, val);

    return HAL_OK;
#else

    return HAL_INVAL;
#endif
}

/**
 * @brief SPI2APB Clean Interrupt
 * @param pReg: pointer to a SPI2APB register base.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_CleanIrq(struct SPI2APB_REG *pReg)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    WRITE_REG(pReg->ICR, 0xffffffff);

    return HAL_OK;
}

/**
 * @brief SPI2APB Read Reg0
 * @param pReg: pointer to a SPI2APB register base.
 * @return HAL_Status
 */
uint32_t HAL_SPI2APB_ReadReg0(struct SPI2APB_REG *pReg)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    return READ_REG(pReg->QUICK_REG[0]);
}

/**
 * @brief SPI2APB Read Reg1
 * @param pReg: pointer to a SPI2APB register base.
 * @return HAL_Status
 */
uint32_t HAL_SPI2APB_ReadReg1(struct SPI2APB_REG *pReg)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    return READ_REG(pReg->QUICK_REG[1]);
}

/**
 * @brief SPI2APB Write Reg2
 * @param pReg: pointer to a SPI2APB register base.
 * @param value: written into Reg2.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_WriteReg2(struct SPI2APB_REG *pReg, uint32_t value)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

    WRITE_REG(pReg->QUICK_REG[2], value);

    return HAL_OK;
}

/**
 * @brief SPI2APB set bypass address
 * @param pReg: pointer to a SPI2APB register base.
 * @param addr: data buffer.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_SetBypassAddr(struct SPI2APB_REG *pReg, uintptr_t addr)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

#if (SPI2APB_VER >= 4)
    WRITE_REG(pReg->DST_ADDR, addr);

    return HAL_OK;
#else

    return HAL_INVAL;
#endif
}

/**
 * @brief SPI2APB transmission
 * @param pReg: pointer to a SPI2APB register base.
 * @param addr: data buffer.
 * @return HAL_Status
 */
HAL_Status HAL_SPI2APB_Transfer(struct SPI2APB_REG *pReg, uintptr_t addr)
{
    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

#if (SPI2APB_VER >= 4)
    WRITE_REG(pReg->DST_ADDR, addr);

    return HAL_OK;
#else

    return HAL_INVAL;

#endif
}

/**
 * @brief SPI2APB interrupt handler helper
 * @param pReg: pointer to a SPI2APB register base.
 * @param result: IRQ status.
 * @return eSPI2APB_isrType.
 */
eSPI2APB_isrType HAL_SPI2APB_IrqHandler(struct SPI2APB_REG *pReg, uint32_t *result)
{
#if (SPI2APB_VER >= 4)
    uint32_t isr;

#endif
    eSPI2APB_isrType ret = SPI2APB_ISR_NULL;

    HAL_ASSERT(IS_SPI2APB_INSTANCE(pReg));

#if (SPI2APB_VER >= 4)
    isr = READ_REG(pReg->ISR);
    *result = isr;

    if (isr & SPI2APB_IRQ_ERR_MASK) {
        ret = SPI2APB_ISR_ERROR;
    } else if (isr & SPI2APB_IMR_WEIM_MASK || isr & SPI2APB_IMR_REIM_MASK) {
        ret = SPI2APB_ISR_XFER_OK;
    } else if (isr & SPI2APB_IMR_CPIM_MASK) {
        ret = SPI2APB_ISR_CS_INACTIVE;
    } else if (isr & SPI2APB_IMR_ENTSTMIM_MASK) {
        ret = SPI2APB_ISR_ENTSTM;
    } else if (isr & SPI2APB_IMR_EXTSTMIM_MASK) {
        ret = SPI2APB_ISR_EXTSTM;
    }
#endif
    WRITE_REG(pReg->ICR, 0xffffffff);

    return ret;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_SPI2APB_MODULE_ENABLED */
