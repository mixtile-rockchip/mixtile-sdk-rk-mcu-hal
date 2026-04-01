/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef __SOC_H
#define __SOC_H
#ifdef __cplusplus
  extern "C" {
#endif

#include "hal_conf.h"
#ifdef HAL_MCU_CORE
#include "core_feature_base.h"
#endif

/* IO definitions (access restrictions to peripheral registers) */
#ifdef __cplusplus
  #define   __I     volatile             /*!< brief Defines 'read only' permissions */
#else
  #define   __I     volatile const       /*!< brief Defines 'read only' permissions */
#endif
#define     __O     volatile             /*!< brief Defines 'write only' permissions */
#define     __IO    volatile             /*!< brief Defines 'read / write' permissions */

/* ================================================================================ */
/* ================                    DMA REQ                      =============== */
/* ================================================================================ */
typedef enum {
    DMA0_REQ_SAI0_TX            = 0,
    DMA0_REQ_SAI0_RX            = 1,
    DMA0_REQ_SAI1_TX            = 2,
    DMA0_REQ_SAI1_RX            = 3,
    DMA0_REQ_SAI2_TX            = 4,
    DMA0_REQ_SAI2_RX            = 5,
    DMA0_REQ_SAI3_TX            = 6,
    DMA0_REQ_SAI3_RX            = 7,
    DMA0_REQ_SAI4_TX            = 8,
    DMA0_REQ_SAI4_RX            = 9,
    DMA0_REQ_SAI5_TX            = 10,
    DMA0_REQ_SAI5_RX            = 11,
    DMA0_REQ_SAI6_TX            = 12,
    DMA0_REQ_SAI6_RX            = 13,
    DMA0_REQ_SAI7_TX            = 14,
    DMA0_REQ_SAI7_RX            = 15,
    DMA0_REQ_PDM_RX             = 16,
    DMA0_REQ_SPDIF_TX           = 17,
    DMA0_REQ_SPDIF_RX           = 18,
    DMA0_REQ_I2C1_TX            = 19,
    DMA0_REQ_I2C1_RX            = 20,
    DMA0_REQ_I2C2_TX            = 21,
    DMA0_REQ_I2C2_RX            = 22,
    DMA0_REQ_I2C3_TX            = 23,
    DMA0_REQ_I2C3_RX            = 24,
    DMA0_REQ_UART0_TX           = 25,
    DMA0_REQ_UART0_RX           = 26,
    DMA0_REQ_UART1_TX           = 27,
    DMA0_REQ_UART1_RX           = 28,
    DMA0_REQ_SPI1_TX            = 29,
    DMA0_REQ_SPI1_RX            = 30,
    DMA0_REQ_MDMA0              = 31,
    DMA0_REQ_MDMA1              = 32,
    DMA0_REQ_MDMA2              = 33,
    DMA0_REQ_MDMA3              = 34,
    DMA0_REQ_MDMA4              = 35,

    DMA1_REQ_ASRC0_TX           = 0,
    DMA1_REQ_ASRC0_RX           = 1,
    DMA1_REQ_ASRC1_TX           = 2,
    DMA1_REQ_ASRC1_RX           = 3,
    DMA1_REQ_ASRC2_TX           = 4,
    DMA1_REQ_ASRC2_RX           = 5,
    DMA1_REQ_ASRC3_TX           = 6,
    DMA1_REQ_ASRC3_RX           = 7,
    DMA1_REQ_ASRC4_TX           = 8,
    DMA1_REQ_ASRC4_RX           = 9,
    DMA1_REQ_ASRC5_TX           = 10,
    DMA1_REQ_ASRC5_RX           = 11,
    DMA1_REQ_ASRC6_TX           = 12,
    DMA1_REQ_ASRC6_RX           = 13,
    DMA1_REQ_ASRC7_TX           = 14,
    DMA1_REQ_ASRC7_RX           = 15,
    DMA1_REQ_CAN_RX             = 16,
    DMA1_REQ_MDMA0              = 17,
    DMA1_REQ_I2C4_TX            = 18,
    DMA1_REQ_I2C4_RX            = 19,
    DMA1_REQ_I2C5_TX            = 20,
    DMA1_REQ_I2C5_RX            = 21,
    DMA1_REQ_I2C6_TX            = 22,
    DMA1_REQ_I2C6_RX            = 23,
    DMA1_REQ_UART2_TX           = 24,
    DMA1_REQ_UART2_RX           = 25,
    DMA1_REQ_UART3_TX           = 26,
    DMA1_REQ_UART3_RX           = 27,
    DMA1_REQ_SPI2_TX            = 28,
    DMA1_REQ_SPI2_RX            = 29,
    DMA1_REQ_PWM1_CH0           = 30,
    DMA1_REQ_PWM1_CH1           = 31,
    DMA1_REQ_PWM1_CH2           = 32,
    DMA1_REQ_MDMA1              = 33,
    DMA1_REQ_MDMA2              = 34,
    DMA1_REQ_MDMA3              = 35,
} DMA_REQ_Type;

#define DMA_CH_PER_DEV 36
#define DMA_CH_BASE(i) ((i) * DMA_CH_PER_DEV)

typedef enum {
    DMA0_CH_SAI0_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI0_TX,
    DMA0_CH_SAI0_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI0_RX,
    DMA0_CH_SAI1_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI1_TX,
    DMA0_CH_SAI1_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI1_RX,
    DMA0_CH_SAI2_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI2_TX,
    DMA0_CH_SAI2_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI2_RX,
    DMA0_CH_SAI3_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI3_TX,
    DMA0_CH_SAI3_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI3_RX,
    DMA0_CH_SAI4_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI4_TX,
    DMA0_CH_SAI4_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI4_RX,
    DMA0_CH_SAI5_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI5_TX,
    DMA0_CH_SAI5_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI5_RX,
    DMA0_CH_SAI6_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI6_TX,
    DMA0_CH_SAI6_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI6_RX,
    DMA0_CH_SAI7_TX              = DMA_CH_BASE(0) + DMA0_REQ_SAI7_TX,
    DMA0_CH_SAI7_RX              = DMA_CH_BASE(0) + DMA0_REQ_SAI7_RX,
    DMA0_CH_PDM_RX               = DMA_CH_BASE(0) + DMA0_REQ_PDM_RX,
    DMA0_CH_SPDIF_TX             = DMA_CH_BASE(0) + DMA0_REQ_SPDIF_TX,
    DMA0_CH_SPDIF_RX             = DMA_CH_BASE(0) + DMA0_REQ_SPDIF_RX,
    DMA0_CH_I2C1_TX              = DMA_CH_BASE(0) + DMA0_REQ_I2C1_TX,
    DMA0_CH_I2C1_RX              = DMA_CH_BASE(0) + DMA0_REQ_I2C1_RX,
    DMA0_CH_I2C2_TX              = DMA_CH_BASE(0) + DMA0_REQ_I2C2_TX,
    DMA0_CH_I2C2_RX              = DMA_CH_BASE(0) + DMA0_REQ_I2C2_RX,
    DMA0_CH_I2C3_TX              = DMA_CH_BASE(0) + DMA0_REQ_I2C3_TX,
    DMA0_CH_I2C3_RX              = DMA_CH_BASE(0) + DMA0_REQ_I2C3_RX,
    DMA0_CH_UART0_TX             = DMA_CH_BASE(0) + DMA0_REQ_UART0_TX,
    DMA0_CH_UART0_RX             = DMA_CH_BASE(0) + DMA0_REQ_UART0_RX,
    DMA0_CH_UART1_TX             = DMA_CH_BASE(0) + DMA0_REQ_UART1_TX,
    DMA0_CH_UART1_RX             = DMA_CH_BASE(0) + DMA0_REQ_UART1_RX,
    DMA0_CH_SPI1_TX              = DMA_CH_BASE(0) + DMA0_REQ_SPI1_TX,
    DMA0_CH_SPI1_RX              = DMA_CH_BASE(0) + DMA0_REQ_SPI1_RX,
    DMA0_CH_MDMA0                = DMA_CH_BASE(0) + DMA0_REQ_MDMA0,
    DMA0_CH_MDMA1                = DMA_CH_BASE(0) + DMA0_REQ_MDMA1,
    DMA0_CH_MDMA2                = DMA_CH_BASE(0) + DMA0_REQ_MDMA2,
    DMA0_CH_MDMA3                = DMA_CH_BASE(0) + DMA0_REQ_MDMA3,
    DMA0_CH_MDMA4                = DMA_CH_BASE(0) + DMA0_REQ_MDMA4,

    DMA1_CH_ASRC0_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC0_TX,
    DMA1_CH_ASRC0_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC0_RX,
    DMA1_CH_ASRC1_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC1_TX,
    DMA1_CH_ASRC1_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC1_RX,
    DMA1_CH_ASRC2_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC2_TX,
    DMA1_CH_ASRC2_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC2_RX,
    DMA1_CH_ASRC3_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC3_TX,
    DMA1_CH_ASRC3_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC3_RX,
    DMA1_CH_ASRC4_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC4_TX,
    DMA1_CH_ASRC4_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC4_RX,
    DMA1_CH_ASRC5_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC5_TX,
    DMA1_CH_ASRC5_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC5_RX,
    DMA1_CH_ASRC6_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC6_TX,
    DMA1_CH_ASRC6_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC6_RX,
    DMA1_CH_ASRC7_TX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC7_TX,
    DMA1_CH_ASRC7_RX             = DMA_CH_BASE(1) + DMA1_REQ_ASRC7_RX,
    DMA1_CH_CAN_RX               = DMA_CH_BASE(1) + DMA1_REQ_CAN_RX,
    DMA1_CH_MDMA0                = DMA_CH_BASE(1) + DMA1_REQ_MDMA0,
    DMA1_CH_I2C4_TX              = DMA_CH_BASE(1) + DMA1_REQ_I2C4_TX,
    DMA1_CH_I2C4_RX              = DMA_CH_BASE(1) + DMA1_REQ_I2C4_RX,
    DMA1_CH_I2C5_TX              = DMA_CH_BASE(1) + DMA1_REQ_I2C5_TX,
    DMA1_CH_I2C5_RX              = DMA_CH_BASE(1) + DMA1_REQ_I2C5_RX,
    DMA1_CH_I2C6_TX              = DMA_CH_BASE(1) + DMA1_REQ_I2C6_TX,
    DMA1_CH_I2C6_RX              = DMA_CH_BASE(1) + DMA1_REQ_I2C6_RX,
    DMA1_CH_UART2_TX             = DMA_CH_BASE(1) + DMA1_REQ_UART2_TX,
    DMA1_CH_UART2_RX             = DMA_CH_BASE(1) + DMA1_REQ_UART2_RX,
    DMA1_CH_UART3_TX             = DMA_CH_BASE(1) + DMA1_REQ_UART3_TX,
    DMA1_CH_UART3_RX             = DMA_CH_BASE(1) + DMA1_REQ_UART3_RX,
    DMA1_CH_SPI2_TX              = DMA_CH_BASE(1) + DMA1_REQ_SPI2_TX,
    DMA1_CH_SPI2_RX              = DMA_CH_BASE(1) + DMA1_REQ_SPI2_RX,
    DMA1_CH_PWM1_CH0             = DMA_CH_BASE(1) + DMA1_REQ_PWM1_CH0,
    DMA1_CH_PWM1_CH1             = DMA_CH_BASE(1) + DMA1_REQ_PWM1_CH1,
    DMA1_CH_PWM1_CH2             = DMA_CH_BASE(1) + DMA1_REQ_PWM1_CH2,
    DMA1_CH_MDMA1                = DMA_CH_BASE(1) + DMA1_REQ_MDMA1,
    DMA1_CH_MDMA2                = DMA_CH_BASE(1) + DMA1_REQ_MDMA2,
    DMA1_CH_MDMA3                = DMA_CH_BASE(1) + DMA1_REQ_MDMA3,

    DMA_CH_MAX,
} DMA_CHn_Type;

/* ================================================================================ */
/* ================                       IRQ                      ================ */
/* ================================================================================ */
#ifdef HAL_DSP_CORE
#define IRQn_OFFSET     19
#else
#define IRQn_OFFSET     0
#endif
typedef enum {
    SysTimerSW_S_IRQn           = 1,              /*!<  System Timer SW interrupt for both S mode in ECLIC */
    SysTimerSW_IRQn             = 3,              /*!<  System Timer SW interrupt for both M mode in ECLIC */
    SysTimer_S_IRQn             = 5,              /*!<  System Timer Interrupt for both S mode in ECLIC */
    SysTimer_IRQn               = 7,              /*!<  System Timer Interrupt for both M mode in ECLIC */
/* -------------------  Processor Interrupt Numbers  ------------------------------ */
    GPIO0_IRQn                  = 19 - IRQn_OFFSET,
    GPIO0_EXP1_IRQn             = 20 - IRQn_OFFSET,
    GPIO0_EXP2_IRQn             = 21 - IRQn_OFFSET,
    GPIO0_EXP3_IRQn             = 22 - IRQn_OFFSET,
    GPIO1_IRQn                  = 23 - IRQn_OFFSET,
    GPIO1_EXP1_IRQn             = 24 - IRQn_OFFSET,
    GPIO1_EXP2_IRQn             = 25 - IRQn_OFFSET,
    GPIO1_EXP3_IRQn             = 26 - IRQn_OFFSET,
    GPIO2_IRQn                  = 27 - IRQn_OFFSET,
    GPIO2_EXP1_IRQn             = 28 - IRQn_OFFSET,
    GPIO2_EXP2_IRQn             = 29 - IRQn_OFFSET,
    GPIO2_EXP3_IRQn             = 30 - IRQn_OFFSET,
    GPIO3_IRQn                  = 31 - IRQn_OFFSET,
    GPIO3_EXP1_IRQn             = 32 - IRQn_OFFSET,
    GPIO3_EXP2_IRQn             = 33 - IRQn_OFFSET,
    GPIO3_EXP3_IRQn             = 34 - IRQn_OFFSET,
    GPIO4_IRQn                  = 35 - IRQn_OFFSET,
    GPIO4_EXP1_IRQn             = 36 - IRQn_OFFSET,
    GPIO4_EXP2_IRQn             = 37 - IRQn_OFFSET,
    GPIO4_EXP3_IRQn             = 38 - IRQn_OFFSET,
    GPIO5_IRQn                  = 39 - IRQn_OFFSET,
    GPIO5_EXP1_IRQn             = 40 - IRQn_OFFSET,
    GPIO5_EXP2_IRQn             = 41 - IRQn_OFFSET,
    GPIO5_EXP3_IRQn             = 42 - IRQn_OFFSET,
    PWM0_CH0_IRQn               = 43 - IRQn_OFFSET,
    PWM0_CH1_IRQn               = 44 - IRQn_OFFSET,
    PWM0_CH2_IRQn               = 45 - IRQn_OFFSET,
    PWM0_CH3_IRQn               = 46 - IRQn_OFFSET,
    PWM1_CH0_IRQn               = 47 - IRQn_OFFSET,
    PWM1_CH1_IRQn               = 48 - IRQn_OFFSET,
    PWM1_CH2_IRQn               = 49 - IRQn_OFFSET,
    PWM1_CH3_IRQn               = 50 - IRQn_OFFSET,
    UART0_IRQn                  = 51 - IRQn_OFFSET,
    UART1_IRQn                  = 52 - IRQn_OFFSET,
    UART2_IRQn                  = 53 - IRQn_OFFSET,
    UART3_IRQn                  = 54 - IRQn_OFFSET,
    I2C1_IRQn                   = 55 - IRQn_OFFSET,
    I2C2_IRQn                   = 56 - IRQn_OFFSET,
    I2C3_IRQn                   = 57 - IRQn_OFFSET,
    I2C4_IRQn                   = 58 - IRQn_OFFSET,
    I2C5_IRQn                   = 59 - IRQn_OFFSET,
    I2C6_IRQn                   = 60 - IRQn_OFFSET,
    SPI1_IRQn                   = 61 - IRQn_OFFSET,
    SPI2_IRQn                   = 62 - IRQn_OFFSET,
    CAN_IRQn                    = 63 - IRQn_OFFSET,
    SAI0_IRQn                   = 64 - IRQn_OFFSET,
    SAI1_IRQn                   = 65 - IRQn_OFFSET,
    SAI2_IRQn                   = 66 - IRQn_OFFSET,
    SAI3_IRQn                   = 67 - IRQn_OFFSET,
    SAI4_IRQn                   = 68 - IRQn_OFFSET,
    SAI5_IRQn                   = 69 - IRQn_OFFSET,
    SAI6_IRQn                   = 70 - IRQn_OFFSET,
    SAI7_IRQn                   = 71 - IRQn_OFFSET,
    ASRC0_IRQn                  = 72 - IRQn_OFFSET,
    ASRC1_IRQn                  = 73 - IRQn_OFFSET,
    ASRC2_IRQn                  = 74 - IRQn_OFFSET,
    ASRC3_IRQn                  = 75 - IRQn_OFFSET,
    ASRC4_IRQn                  = 76 - IRQn_OFFSET,
    ASRC5_IRQn                  = 77 - IRQn_OFFSET,
    ASRC6_IRQn                  = 78 - IRQn_OFFSET,
    ASRC7_IRQn                  = 79 - IRQn_OFFSET,
    SPDIF_TX_IRQn               = 80 - IRQn_OFFSET,
    PDM_IRQn                    = 81 - IRQn_OFFSET,
    SPDIF_RX_IRQn               = 82 - IRQn_OFFSET,
    SARADC_IRQn                 = 83 - IRQn_OFFSET,
    TSADC_IRQn                  = 84 - IRQn_OFFSET,
    VOP_IRQn                    = 85 - IRQn_OFFSET,
    VOP_LB_INTR_IRQn            = 86 - IRQn_OFFSET,
    OTPC_NS_IRQn                = 88 - IRQn_OFFSET,
    OTPC_S_IRQn                 = 89 - IRQn_OFFSET,
    KEY_READER_IRQn             = 90 - IRQn_OFFSET,
    OTPC_MASK_IRQn              = 91 - IRQn_OFFSET,
    MAC_SBD_IRQn                = 92 - IRQn_OFFSET,
    MAC_SBD_TX_IRQn             = 93 - IRQn_OFFSET,
    MAC_SBD_RX_IRQn             = 94 - IRQn_OFFSET,
    MAC_PMT_IRQn                = 95 - IRQn_OFFSET,
    MAC_MCGR_REQ_IRQn           = 96 - IRQn_OFFSET,
    OTG_IRQn                    = 97 - IRQn_OFFSET,
    OTG_BVALID_IRQn             = 98 - IRQn_OFFSET,
    OTG_ID_IRQn                 = 99 - IRQn_OFFSET,
    OTG_LINESTATE_IRQn          = 100 - IRQn_OFFSET,
    OTG_DISCONNECT_IRQn         = 101 - IRQn_OFFSET,
    OTG_VBUSVALID_IRQn          = 102 - IRQn_OFFSET,
    I2C2APB_IRQn                = 103 - IRQn_OFFSET,
    SPI2APB0_IRQn               = 104 - IRQn_OFFSET,
    FSPI_IRQn                   = 105 - IRQn_OFFSET,
    SDMMC_IRQn                  = 106 - IRQn_OFFSET,
    TIMER0_IRQn                 = 107 - IRQn_OFFSET,
    TIMER1_IRQn                 = 108 - IRQn_OFFSET,
    TIMER2_IRQn                 = 109 - IRQn_OFFSET,
    TIMER3_IRQn                 = 110 - IRQn_OFFSET,
    TIMER4_IRQn                 = 111 - IRQn_OFFSET,
    TIMER5_IRQn                 = 112 - IRQn_OFFSET,
    TIMER6_IRQn                 = 113 - IRQn_OFFSET,
    TIMER7_IRQn                 = 114 - IRQn_OFFSET,
    TIMER8_IRQn                 = 115 - IRQn_OFFSET,
    TIMER9_IRQn                 = 116 - IRQn_OFFSET,
    TIMER10_IRQn                = 117 - IRQn_OFFSET,
    TIMER11_IRQn                = 118 - IRQn_OFFSET,
    HPTIMER_IRQn                = 119 - IRQn_OFFSET,
    MCU_WDT_IRQn                = 120 - IRQn_OFFSET,
    MCU_WDT_RSTN_IRQn           = 121 - IRQn_OFFSET,
    DSP0_WDT_IRQn               = 122 - IRQn_OFFSET,
    DSP0_WDT_RSTN_IRQn          = 123 - IRQn_OFFSET,
    DSP1_WDT_IRQn               = 124 - IRQn_OFFSET,
    DSP1_WDT_RSTN_IRQn          = 125 - IRQn_OFFSET,
    DSP0_ERR_IRQn               = 126 - IRQn_OFFSET,
    DSP1_ERR_IRQn               = 127 - IRQn_OFFSET,
    CRYPTO_IRQn                 = 128 - IRQn_OFFSET,
    CRYPTO_KLAD_IRQn            = 129 - IRQn_OFFSET,
    CRYPTO_SC_IRQn              = 130 - IRQn_OFFSET,
    NS_TRNG_IRQn                = 131 - IRQn_OFFSET,
    S_TRNG_IRQn                 = 132 - IRQn_OFFSET,
    SPI2APB1_IRQn               = 133 - IRQn_OFFSET,
    CEC_INT_IRQn                = 136 - IRQn_OFFSET,
    CEC_WAKE_IRQn               = 137 - IRQn_OFFSET,
    DSMC_IRQn                   = 138 - IRQn_OFFSET,
    PMU_IRQn                    = 139 - IRQn_OFFSET,
    NPOR_POWERGOOD_IRQn         = 140 - IRQn_OFFSET,
    MBOX0_AP_IRQn               = 141 - IRQn_OFFSET,
    MBOX1_AP_IRQn               = 142 - IRQn_OFFSET,
    MBOX2_AP_IRQn               = 143 - IRQn_OFFSET,
    MBOX3_AP_IRQn               = 144 - IRQn_OFFSET,
    MBOX4_AP_IRQn               = 145 - IRQn_OFFSET,
    MBOX5_AP_IRQn               = 146 - IRQn_OFFSET,
    MBOX6_AP_IRQn               = 147 - IRQn_OFFSET,
    MBOX7_AP_IRQn               = 148 - IRQn_OFFSET,
    MBOX8_AP_IRQn               = 149 - IRQn_OFFSET,
    MBOX9_AP_IRQn               = 150 - IRQn_OFFSET,
    MBOX10_AP_IRQn              = 151 - IRQn_OFFSET,
    MBOX11_AP_IRQn              = 152 - IRQn_OFFSET,
    MBOX12_AP_IRQn              = 153 - IRQn_OFFSET,
    MBOX13_AP_IRQn              = 154 - IRQn_OFFSET,
    MBOX14_AP_IRQn              = 155 - IRQn_OFFSET,
    MBOX15_AP_IRQn              = 156 - IRQn_OFFSET,
    MBOX0_BB_IRQn               = 157 - IRQn_OFFSET,
    MBOX1_BB_IRQn               = 158 - IRQn_OFFSET,
    MBOX2_BB_IRQn               = 159 - IRQn_OFFSET,
    MBOX3_BB_IRQn               = 160 - IRQn_OFFSET,
    MBOX4_BB_IRQn               = 161 - IRQn_OFFSET,
    MBOX5_BB_IRQn               = 162 - IRQn_OFFSET,
    MBOX6_BB_IRQn               = 163 - IRQn_OFFSET,
    MBOX7_BB_IRQn               = 164 - IRQn_OFFSET,
    MBOX8_BB_IRQn               = 165 - IRQn_OFFSET,
    MBOX9_BB_IRQn               = 166 - IRQn_OFFSET,
    MBOX10_BB_IRQn              = 167 - IRQn_OFFSET,
    MBOX11_BB_IRQn              = 168 - IRQn_OFFSET,
    MBOX12_BB_IRQn              = 169 - IRQn_OFFSET,
    MBOX13_BB_IRQn              = 170 - IRQn_OFFSET,
    MBOX14_BB_IRQn              = 171 - IRQn_OFFSET,
    MBOX15_BB_IRQn              = 172 - IRQn_OFFSET,
    FLEXBUS_HS_IRQn             = 173 - IRQn_OFFSET,
    FLEXBUS_LS_CH0_IRQn         = 174 - IRQn_OFFSET,
    FLEXBUS_LS_CH1_IRQn         = 175 - IRQn_OFFSET,
    FLEXBUS_LS_CH2_IRQn         = 176 - IRQn_OFFSET,
    FLEXBUS_LS_CH3_IRQn         = 177 - IRQn_OFFSET,
    HDMI_HPD_IRQn               = 178 - IRQn_OFFSET,
    GPIO_PULSE_INT_IRQn         = 179 - IRQn_OFFSET,
    DMAC0_COM_IRQn              = 180 - IRQn_OFFSET,
    DMAC0_LCH_IRQn              = 181 - IRQn_OFFSET,
    DMAC1_COM_IRQn              = 182 - IRQn_OFFSET,
    DMAC1_LCH_IRQn              = 183 - IRQn_OFFSET,
    /* DSP ONLY */
    DMAC0_LCH0_IRQn             = 165,
    DMAC0_LCH1_IRQn             = 166,
    DMAC0_LCH2_IRQn             = 167,
    DMAC0_LCH3_IRQn             = 168,
    DMAC0_LCH4_IRQn             = 169,
    DMAC0_LCH5_IRQn             = 170,
    DMAC0_LCH6_IRQn             = 171,
    DMAC0_LCH7_IRQn             = 172,
    DMAC0_LCH8_IRQn             = 173,
    DMAC0_LCH9_IRQn             = 174,
    DMAC0_LCH10_IRQn            = 175,
    DMAC0_LCH11_IRQn            = 176,
    DMAC0_LCH12_IRQn            = 177,
    DMAC0_LCH13_IRQn            = 178,
    DMAC0_LCH14_IRQn            = 179,
    DMAC0_LCH15_IRQn            = 180,
    DMAC0_LCH16_IRQn            = 181,
    DMAC0_LCH17_IRQn            = 182,
    DMAC0_LCH18_IRQn            = 183,
    DMAC0_LCH19_IRQn            = 184,
    DMAC0_LCH20_IRQn            = 185,
    DMAC0_LCH21_IRQn            = 186,
    DMAC0_LCH22_IRQn            = 187,
    DMAC0_LCH23_IRQn            = 188,
    DMAC0_LCH24_IRQn            = 189,
    DMAC0_LCH25_IRQn            = 190,
    DMAC0_LCH26_IRQn            = 191,
    DMAC0_LCH27_IRQn            = 192,
    DMAC0_LCH28_IRQn            = 193,
    DMAC0_LCH29_IRQn            = 194,
    DMAC0_LCH30_IRQn            = 195,
    DMAC0_LCH31_IRQn            = 196,
    DMAC0_LCH32_IRQn            = 197,
    DMAC0_LCH33_IRQn            = 198,
    DMAC0_LCH34_IRQn            = 199,
    DMAC0_LCH35_IRQn            = 200,
    DMAC1_LCH0_IRQn             = 201,
    DMAC1_LCH1_IRQn             = 202,
    DMAC1_LCH2_IRQn             = 203,
    DMAC1_LCH3_IRQn             = 204,
    DMAC1_LCH4_IRQn             = 205,
    DMAC1_LCH5_IRQn             = 206,
    DMAC1_LCH6_IRQn             = 207,
    DMAC1_LCH7_IRQn             = 208,
    DMAC1_LCH8_IRQn             = 209,
    DMAC1_LCH9_IRQn             = 210,
    DMAC1_LCH10_IRQn            = 211,
    DMAC1_LCH11_IRQn            = 212,
    DMAC1_LCH12_IRQn            = 213,
    DMAC1_LCH13_IRQn            = 214,
    DMAC1_LCH14_IRQn            = 215,
    DMAC1_LCH15_IRQn            = 216,
    DMAC1_LCH16_IRQn            = 217,
    DMAC1_LCH17_IRQn            = 218,
    DMAC1_LCH18_IRQn            = 219,
    DMAC1_LCH19_IRQn            = 220,
    DMAC1_LCH20_IRQn            = 221,
    DMAC1_LCH21_IRQn            = 222,
    DMAC1_LCH22_IRQn            = 223,
    DMAC1_LCH23_IRQn            = 224,
    DMAC1_LCH24_IRQn            = 225,
    DMAC1_LCH25_IRQn            = 226,
    DMAC1_LCH26_IRQn            = 227,
    DMAC1_LCH27_IRQn            = 228,
    DMAC1_LCH28_IRQn            = 229,
    DMAC1_LCH29_IRQn            = 230,
    DMAC1_LCH30_IRQn            = 231,
    DMAC1_LCH31_IRQn            = 232,
    DMAC1_LCH32_IRQn            = 233,
    DMAC1_LCH33_IRQn            = 234,
    DMAC1_LCH34_IRQn            = 235,
    DMAC1_LCH35_IRQn            = 236,
#ifdef HAL_DSP_CORE
    NUM_INTERRUPTS              = DMAC1_LCH35_IRQn,
#else
    NUM_INTERRUPTS              = DMAC1_LCH_IRQn,
#endif
} IRQn_Type;
/* ================================================================================ */
/* ================      Processor and Core Peripheral Section     ================ */
/* ================================================================================ */
#ifdef HAL_MCU_CORE
#define __RISC_V
#endif

#ifndef __ASSEMBLY__
#include "cmsis_compiler.h"               /* CMSIS compiler specific defines */
#include "system_rk2116.h"
#endif /* __ASSEMBLY__ */
#include "rk2116.h"
#include "rk2116_cru.h"
#include "rk2116_icc.h"
#include "rk2116_usb.h"                   /* USB peripheral */

extern uint32_t g_oscRate;
#define PLL_INPUT_OSC_RATE        g_oscRate  /* freqency of OSC */

/* SOC_TIMER_FREQ can selec by CLKSRC, 1: use core clk, 0: use oscillator */
#define SOC_TIMER_FREQ                  (PLL_INPUT_OSC_RATE * 2)

#ifdef __RISC_V
#define __TEE_PRESENT                   1
#define __ECLIC_PRESENT                 1                     /*!< Set to 1 if ECLIC is present */
#ifndef __ECLIC_RAM_VECTOR
#define __ECLIC_RAM_VECTOR              0                     /*!< TODO: not yet supported, set to 1 if you want your vector table located in RAM*/
#endif
#define __ECLIC_BASEADDR                0x42020000UL          /*!< Set to ECLIC baseaddr */
#define __ECLIC_INTCTLBITS              4                     /*!< Set to 1 - 8, the number of hardware bits are actually implemented in the clicintctl registers. */
#define __ECLIC_INTNUM                  NUM_INTERRUPTS        /*!< Set to 1 - 1024, total interrupt number of ECLIC Unit */
#define ECLIC_NON_VECTOR_INTERRUPT      0x0                   /*!< Non-Vector Interrupt Mode of ECLIC */
#define ECLIC_VECTOR_INTERRUPT          0x1                   /*!< Vector Interrupt Mode of ECLIC */

#define __SYSTIMER_PRESENT              1                     /*!< Set to 1 if System Timer is present */
#define __SYSTIMER_BASEADDR             0x42030000UL          /*!< Set to SysTimer baseaddr */

#define CACHE_LINE_SHIFT                (5U)
#define CACHE_LINE_SIZE                 (0x1U << CACHE_LINE_SHIFT)
#define CACHE_LINE_ADDR_MASK            (0xFFFFFFFFU << CACHE_LINE_SHIFT)
#define __ICACHE_PRESENT                1
#define __DCACHE_PRESENT                1
#define __CCM_PRESENT                   1
#define __Vendor_SysTickConfig          0

#define __DSP_PRESENT                   1
#define __FPU_PRESENT                   2

#define INTLEVEL                        1
#define INTPRIORITY                     0

#ifdef RISCV_SMODE
#define CFG_PMP_ENTRY_NUM               8
#define __SPMP_PRESENT                  1
#define __SPMP_ENTRY_NUM                CFG_PMP_ENTRY_NUM
#define __SMPU_PRESENT                  1
#define __SSTC_PRESENT                  1
#endif

#include "nmsis_core.h"
#endif

/****************************************************************************************/
/*                                                                                      */
/*                               Register Bitmap Section                                */
/*                                                                                      */
/****************************************************************************************/
/******************************************CRU*******************************************/
#define CLK_N310           ACLK_BUS
#define CLK_PKA_CRYPTO     CLK_CORE_CRYPTO
#define CRU_CLK_USE_CON_BANK
#define CLK64(mux, div) ((((mux) & 0xffffffffULL) << 32) | ((div) & 0xffffffffULL))

#ifndef __ASSEMBLY__
typedef enum CLOCK_Name {
    CLK_INVALID = 0U,
    PLL_GPLL,
    PLL_VPLL0,
    PLL_VPLL1,

    CLK_INT_COM_50M  = CLK64(CLK_INT_COMMON_MATRIX_50M_SEL, CLK_INT_COMMON_MATRIX_50M_DIV),
    CLK_INT_COM_100M = CLK64(CLK_INT_COMMON_MATRIX_100M_SEL, CLK_INT_COMMON_MATRIX_100M_DIV),
    CLK_INT_COM_150M = CLK64(CLK_INT_COMMON_MATRIX_150M_SEL, CLK_INT_COMMON_MATRIX_150M_DIV),
    CLK_INT_COM_200M = CLK64(CLK_INT_COMMON_MATRIX_200M_SEL, CLK_INT_COMMON_MATRIX_200M_DIV),

    /* dsp */
    CLK_DSP_SRC = CLK64(CLK_DSP_SRC_PRE_SEL, CLK_DSP_SRC_PRE_DIV),
    CLK_DSP     = CLK64(CLK_DSP_SRC_PVTMUX_SEL, 0U),
    PCLK_DSP    = CLK64(PCLK_DSP_ROOT_SEL, 0U),

    /* dsmc */
    CLK_DSMC = CLK64(CLK_DSMC_SEL, CLK_DSMC_DIV),

    /* wdt */
    TCLK_WDT0 = CLK64(TCLK_WDT0_SEL, TCLK_WDT0_DIV),
    TCLK_WDT1 = CLK64(TCLK_WDT1_SEL, TCLK_WDT1_DIV),
    TCLK_WDT2 = CLK64(TCLK_WDT2_SEL, TCLK_WDT2_DIV),

    /* cpu n320 */
    SSTCLK_N320 = CLK64(0U, SSTCLK_N320_DIV),

    /* bus */
    ACLK_BUS        = CLK64(ACLK_BUS_ROOT_SEL, ACLK_BUS_ROOT_DIV),
    HCLK_BUS        = CLK64(HCLK_BUS_SRC_SEL, 0U),
    CLK_FLEXBUS_TX  = CLK64(CLK_FLEXBUS_TX_SEL, CLK_FLEXBUS_TX_DIV),
    CLK_FLEXBUS_LS0 = CLK64(CLK_FLEXBUS_LS0_SEL, CLK_FLEXBUS_LS0_DIV),
    CLK_FLEXBUS_LS1 = CLK64(CLK_FLEXBUS_LS1_SEL, CLK_FLEXBUS_LS1_DIV),
    ACLK_PERIA      = CLK64(ACLK_PERIA_ROOT_SEL, ACLK_PERIA_ROOT_DIV),
    HCLK_PERIA      = CLK64(HCLK_PERIA_SRC_SEL, 0U),
    ACLK_PERIB      = CLK64(ACLK_PERIB_ROOT_SEL, ACLK_PERIB_ROOT_DIV),
    HCLK_PERIB      = CLK64(HCLK_PERIB_SRC_SEL, 0U),

    DCLK_VOP = CLK64(DCLK_VOP_SEL, DCLK_VOP_DIV),

    CLK_RKTIMER0_CH0 = CLK64(CLK_RKTIMER0_CH0_SEL, 0U),
    CLK_RKTIMER0_CH1 = CLK64(CLK_RKTIMER0_CH1_SEL, 0U),
    CLK_RKTIMER0_CH2 = CLK64(CLK_RKTIMER0_CH2_SEL, 0U),
    CLK_RKTIMER0_CH3 = CLK64(CLK_RKTIMER0_CH3_SEL, 0U),
    CLK_RKTIMER1_CH0 = CLK64(CLK_RKTIMER1_CH0_SEL, 0U),
    CLK_RKTIMER1_CH1 = CLK64(CLK_RKTIMER1_CH1_SEL, 0U),
    CLK_RKTIMER1_CH2 = CLK64(CLK_RKTIMER1_CH2_SEL, 0U),
    CLK_RKTIMER1_CH3 = CLK64(CLK_RKTIMER1_CH3_SEL, 0U),

    CLK_TSADC      = CLK64(0U, CLK_TSADC_DIV),
    CLK_TSADC_TSEN = CLK64(0U, CLK_TSADC_TSEN_DIV),
    CLK_SARADC     = CLK64(CLK_SARADC_SEL, CLK_SARADC_DIV),

    CLK_INT_VOICE0   = CLK64(0U, CLK_INT_VOICE_MATRIX0_DIV),
    CLK_INT_VOICE1   = CLK64(0U, CLK_INT_VOICE_MATRIX1_DIV),
    CLK_INT_VOICE2   = CLK64(0U, CLK_INT_VOICE_MATRIX2_DIV),
    CLK_FRAC_UART0   = CLK64(CLK_FRAC_UART_MATRIX0_MUX_SEL, CLK_FRAC_UART_MATRIX0_DIV),
    CLK_FRAC_UART1   = CLK64(CLK_FRAC_UART_MATRIX1_MUX_SEL, CLK_FRAC_UART_MATRIX1_DIV),
    CLK_FRAC_VOICE0  = CLK64(CLK_FRAC_VOICE_MATRIX0_MUX_SEL, CLK_FRAC_VOICE_MATRIX0_DIV),
    CLK_FRAC_VOICE1  = CLK64(CLK_FRAC_VOICE_MATRIX1_MUX_SEL, CLK_FRAC_VOICE_MATRIX1_DIV),
    CLK_FRAC_VOICE2  = CLK64(CLK_FRAC_VOICE_MATRIX2_MUX_SEL, CLK_FRAC_VOICE_MATRIX2_DIV),
    CLK_FRAC_COMMON0 = CLK64(CLK_FRAC_COMMON_MATRIX0_MUX_SEL, CLK_FRAC_COMMON_MATRIX0_DIV),

    SCLK_SAI0     = CLK64(SCLK_SAI0_SEL, 0U),
    MCLK_OUT_SAI0 = CLK64(MCLK_OUT_SAI0_SEL, MCLK_OUT_SAI0_DIV),
    SCLK_SAI1     = CLK64(SCLK_SAI1_SEL, 0U),
    MCLK_OUT_SAI1 = CLK64(MCLK_OUT_SAI1_SEL, MCLK_OUT_SAI1_DIV),
    SCLK_SAI2     = CLK64(SCLK_SAI2_SEL, 0U),
    MCLK_OUT_SAI2 = CLK64(MCLK_OUT_SAI2_SEL, MCLK_OUT_SAI2_DIV),
    SCLK_SAI3     = CLK64(SCLK_SAI3_SEL, 0U),
    MCLK_OUT_SAI3 = CLK64(MCLK_OUT_SAI3_SEL, MCLK_OUT_SAI3_DIV),
    SCLK_SAI4     = CLK64(SCLK_SAI4_SEL, 0U),
    MCLK_OUT_SAI4 = CLK64(MCLK_OUT_SAI4_SEL, MCLK_OUT_SAI4_DIV),
    SCLK_SAI5     = CLK64(SCLK_SAI5_SEL, 0U),
    MCLK_OUT_SAI5 = CLK64(MCLK_OUT_SAI5_SEL, MCLK_OUT_SAI5_DIV),
    SCLK_SAI6     = CLK64(SCLK_SAI6_SEL, 0U),
    MCLK_OUT_SAI6 = CLK64(MCLK_OUT_SAI6_SEL, MCLK_OUT_SAI6_DIV),
    SCLK_SAI7     = CLK64(SCLK_SAI7_SEL, 0U),
    MCLK_OUT_SAI7 = CLK64(MCLK_OUT_SAI7_SEL, MCLK_OUT_SAI7_DIV),
    MCLK_PDM      = CLK64(MCLK_PDM_SEL, MCLK_PDM_DIV),
    CLKOUT_PDM    = CLK64(CLKOUT_PDM_SEL, CLKOUT_PDM_DIV),
    MCLK_SPDIFRX  = CLK64(MCLK_SPDIFRX_SEL, MCLK_SPDIFRX_DIV),
    MCLK_SPDIFTX  = CLK64(MCLK_SPDIFTX_SEL, MCLK_SPDIFTX_DIV),

    CLK_ASRC_ROOT  = CLK64(CLK_ASRC_ROOT_SEL, CLK_ASRC_ROOT_DIV),
    MCLK_ASRC0     = CLK64(MCLK_ASRC0_SEL, 0U),
    LRCK_ASRC0_SRC = CLK64(LRCK_ASRC0_SRC_SEL, 0U),
    LRCK_ASRC0_DST = CLK64(LRCK_ASRC0_DST_SEL, 0U),
    MCLK_ASRC1     = CLK64(MCLK_ASRC1_SEL, 0U),
    LRCK_ASRC1_SRC = CLK64(LRCK_ASRC1_SRC_SEL, 0U),
    LRCK_ASRC1_DST = CLK64(LRCK_ASRC1_DST_SEL, 0U),
    MCLK_ASRC2     = CLK64(MCLK_ASRC2_SEL, 0U),
    LRCK_ASRC2_SRC = CLK64(LRCK_ASRC2_SRC_SEL, 0U),
    LRCK_ASRC2_DST = CLK64(LRCK_ASRC2_DST_SEL, 0U),
    MCLK_ASRC3     = CLK64(MCLK_ASRC3_SEL, 0U),
    LRCK_ASRC3_SRC = CLK64(LRCK_ASRC3_SRC_SEL, 0U),
    LRCK_ASRC3_DST = CLK64(LRCK_ASRC3_DST_SEL, 0U),
    LRCK_ASRC4_SRC = CLK64(LRCK_ASRC4_SRC_SEL, 0U),
    LRCK_ASRC4_DST = CLK64(LRCK_ASRC4_DST_SEL, 0U),
    LRCK_ASRC5_SRC = CLK64(LRCK_ASRC5_SRC_SEL, 0U),
    LRCK_ASRC5_DST = CLK64(LRCK_ASRC5_DST_SEL, 0U),
    LRCK_ASRC6_SRC = CLK64(LRCK_ASRC6_SRC_SEL, 0U),
    LRCK_ASRC6_DST = CLK64(LRCK_ASRC6_DST_SEL, 0U),
    LRCK_ASRC7_SRC = CLK64(LRCK_ASRC7_SRC_SEL, 0U),
    LRCK_ASRC7_DST = CLK64(LRCK_ASRC7_DST_SEL, 0U),

    /* mmc */
    CCLK_SDMMC = CLK64(CCLK_SRC_SDMMC_SEL, CCLK_SRC_SDMMC_DIV),
    SCLK_SFC   = CLK64(SCLK_SFC_SEL, SCLK_SFC_DIV),

    CLK_UART0 = CLK64(SCLK_UART0_SEL, SCLK_UART0_DIV),
    CLK_UART1 = CLK64(SCLK_UART1_SEL, SCLK_UART1_DIV),
    CLK_UART2 = CLK64(SCLK_UART2_SEL, SCLK_UART2_DIV),
    CLK_UART3 = CLK64(SCLK_UART3_SEL, SCLK_UART3_DIV),

    CLK_SPI1 = CLK64(CLK_SPI1_SEL, 0U),
    CLK_SPI2 = CLK64(CLK_SPI2_SEL, 0U),

    CLK_I2C1 = CLK64(CLK_I2C1_SEL, 0U),
    CLK_I2C2 = CLK64(CLK_I2C2_SEL, 0U),
    CLK_I2C3 = CLK64(CLK_I2C3_SEL, 0U),
    CLK_I2C4 = CLK64(CLK_I2C4_SEL, 0U),
    CLK_I2C5 = CLK64(CLK_I2C5_SEL, 0U),
    CLK_I2C6 = CLK64(CLK_I2C6_SEL, 0U),

    DBCLK_GPIO1 = CLK64(DBCLK_GPIO1_SEL, 0U),
    DBCLK_GPIO2 = CLK64(DBCLK_GPIO2_SEL, 0U),
    DBCLK_GPIO3 = CLK64(DBCLK_GPIO3_SEL, 0U),
    DBCLK_GPIO4 = CLK64(DBCLK_GPIO4_SEL, 0U),
    DBCLK_GPIO5 = CLK64(DBCLK_GPIO5_SEL, 0U),

    CLK_CAN = CLK64(CLK_CAN_SEL, CLK_CAN_DIV),

    /* mac */
    CLK_MAC_ROOT     = CLK64(0U, CLK_MAC_ROOT_DIV),
    CLK_MAC_PTP_ROOT = CLK64(CLK_MAC_PTP_ROOT_SEL, CLK_MAC_PTP_ROOT_DIV),

    CLK_PWM1             = CLK64(CLK_PWM1_SEL, 0U),
    CLK_FREQ_PWM1_SAI    = CLK64(CLK_FREQ_PWM1_SAI_SEL, 0U),
    CLK_FREQ_PWM1        = CLK64(CLK_FREQ_PWM1_SEL, 0U),
    CLK_COUNTER_PWM1_SAI = CLK64(CLK_COUNTER_PWM1_SAI_SEL, 0U),
    CLK_COUNTER_PWM1     = CLK64(CLK_COUNTER_PWM1_SEL, 0U),

    /* pmu */
    PCLK_PMU           = CLK64(PCLK_PMU_SRC_SEL, 0U),
    CLK_PWM0           = CLK64(CLK_PWM0_SEL, 0U),
    CLK_MAC_OUT        = CLK64(0U, CLK_MAC_OUT_DIV),
    CLK_HPTIMER        = CLK64(CLK_HPTIMER_SEL, 0U),
    DBCLK_GPIO0        = CLK64(DBCLK_GPIO0_SEL, 0U),
    CLK_REF_OUT        = CLK64(CLK_REF_OUT_SEL, CLK_REF_OUT_DIV),
    CLK_REF_USBPHY_PLL = CLK64(CLK_REF_USBPHY_PLL_SEL, CLK_REF_USBPHY_PLL_DIV),
    CLK_REF_USBPHY     = CLK64(CLK_REF_USBPHY_SEL, 0U),
    CLK_32K_FRAC       = CLK64(CLK_DEEPSLOW_FRAC_SEL, CLK_DEEPSLOW_FRAC_DIV),
    CLK_32K            = CLK64(CLK_DEEPSLOW_SEL, 0U),
} eCLOCK_Name;

typedef enum PD_Id {
    PD_INVALID = 0U,
} ePD_Id;
#endif /* __ASSEMBLY__ */
/******************************************FSPI******************************************/
#define FSPI_CHIP_CNT                   (1)
/******************************************MBOX******************************************/
#define MBOX_CNT                        16 /* Total Mailbox in SoC */
/*****************************************SPI2APB****************************************/
#define SPISLV0_IRQn SPI2APB_IRQn

#define WDT WDT0
#define GLB_RST_FST_WDT GLB_RST_FST_WDT0
#define PCLK_WDT TCLK_WDT0
#define WDT0_IRQn MCU_WDT_IRQn
#define WDT_CR_WDT_EN_MASK WDT_CR_EN_MASK

#if defined(HAL_DSP_CORE)
#undef INTMUX0
#undef INTMUX1
#undef INTMUX2
#undef INTMUX3
#undef INTMUX4
#undef INTMUX5
#undef INTMUX6
#undef INTMUX7
#undef IS_INTMUX_INSTANCE

#undef WDT
#undef GLB_RST_FST_WDT
#undef PCLK_WDT
#undef WDT0_IRQn
#undef PCLK_WDT0_GATE
#undef TCLK_WDT0_GATE

#if defined(RK2116_DSP_CORE0)
#define INTMUX0             ((struct INTMUX_REG *) INTMUX0_BASE)
#define INTMUX1             ((struct INTMUX_REG *) INTMUX1_BASE)
#define INTMUX2             ((struct INTMUX_REG *) INTMUX2_BASE)
#define INTMUX3             ((struct INTMUX_REG *) INTMUX3_BASE)

#define WDT WDT1
#define GLB_RST_FST_WDT GLB_RST_FST_WDT1
#define PCLK_WDT TCLK_WDT1
#define WDT0_IRQn DSP0_WDT_IRQn
#define PCLK_WDT0_GATE PCLK_WDT1_GATE
#define TCLK_WDT0_GATE TCLK_WDT1_GATE

#elif defined(RK2116_DSP_CORE1)
#define INTMUX0             ((struct INTMUX_REG *) INTMUX4_BASE)
#define INTMUX1             ((struct INTMUX_REG *) INTMUX5_BASE)
#define INTMUX2             ((struct INTMUX_REG *) INTMUX6_BASE)
#define INTMUX3             ((struct INTMUX_REG *) INTMUX7_BASE)

#define WDT WDT2
#define GLB_RST_FST_WDT GLB_RST_FST_WDT2
#define PCLK_WDT TCLK_WDT2
#define WDT0_IRQn DSP1_WDT_IRQn
#define PCLK_WDT0_GATE PCLK_WDT2_GATE
#define TCLK_WDT0_GATE TCLK_WDT2_GATE
#endif
#define IS_INTMUX_INSTANCE(instance) (((instance) == INTMUX0) || \
                                      ((instance) == INTMUX1) || \
                                      ((instance) == INTMUX2) || \
                                      ((instance) == INTMUX3))
