/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#ifdef HAL_XHCI_MODULE_ENABLED
#include "hal_xhci.h"

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup USB_XHCI
 *  @brief USB XHCI HAL module driver
 *  @{
 */

/** @defgroup USB_XHCI_How_To_Use How To Use
 *  @{

 The USB XHCI HAL driver can be used as follows:

 - Declare a struct USB_XHCI_HANDLE handle structure, for example:
    ```
    struct USB_XHCI_HANDLE pXHCI;
    ```

 - Fill parameters of Init structure in XHCI handle

 - Call HAL_XHCI_Init() API to initialize the XHCI Controller.

 - Initialize the XHCI low level resources:
     - Initialize the memory for XHCI Controller;
     - Configure XHCI interrupt;
     - Start XHCI Controller

 @} */

/** @defgroup USB_XHCI_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
/* USB-status codes: */
#define XHCI_USB_ST_STALLED    (0x2)    /* TD is stalled */
#define XHCI_USB_ST_BUF_ERR    (0x4)    /* buffer error */
#define XHCI_USB_ST_BABBLE_DET (0x8)    /* Babble detected */
#define XHCI_USB_ST_NAK_REC    (0x10)    /* NAK Received*/
#define XHCI_USB_ST_CRC_ERR    (0x20)    /* CRC/timeout Error */
#define XHCI_USB_ST_BIT_ERR    (0x40)    /* Bitstuff error */
#define XHCI_USB_ST_NOT_PROC   (0x80000000L)    /* Not yet processed */

#define min_t(type, x, y) ({ \
    type __min1 = (x);       \
    type __min2 = (y);       \
    __min1 < __min2 ? __min1: __min2; })

#define max_t(type, x, y) ({ \
    type __max1 = (x);       \
    type __max2 = (y);       \
    __max1 > __max2 ? __max1: __max2; })

#define clamp_t(type, val, lo, hi) min_t(type, max_t(type, val, lo), hi)
#define clamp_val(val, lo, hi)     clamp_t(typeof(val), val, lo, hi)
#define DIV_ROUND_UP(n, d)         (((n) + (d) - 1) / (d))

#ifndef min
#define min(a, b) (((a) < (b)) ? (a) : (b))
#endif

#define EPERM    1      /* Operation not permitted */
#define ENOENT   2      /* No such file or directory */
#define ESRCH    3      /* No such process */
#define EINTR    4      /* Interrupted system call */
#define EIO      5      /* I/O error */
#define ENXIO    6      /* No such device or address */
#define E2BIG    7      /* Argument list too long */
#define ENOEXEC  8      /* Exec format error */
#define EBADF    9      /* Bad file number */
#define ECHILD   10     /* No child processes */
#define EAGAIN   11     /* Try again */
#define ENOMEM   12     /* Out of memory */
#define EACCES   13     /* Permission denied */
#define EFAULT   14     /* Bad address */
#define ENOTBLK  15     /* Block device required */
#define EBUSY    16     /* Device or resource busy */
#define EEXIST   17     /* File exists */
#define EXDEV    18     /* Cross-device link */
#define ENODEV   19     /* No such device */
#define ENOTDIR  20     /* Not a directory */
#define EISDIR   21     /* Is a directory */
#define EINVAL   22     /* Invalid argument */
#define ENFILE   23     /* File table overflow */
#define EMFILE   24     /* Too many open files */
#define ENOTTY   25     /* Not a typewriter */
#define ETXTBSY  26     /* Text file busy */
#define EFBIG    27     /* File too large */
#define ENOSPC   28     /* No space left on device */
#define ESPIPE   29     /* Illegal seek */
#define EROFS    30     /* Read-only file system */
#define EMLINK   31     /* Too many links */
#define EPIPE    32     /* Broken pipe */
#define EDOM     33     /* Math argument out of domain of func */
#define ERANGE   34     /* Math result not representable */
#define ETIMEOUT 35     /* TIMEOUT */

#define XHCI_MAX_HALT_USEC  (16*1000)
#define XHCI_MAX_RESET_USEC (250*1000)

/*Capabilities register */
#define HC_VERSION(p)         (((p) >> 16) & 0xffff)
#define HCC_64BYTE_CONTEXT(p) ((p) & (1 << 2))
#define HCS_MAX_SCRATCHPAD(p) ((((p) >> 16) & 0x3e0) | (((p) >> 27) & 0x1f))

/* XHCICMD bitmasks */
#define XHCI_CMD_RUN      (0x1 << 0)
#define XHCI_CMD_RESET    (0x1 << 1)
#define XHCI_CMD_EIE      (0x1 << 2)
#define XHCI_CMD_HSEIE    (0x1 << 3)
#define XHCI_CMD_LRESET   (0x1 << 7)
#define XHCI_CMD_CSS      (0x1 << 8)
#define XHCI_CMD_CRS      (0x1 << 9)
#define XHCI_CMD_EWE      (0x1 << 10)
#define XHCI_CMD_PM_INDEX (0x1 << 11)
#define XHCI_IRQS         (XHCI_CMD_EIE | XHCI_CMD_HSEIE | XHCI_CMD_EWE)

/* irq_pending bitmasks */
#define ER_IRQ_PENDING(p)    ((p) & 0x1)
#define ER_IRQ_CLEAR(p)      ((p) & 0xfffffffe)
#define ER_IRQ_ENABLE(p)     ((ER_IRQ_CLEAR(p)) | 0x2)
#define ER_IRQ_DISABLE(p)    ((ER_IRQ_CLEAR(p)) & ~(0x2))
#define ER_IRQ_INTERVAL_MASK (0xffff)

#define DB_VALUE(ep, stream) ((((ep) + 1) & 0xff) | ((stream) << 16))
#define DB_VALUE_HOST        0x00000000

#define LAST_CTX(p)         ((p) << 27)
#define LAST_CTX_MASK       (0x1f << 27)
#define SLOT_FLAG           (1 << 0)
#define EP0_FLAG            (1 << 1)
#define ROOT_HUB_PORT(p)    (((p) & 0xff) << 16)
#define ROOT_HUB_PORT_MASK  (0xff)
#define ROOT_HUB_PORT_SHIFT (16)
#define DEV_NOTE_MASK       (0xffff)
#define ENABLE_DEV_NOTE(x)  (1 << (x))
#define DEV_NOTE_FWAKE      ENABLE_DEV_NOTE(1)

/* cmd ring state*/
#define CMD_RING_PAUSE     (1 << 1)
#define CMD_RING_ABORT     (1 << 2)
#define CMD_RING_RUNNING   (1 << 3)
#define CMD_RING_RSVD_BITS (0x3f)

/* USB device address - assigned by the HC */
#define DEV_ADDR_MASK (0xff)

#define EP_STATE_MASK     (0xf)
#define EP_STATE_DISABLED 0
#define EP_STATE_RUNNING  1
#define EP_STATE_HALTED   2
#define EP_STATE_STOPPED  3
#define EP_STATE_ERROR    4
#define EP_MULT(p)        (((p) & 0x3) << 8)
#define EP_INTERVAL(p)    (((p) & 0xff) << 16)
#define EP_HAS_LSA        (1 << 15)
#define EP_TYPE(p)        ((p) << 3)
#define EP_TYPE_SHIFT     (3)

#define ISOC_OUT_EP 1
#define BULK_OUT_EP 2
#define INT_OUT_EP  3
#define CTRL_EP     4
#define ISOC_IN_EP  5
#define BULK_IN_EP  6
#define INT_IN_EP   7

#define ERROR_COUNT(p)    (((p) & 0x3) << 1)
#define ERROR_COUNT_SHIFT (1)
#define ERROR_COUNT_MASK  (0x3)

#define MAX_BURST(p)               (((p)&0xff) << 8)
#define MAX_BURST_MASK             (0xff)
#define MAX_BURST_SHIFT            (8)
#define CTX_TO_MAX_BURST(p)        (((p) >> 8) & 0xff)
#define MAX_PACKET(p)              (((p)&0xffff) << 16)
#define MAX_PACKET_MASK            (0xffff)
#define MAX_PACKET_DECODED(p)      (((p) >> 16) & 0xffff)
#define MAX_PACKET_SHIFT           (16)
#define GET_MAX_PACKET(p)          ((p) & 0x7ff)
#define EP_AVG_TRB_LENGTH(p)       ((p) & 0xffff)
#define EP_MAX_ESIT_PAYLOAD_LO(p)  (((p) & 0xffff) << 16)
#define EP_MAX_ESIT_PAYLOAD_HI(p)  ((((p) >> 16) & 0xff) << 24)
#define CTX_TO_MAX_ESIT_PAYLOAD(p) (((p) >> 16) & 0xffff)

/* Transfer event TRB length bit mask */
/* bits 0:23 */
#define EVENT_TRB_LEN(p) ((p) & 0xffffff)

#define SLOT_ID_FOR_TRB(p)    (((p) & 0xff) << 24)
#define SLOT_ID_FOR_TRB_MASK  (0xff)
#define SLOT_ID_FOR_TRB_SHIFT (24)
#define TRB_TO_EP_INDEX(p)    ((((p) & (0x1f << 16)) >> 16) - 1)
#define EP_ID_FOR_TRB(p)      ((((p) + 1) & 0x1f) << 16)

/* TRB specific fields */
#define TRB_LEN(p)            ((p) & 0x1ffff)
#define TRB_LEN_MASK          (0x1ffff)
#define TRB_INTR_TARGET_SHIFT (22)
#define TRB_INTR_TARGET_MASK  (0x3ff)
#define TRB_INTR_TARGET(p)    (((p) & 0x3ff) << 22)
#define GET_INTR_TARGET(p)    (((p) >> 22) & 0x3ff)
#define TRB_TBC(p)            (((p) & 0x3) << 7)
#define TRB_TLBPC(p)          (((p) & 0xf) << 16)
#define TRB_CYCLE             (1<<0)
#define TRB_ENT               (1<<1)
#define TRB_ISP               (1<<2)
#define TRB_NO_SNOOP          (1<<3)
#define TRB_CHAIN             (1<<4)
#define TRB_IOC               (1<<5)
#define TRB_IDT               (1<<6)
#define TRB_BEI               (1<<9)
#define TRB_DIR_IN            (1<<16)
#define TRB_TX_TYPE(p)        ((p) << 16)
#define TRB_TX_TYPE_SHIFT     (16)
#define TRB_DATA_OUT          2
#define TRB_DATA_IN           3
#define TRB_SIA               (1 << 31)
#define TRB_BSR               (1<<9)
#define TRB_TYPE_SHIFT        (10)
#define TRB_TYPE_LINK(x)      (((x) & TRB_TYPE_BITMASK) == TRB_TYPE(TRB_LINK))
#define TRB_TYPE_LINK_LE32(x) (((x) & (TRB_TYPE_BITMASK)) == (TRB_TYPE(TRB_LINK)))
#define TRB_TYPE_NOOP_LE32(x) (((x) & (TRB_TYPE_BITMASK)) == (TRB_TYPE(TRB_TR_NOOP)))
#define TRBS_PER_SEGMENT      64
#define SEGMENT_SIZE          (TRBS_PER_SEGMENT*16)
#define SEGMENT_SHIFT         10
#define TRB_MAX_BUFF_SHIFT    16
#define TRB_MAX_BUFF_SIZE     (1 << TRB_MAX_BUFF_SHIFT)

#define XHCI_ENDPOINT_TYPE_SHIFT       0
#define XHCI_ENDPOINT_TYPE_CONTROL     (0 << XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_ENDPOINT_TYPE_ISOCHRONOUS (1 << XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_ENDPOINT_TYPE_BULK        (2 << XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_ENDPOINT_TYPE_INTERRUPT   (3 << XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_ENDPOINT_TYPE_MASK        (3 << XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_GET_ENDPOINT_TYPE(x)      ((x & XHCI_ENDPOINT_TYPE_MASK) >> XHCI_ENDPOINT_TYPE_SHIFT)
#define XHCI_ENDPOINT_NUMBER_MASK      0x0FU   /* in bEndpointAddress */
#define XHCI_ENDPOINT_DIRECTION_MASK   0x80
#define XHCI_ENDPOINT_OUT(addr)        ((addr) | 0x00)
#define XHCI_ENDPOINT_IN(addr)         ((addr) | 0x80)
#define XHCI_ENDPOINT_MAXP_MASK        0x07ff
#define XHCI_ENDPOINT_MAXP_MULT_SHIFT  11
#define XHCI_ENDPOINT_MAXP_MULT_MASK   (3 << XHCI_ENDPOINT_MAXP_MULT_SHIFT)
#define XHCI_ENDPOINT_MAXP_MULT(m)     (((m) & XHCI_ENDPOINT_MAXP_MULT_MASK) >> XHCI_ENDPOINT_MAXP_MULT_SHIFT)

