/* Merged Pure-C TU: overlay/game/tex_anim (15 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_gfx_flags.h"

#define TEX_ANIM_MAX_MODELS       16
#define TEX_ANIM_SLOT_COUNT       4
#define TEX_ANIM_MODE_SHIFT       22
#define TEX_ANIM_MODE_MASK        0x0FC00000U
#define TEX_ANIM_MODE_WATER       0x24
#define TEX_ANIM_GEO_ANIM_SCROLL  0x00000400U
#define TEX_ANIM_UV_COORD_MASK    0x0FFFU
#define TEX_ANIM_UV_U_SHIFT       12
#define TEX_ANIM_UV_U_CLEAR_MASK  0xFF000FFFU
#define TEX_ANIM_UV_V_CLEAR_MASK  (~0x0FFFU)
#define TEX_ANIM_SLOTS_BYTE_SIZE  0x1C0
typedef enum TexAnimSlot {
    TEX_ANIM_SLOT_WAVE_SOFT   = 0,
    TEX_ANIM_SLOT_WAVE_STRONG = 1,
    TEX_ANIM_SLOT_SCROLL_A    = 2,
    TEX_ANIM_SLOT_SCROLL_B    = 3
} TexAnimSlot;

typedef struct {
    s32 primary_list;
    F5_PTR_CELL(void) secondary_list;
} TexAnimMatPairSoft;
typedef struct {
    F5_PTR_CELL(TexAnimMatPairSoft) pair;
} TexAnimMatWrapSoft;
typedef struct {
    u8 pad0[0x10];
    u8 sub_node[0xC];
    F5_PTR_CELL(TexAnimMatWrapSoft) mat_wrap;
} TexAnimModelSoft;
typedef struct {
    F5_PTR_CELL(TexAnimModelSoft) models[16];
    u16 model_count;
    u16 tex_id;
    s32 u_fixed;
    s32 v_fixed;
    f32 u_phase;
    f32 v_phase;
    f32 u_speed;
    f32 v_speed;
    u8 pad5C[8];
    f32 alpha_phase;
    f32 alpha_speed;
    u8 base_alpha;
    u8 cur_alpha;
    u8 pad6E[2];
} TexAnimSlotSoft;
typedef struct {
    s32 primary_list;
    F5_PTR_CELL(void) secondary_list;
} TexAnimMatPairStrong;
typedef struct {
    F5_PTR_CELL(TexAnimMatPairStrong) pair;
} TexAnimMatWrapStrong;
typedef struct {
    u8 pad0[0x10];
    u8 sub_node[0xC];
    F5_PTR_CELL(TexAnimMatWrapStrong) mat_wrap;
} TexAnimModelStrong;
typedef struct {
    F5_PTR_CELL(TexAnimModelStrong) models[16];
    u16 model_count;
    u16 tex_id;
    s32 u_fixed;
    s32 v_fixed;
    f32 u_phase;
    f32 v_phase;
    f32 u_speed;
    f32 v_speed;
    u8 pad5C[8];
    f32 alpha_phase;
    f32 alpha_speed;
    u8 base_alpha;
    u8 cur_alpha;
    u8 pad6E[2];
} TexAnimSlotStrong;
typedef struct {
    s32 tex_data;
    s32 tex_data_dup;
    u8 pad8[0x28];
    u32 flags;
} TexDesc;
typedef struct {
    u8 pad0[0x40];
    u16 model_count;
    u16 tex_id;
    s32 u_fixed;
    s32 v_fixed;
    f32 u_phase;
    f32 v_phase;
    f32 u_speed;
    f32 v_speed;
    s32 reserved5C;
    f32 scale_param;
    f32 alpha_phase;
    f32 alpha_speed;
    u8 base_alpha;
    u8 cur_alpha;
    u8 pad6E[2];
} TexAnimInitSlot;
typedef struct MatNode {
    F5_PTR_CELL(struct MatNode) next;
    u8 pad4[4];
    u32 mode_flags;
    u32 geo_flags;
    u8 pad10[0xC];
    u8 prim_alpha;
    u8 pad1D[3];
} MatNode;
typedef struct {
    F5_PTR_CELL(struct MatNode) primary_list;
    F5_PTR_CELL(struct MatNode) secondary_list;
} MatHolder;
typedef struct {
    F5_PTR_CELL(MatHolder) holder;
} MatWrap;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(MatWrap) mat_list;
} SubObj;
typedef struct {
    u8 pad0[0x10];
    SubObj root_sub;
} Obj;
typedef struct {
    F5_PTR_CELL(Obj) entries[16];
    u16 count;
    u8 pad42[0x2E];
} ObjList;
typedef struct {
    u8 pad0[0x40];
    u16 model_count;
    u16 tex_id;
    s32 u_fixed;
    s32 v_fixed;
    s32 u_phase_raw;
    f32 v_phase;
    s32 u_speed_raw;
    f32 v_speed;
    u8 pad5C[0x70 - 0x5C];
} TexAnimUpdateSlot;
typedef struct {
    u16 tex_slot;
    u16 inst_idx;
} TexMatEntry;
typedef struct {
    u8 pad0[0xC];
    u32 uv_cmd_ptr;
    u8 pad10[0x28 - 0x10];
} InstRec;
typedef struct TexAnimPrimMatNode {
    F5_PTR_CELL(struct TexAnimPrimMatNode) next;
    u8 pad4[0x18];
    u8 prim_alpha;
} TexAnimPrimMatNode;
typedef struct TexAnimPrimMatHead {
    F5_PTR_CELL(TexAnimPrimMatNode) head;
} TexAnimPrimMatHead;
typedef struct TexAnimPrimSubNode {
    u8 pad0[8];
    F5_PTR_CELL(struct TexAnimPrimSubNode) next;
    F5_PTR_CELL(TexAnimPrimMatHead) mat_head;
} TexAnimPrimSubNode;
typedef struct TexAnimEnvMatNode {
    F5_PTR_CELL(struct TexAnimEnvMatNode) next;
    u8 pad4[0x13];
    u8 env_alpha;
} TexAnimEnvMatNode;
typedef struct TexAnimEnvMatHead {
    F5_PTR_CELL(TexAnimEnvMatNode) head;
} TexAnimEnvMatHead;
typedef struct TexAnimEnvSubNode {
    u8 pad0[8];
    F5_PTR_CELL(struct TexAnimEnvSubNode) next;
    F5_PTR_CELL(TexAnimEnvMatHead) mat_head;
} TexAnimEnvSubNode;
typedef struct TexAnimFlagMatNode {
    F5_PTR_CELL(struct TexAnimFlagMatNode) next;
    u8 pad4[4];
    u32 mode_flags;
    u32 geo_flags;
} TexAnimFlagMatNode;
typedef struct TexAnimFlagMatHead {
    F5_PTR_CELL(TexAnimFlagMatNode) head;
} TexAnimFlagMatHead;
typedef struct TexAnimFlagSubNode {
    u8 pad0[8];
    F5_PTR_CELL(struct TexAnimFlagSubNode) next;
    F5_PTR_CELL(TexAnimFlagMatHead) items;
} TexAnimFlagSubNode;

extern ObjList g_tex_anim_slot1;
extern ObjList g_tex_anim_slot2;
extern F5_PTR_CELL(TexMatEntry) texmat_table;
extern F5_PTR_CELL(InstRec) inst_rec_tbl;
extern ObjList g_tex_anim_slots_m1[];

extern f32 float_fmod_wrap(f32, f32);
extern f32 sinf(f32);
extern u16 tex_desc_relay(s32, TexDesc *);
extern void mem_zero_dcache(void *, s32);
void tex_anim_node_set_prim_alpha(TexAnimPrimSubNode *node, s32 alpha, s32 recurse);
void tex_anim_mat_list_set_alpha(TexAnimEnvMatNode *mat_list, u8 alpha);
void tex_anim_node_set_env_alpha(TexAnimEnvSubNode *node, u8 alpha, s32 recurse);
void tex_anim_node_set_flags(TexAnimFlagSubNode *node, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr);

typedef union TexAnimSlotsUnion {
    TexAnimInitSlot init_slots[TEX_ANIM_SLOT_COUNT];
    ObjList slot0_objs;
    TexAnimUpdateSlot update_slots[TEX_ANIM_SLOT_COUNT];
    u8 raw_bytes[1];
} TexAnimSlotsUnion;

extern TexAnimSlotsUnion g_tex_anim_slots;

extern ObjList g_tex_anim_slot3;

void tex_anim_update_wave_soft(TexAnimSlotSoft *slot, f32 dt) {
    u8 alpha;
    s32 i;

    slot->u_phase += dt * slot->u_speed;
    if (slot->u_phase >= 1.0f) {
        slot->u_phase = float_fmod_wrap(slot->u_phase, 1.0f);
    }
    slot->u_fixed = (s32)(slot->u_phase * 1024.0f);

    slot->v_phase += dt * slot->v_speed;
    if (slot->v_phase > 1.0f) {
        slot->v_phase = float_fmod_wrap(slot->v_phase, 1.0f);
    }
    slot->v_fixed = (s32)(sinf(slot->v_phase * PI_F * 2.0f) * 80.0f);

    slot->alpha_phase += dt * slot->alpha_speed;
    if (slot->alpha_phase >= 1.0f) {
        slot->alpha_phase = float_fmod_wrap(slot->alpha_phase, 1.0f);
    }
    alpha = 200 - (u8)(sinf(slot->alpha_phase * PI_F) * 30.0f);
    if (alpha != slot->cur_alpha) {
        slot->cur_alpha = alpha;
        for (i = 0; i < 16; i++) {
            if (F5_PTR_GET(slot->models[i], TexAnimModelSoft) != NULL) {
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModelSoft)->mat_wrap, TexAnimMatWrapSoft)->pair, TexAnimMatPairSoft)->secondary_list, void) != NULL) {
                    tex_anim_mat_list_set_alpha(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModelSoft)->mat_wrap, TexAnimMatWrapSoft)->pair, TexAnimMatPairSoft)->secondary_list, TexAnimEnvMatNode), alpha);
                }
                tex_anim_node_set_env_alpha((TexAnimEnvSubNode *)&F5_PTR_GET(slot->models[i], TexAnimModelSoft)->sub_node, alpha, 1);
            }
        }
    }
}

void tex_anim_update_wave_strong(TexAnimSlotStrong *slot, f32 dt) {
    u8 alpha;
    s32 i;

    slot->v_phase += dt * slot->v_speed;
    if (slot->v_phase > 1.0f) {
        slot->v_phase = float_fmod_wrap(slot->v_phase, 1.0f);
    }
    slot->v_fixed = (s32)(sinf(slot->v_phase * PI_F * 2.0f) * 80.0f);

    slot->u_phase += dt * slot->u_speed;
    if (slot->u_phase >= 1.0f) {
        slot->u_phase = float_fmod_wrap(slot->u_phase, 1.0f);
    }
    slot->u_fixed = (s32)(slot->u_phase * 1024.0f);

    slot->alpha_phase += dt * slot->alpha_speed;
    if (slot->alpha_phase >= 1.0f) {
        slot->alpha_phase = float_fmod_wrap(slot->alpha_phase, 1.0f);
    }
    alpha = 255 - (u8)(sinf(slot->alpha_phase * PI_F) * 60.0f);
    if (alpha != slot->cur_alpha) {
        slot->cur_alpha = alpha;
        for (i = 0; i < 16; i++) {
            if (F5_PTR_GET(slot->models[i], TexAnimModelStrong) != NULL) {
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModelStrong)->mat_wrap, TexAnimMatWrapStrong)->pair, TexAnimMatPairStrong)->secondary_list, void) != NULL) {
                    tex_anim_mat_list_set_alpha(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModelStrong)->mat_wrap, TexAnimMatWrapStrong)->pair, TexAnimMatPairStrong)->secondary_list, TexAnimEnvMatNode), alpha);
                }
                tex_anim_node_set_env_alpha((TexAnimEnvSubNode *)&F5_PTR_GET(slot->models[i], TexAnimModelStrong)->sub_node, alpha, 1);
            }
        }
    }
}

static __inline__ void init_slot_a(TexAnimInitSlot *slot, f32 u_speed, f32 v_speed, f32 alpha_speed) {
    slot->v_fixed = 0;
    slot->u_fixed = 0;
    slot->cur_alpha = 0xFF;
    slot->u_speed = u_speed;
    slot->v_speed = v_speed;
    slot->alpha_speed = alpha_speed;
}

static __inline__ void init_slot_b(TexAnimInitSlot *slot) {
    slot->v_fixed = 0;
    slot->u_fixed = 0;
    slot->base_alpha = 0x80;
    slot->u_speed = 0.1f;
    slot->v_speed = 0.04f;
    slot->scale_param = 1.0f;
}

u16 tex_anim_register_tex(s32 tex_kind, TexDesc *tex_desc, u16 slot_id) {

    u16 tex_id;

    switch (slot_id - 1) {
    case TEX_ANIM_SLOT_WAVE_SOFT:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots.init_slots[0].base_alpha = 0x80;
        g_tex_anim_slots.init_slots[0].tex_id = tex_id;
        init_slot_a(&g_tex_anim_slots.init_slots[0], 0.1f, 0.2f, 0.5f);
        break;
    case TEX_ANIM_SLOT_WAVE_STRONG:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots.init_slots[1].tex_id = tex_id;
        init_slot_a(&g_tex_anim_slots.init_slots[1], 0.4f, 0.2f, 1.0f);
        break;
    case TEX_ANIM_SLOT_SCROLL_A:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots.init_slots[2].tex_id = tex_id;
        init_slot_b(&g_tex_anim_slots.init_slots[2]);
        break;
    case TEX_ANIM_SLOT_SCROLL_B:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots.init_slots[3].tex_id = tex_id;
        init_slot_b(&g_tex_anim_slots.init_slots[3]);
        break;
    default:
        tex_id = INVALID_IDX_U16;
        break;
    }
    return tex_id;
}

static inline void list_add(ObjList *list, Obj *obj) {
    if (list->count < 16) {
        s32 i;
        for (i = 0; i < 16; i++) {
            if (F5_PTR_GET(list->entries[i], Obj) == NULL) {
                F5_PTR_SET(list->entries[i], Obj, obj);
                list->count++;
                return;
            }
        }
    }
}

static inline void matlist_set_flag(MatNode *mat, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    do {
        mat->mode_flags = (mat->mode_flags & ~mode_clr) | mode_set;
        mat->geo_flags = (mat->geo_flags & ~geo_clr) | geo_set;
        mat = F5_PTR_GET(mat->next, struct MatNode);
    } while (mat != NULL);
}

static inline void subobj_set_flag(SubObj *sub, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    if (sub != NULL) {
        MatNode *mat = (MatNode *)F5_PTR_GET(F5_PTR_GET(sub->mat_list, MatWrap)->holder, MatHolder);
        if (mat != NULL) {
            matlist_set_flag(mat, mode_set, mode_clr, geo_set, geo_clr);
        }
        if (F5_PTR_GET(sub->next, void) != NULL) {
            tex_anim_node_set_flags(F5_PTR_GET(sub->next, TexAnimFlagSubNode), mode_set, mode_clr, geo_set, geo_clr);
        }
    }
}

static inline void subobj_set_alpha(SubObj *sub, s32 alpha) {
    if (sub != NULL) {
        MatNode *mat = (MatNode *)F5_PTR_GET(F5_PTR_GET(sub->mat_list, MatWrap)->holder, MatHolder);
        while (mat != NULL) {
            mat->prim_alpha = alpha;
            mat = F5_PTR_GET(mat->next, struct MatNode);
        }
        if (F5_PTR_GET(sub->next, void) != NULL) {
            tex_anim_node_set_prim_alpha(F5_PTR_GET(sub->next, TexAnimPrimSubNode), alpha, 1);
        }
    }
}

static inline void obj_set_mat(Obj *obj, u32 mode) {
    MatNode *mat = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(obj->root_sub.mat_list, MatWrap)->holder, MatHolder)->secondary_list, struct MatNode);
    while (mat != NULL) {
        u32 mode_bits = mode << TEX_ANIM_MODE_SHIFT;
        mat->mode_flags = (mat->mode_flags & ~TEX_ANIM_MODE_MASK) | mode_bits;
        mat->geo_flags |= TEX_ANIM_GEO_ANIM_SCROLL;
        mat = F5_PTR_GET(mat->next, struct MatNode);
    }
}

void tex_anim_attach_model(s32 unused_arg, Obj *model, u16 slot_id) {

    s32 i;

    switch (slot_id - 1) {
        case TEX_ANIM_SLOT_WAVE_SOFT:
            list_add(&g_tex_anim_slots.slot0_objs, model);
            obj_set_mat(model, TEX_ANIM_MODE_WATER);
            subobj_set_flag(&model->root_sub, 0, 0, TEX_ANIM_GEO_ANIM_SCROLL, 0);
            subobj_set_alpha(&model->root_sub, 0x80);
            break;
        case TEX_ANIM_SLOT_WAVE_STRONG:
            list_add(&g_tex_anim_slot1, model);
            obj_set_mat(model, TEX_ANIM_MODE_WATER);
            subobj_set_flag(&model->root_sub, 0, 0, TEX_ANIM_GEO_ANIM_SCROLL, 0);
            subobj_set_alpha(&model->root_sub, 0xC0);
            break;
        case TEX_ANIM_SLOT_SCROLL_A:
            list_add(&g_tex_anim_slot2, model);
            obj_set_mat(model, TEX_ANIM_MODE_WATER);
            subobj_set_flag(&model->root_sub, 0, 0, TEX_ANIM_GEO_ANIM_SCROLL, 0);
            subobj_set_alpha(&model->root_sub, 0x80);
            break;
        case TEX_ANIM_SLOT_SCROLL_B:
            list_add(&g_tex_anim_slot3, model);
            obj_set_mat(model, TEX_ANIM_MODE_WATER);
            subobj_set_flag(&model->root_sub, 0, 0, TEX_ANIM_GEO_ANIM_SCROLL, 0);
            subobj_set_alpha(&model->root_sub, 0x80);
            {
                F5_PTR_CELL(Obj) *entry = g_tex_anim_slot3.entries;
                for (i = 0; i < 16; i++, entry++) {
                    if (F5_PTR_GET(*entry, Obj) != NULL) {
                        MatNode *sec_list = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(*entry, Obj)->root_sub.mat_list, MatWrap)->holder, MatHolder)->secondary_list, struct MatNode);
                        if (sec_list != NULL) {
                            tex_anim_mat_list_set_alpha((TexAnimEnvMatNode *)sec_list, 0x80);
                        }
                        tex_anim_node_set_env_alpha((TexAnimEnvSubNode *)&F5_PTR_GET(*entry, Obj)->root_sub, 0x80, 1);
                    }
                }
            }
            break;
    }
}

static __inline__ void scroll_slot(TexAnimUpdateSlot *slot, f32 dt) {
    slot->v_phase += dt * slot->v_speed;
    if (slot->v_phase >= 1.0f) {
        slot->v_phase = float_fmod_wrap(slot->v_phase, 1.0f);
    }
    slot->v_fixed = (s32)(slot->v_phase * 1024.0f);
}

void tex_anim_update_all(f32 dt) {

    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_tex_anim_slots.update_slots[i].tex_id != 0 && g_tex_anim_slots.update_slots[i].model_count != 0) {
            InstRec *inst = &F5_PTR_GET(inst_rec_tbl, InstRec)[F5_PTR_GET(texmat_table, TexMatEntry)[g_tex_anim_slots.update_slots[i].tex_id].inst_idx];
            if (inst->uv_cmd_ptr != 0) {
                switch (i) {
                case TEX_ANIM_SLOT_WAVE_SOFT:
                    tex_anim_update_wave_soft((TexAnimSlotSoft *)&g_tex_anim_slots.update_slots[0], dt);
                    break;
                case TEX_ANIM_SLOT_WAVE_STRONG:
                    tex_anim_update_wave_strong((TexAnimSlotStrong *)&g_tex_anim_slots.update_slots[1], dt);
                    break;
                case TEX_ANIM_SLOT_SCROLL_A:
                    scroll_slot(&g_tex_anim_slots.update_slots[2], dt);
                    break;
                case TEX_ANIM_SLOT_SCROLL_B:
                    scroll_slot(&g_tex_anim_slots.update_slots[3], dt);
                    break;
                default:
                    return;
                }
                *F5_PTR(u32, inst->uv_cmd_ptr) = (*F5_PTR(u32, inst->uv_cmd_ptr) & TEX_ANIM_UV_U_CLEAR_MASK) | ((g_tex_anim_slots.update_slots[i].u_fixed & TEX_ANIM_UV_COORD_MASK) << TEX_ANIM_UV_U_SHIFT);
                *F5_PTR(u32, inst->uv_cmd_ptr) = (*F5_PTR(u32, inst->uv_cmd_ptr) & TEX_ANIM_UV_V_CLEAR_MASK) | (g_tex_anim_slots.update_slots[i].v_fixed & TEX_ANIM_UV_COORD_MASK);
            }
        }
    }
}

void tex_anim_get_slot0_uv(f32 *out_u, f32 *out_v) {
    *out_u = g_tex_anim_slots.init_slots[0].u_phase;
    *out_v = g_tex_anim_slots.init_slots[0].v_phase;
}

void tex_anim_set_slot3_alpha(u8 alpha) {

    F5_PTR_CELL(Obj) *entry;
    TexAnimEnvMatNode *sec_list;
    Obj *model;
    s32 remaining;

    entry = g_tex_anim_slot3.entries;
    remaining = 15;
    do {
        model = F5_PTR_GET(*entry, Obj);
        if (model != NULL) {
            sec_list = (TexAnimEnvMatNode *)F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(model->root_sub.mat_list, MatWrap)->holder, MatHolder)->secondary_list, struct MatNode);
            if (sec_list != NULL) {
                tex_anim_mat_list_set_alpha(sec_list, alpha);
            }
            tex_anim_node_set_env_alpha((TexAnimEnvSubNode *)&F5_PTR_GET(*entry, Obj)->root_sub, alpha, 1);
        }
        remaining -= 1;
        entry += 1;
    } while (remaining >= 0);
}

void tex_anim_node_set_prim_alpha(TexAnimPrimSubNode *node, s32 alpha, s32 recurse) {
    u8 alpha_u8 = (u8)alpha;
    TexAnimPrimMatNode *cur;
    if (node != NULL) {
        for (cur = F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimPrimMatHead)->head, TexAnimPrimMatNode); cur != NULL; cur = F5_PTR_GET(cur->next, struct TexAnimPrimMatNode)) {
            cur->prim_alpha = alpha_u8;
        }
        if (F5_PTR_GET(node->next, struct TexAnimPrimSubNode) != NULL && recurse != 0) {
            tex_anim_node_set_prim_alpha(F5_PTR_GET(node->next, struct TexAnimPrimSubNode), alpha_u8, recurse);
        }
    }
}

void tex_anim_mat_list_set_alpha(TexAnimEnvMatNode *mat_list, u8 alpha) {
    TexAnimEnvMatNode *cur;

    cur = mat_list;
    if (cur != NULL) {
        do {
            cur->env_alpha = alpha;
            cur = F5_PTR_GET(cur->next, struct TexAnimEnvMatNode);
        } while (cur != NULL);
    }
}

void tex_anim_node_set_env_alpha(TexAnimEnvSubNode *node, u8 alpha, s32 recurse) {
    TexAnimEnvMatNode *cur;
    if (node != NULL) {
        for (cur = F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimEnvMatHead)->head, TexAnimEnvMatNode); cur != NULL; cur = F5_PTR_GET(cur->next, struct TexAnimEnvMatNode)) {
            cur->env_alpha = alpha;
        }
        if (F5_PTR_GET(node->next, struct TexAnimEnvSubNode) != NULL && recurse != 0) {
            tex_anim_node_set_env_alpha(F5_PTR_GET(node->next, struct TexAnimEnvSubNode), alpha, recurse);
        }
    }
}

void tex_anim_node_set_flags(TexAnimFlagSubNode *node, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    TexAnimFlagMatNode *mat;

    if (node != NULL) {
        if (F5_PTR_GET(F5_PTR_GET(node->items, TexAnimFlagMatHead)->head, TexAnimFlagMatNode) != NULL) {
            mat = F5_PTR_GET(F5_PTR_GET(node->items, TexAnimFlagMatHead)->head, TexAnimFlagMatNode);
            do {
                mat->mode_flags = (mat->mode_flags & ~mode_clr) | mode_set;
                mat->geo_flags = (mat->geo_flags & ~geo_clr) | geo_set;
                mat = F5_PTR_GET(mat->next, struct TexAnimFlagMatNode);
            } while (mat != NULL);
        }
        if (F5_PTR_GET(node->next, struct TexAnimFlagSubNode) != NULL) {
            tex_anim_node_set_flags(F5_PTR_GET(node->next, struct TexAnimFlagSubNode), mode_set, mode_clr, geo_set, geo_clr);
        }
    }
}

void tex_anim_init(void) {

    mem_zero_dcache(g_tex_anim_slots.raw_bytes, TEX_ANIM_SLOTS_BYTE_SIZE);
}

void tex_anim_reset(void) {

    mem_zero_dcache(g_tex_anim_slots.raw_bytes, TEX_ANIM_SLOTS_BYTE_SIZE);
}

void tex_anim_shutdown_noop(void) {
}

void tex_anim_detach_model(s32 unused_arg, Obj *model, u16 slot_id) {
    ObjList *slot;
    F5_PTR_CELL(Obj) *entry;
    s32 idx;

    slot = &g_tex_anim_slots_m1[slot_id];
    if (slot->count != 0) {
        idx = 0;
        entry = slot->entries;
        do {
            idx += 1;
            if (F5_PTR_GET(*entry, Obj) == model) {
                F5_PTR_SET(*entry, Obj, NULL);
                slot->count = (u16)(slot->count - 1);
                return;
            }
            entry += 1;
        } while (idx < TEX_ANIM_MAX_MODELS);
    }
}
