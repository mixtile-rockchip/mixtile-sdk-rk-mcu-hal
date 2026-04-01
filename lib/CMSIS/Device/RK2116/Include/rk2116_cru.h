/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef __RK2116_CRU_H
#define __RK2116_CRU_H

// ========================= CRU module definition bank=0 =========================
// CRU_SOFTRST_CON00(Offset:0xA00)

// CRU_SOFTRST_CON01(Offset:0xA04)
#define SRST_PMU_SRSTN_REQ                       0x00000010

// CRU_SOFTRST_CON03(Offset:0xA0C)
#define SRST_ARESETN_DSP_NIU                     0x00000032
#define SRST_PRESETN_DSP_NIU                     0x00000033
#define SRST_BRESETN_DSP0                        0x00000034
#define SRST_DRESETN_DSP0                        0x00000035
#define SRST_RESETN_JTAG_DSP0                    0x00000036
#define SRST_BRESETN_DSP1                        0x00000038
#define SRST_DRESETN_DSP1                        0x00000039
#define SRST_RESETN_JTAG_DSP1                    0x0000003A
#define SRST_ARESETN_DSMC                        0x0000003D
#define SRST_PRESETN_DSMC                        0x0000003E
#define SRST_PRESETN_DSP0_INT                    0x0000003F

// CRU_SOFTRST_CON04(Offset:0xA10)
#define SRST_PRESETN_DSP1_INT                    0x00000040
#define SRST_PRESETN_DSP_GRF                     0x00000041
#define SRST_PRESETN_DSP_IOC                     0x00000043
#define SRST_PRESETN_WDT1                        0x00000044
#define SRST_TRESETN_WDT1                        0x00000045
#define SRST_PRESETN_WDT2                        0x00000046
#define SRST_TRESETN_WDT2                        0x00000047
#define SRST_RESETN_REF_PVTPLL_DSP               0x00000048
#define SRST_RESETN_TEST_JUDGE_24M_DSP           0x00000049
#define SRST_RESETN_TEST_JUDGE_DSP               0x0000004A

// CRU_SOFTRST_CON06(Offset:0xA18)
#define SRST_ARESETN_BUS_NIU                     0x00000063
#define SRST_HRESETN_BUS_NIU                     0x00000064
#define SRST_CORERESETN_N320                     0x00000066
#define SRST_PORESETN_N320                       0x00000067
#define SRST_ARESETN_SHRM                        0x0000006D

// CRU_SOFTRST_CON07(Offset:0xA1C)
#define SRST_PRESETN_BUS_GRF                     0x00000072
#define SRST_PRESETN_OTPC_NS                     0x00000073
#define SRST_RESETN_SBPI_OTPC_NS                 0x00000074
#define SRST_RESETN_USER_OTPC_NS                 0x00000075
#define SRST_HRESETN_TRNG_NS                     0x0000007C

// CRU_SOFTRST_CON08(Offset:0xA20)
#define SRST_HRESETN_CRYPTO                      0x00000083
#define SRST_RESETN_FLEXBUS                      0x00000084
#define SRST_ARESETN_FLEXBUS                     0x00000086
#define SRST_HRESETN_FLEXBUS                     0x00000087
#define SRST_RESETN_FLEXBUS_LS0                  0x00000088
#define SRST_RESETN_FLEXBUS_LS1                  0x00000089
#define SRST_RESETN_FLEXBUS_LS2                  0x0000008A
#define SRST_RESETN_FLEXBUS_LS3                  0x0000008B
#define SRST_ARESETN_VOP                         0x0000008C
#define SRST_HRESETN_VOP                         0x0000008D
#define SRST_DRESETN_VOP                         0x0000008E
#define SRST_HRESETN_USBOTG                      0x0000008F

// CRU_SOFTRST_CON09(Offset:0xA24)
#define SRST_RESETN_USBOTG_ADP                   0x00000091
#define SRST_PRESETN_USBPHY                      0x00000092
#define SRST_RESETN_USBPHY_POR                   0x00000093
#define SRST_RESETN_USBPHY_OTG                   0x00000094
#define SRST_PRESETN_SPI0                        0x00000095
#define SRST_PRESETN_I2C2APB                     0x00000096
#define SRST_PRESETN_MAILBOX                     0x00000098
#define SRST_PRESETN_SPINLOCK                    0x00000099
#define SRST_PRESETN_RKTIMER0                    0x0000009A
#define SRST_RESETN_RKTIMER0_CH0                 0x0000009B
#define SRST_RESETN_RKTIMER0_CH1                 0x0000009C
#define SRST_RESETN_RKTIMER0_CH2                 0x0000009D
#define SRST_RESETN_RKTIMER0_CH3                 0x0000009E
#define SRST_PRESETN_RKTIMER1                    0x0000009F

// CRU_SOFTRST_CON10(Offset:0xA28)
#define SRST_RESETN_RKTIMER1_CH0                 0x000000A0
#define SRST_RESETN_RKTIMER1_CH1                 0x000000A1
#define SRST_RESETN_RKTIMER1_CH2                 0x000000A2
#define SRST_RESETN_RKTIMER1_CH3                 0x000000A3
#define SRST_PRESETN_WDT0                        0x000000A9
#define SRST_TRESETN_WDT0                        0x000000AA
#define SRST_PRESETN_GPIO5                       0x000000AB
#define SRST_DBRESETN_GPIO5                      0x000000AC
#define SRST_PRESETN_TSADC                       0x000000AD
#define SRST_RESETN_TSADC                        0x000000AE

// CRU_SOFTRST_CON11(Offset:0xA2C)
#define SRST_PRESETN_SARADC                      0x000000B0
#define SRST_RESETN_SARADC                       0x000000B1
#define SRST_RESETN_SARADC_PHY                   0x000000B2
#define SRST_PRESETN_BUS_IOC                     0x000000B3
#define SRST_RESETN_TEST_JUDGE_24M_BUS           0x000000B6
#define SRST_RESETN_TEST_JUDGE_BUS               0x000000B7
#define SRST_PRESETN_SPI3                        0x000000B8

// CRU_SOFTRST_CON12(Offset:0xA30)
#define SRST_RESETN_USBOTG_UTMI                  0x000000C0

// CRU_SOFTRST_CON15(Offset:0xA3C)
#define SRST_ARESETN_PERIA_NIU                   0x000000F3
#define SRST_HRESETN_PERIA_NIU                   0x000000F4
#define SRST_ARESETN_DMAC_PERIA                  0x000000F5
#define SRST_PRESETN_DMAC_PERIA                  0x000000F6
#define SRST_SRESETN_SAI0                        0x000000F7
#define SRST_HRESETN_SAI0                        0x000000F8
#define SRST_SRESETN_SAI1                        0x000000FA
#define SRST_HRESETN_SAI1                        0x000000FB
#define SRST_SRESETN_SAI2                        0x000000FD
#define SRST_HRESETN_SAI2                        0x000000FE

// CRU_SOFTRST_CON16(Offset:0xA40)
#define SRST_SRESETN_SAI3                        0x00000100
#define SRST_HRESETN_SAI3                        0x00000101
#define SRST_SRESETN_SAI4                        0x00000103
#define SRST_HRESETN_SAI4                        0x00000104
#define SRST_SRESETN_SAI5                        0x00000106
#define SRST_HRESETN_SAI5                        0x00000107
#define SRST_SRESETN_SAI6                        0x00000109
#define SRST_HRESETN_SAI6                        0x0000010A
#define SRST_SRESETN_SAI7                        0x0000010C
#define SRST_HRESETN_SAI7                        0x0000010D
#define SRST_HRESETN_PDM                         0x0000010F

// CRU_SOFTRST_CON17(Offset:0xA44)
#define SRST_MRESETN_PDM                         0x00000110
#define SRST_RESETN_PDM                          0x00000111
#define SRST_RESETN_SPDIFTX                      0x00000112
#define SRST_HRESETN_SPDIFTX                     0x00000113
#define SRST_HRESETN_SPDIFRX                     0x00000114
#define SRST_RESETN_SPDIFRX                      0x00000115
#define SRST_HRESETN_SDMMC                       0x00000117
#define SRST_PRESETN_I2C1                        0x00000118
#define SRST_RESETN_I2C1                         0x00000119
#define SRST_PRESETN_I2C2                        0x0000011A
#define SRST_RESETN_I2C2                         0x0000011B
#define SRST_PRESETN_I2C3                        0x0000011C
#define SRST_RESETN_I2C3                         0x0000011D
#define SRST_PRESETN_UART0                       0x0000011E
#define SRST_PRESETN_UART1                       0x0000011F

// CRU_SOFTRST_CON18(Offset:0xA48)
#define SRST_RESETN_UART0                        0x00000120
#define SRST_RESETN_UART1                        0x00000121
#define SRST_PRESETN_SPI1                        0x00000122
#define SRST_RESETN_SPI1                         0x00000123
#define SRST_PRESETN_GPIO1                       0x00000124
#define SRST_DBRESETN_GPIO1                      0x00000125
#define SRST_PRESETN_GPIO2                       0x00000126
#define SRST_DBRESETN_GPIO2                      0x00000127
#define SRST_RESETN_GPIO_FILTER_PERIA            0x00000128
#define SRST_PRESETN_PERIA_IOC                   0x00000129
#define SRST_PRESETN_PERIA_GRF                   0x0000012A
#define SRST_RESETN_TEST_JUDGE_24M_PERIA         0x0000012C
#define SRST_RESETN_TEST_JUDGE_PERIA             0x0000012D

// CRU_SOFTRST_CON21(Offset:0xA54)
#define SRST_ARESETN_PERIB_NIU                   0x00000153
#define SRST_HRESETN_PERIB_NIU                   0x00000154
#define SRST_ARESETN_DMAC_PERIB                  0x00000155
#define SRST_PRESETN_DMAC_PERIB                  0x00000156
#define SRST_HRESETN_ASRC0                       0x00000157
#define SRST_RESETN_ASRC0                        0x00000158
#define SRST_HRESETN_ASRC1                       0x0000015A
#define SRST_RESETN_ASRC1                        0x0000015B
#define SRST_HRESETN_ASRC2                       0x0000015D
#define SRST_RESETN_ASRC2                        0x0000015E

// CRU_SOFTRST_CON22(Offset:0xA58)
#define SRST_HRESETN_ASRC3                       0x00000160
#define SRST_RESETN_ASRC3                        0x00000161
#define SRST_HRESETN_ASRC4                       0x00000163
#define SRST_RESETN_ASRC4                        0x00000164
#define SRST_HRESETN_ASRC5                       0x00000165
#define SRST_RESETN_ASRC5                        0x00000166
#define SRST_HRESETN_ASRC6                       0x00000167
#define SRST_RESETN_ASRC6                        0x00000168
#define SRST_HRESETN_ASRC7                       0x00000169
#define SRST_RESETN_ASRC7                        0x0000016A
#define SRST_HRESETN_SFC                         0x0000016B
#define SRST_HRESETN_SFC_XIP                     0x0000016C
#define SRST_SRESETN_SFC                         0x0000016D
#define SRST_HRESETN_CAN                         0x0000016E
#define SRST_RESETN_CAN                          0x0000016F

// CRU_SOFTRST_CON23(Offset:0xA5C)
#define SRST_ARESETN_MAC                         0x00000171
#define SRST_PRESETN_I2C4                        0x00000176
#define SRST_RESETN_I2C4                         0x00000177
#define SRST_PRESETN_I2C5                        0x00000178
#define SRST_RESETN_I2C5                         0x00000179
#define SRST_PRESETN_I2C6                        0x0000017A
#define SRST_RESETN_I2C6                         0x0000017B
#define SRST_PRESETN_UART2                       0x0000017C
#define SRST_PRESETN_UART3                       0x0000017D
#define SRST_RESETN_UART2                        0x0000017E
#define SRST_RESETN_UART3                        0x0000017F

// CRU_SOFTRST_CON24(Offset:0xA60)
#define SRST_PRESETN_PWM1                        0x00000180
#define SRST_RESETN_PWM1                         0x00000181
#define SRST_PRESETN_SPI2                        0x00000186
#define SRST_RESETN_SPI2                         0x00000187
#define SRST_PRESETN_GPIO3                       0x00000188
#define SRST_DBRESETN_GPIO3                      0x00000189
#define SRST_PRESETN_GPIO4                       0x0000018A
#define SRST_DBRESETN_GPIO4                      0x0000018B
#define SRST_RESETN_GPIO_FILTER_PERIB            0x0000018C
#define SRST_PRESETN_PERIB_IOC                   0x0000018D
#define SRST_PRESETN_PERIB_GRF                   0x0000018E

