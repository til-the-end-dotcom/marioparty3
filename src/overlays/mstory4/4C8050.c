#include "common.h"
#include "mstory4.h"
u8 HuSprAnimDataLoad(s32);
extern u8 mstory4_FireworkColorList[];

typedef struct Unk {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s16 (*unk_04)[2];
} Unk; // sizeof 0x8
extern const Unk mstory4_DotList[6];
extern const s32 mstory4_DotGroupSizeList[];
extern s16 mstory4_DotSpr[];
extern s16 mstory4_DotSprId;
extern s16 mstory4_ParticleModel;
extern Vec mstory4_TumbleRotWaluigi1;
extern Vec mstory4_TumbleRotWaluigi3;
extern Vec mstory4_TumbleRotWaluigi4;
extern Vec mstory4_TumbleRotWaluigi5;
extern Vec mstory4_TumbleRotWaluigi6;
extern Vec mstory4_TumbleRotWaluigi7;
extern Vec mstory4_TumblePosWaluigi1;
extern Vec mstory4_TumblePosWaluigi2;
extern Vec mstory4_TumbleRotWaluigi8;
extern Vec mstory4_TumbleRotWaluigi9;
extern const Vec mstory4_StarFlyOffset;
extern void (*mstory4_StarStepFuncEnding)(void);
typedef struct PtclEnt {
    /* 0x00 */ u8 r, g, b, a;
    /* 0x04 */ f32 life;
    /* 0x08 */ f32 scale;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ f32 frame;
    /* 0x28 */ f32 anim;
    /* 0x2C */ char unk2C[4];
} PtclEnt; // sizeof 0x30
typedef struct PtclWork {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 tick;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 decay;
    /* 0x0C */ f32 decayDiv;
    /* 0x10 */ char unk10[0x48];
    /* 0x58 */ PtclEnt *entries;
} PtclWork;
extern u8 mstory4_SparkScaleList[];
extern s32 mstory4_VoiceHandle;
extern const s32 mstory4_EndPictureFiles[];
extern const Vec mstory4_TumblePosEnding1;
extern const s32 mstory4_WinnerSprList[];
extern const s16 mstory4_WinnerPosList[][2];
extern const s16 mstory4_WinnerPosOffsetList[];
extern u16 mstory4_WinnerSpr[];
extern s16 mstory4_StageModelWaluigi;
void mstory4_PlayerProcWaluigi(void);
void mstory4_TumbleProcWaluigi(void);
void mstory4_RivalProcWaluigi(void);
void mstory4_StarProcWaluigi(void);
void mstory4_StarFloatWaluigi(void);
void mstory4_StampProcWaluigi(void);
void mstory4_VoiceProcWaluigi(void);
extern s16 mstory4_StageModelEnding;
void mstory4_PlayerProcEnding(void);
void mstory4_TumbleProcEnding(void);
void mstory4_StarProcEnding(void);
void mstory4_LightFloatEnding(void);
void mstory4_StarFloatEnding(void);
void mstory4_ScriptProc(void);
void mstory4_VoiceProcEnding(void);
void mstory4_TumbleStep1Waluigi();
void mstory4_VoiceStartWaluigi(s32, s32);
void mstory4_VoiceStopWaluigi(s32);
extern s16 mstory4_TumbleFaceAnim2Waluigi;
f32 HuCurveInterp(f32 *, f32 *, f32);
typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);
typedef struct ParticleEntry {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ char unk08[0x28];
} ParticleEntry; // sizeof 0x30
typedef struct ParticleSetup {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0xA];
    /* 0x10 */ f32 range;
    /* 0x14 */ f32 timer;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec pos;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ ParticleEntry *entries;
} ParticleSetup;
typedef struct ParticleHmf {
    /* 0x00 */ char unk00[0x1A];
    /* 0x1A */ s16 count;
} ParticleHmf;
s32 mstory4_ParticleEmit(s16 modelId, f32 x, f32 y, f32 z);
void mstory4_ParticleObjUpdate(omObjData *obj);
s16 mstory4_ParticleModelCreate(s32 dataNum, s32 attr);
s16 mstory4_ParticleHmfCreate(s32 dataNum, s32 attr);
void mstory4_ParticleHook(s16);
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
extern s32 mstory4_StampCardDoneF;
extern s32 mstory4_SceneState;
extern s16 mstory4_MesWin;
extern s16 mstory4_DoorModel;
extern u16 mstory4_CourtyardSpr;
void mstory4_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory4_ObjMoveToBEx(omObjData *, Vec *, s32, s32);
void HuParticleFlagSet(s32, s32, s32);
extern u16 mstory4_EndPictureSprs[];
void mstory4_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory4_StampCardStamp;
void mstory4_StampCardProc(void);
typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;
extern Vec mstory4_PlayerRotWaluigi6;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);
void mstory4_IdleStepWaluigi(void);
extern Vec mstory4_PlayerRotWaluigi7;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);
void mstory4_IdleStepWaluigi(void);
extern Vec mstory4_StarRotWaluigi2;
extern void (*mstory4_StarStepFuncWaluigi)(void);
void mstory4_IdleStepWaluigi(void);
extern Vec mstory4_TumbleRotWaluigi10;
extern Vec mstory4_TumblePosWaluigi3;
extern void (*mstory4_TumbleStepFuncWaluigi)();
void espTPLvlSet(u16, s16);
extern void (*mstory4_PlayerStepFuncEnding)(void);
extern void (*mstory4_TumbleStepFuncEnding)(void);
extern u16 mstory4_EndPictureSprLast;
extern s16 mstory4_EndPictureSprIdLast;
s32 mstory4_MotionEndCheck(s16 model);
typedef struct UnkModel {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ omObjData *obj2;
} UnkModel; // sizeof 0x1C
typedef struct MStory4SeCast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory4SeCast; // sizeof 0x18
extern MStory4SeCast mstory4_CastEnding[];
extern s16 mstory4_TumbleFaceSlotWaluigi;
extern s16 mstory4_TumbleFaceAnim3Waluigi;
extern s16 mstory4_TumbleFaceSlotWaluigi;
extern s16 mstory4_TumbleFaceAnim4Waluigi;
void espAttrSet(u16, u16);
extern s32 mstory4_StarFloatFWaluigi;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_StarScriptWaluigi;
extern s32 mstory4_StarFloatF;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_StarScriptEnding;
extern s32 mstory4_StarFloatStopF;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory4_CameraEye;
extern Vec mstory4_CameraTarget;
extern Vec mstory4_CameraUp;
typedef struct MStory4SeSlot {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} MStory4SeSlot; // sizeof 0x18
extern MStory4SeSlot mstory4_VoiceEnding[];
extern s32 mstory4_PadNo;
typedef struct MStory4ModelWork {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
} MStory4ModelWork;
typedef struct MStory4Sound {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} MStory4Sound; // sizeof 0x18
extern MStory4Sound mstory4_VoiceWaluigi[];
typedef struct MStory4ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} MStory4ObjCtl;
extern MStory4ObjCtl mstory4_ScriptSlot;
void mstory4_ScriptStep1(omObjData *);
extern omObjData *mstory4_TumbleObj;
typedef struct MStory4PosWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ Vec pos;
} MStory4PosWork;
void mstory4_FireworkProc(void);
extern s16 mstory4_EndPictureSprIds[];
extern u16 mstory4_RayBurstSprs[2][2];
extern s16 mstory4_RayBurstSprId;
extern s32 mstory4_PlayerOrder[];
extern s32 mstory4_SeenF;
void mstory4_CameraApply();
void mstory4_MainUpdate(omObjData *);
void mstory4_ExitWatch();
void mstory4_SceneryCreate();
void mstory4_SceneWaluigi(void);
void mstory4_SceneEnding(void);
void mstory4_OvlEntry(void);
extern s32 mstory4_CameraMode;
void mstory4_MainUpdate(omObjData *obj);
extern s8 mstory4_ExitStartedF;
extern s32 mstory4_CameraMode;
void mstory4_ExitWatch(void);
void mstory4_DoorOpen(void);
void mstory4_DoorHoldOpen(void);
void mstory4_SceneryCreate(void);
void mstory4_SceneryHide(void);
void mstory4_SceneryShow(void);
void mstory4_CameraApply(void);
void mstory4_ExitRequest(void);
void mstory4_StampCardStart(s32 place);
extern s32 mstory4_StampPictureFiles[];
extern s16 mstory4_StampPicturePos[][2];
extern s16 mstory4_StampCardSprs[];
extern s16 mstory4_StampCardSparkleSprs[][8];
extern s16 mstory4_StampCardFadeSpr;
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
void mstory4_EmptyProcA(void);
void mstory4_StampCardProc(void);
s32 mstory4_StampCardDoneGet(void);
void mstory4_EmptyProcA(void);
void mstory4_EmptyProcB(void);
void mstory4_ModelFaceSet(s16 model, s16 index, s16 motion);
void mstory4_MesWinCreate(void);
void mstory4_MesWinShow(void);
void mstory4_MesWinHide(void);
void mstory4_MesSay(s32 mesNo);
void mstory4_MesStart(s32 mesNum);
void mstory4_MesWait(void);
s32 mstory4_IsPlayerChr(s32 chr);
void mstory4_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory4_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory4_ObjMoveToB(omObjData *obj, Vec *goal, s32 frames);
void mstory4_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory4_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory4_ObjMoveToXYZEx(void *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn);
void mstory4_ObjMoveToBXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory4_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn);
void mstory4_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory4_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory4_MotionEndWait(s16 model);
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
PathInfo *mstory4_PathCreateWaluigi(Vec *pts, s16 flags);
void mstory4_PathEvalWaluigi(SplinePath *sp, f32 t, Vec *out);
void mstory4_PathFreeWaluigi(UnkBufferHeader *path);
void mstory4_SceneWaluigi(void);
void mstory4_IdleStepWaluigi(void);
typedef struct MStory4CastA {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory4CastA; // sizeof 0x18
extern MStory4CastA mstory4_CastWaluigi[];
extern s32 D_800A178C_main[][6];
extern s32 mstory4_PlayerMotionListWaluigi1[];
extern s32 mstory4_PlayerMotionListWaluigi2[];
extern s32 mstory4_PlayerMotionListWaluigi3[];
extern s32 mstory4_PlayerMotionListWaluigi4[];
extern s16 mstory4_PlayerFaceAnimsWaluigi[4];
extern Vec mstory4_PlayerPosWaluigi3;
extern Vec mstory4_PlayerStartPosWaluigi;
void mstory4_PlayerIdleWaluigi(void);
void mstory4_PlayerProcWaluigi(void);
void mstory4_PlayerIdleWaluigi(void);
typedef struct MStory4Motion {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ f32 ofs;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x14];
    /* 0x3C */ f32 ofs2;
    /* 0x40 */ Vec scale2;
} MStory4Motion;
MStory4Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory4_ModelFaceSet(s16 model, s16 index, s16 motion);
void mstory4_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory4_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory4_MotionEndWait(s16 model);
void mstory4_ExitRequest(void);
void mstory4_StampCardStart(s32 place);
s32 mstory4_StampCardDoneGet(void);
void mstory4_MesWinShow(void);
void mstory4_MesWinHide(void);
void mstory4_MesSay(s32 mesNo);
void mstory4_TumbleStep4Waluigi(omObjData *obj);
void mstory4_TumbleStep3Waluigi(omObjData *obj);
void mstory4_TumbleStep5Waluigi(void);
void mstory4_TumbleStep6Waluigi(omObjData *obj);
typedef struct MStory4Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ char unk10[0x8];
} MStory4Cast; // sizeof 0x18
extern MStory4Cast mstory4_TumbleCastWaluigi[];
extern s16 mstory4_SparkleModelWaluigi;
extern s16 mstory4_PlayerFaceAnimsWaluigiFrom2[];
extern s16 mstory4_TumbleFaceAnimWaluigi;
void mstory4_PlayerStep1Waluigi(omObjData *obj);
void mstory4_PlayerStep2Waluigi(omObjData *obj);
void mstory4_PlayerStep3Waluigi(omObjData *obj);
void mstory4_PlayerStep4Waluigi(omObjData *obj);
extern Vec mstory4_TumblePosWaluigi4;
extern Vec mstory4_TumbleStartPosWaluigi;
extern s32 mstory4_TumbleFaceAnimsWaluigi[4];
extern s16 mstory4_TumbleFaceAnimWaluigi;
extern s16 mstory4_TumbleFaceSlotWaluigi;
extern s16 mstory4_StageModelWaluigi;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory4_TumbleIdleWaluigi(void);
void mstory4_TumbleProcWaluigi(void);
void mstory4_TumbleIdleWaluigi(void);
void mstory4_PlayerStep2Waluigi();
void mstory4_StarStep2Waluigi();
void mstory4_StampStep1Waluigi();
void mstory4_PlayerStep1Waluigi(omObjData *obj);
void mstory4_TumbleStep1Waluigi(omObjData *obj);
void mstory4_TumbleStep2Waluigi(omObjData *obj);
void mstory4_TumbleStep3Waluigi(omObjData *obj);
void mstory4_TumbleStep4Waluigi(omObjData *obj);
void mstory4_TumbleStep5Waluigi(void);
void mstory4_TumbleStep6Waluigi(omObjData *obj);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_RivalScriptWaluigi;
extern Vec mstory4_RivalPosWaluigi;
extern Vec mstory4_RivalStartPosWaluigi;
extern s16 mstory4_StageModelWaluigi;
void mstory4_RivalIdleWaluigi();
void mstory4_RivalStep1Waluigi();
void mstory4_RivalProcWaluigi(void);
void mstory4_RivalIdleWaluigi(void);
void mstory4_RivalStep1Waluigi(omObjData *obj);
extern Vec mstory4_StarPosWaluigi2;
extern Vec mstory4_StarStartPosWaluigi;
void mstory4_StarIdleWaluigi();
void mstory4_StarProcWaluigi(void);
void mstory4_StarIdleWaluigi(void);
extern Vec mstory4_StarRotWaluigi1;
void mstory4_StarStep1Waluigi(omObjData *obj);
void mstory4_StarStep2Waluigi(omObjData *obj);
void mstory4_StarFloatWaluigi(void);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_StampScriptWaluigi;
extern Vec mstory4_StampPosWaluigi;
extern Vec mstory4_StampStartPosWaluigi;
extern s32 mstory4_StampModelList;
void mstory4_StampIdleWaluigi();
void mstory4_StampProcWaluigi(void);
void mstory4_StampIdleWaluigi(void);
typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot;
extern Vec mstory4_StampPathDataWaluigi1[];
extern Vec mstory4_StampPathDataWaluigi2[];
void mstory4_StampStep1Waluigi(omObjData *obj);
void mstory4_ObjFaceWaluigi(omObjData *obj, omObjData *target);
void mstory4_VoiceStartWaluigi(s32 voiceNo, s32 seId);
void mstory4_VoiceStopWaluigi(s32 index);

