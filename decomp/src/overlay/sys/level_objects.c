/* Merged Pure-C TU: overlay/fx/actor_npc_wildlife (28 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "level_obj_types.h"
#include "f5_fpu_intrinsics.h"
#include "actor_messages.h"
#include "bfn_vec3f.h"

typedef union {
    s32 words[0x40];
    u8 bytes[1];
} SplineCacheHandleTable;

extern SplineCacheHandleTable g_spline_cache_handles;

#define SPLINE_CACHE_SLOTS          0x40
#define SPLINE_CACHE_IDX_MASK       0x3F

#define SCRIPT_REF_IDX_MASK         0xFFFF
#define SCRIPT_FLAG_ID_MASK         0x7F
#define SCRIPT_DIFF_FLAG_BASE       0x80
#define SCRIPT_FLAG_BIT_MASK        0x1F
#define PRELOAD_BITSET_BIT_MASK     0x1F
#define ACTOR_HANDLE_IDX_MASK       0xFFFF

typedef enum ModelAssetLoadFlags {
    MODEL_LOAD_FLAG_HIRES_ELIGIBLE = 0x0004,
    MODEL_LOAD_FLAG_NO_UPGRADE     = 0x0010,
    MODEL_LOAD_FLAG_HIRES_MASK     = 0x0014,
    MODEL_MEM_FLAG_ATTRACT_THEED   = 0x2000
} ModelAssetLoadFlags;

#define MODEL_TEX_FLAG_LORES_FALLBACK 0x30000000

typedef enum LevelObjRuntimeFlags {
    LEVEL_OBJ_FLAG_MARK_ACTOR_SPECIAL = 0x0200,
    LEVEL_OBJ_FLAG_DEACTIVATED        = 0x0800,
    LEVEL_OBJ_FLAG_ACTIVE_STATE_MASK  = 0x0C00,
    LEVEL_OBJ_FLAG_IN_SPAWN_GRID      = 0x4000
} LevelObjRuntimeFlags;

typedef enum LevelActorEntryFlags {
    ACTOR_ENTRY_FLAG_SPECIAL = 0x20,
    HOB_MODEL_FLAG_STATIC    = 0x20
} LevelActorEntryFlags;

typedef struct {
    s32 num_knots;
    F5_PTR_CELL(f32) knots;
} BSplineDesc;
typedef struct {
    Vec3f p[4];
    f32 cheb[15];
} BSplineSeg;
typedef struct {
    Vec3f pos;     /* 0x00 */
    Vec3f tangent; /* 0x0C */
    Vec3f normal;  /* 0x18 */
    Vec3f fwd;     /* 0x24 */
    Vec3f up;      /* 0x30 */
    f32 bank;      /* 0x3C */
    s32 seg_idx;   /* 0x40 */
} BSplineEvalState;
typedef struct {
    s32 num_knots;
    F5_PTR_CELL(f32) knots;
} CatmullSplineDesc;
typedef struct {
    Vec3f p[4];
    f32 cheb[15];
} CatmullSplineSeg;
typedef struct {
    Vec3f pos;     /* 0x00 */
    Vec3f tangent; /* 0x0C */
    Vec3f normal;  /* 0x18 */
    Vec3f fwd;     /* 0x24 */
    Vec3f up;      /* 0x30 */
    f32 bank;      /* 0x3C */
    s32 seg_idx;   /* 0x40 */
} CatmullEvalState;
typedef struct {
    u8 pad0[8];
    s32 data_off;
} SplineFileDesc;
typedef struct {
    u8 pad0[0x44];
    s32 cache_handle;
} SplineCacheCursor;
typedef struct {
    u8 data[0x6C];
    s32 tag;
} SplineCacheSlot;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} LevelVec3;
typedef struct {
    LevelVec3 v;
    u8 pad[0x34];
} PaddedVec3f;
typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u8 pad2[0x0A];
               F5_PTR_CELL(void) name_ptr;
    /* 0x10 */ LevelVec3 pos;
    /* 0x1C */ u8 pad1C[0x18];
               F5_PTR_CELL(void) extra_ptr;
    /* 0x38 */ s32 actor_id;
    /* 0x3C */ u32 flags;
    /* 0x40 */ s32 max_health;
    /* 0x44 */ u8 pad44[4];
    /* 0x48 */ s8 lod_bias;
    /* 0x49 */ u8 pad49[3];
               F5_PTR_CELL(char) name;
    /* 0x50 */ f32 lod[5];
} LevelMapObj;
typedef struct {
    /* 0x00 */ u8 pad0[0x0C];
               F5_PTR_CELL(void) name_ptr;
    /* 0x10 */ LevelVec3 pos;
} LevelPointObj;
typedef struct {
    /* 0x00 */ u8 pad0[0x0C];
               F5_PTR_CELL(void) name_ptr;
    /* 0x10 */ u8 pad10[0x14];
               F5_PTR_CELL(void) knots_ptr;
    /* 0x28 */ s32 seg_count;
               F5_PTR_CELL(void) segs_ptr;
    /* 0x30 */ s32 actor_id;
} LevelSplineObj;
typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u8 pad2[4];
    /* 0x06 */ u16 actor_id;
    /* 0x08 */ u8 pad8[4];
               F5_PTR_CELL(void) name_ptr;
} LevelTriggerObj;
typedef struct {
    /* 0x00 */ u8 pad0[0x0C];
               F5_PTR_CELL(void) name_ptr;
    /* 0x10 */ u8 pad10[0x0C];
               F5_PTR_CELL(void) nodes_ptr;
    /* 0x20 */ u8 pad20[4];
               F5_PTR_CELL(void) links_ptr;
} LevelPathObj;
typedef struct {
    /* 0x00 */ u32 count0;
    /* 0x04 */ F5_PTR_CELL(LevelMapObj *) list0;
    /* 0x08 */ u8 pad08[8];
    /* 0x10 */ u32 count1;
    /* 0x14 */ F5_PTR_CELL(LevelPointObj *) list1;
    /* 0x18 */ u32 count2;
    /* 0x1C */ F5_PTR_CELL(LevelSplineObj *) list2;
    /* 0x20 */ u8 pad20[0x10];
    /* 0x30 */ u32 count3;
    /* 0x34 */ F5_PTR_CELL(LevelTriggerObj *) list3;
    /* 0x38 */ u32 count4;
    /* 0x3C */ F5_PTR_CELL(LevelTriggerObj *) list4;
    /* 0x40 */ u32 count5;
    /* 0x44 */ F5_PTR_CELL(LevelPathObj *) list5;
    /* 0x48 */ u8 pad48[8];
    /* 0x50 */ u32 count6;
    /* 0x54 */ F5_PTR_CELL(void *) list6;
} LevelDatHeader;
typedef struct {
               F5_PTR_CELL(LevelDatHeader) hdr;
    /* 0x04 */ f32 minX;
    /* 0x08 */ f32 minZ;
    /* 0x0C */ f32 maxX;
    /* 0x10 */ f32 maxZ;
    /* 0x14 */ s32 cellsX;
    /* 0x18 */ s32 cellsZ;
    /* 0x1C */ F5_PTR_CELL(void) aux_buf;
} LevelDatState;
typedef struct {
    u16 type;
    u8 pad02[0x62];
    union {
        struct {
            u8 data[1];
        } spawn_cond;
        struct {
            u8 pad[0x1C];
            u8 data[1];
        } turret_extra;
        struct {
            u8 pad[0x24];
            u8 data[1];
        } crowd_extra;
        struct {
            u8 pad[0x28];
            u8 data[1];
        } mission_ai;
        struct {
            u8 pad[0x34];
            u8 data[1];
        } mission_alt_ai;
        struct {
            u8 pad[0x44];
            u8 data[1];
        } heavy_extra;
        struct {
            u8 pad[0x4C];
            u8 data[1];
        } droideka_extra;
        struct {
            u8 pad[0x50];
            u8 data[1];
        } mission_path;
        struct {
            u8 pad[0x54];
            u8 data[1];
        } fighter_extra;
        struct {
            u8 pad[0x58];
            u8 data[1];
        } bdroid_extra;
        struct {
            u8 pad[0x5C];
            u8 data[1];
        } ai_craft_extra;
        struct {
            u8 pad[0x60];
            u8 data[1];
        } mission_extra;
        struct {
            u8 pad[0x6C];
            u8 data[1];
        } mission_alt_extra;
    } sub;
} LevelObjRecord;
typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ LevelVec3 lightDir;
} TerrainSunCfg;
typedef struct {
    /* 0x000 */ u8 pad0[0x438];
    /* 0x438 */ LevelVec3 lightDir;
    /* 0x444 */ LevelVec3 lightCol;
} SceneLightMgr;
typedef struct {
    s32 spawn_mode;
    s32 flag_cond;
    s32 var_cond;
    s32 var_min;
} SpawnCondBlock;
typedef struct {
    F5_PTR_CELL(const char) key;
    F5_PTR_CELL(const char) name;
    u32 load_flags;
    u32 tex_flags;
    u32 mem_flags;
    u32 pool_idx;
    u32 extra_flags;
} ModelAssetEntry;
typedef struct {
    u16 prev;
    u16 next;
    F5_PTR_CELL(void) obj;
} SpawnGridInsertNode;
typedef struct {
    u16 w;
    u16 h;
    f32 min_x;
    f32 max_x;
    f32 min_z;
    f32 max_z;
    f32 inv_cell;
    u16 cells[1];
} SpawnGridInsert;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x20];
    u32 flags;
} SpawnGridInsertObj;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[0x20];
    u32 flags;
} SpawnInitObj;
typedef struct {
    u32 count;
    F5_PTR_CELL(SpawnInitObj *) items;
} SpawnInitObjList;
typedef struct {
    u16 w;
    u16 h;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 invScale;
    u16 cells[1];
} SpawnInitGrid;
typedef struct {
    u16 prev;
    u16 next;
    F5_PTR_CELL(SpawnInitObj) obj;
} SpawnInitGridNode;
typedef s32 (*ActorFactoryFn)(void *, s32, u16 *);
typedef struct {
    u32 count;
    F5_PTR_CELL(u16 *) items;
} PreloadObjList;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SpawnFocusVec3;
typedef struct {
    u16 width;
    u16 height;
    f32 minX;
    f32 max_x;
    f32 minZ;
    f32 max_z;
    f32 invCell;
    u16 cells[1];
} SpawnUpdateGrid;
typedef struct {
    u8 pad0[0x3];
    s8 cutscene_layer;
    u8 pad4[0xC];
    u8 pos_buf[0x28];
    s32 actor_id;
    u32 flags;
} SpawnUpdateObj;
typedef struct {
    u16 prev;
    u16 next;
    F5_PTR_CELL(SpawnUpdateObj) obj;
} SpawnUpdateNode;
typedef struct {
    u8 pad0[0x18];
    u16 actor_flags;
} SpawnedActorEntry;
typedef struct {
    u8 pad0[0x6C];
    F5_PTR_CELL(SpawnFocusVec3) pos_ptr;
} SpawnPlayerShip;
typedef struct {
    u16 prev;
    u16 next;
    F5_PTR_CELL(void) obj;
} DeactGridNode;
typedef struct {
    u16 w;
    u16 h;
    u8 pad4[0x14];
    u16 cells[1];
} DeactGrid;
typedef struct {
    u8 pad0[2];
    u8 state_flags;
    s8 cutscene_layer;
    u8 pad4[0x34];
    s32 actor_id;
    u32 flags;
} DeactLevelObj;
typedef struct {
    u8 pad0[0x16];
    u8 active_flags;
    u8 pad17[5];
} DeactActorEntry;
typedef struct {
    u16 prev;
    u16 next;
    F5_PTR_CELL(void) obj;
} ReactGridNode;
typedef struct {
    u8 pad0[2];
    u8 state_flags;
    s8 cutscene_layer;
    u8 pad4[0x34];
    u32 actor_id;
    u32 flags;
} ReactLevelObj;
typedef struct {
    u8 pad0[0x16];
    u8 active_flags;
    u8 pad17[5];
} ReactActorEntry;
typedef struct {
    u8 pad0[8];
    u16 model_flags;
    u8 padA[0x12];
    s32 xform_base;
} PropModelInst;
typedef struct {
    F5_PTR_CELL(PropModelInst) model;
    F5_PTR_CELL(void) def_ptr;
    f32 x;
    f32 y;
    f32 z;
} StaticPropData;
typedef struct {
    u8 pad0[4];
    F5_PTR_CELL(StaticPropData) sub;
    F5_PTR_CELL(void) pos_ptr;
    F5_PTR_CELL(PropModelInst) model_ptr;
    s32 coll_flags;
    s32 actor_id;
} StaticPropActor;
typedef struct {
    u8 pad0[0x10];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    u8 pad34[0x18];
    s32 model_name;
} StaticPropDef;
typedef struct {
    u8 pad0[0x14];
    s32 max_health;
} HealthCondBlock;
typedef struct {
    u8 pad0[0xEC];
    f32 max_shield;
} PlayerMaxShield;
typedef struct {
    u16 type;
    u8 pad2[0x36];
    s32 actor_id;
    u8 pad3C[0x28];
    s32 max_health;
} HealthLevelObj;
typedef struct {
    u8 pad0[0xC];
    u32 name;
} NamedLevelObj;
typedef struct {
    u8 pad0[0x50];
    u32 count;
    F5_PTR_CELL(NamedLevelObj *) items;
} NamedLevelObjList;
typedef struct {
    u8 pad0[0xC];
    u32 name;
    u8 pad10[0xC];
    s32 num_knots;
    u8 pad20[4];
    F5_PTR_CELL(s32) knots;
} NamedSplineObj;
typedef struct {
    u8 pad0[0x50];
    u32 count;
    F5_PTR_CELL(NamedSplineObj *) items;
} NamedSplineList;
typedef struct {
    s32 num_knots;
    F5_PTR_CELL(s32) knots;
    s32 total_len;
} SplineLookupOut;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} RangeVec3;
typedef struct GroupLevelObj {
    u16 type;
    u8 pad2[0x36];
    s32 actor_id;
    u8 pad3C[0x28];
    s32 children[0x14];
} GroupLevelObj;
typedef struct {
    u8 pad0[0x54];
    F5_PTR_CELL(GroupLevelObj *) items;
} GroupLevelObjList;

