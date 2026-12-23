#include "common.h"
#include "mstory2.h"

extern u8 mstory2_PlayerVoiceChrWario;
extern s16 mstory2_ModelRootWario;
extern s16 mstory2_PlayerChrWario;
extern u16 mstory2_RivalChrWario;
void mstory2_VoiceProcWario(void);
void mstory2_ScriptProcWario(void);
void mstory2_PlayerProcWario(void);
void mstory2_RivalProcWario(void);
void mstory2_TumbleProcWario(void);
void mstory2_StarProcWario(void);
void mstory2_StarFloatWario(void);
void mstory2_StampProcWario(void);
void mstory2_MesWinCreate(void);
extern s16 mstory2_ModelRootYoshi;
extern s16 mstory2_PlayerChrYoshi;
extern u16 mstory2_RivalChrYoshi;
void mstory2_VoiceProcYoshi(void);
void mstory2_ScriptProcYoshi(void);
void mstory2_PlayerProcYoshi(void);
void mstory2_RivalProcYoshi(void);
void mstory2_TumbleProcYoshi(void);
void mstory2_StarProcYoshi(void);
void mstory2_StarFloatYoshi(void);
void mstory2_StampProcYoshi(void);
extern s16 mstory2_ModelRootDK;
extern s16 mstory2_PlayerChrDK;
extern u16 mstory2_RivalChrDK;
void mstory2_VoiceProcDK(void);
void mstory2_ScriptProcDK(void);
void mstory2_PlayerProcDK(void);
void mstory2_RivalProcDK(void);
void mstory2_TumbleProcDK(void);
void mstory2_StarProcDK(void);
void mstory2_StarFloatDK(void);
void mstory2_StampProcDK(void);
typedef struct MStoryVec4 {
    Vec v[4];
} MStoryVec4;
extern const MStoryVec4 mstory2_ScriptOpenWarioRots;
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_MesSayName(s32);
void mstory2_ScriptMainWario(void);
void mstory2_IdleStepDK();
void mstory2_IdleStepYoshi();
void mstory2_IdleStepWario();
f32 HuCurveInterp(f32 *, f32 *, f32);
typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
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
extern u8 mstory2_RivalVoiceChrDK;
void HuParticleFlagSet(s16, s32, s32);
void mstory2_ObjMoveArc(omObjData *, Vec *, s32, s32);
struct UnkBufferHeader *mstory2_PathCreateDK(Vec *, s16);
void mstory2_PathEvalDK(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeDK(struct UnkBufferHeader *);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ObjMoveTo(omObjData *, Vec *, s32);
void mstory2_MotionEndWait(s16);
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
typedef struct MStory2Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
} MStory2Cast; // sizeof 0x14
extern Vec mstory2_ScriptMainYoshiPathPoints[];
extern Vec mstory2_ScriptMainYoshiPathPoints2[];
extern Vec mstory2_RotYoshi1;
extern Vec mstory2_RotYoshi2;
extern Vec mstory2_RotYoshi3;
extern Vec mstory2_RotYoshi4;
extern Vec mstory2_RotYoshi5;
extern Vec mstory2_RotYoshi6;
extern Vec mstory2_RotYoshi7;
extern s16 mstory2_TumbleFaceAnimYoshi[];
extern s16 mstory2_TumbleFaceAnimIdYoshi;
extern s16 mstory2_TumbleFaceSlotYoshi;
extern u8 mstory2_RivalVoiceChrYoshi;
struct UnkBufferHeader *mstory2_PathCreateYoshi(Vec *, s16);
void mstory2_PathEvalYoshi(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeYoshi(struct UnkBufferHeader *);
void mstory2_PlayerHoldCardYoshi();
void mstory2_PlayerActAYoshi();
void mstory2_TumbleMoveToYoshi();
void mstory2_StarFaceRivalYoshi();
void mstory2_RivalStepUpYoshi();
void mstory2_TumbleDescendYoshi();
void mstory2_StarTurnAYoshi();
void mstory2_TumbleFacePlayerYoshi();
void mstory2_TumbleMoveAwayYoshi();
void mstory2_StarTurnBYoshi();
void mstory2_PlayerMoveAYoshi();
void mstory2_RivalMoveAYoshi();
void mstory2_PlayerMoveBYoshi();
void mstory2_RivalMoveBYoshi();
void mstory2_RivalActYoshi();
extern s32 mstory2_StampCardDoneF;
extern s16 mstory2_SceneState;
extern u16 mstory2_CourtyardSpr;
extern s16 mstory2_MesWin;
extern s16 mstory2_DoorModel;
extern MStory2Cast mstory2_ActorsWario[];
extern omObjData *mstory2_RivalObjWario;
extern s32 mstory2_RivalObjYoshi;
extern MStory2Cast mstory2_ActorsYoshi[];
extern MStory2Cast mstory2_ActorsDK[];
extern s32 mstory2_RivalObjDK;
extern s32 mstory2_ActorsPeach;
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
extern const Vec mstory2_PlayerMoveBWarioDest;
extern void (*mstory2_StarStepFuncWario)(void);
void mstory2_IdleStepWario(void);
extern const Vec mstory2_PlayerMoveBYoshiDest;
extern void (*mstory2_StarStepFuncYoshi)(void);
void mstory2_IdleStepYoshi(void);
extern Vec mstory2_PlayerMoveBDKDest;
extern void (*mstory2_StarStepFuncDK)(void);
void mstory2_IdleStepDK(void);
extern Vec mstory2_PlayerMoveBPeachDest;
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
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorWario;
extern s16 mstory2_StarFloatStopFWario;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorYoshi;
extern s16 mstory2_StarFloatStopFYoshi;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorDK;
extern s16 mstory2_StarFloatStopFDK;
extern omObjData *mstory2_StarActorPeach;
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
extern const Vec mstory2_StarTurnBYoshiPos;
extern MStory2Actor mstory2_TumbleActorYoshi;
extern Vec mstory2_StarTurnBDKPos;
extern MStory2Actor mstory2_TumbleActorDK;
extern Vec mstory2_StarTurnBPeachPos;
extern MStory2Actor mstory2_TumbleActorPeach;
extern void (*mstory2_RivalStepFuncWario)(void);
extern void (*mstory2_RivalStepFuncYoshi)(void);
extern void (*mstory2_RivalStepFuncDK)(void);
extern void (*mstory2_RivalStepFuncPeach)(void);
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
void mstory2_OvlEntry(void);
void mstory2_LightSet(void);
void mstory2_CameraApply(void);
void mstory2_CameraInit(void);
void mstory2_ObjectsInit(void);
extern s16 mstory2_PlayerOrder[];
void mstory2_PlayerOrderMake(void);
extern s32 mstory2_OpponentFlags[];
extern void (*mstory2_SceneFuncs[])(void);
extern s16 mstory2_SeenF;
extern s16 mstory2_ControllerNo;
void mstory2_MainUpdate(omObjData *obj);
void mstory2_ExitWatch();
void mstory2_ExitRequestNextRound(void);
void mstory2_ExitUpdate(void);
void mstory2_ExitStart(omObjData *obj);
void mstory2_ExitWatch(omObjData *obj);
typedef struct {
    s16 v[4];
} MesWinBytes4;
typedef struct {
    MesWinBytes4 a;
    MesWinBytes4 b;
} MesWinBytes8;
extern MesWinBytes4 mstory2_PadMaskNone;
extern MesWinBytes4 mstory2_PadMaskEach;
void mstory2_MesSay(s32 mesNo);
void mstory2_MesSayName(s32 mess);
s16 mstory2_MesChoiceGet(void);
void mstory2_CourtyardShow(void);
void mstory2_CourtyardHide(void);
void mstory2_DoorHoldOpen(void);
void mstory2_DoorSpin(void);
void mstory2_SceneryCreate(void);
void mstory2_StampCardStart(s32 place);
extern s32 mstory2_StampPictureFiles[];
extern s16 mstory2_StampPicturePos[][2];
extern s16 mstory2_StampPictureSprs[];
extern s16 mstory2_StampCardSparkleSprs[];
extern s16 mstory2_StampCardFadeSpr;
void mstory2_EmptyProc(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
s32 mstory2_StampCardDoneGet(void);
void mstory2_ModelFaceSet(s16 model, s16 faceSlot, s16 motion);
void mstory2_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory2_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory2_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory2_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn);
void mstory2_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory2_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory2_MotionEndWait(s16 model);
void mstory2_ObjStepForward(omObjData *obj, f32 speed, s32 frames);
void mstory2_ObjStepBack(omObjData *obj, f32 speed, s16 frames);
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
struct SplinePath *mstory2_PathCreateWario(Vec *pts, s16 flags) {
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
    return (struct SplinePath *)info;
}

// Get the position at a point along a path.
void mstory2_PathEvalWario(SplinePath *sp, f32 t, Vec *out) {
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

// Free a path.
void mstory2_PathFreeWario(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the scene with Wario.
void mstory2_SceneWario(void) {

    mstory2_PlayerChrWario = GwStory.chr;
    if (mstory2_PlayerChrWario == 4) {
        mstory2_RivalChrWario = 1;
    } else {
        mstory2_RivalChrWario = 4;
    }
    mstory2_MesWinCreate();
    mstory2_ModelRootWario = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StampProcWario, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcWario, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_ModelRootWario, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepWario(void) {
}

extern u8 mstory2_RivalVoiceChrWario;
// Process: repeat the player's and the rival's voice whenever their motion starts over. The
// rival's is quieter the farther back it is.
void mstory2_VoiceProcWario(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_ActorsWario[0].voiceOn == 1 && HmfModelData[mstory2_ActorsWario[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory2_ActorsWario[0].voiceSe, mstory2_PlayerVoiceChrWario);
        }
        if (mstory2_ActorsWario[1].voiceOn == 1 && HmfModelData[mstory2_ActorsWario[1].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory2_ActorsWario[1].voiceSe, mstory2_RivalVoiceChrWario);
            z = HmfModelData[mstory2_ActorsWario[1].obj->model[1]].pos.z;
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
void mstory2_ScriptProcWario(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptActorWario.obj = obj;
    mstory2_ScriptActorWario.unk_08 = 0;
    mstory2_ScriptActorWario.func = mstory2_ScriptOpenWario;
    while (TRUE) {
        mstory2_ScriptActorWario.func(obj);
        HuPrcVSleep();
    }
}

// The Millennium Star's first lines, then hand over to the main part.
void mstory2_ScriptOpenWario(omObjData *obj) {
    MStoryVec4 pos = mstory2_ScriptOpenWarioRots;

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_ActorsWario[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_ActorsWario[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_ActorsWario[3].obj->model[1], HmfModelData[mstory2_ActorsWario[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_PlayerChrWario != 4) {
        mstory2_MesSayName(0x5A0F);
    } else {
        mstory2_MesSay(0x5B00);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsWario[3].obj->model[1], HmfModelData[mstory2_ActorsWario[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsWario[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_ActorsWario[2].obj, &pos.v[3], 10);
    mstory2_ActorsWario[5].func = mstory2_ScriptMainWario;
}

const f32 mstory2_PlayerStartPosWario[] = { -120.0f, 0.0f, 480.0f };

const Vec mstory2_RivalStartPosWario = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleStartPosWario = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarStartPosWario = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_StampStartPosWario = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_UnusedVecWario = { 0.0f, 0.0f, 0.0f };

const MStoryVec4 mstory2_ScriptOpenWarioRots = {
    { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
};

extern Vec mstory2_ScriptMainWarioPathPoints[];
extern Vec mstory2_ScriptMainWarioPathPoints2[];
extern Vec mstory2_RotWario1;
extern Vec mstory2_RotWario2;
extern Vec mstory2_RotWario3;
extern Vec mstory2_RotWario4;
extern Vec mstory2_RotWario5;
extern Vec mstory2_RotWario6;
extern s16 mstory2_TumbleFaceAnimWario[];
extern s16 mstory2_TumbleFaceAnimIdWario;
extern s16 mstory2_TumbleFaceSlotWario;
struct SplinePath *mstory2_PathCreateWario(Vec *, s16);
void mstory2_PlayerHoldCardWario();
void mstory2_PlayerActAWario();
void mstory2_TumbleMoveToWario();
void mstory2_StarFaceRivalWario(s32);
void mstory2_RivalReactWario();
void mstory2_RivalActWario(omObjData *);
void mstory2_RivalStepUpWario();
void mstory2_TumbleDescendWario(omObjData *);
void mstory2_StarTurnAWario(omObjData *);
void mstory2_TumbleFacePlayerWario(s32);
void mstory2_TumbleMoveAwayWario();
void mstory2_PlayerMoveAWario();
void mstory2_RivalMoveAWario();
void mstory2_PlayerMoveBWario();
void mstory2_RivalMoveBWario();
void mstory2_PathEvalWario(struct SplinePath *sp, f32 t, Vec *out);

// Same layout as Vec. A distinct type keeps gcc from sharing this initializer
// with the identical one in func_8010D5C0 (the target has two copies).
typedef struct MStory2Pos {
    f32 x, y, z;
} MStory2Pos;

// The main part of the scene: the new stamp flies in, the player takes out the card, the rival
// comes through the door and speaks, and everyone moves to their places before the match.
void mstory2_ScriptMainWario(void) {
    s16 frames = 0;
    Vec pos;
    SplinePath *path[2];
    MStory2Pos spots[6] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory2_ActorsWario[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsWario[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_ActorsWario[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreateWario(mstory2_ScriptMainWarioPathPoints, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[9]].motionNo, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEvalWario(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsWario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsWario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeWario((UnkBufferHeader *)path[0]);
    mstory2_ActorsWario[0].func = mstory2_PlayerHoldCardWario;
    while (TRUE) {
        if (mstory2_ActorsWario[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_ActorsWario[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_ActorsWario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (frames++ == 30.0f) {
                frames = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_RivalVoiceChrWario), 0x50);
    if (mstory2_PlayerChrWario != 4) {
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A11);
        mstory2_MesWinHide();
    } else {
        HuPrcSleep(30);
    }
    Hu3DModelAttrChange(mstory2_ActorsWario[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsWario[1].obj->model[2], 4, 0);
    mstory2_DoorOpen();
    HuPrcSleep(10);
    mstory2_ActorsWario[0].func = mstory2_PlayerActAWario;
    mstory2_ActorsWario[2].func = mstory2_TumbleMoveToWario;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_ActorsWario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsWario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (frames++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainWarioPathPoints2[0].x = pos.x;
    mstory2_ScriptMainWarioPathPoints2[0].y = pos.y;
    mstory2_ScriptMainWarioPathPoints2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_ActorsWario[3].obj, &mstory2_RotWario1, 5);
    mstory2_ActorsWario[3].func = mstory2_StarFaceRivalWario;
    while (TRUE) {
        if (mstory2_ActorsWario[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_ActorsWario[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_ActorsWario[1].voiceOn = 1;
    mstory2_ActorsWario[1].voiceSe = 40;
    Hu3DMotionSpeedSet(mstory2_ActorsWario[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[10]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[2]].motionNo, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_ActorsWario[1].obj, (Vec *)spots, 180, 1);
    mstory2_ActorsWario[1].voiceOn = 0;
    Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_ActorsWario[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_ActorsWario[2].obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
    Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_ActorsWario[2].obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
    Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsWario[1].obj, &mstory2_RotWario2, 5);
    if (mstory2_PlayerChrWario != 4) {
        mstory2_ActorsWario[1].func = mstory2_RivalReactWario;
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A12);
        mstory2_MesWinHide();
        mstory2_ModelFaceSet(mstory2_ActorsWario[2].obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
        mstory2_ActorsWario[1].func = mstory2_IdleStepWario;
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_ActorsWario[2].obj, (Vec *)&spots[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsWario[1].obj, &mstory2_RotWario4, 10);
            Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[5]].motionNo, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_ActorsWario[2].obj->model[1], HmfModelData[mstory2_ActorsWario[2].obj->motion[2]].motionNo, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_ActorsWario[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[5]].motionNo, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_ActorsWario[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsWario[2].obj->model[1], HmfModelData[mstory2_ActorsWario[2].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsWario[2].func = mstory2_IdleStepWario;
            mstory2_ObjMoveTo(mstory2_ActorsWario[2].obj, (Vec *)&spots[4], 8);
            mstory2_ObjRotTo(mstory2_ActorsWario[2].obj, &mstory2_RotWario3, 10);
            Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsWario[1].obj, &mstory2_RotWario2, 5);
            Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsWario[3].func = mstory2_IdleStepWario;
            mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
            mstory2_ObjRotTo(mstory2_ActorsWario[3].obj, &mstory2_RotWario5, 5);
            mstory2_ObjRotTo(mstory2_ActorsWario[0].obj, &mstory2_RotWario6, 5);
            mstory2_MesWinShow();
            mstory2_ActorsWario[1].func = mstory2_RivalActWario;
            mstory2_MesSay(i + 0x5B01);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[8]].motionNo, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_ActorsWario[0].obj->model[1]);
        }
    }
    mstory2_MotionEndWait(mstory2_ActorsWario[1].obj->model[1]);
    Hu3DMotionShiftSet(mstory2_ActorsWario[0].obj->model[1], HmfModelData[mstory2_ActorsWario[0].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsWario[1].func = mstory2_RivalStepUpWario;
    mstory2_ActorsWario[2].func = mstory2_TumbleDescendWario;
    mstory2_ActorsWario[3].func = mstory2_StarTurnAWario;
    path[1] = mstory2_PathCreateWario(mstory2_ScriptMainWarioPathPoints2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEvalWario(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsWario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsWario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeWario((UnkBufferHeader *)path[1]);
    Hu3DModelAttrChange(mstory2_ActorsWario[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_ActorsWario[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_ActorsWario[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_ActorsWario[2].obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimIdWario);
    Hu3DMotionShiftSet(mstory2_ActorsWario[2].obj->model[1], HmfModelData[mstory2_ActorsWario[2].obj->motion[1]].motionNo, 0, 10, 2);
    if (mstory2_PlayerChrWario == 4) {
        mstory2_ActorsWario[2].func = mstory2_TumbleFacePlayerWario;
        HuPrcSleep(10);
        mstory2_ObjMoveTo(mstory2_ActorsWario[2].obj, (Vec *)&spots[5], 60);
        HuPrcSleep(30);
    } else {
        HuPrcSleep(60);
    }
    mstory2_StarFloatStopFWario = 1;
    spots[2].y = spots[1].y = HmfModelData[mstory2_ActorsWario[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_ActorsWario[3].obj, (Vec *)&spots[1], 3);
    HuAudFXPlay(0x217);
    mstory2_ActorsWario[2].func = mstory2_TumbleMoveAwayWario;
    mstory2_ActorsWario[0].func = mstory2_PlayerMoveAWario;
    mstory2_ActorsWario[1].func = mstory2_RivalMoveAWario;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrWario + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrWario + 0x2AC, 1);
    mstory2_StarFloatStopFWario = 0;
    mstory2_ObjMoveToEx(mstory2_ActorsWario[3].obj, (Vec *)&spots[2], 5, 0);
    while (TRUE) {
        if (mstory2_ActorsWario[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_ActorsWario[3].obj->model[1], HmfModelData[mstory2_ActorsWario[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrWario != 4 ? 0x5A13 : 0x5B03);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsWario[3].obj->model[1], HmfModelData[mstory2_ActorsWario[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsWario[0].func = mstory2_PlayerMoveBWario;
    mstory2_ActorsWario[1].func = mstory2_RivalMoveBWario;
    while (TRUE) {
        if (mstory2_ActorsWario[0].state == 10 && mstory2_ActorsWario[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitRequest();
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[3].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[2].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[4].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[1].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[5].func = mstory2_IdleStepWario;
}

typedef struct MsMotTbl {
    s32 v[8][3];
} MsMotTbl;
extern s32 CharModelFileTbl[][6];
extern char *mstory2_PlayerFaceNamesWario[];
extern s16 mstory2_PlayerFaceAnimWario[3];
extern void (*mstory2_PlayerStepFuncWario)(omObjData *);
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
extern s16 mstory2_PlayerFaceSlotWario;
void mstory2_PlayerIdleWario(void);
// Create the player character and run its steps.
void mstory2_PlayerProcWario(void) {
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

    obj = omAddObj(0x14, 20, 20, -1, NULL);
    mstory2_ActorsWario[0].obj = obj;
    mstory2_ActorsWario[0].state = 0;
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[0].voiceOn = 0;
    mstory2_ActorsWario[0].voiceSe = 0x1F;
    obj->model[1] = ModelRead3(CharModelFileTbl[mstory2_PlayerChrWario][0] | CharModelFileTbl[mstory2_PlayerChrWario][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootWario);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_PlayerChrWario, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_PlayerChrWario, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_PlayerChrWario, 2));
    MotionRead(obj, 3, motions.v[mstory2_PlayerChrWario][0] | 0x1D0000);
    MotionRead(obj, 4, motions.v[mstory2_PlayerChrWario][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_PlayerChrWario, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_PlayerChrWario, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_PlayerChrWario, 0x33));
    MotionRead(obj, 8, motions.v[mstory2_PlayerChrWario][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_PlayerChrWario, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_PlayerChrWario, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_PlayerChrWario == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrWario, 0xA4));
    mstory2_PlayerFaceAnimWario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerFaceNamesWario[mstory2_PlayerChrWario]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerFaceAnimWario[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerFaceAnimWario[0], 0);
    mstory2_PlayerFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimWario[0], 0, mstory2_PlayerFaceNamesWario[mstory2_PlayerChrWario]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrWario, 0xA9));
    mstory2_PlayerFaceAnimWario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimWario[0], 0, mstory2_PlayerFaceNamesWario[mstory2_PlayerChrWario]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrWario, 0xAA));
    mstory2_PlayerFaceAnimWario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotWario, mstory2_PlayerFaceAnimWario[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdleWario);
    while (TRUE) {
        mstory2_ActorsWario[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdleWario(void) {
}

const char mstory2_FaceNameDaisyWario[] = "c301l_0_DEF";

const char mstory2_FaceNameWaluigiWario[] = "c300l_0_DEF";

const char mstory2_FaceNameDkWario[] = "c005l_0_DEF";

const char mstory2_FaceNameWarioWario[] = "c004l_0_DEF";

const char mstory2_FaceNameYoshiWario[] = "c003l_0_DEF";

const char mstory2_FaceNamePeachWario[] = "c002l_0_DEF";

const char mstory2_FaceNameLuigiWario[] = "c001l_0_DEF";

const char mstory2_FaceNameMarioWario[] = "c000l_0_DEF";

// Take out the stamp card and show it.
void mstory2_PlayerHoldCardWario(omObjData *obj) {
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[0].state = 1;
}

void mstory2_PlayerFaceRivalWario(s32);
// Play the next action of the player character.
void mstory2_PlayerActAWario(omObjData *obj) {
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
    mstory2_ActorsWario[0].func = mstory2_PlayerFaceRivalWario;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalWario(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjWario);
}

extern s16 mstory2_PlayerFaceAnimIdWario;
extern s16 mstory2_RivalFaceAnimIdWario;
extern s16 mstory2_RivalFaceSlotWario;

// Step forward, change the player's and the rival's faces, and play a motion on each.
void mstory2_PlayerStepUpWario(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsWario[0].voiceOn = 1;
    mstory2_ActorsWario[0].voiceSe = 31;
    mstory2_ObjStepForward(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotWario, mstory2_PlayerFaceAnimIdWario);
    mstory2_ModelFaceSet(mstory2_ActorsWario[1].obj->model[1], mstory2_RivalFaceSlotWario, mstory2_RivalFaceAnimIdWario);
    mstory2_ActorsWario[0].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[4]].motionNo, 0, 10, 2);
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
}

const Vec mstory2_PlayerMoveAWarioDest = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveAWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveAWarioDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotWario, mstory2_PlayerFaceAnimWario[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotWario, mstory2_PlayerFaceAnimWario[0]);
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
}

extern s32 mstory2_RivalStateWario;
void mstory2_TumbleSettleWario();
// Second move of the player into place.
void mstory2_PlayerMoveBWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBWarioDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsWario[2].func = mstory2_TumbleSettleWario;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrWario + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsWario[0].state = 10;
    while (TRUE) {
        if (mstory2_RivalStateWario == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsWario[0].voiceOn = 1;
    mstory2_ActorsWario[0].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsWario[0].voiceOn = 0;
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
}

extern char *mstory2_RivalFaceNamesWario[];
extern const Vec mstory2_RivalStartPosWario;
extern Vec mstory2_RivalPosWario;
extern s16 mstory2_RivalFaceAnimWario[];
void mstory2_RivalIdleWario(void);
// Create the rival and run its steps.
void mstory2_RivalProcWario(void) {
    s16 rivalChrs[2];
    s32 standInMotions[2];
    s32 isStandIn;
    s8 who;
    s32 id;
    omObjData *obj;
    void *data;

    rivalChrs[0] = 4;
    rivalChrs[1] = 1;
    standInMotions[0] = 0x61;
    standInMotions[1] = 0x44;
    isStandIn = mstory2_PlayerChrWario == 4;
    who = isStandIn;
    obj = omAddObj(20, 20, 20, -1, NULL);
    mstory2_ActorsWario[1].obj = obj;
    mstory2_ActorsWario[1].state = 0;
    mstory2_ActorsWario[1].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[1].voiceOn = 0;
    mstory2_ActorsWario[1].voiceSe = 0x1F;
    if (!isStandIn) {
        obj->model[1] = ModelRead3(0x500A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootWario);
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
    if (mstory2_PlayerChrWario == 4) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalPosWario = mstory2_RivalStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalPosWario.x, mstory2_RivalPosWario.y, mstory2_RivalPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalPosWario.x, mstory2_RivalPosWario.y - -5.0f, mstory2_RivalPosWario.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA4));
    mstory2_RivalFaceAnimWario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalFaceNamesWario[who]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalFaceAnimWario[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalFaceAnimWario[0], 0);
    mstory2_RivalFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimWario[0], 0, mstory2_RivalFaceNamesWario[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA9));
    mstory2_RivalFaceAnimWario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_RivalFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimWario[0], 0, mstory2_RivalFaceNamesWario[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xAA));
    mstory2_RivalFaceAnimWario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotWario, mstory2_RivalFaceAnimWario[0]);
    omPrcSetDestructor(0, mstory2_RivalIdleWario);
    while (TRUE) {
        mstory2_ActorsWario[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdleWario(void) {
}

void mstory2_PlayerStepUpWario(omObjData *obj);

// Step forward, then start the player's step forward.
void mstory2_RivalStepUpWario(omObjData *obj) {
    mstory2_ActorsWario[1].voiceOn = 1;
    mstory2_ActorsWario[1].voiceSe = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjStepForward(obj, 4.5f, 15);
    mstory2_ActorsWario[1].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsWario[1].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[0].func = mstory2_PlayerStepUpWario;
}

extern const Vec mstory2_RivalMoveAWarioDest;
// First move of the rival into place.
void mstory2_RivalMoveAWario(omObjData *obj) {
    Vec end = mstory2_RivalMoveAWarioDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotWario, mstory2_RivalFaceAnimWario[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotWario, mstory2_RivalFaceAnimWario[0]);
    mstory2_ActorsWario[1].func = mstory2_IdleStepWario;
}

extern s32 mstory2_PlayerStateWario;
// Second move of the rival into place.
void mstory2_RivalMoveBWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBWarioDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrWario + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsWario[1].state = 10;
    while (TRUE) {
        if (mstory2_PlayerStateWario == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsWario[1].voiceOn = 1;
    mstory2_ActorsWario[1].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsWario[1].voiceOn = 0;
    mstory2_ActorsWario[0].func = mstory2_IdleStepWario;
}

// Play the reaction of the rival.
void mstory2_RivalReactWario(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
}

// Play the rival's motion 9, then go idle.
void mstory2_RivalActWario(omObjData *obj) {
    omObjData *rival = mstory2_RivalObjWario;

    Hu3DMotionShiftSet(rival->model[1], HmfModelData[rival->motion[9]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalStepFuncWario = mstory2_IdleStepWario;
}

const Vec mstory2_PlayerMoveBWarioDest = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveAWarioDest = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumblePosWario;
extern const Vec mstory2_TumbleStartPosWario;
void mstory2_TumbleIdleWario(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcWario(void) {
    static const char name[] = "c204n_0_DEF";
    omObjData *obj;
    void *data;

    obj = omAddObj(20, 20, 20, -1, NULL);
    mstory2_ActorsWario[2].obj = obj;
    mstory2_ActorsWario[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootWario);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumblePosWario = mstory2_TumbleStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory2_TumblePosWario.x, mstory2_TumblePosWario.y, mstory2_TumblePosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumblePosWario.x, -5.0f, mstory2_TumblePosWario.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_TumbleFaceAnimWario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, name);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_TumbleFaceAnimWario[0], 1, 0);
    HmfAnimBankSet(mstory2_TumbleFaceAnimWario[0], 0);
    mstory2_TumbleFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimWario[0], 0, name);
    data = DataRead(0xA0083);
    mstory2_TumbleFaceAnimWario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_TumbleFaceSlotWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimWario[0], 0, name);
    data = DataRead(0xA0080);
    mstory2_TumbleFaceAnimWario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdleWario);
    mstory2_ActorsWario[2].func = mstory2_IdleStepWario;
    while (TRUE) {
        mstory2_ActorsWario[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdleWario(void) {
}

extern const Vec mstory2_TumbleMoveToWarioDest;
void mstory2_TumbleFaceRivalWario(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToWario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveToWarioDest;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
    Hu3DMotionShiftSet(mstory2_ActorsWario[1].obj->model[1], HmfModelData[mstory2_ActorsWario[1].obj->motion[8]].motionNo, 0, 10, 0);
    wait = 35;
    if (mstory2_PlayerChrWario != 4) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_RivalVoiceChrWario), 0x60);
    mstory2_ActorsWario[2].func = mstory2_TumbleFaceRivalWario;
    mstory2_ActorsWario[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalWario(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjWario);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendWario(omObjData *obj) {
    while (TRUE) {
        s16 model = obj->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[obj->model[1]].pos.y = 100.0f;
    mstory2_TumbleStepFuncWario = mstory2_IdleStepWario;
}

extern const Vec mstory2_TumbleMoveAwayWarioDest;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayWario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveAwayWarioDest;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[1]);
    Hu3DMotionShiftSet(mstory2_ActorsWario[2].obj->model[1], HmfModelData[mstory2_ActorsWario[2].obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsWario[2].func = mstory2_IdleStepWario;
    mstory2_ActorsWario[2].state = 1;
}

extern const Vec mstory2_TumbleSettleWarioPos;
// Turn Tumble, then keep Tumble facing the player.
void mstory2_TumbleSettleWario(omObjData *obj) {
    Vec pos = mstory2_TumbleSettleWarioPos;

    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotWario, mstory2_TumbleFaceAnimWario[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_ActorsWario[2].obj, mstory2_ActorsWario[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerWario(s32 obj) {
    mstory2_ObjFace(obj, mstory2_ActorsWario[0].obj);
}

extern Vec mstory2_StarPosWario;
extern const Vec mstory2_StarStartPosWario;
void mstory2_StarIdleWario();

// Create the Millennium Star and run the steps.
void mstory2_StarProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory2_StarActorWario.obj = obj;
    mstory2_StarActorWario.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootWario);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarPosWario = mstory2_StarStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory2_StarPosWario.x, mstory2_StarPosWario.y, mstory2_StarPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarPosWario.x, -5.0f, mstory2_StarPosWario.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdleWario);
    mstory2_StarActorWario.func = mstory2_IdleStepWario;
    while (1) {
        mstory2_StarActorWario.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdleWario(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatWario(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarActorWario.obj;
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
        if (mstory2_StarFloatStopFWario != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalWario(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjWario);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnAWario(omObjData *obj) {
    Vec pos = mstory2_PlayerMoveBWarioDest;

    mstory2_ObjRotTo(obj, &pos, 10);
    mstory2_StarStepFuncWario = mstory2_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorWario;
extern Vec mstory2_StampPosWario;
extern const Vec mstory2_StampStartPosWario;
void mstory2_StampKillWario();

// Process: create the Star Stamp and the sparkles that follow it.
void mstory2_StampProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory2_StampActorWario.obj = obj;
    mstory2_StampActorWario.unk8 = 0;
    mstory2_StampActorWario.func = mstory2_IdleStepWario;
    obj->model[1] = ModelRead3(0x1D0003, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StampPosWario = mstory2_StampStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory2_StampPosWario.x, mstory2_StampPosWario.y, mstory2_StampPosWario.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, mstory2_StampKillWario);
    while (1) {
        mstory2_StampActorWario.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the stamp process; does nothing.
void mstory2_StampKillWario(void) {
}

// Build the data for a smooth path through a list of points.
struct UnkBufferHeader *mstory2_PathCreateYoshi(Vec *pts, s16 flags) {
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
void mstory2_PathEvalYoshi(struct UnkBufferHeader *sp, f32 t, Vec *out) {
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
void mstory2_PathFreeYoshi(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the scene with Yoshi.
void mstory2_SceneYoshi(void) {

    mstory2_PlayerChrYoshi = GwStory.chr;
    if (mstory2_PlayerChrYoshi == 3) {
        mstory2_RivalChrYoshi = 1;
    } else {
        mstory2_RivalChrYoshi = 3;
    }
    mstory2_MesWinCreate();
    mstory2_ModelRootYoshi = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StampProcYoshi, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcYoshi, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_ModelRootYoshi, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepYoshi(void) {
}

extern u8 mstory2_PlayerVoiceChrYoshi;
// Process: repeat the player's and the rival's voice whenever their motion starts over. The
// rival's is quieter the farther back it is.
void mstory2_VoiceProcYoshi(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_ActorsYoshi[0].voiceOn == 1 && HmfModelData[mstory2_ActorsYoshi[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory2_ActorsYoshi[0].voiceSe, mstory2_PlayerVoiceChrYoshi);
        }
        if (mstory2_ActorsYoshi[1].voiceOn == 1 && HmfModelData[mstory2_ActorsYoshi[1].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory2_ActorsYoshi[1].voiceSe, mstory2_RivalVoiceChrYoshi);
            z = HmfModelData[mstory2_ActorsYoshi[1].obj->model[1]].pos.z;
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
void mstory2_ScriptProcYoshi(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptActorYoshi.obj = obj;
    mstory2_ScriptActorYoshi.unk_08 = 0;
    mstory2_ScriptActorYoshi.func = mstory2_ScriptOpenYoshi;
    while (TRUE) {
        mstory2_ScriptActorYoshi.func(obj);
        HuPrcVSleep();
    }
}

const Vec mstory2_TumbleMoveToWarioDest = { 0.0f, 167.0f, 0.0f };

const Vec mstory2_TumbleMoveAwayWarioDest = { 0.0f, -135.0f, 0.0f };

const Vec mstory2_TumbleSettleWarioPos = { 0.0f, -53.39f, 0.0f };
const Vec mstory2_PlayerStartPosYoshi = { -120.0f, 0.0f, 480.0f };

const Vec mstory2_RivalStartPosYoshi = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleStartPosYoshi = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarStartPosYoshi = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_StampStartPosYoshi = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_UnusedVecYoshi = { 0.0f, 0.0f, 0.0f };

void mstory2_ScriptMainYoshi(void);

// The Millennium Star's first lines, then hand over to the main part.
void mstory2_ScriptOpenYoshi(omObjData *obj) {
    MStoryVec4 pos = {
        { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    };

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_ActorsYoshi[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_ActorsYoshi[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[3].obj->model[1], HmfModelData[mstory2_ActorsYoshi[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_PlayerChrYoshi != 3) {
        mstory2_MesSayName(0x5A1F);
    } else {
        mstory2_MesSay(0x5B0F);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[3].obj->model[1], HmfModelData[mstory2_ActorsYoshi[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsYoshi[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_ActorsYoshi[2].obj, &pos.v[3], 10);
    mstory2_ActorsYoshi[5].func = mstory2_ScriptMainYoshi;
}

// The main part of the scene: the new stamp flies in, the player takes out the card, the rival
// comes through the door and speaks, and everyone moves to their places before the match.
void mstory2_ScriptMainYoshi(void) {
    s16 frames = 0;
    Vec pos;
    UnkBufferHeader *path[2];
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

    Hu3DModelAttrChange(mstory2_ActorsYoshi[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsYoshi[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_ActorsYoshi[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreateYoshi(mstory2_ScriptMainYoshiPathPoints, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[9]].motionNo, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEvalYoshi(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsYoshi[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsYoshi[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeYoshi(path[0]);
    mstory2_ActorsYoshi[0].func = mstory2_PlayerHoldCardYoshi;
    while (TRUE) {
        if (mstory2_ActorsYoshi[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_ActorsYoshi[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_ActorsYoshi[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (frames++ == 30.0f) {
                frames = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_RivalVoiceChrYoshi), 0x50);
    HuPrcSleep(30);
    Hu3DModelAttrChange(mstory2_ActorsYoshi[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsYoshi[1].obj->model[2], 4, 0);
    mstory2_DoorOpen();
    HuPrcSleep(10);
    mstory2_ActorsYoshi[0].func = mstory2_PlayerActAYoshi;
    mstory2_ActorsYoshi[2].func = mstory2_TumbleMoveToYoshi;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_ActorsYoshi[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsYoshi[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (frames++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainYoshiPathPoints2[0].x = pos.x;
    mstory2_ScriptMainYoshiPathPoints2[0].y = pos.y;
    mstory2_ScriptMainYoshiPathPoints2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_ActorsYoshi[3].obj, &mstory2_RotYoshi1, 5);
    mstory2_ActorsYoshi[3].func = mstory2_StarFaceRivalYoshi;
    while (TRUE) {
        if (mstory2_ActorsYoshi[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_ActorsYoshi[1].voiceOn = 1;
    mstory2_ActorsYoshi[1].voiceSe = 40;
    Hu3DMotionSpeedSet(mstory2_ActorsYoshi[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[10]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[2]].motionNo, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_ActorsYoshi[1].obj, spots, 180, 1);
    mstory2_ActorsYoshi[1].voiceOn = 0;
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_ActorsYoshi[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_ActorsYoshi[2].obj->model[1], mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[0]);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_ActorsYoshi[2].obj->model[1], mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[0]);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsYoshi[1].obj, &mstory2_RotYoshi2, 10);
    if (mstory2_PlayerChrYoshi != 3) {
        mstory2_ObjMoveToEx(mstory2_ActorsYoshi[2].obj, &spots[3], 15, 0);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsYoshi[1].obj, &mstory2_RotYoshi5, 10);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[5]].motionNo, 0, 10, 0);
        HuPrcSleep(10);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[2]].motionNo, 0, 10, 2);
        mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[5]].motionNo, 0, 10, 0);
        mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
        mstory2_ObjMoveTo(mstory2_ActorsYoshi[2].obj, &spots[4], 8);
        mstory2_ObjRotTo(mstory2_ActorsYoshi[2].obj, &mstory2_RotYoshi3, 10);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsYoshi[1].obj, &mstory2_RotYoshi2, 5);
        Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsYoshi[3].func = mstory2_IdleStepYoshi;
        mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
        mstory2_ObjRotTo(mstory2_ActorsYoshi[3].obj, &mstory2_RotYoshi6, 5);
        mstory2_ObjRotTo(mstory2_ActorsYoshi[0].obj, &mstory2_RotYoshi7, 5);
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A20);
        mstory2_MesWinHide();
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_ActorsYoshi[2].obj, &spots[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsYoshi[1].obj, &mstory2_RotYoshi5, 10);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[5]].motionNo, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[2]].motionNo, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[5]].motionNo, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
            mstory2_ObjMoveTo(mstory2_ActorsYoshi[2].obj, &spots[4], 8);
            mstory2_ObjRotTo(mstory2_ActorsYoshi[2].obj, &mstory2_RotYoshi3, 10);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsYoshi[1].obj, &mstory2_RotYoshi2, 5);
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsYoshi[3].func = mstory2_IdleStepYoshi;
            mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
            mstory2_ObjRotTo(mstory2_ActorsYoshi[3].obj, &mstory2_RotYoshi6, 5);
            mstory2_ObjRotTo(mstory2_ActorsYoshi[0].obj, &mstory2_RotYoshi7, 5);
            mstory2_MesWinShow();
            mstory2_ActorsYoshi[1].func = mstory2_RivalActYoshi;
            mstory2_MesSay(i + 0x5B10);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[8]].motionNo, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_ActorsYoshi[0].obj->model[1]);
        }
        mstory2_MotionEndWait(mstory2_ActorsYoshi[1].obj->model[1]);
    }
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[0].obj->model[1], HmfModelData[mstory2_ActorsYoshi[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[1].func = mstory2_RivalStepUpYoshi;
    mstory2_ActorsYoshi[2].func = mstory2_TumbleDescendYoshi;
    mstory2_ActorsYoshi[3].func = mstory2_StarTurnAYoshi;
    path[1] = mstory2_PathCreateYoshi(mstory2_ScriptMainYoshiPathPoints2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEvalYoshi(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsYoshi[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsYoshi[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeYoshi(path[1]);
    Hu3DModelAttrChange(mstory2_ActorsYoshi[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_ActorsYoshi[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_ActorsYoshi[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_ActorsYoshi[2].obj->model[1], mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimIdYoshi);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[2].func = mstory2_TumbleFacePlayerYoshi;
    HuPrcSleep(10);
    mstory2_ObjMoveTo(mstory2_ActorsYoshi[2].obj, &spots[5], 60);
    HuPrcSleep(30);
    mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
    mstory2_ObjRotTo(mstory2_ActorsYoshi[2].obj, &mstory2_RotYoshi4, 10);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrYoshi == 3 ? 0x5A21 : 0x5B12);
    mstory2_MesWinHide();
    HuPrcSleep(30);
    mstory2_StarFloatStopFYoshi = 1;
    spots[2].y = spots[1].y = HmfModelData[mstory2_ActorsYoshi[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_ActorsYoshi[3].obj, &spots[1], 3);
    HuAudFXPlay(0x217);
    mstory2_ActorsYoshi[2].func = mstory2_TumbleMoveAwayYoshi;
    mstory2_ActorsYoshi[3].func = mstory2_StarTurnBYoshi;
    mstory2_ActorsYoshi[0].func = mstory2_PlayerMoveAYoshi;
    mstory2_ActorsYoshi[1].func = mstory2_RivalMoveAYoshi;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrYoshi + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrYoshi + 0x2AC, 1);
    mstory2_StarFloatStopFYoshi = 0;
    mstory2_ObjMoveToEx(mstory2_ActorsYoshi[3].obj, &spots[2], 5, 0);
    while (TRUE) {
        if (mstory2_ActorsYoshi[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[3].obj->model[1], HmfModelData[mstory2_ActorsYoshi[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrYoshi != 3 ? 0x5A22 : 0x5B13);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[3].obj->model[1], HmfModelData[mstory2_ActorsYoshi[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[0].func = mstory2_PlayerMoveBYoshi;
    mstory2_ActorsYoshi[1].func = mstory2_RivalMoveBYoshi;
    while (TRUE) {
        if (mstory2_ActorsYoshi[0].state == 10 && mstory2_ActorsYoshi[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitRequest();
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[3].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[4].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[1].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[5].func = mstory2_IdleStepYoshi;
}

extern char *mstory2_PlayerFaceNamesYoshi[];
extern s16 mstory2_PlayerFaceAnimYoshi[3];
extern void (*mstory2_PlayerStepFuncYoshi)(omObjData *);
extern s16 mstory2_PlayerFaceSlotYoshi;
void mstory2_PlayerIdleYoshi(void);
// Create the player character and run its steps.
void mstory2_PlayerProcYoshi(void) {
    struct {
        s32 v[8][3];
    } motions = { {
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
    mstory2_ActorsYoshi[0].obj = obj;
    mstory2_ActorsYoshi[0].state = 0;
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[0].voiceOn = 0;
    mstory2_ActorsYoshi[0].voiceSe = 0x1F;
    obj->model[1] = ModelRead3(CharModelFileTbl[mstory2_PlayerChrYoshi][0] | CharModelFileTbl[mstory2_PlayerChrYoshi][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootYoshi);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_PlayerChrYoshi, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_PlayerChrYoshi, 2));
    MotionRead(obj, 3, motions.v[mstory2_PlayerChrYoshi][0] | 0x1D0000);
    MotionRead(obj, 4, motions.v[mstory2_PlayerChrYoshi][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0x33));
    MotionRead(obj, 8, motions.v[mstory2_PlayerChrYoshi][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_PlayerChrYoshi, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_PlayerChrYoshi == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrYoshi, 0xA4));
    mstory2_PlayerFaceAnimYoshi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerFaceNamesYoshi[mstory2_PlayerChrYoshi]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerFaceAnimYoshi[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerFaceAnimYoshi[0], 0);
    mstory2_PlayerFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimYoshi[0], 0, mstory2_PlayerFaceNamesYoshi[mstory2_PlayerChrYoshi]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrYoshi, 0xA9));
    mstory2_PlayerFaceAnimYoshi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimYoshi[0], 0, mstory2_PlayerFaceNamesYoshi[mstory2_PlayerChrYoshi]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrYoshi, 0xAA));
    mstory2_PlayerFaceAnimYoshi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotYoshi, mstory2_PlayerFaceAnimYoshi[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdleYoshi);
    while (TRUE) {
        mstory2_ActorsYoshi[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdleYoshi(void) {
}

const char mstory2_FaceNameDaisyYoshi[] = "c301l_0_DEF";

const char mstory2_FaceNameWaluigiYoshi[] = "c300l_0_DEF";

const char mstory2_FaceNameDkYoshi[] = "c005l_0_DEF";

const char mstory2_FaceNameWarioYoshi[] = "c004l_0_DEF";

const char mstory2_FaceNameYoshiYoshi[] = "c003l_0_DEF";

const char mstory2_FaceNamePeachYoshi[] = "c002l_0_DEF";

const char mstory2_FaceNameLuigiYoshi[] = "c001l_0_DEF";

const char mstory2_FaceNameMarioYoshi[] = "c000l_0_DEF";

// Take out the stamp card and show it.
void mstory2_PlayerHoldCardYoshi(omObjData *obj) {
    static const char hook[] = "item_hook";
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], hook);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(model);
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[0].state = 1;
}

void mstory2_PlayerFaceRivalYoshi(s32);
// Play the next action of the player character.
void mstory2_PlayerActAYoshi(omObjData *obj) {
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
    mstory2_ActorsYoshi[0].func = mstory2_PlayerFaceRivalYoshi;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalYoshi(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjYoshi);
}

extern s16 mstory2_PlayerFaceAnimIdYoshi;
extern s16 mstory2_RivalFaceAnimIdYoshi;
extern s16 mstory2_RivalFaceSlotYoshi;

// Step forward, change the player's and the rival's faces, and play a motion on each.
void mstory2_PlayerStepUpYoshi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[0].voiceOn = 1;
    mstory2_ActorsYoshi[0].voiceSe = 31;
    mstory2_ObjStepForward(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotYoshi, mstory2_PlayerFaceAnimIdYoshi);
    mstory2_ModelFaceSet(mstory2_ActorsYoshi[1].obj->model[1], mstory2_RivalFaceSlotYoshi, mstory2_RivalFaceAnimIdYoshi);
    mstory2_ActorsYoshi[0].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[4]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
}

const Vec mstory2_PlayerMoveAYoshiDest = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveAYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveAYoshiDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotYoshi, mstory2_PlayerFaceAnimYoshi[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotYoshi, mstory2_PlayerFaceAnimYoshi[0]);
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
}

extern s32 mstory2_RivalStateYoshi;
void mstory2_TumbleSettleYoshi();
// Second move of the player into place.
void mstory2_PlayerMoveBYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBYoshiDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsYoshi[2].func = mstory2_TumbleSettleYoshi;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrYoshi + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsYoshi[0].state = 10;
    while (TRUE) {
        if (mstory2_RivalStateYoshi == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsYoshi[0].voiceOn = 1;
    mstory2_ActorsYoshi[0].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsYoshi[0].voiceOn = 0;
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
}

extern char *mstory2_RivalFaceNamesYoshi[];
extern const Vec mstory2_RivalStartPosYoshi;
extern Vec mstory2_RivalPosYoshi;
extern s16 mstory2_RivalFaceAnimYoshi[];
void mstory2_RivalIdleYoshi(void);
// Create the rival and run its steps.
void mstory2_RivalProcYoshi(void) {
    s16 rivalChrs[2];
    s32 standInMotions[2];
    s32 isStandIn;
    s8 who;
    s32 id;
    omObjData *obj;
    void *data;

    rivalChrs[0] = 3;
    rivalChrs[1] = 1;
    standInMotions[0] = 0x58;
    standInMotions[1] = 0x44;
    isStandIn = mstory2_PlayerChrYoshi == 3;
    who = isStandIn;
    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsYoshi[1].obj = obj;
    mstory2_ActorsYoshi[1].state = 0;
    mstory2_ActorsYoshi[1].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[1].voiceOn = 0;
    mstory2_ActorsYoshi[1].voiceSe = 0x1F;
    if (!isStandIn) {
        obj->model[1] = ModelRead3(0x400A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootYoshi);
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
    if (mstory2_PlayerChrYoshi == 3) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalPosYoshi = mstory2_RivalStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalPosYoshi.x, mstory2_RivalPosYoshi.y, mstory2_RivalPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalPosYoshi.x, mstory2_RivalPosYoshi.y - -5.0f, mstory2_RivalPosYoshi.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA4));
    mstory2_RivalFaceAnimYoshi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalFaceNamesYoshi[who]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalFaceAnimYoshi[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalFaceAnimYoshi[0], 0);
    mstory2_RivalFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimYoshi[0], 0, mstory2_RivalFaceNamesYoshi[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA9));
    mstory2_RivalFaceAnimYoshi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_RivalFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimYoshi[0], 0, mstory2_RivalFaceNamesYoshi[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xAA));
    mstory2_RivalFaceAnimYoshi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotYoshi, mstory2_RivalFaceAnimYoshi[0]);
    omPrcSetDestructor(0, mstory2_RivalIdleYoshi);
    while (TRUE) {
        mstory2_ActorsYoshi[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdleYoshi(void) {
}

void mstory2_PlayerStepUpYoshi(omObjData *obj);

// Step forward, then start the player's step forward.
void mstory2_RivalStepUpYoshi(omObjData *obj) {
    mstory2_ActorsYoshi[1].voiceOn = 1;
    mstory2_ActorsYoshi[1].voiceSe = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjStepForward(obj, 4.5f, 15);
    mstory2_ActorsYoshi[1].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsYoshi[1].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[0].func = mstory2_PlayerStepUpYoshi;
}

extern const Vec mstory2_RivalMoveAYoshiDest;
// First move of the rival into place.
void mstory2_RivalMoveAYoshi(omObjData *obj) {
    Vec end = mstory2_RivalMoveAYoshiDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotYoshi, mstory2_RivalFaceAnimYoshi[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotYoshi, mstory2_RivalFaceAnimYoshi[0]);
    mstory2_ActorsYoshi[1].func = mstory2_IdleStepYoshi;
}

extern s32 mstory2_PlayerStateYoshi;
// Second move of the rival into place.
void mstory2_RivalMoveBYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBYoshiDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrYoshi + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsYoshi[1].state = 10;
    while (TRUE) {
        if (mstory2_PlayerStateYoshi == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsYoshi[1].voiceOn = 1;
    mstory2_ActorsYoshi[1].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsYoshi[1].voiceOn = 0;
    mstory2_ActorsYoshi[0].func = mstory2_IdleStepYoshi;
}

// Play the rival's motion 9, then go idle.
void mstory2_RivalActYoshi(omObjData *obj) {
    omObjData *rival = mstory2_RivalObjYoshi;

    Hu3DMotionShiftSet(rival->model[1], HmfModelData[rival->motion[9]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalStepFuncYoshi = mstory2_IdleStepYoshi;
}

const Vec mstory2_PlayerMoveBYoshiDest = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveAYoshiDest = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumblePosYoshi;
extern const Vec mstory2_TumbleStartPosYoshi;
void mstory2_TumbleIdleYoshi(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcYoshi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsYoshi[2].obj = obj;
    mstory2_ActorsYoshi[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootYoshi);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumblePosYoshi = mstory2_TumbleStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory2_TumblePosYoshi.x, mstory2_TumblePosYoshi.y, mstory2_TumblePosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumblePosYoshi.x, -5.0f, mstory2_TumblePosYoshi.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_TumbleFaceAnimYoshi[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_TumbleFaceAnimYoshi[0], 1, 0);
    HmfAnimBankSet(mstory2_TumbleFaceAnimYoshi[0], 0);
    mstory2_TumbleFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimYoshi[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0083);
    mstory2_TumbleFaceAnimYoshi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_TumbleFaceSlotYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimYoshi[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0080);
    mstory2_TumbleFaceAnimYoshi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdleYoshi);
    mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
    while (TRUE) {
        mstory2_ActorsYoshi[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdleYoshi(void) {
}

extern const Vec mstory2_TumbleMoveToYoshiDest;
void mstory2_TumbleFaceRivalYoshi(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToYoshi(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveToYoshiDest;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[0]);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[1].obj->model[1], HmfModelData[mstory2_ActorsYoshi[1].obj->motion[8]].motionNo, 0, 10, 0);
    wait = 35;
    if (mstory2_PlayerChrYoshi != 3) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_RivalVoiceChrYoshi), 0x60);
    mstory2_ActorsYoshi[2].func = mstory2_TumbleFaceRivalYoshi;
    mstory2_ActorsYoshi[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalYoshi(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjYoshi);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendYoshi(omObjData *obj) {
    while (TRUE) {
        s16 model = obj->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[obj->model[1]].pos.y = 100.0f;
    mstory2_TumbleStepFuncYoshi = mstory2_IdleStepYoshi;
}

extern const Vec mstory2_TumbleMoveAwayYoshiDest;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayYoshi(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveAwayYoshiDest;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[1]);
    Hu3DMotionShiftSet(mstory2_ActorsYoshi[2].obj->model[1], HmfModelData[mstory2_ActorsYoshi[2].obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsYoshi[2].func = mstory2_IdleStepYoshi;
    mstory2_ActorsYoshi[2].state = 1;
}

extern const Vec mstory2_TumbleSettleYoshiPos;
// Turn Tumble, then keep Tumble facing the player.
void mstory2_TumbleSettleYoshi(omObjData *obj) {
    Vec pos = mstory2_TumbleSettleYoshiPos;

    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotYoshi, mstory2_TumbleFaceAnimYoshi[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_ActorsYoshi[2].obj, mstory2_ActorsYoshi[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerYoshi(s32 obj) {
    mstory2_ObjFace(obj, mstory2_ActorsYoshi[0].obj);
}

extern Vec mstory2_StarPosYoshi;
extern const Vec mstory2_StarStartPosYoshi;
void mstory2_StarIdleYoshi();

// Create the Millennium Star and run the steps.
void mstory2_StarProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StarActorYoshi.obj = obj;
    mstory2_StarActorYoshi.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootYoshi);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarPosYoshi = mstory2_StarStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory2_StarPosYoshi.x, mstory2_StarPosYoshi.y, mstory2_StarPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarPosYoshi.x, -5.0f, mstory2_StarPosYoshi.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdleYoshi);
    mstory2_StarActorYoshi.func = mstory2_IdleStepYoshi;
    while (1) {
        mstory2_StarActorYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdleYoshi(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatYoshi(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarActorYoshi.obj;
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
        if (mstory2_StarFloatStopFYoshi != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalYoshi(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjYoshi);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnAYoshi(omObjData *obj) {
    Vec pos = mstory2_PlayerMoveBYoshiDest;

    mstory2_ObjRotTo(obj, &pos, 10);
    mstory2_StarStepFuncYoshi = mstory2_IdleStepYoshi;
}

// Run as the Millennium Star's step near the end: turn Tumble and set Tumble's step to idle.
void mstory2_StarTurnBYoshi(void) {
    Vec pos = mstory2_StarTurnBYoshiPos;

    mstory2_ObjRotTo(mstory2_TumbleActorYoshi.obj, &pos, 10);
    mstory2_TumbleActorYoshi.func = mstory2_IdleStepYoshi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorYoshi;
extern Vec mstory2_StampPosYoshi;
extern const Vec mstory2_StampStartPosYoshi;
void mstory2_StampKillYoshi();

// Process: create the Star Stamp and the sparkles that follow it.
void mstory2_StampProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StampActorYoshi.obj = obj;
    mstory2_StampActorYoshi.unk8 = 0;
    mstory2_StampActorYoshi.func = mstory2_IdleStepYoshi;
    obj->model[1] = ModelRead3(0x1D0004, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StampPosYoshi = mstory2_StampStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory2_StampPosYoshi.x, mstory2_StampPosYoshi.y, mstory2_StampPosYoshi.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, &mstory2_StampKillYoshi);
    while (1) {
        mstory2_StampActorYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the stamp process; does nothing.
void mstory2_StampKillYoshi(void) {
}

const Vec mstory2_TumbleMoveToYoshiDest = { 0.0f, 167.0f, 0.0f };

const Vec mstory2_TumbleMoveAwayYoshiDest = { 0.0f, -135.0f, 0.0f };

const Vec mstory2_TumbleSettleYoshiPos = { 0.0f, -53.39f, 0.0f };

const Vec mstory2_StarTurnBYoshiPos = { 0.0f, -53.390015f, 0.0f };
const Vec mstory2_PlayerStartPosDK = { -120.0f, 0.0f, 480.0f };
