#include "common.h"
#include "mstory3.h"

void mstory3_RivalFlailEndWaluigi();

extern const Vec mstory3_TumbleEnterRotBWaluigi;
extern const Vec mstory3_TumbleEnterRotCWaluigi;
extern const Vec mstory3_TumbleEnterPosAWaluigi;
extern const Vec mstory3_TumbleEnterPosBWaluigi;
void mstory3_StarTurnAWaluigi();

void mstory3_StampDriftWaluigi();
void mstory3_StarStepBackWaluigi();

extern s16 mstory3_StampFollowFWaluigi;

extern Vec mstory3_StampPathCWaluigi[];

extern Vec mstory3_StampPathAWaluigi[];
extern Vec mstory3_StampPathBWaluigi[];

extern s16 mstory3_PlayerChrMario[];
extern s16 mstory3_PuffTimersWaluigi[];

extern Vec mstory3_StampPathDWaluigi[];

void mstory3_DustCloudCloseWaluigi();

extern s16 mstory3_TumbleFaceAnimCWaluigi;
void mstory3_DustCloudPuffsWaluigi();

void mstory3_PlayerFaceRivalBWaluigi();
extern const Vec mstory3_PlayerStepsRotAWaluigi;
extern const Vec mstory3_PlayerStepsRotBWaluigi;
extern s16 mstory3_PlayerFaceAnimEWaluigi;

extern const Vec mstory3_PlayerLookRotAWaluigi;
extern const Vec mstory3_PlayerLookRotBWaluigi;

void HuParticleFlagSet(s16, s32, s32);

s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);

extern const char mstory3_FaceNameWaluigiWaluigi[];

typedef struct MsMotTbl4 {
    s32 v[8][4];
} MsMotTbl4;
extern MsMotTbl4 mstory3_PlayerMotionTblWaluigi;
extern s32 CharModelFileTbl[][6];
extern char *mstory3_PlayerFaceNamesWaluigi[];

#define CAST(i) mstory3_ActorsWaluigi[i]
#define MOT(i, m, t, l) Hu3DMotionShiftSet(CAST(i).obj->model[1], HmfModelData[CAST(i).obj->motion[m]].motionNo, 0, t, l)
extern Vec mstory3_StarPosAWaluigi;
extern Vec mstory3_StarPosBWaluigi;
extern Vec mstory3_PlayerRotAWaluigi;
extern Vec mstory3_StarRotAWaluigi;
extern Vec mstory3_TumbleRotAWaluigi;
extern Vec mstory3_StarRotBWaluigi;
extern Vec mstory3_TumbleRotBWaluigi;
extern Vec mstory3_TumbleRotCWaluigi;
extern Vec mstory3_TumbleRotDWaluigi;
extern Vec mstory3_PlayerRotBWaluigi;
extern Vec mstory3_StarRotCWaluigi;
extern Vec mstory3_StarRotDWaluigi;
extern Vec mstory3_PlayerRotCWaluigi;
extern s16 mstory3_PlayerFaceSlotWaluigi;
extern s16 mstory3_PlayerFaceAnimWaluigi[];
void mstory3_ModelFaceSet();
void mstory3_ObjMoveTo(omObjData *, Vec *, s32);
void mstory3_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory3_MotionEndWait(s16 model);
void mstory3_MesWinShow(void);
void mstory3_MesWinHide(void);
void mstory3_MesSay(s32 mesNo);
void mstory3_TumbleEnterWaluigi();
void mstory3_DaisyLeaveWaluigi(omObjData *obj);
void mstory3_StampFlyAWaluigi();
void mstory3_StampFlyBWaluigi();
void mstory3_PlayerHoldCardWaluigi(omObjData *obj);
void mstory3_ScriptMainWaluigi(void);
void mstory3_TumbleHopWaluigi();

void mstory3_StarFaceRivalBWaluigi(s32);
extern const Vec mstory3_StarStepsRotAWaluigi;
extern const Vec mstory3_StarStepsRotBWaluigi;

void mstory3_KoopaSlideWaluigi(s32);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);

extern const Vec mstory3_StarToRivalRotWaluigi;
extern void (*mstory3_StarFuncWaluigi)(void);
void mstory3_StarFaceRivalWaluigi(s32);

extern s32 mstory3_RivalObjWaluigi;

void mstory3_ObjFace(s32, s32);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern const Vec mstory3_PlayerToRivalRotWaluigi;
extern void (*mstory3_PlayerFuncWaluigi)(s32);
void mstory3_ObjRotTo(omObjData *, Vec *, s32);
void mstory3_PlayerFaceRivalWaluigi(s32);

extern const Vec mstory3_TumbleToRivalRotWaluigi;
extern void (*mstory3_TumbleFuncWaluigi)(s32);
void mstory3_TumbleFaceRivalWaluigi(s32);

extern const Vec mstory3_StarTurnARotWaluigi;
extern void (*mstory3_StarFuncWaluigi)(void);
void mstory3_IdleStepWaluigi(void);

extern const Vec mstory3_KoopaToRivalRotWaluigi;
extern void (*mstory3_KoopaFuncWaluigi)(s32);
void mstory3_KoopaFaceRivalWaluigi(s32);

void mstory3_ObjStepForward(omObjData *, f32, s32);

extern const Vec mstory3_PlayerTurnARotWaluigi;

extern const Vec mstory3_StarTurnCRotWaluigi;

extern s16 mstory3_TumbleFaceSlotWaluigi;
extern s16 mstory3_TumbleFaceAnimWaluigi[];
extern const Vec mstory3_TumbleTurnARotWaluigi[];

extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
} mstory3_BabyBowserActorWaluigi;
extern void (*mstory3_BabyBowser2FuncWaluigi)(void);

extern const Vec mstory3_BabyBowserMovePosWaluigi;
extern void (*mstory3_BabyBowserFuncWaluigi)(void);

typedef struct MStory3ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 signal;
} MStory3ObjCtl;
extern MStory3ObjCtl mstory3_ScriptActorWaluigi;
void mstory3_ScriptOpenWaluigi(omObjData *);

extern const Vec mstory3_PlayerTurnBRotWaluigi;

extern const Vec mstory3_KoopaTurnARotWaluigi;

typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;
typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;
// Second copy of PathCreate.
PathInfo *mstory3_PathCreateB(Vec *pts, s16 flags) {
    PathInfo *info;
    Vec *a;
    Vec *b;
    PathSeg *seg;
    f32 total;
    f32 dist;
    f32 len;
    f32 end;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 count;
    s16 i;

    info = HuMemAllocTag(sizeof(PathInfo), 0x7918);
    info->flags = flags;
    info->pts = pts;
    a = pts;
    b = pts + 1;
    total = 0.0f;
    count = 0;
    while (b->x != 9999.0f || b->y != 9999.0f || b->z != 9999.0f) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
        count++;
        b++;
        a++;
    }
    if (flags & 1) {
        dx = pts->x - a->x;
        dy = pts->y - a->y;
        dz = pts->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
    }
    count = count + 1;
    info->count = count;
    seg = HuMemAllocTag(count * sizeof(PathSeg), 0x7918);
    info->segs = seg;
    a = pts;
    b = pts + 1;
    dist = 0.0f;
    i = 0;
    while (i < count) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        if ((flags & 1) && i == count - 1) {
            dx = pts->x - a->x;
            dy = pts->y - a->y;
            dz = pts->z - a->z;
        }
        len = HuSqrtf(dx * dx + dy * dy + dz * dz);
        seg->start = dist / total;
        seg->end = end = (dist + len) / total;
        if (end > 1.0f) {
            seg->end = 1.0001f;
        }
        dist += len;
        i++;
        a++;
        b++;
        seg++;
    }
    return info;
}