// CRU_SOFTRST_CON25(Offset:0xA64)
#define SRST_RESETN_TEST_JUDGE_24M_PERIB         0x00000190
#define SRST_RESETN_TEST_JUDGE_PERIB             0x00000191

// CRU_GATE_CON00(Offset:0x800)
#define XIN_OSC0_FUNC_GATE                       0x00000001
#define CLK_GPLL_MUX_GATE                        0x00000002
#define CLK_V0PLL_MUX_GATE                       0x00000003
#define CLK_V1PLL_MUX_GATE                       0x00000004
#define CLK_INT_COMMON_MATRIX_24M_GATE           0x00000005
#define CLK_INT_COMMON_MATRIX_50M_GATE           0x00000006
#define CLK_INT_COMMON_MATRIX_100M_GATE          0x00000007
#define CLK_INT_COMMON_MATRIX_150M_GATE          0x00000008
#define CLK_INT_COMMON_MATRIX_200M_GATE          0x00000009
#define CLK_INT_VOICE_MATRIX0_GATE               0x0000000A
#define CLK_INT_VOICE_MATRIX1_GATE               0x0000000B
#define CLK_INT_VOICE_MATRIX2_GATE               0x0000000C
#define CLK_TESTOUT_GATE                         0x0000000D
#define CLK_FRAC_UART_MATRIX0_GATE               0x0000000E
#define CLK_FRAC_UART_MATRIX1_GATE               0x0000000F

// CRU_GATE_CON01(Offset:0x804)
#define CLK_FRAC_VOICE_MATRIX0_GATE              0x00000010
#define CLK_FRAC_VOICE_MATRIX1_GATE              0x00000011
#define CLK_FRAC_VOICE_MATRIX2_GATE              0x00000012
#define CLK_FRAC_COMMON_MATRIX0_GATE             0x00000014

// CRU_GATE_CON02(Offset:0x808)
#define REF_PULSE_CLK_FRAC_VOICE_MATRIX0_GATE    0x00000020
#define REF_PULSE_CLK_FRAC_VOICE_MATRIX1_GATE    0x00000021
#define REF_PULSE_CLK_FRAC_VOICE_MATRIX2_GATE    0x00000022
#define REF_PULSE_CLK_FRAC_COMMON_MATRIX0_GATE   0x00000023

// CRU_GATE_CON03(Offset:0x80C)
#define CLK_DSP_SRC_DIV_GATE                     0x00000030
#define PCLK_DSP_ROOT_GATE                       0x00000031
#define ACLK_DSP_NIU_GATE                        0x00000032
#define PCLK_DSP_NIU_GATE                        0x00000033
#define CLK_DSP0_GATE                            0x00000034
#define CLK_JTAG_DSP0_GATE                       0x00000037
#define CLK_DSP1_GATE                            0x00000038
#define CLK_JTAG_DSP1_GATE                       0x0000003B
#define CLK_DSMC_GATE                            0x0000003C
#define ACLK_DSMC_GATE                           0x0000003D
#define PCLK_DSMC_GATE                           0x0000003E
#define PCLK_DSP0_INT_GATE                       0x0000003F

// CRU_GATE_CON04(Offset:0x810)
#define PCLK_DSP1_INT_GATE                       0x00000040
#define PCLK_DSP_GRF_GATE                        0x00000041
#define CLK_DSP_DLYLINE_DSMC_GATE                0x00000042
#define PCLK_DSP_IOC_GATE                        0x00000043
#define PCLK_WDT1_GATE                           0x00000044
#define TCLK_WDT1_GATE                           0x00000045
#define PCLK_WDT2_GATE                           0x00000046
#define TCLK_WDT2_GATE                           0x00000047
#define CLK_REF_PVTPLL_DSP_GATE                  0x00000048
#define PCLK_DSP0_DBG_GATE                       0x0000004B
#define PCLK_DSP1_DBG_GATE                       0x0000004C

// CRU_GATE_CON06(Offset:0x818)
#define ACLK_BUS_ROOT_GATE                       0x00000060
#define HCLK_BUS_ROOT_GATE                       0x00000061
#define PCLK_BUS_ROOT_GATE                       0x00000062
#define ACLK_BUS_NIU_GATE                        0x00000063
#define HCLK_BUS_NIU_GATE                        0x00000064
#define CLK_N320_GATE                            0x00000066
#define DBGTCLK_N320_GATE                        0x0000006A
#define CLK_JTAG_N320_GATE                       0x0000006B
#define ACLK_SHRM_GATE                           0x0000006D

// CRU_GATE_CON07(Offset:0x81C)
#define PCLK_BUS_GRF_GATE                        0x00000072
#define PCLK_OTPC_NS_GATE                        0x00000073
#define CLK_SBPI_OTPC_NS_GATE                    0x00000074
#define HCLK_TRNG_NS_GATE                        0x0000007C

// CRU_GATE_CON08(Offset:0x820)
#define HCLK_CRYPTO_GATE                         0x00000083
#define CLK_FLEXBUS_TX_GATE                      0x00000084
#define CLK_FLEXBUS_RX_GATE                      0x00000085
#define ACLK_FLEXBUS_GATE                        0x00000086
#define HCLK_FLEXBUS_GATE                        0x00000087
#define CLK_FLEXBUS_LS0_GATE                     0x00000088
#define CLK_FLEXBUS_LS1_GATE                     0x00000089
#define CLK_FLEXBUS_LS2_GATE                     0x0000008A
#define CLK_FLEXBUS_LS3_GATE                     0x0000008B
#define ACLK_VOP_GATE                            0x0000008C
#define HCLK_VOP_GATE                            0x0000008D
#define DCLK_VOP_GATE                            0x0000008E
#define HCLK_USBOTG_GATE                         0x0000008F

// CRU_GATE_CON09(Offset:0x824)
#define HCLK_USBOTG_PMU_GATE                     0x00000090
#define CLK_USBOTG_ADP_GATE                      0x00000091
#define PCLK_USBPHY_GATE                         0x00000092
#define PCLK_SPI0_GATE                           0x00000095
#define PCLK_I2C2APB_GATE                        0x00000096
#define PCLK_MAILBOX_GATE                        0x00000098
#define PCLK_SPINLOCK_GATE                       0x00000099
#define PCLK_RKTIMER0_GATE                       0x0000009A
#define CLK_RKTIMER0_CH0_GATE                    0x0000009B
#define CLK_RKTIMER0_CH1_GATE                    0x0000009C
#define CLK_RKTIMER0_CH2_GATE                    0x0000009D
#define CLK_RKTIMER0_CH3_GATE                    0x0000009E
#define PCLK_RKTIMER1_GATE                       0x0000009F

// CRU_GATE_CON10(Offset:0x828)
#define CLK_RKTIMER1_CH0_GATE                    0x000000A0
#define CLK_RKTIMER1_CH1_GATE                    0x000000A1
#define CLK_RKTIMER1_CH2_GATE                    0x000000A2
#define CLK_RKTIMER1_CH3_GATE                    0x000000A3
#define PCLK_WDT0_GATE                           0x000000A9
#define TCLK_WDT0_GATE                           0x000000AA
#define PCLK_GPIO5_GATE                          0x000000AB
#define DBCLK_GPIO5_GATE                         0x000000AC
#define PCLK_TSADC_GATE                          0x000000AD
#define CLK_TSADC_GATE                           0x000000AE
#define CLK_TSADC_TSEN_GATE                      0x000000AF

// CRU_GATE_CON11(Offset:0x82C)
#define PCLK_SARADC_GATE                         0x000000B0
#define CLK_SARADC_GATE                          0x000000B1
#define PCLK_BUS_IOC_GATE                        0x000000B3
#define CLK_BUS_DLYLINE_FLEXBUS_GATE             0x000000B4
#define PCLK_SPI3_GATE                           0x000000B5

// CRU_GATE_CON15(Offset:0x83C)
#define ACLK_PERIA_ROOT_GATE                     0x000000F0
#define HCLK_PERIA_ROOT_GATE                     0x000000F1
#define PCLK_PERIA_ROOT_GATE                     0x000000F2
#define ACLK_PERIA_NIU_GATE                      0x000000F3
#define HCLK_PERIA_NIU_GATE                      0x000000F4
#define ACLK_DMAC_PERIA_GATE                     0x000000F5
#define PCLK_DMAC_PERIA_GATE                     0x000000F6
#define SCLK_SAI0_GATE                           0x000000F7
#define HCLK_SAI0_GATE                           0x000000F8
#define MCLK_OUT_SAI0_GATE                       0x000000F9
#define SCLK_SAI1_GATE                           0x000000FA
#define HCLK_SAI1_GATE                           0x000000FB
#define MCLK_OUT_SAI1_GATE                       0x000000FC
#define SCLK_SAI2_GATE                           0x000000FD
#define HCLK_SAI2_GATE                           0x000000FE
#define MCLK_OUT_SAI2_GATE                       0x000000FF

// CRU_GATE_CON16(Offset:0x840)
#define SCLK_SAI3_GATE                           0x00000100
#define HCLK_SAI3_GATE                           0x00000101
#define MCLK_OUT_SAI3_GATE                       0x00000102
#define SCLK_SAI4_GATE                           0x00000103
#define HCLK_SAI4_GATE                           0x00000104
#define MCLK_OUT_SAI4_GATE                       0x00000105
#define SCLK_SAI5_GATE                           0x00000106
#define HCLK_SAI5_GATE                           0x00000107
#define MCLK_OUT_SAI5_GATE                       0x00000108
#define SCLK_SAI6_GATE                           0x00000109
#define HCLK_SAI6_GATE                           0x0000010A
#define MCLK_OUT_SAI6_GATE                       0x0000010B
#define SCLK_SAI7_GATE                           0x0000010C
#define HCLK_SAI7_GATE                           0x0000010D
#define MCLK_OUT_SAI7_GATE                       0x0000010E
#define HCLK_PDM_GATE                            0x0000010F

// CRU_GATE_CON17(Offset:0x844)
#define MCLK_PDM_GATE                            0x00000110
#define CLKOUT_PDM_GATE                          0x00000111
#define MCLK_SPDIFTX_GATE                        0x00000112
#define HCLK_SPDIFTX_GATE                        0x00000113
#define HCLK_SPDIFRX_GATE                        0x00000114
#define MCLK_SPDIFRX_GATE                        0x00000115
#define CCLK_SRC_SDMMC_GATE                      0x00000116
#define HCLK_SDMMC_GATE                          0x00000117
#define PCLK_I2C1_GATE                           0x00000118
#define CLK_I2C1_GATE                            0x00000119
#define PCLK_I2C2_GATE                           0x0000011A
#define CLK_I2C2_GATE                            0x0000011B
#define PCLK_I2C3_GATE                           0x0000011C
#define CLK_I2C3_GATE                            0x0000011D
#define PCLK_UART0_GATE                          0x0000011E
#define PCLK_UART1_GATE                          0x0000011F

// CRU_GATE_CON18(Offset:0x848)
#define SCLK_UART0_SRC_GATE                      0x00000120
#define SCLK_UART1_SRC_GATE                      0x00000121
#define PCLK_SPI1_GATE                           0x00000122
#define CLK_SPI1_GATE                            0x00000123
#define PCLK_GPIO1_GATE                          0x00000124
#define DBCLK_GPIO1_GATE                         0x00000125
#define PCLK_GPIO2_GATE                          0x00000126
#define DBCLK_GPIO2_GATE                         0x00000127
#define CLK_GPIO_FILTER_PERIA_GATE               0x00000128
#define PCLK_PERIA_IOC_GATE                      0x00000129
#define PCLK_PERIA_GRF_GATE                      0x0000012A
#define CLK_PERIA_DLYLINE_SDMMC_GATE             0x0000012B

// CRU_GATE_CON20(Offset:0x850)
#define CLK_ASRC_ROOT_GATE                       0x00000140

// CRU_GATE_CON21(Offset:0x854)
#define ACLK_PERIB_ROOT_GATE                     0x00000150
#define HCLK_PERIB_ROOT_GATE                     0x00000151
#define PCLK_PERIB_ROOT_GATE                     0x00000152
#define ACLK_PERIB_NIU_GATE                      0x00000153
#define HCLK_PERIB_NIU_GATE                      0x00000154
#define ACLK_DMAC_PERIB_GATE                     0x00000155
#define PCLK_DMAC_PERIB_GATE                     0x00000156
#define HCLK_ASRC0_GATE                          0x00000157
#define CLK_ASRC0_GATE                           0x00000158
#define MCLK_ASRC0_GATE                          0x00000159
#define HCLK_ASRC1_GATE                          0x0000015A
#define CLK_ASRC1_GATE                           0x0000015B
#define MCLK_ASRC1_GATE                          0x0000015C
#define HCLK_ASRC2_GATE                          0x0000015D
#define CLK_ASRC2_GATE                           0x0000015E
#define MCLK_ASRC2_GATE                          0x0000015F

