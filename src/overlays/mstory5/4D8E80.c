#include "common.h"
u8 HuSprAnimDataLoad(s32);

void mstory5_DaisyVoiceRaiseStepMario();
extern Vec mstory5_StampStepMarioPathPoints;
extern Vec mstory5_TumbleStepMario6Rot;
extern const Vec mstory5_TumbleStepPeach2Dest;
extern const Vec mstory5_TumbleStepPeach2Dest2;
extern const Vec mstory5_TumbleStepPeach2Dest3;
extern const Vec mstory5_TumbleStepPeach2Rot;
extern const Vec mstory5_BowserStepPeach1Dest;
extern const Vec mstory5_BowserStepPeach1Dest2;
extern const Vec mstory5_BowserStepPeach1Dest3;
extern const Vec mstory5_BowserStepPeach1Rot;
extern const Vec mstory5_BowserStepPeach1Rot2;
extern const Vec mstory5_BowserStepPeach1Rot3;
extern const Vec mstory5_BowserStepPeach1Dest4;
void mstory5_FlameBreathStepPeach(void);
void mstory5_BabyBowserStepPeach1(omObjData *obj);
void mstory5_BabyBowserCopyStepPeach1(omObjData *obj);
extern void (*mstory5_FlameStepFuncPeach)(void);
typedef struct MsObjSlot5 {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot5;
extern MsObjSlot5 mstory5_StarActorMario[];
extern s16 mstory5_ShadowModelPeach;
void mstory5_PlayerProcPeach(void);
void mstory5_TumbleProcPeach(void);
void mstory5_RivalProcPeach(void);
void mstory5_FlameProcPeach(void);
void mstory5_BowserProcPeach(void);
void mstory5_BabyBowserProcPeach(void);
void mstory5_BabyBowserCopyProcPeach(void);
void mstory5_StarProcPeach(void);
void mstory5_StarFloatPeach1(void);
void mstory5_StampProcPeach(void);
void mstory5_VoiceProcPeach(void);
void mstory5_MesWinCreate(void);
typedef struct MStory5Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory5Motion;
typedef struct MStory5Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory5Cast; // sizeof 0x18
f32 HuCurveInterp(f32 *, f32 *, f32);
typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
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
extern s32 mstory5_StampCardDoneF;
extern s32 mstory5_SceneState;
extern s16 mstory5_MesWin;
extern s16 mstory5_DoorModel;
extern u16 mstory5_CourtyardSpr;
void mstory5_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory5_ObjMoveToBEx(omObjData *, Vec *, s32, s32);
void mstory5_StarEyesASwapMario(void);
void mstory5_StarEyesBSwapMario(void);
extern MStory5Cast mstory5_ActorsMario[];
typedef struct MStory5ObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
} MStory5ObjSlot;
extern MStory5ObjSlot mstory5_DaisyActorMario;
void mstory5_ObjFaceMario(omObjData *arg0, omObjData *arg1);
void mstory5_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory5_StampCardStamp;
void mstory5_StampCardProc(void);
typedef struct PathHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *segs;
} PathHeader;
extern Vec mstory5_PlayerStepMario3Rot;
extern void (*mstory5_PlayerStepFuncMario)(void);
void mstory5_IdleStepMario(void);
extern Vec mstory5_StarStepMario6Rot;
extern void (*mstory5_StarStepFuncMario)(void);
extern Vec mstory5_StarStepMario10Rot;
extern void (*mstory5_StarStepFuncMario)(void);
extern const Vec mstory5_PlayerStepPeach3Rot;
extern void (*mstory5_PlayerStepFuncPeach)(void);
void mstory5_IdleStepPeach(void);
extern const Vec mstory5_PlayerStepPeach4Rot;
extern void (*mstory5_PlayerStepFuncPeach)(void);
extern const Vec mstory5_StarStepPeach2Rot;
extern void (*mstory5_StarStepFuncPeach)(void);
extern void (*mstory5_TumbleStepFuncMario)();
s32 mstory5_MotionEndCheck(s16 model);
extern s16 mstory5_TumbleFaceSlotPeach;
extern s16 mstory5_TumbleFaceAnimIdPeach_3;
extern void (*mstory5_TumbleStepFuncPeach)(void);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void espAttrSet(u16, u16);
extern s32 mstory5_StarFloatFPeach;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_StarActorPeach;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory5_CameraPos;
extern Vec mstory5_CameraTarget;
extern Vec mstory5_CameraUp;
extern HmfModel *HmfModelData;
extern s32 mstory5_ControllerNo;
typedef struct MStory5Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
} MStory5Actor;
extern MStory5Actor mstory5_ScriptAActorMario;
extern MStory5Actor mstory5_ScriptBActorMario;
extern s32 mstory5_BowserFlagsMario[];
extern void (*mstory5_ScriptAStepFuncMario)(void);
extern s8 mstory5_ExitStartedF;
void SLSaveCommon(s32);
extern void (*mstory5_DaisyStepFuncMario)(void);
extern void (*mstory5_ScriptBStepFuncMario)(void);
extern s32 mstory5_SeenF;
void mstory5_MainUpdate(omObjData *obj);
void mstory5_ExitWatch(omObjData *obj);
void mstory5_SceneryCreate(void);
void mstory5_CameraApply();
void mstory5_ScenePeach(void);
void mstory5_SceneMario(void);
extern s32 mstory5_StampPictureFiles[];
extern s16 mstory5_StampPicturePos[][2];
extern s16 mstory5_StampCardSprs[];
extern s16 mstory5_StampCardSparkleSprs[];
extern s16 mstory5_StampCardFadeSpr;
void mstory5_EmptyProcA(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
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
extern s16 mstory5_ShadowModelMario;
extern s16 mstory5_PuffModelMario;
void mstory5_PlayerProcMario();
void mstory5_TumbleProcMario();
void mstory5_RivalProcMario();
void mstory5_DaisyProcMario();
void mstory5_BowserProcMario();
void mstory5_BabyBowserProcMario();
void mstory5_BabyBowserCopyProcMario();
void mstory5_StarProcMario();
void mstory5_ScriptProcAMario();
void mstory5_ScriptProcBMario();
void mstory5_StampProcMario();
void mstory5_StarFloatMario1();
void mstory5_VoiceProcMario();
extern s32 CharModelFileTbl[][6];
extern s32 mstory5_PlayerMotionFiles5Mario[];
extern s32 mstory5_PlayerMotionFiles6Mario[];
extern s32 mstory5_PlayerMotionFiles7Mario[];
extern s32 mstory5_PlayerMotionFiles9Mario[];
extern s32 mstory5_PlayerMotionFiles10Mario[];
extern s16 mstory5_PlayerFaceAnimMario[4];
extern Vec mstory5_PlayerPosMario;
extern Vec mstory5_PlayerStartPosMario;
void mstory5_PlayerIdleMario1(void);
MStory5Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory5_PlayerFaceMario1(omObjData *obj);
void mstory5_TumbleStepMario2(omObjData *obj);
void mstory5_TumbleStepMario3(omObjData *obj);
void mstory5_TumbleStepMario4(omObjData *obj);
void mstory5_DaisyStepMario1(omObjData *obj);
void mstory5_StarStepMario5(omObjData *obj);
void mstory5_DaisyStepMario2(omObjData *obj);
void mstory5_BowserStepMario1(omObjData *obj);
void mstory5_BabyBowserStepMario1(omObjData *obj);
void mstory5_BabyBowserCopyStepMario1(omObjData *obj);
void mstory5_TumbleStepMario6(omObjData *obj);
void mstory5_VoiceStartMario(s32, s32);
void mstory5_VoiceStopMario(s32);
void mstory5_StampFaceMario1(s32 arg0);
extern s16 mstory5_PlayerFaceAnimsMarioFrom2[];
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_TumbleActorMario;
extern Vec mstory5_TumblePosMario;
extern Vec mstory5_TumbleStartPosMario;
extern s32 mstory5_TumbleFaceAnimMario[4];
extern s16 mstory5_TumbleFaceAnimIdMario_1;
extern s16 mstory5_TumbleFaceSlotMario;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory5_TumbleIdleMario1(void);
extern s16 mstory5_TumbleFaceAnimIdMario_2;
void mstory5_StampStepMario1(omObjData *);
extern Vec mstory5_TumbleStepMario1Dest;
extern Vec mstory5_TumbleStepMario1Rot2;
extern Vec mstory5_TumbleStepMario1Dest2;
extern Vec mstory5_TumbleStepMario1Rot3;
extern Vec mstory5_TumbleStepMario1Rot4;
extern Vec mstory5_TumbleStepMario1Rot5;
extern Vec mstory5_TumbleStepMario1Rot6;
extern Vec mstory5_TumbleStepMario1Rot;
extern Vec mstory5_TumbleStepMario1Rot7;
extern Vec mstory5_TumbleStepMario1Rot8;
void mstory5_PlayerStepMario2();
void mstory5_StarStepMario6();
void mstory5_PlayerStepMario3();
void mstory5_PlayerStepMario1();
void mstory5_IdleStepMario();
extern s16 mstory5_TumbleFaceAnimIdMario_3;
extern s16 mstory5_StarFloatStopFMario;
extern Vec mstory5_TumbleStepMario4Rot;
extern Vec mstory5_TumbleStepMario4Rot2;
extern Vec mstory5_TumbleStepMario4Rot3;
extern Vec mstory5_TumbleStepMario4Rot4;
extern Vec mstory5_TumbleStepMario4Rot5;
extern Vec mstory5_TumbleStepMario4Dest;
extern Vec mstory5_TumbleStepMario4Dest2;
extern Vec mstory5_TumbleStepMario4Dest3;
extern Vec mstory5_TumbleStepMario4Dest4;
extern s16 mstory5_TumbleFaceAnimIdMario_4;
void mstory5_StampStepMario2();
void mstory5_DaisyStepMario4();
void mstory5_PlayerStepMario5(void);
void mstory5_DaisyStepMario5();
void mstory5_TumbleFaceMario1(s32 arg0);
void mstory5_StarStepMario10(omObjData *arg0);
void mstory5_PlayerStepMario6(void);
void mstory5_DaisyStepMario6(void);
void mstory5_StarEyesASwapAgainMario(void);
extern void (*mstory5_ScriptBStepFuncMario)(void);
extern void (*mstory5_ScriptAStepFuncMario)(void);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_RivalActorMario;
extern Vec mstory5_RivalPosMario;
extern Vec mstory5_RivalStartPosMario;
void mstory5_RivalIdleMario1();
void mstory5_RivalStepMario1();
void mstory5_TumbleStepMario1();
extern Vec mstory5_DaisyPosMario;
extern Vec mstory5_DaisyStartPosMario;
extern s16 mstory5_DaisyFaceAnimMario[4];
void mstory5_DaisyIdleMario1();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_BowserActorMario;
extern Vec mstory5_BowserPosMario;
extern Vec mstory5_BowserStartPosMario;
void mstory5_BowserIdleMario1();
void mstory5_StarStepMario7();
void mstory5_StarStepMario8();
void mstory5_ScriptStepMario1();
void mstory5_DaisyStepMario3();
#define M5MOT(o, m, t, l) Hu3DMotionShiftSet((o)->model[1], HmfModelData[(o)->motion[m]].unk02, 0, t, l)
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_BabyBowserActorMario;
extern Vec mstory5_BabyBowserPosMario;
extern Vec mstory5_BabyBowserStartPosMario;
void mstory5_BabyBowserIdleMario1();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} mstory5_BabyBowserCopyActorMario;
extern Vec mstory5_BabyBowserCopyPosMario;
extern Vec mstory5_BabyBowserCopyStartPosMario;
void mstory5_BabyBowserCopyIdleMario1();
extern Vec mstory5_StarPosMario;
extern Vec mstory5_StarStartPosMario;
extern s32 mstory5_StarFloatFMario;
void mstory5_StarIdleMario1();
void Hu3DModelObjReplace(s16, char *, s16, char *);
typedef struct MStory5F3 {
    f32 v[3];
} MStory5F3;
extern MStory5F3 mstory5_StarStepMario8SpinSpeed;
extern MStory5F3 mstory5_StarStepMario8TiltSpeed;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_StampActorMario;
extern Vec mstory5_StampPosMario;
extern Vec mstory5_StampStartPosMario;
extern s32 mstory5_StampFilesMario[];
extern s16 mstory5_SparkleModelMario;
void mstory5_StampIdleMario1();
extern Vec mstory5_StampStepMarioPathPoints2[];
extern Vec mstory5_StampStepMarioPathPoints3[];
void mstory5_ObjJump(omObjData *, f32, s32);
void mstory5_PlayerStepMario4(void);
extern s16 mstory5_PlayerFaceAnim1Mario;
void HuCharTexAnimStart(s16, s16, s16, s16);
extern Vec mstory5_PlayerStepMario5Rot;
extern Vec mstory5_DaisyStepMario5Rot;
typedef struct StorySound {
    /* 0x00 */ s32 voiceOn;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 voiceHandleLo;
    /* 0x0C */ char unk0C[0xC];
} StorySound; // sizeof 0x18
extern StorySound mstory5_VoiceSlotsMario[];

