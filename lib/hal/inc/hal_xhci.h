/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_conf.h"

#ifdef HAL_XHCI_MODULE_ENABLED

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup USB_XHCI
 *  @{
 */

#ifndef  _HAL_USBH_XHCI_H_
#define  _HAL_USBH_XHCI_H_

#include "hal_def.h"
#include "hal_drd_core.h"
#include "hal_list.h"

/***************************** MACRO Definition ******************************/
/** @defgroup USB_XHCI_Exported_Definition_Group1 Basic Definition
 *  @{
 */

#ifdef CACHE_LINE_SIZE
#define XHCI_DMA_ALIGN_SIZE CACHE_LINE_SIZE
#else
#define XHCI_DMA_ALIGN_SIZE 64
#endif

/* HCSPARAMS1 - hcs_params1 - bitmasks */
#define HCS_MAX_SLOTS(p)    (((p) >> 0) & 0xff)
#define HCS_SLOTS_MASK      (0xff)
#define HCS_MAX_INTRS(p)    (((p) >> 8) & 0x7ff)
#define HCS_MAX_PORTS_SHIFT (24)
#define HCS_MAX_PORTS_MASK  (0xff << HCS_MAX_PORTS_SHIFT)
#define HCS_MAX_PORTS(p)    (((p) >> 24) & 0xff)

#define TRB_TO_SLOT_ID(p)    (((p) & (0xff << 24)) >> 24)
#define TRB_TO_SLOT_ID_SHIFT (24)
#define TRB_TO_SLOT_ID_MASK  (0xff << TRB_TO_SLOT_ID_SHIFT)
#define TRB_TO_EP_ID(p)      (((p) >> 16) & 0x1f)
#define TRB_TYPE_BITMASK     (0xfc00)
#define TRB_TYPE(p)          ((p) << 10)
#define TRB_FIELD_TO_TYPE(p) (((p) & TRB_TYPE_BITMASK) >> 10)

/* Completion Code - only applicable for some types of TRBs */
#define COMP_CODE_MASK   (0xff << 24)
#define COMP_CODE_SHIFT  (24)
#define GET_COMP_CODE(p) (((p) & COMP_CODE_MASK) >> 24)

/* Port Status Change Event TRB fields */
#define GET_PORT_ID(p) (((p) & (0xff << 24)) >> 24)

/* wPortStatus bits */
#define USB_PORT_STAT_CONNECTION  0x0001
#define USB_PORT_STAT_ENABLE      0x0002
#define USB_PORT_STAT_SUSPEND     0x0004
#define USB_PORT_STAT_OVERCURRENT 0x0008
#define USB_PORT_STAT_RESET       0x0010
#define USB_PORT_STAT_POWER       0x0100
#define USB_PORT_STAT_LOW_SPEED   0x0200
#define USB_PORT_STAT_HIGH_SPEED  0x0400
#define USB_PORT_STAT_SUPER_SPEED 0x0600
#define USB_PORT_STAT_SPEED_MASK  (USB_PORT_STAT_LOW_SPEED | USB_PORT_STAT_HIGH_SPEED)

/* XDEV State */
#define XDEV_U0        (0x0 << 5)
#define XDEV_U1        (0x1 << 5)
#define XDEV_U2        (0x2 << 5)
#define XDEV_U3        (0x3 << 5)
#define XDEV_DISABLED  (0x4 << 5)
#define XDEV_RXDETECT  (0x5 << 5)
#define XDEV_INACTIVE  (0x6 << 5)
#define XDEV_POLLING   (0x7 << 5)
#define XDEV_RECOVERY  (0x8 << 5)
#define XDEV_HOT_RESET (0x9 << 5)
#define XDEV_COMP_MODE (0xa << 5)
#define XDEV_TEST_MODE (0xb << 5)
#define XDEV_RESUME    (0xf << 5)

/* XDEV Speed*/
#define DEV_SPEED_MASK    (0xf << 10)
#define XDEV_FS           (0x1 << 10)
#define XDEV_LS           (0x2 << 10)
#define XDEV_HS           (0x3 << 10)
#define XDEV_SS           (0x4 << 10)
#define DEV_UNDEFSPEED(p) (((p) & DEV_SPEED_MASK) == (0x0<<10))
#define DEV_FULLSPEED(p)  (((p) & DEV_SPEED_MASK) == XDEV_FS)
#define DEV_LOWSPEED(p)   (((p) & DEV_SPEED_MASK) == XDEV_LS)
#define DEV_HIGHSPEED(p)  (((p) & DEV_SPEED_MASK) == XDEV_HS)
#define DEV_SUPERSPEED(p) (((p) & DEV_SPEED_MASK) == XDEV_SS)
#define SLOT_SPEED_FS     (XDEV_FS << 10)
#define SLOT_SPEED_LS     (XDEV_LS << 10)
#define SLOT_SPEED_HS     (XDEV_HS << 10)
#define SLOT_SPEED_SS     (XDEV_SS << 10)

/* PortSC State */
#define XHCI_PORT_CCS         (0x1 << 0)
#define XHCI_PORT_ENABLE      (0x1 << 1)
#define XHCI_PORT_OC          (0x1 << 3)
#define XHCI_PORT_RESET       (0x1 << 4)
#define XHCI_PORT_POWER       (0x1 << 9)
#define XHCI_PORT_FULL_SPEED  (0x1 << 10)
#define XHCI_PORT_LOW_SPEED   (0x2 << 10)
#define XHCI_PORT_HIGH_SPEED  (0x3 << 10)
#define XHCI_PORT_SUPER_SPEED (0x4 << 10)
#define XHCI_PORT_SPEED_MASK  (0xf << 10)
#define XHCI_PORT_LED_OFF     (0x0 << 14)
#define XHCI_PORT_LED_AMBER   (0x1 << 14)
#define XHCI_PORT_LED_GREEN   (0x2 << 14)
#define XHCI_PORT_LED_MASK    (0x3 << 14)
#define XHCI_PORT_LINK_STROBE (0x1 << 16)
#define XHCI_PORT_CSC         (0x1 << 17)
#define XHCI_PORT_PEC         (0x1 << 18)
#define XHCI_PORT_WRC         (0x1 << 19)
#define XHCI_PORT_OCC         (0x1 << 20)
#define XHCI_PORT_RC          (0x1 << 21)
#define XHCI_PORT_PLC         (0x1 << 22)
#define XHCI_PORT_CEC         (0x1 << 23)
#define XHCI_PORT_WKCONN_E    (0x1 << 25)
#define XHCI_PORT_WKDISC_E    (0x1 << 26)
#define XHCI_PORT_WKOC_E      (0x1 << 27)
#define XHCI_PORT_DEV_REMOVE  (0x1 << 30)
#define XHCI_PORT_WR          (0x1 << 31)
#define XHCI_PLS_MASK         (0xf << 5)

/* USBSTS bitmasks */
#define XHCI_STS_HALT    (0x1 << 0)
#define XHCI_STS_FATAL   (0x1 << 2)
#define XHCI_STS_EINT    (0x1 << 3)
#define XHCI_STS_PORT    (0x1 << 4)
#define XHCI_STS_SAVE    (0x1 << 8)
#define XHCI_STS_RESTORE (0x1 << 9)
#define XHCI_STS_SRE     (0x1 << 10)
#define XHCI_STS_CNR     (0x1 << 11)
#define XHCI_STS_HCE     (0x1 << 12)

/*
 * These bits are Read Only (RO) and should be saved and written to the
 * registers: 0, 3, 10:13, 30
 * connect status, over-current status, port speed, and device removable.
 * connect status and port speed are also sticky - meaning they're in
 * the AUX well and they aren't changed by a hot, warm, or cold reset.
 */
#define XHCI_PORT_RO    ((1 << 0) | (1 << 3) | (0xf << 10) | (1 << 30))
#define XHCI_PORT_RWS   ((0xf << 5) | (1 << 9) | (0x3 << 14) | (0x7 << 25))
#define XHCI_PORT_RW1S  ((1 << 4))
#define XHCI_PORT_RW1CS ((1 << 1) | (0x7f << 17))
#define XHCI_PORT_RW    ((1 << 16))
#define XHCI_PORT_RZ    ((1 << 2) | (1 << 24) | (0xf << 28))

#define XHCI_ENDPOINT_DIR_MASK 0x80U
#define XHCI_ENDPOINT_DIR_IN   0x80U
#define XHCI_ENDPOINT_DIR_OUT  0x00U

/* ERST_OFF bitmask */
#define ERST_SIZE_MASK (0xffff << 16)
#define ERST_DESI_MASK (0x7)
#define ERST_EHB       (1 << 3)
#define ERST_PTR_MASK  (0xf)
/* DB_OFF bitmask - bits 0:1 reserved */
#define DBOFF_MASK (~0x3)
/* RUN_REGS_OFF bitmask - bits 0:4 reserved */
#define RTSOFF_MASK (~0x1f)

/***************************** Structure Definition **************************/
typedef enum xhci_setup_dev {
    SETUP_CONTEXT_ONLY,
    SETUP_CONTEXT_ADDRESS,
} eXHCI_setupDev;

typedef enum {
    XHCI_USB_SPEED_UNKNOWN = 0,
    XHCI_USB_SPEED_LOW,
    XHCI_USB_SPEED_FULL,
    XHCI_USB_SPEED_HIGH,
    XHCI_USB_SPEED_WIRELESS,
    XHCI_USB_SPEED_SUPER,
} eXHCI_usbDeviceSpeed;

typedef enum {
    COMP_SUCCESS = 1,
    COMP_DB_ERR,
    COMP_BABBLE,
    COMP_TX_ERR,
    COMP_TRB_ERR,
    COMP_STALL,
    COMP_ENOMEM,
    COMP_BW_ERR,
    COMP_ENOSLOTS,
    COMP_STREAM_ERR,
    COMP_EBADSLT,
    COMP_EBADEP,
    COMP_SHORT_TX,
    COMP_UNDERRUN,
    COMP_OVERRUN,
    COMP_VF_FULL,
    COMP_EINVAL,
    COMP_BW_OVER,
    COMP_CTX_STATE,
    COMP_PING_ERR,
    COMP_ER_FULL,
    COMP_DEV_ERR,
    COMP_MISSED_INT,
    COMP_CMD_STOP,
    COMP_CMD_ABORT,
    COMP_STOP,
    COMP_STOP_INVAL,
    COMP_DBG_ABORT,
    COMP_MEL_ERR,
    COMP_BUFF_OVER = 31,
    COMP_ISSUES,
    COMP_UNKNOWN,
    COMP_STRID_ERR,
    COMP_2ND_BW_ERR,
    COMP_SPLIT_ERR
} eXHCI_compCode;

/* TRB type IDs */
typedef enum {
    TRB_NORMAL = 1,
    TRB_SETUP,
    TRB_DATA,
    TRB_STATUS,
    TRB_ISOC,
    TRB_LINK,
    TRB_EVENT_DATA,
    TRB_TR_NOOP,
    TRB_ENABLE_SLOT,
    TRB_DISABLE_SLOT,
    TRB_ADDR_DEV,
    TRB_CONFIG_EP,
    TRB_EVAL_CONTEXT,
    TRB_RESET_EP,
    TRB_STOP_RING,
    TRB_SET_DEQ,
    TRB_RESET_DEV,
    TRB_FORCE_EVENT,
    TRB_NEG_BANDWIDTH,
    TRB_SET_LT,
    TRB_GET_BW,
    TRB_FORCE_HEADER,
    TRB_CMD_NOOP,
    TRB_TRANSFER = 32,
    TRB_COMPLETION,
    TRB_PORT_STATUS,
    TRB_BANDWIDTH_EVENT,
    TRB_DOORBELL,
    TRB_HC_EVENT,
    TRB_DEV_NOTE,
    TRB_MFINDEX_WRAP,
    TRB_NEC_CMD_COMP = 48,
    TRB_NEC_GET_FW,
} eXHCI_trbType;

/** USB Host HW information definition on a soc */
struct HAL_USBXHCI_DEV {
    struct USB3DRD_REG *pReg;
    IRQn_Type irqNum;
    uint32_t busGateID;
    uint32_t refGateID;
    uint32_t suspendGateID;
    uint32_t arstID;
    struct USB_DRD_CFG cfg;
};

struct DEVICE_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint16_t bcdUSB;
    uint8_t bDeviceClass;
    uint8_t bDeviceSubClass;
    uint8_t bDeviceProtocol;
    uint8_t bMaxPacketSize0;
    uint16_t idVendor;
    uint16_t idProduct;
    uint16_t bcdDevice;
    uint8_t iManufacturer;
    uint8_t iProduct;
    uint8_t iSerialNumber;
    uint8_t bNumConfigurations;
} __PACKED;