// CRU_GATE_CON22(Offset:0x858)
#define HCLK_ASRC3_GATE                          0x00000160
#define CLK_ASRC3_GATE                           0x00000161
#define MCLK_ASRC3_GATE                          0x00000162
#define HCLK_ASRC4_GATE                          0x00000163
#define CLK_ASRC4_GATE                           0x00000164
#define HCLK_ASRC5_GATE                          0x00000165
#define CLK_ASRC5_GATE                           0x00000166
#define HCLK_ASRC6_GATE                          0x00000167
#define CLK_ASRC6_GATE                           0x00000168
#define HCLK_ASRC7_GATE                          0x00000169
#define CLK_ASRC7_GATE                           0x0000016A
#define HCLK_SFC_GATE                            0x0000016B
#define HCLK_SFC_XIP_GATE                        0x0000016C
#define SCLK_SFC_GATE                            0x0000016D
#define HCLK_CAN_GATE                            0x0000016E
#define CLK_CAN_GATE                             0x0000016F

// CRU_GATE_CON23(Offset:0x85C)
#define CLK_MAC_ROOT_GATE                        0x00000170
#define ACLK_MAC_GATE                            0x00000171
#define PCLK_MAC_GATE                            0x00000172
#define CLK_MAC_GATE                             0x00000173
#define CLK_MAC_PTP_ROOT_GATE                    0x00000174
#define CLK_MAC_PTP_GATE                         0x00000175
#define PCLK_I2C4_GATE                           0x00000176
#define CLK_I2C4_GATE                            0x00000177
#define PCLK_I2C5_GATE                           0x00000178
#define CLK_I2C5_GATE                            0x00000179
#define PCLK_I2C6_GATE                           0x0000017A
#define CLK_I2C6_GATE                            0x0000017B
#define PCLK_UART2_GATE                          0x0000017C
#define PCLK_UART3_GATE                          0x0000017D
#define SCLK_UART2_SRC_GATE                      0x0000017E
#define SCLK_UART3_SRC_GATE                      0x0000017F

// CRU_GATE_CON24(Offset:0x860)
#define PCLK_PWM1_GATE                           0x00000180
#define CLK_PWM1_GATE                            0x00000181
#define CLK_OSC_PWM1_GATE                        0x00000182
#define CLK_RC_PWM1_GATE                         0x00000183
#define CLK_FREQ_PWM1_GATE                       0x00000184
#define CLK_COUNTER_PWM1_GATE                    0x00000185
#define PCLK_SPI2_GATE                           0x00000186
#define CLK_SPI2_GATE                            0x00000187
#define PCLK_GPIO3_GATE                          0x00000188
#define DBCLK_GPIO3_GATE                         0x00000189
#define PCLK_GPIO4_GATE                          0x0000018A
#define DBCLK_GPIO4_GATE                         0x0000018B
#define CLK_GPIO_FILTER_PERIB_GATE               0x0000018C
#define PCLK_PERIB_IOC_GATE                      0x0000018D
#define PCLK_PERIB_GRF_GATE                      0x0000018E
#define CLK_PERIB_DLYLINE_FSPI_GATE              0x0000018F

// CRU_CLKSEL_CON00(Offset:0x300)

// CRU_CLKSEL_CON01(Offset:0x304)
#define CLK_INT_COMMON_MATRIX_50M_DIV            0x06000001
#define CLK_INT_COMMON_MATRIX_100M_DIV           0x05080001
#define CLK_INT_COMMON_MATRIX_50M_SEL            0x02060001
#define CLK_INT_COMMON_MATRIX_50M_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_INT_COMMON_MATRIX_50M_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_INT_COMMON_MATRIX_50M_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_INT_COMMON_MATRIX_50M_SEL_XIN_OSC0_FUNC 3U
#define CLK_INT_COMMON_MATRIX_100M_SEL           0x020D0001
#define CLK_INT_COMMON_MATRIX_100M_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_INT_COMMON_MATRIX_100M_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_INT_COMMON_MATRIX_100M_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_INT_COMMON_MATRIX_100M_SEL_XIN_OSC0_FUNC 3U

// CRU_CLKSEL_CON02(Offset:0x308)
#define CLK_INT_COMMON_MATRIX_150M_DIV           0x05000002
#define CLK_INT_COMMON_MATRIX_200M_DIV           0x04070002
#define CLK_INT_COMMON_MATRIX_150M_SEL           0x02050002
#define CLK_INT_COMMON_MATRIX_150M_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_INT_COMMON_MATRIX_150M_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_INT_COMMON_MATRIX_150M_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_INT_COMMON_MATRIX_150M_SEL_XIN_OSC0_FUNC 3U
#define CLK_INT_COMMON_MATRIX_200M_SEL           0x020B0002
#define CLK_INT_COMMON_MATRIX_200M_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_INT_COMMON_MATRIX_200M_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_INT_COMMON_MATRIX_200M_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_INT_COMMON_MATRIX_200M_SEL_XIN_OSC0_FUNC 3U

// CRU_CLKSEL_CON03(Offset:0x30C)
#define CLK_INT_VOICE_MATRIX0_DIV                0x05000003
#define CLK_INT_VOICE_MATRIX1_DIV                0x05050003
#define CLK_INT_VOICE_MATRIX2_DIV                0x050A0003

// CRU_CLKSEL_CON04(Offset:0x310)
#define CLK_TESTOUT_DIV                          0x05000004
#define CLK_TESTOUT_SEL                          0x04050004
#define CLK_TESTOUT_SEL_XIN_OSC0_FUNC_GATE       0U
#define CLK_TESTOUT_SEL_CLK_GPLL                 1U
#define CLK_TESTOUT_SEL_CLK_V0PLL                2U
#define CLK_TESTOUT_SEL_CLK_V1PLL                3U
#define CLK_TESTOUT_SEL_CLK_DEEPSLOW             4U
#define CLK_TESTOUT_SEL_CLK_RC                   5U
#define CLK_TESTOUT_SEL_CLK_CORE_PVTPLL_LOGIC    6U
#define CLK_TESTOUT_SEL_CLK_FRAC_UART_MATRIX0    7U
#define CLK_TESTOUT_SEL_CLK_FRAC_VOICE_MATRIX0   8U
#define CLK_TESTOUT_SEL_CLK_DSP_SRC_PRE          9U
#define CLK_TESTOUT_SEL_CLK_USBOTG_UTMI_PHY      10U
#define CLK_TESTOUT_SEL_CLK_SPDIFRX_TO_ASRC      11U
#define CLK_TESTOUT_SEL_CLK_MAC_PPS_OUT          12U
#define CLK_TESTOUT_SEL_CLK_USB_FRNUM_OUT        13U
#define CLK_FRAC_UART_MATRIX0_MUX_SEL            0x02090004
#define CLK_FRAC_UART_MATRIX0_MUX_SEL_CLK_GPLL_MUX 0U
#define CLK_FRAC_UART_MATRIX0_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_UART_MATRIX0_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_UART_MATRIX0_MUX_SEL_XIN_OSC0_FUNC 3U
#define CLK_FRAC_UART_MATRIX1_MUX_SEL            0x020B0004
#define CLK_FRAC_UART_MATRIX1_MUX_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_FRAC_UART_MATRIX1_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_UART_MATRIX1_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_UART_MATRIX1_MUX_SEL_XIN_OSC0_FUNC 3U
#define CLK_FRAC_VOICE_MATRIX0_MUX_SEL           0x020D0004
#define CLK_FRAC_VOICE_MATRIX0_MUX_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_FRAC_VOICE_MATRIX0_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_VOICE_MATRIX0_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_VOICE_MATRIX0_MUX_SEL_XIN_OSC0_FUNC_GATE 3U

// CRU_CLKSEL_CON05(Offset:0x314)
#define CLK_FRAC_VOICE_MATRIX1_MUX_SEL           0x02000005
#define CLK_FRAC_VOICE_MATRIX1_MUX_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_FRAC_VOICE_MATRIX1_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_VOICE_MATRIX1_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_VOICE_MATRIX1_MUX_SEL_XIN_OSC0_FUNC_GATE 3U
#define CLK_FRAC_VOICE_MATRIX2_MUX_SEL           0x02020005
#define CLK_FRAC_VOICE_MATRIX2_MUX_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_FRAC_VOICE_MATRIX2_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_VOICE_MATRIX2_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_VOICE_MATRIX2_MUX_SEL_XIN_OSC0_FUNC_GATE 3U
#define CLK_FRAC_COMMON_MATRIX0_MUX_SEL          0x02040005
#define CLK_FRAC_COMMON_MATRIX0_MUX_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_FRAC_COMMON_MATRIX0_MUX_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_FRAC_COMMON_MATRIX0_MUX_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_FRAC_COMMON_MATRIX0_MUX_SEL_XIN_OSC0_FUNC 3U

// CRU_CLKSEL_CON06(Offset:0x318)
#define CLK_FRAC_UART_MATRIX0_DIV                0x20000006

// CRU_CLKSEL_CON07(Offset:0x31C)
#define CLK_FRAC_UART_MATRIX1_DIV                0x20000007

// CRU_CLKSEL_CON08(Offset:0x320)
#define CLK_FRAC_VOICE_MATRIX0_DIV               0x20000008

// CRU_CLKSEL_CON09(Offset:0x324)

// CRU_CLKSEL_CON10(Offset:0x328)
#define CLK_FRAC_VOICE_MATRIX1_DIV               0x2000000A

// CRU_CLKSEL_CON11(Offset:0x32C)

// CRU_CLKSEL_CON12(Offset:0x330)
#define CLK_FRAC_VOICE_MATRIX2_DIV               0x2000000C

// CRU_CLKSEL_CON13(Offset:0x334)

// CRU_CLKSEL_CON14(Offset:0x338)

// CRU_CLKSEL_CON15(Offset:0x33C)
#define CLK_DSP_SRC_PRE_DIV                      0x0400000F
#define CLK_DSP_SRC_PRE_SEL                      0x0204000F
#define CLK_DSP_SRC_PRE_SEL_CLK_GPLL_MUX_GATE    0U
#define CLK_DSP_SRC_PRE_SEL_CLK_V0PLL_MUX_GATE   1U
#define CLK_DSP_SRC_PRE_SEL_CLK_V1PLL_MUX_GATE   2U
#define CLK_DSP_PVTPLL_SRC_SEL                   0x0106000F
#define CLK_DSP_PVTPLL_SRC_SEL_CLK_DEEPSLOW      0U
#define CLK_DSP_PVTPLL_SRC_SEL_CLK_CORE_PVTPLL   1U
#define CLK_DSP_SRC_PVTMUX_SEL                   0x0107000F
#define CLK_DSP_SRC_PVTMUX_SEL_CLK_DSP_SRC_PRE   0U
#define CLK_DSP_SRC_PVTMUX_SEL_CLK_DSP_PVTPLL_SRC 1U
#define PCLK_DSP_ROOT_SEL                        0x0208000F
#define PCLK_DSP_ROOT_SEL_CLK_INT_COMMON_MATRIX_150M 0U
#define PCLK_DSP_ROOT_SEL_CLK_INT_COMMON_MATRIX_100M 1U
#define PCLK_DSP_ROOT_SEL_CLK_INT_COMMON_MATRIX_50M 2U
#define PCLK_DSP_ROOT_SEL_CLK_INT_COMMON_MATRIX_24M 3U
#define MBIST_CLK_DSP0_PRE_SEL                   0x010A000F
#define MBIST_CLK_DSP0_PRE_SEL_MBIST_CLK_DSP0    0U
#define MBIST_CLK_DSP0_PRE_SEL_CLK_DSP_PVTPLL_SRC 1U
#define MBIST_CLK_DSP1_PRE_SEL                   0x010B000F
#define MBIST_CLK_DSP1_PRE_SEL_MBIST_CLK_DSP1    0U
#define MBIST_CLK_DSP1_PRE_SEL_CLK_DSP_PVTPLL_SRC 1U

// CRU_CLKSEL_CON16(Offset:0x340)
#define CLK_DSMC_DIV                             0x04000010
#define TCLK_WDT1_DIV                            0x05060010
#define CLK_DSMC_SEL                             0x02040010
#define CLK_DSMC_SEL_CLK_GPLL_MUX_GATE           0U
#define CLK_DSMC_SEL_CLK_V0PLL_MUX_GATE          1U
#define CLK_DSMC_SEL_CLK_V1PLL_MUX_GATE          2U
#define TCLK_WDT1_SEL                            0x010B0010
#define TCLK_WDT1_SEL_CLK_GPLL_MUX_GATE          0U
#define TCLK_WDT1_SEL_XIN_OSC0_FUNC_GATE         1U

