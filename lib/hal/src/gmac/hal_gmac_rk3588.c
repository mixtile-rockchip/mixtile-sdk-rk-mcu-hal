/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2021 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(SOC_RK3588) && defined(HAL_GMAC_MODULE_ENABLED)

/** @addtogroup RK_HAL_Driver
 *  @{
 */

/** @addtogroup GMAC
 *  @{
 */

/** @defgroup GMAC_Private_Definition Private Definition
 *  @{
 */
/********************* Private MACRO Definition ******************************/

#define HIWORD_UPDATE(val, mask, shift) \
        ((val) << (shift) | (mask) << ((shift) + 16))

#define GRF_BIT(nr)     (1 << (nr) | 1 << (nr+16))
#define GRF_CLR_BIT(nr) (1 << (nr+16))

#define DELAY_ENABLE(soc, tx, rx)                                          \
    (((tx) ? soc##_GMAC_TXCLK_DLY_ENABLE : soc##_GMAC_TXCLK_DLY_DISABLE) | \
     ((rx) ? soc##_GMAC_RXCLK_DLY_ENABLE : soc##_GMAC_RXCLK_DLY_DISABLE))

#define DELAY_ENABLE_BY_ID(soc, tx, rx, id)                                              \
    ((((tx) > 0) ? soc##_GMAC_TXCLK_DLY_ENABLE(id) : soc##_GMAC_TXCLK_DLY_DISABLE(id)) | \
    (((rx) > 0) ? soc##_GMAC_RXCLK_DLY_ENABLE(id) : soc##_GMAC_RXCLK_DLY_DISABLE(id)))

#define DELAY_VALUE(soc, tx, rx)                        \
    ((((tx) >= 0) ? soc##_GMAC_CLK_TX_DL_CFG(tx) : 0) | \
     (((rx) >= 0) ? soc##_GMAC_CLK_RX_DL_CFG(rx) : 0))

/* sys_grf */
#define RK3588_GMAC_RXCLK_DLY_ENABLE(id)  GRF_BIT(2 * (id) + 3)
#define RK3588_GMAC_RXCLK_DLY_DISABLE(id) GRF_CLR_BIT(2 * (id) + 3)
#define RK3588_GMAC_TXCLK_DLY_ENABLE(id)  GRF_BIT(2 * (id) + 2)
#define RK3588_GMAC_TXCLK_DLY_DISABLE(id) GRF_CLR_BIT(2 * (id) + 2)

#define RK3588_GMAC_CLK_RX_DL_CFG(val) HIWORD_UPDATE(val, 0xFF, 8)
#define RK3588_GMAC_CLK_TX_DL_CFG(val) HIWORD_UPDATE(val, 0xFF, 0)

/* PHP */
#define RK3588_GMAC_PHY_INTF_SEL_RGMII(id) \
    (GRF_BIT(3 + (id) * 6) | GRF_CLR_BIT(4 + (id) * 6) | GRF_CLR_BIT(5 + (id) * 6))
#define RK3588_GMAC_PHY_INTF_SEL_RMII(id) \
    (GRF_CLR_BIT(3 + (id) * 6) | GRF_CLR_BIT(4 + (id) * 6) | GRF_BIT(5 + (id) * 6))

#define RK3588_GMAC_CLK_RMII_MODE(id)  GRF_BIT(5 * (id))
#define RK3588_GMAC_CLK_RGMII_MODE(id) GRF_CLR_BIT(5 * (id))

#define RK3588_GMAC_CLK_SELET_CRU(id) GRF_BIT(5 * (id) + 4)
#define RK3588_GMAC_CLK_SELET_IO(id)  GRF_CLR_BIT(5 * (id) + 4)

#define RK3588_GMA_CLK_RMII_DIV2(id)  GRF_BIT(5 * (id) + 2)
#define RK3588_GMA_CLK_RMII_DIV20(id) GRF_CLR_BIT(5 * (id) + 2)

#define RK3588_GMAC_CLK_RGMII_DIV1(id) \
            (GRF_CLR_BIT(5 * (id) + 2) | GRF_CLR_BIT(5 * (id) + 3))
#define RK3588_GMAC_CLK_RGMII_DIV5(id) \
            (GRF_BIT(5 * (id) + 2) | GRF_BIT(5 * (id) + 3))
#define RK3588_GMAC_CLK_RGMII_DIV50(id) \
            (GRF_CLR_BIT(5 * (id) + 2) | GRF_BIT(5 * (id) + 3))

#define RK3588_GMAC_CLK_RMII_GATE(id)   GRF_BIT(5 * (id) + 1)
#define RK3588_GMAC_CLK_RMII_NOGATE(id) GRF_CLR_BIT(5 * (id) + 1)

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/** @} */
/********************* Public Function Definition ****************************/

/** @defgroup GMAC_Exported_Functions_Group5 Other Functions
 *  @{
 */

/**
 * @brief  Set RGMII Mode.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  txDelay: RGMII tx delayline
 * @param  rxDelay: RGMII rx delayline
 */
void HAL_GMAC_SetToRGMII(struct GMAC_HANDLE *pGMAC,
                         int32_t txDelay, int32_t rxDelay)
{
    uint32_t *con, id;

    if (pGMAC->pReg == GMAC1) {
        id = 1;
    } else {
        id = 0;
    }

    con = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(SYS_GRF->SOC_CON9) :
                                                &(SYS_GRF->SOC_CON8));

    WRITE_REG(PHP->GRF_GMAC_CON0, RK3588_GMAC_PHY_INTF_SEL_RGMII(id));
    WRITE_REG(PHP->GRF_CLK_CON1, RK3588_GMAC_CLK_RGMII_MODE(id));
    WRITE_REG(SYS_GRF->SOC_CON7, DELAY_ENABLE_BY_ID(RK3588, txDelay, rxDelay, id));
    WRITE_REG(*con, DELAY_VALUE(RK3588, txDelay, rxDelay));
}

/**
 * @brief  Set RMII Mode.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 */
void HAL_GMAC_SetToRMII(struct GMAC_HANDLE *pGMAC)
{
    uint32_t id;

    if (pGMAC->pReg == GMAC1) {
        id = 1;
    } else {
        id = 0;
    }

    WRITE_REG(PHP->GRF_GMAC_CON0, RK3588_GMAC_PHY_INTF_SEL_RMII(id));
    WRITE_REG(PHP->GRF_CLK_CON1, RK3588_GMAC_CLK_RMII_MODE(id));
}

/**
 * @brief  Set external clock source select.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  extClk: 0: select clk_mac as the clock of mac
 *                 1: select external phy clock as the clock of mac
 */
void HAL_GMAC_SetExtclkSrc(struct GMAC_HANDLE *pGMAC, bool extClk)
{
    uint32_t value, id;
    bool enable = true;

    if (pGMAC->pReg == GMAC1) {
        id = 1;
    } else {
        id = 0;
    }

    value = extClk ? RK3588_GMAC_CLK_SELET_IO(id) :
            RK3588_GMAC_CLK_SELET_CRU(id);
    value |= enable ? RK3588_GMAC_CLK_RMII_NOGATE(id) :
             RK3588_GMAC_CLK_RMII_GATE(id);
    WRITE_REG(PHP->GRF_CLK_CON1, value);
}

/**
 * @brief  Set RGMII speed.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  speed: RGMII speed 10/100/1000
 */
void HAL_GMAC_SetRGMIISpeed(struct GMAC_HANDLE *pGMAC, int32_t speed)
{
    uint32_t val = 0, id;

    if (pGMAC->pReg == GMAC1) {
        id = 1;
    } else {
        id = 0;
    }

    switch (speed) {
    case 10:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            val = RK3588_GMA_CLK_RMII_DIV20(id);
        } else {
            val = RK3588_GMAC_CLK_RGMII_DIV50(id);
        }
        break;
    case 100:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            val = RK3588_GMA_CLK_RMII_DIV2(id);
        } else {
            val = RK3588_GMAC_CLK_RGMII_DIV5(id);
        }
        break;
    case 1000:
        if (pGMAC->phyStatus.interface != PHY_INTERFACE_MODE_RMII) {
            val = RK3588_GMAC_CLK_RGMII_DIV1(id);
        } else {
            goto err;
        }
        break;
    default:
        goto err;
    }

    WRITE_REG(PHP->GRF_CLK_CON1, val);

    return;

err:
    HAL_DBG_ERR("unknown speed value for GMAC speed=%" PRId32 "", speed);

    return;
}

/**
 * @brief  Set RMII speed.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  speed: RMII speed 10/100
 */
void HAL_GMAC_SetRMIISpeed(struct GMAC_HANDLE *pGMAC, int32_t speed)
{
    HAL_GMAC_SetRGMIISpeed(pGMAC, speed);
}

/** @} */

/** @} */

/** @} */

#endif /* SOC_RK3568 && HAL_GMAC_MODULE_ENABLED */