// Second copy of PathEval.
void mstory3_PathEvalB(SplinePath *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = sp->pos[sp->n - 1].x;
        out->y = sp->pos[sp->n - 1].y;
        out->z = sp->pos[sp->n - 1].z;
        return;
    }
    tm = sp->time;
    for (i = 0; i < sp->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= sp->n - 1) {
        i--;
    }
    tm = sp->time;
    if (sp->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[sp->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[sp->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    } else {
        if (i == 0) {
            k[0] = -1.0f;
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

// Second copy of PathFree.
void mstory3_PathFreeB(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

extern s16 mstory3_PlayerChrWaluigi;
extern s16 mstory3_ModelRootWaluigi;
void mstory3_MesWinCreate(void);
void mstory3_PlayerProcWaluigi();
void mstory3_DaisyProcWaluigi();
void mstory3_RivalProcWaluigi();
void mstory3_TumbleProcWaluigi();
void mstory3_StarProcWaluigi();
void mstory3_KoopaProcWaluigi();
void mstory3_BabyBowserProcWaluigi();
void mstory3_BabyBowser2ProcWaluigi();
void mstory3_StampProcWaluigi();
void mstory3_DustCloudProcWaluigi();
void mstory3_ScriptProcWaluigi();
void mstory3_StarFloatWaluigi();
void mstory3_StampFollowWaluigi();
void mstory3_VoiceProcWaluigi();

// Start the scene with Waluigi and Daisy.
void mstory3_SceneWaluigi(void) {
    mstory3_PlayerChrWaluigi = GwStory.chr;
    mstory3_MesWinCreate();
    mstory3_ModelRootWaluigi = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory3_PlayerProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_DaisyProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_RivalProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_TumbleProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_StarProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_KoopaProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_BabyBowserProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_BabyBowser2ProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_StampProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_DustCloudProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_ScriptProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_StarFloatWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_StampFollowWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory3_VoiceProcWaluigi, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory3_ModelRootWaluigi, 4, 4);
}

// Step that does nothing.
void mstory3_IdleStepWaluigi(void) {
}

typedef struct MStory3Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 signal;
    /* 0x0C */ s32 motionSoundOn;
    /* 0x10 */ s32 motionSound;
} MStory3Cast; // sizeof 0x14
extern MStory3Cast mstory3_ActorsWaluigi[];
extern u8 mstory3_PlayerChrLowWaluigi;
// While a character has motion sound on, play its sound each time its motion restarts (player,
// Waluigi and Daisy).
void mstory3_VoiceProcWaluigi(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory3_ActorsWaluigi[0].motionSoundOn == 1 && HmfModelData[mstory3_ActorsWaluigi[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory3_ActorsWaluigi[0].motionSound, mstory3_PlayerChrLowWaluigi);
        }
        if (mstory3_ActorsWaluigi[2].motionSoundOn == 1 && HmfModelData[mstory3_ActorsWaluigi[2].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory3_ActorsWaluigi[2].motionSound, 6);
            z = HmfModelData[mstory3_ActorsWaluigi[2].obj->model[1]].pos.z;
            if (z <= 0.0f) {
                vol = z / 15.0f + 127.0f;
            } else {
                vol = 127;
            }
            HuAudFXVolSet(se, vol);
        }
        if (mstory3_ActorsWaluigi[1].motionSoundOn == 1 && HmfModelData[mstory3_ActorsWaluigi[1].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory3_ActorsWaluigi[1].motionSound, 7);
        }
        HuPrcVSleep();
    }
}

// Destructor of the script process; does nothing.
void mstory3_ScriptIdleWaluigi(void) {
}

// Run the scene script.
void mstory3_ScriptProcWaluigi(void) {
    omObjData *obj = omAddObj(10, 0, 0, -1, NULL);

    mstory3_ScriptActorWaluigi.obj = obj;
    mstory3_ScriptActorWaluigi.signal = 0;
    mstory3_ScriptActorWaluigi.func = mstory3_ScriptOpenWaluigi;
    omPrcSetDestructor(0, mstory3_ScriptIdleWaluigi);
    while (TRUE) {
        mstory3_ScriptActorWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// First part of the scene.
void mstory3_ScriptOpenWaluigi(omObjData *obj) {
    s16 se;

    HuPrcSleep(30);
    CharFXPlay(0x26B, 7);
    CAST(3).func = (void *)mstory3_TumbleEnterWaluigi;
    HuPrcSleep(70);
    CAST(1).func = (void *)mstory3_DaisyLeaveWaluigi;
    while (TRUE) {
        if (CAST(3).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(3).signal = 0;
    mstory3_ModelFaceSet(CAST(3).obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimWaluigi[1]);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5A);
    mstory3_MesWinHide();
    mstory3_ModelFaceSet(CAST(3).obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimWaluigi[0]);
    MOT(0, 1, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, &mstory3_PlayerRotAWaluigi, 10);
    MOT(0, 0, 10, 0);
    mstory3_ObjRotTo(CAST(4).obj, &mstory3_StarRotAWaluigi, 10);
    mstory3_ObjRotTo(CAST(3).obj, &mstory3_TumbleRotAWaluigi, 10);
    HuAudFXPlay(0x159);
    MOT(4, 1, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5B);
    mstory3_MesWinHide();
    MOT(4, 0, 10, 2);
    mstory3_ObjRotTo(CAST(4).obj, &mstory3_StarRotBWaluigi, 10);
    CAST(8).func = (void *)mstory3_StampFlyAWaluigi;
    mstory3_ObjRotTo(CAST(3).obj, &mstory3_TumbleRotBWaluigi, 10);
    while (TRUE) {
        if (CAST(8).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(0).func = (void *)mstory3_PlayerHoldCardWaluigi;
    HuPrcSleep(40);
    mstory3_ObjRotTo(CAST(3).obj, &mstory3_TumbleRotCWaluigi, 50);
    mstory3_ObjRotTo(CAST(3).obj, &mstory3_TumbleRotDWaluigi, 40);
    while (TRUE) {
        if (CAST(0).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(0).signal = 0;
    CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    mstory3_ObjRotTo(CAST(0).obj, &mstory3_PlayerRotBWaluigi, 10);
    HuAudSeqPlay(0x72);
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[3]);
    MOT(0, 7, 10, 0);
    mstory3_MotionEndWait(CAST(0).obj->model[1]);
    se = CharFXPlay(0x262, mstory3_PlayerChrLowWaluigi);
    HuPrcSleep(30);
    mstory3_ObjRotTo(CAST(4).obj, &mstory3_StarRotCWaluigi, 3);
    mstory3_ObjMoveTo(CAST(4).obj, &mstory3_StarPosAWaluigi, 5);
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[1]);
    Hu3DModelAttrChange(CAST(0).obj->model[4], 4, 0);
    MOT(0, 8, 10, 0);
    mstory3_ObjRotTo(CAST(4).obj, &mstory3_StarRotDWaluigi, 3);
    CAST(4).signal = 0;
    CAST(3).func = (void *)mstory3_TumbleHopWaluigi;
    mstory3_ObjMoveToEx(CAST(4).obj, &mstory3_StarPosBWaluigi, 10, 0);
    mstory3_MotionEndWait(CAST(0).obj->model[1]);
    HuAudSeqPlay(0x26);
    MOT(0, 1, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, &mstory3_PlayerRotCWaluigi, 10);
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[0]);
    MOT(0, 0, 10, 2);
    CAST(8).func = (void *)mstory3_StampFlyBWaluigi;
    MOT(4, 1, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5D);
    mstory3_MesWinHide();
    MOT(4, 0, 10, 2);
    while (TRUE) {
        if (CAST(8).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(8).signal = 0;
    MOT(0, 1, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, &mstory3_StarRotBWaluigi, 10);
    MOT(0, 7, 10, 0);
    mstory3_MotionEndWait(CAST(0).obj->model[1]);
    CAST(10).func = (void *)mstory3_ScriptMainWaluigi;
}

extern Vec mstory3_RivalJumpPosWaluigi;
extern Vec mstory3_RivalRotAWaluigi;
extern Vec mstory3_KoopaRotAWaluigi;
extern s16 mstory3_PlayerFaceAnimCWaluigi;
extern s16 mstory3_RivalFaceAnimWaluigi[];
extern s16 mstory3_RivalFaceSlotWaluigi;
void mstory3_DoorSpin(void);
void mstory3_ObjMoveArc(omObjData *, Vec *, s32, s32);
void mstory3_StarTurnBWaluigi();
void mstory3_FaceKoopaWaluigi();
void mstory3_KoopaEnterWaluigi();
void mstory3_StampFlyCWaluigi();
void mstory3_TumbleSpinWaluigi();
void mstory3_StarSpinWaluigi();
void mstory3_StampMoveOutWaluigi();
void mstory3_TumbleDriftWaluigi();
void mstory3_KoopaMoveAWaluigi();
void mstory3_StarLookAroundWaluigi();
void mstory3_TumbleLookAroundWaluigi();
void mstory3_PlayerRetreatWaluigi();
void mstory3_RivalTurnAWaluigi();
void mstory3_ScriptEndWaluigi();
void mstory3_PlayerTurnBWaluigi(omObjData *obj);
void mstory3_TumbleTurnAWaluigi(omObjData *obj);
void mstory3_PlayerTurnToRivalWaluigi(omObjData *obj);
void mstory3_TumbleTurnToRivalWaluigi(omObjData *obj);
void mstory3_StarTurnToRivalWaluigi(omObjData *obj);
void mstory3_KoopaTurnToRivalWaluigi(omObjData *obj);

#define CAST(i) mstory3_ActorsWaluigi[i]
#define MOT(i, m, t, l) Hu3DMotionShiftSet(CAST(i).obj->model[1], HmfModelData[CAST(i).obj->motion[m]].motionNo, 0, t, l)

// Middle part of the scene.
void mstory3_ScriptMainWaluigi(void) {
    CAST(0).func = (void *)mstory3_PlayerTurnBWaluigi;
    CAST(3).func = (void *)mstory3_TumbleTurnAWaluigi;
    CAST(4).func = (void *)mstory3_StarTurnBWaluigi;
    HuAudFXPlay(0x29C);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5E);
    mstory3_MesWinHide();
    CAST(8).func = (void *)mstory3_FaceKoopaWaluigi;
    CAST(5).func = (void *)mstory3_KoopaEnterWaluigi;
    while (TRUE) {
        if (CAST(5).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(5).signal = 0;
    MOT(4, 3, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5F);
    mstory3_MesWinHide();
    MOT(4, 0, 10, 2);
    HuAudFXPlay(0x29D);
    MOT(5, 2, 10, 2);
    HuPrcSleep(5);
    CAST(8).func = (void *)mstory3_StampFlyCWaluigi;
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A60);
    mstory3_MesWinHide();
    MOT(0, 9, 10, 2);
    MOT(5, 3, 10, 2);
    HuPrcSleep(30);
    CAST(3).signal = 0;
    CAST(3).func = (void *)mstory3_TumbleSpinWaluigi;
    while (TRUE) {
        if (CAST(3).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(3).signal = 0;
    HuAudFXPlay(0x2AA);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A61);
    mstory3_MesWinHide();
    MOT(4, 3, 10, 2);
    mstory3_MesWinShow();
    HuAudSeqFadeOut(30);
    mstory3_MesSay(0x5A62);
    mstory3_MesWinHide();
    MOT(4, 0, 10, 2);
    CAST(3).signal = 1;
    CAST(3).func = (void *)mstory3_TumbleSpinWaluigi;
    CAST(4).func = (void *)mstory3_StarSpinWaluigi;
    MOT(0, 10, 10, 0);
    mstory3_ObjRotTo(CAST(5).obj, &mstory3_KoopaRotAWaluigi, 10);
    MOT(5, 6, 10, 0);
    mstory3_MotionEndWait(CAST(5).obj->model[1]);
    HuAudFXVolSet(CharFXPlay(0x2BD, 6), 0x50);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A63);
    HuAudSeqPlay(0x28);
    mstory3_MesWinHide();
    HuPrcSleep(10);
    MOT(0, 0, 10, 2);
    MOT(5, 0, 10, 2);
    Hu3DModelAttrChange(CAST(2).obj->model[1], 4, 0);
    Hu3DModelAttrChange(CAST(2).obj->model[2], 4, 0);
    MOT(2, 3, 10, 0);
    HuPrcSleep(5);
    HuAudFXPlay(0x228);
    mstory3_DoorSpin();
    CAST(0).func = (void *)mstory3_PlayerTurnToRivalWaluigi;
    CAST(3).func = (void *)mstory3_TumbleTurnToRivalWaluigi;
    CAST(4).func = (void *)mstory3_StarTurnToRivalWaluigi;
    CAST(5).func = (void *)mstory3_KoopaTurnToRivalWaluigi;
    MOT(2, 0, 10, 2);
    HuPrcSleep(10);
    CAST(8).func = (void *)mstory3_StampMoveOutWaluigi;
    HuPrcSleep(50);
    CAST(3).func = (void *)mstory3_TumbleHopWaluigi;
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A64);
    mstory3_MesWinHide();
    HuPrcSleep(10);
    MOT(4, 1, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A65);
    mstory3_MesWinHide();
    MOT(4, 0, 10, 2);
    CAST(3).func = (void *)mstory3_TumbleFaceRivalWaluigi;
    MOT(2, 2, 10, 2);
    CAST(1).func = (void *)mstory3_TumbleDriftWaluigi;
    Hu3DMotionSpeedSet(CAST(0).obj->model[1], 0.25f);
    MOT(0, 13, 10, 2);
    CAST(2).motionSoundOn = 1;
    CAST(2).motionSound = 40;
    mstory3_ObjMoveArc(CAST(2).obj, &mstory3_RivalJumpPosWaluigi, 180, 1);
    CAST(2).motionSoundOn = 0;
    Hu3DMotionSpeedSet(CAST(0).obj->model[1], 1.0f);
    MOT(0, 0, 10, 2);
    mstory3_ModelFaceSet(CAST(2).obj->model[1], mstory3_RivalFaceSlotWaluigi, mstory3_RivalFaceAnimWaluigi[3]);
    MOT(2, 4, 10, 0);
    mstory3_MotionEndWait(CAST(2).obj->model[1]);
    mstory3_ModelFaceSet(CAST(2).obj->model[1], mstory3_RivalFaceSlotWaluigi, mstory3_RivalFaceAnimWaluigi[0]);
    HuPrcSleep(30);
    MOT(2, 1, 10, 2);
    mstory3_ObjRotTo(CAST(2).obj, &mstory3_RivalRotAWaluigi, 10);
    CAST(2).motionSoundOn = 1;
    CAST(2).motionSound = 31;
    mstory3_ObjStepForward(CAST(2).obj, 17.0f, 10);
    CAST(2).motionSoundOn = 0;
    MOT(2, 7, 10, 0);
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimCWaluigi);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A66);
    mstory3_MesWinHide();
    CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    CAST(3).func = (void *)mstory3_IdleStepWaluigi;
    CAST(4).func = (void *)mstory3_IdleStepWaluigi;
    CAST(5).func = (void *)mstory3_KoopaMoveAWaluigi;
    CAST(4).func = (void *)mstory3_StarLookAroundWaluigi;
    CAST(3).signal = 0;
    CAST(3).func = (void *)mstory3_TumbleLookAroundWaluigi;
    CAST(0).func = (void *)mstory3_PlayerRetreatWaluigi;
    CAST(2).func = (void *)mstory3_RivalTurnAWaluigi;
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A67);
    mstory3_MesWinHide();
    while (TRUE) {
        if (CAST(5).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(5).signal = 0;
    CAST(10).func = (void *)mstory3_ScriptEndWaluigi;
}

extern Vec mstory3_SavedRotWaluigi;
extern f32 mstory3_SavedRotYWaluigi[];
extern Vec mstory3_TurnRotAWaluigi;
extern f32 mstory3_SideRotYWaluigi[];
extern Vec mstory3_TurnRotBWaluigi;
extern s16 mstory3_RivalFaceAnimDWaluigi;
void mstory3_MesSayName(s32 mesNo);
void mstory3_ExitRequest(void);
void mstory3_PlayerLookAroundWaluigi();
void mstory3_KoopaMoveBWaluigi();
void mstory3_DustCloudOpenWaluigi();
void mstory3_RivalFlailWaluigi();
void mstory3_PlayerTurnStepsWaluigi();
void mstory3_StarTurnStepsWaluigi();
void mstory3_TumbleTurnStepsWaluigi();
void mstory3_KoopaActAWaluigi();
void mstory3_RivalMoveAwayWaluigi();
void mstory3_PlayerLeapWaluigi();
void mstory3_TumbleLeapWaluigi();
void mstory3_StarLeapWaluigi();
void mstory3_BabyBowserMoveAWaluigi();
void mstory3_BabyBowser2MoveAWaluigi();
void mstory3_BabyBowserActAWaluigi();
void mstory3_BabyBowser2ActAWaluigi();
void mstory3_BabyBowserActBWaluigi();

// Last part of the scene, ending with the exit request.
void mstory3_ScriptEndWaluigi(void) {
    CAST(4).func = (void *)mstory3_StarLookAroundWaluigi;
    CAST(3).func = (void *)mstory3_TumbleLookAroundWaluigi;
    CAST(0).func = (void *)mstory3_PlayerLookAroundWaluigi;
    MOT(2, 7, 10, 0);
    mstory3_ModelFaceSet(CAST(2).obj->model[1], mstory3_RivalFaceSlotWaluigi, mstory3_RivalFaceAnimDWaluigi);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A69);
    mstory3_MesWinHide();
    MOT(2, 0, 10, 2);
    CAST(4).func = (void *)mstory3_StarLookAroundWaluigi;
    CAST(3).func = (void *)mstory3_TumbleLookAroundWaluigi;
    CAST(0).func = (void *)mstory3_PlayerLookAroundWaluigi;
    MOT(5, 7, 10, 0);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A6A);
    mstory3_MesWinHide();
    MOT(5, 7, 10, 0);
    MOT(2, 7, 10, 0);
    HuPrcSleep(10);
    CAST(5).func = (void *)mstory3_KoopaMoveBWaluigi;
    CAST(9).func = (void *)mstory3_DustCloudOpenWaluigi;
    CAST(2).func = (void *)mstory3_RivalFlailWaluigi;
    HuPrcSleep(120);
    CAST(2).signal = 1;
    HuPrcSleep(10);
    while (TRUE) {
        if (CAST(9).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(9).signal = 0;
    HuPrcSleep(20);
    CAST(2).func = (void *)mstory3_IdleStepWaluigi;
    MOT(2, 1, 10, 2);
    mstory3_ObjRotTo(CAST(2).obj, &mstory3_TurnRotAWaluigi, 5);
    MOT(2, 0, 10, 2);
    HmfModelData[CAST(2).obj->model[1]].rot.y = 0.0f;
    MOT(2, 6, 10, 2);
    CAST(0).signal = 1;
    CAST(4).signal = 1;
    CAST(3).signal = 1;
    HuAudFXPlay(0x2C4);
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A6C);
    mstory3_MesWinHide();
    HuPrcSleep(5);
    CAST(0).func = (void *)mstory3_PlayerTurnStepsWaluigi;
    CAST(4).func = (void *)mstory3_StarTurnStepsWaluigi;
    CAST(3).func = (void *)mstory3_TumbleTurnStepsWaluigi;
    HuAudFXPlay(0x29E);
    CAST(5).func = (void *)mstory3_KoopaActAWaluigi;
    mstory3_MesWinShow();
    mstory3_MesSayName(0x5A6D);
    mstory3_MesWinHide();
    HuPrcSleep(5);
    CAST(0).func = (void *)mstory3_PlayerTurnStepsWaluigi;
    CAST(4).func = (void *)mstory3_StarTurnStepsWaluigi;
    CAST(3).func = (void *)mstory3_TumbleTurnStepsWaluigi;
    MOT(2, 1, 10, 2);
    mstory3_ObjRotTo(CAST(2).obj, &mstory3_TurnRotBWaluigi, 10);
    MOT(2, 0, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSayName(0x5A6F);
    mstory3_MesWinHide();
    MOT(2, 1, 10, 2);
    mstory3_ObjRotTo(CAST(2).obj, &mstory3_TurnRotAWaluigi, 10);
    MOT(2, 0, 10, 2);
    MOT(2, 7, 10, 0);
    mstory3_MotionEndWait(CAST(2).obj->model[1]);
    MOT(2, 1, 10, 2);
    mstory3_ObjRotTo(CAST(2).obj, &mstory3_SavedRotWaluigi, 10);
    MOT(2, 0, 10, 2);
    CAST(2).func = (void *)mstory3_RivalMoveAwayWaluigi;
    while (TRUE) {
        if (CAST(2).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(2).signal = 0;
    CAST(0).func = (void *)mstory3_PlayerLeapWaluigi;
    CAST(4).func = (void *)mstory3_TumbleLeapWaluigi;
    CAST(3).func = (void *)mstory3_StarLeapWaluigi;
    HuPrcSleep(30);
    mstory3_SavedRotYWaluigi[0] = HmfModelData[CAST(0).obj->model[1]].rot.y;
    mstory3_SideRotYWaluigi[0] = -62.78f;
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[0]);
    MOT(0, 1, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, (Vec *)&mstory3_SideRotYWaluigi[-1], 10);
    MOT(0, 0, 10, 2);
    HuPrcSleep(40);
    MOT(0, 1, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, &mstory3_TurnRotAWaluigi, 10);
    MOT(0, 0, 10, 2);
    HuPrcSleep(15);
    mstory3_ModelFaceSet(CAST(0).obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[2]);
    MOT(0, 11, 10, 0);
    mstory3_MotionEndWait(CAST(0).obj->model[1]);
    MOT(0, 2, 10, 2);
    mstory3_ObjRotTo(CAST(0).obj, (Vec *)&mstory3_SavedRotYWaluigi[-1], 3);
    CAST(0).func = (void *)mstory3_PlayerLeapWaluigi;
    HuPrcSleep(60);
    CAST(6).func = (void *)mstory3_BabyBowserMoveAWaluigi;
    CAST(7).func = (void *)mstory3_BabyBowser2MoveAWaluigi;
    HuPrcSleep(15);
    HuAudFXPlay(0x2A0);
    mstory3_MesWinShow();
    mstory3_MesSayName(0x5A6E);
    mstory3_MesWinHide();
    while (TRUE) {
        if (CAST(7).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(7).signal = 0;
    CAST(6).func = (void *)mstory3_BabyBowserActAWaluigi;
    CAST(7).func = (void *)mstory3_BabyBowser2ActAWaluigi;
    while (TRUE) {
        if (CAST(6).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(6).signal = 0;
    CAST(6).func = (void *)mstory3_BabyBowserActBWaluigi;
    HuPrcSleep(60);
    mstory3_ExitRequest();
    CAST(10).func = (void *)mstory3_IdleStepWaluigi;
}

// Destructor of the player process; does nothing.
void mstory3_PlayerIdleWaluigi(void) {
}

// Create the player character and run its steps.
void mstory3_PlayerProcWaluigi(void) {
    MsMotTbl4 motions = mstory3_PlayerMotionTblWaluigi;
    omObjData *obj;
    void *data;
    s32 chr;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(0).obj = obj;
    CAST(0).signal = 0;
    CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    CAST(0).motionSoundOn = 0;
    CAST(0).motionSound = 0x1F;
    chr = mstory3_PlayerChrWaluigi;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 3, motions.v[chr][1] | 0x1D0000);
    MotionRead(obj, 4, motions.v[chr][0] | 0x1D0000);
    MotionRead(obj, 5, motions.v[chr][2] | 0x1D0000);
    MotionRead(obj, 6, motions.v[chr][3] | 0x1D0000);
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x21));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x72));
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x6C));
    MotionRead(obj, 11, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 12, HuCharDataIdGet(chr, 0x9B));
    MotionRead(obj, 13, HuCharDataIdGet(chr, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    if (mstory3_PlayerChrWaluigi == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelPosSet(obj->model[4], -120.0f, 0.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    data = DataRead(HuCharDataIdGet(chr, 0xA4));
    mstory3_PlayerFaceAnimWaluigi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory3_PlayerFaceNamesWaluigi[chr]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_PlayerFaceAnimWaluigi[0], 1, 0);
    HmfAnimBankSet(mstory3_PlayerFaceAnimWaluigi[0], 0);
    mstory3_PlayerFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimWaluigi[0], 0, mstory3_PlayerFaceNamesWaluigi[chr]);
    data = DataRead(HuCharDataIdGet(chr, 0xA9));
    mstory3_PlayerFaceAnimWaluigi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_PlayerFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimWaluigi[0], 0, mstory3_PlayerFaceNamesWaluigi[chr]);
    data = DataRead(HuCharDataIdGet(chr, 0xAA));
    mstory3_PlayerFaceAnimWaluigi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_PlayerFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimWaluigi[0], 0, mstory3_PlayerFaceNamesWaluigi[chr]);
    data = DataRead(HuCharDataIdGet(chr, 0xA5));
    mstory3_PlayerFaceAnimWaluigi[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_PlayerFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimWaluigi[0], 0, mstory3_PlayerFaceNamesWaluigi[chr]);
    data = DataRead(HuCharDataIdGet(chr, 0xA6));
    mstory3_PlayerFaceAnimWaluigi[4] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimWaluigi[0]);
    omPrcSetDestructor(0, mstory3_PlayerIdleWaluigi);
    while (TRUE) {
        mstory3_PlayerFuncWaluigi((s32)obj);
        HuPrcVSleep();
    }
}

// Play a motion, wait, and return to standing.
void mstory3_PlayerActAWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_PlayerFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

// Turn the player.
void mstory3_PlayerTurnAWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ObjRotTo(obj, &mstory3_PlayerTurnARotWaluigi, 10);
    mstory3_PlayerFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

const char mstory3_FaceNameDaisyWaluigi[] = "c301l_0_DEF";

const char mstory3_FaceNameWaluigiWaluigi[] = "c300l_0_DEF";

const char mstory3_FaceNameDkWaluigi[] = "c005l_0_DEF";

const char mstory3_FaceNameWarioWaluigi[] = "c004l_0_DEF";

const char mstory3_FaceNameYoshiWaluigi[] = "c003l_0_DEF";

const char mstory3_FaceNamePeachWaluigi[] = "c002l_0_DEF";

const char mstory3_FaceNameLuigiWaluigi[] = "c001l_0_DEF";

const char mstory3_FaceNameMarioWaluigi[] = "c000l_0_DEF";

const Vec mstory3_PlayerTurnARotWaluigi = { 0.0f, 150.0f, 0.0f };

typedef struct MStory3Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory3Motion;

MStory3Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory3_StampCardStart(s32 place);
s32 mstory3_StampCardDoneGet(void);
void mstory3_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
extern omObjData *mstory3_StampObjWaluigi;
extern s32 mstory3_StampSignalWaluigi;

// Take out the card item, show Stamp Card stamp 5 (Beauty), and put the card away.
void mstory3_PlayerHoldCardWaluigi(omObjData *obj) {
    MStory3Motion *card;
    s32 i;
    f32 scale;
    f32 frame;
    s32 *flags;

    HuPrcSleep(70);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[13]].motionNo, 0, 10, 2);
    mstory3_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory3_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    while (TRUE) {
        if (mstory3_StampSignalWaluigi == 2) {
            break;
        }
        HuPrcVSleep();
    }
    mstory3_StampSignalWaluigi = 0;
    Hu3DModelAttrChange(mstory3_StampObjWaluigi->model[1], 4, 4);
    Hu3DModelAttrChange(mstory3_StampObjWaluigi->model[3], 4, 4);
    Hu3DMotionTrackOff(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x45);
    Hu3DMotionTrackOff(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOff(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x47);
    card = Hu3DModelObjGroupGet(obj->model[1], "item_hook");
    for (i = 0; i < 10; i++) {
        scale = sindf(i * 18.0f) * 0.8 + 1.0;
        card->scale.x = scale;
        card->scale.y = scale;
        card->scale.z = scale;
        card->scale2.x = scale;
        card->scale2.y = scale;
        card->scale2.z = scale;
        HuPrcVSleep();
    }
    Hu3DMotionTrackOn(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x47);
    Hu3DMotionTrackOn(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOn(obj->model[1], HmfModelData[obj->model[1]].motionNo, "item_hook", 0x1B, 0x45);
    mstory3_StampCardStart(5);
    while (mstory3_StampCardDoneGet() != 1) {
        HuPrcVSleep();
    }
    mstory3_MesWinShow();
    mstory3_MesSay(0x5A5C);
    mstory3_MesWinHide();
    Hu3DMotionCopy(obj->model[1], obj->motion[4]);
    Hu3DMotionAttrChange(obj->model[1], 4, 4);
    Hu3DMotionSpeedSet(obj->model[1], 2.0f);
    Hu3DMotionTimeSet(obj->model[1], Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02);
    do {
        frame = HmfModelData[obj->model[1]].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(obj->model[1], obj->motion[3]);
    Hu3DMotionAttrChange(obj->model[1], 4, 4);
    Hu3DMotionTimeSet(obj->model[1], Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02);
    do {
        frame = HmfModelData[obj->model[1]].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(obj->model[1], 1.0f);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    HuAudSeqFadeOut(20);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ActorsWaluigi[0].signal = 1;
    mstory3_ActorsWaluigi[0].func = mstory3_IdleStepWaluigi;
}

// Turn the player.
void mstory3_PlayerTurnBWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &mstory3_PlayerTurnBRotWaluigi, 5);
    mstory3_PlayerFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

void mstory3_ObjStepBack(omObjData *, f32, s32);

// Step backward for 60 frames.
void mstory3_PlayerStepBackWaluigi(omObjData *obj) {
    CAST(0).motionSoundOn = 1;
    CAST(0).motionSound = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjStepBack(obj, 1.5f, 60);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    CAST(0).motionSoundOn = 0;
    CAST(0).func = mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_PlayerTurnCRotWaluigi;

// Turn the player.
void mstory3_PlayerTurnCWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &mstory3_PlayerTurnCRotWaluigi, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    CAST(0).func = mstory3_IdleStepWaluigi;
}

// Turn, then keep facing Waluigi.
void mstory3_PlayerTurnToRivalWaluigi(omObjData *obj) {
    mstory3_ObjRotTo(obj, &mstory3_PlayerToRivalRotWaluigi, 5);
    mstory3_PlayerFuncWaluigi = mstory3_PlayerFaceRivalWaluigi;
}

// Keep the player turned to Waluigi.
void mstory3_PlayerFaceRivalWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

extern const Vec mstory3_PlayerRetreatRotWaluigi;

// Turn and walk backward, then look around.
void mstory3_PlayerRetreatWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &mstory3_PlayerRetreatRotWaluigi, 10);
    CAST(0).motionSoundOn = 1;
    CAST(0).motionSound = 31;
    mstory3_ObjStepBack(obj, 6.0f, 30);
    CAST(0).motionSoundOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    CAST(0).func = (void *)mstory3_PlayerLookAroundWaluigi;
}

// Turn and change face in the next of three ways, counted by the signal.
void mstory3_PlayerTurnStepsWaluigi(omObjData *obj) {
    if (CAST(0).signal == 1) {
        mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimEWaluigi);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_PlayerStepsRotBWaluigi, 10);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        CAST(0).signal = 2;
        CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    } else if (CAST(0).signal == 2) {
        mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotWaluigi, mstory3_PlayerFaceAnimCWaluigi);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_PlayerStepsRotAWaluigi, 10);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        CAST(0).signal = 3;
        CAST(0).func = (void *)mstory3_PlayerFaceRivalBWaluigi;
    } else if (CAST(0).signal == 3) {
        mstory3_ObjRotTo(obj, &mstory3_PlayerStepsRotBWaluigi, 10);
        CAST(0).func = (void *)mstory3_PlayerFaceRivalBWaluigi;
    }
}