// CRU_CLKSEL_CON17(Offset:0x344)
#define TCLK_WDT2_DIV                            0x05000011
#define TCLK_WDT2_SEL                            0x01050011
#define TCLK_WDT2_SEL_CLK_GPLL_MUX_GATE          0U
#define TCLK_WDT2_SEL_XIN_OSC0_FUNC_GATE         1U

// CRU_CLKSEL_CON21(Offset:0x354)
#define ACLK_BUS_ROOT_DIV                        0x05000015
#define ACLK_BUS_ROOT_SEL                        0x02050015
#define ACLK_BUS_ROOT_SEL_CLK_GPLL_MUX_GATE      0U
#define ACLK_BUS_ROOT_SEL_CLK_V0PLL_MUX_GATE     1U
#define ACLK_BUS_ROOT_SEL_CLK_V1PLL_MUX_GATE     2U
#define ACLK_BUS_ROOT_SEL_XIN_OSC0_FUNC_GATE     3U
#define HCLK_BUS_SRC_SEL                         0x02070015
#define HCLK_BUS_SRC_SEL_CLK_INT_COMMON_MATRIX_150M 0U
#define HCLK_BUS_SRC_SEL_CLK_INT_COMMON_MATRIX_100M 1U
#define HCLK_BUS_SRC_SEL_CLK_INT_COMMON_MATRIX_50M 2U
#define HCLK_BUS_SRC_SEL_CLK_INT_COMMON_MATRIX_24M 3U

// CRU_CLKSEL_CON23(Offset:0x35C)
#define CLK_FLEXBUS_TX_DIV                       0x0B000017
#define CLK_FLEXBUS_TX_SEL                       0x020B0017
#define CLK_FLEXBUS_TX_SEL_CLK_GPLL_MUX_GATE     0U
#define CLK_FLEXBUS_TX_SEL_CLK_V0PLL_MUX_GATE    1U
#define CLK_FLEXBUS_TX_SEL_CLK_V1PLL_MUX_GATE    2U
#define CLK_FLEXBUS_TX_SEL_XIN_OSC0_FUNC_GATE    3U

// CRU_CLKSEL_CON25(Offset:0x364)
#define CLK_FLEXBUS_LS0_DIV                      0x0B000019
#define CLK_FLEXBUS_LS0_SEL                      0x040B0019
#define CLK_FLEXBUS_LS0_SEL_XIN_OSC0_FUNC_GATE   0U
#define CLK_FLEXBUS_LS0_SEL_CLK_INT_VOICE_MATRIX0 1U
#define CLK_FLEXBUS_LS0_SEL_CLK_INT_VOICE_MATRIX1 2U
#define CLK_FLEXBUS_LS0_SEL_CLK_INT_VOICE_MATRIX2 3U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_UART_MATRIX0 8U
#define CLK_FLEXBUS_LS0_SEL_CLK_FRAC_UART_MATRIX1 9U
#define CLK_FLEXBUS_LS0_SEL_CLK_INT_COMMON_MATRIX_200M 10U
#define CLK_FLEXBUS_LS0_SEL_CLK_INT_COMMON_MATRIX_150M 11U

// CRU_CLKSEL_CON26(Offset:0x368)
#define CLK_FLEXBUS_LS1_DIV                      0x0B00001A
#define CLK_FLEXBUS_LS1_SEL                      0x040B001A
#define CLK_FLEXBUS_LS1_SEL_XIN_OSC0_FUNC_GATE   0U
#define CLK_FLEXBUS_LS1_SEL_CLK_INT_VOICE_MATRIX0 1U
#define CLK_FLEXBUS_LS1_SEL_CLK_INT_VOICE_MATRIX1 2U
#define CLK_FLEXBUS_LS1_SEL_CLK_INT_VOICE_MATRIX2 3U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_UART_MATRIX0 8U
#define CLK_FLEXBUS_LS1_SEL_CLK_FRAC_UART_MATRIX1 9U
#define CLK_FLEXBUS_LS1_SEL_CLK_INT_COMMON_MATRIX_200M 10U
#define CLK_FLEXBUS_LS1_SEL_CLK_INT_COMMON_MATRIX_150M 11U

// CRU_CLKSEL_CON29(Offset:0x374)
#define DCLK_VOP_DIV                             0x0900001D
#define DCLK_VOP_SEL                             0x0209001D
#define DCLK_VOP_SEL_CLK_GPLL_MUX_GATE           0U
#define DCLK_VOP_SEL_CLK_V0PLL_MUX_GATE          1U
#define DCLK_VOP_SEL_CLK_V1PLL_MUX_GATE          2U
#define DCLK_VOP_SEL_XIN_OSC0_FUNC_GATE          3U
#define CLK_RKTIMER0_CH0_SEL                     0x030B001D
#define CLK_RKTIMER0_CH0_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER0_CH0_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER0_CH0_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER0_CH0_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER0_CH0_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER0_CH0_SEL_SAI0_MCLK_IO_IN     5U
#define CLK_RKTIMER0_CH0_SEL_SAI0_SCLK_IO_IN     6U
#define CLK_RKTIMER0_CH0_SEL_MCLK_ASRC0          7U

// CRU_CLKSEL_CON30(Offset:0x378)
#define CLK_RKTIMER0_CH1_SEL                     0x0300001E
#define CLK_RKTIMER0_CH1_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER0_CH1_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER0_CH1_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER0_CH1_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER0_CH1_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER0_CH1_SEL_SAI1_MCLK_IO_IN     5U
#define CLK_RKTIMER0_CH1_SEL_SAI1_SCLK_IO_IN     6U
#define CLK_RKTIMER0_CH1_SEL_MCLK_ASRC1          7U
#define CLK_RKTIMER0_CH2_SEL                     0x0303001E
#define CLK_RKTIMER0_CH2_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER0_CH2_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER0_CH2_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER0_CH2_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER0_CH2_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER0_CH2_SEL_SAI2_MCLK_IO_IN     5U
#define CLK_RKTIMER0_CH2_SEL_SAI2_SCLK_IO_IN     6U
#define CLK_RKTIMER0_CH2_SEL_MCLK_ASRC2          7U
#define CLK_RKTIMER0_CH3_SEL                     0x0306001E
#define CLK_RKTIMER0_CH3_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER0_CH3_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER0_CH3_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER0_CH3_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER0_CH3_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER0_CH3_SEL_SAI3_MCLK_IO_IN     5U
#define CLK_RKTIMER0_CH3_SEL_SAI3_SCLK_IO_IN     6U
#define CLK_RKTIMER0_CH3_SEL_MCLK_ASRC3          7U
#define CLK_RKTIMER1_CH0_SEL                     0x0309001E
#define CLK_RKTIMER1_CH0_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER1_CH0_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER1_CH0_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER1_CH0_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER1_CH0_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER1_CH0_SEL_SAI4_MCLK_IO_IN     5U
#define CLK_RKTIMER1_CH0_SEL_SAI4_SCLK_IO_IN     6U
#define CLK_RKTIMER1_CH1_SEL                     0x030C001E
#define CLK_RKTIMER1_CH1_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER1_CH1_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER1_CH1_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER1_CH1_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER1_CH1_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER1_CH1_SEL_SAI5_MCLK_IO_IN     5U
#define CLK_RKTIMER1_CH1_SEL_SAI5_SCLK_IO_IN     6U

// CRU_CLKSEL_CON31(Offset:0x37C)
#define CLK_RKTIMER1_CH2_SEL                     0x0300001F
#define CLK_RKTIMER1_CH2_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER1_CH2_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER1_CH2_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER1_CH2_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER1_CH2_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER1_CH2_SEL_SAI6_MCLK_IO_IN     5U
#define CLK_RKTIMER1_CH2_SEL_SAI6_SCLK_IO_IN     6U
#define CLK_RKTIMER1_CH3_SEL                     0x0303001F
#define CLK_RKTIMER1_CH3_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER1_CH3_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER1_CH3_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER1_CH3_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER1_CH3_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER1_CH3_SEL_SAI7_MCLK_IO_IN     5U
#define CLK_RKTIMER1_CH3_SEL_SAI7_SCLK_IO_IN     6U

// CRU_CLKSEL_CON32(Offset:0x380)
#define TCLK_WDT0_DIV                            0x05030020
#define TCLK_WDT0_SEL                            0x01080020
#define TCLK_WDT0_SEL_CLK_GPLL_MUX_GATE          0U
#define TCLK_WDT0_SEL_XIN_OSC0_FUNC_GATE         1U
#define DBCLK_GPIO5_SEL                          0x02090020
#define DBCLK_GPIO5_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO5_SEL_CLK_RC                   1U
#define DBCLK_GPIO5_SEL_CLK_DEEPSLOW             2U

// CRU_CLKSEL_CON33(Offset:0x384)
#define CLK_TSADC_DIV                            0x08000021
#define CLK_TSADC_TSEN_DIV                       0x03080021

// CRU_CLKSEL_CON34(Offset:0x388)
#define CLK_SARADC_DIV                           0x04000022
#define CLK_SARADC_SEL                           0x02040022
#define CLK_SARADC_SEL_XIN_OSC0_FUNC             0U
#define CLK_SARADC_SEL_CLK_RC                    1U
#define CLK_SARADC_SEL_CLK_DEEPSLOW              2U

// CRU_CLKSEL_CON42(Offset:0x3A8)
#define ACLK_PERIA_ROOT_DIV                      0x0500002A
#define ACLK_PERIA_ROOT_SEL                      0x0205002A
#define ACLK_PERIA_ROOT_SEL_CLK_GPLL_MUX_GATE    0U
#define ACLK_PERIA_ROOT_SEL_CLK_V0PLL_MUX_GATE   1U
#define ACLK_PERIA_ROOT_SEL_CLK_V1PLL_MUX_GATE   2U
#define ACLK_PERIA_ROOT_SEL_XIN_OSC0_FUNC_GATE   3U
#define HCLK_PERIA_SRC_SEL                       0x0107002A
#define HCLK_PERIA_SRC_SEL_CLK_INT_COMMON_MATRIX_150M 0U
#define HCLK_PERIA_SRC_SEL_CLK_INT_COMMON_MATRIX_24M 1U
#define SCLK_SAI0_SEL                            0x0508002A
#define SCLK_SAI0_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI0_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI0_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI0_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI0_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI0_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI0_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI0_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI0_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI0_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI0_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI0_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI0_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI0_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI0_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI0_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI0_SEL_MCLK_OUT_SAI0              16U

// CRU_CLKSEL_CON43(Offset:0x3AC)
#define MCLK_OUT_SAI0_DIV                        0x0A00002B
#define MCLK_OUT_SAI0_SEL                        0x040A002B
#define MCLK_OUT_SAI0_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI0_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI0_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI0_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI0_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI0_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI0_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI0_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI0_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI0_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI0_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI0_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI0_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI0_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI0_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI0_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON44(Offset:0x3B0)
#define SCLK_SAI1_SEL                            0x0500002C
#define SCLK_SAI1_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI1_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI1_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI1_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI1_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI1_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI1_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI1_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI1_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI1_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI1_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI1_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI1_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI1_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI1_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI1_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI1_SEL_MCLK_OUT_SAI1              16U

// CRU_CLKSEL_CON45(Offset:0x3B4)
#define MCLK_OUT_SAI1_DIV                        0x0A00002D
#define MCLK_OUT_SAI1_SEL                        0x040A002D
#define MCLK_OUT_SAI1_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI1_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI1_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI1_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI1_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI1_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI1_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI1_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI1_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI1_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI1_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI1_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI1_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI1_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI1_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI1_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON46(Offset:0x3B8)
#define SCLK_SAI2_SEL                            0x0500002E
#define SCLK_SAI2_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI2_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI2_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI2_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI2_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI2_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI2_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI2_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI2_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI2_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI2_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI2_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI2_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI2_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI2_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI2_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI2_SEL_MCLK_OUT_SAI2              16U

// CRU_CLKSEL_CON47(Offset:0x3BC)
#define MCLK_OUT_SAI2_DIV                        0x0A00002F
#define MCLK_OUT_SAI2_SEL                        0x040A002F
#define MCLK_OUT_SAI2_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI2_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI2_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI2_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI2_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI2_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI2_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI2_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI2_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI2_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI2_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI2_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI2_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI2_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI2_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI2_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON48(Offset:0x3C0)
#define SCLK_SAI3_SEL                            0x05000030
#define SCLK_SAI3_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI3_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI3_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI3_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI3_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI3_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI3_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI3_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI3_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI3_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI3_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI3_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI3_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI3_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI3_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI3_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI3_SEL_MCLK_OUT_SAI3              16U