#define XHCI_MAXPACKETSIZE_SHIFT                        0
#define XHCI_MAXPACKETSIZE_MASK                         (0x7ff << XHCI_MAXPACKETSIZE_SHIFT)
#define XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_SHIFT 11
#define XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_NONE  (0 << XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_SHIFT)
#define XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_ONE   (1 << XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_SHIFT)
#define XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_TWO   (2 << XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_SHIFT)
#define XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_MASK  (3 << XHCI_MAXPACKETSIZE_ADDITIONAL_TRANSCATION_SHIFT)
#define XHCI_GET_MAXPACKETSIZE(x)                       ((x & XHCI_MAXPACKETSIZE_MASK) >> XHCI_MAXPACKETSIZE_SHIFT)

/********************* Private Structure Definition **************************/
static struct descriptor {
    struct HUB_INFO hub;
    struct DEVICE_INFO device;
    struct CONFIG_INFO config;
    struct INTF_INFO interface;
    struct EP_INFO endpoint;
    struct SS_EP_COMP_INFO epCompanion;
} __attribute__((packed)) descriptor =
{
    {
        0xc,    /* bDescLength */
        0x2a,   /* bDescriptorType: hub descriptor */
        2,      /* bNrPorts -- runtime modified */
        0x8,    /* wHubCharacteristics */
        10,     /* bPwrOn2PwrGood */
        0,      /* bHubCntrCurrent */
        0,      /* Device removable */
        0,      /* at most 7 ports! XXX */
    },
    {
        0x12,   /* bLength */
        1,      /* bDescriptorType: UDESC_DEVICE */
        0x0300, /* bcdUSB: v3.0 */
        9,      /* bDeviceClass: UDCLASS_HUB */
        0,      /* bDeviceSubClass: UDSUBCLASS_HUB */
        3,      /* bDeviceProtocol: UDPROTO_SSHUBSTT */
        9,      /* bMaxPacketSize: 512 bytes  2^9 */
        0x0000, /* idVendor */
        0x0000, /* idProduct */
        0x0100, /* bcdDevice */
        1,      /* iManufacturer */
        2,      /* iProduct */
        0,      /* iSerialNumber */
        1       /* bNumConfigurations: 1 */
    },
    {
        0x9,
        2,      /* bDescriptorType: UDESC_CONFIG */
        0x1f,   /* includes SS endpoint descriptor */
        1,      /* bNumInterface */
        1,      /* bConfigurationValue */
        0,      /* iConfiguration */
        0x40,   /* bmAttributes: UC_SELF_POWER */
        0       /* bMaxPower */
    },
    {
        0x9,    /* bLength */
        4,      /* bDescriptorType: UDESC_INTERFACE */
        0,      /* bInterfaceNumber */
        0,      /* bAlternateSetting */
        1,      /* bNumEndpoints */
        9,      /* bInterfaceClass: UICLASS_HUB */
        0,      /* bInterfaceSubClass: UISUBCLASS_HUB */
        0,      /* bInterfaceProtocol: UIPROTO_HSHUBSTT */
        0       /* iInterface */
    },
    {
        0x7,    /* bLength */
        5,      /* bDescriptorType: UDESC_ENDPOINT */
        0x81,   /* bEndpointAddress: IN endpoint 1 */
        3,      /* bmAttributes: UE_INTERRUPT */
        8,      /* wMaxPacketSize */
        255     /* bInterval */
    },
    {
        0x06,   /* ss_bLength */
        0x30,   /* ss_bDescriptorType: SS EP Companion */
        0x00,   /* ss_bMaxBurst: allows 1 TX between ACKs */
        0x00,   /* ss_bmAttributes: 1 packet per service interval */
        0x02,   /* ss_wBytesPerInterval: 15 bits for max 15 ports */
    },
};

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

void HAL_XHCI_Writel(uint32_t volatile *addr, uint32_t val)
{
    *(uint32_t *)addr = val;
}

uint32_t HAL_XHCI_Readl(uint32_t volatile *addr)
{
    return *(uint32_t *)addr;
}

uint64_t HAL_XHCI_Readq(uint64_t volatile *regs)
{
    uint32_t *ptr = (uint32_t *)regs;
    uint64_t valLow = HAL_XHCI_Readl(ptr);
    uint64_t valHigh = HAL_XHCI_Readl(ptr + 1);

    return valLow + (valHigh << 32);
}

void HAL_XHCI_Writeq(uint64_t volatile *regs, const uint64_t val)
{
    uint32_t *ptr = (uint32_t *)regs;
    uint32_t valLow = (uint32_t)(val);
    uint32_t valHigh = ((uint32_t)(((val) >> 16) >> 16));

    HAL_XHCI_Writel(ptr, valLow);
    HAL_XHCI_Writel(ptr + 1, valHigh);
}

static inline int XHCI_EndpointNum(const struct EP_INFO *epd)
{
    return epd->bEndpointAddress & XHCI_ENDPOINT_NUMBER_MASK;
}

static inline int XHCI_EndpointDirIn(const struct EP_INFO *epd)
{
    return ((epd->bEndpointAddress & XHCI_ENDPOINT_DIR_MASK) == XHCI_ENDPOINT_DIR_IN);
}

static inline int XHCI_EndpointDirOut(const struct EP_INFO *epd)
{
    return ((epd->bEndpointAddress & XHCI_ENDPOINT_DIR_MASK) == XHCI_ENDPOINT_DIR_OUT);
}

static inline int XHCI_EndpointXferBulk(const struct EP_INFO *epd)
{
    return ((epd->bmAttributes & XHCI_ENDPOINT_TYPE_MASK) ==
            XHCI_ENDPOINT_TYPE_BULK);
}

static inline int XHCI_EndpointXferControl(const struct EP_INFO *epd)
{
    return ((epd->bmAttributes & XHCI_ENDPOINT_TYPE_MASK) ==
            XHCI_ENDPOINT_TYPE_CONTROL);
}

static inline int XHCI_EndpointXferInt(const struct EP_INFO *epd)
{
    return ((epd->bmAttributes & XHCI_ENDPOINT_TYPE_MASK) ==
            XHCI_ENDPOINT_TYPE_INTERRUPT);
}

static inline int XHCI_EndpointXferIsoc(const struct EP_INFO *epd)
{
    return ((epd->bmAttributes & XHCI_ENDPOINT_TYPE_MASK) ==
            XHCI_ENDPOINT_TYPE_ISOCHRONOUS);
}

static inline int XHCI_EndpointMaxp(const struct EP_INFO *epd)
{
    return epd->wMaxPacketSize;
}

static inline int XHCI_EndpointMaxpMult(const struct EP_INFO *epd)
{
    int maxp = (epd->wMaxPacketSize);

    return XHCI_ENDPOINT_MAXP_MULT(maxp) + 1;
}

static struct XHCI_INPUT_CONTROL_CTX *XHCI_GetInputControlCtx(struct XHCI_CONTAINER_CTX *ctx)
{
    if (ctx->type != XHCI_CTX_TYPE_INPUT) {
        return NULL;
    }

    return (struct XHCI_INPUT_CONTROL_CTX *)ctx->bytes;
}

static struct XHCI_SLOT_CTX *XHCI_GetSlotCtx(struct USB_XHCI_HANDLE *pXHCI,
                                             struct XHCI_CONTAINER_CTX *ctx)
{
    if (ctx->type == XHCI_CTX_TYPE_DEVICE) {
        return (struct XHCI_SLOT_CTX *)ctx->bytes;
    }

    return (struct XHCI_SLOT_CTX *)
           (ctx->bytes + CTX_SIZE(pXHCI->pHccr->CR_HCCPARAMS1));
}

static struct XHCI_EP_CTX *XHCI_GetEpCtx(struct USB_XHCI_HANDLE *pXHCI,
                                         struct XHCI_CONTAINER_CTX *ctx,
                                         unsigned int epIndex)
{
    /* increment ep index by offset of start of ep ctx array */
    epIndex++;
    if (ctx->type == XHCI_CTX_TYPE_INPUT) {
        epIndex++;
    }

    return (struct XHCI_EP_CTX *)(ctx->bytes +
                                  (epIndex * CTX_SIZE(pXHCI->pHccr->CR_HCCPARAMS1)));
}

static uint32_t XHCI_GetMaxEsitPayload(struct USB_DEV *udev,
                                       struct EP_INFO *epInfo,
                                       struct SS_EP_COMP_INFO *ssEpCompInfo)
{
    int maxBurst;
    int maxPacket;

    /* Only applies for interrupt or isochronous endpoints */
    if (XHCI_EndpointXferControl(epInfo) ||
        XHCI_EndpointXferBulk(epInfo)) {
        return 0;
    }

    /* SuperSpeed Isoc ep with less than 48k per esit */
    if (udev->speed >= XHCI_USB_SPEED_SUPER) {
        return (ssEpCompInfo->wBytesPerInterval);
    }

    maxPacket = XHCI_EndpointMaxp(epInfo);
    maxBurst = XHCI_EndpointMaxpMult(epInfo);

    /* A 0 in max burst means 1 transfer per ESIT */
    return maxPacket * maxBurst;
}

static uint32_t XHCI_GetEndpointMult(struct USB_DEV *udev,
                                     struct EP_INFO *epInfo,
                                     struct SS_EP_COMP_INFO *ssEpCompInfo)
{
    if (udev->speed < XHCI_USB_SPEED_SUPER ||
        !XHCI_EndpointXferIsoc(epInfo)) {
        return 0;
    }

    return ssEpCompInfo->bmAttributes;
}

static uint32_t XHCI_GetEndpointMaxBurst(struct USB_DEV *udev,
                                         struct EP_INFO *epInfo,
                                         struct SS_EP_COMP_INFO *ssEpCompInfo)
{
    if (udev->speed >= XHCI_USB_SPEED_SUPER) {
        return ssEpCompInfo->bMaxBurst;
    }

    if (udev->speed == XHCI_USB_SPEED_HIGH &&
        (XHCI_EndpointXferIsoc(epInfo) ||
         XHCI_EndpointXferInt(epInfo))) {
        return XHCI_EndpointMaxpMult(epInfo) - 1;
    }

    return 0;
}

static void XHCI_EndpointCopy(struct USB_XHCI_HANDLE *pXHCI,
                              struct XHCI_CONTAINER_CTX *inCtx,
                              struct XHCI_CONTAINER_CTX *outCtx,
                              unsigned int epIndex)
{
    struct XHCI_EP_CTX *outEpCtx;
    struct XHCI_EP_CTX *inEpCtx;

    outEpCtx = XHCI_GetEpCtx(pXHCI, outCtx, epIndex);
    inEpCtx = XHCI_GetEpCtx(pXHCI, inCtx, epIndex);

    inEpCtx->epInfo = outEpCtx->epInfo;
    inEpCtx->epInfo2 = outEpCtx->epInfo2;
    inEpCtx->deq = outEpCtx->deq;
    inEpCtx->txInfo = outEpCtx->txInfo;
}

static void XHCI_SlotCopy(struct USB_XHCI_HANDLE *pXHCI,
                          struct XHCI_CONTAINER_CTX *inCtx,
                          struct XHCI_CONTAINER_CTX *outCtx)
{
    struct XHCI_SLOT_CTX *inSlotCtx;
    struct XHCI_SLOT_CTX *outSlotCtx;

    inSlotCtx = XHCI_GetSlotCtx(pXHCI, inCtx);
    outSlotCtx = XHCI_GetSlotCtx(pXHCI, outCtx);

    inSlotCtx->devInfo = outSlotCtx->devInfo;
    inSlotCtx->devInfo2 = outSlotCtx->devInfo2;
    inSlotCtx->ttInfo = outSlotCtx->ttInfo;
    inSlotCtx->devState = outSlotCtx->devState;
}

static inline int XHCI_Fls(int x)
{
    int r = 32;

    if (!x) {
        return 0;
    }
    if (!(x & 0xffff0000u)) {
        x <<= 16;
        r -= 16;
    }
    if (!(x & 0xff000000u)) {
        x <<= 8;
        r -= 8;
    }
    if (!(x & 0xf0000000u)) {
        x <<= 4;
        r -= 4;
    }
    if (!(x & 0xc0000000u)) {
        x <<= 2;
        r -= 2;
    }
    if (!(x & 0x80000000u)) {
        x <<= 1;
        r -= 1;
    }

    return r;
}

static unsigned int XHCI_MicroframesToExponent(unsigned int descInterval,
                                               unsigned int minExponent,
                                               unsigned int maxExponent)
{
    unsigned int interval;

    interval = XHCI_Fls(descInterval) - 1;
    interval = clamp_val(interval, minExponent, maxExponent);
    if ((1 << interval) != descInterval) {
        HAL_DBG_ERR("rounding interval to %d microframes, " \
                    "ep desc says %d microframes\n",
                    1 << interval, descInterval);
    }

    return interval;
}

static unsigned int XHCI_ParseMicroFrameInterval(struct EP_INFO *epInfo)
{
    if (epInfo->bInterval == 0) {
        return 0;
    }

    return XHCI_MicroframesToExponent(epInfo->bInterval, 0, 15);
}

static unsigned int XHCI_ParseFrameInterval(struct EP_INFO *epInfo)
{
    return XHCI_MicroframesToExponent(epInfo->bInterval * 8, 3, 10);
}

static unsigned int XHCI_ParseExponentInterval(struct USB_DEV *udev,
                                               struct EP_INFO *epInfo)
{
    unsigned int interval;

