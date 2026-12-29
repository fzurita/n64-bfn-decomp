/* Merged Pure-C TU: overlay/game/craft_thruster_fx (16 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "ovl_enums.h"
#include "f5_fpu_intrinsics.h"
#include "craft_types.h"
#include "level_ids.h"
#include "bfn_vec3f.h"

typedef enum ContrailBoostState {
    CONTRAIL_BOOST_IDLE     = 0,
    CONTRAIL_BOOST_ACTIVE   = 1,
    CONTRAIL_BOOST_DISABLED = 2
} ContrailBoostState;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    Vec3s v[16];
} PartVerts;

typedef struct {
    Vec3f v;
    u8 pad[0x34];
} PaddedVec3f;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u32 flags;
    /* 0x0C */ u8 padC[4];
    /* 0x10 */ s32 draw_mode;
    /* 0x14 */ u8 pad14[0x10];
    /* 0x24 */ F5_PTR_CELL(Vec3s) verts;
} ThrusterPartMesh;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ThrusterPartMesh) mesh;
} ThrusterPartTag;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ThrusterPartTag) tag;
    /* 0x04 */ F5_PTR_CELL(Vec3s) out_verts;
    /* 0x08 */ Vec3s base_verts[4];
    /* 0x20 */ Vec3s center;
    /* 0x26 */ u8 vert_count;
} ThrusterGlowEntry;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f fwd;
    /* 0x18 */ Vec3f up;
    /* 0x24 */ u8 pad24[0x54];
    /* 0x78 */ f32 speed;
    /* 0x7C */ u8 pad7C[0x2B0];
    /* 0x32C */ F5_PTR_CELL(void) model_inst;
} ThrusterCraftPhys;

typedef struct {
    /* 0x00 */ u8 pad0[0x6C];
    /* 0x6C */ F5_PTR_CELL(ThrusterCraftPhys) phys;
    /* 0x70 */ f32 min_speed;
    /* 0x74 */ f32 max_speed;
    /* 0x78 */ f32 mid_speed;
    /* 0x7C */ u8 pad7C[0x118 - 0x7C];
    /* 0x118 */ s32 craft_type;
    /* 0x11C */ u32 pad11C;
    /* 0x120 */ u32 flags;
} ThrusterCraftActor;

typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ u8 ctrl_cfg[0x184];
    /* 0x1B0 */ F5_PTR_CELL(ThrusterCraftActor) players[2];
} ThrusterPlayerMgr;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ F5_PTR_CELL(void) model_inst;
    /* 0x08 */ F5_PTR_CELL(ThrusterPartTag) eng_tags[5];
    /* 0x1C */ PartVerts eng_base_verts[5];
    /* 0x1FC */ u16 flutter_idx;
    /* 0x1FE */ u16 part_cursor;
    /* 0x200 */ ThrusterGlowEntry glows[5];
    /* 0x2C8 */ f32 prev_speed;
    /* 0x2CC */ f32 cur_scale;
    /* 0x2D0 */ F5_PTR_CELL(ThrusterCraftActor) player;
    /* 0x2D4 */ f32 min_speed;
    /* 0x2D8 */ f32 max_speed;
    /* 0x2DC */ f32 sfx_cooldown;
    /* 0x2E0 */ u8 throttle_active;
} ThrusterFxState;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(const char) name;
    /* 0x04 */ u16 min_val;
    /* 0x06 */ u16 max_val;
} ExhaustFlutterEntry;

typedef struct {
    F5_PTR_CELL(const char) name;
} ThrusterModelInst;

typedef struct {
    f32 base_scale;
    f32 speed_scale_span;
    f32 accel_boost;
    f32 decel_drop;
    f32 ramp_up_rate;
    f32 ramp_down_rate;
    f32 max_accel;
} ThrusterCfg;

typedef struct {
    u16 buttons;
    s8 stickX;
    s8 stickY;
    u8 connected;
} PadData;

typedef struct {
    /* 0x00 */ u8 pad0[0x28];
    /* 0x28 */ s32 btnMask;
    /* 0x2C */ u8 pad2C[0x38];
    /* 0x64 */ s32 stickEnabled;
    /* 0x68 */ u8 pad68[0xC];
    /* 0x74 */ f32 deadzone_y;
    /* 0x78 */ u8 pad78[0xC];
    /* 0x84 */ f32 sens_y;
} CtrlCfg;

typedef struct {
    s32 tag_id;
    u8 flags;
    f32 speed_width;
    f32 speed_life;
    f32 boost_width;
    f32 boost_life;
    f32 boost_duration;
} EmitterDef;

