/* Merged Pure-C TU: overlay/fx/weapons (6 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "ovl_enums.h"
#include "bfn_vec3f.h"

typedef enum AutoAimVerticalFilter {
    AUTOAIM_FILTER_ABOVE_ONLY = 1,
    AUTOAIM_FILTER_BELOW_ONLY = 2
} AutoAimVerticalFilter;

typedef struct {
    Vec3f scale;
    F5_PTR_CELL(void) pose;
    f32 speed;
    u32 type;
    s32 owner;
    s16 extra_param;
    u16 dmg;
} WeaponSpawnArg;
typedef struct {
    u8 pad0[0x120];
    u32 flags;
} WeaponPlayerState;
typedef struct {
    u8 pad0[0x1B0];
    F5_PTR_CELL(WeaponPlayerState) subs[2];
    s32 ids[2];
} WeaponPlayersMgr;
typedef struct {
    u8 pad0[0x4];
    u32 flags;
} WeaponGameFlags;
typedef struct {
    u16 dmg;
    u16 pad2[3];
} WeaponInfoEntry;
typedef struct {
    u8 pad0[0x8];
    s32 shotsFired;
} WeaponMissionStats;
typedef struct {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Quat;
typedef struct {
    Vec3f v;
    u8 pad[0x34];
} Vec3Pad;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
    Vec3f vel;
} WeaponAutoAimBasis;
typedef struct {
    u8 pad0[0xE];
    u16 cellIdx;
} WeaponAutoAimModel;
typedef struct {
    u8 pad0[0x8];
    F5_PTR_CELL(WeaponAutoAimBasis) basis;
    F5_PTR_CELL(WeaponAutoAimModel) model;
    u8 pad10[0x4];
    s32 id;
    u16 flags;
} WeaponAutoAimActor;
typedef struct {
    Vec3f pos;
} WeaponAutoAimSphere;
typedef struct {
    Vec3f pos;
    Vec3f fwd;
    Vec3f up;
} WeaponAimPose;
typedef struct {
    u16 dmg;
    u8 pad2[6];
} WeaponDmgInfoEntry;

extern s32 g_data_drive;
extern u8 k_str_weapons;
extern u8 k_str_lights_pal;
extern u8 k_str_weapon_info;
extern s32 k_weapon_model_names[];
extern s32 g_weapon_models[];
extern u16 g_weapon_bomb_texmat;
extern WeaponGameFlags g_game_ctx;
extern u8 g_is_indoor_sector_level;
extern WeaponMissionStats g_mission_outcome;
extern WeaponPlayersMgr g_player_craft_mgr;
extern s32 g_entity_type_lists[];

extern u32 heap_alloc(s32, s32);
extern s32 drive_ring_post_open(s32, s32, void *, s32);
extern void drive_ring_post_close(s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern void hob_model_load(void *, s32, s32, s32, s32, s32, s32);
extern s32 hob_model_find_simple(s32);
extern u32 asset_load_file(void *, s32);
extern void laser_pool_init(void);
extern u16 tex_load_single(void *, s32, s32);
extern s32 actor_create(void *, WeaponSpawnArg *, s32, s32);
extern void missile_actor_handler(void);
extern void bomb_actor_handler(void);
extern void laser_actor_handler(void);
extern void dyn_light_spawn_anim_at(Vec3f *, f32, u32, f32, s32, s32, f32);
extern void dyn_light_spawn_weapon_anim(Vec3f *, f32, u32, f32, s32, f32);
extern f32 vec3_length(Vec3f *);
extern f32 vec3_normalize(Vec3f *);
extern f32 three_component_dot_product(Vec3f *, Vec3f *);
extern WeaponAutoAimSphere *hob_inst_get_bounds(WeaponAutoAimModel *);
extern u8 *world_pvs_prefetch_sector(u16);
extern WeaponAutoAimActor *actor_get_entry(s32);
extern s32 actor_list_iter_begin(s32, s32 *);
extern s32 actor_list_iter_next(s32 *);
extern f32 math_acos_via_asin_complement(f32);
extern void vec3_cross(Vec3f *, Vec3f *, Vec3f *);
extern void drive_trig_pair_step(Quat *, Vec3f *, f32);
extern void quat_rotate_vector(Quat *, Vec3f *, Vec3f *);
extern void heap_free(void *);

extern s32 k_str_weapon_spr_tie_bomb;
extern F5_PTR_CELL(void) g_weapon_lights_pal;
extern F5_PTR_CELL(void) g_weapon_info_table;

void weapons_init(void) {

    s32 i;
    s32 fd;
    s32 model_name;

    hob_model_load(&k_str_weapons, 0, 0, 0, 0, 0, 0);
    for (i = 0; i < 14; i++) {
        model_name = k_weapon_model_names[i];
        g_weapon_models[i] = (model_name == 0) ? 0 : hob_model_find_simple(model_name);
    }
    g_weapon_bomb_texmat = tex_load_single(&k_str_weapon_spr_tie_bomb, 0, 0);
    F5_PTR_SET(g_weapon_lights_pal, void, (void *)(heap_alloc(0x400, 0)));
    fd = drive_ring_post_open(0, g_data_drive, &k_str_lights_pal, 1);
    drive_ring_post_read(0, fd, 0, 0x400, (void *)(F5_PTR_ADDR(F5_PTR_GET(g_weapon_lights_pal, void))));
    drive_ring_post_close(fd);
    F5_PTR_SET(g_weapon_info_table, void, (void *)(asset_load_file(&k_str_weapon_info, 0)));
    laser_pool_init();
}

static inline s32 is_player(WeaponPlayersMgr *p, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (id == p->ids[i]) {
            return 1;
        }
    }
    return 0;
}

static inline u32 get_player_idx(WeaponPlayersMgr *p, s32 id) {
    s32 i;
    if (id == INVALID_IDX_U16) {
        return 0x45;
    }
    for (i = 0; i < 2; i++) {
        if (id == p->ids[i]) {
            return i;
        }
    }
    return 0x45;
}

static inline WeaponPlayerState *get_sub(WeaponPlayersMgr *p, u32 idx) {
    if (idx >= 2U) {
        return NULL;
    }
    return F5_PTR_GET(p->subs[idx], WeaponPlayerState);
}

s32 weapon_fire_projectile(u32 proj_type, s32 owner_id, Vec3f *origin_pose, Vec3f *scale_vec, s32 extra_param, f32 speed, f32 dmg_mult) {

    WeaponSpawnArg spawn_arg;
    Vec3f light_pos;
    s32 is_player_owner;
    s32 wpn_info_idx;
    s32 actor_id;

    F5_PTR_SET(spawn_arg.pose, void, origin_pose);
    spawn_arg.type = proj_type;
    spawn_arg.owner = owner_id;
    spawn_arg.extra_param = (s16)extra_param;
    spawn_arg.speed = speed;

    is_player_owner = is_player(&g_player_craft_mgr, owner_id);
    if (is_player_owner != 0) {
        g_mission_outcome.shotsFired++;
    }

    switch (proj_type) {
    case PROJ_PROTON_BOMB:
    case PROJ_ENEMY_BOMB:
    case PROJ_CLUSTER_BOMB:
        wpn_info_idx = 2;
        break;
    case PROJ_PROTON_TORPEDO:
    case PROJ_ENEMY_MISSILE:
    case PROJ_ION_TORPEDO:
        wpn_info_idx = 3;
        break;
    case PROJ_CONCUSSION_MISSILE:
        wpn_info_idx = 5;
        break;
    default:
        wpn_info_idx = is_player_owner ? 7 : 0;
        break;
    }

    spawn_arg.dmg = ((WeaponInfoEntry *)F5_PTR_GET(g_weapon_info_table, void))[wpn_info_idx].dmg;
    if (scale_vec != NULL) {
        spawn_arg.scale.x = scale_vec->x;
        spawn_arg.scale.y = scale_vec->y;
        spawn_arg.scale.z = scale_vec->z;
    } else {
        spawn_arg.scale.z = 1.0f;
        spawn_arg.scale.y = 1.0f;
        spawn_arg.scale.x = 1.0f;
    }

    if (g_game_ctx.flags & GAME_OPT_CHEAT_EXPERT_MODE) {
        if (!is_player_owner) {
            u32 boosted = spawn_arg.dmg * 2;
            if (boosted > INVALID_IDX_U16_U) {
                boosted = INVALID_IDX_U16;
            }
            spawn_arg.dmg = (u16)boosted;
        } else {
            spawn_arg.dmg = (u16)(u32)((f32)spawn_arg.dmg * 0.8f);
        }
    }
    if (g_game_ctx.flags & GAME_OPT_CHEAT_ONE_HIT_KILLS) {
        spawn_arg.dmg = 1000;
    }
    spawn_arg.dmg = (u16)(u32)((f32)spawn_arg.dmg * dmg_mult);

    switch (proj_type) {
    case PROJ_ENEMY_MISSILE:
        actor_id = actor_create(&missile_actor_handler, &spawn_arg, 4, 0xC);
        break;
    case PROJ_PROTON_TORPEDO:
    case PROJ_CONCUSSION_MISSILE:
    case PROJ_ION_TORPEDO:
        actor_id = actor_create(&missile_actor_handler, &spawn_arg, 4, 0x23);
        break;
    case PROJ_ENEMY_BOMB:
        actor_id = actor_create(&bomb_actor_handler, &spawn_arg, 4, 0xC);
        break;
    case PROJ_PROTON_BOMB:
    case PROJ_CLUSTER_BOMB:
        actor_id = actor_create(&bomb_actor_handler, &spawn_arg, 4, 0x23);
        break;
    case PROJ_LASER_ALT_0:
    case PROJ_LASER_ALT_1:
        actor_id = actor_create(&laser_actor_handler, &spawn_arg, 1, 0xC);
        break;
    default:
        actor_id = actor_create(&laser_actor_handler, &spawn_arg, 1, (proj_type < 2U) ? 0x23 : 0xC);
        break;
    }

    switch (proj_type) {
    case PROJ_LASER_PLAYER_0:
    case PROJ_LASER_PLAYER_1:
    case PROJ_LASER_ENEMY_0:
    case PROJ_LASER_ENEMY_1:
    case PROJ_LASER_ALT_0:
    case PROJ_LASER_ALT_1:
    case PROJ_LASER_SCRIPT:
    case PROJ_PROTON_TORPEDO:
    case PROJ_ENEMY_MISSILE:
    case PROJ_CONCUSSION_MISSILE:
    case PROJ_ION_TORPEDO:
    default: {
        f32 light_intensity = 0.7f;
        f32 light_radius = 10.0f;
        if (is_player(&g_player_craft_mgr, owner_id)) {
            if (get_sub(&g_player_craft_mgr, get_player_idx(&g_player_craft_mgr, owner_id))->flags & 8) {
                light_intensity = 0.35f;
            }
            light_radius = 10.0f;
        } else {
            light_intensity = 0.35f;
        }
        if (g_is_indoor_sector_level != 0) {
            light_radius *= 2.0f;
        }
        light_pos = *origin_pose;
        dyn_light_spawn_anim_at(&light_pos, light_radius, proj_type, 60.0f, actor_id, 4, light_intensity);
        dyn_light_spawn_weapon_anim(&light_pos, light_radius, proj_type, 60.0f, 0, light_intensity);
        break;
    }
    case PROJ_PROTON_BOMB:
    case PROJ_ENEMY_BOMB:
    case PROJ_CLUSTER_BOMB:
        break;
    }
    return actor_id;
}

static inline s32 vis_test(u8 *bits, s32 idx) {
    return bits[(u16)idx >> 3] & (1 << (idx & 7));
}

static inline s32 vec3_is_zero(Vec3f *v) {
    if (fabsf(v->x) < 0.0001f && fabsf(v->y) < 0.0001f && fabsf(v->z) < 0.0001f) {
        return 1;
    }
    return 0;
}

s32 weapon_find_autoaim_target(u16 sector_id, WeaponAutoAimBasis *pose, Vec3f *out_aim_pos, s32 preferred_actor_id, f32 max_range, f32 min_cos_angle, f32 proj_speed, s32 *target_type_list, u8 vertical_filter) {
    Vec3Pad aim_dir;
    Vec3Pad lead_pos;
    Vec3Pad target_pos;
    Vec3Pad cone_origin;
    Vec3Pad to_target;
    s32 iter;
    f32 best_score;
    u8 *vis_bits;
    f32 min_dist;
    s32 best_id;
    s32 i;

    if (g_is_indoor_sector_level != 0) {
        if (sector_id == INVALID_IDX_U16) {
            return INVALID_IDX_U16;
        }
        vis_bits = world_pvs_prefetch_sector(sector_id);
    }

    min_dist = max_range * 0.1f;
    max_range *= 1.1f;
    best_id = INVALID_IDX_U16;
    cone_origin.v.x = pose->pos.x - pose->fwd.x * min_dist;
    cone_origin.v.y = pose->pos.y - pose->fwd.y * min_dist;
    cone_origin.v.z = pose->pos.z - pose->fwd.z * min_dist;

    for (i = 0; target_type_list[i] != INVALID_IDX_U16; i++) {
        s32 actor_id = actor_list_iter_begin(g_entity_type_lists[target_type_list[i]], &iter);
        while (actor_id != INVALID_IDX_U16) {
            WeaponAutoAimActor *actor = actor_get_entry(actor_id);
            if (!(actor->flags & 0x800)) {
                WeaponAutoAimModel *model = F5_PTR_GET(actor->model, WeaponAutoAimModel);
#ifdef PC_PORT
                /* PC_PORT: Guard model != NULL before dereferencing model->cellIdx on indoor
                 * levels (the code checks model != NULL immediately below, but N64 ignored VA 0). */
                if (g_is_indoor_sector_level != 0 && model != NULL) {
#else
                if (g_is_indoor_sector_level != 0) {
#endif
                    s32 cell = model->cellIdx;
                    if ((u16)cell != INVALID_IDX_U16 && !vis_test(vis_bits, cell)) {
                        goto next_obj;
                    }
                }
                {
                    f32 dist;
                    if (model != NULL) {
                        target_pos.v = hob_inst_get_bounds(model)->pos;
                    } else {
                        target_pos.v = F5_PTR_GET(actor->basis, WeaponAutoAimBasis)->pos;
                    }
                    aim_dir.v.x = target_pos.v.x - cone_origin.v.x;
                    aim_dir.v.y = target_pos.v.y - cone_origin.v.y;
                    aim_dir.v.z = target_pos.v.z - cone_origin.v.z;
                    to_target.v = target_pos.v;
                    to_target.v.x -= pose->pos.x;
                    to_target.v.y -= pose->pos.y;
                    to_target.v.z -= pose->pos.z;
                    dist = vec3_length(&aim_dir.v);
                    if (dist < max_range && dist > min_dist && vec3_length(&to_target.v) > 5.0f) {
                        f32 dot;
                        f32 cos_scale;
                        aim_dir.v.x /= dist;
                        aim_dir.v.y /= dist;
                        aim_dir.v.z /= dist;
                        if (proj_speed != 0.0f) {
                            f32 lead_time = dist / proj_speed;
                            lead_pos.v.x = target_pos.v.x + F5_PTR_GET(actor->basis, WeaponAutoAimBasis)->vel.x * lead_time;
                            lead_pos.v.y = target_pos.v.y + F5_PTR_GET(actor->basis, WeaponAutoAimBasis)->vel.y * lead_time;
                            lead_pos.v.z = target_pos.v.z + F5_PTR_GET(actor->basis, WeaponAutoAimBasis)->vel.z * lead_time;
                            aim_dir.v.x = lead_pos.v.x - cone_origin.v.x;
                            aim_dir.v.y = lead_pos.v.y - cone_origin.v.y;
                            aim_dir.v.z = lead_pos.v.z - cone_origin.v.z;
                            vec3_normalize(&aim_dir.v);
                        } else {
                            lead_pos.v = target_pos.v;
                        }
                        dot = three_component_dot_product(&aim_dir.v, &pose->fwd);
                        cos_scale = 1.0f;
                        if (vertical_filter == 3 && aim_dir.v.y < 0.0f) {
                            cos_scale = 1.0f - fabsf(aim_dir.v.y) * 0.01f;
                        }
                        if (dot > min_cos_angle * cos_scale) {
                            s32 candidate_id;
                            switch (vertical_filter) {
                                case AUTOAIM_FILTER_ABOVE_ONLY:
                                    if (three_component_dot_product(&pose->up, &aim_dir.v) > 0.0f) {
                                        goto next_obj;
                                    }
                                    break;
                                case AUTOAIM_FILTER_BELOW_ONLY:
                                    if (three_component_dot_product(&pose->up, &aim_dir.v) < 0.0f) {
                                        goto next_obj;
                                    }
                                    break;
                            }
                            candidate_id = actor->id;
                            if (candidate_id == preferred_actor_id) {
                                *out_aim_pos = lead_pos.v;
                                return candidate_id;
                            } else {
                                dist *= (1.0f - dot) * 180.0f + 1.0f;
                                if (best_id == INVALID_IDX_U16 || !(best_score < dist)) {
                                    best_id = candidate_id;
                                    best_score = dist;
                                    *out_aim_pos = lead_pos.v;
                                }
                            }
                        }
                    }
                }
            }
