/* Merged Pure-C TU: overlay/game/actor_dsphere (12 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "f5_main_types.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef enum DsphereState {
    DSPHERE_STATE_INACTIVE   = 1,
    DSPHERE_STATE_DEPLOYING  = 2,
    DSPHERE_STATE_ACTIVE     = 3,
    DSPHERE_STATE_RETRACTING = 4,
    DSPHERE_STATE_FADING_OUT = 5
} DsphereState;

typedef enum DsphereFlagBits {
    DSPHERE_FLAG_HAS_RIPPLES    = 0x01,
    DSPHERE_FLAG_LEVEL_PLACED   = 0x02,
    DSPHERE_FLAG_LINKED_OWNER   = 0x04,
    DSPHERE_FLAG_ACTIVATE_REQ   = 0x08,
    DSPHERE_FLAG_DEACTIVATE_REQ = 0x10
} DsphereFlagBits;

#define DSPHERE_RENDER_FLAGS_INIT   0x11
#define DSPHERE_MODEL_FLAG_FLASH    0x10
#define DSPHERE_OWNER_FLAG_SHIELDED 0x10

typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} Transform24;
typedef struct {
    u8 pad0[0x8];
    u16 flags;
} TargetSub;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(Transform24) xform;
    F5_PTR_CELL(TargetSub) sub;
} TargetObj;
typedef struct {
    u8 pad0[0x10];
    Vec3f pos;
    u8 pad1C[0x1C];
    s32 objId;
} SpawnNode;
typedef struct {
    u16 type;
    u8 pad2[0xE];
    Vec3f pos;
    s32 owner_id;
    f32 init_radius;
    u8 pad24[0x4];
    f32 radius;
    u8 pad2C[0x4C];
    union {
        struct {
#ifdef PC_PORT
            /* PC_PORT: LEVEL_OBJ_DSPHERE stores max_health as a 32-bit s32 at +0x78 (swapped to
             * host little-endian by pc_asset_endian.c). N64 R4300 is big-endian, so GCC 2.95.1
             * folded (s16)s32_hp into lh at +0x7A. On little-endian x86-64, +0x7A is the upper
             * 16 bits (0), spawning level shields with 0 HP; reverse the halfwords so hp reads
             * the low 16 bits at +0x78. */
            s16 hp;
            u16 pad7A;
#else
            u16 pad78;
            s16 hp;
