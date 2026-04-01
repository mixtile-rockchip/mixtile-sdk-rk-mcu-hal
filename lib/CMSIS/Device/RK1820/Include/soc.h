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

/* IO definitions (access restrictions to peripheral registers) */
#ifdef __cplusplus
  #define   __I     volatile             /*!< brief Defines 'read only' permissions */
#else
  #define   __I     volatile const       /*!< brief Defines 'read only' permissions */
#endif
#define     __O     volatile             /*!< brief Defines 'write only' permissions */
#define     __IO    volatile             /*!< brief Defines 'read / write' permissions */

#ifndef __ASSEMBLY__
/* ================================================================================ */
/* ================                    DMA REQ                      =============== */
/* ================================================================================ */
typedef enum {
    DMA_REQ_UART0_RX = 0,
    DMA_REQ_UART0_TX = 1,
    DMA_REQ_UART1_RX = 2,
    DMA_REQ_UART1_TX = 3,
    DMA_REQ_UART2_RX = 4,
    DMA_REQ_UART2_TX = 5,
    DMA_REQ_SPI0_RX  = 6,
    DMA_REQ_SPI0_TX  = 7,
    DMA_REQ_SPI1_RX  = 8,
    DMA_REQ_SPI1_TX  = 9,
    DMA_REQ_I2C0_TX  = 10,
    DMA_REQ_I2C0_RX  = 11,
    DMA_REQ_I2C1_TX  = 12,
    DMA_REQ_I2C1_RX  = 13,
    DMA_REQ_I2C2_TX  = 14,
    DMA_REQ_I2C2_RX  = 15,
    DMA_REQ_I2C3_TX  = 16,
    DMA_REQ_I2C3_RX  = 17,
    DMA_REQ_I2C4_TX  = 18,
    DMA_REQ_I2C4_RX  = 19,
    DMA_REQ_SAI_RX   = 20,
    DMA_REQ_SAI_TX   = 21,
    DMA_REQ_MDMA0    = 22,
    DMA_REQ_MDMA1    = 23,
} DMA_REQ_Type;

