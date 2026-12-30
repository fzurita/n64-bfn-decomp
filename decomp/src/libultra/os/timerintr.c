/* MATCHING TIER-1 GROUP TU (4 fns): __osTimerServicesInit + __osTimerInterrupt + __osSetTimerIntr + __osInsertTimer
   union 0x40041e70..0x40042270 (1024 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* --- member 0 (head): __osTimerServicesInit --- */
/* ultralib: src/os/timerintr.c (isoglb:__osTimerServicesInit, BUILD_VERSION=9) */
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
OSTime __osCurrentTime;
u32 __osBaseCounter;
u32 __osViIntrCount;
u32 __osTimerCounter;
OSTimer __osBaseTimer;
u32 __osTimerList = (u32)&__osBaseTimer;
extern void __osTimerInterrupt(void);
extern void __osSetTimerIntr(OSTime tim);
extern OSTime __osInsertTimer(OSTimer* t);
extern u32 os_timer_counter_w;
extern u32 os_get_count(void);
extern u32 os_disable_interrupts(void);
extern void os_enable_interrupts(u32);
void __osTimerServicesInit(void) {
    __osCurrentTime = 0;
    __osBaseCounter = 0;
    __osViIntrCount = 0;
    ((OSTimer *)__osTimerList)->prev = (OSTimer *)__osTimerList;
    ((OSTimer *)__osTimerList)->next = ((OSTimer *)__osTimerList)->prev;
    ((OSTimer *)__osTimerList)->interval = ((OSTimer *)__osTimerList)->value = 0;
    ((OSTimer *)__osTimerList)->mq = 0;
    ((OSTimer *)__osTimerList)->msg = 0;
}


/* --- member 1: __osTimerInterrupt --- */
/* ultralib: src/os/timerintr.c (iso:__osTimerInterrupt, BUILD_VERSION=9) */
#define __osTimerCounter os_timer_counter_w
#define osGetCount os_get_count
void __osTimerInterrupt(void) {
    OSTimer* t;
    u32 count;
    u32 elapsed_cycles;
    if ((u32)((OSTimer *)__osTimerList)->next == __osTimerList) {
        return;
    }
    for (;;) {
        t = (OSTimer *)(u32)((OSTimer *)__osTimerList)->next;
        if ((u32)t == __osTimerList) {
            __osSetCompare(0);
            __osTimerCounter = 0;
            break;
        }
        count = osGetCount();
        elapsed_cycles = count - __osTimerCounter;
        __osTimerCounter = count;
        if (elapsed_cycles < t->value) {
            t->value -= elapsed_cycles;
            __osSetTimerIntr(t->value);
            break;
        }
        ((OSTimer *)(u32)t->prev)->next = t->next;
        ((OSTimer *)(u32)t->next)->prev = t->prev;
        t->next = 0;
        t->prev = 0;
        if (t->mq != 0) {
            osSendMesg((OSMesgQueue *)(u32)t->mq, (OSMesg)(u32)t->msg, 0);
        }
    __ProfDone:
        if (t->interval != 0) {
            t->value = t->interval;
            __osInsertTimer(t);
        }
    }
}


/* --- member 2: __osSetTimerIntr --- */
/* ultralib: src/os/timerintr.c (iso:__osSetTimerIntr, BUILD_VERSION=7) */
#define __osDisableInt os_disable_interrupts
#define __osRestoreInt os_enable_interrupts
void __osSetTimerIntr(OSTime tim) {
    OSTime NewTime;
    u32 savedMask;
    savedMask = __osDisableInt();
    __osTimerCounter = osGetCount();
    NewTime = __osTimerCounter + tim;
    __osSetCompare(NewTime);
    __osRestoreInt(savedMask);
}


/* --- member 3: __osInsertTimer --- */
/* ultralib: src/os/timerintr.c (iso:__osInsertTimer, BUILD_VERSION=9) */
OSTime __osInsertTimer(OSTimer* t) {
    OSTimer* timep;
    OSTime tim;
    u32 savedMask = __osDisableInt();
    timep = (OSTimer *)(u32)((OSTimer *)__osTimerList)->next;
    tim = t->value;
    for (; (u32)timep != __osTimerList && tim > timep->value; timep = (OSTimer *)(u32)timep->next) {
        tim -= timep->value;
    }
    t->value = tim;
    if ((u32)timep != __osTimerList) {
        timep->value -= tim;
    }
    t->next = (u32)timep;
    t->prev = timep->prev;
    ((OSTimer *)(u32)timep->prev)->next = (u32)t;
    timep->prev = (u32)t;
    __osRestoreInt(savedMask);
    return tim;
}