#endif
/*****************************************Interconnect***********************************/
#define ICC_PRIO_MAX 8
typedef enum {
    ICC_DSP0 = 0,
    ICC_DSP1,
    ICC_COREMST,
    ICC_CRYPTO,
    ICC_DFT2APB,
    ICC_FLEXBUS,
    ICC_I2C2APB,
    ICC_SPI2APB,
    ICC_USB,
    ICC_VOP,
    ICC_DMACPERIA,
    ICC_SDMMC,
    ICC_DMACPERIB,
    ICC_FSPI,
    ICC_MAC,
    ICC_ID_MAX,
} eICC_Id;

/****************************************************************************************/
/*                                                                                      */
/*                                Module Address Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Memory Base */
#define XIP_MAP0_BASE0                           0x10000000U /* FSPI0 map address0 */
#define USB_OTG_BASE                             0x40040000U /* USB OTG base address */
#define USB_PHY_APB_BASE                         0x40260000U /* USB PHY base address */
#define USB_PHY_CON_BASE                         (BUS_GRF->SOC_CON24) /* USB PHY control base address */
#define USB_PHY_BCD_DET_CON                      (BUS_GRF->SOC_CON27) /* USB PHY BCD control base address*/
#define USB_PHY_STATUS_BASE                      (BUS_GRF->SOC_STATUS6) /* USB PHY status base address */
#define USB_PHY_BCD_DET_BASE                     USB_PHY_STATUS_BASE /* USB PHY BCD status base address */
#define USB_PHY_BVALID_IRQ_CON_BASE              (BUS_GRF->USBOTG_SIG_DETECT_CON)
#define USB_PHY_BVALID_IRQ_CLR_BASE              (BUS_GRF->USBOTG_SIG_DETECT_CLR)
#define USB_PHY_BVALID_IRQ_STATUS_BASE           (BUS_GRF->USBOTG_SIG_DETECT_STATUS)

