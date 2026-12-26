/* Merged Pure-C TU: overlay/terrain/water (5 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"

#include "bfn_constants.h"
#include "ovl_enums.h"

typedef struct {
    s16 min;
    s16 max;
} WaterSpan;

typedef struct {
    f32 base_height;
    f32 amp0;
    f32 amp1;
    f32 scroll_u_speed;
    f32 scroll_v_speed;
    F5_PTR_CELL(u16) row_offsets;
    F5_PTR_CELL(WaterSpan) spans;
} WaterHeader;

typedef struct {
    u8 pad0[0x60];
    F5_PTR_CELL(WaterHeader) water;
} TerrainWaterState;

typedef struct {
    f32 wave_bias;
    f32 wave_scale;
} WaterLevelParam;

extern u8 g_current_level_id;
extern WaterLevelParam g_water_level_params[];
extern f32 g_water_scroll_u;
extern f32 g_water_scroll_v;
extern s32 g_data_drive;
extern u8 g_has_water;
extern u8 g_is_low_ram_4mb;
extern const char k_str_level_water_ld2[];
extern u16 g_water_texmat_id;

extern s8 *heap_alloc();
extern f32 sinf(f32);
extern s32 drive_entry_stored_size();
extern s32 sprintf();
extern void level_config_apply_water_params();
extern void tex_load_pack();
extern s32 heap_free();

extern F5Ptr32 g_terrain_state;
extern F5_PTR_CELL(void) g_water_wave_lut;

void water_mask_spans(s32 forward_x, s32 row_parity, s32 start_x, s32 base_row, u32 *tile_mask, u32 *water_mask) {

    WaterHeader *water = F5_PTR_GET(F5_PTR(TerrainWaterState, g_terrain_state)->water, WaterHeader);
    u16 *row_offsets;
    WaterSpan *spans;
    u16 **row_off_pp;
    s32 strip_idx;

    water_mask[1] = 0;
    water_mask[0] = 0;
    row_offsets = F5_PTR_GET(water->row_offsets, u16);
    spans = F5_PTR_GET(water->spans, WaterSpan);
    strip_idx = 0;
    do {
        u16 *row_off = (u16 *)(((base_row + row_parity) << 1) + (u32)row_offsets);
        u16 *row_off_alias;
        s32 x;
        s32 next_strip;
        s32 span_count;
        s32 span_idx;
        s32 bit;
        do {
            row_off_alias = row_off;
        } while (0);
        x = start_x;
        next_strip = strip_idx + 1;
        do {
            span_count = row_off[1] - row_off[0];
        } while (0);
        row_parity ^= 1;
        if (span_count != 0) {
            if (forward_x != 0) {
                u32 *src_mask;
                u32 *dst_mask;
                do {
                    span_idx = 0;
                } while (0);
                bit = 0x80;
                src_mask = (u32 *)((strip_idx << 2) + (u32)tile_mask);
                dst_mask = (u32 *)((strip_idx << 2) + (u32)water_mask);
                for (; bit != 0; bit >>= 1, x++) {
                    u16 *off_cur = *(row_off_pp = &row_off_alias);
                    if (*src_mask & bit) {
                        if ((spans[off_cur[0] + span_idx].max < x) && (span_idx < span_count)) {
                            do {
                                span_idx++;
                            } while ((spans[(*(row_off_pp = &row_off_alias))[0] + span_idx].max < x) && (span_idx < span_count));
                        }
                        if (span_idx == span_count) {
                            break;
                        }
                        {
                            u16 span_base;
                            do {
                                do {
                                    do {
                                        do {
                                span_base = row_off[0];
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                            if (x >= spans[span_base + span_idx].min) {
                                *dst_mask |= bit;
                            }
                        }
                    }
                }
            } else {
                u32 *src_mask;
                u32 *dst_mask;
                span_idx = span_count - 1;
                bit = 0x80;
                src_mask = (u32 *)((strip_idx << 2) + (u32)tile_mask);
                dst_mask = (u32 *)((strip_idx << 2) + (u32)water_mask);
                for (; bit != 0; bit >>= 1, x--) {
                    u16 *off_cur = *(row_off_pp = &row_off_alias);
                    if (*src_mask & bit) {
                        if ((x < spans[off_cur[0] + span_idx].min) && (span_idx >= 0)) {
                            do {
                                span_idx--;
                            } while ((x < spans[(*(row_off_pp = &row_off_alias))[0] + span_idx].min) && (span_idx >= 0));
                        }
                        if (span_idx < 0) {
                            break;
                        }
                        {
                            u16 span_base;
                            do {
                                do {
                                    do {
                                        do {
                                span_base = row_off[0];
                                        } while (0);
                                    } while (0);
                                } while (0);
                            } while (0);
                            if (x <= spans[span_base + span_idx].max) {
                                *dst_mask |= bit;
                            }
                        }
                    }
                }
            }
        }
        strip_idx = next_strip;
    } while (strip_idx < 2);
}

void water_build_wave_lut(void) {

    f32 sample;
    f32 rounded;
    s8 *lut_buf;
    s8 *depth_lut;
    s32 i;
    s8 *depth_end;
    s8 *dst;

    lut_buf = heap_alloc(0x200, 0);
    depth_lut = lut_buf + 0x100;
    F5_PTR_SET(g_water_wave_lut, void, (void *)(lut_buf));
    for (i = 0; i < 0x100; i++) {
        sample = sinf((((f32)i) * TWO_PI_F) * FX_INV_256) * 127.0f;
        if (sample > 0.0f) {
            rounded = sample + 0.5f;
        } else {
            rounded = sample + (-0.5f);
        }
        ((s8 *)F5_PTR_GET(g_water_wave_lut, void))[i] = (s8)((s32)rounded);
    }

    i = 0;
    depth_end = depth_lut + 0xFE;
    do {
        dst = depth_end - i;
        sample = i / 254.0f;
        sample = ((sample * 254.0f) / g_water_level_params[g_current_level_id].wave_scale) + (g_water_level_params[g_current_level_id].wave_bias * 100.0f);
        *dst = (s8)((u32)sample);
        i++;
    } while (i < 0xFF);
}

const char k_str_level_water_ld2[20] = "level/water_l%02d";

void water_update_scroll(f32 dt) {

    f32 scroll_u;
    f32 scroll_v;
    WaterHeader *water;

    water = F5_PTR_GET(F5_PTR(TerrainWaterState, g_terrain_state)->water, WaterHeader);
    scroll_u = g_water_scroll_u + (water->scroll_u_speed * 30.0f * dt);
    scroll_v = g_water_scroll_v + (water->scroll_v_speed * 30.0f * dt);
    g_water_scroll_u = scroll_u;
    g_water_scroll_v = scroll_v;
#ifdef PC_PORT
    /* PC_PORT: Wrap water scroll UVs with while loops and guard non-finite values; N64's
     * single-if subtraction assumes small fixed-cadence dt, whereas a PC hitch could leave
     * scroll_u/scroll_v outside [0, 256). */
    if (!(g_water_scroll_u >= 0.0f && g_water_scroll_u < 256000.0f)) {
        g_water_scroll_u = 0.0f;
    }
    while (g_water_scroll_u >= 256.0f) {
        g_water_scroll_u -= 256.0f;
    }
    if (!(g_water_scroll_v >= 0.0f && g_water_scroll_v < 256000.0f)) {
        g_water_scroll_v = 0.0f;
    }
    while (g_water_scroll_v >= 256.0f) {
        g_water_scroll_v -= 256.0f;
    }
#else
    if (scroll_u >= 256.0f) {
        g_water_scroll_u = scroll_u - 256.0f;
    }
    if (scroll_v >= 256.0f) {
        g_water_scroll_v = scroll_v - 256.0f;
    }
#endif
}

void water_init(void) {

    char path_buf[0x40];
    f32 zero;

    if (g_has_water != 0) {
        level_config_apply_water_params(F5_PTR_GET(F5_PTR(TerrainWaterState, g_terrain_state)->water, WaterHeader));
        zero = 0.0f;
        g_water_scroll_v = zero;
        g_water_scroll_u = zero;
        water_build_wave_lut();
        sprintf(path_buf, k_str_level_water_ld2, (g_current_level_id == LEVEL_LIBERATION_OF_CAMP_4) ? 0xD : g_current_level_id);
        if (drive_entry_stored_size(g_data_drive, path_buf) != 0) {
            tex_load_pack(path_buf, 0, &g_water_texmat_id, 0x83040103, (g_is_low_ram_4mb != 0) ? 2 : 0);
        }
    }
}

void water_shutdown(void) {

    if (g_has_water != 0) {
        heap_free(F5_PTR_GET(g_water_wave_lut, void));
    }
}
