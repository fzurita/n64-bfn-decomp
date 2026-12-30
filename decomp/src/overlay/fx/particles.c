/* Merged Pure-C TU: overlay/game/particles (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"
#include "bfn_engine_structs.h"

#define PARTICLE_POOL_COUNT           0x80
#define PARTICLE_POOL_LAST            (PARTICLE_POOL_COUNT - 1)
#define PARTICLE_POOL_BYTES           0x3400
#define PARTICLE_RENDER_FLAG_CUSTOM   0x40000000
#define PARTICLE_RAND_U16_MASK        0xFFFF
#define PARTICLE_ANIM_FP_ONE          0x0100
#define PARTICLE_ANIM_INT_MASK        0xFF00

typedef enum ParticleFlagBits {
    PARTICLE_FLAG_BILLBOARD_LIT   = 0x01,
    PARTICLE_FLAG_ALIGN_ATTACH    = 0x02,
    PARTICLE_FLAG_RAND_ORIENT     = 0x08,
    PARTICLE_FLAG_ANIM_CLAMP      = 0x10,
    PARTICLE_FLAG_ANIM_FIXED_FPS  = 0x30,
    PARTICLE_FLAG_ACTOR_BASED     = 0x40,
    PARTICLE_FLAG_ACTOR_PRIO_HI   = 0x80
} ParticleFlagBits;

typedef enum ParticleDrawFlagBits {
    PARTICLE_DRAW_FLAG_LIT        = 0x0100,
    PARTICLE_DRAW_FLAG_COLOR_ANIM = 0x0200,
    PARTICLE_DRAW_RAND_ORIENT_MASK = 0x1C00
} ParticleDrawFlagBits;

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} ParticlePose;
typedef struct {
    Vec3f pos;
    Vec3f force;
    f32 radiusSq;
    f32 attract;
    u8 type;
} ForceField;
typedef struct {
    /* 0x00 */ f32 cull_radius;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f init_vel;
    /* 0x1C */ f32 vel_var;
    /* 0x20 */ Vec3f emit_fwd;
    /* 0x2C */ Vec3f emit_right;
    /* 0x38 */ f32 spawn_radius;
    /* 0x3C */ s16 spread_yaw;
    /* 0x3E */ s16 spread_pitch;
    /* 0x40 */ f32 emit_rate;
    /* 0x44 */ f32 emit_rate_var;
    /* 0x48 */ f32 emit_rate_decay;
    /* 0x4C */ f32 life_base;
    /* 0x50 */ f32 life_var;
    /* 0x54 */ f32 drag;
    /* 0x58 */ f32 vel_damp;
    /* 0x5C */ f32 bounce;
    /* 0x60 */ F5_PTR_CELL(void) actor_handler;
    /* 0x64 */ F5_PTR_CELL(u16) tex_table;
    /* 0x68 */ F5_PTR_CELL(F5ColorRGBA) color_table;
    /* 0x6C */ u8 tex_count;
    /* 0x6D */ u8 color_count;
    /* 0x6E */ u16 anim_fps;
    /* 0x70 */ f32 start_scale;
    /* 0x74 */ f32 end_scale;
    /* 0x78 */ u16 max_particles;
    /* 0x7C */ s32 render_flags_cfg;
    /* 0x80 */ u16 flags;
} ParticleEmitterCfg;
typedef struct {
    ParticleEmitterCfg cfg;
    u8 pad84[0xC0 - 0x84];
} ParticleEmitterCfgPad;
typedef struct {
    /* 0x000 */ ParticleEmitterCfg cfg;
    /* 0x084 */ F5_PTR_CELL(void) list_next;
    /* 0x088 */ s32 node_pad88;
    /* 0x08C */ s32 node_flags;
    /* 0x090 */ F5_PTR_CELL(void) xform_ptr;
    /* 0x094 */ F5_PTR_CELL(void) render_node;
    /* 0x098 */ u8 mtx[0x30];
    /* 0x0C8 */ s32 pending_next;
    /* 0x0CC */ s32 pending_prev;
    /* 0x0D0 */ s32 render_flags;
    /* 0x0D4 */ s32 draw_group;
    /* 0x0D8 */ s32 sort_key;
    /* 0x0DC */ s32 sort_padDC;
    /* 0x0E0 */ s32 draw_order;
    /* 0x0E4 */ s32 pad_E4;
    /* 0x0E8 */ F5_PTR_CELL(void) render_head;
    /* 0x0EC */ u8 padEC[0x20];
    /* 0x10C */ f32 emit_accum;
    /* 0x110 */ f32 dt_accum;
    /* 0x114 */ u16 part_head;
    /* 0x118 */ F5_PTR_CELL(ForceField) force_fields[3];
    /* 0x124 */ s32 attach_actor_id;
    /* 0x128 */ Vec3f attach_offset;
    /* 0x134 */ Vec3f inherit_vel;
    /* 0x140 */ f32 inherit_vel_scale;
    /* 0x144 */ u8 finished;
} ParticleEmitterState;
typedef struct {
    /* 0x00 */ u16 prev;
    /* 0x02 */ u16 next;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f vel;
    /* 0x1C */ f32 life;
    /* 0x20 */ u16 flags;
    /* 0x24 */ union {
        s32 task;
        struct {
            u16 frame_max;
            u16 frame_cur;
        } s;
    } u24;
    /* 0x28 */ union {
        f32 life;
        struct {
            u16 frame_rate;
            u16 color_max;
        } s;
    } u28;
    /* 0x2C */ u16 color_cur;
    /* 0x2E */ u16 color_rate;
    /* 0x30 */ f32 scale_rate;
    /* 0x34 */ f32 scale_x;
    /* 0x38 */ f32 scale_y;
    /* 0x3C */ F5ColorRGBA color;
    /* 0x40 */ union {
        u16 u;
        s16 s;
    } tex_idx;
    /* 0x42 */ u16 draw_flags;
    /* 0x44 */ s16 sx;
    /* 0x46 */ s16 sy;
    /* 0x48 */ s16 sz;
    /* 0x4A */ u8 pad4A[0x12];
    /* 0x5C */ F5_PTR_CELL(void) render_next;
    /* 0x60 */ F5_PTR_CELL(u16) tex_table;
    /* 0x64 */ F5_PTR_CELL(F5ColorRGBA) color_table;
} Particle;
typedef struct {
    F5_PTR_CELL(ParticleEmitterState) emitter;
    F5_PTR_CELL(Particle) part;
    union {
        f32 f;
        s32 i;
    } dt;
    F5_PTR_CELL(void) render_ctx;
    u8 pad10[0x40 - 0x10];
} ParticleTaskMsg;

