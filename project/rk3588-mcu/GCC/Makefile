# SPDX-License-Identifier: BSD-3-Clause */

# Copyright (c) 2023 Rockchip Electronics Co., Ltd.

PROJECT		:= RK3588
SOC		:= RK3588
CPU		:= -mcpu=cortex-m0

# Default values for linker script parameters
FIRMWARE_CPU_BASE	?= 0x7a00000
DRAM_SIZE		?= 0x200000
LINUX_RPMSG_BASE	?= 0x7c00000
LINUX_RPMSG_SIZE	?= 0x600000

# Preprocessor definitions for linker script generation
LD_DEFINES := -DDRAM_SIZE=$(DRAM_SIZE) \
	      -DLINUX_RPMSG_BASE=$(LINUX_RPMSG_BASE) \
	      -DFIRMWARE_CPU_BASE=$(FIRMWARE_CPU_BASE) \
	      -DLINUX_RPMSG_SIZE=$(LINUX_RPMSG_SIZE)

CFLAGS := -O2 $(LD_DEFINES)
LDFLAGS := --specs=nosys.specs
LINKER_SCRIPT := gcc_m0.ld

-include ../../../middleware/benchmark/benchmark.mk
-include ../../../middleware/rpmsg-lite/rpmsg-lite.mk
include ../../common/GCC/Cortex-M.mk
