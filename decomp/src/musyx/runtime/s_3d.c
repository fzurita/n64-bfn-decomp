#include "bfn_constants.h"
#include "musyx_types.h"
#include "types.h"
#include "f5_fpu_intrinsics.h"

typedef struct BfnSndEmitter {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndEmitter) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndEmitter) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ f32 maxDis;
    /* 0x28 */ f32 maxVol;
    /* 0x2C */ f32 minVol;
    /* 0x30 */ f32 volPush;
    /* 0x34 */ SND_VOICEID vid;
    /* 0x38 */ u32 group;
    /* 0x3C */ SND_FXID fxid;
    /* 0x3E */ u16 VolLevelCnt;
    /* 0x40 */ f32 fade;
} BfnSndEmitter;

typedef struct BfnSndListener {
    /* 0x00 */ F5_PTR_CELL(struct BfnSndListener) next;
    /* 0x04 */ F5_PTR_CELL(struct BfnSndListener) prev;
    /* 0x08 */ u32 flags;
    /* 0x0C */ SND_FVECTOR pos;
    /* 0x18 */ SND_FVECTOR dir;
    /* 0x24 */ SND_FVECTOR heading;
    /* 0x30 */ SND_FVECTOR right;
    /* 0x3C */ SND_FVECTOR up;
    /* 0x48 */ SND_FMATRIX mat;
    /* 0x78 */ f32 surroundDisFront;
    /* 0x7C */ f32 surroundDisBack;
    /* 0x80 */ f32 soundSpeed;
    /* 0x84 */ f32 vol;
} BfnSndListener;

typedef struct BfnStartList {
    /* 0x00 */ F5_PTR_CELL(struct BfnStartList) next;
    /* 0x04 */ f32 vol;
    /* 0x08 */ f32 xPan;
    /* 0x0C */ f32 yPan;
    /* 0x10 */ f32 zPan;
    /* 0x14 */ f32 pitch;
    /* 0x18 */ F5_PTR_CELL(BfnSndEmitter) em;
} BfnStartList;

typedef struct BfnRunList {
    /* 0x00 */ F5_PTR_CELL(struct BfnRunList) next;
    /* 0x04 */ f32 vol;
    /* 0x08 */ F5_PTR_CELL(BfnSndEmitter) em;
} BfnRunList;

typedef struct BfnStartGroup {
    /* 0x00 */ u32 id;
    /* 0x04 */ F5_PTR_CELL(BfnStartList) list;
    /* 0x08 */ F5_PTR_CELL(BfnRunList) running;
} BfnStartGroup;

typedef struct S3dStackVec {
    SND_FVECTOR v;
    u8 pad[0x34];
} S3dStackVec;

extern u8 sndActive;
extern BfnSndEmitter tmp_em;
extern BfnStartGroup startGroup[32];
extern u8 startGroupNum;
extern BfnStartList startListNum[32];
extern u8 startListNumnum;
extern BfnRunList runList[32];
extern u8 runListNum;
extern F5_PTR_CELL(BfnSndEmitter) s3dEmitterRoot;
extern F5_PTR_CELL(BfnSndListener) s3dListenerRoot;

extern void salApplyMatrix(SND_FMATRIX *mat, SND_FVECTOR *in, SND_FVECTOR *out);
extern void salInvertMatrix(SND_FMATRIX *out, SND_FMATRIX *in);
extern void vec3_cross(SND_FVECTOR *out, SND_FVECTOR *a, SND_FVECTOR *b);
extern void vec3_normalize(SND_FVECTOR *v);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void synthFXVolume(SND_VOICEID vid, u8 vol);
extern void synthFXPanning(SND_VOICEID vid, u8 pan);
extern void synthFXSurroundPanning(SND_VOICEID vid, u8 span);
extern void synthFXDoppler(SND_VOICEID vid, u16 doppler);
extern SND_VOICEID synthFXStart(SND_FXID fxid, u8 vol, u8 pan, u8 studio);
extern SND_VOICEID sndFXStartEx(SND_FXID fxid, u8 vol, u8 pan, u8 studio);
extern SND_VOICEID sndFXCheck(SND_VOICEID vid);
extern void synthSendKeyOff(SND_VOICEID vid);

