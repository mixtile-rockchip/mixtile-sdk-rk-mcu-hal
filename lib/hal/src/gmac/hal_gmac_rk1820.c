/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(SOC_RK1820) && defined(HAL_GMAC_MODULE_ENABLED)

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

#define DELAY_ENABLE(soc, tx, rx)                                                \
    ((((tx) > 0) ? soc##_GMAC_TXCLK_DLY_ENABLE : soc##_GMAC_TXCLK_DLY_DISABLE) | \
     (((rx) > 0) ? soc##_GMAC_RXCLK_DLY_ENABLE : soc##_GMAC_RXCLK_DLY_DISABLE))

#define DELAY_VALUE(soc, tx, rx)                        \
    ((((tx) >= 0) ? soc##_GMAC_CLK_TX_DL_CFG(tx) : 0) | \
     (((rx) >= 0) ? soc##_GMAC_CLK_RX_DL_CFG(rx) : 0))

/* RK1820 peri_grf */
#define RK1820_GMAC_CLK_RMII_MODE  GRF_BIT(3)
#define RK1820_GMAC_CLK_RGMII_MODE GRF_CLR_BIT(3)

#define RK1820_GMAC_CLK_RMII_GATE   GRF_BIT(4)
#define RK1820_GMAC_CLK_RMII_NOGATE GRF_CLR_BIT(4)

#define RK1820_GMAC_CLK_RMII_DIV20 GRF_CLR_BIT(5)
#define RK1820_GMAC_CLK_RMII_DIV2  GRF_BIT(5)

#define RK1820_GMAC_CLK_RGMII_DIV1 \
                (GRF_CLR_BIT(5) | GRF_CLR_BIT(6))
#define RK1820_GMAC_CLK_RGMII_DIV5 \
                (GRF_BIT(5) | GRF_BIT(6))
#define RK1820_GMAC_CLK_RGMII_DIV50 \
                (GRF_CLR_BIT(5) | GRF_BIT(6))

#define RK1820_GMAC_CLK_SELET_CRU GRF_CLR_BIT(7)
#define RK1820_GMAC_CLK_SELET_IO  GRF_BIT(7)

/* RK1820 ioc */
#define RK1820_GMAC_RXCLK_DLY_ENABLE  GRF_BIT(15)
#define RK1820_GMAC_RXCLK_DLY_DISABLE GRF_CLR_BIT(15)
#define RK1820_GMAC_TXCLK_DLY_ENABLE  GRF_BIT(7)
#define RK1820_GMAC_TXCLK_DLY_DISABLE GRF_CLR_BIT(7)

#define RK1820_GMAC_CLK_RX_DL_CFG(val) HIWORD_UPDATE(val, 0x7F, 8)
#define RK1820_GMAC_CLK_TX_DL_CFG(val) HIWORD_UPDATE(val, 0x7F, 0)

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
    if (pGMAC->pReg != GMAC) {
        return;
    }

    WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RGMII_MODE);
    WRITE_REG(GPIO0_IOC->MISC_CON2, DELAY_ENABLE(RK1820, txDelay, rxDelay));
    WRITE_REG(GPIO0_IOC->MISC_CON2, DELAY_VALUE(RK1820, txDelay, rxDelay));
}

/**
 * @brief  Set RMII Mode.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 */
void HAL_GMAC_SetToRMII(struct GMAC_HANDLE *pGMAC)
{
    if (pGMAC->pReg != GMAC) {
        return;
    }

    WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RMII_MODE);
}

/**
 * @brief  Set RMII speed.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  speed: RMII speed 10/100
 */
void HAL_GMAC_SetRGMIISpeed(struct GMAC_HANDLE *pGMAC, int32_t speed)
{
    if (pGMAC->pReg != GMAC) {
        return;
    }

    switch (speed) {
    case 10:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RMII_DIV20);
        } else {
            WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RGMII_DIV50);
        }
        break;
    case 100:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RMII_DIV2);
        } else {
            WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RGMII_DIV5);
        }
        break;
    case 1000:
        if (pGMAC->phyStatus.interface != PHY_INTERFACE_MODE_RMII) {
            WRITE_REG(PERI_GRF->GMAC_CON, RK1820_GMAC_CLK_RGMII_DIV1);
        } else {
            goto err;
        }
        break;
    default:
        goto err;
    }

    return;

err:
    HAL_DBG_ERR("unknown speed value for GMAC speed=%" PRId32 "", speed);

    return;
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
    unsigned int val = 0;

    if (pGMAC->pReg != GMAC) {
        return;
    }

    val = extClk ? RK1820_GMAC_CLK_SELET_IO : RK1820_GMAC_CLK_SELET_CRU;
    WRITE_REG(PERI_GRF->GMAC_CON, val);
}

/**
 * @brief  Set RMII speed.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  speed: RMII speed 10/100
 */
void HAL_GMAC_SetRMIISpeed(struct GMAC_HANDLE *pGMAC, int32_t speed)
{
    if (pGMAC->pReg != GMAC) {
        return;
    }

    return HAL_GMAC_SetRGMIISpeed(pGMAC, speed);
}

/** @} */

/** @} */

/** @} */

#endif /* SOC_RK1820 && HAL_GMAC_MODULE_ENABLED */