extern s16 mstory4_SparkSide;
void mstory4_FireworkEmit(s16, f32, f32, f32, s16, s32);
void mstory4_FireworkHook(s16);

// Build the spline path used by the ending.
PathInfo *mstory4_PathCreateEnding(Vec *pts, s16 flags) {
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

// Get the position at a point along a path.
void mstory4_PathEvalEnding(SplinePath *sp, f32 t, Vec *out) {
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
void mstory4_PathFreeEnding(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the processes of the ending.
void mstory4_SceneEnding(void) {
    mstory4_MesWinCreate();
    mstory4_StageModelEnding = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory4_PlayerProcEnding, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_TumbleProcEnding, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_StarProcEnding, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_LightFloatEnding, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_StarFloatEnding, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_ScriptProc, 0x1002, 0x800, 0);
    omAddPrcObj(mstory4_VoiceProcEnding, 0x1002, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory4_StageModelEnding, 4, 4);
}

// Step that does nothing.
void mstory4_IdleStepEnding(void) {
}

extern s32 D_800A178C_main[][6];
extern const s32 mstory4_PlayerMotionListEnding1[];
extern const s32 mstory4_PlayerMotionListEnding2[];
extern s16 mstory4_PlayerFaceAnimsEnding[5];
extern Vec mstory4_PlayerPosEnding;
extern const Vec mstory4_PlayerStartPosEnding;
void mstory4_PlayerIdleEnding(void);
void mstory4_IdleStepEnding(void);

// Process: create the player's character and run its steps.
void mstory4_PlayerProcEnding(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory4_CastEnding[0].obj = obj;
    mstory4_CastEnding[0].flags = 0;
    mstory4_CastEnding[0].voiceOn = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelEnding);
    if (GwStory.unk1 == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x34));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x8F));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x32));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 7, mstory4_PlayerMotionListEnding1[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x9B));
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x7A));
    MotionRead(obj, 10, mstory4_PlayerMotionListEnding2[chr]);
    MotionRead(obj, 11, HuCharDataIdGet(chr, 2));
    MotionRead(obj, 12, HuCharDataIdGet(chr, 0x72));
    MotionRead(obj, 13, HuCharDataIdGet(chr, 0x6C));
    mstory4_PlayerFaceAnimsEnding[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory4_PlayerFaceAnimsEnding[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory4_PlayerFaceAnimsEnding[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory4_PlayerFaceAnimsEnding[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    mstory4_PlayerFaceAnimsEnding[4] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAB));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory4_PlayerFaceAnimsEnding[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory4_PlayerPosEnding = mstory4_PlayerStartPosEnding;
    Hu3DModelPosSet(obj->model[1], mstory4_PlayerPosEnding.x, mstory4_PlayerPosEnding.y, mstory4_PlayerPosEnding.z);
    Hu3DModelPosSet(obj->model[2], mstory4_PlayerPosEnding.x, -5.0f, mstory4_PlayerPosEnding.z);
    omPrcSetDestructor(0, mstory4_PlayerIdleEnding);
    mstory4_PlayerStepFuncEnding = mstory4_IdleStepEnding;
    while (TRUE) {
        ((void (*)(omObjData *))mstory4_PlayerStepFuncEnding)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory4_PlayerIdleEnding(void) {
}

// The player's character makes a sound and steps forward.
void mstory4_PlayerStep1Ending(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    HuPrcSleep(30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].unk02, 0, 10, 2);
    mstory4_VoiceStartEnding(0, 31);
    mstory4_ObjMoveToXYZEx(obj, pos.x, pos.y, pos.z + 50.0f, 15, 0);
    mstory4_VoiceStopEnding(0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory4_PlayerStepFuncEnding = mstory4_IdleStepEnding;
}

// The player's character turns around.
void mstory4_PlayerStep2Ending(omObjData *obj) {
    mstory4_ObjRotToXYZ(obj, 0.0f, 180.0f, 0.0f, 40);
    mstory4_PlayerStepFuncEnding = mstory4_IdleStepEnding;
}

const Vec mstory4_PlayerStartPosEnding = { -120.0f, 0.0f, 480.0f };

const Vec mstory4_TumblePosEnding1 = { 188.0f, 100.0f, 314.0f };

const Vec mstory4_StarStartPosEnding = { 0.0f, 200.0f, 150.0f };

const s32 mstory4_PlayerMotionListEnding1[] = { 0x1D0042, 0x1D004D, 0x1D0056, 0x1D005F, 0x1D0069, 0x1D0072, 0x1D0042, 0x1D0042 };

const s32 mstory4_PlayerMotionListEnding2[] = { 0x1D007D, 0x1D007E, 0x1D007F, 0x1D0080, 0x1D0081, 0x1D0082, 0x1D007D, 0x1D007D };

extern Vec mstory4_TumblePosEnding2;
extern s32 mstory4_TumbleFaceAnimsEnding[4];
extern s16 mstory4_TumbleFaceSlotEnding;
extern s32 mstory4_LightFloatF;
void mstory4_TumbleIdleEnding(void);

const char mstory4_TumbleAnimNameEnding[] = "c204n_0_DEF";

// Process: create Tumble and run its steps.
void mstory4_TumbleProcEnding(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 8, 8, -1, NULL);
    mstory4_CastEnding[1].obj = obj;
    mstory4_CastEnding[1].flags = 0;
    mstory4_CastEnding[1].voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelEnding);
    obj->model[3] = ModelRead3(0x1D002B, 0x2B9);
    obj->model[4] = ModelRead3(0x1D002C, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = ModelRead3(0x1D002D, 0x299);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelScaleSet(obj->model[5], 2.0f, 2.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[5], 2, 2);
    Hu3DMotionSpeedSet(obj->model[5], 0.5f);
    // The light inside Tumble: a figure with eyes and a rainbow aura
    obj->model[6] = ModelRead3(0xA015F, 0x2A9);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DMotionAttrChange(obj->model[6], 2, 2);
    mstory4_LightFloatF = 1;
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D0083);
    MotionRead(obj, 3, 0x1D0084);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 10.0f, 330.0f, 0.0f);
    mstory4_TumblePosEnding2 = mstory4_TumblePosEnding1;
    Hu3DModelPosSet(obj->model[1], mstory4_TumblePosEnding2.x, mstory4_TumblePosEnding2.y, mstory4_TumblePosEnding2.z);
    Hu3DModelPosSet(obj->model[2], mstory4_TumblePosEnding2.x, -5.0f, mstory4_TumblePosEnding2.z);
    data = DataRead(0xA007E);
    mstory4_TumbleFaceAnimsEnding[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory4_TumbleAnimNameEnding);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet((s16)mstory4_TumbleFaceAnimsEnding[0], 1, 0);
    HmfAnimBankSet((s16)mstory4_TumbleFaceAnimsEnding[0], 0);
    mstory4_TumbleFaceSlotEnding = HmfAnimLink(HmfModelData[obj->model[1]].hmf, (s16)mstory4_TumbleFaceAnimsEnding[0], 0, mstory4_TumbleAnimNameEnding);
    mstory4_TumbleFaceAnimsEnding[0] = HmfAnimTbl[mstory4_TumbleFaceAnimsEnding[0]].unk_00;
    data = DataRead(0xA0080);
    mstory4_TumbleFaceAnimsEnding[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory4_TumbleFaceAnimsEnding[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0081);
    mstory4_TumbleFaceAnimsEnding[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory4_ModelFaceSet(obj->model[1], mstory4_TumbleFaceSlotEnding, (s16)mstory4_TumbleFaceAnimsEnding[0]);
    omPrcSetDestructor(0, mstory4_TumbleIdleEnding);
    mstory4_CastEnding[1].func = mstory4_IdleStepEnding;
    while (TRUE) {
        ((void (*)(omObjData *))mstory4_TumbleStepFuncEnding)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory4_TumbleIdleEnding(void) {
}

// Tumble turns partly to the side.
void mstory4_TumbleStep1Ending(omObjData *obj) {
    mstory4_ObjRotToXYZ(obj, 0.0f, 230.0f, 0.0f, 30);
    mstory4_TumbleStepFuncEnding = mstory4_IdleStepEnding;
}

// Tumble turns around, drops a little and lights up: a glow appears above Tumble and grows.
void mstory4_TumbleStep2Ending(omObjData *obj) {
    Vec pos;
    s32 i;
    f32 s;

    mstory4_ObjRotToXYZ(obj, 0.0f, 360.0f, 0.0f, 10);
    HmfModelData[obj->model[1]].rot.y = 0.0f;
    pos.x = HmfModelData[obj->model[1]].pos.x;
    pos.y = HmfModelData[obj->model[1]].pos.y;
    pos.z = HmfModelData[obj->model[1]].pos.z;
    mstory4_ObjMoveToXYZEx(obj, pos.x, pos.y - 50.0f, pos.z, 20, 0);
    pos.x = HmfModelData[obj->model[1]].pos.x;
    pos.y = HmfModelData[obj->model[1]].pos.y + 80.0f;
    pos.z = HmfModelData[obj->model[1]].pos.z;
    Hu3DModelAttrChange(obj->model[5], 4, 0);
    Hu3DModelPosSet(obj->model[5], pos.x, pos.y, pos.z);
    Hu3DModelPosSet(obj->model[6], pos.x, pos.y, pos.z);
    HuAudFXPlay(0x222);
    for (i = 0; i < 10; i++) {
        Hu3DModelPosSet(obj->model[5], pos.x, pos.y, pos.z);
        Hu3DModelPosSet(obj->model[6], pos.x, pos.y, pos.z);
        s = 2.0f * sindf(i * 9.0f);
        Hu3DModelScaleSet(obj->model[5], s, s, 1.0f);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(obj->model[5], 2.0f, 2.0f, 2.0f);
    mstory4_TumbleStepFuncEnding = mstory4_IdleStepEnding;
}

// Tumble turns, changes motion and moves off to one side and up.
void mstory4_TumbleStep3Ending(omObjData *obj) {
    mstory4_ObjRotToXYZ(obj, 10.0f, -30.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    mstory4_ObjMoveToXYZEx(obj, mstory4_TumblePosEnding1.x + 300.0f, mstory4_TumblePosEnding1.y + 100.0f, mstory4_TumblePosEnding1.z, 20, 0);
    mstory4_TumbleStepFuncEnding = mstory4_IdleStepEnding;
}

extern Vec mstory4_StarPosEnding;
extern const Vec mstory4_StarStartPosEnding;
extern s16 mstory4_StageModelEnding;
void mstory4_StarIdleEnding();

// Process: create the Millennium Star and run its steps.
void mstory4_StarProcEnding(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory4_StarScriptEnding.obj = obj;
    mstory4_StarScriptEnding.flags = 0;
    mstory4_StarScriptEnding.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0129);
    MotionRead(obj, 3, 0xA0127);
    MotionRead(obj, 4, 0xA012D);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelEnding);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory4_StarPosEnding = mstory4_StarStartPosEnding;
    Hu3DModelPosSet(obj->model[1], mstory4_StarPosEnding.x, mstory4_StarPosEnding.y, mstory4_StarPosEnding.z);
    Hu3DModelPosSet(obj->model[2], mstory4_StarPosEnding.x, -5.0f, mstory4_StarPosEnding.z);
    omPrcSetDestructor(0, mstory4_StarIdleEnding);
    mstory4_StarScriptEnding.func = mstory4_IdleStepEnding;
    mstory4_StarFloatF = 1;
    while (1) {
        mstory4_StarScriptEnding.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory4_StarIdleEnding(void) {
}

const Vec mstory4_StarFlyOffset = { -400.0f, 300.0f, -400.0f };

// The Millennium Star flies off along a curve, spinning, while its shadow shrinks, and is hidden.
void mstory4_StarStep1Ending(omObjData *obj) {
    s16 m[2];
    Vec pos;
    Vec ofs;
    f32 t;
    f32 s;
    f32 c;
    f32 sc;
    f32 rz;
    s32 i;

    m[0] = obj->model[1];
    m[1] = obj->model[2];
    pos.x = HmfModelData[m[0]].pos.x;
    pos.y = HmfModelData[m[0]].pos.y;
    pos.z = HmfModelData[m[0]].pos.z;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    sc = rz = ofs.x;
    mstory4_StarFloatStopF = 1;
    for (i = 0; i < 20; i++) {
        t = i * 4.5f;
        s = sindf(t);
        ofs.x = s * mstory4_StarFlyOffset.x;
        ofs.y = s * mstory4_StarFlyOffset.y;
        ofs.z = s * mstory4_StarFlyOffset.z;
        Hu3DModelPosSet(m[0], pos.x + ofs.x, pos.y + ofs.y, pos.z + ofs.z);
        Hu3DModelPosSet(m[1], pos.x + ofs.x, 0.0f, pos.z + ofs.z);
        c = cosdf(t) * 2.0f;
        Hu3DModelScaleSet(m[0], c, c, c);
        sc -= 0.2;
        if (sc < 0.0f) {
            sc = 0.0f;
        }
        Hu3DModelScaleSet(m[1], sc, sc, sc);
        rz += 0.5f;
        Hu3DModelRotSet(m[0], 0.0f, 0.0f, rz);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory4_StarStepFuncEnding = mstory4_IdleStepEnding;
}

// Make the Millennium Star float up and down.
void mstory4_StarFloatEnding(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory4_StarFloatF != 0) {
        model = mstory4_StarScriptEnding.obj->model[1];
        pos.y = HmfModelData[model].pos.y;
        while (TRUE) {
            pos.x = HmfModelData[model].pos.x;
            pos.z = HmfModelData[model].pos.z;
            y = sindf(angle) * 25.0f + 25.0f;
            angle += 2.0f;
            angle = (angle >= 360.0f) ? angle - 360.0f : angle;
            Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
            if (mstory4_StarFloatStopF == 1) {
                break;
            }
            HuPrcVSleep();
        }
        while (TRUE) {
            HuPrcVSleep();
        }
    }
}

extern s32 mstory4_LightFloatF;
extern s32 mstory4_LightFloatStopF;

// Process: make the light (Tumble's model 6) float up and down.
void mstory4_LightFloatEnding(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory4_LightFloatF != 0) {
        model = mstory4_TumbleObj->model[6];
        pos.y = HmfModelData[model].pos.y;
        while (TRUE) {
            if (mstory4_LightFloatStopF == 0) {
                pos.x = HmfModelData[model].pos.x;
                pos.z = HmfModelData[model].pos.z;
                y = sindf(angle) * 40.0f;
                angle += 2.0f;
                angle = (angle >= 360.0f) ? angle - 360.0f : angle;
                Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
            } else {
                pos.y = HmfModelData[model].pos.y;
                angle = 0.0f;
            }
            HuPrcVSleep();
        }
    }
}

// Turn one character toward another.
void mstory4_ObjFaceEnding(omObjData *obj, omObjData *target) {
    s16 models[2];
    Vec pos[2];
    Vec rot;
    Vec diff;
    s32 i;

    models[0] = obj->model[1];
    models[1] = target->model[1];
    for (i = 0; i < 2; i++) {
        pos[i].x = HmfModelData[models[i]].pos.x;
        pos[i].y = HmfModelData[models[i]].pos.y;
        pos[i].z = HmfModelData[models[i]].pos.z;
    }
    rot.x = HmfModelData[models[0]].rot.x;
    rot.y = HmfModelData[models[0]].rot.y;
    rot.z = HmfModelData[models[0]].rot.z;
    diff.x = pos[1].x - pos[0].x;
    diff.y = pos[1].y - pos[0].y;
    diff.z = pos[1].z - pos[0].z;
    rot.y = -(atan2df(diff.z, diff.x) - 90.0f);
    Hu3DModelRotSet(models[0], rot.x, rot.y, rot.z);
}

// Process: run the steps of the closing script.
void mstory4_ScriptProc(void) {
    omObjData *obj = omAddObj(0x14, 0, 0, -1, NULL);

    mstory4_ScriptSlot.obj = obj;
    mstory4_ScriptSlot.unk08 = 0;
    mstory4_ScriptSlot.unk0C = 0;
    mstory4_ScriptSlot.func = mstory4_ScriptStep1;
    while (TRUE) {
        mstory4_ScriptSlot.func(obj);
        HuPrcVSleep();
    }
}

const char mstory4_AuraName3[] = "c221_000-aura3";

const char mstory4_AuraName2[] = "c221_000-aura_2";

const char mstory4_AuraName1[] = "c221_000-aura_1";

const char mstory4_AuraName0[] = "c221_000-aura_0";

typedef struct MStory4Anim {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ char unk28[0xC];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ char unk38[4];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
} MStory4Anim;
void Hu3DModelObjReplace(s16, char *, s16, char *);
extern char *mstory4_LightHookNameList[];
extern const Vec mstory4_TumblePosEnding1;
extern const char mstory4_LightHookName[];
extern s16 mstory4_PlayerFaceAnimsEnding[];
extern s16 mstory4_TumbleFaceAnimEnding;
extern s16 mstory4_TumbleFaceSlotEnding;
extern s32 mstory4_LightFloatStopF;
void mstory4_MesWinShow(void);
void mstory4_MesWinHide(void);
void mstory4_VoiceStartEnding(s32, s32);
void mstory4_VoiceStopEnding(s32);
void mstory4_LightMoveTo(void *, f32, f32, f32, s32, s32);
void mstory4_RayBurstCreate();
void mstory4_RayBurstKill(void);
void mstory4_EndPictureCreate();
void mstory4_PlayerHide(void);
void mstory4_PlayerShow(void);
void mstory4_TumbleHide(void);
void mstory4_ScriptLightRise();
void mstory4_ScriptLightBurst();
void mstory4_ScriptDotsCreate();
void mstory4_ScriptBoardShow(void);
void mstory4_PlayerStep1Ending();
void mstory4_TumbleStep2Ending();
void mstory4_StarStep1Ending();
void mstory4_TumbleStep4Ending();
void mstory4_TumbleStep5Ending(omObjData *);
// The whole ending in order: the character, Tumble and the Millennium Star talk and the
// Star flies away; Tumble, who is a die, opens and a light comes out, which the camera
// follows up; Tumble closes again, speaks and flies off; the light rises into the sky and
// bursts; the castle pictures and the board are shown; then it waits for a button and asks
// to leave.
void mstory4_ScriptStep1(omObjData *self) {
    Vec pos;
    MStory4Anim *parts[4];
    omObjData *player;
    omObjData *tumble;
    omObjData *star;
    u16 model;
    s32 i;
    // These two are always 0. Passing them instead of literal zeros is needed for
    // the stack frame size (gcc leaves one unused slot for each use).
    s16 zero;
    s16 off;
    f32 rise;
    f32 y;
    f32 t;

    zero = 0;
    off = 0;
    HuPrcVSleep();
    player = mstory4_CastEnding[0].obj;
    tumble = mstory4_CastEnding[1].obj;
    star = mstory4_CastEnding[2].obj;
    model = player->model[1];
    HuPrcSleep(10);
    CharFXPlay(0x262, GwStory.unk1);
    HuCharTexAnimStart(player->model[1], 2, GwStory.unk1, mstory4_PlayerFaceAnimsEnding[2]);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[1]].unk02, 0, 20, 0);
    mstory4_MotionEndWait(model);
    HuPrcSleep(30);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    HuCharTexAnimStart(player->model[1], 2, GwStory.unk1, mstory4_PlayerFaceAnimsEnding[0]);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[10]].unk02, 0, 10, 2);
    mstory4_ObjRotToXYZ(player, 0.0f, 180.0f, 0.0f, 20);
    HuPrcSleep(30);
    mstory4_ObjRotToXYZ(tumble, 0.0f, 210.0f, 0.0f, 10);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A79);
    mstory4_MesWinHide();
    HuPrcSleep(40);
    mstory4_ObjMoveToXYZEx(star, 0.0f, 200.0f, -150.0f, 40, 0);
    HuPrcSleep(50);
    HuAudFXPlay(0x15C);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory4_CastEnding[2].obj->model[1], HmfModelData[mstory4_CastEnding[2].obj->motion[2]].unk02, 0, 10, 2);
    mstory4_CastEnding[0].func = mstory4_PlayerStep1Ending;
    mstory4_ObjRotToXYZ(star, 0.0f, -10.0f, 0.0f, 10);
    mstory4_ObjMoveToXYZEx(star, -120.0f, 200.0f, 400.0f, 20, 0);
    mstory4_ObjRotToXYZ(star, 0.0f, 0.0f, 0.0f, 10);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A7A);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(mstory4_CastEnding[2].obj->model[1], HmfModelData[mstory4_CastEnding[2].obj->motion[2]].unk02, 0, 10, 0);
    HuPrcSleep(30);
    mstory4_ObjMoveToXYZEx(star, 0.0f, 200.0f, -150.0f, 5, 0);
    mstory4_ObjRotToXYZ(star, 0.0f, 0.0f, 0.0f, 5);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory4_CastEnding[2].obj->model[1], HmfModelData[mstory4_CastEnding[2].obj->motion[4]].unk02, 0, 10, 2);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A7B);
    mstory4_MesWinHide();
    mstory4_CastEnding[2].func = mstory4_StarStep1Ending;
    HuAudFXPlay(0x224);
    HuAudSeqFadeOut(120);
    HuPrcSleep(10);
    mstory4_CastEnding[1].func = mstory4_TumbleStep4Ending;
    pos.x = HmfModelData[(s16)model].pos.x;
    pos.y = HmfModelData[(s16)model].pos.y;
    pos.z = HmfModelData[(s16)model].pos.z;
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[6]].unk02, 0, 10, 2);
    mstory4_VoiceStartEnding(0, 0x1F);
    mstory4_ObjMoveToXYZ(player, pos.x - 80.0f, pos.y, pos.z - 200.0f, 20);
    mstory4_VoiceStopEnding(0);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(50);
    mstory4_ObjRotToXYZ(player, 0.0f, 0.0f, 0.0f, 10);
    CharFXPlay(0x286, GwStory.unk1);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[5]].unk02, 0, 10, 0);
    mstory4_MotionEndWait(model);
    HuPrcSleep(40);
    mstory4_CastEnding[1].func = mstory4_TumbleStep2Ending;
    HuPrcSleep(40);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 30, 0);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[9]].unk02, 0, 10, 0);
    mstory4_ObjRotToXYZ(player, 0.0f, 110.0f, 0.0f, 20);
    mstory4_MotionEndWait(model);
    HuPrcSleep(25);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[6]].unk02, 0, 10, 2);
    Hu3DMotionSpeedSet(model, 1.0f);
    mstory4_VoiceStartEnding(0, 0x1F);
    mstory4_ObjMoveToXYZ(player, -100.0f, 0.0f, 300.0f, 35);
    mstory4_VoiceStopEnding(0);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    i = 0;
    mstory4_SceneryHide();
    mstory4_RayBurstCreate();
    mstory4_CameraTarget.x = HmfModelData[tumble->model[1]].pos.x;
    mstory4_CameraTarget.y = HmfModelData[tumble->model[1]].pos.y + 90.0f;
    mstory4_CameraTarget.z = HmfModelData[tumble->model[1]].pos.z;
    mstory4_CameraEye.x = HmfModelData[tumble->model[1]].pos.x;
    mstory4_CameraEye.y = HmfModelData[tumble->model[1]].pos.y + 90.0f;
    mstory4_CameraEye.z = HmfModelData[tumble->model[1]].pos.z + 400.0f;
    mstory4_PlayerHide();
    pos.x = HmfModelData[tumble->model[1]].pos.x;
    pos.y = HmfModelData[tumble->model[1]].pos.y + 90.0f;
    pos.z = HmfModelData[tumble->model[1]].pos.z - 5.0f;
    Hu3DModelPosSet(tumble->model[6], pos.x, pos.y, pos.z);
    Hu3DModelPosSet(tumble->model[5], pos.x, pos.y, pos.z - 80.0f);
    Hu3DMotionCopy(tumble->model[1], tumble->motion[2]);
    Hu3DMotionAttrChange(tumble->model[1], 2, 0);
    Hu3DMotionAttrChange(tumble->model[1], 1, 1);
    Hu3DModelObjReplace(tumble->model[3], "saikoro", tumble->model[1], "saikoro");
    Hu3DModelObjReplace(tumble->model[4], "c204nj1-futa", tumble->model[1], "futa");
    y = 0.0f;
    for (; i < 4; i++) {
        Hu3DMotionTrackOff(tumble->model[6], HmfModelData[tumble->model[6]].unk02, mstory4_LightHookNameList[i], 0x1B, 0x45);
        Hu3DMotionTrackOff(tumble->model[6], HmfModelData[tumble->model[6]].unk02, mstory4_LightHookNameList[i], 0x1B, 0x46);
        Hu3DMotionTrackOff(tumble->model[6], HmfModelData[tumble->model[6]].unk02, mstory4_LightHookNameList[i], 0x1B, 0x47);
        parts[i] = (MStory4Anim *)Hu3DModelObjGroupGet(tumble->model[6], mstory4_LightHookNameList[i]);
        parts[i]->unk24 = parts[i]->unk20 = parts[i]->unk1C = y;
        parts[i]->unk48 = parts[i]->unk44 = parts[i]->unk40 = y;
    }
    HuPrcVSleep();
    HuPrcSleep(10);
    Hu3DMotionAttrChange(tumble->model[1], 1, off);
    HuPrcSleep(30);
    Hu3DModelAttrChange(tumble->model[6], 4, zero);
    HuAudFXPlay(0x223);
    HuPrcSleep(60);
    t = 60.0f;
    rise = 250.0f;
    y = 0.0f;
    for (i = 0; i <= t; i++) {
        mstory4_CameraTarget.y += rise / t;
        mstory4_CameraEye.y += rise / t;
        y += rise / t;
        HuPrcVSleep();
        Hu3DModelPosSet(tumble->model[6], pos.x, pos.y + y, pos.z);
        Hu3DModelPosSet(tumble->model[5], pos.x, pos.y + y, pos.z - 80.0f);
    }
    HuPrcSleep(50);
    mstory4_CameraTarget.x = -25.0f;
    mstory4_CameraTarget.y = 0.0f;
    mstory4_CameraTarget.z = -650.0f;
    mstory4_CameraEye.x = 14.0f;
    mstory4_CameraEye.y = 193.0f;
    mstory4_CameraEye.z = 1400.0f;
    HuPrcVSleep();
    Hu3DModelPosSet(tumble->model[6], mstory4_TumblePosEnding1.x, mstory4_TumblePosEnding1.y + 150.0f, mstory4_TumblePosEnding1.z);
    Hu3DModelAttrChange(tumble->model[5], 4, 4);
    for (i = 0; i < 4; i++) {
        {
            s32 m = tumble->model[6];

            Hu3DMotionTrackOn(m, HmfModelData[m].unk02, mstory4_LightHookNameList[i], 0x1B, 0x45);
        }
        {
            s32 m = tumble->model[6];

            Hu3DMotionTrackOn(m, HmfModelData[m].unk02, mstory4_LightHookNameList[i], 0x1B, 0x46);
        }
        {
            s32 m = tumble->model[6];

            Hu3DMotionTrackOn(m, HmfModelData[m].unk02, mstory4_LightHookNameList[i], 0x1B, 0x47);
        }
    }
    mstory4_RayBurstKill();
    mstory4_SceneryShow();
    mstory4_PlayerShow();
    Hu3DModelPosSet(player->model[1], 0.0f, 0.0f, 300.0f);
    Hu3DModelPosSet(player->model[2], 0.0f, 0.0f, 300.0f);
    HuPrcVSleep();
    mstory4_LightFloatStopF = zero;
    Hu3DMotionCopy(tumble->model[1], tumble->motion[2]);
    Hu3DMotionAttrChange(tumble->model[1], 2, off);
    Hu3DMotionAttrChange(tumble->model[1], 4, 4);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[9]].unk02, 0, 10, 0);
    Hu3DMotionTimeSet(tumble->model[1], D_800CCF58_main[HmfModelData[tumble->model[1]].unk02].unk02);
    y = 0.0f;
    do {
        t = HmfModelData[tumble->model[1]].unk40;
        HuPrcVSleep();
    } while (t > y);
    Hu3DMotionAttrChange(tumble->model[1], 4, off);
    Hu3DMotionCopy(tumble->model[1], tumble->motion[0]);
    Hu3DMotionAttrChange(tumble->model[1], 2, 2);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[8]].unk02, 0, 30, 2);
    mstory4_LightFloatStopF = 1;
    mstory4_CastEnding[0].func = mstory4_PlayerStep2Ending;
    mstory4_LightMoveTo(tumble, 0.0f, 300.0f, 300.0f, 40, 0);
    mstory4_LightFloatStopF = zero;
    pos.x = HmfModelData[tumble->model[1]].pos.x;
    pos.y = HmfModelData[tumble->model[1]].pos.y + 100.0f;
    pos.z = HmfModelData[tumble->model[1]].pos.z;
    mstory4_ObjMoveToXYZEx(tumble, pos.x, pos.y, pos.z, 15, 0);
    HuPrcSleep(20);
    HuAudSeqPlay(0x2A);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A7C);
    mstory4_MesWinHide();
    Hu3DMotionTrackOff(tumble->model[6], HmfModelData[tumble->model[6]].unk02, mstory4_LightHookName, 0x4C, 0x45);
    Hu3DMotionTrackOff(tumble->model[6], HmfModelData[tumble->model[6]].unk02, mstory4_LightHookName, 0x4C, 0x46);
    parts[0] = (MStory4Anim *)Hu3DModelObjGroupGet(tumble->model[6], mstory4_LightHookName);
    y = 0.0f;
    parts[0]->unk14 = y;
    parts[0]->unk3C = y;
    for (i = 0; i < 10; i++) {
        parts[0]->unk14 += 4.5f;
        parts[0]->unk3C += 4.5f;
        parts[0]->unk10 += 0.5f;
        parts[0]->unk34 += 0.5f;
        HuPrcVSleep();
    }
    mstory4_ObjRotToXYZ(tumble, 0.0f, -45.0f, 0.0f, 10);
    Hu3DMotionShiftSet(tumble->model[1], HmfModelData[tumble->motion[3]].unk02, 0, 10, 2);
    mstory4_ModelFaceSet(tumble->model[1], mstory4_TumbleFaceSlotEnding, mstory4_TumbleFaceAnimEnding);
    HuPrcSleep(40);
    Hu3DMotionShiftSet(tumble->model[1], HmfModelData[tumble->motion[0]].unk02, 0, 10, 2);
    mstory4_ObjRotToXYZ(tumble, 10.0f, -20.0f, 0.0f, 10);
    for (i = 0; i < 10; i++) {
        parts[0]->unk14 -= 4.5f;
        parts[0]->unk3C -= 4.5f;
        parts[0]->unk10 -= 0.5f;
        parts[0]->unk34 -= 0.5f;
        HuPrcVSleep();
    }
    {
        s32 m = tumble->model[6];

        Hu3DMotionTrackOn(m, HmfModelData[m].unk02, mstory4_LightHookName, 0x4C, 0x45);
    }
    {
        s32 m = tumble->model[6];

        Hu3DMotionTrackOn(m, HmfModelData[m].unk02, mstory4_LightHookName, 0x4C, 0x46);
    }
    HuPrcSleep(40);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A7D);
    mstory4_MesWinHide();
    HuPrcSleep(30);
    mstory4_LightFloatStopF = 1;
    mstory4_CastEnding[1].func = mstory4_TumbleStep5Ending;
    mstory4_LightMoveTo(tumble, 0.0f, 230.0f, 300.0f, 30, 0);
    HuAudFXPlay(0x225);
    mstory4_LightMoveTo(tumble, 0.0f, 700.0f, 300.0f, 30, 0);
    HuPrcSleep(30);
    mstory4_PlayerHide();
    mstory4_TumbleHide();
    HuAuraKill(mstory4_CastEnding[2].obj->model[1]);
    Hu3DModelKill(mstory4_CastEnding[2].obj->model[1]);
    mstory4_SceneryHide();
    mstory4_EndPictureCreate();
    mstory4_LightFloatStopF = 1;
    mstory4_ScriptLightRise();
    mstory4_ScriptLightBurst();
    mstory4_ScriptDotsCreate();
    mstory4_ScriptBoardShow();
    HuPrcSleep(150);
    while (D_800D5558_main[zero] == 0) {
        HuPrcVSleep();
    }
    mstory4_ExitRequest();
    mstory4_CastEnding[3].func = mstory4_IdleStepEnding;
}