    interval = clamp_val(epInfo->bInterval, 1, 16) - 1;
    if (interval != epInfo->bInterval - 1) {
        HAL_DBG_ERR("ep %#x - rounding interval to %d %sframes\n",
                    epInfo->bEndpointAddress, 1 << interval,
                    udev->speed == XHCI_USB_SPEED_FULL ? "" : "micro");
    }

    if (udev->speed == XHCI_USB_SPEED_FULL) {
        /*
         * Full speed isoc endpoints specify interval in frames,
         * not microframes. We are using microframes everywhere,
         * so adjust accordingly.
         */
        interval += 3;  /* 1 frame = 2^3 uframes */
    }

    return interval;
}

static unsigned int XHCI_GetEndpointInterval(struct USB_DEV *udev,
                                             struct EP_INFO *epInfo)
{
    unsigned int interval = 0;

    switch (udev->speed) {
    case XHCI_USB_SPEED_HIGH:
        if (XHCI_EndpointXferControl(epInfo) ||
            XHCI_EndpointXferBulk(epInfo)) {
            interval = XHCI_ParseMicroFrameInterval(epInfo);
            break;
        }
    /* Fall through - SS and HS isoc/int have same decoding */

    case XHCI_USB_SPEED_SUPER:
        if (XHCI_EndpointXferInt(epInfo) ||
            XHCI_EndpointXferIsoc(epInfo)) {
            interval = XHCI_ParseExponentInterval(udev, epInfo);
        }
        break;

    case XHCI_USB_SPEED_FULL:
        if (XHCI_EndpointXferIsoc(epInfo)) {
            interval = XHCI_ParseExponentInterval(udev, epInfo);
            break;
        }
    /* Fall through - FS and LS int have same decoding */

    case XHCI_USB_SPEED_LOW:
        if (XHCI_EndpointXferInt(epInfo) ||
            XHCI_EndpointXferIsoc(epInfo)) {
            interval = XHCI_ParseFrameInterval(epInfo);
        }
        break;

    default:
        break;
    }

    return interval;
}

uint32_t HAL_XHCI_GetEpIndex(struct EP_INFO *info)
{
    uint32_t index;

    if (XHCI_EndpointXferControl(info)) {
        index = (unsigned int)(XHCI_EndpointNum(info) * 2);
    } else {
        index = (unsigned int)((XHCI_EndpointNum(info) * 2) -
                               (XHCI_EndpointDirIn(info) ? 0 : 1));
    }

    return index;
}

uintptr_t HAL_XHCI_TrbVirtToDma(struct XHCI_SEGMENT *seg, union XHCI_TRB *trb)
{
    unsigned long segmentOffset;

    if (!seg || !trb || trb < seg->trbs) {
        return 0;
    }
    /* offset in TRBs */
    segmentOffset = trb - seg->trbs;
    if (segmentOffset >= TRBS_PER_SEGMENT) {
        return 0;
    }

    return seg->trbDma + (segmentOffset * sizeof(*trb));
}

void HAL_XHCI_SetHcEventDeq(struct USB_XHCI_HANDLE *pXHCI)
{
    uint64_t temp;
    uintptr_t deq;

    deq = HAL_XHCI_TrbVirtToDma(pXHCI->eventRing->deqSeg, pXHCI->eventRing->dequeue);
    if (deq == 0) {
        HAL_DBG_ERR("WARN something wrong with SW event ring dequeue ptr.\n");
    }

    /* Update HC event ring dequeue pointer */
    temp = HAL_XHCI_Readq(&pXHCI->pIrset->ERST_DEQUEUE);
    temp &= ERST_PTR_MASK;
    /* Don't clear the EHB bit (which is RW1C) because
     * there might be more events to service.
    */
    temp &= ~ERST_EHB;
    HAL_XHCI_Writeq(&pXHCI->pIrset->ERST_DEQUEUE, ((uintptr_t)deq & (uintptr_t) ~ERST_PTR_MASK) | temp);
}

static HAL_Status XHCI_HandShake(volatile void *address, uint32_t mask,
                                 uint32_t done, int usec)
{
    uint32_t result;

    HAL_DBG_ERR("HandShake\n");
    do {
        result = HAL_XHCI_Readl(address);
        if (result == ~(uint32_t)0) {
            return HAL_NODEV;
        }
        result &= mask;
        if (result == done) {
            return HAL_OK;
        }
        usec--;
        HAL_DelayUs(10);
    } while (usec > 0);

    return HAL_TIMEOUT;
}

static void XHCI_Quiesce(struct USB_XHCI_HANDLE *pXHCI)
{
    uint32_t halted;
    uint32_t cmd;
    uint32_t mask;

    mask = ~(XHCI_IRQS);
    halted = pXHCI->pHcor->OR_USBSTS & XHCI_STS_HALT;
    if (!halted) {
        mask &= ~XHCI_CMD_RUN;
    }

    cmd = pXHCI->pHcor->OR_USBCMD;
    cmd &= mask;
    pXHCI->pHcor->OR_USBCMD = cmd;
}

static int XHCI_Reset(struct USB_XHCI_HANDLE *pXHCI)
{
    uint32_t cmd;
    uint32_t state;
    int ret;

    state = pXHCI->pHcor->OR_USBSTS & XHCI_STS_HALT;
    if (!state) {
        cmd = pXHCI->pHcor->OR_USBCMD;
        cmd &= ~XHCI_CMD_RUN;
        pXHCI->pHcor->OR_USBCMD = cmd;
    }

    ret = XHCI_HandShake(&pXHCI->pHcor->OR_USBSTS,
                         XHCI_STS_HALT, XHCI_STS_HALT, XHCI_MAX_HALT_USEC);
    if (ret) {
        HAL_DBG_ERR("Host not halted after %u microseconds.\n", XHCI_MAX_HALT_USEC);

        return -EBUSY;
    }

    HAL_DBG("XHCI Reset the HC\n");
    cmd = pXHCI->pHcor->OR_USBCMD;
    cmd |= XHCI_CMD_RESET;
    pXHCI->pHcor->OR_USBCMD = cmd;

    ret = XHCI_HandShake(&pXHCI->pHcor->OR_USBCMD, XHCI_CMD_RESET, 0, XHCI_MAX_RESET_USEC);
    if (ret) {
        return ret;
    }

    return XHCI_HandShake(&pXHCI->pHcor->OR_USBSTS, XHCI_STS_CNR, 0, XHCI_MAX_RESET_USEC);
}

static HAL_Status XHCI_Start(struct USB_XHCI_HANDLE *pXHCI)
{
    uint32_t temp;
    int ret;

    HAL_DBG("Starting the controller\n");
    temp = pXHCI->pHcor->OR_USBCMD;
    temp |= XHCI_CMD_RUN;
    temp |= XHCI_CMD_EIE;
    pXHCI->pHcor->OR_USBCMD = temp;

    /*
     * Wait for the HCHalted Status bit to be 0 to indicate the host is
     * running.
     */
    ret = XHCI_HandShake(&pXHCI->pHcor->OR_USBSTS, XHCI_STS_HALT, 0, XHCI_MAX_HALT_USEC);
    if (ret) {
        HAL_DBG_ERR("Host took too long to start, waited %u microseconds.\n",
                    XHCI_MAX_HALT_USEC);
    }

    return ret;
}

HAL_Status HAL_XHCI_Halt(struct USB_XHCI_HANDLE *pXHCI)
{
    int ret;

    XHCI_Quiesce(pXHCI);

    ret = XHCI_HandShake(&pXHCI->pHcor->OR_USBSTS,
                         XHCI_STS_HALT, XHCI_STS_HALT, XHCI_MAX_HALT_USEC);
    if (ret) {
        HAL_DBG_ERR("Host halt failed, %d\n", ret);

        return ret;
    }

    return ret;
}

static void XHCI_ResetEp(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev, int epIndex)
{
    struct XHCI_RING *ring = pXHCI->devs[udev->slotId]->eps[epIndex].ring;
    uint32_t timeout;

    HAL_DBG("Resetting EP %d...\n", epIndex);
    HAL_XHCI_CmdCompletionInit();
    HAL_XHCI_QueueCommand(pXHCI, NULL, udev->slotId, epIndex, TRB_RESET_EP);
    timeout = HAL_XHCI_WaitCmdCompletion();
    if (timeout != 0) {
        HAL_DBG_ERR("Reset ep cmd timeout\n");

        return;
    }

    HAL_XHCI_CmdCompletionInit();
    HAL_XHCI_QueueCommand(pXHCI, (void *)((uintptr_t)ring->enqueue |
                                          ring->cycleState), udev->slotId, epIndex, TRB_SET_DEQ);
    timeout = HAL_XHCI_WaitCmdCompletion();
    if (timeout != 0) {
        HAL_DBG_ERR("Set Deq ep cmd timeout\n");

        return;
    }

    if (pXHCI->devs[udev->slotId]->cmdStatus != COMP_SUCCESS) {
        HAL_DBG_ERR("Reset ep error\n");

        return;
    }
}

static void XHCI_AbortTd(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev, int epIndex)
{
    struct XHCI_RING *ring = pXHCI->devs[udev->slotId]->eps[epIndex].ring;
    uint32_t timeout;

    HAL_XHCI_TransCompletionInit(epIndex);
    HAL_XHCI_QueueCommand(pXHCI, NULL, udev->slotId, epIndex, TRB_STOP_RING);
    timeout = HAL_XHCI_WaitTransCompletion(epIndex);
    if (timeout != 0) {
        HAL_DBG_ERR("stop ting cmd timeout\n");

        return;
    }

    HAL_XHCI_CmdCompletionInit();
    HAL_XHCI_QueueCommand(pXHCI, (void *)((uint64_t)ring->enqueue |
                                          ring->cycleState), udev->slotId, epIndex, TRB_SET_DEQ);
    timeout = HAL_XHCI_WaitCmdCompletion();
    if (timeout != 0) {
        HAL_DBG_ERR("Set deq cmd timeout\n");

        return;
    }

    if (pXHCI->devs[udev->slotId]->cmdStatus != COMP_SUCCESS) {
        return;
    }
}

static int XHCI_LastTrb(struct USB_XHCI_HANDLE *pXHCI, struct XHCI_RING *ring,
                        struct XHCI_SEGMENT *seg, union XHCI_TRB *trb)
{
    if (ring == pXHCI->eventRing) {
        return trb == &seg->trbs[TRBS_PER_SEGMENT];
    } else {
        return TRB_TYPE_LINK_LE32(trb->link.control);
    }
}

static bool XHCI_LastTRBOnLastSeg(struct USB_XHCI_HANDLE *pXHCI,
                                  struct XHCI_RING *ring,
                                  struct XHCI_SEGMENT *seg,
                                  union XHCI_TRB *trb)
{
    if (ring == pXHCI->eventRing) {
        return ((trb == &seg->trbs[TRBS_PER_SEGMENT]) &&
                (seg->next == ring->firstSeg));
    } else {
        return (trb->link.control) & LINK_TOGGLE;
    }
}

static struct XHCI_SEGMENT *XHCI_SegmentAlloc(void)
{
    struct XHCI_SEGMENT *seg;

    seg = (struct XHCI_SEGMENT *)HAL_DRD_MemMallocAlign(sizeof(struct XHCI_SEGMENT), XHCI_DMA_ALIGN_SIZE);
    if (seg == NULL) {
        HAL_DBG_ERR("alloc segment failed\n");

        return NULL;
    }
    memset(seg, 0, sizeof(struct XHCI_SEGMENT));

    seg->trbs = (union XHCI_TRB *)HAL_DRD_MemMallocAlign(SEGMENT_SIZE, XHCI_DMA_ALIGN_SIZE);
    if (seg->trbs == NULL) {
        HAL_DBG_ERR("alloc segment trb failed\n");

        return NULL;
    }

    memset(seg->trbs, 0, SEGMENT_SIZE);
    HAL_DCACHE_CleanByRange((uintptr_t)seg->trbs, SEGMENT_SIZE);
    seg->trbDma = HAL_CpuAddrToDmaAddr((uintptr_t)seg->trbs);
    seg->next = NULL;

    return seg;
}

static void XHCI_SegmentFree(struct XHCI_SEGMENT *seg)
{
    if (seg->trbs != NULL) {
        HAL_DRD_MemFreeAlign(seg->trbs);
        seg->trbs = NULL;
    }

    if (seg != NULL) {
        HAL_DRD_MemFreeAlign(seg);
        seg = NULL;
    }
}

static void XHCI_LinkSegments(struct XHCI_SEGMENT *prev,
                              struct XHCI_SEGMENT *next,
                              bool linkTrbs)
{
    uint32_t val;
    uint64_t val64 = 0;

    if (!prev || !next) {
        return;
    }
    prev->next = next;
    if (linkTrbs) {
        val64 = (uint64_t)next->trbs;
        prev->trbs[TRBS_PER_SEGMENT - 1].link.segmentPtr = val64;

        /*
         * Set the last TRB in the segment to
         * have a TRB type ID of Link TRB
         */
        val = prev->trbs[TRBS_PER_SEGMENT - 1].link.control;
        val &= ~TRB_TYPE_BITMASK;
        val |= (TRB_LINK << TRB_TYPE_SHIFT);

        prev->trbs[TRBS_PER_SEGMENT - 1].link.control = val;
    }
}

