/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#ifndef __RK1820_CRU_H
#define __RK1820_CRU_H


// ===================== LOCSYS_CRU module definition bank=0 ======================
// LOCSYS_CRU_SOFTRST_CON00(Offset:0xA00)
#define SRST_ARESETN_LOCSYS_BIU                  0x00000005
#define SRST_ARESETN_NBCT                        0x00000006
#define SRST_PRESETN_NBCT                        0x00000007
#define SRST_ARESETN_SUBTOLOC_BIU                0x00000008
#define SRST_ARESETN_NBCT_BIU                    0x0000000A
#define SRST_PRESETN_BIU_LOCSYS                  0x0000000F

// LOCSYS_CRU_SOFTRST_CON01(Offset:0xA04)
#define SRST_PRESETN_MAILBOX_8CH_LOCSYS          0x00000010
#define SRST_PRESETN_MAILBOX_4CH_LOCSYS          0x00000011
#define SRST_PRESETN_CRU_LOCSYS                  0x00000013
#define SRST_PRESETN_GRF_LOCSYS                  0x00000014
#define SRST_PRESETN_MESH_LOCSYS                 0x00000016
#define SRST_PRESETN_WDT_LOCSYS                  0x00000017
#define SRST_TRESETN_WDT_LOCSYS                  0x00000018
#define SRST_LRESETN_SUBTOLOC_BIU                0x00000019

// LOCSYS_CRU_SOFTRST_CON02(Offset:0xA08)
#define SRST_PRESETN_INTCL_RV_LOCSYS             0x0000002B
#define SRST_PRESETN_INTCL_NRV_LOCSYS            0x0000002C

// LOCSYS_CRU_SOFTRST_CON03(Offset:0xA0C)
#define SRST_RESETN_TEST_JUDGE_24M_LOCSYS        0x00000038
#define SRST_RESETN_TEST_JUDGE_LOCSYS            0x00000039

// LOCSYS_CRU_SOFTRST_CON04(Offset:0xA10)
#define SRST_PRESETN_RKSDRC_MONITOR              0x00000043
#define SRST_RESETN_RKSDRC_MONITOR               0x00000044
#define SRST_RESETN_RKSDRC_LOCSYS                0x00000046
#define SRST_RESETN_IP1_SOFTWARE                 0x00000047
#define SRST_RESETN_DRAM_LTC_LOCSYS              0x00000048
#define SRST_PRESETN_LTC_LOCSYS                  0x00000049

// LOCSYS_CRU_SOFTRST_CON05(Offset:0xA14)
#define SRST_ARESETN_RKSDRC_LOCSYS               0x00000053
#define SRST_ARESETN_RKSDRC_BIU_LOCSYS           0x00000054
#define SRST_LRESETN_RKSDRC_BIU                  0x00000055
#define SRST_PRESETN_RKSDRC_BIU                  0x00000057
#define SRST_PRESETN_RKSDRC_LOCSYS               0x00000058
#define SRST_RESETN_TEST_JUDGE_24M_SDRC          0x0000005A
#define SRST_RESETN_TEST_JUDGE_SDRC              0x0000005B

// LOCSYS_CRU_SOFTRST_CON06(Offset:0xA18)
#define SRST_ARESETN_RKNN_LOCSYS                 0x00000062
#define SRST_ARESETN_RKNN_RV_LOCSYS              0x00000063
#define SRST_ARESETN_RKNN_BIU_LOCSYS             0x00000064
#define SRST_PRESETN_RKNN_BIU                    0x00000067
#define SRST_PRESETN_PVTPLL_NPU_LOCSYS           0x00000068
#define SRST_RESETN_NPU_PVTPLL_LOCSYS            0x00000069
#define SRST_RESETN_24M_RKNN                     0x0000006B
#define SRST_RESETN_TEST_JUDGE_24M_RKNN          0x0000006C
#define SRST_RESETN_TEST_JUDGE_RKNN              0x0000006D
#define SRST_RESETN_RKGRO_LOGIC                  0x0000006E
#define SRST_RESETN_RKGRO_SRAM                   0x0000006F

// LOCSYS_CRU_SOFTRST_CON07(Offset:0xA1C)
#define SRST_RESETN_PAD_CPU_B_LOCSYS             0x00000072
#define SRST_RESETN_PAD_CORE0_B_LOCSYS           0x00000073
#define SRST_ARESETN_M_CORE_LLP_BIU_LOCSYS       0x00000075
#define SRST_ARESETN_M_CORE_BIU_LOCSYS           0x00000076
#define SRST_PRESETN_RISCV_BIU                   0x00000078
#define SRST_PRESETN_LOCSYS_APB_LOCSYS           0x00000079
#define SRST_RESETN_PIC_B_LOCSYS                 0x0000007A
#define SRST_RESETN_TEST_JUDGE_24M_LOCSYSRISCV   0x0000007E
#define SRST_RESETN_TEST_JUDGE_LOCSYSRISCV       0x0000007F

// LOCSYS_CRU_SOFTRST_CON08(Offset:0xA20)
#define SRST_RESETN_REF_CORE_PVTPLL_LOCSYS       0x00000080
#define SRST_PRESETN_PVTPLL_CORE_LOCSYS          0x00000081
#define SRST_PRESETN_APB2ASB_SLV_LOCSYS          0x00000082
#define SRST_SRESETN_APB2ASB_SLV_LOCSYS          0x00000083

// LOCSYS_CRU_SOFTRST_CON09(Offset:0xA24)
#define SRST_LRESETN_BRIDGE_BIU                  0x00000090
#define SRST_ARESETN_BRIDGE_BIU                  0x00000091

// LOCSYS_CRU_SOFTRST_CON10(Offset:0xA28)
#define SRST_RESETN_PAD_CORE0_B_LOCSYS_AC        0x000000A0
#define SRST_RESETN_PAD_CPU_B_LOCSYS_AC          0x000000A1

// LOCSYS_CRU_GATE_CON00(Offset:0x800)
#define ACLK_LOCSYS_ROOT_GATE                    0x00000004
#define ACLK_LOCSYS_BIU_GATE                     0x00000005
#define ACLK_NBCT_GATE                           0x00000006
#define PCLK_NBCT_GATE                           0x00000007
#define ACLK_SUBTOLOC_BIU_GATE                   0x00000008
#define ACLK_NBCT_ROOT_GATE                      0x00000009
#define ACLK_NBCT_BIU_GATE                       0x0000000A
#define PCLK_ROOT_LOCSYS_GATE                    0x0000000E
#define PCLK_BIU_LOCSYS_GATE                     0x0000000F

// LOCSYS_CRU_GATE_CON01(Offset:0x804)
#define PCLK_MAILBOX_8CH_LOCSYS_GATE             0x00000010
#define PCLK_MAILBOX_4CH_LOCSYS_GATE             0x00000011
#define PCLK_CRU_LOCSYS_GATE                     0x00000013
#define PCLK_GRF_LOCSYS_GATE                     0x00000014
#define PCLK_MESH_LOCSYS_GATE                    0x00000016
#define PCLK_WDT_LOCSYS_GATE                     0x00000017
#define TCLK_WDT_LOCSYS_GATE                     0x00000018
#define LCLK_SUBTOLOC_BIU_GATE                   0x00000019

// LOCSYS_CRU_GATE_CON02(Offset:0x808)
#define PCLK_INTCL_RV_LOCSYS_GATE                0x0000002B
#define PCLK_INTCL_NRV_LOCSYS_GATE               0x0000002C

// LOCSYS_CRU_GATE_CON03(Offset:0x80C)
#define CLK_TEST_JUDGE_24M_LOCSYS_GATE           0x00000038

// LOCSYS_CRU_GATE_CON04(Offset:0x810)
#define PCLK_RKSDRC_MONITOR_GATE                 0x00000043
#define CLK_RKSDRC_MONITOR_GATE                  0x00000044
#define CLK_RKSDRC_LOCSYS_ROOT_GATE              0x00000045
#define CLK_RKSDRC_LOCSYS_GATE                   0x00000046
#define CLK_RKSDRC_LOCSYS_IP1_GATE               0x00000047
#define CLK_DRAM_LTC_LOCSYS_GATE                 0x00000048
#define PCLK_LTC_LOCSYS_GATE                     0x00000049

// LOCSYS_CRU_GATE_CON05(Offset:0x814)
#define ACLK_RKSDRC_ROOT_LOCSYS_GATE             0x00000052
#define ACLK_RKSDRC_LOCSYS_GATE                  0x00000053
#define ACLK_RKSDRC_BIU_LOCSYS_GATE              0x00000054
#define LCLK_RKSDRC_BIU_GATE                     0x00000055
#define PCLK_RKSDRC_ROOT_GATE                    0x00000056
#define PCLK_RKSDRC_BIU_GATE                     0x00000057
#define PCLK_RKSDRC_LOCSYS_GATE                  0x00000058
#define CLK_TEST_JUDGE_24M_SDRC_GATE             0x0000005A

// LOCSYS_CRU_GATE_CON06(Offset:0x818)
#define ACLK_RKNN_ROOT_LOCSYS_GATE               0x00000060
#define ACLK_RKNN_ROOT_SRC_GATE                  0x00000061
#define ACLK_RKNN_LOCSYS_GATE                    0x00000062
#define ACLK_RKNN_BIU_LOCSYS_GATE                0x00000064
#define PCLK_RKNN_ROOT_GATE                      0x00000066
#define PCLK_RKNN_BIU_GATE                       0x00000067
#define PCLK_PVTPLL_NPU_LOCSYS_GATE              0x00000068
#define CLK_REF_PVTPLL_NPU_LOCSYS_GATE           0x00000069
#define CLK_NPU_PVTPLL_SRC_LOCSYS_GATE           0x0000006A
#define CLK_24M_RKNN_GATE                        0x0000006B
#define CLK_TEST_JUDGE_24M_RKNN_GATE             0x0000006C
#define CLK_RKGRO_GATE                           0x0000006E

// LOCSYS_CRU_GATE_CON07(Offset:0x81C)
#define CLK_PLL_CPU_CORE_LOCSYS_GATE             0x00000071
#define CLK_PLL_CPU_RISCV_LOCSYS_GATE            0x00000072
#define CLK_CLUSTER0_CORE_LOCSYS_GATE            0x00000074
#define ACLK_M_CORE_LLP_BIU_LOCSYS_GATE          0x00000075
#define ACLK_M_CORE_BIU_LOCSYS_GATE              0x00000076
#define CLK_SCANHS_CORE_LOCSYS_GATE              0x00000077
#define PCLK_RISCV_BIU_GATE                      0x00000078
#define PCLK_CORE_APB_LOCSYS_GATE                0x00000079
#define CLK_PIC_CORE_LOCSYS_GATE                 0x0000007A
#define SOC_TEST_MODE_GATE                       0x0000007B
#define CLK_CORE_CLEAN_LOCSYS_GATE               0x0000007C
#define CLK_CORE_SRC_LOCSYS_GATE                 0x0000007D
#define CLK_TEST_JUDGE_24M_LOCSYSRISCV_GATE      0x0000007E