// Move the light in a straight line to a point.
void mstory4_LightMoveTo(void *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;

    model = ((omObjData *)obj)->model[6];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = x - start.x;
    diff.y = y - start.y;
    diff.z = z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        cur.y = t * step.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, x, y, z);
    HuPrcVSleep();
}

// Move the light to a point, rising along a curve and growing.
void mstory4_LightFlyTo(void *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;
    f32 angle;
    f32 scale;

    model = ((omObjData *)obj)->model[6];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = x - start.x;
    diff.y = y - start.y;
    diff.z = z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    scale = 1.0f;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        angle = t / frames * 90.0f;
        cur.y = sindf(angle) * diff.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        Hu3DModelScaleSet(model, scale, scale, scale);
        scale = sindf(angle) * 5.0f;
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, x, y, z);
    HuPrcVSleep();
}

extern f32 mstory4_LightSpinAngle;

// Move the light to a point, resetting its spin angle.
f32 mstory4_LightSpinTo(void *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;

    model = ((omObjData *)obj)->model[6];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = x - start.x;
    diff.y = y - start.y;
    diff.z = z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    mstory4_LightSpinAngle = 0.0f;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        cur.y = t * step.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, x, y, z);
    return 20.0f;
}

// Show a burst of rays made of one picture mirrored into four quarters.
void mstory4_RayBurstCreate(void) {
    s32 i;
    s32 j;

    mstory4_RayBurstSprId = espFileLoad(0x1D0028);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            mstory4_RayBurstSprs[i][j] = InitEspriteSlot(mstory4_RayBurstSprId, 0, 0);
            espPosSet(mstory4_RayBurstSprs[i][j], j * 160 + 80, i * 120 + 60);
            espAttrSet(mstory4_RayBurstSprs[i][j], 0x4000);
        }
    }
    espAttrSet(mstory4_RayBurstSprs[0][1], 1);
    espAttrSet(mstory4_RayBurstSprs[1][0], 2);
    espAttrSet(mstory4_RayBurstSprs[1][1], 3);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            espDispOn(mstory4_RayBurstSprs[i][j]);
        }
    }
}

