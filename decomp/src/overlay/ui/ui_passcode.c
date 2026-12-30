/* Merged Pure-C TU: overlay/ui/ui_passcode (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "n64_pad.h"
#include "f5_shared_types.h"
#include "bfn_engine_structs.h"
#include "f5_fpu_intrinsics.h"

#define PASSCODE_CHAR_COUNT       29
#define PASSCODE_QUAD_FLAGS       0x5E
#define PASSCODE_QUAD_RENDER      0x0E0C9345
#define PASSCODE_UV_ONE           0x1000
#define PASSCODE_ITEM_ALPHA_FLAGS 0x11
#define PASSCODE_WHEEL_INIT_ANGLE 86.8997f

typedef struct {
    s32 flags;
    s32 render_state;
    s32 tex_addr;
    s16 vert0;
    s16 vert1;
    s16 vert2;
    s16 vert3;
    s16 uv[8];
    F5ColorRGBA col[4];
    s16 id;
} PasscodeQuad;
typedef struct {
    /* 0x00 */ u8 pending[8];
    /* 0x08 */ s32 render_flags;
    /* 0x0C */ u32 item_flags;
    /* 0x10 */ F5_PTR_CELL(void) font_cfg;
    /* 0x14 */ F5ColorRGBA tint;
    /* 0x18 */ u8 pad_18[8];
    /* 0x20 */ F5_PTR_CELL(void) prim_list;
    /* 0x24 */ F5_PTR_CELL(void) verts_ptr;
    /* 0x28 */ F5_PTR_CELL(void) normals_ptr;
    /* 0x2C */ u8 pad_2c[0x18];
} PasscodeMeshSlot;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} PasscodeVec3s;
typedef struct {
    f32 m[4][4];
} PasscodeMtx44;
typedef struct PasscodeWheel {
    F5_PTR_CELL(struct PasscodeWheel *) self_ptr; /* 0x00 */
    u8 pad_04[0x08];
    F5_PTR_CELL(void) list_head_a;                /* 0x0C */
    F5_PTR_CELL(struct PasscodeWheel) next;       /* 0x10 */
    u8 pad_14[0x08];
    F5_PTR_CELL(void) next_alt;                   /* 0x1C */
    F5_PTR_CELL(void) list;                       /* 0x20 */
    f32 mtx_a[12];                                /* 0x24..0x53 */
    F5_PTR_CELL(void) list_alt;                   /* 0x54 */
    f32 mtx_b[12];                                /* 0x58..0x87 */
    PasscodeMeshSlot slots[2];                    /* 0x88..0x10F */
    u8 glyph_storage_a[8];                        /* 0x110..0x117 */
    F5_PTR_CELL(void) quads_a_ptr;                /* 0x118 */
    s32 quad_count_a;                             /* 0x11C */
    u8 uv_storage_a[8];                           /* 0x120..0x127 */
    F5_PTR_CELL(void) quads_b_ptr;                /* 0x128 */
    s32 quad_count_b;                             /* 0x12C */
    PasscodeQuad quads_a[PASSCODE_CHAR_COUNT];    /* 0x130..0x787 */
    PasscodeQuad quads_b[PASSCODE_CHAR_COUNT];    /* 0x788..0xDDF */
    PasscodeVec3s verts[PASSCODE_CHAR_COUNT * 4]; /* 0xDE0..0x1097 */
    Vec3f normals[PASSCODE_CHAR_COUNT];           /* 0x1098..0x11F3 */
    union {
        f32 f;
        s32 raw;
    } vel;                                        /* 0x11F4 */
    f32 angle;                                    /* 0x11F8 */
    f32 anim_t;                                   /* 0x11FC */
    f32 pos_x;                                    /* 0x1200 */
    f32 pos_y;                                    /* 0x1204 */
    f32 rot_x;                                    /* 0x1208 */
    f32 base_scale;                               /* 0x120C */
    u8 cur_item;                                  /* 0x1210 */
} PasscodeWheel;

extern F5ColorRGBA g_options_color_b;
extern F5ColorRGBA k_credits_font_rgb;
extern s32 g_ui_fonts[];
extern s32 g_passcode_font_cfg;
extern F5_PTR_CELL(u8) g_stats_code_chars;
extern F5_PTR_CELL(void) g_ui_primary_font;
extern f32 g_frame_dt;
extern F5_PTR_CELL(PasscodeWheel) g_ui_canvas_ctx;
extern f32 g_ui_delta_time;
extern Vec3f g_passcode_light_dir;

