/* MATCHING TIER-1 GROUP TU (3 fns): __osLeoInterrupt + __osLeoAbnormalResume + __osLeoResume
   union 0x4003d5d0..0x4003de48 (2168 B, profile=ido53_o1_mul, single link slot at head VMA) */
#include "n64_hw.h"
/* --- member 0 (head): __osLeoInterrupt --- */
/* ultralib: src/io/leointerrupt.c (iso:__osLeoInterrupt, BUILD_VERSION=9) */
#define __osEPiRawStartDma osEPiRawStartDma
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
extern OSDevMgr __osPiDevMgr;
extern u32 __osCurrentHandle[];
extern OSPiHandle CartRomHandle;
extern OSPiHandle LeoDiskHandle;
extern OSMesgQueue __osPiAccessQueue;
extern u32 __osPiAccessQueueEnabled;
extern int __osPiDeviceBusy(void);
extern void __osDevMgrMain(void *);
extern void __osPiCreateAccessQueue(void);
extern void __osPiRelAccess(void);
extern void __osPiGetAccess(void);
extern s32 __osPiRawStartDma(s32, u32 , void *, u32 );
extern s32 __osPiRawWriteIo(u32, u32);
extern s32 __osPiRawReadIo(u32, u32 *);
extern s32 __osEPiRawWriteIo(OSPiHandle *, u32 , u32);
extern s32 __osEPiRawReadIo(OSPiHandle *, u32 , u32 *);
extern s32 __osEPiRawStartDma(OSPiHandle *, s32 , u32 , void *, u32 );
extern OSMesgQueue *osPiGetCmdQueue(void);
extern u32 __osDiskHandle;
extern u8 leoDiskStack[4096];
extern void __osLeoAbnormalResume(void);
extern void __osLeoResume(void);
extern void os_thread_enqueue(OSThread **, OSThread *);
extern OSThread *os_thread_pop(OSThread **);
extern u32 os_run_queue;
s32 __osLeoInterrupt(void) {
    u32 stat = 0;
    volatile u32 pi_stat;
    u32 bm_stat;
    __OSTranxInfo *info = &((OSPiHandle *)__osDiskHandle)->transferInfo;
    __OSBlockInfo *blockInfo = &info->block[info->blockNum];
    pi_stat = IO_READ(PI_STATUS_REG);
    if (pi_stat & (1 << 0)) {
        __OSGlobalIntMask = __OSGlobalIntMask & ~0x00000800;
        blockInfo->errStatus = 29;
        __osLeoResume();
        return 1;
    }
    {
        pi_stat = IO_READ(PI_STATUS_REG);
        while (pi_stat & ((1 << 1) | (1 << 0))) pi_stat = IO_READ(PI_STATUS_REG);
    }
    (void)0;
    stat = IO_READ(LEO_STATUS_REG);
    if (stat & 0x02000000) {
        {
            pi_stat = IO_READ(PI_STATUS_REG);
            while (pi_stat & ((1 << 1) | (1 << 0))) pi_stat = IO_READ(PI_STATUS_REG);
        }
        (void)0;
        IO_WRITE(LEO_BM_CTL_REG, info->bmCtlShadow | 0x01000000);
        blockInfo->errStatus = 0;
        return 0;
    }
    if (info->cmdType == 2) {
        return 1;
    }
    if (stat & 0x08000000) {
        {
            pi_stat = IO_READ(PI_STATUS_REG);
            while (pi_stat & ((1 << 1) | (1 << 0))) pi_stat = IO_READ(PI_STATUS_REG);
        }
        (void)0;
        stat = IO_READ(LEO_STATUS_REG);
        blockInfo->errStatus = 22;
        __osLeoResume();
        IO_WRITE(PI_STATUS_REG, (1 << 1));
        __OSGlobalIntMask |= 0x00100401;
        return 1;
    }
    if (info->cmdType == 1) {
        if ((stat & 0x40000000) == 0) {
            if (info->sectorNum + 1 != info->transferMode * 85) {
                blockInfo->errStatus = 24;
                __osLeoAbnormalResume();
                return 1;
            }
            IO_WRITE(PI_STATUS_REG, (1 << 1));
            __OSGlobalIntMask |= 0x00100401;
            blockInfo->errStatus = 0;
            __osLeoResume();
            return 1;
        } else {
            blockInfo->dramAddr = (u32)blockInfo->dramAddr + blockInfo->sectorSize;
            info->sectorNum++;
            __osEPiRawStartDma((OSPiHandle *)__osDiskHandle, 1, LEO_SECTOR_BUFF, (void *)(u32)blockInfo->dramAddr, blockInfo->sectorSize);
            return 1;
        }
    } else if (info->cmdType == 0) {
        if (info->transferMode == 3) {
            if (info->sectorNum > (s32)blockInfo->C1ErrNum + 17) {
                blockInfo->errStatus = 0;
                __osLeoAbnormalResume();
                return 1;
            }
            if ((stat & 0x40000000) == 0) {
                blockInfo->errStatus = 23;
                __osLeoAbnormalResume();
                return 1;
            }
        } else {
            blockInfo->dramAddr = (u32)blockInfo->dramAddr + blockInfo->sectorSize;
        }
        bm_stat = IO_READ(LEO_BM_CTL_REG);
        if ((bm_stat & 0x00200000 && bm_stat & 0x00400000) || bm_stat & 0x02000000) {
            if (blockInfo->C1ErrNum > 3) {
                if (info->transferMode != 3 || info->sectorNum > 0x52) {
                    blockInfo->errStatus = 23;
                    __osLeoAbnormalResume();
                    return 1;
                }
            } else {
                int errNum = blockInfo->C1ErrNum;
                blockInfo->C1ErrSector[errNum] = info->sectorNum + 1;
            }
            blockInfo->C1ErrNum++;
        }
        if (stat & 0x10000000) {
            if (info->sectorNum + 1 != 88) {
                blockInfo->errStatus = 24;
                __osLeoAbnormalResume();
            }
            if (info->transferMode == 2 && info->blockNum == 0) {
                info->blockNum = 1;
                info->sectorNum = -1;
                info->block[1].dramAddr = (u32)info->block[1].dramAddr - info->block[1].sectorSize;
                blockInfo->errStatus = 22;
            } else {
                IO_WRITE(PI_STATUS_REG, (1 << 1));
                __OSGlobalIntMask |= 0x00100401;
                info->cmdType = 2;
                blockInfo->errStatus = 0;
            }
            __osEPiRawStartDma((OSPiHandle *)__osDiskHandle, 0, LEO_C2_BUFF, (void *)(u32)blockInfo->C2Addr, blockInfo->sectorSize * 4);
            return 1;
        }
        if (info->sectorNum == -1 && info->transferMode == 2 && info->blockNum == 1) {
            __OSBlockInfo *bptr = &info->block[0];
            if (bptr->C1ErrNum == 0) {
                if (((u32 *)(u32)bptr->C2Addr)[0] | ((u32 *)(u32)bptr->C2Addr)[1] | ((u32 *)(u32)bptr->C2Addr)[2] | ((u32 *)(u32)bptr->C2Addr)[3]) {
                    bptr->errStatus = 24;
                    __osLeoAbnormalResume();
                    return 1;
                }
            }
            bptr->errStatus = 0;
            __osLeoResume();
        }
        info->sectorNum++;
        if (stat & 0x40000000) {
            if (info->sectorNum > 0x54) {
                blockInfo->errStatus = 24;
                __osLeoAbnormalResume();
                return 1;
            }
            __osEPiRawStartDma((OSPiHandle *)__osDiskHandle, 0, LEO_SECTOR_BUFF, (void *)(u32)blockInfo->dramAddr, blockInfo->sectorSize);
            blockInfo->errStatus = 0;
            return 1;
        } else if (info->sectorNum <= 0x54) {
            blockInfo->errStatus = 24;
            __osLeoAbnormalResume();
            return 1;
        }
        return 1;
    } else {
        blockInfo->errStatus = 4;
        __osLeoAbnormalResume();
        return 1;
    }
}


