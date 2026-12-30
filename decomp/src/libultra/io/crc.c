/* MATCHING TIER-1 GROUP TU (2 fns): __osContAddressCrc + __osContDataCrc
   union 0x4003f3c0..0x4003f540 (384 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* --- member 0 (head): __osContAddressCrc --- */
/* ultralib: src/io/crc.c (iso:__osContAddressCrc, BUILD_VERSION=6) */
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
extern u8 __osContDataCrc(u8 *data);
extern u8 __osContAddressCrc(u16 addr);
u8 __osContAddressCrc(u16 addr) {
    u8 temp = 0;
    u8 crcTapVal;
    int i;
    for (i = 0; i < 16; i++) {
        crcTapVal = (temp & 0x10) ? 0x15 : 0;
        temp <<= 1;
        temp |= (u8)((addr & 0x400) ? 1 : 0);
        addr <<= 1;
        temp ^= crcTapVal;
    }
    return temp & 0x1f;
}


/* --- member 1: __osContDataCrc --- */
/* ultralib: src/io/crc.c (iso:__osContDataCrc, BUILD_VERSION=6) */
u8 __osContDataCrc(u8 *data) {
    u8 temp = 0;
    u8 crcPolyMask;
    int i;
    int j;
    for (i = 0; i <= 32; i++) {
        for (j = 7; j > -1; j--) {
            crcPolyMask = (temp & 0x80) ? 0x85 : 0;
            temp <<= 1;
            if (i == 32) {
                temp &= -1;
            } else {
                temp |= ((*data & (1 << j)) ? 1 : 0);
            }
            temp ^= crcPolyMask;
        }
        data++;
    }
    return temp;
}

