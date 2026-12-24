/* MATCHING TIER-1 TU (15 fns): profiler module (0x4001a600..0x4001b4c0, 3776 B, rodata 0x4004bbc0..0x4004bc80, 192 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "f5_main_types.h"
#include "types.h"
#include "bfn_constants.h"
#include "f5_gbi.h"

#define PROF_TIMER_COUNT          32
#define PROF_RM_FILL_MODE         0x0F0A4000U
#define PROF_CYCLE_FILL           0x00300000U
#define PROF_FILL_COLOR_BG_LO     0x42114211U
#define PROF_FILL_COLOR_BG_HI     0x21092109U
#define PROF_BAR_HALF_WIDTH       0x80
#define PROF_BAR_HALF_NEXT        (PROF_BAR_HALF_WIDTH + 1)
#define PROF_BAR_FULL_WIDTH       0x100
#define PROF_BAR_MAX_WIDTH        0x100U
#define PROF_FILLRECT_COORD_MASK  0x3FF
#define PROF_RGBA5551_R_MASK      0xF800
#define PROF_RGBA5551_G_MASK      0x7C0
#define PROF_RGBA5551_B_MASK      0x3E
#define PROF_RGBA5551_ALPHA_BIT   1

#define PROF_FILLRECT_HI(x, y) \
    (G_FILLRECT | (((x) & PROF_FILLRECT_COORD_MASK) << 14) | (((y) & PROF_FILLRECT_COORD_MASK) << 2))
#define PROF_FILLRECT_LO(x, y) \
    ((((x) & PROF_FILLRECT_COORD_MASK) << 14) | (((y) & PROF_FILLRECT_COORD_MASK) << 2))

typedef enum ProfTimerFlags {
    PROF_FLAG_ENABLE     = 1,
    PROF_FLAG_DISABLE    = 2,
    PROF_FLAG_SINGLE_ON  = 4,
    PROF_FLAG_SINGLE_OFF = 8
} ProfTimerFlags;
typedef struct ProfilerTimer {
    /* 0x00 */ u32 start_time;
    /* 0x04 */ u32 accum_time;
    /* 0x08 */ u32 paused_time;
    /* 0x0C */ u32 pause_start;
    /* 0x10 */ u8 active;
    /* 0x11 */ u8 single_sample;
    /* 0x12 */ u8 r;
    /* 0x13 */ u8 g;
    /* 0x14 */ u8 b;
    /* 0x15 */ u8 pad_15[3];
    /* 0x18 */ u32 sample_count;
    /* 0x1C */ u32 target_time;
    /* 0x20 */ u32 label;
    /* 0x24 */ f32 percent;
} ProfilerTimer; /* sizeof == 0x28 */

extern ProfilerTimer g_profiler_timers[32];
extern u8 g_profiler_enabled;
extern u32 g_profiler_last_time;
extern u8 g_profiler_rdp_enabled;

extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern u32 g_vi_ticks_per_frame;

extern u64 osGetTime(void);
extern Gfx *dl_chunk_new(F5_PTR_CELL(Gfx) *end_out);
extern s32 sprintf(char *dst, const char *fmt, ...);
extern void dbg_font_draw_str(char *str);
extern f32 vi_time_ratio_sample(void);

#define DL_CHECK_END(dl)                               \
    if ((dl) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
        (dl)->words.dl_cmd_word = F5_G_CHUNK_LINK;         \
        (dl)->words.dl_arg_word = 0;                   \
        (dl) = dl_chunk_new(&dl_capacity_watermark);   \
    }

#define EMIT_GFX(dl, hi, lo)                           \
    {                                                  \
        Gfx *_g = (dl)++;                              \
        _g->words.dl_cmd_word = (hi);                  \
        _g->words.dl_arg_word = (lo);                  \
    }

u32 prof_end(u8 id) {
    u32 elapsed = ((u32)osGetTime() - g_profiler_timers[id].start_time) - g_profiler_timers[id].paused_time;
    g_profiler_timers[id].accum_time += elapsed;
    if (g_profiler_timers[id].single_sample == 0) {
        g_profiler_timers[id].sample_count++;
    } else {
        g_profiler_timers[id].sample_count = 1;
    }
    return elapsed;
}