// Build a smooth path through a list of points (same code as PathCreate).
PathInfo *mstory5_PathCreatePeach(Vec *pts, s16 flags) {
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

// Get the position at a point along a path (same code as PathEval).
void mstory5_PathEvalPeach(SplinePath *sp, f32 t, Vec *out) {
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
void mstory5_PathFreePeach(PathHeader *arg0) {
    HuMemFree(arg0->segs);
    HuMemFree(arg0);
}

// Start the last scene with Peach.
void mstory5_ScenePeach(void) {
    mstory5_MesWinCreate();
    mstory5_ShadowModelPeach = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory5_PlayerProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_TumbleProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_RivalProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_BowserProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_BabyBowserProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_BabyBowserCopyProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_StarProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_StarFloatPeach1, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_StampProcPeach, 0x384, 0x800, 0);
    omAddPrcObj(mstory5_FlameProcPeach, 0x384, 0x800, 0);
    omAddPrcObj(mstory5_VoiceProcPeach, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory5_ShadowModelPeach, 4, 4);
}

// Step that does nothing.
void mstory5_IdleStepPeach(void) {
}

extern MStory5Cast mstory5_ActorsPeach[];
extern const s32 mstory5_PlayerMotionFiles5Peach[];
extern const s32 mstory5_PlayerMotionFiles6Peach[];
extern const s32 mstory5_PlayerMotionFiles7Peach[];
extern const s32 mstory5_PlayerMotionFiles9Peach[];
extern s16 mstory5_PlayerFaceAnimPeach[4];
extern Vec mstory5_PlayerPosPeach;
extern const Vec mstory5_PlayerStartPosPeach;
void mstory5_PlayerIdlePeach1(void);
// Create the player character and run its steps.
void mstory5_PlayerProcPeach(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory5_ActorsPeach[0].obj = obj;
    mstory5_ActorsPeach[0].flags = 0;
    mstory5_ActorsPeach[0].voiceOn = 0;
    chr = GwStory.chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    if (GwStory.chr == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x9C));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x21));
    MotionRead(obj, 5, mstory5_PlayerMotionFiles5Peach[chr]);
    MotionRead(obj, 6, mstory5_PlayerMotionFiles6Peach[chr]);
    MotionRead(obj, 7, mstory5_PlayerMotionFiles7Peach[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory5_PlayerMotionFiles9Peach[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    mstory5_PlayerFaceAnimPeach[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory5_PlayerFaceAnimPeach[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory5_PlayerFaceAnimPeach[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory5_PlayerFaceAnimPeach[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory5_PlayerFaceAnimPeach[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory5_PlayerPosPeach = mstory5_PlayerStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_PlayerPosPeach.x, mstory5_PlayerPosPeach.y, mstory5_PlayerPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_PlayerPosPeach.x, -5.0f, mstory5_PlayerPosPeach.z);
    Hu3DModelPosSet(obj->model[4], mstory5_PlayerPosPeach.x, mstory5_PlayerPosPeach.y, mstory5_PlayerPosPeach.z);
    omPrcSetDestructor(0, mstory5_PlayerIdlePeach1);
    mstory5_ActorsPeach[0].func = mstory5_IdleStepPeach;
    while (TRUE) {
        ((void (*)(omObjData *))mstory5_ActorsPeach[0].func)(obj);
        HuPrcVSleep();
    }
}

// Step of the player character that does nothing.
void mstory5_PlayerIdlePeach1(void) {
}

const Vec mstory5_PlayerStartPosPeach = { -120.0f, 0.0f, 480.0f };

const Vec mstory5_TumbleStartPosPeach = { 38.0f, 100.0f, 214.0f };

const Vec mstory5_RivalStartPosPeach = { 150.0f, 0.0f, 384.0f };

const Vec mstory5_BowserStartPosPeach = { 800.0f, 0.0f, 380.0f };

const Vec mstory5_BabyBowserStartPosPeach = { -700.0f, 0.0f, 300.0f };

const Vec mstory5_BabyBowserCopyStartPosPeach = { -800.0f, 0.0f, 500.0f };

const Vec mstory5_StarStartPosPeach = { 0.0f, 200.0f, 150.0f };

const Vec mstory5_StampStartPosPeach = { 0.0f, 200.0f, 100.0f };

const s32 mstory5_PlayerMotionFiles5Peach[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory5_PlayerMotionFiles6Peach[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory5_PlayerMotionFiles7Peach[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory5_PlayerMotionFiles9Peach[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };


void mstory5_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory5_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory5_MotionEndWait(s16 model);
void mstory5_StampCardStart(s32 place);
s32 mstory5_StampCardDoneGet(void);
void mstory5_MesWinShow(void);
void mstory5_MesWinHide(void);
void mstory5_MesSay(s32 mesNo);
s32 mstory5_IsPlayerChr(s32 chr);
void mstory5_TumbleStepPeach2(omObjData *obj);
void mstory5_TumbleStepPeach3(omObjData *obj);
void mstory5_BowserStepPeach1(omObjData *obj);
void mstory5_StarStepPeach1(omObjData *obj);
void mstory5_VoiceStartPeach(s32, s32);
void mstory5_VoiceStopPeach(s32);
extern s16 mstory5_SparkleModelPeach;
extern s16 mstory5_PlayerFaceAnimsPeachFrom2[];

// The long middle of the Peach scene, led by the player's character: it moves between set spots,
// turns, plays motions and sounds, and carries on the conversation.
void mstory5_PlayerStepPeach1(omObjData *obj) {
    static const Vec mstory5_PlayerStepPeach1Rot = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Rot2 = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Rot3 = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1UnusedRot = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Rot4 = { 0.0f, 135.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Dest = { 230.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Dest2 = { 680.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Dest3 = { -70.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Dest4 = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory5_PlayerStepPeach1Dest5 = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory5_PlayerStepPeach1Rot5 = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Rot6 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Rot7 = { 0.0f, -26.565f, 0.0f };
    static const char mstory5_ItemHookName[] = "item_hook";
    omObjData *obj1;
    s16 model;
    s32 se;
    MStory5Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;

    HuPrcSleep(20);
    model = obj->model[1];
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, (char *)mstory5_ItemHookName);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    while (!(mstory5_ActorsPeach[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory5_ActorsPeach[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory5_SparkleModelPeach, 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x47);
    motion = Hu3DModelObjGroupGet(model, (char *)mstory5_ItemHookName);
    for (i = 0; i < 10; i++) {
        scale = sindf(i * 18.0f) * 0.8 + 1.0;
        motion->scale.x = scale;
        motion->scale.y = scale;
        motion->scale.z = scale;
        motion->scale2.x = scale;
        motion->scale2.y = scale;
        motion->scale2.z = scale;
        HuPrcVSleep();
    }
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, (char *)mstory5_ItemHookName, 0x1B, 0x45);
    mstory5_StampCardStart(3);
    while (mstory5_StampCardDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3E : 0x5B31);
    mstory5_MesWinHide();
    Hu3DMotionCopy(model, obj->motion[5]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[6]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    HuAudSeqFadeOut(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Rot, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory5_PlayerFaceAnimsPeachFrom2[0]);
    mstory5_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.chr);
    HuPrcSleep(30);
    obj1 = mstory5_ActorsPeach[6].obj;
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Rot7, 3);
    mstory5_ObjMoveTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Dest4, 5);
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Rot5, 3);
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_TumbleStepPeach3;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory5_PlayerFaceAnimsPeachFrom2[1]);
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Rot6, 3);
    mstory5_ObjMoveToEx(obj1, (Vec *)&mstory5_PlayerStepPeach1Dest5, 10, 0);
    mstory5_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Rot2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory5_PlayerFaceAnimsPeachFrom2[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3F : 0x5B32);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    mstory5_ActorsPeach[3].func = (void (*)(void))mstory5_BowserStepPeach1;
    mstory5_ActorsPeach[6].func = (void (*)(void))mstory5_StarStepPeach1;
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_TumbleStepPeach2;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Rot3, 20);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_PlayerStepPeach1Dest, 20);
    mstory5_VoiceStopPeach(0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 2)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjMoveToEx(obj, (Vec *)&mstory5_PlayerStepPeach1Dest3, 30, 0);
    mstory5_VoiceStopPeach(0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].motionNo, 0, 5, 0);
        Hu3DMotionSpeedSet(model, 5.0f);
        mstory5_MotionEndWait(model);
        Hu3DMotionCopy(model, obj->motion[9]);
        Hu3DMotionAttrChange(model, 4, 4);
        Hu3DMotionAttrChange(model, 2, 0);
        Hu3DMotionSpeedSet(model, 5.0f);
        Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
        while (HmfModelData[model].motionTime > 0.0f) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, 4, 0);
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(model, 1.0f);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Rot4, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Rot3, 15);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_PlayerStepPeach1Dest2, 30);
    mstory5_VoiceStopPeach(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_ActorsPeach[0].func = mstory5_IdleStepPeach;
}

// The player's character plays one motion to the end, waits, then goes back to standing.
void mstory5_PlayerStepPeach2(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_PlayerStepFuncPeach = mstory5_IdleStepPeach;
}

// The player's character turns to a set angle.
void mstory5_PlayerStepPeach3(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_PlayerStepPeach3Rot, 10);
    mstory5_PlayerStepFuncPeach = mstory5_IdleStepPeach;
}

// The player's character turns to a second set angle.
void mstory5_PlayerStepPeach4(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_PlayerStepPeach4Rot, 10);
    mstory5_PlayerStepFuncPeach = mstory5_IdleStepPeach;
}

const Vec mstory5_PlayerStepPeach3Rot = { 0.0f, 150.0f, 0.0f };

const Vec mstory5_PlayerStepPeach4Rot = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_TumbleActorPeach;
extern Vec mstory5_TumblePosPeach;
extern const Vec mstory5_TumbleStartPosPeach;
extern s32 mstory5_TumbleFaceAnimPeach[3];
extern s16 mstory5_TumbleFaceAnimIdPeach_1;
void mstory5_TumbleIdlePeach1(void);
// Create Tumble and run its steps.
void mstory5_TumbleProcPeach(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_TumbleActorPeach.obj = obj;
    mstory5_TumbleActorPeach.flags = 0;
    mstory5_TumbleActorPeach.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory5_TumblePosPeach = mstory5_TumbleStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_TumblePosPeach.x, mstory5_TumblePosPeach.y, mstory5_TumblePosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_TumblePosPeach.x, -5.0f, mstory5_TumblePosPeach.z);
    data = DataRead(0xA007E);
    mstory5_TumbleFaceAnimPeach[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory5_TumbleFaceAnimIdPeach_1, 1, 0);
    HmfAnimBankSet(mstory5_TumbleFaceAnimIdPeach_1, 0);
    mstory5_TumbleFaceSlotPeach = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory5_TumbleFaceAnimIdPeach_1, 0, "c204n_0_DEF");
    mstory5_TumbleFaceAnimPeach[0] = HmfAnimTbl[mstory5_TumbleFaceAnimPeach[0]].unk_00;
    data = DataRead(0xA0080);
    mstory5_TumbleFaceAnimPeach[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory5_TumbleFaceAnimPeach[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleFaceSlotPeach, mstory5_TumbleFaceAnimIdPeach_1);
    omPrcSetDestructor(0, mstory5_TumbleIdlePeach1);
    mstory5_TumbleActorPeach.func = mstory5_IdleStepPeach;
    while (TRUE) {
        mstory5_TumbleActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step of Tumble that does nothing.
void mstory5_TumbleIdlePeach1(void) {
}

const Vec mstory5_TumbleStepPeach1Rot = { -5.0f, 300.0f, 0.0f };

extern const Vec mstory5_TumbleStepPeach1Rot;
extern const Vec mstory5_TumbleStepPeach1Rot2;
extern const Vec mstory5_TumbleStepPeach1Rot3;
extern const Vec mstory5_TumbleStepPeach1Rot4;
extern const Vec mstory5_TumbleStepPeach1Rot5;
extern const Vec mstory5_TumbleStepPeach1Rot6;
extern const Vec mstory5_TumbleStepPeach1Dest;
extern const Vec mstory5_TumbleStepPeach1Dest2;
extern const Vec mstory5_TumbleStepPeach1Rot7;
extern const Vec mstory5_TumbleStepPeach1Rot8;
extern s16 mstory5_TumbleFaceAnimIdPeach_2;
void mstory5_StarStepPeach2();
void mstory5_StampStepPeach1();
const Vec mstory5_TumbleStepPeach1Rot9 = { 10.0f, 378.9f, 0.0f };

// Tumble moves to two spots and speaks, and starts the steps of the player's character, the
// Millennium Star and the Star Stamp in turn.
void mstory5_TumbleStepPeach1(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach2;
    mstory5_ActorsPeach[6].func = (void (*)(void))mstory5_StarStepPeach2;
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_TumbleStepPeach1Rot9, 30);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach1Dest2, 20);
    HuPrcSleep(30);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot4, 10);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach1Dest, 15);
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach3;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot2, 10);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleFaceSlotPeach, mstory5_TumbleFaceAnimIdPeach_2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3C : 0x5B2F);
    mstory5_MesWinHide();
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleFaceSlotPeach, mstory5_TumbleFaceAnimIdPeach_1);
    mstory5_ObjRotToXYZ(mstory5_ActorsPeach[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory5_ObjRotTo(mstory5_ActorsPeach[6].obj, &mstory5_TumbleStepPeach1Rot7, 10);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot3, 20);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3D : 0x5B30);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_ObjRotTo(mstory5_ActorsPeach[6].obj, &mstory5_TumbleStepPeach1Rot8, 10);
    mstory5_ActorsPeach[7].func = (void (*)(void))mstory5_StampStepPeach1;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot, 20);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[0].obj->model[1], HmfModelData[mstory5_ActorsPeach[0].obj->motion[10]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach1;
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot6, 50);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Rot5, 40);
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_IdleStepPeach;
}

