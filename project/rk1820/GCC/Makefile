# SPDX-License-Identifier: BSD-3-Clause */

# Copyright (c) 2024 Rockchip Electronics Co., Ltd.

PROJECT         := RK1820
SOC             := RK1820
CORE_VENDOR     := t-head
CPU             := -mcpu=c908v -mcmodel=medany
ifneq ($(wildcard ../../../../prebuilts/gcc/linux-x86/riscv64/Xuantie-900-gcc-elf-newlib-x86_64-V3.0.1/bin/),)
    CROSS_COMPILE   ?= ../../../../prebuilts/gcc/linux-x86/riscv64/Xuantie-900-gcc-elf-newlib-x86_64-V3.0.1/bin/riscv64-unknown-elf-
else
    CROSS_COMPILE   := riscv64-unknown-elf-
endif
COMMON_FLAGS    := -DCONFIG_ARCH_INTERRUPTSTACK=8192 -DCONFIG_ARCH_MAINSTACK=8192 -DCONFIG_SOC_DEFAULT_SYS_FREQ=30857000 -DCONFIG_KERNEL_NONE
ASFLAGS         := $(COMMON_FLAGS)
CFLAGS          := $(COMMON_FLAGS)
LINKER_SCRIPT   := gcc_riscv.ld

include ../../common/GCC/riscv.mk