typedef struct {
    u8 count;
    F5_PTR_CELL(EmitterDef) defs;
} EmitterCfg;

typedef struct {
    /* 0x00 */ F5_PTR_CELL(ThrusterCraftActor) veh;
    /* 0x04 */ F5_PTR_CELL(EmitterCfg) cfg;
    /* 0x08 */ F5_PTR_CELL(s32) handles[2];
    /* 0x10 */ u8 stateA;
    /* 0x11 */ u8 stateB;
    /* 0x12 */ u8 stateC;
    /* 0x14 */ s32 prevActive;
    /* 0x18 */ u8 trigger;
    /* 0x19 */ u8 prevTrigger;
    /* 0x1C */ f32 timer;
    /* 0x20 */ f32 minSpeed;
    /* 0x24 */ f32 maxSpeed;
} EngineSlot;

extern u32 g_game_state_flags;
extern EmitterCfg k_craft_contrail_cfgs[];
extern EmitterCfg k_cheat_car_contrail_cfg;
extern ThrusterCfg k_craft_thruster_cfgs[];
extern ThrusterCfg k_cheat_car_thruster_cfg;
extern Vec3f k_thruster_up_axis;
extern u8 g_game_paused;
extern PadData g_pad_slots;
extern s32 g_mission_flags;
extern u8 g_current_level_id;
extern s32 k_contrail_speed_rgba;
extern s32 k_contrail_level3_rgba;
extern s32 k_contrail_boost_rgbas[];

extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern s32 string_compare_strlen_bound(const char *, const char *);
extern ThrusterPartTag *hob_inst_find_tag_by_name(void *, const char *, ThrusterPartMesh **);
extern s32 sprintf(char *, const char *, ...);
extern void desc_chunk_list_append(ThrusterPartMesh *);
extern void c_memcpy(void *, void *, s32);
extern void quat_rotate_vector(void *, void *, void *);
extern void drive_trig_pair_step(void *, void *, f32);
extern f32 vec3_length(void *);
extern void vec3_cross(void *, void *, void *);
extern f32 three_component_dot_product(void *, void *);
extern void pc_hle_idle_forever(void);
extern unsigned int pc_hle_running_thread(void);
extern void sound_play_3d_weapon_sfx(void *, s32);
extern s32 fx_rand_int(void);
extern void heap_free(void *);
extern void actor_destroy(s32);
extern s32 camera_should_draw_player_craft(s32);
extern s32 ribbon_trail_spawn_hardpoint(void *, f32, u8, s32, s32, void *, s32);
extern void ribbon_trail_stop(s32);
void craft_contrail_init(ThrusterCraftActor *craft, u8 slot_idx, EmitterCfg *cfg);
void craft_contrail_update(u8 slot_idx, f32 dt);
f32 thruster_ctrl_get_deadzone_y(CtrlCfg *ctrl_cfg);
f32 thruster_ctrl_get_sens_y(CtrlCfg *ctrl_cfg);
void craft_contrail_free(u8 slot_idx);
void craft_contrail_set_trigger(u8 slot_idx, s8 trigger_val);

extern u8 k_craft_exhaust_flutter_tbl[];
extern u8 g_player_craft_mgr[];
extern F5Ptr32 g_player_ship;