extern u16 g_spline_cache_next_idx;
extern s32 g_spline_file_handle;
extern u8 g_is_low_ram_4mb;
extern const char k_str_s_spl[];
extern s32 g_spline_file_size;
extern F5_PTR_CELL(TerrainSunCfg) g_terrain_state;
extern u8 g_current_level_id;
extern u8 g_has_heightmap_terrain;
extern u8 g_is_indoor_sector_level;
extern u8 g_is_low_res_mode;
extern const char k_str_s_dat[];
extern const char k_str_theedian[];
extern const char k_str_theedian_st[];
extern const char k_str_opee_lod_2[];
extern const char k_str_s_opkg[];
extern u32 g_map_obj_count;
extern F5_PTR_CELL(SceneLightMgr) g_light_mgr;
extern s32 g_script_vars[128];
extern u32 g_script_flags[4];
extern ModelAssetEntry k_model_asset_table[];
extern u16 g_spawn_grid_free_head;
extern u16 g_pending_grid_obj_count;
extern f32 g_spawn_radius;
extern f32 g_spawn_radius_sq;
extern f32 g_despawn_radius;
extern f32 g_despawn_radius_sq;
extern u16 g_spawn_always_list_head;
extern u16 g_spawned_obj_count;
extern u8 g_is_cutscene_active;
extern F5_PTR_CELL(void) g_cutscene_spawn_override;
extern s32 g_entity_list_targetable;
extern u32 g_level_extra_buf;
extern s32 g_group_collect_depth;

extern f32 sinf(f32);
extern f32 __cosf(f32);
extern void rom_block_read_wait(s32, s32, s32, void *);
extern s32 drive_ring_post_open(s32, s32, char *, s32);
extern void drive_ring_post_read(void *, s32, s32, s32, void *);
extern s32 drive_entry_stored_size(s32, char *);
extern void mem_fill_byte_fast(void *, s32, s32);
extern void drive_ring_post_close(s32);
extern f32 float_fmod_wrap(f32, f32);
extern void actor_spawner_init(void *);
extern LevelDatHeader *asset_load_file(char *, s32);
extern void hud_craft_script_a(void);
extern void hud_craft_script_b(void *);
extern void cutscene_data_relocate(void);
extern s32 static_obj_destructible_handler();
extern s32 actor_droid_fighter_handler();
extern s32 actor_banner_handler();
extern s32 actor_mission_obj_handler();
extern s32 actor_bdroid_handler();
extern s32 actor_stap_handler();
extern s32 actor_droideka_handler();
extern s32 actor_windmill_handler();
extern s32 actor_turret_handler();
extern s32 actor_mine_handler();
extern s32 actor_crowd_person_handler();
extern s32 actor_aat_handler();
extern s32 actor_control_core_handler();
extern s32 static_obj_control_core_handler();
extern s32 actor_ai_craft_handler();
extern s32 actor_dsphere_handler();
extern s32 actor_powerup_handler();
extern s32 actor_debris_trigger_handler();
extern s32 actor_explo_trigger_handler();
extern s32 actor_comm_tower_handler();
extern s32 ai_difficulty_to_index(s32);
extern u32 hob_model_find(const char *);
extern char *name_table_entry_walk(char *, const char *);
extern s32 drive_entry_kind_lookup(void *, const char *);
extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern SpawnFocusVec3 *camera_get_active(s32);
extern void actor_destroy(s32);
extern void vec3_add_inplace(s32, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(s32, f32);
extern void rot_matrix_angle_neg_call(s32, f32);
extern void rot_matrix_angle_scaled_call(s32, f32);
extern void matrix_scale_init(s32, f32, f32, f32);
extern PropModelInst *hob_inst_create(s32, s32);
extern void hob_inst_destroy(PropModelInst *);
extern void hob_inst_submit_visible(StaticPropDef *, PropModelInst *, s32, f32, s32);
extern void actor_list_add(s32, StaticPropActor *);
void *spline_fetch_segment(SplineFileDesc *path, SplineCacheCursor *cursor, s32 seg_idx);
void spawn_grid_init(void);
void level_objects_preload_actors(void);
s32 level_obj_get_max_health(HealthLevelObj *actor_id_2);
s32 level_obj_in_despawn_range(RangeVec3 *vec);

#define BS_POS(t, p0, p1, p2, p3, u) ( \
    (t) = (u) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    (t) = (u) * ((p0) * 3.0f - (p1) * 6.0f + (p2) * 3.0f + (t) * 6.0f), \
    (t) = (u) * ((p0) * -3.0f + (p2) * 3.0f + (t) * 6.0f), \
    ((p0) + (p1) * 4.0f + (p2)) * (1.0f / 6.0f) + (t) )
#define BS_VEL(t, p0, p1, p2, p3, u2, u3) ( \
    (t) = (u3) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    (t) = (u2) * ((p0) * 3.0f - (p1) * 6.0f + (p2) * 3.0f + (t) * 3.0f), \
    ((p0) * -3.0f + (p2) * 3.0f) * (1.0f / 6.0f) + (t) )
#define BS_ACC(t, p0, p1, p2, p3, u6) ( \
    (t) = (u6) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    ((p0) * 3.0f - (p1) * 6.0f + (p2) * 3.0f) * (1.0f / 3.0f) + (t) )
extern f32 vec3_normalize(void *);
extern u8 g_spline_cache_slots[];
extern F5Ptr32 g_spline_file_buf;
extern int sprintf(void *, void *, ...);
extern F5Ptr32 g_data_drive;
extern void heap_free(void *);
extern s32 string_compare_strlen_bound(void *, void *);
extern void hob_model_load(void *, s32, u16, s32, s32, u32, s32);
extern u8 g_level_data[];
extern F5_PTR_CELL(void) g_map_obj_defs;
extern F5_PTR_CELL(void) g_spawn_grid_nodes;
extern F5_PTR_CELL(void) g_spawn_grid;
extern s32 actor_create(s32, s32, s32, u8);
extern SpawnedActorEntry *actor_get_entry(s32);
extern u8 g_spawn_focus_pos[];
extern F5Ptr32 g_player_ship;
extern F5Ptr32 g_actor_entries;

void spline_eval_bspline(BSplineDesc *path, BSplineEvalState *pose, f32 eval_s) {

    Vec3f vel;
    Vec3f accel;
    Vec3f proj;
    Vec3f axis;
    f32 dir_x, dir_y, dir_z;
    BSplineSeg *seg;
    f32 *cheb;
    s32 cur;
    s32 idx;
    s32 lo, hi;
    s32 i;
    f32 a, b, x, y2;
    f32 tx, ty, tz;
    f32 inv_len, inv_len2, dot, len;
    f32 s, c, omc;
    f32 d, dd, sv;
    f32 angle;

    cur = pose->seg_idx;
    if (F5_PTR_GET(path->knots, f32)[cur] <= eval_s && eval_s <= F5_PTR_GET(path->knots, f32)[cur + 1]) {
        idx = cur;
    } else if (cur == path->num_knots - 4) {
        if (eval_s <= F5_PTR_GET(path->knots, f32)[1]) {
            pose->seg_idx = 0;
            idx = 0;
        } else {
            goto binsearch;
        }
    } else if (F5_PTR_GET(path->knots, f32)[cur + 1] < eval_s && eval_s <= F5_PTR_GET(path->knots, f32)[cur + 2]) {
        idx = cur + 1;
        pose->seg_idx++;
    } else {
binsearch:
        lo = 0;
        hi = path->num_knots - 3;
        while (lo != hi - 1) {
            s32 mid = lo + (hi - lo) / 2;
            if (F5_PTR_GET(path->knots, f32)[mid] <= eval_s) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        pose->seg_idx = lo;
        idx = lo;
    }

    seg = spline_fetch_segment(path, pose, idx);

    a = F5_PTR_GET(path->knots, f32)[idx];
    b = (F5_PTR_GET(path->knots, f32)[idx + 1] - a) * 0.5f;
    cheb = seg->cheb;
    s = eval_s - a;
    x = (s - b) / b;
    y2 = 2.0f * x;

    d = 0.0f;
    dd = 0.0f;
    for (i = 14; i > 0; i--) {
        sv = d;
        d = (y2 * d - dd) + cheb[i];
        dd = sv;
    }
    eval_s = (x * d - dd) + cheb[0] * 0.5f;
    eval_s *= (1.0f / 6.0f);

    pose->pos.x = BS_POS(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, eval_s);
    pose->pos.y = BS_POS(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, eval_s);
    pose->pos.z = BS_POS(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, eval_s);

    vel.x = BS_VEL(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, 2.0f * eval_s, eval_s * 3.0f);
    vel.y = BS_VEL(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, 2.0f * eval_s, eval_s * 3.0f);
    vel.z = BS_VEL(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, 2.0f * eval_s, eval_s * 3.0f);

    len = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    inv_len = 1.0f / len;
    dir_x = vel.x * inv_len;
    dir_y = vel.y * inv_len;
    dir_z = vel.z * inv_len;
    pose->fwd.x = dir_x;
    pose->fwd.y = dir_y;
    pose->fwd.z = dir_z;
    pose->tangent.x = dir_x;
    pose->tangent.y = dir_y;
    pose->tangent.z = dir_z;

    accel.x = BS_ACC(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, eval_s * 6.0f);
    accel.y = BS_ACC(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, eval_s * 6.0f);
    accel.z = BS_ACC(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, eval_s * 6.0f);

    inv_len2 = inv_len * inv_len;
    dot = (vel.x * accel.x + vel.y * accel.y + vel.z * accel.z) * inv_len2;
    proj.x = vel.x * dot;
    proj.y = vel.y * dot;
    proj.z = vel.z * dot;

    pose->normal.x = (accel.x - proj.x) * inv_len2;
    pose->normal.y = (accel.y - proj.y) * inv_len2;
    pose->normal.z = (accel.z - proj.z) * inv_len2;

    angle = dir_z * pose->normal.x - dir_x * pose->normal.z;
    angle *= pose->bank * 0.5f;
    axis.x = dir_x;
    axis.y = dir_y;
    axis.z = dir_z;
    s = sinf(angle);
    c = __cosf(angle);
    omc = 1.0f - c;

    pose->up.x = (axis.x * axis.x + c * (1.0f - axis.x * axis.x)) * axis.z - (omc * axis.x * axis.z + s * axis.y) * axis.x;
    pose->up.y = (omc * axis.x * axis.y + s * axis.z) * axis.z - (omc * axis.y * axis.z - s * axis.x) * axis.x;
    pose->up.z = (omc * axis.x * axis.z - s * axis.y) * axis.z - (axis.z * axis.z + c * (1.0f - axis.z * axis.z)) * axis.x;
    vec3_normalize(&pose->up);
}

#define CR_POS(t, p0, p1, p2, p3, u) ( \
    (t) = (u) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    (t) = (u) * (2.0f * (p0) - (p1) * 5.0f + (p2) * 4.0f - (p3) + 2.0f * (t)), \
    (t) = (u) * (-(p0) + (p2) + 2.0f * (t)), \
    (p1) + (t) )
#define CR_VEL(t, p0, p1, p2, p3, u2, u3) ( \
    (t) = (u3) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    (t) = (u2) * (2.0f * (p0) - (p1) * 5.0f + (p2) * 4.0f - (p3) + (t)), \
    (-(p0) + (p2)) * 0.5f + (t) )
#define CR_ACC(t, p0, p1, p2, p3, u6) ( \
    (t) = (u6) * (-(p0) + (p1) * 3.0f - (p2) * 3.0f + (p3)), \
    (2.0f * (p0) - (p1) * 5.0f + (p2) * 4.0f - (p3)) + (t) )