Gfx *prof_draw(Gfx *dl_head, u16 x, u16 y) {
    Gfx *dl = dl_head;
    char buf[128];
    f32 frame_inv;
    u32 dt;
    u32 i;

    if (g_profiler_last_time != INVALID_HANDLE_U32) {
        dt = (u32)osGetTime() - g_profiler_last_time;
        frame_inv = 1.0f / (f32)dt;
        if (g_profiler_enabled != 0 && g_profiler_last_time != 0) {
            DL_CHECK_END(dl);
            EMIT_GFX(dl, G_RDPPIPESYNC, 0);
            DL_CHECK_END(dl);
            EMIT_GFX(dl, F5_G_OTHERMODE_RENDER, PROF_RM_FILL_MODE);
            DL_CHECK_END(dl);
            EMIT_GFX(dl, F5_G_OTHERMODE_CYCLE, PROF_CYCLE_FILL);

            for (i = 0; i < PROF_TIMER_COUNT; i++) {
                f32 ratio;
                if (g_profiler_timers[i].sample_count != 0) {
                    f32 inv = frame_inv;
                    if (g_profiler_timers[i].target_time != 0) {
                        inv = 1.0f / (f32)g_profiler_timers[i].target_time;
                    }
                    ratio = ((f32)g_profiler_timers[i].accum_time / (f32)g_profiler_timers[i].sample_count) * inv;
                } else {
                    ratio = 0.0f;
                }
                g_profiler_timers[i].percent = ratio * 100.0f;
                if (g_profiler_timers[i].active != 0) {
                    u32 bar = (u32)(ratio * 256.0f);

                    if (bar > PROF_BAR_MAX_WIDTH) {
                        bar = PROF_BAR_MAX_WIDTH;
                    }
                    DL_CHECK_END(dl);
                    EMIT_GFX(dl, G_RDPPIPESYNC, 0);
                    DL_CHECK_END(dl);
                    EMIT_GFX(dl, G_SETFILLCOLOR, PROF_FILL_COLOR_BG_LO);
                    DL_CHECK_END(dl);
                    EMIT_GFX(dl,
                             PROF_FILLRECT_HI(x + PROF_BAR_HALF_WIDTH, y + 3),
                             PROF_FILLRECT_LO(x, y));

                    DL_CHECK_END(dl);
                    EMIT_GFX(dl, G_RDPPIPESYNC, 0);
                    DL_CHECK_END(dl);
                    EMIT_GFX(dl, G_SETFILLCOLOR, PROF_FILL_COLOR_BG_HI);
                    DL_CHECK_END(dl);
                    EMIT_GFX(dl,
                             PROF_FILLRECT_HI(x + PROF_BAR_FULL_WIDTH, y + 3),
                             PROF_FILLRECT_LO(x + PROF_BAR_HALF_NEXT, y));

                    if (bar != 0) {
                        u32 rg = ((g_profiler_timers[i].r << 8) & PROF_RGBA5551_R_MASK) |
                                 ((g_profiler_timers[i].g << 3) & PROF_RGBA5551_G_MASK);
                        u32 col16 = ((g_profiler_timers[i].b >> 2) & PROF_RGBA5551_B_MASK) | rg | PROF_RGBA5551_ALPHA_BIT;
                        DL_CHECK_END(dl);
                        EMIT_GFX(dl, G_RDPPIPESYNC, 0);
                        DL_CHECK_END(dl);
                        EMIT_GFX(dl, G_SETFILLCOLOR, (col16 << 16) | col16);
                        DL_CHECK_END(dl);
                        EMIT_GFX(dl,
                                 PROF_FILLRECT_HI(x + bar, y + 3),
                                 PROF_FILLRECT_LO(x, y));
                    }
                    if (g_profiler_timers[i].label != 0) {
                        sprintf(buf, "%s%.2f%%", (char *)F5_PTR(void, g_profiler_timers[i].label), (f64)g_profiler_timers[i].percent);
                        dbg_font_draw_str(buf);
                    }
                    y -= 5;
                }
                g_profiler_timers[i].sample_count = 0;
                g_profiler_timers[i].accum_time = 0;
            }
        }
    }
    g_profiler_last_time = (u32)osGetTime();
    return dl;
}

