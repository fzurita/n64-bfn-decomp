/* MATCHING TIER-1 C FUNCTION: osCartRomInit @ 0x4003fe00 (244 B, profile=ido53_o1_mul) */
#include "n64_hw.h"
/* ultralib: src/io/cartrominit.c (orig, BUILD_VERSION=6) */
#define __osDisableInt os_disable_interrupts
#define __osRestoreInt os_enable_interrupts
#define osPiRawReadIo __osPiRawReadIo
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
OSPiHandle CartRomHandle ;
OSPiHandle* osCartRomInit(void) {
    u32 domain = 0;
    u32 saveMask;
    if (CartRomHandle.baseAddress == ((u32)(CART_ROM_BASE)|KSEG1))
        return &CartRomHandle;
    CartRomHandle.type = 0;
    CartRomHandle.baseAddress = ((u32)(CART_ROM_BASE)|KSEG1);
    osPiRawReadIo(0, &domain);
    CartRomHandle.latency = domain & 0xff;
    CartRomHandle.pulse = (domain >> 8) & 0xff;
    CartRomHandle.pageSize = (domain >> 0x10) & 0xf;
    CartRomHandle.relDuration = (domain >> 0x14) & 0xf;
    CartRomHandle.domain = 0;
    CartRomHandle.speed = 0;
    bzero(&CartRomHandle.transferInfo, sizeof(__OSTranxInfo));
    saveMask = __osDisableInt();
    CartRomHandle.next = (u32)__osPiTable;
    __osPiTable = (u32)(&CartRomHandle);
    __osRestoreInt(saveMask);
    return &CartRomHandle;
}

