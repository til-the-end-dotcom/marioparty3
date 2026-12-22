#include "common.h"
u8 HuSprAnimDataLoad(s32);

void mstory5_ScriptStepMario11();
extern Vec mstory5_EffectStepMario2Data1;
extern Vec mstory5_ScriptStepMario6Data1;
extern const Vec mstory5_TumbleStepPeach2Data1;
extern const Vec mstory5_TumbleStepPeach2Data2;
extern const Vec mstory5_TumbleStepPeach2Data3;
extern const Vec mstory5_TumbleStepPeach2Data4;
extern const Vec mstory5_BowserStepPeach1Data1;
extern const Vec mstory5_BowserStepPeach1Data2;
extern const Vec mstory5_BowserStepPeach1Data3;
extern const Vec mstory5_BowserStepPeach1Data4;
extern const Vec mstory5_BowserStepPeach1Data5;
extern const Vec mstory5_BowserStepPeach1Data6;
extern const Vec mstory5_BowserStepPeach1Data7;
void mstory5_SparkStepPeach1(void);
void mstory5_GuestStepPeach1(omObjData *obj);
void mstory5_GuestCopyStepPeach1(omObjData *obj);
extern void (*mstory5_SparkProcPeachData2)(void);
typedef struct MsObjSlot5 {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot5;
extern MsObjSlot5 mstory5_StarProcMarioData3[];
extern s16 mstory5_ScenePeachData1;
void mstory5_PlayerProcPeach(void);
void mstory5_TumbleProcPeach(void);
void mstory5_RivalProcPeach(void);
void mstory5_SparkProcPeach(void);
void mstory5_BowserProcPeach(void);
void mstory5_GuestProcPeach(void);
void mstory5_GuestCopyProcPeach(void);
void mstory5_StarProcPeach(void);
void mstory5_StarFloatPeach1(void);
void mstory5_EffectProcPeach(void);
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
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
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
extern s32 mstory5_MapShowStartData1;
extern s32 mstory5_MainUpdateData1;
extern s16 mstory5_MesWin;
extern s16 mstory5_TransitionModel;
extern u16 mstory5_BlackSpr;
void mstory5_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory5_ObjMoveToBEx(omObjData *, Vec *, s32, s32);
void mstory5_StarStepMario1(void);
void mstory5_StarStepMario3(void);
extern MStory5Cast mstory5_Actors[];
typedef struct MStory5ObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} MStory5ObjSlot;
extern MStory5ObjSlot mstory5_DaisyProcMarioData2;
void mstory5_ObjFaceMario(omObjData *arg0, omObjData *arg1);
void mstory5_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory5_MapShowStartData2;
void mstory5_MapShowProc(void);
typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;
extern Vec mstory5_PlayerStepMario3Data1;
extern void (*mstory5_PlayerProcMarioData7)(void);
void mstory5_IdleStepMario(void);
extern Vec mstory5_StarStepMario6Data1;
extern void (*mstory5_StarStepMario6Data2)(void);
extern Vec mstory5_ScriptStepMario4Data1;
extern void (*mstory5_StarStepMario6Data2)(void);
extern const Vec mstory5_PlayerStepPeach3Data1;
extern void (*mstory5_PlayerStepPeach2Data1)(void);
void mstory5_IdleStepPeach(void);
extern const Vec mstory5_PlayerStepPeach4Data1;
extern void (*mstory5_PlayerStepPeach2Data1)(void);
extern const Vec mstory5_StarStepPeach2Data1;
extern void (*mstory5_StarStepPeach1Data10)(void);
extern void (*mstory5_TumbleProcMarioData4)();
s32 mstory5_MotionEndCheck(s16 model);
extern s16 mstory5_TumbleProcPeachData6;
extern s16 mstory5_TumbleStepPeach3Data2;
extern void (*mstory5_TumbleStepPeach3Data1)(void);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void espAttrSet(u16, u16);
extern s32 mstory5_StarProcPeachData1;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_StarProcPeachData3;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory5_CameraApplyData1;
extern Vec mstory5_CameraApplyData2;
extern Vec mstory5_CameraApplyData3;
extern HmfModel *HmfModelData;
extern s32 mstory5_OvlEntryData2;
typedef struct MStory5Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} MStory5Actor;
extern MStory5Actor mstory5_PlayerStepMario1Data9;
extern MStory5Actor mstory5_PlayerStepMario1Data10;
extern s32 mstory5_ScriptStepMario1Data1[];
extern void (*mstory5_TumbleStepMario4Data11)(void);
extern s8 mstory5_ExitWatchData1;
void SLSaveCommon(s32);
extern void (*mstory5_DaisyStepMario2Data1)(void);
extern void (*mstory5_TumbleStepMario4Data12)(void);
extern s32 mstory5_OvlEntryData1;
void mstory5_MainUpdate(omObjData *obj);
void mstory5_ExitWatch(omObjData *obj);
void mstory5_TransitionCreate(void);
void mstory5_CameraApply();
void mstory5_ScenePeach(void);
void mstory5_SceneMario(void);
extern s32 mstory5_MapShowProcData1[];
extern s16 mstory5_MapShowProcData2[][2];
extern s16 mstory5_MapShowProcData3[];
extern s16 mstory5_MapShowProcData4[];
extern s16 mstory5_MapShowProcData5;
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
extern s16 mstory5_ModelRoot;
extern s16 mstory5_SceneMarioData1;
void mstory5_PlayerProcMario();
void mstory5_TumbleProcMario();
void mstory5_RivalProcMario();
void mstory5_DaisyProcMario();
void mstory5_BowserProcMario();
void mstory5_GuestProcMario();
void mstory5_GuestCopyProcMario();
void mstory5_StarProcMario();
void mstory5_ScriptProcAMario();
void mstory5_ScriptProcBMario();
void mstory5_EffectProcMario();
void mstory5_StarFloatMario1();
void mstory5_VoiceProcMario();
extern s32 D_800A178C_main[][6];
extern s32 mstory5_PlayerProcMarioData2[];
extern s32 mstory5_PlayerProcMarioData3[];
extern s32 mstory5_PlayerProcMarioData4[];
extern s32 mstory5_PlayerProcMarioData5[];
extern s32 mstory5_PlayerProcMarioData6[];
extern s16 mstory5_PlayerProcMarioData9[4];
extern Vec mstory5_PlayerProcMarioData8;
extern Vec mstory5_PlayerProcMarioData1;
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
void mstory5_GuestStepMario1(omObjData *obj);
void mstory5_GuestCopyStepMario1(omObjData *obj);
void mstory5_ScriptStepMario6(omObjData *obj);
void mstory5_VoiceStartMario(s32, s32);
void mstory5_VoiceStopMario(s32);
void mstory5_EffectFaceMario1(s32 arg0);
extern s16 mstory5_PlayerStepMario1Data11[];
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_TumbleProcMarioData3;
extern Vec mstory5_TumbleProcMarioData5;
extern Vec mstory5_TumbleProcMarioData1;
extern s32 mstory5_TumbleProcMarioData6[4];
extern s16 mstory5_TumbleProcMarioData7;
extern s16 mstory5_TumbleProcMarioData8;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory5_TumbleIdleMario1(void);
extern s16 mstory5_TumbleStepMario1Data12;
void mstory5_EffectStepMario1(omObjData *);
extern Vec mstory5_TumbleStepMario1Data9;
extern Vec mstory5_TumbleStepMario1Data5;
extern Vec mstory5_TumbleStepMario1Data8;
extern Vec mstory5_TumbleStepMario1Data3;
extern Vec mstory5_TumbleStepMario1Data10;
extern Vec mstory5_TumbleStepMario1Data4;
extern Vec mstory5_TumbleStepMario1Data11;
extern Vec mstory5_TumbleStepMario1Data1;
extern Vec mstory5_TumbleStepMario1Data7;
extern Vec mstory5_TumbleStepMario1Data6;
void mstory5_PlayerStepMario2();
void mstory5_StarStepMario6();
void mstory5_PlayerStepMario3();
void mstory5_PlayerStepMario1();
void mstory5_IdleStepMario();
extern s16 mstory5_TumbleStepMario3Data1;
extern s16 mstory5_TumbleStepMario4Data1;
extern Vec mstory5_TumbleStepMario4Data2;
extern Vec mstory5_TumbleStepMario4Data3;
extern Vec mstory5_TumbleStepMario4Data4;
extern Vec mstory5_TumbleStepMario4Data5;
extern Vec mstory5_TumbleStepMario4Data6;
extern Vec mstory5_TumbleStepMario4Data7;
extern Vec mstory5_TumbleStepMario4Data8;
extern Vec mstory5_TumbleStepMario4Data9;
extern Vec mstory5_TumbleStepMario4Data10;
extern s16 mstory5_TumbleStepMario4Data13;
void mstory5_EffectStepMario2();
void mstory5_ScriptStepMario2();
void mstory5_ScriptStepMario7(void);
void mstory5_ScriptStepMario8();
void mstory5_TumbleFaceMario1(s32 arg0);
void mstory5_ScriptStepMario4(omObjData *arg0);
void mstory5_ScriptStepMario9(void);
void mstory5_ScriptStepMario10(void);
void mstory5_StarStepMario2(void);
extern void (*mstory5_TumbleStepMario4Data12)(void);
extern void (*mstory5_TumbleStepMario4Data11)(void);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_RivalProcMarioData2;
extern Vec mstory5_RivalProcMarioData3;
extern Vec mstory5_RivalProcMarioData1;
void mstory5_RivalIdleMario1();
void mstory5_RivalStepMario1();
void mstory5_TumbleStepMario1();
extern Vec mstory5_DaisyProcMarioData3;
extern Vec mstory5_DaisyProcMarioData1;
extern s16 mstory5_DaisyProcMarioData4[4];
void mstory5_DaisyIdleMario1();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_BowserProcMarioData2;
extern Vec mstory5_BowserProcMarioData3;
extern Vec mstory5_BowserProcMarioData1;
void mstory5_BowserIdleMario1();
void mstory5_StarStepMario7();
void mstory5_StarStepMario8();
void mstory5_ScriptStepMario1();
void mstory5_DaisyStepMario3();
#define M5MOT(o, m, t, l) Hu3DMotionShiftSet((o)->model[1], HmfModelData[(o)->motion[m]].unk02, 0, t, l)
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_GuestProcMarioData2;
extern Vec mstory5_GuestProcMarioData3;
extern Vec mstory5_GuestProcMarioData1;
void mstory5_GuestIdleMario1();
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory5_GuestCopyProcMarioData2;
extern Vec mstory5_GuestCopyProcMarioData3;
extern Vec mstory5_GuestCopyProcMarioData1;
void mstory5_GuestCopyIdleMario1();
extern Vec mstory5_StarProcMarioData4;
extern Vec mstory5_StarProcMarioData2;
extern s32 mstory5_StarProcMarioData1;
void mstory5_StarIdleMario1();
void Hu3DModelObjReplace(s16, char *, s16, char *);
typedef struct MStory5F3 {
    f32 v[3];
} MStory5F3;
extern MStory5F3 mstory5_StarStepMario8Data1;
extern MStory5F3 mstory5_StarStepMario8Data2;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_EffectProcMarioData3;
extern Vec mstory5_EffectProcMarioData4;
extern Vec mstory5_EffectProcMarioData1;
extern s32 mstory5_EffectProcMarioData2[];
extern s16 mstory5_EffectProcMarioData5;
void mstory5_EffectIdleMario1();
extern Vec mstory5_EffectStepMario1Data1[];
extern Vec mstory5_EffectStepMario1Data2[];
void mstory5_ObjJump(omObjData *, f32, s32);
void mstory5_ScriptStepMario5(void);
extern s16 mstory5_ScriptStepMario5Data1;
void HuCharTexAnimStart(s16, s16, s16, s16);
extern Vec mstory5_ScriptStepMario7Data1;
extern Vec mstory5_ScriptStepMario8Data1;
typedef struct StorySound {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} StorySound; // sizeof 0x18
extern StorySound mstory5_VoiceStopMarioData1[];

