/* Merged Pure-C TU: overlay/fx/anim_mgr (20 TUs, profile=gcc2951_w32_o2_4300_asn64) */
#include "types.h"
#include "bfn_constants.h"
#include "f5_fpu_intrinsics.h"
#include "bfn_vec3f.h"

typedef struct {
    f32 time;
    u8 pad4[0x3C];
} AnimKeyHdr;
typedef struct {
    s32 node_idx;
    u8 name[0xC];
    s32 pos_key_cnt;
    F5_PTR_CELL(u8) pos_keys;
    s32 rot_key_cnt;
    F5_PTR_CELL(u8) rot_keys;
} AnimBindTrack;
typedef struct {
    F5_PTR_CELL(void) model;
    char name[0x24];
    u32 count;
    F5_PTR_CELL(AnimBindTrack) entries;
    s32 event_cnt;
    F5_PTR_CELL(u8) events;
} AnimBindData;
typedef struct {
    u8 name[9];
    u8 idx;
} AnimModelNodeName;
typedef struct {
    char name[0x14];
    F5_PTR_CELL(u16) node_count_ptr;
    u8 pad18[0x14];
    F5_PTR_CELL(AnimModelNodeName) nodes;
    u8 pad30[0x10];
    F5_PTR_CELL(AnimBindData) anm;
} AnimBindModel;
typedef struct {
    u8 pad0[0x10];
    s32 pos_key_cnt;
    F5_PTR_CELL(u8) pos_keys;
    s32 rot_key_cnt;
    F5_PTR_CELL(u8) rot_keys;
} AnimLoadTrack;
typedef struct {
    s32 model;
    u8 pad4[0x24];
    u32 count;
    F5_PTR_CELL(AnimLoadTrack) entries;
    s32 event_cnt;
    F5_PTR_CELL(u8) events;
} AnimLoadData;
typedef struct {
    f32 a;
    f32 b;
    f32 c;
    f32 d;
} AnimCubicPoly;
typedef struct {
    f32 time;
    AnimCubicPoly cx;
    AnimCubicPoly cy;
    AnimCubicPoly cz;
    Vec3f exact;
} AnimCubicKey;
typedef struct {
    u8 pad0[0x10];
    s32 count0;
    F5_PTR_CELL(AnimCubicKey) keys0;
    s32 count1;
    F5_PTR_CELL(AnimCubicKey) keys1;
} AnimCubicTrack;
typedef struct {
    Vec3f v;
    u8 padC[0x34];
} PaddedVec3;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat4;
typedef struct {
    Quat4 q;
    u8 pad10[0x30];
} PaddedQuat;
typedef struct {
    f32 m[12];
} Mtx30;
typedef struct {
    Mtx30 m;
    u8 pad30[0x10];
} Mtx40;
typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Mtx30 mtx;
    /* 0x44 */ u32 flags;
    /* 0x48 */ Vec3f pivot;
    /* 0x54 */ Vec3f scale;
    /* 0x60 */ Quat4 quat;
    /* 0x70 */ Vec3f offset;
} AnimNodeDef;
typedef struct {
    F5_PTR_CELL(AnimNodeDef) def;
    u32 flags;
} AnimNodeEntry;
typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Vec3f transScale;
    /* 0x20 */ f32 startFrame;
    /* 0x24 */ f32 endFrame;
    /* 0x28 */ u32 trackCount;
               F5_PTR_CELL(u8) tracks;
} AnimPoseData;
typedef struct {
    /* 0x00 */ u8 pad0[0x14];
               F5_PTR_CELL(AnimNodeEntry) nodes;
    /* 0x18 */ u8 pad18[0x28];
               F5_PTR_CELL(AnimPoseData) anim;
} AnimModelHeader;
typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Mtx30 mtx;
} AnimInstNode;
typedef struct {
               F5_PTR_CELL(AnimModelHeader) hdr;
    /* 0x04 */ u8 pad4[0xC];
    /* 0x10 */ AnimInstNode inst[1];
} AnimModelInst;
typedef struct {
    u16 start;
    u16 end;
    u16 count;
    u16 ids[5];
} AnimClipDesc;
typedef struct {
    u16 frame;
    s16 marker_type;
    u16 param_a;
    u16 event_flag;
} AnimEventMarker;
typedef struct {
    u8 pad0[0x30];
    u32 count;
    F5_PTR_CELL(AnimEventMarker) items;
} AnimEventTable;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimEventTable) sub;
} AnimClipModel;
typedef struct {
    u16 start;
    u16 end;
    u16 count;
    u16 events[5];
} AnimPlayerClip;
typedef struct {
    u32 flags;
    F5_PTR_CELL(AnimPlayerClip) clips;
    u16 clip_idx[2];
    u16 event_idx[2];
    f32 frame[2];
    f32 speed[2];
    f32 blend;
    f32 blend_speed;
    u32 packed;
    s32 last_event_val;
} AnimPlayer;
typedef struct {
    u8 pad0[0x10];
    s32 pos_key_cnt;
    F5_PTR_CELL(u8) pos_keys;
    s32 rot_key_cnt;
    F5_PTR_CELL(u8) rot_keys;
} AnimRelocTrack;
typedef struct {
    F5_PTR_CELL(void) model;
    u8 pad4[0x24];
    u32 count;
    F5_PTR_CELL(AnimRelocTrack) entries;
    s32 event_cnt;
    F5_PTR_CELL(u8) events;
} AnimRelocData;
typedef struct {
    f32 w;
    Vec3f v;
} AnimQuat;
typedef struct {
    u8 pad0[0x20];
    f32 start_frame;
    f32 end_frame;
} AnimEndFrameData;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimEndFrameData) anm;
} AnimEndFrameModel;
typedef struct {
    F5_PTR_CELL(AnimEndFrameModel) model;
} AnimEndFrameInst;
typedef struct {
    u16 key;
    u16 a;
    u16 b;
    u16 c;
} AnimEventLookupEntry;
typedef struct {
    u8 pad0[0x30];
    u32 count;
    F5_PTR_CELL(AnimEventLookupEntry) entries;
} AnimEventLookupTable;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimEventLookupTable) inner;
} AnimEventLookupModel;
typedef struct {
    F5_PTR_CELL(AnimEventLookupModel) model;
} AnimEventLookupInst;
typedef struct {
    u16 frame;
    u16 marker_type;
    u16 param_a;
    u16 param_b;
} AnimEventRangeRec;
typedef struct {
    u8 pad0[0x30];
    u32 event_count;
    F5_PTR_CELL(AnimEventRangeRec) events;
} AnimEventRangeData;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimEventRangeData) anm;
} AnimEventRangeModel;
typedef struct {
    F5_PTR_CELL(AnimEventRangeModel) model;
} AnimEventRangeInst;
typedef struct {
    u16 frame;
    s16 marker_type;
    u16 param_a;
    u16 param_b;
} AnimClipStartEvent;
typedef struct {
    u8 pad0[0x30];
    u32 event_count;
    F5_PTR_CELL(AnimClipStartEvent) events;
} AnimClipStartData;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimClipStartData) anm;
} AnimClipStartModel;
typedef struct {
    F5_PTR_CELL(AnimClipStartModel) model;
} AnimClipStartInst;
typedef struct {
    u16 frame;
    s16 marker_type;
    u16 param_a;
    u16 param_b;
} AnimClipEndEvent;
typedef struct {
    u8 pad0[0x30];
    u32 count;
    F5_PTR_CELL(AnimClipEndEvent) entries;
} AnimClipEndData;
typedef struct {
    u8 pad0[0x40];
    F5_PTR_CELL(AnimClipEndData) anm;
} AnimClipEndModel;
typedef struct {
    F5_PTR_CELL(AnimClipEndModel) model;
} AnimClipEndInst;
typedef struct {
    u16 start_frame;
    u8 pad2[0xE];
} AnimPlayClipRef;
typedef struct {
    s32 flags;
    F5_PTR_CELL(AnimPlayClipRef) elems;
    s16 clip0;
    s16 clip1;
    s16 ev_idx0;
    s16 ev_idx1;
    f32 frame0;
    f32 frame1;
    f32 speed0;
    f32 speed1;
    f32 blend;
    f32 blend_speed;
} AnimPlayState;