// Free the burst of rays.
void mstory4_RayBurstKill(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            espDispOff(mstory4_RayBurstSprs[i][j]);
            espKill(mstory4_RayBurstSprs[i][j]);
        }
    }
    HuSprKill(mstory4_RayBurstSprId);
}

// Create the ending's eight full-screen pictures, hidden: sky, a toy-like castle, the fade
// through white and the painted castle.
void mstory4_EndPictureCreate(void) {
    s32 i;
    s16 spr;

    for (i = 0; i < 8; i++) {
        mstory4_EndPictureSprIds[i] = spr = espFileLoad(mstory4_EndPictureFiles[i]);
        mstory4_EndPictureSprs[i] = InitEspriteSlot(spr, 0, 0);
        espPosSet(mstory4_EndPictureSprs[i], 160, 120);
        espAttrSet(mstory4_EndPictureSprs[i], 0x4000);
        espDispOff(mstory4_EndPictureSprs[i]);
    }
}

// Show one of the ending pictures.
void mstory4_EndPictureShow(s32 index) {
    espDispOn(mstory4_EndPictureSprs[index]);
}

// Hide one of the ending pictures.
void mstory4_EndPictureHide(s32 index) {
    espDispOff(mstory4_EndPictureSprs[index]);
}

// Set the opacity of one of the ending pictures.
void mstory4_EndPictureAlphaSet(s32 index, s16 level) {
    espTPLvlSet(mstory4_EndPictureSprs[index], level);
}