void spline_eval_catmull_rom(CatmullSplineDesc *path, CatmullEvalState *pose, f32 eval_s) {

    Vec3f vel;
    Vec3f accel;
    Vec3f proj;
    Vec3f axis;
    f32 dir_x, dir_y, dir_z;
    CatmullSplineSeg *seg;
    f32 *cheb;
    s32 cur;
    s32 idx;
    s32 lo, hi;
    s32 i;
    f32 a, b, x, y2;
    f32 tx, ty, tz;
    f32 inv_len, inv_len2, dot, len;
    f32 s, c, omc;
    f32 d, dd, sv;
    f32 angle;

    cur = pose->seg_idx;
    if (F5_PTR_GET(path->knots, f32)[cur] <= eval_s && eval_s <= F5_PTR_GET(path->knots, f32)[cur + 1]) {
        idx = cur;
    } else if (cur == path->num_knots - 4) {
        if (eval_s <= F5_PTR_GET(path->knots, f32)[1]) {
            pose->seg_idx = 0;
            idx = 0;
        } else {
            goto binsearch;
        }
    } else if (F5_PTR_GET(path->knots, f32)[cur + 1] < eval_s && eval_s <= F5_PTR_GET(path->knots, f32)[cur + 2]) {
        idx = cur + 1;
        pose->seg_idx++;
    } else {
binsearch:
        lo = 0;
        hi = path->num_knots - 3;
        while (lo != hi - 1) {
            s32 mid = lo + (hi - lo) / 2;
            if (F5_PTR_GET(path->knots, f32)[mid] <= eval_s) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
        pose->seg_idx = lo;
        idx = lo;
    }

    seg = spline_fetch_segment(path, pose, idx);

    a = F5_PTR_GET(path->knots, f32)[idx];
    b = (F5_PTR_GET(path->knots, f32)[idx + 1] - a) * 0.5f;
    cheb = seg->cheb;
    s = eval_s - a;
    x = (s - b) / b;
    y2 = 2.0f * x;

    d = 0.0f;
    dd = 0.0f;
    for (i = 14; i > 0; i--) {
        sv = d;
        d = (y2 * d - dd) + cheb[i];
        dd = sv;
    }
    eval_s = (x * d - dd) + cheb[0] * 0.5f;
    eval_s *= 0.5f;

    pose->pos.x = CR_POS(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, eval_s);
    pose->pos.y = CR_POS(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, eval_s);
    pose->pos.z = CR_POS(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, eval_s);

    vel.x = CR_VEL(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, 2.0f * eval_s, eval_s * 3.0f);
    vel.y = CR_VEL(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, 2.0f * eval_s, eval_s * 3.0f);
    vel.z = CR_VEL(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, 2.0f * eval_s, eval_s * 3.0f);

    len = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    inv_len = 1.0f / len;
    dir_x = vel.x * inv_len;
    dir_y = vel.y * inv_len;
    dir_z = vel.z * inv_len;
    pose->fwd.x = dir_x;
    pose->fwd.y = dir_y;
    pose->fwd.z = dir_z;
    pose->tangent.x = dir_x;
    pose->tangent.y = dir_y;
    pose->tangent.z = dir_z;

    accel.x = CR_ACC(tx, seg->p[0].x, seg->p[1].x, seg->p[2].x, seg->p[3].x, eval_s * 6.0f);
    accel.y = CR_ACC(ty, seg->p[0].y, seg->p[1].y, seg->p[2].y, seg->p[3].y, eval_s * 6.0f);
    accel.z = CR_ACC(tz, seg->p[0].z, seg->p[1].z, seg->p[2].z, seg->p[3].z, eval_s * 6.0f);

    inv_len2 = inv_len * inv_len;
    dot = (vel.x * accel.x + vel.y * accel.y + vel.z * accel.z) * inv_len2;
    proj.x = vel.x * dot;
    proj.y = vel.y * dot;
    proj.z = vel.z * dot;

    pose->normal.x = (accel.x - proj.x) * inv_len2;
    pose->normal.y = (accel.y - proj.y) * inv_len2;
    pose->normal.z = (accel.z - proj.z) * inv_len2;

    angle = dir_z * pose->normal.x - dir_x * pose->normal.z;
    angle *= pose->bank * 0.5f;
    axis.x = dir_x;
    axis.y = dir_y;
    axis.z = dir_z;
    s = sinf(angle);
    c = __cosf(angle);
    omc = 1.0f - c;

    pose->up.x = (axis.x * axis.x + c * (1.0f - axis.x * axis.x)) * axis.z - (omc * axis.x * axis.z + s * axis.y) * axis.x;
    pose->up.y = (omc * axis.x * axis.y + s * axis.z) * axis.z - (omc * axis.y * axis.z - s * axis.x) * axis.x;
    pose->up.z = (omc * axis.x * axis.z - s * axis.y) * axis.z - (axis.z * axis.z + c * (1.0f - axis.z * axis.z)) * axis.x;
    vec3_normalize(&pose->up);
}

const char k_str_s_spl[8] = "%s/spl";
const char k_str_s_dat[8] = "%s/dat";
const char k_str_theedian[12] = "theedian";
const char k_str_theedian_st[12] = "theedian_st";
const char k_str_opee_lod_2[12] = "opee_lod_2";
const char k_str_s_opkg[8] = "%s/opkg";

void *spline_fetch_segment(SplineFileDesc *path, SplineCacheCursor *cursor, s32 seg_idx) {

    s32 off;
    s32 handle;
    SplineCacheSlot *slot;
    s32 i;
    s32 new_handle;
    u16 idx2;

    off = path->data_off + seg_idx * 0x6C;
    if (F5_PTR(u8, g_spline_file_buf) != NULL) {
        return F5_PTR(u8, g_spline_file_buf) + off;
    }
    handle = cursor->cache_handle;
    if (g_spline_cache_handles.words[handle & SPLINE_CACHE_IDX_MASK] == handle) {
        slot = &((SplineCacheSlot *)g_spline_cache_slots)[handle & SPLINE_CACHE_IDX_MASK];
        if (slot->tag == off) {
            return slot;
        }
    }
    for (i = SPLINE_CACHE_SLOTS, slot = ((SplineCacheSlot *)g_spline_cache_slots); i > 0; i--, slot++) {
        if (slot->tag == off) {
            cursor->cache_handle = g_spline_cache_handles.words[i];
            return slot;
        }
    }
    idx2 = g_spline_cache_next_idx;
    slot = &((SplineCacheSlot *)g_spline_cache_slots)[idx2];
    new_handle = ((g_spline_cache_handles.words[idx2] + SPLINE_CACHE_SLOTS) & ~SPLINE_CACHE_IDX_MASK) | idx2;
    cursor->cache_handle = new_handle;
    g_spline_cache_handles.words[idx2] = new_handle;
    slot->tag = off;
    g_spline_cache_next_idx = (g_spline_cache_next_idx + 1) & SPLINE_CACHE_IDX_MASK;
    rom_block_read_wait(g_spline_file_handle, off, 0x6C, slot);
    return slot;
}

void spline_file_open(s32 level_name) {

    char buf[0x80];
    u32 spline_buf;

    mem_fill_byte_fast(g_spline_cache_handles.bytes, 0x1F, 0x100);
    mem_fill_byte_fast(g_spline_cache_slots, 0x1F, 0x1C00);
    g_spline_cache_next_idx = 0;
    sprintf(buf, k_str_s_spl, level_name);
    g_spline_file_size = drive_entry_stored_size(((s32)g_data_drive), buf);
    g_spline_file_handle = drive_ring_post_open(0, ((s32)g_data_drive), buf, 0);
    if (g_is_low_ram_4mb != 0) {
        g_spline_file_buf = 0;
        return;
    }
    spline_buf = heap_alloc(g_spline_file_size, 0);
    g_spline_file_buf = spline_buf;
    drive_ring_post_read(0, g_spline_file_handle, 0, g_spline_file_size, spline_buf);
}

void spline_file_close(void) {
    drive_ring_post_close(g_spline_file_handle);
}

static inline void vec3_set_and_norm(LevelVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

s32 level_objects_load(char *level_name) {

    char buf[0x40];
    PaddedVec3f minPos;
    PaddedVec3f maxPos;
    u32 extraCount;
    u32 i;
    LevelDatHeader *hdr;
    u32 keepCount;
    F5_PTR_CELL(LevelMapObj) *tmpList;

    sprintf(buf, k_str_s_dat, level_name);
    hdr = asset_load_file(buf, 0);
    F5_PTR_SET(((LevelDatState *)g_level_data)->hdr, LevelDatHeader, hdr);
    minPos.v.x = 0.0f;
    minPos.v.z = 0.0f;
    maxPos.v.x = 0.0f;
    maxPos.v.z = 0.0f;
    maxPos.v.y = minPos.v.x;
    minPos.v.y = minPos.v.x;
    hud_craft_script_a();

    if (F5_PTR_GET(hdr->list6, void *) != NULL) {
        F5_PTR_CELL(void) *list6 = (F5_PTR_CELL(void) *)((u32)F5_PTR_GET(hdr->list6, void *) + (u32)hdr);
        F5_PTR_SET(hdr->list6, void *, (void **)list6);
        for (i = 0; i < hdr->count6; i++) {
            F5_PTR_SET(list6[i], void, (void *)((u32)F5_PTR_GET(list6[i], void) + (u32)hdr));
        }
    }

    if (hdr->count0 != 0) {
        F5_PTR_CELL(LevelMapObj) *list0;
        tmpList = (F5_PTR_CELL(LevelMapObj) *)heap_alloc(hdr->count0 * 4, 0);
        keepCount = 0;
        extraCount = 0;
        list0 = (F5_PTR_CELL(LevelMapObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list0, LevelMapObj *));
        F5_PTR_SET(hdr->list0, LevelMapObj *, (LevelMapObj **)list0);
        for (i = 0; i < hdr->count0; i++) {
            f32 lod_max = 160000.0f;
            LevelMapObj *obj = (LevelMapObj *)((u32)list0 + (u32)F5_PTR_GET(list0[i], LevelMapObj));
            obj->actor_id = 0xFFFF;
            obj->lod[0] *= obj->lod[0];
            obj->lod[1] *= obj->lod[1];
            obj->lod[2] *= obj->lod[2];
            obj->lod[3] *= obj->lod[3];
            obj->lod[4] *= obj->lod[4];
            obj->max_health = level_obj_get_max_health(obj);
            obj->lod_bias = 3;
            if (obj->flags & 8) {
                F5_PTR_SET(tmpList[extraCount++], LevelMapObj, obj);
            } else {
                F5_PTR_SET(list0[keepCount++], LevelMapObj, obj);
            }
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
            }
            if (F5_PTR_GET(obj->extra_ptr, void) != NULL) {
                F5_PTR_SET(obj->extra_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->extra_ptr, void)));
            }
            if (!(obj->flags & 2)) {
                if (F5_PTR_GET(obj->name, char) != NULL) {
                    F5_PTR_SET(obj->name, char, (char *)((u32)obj + (u32)F5_PTR_GET(obj->name, char)));
                }
            }
            if (g_is_low_ram_4mb != 0 && g_is_indoor_sector_level != 0) {
                if (F5_PTR_GET(obj->name, char) != NULL && string_compare_strlen_bound(F5_PTR_GET(obj->name, char), k_str_theedian) == 0) {
                    F5_PTR_SET(obj->name, char, k_str_theedian_st);
                }
            }
            if (obj->type == LEVEL_OBJ_MISSION_OBJ && string_compare_strlen_bound(F5_PTR_GET(obj->name, char), k_str_opee_lod_2) == 0) {
                if (g_is_low_ram_4mb != 0) {
                    keepCount--;
                    continue;
                }
                obj->lod[3] = lod_max;
                obj->lod[4] = lod_max;
            }
            if (obj->pos.x < minPos.v.x) {
                minPos.v.x = obj->pos.x;
            } else if (obj->pos.x > maxPos.v.x) {
                maxPos.v.x = obj->pos.x;
            }
            if (obj->pos.y < minPos.v.y) {
                minPos.v.y = obj->pos.y;
            } else if (obj->pos.y > maxPos.v.y) {
                maxPos.v.y = obj->pos.y;
            }
            if (obj->pos.z < minPos.v.z) {
                minPos.v.z = obj->pos.z;
            } else if (obj->pos.z > maxPos.v.z) {
                maxPos.v.z = obj->pos.z;
            }
        }
        for (i = keepCount; i < hdr->count0; i++) {
            F5_PTR_SET(list0[i], LevelMapObj, F5_PTR_GET(tmpList[i - keepCount], LevelMapObj));
        }
        g_map_obj_count = extraCount;
        F5_PTR_SET(g_map_obj_defs, void, (void *)(&list0[keepCount]));
        hdr->count0 = keepCount;
        heap_free(tmpList);
    } else {
        g_map_obj_count = 0;
        F5_PTR_SET(g_map_obj_defs, void, (void *)(NULL));
        F5_PTR_SET(hdr->list0, LevelMapObj *, NULL);
    }

    if (hdr->count1 != 0) {
        F5_PTR_CELL(LevelPointObj) *list1 = (F5_PTR_CELL(LevelPointObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list1, LevelPointObj *));
        F5_PTR_SET(hdr->list1, LevelPointObj *, (LevelPointObj **)list1);
        for (i = 0; i < hdr->count1; i++) {
            LevelPointObj *obj = (LevelPointObj *)((u32)list1 + (u32)F5_PTR_GET(list1[i], LevelPointObj));
            F5_PTR_SET(list1[i], LevelPointObj, obj);
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
            }
            if (obj->pos.x < minPos.v.x) {
                minPos.v.x = obj->pos.x;
            } else if (obj->pos.x > maxPos.v.x) {
                maxPos.v.x = obj->pos.x;
            }
            if (obj->pos.y < minPos.v.y) {
                minPos.v.y = obj->pos.y;
            } else if (obj->pos.y > maxPos.v.y) {
                maxPos.v.y = obj->pos.y;
            }
            if (obj->pos.z < minPos.v.z) {
                minPos.v.z = obj->pos.z;
            } else if (obj->pos.z > maxPos.v.z) {
                maxPos.v.z = obj->pos.z;
            }
        }
    } else {
        F5_PTR_SET(hdr->list1, LevelPointObj *, NULL);
    }

    if (hdr->count2 != 0) {
        F5_PTR_CELL(LevelSplineObj) *list2 = (F5_PTR_CELL(LevelSplineObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list2, LevelSplineObj *));
        F5_PTR_SET(hdr->list2, LevelSplineObj *, (LevelSplineObj **)list2);
        for (i = 0; i < hdr->count2; i++) {
            LevelSplineObj *obj = (LevelSplineObj *)((u32)list2 + (u32)F5_PTR_GET(list2[i], LevelSplineObj));
            F5_PTR_SET(list2[i], LevelSplineObj, obj);
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
            }
            if (F5_PTR_GET(obj->knots_ptr, void) != NULL) {
                F5_PTR_SET(obj->knots_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->knots_ptr, void)));
            }
            if (obj->seg_count != 0) {
                F5_PTR_SET(obj->segs_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->segs_ptr, void)));
            }
            obj->actor_id = 0xFFFF;
        }
    } else {
        F5_PTR_SET(hdr->list2, LevelSplineObj *, NULL);
    }

    if (hdr->count3 != 0) {
        F5_PTR_CELL(LevelTriggerObj) *list3 = (F5_PTR_CELL(LevelTriggerObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list3, LevelTriggerObj *));
        F5_PTR_SET(hdr->list3, LevelTriggerObj *, (LevelTriggerObj **)list3);
        for (i = 0; i < hdr->count3; i++) {
            LevelTriggerObj *obj = (LevelTriggerObj *)((u32)list3 + (u32)F5_PTR_GET(list3[i], LevelTriggerObj));
            F5_PTR_SET(list3[i], LevelTriggerObj, obj);
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
                obj->actor_id = 0xFFFF;
            }
        }
    } else {
        F5_PTR_SET(hdr->list3, LevelTriggerObj *, NULL);
    }

    if (hdr->count4 != 0) {
        F5_PTR_CELL(LevelTriggerObj) *list4 = (F5_PTR_CELL(LevelTriggerObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list4, LevelTriggerObj *));
        F5_PTR_SET(hdr->list4, LevelTriggerObj *, (LevelTriggerObj **)list4);
        for (i = 0; i < hdr->count4; i++) {
            LevelTriggerObj *obj = (LevelTriggerObj *)((u32)list4 + (u32)F5_PTR_GET(list4[i], LevelTriggerObj));
            F5_PTR_SET(list4[i], LevelTriggerObj, obj);
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
                obj->actor_id = 0xFFFF;
            }
            switch (obj->type) {
                case LEVEL_OBJ_HUD_SCRIPT:
                    hud_craft_script_b(obj);
                    break;
                case LEVEL_OBJ_SPAWNER:
                    actor_spawner_init(obj);
                    break;
            }
        }
    } else {
        F5_PTR_SET(hdr->list4, LevelTriggerObj *, NULL);
    }

    if (hdr->count5 != 0) {
        F5_PTR_CELL(LevelPathObj) *list5 = (F5_PTR_CELL(LevelPathObj) *)((u32)hdr + (u32)F5_PTR_GET(hdr->list5, LevelPathObj *));
        F5_PTR_SET(hdr->list5, LevelPathObj *, (LevelPathObj **)list5);
        for (i = 0; i < hdr->count5; i++) {
            LevelPathObj *obj = (LevelPathObj *)((u32)list5 + (u32)F5_PTR_GET(list5[i], LevelPathObj));
            F5_PTR_SET(list5[i], LevelPathObj, obj);
            if (F5_PTR_GET(obj->name_ptr, void) != NULL) {
                F5_PTR_SET(obj->name_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->name_ptr, void)));
            }
            F5_PTR_SET(obj->nodes_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->nodes_ptr, void)));
            F5_PTR_SET(obj->links_ptr, void, (void *)((u32)obj + (u32)F5_PTR_GET(obj->links_ptr, void)));
        }
    }

    minPos.v.x = (minPos.v.x < 0.0f)
        ? ((minPos.v.x - 4.0f) - float_fmod_wrap(minPos.v.x, 4.0f))
        : (minPos.v.x - float_fmod_wrap(minPos.v.x, 4.0f));
    minPos.v.z = (minPos.v.z < 0.0f)
        ? ((minPos.v.z - 4.0f) - float_fmod_wrap(minPos.v.z, 4.0f))
        : (minPos.v.z - float_fmod_wrap(minPos.v.z, 4.0f));
    maxPos.v.x = (maxPos.v.x < 0.0f)
        ? (maxPos.v.x - float_fmod_wrap(maxPos.v.x, 4.0f))
        : ((maxPos.v.x + 4.0f) - float_fmod_wrap(maxPos.v.x, 4.0f));
    maxPos.v.z = (maxPos.v.z < 0.0f)
        ? (maxPos.v.z - float_fmod_wrap(maxPos.v.z, 4.0f))
        : ((maxPos.v.z + 4.0f) - float_fmod_wrap(maxPos.v.z, 4.0f));

    ((LevelDatState *)g_level_data)->cellsX = (s32)((maxPos.v.x - minPos.v.x) * 0.25f);
    if (((LevelDatState *)g_level_data)->cellsX <= 0) {
        ((LevelDatState *)g_level_data)->cellsX = 1;
    }
    ((LevelDatState *)g_level_data)->cellsZ = (s32)((maxPos.v.z - minPos.v.z) * 0.25f);
    if (((LevelDatState *)g_level_data)->cellsZ <= 0) {
        ((LevelDatState *)g_level_data)->cellsZ = 1;
    }
    ((LevelDatState *)g_level_data)->minX = minPos.v.x;
    ((LevelDatState *)g_level_data)->minZ = minPos.v.z;
    ((LevelDatState *)g_level_data)->maxX = maxPos.v.x;
    ((LevelDatState *)g_level_data)->maxZ = maxPos.v.z;

    spline_file_open(level_name);
    sprintf(buf, k_str_s_opkg, level_name);
    if (g_current_level_id == LEVEL_FRONTEND_HANGAR) {
        hob_model_load(buf, 0, 1, 0x160000, 0, 0, 0);
    } else if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        hob_model_load(buf, 0, 1, 0x100000, 0, 4, 0);
    } else {
        hob_model_load(buf, 0, g_is_low_ram_4mb ? 4 : 1, g_is_low_res_mode ? 0x30000000 : 0, 0x100000, 4, 0);
    }
    cutscene_data_relocate();

    if (F5_PTR_GET(g_light_mgr, SceneLightMgr) != NULL) {
        if (g_has_heightmap_terrain != 0) {
            if (g_current_level_id == LEVEL_ANDREVEA_RIVER) {
                vec3_set_and_norm(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir, 1.0f, 1.0f, 1.0f);
                vec3_normalize(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir);
            } else {
                F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir = F5_PTR_GET(g_terrain_state, TerrainSunCfg)->lightDir;
            }
        } else {
            if (g_is_indoor_sector_level == 0) {
                vec3_set_and_norm(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir, 1.0f, 0.0f, -1.0f);
                vec3_normalize(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir);
            } else {
                vec3_set_and_norm(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir, 1.0f, 1.0f, 1.0f);
                vec3_normalize(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightDir);
            }
        }
        vec3_set_and_norm(&F5_PTR_GET(g_light_mgr, SceneLightMgr)->lightCol, 1.0f, 1.0f, 1.0f);
    }

    for (i = 0; i < hdr->count0; i++) {
    }
    spawn_grid_init();
    level_objects_preload_actors();
    return 0;
}