// Build a smooth path through a list of points.
PathInfo *mstory5_ScriptPathCreateMario1(Vec *pts, s16 flags) {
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
void mstory5_ScriptPathEvalMario1(SplinePath *sp, f32 t, Vec *out) {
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
void mstory5_ScriptPathFreeMario1(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the last scene with Peach.
void mstory5_ScenePeach(void) {
    mstory5_MesWinCreate();
    mstory5_ScenePeachData1 = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory5_PlayerProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_TumbleProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_RivalProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_BowserProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_GuestProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_GuestCopyProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_StarProcPeach, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_StarFloatPeach1, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_EffectProcPeach, 0x384, 0x800, 0);
    omAddPrcObj(mstory5_SparkProcPeach, 0x384, 0x800, 0);
    omAddPrcObj(mstory5_VoiceProcPeach, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory5_ScenePeachData1, 4, 4);
}

// Step that does nothing.
void mstory5_IdleStepPeach(void) {
}

extern MStory5Cast mstory5_ActorsPeach[];
extern const s32 mstory5_PlayerProcPeachData2[];
extern const s32 mstory5_PlayerProcPeachData3[];
extern const s32 mstory5_PlayerProcPeachData4[];
extern const s32 mstory5_PlayerProcPeachData5[];
extern s16 mstory5_PlayerProcPeachData7[4];
extern Vec mstory5_PlayerProcPeachData6;
extern const Vec mstory5_PlayerProcPeachData1;
void mstory5_PlayerIdlePeach1(void);
// Create the player character and run its steps.
void mstory5_PlayerProcPeach(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory5_ActorsPeach[0].obj = obj;
    mstory5_ActorsPeach[0].flags = 0;
    mstory5_ActorsPeach[0].unk0C = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
    if (GwStory.unk1 == 5) {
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
    MotionRead(obj, 5, mstory5_PlayerProcPeachData2[chr]);
    MotionRead(obj, 6, mstory5_PlayerProcPeachData3[chr]);
    MotionRead(obj, 7, mstory5_PlayerProcPeachData4[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory5_PlayerProcPeachData5[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    mstory5_PlayerProcPeachData7[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory5_PlayerProcPeachData7[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory5_PlayerProcPeachData7[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory5_PlayerProcPeachData7[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerProcPeachData7[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory5_PlayerProcPeachData6 = mstory5_PlayerProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_PlayerProcPeachData6.x, mstory5_PlayerProcPeachData6.y, mstory5_PlayerProcPeachData6.z);
    Hu3DModelPosSet(obj->model[2], mstory5_PlayerProcPeachData6.x, -5.0f, mstory5_PlayerProcPeachData6.z);
    Hu3DModelPosSet(obj->model[4], mstory5_PlayerProcPeachData6.x, mstory5_PlayerProcPeachData6.y, mstory5_PlayerProcPeachData6.z);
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

const Vec mstory5_PlayerProcPeachData1 = { -120.0f, 0.0f, 480.0f };

const Vec mstory5_TumbleProcPeachData1 = { 38.0f, 100.0f, 214.0f };

const Vec mstory5_RivalProcPeachData1 = { 150.0f, 0.0f, 384.0f };

const Vec mstory5_BowserProcPeachData1 = { 800.0f, 0.0f, 380.0f };

const Vec mstory5_GuestProcPeachData1 = { -700.0f, 0.0f, 300.0f };

const Vec mstory5_GuestCopyProcPeachData1 = { -800.0f, 0.0f, 500.0f };

const Vec mstory5_StarProcPeachData2 = { 0.0f, 200.0f, 150.0f };

const Vec mstory5_EffectProcPeachData1 = { 0.0f, 200.0f, 100.0f };

const s32 mstory5_PlayerProcPeachData2[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory5_PlayerProcPeachData3[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory5_PlayerProcPeachData4[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory5_PlayerProcPeachData5[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };


void mstory5_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2);
void mstory5_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory5_MotionEndWait(s16 model);
void mstory5_MapShowStart(s32 arg0);
s32 mstory5_MapShowDoneGet(void);
void mstory5_MesWinShow(void);
void mstory5_MesWinHide(void);
void mstory5_MesSay(s32 mesNo);
s32 mstory5_IsPlayerChr(s32 arg0);
void mstory5_TumbleStepPeach2(omObjData *obj);
void mstory5_TumbleStepPeach3(omObjData *obj);
void mstory5_BowserStepPeach1(omObjData *obj);
void mstory5_StarStepPeach1(omObjData *obj);
void mstory5_VoiceStartPeach(s32, s32);
void mstory5_VoiceStopPeach(s32);
extern s16 mstory5_PlayerStepPeach1Data15;
extern s16 mstory5_PlayerStepPeach1Data16[];

// A step of the player character: moves, turns, changes motion, plays a voice, plays sound, shows messages, shows or hides models.
void mstory5_PlayerStepPeach1(omObjData *obj) {
    static const Vec mstory5_PlayerStepPeach1Data1 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data2 = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data3 = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data4 = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data5 = { 0.0f, 135.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data6 = { 230.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Data7 = { 680.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Data8 = { -70.0f, 0.0f, 480.0f };
    static const Vec mstory5_PlayerStepPeach1Data9 = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory5_PlayerStepPeach1Data10 = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory5_PlayerStepPeach1Data11 = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data12 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepPeach1Data13 = { 0.0f, -26.565f, 0.0f };
    static const char mstory5_PlayerStepPeach1Data14[] = "item_hook";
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
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, (char *)mstory5_PlayerStepPeach1Data14);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    while (!(mstory5_ActorsPeach[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory5_ActorsPeach[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory5_PlayerStepPeach1Data15, 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x47);
    motion = Hu3DModelObjGroupGet(model, (char *)mstory5_PlayerStepPeach1Data14);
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
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, (char *)mstory5_PlayerStepPeach1Data14, 0x1B, 0x45);
    mstory5_MapShowStart(3);
    while (mstory5_MapShowDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3E : 0x5B31);
    mstory5_MesWinHide();
    Hu3DMotionCopy(model, obj->motion[5]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[6]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    HuAudSeqFadeOut(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerStepPeach1Data16[0]);
    mstory5_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    obj1 = mstory5_ActorsPeach[6].obj;
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Data13, 3);
    mstory5_ObjMoveTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Data9, 5);
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Data11, 3);
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_TumbleStepPeach3;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerStepPeach1Data16[1]);
    mstory5_ObjRotTo(obj1, (Vec *)&mstory5_PlayerStepPeach1Data12, 3);
    mstory5_ObjMoveToEx(obj1, (Vec *)&mstory5_PlayerStepPeach1Data10, 10, 0);
    mstory5_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerStepPeach1Data16[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3F : 0x5B32);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    mstory5_ActorsPeach[3].func = (void (*)(void))mstory5_BowserStepPeach1;
    mstory5_ActorsPeach[6].func = (void (*)(void))mstory5_StarStepPeach1;
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_TumbleStepPeach2;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data3, 20);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data6, 20);
    mstory5_VoiceStopPeach(0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 2)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjMoveToEx(obj, (Vec *)&mstory5_PlayerStepPeach1Data8, 30, 0);
    mstory5_VoiceStopPeach(0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    for (i = 0; i < 2; i++) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 5, 0);
        Hu3DMotionSpeedSet(model, 5.0f);
        mstory5_MotionEndWait(model);
        Hu3DMotionCopy(model, obj->motion[9]);
        Hu3DMotionAttrChange(model, 4, 4);
        Hu3DMotionAttrChange(model, 2, 0);
        Hu3DMotionSpeedSet(model, 5.0f);
        Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
        while (HmfModelData[model].unk40 > 0.0f) {
            HuPrcVSleep();
        }
        Hu3DMotionAttrChange(model, 4, 0);
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionSpeedSet(model, 1.0f);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data5, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data3, 15);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory5_VoiceStartPeach(0, 0x1F);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_PlayerStepPeach1Data7, 30);
    mstory5_VoiceStopPeach(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_ActorsPeach[0].func = mstory5_IdleStepPeach;
}

// A step of the player character: changes motion.
void mstory5_PlayerStepPeach2(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_PlayerStepPeach2Data1 = mstory5_IdleStepPeach;
}

// A step of the player character: turns.
void mstory5_PlayerStepPeach3(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_PlayerStepPeach3Data1, 10);
    mstory5_PlayerStepPeach2Data1 = mstory5_IdleStepPeach;
}

// A step of the player character: turns.
void mstory5_PlayerStepPeach4(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_PlayerStepPeach4Data1, 10);
    mstory5_PlayerStepPeach2Data1 = mstory5_IdleStepPeach;
}

const Vec mstory5_PlayerStepPeach3Data1 = { 0.0f, 150.0f, 0.0f };

const Vec mstory5_PlayerStepPeach4Data1 = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_TumbleProcPeachData2;
extern Vec mstory5_TumbleProcPeachData3;
extern const Vec mstory5_TumbleProcPeachData1;
extern s32 mstory5_TumbleProcPeachData4[3];
extern s16 mstory5_TumbleProcPeachData5;
void mstory5_TumbleIdlePeach1(void);
// Create Tumble and run its steps.
void mstory5_TumbleProcPeach(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_TumbleProcPeachData2.obj = obj;
    mstory5_TumbleProcPeachData2.unk8 = 0;
    mstory5_TumbleProcPeachData2.unkC = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory5_TumbleProcPeachData3 = mstory5_TumbleProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_TumbleProcPeachData3.x, mstory5_TumbleProcPeachData3.y, mstory5_TumbleProcPeachData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_TumbleProcPeachData3.x, -5.0f, mstory5_TumbleProcPeachData3.z);
    data = DataRead(0xA007E);
    mstory5_TumbleProcPeachData4[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory5_TumbleProcPeachData5, 1, 0);
    HmfAnimBankSet(mstory5_TumbleProcPeachData5, 0);
    mstory5_TumbleProcPeachData6 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory5_TumbleProcPeachData5, 0, "c204n_0_DEF");
    mstory5_TumbleProcPeachData4[0] = HmfAnimTbl[mstory5_TumbleProcPeachData4[0]].unk_00;
    data = DataRead(0xA0080);
    mstory5_TumbleProcPeachData4[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory5_TumbleProcPeachData4[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcPeachData6, mstory5_TumbleProcPeachData5);
    omPrcSetDestructor(0, mstory5_TumbleIdlePeach1);
    mstory5_TumbleProcPeachData2.func = mstory5_IdleStepPeach;
    while (TRUE) {
        mstory5_TumbleProcPeachData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of Tumble that does nothing.
void mstory5_TumbleIdlePeach1(void) {
}

const Vec mstory5_TumbleStepPeach1Data1 = { -5.0f, 300.0f, 0.0f };

extern const Vec mstory5_TumbleStepPeach1Data1;
extern const Vec mstory5_TumbleStepPeach1Data3;
extern const Vec mstory5_TumbleStepPeach1Data4;
extern const Vec mstory5_TumbleStepPeach1Data5;
extern const Vec mstory5_TumbleStepPeach1Data6;
extern const Vec mstory5_TumbleStepPeach1Data7;
extern const Vec mstory5_TumbleStepPeach1Data8;
extern const Vec mstory5_TumbleStepPeach1Data9;
extern const Vec mstory5_TumbleStepPeach1Data10;
extern const Vec mstory5_TumbleStepPeach1Data11;
extern s16 mstory5_TumbleStepPeach1Data12;
void mstory5_StarStepPeach2();
void mstory5_EffectStepPeach1();
const Vec mstory5_TumbleStepPeach1Data2 = { 10.0f, 378.9f, 0.0f };

// A step of Tumble: moves, turns, changes motion, shows messages.
void mstory5_TumbleStepPeach1(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach2;
    mstory5_ActorsPeach[6].func = (void (*)(void))mstory5_StarStepPeach2;
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_TumbleStepPeach1Data2, 30);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach1Data9, 20);
    HuPrcSleep(30);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data5, 10);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach1Data8, 15);
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach3;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data3, 10);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcPeachData6, mstory5_TumbleStepPeach1Data12);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3C : 0x5B2F);
    mstory5_MesWinHide();
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcPeachData6, mstory5_TumbleProcPeachData5);
    mstory5_ObjRotToXYZ(mstory5_ActorsPeach[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory5_ObjRotTo(mstory5_ActorsPeach[6].obj, &mstory5_TumbleStepPeach1Data10, 10);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data4, 20);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A3D : 0x5B30);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_ActorsPeach[6].obj->model[1], HmfModelData[mstory5_ActorsPeach[6].obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjRotTo(mstory5_ActorsPeach[6].obj, &mstory5_TumbleStepPeach1Data11, 10);
    mstory5_ActorsPeach[7].func = (void (*)(void))mstory5_EffectStepPeach1;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data1, 20);
    Hu3DMotionShiftSet(mstory5_ActorsPeach[0].obj->model[1], HmfModelData[mstory5_ActorsPeach[0].obj->motion[10]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_ActorsPeach[0].func = (void (*)(void))mstory5_PlayerStepPeach1;
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data7, 50);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach1Data6, 40);
    mstory5_ActorsPeach[1].func = (void (*)(void))mstory5_IdleStepPeach;
}

// A step of Tumble: moves, turns, shows or hides models.
void mstory5_TumbleStepPeach2(omObjData *obj) {
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepPeach2Data4, 20);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach2Data1, 20);
    while (!(mstory5_ActorsPeach[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToEx(obj, &mstory5_TumbleStepPeach2Data3, 30, 0);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepPeach2Data2, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_ActorsPeach[1].func = mstory5_IdleStepPeach;
}

// A step of Tumble: places models.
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
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcPeachData6, mstory5_TumbleStepPeach3Data2);
    mstory5_TumbleStepPeach3Data1 = mstory5_IdleStepPeach;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_RivalProcPeachData2;
extern Vec mstory5_RivalProcPeachData3;
extern const Vec mstory5_RivalProcPeachData1;
void mstory5_RivalIdlePeach1();
void mstory5_RivalStepPeach1();

// Create the rival and run its steps.
void mstory5_RivalProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_RivalProcPeachData2.obj = obj;
    mstory5_RivalProcPeachData2.unk8 = 0;
    mstory5_RivalProcPeachData2.unkC = 0;
    if (mstory5_IsPlayerChr(2) == 0) {
        obj->model[1] = ModelRead3(0x700A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
        MotionRead(obj, 0, 0x70000);
        MotionRead(obj, 1, 0x1D0050);
        MotionRead(obj, 2, 0x1D0051);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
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
    mstory5_RivalProcPeachData3 = mstory5_RivalProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_RivalProcPeachData3.x, mstory5_RivalProcPeachData3.y, mstory5_RivalProcPeachData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_RivalProcPeachData3.x, -5.0f, mstory5_RivalProcPeachData3.z);
    omPrcSetDestructor(0, mstory5_RivalIdlePeach1);
    mstory5_RivalProcPeachData2.func = mstory5_RivalStepPeach1;
    while (1) {
        mstory5_RivalProcPeachData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of the rival that does nothing.
void mstory5_RivalIdlePeach1(void) {
}

const Vec mstory5_TumbleStepPeach1Data3 = { 20.0f, 320.0f, 0.0f };
const Vec mstory5_MenuData13 = { 0.0f, 450.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data4 = { 0.0f, 225.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data5 = { 0.0f, 134.2f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data6 = { 0.0f, 320.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data7 = { -30.0f, 260.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data8 = { 238.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach1Data9 = { 88.0f, 100.0f, 360.0f };
const Vec mstory5_MenuData14 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data10 = { 30.0f, -20.0f, 0.0f };

const Vec mstory5_TumbleStepPeach1Data11 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_TumbleStepPeach2Data1 = { 388.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Data2 = { 818.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Data3 = { -12.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepPeach2Data4 = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_MenuData15 = { 0.0f, 270.0f, 0.0f };

const Vec mstory5_RivalStepPeach1Data1 = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory5_RivalStepPeach1Data2)(void);
void mstory5_TumbleStepPeach1();

// A step of the rival: moves, changes motion, plays a voice, shows or hides models.
void mstory5_RivalStepPeach1(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory5_IsPlayerChr(2) == 0) {
        CharFXPlay(0x26B, 2);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory5_TumbleStepPeach3Data1 = mstory5_TumbleStepPeach1;
    HuPrcSleep(70);
    if (mstory5_IsPlayerChr(2) == 0) {
        CharFXPlay(0x286, 2);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_RivalStepPeach1Data1, 40);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_RivalStepPeach1Data2 = mstory5_IdleStepPeach;
}

typedef struct MStory5Spark {
    /* 0x00 */ f32 t;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
} MStory5Spark; // sizeof 0x1C
extern MStory5Spark mstory5_SparkProcPeachData3[16];
extern omObjData *mstory5_SparkProcPeachData1;
typedef struct SprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} SprModelEntry;
extern SprModelEntry *D_800CBB60_main;
s32 HmfSprModelLink(s16, s32);
void HmfSprAlphaSet(s16, s32);
void HmfSprColorSet(s16, s32, s32, s32);

// Create the sprite effect and run its steps.
void mstory5_SparkProcPeach(void) {
    omObjData *obj;
    void *data;
    s32 base;
    s32 r;
    s16 spr;
    s16 model;
    s32 i;
    f32 s;

    obj = omAddObj(0x14, 0x14, 1, -1, NULL);
    mstory5_SparkProcPeachData1 = obj;
    for (i = 0; i < 16; i++) {
        if (i == 0) {
            data = DataRead(0x1D0036);
            r = HmfSprModelCreate(data, 0xA89, 8);
            base = r;
            DataClose(data);
        } else {
            r = HmfSprModelLink(base, 8);
        }
        spr = r;
        HmfSprColorSet(spr, 0xF0, 0x40, 8);
        HmfSprAlphaSet(spr, 0x80);
        model = D_800CBB60_main[spr].model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(model, 0x70000000, 0x70000000);
        Hu3DMotionAttrChange(model, 2, 2);
        Hu3DModelAttrChange(model, 4, 4);
        obj->model[i + 1] = model;
        mstory5_SparkProcPeachData3[i].t = -10.0f;
        mstory5_SparkProcPeachData3[i].pos.x = 0.0f;
        mstory5_SparkProcPeachData3[i].pos.y = 0.0f;
        mstory5_SparkProcPeachData3[i].pos.z = 0.0f;
        mstory5_SparkProcPeachData3[i].vel.x = 0.0f;
        mstory5_SparkProcPeachData3[i].vel.y = 0.0f;
        mstory5_SparkProcPeachData3[i].vel.z = 0.0f;
    }
    mstory5_SparkProcPeachData2 = mstory5_IdleStepPeach;
    while (TRUE) {
        ((void (*)(omObjData *))mstory5_SparkProcPeachData2)(obj);
        for (i = 0; i < 16; i++) {
            if (mstory5_SparkProcPeachData3[i].t < 0.0f) {
                continue;
            }
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
            s = mstory5_SparkProcPeachData3[i].t / 40.0f * 3.0f + 1.0f;
            Hu3DModelScaleSet(obj->model[i + 1], s, s, s);
            Hu3DModelPosSet(obj->model[i + 1], mstory5_SparkProcPeachData3[i].pos.x, mstory5_SparkProcPeachData3[i].pos.y, mstory5_SparkProcPeachData3[i].pos.z);
            mstory5_SparkProcPeachData3[i].pos.x += mstory5_SparkProcPeachData3[i].vel.x;
            mstory5_SparkProcPeachData3[i].pos.y += mstory5_SparkProcPeachData3[i].vel.y;
            mstory5_SparkProcPeachData3[i].pos.z += mstory5_SparkProcPeachData3[i].vel.z;
            mstory5_SparkProcPeachData3[i].t++;
            if (mstory5_SparkProcPeachData3[i].t >= 40.0f) {
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                mstory5_SparkProcPeachData3[i].t = -10.0f;
            }
        }
        HuPrcVSleep();
    }
}

extern s32 mstory5_SparkStepPeach1Data1;
extern omObjData *mstory5_SparkStepPeach1Data2;
// A step of the sprite effect: shows or hides models, places models.
void mstory5_SparkStepPeach1(void) {
    omObjData *obj;
    HmfModel *m;
    Vec pos;
    Vec rot;
    Vec off;
    s32 i;
    s16 mdl;

    if (mstory5_SparkStepPeach1Data1 >= 3) {
        mstory5_SparkStepPeach1Data1 = 0;
        obj = mstory5_SparkStepPeach1Data2;
        mdl = obj->model[1];
        pos.x = HmfModelData[mdl].pos.x;
        pos.y = HmfModelData[mdl].pos.y;
        pos.z = HmfModelData[mdl].pos.z;
        rot.x = HmfModelData[mdl].rot.x;
        rot.y = HmfModelData[mdl].rot.y;
        rot.z = HmfModelData[mdl].rot.z;
        for (i = 0; i < 16; i++) {
            if (mstory5_SparkProcPeachData3[i].t < 0.0f) {
                off.x = 0.0f;
                off.y = 150.0f;
                off.z = 300.0f;
                mstory5_SparkProcPeachData3[i].pos.x = cosdf(rot.y) * off.x + pos.x - sindf(rot.y) * off.z;
                mstory5_SparkProcPeachData3[i].pos.y = pos.y + off.y;
                mstory5_SparkProcPeachData3[i].pos.z = sindf(rot.y) * off.x + pos.z + cosdf(rot.y) * off.z;
                mstory5_SparkProcPeachData3[i].vel.x = sindf(rot.y) * 5.0f;
                mstory5_SparkProcPeachData3[i].vel.y = cosdf(120.0f) * 5.0f;
                mstory5_SparkProcPeachData3[i].vel.z = cosdf(rot.y) * 5.0f;
                mstory5_SparkProcPeachData3[i].t = 0.0f;
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                break;
            }
        }
    }
    mstory5_SparkStepPeach1Data1++;
}

extern const Vec mstory5_BowserProcPeachData1;
extern Vec mstory5_BowserProcPeachData2;
void mstory5_BowserIdlePeach1(void);

// Create Bowser and run its steps.
void mstory5_BowserProcPeach(void) {
    omObjData *obj = omAddObj(0x14, 16, 8, -1, NULL);

    mstory5_ActorsPeach[3].obj = obj;
    mstory5_ActorsPeach[3].flags = 0;
    mstory5_ActorsPeach[3].unk0C = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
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
    mstory5_BowserProcPeachData2 = mstory5_BowserProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_BowserProcPeachData2.x, mstory5_BowserProcPeachData2.y, mstory5_BowserProcPeachData2.z);
    Hu3DModelPosSet(obj->model[2], mstory5_BowserProcPeachData2.x, -5.0f, mstory5_BowserProcPeachData2.z);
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

// A step of Bowser: moves, turns, changes motion, plays sound, shows messages, shows or hides models.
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
    mstory5_ActorsPeach[4].func = (void (*)(void))mstory5_GuestStepPeach1;
    mstory5_ActorsPeach[5].func = (void (*)(void))mstory5_GuestCopyStepPeach1;
    mstory5_ActorsPeach[3].flags |= 2;
    mstory5_ObjMoveTo(obj, &mstory5_BowserStepPeach1Data1, 40);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x29C);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A41 : 0x5B34);
    mstory5_MesWinHide();
    mstory5_ActorsPeach[3].flags |= 8;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjMoveTo(mstory5_ActorsPeach[1].obj, &mstory5_BowserStepPeach1Data7, 10);
    HuAudFXPlay(0x2A8);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A42 : 0x5B35);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ActorsPeach[3].flags |= 0x10;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Data4, 10);
    mstory5_ObjMoveToEx(obj, &mstory5_BowserStepPeach1Data2, 40, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ActorsPeach[3].flags |= 1;
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Data6, 90);
    HuPrcSleep(60);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Data5, 20);
    mstory5_ActorsPeach[3].flags |= 4;
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_BowserStepPeach1Data3, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjRotTo(obj, &mstory5_BowserStepPeach1Data4, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    HuPrcSleep(30);
    HuAudFXPlay(0x21B);
    fp = &mstory5_SparkProcPeachData2;
    *fp = mstory5_SparkStepPeach1;
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    *fp = mstory5_IdleStepPeach;
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(40);
    HuAudFXPlay(0x29E);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(2) == 0 ? 0x5A44 : 0x5B37);
    mstory5_MesWinHide();
    mstory5_ActorsPeach[3].flags |= 0x20;
    HuPrcSleep(50);
    mstory5_ExitSetA();
    mstory5_ActorsPeach[3].func = mstory5_IdleStepPeach;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_GuestProcPeachData2;
extern Vec mstory5_GuestProcPeachData3;
extern const Vec mstory5_GuestProcPeachData1;
void mstory5_GuestIdlePeach1();

// Create the second guest model and run its steps.
void mstory5_GuestProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_GuestProcPeachData2.obj = obj;
    mstory5_GuestProcPeachData2.unk8 = 0;
    mstory5_GuestProcPeachData2.unkC = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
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
    mstory5_GuestProcPeachData3 = mstory5_GuestProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_GuestProcPeachData3.x, mstory5_GuestProcPeachData3.y, mstory5_GuestProcPeachData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_GuestProcPeachData3.x, -5.0f, mstory5_GuestProcPeachData3.z);
    omPrcSetDestructor(0, mstory5_GuestIdlePeach1);
    mstory5_GuestProcPeachData2.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_GuestProcPeachData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of the second guest model that does nothing.
void mstory5_GuestIdlePeach1(void) {
}

extern const Vec mstory5_GuestStepPeach1Data1;
extern const Vec mstory5_GuestStepPeach1Data2;
extern const Vec mstory5_GuestStepPeach1Data3;
extern const Vec mstory5_GuestStepPeach1Data4;

// A step of the second guest model: moves, turns, changes motion, shows or hides models.
void mstory5_GuestStepPeach1(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_ObjMoveTo(obj, &mstory5_GuestStepPeach1Data1, 40);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 8)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_GuestStepPeach1Data4, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory5_ObjRotTo(obj, &mstory5_GuestStepPeach1Data3, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_GuestStepPeach1Data2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_GuestStepPeach1Data4, 10);
    while (!(mstory5_ActorsPeach[3].flags & 4)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_GuestStepPeach1Data3, 30);
    while (!(mstory5_ActorsPeach[3].flags & 0x20)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
        mstory5_MotionEndWait(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory5_GuestCopyProcPeachData2;
extern Vec mstory5_GuestCopyProcPeachData3;
extern const Vec mstory5_GuestCopyProcPeachData1;
void mstory5_GuestCopyIdlePeach1();

// Create the copy of the guest model and run its steps.
void mstory5_GuestCopyProcPeach(void) {
    omObjData *obj;
    omObjData *temp_s0;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_GuestCopyProcPeachData2.obj = obj;
    mstory5_GuestCopyProcPeachData2.unk8 = 0;
    mstory5_GuestCopyProcPeachData2.unkC = 0;
    temp_s0 = (&mstory5_GuestCopyProcPeachData2)[-1].obj;
    obj->model[1] = Hu3DModelLink(temp_s0->model[1]);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
    Hu3DMotionCopy(obj->model[1], temp_s0->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_GuestCopyProcPeachData3 = mstory5_GuestCopyProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_GuestCopyProcPeachData3.x, mstory5_GuestCopyProcPeachData3.y, mstory5_GuestCopyProcPeachData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_GuestCopyProcPeachData3.x, -5.0f, mstory5_GuestCopyProcPeachData3.z);
    omPrcSetDestructor(0, mstory5_GuestCopyIdlePeach1);
    mstory5_GuestCopyProcPeachData2.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_GuestCopyProcPeachData2.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec mstory5_GuestCopyStepPeach1Data1;
extern const Vec mstory5_GuestCopyStepPeach1Data2;
extern const Vec mstory5_GuestCopyStepPeach1Data3;
extern const Vec mstory5_GuestCopyStepPeach1Data4;

// A step of the copy of the guest model: moves, turns, changes motion, shows or hides models.
void mstory5_GuestCopyStepPeach1(omObjData *obj) {
    omObjData *other = mstory5_ActorsPeach[4].obj;
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_ObjMoveTo(obj, &mstory5_GuestCopyStepPeach1Data1, 40);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 8)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[3]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_ActorsPeach[3].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_GuestCopyStepPeach1Data4, 40);
    while (!(mstory5_ActorsPeach[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory5_ObjRotTo(obj, &mstory5_GuestCopyStepPeach1Data3, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjMoveTo(obj, &mstory5_GuestCopyStepPeach1Data2, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_GuestCopyStepPeach1Data4, 10);
    while (!(mstory5_ActorsPeach[3].flags & 4)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_GuestCopyStepPeach1Data3, 30);
    while (!(mstory5_ActorsPeach[3].flags & 0x20)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
        mstory5_MotionEndWait(model);
    }
}

// Step of the copy of the guest model that does nothing.
void mstory5_GuestCopyIdlePeach1(void) {
}

extern Vec mstory5_StarProcPeachData4;
extern const Vec mstory5_StarProcPeachData2;
void mstory5_StarIdlePeach1();

// Create the Millennium Star and run its steps.
void mstory5_StarProcPeach(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_StarProcPeachData3.obj = obj;
    mstory5_StarProcPeachData3.unk8 = 0;
    mstory5_StarProcPeachData3.unkC = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory5_ScenePeachData1);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory5_StarProcPeachData4 = mstory5_StarProcPeachData2;
    Hu3DModelPosSet(obj->model[1], mstory5_StarProcPeachData4.x, mstory5_StarProcPeachData4.y, mstory5_StarProcPeachData4.z);
    Hu3DModelPosSet(obj->model[2], mstory5_StarProcPeachData4.x, -5.0f, mstory5_StarProcPeachData4.z);
    omPrcSetDestructor(0, mstory5_StarIdlePeach1);
    mstory5_StarProcPeachData3.func = mstory5_IdleStepPeach;
    mstory5_StarProcPeachData1 = 1;
    while (1) {
        mstory5_StarProcPeachData3.func(obj);
        HuPrcVSleep();
    }
}

// Step of the Millennium Star that does nothing.
void mstory5_StarIdlePeach1(void) {
}

const Vec mstory5_BowserStepPeach1Data1 = { 350.0f, 0.0f, 380.0f };
const Vec mstory5_MenuData16 = { 1350.0f, 0.0f, 380.0f };

const Vec mstory5_BowserStepPeach1Data2 = { 350.0f, 0.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Data3 = { 150.0f, 0.0f, 400.0f };

const Vec mstory5_BowserStepPeach1Data4 = { 0.0f, 0.0f, 0.0f };
const Vec mstory5_MenuData17 = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_MenuData18 = { 0.0f, -90.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Data5 = { 0.0f, -26.565f, 0.0f };

const Vec mstory5_BowserStepPeach1Data6 = { 0.0f, 20.0f, 0.0f };

const Vec mstory5_BowserStepPeach1Data7 = { 68.0f, 100.0f, 214.0f };

const Vec mstory5_GuestStepPeach1Data1 = { -280.0f, 0.0f, 300.0f };
const Vec mstory5_MenuData19 = { 820.0f, 0.0f, 300.0f };

const Vec mstory5_GuestStepPeach1Data2 = { -180.0f, 0.0f, 300.0f };
const Vec mstory5_MenuData20 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_GuestStepPeach1Data3 = { 0.0f, 90.0f, 0.0f };

const Vec mstory5_GuestStepPeach1Data4 = { 0.0f, 135.0f, 0.0f };

const Vec mstory5_GuestCopyStepPeach1Data1 = { -300.0f, 0.0f, 500.0f };
const Vec mstory5_MenuData21 = { 800.0f, 0.0f, 500.0f };

const Vec mstory5_GuestCopyStepPeach1Data2 = { -200.0f, 0.0f, 500.0f };
const Vec mstory5_MenuData22 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_GuestCopyStepPeach1Data3 = { 0.0f, 90.0f, 0.0f };

const Vec mstory5_GuestCopyStepPeach1Data4 = { 0.0f, 125.0f, 0.0f };

extern const Vec mstory5_StarStepPeach1Data3;
extern const Vec mstory5_StarStepPeach1Data4;
extern const Vec mstory5_StarStepPeach1Data5;
extern const Vec mstory5_StarStepPeach1Data6;
extern const Vec mstory5_StarStepPeach1Data7;
extern const Vec mstory5_StarStepPeach1Data8;
extern s32 mstory5_StarStepPeach1Data9;
// A step of the Millennium Star: moves, turns, shows or hides models.
void mstory5_StarStepPeach1(omObjData *obj) {
    static const Vec mstory5_StarStepPeach1Data1 = { 250.0f, 0.0f, 150.0f };
    static const Vec mstory5_StarStepPeach1Data2 = { 800.0f, 0.0f, 350.0f };

    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Data5, 20);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_StarStepPeach1Data1, 20);
    while (!(mstory5_StarStepPeach1Data9 & 2)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToEx(obj, &mstory5_StarStepPeach1Data3, 30, 0);
    while (!(mstory5_StarStepPeach1Data9 & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Data8, 40);
    while (!(mstory5_StarStepPeach1Data9 & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Data5, 15);
    mstory5_ObjMoveToEx(obj, &mstory5_StarStepPeach1Data4, 5, 0);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Data6, 10);
    mstory5_ObjRotTo(obj, &mstory5_StarStepPeach1Data7, 10);
    mstory5_ObjMoveToEx(obj, (Vec *)&mstory5_StarStepPeach1Data2, 20, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_StarStepPeach1Data10 = mstory5_IdleStepPeach;
}

// A step of the Millennium Star: turns.
void mstory5_StarStepPeach2(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_StarStepPeach2Data1, 20);
    mstory5_StarStepPeach1Data10 = mstory5_IdleStepPeach;
}

// Make the Millennium Star float up and down.
void mstory5_StarFloatPeach1(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory5_StarProcPeachData1 != 0) {
        model = mstory5_StarProcPeachData3.obj->model[1];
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
    s32 unk8;
    s32 unkC;
} mstory5_EffectProcPeachData3;
extern Vec mstory5_EffectProcPeachData4;
extern const Vec mstory5_EffectProcPeachData1;
extern const s32 mstory5_EffectProcPeachData2[];
void mstory5_EffectIdlePeach1();

// Create the effect models and run its steps.
void mstory5_EffectProcPeach(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory5_EffectProcPeachData3.obj = obj;
    mstory5_EffectProcPeachData3.unk8 = 0;
    mstory5_EffectProcPeachData3.unkC = 0;
    obj->model[1] = ModelRead3(mstory5_EffectProcPeachData2[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory5_EffectProcPeachData4 = mstory5_EffectProcPeachData1;
    Hu3DModelPosSet(obj->model[1], mstory5_EffectProcPeachData4.x, mstory5_EffectProcPeachData4.y, mstory5_EffectProcPeachData4.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory5_PlayerStepPeach1Data15 = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory5_PlayerStepPeach1Data15, 60.0f);
    HuParticleFlagSet(mstory5_PlayerStepPeach1Data15, 1, 0);
    Hu3DModelAttrChange(mstory5_PlayerStepPeach1Data15, 4, 4);
    omPrcSetDestructor(0, mstory5_EffectIdlePeach1);
    mstory5_EffectProcPeachData3.func = mstory5_IdleStepPeach;
    while (1) {
        mstory5_EffectProcPeachData3.func(obj);
        HuPrcVSleep();
    }
}

// Step of the effect models that does nothing.
void mstory5_EffectIdlePeach1(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot;
extern Vec mstory5_EffectStepPeach1Data1[];
extern Vec mstory5_EffectStepPeach1Data2[];
// A step of the effect models: changes motion, plays sound, shows or hides models, places models.
void mstory5_EffectStepPeach1(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)mstory5_ScriptPathCreateMario1(mstory5_EffectStepPeach1Data1, 0);
    path[1] = (SplinePath *)mstory5_ScriptPathCreateMario1(mstory5_EffectStepPeach1Data2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory5_PlayerStepPeach1Data15, 4, 0);
    HuParticleFlagSet(mstory5_PlayerStepPeach1Data15, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory5_ScriptPathEvalMario1(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory5_PlayerStepPeach1Data15, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = mstory5_StarProcPeachData3.obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[2]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory5_StarProcPeachData3)[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory5_ScriptPathEvalMario1(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory5_PlayerStepPeach1Data15, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory5_PlayerStepPeach1Data15, 4, 4);
    HuAudFXPlay(0x21A);
    mstory5_ScriptPathFreeMario1((UnkBufferHeader *)path[0]);
    mstory5_ScriptPathFreeMario1((UnkBufferHeader *)path[1]);
    mstory5_EffectProcPeachData3.unk8 = 1;
    mstory5_EffectProcPeachData3.func = mstory5_IdleStepPeach;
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

const Vec mstory5_StarStepPeach1Data3 = { -150.0f, 0.0f, 150.0f };

const Vec mstory5_StarStepPeach1Data4 = { 50.0f, 0.0f, 350.0f };

const Vec mstory5_StarStepPeach1Data5 = { 0.0f, 90.0f, 0.0f };
const Vec mstory5_MenuData23 = { 0.0f, -90.0f, 0.0f };

const Vec mstory5_StarStepPeach1Data6 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_StarStepPeach1Data7 = { 0.0f, 0.0f, -20.0f };

const Vec mstory5_StarStepPeach1Data8 = { 0.0f, 135.0f, 0.0f };

const Vec mstory5_StarStepPeach2Data1 = { 0.0f, 10.0f, 0.0f };
const u32 mstory5_MenuData24[] = { 0x1d0003, 0x1d0004, 0x1d0005 };

const s32 mstory5_EffectProcPeachData2[] = { 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009, 0 };

// Start a character voice.
void mstory5_VoiceStartPeach(s32 idx, s32 se) {
    if (mstory5_ActorsPeach[idx].unk0C == 0) {
        mstory5_ActorsPeach[idx].unk0C = 1;
        mstory5_ActorsPeach[idx].unk10 = se;
        switch (idx) {
            case 0:
                mstory5_ActorsPeach[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (mstory5_IsPlayerChr(2) == 0) {
                    mstory5_ActorsPeach[idx].unk14 = CharFXPlay(se, 2);
                } else {
                    mstory5_ActorsPeach[idx].unk14 = CharFXPlay(se, 1);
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

extern StorySound mstory5_VoiceStopPeachData1[];

// Stop a character voice.
void mstory5_VoiceStopPeach(s32 index) {
    if (mstory5_VoiceStopPeachData1[index].active == 1) {
        mstory5_VoiceStopPeachData1[index].active = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory5_VoiceStopPeachData1[index].seNo);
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
            if (mstory5_ActorsPeach[i].unk0C == 1 && HmfModelData[mstory5_ActorsPeach[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory5_ActorsPeach[i].unk10;
                switch (i) {
                    case 0:
                        mstory5_ActorsPeach[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (mstory5_IsPlayerChr(2) == 0) {
                            mstory5_ActorsPeach[i].unk14 = CharFXPlay(se, 2);
                        } else {
                            mstory5_ActorsPeach[i].unk14 = CharFXPlay(se, 1);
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
