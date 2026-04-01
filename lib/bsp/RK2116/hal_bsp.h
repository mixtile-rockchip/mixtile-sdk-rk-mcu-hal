/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef __BSP_H__
#define __BSP_H__

#include "hal_base.h"
#include "hal_spinlock_id.h"

/***************************** MACRO Definition ******************************/

/***************************** Structure Definition **************************/
#ifdef HAL_ASRC_MODULE_ENABLED
extern struct HAL_ASRC_DEV g_asrc0Dev;
extern struct HAL_ASRC_DEV g_asrc1Dev;
extern struct HAL_ASRC_DEV g_asrc2Dev;
extern struct HAL_ASRC_DEV g_asrc3Dev;
extern struct HAL_ASRC_DEV g_asrc4Dev;
extern struct HAL_ASRC_DEV g_asrc5Dev;
extern struct HAL_ASRC_DEV g_asrc6Dev;
extern struct HAL_ASRC_DEV g_asrc7Dev;
#endif

#ifdef HAL_FLEXBUS_MODULE_ENABLED
extern const struct HAL_FLEXBUS_DEV g_flexbusDev;
#ifdef HAL_FLEXBUS_ADC_MODULE_ENABLED
extern const struct HAL_FLEXBUS_ADC_DEV g_flexbusADCDev;
#endif
#ifdef HAL_FLEXBUS_I2C_MODULE_ENABLED
extern const struct HAL_FLEXBUS_I2C_DEV g_flexbusI2CDev;
#endif
#ifdef HAL_FLEXBUS_I2S_MODULE_ENABLED
extern const struct HAL_FLEXBUS_I2S_DEV g_flexbusI2SDev;
#endif
#endif

#ifdef HAL_CAN_MODULE_ENABLED
extern const struct HAL_CAN_DEV g_can0Dev;
#endif

#ifdef HAL_FSPI_MODULE_ENABLED
extern struct HAL_FSPI_HOST g_fspi0Dev;
#endif

#ifdef HAL_GMAC_MODULE_ENABLED
extern const struct HAL_GMAC_DEV g_gmac0Dev;
#endif

#ifdef HAL_HCD_MODULE_ENABLED
extern const struct HAL_USB_DEV g_usbotgh0Dev;
#endif

#ifdef HAL_I2C_MODULE_ENABLED
extern const struct HAL_I2C_DEV g_i2c1Dev;
extern const struct HAL_I2C_DEV g_i2c2Dev;
extern const struct HAL_I2C_DEV g_i2c3Dev;
extern const struct HAL_I2C_DEV g_i2c4Dev;
extern const struct HAL_I2C_DEV g_i2c5Dev;
extern const struct HAL_I2C_DEV g_i2c6Dev;
#endif

#ifdef HAL_ICC_MODULE_ENABLED
extern const struct HAL_ICC_DEV g_iccDev[];
#endif

#ifdef HAL_PCD_MODULE_ENABLED
extern const struct HAL_USB_DEV g_usbdDev;
#endif

#ifdef HAL_PDM_MODULE_ENABLED
extern struct HAL_PDM_DEV g_pdm0Dev;
#endif

#ifdef HAL_PWM_MODULE_ENABLED
extern const struct HAL_PWM_DEV g_pwm0Dev;
extern const struct HAL_PWM_DEV g_pwm1Dev;
#endif

#if defined(HAL_RKDMA_MODULE_ENABLED) && defined(HAL_MCU_CORE)
extern const struct HAL_RKDMA_DEV g_rkdma0Dev;
extern const struct HAL_RKDMA_DEV g_rkdma1Dev;
#endif

#ifdef HAL_SAI_MODULE_ENABLED
extern struct HAL_SAI_DEV g_sai0Dev;
extern struct HAL_SAI_DEV g_sai1Dev;
extern struct HAL_SAI_DEV g_sai2Dev;
extern struct HAL_SAI_DEV g_sai3Dev;
extern struct HAL_SAI_DEV g_sai4Dev;
extern struct HAL_SAI_DEV g_sai5Dev;
extern struct HAL_SAI_DEV g_sai6Dev;
extern struct HAL_SAI_DEV g_sai7Dev;
#endif

#ifdef HAL_SPDIFRX_MODULE_ENABLED
extern struct HAL_SPDIFRX_DEV g_spdifrx0Dev;
#endif

#ifdef HAL_SPDIFTX_MODULE_ENABLED
extern struct HAL_SPDIFTX_DEV g_spdiftx0Dev;
#endif

#ifdef HAL_SPI_MODULE_ENABLED
extern const struct HAL_SPI_DEV g_spi1Dev;
extern const struct HAL_SPI_DEV g_spi2Dev;
#endif

#ifdef HAL_TRNG_MODULE_ENABLED
extern const struct HAL_TRNG_DEV g_trngnsDev;
extern const struct HAL_TRNG_DEV g_trngsDev;
#endif

#ifdef HAL_UART_MODULE_ENABLED
extern const struct HAL_UART_DEV g_uart0Dev;
extern const struct HAL_UART_DEV g_uart1Dev;
extern const struct HAL_UART_DEV g_uart2Dev;
extern const struct HAL_UART_DEV g_uart3Dev;
#endif

/***************************** Function Declare ******************************/
void BSP_Init(void);
void BSP_SetLoaderFlag(void);

#endif