void *level_obj_get_spawn_cond(LevelObjRecord *obj) {
    switch (obj->type) {
        case LEVEL_OBJ_DESTRUCTIBLE:
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_MISSION_OBJ:
        case LEVEL_OBJ_BDROID:
        case LEVEL_OBJ_DROIDEKA:
        case LEVEL_OBJ_STAP:
        case LEVEL_OBJ_AAT:
        case LEVEL_OBJ_MISSION_OBJ_ALT:
        case LEVEL_OBJ_TURRET_LASER:
        case LEVEL_OBJ_TURRET_LASER_WALL:
        case LEVEL_OBJ_TURRET_LASER_SPACE:
        case LEVEL_OBJ_TURRET_MISSILE:
        case LEVEL_OBJ_TURRET_MISSILE_WALL:
        case LEVEL_OBJ_MINE:
        case LEVEL_OBJ_CROWD_PERSON:
        case LEVEL_OBJ_DSPHERE:
        case LEVEL_OBJ_POWERUP:
        case LEVEL_OBJ_TURRET_QUAD_LASER:
        case LEVEL_OBJ_AI_CRAFT:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            return obj->sub.spawn_cond.data;
        default:
            return NULL;
    }
}

void *level_obj_get_extra_data(LevelObjRecord *obj) {
    switch (obj->type) {
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_STAP:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            return obj->sub.fighter_extra.data;
        case LEVEL_OBJ_MISSION_OBJ:
            return obj->sub.mission_extra.data;
        case LEVEL_OBJ_MISSION_OBJ_ALT:
            return obj->sub.mission_alt_extra.data;
        case LEVEL_OBJ_BDROID:
            return obj->sub.bdroid_extra.data;
        case LEVEL_OBJ_DROIDEKA:
            return obj->sub.droideka_extra.data;
        case LEVEL_OBJ_TURRET_LASER:
        case LEVEL_OBJ_TURRET_LASER_WALL:
        case LEVEL_OBJ_TURRET_LASER_SPACE:
        case LEVEL_OBJ_TURRET_MISSILE:
        case LEVEL_OBJ_TURRET_MISSILE_WALL:
        case LEVEL_OBJ_TURRET_QUAD_LASER:
            return obj->sub.turret_extra.data;
        case LEVEL_OBJ_AAT:
        case LEVEL_OBJ_MINE:
            return obj->sub.heavy_extra.data;
        case LEVEL_OBJ_CROWD_PERSON:
            return obj->sub.crowd_extra.data;
        case LEVEL_OBJ_AI_CRAFT:
            return obj->sub.ai_craft_extra.data;
        default:
            return NULL;
    }
}

s32 *level_obj_get_actor_factory(u16 *obj_type_ptr, s32 *out_group, s8 *out_priority) {
    s32 *handler;
    s32 group;
    s8 priority;
    u16 obj_type;

    obj_type = *obj_type_ptr;
    switch (obj_type) {
    case LEVEL_OBJ_DROID_FIGHTER:
    case LEVEL_OBJ_DROID_BOMBER:
    case LEVEL_OBJ_SMUGGLER_FIGHTER:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_droid_fighter_handler;
        break;
    case LEVEL_OBJ_MISSION_OBJ:
    case LEVEL_OBJ_MISSION_OBJ_ALT:
        group = 4;
        priority = 0x55;
        handler = (s32 *)&actor_mission_obj_handler;
        break;
    case LEVEL_OBJ_AI_CRAFT:
        group = 2;
        priority = 0x5A;
        handler = (s32 *)&actor_ai_craft_handler;
        break;
    case LEVEL_OBJ_BDROID:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_bdroid_handler;
        break;
    case LEVEL_OBJ_DROIDEKA:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_droideka_handler;
        break;
    case LEVEL_OBJ_WINDMILL:
        group = 2;
        priority = 0x28;
        handler = (s32 *)&actor_windmill_handler;
        break;
    case LEVEL_OBJ_COMM_TOWER:
        group = 2;
        priority = 0x28;
        handler = (s32 *)&actor_comm_tower_handler;
        break;
    case LEVEL_OBJ_STAP:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_stap_handler;
        break;
    case LEVEL_OBJ_TURRET_LASER:
    case LEVEL_OBJ_TURRET_LASER_WALL:
    case LEVEL_OBJ_TURRET_LASER_SPACE:
    case LEVEL_OBJ_TURRET_MISSILE:
    case LEVEL_OBJ_TURRET_MISSILE_WALL:
    case LEVEL_OBJ_TURRET_QUAD_LASER:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_turret_handler;
        break;
    case LEVEL_OBJ_MINE:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_mine_handler;
        break;
    case LEVEL_OBJ_CROWD_PERSON:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_crowd_person_handler;
        break;
    case LEVEL_OBJ_DSPHERE:
        group = 4;
        priority = 0x55;
        handler = (s32 *)&actor_dsphere_handler;
        break;
    case LEVEL_OBJ_AAT:
        group = 2;
        priority = 0x55;
        handler = (s32 *)&actor_aat_handler;
        break;
    case LEVEL_OBJ_DESTRUCTIBLE:
        group = 0;
        priority = 0;
        handler = (s32 *)&static_obj_destructible_handler;
        break;
    case LEVEL_OBJ_POWERUP:
        group = 2;
        priority = 0x5A;
        handler = (s32 *)&actor_powerup_handler;
        break;
    case LEVEL_OBJ_CONTROL_CORE:
        group = 2;
        priority = 0x64;
        handler = (s32 *)&actor_control_core_handler;
        break;
    case LEVEL_OBJ_STATIC_CONTROL_CORE:
        group = 0;
        priority = 0;
        handler = (s32 *)&static_obj_control_core_handler;
        break;
    case LEVEL_OBJ_BANNER:
        group = 1;
        priority = 0x64;
        handler = (s32 *)&actor_banner_handler;
        if (g_is_low_ram_4mb != 0) {
            group = 0;
            priority = 0;
            handler = NULL;
        }
        break;
    case LEVEL_OBJ_EXPLO_TRIGGER:
        group = 1;
        priority = 0x64;
        handler = (s32 *)&actor_explo_trigger_handler;
        break;
    case LEVEL_OBJ_DEBRIS_TRIGGER:
        group = 1;
        priority = 0x64;
        handler = (s32 *)&actor_debris_trigger_handler;
        break;
    default:
        group = 2;
        priority = 0x55;
        handler = NULL;
        break;
    }
    if (out_group != NULL) {
        *out_group = group;
    }
    if (out_priority != NULL) {
        *out_priority = priority;
    }
    return handler;
}

