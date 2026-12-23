#include "common.h"
#include "mstory4.h"
u8 HuSprAnimDataLoad(s32);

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
extern const Vec mstory4_TumbleRotWaluigi1;
extern const Vec mstory4_TumbleRotWaluigi3;
extern const Vec mstory4_TumbleRotWaluigi4;
extern const Vec mstory4_TumbleRotWaluigi5;
extern const Vec mstory4_TumbleRotWaluigi6;
extern const Vec mstory4_TumbleRotWaluigi7;
extern const Vec mstory4_TumblePosWaluigi1;
extern const Vec mstory4_TumblePosWaluigi2;
extern const Vec mstory4_TumbleRotWaluigi8;
extern const Vec mstory4_TumbleRotWaluigi9;
extern Vec mstory4_StarFlyOffset;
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
extern s32 mstory4_EndPictureFiles[];
extern Vec mstory4_TumblePosEnding1;
extern s32 mstory4_WinnerSprList[];
extern s16 mstory4_WinnerPosList[][2];
extern s16 mstory4_WinnerPosOffsetList[];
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
extern const Vec mstory4_PlayerRotWaluigi6;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);
void mstory4_IdleStepWaluigi(void);
extern const Vec mstory4_PlayerRotWaluigi7;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);
extern const Vec mstory4_StarRotWaluigi2;
extern void (*mstory4_StarStepFuncWaluigi)(void);
extern const Vec mstory4_TumbleRotWaluigi10;
extern const Vec mstory4_TumblePosWaluigi3;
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
    /* 0x10 */ s32 unk10;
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
s32 mstory4_StampCardDoneGet(void);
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

