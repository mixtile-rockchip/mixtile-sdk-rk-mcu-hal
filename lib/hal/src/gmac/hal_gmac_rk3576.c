/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_base.h"

#if defined(SOC_RK3576) && defined(HAL_GMAC_MODULE_ENABLED)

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

#define DELAY_VALUE(soc, tx, rx)                        \
    ((((tx) >= 0) ? soc##_GMAC_CLK_TX_DL_CFG(tx) : 0) | \
     (((rx) >= 0) ? soc##_GMAC_CLK_RX_DL_CFG(rx) : 0))

#define GMAC_RGMII_CLK_DIV_BY_ID(soc, id, div) \
        (soc##_GMAC##id##_CLK_RGMII_DIV##div)

#define GMAC_RMII_CLK_DIV_BY_ID(soc, id, div) \
        (soc##_GMAC##id##_CLK_RMII_DIV##div)

/* VCCIO0_1_3_IOC */
#define RK3576_GMAC_RXCLK_DLY_ENABLE  GRF_BIT(15)
#define RK3576_GMAC_RXCLK_DLY_DISABLE GRF_CLR_BIT(15)
#define RK3576_GMAC_TXCLK_DLY_ENABLE  GRF_BIT(7)
#define RK3576_GMAC_TXCLK_DLY_DISABLE GRF_CLR_BIT(7)

#define RK3576_GMAC_CLK_RX_DL_CFG(val) HIWORD_UPDATE(val, 0x7F, 8)
#define RK3576_GMAC_CLK_TX_DL_CFG(val) HIWORD_UPDATE(val, 0x7F, 0)

/* SDGMAC_GRF */
#define RK3576_GMAC_RMII_MODE  GRF_BIT(3)
#define RK3576_GMAC_RGMII_MODE GRF_CLR_BIT(3)

#define RK3576_GMAC_CLK_SELET_IO  GRF_BIT(7)
#define RK3576_GMAC_CLK_SELET_CRU GRF_CLR_BIT(7)

#define RK3576_GMAC_CLK_RMII_DIV2  GRF_BIT(5)
#define RK3576_GMAC_CLK_RMII_DIV20 GRF_CLR_BIT(5)

#define RK3576_GMAC_CLK_RGMII_DIV1 \
            (GRF_CLR_BIT(6) | GRF_CLR_BIT(5))
#define RK3576_GMAC_CLK_RGMII_DIV5 \
            (GRF_BIT(6) | GRF_BIT(5))
#define RK3576_GMAC_CLK_RGMII_DIV50 \
            (GRF_BIT(6) | GRF_CLR_BIT(5))

#define RK3576_GMAC_CLK_RMII_GATE   GRF_BIT(4)
#define RK3576_GMAC_CLK_RMII_NOGATE GRF_CLR_BIT(4)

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
    uint32_t *con0, *con1;

    con0 = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(SDGMAC_GRF->GMAC1_CON) :
                                                 &(SDGMAC_GRF->GMAC0_CON));

    WRITE_REG(*con0, RK3576_GMAC_RGMII_MODE);

    con0 = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(VCCIO_IOC->MISC_CON4) :
                                                 &(VCCIO_IOC->MISC_CON2));

    con1 = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(VCCIO_IOC->MISC_CON5) :
                                                 &(VCCIO_IOC->MISC_CON3));

    /* m0 && m1 delay enabled */
    WRITE_REG(*con0, DELAY_ENABLE(RK3576, txDelay, rxDelay));
    WRITE_REG(*con1, DELAY_ENABLE(RK3576, txDelay, rxDelay));

    /* m0 && m1 delay value */
    WRITE_REG(*con0, DELAY_VALUE(RK3576, txDelay, rxDelay));
    WRITE_REG(*con1, DELAY_VALUE(RK3576, txDelay, rxDelay));
}

/**
 * @brief  Set RMII Mode.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 */
void HAL_GMAC_SetToRMII(struct GMAC_HANDLE *pGMAC)
{
    uint32_t *con;

    con = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(SDGMAC_GRF->GMAC1_CON) :
                                                &(SDGMAC_GRF->GMAC0_CON));
    WRITE_REG(*con, RK3576_GMAC_RMII_MODE);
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
    uint32_t *con, value;
    bool enable = true;

    con = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(SDGMAC_GRF->GMAC1_CON) :
                                                &(SDGMAC_GRF->GMAC0_CON));
    value = extClk ? RK3576_GMAC_CLK_SELET_IO :
                     RK3576_GMAC_CLK_SELET_CRU;
    value |= enable ? RK3576_GMAC_CLK_RMII_NOGATE :
                      RK3576_GMAC_CLK_RMII_GATE;
    WRITE_REG(*con, value);
}

/**
 * @brief  Set RGMII speed.
 * @param  pGMAC: pointer to a GMAC_HANDLE structure that contains
 *                the information for GMAC module.
 * @param  speed: RGMII speed 10/100/1000
 */
void HAL_GMAC_SetRGMIISpeed(struct GMAC_HANDLE *pGMAC, int32_t speed)
{
    uint32_t val = 0;
    uint32_t *grfCon;

    switch (speed) {
    case 10:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            val = RK3576_GMAC_CLK_RMII_DIV20;
        } else {
            val = RK3576_GMAC_CLK_RGMII_DIV50;
        }
        break;
    case 100:
        if (pGMAC->phyStatus.interface == PHY_INTERFACE_MODE_RMII) {
            val = RK3576_GMAC_CLK_RMII_DIV2;
        } else {
            val = RK3576_GMAC_CLK_RGMII_DIV5;
        }
        break;
    case 1000:
        if (pGMAC->phyStatus.interface != PHY_INTERFACE_MODE_RMII) {
            val = RK3576_GMAC_CLK_RGMII_DIV1;
        } else {
            goto err;
        }
        break;
    default:
        goto err;
    }

    grfCon = (uint32_t *)((pGMAC->pReg == GMAC1) ? &(SDGMAC_GRF->GMAC1_CON) :
                                                   &(SDGMAC_GRF->GMAC0_CON));
    WRITE_REG(*grfCon, val);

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

#endif /* SOC_RK3576 && HAL_GMAC_MODULE_ENABLED */
