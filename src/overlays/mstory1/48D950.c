#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);
extern s32 mstory1_PlayerOrder[];
extern s32 mstory1_SeenF;
extern s32 mstory1_PadNo;
void mstory1_CameraApply();
void mstory1_MainUpdate(omObjData *);
void mstory1_ExitWatch();
void mstory1_TransitionCreate();
void mstory1_SceneDk(void);
void mstory1_SceneWario(void);
void mstory1_SceneWaluigi(void);
void mstory1_OvlEntry(void);
extern s16 mstory1_StageModelDk;
void mstory1_PlayerProcDk(void);
void mstory1_TumbleProcDk(void);
void mstory1_RivalProcDk(void);
void mstory1_BowserProcDk(void);
void mstory1_BabyBowserProcDk(void);
void mstory1_BabyBowserCopyProcDk(void);
void mstory1_StarProcDk(void);
void mstory1_StarFloatDk(void);
void mstory1_StampProcDk(void);
void mstory1_VoiceProcDk(void);
void mstory1_MesWinCreate(void);
extern s16 mstory1_TumbleFaceAnimDk;
extern s16 D_80115A22_mstory1;
void mstory1_TumbleStep1Dk();
f32 HuCurveInterp(f32 *, f32 *, f32);
extern s32 mstory1_MapShowDoneF;
extern s32 mstory1_SceneState;
extern s16 mstory1_MesWin;
extern s16 mstory1_TransitionModel;
extern u16 mstory1_TransitionSpr;
void mstory1_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory1_ObjMoveToBEx(omObjData *, Vec *, s32, s32);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory1_MapShowPlace;
void mstory1_MapShowProc(void);
extern const Vec D_80114E40_mstory1;
extern void (*D_801158F4_mstory1)(void);
void func_801081D8_mstory1(void);
extern const Vec D_80114E4C_mstory1;
extern void (*D_801158F4_mstory1)(void);
extern const Vec D_80115050_mstory1;
extern void (*D_80115984_mstory1)(void);
extern const Vec D_80114F00_mstory1;
extern const Vec D_80114F0C_mstory1;
extern void (*D_8011590C_mstory1)(void);
extern MotionLinkWork *HmfAnimTbl;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
s32 mstory1_MotionEndCheck(s16 model);
extern s16 mstory1_TumbleFaceLinkDk;
extern s16 D_80115A26_mstory1;
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void espAttrSet(u16, u16);
extern s32 mstory1_StarFloatAngleDk;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_StarScriptDk;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory1_CameraCenter;
extern Vec mstory1_CameraRot;
extern Vec mstory1_CameraZoom;
extern s8 mstory1_ExitStartedF;
void SLSaveCommon(s32);
void mstory1_MainUpdate(omObjData *obj);
void mstory1_ExitWatch(omObjData *obj);
void mstory1_TransitionCreate(void);
void mstory1_TransitionHide(void);
void mstory1_TransitionShow(void);
void mstory1_CameraApply(void);
void mstory1_ExitSetA(void);
void mstory1_MapShowStart(s32 arg0);
extern s32 D_80114C6C_mstory1[];
extern s16 D_80114C88_mstory1[][2];
extern s16 mstory1_MapShowSpr[];
extern s16 mstory1_MapShowMarkSpr[];
extern s16 mstory1_MapShowFadeSpr;
void mstory1_EmptyProcA(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
s32 mstory1_MapShowDoneGet(void);
void mstory1_EmptyProcB(void);
void mstory1_ModelFaceSet(s16 model, s16 index, s16 motion);
void mstory1_MesWinShow(void);
void mstory1_MesWinHide(void);
void mstory1_MesSay(s32 mesNo);
void mstory1_MesStart(s32 arg0);
void mstory1_MesWait(void);
s32 mstory1_IsPlayerChr(s32 arg0);
void mstory1_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2);
void mstory1_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjMoveToB(omObjData *arg0, Vec *arg1, s32 arg2);
void mstory1_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjMoveToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory1_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5);
void mstory1_ObjMoveToBXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory1_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5);
void mstory1_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory1_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory1_MotionEndWait(s16 model);
// Build the spline path used by the Donkey Kong scene.
PathInfo *mstory1_PathCreateDk(Vec *pts, s16 flags) {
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
void mstory1_PathEvalDk(SplinePath *sp, f32 t, Vec *out) {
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
void mstory1_PathFreeDk(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the processes of the Donkey Kong scene.
void mstory1_SceneDk(void) {
    mstory1_MesWinCreate();
    mstory1_StageModelDk = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory1_PlayerProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_TumbleProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_RivalProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BowserProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserCopyProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarProcDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarFloatDk, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StampProcDk, 0x384, 0x800, 0);
    omAddPrcObj(mstory1_VoiceProcDk, 0x384, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory1_StageModelDk, 4, 4);
}

// Step that does nothing.
void func_801081D8_mstory1(void) {
}

typedef struct MStory1Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastDk[];
extern s32 D_800A178C_main[][6];
extern const s32 D_80114D10_mstory1[];
extern const s32 D_80114D30_mstory1[];
extern const s32 D_80114D50_mstory1[];
extern const s32 D_80114D70_mstory1[];
extern s16 D_80115A14_mstory1[4];
extern Vec mstory1_PlayerPosDk;
extern const Vec D_80114CB0_mstory1;
void mstory1_PlayerIdleDk(void);
// Process: create the player's character and run its steps.
void mstory1_PlayerProcDk(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastDk[0].obj = obj;
    mstory1_CastDk[0].flags = 0;
    mstory1_CastDk[0].unkC = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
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
    MotionRead(obj, 5, D_80114D10_mstory1[chr]);
    MotionRead(obj, 6, D_80114D30_mstory1[chr]);
    MotionRead(obj, 7, D_80114D50_mstory1[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, D_80114D70_mstory1[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    D_80115A14_mstory1[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    D_80115A14_mstory1[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    D_80115A14_mstory1[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    D_80115A14_mstory1[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115A14_mstory1[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosDk = D_80114CB0_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_PlayerPosDk.x, mstory1_PlayerPosDk.y, mstory1_PlayerPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_PlayerPosDk.x, -5.0f, mstory1_PlayerPosDk.z);
    Hu3DModelPosSet(obj->model[4], mstory1_PlayerPosDk.x, mstory1_PlayerPosDk.y, mstory1_PlayerPosDk.z);
    omPrcSetDestructor(0, mstory1_PlayerIdleDk);
    mstory1_CastDk[0].func = func_801081D8_mstory1;
    while (TRUE) {
        ((void (*)(omObjData *))mstory1_CastDk[0].func)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory1_PlayerIdleDk(void) {
}

const Vec D_80114CB0_mstory1 = { -120.0f, 0.0f, 480.0f };

const Vec D_80114CBC_mstory1 = { 38.0f, 100.0f, 214.0f };

const Vec D_80114CC8_mstory1 = { 150.0f, 0.0f, 384.0f };

const Vec D_80114CD4_mstory1 = { -800.0f, 0.0f, 480.0f };

const Vec D_80114CE0_mstory1 = { -700.0f, 0.0f, 300.0f };

const Vec D_80114CEC_mstory1 = { -800.0f, 0.0f, 300.0f };

const Vec D_80114CF8_mstory1 = { 0.0f, 200.0f, 150.0f };

const Vec D_80114D04_mstory1 = { 0.0f, 200.0f, 100.0f };

const s32 D_80114D10_mstory1[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 D_80114D30_mstory1[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 D_80114D50_mstory1[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 D_80114D70_mstory1[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

typedef struct MStory1Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory1Motion;

MStory1Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory1_TumbleStep3Dk(omObjData *obj);
void mstory1_TumbleStep2Dk(omObjData *arg0);
void mstory1_StarStep1Dk(omObjData *obj);
void mstory1_BowserStep1Dk(omObjData *obj);
void mstory1_VoiceStartDk(s32, s32);
void mstory1_VoiceStopDk(s32);
extern s16 mstory1_CameraModelDk;
extern s16 D_80115A18_mstory1[];

// A step of the player's character: its part of the conversation.
void mstory1_PlayerStep1Dk(omObjData *obj) {
    static const Vec D_80114D90_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80114D9C_mstory1 = { 0.0f, 180.0f, 0.0f };
    static const Vec D_80114DA8_mstory1 = { 0.0f, 90.0f, 0.0f };
    static const Vec D_80114DB4_mstory1 = { 0.0f, -90.0f, 0.0f };
    static const Vec D_80114DC0_mstory1 = { 146.66666f, 0.0f, 480.0f };
    static const Vec D_80114DCC_mstory1 = { 730.0f, 0.0f, 480.0f };
    static const Vec D_80114DD8_mstory1 = { 196.66666f, 0.0f, 480.0f };
    static const Vec D_80114DE4_mstory1 = { -100.0f, 0.0f, 350.0f };
    static const Vec D_80114DF0_mstory1 = { -100.0f, 0.0f, 150.0f };
    static const Vec D_80114DFC_mstory1 = { 0.0f, 20.0f, 0.0f };
    static const Vec D_80114E08_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80114E14_mstory1 = { 0.0f, -26.565f, 0.0f };
    omObjData *obj1;
    s16 model;
    s32 se;
    MStory1Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;

    model = obj->model[1];
    HuPrcSleep(70);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    while (!(mstory1_CastDk[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastDk[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelDk, 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x47);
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
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x45);
    mstory1_MapShowStart(0);
    while (mstory1_MapShowDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A16 : 0x5B06);
    mstory1_MesWinHide();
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
    mstory1_ObjRotTo(obj, (Vec *)&D_80114D90_mstory1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115A18_mstory1[0]);
    mstory1_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    obj1 = mstory1_CastDk[6].obj;
    mstory1_ObjRotTo(obj1, (Vec *)&D_80114E14_mstory1, 3);
    mstory1_ObjMoveTo(obj1, (Vec *)&D_80114DE4_mstory1, 5);
    mstory1_ObjRotTo(obj1, (Vec *)&D_80114DFC_mstory1, 3);
    mstory1_CastDk[1].func = (void (*)(void))mstory1_TumbleStep3Dk;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115A18_mstory1[1]);
    mstory1_ObjRotTo(obj1, (Vec *)&D_80114E08_mstory1, 3);
    mstory1_ObjMoveToEx(obj1, (Vec *)&D_80114DF0_mstory1, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&D_80114D9C_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115A18_mstory1[-2]);
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_MesSay(0x5A17);
        mstory1_MesSay(0x5A18);
    } else {
        mstory1_MesSay(0x5B07);
        mstory1_MesSay(0x5B08);
    }
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastDk[6].func = (void (*)(void))mstory1_StarStep1Dk;
    mstory1_CastDk[1].func = (void (*)(void))mstory1_TumbleStep2Dk;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_CastDk[3].func = (void (*)(void))mstory1_BowserStep1Dk;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_VoiceStartDk(0, 0x1F);
    mstory1_ObjRotTo(obj, (Vec *)&D_80114DA8_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80114DCC_mstory1, 50);
    mstory1_VoiceStopDk(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastDk[0].func = func_801081D8_mstory1;
}

// A step of the player's character: changes motion.
void mstory1_PlayerStep2Dk(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    D_801158F4_mstory1 = func_801081D8_mstory1;
}

// A step of the player's character: turns.
void mstory1_PlayerStep3Dk(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80114E40_mstory1, 10);
    D_801158F4_mstory1 = func_801081D8_mstory1;
}

// A step of the player's character: turns.
void mstory1_PlayerStep4Dk(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80114E4C_mstory1, 10);
    D_801158F4_mstory1 = func_801081D8_mstory1;
}

const Vec D_80114E40_mstory1 = { 0.0f, 150.0f, 0.0f };

const Vec D_80114E4C_mstory1 = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_TumbleScriptDk;
extern Vec mstory1_TumblePosDk;
extern const Vec D_80114CBC_mstory1;
extern s32 mstory1_TumbleMotionDk[3];
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleDk(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcDk(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptDk.obj = obj;
    mstory1_TumbleScriptDk.unk8 = 0;
    mstory1_TumbleScriptDk.unkC = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory1_TumblePosDk = D_80114CBC_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_TumblePosDk.x, mstory1_TumblePosDk.y, mstory1_TumblePosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_TumblePosDk.x, -5.0f, mstory1_TumblePosDk.z);
    data = DataRead(0xA007E);
    mstory1_TumbleMotionDk[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory1_TumbleFaceAnimDk, 1, 0);
    HmfAnimBankSet(mstory1_TumbleFaceAnimDk, 0);
    mstory1_TumbleFaceLinkDk = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory1_TumbleFaceAnimDk, 0, "c204n_0_DEF");
    mstory1_TumbleMotionDk[0] = HmfAnimTbl[mstory1_TumbleMotionDk[0]].unk_00;
    data = DataRead(0xA0080);
    mstory1_TumbleMotionDk[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory1_TumbleMotionDk[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnimDk);
    omPrcSetDestructor(0, mstory1_TumbleIdleDk);
    mstory1_TumbleScriptDk.func = func_801081D8_mstory1;
    while (TRUE) {
        mstory1_TumbleScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory1_TumbleIdleDk(void) {
}

const Vec D_80114E64_mstory1 = { -5.0f, 300.0f, 0.0f };

extern const Vec D_80114E64_mstory1;
extern const Vec D_80114E7C_mstory1;
extern const Vec D_80114E94_mstory1;
extern const Vec D_80114EA0_mstory1;
extern const Vec D_80114EAC_mstory1;
extern const Vec D_80114EB8_mstory1;
extern const Vec D_80114EC4_mstory1;
extern const Vec D_80114ED0_mstory1;
extern const Vec D_80114EDC_mstory1;
extern const Vec D_80114EE8_mstory1;
void mstory1_StarStep2Dk();
void mstory1_StampStep1Dk();

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep1Dk(omObjData *obj) {
    static const Vec D_80114E70_mstory1 = { 10.0f, 378.9f, 0.0f };

    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep2Dk;
    mstory1_CastDk[6].func = (void (*)(void))mstory1_StarStep2Dk;
    mstory1_ObjRotTo(obj, (Vec *)&D_80114E70_mstory1, 30);
    mstory1_ObjMoveTo(obj, &D_80114ED0_mstory1, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &D_80114EA0_mstory1, 10);
    mstory1_ObjMoveTo(obj, &D_80114EC4_mstory1, 15);
    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep3Dk;
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_ObjRotToXYZ(mstory1_CastDk[0].obj, 0.0f, 162.4744f, 0.0f, 10);
        mstory1_ObjRotTo(obj, &D_80114E7C_mstory1, 15);
        HuPrcSleep(20);
        mstory1_ObjRotTo(obj, &D_80114E94_mstory1, 10);
        mstory1_ObjRotTo(mstory1_CastDk[6].obj, &D_80114EDC_mstory1, 10);
    } else {
        mstory1_ObjRotTo(obj, &D_80114E7C_mstory1, 10);
        mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, D_80115A22_mstory1);
        mstory1_MesWinShow();
        mstory1_MesSay(0x5B04);
        mstory1_MesWinHide();
        mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnimDk);
        mstory1_ObjRotToXYZ(mstory1_CastDk[0].obj, 0.0f, 162.4744f, 0.0f, 10);
        mstory1_ObjRotTo(mstory1_CastDk[6].obj, &D_80114EDC_mstory1, 10);
        mstory1_ObjRotTo(obj, &D_80114E94_mstory1, 20);
    }
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A15 : 0x5B05);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastDk[6].obj, &D_80114EE8_mstory1, 10);
    mstory1_CastDk[7].func = (void (*)(void))mstory1_StampStep1Dk;
    mstory1_ObjRotTo(obj, &D_80114E64_mstory1, 20);
    Hu3DMotionShiftSet(mstory1_CastDk[0].obj->model[1], HmfModelData[mstory1_CastDk[0].obj->motion[10]].unk02, 0, 10, 2);
    while (!(mstory1_CastDk[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep1Dk;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &D_80114EB8_mstory1, 50);
    mstory1_ObjRotTo(obj, &D_80114EAC_mstory1, 40);
    mstory1_CastDk[1].func = func_801081D8_mstory1;
}

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep2Dk(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80114F0C_mstory1, 10);
    mstory1_ObjMoveTo(arg0, &D_80114F00_mstory1, 50);
    Hu3DModelAttrChange(arg0->model[1], 4, 4);
    Hu3DModelAttrChange(arg0->model[2], 4, 4);
    D_8011590C_mstory1 = func_801081D8_mstory1;
}

// A step of Tumble: places models.
void mstory1_TumbleStep3Dk(omObjData *obj) {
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, D_80115A26_mstory1);
    D_8011590C_mstory1 = func_801081D8_mstory1;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_RivalScriptDk;
extern Vec mstory1_RivalPosDk;
extern const Vec D_80114CC8_mstory1;
void mstory1_RivalIdleDk();
void mstory1_RivalStep1Dk();

// Process: create the rival and run its steps.
void mstory1_RivalProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptDk.obj = obj;
    mstory1_RivalScriptDk.unk8 = 0;
    mstory1_RivalScriptDk.unkC = 0;
    if (mstory1_IsPlayerChr(4) == 0) {
        obj->model[1] = ModelRead3(0x500A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
        MotionRead(obj, 0, 0x50000);
        MotionRead(obj, 1, 0x1D0063);
        MotionRead(obj, 2, 0x1D0064);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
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
    mstory1_RivalPosDk = D_80114CC8_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_RivalPosDk.x, mstory1_RivalPosDk.y, mstory1_RivalPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_RivalPosDk.x, -5.0f, mstory1_RivalPosDk.z);
    omPrcSetDestructor(0, mstory1_RivalIdleDk);
    mstory1_RivalScriptDk.func = mstory1_RivalStep1Dk;
    while (1) {
        mstory1_RivalScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the rival.
void mstory1_RivalIdleDk(void) {
}

const Vec D_80114E7C_mstory1 = { 20.0f, 320.0f, 0.0f };
const Vec D_80114E88_mstory1 = { 0.0f, 450.0f, 0.0f };

const Vec D_80114E94_mstory1 = { 0.0f, 225.0f, 0.0f };

const Vec D_80114EA0_mstory1 = { 0.0f, 134.2f, 0.0f };

const Vec D_80114EAC_mstory1 = { 0.0f, 320.0f, 0.0f };

const Vec D_80114EB8_mstory1 = { -30.0f, 260.0f, 0.0f };

const Vec D_80114EC4_mstory1 = { 238.0f, 100.0f, 214.0f };

const Vec D_80114ED0_mstory1 = { 88.0f, 100.0f, 360.0f };

const Vec D_80114EDC_mstory1 = { 30.0f, -20.0f, 0.0f };

const Vec D_80114EE8_mstory1 = { 0.0f, 0.0f, 0.0f };
const Vec D_80114EF4_mstory1 = { 384.66666f, 100.0f, 214.0f };

const Vec D_80114F00_mstory1 = { 918.0f, 100.0f, 214.0f };

const Vec D_80114F0C_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80114F18_mstory1 = { 0.0f, 270.0f, 0.0f };

// A step of the rival: its part of the conversation.
void mstory1_RivalStep1Dk(omObjData *obj) {
    static const Vec D_80114F24_mstory1 = { 200.0f, 0.0f, 1200.0f };

    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(4) == 0) {
        CharFXPlay(0x26B, 4);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_ModelFaceSet(mstory1_CastDk[1].obj->model[1], mstory1_TumbleFaceLinkDk, D_80115A22_mstory1);
        mstory1_MesWinShow();
        mstory1_MesSay(0x5A14);
        mstory1_MesWinHide();
        mstory1_ModelFaceSet(mstory1_CastDk[1].obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnimDk);
    }
    mstory1_CastDk[1].func = mstory1_TumbleStep1Dk;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    if (mstory1_IsPlayerChr(4) == 0) {
        CharFXPlay(0x286, 4);
    } else {
        CharFXPlay(0x286, 1);
    }
    mstory1_VoiceStartDk(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80114F24_mstory1, 40);
    mstory1_VoiceStopDk(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastDk[2].func = func_801081D8_mstory1;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BowserScriptDk;
extern Vec mstory1_BowserPosDk;
extern const Vec D_80114CD4_mstory1;
void mstory1_BowserIdleDk();

// Process: create Bowser and run its steps.
void mstory1_BowserProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptDk.obj = obj;
    mstory1_BowserScriptDk.unk8 = 0;
    mstory1_BowserScriptDk.unkC = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    MotionRead(obj, 3, 0x1D0035);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BowserPosDk = D_80114CD4_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BowserPosDk.x, mstory1_BowserPosDk.y, mstory1_BowserPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BowserPosDk.x, -5.0f, mstory1_BowserPosDk.z);
    omPrcSetDestructor(0, mstory1_BowserIdleDk);
    mstory1_BowserScriptDk.func = func_801081D8_mstory1;
    while (1) {
        mstory1_BowserScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Bowser.
void mstory1_BowserIdleDk(void) {
}

const Vec D_80114F30_mstory1 = { 0.0f, 0.0f, 480.0f };

extern const Vec D_80114F30_mstory1;
extern const Vec D_80114F48_mstory1;
extern const Vec D_80114F54_mstory1;
extern const Vec D_80114F6C_mstory1;
extern const Vec D_80114F78_mstory1;
void mstory1_BabyBowserStep1Dk(omObjData *obj);
void mstory1_BabyBowserCopyStep1Dk(omObjData *obj);

// A step of Bowser: its part of the conversation.
void mstory1_BowserStep1Dk(omObjData *obj) {
    static const Vec D_80114F3C_mstory1 = { 800.0f, 0.0f, 480.0f };
    u16 model;

    HuPrcSleep(80);
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A19 : 0x5B09);
    mstory1_MesWinHide();
    mstory1_CastDk[4].func = (void (*)(void))mstory1_BabyBowserStep1Dk;
    mstory1_CastDk[5].func = (void (*)(void))mstory1_BabyBowserCopyStep1Dk;
    mstory1_ObjMoveTo(obj, &D_80114F30_mstory1, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114F48_mstory1, 20);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1A : 0x5B0A);
    mstory1_MesWinHide();
    mstory1_CastDk[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    while (!(mstory1_CastDk[4].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &D_80114F6C_mstory1, 10);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1C : 0x5B0C);
    mstory1_MesWinHide();
    mstory1_CastDk[3].flags |= 2;
    while (!(mstory1_CastDk[5].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &D_80114F78_mstory1, 10);
    HuPrcSleep(50);
    mstory1_ObjRotTo(obj, &D_80114F48_mstory1, 15);
    HuPrcSleep(30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    HuAudFXPlay(0x29E);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1E : 0x5B0E);
    mstory1_MesWinHide();
    mstory1_CastDk[3].flags |= 4;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114F54_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80114F3C_mstory1, 50);
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ExitSetA();
    mstory1_CastDk[3].func = func_801081D8_mstory1;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BabyBowserScriptDk;
extern Vec mstory1_BabyBowserPosDk;
extern const Vec D_80114CE0_mstory1;
void mstory1_BabyBowserIdleDk();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptDk.obj = obj;
    mstory1_BabyBowserScriptDk.unk8 = 0;
    mstory1_BabyBowserScriptDk.unkC = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F1);
    MotionRead(obj, 2, 0xA00F0);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BabyBowserPosDk = D_80114CE0_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserPosDk.x, mstory1_BabyBowserPosDk.y, mstory1_BabyBowserPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserPosDk.x, -5.0f, mstory1_BabyBowserPosDk.z);
    omPrcSetDestructor(0, mstory1_BabyBowserIdleDk);
    mstory1_BabyBowserScriptDk.func = func_801081D8_mstory1;
    while (1) {
        mstory1_BabyBowserScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Baby Bowser.
void mstory1_BabyBowserIdleDk(void) {
}

extern const Vec D_80114F84_mstory1;
extern const Vec D_80114F90_mstory1;
extern const Vec D_80114F9C_mstory1;
extern const Vec D_80114FA8_mstory1;
extern const Vec D_80114FB4_mstory1;
extern const Vec D_80114FC0_mstory1;

// A step of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserStep1Dk(omObjData *obj) {
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &D_80114F84_mstory1, 30);
    mstory1_ObjRotTo(obj, &D_80114F9C_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FB4_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FA8_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114F9C_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FC0_mstory1, 10);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1B : 0x5B0B);
    mstory1_MesWinHide();
    mstory1_CastDk[4].flags |= 1;
    while (!(mstory1_CastDk[3].flags & 4)) {
        HuPrcVSleep();
    }
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FA8_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &D_80114F90_mstory1, 20);
    mstory1_CastDk[4].func = func_801081D8_mstory1;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory1_BabyBowserCopyScriptDk;
extern Vec mstory1_BabyBowserCopyPosDk;
extern const Vec D_80114CEC_mstory1;
void mstory1_BabyBowserCopyIdleDk();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcDk(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptDk.obj = obj;
    mstory1_BabyBowserCopyScriptDk.unk8 = 0;
    mstory1_BabyBowserCopyScriptDk.unkC = 0;
    original = (&mstory1_BabyBowserCopyScriptDk)[-1].obj;
    obj->model[1] = Hu3DModelLink(original->model[1]);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
    Hu3DMotionCopy(obj->model[1], original->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BabyBowserCopyPosDk = D_80114CEC_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosDk.x, mstory1_BabyBowserCopyPosDk.y, mstory1_BabyBowserCopyPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosDk.x, -5.0f, mstory1_BabyBowserCopyPosDk.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleDk);
    mstory1_BabyBowserCopyScriptDk.func = func_801081D8_mstory1;
    while (1) {
        mstory1_BabyBowserCopyScriptDk.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec D_80114FCC_mstory1;
extern const Vec D_80114FD8_mstory1;
extern const Vec D_80114FE4_mstory1;
extern const Vec D_80114FF0_mstory1;
extern const Vec D_80114FFC_mstory1;
extern const Vec D_80115008_mstory1;

// A step of the copy of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserCopyStep1Dk(omObjData *obj) {
    omObjData *other;
    s16 model;

    other = mstory1_CastDk[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &D_80114FCC_mstory1, 30);
    mstory1_ObjRotTo(obj, &D_80114FE4_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FF0_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FFC_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FE4_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80115008_mstory1, 5);
    while (!(mstory1_CastDk[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1D : 0x5B0D);
    mstory1_MesWinHide();
    mstory1_CastDk[5].flags |= 1;
    while (!(mstory1_CastDk[3].flags & 4)) {
        HuPrcVSleep();
    }
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80114FF0_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &D_80114FD8_mstory1, 20);
    mstory1_CastDk[5].func = func_801081D8_mstory1;
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleDk(void) {
}

extern Vec mstory1_StarPosDk;
extern const Vec D_80114CF8_mstory1;
void mstory1_StarIdleDk();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptDk.obj = obj;
    mstory1_StarScriptDk.unk8 = 0;
    mstory1_StarScriptDk.unkC = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory1_StarPosDk = D_80114CF8_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosDk.x, mstory1_StarPosDk.y, mstory1_StarPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosDk.x, -5.0f, mstory1_StarPosDk.z);
    omPrcSetDestructor(0, mstory1_StarIdleDk);
    mstory1_StarScriptDk.func = func_801081D8_mstory1;
    mstory1_StarFloatAngleDk = 1;
    while (1) {
        mstory1_StarScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleDk(void) {
}

const Vec D_80114F48_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80114F54_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80114F60_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80114F6C_mstory1 = { 0.0f, -40.0f, 0.0f };

const Vec D_80114F78_mstory1 = { 0.0f, 40.0f, 0.0f };

const Vec D_80114F84_mstory1 = { -300.0f, 0.0f, 350.0f };

const Vec D_80114F90_mstory1 = { 500.0f, 0.0f, 350.0f };

const Vec D_80114F9C_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80114FA8_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_80114FB4_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80114FC0_mstory1 = { 0.0f, 30.0f, 0.0f };

const Vec D_80114FCC_mstory1 = { 300.0f, 0.0f, 350.0f };

const Vec D_80114FD8_mstory1 = { 1100.0f, 0.0f, 350.0f };

const Vec D_80114FE4_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80114FF0_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_80114FFC_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115008_mstory1 = { 0.0f, -30.0f, 0.0f };
const Vec D_80115014_mstory1 = { 166.66666f, 0.0f, 150.0f };

extern const Vec D_80115038_mstory1;
const Vec D_80115020_mstory1 = { 700.0f, 0.0f, 150.0f };
const Vec D_8011502C_mstory1 = { 216.66665649414062f, 0.0f, 150.0f };

// A step of the Millennium Star: its part of the conversation.
void mstory1_StarStep1Dk(omObjData *obj) {
    mstory1_ObjRotTo(obj, &D_80115038_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115020_mstory1, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    D_80115984_mstory1 = func_801081D8_mstory1;
}

// A step of the Millennium Star: turns.
void mstory1_StarStep2Dk(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80115050_mstory1, 20);
    D_80115984_mstory1 = func_801081D8_mstory1;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatDk(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatAngleDk != 0) {
        model = mstory1_StarScriptDk.obj->model[1];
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
} mstory1_StampScriptDk;
extern Vec mstory1_StampPosDk;
extern const Vec D_80114D04_mstory1;
extern const s32 D_8011505C_mstory1[];
void mstory1_StampIdleDk();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcDk(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptDk.obj = obj;
    mstory1_StampScriptDk.unk8 = 0;
    mstory1_StampScriptDk.unkC = 0;
    obj->model[1] = ModelRead3(D_8011505C_mstory1[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosDk = D_80114D04_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosDk.x, mstory1_StampPosDk.y, mstory1_StampPosDk.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_CameraModelDk = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_CameraModelDk, 60.0f);
    HuParticleFlagSet(mstory1_CameraModelDk, 1, 0);
    Hu3DModelAttrChange(mstory1_CameraModelDk, 4, 4);
    omPrcSetDestructor(0, mstory1_StampIdleDk);
    mstory1_StampScriptDk.func = func_801081D8_mstory1;
    while (1) {
        mstory1_StampScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Star Stamp.
void mstory1_StampIdleDk(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot;
extern Vec mstory1_StampPathPosDk[];
extern Vec mstory1_StampPathTimeDk[];
// A step of the Star Stamp: flies along a path with sound, then shows or hides models.
void mstory1_StampStep1Dk(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateDk(mstory1_StampPathPosDk, 0);
    path[1] = (SplinePath *)mstory1_PathCreateDk(mstory1_StampPathTimeDk, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_CameraModelDk, 4, 0);
    HuParticleFlagSet(mstory1_CameraModelDk, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalDk(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_CameraModelDk, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = mstory1_StarScriptDk.obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[2]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptDk)[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalDk(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_CameraModelDk, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelDk, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeDk((UnkBufferHeader *)path[0]);
    mstory1_PathFreeDk((UnkBufferHeader *)path[1]);
    mstory1_StampScriptDk.unk8 = 1;
    mstory1_StampScriptDk.func = func_801081D8_mstory1;
}

// Turn one character toward another.
void mstory1_ObjFaceDk(omObjData *arg0, omObjData *arg1) {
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

const Vec D_80115038_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80115044_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115050_mstory1 = { 0.0f, 10.0f, 0.0f };

const s32 D_8011505C_mstory1[] = { 0x1D0003, 0x1D0004, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start a character voice.
void mstory1_VoiceStartDk(s32 idx, s32 se) {
    if (mstory1_CastDk[idx].unkC == 0) {
        mstory1_CastDk[idx].unkC = 1;
        mstory1_CastDk[idx].unk10 = se;
        switch (idx) {
            case 0:
                mstory1_CastDk[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (mstory1_IsPlayerChr(4) == 0) {
                    mstory1_CastDk[idx].unk14 = CharFXPlay(se, 4);
                } else {
                    mstory1_CastDk[idx].unk14 = CharFXPlay(se, 1);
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

typedef struct StorySound {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} StorySound; // sizeof 0x18
extern StorySound mstory1_VoiceDk[];

// Stop a character voice.
void mstory1_VoiceStopDk(s32 index) {
    if (mstory1_VoiceDk[index].active == 1) {
        mstory1_VoiceDk[index].active = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceDk[index].seNo);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
                break;
        }
    }
}

// Process: play a character voice.
void mstory1_VoiceProcDk(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastDk[i].unkC == 1 && HmfModelData[mstory1_CastDk[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory1_CastDk[i].unk10;
                switch (i) {
                    case 0:
                        mstory1_CastDk[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(4) == 0) {
                            mstory1_CastDk[i].unk14 = CharFXPlay(se, 4);
                        } else {
                            mstory1_CastDk[i].unk14 = CharFXPlay(se, 1);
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
