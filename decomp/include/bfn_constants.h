#ifndef BFN_CONSTANTS_H
#define BFN_CONSTANTS_H

/*
 * Common sentinel values, IEEE-754 single-precision math/trig constants,
 * and fixed-point scale factors for BFN64 (NNAE, N64).
 *
 * All float macros preserve the exact IEEE-754 single-precision bit pattern
 * emitted in the retail ROM so GCC 2.95.1 / IDO 5.3 codegen stays byte-exact.
 */

/* Common invalid-index / invalid-handle sentinels & index masks */
#define INVALID_IDX_U8      0xFF
#define INVALID_IDX_U16     0xFFFF
#define INVALID_IDX_U16_U   0xFFFFU
#define INVALID_HANDLE_U32  0xFFFFFFFFU
#define MASK_14BIT          0x3FFF

/* Exact IEEE-754 single-precision math & trigonometry constants */
#define PI_F                3.1415927f
#define TWO_PI_F            6.2831855f
#define HALF_PI_F           1.5707964f
#define DEG2RAD_F           0.017453292f
#define RAD2DEG_F           57.29578f
#define SQRT2_F             1.414213562f
#define INV_SQRT2_F         0.70710677f

/* Exact IEEE-754 single-precision fixed-point reciprocal scale factors */
#define FX_INV_128          0.0078125f       /* 1 / 128   (2^-7)  */
#define FX_INV_256          0.00390625f      /* 1 / 256   (2^-8)  */
#define FX_INV_4096         0.00024414062f   /* 1 / 4096  (2^-12) */
#define FX_INV_32768        0.000030517578f  /* 1 / 32768 (2^-15) */

#endif /* BFN_CONSTANTS_H */