extern void *heap_alloc(s32, s32);
extern void matrix_identity_init(f32 *);
extern void mem_zero_dcache(void *, s32);
extern void node_pending_pair_clear(void *);
extern void record_emit_driver(void *);
extern F5_RET_ABI(u16, s32) font_atlas_get_char_tile_id(s32, u8);
extern f32 vec3_normalize(Vec3f *);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 __cosf(f32);
extern f32 sinf(f32);
extern F5_RET_ABI(s8, s32) font_atlas_get_char_width(void *, u8);
extern f32 float_fmod_wrap(f32, f32);
extern void vec3_add_inplace(f32 *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(f32 *, f32);
extern void rot_matrix_angle_neg_call(f32 *, f32);
extern void matrix_scale_init(f32 *, f32, f32, f32);
extern void rot_matrix_y_deg(PasscodeMtx44 *, f32);
extern void c_memcpy(void *, void *, s32);
extern void mtx34_transform_point(PasscodeMtx44 *, Vec3f *, Vec3f *);
extern s32 pad_read_buttons(s32);
extern void ui_sfx_type(void);
extern void heap_free(void *);
extern void desc_chunk_list_append(void *);
void ui_passcode_glyph_update(u8 char_idx, f32 glyph_scale);
void ui_passcode_wheel_config(f32 pos_x, f32 pos_y, f32 rot_x, f32 base_scale);

extern F5_PTR_CELL(void) g_stats_wheel;

void ui_passcode_wheel_init(f32 pos_x, f32 pos_y, f32 rot_x, f32 base_scale) {

    s32 *font_tbl;
    PasscodeWheel *wheel;
    s32 char_idx;

    wheel = heap_alloc(0x1214, 0);
    F5_PTR_SET(g_stats_wheel, void, (void *)(wheel));
    mem_zero_dcache(wheel, 0x1214);
    matrix_identity_init(wheel->mtx_a);
    matrix_identity_init(wheel->mtx_b);

    {
        F5_PTR_SET(wheel->list_head_a, void, &wheel->list);
        F5_PTR_SET(wheel->next_alt, void, &wheel->list_alt);
        F5_PTR_SET(wheel->list, void, wheel->slots[0].pending);
        F5_PTR_SET(wheel->list_alt, void, wheel->slots[1].pending);
        F5_PTR_SET(wheel->slots[0].prim_list, void, wheel->glyph_storage_a);
        F5_PTR_SET(wheel->slots[0].verts_ptr, void, wheel->verts);
        F5_PTR_SET(wheel->slots[0].normals_ptr, void, wheel->normals);
        wheel->slots[0].render_flags = 0x06C60182;
        F5_PTR_SET(wheel->slots[0].font_cfg, void, &g_passcode_font_cfg);
        F5_PTR_SET(wheel->slots[1].prim_list, void, wheel->uv_storage_a);
        F5_PTR_SET(wheel->slots[1].verts_ptr, void, wheel->verts);
        wheel->slots[1].render_flags = 0x06D60080;
        F5_PTR_SET(wheel->quads_a_ptr, void, wheel->quads_a);
        wheel->quad_count_a = PASSCODE_CHAR_COUNT;
        F5_PTR_SET(wheel->quads_b_ptr, void, wheel->quads_b);
        wheel->quad_count_b = PASSCODE_CHAR_COUNT;
    }

    font_tbl = g_ui_fonts;
    for (char_idx = 0; char_idx < PASSCODE_CHAR_COUNT; char_idx++) {
        PasscodeQuad *front_quad = &wheel->quads_a[char_idx];
        PasscodeQuad *back_quad = &wheel->quads_b[char_idx];
        s32 font;
        u8 *chars;
        s32 glyph;

        font = font_tbl[1];
        chars = F5_PTR_GET(g_stats_code_chars, u8);
        front_quad->flags = PASSCODE_QUAD_FLAGS;
        front_quad->render_state = PASSCODE_QUAD_RENDER;
        front_quad->tex_addr = 0;
        back_quad->flags = PASSCODE_QUAD_FLAGS;
        back_quad->render_state = PASSCODE_QUAD_RENDER;
        back_quad->tex_addr = 0;

        glyph = F5_PACK_MAT_ONLY(font_atlas_get_char_tile_id(font, chars[char_idx]));
        front_quad->vert3 = back_quad->vert1 = char_idx * 4 + 1;
        front_quad->vert1 = back_quad->vert3 = char_idx * 4 + 2;
        front_quad->vert2 = back_quad->vert2 = char_idx * 4 + 3;
        front_quad->tex_addr = back_quad->tex_addr = glyph;
        front_quad->vert0 = back_quad->vert0 = char_idx * 4;
        front_quad->id = back_quad->id = char_idx;

        front_quad->col[0] = front_quad->col[3] = k_credits_font_rgb;
        front_quad->col[1] = front_quad->col[2] = k_credits_font_rgb;
        back_quad->col[0] = back_quad->col[1] = back_quad->col[2] = back_quad->col[3] = g_options_color_b;

        back_quad->uv[2] = PASSCODE_UV_ONE;
        back_quad->uv[5] = PASSCODE_UV_ONE;
        back_quad->uv[4] = PASSCODE_UV_ONE;
        back_quad->uv[7] = PASSCODE_UV_ONE;
        front_quad->uv[6] = PASSCODE_UV_ONE;
        front_quad->uv[5] = PASSCODE_UV_ONE;
        front_quad->uv[4] = PASSCODE_UV_ONE;
        front_quad->uv[3] = PASSCODE_UV_ONE;

        ui_passcode_glyph_update(char_idx, 1.0f);
    }

    ui_passcode_wheel_config(pos_x, pos_y, rot_x, base_scale);
    node_pending_pair_clear(wheel->slots[0].pending);
    node_pending_pair_clear(wheel->slots[1].pending);
    record_emit_driver(wheel->slots[0].pending);
    record_emit_driver(wheel->slots[1].pending);
}

void ui_passcode_item_flags_update(f32 alpha_norm) {

    PasscodeWheel *wheel = ((PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void));
    s32 item_idx;

    if (alpha_norm < 1.0f) {
        for (item_idx = 0; item_idx < 2; item_idx++) {
            F5ColorRGBA *tint;
            wheel->slots[item_idx].item_flags |= PASSCODE_ITEM_ALPHA_FLAGS;
            tint = &wheel->slots[item_idx].tint;
            tint->r = 0xFF;
            tint->g = 0xFF;
            tint->b = 0xFF;
            tint->a = (u8)(alpha_norm * 255.0f);
        }
    } else {
        for (item_idx = 0; item_idx < 2; item_idx++) {
            wheel->slots[item_idx].item_flags &= ~PASSCODE_ITEM_ALPHA_FLAGS;
        }
    }
}

void ui_passcode_glyph_update(u8 char_idx, f32 glyph_scale) {

    F5Vec3fPadded fwd;
    F5Vec3fPadded up;
    F5Vec3fPadded right;
    f32 half_w;
    s32 row;
    s32 col;
    s32 vert_idx;
    PasscodeWheel *geom = ((PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void));
    f32 angle = ((f32)char_idx * TWO_PI_F) / 29.0f - 0.108330786f;
    f32 char_w = (f32)font_atlas_get_char_width(F5_PTR_GET(g_ui_primary_font, void), F5_PTR_GET(g_stats_code_chars, u8)[char_idx]);
    f32 cx = __cosf(angle) * 2.5f;
    f32 cz = sinf(angle) * 2.5f;

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fwd.x = cx;
    fwd.y = 0.0f;
    fwd.z = cz;
    vec3_normalize((Vec3f *)&fwd);
    vec3_cross((Vec3f *)&right, (Vec3f *)&fwd, (Vec3f *)&up);

    half_w = char_w * 0.0125f * 0.8f;
    right.x *= half_w;
    right.y *= half_w;
    right.z *= half_w;

    vert_idx = char_idx * 4;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            s32 tx;
            s32 tz;
            f32 right_z;
            u8 *vert_z_base;
            s16 *vert_z_ptr;
            if (col == 0) {
                tx = (s16)((cx + (-right.x) * glyph_scale) * 256.0f);
            } else {
                tx = (s16)((cx + right.x * glyph_scale) * 256.0f);
            }
            geom->verts[vert_idx].x = tx;
            geom->verts[vert_idx].y = (s16)(((f32)row + -0.5f) * 0.5f * glyph_scale * 256.0f);
            vert_z_base = (u8 *)&geom->verts[0].z;
            vert_z_ptr = (s16 *)(vert_z_base + vert_idx * 6);
            right_z = right.z;
            if (col == 0) {
                tz = (s16)((cz + (-right.z) * glyph_scale) * 256.0f);
            } else {
                tz = (s16)((cz + right_z * glyph_scale) * 256.0f);
            }
            *vert_z_ptr = tz;
            vert_idx++;
        }
    }

    geom->normals[char_idx].x = -cx;
    geom->normals[char_idx].y = 0.0f;
    geom->normals[char_idx].z = -cz;
    vec3_normalize(&geom->normals[char_idx]);
}