extern F5_PTR_CELL(void) g_data_drive;
extern f32 g_anim_cur_frame;
extern f32 g_anim_start_frame;
extern f32 g_anim_end_frame;
extern f32 g_anim_cur_norm_t;

extern char *record_name_field_copy(char *, char *, s32);
extern s32 sprintf(char *, const char *, ...);
extern s32 drive_entry_stored_size(void *, const char *);
extern void *heap_alloc(s32, s32);
extern s32 drive_ring_post_open(s32, void *, const char *, s32);
extern void drive_ring_post_read(s32, s32, s32, s32, void *);
extern void drive_ring_post_close(s32);
extern void matrix_to_quat(void *, void *);
extern void matrix_identity_init(void *);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern void matrix_scale_mul(void *, f32, f32, f32);
extern void sincos_rotate_buffer_scaled(void *, f32);
extern void rot_matrix_angle_neg_call(void *, f32);
extern void rot_matrix_angle_scaled_call(void *, f32);
extern void quat_to_matrix_convert(void *, void *);
extern void quat_to_matrix_convert_b(void *, void *);
extern void quat_slerp_step(void *, void *, f32, void *);
extern void math_scalar_util_3(void *, void *, void *);
extern AnimClipModel *hob_model_find(s32);

static inline f32 anim_floorf(f32 x) {
    s32 i = (s32)x;
    f32 fi = (f32)i;
    if (x == fi) {
        return x;
    }
    if (x > 0.0f) {
        return fi;
    }
    return (f32)(i - 1);
}