// Build the spline path used by the Waluigi scene.
PathInfo *mstory4_PathCreateWaluigi(Vec *pts, s16 flags) {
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
void mstory4_PathEvalWaluigi(SplinePath *sp, f32 t, Vec *out) {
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
void mstory4_PathFreeWaluigi(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the processes of the Waluigi scene.
void mstory4_SceneWaluigi(void) {
    mstory4_MesWinCreate();
    mstory4_StageModelWaluigi = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory4_PlayerProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_TumbleProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_RivalProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_StarProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_StarFloatWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory4_StampProcWaluigi, 900, 0x800, 0);
    omAddPrcObj(mstory4_VoiceProcWaluigi, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory4_StageModelWaluigi, 4, 4);
}

// Step that does nothing.
void mstory4_IdleStepWaluigi(void) {
}

typedef struct MStory4CastA {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory4CastA; // sizeof 0x18

extern MStory4CastA mstory4_CastWaluigi[];
extern s32 CharModelFileTbl[][6];
extern const s32 mstory4_PlayerMotionListWaluigi1[];
extern const s32 mstory4_PlayerMotionListWaluigi2[];
extern const s32 mstory4_PlayerMotionListWaluigi3[];
extern const s32 mstory4_PlayerMotionListWaluigi4[];
extern s16 mstory4_PlayerFaceAnimsWaluigi[4];
extern Vec mstory4_PlayerPosWaluigi3;
extern const Vec mstory4_PlayerStartPosWaluigi;
void mstory4_PlayerIdleWaluigi(void);

// Process: create the player's character and run its steps.
void mstory4_PlayerProcWaluigi(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory4_CastWaluigi[0].obj = obj;
    mstory4_CastWaluigi[0].flags = 0;
    mstory4_CastWaluigi[0].voiceOn = 0;
    chr = GwStory.chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelWaluigi);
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
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x30));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x21));
    MotionRead(obj, 6, mstory4_PlayerMotionListWaluigi1[chr]);
    MotionRead(obj, 7, mstory4_PlayerMotionListWaluigi2[chr]);
    MotionRead(obj, 8, mstory4_PlayerMotionListWaluigi3[chr]);
    MotionRead(obj, 9, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 10, mstory4_PlayerMotionListWaluigi4[chr]);
    MotionRead(obj, 11, HuCharDataIdGet(chr, 0x2C));
    MotionRead(obj, 12, HuCharDataIdGet(chr, 0x7A));
    MotionRead(obj, 13, HuCharDataIdGet(chr, 0x9B));
    mstory4_PlayerFaceAnimsWaluigi[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory4_PlayerFaceAnimsWaluigi[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory4_PlayerFaceAnimsWaluigi[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory4_PlayerFaceAnimsWaluigi[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory4_PlayerFaceAnimsWaluigi[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory4_PlayerPosWaluigi3 = mstory4_PlayerStartPosWaluigi;
    Hu3DModelPosSet(obj->model[1], mstory4_PlayerPosWaluigi3.x, mstory4_PlayerPosWaluigi3.y, mstory4_PlayerPosWaluigi3.z);
    Hu3DModelPosSet(obj->model[2], mstory4_PlayerPosWaluigi3.x, -5.0f, mstory4_PlayerPosWaluigi3.z);
    Hu3DModelPosSet(obj->model[4], mstory4_PlayerPosWaluigi3.x, mstory4_PlayerPosWaluigi3.y, mstory4_PlayerPosWaluigi3.z);
    omPrcSetDestructor(0, mstory4_PlayerIdleWaluigi);
    mstory4_PlayerStepFuncWaluigi = mstory4_IdleStepWaluigi;
    while (TRUE) {
        ((void (*)(omObjData *))mstory4_PlayerStepFuncWaluigi)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory4_PlayerIdleWaluigi(void) {
}

const Vec mstory4_PlayerStartPosWaluigi = { -120.0f, 0.0f, 480.0f };

const Vec mstory4_TumbleStartPosWaluigi = { 38.0f, 100.0f, 214.0f };

const Vec mstory4_RivalStartPosWaluigi = { 150.0f, 0.0f, 384.0f };

const Vec mstory4_StarStartPosWaluigi = { 0.0f, 200.0f, 150.0f };

const Vec mstory4_StampStartPosWaluigi = { 0.0f, 200.0f, 100.0f };

const s32 mstory4_PlayerMotionListWaluigi1[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory4_PlayerMotionListWaluigi2[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory4_PlayerMotionListWaluigi3[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory4_PlayerMotionListWaluigi4[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

typedef struct MStory4Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory4Motion;

MStory4Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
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

// The long middle of the Waluigi scene, led by the player's character: it takes out the item
// in its hand, which pulses; the Stamp Card comes up with the seventh stamp; it talks with
// Tumble while the Millennium Star moves about and speaks; it then returns to face front
// and asks for the scene to end.
void mstory4_PlayerStep1Waluigi(omObjData *obj) {
    static const Vec mstory4_PlayerRotWaluigi1 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory4_PlayerRotWaluigi2 = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory4_UnusedVec1 = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory4_UnusedVec2 = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory4_PlayerPosWaluigi1 = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory4_PlayerPosWaluigi2 = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory4_PlayerRotWaluigi3 = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory4_PlayerRotWaluigi4 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory4_PlayerRotWaluigi5 = { 0.0f, -26.565f, 0.0f };
    omObjData *obj0;
    omObjData *obj1;
    s16 model;
    MStory4Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;

    HuPrcSleep(20);
    obj0 = mstory4_TumbleCastWaluigi[0].obj;
    obj1 = mstory4_TumbleCastWaluigi[2].obj;
    model = obj->model[1];
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory4_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory4_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory4_MotionEndWait(model);
    while (!(mstory4_TumbleCastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory4_TumbleCastWaluigi[3].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory4_SparkleModelWaluigi, 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x47);
    motion = Hu3DModelObjGroupGet(model, "item_hook");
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
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x45);
    mstory4_StampCardStart(6);
    while (mstory4_StampCardDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A72);
    mstory4_MesWinHide();
    mstory4_ModelFaceSet(obj0->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnim4Waluigi);
    mstory4_TumbleCastWaluigi[0].func = (void (*)(void))mstory4_TumbleStep4Waluigi;
    HuPrcSleep(12);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A73);
    mstory4_MesWinHide();
    Hu3DMotionCopy(model, obj->motion[6]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[7]);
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
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory4_ObjRotTo(obj, (Vec *)&mstory4_PlayerRotWaluigi1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory4_PlayerFaceAnimsWaluigiFrom2[0]);
    mstory4_MotionEndWait(model);
    CharFXPlay(0x262, GwStory.chr);
    HuPrcSleep(30);
    HuPrcSleep(60);
    mstory4_ObjRotTo(obj1, (Vec *)&mstory4_PlayerRotWaluigi5, 3);
    mstory4_ObjMoveTo(obj1, (Vec *)&mstory4_PlayerPosWaluigi1, 5);
    mstory4_ObjRotTo(obj1, (Vec *)&mstory4_PlayerRotWaluigi3, 3);
    mstory4_TumbleCastWaluigi[0].func = (void (*)(void))mstory4_TumbleStep3Waluigi;
    HuAudFXPlay(0x219);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory4_PlayerFaceAnimsWaluigiFrom2[1]);
    mstory4_ObjRotTo(obj1, (Vec *)&mstory4_PlayerRotWaluigi4, 3);
    mstory4_ObjMoveToEx(obj1, (Vec *)&mstory4_PlayerPosWaluigi2, 10, 0);
    mstory4_ObjRotToXYZ(obj0, 0.0f, 225.0f, 0.0f, 10);
    mstory4_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory4_ObjRotTo(obj, (Vec *)&mstory4_PlayerRotWaluigi2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[2]].motionNo, 0, 10, 2);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A74);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[11]].motionNo, 0, 10, 2);
    mstory4_ModelFaceSet(obj0->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnimWaluigi);
    mstory4_ObjRotToXYZ(obj0, 0.0f, 225.0f, 0.0f, 10);
    HuPrcSleep(50);
    mstory4_ObjRotToXYZ(obj1, 30.0f, -20.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[1]].motionNo, 0, 10, 2);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A76);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[0]].motionNo, 0, 10, 2);
    mstory4_ObjRotToXYZ(obj1, 0.0f, 0.0f, 0.0f, 5);
    HuPrcSleep(50);
    HuAudSeqPlay(0x29);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[3]].motionNo, 0, 10, 0);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A77);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[0]].motionNo, 0, 10, 2);
    mstory4_TumbleCastWaluigi[0].func = mstory4_TumbleStep5Waluigi;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[12]].motionNo, 0, 10, 0);
    mstory4_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[2]].motionNo, 0, 10, 2);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A78);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[3]].motionNo, 0, 10, 0);
    mstory4_ObjRotToXYZ(obj1, 0.0f, 0.0f, 0.0f, 10);
    mstory4_ModelFaceSet(obj0->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnim4Waluigi);
    mstory4_TumbleCastWaluigi[0].func = (void (*)(void))mstory4_TumbleStep6Waluigi;
    mstory4_ObjRotToXYZ(obj, 0.0f, 0.0f, 0.0f, 10);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory4_PlayerFaceAnimsWaluigiFrom2[-1]);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory4_MotionEndWait(model);
    HuPrcSleep(30);
    mstory4_ExitRequest();
    mstory4_TumbleCastWaluigi[-1].func = mstory4_IdleStepWaluigi;
}