#define DMA0_SAI0_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI0_TX])
#define DMA0_SAI0_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI0_RX])
#define DMA0_SAI1_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI1_TX])
#define DMA0_SAI1_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI1_RX])
#define DMA0_SAI2_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI2_TX])
#define DMA0_SAI2_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI2_RX])
#define DMA0_SAI3_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI3_TX])
#define DMA0_SAI3_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI3_RX])
#define DMA0_SAI4_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI4_TX])
#define DMA0_SAI4_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI4_RX])
#define DMA0_SAI5_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI5_TX])
#define DMA0_SAI5_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI5_RX])
#define DMA0_SAI6_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI6_TX])
#define DMA0_SAI6_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI6_RX])
#define DMA0_SAI7_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI7_TX])
#define DMA0_SAI7_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SAI7_RX])
#define DMA0_PDM_RX         ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_PDM_RX])
#define DMA0_SPDIF_TX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SPDIF_TX])
#define DMA0_SPDIF_RX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SPDIF_RX])
#define DMA0_I2C1_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C1_TX])
#define DMA0_I2C1_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C1_RX])
#define DMA0_I2C2_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C2_TX])
#define DMA0_I2C2_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C2_RX])
#define DMA0_I2C3_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C3_TX])
#define DMA0_I2C3_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_I2C3_RX])
#define DMA0_UART0_TX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_UART0_TX])
#define DMA0_UART0_RX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_UART0_RX])
#define DMA0_UART1_TX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_UART1_TX])
#define DMA0_UART1_RX       ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_UART1_RX])
#define DMA0_SPI1_TX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SPI1_TX])
#define DMA0_SPI1_RX        ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_SPI1_RX])
#define DMA0_MDMA0          ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_MDMA0])
#define DMA0_MDMA1          ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_MDMA1])
#define DMA0_MDMA2          ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_MDMA2])
#define DMA0_MDMA3          ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_MDMA3])
#define DMA0_MDMA4          ((struct DMA_LCH *) &DMA0->LCH[DMA0_REQ_MDMA4])