// Free all the ending pictures.
void mstory4_EndPictureKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        espDispOff(mstory4_EndPictureSprs[i]);
        espKill(mstory4_EndPictureSprs[i]);
        HuSprKill(mstory4_EndPictureSprIds[i]);
    }
    HuPrcSleep(3);
}

// Free the first seven ending pictures one after another.
void mstory4_EndPictureKillEach(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        espDispOff(mstory4_EndPictureSprs[i]);
        espKill(mstory4_EndPictureSprs[i]);
        HuSprKill(mstory4_EndPictureSprIds[i]);
        HuPrcSleep(3);
    }
}

// Free the last ending picture.
void mstory4_EndPictureKillLast(void) {
    u16 *sprId = &mstory4_EndPictureSprLast;

    espDispOff(*sprId);
    espKill(*sprId);
    HuSprKill(mstory4_EndPictureSprIdLast);
}

// Hide the player's character.
void mstory4_PlayerHide(void) {
    omObjData *obj = mstory4_CastEnding[0].obj;

    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
}

// Show the player's character.
void mstory4_PlayerShow(void) {
    omObjData *obj = mstory4_CastEnding[0].obj;

    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
}

// Hide Tumble and remove the extra models.
void mstory4_TumbleHide(void) {
    omObjData *obj = mstory4_TumbleObj;

    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelKill(obj->model[1]);
    Hu3DModelKill(obj->model[3]);
    Hu3DModelKill(obj->model[4]);
    Hu3DModelKill(obj->model[5]);
}

const char mstory4_LightHookName[] = "c221_000-body";

const s32 mstory4_EndPictureFiles[] = { 0x1D0017, 0x1D0015, 0x1D0018, 0x1D0019, 0x1D001A, 0x1D001B, 0x1D001C, 0x1D0016 };

const char mstory4_EyeXFormat[16] = "POSX   :[%f]";
const char mstory4_EyeYFormat[16] = "POSY   :[%f]";
const char mstory4_EyeZFormat[16] = "POSZ   :[%f]";
const char mstory4_TargetXFormat[16] = "INTERX :[%f]";
const char mstory4_TargetYFormat[16] = "INTERY :[%f]";
const char mstory4_TargetZFormat[16] = "INTERZ :[%f]";