struct EP_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bEndpointAddress;
    uint8_t bmAttributes;
    uint16_t wMaxPacketSize;
    uint8_t bInterval;
} __PACKED;

struct SS_EP_COMP_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bMaxBurst;
    uint8_t bmAttributes;
    uint16_t wBytesPerInterval;
} __PACKED;

struct INTF_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bInterfaceNumber;
    uint8_t bAlternateSetting;
    uint8_t bNumEndpoints;
    uint8_t bInterfaceClass;
    uint8_t bInterfaceSubClass;
    uint8_t bInterfaceProtocol;
    uint8_t iInterface;
} __PACKED;

struct CONFIG_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint16_t wTotalLength;
    uint8_t bNumInterfaces;
    uint8_t bConfigurationValue;
    uint8_t iConfiguration;
    uint8_t bmAttributes;
    uint8_t bMaxPower;
} __PACKED;

struct HUB_INFO {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bNbrPorts;
    uint16_t wHubCharacteristics;
    uint8_t bPwrOn2PwrGood;
    uint8_t bHubContrCurrent;
    uint8_t DeviceRemovable;
    uint8_t PortPwrCtrlMask;
} __PACKED;

struct USB_CTRLREQ {
    uint8_t bRequestType;
    uint8_t bRequest;
    uint16_t wValue;
    uint16_t wIndex;
    uint16_t wLength;
} __PACKED;