static inline ThrusterCraftActor *get_player(ThrusterPlayerMgr *mgr, s32 player_idx) {
    if ((u32)player_idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(mgr->players[player_idx], ThrusterCraftActor);
}

void *craft_thruster_fx_create(ThrusterModelInst *model_instance, s32 player_idx) {

    char tag_name[0x40];
    ThrusterPartMesh *part_mesh;
    ThrusterFxState *fx_state;
    s32 i;
    ThrusterPartTag *part;
    ThrusterCraftActor *player;
    Vec3s *verts;

    if (player_idx > 0) {
        return NULL;
    }
    fx_state = (ThrusterFxState *)heap_alloc(sizeof(ThrusterFxState), 0);
    mem_zero_dcache(fx_state, sizeof(ThrusterFxState));
    F5_PTR_SET(fx_state->model_inst, void, model_instance);
    i = 0;
    while (F5_PTR_GET(((ExhaustFlutterEntry *)k_craft_exhaust_flutter_tbl)[i].name, const char) != NULL && string_compare_strlen_bound(F5_PTR_GET(model_instance->name, const char), F5_PTR_GET(((ExhaustFlutterEntry *)k_craft_exhaust_flutter_tbl)[i].name, const char)) != 0) {
        i++;
    }
    fx_state->flutter_idx = i;
    part = hob_inst_find_tag_by_name(model_instance, "chrome", NULL);
    if (part != NULL) {
        F5_PTR_GET(part->mesh, ThrusterPartMesh)->flags |= 8;
    }
    part = hob_inst_find_tag_by_name(model_instance, "wnd_a", NULL);
    if (part != NULL) {
        F5_PTR_GET(part->mesh, ThrusterPartMesh)->flags |= 8;
    }
    for (i = 0; i < 5; i++) {
        sprintf(tag_name, "eng_%c", 'a' + i);
        F5_PTR_SET(fx_state->eng_tags[i], ThrusterPartTag, hob_inst_find_tag_by_name(model_instance, tag_name, &part_mesh));
        if (F5_PTR_GET(fx_state->eng_tags[i], ThrusterPartTag) != NULL) {
            if (F5_PTR_GET(F5_PTR_GET(fx_state->eng_tags[i], ThrusterPartTag)->mesh, ThrusterPartMesh)->flags & 0x10) {
                desc_chunk_list_append(F5_PTR_GET(F5_PTR_GET(fx_state->eng_tags[i], ThrusterPartTag)->mesh, ThrusterPartMesh));
            }
            F5_PTR_GET(F5_PTR_GET(fx_state->eng_tags[i], ThrusterPartTag)->mesh, ThrusterPartMesh)->flags |= 0x100108;
            verts = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(fx_state->eng_tags[i], ThrusterPartTag)->mesh, ThrusterPartMesh)->verts, Vec3s);
            c_memcpy(fx_state->eng_base_verts[i].v, verts, 0x60);
            part_mesh->flags |= 0x100000;
        }
        sprintf(tag_name, "glw_%c", 'a' + i);
        F5_PTR_SET(fx_state->glows[i].tag, ThrusterPartTag, hob_inst_find_tag_by_name(model_instance, tag_name, &part_mesh));
        if (F5_PTR_GET(fx_state->glows[i].tag, ThrusterPartTag) != NULL) {
            if (F5_PTR_GET(F5_PTR_GET(fx_state->glows[i].tag, ThrusterPartTag)->mesh, ThrusterPartMesh)->flags & 0x10) {
                desc_chunk_list_append(F5_PTR_GET(F5_PTR_GET(fx_state->glows[i].tag, ThrusterPartTag)->mesh, ThrusterPartMesh));
            }
            F5_PTR_GET(F5_PTR_GET(fx_state->glows[i].tag, ThrusterPartTag)->mesh, ThrusterPartMesh)->flags |= 0x100108;
            verts = F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(fx_state->glows[i].tag, ThrusterPartTag)->mesh, ThrusterPartMesh)->verts, Vec3s);
            fx_state->glows[i].vert_count = 4;
            c_memcpy(fx_state->glows[i].base_verts, verts, 0x18);
            F5_PTR_SET(fx_state->glows[i].out_verts, Vec3s, verts);
            fx_state->glows[i].center.x = (verts[0].x + verts[1].x + verts[2].x + verts[3].x) >> 2;
            fx_state->glows[i].center.y = (verts[0].y + verts[1].y + verts[2].y + verts[3].y) >> 2;
            fx_state->glows[i].center.z = (verts[0].z + verts[1].z + verts[2].z + verts[3].z) >> 2;
            part_mesh->flags |= 0x100000;
            part_mesh->draw_mode = 0;
        }
    }
    player = get_player(((ThrusterPlayerMgr *)g_player_craft_mgr), player_idx);
    F5_PTR_SET(fx_state->player, ThrusterCraftActor, player);
    fx_state->prev_speed = F5_PTR_GET(player->phys, ThrusterCraftPhys)->speed;
    fx_state->cur_scale = 1.0f;
    fx_state->min_speed = F5_PTR_GET(((ThrusterPlayerMgr *)g_player_craft_mgr)->players[0], ThrusterCraftActor)->min_speed;
    fx_state->max_speed = F5_PTR_GET(((ThrusterPlayerMgr *)g_player_craft_mgr)->players[0], ThrusterCraftActor)->max_speed;
    if (player->craft_type != CRAFT_GIAN_SPEEDER) {
        craft_contrail_init(player, 0, &k_craft_contrail_cfgs[player->craft_type]);
    } else if (g_game_state_flags & 0x80000) {
        craft_contrail_init(player, 0, &k_cheat_car_contrail_cfg);
    } else {
        craft_contrail_init(player, 0, &k_craft_contrail_cfgs[player->craft_type]);
    }
    fx_state->throttle_active = 0;
    fx_state->sfx_cooldown = 0.5f;
    return fx_state;
}

