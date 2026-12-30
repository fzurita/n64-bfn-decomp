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

typedef struct TexAnimMatNode {
    F5_PTR_CELL(struct TexAnimMatNode) next;
    F5_PTR_CELL(struct TexAnimMatNode) secondary_list;
    u32 mode_flags;
    u32 geo_flags;
    u8 pad_10[7];
    u8 env_alpha;
    u8 pad_18[4];
    u8 prim_alpha;
} TexAnimMatNode;
typedef struct TexAnimMatHead {
    F5_PTR_CELL(TexAnimMatNode) head;
} TexAnimMatHead;
typedef struct TexAnimSubNode {
    u8 pad_00[8];
    F5_PTR_CELL(struct TexAnimSubNode) next;
    F5_PTR_CELL(TexAnimMatHead) mat_head;
} TexAnimSubNode;
typedef struct TexAnimModel {
    u8 pad_00[0x10];
    TexAnimSubNode root_sub;
} TexAnimModel;
typedef struct {
    F5_PTR_CELL(TexAnimModel) models[16];
    u16 model_count;
    u16 tex_id;
    s32 u_fixed;
    s32 v_fixed;
    f32 u_phase;
    f32 v_phase;
    f32 u_speed;
    f32 v_speed;
    s32 reserved_5c;
    f32 scale_param;
    f32 alpha_phase;
    f32 alpha_speed;
    u8 base_alpha;
    u8 cur_alpha;
} TexAnimSlotData;
typedef struct {
    s32 tex_data;
    s32 tex_data_dup;
    u8 pad_08[0x28];
    u32 flags;
} TexDesc;
typedef struct {
    u16 tex_slot;
    u16 inst_idx;
} TexMatEntry;
typedef struct {
    u8 pad_00[0xC];
    u32 uv_cmd_ptr;
    u8 pad_10[0x28 - 0x10];
} InstRec;

extern TexAnimSlotData g_tex_anim_slot1;
extern TexAnimSlotData g_tex_anim_slot2;
extern F5_PTR_CELL(TexMatEntry) texmat_table;
extern F5_PTR_CELL(InstRec) inst_rec_tbl;
extern TexAnimSlotData g_tex_anim_slots_m1[];

extern f32 float_fmod_wrap(f32, f32);
extern f32 sinf(f32);
extern u16 tex_desc_relay(s32, TexDesc *);
extern void mem_zero_dcache(void *, s32);
void tex_anim_node_set_prim_alpha(TexAnimSubNode *node, s32 alpha, s32 recurse);
void tex_anim_mat_list_set_alpha(TexAnimMatNode *mat_list, u8 alpha);
void tex_anim_node_set_env_alpha(TexAnimSubNode *node, u8 alpha, s32 recurse);
void tex_anim_node_set_flags(TexAnimSubNode *node, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr);

extern TexAnimSlotData g_tex_anim_slots[TEX_ANIM_SLOT_COUNT];

extern TexAnimSlotData g_tex_anim_slot3;

void tex_anim_update_wave_soft(TexAnimSlotData *slot, f32 dt) {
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
            if (F5_PTR_GET(slot->models[i], TexAnimModel) != NULL) {
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, TexAnimMatNode) != NULL) {
                    tex_anim_mat_list_set_alpha(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, TexAnimMatNode), alpha);
                }
                tex_anim_node_set_env_alpha(&F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub, alpha, 1);
            }
        }
    }
}

void tex_anim_update_wave_strong(TexAnimSlotData *slot, f32 dt) {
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
            if (F5_PTR_GET(slot->models[i], TexAnimModel) != NULL) {
                if (F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, TexAnimMatNode) != NULL) {
                    tex_anim_mat_list_set_alpha(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, TexAnimMatNode), alpha);
                }
                tex_anim_node_set_env_alpha(&F5_PTR_GET(slot->models[i], TexAnimModel)->root_sub, alpha, 1);
            }
        }
    }
}