struct USB_EP {
    struct EP_INFO epInfo;
    struct SS_EP_COMP_INFO ssEpInfo;
};

struct INTF_ALTSETTING {
    struct INTF_INFO intfInfo;
    struct USB_EP ep[4];
};

struct USB_INTF {
    char devname[16];
    struct usbh_class_driver *classDriver;
    void *priv;
    struct INTF_ALTSETTING altsetting[8];
    uint8_t altsettingNum;
};

struct USB_CONFIG {
    struct CONFIG_INFO configInfo;
    struct USB_INTF intf[8];
};

struct XHCI_COMMAND {
    struct XHCI_CONTAINER_CTX *inCtx;
    uint32_t status;
    int slotId;
    struct rt_completion *completion;
    union XHCI_TRB *commandTrb;
    HAL_LIST cmdList;
};

struct XHCI_SEGMENT {
    union XHCI_TRB *trbs;
    struct XHCI_SEGMENT *next;
    uintptr_t trbDma;
};

struct XHCI_RING {
    struct XHCI_SEGMENT *firstSeg;
    union  XHCI_TRB *enqueue;
    struct XHCI_SEGMENT *enqSeg;
    union  XHCI_TRB *dequeue;
    struct XHCI_SEGMENT *deqSeg;
    volatile uint32_t cycleState;
    unsigned int numSegs;
};