static inline ThrusterCfg *get_cfg2(ThrusterCfg *arr) {
    return &arr[2];
}

void craft_thruster_glow_update(ThrusterFxState *craft, Vec3f *vel_vec, f32 dt) {
    f32 rot_quat[16];
    Vec3f nozzle_vecs[4];
    PaddedVec3f cross;
    ThrusterCfg *cfg;
    f32 speed;
    f32 target;
    f32 base;
    u32 i;

    {
        s32 craft_id = F5_PTR_GET(craft->player, ThrusterCraftActor)->craft_type;
        if (craft_id == 2) {
            if (g_game_state_flags & 0x80000) {
                cfg = &k_cheat_car_thruster_cfg;
            } else {
                cfg = get_cfg2(k_craft_thruster_cfgs);
            }
        } else {
            cfg = &k_craft_thruster_cfgs[craft_id];
        }
    }

    speed = vec3_length(vel_vec);
    base = cfg->base_scale + ((cfg->speed_scale_span * (speed - craft->min_speed)) / (craft->max_speed - craft->min_speed));
    target = craft->prev_speed;
    if (target < speed) {
        f32 accel = (speed - target) / dt;
        if (cfg->max_accel < accel) {
            accel = cfg->max_accel;
        }
        target = base + (accel * (cfg->accel_boost / cfg->max_accel));
    } else if (speed < target) {
        f32 decel = (target - speed) / dt;
        if (cfg->max_accel < decel) {
            decel = cfg->max_accel;
        }
        target = base - (decel * (cfg->decel_drop / cfg->max_accel));
    } else {
        target = base;
    }

    if (craft->cur_scale < target) {
        craft->cur_scale += cfg->ramp_up_rate * dt;
        if (craft->cur_scale > target) {
            craft->cur_scale = target;
        }
    } else {
        craft->cur_scale -= cfg->ramp_down_rate * dt;
        if (craft->cur_scale < target) {
            craft->cur_scale = target;
        }
    }

    for (i = 0; i < 5; i++) {
        if (F5_PTR_GET(craft->glows[i].tag, ThrusterPartTag) != NULL) {
            f32 scale = (craft->cur_scale < 2.2f) ? craft->cur_scale : 2.2f;
            Vec3s *center = &craft->glows[i].center;
            u32 j;
            f32 angle;
            for (j = 0; j < 4; j++) {
                nozzle_vecs[j].x = (f32)(craft->glows[i].base_verts[j].x - center->x) * scale;
                nozzle_vecs[j].y = (f32)(craft->glows[i].base_verts[j].y - center->y) * scale;
                nozzle_vecs[j].z = (f32)(craft->glows[i].base_verts[j].z - center->z) * scale;
            }
            if (F5_PTR_GET(craft->player, ThrusterCraftActor)->craft_type != CRAFT_SITH_INFILTRATOR) {
                angle = three_component_dot_product(&k_thruster_up_axis, &F5_PTR_GET(F5_PTR_GET(craft->player, ThrusterCraftActor)->phys, ThrusterCraftPhys)->up) * 90.0f;
            } else {
                angle = 0.0f;
            }
            vec3_cross(&cross.v, &nozzle_vecs[0], &nozzle_vecs[1]);
            drive_trig_pair_step(rot_quat, &cross.v, angle);
            for (j = 0; j < 4; j++) {
                quat_rotate_vector(rot_quat, &nozzle_vecs[j], &cross.v);
                F5_PTR_GET(craft->glows[i].out_verts, Vec3s)[j].x = (u16)center->x + (u16)cross.v.x;
                F5_PTR_GET(craft->glows[i].out_verts, Vec3s)[j].y = (u16)center->y + (u16)cross.v.y;
                F5_PTR_GET(craft->glows[i].out_verts, Vec3s)[j].z = (u16)center->z + (u16)cross.v.z;
            }
        }
    }

    craft->prev_speed = speed;
}


inline static s32 veh_has_flag(ThrusterCraftActor *veh, u32 mask)
{
  return (veh->flags & mask) == mask;
}

inline static ExhaustFlutterEntry *get_flutter(ThrusterFxState *fx_obj)
{

    ExhaustFlutterEntry *tbl = ((ExhaustFlutterEntry *)k_craft_exhaust_flutter_tbl);
    return &tbl[fx_obj->flutter_idx];
}