extern s32 k_str_genrc_part;
extern s32 k_str_genrc_part_pal;
extern u16 g_particle_free_head;
extern s32 g_entity_list_targetable;
extern u8 g_is_indoor_sector_level;
extern s32 g_actor_free_top;
extern s32 g_player_actor_id;
extern ForceField g_particle_test_force_field;

extern u8 *asset_load_file(void *, s32);
extern s32 tex_load_pack(void *, s32, s32, s32, s32);
extern void node_pending_pair_clear(void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void c_memcpy(void *, void *, s32);
extern void mtx34_transform_point(void *, Vec3f *, Vec3f *);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern void actor_list_add(s32, BfnActorEntry *);
extern void actor_destroy();
extern void pose_to_mtx34_scaled(void *, ParticlePose *, f32);
extern s32 fx_rand_int(void);
extern void quat_rotate_vector(void *, Vec3f *, Vec3f *);
extern void drive_trig_pair_step(void *, Vec3f *, f32);
extern void quat_multiply(void *, void *, void *);
extern void quat_from_unit_axis_angle(void *, Vec3f *, f32);
extern void quat_from_cardinal_axis_angle(void *, s32, f32);
extern u32 actor_get_entry(s32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void heap_free(void *);
u16 particle_spawn(ParticleEmitterCfg *emitter_cfg, Vec3f *inherit_vel, u16 *list_head, Vec3f *spawn_pos);
void particle_list_update(ParticleEmitterState *emitter, f32 dt, Vec3f *pos_delta, F5_PTR_CELL(void) *render_head, void *render_ctx);

extern void *heap_alloc(u32, u16);
extern F5Ptr32 g_particle_tex_table;
extern F5_PTR_CELL(void) g_particle_palettes;
extern F5_PTR_CELL(void) g_particle_pool;
extern u32 actor_get_pose();
extern s32 actor_send_msg(u32, s32, s32);

void particles_init(void) {

    s32 i;
    Particle *p;

    p = heap_alloc(PARTICLE_POOL_BYTES, 0);
    F5_PTR_SET(g_particle_pool, void, (void *)(p));
    for (i = 0; i < PARTICLE_POOL_COUNT; i++) {
        p[i].prev = (i != 0) ? (i - 1) : INVALID_IDX_U16;
        p[i].next = (i != PARTICLE_POOL_LAST) ? (i + 1) : INVALID_IDX_U16;
    }
    g_particle_free_head = 0;
    g_particle_tex_table = tex_load_pack(&k_str_genrc_part, 0, 0, 0, 0);
    F5_PTR_SET(g_particle_palettes, void, (void *)(asset_load_file(&k_str_genrc_part_pal, 0)));
    for (i = 0; i < PARTICLE_POOL_COUNT; i++) {
        F5_PTR_GET(g_particle_palettes, F5ColorRGBA)[i].a = F5_PTR_GET(g_particle_palettes, F5ColorRGBA)[i + PARTICLE_POOL_COUNT].r;
    }
}

s32 actor_particle_emitter_handler(BfnActorEntry *actor_obj, u16 msg_id, void *event_data) {

    F5Vec3fPadded delta_pos;
    F5Vec3fPadded spawn_offset;
    F5Mtx3x3Padded attach_mtx;

    ParticleEmitterState *state = F5_PTR_GET(actor_obj->state, ParticleEmitterState);

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        state = F5_PTR_SET(actor_obj->state, void, heap_alloc(0x148, 0));
        c_memcpy(state, event_data, 0x84);
        state->part_head = INVALID_IDX_U16;
        state->emit_accum = 0.0f;
        state->attach_actor_id = INVALID_IDX_U16;
        F5_PTR_SET(state->xform_ptr, void, &state->render_node);
        F5_PTR_SET(state->render_node, void, &state->pending_next);
        state->dt_accum = 0.0f;
        F5_PTR_SET(state->force_fields[0], ForceField, NULL);
        state->finished = 0;
        state->node_flags = 0;
        state->node_pad88 = 0;
        F5_PTR_SET(state->list_next, void, NULL);
        state->pending_prev = 0;
        state->pending_next = 0;
        state->sort_key = 0;
        state->draw_order = 0;
        state->draw_group = 0;
        F5_PTR_SET(state->render_head, void, NULL);
        state->attach_offset.x = state->attach_offset.y = state->attach_offset.z = state->emit_accum;
        state->inherit_vel.x = state->inherit_vel.y = state->inherit_vel.z = state->emit_accum;
        state->render_flags = state->cfg.render_flags_cfg | PARTICLE_RENDER_FLAG_CUSTOM;
        node_pending_pair_clear(&state->pending_next);
        actor_list_add(g_entity_list_targetable, actor_obj);
        break;
    case ACTOR_MSG_FREE:
        if (state->part_head != INVALID_IDX_U16) {
            delta_pos.x = delta_pos.y = delta_pos.z = 0.0f;
            particle_list_update(state, 10000.0f, (Vec3f *)&delta_pos, NULL, NULL);
        }
        break;
    case ACTOR_MSG_UPDATE:
        if (state->finished != 0) {
            state->emit_accum = 0.0f;
            if (state->part_head == INVALID_IDX_U16) {
                actor_destroy(actor_obj->id);
            }
        } else {
            state->emit_accum += *(f32 *) event_data * (state->cfg.emit_rate + (state->cfg.emit_rate_var * (f32) (s16) (fx_rand_int() % 100)) / 100.0f);
        }
        state->dt_accum += *(f32 *) event_data;
        break;
    case ACTOR_MSG_DRAW: {
        f32 spawn_idx;
        delta_pos.x = delta_pos.y = delta_pos.z = 0.0f;
        if (state->attach_actor_id != INVALID_IDX_U16 && state->dt_accum > 0.0f) {
            ParticlePose *tgt = actor_get_pose(state->attach_actor_id);
            if (tgt != NULL) {
                pose_to_mtx34_scaled(&attach_mtx, tgt, 1.0f);
                mtx34_transform_point(&attach_mtx, &state->attach_offset, (Vec3f *)&delta_pos);
                delta_pos.x -= state->cfg.pos.x;
                state->cfg.pos.x += delta_pos.x;
                delta_pos.y -= state->cfg.pos.y;
                state->cfg.pos.y += delta_pos.y;
                delta_pos.z -= state->cfg.pos.z;
                state->cfg.pos.z += delta_pos.z;
                state->inherit_vel.x = (delta_pos.x / state->dt_accum) * state->inherit_vel_scale;
                state->inherit_vel.y = (delta_pos.y / state->dt_accum) * state->inherit_vel_scale;
                state->inherit_vel.z = (delta_pos.z / state->dt_accum) * state->inherit_vel_scale;
                if ((state->cfg.flags & PARTICLE_FLAG_ALIGN_ATTACH) && state->emit_accum > 1.0f) {
                    state->cfg.emit_fwd = tgt->fwd;
                    vec3_cross(&state->cfg.emit_right, &tgt->fwd, &tgt->up);
                }
            } else {
                state->finished = 1;
            }
        }
        delta_pos.x = -delta_pos.x;
        delta_pos.y = -delta_pos.y;
        delta_pos.z = -delta_pos.z;
        if (state->emit_accum >= 1.0f) {
            for (spawn_idx = 1.0f; spawn_idx <= state->emit_accum; spawn_idx += 1.0f) {
                f32 interp = spawn_idx / state->emit_accum + -1.0f;
                spawn_offset.x = delta_pos.x * interp;
                spawn_offset.y = delta_pos.y * interp;
                spawn_offset.z = delta_pos.z * interp;
                particle_spawn(&state->cfg, &state->inherit_vel, &state->part_head, (Vec3f *)&spawn_offset);
                if (state->cfg.max_particles != 0) {
                    state->cfg.max_particles--;
                    if (state->cfg.max_particles == 0) {
                        state->finished = 1;
                        break;
                    }
                }
            }
            state->emit_accum -= spawn_idx - 1.0f;
        }
        state->cfg.emit_rate -= state->cfg.emit_rate_decay * state->dt_accum;
        if (state->cfg.emit_rate < 0.0f) {
            state->finished = 1;
        }
        F5_PTR_SET(state->render_head, void, NULL);
        particle_list_update(state, state->dt_accum, (Vec3f *)&delta_pos, &state->render_head, event_data);
        state->dt_accum = 0.0f;
        if (F5_PTR_GET(state->render_head, void) != NULL) {
            cast_walk_rec_init_triple(state->mtx, state->cfg.pos.x, state->cfg.pos.y, state->cfg.pos.z);
            if (hob_sphere_frustum_cull(event_data, &state->cfg.pos, state->cfg.cull_radius) != 0) {
                BfnRenderDrawCtx *render_ctx = (BfnRenderDrawCtx *) event_data;
                void *prev = F5_PTR_GET(render_ctx->render_list, void);
                F5_PTR_SET(render_ctx->render_list, void, &state->list_next);
                F5_PTR_SET(state->list_next, void, prev);
            }
        }
        break;
    }
    case ACTOR_MSG_ALERT:
        F5_PTR_STORE(event_data, ParticleEmitterState, state);
        break;
    }
    return 1;
}

u16 particle_spawn(ParticleEmitterCfg *emitter_cfg, Vec3f *inherit_vel, u16 *list_head, Vec3f *spawn_pos) {
    extern s32 actor_create(void *, void *, s32, s32);

    F5Vec3fPadded axis_vec;
    F5Vec4fPadded yaw_quat;
    F5Vec4fPadded pitch_quat;
    F5Vec4fPadded spread_quat;
    ParticleTaskMsg init_data;
    u16 idx;
    Particle *part;

    idx = g_particle_free_head;
    if (idx == INVALID_IDX_U16) {
        return INVALID_IDX_U16;
    }
    if ((emitter_cfg->flags & PARTICLE_FLAG_ACTOR_BASED) && g_actor_free_top < 4) {
        return INVALID_IDX_U16;
    }

    part = &((Particle *)F5_PTR_GET(g_particle_pool, void))[idx];
    g_particle_free_head = part->next;
    if (g_particle_free_head != INVALID_IDX_U16) {
        ((Particle *)F5_PTR_GET(g_particle_pool, void))[g_particle_free_head].prev = INVALID_IDX_U16;
    }
    if (list_head != NULL) {
        part->next = *list_head;
        if (part->next != INVALID_IDX_U16) {
            ((Particle *)F5_PTR_GET(g_particle_pool, void))[part->next].prev = idx;
        }
        part->prev = INVALID_IDX_U16;
        *list_head = idx;
    }

    part->flags = emitter_cfg->flags;
    if (emitter_cfg->spawn_radius != 0.0f) {
        f32 radius;
        vec3_cross((Vec3f *)&axis_vec, &emitter_cfg->emit_fwd, &emitter_cfg->emit_right);
        drive_trig_pair_step(&yaw_quat, (Vec3f *)&axis_vec, (f32)(s16)(fx_rand_int() % 360));
        quat_rotate_vector(&yaw_quat, &emitter_cfg->emit_fwd, (Vec3f *)&axis_vec);
        radius = (emitter_cfg->spawn_radius * (f32)(s16)(fx_rand_int() % 100)) / 100.0f;
        part->pos.x = radius * axis_vec.x + spawn_pos->x;
        part->pos.y = radius * axis_vec.y + spawn_pos->y;
        part->pos.z = radius * axis_vec.z + spawn_pos->z;
    } else {
        part->pos = *spawn_pos;
    }

    if (emitter_cfg->spread_yaw != 0) {
        s32 angle = (s16)((fx_rand_int() & PARTICLE_RAND_U16_MASK) % emitter_cfg->spread_yaw) - (emitter_cfg->spread_yaw / 2);
        quat_from_unit_axis_angle(&yaw_quat, &emitter_cfg->emit_fwd, (f32) angle);
    } else {
        quat_from_cardinal_axis_angle(&yaw_quat, 0, 0);
    }

    if (emitter_cfg->spread_pitch != 0) {
        s32 angle = (s16)((fx_rand_int() & PARTICLE_RAND_U16_MASK) % emitter_cfg->spread_pitch) - (emitter_cfg->spread_pitch / 2);
        quat_from_unit_axis_angle(&pitch_quat, &emitter_cfg->emit_right, (f32) angle);
    } else {
        quat_from_cardinal_axis_angle(&pitch_quat, 0, 0);
    }

    quat_multiply(&yaw_quat, &pitch_quat, &spread_quat);
    if (emitter_cfg->vel_var != 0.0f) {
        f32 speed_scale = ((emitter_cfg->vel_var * (f32)(s16)(fx_rand_int() % 100)) / 100.0f) + 1.0f - (emitter_cfg->vel_var * 0.5f);
        quat_rotate_vector(&spread_quat, &emitter_cfg->init_vel, (Vec3f *)&axis_vec);
        part->vel.x = axis_vec.x * speed_scale;
        part->vel.y = axis_vec.y * speed_scale;
        part->vel.z = axis_vec.z * speed_scale;
    } else {
        quat_rotate_vector(&spread_quat, &emitter_cfg->init_vel, &part->vel);
    }

    if (inherit_vel != NULL) {
        part->vel.x += inherit_vel->x;
    }
    part->vel.y += inherit_vel->y;
    part->vel.z += inherit_vel->z;

    part->life = emitter_cfg->life_base + (emitter_cfg->life_var * (f32)(s16)(fx_rand_int() % 100)) / 100.0f;
    if (emitter_cfg->flags & PARTICLE_FLAG_ACTOR_BASED) {
        part->u28.life = part->life;
        F5_PTR_SET(init_data.emitter, ParticleEmitterState, (ParticleEmitterState *)emitter_cfg);
        F5_PTR_SET(init_data.part, Particle, part);
        init_data.dt.i = 0;
        F5_PTR_SET(init_data.render_ctx, void, NULL);
        part->u24.task = actor_create(F5_PTR_GET(emitter_cfg->actor_handler, void), &init_data, (emitter_cfg->flags & PARTICLE_FLAG_ACTOR_PRIO_HI) ? 2 : 1, 0xF);
    } else {
        part->draw_flags = 0;
        if (emitter_cfg->flags & PARTICLE_FLAG_RAND_ORIENT) {
            part->draw_flags |= fx_rand_int() & PARTICLE_DRAW_RAND_ORIENT_MASK;
        }
        F5_PTR_SET(part->tex_table, u16, F5_PTR_GET(emitter_cfg->tex_table, u16));
        if (emitter_cfg->tex_count >= 2) {
            part->u24.s.frame_max = emitter_cfg->tex_count << 8;
            part->u28.s.frame_rate = (emitter_cfg->flags & PARTICLE_FLAG_ANIM_FIXED_FPS) ? (u16)(u32)(f32) emitter_cfg->anim_fps : (u16)(u32)((f32) part->u24.s.frame_max / part->life);
        } else {
            part->u24.s.frame_max = PARTICLE_ANIM_FP_ONE;
            part->u28.s.frame_rate = 0;
        }
        part->u24.s.frame_cur = 0;
        part->tex_idx.u = *F5_PTR_GET(part->tex_table, u16);
        F5_PTR_SET(part->color_table, F5ColorRGBA, F5_PTR_GET(emitter_cfg->color_table, F5ColorRGBA));
        if (emitter_cfg->color_count != 0) {
            part->u28.s.color_max = emitter_cfg->color_count << 8;
            part->color_rate = (u16)(u32)((f32)(u16) part->u28.s.color_max / part->life);
            part->draw_flags |= PARTICLE_DRAW_FLAG_COLOR_ANIM;
            part->color = *F5_PTR_GET(part->color_table, F5ColorRGBA);
            part->color_cur = 0;
        } else {
            part->u28.s.color_max = PARTICLE_ANIM_FP_ONE;
            part->color_rate = 0;
            part->color_cur = 0;
        }
        part->scale_x = part->scale_y = emitter_cfg->start_scale;
        if (emitter_cfg->end_scale != 0.0f && emitter_cfg->end_scale != emitter_cfg->start_scale) {
            part->scale_rate = (emitter_cfg->end_scale - emitter_cfg->start_scale) / part->life;
        } else {
            *(s32 *)&part->scale_rate = 0;
        }
        if (g_is_indoor_sector_level != 0) {
            part->scale_x *= 4.0f;
            part->scale_y *= 4.0f;
            part->scale_rate *= 4.0f;
        }
        if (emitter_cfg->flags & PARTICLE_FLAG_BILLBOARD_LIT) {
            part->draw_flags |= PARTICLE_DRAW_FLAG_LIT;
        }
    }
    return idx;
}

void particle_list_update(ParticleEmitterState *emitter, f32 dt, Vec3f *pos_delta, F5_PTR_CELL(void) *render_head, void *render_ctx) {

    F5Vec3fPadded base_accel;
    ParticleTaskMsg task_arg;
    F5_PTR_CELL(ForceField) *fields;
    u16 next;
    u16 idx;
    f32 accel_z;
    f32 accel_x;
    f32 accel_y;
    f32 drag;

    accel_z = 0.0f;
    fields = emitter->force_fields;
    next = 0;
    idx = 0;
    accel_y = 0.0f;
    accel_x = 0.0f;
    drag = emitter->cfg.drag;

    while (F5_PTR_GET(fields[idx], ForceField) != NULL) {
        ForceField *field = F5_PTR_GET(fields[idx], ForceField);
        if (field->type == 0) {
            accel_x += field->force.x;
            accel_y += field->force.y;
            accel_z += field->force.z;
        } else {
            next++;
        }
        idx++;
    }

    base_accel.x = accel_x * dt;
    base_accel.y = accel_y * dt;
    base_accel.z = accel_z * dt;
    if (next == 0) {
        fields = NULL;
    }

    idx = emitter->part_head;
    while (idx != INVALID_IDX_U16) {
        Particle *part = &((Particle *)F5_PTR_GET(g_particle_pool, void))[idx];

        next = part->next;
        part->life -= dt;
        if ((part->life < 0.0f) || ((part->flags & PARTICLE_FLAG_ACTOR_BASED) && (actor_get_entry(part->u24.task) == 0))) {
            if ((part->flags & PARTICLE_FLAG_ACTOR_BASED) && (actor_get_entry(part->u24.task) != 0)) {
                actor_destroy(part->u24.task);
            }
            if (part->prev != INVALID_IDX_U16) {
                ((Particle *)F5_PTR_GET(g_particle_pool, void))[part->prev].next = next;
                if (next != INVALID_IDX_U16) {
                    ((Particle *)F5_PTR_GET(g_particle_pool, void))[next].prev = part->prev;
                }
            } else {
                emitter->part_head = next;
                if (next != INVALID_IDX_U16) {
                    ((Particle *)F5_PTR_GET(g_particle_pool, void))[next].prev = INVALID_IDX_U16;
                }
            }
            part->next = g_particle_free_head;
            if (g_particle_free_head != INVALID_IDX_U16) {
                ((Particle *)F5_PTR_GET(g_particle_pool, void))[g_particle_free_head].prev = idx;
            }
            part->prev = INVALID_IDX_U16;
            g_particle_free_head = idx;
        } else {
            u16 j;

            accel_x = base_accel.x;
            accel_z = base_accel.z;
            accel_y = base_accel.y;

            if (fields != NULL) {
                j = 0;
                while (F5_PTR_GET(fields[j], ForceField) != NULL) {
                    ForceField *field = F5_PTR_GET(fields[j], ForceField);
                    if (field->type != 0) {
                        f32 delta;
                        f32 dx2;
                        f32 dy2;
                        f32 dz2;
                        f32 dist_sq;
                        delta = (part->pos.x + emitter->cfg.pos.x) - field->pos.x;
                        dx2 = delta * delta;
                        delta = (part->pos.y + emitter->cfg.pos.y) - field->pos.y;
                        dy2 = delta * delta;
                        delta = (part->pos.z + emitter->cfg.pos.z) - field->pos.z;
                        dz2 = delta * delta;
                        dist_sq = (dx2 + dy2) + dz2;
                        if (dist_sq < field->radiusSq) {
                            f32 dist = sqrtf(dist_sq);
                            dist_sq = (1.0f - (dist_sq / field->radiusSq)) * dt;
                            delta = (field->attract * dist_sq) / dist;
                            if (delta != 0.0f) {
                                accel_x += ((field->pos.x - part->pos.x) - emitter->cfg.pos.x) * delta;
                                accel_y += ((field->pos.y - part->pos.y) - emitter->cfg.pos.y) * delta;
                                accel_z += ((field->pos.z - part->pos.z) - emitter->cfg.pos.z) * delta;
                            }
                            accel_x += field->force.x * dist_sq;
                            accel_y += field->force.y * dist_sq;
                            accel_z += field->force.z * dist_sq;
                        }
                    }
                    j++;
                }
            }

            part->vel.x += accel_x;
            part->vel.y += accel_y;
            part->vel.z += accel_z;
            accel_x = part->vel.x * dt;
            accel_y = part->vel.y * dt;
            accel_z = part->vel.z * dt;
            if (drag != 0.0f) {
                accel_x -= accel_x * drag;
                accel_y -= accel_y * drag;
                accel_z -= accel_z * drag;
            }
            part->pos.x += accel_x + pos_delta->x;
            part->pos.y += accel_y + pos_delta->y;
            part->pos.z += accel_z + pos_delta->z;

            if (part->flags & PARTICLE_FLAG_ACTOR_BASED) {
                if (actor_get_entry(part->u24.task) != 0) {
                    F5_PTR_SET(task_arg.emitter, ParticleEmitterState, emitter);
                    F5_PTR_SET(task_arg.part, Particle, part);
                    task_arg.dt.f = dt;
                    F5_PTR_SET(task_arg.render_ctx, void, render_ctx);
                    actor_send_msg(part->u24.task, ACTOR_MSG_DRAW, &task_arg);
                }
            } else {
                part->sx = (s16)(s32)(part->pos.x * 256.0f);
                part->sy = (s16)(s32)(part->pos.y * 256.0f);
                part->sz = (s16)(s32)(part->pos.z * 256.0f);

                j = part->u24.s.frame_cur & PARTICLE_ANIM_INT_MASK;
                part->u24.s.frame_cur += (u16)(u32)((f32)part->u28.s.frame_rate * dt);
                if ((part->u24.s.frame_cur & PARTICLE_ANIM_INT_MASK) != j) {
                    if (part->u24.s.frame_cur >= part->u24.s.frame_max) {
                        if (part->flags & PARTICLE_FLAG_ANIM_CLAMP) {
                            part->u24.s.frame_cur = part->u24.s.frame_max - PARTICLE_ANIM_FP_ONE;
                            part->u28.s.frame_rate = 0;
                        } else {
                            part->u24.s.frame_cur -= part->u24.s.frame_max;
                        }
                    }
                    part->tex_idx.u = F5_PTR_GET(part->tex_table, u16)[part->u24.s.frame_cur >> 8];
                }

                j = part->color_cur & PARTICLE_ANIM_INT_MASK;
                part->color_cur += (u16)(u32)((f32)part->color_rate * dt);
                if ((part->color_cur & PARTICLE_ANIM_INT_MASK) != j) {
                    if (part->color_cur >= (part->u28.s.color_max - PARTICLE_ANIM_FP_ONE)) {
                        part->color_cur = part->u28.s.color_max - PARTICLE_ANIM_FP_ONE;
                    }
                    part->color = F5_PTR_GET(part->color_table, F5ColorRGBA)[part->color_cur >> 8];
                }

                part->scale_x += (part->scale_rate * FX_INV_256) * dt;
                if (part->scale_x < 0.0001f) {
                    part->scale_x = 0.0001f;
                }
                part->scale_y = part->scale_x;
                if (render_head != NULL) {
                    F5_PTR_SET(part->render_next, void, F5_PTR_GET(*render_head, void));
                    F5_PTR_SET(*render_head, void, &part->scale_x);
                }
            }
        }

        idx = next;
    }
}

static inline void init_sp10(ParticleEmitterCfg *cfg, ParticlePose *pose) {

    u16 *tex_table;
    f32 zero;

    cfg->pos = pose->pos;
    cfg->emit_fwd = pose->fwd;
    vec3_cross(&cfg->emit_right, &pose->fwd, &pose->up);
    cfg->tex_count = 0;
    cfg->color_count = 0;
    tex_table = F5_PTR(u16, g_particle_tex_table);
    zero = 0.0f;
    cfg->vel_damp = 1.0f;
    cfg->emit_rate = 10.0f;
    cfg->life_base = 2.0f;
    cfg->init_vel.z = zero;
    cfg->init_vel.y = zero;
    cfg->init_vel.x = zero;
    cfg->vel_var = zero;
    cfg->spawn_radius = zero;
    cfg->spread_pitch = 0;
    cfg->spread_yaw = 0;
    cfg->emit_rate_var = zero;
    cfg->emit_rate_decay = zero;
    cfg->life_var = zero;
    cfg->drag = zero;
    F5_PTR_SET(cfg->color_table, F5ColorRGBA, NULL);
    cfg->end_scale = zero;
    cfg->max_particles = 0;
    cfg->flags = PARTICLE_FLAG_BILLBOARD_LIT;
    cfg->render_flags_cfg = 0;
    cfg->bounce = 0.7f;
    F5_PTR_SET(cfg->tex_table, u16, tex_table);
    cfg->start_scale = 0.05f;
    cfg->cull_radius = 5.0f;
}

void particle_emitter_spawn_test(void) {
    extern s32 actor_create(void *, void *, s32, s32);

    s32 target_id;
    ParticleEmitterCfgPad cfg_pad;
    s32 invalid_id;
    ParticleEmitterState *emitter;
    ParticlePose *src = actor_get_pose();

    if (src != NULL) {
        s32 id;
        s32 attach_id;
        init_sp10(&cfg_pad.cfg, src);
        F5_PTR_SET(cfg_pad.cfg.tex_table, u16, F5_PTR(u16, g_particle_tex_table));
        cfg_pad.cfg.tex_count = 6;
        F5_PTR_SET(cfg_pad.cfg.color_table, F5ColorRGBA, F5_PTR_GET(g_particle_palettes, F5ColorRGBA));
        cfg_pad.cfg.color_count = 0x10;
        cfg_pad.cfg.end_scale = 1.0f;
        cfg_pad.cfg.start_scale = 0.1f;
        cfg_pad.cfg.vel_damp = 1.0f;
        cfg_pad.cfg.init_vel.y = -1.0f;
        cfg_pad.cfg.spread_yaw = 360;
        cfg_pad.cfg.flags |= PARTICLE_FLAG_ALIGN_ATTACH;
        id = actor_create(&actor_particle_emitter_handler, &cfg_pad.cfg, 4, 0xF);
        g_particle_test_force_field.type = 1;
        g_particle_test_force_field.pos.y = 0.0f;
        g_particle_test_force_field.force.x = 0.0f;
        g_particle_test_force_field.force.y = 0.0f;
        invalid_id = INVALID_IDX_U16;
        g_particle_test_force_field.force.z = 0.0f;
        g_particle_test_force_field.attract = 1.0f;
        emitter = NULL;
        g_particle_test_force_field.pos.x = 113.0f;
        g_particle_test_force_field.pos.z = 115.0f;
        g_particle_test_force_field.radiusSq = 128.0f;
        target_id = g_player_actor_id;
        if (id != invalid_id) {
            attach_id = target_id;
            if (attach_id != INVALID_IDX_U16) {
                actor_send_msg(id, ACTOR_MSG_ALERT, &emitter);
                if (emitter != NULL) {
                    emitter->attach_actor_id = attach_id;
                    emitter->inherit_vel_scale = 0.0f;
                }
            }
        }
    }
}

void particles_shutdown(void) {

    heap_free(((void *)F5_PTR_GET(g_particle_pool, void)));
    heap_free(F5_PTR(void, g_particle_tex_table));
    heap_free(((void *)F5_PTR_GET(g_particle_palettes, void)));
}

s32 particle_emitter_create(s32 init_data) {
    extern s32 actor_create();

    return actor_create(&actor_particle_emitter_handler, init_data, 4, 0xF);
}

void particle_emitter_destroy(void) {
    actor_destroy();
}

void particle_emitter_add_force_field(s32 actor_id, void *force_field) {

    ParticleEmitterState *emitter = NULL;
    s32 i;

    if (actor_id != INVALID_IDX_U16) {
        actor_send_msg(actor_id, ACTOR_MSG_ALERT, &emitter);
        if (emitter != NULL) {
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(emitter->force_fields[i], ForceField) == NULL) {
                    F5_PTR_SET(emitter->force_fields[i], ForceField, (ForceField *)force_field);
                    F5_PTR_SET(emitter->force_fields[i + 1], ForceField, NULL);
                    break;
                }
            }
        }
    }
}

