/* Merged Pure-C TU: overlay/fx/level_config (11 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "level_obj_types.h"

typedef struct {
    u8 pad0[4];
    s16 max_nodes;
    u16 max_texmats;
    u16 screen_w;
    u16 screen_h;
    s8 mode_flag;
    u8 padD[7];
    u8 clear_r;
    u8 clear_g;
    u8 clear_b;
    u8 pad17;
    s16 aa_flag;
    u8 pad1A[2];
    u32 vi_flags;
    u8 pad20[4];
    s16 max_inst;
    u8 pad26[2];
    s32 dl_pool_a;
    s32 dl_pool_b;
    s32 dl_pool_c;
    s16 vtx_cap_a;
    s16 vtx_cap_b;
    u16 vtx_cap_c;
    u8 pad3A[4];
    s16 crop_top;
    s16 crop_bottom;
    u8 pad42[2];
    u32 render_flags;
} LevelDisplayCfg;
typedef struct {
    u8 pad0[4];
    u16 max_texmats;
    u16 dl_pool_a_kb;
    u16 dl_pool_c_kb;
    u8 padA[2];
    u16 dl_pool_b_kb;
    u8 padE[0x4E];
    u8 clear_r;
    u8 clear_g;
    u8 clear_b;
    u8 pad5F;
} LevelDisplayEntry;
typedef struct {
    u16 width;
    u16 height;
} ScreenResPair;
typedef struct {
    u8 pad0[0x10];
    f32 lod0;
    f32 lod1;
    f32 lod2;
    f32 lod3;
    f32 lod4;
    f32 draw_dist;
    u8 sky_r;
    u8 sky_g;
    u8 sky_b;
    u8 sky_a;
    f32 sky_scale;
    u8 pad30[0x30];
} LevelEnvEntry;
typedef struct {
    u8 pad0[0x88];
    f32 lod0;
    f32 lod1;
    f32 lod2;
    f32 lod3;
    f32 lod4;
    f32 draw_dist;
} LevelTerrainLodDst;
typedef struct {
    u8 pad0[0x44C];
    f32 sky_scale;
    u8 sky_r;
    u8 sky_g;
    u8 sky_b;
    u8 sky_a;
} LevelEnvLighting;
typedef struct {
    u8 pad0;
    u8 pad1;
    u8 fog_r;
    u8 fog_g;
    f32 fog_near;
    f32 fog_far;
    s32 blend_dur;
    u8 fog_b;
    u8 fog_density;
    u8 hor_r;
    u8 hor_g;
    u8 hor_b;
    u8 hor_density;
    u8 smoothstep;
    u8 pad17;
} LevelFogPreset;
typedef struct {
    u8 pad0[0x38];
    f32 sky_y_off;
    u8 pad3C[0x24];
} LevelSkyYOffEntry;
typedef struct {
    u8 pad0[0x3C];
    f32 sky_y_div;
    u8 pad40[0x20];
} LevelSkyYDivEntry;
typedef struct {
    u8 bytes[4];
} LevelRgbaBytes;
typedef struct {
    u8 pad0[0x48];
    s16 sky_skirt_h;
    u8 pad4A[2];
    f32 water_amp0;
    u8 pad50[0x10];
} LevelSkySkirtEntry;
typedef struct {
    f32 base_h;
    f32 amp0;
    f32 amp1;
    f32 scroll_u;
    f32 scroll_v;
} LevelWaterParamsDst;
typedef struct {
    u8 pad0[0x4C];
    f32 water_amp0;
    f32 water_amp1;
    f32 water_scroll_u;
    f32 water_scroll_v;
    u8 pad5C[4];
} LevelWaterEntry;
typedef struct {
    u8 pad0[0xA];
    u16 tpool_pages;
    u8 padC[0x3C];
    s16 sky_skirt_h;
    u8 pad4A[2];
    f32 water_amp0;
    u8 pad50[0x10];
} LevelTpoolEntry;
typedef struct {
    u8 pad0[0x50];
    s32 count;
    F5_PTR_CELL(u16 *) items;
} LevelEntityTable;

extern LevelDisplayCfg g_display_cfg;
extern LevelDisplayCfg g_default_display_cfg;
extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern u8 g_is_low_res_mode;
extern LevelEnvLighting g_env_lighting_state;
extern u8 k_level_configs_zenith_rgba[];
extern s32 g_render_opt_flags;
extern u16 g_screen_height;
extern F5_PTR_CELL(LevelEntityTable) g_level_data;

extern void c_memcpy(void *, void *, s32);
extern void level_load_core_dispatch(LevelDisplayCfg *);
extern void render_state_operand_a_select_from_table(s32);
extern void fog_params_set(LevelFogPreset *);
extern void level_obj_deactivate(u16 *);

typedef enum LevelDisplayRenderFlags {
    DISPLAY_RENDER_FLAG_LOW_MEM_COMPACT = 0x0014,
    DISPLAY_RENDER_FLAG_HI_RES_AA       = 0x0140,
    DISPLAY_RENDER_FLAG_HI_MEM_POOL     = 0x0800,
    DISPLAY_RENDER_FLAG_LOW_RAM_MODE    = 0x1000
} LevelDisplayRenderFlags;

#define DISPLAY_VI_MODE_KEEP_MASK 0xFFF0FFFF
#define DISPLAY_VI_MODE_HIRES     0x00010000
#define DISPLAY_VI_MODE_LORES     0x00080000

typedef union {
    LevelDisplayEntry display[1];
    LevelEnvEntry env[1];
    LevelSkyYOffEntry sky_y_off[1];
    LevelSkyYDivEntry sky_y_div[1];
    u8 raw_bytes[1];
    LevelSkySkirtEntry sky_skirt[1];
    LevelWaterEntry water[1];
    LevelTpoolEntry tpool[1];
} LevelConfigTable;

extern LevelConfigTable k_level_configs;

extern u8 g_screen_dim[];

void level_config_apply_display(s32 level_id) {

    s32 idx = level_id - 1;

    c_memcpy(&g_display_cfg, &g_default_display_cfg, sizeof(LevelDisplayCfg));
    g_current_level_id = level_id;
    g_display_cfg.max_nodes = 0x200;
    g_display_cfg.dl_pool_c = (&k_level_configs.display[idx])->dl_pool_c_kb << 10;
    g_display_cfg.dl_pool_a = (&k_level_configs.display[idx])->dl_pool_a_kb << 10;
    g_display_cfg.dl_pool_b = (&k_level_configs.display[idx])->dl_pool_b_kb << 10;
    g_display_cfg.max_texmats = (&k_level_configs.display[idx])->max_texmats;

    if (g_is_low_ram_4mb != 0) {
        g_display_cfg.vtx_cap_b = 0x300;
        g_display_cfg.screen_w = 0x100;
        g_display_cfg.screen_h = 0xE0;
        g_display_cfg.crop_bottom = 8;
        g_display_cfg.crop_top = 8;
        g_display_cfg.aa_flag = 0;
        g_is_low_res_mode = 1;
        g_display_cfg.dl_pool_c -= 0x2800;
        g_display_cfg.render_flags &= ~DISPLAY_RENDER_FLAG_HI_RES_AA;
        g_display_cfg.render_flags |= DISPLAY_RENDER_FLAG_LOW_RAM_MODE;
        g_display_cfg.render_flags &= ~DISPLAY_RENDER_FLAG_HI_MEM_POOL;
        g_display_cfg.render_flags |= DISPLAY_RENDER_FLAG_LOW_MEM_COMPACT;
        g_display_cfg.vi_flags = (g_display_cfg.vi_flags & DISPLAY_VI_MODE_KEEP_MASK) | DISPLAY_VI_MODE_LORES;
    } else {
        g_display_cfg.max_texmats += 0x64;
        g_display_cfg.dl_pool_c += 0xCF800;
        g_display_cfg.vtx_cap_b = 0x400;
        g_display_cfg.dl_pool_a += 0x64000;
        if (level_id == LEVEL_ESCAPE_FROM_THEED || level_id == LEVEL_BATTLE_FOR_NABOO_THEED || level_id == LEVEL_BONUS_2) {
            g_display_cfg.dl_pool_a += 0x32000;
        }
        g_display_cfg.dl_pool_b = 0x40000;
        g_display_cfg.screen_w = 0x190;
        g_display_cfg.screen_h = 0x1C0;
        g_display_cfg.crop_bottom = 0x10;
        g_display_cfg.crop_top = 0x10;
        g_is_low_res_mode = 0;
        g_display_cfg.vtx_cap_c += 0x200;
        g_display_cfg.render_flags |= DISPLAY_RENDER_FLAG_HI_RES_AA;
        g_display_cfg.vi_flags = (g_display_cfg.vi_flags & DISPLAY_VI_MODE_KEEP_MASK) | DISPLAY_VI_MODE_HIRES;
        if (g_current_level_id == LEVEL_SPECIAL_DARK) {
            g_display_cfg.render_flags |= DISPLAY_RENDER_FLAG_LOW_MEM_COMPACT;
        }
    }

    g_display_cfg.clear_r = k_level_configs.display[idx].clear_r;
    g_display_cfg.clear_g = k_level_configs.display[idx].clear_g;
    g_display_cfg.clear_b = k_level_configs.display[idx].clear_b;

    if (level_id == LEVEL_SPECIAL_DARK) {
        g_display_cfg.mode_flag = 1;
        g_display_cfg.clear_b = 4;
        g_display_cfg.clear_r = 0x15;
        g_display_cfg.clear_g = 0x11;
        g_is_low_res_mode = 0;
        g_display_cfg.render_flags |= DISPLAY_RENDER_FLAG_HI_RES_AA;
        if (g_is_low_ram_4mb != 0) {
            g_display_cfg.vtx_cap_b = 0x258;
            g_display_cfg.vtx_cap_a = 0x258;
            g_display_cfg.max_inst = 0x100;
            g_display_cfg.screen_w = 0x140;
            g_display_cfg.screen_h = 0x1A0;
            g_display_cfg.crop_bottom = 0x20;
            g_display_cfg.crop_top = 0x20;
        }
    }

    if (level_id == LEVEL_ATTRACT_THEED) {
        g_display_cfg.clear_b = 4;
        g_display_cfg.max_inst = 0x400;
    }
#ifdef PC_PORT
    /* PC_PORT: Widescreen frustums expose up to 1.33x-3x more visible models/bones per frame
     * than N64 4:3 (which capped normal levels at max_inst=768 with no bounds check on
     * xform_rec_array_base_pp / ring_write_cursor). Raise max_inst to 2048 in 8 MB PC mode. */
    if (g_is_low_ram_4mb == 0 && g_display_cfg.max_inst < 0x800) {
        g_display_cfg.max_inst = 0x800;
    }