static __inline__ void prof_set_color_inline(u8 id, u8 r, u8 g, u8 b) {
    g_profiler_timers[id].r = r;
    g_profiler_timers[id].g = g;
    g_profiler_timers[id].b = b;
}

static __inline__ void prof_set_rate_inline(u8 id, f32 rate) {
    if (rate == 0.0f) {
        g_profiler_timers[id].target_time = 0;
    } else {
        g_profiler_timers[id].target_time = (u32)((f32)g_vi_ticks_per_frame / rate);
    }
}

void prof_init(void) {
    u32 i;
    f32 tick_rate;

    g_profiler_enabled = 1;
    for (i = 0; i < 32; i++) {
        g_profiler_timers[i].active = 0;
        g_profiler_timers[i].single_sample = 0;
        g_profiler_timers[i].sample_count = 0;
        g_profiler_timers[i].target_time = 0;
        g_profiler_timers[i].accum_time = 0;
        g_profiler_timers[i].label = 0;
        g_profiler_timers[i].percent = 0.0f;
    }
    tick_rate = 1000.0f / vi_time_ratio_sample();
    prof_set_color_inline(1, 0xFF, 0, 0);
    prof_set_rate_inline(1, tick_rate * 0.5f);
    prof_set_color_inline(2, 0x80, 0, 0);
    prof_set_rate_inline(2, tick_rate);
    prof_set_color_inline(3, 0xFF, 0, 0xFF);
    prof_set_rate_inline(3, tick_rate * 0.5f);
    prof_set_color_inline(4, 0x80, 0, 0x80);
    prof_set_rate_inline(4, tick_rate * 0.5f);
    prof_set_color_inline(5, 0xFF, 0xFF, 0xFF);
    prof_set_rate_inline(5, tick_rate * 0.5f);
    prof_set_color_inline(6, 0x80, 0x80, 0);
    prof_set_rate_inline(6, tick_rate);
    prof_set_color_inline(0, 0xC8, 0, 0);
    prof_set_rate_inline(0, tick_rate * 0.5f);
    g_profiler_timers[0].single_sample = 1;
    g_profiler_last_time = INVALID_HANDLE_U32;
}

void prof_start(u8 id) {
    g_profiler_timers[id].start_time = (u32)osGetTime();
    g_profiler_timers[id].paused_time = 0;
}

void prof_pause(u8 id) {
    g_profiler_timers[id].pause_start = (u32)osGetTime();
}

void prof_resume(u8 id) {
    g_profiler_timers[id].paused_time += (u32)osGetTime() - g_profiler_timers[id].pause_start;
}

u32 prof_get_time(void) {
    return (u32)osGetTime();
}

f32 prof_get_percent(u8 id) {
    return g_profiler_timers[id].percent;
}

void prof_add_time(u8 id, u32 elapsed) {
    g_profiler_timers[id].accum_time += elapsed;
    if (g_profiler_timers[id].single_sample == 0) {
        g_profiler_timers[id].sample_count++;
    } else {
        g_profiler_timers[id].sample_count = 1;
    }
}

void prof_set_flags(u8 id, u8 flags) {
    if (flags & PROF_FLAG_ENABLE) {
        g_profiler_timers[id].active = 1;
    }
    if (flags & PROF_FLAG_DISABLE) {
        g_profiler_timers[id].active = 0;
    }
    if (flags & PROF_FLAG_SINGLE_ON) {
        g_profiler_timers[id].single_sample = 1;
    }
    if (flags & PROF_FLAG_SINGLE_OFF) {
        g_profiler_timers[id].single_sample = 0;
    }
}

void prof_set_label(u8 id, u32 label) {
    g_profiler_timers[id].label = label;
}

void prof_set_rdp_enabled(u8 enabled) {
    g_profiler_rdp_enabled = enabled;
}

void prof_set_color(u8 id, u8 r, u8 g, u8 b) {
    g_profiler_timers[id].r = r;
    g_profiler_timers[id].g = g;
    g_profiler_timers[id].b = b;
}

void prof_set_rate(u8 id, f32 rate) {
    if (rate == 0.0f) {
        g_profiler_timers[id].target_time = 0;
    } else {
        g_profiler_timers[id].target_time = (u32)((f32)g_vi_ticks_per_frame / rate);
    }
}

void prof_set_enabled(u8 enabled) {
    g_profiler_enabled = enabled;
}
