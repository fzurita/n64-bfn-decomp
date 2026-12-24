#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "level_obj_types.h"
#include "bfn_vec3f.h"

typedef enum TriggerFlagOp {
    TRIGGER_FLAG_CLEAR  = 0,
    TRIGGER_FLAG_SET    = 1,
    TRIGGER_FLAG_TOGGLE = 2
} TriggerFlagOp;

typedef enum TriggerShape {
    TRIGGER_SHAPE_BOX    = 6,
    TRIGGER_SHAPE_SPHERE = 7,
    TRIGGER_SHAPE_BSP    = 8
} TriggerShape;

typedef enum TriggerCraftFlagBits {
    CRAFT_FLAG_OUT_OF_BOUNDS  = 0x00400000,
    CRAFT_FLAG_OVERRIDE_STEER = 0x10000000
} TriggerCraftFlagBits;

#define TRIGGER_SCRIPT_FLAG_BIT_MASK  0x1F
#define TRIGGER_SCRIPT_FLAG_ID_MASK   0x7F
#define TRIGGER_SCRIPT_LOCAL_FLAG_MAX 0x7FU
#define TRIGGER_SCRIPT_DIFF_FLAG_BASE 0x80
#define TRIGGER_SCRIPT_REF_IDX_MASK   0xFFFF
#define TRIGGER_BSP_NODE_OUTSIDE      0xFFFE
#define TRIGGER_BSP_NODE_INSIDE       INVALID_IDX_U16
#define TRIGGER_ENTRY_INSIDE_BIT      0x80000000


typedef union {
    struct {
        Vec3f v;
        u8 pad[0x34];
    } s;
    struct {
        f32 x;
        u32 yi;
        f32 z;
        u8 pad[0x34];
    } u;
} PaddedVec3fU;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 d;
} Plane4f;

typedef struct {
    u16 plane_idx;
    u16 front_idx;
} TriggerBspNode;

typedef struct {
    s32 flag_ref;    /* 0x00 */
    u32 flag_op;     /* 0x04 */
    s32 counter_ref; /* 0x08 */
    s32 counter_add; /* 0x0C */
    s32 msg_off;     /* 0x10 */
} TriggerAction;

typedef struct {
    s32 flag_cond;         /* 0x00 */
    s32 counter_cond;      /* 0x04 */
    s32 counter_min;       /* 0x08 */
    s32 ignore_y;          /* 0x0C */
    TriggerAction enter; /* 0x10 */
    TriggerAction exit;  /* 0x24 */
} TriggerData;

typedef struct {
    u16 type;        /* 0x00 */
    u8 shape;        /* 0x02 */
    u8 pad03[0x0D];
    Vec3f pos;       /* 0x10 */
    union {
        f32 radius;
        F5_PTR_CELL(Plane4f) planes;
    } u1C;           /* 0x1C */
    u8 pad20[4];
    F5_PTR_CELL(void) data24;    /* 0x24 */
    union {
        struct {
            TriggerData data;    /* 0x28 */
        } sphere;
        struct {
            Vec3f size;          /* 0x28 */
            u8 pad34[0x08];
            TriggerData data;    /* 0x3C */
        } box;
        struct {
            s32 poly_off;        /* 0x28 */
            u8 pad2C[0x08];
            TriggerData data;    /* 0x34 */
            s32 wall_mode;       /* 0x6C */
            s32 wall_flag;       /* 0x70 */
            s32 wall_ref;        /* 0x74 */
        } poly;
    } body;          /* 0x28 */
} TriggerRegionObj;

typedef struct {
    u8 pad0[0x34];
    F5_PTR_CELL(s32) triggers;   /* 0x34 */
} TriggerActor;

typedef struct {
    u8 pad0[0x54];
    F5_PTR_CELL(TriggerRegionObj *) objs;
} TriggerObjTable;