AnimKeyHdr *anim_find_keyframe(f32 target_time, AnimKeyHdr *keys, u32 key_count) {
    f32 lo = 0.0f;
    u32 last = key_count - 1;
    f32 hi = (f32)last;

    while (hi - lo > 1.0f) {
        u32 mid = (u32)anim_floorf(lo + (hi - lo) * 0.5f);
        if (fabsf(keys[mid].time - target_time) < 0.0f) {
            return &keys[mid];
        }
        if (keys[mid].time <= target_time && (mid == last || target_time < keys[mid + 1].time)) {
            return &keys[mid];
        }
        if (keys[mid].time < target_time) {
            lo = (f32)mid;
        } else {
            hi = (f32)mid;
        }
    }

    if (keys[(u32)lo].time <= target_time + 0.0f) {
        return &keys[(u32)lo];
    }
    if (lo == hi) {
        return NULL;
    }
    if (keys[(u32)hi].time <= target_time + 0.0f) {
        return &keys[(u32)hi];
    }
    return NULL;
}

static inline void relocate_anm(AnimBindData *data) {
    u32 i;

    F5_PTR_SET(data->model, void, NULL);
    F5_PTR_SET(data->entries, AnimBindTrack, (AnimBindTrack *)((u32)F5_PTR_GET(data->entries, AnimBindTrack) + (u32)data));

    for (i = 0; i < data->count; i++) {
        AnimBindTrack *entry = &F5_PTR_GET(data->entries, AnimBindTrack)[i];
        if (entry->pos_key_cnt != 0) {
            F5_PTR_ADD(entry->pos_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->pos_keys, u8, NULL);
        }
        if (entry->rot_key_cnt != 0) {
            F5_PTR_ADD(entry->rot_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->rot_keys, u8, NULL);
        }
    }

    if (data->event_cnt != 0) {
        F5_PTR_ADD(data->events, u8, (u32)data);
    } else {
        F5_PTR_SET(data->events, u8, NULL);
    }
}

void anim_bind_model_nodes(AnimBindModel *model) {
    AnimBindData *data;
    u32 i;
    u32 j;
    u32 k;

    relocate_anm(F5_PTR_GET(model->anm, AnimBindData));

    data = F5_PTR_GET(model->anm, AnimBindData);
    F5_PTR_SET(data->model, void, model);
    record_name_field_copy(data->name, model->name, 0x10);

    for (i = 0; i < data->count; i++) {
        AnimBindTrack *entry = &F5_PTR_GET(data->entries, AnimBindTrack)[i];
        entry->node_idx = 0;
        for (j = 0; j < *F5_PTR_GET(model->node_count_ptr, u16); j++) {
            AnimModelNodeName *node = &F5_PTR_GET(model->nodes, AnimModelNodeName)[j];
            for (k = 0; k < 8 && entry->name[k] != 0 && entry->name[k] == node->name[k]; k++) {
            }
            if (entry->name[k] == node->name[k] || k == 8) {
                entry->node_idx = node->idx;
                break;
            }
        }
    }
}

s32 anim_load_file(const char *base_name) {
    char name[0x80];
    s32 size;
    s32 fd;
    AnimLoadData *data;
    u32 i;

    sprintf(name, "%s_ANM", base_name);
    size = drive_entry_stored_size(F5_PTR_GET(g_data_drive, void), name);
    data = heap_alloc(size, 0);
    fd = drive_ring_post_open(0, F5_PTR_GET(g_data_drive, void), name, 0);
    drive_ring_post_read(0, fd, 0, size, data);
    drive_ring_post_close(fd);

    data->model = 0;
    F5_PTR_SET(data->entries, AnimLoadTrack, (AnimLoadTrack *)((u32)F5_PTR_GET(data->entries, AnimLoadTrack) + (u32)data));

    for (i = 0; i < data->count; i++) {
        AnimLoadTrack *entry = &F5_PTR_GET(data->entries, AnimLoadTrack)[i];
        if (entry->pos_key_cnt != 0) {
            F5_PTR_ADD(entry->pos_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->pos_keys, u8, NULL);
        }
        if (entry->rot_key_cnt != 0) {
            F5_PTR_ADD(entry->rot_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->rot_keys, u8, NULL);
        }
    }

    if (data->event_cnt != 0) {
        F5_PTR_ADD(data->events, u8, (u32)data);
    } else {
        F5_PTR_SET(data->events, u8, NULL);
    }
    return 0;
}

#define EVAL_CUBIC_X(p, dt, out) \
    { \
        f32 _r = (p).a; \
        f32 _b = (p).b; \
        if (_r != 0.0f || _b != 0.0f || (p).c != 0.0f) { \
            _r = (dt) * ((dt) * ((dt) * _r + _b) + (p).c) + (p).d; \
            (out) = _r; \
        } else { \
            (out) = (p).d; \
        } \
    }