struct XHCI_ERST_ENTRY {
    uint64_t seg_addr;
    uint32_t seg_size;
    uint32_t rsvd;
};

struct XHCI_ERST {
    struct XHCI_ERST_ENTRY *entries;
    unsigned int numEntries;
    uintptr_t erstDmaAddr;
    unsigned int erstSize;
};

struct XHCI_SCRATCHPAD {
    uint64_t *spArray;
    uintptr_t spDma;
    void * *spBuffers;
    uintptr_t *spDmaBuffers;
};

#define ERST_NUM_SEGS            1
#define ERST_ENTRIES             1
#define POLL_TIMEOUT             60
#define XHCI_STOP_EP_CMD_TIMEOUT 5

struct XHCI_VIRT_EP {
    struct XHCI_RING *ring;
    unsigned int epState;
#define SET_DEQ_PENDING       (1 << 0)
#define EP_HALTED             (1 << 1)
#define EP_HALT_PENDING       (1 << 2)
#define EP_GETTING_STREAMS    (1 << 3)
#define EP_HAS_STREAMS        (1 << 4)
#define EP_GETTING_NO_STREAMS (1 << 5)
};

#define CTX_SIZE(_hcc) (HCC_64BYTE_CONTEXT(_hcc) ? 64 : 32)

struct XHCI_VIRT_DEVICE {
    struct XHCI_CONTAINER_CTX *outCtx;
    struct XHCI_CONTAINER_CTX *inCtx;
#define MAX_EP_NUM 31
    struct XHCI_VIRT_EP eps[MAX_EP_NUM];
    uint32_t cmdStatus;
};