/* ================================================================================ */
/* ================                       IRQ                      ================ */
/* ================================================================================ */
#if defined(SUBSOC_RV)
typedef enum
{
/******  Platform Exceptions Numbers ***************************************************/
  User_Software_IRQn                    = 0,       /* User software interrupt              */
  Supervisor_Software_IRQn              = 1,       /* Supervisor software interrupt        */
  Machine_Software_IRQn                 = 3,       /* Machine software interrupt           */
  User_Timer_IRQn                       = 4,       /* User timer interrupt                 */
  Supervisor_Timer_IRQn                 = 5,       /* Supervisor timer interrupt           */
  CORET_IRQn                            = 7,       /* Machine timer interrupt              */
  Machine_External_IRQn                 = 11,      /* Machine external interrupt           */

/******  External Interrupts *************************************************************/
  CIU_PAD_ASYNC_ABORT_IRQn              = 1,       /* CIU PAD Async Abort Interrupt         */
  PVTPLL_IRQn                           = 2,       /* PVTPLL Interrupt                      */
  SDMMC_IRQn                            = 3,       /* SDMMC Interrupt                      */
  PWM_INT0_IRQn                         = 4,       /* PWM Interrupt 0                      */
  PWM_INT1_IRQn                         = 5,       /* PWM Interrupt 1                      */
  PWM_INT2_IRQn                         = 6,       /* PWM Interrupt 2                      */
  PWM_INT3_IRQn                         = 7,       /* PWM Interrupt 3                      */
  PWM_INT4_IRQn                         = 8,       /* PWM Interrupt 4                      */
  PWM_INT5_IRQn                         = 9,       /* PWM Interrupt 5                      */
  PWM_INT6_IRQn                         = 10,      /* PWM Interrupt 6                      */
  PWM_INT7_IRQn                         = 11,      /* PWM Interrupt 7                      */
  SPI1_IRQn                             = 12,      /* SPI1 Interrupt                       */
  SPI0_IRQn                             = 13,      /* SPI0 Interrupt                       */
  I2C4_IRQn                             = 14,      /* I2C4 Interrupt                        */
  I2C3_IRQn                             = 15,      /* I2C3 Interrupt                        */
  I2C2_IRQn                             = 16,      /* I2C2 Interrupt                        */
  I2C1_IRQn                             = 17,      /* I2C1 Interrupt                        */
  I2C0_IRQn                             = 18,      /* I2C0 Interrupt                        */
  UART2_IRQn                            = 19,      /* UART2 Interrupt                       */
  UART1_IRQn                            = 20,      /* UART1 Interrupt                       */
  UART0_IRQn                            = 21,      /* UART0 Interrupt                       */
  GPIO1_IRQn                            = 22,      /* GPIO1 Interrupt                       */
  GPIO1_EXP1_IRQn                       = 23,      /* GPIO1_EXP1 Interrupt                  */
  GPIO1_EXP2_IRQn                       = 24,      /* GPIO1_EXP2 Interrupt                  */
  GPIO1_EXP3_IRQn                       = 25,      /* GPIO1_EXP3 Interrupt                  */
  GPIO0_IRQn                            = 26,      /* GPIO0 Interrupt                       */
  GPIO0_EXP1_IRQn                       = 27,      /* GPIO0_EXP1 Interrupt                  */
  GPIO0_EXP2_IRQn                       = 28,      /* GPIO0_EXP2 Interrupt                  */
  GPIO0_EXP3_IRQn                       = 29,      /* GPIO0_EXP3 Interrupt                  */
  TIMER4_IRQn                           = 31,      /* TIMER4 Interrupt                      */
  TIMER3_IRQn                           = 32,      /* TIMER3 Interrupt                      */
  TIMER2_IRQn                           = 33,      /* TIMER2 Interrupt                      */
  TIMER1_IRQn                           = 34,      /* TIMER1 Interrupt                      */
  TIMER0_IRQn                           = 35,      /* TIMER0 Interrupt                      */
  TSADC_IRQn                            = 36,      /* TSADC Interrupt                       */
  SARADC_IRQn                           = 37,      /* SARADC Interrupt                      */
  WDT_IRQn                              = 38,      /* Watchdog Timer Interrupt              */
  FSPI_IRQn                             = 39,      /* FSPI Interrupt                        */
  DMAC_IRQn                             = 40,      /* DMAC Interrupt                        */
  SUB_VRV4_MBOX0_AP_IRQn                = 41,      /* Sub AP Interrupt from Loc VRV4 Mbox0  */
  SUB_VRV4_MBOX1_AP_IRQn                = 42,      /* Sub AP Interrupt from Loc VRV4 Mbox1  */
  SUB_VRV4_MBOX2_AP_IRQn                = 43,      /* Sub AP Interrupt from Loc VRV4 Mbox2  */
  SUB_VRV4_MBOX3_AP_IRQn                = 44,      /* Sub AP Interrupt from Loc VRV4 Mbox3  */
  SUB_VRV4_MBOX4_AP_IRQn                = 45,      /* Sub AP Interrupt from Loc VRV4 Mbox4  */
  SUB_VRV4_MBOX5_AP_IRQn                = 46,      /* Sub AP Interrupt from Loc VRV4 Mbox5  */
  SUB_VRV4_MBOX6_AP_IRQn                = 47,      /* Sub AP Interrupt from Loc VRV4 Mbox6  */
  SUB_VRV4_MBOX7_AP_IRQn                = 48,      /* Sub AP Interrupt from Loc VRV4 Mbox7  */
  SUB_VRV2_MBOX0_AP_IRQn                = 49,      /* Sub AP Interrupt from Loc VRV2 Mbox0  */
  SUB_VRV2_MBOX1_AP_IRQn                = 50,      /* Sub AP Interrupt from Loc VRV2 Mbox1  */
  SUB_VRV2_MBOX2_AP_IRQn                = 51,      /* Sub AP Interrupt from Loc VRV2 Mbox2  */
  SUB_VRV2_MBOX3_AP_IRQn                = 52,      /* Sub AP Interrupt from Loc VRV2 Mbox3  */
  SUB_VRV2_MBOX4_AP_IRQn                = 53,      /* Sub AP Interrupt from Loc VRV2 Mbox4  */
  SUB_VRV2_MBOX5_AP_IRQn                = 54,      /* Sub AP Interrupt from Loc VRV2 Mbox5  */
  SUB_VRV2_MBOX6_AP_IRQn                = 55,      /* Sub AP Interrupt from Loc VRV2 Mbox6  */
  SUB_VRV2_MBOX7_AP_IRQn                = 56,      /* Sub AP Interrupt from Loc VRV2 Mbox7  */
  SUB_INT_DSTBT_IRQn                    = 57,      /* Sub Interrupt Distributor(1TON) Interrupt */
  SUB_INT_CLECT_IRQn                    = 58,      /* Sub Interrupt Collector(NTO1)  Interrupt  */
  PERI_TIMEOUT_IRQn                     = 59,      /* Peripheral Timeout Interrupt          */
  MERGE_GMAC0_IRQn                      = 60,      /* Merged GMAC0 Interrupt                */
  GMAC0_SBD_PERCH_RX_IRQn               = 61,      /* GMAC0 SBD Perch RX Interrupt          */
  GMAC0_SBD_PERCH_TX_IRQn               = 62,      /* GMAC0 SBD Perch TX Interrupt          */
  GMAC0_SBD_IRQn                        = 63,      /* GMAC0 SBD Interrupt                   */
  SM_IRQn                               = 64,      /* SM Interrupt                          */
  SAI_IRQn                              = 65,      /* SAI Interrupt                         */
  PCIE1_EDMA_RD_0_IRQn                  = 66,      /* PCIe1 EDMA Read Interrupt 0           */
  PCIE1_EDMA_RD_1_IRQn                  = 67,      /* PCIe1 EDMA Read Interrupt 1           */
  PCIE1_EDMA_WR_0_IRQn                  = 68,      /* PCIe1 EDMA Write Interrupt 0          */
  PCIE1_EDMA_WR_1_IRQn                  = 69,      /* PCIe1 EDMA Write Interrupt 1          */
  PCIE1_MSI_CTRL_VEC_0_IRQn             = 70,      /* PCIe1 MSI Control Interrupt Vector 0  */
  PCIE1_MSI_CTRL_VEC_1_IRQn             = 71,      /* PCIe1 MSI Control Interrupt Vector 1  */
  PCIE1_MSI_CTRL_VEC_2_IRQn             = 72,      /* PCIe1 MSI Control Interrupt Vector 2  */
  PCIE1_MSI_CTRL_VEC_3_IRQn             = 73,      /* PCIe1 MSI Control Interrupt Vector 3  */
  PCIE1_MSI_CTRL_VEC_4_IRQn             = 74,      /* PCIe1 MSI Control Interrupt Vector 4  */
  PCIE1_MSI_CTRL_VEC_5_IRQn             = 75,      /* PCIe1 MSI Control Interrupt Vector 5  */
  PCIE1_MSI_CTRL_VEC_6_IRQn             = 76,      /* PCIe1 MSI Control Interrupt Vector 6  */
  PCIE1_MSI_CTRL_VEC_7_IRQn             = 77,      /* PCIe1 MSI Control Interrupt Vector 7  */
  PCIE1_MSI_CTRL_IRQn                   = 78,      /* PCIe1 MSI Control Interrupt           */
  PCIE1_PMC_IRQn                        = 79,      /* PCIe1 PMC Interrupt                   */
  PCIE1_SYS_IRQn                        = 80,      /* PCIe1 System Interrupt                */
  PCIE1_LEGACY_IRQn                     = 81,      /* PCIe1 Legacy Interrupt                */
  PCIE1_MSG_RX_IRQn                     = 82,      /* PCIe1 Message Receive Interrupt       */
  PCIE1_ERR_IRQn                        = 83,      /* PCIe1 Error Interrupt                 */
  PCIE0_EDMA_RD_0_IRQn                  = 84,      /* PCIE0 EDMA Read Interrupt 0           */
  PCIE0_EDMA_RD_1_IRQn                  = 85,      /* PCIE0 EDMA Read Interrupt 1           */
  PCIE0_EDMA_WR_0_IRQn                  = 86,      /* PCIE0 EDMA Write Interrupt 0          */
  PCIE0_EDMA_WR_1_IRQn                  = 87,      /* PCIE0 EDMA Write Interrupt 1          */
  PCIE0_MSI_CTRL_VEC_0_IRQn             = 88,      /* PCIE0 MSI Control Interrupt Vector 0  */
  PCIE0_MSI_CTRL_VEC_1_IRQn             = 89,      /* PCIE0 MSI Control Interrupt Vector 1  */
  PCIE0_MSI_CTRL_VEC_2_IRQn             = 90,      /* PCIE0 MSI Control Interrupt Vector 2  */
  PCIE0_MSI_CTRL_VEC_3_IRQn             = 91,      /* PCIE0 MSI Control Interrupt Vector 3  */
  PCIE0_MSI_CTRL_VEC_4_IRQn             = 92,      /* PCIE0 MSI Control Interrupt Vector 4  */
  PCIE0_MSI_CTRL_VEC_5_IRQn             = 93,      /* PCIE0 MSI Control Interrupt Vector 5  */
  PCIE0_MSI_CTRL_VEC_6_IRQn             = 94,      /* PCIE0 MSI Control Interrupt Vector 6  */
  PCIE0_MSI_CTRL_VEC_7_IRQn             = 95,      /* PCIE0 MSI Control Interrupt Vector 7  */
  PCIE0_MSI_CTRL_IRQn                   = 96,      /* PCIE0 MSI Control Interrupt           */
  PCIE0_PMC_IRQn                        = 97,      /* PCIE0 PMC Interrupt                   */
  PCIE0_SYS_IRQn                        = 98,      /* PCIE0 System Interrupt                */
  PCIE0_LEGACY_IRQn                     = 99,      /* PCIE0 Legacy Interrupt                */
  PCIE0_MSG_RX_IRQn                     = 100,     /* PCIE0 Message Receive Interrupt       */
  PCIE0_ERR_IRQn                        = 101,     /* PCIE0 Error Interrupt                 */
  PHP_TIMEOUT_IRQn                      = 102,     /* PHP Timeout Interrupt                   */
  USB2OTG_IRQn                          = 103,     /* USB2 OTG Interrupt                      */
  USB3OTG_IRQn                          = 104,     /* USB3 OTG Interrupt                      */
  RKRNG_NS_IRQn                         = 105,     /* RKRNG Non-Secure Interrupt              */
  RKRNG_S_IRQn                          = 106,     /* RKRNG Secure Interrupt                  */
  RKCE_KL_IRQn                          = 107,     /* RKCE Key Ladder Interrupt               */
  RKCE_S_IRQn                           = 108,     /* RKCE Secure Interrupt                   */
  RKCE_NS_IRQn                          = 109,     /* RKCE Non-Secure Interrupt               */
  KEYREADER_IRQ_OUT_IRQn                = 110,     /* Key Reader Interrupt                    */
  OTPC_MASK_IRQn                        = 111,     /* OTPC Mask Interrupt                     */
  OTPC_S_IRQn                           = 112,     /* OTPC Secure Interrupt                   */
  OTPC_NS_IRQn                          = 113,     /* OTPC Non-Secure Interrupt               */
  OTP_PD_IRQn                           = 114,     /* OTP Power Down Interrupt                */
  USB2PHY_INT_0_IRQn                    = 115,     /* USB2PHY Interrupt 0                     */
  USB2PHY_INT_1_IRQn                    = 116,     /* USB2PHY Interrupt 1                     */
  USB2PHY_INT_2_IRQn                    = 117,     /* USB2PHY Interrupt 2                     */
  USB2PHY_INT_3_IRQn                    = 118,     /* USB2PHY Interrupt 3                     */
  USB2PHY_INT_4_IRQn                    = 119,     /* USB2PHY Interrupt 4                     */
  USB2PHY_INT_5_IRQn                    = 120,     /* USB2PHY Interrupt 5                     */
  USB2PHY_INT_6_IRQn                    = 121,     /* USB2PHY Interrupt 6                     */
  USB2PHY_INT_7_IRQn                    = 122,     /* USB2PHY Interrupt 7                     */
  USB2PHY_INT_8_IRQn                    = 123,     /* USB2PHY Interrupt 8                     */
  USB2PHY_INT_9_IRQn                    = 124,     /* USB2PHY Interrupt 9                     */
  RGA_IRQn                              = 125,     /* RGA Interrupt                           */
  RKJPEG_MMU_IRQn                       = 126,     /* RKJPEG MMU IRQ                          */
  RKDJPEG_IRQn                          = 127,     /* RKDJPEG Decoder IRQ                     */
  RKEJPEG_IRQn                          = 128,     /* RKEJPEG Encoder IRQ                     */
  PIPEPHY0_IRQ_LFPS_BEACON_IRQn         = 129,     /* PIPEPHY0 IRQ LFPS BEACON                */
  PIPEPHY1_IRQ_LFPS_BEACON_IRQn         = 130,     /* PIPEPHY1 IRQ LFPS BEACON                */
  CRC_CHK_RST_REQ_SYSSGRF_IRQn          = 131,     /* CRC Check Reset Request SYSSGRF         */
  LOCSYS0_IRQ_TO_SUB_RKNN_IRQn          = 132,     /* LOCSYS0 IRQ to Sub RKNN Interrupt       */
  LOCSYS1_IRQ_TO_SUB_RKNN_IRQn          = 133,     /* LOCSYS1 IRQ to Sub RKNN Interrupt       */
  LOCSYS2_IRQ_TO_SUB_RKNN_IRQn          = 134,     /* LOCSYS2 IRQ to Sub RKNN Interrupt       */
  LOCSYS3_IRQ_TO_SUB_RKNN_IRQn          = 135,     /* LOCSYS3 IRQ to Sub RKNN Interrupt       */
  LOCSYS4_IRQ_TO_SUB_RKNN_IRQn          = 136,     /* LOCSYS4 IRQ to Sub RKNN Interrupt       */
  LOCSYS5_IRQ_TO_SUB_RKNN_IRQn          = 137,     /* LOCSYS5 IRQ to Sub RKNN Interrupt       */
  LOCSYS6_IRQ_TO_SUB_RKNN_IRQn          = 138,     /* LOCSYS6 IRQ to Sub RKNN Interrupt       */
  LOCSYS7_IRQ_TO_SUB_RKNN_IRQn          = 139,     /* LOCSYS7 IRQ to Sub RKNN Interrupt       */
  LOCSYS0_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 140,     /* LOCSYS0 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS1_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 141,     /* LOCSYS1 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS2_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 142,     /* LOCSYS2 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS3_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 143,     /* LOCSYS3 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS4_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 144,     /* LOCSYS4 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS5_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 145,     /* LOCSYS5 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS6_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 146,     /* LOCSYS6 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS7_IRQ_TO_SUB_NN_PVTPLL_IRQn     = 147,     /* LOCSYS7 IRQ to Sub NN PVTPLL Interrupt  */
  LOCSYS2_IRQ_TO_SUB_RISCV_PVTPLL_IRQn  = 148,     /* LOCSYS2 IRQ to Sub RISCV PVTPLL Interrupt */
  LOCSYS4_IRQ_TO_SUB_RISCV_PVTPLL_IRQn  = 149,     /* LOCSYS4 IRQ to Sub RISCV PVTPLL Interrupt */
  NNS_PVTPLL_IRQn                       = 150,     /* NNS PVTPLL Interrupt                    */
  SOFT_IRQ_IRQn                         = 151,     /* Soft irq Interrupt                      */
  LOCSYS0_XPI_TEMP_LIMIT_IRQn           = 152,     /* LOCSYS0 XPI Temperature Limit Interrupt */
  RKNPOR_POWERBAD_IRQn                  = 153,     /* RKNPOR power bad Interrupt              */
  LOCSYS2_XPI_TEMP_LIMIT_IRQn           = 154,     /* LOCSYS2 XPI Temperature Limit Interrupt */
  LOCSYS3_XPI_TEMP_LIMIT_IRQn           = 155,     /* LOCSYS3 XPI Temperature Limit Interrupt */
  LOCSYS4_XPI_TEMP_LIMIT_IRQn           = 156,     /* LOCSYS4 XPI Temperature Limit Interrupt */
  LOCSYS5_XPI_TEMP_LIMIT_IRQn           = 157,     /* LOCSYS5 XPI Temperature Limit Interrupt */
  LOCSYS6_XPI_TEMP_LIMIT_IRQn           = 158,     /* LOCSYS6 XPI Temperature Limit Interrupt */
  LOCSYS7_XPI_TEMP_LIMIT_IRQn           = 159,     /* LOCSYS7 XPI Temperature Limit Interrupt */
  NUM_INTERRUPTS                        = 160,     /* Maximum direct Interrupt, the following are all soft interrupts */
  DUMMAY_UART_IRQn                      = 160,     /* Dummy UART Interrupt                    */
  TOTAL_INTERRUPTS                      = 161      /* Total interrupt numbers                 */
} IRQn_Type;
#elif defined(NODE2_RV) || defined(NODE4_RV)
typedef enum
{
/******  Platform Exceptions Numbers ***************************************************/
  User_Software_IRQn                    = 0,       /* User software interrupt              */
  Supervisor_Software_IRQn              = 1,       /* Supervisor software interrupt        */
  Machine_Software_IRQn                 = 3,       /* Machine software interrupt           */
  User_Timer_IRQn                       = 4,       /* User timer interrupt                 */
  Supervisor_Timer_IRQn                 = 5,       /* Supervisor timer interrupt           */
  CORET_IRQn                            = 7,       /* Machine timer interrupt              */
  Machine_External_IRQn                 = 11,      /* Machine external interrupt           */

/******  External Interrupts ***********************************************************/
  CIU_PAD_ASYNC_ABORT_IRQn              = 1,       /* VRV CIU Pad Async Abort Interrupt    */
  LOC_VRV_INT_CLECT_IRQn                = 2,       /* Loc VRV Interrupt Collector(NTO1) Interrupt    */
  RISCV_PVTPLL_IRQn                     = 3,       /* VRV RISCV PVTPLL Interrupt           */
  NN_PVTPLL_IRQn                        = 4,       /* VRV NN PVTPLL Interrupt              */
  WDT_IRQn                              = 5,       /* VRV Watchdog Timer Interrupt         */
  RKNN_IRQn                             = 6,       /* VRV RKNN Interrupt                   */
  LOC_VRV_MBOX0_AP_IRQn                 = 7,       /* Loc AP Interrupt from Loc VRV Mbox0  */
  LOC_VRV_MBOX1_AP_IRQn                 = 8,       /* Loc AP Interrupt from Loc VRV Mbox1  */
  LOC_VRV_MBOX2_AP_IRQn                 = 9,       /* Loc AP Interrupt from Loc VRV Mbox2  */
  LOC_VRV_MBOX3_AP_IRQn                 = 10,      /* Loc AP Interrupt from Loc VRV Mbox3  */
  SUB_VRV_MBOX0_BB_IRQn                 = 11,      /* Loc BB Interrupt from Sub SRV Mbox0  */
  SUB_VRV_MBOX1_BB_IRQn                 = 12,      /* Loc BB Interrupt from Sub SRV Mbox1  */
  SUB_VRV_MBOX2_BB_IRQn                 = 13,      /* Loc BB Interrupt from Sub SRV Mbox2  */
  SUB_VRV_MBOX3_BB_IRQn                 = 14,      /* Loc BB Interrupt from Sub SRV Mbox3  */
  SUB_VRV_MBOX4_BB_IRQn                 = 15,      /* Loc BB Interrupt from Sub SRV Mbox4  */
  SUB_VRV_MBOX5_BB_IRQn                 = 16,      /* Loc BB Interrupt from Sub SRV Mbox5  */
  SUB_VRV_MBOX6_BB_IRQn                 = 17,      /* Loc BB Interrupt from Sub SRV Mbox6  */
  SUB_VRV_MBOX7_BB_IRQn                 = 18,      /* Loc BB Interrupt from Sub SRV Mbox7  */
  LOC_RKNN_INTR_0_IRQn                  = 19,      /* VRV Interrupt from Local RKNN 0      */
  LOC_RKNN_INTR_1_IRQn                  = 20,      /* VRV Interrupt from Local RKNN 1      */
  LOC_RKNN_INTR_2_IRQn                  = 21,      /* VRV Interrupt from Local RKNN 2      */
  LOC_RKNN_INTR_3_IRQn                  = 22,      /* VRV Interrupt from Local RKNN 3      */
  LOC_RKNN_INTR_4_IRQn                  = 23,      /* VRV Interrupt from Local RKNN 4      */
  LOC_RKNN_INTR_5_IRQn                  = 24,      /* VRV Interrupt from Local RKNN 5      */
  LOC_RKNN_INTR_6_IRQn                  = 25,      /* VRV Interrupt from Local RKNN 6      */
  LOC_RKNN_INTR_7_IRQn                  = 26,      /* VRV Interrupt from Local RKNN 7      */
  LOC_VRV_MBOX0_BB_IRQn                 = 27,      /* Loc BB Interrupt from Loc VRV Mbox0  */
  LOC_VRV_MBOX1_BB_IRQn                 = 28,      /* Loc BB Interrupt from Loc VRV Mbox1  */
  LOC_VRV_MBOX2_BB_IRQn                 = 29,      /* Loc BB Interrupt from Loc VRV Mbox2  */
  LOC_VRV_MBOX3_BB_IRQn                 = 30,      /* Loc BB Interrupt from Loc VRV Mbox3  */
  SUB_INT_DSTBT_IRQn                    = 31,      /* Sub Interrupt Distributor(1TON) Interrupt */
  VRV_RKNBCT_INTR_IRQn                  = 32,      /* VRV RKNBCT Interrupt 0               */
  DUMMAY_UART_IRQn                      = SUB_VRV_MBOX0_BB_IRQn, /* Dummy UART Interrupt */
  NUM_INTERRUPTS                        = 36       /* Maximum Interrupt                      */
} IRQn_Type;
#else
#error "you must defined SUBSOC_RV or NODE2_RV of NODE4_rv"
#endif