#define EVAL_CUBIC_Z(p, dt, out) \
    { \
        f32 _r = (p).a; \
        f32 _b = (p).b; \
        if (_r != 0.0f || _b != 0.0f || (p).c != 0.0f) { \
            _r = (dt) * ((dt) * ((dt) * _r + _b) + (p).c); \
            _r = _r + (p).d; \
            (out) = _r; \
        } else { \
            (out) = (p).d; \
        } \
    }
s32 anim_eval_track_cubic(AnimCubicTrack *track, f32 target_time, Vec3f *out_pos, Vec3f *out_rot) {
    s32 ret = 0;
    f32 cur_time = g_anim_cur_frame;

    if (track->count0 != 0) {
        AnimCubicKey *k;
        f32 z;
        if (target_time < F5_PTR_GET(track->keys0, AnimCubicKey)[0].time) {
            target_time = F5_PTR_GET(track->keys0, AnimCubicKey)[0].time;
        } else if (target_time > F5_PTR_GET(track->keys0, AnimCubicKey)[track->count0 - 1].time) {
            target_time = F5_PTR_GET(track->keys0, AnimCubicKey)[track->count0 - 1].time;
        }
        k = anim_find_keyframe(target_time, F5_PTR_GET(track->keys0, AnimCubicKey), track->count0);
        if (fabsf(target_time - k->time) <= 0.0f) {
            out_pos->x = k->exact.x;
            out_pos->y = k->exact.y;
            z = k->exact.z;
        } else {
            f32 dt = cur_time - k->time;
            if (dt == 0.0f) {
                out_pos->x = k->cx.d;
                out_pos->y = k->cy.d;
                z = k->cz.d;
            } else {
                EVAL_CUBIC_X(k->cx, dt, out_pos->x);
                EVAL_CUBIC_X(k->cy, dt, out_pos->y);
                EVAL_CUBIC_Z(k->cz, dt, z);
            }
        }
        out_pos->z = z;
        ret = 1;
    }

    if (track->count1 != 0) {
        AnimCubicKey *k;
        f32 z;
        if (target_time < F5_PTR_GET(track->keys1, AnimCubicKey)[0].time) {
            target_time = F5_PTR_GET(track->keys1, AnimCubicKey)[0].time;
        } else if (target_time > F5_PTR_GET(track->keys1, AnimCubicKey)[track->count1 - 1].time) {
            target_time = F5_PTR_GET(track->keys1, AnimCubicKey)[track->count1 - 1].time;
        }
        k = anim_find_keyframe(target_time, F5_PTR_GET(track->keys1, AnimCubicKey), track->count1);
        if (fabsf(target_time - k->time) <= 0.0f) {
            out_rot->x = k->exact.x;
            out_rot->y = k->exact.y;
            z = k->exact.z;
        } else {
            f32 dt = cur_time - k->time;
            if (dt == 0.0f) {
                out_rot->x = k->cx.d;
                out_rot->y = k->cy.d;
                z = k->cz.d;
            } else {
                EVAL_CUBIC_X(k->cx, dt, out_rot->x);
                EVAL_CUBIC_X(k->cy, dt, out_rot->y);
                EVAL_CUBIC_Z(k->cz, dt, z);
            }
        }
        out_rot->z = z;
        ret |= 2;
    }

    return ret;
}