static void XHCI_InitializeRingInfo(struct XHCI_RING *ring)
{
    ring->enqueue = ring->firstSeg->trbs;
    ring->enqSeg = ring->firstSeg;
    ring->dequeue = ring->enqueue;
    ring->deqSeg = ring->firstSeg;

    /*
     * The ring is initialized to 0. The producer must write 1 to the
     * cycle bit to handover ownership of the TRB, so PCS = 1.
     * The consumer must compare CCS to the cycle bit to
     * check ownership, so CCS = 1.
     */
    ring->cycleState = 1;
}

static struct XHCI_RING *XHCI_RingAlloc(unsigned int numSegs, bool linkTrbs)
{
    struct XHCI_RING *ring;
    struct XHCI_SEGMENT *prev;

    ring = (struct XHCI_RING *)HAL_DRD_MemMallocAlign(sizeof(struct XHCI_RING), XHCI_DMA_ALIGN_SIZE);
    if (!ring) {
        HAL_DBG_ERR("malloc ring failed\n");

        return NULL;
    }
    memset(ring, 0, sizeof(struct XHCI_RING));
    HAL_DCACHE_CleanByRange((uintptr_t)ring, sizeof(struct XHCI_RING));

    if (numSegs == 0) {
        return ring;
    }

    ring->firstSeg = XHCI_SegmentAlloc();
    if (ring->firstSeg == NULL) {
        HAL_DBG_ERR("alloc segment failed\n");
        HAL_DRD_MemFreeAlign(ring);

        return NULL;
    }
    numSegs--;

    prev = ring->firstSeg;
    while (numSegs > 0) {
        struct XHCI_SEGMENT *next;

        next = XHCI_SegmentAlloc();
        if (next == NULL) {
            HAL_DBG_ERR("alloc segment failed\n");
            while (prev) {
                next = prev->next;
                XHCI_SegmentFree(prev);
                prev = next;
            }

            return NULL;
        }
        XHCI_LinkSegments(prev, next, linkTrbs);

        prev = next;
        numSegs--;
    }
    XHCI_LinkSegments(prev, ring->firstSeg, linkTrbs);
    if (linkTrbs) {
        prev->trbs[TRBS_PER_SEGMENT - 1].link.control |= LINK_TOGGLE;
    }
    XHCI_InitializeRingInfo(ring);

    return ring;
}

static void XHCI_RingFree(struct XHCI_RING *ring)
{
    struct XHCI_SEGMENT *seg;
    struct XHCI_SEGMENT *firstSeg;

    if (ring == NULL) {
        return;
    }

    firstSeg = ring->firstSeg;
    seg = firstSeg->next;
    while (seg != firstSeg) {
        struct XHCI_SEGMENT *next = seg->next;
        XHCI_SegmentFree(seg);
        seg = next;
    }

    XHCI_SegmentFree(firstSeg);
    HAL_DRD_MemFreeAlign(ring);
    ring = NULL;
}

static int XHCI_ScratchpadAlloc(struct USB_XHCI_HANDLE *pXHCI)
{
    int numSp;
    uint32_t pageSize;
    void *buf;
    int i;

    numSp = HCS_MAX_SCRATCHPAD(pXHCI->pHccr->CR_HCSPARAMS2);
    if (!numSp) {
        return 0;
    }

    pXHCI->scratchpad = HAL_DRD_MemMallocAlign(sizeof(struct XHCI_SCRATCHPAD), XHCI_DMA_ALIGN_SIZE);
    if (!pXHCI->scratchpad) {
        HAL_DBG_ERR("alloc scratchpad failed\n");
        goto fail_sp;
    }

    memset(pXHCI->scratchpad, 0, sizeof(struct XHCI_SCRATCHPAD));
    HAL_DCACHE_CleanByRange((uintptr_t)pXHCI->scratchpad, sizeof(struct XHCI_SCRATCHPAD));

    pXHCI->scratchpad->spArray = HAL_DRD_MemMallocAlign(numSp * sizeof(uint64_t), XHCI_DMA_ALIGN_SIZE);
    if (!pXHCI->scratchpad->spArray) {
        goto fail_sp2;
    }
    memset(pXHCI->scratchpad->spArray, 0, numSp * sizeof(uint64_t));
    pXHCI->scratchpad->spDma = HAL_CpuAddrToDmaAddr((uintptr_t)pXHCI->scratchpad->spArray);
    HAL_DCACHE_CleanByRange((uintptr_t)pXHCI->scratchpad->spArray, numSp * sizeof(uint64_t));

    pXHCI->scratchpad->spBuffers = HAL_DRD_MemMallocAlign(sizeof(void *) * numSp, XHCI_DMA_ALIGN_SIZE);
    if (!pXHCI->scratchpad->spBuffers) {
        goto fail_sp3;
    }

    pXHCI->scratchpad->spDmaBuffers = HAL_DRD_MemMallocAlign(sizeof(uintptr_t) * numSp, XHCI_DMA_ALIGN_SIZE);
    if (!pXHCI->scratchpad->spDmaBuffers) {
        goto fail_sp4;
    }

    pXHCI->dcbaa->devContextPtrs[0] = pXHCI->scratchpad->spDma;
    HAL_DCACHE_CleanByRange((uintptr_t)&pXHCI->dcbaa->devContextPtrs[0],
                            sizeof(pXHCI->dcbaa->devContextPtrs[0]));

    pageSize = (pXHCI->pHcor->OR_PAGESIZE) & 0xffff;
    for (i = 0; i < 16; i++) {
        if ((0x1 & pageSize) != 0) {
            break;
        }
        pageSize = pageSize >> 1;
    }

    pageSize = 1 << (i + 12);

    for (i = 0; i < numSp; i++) {
        uintptr_t dma;
        buf = HAL_DRD_MemMallocAlign(pageSize, XHCI_DMA_ALIGN_SIZE);
        if (!buf) {
            goto fail_sp5;
        }
        memset(buf, 0, pageSize);
        HAL_DCACHE_CleanByRange((uintptr_t)buf, pageSize);
        dma = HAL_CpuAddrToDmaAddr((uintptr_t)buf);

        pXHCI->scratchpad->spArray[i] = dma;
        pXHCI->scratchpad->spBuffers[i] = buf;
        pXHCI->scratchpad->spDmaBuffers[i] = dma;
    }

    return 0;

fail_sp5:
    for (i = i - 1; i >= 0; i--) {
        HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spBuffers[i]);
    }
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spDmaBuffers);

fail_sp4:
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spBuffers);

fail_sp3:
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spArray);

fail_sp2:
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad);
    pXHCI->scratchpad = NULL;

fail_sp:

    return -ENOMEM;
}

static void XHCI_ScratchpadFree(struct USB_XHCI_HANDLE *pXHCI)
{
    int numSp;
    int i;

    if (!pXHCI->scratchpad) {
        return;
    }

    numSp = HCS_MAX_SCRATCHPAD(pXHCI->pHccr->CR_HCSPARAMS2);

    pXHCI->dcbaa->devContextPtrs[0] = 0;

    for (i = 0; i < numSp; i++) {
        HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spBuffers[i]);
    }
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spDmaBuffers);
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spBuffers);
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad->spArray);
    HAL_DRD_MemFreeAlign(pXHCI->scratchpad);
    pXHCI->scratchpad = NULL;
}

static struct XHCI_CONTAINER_CTX *XHCI_AllocContainerCtx(struct USB_XHCI_HANDLE *pXHCI, int type)
{
    struct XHCI_CONTAINER_CTX *ctx;

    ctx = (struct XHCI_CONTAINER_CTX *)
          HAL_DRD_MemMallocAlign(sizeof(struct XHCI_CONTAINER_CTX), XHCI_DMA_ALIGN_SIZE);
    if (ctx == NULL) {
        return NULL;
    }

    memset(ctx, 0, sizeof(struct XHCI_CONTAINER_CTX));
    HAL_DCACHE_CleanByRange((uintptr_t)ctx, sizeof(struct XHCI_CONTAINER_CTX));

    if ((type != XHCI_CTX_TYPE_DEVICE) && (type != XHCI_CTX_TYPE_INPUT)) {
        return NULL;
    }

    ctx->type = type;
    ctx->size = (MAX_EP_NUM + 1) * CTX_SIZE(pXHCI->pHccr->CR_HCCPARAMS1);
    if (type == XHCI_CTX_TYPE_INPUT) {
        ctx->size += CTX_SIZE(pXHCI->pHccr->CR_HCCPARAMS1);
    }

    ctx->bytes = (uint8_t *)HAL_DRD_MemMallocAlign(ctx->size, XHCI_DMA_ALIGN_SIZE);
    if (ctx->bytes == NULL) {
        HAL_DBG_ERR("alloc ctx bytes failed\n");

        return NULL;
    }

    memset(ctx->bytes, 0, ctx->size);
    HAL_DCACHE_CleanByRange((uintptr_t)ctx->bytes, ctx->size);

    return ctx;
}

static void XHCI_FreeContainerCtx(struct XHCI_CONTAINER_CTX *ctx)
{
    if (ctx->bytes != NULL) {
        HAL_DRD_MemFreeAlign(ctx->bytes);
        ctx->bytes = NULL;
    }

    if (ctx != NULL) {
        HAL_DRD_MemFreeAlign(ctx);
        ctx = NULL;
    }
}

/**
 * @brief  Allocate XHCI virt device.
 * @param  pXHCI: XHCI handle
 * @param  dev: USB device pointer
 * @return status
 */
int HAL_XHCI_AllocVirtDevice(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *dev)
{
    uint64_t byte_64 = 0;
    struct XHCI_VIRT_DEVICE *virtDev;
    uint32_t slotId = dev->slotId;

    /* Slot ID 0 is reserved */
    if (pXHCI->devs[slotId]) {
        HAL_DBG_ERR("Virt dev for slot[%d] already allocated\n", slotId);

        return -EEXIST;
    }

    virtDev = (struct XHCI_VIRT_DEVICE *)
              HAL_DRD_MemMallocAlign(sizeof(struct XHCI_VIRT_DEVICE), XHCI_DMA_ALIGN_SIZE);

    if (!virtDev) {
        HAL_DBG_ERR("Failed to allocate virtual device\n");

        return -ENOMEM;
    }

    memset(virtDev, 0, sizeof(struct XHCI_VIRT_DEVICE));
    HAL_DCACHE_CleanByRange((uintptr_t)virtDev, sizeof(struct XHCI_VIRT_DEVICE));

    pXHCI->devs[slotId] = virtDev;

    virtDev->outCtx = XHCI_AllocContainerCtx(pXHCI, XHCI_CTX_TYPE_DEVICE);
    if (!virtDev->outCtx) {
        HAL_DBG_ERR("Failed to allocate out context for virt dev\n");

        return -ENOMEM;
    }

    /* Allocate the (input) device context for address device command */
    virtDev->inCtx = XHCI_AllocContainerCtx(pXHCI, XHCI_CTX_TYPE_INPUT);
    if (!virtDev->inCtx) {
        HAL_DBG_ERR("Failed to allocate in context for virt dev\n");

        return -ENOMEM;
    }

    virtDev->eps[0].ring = XHCI_RingAlloc(1, true);
    byte_64 = (uint64_t)(virtDev->outCtx->bytes);
    pXHCI->dcbaa->devContextPtrs[slotId] = byte_64;

    HAL_DCACHE_CleanByRange((uintptr_t)&pXHCI->dcbaa->devContextPtrs[slotId], sizeof(uint64_t));

    return 0;
}

/**
 * @brief Free XHCI virt device.
 * @param pXHCI: XHCI handle
 */
void HAL_XHCI_FreeVirtDevices(struct USB_XHCI_HANDLE *pXHCI)
{
    int i;
    int slotId;
    struct XHCI_VIRT_DEVICE *virtDev;

    for (slotId = 0; slotId < MAX_HC_SLOTS; slotId++) {
        virtDev = pXHCI->devs[slotId];
        if (!virtDev) {
            continue;
        }

        pXHCI->dcbaa->devContextPtrs[slotId] = 0;
        HAL_DCACHE_CleanByRange((uintptr_t)(&pXHCI->dcbaa->devContextPtrs[slotId]), sizeof(uint64_t));

        for (i = 0; i < 31; ++i) {
            if (virtDev->eps[i].ring) {
                XHCI_RingFree(virtDev->eps[i].ring);
            }
        }

        if (virtDev->inCtx) {
            XHCI_FreeContainerCtx(virtDev->inCtx);
        }
        if (virtDev->outCtx) {
            XHCI_FreeContainerCtx(virtDev->outCtx);
        }

        HAL_DRD_MemFreeAlign(virtDev);
        pXHCI->devs[slotId] = NULL;
    }
}

/**
 * @brief Setup addressable XHCI virt device.
 * @param pXHCI: XHCI handle
 * @param dev: usb device pointer
 */