/* --- member 1: __osLeoAbnormalResume --- */
/* ultralib: leointerrupt (__osLeoAbnormalResume) */
void __osLeoAbnormalResume(void) {
    __OSTranxInfo *info;
    volatile u32 pi_stat;
    info = &((OSPiHandle *)__osDiskHandle)->transferInfo;
    {
        pi_stat = IO_READ(PI_STATUS_REG);
        while (pi_stat & ((1 << 1) | (1 << 0))) pi_stat = IO_READ(PI_STATUS_REG);
    }
    (void)0;
    IO_WRITE(LEO_BM_CTL_REG, info->bmCtlShadow | 0x10000000);
    {
        pi_stat = IO_READ(PI_STATUS_REG);
        while (pi_stat & ((1 << 1) | (1 << 0))) pi_stat = IO_READ(PI_STATUS_REG);
    }
    (void)0;
    IO_WRITE(LEO_BM_CTL_REG, info->bmCtlShadow);
    __osLeoResume();
    IO_WRITE(PI_STATUS_REG, (1 << 1));
    __OSGlobalIntMask |= 0x00100401;
}

/* --- member 2: __osLeoResume --- */
/* ultralib: src/io/leointerrupt.c (iso:__osLeoResume, BUILD_VERSION=9) */
#define __osEnqueueThread os_thread_enqueue
#define __osPopThread os_thread_pop
#define __osRunQueue os_run_queue
void __osLeoResume(void) {
    __OSEventState *es = &__osEventStateTab[8];
    OSMesgQueue *mq = (OSMesgQueue *)(u32)es->messageQueue;
    s32 last;
    if (mq == 0 || (((mq)->validCount) >= (mq)->msgCount)) {
        return;
    }
    last = (mq->first + mq->validCount) % mq->msgCount;
    ((OSMesg *)(u32)mq->msg)[last] = (OSMesg)(u32)es->message;
    mq->validCount++;
    if (((OSThread *)(u32)mq->mtqueue)->next != 0) {
        __osEnqueueThread(((OSThread **)&__osRunQueue), __osPopThread(&mq->mtqueue));
    }
}