const char k_str_bstap[8] = "bstap";
const char k_str_pl_crafts_bstap[16] = "pl_crafts/bstap";
const char k_str_bdroid[8] = "bdroid";
const char k_str_feds_bdroid[12] = "feds/bdroid";
const char k_str_bdroid_st[12] = "bdroid_st";
const char k_str_feds_bdroid_st[16] = "feds/bdroid_st";
const char k_str_bdroidred[12] = "bdroidred";
const char k_str_feds_bdroidred[16] = "feds/bdroidred";
const char k_str_droideka[12] = "droideka";
const char k_str_feds_droideka[16] = "feds/droideka";
const char k_str_dsf[4] = "dsf";
const char k_str_feds_dstfghtr[16] = "feds/dstfghtr";
const char k_str_lnds[8] = "lnds";
const char k_str_feds_lander[12] = "feds/lander";
const char k_str_dbmbr[8] = "dbmbr";
const char k_str_feds_dbmbr[12] = "feds/dbmbr";
const char k_str_dsf2[8] = "dsf2";
const char k_str_feds_dsf2[12] = "feds/dsf2";
const char k_str_adsf[8] = "adsf";
const char k_str_feds_adsf[12] = "feds/adsf";
const char k_str_windmill[12] = "windmill";
const char k_str_theeds_windmill[16] = "theeds/windmill";
const char k_str_wbrg[8] = "wbrg";
const char k_str_theeds_wbrg[12] = "theeds/wbrg";
const char k_str_gian[8] = "gian";
const char k_str_pl_crafts_gian[16] = "pl_crafts/gian";
const char k_str_rcar[8] = "rcar";
const char k_str_pl_crafts_rcar[16] = "pl_crafts/rcar";
const char k_str_rcar_cnd[12] = "rcar_cnd";
const char k_str_pl_crafts_rcar_cnd[20] = "pl_crafts/rcar_cnd";
const char k_str_nstar[8] = "nstar";
const char k_str_pl_crafts_nstar[16] = "pl_crafts/nstar";
const char k_str_aat[4] = "aat";
const char k_str_pl_crafts_aat[16] = "pl_crafts/aat";
const char k_str_fspdr[8] = "fspdr";
const char k_str_pl_crafts_fspeeder[20] = "pl_crafts/fspeeder";
const char k_str_bstap2[8] = "bstap2";
const char k_str_theeds_bstap2[16] = "theeds/bstap2";
const char k_str_bstap3[8] = "bstap3";
const char k_str_feds_bstap3[12] = "feds/bstap3";
const char k_str_bstap4[8] = "bstap4";
const char k_str_theeds_bstap4[16] = "theeds/bstap4";
const char k_str_stap[8] = "stap";
const char k_str_feds_stap[12] = "feds/stap";
const char k_str_npc[4] = "npc";
const char k_str_pl_crafts_npc[16] = "pl_crafts/npc";
const char k_str_tfwc_actor_npc_wildlife[8] = "tfwc";
const char k_str_pl_crafts_tfwc[16] = "pl_crafts/tfwc";
const char k_str_nbmbr[8] = "nbmbr";
const char k_str_pl_crafts_nbmbr[16] = "pl_crafts/nbmbr";
const char k_str_swspdr[8] = "swspdr";
const char k_str_pl_crafts_swspdr[20] = "pl_crafts/swspdr";
const char k_str_npc_wng[8] = "npc_wng";
const char k_str_theeds_npc_wng[16] = "theeds/npc_wng";
const char k_str_rstar[8] = "rstar";
const char k_str_pl_crafts_rstar[16] = "pl_crafts/rstar";
const char k_str_mtrck[8] = "mtrck";
const char k_str_theeds_mtrck[16] = "theeds/mtrck";
const char k_str_bomb[8] = "bomb";
const char k_str_feds_bomb[12] = "feds/bomb";
const char k_str_sinf[8] = "sinf";
const char k_str_pl_crafts_sinf[16] = "pl_crafts/sinf";
const char k_str_smglg_actor_npc_wildlife[8] = "smglg";
const char k_str_theeds_smglg[16] = "theeds/smglg";
const char k_str_smglf[8] = "smglf";
const char k_str_theeds_smglf[16] = "theeds/smglf";
const char k_str_smglf2[8] = "smglf2";
const char k_str_theeds_smglf2[16] = "theeds/smglf2";
const char k_str_smgls1[8] = "smgls1";
const char k_str_theeds_smgls1[16] = "theeds/smgls1";
const char k_str_smgls2[8] = "smgls2";
const char k_str_theeds_smgls2[16] = "theeds/smgls2";
const char k_str_smgls_all_actor_npc_wildlife[12] = "smgls_all";
const char k_str_theeds_smgls_all[20] = "theeds/smgls_all";
const char k_str_smg2a[8] = "smg2a";
const char k_str_theeds_smg2a[16] = "theeds/smg2a";
const char k_str_smgb[8] = "smgb";
const char k_str_theeds_smgb[12] = "theeds/smgb";
const char k_str_smgb_arm[12] = "smgb_arm";
const char k_str_theeds_smgb_arm[16] = "theeds/smgb_arm";
const char k_str_civspdr[8] = "civspdr";
const char k_str_theeds_civspdr[16] = "theeds/civspdr";
const char k_str_dtc[4] = "dtc";
const char k_str_feds_dtc[12] = "feds/dtc";
const char k_str_spd[4] = "spd";
const char k_str_feds_spd[12] = "feds/spd";
const char k_str_tfc[4] = "tfc";
const char k_str_feds_tfc[12] = "feds/tfc";
const char k_str_sturt[8] = "sturt";
const char k_str_feds_sturt[12] = "feds/sturt";
const char k_str_minisat_rot_actor_npc_wildlife[12] = "minisat_rot";
const char k_str_feds_minisat_rot[20] = "feds/minisat_rot";
const char k_str_giannpv[8] = "giannpv";
const char k_str_theeds_giannpv[16] = "theeds/giannpv";
const char k_str_mtlaser[8] = "MtLaser";
const char k_str_feds_mtlaser[16] = "feds/MtLaser";
const char k_str_mtlaserw[12] = "MtLaserW";
const char k_str_feds_mtlaserw[16] = "feds/MtLaserW";
const char k_str_mtlasers[12] = "MtLaserS";
const char k_str_feds_mtlasers[16] = "feds/MtLaserS";
const char k_str_mtmissl[8] = "MtMissl";
const char k_str_feds_mtmissl[16] = "feds/MtMissl";
const char k_str_mtmisslw[12] = "MtMisslW";
const char k_str_feds_mtmisslw[16] = "feds/MtMisslW";
const char k_str_armine[8] = "armine";
const char k_str_feds_armine[12] = "feds/armine";
const char k_str_spmine[8] = "spmine";
const char k_str_feds_spmine[12] = "feds/spmine";
const char k_str_wmine[8] = "wmine";
const char k_str_feds_wmine[12] = "feds/wmine";
const char k_str_bd_cp[8] = "bd_cp";
const char k_str_genrc_bd_cp[12] = "genrc/bd_cp";
const char k_str_th_cp[8] = "th_cp";
const char k_str_genrc_th_cp[12] = "genrc/th_cp";
const char k_str_gg_cp[8] = "gg_cp";
const char k_str_genrc_gg_cp[12] = "genrc/gg_cp";
const char k_str_ps[4] = "ps";
const char k_str_genrc_ps[12] = "genrc/ps";
const char k_str_ps_over[8] = "ps_over";
const char k_str_genrc_ps_over[16] = "genrc/ps_over";
const char k_str_r_pow[8] = "r_pow";
const char k_str_genrc_r_pow[12] = "genrc/r_pow";
const char k_str_powup[8] = "powup";
const char k_str_genrc_powup[12] = "genrc/powup";
const char k_str_cgcore[8] = "cgcore";
const char k_str_feds_cgcore[12] = "feds/cgcore";
const char k_str_cgfuse[8] = "cgfuse";
const char k_str_feds_cgfuse[12] = "feds/cgfuse";
const char k_str_cglbttm1[12] = "cglbttm1";
const char k_str_feds_cglbttm1[16] = "feds/cglbttm1";
const char k_str_cglbttm2[12] = "cglbttm2";
const char k_str_feds_cglbttm2[16] = "feds/cglbttm2";
const char k_str_cgltop1[8] = "cgltop1";
const char k_str_feds_cgltop1[16] = "feds/cgltop1";
const char k_str_cgltop2[8] = "cgltop2";
const char k_str_feds_cgltop2[16] = "feds/cgltop2";
const char k_str_cgrbttm1[12] = "cgrbttm1";
const char k_str_feds_cgrbttm1[16] = "feds/cgrbttm1";
const char k_str_cgrbttm2[12] = "cgrbttm2";
const char k_str_feds_cgrbttm2[16] = "feds/cgrbttm2";
const char k_str_cgrtop1[8] = "cgrtop1";
const char k_str_feds_cgrtop1[16] = "feds/cgrtop1";
const char k_str_cgrtop2[8] = "cgrtop2";
const char k_str_feds_cgrtop2[16] = "feds/cgrtop2";
const char k_str_quadlsr01[12] = "quadlsr01";
const char k_str_feds_quadlsr01[16] = "feds/quadlsr01";
const char k_str_hanger_b[12] = "hanger_b";
const char k_str_theeds_hanger_b[16] = "theeds/hanger_b";
const char k_str_hangar_a[12] = "hangar_a";
const char k_str_theeds_hangar_a[16] = "theeds/hangar_a";
const char k_str_gungan[8] = "gungan";
const char k_str_theeds_gungan[16] = "theeds/gungan";
const char k_str_kaadu[8] = "kaadu";
const char k_str_theeds_kaadu[16] = "theeds/kaadu";
const char k_str_nuna[8] = "nuna";
const char k_str_theeds_nuna[12] = "theeds/nuna";
const char k_str_peko[8] = "peko";
const char k_str_theeds_peko[12] = "theeds/peko";
const char k_str_pncl[8] = "pncl";
const char k_str_theeds_pncl[12] = "theeds/pncl";
const char k_str_theeds_theedian[16] = "theeds/theedian";
const char k_str_theeds_theedian_st[20] = "theeds/theedian_st";
const char k_str_panaka[8] = "panaka";
const char k_str_theeds_panaka[16] = "theeds/panaka";
const char k_str_urosia[8] = "urosia";
const char k_str_theeds_urosia[16] = "theeds/urosia";
const char k_str_tree_a[8] = "tree_a";
const char k_str_theeds_tree_a[16] = "theeds/tree_a";
const char k_str_tree_b[8] = "tree_b";
const char k_str_theeds_tree_b[16] = "theeds/tree_b";
const char k_str_tree_c[8] = "tree_c";
const char k_str_theeds_tree_c[16] = "theeds/tree_c";
const char k_str_tree_d[8] = "tree_d";
const char k_str_theeds_tree_d[16] = "theeds/tree_d";
const char k_str_tree_e[8] = "tree_e";
const char k_str_theeds_tree_e[16] = "theeds/tree_e";
const char k_str_tree_f[8] = "tree_f";
const char k_str_theeds_tree_f[16] = "theeds/tree_f";
const char k_str_sw_tree_a[12] = "sw_tree_a";
const char k_str_theeds_sw_tree_a[20] = "theeds/sw_tree_a";
const char k_str_sw_tree_b[12] = "sw_tree_b";
const char k_str_theeds_sw_tree_b[20] = "theeds/sw_tree_b";
const char k_str_sw_trunk_a[12] = "sw_trunk_a";
const char k_str_theeds_sw_trunk_a[20] = "theeds/sw_trunk_a";
const char k_str_sw_bush_a[12] = "sw_bush_a";
const char k_str_theeds_sw_bush_a[20] = "theeds/sw_bush_a";
const char k_str_sw_bush_b[12] = "sw_bush_b";
const char k_str_theeds_sw_bush_b[20] = "theeds/sw_bush_b";
const char k_str_gbbs_lg[8] = "gbbs_lg";
const char k_str_feds_gbbs_lg[16] = "feds/gbbs_lg";
const char k_str_rhv1_lodf[12] = "rhv1_lodf";
const char k_str_theeds_rhv1_lodf[20] = "theeds/rhv1_lodF";
const char k_str_rhv2_lodf[12] = "rhv2_lodf";
const char k_str_theeds_rhv2_lodf[20] = "theeds/rhv2_lodF";
const char k_str_rnhd2[8] = "rnhd2";
const char k_str_theeds_rnhd2[16] = "theeds/rnhd2";
const char k_str_rnhd3[8] = "rnhd3";
const char k_str_theeds_rnhd3[16] = "theeds/rnhd3";
const char k_str_bstap_02[12] = "bstap_02";
const char k_str_feds_bstap_02[16] = "feds/bstap_02";
const char k_str_nstar_02[12] = "nstar_02";
const char k_str_feds_nstar_02[16] = "feds/nstar_02";
const char k_str_brdg_mna_brna[16] = "brdg_mna_brna";
const char k_str_theeds_brdg_mna_brna[24] = "theeds/brdg_mna_brna";
const char k_str_brdg_mna_brnb[16] = "brdg_mna_brnb";
const char k_str_theeds_brdg_mna_brnb[24] = "theeds/brdg_mna_brnb";
const char k_str_brdg_mna_brnc[16] = "brdg_mna_brnc";
const char k_str_theeds_brdg_mna_brnc[24] = "theeds/brdg_mna_brnc";
const char k_str_brdg_ntb[12] = "brdg_ntb";
const char k_str_theeds_brdg_ntb[16] = "theeds/brdg_ntb";
const char k_str_ccs[4] = "ccs";
const char k_str_theeds_ccs[12] = "theeds/ccs";
const char k_str_ntc[4] = "ntc";
const char k_str_theeds_ntc[12] = "theeds/ntc";
const char k_str_rpc[4] = "rpc";
const char k_str_theeds_rpc[12] = "theeds/rpc";
const char k_str_taxi[8] = "taxi";
const char k_str_theeds_taxi[12] = "theeds/taxi";
const char k_str_banner[8] = "banner";
const char k_str_genrc_banner[16] = "genrc/banner";
const char k_str_banner_new03[16] = "banner_new03";
const char k_str_cssphere_actor_npc_wildlife[12] = "cssphere";
const char k_str_genrc_cssphere[16] = "genrc/cssphere";
const char k_str_cp4_fncb[12] = "cp4_fncb";
const char k_str_genrc_cp4_fncb[16] = "genrc/cp4_fncb";
const char k_str_rbd_sph[8] = "rbd_sph";
const char k_str_genrc_rbd_sph[16] = "genrc/rbd_sph";
const char k_str_dcstracbeam_actor_npc_wildlife[12] = "dcstracbeam";
const char k_str_genrc_dcstracbeam[20] = "genrc/dcstracbeam";
const char k_str_lec[4] = "lec";
const char k_str_genrc_leclogo[16] = "genrc/leclogo";
const char k_str_lec_no_gguy[12] = "lec_no_gguy";
const char k_str_fedbase[8] = "fedbase";
const char k_str_feds_fedbase[16] = "feds/fedbase";
const char k_str_sch_twr[8] = "sch_twr";
const char k_str_feds_sch_twr[16] = "feds/sch_twr";
const char k_str_cnvy_lod_2_actor_npc_wildlife[12] = "cnvy_lod_2";
const char k_str_feds_cnvy_lod_2[16] = "feds/cnvy_lod_2";
const char k_str_fl001[8] = "fl001";
const char k_str_theeds_fl001[16] = "theeds/fl001";
const char k_str_fl002[8] = "fl002";
const char k_str_theeds_fl002[16] = "theeds/fl002";
const char k_str_fl003[8] = "fl003";
const char k_str_theeds_fl003[16] = "theeds/fl003";
const char k_str_fl004[8] = "fl004";
const char k_str_theeds_fl004[16] = "theeds/fl004";
const char k_str_fl005[8] = "fl005";
const char k_str_theeds_fl005[16] = "theeds/fl005";
const char k_str_fl006[8] = "fl006";
const char k_str_theeds_fl006[16] = "theeds/fl006";
const char k_str_fl007[8] = "fl007";
const char k_str_theeds_fl007[16] = "theeds/fl007";
const char k_str_fl008[8] = "fl008";
const char k_str_theeds_fl008[16] = "theeds/fl008";
const char k_str_fl009[8] = "fl009";
const char k_str_theeds_fl009[16] = "theeds/fl009";
const char k_str_fl010[8] = "fl010";
const char k_str_theeds_fl010[16] = "theeds/fl010";
const char k_str_fl011[8] = "fl011";
const char k_str_theeds_fl011[16] = "theeds/fl011";
const char k_str_fl012[8] = "fl012";
const char k_str_theeds_fl012[16] = "theeds/fl012";
const char k_str_r1[4] = "r1";
const char k_str_theeds_r1[12] = "theeds/r1";
const char k_str_r2[4] = "r2";
const char k_str_theeds_r2[12] = "theeds/r2";
const char k_str_r3[4] = "r3";
const char k_str_theeds_r3[12] = "theeds/r3";
const char k_str_r4[4] = "r4";
const char k_str_theeds_r4[12] = "theeds/r4";
const char k_str_k1[4] = "k1";
const char k_str_theeds_k1[12] = "theeds/k1";
const char k_str_wk1[4] = "wk1";
const char k_str_theeds_wk1[12] = "theeds/wk1";
const char k_str_wk2[4] = "wk2";
const char k_str_theeds_wk2[12] = "theeds/wk2";
const char k_str_wk3[4] = "wk3";
const char k_str_theeds_wk3[12] = "theeds/wk3";
const char k_str_wk4[4] = "wk4";
const char k_str_theeds_wk4[12] = "theeds/wk4";
const char k_str_wl01[8] = "wl01";
const char k_str_theeds_wl01[12] = "theeds/wl01";
const char k_str_wl02[8] = "wl02";
const char k_str_theeds_wl02[12] = "theeds/wl02";
const char k_str_wl03[8] = "wl03";
const char k_str_theeds_wl03[12] = "theeds/wl03";
const char k_str_wl04[8] = "wl04";
const char k_str_theeds_wl04[12] = "theeds/wl04";
const char k_str_wl05[8] = "wl05";
const char k_str_theeds_wl05[12] = "theeds/wl05";
const char k_str_bw[4] = "bw";
const char k_str_theeds_bw[12] = "theeds/bw";
const char k_str_bw_fxt[8] = "bw_fxt";
const char k_str_theeds_bw_fxt[16] = "theeds/bw_fxt";
const char k_str_c_01[8] = "c_01";
const char k_str_theeds_c_01[12] = "theeds/c_01";
const char k_str_c_02[8] = "c_02";
const char k_str_theeds_c_02[12] = "theeds/c_02";
const char k_str_c_03[8] = "c_03";
const char k_str_theeds_c_03[12] = "theeds/c_03";
const char k_str_c_04[8] = "c_04";
const char k_str_theeds_c_04[12] = "theeds/c_04";
const char k_str_f_01[8] = "f_01";
const char k_str_theeds_f_01[12] = "theeds/f_01";
const char k_str_f_02[8] = "f_02";
const char k_str_theeds_f_02[12] = "theeds/f_02";
const char k_str_f_03[8] = "f_03";
const char k_str_theeds_f_03[12] = "theeds/f_03";
const char k_str_f_04[8] = "f_04";
const char k_str_theeds_f_04[12] = "theeds/f_04";
const char k_str_f_05[8] = "f_05";
const char k_str_theeds_f_05[12] = "theeds/f_05";
const char k_str_f_06[8] = "f_06";
const char k_str_theeds_f_06[12] = "theeds/f_06";
const char k_str_f_07[8] = "f_07";
const char k_str_theeds_f_07[12] = "theeds/f_07";
const char k_str_f_08[8] = "f_08";
const char k_str_theeds_f_08[12] = "theeds/f_08";
const char k_str_f_09[8] = "f_09";
const char k_str_theeds_f_09[12] = "theeds/f_09";
const char k_str_f_10[8] = "f_10";
const char k_str_theeds_f_10[12] = "theeds/f_10";
const char k_str_f_11[8] = "f_11";
const char k_str_theeds_f_11[12] = "theeds/f_11";
const char k_str_k_01[8] = "k_01";
const char k_str_theeds_k_01[12] = "theeds/k_01";
const char k_str_l_01[8] = "l_01";
const char k_str_theeds_l_01[12] = "theeds/l_01";
const char k_str_l_02[8] = "l_02";
const char k_str_theeds_l_02[12] = "theeds/l_02";
const char k_str_l_03[8] = "l_03";
const char k_str_theeds_l_03[12] = "theeds/l_03";
const char k_str_l_04[8] = "l_04";
const char k_str_theeds_l_04[12] = "theeds/l_04";
const char k_str_l_05[8] = "l_05";
const char k_str_theeds_l_05[12] = "theeds/l_05";
const char k_str_pl_01[8] = "pl_01";
const char k_str_theeds_pl_01[16] = "theeds/pl_01";
const char k_str_pl_02[8] = "pl_02";
const char k_str_theeds_pl_02[16] = "theeds/pl_02";
const char k_str_pl_03[8] = "pl_03";
const char k_str_theeds_pl_03[16] = "theeds/pl_03";
const char k_str_pl_04[8] = "pl_04";
const char k_str_theeds_pl_04[16] = "theeds/pl_04";
const char k_str_pl_05[8] = "pl_05";
const char k_str_theeds_pl_05[16] = "theeds/pl_05";
const char k_str_pr_01[8] = "pr_01";
const char k_str_theeds_pr_01[16] = "theeds/pr_01";
const char k_str_pr_02[8] = "pr_02";
const char k_str_theeds_pr_02[16] = "theeds/pr_02";
const char k_str_pr_03[8] = "pr_03";
const char k_str_theeds_pr_03[16] = "theeds/pr_03";
const char k_str_pr_04[8] = "pr_04";
const char k_str_theeds_pr_04[16] = "theeds/pr_04";
const char k_str_r_01[8] = "r_01";
const char k_str_theeds_r_01[12] = "theeds/r_01";
const char k_str_r_02[8] = "r_02";
const char k_str_theeds_r_02[12] = "theeds/r_02";
const char k_str_r_03[8] = "r_03";
const char k_str_theeds_r_03[12] = "theeds/r_03";
const char k_str_wk_01[8] = "wk_01";
const char k_str_theeds_wk_01[16] = "theeds/wk_01";
const char k_str_wk_02[8] = "wk_02";
const char k_str_theeds_wk_02[16] = "theeds/wk_02";
const char k_str_wk_03[8] = "wk_03";
const char k_str_theeds_wk_03[16] = "theeds/wk_03";
const char k_str_wk_04[8] = "wk_04";
const char k_str_theeds_wk_04[16] = "theeds/wk_04";