static void XHCI_SetupAddressableVirtDev(struct USB_XHCI_HANDLE *pXHCI,
                                         struct USB_DEV *dev)
{
    struct XHCI_VIRT_DEVICE *virtDev;
    struct XHCI_EP_CTX *ep0_ctx;
    struct XHCI_SLOT_CTX *slotCtx;
    uint32_t port_num = dev->port;
    uint64_t trb64 = 0;
    int slotId = dev->slotId;
    int speed = dev->speed;
    int route = 0;

    virtDev = pXHCI->devs[slotId];

    if (!virtDev) {
        return;
    }

    /* Extract the EP0 and Slot Ctrl */
    ep0_ctx = XHCI_GetEpCtx(pXHCI, virtDev->inCtx, 0);
    slotCtx = XHCI_GetSlotCtx(pXHCI, virtDev->inCtx);

    /* Only the control endpoint is valid - one endpoint context */
    slotCtx->devInfo |= LAST_CTX(1);

    HAL_DBG("route string %x speed %d\n", route, speed);

    slotCtx->devInfo |= route;

    switch (speed) {
    case XHCI_USB_SPEED_SUPER:
        slotCtx->devInfo |= SLOT_SPEED_SS;
        break;
    case XHCI_USB_SPEED_HIGH:
        slotCtx->devInfo |= SLOT_SPEED_HS;
        break;
    case XHCI_USB_SPEED_FULL:
        slotCtx->devInfo |= SLOT_SPEED_FS;
        break;
    case XHCI_USB_SPEED_LOW:
        slotCtx->devInfo |= SLOT_SPEED_LS;
        break;
    default:
        break;
    }

    HAL_DBG("port_num = %d\n", port_num);

    slotCtx->devInfo2 |= (((port_num & ROOT_HUB_PORT_MASK) <<
                           ROOT_HUB_PORT_SHIFT));

    /* Step 4 - ring already allocated */
    /* Step 5 */
    ep0_ctx->epInfo2 = (CTRL_EP << EP_TYPE_SHIFT);

    switch (speed) {
    case XHCI_USB_SPEED_SUPER:
        ep0_ctx->epInfo2 |= ((512 & MAX_PACKET_MASK) <<
                             MAX_PACKET_SHIFT);
        HAL_DBG("Setting Packet size = 512bytes\n");
        break;
    case XHCI_USB_SPEED_HIGH:
    case XHCI_USB_SPEED_FULL:
        ep0_ctx->epInfo2 |= ((64 & MAX_PACKET_MASK) <<
                             MAX_PACKET_SHIFT);
        HAL_DBG("Setting Packet size = 64bytes\n");
        break;
    case XHCI_USB_SPEED_LOW:
        ep0_ctx->epInfo2 |= ((8 & MAX_PACKET_MASK) <<
                             MAX_PACKET_SHIFT);
        HAL_DBG("Setting Packet size = 8bytes\n");
        break;
    default:
        break;
    }

    /* EP 0 can handle "burst" sizes of 1, so Max Burst Size field is 0 */
    ep0_ctx->epInfo2 |=
        ((0 & MAX_BURST_MASK) << MAX_BURST_SHIFT) |
        ((3 & ERROR_COUNT_MASK) << ERROR_COUNT_SHIFT);

    trb64 = (uintptr_t)virtDev->eps[0].ring->firstSeg->trbs;
    ep0_ctx->deq = (trb64 | virtDev->eps[0].ring->cycleState);

    /*
     * xHCI spec 6.2.3:
     * software shall set 'Average TRB Length' to 8 for control endpoints.
     */
    ep0_ctx->txInfo = EP_AVG_TRB_LENGTH(8);

    HAL_DCACHE_CleanByRange((uintptr_t)ep0_ctx, sizeof(struct XHCI_EP_CTX));
    HAL_DCACHE_CleanByRange((uintptr_t)slotCtx, sizeof(struct XHCI_SLOT_CTX));
}

/**
 * @brief  Address device.
 * @param  pXHCI: XHCI handle
 * @param  udev: USB device pointer
 * @param  setup: Setup context
 * @return status
 */
int HAL_XHCI_AddressDevice(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev,
                           eXHCI_setupDev setup)
{
    int ret = 0;
    struct XHCI_SLOT_CTX *slotCtx;
    struct XHCI_INPUT_CONTROL_CTX *ctrlCtx;
    struct XHCI_VIRT_DEVICE *virtDev;
    int slotId = udev->slotId;
    uint32_t timeout;

    virtDev = pXHCI->devs[slotId];

    /*
     * This is the first Set Address since device plug-in
     * so setting up the slot context.
     */
    XHCI_SetupAddressableVirtDev(pXHCI, udev);

    ctrlCtx = XHCI_GetInputControlCtx(virtDev->inCtx);
    ctrlCtx->addFlags = SLOT_FLAG | EP0_FLAG;
    ctrlCtx->dropFlags = 0;

    HAL_XHCI_CmdCompletionInit();
    HAL_XHCI_QueueAddrDevCommand(pXHCI, (void *)ctrlCtx, slotId, 0, TRB_ADDR_DEV, setup);
    timeout = HAL_XHCI_WaitCmdCompletion();
    if (timeout != 0) {
        HAL_DBG_ERR("wait addr dev cmd timeout");

        return ETIMEOUT;
    }

    switch (pXHCI->devs[slotId]->cmdStatus) {
    case COMP_CTX_STATE:
    case COMP_EBADSLT:
        HAL_DBG_ERR("Setup ERROR: address device command for slot %d.\n",
                    slotId);
        ret = -EINVAL;
        break;
    case COMP_TX_ERR:
        HAL_DBG_ERR("Device not responding to set address.\n");
        ret = -EINVAL;
        break;
    case COMP_DEV_ERR:
        HAL_DBG_ERR("ERROR: Incompatible device"
                    "for address device command.\n");
        ret = -ENODEV;
        break;
    case COMP_SUCCESS:
        HAL_DBG_ERR("Successful Address Device command\n");
        break;
    default:
        HAL_DBG_ERR("ERROR: unexpected command completion code 0x%x.\n",
                    pXHCI->devs[slotId]->cmdStatus);
        ret = -EINVAL;
        break;
    }

    if (ret < 0) {
        /*
         * TODO: Unsuccessful Address Device command shall leave the
         * slot in default state. So, issue Disable Slot command now.
         */
        return ret;
    }

    HAL_DCACHE_InvalidateByRange((uintptr_t)virtDev->outCtx->bytes, virtDev->outCtx->size);

    slotCtx = XHCI_GetSlotCtx(pXHCI, virtDev->outCtx);
    HAL_DBG_ERR("XHCI internal address is: %d\n", (slotCtx->devState) & DEV_ADDR_MASK);

    return 0;
}

static int XHCI_ConfigureEndpoints(struct USB_XHCI_HANDLE *pXHCI,
                                   struct USB_DEV *udev,
                                   bool ctxChange)
{
    struct XHCI_CONTAINER_CTX *inCtx;
    struct XHCI_VIRT_DEVICE *virtDev;
    uint32_t timeout;

    virtDev = pXHCI->devs[udev->slotId];
    inCtx = virtDev->inCtx;

    HAL_DCACHE_CleanByRange((uintptr_t)inCtx->bytes, inCtx->size);

    HAL_XHCI_CmdCompletionInit();
    HAL_XHCI_QueueCommand(pXHCI, inCtx->bytes, udev->slotId, 0,
                          ctxChange ? TRB_EVAL_CONTEXT : TRB_CONFIG_EP);
    timeout = HAL_XHCI_WaitCmdCompletion();
    if (timeout != 0) {
        HAL_DBG_ERR("config endpoint command timeout\n");

        return -ETIMEOUT;
    }

    return 0;
}

/**
 * @brief  XHCI Configure endpoints and programming device contexts
 * @param  pXHCI: XHCI handle
 * @param  udev: USB device pointer
 * @return status
 */
int HAL_XHCI_SetConfiguration(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev)
{
    struct XHCI_CONTAINER_CTX *inCtx;
    struct XHCI_CONTAINER_CTX *outCtx;
    struct XHCI_INPUT_CONTROL_CTX *ctrlCtx;
    struct XHCI_SLOT_CTX *slotCtx;
    struct XHCI_EP_CTX *epCtx[MAX_EP_NUM];
    int curEp;
    int maxEpFlag = 0;
    int epIndex;
    unsigned int dir;
    unsigned int epType;
    int numOfEp = 0;
    int epFlag = 0;
    uint64_t trb64 = 0;
    int slotId = udev->slotId;
    struct XHCI_VIRT_DEVICE *virtDev = pXHCI->devs[slotId];
    struct USB_INTF *ifdesc;
    uint32_t maxEsitPayload;
    unsigned int interval;
    unsigned int mult;
    unsigned int maxBurst;
    unsigned int avgTrbLen;
    unsigned int errCount = 0;
    int ret;

    outCtx = virtDev->outCtx;
    inCtx = virtDev->inCtx;

    for (int i = 0; i < udev->config.configInfo.bNumInterfaces; i++) {
        ifdesc = &udev->config.intf[i];
        numOfEp = ifdesc->altsetting[0].intfInfo.bNumEndpoints;

        ctrlCtx = XHCI_GetInputControlCtx(inCtx);
        /* Initialize the input context control */
        ctrlCtx->addFlags = SLOT_FLAG;
        ctrlCtx->dropFlags = 0;

        for (curEp = 0; curEp < numOfEp; curEp++) {
            epFlag = HAL_XHCI_GetEpIndex(&(ifdesc->altsetting[0].ep[curEp].epInfo));
            ctrlCtx->addFlags |= 1 << (epFlag + 1);
            if (maxEpFlag < epFlag) {
                maxEpFlag = epFlag;
            }
        }

        HAL_DCACHE_InvalidateByRange((uintptr_t)outCtx->bytes, outCtx->size);

        /* slot context */
        XHCI_SlotCopy(pXHCI, inCtx, outCtx);
        slotCtx = XHCI_GetSlotCtx(pXHCI, inCtx);
        slotCtx->devInfo &= ~(LAST_CTX_MASK);
        slotCtx->devInfo |= LAST_CTX(maxEpFlag + 1) | 0;

        XHCI_EndpointCopy(pXHCI, inCtx, outCtx, 0);

        /* filling up ep contexts */
        for (curEp = 0; curEp < numOfEp; curEp++) {
            struct EP_INFO *epInfo = NULL;
            struct SS_EP_COMP_INFO *ssEpCompInfo = NULL;

            epInfo = &ifdesc->altsetting[0].ep[curEp].epInfo;
            ssEpCompInfo = &ifdesc->altsetting[0].ep[curEp].ssEpInfo;
            trb64 = 0;
            maxEsitPayload = XHCI_GetMaxEsitPayload(udev, epInfo, ssEpCompInfo);
            interval = XHCI_GetEndpointInterval(udev, epInfo);
            mult = XHCI_GetEndpointMult(udev, epInfo, ssEpCompInfo);
            maxBurst = XHCI_GetEndpointMaxBurst(udev, epInfo, ssEpCompInfo);
            avgTrbLen = maxEsitPayload;

            epIndex = HAL_XHCI_GetEpIndex(epInfo);
            epCtx[epIndex] = XHCI_GetEpCtx(pXHCI, inCtx, epIndex);

            /* Allocate the ep rings */
            virtDev->eps[epIndex].ring = XHCI_RingAlloc(1, true);
            if (!virtDev->eps[epIndex].ring) {
                return -ENOMEM;
            }

            /*NOTE: ep_desc[0] actually represents EP1 and so on */
            dir = (((epInfo->bEndpointAddress) & (0x80)) >> 7);
            epType = (((epInfo->bmAttributes) & (0x3)) | (dir << 2));

            epCtx[epIndex]->epInfo =
                EP_MAX_ESIT_PAYLOAD_HI(maxEsitPayload) |
                EP_INTERVAL(interval) | EP_MULT(mult);

            epCtx[epIndex]->epInfo2 = epType << EP_TYPE_SHIFT;
            epCtx[epIndex]->epInfo2 |= MAX_PACKET(epInfo->wMaxPacketSize);

            /* Allow 3 retries for everything but isoc, set CErr = 3 */
            if (!XHCI_EndpointXferIsoc(epInfo)) {
                errCount = 3;
            }
            epCtx[epIndex]->epInfo2 |= MAX_BURST(maxBurst) | ERROR_COUNT(errCount);
            trb64 = (uintptr_t)virtDev->eps[epIndex].ring->enqueue;
            epCtx[epIndex]->deq = trb64 | virtDev->eps[epIndex].ring->cycleState;

            /*
             * xHCI spec 6.2.3:
             * 'Average TRB Length' should be 8 for control endpoints.
             */
            if (XHCI_EndpointXferControl(epInfo)) {
                avgTrbLen = 8;
            }
            epCtx[epIndex]->txInfo = EP_MAX_ESIT_PAYLOAD_LO(maxEsitPayload) | EP_AVG_TRB_LENGTH(avgTrbLen);
        }

        ret = XHCI_ConfigureEndpoints(pXHCI, udev, false);
        if (ret < 0) {
            return ret;
        }
    }

    return ret;
}