#endif /* end of __ASSEMBLY__ */

/*****************************************Interrupt Controller**************************/
#define CONFIG_IRQ_NUM              NUM_INTERRUPTS
#if defined(SUBSOC_RV)
#define CONFIG_PLIC_BASE            (0x1008000000UL)
#define USING_EMULATED_SOFT_IRQ     1
#else
#define CONFIG_PLIC_BASE            (0x0810000000UL)
#endif
#define CONFIG_VIC_TSPDR            (CONFIG_PLIC_BASE + 0x4000000)

/* ================================================================================ */
/* ================      Processor and Core Peripheral Section     ================ */
/* ================================================================================ */

#if defined(HAL_AP_CORE) && defined(HAL_MCU_CORE)
#error "HAL_AP_CORE and HAL_MCU_CORE only one of them can be enabled"
#endif

#if !defined(HAL_AP_CORE) && !defined(HAL_MCU_CORE)
#error "Please define HAL_AP_CORE or HAL_MCU_CORE on hal_conf.h"
#endif

#define __DCACHE_PRESENT           1
#define __ICACHE_PRESENT           1

#ifndef __ASSEMBLY__
#include "cmsis_compiler.h"
#include "csi_core.h"
#include "system_rk1820.h"
#endif /* __ASSEMBLY__ */
#include "rk1820.h"
#include "rk1820_cru.h"
#include "rk1820_icc.h"
#include "rk1820_usb.h"

