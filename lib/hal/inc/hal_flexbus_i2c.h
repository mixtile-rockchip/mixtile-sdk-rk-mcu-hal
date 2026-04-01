/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#if defined(HAL_FLEXBUS_MODULE_ENABLED) && defined(HAL_FLEXBUS_I2C_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup FLEXBUS_I2C
 *  @{
 */

#ifndef __HAL_FLEXBUS_I2C_H
#define __HAL_FLEXBUS_I2C_H

#include "hal_def.h"
#include "hal_base.h"

/***************************** MACRO Definition ******************************/
/** @defgroup FLEXBUS_I2C_Exported_Definition_Group1 Basic Definition
 *  @{
 */

/***************************** Structure Definition **************************/

/** @brief  FLEXBUS I2C mode definition */
typedef enum {
    FLEXBUS_I2C_MASTER = 0,
    FLEXBUS_I2C_SLAVE
} eFLEXBUS_I2C_Mode;

/** @brief  FLEXBUS I2C transfer speed mode definition */
typedef enum {
    FLEXBUS_I2C_100K = 0,
    FLEXBUS_I2C_400K,
    FLEXBUS_I2C_1000K
} eFLEXBUS_I2C_BusSpeed;

/** @brief  FLEXBUS I2C transfer data mode definition */
typedef enum {
    FLEXBUS_I2C_DMA = 0,
    FLEXBUS_I2C_CPU
} eFLEXBUS_I2C_DataMode;

/** @brief  FLEXBUS I2C transfer R/W mode definition */
typedef enum {
    FLEXBUS_I2C_READ_REG = 0,
    FLEXBUS_I2C_WRITE_REG,
    FLEXBUS_I2C_QUICK_READ
} eFLEXBUS_I2C_RWMode;

/** @brief  FLEXBUS I2C Slave DMA address mode definition */
typedef enum {
    FLEXBUS_I2C_DMA_ADDR_FIX = 0,
    FLEXBUS_I2C_DMA_ADDR_OFFSET,
    FLEXBUS_I2C_DMA_ADDR_UPDATE,
} eFLEXBUS_I2C_DmaAddr_Mode;

/** @brief  FLEXBUS I2C HW information Structure definition */
struct HAL_FLEXBUS_I2C_DEV {
    struct FLEXBUS_LS_CH_REG *pLsReg;
    eCLOCK_Name lsclkID;
    uint32_t lsclkGateID;
    IRQn_Type irqNumLs;
    int lsCh;
    int sig0RmioSel;
    int sig1RmioSel;
};

/** @brief  FLEXBUS I2C config Structure definition */
struct FLEXBUS_I2C_CONFIG {
    /*common config*/
    struct FLEXBUS_LS_CH_REG *pLsReg;
    eFLEXBUS_I2C_Mode mode;
    eFLEXBUS_I2C_DataMode dataMode;
    int regLen;

    /* master config */
    eFLEXBUS_I2C_BusSpeed speed;

    /* slave config */
    eFLEXBUS_I2C_DmaAddr_Mode dmaAddrMode;
};

/** @brief  FLEXBUS I2C handle Structure definition */
struct FLEXBUS_I2C_HANDLE {
    struct FLEXBUS_HANDLE *fb;
    struct FLEXBUS_LS_CH_REG *pLsReg;
    const struct FLEXBUS_I2C_CONFIG *config;
    eFLEXBUS_I2C_RWMode rwMode;
    uint32_t waterLine;
    uint8_t *buf;
    uint32_t bufSize;
    uint32_t txCurPos;
    uint32_t rxCurPos;
    bool isMaster;
    /* slave */
    void (*rxCb)(uint32_t regAddr, uint32_t len);
    void (*txCb)(uint32_t regAddr);
    uint32_t offset;
    bool getOffset;
    bool addrError;
};

/** @} */

/***************************** Function Declare ******************************/
/** @defgroup FLEXBUS_I2C_Public_Function_Declare Public Function Declare
 *  @{
 */

HAL_Status HAL_FLEXBUS_I2C_Transfer(struct FLEXBUS_I2C_HANDLE *pI2C);
HAL_Status HAL_FLEXBUS_I2C_ForceStop(struct FLEXBUS_I2C_HANDLE *pI2C);
HAL_Status HAL_FLEXBUS_I2C_Setup(struct FLEXBUS_I2C_HANDLE *pI2C, uint8_t *buf, uint16_t len);
HAL_Status HAL_FLEXBUS_I2C_ConfigureMode(struct FLEXBUS_I2C_HANDLE *pI2C, eFLEXBUS_I2C_RWMode mode, uint32_t addr, uint32_t regAddr);
HAL_Status HAL_FLEXBUS_I2C_Init(struct FLEXBUS_I2C_HANDLE *pI2C, const struct HAL_FLEXBUS_I2C_DEV *pI2CDev);
HAL_Status HAL_FLEXBUS_I2C_DeInit(struct FLEXBUS_I2C_HANDLE *pI2C);
HAL_Status HAL_FLEXBUS_I2C_IrqHandler(struct FLEXBUS_I2C_HANDLE *pI2C);
HAL_Status HAL_FLEXBUS_I2C_SetSlaveAddr(struct FLEXBUS_I2C_HANDLE *pI2C, uint32_t addr);
HAL_Status HAL_FLEXBUS_I2C_SetSlaveBuf(struct FLEXBUS_I2C_HANDLE *pI2C, uint8_t *buf, uint32_t bufSize);
HAL_Status HAL_FLEXBUS_I2C_SetSlaveRxCb(struct FLEXBUS_I2C_HANDLE *pI2C, void (*rxCb)(uint32_t regAddr, uint32_t len));
HAL_Status HAL_FLEXBUS_I2C_SetSlaveTxCb(struct FLEXBUS_I2C_HANDLE *pI2C, void (*txCb)(uint32_t regAddr));
HAL_Status HAL_FLEXBUS_I2C_EnableSlave(struct FLEXBUS_I2C_HANDLE *pI2C);
HAL_Status HAL_FLEXBUS_I2C_DisableSlave(struct FLEXBUS_I2C_HANDLE *pI2C);

/** @} */

#endif

/** @} */

/** @} */

#endif  /* HAL_FLEXBUS_MODULE_ENABLED && HAL_FLEXBUS_I2C_MODULE_ENABLED */