// LOCSYS_CRU_GATE_CON08(Offset:0x820)
#define CLK_REF_PVTPLL_CORE_LOCSYS_GATE          0x00000080
#define PCLK_PVTPLL_CORE_LOCSYS_GATE             0x00000081
#define PCLK_APB2ASB_SLV_LOCSYS_GATE             0x00000082
#define SCLK_APB2ASB_SLV_LOCSYS_GATE             0x00000083

// LOCSYS_CRU_GATE_CON09(Offset:0x824)
#define LCLK_BRIDGE_BIU_GATE                     0x00000090
#define ACLK_BRIDGE_BIU_GATE                     0x00000091

// LOCSYS_CRU_CLKSEL_CON00(Offset:0x300)
#define ACLK_LOCSYS_ROOT_DIV                     0x05090000
#define ACLK_LOCSYS_ROOT_SEL                     0x020E0000
#define ACLK_LOCSYS_ROOT_SEL_CLK_MPLL_MUX        0U
#define ACLK_LOCSYS_ROOT_SEL_CLK_DPLL_MUX        1U
#define ACLK_LOCSYS_ROOT_SEL_CLK_L0PLL_MUX       2U
#define ACLK_LOCSYS_ROOT_SEL_CLK_GPLL_MUX        3U

// LOCSYS_CRU_CLKSEL_CON01(Offset:0x304)
#define ACLK_NBCT_ROOT_DIV                       0x05000001
#define ACLK_NBCT_ROOT_SEL                       0x02050001
#define ACLK_NBCT_ROOT_SEL_CLK_MPLL_MUX          0U
#define ACLK_NBCT_ROOT_SEL_CLK_DPLL_MUX          1U
#define ACLK_NBCT_ROOT_SEL_CLK_L0PLL_MUX         2U
#define ACLK_NBCT_ROOT_SEL_CLK_GPLL_MUX          3U

// LOCSYS_CRU_CLKSEL_CON02(Offset:0x308)
#define PCLK_ROOT_LOCSYS_DIV                     0x05000002
#define LCLK_SUBTOLOC_BIU_DIV                    0x05070002
#define PCLK_ROOT_LOCSYS_SEL                     0x02050002
#define PCLK_ROOT_LOCSYS_SEL_CLK_MPLL_MUX        0U
#define PCLK_ROOT_LOCSYS_SEL_CLK_DPLL_MUX        1U
#define PCLK_ROOT_LOCSYS_SEL_CLK_L0PLL_MUX       2U
#define PCLK_ROOT_LOCSYS_SEL_CLK_GPLL_MUX        3U
#define LCLK_SUBTOLOC_BIU_SEL                    0x020C0002
#define LCLK_SUBTOLOC_BIU_SEL_CLK_MPLL_MUX       0U
#define LCLK_SUBTOLOC_BIU_SEL_CLK_DPLL_MUX       1U
#define LCLK_SUBTOLOC_BIU_SEL_CLK_L0PLL_MUX      2U
#define LCLK_SUBTOLOC_BIU_SEL_CLK_GPLL_MUX       3U

// LOCSYS_CRU_CLKSEL_CON08(Offset:0x320)
#define CLK_RKSDRC_LOCSYS_ROOT_DIV               0x05000008
#define CLK_RKSDRC_LOCSYS_ROOT_SEL               0x02050008
#define CLK_RKSDRC_LOCSYS_ROOT_SEL_CLK_MPLL_PHASE 0U
#define CLK_RKSDRC_LOCSYS_ROOT_SEL_CLK_DPLL_PHASE 1U
#define CLK_RKSDRC_LOCSYS_ROOT_SEL_CLK_L0PLL_MUX 2U
#define CLK_RKSDRC_LOCSYS_ROOT_SEL_CLK_GPLL_MUX  3U

// LOCSYS_CRU_CLKSEL_CON10(Offset:0x328)
#define ACLK_RKSDRC_ROOT_LOCSYS_DIV              0x0500000A
#define LCLK_RKSDRC_BIU_DIV                      0x0507000A
#define ACLK_RKSDRC_ROOT_LOCSYS_SEL              0x0205000A
#define ACLK_RKSDRC_ROOT_LOCSYS_SEL_CLK_MPLL_MUX 0U
#define ACLK_RKSDRC_ROOT_LOCSYS_SEL_CLK_DPLL_MUX 1U
#define ACLK_RKSDRC_ROOT_LOCSYS_SEL_CLK_L0PLL_MUX 2U
#define ACLK_RKSDRC_ROOT_LOCSYS_SEL_CLK_GPLL_MUX 3U
#define LCLK_RKSDRC_BIU_SEL                      0x020C000A
#define LCLK_RKSDRC_BIU_SEL_CLK_MPLL_MUX         0U
#define LCLK_RKSDRC_BIU_SEL_CLK_DPLL_MUX         1U
#define LCLK_RKSDRC_BIU_SEL_CLK_L0PLL_MUX        2U
#define LCLK_RKSDRC_BIU_SEL_CLK_GPLL_MUX         3U

// LOCSYS_CRU_CLKSEL_CON11(Offset:0x32C)
#define PCLK_RKSDRC_ROOT_DIV                     0x0500000B
#define PCLK_RKSDRC_ROOT_SEL                     0x0205000B
#define PCLK_RKSDRC_ROOT_SEL_CLK_MPLL_MUX        0U
#define PCLK_RKSDRC_ROOT_SEL_CLK_DPLL_MUX        1U
#define PCLK_RKSDRC_ROOT_SEL_CLK_L0PLL_MUX       2U
#define PCLK_RKSDRC_ROOT_SEL_CLK_GPLL_MUX        3U

// LOCSYS_CRU_CLKSEL_CON13(Offset:0x334)
#define ACLK_RKNN_ROOT_LOCSYS_DIV                0x0500000D
#define PCLK_RKNN_ROOT_DIV                       0x0509000D
#define ACLK_RKNN_ROOT_LOCSYS_SEL                0x0305000D
#define ACLK_RKNN_ROOT_LOCSYS_SEL_CLK_MPLL_MUX   0U
#define ACLK_RKNN_ROOT_LOCSYS_SEL_CLK_DPLL_MUX   1U
#define ACLK_RKNN_ROOT_LOCSYS_SEL_CLK_L0PLL_MUX  2U
#define ACLK_RKNN_ROOT_LOCSYS_SEL_CLK_GPLL_MUX   3U
#define ACLK_RKNN_ROOT_LOCSYS_SEL_CLK_NPU_PVTPLL_SRC_LOCSYS 4U
#define ACLK_RKNN_ROOT_SRC_SEL                   0x0108000D
#define ACLK_RKNN_ROOT_SRC_SEL_ACLK_RKNN_ROOT_LOCSYS 0U
#define ACLK_RKNN_ROOT_SRC_SEL_CLK_NPU_PVTPLL_SRC_LOCSYS 1U
#define PCLK_RKNN_ROOT_SEL                       0x020E000D
#define PCLK_RKNN_ROOT_SEL_CLK_MPLL_MUX          0U
#define PCLK_RKNN_ROOT_SEL_CLK_DPLL_MUX          1U
#define PCLK_RKNN_ROOT_SEL_CLK_L0PLL_MUX         2U
#define PCLK_RKNN_ROOT_SEL_CLK_GPLL_MUX          3U

// LOCSYS_CRU_CLKSEL_CON14(Offset:0x338)
#define CLK_NPU_PVTPLL_SRC_LOCSYS_SEL            0x0200000E
#define CLK_NPU_PVTPLL_SRC_LOCSYS_SEL_CLK_DEEPSLOW 0U
#define CLK_NPU_PVTPLL_SRC_LOCSYS_SEL_CLK_NPU_PVTPLL_I_LOCSYS 1U
#define CLK_NPU_PVTPLL_SRC_LOCSYS_SEL_CLK_NNS_PVTPLL 2U

// LOCSYS_CRU_CLKSEL_CON16(Offset:0x340)
#define ACLK_M_CORE_LLP_BIU_LOCSYS_DIV           0x05020010
#define ACLK_M_CORE_BIU_LOCSYS_DIV               0x05070010
#define CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL       0x02000010
#define CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL_CLK_CORE_SRC_OUT_LOCSYS 0U
#define CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL_CLK_CORE_PVTPLL_SRC_LOCSYS 1U
#define CLK_PLL_CPU_CORE_LOCSYS_PVTMUX_SEL_CLK_CORE_CLEAN_LOCSYS 2U

// LOCSYS_CRU_CLKSEL_CON17(Offset:0x344)
#define CLK_SCANHS_ACLK_LLP_CORE_LOCSYS_DIV      0x05000011
#define CLK_SCANHS_ACLK_M_CORE_LOCSYS_DIV        0x05050011

// LOCSYS_CRU_CLKSEL_CON18(Offset:0x348)
#define CLK_PIC_CORE_LOCSYS_DIV                  0x05000012
#define MBIST_CLK_CLK_CORE_SRC_LOCSYS_DIV        0x03070012
#define CLK_PIC_CORE_LOCSYS_SEL                  0x02050012
#define CLK_PIC_CORE_LOCSYS_SEL_CLK_MPLL_MUX     0U
#define CLK_PIC_CORE_LOCSYS_SEL_CLK_DPLL_MUX     1U
#define CLK_PIC_CORE_LOCSYS_SEL_CLK_L0PLL_MUX    2U
#define CLK_PIC_CORE_LOCSYS_SEL_CLK_GPLL_MUX     3U

// LOCSYS_CRU_CLKSEL_CON19(Offset:0x34C)
#define CLK_CORE_SRC_LOCSYS_DIV                  0x05000013
#define SCLK_APB2ASB_SLV_LOCSYS_DIV              0x05080013
#define CLK_CORE_SRC_LOCSYS_SEL                  0x02050013
#define CLK_CORE_SRC_LOCSYS_SEL_CLK_MPLL_MUX     0U
#define CLK_CORE_SRC_LOCSYS_SEL_CLK_DPLL_MUX     1U
#define CLK_CORE_SRC_LOCSYS_SEL_CLK_L0PLL_MUX    2U
#define CLK_CORE_SRC_LOCSYS_SEL_CLK_GPLL_MUX     3U
#define CLK_CORE_PVTPLL_SRC_LOCSYS_SEL           0x01070013
#define CLK_CORE_PVTPLL_SRC_LOCSYS_SEL_CLK_DEEPSLOW 0U
#define CLK_CORE_PVTPLL_SRC_LOCSYS_SEL_CLK_CORE_PVTPLL_I_LOCSYS 1U
#define SCLK_APB2ASB_SLV_LOCSYS_SEL              0x020D0013
#define SCLK_APB2ASB_SLV_LOCSYS_SEL_CLK_MPLL_MUX 0U
#define SCLK_APB2ASB_SLV_LOCSYS_SEL_CLK_DPLL_MUX 1U
#define SCLK_APB2ASB_SLV_LOCSYS_SEL_CLK_L0PLL_MUX 2U
#define SCLK_APB2ASB_SLV_LOCSYS_SEL_CLK_GPLL_MUX 3U