/*****************************************CACHE*****************************************/
/* CACHE LINE SIZE */
#define CACHE_LINE_SHIFT                (6U)
#define CACHE_LINE_SIZE                 (0x1UL << CACHE_LINE_SHIFT)
#define CACHE_LINE_ADDR_MASK            (~(CACHE_LINE_SIZE - 1))

/* TIMER */
#define TIMER_CHAN_CNT  5

/************************************peripheral device***********************************/
#if defined(NODE2_RV) || defined(NODE4_RV)
/* Remove peripherals that node5 does not have */
#endif
/*****************************************Interconnect***********************************/
#ifndef __ASSEMBLY__
#define ICC_PRIO_MAX 8
typedef enum {
    ICC_FSPI = 0,
    ICC_GMAC,
    ICC_PCIE2_0,
    ICC_PCIE2_1,
    ICC_RGA,
    ICC_SRV_M0,
    ICC_SRV_MP,
    ICC_RKCE,
    ICC_RKDMA,
    ICC_RKJPEG,
    ICC_SDMMC,
    ICC_USB2,
    ICC_USB3,
    ICC_VRV_M0_N2,
    ICC_VRV_M0_N4,
    ICC_VRV_MP_N2,
    ICC_VRV_MP_N4,
    ICC_NPU_M0_N0,
    ICC_NPU_M0_N1,
    ICC_NPU_M0_N2,
    ICC_NPU_M0_N3,
    ICC_NPU_M0_N4,
    ICC_NPU_M0_N5,
    ICC_NPU_M0_N6,
    ICC_NPU_M0_N7,
    ICC_NPU_M1_N0,
    ICC_NPU_M1_N1,
    ICC_NPU_M1_N2,
    ICC_NPU_M1_N3,
    ICC_NPU_M1_N4,
    ICC_NPU_M1_N5,
    ICC_NPU_M1_N6,
    ICC_NPU_M1_N7,
    ICC_NPU_M2_N0,
    ICC_NPU_M2_N1,
    ICC_NPU_M2_N2,
    ICC_NPU_M2_N3,
    ICC_NPU_M2_N4,
    ICC_NPU_M2_N5,
    ICC_NPU_M2_N6,
    ICC_NPU_M2_N7,
    ICC_NPU_M3_N0,
    ICC_NPU_M3_N1,
    ICC_NPU_M3_N2,
    ICC_NPU_M3_N3,
    ICC_NPU_M3_N4,
    ICC_NPU_M3_N5,
    ICC_NPU_M3_N6,
    ICC_NPU_M3_N7,
    ICC_RKMESH_N0,
    ICC_RKMESH_N1,
    ICC_RKMESH_N2,
    ICC_RKMESH_N3,
    ICC_RKMESH_N4,
    ICC_RKMESH_N5,
    ICC_RKMESH_N6,
    ICC_RKMESH_N7,
    ICC_ID_MAX,
} eICC_Id;
#endif /* __ASSEMBLY__ */

