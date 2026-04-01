/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#ifndef __RK1820_USB_H
#define __RK1820_USB_H
#ifdef __cplusplus
  extern "C" {
#endif
/****************************************************************************************/
/*                                                                                      */
/*                               Module Structure Section                               */
/*                                                                                      */
/****************************************************************************************/
#ifndef __ASSEMBLY__

/* XHCI Register Structure Define */

struct XHCI_HCCR {
    __I uint32_t CR_CAPBASE;
    __I uint32_t CR_HCSPARAMS1;
    __I uint32_t CR_HCSPARAMS2;
    __I uint32_t CR_HCSPARAMS3;
    __I uint32_t CR_HCCPARAMS1;
    __IO uint32_t CR_DBOFF;
    __IO uint32_t CR_RTSOFF;
    __IO uint32_t CR_HCCPARAMS2;
};

struct XHCI_HCOR_PORT_REG {
    __IO uint32_t OR_PORTSC;
    __IO uint32_t OR_PORTPMSC;
    __IO uint32_t OR_PORTLI;
    __IO uint32_t OR_PORTHLPMC;
};

struct XHCI_HCOR {
    __IO uint32_t OR_USBCMD;
    __IO uint32_t OR_USBSTS;
    __IO uint32_t OR_PAGESIZE;
    __IO uint32_t RESERVED_0[2];
    __IO uint32_t OR_DNCTRL;
    __IO uint64_t OR_CRCR;
    __IO uint32_t RESERVED_1[4];
    __IO uint64_t OR_DCBAAP;
    __IO uint32_t OR_CONFIG;
    __IO uint32_t RESERVED_2[241];
    struct XHCI_HCOR_PORT_REG PORTREGS[2];
};

struct XHCI_INTR_REG {
    __IO uint32_t IRQ_PENDING;
    __IO uint32_t IRQ_CONTROL;
    __IO uint32_t ERST_SIZE;
    __IO uint32_t RSVD;
    __IO uint64_t ERST_BASE;
    __IO uint64_t ERST_DEQUEUE;
};

struct XHCI_RUN_REG {
    uint32_t MICROFRAME_INDEX;
    uint32_t RESERVED[7];
    struct XHCI_INTR_REG IR_SET[128];
};

struct XHCI_DOORBELL_ARRAY {
    volatile uint32_t doorbell[256];
};

#endif /* __ASSEMBLY__ */

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __RK1820_USB_H */