// Developer aid: move the camera with the first controller.
void mstory4_DebugCameraControl(void) {
    while (TRUE) {
        if (D_800CDA7C_main[0] & 0x2000) {
            if (D_800CDA7C_main[0] & 0x100) {
                mstory4_CameraEye.x -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 0x200) {
                mstory4_CameraEye.x += 10.0f;
            }
        } else {
            if (D_800CDA7C_main[0] & 0x800) {
                mstory4_CameraEye.z -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 0x400) {
                mstory4_CameraEye.z += 10.0f;
            }
            if (D_800CDA7C_main[0] & 0x100) {
                mstory4_CameraEye.y -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 0x200) {
                mstory4_CameraEye.y += 10.0f;
            }
        }
        if (D_800CDA7C_main[0] & 0x2000) {
            if (D_800CDA7C_main[0] & 1) {
                mstory4_CameraTarget.x -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 2) {
                mstory4_CameraTarget.x += 10.0f;
            }
        } else {
            if (D_800CDA7C_main[0] & 8) {
                mstory4_CameraTarget.z -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 4) {
                mstory4_CameraTarget.z += 10.0f;
            }
            if (D_800CDA7C_main[0] & 1) {
                mstory4_CameraTarget.y -= 10.0f;
            }
            if (D_800CDA7C_main[0] & 2) {
                mstory4_CameraTarget.y += 10.0f;
            }
        }
        sprintf(D_800D5218_main, mstory4_EyeXFormat, mstory4_CameraEye.x);
        print8(24, 128, D_800D5218_main);
        sprintf(D_800D5218_main, mstory4_EyeYFormat, mstory4_CameraEye.y);
        print8(24, 136, D_800D5218_main);
        sprintf(D_800D5218_main, mstory4_EyeZFormat, mstory4_CameraEye.z);
        print8(24, 144, D_800D5218_main);
        sprintf(D_800D5218_main, mstory4_TargetXFormat, mstory4_CameraTarget.x);
        print8(24, 160, D_800D5218_main);
        sprintf(D_800D5218_main, mstory4_TargetYFormat, mstory4_CameraTarget.y);
        print8(24, 168, D_800D5218_main);
        sprintf(D_800D5218_main, mstory4_TargetZFormat, mstory4_CameraTarget.z);
        print8(24, 176, D_800D5218_main);
        HuPrcVSleep();
    }
}

// Part of the closing script: the light flies up into the sky.
void mstory4_ScriptLightRise(void) {
    omObjData *obj;

    obj = mstory4_TumbleObj;
    mstory4_EndPictureShow(1);
    mstory4_CameraEye.x = 1720.0f;
    mstory4_CameraEye.y = 4000.0f;
    mstory4_CameraEye.z = 4000.0f;
    mstory4_CameraTarget.x = 140.0f;
    mstory4_CameraTarget.y = 1000.0f;
    mstory4_CameraTarget.z = 500.0f;
    HuPrcVSleep();
    Hu3DModelPosSet(obj->model[6], 0.0f, 0.0f, 0.0f);
    HuAudFXPlay(0x225);
    mstory4_LightFlyTo(obj, 0.0f, 3000.0f, 0.0f, 100, 0);
}

s16 mstory4_ParticleCreate(s32 dataNum, s32 attr);
void mstory4_ParticleSpeedSet(s16 modelId, f32 x, f32 y, f32 z);
void mstory4_ParticleRangeSet(s16 model, f32 value);

// Part of the closing script: the light moves with a trail of particles.
void mstory4_ScriptLightBurst(void) {
    omObjData *obj;
    s16 model;
    s32 i;
    f32 speed;
    MStory4Motion *mot;
    obj = mstory4_TumbleObj;
    mstory4_ParticleModel = mstory4_ParticleCreate(0xB0004, 0x689);
    mstory4_ParticleSpeedSet(mstory4_ParticleModel, 7.0f, 50.0f, 12.0f);
    mstory4_ParticleRangeSet(mstory4_ParticleModel, 120.0f);
    HuParticleFlagSet(mstory4_ParticleModel, 1, 0);
    Hu3DModelAttrChange(mstory4_ParticleModel, 4, 4);
    mstory4_EndPictureHide(1);
    mstory4_EndPictureShow(0);
    mstory4_CameraEye.x = 0.0f;
    mstory4_CameraEye.y = 0.0f;
    mstory4_CameraEye.z = 500.0f;
    mstory4_CameraTarget.x = 0.0f;
    mstory4_CameraTarget.y = 0.0f;
    mstory4_CameraTarget.z = 0.0f;
    HuPrcVSleep();
    Hu3DModelPosSet(obj->model[6], 0.0f, -100.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[6], 1.0f, 1.0f, 1.0f);
    model = obj->model[6];
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, mstory4_LightHookName, 0x4C, 0x46);
    mstory4_LightSpinTo(obj, 0.0f, 50.0f, 0.0f, 40, 0);
    speed = 0.0f;
    HuPrcSleep(20);
    mot = Hu3DModelObjGroupGet(obj->model[6], mstory4_LightHookName);
    mot->ofs2 = mot->ofs = mstory4_LightSpinAngle;
    HuAudFXPlay(0x226);
    for (i = 0; i < 80; i++) {
        if (i == 30) {
            HuParticleFlagSet(mstory4_ParticleModel, 1, 1);
            Hu3DModelAttrChange(mstory4_ParticleModel, 4, 0);
        }
        mstory4_LightSpinAngle += speed;
        speed += 1.0f;
        if (speed > 30.0f) {
            speed = 40.0f;
        }
        mot->ofs2 = mot->ofs = mstory4_LightSpinAngle;
        HuPrcVSleep();
    }
    model = obj->model[6];
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, mstory4_LightHookName, 0x4C, 0x46);
    mstory4_LightSpinAngle = 0.0f;
}

// Part of the closing script: create groups of sparkle sprites, fade through the ending
// pictures to the painted castle, then show the sparkles one by one.
void mstory4_ScriptDotsCreate(void) {
    omObjData *obj;
    void *data;
    s32 i;
    s32 j;
    s32 k;

    obj = mstory4_TumbleObj;
    data = DataRead(0x1D001D);
    k = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < mstory4_DotList[i].unk_00; j++) {
            mstory4_DotSprId = HuSprResRead(data);
            mstory4_DotSpr[k] = InitEspriteSlot(mstory4_DotSprId, 0, 1);
            espPosSet(mstory4_DotSpr[k], mstory4_DotList[i].unk_04[j][0], mstory4_DotList[i].unk_04[j][1]);
            espAttrSet(mstory4_DotSpr[k], 0x1000);
            espColorSet(mstory4_DotSpr[k], 0xFF, 0xFF, 0xDC);
            espAttrSet(mstory4_DotSpr[k], 8);
            espTPLvlSet(mstory4_DotSpr[k], 0xFF);
            espDispOff(mstory4_DotSpr[k]);
            k++;
        }
    }
    HuMemMemoryFreePerm(data);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    mstory4_EndPictureHide(0);
    mstory4_EndPictureShow(1);
    mstory4_CameraEye.x = 0.0f;
    mstory4_CameraEye.y = 40.0f;
    mstory4_CameraEye.z = 310.0f;
    mstory4_CameraTarget.x = 0.0f;
    mstory4_CameraTarget.y = -270.0f;
    mstory4_CameraTarget.z = -180.0f;
    HuPrcVSleep();
    HuPrcSleep(90);
    HuParticleFlagSet(mstory4_ParticleModel, 1, 0);
    HuPrcSleep(10);
    HuAudFXPlay(0x24E);
    for (j = 1; j < 7; j++) {
        mstory4_EndPictureShow(j + 1);
        mstory4_EndPictureAlphaSet(j + 1, 0);
        for (i = 0; i < mstory4_DotGroupSizeList[j]; i++) {
            mstory4_EndPictureAlphaSet(j + 1, 256.0f / mstory4_DotGroupSizeList[j] * i);
            HuPrcVSleep();
        }
        mstory4_EndPictureHide(j);
        mstory4_EndPictureAlphaSet(j + 1, 0x100);
    }
    HuAudFXPlay(0x227);
    k = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < mstory4_DotList[i].unk_00; j++) {
            espAnimFrameSet(mstory4_DotSpr[k], 0, 0);
            espAnimTypeSet(mstory4_DotSpr[k], 1);
            espDispOn(mstory4_DotSpr[k]);
            HuPrcSleep(1);
            k++;
        }
    }
    mstory4_EndPictureKillEach();
    HuPrcSleep(129);
}

void espDispOff(u16);           /* extern */
void espAnimFrameSet(u16, s32, s32); /* extern */
void espAnimTypeSet(u16, s32);      /* extern */
void espKill(u16);
void HuCharTexAnimStart(s16, s16, s16, s16);
;
void Hu3DModelRotSet(s16, f32, f32, f32);                    /* extern */
void MBDBackArchiveInit(Addr *);                          /* extern */
void MBDBackCreate(s32, s32);                                /* extern */
void mstory4_MesWinShow(void);                            /* extern */
void mstory4_MesWinHide(void);                            /* extern */
void mstory4_MesSay(s32);                             /* extern */
void mstory4_ObjMoveToXYZEx(void *, f32, f32, f32, s32, s32); /* extern */
void mstory4_ObjRotToXYZ(omObjData *, f32, f32, f32, s32);
void mstory4_MotionEndWait(s16);                             /* extern */
void mstory4_LightMoveTo(void *, f32, f32, f32, s32, s32); /* extern */
void mstory4_EndPictureHide(s32);                             /* extern */
void mstory4_EndPictureKillLast(void);                            /* extern */
void mstory4_PlayerShow(void);                            /* extern */
void mstory4_WinnerSpriteCreate(void);                            /* extern */
void mstory4_FireworkCreate(f32, f32, f32, s16);              /* extern */
void mstory4_VoiceStartEnding(s32, s32);                        /* extern */
void mstory4_VoiceStopEnding(s32);                             /* extern */
extern Addr D_128CC60;

extern s32 mstory4_CameraMode;
extern Vec mstory4_CameraEye;
extern Vec mstory4_CameraTarget;
extern s32 mstory4_LightFloatStopF;

// Unk is defined near the top of the file

extern const Unk mstory4_DotList[6];

extern s16 mstory4_PlayerFaceAnim4Ending;
extern s16 mstory4_DotSpr[];
extern s16 mstory4_DotSprId;