// LOCSYS_CRU_CLKSEL_CON21(Offset:0x354)
#define LCLK_BRIDGE_BIU_DIV                      0x05000015
#define ACLK_BRIDGE_BIU_DIV                      0x05070015
#define LCLK_BRIDGE_BIU_SEL                      0x02050015
#define LCLK_BRIDGE_BIU_SEL_CLK_MPLL_MUX         0U
#define LCLK_BRIDGE_BIU_SEL_CLK_DPLL_MUX         1U
#define LCLK_BRIDGE_BIU_SEL_CLK_L0PLL_MUX        2U
#define LCLK_BRIDGE_BIU_SEL_CLK_GPLL_MUX         3U
#define ACLK_BRIDGE_BIU_SEL                      0x020C0015
#define ACLK_BRIDGE_BIU_SEL_CLK_MPLL_MUX         0U
#define ACLK_BRIDGE_BIU_SEL_CLK_DPLL_MUX         1U
#define ACLK_BRIDGE_BIU_SEL_CLK_L0PLL_MUX        2U
#define ACLK_BRIDGE_BIU_SEL_CLK_GPLL_MUX         3U

// ===================== SUBSYS_CRU module definition bank=1 ======================
// SUBSYS_CRU_SOFTRST_CON00(Offset:0xA00)
#define SRST_RESETN_DRAM_REFRESH                 0x00001001
#define SRST_ARESETN_MESH_TOP_ROOT               0x00001002

// SUBSYS_CRU_SOFTRST_CON01(Offset:0xA04)
#define SRST_PRESETN_NNS_PVTPLL                  0x00001010
#define SRST_RESETN_REF_NNS_PVTPLL               0x00001011
#define SRST_SRESETN_APB2ASB_SLV_IP3             0x00001012
#define SRST_PRESETN_APB2ASB_SLV_IP3             0x00001013
#define SRST_PRESETN_IP3                         0x00001014

// SUBSYS_CRU_SOFTRST_CON03(Offset:0xA0C)
#define SRST_ARESETN_TOP_BIU                     0x00001032
#define SRST_ARESETN_TOP_SHRM                    0x00001033
#define SRST_PRESETN_TOP_BIU                     0x00001034
#define SRST_PRESETN_CRU                         0x00001035
#define SRST_PRESETN_GRF_TOP                     0x00001036
#define SRST_PRESETN_SGRF_TOP                    0x00001037
#define SRST_PRESETN_SGRF_REMAP_TOP              0x00001038
#define SRST_HRESETN_TOP_ROOT                    0x0000103D
#define SRST_PRESETN_DMA2DDR                     0x0000103E

// SUBSYS_CRU_SOFTRST_CON04(Offset:0xA10)
#define SRST_SRESETN_APB2ASB_MST_IP3             0x00001046
#define SRST_PRESETN_APB2ASB_MST_IP3             0x00001047

// SUBSYS_CRU_SOFTRST_CON05(Offset:0xA14)
#define SRST_RESETN_DRAM_HRSTB                   0x00001054
#define SRST_RESETN_IP3_HRSTB                    0x00001055
#define SRST_RESETN_TEST_JUDGE_24M_TOP           0x00001057
#define SRST_RESETN_TEST_JUDGE_TOP               0x00001058
#define SRST_ARESETN_DMA2DDR                     0x0000105E
#define SRST_PRESETN_IO2APB_BIU_RAW              0x0000105F

// SUBSYS_CRU_SOFTRST_CON07(Offset:0xA1C)
#define SRST_ARESETN_PERI_BIU                    0x00001073
#define SRST_PRESETN_PERI_BIU                    0x00001074
#define SRST_HRESETN_PERI_BIU                    0x00001075

// SUBSYS_CRU_SOFTRST_CON08(Offset:0xA20)
#define SRST_PRESETN_SMBUS                       0x00001081
#define SRST_RESETN_SMBUS                        0x00001082
#define SRST_PRESETN_I2C0                        0x00001083
#define SRST_PRESETN_I2C1                        0x00001084
#define SRST_PRESETN_I2C2                        0x00001085
#define SRST_PRESETN_I2C3                        0x00001086
#define SRST_PRESETN_I2C4                        0x00001087
#define SRST_HRESETN_BOOTROM                     0x00001088
#define SRST_RESETN_I2C0                         0x0000108A
#define SRST_RESETN_I2C1                         0x0000108B
#define SRST_RESETN_I2C2                         0x0000108C
#define SRST_RESETN_I2C3                         0x0000108D
#define SRST_RESETN_I2C4                         0x0000108E

// SUBSYS_CRU_SOFTRST_CON09(Offset:0xA24)
#define SRST_PRESETN_SARADC                      0x00001093
#define SRST_RESETN_SARADC                       0x00001094
#define SRST_PRESETN_TSADC                       0x00001095
#define SRST_RESETN_TSADC                        0x00001096
#define SRST_PRESETN_UART0                       0x00001097
#define SRST_RESETN_SARADC_PHY                   0x00001098
#define SRST_RESETN_TSADC_PHY                    0x00001099
#define SRST_PRESETN_UART1                       0x0000109B
#define SRST_PRESETN_UART2                       0x0000109C

// SUBSYS_CRU_SOFTRST_CON10(Offset:0xA28)
#define SRST_SRESETN_UART0                       0x000010A2
#define SRST_SRESETN_UART1                       0x000010A3
#define SRST_SRESETN_UART2                       0x000010A4
#define SRST_MRESETN_SAI                         0x000010A8
#define SRST_HRESETN_SAI                         0x000010A9
#define SRST_PRESETN_SPI0                        0x000010AD
#define SRST_PRESETN_SPI1                        0x000010AE

// SUBSYS_CRU_SOFTRST_CON11(Offset:0xA2C)
#define SRST_RESETN_SPI0                         0x000010B2
#define SRST_RESETN_SPI1                         0x000010B3
#define SRST_PRESETN_WDT0                        0x000010B6
#define SRST_TRESETN_WDT0                        0x000010B7
#define SRST_PRESETN_SYS_GRF                     0x000010B8
#define SRST_PRESETN_PWM                         0x000010B9
#define SRST_RESETN_PWM                          0x000010BA
#define SRST_PRESETN_PERITIMER0                  0x000010BF

// SUBSYS_CRU_SOFTRST_CON12(Offset:0xA30)
#define SRST_RESETN_TIMER0                       0x000010C2
#define SRST_RESETN_TIMER1                       0x000010C3
#define SRST_RESETN_TIMER2                       0x000010C4
#define SRST_RESETN_TIMER3                       0x000010C5
#define SRST_RESETN_TIMER4                       0x000010C6
#define SRST_RESETN_TIMER5                       0x000010C7
#define SRST_PRESETN_PERIIOC                     0x000010CF

// SUBSYS_CRU_SOFTRST_CON13(Offset:0xA34)
#define SRST_PRESETN_MAILBOX0_8CH                0x000010D0
#define SRST_PRESETN_MAILBOX1_8CH                0x000010D1
#define SRST_PRESETN_INTGEN_N_TO_1               0x000010D2
#define SRST_PRESETN_INTGEN_1_TO_N               0x000010D3
#define SRST_PRESETN_GPIO0                       0x000010D4
#define SRST_DBRESETN_GPIO0                      0x000010D5
#define SRST_PRESETN_GPIO1                       0x000010D6
#define SRST_DBRESETN_GPIO1                      0x000010D7
#define SRST_ARESETN_GMAC                        0x000010DC

// SUBSYS_CRU_SOFTRST_CON14(Offset:0xA38)
#define SRST_ARESETN_DMAC0                       0x000010E2
#define SRST_PRESETN_DMAC0                       0x000010E3
#define SRST_PRESETN_SPINLOCK                    0x000010E4
#define SRST_HRESETN_SDMMC0                      0x000010E8

// SUBSYS_CRU_SOFTRST_CON15(Offset:0xA3C)
#define SRST_SRESETN_FSPI                        0x000010FB
#define SRST_HRESETN_FSPI                        0x000010FC
#define SRST_RESETN_TEST_JUDGE_24M_PERI          0x000010FD
#define SRST_RESETN_TEST_JUDGE_PERI              0x000010FE

// SUBSYS_CRU_SOFTRST_CON18(Offset:0xA48)
#define SRST_RESETN_PCIE0_PIPE_PHY               0x00001121
#define SRST_PRESETN_PCIE0PHY                    0x00001122
#define SRST_PRESETN_PCIE0_GRF                   0x00001123

// SUBSYS_CRU_SOFTRST_CON19(Offset:0xA4C)
#define SRST_RESETN_PCIE1_PIPE_PHY               0x00001131
#define SRST_PRESETN_PCIE1PHY                    0x00001132
#define SRST_PRESETN_PCIE1_GRF                   0x00001133

// SUBSYS_CRU_SOFTRST_CON22(Offset:0xA58)
#define SRST_RESETN_REF_CORE_PVTPLL              0x00001160
#define SRST_RESETN_PAD_CPU_B                    0x00001164
#define SRST_RESETN_PAD_CORE0_B                  0x00001165
#define SRST_SRESETN_APB2ASB_MST                 0x00001167
#define SRST_ARESETN_M_CORE_LLP_BIU              0x0000116C
#define SRST_ARESETN_M_CORE_BIU                  0x0000116D
#define SRST_RESETN_PIC_B                        0x0000116E
#define SRST_PRESETN_CORE_GRF                    0x0000116F

// SUBSYS_CRU_SOFTRST_CON23(Offset:0xA5C)
#define SRST_PRESETN_CORE_APB2ASB_MST            0x00001170
#define SRST_PRESETN_CORE_BIU                    0x00001171
#define SRST_PRESETN_PVTPLL_CORE                 0x00001172
#define SRST_PRESETN_SYS_APB                     0x00001173
#define SRST_TRESETN_PAD_TDT_DTM                 0x00001175
#define SRST_PRESETN_DFT2APB                     0x00001176
#define SRST_RESETN_TEST_JUDGE_24M_CORE          0x00001177
#define SRST_RESETN_TEST_JUDGE_CORE              0x00001178

// SUBSYS_CRU_SOFTRST_CON26(Offset:0xA68)
#define SRST_HRESETN_VIDEO_BIU                   0x000011A3
#define SRST_RESETN_TEST_JUDGE_24M_VIDEO         0x000011A4
#define SRST_RESETN_TEST_JUDGE_VIDEO             0x000011A5
#define SRST_ARESETN_JPEG                        0x000011A6
#define SRST_HRESETN_JPEG                        0x000011A7
#define SRST_ARESETN_VIDEO_BIU                   0x000011A8
#define SRST_HRESETN_RGA2E                       0x000011A9
#define SRST_ARESETN_RGA2E                       0x000011AA
#define SRST_RESETN_CORE_RGA2E                   0x000011AB

// SUBSYS_CRU_SOFTRST_CON27(Offset:0xA6C)
#define SRST_PRESETN_PMU_BIU                     0x000011B5
#define SRST_RESETN_PMU                          0x000011BA
#define SRST_PRESETN_PMU                         0x000011BB