/****************************************************************************************/
/*                                                                                      */
/*                                Module Address Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Memory Base */
#define PCIE0_SLV_BASE             0x1010000000UL   /* PCIe0 slave base address                */
#define PCIE1_SLV_BASE             0x1018000000UL   /* PCIe1 slave base address                */
#define PCIE0_DBI_BASE             0x1021000000UL   /* PCIe0 dbi base address                  */
#define PCIE1_DBI_BASE             0x1023000000UL   /* PCIe1 dbi base address                  */
#define PCIE0_APB_BASE             0x1031C50000UL   /* PCIe0 apb base address                  */
#define PCIE1_APB_BASE             0x1031C80000UL   /* PCIe1 apb base address                  */
#define USB_PHY_APB_BASE           0x1031C10000UL   /* USB2.0 PHY base address                 */
#define COMB_PIPE_PHY0_BASE        0x1031C30000UL   /* USB3.0 and PCIe0 ComboPHY0 base address */
#define COMB_PIPE_PHY0_GRF_BASE    0x1031C40000UL   /* PIPE PHY GRF0 base address              */
#define COMB_PIPE_PHY1_BASE        0x1031C60000UL   /* USB3.0 and PCIe1 ComboPHY1 base address */
#define COMB_PIPE_PHY1_GRF_BASE    0x1031C70000UL   /* PIPE PHY GRF1 base address              */
#define PCIE0_SLV_HIGH_MEM_BASE    0x1100000000UL   /* PCIe0 slave high memory base address    */
#define PCIE1_SLV_HIGH_MEM_BASE    0x1180000000UL   /* PCIe1 slave high memory base address    */

#define DMA_UART0_RX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART0_RX])
#define DMA_UART0_TX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART0_TX])
#define DMA_UART1_RX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART1_RX])
#define DMA_UART1_TX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART1_TX])
#define DMA_UART2_RX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART2_RX])
#define DMA_UART2_TX          ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_UART2_TX])
#define DMA_SPI0_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SPI0_RX])
#define DMA_SPI0_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SPI0_TX])
#define DMA_SPI1_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SPI1_RX])
#define DMA_SPI1_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SPI1_TX])
#define DMA_I2C0_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C0_RX])
#define DMA_I2C0_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C0_TX])
#define DMA_I2C1_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C1_RX])
#define DMA_I2C1_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C1_TX])
#define DMA_I2C2_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C2_RX])
#define DMA_I2C2_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C2_TX])
#define DMA_I2C3_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C3_RX])
#define DMA_I2C3_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C3_TX])
#define DMA_I2C4_RX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C4_RX])
#define DMA_I2C4_TX           ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_I2C4_TX])
#define DMA_SAI_RX            ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SAI_RX])
#define DMA_SAI_TX            ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_SAI_TX])
#define DMA_MDMA0             ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_MDMA0])
#define DMA_MDMA1             ((struct DMA_LCH *) &DMA->LCH[DMA_REQ_MDMA1])