static __inline__ void init_slot_a(TexAnimSlotData *slot, f32 u_speed, f32 v_speed, f32 alpha_speed) {
    slot->v_fixed = 0;
    slot->u_fixed = 0;
    slot->cur_alpha = 0xFF;
    slot->u_speed = u_speed;
    slot->v_speed = v_speed;
    slot->alpha_speed = alpha_speed;
}

static __inline__ void init_slot_b(TexAnimSlotData *slot) {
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
        g_tex_anim_slots[0].base_alpha = 0x80;
        g_tex_anim_slots[0].tex_id = tex_id;
        init_slot_a(&g_tex_anim_slots[0], 0.1f, 0.2f, 0.5f);
        break;
    case TEX_ANIM_SLOT_WAVE_STRONG:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots[1].tex_id = tex_id;
        init_slot_a(&g_tex_anim_slots[1], 0.4f, 0.2f, 1.0f);
        break;
    case TEX_ANIM_SLOT_SCROLL_A:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots[2].tex_id = tex_id;
        init_slot_b(&g_tex_anim_slots[2]);
        break;
    case TEX_ANIM_SLOT_SCROLL_B:
        tex_desc->flags |= F5_TEX_FLAG_ALPHA_BLEND;
        tex_desc->tex_data_dup = tex_desc->tex_data;
        tex_id = tex_desc_relay(tex_kind, tex_desc);
        g_tex_anim_slots[3].tex_id = tex_id;
        init_slot_b(&g_tex_anim_slots[3]);
        break;
    default:
        tex_id = INVALID_IDX_U16;
        break;
    }
    return tex_id;
}

static inline void list_add(TexAnimSlotData *list, TexAnimModel *obj) {
    if (list->model_count < 16) {
        s32 i;
        for (i = 0; i < 16; i++) {
            if (F5_PTR_GET(list->models[i], TexAnimModel) == NULL) {
                F5_PTR_SET(list->models[i], TexAnimModel, obj);
                list->model_count++;
                return;
            }
        }
    }
}

static inline void matlist_set_flag(TexAnimMatNode *mat, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    do {
        mat->mode_flags = (mat->mode_flags & ~mode_clr) | mode_set;
        mat->geo_flags = (mat->geo_flags & ~geo_clr) | geo_set;
        mat = F5_PTR_GET(mat->next, struct TexAnimMatNode);
    } while (mat != NULL);
}

static inline void subobj_set_flag(TexAnimSubNode *sub, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    if (sub != NULL) {
        TexAnimMatNode *mat = F5_PTR_GET(F5_PTR_GET(sub->mat_head, TexAnimMatHead)->head, TexAnimMatNode);
        if (mat != NULL) {
            matlist_set_flag(mat, mode_set, mode_clr, geo_set, geo_clr);
        }
        if (F5_PTR_GET(sub->next, struct TexAnimSubNode) != NULL) {
            tex_anim_node_set_flags(F5_PTR_GET(sub->next, struct TexAnimSubNode), mode_set, mode_clr, geo_set, geo_clr);
        }
    }
}

static inline void subobj_set_alpha(TexAnimSubNode *sub, s32 alpha) {
    if (sub != NULL) {
        TexAnimMatNode *mat = F5_PTR_GET(F5_PTR_GET(sub->mat_head, TexAnimMatHead)->head, TexAnimMatNode);
        while (mat != NULL) {
            mat->prim_alpha = alpha;
            mat = F5_PTR_GET(mat->next, struct TexAnimMatNode);
        }
        if (F5_PTR_GET(sub->next, struct TexAnimSubNode) != NULL) {
            tex_anim_node_set_prim_alpha(F5_PTR_GET(sub->next, struct TexAnimSubNode), alpha, 1);
        }
    }
}

static inline void obj_set_mat(TexAnimModel *obj, u32 mode) {
    TexAnimMatNode *mat = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(obj->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, struct TexAnimMatNode);
    while (mat != NULL) {
        u32 mode_bits = mode << TEX_ANIM_MODE_SHIFT;
        mat->mode_flags = (mat->mode_flags & ~TEX_ANIM_MODE_MASK) | mode_bits;
        mat->geo_flags |= TEX_ANIM_GEO_ANIM_SCROLL;
        mat = F5_PTR_GET(mat->next, struct TexAnimMatNode);
    }
}

