/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(SOC_RK3562) && defined(HAL_VOP2_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup VOP2
 *  @{
 */

/** @defgroup VOP2_How_To_Use How To Use
 *  @{

 The VOP2 driver can be used as follows:

 @} */

#include "hal_display.h"
#include "hal_vop2.h"
#include "hal_math.h"

/** @defgroup VOP2_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/
#define RK3562_PLANE_MASK_BASE                                           \
    (HAL_BIT(ROCKCHIP_VOP2_ESMART0)  | HAL_BIT(ROCKCHIP_VOP2_ESMART1)  | \
     HAL_BIT(ROCKCHIP_VOP2_ESMART2)  | HAL_BIT(ROCKCHIP_VOP2_ESMART3))

/********************* Private Variable Definition ***************************/
static struct VOP3_SYS_CTRL_REG sVop2SysMir;
static struct VOP3_OVERLAY_SYSTEM_REG sVop2OverlaySystemMir;
static struct VOP3_OVERLAY_PORT_REG sVop2OverlayPortMir;
static struct VOP3_POST0_CTRL_REG sVop2Post0Mir;
static struct VOP3_ESMART_REG sVop2EsmartMir[4];

static const struct VOP2_VIDEO_PORT_DATA rk3562VopVideoPorts[] = {
    {
        .id = 0,
        .socId = { 0x3562, 0x3562 },
        .lutDmaRid = 14,
        .feature = VOP_FEATURE_ALPHA_SCALE | VOP_FEATURE_OVERSCAN,
        .gammaLutLen = 1024,
        .cubicLutLen = 729, /* 9x9x9 */
        .dclkMax = 200000000,
        .maxOutput = { 2048, 4096 },
        .winDly = 6,
        .layerMixDly = 8,
    },
};

/* used from RK3562, add argb1555 format */
static const uint32_t formatsForVop3Esmart[] = {
    DRM_FORMAT_XRGB8888,
    DRM_FORMAT_ARGB8888,
    DRM_FORMAT_XBGR8888,
    DRM_FORMAT_ABGR8888,
    DRM_FORMAT_RGB888,
    DRM_FORMAT_BGR888,
    DRM_FORMAT_RGB565,
    DRM_FORMAT_BGR565,
    DRM_FORMAT_NV12, /* yuv420_8bit linear mode, 2 plane */
    DRM_FORMAT_NV21, /* yvu420_8bit linear mode, 2 plane */
    DRM_FORMAT_NV16, /* yuv422_8bit linear mode, 2 plane */
    DRM_FORMAT_NV61, /* yvu422_8bit linear mode, 2 plane */
    DRM_FORMAT_NV24, /* yuv444_8bit linear mode, 2 plane */
    DRM_FORMAT_NV42, /* yvu444_8bit linear mode, 2 plane */
    DRM_FORMAT_NV15, /* yuv420_10bit linear mode, 2 plane, no padding */
    DRM_FORMAT_NV20, /* yuv422_10bit linear mode, 2 plane, no padding */
    DRM_FORMAT_NV30, /* yuv444_10bit linear mode, 2 plane, no padding */
    DRM_FORMAT_YVYU, /* yuv422_8bit[YVYU] linear mode */
    DRM_FORMAT_VYUY, /* yuv422_8bit[VYUY] linear mode */
    DRM_FORMAT_YUYV, /* yuv422_8bit[YUYV] linear mode */
    DRM_FORMAT_UYVY, /* yuv422_8bit[UYVY] linear mode */
};

/*
 * RK3562 VOP with 4 Esmart win.
 * Every Esmart win support 4 multi-region and each Esmart win can by used by VP0 or VP1
 *
 * Scale filter mode:
 *
 * * Esmart:
 * * Support prescale down:
 * * H: gt2/avg2 or gt4/avg4
 * * V: gt2 or gt4
 * * After prescale down:
 *	* nearest-neighbor/bilinear/bicubic for scale up
 *	* nearest-neighbor/bilinear/average for scale down
 */
static const struct VOP2_WIN_DATA rk3562VopWinData[] = {
    {
        .name = "Esmart0-win0",
        .physId = ROCKCHIP_VOP2_ESMART0,
        .formats = formatsForVop3Esmart,
        .nformats = HAL_ARRAY_SIZE(formatsForVop3Esmart),
        .base = 0x0,
        .layerSelId = { 0, 0, 0xff, 0xff },
        .hsuFilterMode = VOP2_SCALE_UP_BIC,
        .hsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .vsuFilterMode = VOP2_SCALE_UP_BIL,
        .vsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .type = DISPLAY_PLANE_TYPE_PRIMARY,
        .axiId = 0,
        .axiYrgbId = 0x02,
        .axiUvId = 0x03,
        .possibleVpMask = HAL_BIT(ROCKCHIP_VOP_VP0),
        .maxUpscaleFactor = 8,
        .maxDownscaleFactor = 8,
        .dly = { 27, 45, 48 },
        .feature = WIN_FEATURE_MULTI_AREA,
    },

    {
        .name = "Esmart1-win0",
        .physId = ROCKCHIP_VOP2_ESMART1,
        .formats = formatsForVop3Esmart,
        .nformats = HAL_ARRAY_SIZE(formatsForVop3Esmart),
        .base = 0x200,
        .layerSelId = { 1, 1, 0xff, 0xff },
        .hsuFilterMode = VOP2_SCALE_UP_BIC,
        .hsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .vsuFilterMode = VOP2_SCALE_UP_BIL,
        .vsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .type = DISPLAY_PLANE_TYPE_PRIMARY,
        .axiId = 0,
        .axiYrgbId = 0x04,
        .axiUvId = 0x05,
        .possibleVpMask = HAL_BIT(ROCKCHIP_VOP_VP0),
        .maxUpscaleFactor = 8,
        .maxDownscaleFactor = 8,
        .dly = { 27, 45, 48 },
        .feature = WIN_FEATURE_MULTI_AREA,
    },

    {
        .name = "Esmart2-win0",
        .physId = ROCKCHIP_VOP2_ESMART2,
        .base = 0x400,
        .formats = formatsForVop3Esmart,
        .nformats = HAL_ARRAY_SIZE(formatsForVop3Esmart),
        .layerSelId = { 2, 2, 0xff, 0xff },
        .hsuFilterMode = VOP2_SCALE_UP_BIC,
        .hsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .vsuFilterMode = VOP2_SCALE_UP_BIL,
        .vsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .type = DISPLAY_PLANE_TYPE_PRIMARY,
        .axiId = 0,
        .axiYrgbId = 0x06,
        .axiUvId = 0x07,
        .possibleVpMask = HAL_BIT(ROCKCHIP_VOP_VP0),
        .maxUpscaleFactor = 8,
        .maxDownscaleFactor = 8,
        .dly = { 27, 45, 48 },
        .feature = WIN_FEATURE_MULTI_AREA,
    },

    {
        .name = "Esmart3-win0",
        .physId = ROCKCHIP_VOP2_ESMART3,
        .formats = formatsForVop3Esmart,
        .nformats = HAL_ARRAY_SIZE(formatsForVop3Esmart),
        .base = 0x600,
        .layerSelId = { 3, 3, 0xff, 0xff },
        .hsuFilterMode = VOP2_SCALE_UP_BIC,
        .hsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .vsuFilterMode = VOP2_SCALE_UP_BIL,
        .vsdFilterMode = VOP2_SCALE_DOWN_BIL,
        .type = DISPLAY_PLANE_TYPE_OVERLAY,
        .axiId = 0,
        .axiYrgbId = 0x08,
        .axiUvId = 0x0d,
        .possibleVpMask = HAL_BIT(ROCKCHIP_VOP_VP0),
        .maxUpscaleFactor = 8,
        .maxDownscaleFactor = 8,
        .dly = { 27, 45, 48 },
        .feature = WIN_FEATURE_MULTI_AREA,
    },
};

static struct VOP_DUMP_REGS rk3562DumpRegs[] = {
    { VOP3_SYS_CTRL_BASE, "SYS", 0, 0, 0, 0, 0x200 },
    { VOP3_OVERLAY_SYSTEM_BASE, "OVL_SYS", 0, 0, 0, 0, 0x50 },
    { VOP3_OVERLAY_PORT0_BASE, "OVL_VP0", 0, 0, 0, 0, 0x80 },
    { VOP3_POST0_CTRL_BASE, "VP0", 0x0, 0x1, 31, 0, 0x100 },
    { VOP3_ESMART0_BASE, "Esmart0", 0x10, 0x1, 0, 1, 0x100 },
    { VOP3_ESMART1_BASE, "Esmart1", 0x10, 0x1, 0, 1, 0x100 },
    { VOP3_ESMART2_BASE, "Esmart2", 0x10, 0x1, 0, 1, 0x100 },
    { VOP3_ESMART3_BASE, "Esmart3", 0x10, 0x1, 0, 1, 0x100 },
};

static const struct VOP2_DATA sRK3562Vop = {
    .version = VOP_VERSION_RK3562,
    .nrVps = HAL_ARRAY_SIZE(rk3562VopVideoPorts),
    .nrMixers = 3,
    .nrLayers = 4,
    .nrGammas = 2,
    .esmartLbMode = VOP3_ESMART_2K_2K_2K_2K_MODE,
    .maxInput = { 4096, 4096 },
    .maxOutput = { 4096, 4096 },
    .vp = rk3562VopVideoPorts,
    .win = rk3562VopWinData,
    .winSize = HAL_ARRAY_SIZE(rk3562VopWinData),
    .dumpRegs = rk3562DumpRegs,
    .dumpRegsSize = HAL_ARRAY_SIZE(rk3562DumpRegs),
    .planeMaskBase = RK3562_PLANE_MASK_BASE,
};

/********************* Private Function Definition ***************************/
HAL_UNUSED static uint32_t VOP2_Read(const __IO uint32_t *hwReg)
{
#ifdef REGS_DEBUG
    if (hwReg != &VOP3_SYS_CTRL->PORT0_INTR_STATUS) {
        HAL_DBG("{%s-%d}reg %08lx = %08" PRIx32 "\n", __func__, __LINE__, (long unsigned int)hwReg, READ_REG(*hwReg));
    }
#endif

    return READ_REG(*hwReg);
}

HAL_UNUSED static uint32_t VOP2_MaskRead(__IO uint32_t *hwReg,
                                         uint32_t shift, uint32_t mask)
{
    return (READ_REG(*hwReg) & mask) >> shift;
}

HAL_UNUSED static void VOP2_MaskWriteNoBackup(__IO uint32_t *mirReg, __IO uint32_t *hwReg,
                                              uint32_t shift, uint32_t mask,
                                              uint32_t v)
{
    uint32_t mirVal = *mirReg;

    v = (mirVal & ~mask) | ((v << shift) & mask);

    WRITE_REG(*hwReg, v);
}

static void VOP2_MaskWrite(__IO uint32_t *mirReg, __IO uint32_t *hwReg,
                           uint32_t shift, uint32_t mask,
                           uint32_t v)
{
    if (mirReg) {
        uint32_t mirVal = *mirReg;

        v = (mirVal & ~mask) | ((v << shift) & mask);
        *mirReg = v;
    } else {
        v = ((v << shift) & mask) | (mask << 16);
    }

#if REGS_DEBUG
    if (hwReg != &VOP3_SYS_CTRL->PORT0_INTR_CLR) {
        HAL_DBG("{%s-%d}reg %08lx = %08" PRIx32 "\n", __func__, __LINE__, (long unsigned int)hwReg, v);
    }
#endif
    WRITE_REG(*hwReg, v);
}

static void VOP2_Write(__IO uint32_t *mirReg, __IO uint32_t *hwReg,
                       uint32_t v)
{
    if (mirReg) {
        *mirReg = v;
    }

#ifdef REGS_DEBUG
    HAL_DBG("{%s-%d}reg %08lx = %08" PRIx32 "\n", __func__, __LINE__, (long unsigned int)hwReg, v);
#endif
    WRITE_REG(*hwReg, v);
}

static void VOP2_CopyRegToMir(uint32_t *vopReg, uint32_t *regMir, uint32_t regLen)
{
    uint32_t i;

    for (i = 0; i < (regLen >> 2); i++) {
        regMir[i] = vopReg[i];
    }
}

static void VOP2_RegsBackup(void)
{
    VOP2_CopyRegToMir((uint32_t *)VOP3_SYS_CTRL, (uint32_t *)&sVop2SysMir, sizeof(*VOP3_SYS_CTRL));
    VOP2_CopyRegToMir((uint32_t *)VOP3_OVERLAY_SYSTEM, (uint32_t *)&sVop2OverlaySystemMir, sizeof(*VOP3_OVERLAY_SYSTEM));
    VOP2_CopyRegToMir((uint32_t *)VOP3_OVERLAY_PORT0, (uint32_t *)&sVop2OverlayPortMir, sizeof(*VOP3_OVERLAY_PORT0));
    VOP2_CopyRegToMir((uint32_t *)VOP3_POST0_CTRL, (uint32_t *)&sVop2Post0Mir, sizeof(*VOP3_POST0_CTRL));
    VOP2_CopyRegToMir((uint32_t *)VOP3_ESMART0, (uint32_t *)&sVop2EsmartMir[0], sizeof(*VOP3_ESMART0));
    VOP2_CopyRegToMir((uint32_t *)VOP3_ESMART1, (uint32_t *)&sVop2EsmartMir[1], sizeof(*VOP3_ESMART1));
    VOP2_CopyRegToMir((uint32_t *)VOP3_ESMART2, (uint32_t *)&sVop2EsmartMir[2], sizeof(*VOP3_ESMART2));
    VOP2_CopyRegToMir((uint32_t *)VOP3_ESMART3, (uint32_t *)&sVop2EsmartMir[3], sizeof(*VOP3_ESMART3));
}

static struct VOP3_OVERLAY_PORT_REG *VOP2_GetOverlayPortRegMir(int crtcId)
{
    return (struct VOP3_OVERLAY_PORT_REG *)&sVop2OverlayPortMir;
}

static struct VOP3_OVERLAY_PORT_REG *VOP2_GetOverlayPortReg(int crtcId)
{
    return (struct VOP3_OVERLAY_PORT_REG *)VOP3_OVERLAY_PORT0;
}

static struct VOP3_POST0_CTRL_REG *VOP2_GetPostRegMir(int crtcId)
{
    return (struct VOP3_POST0_CTRL_REG *)&sVop2Post0Mir;
}

static struct VOP3_POST0_CTRL_REG *VOP2_GetPostReg(int crtcId)
{
    return (struct VOP3_POST0_CTRL_REG *)VOP3_POST0_CTRL;
}

static struct VOP3_ESMART_REG *VOP2_GetEsmartRegMir(uint8_t physId)
{
    switch (physId) {
    case ROCKCHIP_VOP2_ESMART0:

        return (struct VOP3_ESMART_REG *)&sVop2EsmartMir[0];
    case ROCKCHIP_VOP2_ESMART1:

        return (struct VOP3_ESMART_REG *)&sVop2EsmartMir[1];
    case ROCKCHIP_VOP2_ESMART2:

        return (struct VOP3_ESMART_REG *)&sVop2EsmartMir[2];
    case ROCKCHIP_VOP2_ESMART3:

        return (struct VOP3_ESMART_REG *)&sVop2EsmartMir[3];
    }

    return NULL;
}

static struct VOP3_ESMART_REG *VOP2_GetEsmartReg(uint8_t physId)
{
    switch (physId) {
    case ROCKCHIP_VOP2_ESMART0:

        return (struct VOP3_ESMART_REG *)&VOP3_ESMART0[0];
    case ROCKCHIP_VOP2_ESMART1:

        return (struct VOP3_ESMART_REG *)&VOP3_ESMART1[0];
    case ROCKCHIP_VOP2_ESMART2:

        return (struct VOP3_ESMART_REG *)&VOP3_ESMART2[0];
    case ROCKCHIP_VOP2_ESMART3:

        return (struct VOP3_ESMART_REG *)&VOP3_ESMART3[0];
    }

    return NULL;
}

static void VOP2_EnableDclk(uint32_t vpId)
{
    switch (vpId) {
    case 0:
        HAL_CRU_ClkEnable(DCLK_VOP_GATE);
        break;
    default:
        break;
    }
}

static void VOP2_DisableDclk(uint32_t vpId)
{
    switch (vpId) {
    case 0:
        HAL_CRU_ClkDisable(DCLK_VOP_GATE);
        break;
    default:
        break;
    }
}

static uint32_t VOP2_GetDclk(uint32_t vpId)
{
    uint32_t retRate;

    switch (vpId) {
    case 0:
        retRate = HAL_CRU_ClkGetFreq(DCLK_VOP);
        break;
    default:
        retRate = 0;
        break;
    }

    return retRate;
}

static uint32_t VOP2_SetDclk(uint32_t vpId, uint32_t rate)
{
    int ret;
    uint32_t retRate;

    switch (vpId) {
    case 0:
        ret = HAL_CRU_ClkSetFreq(DCLK_VOP, rate);
        retRate = HAL_CRU_ClkGetFreq(DCLK_VOP);
        break;
    default:
        ret = -1;
        retRate = 0;
        break;
    }

    if (ret < 0) {
        HAL_DBG_ERR("dclk_vp%" PRId32 " SetFreq failed: %d\n", vpId, ret);
    }

    return retRate;
}

static bool VOP2_WinDitherUp(uint32_t format)
{
    switch (format) {
    case DRM_FORMAT_RGB565:

        return true;
    default:

        return false;
    }
}

static const char *VOP2_GetPlaneName(int planeId)
{
    switch (planeId) {
    case ROCKCHIP_VOP2_ESMART0:
        return "Esmart0";
    case ROCKCHIP_VOP2_ESMART1:
        return "Esmart1";
    case ROCKCHIP_VOP2_ESMART2:
        return "Esmart2";
    case ROCKCHIP_VOP2_ESMART3:
        return "Esmart3";
    default:
        return "Unknown";
    }
}

/*
 * if adjusted mode update, return true, else return false
 */
static bool VOP2_CrtcModeUpdate(struct CRTC_STATE *pCrtcState)
{
    struct DISPLAY_MODE_INFO *mode = &pCrtcState->adjustedMode;
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    uint32_t hsyncLen = mode->crtcHsyncEnd - mode->crtcHsyncStart;
    uint32_t hdisplay = mode->crtcHdisplay;
    uint32_t htotal = mode->crtcHtotal;
    uint32_t hactSt = mode->crtcHtotal - mode->crtcHsyncStart;
    uint32_t hactEnd = hactSt + hdisplay;
    uint32_t vdisplay = mode->crtcVdisplay;
    uint32_t vtotal = mode->crtcVtotal;
    uint32_t vsyncLen = mode->crtcVsyncEnd - mode->crtcVsyncStart;
    uint32_t vactSt = mode->crtcVtotal - mode->crtcVsyncStart;
    uint32_t vactEnd = vactSt + vdisplay;

    uint32_t htotalSync = htotal << 16 | hsyncLen;
    uint32_t hactiveStEnd = hactSt << 16 | hactEnd;
    uint32_t vtotalSync = vtotal << 16 | vsyncLen;
    uint32_t vactiveStEnd = vactSt << 16 | vactEnd;
    uint32_t crtcClock = mode->crtcClock * 100;

    if (htotalSync != VOP2_Read(&postReg->POST_DSP_HTOTAL_HS_END) ||
        hactiveStEnd != VOP2_Read(&postReg->POST_DSP_HACT_ST_END) ||
        vtotalSync != VOP2_Read(&postReg->POST_DSP_VTOTAL_VS_END) ||
        vactiveStEnd != VOP2_Read(&postReg->POST_DSP_VACT_ST_END) ||
        crtcClock != VOP2_GetDclk(pCrtcState->vpId)) {
        return true;
    }

    return false;
}

static const struct VOP2_WIN_DATA *VOP2_FindWinDataByPhysId(uint8_t physId)
{
    const struct VOP2_WIN_DATA *winData;
    uint32_t i;

    for (i = 0; i < sRK3562Vop.winSize; i++) {
        winData = &sRK3562Vop.win[i];
        if (winData->physId == physId) {
            return winData;
        }
    }

    return NULL;
}

static HAL_Check VOP2_IsAllWinDisabled(uint32_t *winPhyIds)
{
    uint32_t i;

    if (!winPhyIds) {
        return HAL_FALSE;
    }

    for (i = 0; winPhyIds[i] != ROCKCHIP_VOP2_PHY_ID_INVALID; i++) {
        if (HAL_VOP2_GetWinStatus(winPhyIds[i])) {
            return HAL_FALSE;
        }
    }

    return HAL_TRUE;
}

static void VOP2_DisableAllPlanesForCrtc(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_WIN_DATA *winData;
    uint32_t i;
    uint32_t waitDisableWinPhyIds[VOP2_LAYER_MAX] = { ROCKCHIP_VOP2_PHY_ID_INVALID };
    uint32_t waitDisableWinNum = 0;
    uint32_t cfgDone = VOP3_SYS_CTRL_REG_CFG_DONE_SW_GLOBAL_REGDONE_EN_MASK |
                       HAL_BIT(pCrtcState->vpId) | (HAL_BIT(pCrtcState->vpId) << 16);
    HAL_Check status;
    HAL_Status ret;

    for (i = 0; i < pCrtcState->bindingWinNum; i++) {
        winData = VOP2_FindWinDataByPhysId(pCrtcState->bindingWinPhyIds[i]);
        if (winData) {
            if (HAL_VOP2_GetWinStatus(pCrtcState->bindingWinPhyIds[i]) &&
                !HAL_VOP2_DisableWin(pCrtcState->bindingWinPhyIds[i])) {
                waitDisableWinPhyIds[waitDisableWinNum] = pCrtcState->bindingWinPhyIds[i];
                waitDisableWinNum++;
            }
        }
    }

    if (waitDisableWinNum) {
        VOP2_Write(&sVop2SysMir.REG_CFG_DONE, &VOP3_SYS_CTRL->REG_CFG_DONE, cfgDone);
        ret = HAL_ReadxPollTimeoutAtomic(VOP2_IsAllWinDisabled, waitDisableWinPhyIds,
                                         status, status, 0, 500 * 1000);
        if (ret) {
            HAL_DBG_ERR("wait win close timeout\n");
        }
    }
}

static void VOP2_PostConfig(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_VIDEO_PORT_DATA *vpData = &rk3562VopVideoPorts[pCrtcState->vpId];
    struct DISPLAY_MODE_INFO *mode = &pCrtcState->adjustedMode;
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    uint16_t vtotal = mode->crtcVtotal;
    uint16_t hactSt = mode->crtcHtotal - mode->crtcHsyncStart;
    uint16_t vactSt = mode->crtcVtotal - mode->crtcVsyncStart;
    uint16_t hdisplay = mode->crtcHdisplay;
    uint16_t vdisplay = mode->crtcVdisplay;
    uint16_t hsize = hdisplay;
    uint16_t vsize = vdisplay;
    uint16_t hactEnd, vact_end;
    uint32_t val;

    hsize = HAL_ROUND_DOWN(hsize, 2);
    vsize = HAL_ROUND_DOWN(vsize, 2);

    hactSt += 0;
    hactEnd = hactSt + hsize;
    val = hactSt << 16;
    val |= hactEnd;
    VOP2_Write(&postRegMir->POST_DSP_HACT_INFO, &postReg->POST_DSP_HACT_INFO, val);
    vactSt += 0;
    vact_end = vactSt + vsize;
    val = vactSt << 16;
    val |= vact_end;
    VOP2_Write(&postRegMir->POST_DSP_VACT_INFO, &postReg->POST_DSP_VACT_INFO, val);
    val = VOP2_SclCalScale2(vdisplay, vsize) << 16;
    val |= VOP2_SclCalScale2(hdisplay, hsize);
    VOP2_Write(&postRegMir->POST_SCL_FACTOR_YRGB, &postReg->POST_SCL_FACTOR_YRGB, val);
#define POST_HORIZONTAL_SCALEDOWN_EN(x) ((x) << 0)
#define POST_VERTICAL_SCALEDOWN_EN(x)   ((x) << 1)
    VOP2_Write(&postRegMir->POST_SCL_CTRL, &postReg->POST_SCL_CTRL,
               POST_HORIZONTAL_SCALEDOWN_EN(hdisplay != hsize) |
               POST_VERTICAL_SCALEDOWN_EN(vdisplay != vsize));
    if (mode->flags & VIDEO_MODE_FLAG_INTERLACE) {
        uint16_t vactStF1 = vtotal + vactSt + 1;
        uint16_t vactEndF1 = vactStF1 + vsize;

        val = vactStF1 << 16 | vactEndF1;
        VOP2_Write(&postRegMir->POST_DSP_VACT_INFO_F1, &postReg->POST_DSP_VACT_INFO_F1, val);
    }

    /*
     * BCSH[R2Y] -> POST Linebuffer[post scale] -> the background R2Y will be deal by post_dsp_out_r2y
     *
     * POST Linebuffer[post scale] -> ACM[R2Y] -> the background R2Y will be deal by ACM[R2Y]
     */
    if (vpData->feature & VOP_FEATURE_POST_ACM) {
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_RGB_YUV_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_RGB_YUV_MASK, pCrtcState->yuvOverlay);
    } else {
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_RGB_YUV_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_RGB_YUV_MASK,
                       VOP2_IsYuvOutput(pCrtcState->busFormat));
    }
}

