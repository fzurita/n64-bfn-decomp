/* MATCHING TIER-1 GROUP TU (3 fns): osEepromWrite + __osPackEepWriteData + __osEepStatus
   union 0x4003b790..0x4003bca8 (1304 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* --- member 0 (head): osEepromWrite --- */
/* ultralib: src/io/conteepwrite.c (iso:osEepromWrite, BUILD_VERSION=6) */
#define CONT_EEPROM 0x8000
#define CONT_EEP16K 0x4000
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
extern void __osPackEepWriteData(u8 address, u8* buffer);
extern s32 __osEepStatus(OSMesgQueue* mq, OSContStatus* data);
s32 osEepromWrite(OSMesgQueue* mq, u8 address, u8* buffer) {
    s32 ret = 0;
    int i;
    u16 type;
    u8* ptr = (u8*)&__osEepPifRam.ramarray;
    __OSContEepromFormat eepromformat;
    OSContStatus sdata;
    __osSiGetAccess();
    ret = __osEepStatus(mq, &sdata);
    ret = __osEepStatus(mq, &sdata);
    type = sdata.type & (0x8000 | 0x4000);
    if (ret != 0) {
        __osSiRelAccess();
        return 0x8;
    } else {
        switch (type) {
            case CONT_EEPROM:
                if (address > 64) {
                    __osSiRelAccess();
                    return -1;
                }
                break;
            case CONT_EEPROM | CONT_EEP16K:
                if (address > 256) {
                    __osSiRelAccess();
                    return -1;
                }
                break;
            default:
                __osSiRelAccess();
                return 0x8;
        }
    }
    while (sdata.status & 0x80) {
        __osEepStatus(mq, &sdata);
    }
    __osPackEepWriteData(address, buffer);
    ret = __osSiRawStartDma(1, &__osEepPifRam);
    osRecvMesg(mq, 0, 1);
    ret = __osSiRawStartDma(0, &__osEepPifRam);
    __osContLastCmd = 5;
    osRecvMesg(mq, 0, 1);
    for (i = 0; i < 4; i++) {
        ptr++;
    }
    eepromformat = *(__OSContEepromFormat*)ptr;
    ret = (((eepromformat).rxsize & 0xC0) >> 4);
    __osSiRelAccess();
    return ret;
}


/* --- member 1: __osPackEepWriteData --- */
/* ultralib: src/io/conteepwrite.c (iso:__osPackEepWriteData, BUILD_VERSION=6) */
void __osPackEepWriteData(u8 address, u8* buffer) {
    u8* ptr = (u8*)&__osEepPifRam.ramarray;
    __OSContEepromFormat eepromformat;
    int i;
    for (i = 0; i < ((s32)(sizeof(__osEepPifRam.ramarray) / sizeof(__osEepPifRam.ramarray[0]))); i++) {
        __osEepPifRam.ramarray[i] = 0xff;
    }
    __osEepPifRam.pifstatus = 1;
    eepromformat.txsize = 10;
    eepromformat.rxsize = 1;
    eepromformat.cmd = 5;
    eepromformat.address = address;
    for (i = 0; i < ((s32)(sizeof(eepromformat.data) / sizeof(eepromformat.data[0]))); i++) {
        eepromformat.data[i] = *buffer++;
    }
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    *(__OSContEepromFormat*)(ptr) = eepromformat;
    ptr += sizeof(__OSContEepromFormat);
    ptr[0] = 0xfe;
}


/* --- member 2: __osEepStatus --- */
/* ultralib: src/io/conteepwrite.c (iso:__osEepStatus, BUILD_VERSION=6) */
s32 __osEepStatus(OSMesgQueue* mq, OSContStatus* data) {
    s32 ret = 0;
    int i;
    u8* ptr = (u8*)__osEepPifRam.ramarray;
    __OSContRequesFormat requestformat;
    for (i = 0; i < ((s32)(sizeof(__osEepPifRam.ramarray) / sizeof(__osEepPifRam.ramarray[0]))) + 1; i++) {
        __osEepPifRam.ramarray[i] = 0;
    }
    __osEepPifRam.pifstatus = 1;
    ptr = (u8*)__osEepPifRam.ramarray;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat.dummy = 0xff;
    requestformat.txsize = 1;
    requestformat.rxsize = 3;
    requestformat.cmd = 0;
    requestformat.typeh = 0xff;
    requestformat.typel = 0xff;
    requestformat.status = 0xff;
    requestformat.dummy1 = 0xff;
    *(__OSContRequesFormat*)ptr = requestformat;
    ptr += sizeof(__OSContRequesFormat);
    *ptr = 0xfe;
    ret = __osSiRawStartDma(1, &__osEepPifRam);
    osRecvMesg(mq, 0, 1);
    __osContLastCmd = 0;
    ret = __osSiRawStartDma(0, &__osEepPifRam);
    osRecvMesg(mq, 0, 1);
    if (ret != 0) {
        return ret;
    }
    ptr = (u8*)&__osEepPifRam;
    for (i = 0; i < 4; i++) {
        *ptr++ = 0;
    }
    requestformat = *(__OSContRequesFormat*)ptr;
    data->errno = (((requestformat).rxsize & 0xC0) >> 4);
    data->type = (requestformat.typel << 8) | requestformat.typeh;
    data->status = requestformat.status;
    if (data->errno != 0) {
        return data->errno;
    }
    return 0;
}