next_obj:
            actor_id = actor_list_iter_next(&iter);
        }
    }
    return best_id;
}

void weapon_aim_towards_point(WeaponAimPose *pose, Vec3f *target_pos, f32 turn_fraction) {
    Vec3f diff;
    Vec3f axis;
    Quat quat;
    f32 angle;

    diff.x = target_pos->x - pose->pos.x;
    diff.y = target_pos->y - pose->pos.y;
    diff.z = target_pos->z - pose->pos.z;

    if (vec3_is_zero(&diff)) {
        return;
    }

    vec3_normalize(&diff);
    angle = math_acos_via_asin_complement(three_component_dot_product(&pose->fwd, &diff)) * 57.29577951308232;
    if (fabsf(angle) < 0.1f) {
        return;
    }

    vec3_cross(&axis, &pose->fwd, &diff);
    angle *= turn_fraction;
    drive_trig_pair_step(&quat, &axis, angle);

    diff = pose->fwd;
    quat_rotate_vector(&quat, &diff, &pose->fwd);

    diff = pose->up;
    quat_rotate_vector(&quat, &diff, &pose->up);
}

u16 weapon_get_base_damage(s32 proj_type, s32 is_player_weapon) {

    s32 wpn_info_idx;

    switch (proj_type) {
        case PROJ_PROTON_BOMB:
        case PROJ_ENEMY_BOMB:
        case PROJ_CLUSTER_BOMB:
            wpn_info_idx = 2;
            break;
        case PROJ_PROTON_TORPEDO:
        case PROJ_ENEMY_MISSILE:
        case PROJ_ION_TORPEDO:
            wpn_info_idx = 3;
            break;
        case PROJ_CONCUSSION_MISSILE:
            wpn_info_idx = 5;
            break;
        default:
            wpn_info_idx = (is_player_weapon != 0) ? 7 : 0;
            break;
    }
    return ((WeaponDmgInfoEntry *)F5_PTR_GET(g_weapon_info_table, void))[wpn_info_idx].dmg;
}

void weapon_reload_bomb_sprite(void) {

    u16 res = tex_load_single(&k_str_weapon_spr_tie_bomb, 0, 0);
    g_weapon_bomb_texmat = res;
}

void weapons_shutdown(void) {

    heap_free(((void *)F5_PTR_GET(g_weapon_lights_pal, void)));
    F5_PTR_SET(g_weapon_lights_pal, void, (void *)(NULL));
    heap_free(((void *)F5_PTR_GET(g_weapon_info_table, void)));
    F5_PTR_SET(g_weapon_info_table, void, (void *)(NULL));
}