// CRU_CLKSEL_CON49(Offset:0x3C4)
#define MCLK_OUT_SAI3_DIV                        0x0A000031
#define MCLK_OUT_SAI3_SEL                        0x040A0031
#define MCLK_OUT_SAI3_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI3_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI3_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI3_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI3_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI3_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI3_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI3_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI3_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI3_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI3_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI3_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI3_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI3_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI3_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI3_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON50(Offset:0x3C8)
#define SCLK_SAI4_SEL                            0x05000032
#define SCLK_SAI4_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI4_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI4_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI4_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI4_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI4_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI4_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI4_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI4_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI4_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI4_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI4_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI4_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI4_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI4_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI4_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI4_SEL_MCLK_OUT_SAI4              16U

// CRU_CLKSEL_CON51(Offset:0x3CC)
#define MCLK_OUT_SAI4_DIV                        0x0A000033
#define MCLK_OUT_SAI4_SEL                        0x040A0033
#define MCLK_OUT_SAI4_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI4_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI4_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI4_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI4_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI4_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI4_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI4_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI4_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI4_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI4_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI4_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI4_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI4_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI4_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI4_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON52(Offset:0x3D0)
#define SCLK_SAI5_SEL                            0x05000034
#define SCLK_SAI5_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI5_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI5_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI5_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI5_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI5_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI5_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI5_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI5_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI5_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI5_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI5_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI5_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI5_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI5_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI5_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI5_SEL_MCLK_OUT_SAI5              16U

// CRU_CLKSEL_CON53(Offset:0x3D4)
#define MCLK_OUT_SAI5_DIV                        0x0A000035
#define MCLK_OUT_SAI5_SEL                        0x040A0035
#define MCLK_OUT_SAI5_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI5_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI5_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI5_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI5_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI5_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI5_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI5_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI5_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI5_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI5_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI5_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI5_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI5_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI5_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI5_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON54(Offset:0x3D8)
#define SCLK_SAI6_SEL                            0x05000036
#define SCLK_SAI6_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI6_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI6_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI6_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI6_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI6_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI6_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI6_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI6_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI6_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI6_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI6_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI6_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI6_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI6_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI6_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI6_SEL_MCLK_OUT_SAI6              16U

// CRU_CLKSEL_CON55(Offset:0x3DC)
#define MCLK_OUT_SAI6_DIV                        0x0A000037
#define MCLK_OUT_SAI6_SEL                        0x040A0037
#define MCLK_OUT_SAI6_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI6_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI6_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI6_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI6_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI6_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI6_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI6_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI6_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI6_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI6_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI6_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI6_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI6_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI6_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI6_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON56(Offset:0x3E0)
#define SCLK_SAI7_SEL                            0x05000038
#define SCLK_SAI7_SEL_XIN_OSC0_FUNC_GATE         0U
#define SCLK_SAI7_SEL_CLK_INT_VOICE_MATRIX0      1U
#define SCLK_SAI7_SEL_CLK_INT_VOICE_MATRIX1      2U
#define SCLK_SAI7_SEL_CLK_INT_VOICE_MATRIX2      3U
#define SCLK_SAI7_SEL_CLK_FRAC_VOICE_MATRIX0     4U
#define SCLK_SAI7_SEL_CLK_FRAC_VOICE_MATRIX1     5U
#define SCLK_SAI7_SEL_CLK_FRAC_VOICE_MATRIX2     6U
#define SCLK_SAI7_SEL_CLK_FRAC_COMMON_MATRIX0    7U
#define SCLK_SAI7_SEL_SAI0_MCLK_IO_IN            8U
#define SCLK_SAI7_SEL_SAI1_MCLK_IO_IN            9U
#define SCLK_SAI7_SEL_SAI2_MCLK_IO_IN            10U
#define SCLK_SAI7_SEL_SAI3_MCLK_IO_IN            11U
#define SCLK_SAI7_SEL_SAI4_MCLK_IO_IN            12U
#define SCLK_SAI7_SEL_SAI5_MCLK_IO_IN            13U
#define SCLK_SAI7_SEL_SAI6_MCLK_IO_IN            14U
#define SCLK_SAI7_SEL_SAI7_MCLK_IO_IN            15U
#define SCLK_SAI7_SEL_MCLK_OUT_SAI7              16U

// CRU_CLKSEL_CON57(Offset:0x3E4)
#define MCLK_OUT_SAI7_DIV                        0x0A000039
#define MCLK_OUT_SAI7_SEL                        0x040A0039
#define MCLK_OUT_SAI7_SEL_XIN_OSC0_FUNC_GATE     0U
#define MCLK_OUT_SAI7_SEL_CLK_INT_VOICE_MATRIX0  1U
#define MCLK_OUT_SAI7_SEL_CLK_INT_VOICE_MATRIX1  2U
#define MCLK_OUT_SAI7_SEL_CLK_INT_VOICE_MATRIX2  3U
#define MCLK_OUT_SAI7_SEL_CLK_FRAC_VOICE_MATRIX0 4U
#define MCLK_OUT_SAI7_SEL_CLK_FRAC_VOICE_MATRIX1 5U
#define MCLK_OUT_SAI7_SEL_CLK_FRAC_VOICE_MATRIX2 6U
#define MCLK_OUT_SAI7_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_OUT_SAI7_SEL_SAI0_MCLK_IO_IN        8U
#define MCLK_OUT_SAI7_SEL_SAI1_MCLK_IO_IN        9U
#define MCLK_OUT_SAI7_SEL_SAI2_MCLK_IO_IN        10U
#define MCLK_OUT_SAI7_SEL_SAI3_MCLK_IO_IN        11U
#define MCLK_OUT_SAI7_SEL_SAI4_MCLK_IO_IN        12U
#define MCLK_OUT_SAI7_SEL_SAI5_MCLK_IO_IN        13U
#define MCLK_OUT_SAI7_SEL_SAI6_MCLK_IO_IN        14U
#define MCLK_OUT_SAI7_SEL_SAI7_MCLK_IO_IN        15U

// CRU_CLKSEL_CON58(Offset:0x3E8)
#define MCLK_PDM_DIV                             0x0500003A
#define MCLK_PDM_SEL                             0x0405003A
#define MCLK_PDM_SEL_XIN_OSC0_FUNC_GATE          0U
#define MCLK_PDM_SEL_CLK_INT_VOICE_MATRIX0       1U
#define MCLK_PDM_SEL_CLK_INT_VOICE_MATRIX1       2U
#define MCLK_PDM_SEL_CLK_INT_VOICE_MATRIX2       3U
#define MCLK_PDM_SEL_CLK_FRAC_VOICE_MATRIX0      4U
#define MCLK_PDM_SEL_CLK_FRAC_VOICE_MATRIX1      5U
#define MCLK_PDM_SEL_CLK_FRAC_VOICE_MATRIX2      6U
#define MCLK_PDM_SEL_CLK_FRAC_COMMON_MATRIX0     7U
#define MCLK_PDM_SEL_SAI0_MCLK_IO_IN             8U
#define MCLK_PDM_SEL_SAI1_MCLK_IO_IN             9U
#define MCLK_PDM_SEL_SAI2_MCLK_IO_IN             10U
#define MCLK_PDM_SEL_SAI3_MCLK_IO_IN             11U
#define MCLK_PDM_SEL_SAI4_MCLK_IO_IN             12U
#define MCLK_PDM_SEL_SAI5_MCLK_IO_IN             13U
#define MCLK_PDM_SEL_SAI6_MCLK_IO_IN             14U
#define MCLK_PDM_SEL_SAI7_MCLK_IO_IN             15U

// CRU_CLKSEL_CON59(Offset:0x3EC)
#define CLKOUT_PDM_DIV                           0x0A00003B
#define CLKOUT_PDM_SEL                           0x040A003B
#define CLKOUT_PDM_SEL_XIN_OSC0_FUNC_GATE        0U
#define CLKOUT_PDM_SEL_CLK_INT_VOICE_MATRIX0     1U
#define CLKOUT_PDM_SEL_CLK_INT_VOICE_MATRIX1     2U
#define CLKOUT_PDM_SEL_CLK_INT_VOICE_MATRIX2     3U
#define CLKOUT_PDM_SEL_CLK_FRAC_VOICE_MATRIX0    4U
#define CLKOUT_PDM_SEL_CLK_FRAC_VOICE_MATRIX1    5U
#define CLKOUT_PDM_SEL_CLK_FRAC_VOICE_MATRIX2    6U
#define CLKOUT_PDM_SEL_CLK_FRAC_COMMON_MATRIX0   7U
#define CLKOUT_PDM_SEL_SAI0_MCLK_IO_IN           8U
#define CLKOUT_PDM_SEL_SAI1_MCLK_IO_IN           9U
#define CLKOUT_PDM_SEL_SAI2_MCLK_IO_IN           10U
#define CLKOUT_PDM_SEL_SAI3_MCLK_IO_IN           11U
#define CLKOUT_PDM_SEL_SAI4_MCLK_IO_IN           12U
#define CLKOUT_PDM_SEL_SAI5_MCLK_IO_IN           13U
#define CLKOUT_PDM_SEL_SAI6_MCLK_IO_IN           14U
#define CLKOUT_PDM_SEL_SAI7_MCLK_IO_IN           15U

// CRU_CLKSEL_CON60(Offset:0x3F0)
#define MCLK_SPDIFTX_DIV                         0x0500003C
#define MCLK_SPDIFRX_DIV                         0x0509003C
#define MCLK_SPDIFTX_SEL                         0x0405003C
#define MCLK_SPDIFTX_SEL_XIN_OSC0_FUNC_GATE      0U
#define MCLK_SPDIFTX_SEL_CLK_INT_VOICE_MATRIX0   1U
#define MCLK_SPDIFTX_SEL_CLK_INT_VOICE_MATRIX1   2U
#define MCLK_SPDIFTX_SEL_CLK_INT_VOICE_MATRIX2   3U
#define MCLK_SPDIFTX_SEL_CLK_FRAC_VOICE_MATRIX0  4U
#define MCLK_SPDIFTX_SEL_CLK_FRAC_VOICE_MATRIX1  5U
#define MCLK_SPDIFTX_SEL_CLK_FRAC_VOICE_MATRIX2  6U
#define MCLK_SPDIFTX_SEL_CLK_FRAC_COMMON_MATRIX0 7U
#define MCLK_SPDIFTX_SEL_SAI0_MCLK_IO_IN         8U
#define MCLK_SPDIFTX_SEL_SAI1_MCLK_IO_IN         9U
#define MCLK_SPDIFTX_SEL_SAI2_MCLK_IO_IN         10U
#define MCLK_SPDIFTX_SEL_SAI3_MCLK_IO_IN         11U
#define MCLK_SPDIFTX_SEL_SAI4_MCLK_IO_IN         12U
#define MCLK_SPDIFTX_SEL_SAI5_MCLK_IO_IN         13U
#define MCLK_SPDIFTX_SEL_SAI6_MCLK_IO_IN         14U
#define MCLK_SPDIFTX_SEL_SAI7_MCLK_IO_IN         15U
#define MCLK_SPDIFRX_SEL                         0x020E003C
#define MCLK_SPDIFRX_SEL_CLK_GPLL_MUX_GATE       0U
#define MCLK_SPDIFRX_SEL_CLK_V0PLL_MUX_GATE      1U
#define MCLK_SPDIFRX_SEL_CLK_V1PLL_MUX_GATE      2U

// CRU_CLKSEL_CON61(Offset:0x3F4)
#define CCLK_SRC_SDMMC_DIV                       0x0600003D
#define CCLK_SRC_SDMMC_SEL                       0x0206003D
#define CCLK_SRC_SDMMC_SEL_CLK_GPLL_MUX_GATE     0U
#define CCLK_SRC_SDMMC_SEL_CLK_V0PLL_MUX_GATE    1U
#define CCLK_SRC_SDMMC_SEL_CLK_V1PLL_MUX_GATE    2U
#define CCLK_SRC_SDMMC_SEL_XIN_OSC0_FUNC_GATE    3U
#define CLK_I2C1_SEL                             0x0108003D
#define CLK_I2C1_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C1_SEL_CLK_INT_COMMON_MATRIX_24M   1U
#define CLK_I2C2_SEL                             0x0109003D
#define CLK_I2C2_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C2_SEL_CLK_INT_COMMON_MATRIX_24M   1U
#define CLK_I2C3_SEL                             0x010A003D
#define CLK_I2C3_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C3_SEL_CLK_INT_COMMON_MATRIX_24M   1U