#define DMA1_ASRC0_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC0_TX])
#define DMA1_ASRC0_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC0_RX])
#define DMA1_ASRC1_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC1_TX])
#define DMA1_ASRC1_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC1_RX])
#define DMA1_ASRC2_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC2_TX])
#define DMA1_ASRC2_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC2_RX])
#define DMA1_ASRC3_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC3_TX])
#define DMA1_ASRC3_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC3_RX])
#define DMA1_ASRC4_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC4_TX])
#define DMA1_ASRC4_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC4_RX])
#define DMA1_ASRC5_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC5_TX])
#define DMA1_ASRC5_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC5_RX])
#define DMA1_ASRC6_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC6_TX])
#define DMA1_ASRC6_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC6_RX])
#define DMA1_ASRC7_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC7_TX])
#define DMA1_ASRC7_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_ASRC7_RX])
#define DMA1_CAN_RX         ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_CAN_RX])
#define DMA1_MDMA0          ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_MDMA0])
#define DMA1_I2C4_TX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C4_TX])
#define DMA1_I2C4_RX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C4_RX])
#define DMA1_I2C5_TX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C5_TX])
#define DMA1_I2C5_RX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C5_RX])
#define DMA1_I2C6_TX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C6_TX])
#define DMA1_I2C6_RX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_I2C6_RX])
#define DMA1_UART2_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_UART2_TX])
#define DMA1_UART2_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_UART2_RX])
#define DMA1_UART3_TX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_UART3_TX])
#define DMA1_UART3_RX       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_UART3_RX])
#define DMA1_SPI2_TX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_SPI2_TX])
#define DMA1_SPI2_RX        ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_SPI2_RX])
#define DMA1_PWM1_CH0       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_PWM1_CH0])
#define DMA1_PWM1_CH1       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_PWM1_CH1])
#define DMA1_PWM1_CH2       ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_PWM1_CH2])
#define DMA1_MDMA1          ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_MDMA1])
#define DMA1_MDMA2          ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_MDMA2])
#define DMA1_MDMA3          ((struct DMA_LCH *) &DMA1->LCH[DMA1_REQ_MDMA3])