static void VOP2_DitherSetup(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_VIDEO_PORT_DATA *vpData = &rk3562VopVideoPorts[pCrtcState->vpId];
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    bool preDitherDownEn = false;

    switch (pCrtcState->busFormat) {
    case MEDIA_BUS_FMT_RGB565_1X16:
    case MEDIA_BUS_FMT_RGB565_2X8_LE:
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_MASK, true);
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_MODE_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_MODE_MASK, RGB888_TO_RGB565);
        preDitherDownEn = true;
        break;
    case MEDIA_BUS_FMT_RGB666_1X18:
    case MEDIA_BUS_FMT_RGB666_1X24_CPADHI:
    case MEDIA_BUS_FMT_RGB666_1X7X3_SPWG:
    case MEDIA_BUS_FMT_RGB666_3X6:
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_MASK, true);
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_MODE_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_MODE_MASK, RGB888_TO_RGB666);
        preDitherDownEn = true;
        break;
    case MEDIA_BUS_FMT_YUYV8_1X16:
    case MEDIA_BUS_FMT_YUV8_1X24:
    case MEDIA_BUS_FMT_UYYVYY8_0_5X24:
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_MASK, false);
        preDitherDownEn = true;
        break;
    case MEDIA_BUS_FMT_YUYV10_1X20:
    case MEDIA_BUS_FMT_YUV10_1X30:
    case MEDIA_BUS_FMT_UYYVYY10_0_5X30:
    case MEDIA_BUS_FMT_RGB101010_1X30:
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_MASK, false);
        preDitherDownEn = false;
        break;
    case MEDIA_BUS_FMT_RGB888_3X8:
    case MEDIA_BUS_FMT_RGB888_DUMMY_4X8:
    case MEDIA_BUS_FMT_RGB888_1X24:
    case MEDIA_BUS_FMT_RGB888_1X7X4_SPWG:
    case MEDIA_BUS_FMT_RGB888_1X7X4_JEIDA:
    default:
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_EN_MASK, false);
        preDitherDownEn = true;
        break;
    }

    if (VOP2_IsYuvOutput(pCrtcState->busFormat) &&
        ((vpData->feature & VOP_FEATURE_POST_FRC_V2) == 0)) {
        preDitherDownEn = false;
    }

    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_PRE_DITHER_DOWN_EN_SHIFT,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_PRE_DITHER_DOWN_EN_MASK, preDitherDownEn);
    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_SEL_SHIFT,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_DITHER_DOWN_SEL_MASK, DITHER_DOWN_ALLEGRO);
}