inline static f32 get_stick_axis(PadData *pad, CtrlCfg *cfg)
{
    f32 axis_val;
    if ((g_game_paused != 0) || (pad->connected != 1))
    {
        return 0.0f;
    }
    axis_val = 0.0f;
    if ((cfg->btnMask != 0) && (pad->buttons & cfg->btnMask))
    {
        axis_val = 1.0f;
    }
    if (cfg->stickEnabled == 0)
    {
        return axis_val;
    }
    {
        s8 rawY = pad->stickY;
        f32 fy;
        f32 dz = thruster_ctrl_get_deadzone_y(cfg) * 128.0f;
        f32 norm;
        fy = (f32) rawY;
        if (fabsf(fy) <= dz)
        {
            norm = 0.0f;
        }
        else
            if (fy < 0.0f)
        {
            fy = (fy + dz) / ((127.0f - dz) * 0.6f);
            norm = (fy < (-1.0f)) ? (-1.0f) : (fy);
        }
        else
        {
            fy = (fy - dz) / ((127.0f - dz) * 0.6f);
            norm = (fy > 1.0f) ? (1.0f) : (fy);
        }
        if (norm > 0.0f)
        {
            if (norm != 0.0f)
            {
                if (fabsf(norm) < 0.55f)
                {
                    norm *= 0.8f;
                }
                norm = norm * fabsf(norm);
                axis_val += norm * thruster_ctrl_get_sens_y(cfg);
            }
        }
    }
    return axis_val;
}

void craft_thruster_fx_update(ThrusterFxState *fx_obj, void *vel_vec, f32 dt)
{

    s16 **dst_z_ref;
    u16 amp;
    s32 i;
    if (fx_obj != ((void *) 0))
    {
        if (g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)
        {
            if (g_mission_flags & MISSION_FLAG_HANGAR_INTERIOR)
            {
                amp = (u16) (((f32) get_flutter(fx_obj)->max_val) * 4.0f);
            }
            else
            {
                amp = get_flutter(fx_obj)->min_val;
            }
        }
        else
        {
            f32 speed = vec3_length(vel_vec);
            PaddedVec3f speed_bounds;
            speed_bounds.v.x = F5_PTR(ThrusterCraftActor, g_player_ship)->min_speed;
            speed_bounds.v.y = F5_PTR(ThrusterCraftActor, g_player_ship)->mid_speed;
            speed_bounds.v.z = F5_PTR(ThrusterCraftActor, g_player_ship)->max_speed;
            if (speed < speed_bounds.v.x)
            {
                amp = get_flutter(fx_obj)->min_val;
            }
            else
                if (speed > speed_bounds.v.z)
            {
                amp = get_flutter(fx_obj)->max_val;
            }
            else
                if (speed < speed_bounds.v.y)
            {
                ExhaustFlutterEntry *range = get_flutter(fx_obj);
                amp = range->min_val + ((u32) ((((speed - speed_bounds.v.x) / (speed_bounds.v.y - speed_bounds.v.x)) * ((f32) (range->max_val - range->min_val))) * 0.5f));
            }
            else
            {
                ExhaustFlutterEntry *range = get_flutter(fx_obj);
                s32 diff = range->max_val - range->min_val;
                s32 base = range->min_val + (diff / 2);
                amp = ((u32) ((((speed - speed_bounds.v.y) / (speed_bounds.v.z - speed_bounds.v.y)) * ((f32) diff)) * 0.5f)) + base;
            }
        }
        for (i = 0; i < 2; i++)
        {
            s32 part_idx = fx_obj->part_cursor % 5;
            s32 tries = 5;
            do
            {
                if (F5_PTR_GET(fx_obj->eng_tags[part_idx], ThrusterPartTag) != ((void *) 0))
                {
                    unsigned long off = (unsigned long)(u32)part_idx * sizeof(PartVerts);
                    Vec3s *base = (Vec3s *)(off + (unsigned long)fx_obj);
                    base = ((ThrusterFxState *)base)->eng_base_verts[0].v;
                    {
                        s16 z = base->z;
                        s16 *dst_z = &F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(fx_obj->eng_tags[part_idx], ThrusterPartTag)->mesh, ThrusterPartMesh)->verts, Vec3s)->z;
                        Vec3s *src = base;
                        do
                        {
                            *(*(dst_z_ref = &dst_z)) = z - (fx_rand_int() % ((s32) amp));
                            src++;
                            dst_z += 3;
                            z = src->z;
                        }
                        while ((z - base->z) < 4);
                    }
                    break;
                }
                tries--;
                part_idx = (part_idx + 1) % 5;
            }
            while (tries > 0);
            fx_obj->part_cursor = part_idx + 1;
        }

        if (((!(g_mission_flags & MISSION_FLAG_HANGAR_ACTIVE)) && (F5_PTR_GET(((ThrusterPlayerMgr *)g_player_craft_mgr)->players[0], ThrusterCraftActor) != ((void *) 0))) && (!veh_has_flag(F5_PTR_GET(((ThrusterPlayerMgr *)g_player_craft_mgr)->players[0], ThrusterCraftActor), 0x800000)))
        {
            f32 throttle = get_stick_axis(&g_pad_slots, (CtrlCfg *) ((ThrusterPlayerMgr *)g_player_craft_mgr)->ctrl_cfg);
            if (throttle != 0.0f)
            {
                if (fx_obj->throttle_active == 0)
                {
                    craft_contrail_set_trigger(0, 1);
                    if (fx_obj->sfx_cooldown >= 0.5f)
                    {
                        ThrusterCraftActor *veh = F5_PTR_GET(fx_obj->player, ThrusterCraftActor);
                        fx_obj->sfx_cooldown = 0.0f;
                        switch ((u32)veh->craft_type)
                        {
                            case CRAFT_SWAMP_SPEEDER:
                                sound_play_3d_weapon_sfx(F5_PTR_GET(veh->phys, ThrusterCraftPhys), 0x5F);
                                break;

                            case CRAFT_STAP:

                            case CRAFT_GIAN_SPEEDER:

                            case CRAFT_FLASH_SPEEDER:
                                sound_play_3d_weapon_sfx(F5_PTR_GET(veh->phys, ThrusterCraftPhys), 0x60);
                                break;

                            default:
                                sound_play_3d_weapon_sfx(F5_PTR_GET(F5_PTR_GET(fx_obj->player, ThrusterCraftActor)->phys, ThrusterCraftPhys), 0x5E);
                                break;

                        }

                    }
                    fx_obj->throttle_active = 1;
                }
            }
            else
            {
                fx_obj->throttle_active = 0;
                fx_obj->sfx_cooldown += dt;
            }
            craft_contrail_update(0, dt);
            craft_thruster_glow_update(fx_obj, (Vec3f *)vel_vec, dt);
        }
    }
}