void CalcEmitter(BfnSndEmitter *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan) {
    BfnSndListener *li;
    S3dStackVec d;
    S3dStackVec v;
    S3dStackVec p;
    S3dStackVec pan;
    f32 relspeed;
    f32 distance;
    f32 new_distance;
    f32 ft;
    f32 vd;
    u32 n;

    ft = 1.f / 60.f;
    *vol = 0.f;
    *doppler = 1.f;
    pan.v.x = pan.v.y = pan.v.z = 0.f;

    for (n = 0, li = F5_PTR_GET(s3dListenerRoot, BfnSndListener); li != NULL; li = F5_PTR_GET(li->next, BfnSndListener), n++) {
        d.v.x = em->pos.x - li->pos.x;
        d.v.y = em->pos.y - li->pos.y;
        d.v.z = em->pos.z - li->pos.z;

        distance = sqrtf(d.v.x * d.v.x + d.v.y * d.v.y + d.v.z * d.v.z);

        if (em->maxDis >= distance) {
            vd = distance / em->maxDis;
            *vol += li->vol * (em->minVol + (em->maxVol - em->minVol) * (1.f - ((1.f - em->volPush) * vd + em->volPush * vd * vd)));

            if (em->flags & 0x80000) {
                continue;
            }
            if ((em->flags & 0x8) || (li->flags & 1)) {
                v.v.x = li->dir.x - em->dir.x;
                v.v.y = li->dir.y - em->dir.y;
                v.v.z = li->dir.z - em->dir.z;
                relspeed = sqrtf(v.v.x * v.v.x + v.v.y * v.v.y + v.v.z * v.v.z);

                if (relspeed > 0.f) {
                    d.v.x = (em->pos.x + em->dir.x * ft) - (li->pos.x + li->dir.x * ft);
                    d.v.y = (em->pos.y + em->dir.y * ft) - (li->pos.y + li->dir.y * ft);
                    d.v.z = (em->pos.z + em->dir.z * ft) - (li->pos.z + li->dir.z * ft);

                    new_distance = sqrtf(d.v.x * d.v.x + d.v.y * d.v.y + d.v.z * d.v.z);

                    if (new_distance < distance) {
                        *doppler = li->soundSpeed / (li->soundSpeed - relspeed);
                    } else {
                        *doppler = li->soundSpeed / (li->soundSpeed + relspeed);
                    }
                }
            }

            if (distance != 0.f) {
                salApplyMatrix(&li->mat, &em->pos, &p.v);

                if (p.v.z >= 0.f) {
                    pan.v.z += p.v.z < li->surroundDisFront ? p.v.z / li->surroundDisFront : 1.0;
                } else {
                    pan.v.z += -li->surroundDisBack < p.v.z ? p.v.z / li->surroundDisBack : -1.0;
                }

                if (p.v.x != 0.0 || p.v.y != 0.0 || p.v.z != 0.f) {
                    vec3_normalize(&p.v);
                }

                pan.v.x += p.v.x;
                pan.v.y += p.v.y;
            }
        }
    }

    if (n != 0) {
        *xPan = pan.v.x / n;
        *yPan = pan.v.y / n;
        *zPan = pan.v.z / n;
    }
}

static __inline__ u8 clip127(u8 v) {
    if (v > 0x7f) {
        return 0x7f;
    }
    return v;
}

static __inline__ u16 clip3FFF(u32 v) {
    if (v > 0x3fff) {
        return 0x3fff;
    }
    return v;
}

