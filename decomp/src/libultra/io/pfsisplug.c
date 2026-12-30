/* MATCHING TIER-1 GROUP TU (3 fns): osPfsIsPlug + __osPfsRequestData + __osPfsGetInitData
   union 0x4003f7e0..0x4003fb20 (832 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* --- member 0 (head): osPfsIsPlug --- */
/* ultralib: src/io/pfsisplug.c (iso:osPfsIsPlug, BUILD_VERSION=9) */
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
              u32 ramarray[15];
               u32 pifstatus;
} OSPifRam ;
typedef struct
{
              u8 dummy;
              u8 txsize;
              u8 rxsize;
              u8 cmd;
              u16 button;
              s8 stick_x;
              s8 stick_y;
} __OSContReadFormat;
typedef struct
{
              u8 dummy;
              u8 txsize;
              u8 rxsize;
              u8 cmd;
              u8 typeh;
              u8 typel;
              u8 status;
              u8 dummy1;
} __OSContRequesFormat;
typedef struct
{
              u8 txsize;
              u8 rxsize;
              u8 cmd;
              u8 typeh;
              u8 typel;
              u8 status;
} __OSContRequesFormatShort;
typedef struct
{
              u8 dummy;
              u8 txsize;
              u8 rxsize;
              u8 cmd;
              u8 addrh;
              u8 addrl;
              u8 data[32];
               u8 datacrc;
} __OSContRamReadFormat;
typedef union {
              struct
    {
                  u8 bank;
                  u8 page;
    } inode_t;
              u16 ipage;
} __OSInodeUnit;
typedef struct
{
              u32 game_code;
              u16 company_code;
              __OSInodeUnit start_page;
              u8 status;
              s8 reserved;
              u16 data_sum;
              u8 ext_name[4];
               u8 game_name[16];
} __OSDir;
typedef struct
{
              __OSInodeUnit inode_page[128];
} __OSInode;
typedef struct
{
              u32 repaired;
              u32 random;
              u64 serial_mid;
               u64 serial_low;
               u16 deviceid;
               u8 banks;
               u8 version;
               u16 checksum;
               u16 inverted_checksum;
} __OSPackId;
typedef struct
{
              u8 txsize;
              u8 rxsize;
              u8 cmd;
              u8 address;
              u8 data[8];
} __OSContEepromFormat;
typedef struct
{
              __OSInode inode;
                u8 bank;
                u8 map[(8 * 32)];
} __OSInodeCache;
extern s32 __osEepStatus(OSMesgQueue *, OSContStatus *);
extern u16 __osSumcalc(u8 *ptr, int length);
extern s32 __osIdCheckSum(u16 *ptr, u16 *csum, u16 *icsum);
extern s32 __osRepairPackId(OSPfs *pfs, __OSPackId *badid, __OSPackId *newid);
extern s32 __osCheckPackId(OSPfs *pfs, __OSPackId *temp);
extern s32 __osGetId(OSPfs *pfs);
extern s32 __osCheckId(OSPfs *pfs);
extern s32 __osPfsRWInode(OSPfs *pfs, __OSInode *inode, u8 flag, u8 bank);
extern s32 __osPfsSelectBank(OSPfs *pfs, u8 bank);
extern s32 __osPfsDeclearPage(OSPfs *pfs, __OSInode *inode, int file_size_in_pages, int *first_page, u8 bank, int *decleared, int *last_page);
extern s32 __osPfsReleasePages(OSPfs *pfs, __OSInode *inode, u8 start_page, u8 bank, __OSInodeUnit *last_page);
extern s32 __osBlockSum(OSPfs *pfs, u8 page_no, u16 *sum, u8 bank);
extern s32 __osContRamRead(OSMesgQueue *mq, int channel, u16 address, u8 *buffer);
extern s32 __osContRamWrite(OSMesgQueue *mq, int channel, u16 address, u8 *buffer, int force);
extern void __osPfsGetInitData(u8 *pattern, OSContStatus *data);
extern void __osPackRequestData(u8 cmd);
extern void __osPfsRequestData(u8 cmd);
extern u8 __osContAddressCrc(u16 addr);
extern u8 __osContDataCrc(u8 *data);
extern s32 __osPfsGetStatus(OSMesgQueue *queue, int channel);
extern u8 __osContLastCmd;
extern OSTimer __osEepromTimer;
extern OSMesg __osEepromTimerMsg;
extern OSMesgQueue __osEepromTimerQ;
extern OSPifRam __osEepPifRam;
extern OSPifRam __osContPifRam;
extern OSPifRam __osPfsPifRam;
extern u8 __osMaxControllers;
extern s32 __osEepromRead16K;
extern u8 __osPfsInodeCacheBank;
extern void __osSiGetAccess(void);
extern void __osSiRelAccess(void);
extern int __osSiDeviceBusy(void);
extern void __osSiCreateAccessQueue(void);
extern s32 __osContinitialized;
s32 osPfsIsPlug(OSMesgQueue* mq, u8* pattern) {
    s32 ret = 0;
    OSMesg msg;
    u8 bitpattern;
    OSContStatus contData[4];
    s32 channel;
    u8 bits = 0;
    s32 crcErrorCount = 3;
    __osSiGetAccess();
    do {
        __osPfsRequestData(0);
        ret = __osSiRawStartDma(1, &__osPfsPifRam);
        osRecvMesg(mq, &msg, 1);
        ret = __osSiRawStartDma(0, &__osPfsPifRam);
        osRecvMesg(mq, &msg, 1);
        __osPfsGetInitData(&bitpattern, &contData[0]);
        for (channel = 0; channel < __osMaxControllers; channel++) {
            if ((contData[channel].status & 0x04) == 0) {
                crcErrorCount--;
                break;
            }
        }
        if (channel == __osMaxControllers) {
            crcErrorCount = 0;
        }
    } while (crcErrorCount > 0);
    for (channel = 0; channel < __osMaxControllers; channel++) {
        if ((contData[channel].errno == 0) && ((contData[channel].status & 0x01) != 0)) {
            bits |= (1 << channel);
        }
    }
    __osSiRelAccess();
    *pattern = bits;
    return ret;
}