// CRU_CLKSEL_CON62(Offset:0x3F8)
#define SCLK_UART0_DIV                           0x0500003E
#define SCLK_UART1_DIV                           0x0508003E
#define SCLK_UART0_SEL                           0x0305003E
#define SCLK_UART0_SEL_XIN_OSC0_FUNC             0U
#define SCLK_UART0_SEL_CLK_GPLL_MUX_GATE         1U
#define SCLK_UART0_SEL_CLK_V0PLL_MUX_GATE        2U
#define SCLK_UART0_SEL_CLK_FRAC_UART_MATRIX0     3U
#define SCLK_UART0_SEL_CLK_FRAC_UART_MATRIX1     4U
#define SCLK_UART0_SEL_CLK_FRAC_COMMON_MATRIX0   5U
#define SCLK_UART1_SEL                           0x030D003E
#define SCLK_UART1_SEL_XIN_OSC0_FUNC             0U
#define SCLK_UART1_SEL_CLK_GPLL_MUX_GATE         1U
#define SCLK_UART1_SEL_CLK_V0PLL_MUX_GATE        2U
#define SCLK_UART1_SEL_CLK_FRAC_UART_MATRIX0     3U
#define SCLK_UART1_SEL_CLK_FRAC_UART_MATRIX1     4U
#define SCLK_UART1_SEL_CLK_FRAC_COMMON_MATRIX0   5U

// CRU_CLKSEL_CON63(Offset:0x3FC)
#define CLK_SPI1_SEL                             0x0200003F
#define CLK_SPI1_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_SPI1_SEL_CLK_INT_COMMON_MATRIX_100M  1U
#define CLK_SPI1_SEL_CLK_INT_COMMON_MATRIX_50M   2U
#define CLK_SPI1_SEL_CLK_INT_COMMON_MATRIX_24M   3U
#define DBCLK_GPIO1_SEL                          0x0202003F
#define DBCLK_GPIO1_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO1_SEL_CLK_RC                   1U
#define DBCLK_GPIO1_SEL_CLK_DEEPSLOW             2U
#define DBCLK_GPIO2_SEL                          0x0204003F
#define DBCLK_GPIO2_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO2_SEL_CLK_RC                   1U
#define DBCLK_GPIO2_SEL_CLK_DEEPSLOW             2U
#define CLK_GPIO_FILTER_PERIA_SEL                0x0206003F
#define CLK_GPIO_FILTER_PERIA_SEL_XIN_OSC0_FUNC  0U
#define CLK_GPIO_FILTER_PERIA_SEL_CLK_RC         1U
#define CLK_GPIO_FILTER_PERIA_SEL_CLK_DEEPSLOW   2U

// CRU_CLKSEL_CON69(Offset:0x414)
#define ACLK_PERIB_ROOT_DIV                      0x05000045
#define CLK_ASRC_ROOT_DIV                        0x05080045
#define ACLK_PERIB_ROOT_SEL                      0x02050045
#define ACLK_PERIB_ROOT_SEL_CLK_GPLL_MUX_GATE    0U
#define ACLK_PERIB_ROOT_SEL_CLK_V0PLL_MUX_GATE   1U
#define ACLK_PERIB_ROOT_SEL_CLK_V1PLL_MUX_GATE   2U
#define ACLK_PERIB_ROOT_SEL_XIN_OSC0_FUNC_GATE   3U
#define HCLK_PERIB_SRC_SEL                       0x01070045
#define HCLK_PERIB_SRC_SEL_CLK_INT_COMMON_MATRIX_150M 0U
#define HCLK_PERIB_SRC_SEL_CLK_INT_COMMON_MATRIX_24M 1U
#define CLK_ASRC_ROOT_SEL                        0x020D0045
#define CLK_ASRC_ROOT_SEL_CLK_GPLL_MUX_GATE      0U
#define CLK_ASRC_ROOT_SEL_CLK_V0PLL_MUX_GATE     1U
#define CLK_ASRC_ROOT_SEL_CLK_V1PLL_MUX_GATE     2U

// CRU_CLKSEL_CON70(Offset:0x418)
#define MCLK_ASRC0_SEL                           0x04000046
#define MCLK_ASRC0_SEL_XIN_OSC0_FUNC_GATE        0U
#define MCLK_ASRC0_SEL_CLK_INT_VOICE_MATRIX0     1U
#define MCLK_ASRC0_SEL_CLK_INT_VOICE_MATRIX1     2U
#define MCLK_ASRC0_SEL_CLK_INT_VOICE_MATRIX2     3U
#define MCLK_ASRC0_SEL_CLK_FRAC_VOICE_MATRIX0    4U
#define MCLK_ASRC0_SEL_CLK_FRAC_VOICE_MATRIX1    5U
#define MCLK_ASRC0_SEL_CLK_FRAC_VOICE_MATRIX2    6U
#define MCLK_ASRC0_SEL_CLK_FRAC_COMMON_MATRIX0   7U
#define MCLK_ASRC0_SEL_SAI0_MCLK_IO_IN           8U
#define MCLK_ASRC0_SEL_SAI1_MCLK_IO_IN           9U
#define MCLK_ASRC0_SEL_SAI2_MCLK_IO_IN           10U
#define MCLK_ASRC0_SEL_SAI3_MCLK_IO_IN           11U
#define MCLK_ASRC0_SEL_SAI4_MCLK_IO_IN           12U
#define MCLK_ASRC0_SEL_SAI5_MCLK_IO_IN           13U
#define MCLK_ASRC0_SEL_SAI6_MCLK_IO_IN           14U
#define MCLK_ASRC0_SEL_SAI7_MCLK_IO_IN           15U
#define LRCK_ASRC0_SRC_SEL                       0x04040046
#define LRCK_ASRC0_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC0_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC0_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC0_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC0_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC0_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC0_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC0_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC0_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC0_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC0_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC0_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC0_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC0_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC0_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC0_DST_SEL                       0x04080046
#define LRCK_ASRC0_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC0_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC0_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC0_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC0_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC0_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC0_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC0_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC0_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC0_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC0_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC0_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC0_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC0_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC0_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON71(Offset:0x41C)
#define MCLK_ASRC1_SEL                           0x04070047
#define MCLK_ASRC1_SEL_XIN_OSC0_FUNC_GATE        0U
#define MCLK_ASRC1_SEL_CLK_INT_VOICE_MATRIX0     1U
#define MCLK_ASRC1_SEL_CLK_INT_VOICE_MATRIX1     2U
#define MCLK_ASRC1_SEL_CLK_INT_VOICE_MATRIX2     3U
#define MCLK_ASRC1_SEL_CLK_FRAC_VOICE_MATRIX0    4U
#define MCLK_ASRC1_SEL_CLK_FRAC_VOICE_MATRIX1    5U
#define MCLK_ASRC1_SEL_CLK_FRAC_VOICE_MATRIX2    6U
#define MCLK_ASRC1_SEL_CLK_FRAC_COMMON_MATRIX0   7U
#define MCLK_ASRC1_SEL_SAI0_MCLK_IO_IN           8U
#define MCLK_ASRC1_SEL_SAI1_MCLK_IO_IN           9U
#define MCLK_ASRC1_SEL_SAI2_MCLK_IO_IN           10U
#define MCLK_ASRC1_SEL_SAI3_MCLK_IO_IN           11U
#define MCLK_ASRC1_SEL_SAI4_MCLK_IO_IN           12U
#define MCLK_ASRC1_SEL_SAI5_MCLK_IO_IN           13U
#define MCLK_ASRC1_SEL_SAI6_MCLK_IO_IN           14U
#define MCLK_ASRC1_SEL_SAI7_MCLK_IO_IN           15U
#define LRCK_ASRC1_SRC_SEL                       0x040B0047
#define LRCK_ASRC1_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC1_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC1_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC1_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC1_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC1_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC1_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC1_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC1_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC1_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC1_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC1_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC1_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC1_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC1_SRC_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON72(Offset:0x420)
#define LRCK_ASRC1_DST_SEL                       0x04000048
#define LRCK_ASRC1_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC1_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC1_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC1_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC1_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC1_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC1_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC1_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC1_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC1_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC1_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC1_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC1_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC1_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC1_DST_SEL_SAI7_FS               14U
#define MCLK_ASRC2_SEL                           0x040B0048
#define MCLK_ASRC2_SEL_XIN_OSC0_FUNC_GATE        0U
#define MCLK_ASRC2_SEL_CLK_INT_VOICE_MATRIX0     1U
#define MCLK_ASRC2_SEL_CLK_INT_VOICE_MATRIX1     2U
#define MCLK_ASRC2_SEL_CLK_INT_VOICE_MATRIX2     3U
#define MCLK_ASRC2_SEL_CLK_FRAC_VOICE_MATRIX0    4U
#define MCLK_ASRC2_SEL_CLK_FRAC_VOICE_MATRIX1    5U
#define MCLK_ASRC2_SEL_CLK_FRAC_VOICE_MATRIX2    6U
#define MCLK_ASRC2_SEL_CLK_FRAC_COMMON_MATRIX0   7U
#define MCLK_ASRC2_SEL_SAI0_MCLK_IO_IN           8U
#define MCLK_ASRC2_SEL_SAI1_MCLK_IO_IN           9U
#define MCLK_ASRC2_SEL_SAI2_MCLK_IO_IN           10U
#define MCLK_ASRC2_SEL_SAI3_MCLK_IO_IN           11U
#define MCLK_ASRC2_SEL_SAI4_MCLK_IO_IN           12U
#define MCLK_ASRC2_SEL_SAI5_MCLK_IO_IN           13U
#define MCLK_ASRC2_SEL_SAI6_MCLK_IO_IN           14U
#define MCLK_ASRC2_SEL_SAI7_MCLK_IO_IN           15U

// CRU_CLKSEL_CON73(Offset:0x424)
#define LRCK_ASRC2_SRC_SEL                       0x04000049
#define LRCK_ASRC2_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC2_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC2_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC2_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC2_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC2_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC2_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC2_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC2_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC2_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC2_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC2_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC2_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC2_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC2_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC2_DST_SEL                       0x04040049
#define LRCK_ASRC2_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC2_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC2_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC2_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC2_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC2_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC2_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC2_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC2_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC2_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC2_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC2_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC2_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC2_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC2_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON74(Offset:0x428)
#define MCLK_ASRC3_SEL                           0x0400004A
#define MCLK_ASRC3_SEL_XIN_OSC0_FUNC_GATE        0U
#define MCLK_ASRC3_SEL_CLK_INT_VOICE_MATRIX0     1U
#define MCLK_ASRC3_SEL_CLK_INT_VOICE_MATRIX1     2U
#define MCLK_ASRC3_SEL_CLK_INT_VOICE_MATRIX2     3U
#define MCLK_ASRC3_SEL_CLK_FRAC_VOICE_MATRIX0    4U
#define MCLK_ASRC3_SEL_CLK_FRAC_VOICE_MATRIX1    5U
#define MCLK_ASRC3_SEL_CLK_FRAC_VOICE_MATRIX2    6U
#define MCLK_ASRC3_SEL_CLK_FRAC_COMMON_MATRIX0   7U
#define MCLK_ASRC3_SEL_SAI0_MCLK_IO_IN           8U
#define MCLK_ASRC3_SEL_SAI1_MCLK_IO_IN           9U
#define MCLK_ASRC3_SEL_SAI2_MCLK_IO_IN           10U
#define MCLK_ASRC3_SEL_SAI3_MCLK_IO_IN           11U
#define MCLK_ASRC3_SEL_SAI4_MCLK_IO_IN           12U
#define MCLK_ASRC3_SEL_SAI5_MCLK_IO_IN           13U
#define MCLK_ASRC3_SEL_SAI6_MCLK_IO_IN           14U
#define MCLK_ASRC3_SEL_SAI7_MCLK_IO_IN           15U
#define LRCK_ASRC3_SRC_SEL                       0x0404004A
#define LRCK_ASRC3_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC3_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC3_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC3_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC3_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC3_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC3_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC3_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC3_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC3_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC3_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC3_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC3_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC3_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC3_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC3_DST_SEL                       0x0408004A
#define LRCK_ASRC3_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC3_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC3_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC3_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC3_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC3_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC3_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC3_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC3_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC3_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC3_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC3_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC3_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC3_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC3_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON75(Offset:0x42C)
#define LRCK_ASRC4_SRC_SEL                       0x0407004B
#define LRCK_ASRC4_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC4_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC4_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC4_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC4_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC4_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC4_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC4_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC4_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC4_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC4_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC4_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC4_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC4_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC4_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC4_DST_SEL                       0x040B004B
#define LRCK_ASRC4_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC4_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC4_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC4_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC4_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC4_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC4_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC4_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC4_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC4_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC4_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC4_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC4_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC4_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC4_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON76(Offset:0x430)
#define LRCK_ASRC5_SRC_SEL                       0x0407004C
#define LRCK_ASRC5_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC5_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC5_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC5_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC5_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC5_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC5_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC5_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC5_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC5_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC5_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC5_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC5_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC5_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC5_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC5_DST_SEL                       0x040B004C
#define LRCK_ASRC5_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC5_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC5_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC5_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC5_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC5_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC5_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC5_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC5_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC5_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC5_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC5_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC5_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC5_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC5_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON77(Offset:0x434)
#define LRCK_ASRC6_SRC_SEL                       0x0407004D
#define LRCK_ASRC6_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC6_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC6_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC6_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC6_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC6_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC6_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC6_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC6_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC6_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC6_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC6_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC6_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC6_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC6_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC6_DST_SEL                       0x040B004D
#define LRCK_ASRC6_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC6_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC6_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC6_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC6_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC6_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC6_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC6_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC6_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC6_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC6_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC6_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC6_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC6_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC6_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON78(Offset:0x438)
#define LRCK_ASRC7_SRC_SEL                       0x0407004E
#define LRCK_ASRC7_SRC_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC7_SRC_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC7_SRC_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC7_SRC_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC7_SRC_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC7_SRC_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC7_SRC_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC7_SRC_SEL_SAI0_FS               7U
#define LRCK_ASRC7_SRC_SEL_SAI1_FS               8U
#define LRCK_ASRC7_SRC_SEL_SAI2_FS               9U
#define LRCK_ASRC7_SRC_SEL_SAI3_FS               10U
#define LRCK_ASRC7_SRC_SEL_SAI4_FS               11U
#define LRCK_ASRC7_SRC_SEL_SAI5_FS               12U
#define LRCK_ASRC7_SRC_SEL_SAI6_FS               13U
#define LRCK_ASRC7_SRC_SEL_SAI7_FS               14U
#define LRCK_ASRC7_DST_SEL                       0x040B004E
#define LRCK_ASRC7_DST_SEL_MCLK_ASRC0            0U
#define LRCK_ASRC7_DST_SEL_MCLK_ASRC1            1U
#define LRCK_ASRC7_DST_SEL_MCLK_ASRC2            2U
#define LRCK_ASRC7_DST_SEL_MCLK_ASRC3            3U
#define LRCK_ASRC7_DST_SEL_CLK_SPDIFTX_TO_ASRC   4U
#define LRCK_ASRC7_DST_SEL_CLK_SPDIFRX_TO_ASRC   5U
#define LRCK_ASRC7_DST_SEL_CLKOUT_PDM            6U
#define LRCK_ASRC7_DST_SEL_SAI0_FS               7U
#define LRCK_ASRC7_DST_SEL_SAI1_FS               8U
#define LRCK_ASRC7_DST_SEL_SAI2_FS               9U
#define LRCK_ASRC7_DST_SEL_SAI3_FS               10U
#define LRCK_ASRC7_DST_SEL_SAI4_FS               11U
#define LRCK_ASRC7_DST_SEL_SAI5_FS               12U
#define LRCK_ASRC7_DST_SEL_SAI6_FS               13U
#define LRCK_ASRC7_DST_SEL_SAI7_FS               14U