static void XHCI_RecordTransferResult(struct USB_DEV *udev,
                                      union XHCI_TRB *event,
                                      int length)
{
    udev->actLen = min(length, length -
                       (int)EVENT_TRB_LEN((event->transEvent.transferLen)));

    switch (GET_COMP_CODE((event->transEvent.transferLen))) {
    case COMP_SUCCESS:
        if (udev->actLen != length) {
            HAL_DBG_ERR("Transfer length error\n");

            return;
        }
        udev->status = 0;
        break;
    case COMP_SHORT_TX:
        udev->status = 0;
        break;
    case COMP_STALL:
        udev->status = XHCI_USB_ST_STALLED;
        break;
    case COMP_DB_ERR:
    case COMP_TRB_ERR:
        udev->status = XHCI_USB_ST_BUF_ERR;
        break;
    case COMP_BABBLE:
        udev->status = XHCI_USB_ST_BABBLE_DET;
        break;
    default:
        udev->status = 0x80;
    }
}

static uint32_t XHCI_TDRemainder(unsigned int remainder)
{
    uint32_t max = (1 << (21 - 17 + 1)) - 1;

    if ((remainder >> 10) >= max) {
        return max << 17;
    } else {
        return (remainder >> 10) << 17;
    }
}

static uint32_t XHCI_V1_0_TDRemainder(int runningTotal,
                                      int trbBuffLen,
                                      unsigned int totalPacketCount,
                                      int maxPacketSize,
                                      unsigned int numTrbsLeft)
{
    int packets_transferred;

    if (numTrbsLeft == 0 || (runningTotal == 0 && trbBuffLen == 0)) {
        return 0;
    }

    packets_transferred = (runningTotal + trbBuffLen) / maxPacketSize;

    if ((totalPacketCount - packets_transferred) > 31) {
        return 31 << 17;
    }

    return (totalPacketCount - packets_transferred) << 17;
}

static void XHCI_GivebackFirstTRB(struct USB_XHCI_HANDLE *pXHCI,
                                  struct USB_DEV *udev,
                                  int epIndex,
                                  int startCycle,
                                  struct XHCI_GENERIC_TRB *startTrb)
{
    /*
     * Pass all the TRBs to the hardware at once and make sure this write
     * isn't reordered.
     */
    if (startCycle) {
        startTrb->field[3] |= startCycle;
    } else {
        startTrb->field[3] &= ~TRB_CYCLE;
    }

    HAL_DCACHE_CleanByRange((uintptr_t)startTrb, sizeof(struct XHCI_GENERIC_TRB));
    HAL_XHCI_Writel(&pXHCI->pDba->doorbell[udev->slotId], DB_VALUE(epIndex, 0));

    return;
}

/**
 * @brief Increase enqueue TRB pointer
 * @param pXHCI: XHCI handle
 * @param ring: Ring whose enqueue TRB pointer needs to be incremented
 * @param moreTrbsComing: Flag to indicate whether more trbs
 *                        are expected or NOT.
 *                        Will you enqueue more TRBs before calling
 *                        prepare_ring()?
 */
void HAL_XHCI_IncEnq(struct USB_XHCI_HANDLE *pXHCI, struct XHCI_RING *ring,
                     bool moreTrbsComing)
{
    uint32_t chain;
    union XHCI_TRB *next;

    chain = (ring->enqueue->generic.field[3]) & TRB_CHAIN;
    next = ++(ring->enqueue);

    /*
     * Update the dequeue pointer further if that was a link TRB or we're at
     * the end of an event ring segment (which doesn't have link TRBS)
     */
    while (XHCI_LastTrb(pXHCI, ring, ring->enqSeg, next)) {
        if (ring != pXHCI->eventRing) {
            /*
             * If the caller doesn't plan on enqueueing more
             * TDs before ringing the doorbell, then we
             * don't want to give the link TRB to the
             * hardware just yet.  We'll give the link TRB
             * back in XHCI_PrepareRing() just before we enqueue
             * the TD at the top of the ring.
             */
            if (!chain && !moreTrbsComing) {
                break;
            }

            /*
             * If we're not dealing with 0.95 hardware or
             * isoc rings on AMD 0.96 host,
             * carry over the chain bit of the previous TRB
             * (which may mean the chain bit is cleared).
             */
            next->link.control &= ~TRB_CHAIN;
            next->link.control |= chain;
            next->link.control ^= TRB_CYCLE;
            HAL_DCACHE_CleanByRange((uint64_t)next, sizeof(union XHCI_TRB));
        }
        /* Toggle the cycle bit after the last ring segment. */
        if (XHCI_LastTRBOnLastSeg(pXHCI, ring,
                                  ring->enqSeg, next)) {
            ring->cycleState = (ring->cycleState ? 0 : 1);
        }

        ring->enqSeg = ring->enqSeg->next;
        ring->enqueue = ring->enqSeg->trbs;
        next = ring->enqueue;
    }
}

/**
 * @brief Decrease enqueue pointer
 * @param pXHCI: XHCI handle
 * @param ring: Ring whose Dequeue TRB pointer needs to be incremented
 */
void HAL_XHCI_IncDeq(struct USB_XHCI_HANDLE *pXHCI, struct XHCI_RING *ring)
{
    do {
        /*
         * Update the dequeue pointer further if that was a link TRB or
         * we're at the end of an event ring segment (which doesn't have
         * link TRBS)
         */
        if (XHCI_LastTrb(pXHCI, ring, ring->deqSeg, ring->dequeue)) {
            if (ring == pXHCI->eventRing &&
                XHCI_LastTRBOnLastSeg(pXHCI, ring,
                                      ring->deqSeg, ring->dequeue)) {
                ring->cycleState = (ring->cycleState ? 0 : 1);
            }
            ring->deqSeg = ring->deqSeg->next;
            ring->dequeue = ring->deqSeg->trbs;
        } else {
            ring->dequeue++;
        }
    } while (XHCI_LastTrb(pXHCI, ring, ring->deqSeg, ring->dequeue));
}

/**
 * @brief Queueing a TRB on a ring.
 * @param pXHCI: XHCI handle
 * @param ring: Pointer to the ring
 * @param more_trbs_coming: Flag to indicate whether more trbs
 * @param trbFields: Pointer to trb field array containing TRB contents
 */
static struct XHCI_GENERIC_TRB *XHCI_QueueTrb(struct USB_XHCI_HANDLE *pXHCI,
                                              struct XHCI_RING *ring,
                                              bool moreTrbsComing,
                                              unsigned int *trbFields)
{
    struct XHCI_GENERIC_TRB *trb;
    int i;

    trb = &ring->enqueue->generic;
    for (i = 0; i < 4; i++) {
        trb->field[i] = trbFields[i];
    }

    HAL_DCACHE_CleanByRange((uint64_t)trb, sizeof(struct XHCI_GENERIC_TRB));
    HAL_XHCI_IncEnq(pXHCI, ring, moreTrbsComing);

    return trb;
}

/**
 * @brief Prepare ring before transfer
 * @param pXHCI: XHCI handle
 * @param epRing: Pointer to the EP Transfer Ring
 * @param ep_state: State of the End Point
 * @return status
 */
static int XHCI_PrepareRing(struct USB_XHCI_HANDLE *pXHCI,
                            struct XHCI_RING *epRing,
                            uint32_t epState)
{
    union XHCI_TRB *next = epRing->enqueue;

    /* Make sure the endpoint has been added to xHC schedule */
    switch (epState) {
    case EP_STATE_DISABLED:
        HAL_DBG_ERR("submitted to disabled ep\n");

        return -ENOENT;
    case EP_STATE_ERROR:
        HAL_DBG_ERR("WARN waiting for error on ep to be cleared\n");

        return -EINVAL;
    case EP_STATE_HALTED:
        HAL_DBG_ERR("WARN halted endpoint, queueing URB anyway.\n");
        break;
    case EP_STATE_STOPPED:
    case EP_STATE_RUNNING:
        HAL_DBG_ERR("EP STATE RUNNING.\n");
        break;
    default:
        HAL_DBG_ERR("ERROR unknown endpoint state for ep %d\n", epState);

        return -EINVAL;
    }

    while (XHCI_LastTrb(pXHCI, epRing, epRing->enqSeg, next)) {
        next->link.control &= (~TRB_CHAIN);
        next->link.control ^= (TRB_CYCLE);
        HAL_DCACHE_CleanByRange((uintptr_t)next, sizeof(union XHCI_TRB));

        if (XHCI_LastTRBOnLastSeg(pXHCI, epRing,
                                  epRing->enqSeg, next)) {
            epRing->cycleState = (epRing->cycleState ? 0 : 1);
        }
        epRing->enqSeg = epRing->enqSeg->next;
        epRing->enqueue = epRing->enqSeg->trbs;
        next = epRing->enqueue;
    }

    return 0;
}

/**
 * @brief Queueing a command.
 * @param pXHCI: XHCI handle
 * @param ptr: Pointer address to write in the first two fields
 * @param slotId: Slot ID to encode in the flags field
 * @param epIndex: Endpoint index
 * @param cmd: Command type to enqueue
 */
void HAL_XHCI_QueueCommand(struct USB_XHCI_HANDLE *pXHCI, uint8_t *ptr, uint32_t slotId,
                           uint32_t epIndex, eXHCI_trbType cmd)
{
    uint32_t fields[4];
    uint64_t val64 = (uint64_t)ptr;

    XHCI_PrepareRing(pXHCI, pXHCI->cmdRing, EP_STATE_RUNNING);
    fields[0] = (uint32_t)(val64);
    fields[1] = ((uint32_t)(((val64) >> 16) >> 16));
    fields[2] = 0;
    fields[3] = TRB_TYPE(cmd) | SLOT_ID_FOR_TRB(slotId) |
                pXHCI->cmdRing->cycleState;

    /*
     * Only 'reset endpoint', 'stop endpoint' and 'set TR dequeue pointer'
     * commands need endpoint id encoded.
     */
    if (cmd >= TRB_RESET_EP && cmd <= TRB_SET_DEQ) {
        fields[3] |= EP_ID_FOR_TRB(epIndex);
    }

    XHCI_QueueTrb(pXHCI, pXHCI->cmdRing, false, fields);

    /* Ring the command ring doorbell */
    HAL_XHCI_Writel(&pXHCI->pDba->doorbell[0], DB_VALUE_HOST);
}

/**
 * @brief Queueing a Address Device command.
 * @param pXHCI: XHCI handle
 * @param ptr: Pointer address to write in the first two fields
 * @param slotId: Slot ID to encode in the flags field
 * @param epIndex: Endpoint index
 * @param setup: Setup context
 * @param cmd: Command type to enqueue
 */
void HAL_XHCI_QueueAddrDevCommand(struct USB_XHCI_HANDLE *pXHCI, uint8_t *ptr, uint32_t slotId,
                                  uint32_t epIndex, eXHCI_trbType cmd, eXHCI_setupDev setup)
{
    uint32_t fields[4];
    uint64_t val64 = (uint64_t)ptr;

    XHCI_PrepareRing(pXHCI, pXHCI->cmdRing, EP_STATE_RUNNING);
    fields[0] = (uint32_t)(val64);
    fields[1] = ((uint32_t)(((val64) >> 16) >> 16));
    fields[2] = 0;
    fields[3] = TRB_TYPE(cmd) | SLOT_ID_FOR_TRB(slotId) |
                (setup == SETUP_CONTEXT_ONLY ? TRB_BSR : 0) |
                pXHCI->cmdRing->cycleState;

    /*
     * Only 'reset endpoint', 'stop endpoint' and 'set TR dequeue pointer'
     * commands need endpoint id encoded.
     */
    if (cmd >= TRB_RESET_EP && cmd <= TRB_SET_DEQ) {
        fields[3] |= EP_ID_FOR_TRB(epIndex);
    }

    XHCI_QueueTrb(pXHCI, pXHCI->cmdRing, false, fields);

    /* Ring the command ring doorbell */
    HAL_XHCI_Writel(&pXHCI->pDba->doorbell[0], DB_VALUE_HOST);
}

/**
 * @brief Determine whether the event is ready.
 * @param pXHCI: XHCI handle
 */
bool HAL_XHCI_IsEventReady(struct USB_XHCI_HANDLE *pXHCI)
{
    union XHCI_TRB *event;

    HAL_DCACHE_InvalidateByRange((uintptr_t)pXHCI->eventRing->dequeue,
                                 sizeof(union XHCI_TRB));

    event = pXHCI->eventRing->dequeue;

    /* Does the HC or OS own the TRB? */
    if (((event->eventCmd.flags) & TRB_CYCLE) !=
        pXHCI->eventRing->cycleState) {
        return HAL_FALSE;
    }

    return HAL_TRUE;
}

/**
 * @brief  Submit the control type of request to the Root hub/Device based on the devnum
 * @param  pXHCI: XHCI handle
 * @param  udev: USB device pointer
 * @param  setup: Request type
 * @param  epIndex: USB endpoint index
 * @param  buffer: Buffer to be read/written based on the request
 * @param  buflen: Length of the buffer
 * @return status
 */
