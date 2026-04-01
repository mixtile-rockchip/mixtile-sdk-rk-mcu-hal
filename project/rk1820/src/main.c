/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#include "hal_bsp.h"
#include "hal_base.h"
#include "drv/irq.h"

/********************* Private MACRO Definition ******************************/
//#define GPIO_TEST
//#define MBOX_TEST
#define IRQ_TEST

/********************* Private Structure Definition **************************/

/********************* Private Variable Definition ***************************/

/********************* Private Function Definition ***************************/

/********************* Public Function Definition ****************************/
static struct UART_REG *pUart = UART0;

#ifdef __GNUC__
__USED int _write(int fd, char *ptr, int len)
{
    int i = 0;

    /*
     * write "len" of char from "ptr" to file id "fd"
     * Return number of char written.
     *
    * Only work for STDOUT, STDIN, and STDERR
     */
    if (fd > 2) {
        return -1;
    }

    while (*ptr && (i < len)) {
        if (*ptr == '\n') {
            HAL_UART_SerialOutChar(pUart, '\r');
        }
        HAL_UART_SerialOutChar(pUart, *ptr);

        i++;
        ptr++;
    }

    return i;
}
#else
int fputc(int ch, FILE *f)
{
    if (ch == '\n') {
        HAL_UART_SerialOutChar(pUart, '\r');
    }

    HAL_UART_SerialOutChar(pUart, (char)ch);

    return 0;
}
#endif

#ifdef IRQ_TEST
void uart_irq_handler(uint32_t irqn, void *param)
{
    uint8_t c;

    HAL_UART_SerialIn(pUart, &c, 1);
    HAL_UART_SerialOutChar(pUart, c);
}

csi_dev_t dev;
void irq_test(void)
{
    HAL_UART_EnableIrq(pUart, UART_IER_RDI);
    csi_irq_attach2(UART0_IRQn, uart_irq_handler, &dev, NULL);
    csi_irq_enable(UART0_IRQn);
}
#endif

void main(void)
{
    struct HAL_UART_CONFIG hal_uart_config = {
        .baudRate = UART_BR_115200,
        .dataBit = UART_DATA_8B,
        .stopBit = UART_ONE_STOPBIT,
        .parity = UART_PARITY_DISABLE,
    };

    /* HAL BASE Init */
    HAL_Init();

    /* BSP Init */
    BSP_Init();

    /* UART Init */
    HAL_UART_Init(&g_uart0Dev, &hal_uart_config);

    printf("Hello RK1820\n");

#ifdef IRQ_TEST
    irq_test();
#endif

    while (1) {
        ;
    }
}