#endif
        } s;
        f32 _alias_f;
    } u78;
    u8 pad7C[0x4];
    s32 link_word;
} InitMsg27;
typedef struct {
#ifdef PC_PORT
    /* PC_PORT: link_word at +0x80 is a 32-bit s32 in LEVEL_OBJ_DSPHERE records (swapped to
     * host little-endian by pc_asset_endian.c). N64 R4300 is big-endian, so GCC 2.95.1 folded
     * (u16)link_word into lhu at +0x82. On little-endian x86-64, +0x82 is the upper 16 bits
     * (always 0); read the low 16 bits at +0x80. */
    u8 pad0[0x80];
    u16 link_idx;
#else
    u8 pad0[0x82];
    u16 link_idx;
#endif
} InitMsg27Lo;
typedef struct {
    u8 pad0[0xA];
    u16 dmg;
    u8 padC[0xC];
    F5_PTR_CELL(void) hit_pos_ptr;
} HitMsg;
typedef struct {
    u8 pad0[0x3C];
    f32 scale;
} ShieldModelInfo;
typedef struct {
    s32 ownerId;
    u8 model[0x8];
    u16 flash_flags;
    u8 padE[0x1A];
    u8 mtx[0x3C];
    u32 render_flags;
    u8 pad68[0x4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad70[0x2C];
    Vec3f pos;
    u8 padA8[0x18];
    Vec3f vel;
    F5_PTR_CELL(void) cfg;
    Vec3f offset;
    u8 state;
    u8 flags;
    u8 baseAlpha;
    u8 padDF;
    s16 hp;
    u8 slots[4];
    u8 padE6[0x2];
    f32 deploy_t;
    f32 radius;
    f32 cur_scale;
    f32 wobble_t;
    f32 pulse_phase;
    f32 flash_timer;
} ShieldData;
typedef struct {
    F5_PTR_CELL(void) handler;
    F5_PTR_CELL(ShieldData) data;
    F5_PTR_CELL(Vec3f) pose_ptr;
    F5_PTR_CELL(void) model_inst;
    u8 pad10[0x4];
    s32 objId;
} ShieldObj;
typedef struct {
    u8 pad0[0x28];
    s32 listA;
    u8 pad2C[0x18];
    s32 listB;
} GlobalLists;
typedef struct {
    f32 x, y, z;
} DsphereHitVec3;
typedef struct {
    DsphereHitVec3 r0;
    DsphereHitVec3 r1;
    DsphereHitVec3 r2;
    u8 pad[0x40 - 0x24];
} Mtx3x3Pad;
typedef struct {
    u8 pad0[0x14];
    u8 mtx[0x74];
    u8 active;
    u8 pad89[3];
    f32 life;
    f32 off_x;
    f32 off_y;
    f32 off_z;
} DsphereHitSlot;
typedef struct {
    u8 pad0[4];
    DsphereHitVec3 pos;
} DsphereHitImpact;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(DsphereHitImpact) impact;
} DsphereHitEvent;
typedef struct {
    u8 pad0[0xC];
    F5_PTR_CELL(void) xform_ptr;
    F5_PTR_CELL(HobNode) render_node;
    u8 pad14[0x30];
    HobNode node;
    u8 pad88[0x14];
} DsphereHitInitSlot;
typedef struct {
    u32 header;
    F5_PTR_CELL(HobNode) root_node;
} DsphereHobGeom;
typedef struct {
    u8 pad0[0x18];
    F5_PTR_CELL(DsphereHobGeom) geom;
    u8 pad1c[0x48];
    s32 flags;
} DsphereHobModel;
typedef struct {
    u16 type;
    u8 pad2[0x1C - 2];
    s32 owner_id;
    f32 radius;
    u8 pad24[0x40 - 0x24];
} DsphereSpawnArg;
typedef struct {
    u8 pad0[0x1D];
    u8 priority;
} DsphereOwnerActor;
typedef struct {
    u8 pad[0xE0];
    s16 hp;
} DsphereHpData;
typedef struct {
    F5_PTR_CELL(void) handler;
    F5_PTR_CELL(DsphereHpData) data;
} DsphereHpActor;
typedef struct {
    u8 pad0[0xDC];
    u8 state;
} DsphereStateData;
typedef struct {
    F5_PTR_CELL(void) handler;
    F5_PTR_CELL(DsphereStateData) data;
} DsphereStateActor;
typedef struct {
    u8 pad0[0x58];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad5C[0x88 - 0x5C];
    u8 active;
    u8 pad89[3];
    f32 life;
    u8 pad90[0x9C - 0x90];
} DsphereHitUpdateSlot;
typedef struct DsphereHitRenderNode {
    F5_PTR_CELL(struct DsphereHitRenderNode) next;
    u8 pad4[0x34];
    Vec3f world_pos;
    u8 pad44[0x4C];
    Vec3f local_off;
} DsphereHitRenderNode;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(DsphereHitRenderNode) head;
} DsphereHitRenderList;

extern GlobalLists g_entity_type_lists;
extern u8 g_current_level_id;
extern u8 k_str_feds_dsphere;
extern u8 k_str_dsphere;
extern u8 k_str_dsphit;

