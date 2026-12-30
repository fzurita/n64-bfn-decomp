/* MATCHING TIER-1 C FUNCTION: __osViSwapContext (legacy: fb_vi_flip_latch) @ 0x40042bf0 (860 B, profile=ido53_o1_mul) */
#include "n64_hw.h"
/* ultralib: src/io/viswapcontext.c (BUILD_VERSION=6) */
#define __osViCurr dlctx_head_anchor_w
#define __osViNext dlctx_ring_cursor_pp
#include "libultra_os.h"
extern s32 osMotorStop(OSPfs *);
extern s32 osMotorStart(OSPfs *);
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
          s32 (*handler)(void));
extern void __osGetHWIntrRoutine(OSHWIntr interrupt,
          s32 (**handler)(void));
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
void __osViSwapContext(void);
extern u32 __osViCurr;
extern u32 __osViNext;
extern u32 __additional_scanline;
__OSViContext *__osViGetCurrentContext(void);
void __osViInit(void);
extern OSDevMgr __osViDevMgr;
void __osViSwapContext(void) {
    register OSViMode* vm;
    register __OSViContext* vc;
    u32 origin;
    u32 hStart;
    u32 nomValue;
    u32 field;
    field = 0;
    vc = (__OSViContext *)__osViNext;
    vm = (OSViMode *)(u32)vc->modep;
    field = IO_READ(VI_CURRENT_REG) & 1;
    origin = osVirtualToPhysical((void *)(u32)vc->framep) + (vm->fldRegs[field].origin);
    if (vc->state & 0x02) {
        vc->x.scale |= (vm->comRegs.xScale & ~0xfff);
    } else {
        vc->x.scale = vm->comRegs.xScale;
    }
    if (vc->state & 0x04) {
        nomValue = vm->fldRegs[field].yScale & 0xfff;
        vc->y.scale = vc->y.factor * nomValue;
        vc->y.scale |= vm->fldRegs[field].yScale & ~0xfff;
    } else {
        vc->y.scale = vm->fldRegs[field].yScale;
    }
    hStart = vm->comRegs.hStart;
    if (vc->state & 0x20) {
        hStart = 0;
    }
    if (vc->state & 0x40) {
        vc->y.scale = 0;
        origin = osVirtualToPhysical((void *)(u32)vc->framep);
    }
    if (vc->state & 0x80) {
        vc->y.scale = (vc->y.offset << 0x10) & (0x3ff << 0x10);
        origin = osVirtualToPhysical((void *)(u32)vc->framep);
    }
    IO_WRITE(VI_ORIGIN_REG, origin);
    IO_WRITE(VI_WIDTH_REG, vm->comRegs.width);
    IO_WRITE(VI_BURST_REG, vm->comRegs.burst);
    IO_WRITE(VI_V_SYNC_REG, vm->comRegs.vSync);
    IO_WRITE(VI_H_SYNC_REG, vm->comRegs.hSync);
    IO_WRITE(VI_LEAP_REG, vm->comRegs.leap);
    IO_WRITE(VI_H_START_REG, hStart);
    IO_WRITE(VI_V_START_REG, vm->fldRegs[field].vStart);
    IO_WRITE(VI_V_BURST_REG, vm->fldRegs[field].vBurst);
    IO_WRITE(VI_INTR_REG, vm->fldRegs[field].vIntr);
    IO_WRITE(VI_X_SCALE_REG, vc->x.scale);
    IO_WRITE(VI_Y_SCALE_REG, vc->y.scale);
    IO_WRITE(VI_CONTROL_REG, vc->control);
    __osViNext = (u32)__osViCurr;
    __osViCurr = (u32)(vc);
    *((__OSViContext *)__osViNext) = *((__OSViContext *)__osViCurr);
}

