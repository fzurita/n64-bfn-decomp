/* Merged Pure-C TU: overlay/game/particles (13 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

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
    u16 prev;
    u16 next;
    u8 pad4[0x68 - 4];
} ParticlePoolLink;
typedef struct {
    Vec3f v;
    u8 pad[0x40 - 0xC];
} Vec3f64;
typedef struct {
    u8 data[0x40];
} Mtx64;
typedef struct {
    u8 pad0[0xC];
    Vec3f fwd;
    Vec3f up;
} EmitterAttachPose;
typedef struct {
    f32 cull_radius;
    Vec3f pos;
    u8 pad10[0x10];
    Vec3f emit_fwd;
    Vec3f emit_right;
    u8 pad38[8];
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    u8 pad4C[0x2C];
    u16 max_particles;
    u8 pad7A[2];
    s32 render_flags_cfg;
    u16 flags;
    u8 pad82[2];
    F5_PTR_CELL(void) list_next;
    s32 node_pad88;
    s32 node_flags;
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(void) render_node;
    u8 mtx[0x30];
    s32 pending_next;
    s32 pending_prev;
    s32 render_flags;
    s32 draw_group;
    s32 sort_key;
    s32 sort_padDC;
    s32 draw_order;
    s32 pad_E4;
    s32 render_head;
    u8 padEC[0x20];
    f32 emit_accum;
    f32 dt_accum;
    u16 part_head;
    u8 pad116[2];
    s32 force_field0;
    u8 pad11C[8];
    s32 attach_actor_id;
    Vec3f attach_offset;
    Vec3f inherit_vel;
    f32 inherit_vel_scale;
    u8 finished;
    u8 pad145[3];
} ParticleEmitterState;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(ParticleEmitterState) state;
    u8 pad8[0xC];
    s32 id;
} ParticleEmitterActor;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(void) render_list;
} ParticleRenderCtx;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;
typedef struct {
    F5_PTR_CELL(void) emitter;
    F5_PTR_CELL(void) part;
    s32 pad8;
    s32 padC;
    u8 pad[0x40 - 0x10];
} ParticleActorSpawnArg;
typedef struct {
    u8 pad0[0x10];
    Vec3f init_vel;
    f32 vel_var;
    Vec3f emit_fwd;
    Vec3f emit_right;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    u8 pad40[0xC];
    f32 life_base;
    f32 life_var;
    u8 pad54[0xC];
    F5_PTR_CELL(void) actor_handler;
    F5_PTR_CELL(u16) tex_table;
    F5_PTR_CELL(Color4) color_table;
    u8 tex_count;
    u8 color_count;
    u16 anim_fps;
    f32 start_scale;
    f32 end_scale;
    u8 pad78[8];
    u16 flags;
} ParticleSpawnEmitter;
typedef struct {
    u16 prev;
    u16 next;
    Vec3f pos;
    Vec3f vel;
    f32 life;
    u16 flags;
    u8 pad22[2];
    union {
        s32 task;
        struct {
            u16 frame_max;
            s16 frame_cur;
        } s;
    } u24;
    union {
        f32 life;
        struct {
            u16 frame_rate;
            s16 color_max;
        } s;
    } u28;
    s16 color_cur;
    s16 color_rate;
    f32 scale_rate;
    f32 scale_x;
    f32 scale_y;
    Color4 color;
    union {
        u16 u;
        s16 s;
    } tex_idx;
    u16 draw_flags;
    u8 pad44[0x60 - 0x44];
    F5_PTR_CELL(u16) tex_table;
    F5_PTR_CELL(Color4) color_table;
} ParticleSpawnSlot;
typedef struct {
    Vec3f pos;
    Vec3f force;
    f32 radiusSq;
    f32 attract;
    u8 type;
    u8 pad21[3];
} ForceField;
typedef struct {
    u8 pad0[4];
    Vec3f pos;
    u8 pad10[0x44];
    f32 drag;
    u8 pad58[0xBC];
    u16 head;
    u8 pad116[2];
    F5_PTR_CELL(ForceField) fields[1];
} ParticleSys;
typedef struct {
    u16 prev;
    u16 next;
    Vec3f pos;
    Vec3f vel;
    f32 life;
    u16 flags;
    u8 pad22[2];
    union {
        s32 task;
        struct {
            u16 frameMax;
            u16 frameCur;
        } s;
    } u24;
    u16 frameRate;
    u16 colorMax;
    u16 colorCur;
    u16 colorRate;
    f32 scaleRate;
    f32 scaleX;
    f32 scaleY;
    Color4 color;
    u16 texIdx;
    u16 drawFlags;
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad4A[0x12];
    F5_PTR_CELL(void) renderNext;
    F5_PTR_CELL(u16) texTable;
    F5_PTR_CELL(Color4) colorTable;
} Particle;
typedef struct {
    F5_PTR_CELL(ParticleSys) sys;
    F5_PTR_CELL(Particle) part;
    f32 dt;
    F5_PTR_CELL(void) render_ctx;
    u8 pad[0x40 - 0x10];
} TaskUpdateArg;
typedef struct {
    f32 x, y, z;
} ParticleTestVec3;
typedef struct {
    ParticleTestVec3 pos;
    ParticleTestVec3 fwd;
    ParticleTestVec3 up;
} ParticleTestPose;
typedef struct {
    f32 cull_radius;
    ParticleTestVec3 pos;
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    f32 vel_var;
    ParticleTestVec3 emit_fwd;
    ParticleTestVec3 emit_right;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    f32 life_base;
    f32 life_var;
    f32 drag;
    f32 vel_damp;
    f32 bounce;
    s32 actor_handler;
    s32 tex_table;
    s32 color_table;
    u8 tex_count;
    u8 color_count;
    u8 pad6E[2];
    f32 start_scale;
    f32 end_scale;
    s16 max_particles;
    u8 pad7A[2];
    s32 render_flags_cfg;
    u16 flags;
    u8 pad82[0xC0 - 0x82];
} ParticleTestCfg;
typedef struct {
    f32 pos_x;
    s32 pos_y;
    f32 pos_z;
    s32 force_x;
    s32 force_y;
    s32 force_z;
    f32 radius_sq;
    f32 attract;
    s8 type;
} ParticleTestForceField;
typedef struct {
    u8 pad0[0x124];
    s32 attach_actor_id;
    u8 pad128[0x140 - 0x128];
    s32 inherit_vel_scale;
} ParticleTestEmitterRef;
typedef struct {
    u8 pad0[0x118];
    F5_PTR_CELL(void) force_fields[3];
} ParticleForceFieldList;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    u8 up[0x20];
} ParticleCfgInitPose;
typedef struct {
    f32 cull_radius;
    Vec3f pos;
    f32 init_vel_x;
    f32 init_vel_y;
    f32 init_vel_z;
    f32 vel_var;
    Vec3f emit_fwd;
    f32 emit_right_x;
    s32 emit_right_y;
    s32 emit_right_z;
    f32 spawn_radius;
    s16 spread_yaw;
    s16 spread_pitch;
    f32 emit_rate;
    f32 emit_rate_var;
    f32 emit_rate_decay;
    f32 life_base;
    f32 life_var;
    f32 drag;
    f32 vel_damp;
    f32 bounce;
    u8 pad60[4];
    s32 tex_table;
    s32 color_table;
    u8 tex_count;
    u8 color_count;
    u8 pad6E[2];
    f32 start_scale;
    f32 end_scale;
    s16 max_particles;
    s16 pad7A;
    s32 render_flags_cfg;
    s16 flags;
    s16 pad82;
} ParticleEmitterCfg;

extern s32 k_str_genrc_part;
extern s32 k_str_genrc_part_pal;
extern u16 g_particle_free_head;
extern s32 g_entity_list_targetable;
extern u8 g_is_indoor_sector_level;
extern s32 g_actor_free_top;
extern s32 g_player_actor_id;
extern ParticleTestForceField g_particle_test_force_field;

extern u8 *asset_load_file(void *, s32);
extern s32 tex_load_pack(void *, s32, s32, s32, s32);
extern void node_pending_pair_clear(void *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern void c_memcpy(void *, void *, s32);
extern void mtx34_transform_point(void *, Vec3f *, Vec3f *);
extern s32 hob_sphere_frustum_cull(void *, Vec3f *, f32);
extern void actor_list_add(s32, ParticleEmitterActor *);
extern void actor_destroy();
extern void pose_to_mtx34_scaled(void *, EmitterAttachPose *, f32);
extern s32 fx_rand_int(void);
extern void quat_rotate_vector(void *, Vec3f *, Vec3f *);
extern void drive_trig_pair_step(void *, Vec3f *, f32);
extern void quat_multiply(void *, void *, void *);
extern void quat_from_unit_axis_angle(void *, Vec3f *, f32);
extern void quat_from_cardinal_axis_angle(void *, s32, f32);
extern u32 actor_get_entry(s32);
extern void vec3_cross(ParticleTestVec3 *, ParticleTestVec3 *, ParticleTestVec3 *);
extern void heap_free(void *);
u16 particle_spawn(ParticleSpawnEmitter *emitter_cfg, Vec3f *inherit_vel, u16 *list_head, Vec3f *spawn_pos);
void particle_list_update(ParticleSys *emitter, f32 dt, Vec3f *pos_delta, F5_PTR_CELL(void) *render_head, void *render_ctx);

extern void *heap_alloc(u32, u16);
extern F5Ptr32 g_particle_tex_table;
extern F5_PTR_CELL(void) g_particle_palettes;
extern F5_PTR_CELL(void) g_particle_pool;
extern u32 actor_get_pose();
extern s32 actor_send_msg(u32, s32, s32);

void particles_init(void) {

    s32 i;
    ParticlePoolLink *p;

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
        F5_PTR_GET(g_particle_palettes, Color4)[i].a = F5_PTR_GET(g_particle_palettes, Color4)[i + PARTICLE_POOL_COUNT].r;
    }
}

s32 actor_particle_emitter_handler(ParticleEmitterActor *actor_obj, u16 msg_id, void *event_data) {

    Vec3f64 delta_pos;
    Vec3f64 spawn_offset;
    Mtx64 attach_mtx;

    ParticleEmitterState *state = F5_PTR_GET(actor_obj->state, ParticleEmitterState);

    switch (msg_id) {
    case ACTOR_MSG_INIT:
        state = F5_PTR_SET(actor_obj->state, ParticleEmitterState, heap_alloc(0x148, 0));
        c_memcpy(state, event_data, 0x84);
        state->part_head = INVALID_IDX_U16;
        state->emit_accum = 0.0f;
        state->attach_actor_id = INVALID_IDX_U16;
        F5_PTR_SET(state->xform_ptr, void, &state->render_node);
        F5_PTR_SET(state->render_node, void, &state->pending_next);
        state->dt_accum = 0.0f;
        state->force_field0 = 0;
        state->finished = 0;
        state->node_flags = 0;
        state->node_pad88 = 0;
        F5_PTR_SET(state->list_next, void, NULL);
        state->pending_prev = 0;
        state->pending_next = 0;
        state->sort_key = 0;
        state->draw_order = 0;
        state->draw_group = 0;
        state->render_head = 0;
        state->attach_offset.x = state->attach_offset.y = state->attach_offset.z = state->emit_accum;
        state->inherit_vel.x = state->inherit_vel.y = state->inherit_vel.z = state->emit_accum;
        state->render_flags = state->render_flags_cfg | PARTICLE_RENDER_FLAG_CUSTOM;
        node_pending_pair_clear(&state->pending_next);
        actor_list_add(g_entity_list_targetable, actor_obj);
        break;
    case ACTOR_MSG_FREE:
        if (state->part_head != INVALID_IDX_U16) {
            delta_pos.v.x = delta_pos.v.y = delta_pos.v.z = 0.0f;
            particle_list_update(state, 10000.0f, &delta_pos.v, NULL, NULL);
        }
        break;
    case ACTOR_MSG_UPDATE:
        if (state->finished != 0) {
            state->emit_accum = 0.0f;
            if (state->part_head == INVALID_IDX_U16) {
                actor_destroy(actor_obj->id);
            }
        } else {
            state->emit_accum += *(f32 *) event_data * (state->emit_rate + (state->emit_rate_var * (f32) (s16) (fx_rand_int() % 100)) / 100.0f);
        }
        state->dt_accum += *(f32 *) event_data;
        break;
    case ACTOR_MSG_DRAW: {
        f32 spawn_idx;
        delta_pos.v.x = delta_pos.v.y = delta_pos.v.z = 0.0f;
        if (state->attach_actor_id != INVALID_IDX_U16 && state->dt_accum > 0.0f) {
            EmitterAttachPose *tgt = actor_get_pose(state->attach_actor_id);
            if (tgt != NULL) {
                pose_to_mtx34_scaled(&attach_mtx, tgt, 1.0f);
                mtx34_transform_point(&attach_mtx, &state->attach_offset, &delta_pos.v);
                delta_pos.v.x -= state->pos.x;
                state->pos.x += delta_pos.v.x;
                delta_pos.v.y -= state->pos.y;
                state->pos.y += delta_pos.v.y;
                delta_pos.v.z -= state->pos.z;
                state->pos.z += delta_pos.v.z;
                state->inherit_vel.x = (delta_pos.v.x / state->dt_accum) * state->inherit_vel_scale;
                state->inherit_vel.y = (delta_pos.v.y / state->dt_accum) * state->inherit_vel_scale;
                state->inherit_vel.z = (delta_pos.v.z / state->dt_accum) * state->inherit_vel_scale;
                if ((state->flags & PARTICLE_FLAG_ALIGN_ATTACH) && state->emit_accum > 1.0f) {
                    state->emit_fwd = tgt->fwd;
                    vec3_cross(&state->emit_right, &tgt->fwd, &tgt->up);
                }
            } else {
                state->finished = 1;
            }
        }
        delta_pos.v.x = -delta_pos.v.x;
        delta_pos.v.y = -delta_pos.v.y;
        delta_pos.v.z = -delta_pos.v.z;
        if (state->emit_accum >= 1.0f) {
            for (spawn_idx = 1.0f; spawn_idx <= state->emit_accum; spawn_idx += 1.0f) {
                f32 interp = spawn_idx / state->emit_accum + -1.0f;
                spawn_offset.v.x = delta_pos.v.x * interp;
                spawn_offset.v.y = delta_pos.v.y * interp;
                spawn_offset.v.z = delta_pos.v.z * interp;
                particle_spawn(state, &state->inherit_vel, &state->part_head, &spawn_offset.v);
                if (state->max_particles != 0) {
                    state->max_particles--;
                    if (state->max_particles == 0) {
                        state->finished = 1;
                        break;
                    }
                }
            }
            state->emit_accum -= spawn_idx - 1.0f;
        }
        state->emit_rate -= state->emit_rate_decay * state->dt_accum;
        if (state->emit_rate < 0.0f) {
            state->finished = 1;
        }
        state->render_head = 0;
        particle_list_update(state, state->dt_accum, &delta_pos.v, &state->render_head, event_data);
        state->dt_accum = 0.0f;
        if (state->render_head != 0) {
            cast_walk_rec_init_triple(state->mtx, state->pos.x, state->pos.y, state->pos.z);
            if (hob_sphere_frustum_cull(event_data, &state->pos, state->cull_radius) != 0) {
                ParticleRenderCtx *render_ctx = (ParticleRenderCtx *) event_data;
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

u16 particle_spawn(ParticleSpawnEmitter *emitter_cfg, Vec3f *inherit_vel, u16 *list_head, Vec3f *spawn_pos) {
    extern s32 actor_create(void *, void *, s32, s32);

    Vec3f64 axis_vec;
    Mtx64 yaw_quat;
    Mtx64 pitch_quat;
    Mtx64 spread_quat;
    ParticleActorSpawnArg init_data;
    u16 idx;
    ParticleSpawnSlot *part;

    idx = g_particle_free_head;
    if (idx == INVALID_IDX_U16) {
        return INVALID_IDX_U16;
    }
    if ((emitter_cfg->flags & PARTICLE_FLAG_ACTOR_BASED) && g_actor_free_top < 4) {
        return INVALID_IDX_U16;
    }

    part = &((ParticleSpawnSlot *)F5_PTR_GET(g_particle_pool, void))[idx];
    g_particle_free_head = part->next;
    if (g_particle_free_head != INVALID_IDX_U16) {
        ((ParticleSpawnSlot *)F5_PTR_GET(g_particle_pool, void))[g_particle_free_head].prev = INVALID_IDX_U16;
    }
    if (list_head != NULL) {
        part->next = *list_head;
        if (part->next != INVALID_IDX_U16) {
            ((ParticleSpawnSlot *)F5_PTR_GET(g_particle_pool, void))[part->next].prev = idx;
        }
        part->prev = INVALID_IDX_U16;
        *list_head = idx;
    }

    part->flags = emitter_cfg->flags;
    if (emitter_cfg->spawn_radius != 0.0f) {
        f32 radius;
        vec3_cross(&axis_vec.v, &emitter_cfg->emit_fwd, &emitter_cfg->emit_right);
        drive_trig_pair_step(&yaw_quat, &axis_vec.v, (f32)(s16)(fx_rand_int() % 360));
        quat_rotate_vector(&yaw_quat, &emitter_cfg->emit_fwd, &axis_vec.v);
        radius = (emitter_cfg->spawn_radius * (f32)(s16)(fx_rand_int() % 100)) / 100.0f;
        part->pos.x = radius * axis_vec.v.x + spawn_pos->x;
        part->pos.y = radius * axis_vec.v.y + spawn_pos->y;
        part->pos.z = radius * axis_vec.v.z + spawn_pos->z;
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
        quat_rotate_vector(&spread_quat, &emitter_cfg->init_vel, &axis_vec.v);
        part->vel.x = axis_vec.v.x * speed_scale;
        part->vel.y = axis_vec.v.y * speed_scale;
        part->vel.z = axis_vec.v.z * speed_scale;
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
        F5_PTR_SET(init_data.emitter, void, emitter_cfg);
        F5_PTR_SET(init_data.part, void, part);
        init_data.pad8 = 0;
        init_data.padC = 0;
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
        F5_PTR_SET(part->color_table, Color4, F5_PTR_GET(emitter_cfg->color_table, Color4));
        if (emitter_cfg->color_count != 0) {
            part->u28.s.color_max = emitter_cfg->color_count << 8;
            part->color_rate = (u16)(u32)((f32)(u16) part->u28.s.color_max / part->life);
            part->draw_flags |= PARTICLE_DRAW_FLAG_COLOR_ANIM;
            part->color = *F5_PTR_GET(part->color_table, Color4);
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

void particle_list_update(ParticleSys *emitter, f32 dt, Vec3f *pos_delta, F5_PTR_CELL(void) *render_head, void *render_ctx) {

    Vec3f64 base_accel;
    TaskUpdateArg task_arg;
    F5_PTR_CELL(ForceField) *fields;
    u16 next;
    u16 idx;
    f32 accel_z;
    f32 accel_x;
    f32 accel_y;
    f32 drag;

    accel_z = 0.0f;
    fields = emitter->fields;
    next = 0;
    idx = 0;
    accel_y = 0.0f;
    accel_x = 0.0f;
    drag = emitter->drag;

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

    base_accel.v.x = accel_x * dt;
    base_accel.v.y = accel_y * dt;
    base_accel.v.z = accel_z * dt;
    if (next == 0) {
        fields = NULL;
    }

    idx = emitter->head;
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
                emitter->head = next;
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

            accel_x = base_accel.v.x;
            accel_z = base_accel.v.z;
            accel_y = base_accel.v.y;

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
                        delta = (part->pos.x + emitter->pos.x) - field->pos.x;
                        dx2 = delta * delta;
                        delta = (part->pos.y + emitter->pos.y) - field->pos.y;
                        dy2 = delta * delta;
                        delta = (part->pos.z + emitter->pos.z) - field->pos.z;
                        dz2 = delta * delta;
                        dist_sq = (dx2 + dy2) + dz2;
                        if (dist_sq < field->radiusSq) {
                            f32 dist = sqrtf(dist_sq);
                            dist_sq = (1.0f - (dist_sq / field->radiusSq)) * dt;
                            delta = (field->attract * dist_sq) / dist;
                            if (delta != 0.0f) {
                                accel_x += ((field->pos.x - part->pos.x) - emitter->pos.x) * delta;
                                accel_y += ((field->pos.y - part->pos.y) - emitter->pos.y) * delta;
                                accel_z += ((field->pos.z - part->pos.z) - emitter->pos.z) * delta;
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
                    F5_PTR_SET(task_arg.sys, ParticleSys, emitter);
                    F5_PTR_SET(task_arg.part, Particle, part);
                    task_arg.dt = dt;
                    F5_PTR_SET(task_arg.render_ctx, void, render_ctx);
                    actor_send_msg(part->u24.task, ACTOR_MSG_DRAW, &task_arg);
                }
            } else {
                part->sx = (s16)(s32)(part->pos.x * 256.0f);
                part->sy = (s16)(s32)(part->pos.y * 256.0f);
                part->sz = (s16)(s32)(part->pos.z * 256.0f);

                j = part->u24.s.frameCur & PARTICLE_ANIM_INT_MASK;
                part->u24.s.frameCur += (u16)(u32)((f32)part->frameRate * dt);
                if ((part->u24.s.frameCur & PARTICLE_ANIM_INT_MASK) != j) {
                    if (part->u24.s.frameCur >= part->u24.s.frameMax) {
                        if (part->flags & PARTICLE_FLAG_ANIM_CLAMP) {
                            part->u24.s.frameCur = part->u24.s.frameMax - PARTICLE_ANIM_FP_ONE;
                            part->frameRate = 0;
                        } else {
                            part->u24.s.frameCur -= part->u24.s.frameMax;
                        }
                    }
                    part->texIdx = F5_PTR_GET(part->texTable, u16)[part->u24.s.frameCur >> 8];
                }

                j = part->colorCur & PARTICLE_ANIM_INT_MASK;
                part->colorCur += (u16)(u32)((f32)part->colorRate * dt);
                if ((part->colorCur & PARTICLE_ANIM_INT_MASK) != j) {
                    if (part->colorCur >= (part->colorMax - PARTICLE_ANIM_FP_ONE)) {
                        part->colorCur = part->colorMax - PARTICLE_ANIM_FP_ONE;
                    }
                    part->color = F5_PTR_GET(part->colorTable, Color4)[part->colorCur >> 8];
                }

                part->scaleX += (part->scaleRate * FX_INV_256) * dt;
                if (part->scaleX < 0.0001f) {
                    part->scaleX = 0.0001f;
                }
                part->scaleY = part->scaleX;
                if (render_head != NULL) {
                    F5_PTR_SET(part->renderNext, void, F5_PTR_GET(*render_head, void));
                    F5_PTR_SET(*render_head, void, &part->scaleX);
                }
            }
        }

        idx = next;
    }
}

static inline void init_sp10(ParticleTestCfg *cfg, ParticleTestPose *pose) {

    s32 tex_table;
    f32 zero;

    cfg->pos = pose->pos;
    cfg->emit_fwd = pose->fwd;
    vec3_cross(&cfg->emit_right, &pose->fwd, &pose->up);
    cfg->tex_count = 0;
    cfg->color_count = 0;
    tex_table = ((s32)g_particle_tex_table);
    zero = 0.0f;
    cfg->vel_damp = 1.0f;
    cfg->emit_rate = 10.0f;
    cfg->life_base = 2.0f;
    cfg->init_vel_z = zero;
    cfg->init_vel_y = zero;
    cfg->init_vel_x = zero;
    cfg->vel_var = zero;
    cfg->spawn_radius = zero;
    cfg->spread_pitch = 0;
    cfg->spread_yaw = 0;
    cfg->emit_rate_var = zero;
    cfg->emit_rate_decay = zero;
    cfg->life_var = zero;
    cfg->drag = zero;
    cfg->color_table = 0;
    cfg->end_scale = zero;
    cfg->max_particles = 0;
    cfg->flags = PARTICLE_FLAG_BILLBOARD_LIT;
    cfg->render_flags_cfg = 0;
    cfg->bounce = 0.7f;
    cfg->tex_table = tex_table;
    cfg->start_scale = 0.05f;
    cfg->cull_radius = 5.0f;
}

void particle_emitter_spawn_test(void) {
    extern s32 actor_create(void *, void *, s32, s32);

    s32 target_id;
    ParticleTestCfg cfg;
    s32 invalid_id;
    ParticleTestEmitterRef *emitter;
    ParticleTestPose *src = actor_get_pose();

    if (src != NULL) {
        s32 id;
        s32 attach_id;
        init_sp10(&cfg, src);
        cfg.tex_table = ((s32)g_particle_tex_table);
        cfg.tex_count = 6;
        cfg.color_table = (F5_PTR_ADDR(F5_PTR_GET(g_particle_palettes, void)));
        cfg.color_count = 0x10;
        cfg.end_scale = 1.0f;
        cfg.start_scale = 0.1f;
        cfg.vel_damp = 1.0f;
        cfg.init_vel_y = -1.0f;
        cfg.spread_yaw = 360;
        cfg.flags |= PARTICLE_FLAG_ALIGN_ATTACH;
        id = actor_create(&actor_particle_emitter_handler, &cfg, 4, 0xF);
        g_particle_test_force_field.type = 1;
        g_particle_test_force_field.pos_y = 0;
        g_particle_test_force_field.force_x = 0;
        g_particle_test_force_field.force_y = 0;
        invalid_id = INVALID_IDX_U16;
        g_particle_test_force_field.force_z = 0;
        g_particle_test_force_field.attract = 1.0f;
        emitter = NULL;
        g_particle_test_force_field.pos_x = 113.0f;
        g_particle_test_force_field.pos_z = 115.0f;
        g_particle_test_force_field.radius_sq = 128.0f;
        target_id = g_player_actor_id;
        if (id != invalid_id) {
            attach_id = target_id;
            if (attach_id != INVALID_IDX_U16) {
                actor_send_msg(id, ACTOR_MSG_ALERT, &emitter);
                if (emitter != NULL) {
                    emitter->attach_actor_id = attach_id;
                    emitter->inherit_vel_scale = 0;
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

    ParticleForceFieldList *emitter = NULL;
    s32 i;

    if (actor_id != INVALID_IDX_U16) {
        actor_send_msg(actor_id, ACTOR_MSG_ALERT, &emitter);
        if (emitter != NULL) {
            for (i = 0; i < 2; i++) {
                if (F5_PTR_GET(emitter->force_fields[i], void) == NULL) {
                    F5_PTR_SET(emitter->force_fields[i], void, force_field);
                    F5_PTR_SET(emitter->force_fields[i + 1], void, NULL);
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
            emitter->pos = *pos;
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

void particle_emitter_cfg_init(ParticleEmitterCfg *cfg, ParticleCfgInitPose *pose) {

    s32 tex_table;
    f32 zero;

    if (pose != NULL) {
        cfg->pos = pose->pos;
        cfg->emit_fwd = pose->fwd;
        vec3_cross(&cfg->emit_right_x, &pose->fwd, pose->up);
    } else {
        cfg->emit_fwd.x = 0.0f;
        cfg->emit_fwd.y = 0.0f;
        cfg->emit_right_y = 0;
        cfg->emit_right_z = 0;
        cfg->emit_fwd.z = 1.0f;
        cfg->emit_right_x = 1.0f;
    }
    tex_table = ((s32)g_particle_tex_table);
    zero = 0.0f;
    cfg->spread_pitch = 0;
    cfg->spread_yaw = 0;
    cfg->color_table = 0;
    cfg->tex_count = 0;
    cfg->color_count = 0;
    cfg->max_particles = 0;
    cfg->flags = PARTICLE_FLAG_BILLBOARD_LIT;
    cfg->render_flags_cfg = 0;
    cfg->init_vel_z = zero;
    cfg->init_vel_y = zero;
    cfg->init_vel_x = zero;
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
    cfg->tex_table = tex_table;
    cfg->start_scale = 0.05f;
    cfg->end_scale = zero;
    cfg->cull_radius = 5.0f;
}
