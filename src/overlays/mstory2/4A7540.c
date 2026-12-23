#include "common.h"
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
extern MStoryVec4 mstory2_ScriptOpenWarioRots;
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
extern Vec mstory2_PlayerMoveBWarioDest;
extern void (*mstory2_StarStepFuncWario)(void);
void mstory2_IdleStepWario(void);
extern Vec mstory2_PlayerMoveBYoshiDest;
extern void (*mstory2_StarStepFuncYoshi)(void);
void mstory2_IdleStepYoshi(void);
extern const Vec mstory2_PlayerMoveBDKDest;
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
extern Vec mstory2_StarTurnBYoshiPos;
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
extern u8 mstory2_RivalVoiceChrWario;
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
void mstory2_PlayerFaceRivalWario(s32);
extern s16 mstory2_PlayerFaceAnimIdWario;
extern s16 mstory2_RivalFaceAnimIdWario;
extern s16 mstory2_RivalFaceSlotWario;
extern Vec mstory2_PlayerMoveAWarioDest;
extern s32 mstory2_RivalStateWario;
void mstory2_TumbleSettleWario();
extern char *mstory2_RivalFaceNamesWario[];
extern Vec mstory2_RivalStartPosWario;
extern Vec mstory2_RivalPosWario;
extern s16 mstory2_RivalFaceAnimWario[];
void mstory2_RivalIdleWario(void);
void mstory2_PlayerStepUpWario(omObjData *obj);
extern Vec mstory2_RivalMoveAWarioDest;
extern s32 mstory2_PlayerStateWario;
extern Vec mstory2_TumblePosWario;
extern Vec mstory2_TumbleStartPosWario;
void mstory2_TumbleIdleWario(void);
extern Vec mstory2_TumbleMoveToWarioDest;
void mstory2_TumbleFaceRivalWario(s32);
extern Vec mstory2_TumbleMoveAwayWarioDest;
extern Vec mstory2_TumbleSettleWarioPos;
extern Vec mstory2_StarPosWario;
extern Vec mstory2_StarStartPosWario;
void mstory2_StarIdleWario();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorWario;
extern Vec mstory2_StampPosWario;
extern Vec mstory2_StampStartPosWario;
void mstory2_StampKillWario();
extern u8 mstory2_PlayerVoiceChrYoshi;
extern MStoryVec4 D_8011C090_mstory2;
void mstory2_ScriptMainYoshi(void);
extern char *mstory2_PlayerFaceNamesYoshi[];
extern s16 mstory2_PlayerFaceAnimYoshi[3];
extern void (*mstory2_PlayerStepFuncYoshi)(omObjData *);
extern s16 mstory2_PlayerFaceSlotYoshi;
void mstory2_PlayerIdleYoshi(void);
void mstory2_PlayerFaceRivalYoshi(s32);
extern s16 mstory2_PlayerFaceAnimIdYoshi;
extern s16 mstory2_RivalFaceAnimIdYoshi;
extern s16 mstory2_RivalFaceSlotYoshi;
extern Vec mstory2_PlayerMoveAYoshiDest;
extern s32 mstory2_RivalStateYoshi;
void mstory2_TumbleSettleYoshi();
extern char *mstory2_RivalFaceNamesYoshi[];
extern Vec mstory2_RivalStartPosYoshi;
extern Vec mstory2_RivalPosYoshi;
extern s16 mstory2_RivalFaceAnimYoshi[];
void mstory2_RivalIdleYoshi(void);
void mstory2_PlayerStepUpYoshi(omObjData *obj);
extern Vec mstory2_RivalMoveAYoshiDest;
extern s32 mstory2_PlayerStateYoshi;
extern Vec mstory2_TumblePosYoshi;
extern Vec mstory2_TumbleStartPosYoshi;
void mstory2_TumbleIdleYoshi(void);
extern Vec mstory2_TumbleMoveToYoshiDest;
void mstory2_TumbleFaceRivalYoshi(s32);
extern Vec mstory2_TumbleMoveAwayYoshiDest;
extern Vec mstory2_TumbleSettleYoshiPos;
extern Vec mstory2_StarPosYoshi;
extern Vec mstory2_StarStartPosYoshi;
void mstory2_StarIdleYoshi();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorYoshi;
extern Vec mstory2_StampPosYoshi;
extern Vec mstory2_StampStartPosYoshi;
void mstory2_StampKillYoshi();

