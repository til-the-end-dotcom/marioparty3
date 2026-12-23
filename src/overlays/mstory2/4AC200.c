#include "common.h"
extern Vec mstory2_EndTumbleStartPosEnd;
extern Vec mstory2_EndTumblePosEnd;
extern s16 mstory2_EndTumbleFaceAnimEnd[];
void mstory2_EndIdle(void);
void mstory2_EndTumbleIdle(void);

extern f32 mstory2_EndTumbleHopPhase;
void mstory2_EndIdle(void);

extern f32 mstory2_EndStarBobAngle;
extern f32 mstory2_EndStarBobY;
extern f32 mstory2_EndStarPosY;
extern s32 mstory2_EndStarFloatStopF;

extern s16 mstory2_ModelRootEnd;
void mstory2_EndScriptProc(void);
void mstory2_EndTumbleProc();
void mstory2_EndStarProc(void);

typedef struct MStoryVec4 {
    Vec v[4];
} MStoryVec4;
extern s16 mstory2_PlayerChrPeach;
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_MesSayName(s32);
void mstory2_ScriptMainPeach(void);

extern s16 mstory2_ModelRootPeach;
extern s16 mstory2_PlayerChrPeach;
extern u16 mstory2_RivalChrPeach;
void mstory2_VoiceProcPeach(void);
void mstory2_ScriptProcPeach(void);
void mstory2_PlayerProcPeach(void);
void mstory2_RivalProcPeach(void);
void mstory2_TumbleProcPeach(void);
void mstory2_StarProcPeach(void);
void mstory2_StarFloatPeach(void);
void mstory2_StampProcPeach(void);
void mstory2_MesWinCreate(void);

s16 mstory2_MesChoiceGet(void);
void mstory2_EndAnswerA(void);
void mstory2_EndAnswerB(void);

void mstory2_IdleStepPeach();

extern s16 mstory2_EndTumbleFaceAnimIdB;
extern s16 mstory2_EndTumbleFaceSlot;

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);