int HAL_XHCI_SubmitControlUrb(struct USB_XHCI_HANDLE *pXHCI,
                              struct USB_DEV *udev, struct USB_CTRLREQ *setup,
                              int epIndex, uint8_t *buffer, uint32_t buflen)
{
    int ret;
    int startCycle;
    int num_trbs;
    uint32_t field;
    uint32_t lengthField;
    uint64_t buf64 = 0;
    struct XHCI_GENERIC_TRB *startTrb;
    int slotId = udev->slotId;
    uint32_t trbFields[4];
    struct XHCI_VIRT_DEVICE *virtDev = pXHCI->devs[slotId];
    struct XHCI_RING *epRing;
    union XHCI_TRB *event;
    int timeout;
    struct XHCI_EP_CTX *epCtx = NULL;

    HAL_DBG("req=0x%x , type=0x%x, value=0x%x, index=0x%x\n",
            setup->bRequest, setup->bRequestType,
            setup->wValue, setup->wIndex);

    HAL_ASSERT(HAL_IS_CACHELINE_ALIGNED(buffer));

#ifdef XHCI_DEBUG
    uintptr_t dma_addr = HAL_CpuAddrToDmaAddr((uintptr_t)buffer);

    if (dma_addr > UINT32_MAX) {
        if (pXHCI->cfg.hasAwidth64) {
            if ((uint8_t)HAL_UPPER_32_BITS(dma_addr) != pXHCI->addrH) {
                HAL_DBG_ERR("XHCI Control Transfer dma buf high 32-bit address is not correct!\n");
            }
        } else {
            HAL_DBG_ERR("XHCI Control Transfer dma buf is not a 32-bit address!\n");
        }
    }
#endif

    epRing = virtDev->eps[epIndex].ring;

    HAL_DCACHE_InvalidateByRange((uintptr_t)virtDev->outCtx->bytes, virtDev->outCtx->size);

    epCtx = XHCI_GetEpCtx(pXHCI, virtDev->outCtx, epIndex);
    /* 1 TRB for setup, 1 for status */
    num_trbs = 2;

    if (buflen > 0) {
        num_trbs++;
    }
    /*
     * XXX: Calling routine XHCI_PrepareRing() called in place of
     * prepare_trasfer() as there in 'Linux' since we are not
     * maintaining multiple TDs/transfer at the same time.
     */
    ret = XHCI_PrepareRing(pXHCI, epRing, epCtx->epInfo & EP_STATE_MASK);

    if (ret < 0) {
        return ret;
    }

    /*
     * Don't give the first TRB to the hardware (by toggling the cycle bit)
     * until we've finished creating all the other TRBs.  The ring's cycle
     * state may change as we enqueue the other TRBs, so save it too.
     */
    startTrb = &epRing->enqueue->generic;
    startCycle = epRing->cycleState;

    HAL_DBG("startTrb %p, startCycle %d\n", startTrb, startCycle);

    /* Queue setup TRB - see section 6.4.1.2.1 */
    /* FIXME better way to translate setup_packet into two u32 fields? */
    field = 0;
    field |= TRB_IDT | (TRB_SETUP << TRB_TYPE_SHIFT);
    if (startCycle == 0) {
        field |= 0x1;
    }

    /* xHCI 1.0 6.4.1.2.1: Transfer Type field */
    if (HC_VERSION(pXHCI->pHccr->CR_CAPBASE) >= 0x100) {
        if (buflen > 0) {
            if (setup->bRequestType & XHCI_ENDPOINT_DIR_IN) {
                field |= (TRB_DATA_IN << TRB_TX_TYPE_SHIFT);
            } else {
                field |= (TRB_DATA_OUT << TRB_TX_TYPE_SHIFT);
            }
        }
    }

    HAL_DBG("requesttype = %d, request = %d, value = %d, index = %d, length = %d\n",
            setup->bRequestType, setup->bRequest, setup->wValue,
            setup->wIndex, setup->wLength);

    trbFields[0] = setup->bRequestType | setup->bRequest << 8 |
                   (setup->wValue) << 16;
    trbFields[1] = (setup->wIndex) |
                   (setup->wLength) << 16;
    trbFields[2] = (8 | ((0 & TRB_INTR_TARGET_MASK) <<
                         TRB_INTR_TARGET_SHIFT));
    trbFields[3] = field;
    XHCI_QueueTrb(pXHCI, epRing, true, trbFields);

    /* Re-initializing field to zero */
    field = 0;
    /* If there's data, queue data TRBs */
    /* Only set interrupt on short packet for IN endpoints */
    if (setup->bRequestType & XHCI_ENDPOINT_DIR_IN) {
        field = TRB_ISP | (TRB_DATA << TRB_TYPE_SHIFT);
    } else {
        field = (TRB_DATA << TRB_TYPE_SHIFT);
    }

    lengthField = (buflen & TRB_LEN_MASK) |
                  XHCI_TDRemainder(buflen) |
                  ((0 & TRB_INTR_TARGET_MASK) << TRB_INTR_TARGET_SHIFT);
    HAL_DBG("filed = 0x%x, lengthField = %d, length = %d, td_remainder = %d\n",
            field, lengthField, buflen & TRB_LEN_MASK, XHCI_TDRemainder(buflen));

    if (buflen > 0) {
        if (setup->bRequestType & XHCI_ENDPOINT_DIR_IN) {
            field |= TRB_DIR_IN;
        }
        buf64 = (uint64_t)buffer;

        trbFields[0] = (uint32_t)(buf64);
        trbFields[1] = (uint32_t)((buf64 >> 16) >> 16);
        trbFields[2] = lengthField;
        trbFields[3] = field | epRing->cycleState;

        HAL_DCACHE_CleanByRange((uintptr_t)buffer, buflen);
        XHCI_QueueTrb(pXHCI, epRing, true, trbFields);
    }

    /* If the device sent data, the status stage is an OUT transfer */
    field = 0;
    if (buflen > 0 && setup->bRequestType & XHCI_ENDPOINT_DIR_IN) {
        field = 0;
    } else {
        field = TRB_DIR_IN;
    }

    trbFields[0] = 0;
    trbFields[1] = 0;
    trbFields[2] = ((0 & TRB_INTR_TARGET_MASK) << TRB_INTR_TARGET_SHIFT);
    trbFields[3] = field | TRB_IOC |
                   (TRB_STATUS << TRB_TYPE_SHIFT) |
                   epRing->cycleState;

    XHCI_QueueTrb(pXHCI, epRing, false, trbFields);
    HAL_XHCI_TransCompletionInit(epIndex);
    XHCI_GivebackFirstTRB(pXHCI, udev, epIndex, startCycle, startTrb);
    timeout = HAL_XHCI_WaitTransCompletion(epIndex);
    if (timeout != 0) {
        HAL_DBG_ERR("wait control transfer timeout\n");
        goto abort;
    }

    event = HAL_XHCI_GetCurrentEvent(udev, epIndex);
    field = (event->transEvent.flags);
    if ((TRB_TO_SLOT_ID(field) != slotId) || (TRB_TO_EP_INDEX(field) != epIndex)) {
        HAL_DBG_ERR("slotId or epindex error\n");

        return -EINVAL;
    }
    XHCI_RecordTransferResult(udev, event, buflen);

    if (udev->status == XHCI_USB_ST_STALLED) {
        XHCI_ResetEp(pXHCI, udev, epIndex);

        return -EPIPE;
    }

    /* Invalidate buffer to make it available to usb-core */
    if (buflen > 0) {
        HAL_DCACHE_InvalidateByRange((uintptr_t)buffer, buflen);
    }

    return 0;

abort:
    HAL_DBG_ERR("XHCI control transfer timed out, aborting...\n");
    XHCI_AbortTd(pXHCI, udev, epIndex);
    udev->status = XHCI_USB_ST_NAK_REC;
    udev->actLen = 0;

    return -ETIMEOUT;
}

/**
 * @brief  Submit the BULK type of request to the USB Device
 * @param  pXHCI: XHCI handle
 * @param  udev: USB device pointer
 * @param  epIndex: USB endpoint index
 * @param  isIn: transfer direction is in or not
 * @param  maxPackets: The maxpacket endpoint support
 * @param  buffer: Buffer to be read/written based on the request
 * @param  buflen: Length of the buffer
 * @return status
 */
int HAL_XHCI_SubmitBulkUrb(struct USB_XHCI_HANDLE *pXHCI,
                           struct USB_DEV *udev,
                           int epIndex,
                           bool isIn,
                           uint32_t maxPackets,
                           uint8_t *buffer,
                           uint32_t buflen)
{
    int num_trbs = 0;
    struct XHCI_GENERIC_TRB *startTrb;
    bool firstTrb = false;
    int startCycle;
    uint32_t field = 0;
    uint32_t lengthField = 0;
    int slotId = udev->slotId;
    struct XHCI_VIRT_DEVICE *virtDev;
    struct XHCI_EP_CTX *epCtx;
    struct XHCI_RING *ring;         /* EP transfer ring */
    union XHCI_TRB *event;
    int runningTotal, trbBuffLen;
    unsigned int totalPacketCount;
    int maxPacketSize;
    uint64_t addr;
    int ret;
    uint32_t trbFields[4];
    uint64_t val64 = (uint64_t)buffer;
    int timeout;

    HAL_ASSERT(HAL_IS_CACHELINE_ALIGNED(buffer));

#ifdef XHCI_DEBUG
    uintptr_t dmaAddr = HAL_CpuAddrToDmaAddr((uintptr_t)buffer);

    if (dmaAddr > UINT32_MAX) {
        if (pXHCI->cfg.hasAwidth64) {
            if ((uint8_t)HAL_UPPER_32_BITS(dmaAddr) != pXHCI->addrH) {
                HAL_DBG_ERR("XHCI Control Transfer dma buf high 32-bit address is not correct!\n");
            }
        } else {
            HAL_DBG_ERR("XHCI Control Transfer dma buf is not a 32-bit address!\n");
        }
    }
#endif

    virtDev = pXHCI->devs[slotId];
    HAL_DCACHE_InvalidateByRange((uintptr_t)virtDev->outCtx->bytes,
                                 virtDev->outCtx->size);

    epCtx = XHCI_GetEpCtx(pXHCI, virtDev->outCtx, epIndex);

    ring = virtDev->eps[epIndex].ring;
    /*
     * How much data is (potentially) left before the 64KB boundary?
     * XHCI Spec puts restriction( TABLE 49 and 6.4.1 section of XHCI Spec)
     * that the buffer should not span 64KB boundary. if so
     * we send request in more than 1 TRB by chaining them.
     */
    runningTotal = TRB_MAX_BUFF_SIZE -
                   (((uint64_t)(val64)) & (TRB_MAX_BUFF_SIZE - 1));
    trbBuffLen = runningTotal;
    runningTotal &= TRB_MAX_BUFF_SIZE - 1;

    /*
     * If there's some data on this 64KB chunk, or we have to send a
     * zero-length transfer, we need at least one TRB
     */
    if (runningTotal != 0 || buflen == 0) {
        num_trbs++;
    }

    /* How many more 64KB chunks to transfer, how many more TRBs? */
    while (runningTotal < buflen) {
        num_trbs++;
        runningTotal += TRB_MAX_BUFF_SIZE;
    }

    /*
     * XXX: Calling routine XHCI_PrepareRing() called in place of
     * prepare_trasfer() as there in 'Linux' since we are not
     * maintaining multiple TDs/transfer at the same time.
     */
    ret = XHCI_PrepareRing(pXHCI, ring, (epCtx->epInfo) & EP_STATE_MASK);
    if (ret < 0) {
        return ret;
    }

    /*
     * Don't give the first TRB to the hardware (by toggling the cycle bit)
     * until we've finished creating all the other TRBs.  The ring's cycle
     * state may change as we enqueue the other TRBs, so save it too.
     */
    startTrb = &ring->enqueue->generic;
    startCycle = ring->cycleState;

    runningTotal = 0;
    maxPacketSize = XHCI_GET_MAXPACKETSIZE(maxPackets);

    totalPacketCount = DIV_ROUND_UP(buflen, maxPacketSize);

    /* How much data is in the first TRB? */
    /*
     * How much data is (potentially) left before the 64KB boundary?
     * XHCI Spec puts restriction( TABLE 49 and 6.4.1 section of XHCI Spec)
     * that the buffer should not span 64KB boundary. if so
     * we send request in more than 1 TRB by chaining them.
     */
    addr = val64;

    if (trbBuffLen > buflen) {
        trbBuffLen = buflen;
    }

    firstTrb = true;

    if (buflen > 0) {
        if (isIn) {
            HAL_DCACHE_CleanInvalidateByRange((uintptr_t)buffer, buflen);
        } else {
            HAL_DCACHE_CleanByRange((uintptr_t)buffer, buflen);
        }
    }

    /* Queue the first TRB, even if it's zero-length */
    do{
        uint32_t remainder = 0;
        field = 0;
        /* Don't change the cycle bit of the first TRB until later */
        if (firstTrb) {
            firstTrb = false;
            if (startCycle == 0) {
                field |= TRB_CYCLE;
            }
        } else {
            field |= ring->cycleState;
        }

        /*
         * Chain all the TRBs together; clear the chain bit in the last
         * TRB to indicate it's the last TRB in the chain.
         */
        if (num_trbs > 1) {
            field |= TRB_CHAIN;
        } else {
            field |= TRB_IOC;
        }

        /* Only set interrupt on short packet for IN endpoints */
        if (isIn) {
            field |= TRB_ISP;
        }

        /* Set the TRB length, TD size, and interrupter fields. */
        if (HC_VERSION(pXHCI->pHccr->CR_CAPBASE) < 0x100) {
            remainder = XHCI_TDRemainder(buflen - runningTotal);
        } else {
            remainder = XHCI_V1_0_TDRemainder(runningTotal,
                                              trbBuffLen,
                                              totalPacketCount,
                                              maxPacketSize,
                                              num_trbs - 1);
        }

        lengthField = ((trbBuffLen & TRB_LEN_MASK) |
                       remainder |
                       ((0 & TRB_INTR_TARGET_MASK) <<
                        TRB_INTR_TARGET_SHIFT));

        trbFields[0] = (uint32_t)(addr);
        trbFields[1] = (uint32_t)((addr >> 16) >> 16);
        trbFields[2] = lengthField;
        trbFields[3] = field | (TRB_NORMAL << TRB_TYPE_SHIFT);
        XHCI_QueueTrb(pXHCI, ring, (num_trbs > 1), trbFields);

        --num_trbs;

        runningTotal += trbBuffLen;

        /* Calculate length for next transfer */
        addr += trbBuffLen;
        trbBuffLen = min((buflen - runningTotal), TRB_MAX_BUFF_SIZE);
    }while (runningTotal < buflen);

    HAL_XHCI_TransCompletionInit(epIndex);
    XHCI_GivebackFirstTRB(pXHCI, udev, epIndex, startCycle, startTrb);
    timeout = HAL_XHCI_WaitTransCompletion(epIndex);
    if (timeout != 0) {
        HAL_DBG_ERR("XHCI bulk transfer timed out, aborting...\n");
        XHCI_AbortTd(pXHCI, udev, epIndex);
        udev->status = XHCI_USB_ST_NAK_REC;  /* closest thing to a timeout */

        return -ETIMEOUT;
    }

    event = HAL_XHCI_GetCurrentEvent(udev, epIndex);
    field = event->transEvent.flags;
    if ((TRB_TO_SLOT_ID(field) != slotId) || (TRB_TO_EP_INDEX(field) != epIndex)) {
        return -EINVAL;
    }

    XHCI_RecordTransferResult(udev, event, buflen);
    HAL_DCACHE_InvalidateByRange((uintptr_t)buffer, buflen);

    return 0;
}