static void VOP2_PostColorSwap(struct CRTC_STATE *pCrtcState)
{
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    uint32_t outputIf = pCrtcState->outputIf;
    uint32_t dataSwap = 0;

    if (VOP2_IsOutputUvSwap(pCrtcState) || VOP2_IsOutputRbSwap(pCrtcState)) {
        dataSwap = DSP_RB_SWAP;
    }

    if ((OUTPUT_IF_IS_HDMI(outputIf) || OUTPUT_IF_IS_DP(outputIf)) &&
        (pCrtcState->busFormat == MEDIA_BUS_FMT_YUV8_1X24 ||
         pCrtcState->busFormat == MEDIA_BUS_FMT_YUV10_1X30)) {
        dataSwap |= DSP_RG_SWAP;
    }

    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_BG_SWAP_SHIFT,
                   DATA_SWAP_MASK << VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_BG_SWAP_SHIFT,
                   dataSwap);
}

static void VOP2_CrtcSetupOutputMode(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_VIDEO_PORT_DATA *vpData = &rk3562VopVideoPorts[pCrtcState->vpId];
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    uint8_t outMode;

    if ((pCrtcState->outputMode == ROCKCHIP_OUT_MODE_AAAA &&
         !(vpData->feature & VOP_FEATURE_OUTPUT_10BIT)) ||
        pCrtcState->outputIf & VOP_OUTPUT_IF_BT656) {
        outMode = ROCKCHIP_OUT_MODE_P888;
    } else {
        outMode = pCrtcState->outputMode;
    }

    if (outMode == ROCKCHIP_OUT_MODE_YUV422) {
        if (OUTPUT_IF_IS_EDP(pCrtcState->outputIf)) {
            outMode = RK3576_EDP_OUT_MODE_YUV422;
        } else if (OUTPUT_IF_IS_HDMI(pCrtcState->outputIf)) {
            outMode = RK3576_HDMI_OUT_MODE_YUV422;
        } else if (OUTPUT_IF_IS_DP(pCrtcState->outputIf)) {
            outMode = RK3588_DP_OUT_MODE_YUV422;
        }
    }

    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_MODE_SHIFT,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_OUT_MODE_MASK, outMode);
}

static void VOP2_CrtcCfgUpdate(struct CRTC_STATE *pCrtcState)
{
    struct VOP3_OVERLAY_PORT_REG *overlayPortReg = VOP2_GetOverlayPortReg(pCrtcState->vpId);
    struct VOP3_OVERLAY_PORT_REG *overlayPortRegMir = VOP2_GetOverlayPortRegMir(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(pCrtcState->vpId);
    struct VOP3_POST0_CTRL_REG *postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    uint32_t val;
    uint32_t r, g, b;

    VOP2_CrtcSetupOutputMode(pCrtcState);

    VOP2_PostColorSwap(pCrtcState);

    VOP2_DitherSetup(pCrtcState);

    VOP2_MaskWrite(&overlayPortRegMir->CTRL, &overlayPortReg->CTRL,
                   VOP3_OVERLAY_PORT_CTRL_OVERLAY_MODE_SHIFT,
                   VOP3_OVERLAY_PORT_CTRL_OVERLAY_MODE_MASK, pCrtcState->yuvOverlay);
    /*
     * userspace specified background.
     */
    if (pCrtcState->background) {
        r = (pCrtcState->background & 0xff0000) >> 16;
        g = (pCrtcState->background & 0xff00) >> 8;
        b = (pCrtcState->background & 0xff);
        r <<= 2;
        g <<= 2;
        b <<= 2;
        val = (r << 20) | (g << 10) | b;
    } else {
        if (pCrtcState->yuvOverlay) {
            val = 0x20010200;
        } else {
            val = 0;
        }
    }
    VOP2_Write(&postRegMir->POST_DSP_BG, &postReg->POST_DSP_BG, val);
}

static HAL_Status VOP2_CrtcVblankEnable(uint8_t vpId)
{
    __IO uint32_t *reg;

    if (vpId >= sRK3562Vop.nrVps) {
        return HAL_INVAL;
    }

    reg = (__IO uint32_t *)((uintptr_t)&VOP3_SYS_CTRL->PORT0_INTR_CLR + vpId * 0x10);
    VOP2_MaskWrite(NULL, reg,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_FS_FIELD_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_FS_FIELD_MASK, 1);

    reg = (__IO uint32_t *)((uintptr_t)&VOP3_SYS_CTRL->PORT0_INTR_EN + vpId * 0x10);
    VOP2_MaskWrite(NULL, reg,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_FIELD_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_FIELD_MASK, 1);

    return HAL_OK;
}

static void VOP2_DspHoldValidIrqEnable(struct CRTC_STATE *pCrtcState)
{
    if (pCrtcState->vpId == 0) {
        VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->PORT0_INTR_CLR,
                       VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_DSP_HOLD_VALID_SHIFT,
                       VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_DSP_HOLD_VALID_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.PORT0_INTR_EN, &VOP3_SYS_CTRL->PORT0_INTR_EN,
                       VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_DSP_HOLD_VALID_SHIFT,
                       VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_DSP_HOLD_VALID_MASK, 1);
    }
}

