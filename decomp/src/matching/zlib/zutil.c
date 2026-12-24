/* MATCHING PURE-C TU (3 fns): zlibVersion + zcalloc + zcfree
   0x410d8240..0x410d8294 (84 B, profile=kmc_o3_asn64, .rodata 0x4005c7a8) */
#include "types.h"

extern void *heap_sized_zero_alloc_with_flag_fallback();
extern s32 heap_free_forward_arg_thunk();

const char *zlibVersion(void) {
    return "f5";
}

void *zcalloc(void *opaque, unsigned int fwd_arg1, unsigned int fwd_arg2) {
    return heap_sized_zero_alloc_with_flag_fallback(fwd_arg1, fwd_arg2);
}

void zcfree(void *opaque, void *forward_arg) {
    heap_free_forward_arg_thunk(forward_arg);
    return;
}
