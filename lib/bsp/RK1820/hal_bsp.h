/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef __BSP_H__
#define __BSP_H__

#include "hal_base.h"

/***************************** MACRO Definition ******************************/
#define INT_ADDR_TO_MESH_ADDR(internal_addr, node_id, device) ((uint64_t)device << 35 | 1UL << 34 | (uint64_t)(node_id) << 30 | (uint64_t)(internal_addr))
#define MESH_ADDR_TO_NODE_ID(mesh_addr)                       ((mesh_addr & (0xF << 30)) >> 30)

/***************************** Structure Definition **************************/

#ifdef HAL_CRU_MODULE_ENABLED
extern struct HAL_CRU_DEV g_cruDev;
#endif

#ifdef HAL_FSPI_MODULE_ENABLED
extern struct HAL_FSPI_HOST g_fspi0Dev;
#endif

#ifdef HAL_GMAC_MODULE_ENABLED
extern const struct HAL_GMAC_DEV g_gmac0Dev;
#endif

#ifdef HAL_I2C_MODULE_ENABLED
extern const struct HAL_I2C_DEV g_i2c0Dev;
extern const struct HAL_I2C_DEV g_i2c1Dev;
extern const struct HAL_I2C_DEV g_i2c2Dev;
extern const struct HAL_I2C_DEV g_i2c3Dev;
extern const struct HAL_I2C_DEV g_i2c4Dev;
#endif

#ifdef HAL_ICC_MODULE_ENABLED
extern const struct HAL_ICC_DEV g_iccDev[];
#endif

#ifdef HAL_PCIE_MODULE_ENABLED
extern struct HAL_PCIE_DEV g_pcie0Dev;
extern struct HAL_PCIE_DEV g_pcie1Dev;
#endif

#ifdef HAL_PINCTRL_MODULE_ENABLED
extern const struct HAL_PINCTRL_DEV g_pinDev;
#endif

#ifdef HAL_PWM_MODULE_ENABLED
extern const struct HAL_PWM_DEV g_pwm0Dev;
#endif

#ifdef HAL_RKDMA_MODULE_ENABLED
extern struct HAL_RKDMA_DEV g_rkdma0Dev;
#endif

#ifdef HAL_SAI_MODULE_ENABLED
extern struct HAL_SAI_DEV g_sai0Dev;
#endif

#ifdef HAL_SPI_MODULE_ENABLED
extern const struct HAL_SPI_DEV g_spi0Dev;
extern const struct HAL_SPI_DEV g_spi1Dev;
#endif

#ifdef HAL_TRNG_MODULE_ENABLED
extern const struct HAL_TRNG_DEV g_trngnsDev;
extern const struct HAL_TRNG_DEV g_trngsDev;
#endif

#ifdef HAL_UART_MODULE_ENABLED
extern struct HAL_UART_DEV g_uart0Dev;
extern struct HAL_UART_DEV g_uart1Dev;
extern struct HAL_UART_DEV g_uart2Dev;
#endif

#ifdef HAL_USB_DRD_MODULE_ENABLED
extern const struct HAL_USBDRD_DEV g_usbdrdDev;
#endif

#ifdef HAL_XHCI_MODULE_ENABLED
extern const struct HAL_USBXHCI_DEV g_usbxhciDev;
#endif

/***************************** Function Declare ******************************/
void BSP_Init(void);
uint32_t BSP_GetMasterID(void);
void BSP_SetLoaderFlag(void);

#endif
