#ifndef BFN_OVL_TYPES_H
#define BFN_OVL_TYPES_H

/*
 * Shared foundational math & overlay runtime types for BFN64.
 */

#include "types.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

#ifndef BFN_QUAT_DEFINED
#define BFN_QUAT_DEFINED
typedef struct Quat {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;
#endif

typedef struct ColorRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;

typedef struct ScreenDim {
    u16 w;
    u16 h;
} ScreenDim;

typedef struct PadSlotRec {
    u16 btns;
    s8 stick_x;
    s8 stick_y;
    u8 status;
    u8 pad05;
} PadSlotRec;

#endif /* BFN_OVL_TYPES_H */
