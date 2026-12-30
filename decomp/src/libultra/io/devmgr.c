/* MATCHING TIER-1 C FUNCTION: __osDevMgrMain @ 0x4003ff00 (1168 B, profile=ido53_o1_mul) */
#include "n64_hw.h"
/* ultralib: src/io/devmgr.c (orig, BUILD_VERSION=9) */
#define __osEPiRawReadIo osEPiRawReadIo
#define __osEPiRawWriteIo osEPiRawWriteIo
#define OS_MESG_TYPE_BASE      10
#define OS_MESG_TYPE_LOOPBACK  (OS_MESG_TYPE_BASE + 0)
#define OS_MESG_TYPE_DMAREAD   (OS_MESG_TYPE_BASE + 1)
#define OS_MESG_TYPE_DMAWRITE  (OS_MESG_TYPE_BASE + 2)
#define OS_MESG_TYPE_EDMAREAD  (OS_MESG_TYPE_BASE + 5)
#define OS_MESG_TYPE_EDMAWRITE (OS_MESG_TYPE_BASE + 6)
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
s32 __osPiRawStartDma(s32, u32 , void *, u32 );
s32 __osPiRawWriteIo(u32, u32);
s32 __osPiRawReadIo(u32, u32 *);
s32 __osEPiRawWriteIo(OSPiHandle *, u32 , u32);
s32 __osEPiRawReadIo(OSPiHandle *, u32 , u32 *);
s32 __osEPiRawStartDma(OSPiHandle *, s32 , u32 , void *, u32 );
OSMesgQueue *osPiGetCmdQueue(void);
void __osDevMgrMain(void* args) {
    OSIoMesg* mb;
    OSMesg em;
    OSMesg dummy;
    s32 ret;
    OSDevMgr* dm;
    s32 messageSend = 0;
    dm = (OSDevMgr*)args;
    mb = 0;
    ret = 0;
    while (1) {
        osRecvMesg((OSMesgQueue *)(u32)dm->cmdQueue, (OSMesg)&mb, 1);
        if (mb->piHandle != 0 && ((OSPiHandle *)(u32)mb->piHandle)->type == 2 &&
            (((OSPiHandle *)(u32)mb->piHandle)->transferInfo.cmdType == 0 ||
             ((OSPiHandle *)(u32)mb->piHandle)->transferInfo.cmdType == 1)) {
            __OSBlockInfo* blockInfo;
            __OSTranxInfo* info;
            info = &((OSPiHandle *)(u32)mb->piHandle)->transferInfo;
            blockInfo = &info->block[info->blockNum];
            info->sectorNum = -1;
            if (info->transferMode != 3) {
                blockInfo->dramAddr = (u32)blockInfo->dramAddr - blockInfo->sectorSize;
            }
            if (info->transferMode == 2 && ((OSPiHandle *)(u32)mb->piHandle)->transferInfo.cmdType == 0) {
                messageSend = 1;
            } else {
                messageSend = 0;
            }
            osRecvMesg((OSMesgQueue *)(u32)dm->acsQueue, &dummy, 1);
            __osResetGlobalIntMask(0x00100401);
            __osEPiRawWriteIo((OSPiHandle *)(u32)mb->piHandle, LEO_BM_CTL_REG, (info->bmCtlShadow | 0x80000000));
        readblock1:
            osRecvMesg((OSMesgQueue *)(u32)dm->evtQueue, &em, 1);
            info = &((OSPiHandle *)(u32)mb->piHandle)->transferInfo;
            blockInfo = &info->block[info->blockNum];
            if (blockInfo->errStatus == 29) {
                u32 stat;
                __osEPiRawWriteIo((OSPiHandle *)(u32)mb->piHandle, LEO_BM_CTL_REG, info->bmCtlShadow | 0x10000000);
                __osEPiRawWriteIo((OSPiHandle *)(u32)mb->piHandle, LEO_BM_CTL_REG, info->bmCtlShadow);
                __osEPiRawReadIo((OSPiHandle *)(u32)mb->piHandle, LEO_STATUS_REG, &stat);
                if (stat & 0x02000000) {
                    __osEPiRawWriteIo((OSPiHandle *)(u32)mb->piHandle, LEO_BM_CTL_REG, info->bmCtlShadow | 0x01000000);
                }
                blockInfo->errStatus = 4;
                IO_WRITE(PI_STATUS_REG, (1 << 1));
                __osSetGlobalIntMask(0x00100401 | 0x00000800);
            }
            osSendMesg((OSMesgQueue *)(u32)mb->hdr.retQueue, mb, 0);
            if (messageSend == 1 && ((OSPiHandle *)(u32)mb->piHandle)->transferInfo.block[0].errStatus == 0) {
                messageSend = 0;
                goto readblock1;
            }
            osSendMesg((OSMesgQueue *)(u32)dm->acsQueue, 0, 0);
            if (((OSPiHandle *)(u32)mb->piHandle)->transferInfo.blockNum == 1) {
                osYieldThread();
            }
        } else {
            switch (mb->hdr.type) {
                case OS_MESG_TYPE_DMAREAD:
                    osRecvMesg((OSMesgQueue *)(u32)dm->acsQueue, &dummy, 1);
                    ret = dm->dma(0, mb->devAddr, (void *)(u32)mb->dramAddr, mb->size);
                    break;
                case OS_MESG_TYPE_DMAWRITE:
                    osRecvMesg((OSMesgQueue *)(u32)dm->acsQueue, &dummy, 1);
                    ret = dm->dma(1, mb->devAddr, (void *)(u32)mb->dramAddr, mb->size);
                    break;
                case OS_MESG_TYPE_EDMAREAD:
                    osRecvMesg((OSMesgQueue *)(u32)dm->acsQueue, &dummy, 1);
                    ret = dm->edma((OSPiHandle *)(u32)mb->piHandle, 0, mb->devAddr, (void *)(u32)mb->dramAddr, mb->size);
                    break;
                case OS_MESG_TYPE_EDMAWRITE:
                    osRecvMesg((OSMesgQueue *)(u32)dm->acsQueue, &dummy, 1);
                    ret = dm->edma((OSPiHandle *)(u32)mb->piHandle, 1, mb->devAddr, (void *)(u32)mb->dramAddr, mb->size);
                    break;
                case OS_MESG_TYPE_LOOPBACK:
                    osSendMesg((OSMesgQueue *)(u32)mb->hdr.retQueue, mb, 0);
                    ret = -1;
                    break;
                default:
                    ret = -1;
                    break;
            }
            if (ret == 0) {
                osRecvMesg((OSMesgQueue *)(u32)dm->evtQueue, &em, 1);
                osSendMesg((OSMesgQueue *)(u32)mb->hdr.retQueue, mb, 0);
                osSendMesg((OSMesgQueue *)(u32)dm->acsQueue, 0, 0);
            }
        }
    }
}

