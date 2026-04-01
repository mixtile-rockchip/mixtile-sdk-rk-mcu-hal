/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2023 Rockchip Electronics Co., Ltd.
 */

#ifndef __BSP_H__
#define __BSP_H__

#include "hal_base.h"

/***************************** MACRO Definition ******************************/

/***************************** Structure Definition **************************/

#ifdef HAL_CAN_MODULE_ENABLED
extern const struct HAL_CAN_DEV g_can0Dev;
extern const struct HAL_CAN_DEV g_can1Dev;
#endif

#ifdef HAL_EDPTX_MODULE_ENABLED
extern const struct HAL_EDPTX_DEV g_edptx0Dev;
#endif

#ifdef HAL_DSMC_HOST_MODULE_ENABLED
extern struct HAL_DSMC_HOST g_dsmcHostDev;
#endif

#ifdef HAL_FLEXBUS_MODULE_ENABLED
extern const struct HAL_FLEXBUS_DEV g_flexbusDev;
#ifdef HAL_FLEXBUS_ADC_MODULE_ENABLED
extern const struct HAL_FLEXBUS_ADC_DEV g_flexbusADCDev;
#endif
#endif

#ifdef HAL_GMAC_MODULE_ENABLED
extern const struct HAL_GMAC_DEV g_gmac0Dev;
extern const struct HAL_GMAC_DEV g_gmac1Dev;
#endif

#ifdef HAL_HDPTXPHY_MODULE_ENABLED
extern const struct HAL_HDPTXPHY_DEV g_hdptxphy0Dev;
#endif

#ifdef HAL_I2C_MODULE_ENABLED
extern const struct HAL_I2C_DEV g_i2c0Dev;
extern const struct HAL_I2C_DEV g_i2c1Dev;
extern const struct HAL_I2C_DEV g_i2c2Dev;
extern const struct HAL_I2C_DEV g_i2c3Dev;
extern const struct HAL_I2C_DEV g_i2c4Dev;
extern const struct HAL_I2C_DEV g_i2c5Dev;
extern const struct HAL_I2C_DEV g_i2c6Dev;
extern const struct HAL_I2C_DEV g_i2c7Dev;
extern const struct HAL_I2C_DEV g_i2c8Dev;
extern const struct HAL_I2C_DEV g_i2c9Dev;
#endif

#ifdef HAL_MIPI_DCPHY_MODULE_ENABLED
extern const struct HAL_MIPI_DCPHY_DEV g_mipi_dcphy0Dev;
#endif

#ifdef HAL_MIPI_DSI2_MODULE_ENABLED
extern const struct HAL_MIPI_DSI2_DEV g_dsi2_tx0Dev;
#endif

#ifdef HAL_PCIE_MODULE_ENABLED
extern struct HAL_PCIE_DEV g_pcie0Dev;
extern struct HAL_PCIE_DEV g_pcie1Dev;
#endif

#ifdef HAL_PDM_MODULE_ENABLED
extern struct HAL_PDM_DEV g_pdm0Dev;
#endif

#ifdef HAL_PL330_MODULE_ENABLED
extern struct HAL_PL330_DEV g_pl330Dev0;
extern struct HAL_PL330_DEV g_pl330Dev1;
extern struct HAL_PL330_DEV g_pl330Dev2;
#endif

#ifdef HAL_PWM_MODULE_ENABLED
extern const struct HAL_PWM_DEV g_pwm0Dev;
#if defined(HAL_AP_CORE) || defined(HAL_BUS_MCU_CORE)
extern const struct HAL_PWM_DEV g_pwm1Dev;
extern const struct HAL_PWM_DEV g_pwm2Dev;
#endif
#endif

#ifdef HAL_SPI_MODULE_ENABLED
extern const struct HAL_SPI_DEV g_spi0Dev;
extern const struct HAL_SPI_DEV g_spi1Dev;
extern const struct HAL_SPI_DEV g_spi2Dev;
extern const struct HAL_SPI_DEV g_spi3Dev;
extern const struct HAL_SPI_DEV g_spi4Dev;
#endif

#ifdef HAL_UART_MODULE_ENABLED
extern const struct HAL_UART_DEV g_uart0Dev;
extern const struct HAL_UART_DEV g_uart1Dev;
extern const struct HAL_UART_DEV g_uart2Dev;
extern const struct HAL_UART_DEV g_uart3Dev;
extern const struct HAL_UART_DEV g_uart4Dev;
extern const struct HAL_UART_DEV g_uart5Dev;
extern const struct HAL_UART_DEV g_uart6Dev;
extern const struct HAL_UART_DEV g_uart7Dev;
extern const struct HAL_UART_DEV g_uart8Dev;
extern const struct HAL_UART_DEV g_uart9Dev;
extern const struct HAL_UART_DEV g_uart10Dev;
extern const struct HAL_UART_DEV g_uart11Dev;
#endif

#ifdef HAL_VDMA_MODULE_ENABLED
extern struct HAL_VDMA_DEV g_vdma0Dev;
#endif

#ifdef HAL_VOP2_MODULE_ENABLED
extern const struct HAL_VOP2_DEV g_vop2Dev;
#endif

#ifdef HAL_TRNG_MODULE_ENABLED
extern const struct HAL_TRNG_DEV g_trngnsDev;
extern const struct HAL_TRNG_DEV g_trngsDev;
#endif

/***************************** Function Declare ******************************/
void BSP_Init(void);
void BSP_SetLoaderFlag(void);

#endif