// Build the data for a smooth path through a list of points.
struct UnkBufferHeader *mstory2_PathCreateDK(Vec *pts, s16 flags) {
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
void mstory2_PathEvalDK(struct UnkBufferHeader *sp, f32 t, Vec *out) {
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
void mstory2_PathFreeDK(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the scene with DK.
void mstory2_SceneDK(void) {

    mstory2_PlayerChrDK = GwStory.chr;
    if (mstory2_PlayerChrDK == 5) {
        mstory2_RivalChrDK = 1;
    } else {
        mstory2_RivalChrDK = 5;
    }
    mstory2_MesWinCreate();
    mstory2_ModelRootDK = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_PlayerProcDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_RivalProcDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_TumbleProcDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarProcDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StampProcDK, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_ScriptProcDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_StarFloatDK, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_VoiceProcDK, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory2_ModelRootDK, 4, 4);
}

// Step that does nothing.
void mstory2_IdleStepDK(void) {
}

extern u8 mstory2_PlayerVoiceChrDK;
// Process: repeat the player's and the rival's voice whenever their motion starts over. The
// rival's is quieter the farther back it is.
void mstory2_VoiceProcDK(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory2_ActorsDK[0].voiceOn == 1 && HmfModelData[mstory2_ActorsDK[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory2_ActorsDK[0].voiceSe, mstory2_PlayerVoiceChrDK);
        }
        if (mstory2_ActorsDK[1].voiceOn == 1 && HmfModelData[mstory2_ActorsDK[1].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory2_ActorsDK[1].voiceSe, mstory2_RivalVoiceChrDK);
            z = HmfModelData[mstory2_ActorsDK[1].obj->model[1]].pos.z;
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
void mstory2_ScriptProcDK(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory2_ScriptActorDK.obj = obj;
    mstory2_ScriptActorDK.unk_08 = 0;
    mstory2_ScriptActorDK.func = mstory2_ScriptOpenDK;
    while (TRUE) {
        mstory2_ScriptActorDK.func(obj);
        HuPrcVSleep();
    }
}

const Vec mstory2_RivalStartPosDK = { 608.1f, -85.8f, -1390.3f };

const Vec mstory2_TumbleStartPosDK = { 238.0f, 100.0f, 214.0f };

const Vec mstory2_StarStartPosDK = { 0.0f, 200.0f, 150.0f };

const Vec mstory2_StampStartPosDK = { 0.0f, 200.0f, 100.0f };
const Vec mstory2_UnusedVecDK = { 0.0f, 0.0f, 0.0f };

void mstory2_ScriptMainDK(void);

// The Millennium Star's first lines, then hand over to the main part.
void mstory2_ScriptOpenDK(omObjData *obj) {
    MStoryVec4 pos = {
        { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    };

    HuPrcSleep(40);
    mstory2_ObjRotTo(mstory2_ActorsDK[3].obj, &pos.v[0], 10);
    mstory2_ObjRotTo(mstory2_ActorsDK[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory2_ActorsDK[3].obj->model[1], HmfModelData[mstory2_ActorsDK[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    if (mstory2_PlayerChrDK != 5) {
        mstory2_MesSayName(0x5A2D);
    } else {
        mstory2_MesSay(0x5B1E);
    }
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsDK[3].obj->model[1], HmfModelData[mstory2_ActorsDK[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsDK[3].obj, &pos.v[2], 10);
    mstory2_ObjRotTo(mstory2_ActorsDK[2].obj, &pos.v[3], 10);
    mstory2_ActorsDK[5].func = mstory2_ScriptMainDK;
}

// The main part of the scene: the new stamp flies in, the player takes out the card, the rival
// comes through the door and speaks, and everyone moves to their places before the match.
void mstory2_ScriptMainDK(void) {
    s16 frames = 0;
    Vec pos;
    struct UnkBufferHeader *path[2];
    f32 spots[6][3] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory2_ActorsDK[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsDK[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory2_ActorsDK[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory2_PathCreateDK(mstory2_ScriptMainDKPathPoints, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[9]].motionNo, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory2_PathEvalDK(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsDK[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsDK[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeDK(path[0]);
    mstory2_ActorsDK[0].func = mstory2_PlayerHoldCardDK;
    while (TRUE) {
        if (mstory2_ActorsDK[0].state == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory2_ActorsDK[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory2_ActorsDK[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (frames++ == 30.0f) {
                frames = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory2_RivalVoiceChrDK), 0x50);
    HuPrcSleep(30);
    Hu3DModelAttrChange(mstory2_ActorsDK[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory2_ActorsDK[1].obj->model[2], 4, 0);
    mstory2_DoorOpen();
    HuPrcSleep(10);
    mstory2_ActorsDK[0].func = mstory2_PlayerActADK;
    mstory2_ActorsDK[2].func = mstory2_TumbleMoveToDK;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory2_ActorsDK[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsDK[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (frames++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ScriptMainDKPathPoints2[0].x = pos.x;
    mstory2_ScriptMainDKPathPoints2[0].y = pos.y;
    mstory2_ScriptMainDKPathPoints2[0].z = pos.z;
    mstory2_ObjRotTo(mstory2_ActorsDK[3].obj, &mstory2_Rot1, 5);
    mstory2_ActorsDK[3].func = mstory2_StarFaceRivalDK;
    while (TRUE) {
        if (mstory2_ActorsDK[2].state == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
    HuPrcSleep(30);
    mstory2_ActorsDK[1].voiceOn = 1;
    mstory2_ActorsDK[1].voiceSe = 40;
    Hu3DMotionSpeedSet(mstory2_ActorsDK[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[10]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[2]].motionNo, 0, 10, 2);
    mstory2_ObjMoveArc(mstory2_ActorsDK[1].obj, (Vec *)spots, 180, 1);
    mstory2_ActorsDK[1].voiceOn = 0;
    Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory2_ActorsDK[0].obj->model[1], 1.0f);
    mstory2_ModelFaceSet(mstory2_ActorsDK[2].obj->model[1], mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[0]);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(60);
    mstory2_ModelFaceSet(mstory2_ActorsDK[2].obj->model[1], mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[0]);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(mstory2_ActorsDK[1].obj, &mstory2_Rot2, 10);
    if (mstory2_PlayerChrDK != 5) {
        mstory2_ObjMoveToEx(mstory2_ActorsDK[2].obj, (Vec *)spots[3], 15, 0);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsDK[1].obj, &mstory2_Rot5, 10);
        Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[5]].motionNo, 0, 10, 0);
        HuPrcSleep(10);
        Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[2]].motionNo, 0, 10, 2);
        mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[5]].motionNo, 0, 10, 0);
        mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
        mstory2_ObjMoveTo(mstory2_ActorsDK[2].obj, (Vec *)spots[4], 8);
        mstory2_ObjRotTo(mstory2_ActorsDK[2].obj, &mstory2_Rot3, 10);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory2_ObjRotTo(mstory2_ActorsDK[1].obj, &mstory2_Rot2, 5);
        Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[0]].motionNo, 0, 10, 2);
        mstory2_ActorsDK[3].func = mstory2_IdleStepDK;
        mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
        mstory2_ObjRotTo(mstory2_ActorsDK[3].obj, &mstory2_Rot6, 5);
        mstory2_ObjRotTo(mstory2_ActorsDK[0].obj, &mstory2_Rot7, 5);
        mstory2_MesWinShow();
        mstory2_MesSay(0x5A2E);
        mstory2_MesWinHide();
    } else {
        for (i = 0; i < 2; i++) {
            mstory2_ObjMoveToEx(mstory2_ActorsDK[2].obj, (Vec *)spots[3], 15, 0);
            Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsDK[1].obj, &mstory2_Rot5, 10);
            Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[5]].motionNo, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[2]].motionNo, 0, 10, 2);
            mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[5]].motionNo, 0, 10, 0);
                mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
            mstory2_ObjMoveTo(mstory2_ActorsDK[2].obj, (Vec *)spots[4], 8);
            mstory2_ObjRotTo(mstory2_ActorsDK[2].obj, &mstory2_Rot3, 10);
            Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory2_ObjRotTo(mstory2_ActorsDK[1].obj, &mstory2_Rot2, 5);
            Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[0]].motionNo, 0, 10, 2);
            mstory2_ActorsDK[3].func = mstory2_IdleStepDK;
            mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
            mstory2_ObjRotTo(mstory2_ActorsDK[3].obj, &mstory2_Rot6, 5);
            mstory2_ObjRotTo(mstory2_ActorsDK[0].obj, &mstory2_Rot7, 5);
            mstory2_MesWinShow();
            mstory2_ActorsDK[1].func = mstory2_RivalActDK;
            mstory2_MesSay(i + 0x5B1F);
            mstory2_MesWinHide();
            Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[8]].motionNo, 0, 10, 0);
            mstory2_MotionEndWait(mstory2_ActorsDK[0].obj->model[1]);
        }
        mstory2_MotionEndWait(mstory2_ActorsDK[1].obj->model[1]);
    }
    Hu3DMotionShiftSet(mstory2_ActorsDK[0].obj->model[1], HmfModelData[mstory2_ActorsDK[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[1].func = mstory2_RivalStepUpDK;
    mstory2_ActorsDK[2].func = mstory2_TumbleDescendDK;
    mstory2_ActorsDK[3].func = mstory2_StarTurnADK;
    path[1] = mstory2_PathCreateDK(mstory2_ScriptMainDKPathPoints2, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory2_PathEvalDK(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory2_ActorsDK[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory2_ActorsDK[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory2_PathFreeDK(path[1]);
    Hu3DModelAttrChange(mstory2_ActorsDK[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory2_ActorsDK[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory2_ActorsDK[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory2_ModelFaceSet(mstory2_ActorsDK[2].obj->model[1], mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimIdDK);
    Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[2].func = mstory2_TumbleFacePlayerDK;
    HuPrcSleep(10);
    mstory2_ObjMoveTo(mstory2_ActorsDK[2].obj, (Vec *)spots[5], 60);
    HuPrcSleep(30);
    mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
    mstory2_ObjRotTo(mstory2_ActorsDK[2].obj, &mstory2_Rot4, 10);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrDK == 5 ? 0x5A2F : 0x5B21);
    mstory2_MesWinHide();
    HuPrcSleep(30);
    mstory2_StarFloatStopFDK = 1;
    spots[2][1] = spots[1][1] = HmfModelData[mstory2_ActorsDK[3].obj->model[1]].pos.y;
    mstory2_ObjMoveTo(mstory2_ActorsDK[3].obj, (Vec *)spots[1], 3);
    HuAudFXPlay(0x217);
    mstory2_ActorsDK[2].func = mstory2_TumbleMoveAwayDK;
    mstory2_ActorsDK[3].func = mstory2_StarTurnBDK;
    mstory2_ActorsDK[0].func = mstory2_PlayerMoveADK;
    mstory2_ActorsDK[1].func = mstory2_RivalMoveADK;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrDK + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrDK + 0x2AC, 1);
    mstory2_StarFloatStopFDK = 0;
    mstory2_ObjMoveToEx(mstory2_ActorsDK[3].obj, (Vec *)spots[2], 5, 0);
    while (TRUE) {
        if (mstory2_ActorsDK[2].state == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory2_ActorsDK[3].obj->model[1], HmfModelData[mstory2_ActorsDK[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(mstory2_PlayerChrDK != 5 ? 0x5A30 : 0x5B22);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_ActorsDK[3].obj->model[1], HmfModelData[mstory2_ActorsDK[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[0].func = mstory2_PlayerMoveBDK;
    mstory2_ActorsDK[1].func = mstory2_RivalMoveBDK;
    while (TRUE) {
        if (mstory2_ActorsDK[0].state == 10 && mstory2_ActorsDK[1].state == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory2_ExitRequest();
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[3].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[4].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[1].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[5].func = mstory2_IdleStepDK;
}

extern char *mstory2_PlayerFaceNamesDK[];
extern s16 mstory2_PlayerFaceAnimDK[3];
extern void (*mstory2_PlayerStepFuncDK)(omObjData *);
extern s16 mstory2_PlayerFaceSlotDK;
void mstory2_PlayerIdleDK(void);
// Create the player character and run its steps.
void mstory2_PlayerProcDK(void) {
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
    mstory2_ActorsDK[0].obj = obj;
    mstory2_ActorsDK[0].state = 0;
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[0].voiceOn = 0;
    mstory2_ActorsDK[0].voiceSe = 0x1F;
    obj->model[1] = ModelRead3(CharModelFileTbl[mstory2_PlayerChrDK][0] | CharModelFileTbl[mstory2_PlayerChrDK][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootDK);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory2_PlayerChrDK, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory2_PlayerChrDK, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory2_PlayerChrDK, 2));
    MotionRead(obj, 3, motions.v[mstory2_PlayerChrDK][0] | 0x1D0000);
    MotionRead(obj, 4, motions.v[mstory2_PlayerChrDK][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory2_PlayerChrDK, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory2_PlayerChrDK, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory2_PlayerChrDK, 0x33));
    MotionRead(obj, 8, motions.v[mstory2_PlayerChrDK][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory2_PlayerChrDK, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory2_PlayerChrDK, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory2_PlayerChrDK == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrDK, 0xA4));
    mstory2_PlayerFaceAnimDK[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_PlayerFaceNamesDK[mstory2_PlayerChrDK]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_PlayerFaceAnimDK[0], 1, 0);
    HmfAnimBankSet(mstory2_PlayerFaceAnimDK[0], 0);
    mstory2_PlayerFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimDK[0], 0, mstory2_PlayerFaceNamesDK[mstory2_PlayerChrDK]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrDK, 0xA9));
    mstory2_PlayerFaceAnimDK[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_PlayerFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_PlayerFaceAnimDK[0], 0, mstory2_PlayerFaceNamesDK[mstory2_PlayerChrDK]);
    data = DataRead(HuCharDataIdGet(mstory2_PlayerChrDK, 0xAA));
    mstory2_PlayerFaceAnimDK[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotDK, mstory2_PlayerFaceAnimDK[0]);
    omPrcSetDestructor(0, mstory2_PlayerIdleDK);
    while (TRUE) {
        mstory2_ActorsDK[0].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_PlayerIdleDK(void) {
}

const char mstory2_FaceNameDaisyDK[] = "c301l_0_DEF";

const char mstory2_FaceNameWaluigiDK[] = "c300l_0_DEF";

const char mstory2_FaceNameDkDK[] = "c005l_0_DEF";

const char mstory2_FaceNameWarioDK[] = "c004l_0_DEF";

const char mstory2_FaceNameYoshiDK[] = "c003l_0_DEF";

const char mstory2_FaceNamePeachDK[] = "c002l_0_DEF";

const char mstory2_FaceNameLuigiDK[] = "c001l_0_DEF";

const char mstory2_FaceNameMarioDK[] = "c000l_0_DEF";

// Take out the stamp card and show it.
void mstory2_PlayerHoldCardDK(omObjData *obj) {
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
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[0].state = 1;
}

void mstory2_PlayerFaceRivalDK(s32);
// Play the next action of the player character.
void mstory2_PlayerActADK(omObjData *obj) {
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
    mstory2_ActorsDK[0].func = mstory2_PlayerFaceRivalDK;
}

// Keep the player turned to the rival.
void mstory2_PlayerFaceRivalDK(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjDK);
}

extern s16 mstory2_PlayerFaceAnimIdDK;
extern s16 mstory2_RivalFaceAnimIdDK;
extern s16 mstory2_RivalFaceSlotDK;

// Step forward, change the player's and the rival's faces, and play a motion on each.
void mstory2_PlayerStepUpDK(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[0].voiceOn = 1;
    mstory2_ActorsDK[0].voiceSe = 31;
    mstory2_ObjStepForward(obj, 3.5f, 15);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotDK, mstory2_PlayerFaceAnimIdDK);
    mstory2_ModelFaceSet(mstory2_ActorsDK[1].obj->model[1], mstory2_RivalFaceSlotDK, mstory2_RivalFaceAnimIdDK);
    mstory2_ActorsDK[0].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[4]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
}

const Vec mstory2_PlayerMoveADKDest = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory2_PlayerMoveADK(omObjData *obj) {
    Vec end = mstory2_PlayerMoveADKDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotDK, mstory2_PlayerFaceAnimDK[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_PlayerFaceSlotDK, mstory2_PlayerFaceAnimDK[0]);
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
}

extern s32 mstory2_RivalStateDK;
void mstory2_TumbleSettleDK();
// Second move of the player into place.
void mstory2_PlayerMoveBDK(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBDKDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsDK[2].func = mstory2_TumbleSettleDK;
    HuAudFXPlayPlayerChecked(mstory2_PlayerChrDK + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsDK[0].state = 10;
    while (TRUE) {
        if (mstory2_RivalStateDK == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsDK[0].voiceOn = 1;
    mstory2_ActorsDK[0].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsDK[0].voiceOn = 0;
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
}

extern char *mstory2_RivalFaceNamesDK[];
extern const Vec mstory2_RivalStartPosDK;
extern Vec mstory2_RivalPosDK;
extern s16 mstory2_RivalFaceAnimDK[];
void mstory2_RivalIdleDK(void);

// Create the rival and run its steps.
void mstory2_RivalProcDK(void) {
    s16 rivalChrs[2];
    s32 standInMotions[2];
    s32 isStandIn;
    s8 who;
    omObjData *obj;
    void *data;

    rivalChrs[0] = 5;
    rivalChrs[1] = 1;
    standInMotions[0] = 0x6B;
    standInMotions[1] = 0x44;
    isStandIn = mstory2_PlayerChrDK == 5;
    who = isStandIn;
    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsDK[1].obj = obj;
    mstory2_ActorsDK[1].state = 0;
    mstory2_ActorsDK[1].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[1].voiceOn = 0;
    mstory2_ActorsDK[1].voiceSe = 0x1F;
    if (!isStandIn) {
        obj->model[1] = ModelRead3(0x600A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootDK);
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
    if (mstory2_PlayerChrDK == 5) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_RivalPosDK = mstory2_RivalStartPosDK;
    Hu3DModelPosSet(obj->model[1], mstory2_RivalPosDK.x, mstory2_RivalPosDK.y, mstory2_RivalPosDK.z);
    Hu3DModelPosSet(obj->model[2], mstory2_RivalPosDK.x, mstory2_RivalPosDK.y - 0.5f, mstory2_RivalPosDK.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    if ((s16)mstory2_RivalChrDK == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA4));
    mstory2_RivalFaceAnimDK[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_RivalFaceNamesDK[who]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_RivalFaceAnimDK[0], 1, 0);
    HmfAnimBankSet(mstory2_RivalFaceAnimDK[0], 0);
    mstory2_RivalFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimDK[0], 0, mstory2_RivalFaceNamesDK[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA9));
    mstory2_RivalFaceAnimDK[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_RivalFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_RivalFaceAnimDK[0], 0, mstory2_RivalFaceNamesDK[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xAA));
    mstory2_RivalFaceAnimDK[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotDK, mstory2_RivalFaceAnimDK[0]);
    omPrcSetDestructor(0, mstory2_RivalIdleDK);
    while (TRUE) {
        mstory2_ActorsDK[1].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_RivalIdleDK(void) {
}

void mstory2_PlayerStepUpDK(omObjData *obj);

// Step forward, then start the player's step forward.
void mstory2_RivalStepUpDK(omObjData *obj) {
    mstory2_ActorsDK[1].voiceOn = 1;
    mstory2_ActorsDK[1].voiceSe = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjStepForward(obj, 4.5f, 15);
    mstory2_ActorsDK[1].voiceOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ActorsDK[1].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[0].func = mstory2_PlayerStepUpDK;
}

extern const Vec mstory2_RivalMoveADKDest;
// First move of the rival into place.
void mstory2_RivalMoveADK(omObjData *obj) {
    Vec end = mstory2_RivalMoveADKDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotDK, mstory2_RivalFaceAnimDK[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory2_ObjMoveTo(obj, &start, 10);
    mstory2_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory2_ModelFaceSet(obj->model[1], mstory2_RivalFaceSlotDK, mstory2_RivalFaceAnimDK[0]);
    mstory2_ActorsDK[1].func = mstory2_IdleStepDK;
}

extern s32 mstory2_PlayerStateDK;
// Second move of the rival into place.
void mstory2_RivalMoveBDK(omObjData *obj) {
    Vec end = mstory2_PlayerMoveBDKDest;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory2_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory2_RivalChrDK + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_ActorsDK[1].state = 10;
    while (TRUE) {
        if (mstory2_PlayerStateDK == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory2_ActorsDK[1].voiceOn = 1;
    mstory2_ActorsDK[1].voiceSe = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory2_ObjMoveTo(obj, &start, 60);
    mstory2_ActorsDK[1].voiceOn = 0;
    mstory2_ActorsDK[0].func = mstory2_IdleStepDK;
}

// Play the rival's motion 9, then go idle.
void mstory2_RivalActDK(omObjData *obj) {
    omObjData *rival = mstory2_RivalObjDK;

    Hu3DMotionShiftSet(rival->model[1], HmfModelData[rival->motion[9]].motionNo, 0, 10, 0);
    mstory2_MotionEndWait(obj->model[1]);
    mstory2_RivalStepFuncDK = mstory2_IdleStepDK;
}

const Vec mstory2_PlayerMoveBDKDest = { 0.0f, 0.0f, 0.0f };

const Vec mstory2_RivalMoveADKDest = { 0.0f, -180.0f, 0.0f };

extern Vec mstory2_TumblePosDK;
extern const Vec mstory2_TumbleStartPosDK;
void mstory2_TumbleIdleDK(void);
// Create Tumble and run the steps.
void mstory2_TumbleProcDK(void) {
    static const char name[] = "c204n_0_DEF";
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory2_ActorsDK[2].obj = obj;
    mstory2_ActorsDK[2].state = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootDK);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_TumblePosDK = mstory2_TumbleStartPosDK;
    Hu3DModelPosSet(obj->model[1], mstory2_TumblePosDK.x, mstory2_TumblePosDK.y, mstory2_TumblePosDK.z);
    Hu3DModelPosSet(obj->model[2], mstory2_TumblePosDK.x, -5.0f, mstory2_TumblePosDK.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory2_TumbleFaceAnimDK[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, name);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_TumbleFaceAnimDK[0], 1, 0);
    HmfAnimBankSet(mstory2_TumbleFaceAnimDK[0], 0);
    mstory2_TumbleFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimDK[0], 0, name);
    data = DataRead(0xA0083);
    mstory2_TumbleFaceAnimDK[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_TumbleFaceSlotDK = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_TumbleFaceAnimDK[0], 0, name);
    data = DataRead(0xA0080);
    mstory2_TumbleFaceAnimDK[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[0]);
    omPrcSetDestructor(0, mstory2_TumbleIdleDK);
    mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
    while (TRUE) {
        mstory2_ActorsDK[2].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_TumbleIdleDK(void) {
}

extern Vec mstory2_TumbleMoveEndDK;
void mstory2_TumbleFaceRivalDK(s32);
// Move Tumble to a new point.
void mstory2_TumbleMoveToDK(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveEndDK;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory2_ObjRotTo(obj, &end, 5);
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[0]);
    Hu3DMotionShiftSet(mstory2_ActorsDK[1].obj->model[1], HmfModelData[mstory2_ActorsDK[1].obj->motion[8]].motionNo, 0, 10, 0);
    wait = 35;
    if (mstory2_PlayerChrDK != 5) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory2_RivalVoiceChrDK), 0x60);
    mstory2_ActorsDK[2].func = mstory2_TumbleFaceRivalDK;
    mstory2_ActorsDK[2].state = 5;
}

// Keep Tumble turned to the rival.
void mstory2_TumbleFaceRivalDK(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjDK);
}

// Lower Tumble to its height.
void mstory2_TumbleDescendDK(omObjData *obj) {
    while (TRUE) {
        s16 model = obj->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[obj->model[1]].pos.y = 100.0f;
    mstory2_TumbleStepFuncDK = mstory2_IdleStepDK;
}

extern Vec mstory2_TumbleMoveEnd2DK;
// Move Tumble to another point.
void mstory2_TumbleMoveAwayDK(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory2_TumbleMoveEnd2DK;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory2_ModelFaceSet(model, mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[1]);
    Hu3DMotionShiftSet(mstory2_ActorsDK[2].obj->model[1], HmfModelData[mstory2_ActorsDK[2].obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory2_ObjRotTo(obj, &end, 10);
    mstory2_ActorsDK[2].func = mstory2_IdleStepDK;
    mstory2_ActorsDK[2].state = 1;
}

extern Vec mstory2_TumbleSettlePosDK;
// Turn Tumble, then keep Tumble facing the player.
void mstory2_TumbleSettleDK(omObjData *obj) {
    Vec pos = mstory2_TumbleSettlePosDK;

    mstory2_ModelFaceSet(obj->model[1], mstory2_TumbleFaceSlotDK, mstory2_TumbleFaceAnimDK[0]);
    mstory2_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory2_ObjFace(mstory2_ActorsDK[2].obj, mstory2_ActorsDK[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory2_TumbleFacePlayerDK(s32 obj) {
    mstory2_ObjFace(obj, mstory2_ActorsDK[0].obj);
}

extern Vec mstory2_StarPosDK;
extern const Vec mstory2_StarStartPosDK;
void mstory2_StarIdleDK();

// Create the Millennium Star and run the steps.
void mstory2_StarProcDK(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StarActorDK.obj = obj;
    mstory2_StarActorDK.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_ModelRootDK);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StarPosDK = mstory2_StarStartPosDK;
    Hu3DModelPosSet(obj->model[1], mstory2_StarPosDK.x, mstory2_StarPosDK.y, mstory2_StarPosDK.z);
    Hu3DModelPosSet(obj->model[2], mstory2_StarPosDK.x, -5.0f, mstory2_StarPosDK.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_StarIdleDK);
    mstory2_StarActorDK.func = mstory2_IdleStepDK;
    while (1) {
        mstory2_StarActorDK.func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_StarIdleDK(void) {
}

// Make the Millennium Star float.
void mstory2_StarFloatDK(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory2_StarActorDK.obj;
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
        if (mstory2_StarFloatStopFDK != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Millennium Star turned to the rival.
void mstory2_StarFaceRivalDK(s32 obj) {
    mstory2_ObjFace(obj, mstory2_RivalObjDK);
}

// Turn the Millennium Star to a new direction.
void mstory2_StarTurnADK(omObjData *obj) {
    Vec pos = mstory2_PlayerMoveBDKDest;

    mstory2_ObjRotTo(obj, &pos, 10);
    mstory2_StarStepFuncDK = mstory2_IdleStepDK;
}

// Run as the Millennium Star's step near the end: turn Tumble and set Tumble's step to idle.
void mstory2_StarTurnBDK(void) {
    Vec pos = mstory2_StarTurnBDKPos;

    mstory2_ObjRotTo(mstory2_TumbleActorDK.obj, &pos, 10);
    mstory2_TumbleActorDK.func = mstory2_IdleStepDK;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StampActorDK;
extern Vec mstory2_StampPosDK;
extern const Vec mstory2_StampStartPosDK;
void mstory2_StampKillDK();

// Process: create the Star Stamp and the sparkles that follow it.
void mstory2_StampProcDK(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory2_StampActorDK.obj = obj;
    mstory2_StampActorDK.unk8 = 0;
    mstory2_StampActorDK.func = mstory2_IdleStepDK;
    obj->model[1] = ModelRead3(0x1D0005, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_StampPosDK = mstory2_StampStartPosDK;
    Hu3DModelPosSet(obj->model[1], mstory2_StampPosDK.x, mstory2_StampPosDK.y, mstory2_StampPosDK.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, mstory2_StampKillDK);
    while (1) {
        mstory2_StampActorDK.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the stamp process; does nothing.
void mstory2_StampKillDK(void) {
}
