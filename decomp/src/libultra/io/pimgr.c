/* MATCHING TIER-1 C FUNCTION: osCreatePiManager (legacy: osCreatePiManager) @ 0x4003fc70 (392 B, profile=ido53_o1_mul) */
/* ultralib: src/io/pimgr.c (orig, BUILD_VERSION=6) */
#define __osDisableInt os_disable_interrupts
#define __osPiAccessQueueEnabled pi_devmgr_mutex_flag_w
#define __osRestoreInt os_enable_interrupts
#define osPiRawStartDma __osPiRawStartDma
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
extern OSDevMgr __osPiDevMgr;
extern u32 __osCurrentHandle[];
extern OSPiHandle CartRomHandle;
extern OSPiHandle LeoDiskHandle;
extern OSMesgQueue __osPiAccessQueue;
extern u32 __osPiAccessQueueEnabled;
int __osPiDeviceBusy(void);
void __osDevMgrMain(void *);
void __osPiCreateAccessQueue(void);
void __osPiRelAccess(void);
void __osPiGetAccess(void);
s32 osPiRawStartDma(s32, u32 , void *, u32 );
s32 osPiRawWriteIo(u32, u32);
s32 osPiRawReadIo(u32, u32 *);
s32 osEPiRawWriteIo(OSPiHandle *, u32 , u32);
s32 osEPiRawReadIo(OSPiHandle *, u32 , u32 *);
s32 osEPiRawStartDma(OSPiHandle *, s32 , u32 , void *, u32 );
OSMesgQueue *osPiGetCmdQueue(void);
typedef struct {
 unsigned type : 6;
 unsigned length : 2;
 char buf[3];
} rdbPacket;
extern unsigned int __osRdbWriteOK;
extern unsigned int __osRdbSendMessage;
static OSThread piThread ;
static u64 piThreadStack[(((4096) + 7) & ~7) / sizeof(u64)] ;
static OSMesgQueue piEventQueue ;
static OSMesg piEventBuf[1];
OSDevMgr __osPiDevMgr = { 0 };
u32 __osPiTable = 0;
extern OSPiHandle CartRomHandle;
extern OSPiHandle LeoDiskHandle;
u32 __osCurrentHandle[2] = { (u32)&CartRomHandle, (u32)&LeoDiskHandle };
void osCreatePiManager(OSPri pri, OSMesgQueue* cmdQ, OSMesg* cmdBuf, s32 cmdMsgCnt) {
    u32 savedMask;
    OSPri oldPri;
    OSPri myPri;
    if (__osPiDevMgr.active) {
        return;
    }
    osCreateMesgQueue(cmdQ, cmdBuf, cmdMsgCnt);
    osCreateMesgQueue(&piEventQueue, (OSMesg*)piEventBuf, 1);
    if (!__osPiAccessQueueEnabled) {
        __osPiCreateAccessQueue();
    }
    osSetEventMesg(8, &piEventQueue, (OSMesg)0x22222222);
    oldPri = -1;
    myPri = osGetThreadPri(0);
    if (myPri < pri) {
        oldPri = myPri;
        osSetThreadPri(0, pri);
    }
    savedMask = __osDisableInt();
    __osPiDevMgr.active = 1;
    __osPiDevMgr.thread = (u32)&piThread;
    __osPiDevMgr.cmdQueue = (u32)cmdQ;
    __osPiDevMgr.evtQueue = (u32)&piEventQueue;
    __osPiDevMgr.acsQueue = (u32)&__osPiAccessQueue;
    __osPiDevMgr.dma = osPiRawStartDma;
    __osPiDevMgr.edma = osEPiRawStartDma;
    osCreateThread(&piThread, 0, __osDevMgrMain, &__osPiDevMgr, &((u8 *)(piThreadStack))[sizeof(piThreadStack)], pri);
    osStartThread(&piThread);
    __osRestoreInt(savedMask);
    if (oldPri != -1) {
        osSetThreadPri(0, oldPri);
    }
}