// Keep the player turned to Waluigi.
void mstory3_PlayerFaceRivalBWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

// Rush forward a long way.
void mstory3_PlayerLeapWaluigi(omObjData *obj) {
    HuPrcSleep(5);
    CAST(0).motionSoundOn = 1;
    CAST(0).motionSound = 40;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    mstory3_ObjStepForward(obj, 20.0f, 15);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    CAST(0).motionSoundOn = 0;
    CAST(0).func = mstory3_IdleStepWaluigi;
}

// Turn to one side or the other, alternating.
void mstory3_PlayerLookAroundWaluigi(omObjData *obj) {
    if (CAST(0).signal == 0) {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_PlayerLookRotAWaluigi, 10);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        CAST(0).signal = 1;
        CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    } else if (CAST(0).signal == 1) {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_PlayerLookRotBWaluigi, 10);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        CAST(0).signal = 2;
        CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    } else if (CAST(0).signal == 2) {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_PlayerLookRotAWaluigi, 10);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        CAST(0).signal = 0;
        CAST(0).func = (void *)mstory3_IdleStepWaluigi;
    }
}

// Destructor of the Daisy process; does nothing.
void mstory3_DaisyIdleWaluigi(void) {
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
    s32 motionSound;
} mstory3_DaisyActorWaluigi;