// Tumble moves aside, waits for Bowser's signals while shifting place, then moves off and is
// hidden.
void mstory5_TumbleStepPeach2(omObjData *obj) {
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach2Rot, 20);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach2Dest, 20);
    while (!(mstory5_ActorsPeach[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToEx(obj, &mstory5_TumbleStepPeach2Dest3, 30, 0);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach2Dest2, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_ActorsPeach[1].func = mstory5_IdleStepPeach;
}

// Tumble hops once on the spot.
void mstory5_TumbleStepPeach3(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec base;
    f32 y;
    s32 i;

    base.x = HmfModelData[model].pos.x;
    base.y = HmfModelData[model].pos.y;
    base.z = HmfModelData[model].pos.z;
    pos.y = HmfModelData[model].pos.y;
    for (i = 0; i < 12; i++) {
        pos.x = HmfModelData[model].pos.x;
        pos.z = HmfModelData[model].pos.z;
        y = sindf(i * 15.0f) * 80.0f;
        Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, base.x, y + base.y, base.z);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleFaceSlotPeach, mstory5_TumbleFaceAnimIdPeach_3);
    mstory5_TumbleStepFuncPeach = mstory5_IdleStepPeach;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_RivalActorPeach;
extern Vec mstory5_RivalPosPeach;
extern const Vec mstory5_RivalStartPosPeach;
void mstory5_RivalIdlePeach1();
void mstory5_RivalStepPeach1();

// Create the rival and run its steps.
void mstory5_RivalProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_RivalActorPeach.obj = obj;
    mstory5_RivalActorPeach.flags = 0;
    mstory5_RivalActorPeach.voiceOn = 0;
    if (mstory5_IsPlayerChr(2) == 0) {
        obj->model[1] = ModelRead3(0x700A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
        MotionRead(obj, 0, 0x70000);
        MotionRead(obj, 1, 0x1D0050);
        MotionRead(obj, 2, 0x1D0051);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
        MotionRead(obj, 0, 0x30000);
        MotionRead(obj, 1, 0x1D0046);
        MotionRead(obj, 2, 0x1D0047);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 340.0f, 0.0f);
    mstory5_RivalPosPeach = mstory5_RivalStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_RivalPosPeach.x, mstory5_RivalPosPeach.y, mstory5_RivalPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_RivalPosPeach.x, -5.0f, mstory5_RivalPosPeach.z);
    omPrcSetDestructor(0, mstory5_RivalIdlePeach1);
    mstory5_RivalActorPeach.func = mstory5_RivalStepPeach1;
    while (1) {
        mstory5_RivalActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step of the rival that does nothing.
void mstory5_RivalIdlePeach1(void) {
}

const Vec mstory5_TumbleStepPeach1Rot2 = { 20.0f, 320.0f, 0.0f };
const Vec mstory5_UnusedVec1Peach = { 0.0f, 450.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot3 = { 0.0f, 225.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot4 = { 0.0f, 134.2f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot5 = { 0.0f, 320.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot6 = { -30.0f, 260.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Dest = { 238.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach1Dest2 = { 88.0f, 100.0f, 360.0f };
const Vec mstory5_UnusedVec2Peach = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot7 = { 30.0f, -20.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Rot8 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_TumbleStepPeach2Dest = { 388.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Dest2 = { 818.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Dest3 = { -12.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Rot = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_UnusedVec3Peach = { 0.0f, 270.0f, 0.0f };

const Vec mstory5_RivalStepPeach1Dest = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory5_RivalStepFuncPeach)(void);
void mstory5_TumbleStepPeach1();

// The rival makes a sound, lets Tumble start, then leaves. Another voice is used when the player is
// this rival's character.
void mstory5_RivalStepPeach1(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory5_IsPlayerChr(2) == 0) {
        CharFXPlay(0x26B, 2);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory5_TumbleStepFuncPeach = mstory5_TumbleStepPeach1;
    HuPrcSleep(70);
    if (mstory5_IsPlayerChr(2) == 0) {
        CharFXPlay(0x286, 2);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_RivalStepPeach1Dest, 40);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_RivalStepFuncPeach = mstory5_IdleStepPeach;
}

typedef struct MStory5Flame {
    /* 0x00 */ f32 t;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
} MStory5Flame; // sizeof 0x1C
extern MStory5Flame mstory5_FlamesPeach[16];
extern omObjData *mstory5_FlameObjPeach;
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
extern SprModelEntry *HmfSprData;
s32 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);

// Process: keep 16 flame sprites for Bowser's breath; run the current flame step and move and
// grow each live flame for 40 frames.
void mstory5_FlameProcPeach(void) {
    omObjData *obj;
    void *data;
    s32 base;
    s32 r;
    s16 sprite;
    s16 model;
    s32 i;
    f32 scale;

    obj = omAddObj(0x14, 0x14, 1, -1, NULL);
    mstory5_FlameObjPeach = obj;
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            data = DataRead(0x1D0036);
            r = HmfSprModelCreate(data, 0xA89, 8);
            base = r;
            DataClose(data);
        } else {
            r = HmfSprModelLink(base, 8);
        }
        sprite = r;
        HmfSprColorSet(sprite, 0xF0, 0x40, 8);
        HmfSprAlphaSet(sprite, 0x80);
        model = HmfSprData[sprite].model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x70000000, 0x70000000);
        Hu3DMotionAttrChange(model, 2, 2);
        Hu3DModelAttrChange(model, 4, 4);
        obj->model[i + 1] = model;
        mstory5_FlamesPeach[i].t = -10.0f;
        mstory5_FlamesPeach[i].pos.x = 0.0f;
        mstory5_FlamesPeach[i].pos.y = 0.0f;
        mstory5_FlamesPeach[i].pos.z = 0.0f;
        mstory5_FlamesPeach[i].vel.x = 0.0f;
        mstory5_FlamesPeach[i].vel.y = 0.0f;
        mstory5_FlamesPeach[i].vel.z = 0.0f;
    }
    mstory5_FlameStepFuncPeach = mstory5_IdleStepPeach;
    while (TRUE) {
        ((void (*)(omObjData *))mstory5_FlameStepFuncPeach)(obj);
        for (i = 0; i < 16; i++) {
            if (mstory5_FlamesPeach[i].t < 0.0f) {
                continue;
            }
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
            scale = mstory5_FlamesPeach[i].t / 40.0f * 3.0f + 1.0f;
            Hu3DModelScaleSet(obj->model[i + 1], scale, scale, scale);
            Hu3DModelPosSet(obj->model[i + 1], mstory5_FlamesPeach[i].pos.x, mstory5_FlamesPeach[i].pos.y, mstory5_FlamesPeach[i].pos.z);
            mstory5_FlamesPeach[i].pos.x += mstory5_FlamesPeach[i].vel.x;
            mstory5_FlamesPeach[i].pos.y += mstory5_FlamesPeach[i].vel.y;
            mstory5_FlamesPeach[i].pos.z += mstory5_FlamesPeach[i].vel.z;
            mstory5_FlamesPeach[i].t++;
            if (mstory5_FlamesPeach[i].t >= 40.0f) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                mstory5_FlamesPeach[i].t = -10.0f;
            }
        }
        HuPrcVSleep();
    }
}

extern s32 mstory5_FlameTimer;
extern omObjData *mstory5_BowserObjPeach;
// Every third frame, send out a new flame from in front of Bowser.
void mstory5_FlameBreathStepPeach(void) {
    omObjData *obj;
    HmfModel *m;
    Vec pos;
    Vec rot;
    Vec off;
    s32 i;
    s16 mdl;

    if (mstory5_FlameTimer >= 3) {
        mstory5_FlameTimer = 0;
        obj = mstory5_BowserObjPeach;
        mdl = obj->model[1];
        pos.x = HmfModelData[mdl].pos.x;
        pos.y = HmfModelData[mdl].pos.y;
        pos.z = HmfModelData[mdl].pos.z;
        rot.x = HmfModelData[mdl].rot.x;
        rot.y = HmfModelData[mdl].rot.y;
        rot.z = HmfModelData[mdl].rot.z;
        for (i = 0; i < 16; i++) {
            if (mstory5_FlamesPeach[i].t < 0.0f) {
                off.x = 0.0f;
                off.y = 150.0f;
                off.z = 300.0f;
                mstory5_FlamesPeach[i].pos.x = cosdf(rot.y) * off.x + pos.x - sindf(rot.y) * off.z;
                mstory5_FlamesPeach[i].pos.y = pos.y + off.y;
                mstory5_FlamesPeach[i].pos.z = sindf(rot.y) * off.x + pos.z + cosdf(rot.y) * off.z;
                mstory5_FlamesPeach[i].vel.x = sindf(rot.y) * 5.0f;
                mstory5_FlamesPeach[i].vel.y = cosdf(120.0f) * 5.0f;
                mstory5_FlamesPeach[i].vel.z = cosdf(rot.y) * 5.0f;
                mstory5_FlamesPeach[i].t = 0.0f;
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                break;
            }
        }
    }
    mstory5_FlameTimer++;
}

extern const Vec mstory5_BowserStartPosPeach;
extern Vec mstory5_BowserPosPeach;
void mstory5_BowserIdlePeach1(void);

// Create Bowser and run its steps.
void mstory5_BowserProcPeach(void) {
    omObjData *obj = omAddObj(0x14, 16, 8, -1, NULL);

    mstory5_ActorsPeach[3].obj = obj;
    mstory5_ActorsPeach[3].flags = 0;
    mstory5_ActorsPeach[3].voiceOn = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    MotionRead(obj, 3, 0xA003A);
    MotionRead(obj, 4, 0xA003B);
    MotionRead(obj, 5, 0x1D0031);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_BowserPosPeach = mstory5_BowserStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_BowserPosPeach.x, mstory5_BowserPosPeach.y, mstory5_BowserPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_BowserPosPeach.x, -5.0f, mstory5_BowserPosPeach.z);
    omPrcSetDestructor(0, mstory5_BowserIdlePeach1);
    mstory5_ActorsPeach[3].func = mstory5_IdleStepPeach;
    while (1) {
        ((void (*)(omObjData *))mstory5_ActorsPeach[3].func)(obj);
        HuPrcVSleep();
    }
}

// Step of Bowser that does nothing.
void mstory5_BowserIdlePeach1(void) {
}

// Bowser appears with music, speaks, calls in two Baby Bowsers, breathes fire and leads the
// rest of the scene to its end.
void mstory5_BowserStepPeach1(omObjData *obj) {
    s16 model;
    void (**fp)(void);

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A40 : 0x5B33);
    mstory5_MesWinHide();
    mstory5_ActorsPeach[4].func = (void (*)(void))mstory5_BabyBowserStepPeach1;
    mstory5_ActorsPeach[5].func = (void (*)(void))mstory5_BabyBowserCopyStepPeach1;
    mstory5_ActorsPeach[3].flags |= 2;
    mstory5_ObjMoveTo(obj, &mstory5_BowserStepPeach1Dest, 40);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuAudFXPlay(0x29C);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A41 : 0x5B34);
    mstory5_MesWinHide();
    mstory5_ActorsPeach[3].flags |= 8;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_ObjMoveTo(mstory5_ActorsPeach[1].obj, &mstory5_BowserStepPeach1Dest4, 10);
    HuAudFXPlay(0x2A8);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A42 : 0x5B35);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_ActorsPeach[3].flags |= 0x10;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Rot, 10);
    mstory5_ObjMoveToEx(obj, &mstory5_BowserStepPeach1Dest2, 40, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_ActorsPeach[3].flags |= 1;
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Rot3, 90);
    HuPrcSleep(60);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Rot2, 20);
    mstory5_ActorsPeach[3].flags |= 4;
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_BowserStepPeach1Dest3, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Rot, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    HuPrcSleep(30);
    HuAudFXPlay(0x21B);
    fp = &mstory5_FlameStepFuncPeach;
    *fp = mstory5_FlameBreathStepPeach;
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    *fp = mstory5_IdleStepPeach;
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(40);
    HuAudFXPlay(0x29E);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A44 : 0x5B37);
    mstory5_MesWinHide();
    mstory5_ActorsPeach[3].flags |= 0x20;
    HuPrcSleep(50);
    mstory5_ExitRequest();
    mstory5_ActorsPeach[3].func = mstory5_IdleStepPeach;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_BabyBowserActorPeach;
extern Vec mstory5_BabyBowserPosPeach;
extern const Vec mstory5_BabyBowserStartPosPeach;
void mstory5_BabyBowserIdlePeach1();

// Create Baby Bowser and run its steps.
void mstory5_BabyBowserProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_BabyBowserActorPeach.obj = obj;
    mstory5_BabyBowserActorPeach.flags = 0;
    mstory5_BabyBowserActorPeach.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F1);
    MotionRead(obj, 2, 0xA00F0);
    MotionRead(obj, 3, 0x1D0037);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_BabyBowserPosPeach = mstory5_BabyBowserStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_BabyBowserPosPeach.x, mstory5_BabyBowserPosPeach.y, mstory5_BabyBowserPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_BabyBowserPosPeach.x, -5.0f, mstory5_BabyBowserPosPeach.z);
    omPrcSetDestructor(0, mstory5_BabyBowserIdlePeach1);
    mstory5_BabyBowserActorPeach.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_BabyBowserActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step of Baby Bowser that does nothing.