struct XHCI_LINK_TRB {
    /* 64-bit segment pointer*/
    volatile uint64_t segmentPtr;
    volatile uint32_t intrTarget;
    volatile uint32_t control;
};

#define LINK_TOGGLE (0x1 << 1)

struct XHCI_TRANSFER_EVENT {
    uint64_t buffer;
    uint32_t transferLen;
    volatile uint32_t flags;
};

struct XHCI_GENERIC_TRB {
    volatile uint32_t field[4];
};

struct XHCI_EVENT_CMD {
    volatile uint64_t cmdTrb;
    volatile uint32_t status;
    volatile uint32_t flags;
};

union XHCI_TRB {
    struct XHCI_LINK_TRB link;
    struct XHCI_TRANSFER_EVENT transEvent;
    struct XHCI_EVENT_CMD eventCmd;
    struct XHCI_GENERIC_TRB generic;
};

struct XHCI_INPUT_CONTROL_CTX {
    volatile uint32_t dropFlags;
    volatile uint32_t addFlags;
    uint32_t rsvd2[6];
};

struct XHCI_EP_CTX {
    uint32_t epInfo;
    uint32_t epInfo2;
    uint64_t deq;
    uint32_t txInfo;
    uint32_t reserved[3];
};

struct XHCI_CONTAINER_CTX {
    unsigned type;
#define XHCI_CTX_TYPE_DEVICE 0x1
#define XHCI_CTX_TYPE_INPUT  0x2
    int size;
    uint8_t *bytes;
};

struct XHCI_SLOT_CTX {
    uint32_t devInfo;
    uint32_t devInfo2;
    uint32_t ttInfo;
    uint32_t devState;
    uint32_t reserved[4];
};

struct XHCI_DEVICE_CONTEXT_ARRAY {
#define MAX_HC_SLOTS 64
    uint64_t devContextPtrs[MAX_HC_SLOTS];
    uintptr_t dma;
};

struct USB_DEV {
    bool connected;
    uint8_t port;
    uint8_t devAddr;
    uint8_t speed;
    uint8_t depth;
    uint8_t route;
    uint8_t slotId;
    struct DEVICE_INFO deviceDesc;
    struct USB_CONFIG config;
    const char *iManufacturer;
    const char *iProduct;
    const char *iSerialNumber;
    uint8_t *rawConfigDesc;
    struct USB_CTRLREQ *ctrlReq;
    struct EP_INFO ep0;
    int actLen;
    uint32_t status;
    union XHCI_TRB *curEvent[MAX_EP_NUM];
};

