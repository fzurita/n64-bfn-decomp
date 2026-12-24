/* Merged Pure-C TU: overlay/fx/craft_lighting (4 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad[0x3D];
} RgbPad;
typedef struct {
    u8 pad0[0x12];
    u16 numCells;
} SectorLightHeader;
typedef struct {
    u8 pad0[0x5];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 padB[0x39];
} SectorLightCell;
typedef struct {
    F5_PTR_CELL(SectorLightHeader) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(SectorLightCell) cells;
} WorldSectorLights;
typedef struct CraftLight {
    F5_PTR_CELL(struct CraftLight) next;
    u8 type;
    u8 pad5[0x3];
    Vec3f pos;
    Vec3f dir;
    f32 r;
    f32 g;
    f32 b;
    f32 radius;
    f32 angle;
    u8 pad34[0x1C];
} CraftLight;
typedef struct CraftLightMesh {
    F5_PTR_CELL(struct CraftLightMesh) next;
    u8 pad4[0x4];
    u32 flags8;
    u32 flagsC;
    F5_PTR_CELL(CraftLight *) lightPtr;
} CraftLightMesh;
typedef struct CraftLightNode {
    F5_PTR_CELL(struct CraftLightNode) next;
    u8 pad4[0x4];
    F5_PTR_CELL(void) child;
    F5_PTR_CELL(CraftLightMesh *) meshHead;
} CraftLightNode;
typedef struct {
    u8 pad0[0xE];
    u16 cellIdx;
    CraftLightNode root;
} CraftLightModel;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(CraftLightModel) model;
    u8 pad34[0x13C];
    CraftLight lights[5];
} CraftLightEntity;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftLightEntity) ent;
} CraftLightSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(CraftLightSlot) subs[2];
} CraftLightMgr;
typedef struct {
    u8 pad0[0x34];
    Vec3f sunDir;
} TerrainSunState;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
} RgbU8;
typedef struct {
    u8 pad0[0xE];
    u16 vis_id;
} CraftVisModel;
typedef struct {
    u8 pad0[0x30];
    F5_PTR_CELL(CraftVisModel) node;
    u8 pad34[0x130];
    Vec3f col;      /* 0x164 */
    u8 pad170[0x20];
    Vec3f col3;     /* 0x190 */
    u8 pad19C[0x44];
    Vec3f col2;     /* 0x1E0 */
} CraftAmbientState;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(CraftAmbientState) craft;
} CraftAmbientSlot;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(CraftAmbientSlot) objs[1];
} CraftAmbientMgr;
typedef struct {
    u8 pad0[0x12];
    u16 count;
} SectorAmbientHdr;
typedef struct {
    u8 pad0[5];
    u8 r0;
    u8 g0;
    u8 b0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 padB[0x39];
} SectorAmbientCell;
typedef struct {
    F5_PTR_CELL(SectorAmbientHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(SectorAmbientCell) entries;
} SectorAmbientWorld;
typedef struct {
    u8 pad0[4];
    u32 flags;
} GameLightFlags;
typedef struct {
    u8 pad0[0x450];
    u8 r;
    u8 g;
    u8 b;
} EnvDefaultLight;
typedef struct ModelLightMat {
    F5_PTR_CELL(struct ModelLightMat) next;
    s32 pad4;
    s32 flags8;
    s32 flagsC;
    F5_PTR_CELL(void *) light_ptr;
} ModelLightMat;
typedef struct ModelLightNode {
    F5_PTR_CELL(struct ModelLightNode) next;
    s32 pad4;
    F5_PTR_CELL(struct ModelLightNode) child;
    F5_PTR_CELL(ModelLightMat *) mats;
} ModelLightNode;
typedef struct {
    u8 pad0[5];
    u8 r1, g1, b1;
    u8 r2, g2, b2;
    u8 padB[0x44 - 0xB];
} SectorLitCell;
typedef struct {
    u8 pad0[0x12];
    u16 count;
} SectorLitHdr;
typedef struct {
    F5_PTR_CELL(SectorLitHdr) hdr;
    u8 pad4[0xC];
    F5_PTR_CELL(SectorLitCell) entries;
} SectorLitWorld;
typedef struct {
    u8 pad0[0x450];
    u8 r, g, b;
} EnvFallbackRgb;

extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern u32 g_game_state_flags;
extern F5_PTR_CELL(TerrainSunState) g_terrain_state;
extern f32 k_level_craft_ambient_scale[];
extern GameLightFlags g_game_ctx;

extern f32 vec3_normalize(Vec3f *);
extern void craft_update_point_lights(f32);
void model_set_light_list_recursive(ModelLightNode *model, void *light_list);

typedef union EnvLightingStateUnion {
    u8 raw_bytes[1];
    EnvDefaultLight default_light;
    EnvFallbackRgb fallback_rgb;
} EnvLightingStateUnion;
extern EnvLightingStateUnion g_env_lighting_state;

extern u32 g_mission_flags;
extern F5Ptr32 g_world_sector;

static inline u8 scale_u8(u8 val, f32 scale) {
    f32 f = (f32)val;
    f *= scale;
    if (f > 255.0f) {
        f = 255.0f;
    }
    return (u8)(u32)f;
}

static inline void set_model_lights(CraftLightNode *node, CraftLight *amb) {

    while (node != NULL) {
        CraftLightMesh *mesh = F5_PTR_LOAD(F5_PTR_GET(node->meshHead, CraftLightMesh *), CraftLightMesh);
        if (mesh != NULL) {
            u32 envFlag = g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR;
            do {
                mesh->flags8 &= ~0x00100000;
                mesh->flagsC |= 0x800;
                if (envFlag) {
                    mesh->flagsC |= 0x4;
                }
                mesh->flagsC &= ~1;
                if (F5_PTR_GET(mesh->lightPtr, CraftLight *) != NULL) {
                    F5_PTR_STORE(F5_PTR_GET(mesh->lightPtr, CraftLight *), CraftLight, amb);
                } else {
                    F5_PTR_SET(mesh->lightPtr, CraftLight *, (CraftLight **)amb);
                }
                mesh = F5_PTR_GET(mesh->next, struct CraftLightMesh);
            } while (mesh != NULL);
        }
        if (F5_PTR_GET(node->child, void) != NULL) {
            model_set_light_list_recursive(F5_PTR_GET(node->child, void), amb);
        }
        node = F5_PTR_GET(node->next, struct CraftLightNode);
    }
}

static inline void vec3_set(Vec3f *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void rgb_set(RgbPad *dst, s32 r, s32 g, s32 b) {
    dst->r = (r > 255) ? 255 : r;
    dst->g = (g > 255) ? 255 : g;
    dst->b = (b > 255) ? 255 : b;
}

static inline void cell_get_color(u16 cellIdx, RgbPad *dst) {

    if (cellIdx >= F5_PTR_GET(F5_PTR(WorldSectorLights, g_world_sector)->hdr, SectorLightHeader)->numCells) {
        dst->r = g_env_lighting_state.raw_bytes[0x450];
        dst->g = g_env_lighting_state.raw_bytes[0x451];
        dst->b = g_env_lighting_state.raw_bytes[0x452];
    } else {
        SectorLightCell *c = &F5_PTR_GET(F5_PTR(WorldSectorLights, g_world_sector)->cells, SectorLightCell)[cellIdx];
        s32 r = c->r0 + c->r1;
        s32 g = c->g0 + c->g1;
        s32 b = c->b0 + c->b1;
        if (r > 255) {
            r = 255;
        }
        if (g > 255) {
            g = 255;
        }
        if (b > 255) {
            b = 255;
        }
        rgb_set(dst, r, g, b);
    }
}

void craft_lighting_init(CraftLightMgr *light, s32 idx) {
    RgbPad rgb;
    CraftLightEntity *ent = F5_PTR_GET(F5_PTR_GET(light->subs[idx], CraftLightSlot)->ent, CraftLightEntity);
    CraftLightModel *model = F5_PTR_GET(ent->model, CraftLightModel);
    CraftLightNode *node;
    CraftLight *amb;
    CraftLight *dir;
    s32 i;

    node = &model->root;

    if (g_is_indoor_sector_level != 0) {
        cell_get_color(model->cellIdx, &rgb);
    } else if (g_has_heightmap_terrain == 0) {
        rgb.r = 0x40;
        rgb.g = 0x40;
        rgb.b = 0x40;
    } else {
        rgb.r = (u8)(u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
        rgb.g = (u8)(u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
        rgb.b = (u8)(u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
    }

    if (g_game_state_flags & GAME_OPT_CHEAT_PINK_SHIPS) {
        rgb.g = scale_u8(rgb.r, 0.50612247f);
        rgb.b = scale_u8(rgb.r, 1.0040816f);
    }

    amb = &ent->lights[1];
    amb->type = 0;
    amb->angle = 360.0f;
    vec3_set(&amb->dir, 0.0f, 1.0f, 0.0f);
    amb->radius = 100.0f;
    vec3_set(&amb->pos, 0.0f, 0.0f, 0.0f);
    amb->r = (f32)rgb.r / 255.0f;
    amb->g = (f32)rgb.g / 255.0f;
    amb->b = (f32)rgb.b / 255.0f;

    dir = &ent->lights[0];
    dir->type = 1;
    dir->angle = 360.0f;
    if (g_is_indoor_sector_level == 0) {
        if (g_has_heightmap_terrain == 0) {
            vec3_set(&dir->dir, 1.0f, 0.5f, -1.0f);
            vec3_normalize(&dir->dir);
        } else if (g_current_level_id == LEVEL_ANDREVEA_RIVER) {
            vec3_set(&dir->dir, 1.0f, 1.0f, 1.0f);
            vec3_normalize(&dir->dir);
        } else {
            dir->dir = F5_PTR_GET(g_terrain_state, TerrainSunState)->sunDir;
        }
    } else {
        vec3_set(&dir->dir, 1.0f, 1.0f, 1.0f);
    }

    {
        Vec3f *v = &dir->dir;
        f32 invLen = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
        v->x *= invLen;
        v->y *= invLen;
        v->z *= invLen;
    }

    F5_PTR_SET(amb->next, struct CraftLight, dir);
    dir->radius = 10000.0f;
    vec3_set(&dir->pos, -1000.0f, -1000.0f, 0.0f);
    dir->r = 1.0f;
    dir->g = 1.0f;
    dir->b = 1.0f;

    set_model_lights(node, amb);

    {
        u8 lightType = 1;
        for (i = 2; i >= 0; i--) {
            ent->lights[2 + i].type = lightType;
        }
    }
}

static inline s32 clamp_u8(s32 x) {
    if (x > 0xFF) {
        x = 0xFF;
    }
    return x;
}

static inline void clamp_rgb(RgbU8 *dst, s32 r, s32 g, s32 b) {
    dst->r = clamp_u8(r);
    dst->g = clamp_u8(g);
    dst->b = clamp_u8(b);
}

static inline void get_sector_rgb(CraftAmbientState *craft, RgbU8 *out) {

    u16 idx = F5_PTR_GET(craft->node, CraftVisModel)->vis_id;
    if (idx >= F5_PTR_GET(F5_PTR(SectorAmbientWorld, g_world_sector)->hdr, SectorAmbientHdr)->count) {
        out->r = g_env_lighting_state.default_light.r;
        out->g = g_env_lighting_state.default_light.g;
        out->b = g_env_lighting_state.default_light.b;
    } else {
        SectorAmbientCell *e = &F5_PTR_GET(F5_PTR(SectorAmbientWorld, g_world_sector)->entries, SectorAmbientCell)[idx];
        s32 r = e->r0 + e->r1;
        s32 g = e->g0 + e->g1;
        s32 b = e->b0 + e->b1;
        if (r > 0xFF) {
            r = 0xFF;
        }
        if (g > 0xFF) {
            g = 0xFF;
        }
        if (b > 0xFF) {
            b = 0xFF;
        }
        clamp_rgb(out, r, g, b);
    }
}

static inline void update_col3(CraftAmbientState *craft) {
    if (g_is_indoor_sector_level == 0) {
        if (g_has_heightmap_terrain == 0) {
            craft->col3.x = 1.0f;
            craft->col3.y = 1.0f;
            craft->col3.z = 1.0f;
            if (g_game_ctx.flags & GAME_OPT_CHEAT_PINK_SHIPS) {
                f32 ng = craft->col3.x * 0.50612247f;
                f32 nb;
                craft->col3.y = ng;
                if (ng > 1.0f) {
                    craft->col3.y = 1.0f;
                }
                nb = craft->col3.x * 1.0040816f;
                craft->col3.z = nb;
                if (nb > 1.0f) {
                    craft->col3.z = 1.0f;
                }
            }
        } else {
            f32 r = craft->col.x * 4.0f;
            f32 g;
            f32 b;
            f32 cr = (r > 1.0f) ? 1.0f : r;
            f32 cg;
            f32 cb;
            craft->col3.x = cr;
            g = craft->col.y * 4.0f;
            cg = (g > 1.0f) ? 1.0f : g;
            craft->col3.y = cg;
            b = craft->col.z * 4.0f;
            cb = (b > 1.0f) ? 1.0f : b;
            craft->col3.z = cb;
            if (g_game_ctx.flags & GAME_OPT_CHEAT_PINK_SHIPS) {
                f32 ng = craft->col3.x * 0.50612247f;
                f32 nb;
                craft->col3.y = ng;
                if (ng > 1.0f) {
                    craft->col3.y = 1.0f;
                }
                nb = craft->col3.x * 1.0040816f;
                craft->col3.z = nb;
                if (nb > 1.0f) {
                    craft->col3.z = 1.0f;
                }
            }
        }
    }
}

void craft_lighting_update(CraftAmbientMgr *craft_mgr, s32 idx, f32 dt) {
    CraftAmbientState *craft = F5_PTR_GET(F5_PTR_GET(craft_mgr->objs[idx], CraftAmbientSlot)->craft, CraftAmbientState);
    RgbU8 col;
    Vec3f target;
    f32 rate;
    s32 changed;

    if (g_is_indoor_sector_level != 0) {
        get_sector_rgb(craft, &col);
    } else if (g_has_heightmap_terrain == 0) {
        col.r = 0x40;
        col.g = 0x40;
        col.b = 0x40;
    } else {
        col.r = (u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
        col.g = (u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
        col.b = (u32)(k_level_craft_ambient_scale[g_current_level_id - 1] * 255.0f);
    }

    if (g_game_ctx.flags & GAME_OPT_CHEAT_PINK_SHIPS) {
        f32 scaled;
        scaled = (f32)col.r;
        scaled *= 0.50612247f;
        if (scaled > 255.0f) {
            scaled = 255.0f;
        }
        col.g = (u32)scaled;
        scaled = (f32)col.r;
        scaled *= 1.0040816f;
        if (scaled > 255.0f) {
            scaled = 255.0f;
        }
        col.b = (u32)scaled;
    }

    if (g_is_indoor_sector_level == 0) {
        target.x = ((f32)col.r / 255.0f) * 0.7f;
        target.y = ((f32)col.g / 255.0f) * 0.7f;
        target.z = ((f32)col.b / 255.0f) * 0.7f;
    } else {
        target.x = (f32)col.r / 255.0f;
        target.y = (f32)col.g / 255.0f;
        target.z = (f32)col.b / 255.0f;
    }

    {
        f32 r = dt * 4.0f;
        rate = (r < 1.0f) ? r : 1.0f;
    }

    changed = 0;
    if (target.x != craft->col.x) {
        f32 d = target.x - craft->col.x;
        f32 ad = fabsf(d);
        if (ad > 0.01f) {
            if (ad > 1.5f) {
                d = (d < 0.0f) ? -1.5f : 1.5f;
            }
            d *= rate;
            changed = 1;
            craft->col.x += d;
        } else {
            craft->col.x = target.x;
        }
    }
    if (target.y != craft->col.y) {
        f32 d = target.y - craft->col.y;
        f32 ad = fabsf(d);
        if (ad > 0.01f) {
            if (ad > 1.5f) {
                d = (d < 0.0f) ? -1.5f : 1.5f;
            }
            d *= rate;
            changed = 1;
            craft->col.y += d;
        } else {
            craft->col.y = target.y;
        }
    }
    if (target.z != craft->col.z) {
        f32 d = target.z - craft->col.z;
        f32 ad = fabsf(d);
        if (ad > 0.01f) {
            if (ad > 1.5f) {
                d = (d < 0.0f) ? -1.5f : 1.5f;
            }
            d *= rate;
            changed = 1;
            craft->col.z += d;
        } else {
            craft->col.z = target.z;
        }
    }

    craft_update_point_lights(dt);

    if (g_is_indoor_sector_level == 0 && changed != 0) {
        Vec3f saved = craft->col;
        craft->col2 = craft->col;
        update_col3(craft);
        craft->col = saved;
    }
}

void model_set_light_list_recursive(ModelLightNode *model, void *light_list) {

    ModelLightMat *mat;

    while (model != NULL) {
        mat = F5_PTR_LOAD(F5_PTR_GET(model->mats, ModelLightMat *), ModelLightMat);
        if (mat != NULL) {
            s32 is_hangar_interior = g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR;
            do {
                s32 f = mat->flagsC;
                mat->flags8 &= ~0x100000;
                mat->flagsC = f | 0x800;
                if (is_hangar_interior) {
                    mat->flagsC = f | 0x804;
                }
                mat->flagsC &= ~1;
                if (F5_PTR_GET(mat->light_ptr, void *) != NULL) {
                    F5_PTR_STORE(F5_PTR_GET(mat->light_ptr, void *), void, light_list);
                } else {
                    F5_PTR_SET(mat->light_ptr, void *, (void **)light_list);
                }
                mat = F5_PTR_GET(mat->next, struct ModelLightMat);
            } while (mat != NULL);
        }
        if (F5_PTR_GET(model->child, struct ModelLightNode) != NULL) {
            model_set_light_list_recursive(F5_PTR_GET(model->child, struct ModelLightNode), light_list);
        }
        model = F5_PTR_GET(model->next, struct ModelLightNode);
    }
}

static __inline__ u8 clamp_u8_u3(s32 v) {
    if (v > 0xFF) {
        v = 0xFF;
    }
    return v;
}

void world_sector_get_lit_rgb(u16 idx, u8 *out_rgb) {

    SectorLitWorld *world;
    SectorLitCell *e;
    s32 r, g, b;

    if (g_is_indoor_sector_level == 0 || (world = F5_PTR(SectorLitWorld, g_world_sector), idx >= F5_PTR_GET(world->hdr, SectorLitHdr)->count)) {
        out_rgb[0] = g_env_lighting_state.fallback_rgb.r;
        out_rgb[1] = g_env_lighting_state.fallback_rgb.g;
        out_rgb[2] = g_env_lighting_state.fallback_rgb.b;
        return;
    }
    e = &F5_PTR_GET(world->entries, SectorLitCell)[idx];
    r = e->r1 + e->r2;
    g = e->g1 + e->g2;
    b = e->b1 + e->b2;
    if (r > 0xFF) {
        r = 0xFF;
    }
    if (g > 0xFF) {
        g = 0xFF;
    }
    if (b > 0xFF) {
        b = 0xFF;
    }
    out_rgb[0] = clamp_u8_u3(r);
    out_rgb[1] = clamp_u8_u3(g);
    out_rgb[2] = clamp_u8_u3(b);
}