// The player's character plays one motion to the end, waits, then goes back to standing.
void mstory4_PlayerStep2Waluigi(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[10]].motionNo, 0, 10, 0);
    mstory4_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory4_PlayerStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// The player's character turns to a set angle.
void mstory4_PlayerStep3Waluigi(omObjData *obj) {
    mstory4_ObjRotTo(obj, &mstory4_PlayerRotWaluigi6, 10);
    mstory4_PlayerStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// The player's character turns to a second set angle.
void mstory4_PlayerStep4Waluigi(omObjData *obj) {
    mstory4_ObjRotTo(obj, &mstory4_PlayerRotWaluigi7, 10);
    mstory4_PlayerStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

const Vec mstory4_PlayerRotWaluigi6 = { 0.0f, 150.0f, 0.0f };

const Vec mstory4_PlayerRotWaluigi7 = { 0.0f, 162.4744f, 0.0f };

extern Vec mstory4_TumblePosWaluigi4;
extern const Vec mstory4_TumbleStartPosWaluigi;
extern s32 mstory4_TumbleFaceAnimsWaluigi[4];
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory4_TumbleIdleWaluigi(void);

const char mstory4_TumbleAnimNameWaluigi[] = "c204n_0_DEF";

// Process: create Tumble and run its steps.
void mstory4_TumbleProcWaluigi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory4_TumbleCastWaluigi[0].obj = obj;
    mstory4_TumbleCastWaluigi[0].flags = 0;
    mstory4_TumbleCastWaluigi[0].voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelWaluigi);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory4_TumblePosWaluigi4 = mstory4_TumbleStartPosWaluigi;
    Hu3DModelPosSet(obj->model[1], mstory4_TumblePosWaluigi4.x, mstory4_TumblePosWaluigi4.y, mstory4_TumblePosWaluigi4.z);
    Hu3DModelPosSet(obj->model[2], mstory4_TumblePosWaluigi4.x, -5.0f, mstory4_TumblePosWaluigi4.z);
    data = DataRead(0xA007E);
    mstory4_TumbleFaceAnimsWaluigi[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory4_TumbleAnimNameWaluigi);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory4_TumbleFaceAnimWaluigi, 1, 0);
    HmfAnimBankSet(mstory4_TumbleFaceAnimWaluigi, 0);
    mstory4_TumbleFaceSlotWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory4_TumbleFaceAnimWaluigi, 0, mstory4_TumbleAnimNameWaluigi);
    mstory4_TumbleFaceAnimsWaluigi[0] = HmfAnimTbl[mstory4_TumbleFaceAnimsWaluigi[0]].unk_00;
    data = DataRead(0xA0080);
    mstory4_TumbleFaceAnimsWaluigi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory4_TumbleFaceAnimsWaluigi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0084);
    mstory4_TumbleFaceAnimsWaluigi[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory4_ModelFaceSet(obj->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnimWaluigi);
    omPrcSetDestructor(0, mstory4_TumbleIdleWaluigi);
    mstory4_TumbleCastWaluigi[0].func = mstory4_IdleStepWaluigi;
    while (TRUE) {
        mstory4_TumbleStepFuncWaluigi(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory4_TumbleIdleWaluigi(void) {
}

const Vec mstory4_TumbleRotWaluigi1 = { -5.0f, 300.0f, 0.0f };

const Vec mstory4_TumbleRotWaluigi2 = { 10.0f, 378.9f, 0.0f };
void mstory4_PlayerStep2Waluigi();
void mstory4_StarStep2Waluigi();
void mstory4_StampStep1Waluigi();
void mstory4_PlayerStep1Waluigi(omObjData *obj);

// Tumble leads the scene: moves about, speaks one message with the Millennium Star, and
// starts the steps of the player's character, the Star and the Star Stamp in turn.
void mstory4_TumbleStep1Waluigi(omObjData *obj) {
    mstory4_CastWaluigi[0].func = (void (*)(void))mstory4_PlayerStep2Waluigi;
    mstory4_CastWaluigi[3].func = (void (*)(void))mstory4_StarStep2Waluigi;
    mstory4_ObjRotTo(obj, (Vec *)&mstory4_TumbleRotWaluigi2, 30);
    mstory4_ObjMoveTo(obj, &mstory4_TumblePosWaluigi2, 20);
    HuPrcSleep(30);
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi5, 10);
    mstory4_ObjMoveTo(obj, &mstory4_TumblePosWaluigi1, 15);
    mstory4_ObjRotToXYZ(mstory4_CastWaluigi[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi3, 15);
    HuPrcSleep(20);
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi4, 10);
    mstory4_ObjRotTo(mstory4_CastWaluigi[3].obj, &mstory4_TumbleRotWaluigi8, 10);
    Hu3DMotionShiftSet(mstory4_StarScriptWaluigi.obj->model[1], HmfModelData[mstory4_StarScriptWaluigi.obj->motion[1]].motionNo, 0, 10, 2);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A71);
    mstory4_MesWinHide();
    Hu3DMotionShiftSet(mstory4_StarScriptWaluigi.obj->model[1], HmfModelData[mstory4_StarScriptWaluigi.obj->motion[0]].motionNo, 0, 10, 2);
    mstory4_ObjRotTo(mstory4_CastWaluigi[3].obj, &mstory4_TumbleRotWaluigi9, 10);
    mstory4_CastWaluigi[4].func = (void (*)(void))mstory4_StampStep1Waluigi;
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi1, 20);
    Hu3DMotionShiftSet(mstory4_CastWaluigi[0].obj->model[1], HmfModelData[mstory4_CastWaluigi[0].obj->motion[13]].motionNo, 0, 10, 2);
    while (!(mstory4_CastWaluigi[4].flags & 2)) {
        HuPrcVSleep();
    }
    mstory4_CastWaluigi[0].func = (void (*)(void))mstory4_PlayerStep1Waluigi;
    HuPrcSleep(40);
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi7, 50);
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi6, 40);
    mstory4_CastWaluigi[1].func = mstory4_IdleStepWaluigi;
}