/****************************************************************************************/
/*                                                                                      */
/*                               Module Variable Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Module Variable Define */
#define USB_OTG                     ((struct USB_GLOBAL_REG *) USB_OTG_BASE)
#define IS_PCD_INSTANCE(instance)   ((instance) == USB_OTG)
#define IS_HCD_INSTANCE(instance)   ((instance) == USB_OTG)

#define IS_VALID_QOSGENERATOR(instance)            (IS_DSP0QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_DSP1QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_CORESMSTQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_CRYPTOQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_DFT2APBQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_FLEXBUSQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_I2C2APBQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_SPI2APBQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_USBQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_VOPQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_DMACPERIAQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_SDMMCQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_DMACPERIBQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_FSPIQOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_MACQOSGENERATOR_INSTANCE((void*)instance))
#define IS_VALID_SHAPING(instance)                 (1)

/****************************************************************************************/
/*                                                                                      */
/*                               Register Bitmap Section                                */
/*                                                                                      */
/****************************************************************************************/
/******************************************USB*******************************************/
#define USB_PHY_SUSPEND_MASK \
    (BUS_GRF_SOC_CON24_USBOTG_SW_EN_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_SUSPEND_N_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_OPMODE_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_XCVRSELECT_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_TERMSELECT_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_DPPULLDOWN_MASK | \
     BUS_GRF_SOC_CON24_USBOTG_UTMI_DMPULLDOWN_MASK)