static inline s32 get_flag_id(s32 val) {
    if (val != 0 && (val & SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16) {
        if ((val >> 16) == 2) {
            return val & SCRIPT_FLAG_ID_MASK;
        }
        return (val & SCRIPT_FLAG_ID_MASK) + SCRIPT_DIFF_FLAG_BASE;
    }
    return 0;
}

static inline s32 check_flag(s32 id) {
    if (id >= 1 && id < SCRIPT_DIFF_FLAG_BASE) {
        return (g_script_flags[((u32)id >> 5) & 3] & (1 << (id & SCRIPT_FLAG_BIT_MASK))) != 0;
    }
    return ai_difficulty_to_index(id - SCRIPT_DIFF_FLAG_BASE);
}

static inline s32 get_var_id(s32 val) {
    s32 is_var = (val != 0 && (val & SCRIPT_REF_IDX_MASK) != INVALID_IDX_U16 && (val >> 16) == 3);
    if (is_var) {
        return val & SCRIPT_FLAG_ID_MASK;
    }
    return 0;
}

s32 level_obj_check_spawn_cond(void *ptr) {
    SpawnCondBlock *entry;
    s32 id;

    entry = level_obj_get_spawn_cond(ptr);
    if (entry == NULL) {
        return 1;
    }

    id = get_flag_id(entry->flag_cond);
    if (id != 0) {
        if (!check_flag(id)) {
            return 0;
        }
    }

    id = get_var_id(entry->var_cond);
    if (id != 0) {
        if (g_script_vars[id & SCRIPT_FLAG_ID_MASK] < entry->var_min) {
            return 0;
        }
    }

    return 1;
}

s32 model_asset_load_by_name(const char *model_name) {

    char buf[0x80];
    s32 i;
    u32 flags;
    u32 tex_flags;

    if (hob_model_find(model_name) != 0) {
        return 0;
    }

    for (i = 0; F5_PTR_GET(k_model_asset_table[i].key, const char) != NULL; i++) {
        if (string_compare_strlen_bound(F5_PTR_GET(k_model_asset_table[i].key, const char), model_name) == 0) {
            name_table_entry_walk(buf, F5_PTR_GET(k_model_asset_table[i].name, const char));
            if (g_is_low_ram_4mb != 0) {
                sprintf(buf, "%slo_HOB", F5_PTR_GET(k_model_asset_table[i].name, const char));
                if (drive_entry_kind_lookup(F5_PTR(void, g_data_drive), buf) != 0) {
                    sprintf(buf, "%slo", F5_PTR_GET(k_model_asset_table[i].name, const char));
                } else {
                    name_table_entry_walk(buf, F5_PTR_GET(k_model_asset_table[i].name, const char));
                }
            }

            flags = k_model_asset_table[i].load_flags;
            if (g_is_low_ram_4mb == 0 && (flags & MODEL_LOAD_FLAG_HIRES_MASK) == MODEL_LOAD_FLAG_HIRES_ELIGIBLE) {
                flags = (flags & ~MODEL_LOAD_FLAG_HIRES_ELIGIBLE) | 1;
            }
            flags &= ~MODEL_LOAD_FLAG_NO_UPGRADE;

            if (g_current_level_id != LEVEL_ATTRACT_THEED) {
                hob_model_load(buf, 0, flags, (g_is_low_res_mode != 0) ? (k_model_asset_table[i].tex_flags | MODEL_TEX_FLAG_LORES_FALLBACK) : k_model_asset_table[i].tex_flags,
                              k_model_asset_table[i].mem_flags, k_model_asset_table[i].pool_idx, k_model_asset_table[i].extra_flags);
            } else {
                hob_model_load(buf, 0, flags, (g_is_low_res_mode != 0) ? (k_model_asset_table[i].tex_flags | MODEL_TEX_FLAG_LORES_FALLBACK) : k_model_asset_table[i].tex_flags,
                              k_model_asset_table[i].mem_flags | MODEL_MEM_FLAG_ATTRACT_THEED, k_model_asset_table[i].pool_idx, k_model_asset_table[i].extra_flags);
            }
            return 1;
        }
    }
    return -1;
}

void spawn_grid_insert_obj(SpawnGridInsertObj *spawn_def) {

    SpawnGridInsert *grid = ((SpawnGridInsert *)F5_PTR_GET(g_spawn_grid, void));
    s32 x;
    s32 z;
    s32 cx;
    s32 cz;
    s32 cell_idx;
    u16 idx;

    if (spawn_def->flags & LEVEL_OBJ_FLAG_IN_SPAWN_GRID) {
        return;
    }

    x = (s32)((spawn_def->x - grid->min_x) * grid->inv_cell);
    z = (s32)((spawn_def->z - grid->min_z) * grid->inv_cell);
    spawn_def->flags |= LEVEL_OBJ_FLAG_IN_SPAWN_GRID;

    if (x >= 0) {
        if (x >= grid->w) {
            cx = grid->w - 1;
        } else {
            cx = x;
        }
    } else {
        cx = 0;
    }

    if (z >= 0) {
        if (z >= grid->h) {
            cz = grid->h - 1;
        } else {
            cz = z;
        }
    } else {
        cz = 0;
    }

    cell_idx = cx + cz * grid->w;

    idx = g_spawn_grid_free_head;
    g_spawn_grid_free_head = ((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
    if (g_spawn_grid_free_head != INVALID_IDX_U16) {
        ((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_grid_free_head].prev = 0xFFFF;
    }

    ((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next = grid->cells[cell_idx];
    if (((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next != INVALID_IDX_U16) {
        u16 *prev_p = (u16 *)((grid->cells[cell_idx] << 3) + (u32)((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void)));
        do {
            *prev_p = idx;
        } while (0);
    }
    grid->cells[cell_idx] = idx;
    ((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev = 0xFFFF;
    F5_PTR_SET(((SpawnGridInsertNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, void, spawn_def);
    g_pending_grid_obj_count++;
}

void spawn_grid_init(void) {

    u32 i;
    u16 w;
    u16 h;
    f32 minX;
    f32 maxX;
    f32 minZ;
    f32 maxZ;
    f32 invScale;
    SpawnInitGrid *grid;

    g_pending_grid_obj_count = 0;
    g_spawned_obj_count = 0;
    g_spawn_radius = 800.0f;
    if (g_is_indoor_sector_level != 0) {
        g_spawn_radius = 80.0f;
    }

    if (g_current_level_id == LEVEL_DROID_CONTROL_SHIP) {
        g_spawn_radius = 1300.0f;
    } else if (g_current_level_id == LEVEL_DISRUPTION_OF_COMM_4) {
        g_spawn_radius = 1200.0f;
    } else if (g_current_level_id == LEVEL_QUEENS_GAMBIT) {
        g_spawn_radius = 600.0f;
    }

    g_spawn_radius_sq = g_spawn_radius * g_spawn_radius;
    g_despawn_radius = g_spawn_radius * 1.2f;
    g_despawn_radius_sq = g_despawn_radius * g_despawn_radius;

    minX = maxX = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), 0, SpawnInitObj)->x;
    minZ = maxZ = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), 0, SpawnInitObj)->z;

    for (i = 1; i < F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->count; i++) {
        SpawnInitObj *obj = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), i, SpawnInitObj);
        if (obj->x < minX) {
            minX = obj->x;
        } else if (obj->x > maxX) {
            maxX = obj->x;
        }
        if (obj->z < minZ) {
            minZ = obj->z;
        } else if (obj->z > maxZ) {
            maxZ = obj->z;
        }
    }

    h = 1;
    if ((maxX - minX) * (maxZ - minZ) < 10.0f) {
        invScale = 0.0f;
        w = 1;
    } else {
        invScale = sqrtf(5000.0f / ((maxX - minX) * (maxZ - minZ)));
        w = (u16)(u32)((maxX - minX) * invScale);
        h = (u16)(u32)((maxZ - minZ) * invScale);
    }

    grid = heap_alloc(w * h * 2 + 0x18, 0);
    F5_PTR_SET(g_spawn_grid, void, (void *)(grid));
    grid->w = w;
    grid->h = h;
    grid->minX = minX;
    grid->maxX = maxX;
    grid->minZ = minZ;
    grid->maxZ = maxZ;
    grid->invScale = invScale;
    {
        s32 row_bytes = h * 2;
        mem_fill_byte_fast(grid->cells, 0xFF, w * row_bytes);
    }

    F5_PTR_SET(g_spawn_grid_nodes, void, (void *)(heap_alloc(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->count * sizeof(SpawnInitGridNode), 0)));
    for (i = 0; i < F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->count; i++) {
        ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[i].prev = i - 1;
        ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[i].next = i + 1;
        F5_PTR_SET(((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[i].obj, SpawnInitObj, NULL);
    }
    if (i != 0) {
        ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[i - 1].next = 0xFFFF;
        ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[0].prev = 0xFFFF;
    }

    g_spawn_grid_free_head = 0;
    g_spawn_always_list_head = 0xFFFF;

    for (i = 0; i < F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->count; i++) {
        SpawnInitObj *obj = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), i, SpawnInitObj);
        if (!(obj->flags & 4)) {
            s32 *cond = level_obj_get_spawn_cond(obj);
            if (cond == NULL || *cond != 0) {
                spawn_grid_insert_obj(F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), i, SpawnInitObj));
            } else {
                SpawnInitObj *item;
                w = g_spawn_grid_free_head;
                g_spawn_grid_free_head = ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[w].next;
                if (g_spawn_grid_free_head != INVALID_IDX_U16) {
                    ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_grid_free_head].prev = 0xFFFF;
                }
                ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[w].next = g_spawn_always_list_head;
                if (g_spawn_always_list_head != INVALID_IDX_U16) {
                    ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_always_list_head].prev = w;
                }
                g_spawn_always_list_head = w;
                item = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, SpawnInitObjList)->items, SpawnInitObj *), i, SpawnInitObj);
                ((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[w].prev = 0xFFFF;
                F5_PTR_SET(((SpawnInitGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[w].obj, SpawnInitObj, item);
                item->flags |= LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
            }
        }
    }
}

void level_objects_preload_actors(void) {

    u8 buf[0x80];
    u32 visited[16];
    u32 i;

    mem_zero_dcache(visited, 8);
    mem_zero_dcache(buf, 0x60);

    for (i = 0; i < F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, PreloadObjList)->count; i++) {
        u16 *item = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, PreloadObjList)->items, u16 *), i, u16);
        if ((visited[*item >> 5] & (1 << (*item & PRELOAD_BITSET_BIT_MASK))) == 0) {
            ActorFactoryFn fn = level_obj_get_actor_factory(item, NULL, NULL);
            if (fn != NULL) {
                if (fn(buf, 6, item) != 0) {
                    visited[*item >> 5] |= 1 << (*item & PRELOAD_BITSET_BIT_MASK);
                }
            }
        }
    }

    for (i = 0; i < g_map_obj_count; i++) {
        u16 *item = F5_PTR_IDX_LOAD(F5_PTR_GET(g_map_obj_defs, void), i, u16);
        if ((visited[*item >> 5] & (1 << (*item & PRELOAD_BITSET_BIT_MASK))) == 0) {
            ActorFactoryFn fn = level_obj_get_actor_factory(item, NULL, NULL);
            if (fn != NULL) {
                if (fn((void *)i, 6, item) != 0) {
                    visited[*item >> 5] |= 1 << (*item & PRELOAD_BITSET_BIT_MASK);
                }
            }
        }
    }
}