static __inline__ void vec3_zero(Vec3f *v) {
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void vec3_sub(Vec3f *dst, Vec3f *src) {
    dst->x -= src->x;
    dst->y -= src->y;
    dst->z -= src->z;
}

static __inline__ void vec3_add(Vec3f *dst, Vec3f *src) {
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

void anim_apply_pose_blend(AnimModelInst *model, f32 frame_a, f32 frame_b, f32 blend_t, s32 smooth_blend) {
    PaddedVec3 trans1;
    PaddedVec3 rot1;
    PaddedVec3 trans2;
    PaddedVec3 rot2;
    Mtx40 mtx1;
    PaddedVec3 diff;
    Mtx40 rotMtx1;
    Mtx40 tmpMtx;
    PaddedQuat q1;
    PaddedQuat q2;
    Mtx40 rotMtx2;
    PaddedQuat qOut;
    AnimPoseData *anim = F5_PTR_GET(F5_PTR_GET(model->hdr, AnimModelHeader)->anim, AnimPoseData);

    if (anim != NULL && blend_t == 0.0f) {
        f32 eval_frame_a;
        f32 eval_frame_b;
        f32 blend;
        f32 span;
        f32 endF;
        f32 norm1;
        f32 norm2;
        f32 frame1;
        f32 frame2;
        s32 flags1;
        s32 flags2;
        u32 i;
        u32 da = 0;
        u32 db = 0;
        s32 z = 0;

        do {
            eval_frame_a = frame_a;
        } while (0);
        eval_frame_b = frame_b;
        if (smooth_blend != 0) {
            blend = (3.0f - (2.0f * blend_t)) * blend_t * blend_t;
        } else {
            blend = blend_t;
        }

        g_anim_start_frame = anim->startFrame;
        if (g_anim_start_frame == 0.0f) {
            g_anim_start_frame = 1.0f;
        }
        endF = anim->endFrame;
        g_anim_end_frame = endF;
        span = endF - g_anim_start_frame;
        norm1 = (frame_a - g_anim_start_frame) / span;
        frame1 = g_anim_start_frame + (span * norm1);
        if (blend_t != 0.0f) {
            norm2 = (frame_b - g_anim_start_frame) / span;
            frame2 = g_anim_start_frame + (span * norm2);
        }
        if (*(s32 *)&trans1.v.x != 0) {
            flags1 = 1;
        }

        if (frame_a < g_anim_start_frame) {
            if (z) {
                eval_frame_a = g_anim_start_frame;
            }
            if (*(s32 *)&trans1.v.x != 0) {
                flags1 = 1;
            }
        }
        if (frame_b < g_anim_start_frame) {
            if (z) {
                eval_frame_b = g_anim_start_frame;
            }
            if (*(s32 *)&trans1.v.x != 0) {
                flags2 = 1;
            }
        }
        flags1 = 0;
        flags2 = 0;

        for (i = 0; i < anim->trackCount; i++) {
            s32 *track;
            s32 nodeIdx;
            AnimInstNode *instNode;
            AnimNodeDef *nodeDef;

            vec3_zero(&trans1.v);
            trans2.v.x = 0.0f;
            trans2.v.y = 0.0f;
            trans2.v.z = 0.0f;
            rot1.v.x = 0.0f;
            rot1.v.y = 0.0f;
            rot1.v.z = 0.0f;
            rot2.v.x = 0.0f;
            rot2.v.y = 0.0f;
            rot2.v.z = 0.0f;

            track = (s32 *)(F5_PTR_GET(anim->tracks, u8) + (i << 5));
            if (blend_t != 1.0f) {
                g_anim_cur_norm_t = norm1;
                g_anim_cur_frame = frame1;
                flags1 = anim_eval_track_cubic(track, eval_frame_a, &trans1, &rot1);
            }
            if (blend_t != 0.0f) {
                g_anim_cur_norm_t = norm2;
                g_anim_cur_frame = frame2;
                if (blend_t == 1.0f) {
                    flags1 = anim_eval_track_cubic(track, eval_frame_b, &trans1, &rot1);
                } else {
                    flags2 = anim_eval_track_cubic(track, eval_frame_b, &trans2, &rot2);
                }
            }

            if ((flags1 & 1) != 0 && blend_t != 0.0f && blend_t != 1.0f) {
                diff.v = trans2.v;
                vec3_sub(&diff.v, &trans1.v);
                endF = diff.v.x * blend;
                diff.v.x = endF;
                frame_a = diff.v.y * blend;
                diff.v.y = frame_a;
                diff.v.z *= blend;
                vec3_add(&trans1.v, &diff.v);
            }

            trans1.v.x *= anim->transScale.x;
            trans1.v.y *= -anim->transScale.y;
            trans1.v.z *= -anim->transScale.z;

            nodeIdx = *track;
            instNode = &model->inst[nodeIdx];
            {
                AnimNodeEntry *entry = &F5_PTR_GET(F5_PTR_GET(model->hdr, AnimModelHeader)->nodes, AnimNodeEntry)[nodeIdx];
                nodeDef = F5_PTR_GET(entry[1].def, AnimNodeDef);
            }

            matrix_identity_init(&mtx1);
            if (nodeDef->flags & 1) {
                vec3_add_inplace(&mtx1, -nodeDef->pivot.x, -nodeDef->pivot.y, -nodeDef->pivot.z);
            }
            if (nodeDef->flags & 2) {
                matrix_scale_mul(&mtx1, nodeDef->scale.x, nodeDef->scale.y, nodeDef->scale.z);
            }

            matrix_identity_init(&rotMtx1);
            if ((flags1 & 2) != 0) {
                if (rot1.v.x != 0.0f) {
                    sincos_rotate_buffer_scaled(&rotMtx1, rot1.v.x * RAD2DEG_F);
                }
                if (rot1.v.y != 0.0f) {
                    rot_matrix_angle_neg_call(&rotMtx1, -rot1.v.y * RAD2DEG_F);
                }
                if (rot1.v.z != 0.0f) {
                    rot_matrix_angle_scaled_call(&rotMtx1, -rot1.v.z * RAD2DEG_F);
                }
            } else if (nodeDef->flags & 4) {
                quat_to_matrix_convert_b(&rotMtx1, &nodeDef->quat);
            } else {
                tmpMtx.m = nodeDef->mtx;
                tmpMtx.m.m[9] = tmpMtx.m.m[10] = tmpMtx.m.m[11] = 0.0f;
                math_scalar_util_3(&tmpMtx, &rotMtx1, &rotMtx1);
            }

            if ((flags1 & 2) != 0 && blend_t != 0.0f && blend_t != 1.0f) {
                f32 inv1;
                f32 inv2;

                matrix_identity_init(&rotMtx2);
                if (flags2 & 2) {
                    if (rot2.v.z != 0.0f) {
                        sincos_rotate_buffer_scaled(&rotMtx2, rot2.v.x);
                    }
                    if (rot2.v.y != 0.0f) {
                        rot_matrix_angle_neg_call(&rotMtx2, rot2.v.y);
                    }
                    if (rot2.v.z != 0.0f) {
                        rot_matrix_angle_scaled_call(&rotMtx2, rot2.v.z);
                    }
                    matrix_to_quat(&rotMtx2, &q2);
                } else if (nodeDef->flags & 4) {
                    q2.q = nodeDef->quat;
                } else {
                    matrix_to_quat(&instNode->mtx, &q2);
                }

                matrix_to_quat(&rotMtx1, &q1);
                da ^= (u32)&qOut;
                db ^= da;
                da ^= db;
                inv1 = 1.0f / ((q1.q.x * q1.q.x) + sqrtf((q1.q.y * q1.q.y) + (q1.q.z * q1.q.z) + (q1.q.w * q1.q.w)));
                q1.q.x *= inv1;
                q1.q.y *= inv1;
                q1.q.z *= inv1;
                q1.q.w *= inv1;
                inv2 = 1.0f / ((q2.q.x * q2.q.x) + sqrtf((q2.q.y * q2.q.y) + (q2.q.z * q2.q.z) + (q2.q.w * q2.q.w)));
                q2.q.x *= inv2;
                q2.q.y *= inv2;
                q2.q.z *= inv2;
                q2.q.w *= inv2;
                quat_slerp_step(&q1, &q2, blend, &qOut);
                quat_to_matrix_convert(&qOut, &rotMtx1);
            }

            math_scalar_util_3(&rotMtx1, &mtx1, &mtx1);
            if (nodeDef->flags & 1) {
                vec3_add_inplace(&mtx1, nodeDef->pivot.x, nodeDef->pivot.y, nodeDef->pivot.z);
            }
            if ((flags1 & 1) != 0) {
                mtx1.m.m[9] += trans1.v.x;
                mtx1.m.m[10] += trans1.v.y;
                mtx1.m.m[11] += trans1.v.z;
            } else if (nodeDef->flags & 8) {
                vec3_add_inplace(&mtx1, nodeDef->offset.x, nodeDef->offset.y, nodeDef->offset.z);
            }
            instNode->mtx = mtx1.m;
        }
    }
}

void anim_extract_clips(s32 model_name, AnimClipDesc *desc, u32 max_clips) {
    AnimClipModel *obj;
    AnimEventTable *sub;
    AnimEventMarker *items;
    u32 i;
    u32 n_out;

    desc->start = 0xFFFF;
    obj = hob_model_find(model_name);
    if (obj != NULL) {
        sub = F5_PTR_GET(obj->sub, AnimEventTable);
        if (sub != NULL) {
            n_out = 0;
            items = F5_PTR_GET(sub->items, AnimEventMarker);
            desc->count = 0;
            for (i = 0; i < sub->count; i++) {
                if (items[i].marker_type == 1) {
                    desc[n_out].start = items[i].frame;
                }
                if (items[i].event_flag != 0) {
                    if (desc[n_out].count < 5) {
                        desc[n_out].ids[desc[n_out].count++] = items[i].frame;
                    }
                }
                if (items[i].marker_type == -1) {
                    desc[n_out].end = items[i].frame;
                    n_out++;
                    if (n_out >= max_clips) {
                        break;
                    }
                    desc[n_out].count = 0;
                    desc[n_out].start = 0xFFFF;
                }
            }
        }
    }
}

void anim_player_update(AnimPlayer *player, f32 dt) {
    u32 flags;
    s32 i;
    u32 packed;

    flags = player->flags;
    if (flags != 0) {
        player->flags = flags & 0xFFFF;
        if (flags & 8) {
            player->blend += player->blend_speed * dt;
            if (player->blend >= 1.0f) {
                player->flags = (flags & 0xFFF5) | ((flags & 4) >> 1);
                player->clip_idx[0] = player->clip_idx[1];
                player->frame[0] = player->frame[1];
                player->event_idx[0] = player->event_idx[1];
                player->speed[0] = player->speed[1];
            }
        }
        for (i = 0, packed = 0; i < 2; i++) {
            u32 cidx32 = player->clip_idx[i];
            u16 cidx16 = cidx32;
            AnimPlayerClip *clip = &F5_PTR_GET(player->clips, AnimPlayerClip)[cidx16];
            player->frame[i] += player->speed[i] * dt;
            if ((u16)(u32)player->frame[i] >= clip->end) {
                if (player->flags & (2 << i)) {
                    player->frame[i] = (player->frame[i] - (f32)clip->end) + (f32)clip->start;
                    player->event_idx[i] = 0;
                    player->flags |= 0x10000;
                } else {
                    player->flags |= 0x20000;
                    player->frame[i] = (f32)clip->end;
                }
            }
            {
                u16 ev16 = player->event_idx[i];
                u32 ev = ev16;
                u16 idx = ev;
                if (ev16 < clip->count && (s32)player->frame[i] >= (s32)clip->events[idx]) {
                    player->event_idx[i] = ev + 1;
                    player->last_event_val = 0;
                    player->flags |= 0x40000;
                }
            }
            packed = (packed << 16) | (u32)(player->frame[i] * 64.0f);
            if (!(player->flags & 8)) {
                break;
            }
        }
        if (player->packed != packed) {
            player->packed = packed;
            player->flags |= 0x10;
        }
    }
}

s32 anim_stub_ret0(void) {
    return 0;
}

void anim_stub_noop(void) {
}

void anim_relocate_data(AnimRelocData *data) {
    u32 i;

    F5_PTR_SET(data->model, void, NULL);
    F5_PTR_SET(data->entries, AnimRelocTrack, (AnimRelocTrack *)((u32)F5_PTR_GET(data->entries, AnimRelocTrack) + (u32)data));

    for (i = 0; i < data->count; i++) {
        AnimRelocTrack *entry = &F5_PTR_GET(data->entries, AnimRelocTrack)[i];
        if (entry->pos_key_cnt != 0) {
            F5_PTR_ADD(entry->pos_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->pos_keys, u8, NULL);
        }
        if (entry->rot_key_cnt != 0) {
            F5_PTR_ADD(entry->rot_keys, u8, (u32)data);
        } else {
            F5_PTR_SET(entry->rot_keys, u8, NULL);
        }
    }

    if (data->event_cnt != 0) {
        F5_PTR_ADD(data->events, u8, (u32)data);
    } else {
        F5_PTR_SET(data->events, u8, NULL);
    }
}

static inline f32 vec3_len(Vec3f *v) {
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void vec3_scale(Vec3f *v, f32 s) {
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

void anim_quat_normalize(AnimQuat *q) {
    f32 inv = 1.0f / (q->w * q->w + vec3_len(&q->v));
    q->w *= inv;
    vec3_scale(&q->v, inv);
}

f32 anim_get_start_frame(AnimEndFrameInst *inst) {
    AnimEndFrameData *anm = F5_PTR_GET(F5_PTR_GET(inst->model, AnimEndFrameModel)->anm, AnimEndFrameData);
    f32 start_frame = 0.0f;
    if (anm != NULL) {
        start_frame = anm->start_frame;
    }
    return start_frame;
}

f32 anim_get_end_frame(AnimEndFrameInst *inst) {
    AnimEndFrameData *anm = F5_PTR_GET(F5_PTR_GET(inst->model, AnimEndFrameModel)->anm, AnimEndFrameData);
    f32 end_frame = 0.0f;
    if (anm != NULL) {
        end_frame = anm->end_frame;
    }
    return end_frame;
}

s32 anim_find_event_at_frame(AnimEventLookupInst *inst, u16 frame, u16 *out_type, u16 *out_param_a, u16 *out_param_b) {
    AnimEventLookupTable *table = F5_PTR_GET(F5_PTR_GET(inst->model, AnimEventLookupModel)->inner, AnimEventLookupTable);
    u32 i;

    if (table == NULL) {
        return 0;
    }

    for (i = 0; i < table->count; i++) {
        if (F5_PTR_GET(table->entries, AnimEventLookupEntry)[i].key == frame) {
            *out_type = F5_PTR_GET(table->entries, AnimEventLookupEntry)[i].a;
            *out_param_a = F5_PTR_GET(table->entries, AnimEventLookupEntry)[i].b;
            *out_param_b = F5_PTR_GET(table->entries, AnimEventLookupEntry)[i].c;
            return 1;
        }
        if (F5_PTR_GET(table->entries, AnimEventLookupEntry)[i].key < frame) {
            return 0;
        }
    }
    return 0;
}

u32 anim_get_events_in_range(AnimEventRangeInst *inst, u16 start_frame, u16 end_frame, AnimEventRangeRec *out_events, u32 max_events) {
    AnimEventRangeData *anm;
    u32 i;
    u32 count;

    anm = F5_PTR_GET(F5_PTR_GET(inst->model, AnimEventRangeModel)->anm, AnimEventRangeData);
    if (anm == NULL) {
        return 0;
    }

    for (i = 0; i < anm->event_count && F5_PTR_GET(anm->events, AnimEventRangeRec)[i].frame < start_frame; i++) {
    }
    if (i == anm->event_count) {
        return 0;
    }

    count = 0;
    while (i < anm->event_count && F5_PTR_GET(anm->events, AnimEventRangeRec)[i].frame <= end_frame && count < max_events) {
        *out_events++ = F5_PTR_GET(anm->events, AnimEventRangeRec)[i];
        count++;
        i++;
    }
    return count;
}

s32 anim_find_clip_start_for_frame(AnimClipStartInst *inst, u16 frame, u16 *out_start) {
    AnimClipStartData *anm;
    u32 i;
    u16 start;
    s32 active;

    anm = F5_PTR_GET(F5_PTR_GET(inst->model, AnimClipStartModel)->anm, AnimClipStartData);
    if (anm == NULL) {
        return 0;
    }

    start = 0;
    active = 0;
    for (i = 0; i < anm->event_count; i++) {
        if (F5_PTR_GET(anm->events, AnimClipStartEvent)[i].marker_type == 1) {
            start = F5_PTR_GET(anm->events, AnimClipStartEvent)[i].frame;
            active = 1;
        }
        if (F5_PTR_GET(anm->events, AnimClipStartEvent)[i].frame == frame) {
            if (active == 0) {
                return 0;
            }
            *out_start = start;
            return 1;
        }
        if (F5_PTR_GET(anm->events, AnimClipStartEvent)[i].marker_type == -1) {
            active = 0;
        }
        if (F5_PTR_GET(anm->events, AnimClipStartEvent)[i].frame > frame) {
            return 0;
        }
    }
    return 0;
}

s32 anim_find_next_clip_end(AnimClipEndInst *inst, u16 frame, u16 *out_end) {
    AnimClipEndData *anm = F5_PTR_GET(F5_PTR_GET(inst->model, AnimClipEndModel)->anm, AnimClipEndData);
    u32 i;
    if (anm == NULL) {
        return 0;
    }
    for (i = 0; i < anm->count; i++) {
        AnimClipEndEvent *ev = &F5_PTR_GET(anm->entries, AnimClipEndEvent)[i];
        if (ev->frame >= frame && ev->marker_type == -1) {
            *out_end = ev->frame;
            return 1;
        }
    }
    return 0;
}

void anim_player_init(AnimPlayer *player, AnimPlayerClip *clips) {
    player->flags = 0;
    player->packed = 0;
    F5_PTR_SET(player->clips, AnimPlayerClip, clips);
}

void anim_player_apply(AnimPlayer *player, AnimModelInst *model) {
    u32 flags;

    if ((F5_PTR_GET(F5_PTR_GET(model->hdr, AnimModelHeader)->anim, AnimPoseData) != NULL) && (flags = player->flags, ((flags & 0x10) != 0))) {
        player->flags = flags & ~0x10;
        if (flags & 8) {
            anim_apply_pose_blend(model, player->frame[0], player->frame[1], player->blend, 1);
            return;
        }
        anim_apply_pose_blend(model, player->frame[0], 0.0f, 0.0f, 1);
    }
}

void anim_player_play_clip(AnimPlayState *state, s32 clip_idx, s32 loop, f32 speed, f32 frame_offset, f32 blend_duration) {
    s32 flags = state->flags;

    if (((flags ^ 1) & 1) || blend_duration == 0.0f) {
        s32 base_flags = flags & ~0xE;
        s32 new_flags = base_flags | 1;
        if (loop != 0) {
            new_flags = base_flags | 3;
        }
        state->clip0 = clip_idx;
        state->ev_idx0 = 0;
        state->flags = new_flags;
        state->speed0 = speed;
        state->frame0 = (f32)F5_PTR_GET(state->elems, AnimPlayClipRef)[clip_idx].start_frame + frame_offset;
        return;
    }
    {
        s32 base_flags = flags & ~4;
        s32 new_flags = base_flags | 8;
        if (loop != 0) {
            new_flags = base_flags | 0xC;
        }
        state->blend = 0.0f;
        state->clip1 = clip_idx;
        state->ev_idx1 = 0;
        state->flags = new_flags;
        state->speed1 = speed;
        state->blend_speed = 1.0f / blend_duration;
        state->frame1 = (f32)F5_PTR_GET(state->elems, AnimPlayClipRef)[clip_idx].start_frame + frame_offset;
    }
}

s32 anim_player_get_clip_len(AnimPlayer *player, s32 clip_idx) {
    return F5_PTR_GET(player->clips, AnimPlayerClip)[clip_idx].end - F5_PTR_GET(player->clips, AnimPlayerClip)[clip_idx].start;
}