static __inline__ void helper_jitter(Vec3s *dst_vec, Vec3s *src, s32 mod) {
    Vec3s *cur = src;
    s16 z = cur->z;
    s16 *dst = &dst_vec->z;
    do {
        *dst = z - (fx_rand_int() % mod);
        cur++;
        dst += 3;
        z = cur->z;
    } while (z - src->z < 4);
}

void craft_thruster_fx_destroy(ThrusterFxState *fx_obj) {
    s32 i;

    if (fx_obj == NULL) {
        return;
    }
    for (i = 0; i < 5; i++) {
        if (F5_PTR_GET(fx_obj->eng_tags[i], ThrusterPartTag) != NULL) {
            helper_jitter(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(fx_obj->eng_tags[i], ThrusterPartTag)->mesh, ThrusterPartMesh)->verts, Vec3s), fx_obj->eng_base_verts[i].v, 1);
        }
        if (F5_PTR_GET(fx_obj->glows[i].tag, ThrusterPartTag) != NULL) {
            c_memcpy(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(fx_obj->glows[i].tag, ThrusterPartTag)->mesh, ThrusterPartMesh)->verts, Vec3s), fx_obj->glows[i].base_verts, 0x18);
        }
    }
    craft_contrail_free(0);
    heap_free(fx_obj);
}

extern EngineSlot g_craft_contrail_slots[];

void craft_contrail_stop_all(u8 slot_idx) {
    u8 i;
    u8 j;

    g_craft_contrail_slots[slot_idx].stateA = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < F5_PTR_GET(g_craft_contrail_slots[slot_idx].cfg, EmitterCfg)->count; j++) {
            if (F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j] != INVALID_IDX_U16) {
                actor_destroy(F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j]);
                F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j] = 0xFFFF;
            }
        }
    }
}

void craft_contrail_disable(u8 slot_idx) {
    u8 i;
    u8 j;

    g_craft_contrail_slots[slot_idx].stateA = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < F5_PTR_GET(g_craft_contrail_slots[slot_idx].cfg, EmitterCfg)->count; j++) {
            if (F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j] != INVALID_IDX_U16) {
                actor_destroy(F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j]);
                F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j] = 0xFFFF;
            }
        }
    }
}