// SUBSYS_CRU_SOFTRST_CON28(Offset:0xA70)
#define SRST_PRESETN_PMU_GRF                     0x000011C5

// SUBSYS_CRU_SOFTRST_CON29(Offset:0xA74)
#define SRST_RESETN_TEST_JUDGE_24M_PMU           0x000011D0
#define SRST_RESETN_TEST_JUDGE_PMU               0x000011D1

// SUBSYS_CRU_SOFTRST_CON30(Offset:0xA78)
#define SRST_ARESETN_PHP_BIU                     0x000011E3
#define SRST_PRESETN_PHP_BIU                     0x000011E4
#define SRST_PRESETN_PHP_GRF                     0x000011E6
#define SRST_PRESETN_PCIE0                       0x000011E7
#define SRST_RESETN_PCIE0_POWER_UP               0x000011E9
#define SRST_PRESETN_PCIE1                       0x000011EC
#define SRST_RESETN_PCIE1_POWER_UP               0x000011EE

// SUBSYS_CRU_SOFTRST_CON31(Offset:0xA7C)
#define SRST_ARESETN_USB2OTG                     0x000011FA
#define SRST_PRESETN_USBPHY                      0x000011FC
#define SRST_RESETN_USBPHY_POR                   0x000011FD
#define SRST_RESETN_USBPHY_OTG_UTMI              0x000011FE
#define SRST_RESETN_USBPHY_HOST_UTMI             0x000011FF

// SUBSYS_CRU_SOFTRST_CON32(Offset:0xA80)
#define SRST_PRESETN_USBPHY_GRF                  0x00001200
#define SRST_ARESETN_USB3OTG0                    0x00001201
#define SRST_RESETN_TEST_JUDGE_24M_PHP           0x0000120E
#define SRST_RESETN_TEST_JUDGE_PHP               0x0000120F

// SUBSYS_CRU_SOFTRST_CON34(Offset:0xA88)
#define SRST_ARESETN_CE_BIU                      0x00001223
#define SRST_PRESETN_CE_BIU                      0x00001224
#define SRST_HRESETN_CE_BIU                      0x00001225
#define SRST_PRESETN_OTPC_NS                     0x00001227
#define SRST_PRESETN_OTPC_S                      0x00001228
#define SRST_PRESETN_OTP_MASK                    0x00001229
#define SRST_RESETN_OTP_NPOR                     0x0000122A
#define SRST_RESETN_SBPI_OTPC_NS                 0x0000122B
#define SRST_RESETN_USER_OTPC_NS                 0x0000122C
#define SRST_RESETN_SBPI_OTPC_S                  0x0000122D
#define SRST_RESETN_USER_OTPC_S                  0x0000122E
#define SRST_RESETN_OTPC_ARB                     0x0000122F

// SUBSYS_CRU_SOFTRST_CON35(Offset:0xA8C)
#define SRST_HRESETN_CRYPTO_NS                   0x00001230
#define SRST_HRESETN_CRYPTO_S                    0x00001231
#define SRST_RESETN_PKA_CRYPTO_S                 0x00001232
#define SRST_ARESETN_CRYPTO_S                    0x00001233
#define SRST_HRESETN_RKRNG_NS                    0x00001234
#define SRST_HRESETN_RKRNG_S                     0x00001235
#define SRST_HRESETN_KL                          0x00001236
#define SRST_PRESETN_KL                          0x00001237
#define SRST_PRESETN_KEYREADER                   0x00001238
#define SRST_RESETN_TEST_JUDGE_24M_CE            0x00001239
#define SRST_RESETN_TEST_JUDGE_CE                0x0000123A

// SUBSYS_CRU_SOFTRST_CON50(Offset:0xAC8)
#define SRST_RESETN_PAD_CORE0_B_AC               0x00001320
#define SRST_RESETN_PAD_CPU_B_AC                 0x00001321

// SUBSYS_CRU_GATE_CON00(Offset:0x800)
#define CLK_DRAM_REFRESH_GATE                    0x00001001
#define ACLK_MESH_TOP_ROOT_GATE                  0x00001002
#define CLK_L0PLL_SRC_GATE                       0x00001004
#define CLK_GMAC_RMII_CRU_GATE                   0x00001006

// SUBSYS_CRU_GATE_CON01(Offset:0x804)
#define PCLK_NNS_PVTPLL_GATE                     0x00001010
#define CLK_REF_NNS_PVTPLL_GATE                  0x00001011
#define SCLK_APB2ASB_SLV_IP3_GATE                0x00001012
#define PCLK_APB2ASB_SLV_IP3_GATE                0x00001013
#define PCLK_IP3_GATE                            0x00001014

// SUBSYS_CRU_GATE_CON02(Offset:0x808)
#define CLK_GPLL_DIV20_GATE                      0x00001020
#define CLK_GPLL_DIV10_GATE                      0x00001021
#define CLK_DPLL_DIV4_GATE                       0x00001023
#define CLK_DPLL_DIV2_GATE                       0x00001027
#define CLK_MATRIX_GMAC_125M_SRC_GATE            0x0000102D
#define REFCLKO25M_ETH0_OUT_GATE                 0x0000102F

// SUBSYS_CRU_GATE_CON03(Offset:0x80C)
#define ACLK_TOP_ROOT_GATE                       0x00001030
#define PCLK_TOP_ROOT_GATE                       0x00001031
#define ACLK_TOP_BIU_GATE                        0x00001032
#define ACLK_TOP_SHRM_GATE                       0x00001033
#define PCLK_TOP_BIU_GATE                        0x00001034
#define PCLK_CRU_GATE                            0x00001035
#define PCLK_GRF_TOP_GATE                        0x00001036
#define PCLK_SGRF_TOP_GATE                       0x00001037
#define CLK_MATRIX_AUDIO_FRAC_0_GATE             0x00001039
#define HCLK_TOP_ROOT_GATE                       0x0000103D
#define PCLK_DMA2DDR_GATE                        0x0000103E

// SUBSYS_CRU_GATE_CON04(Offset:0x810)
#define CLK_MATRIX_UART_FRAC_0_GATE              0x00001040
#define CLK_MATRIX_UART_FRAC_1_GATE              0x00001041
#define CLK_MATRIX_UART_FRAC_2_GATE              0x00001042
#define CLK_TESTOUT_TOP_GATE                     0x00001043
#define CLK_TESTOUT_GATE                         0x00001044
#define CLK_TESTOUT_0_GATE                       0x00001045
#define SCLK_APB2ASB_MST_IP3_GATE                0x00001046
#define PCLK_APB2ASB_MST_IP3_GATE                0x00001047
#define CLK_TESTOUT_1_GATE                       0x00001048
#define CLK_TESTOUT_GRP0_GATE                    0x0000104A
#define CLK_TESTOUT_GRP1_GATE                    0x0000104B
#define CLK_TESTOUT_GRP2_GATE                    0x0000104C
#define CLK_TESTOUT_GRP3_GATE                    0x0000104D
#define CLK_TESTOUT_GRP4_GATE                    0x0000104E
#define CLK_SAI_MCLKOUT_GATE                     0x0000104F

// SUBSYS_CRU_GATE_CON05(Offset:0x814)
#define CLK_DRAM_IP1_IP3_TEST_GATE               0x00001054
#define CLK_TEST_JUDGE_24M_TOP_GATE              0x00001057
#define ACLK_DMA2DDR_GATE                        0x0000105E
#define PCLK_IO2APB_BIU_GATE                     0x0000105F

// SUBSYS_CRU_GATE_CON07(Offset:0x81C)
#define HCLK_PERI_ROOT_GATE                      0x00001070
#define PCLK_PERI_ROOT_GATE                      0x00001071
#define ACLK_PERI_ROOT_GATE                      0x00001072
#define ACLK_PERI_BIU_GATE                       0x00001073
#define PCLK_PERI_BIU_GATE                       0x00001074
#define HCLK_PERI_BIU_GATE                       0x00001075

// SUBSYS_CRU_GATE_CON08(Offset:0x820)
#define PCLK_SMBUS_GATE                          0x00001081
#define CLK_SMBUS_GATE                           0x00001082
#define PCLK_I2C0_GATE                           0x00001083
#define PCLK_I2C1_GATE                           0x00001084
#define PCLK_I2C2_GATE                           0x00001085
#define PCLK_I2C3_GATE                           0x00001086
#define PCLK_I2C4_GATE                           0x00001087
#define HCLK_BOOTROM_GATE                        0x00001088
#define CLK_I2C0_GATE                            0x0000108A
#define CLK_I2C1_GATE                            0x0000108B
#define CLK_I2C2_GATE                            0x0000108C
#define CLK_I2C3_GATE                            0x0000108D
#define CLK_I2C4_GATE                            0x0000108E

// SUBSYS_CRU_GATE_CON09(Offset:0x824)
#define PCLK_SARADC_GATE                         0x00001093
#define CLK_SARADC_GATE                          0x00001094
#define PCLK_TSADC_GATE                          0x00001095
#define CLK_TSADC_GATE                           0x00001096
#define PCLK_UART0_GATE                          0x00001097
#define CLK_SARADC_PHY_GATE                      0x00001098
#define CLK_TSADC_PHY_GATE                       0x00001099
#define PCLK_UART1_GATE                          0x0000109B
#define PCLK_UART2_GATE                          0x0000109C

// SUBSYS_CRU_GATE_CON10(Offset:0x828)
#define SCLK_UART0_GATE                          0x000010A2
#define SCLK_UART1_GATE                          0x000010A3
#define SCLK_UART2_GATE                          0x000010A4
#define MCLK_SAI_SRC_GATE                        0x000010A7
#define MCLK_SAI_GATE                            0x000010A8
#define HCLK_SAI_GATE                            0x000010A9
#define PCLK_SPI0_GATE                           0x000010AD
#define PCLK_SPI1_GATE                           0x000010AE

// SUBSYS_CRU_GATE_CON11(Offset:0x82C)
#define CLK_SPI0_GATE                            0x000010B2
#define CLK_SPI1_GATE                            0x000010B3
#define PCLK_WDT0_GATE                           0x000010B6
#define TCLK_WDT0_GATE                           0x000010B7
#define PCLK_SYS_GRF_GATE                        0x000010B8
#define PCLK_PWM_GATE                            0x000010B9
#define CLK_PWM_GATE                             0x000010BA
#define CLK_OSC_PWM_GATE                         0x000010BB
#define CLK_RC_PWM_GATE                          0x000010BC
#define CLK_FREQ_PWM_GATE                        0x000010BD
#define CLK_COUNTER_PWM_GATE                     0x000010BE
#define PCLK_PERITIMER0_GATE                     0x000010BF

// SUBSYS_CRU_GATE_CON12(Offset:0x830)
#define CLK_TIMER0_ROOT_GATE                     0x000010C1
#define CLK_TIMER0_GATE                          0x000010C2
#define CLK_TIMER1_GATE                          0x000010C3
#define CLK_TIMER2_GATE                          0x000010C4
#define CLK_TIMER3_GATE                          0x000010C5
#define CLK_TIMER4_GATE                          0x000010C6
#define CLK_TIMER5_GATE                          0x000010C7
#define PCLK_PERIIOC_GATE                        0x000010CF