// Tumble turns, moves away and is hidden.
void mstory4_TumbleStep2Waluigi(omObjData *obj) {
    mstory4_ObjRotTo(obj, &mstory4_TumbleRotWaluigi10, 10);
    mstory4_ObjMoveTo(obj, &mstory4_TumblePosWaluigi3, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory4_TumbleStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// Tumble hops once on the spot and changes face.
void mstory4_TumbleStep3Waluigi(omObjData *obj) {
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
    mstory4_ModelFaceSet(obj->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnim3Waluigi);
    mstory4_TumbleStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// Tumble hops once on the spot and changes to another face.
void mstory4_TumbleStep4Waluigi(omObjData *obj) {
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
    mstory4_ModelFaceSet(obj->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnim4Waluigi);
    mstory4_TumbleStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// Wait a moment, then make Tumble hop (TumbleStep3Waluigi).
void mstory4_TumbleStep5Waluigi(void) {
    HuPrcSleep(5);
    mstory4_TumbleStepFuncWaluigi = (void (*)(void))mstory4_TumbleStep3Waluigi;
}

// Tumble turns back to face forward.
void mstory4_TumbleStep6Waluigi(omObjData *obj) {
    mstory4_ObjRotToXYZ(obj, 0.0f, 0.0f, 0.0f, 10);
    mstory4_TumbleStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_RivalScriptWaluigi;
extern Vec mstory4_RivalPosWaluigi;
extern const Vec mstory4_RivalStartPosWaluigi;
void mstory4_RivalIdleWaluigi();
void mstory4_RivalStep1Waluigi();

// Process: create Waluigi and run its steps.
void mstory4_RivalProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory4_RivalScriptWaluigi.obj = obj;
    mstory4_RivalScriptWaluigi.flags = 0;
    mstory4_RivalScriptWaluigi.voiceOn = 0;
    obj->model[1] = ModelRead3(0x800A0, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelWaluigi);
    MotionRead(obj, 0, 0x80000);
    MotionRead(obj, 1, 0x1D0076);
    MotionRead(obj, 2, 0x1D0077);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 340.0f, 0.0f);
    mstory4_RivalPosWaluigi = mstory4_RivalStartPosWaluigi;
    Hu3DModelPosSet(obj->model[1], mstory4_RivalPosWaluigi.x, mstory4_RivalPosWaluigi.y, mstory4_RivalPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory4_RivalPosWaluigi.x, -5.0f, mstory4_RivalPosWaluigi.z);
    omPrcSetDestructor(0, mstory4_RivalIdleWaluigi);
    mstory4_RivalScriptWaluigi.func = mstory4_RivalStep1Waluigi;
    while (1) {
        mstory4_RivalScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Waluigi.
void mstory4_RivalIdleWaluigi(void) {
}

const Vec mstory4_TumbleRotWaluigi3 = { 20.0f, 320.0f, 0.0f };
const Vec mstory4_UnusedVec3 = { 0.0f, 450.0f, 0.0f };

const Vec mstory4_TumbleRotWaluigi4 = { 0.0f, 225.0f, 0.0f };

const Vec mstory4_TumbleRotWaluigi5 = { 0.0f, 134.2f, 0.0f };

const Vec mstory4_TumbleRotWaluigi6 = { 0.0f, 320.0f, 0.0f };

const Vec mstory4_TumbleRotWaluigi7 = { -30.0f, 260.0f, 0.0f };

const Vec mstory4_TumblePosWaluigi1 = { 238.0f, 100.0f, 214.0f };

const Vec mstory4_TumblePosWaluigi2 = { 88.0f, 100.0f, 360.0f };

const Vec mstory4_TumbleRotWaluigi8 = { 30.0f, -20.0f, 0.0f };

const Vec mstory4_TumbleRotWaluigi9 = { 0.0f, 0.0f, 0.0f };
const Vec mstory4_UnusedVec4 = { 384.66666f, 100.0f, 214.0f };

const Vec mstory4_TumblePosWaluigi3 = { 918.0f, 100.0f, 214.0f };

const Vec mstory4_TumbleRotWaluigi10 = { 0.0f, 90.0f, 0.0f };
const Vec mstory4_UnusedVec5 = { 0.0f, 270.0f, 0.0f };

// Waluigi speaks one message, lets Tumble start, then walks off and is hidden.
void mstory4_RivalStep1Waluigi(omObjData *obj) {
    static const Vec mstory4_RivalPosWaluigi_2 = { 200.0f, 0.0f, 1200.0f };
    static const Vec mstory4_UnusedVec6 = { 166.66666f, 0.0f, 150.0f };

    HuPrcSleep(10);
    CharFXPlay(0x26B, 6);
    HuPrcSleep(30);
    mstory4_ModelFaceSet(mstory4_TumbleCastWaluigi[0].obj->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnim2Waluigi);
    mstory4_MesWinShow();
    mstory4_MesSay(0x5A70);
    mstory4_MesWinHide();
    mstory4_ModelFaceSet(mstory4_TumbleCastWaluigi[0].obj->model[1], mstory4_TumbleFaceSlotWaluigi, mstory4_TumbleFaceAnimWaluigi);
    mstory4_TumbleCastWaluigi[0].func = mstory4_TumbleStep1Waluigi;
    CharFXPlay(0x286, 6);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    mstory4_VoiceStartWaluigi(2, 40);
    mstory4_ObjMoveTo(obj, (Vec *)&mstory4_RivalPosWaluigi_2, 40);
    mstory4_VoiceStopWaluigi(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory4_TumbleCastWaluigi[1].func = mstory4_IdleStepWaluigi;
}

extern Vec mstory4_StarPosWaluigi2;
extern const Vec mstory4_StarStartPosWaluigi;
void mstory4_StarIdleWaluigi();

// Process: create the Millennium Star and run its steps.
void mstory4_StarProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory4_StarScriptWaluigi.obj = obj;
    mstory4_StarScriptWaluigi.flags = 0;
    mstory4_StarScriptWaluigi.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0129);
    MotionRead(obj, 3, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory4_StageModelWaluigi);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory4_StarPosWaluigi2 = mstory4_StarStartPosWaluigi;
    Hu3DModelPosSet(obj->model[1], mstory4_StarPosWaluigi2.x, mstory4_StarPosWaluigi2.y, mstory4_StarPosWaluigi2.z);
    Hu3DModelPosSet(obj->model[2], mstory4_StarPosWaluigi2.x, -5.0f, mstory4_StarPosWaluigi2.z);
    omPrcSetDestructor(0, mstory4_StarIdleWaluigi);
    mstory4_StarScriptWaluigi.func = mstory4_IdleStepWaluigi;
    mstory4_StarFloatFWaluigi = 1;
    while (1) {
        mstory4_StarScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory4_StarIdleWaluigi(void) {
}

extern const Vec mstory4_StarRotWaluigi1;
const Vec mstory4_StarPosWaluigi1 = { 700.0f, 0.0f, 150.0f };
const Vec mstory4_UnusedVec7 = { 216.66665649414062f, 0.0f, 150.0f };

// The Millennium Star turns, moves away and is hidden.
void mstory4_StarStep1Waluigi(omObjData *obj) {
    mstory4_ObjRotTo(obj, &mstory4_StarRotWaluigi1, 10);
    mstory4_ObjMoveTo(obj, (Vec *)&mstory4_StarPosWaluigi1, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory4_StarStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// The Millennium Star turns to a new angle.
void mstory4_StarStep2Waluigi(omObjData *obj) {
    mstory4_ObjRotTo(obj, &mstory4_StarRotWaluigi2, 20);
    mstory4_StarStepFuncWaluigi = mstory4_IdleStepWaluigi;
}

// Make the Millennium Star float up and down.
void mstory4_StarFloatWaluigi(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory4_StarFloatFWaluigi != 0) {
        model = mstory4_StarScriptWaluigi.obj->model[1];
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
} mstory4_StampScriptWaluigi;
extern Vec mstory4_StampPosWaluigi;
extern const Vec mstory4_StampStartPosWaluigi;
extern const s32 mstory4_StampModelList[];
void mstory4_StampIdleWaluigi();

// Process: create the Star Stamp and run its steps.
void mstory4_StampProcWaluigi(void) {
    omObjData *obj;
    s16 sparkle;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory4_StampScriptWaluigi.obj = obj;
    mstory4_StampScriptWaluigi.flags = 0;
    mstory4_StampScriptWaluigi.voiceOn = 0;
    obj->model[1] = ModelRead3(mstory4_StampModelList[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory4_StampPosWaluigi = mstory4_StampStartPosWaluigi;
    Hu3DModelPosSet(obj->model[1], mstory4_StampPosWaluigi.x, mstory4_StampPosWaluigi.y, mstory4_StampPosWaluigi.z);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory4_SparkleModelWaluigi = sparkle;
    HuParticleEmitterParamSet(sparkle, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory4_SparkleModelWaluigi, 60.0f);
    HuParticleFlagSet((s32)mstory4_SparkleModelWaluigi, 1, 0);
    Hu3DModelAttrChange(mstory4_SparkleModelWaluigi, 4, 4);
    omPrcSetDestructor(0, mstory4_StampIdleWaluigi);
    mstory4_StampScriptWaluigi.func = mstory4_IdleStepWaluigi;
    while (1) {
        mstory4_StampScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Star Stamp.
void mstory4_StampIdleWaluigi(void) {
}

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
// The last Star Stamp appears and flies along a first path with a sparkle under it, then
// spins along a second path and vanishes.
void mstory4_StampStep1Waluigi(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *star;
    s32 i;

    path[0] = (SplinePath *)mstory4_PathCreateWaluigi(mstory4_StampPathDataWaluigi1, 0);
    path[1] = (SplinePath *)mstory4_PathCreateWaluigi(mstory4_StampPathDataWaluigi2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory4_SparkleModelWaluigi, 4, 0);
    HuParticleFlagSet(mstory4_SparkleModelWaluigi, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory4_PathEvalWaluigi(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory4_SparkleModelWaluigi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    star = mstory4_StarScriptWaluigi.obj;
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[3]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory4_StarScriptWaluigi)[1].flags |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[0]].motionNo, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory4_PathEvalWaluigi(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory4_SparkleModelWaluigi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory4_SparkleModelWaluigi, 4, 4);
    HuAudFXPlay(0x21A);
    mstory4_PathFreeWaluigi((UnkBufferHeader *)path[0]);
    mstory4_PathFreeWaluigi((UnkBufferHeader *)path[1]);
    mstory4_StampScriptWaluigi.flags = 1;
    mstory4_StampScriptWaluigi.func = mstory4_IdleStepWaluigi;
}

// Turn one character toward another.
void mstory4_ObjFaceWaluigi(omObjData *obj, omObjData *target) {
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

// Start a repeating voice for cast slot 0 (player) or 2 (Waluigi). It works on the voice
// fields of that cast slot.
void mstory4_VoiceStartWaluigi(s32 voiceNo, s32 seId) {
    if (mstory4_VoiceWaluigi[voiceNo].active == 0) {
        mstory4_VoiceWaluigi[voiceNo].active = 1;
        *(s32 *)mstory4_VoiceWaluigi[voiceNo].unk04 = seId;
        switch (voiceNo) {
            case 0:
                *(s32 *)&mstory4_VoiceWaluigi[voiceNo].unk04[4] = CharFXPlay(seId, GwStory.chr);
                break;
            case 2:
                *(s32 *)&mstory4_VoiceWaluigi[voiceNo].unk04[4] = CharFXPlay(seId, 6);
                break;
        }
    }
}

// Stop the repeating voice of a cast slot.
void mstory4_VoiceStopWaluigi(s32 index) {
    if (mstory4_VoiceWaluigi[index].active == 1) {
        mstory4_VoiceWaluigi[index].active = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory4_VoiceWaluigi[index].seNo);
                break;
        }
    }
}

// Process: play a cast slot's voice again each time its motion restarts.
void mstory4_VoiceProcWaluigi(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 5; i++) {
            if (mstory4_CastWaluigi[i].voiceOn == 1 && HmfModelData[mstory4_CastWaluigi[i].obj->model[1]].motionTime == 0.0f) {
                se = mstory4_CastWaluigi[i].voiceSe;
                switch (i) {
                    case 0:
                        mstory4_CastWaluigi[i].voiceHandle = CharFXPlay(se, GwStory.chr);
                        break;
                    case 2:
                        mstory4_CastWaluigi[i].voiceHandle = CharFXPlay(se, 6);
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}

const Vec mstory4_StarRotWaluigi1 = { 0.0f, 90.0f, 0.0f };
const Vec mstory4_UnusedVec8 = { 0.0f, -90.0f, 0.0f };

const Vec mstory4_StarRotWaluigi2 = { 0.0f, 10.0f, 0.0f };
const u32 mstory4_EarlierStampFiles[] = { 0x1d0003, 0x1d0004, 0x1d0005, 0x1d0006, 0x1d0007, 0x1d0008 };

const s32 mstory4_StampModelList[] = { 0x1D0009, 0 };
