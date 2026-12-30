/* MATCHING TIER-1 GROUP TU (3 fns): osCreateViManager + viMgrMain + viMgrMain_epilogue_tail
   union 0x40042450..0x400427a4 (852 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* ultralib: src/io/vimgr.c (premerged 3 fns, BUILD_VERSION=6) */
#define __osDisableInt os_disable_interrupts
#define __osRestoreInt os_enable_interrupts
#define osGetCount os_get_count
#define OS_MESG_TYPE_BASE     10
#define OS_MESG_TYPE_VRETRACE (OS_MESG_TYPE_BASE + 3)
#define OS_MESG_TYPE_COUNTER  (OS_MESG_TYPE_BASE + 4)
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
typedef void (*OSErrorHandler)(s16, s16, ...);
OSErrorHandler osSetErrorHandler(OSErrorHandler);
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
OSDevMgr __osViDevMgr = { 0 };
static OSThread viThread;
static u64 viThreadStack[(((4096) + 7) & ~7) / sizeof(u64)] ;
static OSMesgQueue viEventQueue ;
static OSMesg viEventBuf[5] ;
static OSIoMesg viRetraceMsg ;
static OSIoMesg viCounterMsg ;
void viMgrMain(void* arg);
void osCreateViManager(OSPri pri) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;
    if (__osViDevMgr.active) {
        return;
    }
    __osTimerServicesInit();
    osCreateMesgQueue(&viEventQueue, viEventBuf, ((s32)(sizeof(viEventBuf) / sizeof(viEventBuf[0]))));
    viRetraceMsg.hdr.type = ((10) + 3);
    viRetraceMsg.hdr.pri = 0;
    viRetraceMsg.hdr.retQueue = 0;
    viCounterMsg.hdr.type = ((10) + 4);
    viCounterMsg.hdr.pri = 0;
    viCounterMsg.hdr.retQueue = 0;
    osSetEventMesg(7, &viEventQueue, &viRetraceMsg);
    osSetEventMesg(3, &viEventQueue, &viCounterMsg);
    oldPri = -1;
    myPri = osGetThreadPri(0);
    if (myPri < pri) {
        oldPri = myPri;
        osSetThreadPri(0, pri);
    }
    savedMask = __osDisableInt();
    __osViDevMgr.active = 1;
    __osViDevMgr.thread = (u32)&viThread;
    __osViDevMgr.cmdQueue = (u32)&viEventQueue;
    __osViDevMgr.evtQueue = (u32)&viEventQueue;
    __osViDevMgr.acsQueue = 0;
    __osViDevMgr.dma = 0;
    __osViDevMgr.edma = 0;
    osCreateThread(&viThread, 0, viMgrMain, &__osViDevMgr, &((u8 *)(viThreadStack))[sizeof(viThreadStack)], pri);
    __osViInit();
    osStartThread(&viThread);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(0, oldPri);
    }
}
void viMgrMain(void* arg) {
    __OSViContext* vc;
    OSDevMgr* dm;
    OSIoMesg* mb;
    static u16 retrace;
    s32 first;
    u32 count;
    mb = 0;
    first = 0;
    vc = __osViGetCurrentContext();
    retrace = vc->retraceCount;
    if (retrace == 0) {
        retrace = 1;
    }
    dm = (OSDevMgr*)arg;
    while (1) {
        osRecvMesg((OSMesgQueue *)(u32)dm->evtQueue, (OSMesg)&mb, 1);
        switch (mb->hdr.type) {
            case OS_MESG_TYPE_VRETRACE:
                __osViSwapContext();
                retrace--;
                if (retrace == 0) {
                    vc = __osViGetCurrentContext();
                    if (vc->msgq != 0) {
                        osSendMesg((OSMesgQueue *)(u32)vc->msgq, (OSMesg)(u32)vc->msg, 0);
                    }
                    retrace = vc->retraceCount;
                }
                __osViIntrCount++;
                if (first) {
                    count = osGetCount();
                    __osCurrentTime = count;
                    first = 0;
                }
                count = __osBaseCounter;
                __osBaseCounter = osGetCount();
                count = __osBaseCounter - count;
                __osCurrentTime = __osCurrentTime + count;
                break;
            case OS_MESG_TYPE_COUNTER:
                __osTimerInterrupt();
                break;
            default:
                break;
        }
    }
}