#endif

    level_load_core_dispatch(&g_display_cfg);
    ((ScreenResPair *)g_screen_dim)->width = g_display_cfg.screen_w;
    ((ScreenResPair *)g_screen_dim)->height = g_display_cfg.screen_h;
    if (g_is_low_ram_4mb != 0 && g_current_level_id != LEVEL_SPECIAL_DARK) {
        render_state_operand_a_select_from_table(3);
    }
}

void level_config_apply_terrain_env(LevelTerrainLodDst *terrain) {

    LevelFogPreset local;

    terrain->lod0 = k_level_configs.env[g_current_level_id - 1].lod0;
    terrain->lod1 = k_level_configs.env[g_current_level_id - 1].lod1;
    terrain->lod2 = k_level_configs.env[g_current_level_id - 1].lod2;
    terrain->lod3 = k_level_configs.env[g_current_level_id - 1].lod3;
    terrain->lod4 = k_level_configs.env[g_current_level_id - 1].lod4;
    terrain->draw_dist = k_level_configs.env[g_current_level_id - 1].draw_dist;

    g_env_lighting_state.sky_r = k_level_configs.env[g_current_level_id - 1].sky_r;
    g_env_lighting_state.sky_g = k_level_configs.env[g_current_level_id - 1].sky_g;
    g_env_lighting_state.sky_b = k_level_configs.env[g_current_level_id - 1].sky_b;
    g_env_lighting_state.sky_a = k_level_configs.env[g_current_level_id - 1].sky_a;
    g_env_lighting_state.sky_scale = k_level_configs.env[g_current_level_id - 1].sky_scale;

    local.fog_r = 0x7D;
    local.fog_g = 0x65;
    local.fog_b = 0x64;
    local.fog_near = 4.0f;
    local.fog_density = 0x32;
    local.hor_g = 0x5A;
    local.fog_far = 50.0f;
    local.hor_b = 0xB2;
    local.hor_r = 0x7D;
    local.hor_density = 0x51;
    local.smoothstep = 1;
    local.blend_dur = 0;

    fog_params_set(&local);
}