// SUBSYS_CRU_GATE_CON13(Offset:0x834)
#define PCLK_MAILBOX0_8CH_GATE                   0x000010D0
#define PCLK_MAILBOX1_8CH_GATE                   0x000010D1
#define PCLK_INTGEN_N_TO_1_GATE                  0x000010D2
#define PCLK_INTGEN_1_TO_N_GATE                  0x000010D3
#define PCLK_GPIO0_GATE                          0x000010D4
#define DBCLK_GPIO0_GATE                         0x000010D5
#define PCLK_GPIO1_GATE                          0x000010D6
#define DBCLK_GPIO1_GATE                         0x000010D7
#define ACLK_GMAC_GATE                           0x000010DC
#define PCLK_GMAC_GATE                           0x000010DD
#define CLK_GMAC_PTP_REF_SRC_GATE                0x000010DE

// SUBSYS_CRU_GATE_CON14(Offset:0x838)
#define ACLK_DMAC0_GATE                          0x000010E2
#define PCLK_DMAC0_GATE                          0x000010E3
#define PCLK_SPINLOCK_GATE                       0x000010E4
#define CCLK_SRC_SDMMC0_GATE                     0x000010E7
#define HCLK_SDMMC0_GATE                         0x000010E8

// SUBSYS_CRU_GATE_CON15(Offset:0x83C)
#define SCLK_FSPI_X2_GATE                        0x000010FB
#define HCLK_FSPI_GATE                           0x000010FC
#define CLK_TEST_JUDGE_24M_PERI_GATE             0x000010FD

// SUBSYS_CRU_GATE_CON16(Offset:0x840)
#define CLK_EXTREF_TIMEOUT_PERI_GATE             0x00001100

// SUBSYS_CRU_GATE_CON18(Offset:0x848)
#define CLK_MATRIX_PCIE0_100M_SRC_GATE           0x00001120
#define CLK_REF_PCIE0_INNER_GATE                 0x00001121
#define PCLK_PCIE0PHY_GATE                       0x00001122
#define PCLK_PCIE0_GRF_GATE                      0x00001123

// SUBSYS_CRU_GATE_CON19(Offset:0x84C)
#define CLK_MATRIX_PCIE1_100M_SRC_GATE           0x00001130
#define CLK_REF_PCIE1_INNER_GATE                 0x00001131
#define PCLK_PCIE1PHY_GATE                       0x00001132
#define PCLK_PCIE1_GRF_GATE                      0x00001133

// SUBSYS_CRU_GATE_CON20(Offset:0x850)
#define CLK_SBPI_OTPC_NS_GATE                    0x00001140
#define CLK_USER_OTPC_NS_GATE                    0x00001141
#define CLK_SBPI_OTPC_S_GATE                     0x00001142
#define CLK_USER_OTPC_S_GATE                     0x00001143
#define CLK_OTPC_ARB_GATE                        0x00001144

// SUBSYS_CRU_GATE_CON21(Offset:0x854)
#define CLK_USB3OTG0_PIPE_PCLK_GATE              0x00001150
#define CLK_USB3OTG0_UTMI_GATE                   0x00001151
#define CLK_USB2OTG_UTMI_GATE                    0x00001154

// SUBSYS_CRU_GATE_CON22(Offset:0x858)
#define CLK_REF_PVTPLL_CORE_GATE                 0x00001160
#define CLK_CORE_CLEAN_GATE                      0x00001161
#define CLK_CORE_SRC_GATE                        0x00001162
#define PCLK_CORE_ROOT_GATE                      0x00001163
#define CLK_PLL_CPU_CORE_GATE                    0x00001164
#define CLK_CLUSTER0_CORE_GATE                   0x00001166
#define SCLK_APB2ASB_MST_GATE                    0x00001167
#define ACLK_M_CORE_LLP_BIU_GATE                 0x0000116C
#define ACLK_M_CORE_BIU_GATE                     0x0000116D
#define CLK_PIC_CORE_GATE                        0x0000116E
#define PCLK_CORE_GRF_GATE                       0x0000116F

// SUBSYS_CRU_GATE_CON23(Offset:0x85C)
#define PCLK_CORE_APB2ASB_MST_GATE               0x00001170
#define PCLK_CORE_BIU_GATE                       0x00001171
#define PCLK_PVTPLL_CORE_GATE                    0x00001172
#define PCLK_CORE_SYS_APB_GATE                   0x00001173
#define CLK_SCANHS_CORE_GATE                     0x00001174
#define TCLK_PAD_TDT_DTM_GATE                    0x00001175
#define PCLK_DFT2APB_GATE                        0x00001176
#define CLK_TEST_JUDGE_24M_CORE_GATE             0x00001177

// SUBSYS_CRU_GATE_CON26(Offset:0x868)
#define HCLK_VIDEO_ROOT_GATE                     0x000011A0
#define ACLK_VIDEO_ROOT_GATE                     0x000011A1
#define HCLK_VIDEO_BIU_GATE                      0x000011A3
#define CLK_TEST_JUDGE_24M_VIDEO_GATE            0x000011A4
#define ACLK_JPEG_GATE                           0x000011A6
#define HCLK_JPEG_GATE                           0x000011A7
#define ACLK_VIDEO_BIU_GATE                      0x000011A8
#define HCLK_RGA2E_GATE                          0x000011A9
#define ACLK_RGA2E_GATE                          0x000011AA
#define CLK_CORE_RGA2E_GATE                      0x000011AB

// SUBSYS_CRU_GATE_CON27(Offset:0x86C)
#define PCLK_PMU_ROOT_GATE                       0x000011B0
#define PCLK_PMU_BIU_GATE                        0x000011B5
#define CLK_PMU_GATE                             0x000011BA
#define PCLK_PMU_GATE                            0x000011BB
#define CLK_DEEPSLOW_GATE                        0x000011BE

// SUBSYS_CRU_GATE_CON28(Offset:0x870)
#define PCLK_PMU_GRF_GATE                        0x000011C5

// SUBSYS_CRU_GATE_CON29(Offset:0x874)
#define CLK_TEST_JUDGE_24M_PMU_GATE              0x000011D0

// SUBSYS_CRU_GATE_CON30(Offset:0x878)
#define PCLK_PHP_ROOT_GATE                       0x000011E1
#define ACLK_PHP_ROOT_GATE                       0x000011E2
#define ACLK_PHP_BIU_GATE                        0x000011E3
#define PCLK_PHP_BIU_GATE                        0x000011E4
#define PCLK_PHP_GRF_GATE                        0x000011E6
#define PCLK_PCIE0_GATE                          0x000011E7
#define CLK_PCIE0_AUX_GATE                       0x000011E8
#define ACLK_PCIE0_MSTR_GATE                     0x000011E9
#define ACLK_PCIE0_SLV_GATE                      0x000011EA
#define ACLK_PCIE0_DBI_GATE                      0x000011EB
#define PCLK_PCIE1_GATE                          0x000011EC
#define CLK_PCIE1_AUX_GATE                       0x000011ED
#define ACLK_PCIE1_MSTR_GATE                     0x000011EE
#define ACLK_PCIE1_SLV_GATE                      0x000011EF

// SUBSYS_CRU_GATE_CON31(Offset:0x87C)
#define ACLK_PCIE1_DBI_GATE                      0x000011F0
#define ACLK_USB2OTG_GATE                        0x000011FA
#define CLK_REF_USB2OTG_GATE                     0x000011FB
#define PCLK_USBPHY_GATE                         0x000011FC
#define CLK_REF_USBPHY_GATE                      0x000011FD

// SUBSYS_CRU_GATE_CON32(Offset:0x880)
#define PCLK_USBPHY_GRF_GATE                     0x00001200
#define ACLK_USB3OTG0_GATE                       0x00001201
#define CLK_REF_USB3OTG0_GATE                    0x00001202
#define CLK_SUSPEND_USB3OTG0_GATE                0x00001203
#define CLK_EXTREF_TIMEOUT_PHP_GATE              0x0000120D
#define CLK_TEST_JUDGE_24M_PHP_GATE              0x0000120E

// SUBSYS_CRU_GATE_CON34(Offset:0x888)
#define HCLK_CE_ROOT_GATE                        0x00001220
#define PCLK_CE_ROOT_GATE                        0x00001221
#define ACLK_CE_ROOT_GATE                        0x00001222
#define ACLK_CE_BIU_GATE                         0x00001223
#define PCLK_CE_BIU_GATE                         0x00001224
#define HCLK_CE_BIU_GATE                         0x00001225
#define PCLK_OTPC_NS_GATE                        0x00001227
#define PCLK_OTPC_S_GATE                         0x00001228
#define PCLK_OTP_MASK_GATE                       0x00001229
#define CLK_OTPC_SECURE_SRC_GATE                 0x0000122B

// SUBSYS_CRU_GATE_CON35(Offset:0x88C)
#define HCLK_CRYPTO_NS_GATE                      0x00001230
#define HCLK_CRYPTO_S_GATE                       0x00001231
#define CLK_PKA_CRYPTO_S_GATE                    0x00001232
#define ACLK_CRYPTO_S_GATE                       0x00001233
#define HCLK_RKRNG_NS_GATE                       0x00001234
#define HCLK_RKRNG_S_GATE                        0x00001235
#define HCLK_KL_GATE                             0x00001236
#define PCLK_KL_GATE                             0x00001237
#define PCLK_KEYREADER_GATE                      0x00001238
#define CLK_TEST_JUDGE_24M_CE_GATE               0x00001239

// SUBSYS_CRU_CLKSEL_CON00(Offset:0x300)
#define CLK_L0PLL_SRC_DIV                        0x05000100
#define CLK_L0PLL_SRC_SEL                        0x01050100
#define CLK_L0PLL_SRC_SEL_XIN_OSC0_FUNC          0U
#define CLK_L0PLL_SRC_SEL_CLK_L0PLL_PH0          1U

// SUBSYS_CRU_CLKSEL_CON01(Offset:0x304)
#define CLK_DRAM_REFRESH_DIV                     0x05040101
#define CLK_DRAM_REFRESH_SEL                     0x02090101
#define CLK_DRAM_REFRESH_SEL_CLK_GPLL_MUX        0U
#define CLK_DRAM_REFRESH_SEL_CLK_MPLL_MUX        1U
#define CLK_DRAM_REFRESH_SEL_CLK_DPLL_MUX        2U
#define CLK_DRAM_REFRESH_SEL_CLK_L0PLL_SRC       3U
#define ACLK_MESH_TOP_ROOT_SEL                   0x010D0101
#define ACLK_MESH_TOP_ROOT_SEL_CLK_MPLL_MUX      0U
#define ACLK_MESH_TOP_ROOT_SEL_CLK_DPLL_MUX      1U