// Create Daisy and run its steps.
void mstory3_DaisyProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory3_DaisyActorWaluigi.obj = obj;
    mstory3_DaisyActorWaluigi.signal = 0;
    mstory3_DaisyActorWaluigi.func = mstory3_IdleStepWaluigi;
    mstory3_DaisyActorWaluigi.motionSoundOn = 0;
    mstory3_DaisyActorWaluigi.motionSound = 0x1F;
    obj->model[1] = ModelRead3(0x90000, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    MotionRead(obj, 0, 0x90004);
    MotionRead(obj, 1, 0x1D007A);
    MotionRead(obj, 2, 0x1D0051);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 0x1E, 2);
    Hu3DModelPosSet(obj->model[1], 150.0f, 0.0f, 384.0f);
    Hu3DModelPosSet(obj->model[2], 150.0f, -5.0f, 384.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 340.0f, 0.0f);
    omPrcSetDestructor(0, mstory3_DaisyIdleWaluigi);
    while (1) {
        mstory3_DaisyActorWaluigi.func(obj);
        HuPrcVSleep();
    }
}

const Vec mstory3_PlayerTurnBRotWaluigi = { 0.0f, -99.79999f, 0.0f };

const Vec mstory3_PlayerTurnCRotWaluigi = { 0.0f, -221.9f, 0.0f };

const Vec mstory3_PlayerToRivalRotWaluigi = { 0.0f, -198.1f, 0.0f };

const Vec mstory3_PlayerRetreatRotWaluigi = { 0.0f, 0.0f, 0.0f };

const Vec mstory3_PlayerStepsRotAWaluigi = { 0.0f, 22.11f, 0.0f };

const Vec mstory3_PlayerStepsRotBWaluigi = { 0.0f, -23.36f, 0.0f };

const Vec mstory3_PlayerLookRotAWaluigi = { 0.0f, -23.36f, 0.0f };

const Vec mstory3_PlayerLookRotBWaluigi = { 0.0f, 22.11f, 0.0f };
const Vec mstory3_UnusedVecWaluigi = { 0.0f, 0.0f, 0.0f };

const Vec mstory3_DaisyLeavePosWaluigi = { 200.0f, 0.0f, 1200.0f };

// Daisy moves off and is hidden.
void mstory3_DaisyLeaveWaluigi(omObjData *obj) {
    HuAudFXPlay(0x28E);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    CAST(1).motionSoundOn = 1;
    CAST(1).motionSound = 40;
    mstory3_ObjMoveTo(obj, (Vec *)&mstory3_DaisyLeavePosWaluigi, 40);
    CAST(1).motionSoundOn = 0;
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    CAST(1).func = mstory3_IdleStepWaluigi;
}

// Step of the Daisy slot: push the stamp of mischief sideways a little.
void mstory3_StampDriftWaluigi(void) {
    Vec pos;

    pos.x = HmfModelData[CAST(8).obj->model[2]].pos.x;
    pos.y = HmfModelData[CAST(8).obj->model[2]].pos.y;
    pos.z = HmfModelData[CAST(8).obj->model[2]].pos.z;
    pos.x += 0.5f;
    Hu3DModelPosSet(CAST(8).obj->model[2], pos.x, pos.y, pos.z);
    HuParticleEmitterPosSet(CAST(8).obj->model[5], pos.x, pos.y - 40.0f, pos.z);
}