#define USB_PHY_RESUME_MASK                      BUS_GRF_SOC_CON24_USBOTG_SW_EN_MASK
#define USB_PHY_CON_SHIFT                        BUS_GRF_SOC_CON24_USBOTG_SW_EN_SHIFT
#define USB_PHY_SUSPEND_VAL                      0x1D1U
#define USB_PHY_RESUME_VAL                       0
#define USB_OTG_UTMI_BVALID_MASK                 BUS_GRF_SOC_STATUS6_USBOTG_UTMI_BVALID_MASK
#define USB_OTG_UTMI_BVALID_SHIFT                BUS_GRF_SOC_STATUS6_USBOTG_UTMI_BVALID_SHIFT
#define USB_PHY_BVALID_RISE_IRQ_CON_MASK         BUS_GRF_USBOTG_SIG_DETECT_CON_OTG_BVALID_RISE_IRQ_EN_MASK
#define USB_PHY_BVALID_RISE_IRQ_CON_EN           USB_PHY_BVALID_RISE_IRQ_CON_MASK
#define USB_PHY_BVALID_RISE_IRQ_CLR_MASK         BUS_GRF_USBOTG_SIG_DETECT_CLR_OTG_BVALID_RISE_IRQ_CLR_MASK
#define USB_PHY_BVALID_RISE_IRQ_CLR_EN           USB_PHY_BVALID_RISE_IRQ_CLR_MASK
#define USB_PHY_BVALID_RISE_IRQ_STATUS_MASK      BUS_GRF_USBOTG_SIG_DETECT_STATUS_OTG_BVALID_RISE_IRQ_MASK
#define USB_PHY_BVALID_RISE_IRQ_STATUS_SHIFT     BUS_GRF_USBOTG_SIG_DETECT_STATUS_OTG_BVALID_RISE_IRQ_SHIFT
#define USB_PHY_BVALID_FALL_IRQ_CON_MASK         BUS_GRF_USBOTG_SIG_DETECT_CON_OTG_BVALID_FALL_IRQ_EN_MASK
#define USB_PHY_BVALID_FALL_IRQ_CON_EN           USB_PHY_BVALID_FALL_IRQ_CON_MASK
#define USB_PHY_BVALID_FALL_IRQ_CLR_MASK         BUS_GRF_USBOTG_SIG_DETECT_CLR_OTG_BVALID_FALL_IRQ_CLR_MASK
#define USB_PHY_BVALID_FALL_IRQ_CLR_EN           USB_PHY_BVALID_FALL_IRQ_CLR_MASK
#define USB_PHY_BVALID_FALL_IRQ_STATUS_MASK      BUS_GRF_USBOTG_SIG_DETECT_STATUS_OTG_BVALID_FALL_IRQ_MASK
#define USB_PHY_BVALID_FALL_IRQ_STATUS_SHIFT     BUS_GRF_USBOTG_SIG_DETECT_STATUS_OTG_BVALID_FALL_IRQ_SHIFT
#define USB_PHY_IDP_SINK_MASK                    BUS_GRF_SOC_CON27_USBPHY_IDP_SINK_EN_MASK
#define USB_PHY_IDP_SINK_EN                      USB_PHY_IDP_SINK_MASK
#define USB_PHY_IDM_SINK_MASK                    BUS_GRF_SOC_CON27_USBPHY_IDM_SINK_EN_MASK
#define USB_PHY_IDM_SINK_EN                      USB_PHY_IDM_SINK_MASK
#define USB_PHY_IDP_SRC_MASK                     BUS_GRF_SOC_CON27_USBPHY_IDP_SRC_EN_MASK
#define USB_PHY_IDP_SRC_EN                       USB_PHY_IDP_SRC_MASK
#define USB_PHY_RDM_PDWN_MASK                    BUS_GRF_SOC_CON27_USBPHY_RDM_PDWN_EN_MASK
#define USB_PHY_RDM_PDWN_EN                      USB_PHY_RDM_PDWN_MASK
#define USB_PHY_VDP_SRC_MASK                     BUS_GRF_SOC_CON27_USBPHY_VDP_SRC_EN_MASK
#define USB_PHY_VDP_SRC_EN                       USB_PHY_VDP_SRC_MASK
#define USB_PHY_VDM_SRC_MASK                     BUS_GRF_SOC_CON27_USBPHY_VDM_SRC_EN_MASK
#define USB_PHY_VDM_SRC_EN                       USB_PHY_VDM_SRC_MASK
#define USB_PHY_CHG_MODE_MASK                    (0x1FFU)
#define USB_PHY_CHG_MODE_VAL                     (0x057U)
#define USB_PHY_CP_DET_BIT                       (HAL_BIT(19))
#define USB_PHY_DCP_DET_BIT                      (HAL_BIT(18))
#define USB_PHY_DP_DET_BIT                       (HAL_BIT(20))