u8 ui_passcode_wheel_update(f32 visible_scale, s32 allow_input, s32 pulse_selected) {

    F5Vec3fPadded light_dir;
    PasscodeMtx44 light_rot_mtx;
    PasscodeWheel *wheel = ((PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void));
    u8 selected_idx;
    f32 scale_pulse;

    if (allow_input != 0 && (pad_read_buttons(0) & F5_PAD_RIGHT_ANY)) {
        wheel->vel.f += 7.5f;
        if (wheel->vel.f > 150.0f) {
            wheel->vel.f = 150.0f;
        }
    } else if (allow_input != 0 && (pad_read_buttons(0) & F5_PAD_LEFT_ANY)) {
        wheel->vel.f -= 7.5f;
        if (wheel->vel.f < -150.0f) {
            wheel->vel.f = -150.0f;
        }
    } else if (wheel->vel.f != 0.0f) {
        f32 snap;
        if (wheel->vel.f < 0.0f) {
            wheel->vel.f += fabsf(wheel->vel.f) * 5.0f * 0.04f;
            if (wheel->vel.f > -20.0f) {
                wheel->vel.f = -20.0f;
            }
        } else if (wheel->vel.f > 0.0f) {
            wheel->vel.f -= fabsf(wheel->vel.f) * 5.0f * 0.04f;
            if (wheel->vel.f < 20.0f) {
                wheel->vel.f = 20.0f;
            }
        }
        snap = wheel->angle - float_fmod_wrap(wheel->angle, 360.0f / 29.0f) + 10.0f;
        if (fabsf(wheel->vel.f) < 25.0f) {
            if (wheel->angle < snap ? (snap - wheel->angle < 0.5f) : (wheel->angle - snap < 0.5f)) {
                wheel->angle = snap;
                wheel->vel.f = 0.0f;
            }
        }
    }

    wheel->angle += g_ui_delta_time * wheel->vel.f;
    if (wheel->angle < 0.0f) {
        wheel->angle += 360.0f;
    }
    if (wheel->angle >= 360.0f) {
        wheel->angle -= 360.0f;
    }

    if (visible_scale > 0.05f) {
        f32 wheel_scale = wheel->base_scale * visible_scale;
        matrix_scale_init(wheel->mtx_a, wheel_scale, wheel_scale, wheel_scale);
        rot_matrix_angle_neg_call(wheel->mtx_a, wheel->angle + (1.0f - visible_scale) * 69.69f);
        sincos_rotate_buffer_scaled(wheel->mtx_a, wheel->rot_x);
        vec3_add_inplace(wheel->mtx_a, wheel->pos_x, wheel->pos_y, 2.41421f);
        c_memcpy(wheel->mtx_b, wheel->mtx_a, sizeof(wheel->mtx_a));

        light_dir.x = 1.0f;
        light_dir.y = 0.0f;
        light_dir.z = 0.0f;
        rot_matrix_y_deg(&light_rot_mtx, g_frame_dt * 85.0f);
        mtx34_transform_point(&light_rot_mtx, (Vec3f *)&light_dir, (Vec3f *)&light_dir);
        g_passcode_light_dir = *(Vec3f *)&light_dir;

        ui_passcode_item_flags_update(visible_scale);
        F5_PTR_SET(wheel->self_ptr, struct PasscodeWheel *, (struct PasscodeWheel **)&wheel->next);
        F5_PTR_SET(wheel->next, struct PasscodeWheel, F5_PTR_GET(g_ui_canvas_ctx, PasscodeWheel));
        F5_PTR_SET(g_ui_canvas_ctx, PasscodeWheel, wheel);
    } else {
        wheel->cur_item = INVALID_IDX_U8;
        wheel->anim_t = 0.0f;
    }

    selected_idx = (u8)(u32)((float_fmod_wrap(wheel->angle + 270.0f + 0.04027778f, 360.0f) / 360.0f) * 29.0f + 0.75f);
    if (selected_idx >= PASSCODE_CHAR_COUNT) {
        selected_idx -= PASSCODE_CHAR_COUNT;
    }
    if (selected_idx != wheel->cur_item) {
        if (wheel->cur_item != INVALID_IDX_U8) {
            ui_passcode_glyph_update(wheel->cur_item, 1.0f);
            ui_sfx_type();
        }
        wheel->cur_item = selected_idx;
        wheel->anim_t = 0.0f;
    }

    if (pulse_selected != 0) {
        scale_pulse = (sinf(wheel->anim_t * 6.2f) * 0.2f + 0.1f) * visible_scale + 1.0f;
    } else {
        scale_pulse = 1.0f;
    }
    ui_passcode_glyph_update(selected_idx, scale_pulse);
    wheel->anim_t += g_ui_delta_time;
    return selected_idx;
}

void ui_passcode_wheel_destroy(void) {

    desc_chunk_list_append(((PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void))->slots[1].pending);
    desc_chunk_list_append(((PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void))->slots[0].pending);
    heap_free(F5_PTR_GET(g_stats_wheel, void));
}

void ui_passcode_wheel_config(f32 pos_x, f32 pos_y, f32 rot_x, f32 base_scale) {
    PasscodeWheel *wheel = (PasscodeWheel *)F5_PTR_GET(g_stats_wheel, void);

    wheel->angle = PASSCODE_WHEEL_INIT_ANGLE;
    wheel->vel.raw = 0;
    wheel->pos_x = pos_x;
    wheel->pos_y = pos_y;
    wheel->rot_x = rot_x;
    wheel->base_scale = base_scale;
}