/** USB XHCI Handle Structure definition */
struct USB_XHCI_HANDLE {
    struct USB3DRD_REG *pReg;
    struct USB_DRD_CFG cfg;
    struct XHCI_HCCR *pHccr;
    struct XHCI_HCOR *pHcor;
    struct XHCI_DOORBELL_ARRAY *pDba;
    struct XHCI_RUN_REG *pRun;
    struct XHCI_DEVICE_CONTEXT_ARRAY *dcbaa;
    struct XHCI_RING *eventRing;
    struct XHCI_RING *cmdRing;
    struct XHCI_RING *transferRing;
    struct XHCI_SEGMENT *seg;
    struct XHCI_INTR_REG *pIrset;
    struct XHCI_ERST erst;
    struct XHCI_ERST_ENTRY entry[ERST_NUM_SEGS];
    struct XHCI_SCRATCHPAD *scratchpad;
    struct XHCI_VIRT_DEVICE *devs[MAX_HC_SLOTS];
    struct HUB_INFO hub;
    struct USB_DEV *usbdev[MAX_HC_SLOTS];
    int slotId;
    int id;
    uint8_t addrH;
};

/** @} */

/***************************** Function Declare ******************************/
/** @defgroup USB_XHCI_Public_Function_Declare Public Function Declare
 *  @{
 */

void HAL_XHCI_Writel(uint32_t volatile *addr, uint32_t val);
uint32_t HAL_XHCI_Readl(uint32_t volatile *addr);
void HAL_XHCI_Writeq(uint64_t volatile *regs, const uint64_t val);
uint64_t HAL_XHCI_Readq(uint64_t volatile *regs);
void HAL_XHCI_Init(struct USB_XHCI_HANDLE *pXHCI);
void HAL_XHCI_Deinit(struct USB_XHCI_HANDLE *pXHCI);
void HAL_XHCI_IncEnq(struct USB_XHCI_HANDLE *pXHCI, struct XHCI_RING *ring, bool moreTrbsComing);
void HAL_XHCI_IncDeq(struct USB_XHCI_HANDLE *pXHCI, struct XHCI_RING *ring);
union XHCI_TRB *HAL_XHCI_GetCurrentEvent(struct USB_DEV *udev, int epIndex);
HAL_Status HAL_XHCI_Halt(struct USB_XHCI_HANDLE *pXHCI);
uintptr_t HAL_XHCI_TrbVirtToDma(struct XHCI_SEGMENT *seg, union XHCI_TRB *trb);
void HAL_XHCI_SetHcEventDeq(struct USB_XHCI_HANDLE *pXHCI);
uint32_t HAL_XHCI_GetEpIndex(struct EP_INFO *info);
bool HAL_XHCI_IsEventReady(struct USB_XHCI_HANDLE *pXHCI);
int HAL_XHCI_SubmitControlUrb(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev, struct USB_CTRLREQ *setup, int ep_index, uint8_t *buffer, uint32_t buflen);
int HAL_XHCI_SubmitBulkUrb(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev, int epIndex, bool is_in, uint32_t maxPackets, uint8_t *buffer, uint32_t buflen);
int HAL_XHCI_AddressDevice(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev, eXHCI_setupDev setup);
int HAL_XHCI_SetConfiguration(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *udev);
int HAL_XHCI_AllocVirtDevice(struct USB_XHCI_HANDLE *pXHCI, struct USB_DEV *dev);
void HAL_XHCI_FreeVirtDevices(struct USB_XHCI_HANDLE *pXHCI);
void HAL_XHCI_CmdCompletionInit(void);
uint32_t HAL_XHCI_WaitCmdCompletion(void);
void HAL_XHCI_TransCompletionInit(int epIndex);
uint32_t HAL_XHCI_WaitTransCompletion(int epIndex);
void HAL_XHCI_QueueCommand(struct USB_XHCI_HANDLE *pXHCI, uint8_t *ptr, uint32_t slotId, uint32_t epIndex, eXHCI_trbType cmd);
void HAL_XHCI_QueueAddrDevCommand(struct USB_XHCI_HANDLE *pXHCI, uint8_t *ptr, uint32_t slotId, uint32_t epIndex, eXHCI_trbType cmd, eXHCI_setupDev setup);

/** @} */

#endif /** _HAL_USBH_XHCI_H_ */

/** @} */

/** @} */

#endif /** HAL_XHCI_MODULE_ENABLED */
