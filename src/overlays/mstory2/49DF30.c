#include "common.h"
#include "mstory2.h"

extern u8 mstory2_VoiceProcWarioData2;
extern s16 mstory2_SceneWarioData1;
extern s16 mstory2_SceneWarioData2;
extern u16 mstory2_SceneWarioData3;
void mstory2_VoiceProcWario(void);
void mstory2_ScriptProcWario(void);
void mstory2_PlayerProcWario(void);
void mstory2_RivalProcWario(void);
void mstory2_TumbleProcWario(void);
void mstory2_StarProcWario(void);
void mstory2_StarFloatWario(void);
void mstory2_SpotProcWario(void);
void mstory2_MesWinCreate(void);
extern s16 mstory2_SceneYoshiData1;
extern s16 mstory2_SceneYoshiData2;
extern u16 mstory2_SceneYoshiData3;
void mstory2_VoiceProcYoshi(void);
void mstory2_ScriptProcYoshi(void);
void mstory2_PlayerProcYoshi(void);
void mstory2_RivalProcYoshi(void);
void mstory2_TumbleProcYoshi(void);
void mstory2_StarProcYoshi(void);
void mstory2_StarFloatYoshi(void);
void mstory2_SpotProcYoshi(void);
extern s16 mstory2_SceneDKData1;
extern s16 mstory2_SceneDKData2;
extern u16 mstory2_SceneDKData3;
void mstory2_VoiceProcDK(void);
void mstory2_ScriptProcDK(void);
void mstory2_PlayerProcDK(void);
void mstory2_RivalProcDK(void);
void mstory2_TumbleProcDK(void);
void mstory2_StarProcDK(void);
void mstory2_StarFloatDK(void);
void mstory2_SpotProcDK(void);
typedef struct MStoryVec4 {
    Vec v[4];
} MStoryVec4;
extern const MStoryVec4 mstory2_ScriptOpenWarioData1;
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
extern Vec mstory2_ScriptMainDKData1[];
extern Vec mstory2_ScriptMainDKData2[];
extern Vec mstory2_ScriptMainDKData3;
extern Vec mstory2_ScriptMainDKData4;
extern Vec mstory2_ScriptMainDKData5;
extern Vec mstory2_ScriptMainDKData6;
extern Vec mstory2_ScriptMainDKData7;
extern Vec mstory2_ScriptMainDKData8;
extern Vec mstory2_ScriptMainDKData9;
extern s16 mstory2_ScriptMainDKData10[];
extern s16 mstory2_ScriptMainDKData11;
extern s16 mstory2_ScriptMainDKData12;
extern u8 mstory2_VoiceProcDKData3;
void HuParticleFlagSet(s16, s32, s32);
void mstory2_ObjMoveArc(omObjData *, Vec *, s32, s32);
struct UnkBufferHeader *mstory2_PathCreateSceneYoshi(Vec *, s16);
void mstory2_PathEvalSceneYoshi(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeSceneYoshi(struct UnkBufferHeader *);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ObjMoveTo(omObjData *, Vec *, s32);
void mstory2_MotionEndWait(s16);
void mstory2_TransitionStart(void);
void mstory2_ExitSetA(void);
void mstory2_PlayerHoldItemDK();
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
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} MStory2Cast; // sizeof 0x14
extern Vec mstory2_ScriptMainYoshiData1[];
extern Vec mstory2_ScriptMainYoshiData2[];
extern Vec mstory2_ScriptMainYoshiData3;
extern Vec mstory2_ScriptMainYoshiData4;
extern Vec mstory2_ScriptMainYoshiData5;
extern Vec mstory2_ScriptMainYoshiData6;
extern Vec mstory2_ScriptMainYoshiData7;
extern Vec mstory2_ScriptMainYoshiData8;
extern Vec mstory2_ScriptMainYoshiData9;
extern s16 mstory2_ScriptMainYoshiData10[];
extern s16 mstory2_ScriptMainYoshiData11;
extern s16 mstory2_ScriptMainYoshiData12;
extern u8 mstory2_VoiceProcYoshiData3;
struct UnkBufferHeader *mstory2_PathCreateSceneWario(Vec *, s16);
void mstory2_PathEvalSceneWario(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeSceneWario(struct UnkBufferHeader *);
void mstory2_PlayerHoldItemYoshi();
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
extern s32 mstory2_MapShowStartData1;
extern s16 mstory2_MainUpdateData1;
extern u16 mstory2_BlackSpr;
extern s16 mstory2_MesWin;
extern s16 mstory2_TransitionModel;
extern MStory2Cast mstory2_VoiceProcWarioData1[];
extern omObjData *mstory2_PlayerFaceRivalWarioData1;
extern s32 mstory2_PlayerFaceRivalYoshiData1;
extern MStory2Cast mstory2_VoiceProcYoshiData1[];
extern MStory2Cast mstory2_VoiceProcDKData1[];
extern s32 mstory2_PlayerFaceRivalDKData1;
extern s32 mstory2_VoiceProcPeachData1;
extern s32 mstory2_PlayerFaceRivalPeachData1;
void mstory2_ObjFace(omObjData *arg0, omObjData *arg1);
void mstory2_SceneSetup(void);
void mstory2_ObjMoveToEx(omObjData *, Vec *, s32, s32);
extern u16 D_800D530C_main;
void mstory2_ExitStart(omObjData *);
void mstory2_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory2_MapShowStartData2;
void mstory2_MapShowProc(void);
typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;
extern const Vec mstory2_PlayerMoveBWarioData1;
extern void (*mstory2_StarTurnAWarioData1)(void);
void mstory2_IdleStepWario(void);
extern const Vec mstory2_PlayerMoveBYoshiData1;
extern void (*mstory2_StarTurnAYoshiData1)(void);
void mstory2_IdleStepYoshi(void);
extern Vec mstory2_PlayerMoveBDKData1;
extern void (*mstory2_StarTurnADKData1)(void);
void mstory2_IdleStepDK(void);
extern Vec mstory2_PlayerMoveBPeachData1;
extern void (*mstory2_StarTurnAPeachData1)(void);
void mstory2_IdleStepPeach(void);
extern void (*mstory2_TumbleDescendWarioData1)(void);
extern void (*mstory2_TumbleDescendYoshiData1)(void);
extern void (*mstory2_TumbleDescendDKData1)(void);
extern void (*mstory2_TumbleDescendPeachData1)(void);
void mstory2_ExitUpdate();
s32 mstory2_MotionEndCheck(s16 model);
typedef struct StoryObjState {
    omObjData *obj;
    void (*func)(omObjData *);
    s32 unk_08;
} StoryObjState;
extern StoryObjState mstory2_ScriptProcWarioData1;
void mstory2_ScriptOpenWario(omObjData *);
extern StoryObjState mstory2_ScriptProcYoshiData1;
void mstory2_ScriptOpenYoshi(omObjData *);
extern StoryObjState mstory2_ScriptProcDKData1;
void mstory2_ScriptOpenDK(omObjData *);
extern StoryObjState mstory2_ScriptProcPeachData1;
void mstory2_ScriptOpenPeach(omObjData *);
void espAttrSet(u16, u16);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarProcWarioData2;
extern s16 mstory2_ScriptMainWarioData12;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarProcYoshiData2;
extern s16 mstory2_ScriptMainYoshiData13;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarProcDKData2;
extern s16 mstory2_ScriptMainDKData13;
extern omObjData *mstory2_StarProcPeachData2;
extern s16 mstory2_ScriptMainPeachData13;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory2_CameraApplyData1;
extern Vec mstory2_CameraApplyData2;
extern Vec mstory2_CameraApplyData3;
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
extern const Vec mstory2_StarTurnBYoshiData1;
extern MStory2Actor mstory2_StarTurnBYoshiData2;
extern Vec mstory2_StarTurnBDKData1;
extern MStory2Actor mstory2_StarTurnBDKData2;
extern Vec mstory2_StarTurnBPeachData1;
extern MStory2Actor mstory2_StarTurnBPeachData2;
extern void (*mstory2_RivalActWarioData1)(void);
extern void (*mstory2_RivalActYoshiData1)(void);
extern void (*mstory2_RivalActDKData1)(void);
extern void (*mstory2_RivalActPeachData1)(void);
typedef struct MStory2ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
} MStory2ObjCtl;
extern MStory2ObjCtl mstory2_EndScriptProcData1;
void mstory2_EndAsk(omObjData *);
void mstory2_EndScriptKill(void);
extern s16 mstory2_MainUpdateData2;
extern s16 mstory2_SceneSetupData4;
void MgStoryNextGoto(void);
void SLSaveCommon(s32);
void mstory2_OvlEntry(void);
void mstory2_LightSet(void);
void mstory2_CameraApply(void);
void mstory2_CameraInit(void);
void mstory2_ObjectsInit(void);
extern s16 mstory2_PlayerOrderMakeData1[];
void mstory2_PlayerOrderMake(void);
extern s32 mstory2_SceneSetupData3[];
extern void (*mstory2_SceneSetupData2[])(void);
extern s16 mstory2_SceneSetupData1;
extern s16 mstory2_SceneSetupData5;
void mstory2_MainUpdate(omObjData *obj);
void mstory2_ExitWatch();
void mstory2_ExitSetB(void);
void mstory2_ExitUpdate(void);
void mstory2_ExitStart(omObjData *obj);
void mstory2_ExitWatch(omObjData *arg0);
typedef struct {
    s16 v[4];
} MesWinBytes4;
typedef struct {
    MesWinBytes4 a;
    MesWinBytes4 b;
} MesWinBytes8;
extern MesWinBytes4 mstory2_MesWinCreateData1;
extern MesWinBytes4 mstory2_MesWinCreateData2;
void mstory2_MesSay(s32 mesNo);
void mstory2_MesSayName(s32 mess);
s16 mstory2_MesChoiceGet(void);
void mstory2_BlackDispOn(void);
void mstory2_BlackDispOff(void);
void mstory2_TransitionEnd(void);
void mstory2_TransitionSpin(void);
void mstory2_TransitionCreate(void);
void mstory2_MapShowStart(s32 arg0);
extern s32 mstory2_MapShowProcData1[];
extern s16 mstory2_MapShowProcData2[][2];
extern s16 mstory2_MapShowProcData3[];
extern s16 mstory2_MapShowProcData4[];
extern s16 mstory2_MapShowProcData5;
void mstory2_EmptyProc(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
s32 mstory2_MapShowDoneGet(void);
void mstory2_ModelFaceSet(s16 model, s16 index, s16 motion);
void mstory2_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2);
void mstory2_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory2_ObjMoveToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory2_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5);
void mstory2_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory2_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory2_MotionEndWait(s16 model);
void mstory2_ObjJump(omObjData *obj, f32 height, s32 time);
void mstory2_ObjWalk(omObjData *obj, f32 speed, s16 frames);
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

