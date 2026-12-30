#include "types.h"
#include "bfn_constants.h"
#include "bfn_engine_structs.h"

#define POWERUP_ACTOR_FLAGS       0x840
#define POWERUP_INST_FLAGS        0x18
#define POWERUP_STINGER_SONG_ID   0x0D
#define POWERUP_STINGER_VOLUME    0x7F
#define POWERUP_PICKUP_SFX_ID     0x6F
#define POWERUP_DESPAWN_TICKS_MAX 21

typedef enum PowerupSpawnType {
    POWERUP_SPAWN_ADV_BLASTER     = 0,
    POWERUP_SPAWN_ADV_TORPEDO     = 1,
    POWERUP_SPAWN_ADV_MISSILE     = 2,
    POWERUP_SPAWN_HOMING_MISSILE  = 3,
    POWERUP_SPAWN_ADV_SHIELDS     = 4,
    POWERUP_SPAWN_HOMING_TORPEDO  = 5,
    POWERUP_SPAWN_CLUSTER_MISSILE = 6,
    POWERUP_SPAWN_ADV_BOMBS       = 7,
    POWERUP_SPAWN_RAPID_FIRE      = 8
} PowerupSpawnType;

typedef enum PowerupAwardId {
    POWERUP_AWARD_NONE            = 0,
    POWERUP_AWARD_ADV_BLASTER     = 1,
    POWERUP_AWARD_HOMING_TORPEDO  = 2,
    POWERUP_AWARD_ADV_TORPEDO     = 3,
    POWERUP_AWARD_CLUSTER_MISSILE = 4,
    POWERUP_AWARD_ADV_MISSILE     = 5,
    POWERUP_AWARD_HOMING_MISSILE  = 6,
    POWERUP_AWARD_ADV_BOMBS       = 7,
    POWERUP_AWARD_ADV_SHIELDS     = 8,
    POWERUP_AWARD_RAPID_FIRE      = 9
} PowerupAwardId;

typedef struct {
    u8 pad_00[6];
    u16 actor_id;
    u8 pad_08[8];
    Vec3f spawn_pos;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    f32 scale;
    u8 pad_2c[0x80 - 0x2C];
    u32 powerup_type;
    f32 drop_height;
    f32 drop_speed;
    f32 bob_amp;
    f32 bob_speed;
} PowerupSpawn;

typedef struct {
    u8 pad_00[4];
    f32 m[12];
} PowerupMtxBuf;

typedef struct {
    u8 pad_00[0xC];
    F5_PTR_CELL(PowerupMtxBuf) mtx_buf;
} PowerupNode;

typedef struct {
    u8 pad_00[0x44];
    s32 flags;
    Vec3f pivot;
    Vec3f scale;
    u8 quat[0x10];
    Vec3f trans;
} PowerupAnimXform;

typedef struct {
    F5_PTR_CELL(BfnHobInst) inst;
    F5_PTR_CELL(PowerupSpawn) spawn;
    Vec3f pose;
    u8 pad_14[0x2C - 0x14];
    Vec3f vel;
    F5_PTR_CELL(PowerupNode) spin_node;
    F5_PTR_CELL(PowerupAnimXform) spin_anim;
    f32 pickup_radius;
    f32 cur_scale;
    f32 drop_height;
    f32 drop_t;
    f32 drop_speed;
    f32 drop_offset;
    f32 bob_phase;
    f32 bob_speed;
    f32 spin_deg;
    f32 hover_phase;
    f32 shrink_rate;
    s8 despawn_ticks;
    u8 collected;
} PowerupState;

extern F5_PTR_CELL(BfnPlayerCraftSlot) g_player_ship;
extern s32 g_entity_list_targetable;
extern BfnMissionOutcome g_mission_outcome;