static int XHCI_MemInit(struct USB_XHCI_HANDLE *pXHCI)
{
    uint64_t val64;
    uint64_t trb64;
    uint32_t val;
    uint8_t addrH;
    int i;
    struct XHCI_SEGMENT *seg;

    pXHCI->dcbaa = (struct XHCI_DEVICE_CONTEXT_ARRAY *)HAL_DRD_MemMallocAlign(
        sizeof(struct XHCI_DEVICE_CONTEXT_ARRAY), XHCI_DMA_ALIGN_SIZE);
    if (pXHCI->dcbaa == NULL) {
        HAL_DBG_ERR("unable to allocate DCBA\n");

        return -ENOMEM;
    }

    if (pXHCI->cfg.hasAwidth64) {
        addrH = (uint8_t)HAL_UPPER_32_BITS(HAL_CpuAddrToDmaAddr((uintptr_t)pXHCI->dcbaa));
        pXHCI->addrH = addrH;

#if defined(XHCI_ADRHI_GRF)
        HAL_DBG("addr_h %x XHCI_ADRHI_GRF=0x%" PRIxPTR "\n", addrH, (uintptr_t)(uint32_t *)XHCI_ADRHI_GRF);

        WRITE_REG(*(uint32_t *)XHCI_ADRHI_GRF, ((XHCI_AW_ADDR_H_MASK | XHCI_AR_ADDR_H_MASK) << 16 | addrH << 8 | addrH));
#endif
    }

    memset(pXHCI->dcbaa, 0, sizeof(struct XHCI_DEVICE_CONTEXT_ARRAY));
    pXHCI->dcbaa->dma = HAL_CpuAddrToDmaAddr((uintptr_t)pXHCI->dcbaa);
    HAL_DCACHE_CleanByRange((uintptr_t)pXHCI->dcbaa, sizeof(struct XHCI_DEVICE_CONTEXT_ARRAY));
    val64 = pXHCI->dcbaa->dma;
    HAL_XHCI_Writeq(&pXHCI->pHcor->OR_DCBAAP, val64);

    pXHCI->cmdRing = XHCI_RingAlloc(1, true);
    if (pXHCI->cmdRing == NULL) {
        HAL_DBG_ERR("unable to allocate cmd ring\n");

        return -ENOMEM;
    }
    trb64 = pXHCI->cmdRing->firstSeg->trbDma;
    val64 = HAL_XHCI_Readq(&pXHCI->pHcor->OR_CRCR);
    val64 = (val64 & (uint64_t)CMD_RING_RSVD_BITS) |
            (trb64 & (uint64_t) ~CMD_RING_RSVD_BITS) |
            pXHCI->cmdRing->cycleState;
    HAL_XHCI_Writeq(&pXHCI->pHcor->OR_CRCR, val64);

    /* Event ring does not maintain link TRB */
    pXHCI->eventRing = XHCI_RingAlloc(ERST_NUM_SEGS, false);
    if (pXHCI->eventRing == NULL) {
        HAL_DBG_ERR("unable to allocate event ring\n");

        return -ENOMEM;
    }

    pXHCI->erst.entries = (struct XHCI_ERST_ENTRY *)HAL_DRD_MemMallocAlign(
        sizeof(struct XHCI_ERST_ENTRY) * ERST_NUM_SEGS, XHCI_DMA_ALIGN_SIZE);
    if (pXHCI->erst.entries == NULL) {
        HAL_DBG_ERR("unable to allocate erst_entry\n");

        return -ENOMEM;
    }
    memset(pXHCI->erst.entries, 0, sizeof(struct XHCI_ERST_ENTRY) * ERST_NUM_SEGS);
    pXHCI->erst.numEntries = ERST_NUM_SEGS;
    pXHCI->erst.erstDmaAddr = HAL_CpuAddrToDmaAddr((uintptr_t)pXHCI->erst.entries);
    for (val = 0, seg = pXHCI->eventRing->firstSeg;
         val < ERST_NUM_SEGS;
         val++) {
        trb64 = seg->trbDma;
        struct XHCI_ERST_ENTRY *entry = &pXHCI->erst.entries[val];
        HAL_XHCI_Writeq(&entry->seg_addr, trb64);
        entry->seg_size = TRBS_PER_SEGMENT;
        entry->rsvd = 0;
        seg = seg->next;
    }

    HAL_DCACHE_CleanByRange((uintptr_t)pXHCI->erst.entries,
                            ERST_NUM_SEGS * sizeof(struct XHCI_ERST_ENTRY));

    HAL_XHCI_SetHcEventDeq(pXHCI);

    /* set ERST count with the number of entries in the segment table */
    val = pXHCI->pIrset->ERST_SIZE;
    val &= ERST_SIZE_MASK;
    val |= ERST_NUM_SEGS;
    pXHCI->pIrset->ERST_SIZE = val;

    /* this is the event ring segment table pointer */
    val64 = HAL_XHCI_Readq(&pXHCI->pIrset->ERST_BASE);
    val64 &= ERST_PTR_MASK;
    val64 |= (pXHCI->erst.erstDmaAddr & (uintptr_t) ~ERST_PTR_MASK);
    HAL_XHCI_Writeq(&pXHCI->pIrset->ERST_BASE, val64);

    /* set up the scratchpad buffer array and scratchpad buffers */
    XHCI_ScratchpadAlloc(pXHCI);

    /* initializing the virtual devices to NULL */
    for (i = 0; i < MAX_HC_SLOTS; ++i) {
        pXHCI->devs[i] = NULL;
    }

    /*
     * Just Zero'ing this register completely,
     * or some spurious Device Notification Events
     * might screw things here.
     */
    HAL_XHCI_Writel(&pXHCI->pHcor->OR_DNCTRL, 0x0);

    return 0;
}

static void HAL_XHCI_MemCleanup(struct USB_XHCI_HANDLE *pXHCI)
{
    XHCI_ScratchpadFree(pXHCI);

    if (pXHCI->cmdRing) {
        XHCI_RingFree(pXHCI->cmdRing);
    }

    HAL_XHCI_FreeVirtDevices(pXHCI);

    HAL_DRD_MemFreeAlign(pXHCI->erst.entries);

    if (pXHCI->eventRing) {
        XHCI_RingFree(pXHCI->eventRing);
    }
    HAL_DRD_MemFreeAlign(pXHCI->dcbaa);
}

/**
 * @brief  USB XHCI Lowelvel Init
 * @param  pXHCI: XHCI handle
 */
static int XHCI_LowlevelInit(struct USB_XHCI_HANDLE *pXHCI)
{
    uint32_t val;
    uint32_t val2;
    uint32_t temp;
    uint32_t reg;
    uint32_t i;

    /*
     * Program the Number of Device Slots Enabled field in the CONFIG
     * register with the max value of slots the HC can handle.
     */
    val = (pXHCI->pHccr->CR_HCSPARAMS1) & HCS_SLOTS_MASK;
    val2 = pXHCI->pHcor->OR_CONFIG;
    val |= (val2 & ~HCS_SLOTS_MASK);
    pXHCI->pHcor->OR_CONFIG = val;

    /* initializing xhci data structures */
    if (XHCI_MemInit(pXHCI) < 0) {
        return -ENOMEM;
    }

    reg = pXHCI->pHccr->CR_HCSPARAMS1;
    descriptor.hub.bNbrPorts = ((reg & HCS_MAX_PORTS_MASK) >> HCS_MAX_PORTS_SHIFT);
    HAL_DBG_ERR("Register %x NbrPorts %d\n", reg, descriptor.hub.bNbrPorts);
    memcpy(&pXHCI->hub, &descriptor, sizeof(struct HUB_INFO));

    /* initializing the virtual devices to NULL */
    for (i = 0; i < MAX_HC_SLOTS; ++i) {
        pXHCI->devs[i] = NULL;
    }

    reg = pXHCI->pHcor->OR_DNCTRL;
    reg &= ~DEV_NOTE_MASK;
    reg |= DEV_NOTE_FWAKE;
    pXHCI->pHcor->OR_DNCTRL = reg;

    /* enable xhci interrupt */
    temp = pXHCI->pIrset->IRQ_CONTROL;
    temp &= ~ER_IRQ_INTERVAL_MASK;
    temp |= (40000 / 250) & ER_IRQ_INTERVAL_MASK;
    pXHCI->pIrset->IRQ_CONTROL = temp;

    temp = pXHCI->pIrset->IRQ_PENDING;
    pXHCI->pIrset->IRQ_PENDING = ER_IRQ_ENABLE(temp);

    if (XHCI_Start(pXHCI)) {
        XHCI_Reset(pXHCI);

        return -ENODEV;
    }

    return 0;
}

/**
 * @brief  USB XHCI Init
 * @param  pXHCI: XHCI handle
 */
void HAL_XHCI_Init(struct USB_XHCI_HANDLE *pXHCI)
{
    XHCI_Reset(pXHCI);
    XHCI_LowlevelInit(pXHCI);
}

/**
 * @brief  Deinit XHCI controller
 * @param  pXHCI: XHCI handle
 */
void HAL_XHCI_Deinit(struct USB_XHCI_HANDLE *pXHCI)
{
    uint32_t temp;

    HAL_XHCI_Halt(pXHCI);
    XHCI_Reset(pXHCI);
    temp = pXHCI->pHcor->OR_USBSTS;
    pXHCI->pHcor->OR_USBSTS = (temp & ~0x1fff) | XHCI_STS_EINT;
    temp = pXHCI->pIrset->IRQ_PENDING;
    pXHCI->pIrset->IRQ_PENDING = ER_IRQ_DISABLE(temp);
    HAL_XHCI_MemCleanup(pXHCI);
}

/**
 * @brief  Init a completion for XHCI command transfer.
 */
__WEAK void HAL_XHCI_CmdCompletionInit(void)
{
}

/**
 * @brief  Wait XHCI command transfer complete.
 */
__WEAK uint32_t HAL_XHCI_WaitCmdCompletion(void)
{
    return 0;
}

/**
 * @brief  Init a completion for XHCI data transfer.
 * @param  epIndex: USB endpoint index
 */
__WEAK void HAL_XHCI_TransCompletionInit(int epIndex)
{
}

/**
 * @brief  Wait XHCI data transfer complete.
 * @param  epIndex: USB endpoint index
 */
__WEAK uint32_t HAL_XHCI_WaitTransCompletion(int epIndex)
{
    return 0;
}

/**
 * @brief  Get currently processed event ring dequeue Pointer for XHCI.
 * @param  udev: usb device pointer
 * @param  epIndex: USB endpoint index
 */
__WEAK union XHCI_TRB *HAL_XHCI_GetCurrentEvent(struct USB_DEV *udev, int epIndex)
{
    return NULL;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_XHCI_MODULE_ENABLED */