// Build a smooth path through a list of points.
struct SplinePath *mstory2_PathCreate(Vec *pts, s16 flags) {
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
void mstory2_PathEval(SplinePath *sp, f32 t, Vec *out) {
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
void mstory2_PathFree(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the scene with Wario.
void mstory2_SceneWario(void) {

    mstory2_SceneWarioData2 = GwStory.unk1;
    if (mstory2_SceneWarioData2 == 4) {
        mstory2_SceneWarioData3 = 1;
    } else {
        mstory2_SceneWarioData3 = 4;
    }
    mstory2_MesWinCreate();
    mstory2_SceneWarioData1 = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_SpotProcWario, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatWario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcWario, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_SceneWarioData1, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepWario(void) {
}

extern u8 mstory2_VoiceProcWarioData3;
// Play the voices in time with the motions.
void mstory2_VoiceProcWario(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_VoiceProcWarioData1[0].unkC == 1 && HmfModelData[mstory2_VoiceProcWarioData1[0].obj->model[1]].unk40 == 0.0f) {
            CharFXPlay(mstory2_VoiceProcWarioData1[0].unk10, mstory2_VoiceProcWarioData2);
        }
        if (mstory2_VoiceProcWarioData1[1].unkC == 1 && HmfModelData[mstory2_VoiceProcWarioData1[1].obj->model[1]].unk40 == 0.0f) {
            se = CharFXPlay(mstory2_VoiceProcWarioData1[1].unk10, mstory2_VoiceProcWarioData3);
            z = HmfModelData[mstory2_VoiceProcWarioData1[1].obj->model[1]].pos.z;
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

// Run the scene script.
void mstory2_ScriptProcWario(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptProcWarioData1.obj = obj;
    mstory2_ScriptProcWarioData1.unk_08 = 0;
    mstory2_ScriptProcWarioData1.func = mstory2_ScriptOpenWario;
    while (TRUE) {
        mstory2_ScriptProcWarioData1.func(obj);
        HuPrcVSleep();
    }
}

// First lines of the scene.
void mstory2_ScriptOpenWario(omObjData *obj) {
    MStoryVec4 pos = mstory2_ScriptOpenWarioData1;

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[3].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_SceneWarioData2 != 4) {
        mstory2_MesSayName(0x5A0F);
    } else {
        mstory2_MesSay(0x5B00);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[3].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[2].obj, &pos.v[3], 10);
    mstory2_VoiceProcWarioData1[5].func = mstory2_ScriptMainWario;
}

const f32 mstory2_MenuData1[] = { -120.0f, 0.0f, 480.0f };

const Vec mstory2_RivalProcWarioData2 = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleProcWarioData1 = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarProcWarioData1 = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_SpotProcWarioData1 = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_MenuData2 = { 0.0f, 0.0f, 0.0f };

const MStoryVec4 mstory2_ScriptOpenWarioData1 = {
    { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
};

extern Vec mstory2_ScriptMainWarioData1[];
extern Vec mstory2_ScriptMainWarioData2[];
extern Vec mstory2_ScriptMainWarioData3;
extern Vec mstory2_ScriptMainWarioData4;
extern Vec mstory2_ScriptMainWarioData5;
extern Vec mstory2_ScriptMainWarioData6;
extern Vec mstory2_ScriptMainWarioData7;
extern Vec mstory2_ScriptMainWarioData8;
extern s16 mstory2_ScriptMainWarioData9[];
extern s16 mstory2_ScriptMainWarioData10;
extern s16 mstory2_ScriptMainWarioData11;
struct SplinePath *mstory2_PathCreate(Vec *, s16);
void mstory2_PlayerHoldItemWario();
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
void mstory2_PathEval(struct SplinePath *sp, f32 t, Vec *out);

// Same layout as Vec. A distinct type keeps gcc from sharing this initializer
// with the identical one in func_8010D5C0 (the target has two copies).
typedef struct MStory2Pos {
    f32 x, y, z;
} MStory2Pos;

// Main part of the scene.
void mstory2_ScriptMainWario(void) {
    s16 j = 0;
    Vec pos;
    SplinePath *path[2];
    MStory2Pos v[6] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_VoiceProcWarioData1[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreate(mstory2_ScriptMainWarioData1, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[9]].unk02, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEval(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_VoiceProcWarioData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcWarioData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFree((UnkBufferHeader *)path[0]);
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerHoldItemWario;
    while (TRUE) {
        if (mstory2_VoiceProcWarioData1[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_VoiceProcWarioData1[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_VoiceProcWarioData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (j++ == 30.0f) {
                j = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_VoiceProcWarioData3), 0x50);
    if (mstory2_SceneWarioData2 != 4) {
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A11);
        mstory2_MesWinHide();
    } else {
        HuPrcSleep(30);
    }
    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[1].obj->model[2], 4, 0);
    mstory2_TransitionStart();
    HuPrcSleep(10);
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerActAWario;
    mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleMoveToWario;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_VoiceProcWarioData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcWarioData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (j++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainWarioData2[0].x = pos.x;
    mstory2_ScriptMainWarioData2[0].y = pos.y;
    mstory2_ScriptMainWarioData2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[3].obj, &mstory2_ScriptMainWarioData3, 5);
    mstory2_VoiceProcWarioData1[3].func = mstory2_StarFaceRivalWario;
    while (TRUE) {
        if (mstory2_VoiceProcWarioData1[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_VoiceProcWarioData1[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_VoiceProcWarioData1[1].unkC = 1;
    mstory2_VoiceProcWarioData1[1].unk10 = 40;
    Hu3DMotionSpeedSet(mstory2_VoiceProcWarioData1[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[10]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[2]].unk02, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_VoiceProcWarioData1[1].obj, (Vec *)v, 180, 1);
    mstory2_VoiceProcWarioData1[1].unkC = 0;
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_VoiceProcWarioData1[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_VoiceProcWarioData1[2].obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[3]].unk02, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_VoiceProcWarioData1[2].obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[1].obj, &mstory2_ScriptMainWarioData4, 5);
    if (mstory2_SceneWarioData2 != 4) {
        mstory2_VoiceProcWarioData1[1].func = mstory2_RivalReactWario;
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A12);
        mstory2_MesWinHide();
        mstory2_ModelFaceSet(mstory2_VoiceProcWarioData1[2].obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
        mstory2_VoiceProcWarioData1[1].func = mstory2_IdleStepWario;
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_VoiceProcWarioData1[2].obj, (Vec *)&v[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[1]].unk02, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[1].obj, &mstory2_ScriptMainWarioData6, 10);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[0]].unk02, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[5]].unk02, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[2].obj->motion[2]].unk02, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_VoiceProcWarioData1[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[5]].unk02, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_VoiceProcWarioData1[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[0]].unk02, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[2].obj->motion[0]].unk02, 0, 10, 2);
            mstory2_VoiceProcWarioData1[2].func = mstory2_IdleStepWario;
            mstory2_ObjMoveTo(mstory2_VoiceProcWarioData1[2].obj, (Vec *)&v[4], 8);
            mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[2].obj, &mstory2_ScriptMainWarioData5, 10);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[1]].unk02, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[1].obj, &mstory2_ScriptMainWarioData4, 5);
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[0]].unk02, 0, 10, 2);
            mstory2_VoiceProcWarioData1[3].func = mstory2_IdleStepWario;
            mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
            mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[3].obj, &mstory2_ScriptMainWarioData7, 5);
            mstory2_ObjRotTo(mstory2_VoiceProcWarioData1[0].obj, &mstory2_ScriptMainWarioData8, 5);
            mstory2_MesWinShow();
            mstory2_VoiceProcWarioData1[1].func = mstory2_RivalActWario;
            mstory2_MesSay(i + 0x5B01);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[8]].unk02, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_VoiceProcWarioData1[0].obj->model[1]);
        }
    }
    mstory2_MotionEndWait(mstory2_VoiceProcWarioData1[1].obj->model[1]);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[0].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcWarioData1[1].func = mstory2_RivalStepUpWario;
    mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleDescendWario;
    mstory2_VoiceProcWarioData1[3].func = mstory2_StarTurnAWario;
    path[1] = mstory2_PathCreate(mstory2_ScriptMainWarioData2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEval(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_VoiceProcWarioData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcWarioData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFree((UnkBufferHeader *)path[1]);
    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_VoiceProcWarioData1[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_VoiceProcWarioData1[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_VoiceProcWarioData1[2].obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData10);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[2].obj->motion[1]].unk02, 0, 10, 2);
    if (mstory2_SceneWarioData2 == 4) {
        mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleFacePlayerWario;
        HuPrcSleep(10);
        mstory2_ObjMoveTo(mstory2_VoiceProcWarioData1[2].obj, (Vec *)&v[5], 60);
        HuPrcSleep(30);
    } else {
        HuPrcSleep(60);
    }
    mstory2_ScriptMainWarioData12 = 1;
    v[2].y = v[1].y = HmfModelData[mstory2_VoiceProcWarioData1[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_VoiceProcWarioData1[3].obj, (Vec *)&v[1], 3);
    HuAudFXPlay(0x217);
    mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleMoveAwayWario;
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerMoveAWario;
    mstory2_VoiceProcWarioData1[1].func = mstory2_RivalMoveAWario;
    HuAudFXPlayPlayerChecked(mstory2_SceneWarioData2 + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_SceneWarioData3 + 0x2AC, 1);
    mstory2_ScriptMainWarioData12 = 0;
    mstory2_ObjMoveToEx(mstory2_VoiceProcWarioData1[3].obj, (Vec *)&v[2], 5, 0);
    while (TRUE) {
        if (mstory2_VoiceProcWarioData1[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[3].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_SceneWarioData2 != 4 ? 0x5A13 : 0x5B03);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[3].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerMoveBWario;
    mstory2_VoiceProcWarioData1[1].func = mstory2_RivalMoveBWario;
    while (TRUE) {
        if (mstory2_VoiceProcWarioData1[0].state == 10 && mstory2_VoiceProcWarioData1[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitSetA();
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[3].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[2].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[4].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[1].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[5].func = mstory2_IdleStepWario;
}

typedef struct MsMotTbl {
    s32 v[8][3];
} MsMotTbl;
extern s32 D_800A178C_main[][6];
extern char *mstory2_PlayerProcWarioData1[];
extern s16 mstory2_PlayerProcWarioData2[3];
extern void (*mstory2_MenuData44)(omObjData *);
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
extern s16 mstory2_PlayerProcWarioData3;
void mstory2_PlayerIdleWario(void);
// Create the player character and run its steps.
void mstory2_PlayerProcWario(void) {
    MsMotTbl tbl = { {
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
    mstory2_VoiceProcWarioData1[0].obj = obj;
    mstory2_VoiceProcWarioData1[0].state = 0;
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[0].unkC = 0;
    mstory2_VoiceProcWarioData1[0].unk10 = 0x1F;
    obj->model[1] = ModelRead3(D_800A178C_main[mstory2_SceneWarioData2][0] | D_800A178C_main[mstory2_SceneWarioData2][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneWarioData1);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_SceneWarioData2, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_SceneWarioData2, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_SceneWarioData2, 2));
    MotionRead(obj, 3, tbl.v[mstory2_SceneWarioData2][0] | 0x1D0000);
    MotionRead(obj, 4, tbl.v[mstory2_SceneWarioData2][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_SceneWarioData2, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_SceneWarioData2, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_SceneWarioData2, 0x33));
    MotionRead(obj, 8, tbl.v[mstory2_SceneWarioData2][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_SceneWarioData2, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_SceneWarioData2, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_SceneWarioData2 == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_SceneWarioData2, 0xA4));
    mstory2_PlayerProcWarioData2[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerProcWarioData1[mstory2_SceneWarioData2]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerProcWarioData2[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerProcWarioData2[0], 0);
    mstory2_PlayerProcWarioData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerProcWarioData2[0], 0, mstory2_PlayerProcWarioData1[mstory2_SceneWarioData2]);
    data = DataRead(HuCharDataIdGet(mstory2_SceneWarioData2, 0xA9));
    mstory2_PlayerProcWarioData2[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerProcWarioData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerProcWarioData2[0], 0, mstory2_PlayerProcWarioData1[mstory2_SceneWarioData2]);
    data = DataRead(HuCharDataIdGet(mstory2_SceneWarioData2, 0xAA));
    mstory2_PlayerProcWarioData2[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcWarioData3, mstory2_PlayerProcWarioData2[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdleWario);
    while (TRUE) {
        mstory2_VoiceProcWarioData1[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdleWario(void) {
}

const char mstory2_MenuData3[] = "c301l_0_DEF";

const char mstory2_MenuData4[] = "c300l_0_DEF";

const char mstory2_MenuData5[] = "c005l_0_DEF";

const char mstory2_MenuData6[] = "c004l_0_DEF";

const char mstory2_MenuData7[] = "c003l_0_DEF";

const char mstory2_MenuData8[] = "c002l_0_DEF";

const char mstory2_MenuData9[] = "c001l_0_DEF";

const char mstory2_MenuData10[] = "c000l_0_DEF";

// Take out the item and show it.
void mstory2_PlayerHoldItemWario(omObjData *obj) {
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(model);
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[0].state = 1;
}

void mstory2_PlayerFaceRivalWario(s32);
// Play the next action of the player character.
void mstory2_PlayerActAWario(omObjData *obj) {
    s16 model = obj->model[1];
    f32 frame;

    Hu3DMotionCopy(model, obj->motion[4]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[3]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerFaceRivalWario;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalWario(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalWarioData1);
}

extern s16 mstory2_PlayerStepUpWarioData1;
extern s16 mstory2_PlayerStepUpWarioData2;
extern s16 mstory2_PlayerStepUpWarioData3;

// Jump and walk to the next places.
void mstory2_PlayerStepUpWario(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_VoiceProcWarioData1[0].unkC = 1;
    mstory2_VoiceProcWarioData1[0].unk10 = 31;
    mstory2_ObjJump(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcWarioData3, mstory2_PlayerStepUpWarioData1);
    mstory2_ModelFaceSet(mstory2_VoiceProcWarioData1[1].obj->model[1], mstory2_PlayerStepUpWarioData3, mstory2_PlayerStepUpWarioData2);
    mstory2_VoiceProcWarioData1[0].unkC = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[4]].unk02, 0, 10, 2);
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
}

const Vec mstory2_PlayerMoveAWarioData1 = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveAWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveAWarioData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcWarioData3, mstory2_PlayerProcWarioData2[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcWarioData3, mstory2_PlayerProcWarioData2[0]);
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
}

extern s32 mstory2_PlayerMoveBWarioData2;
void mstory2_TumbleSettleWario();
// Second move of the player into place.
void mstory2_PlayerMoveBWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBWarioData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleSettleWario;
    HuAudFXPlayPlayerChecked(mstory2_SceneWarioData2 + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_VoiceProcWarioData1[0].state = 10;
    while (TRUE) {
        if (mstory2_PlayerMoveBWarioData2 == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_VoiceProcWarioData1[0].unkC = 1;
    mstory2_VoiceProcWarioData1[0].unk10 = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_VoiceProcWarioData1[0].unkC = 0;
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
}

extern char *mstory2_RivalProcWarioData1[];
extern const Vec mstory2_RivalProcWarioData2;
extern Vec mstory2_RivalProcWarioData3;
extern s16 mstory2_RivalProcWarioData4[];
void mstory2_RivalIdleWario(void);
// Create the rival and run its steps.
void mstory2_RivalProcWario(void) {
    s16 chr[2];
    s32 mot[2];
    s32 two;
    s8 alt;
    s32 id;
    omObjData *obj;
    void *data;

    chr[0] = 4;
    chr[1] = 1;
    mot[0] = 0x61;
    mot[1] = 0x44;
    two = mstory2_SceneWarioData2 == 4;
    alt = two;
    obj = omAddObj(20, 20, 20, -1, NULL);
    mstory2_VoiceProcWarioData1[1].obj = obj;
    mstory2_VoiceProcWarioData1[1].state = 0;
    mstory2_VoiceProcWarioData1[1].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[1].unkC = 0;
    mstory2_VoiceProcWarioData1[1].unk10 = 0x1F;
    if (!two) {
        obj->model[1] = ModelRead3(0x500A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_SceneWarioData1);
    obj->model[3] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr[alt], 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr[alt], 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr[alt], 2));
    MotionRead(obj, 3, HuCharDataIdGet(chr[alt], 0x13));
    MotionRead(obj, 4, HuCharDataIdGet(chr[alt], 0x72));
    MotionRead(obj, 5, mot[alt] | 0x1D0000);
    MotionRead(obj, 6, HuCharDataIdGet(chr[alt], 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(chr[alt], 0x33));
    MotionRead(obj, 8, HuCharDataIdGet(chr[alt], 0x2F));
    if (mstory2_SceneWarioData2 == 4) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalProcWarioData3 = mstory2_RivalProcWarioData2;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalProcWarioData3.x, mstory2_RivalProcWarioData3.y, mstory2_RivalProcWarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalProcWarioData3.x, mstory2_RivalProcWarioData3.y - -5.0f, mstory2_RivalProcWarioData3.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xA4));
    mstory2_RivalProcWarioData4[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalProcWarioData1[alt]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalProcWarioData4[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalProcWarioData4[0], 0);
    mstory2_PlayerStepUpWarioData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalProcWarioData4[0], 0, mstory2_RivalProcWarioData1[alt]);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xA9));
    mstory2_RivalProcWarioData4[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerStepUpWarioData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalProcWarioData4[0], 0, mstory2_RivalProcWarioData1[alt]);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xAA));
    mstory2_RivalProcWarioData4[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpWarioData3, mstory2_RivalProcWarioData4[0]);
    omPrcSetDestructor(0, mstory2_RivalIdleWario);
    while (TRUE) {
        mstory2_VoiceProcWarioData1[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdleWario(void) {
}

void mstory2_PlayerStepUpWario(omObjData *obj);

// Jump and walk to the next place.
void mstory2_RivalStepUpWario(omObjData *obj) {
    mstory2_VoiceProcWarioData1[1].unkC = 1;
    mstory2_VoiceProcWarioData1[1].unk10 = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjJump(obj, 4.5f, 15);
    mstory2_VoiceProcWarioData1[1].unkC = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcWarioData1[1].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[0].func = mstory2_PlayerStepUpWario;
}

extern const Vec mstory2_RivalMoveAWarioData1;
// First move of the rival into place.
void mstory2_RivalMoveAWario(omObjData *obj) {
    Vec end = mstory2_RivalMoveAWarioData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpWarioData3, mstory2_RivalProcWarioData4[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpWarioData3, mstory2_RivalProcWarioData4[0]);
    mstory2_VoiceProcWarioData1[1].func = mstory2_IdleStepWario;
}

extern s32 mstory2_RivalMoveBWarioData1;
// Second move of the rival into place.
void mstory2_RivalMoveBWario(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBWarioData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_SceneWarioData3 + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_VoiceProcWarioData1[1].state = 10;
    while (TRUE) {
        if (mstory2_RivalMoveBWarioData1 == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_VoiceProcWarioData1[1].unkC = 1;
    mstory2_VoiceProcWarioData1[1].unk10 = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_VoiceProcWarioData1[1].unkC = 0;
    mstory2_VoiceProcWarioData1[0].func = mstory2_IdleStepWario;
}

// Play the reaction of the rival.
void mstory2_RivalReactWario(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
}

// Play the rival action and make the effect.
void mstory2_RivalActWario(omObjData *obj) {
    omObjData *other = mstory2_PlayerFaceRivalWarioData1;

    Hu3DMotionShiftSet(other->model[1], HmfModelData[other->motion[9]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalActWarioData1 = mstory2_IdleStepWario;
}

const Vec mstory2_PlayerMoveBWarioData1 = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveAWarioData1 = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumbleProcWarioData2;
extern const Vec mstory2_TumbleProcWarioData1;
void mstory2_TumbleIdleWario(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcWario(void) {
    static const char name[] = "c204n_0_DEF";
    omObjData *obj;
    void *data;

    obj = omAddObj(20, 20, 20, -1, NULL);
    mstory2_VoiceProcWarioData1[2].obj = obj;
    mstory2_VoiceProcWarioData1[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneWarioData1);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumbleProcWarioData2 = mstory2_TumbleProcWarioData1;
    Hu3DModelPosSet(obj->model[1], mstory2_TumbleProcWarioData2.x, mstory2_TumbleProcWarioData2.y, mstory2_TumbleProcWarioData2.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumbleProcWarioData2.x, -5.0f, mstory2_TumbleProcWarioData2.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_ScriptMainWarioData9[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, name);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_ScriptMainWarioData9[0], 1, 0);
    HmfAnimBankSet(mstory2_ScriptMainWarioData9[0], 0);
    mstory2_ScriptMainWarioData11 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_ScriptMainWarioData9[0], 0, name);
    data = DataRead(0xA0083);
    mstory2_ScriptMainWarioData9[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ScriptMainWarioData11 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_ScriptMainWarioData9[0], 0, name);
    data = DataRead(0xA0080);
    mstory2_ScriptMainWarioData9[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdleWario);
    mstory2_VoiceProcWarioData1[2].func = mstory2_IdleStepWario;
    while (TRUE) {
        mstory2_VoiceProcWarioData1[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdleWario(void) {
}

extern const Vec mstory2_TumbleMoveToWarioData1;
void mstory2_TumbleFaceRivalWario(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToWario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveToWarioData1;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[1].obj->motion[8]].unk02, 0, 10, 0);
    wait = 35;
    if (mstory2_SceneWarioData2 != 4) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_VoiceProcWarioData3), 0x60);
    mstory2_VoiceProcWarioData1[2].func = mstory2_TumbleFaceRivalWario;
    mstory2_VoiceProcWarioData1[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalWario(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalWarioData1);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendWario(omObjData *arg0) {
    while (TRUE) {
        s16 model = arg0->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[arg0->model[1]].pos.y = 100.0f;
    mstory2_TumbleDescendWarioData1 = mstory2_IdleStepWario;
}

extern const Vec mstory2_TumbleMoveAwayWarioData1;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayWario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveAwayWarioData1;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[1]);
    Hu3DMotionShiftSet(mstory2_VoiceProcWarioData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcWarioData1[2].obj->motion[0]].unk02, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_VoiceProcWarioData1[2].func = mstory2_IdleStepWario;
    mstory2_VoiceProcWarioData1[2].state = 1;
}

extern const Vec mstory2_TumbleSettleWarioData1;
// Put Tumble in place and keep it turned to the player.
void mstory2_TumbleSettleWario(omObjData *obj) {
    Vec pos = mstory2_TumbleSettleWarioData1;

    mstory2_ModelFaceSet(obj->model[1], mstory2_ScriptMainWarioData11, mstory2_ScriptMainWarioData9[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_VoiceProcWarioData1[2].obj, mstory2_VoiceProcWarioData1[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerWario(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_VoiceProcWarioData1[0].obj);
}

extern Vec mstory2_StarProcWarioData3;
extern const Vec mstory2_StarProcWarioData1;
void mstory2_StarIdleWario();

// Create the Millennium Star and run the steps.
void mstory2_StarProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory2_StarProcWarioData2.obj = obj;
    mstory2_StarProcWarioData2.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneWarioData1);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarProcWarioData3 = mstory2_StarProcWarioData1;
    Hu3DModelPosSet(obj->model[1], mstory2_StarProcWarioData3.x, mstory2_StarProcWarioData3.y, mstory2_StarProcWarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarProcWarioData3.x, -5.0f, mstory2_StarProcWarioData3.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdleWario);
    mstory2_StarProcWarioData2.func = mstory2_IdleStepWario;
    while (1) {
        mstory2_StarProcWarioData2.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdleWario(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatWario(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarProcWarioData2.obj;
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
        if (mstory2_ScriptMainWarioData12 != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalWario(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalWarioData1);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnAWario(omObjData *arg0) {
    Vec pos = mstory2_PlayerMoveBWarioData1;

    mstory2_ObjRotTo(arg0, &pos, 10);
    mstory2_StarTurnAWarioData1 = mstory2_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_SpotProcWarioData2;
extern Vec mstory2_SpotProcWarioData3;
extern const Vec mstory2_SpotProcWarioData1;
void mstory2_SpotKillWario();

// Create the stand model and its effect.
void mstory2_SpotProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x14, 0x14, -1, NULL);
    mstory2_SpotProcWarioData2.obj = obj;
    mstory2_SpotProcWarioData2.unk8 = 0;
    mstory2_SpotProcWarioData2.func = mstory2_IdleStepWario;
    obj->model[1] = ModelRead3(0x1D0003, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_SpotProcWarioData3 = mstory2_SpotProcWarioData1;
    Hu3DModelPosSet(obj->model[1], mstory2_SpotProcWarioData3.x, mstory2_SpotProcWarioData3.y, mstory2_SpotProcWarioData3.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, mstory2_SpotKillWario);
    while (1) {
        mstory2_SpotProcWarioData2.func(obj);
        HuPrcVSleep();
    }
}

// Destructor for the stand.
void mstory2_SpotKillWario(void) {
}

// Build a smooth path through a list of points.
struct UnkBufferHeader *mstory2_PathCreateSceneWario(Vec *pts, s16 flags) {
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
void mstory2_PathEvalSceneWario(struct UnkBufferHeader *sp, f32 t, Vec *out) {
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
void mstory2_PathFreeSceneWario(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the scene with Yoshi.
void mstory2_SceneYoshi(void) {

    mstory2_SceneYoshiData2 = GwStory.unk1;
    if (mstory2_SceneYoshiData2 == 3) {
        mstory2_SceneYoshiData3 = 1;
    } else {
        mstory2_SceneYoshiData3 = 3;
    }
    mstory2_MesWinCreate();
    mstory2_SceneYoshiData1 = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_SpotProcYoshi, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatYoshi, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcYoshi, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_SceneYoshiData1, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepYoshi(void) {
}

extern u8 mstory2_VoiceProcYoshiData2;
// Play the voices in time with the motions.
void mstory2_VoiceProcYoshi(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_VoiceProcYoshiData1[0].unkC == 1 && HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->model[1]].unk40 == 0.0f) {
            CharFXPlay(mstory2_VoiceProcYoshiData1[0].unk10, mstory2_VoiceProcYoshiData2);
        }
        if (mstory2_VoiceProcYoshiData1[1].unkC == 1 && HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->model[1]].unk40 == 0.0f) {
            se = CharFXPlay(mstory2_VoiceProcYoshiData1[1].unk10, mstory2_VoiceProcYoshiData3);
            z = HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->model[1]].pos.z;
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

// Run the scene script.
void mstory2_ScriptProcYoshi(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptProcYoshiData1.obj = obj;
    mstory2_ScriptProcYoshiData1.unk_08 = 0;
    mstory2_ScriptProcYoshiData1.func = mstory2_ScriptOpenYoshi;
    while (TRUE) {
        mstory2_ScriptProcYoshiData1.func(obj);
        HuPrcVSleep();
    }
}

const Vec mstory2_TumbleMoveToWarioData1 = { 0.0f, 167.0f, 0.0f };

const Vec mstory2_TumbleMoveAwayWarioData1 = { 0.0f, -135.0f, 0.0f };

const Vec mstory2_TumbleSettleWarioData1 = { 0.0f, -53.39f, 0.0f };
const Vec mstory2_MenuData11 = { -120.0f, 0.0f, 480.0f };

const Vec mstory2_RivalProcYoshiData2 = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleProcYoshiData1 = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarProcYoshiData1 = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_SpotProcYoshiData1 = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_MenuData12 = { 0.0f, 0.0f, 0.0f };

void mstory2_ScriptMainYoshi(void);

// First lines of the scene.
void mstory2_ScriptOpenYoshi(omObjData *obj) {
    MStoryVec4 pos = {
        { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    };

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[3].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_SceneYoshiData2 != 3) {
        mstory2_MesSayName(0x5A1F);
    } else {
        mstory2_MesSay(0x5B0F);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[3].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[2].obj, &pos.v[3], 10);
    mstory2_VoiceProcYoshiData1[5].func = mstory2_ScriptMainYoshi;
}

// Main part of the scene.
void mstory2_ScriptMainYoshi(void) {
    s16 j = 0;
    Vec pos;
    UnkBufferHeader *path[2];
    Vec v[6] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreateSceneWario(mstory2_ScriptMainYoshiData1, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[9]].unk02, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEvalSceneWario(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeSceneWario(path[0]);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerHoldItemYoshi;
    while (TRUE) {
        if (mstory2_VoiceProcYoshiData1[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (j++ == 30.0f) {
                j = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_VoiceProcYoshiData3), 0x50);
    HuPrcSleep(30);
    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[1].obj->model[2], 4, 0);
    mstory2_TransitionStart();
    HuPrcSleep(10);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerActAYoshi;
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleMoveToYoshi;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (j++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainYoshiData2[0].x = pos.x;
    mstory2_ScriptMainYoshiData2[0].y = pos.y;
    mstory2_ScriptMainYoshiData2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[3].obj, &mstory2_ScriptMainYoshiData3, 5);
    mstory2_VoiceProcYoshiData1[3].func = mstory2_StarFaceRivalYoshi;
    while (TRUE) {
        if (mstory2_VoiceProcYoshiData1[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_VoiceProcYoshiData1[1].unkC = 1;
    mstory2_VoiceProcYoshiData1[1].unk10 = 40;
    Hu3DMotionSpeedSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[10]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[2]].unk02, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_VoiceProcYoshiData1[1].obj, v, 180, 1);
    mstory2_VoiceProcYoshiData1[1].unkC = 0;
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[3]].unk02, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[1].obj, &mstory2_ScriptMainYoshiData4, 10);
    if (mstory2_SceneYoshiData2 != 3) {
        mstory2_ObjMoveToEx(mstory2_VoiceProcYoshiData1[2].obj, &v[3], 15, 0);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[1]].unk02, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[1].obj, &mstory2_ScriptMainYoshiData7, 10);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[0]].unk02, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[5]].unk02, 0, 10, 0);
        HuPrcSleep(10);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[2]].unk02, 0, 10, 2);
        mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[5]].unk02, 0, 10, 0);
        mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[0]].unk02, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[0]].unk02, 0, 10, 2);
        mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
        mstory2_ObjMoveTo(mstory2_VoiceProcYoshiData1[2].obj, &v[4], 8);
        mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[2].obj, &mstory2_ScriptMainYoshiData5, 10);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[1]].unk02, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[1].obj, &mstory2_ScriptMainYoshiData4, 5);
        Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[0]].unk02, 0, 10, 2);
        mstory2_VoiceProcYoshiData1[3].func = mstory2_IdleStepYoshi;
        mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
        mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[3].obj, &mstory2_ScriptMainYoshiData8, 5);
        mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[0].obj, &mstory2_ScriptMainYoshiData9, 5);
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A20);
        mstory2_MesWinHide();
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_VoiceProcYoshiData1[2].obj, &v[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[1]].unk02, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[1].obj, &mstory2_ScriptMainYoshiData7, 10);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[0]].unk02, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[5]].unk02, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[2]].unk02, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[5]].unk02, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[0]].unk02, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[0]].unk02, 0, 10, 2);
            mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
            mstory2_ObjMoveTo(mstory2_VoiceProcYoshiData1[2].obj, &v[4], 8);
            mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[2].obj, &mstory2_ScriptMainYoshiData5, 10);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[1]].unk02, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[1].obj, &mstory2_ScriptMainYoshiData4, 5);
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[0]].unk02, 0, 10, 2);
            mstory2_VoiceProcYoshiData1[3].func = mstory2_IdleStepYoshi;
            mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
            mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[3].obj, &mstory2_ScriptMainYoshiData8, 5);
            mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[0].obj, &mstory2_ScriptMainYoshiData9, 5);
            mstory2_MesWinShow();
            mstory2_VoiceProcYoshiData1[1].func = mstory2_RivalActYoshi;
            mstory2_MesSay(i + 0x5B10);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[8]].unk02, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[0].obj->model[1]);
        }
        mstory2_MotionEndWait(mstory2_VoiceProcYoshiData1[1].obj->model[1]);
    }
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[0].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[0].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[1].func = mstory2_RivalStepUpYoshi;
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleDescendYoshi;
    mstory2_VoiceProcYoshiData1[3].func = mstory2_StarTurnAYoshi;
    path[1] = mstory2_PathCreateSceneWario(mstory2_ScriptMainYoshiData2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEvalSceneWario(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeSceneWario(path[1]);
    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_VoiceProcYoshiData1[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_VoiceProcYoshiData1[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData11);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleFacePlayerYoshi;
    HuPrcSleep(10);
    mstory2_ObjMoveTo(mstory2_VoiceProcYoshiData1[2].obj, &v[5], 60);
    HuPrcSleep(30);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
    mstory2_ObjRotTo(mstory2_VoiceProcYoshiData1[2].obj, &mstory2_ScriptMainYoshiData6, 10);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_SceneYoshiData2 == 3 ? 0x5A21 : 0x5B12);
    mstory2_MesWinHide();
    HuPrcSleep(30);
    mstory2_ScriptMainYoshiData13 = 1;
    v[2].y = v[1].y = HmfModelData[mstory2_VoiceProcYoshiData1[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_VoiceProcYoshiData1[3].obj, &v[1], 3);
    HuAudFXPlay(0x217);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleMoveAwayYoshi;
    mstory2_VoiceProcYoshiData1[3].func = mstory2_StarTurnBYoshi;
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerMoveAYoshi;
    mstory2_VoiceProcYoshiData1[1].func = mstory2_RivalMoveAYoshi;
    HuAudFXPlayPlayerChecked(mstory2_SceneYoshiData2 + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_SceneYoshiData3 + 0x2AC, 1);
    mstory2_ScriptMainYoshiData13 = 0;
    mstory2_ObjMoveToEx(mstory2_VoiceProcYoshiData1[3].obj, &v[2], 5, 0);
    while (TRUE) {
        if (mstory2_VoiceProcYoshiData1[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[3].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_SceneYoshiData2 != 3 ? 0x5A22 : 0x5B13);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[3].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[3].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerMoveBYoshi;
    mstory2_VoiceProcYoshiData1[1].func = mstory2_RivalMoveBYoshi;
    while (TRUE) {
        if (mstory2_VoiceProcYoshiData1[0].state == 10 && mstory2_VoiceProcYoshiData1[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitSetA();
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[3].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[4].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[1].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[5].func = mstory2_IdleStepYoshi;
}

extern char *mstory2_PlayerProcYoshiData1[];
extern s16 mstory2_PlayerProcYoshiData2[3];
extern void (*mstory2_MenuData45)(omObjData *);
extern s16 mstory2_PlayerProcYoshiData3;
void mstory2_PlayerIdleYoshi(void);
// Create the player character and run its steps.
void mstory2_PlayerProcYoshi(void) {
    struct {
        s32 v[8][3];
    } tbl = { {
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
    mstory2_VoiceProcYoshiData1[0].obj = obj;
    mstory2_VoiceProcYoshiData1[0].state = 0;
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[0].unkC = 0;
    mstory2_VoiceProcYoshiData1[0].unk10 = 0x1F;
    obj->model[1] = ModelRead3(D_800A178C_main[mstory2_SceneYoshiData2][0] | D_800A178C_main[mstory2_SceneYoshiData2][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneYoshiData1);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_SceneYoshiData2, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_SceneYoshiData2, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_SceneYoshiData2, 2));
    MotionRead(obj, 3, tbl.v[mstory2_SceneYoshiData2][0] | 0x1D0000);
    MotionRead(obj, 4, tbl.v[mstory2_SceneYoshiData2][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_SceneYoshiData2, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_SceneYoshiData2, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_SceneYoshiData2, 0x33));
    MotionRead(obj, 8, tbl.v[mstory2_SceneYoshiData2][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_SceneYoshiData2, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_SceneYoshiData2, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_SceneYoshiData2 == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_SceneYoshiData2, 0xA4));
    mstory2_PlayerProcYoshiData2[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerProcYoshiData1[mstory2_SceneYoshiData2]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerProcYoshiData2[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerProcYoshiData2[0], 0);
    mstory2_PlayerProcYoshiData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerProcYoshiData2[0], 0, mstory2_PlayerProcYoshiData1[mstory2_SceneYoshiData2]);
    data = DataRead(HuCharDataIdGet(mstory2_SceneYoshiData2, 0xA9));
    mstory2_PlayerProcYoshiData2[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerProcYoshiData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerProcYoshiData2[0], 0, mstory2_PlayerProcYoshiData1[mstory2_SceneYoshiData2]);
    data = DataRead(HuCharDataIdGet(mstory2_SceneYoshiData2, 0xAA));
    mstory2_PlayerProcYoshiData2[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcYoshiData3, mstory2_PlayerProcYoshiData2[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdleYoshi);
    while (TRUE) {
        mstory2_VoiceProcYoshiData1[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdleYoshi(void) {
}

const char mstory2_MenuData14[] = "c301l_0_DEF";

const char mstory2_MenuData15[] = "c300l_0_DEF";

const char mstory2_MenuData16[] = "c005l_0_DEF";

const char mstory2_MenuData17[] = "c004l_0_DEF";

const char mstory2_MenuData18[] = "c003l_0_DEF";

const char mstory2_MenuData19[] = "c002l_0_DEF";

const char mstory2_MenuData20[] = "c001l_0_DEF";

const char mstory2_MenuData21[] = "c000l_0_DEF";

// Take out the item and show it.
void mstory2_PlayerHoldItemYoshi(omObjData *obj) {
    static const char hook[] = "item_hook";
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], hook);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(model);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[0].state = 1;
}

void mstory2_PlayerFaceRivalYoshi(s32);
// Play the next action of the player character.
void mstory2_PlayerActAYoshi(omObjData *obj) {
    s16 model = obj->model[1];
    f32 frame;

    Hu3DMotionCopy(model, obj->motion[4]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[3]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerFaceRivalYoshi;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalYoshi(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalYoshiData1);
}

extern s16 mstory2_PlayerStepUpYoshiData1;
extern s16 mstory2_PlayerStepUpYoshiData2;
extern s16 mstory2_PlayerStepUpYoshiData3;

// Jump and walk to the next places.
void mstory2_PlayerStepUpYoshi(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[0].unkC = 1;
    mstory2_VoiceProcYoshiData1[0].unk10 = 31;
    mstory2_ObjJump(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcYoshiData3, mstory2_PlayerStepUpYoshiData1);
    mstory2_ModelFaceSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], mstory2_PlayerStepUpYoshiData3, mstory2_PlayerStepUpYoshiData2);
    mstory2_VoiceProcYoshiData1[0].unkC = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[4]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
}

const Vec mstory2_PlayerMoveAYoshiData1 = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveAYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveAYoshiData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcYoshiData3, mstory2_PlayerProcYoshiData2[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerProcYoshiData3, mstory2_PlayerProcYoshiData2[0]);
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
}

extern s32 mstory2_PlayerMoveBYoshiData2;
void mstory2_TumbleSettleYoshi();
// Second move of the player into place.
void mstory2_PlayerMoveBYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBYoshiData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleSettleYoshi;
    HuAudFXPlayPlayerChecked(mstory2_SceneYoshiData2 + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_VoiceProcYoshiData1[0].state = 10;
    while (TRUE) {
        if (mstory2_PlayerMoveBYoshiData2 == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_VoiceProcYoshiData1[0].unkC = 1;
    mstory2_VoiceProcYoshiData1[0].unk10 = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_VoiceProcYoshiData1[0].unkC = 0;
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
}

extern char *mstory2_RivalProcYoshiData1[];
extern const Vec mstory2_RivalProcYoshiData2;
extern Vec mstory2_RivalProcYoshiData3;
extern s16 mstory2_RivalProcYoshiData4[];
void mstory2_RivalIdleYoshi(void);
// Create the rival and run its steps.
void mstory2_RivalProcYoshi(void) {
    s16 chr[2];
    s32 mot[2];
    s32 two;
    s8 alt;
    s32 id;
    omObjData *obj;
    void *data;

    chr[0] = 3;
    chr[1] = 1;
    mot[0] = 0x58;
    mot[1] = 0x44;
    two = mstory2_SceneYoshiData2 == 3;
    alt = two;
    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_VoiceProcYoshiData1[1].obj = obj;
    mstory2_VoiceProcYoshiData1[1].state = 0;
    mstory2_VoiceProcYoshiData1[1].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[1].unkC = 0;
    mstory2_VoiceProcYoshiData1[1].unk10 = 0x1F;
    if (!two) {
        obj->model[1] = ModelRead3(0x400A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_SceneYoshiData1);
    obj->model[3] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr[alt], 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr[alt], 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr[alt], 2));
    MotionRead(obj, 3, HuCharDataIdGet(chr[alt], 0x13));
    MotionRead(obj, 4, HuCharDataIdGet(chr[alt], 0x72));
    MotionRead(obj, 5, mot[alt] | 0x1D0000);
    MotionRead(obj, 6, HuCharDataIdGet(chr[alt], 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(chr[alt], 0x33));
    MotionRead(obj, 8, HuCharDataIdGet(chr[alt], 0x2F));
    if (mstory2_SceneYoshiData2 == 3) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalProcYoshiData3 = mstory2_RivalProcYoshiData2;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalProcYoshiData3.x, mstory2_RivalProcYoshiData3.y, mstory2_RivalProcYoshiData3.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalProcYoshiData3.x, mstory2_RivalProcYoshiData3.y - -5.0f, mstory2_RivalProcYoshiData3.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xA4));
    mstory2_RivalProcYoshiData4[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalProcYoshiData1[alt]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalProcYoshiData4[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalProcYoshiData4[0], 0);
    mstory2_PlayerStepUpYoshiData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalProcYoshiData4[0], 0, mstory2_RivalProcYoshiData1[alt]);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xA9));
    mstory2_RivalProcYoshiData4[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerStepUpYoshiData3 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalProcYoshiData4[0], 0, mstory2_RivalProcYoshiData1[alt]);
    data = DataRead(HuCharDataIdGet(chr[alt], 0xAA));
    mstory2_RivalProcYoshiData4[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpYoshiData3, mstory2_RivalProcYoshiData4[0]);
    omPrcSetDestructor(0, mstory2_RivalIdleYoshi);
    while (TRUE) {
        mstory2_VoiceProcYoshiData1[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdleYoshi(void) {
}

void mstory2_PlayerStepUpYoshi(omObjData *obj);

// Jump and walk to the next place.
void mstory2_RivalStepUpYoshi(omObjData *obj) {
    mstory2_VoiceProcYoshiData1[1].unkC = 1;
    mstory2_VoiceProcYoshiData1[1].unk10 = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjJump(obj, 4.5f, 15);
    mstory2_VoiceProcYoshiData1[1].unkC = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcYoshiData1[1].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[0].func = mstory2_PlayerStepUpYoshi;
}

extern const Vec mstory2_RivalMoveAYoshiData1;
// First move of the rival into place.
void mstory2_RivalMoveAYoshi(omObjData *obj) {
    Vec end = mstory2_RivalMoveAYoshiData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpYoshiData3, mstory2_RivalProcYoshiData4[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerStepUpYoshiData3, mstory2_RivalProcYoshiData4[0]);
    mstory2_VoiceProcYoshiData1[1].func = mstory2_IdleStepYoshi;
}

extern s32 mstory2_RivalMoveBYoshiData1;
// Second move of the rival into place.
void mstory2_RivalMoveBYoshi(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBYoshiData1;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_SceneYoshiData3 + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_VoiceProcYoshiData1[1].state = 10;
    while (TRUE) {
        if (mstory2_RivalMoveBYoshiData1 == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_VoiceProcYoshiData1[1].unkC = 1;
    mstory2_VoiceProcYoshiData1[1].unk10 = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_VoiceProcYoshiData1[1].unkC = 0;
    mstory2_VoiceProcYoshiData1[0].func = mstory2_IdleStepYoshi;
}

// Play the rival action and make the effect.
void mstory2_RivalActYoshi(omObjData *obj) {
    omObjData *other = mstory2_PlayerFaceRivalYoshiData1;

    Hu3DMotionShiftSet(other->model[1], HmfModelData[other->motion[9]].unk02, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalActYoshiData1 = mstory2_IdleStepYoshi;
}

const Vec mstory2_PlayerMoveBYoshiData1 = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveAYoshiData1 = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumbleProcYoshiData2;
extern const Vec mstory2_TumbleProcYoshiData1;
void mstory2_TumbleIdleYoshi(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcYoshi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_VoiceProcYoshiData1[2].obj = obj;
    mstory2_VoiceProcYoshiData1[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneYoshiData1);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumbleProcYoshiData2 = mstory2_TumbleProcYoshiData1;
    Hu3DModelPosSet(obj->model[1], mstory2_TumbleProcYoshiData2.x, mstory2_TumbleProcYoshiData2.y, mstory2_TumbleProcYoshiData2.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumbleProcYoshiData2.x, -5.0f, mstory2_TumbleProcYoshiData2.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_ScriptMainYoshiData10[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_ScriptMainYoshiData10[0], 1, 0);
    HmfAnimBankSet(mstory2_ScriptMainYoshiData10[0], 0);
    mstory2_ScriptMainYoshiData12 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_ScriptMainYoshiData10[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0083);
    mstory2_ScriptMainYoshiData10[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ScriptMainYoshiData12 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_ScriptMainYoshiData10[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0080);
    mstory2_ScriptMainYoshiData10[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdleYoshi);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
    while (TRUE) {
        mstory2_VoiceProcYoshiData1[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdleYoshi(void) {
}

extern const Vec mstory2_TumbleMoveToYoshiData1;
void mstory2_TumbleFaceRivalYoshi(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToYoshi(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveToYoshiData1;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[0]);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[1].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[1].obj->motion[8]].unk02, 0, 10, 0);
    wait = 35;
    if (mstory2_SceneYoshiData2 != 3) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_VoiceProcYoshiData3), 0x60);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_TumbleFaceRivalYoshi;
    mstory2_VoiceProcYoshiData1[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalYoshi(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalYoshiData1);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendYoshi(omObjData *arg0) {
    while (TRUE) {
        s16 model = arg0->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[arg0->model[1]].pos.y = 100.0f;
    mstory2_TumbleDescendYoshiData1 = mstory2_IdleStepYoshi;
}

extern const Vec mstory2_TumbleMoveAwayYoshiData1;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayYoshi(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveAwayYoshiData1;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[1]);
    Hu3DMotionShiftSet(mstory2_VoiceProcYoshiData1[2].obj->model[1], HmfModelData[mstory2_VoiceProcYoshiData1[2].obj->motion[0]].unk02, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_VoiceProcYoshiData1[2].func = mstory2_IdleStepYoshi;
    mstory2_VoiceProcYoshiData1[2].state = 1;
}

extern const Vec mstory2_TumbleSettleYoshiData1;
// Put Tumble in place and keep it turned to the player.
void mstory2_TumbleSettleYoshi(omObjData *obj) {
    Vec pos = mstory2_TumbleSettleYoshiData1;

    mstory2_ModelFaceSet(obj->model[1], mstory2_ScriptMainYoshiData12, mstory2_ScriptMainYoshiData10[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_VoiceProcYoshiData1[2].obj, mstory2_VoiceProcYoshiData1[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerYoshi(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_VoiceProcYoshiData1[0].obj);
}

extern Vec mstory2_StarProcYoshiData3;
extern const Vec mstory2_StarProcYoshiData1;
void mstory2_StarIdleYoshi();

// Create the Millennium Star and run the steps.
void mstory2_StarProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StarProcYoshiData2.obj = obj;
    mstory2_StarProcYoshiData2.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneYoshiData1);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarProcYoshiData3 = mstory2_StarProcYoshiData1;
    Hu3DModelPosSet(obj->model[1], mstory2_StarProcYoshiData3.x, mstory2_StarProcYoshiData3.y, mstory2_StarProcYoshiData3.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarProcYoshiData3.x, -5.0f, mstory2_StarProcYoshiData3.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdleYoshi);
    mstory2_StarProcYoshiData2.func = mstory2_IdleStepYoshi;
    while (1) {
        mstory2_StarProcYoshiData2.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdleYoshi(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatYoshi(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarProcYoshiData2.obj;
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
        if (mstory2_ScriptMainYoshiData13 != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalYoshi(s32 arg0) {
    mstory2_ObjFace(arg0, mstory2_PlayerFaceRivalYoshiData1);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnAYoshi(omObjData *arg0) {
    Vec pos = mstory2_PlayerMoveBYoshiData1;

    mstory2_ObjRotTo(arg0, &pos, 10);
    mstory2_StarTurnAYoshiData1 = mstory2_IdleStepYoshi;
}

// Turn the Millennium Star for the other ending.
void mstory2_StarTurnBYoshi(void) {
    Vec pos = mstory2_StarTurnBYoshiData1;

    mstory2_ObjRotTo(mstory2_StarTurnBYoshiData2.obj, &pos, 10);
    mstory2_StarTurnBYoshiData2.func = mstory2_IdleStepYoshi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_SpotProcYoshiData2;
extern Vec mstory2_SpotProcYoshiData3;
extern const Vec mstory2_SpotProcYoshiData1;
void mstory2_SpotKillYoshi();

// Create the stand model and its effect.
void mstory2_SpotProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_SpotProcYoshiData2.obj = obj;
    mstory2_SpotProcYoshiData2.unk8 = 0;
    mstory2_SpotProcYoshiData2.func = mstory2_IdleStepYoshi;
    obj->model[1] = ModelRead3(0x1D0004, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_SpotProcYoshiData3 = mstory2_SpotProcYoshiData1;
    Hu3DModelPosSet(obj->model[1], mstory2_SpotProcYoshiData3.x, mstory2_SpotProcYoshiData3.y, mstory2_SpotProcYoshiData3.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, &mstory2_SpotKillYoshi);
    while (1) {
        mstory2_SpotProcYoshiData2.func(obj);
        HuPrcVSleep();
    }
}

// Destructor for the stand.
void mstory2_SpotKillYoshi(void) {
}

const Vec mstory2_TumbleMoveToYoshiData1 = { 0.0f, 167.0f, 0.0f };

const Vec mstory2_TumbleMoveAwayYoshiData1 = { 0.0f, -135.0f, 0.0f };

const Vec mstory2_TumbleSettleYoshiData1 = { 0.0f, -53.39f, 0.0f };

const Vec mstory2_StarTurnBYoshiData1 = { 0.0f, -53.390015f, 0.0f };
const Vec mstory2_MenuData22 = { -120.0f, 0.0f, 480.0f };
