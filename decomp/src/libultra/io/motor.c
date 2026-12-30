/* MATCHING TIER-1 GROUP TU (4 fns): osMotorStop + osMotorStart + _MakeMotorData + osMotorInit
   union 0x4003e560..0x4003ecf8 (1944 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* --- member 0 (head): osMotorStop --- */
/* ultralib: src/io/motor.c (iso:osMotorStop, BUILD_VERSION=6) */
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
              u16 address;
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
extern s32 __osPfsSelectBank(OSPfs *pfs);
extern s32 __osPfsDeclearPage(OSPfs *pfs, __OSInode *inode, int file_size_in_pages, int *first_page, u8 bank, int *decleared, int *last_page);
extern s32 __osPfsReleasePages(OSPfs *pfs, __OSInode *inode, u8 start_page, u16 *sum, u8 bank, __OSInodeUnit *last_page, int flag);
extern s32 __osBlockSum(OSPfs *pfs, u8 page_no, u16 *sum, u8 bank);
extern s32 __osContRamRead(OSMesgQueue *mq, int channel, u16 address, u8 *buffer);
extern s32 __osContRamWrite(OSMesgQueue *mq, int channel, u16 address, u8 *buffer, int force);
extern void __osContGetInitData(u8 *pattern, OSContStatus *data);
extern void __osPackRequestData(u8 cmd);
extern void __osPfsRequestData(u8 cmd);
extern void __osPfsGetInitData(u8* pattern, OSContStatus* data);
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
extern OSPifRam _MotorStopData[4];
extern OSPifRam _MotorStartData[4];
extern OSPifRam motor_stop_data_word[4];
extern u8 _motorstopbuf[32];
extern u8 _motorstartbuf[32];
extern u8 motor_stop_buf_word[32];
extern u32 __osMotorinitialized[4];
extern s32 osMotorStart(OSPfs *pfs);
extern void _MakeMotorData(int channel, u16 address, u8 *buffer, OSPifRam *mdata);
extern s32 osMotorInit(OSMesgQueue* mq, OSPfs* pfs, int channel);
s32 osMotorStop(OSPfs *pfs) {
    int i;
    s32 ret;
    u8 *ptr;
    __OSContRamReadFormat ramreadformat;
    ptr = (u8 *)&__osPfsPifRam;
    if (!__osMotorinitialized[pfs->channel]) {
        return 5;
    }
    __osSiGetAccess();
    __osContLastCmd = 3;
    __osSiRawStartDma(1, &_MotorStopData[pfs->channel]);
    osRecvMesg((OSMesgQueue *)(u32)pfs->queue, 0, 1);
    ret = __osSiRawStartDma(0, &__osPfsPifRam);
    osRecvMesg((OSMesgQueue *)(u32)pfs->queue, 0, 1);
    ptr = (u8 *)&__osPfsPifRam;
    if (pfs->channel != 0) {
        for (i = 0; i < pfs->channel; i++) {
            ptr++;
        }
    }
    ramreadformat = *(__OSContRamReadFormat *)ptr;
    ret = (((ramreadformat).rxsize & 0xC0) >> 4);
    if (ret == 0 && __osContDataCrc((u8*)&_motorstopbuf) != ramreadformat.datacrc) {
        ret = 0x4;
    }
    __osSiRelAccess();
    return ret;
}

/* --- member 1: osMotorStart --- */
/* ultralib: src/io/motor.c (iso:osMotorStop, BUILD_VERSION=6) */
#define _MotorStartData motor_stop_data_word
#define _motorstartbuf motor_stop_buf_word
s32 osMotorStart(OSPfs *pfs) {
    int i;
    s32 ret;
    u8 *ptr;
    __OSContRamReadFormat ramreadformat;
    ptr = (u8 *)&__osPfsPifRam;
    if (!__osMotorinitialized[pfs->channel]) {
        return 5;
    }
    __osSiGetAccess();
    __osContLastCmd = 3;
    __osSiRawStartDma(1, &_MotorStartData[pfs->channel]);
    osRecvMesg((OSMesgQueue *)(u32)pfs->queue, 0, 1);
    ret = __osSiRawStartDma(0, &__osPfsPifRam);
    osRecvMesg((OSMesgQueue *)(u32)pfs->queue, 0, 1);
    ptr = (u8 *)&__osPfsPifRam;
    if (pfs->channel != 0) {
        for (i = 0; i < pfs->channel; i++) {
            ptr++;
        }
    }
    ramreadformat = *(__OSContRamReadFormat *)ptr;
    ret = (((ramreadformat).rxsize & 0xC0) >> 4);
    if (ret == 0 && __osContDataCrc((u8*)&_motorstartbuf) != ramreadformat.datacrc) {
        ret = 0x4;
    }
    __osSiRelAccess();
    return ret;
}