void tex_anim_attach_model(s32 unused_arg, TexAnimModel *model, u16 slot_id) {

    s32 i;

    switch (slot_id - 1) {
        case TEX_ANIM_SLOT_WAVE_SOFT:
            list_add(&g_tex_anim_slots[0], model);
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
                F5_PTR_CELL(TexAnimModel) *entry = g_tex_anim_slot3.models;
                for (i = 0; i < 16; i++, entry++) {
                    if (F5_PTR_GET(*entry, TexAnimModel) != NULL) {
                        TexAnimMatNode *sec_list = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(*entry, TexAnimModel)->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, struct TexAnimMatNode);
                        if (sec_list != NULL) {
                            tex_anim_mat_list_set_alpha(sec_list, 0x80);
                        }
                        tex_anim_node_set_env_alpha(&F5_PTR_GET(*entry, TexAnimModel)->root_sub, 0x80, 1);
                    }
                }
            }
            break;
    }
}

static __inline__ void scroll_slot(TexAnimSlotData *slot, f32 dt) {
    slot->v_phase += dt * slot->v_speed;
    if (slot->v_phase >= 1.0f) {
        slot->v_phase = float_fmod_wrap(slot->v_phase, 1.0f);
    }
    slot->v_fixed = (s32)(slot->v_phase * 1024.0f);
}

void tex_anim_update_all(f32 dt) {

    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_tex_anim_slots[i].tex_id != 0 && g_tex_anim_slots[i].model_count != 0) {
            InstRec *inst = &F5_PTR_GET(inst_rec_tbl, InstRec)[F5_PTR_GET(texmat_table, TexMatEntry)[g_tex_anim_slots[i].tex_id].inst_idx];
            if (inst->uv_cmd_ptr != 0) {
                switch (i) {
                case TEX_ANIM_SLOT_WAVE_SOFT:
                    tex_anim_update_wave_soft(&g_tex_anim_slots[0], dt);
                    break;
                case TEX_ANIM_SLOT_WAVE_STRONG:
                    tex_anim_update_wave_strong(&g_tex_anim_slots[1], dt);
                    break;
                case TEX_ANIM_SLOT_SCROLL_A:
                    scroll_slot(&g_tex_anim_slots[2], dt);
                    break;
                case TEX_ANIM_SLOT_SCROLL_B:
                    scroll_slot(&g_tex_anim_slots[3], dt);
                    break;
                default:
                    return;
                }
                *F5_PTR(u32, inst->uv_cmd_ptr) = (*F5_PTR(u32, inst->uv_cmd_ptr) & TEX_ANIM_UV_U_CLEAR_MASK) | ((g_tex_anim_slots[i].u_fixed & TEX_ANIM_UV_COORD_MASK) << TEX_ANIM_UV_U_SHIFT);
                *F5_PTR(u32, inst->uv_cmd_ptr) = (*F5_PTR(u32, inst->uv_cmd_ptr) & TEX_ANIM_UV_V_CLEAR_MASK) | (g_tex_anim_slots[i].v_fixed & TEX_ANIM_UV_COORD_MASK);
            }
        }
    }
}

void tex_anim_get_slot0_uv(f32 *out_u, f32 *out_v) {
    *out_u = g_tex_anim_slots[0].u_phase;
    *out_v = g_tex_anim_slots[0].v_phase;
}

void tex_anim_set_slot3_alpha(u8 alpha) {

    F5_PTR_CELL(TexAnimModel) *entry;
    TexAnimMatNode *sec_list;
    TexAnimModel *model;
    s32 remaining;

    entry = g_tex_anim_slot3.models;
    remaining = 15;
    do {
        model = F5_PTR_GET(*entry, TexAnimModel);
        if (model != NULL) {
            sec_list = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(model->root_sub.mat_head, TexAnimMatHead)->head, TexAnimMatNode)->secondary_list, struct TexAnimMatNode);
            if (sec_list != NULL) {
                tex_anim_mat_list_set_alpha(sec_list, alpha);
            }
            tex_anim_node_set_env_alpha(&F5_PTR_GET(*entry, TexAnimModel)->root_sub, alpha, 1);
        }
        remaining -= 1;
        entry += 1;
    } while (remaining >= 0);
}