struct UnkBufferHeader;
extern Vec mstory2_ScriptMainDKPathPoints[];
extern Vec mstory2_ScriptMainDKPathPoints2[];
extern Vec mstory2_Rot1;
extern Vec mstory2_Rot2;
extern Vec mstory2_Rot3;
extern Vec mstory2_Rot4;
extern Vec mstory2_Rot5;
extern Vec mstory2_Rot6;
extern Vec mstory2_Rot7;
extern s16 mstory2_TumbleFaceAnimDK[];
extern s16 mstory2_TumbleFaceAnimIdDK;
extern s16 mstory2_TumbleFaceSlotDK;
extern s16 mstory2_PlayerChrDK;
extern u16 mstory2_RivalChrDK;
extern u8 mstory2_RivalVoiceChrDK;
void HuParticleFlagSet(s16, s32, s32);
void mstory2_ObjMoveArc(omObjData *, Vec *, s32, s32);
struct UnkBufferHeader *mstory2_PathCreateDK(Vec *, s32);
void mstory2_PathEvalDK(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeDK(struct UnkBufferHeader *);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ObjMoveTo(omObjData *, Vec *, s32);
void mstory2_MotionEndWait(s16);
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_DoorOpen(void);
void mstory2_ExitRequest(void);
void mstory2_PlayerHoldCardDK();
void mstory2_PlayerActADK();
void mstory2_TumbleMoveToDK();
void mstory2_StarFaceRivalDK();
void mstory2_RivalStepUpDK();
void mstory2_TumbleDescendDK();
void mstory2_StarTurnADK();
void mstory2_TumbleFacePlayerDK();
void mstory2_TumbleMoveAwayDK();
void mstory2_StarTurnBDK();
void mstory2_PlayerMoveADK();
void mstory2_RivalMoveADK();
void mstory2_PlayerMoveBDK();
void mstory2_RivalMoveBDK();
void mstory2_RivalActDK();

struct UnkBufferHeader;
typedef struct MStory2Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
} MStory2Cast; // sizeof 0x14
extern Vec mstory2_ScriptMainPeachPathPoints[];
extern Vec mstory2_ScriptMainPeachPathPoints2[];
extern Vec mstory2_Rot8;
extern Vec mstory2_Rot9;
extern Vec mstory2_Rot10;
extern Vec mstory2_Rot11;
extern Vec mstory2_Rot12;
extern Vec mstory2_Rot13;
extern Vec mstory2_Rot14;
extern s16 mstory2_TumbleFaceAnimPeach[];
extern s16 mstory2_TumbleFaceAnimIdPeach;
extern s16 mstory2_TumbleFaceSlotPeach;
extern s16 mstory2_PlayerChrPeach;
extern u16 mstory2_RivalChrPeach;
extern u8 mstory2_RivalVoiceChrPeach;
void HuParticleFlagSet(s16, s32, s32);
void mstory2_ObjMoveArc(omObjData *, Vec *, s32, s32);
struct UnkBufferHeader *mstory2_PathCreatePeach(Vec *, s16);
void mstory2_PathEvalPeach(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreePeach(struct UnkBufferHeader *);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ObjMoveTo(omObjData *, Vec *, s32);
void mstory2_MotionEndWait(s16);
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_DoorOpen(void);
void mstory2_ExitRequest(void);
void mstory2_PlayerHoldCardPeach();
void mstory2_PlayerActAPeach();
void mstory2_TumbleMoveToPeach();
void mstory2_StarFaceRivalPeach();
void mstory2_RivalStepUpPeach();
void mstory2_TumbleDescendPeach();
void mstory2_StarTurnAPeach();
void mstory2_TumbleFacePlayerPeach();
void mstory2_TumbleMoveAwayPeach();
void mstory2_StarTurnBPeach();
void mstory2_PlayerMoveAPeach();
void mstory2_RivalMoveAPeach();
void mstory2_PlayerMoveBPeach();
void mstory2_RivalMoveBPeach();
void mstory2_RivalActPeach();

extern s32 mstory2_StampCardDoneF;
extern s16 mstory2_SceneState;
extern u16 mstory2_CourtyardSpr;
extern s16 mstory2_MesWin;
extern s16 mstory2_DoorModel;
extern s32 mstory2_ActorsWario;
extern omObjData *mstory2_RivalObjWario;
extern s32 mstory2_RivalObjYoshi;
extern s32 mstory2_ActorsYoshi;
extern s32 mstory2_ActorsDK;
extern s32 mstory2_RivalObjDK;
extern MStory2Cast mstory2_ActorsPeach[];
extern s32 mstory2_RivalObjPeach;
void mstory2_ObjFace(omObjData *obj, omObjData *target);
void mstory2_SceneSetup(void);
void mstory2_ObjMoveToEx(omObjData *, Vec *, s32, s32);
extern u16 omSysExitReq;
void mstory2_ExitStart(omObjData *);
void mstory2_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory2_StampCardStamp;
void mstory2_StampCardProc(void);
typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;
extern Vec mstory2_PlayerMoveBWarioDest;
extern void (*mstory2_StarStepFuncWario)(void);
void mstory2_IdleStepWario(void);
extern Vec mstory2_PlayerMoveBYoshiDest;
extern void (*mstory2_StarStepFuncYoshi)(void);
void mstory2_IdleStepYoshi(void);
extern Vec mstory2_PlayerMoveBDKDest;
extern void (*mstory2_StarStepFuncDK)(void);
void mstory2_IdleStepDK(void);
extern const Vec mstory2_PlayerMoveBPeachDest;
extern void (*mstory2_StarStepFuncPeach)(void);
void mstory2_IdleStepPeach(void);
extern void (*mstory2_TumbleStepFuncWario)(void);
extern void (*mstory2_TumbleStepFuncYoshi)(void);
extern void (*mstory2_TumbleStepFuncDK)(void);
extern void (*mstory2_TumbleStepFuncPeach)(void);
void mstory2_ExitUpdate();
s32 mstory2_MotionEndCheck(s16 model);
typedef struct StoryObjState {
    omObjData *obj;
    void (*func)(omObjData *);
    s32 unk_08;
} StoryObjState;
extern StoryObjState mstory2_ScriptActorWario;
void mstory2_ScriptOpenWario(omObjData *);
extern StoryObjState mstory2_ScriptActorYoshi;
void mstory2_ScriptOpenYoshi(omObjData *);
extern StoryObjState mstory2_ScriptActorDK;
void mstory2_ScriptOpenDK(omObjData *);
extern StoryObjState mstory2_ScriptActorPeach;
void mstory2_ScriptOpenPeach(omObjData *);
void espAttrSet(u16, u16);
extern omObjData *mstory2_StarActorWario;
extern s16 mstory2_StarFloatStopFWario;
extern omObjData *mstory2_StarActorYoshi;
extern s16 mstory2_StarFloatStopFYoshi;
extern omObjData *mstory2_StarActorDK;
extern s16 mstory2_StarFloatStopFDK;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorPeach;
extern s16 mstory2_StarFloatStopFPeach;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory2_CameraPos;
extern Vec mstory2_CameraTarget;
extern Vec mstory2_CameraUp;
extern HmfModel *HmfModelData;
typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC
extern MotionLinkWork *HmfAnimTbl;
typedef struct MStory2Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ void (*func)(void);
} MStory2Actor;
extern Vec mstory2_StarTurnBYoshiPos;
extern MStory2Actor mstory2_TumbleActorYoshi;
extern const Vec mstory2_StarTurnBDKPos;
extern MStory2Actor mstory2_TumbleActorDK;
extern const Vec mstory2_StarTurnBPeachPos;
extern MStory2Actor mstory2_TumbleActorPeach;
extern void (*mstory2_RivalStepFuncWario)(void);
extern void (*mstory2_RivalStepFuncYoshi)(void);
void mstory2_IdleStepYoshi(void);
extern void (*mstory2_RivalStepFuncDK)(void);
void mstory2_IdleStepDK(void);
extern void (*mstory2_RivalStepFuncPeach)(void);
void mstory2_IdleStepPeach(void);
typedef struct MStory2ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
} MStory2ObjCtl;
extern MStory2ObjCtl mstory2_EndScriptActorEnd;
void mstory2_EndAsk(omObjData *);
void mstory2_EndScriptKill(void);
extern s16 mstory2_ExitType;
extern s16 mstory2_StoryStep;
void MgStoryNextGoto(void);
void SLSaveCommon(s32);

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
// Build the data for a smooth path through a list of points.
struct UnkBufferHeader *mstory2_PathCreatePeach(Vec *pts, s16 flags) {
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
    return (struct UnkBufferHeader *)info;
}

