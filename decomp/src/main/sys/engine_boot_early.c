/* Merged Pure-C TU: main/sys/engine_boot_early (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "f5_main_types.h"
#include "f5_main_ext_types.h"
#include "bfn_globals.h"
#include "bfn_funcs.h"

typedef enum DisplayDimAxis {
    DISPLAY_DIM_WIDTH  = 0,
    DISPLAY_DIM_HEIGHT = 1
} DisplayDimAxis;

extern void c_memcpy(void *, const void *, s32);
extern ModeCfg g_display_cfg;
extern s16 g_screen_dim[2];
extern ModeCfg g_default_display_cfg;


ModeCfg *display_mode_latch_ff_screen_cfg_ptr_getter(void) {
    g_screen_dim[0] = g_display_cfg.w;
    g_screen_dim[1] = g_display_cfg.h;
    c_memcpy(&g_default_display_cfg, &g_display_cfg, sizeof(ModeCfg));
    g_is_low_ram_4mb = 1;
    return &g_display_cfg;
}

f32 boot_display_dim_get_f32(s32 axis) {
    switch (axis) {
    case DISPLAY_DIM_WIDTH:
        return (f32)g_display_cfg.w;
    case DISPLAY_DIM_HEIGHT:
        return (f32)g_display_cfg.h;
    }
    return 0.0f;
}

s16 boot_display_dim_get_s16(s32 axis) {
    switch (axis) {
    case DISPLAY_DIM_WIDTH:
        return g_display_cfg.w;
    case DISPLAY_DIM_HEIGHT:
        return g_display_cfg.h;
    }
    return 0;
}
