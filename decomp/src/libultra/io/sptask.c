/* MATCHING TIER-1 GROUP TU (3 fns): _VirtualToPhysicalTask + osSpTaskLoad + osSpTaskStartGo
   union 0x40041480..0x4004176c (748 B, profile=ido53_o1_mul, single link slot at head VMA) */
#include "n64_hw.h"
/* --- member 0 (head): _VirtualToPhysicalTask --- */
/* ultralib: src/io/sptask.c (iso:_VirtualToPhysicalTask, BUILD_VERSION=9) */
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
typedef void (*OSErrorHandler)(s16, s16, ...);
extern OSErrorHandler osSetErrorHandler(OSErrorHandler);
typedef struct {
 u32 type;
 u32 flags;
 u32 ucode_boot;
 u32 ucode_boot_size;
 u32 ucode;
 u32 ucode_size;
 u32 ucode_data;
 u32 ucode_data_size;
 u32 dram_stack;
 u32 dram_stack_size;
 u32 output_buff;
 u32 output_buff_size;
 u32 data_ptr;
 u32 data_size;
 u32 yield_data_ptr;
 u32 yield_data_size;
} OSTask_t;
typedef union {
    OSTask_t t;
    long long int force_structure_alignment;
} OSTask;
typedef u32 OSYieldResult;
extern void osSpTaskLoad(OSTask *tp);
extern void osSpTaskStartGo(OSTask *tp);
extern void osSpTaskYield(void);
extern OSYieldResult osSpTaskYielded(OSTask *tp);
typedef struct __OSEventState
{
    u32 messageQueue;
    u32 message;
} __OSEventState;
extern struct __osThreadTail
{
    OSThread *next;
    OSPri priority;
} __osThreadTail;
extern void __osEnqueueAndYield(OSThread **);
extern void __osDequeueThread(OSThread **, OSThread *);
extern void __osEnqueueThread(OSThread **, OSThread *);
extern OSThread *__osPopThread(OSThread **);
extern void __osDispatchThread(void);
extern void __osCleanupThread(void);
extern void __osSetTimerIntr(OSTime);
extern OSTime __osInsertTimer(OSTimer *);
extern void __osTimerInterrupt(void);
extern u32 __osProbeTLB(void *);
extern int __osSpDeviceBusy(void);
extern u32 __osRunningThread;
extern u32 __osActiveQueue;
extern u32 __osFaultedThread;
extern u32 __osRunQueue;
extern u32 __osTimerList;
extern OSTimer __osBaseTimer;
extern OSTime __osCurrentTime;
extern u32 __osBaseCounter;
extern u32 __osViIntrCount;
extern u32 __osTimerCounter;
extern u32 __osShutdown;
extern OSMesgQueue __osProfTimerQ;
extern u32 __osProfileList;
extern u32 __osProfileListEnd;
extern u32 __osProfileOverflowBin;
extern __OSEventState __osEventStateTab[];
extern void __osTimerServicesInit(void);
extern s32 __osAiDeviceBusy(void);
extern int __osDpDeviceBusy(void);
extern OSTask __osSpTmpTask;
extern void osSpTaskLoad(OSTask* intp);
extern void osSpTaskStartGo(OSTask* tp);
extern OSTask *_VirtualToPhysicalTask(OSTask *intp);
extern void os_writeback_dcache(void *, s32);
OSTask* _VirtualToPhysicalTask(OSTask* intp) {
    OSTask* tp;
    tp = &__osSpTmpTask;
    bcopy(intp, tp, sizeof(OSTask));
    if (tp->t.ucode != 0) {
        tp->t.ucode = (void*)osVirtualToPhysical(tp->t.ucode);
    }
    (void)0;
    if (tp->t.ucode_data != 0) {
        tp->t.ucode_data = (void*)osVirtualToPhysical(tp->t.ucode_data);
    }
    (void)0;
    if (tp->t.dram_stack != 0) {
        tp->t.dram_stack = (void*)osVirtualToPhysical(tp->t.dram_stack);
    }
    (void)0;
    if (tp->t.output_buff != 0) {
        tp->t.output_buff = (void*)osVirtualToPhysical(tp->t.output_buff);
    }
    (void)0;
    if (tp->t.output_buff_size != 0) {
        tp->t.output_buff_size = (void*)osVirtualToPhysical(tp->t.output_buff_size);
    }
    (void)0;
    if (tp->t.data_ptr != 0) {
        tp->t.data_ptr = (void*)osVirtualToPhysical(tp->t.data_ptr);
    }
    (void)0;
    if (tp->t.yield_data_ptr != 0) {
        tp->t.yield_data_ptr = (void*)osVirtualToPhysical(tp->t.yield_data_ptr);
    }
    (void)0;
    return tp;
}


/* --- member 1: osSpTaskLoad --- */
/* ultralib: src/io/sptask.c (osSpTaskLoad) */
void osSpTaskLoad(OSTask* intp) {
    OSTask* tp;
    tp = _VirtualToPhysicalTask(intp);
    if (tp->t.flags & 0x0001) {
        tp->t.ucode_data = tp->t.yield_data_ptr;
        tp->t.ucode_data_size = tp->t.yield_data_size;
        intp->t.flags &= ~0x0001;
        if (tp->t.flags & 0x0004) {
            tp->t.ucode = (u32)IO_READ((u32)intp->t.yield_data_ptr + 0xc00 - 4);
        }
    }
    os_writeback_dcache(tp, sizeof(OSTask));
    __osSpSetStatus((1 << 9) | (1 << 11) | (1 << 13) | (1 << 8));
    while (__osSpSetPc(SP_IMEM_START) == -1) {
    }
    while (__osSpRawStartDma(1, (SP_IMEM_START - sizeof(*tp)), tp, sizeof(OSTask)) == -1) {
    }
    while (__osSpDeviceBusy()) {
    }
    while (__osSpRawStartDma(1, SP_IMEM_START, (u64 *)(u32)tp->t.ucode_boot, tp->t.ucode_boot_size) == -1) {
    }
}


/* --- member 2: osSpTaskStartGo --- */
void osSpTaskStartGo(OSTask *tp) {
    while (__osSpDeviceBusy() != 0) {
    }
    __osSpSetStatus(0x125);
}