void craft_contrail_init(ThrusterCraftActor *craft, u8 slot_idx, EmitterCfg *cfg) {

    u8 i;
    u8 j;

    F5_PTR_SET(g_craft_contrail_slots[slot_idx].cfg, EmitterCfg, cfg);
    F5_PTR_SET(g_craft_contrail_slots[slot_idx].veh, ThrusterCraftActor, craft);
    g_craft_contrail_slots[slot_idx].prevActive = 1;
    g_craft_contrail_slots[slot_idx].minSpeed = F5_PTR(ThrusterCraftActor, g_player_ship)->min_speed;
    g_craft_contrail_slots[slot_idx].maxSpeed = F5_PTR(ThrusterCraftActor, g_player_ship)->max_speed;
    if (cfg->count != 0) {
        F5_PTR_SET(g_craft_contrail_slots[slot_idx].handles[0], s32, heap_alloc(cfg->count * 4, 0));
        F5_PTR_SET(g_craft_contrail_slots[slot_idx].handles[1], s32, heap_alloc(cfg->count * 4, 0));
        for (i = 0; i < 2; i++) {
            for (j = 0; j < F5_PTR_GET(g_craft_contrail_slots[slot_idx].cfg, EmitterCfg)->count; j++) {
                F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[i], s32)[j] = 0xFFFF;
            }
        }
        craft_contrail_stop_all(slot_idx);
        g_craft_contrail_slots[slot_idx].stateA = 0;
        g_craft_contrail_slots[slot_idx].stateB = 0;
        g_craft_contrail_slots[slot_idx].trigger = 0;
        g_craft_contrail_slots[slot_idx].prevTrigger = 0;
        g_craft_contrail_slots[slot_idx].stateC = 0;
    }
}

void craft_contrail_update(u8 slot_idx, f32 dt) {
    s32 allow;
    s32 active;
    EngineSlot *slot;
    u8 i;

    switch (g_current_level_id) {
        case LEVEL_ESCAPE_FROM_THEED:
        case LEVEL_DISRUPTION_OF_COMM_4:
        case LEVEL_BATTLE_FOR_NABOO_THEED:
        case LEVEL_DROID_CONTROL_SHIP:
            allow = 0;
            break;
        default:
            allow = 1;
            break;
    }

    active = camera_should_draw_player_craft(0);
    slot = &g_craft_contrail_slots[slot_idx];

    if (F5_PTR_GET(slot->cfg, EmitterCfg)->count != 0) {
        switch (slot->stateA) {
            case CONTRAIL_BOOST_IDLE:
                if (slot->trigger != 0) {
                    for (i = 0; i < F5_PTR_GET(slot->cfg, EmitterCfg)->count; i++) {
                        if ((F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 1) && ((slot->timer = F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].boost_duration, allow != 0) || (F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 0xF0)) && active != 0) {
                            F5_PTR_GET(slot->handles[0], s32)[i] = ribbon_trail_spawn_hardpoint(
                                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->model_inst, void),
                                F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].boost_width,
                                (u8)(u32)F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].boost_life,
                                F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].tag_id,
                                0,
                                &k_contrail_boost_rgbas[F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags >> 4],
                                1);
                        }
                    }
                    slot->stateA = 1;
                    slot->prevTrigger = slot->trigger;
                }
                break;
            case CONTRAIL_BOOST_ACTIVE:
                if (slot->timer != 0.0f && (slot->timer -= dt) <= 0.0f) {
                    slot->trigger = 0;
                } else if (slot->trigger == slot->prevTrigger) {
                    break;
                }
                for (i = 0; i < F5_PTR_GET(slot->cfg, EmitterCfg)->count; i++) {
                    if (F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 1) {
                        if (F5_PTR_GET(slot->handles[0], s32)[i] != INVALID_IDX_U16) {
                            ribbon_trail_stop(F5_PTR_GET(slot->handles[0], s32)[i]);
                            F5_PTR_GET(slot->handles[0], s32)[i] = 0xFFFF;
                        }
                    }
                }
                slot->prevTrigger = 0;
                slot->stateA = 0;
                break;
            case CONTRAIL_BOOST_DISABLED:
                break;
        }

        if (allow != 0) {
            s32 fast;
            switch (F5_PTR_GET(slot->veh, ThrusterCraftActor)->craft_type) {
                case CRAFT_STAP:
                case CRAFT_N1_STARFIGHTER:
                    fast = (slot->maxSpeed * 0.75f) < F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->speed;
                    break;
                case CRAFT_NABOO_BOMBER:
                    fast = (slot->maxSpeed * 0.95f) < F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->speed;
                    break;
                case CRAFT_FLASH_SPEEDER:
                    fast = (slot->maxSpeed * 0.81f) < F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->speed;
                    break;
                case CRAFT_POLICE_CRUISER:
                case CRAFT_SITH_INFILTRATOR:
                    fast = (slot->maxSpeed * 0.85f) < F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->speed;
                    break;
                default:
                    fast = 0;
                    break;
            }

            if (fast) {
                if (slot->stateB == 0) {
                    for (i = 0; i < F5_PTR_GET(slot->cfg, EmitterCfg)->count; i++) {
                        if ((F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 2) && active != 0) {
                            F5_PTR_GET(slot->handles[1], s32)[i] = ribbon_trail_spawn_hardpoint(
                                F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->model_inst, void),
                                F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].speed_width * 0.008f,
                                (u8)(u32)(F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].speed_life * 3.0f),
                                F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].tag_id,
                                0,
                                &k_contrail_speed_rgba,
                                1);
                        }
                    }
                    slot->stateB = 1;
                }
            } else if (slot->stateB != 0) {
                for (i = 0; i < F5_PTR_GET(slot->cfg, EmitterCfg)->count; i++) {
                    if (F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 2) {
                        if (F5_PTR_GET(slot->handles[1], s32)[i] != INVALID_IDX_U16) {
                            ribbon_trail_stop(F5_PTR_GET(slot->handles[1], s32)[i]);
                            F5_PTR_GET(slot->handles[1], s32)[i] = 0xFFFF;
                        }
                    }
                }
                slot->stateB = 0;
            }

            if (g_current_level_id == LEVEL_NABOO_BAYOU && slot->stateC == 0) {
                for (i = 0; i < F5_PTR_GET(slot->cfg, EmitterCfg)->count; i++) {
                    if ((F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].flags & 4) && active != 0) {
                        F5_PTR_GET(slot->handles[1], s32)[i] = ribbon_trail_spawn_hardpoint(
                            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(slot->veh, ThrusterCraftActor)->phys, ThrusterCraftPhys)->model_inst, void),
                            F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].speed_width * 0.008f,
                            (u8)(u32)(F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].speed_life * 3.0f),
                            F5_PTR_GET(F5_PTR_GET(slot->cfg, EmitterCfg)->defs, EmitterDef)[i].tag_id,
                            0,
                            &k_contrail_level3_rgba,
                            1);
                    }
                }
                slot->stateC = 1;
            }
        }
    }

    if (slot->prevActive != 0 && active == 0) {
        craft_contrail_stop_all(slot_idx);
        g_craft_contrail_slots[slot_idx].stateA = 0;
        g_craft_contrail_slots[slot_idx].stateB = 0;
        g_craft_contrail_slots[slot_idx].trigger = 0;
        g_craft_contrail_slots[slot_idx].prevTrigger = 0;
        g_craft_contrail_slots[slot_idx].stateC = 0;
    }
    slot->prevActive = active;
}