extern void vec3_add_inplace(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern f32 math_cos(f32);
extern f32 sinf(f32);
extern void hob_inst_destroy(void *);
extern s32 hob_inst_submit_visible(void *, void *, s32, f32, s32);
extern void *hob_inst_create_simple(ShieldModelInfo *, void *);
extern s32 actor_list_add(s32, ShieldObj *);
extern void actor_destroy(s32);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern s32 level_obj_check_spawn_cond(void *);
extern SpawnNode *level_obj_get_by_index(u16);
extern void weapon_hit_fx_spawn(void *, s32);
extern f32 vec3_normalize(DsphereHitVec3 *);
extern void basis_orthonormalize(void *);
extern void *heap_alloc(u32, u32);
extern void node_pending_pair_clear(HobNode *);
extern void mem_zero_dcache(void *, u32);
extern void hob_model_load(void *, s32, s32, s32, s32, s32, s32);
extern DsphereHobModel *hob_model_find_simple(void *);
extern s32 actor_create(void *, void *, s32, u8);
s32 dsphere_hit_ripple_spawn(u8 *slot_indices, DsphereHitVec3 *center, f32 radius, DsphereHitEvent *hit_event);
s32 dsphere_hit_ripples_update(u8 *slot_indices, f32 *dt_ptr);
void dsphere_hit_ripples_submit(u8 *slot_indices, Vec3f *center, DsphereHitRenderList *render_list);

extern void *actor_get_entry();
extern void pose_to_mtx34_scaled(void *, void *, f32);
extern F5_PTR_CELL(void) g_dsphere_model;
extern F5_PTR_CELL(void) g_dsphere_hit_pool;

static inline s32 has_valid_link(InitMsg27 *cfg) {
    return cfg->link_word != 0 && (cfg->link_word & INVALID_IDX_U16) != INVALID_IDX_U16;
}

static inline s32 check_ready(InitMsg27 *cfg, TargetObj **outTarget) {

    if (has_valid_link(cfg)) {
        SpawnNode *node = level_obj_get_by_index(((InitMsg27Lo *)cfg)->link_idx);
        if (node != NULL && node->objId != INVALID_IDX_U16) {
            *outTarget = actor_get_entry(node->objId);
            if (*outTarget != NULL) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

s32 actor_dsphere_handler(ShieldObj *obj, u16 msg, void *event_data) {

    TargetObj *target = NULL;
    ShieldData *data = F5_PTR_GET(obj->data, ShieldData);
    Vec3f cross;
    f32 c;

    switch (msg) {
        case ACTOR_MSG_INIT: {
            InitMsg27 *init = (InitMsg27 *)event_data;
            s32 i;
            u8 *p;
            f32 zero;
            data->state = DSPHERE_STATE_INACTIVE;
            data->flags = 0;
            data->deploy_t = 0.0f;
            data->cur_scale = 0.0f;
            zero = data->deploy_t;
            data->hp = -1;
            data->pulse_phase = zero;
            data->wobble_t = zero;
            data->flash_timer = zero;
            F5_PTR_SET(obj->model_inst, void, hob_inst_create_simple(((ShieldModelInfo *)F5_PTR_GET(g_dsphere_model, void)), data->model));
            data->b = 0xFF;
            data->g = 0xFF;
            data->r = 0xFF;
            data->render_flags |= DSPHERE_RENDER_FLAGS_INIT;
            pose_set_euler(&data->pos, zero, zero, zero);
            data->vel.z = zero;
            data->vel.y = zero;
            data->vel.x = zero;
            F5_PTR_SET(obj->pose_ptr, Vec3f, &data->pos);
            data->baseAlpha = 0xC0;
            for (i = 3, p = &data->slots[3]; i >= 0; i--, p--) {
                *p = 0;
            }
            if (init->type == LEVEL_OBJ_DSPHERE) {
                F5_PTR_SET(data->cfg, void, init);
                data->ownerId = INVALID_IDX_U16;
                data->radius = init->radius / 0.0033333332f;
                data->hp = init->u78.s.hp;
                data->pos = init->pos;
                if (has_valid_link(init)) {
                    SpawnNode *node = level_obj_get_by_index(((InitMsg27Lo *)init)->link_idx);
#ifdef PC_PORT
                    /* PC_PORT: Guard NULL return if link_idx is 0 or OOB (UPDATE already guards). */
                    if (node != NULL) {
#endif
                    data->offset.x = node->pos.x - init->pos.x;
                    data->offset.y = node->pos.y - init->pos.y;
                    data->offset.z = node->pos.z - init->pos.z;
                    data->flags |= DSPHERE_FLAG_LINKED_OWNER;
#ifdef PC_PORT
                    }
#endif
                }
                data->flags |= DSPHERE_FLAG_LEVEL_PLACED;
            } else {
                data->ownerId = init->owner_id;
                data->radius = init->init_radius;
            }
            if (data->ownerId != INVALID_IDX_U16) {
                target = actor_get_entry(data->ownerId);
                if (target != NULL && F5_PTR_GET(target->xform, Transform24) != NULL) {
                    data->pos = F5_PTR_GET(target->xform, Transform24)->pos;
                }
            }
            pose_to_mtx34_scaled(data->mtx, &data->pos, 1.0f);
            actor_list_add(g_entity_type_lists.listA, obj);
            actor_list_add(g_entity_type_lists.listB, obj);
            break;
        }
        case ACTOR_MSG_FREE:
            hob_inst_destroy(data->model);
            target = actor_get_entry(data->ownerId);
            if (target != NULL && F5_PTR_GET(target->sub, TargetSub) != NULL) {
                F5_PTR_GET(target->sub, TargetSub)->flags &= ~DSPHERE_OWNER_FLAG_SHIELDED;
            }
            break;
        case ACTOR_MSG_UPDATE: {
            if (data->flags & DSPHERE_FLAG_LEVEL_PLACED) {
                if (data->state == DSPHERE_STATE_INACTIVE) {
                    InitMsg27 *cfg = (InitMsg27 *)F5_PTR_GET(data->cfg, void);
                    if (check_ready(cfg, &target)) {
                        data->state = DSPHERE_STATE_DEPLOYING;
                        data->deploy_t = 0.0f;
                    }
                } else if (data->flags & DSPHERE_FLAG_LINKED_OWNER) {
                    SpawnNode *node = level_obj_get_by_index(((InitMsg27Lo *)F5_PTR_GET(data->cfg, void))->link_idx);
                    if (node != NULL && node->objId != INVALID_IDX_U16 && (target = actor_get_entry(node->objId)) != NULL) {
                        Transform24 *xf = F5_PTR_GET(target->xform, Transform24);
                        vec3_cross(&cross, &xf->up, &xf->fwd);
                        {
                            f32 ox = data->offset.x;
                            data->pos.x = xf->pos.x + cross.x * ox;
                            data->pos.y = xf->pos.y + cross.y * ox;
                            data->pos.z = xf->pos.z + cross.z * ox;
                        }
                        data->pos.x += xf->up.x * data->offset.y;
                        data->pos.y += xf->up.y * data->offset.y;
                        data->pos.z += xf->up.z * data->offset.y;
                        data->pos.x += xf->fwd.x * data->offset.z;
                        data->pos.y += xf->fwd.y * data->offset.z;
                        data->pos.z += xf->fwd.z * data->offset.z;
                    } else if (data->state == DSPHERE_STATE_ACTIVE) {
                        data->pulse_phase = 0.0f;
                        data->state = DSPHERE_STATE_FADING_OUT;
                    }
                }
            } else {
                target = actor_get_entry(data->ownerId);
                if (target == NULL || F5_PTR_GET(target->sub, TargetSub) == NULL) {
                    actor_destroy(obj->objId);
                    return 1;
                }
            }
            switch (data->state) {
                case DSPHERE_STATE_INACTIVE:
                    if (data->flags & DSPHERE_FLAG_ACTIVATE_REQ) {
                        data->flags &= ~DSPHERE_FLAG_ACTIVATE_REQ;
                        data->state = DSPHERE_STATE_DEPLOYING;
                        data->deploy_t = 0.0f;
                    }
                    break;
                case DSPHERE_STATE_DEPLOYING: {
                    data->deploy_t += 2.0f * *(f32 *)event_data;
                    if (data->deploy_t >= 1.0f) {
                        data->state = DSPHERE_STATE_ACTIVE;
                        data->deploy_t = 1.0f;
                        if (target != NULL) {
                            F5_PTR_GET(target->sub, TargetSub)->flags |= DSPHERE_OWNER_FLAG_SHIELDED;
                        }
                    }
                    c = (math_cos(data->deploy_t * TWO_PI_F) + 1.0f) * 0.5f;
                    c *= 1.0f - data->deploy_t;
                    data->cur_scale = (data->radius - c * data->radius) * 0.0033333332f * ((ShieldModelInfo *)F5_PTR_GET(g_dsphere_model, void))->scale;
                    break;
                }
                case DSPHERE_STATE_ACTIVE:
                    data->wobble_t += *(f32 *)event_data;
                    data->pulse_phase += *(f32 *)event_data * 4.0415926f;
                    if ((data->flags & DSPHERE_FLAG_LEVEL_PLACED) && level_obj_check_spawn_cond(F5_PTR_GET(data->cfg, void)) == 0) {
                        data->pulse_phase = 0.0f;
                        data->state = DSPHERE_STATE_FADING_OUT;
                    } else if (data->flags & DSPHERE_FLAG_DEACTIVATE_REQ) {
                        data->flags &= ~DSPHERE_FLAG_DEACTIVATE_REQ;
                        data->state = DSPHERE_STATE_RETRACTING;
                        data->deploy_t = 1.0f;
                    }
                    break;
                case DSPHERE_STATE_RETRACTING: {
                    data->deploy_t -= 2.0f * *(f32 *)event_data;
                    if (data->deploy_t <= 0.0f) {
                        data->state = DSPHERE_STATE_INACTIVE;
                        data->deploy_t = 0.0f;
                        if (target != NULL) {
                            F5_PTR_GET(target->sub, TargetSub)->flags &= ~DSPHERE_OWNER_FLAG_SHIELDED;
                        }
                    }
                    c = (math_cos(data->deploy_t * TWO_PI_F) + 1.0f) * 0.5f;
                    c *= 1.0f - data->deploy_t;
                    data->cur_scale = (data->radius - c * data->radius) * 0.0033333332f * ((ShieldModelInfo *)F5_PTR_GET(g_dsphere_model, void))->scale;
                    break;
                }
                case DSPHERE_STATE_FADING_OUT: {
                    f32 alpha = ((HALF_PI_F - data->pulse_phase) / HALF_PI_F) * 192.0f;
                    data->wobble_t += *(f32 *)event_data;
                    data->baseAlpha = (u8)(u32)alpha;
                    data->pulse_phase += *(f32 *)event_data * 1.0103981f;
                    if (data->pulse_phase >= HALF_PI_F) {
                        actor_destroy(obj->objId);
                    }
                    break;
                }
            }
            if (data->flash_timer > 0.0f) {
                data->flash_timer -= *(f32 *)event_data * 30.0f;
                if (data->flash_timer <= 0.0f) {
                    data->flash_timer = 0.0f;
                    data->flash_flags &= ~DSPHERE_MODEL_FLAG_FLASH;
                }
            }
            if (data->flags & DSPHERE_FLAG_HAS_RIPPLES) {
                if (dsphere_hit_ripples_update(data->slots, event_data) == 0) {
                    data->flags &= ~DSPHERE_FLAG_HAS_RIPPLES;
                }
            }
            break;
        }
        case ACTOR_MSG_DRAW:
            if (data->cur_scale < 0.001f) {
                F5_PTR_SET(obj->model_inst, void, NULL);
            } else {
                F5_PTR_SET(obj->model_inst, void, data->model);
                data->a = data->baseAlpha + (u8)(u32)(math_cos(data->pulse_phase) * 63.0f);
                matrix_scale_init(data->mtx, data->cur_scale, data->cur_scale, data->cur_scale);
                rot_matrix_angle_neg_call(data->mtx, sinf(data->wobble_t * 4.141593f) * 5.0f);
                sincos_rotate_buffer_scaled(data->mtx, math_cos(data->wobble_t * PI_F) * 5.0f);
                vec3_add_inplace(data->mtx, data->pos.x, data->pos.y, data->pos.z);
                if (hob_inst_submit_visible(event_data, F5_PTR_GET(obj->model_inst, void), 0, data->radius, 3) != 0) {
                    if (data->flags & DSPHERE_FLAG_HAS_RIPPLES) {
                        dsphere_hit_ripples_submit(data->slots, &data->pos, event_data);
                    }
                }
            }
            break;
        case ACTOR_MSG_DAMAGE: {
            HitMsg *hit = (HitMsg *)event_data;
            if (data->hp > 0) {
                if (dsphere_hit_ripple_spawn(data->slots, &data->pos, data->radius, event_data) != 0) {
                    data->flags |= DSPHERE_FLAG_HAS_RIPPLES;
                }
                if (data->hp < 0) {
                    data->pulse_phase = 0.0f;
                } else if (data->hp > 0) {
                    data->pulse_phase = 0.0f;
                    data->hp -= hit->dmg;
                    if (data->hp <= 0) {
                        data->state = DSPHERE_STATE_FADING_OUT;
                    }
                }
                if (F5_PTR_GET(hit->hit_pos_ptr, void) != NULL) {
                    weapon_hit_fx_spawn(event_data, 0);
                }
            }
            break;
        }
    }
    return 1;
}

s32 dsphere_hit_ripple_spawn(u8 *slot_indices, DsphereHitVec3 *center, f32 radius, DsphereHitEvent *hit_event) {

    Mtx3x3Pad basis;
    s32 rem;
    DsphereHitSlot *entry;
    u8 *slot;

    if (F5_PTR_GET(hit_event->impact, DsphereHitImpact) == NULL) {
        return 0;
    }
    slot = slot_indices;
    for (rem = 4; rem > 0 && *slot != 0; rem--, slot++) {
    }
    if (rem <= 0) {
        return 0;
    }
    entry = ((DsphereHitSlot *)F5_PTR_GET(g_dsphere_hit_pool, void));
    for (rem = 4; rem > 0 && entry->active != 0; rem--, entry++) {
    }
    if (rem <= 0) {
        return 0;
    }
    *slot = 5 - rem;
    basis.r1.x = F5_PTR_GET(hit_event->impact, DsphereHitImpact)->pos.x - center->x;
    basis.r1.y = F5_PTR_GET(hit_event->impact, DsphereHitImpact)->pos.y - center->y;
    basis.r1.z = F5_PTR_GET(hit_event->impact, DsphereHitImpact)->pos.z - center->z;
    vec3_normalize(&basis.r1);
    {
        f32 abs_y = fabsf(basis.r1.y);
        f32 zero = 0.0f;
        basis.r2.z = zero;
        basis.r2.x = zero;
        basis.r2.y = 1.0f;
        if (abs_y > 0.9f) {
            basis.r2.x = 1.0f;
            basis.r2.y = zero;
        }
    }
    basis_orthonormalize(&basis);
    basis.r0 = *center;
    if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4) {
        pose_to_mtx34_scaled(entry->mtx, &basis.r0, 13.333333f);
    } else {
        pose_to_mtx34_scaled(entry->mtx, &basis.r0, 1.33333325f);
    }
    radius *= 0.5f;
    entry->off_x = basis.r1.x * radius;
    entry->off_y = basis.r1.y * radius;
    entry->off_z = basis.r1.z * radius;
    entry->active = 1;
    entry->life = 1.0f;
    return 1;
}

void dsphere_assets_init(void) {

    DsphereHobModel *hit_model;
    DsphereHitInitSlot *entry;
    s32 count;

    hob_model_load(&k_str_feds_dsphere, 0, 1, 0x100000, 0, 0, 0);
    F5_PTR_SET(g_dsphere_model, void, (void *)(hob_model_find_simple(&k_str_dsphere)));
    ((DsphereHobModel *)F5_PTR_GET(g_dsphere_model, void))->flags = 0;
    hit_model = hob_model_find_simple(&k_str_dsphit);
    F5_PTR_SET(g_dsphere_hit_pool, void, (void *)(heap_alloc(0x270, 0)));
    count = 4;
    entry = ((DsphereHitInitSlot *)F5_PTR_GET(g_dsphere_hit_pool, void));
    do {
        mem_zero_dcache(entry, sizeof(DsphereHitInitSlot));
        F5_PTR_SET(entry->render_node, HobNode, &entry->node);
        F5_PTR_SET(entry->xform_ptr, void, &entry->render_node);
        entry->node.flags = 4;
        entry->node.render_flags = 1;
        F5_PTR_SET(entry->node.target, HobNode, F5_PTR_GET(F5_PTR_GET(hit_model->geom, DsphereHobGeom)->root_node, HobNode));
        node_pending_pair_clear(&entry->node);
        entry++;
    } while (--count > 0);
}

s32 dsphere_spawn_for_actor(s32 actor_id, f32 radius) {

    DsphereSpawnArg init_data;
    DsphereOwnerActor *owner = actor_get_entry(actor_id);

    if (owner == NULL) {
        return INVALID_IDX_U16;
    }
    {
        s32 invalid_type = INVALID_IDX_U16;
        init_data.type = invalid_type;
    }
    init_data.owner_id = actor_id;
    init_data.radius = radius;
    return actor_create(&actor_dsphere_handler, &init_data, 2, (u8)(owner->priority + 1));
}

void dsphere_set_pos(s32 actor_id, Vec3f *pos) {

    ShieldData *data;
    ShieldObj *actor_entry;

    if ((actor_id != INVALID_IDX_U16) && (actor_entry = actor_get_entry(actor_id), (actor_entry != NULL))) {
        if (F5_PTR_GET(actor_entry->handler, void) == (void *)&actor_dsphere_handler) {
            data = F5_PTR_GET(actor_entry->data, ShieldData);
            data->pos = *pos;
        }
    }
}

void dsphere_activate(s32 actor_id) {

    ShieldObj *actor_entry;
    ShieldData *data;

    if ((actor_id != INVALID_IDX_U16) && (actor_entry = actor_get_entry(actor_id), (actor_entry != NULL))) {
        if (F5_PTR_GET(actor_entry->handler, void) == (void *)&actor_dsphere_handler) {
            data = F5_PTR_GET(actor_entry->data, ShieldData);
            data->flags = (u8)((data->flags & ~DSPHERE_FLAG_DEACTIVATE_REQ) | DSPHERE_FLAG_ACTIVATE_REQ);
        }
    }
}

void dsphere_deactivate(s32 actor_id) {

    ShieldObj *actor_entry;
    ShieldData *data;

    if ((actor_id != INVALID_IDX_U16) && (actor_entry = actor_get_entry(actor_id), (actor_entry != NULL))) {
        if (F5_PTR_GET(actor_entry->handler, void) == (void *)&actor_dsphere_handler) {
            data = F5_PTR_GET(actor_entry->data, ShieldData);
            data->flags = (u8)((data->flags & ~DSPHERE_FLAG_ACTIVATE_REQ) | DSPHERE_FLAG_DEACTIVATE_REQ);
        }
    }
}

void dsphere_set_hp(s32 actor_id, s32 hp) {

    DsphereHpActor *actor_entry;

    if ((actor_id != INVALID_IDX_U16) && (actor_entry = actor_get_entry(actor_id), actor_entry != NULL)) {
        if (F5_PTR_GET(actor_entry->handler, void) == &actor_dsphere_handler) {
            F5_PTR_GET(actor_entry->data, DsphereHpData)->hp = hp;
        }
    }
}

s32 dsphere_is_active(s32 actor_id) {

    DsphereStateActor *obj;

    if (actor_id == INVALID_IDX_U16) {
        return 0;
    }
    obj = actor_get_entry(actor_id);
    if (obj == NULL || F5_PTR_GET(obj->handler, void) != (void *)actor_dsphere_handler) {
        return 0;
    }
    return (u32)(F5_PTR_GET(obj->data, DsphereStateData)->state - 2) < 2U;
}

void dsphere_flash_hit(s32 actor_id, f32 duration) {

    ShieldObj *actor_entry;
    ShieldData *data;

    if ((actor_id != INVALID_IDX_U16) && (actor_entry = actor_get_entry(actor_id), (actor_entry != NULL))) {
        if (F5_PTR_GET(actor_entry->handler, void) == (void *)&actor_dsphere_handler) {
            data = F5_PTR_GET(actor_entry->data, ShieldData);
            data->flash_timer = duration;
            data->flash_flags = (u16)(data->flash_flags | DSPHERE_MODEL_FLAG_FLASH);
        }
    }
}

s32 dsphere_hit_ripples_update(u8 *slot_indices, f32 *dt_ptr) {

    f32 life;
    f32 dt = *dt_ptr;
    s32 i;
    s32 any_active;
    u8 *slot;

    slot = slot_indices;
    any_active = 0;
    for (i = 4; i > 0; i--) {
        if (*slot != 0) {
            DsphereHitUpdateSlot *ripple = &((DsphereHitUpdateSlot *)F5_PTR_GET(g_dsphere_hit_pool, void))[*slot - 1];
            life = ripple->life - dt;
            ripple->life = life;
            if (life <= 0.0f) {
                ripple->active = 0;
                *slot = 0;
            } else {
                ripple->b = 0xFF;
                ripple->g = 0xFF;
                ripple->r = 0xFF;
                ripple->a = (u8)(life * 255.0f);
                any_active = 1;
            }
        }
        slot++;
    }
    return any_active;
}

void dsphere_hit_ripples_submit(u8 *slot_indices, Vec3f *center, DsphereHitRenderList *render_list) {

    s32 i;

    for (i = 4; i > 0; i--, slot_indices++) {
        if (*slot_indices != 0) {
            DsphereHitRenderNode *node = &((DsphereHitRenderNode *)F5_PTR_GET(g_dsphere_hit_pool, void))[*slot_indices - 1];
            node->world_pos.x = center->x + node->local_off.x;
            node->world_pos.y = center->y + node->local_off.y;
            node->world_pos.z = center->z + node->local_off.z;
            F5_PTR_SET(node->next, struct DsphereHitRenderNode, F5_PTR_GET(render_list->head, DsphereHitRenderNode));
            F5_PTR_SET(render_list->head, DsphereHitRenderNode, node);
        }
    }
}