void SetFXParameters(BfnSndEmitter *const em, f32 vol, f32 xPan, f32 zPan, f32 doppler) {
    SND_VOICEID vid = em->vid;

    if ((em->flags & 0x100000) != 0) {
        synthFXVolume(vid, clip127((em->fade * vol) * 127.f));
    } else {
        synthFXVolume(vid, clip127(vol * 127.f));
    }

    synthFXPanning(vid, clip127((xPan + 1.f) * 64.f));
    synthFXSurroundPanning(vid, clip127((1.f - zPan) * 64.f));
    synthFXDoppler(vid, clip3FFF(doppler * 8192.f));
}

void AddRunningEmitter(BfnSndEmitter *em, f32 vol) {
    long i;
    BfnRunList *rl;
    BfnRunList *lrl;

    for (i = 0; i < startGroupNum; ++i) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }

    if (i == startGroupNum) {
        F5_PTR_SET(startGroup[i].list, BfnStartList, NULL);
        F5_PTR_SET(startGroup[i].running, BfnRunList, NULL);
        startGroup[i].id = em->group;
        ++startGroupNum;
    }

    lrl = NULL;
    for (rl = F5_PTR_GET(startGroup[i].running, BfnRunList); rl != NULL; rl = F5_PTR_GET(rl->next, BfnRunList)) {
        if (rl->vol > vol) {
            break;
        }
        lrl = rl;
    }

    if (lrl == NULL) {
        F5_PTR_SET(startGroup[i].running, BfnRunList, &runList[runListNum]);
    } else {
        F5_PTR_SET(lrl->next, BfnRunList, &runList[runListNum]);
    }

    F5_PTR_SET(runList[runListNum].next, BfnRunList, rl);
    F5_PTR_SET(runList[runListNum].em, BfnSndEmitter, em);
    runList[runListNum++].vol = vol;
}

bool AddStartingEmitter(BfnSndEmitter *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch) {
    long i;
    BfnStartList *sl;

    for (i = 0; i < startGroupNum; ++i) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }

    if (i == startGroupNum) {
        if (startGroupNum == 32) {
            return 0;
        }

        F5_PTR_SET(startGroup[i].list, BfnStartList, NULL);
        F5_PTR_SET(startGroup[i].running, BfnRunList, NULL);
        startGroup[i].id = em->group;
        ++startGroupNum;
    }

    if (startListNumnum == 32) {
        return 0;
    }

    if ((sl = F5_PTR_GET(startGroup[i].list, BfnStartList)) != NULL) {
        for (; F5_PTR_GET(sl->next, BfnStartList) != NULL; sl = F5_PTR_GET(sl->next, BfnStartList)) {
            if (sl->vol < vol) {
                break;
            }
        }
        F5_PTR_SET(startListNum[startListNumnum].next, BfnStartList, F5_PTR_GET(sl->next, BfnStartList));
        F5_PTR_SET(sl->next, BfnStartList, &startListNum[startListNumnum]);
    } else {
        F5_PTR_SET(startListNum[startListNumnum].next, BfnStartList, F5_PTR_GET(startGroup[i].list, BfnStartList));
        F5_PTR_SET(startGroup[i].list, BfnStartList, &startListNum[startListNumnum]);
    }

    F5_PTR_SET(startListNum[startListNumnum].em, BfnSndEmitter, em);
    startListNum[startListNumnum].pitch = pitch;
    startListNum[startListNumnum].xPan = xPan;
    startListNum[startListNumnum].yPan = yPan;
    startListNum[startListNumnum].zPan = zPan;
    startListNum[startListNumnum++].vol = vol;

    return 1;
}