typedef struct {
    Vec3f pos;       /* 0x00 */
    u8 pad0C[0x33C];
    Vec3f wall_norm; /* 0x348 */
    Vec3f wall_pos;  /* 0x354 */
    f32 wall_timer;  /* 0x360 */
    F5_PTR_CELL(void) wall_extra;/* 0x364 */
} TriggerPlayerSub;

typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(TriggerPlayerSub) sub; /* 0x6C */
    u8 pad70[0xB0];
    u32 flags;           /* 0x120 */
} TriggerPlayer;

typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(TriggerPlayer) player; /* 0x1B0 */
} TriggerGameState;

extern f32 vec3_normalize(Vec3f *);
extern s32 script_eval_rules(void *, s32, void *, void *);
extern s32 ai_difficulty_to_index(u32);
extern void *level_obj_get_by_index(u16);

extern f32 g_frame_dt;
extern s32 g_script_vars[];
extern u32 g_script_flags[];
extern F5_PTR_CELL(TriggerObjTable) g_level_data;
extern TriggerGameState g_player_craft_mgr[1];

static inline TriggerPlayer *get_player(TriggerGameState *g) {
    u32 ret_w;

    ret_w = F5_PTR_GET(g->player, TriggerPlayer);
    return ret_w;
}

static inline void vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static inline void vec3_add_inplace(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static inline void vec3_sub_inplace(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static inline f32 vec3_dot(Vec3f *a, Vec3f *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void vec3_neg_inplace(Vec3f *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static inline void set_flag_bit(u32 flag_id, u32 op) {
    switch (op) {
        case TRIGGER_FLAG_CLEAR:
            g_script_flags[(flag_id >> 5) & 3] &= ~(1U << (flag_id & TRIGGER_SCRIPT_FLAG_BIT_MASK));
            break;
        case TRIGGER_FLAG_SET:
            g_script_flags[(flag_id >> 5) & 3] |= (1U << (flag_id & TRIGGER_SCRIPT_FLAG_BIT_MASK));
            break;
        case TRIGGER_FLAG_TOGGLE:
            g_script_flags[(flag_id >> 5) & 3] ^= (1U << (flag_id & TRIGGER_SCRIPT_FLAG_BIT_MASK));
            break;
    }
}

static inline u32 decode_flag_ref(s32 ref) {
    u32 ret;
    if (ref != 0 && (ref & TRIGGER_SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16) {
        if ((ref >> 16) == 2) {
            ret = ref & TRIGGER_SCRIPT_FLAG_ID_MASK;
        } else {
            ret = (ref & TRIGGER_SCRIPT_FLAG_ID_MASK) + TRIGGER_SCRIPT_DIFF_FLAG_BASE;
        }
    } else {
        ret = 0;
    }
    return ret;
}

static inline s32 decode_counter_ref(s32 ref) {
    s32 ret;
    s32 ok = 0;
    if (ref != 0) {
        s32 lo = ref & TRIGGER_SCRIPT_REF_IDX_MASK;
        if (lo != INVALID_IDX_U16) {
            lo = ref >> 16;
            ok = (lo == 3);
        }
    }
    if (ok != 0) {
        ret = ref & TRIGGER_SCRIPT_FLAG_ID_MASK;
    } else {
        ret = 0;
    }
    return ret;
}

void trigger_volume_update(TriggerActor *actor, Vec3f *pos) {
    PaddedVec3fU player_pos;
    PaddedVec3fU seg_start;
    PaddedVec3fU seg_end;
    PaddedVec3fU closest;
    PaddedVec3fU norm;
    PaddedVec3fU edge;
    PaddedVec3fU diff;
    s32 *trigger_ptr;
    s32 entry;
    s32 da = 0;
    s32 db = 0;

    trigger_ptr = F5_PTR_GET(actor->triggers, s32);
    if (trigger_ptr == NULL) {
        return;
    }

    for (; (entry = *trigger_ptr) != -1; trigger_ptr++) {
        TriggerRegionObj *obj = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(g_level_data, TriggerObjTable)->objs, TriggerRegionObj *), (entry & TRIGGER_SCRIPT_REF_IDX_MASK) - 1, TriggerRegionObj);
        TriggerData *trig_data;
        u32 flag_id;
        u32 count;
        s32 inside;
        f32 dx, dy, dz;

        switch (obj->type) {
            case LEVEL_OBJ_TRIGGER_SPHERE:
                trig_data = &obj->body.sphere.data;
                break;
            case LEVEL_OBJ_TRIGGER_BOX:
                trig_data = &obj->body.box.data;
                break;
            case LEVEL_OBJ_TRIGGER_CYLINDER:
            case LEVEL_OBJ_TRIGGER_CAPSULE:
                trig_data = &obj->body.poly.data;
                break;
            default:
                trig_data = NULL;
                break;
        }

        da = db + (entry ^ 1);
        db = da ^ 2;
        da = db + (entry ^ 2);
        db = da ^ 3;
        da = db + (entry ^ 3);
        db = da ^ 4;
        da = db + (entry ^ 4);
        db = da ^ 5;
        da = db + (entry ^ 5);
        db = da ^ 6;
        da = db + (entry ^ 6);
        db = da ^ 7;
        da = db + (entry ^ 7);
        db = da ^ 8;
        da = db + (entry ^ 8);
        db = da ^ 9;
        da = db + (entry ^ 9);
        db = da ^ 10;
        da = db + (entry ^ 10);
        db = da ^ 11;
        da = db + (entry ^ 11);
        db = da ^ 12;
        da = db + (entry ^ 12);
        db = da ^ 13;
        if (trig_data == NULL) {
            continue;
        }

        {
            s32 ref = trig_data->flag_cond;
            if (ref != 0 && (ref & TRIGGER_SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16) {
                if ((ref >> 16) == 2) {
                    flag_id = ref & TRIGGER_SCRIPT_FLAG_ID_MASK;
                } else {
                    flag_id = (ref & TRIGGER_SCRIPT_FLAG_ID_MASK) + TRIGGER_SCRIPT_DIFF_FLAG_BASE;
                }
            } else {
                flag_id = 0;
            }
        }
        if (flag_id != 0) {
            s32 active;
            if (flag_id - 1 < TRIGGER_SCRIPT_LOCAL_FLAG_MAX) {
                u32 bit_mask = g_script_flags[(flag_id >> 5) & 3] & (1U << (flag_id & TRIGGER_SCRIPT_FLAG_BIT_MASK));
                active = (bit_mask != 0);
            } else {
                active = ai_difficulty_to_index(flag_id - TRIGGER_SCRIPT_DIFF_FLAG_BASE);
            }
            if (active == 0) {
                continue;
            }
        }

        {
            s32 ok = 0;
            s32 ref = trig_data->counter_cond;
            if (ref != 0) {
                s32 lo = ref & TRIGGER_SCRIPT_REF_IDX_MASK;
                if (lo != INVALID_IDX_U16) {
                    lo = ref >> 16;
                    ok = (lo == 3);
                }
            }
            if (ok != 0) {
                flag_id = ref & TRIGGER_SCRIPT_FLAG_ID_MASK;
            } else {
                flag_id = 0;
            }
        }
        if (flag_id != 0 && g_script_vars[flag_id & TRIGGER_SCRIPT_FLAG_ID_MASK] < trig_data->counter_min) {
            continue;
        }

        inside = 0;
        if (obj->shape == TRIGGER_SHAPE_SPHERE) {
            f32 r;
            dx = obj->pos.x - pos->x;
            dz = obj->pos.z - pos->z;
            if (trig_data->ignore_y == 0) {
                dy = obj->pos.y - pos->y;
            } else {
                dy = 0.0f;
            }
            r = obj->u1C.radius;
            if (dx * dx + dy * dy + dz * dz <= r * r) {
                inside = 1;
            }
        } else if (obj->shape == TRIGGER_SHAPE_BOX) {
            f32 zero = 0.0f;
            dx = pos->x - obj->pos.x;
            dz = pos->z - obj->pos.z;
            if (dx >= zero && dz >= zero && dx <= obj->body.box.size.x && dz <= obj->body.box.size.z) {
                if (trig_data->ignore_y != 0) {
                    inside = 1;
                } else {
                    dy = pos->y - obj->pos.y;
                    if (dy >= zero && dy <= obj->body.box.size.y) {
                        inside = 1;
                    }
                }
            }
        } else if (obj->shape == TRIGGER_SHAPE_BSP) {
            Plane4f *planes = F5_PTR_GET(obj->u1C.planes, Plane4f);
            f32 px = pos->x;
            f32 py = pos->y;
            TriggerBspNode *nodes = (TriggerBspNode *)F5_PTR_GET(obj->data24, void);
            f32 pz = pos->z;
            TriggerBspNode *cur = nodes;
            u16 idx = cur->plane_idx;
            do {
            bsp_test:
                {
                    Plane4f *pl = &planes[idx];
                    if (pl->x * px + pl->y * py + pl->z * pz + pl->d > 0.0f) {
                        idx = cur->front_idx;
                        if (idx == TRIGGER_BSP_NODE_OUTSIDE) {
                            goto bsp_outside;
                        }
                        if (idx != TRIGGER_BSP_NODE_INSIDE) {
                            cur = &nodes[idx];
                            idx = cur->plane_idx;
                            goto bsp_test;
                        }
                        goto bsp_inside;
                    }
                    cur++;
                    idx = cur->plane_idx;
                    if (idx == TRIGGER_BSP_NODE_OUTSIDE) {
                        goto bsp_outside;
                    }
                    if (idx == TRIGGER_BSP_NODE_INSIDE) {
                        goto bsp_inside;
                    }
                }
            } while (1);
        bsp_outside:
            do {
                inside = 0;
            } while (0);
            goto bsp_done;
        bsp_inside:
            do {
                inside = 1;
            } while (0);
        bsp_done:;
        } else {
            continue;
        }

        if (inside != 0) {
            if (entry < 0) {
                continue;
            }
        } else {
            if (entry >= 0) {
                continue;
            }
        }
        {
            *trigger_ptr = entry ^ TRIGGER_ENTRY_INSIDE_BIT;
            if (obj->type == LEVEL_OBJ_TRIGGER_CAPSULE) {
                f32 best_dist = 999999.0f;
                Vec3f *verts;
                u32 i;
                u32 *base;
                s32 off;

                player_pos.s.v = F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->pos;
                player_pos.u.yi = 0;
                off = obj->body.poly.poly_off;
                base = (u32 *)F5_PTR_GET(obj->data24, void);
                count = base[off];
                verts = (Vec3f *)&base[off + 1];

                for (i = 0; i < count; i++) {
                    f32 dot;
                    f32 dist;

                    seg_start.s.v = verts[i];
                    if (i == count - 1) {
                        seg_end.s.v = verts[0];
                    } else {
                        seg_end.s.v = verts[i + 1];
                    }
                    seg_start.u.yi = 0;
                    seg_end.s.v.y = 0.0f;

                    edge.s.v = seg_end.s.v;
                    vec3_sub_inplace(&edge.s.v, &seg_start.s.v);

                    diff.s.v = player_pos.s.v;
                    vec3_sub_inplace(&diff.s.v, &seg_start.s.v);

                    dot = vec3_dot(&diff.s.v, &edge.s.v);
                    if (!(dot <= seg_start.s.v.y)) {
                        f32 len2 = vec3_dot(&edge.s.v, &edge.s.v);
                        if (dot >= len2) {
                            vec3_sub_inplace(&diff.s.v, &edge.s.v);
                        } else {
                            dot /= len2;
                            diff.s.v.x -= dot * edge.s.v.x;
                            diff.s.v.y -= dot * edge.s.v.y;
                            diff.s.v.z -= dot * edge.s.v.z;
                        }
                    }

                    dist = sqrtf(vec3_dot(&diff.s.v, &diff.s.v));
                    if (dist < best_dist) {
                        closest.s.v = diff.s.v;
                        vec3_add_inplace(&closest.s.v, &player_pos.s.v);
                        best_dist = dist;
                        closest.s.v.y = F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->pos.y;
                        norm.s.v.x = -edge.s.v.z;
                        norm.s.v.y = 0.0f;
                        norm.s.v.z = edge.s.v.x;
                        vec3_normalize(&norm.s.v);
                    }
                }

                if (obj->body.poly.wall_mode == 0) {
                    if (inside == 0) {
                        goto set_wall;
                    }
                    goto clear_wall;
                } else {
                    if (inside != 0) {
                        vec3_neg_inplace(&norm.s.v);
                    set_wall:
                        {
                            void *extra = NULL;
                            s32 ref = obj->body.poly.wall_ref;
                            s32 has_ref = (ref != 0 && (ref & TRIGGER_SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16);
                            s32 flag;
                            if (has_ref != 0) {
                                extra = level_obj_get_by_index(F5_U32_LO16(&obj->body.poly.wall_ref));
                            }
                            flag = (obj->body.poly.wall_flag != 0);
                            {
                                f32 wall_t = g_frame_dt;
                                if (!(wall_t <= F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->wall_timer)) {
                                    F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->wall_norm = norm.s.v;
                                    F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->wall_pos = closest.s.v;
                                    F5_PTR_SET(F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub)->wall_extra, void, extra);
                                    get_player(&g_player_craft_mgr[0])->flags |= CRAFT_FLAG_OUT_OF_BOUNDS;
                                    if (flag != 0) {
                                        get_player(&g_player_craft_mgr[0])->flags |= CRAFT_FLAG_OVERRIDE_STEER;
                                    } else {
                                        get_player(&g_player_craft_mgr[0])->flags &= ~CRAFT_FLAG_OVERRIDE_STEER;
                                    }
                                }
                            }
                        }
                    } else {
                    clear_wall:
                        {
                            f32 wall_t = g_frame_dt;
                            TriggerPlayerSub *sub = F5_PTR_GET(get_player(&g_player_craft_mgr[0])->sub, TriggerPlayerSub);
                            vec3_zero(&sub->wall_norm);
                            get_player(&g_player_craft_mgr[0])->flags &= ~CRAFT_FLAG_OUT_OF_BOUNDS;
                            get_player(&g_player_craft_mgr[0])->flags &= ~CRAFT_FLAG_OVERRIDE_STEER;
                            sub->wall_timer = wall_t;
                            F5_PTR_SET(sub->wall_extra, void, 0);
                        }
                    }
                }
            } else {
                TriggerAction *act = inside != 0 ? &trig_data->enter : &trig_data->exit;
                s32 act_cnt;

                {
                    s32 ref = act->flag_ref;
                    if (ref != 0 && (ref & TRIGGER_SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16) {
                        if ((ref >> 16) == 2) {
                            flag_id = ref & TRIGGER_SCRIPT_FLAG_ID_MASK;
                        } else {
                            flag_id = (ref & TRIGGER_SCRIPT_FLAG_ID_MASK) + TRIGGER_SCRIPT_DIFF_FLAG_BASE;
                        }
                    } else {
                        flag_id = 0;
                    }
                }
                if (flag_id != 0) {
                    set_flag_bit(flag_id, act->flag_op);
                }

                {
                    s32 delta = act->counter_add;
                    act_cnt = decode_counter_ref(act->counter_ref);
                    if (act_cnt != 0) {
                        g_script_vars[act_cnt] += delta;
                    }
                }

                if (act->msg_off != 0) {
                    script_eval_rules((void *)(act->msg_off + (u32)obj), 1, obj, actor);
                }
            }
        }
    }
}

void trigger_volume_noop(void) {
}