static void VOP2_DspHoldValidIrqDisable(struct CRTC_STATE *pCrtcState)
{
    if (pCrtcState->vpId == 0) {
        VOP2_MaskWrite(&sVop2SysMir.PORT0_INTR_EN, &VOP3_SYS_CTRL->PORT0_INTR_EN,
                       VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_DSP_HOLD_VALID_SHIFT,
                       VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_DSP_HOLD_VALID_MASK, 0);
    }
}

static bool VOP3_ScaleUpFacCheck(uint32_t src, uint32_t dst, uint32_t fac, bool isHor)
{
    if (isHor) {
        return VOP3_COMMON_HOR_SCL_FAC_CHECK(src, dst, fac);
    }

    return VOP2_COMMON_SCL_FAC_CHECK(src, dst, fac);
}

static uint16_t VOP3_ScaleFactor(eVOP2_scaleMode mode, uint32_t src, uint32_t dst, bool isHor)
{
    uint32_t fac = 0;
    int i = 0;

    if (mode == SCALE_NONE) {
        return 0;
    }

    /*
     * A workaround to avoid zero div.
     */
    if ((dst == 1) || (src == 1)) {
        dst = dst + 1;
        src = src + 1;
    }

    if (mode == SCALE_DOWN) {
        fac = VOP2_BILI_SCL_DN(src, dst);
        for (i = 0; i < 100; i++) {
            if (VOP2_BILI_SCL_FAC_CHECK(src, dst, fac)) {
                break;
            }
            fac -= 1;
            HAL_DBG("down fac cali: src:%" PRId32 ", dst:%" PRId32 ", fac:%" PRId32 "\n", src, dst, fac);
        }
    } else {
        fac = VOP2_COMMON_SCL(src, dst);
        for (i = 0; i < 100; i++) {
            if (VOP3_ScaleUpFacCheck(src, dst, fac, isHor)) {
                break;
            }
            fac -= 1;
            HAL_DBG("up fac cali:  src:%" PRId32 ", dst:%" PRId32 ", fac:%" PRId32 "\n", src, dst, fac);
        }
    }

    return fac;
}

static void VOP2_SetupScale(struct PLANE_STATE *pPlaneState, struct CRTC_STATE *pCrtcState,
                            uint32_t srcW, uint32_t srcH,
                            uint32_t dstW, uint32_t dstH)
{
    const struct VOP2_WIN_DATA *winData = &rk3562VopWinData[pPlaneState->winId];
    struct VOP3_ESMART_REG *esmartReg, *esmartRegMir;
    uint16_t yrgbHorSclMode, yrgbVerSclMode;
    uint16_t hsclFilterMode, vsclFilterMode;
    uint8_t xgt2 = 0, xgt4 = 0;
    uint8_t ygt2 = 0, ygt4 = 0;
    uint32_t xfac = 0, yfac = 0;
    bool xgtEn = false, xavgEn = false;

    if (VOP2_IsClusterWin(pPlaneState->physId)) {
        if (srcW >= (8 * dstW)) {
            xgt4 = 1;
            srcW >>= 2;
        } else if (srcW >= (4 * dstW)) {
            xgt2 = 1;
            srcW >>= 1;
        }
    } else {
        if (srcW >= (4 * dstW)) {
            xgt4 = 1;
            srcW >>= 2;
        } else if (srcW >= (2 * dstW)) {
            xgt2 = 1;
            srcW >>= 1;
        }
    }

    if (winData->vsdFilterMode == VOP2_SCALE_DOWN_ZME) {
        if (srcH >= (8 * dstH)) {
            ygt4 = 1;
            srcH >>= 2;
        } else if (srcH >= (4 * dstH)) {
            ygt2 = 1;
            srcH >>= 1;
        }
    } else {
        if (srcH >= (4 * dstH)) {
            ygt4 = 1;
            srcH >>= 2;
        } else if (srcH >= (2 * dstH)) {
            ygt2 = 1;
            srcH >>= 1;
        }
    }

    yrgbHorSclMode = VOP2_GetSclMode(srcW, dstW);
    yrgbVerSclMode = VOP2_GetSclMode(srcH, dstH);

    if (yrgbHorSclMode == SCALE_DOWN || yrgbVerSclMode == SCALE_DOWN) {
        pCrtcState->hasScaleDownLayer = true;
    }

    if (yrgbHorSclMode == SCALE_UP) {
        hsclFilterMode = winData->hsuFilterMode;
    } else {
        hsclFilterMode = winData->hsdFilterMode;
    }

    if (yrgbVerSclMode == SCALE_UP) {
        vsclFilterMode = winData->vsuFilterMode;
    } else {
        vsclFilterMode = winData->vsdFilterMode;
    }

    xfac = VOP3_ScaleFactor(yrgbHorSclMode, srcW, dstW, true);
    yfac = VOP3_ScaleFactor(yrgbVerSclMode, srcH, dstH, false);

    if (winData->hsdPreFilterMode == VOP3_PRE_SCALE_DOWN_AVG) {
        xavgEn = xgt2 || xgt4;
    } else {
        xgtEn = xgt2 || xgt4;
    }

    esmartReg = VOP2_GetEsmartReg(pPlaneState->physId);
    esmartRegMir = VOP2_GetEsmartRegMir(pPlaneState->physId);

    VOP2_Write(&esmartRegMir->REGION0_SCL_FACTOR_YRGB,
               &esmartReg->REGION0_SCL_FACTOR_YRGB,
               yfac << 16 | xfac);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL,
                   &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XGT_EN_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XGT_EN_MASK, xgtEn);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL,
                   &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XAVG_EN_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XAVG_EN_MASK, xavgEn);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL,
                   &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XPRE_SCL_MODE_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_XPRE_SCL_MODE_MASK, xgt2 ? 0 : 1);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL,
                   &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_YRGB_2GT_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_YRGB_2GT_MASK, ygt2);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL,
                   &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_YRGB_4GT_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_YRGB_4GT_MASK, ygt4);
    VOP2_MaskWrite(&esmartRegMir->REGION0_SCL_CTRL,
                   &esmartReg->REGION0_SCL_CTRL,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_XSU_EN_SHIFT,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_XSU_EN_MASK |
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_XSD_EN_MASK, yrgbHorSclMode);
    VOP2_MaskWrite(&esmartRegMir->REGION0_SCL_CTRL,
                   &esmartReg->REGION0_SCL_CTRL,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_YSU_EN_SHIFT,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_YSU_EN_MASK |
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_YSD_EN_MASK, yrgbVerSclMode);
    VOP2_MaskWrite(&esmartRegMir->REGION0_SCL_CTRL,
                   &esmartReg->REGION0_SCL_CTRL,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_XSCL_MODE_SHIFT,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_XSCL_MODE_MASK, hsclFilterMode);
    VOP2_MaskWrite(&esmartRegMir->REGION0_SCL_CTRL,
                   &esmartReg->REGION0_SCL_CTRL,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_YSCL_MODE_SHIFT,
                   VOP3_ESMART_REGION0_SCL_CTRL_REGION0_YRGB_YSCL_MODE_MASK, vsclFilterMode);
}

static void VOP2_SetWinVpId(struct PLANE_STATE *pPlaneState, struct CRTC_STATE *pCrtcState)
{
    switch (pPlaneState->physId) {
    case ROCKCHIP_VOP2_ESMART0:
        VOP2_MaskWrite(NULL,
                       &VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART0_PORT_SEL_SHIFT,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART0_PORT_SEL_MASK, pCrtcState->vpId);
        break;
    case ROCKCHIP_VOP2_ESMART1:
        VOP2_MaskWrite(NULL,
                       &VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART1_PORT_SEL_SHIFT,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART1_PORT_SEL_MASK, pCrtcState->vpId);
        break;
    case ROCKCHIP_VOP2_ESMART2:
        VOP2_MaskWrite(NULL,
                       &VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART2_PORT_SEL_SHIFT,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART2_PORT_SEL_MASK, pCrtcState->vpId);
        break;
    case ROCKCHIP_VOP2_ESMART3:
        VOP2_MaskWrite(NULL,
                       &VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART3_PORT_SEL_SHIFT,
                       VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART3_PORT_SEL_MASK, pCrtcState->vpId);
        break;
    }
}

static void VOP2_SetWinDly(struct PLANE_STATE *pPlaneState)
{
    switch (pPlaneState->physId) {
    case ROCKCHIP_VOP2_ESMART0:
        VOP2_MaskWrite(&sVop2OverlaySystemMir.ESMART0_CTRL,
                       &VOP3_OVERLAY_SYSTEM->ESMART0_CTRL,
                       VOP3_OVERLAY_SYSTEM_ESMART0_CTRL_ESMART_DLY_NUM_SHIFT,
                       VOP3_OVERLAY_SYSTEM_ESMART0_CTRL_ESMART_DLY_NUM_MASK, 0);
        break;
    case ROCKCHIP_VOP2_ESMART1:
        VOP2_MaskWrite(&sVop2OverlaySystemMir.ESMART1_CTRL,
                       &VOP3_OVERLAY_SYSTEM->ESMART1_CTRL,
                       VOP3_OVERLAY_SYSTEM_ESMART1_CTRL_ESMART_DLY_NUM_SHIFT,
                       VOP3_OVERLAY_SYSTEM_ESMART1_CTRL_ESMART_DLY_NUM_MASK, 0);
        break;
    case ROCKCHIP_VOP2_ESMART2:
        VOP2_MaskWrite(&sVop2OverlaySystemMir.ESMART2_CTRL,
                       &VOP3_OVERLAY_SYSTEM->ESMART2_CTRL,
                       VOP3_OVERLAY_SYSTEM_ESMART2_CTRL_ESMART_DLY_NUM_SHIFT,
                       VOP3_OVERLAY_SYSTEM_ESMART2_CTRL_ESMART_DLY_NUM_MASK, 0);
        break;
    case ROCKCHIP_VOP2_ESMART3:
        VOP2_MaskWrite(&sVop2OverlaySystemMir.ESMART3_CTRL,
                       &VOP3_OVERLAY_SYSTEM->ESMART3_CTRL,
                       VOP3_OVERLAY_SYSTEM_ESMART3_CTRL_ESMART_DLY_NUM_SHIFT,
                       VOP3_OVERLAY_SYSTEM_ESMART3_CTRL_ESMART_DLY_NUM_MASK, 0);
        break;
    }
}