// SUBSYS_CRU_CLKSEL_CON02(Offset:0x308)
#define SCLK_APB2ASB_SLV_IP3_DIV                 0x05000102
#define SCLK_APB2ASB_SLV_IP3_SEL                 0x02050102
#define SCLK_APB2ASB_SLV_IP3_SEL_CLK_GPLL_MUX    0U
#define SCLK_APB2ASB_SLV_IP3_SEL_CLK_MPLL_MUX    1U
#define SCLK_APB2ASB_SLV_IP3_SEL_CLK_DPLL_MUX    2U

// SUBSYS_CRU_CLKSEL_CON03(Offset:0x30C)
#define CLK_GPLL_DIV20_DIV                       0x05000103
#define CLK_GPLL_DIV10_DIV                       0x05070103
#define CLK_GPLL_DIV20_SEL                       0x02050103
#define CLK_GPLL_DIV20_SEL_CLK_GPLL_MUX          0U
#define CLK_GPLL_DIV20_SEL_CLK_MPLL_MUX          1U
#define CLK_GPLL_DIV20_SEL_CLK_DPLL_MUX          2U
#define CLK_GPLL_DIV20_SEL_CLK_L0PLL_SRC         3U
#define CLK_GPLL_DIV10_SEL                       0x020C0103
#define CLK_GPLL_DIV10_SEL_CLK_GPLL_MUX          0U
#define CLK_GPLL_DIV10_SEL_CLK_MPLL_MUX          1U
#define CLK_GPLL_DIV10_SEL_CLK_DPLL_MUX          2U
#define CLK_GPLL_DIV10_SEL_CLK_L0PLL_SRC         3U

// SUBSYS_CRU_CLKSEL_CON04(Offset:0x310)
#define CLK_DPLL_DIV4_DIV                        0x05070104
#define CLK_DPLL_DIV4_SEL                        0x020C0104
#define CLK_DPLL_DIV4_SEL_CLK_GPLL_MUX           0U
#define CLK_DPLL_DIV4_SEL_CLK_MPLL_MUX           1U
#define CLK_DPLL_DIV4_SEL_CLK_DPLL_MUX           2U
#define CLK_DPLL_DIV4_SEL_CLK_L0PLL_SRC          3U

// SUBSYS_CRU_CLKSEL_CON06(Offset:0x318)
#define CLK_DPLL_DIV2_DIV                        0x05070106
#define CLK_DPLL_DIV2_SEL                        0x020C0106
#define CLK_DPLL_DIV2_SEL_CLK_GPLL_MUX           0U
#define CLK_DPLL_DIV2_SEL_CLK_MPLL_MUX           1U
#define CLK_DPLL_DIV2_SEL_CLK_DPLL_MUX           2U
#define CLK_DPLL_DIV2_SEL_CLK_L0PLL_SRC          3U

// SUBSYS_CRU_CLKSEL_CON09(Offset:0x324)
#define CLK_MATRIX_GMAC_125M_SRC_DIV             0x05070109
#define CLK_MATRIX_GMAC_125M_SRC_SEL             0x020C0109
#define CLK_MATRIX_GMAC_125M_SRC_SEL_CLK_GPLL_MUX 0U
#define CLK_MATRIX_GMAC_125M_SRC_SEL_CLK_MPLL_MUX 1U
#define CLK_MATRIX_GMAC_125M_SRC_SEL_CLK_DPLL_MUX 2U

// SUBSYS_CRU_CLKSEL_CON10(Offset:0x328)
#define REFCLKO25M_GMAC_OUT_DIV                  0x0707010A
#define REFCLKO25M_GMAC_OUT_SEL                  0x020E010A
#define REFCLKO25M_GMAC_OUT_SEL_CLK_GPLL_MUX     0U
#define REFCLKO25M_GMAC_OUT_SEL_CLK_MPLL_MUX     1U
#define REFCLKO25M_GMAC_OUT_SEL_CLK_DPLL_MUX     2U

// SUBSYS_CRU_CLKSEL_CON11(Offset:0x32C)
#define ACLK_TOP_ROOT_DIV                        0x0500010B
#define ACLK_TOP_ROOT_SEL                        0x0205010B
#define ACLK_TOP_ROOT_SEL_CLK_GPLL_MUX           0U
#define ACLK_TOP_ROOT_SEL_CLK_MPLL_MUX           1U
#define ACLK_TOP_ROOT_SEL_CLK_DPLL_MUX           2U
#define ACLK_TOP_ROOT_SEL_CLK_L0PLL_SRC          3U
#define PCLK_TOP_ROOT_SEL                        0x0207010B
#define PCLK_TOP_ROOT_SEL_CLK_GPLL_DIV10         0U
#define PCLK_TOP_ROOT_SEL_CLK_GPLL_DIV20         1U
#define PCLK_TOP_ROOT_SEL_XIN_OSC0_FUNC          2U

// SUBSYS_CRU_CLKSEL_CON12(Offset:0x330)
#define CLK_MATRIX_AUDIO_FRAC_0_DIV              0x2000010C

// SUBSYS_CRU_CLKSEL_CON13(Offset:0x334)
#define CLK_MATRIX_AUDIO_FRAC_0_SEL              0x0300010D
#define CLK_MATRIX_AUDIO_FRAC_0_SEL_CLK_GPLL_MUX 0U
#define CLK_MATRIX_AUDIO_FRAC_0_SEL_CLK_MPLL_MUX 1U
#define CLK_MATRIX_AUDIO_FRAC_0_SEL_CLK_DPLL_MUX 2U
#define CLK_MATRIX_AUDIO_FRAC_0_SEL_CLK_L0PLL_SRC 3U
#define CLK_MATRIX_AUDIO_FRAC_0_SEL_XIN_OSC0_FUNC 4U

// SUBSYS_CRU_CLKSEL_CON19(Offset:0x34C)
#define HCLK_TOP_ROOT_SEL                        0x02020113
#define HCLK_TOP_ROOT_SEL_CLK_DPLL_DIV4          0U
#define HCLK_TOP_ROOT_SEL_CLK_GPLL_DIV10         1U
#define HCLK_TOP_ROOT_SEL_CLK_GPLL_DIV20         2U
#define HCLK_TOP_ROOT_SEL_XIN_OSC0_FUNC          3U

// SUBSYS_CRU_CLKSEL_CON20(Offset:0x350)
#define CLK_MATRIX_UART_FRAC_0_DIV               0x20000114

// SUBSYS_CRU_CLKSEL_CON21(Offset:0x354)
#define CLK_MATRIX_UART_FRAC_0_SEL               0x03000115
#define CLK_MATRIX_UART_FRAC_0_SEL_CLK_GPLL_MUX  0U
#define CLK_MATRIX_UART_FRAC_0_SEL_CLK_MPLL_MUX  1U
#define CLK_MATRIX_UART_FRAC_0_SEL_CLK_DPLL_MUX  2U
#define CLK_MATRIX_UART_FRAC_0_SEL_CLK_L0PLL_SRC 3U
#define CLK_MATRIX_UART_FRAC_0_SEL_XIN_OSC0_FUNC 4U

// SUBSYS_CRU_CLKSEL_CON22(Offset:0x358)
#define CLK_MATRIX_UART_FRAC_1_DIV               0x20000116

// SUBSYS_CRU_CLKSEL_CON23(Offset:0x35C)
#define CLK_MATRIX_UART_FRAC_1_SEL               0x03000117
#define CLK_MATRIX_UART_FRAC_1_SEL_CLK_GPLL_MUX  0U
#define CLK_MATRIX_UART_FRAC_1_SEL_CLK_MPLL_MUX  1U
#define CLK_MATRIX_UART_FRAC_1_SEL_CLK_DPLL_MUX  2U
#define CLK_MATRIX_UART_FRAC_1_SEL_CLK_L0PLL_SRC 3U
#define CLK_MATRIX_UART_FRAC_1_SEL_XIN_OSC0_FUNC 4U

// SUBSYS_CRU_CLKSEL_CON24(Offset:0x360)
#define CLK_MATRIX_UART_FRAC_2_DIV               0x20000118

// SUBSYS_CRU_CLKSEL_CON25(Offset:0x364)
#define CLK_TESTOUT_TOP_DIV                      0x06030119
#define CLK_MATRIX_UART_FRAC_2_SEL               0x03000119
#define CLK_MATRIX_UART_FRAC_2_SEL_CLK_GPLL_MUX  0U
#define CLK_MATRIX_UART_FRAC_2_SEL_CLK_MPLL_MUX  1U
#define CLK_MATRIX_UART_FRAC_2_SEL_CLK_DPLL_MUX  2U
#define CLK_MATRIX_UART_FRAC_2_SEL_CLK_L0PLL_SRC 3U
#define CLK_MATRIX_UART_FRAC_2_SEL_XIN_OSC0_FUNC 4U
#define CLK_TESTOUT_TOP_SEL                      0x03090119
#define CLK_TESTOUT_TOP_SEL_CLK_GPLL_MUX         0U
#define CLK_TESTOUT_TOP_SEL_CLK_MPLL_MUX         1U
#define CLK_TESTOUT_TOP_SEL_CLK_DPLL_MUX         2U
#define CLK_TESTOUT_TOP_SEL_CLK_L0PLL_SRC        3U
#define CLK_TESTOUT_TOP_SEL_CLK_DEEPSLOW         4U
#define CLK_TESTOUT_SEL                          0x030C0119
#define CLK_TESTOUT_SEL_CLK_TESTOUT_GRP0         0U
#define CLK_TESTOUT_SEL_CLK_TESTOUT_GRP1         1U
#define CLK_TESTOUT_SEL_CLK_TESTOUT_GRP2         2U
#define CLK_TESTOUT_SEL_CLK_TESTOUT_GRP3         3U
#define CLK_TESTOUT_SEL_CLK_TESTOUT_GRP4         4U

// SUBSYS_CRU_CLKSEL_CON26(Offset:0x368)
#define SCLK_APB2ASB_MST_IP3_DIV                 0x0503011A
#define CLK_TESTOUT_0_SEL                        0x0300011A
#define CLK_TESTOUT_0_SEL_CLK_TESTOUT            0U
#define CLK_TESTOUT_0_SEL_CLK_RKGRO_LOCSYS0_DRAM 1U
#define CLK_TESTOUT_0_SEL_CLK_RKGRO_LOCSYS0_LOGIC 2U
#define CLK_TESTOUT_0_SEL_CLK_RKGRO_LOCSYS7_DRAM 3U
#define CLK_TESTOUT_0_SEL_CLK_RKGRO_LOCSYS7_LOGIC 4U
#define SCLK_APB2ASB_MST_IP3_SEL                 0x0208011A
#define SCLK_APB2ASB_MST_IP3_SEL_CLK_GPLL_MUX    0U
#define SCLK_APB2ASB_MST_IP3_SEL_CLK_MPLL_MUX    1U
#define SCLK_APB2ASB_MST_IP3_SEL_CLK_DPLL_MUX    2U
#define SCLK_APB2ASB_MST_IP3_SEL_CLK_L0PLL_SRC   3U
#define CLK_TESTOUT_1_SEL                        0x030A011A
#define CLK_TESTOUT_1_SEL_CLK_TESTOUT            0U
#define CLK_TESTOUT_1_SEL_CLK_RKGRO_LOCSYS0_DRAM 1U
#define CLK_TESTOUT_1_SEL_CLK_RKGRO_LOCSYS0_LOGIC 2U
#define CLK_TESTOUT_1_SEL_CLK_RKGRO_LOCSYS7_DRAM 3U
#define CLK_TESTOUT_1_SEL_CLK_RKGRO_LOCSYS7_LOGIC 4U