void particle_emitter_attach_actor(s32 actor_id, s32 target_actor_id, Vec3f *offset, f32 inherit_vel_scale) {

    ParticleEmitterState *emitter = NULL;

    if ((actor_id != INVALID_IDX_U16) && (target_actor_id != INVALID_IDX_U16)) {
        actor_send_msg(actor_id, ACTOR_MSG_ALERT, &emitter);
        if (emitter != NULL) {
            emitter->attach_actor_id = target_actor_id;
            if (offset != NULL) {
                emitter->attach_offset = *offset;
            }
            emitter->inherit_vel_scale = inherit_vel_scale;
        }
    }
}

void particle_emitter_set_pos(s32 actor_id, Vec3f *pos) {

    ParticleEmitterState *emitter = NULL;

    if (actor_id != INVALID_IDX_U16) {
        actor_send_msg(actor_id, ACTOR_MSG_ALERT, &emitter);
        if (emitter != NULL) {
            emitter->cfg.pos = *pos;
        }
    }
}

void *particle_emitter_get_state(s32 actor_id) {

    void *emitter = NULL;

    if (actor_id != INVALID_IDX_U16) {
        actor_send_msg(actor_id, ACTOR_MSG_ALERT, &emitter);
        if (emitter != NULL) {
            return emitter;
        }
    }
    return NULL;
}