void StartContinousEmitters(void) {
    long i;
    BfnStartList *sl;
    BfnSndEmitter *em;
    f32 dv;

    for (i = 0; i < startGroupNum; ++i) {
        for (sl = F5_PTR_GET(startGroup[i].list, BfnStartList); sl != NULL; sl = F5_PTR_GET(sl->next, BfnStartList)) {
            if (F5_PTR_GET(startGroup[i].running, BfnRunList) != NULL) {
                dv = sl->vol - F5_PTR_GET(startGroup[i].running, BfnRunList)->vol;
                if (dv <= 0.08f) {
                    continue;
                } else if (dv <= 0.15f) {
                    if (++F5_PTR_GET(sl->em, BfnSndEmitter)->VolLevelCnt < 20) {
                        continue;
                    }
                } else {
                    F5_PTR_GET(sl->em, BfnSndEmitter)->VolLevelCnt = 0;
                }
            }
            em = F5_PTR_GET(sl->em, BfnSndEmitter);

            if ((em->vid = synthFXStart(em->fxid, 127, 64, 0)) == -1) {
                if (!(em->flags & 0x2)) {
                    em->flags |= 0x40000;
                    em->flags &= ~0x20000;
                }
            } else {
                em->fade = 0.f;
                em->flags |= 0x100000;
                SetFXParameters(em, sl->vol, sl->xPan, sl->zPan, sl->pitch);
                em->flags &= ~0x20000;
                if (F5_PTR_GET(startGroup[i].running, BfnRunList) != NULL) {
                    F5_PTR_SET(startGroup[i].running, BfnRunList, F5_PTR_GET(F5_PTR_GET(startGroup[i].running, BfnRunList)->next, BfnRunList));
                }
            }
        }
    }
}

static __inline__ void EmitterShutdown(BfnSndEmitter *em) {
    if (F5_PTR_GET(em->next, BfnSndEmitter) != NULL) {
        F5_PTR_SET(F5_PTR_GET(em->next, BfnSndEmitter)->prev, BfnSndEmitter, F5_PTR_GET(em->prev, BfnSndEmitter));
    }

    if (F5_PTR_GET(em->prev, BfnSndEmitter) != NULL) {
        F5_PTR_SET(F5_PTR_GET(em->prev, BfnSndEmitter)->next, BfnSndEmitter, F5_PTR_GET(em->next, BfnSndEmitter));
    } else {
        F5_PTR_SET(s3dEmitterRoot, BfnSndEmitter, F5_PTR_GET(em->next, BfnSndEmitter));
    }

    em->flags &= 0xFFFF;
    if (em->vid != -1) {
        synthSendKeyOff(em->vid);
    }
}

void sndUpdateStreamFade(void) {
    BfnSndEmitter *em;
    BfnSndEmitter *nem;
    f32 vol;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 pitch;

    startGroupNum = 0;
    startListNumnum = 0;
    runListNum = 0;
    em = F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter);
    for (; em != NULL; em = nem) {
        nem = F5_PTR_GET(em->next, BfnSndEmitter);
        if ((em->flags & 0x40000) != 0) {
            EmitterShutdown(em);
            continue;
        }
        if ((em->flags & 0x20001) != 0) {
            CalcEmitter(em, &vol, &pitch, &xPan, &yPan, &zPan);
        }

        if (!(em->flags & 0x80000)) {
            if (em->flags & 0x20000) {
                if (vol == 0.f && (em->flags & 0x4)) {
                    em->flags |= 0x80000;
                    em->flags &= ~0x20000;
                    goto found_emitter;
                }

                if (em->flags & 1) {
                    if (AddStartingEmitter(em, vol, xPan, yPan, zPan, pitch)) {
                        continue;
                    }
                } else {
                    if ((em->vid = synthFXStart(em->fxid, 127, 64, 0)) == -1) {
                        if (!(em->flags & 2)) {
                            em->flags |= 0x40000;
                            em->flags &= ~0x20000;
                        } else {
                            continue;
                        }
                    }
                }
            } else if ((em->vid = sndFXCheck(em->vid)) == -1) {
                if (em->flags & 2) {
                    em->flags |= 0x20000;
                } else {
                    em->flags |= 0x40000;
                }
            }

        found_emitter:
            if (em->vid != -1) {
                if ((em->flags & 1) != 0) {
                    AddRunningEmitter(em, vol);
                }
                if ((vol == 0.f) && ((em->flags & 4) != 0)) {
                    synthSendKeyOff(em->vid);
                    em->vid = INVALID_HANDLE_U32;
                    if (em->flags & 2) {
                        em->flags |= 0x80000;
                    } else {
                        em->flags |= 0x40000;
                    }
                } else {
                    SetFXParameters(em, vol, xPan, zPan, pitch);
                }
            }
            if ((em->flags & 0x100000) != 0) {
                em->fade += 0.3f;
                if (em->fade >= 1.f) {
                    em->flags &= ~0x100000;
                }
            }
        } else if (vol != 0.f) {
            em->flags &= ~0x80000;
            em->flags |= 0x20000;
        }
    }
    StartContinousEmitters();
}