extern void model_asset_load_by_name(const char *);
extern void pose_set_euler(Vec3f *, f32, f32, f32);
extern BfnHobInst *hob_inst_create(const char *, s32);
extern void pose_to_mtx34_scaled(void *, Vec3f *, f32);
extern void actor_list_add(s32, BfnActorEntry *);
extern PowerupNode *hob_inst_find_node_by_name(BfnHobInst *, const char *, PowerupAnimXform **);
extern void sound_push_song_group(s32);
extern void sound_load_song_data(s32);
extern void spawn_grid_insert_obj(PowerupSpawn *);
extern void hob_inst_destroy(BfnHobInst *);
extern f32 __cosf(f32);
extern f32 sinf(f32);
extern void sound_play_3d_weapon_sfx(Vec3f *, s32);
extern void music_play_stinger(s32, s32, s32);
extern f32 float_fmod_wrap(f32, f32);
extern s32 level_obj_in_despawn_range(Vec3f *);
extern void actor_destroy(s32);
extern void matrix_identity_init(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void mtx34_apply_quat(void *, void *);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void hob_inst_submit_visible(void *, BfnHobInst *, s32, f32, s32);

s32 actor_powerup_handler(BfnActorEntry *actor_obj, u16 msg_id, void *event_data) {
    PowerupState *state = F5_PTR_GET(actor_obj->state, PowerupState);
    f32 work_val;

    switch (msg_id) {
    case ACTOR_MSG_PRELOAD:
        model_asset_load_by_name("powup");
        return 1;
    case ACTOR_MSG_INIT: {
        PowerupSpawn *spawn_data = (PowerupSpawn *) event_data;
        BfnHobInst *model_inst;

        F5_PTR_SET(actor_obj->pose, Vec3f, &state->pose);
        actor_obj->flags |= POWERUP_ACTOR_FLAGS;
        pose_set_euler(&state->pose, spawn_data->rot_x, spawn_data->rot_y, spawn_data->rot_z);
        state->pose.x = spawn_data->spawn_pos.x;
        state->pose.y = spawn_data->spawn_pos.y;
        state->pose.z = spawn_data->spawn_pos.z;
        F5_PTR_SET(state->spawn, PowerupSpawn, spawn_data);
        state->vel.x = state->vel.y = state->vel.z = 0.0f;
        state->despawn_ticks = 0;

        model_inst = hob_inst_create("powup", 0);
        work_val = F5_PTR_GET(model_inst->def, BfnHobModelDef)->model_scale;
        state->cur_scale = work_val * spawn_data->scale;
        F5_PTR_SET(state->inst, BfnHobInst, model_inst);
        F5_PTR_SET(actor_obj->model, BfnHobInst, model_inst);
        model_inst->flags |= POWERUP_INST_FLAGS;
        state->drop_height = spawn_data->drop_height;
        state->drop_t = 0.0f;
        state->drop_speed = spawn_data->drop_speed;
        state->drop_offset = 0.0f;
        state->bob_phase = 0.0f;
        state->bob_speed = 0.0f;
        state->spin_deg = 0.0f;
        state->hover_phase = 0.0f;
        state->collected = 0;
        pose_to_mtx34_scaled(model_inst->world_mtx, &state->pose, state->cur_scale);
        work_val = F5_PTR_GET(state->spawn, PowerupSpawn)->scale;
        work_val *= F5_PTR_GET(F5_PTR_GET(state->inst, BfnHobInst)->def, BfnHobModelDef)->model_scale;
        state->pickup_radius = F5_PTR_GET(F5_PTR_GET(state->inst, BfnHobInst)->def, BfnHobModelDef)->bound_radius * work_val;
        actor_list_add(g_entity_list_targetable, actor_obj);
        F5_PTR_SET(state->spin_node, PowerupNode, NULL);
        F5_PTR_SET(state->spin_node, PowerupNode, hob_inst_find_node_by_name(F5_PTR_GET(state->inst, BfnHobInst), "PwrUp", &state->spin_anim));
        sound_push_song_group(POWERUP_STINGER_SONG_ID);
        sound_load_song_data(POWERUP_STINGER_SONG_ID);
        return 1;
    }
    case ACTOR_MSG_FREE:
        F5_PTR_GET(state->spawn, PowerupSpawn)->actor_id = INVALID_IDX_U16;
        if (state->collected == 0) {
            spawn_grid_insert_obj(F5_PTR_GET(state->spawn, PowerupSpawn));
        }
        hob_inst_destroy(F5_PTR_GET(state->inst, BfnHobInst));
        return 1;
    case ACTOR_MSG_UPDATE: {
        f32 dt = *(f32 *) event_data;
        if (state->collected == 0) {
            F5Vec3fPadded to_player;
            Vec3f *player_pos;
            f32 height_offset = 0.0f;
            if (state->drop_height != 0.0f) {
                state->drop_t += dt * state->drop_speed;
                if (state->drop_t > 1.0f) {
                    state->drop_t = 1.0f;
                    state->bob_speed = F5_PTR_GET(state->spawn, PowerupSpawn)->bob_speed;
                }
                state->drop_offset = (1.0f - __cosf(state->drop_t * PI_F * 0.5f)) * state->drop_height;
                height_offset += state->drop_offset;
            }
            state->bob_phase += dt * state->bob_speed;
            if (state->bob_phase > 1.0f) {
                state->bob_phase -= 2.0f;
            }
            height_offset += sinf(state->bob_phase * PI_F) * F5_PTR_GET(state->spawn, PowerupSpawn)->bob_amp;
            state->pose.y = F5_PTR_GET(state->spawn, PowerupSpawn)->spawn_pos.y - height_offset;
            player_pos = F5_PTR_GET(F5_PTR_GET(g_player_ship, BfnPlayerCraftSlot)->state, Vec3f);
            to_player.x = player_pos->x - state->pose.x;
            to_player.y = player_pos->y - state->pose.y;
            to_player.z = player_pos->z - state->pose.z;
            if (to_player.x * to_player.x + to_player.y * to_player.y + to_player.z * to_player.z <= state->pickup_radius * state->pickup_radius) {
                sound_play_3d_weapon_sfx(&state->pose, POWERUP_PICKUP_SFX_ID);
                music_play_stinger(POWERUP_STINGER_SONG_ID, 1, POWERUP_STINGER_VOLUME);
                g_mission_outcome.bonus = POWERUP_AWARD_NONE;
                switch (F5_PTR_GET(state->spawn, PowerupSpawn)->powerup_type) {
                case POWERUP_SPAWN_ADV_BLASTER:     g_mission_outcome.bonus = POWERUP_AWARD_ADV_BLASTER;
                break;
                case POWERUP_SPAWN_ADV_TORPEDO:     g_mission_outcome.bonus = POWERUP_AWARD_ADV_TORPEDO;
                break;
                case POWERUP_SPAWN_ADV_MISSILE:     g_mission_outcome.bonus = POWERUP_AWARD_ADV_MISSILE;
                break;
                case POWERUP_SPAWN_HOMING_MISSILE:  g_mission_outcome.bonus = POWERUP_AWARD_HOMING_MISSILE;
                break;
                case POWERUP_SPAWN_ADV_SHIELDS:     g_mission_outcome.bonus = POWERUP_AWARD_ADV_SHIELDS;
                break;
                case POWERUP_SPAWN_HOMING_TORPEDO:  g_mission_outcome.bonus = POWERUP_AWARD_HOMING_TORPEDO;
                break;
                case POWERUP_SPAWN_CLUSTER_MISSILE: g_mission_outcome.bonus = POWERUP_AWARD_CLUSTER_MISSILE;
                break;
                case POWERUP_SPAWN_ADV_BOMBS:       g_mission_outcome.bonus = POWERUP_AWARD_ADV_BOMBS;
                break;
                case POWERUP_SPAWN_RAPID_FIRE:      g_mission_outcome.bonus = POWERUP_AWARD_RAPID_FIRE;
                break;
                }
                state->collected = 1;
                state->shrink_rate = state->cur_scale * 0.5f;
            }
        } else {
            state->cur_scale -= state->shrink_rate;
            if (state->cur_scale <= 0.0f) {
            destroy:
                actor_destroy(actor_obj->id);
                return 1;
            }
        }
        state->spin_deg += dt * 90.0f;
        state->spin_deg = float_fmod_wrap(state->spin_deg, 360.0f);
        state->hover_phase += dt;
        if (state->hover_phase >= 1.0f) {
            state->hover_phase = 0.0f;
        }
        if (level_obj_in_despawn_range(&state->pose) != 0) {
            state->despawn_ticks = 0;
        } else {
            state->despawn_ticks++;
            if (state->despawn_ticks < POWERUP_DESPAWN_TICKS_MAX) {
                break;
            }
            goto destroy;
        }
        break;
    }
    case ACTOR_MSG_DRAW: {
        PowerupAnimXform *spin_anim = F5_PTR_GET(state->spin_anim, PowerupAnimXform);
        void *node_mtx = F5_PTR_GET(F5_PTR_GET(state->spin_node, PowerupNode)->mtx_buf, PowerupMtxBuf)->m;
        matrix_identity_init(node_mtx);
        if (spin_anim->flags & HOB_XFORM_PIVOT) {
            vec3_add_inplace(node_mtx, -spin_anim->pivot.x, -spin_anim->pivot.y, -spin_anim->pivot.z);
        }
        if (spin_anim->flags & HOB_XFORM_SCALE) {
            matrix_scale_mul(node_mtx, spin_anim->scale.x, spin_anim->scale.y, spin_anim->scale.z);
        }
        if (spin_anim->flags & HOB_XFORM_ROT) {
            mtx34_apply_quat(node_mtx, spin_anim->quat);
        }
        rot_matrix_angle_neg_call(node_mtx, state->spin_deg);
        vec3_add_inplace(node_mtx, 0.0f, sinf(2.0f * state->hover_phase * PI_F) * 0.5f, 0.0f);
        if ((spin_anim->flags & HOB_XFORM_TRANS_PIVOT) == HOB_XFORM_TRANS_PIVOT) {
            work_val = spin_anim->trans.y + spin_anim->pivot.y;
            vec3_add_inplace(node_mtx, spin_anim->trans.x + spin_anim->pivot.x, work_val, spin_anim->trans.z + spin_anim->pivot.z);
        } else if ((spin_anim->flags & HOB_XFORM_TRANS_PIVOT) == HOB_XFORM_TRANS) {
            vec3_add_inplace(node_mtx, spin_anim->trans.x, spin_anim->trans.y, spin_anim->trans.z);
        } else if (spin_anim->flags & HOB_XFORM_PIVOT) {
            vec3_add_inplace(node_mtx, spin_anim->pivot.x, spin_anim->pivot.y, spin_anim->pivot.z);
        }
        pose_to_mtx34_scaled(F5_PTR_GET(state->inst, BfnHobInst)->world_mtx, &state->pose, state->cur_scale);
        hob_inst_submit_visible(event_data, F5_PTR_GET(state->inst, BfnHobInst), 0, state->pickup_radius, 3);
        return 1;
    }
    case ACTOR_MSG_DAMAGE:
    default:
        return 0;
    }
    return 1;
}