static int VOP2_SetSmartWin(struct PLANE_STATE *pPlaneState, struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_WIN_DATA *winData = &rk3562VopWinData[pPlaneState->winId];
    struct DISPLAY_MODE_INFO *adjustedMode = &pCrtcState->adjustedMode;
    struct WIN_RECT *src = &pPlaneState->src;
    struct WIN_RECT *dst = &pPlaneState->dst;
    struct VOP3_ESMART_REG *esmartReg = VOP2_GetEsmartReg(pPlaneState->physId);
    struct VOP3_ESMART_REG *esmartRegMir = VOP2_GetEsmartRegMir(pPlaneState->physId);
    int actualW, actualH, dspW, dspH;
    uint32_t actInfo, dspInfo, dspSt, dspStx, dspSty;
    bool ditherUp;

    actualW = VOP2_RectWidth(src) >> 16;
    actualH = VOP2_RectHeight(src) >> 16;

    dspW = VOP2_RectWidth(dst);
    if (dst->x1 + dspW > (int)adjustedMode->crtcHdisplay) {
        HAL_DBG_WRN("vp%d %s dest->x1[%d] + dspW[%d] exceed mode hdisplay[%d]\n",
                    pCrtcState->vpId, VOP2_GetPlaneName(pPlaneState->physId),
                    dst->x1, dspW, adjustedMode->hdisplay);
        dspW = (int)adjustedMode->hdisplay - dst->x1;
        if (dspW < 4) {
            dspW = 4;
        }
        actualW = dspW * actualW / VOP2_RectWidth(dst);
    }
    dspH = VOP2_RectHeight(dst);
    if (dst->y1 + dspH > (int)adjustedMode->crtcVdisplay) {
        HAL_DBG_WRN("vp%d %s dest->y1[%d] + dspH[%d] exceed mode vdisplay[%d]\n",
                    pCrtcState->vpId, VOP2_GetPlaneName(pPlaneState->physId),
                    dst->y1, dspH, adjustedMode->vdisplay);
        dspH = (int)adjustedMode->vdisplay - dst->y1;
        if (dspH < 4) {
            dspH = 4;
        }
        actualH = dspH * actualH / VOP2_RectHeight(dst);
    }

    actInfo = (actualH - 1) << 16;
    actInfo |= (actualW - 1) & 0xffff;

    dspInfo = (dspH - 1) << 16;
    dspInfo |= (dspW - 1) & 0xffff;

    dspStx = dst->x1;
    dspSty = dst->y1;
    dspSt = dspSty << 16 | (dspStx & 0xffff);

    HAL_DBG("vp%d update %s[%dx%d->%dx%d@(%" PRId32 ", %" PRId32 ")] fmt[0x%08" PRIx32 "] addr[0x%08" PRIxPTR "]\n",
            pCrtcState->vpId, VOP2_GetPlaneName(pPlaneState->physId),
            actualW, actualH, dspW, dspH,
            dspStx, dspSty,
            pPlaneState->format, pPlaneState->yrgbMst);

    VOP2_MaskWrite(&esmartRegMir->CTRL1, &esmartReg->CTRL1,
                   VOP3_ESMART_CTRL1_ESMART_YRGB_RID_SHIFT,
                   VOP3_ESMART_CTRL1_ESMART_YRGB_RID_MASK, winData->axiYrgbId);
    VOP2_MaskWrite(&esmartRegMir->CTRL1, &esmartReg->CTRL1,
                   VOP3_ESMART_CTRL1_ESMART_CBCR_RID_SHIFT,
                   VOP3_ESMART_CTRL1_ESMART_CBCR_RID_MASK, winData->axiUvId);

    VOP2_MaskWrite(&esmartRegMir->CTRL0, &esmartReg->CTRL0,
                   VOP3_ESMART_CTRL0_ESMART_SCL_NUM_SHIFT,
                   VOP3_ESMART_CTRL0_ESMART_SCL_NUM_MASK, pPlaneState->scaleEngineNum);

    /* Only esmart win0 and cluster win0 need to enter config vp id and win dly num */
    VOP2_SetWinVpId(pPlaneState, pCrtcState);
    VOP2_SetWinDly(pPlaneState);

    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_DATA_FMT_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_DATA_FMT_MASK, pPlaneState->format);
    VOP2_Write(&esmartRegMir->REGION0_MST_YRGB, &esmartReg->REGION0_MST_YRGB, pPlaneState->yrgbMst);
    VOP2_MaskWrite(&esmartRegMir->REGION0_VIR, &esmartReg->REGION0_VIR,
                   VOP3_ESMART_REGION0_VIR_REGION0_VIR_STRIDE_SHIFT,
                   VOP3_ESMART_REGION0_VIR_REGION0_VIR_STRIDE_MASK, pPlaneState->stride);
    if (pPlaneState->isYuv) {
        VOP2_Write(&esmartRegMir->REGION0_MST_CBCR, &esmartReg->REGION0_MST_CBCR, pPlaneState->uvMst);
        VOP2_MaskWrite(&esmartRegMir->REGION0_VIR, &esmartReg->REGION0_VIR,
                       VOP3_ESMART_REGION0_VIR_REGION0_VIR_STRIDE_UV_SHIFT,
                       VOP3_ESMART_REGION0_VIR_REGION0_VIR_STRIDE_UV_MASK,
                       pPlaneState->stride | pPlaneState->uvStride);
    }

    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_RB_SWAP_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_RB_SWAP_MASK, pPlaneState->rbSwap);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_UV_SWAP_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_UV_SWAP_MASK, pPlaneState->uvSwap);

    VOP2_SetupScale(pPlaneState, pCrtcState, actualW, actualH, dspW, dspH);

    VOP2_Write(&esmartRegMir->REGION0_ACT_INFO, &esmartReg->REGION0_ACT_INFO, actInfo);
    VOP2_Write(&esmartRegMir->REGION0_DSP_INFO, &esmartReg->REGION0_DSP_INFO, dspInfo);
    VOP2_Write(&esmartRegMir->REGION0_DSP_OFFSET, &esmartReg->REGION0_DSP_OFFSET, dspSt);

    VOP2_MaskWrite(&esmartRegMir->CTRL0, &esmartReg->CTRL0,
                   VOP3_ESMART_CTRL0_ESMART_RGB2YUV_EN_SHIFT,
                   VOP3_ESMART_CTRL0_ESMART_RGB2YUV_EN_MASK, pPlaneState->r2yEn);
    VOP2_MaskWrite(&esmartRegMir->CTRL0, &esmartReg->CTRL0,
                   VOP3_ESMART_CTRL0_ESMART_YUV2RGB_EN_SHIFT,
                   VOP3_ESMART_CTRL0_ESMART_YUV2RGB_EN_MASK, pPlaneState->y2rEn);
    VOP2_MaskWrite(&esmartRegMir->CTRL0, &esmartReg->CTRL0,
                   VOP3_ESMART_CTRL0_ESMART_CSC_MODE_SHIFT,
                   VOP3_ESMART_CTRL0_ESMART_CSC_MODE_MASK, pPlaneState->cscMode);

    ditherUp = VOP2_WinDitherUp(pPlaneState->format);
    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_DITHER_UP_EN_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_DITHER_UP_EN_MASK, ditherUp);

    VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_SHIFT,
                   VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_MASK, true);

    return HAL_OK;
}

static uint32_t VOP2_GetIntrFlags(uint32_t intrStatus)
{
    uint32_t flags = 0;

    if (intrStatus & VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_MASK) {
        flags |= FS_INTR;
    }

    if (intrStatus & VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_POST_BUF_EMPTY_MASK) {
        flags |= POST_BUF_EMPTY_INTR;
    }

    if (intrStatus & VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_FIELD_MASK) {
        flags |= FS_FIELD_INTR;
    }

    if (intrStatus & VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_DSP_HOLD_VALID_MASK) {
        flags |= DSP_HOLD_VALID_INTR;
    }

    return flags;
}

/** @} */

/** @defgroup VOP2_Public_Definition Public Definition
 *  @{
 */
/********************* Public Function Definition ****************************/

/**
 * @brief  Get VOP2 platform data.
 * @param  pVop2Data: VOP2 platform data structure.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_GetPlatformData(struct VOP2_DATA *pVop2Data)
{
    HAL_ASSERT(pVop2Data != NULL);

    memcpy(pVop2Data, &sRK3562Vop, sizeof(struct VOP2_DATA));

    return HAL_OK;
}

/**
 * @brief  Backup VOP2 regs and setup base configurations.
 * @param  pCrtcState: Crtc state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_Init(void)
{
    VOP2_RegsBackup();

    VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->LUT_PORT_SEL,
                   VOP3_SYS_CTRL_LUT_PORT_SEL_ESMART_LB_MODE_SHIFT,
                   VOP3_SYS_CTRL_LUT_PORT_SEL_ESMART_LB_MODE_MASK, VOP3_ESMART_2K_2K_2K_2K_MODE);

    VOP2_MaskWrite(&sVop2SysMir.REG_CFG_DONE, &VOP3_SYS_CTRL->REG_CFG_DONE,
                   VOP3_SYS_CTRL_REG_CFG_DONE_SW_GLOBAL_REGDONE_EN_SHIFT,
                   VOP3_SYS_CTRL_REG_CFG_DONE_SW_GLOBAL_REGDONE_EN_MASK, 1);
    /*
     * Disable auto gating, this is a workaround to
     * avoid display image shift when a window enabled.
     */
    VOP2_MaskWrite(&sVop2SysMir.AUTO_GATING_CTRL_IMD, &VOP3_SYS_CTRL->AUTO_GATING_CTRL_IMD,
                   VOP3_SYS_CTRL_AUTO_GATING_CTRL_IMD_AUTO_GATING_EN_SHIFT,
                   VOP3_SYS_CTRL_AUTO_GATING_CTRL_IMD_AUTO_GATING_EN_MASK, 0);

    VOP2_MaskWrite(&sVop2SysMir.AUTO_GATING_CTRL_IMD, &VOP3_SYS_CTRL->AUTO_GATING_CTRL_IMD,
                   VOP3_SYS_CTRL_AUTO_GATING_CTRL_IMD_ACLK_AUTO_GATING_SHIFT,
                   VOP3_SYS_CTRL_AUTO_GATING_CTRL_IMD_ACLK_AUTO_GATING_MASK, 0);

    VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_POL, &VOP3_SYS_CTRL->DSP_INFACE_POL,
                   VOP3_SYS_CTRL_DSP_INFACE_POL_REGDONE_IMD_EN_SHIFT,
                   VOP3_SYS_CTRL_DSP_INFACE_POL_REGDONE_IMD_EN_MASK, 1);

    /* Enable axi irqs */
    VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->INTR_CLR,
                   VOP3_SYS_CTRL_INTR_CLR_INTR_CLR_BUS_ERROR_SHIFT,
                   VOP3_SYS_CTRL_INTR_CLR_INTR_CLR_BUS_ERROR_MASK, 1);
    VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->INTR_EN,
                   VOP3_SYS_CTRL_INTR_EN_INTR_EN_BUS0_ERROR_SHIFT,
                   VOP3_SYS_CTRL_INTR_EN_INTR_EN_BUS0_ERROR_MASK, 1);

    VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->PORT0_INTR_CLR,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_POST_BUF_EMPTY_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_POST_BUF_EMPTY_MASK, 1);
    VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->PORT0_INTR_EN,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_POST_BUF_EMPTY_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_POST_BUF_EMPTY_MASK, 1);

    return HAL_OK;
}