void tex_anim_node_set_prim_alpha(TexAnimSubNode *node, s32 alpha, s32 recurse) {
    u8 alpha_u8 = (u8)alpha;
    TexAnimMatNode *cur;
    if (node != NULL) {
        for (cur = F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimMatHead)->head, TexAnimMatNode); cur != NULL; cur = F5_PTR_GET(cur->next, struct TexAnimMatNode)) {
            cur->prim_alpha = alpha_u8;
        }
        if (F5_PTR_GET(node->next, struct TexAnimSubNode) != NULL && recurse != 0) {
            tex_anim_node_set_prim_alpha(F5_PTR_GET(node->next, struct TexAnimSubNode), alpha_u8, recurse);
        }
    }
}

void tex_anim_mat_list_set_alpha(TexAnimMatNode *mat_list, u8 alpha) {
    TexAnimMatNode *cur;

    cur = mat_list;
    if (cur != NULL) {
        do {
            cur->env_alpha = alpha;
            cur = F5_PTR_GET(cur->next, struct TexAnimMatNode);
        } while (cur != NULL);
    }
}

void tex_anim_node_set_env_alpha(TexAnimSubNode *node, u8 alpha, s32 recurse) {
    TexAnimMatNode *cur;
    if (node != NULL) {
        for (cur = F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimMatHead)->head, TexAnimMatNode); cur != NULL; cur = F5_PTR_GET(cur->next, struct TexAnimMatNode)) {
            cur->env_alpha = alpha;
        }
        if (F5_PTR_GET(node->next, struct TexAnimSubNode) != NULL && recurse != 0) {
            tex_anim_node_set_env_alpha(F5_PTR_GET(node->next, struct TexAnimSubNode), alpha, recurse);
        }
    }
}

void tex_anim_node_set_flags(TexAnimSubNode *node, u32 mode_set, u32 mode_clr, u32 geo_set, u32 geo_clr) {
    TexAnimMatNode *mat;

    if (node != NULL) {
        if (F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimMatHead)->head, TexAnimMatNode) != NULL) {
            mat = F5_PTR_GET(F5_PTR_GET(node->mat_head, TexAnimMatHead)->head, TexAnimMatNode);
            do {
                mat->mode_flags = (mat->mode_flags & ~mode_clr) | mode_set;
                mat->geo_flags = (mat->geo_flags & ~geo_clr) | geo_set;
                mat = F5_PTR_GET(mat->next, struct TexAnimMatNode);
            } while (mat != NULL);
        }
        if (F5_PTR_GET(node->next, struct TexAnimSubNode) != NULL) {
            tex_anim_node_set_flags(F5_PTR_GET(node->next, struct TexAnimSubNode), mode_set, mode_clr, geo_set, geo_clr);
        }
    }
}

void tex_anim_init(void) {

    mem_zero_dcache(g_tex_anim_slots, TEX_ANIM_SLOTS_BYTE_SIZE);
}

void tex_anim_reset(void) {

    mem_zero_dcache(g_tex_anim_slots, TEX_ANIM_SLOTS_BYTE_SIZE);
}

void tex_anim_shutdown_noop(void) {
}

void tex_anim_detach_model(s32 unused_arg, TexAnimModel *model, u16 slot_id) {
    TexAnimSlotData *slot;
    F5_PTR_CELL(TexAnimModel) *entry;
    s32 idx;

    slot = &g_tex_anim_slots_m1[slot_id];
    if (slot->model_count != 0) {
        idx = 0;
        entry = slot->models;
        do {
            idx += 1;
            if (F5_PTR_GET(*entry, TexAnimModel) == model) {
                F5_PTR_SET(*entry, TexAnimModel, NULL);
                slot->model_count = (u16)(slot->model_count - 1);
                return;
            }
            entry += 1;
        } while (idx < TEX_ANIM_MAX_MODELS);
    }
}
