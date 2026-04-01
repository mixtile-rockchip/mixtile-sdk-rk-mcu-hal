# SPDX-License-Identifier: BSD-3-Clause */

# Copyright (c) 2024 Rockchip Electronics Co., Ltd.

PROJECT         := RK2116
SOC             := RK2116
CORE_VENDOR     := nuclei
CPU             := -march=rv32ima_zicond_zba_zbb_zbc_zbs_zca_zcb_zcmp_zcmt -mabi=ilp32 -mcmodel=medlow
CROSS_COMPILE   ?= riscv64-unknown-elf-
COMMON_FLAGS    := -mtune=nuclei-300-series -DCPU_SERIES=300 -DBOOT_HARTID=0
ASFLAGS         := $(COMMON_FLAGS)
CFLAGS          := $(COMMON_FLAGS)

include ../../common/GCC/riscv.mk