f32 thruster_ctrl_get_deadzone_y(CtrlCfg *ctrl_cfg) {
    return ctrl_cfg->deadzone_y;
}

f32 thruster_ctrl_get_sens_y(CtrlCfg *ctrl_cfg) {
    return ctrl_cfg->sens_y;
}

void craft_thruster_jitter_verts(Vec3s *dst_verts, Vec3s *src_verts, u16 jitter_amp) {
    s16 *dst_z;
    s16 base_z;
    Vec3s *cur;

    cur = src_verts;
    base_z = src_verts->z;
    dst_z = &dst_verts->z;
    do {
        *dst_z = base_z - (fx_rand_int() % (s32)jitter_amp);
        cur++;
        base_z = cur->z;
        dst_z += 3;
    } while ((base_z - src_verts->z) < 4);
}

void craft_contrail_reset(u8 slot_idx) {
    EngineSlot *slots;
    EngineSlot *slot;

    craft_contrail_stop_all(slot_idx);
    slots = g_craft_contrail_slots;
    slot = &slots[slot_idx];
    slot->stateA = 0;
    slot->stateB = 0;
    slot->trigger = 0;
    slot->prevTrigger = 0;
    slot->stateC = 0;
}

void craft_contrail_free(u8 slot_idx) {
    if (F5_PTR_GET(g_craft_contrail_slots[slot_idx].cfg, EmitterCfg)->count != 0) {
        craft_contrail_stop_all(slot_idx);
        heap_free(F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[0], s32));
        heap_free(F5_PTR_GET(g_craft_contrail_slots[slot_idx].handles[1], s32));
    }
}

void craft_contrail_set_trigger(u8 slot_idx, s8 trigger_val) {
    g_craft_contrail_slots[slot_idx].trigger = trigger_val;
}

u8 craft_contrail_get_prev_trigger(u8 slot_idx) {
    return g_craft_contrail_slots[slot_idx].prevTrigger;
}

f32 craft_contrail_get_timer(u8 slot_idx) {
    return g_craft_contrail_slots[slot_idx].timer;
}
