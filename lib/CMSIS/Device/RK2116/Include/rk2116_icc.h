/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#ifndef __RK2116_ICC_H
#define __RK2116_ICC_H
#ifdef __cplusplus
  extern "C" {
#endif
/****************************************************************************************/
/*                                                                                      */
/*                               Module Structure Section                               */
/*                                                                                      */
/****************************************************************************************/
#ifndef __ASSEMBLY__
/* DSP0QOSGENERATOR Register Structure Define */
struct DSP0QOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* DSP1QOSGENERATOR Register Structure Define */
struct DSP1QOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* CORECMSTQOSGENERATOR Register Structure Define */
struct CORECMSTQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* CORESMSTQOSGENERATOR Register Structure Define */
struct CORESMSTQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* CRYPTOQOSGENERATOR Register Structure Define */
struct CRYPTOQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* DFT2APBQOSGENERATOR Register Structure Define */
struct DFT2APBQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* FLEXBUSQOSGENERATOR Register Structure Define */
struct FLEXBUSQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* I2C2APBQOSGENERATOR Register Structure Define */
struct I2C2APBQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* SPI2APBQOSGENERATOR Register Structure Define */
struct SPI2APBQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* USBQOSGENERATOR Register Structure Define */
struct USBQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* VOPQOSGENERATOR Register Structure Define */
struct VOPQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* DMACPERIAQOSGENERATOR Register Structure Define */
struct DMACPERIAQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* SDMMCQOSGENERATOR Register Structure Define */
struct SDMMCQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* DMACPERIBQOSGENERATOR Register Structure Define */
struct DMACPERIBQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* FSPIQOSGENERATOR Register Structure Define */
struct FSPIQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
/* MACQOSGENERATOR Register Structure Define */
struct MACQOSGENERATOR_REG {
    __I  uint32_t ID_COREID;                          /* Address Offset: 0x0000 */
    __I  uint32_t ID_REVISIONID;                      /* Address Offset: 0x0004 */
    __IO uint32_t PRIORITY;                           /* Address Offset: 0x0008 */
    __IO uint32_t MODE;                               /* Address Offset: 0x000C */
    __IO uint32_t BANDWIDTH;                          /* Address Offset: 0x0010 */
    __IO uint32_t SATURATION;                         /* Address Offset: 0x0014 */
    __IO uint32_t EXTCONTROL;                         /* Address Offset: 0x0018 */
};
#endif /*  __ASSEMBLY__  */
/****************************************************************************************/
/*                                                                                      */
/*                                Module Address Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Memory Base */
#define DSP0QOSGENERATOR_BASE          0x40900000UL /* DSP0QOSGENERATOR base address */
#define DSP1QOSGENERATOR_BASE          0x40900080UL /* DSP1QOSGENERATOR base address */
#define CORECMSTQOSGENERATOR_BASE      0x40920000UL /* CORECMSTQOSGENERATOR base address */
#define CORESMSTQOSGENERATOR_BASE      0x40920080UL /* CORESMSTQOSGENERATOR base address */
#define CRYPTOQOSGENERATOR_BASE        0x40920100UL /* CRYPTOQOSGENERATOR base address */
#define DFT2APBQOSGENERATOR_BASE       0x40920180UL /* DFT2APBQOSGENERATOR base address */
#define FLEXBUSQOSGENERATOR_BASE       0x40920200UL /* FLEXBUSQOSGENERATOR base address */
#define I2C2APBQOSGENERATOR_BASE       0x40920280UL /* I2C2APBQOSGENERATOR base address */
#define SPI2APBQOSGENERATOR_BASE       0x40920300UL /* SPI2APBQOSGENERATOR base address */
#define USBQOSGENERATOR_BASE           0x40920380UL /* USBQOSGENERATOR base address */
#define VOPQOSGENERATOR_BASE           0x40920400UL /* VOPQOSGENERATOR base address */
#define DMACPERIAQOSGENERATOR_BASE     0x40930000UL /* DMACPERIAQOSGENERATOR base address */
#define SDMMCQOSGENERATOR_BASE         0x40930080UL /* SDMMCQOSGENERATOR base address */
#define DMACPERIBQOSGENERATOR_BASE     0x40940000UL /* DMACPERIBQOSGENERATOR base address */
#define FSPIQOSGENERATOR_BASE          0x40940080UL /* FSPIQOSGENERATOR base address */
#define MACQOSGENERATOR_BASE           0x40940100UL /* MACQOSGENERATOR base address */
/****************************************************************************************/
/*                                                                                      */
/*                               Module Variable Section                                */
/*                                                                                      */
/****************************************************************************************/
/* Module Variable Define */

#define DSP0QOSGENERATOR     ((struct DSP0QOSGENERATOR_REG *) DSP0QOSGENERATOR_BASE)
#define DSP1QOSGENERATOR     ((struct DSP1QOSGENERATOR_REG *) DSP1QOSGENERATOR_BASE)
#define CORECMSTQOSGENERATOR ((struct CORECMSTQOSGENERATOR_REG *) CORECMSTQOSGENERATOR_BASE)
#define CORESMSTQOSGENERATOR ((struct CORESMSTQOSGENERATOR_REG *) CORESMSTQOSGENERATOR_BASE)
#define CRYPTOQOSGENERATOR   ((struct CRYPTOQOSGENERATOR_REG *) CRYPTOQOSGENERATOR_BASE)
#define DFT2APBQOSGENERATOR  ((struct DFT2APBQOSGENERATOR_REG *) DFT2APBQOSGENERATOR_BASE)
#define FLEXBUSQOSGENERATOR  ((struct FLEXBUSQOSGENERATOR_REG *) FLEXBUSQOSGENERATOR_BASE)
#define I2C2APBQOSGENERATOR  ((struct I2C2APBQOSGENERATOR_REG *) I2C2APBQOSGENERATOR_BASE)
#define SPI2APBQOSGENERATOR  ((struct SPI2APBQOSGENERATOR_REG *) SPI2APBQOSGENERATOR_BASE)
#define USBQOSGENERATOR      ((struct USBQOSGENERATOR_REG *) USBQOSGENERATOR_BASE)
#define VOPQOSGENERATOR      ((struct VOPQOSGENERATOR_REG *) VOPQOSGENERATOR_BASE)
#define DMACPERIAQOSGENERATOR ((struct DMACPERIAQOSGENERATOR_REG *) DMACPERIAQOSGENERATOR_BASE)
#define SDMMCQOSGENERATOR    ((struct SDMMCQOSGENERATOR_REG *) SDMMCQOSGENERATOR_BASE)
#define DMACPERIBQOSGENERATOR ((struct DMACPERIBQOSGENERATOR_REG *) DMACPERIBQOSGENERATOR_BASE)
#define FSPIQOSGENERATOR     ((struct FSPIQOSGENERATOR_REG *) FSPIQOSGENERATOR_BASE)
#define MACQOSGENERATOR      ((struct MACQOSGENERATOR_REG *) MACQOSGENERATOR_BASE)

#define IS_DSP0QOSGENERATOR_INSTANCE(instance) ((instance) == DSP0QOSGENERATOR)
#define IS_DSP1QOSGENERATOR_INSTANCE(instance) ((instance) == DSP1QOSGENERATOR)
#define IS_CORECMSTQOSGENERATOR_INSTANCE(instance) ((instance) == CORECMSTQOSGENERATOR)
#define IS_CORESMSTQOSGENERATOR_INSTANCE(instance) ((instance) == CORESMSTQOSGENERATOR)
#define IS_CRYPTOQOSGENERATOR_INSTANCE(instance) ((instance) == CRYPTOQOSGENERATOR)
#define IS_DFT2APBQOSGENERATOR_INSTANCE(instance) ((instance) == DFT2APBQOSGENERATOR)
#define IS_FLEXBUSQOSGENERATOR_INSTANCE(instance) ((instance) == FLEXBUSQOSGENERATOR)
#define IS_I2C2APBQOSGENERATOR_INSTANCE(instance) ((instance) == I2C2APBQOSGENERATOR)
#define IS_SPI2APBQOSGENERATOR_INSTANCE(instance) ((instance) == SPI2APBQOSGENERATOR)
#define IS_USBQOSGENERATOR_INSTANCE(instance) ((instance) == USBQOSGENERATOR)
#define IS_VOPQOSGENERATOR_INSTANCE(instance) ((instance) == VOPQOSGENERATOR)
#define IS_DMACPERIAQOSGENERATOR_INSTANCE(instance) ((instance) == DMACPERIAQOSGENERATOR)
#define IS_SDMMCQOSGENERATOR_INSTANCE(instance) ((instance) == SDMMCQOSGENERATOR)
#define IS_DMACPERIBQOSGENERATOR_INSTANCE(instance) ((instance) == DMACPERIBQOSGENERATOR)
#define IS_FSPIQOSGENERATOR_INSTANCE(instance) ((instance) == FSPIQOSGENERATOR)
#define IS_MACQOSGENERATOR_INSTANCE(instance) ((instance) == MACQOSGENERATOR)
/****************************************************************************************/
/*                                                                                      */
/*                               Register Bitmap Section                                */
/*                                                                                      */
/****************************************************************************************/
/************************************DSP0QOSGENERATOR************************************/
/* ID_COREID */
#define DSP0QOSGENERATOR_ID_COREID_OFFSET                  (0x0U)
#define DSP0QOSGENERATOR_ID_COREID                         (0xCF3B0C04U)
#define DSP0QOSGENERATOR_ID_COREID_CORETYPEID_SHIFT        (0U)
#define DSP0QOSGENERATOR_ID_COREID_CORETYPEID_MASK         (0xFFU << DSP0QOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)       /* 0x000000FF */
#define DSP0QOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT      (8U)
#define DSP0QOSGENERATOR_ID_COREID_CORECHECKSUM_MASK       (0xFFFFFFU << DSP0QOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define DSP0QOSGENERATOR_ID_REVISIONID_OFFSET              (0x4U)
#define DSP0QOSGENERATOR_ID_REVISIONID                     (0x52E5C00U)
#define DSP0QOSGENERATOR_ID_REVISIONID_USERID_SHIFT        (0U)
#define DSP0QOSGENERATOR_ID_REVISIONID_USERID_MASK         (0xFFU << DSP0QOSGENERATOR_ID_REVISIONID_USERID_SHIFT)       /* 0x000000FF */
#define DSP0QOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT       (8U)
#define DSP0QOSGENERATOR_ID_REVISIONID_BUILDID_MASK        (0xFFFFFFU << DSP0QOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)  /* 0xFFFFFF00 */
/* PRIORITY */
#define DSP0QOSGENERATOR_PRIORITY_OFFSET                   (0x8U)
#define DSP0QOSGENERATOR_PRIORITY_P0_SHIFT                 (0U)
#define DSP0QOSGENERATOR_PRIORITY_P0_MASK                  (0x7U << DSP0QOSGENERATOR_PRIORITY_P0_SHIFT)                 /* 0x00000007 */
#define DSP0QOSGENERATOR_PRIORITY_P1_SHIFT                 (8U)
#define DSP0QOSGENERATOR_PRIORITY_P1_MASK                  (0x7U << DSP0QOSGENERATOR_PRIORITY_P1_SHIFT)                 /* 0x00000700 */
/* MODE */
#define DSP0QOSGENERATOR_MODE_OFFSET                       (0xCU)
#define DSP0QOSGENERATOR_MODE_MODE_SHIFT                   (0U)
#define DSP0QOSGENERATOR_MODE_MODE_MASK                    (0x3U << DSP0QOSGENERATOR_MODE_MODE_SHIFT)                   /* 0x00000003 */
/* BANDWIDTH */
#define DSP0QOSGENERATOR_BANDWIDTH_OFFSET                  (0x10U)
#define DSP0QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT         (0U)
#define DSP0QOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK          (0x1FFFU << DSP0QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)      /* 0x00001FFF */
/* SATURATION */
#define DSP0QOSGENERATOR_SATURATION_OFFSET                 (0x14U)
#define DSP0QOSGENERATOR_SATURATION_SATURATION_SHIFT       (0U)
#define DSP0QOSGENERATOR_SATURATION_SATURATION_MASK        (0x3FFU << DSP0QOSGENERATOR_SATURATION_SATURATION_SHIFT)     /* 0x000003FF */
/* EXTCONTROL */
#define DSP0QOSGENERATOR_EXTCONTROL_OFFSET                 (0x18U)
#define DSP0QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT      (0U)
#define DSP0QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK       (0x1U << DSP0QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)      /* 0x00000001 */
#define DSP0QOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT         (1U)
#define DSP0QOSGENERATOR_EXTCONTROL_EXTTHREN_MASK          (0x1U << DSP0QOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)         /* 0x00000002 */
#define DSP0QOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT         (2U)
#define DSP0QOSGENERATOR_EXTCONTROL_INTCLKEN_MASK          (0x1U << DSP0QOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)         /* 0x00000004 */
#define DSP0QOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT       (3U)
#define DSP0QOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK        (0x1U << DSP0QOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)       /* 0x00000008 */
/************************************DSP1QOSGENERATOR************************************/
/* ID_COREID */
#define DSP1QOSGENERATOR_ID_COREID_OFFSET                  (0x0U)
#define DSP1QOSGENERATOR_ID_COREID                         (0x985B2804U)
#define DSP1QOSGENERATOR_ID_COREID_CORETYPEID_SHIFT        (0U)
#define DSP1QOSGENERATOR_ID_COREID_CORETYPEID_MASK         (0xFFU << DSP1QOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)       /* 0x000000FF */
#define DSP1QOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT      (8U)
#define DSP1QOSGENERATOR_ID_COREID_CORECHECKSUM_MASK       (0xFFFFFFU << DSP1QOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define DSP1QOSGENERATOR_ID_REVISIONID_OFFSET              (0x4U)
#define DSP1QOSGENERATOR_ID_REVISIONID                     (0x52E5C00U)
#define DSP1QOSGENERATOR_ID_REVISIONID_USERID_SHIFT        (0U)
#define DSP1QOSGENERATOR_ID_REVISIONID_USERID_MASK         (0xFFU << DSP1QOSGENERATOR_ID_REVISIONID_USERID_SHIFT)       /* 0x000000FF */
#define DSP1QOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT       (8U)
#define DSP1QOSGENERATOR_ID_REVISIONID_BUILDID_MASK        (0xFFFFFFU << DSP1QOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)  /* 0xFFFFFF00 */
/* PRIORITY */
#define DSP1QOSGENERATOR_PRIORITY_OFFSET                   (0x8U)
#define DSP1QOSGENERATOR_PRIORITY_P0_SHIFT                 (0U)
#define DSP1QOSGENERATOR_PRIORITY_P0_MASK                  (0x7U << DSP1QOSGENERATOR_PRIORITY_P0_SHIFT)                 /* 0x00000007 */
#define DSP1QOSGENERATOR_PRIORITY_P1_SHIFT                 (8U)
#define DSP1QOSGENERATOR_PRIORITY_P1_MASK                  (0x7U << DSP1QOSGENERATOR_PRIORITY_P1_SHIFT)                 /* 0x00000700 */
/* MODE */
#define DSP1QOSGENERATOR_MODE_OFFSET                       (0xCU)
#define DSP1QOSGENERATOR_MODE_MODE_SHIFT                   (0U)
#define DSP1QOSGENERATOR_MODE_MODE_MASK                    (0x3U << DSP1QOSGENERATOR_MODE_MODE_SHIFT)                   /* 0x00000003 */
/* BANDWIDTH */
#define DSP1QOSGENERATOR_BANDWIDTH_OFFSET                  (0x10U)
#define DSP1QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT         (0U)
#define DSP1QOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK          (0x1FFFU << DSP1QOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)      /* 0x00001FFF */
/* SATURATION */
#define DSP1QOSGENERATOR_SATURATION_OFFSET                 (0x14U)
#define DSP1QOSGENERATOR_SATURATION_SATURATION_SHIFT       (0U)
#define DSP1QOSGENERATOR_SATURATION_SATURATION_MASK        (0x3FFU << DSP1QOSGENERATOR_SATURATION_SATURATION_SHIFT)     /* 0x000003FF */
/* EXTCONTROL */
#define DSP1QOSGENERATOR_EXTCONTROL_OFFSET                 (0x18U)
#define DSP1QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT      (0U)
#define DSP1QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK       (0x1U << DSP1QOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)      /* 0x00000001 */
#define DSP1QOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT         (1U)
#define DSP1QOSGENERATOR_EXTCONTROL_EXTTHREN_MASK          (0x1U << DSP1QOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)         /* 0x00000002 */
#define DSP1QOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT         (2U)
#define DSP1QOSGENERATOR_EXTCONTROL_INTCLKEN_MASK          (0x1U << DSP1QOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)         /* 0x00000004 */
#define DSP1QOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT       (3U)
#define DSP1QOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK        (0x1U << DSP1QOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)       /* 0x00000008 */
/**********************************CORECMSTQOSGENERATOR**********************************/
/* ID_COREID */
#define CORECMSTQOSGENERATOR_ID_COREID_OFFSET              (0x0U)
#define CORECMSTQOSGENERATOR_ID_COREID                     (0xA7761504U)
#define CORECMSTQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT    (0U)
#define CORECMSTQOSGENERATOR_ID_COREID_CORETYPEID_MASK     (0xFFU << CORECMSTQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)   /* 0x000000FF */
#define CORECMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT  (8U)
#define CORECMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK   (0xFFFFFFU << CORECMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define CORECMSTQOSGENERATOR_ID_REVISIONID_OFFSET          (0x4U)
#define CORECMSTQOSGENERATOR_ID_REVISIONID                 (0x52E5C00U)
#define CORECMSTQOSGENERATOR_ID_REVISIONID_USERID_SHIFT    (0U)
#define CORECMSTQOSGENERATOR_ID_REVISIONID_USERID_MASK     (0xFFU << CORECMSTQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)   /* 0x000000FF */
#define CORECMSTQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT   (8U)
#define CORECMSTQOSGENERATOR_ID_REVISIONID_BUILDID_MASK    (0xFFFFFFU << CORECMSTQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define CORECMSTQOSGENERATOR_PRIORITY_OFFSET               (0x8U)
#define CORECMSTQOSGENERATOR_PRIORITY_P0_SHIFT             (0U)
#define CORECMSTQOSGENERATOR_PRIORITY_P0_MASK              (0x7U << CORECMSTQOSGENERATOR_PRIORITY_P0_SHIFT)             /* 0x00000007 */
#define CORECMSTQOSGENERATOR_PRIORITY_P1_SHIFT             (8U)
#define CORECMSTQOSGENERATOR_PRIORITY_P1_MASK              (0x7U << CORECMSTQOSGENERATOR_PRIORITY_P1_SHIFT)             /* 0x00000700 */
/* MODE */
#define CORECMSTQOSGENERATOR_MODE_OFFSET                   (0xCU)
#define CORECMSTQOSGENERATOR_MODE_MODE_SHIFT               (0U)
#define CORECMSTQOSGENERATOR_MODE_MODE_MASK                (0x3U << CORECMSTQOSGENERATOR_MODE_MODE_SHIFT)               /* 0x00000003 */
/* BANDWIDTH */
#define CORECMSTQOSGENERATOR_BANDWIDTH_OFFSET              (0x10U)
#define CORECMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT     (0U)
#define CORECMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK      (0x7FFU << CORECMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)   /* 0x000007FF */
/* SATURATION */
#define CORECMSTQOSGENERATOR_SATURATION_OFFSET             (0x14U)
#define CORECMSTQOSGENERATOR_SATURATION_SATURATION_SHIFT   (0U)
#define CORECMSTQOSGENERATOR_SATURATION_SATURATION_MASK    (0x3FFU << CORECMSTQOSGENERATOR_SATURATION_SATURATION_SHIFT) /* 0x000003FF */
/* EXTCONTROL */
#define CORECMSTQOSGENERATOR_EXTCONTROL_OFFSET             (0x18U)
#define CORECMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT  (0U)
#define CORECMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK   (0x1U << CORECMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)  /* 0x00000001 */
#define CORECMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT     (1U)
#define CORECMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK      (0x1U << CORECMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)     /* 0x00000002 */
#define CORECMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT     (2U)
#define CORECMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK      (0x1U << CORECMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)     /* 0x00000004 */
#define CORECMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT   (3U)
#define CORECMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK    (0x1U << CORECMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)   /* 0x00000008 */
/**********************************CORESMSTQOSGENERATOR**********************************/
/* ID_COREID */
#define CORESMSTQOSGENERATOR_ID_COREID_OFFSET              (0x0U)
#define CORESMSTQOSGENERATOR_ID_COREID                     (0x7DB9D404U)
#define CORESMSTQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT    (0U)
#define CORESMSTQOSGENERATOR_ID_COREID_CORETYPEID_MASK     (0xFFU << CORESMSTQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)   /* 0x000000FF */
#define CORESMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT  (8U)
#define CORESMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK   (0xFFFFFFU << CORESMSTQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define CORESMSTQOSGENERATOR_ID_REVISIONID_OFFSET          (0x4U)
#define CORESMSTQOSGENERATOR_ID_REVISIONID                 (0x52E5C00U)
#define CORESMSTQOSGENERATOR_ID_REVISIONID_USERID_SHIFT    (0U)
#define CORESMSTQOSGENERATOR_ID_REVISIONID_USERID_MASK     (0xFFU << CORESMSTQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)   /* 0x000000FF */
#define CORESMSTQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT   (8U)
#define CORESMSTQOSGENERATOR_ID_REVISIONID_BUILDID_MASK    (0xFFFFFFU << CORESMSTQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define CORESMSTQOSGENERATOR_PRIORITY_OFFSET               (0x8U)
#define CORESMSTQOSGENERATOR_PRIORITY_P0_SHIFT             (0U)
#define CORESMSTQOSGENERATOR_PRIORITY_P0_MASK              (0x7U << CORESMSTQOSGENERATOR_PRIORITY_P0_SHIFT)             /* 0x00000007 */
#define CORESMSTQOSGENERATOR_PRIORITY_P1_SHIFT             (8U)
#define CORESMSTQOSGENERATOR_PRIORITY_P1_MASK              (0x7U << CORESMSTQOSGENERATOR_PRIORITY_P1_SHIFT)             /* 0x00000700 */
/* MODE */
#define CORESMSTQOSGENERATOR_MODE_OFFSET                   (0xCU)
#define CORESMSTQOSGENERATOR_MODE_MODE_SHIFT               (0U)
#define CORESMSTQOSGENERATOR_MODE_MODE_MASK                (0x3U << CORESMSTQOSGENERATOR_MODE_MODE_SHIFT)               /* 0x00000003 */
/* BANDWIDTH */
#define CORESMSTQOSGENERATOR_BANDWIDTH_OFFSET              (0x10U)
#define CORESMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT     (0U)
#define CORESMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK      (0x7FFU << CORESMSTQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)   /* 0x000007FF */
/* SATURATION */
#define CORESMSTQOSGENERATOR_SATURATION_OFFSET             (0x14U)
#define CORESMSTQOSGENERATOR_SATURATION_SATURATION_SHIFT   (0U)
#define CORESMSTQOSGENERATOR_SATURATION_SATURATION_MASK    (0x3FFU << CORESMSTQOSGENERATOR_SATURATION_SATURATION_SHIFT) /* 0x000003FF */
/* EXTCONTROL */
#define CORESMSTQOSGENERATOR_EXTCONTROL_OFFSET             (0x18U)
#define CORESMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT  (0U)
#define CORESMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK   (0x1U << CORESMSTQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)  /* 0x00000001 */
#define CORESMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT     (1U)
#define CORESMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK      (0x1U << CORESMSTQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)     /* 0x00000002 */
#define CORESMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT     (2U)
#define CORESMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK      (0x1U << CORESMSTQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)     /* 0x00000004 */
#define CORESMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT   (3U)
#define CORESMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK    (0x1U << CORESMSTQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)   /* 0x00000008 */
/***********************************CRYPTOQOSGENERATOR***********************************/
/* ID_COREID */
#define CRYPTOQOSGENERATOR_ID_COREID_OFFSET                (0x0U)
#define CRYPTOQOSGENERATOR_ID_COREID                       (0xB138D104U)
#define CRYPTOQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT      (0U)
#define CRYPTOQOSGENERATOR_ID_COREID_CORETYPEID_MASK       (0xFFU << CRYPTOQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)     /* 0x000000FF */
#define CRYPTOQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT    (8U)
#define CRYPTOQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK     (0xFFFFFFU << CRYPTOQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define CRYPTOQOSGENERATOR_ID_REVISIONID_OFFSET            (0x4U)
#define CRYPTOQOSGENERATOR_ID_REVISIONID                   (0x52E5C00U)
#define CRYPTOQOSGENERATOR_ID_REVISIONID_USERID_SHIFT      (0U)
#define CRYPTOQOSGENERATOR_ID_REVISIONID_USERID_MASK       (0xFFU << CRYPTOQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)     /* 0x000000FF */
#define CRYPTOQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT     (8U)
#define CRYPTOQOSGENERATOR_ID_REVISIONID_BUILDID_MASK      (0xFFFFFFU << CRYPTOQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define CRYPTOQOSGENERATOR_PRIORITY_OFFSET                 (0x8U)
#define CRYPTOQOSGENERATOR_PRIORITY_P0_SHIFT               (0U)
#define CRYPTOQOSGENERATOR_PRIORITY_P0_MASK                (0x7U << CRYPTOQOSGENERATOR_PRIORITY_P0_SHIFT)               /* 0x00000007 */
#define CRYPTOQOSGENERATOR_PRIORITY_P1_SHIFT               (8U)
#define CRYPTOQOSGENERATOR_PRIORITY_P1_MASK                (0x7U << CRYPTOQOSGENERATOR_PRIORITY_P1_SHIFT)               /* 0x00000700 */
/* MODE */
#define CRYPTOQOSGENERATOR_MODE_OFFSET                     (0xCU)
#define CRYPTOQOSGENERATOR_MODE_MODE_SHIFT                 (0U)
#define CRYPTOQOSGENERATOR_MODE_MODE_MASK                  (0x3U << CRYPTOQOSGENERATOR_MODE_MODE_SHIFT)                 /* 0x00000003 */
/* BANDWIDTH */
#define CRYPTOQOSGENERATOR_BANDWIDTH_OFFSET                (0x10U)
#define CRYPTOQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT       (0U)
#define CRYPTOQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK        (0xFFFU << CRYPTOQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)     /* 0x00000FFF */
/* SATURATION */
#define CRYPTOQOSGENERATOR_SATURATION_OFFSET               (0x14U)
#define CRYPTOQOSGENERATOR_SATURATION_SATURATION_SHIFT     (0U)
#define CRYPTOQOSGENERATOR_SATURATION_SATURATION_MASK      (0x3FFU << CRYPTOQOSGENERATOR_SATURATION_SATURATION_SHIFT)   /* 0x000003FF */
/* EXTCONTROL */
#define CRYPTOQOSGENERATOR_EXTCONTROL_OFFSET               (0x18U)
#define CRYPTOQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT    (0U)
#define CRYPTOQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK     (0x1U << CRYPTOQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)    /* 0x00000001 */
#define CRYPTOQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT       (1U)
#define CRYPTOQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK        (0x1U << CRYPTOQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)       /* 0x00000002 */
#define CRYPTOQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT       (2U)
#define CRYPTOQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK        (0x1U << CRYPTOQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)       /* 0x00000004 */
#define CRYPTOQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT     (3U)
#define CRYPTOQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK      (0x1U << CRYPTOQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)     /* 0x00000008 */
/**********************************DFT2APBQOSGENERATOR***********************************/
/* ID_COREID */
#define DFT2APBQOSGENERATOR_ID_COREID_OFFSET               (0x0U)
#define DFT2APBQOSGENERATOR_ID_COREID                      (0x88CD3104U)
#define DFT2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT     (0U)
#define DFT2APBQOSGENERATOR_ID_COREID_CORETYPEID_MASK      (0xFFU << DFT2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)    /* 0x000000FF */
#define DFT2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT   (8U)
#define DFT2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK    (0xFFFFFFU << DFT2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define DFT2APBQOSGENERATOR_ID_REVISIONID_OFFSET           (0x4U)
#define DFT2APBQOSGENERATOR_ID_REVISIONID                  (0x52E5C00U)
#define DFT2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT     (0U)
#define DFT2APBQOSGENERATOR_ID_REVISIONID_USERID_MASK      (0xFFU << DFT2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)    /* 0x000000FF */
#define DFT2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT    (8U)
#define DFT2APBQOSGENERATOR_ID_REVISIONID_BUILDID_MASK     (0xFFFFFFU << DFT2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define DFT2APBQOSGENERATOR_PRIORITY_OFFSET                (0x8U)
#define DFT2APBQOSGENERATOR_PRIORITY_P0_SHIFT              (0U)
#define DFT2APBQOSGENERATOR_PRIORITY_P0_MASK               (0x7U << DFT2APBQOSGENERATOR_PRIORITY_P0_SHIFT)              /* 0x00000007 */
#define DFT2APBQOSGENERATOR_PRIORITY_P1_SHIFT              (8U)
#define DFT2APBQOSGENERATOR_PRIORITY_P1_MASK               (0x7U << DFT2APBQOSGENERATOR_PRIORITY_P1_SHIFT)              /* 0x00000700 */
/* MODE */
#define DFT2APBQOSGENERATOR_MODE_OFFSET                    (0xCU)
#define DFT2APBQOSGENERATOR_MODE_MODE_SHIFT                (0U)
#define DFT2APBQOSGENERATOR_MODE_MODE_MASK                 (0x3U << DFT2APBQOSGENERATOR_MODE_MODE_SHIFT)                /* 0x00000003 */
/* BANDWIDTH */
#define DFT2APBQOSGENERATOR_BANDWIDTH_OFFSET               (0x10U)
#define DFT2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT      (0U)
#define DFT2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK       (0x7FFU << DFT2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)    /* 0x000007FF */
/* SATURATION */
#define DFT2APBQOSGENERATOR_SATURATION_OFFSET              (0x14U)
#define DFT2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT    (0U)
#define DFT2APBQOSGENERATOR_SATURATION_SATURATION_MASK     (0x3FFU << DFT2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT)  /* 0x000003FF */
/* EXTCONTROL */
#define DFT2APBQOSGENERATOR_EXTCONTROL_OFFSET              (0x18U)
#define DFT2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT   (0U)
#define DFT2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK    (0x1U << DFT2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)   /* 0x00000001 */
#define DFT2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT      (1U)
#define DFT2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK       (0x1U << DFT2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)      /* 0x00000002 */
#define DFT2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT      (2U)
#define DFT2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK       (0x1U << DFT2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)      /* 0x00000004 */
#define DFT2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT    (3U)
#define DFT2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK     (0x1U << DFT2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)    /* 0x00000008 */
/**********************************FLEXBUSQOSGENERATOR***********************************/
/* ID_COREID */
#define FLEXBUSQOSGENERATOR_ID_COREID_OFFSET               (0x0U)
#define FLEXBUSQOSGENERATOR_ID_COREID                      (0xA8B2104U)
#define FLEXBUSQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT     (0U)
#define FLEXBUSQOSGENERATOR_ID_COREID_CORETYPEID_MASK      (0xFFU << FLEXBUSQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)    /* 0x000000FF */
#define FLEXBUSQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT   (8U)
#define FLEXBUSQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK    (0xFFFFFFU << FLEXBUSQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define FLEXBUSQOSGENERATOR_ID_REVISIONID_OFFSET           (0x4U)
#define FLEXBUSQOSGENERATOR_ID_REVISIONID                  (0x52E5C00U)
#define FLEXBUSQOSGENERATOR_ID_REVISIONID_USERID_SHIFT     (0U)
#define FLEXBUSQOSGENERATOR_ID_REVISIONID_USERID_MASK      (0xFFU << FLEXBUSQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)    /* 0x000000FF */
#define FLEXBUSQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT    (8U)
#define FLEXBUSQOSGENERATOR_ID_REVISIONID_BUILDID_MASK     (0xFFFFFFU << FLEXBUSQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define FLEXBUSQOSGENERATOR_PRIORITY_OFFSET                (0x8U)
#define FLEXBUSQOSGENERATOR_PRIORITY_P0_SHIFT              (0U)
#define FLEXBUSQOSGENERATOR_PRIORITY_P0_MASK               (0x7U << FLEXBUSQOSGENERATOR_PRIORITY_P0_SHIFT)              /* 0x00000007 */
#define FLEXBUSQOSGENERATOR_PRIORITY_P1_SHIFT              (8U)
#define FLEXBUSQOSGENERATOR_PRIORITY_P1_MASK               (0x7U << FLEXBUSQOSGENERATOR_PRIORITY_P1_SHIFT)              /* 0x00000700 */
/* MODE */
#define FLEXBUSQOSGENERATOR_MODE_OFFSET                    (0xCU)
#define FLEXBUSQOSGENERATOR_MODE_MODE_SHIFT                (0U)
#define FLEXBUSQOSGENERATOR_MODE_MODE_MASK                 (0x3U << FLEXBUSQOSGENERATOR_MODE_MODE_SHIFT)                /* 0x00000003 */
/* BANDWIDTH */
#define FLEXBUSQOSGENERATOR_BANDWIDTH_OFFSET               (0x10U)
#define FLEXBUSQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT      (0U)
#define FLEXBUSQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK       (0x7FFU << FLEXBUSQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)    /* 0x000007FF */
/* SATURATION */
#define FLEXBUSQOSGENERATOR_SATURATION_OFFSET              (0x14U)
#define FLEXBUSQOSGENERATOR_SATURATION_SATURATION_SHIFT    (0U)
#define FLEXBUSQOSGENERATOR_SATURATION_SATURATION_MASK     (0x3FFU << FLEXBUSQOSGENERATOR_SATURATION_SATURATION_SHIFT)  /* 0x000003FF */
/* EXTCONTROL */
#define FLEXBUSQOSGENERATOR_EXTCONTROL_OFFSET              (0x18U)
#define FLEXBUSQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT   (0U)
#define FLEXBUSQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK    (0x1U << FLEXBUSQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)   /* 0x00000001 */
#define FLEXBUSQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT      (1U)
#define FLEXBUSQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK       (0x1U << FLEXBUSQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)      /* 0x00000002 */
#define FLEXBUSQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT      (2U)
#define FLEXBUSQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK       (0x1U << FLEXBUSQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)      /* 0x00000004 */
#define FLEXBUSQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT    (3U)
#define FLEXBUSQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK     (0x1U << FLEXBUSQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)    /* 0x00000008 */
/**********************************I2C2APBQOSGENERATOR***********************************/
/* ID_COREID */
#define I2C2APBQOSGENERATOR_ID_COREID_OFFSET               (0x0U)
#define I2C2APBQOSGENERATOR_ID_COREID                      (0x61D4904U)
#define I2C2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT     (0U)
#define I2C2APBQOSGENERATOR_ID_COREID_CORETYPEID_MASK      (0xFFU << I2C2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)    /* 0x000000FF */
#define I2C2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT   (8U)
#define I2C2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK    (0xFFFFFFU << I2C2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define I2C2APBQOSGENERATOR_ID_REVISIONID_OFFSET           (0x4U)
#define I2C2APBQOSGENERATOR_ID_REVISIONID                  (0x52E5C00U)
#define I2C2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT     (0U)
#define I2C2APBQOSGENERATOR_ID_REVISIONID_USERID_MASK      (0xFFU << I2C2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)    /* 0x000000FF */
#define I2C2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT    (8U)
#define I2C2APBQOSGENERATOR_ID_REVISIONID_BUILDID_MASK     (0xFFFFFFU << I2C2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define I2C2APBQOSGENERATOR_PRIORITY_OFFSET                (0x8U)
#define I2C2APBQOSGENERATOR_PRIORITY_P0_SHIFT              (0U)
#define I2C2APBQOSGENERATOR_PRIORITY_P0_MASK               (0x7U << I2C2APBQOSGENERATOR_PRIORITY_P0_SHIFT)              /* 0x00000007 */
#define I2C2APBQOSGENERATOR_PRIORITY_P1_SHIFT              (8U)
#define I2C2APBQOSGENERATOR_PRIORITY_P1_MASK               (0x7U << I2C2APBQOSGENERATOR_PRIORITY_P1_SHIFT)              /* 0x00000700 */
/* MODE */
#define I2C2APBQOSGENERATOR_MODE_OFFSET                    (0xCU)
#define I2C2APBQOSGENERATOR_MODE_MODE_SHIFT                (0U)
#define I2C2APBQOSGENERATOR_MODE_MODE_MASK                 (0x3U << I2C2APBQOSGENERATOR_MODE_MODE_SHIFT)                /* 0x00000003 */
/* BANDWIDTH */
#define I2C2APBQOSGENERATOR_BANDWIDTH_OFFSET               (0x10U)
#define I2C2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT      (0U)
#define I2C2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK       (0x7FFU << I2C2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)    /* 0x000007FF */
/* SATURATION */
#define I2C2APBQOSGENERATOR_SATURATION_OFFSET              (0x14U)
#define I2C2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT    (0U)
#define I2C2APBQOSGENERATOR_SATURATION_SATURATION_MASK     (0x3FFU << I2C2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT)  /* 0x000003FF */
/* EXTCONTROL */
#define I2C2APBQOSGENERATOR_EXTCONTROL_OFFSET              (0x18U)
#define I2C2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT   (0U)
#define I2C2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK    (0x1U << I2C2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)   /* 0x00000001 */
#define I2C2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT      (1U)
#define I2C2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK       (0x1U << I2C2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)      /* 0x00000002 */
#define I2C2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT      (2U)
#define I2C2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK       (0x1U << I2C2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)      /* 0x00000004 */
#define I2C2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT    (3U)
#define I2C2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK     (0x1U << I2C2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)    /* 0x00000008 */
/**********************************SPI2APBQOSGENERATOR***********************************/
/* ID_COREID */
#define SPI2APBQOSGENERATOR_ID_COREID_OFFSET               (0x0U)
#define SPI2APBQOSGENERATOR_ID_COREID                      (0xD87F1804U)
#define SPI2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT     (0U)
#define SPI2APBQOSGENERATOR_ID_COREID_CORETYPEID_MASK      (0xFFU << SPI2APBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)    /* 0x000000FF */
#define SPI2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT   (8U)
#define SPI2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK    (0xFFFFFFU << SPI2APBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define SPI2APBQOSGENERATOR_ID_REVISIONID_OFFSET           (0x4U)
#define SPI2APBQOSGENERATOR_ID_REVISIONID                  (0x52E5C00U)
#define SPI2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT     (0U)
#define SPI2APBQOSGENERATOR_ID_REVISIONID_USERID_MASK      (0xFFU << SPI2APBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)    /* 0x000000FF */
#define SPI2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT    (8U)
#define SPI2APBQOSGENERATOR_ID_REVISIONID_BUILDID_MASK     (0xFFFFFFU << SPI2APBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define SPI2APBQOSGENERATOR_PRIORITY_OFFSET                (0x8U)
#define SPI2APBQOSGENERATOR_PRIORITY_P0_SHIFT              (0U)
#define SPI2APBQOSGENERATOR_PRIORITY_P0_MASK               (0x7U << SPI2APBQOSGENERATOR_PRIORITY_P0_SHIFT)              /* 0x00000007 */
#define SPI2APBQOSGENERATOR_PRIORITY_P1_SHIFT              (8U)
#define SPI2APBQOSGENERATOR_PRIORITY_P1_MASK               (0x7U << SPI2APBQOSGENERATOR_PRIORITY_P1_SHIFT)              /* 0x00000700 */
/* MODE */
#define SPI2APBQOSGENERATOR_MODE_OFFSET                    (0xCU)
#define SPI2APBQOSGENERATOR_MODE_MODE_SHIFT                (0U)
#define SPI2APBQOSGENERATOR_MODE_MODE_MASK                 (0x3U << SPI2APBQOSGENERATOR_MODE_MODE_SHIFT)                /* 0x00000003 */
/* BANDWIDTH */
#define SPI2APBQOSGENERATOR_BANDWIDTH_OFFSET               (0x10U)
#define SPI2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT      (0U)
#define SPI2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK       (0x7FFU << SPI2APBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)    /* 0x000007FF */
/* SATURATION */
#define SPI2APBQOSGENERATOR_SATURATION_OFFSET              (0x14U)
#define SPI2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT    (0U)
#define SPI2APBQOSGENERATOR_SATURATION_SATURATION_MASK     (0x3FFU << SPI2APBQOSGENERATOR_SATURATION_SATURATION_SHIFT)  /* 0x000003FF */
/* EXTCONTROL */
#define SPI2APBQOSGENERATOR_EXTCONTROL_OFFSET              (0x18U)
#define SPI2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT   (0U)
#define SPI2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK    (0x1U << SPI2APBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)   /* 0x00000001 */
#define SPI2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT      (1U)
#define SPI2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK       (0x1U << SPI2APBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)      /* 0x00000002 */
#define SPI2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT      (2U)
#define SPI2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK       (0x1U << SPI2APBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)      /* 0x00000004 */
#define SPI2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT    (3U)
#define SPI2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK     (0x1U << SPI2APBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)    /* 0x00000008 */
/************************************USBQOSGENERATOR*************************************/
/* ID_COREID */
#define USBQOSGENERATOR_ID_COREID_OFFSET                   (0x0U)
#define USBQOSGENERATOR_ID_COREID                          (0xEFA02004U)
#define USBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT         (0U)
#define USBQOSGENERATOR_ID_COREID_CORETYPEID_MASK          (0xFFU << USBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)        /* 0x000000FF */
#define USBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT       (8U)
#define USBQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK        (0xFFFFFFU << USBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT)  /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define USBQOSGENERATOR_ID_REVISIONID_OFFSET               (0x4U)
#define USBQOSGENERATOR_ID_REVISIONID                      (0x52E5C00U)
#define USBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT         (0U)
#define USBQOSGENERATOR_ID_REVISIONID_USERID_MASK          (0xFFU << USBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)        /* 0x000000FF */
#define USBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT        (8U)
#define USBQOSGENERATOR_ID_REVISIONID_BUILDID_MASK         (0xFFFFFFU << USBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)   /* 0xFFFFFF00 */
/* PRIORITY */
#define USBQOSGENERATOR_PRIORITY_OFFSET                    (0x8U)
#define USBQOSGENERATOR_PRIORITY_P0_SHIFT                  (0U)
#define USBQOSGENERATOR_PRIORITY_P0_MASK                   (0x7U << USBQOSGENERATOR_PRIORITY_P0_SHIFT)                  /* 0x00000007 */
#define USBQOSGENERATOR_PRIORITY_P1_SHIFT                  (8U)
#define USBQOSGENERATOR_PRIORITY_P1_MASK                   (0x7U << USBQOSGENERATOR_PRIORITY_P1_SHIFT)                  /* 0x00000700 */
/* MODE */
#define USBQOSGENERATOR_MODE_OFFSET                        (0xCU)
#define USBQOSGENERATOR_MODE_MODE_SHIFT                    (0U)
#define USBQOSGENERATOR_MODE_MODE_MASK                     (0x3U << USBQOSGENERATOR_MODE_MODE_SHIFT)                    /* 0x00000003 */
/* BANDWIDTH */
#define USBQOSGENERATOR_BANDWIDTH_OFFSET                   (0x10U)
#define USBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT          (0U)
#define USBQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK           (0x7FFU << USBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)        /* 0x000007FF */
/* SATURATION */
#define USBQOSGENERATOR_SATURATION_OFFSET                  (0x14U)
#define USBQOSGENERATOR_SATURATION_SATURATION_SHIFT        (0U)
#define USBQOSGENERATOR_SATURATION_SATURATION_MASK         (0x3FFU << USBQOSGENERATOR_SATURATION_SATURATION_SHIFT)      /* 0x000003FF */
/* EXTCONTROL */
#define USBQOSGENERATOR_EXTCONTROL_OFFSET                  (0x18U)
#define USBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT       (0U)
#define USBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK        (0x1U << USBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)       /* 0x00000001 */
#define USBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT          (1U)
#define USBQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK           (0x1U << USBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)          /* 0x00000002 */
#define USBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT          (2U)
#define USBQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK           (0x1U << USBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)          /* 0x00000004 */
#define USBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT        (3U)
#define USBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK         (0x1U << USBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)        /* 0x00000008 */
/************************************VOPQOSGENERATOR*************************************/
/* ID_COREID */
#define VOPQOSGENERATOR_ID_COREID_OFFSET                   (0x0U)
#define VOPQOSGENERATOR_ID_COREID                          (0x5CFBCA04U)
#define VOPQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT         (0U)
#define VOPQOSGENERATOR_ID_COREID_CORETYPEID_MASK          (0xFFU << VOPQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)        /* 0x000000FF */
#define VOPQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT       (8U)
#define VOPQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK        (0xFFFFFFU << VOPQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT)  /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define VOPQOSGENERATOR_ID_REVISIONID_OFFSET               (0x4U)
#define VOPQOSGENERATOR_ID_REVISIONID                      (0x52E5C00U)
#define VOPQOSGENERATOR_ID_REVISIONID_USERID_SHIFT         (0U)
#define VOPQOSGENERATOR_ID_REVISIONID_USERID_MASK          (0xFFU << VOPQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)        /* 0x000000FF */
#define VOPQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT        (8U)
#define VOPQOSGENERATOR_ID_REVISIONID_BUILDID_MASK         (0xFFFFFFU << VOPQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)   /* 0xFFFFFF00 */
/* PRIORITY */
#define VOPQOSGENERATOR_PRIORITY_OFFSET                    (0x8U)
#define VOPQOSGENERATOR_PRIORITY_P0_SHIFT                  (0U)
#define VOPQOSGENERATOR_PRIORITY_P0_MASK                   (0x7U << VOPQOSGENERATOR_PRIORITY_P0_SHIFT)                  /* 0x00000007 */
#define VOPQOSGENERATOR_PRIORITY_P1_SHIFT                  (8U)
#define VOPQOSGENERATOR_PRIORITY_P1_MASK                   (0x7U << VOPQOSGENERATOR_PRIORITY_P1_SHIFT)                  /* 0x00000700 */
/* MODE */
#define VOPQOSGENERATOR_MODE_OFFSET                        (0xCU)
#define VOPQOSGENERATOR_MODE_MODE_SHIFT                    (0U)
#define VOPQOSGENERATOR_MODE_MODE_MASK                     (0x3U << VOPQOSGENERATOR_MODE_MODE_SHIFT)                    /* 0x00000003 */
/* BANDWIDTH */
#define VOPQOSGENERATOR_BANDWIDTH_OFFSET                   (0x10U)
#define VOPQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT          (0U)
#define VOPQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK           (0xFFFU << VOPQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)        /* 0x00000FFF */
/* SATURATION */
#define VOPQOSGENERATOR_SATURATION_OFFSET                  (0x14U)
#define VOPQOSGENERATOR_SATURATION_SATURATION_SHIFT        (0U)
#define VOPQOSGENERATOR_SATURATION_SATURATION_MASK         (0x3FFU << VOPQOSGENERATOR_SATURATION_SATURATION_SHIFT)      /* 0x000003FF */
/* EXTCONTROL */
#define VOPQOSGENERATOR_EXTCONTROL_OFFSET                  (0x18U)
#define VOPQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT       (0U)
#define VOPQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK        (0x1U << VOPQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)       /* 0x00000001 */
#define VOPQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT          (1U)
#define VOPQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK           (0x1U << VOPQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)          /* 0x00000002 */
#define VOPQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT          (2U)
#define VOPQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK           (0x1U << VOPQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)          /* 0x00000004 */
#define VOPQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT        (3U)
#define VOPQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK         (0x1U << VOPQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)        /* 0x00000008 */
/*********************************DMACPERIAQOSGENERATOR**********************************/
/* ID_COREID */
#define DMACPERIAQOSGENERATOR_ID_COREID_OFFSET             (0x0U)
#define DMACPERIAQOSGENERATOR_ID_COREID                    (0x3A575304U)
#define DMACPERIAQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT   (0U)
#define DMACPERIAQOSGENERATOR_ID_COREID_CORETYPEID_MASK    (0xFFU << DMACPERIAQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)  /* 0x000000FF */
#define DMACPERIAQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT (8U)
#define DMACPERIAQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK  (0xFFFFFFU << DMACPERIAQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define DMACPERIAQOSGENERATOR_ID_REVISIONID_OFFSET         (0x4U)
#define DMACPERIAQOSGENERATOR_ID_REVISIONID                (0x52E5C00U)
#define DMACPERIAQOSGENERATOR_ID_REVISIONID_USERID_SHIFT   (0U)
#define DMACPERIAQOSGENERATOR_ID_REVISIONID_USERID_MASK    (0xFFU << DMACPERIAQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)  /* 0x000000FF */
#define DMACPERIAQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT  (8U)
#define DMACPERIAQOSGENERATOR_ID_REVISIONID_BUILDID_MASK   (0xFFFFFFU << DMACPERIAQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define DMACPERIAQOSGENERATOR_PRIORITY_OFFSET              (0x8U)
#define DMACPERIAQOSGENERATOR_PRIORITY_P0_SHIFT            (0U)
#define DMACPERIAQOSGENERATOR_PRIORITY_P0_MASK             (0x7U << DMACPERIAQOSGENERATOR_PRIORITY_P0_SHIFT)            /* 0x00000007 */
#define DMACPERIAQOSGENERATOR_PRIORITY_P1_SHIFT            (8U)
#define DMACPERIAQOSGENERATOR_PRIORITY_P1_MASK             (0x7U << DMACPERIAQOSGENERATOR_PRIORITY_P1_SHIFT)            /* 0x00000700 */
/* MODE */
#define DMACPERIAQOSGENERATOR_MODE_OFFSET                  (0xCU)
#define DMACPERIAQOSGENERATOR_MODE_MODE_SHIFT              (0U)
#define DMACPERIAQOSGENERATOR_MODE_MODE_MASK               (0x3U << DMACPERIAQOSGENERATOR_MODE_MODE_SHIFT)              /* 0x00000003 */
/* BANDWIDTH */
#define DMACPERIAQOSGENERATOR_BANDWIDTH_OFFSET             (0x10U)
#define DMACPERIAQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT    (0U)
#define DMACPERIAQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK     (0xFFFU << DMACPERIAQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)  /* 0x00000FFF */
/* SATURATION */
#define DMACPERIAQOSGENERATOR_SATURATION_OFFSET            (0x14U)
#define DMACPERIAQOSGENERATOR_SATURATION_SATURATION_SHIFT  (0U)
#define DMACPERIAQOSGENERATOR_SATURATION_SATURATION_MASK   (0x3FFU << DMACPERIAQOSGENERATOR_SATURATION_SATURATION_SHIFT) /* 0x000003FF */
/* EXTCONTROL */
#define DMACPERIAQOSGENERATOR_EXTCONTROL_OFFSET            (0x18U)
#define DMACPERIAQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT (0U)
#define DMACPERIAQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK  (0x1U << DMACPERIAQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT) /* 0x00000001 */
#define DMACPERIAQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT    (1U)
#define DMACPERIAQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK     (0x1U << DMACPERIAQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)    /* 0x00000002 */
#define DMACPERIAQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT    (2U)
#define DMACPERIAQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK     (0x1U << DMACPERIAQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)    /* 0x00000004 */
#define DMACPERIAQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT  (3U)
#define DMACPERIAQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK   (0x1U << DMACPERIAQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)  /* 0x00000008 */
/***********************************SDMMCQOSGENERATOR************************************/
/* ID_COREID */
#define SDMMCQOSGENERATOR_ID_COREID_OFFSET                 (0x0U)
#define SDMMCQOSGENERATOR_ID_COREID                        (0xAA31C704U)
#define SDMMCQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT       (0U)
#define SDMMCQOSGENERATOR_ID_COREID_CORETYPEID_MASK        (0xFFU << SDMMCQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)      /* 0x000000FF */
#define SDMMCQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT     (8U)
#define SDMMCQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK      (0xFFFFFFU << SDMMCQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define SDMMCQOSGENERATOR_ID_REVISIONID_OFFSET             (0x4U)
#define SDMMCQOSGENERATOR_ID_REVISIONID                    (0x52E5C00U)
#define SDMMCQOSGENERATOR_ID_REVISIONID_USERID_SHIFT       (0U)
#define SDMMCQOSGENERATOR_ID_REVISIONID_USERID_MASK        (0xFFU << SDMMCQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)      /* 0x000000FF */
#define SDMMCQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT      (8U)
#define SDMMCQOSGENERATOR_ID_REVISIONID_BUILDID_MASK       (0xFFFFFFU << SDMMCQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define SDMMCQOSGENERATOR_PRIORITY_OFFSET                  (0x8U)
#define SDMMCQOSGENERATOR_PRIORITY_P0_SHIFT                (0U)
#define SDMMCQOSGENERATOR_PRIORITY_P0_MASK                 (0x7U << SDMMCQOSGENERATOR_PRIORITY_P0_SHIFT)                /* 0x00000007 */
#define SDMMCQOSGENERATOR_PRIORITY_P1_SHIFT                (8U)
#define SDMMCQOSGENERATOR_PRIORITY_P1_MASK                 (0x7U << SDMMCQOSGENERATOR_PRIORITY_P1_SHIFT)                /* 0x00000700 */
/* MODE */
#define SDMMCQOSGENERATOR_MODE_OFFSET                      (0xCU)
#define SDMMCQOSGENERATOR_MODE_MODE_SHIFT                  (0U)
#define SDMMCQOSGENERATOR_MODE_MODE_MASK                   (0x3U << SDMMCQOSGENERATOR_MODE_MODE_SHIFT)                  /* 0x00000003 */
/* BANDWIDTH */
#define SDMMCQOSGENERATOR_BANDWIDTH_OFFSET                 (0x10U)
#define SDMMCQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT        (0U)
#define SDMMCQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK         (0x7FFU << SDMMCQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)      /* 0x000007FF */
/* SATURATION */
#define SDMMCQOSGENERATOR_SATURATION_OFFSET                (0x14U)
#define SDMMCQOSGENERATOR_SATURATION_SATURATION_SHIFT      (0U)
#define SDMMCQOSGENERATOR_SATURATION_SATURATION_MASK       (0x3FFU << SDMMCQOSGENERATOR_SATURATION_SATURATION_SHIFT)    /* 0x000003FF */
/* EXTCONTROL */
#define SDMMCQOSGENERATOR_EXTCONTROL_OFFSET                (0x18U)
#define SDMMCQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT     (0U)
#define SDMMCQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK      (0x1U << SDMMCQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)     /* 0x00000001 */
#define SDMMCQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT        (1U)
#define SDMMCQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK         (0x1U << SDMMCQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)        /* 0x00000002 */
#define SDMMCQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT        (2U)
#define SDMMCQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK         (0x1U << SDMMCQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)        /* 0x00000004 */
#define SDMMCQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT      (3U)
#define SDMMCQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK       (0x1U << SDMMCQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)      /* 0x00000008 */
/*********************************DMACPERIBQOSGENERATOR**********************************/
/* ID_COREID */
#define DMACPERIBQOSGENERATOR_ID_COREID_OFFSET             (0x0U)
#define DMACPERIBQOSGENERATOR_ID_COREID                    (0xEFA3FC04U)
#define DMACPERIBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT   (0U)
#define DMACPERIBQOSGENERATOR_ID_COREID_CORETYPEID_MASK    (0xFFU << DMACPERIBQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)  /* 0x000000FF */
#define DMACPERIBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT (8U)
#define DMACPERIBQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK  (0xFFFFFFU << DMACPERIBQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define DMACPERIBQOSGENERATOR_ID_REVISIONID_OFFSET         (0x4U)
#define DMACPERIBQOSGENERATOR_ID_REVISIONID                (0x52E5C00U)
#define DMACPERIBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT   (0U)
#define DMACPERIBQOSGENERATOR_ID_REVISIONID_USERID_MASK    (0xFFU << DMACPERIBQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)  /* 0x000000FF */
#define DMACPERIBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT  (8U)
#define DMACPERIBQOSGENERATOR_ID_REVISIONID_BUILDID_MASK   (0xFFFFFFU << DMACPERIBQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT) /* 0xFFFFFF00 */
/* PRIORITY */
#define DMACPERIBQOSGENERATOR_PRIORITY_OFFSET              (0x8U)
#define DMACPERIBQOSGENERATOR_PRIORITY_P0_SHIFT            (0U)
#define DMACPERIBQOSGENERATOR_PRIORITY_P0_MASK             (0x7U << DMACPERIBQOSGENERATOR_PRIORITY_P0_SHIFT)            /* 0x00000007 */
#define DMACPERIBQOSGENERATOR_PRIORITY_P1_SHIFT            (8U)
#define DMACPERIBQOSGENERATOR_PRIORITY_P1_MASK             (0x7U << DMACPERIBQOSGENERATOR_PRIORITY_P1_SHIFT)            /* 0x00000700 */
/* MODE */
#define DMACPERIBQOSGENERATOR_MODE_OFFSET                  (0xCU)
#define DMACPERIBQOSGENERATOR_MODE_MODE_SHIFT              (0U)
#define DMACPERIBQOSGENERATOR_MODE_MODE_MASK               (0x3U << DMACPERIBQOSGENERATOR_MODE_MODE_SHIFT)              /* 0x00000003 */
/* BANDWIDTH */
#define DMACPERIBQOSGENERATOR_BANDWIDTH_OFFSET             (0x10U)
#define DMACPERIBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT    (0U)
#define DMACPERIBQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK     (0xFFFU << DMACPERIBQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)  /* 0x00000FFF */
/* SATURATION */
#define DMACPERIBQOSGENERATOR_SATURATION_OFFSET            (0x14U)
#define DMACPERIBQOSGENERATOR_SATURATION_SATURATION_SHIFT  (0U)
#define DMACPERIBQOSGENERATOR_SATURATION_SATURATION_MASK   (0x3FFU << DMACPERIBQOSGENERATOR_SATURATION_SATURATION_SHIFT) /* 0x000003FF */
/* EXTCONTROL */
#define DMACPERIBQOSGENERATOR_EXTCONTROL_OFFSET            (0x18U)
#define DMACPERIBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT (0U)
#define DMACPERIBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK  (0x1U << DMACPERIBQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT) /* 0x00000001 */
#define DMACPERIBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT    (1U)
#define DMACPERIBQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK     (0x1U << DMACPERIBQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)    /* 0x00000002 */
#define DMACPERIBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT    (2U)
#define DMACPERIBQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK     (0x1U << DMACPERIBQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)    /* 0x00000004 */
#define DMACPERIBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT  (3U)
#define DMACPERIBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK   (0x1U << DMACPERIBQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)  /* 0x00000008 */
/************************************FSPIQOSGENERATOR************************************/
/* ID_COREID */
#define FSPIQOSGENERATOR_ID_COREID_OFFSET                  (0x0U)
#define FSPIQOSGENERATOR_ID_COREID                         (0xAA31C704U)
#define FSPIQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT        (0U)
#define FSPIQOSGENERATOR_ID_COREID_CORETYPEID_MASK         (0xFFU << FSPIQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)       /* 0x000000FF */
#define FSPIQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT      (8U)
#define FSPIQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK       (0xFFFFFFU << FSPIQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT) /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define FSPIQOSGENERATOR_ID_REVISIONID_OFFSET              (0x4U)
#define FSPIQOSGENERATOR_ID_REVISIONID                     (0x52E5C00U)
#define FSPIQOSGENERATOR_ID_REVISIONID_USERID_SHIFT        (0U)
#define FSPIQOSGENERATOR_ID_REVISIONID_USERID_MASK         (0xFFU << FSPIQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)       /* 0x000000FF */
#define FSPIQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT       (8U)
#define FSPIQOSGENERATOR_ID_REVISIONID_BUILDID_MASK        (0xFFFFFFU << FSPIQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)  /* 0xFFFFFF00 */
/* PRIORITY */
#define FSPIQOSGENERATOR_PRIORITY_OFFSET                   (0x8U)
#define FSPIQOSGENERATOR_PRIORITY_P0_SHIFT                 (0U)
#define FSPIQOSGENERATOR_PRIORITY_P0_MASK                  (0x7U << FSPIQOSGENERATOR_PRIORITY_P0_SHIFT)                 /* 0x00000007 */
#define FSPIQOSGENERATOR_PRIORITY_P1_SHIFT                 (8U)
#define FSPIQOSGENERATOR_PRIORITY_P1_MASK                  (0x7U << FSPIQOSGENERATOR_PRIORITY_P1_SHIFT)                 /* 0x00000700 */
/* MODE */
#define FSPIQOSGENERATOR_MODE_OFFSET                       (0xCU)
#define FSPIQOSGENERATOR_MODE_MODE_SHIFT                   (0U)
#define FSPIQOSGENERATOR_MODE_MODE_MASK                    (0x3U << FSPIQOSGENERATOR_MODE_MODE_SHIFT)                   /* 0x00000003 */
/* BANDWIDTH */
#define FSPIQOSGENERATOR_BANDWIDTH_OFFSET                  (0x10U)
#define FSPIQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT         (0U)
#define FSPIQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK          (0x7FFU << FSPIQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)       /* 0x000007FF */
/* SATURATION */
#define FSPIQOSGENERATOR_SATURATION_OFFSET                 (0x14U)
#define FSPIQOSGENERATOR_SATURATION_SATURATION_SHIFT       (0U)
#define FSPIQOSGENERATOR_SATURATION_SATURATION_MASK        (0x3FFU << FSPIQOSGENERATOR_SATURATION_SATURATION_SHIFT)     /* 0x000003FF */
/* EXTCONTROL */
#define FSPIQOSGENERATOR_EXTCONTROL_OFFSET                 (0x18U)
#define FSPIQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT      (0U)
#define FSPIQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK       (0x1U << FSPIQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)      /* 0x00000001 */
#define FSPIQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT         (1U)
#define FSPIQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK          (0x1U << FSPIQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)         /* 0x00000002 */
#define FSPIQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT         (2U)
#define FSPIQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK          (0x1U << FSPIQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)         /* 0x00000004 */
#define FSPIQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT       (3U)
#define FSPIQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK        (0x1U << FSPIQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)       /* 0x00000008 */
/************************************MACQOSGENERATOR*************************************/
/* ID_COREID */
#define MACQOSGENERATOR_ID_COREID_OFFSET                   (0x0U)
#define MACQOSGENERATOR_ID_COREID                          (0xA2779D04U)
#define MACQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT         (0U)
#define MACQOSGENERATOR_ID_COREID_CORETYPEID_MASK          (0xFFU << MACQOSGENERATOR_ID_COREID_CORETYPEID_SHIFT)        /* 0x000000FF */
#define MACQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT       (8U)
#define MACQOSGENERATOR_ID_COREID_CORECHECKSUM_MASK        (0xFFFFFFU << MACQOSGENERATOR_ID_COREID_CORECHECKSUM_SHIFT)  /* 0xFFFFFF00 */
/* ID_REVISIONID */
#define MACQOSGENERATOR_ID_REVISIONID_OFFSET               (0x4U)
#define MACQOSGENERATOR_ID_REVISIONID                      (0x52E5C00U)
#define MACQOSGENERATOR_ID_REVISIONID_USERID_SHIFT         (0U)
#define MACQOSGENERATOR_ID_REVISIONID_USERID_MASK          (0xFFU << MACQOSGENERATOR_ID_REVISIONID_USERID_SHIFT)        /* 0x000000FF */
#define MACQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT        (8U)
#define MACQOSGENERATOR_ID_REVISIONID_BUILDID_MASK         (0xFFFFFFU << MACQOSGENERATOR_ID_REVISIONID_BUILDID_SHIFT)   /* 0xFFFFFF00 */
/* PRIORITY */
#define MACQOSGENERATOR_PRIORITY_OFFSET                    (0x8U)
#define MACQOSGENERATOR_PRIORITY_P0_SHIFT                  (0U)
#define MACQOSGENERATOR_PRIORITY_P0_MASK                   (0x7U << MACQOSGENERATOR_PRIORITY_P0_SHIFT)                  /* 0x00000007 */
#define MACQOSGENERATOR_PRIORITY_P1_SHIFT                  (8U)
#define MACQOSGENERATOR_PRIORITY_P1_MASK                   (0x7U << MACQOSGENERATOR_PRIORITY_P1_SHIFT)                  /* 0x00000700 */
/* MODE */
#define MACQOSGENERATOR_MODE_OFFSET                        (0xCU)
#define MACQOSGENERATOR_MODE_MODE_SHIFT                    (0U)
#define MACQOSGENERATOR_MODE_MODE_MASK                     (0x3U << MACQOSGENERATOR_MODE_MODE_SHIFT)                    /* 0x00000003 */
/* BANDWIDTH */
#define MACQOSGENERATOR_BANDWIDTH_OFFSET                   (0x10U)
#define MACQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT          (0U)
#define MACQOSGENERATOR_BANDWIDTH_BANDWIDTH_MASK           (0xFFFU << MACQOSGENERATOR_BANDWIDTH_BANDWIDTH_SHIFT)        /* 0x00000FFF */
/* SATURATION */
#define MACQOSGENERATOR_SATURATION_OFFSET                  (0x14U)
#define MACQOSGENERATOR_SATURATION_SATURATION_SHIFT        (0U)
#define MACQOSGENERATOR_SATURATION_SATURATION_MASK         (0x3FFU << MACQOSGENERATOR_SATURATION_SATURATION_SHIFT)      /* 0x000003FF */
/* EXTCONTROL */
#define MACQOSGENERATOR_EXTCONTROL_OFFSET                  (0x18U)
#define MACQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT       (0U)
#define MACQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_MASK        (0x1U << MACQOSGENERATOR_EXTCONTROL_SOCKETQOSEN_SHIFT)       /* 0x00000001 */
#define MACQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT          (1U)
#define MACQOSGENERATOR_EXTCONTROL_EXTTHREN_MASK           (0x1U << MACQOSGENERATOR_EXTCONTROL_EXTTHREN_SHIFT)          /* 0x00000002 */
#define MACQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT          (2U)
#define MACQOSGENERATOR_EXTCONTROL_INTCLKEN_MASK           (0x1U << MACQOSGENERATOR_EXTCONTROL_INTCLKEN_SHIFT)          /* 0x00000004 */
#define MACQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT        (3U)
#define MACQOSGENERATOR_EXTCONTROL_EXTLIMITEN_MASK         (0x1U << MACQOSGENERATOR_EXTCONTROL_EXTLIMITEN_SHIFT)        /* 0x00000008 */
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __RK2116_ICC_H */
