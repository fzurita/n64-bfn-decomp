/* MATCHING TIER-1 SLICE from main/sys/mode_launch (3 fns @ 0x4003a6d0..0x4003a8b4, 484 B; 12 B align nop to 0x4003a8c0) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"

extern void hwInit(s32 *, u16, u16, s32);
extern void dataInitStack(void);
extern void dataInit(void);
extern void seqInit(void);
extern void synthInit(s32);
extern void hwStreamClearVoices(void);
extern void snd_stream_clear_state(void);
extern void hwInitEx(s32 *, u16, u16, s32);
extern int hwExit(void);

extern u8 cast_walk_enable_latch;
extern u8 msx_synthInfo_voiceNum;
extern u8 msx_synthInfo_maxMusic;
extern u8 msx_synthInfo_maxSFX;
extern s32 voice_rate_factor_h;
extern u8 synthIdleWaitActive;
extern unsigned char sndActive;

void sndInit(s32 synthHandleSlot, u8 voiceCountArg, u8 musicCountArg, u8 sfxCountArg, u16 aramSizeArg, s32 hwFlagsArg, s32 voiceRateFactorArg) {
    s32 frqValue;
    cast_walk_enable_latch = 0;
    if (voiceCountArg < 0x21U) {
        msx_synthInfo_voiceNum = voiceCountArg;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = musicCountArg;
    msx_synthInfo_maxSFX = sfxCountArg;
    voice_rate_factor_h = voiceRateFactorArg;
    hwInit(&synthHandleSlot, msx_synthInfo_voiceNum, aramSizeArg, hwFlagsArg);
    frqValue = synthHandleSlot;
    dataInitStack();
    dataInit();
    seqInit();
    synthIdleWaitActive = 0;
    synthInit(frqValue);
    hwStreamClearVoices();
    snd_stream_clear_state();
    cast_walk_enable_latch = 1;
}

void snd_init_ai_freq_variant(s32 frqSlot, u8 voiceCount, u8 musicVoices, u8 sfxVoices, u16 studioCount, s32 hwFlags, s32 rateFactor) {
    s32 frqValue;
    cast_walk_enable_latch = 0;
    if (voiceCount < 0x21U) {
        msx_synthInfo_voiceNum = voiceCount;
    } else {
        msx_synthInfo_voiceNum = 0x20;
    }
    msx_synthInfo_maxMusic = musicVoices;
    msx_synthInfo_maxSFX = sfxVoices;
    voice_rate_factor_h = rateFactor;
    hwInitEx(&frqSlot, msx_synthInfo_voiceNum, studioCount, hwFlags);
    frqValue = frqSlot;
    dataInitStack();
    dataInit();
    seqInit();
    synthIdleWaitActive = 0;
    synthInit(frqValue);
    hwStreamClearVoices();
    snd_stream_clear_state();
    cast_walk_enable_latch = 1;
}

void snd_exit_if_active(void) {
    if (sndActive != 0) {
        hwExit();
        sndActive = 0;
    }
}