// SUBSYS_CRU_CLKSEL_CON27(Offset:0x36C)
#define CLK_TESTOUT_GRP0_SEL                     0x0305011B
#define CLK_TESTOUT_GRP0_SEL_CLK_TESTOUT_TOP     0U
#define CLK_TESTOUT_GRP0_SEL_CLK_PVTPLL_RISCV_CORE 1U
#define CLK_TESTOUT_GRP1_SEL                     0x0308011B
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS0 0U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS1 1U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS2 2U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS3 3U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS4 4U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS5 5U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS6 6U
#define CLK_TESTOUT_GRP1_SEL_CLK_PVTPLL_RKNN_LOCSYS7 7U
#define CLK_TESTOUT_GRP2_SEL                     0x030B011B
#define CLK_TESTOUT_GRP2_SEL_CLK_PVTPLL_RISCV_LOCSYS2 0U
#define CLK_TESTOUT_GRP2_SEL_CLK_PVTPLL_RISCV_LOCSYS4 1U
#define CLK_TESTOUT_GRP2_SEL_CLK_NNS_PVTPLL_TESTOUT 2U
#define CLK_TESTOUT_GRP3_SEL                     0x010E011B
#define CLK_TESTOUT_GRP4_SEL                     0x010F011B

// SUBSYS_CRU_CLKSEL_CON37(Offset:0x394)
#define ACLK_PERI_ROOT_DIV                       0x05040125
#define HCLK_PERI_ROOT_SEL                       0x02000125
#define HCLK_PERI_ROOT_SEL_CLK_DPLL_DIV4         0U
#define HCLK_PERI_ROOT_SEL_CLK_GPLL_DIV10        1U
#define HCLK_PERI_ROOT_SEL_CLK_GPLL_DIV20        2U
#define HCLK_PERI_ROOT_SEL_XIN_OSC0_FUNC         3U
#define PCLK_PERI_ROOT_SEL                       0x02020125
#define PCLK_PERI_ROOT_SEL_CLK_GPLL_DIV10        0U
#define PCLK_PERI_ROOT_SEL_CLK_GPLL_DIV20        1U
#define PCLK_PERI_ROOT_SEL_XIN_OSC0_FUNC         2U
#define ACLK_PERI_ROOT_SEL                       0x02090125
#define ACLK_PERI_ROOT_SEL_CLK_GPLL_MUX          0U
#define ACLK_PERI_ROOT_SEL_CLK_MPLL_MUX          1U
#define ACLK_PERI_ROOT_SEL_CLK_DPLL_MUX          2U
#define ACLK_PERI_ROOT_SEL_CLK_L0PLL_SRC         3U

// SUBSYS_CRU_CLKSEL_CON38(Offset:0x398)
#define CLK_SMBUS_SEL                            0x020E0126
#define CLK_SMBUS_SEL_CLK_DPLL_DIV4              0U
#define CLK_SMBUS_SEL_CLK_GPLL_DIV10             1U
#define CLK_SMBUS_SEL_CLK_GPLL_DIV20             2U
#define CLK_SMBUS_SEL_XIN_OSC0_FUNC              3U

// SUBSYS_CRU_CLKSEL_CON39(Offset:0x39C)
#define CLK_I2C0_SEL                             0x02000127
#define CLK_I2C0_SEL_CLK_DPLL_DIV4               0U
#define CLK_I2C0_SEL_CLK_GPLL_DIV10              1U
#define CLK_I2C0_SEL_CLK_GPLL_DIV20              2U
#define CLK_I2C0_SEL_XIN_OSC0_FUNC               3U
#define CLK_I2C1_SEL                             0x02020127
#define CLK_I2C1_SEL_CLK_DPLL_DIV4               0U
#define CLK_I2C1_SEL_CLK_GPLL_DIV10              1U
#define CLK_I2C1_SEL_CLK_GPLL_DIV20              2U
#define CLK_I2C1_SEL_XIN_OSC0_FUNC               3U
#define CLK_I2C2_SEL                             0x02040127
#define CLK_I2C2_SEL_CLK_DPLL_DIV4               0U
#define CLK_I2C2_SEL_CLK_GPLL_DIV10              1U
#define CLK_I2C2_SEL_CLK_GPLL_DIV20              2U
#define CLK_I2C2_SEL_XIN_OSC0_FUNC               3U
#define CLK_I2C3_SEL                             0x02060127
#define CLK_I2C3_SEL_CLK_DPLL_DIV4               0U
#define CLK_I2C3_SEL_CLK_GPLL_DIV10              1U
#define CLK_I2C3_SEL_CLK_GPLL_DIV20              2U
#define CLK_I2C3_SEL_XIN_OSC0_FUNC               3U
#define CLK_I2C4_SEL                             0x02080127
#define CLK_I2C4_SEL_CLK_DPLL_DIV4               0U
#define CLK_I2C4_SEL_CLK_GPLL_DIV10              1U
#define CLK_I2C4_SEL_CLK_GPLL_DIV20              2U
#define CLK_I2C4_SEL_XIN_OSC0_FUNC               3U

// SUBSYS_CRU_CLKSEL_CON40(Offset:0x3A0)
#define CLK_TSADC_DIV                            0x05020128
#define CLK_TSADC_SEL                            0x03070128
#define CLK_TSADC_SEL_CLK_GPLL_MUX               0U
#define CLK_TSADC_SEL_CLK_MPLL_MUX               1U
#define CLK_TSADC_SEL_CLK_DPLL_MUX               2U
#define CLK_TSADC_SEL_CLK_L0PLL_SRC              3U
#define CLK_TSADC_SEL_XIN_OSC0_FUNC              4U

// SUBSYS_CRU_CLKSEL_CON41(Offset:0x3A4)
#define SCLK_UART0_DIV                           0x08000129
#define SCLK_UART0_SEL                           0x03080129
#define SCLK_UART0_SEL_CLK_GPLL_MUX              0U
#define SCLK_UART0_SEL_CLK_MPLL_MUX              1U
#define SCLK_UART0_SEL_CLK_DPLL_MUX              2U
#define SCLK_UART0_SEL_CLK_L0PLL_SRC             3U
#define SCLK_UART0_SEL_XIN_OSC0_FUNC             4U
#define SCLK_UART0_SEL_CLK_MATRIX_UART_FRAC_0    5U

// SUBSYS_CRU_CLKSEL_CON42(Offset:0x3A8)
#define SCLK_UART1_DIV                           0x0800012A
#define SCLK_UART1_SEL                           0x0308012A
#define SCLK_UART1_SEL_CLK_GPLL_MUX              0U
#define SCLK_UART1_SEL_CLK_MPLL_MUX              1U
#define SCLK_UART1_SEL_CLK_DPLL_MUX              2U
#define SCLK_UART1_SEL_CLK_L0PLL_SRC             3U
#define SCLK_UART1_SEL_XIN_OSC0_FUNC             4U
#define SCLK_UART1_SEL_CLK_MATRIX_UART_FRAC_1    5U

// SUBSYS_CRU_CLKSEL_CON43(Offset:0x3AC)
#define SCLK_UART2_DIV                           0x0800012B
#define SCLK_UART2_SEL                           0x0308012B
#define SCLK_UART2_SEL_CLK_GPLL_MUX              0U
#define SCLK_UART2_SEL_CLK_MPLL_MUX              1U
#define SCLK_UART2_SEL_CLK_DPLL_MUX              2U
#define SCLK_UART2_SEL_CLK_L0PLL_SRC             3U
#define SCLK_UART2_SEL_XIN_OSC0_FUNC             4U
#define SCLK_UART2_SEL_CLK_MATRIX_UART_FRAC_2    5U

// SUBSYS_CRU_CLKSEL_CON46(Offset:0x3B8)
#define MCLK_SAI_SRC_DIV                         0x0800012E
#define MCLK_SAI_SRC_SEL                         0x0308012E
#define MCLK_SAI_SRC_SEL_CLK_GPLL_MUX            0U
#define MCLK_SAI_SRC_SEL_CLK_MPLL_MUX            1U
#define MCLK_SAI_SRC_SEL_CLK_DPLL_MUX            2U
#define MCLK_SAI_SRC_SEL_CLK_L0PLL_SRC           3U
#define MCLK_SAI_SRC_SEL_XIN_OSC0_FUNC           4U
#define MCLK_SAI_SRC_SEL_CLK_MATRIX_AUDIO_FRAC_0 5U
#define MCLK_SAI_SEL                             0x010B012E
#define MCLK_SAI_SEL_MCLK_SAI_SRC                0U
#define MCLK_SAI_SEL_SAI_MCLKIN                  1U

// SUBSYS_CRU_CLKSEL_CON49(Offset:0x3C4)
#define CLK_SPI0_SEL                             0x020B0131
#define CLK_SPI0_SEL_CLK_DPLL_DIV4               0U
#define CLK_SPI0_SEL_CLK_GPLL_DIV10              1U
#define CLK_SPI0_SEL_XIN_OSC0_FUNC               2U
#define CLK_SPI1_SEL                             0x020D0131
#define CLK_SPI1_SEL_CLK_DPLL_DIV4               0U
#define CLK_SPI1_SEL_CLK_GPLL_DIV10              1U
#define CLK_SPI1_SEL_XIN_OSC0_FUNC               2U

// SUBSYS_CRU_CLKSEL_CON50(Offset:0x3C8)
#define CLK_GMAC_PTP_REF_SRC_DIV                 0x05060132
#define CLK_PWM_SEL                              0x02020132
#define CLK_PWM_SEL_CLK_GPLL_DIV10               0U
#define CLK_PWM_SEL_CLK_GPLL_DIV20               1U
#define CLK_PWM_SEL_XIN_OSC0_FUNC                2U
#define CLK_TIMER0_ROOT_SEL                      0x01040132
#define CLK_TIMER0_ROOT_SEL_CLK_GPLL_DIV10       0U
#define CLK_TIMER0_ROOT_SEL_XIN_OSC0_FUNC        1U
#define CLK_GMAC_PTP_REF_SRC_SEL                 0x030B0132
#define CLK_GMAC_PTP_REF_SRC_SEL_CLK_GPLL_MUX    0U
#define CLK_GMAC_PTP_REF_SRC_SEL_CLK_MPLL_MUX    1U
#define CLK_GMAC_PTP_REF_SRC_SEL_CLK_DPLL_MUX    2U
#define CLK_GMAC_PTP_REF_SRC_SEL_CLK_L0PLL_SRC   3U
#define CLK_GMAC_PTP_REF_SRC_SEL_GMAC_PTP_REFCLK_IN 4U