static __inline__ void MakeListenerMatrix(BfnSndListener *li) {
    SND_FMATRIX mat;
    vec3_cross(&li->right, &li->up, &li->heading);
    mat.m[0][0] = li->right.x;
    mat.m[1][0] = li->right.y;
    mat.m[2][0] = li->right.z;
    mat.m[0][1] = li->up.x;
    mat.m[1][1] = li->up.y;
    mat.m[2][1] = li->up.z;
    mat.m[0][2] = li->heading.x;
    mat.m[1][2] = li->heading.y;
    mat.m[2][2] = li->heading.z;
    mat.t[0] = li->pos.x;
    mat.t[1] = li->pos.y;
    mat.t[2] = li->pos.z;
    salInvertMatrix(&li->mat, &mat);
}

bool sndAddListener(BfnSndListener *li, SND_FVECTOR *pos, SND_FVECTOR *dir, SND_FVECTOR *heading,
                    SND_FVECTOR *up, f32 front_sur, f32 back_sur, f32 soundSpeed, u32 flags, u8 vol) {
    if (sndActive) {
        hwDisableIrq();
        if (F5_PTR_SET(li->next, BfnSndListener, F5_PTR_GET(s3dListenerRoot, BfnSndListener)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(s3dListenerRoot, BfnSndListener)->prev, BfnSndListener, li);
        }

        F5_PTR_SET(li->prev, BfnSndListener, NULL);
        F5_PTR_SET(s3dListenerRoot, BfnSndListener, li);
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up.x = -up->x;
        li->up.y = -up->y;
        li->up.z = -up->z;
        li->surroundDisFront = front_sur;
        li->surroundDisBack = back_sur;
        li->soundSpeed = soundSpeed;
        MakeListenerMatrix(li);
        li->flags = flags;
        li->vol = vol / 127.f;
        hwEnableIrq();
        return 1;
    }

    return 0;
}

bool sndUpdateListener(BfnSndListener *li, SND_FVECTOR *pos, SND_FVECTOR *dir, SND_FVECTOR *heading,
                       SND_FVECTOR *up, u8 vol) {
    if (sndActive) {
        hwDisableIrq();
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up.x = -up->x;
        li->up.y = -up->y;
        li->up.z = -up->z;
        MakeListenerMatrix(li);
        li->vol = vol / 127.f;
        hwEnableIrq();
        return 1;
    }

    return 0;
}

bool sndRemoveListener(BfnSndListener *li) {
    if (sndActive) {
        hwDisableIrq();
        if (F5_PTR_GET(li->next, BfnSndListener) != NULL) {
            F5_PTR_SET(F5_PTR_GET(li->next, BfnSndListener)->prev, BfnSndListener, F5_PTR_GET(li->prev, BfnSndListener));
        }
        if (F5_PTR_GET(li->prev, BfnSndListener) != NULL) {
            F5_PTR_SET(F5_PTR_GET(li->prev, BfnSndListener)->next, BfnSndListener, F5_PTR_GET(li->next, BfnSndListener));
        } else {
            F5_PTR_SET(s3dListenerRoot, BfnSndListener, F5_PTR_GET(li->next, BfnSndListener));
        }
        hwEnableIrq();
        return 1;
    }

    return 0;
}

bool sndCheckEmitter(BfnSndEmitter *em) {
    if (sndActive) {
        return (em->flags & 0x10000) != 0;
    }
    return 0;
}

