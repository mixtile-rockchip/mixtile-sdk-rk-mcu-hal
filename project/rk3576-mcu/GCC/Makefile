# SPDX-License-Identifier: BSD-3-Clause */

# Copyright (c) 2023 Rockchip Electronics Co., Ltd.

PROJECT		:= RK3576
SOC		:= RK3576
CPU		:= -mcpu=cortex-m0

# Default values for linker script parameters
FIRMWARE_CPU_BASE	?= 0x7a00000
DRAM_SIZE		?= 0x200000
LINUX_RPMSG_BASE	?= 0x7c00000
LINUX_RPMSG_SIZE	?= 0x600000
SRAM_BASE		?= 0x00000000

LD_DEFINES := -DDRAM_SIZE=$(DRAM_SIZE) \
	      -DLINUX_RPMSG_BASE=$(LINUX_RPMSG_BASE) \
	      -DFIRMWARE_BASE=$(FIRMWARE_CPU_BASE) \
	      -DLINUX_RPMSG_SIZE=$(LINUX_RPMSG_SIZE) \
	      -DSRAM_BASE=$(SRAM_BASE)

# BUS M0
CFLAGS := -O2 $(LD_DEFINES)
LDFLAGS := --specs=nosys.specs
LINKER_SCRIPT := gcc_bus_m0.ld

# PMU M0
# CFLAGS := -Os
# LDFLAGS := --specs=nano.specs
# LINKER_SCRIPT := gcc_pmu_m0.ld

-include ../../../middleware/benchmark/benchmark.mk
-include ../../../middleware/rpmsg-lite/rpmsg-lite.mk
include ../../common/GCC/Cortex-M.mk