/* --- member 1: __osPfsRequestData --- */
/* ultralib: src/io/pfsisplug.c (iso:__osPfsRequestData, BUILD_VERSION=9) */
void __osPfsRequestData(u8 cmd) {
    u8* ptr = (u8*)&__osPfsPifRam;
    __OSContRequesFormat requestformat;
    int i;
    __osContLastCmd = cmd;
    __osPfsPifRam.pifstatus = 1;
    requestformat.dummy = 0xff;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = cmd;
    requestformat.typeh = 0xff;
    requestformat.typel = 0xff;
    requestformat.status = 0xff;
    requestformat.dummy1 = 0xff;
    for (i = 0; i < __osMaxControllers; i++) {
        *((__OSContRequesFormat*)ptr) = requestformat;
        ptr += sizeof(__OSContRequesFormat);
    }
    *ptr = 0xfe;
}


/* --- member 2: __osPfsGetInitData --- */
/* ultralib: src/io/controller.c (iso:__osPfsGetInitData, BUILD_VERSION=9) */
void __osPfsGetInitData(u8* pattern, OSContStatus* data) {
    u8* ptr;
    __OSContRequesFormat requestHeader;
    int i;
    u8 bits = 0;
    ptr = (u8*)__osPfsPifRam.ramarray;
    for (i = 0; i < __osMaxControllers; i++, ptr += sizeof(requestHeader), data++) {
        requestHeader = *(__OSContRequesFormat*)ptr;
        data->errno = (((requestHeader).rxsize & 0xC0) >> 4);
        if (data->errno != 0) {
            continue;
        }
        data->type = requestHeader.typel << 8 | requestHeader.typeh;
        data->status = requestHeader.status;
        bits |= 1 << i;
    }
    *pattern = bits;
}