void mstory5_BabyBowserIdlePeach1(void) {
}

extern const Vec mstory5_BabyBowserStepPeach1Dest;
extern const Vec mstory5_BabyBowserStepPeach1Dest2;
extern const Vec mstory5_BabyBowserStepPeach1Rot;
extern const Vec mstory5_BabyBowserStepPeach1Rot2;

// Baby Bowser appears, moves to his spot and plays motions on Bowser's cues.
void mstory5_BabyBowserStepPeach1(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_ObjMoveTo(obj, &mstory5_BabyBowserStepPeach1Dest, 40);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 8)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserStepPeach1Rot2, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserStepPeach1Rot, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_BabyBowserStepPeach1Dest2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserStepPeach1Rot2, 10);
    while (!(mstory5_ActorsPeach[3].flags & 4)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserStepPeach1Rot, 30);
    while (!(mstory5_ActorsPeach[3].flags & 0x20)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
        mstory5_MotionEndWait(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} mstory5_BabyBowserCopyActorPeach;
extern Vec mstory5_BabyBowserCopyPosPeach;
extern const Vec mstory5_BabyBowserCopyStartPosPeach;
void mstory5_BabyBowserCopyIdlePeach1();

// Create the copy of Baby Bowser and run its steps.
void mstory5_BabyBowserCopyProcPeach(void) {
    omObjData *obj;
    omObjData *source;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_BabyBowserCopyActorPeach.obj = obj;
    mstory5_BabyBowserCopyActorPeach.flags = 0;
    mstory5_BabyBowserCopyActorPeach.voiceOn = 0;
    source = (&mstory5_BabyBowserCopyActorPeach)[-1].obj;
    obj->model[1] = Hu3DModelLink(source->model[1]);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    Hu3DMotionCopy(obj->model[1], source->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_BabyBowserCopyPosPeach = mstory5_BabyBowserCopyStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_BabyBowserCopyPosPeach.x, mstory5_BabyBowserCopyPosPeach.y, mstory5_BabyBowserCopyPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_BabyBowserCopyPosPeach.x, -5.0f, mstory5_BabyBowserCopyPosPeach.z);
    omPrcSetDestructor(0, mstory5_BabyBowserCopyIdlePeach1);
    mstory5_BabyBowserCopyActorPeach.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_BabyBowserCopyActorPeach.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec mstory5_BabyBowserCopyStepPeach1Dest;
extern const Vec mstory5_BabyBowserCopyStepPeach1Dest2;
extern const Vec mstory5_BabyBowserCopyStepPeach1Rot;
extern const Vec mstory5_BabyBowserCopyStepPeach1Rot2;

// The copy of Baby Bowser appears and follows the same moves as Baby Bowser.
void mstory5_BabyBowserCopyStepPeach1(omObjData *obj) {
    omObjData *other = mstory5_ActorsPeach[4].obj;
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_ObjMoveTo(obj, &mstory5_BabyBowserCopyStepPeach1Dest, 40);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 8)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[3]].motionNo, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserCopyStepPeach1Rot2, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserCopyStepPeach1Rot, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_BabyBowserCopyStepPeach1Dest2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserCopyStepPeach1Rot2, 10);
    while (!(mstory5_ActorsPeach[3].flags & 4)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_BabyBowserCopyStepPeach1Rot, 30);
    while (!(mstory5_ActorsPeach[3].flags & 0x20)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
        mstory5_MotionEndWait(model);
    }
}