void mstory3_DoorOpen(void);
void mstory3_DoorHoldOpen(void);

// Show Waluigi as the door opens.
void mstory3_RivalAppearWaluigi(void) {
    omObjData *obj = CAST(2).obj;

    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory3_DoorOpen();
    HuPrcSleep(3);
    mstory3_DoorHoldOpen();
    CAST(1).func = mstory3_IdleStepWaluigi;
}

const Vec mstory3_TumbleDriftPosWaluigi = { 138.0f, 100.0f, 214.0f };

// Step of the Daisy slot: move Tumble slowly to a new point.
void mstory3_TumbleDriftWaluigi(void) {
    mstory3_ObjMoveToEx(CAST(3).obj, (Vec *)&mstory3_TumbleDriftPosWaluigi, 180, 0);
    CAST(1).func = mstory3_IdleStepWaluigi;
}

// Destructor of the Waluigi process; does nothing.
void mstory3_RivalIdleWaluigi(void) {
}

// Create Waluigi and run its steps.
void mstory3_RivalProcWaluigi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(2).obj = obj;
    CAST(2).signal = 0;
    CAST(2).func = (void *)mstory3_IdleStepWaluigi;
    CAST(2).motionSoundOn = 0;
    CAST(2).motionSound = 0x1F;
    obj->model[1] = ModelRead3(0x800A0, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    MotionRead(obj, 0, 0x80000);
    MotionRead(obj, 1, 0x80001);
    MotionRead(obj, 2, 0x80002);
    MotionRead(obj, 3, 0x80005);
    MotionRead(obj, 4, 0x8002F);
    MotionRead(obj, 5, 0x80072);
    MotionRead(obj, 6, 0x1D0075);
    MotionRead(obj, 7, 0x80033);
    MotionRead(obj, 8, 0x80003);
    MotionRead(obj, 9, 0x80005);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], 608.1f, -85.8f, -1390.3f);
    Hu3DModelPosSet(obj->model[2], 608.1f, -85.8f, -1390.3f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    data = DataRead(HuCharDataIdGet(6, 0xA4));
    mstory3_RivalFaceAnimWaluigi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory3_FaceNameWaluigiWaluigi);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_RivalFaceAnimWaluigi[0], 1, 0);
    HmfAnimBankSet(mstory3_RivalFaceAnimWaluigi[0], 0);
    mstory3_RivalFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_RivalFaceAnimWaluigi[0], 0, mstory3_FaceNameWaluigiWaluigi);
    data = DataRead(HuCharDataIdGet(6, 0xA9));
    mstory3_RivalFaceAnimWaluigi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_RivalFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_RivalFaceAnimWaluigi[0], 0, mstory3_FaceNameWaluigiWaluigi);
    data = DataRead(HuCharDataIdGet(6, 0xAA));
    mstory3_RivalFaceAnimWaluigi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_RivalFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_RivalFaceAnimWaluigi[0], 0, mstory3_FaceNameWaluigiWaluigi);
    data = DataRead(HuCharDataIdGet(6, 0xA5));
    mstory3_RivalFaceAnimWaluigi[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_ModelFaceSet(obj->model[1], mstory3_RivalFaceSlotWaluigi, mstory3_RivalFaceAnimWaluigi[0]);
    omPrcSetDestructor(0, mstory3_RivalIdleWaluigi);
    while (TRUE) {
        ((void (*)(omObjData *))CAST(2).func)(obj);
        HuPrcVSleep();
    }
}

extern const Vec mstory3_RivalTurnARotWaluigi;

// Turn Waluigi.
void mstory3_RivalTurnAWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(CAST(2).obj->model[1], HmfModelData[CAST(2).obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &mstory3_RivalTurnARotWaluigi, 10);
    Hu3DMotionShiftSet(CAST(2).obj->model[1], HmfModelData[CAST(2).obj->motion[0]].motionNo, 0, 10, 2);
    CAST(2).func = mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_RivalMoveAwayPosWaluigi;
void mstory3_StampSlideWaluigi(omObjData *obj);

// Waluigi moves to the right as the stamp of mischief slides off.
void mstory3_RivalMoveAwayWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    CAST(8).func = mstory3_StampSlideWaluigi;
    Hu3DMotionShiftSet(CAST(0).obj->model[1], HmfModelData[CAST(0).obj->motion[13]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(CAST(0).obj->model[1], 0.5f);
    CAST(2).motionSoundOn = 1;
    CAST(2).motionSound = 40;
    mstory3_ObjMoveTo(obj, &mstory3_RivalMoveAwayPosWaluigi, 60);
    CAST(2).motionSoundOn = 0;
    Hu3DMotionSpeedSet(CAST(0).obj->model[1], 1.0f);
    Hu3DMotionShiftSet(CAST(0).obj->model[1], HmfModelData[CAST(0).obj->motion[0]].motionNo, 0, 10, 2);
    CAST(2).signal = 1;
    CAST(2).func = mstory3_IdleStepWaluigi;
}

// Destructor of the Tumble process; does nothing.
void mstory3_TumbleIdleWaluigi(void) {
}

const Vec mstory3_RivalTurnARotWaluigi = { 0.0f, -90.0f, 0.0f };

const Vec mstory3_RivalMoveAwayPosWaluigi = { 600.0f, 0.0f, 480.0f };

// Create Tumble and run its steps.
void mstory3_TumbleProcWaluigi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(3).obj = obj;
    CAST(3).signal = 0;
    CAST(3).func = (void *)mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], 38.0f, 100.0f, 214.0f);
    Hu3DModelPosSet(obj->model[2], 38.0f, -5.0f, 214.0f);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory3_TumbleFaceAnimWaluigi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    mstory3_TumbleFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_TumbleFaceAnimWaluigi[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0080);
    mstory3_TumbleFaceAnimWaluigi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_TumbleFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_TumbleFaceAnimWaluigi[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0083);
    mstory3_TumbleFaceAnimWaluigi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_TumbleFaceAnimWaluigi[0], 1, 0);
    HmfAnimBankSet(mstory3_TumbleFaceAnimWaluigi[0], 0);
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimWaluigi[0]);
    omPrcSetDestructor(0, mstory3_TumbleIdleWaluigi);
    while (TRUE) {
        ((void (*)(omObjData *))CAST(3).func)(obj);
        HuPrcVSleep();
    }
}

const Vec mstory3_TumbleEnterRotAWaluigi = { 10.0f, 378.9f, 0.0f };

// Tumble flies in while the others react.
void mstory3_TumbleEnterWaluigi(omObjData *obj) {
    HuPrcSleep(60);
    CAST(0).func = (void *)mstory3_PlayerActAWaluigi;
    CAST(4).func = (void *)mstory3_StarTurnAWaluigi;
    mstory3_ObjRotTo(obj, &mstory3_TumbleEnterRotAWaluigi, 30);
    mstory3_ObjMoveTo(obj, &mstory3_TumbleEnterPosAWaluigi, 20);
    HuPrcSleep(30);
    mstory3_ObjRotTo(obj, &mstory3_TumbleEnterRotBWaluigi, 10);
    mstory3_ObjMoveTo(obj, &mstory3_TumbleEnterPosBWaluigi, 15);
    CAST(0).func = (void *)mstory3_PlayerTurnAWaluigi;
    mstory3_ObjRotTo(obj, &mstory3_TumbleEnterRotCWaluigi, 10);
    CAST(3).signal = 1;
    CAST(3).func = (void *)mstory3_IdleStepWaluigi;
}

const Vec mstory3_TumbleEnterRotBWaluigi = { 0.0f, 134.2f, 0.0f };

const Vec mstory3_TumbleEnterRotCWaluigi = { 20.0f, 320.0f, 0.0f };

const Vec mstory3_TumbleEnterPosAWaluigi = { 88.0f, 100.0f, 360.0f };

const Vec mstory3_TumbleEnterPosBWaluigi = { 238.0f, 100.0f, 214.0f };


// Tumble hops and changes face.
void mstory3_TumbleHopWaluigi(omObjData *obj) {
    f32 y;
    f32 s;
    s16 i;

    y = HmfModelData[obj->model[1]].pos.y;
    for (i = 0; i < 12; i++) {
        s = sindf(i * 15.0) * 80.0f;
        HmfModelData[obj->model[1]].pos.y = y + s;
        HuPrcVSleep();
    }
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimCWaluigi);
    CAST(3).signal = 1;
    CAST(3).func = mstory3_IdleStepWaluigi;
}

// Set the face and turn Tumble.
void mstory3_TumbleTurnAWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimWaluigi[0]);
    mstory3_ObjRotTo(obj, mstory3_TumbleTurnARotWaluigi, 5);
    mstory3_TumbleFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

const Vec mstory3_TumbleTurnARotWaluigi[] = { { 0.0f, 285.8f, 0.0f } };

void mstory3_StarTurnCWaluigi(omObjData *obj);
void mstory3_KoopaTurnAWaluigi(omObjData *obj);

// Tumble hops, then starts steps of the player, Star and Koopa.
void mstory3_TumbleSignalHopWaluigi(omObjData *obj) {
    f32 y;
    f32 s;
    s16 i;

    y = HmfModelData[obj->model[1]].pos.y;
    for (i = 0; i < 10; i++) {
        s = sindf(i * 15.0) * 100.0f;
        HmfModelData[obj->model[1]].pos.y = y + s;
        HuPrcVSleep();
    }
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimCWaluigi);
    CAST(0).func = mstory3_PlayerTurnCWaluigi;
    CAST(4).func = mstory3_StarTurnCWaluigi;
    CAST(5).func = mstory3_KoopaTurnAWaluigi;
    CAST(3).signal = 1;
    CAST(3).func = mstory3_IdleStepWaluigi;
}

// Turn, then keep facing Waluigi.
void mstory3_TumbleTurnToRivalWaluigi(omObjData *obj) {
    mstory3_ObjRotTo(obj, &mstory3_TumbleToRivalRotWaluigi, 5);
    mstory3_TumbleFuncWaluigi = mstory3_TumbleFaceRivalWaluigi;
}

// Keep Tumble turned to Waluigi.
void mstory3_TumbleFaceRivalWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

extern const Vec mstory3_TumbleStepsRotAWaluigi;
extern const Vec mstory3_TumbleStepsRotBWaluigi;
extern s16 mstory3_TumbleFaceAnimBWaluigi;
void mstory3_TumbleFaceRivalBWaluigi(s32);
// Turn and change face in the next of three ways, counted by the signal.
void mstory3_TumbleTurnStepsWaluigi(omObjData *obj) {
    if (CAST(3).signal == 1) {
        mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimWaluigi[0]);
        mstory3_ObjRotTo(obj, &mstory3_TumbleStepsRotAWaluigi, 10);
        CAST(3).signal = 2;
        CAST(3).func = mstory3_IdleStepWaluigi;
    } else if (CAST(3).signal == 2) {
        mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimBWaluigi);
        mstory3_ObjRotTo(obj, &mstory3_TumbleStepsRotBWaluigi, 10);
        CAST(3).signal = 3;
        CAST(3).func = (void *)mstory3_TumbleFaceRivalBWaluigi;
    } else if (CAST(3).signal == 3) {
        mstory3_ObjRotTo(obj, &mstory3_TumbleStepsRotAWaluigi, 10);
        CAST(3).func = (void *)mstory3_TumbleFaceRivalBWaluigi;
    }
}

