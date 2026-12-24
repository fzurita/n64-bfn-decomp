/* MATCHING TIER-1 C FUNCTION: osVirtualToPhysical @ 0x400427c0 (124 B, profile=ido53_o1_mul) */
#include "n64_hw.h"
/* libultra: src/os/virtualtophysical.c (osVirtualToPhysical) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

extern s32 __osProbeTLB();
s32 osVirtualToPhysical(u32 virtAddr) {
    if ((virtAddr >= KSEG0_U) && (virtAddr < KSEG1_U)) {
        return virtAddr & PHYS_ADDR_MASK;
    }
    if ((virtAddr >= KSEG1_U) && (virtAddr < KSEG2_U)) {
        return virtAddr & PHYS_ADDR_MASK;
    }
    return __osProbeTLB(virtAddr);
}