/**
 * @brief  Setup VOP2 video port delay configurations.
 * @param  pCrtcState: Crtc state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_SetupDlyForVp(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_VIDEO_PORT_DATA *vpData;
    struct DISPLAY_MODE_INFO *mode;
    struct VOP3_OVERLAY_PORT_REG *overlayPortReg, *overlayPortRegMir;
    struct VOP3_POST0_CTRL_REG *postReg, *postRegMir;
    uint32_t bgDly = 0x0;
    uint32_t preScanDly;
    uint16_t hsyncLen;
    uint16_t hdisplay;

    HAL_ASSERT(pCrtcState != NULL);

    vpData = &rk3562VopVideoPorts[pCrtcState->vpId];
    mode = &pCrtcState->adjustedMode;
    overlayPortReg = VOP2_GetOverlayPortReg(pCrtcState->vpId);
    overlayPortRegMir = VOP2_GetOverlayPortRegMir(pCrtcState->vpId);
    postReg = VOP2_GetPostReg(pCrtcState->vpId);
    postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    hsyncLen = mode->crtcHsyncEnd - mode->crtcHsyncStart;
    hdisplay = mode->crtcHdisplay;

    bgDly = vpData->winDly + vpData->layerMixDly + vpData->hdrMixDly;

    /* hdisplay must roundup as 2 pixel */
    preScanDly = bgDly + (HAL_ROUND_UP(hdisplay, 2) >> 1) - 1;
    /**
     * pre_scan_hblank minimum value is 8, otherwise the win reset signal will
     * lead to first line data be zero.
     */
    preScanDly = (preScanDly << 16) | (hsyncLen < 8 ? 8 : hsyncLen);

    VOP2_MaskWrite(&overlayPortRegMir->BG_MIX_CTRL, &overlayPortReg->BG_MIX_CTRL,
                   VOP3_OVERLAY_PORT_BG_MIX_CTRL_BG_DLY_NUM_SHIFT,
                   VOP3_OVERLAY_PORT_BG_MIX_CTRL_BG_DLY_NUM_MASK, bgDly);
    VOP2_Write(&postRegMir->POST_PRE_SCAN_HTIMING, &postReg->POST_PRE_SCAN_HTIMING, preScanDly);

    return HAL_OK;
}

/**
 * @brief  Enable VOP2 atomically.
 * @param  pCrtcState: Crtc state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_AtomicEnable(struct CRTC_STATE *pCrtcState)
{
    const struct VOP2_VIDEO_PORT_DATA *vpData;
    struct DISPLAY_MODE_INFO *mode;
    struct VOP3_POST0_CTRL_REG *postReg, *postRegMir;
    uint32_t cfgDone;
    uint32_t hsyncLen, hdisplay, htotal, hactSt, hactEnd;
    uint32_t vdisplay, vtotal, vsyncLen, vactSt, vactEnd;
    uint32_t dclkRate;
    uint32_t val;
    uint32_t ret;
    bool interlaced;
    bool ycSwap;

    HAL_ASSERT(pCrtcState != NULL);

    vpData = &rk3562VopVideoPorts[pCrtcState->vpId];
    mode = &pCrtcState->adjustedMode;
    postReg = VOP2_GetPostReg(pCrtcState->vpId);
    postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);
    cfgDone = VOP3_SYS_CTRL_REG_CFG_DONE_SW_GLOBAL_REGDONE_EN_MASK |
              HAL_BIT(pCrtcState->vpId) | (HAL_BIT(pCrtcState->vpId) << 16);
    hsyncLen = mode->crtcHsyncEnd - mode->crtcHsyncStart;
    hdisplay = mode->crtcHdisplay;
    htotal = mode->crtcHtotal;
    hactSt = mode->crtcHtotal - mode->crtcHsyncStart;
    hactEnd = hactSt + hdisplay;
    vdisplay = mode->crtcVdisplay;
    vtotal = mode->crtcVtotal;
    vsyncLen = mode->crtcVsyncEnd - mode->crtcVsyncStart;
    vactSt = mode->crtcVtotal - mode->crtcVsyncStart;
    vactEnd = vactSt + vdisplay;
    dclkRate = mode->crtcClock;
    interlaced = !!(mode->flags & VIDEO_MODE_FLAG_INTERLACE);

    HAL_DBG("Update mode to %" PRId32 "x%d%s%d, type: %" PRId32 "(if:%" PRIx64 ") for vp%d dclk: %" PRId32 "\n",
            hdisplay, mode->vdisplay, interlaced ? "i" : "p",
            mode->vrefresh, pCrtcState->outputType, pCrtcState->outputIf,
            pCrtcState->vpId, mode->crtcClock * 1000);

    pCrtcState->vdisplay = (int)vdisplay;
    pCrtcState->modeUpdate = VOP2_CrtcModeUpdate(pCrtcState);
    if (pCrtcState->modeUpdate) {
        VOP2_DisableAllPlanesForCrtc(pCrtcState);
    }

    val = (mode->flags & VIDEO_MODE_FLAG_NHSYNC) ? 0 : HAL_BIT(HSYNC_POSITIVE);
    val |= (mode->flags & VIDEO_MODE_FLAG_NVSYNC) ? 0 : HAL_BIT(VSYNC_POSITIVE);

    if (pCrtcState->outputIf & VOP_OUTPUT_IF_RGB) {
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_MASK, pCrtcState->vpId);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_POL, &VOP3_SYS_CTRL->DSP_INFACE_POL,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_HSYNC_POL_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_HSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_VSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_DEN_POL_MASK, val);
    }

    if (pCrtcState->outputIf & VOP_OUTPUT_IF_BT1120) {
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_BT1120_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_BT1120_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_MASK, pCrtcState->vpId);
        ycSwap = VOP2_IsOutputYcSwap(pCrtcState->busFormat);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_CTRL, &VOP3_SYS_CTRL->DSP_INFACE_CTRL,
                       VOP3_SYS_CTRL_DSP_INFACE_CTRL_BT1120_YC_SWAP_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_CTRL_BT1120_YC_SWAP_MASK, ycSwap);
    }

    if (pCrtcState->outputIf & VOP_OUTPUT_IF_BT656) {
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_BT656_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_BT656_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_RGB_INFACE_MUX_MASK, pCrtcState->vpId);
        ycSwap = VOP2_IsOutputYcSwap(pCrtcState->busFormat);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_CTRL, &VOP3_SYS_CTRL->DSP_INFACE_CTRL,
                       VOP3_SYS_CTRL_DSP_INFACE_CTRL_BT656_YC_SWAP_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_CTRL_BT656_YC_SWAP_MASK, ycSwap);
    }

    if (pCrtcState->outputIf & VOP_OUTPUT_IF_LVDS0) {
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_LVDS_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_LVDS_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_LVDS_INFACE_MUX_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_LVDS_INFACE_MUX_MASK, pCrtcState->vpId);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_POL, &VOP3_SYS_CTRL->DSP_INFACE_POL,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_HSYNC_POL_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_HSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_VSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_RGB_LVDS_DEN_POL_MASK, val);
    }

    if (pCrtcState->outputIf & VOP_OUTPUT_IF_MIPI0) {
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_MIPI_OUT_EN_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_MIPI_OUT_EN_MASK, 1);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_EN, &VOP3_SYS_CTRL->DSP_INFACE_EN,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_MIPI_INFACE_MUX_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_EN_MIPI_INFACE_MUX_MASK, pCrtcState->vpId);
        VOP2_MaskWrite(&sVop2SysMir.DSP_INFACE_POL, &VOP3_SYS_CTRL->DSP_INFACE_POL,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_MIPI_HSYNC_POL_SHIFT,
                       VOP3_SYS_CTRL_DSP_INFACE_POL_MIPI_HSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_MIPI_VSYNC_POL_MASK |
                       VOP3_SYS_CTRL_DSP_INFACE_POL_MIPI_DEN_POL_MASK, val);
    }

    VOP2_Write(&postRegMir->POST_DSP_HTOTAL_HS_END, &postReg->POST_DSP_HTOTAL_HS_END,
               (htotal << 16) | hsyncLen);
    val = hactSt << 16;
    val |= hactEnd;
    VOP2_Write(&postRegMir->POST_DSP_HACT_ST_END, &postReg->POST_DSP_HACT_ST_END, val);
    val = vactSt << 16;
    val |= vactEnd;
    VOP2_Write(&postRegMir->POST_DSP_VACT_ST_END, &postReg->POST_DSP_VACT_ST_END, val);

    if (mode->flags & VIDEO_MODE_FLAG_INTERLACE) {
        uint16_t vactStF1 = vtotal + vactSt + 1;
        uint16_t vactEndF1 = vactStF1 + vdisplay;

        val = vactStF1 << 16 | vactEndF1;
        VOP2_Write(&postRegMir->POST_DSP_VACT_ST_END_F1, &postReg->POST_DSP_VACT_ST_END_F1, val);

        val = vtotal << 16 | (vtotal + vsyncLen);
        VOP2_Write(&postRegMir->POST_DSP_VS_ST_END_F1, &postReg->POST_DSP_VS_ST_END_F1, val);

        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_INTERLACE_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_INTERLACE_MASK, 1);
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_FILED_POL_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_FILED_POL_MASK, 1);
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_P2I_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_P2I_EN_MASK, 1);
        vtotal += vtotal + 1;
    } else {
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_INTERLACE_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_INTERLACE_MASK, 0);
        VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_P2I_EN_SHIFT,
                       VOP3_POST0_CTRL_POST_DSP_CTRL_DSP_P2I_EN_MASK, 0);
    }

    VOP2_Write(&postRegMir->POST_DSP_VTOTAL_VS_END, &postReg->POST_DSP_VTOTAL_VS_END,
               (vtotal << 16) | vsyncLen);

    VOP2_EnableDclk(pCrtcState->vpId);
    ret = VOP2_SetDclk(pCrtcState->vpId, dclkRate * 1000);
    HAL_DBG("set dclk_vp%d to %" PRId32 ", get %" PRId32 "\n", pCrtcState->vpId, dclkRate * 1000, ret);

    if (vpData->feature & VOP_FEATURE_OVERSCAN) {
        VOP2_PostConfig(pCrtcState);
    }

    HAL_VOP2_SetupDlyForVp(pCrtcState);

    VOP2_CrtcCfgUpdate(pCrtcState);

    VOP2_Write(&sVop2SysMir.REG_CFG_DONE, &VOP3_SYS_CTRL->REG_CFG_DONE, cfgDone);

    /*
     * when clear standby bits, it will take effect immediately,
     * This means the vp will start scan out immediately with
     * the timing it been configured before.
     * So we must make sure release standby after the display
     * timing is correctly configured.
     * This is important when switch resolution, such as
     * 4K-->720P:
     * if we release standby before 720P timing is configured,
     * the VP will start scan out immediately with 4K timing,
     * when we switch dclk to 74.25MHZ, VP timing is still 4K,
     * so VP scan out with 4K timing at 74.25MHZ dclk, this is
     * very slow, than this will trigger vblank timeout.
     *
     */
    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_SHIFT,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_MASK, 0);

    VOP2_CrtcVblankEnable(pCrtcState->vpId);

    return HAL_OK;
}