// Part of the closing script: show a board with the sprites over it.
void mstory4_ScriptBoardShow(void) {
    omObjData *player;
    omObjData *tumble;
    u16 model;
    s32 i;
    s32 j;
    s32 n;
    s32 k;

    player = mstory4_CastEnding[0].obj;
    tumble = mstory4_CastEnding[1].obj;
    model = player->model[1];
    Hu3DCamSetPerspective(0, 40.0f, 80.0f, 8000.0f);
    mstory4_CameraEye.x = 0.0f;
    mstory4_CameraEye.y = 190.0f;
    mstory4_CameraEye.z = 3770.0f;
    mstory4_CameraTarget.x = 0.0f;
    mstory4_CameraTarget.y = 130.0f;
    mstory4_CameraTarget.z = 450.0f;
    mstory4_CameraMode = 1;
    k = 0;
    MBDBackArchiveInit(&D_128CC60);
    MBDBackCreate(0x20, 0);
    mstory4_EndPictureHide(7);
    for (i = 0; i < 6; i++) {
        for (j = 0; j < mstory4_DotList[i].unk_00; j++) {
            espAnimFrameSet(mstory4_DotSpr[k], 0, 0);
            espAnimTypeSet(mstory4_DotSpr[k], 1);
            espDispOff(mstory4_DotSpr[k]);
            espKill(mstory4_DotSpr[k]);
            k++;
        }
    }
    HuSprKill(mstory4_DotSprId);
    mstory4_PlayerShow();
    Hu3DMotionCopy(player->model[1], player->motion[13]);
    Hu3DMotionAttrChange(player->model[1], 2, 2);
    Hu3DModelPosSet(player->model[1], 0.0f, 0.0f, 2220.0f);
    Hu3DModelPosSet(player->model[2], 0.0f, -5.0f, 2220.0f);
    Hu3DModelRotSet(player->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(player->model[1], 1.5f, 1.5f, 1.5f);
    Hu3DModelScaleSet(player->model[2], 1.5f, 1.5f, 1.5f);
    HuPrcVSleep();
    mstory4_EndPictureKillLast();
    HuPrcSleep(30);
    Hu3DModelAttrChange(tumble->model[6], 4, 0);
    Hu3DModelPosSet(tumble->model[6], 0.0f, 1000.0f, 2120.0f);
    Hu3DModelRotSet(tumble->model[6], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(tumble->model[6], 1.5f, 1.5f, 1.5f);
    mstory4_LightMoveTo(tumble, 0.0f, 400.0f, 2120.0f, 60, 0);
    mstory4_LightFloatStopF = 0;
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    mstory4_ObjRotToXYZ(player, 0.0f, 180.0f, 0.0f, 8);
    HuPrcSleep(20);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A7E);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[4]].unk02, 0, 10, 0);
    mstory4_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    mstory4_ObjRotToXYZ(player, 0.0f, 0.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[11]].unk02, 0, 10, 2);
    mstory4_VoiceStartEnding(0, 0x1F);
    mstory4_ObjMoveToXYZEx(player, 0.0f, 0.0f, 2930.0f, 40, 0);
    mstory4_VoiceStopEnding(0);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    CharFXPlay(0x2C6, GwStory.unk1);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(model, 2, GwStory.unk1, mstory4_PlayerFaceAnim4Ending);
    mstory4_LightMoveTo(tumble, 0.0f, 400.0f, 2500.0f, 20, 0);
    mstory4_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[player->motion[3]].unk02, 0, 10, 2);
    mstory4_WinnerSpriteCreate();
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        mstory4_FireworkCreate(0.0f, 400.0f, 2500.0f, i << 3);
        HuPrcSleep(2);
    }
}

// Create the two sprites naming the player's character.
void mstory4_WinnerSpriteCreate(void) {
    s8 chr;
    s8 i;

    chr = GwStory.unk1;
    mstory4_WinnerSpr[0] = InitEspriteSlot(espFileLoad(mstory4_WinnerSprList[chr]), 0, 0);
    mstory4_WinnerSpr[1] = InitEspriteSlot(espFileLoad(0x1D001E), 0, 0);
    for (i = 0; i < 2; i++) {
        espPosSet(mstory4_WinnerSpr[i], mstory4_WinnerPosList[chr][i] + mstory4_WinnerPosOffsetList[i] / 2, 0xC2);
    }
}

// Create a particle emitter and its object.
s16 mstory4_ParticleCreate(s32 dataNum, s32 attr) {
    omObjData *obj;
    s16 modelId;
    HmfModelData_UnkBC_Struct *setup;
    f32 zero;

    obj = omAddObj(1000, 0, 0, -1, mstory4_ParticleObjUpdate);

    modelId = mstory4_ParticleModelCreate(dataNum, attr);
    obj->work[0] = modelId;

    setup = HmfModelData[modelId].unkBC;

    zero = 0.0f;
    *(f32 *)((u8 *)setup + 0x24) = zero;
    *(f32 *)((u8 *)setup + 0x20) = zero;
    *(f32 *)((u8 *)setup + 0x1C) = zero;

    setup->unk04 |= 1;

    *(f32 *)((u8 *)setup + 0x10) = 100.0f;
    *(f32 *)((u8 *)setup + 0x14) = -1.0f;

    return modelId;
}

// Set an emitter's position.
void mstory4_ParticlePosSet(s16 model, s32 x, s32 y, s32 z) {
    MStory4ModelWork *work = (MStory4ModelWork *)HmfModelData[model].unkBC;

    work->unk1C = x;
    work->unk20 = y;
    work->unk24 = z;
}

// Set how long an emitter keeps emitting.
void mstory4_ParticleTimerSet(s16 model, s16 value) {
    MStory4ModelWork *work = (MStory4ModelWork *)HmfModelData[model].unkBC;

    work->unk14 = value;
}

// Set an emitter's range.
void mstory4_ParticleRangeSet(s16 model, f32 value) {
    MStory4ModelWork *work = (MStory4ModelWork *)HmfModelData[model].unkBC;

    work->unk10 = value;
}

// Set the display setting of an emitter model.
void mstory4_ParticleLayerSet(s16 model) {
    HuParticleFlagSet(model, 5, 4);
}

// Emit from an emitter and delete it when its particles are gone.
void mstory4_ParticleObjUpdate(omObjData *obj) {
    s16 model = obj->work[0];
    ParticleHmf *hmf = (ParticleHmf *)HmfModelData[model].hmf;
    ParticleSetup *setup = (ParticleSetup *)HmfModelData[model].unkBC;
    ParticleEntry *entry;
    s16 i;
    f32 x;
    f32 z;

    if (setup->flags & 4) {
        entry = setup->entries;
        for (i = 0; i < hmf->count; i++, entry++) {
            if (entry->unk04 > 0.0f) {
                break;
            }
        }
        if (i == hmf->count) {
            Hu3DModelKill(model);
            omDelObj(obj);
            return;
        }
        setup->flags &= ~1;
    }

    if (setup->timer >= 0.0f) {
        setup->timer -= 1.0f;
        if (setup->timer <= 0.0f) {
            setup->flags &= ~1;
        }
    }

    if (setup->flags & 1) {
        x = rand8() * setup->range / 256.0f - setup->range / 2.0f;
        z = rand8() * setup->range / 256.0f - setup->range / 2.0f;
        mstory4_ParticleEmit(model, x + setup->pos.x, setup->pos.y, z + setup->pos.z);
    }
}

// Start one free particle at a point.
s32 mstory4_ParticleEmit(s16 modelId, f32 x, f32 y, f32 z) {
    s16 i;
    u8 *hmfData;
    u8 *modelSetup;
    u8 *entry;
    f32 base;
    f32 value;
    u8 random;

    hmfData = (u8 *)HmfModelData[modelId].hmf;
    modelSetup = (u8 *)HmfModelData[modelId].unkBC;
    entry = *(u8 **)(modelSetup + 0x58);

    i = 0;
    if (*(s16 *)(hmfData + 0x1A) > 0) {
        do {
            if (*(f32 *)(entry + 0x04) <= 0.0f) {
                *(f32 *)(entry + 0x0C) = x;
                *(f32 *)(entry + 0x10) = y;
                *(f32 *)(entry + 0x14) = z;

                random = rand8();
                base = *(f32 *)(modelSetup + 0x08);

                value = (base * 0.7f) +
                        ((base * 0.3f) *
                         ((f32)((random % 10) + 1) * 0.1f));

                *(f32 *)(entry + 0x08) = value;
                *(f32 *)(entry + 0x04) = value;
                return 1;
            }

            i++;
            entry += 0x30;
        } while (i < *(s16 *)(hmfData + 0x1A));
    }

    return 0;
}

// Set the speed, size and starting direction of the particles.
void mstory4_ParticleSpeedSet(s16 modelId, f32 x, f32 y, f32 z) {
    s16 i;
    u8 *hmfData;
    u8 *modelSetup;
    u8 *entry;

    hmfData = (u8 *)HmfModelData[modelId].hmf;
    modelSetup = (u8 *)HmfModelData[modelId].unkBC;
    entry = *(u8 **)(modelSetup + 0x58);

    *(f32 *)(modelSetup + 0x08) = x;
    *(f32 *)(modelSetup + 0x0C) = y;

    i = 0;
    if (*(s16 *)(hmfData + 0x1A) > 0) {
        do {
            *(f32 *)(entry + 0x1C) = -z;
            i++;
            entry += 0x30;
        } while (i < *(s16 *)(hmfData + 0x1A));
    }
}

// Create the model of an emitter with all particles off.
s16 mstory4_ParticleModelCreate(s32 dataNum, s32 attr) {
    s16 modelId;
    s16 i;
    f32 zero;
    f32 negTen;
    u8 *modelSetup;
    u8 *hmfData;
    u8 *entry;

    modelId = mstory4_ParticleHmfCreate(dataNum, attr);
    HuParticleSetup(modelId, -1, 0, mstory4_ParticleHook);

    hmfData = (u8 *)HmfModelData[modelId].hmf;
    modelSetup = (u8 *)HmfModelData[modelId].unkBC;
    entry = *(u8 **)(modelSetup + 0x58);

    *(f32 *)(modelSetup + 0x08) = 5.0f;
    *(f32 *)(modelSetup + 0x0C) = 20.0f;
    i = 0;
    if (*(s16 *)(hmfData + 0x1A) > 0) {
        zero = 0.0f;
        negTen = -10.0f;
        do {
            *(f32 *)(entry + 0x14) = zero;
            *(f32 *)(entry + 0x10) = zero;
            *(f32 *)(entry + 0x0C) = zero;
            *(f32 *)(entry + 0x20) = zero;
            *(f32 *)(entry + 0x18) = zero;
            *(f32 *)(entry + 0x1C) = negTen;
            *(f32 *)(entry + 0x08) = zero;
            *(f32 *)(entry + 0x04) = zero;
            i++;
            entry += 0x30;
        } while (i < *(s16 *)(hmfData + 0x1A));
    }

    return modelId;
}

// Move and fade the particles each frame.
void mstory4_ParticleHook(s16 model) {
    ParticleHmf *hmf = (ParticleHmf *)HmfModelData[model].hmf;
    PtclWork *work = (PtclWork *)HmfModelData[model].unkBC;
    PtclEnt *ent = work->entries;
    s16 n = hmf->count;
    s16 i;

    for (i = 0; i < n; i++, ent++) {
        if (ent->life > 0.0f) {
            ent->pos.x = ent->pos.x * 0.04f + ent->vel.x + ent->pos.x;
            ent->pos.y += ent->vel.y;
            ent->pos.z = ent->pos.z * 0.04f + ent->vel.z + ent->pos.z;
            ent->life -= work->decay / work->decayDiv;
            if (ent->life <= 0.0f) {
                ent->life = 0.0f;
            }
            ent->scale = (mstory4_SparkScaleList[(work->tick + i) & 3] * 0.15f + 1.0f) * ent->life;
        }
    }
    work->tick++;
}