s32 level_config_stub_a(void) {
    return 0;
}

s32 level_config_stub_b(void) {
    return 0;
}

f32 level_config_get_sky_y_off(void) {

    return k_level_configs.sky_y_off[(u32)(g_current_level_id - 1)].sky_y_off;
}

f32 level_config_get_sky_y_div(void) {

    return k_level_configs.sky_y_div[(u32)(g_current_level_id - 1)].sky_y_div;
}

void level_config_get_sky_horizon_rgb(u8 *out_rgb) {

    out_rgb[0] = k_level_configs.raw_bytes[(u32)(g_current_level_id - 1) * 0x60 + 0x44];
    out_rgb[1] = k_level_configs.raw_bytes[(u32)(g_current_level_id - 1) * 0x60 + 0x45];
    out_rgb[2] = k_level_configs.raw_bytes[(u32)(g_current_level_id - 1) * 0x60 + 0x46];
}

void level_config_get_sky_zenith_rgba(LevelRgbaBytes *color) {
    *color = *(LevelRgbaBytes *)(&k_level_configs_zenith_rgba[g_current_level_id * 0x60]);
}

s16 level_config_get_sky_skirt_height(void) {

    return k_level_configs.sky_skirt[g_current_level_id - 1].sky_skirt_h;
}

f32 level_config_get_water_amp0_a(void) {

    return k_level_configs.sky_skirt[g_current_level_id - 1].water_amp0;
}