/**
 * @brief  Disable VOP2 atomically.
 * @param  pCrtcState: Crtc state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_AtomicDisable(struct CRTC_STATE *pCrtcState)
{
    struct VOP3_POST0_CTRL_REG *postReg, *postRegMir;

    HAL_ASSERT(pCrtcState != NULL);

    postReg = VOP2_GetPostReg(pCrtcState->vpId);
    postRegMir = VOP2_GetPostRegMir(pCrtcState->vpId);

    HAL_DBG("Crtc atomic disable vp%d\n", pCrtcState->vpId);

    VOP2_DisableAllPlanesForCrtc(pCrtcState);

    /*
     * Vop standby will take effect at end of current frame,
     * if dsp hold valid irq happen, it means standby complete.
     *
     * we must wait standby complete when we want to disable aclk,
     * if not, memory bus maybe dead.
     */
    VOP2_DspHoldValidIrqEnable(pCrtcState);

    VOP2_MaskWrite(&postRegMir->POST_DSP_CTRL, &postReg->POST_DSP_CTRL,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_SHIFT,
                   VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_MASK, 0);

    VOP2_DspHoldValidIrqDisable(pCrtcState);

    VOP2_DisableDclk(pCrtcState->vpId);

    return HAL_OK;
}

/**
 * @brief  Update VOP2 win configurations atomically.
 * @param  pCrtcState: Crtc state sturcture.
 * @param  pPlaneState: Plane state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_AtomicUpdateWin(struct CRTC_STATE *pCrtcState, struct PLANE_STATE *pPlaneState)
{
    int ret;

    HAL_ASSERT(pCrtcState != NULL);
    HAL_ASSERT(pPlaneState != NULL);

    ret = VOP2_SetSmartWin(pPlaneState, pCrtcState);
    if (ret) {
        HAL_DBG_ERR("failed to set win: %s\n", VOP2_GetPlaneName(pPlaneState->physId));

        return HAL_INVAL;
    }

    HAL_DBG("VOP VP%d enable %s[%dx%d->%dx%d@%dx%d] fmt[%" PRId32 "] addr[0x%" PRIxPTR "]\n",
            pCrtcState->vpId, VOP2_GetPlaneName(pPlaneState->physId),
            VOP2_RectWidth(&pPlaneState->src) >> 16, VOP2_RectHeight(&pPlaneState->src) >> 16,
            VOP2_RectWidth(&pPlaneState->dst), VOP2_RectHeight(&pPlaneState->dst),
            pPlaneState->dst.x1, pPlaneState->dst.y1, pPlaneState->format,
            pPlaneState->yrgbMst);

    return HAL_OK;
}

/**
 * @brief  Disable VOP2 win.
 * @param  physId: VOP2 win physical ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_DisableWin(uint8_t physId)
{
    const struct VOP2_WIN_DATA *winData = VOP2_FindWinDataByPhysId(physId);
    struct VOP3_ESMART_REG *esmartReg, *esmartRegMir;

    HAL_ASSERT(winData != NULL);

    if (VOP2_IsEsmartWin(physId)) {
        esmartReg = VOP2_GetEsmartReg(physId);
        esmartRegMir = VOP2_GetEsmartRegMir(physId);

        VOP2_MaskWrite(&esmartRegMir->REGION0_MST_CTL, &esmartReg->REGION0_MST_CTL,
                       VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_SHIFT,
                       VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_MASK, false);
    } else {
        HAL_DBG_ERR("Unsupported phys id: %d\n", physId);

        return HAL_INVAL;
    }

    return HAL_OK;
}

/**
 * @brief  Init overlay config for specific VP and win.
 * @param  physId: VOP2 win physical ID.
 * @param  vpId: VOP2 video port ID.
 * @param  layerId: VOP2 layer ID.
 * @param  portMuxCfg: VOP2 video port mux configurations.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_InitOverlay(uint8_t physId, uint8_t vpId, uint8_t layerId, uint16_t portMuxCfg)
{
    return HAL_OK;
}

/**
 * @brief  VOP2 interrupt handler.
 * @param  vpId: VOP2 video port ID.
 * @return VOP2 interrupt status bitmap.
 */
uint32_t HAL_VOP2_IrqHandler(uint8_t vpId)
{
    uint32_t val = 0;
    __IO uint32_t *reg;

    if (vpId >= sRK3562Vop.nrVps) {
        return 0;
    }

    reg = (__IO uint32_t *)((uintptr_t)&VOP3_SYS_CTRL->PORT0_INTR_STATUS + vpId * 0x10);
    val = VOP2_Read(reg);

    reg = (__IO uint32_t *)((uintptr_t)&VOP3_SYS_CTRL->PORT0_INTR_CLR + vpId * 0x10);
    VOP2_MaskWrite(NULL, reg,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_FS_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_FS_MASK |
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_LINE_FLAG0_MASK |
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_LINE_FLAG1_MASK |
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_POST_BUF_EMPTY_MASK |
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_FS_FIELD_MASK |
                   VOP3_SYS_CTRL_PORT0_INTR_CLR_INTR_CLR_DSP_HOLD_VALID_MASK,
                   val);

    return VOP2_GetIntrFlags(val);
}

/**
 * @brief  Setup VOP3 alpha configurations.
 * @param  vpId: VP ID.
 * @param  mixerId: mixer ID.
 * @param  mixerType: mixer type.
 * @param  srcColorCtrl: source color configurations.
 * @param  dstColorCtrl: destination color configurations.
 * @param  srcAlphaCtrl: source alpha configurations.
 * @param  dstAlphaCtrl: destination alpha configurations.
 * @param  enableExtra: whether to enable extra mixer or not
 * @param  isCluster: Whether cluster win or not.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_SetupAlpha(uint8_t vpId, uint8_t mixerId,
                               eVOP2_mixerType mixerType,
                               uint32_t srcColorCtrl, uint32_t dstColorCtrl,
                               uint32_t srcAlphaCtrl, uint32_t dstAlphaCtrl,
                               bool enableExtra, bool isCluster)
{
    struct VOP3_OVERLAY_PORT_REG *overlayPortReg = VOP2_GetOverlayPortReg(vpId);
    struct VOP3_OVERLAY_PORT_REG *overlayPortRegMir = VOP2_GetOverlayPortRegMir(vpId);

    if (mixerType == LAYER_MIXER) {
        switch (mixerId) {
        case 0:
            VOP2_Write(&overlayPortRegMir->MIX0_SRC_COLOR_CTRL, &overlayPortReg->MIX0_SRC_COLOR_CTRL,
                       srcColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX0_DST_COLOR_CTRL, &overlayPortReg->MIX0_DST_COLOR_CTRL,
                       dstColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX0_SRC_ALPHA_CTRL, &overlayPortReg->MIX0_SRC_ALPHA_CTRL,
                       srcAlphaCtrl);
            VOP2_Write(&overlayPortRegMir->MIX0_DST_ALPHA_CTRL, &overlayPortReg->MIX0_DST_ALPHA_CTRL,
                       dstAlphaCtrl);
            break;
        case 1:
            VOP2_Write(&overlayPortRegMir->MIX1_SRC_COLOR_CTRL, &overlayPortReg->MIX1_SRC_COLOR_CTRL,
                       srcColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX1_DST_COLOR_CTRL, &overlayPortReg->MIX1_DST_COLOR_CTRL,
                       dstColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX1_SRC_ALPHA_CTRL, &overlayPortReg->MIX1_SRC_ALPHA_CTRL,
                       srcAlphaCtrl);
            VOP2_Write(&overlayPortRegMir->MIX1_DST_ALPHA_CTRL, &overlayPortReg->MIX1_DST_ALPHA_CTRL,
                       dstAlphaCtrl);
            break;
        case 2:
            VOP2_Write(&overlayPortRegMir->MIX2_SRC_COLOR_CTRL, &overlayPortReg->MIX2_SRC_COLOR_CTRL,
                       srcColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX2_DST_COLOR_CTRL, &overlayPortReg->MIX2_DST_COLOR_CTRL,
                       dstColorCtrl);
            VOP2_Write(&overlayPortRegMir->MIX2_SRC_ALPHA_CTRL, &overlayPortReg->MIX2_SRC_ALPHA_CTRL,
                       srcAlphaCtrl);
            VOP2_Write(&overlayPortRegMir->MIX2_DST_ALPHA_CTRL, &overlayPortReg->MIX2_DST_ALPHA_CTRL,
                       dstAlphaCtrl);
            break;
        default:
            return HAL_INVAL;
        }
    }

    return HAL_OK;
}

/**
 * @brief  VOP2 get win enable/disble status.
 * @param  physId: VOP2 win physical ID.
 * @return HAL_Check.
 */
HAL_Check HAL_VOP2_GetWinStatus(uint8_t physId)
{
    HAL_Check status;

    if (VOP2_IsEsmartWin(physId)) {
        status = VOP2_MaskRead(&VOP2_GetEsmartRegMir(physId)->REGION0_MST_CTL,
                               VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_SHIFT,
                               VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_MASK) ||
                 VOP2_MaskRead(&VOP2_GetEsmartReg(physId)->REGION0_MST_CTL,
                               VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_SHIFT,
                               VOP3_ESMART_REGION0_MST_CTL_REGION0_MST_EN_MASK);
    } else {
        status = HAL_FALSE;
        HAL_DBG_ERR("Unsupported phys id: %d\n", physId);
    }

    return status;
}

/**
 * @brief  VOP2 dump active/full registers for debugging.
 * @param  isFullDump: VOP2 dump mode: active dump/full dump.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_DumpRegs(bool isFullDump)
{
    const struct VOP_DUMP_REGS *regs = sRK3562Vop.dumpRegs;
    uintptr_t reg0, reg1, reg2, reg3;
    uint32_t regLen;
    uint32_t i, j;
    bool enableState;

    for (i = 0; i < sRK3562Vop.dumpRegsSize; i++) {
        regLen = regs[i].size ? HAL_MIN(128, regs[i].size >> 2) : 128;

        if (!isFullDump) {
            if (regs[i].stateMask) {
                reg0 = regs[i].base + regs[i].stateBase;
                enableState = (VOP2_Read((void *)(reg0)) >> regs[i].stateShift) & regs[i].stateMask;
                if (enableState != regs[i].enableState) {
                    continue;
                }
            }
        }

        HAL_SYSLOG("\n%s:\n", regs[i].name);
        for (j = 0; j < regLen;) {
            reg0 = regs[i].base + (4 * j);
            reg1 = regs[i].base + (4 * (j + 1));
            reg2 = regs[i].base + (4 * (j + 2));
            reg3 = regs[i].base + (4 * (j + 3));
            HAL_SYSLOG("%08" PRIxPTR ":  %08" PRIx32 " %08" PRIx32 " %08" PRIx32 " %08" PRIx32 "\n", (uintptr_t)(regs[i].base + j * 4),
                       VOP2_Read((void *)(reg0)),
                       VOP2_Read((void *)(reg1)),
                       VOP2_Read((void *)(reg2)),
                       VOP2_Read((void *)(reg3)));
            j += 4;
        }
    }

    return HAL_OK;
}

/**
 * @brief  Update VOP2 configurations.
 * @param  pCrtcState: Crtc state sturcture.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_CfgDone(struct CRTC_STATE *pCrtcState)
{
    uint32_t cfgDone;

    HAL_ASSERT(pCrtcState != NULL);

    cfgDone = VOP3_SYS_CTRL_REG_CFG_DONE_SW_GLOBAL_REGDONE_EN_MASK |
              HAL_BIT(pCrtcState->vpId) | (HAL_BIT(pCrtcState->vpId) << 16);

    VOP2_Write(&sVop2SysMir.REG_CFG_DONE, &VOP3_SYS_CTRL->REG_CFG_DONE, cfgDone);

    return HAL_OK;
}

/**
 * @brief  Wait VOP2 configurations to take effect.
 * @param  vpId: VP ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_WaitCfgDone(uint8_t vpId)
{
    HAL_Status ret;
    uint32_t reg;

    ret = HAL_ReadRegPollTimeoutAtomic(VOP3_SYS_CTRL->REG_CFG_DONE, reg,
                                       !(reg & HAL_BIT(vpId)), 0, 100 * 1000);
    if (ret) {
        HAL_DBG_ERR("Wait for configurations to take effect timeout!\n");

        return ret;
    }

    return HAL_OK;
}

/**
 * @brief  VOP2 get VP enable/disble status.
 * @param  vpId: VP ID.
 * @return HAL_TRUE indicates the VP is enabled, and HAL_FALSE indicates the VP is disabled.
 */