// Keep Tumble turned to Waluigi.
void mstory3_TumbleFaceRivalBWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

// Rush forward a long way.
void mstory3_TumbleLeapWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ObjStepForward(obj, 20.0f, 60);
    mstory3_TumbleFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_TumbleLookRotAWaluigi;
extern const Vec mstory3_TumbleLookRotBWaluigi;
// Turn to one side or the other, alternating.
void mstory3_TumbleLookAroundWaluigi(omObjData *obj) {
    if (mstory3_ActorsWaluigi[3].signal == 0) {
        mstory3_ObjRotTo(obj, &mstory3_TumbleLookRotAWaluigi, 10);
        mstory3_ActorsWaluigi[3].signal = 1;
        mstory3_ActorsWaluigi[3].func = mstory3_IdleStepWaluigi;
    } else if (mstory3_ActorsWaluigi[3].signal == 1) {
        mstory3_ObjRotTo(obj, &mstory3_TumbleLookRotBWaluigi, 10);
        mstory3_ActorsWaluigi[3].signal = 2;
        mstory3_ActorsWaluigi[3].func = mstory3_IdleStepWaluigi;
    } else if (mstory3_ActorsWaluigi[3].signal == 2) {
        mstory3_ObjRotTo(obj, &mstory3_TumbleLookRotAWaluigi, 10);
        mstory3_ActorsWaluigi[3].signal = 0;
        mstory3_ActorsWaluigi[3].func = mstory3_IdleStepWaluigi;
    }
}

void mstory3_TumbleSignalHopWaluigi();
// Spin to one side and back.
void mstory3_TumbleSpinWaluigi(omObjData *obj) {
    f32 y;
    f32 s;
    s16 i;

    if (CAST(3).signal == 0) {
        HuPrcSleep(30);
    }
    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 10; i++) {
        s = sindf(i * 9.0f) * 120.0f;
        HmfModelData[obj->model[1]].rot.y = y + s;
        HuPrcVSleep();
    }
    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 15; i++) {
        s = sindf(i * 4.5f) * 240.0f;
        HmfModelData[obj->model[1]].rot.y = y - s;
        HuPrcVSleep();
    }
    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 10; i++) {
        s = sindf(i * 9.0f) * 120.0f;
        HmfModelData[obj->model[1]].rot.y = y + s;
        HuPrcVSleep();
    }
    if (CAST(3).signal == 0) {
        CAST(3).signal = 0;
        CAST(3).func = mstory3_TumbleSignalHopWaluigi;
    } else {
        CAST(3).signal = 0;
        CAST(3).func = mstory3_IdleStepWaluigi;
    }
}

// Destructor of the Star process; does nothing.
void mstory3_StarIdleWaluigi(void) {
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
} mstory3_StarActorWaluigi;

// Create the Millennium Star and run its steps.
void mstory3_StarProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory3_StarActorWaluigi.obj = obj;
    mstory3_StarActorWaluigi.signal = 0;
    mstory3_StarActorWaluigi.func = mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    MotionRead(obj, 3, 0xA0129);
    MotionRead(obj, 4, 0xA012A);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 0xA, 2);
    Hu3DModelPosSet(obj->model[1], 0.0f, 200.0f, 150.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, -5.0f, 150.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    omPrcSetDestructor(0, mstory3_StarIdleWaluigi);
    while (1) {
        mstory3_StarActorWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Bob the Star up and down.
void mstory3_StarFloatWaluigi(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory3_ActorsWaluigi[4].obj;
    Vec pos;
    f32 y;

    pos.y = HmfModelData[obj->model[1]].pos.y;
    while (TRUE) {
        pos.x = HmfModelData[obj->model[1]].pos.x;
        pos.z = HmfModelData[obj->model[1]].pos.z;
        y = sindf(angle) * 25.0f + 25.0f;
        angle += 2.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        HuPrcVSleep();
    }
}

// Turn the Star.
void mstory3_StarTurnAWaluigi(omObjData *obj) {
    mstory3_ObjRotTo(obj, &mstory3_StarTurnARotWaluigi, 20);
    mstory3_StarFuncWaluigi = mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_StarTurnBRotWaluigi;

// Turn the Star, then signal the stamps.
void mstory3_StarTurnBWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ObjRotTo(obj, &mstory3_StarTurnBRotWaluigi, 5);
    CAST(8).signal = 2;
    CAST(4).func = (void *)mstory3_IdleStepWaluigi;
}

// Move the Star backward for 60 frames.
void mstory3_StarStepBackWaluigi(omObjData *obj) {
    mstory3_ObjStepBack(obj, 2.0f, 60);
    CAST(4).signal = 1;
    CAST(4).func = (void *)mstory3_IdleStepWaluigi;
}

// Turn the Star.
void mstory3_StarTurnCWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ObjRotTo(obj, &mstory3_StarTurnCRotWaluigi, 10);
    mstory3_StarFuncWaluigi = mstory3_IdleStepWaluigi;
}

// Turn, then keep facing Waluigi.
void mstory3_StarTurnToRivalWaluigi(omObjData *obj) {
    mstory3_ObjRotTo(obj, &mstory3_StarToRivalRotWaluigi, 5);
    mstory3_StarFuncWaluigi = mstory3_StarFaceRivalWaluigi;
}

// Keep the Star turned to Waluigi.
void mstory3_StarFaceRivalWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

// Turn in the next of three ways, counted by the signal.
void mstory3_StarTurnStepsWaluigi(omObjData *obj) {
    s32 *signal = &CAST(4).signal;

    if (*signal == 1) {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(obj, &mstory3_StarStepsRotAWaluigi, 10);
        *signal = 2;
        CAST(4).func = mstory3_IdleStepWaluigi;
    } else if (CAST(4).signal == 2) {
        mstory3_ObjRotTo(obj, &mstory3_StarStepsRotBWaluigi, 10);
        CAST(4).signal = 3;
        CAST(4).func = (void (*)(void))mstory3_StarFaceRivalBWaluigi;
    } else if (CAST(4).signal == 3) {
        mstory3_ObjRotTo(obj, &mstory3_StarStepsRotAWaluigi, 10);
        CAST(4).func = (void (*)(void))mstory3_StarFaceRivalBWaluigi;
    }
}

// Keep the Star turned to Waluigi.
void mstory3_StarFaceRivalBWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

// Rush forward a long way.
void mstory3_StarLeapWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    mstory3_ObjStepForward(obj, 20.0f, 60);
    mstory3_StarFuncWaluigi = mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_StarLookRotAWaluigi;
extern const Vec mstory3_StarLookRotBWaluigi;
// Turn to one side or the other, alternating.
void mstory3_StarLookAroundWaluigi(omObjData *obj) {
    if (mstory3_ActorsWaluigi[4].signal == 0) {
        mstory3_ObjRotTo(obj, &mstory3_StarLookRotAWaluigi, 10);
        mstory3_ActorsWaluigi[4].signal = 1;
        mstory3_ActorsWaluigi[4].func = mstory3_IdleStepWaluigi;
    } else if (mstory3_ActorsWaluigi[4].signal == 1) {
        mstory3_ObjRotTo(obj, &mstory3_StarLookRotBWaluigi, 10);
        mstory3_ActorsWaluigi[4].signal = 2;
        mstory3_ActorsWaluigi[4].func = mstory3_IdleStepWaluigi;
    } else if (mstory3_ActorsWaluigi[4].signal == 2) {
        mstory3_ObjRotTo(obj, &mstory3_StarLookRotAWaluigi, 10);
        mstory3_ActorsWaluigi[4].signal = 0;
        mstory3_ActorsWaluigi[4].func = mstory3_IdleStepWaluigi;
    }
}

// Sway the Star from side to side.
void mstory3_StarSpinWaluigi(omObjData *obj) {
    f32 y;
    f32 s;
    s16 i;

    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 15; i++) {
        s = sindf(i * 6.0f) * 30.0f;
        HmfModelData[obj->model[1]].rot.y = y + s;
        HuPrcVSleep();
    }
    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 30; i++) {
        s = sindf(i * 3.0f) * 60.0f;
        HmfModelData[obj->model[1]].rot.y = y - s;
        HuPrcVSleep();
    }
    y = HmfModelData[obj->model[1]].rot.y;
    for (i = 0; i < 15; i++) {
        s = sindf(i * 6.0f) * 30.0f;
        HmfModelData[obj->model[1]].rot.y = y + s;
        HuPrcVSleep();
    }
    CAST(4).func = mstory3_IdleStepWaluigi;
}

// Destructor of the Koopa process; does nothing.
void mstory3_KoopaIdleWaluigi(void) {
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
} mstory3_KoopaActorWaluigi;

// Create the Koopa and run its steps.
void mstory3_KoopaProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory3_KoopaActorWaluigi.obj = obj;
    mstory3_KoopaActorWaluigi.signal = 0;
    mstory3_KoopaActorWaluigi.func = mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    MotionRead(obj, 3, 0x1D0032);
    MotionRead(obj, 4, 0x1D0034);
    MotionRead(obj, 5, 0x1D0033);
    MotionRead(obj, 6, 0x1D0035);
    MotionRead(obj, 7, 0xA0038);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 0xA, 2);
    Hu3DModelPosSet(obj->model[1], -700.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -700.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 270.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    omPrcSetDestructor(0, mstory3_KoopaIdleWaluigi);
    while (1) {
        mstory3_KoopaFuncWaluigi((s32)obj);
        HuPrcVSleep();
    }
}

const Vec mstory3_TumbleToRivalRotWaluigi = { 0.0f, -193.0f, 0.0f };

const Vec mstory3_TumbleStepsRotAWaluigi = { 0.0f, -31.8f, 0.0f };

const Vec mstory3_TumbleStepsRotBWaluigi = { 0.0f, -2.58f, 0.0f };

const Vec mstory3_TumbleLookRotAWaluigi = { 0.0f, -31.8f, 0.0f };

const Vec mstory3_TumbleLookRotBWaluigi = { 0.0f, -2.58f, 0.0f };

const Vec mstory3_StarTurnARotWaluigi = { 0.0f, 10.0f, 0.0f };

const Vec mstory3_StarTurnBRotWaluigi = { 0.0f, -61.1f, 0.0f };

const Vec mstory3_StarTurnCRotWaluigi = { 0.0f, 62.38f, 0.0f };

const Vec mstory3_StarToRivalRotWaluigi = { 0.0f, 157.87f, 0.0f };

const Vec mstory3_StarStepsRotAWaluigi = { 0.0f, -16.15f, 0.0f };

