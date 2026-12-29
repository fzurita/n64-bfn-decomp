/* Merged Pure-C TU: overlay/terrain/fog_blend (2 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "level_ids.h"

typedef struct {
    u8 pad0;
    u8 pad1;
    u8 fog_r;
    u8 fog_g;
    f32 fog_near;
    f32 fog_far;
    f32 blend_duration;
    u8 fog_b;
    u8 fog_density_pct;
    u8 horizon_r;
    u8 horizon_g;
    u8 horizon_b;
    u8 horizon_density_pct;
    u8 use_smoothstep;
    u8 pad17;
} FogParams;

extern u8 g_current_level_id;
extern u32 g_mission_flags;
extern F5_PTR_CELL(FogParams) g_fog_prev_params;
extern F5_PTR_CELL(FogParams) g_fog_target_params;
extern FogParams g_fog_preset_buf;
extern f32 g_fog_blend_t;

void fog_params_set(FogParams *params) {
    if (g_current_level_id != LEVEL_SANCTUARY) {
        switch (g_current_level_id) {
            case LEVEL_NEMOIDIAN_PLUNDER:
                params->fog_r = 0x59;
                params->fog_g = 0x95;
                params->fog_b = 0xC1;
                params->fog_density_pct = 0x19;
                params->horizon_r = 0xD5;
                params->horizon_g = 0xEE;
                params->horizon_b = 0xF4;
                params->horizon_density_pct = 0x19;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 6.0f;
                params->fog_far = 4.0f;
                break;
            case LEVEL_NABOO_BAYOU:
                params->fog_r = 0x0A;
                params->fog_g = 0x11;
                params->fog_b = 0x0F;
                params->fog_density_pct = 0x61;
                params->horizon_r = 0xD0;
                params->horizon_g = 0xB7;
                params->horizon_b = 0xF3;
                params->horizon_density_pct = 0x4B;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 22.0f;
                params->fog_far = 49.8f;
                break;
            case LEVEL_SMUGGLER_ALLIANCE:
                params->fog_r = 0x96;
                params->fog_g = 0x64;
                params->fog_b = 0x6E;
                params->fog_density_pct = 0x32;
                params->horizon_r = 0xD7;
                params->horizon_g = 0xA0;
                params->horizon_b = 0xAF;
                params->horizon_density_pct = 0x5A;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 25.0f;
                params->fog_far = 40.0f;
                break;
            case LEVEL_HUTTS_RETREAT:
                params->fog_r = 0x3D;
                params->fog_g = 0x47;
                params->fog_b = 0x53;
                params->fog_density_pct = 0x5E;
                params->horizon_r = 0x1E;
                params->horizon_g = 0x2A;
                params->horizon_b = 0x38;
                params->horizon_density_pct = 0x58;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 24.0f;
                params->fog_far = 56.0f;
                break;
            case LEVEL_GLACIAL_GRAVE:
                params->fog_r = 0x42;
                params->fog_g = 0x7F;
                params->fog_b = 0xCC;
                params->fog_density_pct = 0x2F;
                params->horizon_r = 0x00;
                params->horizon_g = 0x00;
                params->horizon_b = 0x01;
                params->horizon_density_pct = 0x5C;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 26.0f;
                params->fog_far = 80.0f;
                break;
            case LEVEL_ANDREVEA_RIVER:
                params->fog_r = 0xFF;
                params->fog_g = 0x00;
                params->fog_b = 0x00;
                params->fog_density_pct = 0x00;
                params->horizon_r = 0xFF;
                params->horizon_g = 0x00;
                params->horizon_b = 0x00;
                params->horizon_density_pct = 0x00;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 30.0f;
                params->fog_far = 100.0f;
                break;
            case LEVEL_SEARCH_FOR_KAEL:
                params->fog_r = 0x96;
                params->fog_g = 0x64;
                params->fog_b = 0x50;
                params->fog_density_pct = 0x32;
                params->horizon_r = 0xDC;
                params->horizon_g = 0xB4;
                params->horizon_b = 0x7D;
                params->horizon_density_pct = 0x50;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 25.0f;
                params->fog_far = 60.0f;
                break;
            case LEVEL_BORVO_THE_HUTT:
                params->fog_r = 0xA9;
                params->fog_g = 0x8B;
                params->fog_b = 0x90;
                params->fog_density_pct = 0x38;
                params->horizon_r = 0x95;
                params->horizon_g = 0x76;
                params->horizon_b = 0x83;
                params->horizon_density_pct = 0x62;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 41.0f;
                params->fog_far = 83.0f;
                break;
            case LEVEL_LIBERATION_OF_CAMP_4:
                params->fog_r = 0x31;
                params->fog_g = 0x33;
                params->fog_b = 0x40;
                params->fog_density_pct = 0x3C;
                params->horizon_r = 0x14;
                params->horizon_g = 0x22;
                params->horizon_b = 0x26;
                params->horizon_density_pct = 0x46;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 48.0f;
                params->fog_far = 32.0f;
                break;
            case LEVEL_QUEENS_GAMBIT:
                params->fog_r = 0x31;
                params->fog_g = 0x33;
                params->fog_b = 0x40;
                params->fog_density_pct = 0x5D;
                params->horizon_r = 0x08;
                params->horizon_g = 0x0C;
                params->horizon_b = 0x0B;
                params->horizon_density_pct = 0x62;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 48.0f;
                params->fog_far = 19.0f;
                break;
            case LEVEL_PANAKAS_DIVERSION:
                params->fog_r = 0xA6;
                params->fog_g = 0x87;
                params->fog_b = 0x8E;
                params->fog_density_pct = 0x4B;
                params->horizon_r = 0x26;
                params->horizon_g = 0x24;
                params->horizon_b = 0x55;
                params->horizon_density_pct = 0x55;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 37.0f;
                params->fog_far = 95.0f;
                break;
            case LEVEL_BONUS_1:
                params->fog_r = 0x16;
                params->fog_g = 0x14;
                params->fog_b = 0x0E;
                params->fog_density_pct = 0x43;
                params->horizon_r = 0x2E;
                params->horizon_g = 0x17;
                params->horizon_b = 0x2D;
                params->horizon_density_pct = 0x47;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 19.0f;
                params->fog_far = 50.0f;
                break;
            case LEVEL_BONUS_3_SITH:
                params->fog_r = 0x2D;
                params->fog_g = 0x2C;
                params->fog_b = 0x2B;
                params->fog_density_pct = 0x40;
                params->horizon_r = 0x10;
                params->horizon_g = 0x11;
                params->horizon_b = 0x1A;
                params->horizon_density_pct = 0x64;
                params->blend_duration = 0.0f;
                params->use_smoothstep = 1;
                params->fog_near = 15.0f;
                params->fog_far = 60.0f;
                break;
        }
    }

    g_fog_preset_buf = *params;
    if (params->blend_duration <= 0.0f) {
        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
            F5_PTR_SET(g_fog_target_params, FogParams, &g_fog_preset_buf);
        } else {
            F5_PTR_SET(g_fog_target_params, FogParams, params);
        }
        g_fog_blend_t = 1.0f;
    } else {
        F5_PTR_SET(g_fog_prev_params, FogParams, F5_PTR_GET(g_fog_target_params, FogParams));
        if (g_mission_flags & MISSION_FLAG_END_TRIGGERED) {
            F5_PTR_SET(g_fog_target_params, FogParams, &g_fog_preset_buf);
        } else {
            F5_PTR_SET(g_fog_target_params, FogParams, params);
        }
        g_fog_blend_t = 0.0f;
    }
}

void fog_params_eval(u8 *out_fog_rgb, u8 *out_horizon_rgb, f32 *out_fog_near, f32 *out_fog_far, s32 *out_fog_density, s32 *out_horizon_density, f32 dt) {
    f32 blend_weight;

    if (g_fog_blend_t >= 1.0f) {
        out_fog_rgb[0] = F5_PTR_GET(g_fog_target_params, FogParams)->fog_r;
        out_fog_rgb[1] = F5_PTR_GET(g_fog_target_params, FogParams)->fog_g;
        out_fog_rgb[2] = F5_PTR_GET(g_fog_target_params, FogParams)->fog_b;
        out_horizon_rgb[0] = F5_PTR_GET(g_fog_target_params, FogParams)->horizon_r;
        out_horizon_rgb[1] = F5_PTR_GET(g_fog_target_params, FogParams)->horizon_g;
        out_horizon_rgb[2] = F5_PTR_GET(g_fog_target_params, FogParams)->horizon_b;
        *out_fog_near = F5_PTR_GET(g_fog_target_params, FogParams)->fog_near;
        *out_fog_far = F5_PTR_GET(g_fog_target_params, FogParams)->fog_far;
        *out_fog_density = (F5_PTR_GET(g_fog_target_params, FogParams)->fog_density_pct * 0x7FFF) / 100;
        *out_horizon_density = (F5_PTR_GET(g_fog_target_params, FogParams)->horizon_density_pct * 0x7FFF) / 100;
        return;
    }

    if (F5_PTR_GET(g_fog_target_params, FogParams)->use_smoothstep != 0) {
        blend_weight = (g_fog_blend_t * -2.0f + 3.0f) * g_fog_blend_t * g_fog_blend_t;
    } else {
        blend_weight = g_fog_blend_t;
    }

    out_fog_rgb[0] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_r + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_r;
    out_fog_rgb[1] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_g + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_g;
    out_fog_rgb[2] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_b + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_b;
    out_horizon_rgb[0] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->horizon_r + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->horizon_r;
    out_horizon_rgb[1] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->horizon_g + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->horizon_g;
    out_horizon_rgb[2] = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->horizon_b + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->horizon_b;
    *out_fog_near = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_near + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_near;
    *out_fog_far = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_far + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_far;
    {
        f32 fog_density_pct = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->fog_density_pct + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->fog_density_pct;
        f32 horizon_density_pct = (1.0f - blend_weight) * F5_PTR_GET(g_fog_prev_params, FogParams)->horizon_density_pct + blend_weight * F5_PTR_GET(g_fog_target_params, FogParams)->horizon_density_pct;
        *out_fog_density = (s32)((fog_density_pct * 32767.0f) / 100.0f);
        *out_horizon_density = (s32)((horizon_density_pct * 32767.0f) / 100.0f);
    }
    g_fog_blend_t += dt / F5_PTR_GET(g_fog_target_params, FogParams)->blend_duration;
}