SND_VOICEID sndEmitterVoiceID(BfnSndEmitter *em) {
    SND_VOICEID ret = INVALID_HANDLE_U32;
    if (sndActive != 0) {
        hwDisableIrq();
        if ((em->flags & 0x10000) != 0) {
            ret = em->vid;
        }
        hwEnableIrq();
    }
    return ret;
}

static __inline__ SND_VOICEID AddEmitter(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                                         f32 maxDis, f32 comp, u32 flags, u16 fxid, u32 groupid,
                                         u8 maxVol, u8 minVol) {
    BfnSndEmitter *em;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    f32 cvol;
    f32 pitch;

    hwDisableIrq();
    em = em_buffer == NULL ? &tmp_em : em_buffer;

    em->flags = flags;
    em->pos = *pos;
    em->dir = *dir;
    em->maxDis = maxDis;
    em->fxid = fxid;
    em->maxVol = maxVol / 127.f;
    em->minVol = minVol / 127.f;
    em->volPush = comp;
    em->group = groupid;

    if (em_buffer == NULL) {
        CalcEmitter(em, &cvol, &pitch, &xPan, &yPan, &zPan);
        if (cvol == 0.f) {
            hwEnableIrq();
            return -1;
        } else {
            em->vid = sndFXStartEx(em->fxid, 127, 64, 0);
            if (em->vid == -1) {
                hwEnableIrq();
                return -1;
            }
            SetFXParameters(em, cvol, xPan, zPan, pitch);
            hwEnableIrq();
            return em->vid;
        }
    } else {
        if (F5_PTR_SET(em->next, BfnSndEmitter, F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter)) != NULL) {
            F5_PTR_SET(F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter)->prev, BfnSndEmitter, em);
        }

        F5_PTR_SET(em->prev, BfnSndEmitter, NULL);
        F5_PTR_SET(s3dEmitterRoot, BfnSndEmitter, em);
        em->vid = -1;
        em->VolLevelCnt = 0;
        em->flags |= 0x30000;
    }

    hwEnableIrq();
    return -1;
}

SND_VOICEID sndAddEmitter(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                          f32 maxDis, f32 comp, u32 flags, SND_FXID fxid, u8 maxVol, u8 minVol) {
    if (sndActive) {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol, minVol);
    }
    return -1;
}

SND_VOICEID sndAddEmitterEx(BfnSndEmitter *em_buffer, SND_FVECTOR *pos, SND_FVECTOR *dir,
                            f32 maxDis, f32 comp, u32 flags, SND_FXID fxid, u16 groupid, u8 maxVol, u8 minVol) {
    if (sndActive) {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol);
    }
    return -1;
}

static __inline__ bool _sndRemoveEmitter(BfnSndEmitter *em) {
    if (sndActive) {
        hwDisableIrq();
        EmitterShutdown(em);
        hwEnableIrq();
        return 1;
    }
    return 0;
}

bool sndRemoveEmitter(BfnSndEmitter *em) {
    return _sndRemoveEmitter(em);
}

bool sndUpdateEmitter(BfnSndEmitter *em, SND_FVECTOR *pos, SND_FVECTOR *dir, u8 maxVol) {
    if (sndActive) {
        hwDisableIrq();
        em->pos = *pos;
        em->dir = *dir;
        em->maxVol = maxVol / 127.f;
        if (em->minVol > em->maxVol) {
            em->minVol = em->maxVol;
        }
        hwEnableIrq();
        return 1;
    }
    return 0;
}

void streamKillAll(void) {
    BfnSndEmitter *em;
    BfnSndEmitter *nem;

    em = F5_PTR_GET(s3dEmitterRoot, BfnSndEmitter);
    while (em != NULL) {
        nem = F5_PTR_GET(em->next, BfnSndEmitter);
        _sndRemoveEmitter(em);
        em = nem;
    }
}

void s3dInit(void) {
    F5_PTR_SET(s3dEmitterRoot, BfnSndEmitter, NULL);
    F5_PTR_SET(s3dListenerRoot, BfnSndListener, NULL);
}