/****************************************************************************************/
/*                                                                                      */
/*                           Platform Differences Section                               */
/*                                                                                      */
/****************************************************************************************/

/******************************************RMIO******************************************/
/** @addtogroup RK_HAL_Driver
 *  @{
 */
/** @addtogroup PINCTRL
 *  @{
 */
/** @addtogroup PINCTRL_Exported_Definition_Group1
 *  @{
 */
/** RMIO Function Definition */
typedef enum {
    /* RM0_IO */
    RM0_IO_NO_FUNCTION =0x0,
    RM0_IO_PWM0_CH0    =0x1,
    RM0_IO_PWM0_CH1    =0x2,
    RM0_IO_PWM0_CH2    =0x3,
    RM0_IO_PWM0_CH3    =0x4,
    RM0_IO_UART1_TX    =0x5,
    RM0_IO_UART1_RX    =0x6,
    RM0_IO_UART1_CTSN  =0x7,
    RM0_IO_UART1_RTSN  =0x8,
    RM0_IO_I2C1_SCL    =0x9,
    RM0_IO_I2C1_SDA    =0xA,
    RM0_IO_I2C2_SCL    =0xB,
    RM0_IO_I2C2_SDA    =0xC,
    RM0_IO_I2C3_SCL    =0xD,
    RM0_IO_I2C3_SDA    =0xE,
    RM0_IO_SPI1_CLK    =0xF,
    RM0_IO_SPI1_MOSI   =0x10,
    RM0_IO_SPI1_MISO   =0x11,
    RM0_IO_SPI1_CSN0   =0x12,
    RM0_IO_SPI1_CSN1   =0x13,
    /* RM1_IO */
    RM1_IO_NO_FUNCTION =0x14,
    RM1_IO_UART2_TX    =0x15,
    RM1_IO_UART2_RX    =0x16,
    RM1_IO_UART2_CTSN  =0x17,
    RM1_IO_UART2_RTSN  =0x18,
    RM1_IO_UART3_TX    =0x19,
    RM1_IO_UART3_RX    =0x1A,
    RM1_IO_UART3_CTSN  =0x1B,
    RM1_IO_UART3_RTSN  =0x1C,
    RM1_IO_I2C4_SCL    =0x1D,
    RM1_IO_I2C4_SDA    =0x1E,
    RM1_IO_I2C5_SCL    =0x1F,
    RM1_IO_I2C5_SDA    =0x20,
    RM1_IO_I2C6_SCL    =0x21,
    RM1_IO_I2C6_SDA    =0x22,
    RM1_IO_PWM1_CH0    =0x23,
    RM1_IO_PWM1_CH1    =0x24,
    RM1_IO_PWM1_CH2    =0x25,
    RM1_IO_PWM1_CH3    =0x26,
    RM1_IO_CAN_RX      =0x27,
    RM1_IO_CAN_TX      =0x28,
    RM1_IO_SPI2_CSN1   =0x29,
    RM1_IO_SPI2_CSN0   =0x2A,
    RM1_IO_SPI2_MISO   =0x2B,
    RM1_IO_SPI2_MOSI   =0x2C,
    RM1_IO_SPI2_CLK    =0x2D,
    RM1_IO_ETH_PPSCLK  =0x2E,
    RM1_IO_ETH_PPSTRIG =0x2F,
    RM1_IO_SPI3_CSN    =0x30,
    RM1_IO_SPI3_MISO   =0x31,
    RM1_IO_SPI3_MOSI   =0x32,
    RM1_IO_SPI3_CLK    =0x33,
    /* RM2_IO */
    RM2_IO_NO_FUNCTION =0x34,
    RM2_IO_SAI0_SCLK   =0x35,
    RM2_IO_SAI0_LRCK   =0x36,
    RM2_IO_SAI0_SDO0   =0x37,
    RM2_IO_SAI0_SDO1   =0x38,
    RM2_IO_SAI0_SDO2   =0x39,
    RM2_IO_SAI0_SDO3   =0x3A,
    RM2_IO_SAI0_SDI0   =0x3B,
    RM2_IO_SAI0_SDI1   =0x3C,
    RM2_IO_SAI0_SDI2   =0x3D,
    RM2_IO_SAI0_SDI3   =0x3E,
    RM2_IO_SAI_LRCKXN0 =0x3F,
    RM2_IO_SAI_LRCKXN1 =0x40,
    RM2_IO_SAI1_SCLK   =0x41,
    RM2_IO_SAI1_LRCK   =0x42,
    RM2_IO_SAI1_SDO0   =0x43,
    RM2_IO_SAI1_SDO1   =0x44,
    RM2_IO_SAI1_SDI0   =0x45,
    RM2_IO_SAI1_SDI1   =0x46,
    RM2_IO_SAI2_SCLK   =0x47,
    RM2_IO_SAI2_LRCK   =0x48,
    RM2_IO_SAI2_SDO0   =0x49,
    RM2_IO_SAI2_SDO1   =0x4A,
    RM2_IO_SAI2_SDI0   =0x4B,
    RM2_IO_SAI2_SDI1   =0x4C,
    RM2_IO_SAI3_SCLK   =0x4D,
    RM2_IO_SAI3_LRCK   =0x4E,
    RM2_IO_SAI3_SDO0   =0x4F,
    RM2_IO_SAI3_SDO1   =0x50,
    RM2_IO_SAI3_SDI0   =0x51,
    RM2_IO_SAI3_SDI1   =0x52,
    RM2_IO_PDM_CLK0    =0x53,
    RM2_IO_PDM_CLK1    =0x54,
    RM2_IO_PDM_SDI0    =0x55,
    RM2_IO_PDM_SDI1    =0x56,
    RM2_IO_PDM_SDI2    =0x57,
    RM2_IO_PDM_SDI3    =0x58,
    RM2_IO_SAI4_SCLK   =0x59,
    RM2_IO_SAI4_LRCK   =0x5A,
    RM2_IO_SAI4_SDO    =0x5B,
    RM2_IO_SAI4_SDI    =0x5C,
    RM2_IO_SAI5_SCLK   =0x5D,
    RM2_IO_SAI5_LRCK   =0x5E,
    RM2_IO_SAI5_SDO    =0x5F,
    RM2_IO_SAI5_SDI    =0x60,
    RM2_IO_SAI6_SCLK   =0x61,
    RM2_IO_SAI6_LRCK   =0x62,
    RM2_IO_SAI6_SDO    =0x63,
    RM2_IO_SAI6_SDI    =0x64,
    RM2_IO_SAI7_SCLK   =0x65,
    RM2_IO_SAI7_LRCK   =0x66,
    RM2_IO_SAI7_SDO    =0x67,
    RM2_IO_SAI7_SDI    =0x68,
    RM2_IO_SPDIF_TX    =0x69,
    RM2_IO_SPDIF_RX    =0x6A,
    RM2_IO_MCLK0       =0x6B,
    RM2_IO_MCLK1       =0x6C,
    RM2_IO_MCLK2       =0x6D,
    RM2_IO_MCLK3       =0x6E,
    RM2_IO_MCLK4       =0x6F,
    RM2_IO_MCLK5       =0x70,
    RM2_IO_MCLK6       =0x71,
    RM2_IO_MCLK7       =0x72,
    RM2_IO_UART0_TX    =0x73,
    RM2_IO_UART0_RX    =0x74,
    RMIO_FUNCTION_MAX  =0x75,
} eRMIO_Name;
/** @} */
/** @} */
/** @} */

#define GPIO6

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __SOC_H */