// CRU_CLKSEL_CON79(Offset:0x43C)
#define SCLK_SFC_DIV                             0x0500004F
#define CLK_CAN_DIV                              0x0507004F
#define SCLK_SFC_SEL                             0x0205004F
#define SCLK_SFC_SEL_CLK_GPLL_MUX_GATE           0U
#define SCLK_SFC_SEL_CLK_V0PLL_MUX_GATE          1U
#define SCLK_SFC_SEL_CLK_V1PLL_MUX_GATE          2U
#define SCLK_SFC_SEL_XIN_OSC0_FUNC_GATE          3U
#define CLK_CAN_SEL                              0x020C004F
#define CLK_CAN_SEL_CLK_GPLL_MUX                 0U
#define CLK_CAN_SEL_CLK_V0PLL_MUX_GATE           1U
#define CLK_CAN_SEL_CLK_V1PLL_MUX_GATE           2U
#define CLK_CAN_SEL_XIN_OSC0_FUNC                3U

// CRU_CLKSEL_CON80(Offset:0x440)
#define CLK_MAC_ROOT_DIV                         0x05000050
#define CLK_MAC_PTP_ROOT_DIV                     0x05050050
#define CLK_MAC_PTP_ROOT_SEL                     0x020A0050
#define CLK_MAC_PTP_ROOT_SEL_CLK_GPLL_MUX        0U
#define CLK_MAC_PTP_ROOT_SEL_CLK_V0PLL_MUX_GATE  1U
#define CLK_MAC_PTP_ROOT_SEL_CLK_V1PLL_MUX_GATE  2U
#define CLK_I2C4_SEL                             0x010C0050
#define CLK_I2C4_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C4_SEL_CLK_INT_COMMON_MATRIX_24M   1U
#define CLK_I2C5_SEL                             0x010D0050
#define CLK_I2C5_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C5_SEL_CLK_INT_COMMON_MATRIX_24M   1U
#define CLK_I2C6_SEL                             0x010E0050
#define CLK_I2C6_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_I2C6_SEL_CLK_INT_COMMON_MATRIX_24M   1U

// CRU_CLKSEL_CON81(Offset:0x444)
#define SCLK_UART2_DIV                           0x05000051
#define SCLK_UART3_DIV                           0x05080051
#define SCLK_UART2_SEL                           0x03050051
#define SCLK_UART2_SEL_XIN_OSC0_FUNC             0U
#define SCLK_UART2_SEL_CLK_GPLL_MUX_GATE         1U
#define SCLK_UART2_SEL_CLK_V0PLL_MUX_GATE        2U
#define SCLK_UART2_SEL_CLK_FRAC_UART_MATRIX0     3U
#define SCLK_UART2_SEL_CLK_FRAC_UART_MATRIX1     4U
#define SCLK_UART2_SEL_CLK_FRAC_COMMON_MATRIX0   5U
#define SCLK_UART3_SEL                           0x030D0051
#define SCLK_UART3_SEL_XIN_OSC0_FUNC             0U
#define SCLK_UART3_SEL_CLK_GPLL_MUX_GATE         1U
#define SCLK_UART3_SEL_CLK_V0PLL_MUX_GATE        2U
#define SCLK_UART3_SEL_CLK_FRAC_UART_MATRIX0     3U
#define SCLK_UART3_SEL_CLK_FRAC_UART_MATRIX1     4U
#define SCLK_UART3_SEL_CLK_FRAC_COMMON_MATRIX0   5U

// CRU_CLKSEL_CON82(Offset:0x448)
#define CLK_PWM1_SEL                             0x01000052
#define CLK_PWM1_SEL_CLK_INT_COMMON_MATRIX_100M  0U
#define CLK_PWM1_SEL_CLK_INT_COMMON_MATRIX_24M   1U
#define CLK_FREQ_PWM1_SAI_SEL                    0x04010052
#define CLK_FREQ_PWM1_SAI_SEL_SAI0_MCLK_IO_IN    0U
#define CLK_FREQ_PWM1_SAI_SEL_SAI1_MCLK_IO_IN    1U
#define CLK_FREQ_PWM1_SAI_SEL_SAI2_MCLK_IO_IN    2U
#define CLK_FREQ_PWM1_SAI_SEL_SAI3_MCLK_IO_IN    3U
#define CLK_FREQ_PWM1_SAI_SEL_SAI4_MCLK_IO_IN    4U
#define CLK_FREQ_PWM1_SAI_SEL_SAI5_MCLK_IO_IN    5U
#define CLK_FREQ_PWM1_SAI_SEL_SAI6_MCLK_IO_IN    6U
#define CLK_FREQ_PWM1_SAI_SEL_SAI7_MCLK_IO_IN    7U
#define CLK_FREQ_PWM1_SAI_SEL_SAI0_SCLK_IO_IN    8U
#define CLK_FREQ_PWM1_SAI_SEL_SAI1_SCLK_IO_IN    9U
#define CLK_FREQ_PWM1_SAI_SEL_SAI2_SCLK_IO_IN    10U
#define CLK_FREQ_PWM1_SAI_SEL_SAI3_SCLK_IO_IN    11U
#define CLK_FREQ_PWM1_SAI_SEL_SAI4_SCLK_IO_IN    12U
#define CLK_FREQ_PWM1_SAI_SEL_SAI5_SCLK_IO_IN    13U
#define CLK_FREQ_PWM1_SAI_SEL_SAI6_SCLK_IO_IN    14U
#define CLK_FREQ_PWM1_SAI_SEL_SAI7_SCLK_IO_IN    15U
#define CLK_FREQ_PWM1_SEL                        0x01050052
#define CLK_FREQ_PWM1_SEL_CLK_RC                 0U
#define CLK_FREQ_PWM1_SEL_CLK_FREQ_PWM1_SAI      1U
#define CLK_COUNTER_PWM1_SAI_SEL                 0x04060052
#define CLK_COUNTER_PWM1_SAI_SEL_SAI0_MCLK_IO_IN 0U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI1_MCLK_IO_IN 1U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI2_MCLK_IO_IN 2U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI3_MCLK_IO_IN 3U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI4_MCLK_IO_IN 4U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI5_MCLK_IO_IN 5U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI6_MCLK_IO_IN 6U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI7_MCLK_IO_IN 7U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI0_SCLK_IO_IN 8U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI1_SCLK_IO_IN 9U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI2_SCLK_IO_IN 10U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI3_SCLK_IO_IN 11U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI4_SCLK_IO_IN 12U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI5_SCLK_IO_IN 13U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI6_SCLK_IO_IN 14U
#define CLK_COUNTER_PWM1_SAI_SEL_SAI7_SCLK_IO_IN 15U
#define CLK_COUNTER_PWM1_SEL                     0x010A0052
#define CLK_COUNTER_PWM1_SEL_CLK_RC              0U
#define CLK_COUNTER_PWM1_SEL_CLK_COUNTER_PWM1_SAI 1U
#define CLK_SPI2_SEL                             0x020B0052
#define CLK_SPI2_SEL_CLK_INT_COMMON_MATRIX_200M  0U
#define CLK_SPI2_SEL_CLK_INT_COMMON_MATRIX_100M  1U
#define CLK_SPI2_SEL_CLK_INT_COMMON_MATRIX_50M   2U
#define CLK_SPI2_SEL_CLK_INT_COMMON_MATRIX_24M   3U
#define DBCLK_GPIO3_SEL                          0x020D0052
#define DBCLK_GPIO3_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO3_SEL_CLK_RC                   1U
#define DBCLK_GPIO3_SEL_CLK_DEEPSLOW             2U

// CRU_CLKSEL_CON83(Offset:0x44C)
#define DBCLK_GPIO4_SEL                          0x02000053
#define DBCLK_GPIO4_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO4_SEL_CLK_RC                   1U
#define DBCLK_GPIO4_SEL_CLK_DEEPSLOW             2U
#define CLK_GPIO_FILTER_PERIB_SEL                0x02020053
#define CLK_GPIO_FILTER_PERIB_SEL_XIN_OSC0_FUNC  0U
#define CLK_GPIO_FILTER_PERIB_SEL_CLK_RC         1U
#define CLK_GPIO_FILTER_PERIB_SEL_CLK_DEEPSLOW   2U

// CRU_CLKSEL_CON90(Offset:0x468)
#define CLK_FRAC_COMMON_MATRIX0_DIV              0x2000005A
// CRU_CLKSEL_CON91(Offset:0x46C)
// ======================== SCRU module definition bank=1 =========================
// SCRU_SOFTRST_CON100(Offset:0x50)
#define SRST_PRESETN_OTPC_S                      0x00001001
#define SRST_RESETN_SBPI_OTPC_S                  0x00001002
#define SRST_RESETN_USER_OTPC_S                  0x00001003
#define SRST_HRESETN_BOOTROM                     0x00001004
#define SRST_PRESETN_KEYREADER                   0x00001006
#define SRST_HRESETN_TRNG_S                      0x00001007
#define SRST_RESETN_CRYPTO_CORE                  0x00001008
#define SRST_RESETN_CRYPTO_PKA                   0x00001009
#define SRST_ARESETN_CRYPTO                      0x0000100A
#define SRST_HRESETN_CRYPTO_S                    0x0000100B
#define SRST_HRESETN_KLAD                        0x0000100C
#define SRST_PRESETN_RKTIMER2                    0x0000100E
#define SRST_RESETN_RKTIMER2_CH0                 0x0000100F

// SCRU_SOFTRST_CON101(Offset:0x54)
#define SRST_RESETN_RKTIMER2_CH1                 0x00001010
#define SRST_RESETN_RKTIMER2_CH2                 0x00001011
#define SRST_RESETN_RKTIMER2_CH3                 0x00001012