void particle_emitter_cfg_init(ParticleEmitterCfg *cfg, ParticlePose *pose) {

    u16 *tex_table;
    f32 zero;

    if (pose != NULL) {
        cfg->pos = pose->pos;
        cfg->emit_fwd = pose->fwd;
        vec3_cross(&cfg->emit_right, &pose->fwd, &pose->up);
    } else {
        cfg->emit_fwd.x = 0.0f;
        cfg->emit_fwd.y = 0.0f;
        cfg->emit_right.y = 0.0f;
        cfg->emit_right.z = 0.0f;
        cfg->emit_fwd.z = 1.0f;
        cfg->emit_right.x = 1.0f;
    }
    tex_table = F5_PTR(u16, g_particle_tex_table);
    zero = 0.0f;
    cfg->spread_pitch = 0;
    cfg->spread_yaw = 0;
    F5_PTR_SET(cfg->color_table, F5ColorRGBA, NULL);
    cfg->tex_count = 0;
    cfg->color_count = 0;
    cfg->max_particles = 0;
    cfg->flags = PARTICLE_FLAG_BILLBOARD_LIT;
    cfg->render_flags_cfg = 0;
    cfg->init_vel.z = zero;
    cfg->init_vel.y = zero;
    cfg->init_vel.x = zero;
    cfg->vel_var = zero;
    cfg->spawn_radius = zero;
    cfg->emit_rate = 10.0f;
    cfg->emit_rate_var = zero;
    cfg->emit_rate_decay = zero;
    cfg->life_base = 2.0f;
    cfg->life_var = zero;
    cfg->drag = zero;
    cfg->vel_damp = 1.0f;
    cfg->bounce = 0.7f;
    F5_PTR_SET(cfg->tex_table, u16, tex_table);
    cfg->start_scale = 0.05f;
    cfg->end_scale = zero;
    cfg->cull_radius = 5.0f;
}
