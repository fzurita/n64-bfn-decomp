/* Merged Pure-C TU: overlay/fx/explosions (10 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef union {
    u16 ids[1];
    s32 raw;
} IonExpTexmatTable;

typedef union {
    u16 ids[1];
    u16 raw;
} IonExp2TexmatTable;

extern IonExpTexmatTable g_ion_exp_texmat_ids;
extern IonExp2TexmatTable g_ion_exp2_texmat_ids;

typedef enum ExplSpriteFlags {
    EXPL_RAND_BYTE_MASK     = 0x00FF,
    EXPL_SPRITE_FLAG_ACTIVE = 0x0100,
    EXPL_SPRITE_FLAG_TINTED = 0x0200,
    EXPL_SPRITE_FLAG_LIT    = 0x0300,
    EXPL_SPRITE_ORIENT_MASK = 0x1C00
} ExplSpriteFlags;

#define DRAW_CTX_FLAG_BRIGHT_FLASH 0x60000

typedef enum IonSparkMode {
    ION_SPARK_MODE_STANDARD = 0,
    ION_SPARK_MODE_FAST_POP = 1
} IonSparkMode;

typedef struct {
    f32 sx;
    f32 sy;
    u32 rgba;
    u16 tex;
    u16 flags;
    s16 dx;
    s16 dy;
    s16 dz;
    u8 pad16[0x12];
    F5_PTR_CELL(void) next;
    Vec3f pos;
    f32 frame;
    u8 pad3C[0x11];
    u8 is_bright;
    u8 pad4E[2];
    f32 delay;
    s32 snd;
} ExplSpriteState;
typedef struct {
    u32 flags;
    F5_PTR_CELL(ExplSpriteState) state;
    u8 pad8[0xC];
    u32 actor_id;
} ExplSpriteActor;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    u32 pad4;
    f32 scale;
    u32 scale2;
    u8 is_bright;
    u8 pad11[3];
    f32 delay;
    s32 snd;
} ExplSpriteInitArg;
typedef struct {
    u32 pad0;
    F5_PTR_CELL(Vec3f) cam;
    u8 pad8[0xA8];
    u32 render_flags;
    u8 padB4[0x14];
    union {
        F5_PTR_CELL(ExplSpriteState) sprite_head;
        s16 alias_s16;
    } uC8;
} ExplSpriteDrawCtx;
typedef struct {
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 tex;
    u16 flags;
    s16 dx;
    s16 dy;
    s16 dz;
    u16 pad16;
    u8 pad18[0x10];
    F5_PTR_CELL(void) next;
    Vec3f pos;
    f32 frame;
    f32 age;
    f32 alpha;
    f32 size;
    f32 sizeRate;
    u8 mode;
} IonSparkState;
typedef struct {
    u8 pad0[0x4];
    F5_PTR_CELL(IonSparkState) part;
    u8 pad8[0xC];
    s32 id;
} IonSparkActor;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    F5_PTR_CELL(u8) rgb;
    f32 scale0;
    f32 scale1;
    u8 mode;
} IonSparkInitArg;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) camPos;
    u8 pad8[0xC0];
    union {
        F5_PTR_CELL(IonSparkState) head;
        s16 alias_s16;
    } uC8;
} IonSparkDrawCtx;
typedef struct {
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u16 tex;
    u16 flags;
    s16 dx;
    s16 dy;
    s16 dz;
    u16 pad16;
    u8 pad18[0x8];
    s32 vel_pad;
    u8 pad24[0x4];
    F5_PTR_CELL(void) next;
    Vec3f pos;
    s32 frame_pad;
    f32 age;
    f32 alpha;
    u8 pad44[0xC];
    f32 delay;
} SmokePuffState;
typedef struct {
    u8 pad0[0x4];
    F5_PTR_CELL(SmokePuffState) part;
    u8 pad8[0xC];
    s32 id;
} SmokePuffActor;
typedef struct {
    F5_PTR_CELL(Vec3f) pos;
    f32 scale;
    F5_PTR_CELL(u8) rgba;
    f32 delay;
} SmokePuffInitArg;
typedef struct {
    f32 dt;
    F5_PTR_CELL(Vec3f) camPos;
    u8 pad8[0xC0];
    union {
        F5_PTR_CELL(SmokePuffState) head;
        s16 alias_s16;
    } uC8;
    u8 padCC[0x194];
    f32 dt4;
} SmokePuffDrawCtx;
typedef struct {
    f32 x, y, z;
} ExplSpawnVec3f;
typedef struct {
    F5_PTR_CELL(ExplSpawnVec3f) pos;
    s32 pad04;
    f32 scale1;
    f32 scale2;
    u8 is_bright;
    u8 pad11[3];
    f32 delay;
    s32 snd;
} ExplSpawnArgs;
typedef struct {
    f32 x, y, z;
} ExplBrightVec3f;
typedef struct {
    F5_PTR_CELL(ExplBrightVec3f) pos;
    s32 pad04;
    f32 scale1;
    f32 scale2;
    u8 is_bright;
    u8 pad11[3];
    f32 delay;
    s32 snd;
} ExplBrightArgs;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ExplPaletteRgba;
typedef struct {
    s32 pos;
    s32 pad04;
    f32 scale0;
    s32 scale1;
    s8 is_bright;
    u8 pad11[3];
    s32 delay;
    u8 pad18[0x20];
} ExplTinyArgs;
typedef struct {
    s32 pos;
    s32 rgb_ptr;
    f32 scale0;
    f32 scale1;
    s8 is_flash;
    u8 pad11[0x27];
} IonSparkSpawnArgs;
typedef struct {
    s32 pos;
    s32 rgb_ptr;
    f32 scale0;
    f32 scale1;
    s8 is_flash;
    u8 pad11[0x27];
} IonFlashSpawnArgs;

extern u8 g_current_level_id;
extern u8 g_is_low_ram_4mb;
extern u16 g_smoke_exp_texmat_id;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_cutscene_active;
extern s32 g_explosion_spawn_count;
extern ExplPaletteRgba g_dust_ramp_primary[16];
extern ExplPaletteRgba g_dust_ramp_blend[16];
extern ExplPaletteRgba g_dust_ramp_secondary[16];

extern s32 fx_rand_int(void);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void billboard_explo_spawn(ExplSpawnVec3f *, f32, f32, s32);
extern void billboard_explo_spawn_alt(ExplBrightVec3f *, f32, f32, s32);
extern void heap_free(void *);
extern s32 heap_largest_free_cell_size(void);
extern ExplPaletteRgba *asset_load_file(const char *, s32);
extern u16 *tex_load_pack(const char *, const char *, void *, u32, s32);
extern void billboard_explo_init(void);

extern u32 actor_list_add(u32, void *);
extern void actor_destroy(u32);
extern s32 hob_sphere_frustum_cull(void *, void *, f32);
extern u8 g_entity_list_targetable[];
extern u8 g_explo_texmat_ids[];
extern u8 g_explo_hi_texmat_ids[];
extern s32 actor_create(s32, s32, s32, u8);
extern void *camera_get_active(s32);
extern s32 dyn_light_spawn_flash(void *, f32, f32, s32, f32);

s32 explosion_sprite_actor_handler(ExplSpriteActor *actor_obj, u16 msg_id, void *event_data) {

    ExplSpriteState *expl = F5_PTR_GET(actor_obj->state, ExplSpriteState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        ExplSpriteInitArg *msg = (ExplSpriteInitArg *)event_data;
        f32 sz;
        expl->flags = EXPL_SPRITE_FLAG_ACTIVE;
        expl->flags |= fx_rand_int() & EXPL_SPRITE_ORIENT_MASK;
        sz = ((f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK) / 255.0f + 2.5f) * msg->scale;
        expl->sy = sz;
        expl->sx = sz;
        expl->pos = *F5_PTR_GET(msg->pos, Vec3f);
        expl->frame = 0.0f;
        expl->delay = msg->delay;
        expl->snd = msg->snd;
        expl->is_bright = (msg->is_bright != 0);
        actor_list_add(F5_PTR_LOAD(g_entity_list_targetable, void), actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        return 1;
    case ACTOR_MSG_UPDATE: {
        expl->delay -= *(f32 *)event_data;
        if (expl->delay > 0.0f) {
            return 1;
        }
        expl->delay = 0.0f;
        if (expl->snd != -1) {
            sound_play_3d_weapon_sfx(&expl->pos, expl->snd);
            expl->snd = -1;
        }
        expl->frame += *(f32 *)event_data * 20.0f;
        if ((s32)expl->frame >= 20) {
            actor_destroy(actor_obj->actor_id);
        }
        return 1;
    }
    case ACTOR_MSG_DRAW: {
        ExplSpriteDrawCtx *draw_ctx = (ExplSpriteDrawCtx *)event_data;
        s32 idx;
        Vec3f *cam;
        if (expl->delay > 0.0f) {
            return 1;
        }
        if (hob_sphere_frustum_cull(draw_ctx, &expl->pos, 1.0f) != 0) {
            u16 *tbl = ((u16 *)g_explo_texmat_ids);
            idx = (s32)expl->frame;
            expl->tex = tbl[idx];
            if ((g_is_low_ram_4mb == 0 || g_current_level_id == LEVEL_SPECIAL_DARK) && idx < 19) {
                if (expl->frame - (f32)idx > 0.5f) {
                    expl->tex = ((u16 *)g_explo_hi_texmat_ids)[idx];
                }
            }
            cam = F5_PTR_GET(draw_ctx->cam, Vec3f);
            {
                f32 dx = (expl->pos.x - cam->x) * 16.0f;
                f32 dy = (expl->pos.y - cam->y) * 16.0f;
                f32 dz = (expl->pos.z - cam->z) * 16.0f;
                expl->dx = (s16)dx;
                expl->dy = (s16)dy;
                expl->dz = (s16)dz;
            }
            F5_PTR_SET(expl->next, void, F5_PTR_GET(draw_ctx->uC8.sprite_head, void));
            F5_PTR_SET(draw_ctx->uC8.sprite_head, void, expl);
            if (expl->is_bright != 0) {
                draw_ctx->render_flags |= DRAW_CTX_FLAG_BRIGHT_FLASH;
            }
        }
        break;
    }
    }
    return 1;
}

s32 ion_spark_actor_handler(IonSparkActor *actor_obj, u16 msg_id, void *event_data) {

    IonSparkState *p = F5_PTR_GET(actor_obj->part, IonSparkState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        IonSparkInitArg *init = (IonSparkInitArg *)event_data;
        p->flags = EXPL_SPRITE_FLAG_LIT;
        p->flags |= fx_rand_int() & EXPL_SPRITE_ORIENT_MASK;
        p->b = 0xFF;
        p->g = 0xFF;
        p->r = 0xFF;
        p->a = 0xFF;
        p->alpha = 255.0f;
        p->mode = init->mode;
        switch (p->mode) {
        case ION_SPARK_MODE_STANDARD:
        default:
            p->tex = g_ion_exp_texmat_ids.ids[0];
            break;
        case ION_SPARK_MODE_FAST_POP:
            p->tex = g_ion_exp2_texmat_ids.ids[0];
            break;
        }
        p->size = (((f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK) / 255.0f) + 2.5f) * init->scale0;
        p->sizeRate = ((((f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK) / 255.0f) + 2.5f) * init->scale1) - p->size;
        p->sy = p->size;
        p->sx = p->size;
        if (F5_PTR_GET(init->rgb, u8) != NULL) {
            p->r = F5_PTR_GET(init->rgb, u8)[0];
            p->g = F5_PTR_GET(init->rgb, u8)[1];
            p->b = F5_PTR_GET(init->rgb, u8)[2];
        }
        p->pos = *F5_PTR_GET(init->pos, Vec3f);
        p->frame = 0.0f;
        p->age = 0.0f;
        actor_list_add(((s32 *)g_entity_list_targetable)[0], actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
    case ACTOR_MSG_DAMAGE:
    case ACTOR_MSG_PRELOAD:
    case ACTOR_MSG_SCRIPT_CMD:
        return 1;
    case ACTOR_MSG_UPDATE: {
        f32 *dt = (f32 *)event_data;
        p->age += *dt;
        switch (p->mode) {
        case ION_SPARK_MODE_STANDARD:
        default:
            p->frame += *dt * 120.0f;
            p->size += p->sizeRate * *dt;
            p->sy = p->size;
            p->sx = p->size;
            if (p->age >= 0.5f) {
                p->alpha -= *dt * 512.0f;
                if (p->alpha > 0.0f) {
                    p->a = (u8)(u32)p->alpha;
                    return 1;
                }
                actor_destroy(actor_obj->id);
                return 1;
            }
            return 1;
        case ION_SPARK_MODE_FAST_POP:
            p->frame = 2.0f * (p->age * 8.0f);
            p->alpha = 255.0f - (2.0f * (p->age * 255.0f));
            p->size += 2.0f * (p->sizeRate * *dt);
            p->sy = p->size;
            p->sx = p->size;
            if (p->age <= 0.5f) {
                p->a = (u8)(u32)p->alpha;
                return 1;
            }
            actor_destroy(actor_obj->id);
            return 1;
        }
    }
    case ACTOR_MSG_DRAW: {
        IonSparkDrawCtx *draw_ctx = (IonSparkDrawCtx *)event_data;
        if (hob_sphere_frustum_cull(draw_ctx, &p->pos, 1.0f) != 0) {
            switch (p->mode) {
            case ION_SPARK_MODE_STANDARD:
            default:
                p->tex = g_ion_exp_texmat_ids.ids[(s32)p->frame % 6];
                break;
            case ION_SPARK_MODE_FAST_POP:
                p->tex = g_ion_exp2_texmat_ids.ids[(s32)p->frame % 8];
                break;
            }
            p->dx = (s16)(s32)((p->pos.x - F5_PTR_GET(draw_ctx->camPos, Vec3f)->x) * 16.0f);
            p->dy = (s16)(s32)((p->pos.y - F5_PTR_GET(draw_ctx->camPos, Vec3f)->y) * 16.0f);
            p->dz = (s16)(s32)((p->pos.z - F5_PTR_GET(draw_ctx->camPos, Vec3f)->z) * 16.0f);
            F5_PTR_SET(p->next, void, F5_PTR_GET(draw_ctx->uC8.head, void));
            F5_PTR_SET(draw_ctx->uC8.head, void, p);
        }
        return 1;
    }
    case ACTOR_MSG_CUSTOM_CMD:
        p->pos = *(Vec3f *)event_data;
        break;
    }
    return 1;
}

s32 smoke_puff_actor_handler(SmokePuffActor *actor_obj, u16 msg_id, void *event_data) {

    SmokePuffState *p = F5_PTR_GET(actor_obj->part, SmokePuffState);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        SmokePuffInitArg *init = (SmokePuffInitArg *)event_data;
        f32 s;
        p->flags = EXPL_SPRITE_FLAG_LIT;
        p->flags |= fx_rand_int() & EXPL_SPRITE_ORIENT_MASK;
        p->vel_pad = 0;
        p->r = F5_PTR_GET(init->rgba, u8)[0];
        p->g = F5_PTR_GET(init->rgba, u8)[1];
        p->b = F5_PTR_GET(init->rgba, u8)[2];
        p->alpha = (f32)F5_PTR_GET(init->rgba, u8)[3];
        p->a = (u8)(u32)p->alpha;
        p->tex = g_smoke_exp_texmat_id;
        s = (((f32)(fx_rand_int() & EXPL_RAND_BYTE_MASK) / 255.0f) + 2.5f) * init->scale;
        p->sy = s;
        p->sx = s;
        p->pos = *F5_PTR_GET(init->pos, Vec3f);
        p->frame_pad = 0;
        p->age = 0.0f;
        p->delay = init->delay;
        actor_list_add(((s32 *)g_entity_list_targetable)[0], actor_obj);
        return 1;
    }
    case ACTOR_MSG_FREE:
        return 1;
    case ACTOR_MSG_UPDATE: {
        f32 *dt = (f32 *)event_data;
        p->delay -= *dt;
        if (!(p->delay > 0.0f)) {
            p->age += *dt;
            p->alpha -= *dt * 512.0f;
            p->sx *= 1.1f;
            p->sy *= 1.1f;
            p->pos.y -= *dt * 10.0f;
            if (p->alpha > 0.0f) {
                p->a = (u8)(u32)p->alpha;
            } else {
                actor_destroy(actor_obj->id);
            }
        }
        return 1;
    }
    case ACTOR_MSG_DRAW: {
        SmokePuffDrawCtx *draw_ctx = (SmokePuffDrawCtx *)event_data;
        p->delay -= draw_ctx->dt4;
        if (!(p->delay > 0.0f) && hob_sphere_frustum_cull(draw_ctx, &p->pos, 1.0f) != 0) {
            f32 dx = (p->pos.x - F5_PTR_GET(draw_ctx->camPos, Vec3f)->x) * 16.0f;
            f32 dy = (p->pos.y - F5_PTR_GET(draw_ctx->camPos, Vec3f)->y) * 16.0f;
            f32 dz = (p->pos.z - F5_PTR_GET(draw_ctx->camPos, Vec3f)->z) * 16.0f;
            p->tex = g_smoke_exp_texmat_id;
            p->dx = (s16)(s32)dx;
            p->dy = (s16)(s32)dy;
            p->dz = (s16)(s32)dz;
            F5_PTR_SET(p->next, void, F5_PTR_GET(draw_ctx->uC8.head, void));
            F5_PTR_SET(draw_ctx->uC8.head, void, p);
        }
        return 1;
    }
    default:
        return 1;
    }
}

void explosion_spawn(ExplSpawnVec3f *origin, f32 scale, s32 spawn_flash, f32 delay, s32 sfx_id) {

    ExplSpawnArgs args;
    ExplSpawnVec3f diff;
    ExplSpawnVec3f *cam;
    f32 dist_sq;

    cam = camera_get_active(0);
    if (spawn_flash != 0) {
        if (g_is_indoor_sector_level != 0) {
            dyn_light_spawn_flash(origin, 40.0f, 20.0f, 0, 1.0f);
        } else {
            dyn_light_spawn_flash(origin, 10.0f, 20.0f, 0, 0.7f);
        }
    }
    diff.x = origin->x - cam->x;
    diff.y = origin->y - cam->y;
    diff.z = origin->z - cam->z;
    dist_sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    g_explosion_spawn_count++;
    if (g_is_low_ram_4mb == 0) {
        if (scale > 0.02001f && (dist_sq < 3600.0f || g_is_cutscene_active != 0)) {
            billboard_explo_spawn(origin, scale * 66.0f, delay, sfx_id);
            return;
        }
    }
    F5_PTR_SET(args.pos, ExplSpawnVec3f, origin);
    if (g_is_indoor_sector_level == 0) {
        args.scale1 = scale * 0.33f;
        args.scale2 = scale * 0.33f;
    } else {
        args.scale1 = scale;
        args.scale2 = scale;
    }
    args.delay = delay;
    args.snd = sfx_id;
    args.is_bright = 0;
    actor_create(&explosion_sprite_actor_handler, &args, 1, 0xA);
}

void explosion_spawn_bright(ExplBrightVec3f *origin, f32 scale, s32 spawn_flash, f32 delay, s32 sfx_id) {

    ExplBrightArgs args;
    ExplBrightVec3f diff;
    ExplBrightVec3f *cam;
    f32 dist_sq;

    cam = camera_get_active(0);
    if (spawn_flash != 0) {
        if (g_is_indoor_sector_level != 0) {
            dyn_light_spawn_flash(origin, 40.0f, 20.0f, 0, 1.0f);
        } else {
            dyn_light_spawn_flash(origin, 10.0f, 20.0f, 0, 0.7f);
        }
    }
    diff.x = origin->x - cam->x;
    diff.y = origin->y - cam->y;
    diff.z = origin->z - cam->z;
    dist_sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    g_explosion_spawn_count++;
    if (g_is_low_ram_4mb == 0) {
        if (scale > 0.02001f && (dist_sq < 3600.0f || g_is_cutscene_active != 0)) {
            billboard_explo_spawn_alt(origin, scale * 66.0f, delay, sfx_id);
            return;
        }
    }
    F5_PTR_SET(args.pos, ExplBrightVec3f, origin);
    if (g_is_indoor_sector_level == 0) {
        args.scale1 = scale * 0.33f;
        args.scale2 = scale * 0.33f;
    } else {
        args.scale1 = scale;
        args.scale2 = scale;
    }
    args.delay = delay;
    args.snd = sfx_id;
    args.is_bright = 1;
    actor_create(&explosion_sprite_actor_handler, &args, 1, 0xA);
}

static inline f32 clamp_u8(f32 v) {
    f32 c = (v < 255.0f) ? v : 255.0f;
    return (c > 0.0f) ? c : 0.0f;
}

void explosions_init(void) {

    ExplPaletteRgba *pal;
    s32 i;

    g_explosion_spawn_count = 0;
    if (g_is_low_ram_4mb != 0 && g_current_level_id != LEVEL_SPECIAL_DARK) {
        tex_load_pack("explo2_IMGS", "explo_tex", ((s32 *)g_explo_texmat_ids), 0, 3);
    } else {
        heap_largest_free_cell_size();
        tex_load_pack("explo2_IMGS", "explo_tex", ((s32 *)g_explo_texmat_ids), 0, 0);
        heap_largest_free_cell_size();
        tex_load_pack("explo2hi_IMGS", "explh_tex", ((s32 *)g_explo_hi_texmat_ids), 0, 0);
        heap_largest_free_cell_size();
    }
    tex_load_pack("ionexp_IMGS", "iexplo_tx", &g_ion_exp_texmat_ids.raw, 0,
                  (g_is_low_ram_4mb != 0 && (g_is_indoor_sector_level != 0 || g_current_level_id == LEVEL_SPECIAL_DARK)) ? 8 : 0);
    tex_load_pack("ionex2_IMGS", "iexpl2_tx", &g_ion_exp2_texmat_ids.raw, 0,
                  (g_is_low_ram_4mb != 0 && (g_is_indoor_sector_level != 0 || g_current_level_id == LEVEL_SPECIAL_DARK)) ? 8 : 0);
    tex_load_pack("smkexp_IMGS", "sexplo_tx", &g_smoke_exp_texmat_id, 0, 0);

    pal = asset_load_file("dust_PAL", 0);
    for (i = 0; i < 16; i++) {
        f32 start_r, start_g, start_b, start_a;
        f32 lerp_r, lerp_g, lerp_b, lerp_a;
        s32 idx;

        g_dust_ramp_primary[i].r = pal[g_current_level_id - 1].r;
        g_dust_ramp_primary[i].g = pal[g_current_level_id - 1].g;
        g_dust_ramp_primary[i].b = pal[g_current_level_id - 1].b;
        g_dust_ramp_primary[i].a = (u8)(0xFF - i * 16);

        g_dust_ramp_secondary[i].r = pal[g_current_level_id - 1 + 32].r;
        g_dust_ramp_secondary[i].g = pal[g_current_level_id - 1 + 32].g;
        g_dust_ramp_secondary[i].b = pal[g_current_level_id - 1 + 32].b;
        g_dust_ramp_secondary[i].a = (u8)(0xFF - i * 16);

        idx = g_current_level_id;
        start_r = (f32)pal[idx + 63].r;
        start_g = (f32)pal[idx + 63].g;
        start_b = (f32)pal[idx + 63].b;
        start_a = (f32)pal[idx + 95].r;

        lerp_r = start_r + ((f32)pal[idx + 127].r - start_r) * 0.0625f * (f32)i;
        lerp_g = start_g + ((f32)pal[idx + 127].g - start_g) * 0.0625f * (f32)i;
        lerp_b = start_b + ((f32)pal[idx + 127].b - start_b) * 0.0625f * (f32)i;
        lerp_a = start_a + ((f32)pal[idx + 159].r - start_a) * 0.0625f * (f32)i;

        g_dust_ramp_blend[i].r = (u8)(u32)clamp_u8(lerp_r);
        g_dust_ramp_blend[i].g = (u8)(u32)clamp_u8(lerp_g);
        g_dust_ramp_blend[i].b = (u8)(u32)clamp_u8(lerp_b);
        g_dust_ramp_blend[i].a = (u8)(u32)clamp_u8(lerp_a);
    }

    heap_free(pal);
    billboard_explo_init();
}

void explosion_spawn_tiny(s32 pos_ptr) {

    ExplTinyArgs init_data;

    init_data.pos = pos_ptr;
    init_data.delay = 0;
    init_data.is_bright = 0;
    init_data.scale0 = 0.05f;
    actor_create(&explosion_sprite_actor_handler, &init_data, 1, 0xA);
}

void ion_spark_spawn(s32 pos_ptr, f32 scale, s32 rgb_ptr) {

    IonSparkSpawnArgs init_data;

    init_data.pos = pos_ptr;
    init_data.rgb_ptr = rgb_ptr;
    init_data.is_flash = 0;
    init_data.scale0 = scale;
    init_data.scale1 = 2.0f * scale;
    actor_create(&ion_spark_actor_handler, &init_data, 1, 0xA);
}

s32 ion_flash_spawn(s32 pos_ptr, f32 start_scale, f32 end_scale, s32 rgb_ptr) {

    IonFlashSpawnArgs init_data;

    init_data.pos = pos_ptr;
    init_data.scale0 = start_scale;
    init_data.scale1 = end_scale;
    init_data.rgb_ptr = rgb_ptr;
    init_data.is_flash = 1;
    return actor_create(&ion_spark_actor_handler, &init_data, 1, 0xA);
}

void smoke_puff_spawn(s32 pos_ptr, f32 scale, s32 rgba_ptr, f32 delay) {

    struct {
        s32 pos;
        f32 scale;
        s32 rgba;
        f32 delay;
    } init_data;
    init_data.pos = pos_ptr;
    init_data.scale = scale;
    init_data.rgba = rgba_ptr;
    init_data.delay = delay;
    actor_create(&smoke_puff_actor_handler, &init_data, 1, 0xA);
}