f32 level_config_get_water_amp0_b(void) {

    return k_level_configs.sky_skirt[g_current_level_id - 1].water_amp0;
}

f32 level_config_get_water_amp0_c(void) {

    return k_level_configs.sky_skirt[g_current_level_id - 1].water_amp0;
}

f32 level_config_get_water_amp0_d(void) {

    return k_level_configs.sky_skirt[g_current_level_id - 1].water_amp0;
}

void level_config_apply_water_params(LevelWaterParamsDst *dst) {

    if (g_render_opt_flags & 1) {
        dst->amp0 = 3.0f;
        dst->amp1 = 2.0f;
    } else {
        dst->amp0 = k_level_configs.water[(u32)(g_current_level_id - 1)].water_amp0;
        dst->amp1 = k_level_configs.water[(u32)(g_current_level_id - 1)].water_amp1;
    }
    dst->scroll_u = k_level_configs.water[(u32)(g_current_level_id - 1)].water_scroll_u;
    dst->scroll_v = k_level_configs.water[(u32)(g_current_level_id - 1)].water_scroll_v;
}

s32 level_config_get_tpool_pages(void) {

    if (g_is_low_ram_4mb != 0) {
        return k_level_configs.tpool[g_current_level_id - 1].tpool_pages;
    } else if (g_current_level_id == LEVEL_PANAKAS_DIVERSION) {
        return k_level_configs.tpool[g_current_level_id - 1].tpool_pages + 440;
    } else {
        return k_level_configs.tpool[g_current_level_id - 1].tpool_pages + 400;
    }
}

u16 screen_get_width(void) {

    return (*(u16 *)g_screen_dim);
}

u16 screen_get_height(void) {
    return g_screen_height;
}

void level_config_spawn_level16_turrets(void) {
    s32 count;
    F5_PTR_CELL(u16) *p;

    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        count = F5_PTR_GET(g_level_data, LevelEntityTable)->count;
        p = (F5_PTR_CELL(u16) *)F5_PTR_GET(F5_PTR_GET(g_level_data, LevelEntityTable)->items, u16 *);
        while (count > 0) {
            u16 *item = F5_PTR_GET(*p, u16);
            switch (*item) {
            case LEVEL_OBJ_CONTROL_CORE:
            case LEVEL_OBJ_STATIC_CONTROL_CORE:
                level_obj_deactivate(item);
                break;
            case LEVEL_OBJ_TURRET_QUAD_LASER:
                level_obj_deactivate(item);
                break;
            }
            count--;
            p++;
        }
    }
}