// Get the position at a point along a path.
void mstory2_PathEvalPeach(struct UnkBufferHeader *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].x;
        out->y = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].y;
        out->z = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].z;
        return;
    }
    tm = ((SplinePath *)sp)->time;
    for (i = 0; i < ((SplinePath *)sp)->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= ((SplinePath *)sp)->n - 1) {
        i--;
    }
    tm = ((SplinePath *)sp)->time;
    if (((SplinePath *)sp)->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[((SplinePath *)sp)->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= ((SplinePath *)sp)->n - 1) {
            k[2] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            k[3] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = ((SplinePath *)sp)->pos;
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            k[2] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            k[3] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = ((SplinePath *)sp)->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].x;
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].y;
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

// Free a path.
void mstory2_PathFreePeach(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the scene with Peach.
void mstory2_ScenePeach(void) {

    mstory2_PlayerChrPeach = GwStory.chr;
    if (mstory2_PlayerChrPeach == 2) {
        mstory2_RivalChrPeach = 1;
    } else {
        mstory2_RivalChrPeach = 2;
    }
    mstory2_MesWinCreate();
    mstory2_ModelRootPeach = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StampProcPeach, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatPeach, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcPeach, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_ModelRootPeach, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepPeach(void) {
}

extern u8 mstory2_PlayerVoiceChrPeach;
extern u8 mstory2_RivalVoiceChrPeach;
// Process: repeat the player's and the rival's voice whenever their motion starts over. The
// rival's is quieter the farther back it is.
void mstory2_VoiceProcPeach(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_ActorsPeach[0].voiceOn == 1 && HmfModelData[mstory2_ActorsPeach[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory2_ActorsPeach[0].voiceSe, mstory2_PlayerVoiceChrPeach);
        }
        if (mstory2_ActorsPeach[1].voiceOn == 1 && HmfModelData[mstory2_ActorsPeach[1].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory2_ActorsPeach[1].voiceSe, mstory2_RivalVoiceChrPeach);
            z = HmfModelData[mstory2_ActorsPeach[1].obj->model[1]].pos.z;
            if (z <= 0.0f) {
                vol = z / 15.0f + 127.0f;
            } else {
                vol = 127;
            }
            HuAudFXVolSet(se, vol);
        }
        HuPrcVSleep();
    }
}

// Process: run the steps of the scene.
void mstory2_ScriptProcPeach(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptActorPeach.obj = obj;
    mstory2_ScriptActorPeach.unk_08 = 0;
    mstory2_ScriptActorPeach.func = mstory2_ScriptOpenPeach;
    while (TRUE) {
        mstory2_ScriptActorPeach.func(obj);
        HuPrcVSleep();
    }
}

const u32 mstory2_TumbleMoveEndDK[] = { 0, 0x43270000, 0 };

const u32 mstory2_TumbleMoveEnd2DK[] = { 0, 0xC3070000, 0 };

const u32 mstory2_TumbleSettlePosDK[] = { 0, 0xC2558F5C, 0 };

const Vec mstory2_StarTurnBDKPos = { 0.0f, -53.390015f, 0.0f };
const Vec mstory2_PlayerStartPosPeach = { -120.0f, 0.0f, 480.0f };

const Vec mstory2_RivalStartPosPeach = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleStartPosPeach = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarStartPosPeach = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_StampStartPosPeach = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_UnusedVecPeach = { 0.0f, 0.0f, 0.0f };

// The Millennium Star's first lines, then hand over to the main part.
void mstory2_ScriptOpenPeach(omObjData *obj) {
    MStoryVec4 pos = {
        { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    };

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_ActorsPeach[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_ActorsPeach[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[3].obj->model[1], HmfModelData[mstory2_ActorsPeach[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_PlayerChrPeach != 2) {
        mstory2_MesSayName(0x5A38);
    } else {
        mstory2_MesSay(0x5B2A);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsPeach[3].obj->model[1], HmfModelData[mstory2_ActorsPeach[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsPeach[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_ActorsPeach[2].obj, &pos.v[3], 10);
    mstory2_ActorsPeach[5].func = mstory2_ScriptMainPeach;
}

// The main part of the scene: the new stamp flies in, the player takes out the card, the rival
// comes through the door and speaks, and everyone moves to their places before the match.
void mstory2_ScriptMainPeach(void) {
    s16 frames = 0;
    Vec pos;
    struct UnkBufferHeader *path[2];
    Vec spots[6] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory2_ActorsPeach[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsPeach[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_ActorsPeach[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreatePeach(mstory2_ScriptMainPeachPathPoints, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[9]].motionNo, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEvalPeach(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsPeach[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsPeach[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreePeach(path[0]);
    mstory2_ActorsPeach[0].func = mstory2_PlayerHoldCardPeach;
    while (TRUE) {
        if (mstory2_ActorsPeach[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_ActorsPeach[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_ActorsPeach[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (frames++ == 30.0f) {
                frames = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_RivalVoiceChrPeach), 0x50);
    HuPrcSleep(30);
    Hu3DModelAttrChange(mstory2_ActorsPeach[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsPeach[1].obj->model[2], 4, 0);
    mstory2_DoorOpen();
    HuPrcSleep(10);
    mstory2_ActorsPeach[0].func = mstory2_PlayerActAPeach;
    mstory2_ActorsPeach[2].func = mstory2_TumbleMoveToPeach;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_ActorsPeach[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsPeach[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (frames++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainPeachPathPoints2[0].x = pos.x;
    mstory2_ScriptMainPeachPathPoints2[0].y = pos.y;
    mstory2_ScriptMainPeachPathPoints2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_ActorsPeach[3].obj, &mstory2_Rot8, 5);
    mstory2_ActorsPeach[3].func = mstory2_StarFaceRivalPeach;
    while (TRUE) {
        if (mstory2_ActorsPeach[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_ActorsPeach[1].voiceOn = 1;
    mstory2_ActorsPeach[1].voiceSe = 40;
    Hu3DMotionSpeedSet(mstory2_ActorsPeach[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[10]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[2]].motionNo, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_ActorsPeach[1].obj, spots, 180, 1);
    mstory2_ActorsPeach[1].voiceOn = 0;
    Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_ActorsPeach[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_ActorsPeach[2].obj->model[1], mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[0]);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_ActorsPeach[2].obj->model[1], mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[0]);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsPeach[1].obj, &mstory2_Rot9, 10);
    if (mstory2_PlayerChrPeach != 2) {
        mstory2_ObjMoveToEx(mstory2_ActorsPeach[2].obj, &spots[3], 15, 0);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsPeach[1].obj, &mstory2_Rot12, 10);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[5]].motionNo, 0, 10, 0);
        HuPrcSleep(10);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[2]].motionNo, 0, 10, 2);
        mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[5]].motionNo, 0, 10, 0);
        mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
        mstory2_ObjMoveTo(mstory2_ActorsPeach[2].obj, &spots[4], 8);
        mstory2_ObjRotTo(mstory2_ActorsPeach[2].obj, &mstory2_Rot10, 10);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsPeach[1].obj, &mstory2_Rot9, 5);
        Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsPeach[3].func = mstory2_IdleStepPeach;
        mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
        mstory2_ObjRotTo(mstory2_ActorsPeach[3].obj, &mstory2_Rot13, 5);
        mstory2_ObjRotTo(mstory2_ActorsPeach[0].obj, &mstory2_Rot14, 5);
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A39);
        mstory2_MesWinHide();
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_ActorsPeach[2].obj, &spots[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsPeach[1].obj, &mstory2_Rot12, 10);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[5]].motionNo, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[2]].motionNo, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[5]].motionNo, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
            mstory2_ObjMoveTo(mstory2_ActorsPeach[2].obj, &spots[4], 8);
            mstory2_ObjRotTo(mstory2_ActorsPeach[2].obj, &mstory2_Rot10, 10);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsPeach[1].obj, &mstory2_Rot9, 5);
            Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsPeach[3].func = mstory2_IdleStepPeach;
            mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
            mstory2_ObjRotTo(mstory2_ActorsPeach[3].obj, &mstory2_Rot13, 5);
            mstory2_ObjRotTo(mstory2_ActorsPeach[0].obj, &mstory2_Rot14, 5);
            mstory2_MesWinShow();
            mstory2_ActorsPeach[1].func = mstory2_RivalActPeach;
            mstory2_MesSay(i + 0x5B2B);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[8]].motionNo, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_ActorsPeach[0].obj->model[1]);
        }
        mstory2_MotionEndWait(mstory2_ActorsPeach[1].obj->model[1]);
    }
    Hu3DMotionShiftSet(mstory2_ActorsPeach[0].obj->model[1], HmfModelData[mstory2_ActorsPeach[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[1].func = mstory2_RivalStepUpPeach;
    mstory2_ActorsPeach[2].func = mstory2_TumbleDescendPeach;
    mstory2_ActorsPeach[3].func = mstory2_StarTurnAPeach;
    path[1] = mstory2_PathCreatePeach(mstory2_ScriptMainPeachPathPoints2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEvalPeach(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsPeach[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsPeach[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreePeach(path[1]);
    Hu3DModelAttrChange(mstory2_ActorsPeach[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_ActorsPeach[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_ActorsPeach[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_ActorsPeach[2].obj->model[1], mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimIdPeach);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[2].func = mstory2_TumbleFacePlayerPeach;
    HuPrcSleep(10);
    mstory2_ObjMoveTo(mstory2_ActorsPeach[2].obj, &spots[5], 60);
    HuPrcSleep(30);
    mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
    mstory2_ObjRotTo(mstory2_ActorsPeach[2].obj, &mstory2_Rot11, 10);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrPeach == 2 ? 0x5A3A : 0x5B2D);
    mstory2_MesWinHide();
    HuPrcSleep(30);
    mstory2_StarFloatStopFPeach = 1;
    spots[2].y = spots[1].y = HmfModelData[mstory2_ActorsPeach[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_ActorsPeach[3].obj, &spots[1], 3);
    HuAudFXPlay(0x217);
    mstory2_ActorsPeach[2].func = mstory2_TumbleMoveAwayPeach;
    mstory2_ActorsPeach[3].func = mstory2_StarTurnBPeach;
    mstory2_ActorsPeach[0].func = mstory2_PlayerMoveAPeach;
    mstory2_ActorsPeach[1].func = mstory2_RivalMoveAPeach;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrPeach + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrPeach + 0x2AC, 1);
    mstory2_StarFloatStopFPeach = 0;
    mstory2_ObjMoveToEx(mstory2_ActorsPeach[3].obj, &spots[2], 5, 0);
    while (TRUE) {
        if (mstory2_ActorsPeach[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[3].obj->model[1], HmfModelData[mstory2_ActorsPeach[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrPeach != 2 ? 0x5A3B : 0x5B2E);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsPeach[3].obj->model[1], HmfModelData[mstory2_ActorsPeach[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[0].func = mstory2_PlayerMoveBPeach;
    mstory2_ActorsPeach[1].func = mstory2_RivalMoveBPeach;
    while (TRUE) {
        if (mstory2_ActorsPeach[0].state == 10 && mstory2_ActorsPeach[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitRequest();
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[3].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[4].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[1].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[5].func = mstory2_IdleStepPeach;
}

typedef struct MsMotTbl {
    s32 v[8][3];
} MsMotTbl;
extern s32 CharModelFileTbl[][6];
extern char *mstory2_PlayerFaceNamesPeach[];
extern s16 mstory2_PlayerFaceAnimPeach[3];
extern void (*mstory2_PlayerStepFuncPeach)(omObjData *);
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
extern s16 mstory2_PlayerFaceSlotPeach;
void mstory2_PlayerIdlePeach(void);
// Create the player character and run its steps.
void mstory2_PlayerProcPeach(void) {
    MsMotTbl motions = { {
        { 0x40, 0x3E, 0x42 },
        { 0x4B, 0x48, 0x4D },
        { 0x54, 0x52, 0x56 },
        { 0x5D, 0x5B, 0x5F },
        { 0x67, 0x65, 0x69 },
        { 0x70, 0x6E, 0x72 },
        { 0x4B, 0x48, 0x4D },
        { 0x54, 0x52, 0x56 },
    } };
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsPeach[0].obj = obj;
    mstory2_ActorsPeach[0].state = 0;
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[0].voiceOn = 0;
    mstory2_ActorsPeach[0].voiceSe = 0x1F;
    obj->model[1] = ModelRead3(CharModelFileTbl[mstory2_PlayerChrPeach][0] | CharModelFileTbl[mstory2_PlayerChrPeach][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootPeach);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_PlayerChrPeach, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_PlayerChrPeach, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_PlayerChrPeach, 2));
    MotionRead(obj, 3, motions.v[mstory2_PlayerChrPeach][0] | 0x1D0000);
    MotionRead(obj, 4, motions.v[mstory2_PlayerChrPeach][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_PlayerChrPeach, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_PlayerChrPeach, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_PlayerChrPeach, 0x33));
    MotionRead(obj, 8, motions.v[mstory2_PlayerChrPeach][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_PlayerChrPeach, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_PlayerChrPeach, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_PlayerChrPeach == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrPeach, 0xA4));
    mstory2_PlayerFaceAnimPeach[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerFaceNamesPeach[mstory2_PlayerChrPeach]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerFaceAnimPeach[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerFaceAnimPeach[0], 0);
    mstory2_PlayerFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimPeach[0], 0, mstory2_PlayerFaceNamesPeach[mstory2_PlayerChrPeach]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrPeach, 0xA9));
    mstory2_PlayerFaceAnimPeach[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimPeach[0], 0, mstory2_PlayerFaceNamesPeach[mstory2_PlayerChrPeach]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrPeach, 0xAA));
    mstory2_PlayerFaceAnimPeach[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotPeach, mstory2_PlayerFaceAnimPeach[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdlePeach);
    while (TRUE) {
        mstory2_ActorsPeach[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdlePeach(void) {
}

const char mstory2_FaceNameDaisyPeach[] = "c301l_0_DEF";

const char mstory2_FaceNameWaluigiPeach[] = "c300l_0_DEF";

const char mstory2_FaceNameDkPeach[] = "c005l_0_DEF";

const char mstory2_FaceNameWarioPeach[] = "c004l_0_DEF";

const char mstory2_FaceNameYoshiPeach[] = "c003l_0_DEF";

const char mstory2_FaceNamePeachPeach[] = "c002l_0_DEF";

const char mstory2_FaceNameLuigiPeach[] = "c001l_0_DEF";

const char mstory2_FaceNameMarioPeach[] = "c000l_0_DEF";

// Take out the stamp card and show it.
void mstory2_PlayerHoldCardPeach(omObjData *obj) {
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[0].state = 1;
}

void mstory2_PlayerFaceRivalPeach(s32);
// Play the next action of the player character.
void mstory2_PlayerActAPeach(omObjData *obj) {
    s16 model = obj->model[1];
    f32 frame;

    Hu3DMotionCopy(model, obj->motion[4]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[3]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    mstory2_ActorsPeach[0].func = mstory2_PlayerFaceRivalPeach;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalPeach(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjPeach);
}

extern s16 mstory2_PlayerFaceAnimIdPeach;
extern s16 mstory2_PlayerFaceSlotPeach;
extern s16 mstory2_RivalFaceAnimIdPeach;
extern s16 mstory2_RivalFaceSlotPeach;
void mstory2_ObjStepForward(omObjData *obj, f32 speed, s32 frames);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_IdleStepPeach(void);

// Step forward, change the player's and the rival's faces, and play a motion on each.
void mstory2_PlayerStepUpPeach(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[0].voiceOn = 1;
    mstory2_ActorsPeach[0].voiceSe = 31;
    mstory2_ObjStepForward(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotPeach, mstory2_PlayerFaceAnimIdPeach);
    mstory2_ModelFaceSet(mstory2_ActorsPeach[1].obj->model[1], mstory2_RivalFaceSlotPeach, mstory2_RivalFaceAnimIdPeach);
    mstory2_ActorsPeach[0].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[4]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
}

const Vec mstory2_PlayerMoveAPeachDest = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveAPeach(omObjData *obj) {
    Vec end = mstory2_PlayerMoveAPeachDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotPeach, mstory2_PlayerFaceAnimPeach[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotPeach, mstory2_PlayerFaceAnimPeach[0]);
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
}

extern s32 mstory2_RivalStatePeach;
void mstory2_TumbleSettlePeach();
// Second move of the player into place.
void mstory2_PlayerMoveBPeach(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBPeachDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsPeach[2].func = mstory2_TumbleSettlePeach;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrPeach + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsPeach[0].state = 10;
    while (TRUE) {
        if (mstory2_RivalStatePeach == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsPeach[0].voiceOn = 1;
    mstory2_ActorsPeach[0].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsPeach[0].voiceOn = 0;
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
}

extern char *mstory2_RivalFaceNamesPeach[];
extern const Vec mstory2_RivalStartPosPeach;
extern Vec mstory2_RivalPosPeach;
extern s16 mstory2_RivalFaceAnimPeach[];
extern s16 mstory2_RivalFaceSlotPeach;
void mstory2_RivalIdlePeach(void);
// Create the rival and run its steps.
void mstory2_RivalProcPeach(void) {
    s16 rivalChrs[2];
    s32 standInMotions[2];
    s32 isStandIn;
    s8 who;
    s32 id;
    omObjData *obj;
    void *data;

    rivalChrs[0] = 2;
    rivalChrs[1] = 1;
    standInMotions[0] = 0x4F;
    standInMotions[1] = 0x44;
    isStandIn = mstory2_PlayerChrPeach == 2;
    who = isStandIn;
    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsPeach[1].obj = obj;
    mstory2_ActorsPeach[1].state = 0;
    mstory2_ActorsPeach[1].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[1].voiceOn = 0;
    mstory2_ActorsPeach[1].voiceSe = 0x1F;
    if (!isStandIn) {
        obj->model[1] = ModelRead3(0x700A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootPeach);
    obj->model[3] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(rivalChrs[who], 0));
    MotionRead(obj, 1, HuCharDataIdGet(rivalChrs[who], 1));
    MotionRead(obj, 2, HuCharDataIdGet(rivalChrs[who], 2));
    MotionRead(obj, 3, HuCharDataIdGet(rivalChrs[who], 0x13));
    MotionRead(obj, 4, HuCharDataIdGet(rivalChrs[who], 0x72));
    MotionRead(obj, 5, standInMotions[who] | 0x1D0000);
    MotionRead(obj, 6, HuCharDataIdGet(rivalChrs[who], 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(rivalChrs[who], 0x33));
    MotionRead(obj, 8, HuCharDataIdGet(rivalChrs[who], 0x2F));
    if (mstory2_PlayerChrPeach == 2) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalPosPeach = mstory2_RivalStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalPosPeach.x, mstory2_RivalPosPeach.y, mstory2_RivalPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalPosPeach.x, mstory2_RivalPosPeach.y - -5.0f, mstory2_RivalPosPeach.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA4));
    mstory2_RivalFaceAnimPeach[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalFaceNamesPeach[who]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalFaceAnimPeach[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalFaceAnimPeach[0], 0);
    mstory2_RivalFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimPeach[0], 0, mstory2_RivalFaceNamesPeach[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA9));
    mstory2_RivalFaceAnimPeach[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_RivalFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimPeach[0], 0, mstory2_RivalFaceNamesPeach[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xAA));
    mstory2_RivalFaceAnimPeach[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotPeach, mstory2_RivalFaceAnimPeach[0]);
    omPrcSetDestructor(0, mstory2_RivalIdlePeach);
    while (TRUE) {
        mstory2_ActorsPeach[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdlePeach(void) {
}

void mstory2_ObjStepForward(omObjData *obj, f32 speed, s32 frames);
void mstory2_PlayerStepUpPeach(omObjData *obj);

// Step forward, then start the player's step forward.
void mstory2_RivalStepUpPeach(omObjData *obj) {
    mstory2_ActorsPeach[1].voiceOn = 1;
    mstory2_ActorsPeach[1].voiceSe = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjStepForward(obj, 4.5f, 15);
    mstory2_ActorsPeach[1].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsPeach[1].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[0].func = mstory2_PlayerStepUpPeach;
}

extern s16 mstory2_RivalFaceAnimPeach[];
extern const Vec mstory2_RivalMoveAPeachDest;
// First move of the rival into place.
void mstory2_RivalMoveAPeach(omObjData *obj) {
    Vec end = mstory2_RivalMoveAPeachDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotPeach, mstory2_RivalFaceAnimPeach[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotPeach, mstory2_RivalFaceAnimPeach[0]);
    mstory2_ActorsPeach[1].func = mstory2_IdleStepPeach;
}

extern s32 mstory2_PlayerStatePeach;
// Second move of the rival into place.
void mstory2_RivalMoveBPeach(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBPeachDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrPeach + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsPeach[1].state = 10;
    while (TRUE) {
        if (mstory2_PlayerStatePeach == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsPeach[1].voiceOn = 1;
    mstory2_ActorsPeach[1].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsPeach[1].voiceOn = 0;
    mstory2_ActorsPeach[0].func = mstory2_IdleStepPeach;
}

// Play the rival's motion 9, then go idle.
void mstory2_RivalActPeach(omObjData *obj) {
    omObjData *rival = mstory2_RivalObjPeach;

    Hu3DMotionShiftSet(rival->model[1], HmfModelData[rival->motion[9]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalStepFuncPeach = mstory2_IdleStepPeach;
}

const Vec mstory2_PlayerMoveBPeachDest = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveAPeachDest = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumblePosPeach;
extern const Vec mstory2_TumbleStartPosPeach;
void mstory2_TumbleIdlePeach(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcPeach(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsPeach[2].obj = obj;
    mstory2_ActorsPeach[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootPeach);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumblePosPeach = mstory2_TumbleStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory2_TumblePosPeach.x, mstory2_TumblePosPeach.y, mstory2_TumblePosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumblePosPeach.x, -5.0f, mstory2_TumblePosPeach.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_TumbleFaceAnimPeach[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_TumbleFaceAnimPeach[0], 1, 0);
    HmfAnimBankSet(mstory2_TumbleFaceAnimPeach[0], 0);
    mstory2_TumbleFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimPeach[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0083);
    mstory2_TumbleFaceAnimPeach[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_TumbleFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimPeach[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0080);
    mstory2_TumbleFaceAnimPeach[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdlePeach);
    mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
    while (TRUE) {
        mstory2_ActorsPeach[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdlePeach(void) {
}

extern const Vec mstory2_TumbleMoveToPeachDest;
void mstory2_TumbleFaceRivalPeach(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToPeach(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveToPeachDest;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[0]);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[1].obj->model[1], HmfModelData[mstory2_ActorsPeach[1].obj->motion[8]].motionNo, 0, 10, 0);
    wait = 35;
    if (mstory2_PlayerChrPeach != 2) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_RivalVoiceChrPeach), 0x60);
    mstory2_ActorsPeach[2].func = mstory2_TumbleFaceRivalPeach;
    mstory2_ActorsPeach[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalPeach(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjPeach);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendPeach(omObjData *obj) {
    while (TRUE) {
        s16 model = obj->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[obj->model[1]].pos.y = 100.0f;
    mstory2_TumbleStepFuncPeach = mstory2_IdleStepPeach;
}

extern const Vec mstory2_TumbleMoveAwayPeachDest;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayPeach(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveAwayPeachDest;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[1]);
    Hu3DMotionShiftSet(mstory2_ActorsPeach[2].obj->model[1], HmfModelData[mstory2_ActorsPeach[2].obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsPeach[2].func = mstory2_IdleStepPeach;
    mstory2_ActorsPeach[2].state = 1;
}

extern const Vec mstory2_TumbleSettlePeachPos;
extern s16 mstory2_TumbleFaceAnimPeach[];
extern s16 mstory2_TumbleFaceSlotPeach;
extern MStory2Cast mstory2_ActorsPeach[];
// Turn Tumble, then keep Tumble facing the player.
void mstory2_TumbleSettlePeach(omObjData *obj) {
    Vec pos = mstory2_TumbleSettlePeachPos;

    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotPeach, mstory2_TumbleFaceAnimPeach[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_ActorsPeach[2].obj, mstory2_ActorsPeach[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerPeach(s32 obj) {
    mstory2_ObjFace(obj, mstory2_ActorsPeach[0].obj);
}

extern Vec mstory2_StarPosPeach;
extern const Vec mstory2_StarStartPosPeach;
extern s16 mstory2_ModelRootPeach;
void mstory2_StarIdlePeach();

// Create the Millennium Star and run the steps.
void mstory2_StarProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StarActorPeach.obj = obj;
    mstory2_StarActorPeach.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootPeach);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarPosPeach = mstory2_StarStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory2_StarPosPeach.x, mstory2_StarPosPeach.y, mstory2_StarPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarPosPeach.x, -5.0f, mstory2_StarPosPeach.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdlePeach);
    mstory2_StarActorPeach.func = mstory2_IdleStepPeach;
    while (1) {
        mstory2_StarActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdlePeach(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatPeach(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarActorPeach.obj;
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
        if (mstory2_StarFloatStopFPeach != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalPeach(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjPeach);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnAPeach(omObjData *obj) {
    Vec pos = mstory2_PlayerMoveBPeachDest;

    mstory2_ObjRotTo(obj, &pos, 10);
    mstory2_StarStepFuncPeach = mstory2_IdleStepPeach;
}

// Run as the Millennium Star's step near the end: turn Tumble and set Tumble's step to idle.
void mstory2_StarTurnBPeach(void) {
    Vec pos = mstory2_StarTurnBPeachPos;

    mstory2_ObjRotTo(mstory2_TumbleActorPeach.obj, &pos, 10);
    mstory2_TumbleActorPeach.func = mstory2_IdleStepPeach;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorPeach;
extern Vec mstory2_StampPosPeach;
extern const Vec mstory2_StampStartPosPeach;
void mstory2_StampKillPeach();

// Process: create the Star Stamp and the sparkles that follow it.
void mstory2_StampProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StampActorPeach.obj = obj;
    mstory2_StampActorPeach.unk8 = 0;
    mstory2_StampActorPeach.func = mstory2_IdleStepPeach;
    obj->model[1] = ModelRead3(0x1D0006, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StampPosPeach = mstory2_StampStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory2_StampPosPeach.x, mstory2_StampPosPeach.y, mstory2_StampPosPeach.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, &mstory2_StampKillPeach);
    while (1) {
        mstory2_StampActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the stamp process; does nothing.
void mstory2_StampKillPeach(void) {
}

const Vec mstory2_TumbleMoveToPeachDest = { 0.0f, 167.0f, 0.0f };

const Vec mstory2_TumbleMoveAwayPeachDest = { 0.0f, -135.0f, 0.0f };

const Vec mstory2_TumbleSettlePeachPos = { 0.0f, -53.39f, 0.0f };

const Vec mstory2_StarTurnBPeachPos = { 0.0f, -53.390015f, 0.0f };