const Vec mstory3_StarStepsRotBWaluigi = { 0.0f, 17.12f, 0.0f };

const Vec mstory3_StarLookRotAWaluigi = { 0.0f, -16.15f, 0.0f };

const Vec mstory3_StarLookRotBWaluigi = { 0.0f, 17.12f, 0.0f };

const Vec mstory3_KoopaEnterPosWaluigi[10] = { { -350.0f, 0.0f, 480.0f } };

// The Koopa walks in while the player and Star step back.
void mstory3_KoopaEnterWaluigi(omObjData *obj) {
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    CAST(0).func = (void *)mstory3_PlayerStepBackWaluigi;
    CAST(4).func = (void *)mstory3_StarStepBackWaluigi;
    CAST(1).func = (void *)mstory3_StampDriftWaluigi;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjMoveTo(obj, mstory3_KoopaEnterPosWaluigi, 60);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (TRUE) {
        if (CAST(4).signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    CAST(4).signal = 0;
    CAST(1).func = (void *)mstory3_IdleStepWaluigi;
    CAST(5).signal = 1;
    CAST(5).func = (void *)mstory3_IdleStepWaluigi;
}

// Turn the Koopa.
void mstory3_KoopaTurnAWaluigi(omObjData *obj) {
    HuPrcSleep(10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &mstory3_KoopaTurnARotWaluigi, 10);
    mstory3_KoopaFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

// Turn, then keep facing Waluigi.
void mstory3_KoopaTurnToRivalWaluigi(omObjData *obj) {
    mstory3_ObjRotTo(obj, &mstory3_KoopaToRivalRotWaluigi, 5);
    mstory3_KoopaFuncWaluigi = mstory3_KoopaFaceRivalWaluigi;
}

// Keep the Koopa turned to Waluigi.
void mstory3_KoopaFaceRivalWaluigi(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjWaluigi);
}

extern const Vec mstory3_KoopaMoveAPosWaluigi;

// Walk the Koopa to a new point and signal.
void mstory3_KoopaMoveAWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjMoveTo(obj, &mstory3_KoopaMoveAPosWaluigi, 60);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ActorsWaluigi[5].signal = 1;
    mstory3_ActorsWaluigi[5].func = mstory3_IdleStepWaluigi;
}

// Play two motions in turn.
void mstory3_KoopaActAWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    mstory3_KoopaFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

extern const Vec mstory3_KoopaMoveBPosWaluigi;

// Walk the Koopa to a new point while Waluigi plays a motion.
void mstory3_KoopaMoveBWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjMoveTo(obj, &mstory3_KoopaMoveBPosWaluigi, 30);
    Hu3DMotionShiftSet(mstory3_ActorsWaluigi[5].obj->model[1], HmfModelData[mstory3_ActorsWaluigi[5].obj->motion[2]].motionNo, 0, 10, 2);
    mstory3_KoopaFuncWaluigi = (void *)mstory3_IdleStepWaluigi;
}

// Slide the Koopa 300 units to the left with Waluigi held in one pose.
void mstory3_KoopaSlideWaluigi(s32 obj) {
    s16 i;
    f32 t;
    HmfModel *m;

    CAST(9).func = (void *)mstory3_IdleStepWaluigi;
    HmfModelData[CAST(5).obj->model[2]].pos.x = HmfModelData[CAST(5).obj->model[1]].pos.x = -380.0f;
    Hu3DMotionShiftSet(CAST(5).obj->model[1], HmfModelData[CAST(5).obj->motion[5]].motionNo, 0, 10, 2);
    HmfModelData[CAST(2).obj->model[1]].pos.x = HmfModelData[CAST(2).obj->model[2]].pos.x = 100.0f;
    Hu3DMotionCopy(CAST(2).obj->model[1], CAST(2).obj->motion[3]);
    Hu3DMotionSpeedSet(CAST(2).obj->model[1], 0.0f);
    Hu3DMotionTimeSet(CAST(2).obj->model[1], 19.0f);
    HuAudFXPlay(0x29D);
    for (i = 0; i < 30; i++) {
        t = i * 3.0f;
        HmfModelData[CAST(5).obj->model[1]].pos.x = sindf(t) * -300.0f + -80.0f;
        HmfModelData[CAST(5).obj->model[2]].pos.x = sindf(t) * -175.0f + -80.0f;
        m = &HmfModelData[CAST(5).obj->model[2]];
        m->scale.x = m->scale.z = 5.0f;
        HuPrcVSleep();
    }
    CAST(9).func = (void *)mstory3_DustCloudCloseWaluigi;
    CAST(5).func = (void *)mstory3_IdleStepWaluigi;
}

// Destructor of the first Baby Bowser process; does nothing.
void mstory3_BabyBowserIdleWaluigi(void) {
}


// Create the first Baby Bowser and run its steps.
void mstory3_BabyBowserProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory3_BabyBowserActorWaluigi.obj = obj;
    mstory3_BabyBowserActorWaluigi.signal = 0;
    mstory3_BabyBowserActorWaluigi.func = mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F1);
    MotionRead(obj, 2, 0x1D0039);
    MotionRead(obj, 3, 0x1D003A);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 0xA, 2);
    Hu3DModelPosSet(obj->model[1], 500.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], 500.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 270.0f, 0.0f);
    omPrcSetDestructor(0, mstory3_BabyBowserIdleWaluigi);
    while (1) {
        mstory3_BabyBowserActorWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Walk the first Baby Bowser in.
void mstory3_BabyBowserMoveAWaluigi(omObjData *obj) {
    mstory3_ObjMoveTo(obj, &mstory3_BabyBowserMovePosWaluigi, 60);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_BabyBowserFuncWaluigi = mstory3_IdleStepWaluigi;
}

// Play a motion while the Koopa is raised.
void mstory3_BabyBowserActAWaluigi(omObjData *obj) {
    s16 i;
    f32 y;

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[CAST(6).obj->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(10);
    for (i = 0; i < 10; i++) {
        y = sindf(i * 9.0f) * 100.0f;
        HmfModelData[CAST(5).obj->model[1]].pos.y = y;
        HuPrcVSleep();
    }
    CAST(6).signal = 1;
    CAST(6).func = (void *)mstory3_IdleStepWaluigi;
}

void mstory3_BabyBowserCarryOffWaluigi(void);

// Play a motion, then start moving everyone off.
void mstory3_BabyBowserActBWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[mstory3_BabyBowserActorWaluigi.obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory3_BabyBowserFuncWaluigi = mstory3_BabyBowserCarryOffWaluigi;
}

// Move both Baby Bowsers and the Koopa to the right.
void mstory3_BabyBowserCarryOffWaluigi(void) {
    omObjData *first = CAST(6).obj;
    omObjData *second = CAST(7).obj;
    omObjData *koopa = CAST(5).obj;

    HmfModelData[first->model[2]].pos.x = HmfModelData[first->model[1]].pos.x += 10.0f;
    HmfModelData[second->model[2]].pos.x = HmfModelData[second->model[1]].pos.x += 10.0f;
    HmfModelData[koopa->model[1]].pos.x += 10.0f;
    HmfModelData[koopa->model[2]].pos.x += 10.0f;
}

// Destructor of the second Baby Bowser process; does nothing.
void mstory3_BabyBowser2IdleWaluigi(void) {
}

// Create the second Baby Bowser and run its steps.
void mstory3_BabyBowser2ProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(7).obj = obj;
    CAST(7).signal = 0;
    CAST(7).func = (void *)mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    Hu3DModelPosSet(obj->model[1], 500.0f, 0.0f, 700.0f);
    Hu3DModelPosSet(obj->model[2], 500.0f, -5.0f, 700.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 270.0f, 0.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[CAST(6).obj->motion[1]].motionNo, 0, 10, 2);
    omPrcSetDestructor(0, mstory3_BabyBowser2IdleWaluigi);
    while (TRUE) {
        ((void (*)(omObjData *))CAST(7).func)(obj);
        HuPrcVSleep();
    }
}

const Vec mstory3_KoopaTurnARotWaluigi = { 0.0f, 105.7f, 0.0f };

const Vec mstory3_KoopaToRivalRotWaluigi = { 0.0f, 151.5f, 0.0f };

const Vec mstory3_KoopaMoveAPosWaluigi = { -200.0f, 0.0f, 480.0f };

const Vec mstory3_KoopaMoveBPosWaluigi = { -80.0f, 0.0f, 480.0f };

const Vec mstory3_BabyBowserMovePosWaluigi = { 0.0f, 0.0f, 480.0f };

const Vec mstory3_BabyBowser2MovePosWaluigi = { -400.0f, 0.0f, 700.0f };

// Walk to the left, then place the second Baby Bowser at x = -500.
void mstory3_BabyBowser2MoveAWaluigi(omObjData *obj) {
    mstory3_ObjMoveTo(obj, &mstory3_BabyBowser2MovePosWaluigi, 60);
    Hu3DModelPosSet(obj->model[1], -500.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -500.0f, 0.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    CAST(7).signal = 1;
    CAST(7).func = (void *)mstory3_IdleStepWaluigi;
}

// Play a motion.
void mstory3_BabyBowser2ActAWaluigi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[mstory3_BabyBowserActorWaluigi.obj->motion[3]].motionNo, 0, 10, 2);
    mstory3_BabyBowser2FuncWaluigi = mstory3_IdleStepWaluigi;
}

// Destructor of the stamp process; does nothing.
void mstory3_StampKillWaluigi(void) {
}

// Create the Star Stamp of beauty, the Star Stamp of mischief, its cage and the glows, and run
// their steps.
void mstory3_StampProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(8).obj = obj;
    CAST(8).signal = 0;
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0x1D0008, 0x20299);
    obj->model[2] = ModelRead3(0x1D0009, 0x20299);
    obj->model[4] = ModelRead3(0x1D0013, 0x2B9);
    obj->model[6] = ModelRead3(0x83, 0x2B9);
    obj->model[7] = Hu3DModelLink(mstory3_ModelRootWaluigi);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelPosSet(obj->model[1], 0.0f, 200.0f, 100.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 200.0f, 100.0f);
    Hu3DModelPosSet(obj->model[4], 750.0f, 100.0f, -1500.3f);
    Hu3DModelPosSet(obj->model[6], -150.0f, 270.0f, 300.0f);
    Hu3DModelPosSet(obj->model[7], 750.0f, 0.0f, -1500.3f);
    obj->model[3] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(obj->model[3], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[3], 60.0f);
    HuParticleFlagSet(obj->model[3], 1, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[5] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleEmitterParamSet(obj->model[5], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[5], 60.0f);
    HuParticleFlagSet(obj->model[5], 1, 0);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    omPrcSetDestructor(0, mstory3_StampKillWaluigi);
    while (TRUE) {
        ((void (*)(omObjData *))CAST(8).func)(obj);
        HuPrcVSleep();
    }
}

