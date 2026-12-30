/* MATCHING TIER-1 C FUNCTION: __osViInit (legacy: display_mode_params_install_and_vi_start) @ 0x400422f0 (316 B, profile=ido53_o1_mul) */
#include "n64_hw.h"
/* ultralib: src/io/vi.c (iso:__osViInit, BUILD_VERSION=9) */
#define __osViCurr dlctx_head_anchor_w
#define __osViNext dlctx_ring_cursor_pp
#define osTvType osTvType
#include "libultra_os.h"
extern s32 __osMotorAccess(OSPfs *, s32);
extern void bcopy(const void *, void *, int);
extern int bcmp(const void *, const void *, int);
extern void bzero(void *, int);
extern int sprintf(char *s, const char *fmt, ...);
extern void osSyncPrintf(const char *fmt, ...);
extern u32 __osGetCause(void);
extern void __osSetCause(u32);
extern u32 __osGetCompare(void);
extern void __osSetCompare(u32);
extern u32 __osGetConfig(void);
extern void __osSetConfig(u32);
extern void __osSetCount(u32);
extern u32 __osGetSR(void);
extern void __osSetSR(u32);
extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);
extern u32 __osGetWatchLo(void);
extern void __osSetWatchLo(u32);
extern u32 __osSetFpcCsr(u32);
extern u32 __osGetFpcCsr(void);
extern void __osSetHWIntrRoutine(OSHWIntr interrupt,
          s32 (*handler)(void), void *stackEnd);
extern void __osGetHWIntrRoutine(OSHWIntr interrupt,
          s32 (**handler)(void), void **stackEnd);
extern void __osSetGlobalIntMask(OSHWIntr);
extern void __osResetGlobalIntMask(OSHWIntr);
extern u32 __osGetTLBASID(void);
extern u32 __osGetTLBPageMask(s32);
extern u32 __osGetTLBHi(s32);
extern u32 __osGetTLBLo0(s32);
extern u32 __osGetTLBLo1(s32);
extern u32 __osSiGetStatus(void);
extern s32 __osSiRawWriteIo(u32, u32);
extern s32 __osSiRawReadIo(u32, u32 *);
extern s32 __osSiRawStartDma(s32, void *);
extern u32 __osSpGetStatus(void);
extern void __osSpSetStatus(u32);
extern s32 __osSpSetPc(u32);
extern s32 __osSpRawWriteIo(u32, u32);
extern s32 __osSpRawReadIo(u32, u32 *);
extern s32 __osSpRawStartDma(s32, u32, void *, u32);
extern void __osError(s16, s16, ...);
extern OSThread * __osGetCurrFaultedThread(void);
extern OSThread * __osGetNextFaultedThread(OSThread *);
extern void __osGIOInit(s32);
extern void __osGIOInterrupt(s32);
extern void __osGIORawInterrupt(s32);
extern OSThread * __osGetActiveQueue(void);
extern void __osSyncPutChars(int, int, const char *);
extern int __osAtomicDec(unsigned int *p);
extern u32 __osRdbSend(u8 *buf, u32 size, u32 type);
typedef struct
{
              f32 factor;
              u16 offset;
              u32 scale;
} __OSViScale;
typedef struct
{
              u16 state;
              u16 retraceCount;
              u32 framep;
              u32 modep;
              u32 control;
               u32 msgq;
               u32 msg;
               __OSViScale x;
               __OSViScale y;
} __OSViContext;
extern void __osViSwapContext(void);
extern u32 __osViCurr;
extern u32 __osViNext;
extern u32 __additional_scanline;
extern __OSViContext *__osViGetCurrentContext(void);
extern void __osViInit(void);
extern OSDevMgr __osViDevMgr;
extern __OSViContext vi[2];
extern u32 __osViCurr;
extern u32 __osViNext;
void __osViInit(void) {
    bzero(vi, sizeof(vi));
    __osViCurr = (u32)(&vi[0]);
    __osViNext = (u32)(&vi[1]);
    ((__OSViContext *)__osViNext)->retraceCount = 1;
    ((__OSViContext *)__osViCurr)->retraceCount = 1;
    ((__OSViContext *)__osViNext)->framep = KSEG0;
    ((__OSViContext *)__osViCurr)->framep = KSEG0;
    if (osTvType == 0) {
        ((__OSViContext *)__osViNext)->modep = (u32)&osViModePalLan1;
    } else if (osTvType == 2) {
        ((__OSViContext *)__osViNext)->modep = (u32)&osViModeMpalLan1;
    } else {
        ((__OSViContext *)__osViNext)->modep = (u32)&osViModeNtscLan1;
    }
    ((__OSViContext *)__osViNext)->state = 0x20;
    ((__OSViContext *)__osViNext)->control = ((OSViMode *)((__OSViContext *)__osViNext)->modep)->comRegs.ctrl;
    while (IO_READ(VI_CURRENT_REG) > 10) {
    }
    IO_WRITE(VI_CONTROL_REG, 0);
    __osViSwapContext();
}