// Create the particle model itself.
s16 mstory4_ParticleHmfCreate(s32 dataNum, s32 attr) {
    s16 modelId;

    modelId = ModelRead3(dataNum, attr);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(modelId, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(modelId);
    Hu3DModelVtxBufferCopy(modelId);
    Hu3DModelDynamicFree(modelId);
    return modelId;
}

// Tumble hops once on the spot while turning.
void mstory4_TumbleStep4Ending(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec base;
    Vec rot;
    f32 step;
    f32 y;
    s32 i;

    base.x = HmfModelData[model].pos.x;
    base.y = HmfModelData[model].pos.y;
    base.z = HmfModelData[model].pos.z;
    pos.y = HmfModelData[model].pos.y;
    rot.x = HmfModelData[model].rot.x;
    rot.y = HmfModelData[model].rot.y;
    rot.z = HmfModelData[model].rot.z;
    step = (230.0f - rot.y) / 12.0f;
    for (i = 0; i < 12; i++) {
        pos.x = HmfModelData[model].pos.x;
        pos.z = HmfModelData[model].pos.z;
        y = sindf(i * 15.0f) * 80.0f;
        rot.y += step;
        Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
        Hu3DModelRotSet(model, rot.x, y + rot.y, rot.z);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, base.x, base.y, base.z);
    mstory4_TumbleStepFuncEnding = mstory4_IdleStepEnding;
}

// Wait, then tilt and turn Tumble.
void mstory4_TumbleStep5Ending(omObjData *obj) {
    HuPrcSleep(30);
    mstory4_ObjRotToXYZ(obj, -30.0f, -45.0f, 0.0f, 30);
    mstory4_TumbleStepFuncEnding = mstory4_IdleStepEnding;
}

// Start one firework at a position.
void mstory4_FireworkCreate(f32 x, f32 y, f32 z, s16 time) {
    Process *process = omAddPrcObj(mstory4_FireworkProc, 0x3F00, 0x2000, 0);
    MStory4PosWork *work = HuMemAllocTag(sizeof(MStory4PosWork), 0x7918);

    process->user_data = work;
    work->pos.x = x;
    work->pos.y = y;
    work->pos.z = z;
    work->unk_02 = time;
    work->unk_00 = 0;
}

// Process: a firework rises, bursts and fades.
void mstory4_FireworkProc(void) {
    MStory4PosWork *work = HuPrcCurrentGet()->user_data;
    s16 models[3];
    s16 model;
    HmfData *hmf;
    HmfModelData_Unk64_Unk60_Unk54_Struct *face;
    PtclEnt *ent;
    s16 num;
    s16 n;
    s16 i;
    s16 j;
    f32 rangeX;
    f32 rangeY;
    f32 rangeZ;
    f32 t;
    f32 x;
    f32 y;
    f32 z;

    model = ModelRead3(0xB0034, 0x28C);
    models[0] = model;
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    hmf = HmfModelData[model].hmf;
    for (j = 0; j < hmf->unk10; j++) {
        num = hmf->unk60[j].unk22;
        face = hmf->unk60[j].unk54;
        for (i = 0; i < num; i++, face++) {
            face->unk00 |= 0x80;
        }
    }
    HuPrcVSleep();
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, mstory4_FireworkHook);
    HuParticleFlagSet(model, 8, 8);
    HuParticleCountSet(model, 0);
    ent = ((PtclWork *)HmfModelData[model].unkBC)->entries;
    n = hmf->unk1A;
    for (i = 0; i < n; i++, ent++) {
        ent->scale = ent->pos.x = ent->pos.y = ent->pos.z = 0.0f;
    }
    HuPrcVSleep();
    models[1] = ModelRead3(0xB004B, 0x29D);
    Hu3DMotionAttrChange(models[1], 2, 2);
    Hu3DModelScaleSet(models[1], 0.2f, 0.2f, 0.2f);
    models[2] = ModelRead3(0xB004C, 0x29D);
    Hu3DModelScaleSet(models[2], 0.4f, 0.4f, 0.4f);
    HuPrcSleep(work->unk_02);
    Hu3DModelAttrChange(model, 4, 0);
    while (TRUE) {
        HuPrcVSleep();
        rangeX = (rand8() & 0xFF) * 50 >> 8;
        rangeX = (rangeX + 100.0f) * mstory4_SparkSide;
        rangeY = ((rand8() & 0xFF) * 150 >> 8) + 50;
        rangeZ = (rand8() & 0xFF) * 150 >> 8;
        rangeX *= 2.0f;
        rangeY *= 2.0f;
        rangeZ *= 2.0f;
        mstory4_SparkSide *= -1;
        Hu3DModelAttrChange(models[1], 4, 0);
        for (i = 0; i < 21; i++) {
            t = i / 20.0f;
            x = rangeX * sindf(t * 90.0f) + work->pos.x;
            y = rangeY * sindf(t * 135.0f + 45.0f) - rangeY * sindf(45.0f) + work->pos.y;
            z = rangeZ * sindf(t * 90.0f) + work->pos.z;
            Hu3DModelPosSet(models[1], x, y, z);
            HuPrcVSleep();
        }
        Hu3DModelAttrChange(models[1], 4, 4);
        HuPrcSleep(5);
        if (rand8() & 3) {
            Hu3DModelAttrChange(models[2], 4, 0);
            Hu3DMotionTimeSet(models[2], 0.0f);
            Hu3DMotionSpeedSet(models[2], 3.0f);
            Hu3DModelPosSet(models[2], x, y, z);
            for (i = 0; i < 8; i++) {
                mstory4_FireworkEmit(model, x, y, z, n / 8, i & 3);
                HuPrcVSleep();
            }
            Hu3DModelAttrChange(models[2], 4, 4);
        } else {
            for (i = 0; i < 8; i++) {
                mstory4_FireworkEmit(model, x, y, z, n / 8, i & 3);
                HuPrcVSleep();
            }
        }
        HuPrcSleep(25);
    }
}

// Send out a ring of sparks.
void mstory4_FireworkEmit(s16 model, f32 x, f32 y, f32 z, s16 count, s32 tilted) {
    f32 step = 360.0f / count;
    HmfData *hmf = HmfModelData[model].hmf;
    PtclEnt *ent = ((PtclWork *)HmfModelData[model].unkBC)->entries;
    u16 n = hmf->unk1A;
    f32 ax;
    f32 ay;
    f32 az;
    f32 len;
    f32 ang;
    s16 frame;
    s16 i;
    s16 j;

    if (tilted) {
        while (TRUE) {
            ax = (rand8() & 0xFF) - 0x80;
            ay = (rand8() & 0xFF) - 0x80;
            az = (rand8() & 0xFF) - 0x80;
            len = ax * ax + ay * ay + az * az;
            if (len != 0.0f) {
                break;
            }
        }
    } else {
        ax = 0.0f;
        ay = 0.0f;
        az = 1.0f;
        len = 1.0f;
    }
    len = HuSqrtf(len);
    ax /= len;
    ay /= len;
    az /= len;
    frame = (u8)(rand8() & 3);
    for (i = 0, j = 0; j < (s16)n; j++, ent++) {
        if (ent->scale <= 0.0f) {
            ent->pos.x = x;
            ent->pos.y = y;
            ent->pos.z = z;
            ang = step * i;
            ent->vel.x = ax * ay * (1.0f - cosdf(ang)) - az * sindf(ang);
            ent->vel.y = ay * ay + (1.0f - ay * ay) * cosdf(ang);
            ent->vel.z = ay * az * (1.0f - cosdf(ang)) + ax * sindf(ang);
            ent->frame = frame;
            ent->anim = 0.0f;
            ent->scale = 1.0f;
            ent->life = 20.0f;
            if (++i >= count) {
                break;
            }
        }
    }
}

// Color and move the sparks each frame.
void mstory4_FireworkHook(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    PtclWork *work = (PtclWork *)HmfModelData[model].unkBC;
    PtclEnt *ent;
    u16 n;
    s16 i;
    s16 k;
    f32 vx, vy, vz;

    if (work->unk00 == -1) {
        n = hmf->unk1A;
    } else {
        n = hmf->unk60[work->unk00].unk2E;
    }
    ent = work->entries;
    if (work->tick >= 50) {
        if (!(work->flags & 1)) {
            return;
        }
        work->tick = 0;
    }
    for (i = 0; i < (s16)n; i++, ent++) {
        if (ent->scale > 0.0f) {
            k = (s16)ent->frame;
            ent->anim += 1.0f;
            ent->r = mstory4_FireworkColorList[k * 3 + 0];
            ent->g = mstory4_FireworkColorList[k * 3 + 1];
            ent->b = mstory4_FireworkColorList[k * 3 + 2];
            vx = ent->vel.x * ent->life;
            vy = ent->vel.y * ent->life;
            vz = ent->vel.z * ent->life;
            ent->pos.x += vx;
            ent->pos.y += vy;
            ent->pos.z += vz;
            ent->life *= 0.9f;
            ent->scale -= 0.05f;
        }
    }
}

// Start a repeating voice for the player's character (cast slot 0).
void mstory4_VoiceStartEnding(s32 voiceNo, s32 seId) {
    if (mstory4_VoiceEnding[voiceNo].active == 0) {
        mstory4_VoiceEnding[voiceNo].active = 1;
        *(s32 *)mstory4_VoiceEnding[voiceNo].unk04 = seId;
        if (voiceNo == 0) {
            mstory4_VoiceHandle = CharFXPlay(seId, GwStory.unk1);
        }
    }
}

// Stop the repeating voice of a cast slot.
void mstory4_VoiceStopEnding(s32 index) {
    if (mstory4_VoiceEnding[index].active == 1) {
        mstory4_VoiceEnding[index].active = 0;
        if (index == 0) {
            HuAudFXStop(mstory4_VoiceEnding[0].seNo);
        }
    }
}

// Process: play the player's voice again each time its motion restarts.
void mstory4_VoiceProcEnding(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 3; i++) {
            if (mstory4_CastEnding[i].voiceOn == 1 && HmfModelData[mstory4_CastEnding[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory4_CastEnding[i].voiceSe;
                if (i == 0) {
                    mstory4_VoiceHandle = CharFXPlay(se, GwStory.unk1);
                }
            }
        }
        HuPrcVSleep();
    }
}

const Unk mstory4_DotList[6] = {
    { 4, { 0, 0 }, (void *)0x80111BA4 },
    { 5, { 0, 0 }, (void *)0x80111BB4 },
    { 4, { 0, 0 }, (void *)0x80111BC8 },
    { 3, { 0, 0 }, (void *)0x80111BD8 },
    { 3, { 0, 0 }, (void *)0x80111BE4 },
    { 3, { 0, 0 }, (void *)0x80111BF0 },
};

const s32 mstory4_DotGroupSizeList[] = { 8, 8, 8, 8, 8, 8, 24 };

const s32 mstory4_WinnerSprList[] = { 0x1D001F, 0x1D0020, 0x1D0021, 0x1D0022, 0x1D0023, 0x1D0024, 0x1D001F, 0x1D001F };

const s16 mstory4_WinnerPosList[][2] = { { 25, 98 }, { 25, 92 }, { 25, 100 }, { 25, 97 }, { 25, 98 }, { 25, 81 }, { 25, 98 }, { 25, 98 } };

const s16 mstory4_WinnerPosOffsetList[] = { 78, 190, 0, 0, 0, 0 };