HAL_Check HAL_VOP2_GetVpStatus(uint8_t vpId)
{
    return !VOP2_MaskRead(&VOP2_GetPostReg(vpId)->POST_DSP_CTRL,
                          VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_SHIFT,
                          VOP3_POST0_CTRL_POST_DSP_CTRL_VOP_STANDBY_EN_IMD_MASK);
}

/**
 * @brief  VOP2 get VP current display mode.
 * @param  vpId: VP ID.
 * @return HAL_Check.
 */
HAL_Status HAL_VOP2_GetVpDisplayMode(uint8_t vpId, struct DISPLAY_MODE_INFO *mode)
{
    struct VOP3_POST0_CTRL_REG *postReg = VOP2_GetPostReg(vpId);
    uint32_t htotal, hsyncLen, hactSt, hactEnd;
    uint32_t vtotal, vsyncLen, vactSt, vactEnd;

    HAL_ASSERT(mode != NULL);

    htotal = (VOP2_Read(&postReg->POST_DSP_HTOTAL_HS_END) &
              VOP3_POST0_CTRL_POST_DSP_HTOTAL_HS_END_DSP_HTOTAL_MASK) >>
             VOP3_POST0_CTRL_POST_DSP_HTOTAL_HS_END_DSP_HTOTAL_SHIFT;
    hsyncLen = (VOP2_Read(&postReg->POST_DSP_HTOTAL_HS_END) &
                VOP3_POST0_CTRL_POST_DSP_HTOTAL_HS_END_DSP_HS_END_MASK) >>
               VOP3_POST0_CTRL_POST_DSP_HTOTAL_HS_END_DSP_HS_END_SHIFT;
    hactSt = (VOP2_Read(&postReg->POST_DSP_HACT_ST_END) &
              VOP3_POST0_CTRL_POST_DSP_HACT_ST_END_DSP_HACT_ST_MASK) >>
             VOP3_POST0_CTRL_POST_DSP_HACT_ST_END_DSP_HACT_ST_SHIFT;
    hactEnd = (VOP2_Read(&postReg->POST_DSP_HACT_ST_END) &
               VOP3_POST0_CTRL_POST_DSP_HACT_ST_END_DSP_HACT_END_MASK) >>
              VOP3_POST0_CTRL_POST_DSP_HACT_ST_END_DSP_HACT_END_SHIFT;
    mode->crtcHtotal = htotal;
    mode->crtcHsyncStart = mode->crtcHtotal - hactSt;
    mode->crtcHdisplay = hactEnd - hactSt;
    mode->crtcHsyncEnd = mode->crtcHsyncStart + hsyncLen;

    vtotal = (VOP2_Read(&postReg->POST_DSP_VTOTAL_VS_END) &
              VOP3_POST0_CTRL_POST_DSP_VTOTAL_VS_END_DSP_VTOTAL_MASK) >>
             VOP3_POST0_CTRL_POST_DSP_VTOTAL_VS_END_DSP_VTOTAL_SHIFT;
    vsyncLen = (VOP2_Read(&postReg->POST_DSP_VTOTAL_VS_END) &
                VOP3_POST0_CTRL_POST_DSP_VTOTAL_VS_END_DSP_VS_END_MASK) >>
               VOP3_POST0_CTRL_POST_DSP_VTOTAL_VS_END_DSP_VS_END_SHIFT;
    vactSt = (VOP2_Read(&postReg->POST_DSP_VACT_ST_END) &
              VOP3_POST0_CTRL_POST_DSP_VACT_ST_END_DSP_VACT_ST_MASK) >>
             VOP3_POST0_CTRL_POST_DSP_VACT_ST_END_DSP_VACT_ST_SHIFT;
    vactEnd = (VOP2_Read(&postReg->POST_DSP_VACT_ST_END) &
               VOP3_POST0_CTRL_POST_DSP_VACT_ST_END_DSP_VACT_END_MASK) >>
              VOP3_POST0_CTRL_POST_DSP_VACT_ST_END_DSP_VACT_END_SHIFT;
    mode->crtcVtotal = vtotal;
    mode->crtcVsyncStart = mode->crtcVtotal - vactSt;
    mode->crtcVdisplay = vactEnd - vactSt;
    mode->crtcVsyncEnd = mode->crtcVsyncStart + vsyncLen;

    return false;
}

/**
 * @brief  Get the VP Id attached by specif win.
 * @param  physId: VOP2 win physical ID.
 * @return VP Id.
 */
uint8_t HAL_VOP2_GetWinAttachedVpId(uint8_t physId)
{
    switch (physId) {
    case ROCKCHIP_VOP2_ESMART0:
        return VOP2_MaskRead(&VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART0_PORT_SEL_SHIFT,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART0_PORT_SEL_MASK);
    case ROCKCHIP_VOP2_ESMART1:
        return VOP2_MaskRead(&VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART1_PORT_SEL_SHIFT,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART1_PORT_SEL_MASK);
    case ROCKCHIP_VOP2_ESMART2:
        return VOP2_MaskRead(&VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART2_PORT_SEL_SHIFT,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART2_PORT_SEL_MASK);
    case ROCKCHIP_VOP2_ESMART3:
        return VOP2_MaskRead(&VOP3_OVERLAY_SYSTEM->PORT_SEL_IMD,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART3_PORT_SEL_SHIFT,
                             VOP3_OVERLAY_SYSTEM_PORT_SEL_IMD_ESMART3_PORT_SEL_MASK);
    }

    return 0;
}

/**
 * @brief  Update VOP2 specific win configurations.
 * @param  physId: Specific win physical ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_WinCfgDone(uint8_t physId)
{
    switch (physId) {
    case ROCKCHIP_VOP2_ESMART0:
        VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->WIN_REG_CFG_DONE,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART0_EN_SHIFT,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART0_EN_MASK, true);
        break;
    case ROCKCHIP_VOP2_ESMART1:
        VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->WIN_REG_CFG_DONE,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART1_EN_SHIFT,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART1_EN_MASK, true);
        break;
    case ROCKCHIP_VOP2_ESMART2:
        VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->WIN_REG_CFG_DONE,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART2_EN_SHIFT,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART2_EN_MASK, true);
        break;
    case ROCKCHIP_VOP2_ESMART3:
        VOP2_MaskWrite(NULL, &VOP3_SYS_CTRL->WIN_REG_CFG_DONE,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART3_EN_SHIFT,
                       VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART3_EN_MASK, true);
        break;
    default:
        break;
    }

    return HAL_OK;
}

/**
 * @brief  Wait VOP2 specific win configurations to take effect.
 * @param  pCrtcState: Crtc state sturcture.
 * @param  physId: Specific win physical ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_WaitWinCfgDone(uint8_t physId)
{
    HAL_Status ret;
    uint32_t reg;
    uint32_t bit;

    switch (physId) {
    case ROCKCHIP_VOP2_ESMART0:
        bit = VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART0_EN_MASK;
        break;
    case ROCKCHIP_VOP2_ESMART1:
        bit = VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART1_EN_MASK;
        break;
    case ROCKCHIP_VOP2_ESMART2:
        bit = VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART2_EN_MASK;
        break;
    case ROCKCHIP_VOP2_ESMART3:
        bit = VOP3_SYS_CTRL_WIN_REG_CFG_DONE_REG_LOAD_ESMART3_EN_MASK;
        break;
    default:
        return HAL_INVAL;
    }

    ret = HAL_ReadRegPollTimeoutAtomic(VOP3_SYS_CTRL->WIN_REG_CFG_DONE, reg,
                                       !(reg & bit), 0, 100 * 1000);
    if (ret) {
        HAL_DBG_ERR("Wait for win configurations to take effect timeout!\n");

        return ret;
    }

    return HAL_OK;
}

/**
 * @brief  Enable VOP2 sys iommu bypass.
 * @param  physId: Specific win physical ID for axi rid limitation.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_EnableSysIommuBypass(uint8_t physId)
{
    return HAL_OK;
}

/**
 * @brief  Disable VOP2 sys iommu bypass.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_DisableSysIommuBypass(void)
{
    return HAL_OK;
}

/**
 * @brief  Enable VOP2 specific win iommu bypass.
 * @param  physId: Specific win physical ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_EnableWinIommuBypass(uint8_t physId)
{
    return HAL_OK;
}

/**
 * @brief  Disable VOP2 specific win iommu bypass.
 * @param  physId: Specific win physical ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_DisableWinIommuBypass(uint8_t physId)
{
    return HAL_OK;
}

/**
 * @brief  Setup VOP2 layer selection configuration.
 * @param  vpId: video port ID.
 * @param  layerSel: layer selection.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_SetupLayerSel(uint8_t vpId, uint32_t layerSel)
{
    VOP2_Write(&VOP2_GetOverlayPortRegMir(vpId)->LAYER_SEL,
               &VOP2_GetOverlayPortReg(vpId)->LAYER_SEL,
               layerSel);

    return HAL_OK;
}

/**
 * @brief  Enable VOP2 vblank interrupts.
 * @param  vpId: VP ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_EnableVblank(uint8_t vpId)
{
    return VOP2_CrtcVblankEnable(vpId);;
}

/**
 * @brief  Disable VOP2 vblank interrupts.
 * @param  vpId: VP ID.
 * @return HAL_Status.
 */
HAL_Status HAL_VOP2_DisableVblank(uint8_t vpId)
{
    __IO uint32_t *reg;

    if (vpId >= sRK3562Vop.nrVps) {
        return HAL_INVAL;
    }

    reg = (__IO uint32_t *)((uintptr_t)&VOP3_SYS_CTRL->PORT0_INTR_EN + vpId * 0x10);
    VOP2_MaskWrite(NULL, reg,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_FIELD_SHIFT,
                   VOP3_SYS_CTRL_PORT0_INTR_EN_INTR_EN_FS_FIELD_MASK, 0);

    return HAL_OK;
}

/** @} */

/** @} */

/** @} */

#endif /* HAL_VOP2_MODULE_ENABLED */