// Step of the copy of Baby Bowser that does nothing.
void mstory5_BabyBowserCopyIdlePeach1(void) {
}

extern Vec mstory5_StarPosPeach;
extern const Vec mstory5_StarStartPosPeach;
void mstory5_StarIdlePeach1();

// Create the Millennium Star and run its steps.
void mstory5_StarProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_StarActorPeach.obj = obj;
    mstory5_StarActorPeach.flags = 0;
    mstory5_StarActorPeach.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory5_ShadowModelPeach);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory5_StarPosPeach = mstory5_StarStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_StarPosPeach.x, mstory5_StarPosPeach.y, mstory5_StarPosPeach.z);
    Hu3DModelPosSet(obj->model[2], mstory5_StarPosPeach.x, -5.0f, mstory5_StarPosPeach.z);
    omPrcSetDestructor(0, mstory5_StarIdlePeach1);
    mstory5_StarActorPeach.func = mstory5_IdleStepPeach;
    mstory5_StarFloatFPeach = 1;
    while (1) {
        mstory5_StarActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step of the Millennium Star that does nothing.
void mstory5_StarIdlePeach1(void) {
}

const Vec mstory5_BowserStepPeach1Dest = { 350.0f, 0.0f, 380.0f };
const Vec mstory5_UnusedVec4Peach = { 1350.0f, 0.0f, 380.0f };

const Vec mstory5_BowserStepPeach1Dest2 = { 350.0f, 0.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Dest3 = { 150.0f, 0.0f, 400.0f };

const Vec mstory5_BowserStepPeach1Rot = { 0.0f, 0.0f, 0.0f };
const Vec mstory5_UnusedVec5Peach = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_UnusedVec6Peach = { 0.0f, -90.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Rot2 = { 0.0f, -26.565f, 0.0f };

const Vec mstory5_BowserStepPeach1Rot3 = { 0.0f, 20.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Dest4 = { 68.0f, 100.0f, 214.0f };

const Vec mstory5_BabyBowserStepPeach1Dest = { -280.0f, 0.0f, 300.0f };
const Vec mstory5_UnusedVec7Peach = { 820.0f, 0.0f, 300.0f };

const Vec mstory5_BabyBowserStepPeach1Dest2 = { -180.0f, 0.0f, 300.0f };
const Vec mstory5_UnusedVec8Peach = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_BabyBowserStepPeach1Rot = { 0.0f, 90.0f, 0.0f };

const Vec mstory5_BabyBowserStepPeach1Rot2 = { 0.0f, 135.0f, 0.0f };

const Vec mstory5_BabyBowserCopyStepPeach1Dest = { -300.0f, 0.0f, 500.0f };
const Vec mstory5_UnusedVec9Peach = { 800.0f, 0.0f, 500.0f };

const Vec mstory5_BabyBowserCopyStepPeach1Dest2 = { -200.0f, 0.0f, 500.0f };
const Vec mstory5_UnusedVec10Peach = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_BabyBowserCopyStepPeach1Rot = { 0.0f, 90.0f, 0.0f };

const Vec mstory5_BabyBowserCopyStepPeach1Rot2 = { 0.0f, 125.0f, 0.0f };

extern const Vec mstory5_StarStepPeach1Dest;
extern const Vec mstory5_StarStepPeach1Dest2;
extern const Vec mstory5_StarStepPeach1Rot;
extern const Vec mstory5_StarStepPeach1Rot2;
extern const Vec mstory5_StarStepPeach1Rot3;
extern const Vec mstory5_StarStepPeach1Rot4;
extern s32 mstory5_BowserFlagsPeach;
// The Millennium Star moves aside, shifts place on Bowser's signals and is hidden.
void mstory5_StarStepPeach1(omObjData *obj) {
    static const Vec mstory5_StarStepPeach1Dest3 = { 250.0f, 0.0f, 150.0f };
    static const Vec mstory5_StarStepPeach1Dest4 = { 800.0f, 0.0f, 350.0f };

    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Rot, 20);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_StarStepPeach1Dest3, 20);
    while (!(mstory5_BowserFlagsPeach & 2)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToEx(obj, &mstory5_StarStepPeach1Dest, 30, 0);
    while (!(mstory5_BowserFlagsPeach & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Rot4, 40);
    while (!(mstory5_BowserFlagsPeach & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Rot, 15);
    mstory5_ObjMoveToEx(obj, &mstory5_StarStepPeach1Dest2, 5, 0);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Rot2, 10);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Rot3, 10);
    mstory5_ObjMoveToEx(obj, (Vec *)&mstory5_StarStepPeach1Dest4, 20, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_StarStepFuncPeach = mstory5_IdleStepPeach;
}

// The Millennium Star turns to a new angle.
void mstory5_StarStepPeach2(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_StarStepPeach2Rot, 20);
    mstory5_StarStepFuncPeach = mstory5_IdleStepPeach;
}

// Make the Millennium Star float up and down.
void mstory5_StarFloatPeach1(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory5_StarFloatFPeach != 0) {
        model = mstory5_StarActorPeach.obj->model[1];
        pos.y = HmfModelData[model].pos.y;
        while (TRUE) {
            pos.x = HmfModelData[model].pos.x;
            pos.z = HmfModelData[model].pos.z;
            y = sindf(angle) * 25.0f + 25.0f;
            angle += 2.0f;
            angle = (angle >= 360.0f) ? angle - 360.0f : angle;
            Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
            HuPrcVSleep();
        }
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory5_StampActorPeach;
extern Vec mstory5_StampPosPeach;
extern const Vec mstory5_StampStartPosPeach;
extern const s32 mstory5_StampFilesPeach[];
void mstory5_StampIdlePeach1();

// Create the stamp models and run its steps.
void mstory5_StampProcPeach(void) {
    omObjData *obj;
    s16 sparkle;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory5_StampActorPeach.obj = obj;
    mstory5_StampActorPeach.flags = 0;
    mstory5_StampActorPeach.voiceOn = 0;
    obj->model[1] = ModelRead3(mstory5_StampFilesPeach[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory5_StampPosPeach = mstory5_StampStartPosPeach;
    Hu3DModelPosSet(obj->model[1], mstory5_StampPosPeach.x, mstory5_StampPosPeach.y, mstory5_StampPosPeach.z);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory5_SparkleModelPeach = sparkle;
    HuParticleEmitterParamSet(sparkle, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory5_SparkleModelPeach, 60.0f);
    HuParticleFlagSet(mstory5_SparkleModelPeach, 1, 0);
    Hu3DModelAttrChange(mstory5_SparkleModelPeach, 4, 4);
    omPrcSetDestructor(0, mstory5_StampIdlePeach1);
    mstory5_StampActorPeach.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_StampActorPeach.func(obj);
        HuPrcVSleep();
    }
}

// Step of the stamp models that does nothing.
void mstory5_StampIdlePeach1(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot;
extern Vec mstory5_StampStepPeachPathPoints[];
extern Vec mstory5_StampStepPeachPathPoints2[];
// A Star Stamp appears, flies along one path with a sparkle under it, then spins along a second
// and vanishes.
void mstory5_StampStepPeach1(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *star;
    s32 i;

    path[0] = (SplinePath *)mstory5_PathCreatePeach(mstory5_StampStepPeachPathPoints, 0);
    path[1] = (SplinePath *)mstory5_PathCreatePeach(mstory5_StampStepPeachPathPoints2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory5_SparkleModelPeach, 4, 0);
    HuParticleFlagSet(mstory5_SparkleModelPeach, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory5_PathEvalPeach(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory5_SparkleModelPeach, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    star = mstory5_StarActorPeach.obj;
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory5_StarActorPeach)[1].flags |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[0]].motionNo, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory5_PathEvalPeach(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory5_SparkleModelPeach, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory5_SparkleModelPeach, 4, 4);
    HuAudFXPlay(0x21A);
    mstory5_PathFreePeach((PathHeader *)path[0]);
    mstory5_PathFreePeach((PathHeader *)path[1]);
    mstory5_StampActorPeach.flags = 1;
    mstory5_StampActorPeach.func = mstory5_IdleStepPeach;
}

// Turn one character toward another.
void mstory5_ObjFacePeach(omObjData *arg0, omObjData *arg1) {
    s16 models[2];
    Vec pos[2];
    Vec rot;
    Vec diff;
    s32 i;

    models[0] = arg0->model[1];
    models[1] = arg1->model[1];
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

const Vec mstory5_StarStepPeach1Dest = { -150.0f, 0.0f, 150.0f };

const Vec mstory5_StarStepPeach1Dest2 = { 50.0f, 0.0f, 350.0f };

const Vec mstory5_StarStepPeach1Rot = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_UnusedVec11Peach = { 0.0f, -90.0f, 0.0f };

const Vec mstory5_StarStepPeach1Rot2 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_StarStepPeach1Rot3 = { 0.0f, 0.0f, -20.0f };

const Vec mstory5_StarStepPeach1Rot4 = { 0.0f, 135.0f, 0.0f };

const Vec mstory5_StarStepPeach2Rot = { 0.0f, 10.0f, 0.0f };
const u32 mstory5_EarlierStampFilesPeach[] = { 0x1d0003, 0x1d0004, 0x1d0005 };

const s32 mstory5_StampFilesPeach[] = { 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009, 0 };

// Start a character voice.
void mstory5_VoiceStartPeach(s32 idx, s32 se) {
    if (mstory5_ActorsPeach[idx].voiceOn == 0) {
        mstory5_ActorsPeach[idx].voiceOn = 1;
        mstory5_ActorsPeach[idx].voiceSe = se;
        switch (idx) {
            case 0:
                mstory5_ActorsPeach[idx].voiceHandle = CharFXPlay(se, GwStory.chr);
                break;
            case 2:
                if (mstory5_IsPlayerChr(2) == 0) {
                    mstory5_ActorsPeach[idx].voiceHandle = CharFXPlay(se, 2);
                } else {
                    mstory5_ActorsPeach[idx].voiceHandle = CharFXPlay(se, 1);
                }
                break;
            case 1:
            case 3:
            case 4:
            case 5:
                break;
        }
    }
}

extern StorySound mstory5_VoiceSlotsPeach[];

// Stop a character voice.
void mstory5_VoiceStopPeach(s32 index) {
    if (mstory5_VoiceSlotsPeach[index].voiceOn == 1) {
        mstory5_VoiceSlotsPeach[index].voiceOn = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory5_VoiceSlotsPeach[index].voiceHandleLo);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
                break;
        }
    }
}

// Play the voices in time with the motions.
void mstory5_VoiceProcPeach(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory5_ActorsPeach[i].voiceOn == 1 && HmfModelData[mstory5_ActorsPeach[i].obj->model[1]].motionTime == 0.0f) {
                se = mstory5_ActorsPeach[i].voiceSe;
                switch (i) {
                    case 0:
                        mstory5_ActorsPeach[i].voiceHandle = CharFXPlay(se, GwStory.chr);
                        break;
                    case 2:
                        if (mstory5_IsPlayerChr(2) == 0) {
                            mstory5_ActorsPeach[i].voiceHandle = CharFXPlay(se, 2);
                        } else {
                            mstory5_ActorsPeach[i].voiceHandle = CharFXPlay(se, 1);
                        }
                        break;
                    case 1:
                    case 3:
                    case 4:
                    case 5:
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}
