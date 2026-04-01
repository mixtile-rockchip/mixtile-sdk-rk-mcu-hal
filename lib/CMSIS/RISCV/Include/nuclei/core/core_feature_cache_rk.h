/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Copyright (c) 2025 Rockchip Electronics Co., Ltd.
 */

#ifndef __CORE_FEATURE_CACHE_RK_H__
#define __CORE_FEATURE_CACHE_RK_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "core_feature_base.h"

#if defined(__CCM_PRESENT) && (__CCM_PRESENT == 1)

#define NUCLEI_CACHELINE            32

__STATIC_INLINE void SInvalICacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (addr & (NUCLEI_CACHELINE - 1)) {
        addr = (addr + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = stop & ~(NUCLEI_CACHELINE - 1);
    }

    if (stop > addr)
        SInvalICacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void SInvalDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (addr & (NUCLEI_CACHELINE - 1)) {
        addr = addr & ~(NUCLEI_CACHELINE - 1);
        SFlushInvalDCacheLines(addr, 1);
        addr = addr + NUCLEI_CACHELINE;
    }

    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = stop & ~(NUCLEI_CACHELINE - 1);
        SFlushInvalDCacheLines(stop, 1);
    }

    if (stop > addr)
        SInvalDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void SFlushDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = (stop + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    addr = addr & ~(NUCLEI_CACHELINE - 1);
    if (stop > addr)
        SFlushDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void SFlushInvalDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = (stop + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    addr = addr & ~(NUCLEI_CACHELINE - 1);
    if (stop > addr)
        SFlushInvalDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}


__STATIC_INLINE void MInvalICacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (addr & (NUCLEI_CACHELINE - 1)) {
        addr = (addr + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = stop & ~(NUCLEI_CACHELINE - 1);
    }

    if (stop > addr)
        MInvalICacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void MInvalDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (addr & (NUCLEI_CACHELINE - 1)) {
        addr = addr & ~(NUCLEI_CACHELINE - 1);
        MFlushInvalDCacheLines(addr, 1);
        addr = addr + NUCLEI_CACHELINE;
    }

    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = stop & ~(NUCLEI_CACHELINE - 1);
        MFlushInvalDCacheLines(stop, 1);
    }

    if (stop > addr)
        MInvalDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void MFlushDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = (stop + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    addr = addr & ~(NUCLEI_CACHELINE - 1);
    if (stop > addr)
        MFlushDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}

__STATIC_INLINE void MFlushInvalDCacheLinesByByte(unsigned long addr, unsigned long size)
{
    unsigned long stop = 0;
    rv_csr_t level;

    level = __RV_CSR_READ_CLEAR(CSR_XSTATUS, XSTATUS_XIE);
    stop = addr + size;
    if (stop & (NUCLEI_CACHELINE - 1)) {
        stop = (stop + NUCLEI_CACHELINE) & ~(NUCLEI_CACHELINE - 1);
    }

    addr = addr & ~(NUCLEI_CACHELINE - 1);
    if (stop > addr)
        MFlushInvalDCacheLines(addr, ((stop - addr) / NUCLEI_CACHELINE));

    __RV_CSR_WRITE(CSR_XSTATUS, level);
}


/* Icache */
/* Note: Only used in M-mode */
#define SCB_EnableICache()                              EnableICache()
#define SCB_DisableICache()                             DisableICache()
#define SCB_EnableDCache()                              EnableDCache()
#define SCB_DisableDCache()                             DisableDCache()

#ifdef RISCV_SMODE
/* S-Mode */
#define SCB_InvalidateICache()                          SInvalICache()
#define SCB_InvalidateICache_by_Addr(addr, dsize)       SInvalICacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_InvalidateDCache()                          SInvalDCache()
#define SCB_InvalidateDCache_by_Addr(addr, dsize)       SInvalDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanDCache()                               SFlushDCache()
#define SCB_CleanDCache_by_Addr(addr, dsize)            SFlushDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanInvalidateDCache_by_Addr(addr, dsize)  SFlushInvalDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanInvalidateDCache()                     SFlushInvalDCache()
#else
/* M-Mode */
#define SCB_InvalidateICache()                          MInvalICache()
#define SCB_InvalidateICache_by_Addr(addr, dsize)       MInvalICacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_InvalidateDCache()                          MInvalDCache()
#define SCB_InvalidateDCache_by_Addr(addr, dsize)       MInvalDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanDCache()                               MFlushDCache()
#define SCB_CleanDCache_by_Addr(addr, dsize)            MFlushDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanInvalidateDCache_by_Addr(addr, dsize)  MFlushInvalDCacheLinesByByte((unsigned long)addr, (unsigned long)dsize)
#define SCB_CleanInvalidateDCache()                     MFlushInvalDCache()
#endif
#endif /* defined(__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1) */

#ifdef __cplusplus
}
#endif
#endif /* __CORE_FEATURE_CACHE_RK_H__ */