// SUBSYS_CRU_CLKSEL_CON51(Offset:0x3CC)
#define CCLK_SRC_SDMMC0_DIV                      0x06000133
#define CCLK_SRC_SDMMC0_SEL                      0x03060133
#define CCLK_SRC_SDMMC0_SEL_CLK_GPLL_MUX         0U
#define CCLK_SRC_SDMMC0_SEL_CLK_MPLL_MUX         1U
#define CCLK_SRC_SDMMC0_SEL_CLK_DPLL_MUX         2U
#define CCLK_SRC_SDMMC0_SEL_CLK_L0PLL_SRC        3U
#define CCLK_SRC_SDMMC0_SEL_XIN_OSC0_FUNC        4U

// SUBSYS_CRU_CLKSEL_CON53(Offset:0x3D4)
#define SCLK_FSPI_X2_DIV                         0x06020135
#define SCLK_FSPI_X2_SEL                         0x03080135
#define SCLK_FSPI_X2_SEL_CLK_GPLL_MUX            0U
#define SCLK_FSPI_X2_SEL_CLK_MPLL_MUX            1U
#define SCLK_FSPI_X2_SEL_CLK_DPLL_MUX            2U
#define SCLK_FSPI_X2_SEL_CLK_L0PLL_SRC           3U
#define SCLK_FSPI_X2_SEL_XIN_OSC0_FUNC           4U

// SUBSYS_CRU_CLKSEL_CON54(Offset:0x3D8)
#define CLK_EXTREF_TIMEOUT_PERI_DIV              0x08000136

// SUBSYS_CRU_CLKSEL_CON56(Offset:0x3E0)
#define CLK_MATRIX_PCIE0_100M_SRC_DIV            0x06000138
#define CLK_REF_PCIE0_INNER_PHY_SEL              0x01060138
#define CLK_REF_PCIE0_INNER_PHY_SEL_CLK_MATRIX_PCIE0_100M_SRC 0U
#define CLK_REF_PCIE0_INNER_PHY_SEL_XIN_OSC0_PLL 1U

// SUBSYS_CRU_CLKSEL_CON58(Offset:0x3E8)
#define CLK_MATRIX_PCIE1_100M_SRC_DIV            0x0600013A
#define CLK_REF_PCIE1_INNER_PHY_SEL              0x0106013A
#define CLK_REF_PCIE1_INNER_PHY_SEL_CLK_MATRIX_PCIE1_100M_SRC 0U
#define CLK_REF_PCIE1_INNER_PHY_SEL_XIN_OSC0_PLL 1U

// SUBSYS_CRU_CLKSEL_CON66(Offset:0x408)
#define MBIST_CLK_CLK_CORE_SRC_DIV               0x03000142
#define CLK_CORE_SRC_DIV                         0x05030142
#define CLK_CORE_SRC_SEL                         0x02080142
#define CLK_CORE_SRC_SEL_CLK_GPLL_MUX            0U
#define CLK_CORE_SRC_SEL_CLK_MPLL_MUX            1U
#define CLK_CORE_SRC_SEL_CLK_DPLL_MUX            2U
#define CLK_CORE_SRC_SEL_CLK_L0PLL_SRC           3U

// SUBSYS_CRU_CLKSEL_CON67(Offset:0x40C)
#define PCLK_CORE_ROOT_DIV                       0x05000143
#define SCLK_APB2ASB_MST_DIV                     0x05090143
#define PCLK_CORE_ROOT_SEL                       0x02050143
#define PCLK_CORE_ROOT_SEL_CLK_GPLL_MUX          0U
#define PCLK_CORE_ROOT_SEL_CLK_MPLL_MUX          1U
#define PCLK_CORE_ROOT_SEL_CLK_DPLL_MUX          2U
#define PCLK_CORE_ROOT_SEL_CLK_L0PLL_SRC         3U
#define CLK_PLL_CPU_CORE_SEL                     0x02070143
#define CLK_PLL_CPU_CORE_SEL_CLK_CORE_SRC_OUT    0U
#define CLK_PLL_CPU_CORE_SEL_CLK_CORE_PVTPLL_SRC 1U
#define CLK_PLL_CPU_CORE_SEL_CLK_CORE_CLEAN      2U
#define SCLK_APB2ASB_MST_SEL                     0x020E0143
#define SCLK_APB2ASB_MST_SEL_CLK_GPLL_MUX        0U
#define SCLK_APB2ASB_MST_SEL_CLK_MPLL_MUX        1U
#define SCLK_APB2ASB_MST_SEL_CLK_DPLL_MUX        2U
#define SCLK_APB2ASB_MST_SEL_CLK_L0PLL_SRC       3U

// SUBSYS_CRU_CLKSEL_CON68(Offset:0x410)
#define ACLK_M_CORE_LLP_BIU_DIV                  0x05000144
#define ACLK_M_CORE_BIU_DIV                      0x05050144

// SUBSYS_CRU_CLKSEL_CON69(Offset:0x414)
#define CLK_PIC_CORE_DIV                         0x05000145
#define CLK_SCANHS_ACLK_LLP_CORE_DIV             0x05080145
#define CLK_PIC_CORE_SEL                         0x02050145
#define CLK_PIC_CORE_SEL_CLK_GPLL_MUX            0U
#define CLK_PIC_CORE_SEL_CLK_MPLL_MUX            1U
#define CLK_PIC_CORE_SEL_CLK_DPLL_MUX            2U
#define CLK_PIC_CORE_SEL_CLK_L0PLL_SRC           3U
#define CLK_CORE_PVTPLL_SRC_SEL                  0x01070145
#define CLK_CORE_PVTPLL_SRC_SEL_XIN_OSC0_FUNC    0U
#define CLK_CORE_PVTPLL_SRC_SEL_CLK_CORE_PVTPLL  1U

// SUBSYS_CRU_CLKSEL_CON70(Offset:0x418)
#define CLK_SCANHS_ACLK_M_CORE_DIV               0x05000146

// SUBSYS_CRU_CLKSEL_CON74(Offset:0x428)
#define ACLK_VIDEO_ROOT_DIV                      0x0502014A
#define CLK_CORE_RGA2E_DIV                       0x0509014A
#define HCLK_VIDEO_ROOT_SEL                      0x0200014A
#define HCLK_VIDEO_ROOT_SEL_CLK_DPLL_DIV4        0U
#define HCLK_VIDEO_ROOT_SEL_CLK_GPLL_DIV10       1U
#define HCLK_VIDEO_ROOT_SEL_CLK_GPLL_DIV20       2U
#define HCLK_VIDEO_ROOT_SEL_XIN_OSC0_FUNC        3U
#define ACLK_VIDEO_ROOT_SEL                      0x0207014A
#define ACLK_VIDEO_ROOT_SEL_CLK_GPLL_MUX         0U
#define ACLK_VIDEO_ROOT_SEL_CLK_MPLL_MUX         1U
#define ACLK_VIDEO_ROOT_SEL_CLK_DPLL_MUX         2U
#define ACLK_VIDEO_ROOT_SEL_CLK_L0PLL_SRC        3U
#define CLK_CORE_RGA2E_SEL                       0x020E014A
#define CLK_CORE_RGA2E_SEL_CLK_GPLL_MUX          0U
#define CLK_CORE_RGA2E_SEL_CLK_MPLL_MUX          1U
#define CLK_CORE_RGA2E_SEL_CLK_DPLL_MUX          2U
#define CLK_CORE_RGA2E_SEL_CLK_L0PLL_SRC         3U

// SUBSYS_CRU_CLKSEL_CON76(Offset:0x430)
#define PCLK_PMU_ROOT_SEL                        0x0200014C
#define PCLK_PMU_ROOT_SEL_CLK_GPLL_DIV10         0U
#define PCLK_PMU_ROOT_SEL_CLK_GPLL_DIV20         1U
#define PCLK_PMU_ROOT_SEL_XIN_OSC0_FUNC          2U
#define PCLK_PMU_ROOT_SEL_CLK_DEEPSLOW           3U
#define CLK_PMU_SEL                              0x0106014C
#define CLK_PMU_SEL_XIN_OSC0_FUNC                0U
#define CLK_PMU_SEL_CLK_DEEPSLOW                 1U

// SUBSYS_CRU_CLKSEL_CON77(Offset:0x434)
#define CLK_DEEPSLOW_DIV                         0x2000014D

// SUBSYS_CRU_CLKSEL_CON79(Offset:0x43C)
#define ACLK_PHP_ROOT_DIV                        0x0504014F
#define PCLK_PHP_ROOT_SEL                        0x0202014F
#define PCLK_PHP_ROOT_SEL_CLK_GPLL_DIV10         0U
#define PCLK_PHP_ROOT_SEL_CLK_GPLL_DIV20         1U
#define PCLK_PHP_ROOT_SEL_XIN_OSC0_FUNC          2U
#define ACLK_PHP_ROOT_SEL                        0x0209014F
#define ACLK_PHP_ROOT_SEL_CLK_GPLL_MUX           0U
#define ACLK_PHP_ROOT_SEL_CLK_MPLL_MUX           1U
#define ACLK_PHP_ROOT_SEL_CLK_DPLL_MUX           2U
#define ACLK_PHP_ROOT_SEL_CLK_L0PLL_SRC          3U

// SUBSYS_CRU_CLKSEL_CON80(Offset:0x440)
#define CLK_EXTREF_TIMEOUT_PHP_DIV               0x08000150

// SUBSYS_CRU_CLKSEL_CON82(Offset:0x448)
#define ACLK_CE_ROOT_DIV                         0x05040152
#define HCLK_CE_ROOT_SEL                         0x02000152
#define HCLK_CE_ROOT_SEL_CLK_DPLL_DIV4           0U
#define HCLK_CE_ROOT_SEL_CLK_GPLL_DIV10          1U
#define HCLK_CE_ROOT_SEL_CLK_GPLL_DIV20          2U
#define HCLK_CE_ROOT_SEL_XIN_OSC0_FUNC           3U
#define PCLK_CE_ROOT_SEL                         0x02020152
#define PCLK_CE_ROOT_SEL_CLK_GPLL_DIV10          0U
#define PCLK_CE_ROOT_SEL_CLK_GPLL_DIV20          1U
#define PCLK_CE_ROOT_SEL_XIN_OSC0_FUNC           2U
#define ACLK_CE_ROOT_SEL                         0x02090152
#define ACLK_CE_ROOT_SEL_CLK_GPLL_MUX            0U
#define ACLK_CE_ROOT_SEL_CLK_MPLL_MUX            1U
#define ACLK_CE_ROOT_SEL_CLK_DPLL_MUX            2U
#define ACLK_CE_ROOT_SEL_CLK_L0PLL_SRC           3U
#define CLK_PKA_CRYPTO_S_SEL                     0x020B0152
#define CLK_PKA_CRYPTO_S_SEL_CLK_DPLL_DIV2       0U
#define CLK_PKA_CRYPTO_S_SEL_CLK_DPLL_DIV4       1U
#define CLK_PKA_CRYPTO_S_SEL_CLK_GPLL_DIV10      2U
#define CLK_PKA_CRYPTO_S_SEL_XIN_OSC0_FUNC       3U

#endif