/* --- member 2: _MakeMotorData --- */
/* ultralib: src/io/motor.c (iso:_MakeMotorData, BUILD_VERSION=6) */
void _MakeMotorData(int channel, u16 address, u8 *buffer, OSPifRam *mdata) {
    u8 *ptr = (u8 *)mdata->ramarray;
    __OSContRamReadFormat ramreadformat;
    int i;
    for (i = 0; i < ((s32)(sizeof(mdata->ramarray) / sizeof(mdata->ramarray[0]))); i++) {
        mdata->ramarray[i] = 0;
    }
    mdata->pifstatus = 1;
    ramreadformat.dummy = 0xff;
    ramreadformat.txsize = 35;
    ramreadformat.rxsize = 1;
    ramreadformat.cmd = 3;
    ramreadformat.address = (address << 0x5) | __osContAddressCrc(address);
    ramreadformat.datacrc = 0xff;
    for (i = 0; i < ((s32)(sizeof(ramreadformat.data) / sizeof(ramreadformat.data[0]))); i++) {
        ramreadformat.data[i] = *buffer++;
    }
    if (channel != 0) {
        for (i = 0; i < channel; i++) {
            *ptr++ = 0;
        }
    }
    *(__OSContRamReadFormat *)ptr = ramreadformat;
    ptr += sizeof(__OSContRamReadFormat);
    ptr[0] = 0xfe;
}

/* --- member 3: osMotorInit --- */
/* ultralib: src/io/motor.c (iso:osMotorInit, BUILD_VERSION=6) */
s32 osMotorInit(OSMesgQueue* mq, OSPfs* pfs, int channel) {
    int i;
    s32 ret;
    u8 temp[32];
    pfs->queue = (u32)mq;
    pfs->channel = channel;
    pfs->status = 0;
    pfs->activebank = 128;
    for (i = 0; i < ((s32)(sizeof(temp) / sizeof(temp[0]))); i++) {
        temp[i] = 254;
    }
    ret = __osContRamWrite(mq, channel, ((0x8000) / 32), temp, 0);
    if (ret == 2) {
        ret = __osContRamWrite(mq, channel, ((0x8000) / 32), temp, 0);
    }
    if (ret != 0) {
        return ret;
    }
    ret = __osContRamRead(mq, channel, ((0x8000) / 32), temp);
    if (ret == 2) {
        ret = 0x4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] == 254) {
        return 11;
    }
    for (i = 0; i < ((s32)(sizeof(temp) / sizeof(temp[0]))); i++) {
        temp[i] = 128;
    }
    ret = __osContRamWrite(mq, channel, ((0x8000) / 32), temp, 0);
    if (ret == 2) {
        ret = __osContRamWrite(mq, channel, ((0x8000) / 32), temp, 0);
    }
    if (ret != 0) {
        return ret;
    }
    ret = __osContRamRead(mq, channel, ((0x8000) / 32), temp);
    if (ret == 2) {
        ret = 0x4;
    }
    if (ret != 0) {
        return ret;
    }
    if (temp[31] != 0x80) {
        return 11;
    }
    if (!__osMotorinitialized[channel]) {
        for (i = 0; i < ((s32)(sizeof(_motorstartbuf) / sizeof(_motorstartbuf[0]))); i++) {
            _motorstartbuf[i] = 1;
            _motorstopbuf[i] = 0;
        }
        _MakeMotorData(channel, ((0xC000) / 32), _motorstartbuf, &_MotorStartData[channel]);
        _MakeMotorData(channel, ((0xC000) / 32), _motorstopbuf, &_MotorStopData[channel]);
        __osMotorinitialized[channel] = 1;
    }
    return 0;
}