// SCRU_GATE_CON100(Offset:0x28)
#define PCLK_BUS_SGRF_GATE                       0x00001000
#define PCLK_OTPC_S_GATE                         0x00001001
#define CLK_SBPI_OTPC_S_GATE                     0x00001002
#define HCLK_BOOTROM_GATE                        0x00001004
#define PCLK_OTP_MASK_GATE                       0x00001005
#define PCLK_KEYREADER_GATE                      0x00001006
#define HCLK_TRNG_S_GATE                         0x00001007
#define CLK_CORE_CRYPTO_GATE                     0x00001008
#define CLK_PKA_CRYPTO_GATE                      0x00001009
#define ACLK_CRYPTO_GATE                         0x0000100A
#define HCLK_CRYPTO_S_GATE                       0x0000100B
#define HCLK_KLAD_GATE                           0x0000100C
#define CLK_CORE_CRYPTO_ROOT_GATE                0x0000100D
#define PCLK_RKTIMER2_GATE                       0x0000100E
#define CLK_RKTIMER2_CH0_GATE                    0x0000100F

// SCRU_GATE_CON101(Offset:0x2C)
#define CLK_RKTIMER2_CH1_GATE                    0x00001010
#define CLK_RKTIMER2_CH2_GATE                    0x00001011
#define CLK_RKTIMER2_CH3_GATE                    0x00001012
#define CLK_PMC_ARB_GATE                         0x00001013
#define SSTCLK_N320_GATE                         0x00001014

// SCRU_CLKSEL_CON00(Offset:0x0)
#define CLK_CORE_CRYPTO_ROOT_DIV                 0x05000100
#define CLK_CORE_CRYPTO_ROOT_SEL                 0x02050100
#define CLK_CORE_CRYPTO_ROOT_SEL_CLK_GPLL_MUX_GATE 0U
#define CLK_CORE_CRYPTO_ROOT_SEL_CLK_V0PLL_MUX_GATE 1U
#define CLK_CORE_CRYPTO_ROOT_SEL_CLK_V1PLL_MUX_GATE 2U
#define CLK_RKTIMER2_CH0_SEL                     0x03070164
#define CLK_RKTIMER2_CH0_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER2_CH0_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER2_CH0_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER2_CH0_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER2_CH0_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER2_CH1_SEL                     0x030A0100
#define CLK_RKTIMER2_CH1_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER2_CH1_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER2_CH1_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER2_CH1_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER2_CH1_SEL_CLK_CORE_PVTPLL_LOGIC 4U
#define CLK_RKTIMER2_CH2_SEL                     0x030D0100
#define CLK_RKTIMER2_CH2_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER2_CH2_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER2_CH2_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER2_CH2_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER2_CH2_SEL_CLK_CORE_PVTPLL_LOGIC 4U

// SCRU_CLKSEL_CON01(Offset:0x4)
#define SSTCLK_N320_DIV                          0x04030101
#define CLK_RKTIMER2_CH3_SEL                     0x03000101
#define CLK_RKTIMER2_CH3_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define CLK_RKTIMER2_CH3_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_RKTIMER2_CH3_SEL_XIN_OSC0_FUNC       2U
#define CLK_RKTIMER2_CH3_SEL_CLK_DEEPSLOW        3U
#define CLK_RKTIMER2_CH3_SEL_CLK_CORE_PVTPLL_LOGIC 4U

// ======================= PMU_CRU module definition bank=2 =======================
// PMU_CRU_SOFTRST_CON00(Offset:0xA00)
#define SRST_PRESETN_PMU_NIU                     0x00002002
#define SRST_PRESETN_PMU_GRF                     0x00002008
#define SRST_PRESETN_PMU_GRF_NO_SOFT             0x00002009
#define SRST_PRESETN_PMU_IOC                     0x0000200A
#define SRST_PRESETN_PMUSRAM                     0x0000200B
#define SRST_PRESETN_GPIO0                       0x0000200C
#define SRST_DBRESETN_GPIO0                      0x0000200D
#define SRST_PRESETN_HPTIMER                     0x0000200E
#define SRST_RESETN_HPTIMER                      0x0000200F

// PMU_CRU_SOFTRST_CON01(Offset:0xA04)
#define SRST_RESETN_HPTIMER_DEEPSLOW             0x00002010
#define SRST_PRESETN_PWM0                        0x00002011
#define SRST_RESETN_PWM0                         0x00002012
#define SRST_PRESETN_CEC_CTRL                    0x00002015
#define SRST_RESETN_CEC_CTRL                     0x00002016
#define SRST_RESETN_HDMI_HPD                     0x0000201E

// PMU_CRU_SOFTRST_CON02(Offset:0xA08)
#define SRST_RESETN_TEST_JUDGE_24M_PMU           0x00002021
#define SRST_RESETN_TEST_JUDGE_PMU               0x00002022

// PMU_CRU_GATE_CON00(Offset:0x800)
#define PCLK_PMU_ROOT_GATE                       0x00002001
#define PCLK_PMU_NIU_GATE                        0x00002002
#define CLK_PMU_GATE                             0x00002003
#define PCLK_PMU_GATE                            0x00002004
#define CLK_PMU_DEEPSLOW_GATE                    0x00002005
#define PCLK_CRU_GATE                            0x00002006
#define PCLK_PMU_CRU_GATE                        0x00002007
#define PCLK_PMU_GRF_GATE                        0x00002008
#define PCLK_PMU_IOC_GATE                        0x0000200A
#define PCLK_PMUSRAM_GATE                        0x0000200B
#define PCLK_GPIO0_GATE                          0x0000200C
#define DBCLK_GPIO0_GATE                         0x0000200D
#define PCLK_HPTIMER_GATE                        0x0000200E
#define CLK_HPTIMER_GATE                         0x0000200F

// PMU_CRU_GATE_CON01(Offset:0x804)
#define CLK_HPTIMER_DEEPSLOW_GATE                0x00002010
#define PCLK_PWM0_GATE                           0x00002011
#define CLK_PWM0_GATE                            0x00002012
#define CLK_OSC_PWM0_GATE                        0x00002013
#define CLK_RC_PWM0_GATE                         0x00002014
#define PCLK_CEC_CTRL_GATE                       0x00002015
#define CLK_CEC_CTRL_GATE                        0x00002016
#define CLK_MAC_OUT_GATE                         0x00002017
#define CLK_REF_OUT_GATE                         0x00002018
#define CLK_DEEPSLOW_FRAC_DIV_GATE               0x00002019
#define CLK_DEEPSLOW_RC_GATE                     0x0000201A
#define CLK_DEEPSLOW_GATE                        0x0000201B
#define CLK_DEEPSLOW_PMU_GATE                    0x0000201C
#define CLK_UART_JTAG_GATE                       0x0000201D
#define CLK_HDMI_HPD_GATE                        0x0000201E
#define CLK_REF_USBPHY_PLL_GATE                  0x0000201F

// PMU_CRU_GATE_CON02(Offset:0x808)
#define CLK_REF_USBPHY_GATE                      0x00002020
#define CLK_DEEPSLOW_CEC_GATE                    0x00002021

// PMU_CRU_CLKSEL_CON00(Offset:0x300)
#define CLK_MAC_OUT_DIV                          0x06070200
#define PCLK_PMU_SRC_SEL                         0x02000200
#define PCLK_PMU_SRC_SEL_CLK_INT_COMMON_MATRIX_100M 0U
#define PCLK_PMU_SRC_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define PCLK_PMU_SRC_SEL_CLK_INT_COMMON_MATRIX_24M 2U
#define DBCLK_GPIO0_SEL                          0x02020200
#define DBCLK_GPIO0_SEL_XIN_OSC0_FUNC            0U
#define DBCLK_GPIO0_SEL_CLK_RC                   1U
#define DBCLK_GPIO0_SEL_CLK_DEEPSLOW_PMU         2U
#define CLK_HPTIMER_SEL                          0x02040200
#define CLK_HPTIMER_SEL_XIN_OSC0_FUNC            0U
#define CLK_HPTIMER_SEL_CLK_INT_COMMON_MATRIX_50M 1U
#define CLK_HPTIMER_SEL_CLK_INT_COMMON_MATRIX_100M 2U
#define CLK_HPTIMER_SEL_CLK_CORE_PVTPLL_LOGIC    3U
#define CLK_PWM0_SEL                             0x01060200
#define CLK_PWM0_SEL_CLK_INT_COMMON_MATRIX_100M  0U
#define CLK_PWM0_SEL_CLK_INT_COMMON_MATRIX_24M   1U

// PMU_CRU_CLKSEL_CON01(Offset:0x304)
#define CLK_REF_OUT_DIV                          0x06000201
#define CLK_REF_OUT_SEL                          0x02060201
#define CLK_REF_OUT_SEL_XIN_OSC0_FUNC            0U
#define CLK_REF_OUT_SEL_CLK_GPLL                 1U
#define CLK_REF_OUT_SEL_CLK_V0PLL                2U
#define CLK_REF_OUT_SEL_CLK_V1PLL                3U

// PMU_CRU_CLKSEL_CON02(Offset:0x308)
#define CLK_DEEPSLOW_FRAC_DIV                    0x20000202

// PMU_CRU_CLKSEL_CON03(Offset:0x30C)
#define CLK_DEEPSLOW_RC_DIV                      0x05020203
#define CLK_DEEPSLOW_FRAC_SEL                    0x02000203
#define CLK_DEEPSLOW_FRAC_SEL_XIN_OSC0_FUNC      0U
#define CLK_DEEPSLOW_FRAC_SEL_CLK_V0PLL          1U
#define CLK_DEEPSLOW_FRAC_SEL_CLK_V1PLL          2U
#define CLK_DEEPSLOW_FRAC_SEL_CLK_RC             3U
#define CLK_DEEPSLOW_SEL                         0x02070203
#define CLK_DEEPSLOW_SEL_CLK_RTC_DEEPSLOW_IO     0U
#define CLK_DEEPSLOW_SEL_CLK_DEEPSLOW_RC         1U
#define CLK_DEEPSLOW_SEL_CLK_DEEPSLOW_FRAC       2U
#define CLK_DEEPSLOW_PMU_SEL                     0x02090203
#define CLK_DEEPSLOW_PMU_SEL_CLK_RTC_DEEPSLOW_IO 0U
#define CLK_DEEPSLOW_PMU_SEL_CLK_DEEPSLOW_RC     1U
#define CLK_DEEPSLOW_PMU_SEL_CLK_DEEPSLOW_FRAC   2U
#define CLK_HDMI_HPD_SEL                         0x020B0203
#define CLK_HDMI_HPD_SEL_XIN_OSC0_FUNC           0U
#define CLK_HDMI_HPD_SEL_CLK_RC                  1U
#define CLK_HDMI_HPD_SEL_CLK_DEEPSLOW_PMU        2U

// PMU_CRU_CLKSEL_CON04(Offset:0x310)
#define CLK_REF_USBPHY_PLL_DIV                   0x07000204
#define CLK_REF_USBPHY_PLL_SEL                   0x02070204
#define CLK_REF_USBPHY_PLL_SEL_CLK_GPLL          0U
#define CLK_REF_USBPHY_PLL_SEL_CLK_V0PLL         1U
#define CLK_REF_USBPHY_PLL_SEL_CLK_V1PLL         2U
#define CLK_REF_USBPHY_SEL                       0x01090204
#define CLK_REF_USBPHY_SEL_XIN_OSC0_FUNC_PHY     0U
#define CLK_REF_USBPHY_SEL_CLK_REF_USBPHY_PLL    1U

// PMU_CRU_CLKSEL_CON06(Offset:0x318)
#define CLK_V0PLL_REF_SEL                        0x01000206
#define CLK_V0PLL_REF_SEL_XIN_OSC0_FUNC          0U
#define CLK_V0PLL_REF_SEL_CLK_PLL_REF_IO         1U
#define CLK_V1PLL_REF_SEL                        0x01010206
#define CLK_V1PLL_REF_SEL_XIN_OSC0_FUNC          0U
#define CLK_V1PLL_REF_SEL_CLK_PLL_REF_IO         1U
#define CLK_DEEPSLOW_CEC_SEL                     0x02020206
#define CLK_DEEPSLOW_CEC_SEL_CLK_RTC_DEEPSLOW_IO 0U
#define CLK_DEEPSLOW_CEC_SEL_CLK_DEEPSLOW_RC     1U
#define CLK_DEEPSLOW_CEC_SEL_CLK_DEEPSLOW_FRAC   2U

// ====================== PMU_SCRU module definition bank=3 =======================
// PMU_SCRU_GATE_CON100(Offset:0x28)
#define PCLK_PMU_SGRF_GATE                       0x00003000

#endif /* __RK2116_CRU_H */