/****************************************************************************************/
/*                                                                                      */
/*                               Module Variable Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Module Variable Define */

/****************************************************************************************/
/*                                                                                      */
/*                               Register Bitmap Section                                */
/*                                                                                      */
/****************************************************************************************/
/******************************************CRU*******************************************/
#define CRU_REGION_SIZE 0x1000
#define PLL_INPUT_OSC_RATE (24 * 1000 * 1000)
#define CRU_CLK_USE_CON_BANK
#define CRU_CLK_USE_MESH
#define CRU_NPU_CLK_USE_NNS
#define CLK64(mux, div) ((((mux) & 0xffffffffULL) << 32) | ((div) & 0xffffffffULL))

#ifndef __ASSEMBLY__
typedef enum CLOCK_Name {
    CLK_INVALID = 0U,
    PLL_GPLL,
    PLL_MPLL,
    PLL_DPLL,
    PLL_L0PLL,
    TCLK_WDT,
    TCLK_WDT_LOCSYS,

    CLK_DRAM_REFRESH     = CLK64(CLK_DRAM_REFRESH_SEL, CLK_DRAM_REFRESH_DIV),
    SCLK_APB2ASB_SLV_IP3 = CLK64(SCLK_APB2ASB_SLV_IP3_SEL, SCLK_APB2ASB_SLV_IP3_DIV),
    CLK_MATRIX_50M       = CLK64(CLK_GPLL_DIV20_SEL, CLK_GPLL_DIV20_DIV),
    CLK_MATRIX_100M      = CLK64(CLK_GPLL_DIV10_SEL, CLK_GPLL_DIV10_DIV),
    CLK_MATRIX_200M      = CLK64(CLK_DPLL_DIV4_SEL, CLK_DPLL_DIV4_DIV),
    CLK_MATRIX_400M      = CLK64(CLK_DPLL_DIV2_SEL, CLK_DPLL_DIV2_DIV),

    CLK_GMAC_125M       = CLK64(CLK_MATRIX_GMAC_125M_SRC_SEL, CLK_MATRIX_GMAC_125M_SRC_DIV),
    REFCLKO25M_GMAC_OUT = CLK64(REFCLKO25M_GMAC_OUT_SEL, REFCLKO25M_GMAC_OUT_DIV),

    ACLK_TOP_ROOT        = CLK64(ACLK_TOP_ROOT_SEL, ACLK_TOP_ROOT_DIV),
    PCLK_TOP_ROOT        = CLK64(PCLK_TOP_ROOT_SEL, 0U),
    HCLK_TOP_ROOT        = CLK64(HCLK_TOP_ROOT_SEL, 0U),
    CLK_AUDIO_FRAC0      = CLK64(CLK_MATRIX_AUDIO_FRAC_0_SEL, CLK_MATRIX_AUDIO_FRAC_0_DIV),
    CLK_UART_FRAC0       = CLK64(CLK_MATRIX_UART_FRAC_0_SEL, CLK_MATRIX_UART_FRAC_0_DIV),
    CLK_UART_FRAC1       = CLK64(CLK_MATRIX_UART_FRAC_1_SEL, CLK_MATRIX_UART_FRAC_1_DIV),
    CLK_UART_FRAC2       = CLK64(CLK_MATRIX_UART_FRAC_2_SEL, CLK_MATRIX_UART_FRAC_2_DIV),
    SCLK_APB2ASB_MST_IP3 = CLK64(SCLK_APB2ASB_MST_IP3_SEL, SCLK_APB2ASB_MST_IP3_DIV),

    ACLK_PERI_ROOT = CLK64(ACLK_PERI_ROOT_SEL, ACLK_PERI_ROOT_DIV),
    HCLK_PERI_ROOT = CLK64(HCLK_PERI_ROOT_SEL, 0U),
    PCLK_PERI_ROOT = CLK64(PCLK_PERI_ROOT_SEL, 0U),
    CLK_SMBUS      = CLK64(CLK_SMBUS_SEL, 0U),

    /* bus */
    CLK_I2C0 = CLK64(CLK_I2C0_SEL, 0U),
    CLK_I2C1 = CLK64(CLK_I2C1_SEL, 0U),
    CLK_I2C2 = CLK64(CLK_I2C2_SEL, 0U),
    CLK_I2C3 = CLK64(CLK_I2C3_SEL, 0U),
    CLK_I2C4 = CLK64(CLK_I2C4_SEL, 0U),

    CLK_TSADC        = CLK64(CLK_TSADC_SEL, CLK_TSADC_DIV),
    SCLK_UART0       = CLK64(SCLK_UART0_SEL, SCLK_UART0_DIV),
    SCLK_UART1       = CLK64(SCLK_UART1_SEL, SCLK_UART1_DIV),
    SCLK_UART2       = CLK64(SCLK_UART2_SEL, SCLK_UART2_DIV),
    MCLK_SAI_SRC     = CLK64(MCLK_SAI_SRC_SEL, MCLK_SAI_SRC_DIV),
    MCLK_SAI         = CLK64(MCLK_SAI_SEL, 0U),
    CLK_SPI0         = CLK64(CLK_SPI0_SEL, 0U),
    CLK_SPI1         = CLK64(CLK_SPI1_SEL, 0U),
    CLK_PWM          = CLK64(CLK_PWM_SEL, 0U),
    CLK_TIMER0_ROOT  = CLK64(CLK_TIMER0_ROOT_SEL, 0U),
    CLK_GMAC_PTP_REF = CLK64(CLK_GMAC_PTP_REF_SRC_SEL, CLK_GMAC_PTP_REF_SRC_DIV),

    CCLK_SRC_SDMMC0         = CLK64(CCLK_SRC_SDMMC0_SEL, CCLK_SRC_SDMMC0_DIV),
    SCLK_FSPI_X2            = CLK64(SCLK_FSPI_X2_SEL, SCLK_FSPI_X2_DIV),
    CLK_PCIE0_100M_SRC      = CLK64(0U, CLK_MATRIX_PCIE0_100M_SRC_DIV),
    CLK_PCIE1_100M_SRC      = CLK64(0U, CLK_MATRIX_PCIE1_100M_SRC_DIV),
    CLK_REF_PCIE0_INNER_PHY = CLK64(CLK_REF_PCIE0_INNER_PHY_SEL, 0U),
    CLK_REF_PCIE1_INNER_PHY = CLK64(CLK_REF_PCIE1_INNER_PHY_SEL, 0U),

    CLK_CORE_SRC        = CLK64(CLK_CORE_SRC_SEL, CLK_CORE_SRC_DIV),
    PCLK_CORE_ROOT      = CLK64(0U, PCLK_CORE_ROOT_DIV),
    SCLK_APB2ASB_MST    = CLK64(SCLK_APB2ASB_MST_SEL, SCLK_APB2ASB_MST_DIV),
    CLK_CORE            = CLK64(CLK_PLL_CPU_CORE_SEL, 0U),
    CLK_CORE_PVTPLL_SRC = CLK64(CLK_CORE_PVTPLL_SRC_SEL, 0U),

    CLK_PIC_CORE     = CLK64(CLK_PIC_CORE_SEL, CLK_PIC_CORE_DIV),
    ACLK_VIDEO_ROOT  = CLK64(ACLK_VIDEO_ROOT_SEL, ACLK_VIDEO_ROOT_DIV),
    CLK_CORE_RGA2E   = CLK64(CLK_CORE_RGA2E_SEL, CLK_CORE_RGA2E_DIV),
    HCLK_VIDEO_ROOT  = CLK64(HCLK_VIDEO_ROOT_SEL, 0U),
    PCLK_PMU_ROOT    = CLK64(PCLK_PMU_ROOT_SEL, 0U),
    CLK_PMU          = CLK64(CLK_PMU_SEL, 0U),
    ACLK_PHP_ROOT    = CLK64(ACLK_PHP_ROOT_SEL, ACLK_PHP_ROOT_DIV),
    PCLK_PHP_ROOT    = CLK64(PCLK_PHP_ROOT_SEL, 0U),
    ACLK_CE_ROOT     = CLK64(ACLK_CE_ROOT_SEL, ACLK_CE_ROOT_DIV),
    HCLK_CE_ROOT     = CLK64(HCLK_CE_ROOT_SEL, 0U),
    PCLK_CE_ROOT     = CLK64(PCLK_CE_ROOT_SEL, 0U),
    CLK_PKA_CRYPTO_S = CLK64(CLK_PKA_CRYPTO_S_SEL, 0U),

    /* locsys */
    ACLK_NBCT_ROOT             = CLK64(ACLK_NBCT_ROOT_SEL, ACLK_NBCT_ROOT_DIV),
    PCLK_ROOT_LOCSYS           = CLK64(PCLK_ROOT_LOCSYS_SEL, PCLK_ROOT_LOCSYS_DIV),
    LCLK_SUBTOLOC              = CLK64(LCLK_SUBTOLOC_BIU_SEL, LCLK_SUBTOLOC_BIU_DIV),
    CLK_RKSDRC_LOCSYS_ROOT     = CLK64(CLK_RKSDRC_LOCSYS_ROOT_SEL, CLK_RKSDRC_LOCSYS_ROOT_DIV),
    ACLK_RKSDRC_ROOT_LOCSYS    = CLK64(ACLK_RKSDRC_ROOT_LOCSYS_SEL, ACLK_RKSDRC_ROOT_LOCSYS_DIV),
    LCLK_RKSDRC_BIU            = CLK64(LCLK_RKSDRC_BIU_SEL, LCLK_RKSDRC_BIU_DIV),
    PCLK_RKSDRC_ROOT           = CLK64(PCLK_RKSDRC_ROOT_SEL, PCLK_RKSDRC_ROOT_DIV),
    ACLK_RKNN_ROOT_LOCSYS      = CLK64(ACLK_RKNN_ROOT_LOCSYS_SEL, ACLK_RKNN_ROOT_LOCSYS_DIV),
    ACLK_RKNN_LOCSYS           = CLK64(ACLK_RKNN_ROOT_SRC_SEL, 0U),
    CLK_NPU_PVTPLL_SRC_LOCSYS  = CLK64(CLK_NPU_PVTPLL_SRC_LOCSYS_SEL, 0U),
    PCLK_RKNN_ROOT             = CLK64(PCLK_RKNN_ROOT_SEL, PCLK_RKNN_ROOT_DIV),
    CLK_PIC_CORE_LOCSYS        = CLK64(CLK_PIC_CORE_LOCSYS_SEL, CLK_PIC_CORE_LOCSYS_DIV),
    CLK_CORE_SRC_LOCSYS        = CLK64(CLK_CORE_SRC_LOCSYS_SEL, CLK_CORE_SRC_LOCSYS_DIV),
    CLK_CORE_LOCSYS            = CLK64(CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL, 0U),
    CLK_CORE_PVTPLL_SRC_LOCSYS = CLK64(CLK_CORE_PVTPLL_SRC_LOCSYS_SEL, 0U),
    SCLK_APB2ASB_SLV_LOCSYS    = CLK64(SCLK_APB2ASB_SLV_LOCSYS_SEL, SCLK_APB2ASB_SLV_LOCSYS_DIV),
    LCLK_BRIDGE_BIU            = CLK64(LCLK_BRIDGE_BIU_SEL, LCLK_BRIDGE_BIU_DIV),
    ACLK_BRIDGE_BIU            = CLK64(ACLK_BRIDGE_BIU_SEL, ACLK_BRIDGE_BIU_DIV),
} eCLOCK_Name;

