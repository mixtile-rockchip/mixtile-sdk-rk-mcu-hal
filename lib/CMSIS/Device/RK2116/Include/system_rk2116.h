/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2024 Rockchip Electronics Co., Ltd.
 */

#ifndef __SYSTEM_RK2116_H_
#define __SYSTEM_RK2116_H_

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t SystemCoreClock; /*!< System Clock Frequency (Core Clock) */

/**
  \brief Setup the system.

   Initialize the System and update the SystemCoreClock variable.
 */
extern void SystemInit(void);

/**
  \brief  Update SystemCoreClock variable.

   Updates the SystemCoreClock with current core Clock retrieved from cpu registers.
 */
extern void SystemCoreClockUpdate(void);

extern void _premain_init(void);
extern void __sync_harts(void);
extern uint32_t get_cpu_freq(void);
extern void Interrupt_Init(void);
extern uint32_t core_exception_handler(unsigned long mcause, unsigned long sp);

#ifdef __cplusplus
}
#endif

#endif /*__SYSTEM_RK2116_H_ */
