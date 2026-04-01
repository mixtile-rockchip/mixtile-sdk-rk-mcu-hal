/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#ifndef __RK1820_ICC_H
#define __RK1820_ICC_H
#ifdef __cplusplus
  extern "C" {
#endif
/****************************************************************************************/
/*                                                                                      */
/*                               Module Structure Section                               */
/*                                                                                      */
/****************************************************************************************/

/****************************************************************************************/
/*                                                                                      */
/*                                Module Address Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Memory Base */
#define FSPI_QOSGENERATOR_BASE                0x1034010000ULL /* FSPI_QoSGenerator base address */
#define GMAC_QOSGENERATOR_BASE                0x1034010080ULL /* GMAC_QoSGenerator base address */
#define PCIE2_0_QOSGENERATOR_BASE             0x1034040000ULL /* PCIE2_0_QoSGenerator base address */
#define PCIE2_1_QOSGENERATOR_BASE             0x1034040080ULL /* PCIE2_1_QoSGenerator base address */
#define RGA_QOSGENERATOR_BASE                 0x1034030000ULL /* RGA_QoSGenerator base address */
#define SRV_M0_QOSGENERATOR_BASE              0x1034000000ULL /* SRV_M0_QoSGenerator base address */
#define SRV_MP_QOSGENERATOR_BASE              0x1034000080ULL /* SRV_MP_QoSGenerator base address */
#define RKCE_QOSGENERATOR_BASE                0x1034050100ULL /* RKCE_QoSGenerator base address */
#define RKDMA_QOSGENERATOR_BASE               0x1034010100ULL /* RKDMA_QoSGenerator base address */
#define RKJPEG_QOSGENERATOR_BASE              0x1034030080ULL /* RKJPEG_QosGenerator base address */
#define SDMMC_QOSGENERATOR_BASE               0x1034010180ULL /* SDMMC_QoSGenerator base address */
#define USB2_QOSGENERATOR_BASE                0x1034040180ULL /* USB2_QoSGenerator base address */
#define USB3_QOSGENERATOR_BASE                0x1034040200ULL /* USB3_QoSGenerator base address */
#define VRV_M0_N2_QOSGENERATOR_BASE           0xC82010000ULL  /* VRV_M0_NODE2_QoSGenerator base address */
#define VRV_M0_N4_QOSGENERATOR_BASE           0xD02010000ULL  /* VRV_M0_NODE4_QoSGenerator base address */
#define VRV_MP_N2_QOSGENERATOR_BASE           0xC82010080ULL  /* VRV_MP_NODE2_QoSGenerator base address */
#define VRV_MP_N4_QOSGENERATOR_BASE           0xD02010080ULL  /* VRV_MP_NODE4_QoSGenerator base address */
#define NPU_M0_QOSGENERATOR_BASE(n)           (0xC02020000ULL | ((uint64_t)(n) << 30))  /* NPU_M0_QoSGenerator base address */
#define NPU_M1_QOSGENERATOR_BASE(n)           (0xC02020080ULL | ((uint64_t)(n) << 30))  /* NPU_M1_QoSGenerator base address */
#define NPU_M2_QOSGENERATOR_BASE(n)           (0xC02020100ULL | ((uint64_t)(n) << 30))  /* NPU_M2_QoSGenerator base address */
#define NPU_M3_QOSGENERATOR_BASE(n)           (0xC02020180ULL | ((uint64_t)(n) << 30))  /* NPU_M3_QoSGenerator base address */

#define FSPI_SHAPING_BASE                     0x1034010208ULL /* FSPI_SHAPING base address */
#define GMAC_SHAPING_BASE                     0x1034010288ULL /* GMAC_SHAPING base address */
#define PCIE2_0_SHAPING_BASE                  0x1034040288ULL /* PCIE2_0_SHAPING base address */
#define PCIE2_1_SHAPING_BASE                  0x1034040308ULL /* PCIE2_1_SHAPING base address */
#define RGA_SHAPING_BASE                      0x1034030108ULL /* RGA_SHAPING base address */
#define SRV_M0_SHAPING_BASE                   0x1034000188ULL /* SRV_M0_SHAPING base address */
#define SRV_MP_SHAPING_BASE                   0x1034000208ULL /* SRV_MP_SHAPING base address */
#define RKCE_SHAPING_BASE                     0x1034050388ULL /* RKCE_SHAPING base address */
#define RKDMA_SHAPING_BASE                    0x1034010308ULL /* RKDMA_SHAPING base address */
#define RKJPEG_SHAPING_BASE                   0x1034030188ULL /* RKJPEG_SHAPING base address */
#define SDMMC_SHAPING_BASE                    0x1034010388ULL /* SDMMC_SHAPING base address */
#define USB2_SHAPING_BASE                     0x1034040408ULL /* USB2_SHAPING base address */
#define USB3_SHAPING_BASE                     0x1034040488ULL /* USB3_SHAPING base address */
#define VRV_M0_N2_SHAPING_BASE                0xC82010188ULL  /* VRV_M0_NODE2_SHAPING base address */
#define VRV_M0_N4_SHAPING_BASE                0xD02010188ULL  /* VRV_M0_NODE4_SHAPING base address */
#define VRV_MP_N2_SHAPING_BASE                0xC82010208ULL  /* VRV_MP_NODE2_SHAPING base address */
#define VRV_MP_N4_SHAPING_BASE                0xD02010208ULL  /* VRV_MP_NODE4_SHAPING base address */
#define NPU_M0_SHAPING_BASE(n)                (0xC02020208ULL | ((uint64_t)(n) << 30))  /* NPU_M0_SHAPING base address */
#define NPU_M1_SHAPING_BASE(n)                (0xC02020288ULL | ((uint64_t)(n) << 30))  /* NPU_M1_SHAPING base address */
#define NPU_M2_SHAPING_BASE(n)                (0xC02020308ULL | ((uint64_t)(n) << 30))  /* NPU_M2_SHAPING base address */
#define RKMESH_SHAPING_BASE(n)                (0xC02000988ULL | ((uint64_t)(n) << 30))  /* RKMESH_SHAPING base address */

/****************************************************************************************/
/*                                                                                      */
/*                               Module Variable Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Module Variable Define */

#define FSPI_QOSGENERATOR      ((void *) FSPI_QOSGENERATOR_BASE)
#define GMAC_QOSGENERATOR      ((void *) GMAC_QOSGENERATOR_BASE)
#define PCIE2_0_QOSGENERATOR   ((void *) PCIE2_0_QOSGENERATOR_BASE)
#define PCIE2_1_QOSGENERATOR   ((void *) PCIE2_1_QOSGENERATOR_BASE)
#define RGA_QOSGENERATOR       ((void *) RGA_QOSGENERATOR_BASE)
#define SRV_M0_QOSGENERATOR    ((void *) SRV_M0_QOSGENERATOR_BASE)
#define SRV_MP_QOSGENERATOR    ((void *) SRV_MP_QOSGENERATOR_BASE)
#define RKCE_QOSGENERATOR      ((void *) RKCE_QOSGENERATOR_BASE)
#define RKDMA_QOSGENERATOR     ((void *) RKDMA_QOSGENERATOR_BASE)
#define RKJPEG_QOSGENERATOR    ((void *) RKJPEG_QOSGENERATOR_BASE)
#define SDMMC_QOSGENERATOR     ((void *) SDMMC_QOSGENERATOR_BASE)
#define USB2_QOSGENERATOR      ((void *) USB2_QOSGENERATOR_BASE)
#define USB3_QOSGENERATOR      ((void *) USB3_QOSGENERATOR_BASE)
#define VRV_M0_N2_QOSGENERATOR ((void *) VRV_M0_N2_QOSGENERATOR_BASE)
#define VRV_M0_N4_QOSGENERATOR ((void *) VRV_M0_N4_QOSGENERATOR_BASE)
#define VRV_MP_N2_QOSGENERATOR ((void *) VRV_MP_N2_QOSGENERATOR_BASE)
#define VRV_MP_N4_QOSGENERATOR ((void *) VRV_MP_N4_QOSGENERATOR_BASE)
#define NPU_M0_QOSGENERATOR(n) ((void *) NPU_M0_QOSGENERATOR_BASE(n))
#define NPU_M1_QOSGENERATOR(n) ((void *) NPU_M1_QOSGENERATOR_BASE(n))
#define NPU_M2_QOSGENERATOR(n) ((void *) NPU_M2_QOSGENERATOR_BASE(n))
#define NPU_M3_QOSGENERATOR(n) ((void *) NPU_M3_QOSGENERATOR_BASE(n))

#define FSPI_SHAPING           ((void *) FSPI_SHAPING_BASE)
#define GMAC_SHAPING           ((void *) GMAC_SHAPING_BASE)
#define PCIE2_0_SHAPING        ((void *) PCIE2_0_SHAPING_BASE)
#define PCIE2_1_SHAPING        ((void *) PCIE2_1_SHAPING_BASE)
#define RGA_SHAPING            ((void *) RGA_SHAPING_BASE)
#define SRV_M0_SHAPING         ((void *) SRV_M0_SHAPING_BASE)
#define SRV_MP_SHAPING         ((void *) SRV_MP_SHAPING_BASE)
#define RKCE_SHAPING           ((void *) RKCE_SHAPING_BASE)
#define RKDMA_SHAPING          ((void *) RKDMA_SHAPING_BASE)
#define RKJPEG_SHAPING         ((void *) RKJPEG_SHAPING_BASE)
#define SDMMC_SHAPING          ((void *) SDMMC_SHAPING_BASE)
#define USB2_SHAPING           ((void *) USB2_SHAPING_BASE)
#define USB3_SHAPING           ((void *) USB3_SHAPING_BASE)
#define VRV_M0_N2_SHAPING      ((void *) VRV_M0_N2_SHAPING_BASE)
#define VRV_M0_N4_SHAPING      ((void *) VRV_M0_N4_SHAPING_BASE)
#define VRV_MP_N2_SHAPING      ((void *) VRV_MP_N2_SHAPING_BASE)
#define VRV_MP_N4_SHAPING      ((void *) VRV_MP_N4_SHAPING_BASE)
#define NPU_M0_SHAPING(n)      ((void *) NPU_M0_SHAPING_BASE(n))
#define NPU_M1_SHAPING(n)      ((void *) NPU_M1_SHAPING_BASE(n))
#define NPU_M2_SHAPING(n)      ((void *) NPU_M2_SHAPING_BASE(n))
#define RKMESH_SHAPING(n)      ((void *) RKMESH_SHAPING_BASE(n))

#define IS_FSPI_QOSGENERATOR_INSTANCE(instance) ((instance) == FSPI_QOSGENERATOR)
#define IS_GMAC_QOSGENERATOR_INSTANCE(instance) ((instance) == GMAC_QOSGENERATOR)
#define IS_PCIE2_0_QOSGENERATOR_INSTANCE(instance) ((instance) == PCIE2_0_QOSGENERATOR)
#define IS_PCIE2_1_QOSGENERATOR_INSTANCE(instance) ((instance) == PCIE2_1_QOSGENERATOR)
#define IS_RGA_QOSGENERATOR_INSTANCE(instance) ((instance) == RGA_QOSGENERATOR)
#define IS_SRV_M0_QOSGENERATOR_INSTANCE(instance) ((instance) == SRV_M0_QOSGENERATOR)
#define IS_SRV_MP_QOSGENERATOR_INSTANCE(instance) ((instance) == SRV_MP_QOSGENERATOR)
#define IS_RKCE_QOSGENERATOR_INSTANCE(instance) ((instance) == RKCE_QOSGENERATOR)
#define IS_RKDMA_QOSGENERATOR_INSTANCE(instance) ((instance) == RKDMA_QOSGENERATOR)
#define IS_RKJPEG_QOSGENERATOR_INSTANCE(instance) ((instance) == RKJPEG_QOSGENERATOR)
#define IS_SDMMC_QOSGENERATOR_INSTANCE(instance) ((instance) == SDMMC_QOSGENERATOR)
#define IS_USB2_QOSGENERATOR_INSTANCE(instance) ((instance) == USB2_QOSGENERATOR)
#define IS_USB3_QOSGENERATOR_INSTANCE(instance) ((instance) == USB3_QOSGENERATOR)
#define IS_VRV_M0_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == VRV_M0_N2_QOSGENERATOR)
#define IS_VRV_M0_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == VRV_M0_N4_QOSGENERATOR)
#define IS_VRV_MP_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == VRV_MP_N2_QOSGENERATOR)
#define IS_VRV_MP_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == VRV_MP_N4_QOSGENERATOR)
#define IS_NPU_M0_N0_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(0))
#define IS_NPU_M0_N1_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(1))
#define IS_NPU_M0_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(2))
#define IS_NPU_M0_N3_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(3))
#define IS_NPU_M0_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(4))
#define IS_NPU_M0_N5_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(5))
#define IS_NPU_M0_N6_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(6))
#define IS_NPU_M0_N7_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M0_QOSGENERATOR(7))
#define IS_NPU_M1_N0_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(0))
#define IS_NPU_M1_N1_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(1))
#define IS_NPU_M1_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(2))
#define IS_NPU_M1_N3_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(3))
#define IS_NPU_M1_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(4))
#define IS_NPU_M1_N5_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(5))
#define IS_NPU_M1_N6_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(6))
#define IS_NPU_M1_N7_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M1_QOSGENERATOR(7))
#define IS_NPU_M2_N0_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(0))
#define IS_NPU_M2_N1_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(1))
#define IS_NPU_M2_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(2))
#define IS_NPU_M2_N3_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(3))
#define IS_NPU_M2_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(4))
#define IS_NPU_M2_N5_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(5))
#define IS_NPU_M2_N6_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(6))
#define IS_NPU_M2_N7_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M2_QOSGENERATOR(7))
#define IS_NPU_M3_N0_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(0))
#define IS_NPU_M3_N1_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(1))
#define IS_NPU_M3_N2_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(2))
#define IS_NPU_M3_N3_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(3))
#define IS_NPU_M3_N4_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(4))
#define IS_NPU_M3_N5_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(5))
#define IS_NPU_M3_N6_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(6))
#define IS_NPU_M3_N7_QOSGENERATOR_INSTANCE(instance) ((instance) == NPU_M3_QOSGENERATOR(7))

#define IS_FSPI_SHAPING_INSTANCE(instance) ((instance) == FSPI_SHAPING)
#define IS_GMAC_SHAPING_INSTANCE(instance) ((instance) == GMAC_SHAPING)
#define IS_PCIE2_0_SHAPING_INSTANCE(instance) ((instance) == PCIE2_0_SHAPING)
#define IS_PCIE2_1_SHAPING_INSTANCE(instance) ((instance) == PCIE2_1_SHAPING)
#define IS_RGA_SHAPING_INSTANCE(instance) ((instance) == RGA_SHAPING)
#define IS_SRV_M0_SHAPING_INSTANCE(instance) ((instance) == SRV_M0_SHAPING)
#define IS_SRV_MP_SHAPING_INSTANCE(instance) ((instance) == SRV_MP_SHAPING)
#define IS_RKCE_SHAPING_INSTANCE(instance) ((instance) == RKCE_SHAPING)
#define IS_RKDMA_SHAPING_INSTANCE(instance) ((instance) == RKDMA_SHAPING)
#define IS_RKJPEG_SHAPING_INSTANCE(instance) ((instance) == RKJPEG_SHAPING)
#define IS_SDMMC_SHAPING_INSTANCE(instance) ((instance) == SDMMC_SHAPING)
#define IS_USB2_SHAPING_INSTANCE(instance) ((instance) == USB2_SHAPING)
#define IS_USB3_SHAPING_INSTANCE(instance) ((instance) == USB3_SHAPING)
#define IS_VRV_M0_N2_SHAPING_INSTANCE(instance) ((instance) == VRV_M0_N2_SHAPING)
#define IS_VRV_M0_N4_SHAPING_INSTANCE(instance) ((instance) == VRV_M0_N4_SHAPING)
#define IS_VRV_MP_N2_SHAPING_INSTANCE(instance) ((instance) == VRV_MP_N2_SHAPING)
#define IS_VRV_MP_N4_SHAPING_INSTANCE(instance) ((instance) == VRV_MP_N4_SHAPING)
#define IS_NPU_M0_N0_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(0))
#define IS_NPU_M0_N1_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(1))
#define IS_NPU_M0_N2_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(2))
#define IS_NPU_M0_N3_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(3))
#define IS_NPU_M0_N4_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(4))
#define IS_NPU_M0_N5_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(5))
#define IS_NPU_M0_N6_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(6))
#define IS_NPU_M0_N7_SHAPING_INSTANCE(instance) ((instance) == NPU_M0_SHAPING(7))
#define IS_NPU_M1_N0_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(0))
#define IS_NPU_M1_N1_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(1))
#define IS_NPU_M1_N2_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(2))
#define IS_NPU_M1_N3_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(3))
#define IS_NPU_M1_N4_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(4))
#define IS_NPU_M1_N5_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(5))
#define IS_NPU_M1_N6_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(6))
#define IS_NPU_M1_N7_SHAPING_INSTANCE(instance) ((instance) == NPU_M1_SHAPING(7))
#define IS_NPU_M2_N0_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(0))
#define IS_NPU_M2_N1_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(1))
#define IS_NPU_M2_N2_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(2))
#define IS_NPU_M2_N3_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(3))
#define IS_NPU_M2_N4_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(4))
#define IS_NPU_M2_N5_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(5))
#define IS_NPU_M2_N6_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(6))
#define IS_NPU_M2_N7_SHAPING_INSTANCE(instance) ((instance) == NPU_M2_SHAPING(7))
#define IS_RKMESH_N0_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(0))
#define IS_RKMESH_N1_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(1))
#define IS_RKMESH_N2_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(2))
#define IS_RKMESH_N3_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(3))
#define IS_RKMESH_N4_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(4))
#define IS_RKMESH_N5_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(5))
#define IS_RKMESH_N6_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(6))
#define IS_RKMESH_N7_SHAPING_INSTANCE(instance) ((instance) == RKMESH_SHAPING(7))

#define IS_VALID_QOSGENERATOR(instance)            (IS_FSPI_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_GMAC_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_PCIE2_0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_PCIE2_1_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_RGA_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_SRV_M0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_SRV_MP_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_RKCE_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_RKDMA_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_RKJPEG_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_SDMMC_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_USB2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_USB3_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_VRV_M0_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_VRV_M0_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_VRV_MP_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_VRV_MP_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N1_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N3_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N5_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N6_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N7_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N1_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N3_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N5_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N6_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N7_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N1_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N3_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N5_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N6_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N7_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N0_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N1_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N2_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N3_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N4_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N5_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N6_QOSGENERATOR_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M3_N7_QOSGENERATOR_INSTANCE((void*)instance))
#define IS_VALID_SHAPING(instance)                 (IS_FSPI_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_GMAC_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_PCIE2_0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_PCIE2_1_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RGA_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_SRV_M0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_SRV_MP_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKCE_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKDMA_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKJPEG_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_SDMMC_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_USB2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_USB3_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_VRV_M0_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_VRV_M0_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_VRV_MP_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_VRV_MP_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N1_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N3_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N5_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N6_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M0_N7_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N1_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N3_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N5_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N6_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M1_N7_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N1_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N3_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N5_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N6_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_NPU_M2_N7_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N0_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N1_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N2_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N3_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N4_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N5_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N6_SHAPING_INSTANCE((void*)instance) ||\
                                                    IS_RKMESH_N7_SHAPING_INSTANCE((void*)instance))

/****************************************************************************************/
/*                                                                                      */
/*                               Register Bitmap Section                                */
/*                                                                                      */
/****************************************************************************************/

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __RK1820_ICC_H */