typedef enum PD_Id {
    PD_INVALID = 0U,
} ePD_Id;
#endif /* __ASSEMBLY__ */

#define PCLK_SARADC_CONTROL_GATE PCLK_SARADC_GATE

/****************************************WDT*********************************************/
#define GLB_RST_SND_WDT GLB_RST_SND_WDT0
#define GLB_RST_FST_WDT GLB_RST_FST_WDT0

/***************************************SUB MBOX*****************************************/
/* AP: SRV, BB: VRV2 */
#define SUB_SRV_VRV2_MBOX0    MBOX80
#define SUB_SRV_VRV2_MBOX1    MBOX81
#define SUB_SRV_VRV2_MBOX2    MBOX82
#define SUB_SRV_VRV2_MBOX3    MBOX83
#define SUB_SRV_VRV2_MBOX4    MBOX84
#define SUB_SRV_VRV2_MBOX5    MBOX85
#define SUB_SRV_VRV2_MBOX6    MBOX86
#define SUB_SRV_VRV2_MBOX7    MBOX87

/* AP: SRV, BB: VRV4 */
#define SUB_SRV_VRV4_MBOX0    MBOX90
#define SUB_SRV_VRV4_MBOX1    MBOX91
#define SUB_SRV_VRV4_MBOX2    MBOX92
#define SUB_SRV_VRV4_MBOX3    MBOX93
#define SUB_SRV_VRV4_MBOX4    MBOX94
#define SUB_SRV_VRV4_MBOX5    MBOX95
#define SUB_SRV_VRV4_MBOX6    MBOX96
#define SUB_SRV_VRV4_MBOX7    MBOX97