// Fly the stamp of beauty along two paths, spinning on the second.
void mstory3_StampFlyAWaluigi(omObjData *obj) {
    Vec pos;
    PathInfo *path[2];
    s16 i;
    f32 t;
    HmfModel *m;

    path[0] = mstory3_PathCreateB(mstory3_StampPathAWaluigi, 0);
    path[1] = mstory3_PathCreateB(mstory3_StampPathBWaluigi, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    HuParticleFlagSet(obj->model[3], 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        if (i == 20) {
            Hu3DMotionShiftSet(CAST(0).obj->model[1], HmfModelData[CAST(0).obj->motion[12]].motionNo, 0, 10, 2);
        }
        t = i * 0.02f;
        mstory3_PathEvalB((SplinePath *)path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(CAST(8).obj->model[3], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    Hu3DMotionShiftSet(CAST(4).obj->model[1], HmfModelData[CAST(4).obj->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    CAST(8).signal = 1;
    Hu3DMotionShiftSet(CAST(4).obj->model[1], HmfModelData[CAST(4).obj->motion[0]].motionNo, 0, 10, 0);
    HuAudFXPlay(0x218);
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory3_PathEvalB((SplinePath *)path[1], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(CAST(8).obj->model[3], pos.x, pos.y - 40.0f, pos.z);
        HmfModelData[obj->model[1]].rot.y += 24.0f;
        m = &HmfModelData[obj->model[1]];
        if (m->rot.y >= 360.0f) {
            m->rot.y -= 360.0f;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0x21A);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    HuParticleFlagSet(obj->model[3], 1, 0);
    mstory3_PathFreeB((UnkBufferHeader *)path[0]);
    mstory3_PathFreeB((UnkBufferHeader *)path[1]);
    CAST(8).signal = 2;
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
}

// Turn the player, Star and Tumble to the Koopa, and the Koopa to the player.
void mstory3_FaceKoopaWaluigi(void) {
    mstory3_ObjFace((s32)CAST(5).obj, (s32)CAST(0).obj);
    mstory3_ObjFace((s32)CAST(0).obj, (s32)CAST(5).obj);
    mstory3_ObjFace((s32)CAST(4).obj, (s32)CAST(5).obj);
    mstory3_ObjFace((s32)CAST(3).obj, (s32)CAST(5).obj);
}

// Fly the stamp of mischief in along a path.
void mstory3_StampFlyBWaluigi(omObjData *obj) {
    Vec pos;
    PathInfo *path;
    s16 i;
    f32 t;

    path = mstory3_PathCreateB(mstory3_StampPathCWaluigi, 0);
    Hu3DModelPosSet(obj->model[2], -100.0f, 200.0f, 100.0f);
    HuParticleEmitterPosSet(obj->model[5], -100.0f, 200.0f, 100.0f);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DModelAttrChange(obj->model[5], 4, 0);
    HuParticleFlagSet(obj->model[5], 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 30; i++) {
        t = i * (1.0f / 30.0f);
        mstory3_PathEvalB((SplinePath *)path, t * t, &pos);
        pos.x -= 100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(CAST(8).obj->model[5], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory3_PathFreeB((UnkBufferHeader *)path);
    CAST(8).signal = 1;
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
}

// Fly the stamp of mischief into its cage as Waluigi appears, then turn on StampFollow.
void mstory3_StampFlyCWaluigi(omObjData *obj) {
    Vec pos;
    PathInfo *path;
    omObjData *rival;
    s16 i;

    rival = CAST(2).obj;
    path = mstory3_PathCreateB(mstory3_StampPathDWaluigi, 0);
    Hu3DModelAttrChange(obj->model[6], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DModelAttrChange(obj->model[5], 4, 0);
    HuParticleFlagSet(obj->model[5], 1, 1);
    HuAudFXPlay(0x21F);
    for (i = 0; i < 30; i++) {
        mstory3_PathEvalB((SplinePath *)path, i * (1.0f / 30.0f), &pos);
        pos.x -= 100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(CAST(8).obj->model[5], pos.x, pos.y - 40.0f, pos.z);
        if (i == 25) {
            CAST(1).func = (void *)mstory3_RivalAppearWaluigi;
        }
        HuPrcVSleep();
    }
    mstory3_PathFreeB((UnkBufferHeader *)path);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    HuParticleFlagSet(obj->model[3], 1, 0);
    HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[4]].pos.x;
    HmfModelData[obj->model[2]].pos.y = HmfModelData[obj->model[4]].pos.y;
    HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[4]].pos.z;
    HmfModelData[obj->model[2]].rot.y = 0.0f;
    mstory3_StampFollowFWaluigi = 1;
    Hu3DModelAttrChange(rival->model[1], 4, 4);
    Hu3DModelAttrChange(rival->model[2], 4, 4);
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
}

// Move the caged stamp of mischief forward and up.
void mstory3_StampMoveOutWaluigi(omObjData *obj) {
    Vec pos;
    s16 i;

    pos.x = HmfModelData[obj->model[4]].pos.x;
    pos.y = HmfModelData[obj->model[4]].pos.y;
    pos.z = HmfModelData[obj->model[4]].pos.z;
    for (i = 0; i < 50; i++) {
        pos.x -= 3.5;
        pos.y += 1.75;
        pos.z += 19.25;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[4]].pos.z = pos.z;
        HmfModelData[obj->model[2]].pos.y = HmfModelData[obj->model[4]].pos.y = pos.y;
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[4]].pos.x = pos.x;
        HuPrcVSleep();
    }
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
}

// Slide the caged stamp of mischief to the right.
void mstory3_StampSlideWaluigi(omObjData *obj) {
    s16 i;

    for (i = 0; i < 60; i++) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[4]].pos.x += 15.0f;
        HuPrcVSleep();
    }
    CAST(8).func = (void *)mstory3_IdleStepWaluigi;
}

// While the flag is set, spin the stamp of mischief and keep the shadow under its cage.
void mstory3_StampFollowWaluigi(void) {
    while (TRUE) {
        if (mstory3_StampFollowFWaluigi == 1) {
            HmfModelData[CAST(8).obj->model[2]].rot.y += 12.0f;
            HmfModelData[CAST(8).obj->model[7]].pos.x = HmfModelData[CAST(8).obj->model[4]].pos.x;
            HmfModelData[CAST(8).obj->model[7]].pos.y = -85.8f;
            HmfModelData[CAST(8).obj->model[7]].pos.z = HmfModelData[CAST(8).obj->model[4]].pos.z;
        }
        HuPrcVSleep();
    }
}

// Destructor of the dust cloud process; does nothing.
void mstory3_DustCloudIdleWaluigi(void) {
}

// Create a dust cloud (model 0x1D0030) that can grow from nothing, and three puffs (model
// 0x83), and run their steps.
void mstory3_DustCloudProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(20, 20, 20, -1, NULL);
    CAST(9).obj = obj;
    CAST(9).signal = 0;
    CAST(9).func = (void *)mstory3_IdleStepWaluigi;
    obj->model[1] = ModelRead3(0x1D0030, 0x2A8);
    obj->model[2] = ModelRead3(0x83, 0x2B9);
    obj->model[3] = ModelRead3(0x83, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    Hu3DModelColorChangeInit(obj->model[1]);
    Hu3DModelTPLvlSet(obj->model[1], 0xFF);
    Hu3DModelPosSet(obj->model[1], 0.0f, -25.0f, 800.0f);
    Hu3DModelScaleSet(obj->model[1], 0.0f, 0.0f, 1.0f);
    MotionRead(obj, 0, 0x1D0030);
    MotionRead(obj, 1, 0x83);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    omPrcSetDestructor(0, mstory3_DustCloudIdleWaluigi);
    while (TRUE) {
        ((void (*)(omObjData *))CAST(9).func)(obj);
        HuPrcVSleep();
    }
}

// Grow the dust cloud, move and turn the characters, then puff dust.
void mstory3_DustCloudOpenWaluigi(omObjData *obj) {
    s16 i;
    f32 s;

    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    HuAudFXPlay(0x220);
    for (i = 0; i < 10; i++) {
        s = 2.0f * sindf(i * 9.0f);
        Hu3DModelScaleSet(obj->model[1], s, s, 1.0f);
        HuPrcVSleep();
    }
    HmfModelData[CAST(2).obj->model[1]].pos.x = HmfModelData[CAST(2).obj->model[2]].pos.x = 100.0f;
    HmfModelData[CAST(3).obj->model[1]].rot.y = 0.0f;
    HmfModelData[CAST(4).obj->model[1]].rot.y = 0.0f;
    HmfModelData[CAST(0).obj->model[1]].rot.y = 0.0f;
    Hu3DMotionShiftSet(CAST(4).obj->model[1], HmfModelData[CAST(4).obj->motion[4]].motionNo, 0, 10, 2);
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotWaluigi, mstory3_TumbleFaceAnimCWaluigi);
    CAST(9).func = (void *)mstory3_DustCloudPuffsWaluigi;
}

// Hide the dust cloud, set Waluigi back to standing and signal.
void mstory3_DustCloudCloseWaluigi(omObjData *obj) {
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    HuPrcSleep(30);
    Hu3DMotionSpeedSet(CAST(2).obj->model[1], 1.0f);
    Hu3DMotionShiftSet(CAST(2).obj->model[1], HmfModelData[CAST(2).obj->motion[0]].motionNo, 0, 10, 2);
    CAST(9).signal = 1;
    CAST(9).func = (void *)mstory3_IdleStepWaluigi;
}

// Puff dust at random places. The in-use flags are reached through indexes 2 to 4 of
// PlayerChrMario, which are separate variables after it.
void mstory3_DustCloudPuffsWaluigi(omObjData *obj) {
    s16 i;
    f32 angle;

    for (i = 2; i < 5; i++) {
        if (mstory3_PlayerChrMario[i] == 0) {
            if ((u8)(rand8() % 7) == 0) {
                angle = (u8)(rand8() % 200) - 10.0f;
                Hu3DModelPosSet(obj->model[i], cosdf(angle) * 175.0f, sindf(angle) * 175.0f, 500.0f);
                Hu3DMotionCopy(obj->model[i], obj->motion[1]);
                mstory3_PlayerChrMario[i] = 1;
                mstory3_PuffTimersWaluigi[i] = 10;
            }
        } else {
            if (--mstory3_PuffTimersWaluigi[i] <= 0) {
                mstory3_PlayerChrMario[i] = 0;
            }
        }
    }
}

// Waluigi repeats one of two motions until signaled.
void mstory3_RivalFlailWaluigi(omObjData *obj) {
    do {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[(rand8() & 1) + 8]].motionNo, 0, 10, 0);
        mstory3_MotionEndWait(obj->model[1]);
        HuPrcVSleep();
    } while (CAST(2).signal != 1);
    CAST(2).func = (void *)mstory3_RivalFlailEndWaluigi;
}

// Start the Koopa slide and clear the Waluigi step.
void mstory3_RivalFlailEndWaluigi(void) {
    mstory3_ActorsWaluigi[5].func = (void (*)(void))mstory3_KoopaSlideWaluigi;
    mstory3_ActorsWaluigi[2].func = mstory3_IdleStepWaluigi;
    mstory3_ActorsWaluigi[2].signal = 0;
}