static inline void push_and_spawn(u16 idx) {

    SpawnUpdateObj *obj;
    s32 actor_group;
    u8 actor_priority[0x40];
    s32 fn;

    if (g_spawn_grid_free_head != INVALID_IDX_U16) {
        ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_grid_free_head].prev = idx;
    }
    ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next = g_spawn_grid_free_head;
    ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev = 0xFFFF;
    g_spawn_grid_free_head = idx;
    obj = F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj);
    fn = level_obj_get_actor_factory(obj, &actor_group, actor_priority);
    if (fn != 0) {
        s32 handle = actor_create(fn, obj, actor_group, actor_priority[0]);
        obj->actor_id = handle;
        if (obj->flags & LEVEL_OBJ_FLAG_MARK_ACTOR_SPECIAL) {
            actor_get_entry(handle)->actor_flags |= ACTOR_ENTRY_FLAG_SPECIAL;
        }
    }
}

void spawn_grid_update(void) {

    SpawnUpdateGrid *grid = ((SpawnUpdateGrid *)F5_PTR_GET(g_spawn_grid, void));
    s32 x0, x1, z0, z1;
    s32 x, z, cell;
    u16 idx;

    if (g_is_cutscene_active != 0) {
        (*(SpawnFocusVec3 *)g_spawn_focus_pos) = *camera_get_active(0);
    } else {
        (*(SpawnFocusVec3 *)g_spawn_focus_pos) = *F5_PTR_GET(F5_PTR(SpawnPlayerShip, g_player_ship)->pos_ptr, SpawnFocusVec3);
    }

    {
        s32 t = (s32)(((((SpawnFocusVec3 *)g_spawn_focus_pos)->x - g_spawn_radius) - grid->minX) * grid->invCell);
        if (t >= 0) {
            if (t >= grid->width) {
                x0 = grid->width - 1;
            } else {
                x0 = t;
            }
        } else {
            x0 = 0;
        }
    }

    {
        s32 t = (s32)(((((SpawnFocusVec3 *)g_spawn_focus_pos)->x + g_spawn_radius) - grid->minX) * grid->invCell);
        if (t >= 0) {
            if (t >= grid->width) {
                x1 = grid->width - 1;
            } else {
                x1 = t;
            }
        } else {
            x1 = 0;
        }
    }

    {
        s32 t = (s32)(((((SpawnFocusVec3 *)g_spawn_focus_pos)->z - g_spawn_radius) - grid->minZ) * grid->invCell);
        if (t >= 0) {
            if (t >= grid->height) {
                z0 = grid->height - 1;
            } else {
                z0 = t;
            }
        } else {
            z0 = 0;
        }
    }

    {
        s32 t = (s32)(((((SpawnFocusVec3 *)g_spawn_focus_pos)->z + g_spawn_radius) - grid->minZ) * grid->invCell);
        if (t >= 0) {
            if (t >= grid->height) {
                z1 = grid->height - 1;
            } else {
                z1 = t;
            }
        } else {
            z1 = 0;
        }
    }

    for (z = z0; z <= z1; z++) {
        cell = x0 + z * grid->width;
        for (x = x0; x <= x1; x++, cell++) {
            idx = grid->cells[cell];
            while (idx != INVALID_IDX_U16) {
                u16 next = ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                if ((g_is_cutscene_active != 0 || F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)->cutscene_layer >= 0) &&
                    level_obj_in_despawn_range(F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)->pos_buf) != 0 &&
                    level_obj_check_spawn_cond(F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)) != 0) {
                    F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)->flags &= ~LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
                    if (next != INVALID_IDX_U16) {
                        ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[next].prev = ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev;
                    }
                    if (((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev == INVALID_IDX_U16) {
                        grid->cells[cell] = next;
                    } else {
                        ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev].next = next;
                    }
                    push_and_spawn(idx);
                    g_spawned_obj_count++;
                    g_pending_grid_obj_count--;
                }
                idx = next;
            }
        }
    }

    idx = g_spawn_always_list_head;
    {
        u32 _n = idx;
        _n = (_n ^ 1) + idx;
        _n = (_n ^ 2) + idx;
    }
    while (idx != INVALID_IDX_U16) {
        u16 next = ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
        if ((g_is_cutscene_active != 0 || F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)->cutscene_layer >= 0) &&
            level_obj_check_spawn_cond(F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)) != 0) {
            F5_PTR_GET(((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, SpawnUpdateObj)->flags &= ~LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
            if (next != INVALID_IDX_U16) {
                ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[next].prev = ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev;
            }
            if (((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev == INVALID_IDX_U16) {
                g_spawn_always_list_head = next;
            } else {
                ((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((SpawnUpdateNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev].next = next;
            }
            push_and_spawn(idx);
        }
        idx = next;
    }
}

s32 level_obj_deactivate(DeactLevelObj *actor_id_2) {

    DeactGrid *grid = ((DeactGrid *)F5_PTR_GET(g_spawn_grid, void));
    s32 *info;
    s32 i;
    u16 idx;

    if (actor_id_2->state_flags == 0) {
        actor_id_2->flags |= LEVEL_OBJ_FLAG_DEACTIVATED;
        if (actor_id_2->actor_id != INVALID_IDX_U16 && actor_id_2->actor_id >= 0) {
            if (actor_get_entry(actor_id_2->actor_id) != NULL) {
                actor_destroy(actor_id_2->actor_id);
                g_spawned_obj_count--;
                g_pending_grid_obj_count++;
            }
        }

        if (!(actor_id_2->flags & 8)) {
            info = level_obj_get_spawn_cond(actor_id_2);
            if (info != NULL && *info == 0) {
                goto scan_special;
            }
        scan_grid:
            for (i = grid->w * grid->h - 1; i >= 0; i--) {
                idx = grid->cells[i];
                while (idx != INVALID_IDX_U16) {
                    if (F5_PTR_GET(((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, void) == actor_id_2) {
                        actor_id_2->flags &= ~LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
                        if (((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev != INVALID_IDX_U16) {
                            ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev].next = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                        } else {
                            grid->cells[i] = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                        }
                        if (((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next != INVALID_IDX_U16) {
                            ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next].prev = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev;
                        }
                        ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev = 0xFFFF;
                        ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next = g_spawn_grid_free_head;
                        g_spawn_grid_free_head = idx;
                        return 1;
                    }
                    idx = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                }
            }
            goto after_grid;

        scan_special:
            idx = g_spawn_always_list_head;
            while (idx != INVALID_IDX_U16) {
                if (F5_PTR_GET(((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, void) == actor_id_2) {
                    actor_id_2->flags &= ~LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
                    if (((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev != INVALID_IDX_U16) {
                        ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev].next = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                    } else {
                        g_spawn_always_list_head = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                    }
                    if (((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next != INVALID_IDX_U16) {
                        ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next].prev = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev;
                    }
                    ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev = 0xFFFF;
                    ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next = g_spawn_grid_free_head;
                    g_spawn_grid_free_head = idx;
                    return 1;
                }
                idx = ((DeactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
            }
            goto scan_grid;
        }

    after_grid:
        if (actor_id_2->flags & 8) {
            if (actor_id_2->actor_id != INVALID_IDX_U16) {
                F5_PTR(DeactActorEntry, g_actor_entries)[actor_id_2->actor_id & ACTOR_HANDLE_IDX_MASK].active_flags &= ~3;
                return 1;
            }
        }
    }
    return 0;
}

s32 level_obj_reactivate(ReactLevelObj *ptr) {

    s32 *info;
    u16 idx;

    if (ptr->state_flags == 0 && (ptr->flags & LEVEL_OBJ_FLAG_ACTIVE_STATE_MASK) == LEVEL_OBJ_FLAG_DEACTIVATED) {
        ptr->flags &= ~LEVEL_OBJ_FLAG_DEACTIVATED;

        if (!(ptr->flags & 8)) {
            info = level_obj_get_spawn_cond(ptr);
            if (info == NULL || *info != 0) {
                spawn_grid_insert_obj(ptr);
            } else {
                idx = g_spawn_grid_free_head;
                g_spawn_grid_free_head = ((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next;
                if (g_spawn_grid_free_head != INVALID_IDX_U16) {
                    ((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_grid_free_head].prev = 0xFFFF;
                }
                ((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].next = g_spawn_always_list_head;
                if (g_spawn_always_list_head != INVALID_IDX_U16) {
                    ((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[g_spawn_always_list_head].prev = idx;
                }
                g_spawn_always_list_head = idx;
                ((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].prev = 0xFFFF;
                F5_PTR_SET(((ReactGridNode *)F5_PTR_GET(g_spawn_grid_nodes, void))[idx].obj, void, ptr);
                ptr->flags |= LEVEL_OBJ_FLAG_IN_SPAWN_GRID;
            }
        } else if (ptr->actor_id != INVALID_IDX_U16) {
            if (((g_is_cutscene_active == 0 || F5_PTR_GET(g_cutscene_spawn_override, void) != NULL) && ptr->cutscene_layer >= 0) ||
                (g_is_cutscene_active != 0 && F5_PTR_GET(g_cutscene_spawn_override, void) == NULL && ptr->cutscene_layer < 0)) {
                F5_PTR(ReactActorEntry, g_actor_entries)[ptr->actor_id & ACTOR_HANDLE_IDX_MASK].active_flags |= 3;
            }
        }
        return 1;
    }
    return 0;
}

s32 static_prop_actor_handler(StaticPropActor *actor_obj, u16 msg_id, StaticPropDef *event_data) {
    StaticPropData *sub = F5_PTR_GET(actor_obj->sub, StaticPropData);

    switch (msg_id) {
    case ACTOR_MSG_INIT: {
        PropModelInst *m = hob_inst_create(event_data->model_name, 0);
        F5_PTR_SET(sub->model, PropModelInst, m);
        if (m == NULL) {
            actor_destroy(actor_obj->actor_id);
            return 0;
        }
        sub->x = event_data->pos_x;
        sub->y = event_data->pos_y;
        sub->z = event_data->pos_z;
        m->model_flags |= HOB_MODEL_FLAG_STATIC;
        matrix_scale_init(m->xform_base + 4, event_data->scale_x, event_data->scale_y, event_data->scale_z);
        sincos_rotate_buffer_scaled(F5_PTR_GET(sub->model, PropModelInst)->xform_base + 4, event_data->rot_x);
        rot_matrix_angle_neg_call(F5_PTR_GET(sub->model, PropModelInst)->xform_base + 4, event_data->rot_y);
        rot_matrix_angle_scaled_call(F5_PTR_GET(sub->model, PropModelInst)->xform_base + 4, event_data->rot_z);
        vec3_add_inplace(F5_PTR_GET(sub->model, PropModelInst)->xform_base + 4, sub->x, sub->y, sub->z);
        F5_PTR_SET(actor_obj->pos_ptr, void, &sub->x);
        F5_PTR_SET(actor_obj->model_ptr, PropModelInst, F5_PTR_GET(sub->model, PropModelInst));
        actor_list_add(g_entity_list_targetable, actor_obj);
        F5_PTR_SET(sub->def_ptr, void, event_data);
        break;
    }
    case ACTOR_MSG_FREE:
        if (F5_PTR_GET(sub->model, PropModelInst) != NULL) {
            hob_inst_destroy(F5_PTR_GET(sub->model, PropModelInst));
        }
        break;
    case ACTOR_MSG_DRAW:
        hob_inst_submit_visible(event_data, F5_PTR_GET(sub->model, PropModelInst), 0, 0.5f, 3);
        break;
    case ACTOR_MSG_UPDATE:
    default:
        break;
    }
    return 1;
}

void level_objects_unload(void) {

    spline_file_close();
    heap_free(g_level_extra_buf);
    g_level_extra_buf = 0;
    heap_free(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, void));
    heap_free(F5_PTR_GET(((LevelDatState *)g_level_data)->aux_buf, void));
}

void *level_obj_get_by_index(u16 obj_idx) {

    u32 idx;

    idx = obj_idx;
    if ((idx != 0) && (F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, LevelDatHeader)->count6 >= idx)) {
        return F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, LevelDatHeader)->list6, void *), idx - 1, void);
    }
    return NULL;
}

void *level_obj_get_ai_data(LevelObjRecord *obj) {
    switch (obj->type) {
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_BDROID:
        case LEVEL_OBJ_DROIDEKA:
        case LEVEL_OBJ_STAP:
        case LEVEL_OBJ_AAT:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            return obj->sub.turret_extra.data;
        case LEVEL_OBJ_MISSION_OBJ:
            return obj->sub.mission_ai.data;
        case LEVEL_OBJ_MISSION_OBJ_ALT:
            return obj->sub.mission_alt_ai.data;
        case LEVEL_OBJ_MINE:
            return obj->sub.mission_alt_extra.data;
        case LEVEL_OBJ_CROWD_PERSON:
            return obj->sub.droideka_extra.data;
        case LEVEL_OBJ_AI_CRAFT:
            return obj->sub.crowd_extra.data;
        default:
            return NULL;
    }
}

void *level_obj_get_path_data(LevelObjRecord *obj) {
    switch (obj->type) {
        case LEVEL_OBJ_DROID_FIGHTER:
        case LEVEL_OBJ_DROID_BOMBER:
        case LEVEL_OBJ_STAP:
        case LEVEL_OBJ_SMUGGLER_FIGHTER:
            return obj->sub.heavy_extra.data;
        case LEVEL_OBJ_MISSION_OBJ:
            return obj->sub.mission_path.data;
        case LEVEL_OBJ_MISSION_OBJ_ALT:
            return obj->sub.ai_craft_extra.data;
        case LEVEL_OBJ_AI_CRAFT:
            return obj->sub.droideka_extra.data;
        default:
            return NULL;
    }
}

s32 level_obj_get_max_health(HealthLevelObj *actor_id_2) {

    HealthCondBlock *ret = level_obj_get_spawn_cond(actor_id_2);

    if (ret != NULL) {
        return ret->max_health;
    }
    switch (actor_id_2->type) {
    case LEVEL_OBJ_WINDMILL:
    case LEVEL_OBJ_STATIC_CONTROL_CORE:
    case LEVEL_OBJ_EXPLO_TRIGGER:
    case LEVEL_OBJ_COMM_TOWER:
        return actor_id_2->max_health;
    case LEVEL_OBJ_PLAYER_SPAWN:
        if (actor_id_2->actor_id != INVALID_IDX_U16 && actor_get_entry(actor_id_2->actor_id) != 0) {
            return (s32)F5_PTR(PlayerMaxShield, g_player_ship)->max_shield;
        }
        return -1;
    default:
        return -1;
    }
}

void *level_obj_find_by_name(u32 name_str) {

    NamedLevelObjList *list = F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, NamedLevelObjList);
    u32 i;

    for (i = 0; i < list->count; i++) {
        NamedLevelObj *item = F5_PTR_IDX_LOAD(F5_PTR_GET(list->items, NamedLevelObj *), i, NamedLevelObj);
        if (item->name != 0 && string_compare_strlen_bound(name_str, item->name) == 0) {
            return item;
        }
    }
    return NULL;
}

NamedSplineObj *level_spline_find_by_name(NamedSplineList *spline_list, SplineLookupOut *out_info, u32 name_str) {

    u32 i;
    NamedSplineObj *found;

    i = 0;
    if (spline_list->count != 0) {
        do {
            NamedSplineObj *item = F5_PTR_IDX_LOAD(F5_PTR_GET(spline_list->items, NamedSplineObj *), i, NamedSplineObj);
            if (item->name != 0 && string_compare_strlen_bound(name_str, item->name) == 0) {
                found = item;
                goto done;
            }
            i++;
        } while (i < spline_list->count);
    }
    found = NULL;
done:
    if (found != NULL && out_info != NULL) {
        out_info->num_knots = found->num_knots;
        F5_PTR_SET(out_info->knots, s32, F5_PTR_GET(found->knots, s32));
        out_info->total_len = F5_PTR_GET(found->knots, s32)[found->num_knots - 2];
    }
    return found;
}

s32 level_obj_spawn_immediate(SpawnUpdateObj *obj) {

    u8 actor_priority;
    s32 actor_group;
    s32 callback;
    s32 actor_id;
    SpawnedActorEntry *actor_entry;

    actor_id = 0xFFFF;
    callback = level_obj_get_actor_factory(obj, &actor_group, &actor_priority);
    if (callback != 0) {
        actor_id = actor_create(callback, obj, actor_group, actor_priority);
        obj->actor_id = actor_id;
        if (obj->flags & LEVEL_OBJ_FLAG_MARK_ACTOR_SPECIAL) {
            actor_entry = actor_get_entry(actor_id);
            actor_entry->actor_flags |= ACTOR_ENTRY_FLAG_SPECIAL;
        }
    }
    return actor_id;
}

s32 level_obj_in_despawn_range(RangeVec3 *vec) {

    f32 x1;
    f32 x2;
    f32 z1;
    f32 z2;
    f32 d;
    f32 sum;

    if (g_is_cutscene_active != 0) {
        return 1;
    }
    x1 = vec->x;
    x2 = ((RangeVec3 *)g_spawn_focus_pos)->x;
    d = x1 - x2;
    sum = d * d;
    z1 = vec->z;
    z2 = ((RangeVec3 *)g_spawn_focus_pos)->z;
    d = z1 - z2;
    sum += d * d;
    return (sum > g_despawn_radius_sq) ? 0 : 1;
}

s32 level_obj_group_collect_actors(s32 *out_ids, s32 max_count, GroupLevelObj *group_obj, s32 cur_count) {

    s32 i;
    s32 *p;

    if (group_obj->type != LEVEL_OBJ_ENTITY_GROUP) {
        if (group_obj->actor_id != INVALID_IDX_U16) {
            out_ids[cur_count] = group_obj->actor_id;
            return cur_count + 1;
        }
        return cur_count;
    }
    i = 0x14;
    p = group_obj->children;
    do {
        if (*p != 0) {
            GroupLevelObj *child = F5_PTR_IDX_LOAD(F5_PTR_GET(F5_PTR_GET(((LevelDatState *)g_level_data)->hdr, GroupLevelObjList)->items, GroupLevelObj *), *p - 1, GroupLevelObj);
            if (child->actor_id != INVALID_IDX_U16) {
                if (child->type == LEVEL_OBJ_ENTITY_GROUP) {
                    g_group_collect_depth++;
                    if (g_group_collect_depth < 5) {
                        cur_count = level_obj_group_collect_actors(out_ids, max_count, child, cur_count);
                    }
                    g_group_collect_depth--;
                } else {
                    out_ids[cur_count] = child->actor_id;
                    cur_count++;
                }
                if (cur_count >= max_count) {
                    break;
                }
            }
        }
        i--;
        p++;
    } while (i > 0);
    return cur_count;
}