/***************************************LOC MBOX*****************************************/
/* AP: VRV2, BB: VRV4 */
#define LOC_VRV2_VRV4_MBOX0    MBOX100
#define LOC_VRV2_VRV4_MBOX1    MBOX101
#define LOC_VRV2_VRV4_MBOX2    MBOX102
#define LOC_VRV2_VRV4_MBOX3    MBOX103

/* AP: VRV4, BB: VRV2 */
#define LOC_VRV4_VRV2_MBOX0    MBOX110
#define LOC_VRV4_VRV2_MBOX1    MBOX111
#define LOC_VRV4_VRV2_MBOX2    MBOX112
#define LOC_VRV4_VRV2_MBOX3    MBOX113

#define LOC_VRV2_WDT      ((struct WDT_REG *)0xc80220000)
#define LOC_VRV4_WDT      ((struct WDT_REG *)0xd00220000)

#define WDT0_IRQn WDT_IRQn
#define WDT_CR_WDT_EN_MASK WDT_CR_EN_MASK

#if defined(SUBSOC_RV)
#define MBOX_CNT           16	/* Total Mailbox in SoC */
#undef IS_MBOX_INSTANCE
#define IS_MBOX_INSTANCE(instance) (((instance) == SUB_SRV_VRV2_MBOX0) || ((instance) == SUB_SRV_VRV2_MBOX1) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX2) || ((instance) == SUB_SRV_VRV2_MBOX3) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX4) || ((instance) == SUB_SRV_VRV2_MBOX5) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX6) || ((instance) == SUB_SRV_VRV2_MBOX7) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX0) || ((instance) == SUB_SRV_VRV4_MBOX1) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX2) || ((instance) == SUB_SRV_VRV4_MBOX3) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX4) || ((instance) == SUB_SRV_VRV4_MBOX5) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX6) || ((instance) == SUB_SRV_VRV4_MBOX7))
#define PCLK_WDT TCLK_WDT

#define CRU_GLB_SRST_FST_VALUE_OFFSET  SUBSYS_CRU_GLB_SRST_FST_VALUE_OFFSET
#define CRU_GLB_SRST_SND_VALUE_OFFSET  SUBSYS_CRU_GLB_SRST_SND_VALUE_OFFSET
#define CRU SUBSYS_CRU
#elif defined(NODE2_RV) || defined(NODE4_RV)
#define MBOX_CNT           16       /* Total Mailbox in SoC */
#undef IS_MBOX_INSTANCE
#undef WDT
#undef IS_WDT_INSTANCE
#undef PCLK_WDT
#undef GLB_RST_FST_WDT
#undef GLB_RST_SND_WDT
#define PCLK_WDT TCLK_WDT_LOCSYS
#if defined(NODE2_RV)
#define IS_MBOX_INSTANCE(instance) (((instance) == SUB_SRV_VRV2_MBOX0) || ((instance) == SUB_SRV_VRV2_MBOX1) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX2) || ((instance) == SUB_SRV_VRV2_MBOX3) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX4) || ((instance) == SUB_SRV_VRV2_MBOX5) || \
                                    ((instance) == SUB_SRV_VRV2_MBOX6) || ((instance) == SUB_SRV_VRV2_MBOX7) || \
                                    ((instance) == LOC_VRV2_VRV4_MBOX0) || ((instance) == LOC_VRV2_VRV4_MBOX1) || \
                                    ((instance) == LOC_VRV2_VRV4_MBOX2) || ((instance) == LOC_VRV2_VRV4_MBOX3) || \
                                    ((instance) == LOC_VRV4_VRV2_MBOX0) || ((instance) == LOC_VRV4_VRV2_MBOX1) || \
                                    ((instance) == LOC_VRV4_VRV2_MBOX2) || ((instance) == LOC_VRV4_VRV2_MBOX3))
#define WDT LOC_VRV2_WDT
#define GLB_RST_FST_WDT GLB_RST_FST_WDT1
#define GLB_RST_SND_WDT GLB_RST_SND_WDT1
#define IS_WDT_INSTANCE(instance) ((instance) == LOC_VRV2_WDT)
#else
#define IS_MBOX_INSTANCE(instance) (((instance) == SUB_SRV_VRV4_MBOX0) || ((instance) == SUB_SRV_VRV4_MBOX1) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX2) || ((instance) == SUB_SRV_VRV4_MBOX3) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX4) || ((instance) == SUB_SRV_VRV4_MBOX5) || \
                                    ((instance) == SUB_SRV_VRV4_MBOX6) || ((instance) == SUB_SRV_VRV4_MBOX7) || \
                                    ((instance) == LOC_VRV2_VRV4_MBOX0) || ((instance) == LOC_VRV2_VRV4_MBOX1) || \
                                    ((instance) == LOC_VRV2_VRV4_MBOX2) || ((instance) == LOC_VRV2_VRV4_MBOX3) || \
                                    ((instance) == LOC_VRV4_VRV2_MBOX0) || ((instance) == LOC_VRV4_VRV2_MBOX1) || \
                                    ((instance) == LOC_VRV4_VRV2_MBOX2) || ((instance) == LOC_VRV4_VRV2_MBOX3))
#define WDT LOC_VRV4_WDT
#define GLB_RST_FST_WDT GLB_RST_FST_WDT2
#define GLB_RST_SND_WDT GLB_RST_SND_WDT2
#define IS_WDT_INSTANCE(instance) ((instance) == LOC_VRV4_WDT)
#endif
#endif

/***************************************INT DSTBT&CLECT*****************************************/
#define VRV_INT_CLECT         VRVINTCLECT
#define SRV_INT_DSTBT         SRVINTDSTBT
#define SRV_INT_CLECT         SRVINTCLECT

#ifndef __ASSEMBLY__
/* bit index for INT_DSTBT&CLECT */
typedef enum
{
    SRV = 1,
    VRV0,
    VRV1,
    NRV0,
    NRV1,
    NRV2,
    NRV3,
    NRV4,
    NRV5,
    NRV6,
    NRV7,
    RV_ID_MAX
} eRV_ID;
#endif

/******************************************FSPI******************************************/
#define FSPI_CHIP_CNT                            (2)

/******************************************GPIO*****************************************/
#define GPIO_REGION_SIZE                         (0x1000)
#define IOC_REGION_SIZE                          (0x1000)

/****************************************************************************************/
/*                                                                                      */
/*                           Platform Differences Section                               */
/*                                                                                      */
/****************************************************************************************/

/******************************************TSADC*****************************************/
#define TSADC_SING_TEMP

/******************************************SARADC****************************************/
#define SARADC_ITEST_CHN                         (7)

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __SOC_H */
