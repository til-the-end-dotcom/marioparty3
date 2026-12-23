#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);

extern s16 mstory1_StageModelWaluigi;
void mstory1_PlayerProcWaluigi(void);
void mstory1_TumbleProcWaluigi(void);
void mstory1_RivalProcWaluigi(void);
void mstory1_BowserProcWaluigi(void);
void mstory1_BabyBowserProcWaluigi(void);
void mstory1_BabyBowserCopyProcWaluigi(void);
void mstory1_StarProcWaluigi(void);
void mstory1_StarFloatWaluigi(void);
void mstory1_StampProcWaluigi(void);
void mstory1_VoiceProcWaluigi(void);
void mstory1_MesWinCreate(void);

f32 HuCurveInterp(f32 *, f32 *, f32);

extern const Vec D_80115660_mstory1;
extern void (*mstory1_PlayerStepFuncWaluigi)(void);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
void mstory1_IdleStepWaluigi(void);

extern const Vec D_8011566C_mstory1;
extern void (*mstory1_PlayerStepFuncWaluigi)(void);

extern const Vec D_80115840_mstory1;
extern void (*mstory1_StarStepFuncWaluigi)(void);

extern s16 mstory1_TumbleFaceLinkWaluigi;
extern s16 D_80115CA6_mstory1;
extern void (*mstory1_TumbleStepFuncWaluigi)(void);

extern s32 mstory1_StarFloatAngleWaluigi;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_StarScriptWaluigi;

// Build the spline path used by the Waluigi scene.
PathInfo *mstory1_PathCreateWaluigi(Vec *pts, s16 flags) {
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
void mstory1_PathEvalWaluigi(SplinePath *sp, f32 t, Vec *out) {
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
void mstory1_PathFreeWaluigi(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the processes of the Waluigi scene.
void mstory1_SceneWaluigi(void) {
    mstory1_MesWinCreate();
    mstory1_StageModelWaluigi = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory1_PlayerProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_TumbleProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_RivalProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BowserProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserCopyProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarProcWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarFloatWaluigi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StampProcWaluigi, 0x384, 0x800, 0);
    omAddPrcObj(mstory1_VoiceProcWaluigi, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory1_StageModelWaluigi, 4, 4);
}

// Step that does nothing.
void mstory1_IdleStepWaluigi(void) {
}

typedef struct MStory1Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastWaluigi[];

extern s32 D_800A178C_main[][6];
extern const s32 D_80115530_mstory1[];
extern const s32 D_80115550_mstory1[];
extern const s32 D_80115570_mstory1[];
extern const s32 D_80115590_mstory1[];
extern s16 D_80115C94_mstory1[4];
extern Vec mstory1_PlayerPosWaluigi;
extern const Vec D_801154D0_mstory1;
void mstory1_PlayerIdleWaluigi(void);

// Process: create the player's character and run its steps.
void mstory1_PlayerProcWaluigi(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastWaluigi[0].obj = obj;
    mstory1_CastWaluigi[0].flags = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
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
    MotionRead(obj, 5, D_80115530_mstory1[chr]);
    MotionRead(obj, 6, D_80115550_mstory1[chr]);
    MotionRead(obj, 7, D_80115570_mstory1[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, D_80115590_mstory1[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    D_80115C94_mstory1[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    D_80115C94_mstory1[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    D_80115C94_mstory1[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    D_80115C94_mstory1[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115C94_mstory1[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosWaluigi = D_801154D0_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_PlayerPosWaluigi.x, mstory1_PlayerPosWaluigi.y, mstory1_PlayerPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_PlayerPosWaluigi.x, -5.0f, mstory1_PlayerPosWaluigi.z);
    Hu3DModelPosSet(obj->model[4], mstory1_PlayerPosWaluigi.x, mstory1_PlayerPosWaluigi.y, mstory1_PlayerPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_PlayerIdleWaluigi);
    mstory1_CastWaluigi[0].func = mstory1_IdleStepWaluigi;
    while (TRUE) {
        ((void (*)(omObjData *))mstory1_CastWaluigi[0].func)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory1_PlayerIdleWaluigi(void) {
}

const Vec D_801154D0_mstory1 = { -120.0f, 0.0f, 480.0f };

const Vec D_801154DC_mstory1 = { 38.0f, 100.0f, 214.0f };

const Vec D_801154E8_mstory1 = { 150.0f, 0.0f, 384.0f };

const Vec D_801154F4_mstory1 = { -800.0f, 0.0f, 480.0f };

const Vec D_80115500_mstory1 = { -700.0f, 0.0f, 300.0f };

const Vec D_8011550C_mstory1 = { -800.0f, 0.0f, 300.0f };

const Vec D_80115518_mstory1 = { 0.0f, 200.0f, 150.0f };

const Vec D_80115524_mstory1 = { 0.0f, 200.0f, 100.0f };

const s32 D_80115530_mstory1[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 D_80115550_mstory1[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 D_80115570_mstory1[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 D_80115590_mstory1[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

typedef struct MStory1Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory1Motion;

/* MStory1Cast moved above mstory1_PlayerProcWaluigi */

MStory1Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory1_MapShowStart(s32 arg0);
s32 mstory1_MapShowDoneGet(void);
void mstory1_MesWinShow(void);
void mstory1_MesWinHide(void);
void mstory1_MesSay(s32 mesNo);
s32 mstory1_IsPlayerChr(s32 arg0);
void mstory1_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2);
void mstory1_ObjMoveToEx(omObjData *arg0, Vec *arg1, s32 arg2, s32 arg3);
void mstory1_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory1_MotionEndWait(s16 model);
void mstory1_TumbleStep2Waluigi(omObjData *obj);
void mstory1_TumbleStep3Waluigi(omObjData *obj);
void mstory1_BowserStep1Waluigi(omObjData *obj);
void mstory1_StarStep1Waluigi(omObjData *obj);
void mstory1_VoiceStartWaluigi(s32, s32);
void mstory1_VoiceStopWaluigi(s32);
extern s16 mstory1_CameraModelWaluigi;
extern s16 D_80115C98_mstory1[];

// A step of the player's character: its part of the conversation.
void mstory1_PlayerStep1Waluigi(omObjData *obj) {
    static const Vec D_801155B0_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_801155BC_mstory1 = { 0.0f, 180.0f, 0.0f };
    static const Vec D_801155C8_mstory1 = { 0.0f, 90.0f, 0.0f };
    static const Vec D_801155D4_mstory1 = { 0.0f, -90.0f, 0.0f };
    static const Vec D_801155E0_mstory1 = { 146.66666f, 0.0f, 480.0f };
    static const Vec D_801155EC_mstory1 = { 730.0f, 0.0f, 480.0f };
    static const Vec D_801155F8_mstory1 = { 196.66666f, 0.0f, 480.0f };
    static const Vec D_80115604_mstory1 = { -100.0f, 0.0f, 350.0f };
    static const Vec D_80115610_mstory1 = { -100.0f, 0.0f, 150.0f };
    static const Vec D_8011561C_mstory1 = { 0.0f, 20.0f, 0.0f };
    static const Vec D_80115628_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80115634_mstory1 = { 0.0f, -26.565f, 0.0f };
    omObjData *obj1;
    s16 model;
    s32 se;
    MStory1Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;

    HuPrcSleep(20);
    model = obj->model[1];
    HuPrcSleep(50);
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
    while (!(mstory1_CastWaluigi[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastWaluigi[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelWaluigi, 4, 4);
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
    mstory1_MapShowStart(2);
    while (mstory1_MapShowDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A33 : 0x5B25);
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
    mstory1_ObjRotTo(obj, (Vec *)&D_801155B0_mstory1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115C98_mstory1[0]);
    mstory1_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    obj1 = mstory1_CastWaluigi[6].obj;
    mstory1_ObjRotTo(obj1, (Vec *)&D_80115634_mstory1, 3);
    mstory1_ObjMoveTo(obj1, (Vec *)&D_80115604_mstory1, 5);
    mstory1_ObjRotTo(obj1, (Vec *)&D_8011561C_mstory1, 3);
    mstory1_CastWaluigi[1].func = (void (*)(void))mstory1_TumbleStep3Waluigi;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115C98_mstory1[1]);
    mstory1_ObjRotTo(obj1, (Vec *)&D_80115628_mstory1, 3);
    mstory1_ObjMoveToEx(obj1, (Vec *)&D_80115610_mstory1, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&D_801155BC_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115C98_mstory1[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastWaluigi[6].obj->model[1], HmfModelData[mstory1_CastWaluigi[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A34 : 0x5B26);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWaluigi[6].obj->model[1], HmfModelData[mstory1_CastWaluigi[6].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastWaluigi[6].func = (void (*)(void))mstory1_StarStep1Waluigi;
    mstory1_CastWaluigi[1].func = (void (*)(void))mstory1_TumbleStep2Waluigi;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_CastWaluigi[3].func = (void (*)(void))mstory1_BowserStep1Waluigi;
    mstory1_ObjRotTo(obj, (Vec *)&D_801155C8_mstory1, 20);
    mstory1_VoiceStartWaluigi(0, 0x1F);
    mstory1_ObjMoveTo(obj, (Vec *)&D_801155E0_mstory1, 20);
    mstory1_VoiceStopWaluigi(0);
    mstory1_ObjRotTo(obj, (Vec *)&D_801155D4_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastWaluigi[3].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_VoiceStartWaluigi(0, 0x1F);
    mstory1_ObjMoveToEx(obj, (Vec *)&D_801155F8_mstory1, 10, 0);
    mstory1_VoiceStopWaluigi(0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, (Vec *)&D_801155C8_mstory1, 10);
    mstory1_VoiceStartWaluigi(0, 0x1F);
    mstory1_ObjMoveTo(obj, (Vec *)&D_801155EC_mstory1, 30);
    mstory1_VoiceStopWaluigi(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWaluigi[0].func = mstory1_IdleStepWaluigi;
}

// A step of the player's character: changes motion.
void mstory1_PlayerStep2Waluigi(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_PlayerStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

// A step of the player's character: turns.
void mstory1_PlayerStep3Waluigi(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80115660_mstory1, 10);
    mstory1_PlayerStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

// A step of the player's character: turns.
void mstory1_PlayerStep4Waluigi(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_8011566C_mstory1, 10);
    mstory1_PlayerStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

const Vec D_80115660_mstory1 = { 0.0f, 150.0f, 0.0f };

const Vec D_8011566C_mstory1 = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_TumbleScriptWaluigi;
extern Vec mstory1_TumblePosWaluigi;
extern const Vec D_801154DC_mstory1;
extern s32 mstory1_TumbleMotionWaluigi[3];
extern s16 mstory1_TumbleFaceAnimWaluigi;
extern MotionLinkWork *HmfAnimTbl;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleWaluigi(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcWaluigi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptWaluigi.obj = obj;
    mstory1_TumbleScriptWaluigi.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory1_TumblePosWaluigi = D_801154DC_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_TumblePosWaluigi.x, mstory1_TumblePosWaluigi.y, mstory1_TumblePosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_TumblePosWaluigi.x, -5.0f, mstory1_TumblePosWaluigi.z);
    data = DataRead(0xA007E);
    mstory1_TumbleMotionWaluigi[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory1_TumbleFaceAnimWaluigi, 1, 0);
    HmfAnimBankSet(mstory1_TumbleFaceAnimWaluigi, 0);
    mstory1_TumbleFaceLinkWaluigi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory1_TumbleFaceAnimWaluigi, 0, "c204n_0_DEF");
    mstory1_TumbleMotionWaluigi[0] = HmfAnimTbl[mstory1_TumbleMotionWaluigi[0]].unk_00;
    data = DataRead(0xA0080);
    mstory1_TumbleMotionWaluigi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory1_TumbleMotionWaluigi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWaluigi, mstory1_TumbleFaceAnimWaluigi);
    omPrcSetDestructor(0, mstory1_TumbleIdleWaluigi);
    mstory1_TumbleScriptWaluigi.func = mstory1_IdleStepWaluigi;
    while (TRUE) {
        mstory1_TumbleScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory1_TumbleIdleWaluigi(void) {
}

const Vec D_80115684_mstory1 = { -5.0f, 300.0f, 0.0f };

extern const Vec D_80115684_mstory1;
extern const Vec D_8011569C_mstory1;
extern const Vec D_801156B4_mstory1;
extern const Vec D_801156C0_mstory1;
extern const Vec D_801156CC_mstory1;
extern const Vec D_801156D8_mstory1;
extern const Vec D_801156E4_mstory1;
extern const Vec D_801156F0_mstory1;
extern const Vec D_801156FC_mstory1;
extern const Vec D_80115708_mstory1;
extern s16 D_80115CA2_mstory1;
void mstory1_ModelFaceSet(s16 model, s16 index, s16 motion);
void mstory1_PlayerStep2Waluigi();
void mstory1_PlayerStep3Waluigi();
void mstory1_PlayerStep1Waluigi();
void mstory1_StarStep2Waluigi();
void mstory1_StampStep1Waluigi();
const Vec D_80115690_mstory1 = { 10.0f, 378.9f, 0.0f };

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep1Waluigi(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory1_CastWaluigi[0].func = (void (*)(void))mstory1_PlayerStep2Waluigi;
    mstory1_CastWaluigi[6].func = (void (*)(void))mstory1_StarStep2Waluigi;
    mstory1_ObjRotTo(obj, (Vec *)&D_80115690_mstory1, 30);
    mstory1_ObjMoveTo(obj, &D_801156F0_mstory1, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &D_801156C0_mstory1, 10);
    mstory1_ObjMoveTo(obj, &D_801156E4_mstory1, 15);
    mstory1_CastWaluigi[0].func = (void (*)(void))mstory1_PlayerStep3Waluigi;
    mstory1_ObjRotTo(obj, &D_8011569C_mstory1, 10);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWaluigi, D_80115CA2_mstory1);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A31 : 0x5B23);
    mstory1_MesWinHide();
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWaluigi, mstory1_TumbleFaceAnimWaluigi);
    mstory1_ObjRotToXYZ(mstory1_CastWaluigi[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory1_ObjRotTo(mstory1_CastWaluigi[6].obj, &D_801156FC_mstory1, 10);
    mstory1_ObjRotTo(obj, &D_801156B4_mstory1, 20);
    Hu3DMotionShiftSet(mstory1_CastWaluigi[6].obj->model[1], HmfModelData[mstory1_CastWaluigi[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A32 : 0x5B24);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWaluigi[6].obj->model[1], HmfModelData[mstory1_CastWaluigi[6].obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastWaluigi[6].obj, &D_80115708_mstory1, 10);
    mstory1_CastWaluigi[7].func = (void (*)(void))mstory1_StampStep1Waluigi;
    mstory1_ObjRotTo(obj, &D_80115684_mstory1, 20);
    Hu3DMotionShiftSet(mstory1_CastWaluigi[0].obj->model[1], HmfModelData[mstory1_CastWaluigi[0].obj->motion[10]].unk02, 0, 10, 2);
    while (!(mstory1_CastWaluigi[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastWaluigi[0].func = (void (*)(void))mstory1_PlayerStep1Waluigi;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &D_801156D8_mstory1, 50);
    mstory1_ObjRotTo(obj, &D_801156CC_mstory1, 40);
    mstory1_CastWaluigi[1].func = (void (*)(void))mstory1_IdleStepWaluigi;
}

extern const Vec D_80115714_mstory1;
extern const Vec D_80115720_mstory1;
extern const Vec D_8011572C_mstory1;
extern const Vec D_80115738_mstory1;

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep2Waluigi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &D_8011572C_mstory1, 20);
    mstory1_ObjMoveTo(obj, &D_80115714_mstory1, 20);
    mstory1_ObjRotTo(obj, &D_80115738_mstory1, 10);
    while (!(mstory1_CastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &D_8011572C_mstory1, 10);
    mstory1_ObjMoveTo(obj, &D_80115720_mstory1, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWaluigi[1].func = mstory1_IdleStepWaluigi;
}

// A step of Tumble: places models.
void mstory1_TumbleStep3Waluigi(omObjData *obj) {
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWaluigi, D_80115CA6_mstory1);
    mstory1_TumbleStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_RivalScriptWaluigi;
extern Vec mstory1_RivalPosWaluigi;
extern const Vec D_801154E8_mstory1;
void mstory1_RivalIdleWaluigi();
void mstory1_RivalStep1Waluigi();

// Process: create the rival and run its steps.
void mstory1_RivalProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptWaluigi.obj = obj;
    mstory1_RivalScriptWaluigi.unk8 = 0;
    if (mstory1_IsPlayerChr(5) == 0) {
        obj->model[1] = ModelRead3(0x600A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
        MotionRead(obj, 0, 0x60000);
        MotionRead(obj, 1, 0x1D006C);
        MotionRead(obj, 2, 0x1D006D);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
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
    mstory1_RivalPosWaluigi = D_801154E8_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_RivalPosWaluigi.x, mstory1_RivalPosWaluigi.y, mstory1_RivalPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_RivalPosWaluigi.x, -5.0f, mstory1_RivalPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_RivalIdleWaluigi);
    mstory1_RivalScriptWaluigi.func = mstory1_RivalStep1Waluigi;
    while (1) {
        mstory1_RivalScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the rival.
void mstory1_RivalIdleWaluigi(void) {
}

const Vec D_8011569C_mstory1 = { 20.0f, 320.0f, 0.0f };
const Vec D_801156A8_mstory1 = { 0.0f, 450.0f, 0.0f };

const Vec D_801156B4_mstory1 = { 0.0f, 225.0f, 0.0f };

const Vec D_801156C0_mstory1 = { 0.0f, 134.2f, 0.0f };

const Vec D_801156CC_mstory1 = { 0.0f, 320.0f, 0.0f };

const Vec D_801156D8_mstory1 = { -30.0f, 260.0f, 0.0f };

const Vec D_801156E4_mstory1 = { 238.0f, 100.0f, 214.0f };

const Vec D_801156F0_mstory1 = { 88.0f, 100.0f, 360.0f };

const Vec D_801156FC_mstory1 = { 30.0f, -20.0f, 0.0f };

const Vec D_80115708_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80115714_mstory1 = { 384.66666f, 100.0f, 214.0f };

const Vec D_80115720_mstory1 = { 918.0f, 100.0f, 214.0f };

const Vec D_8011572C_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_80115738_mstory1 = { 0.0f, 270.0f, 0.0f };

const Vec D_80115744_mstory1 = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory1_RivalStepFuncWaluigi)(void);
void mstory1_TumbleStep1Waluigi();

// A step of the rival: its part of the conversation.
void mstory1_RivalStep1Waluigi(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(5) == 0) {
        CharFXPlay(0x26B, 5);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory1_TumbleStepFuncWaluigi = mstory1_TumbleStep1Waluigi;
    HuPrcSleep(70);
    if (mstory1_IsPlayerChr(5) == 0) {
        CharFXPlay(0x286, 5);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    mstory1_VoiceStartWaluigi(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115744_mstory1, 40);
    mstory1_VoiceStopWaluigi(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_RivalStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BowserScriptWaluigi;
extern Vec mstory1_BowserPosWaluigi;
extern const Vec D_801154F4_mstory1;
void mstory1_BowserIdleWaluigi();

// Process: create Bowser and run its steps.
void mstory1_BowserProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptWaluigi.obj = obj;
    mstory1_BowserScriptWaluigi.unk8 = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BowserPosWaluigi = D_801154F4_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BowserPosWaluigi.x, mstory1_BowserPosWaluigi.y, mstory1_BowserPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BowserPosWaluigi.x, -5.0f, mstory1_BowserPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_BowserIdleWaluigi);
    mstory1_BowserScriptWaluigi.func = mstory1_IdleStepWaluigi;
    while (1) {
        mstory1_BowserScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Bowser.
void mstory1_BowserIdleWaluigi(void) {
}

extern const Vec D_80115750_mstory1;
extern const Vec D_8011575C_mstory1;
extern const Vec D_80115768_mstory1;
extern const Vec D_80115774_mstory1;
void mstory1_BabyBowserStep1Waluigi(omObjData *obj);
void mstory1_BabyBowserCopyStep1Waluigi(omObjData *obj);

// A step of Bowser: its part of the conversation.
void mstory1_BowserStep1Waluigi(omObjData *obj) {
    u16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A35 : 0x5B27);
    mstory1_MesWinHide();
    mstory1_CastWaluigi[3].flags |= 2;
    mstory1_ObjMoveTo(obj, &D_80115750_mstory1, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A36 : 0x5B28);
    mstory1_MesWinHide();
    mstory1_ObjRotTo(obj, &D_80115768_mstory1, 20);
    mstory1_CastWaluigi[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80115774_mstory1, 10);
    mstory1_ObjRotTo(obj, &D_80115768_mstory1, 10);
    mstory1_ObjRotTo(obj, &D_80115774_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A37 : 0x5B29);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &D_8011575C_mstory1, 50);
    mstory1_CastWaluigi[4].func = mstory1_BabyBowserStep1Waluigi;
    mstory1_CastWaluigi[5].func = mstory1_BabyBowserCopyStep1Waluigi;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_CastWaluigi[3].func = mstory1_IdleStepWaluigi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BabyBowserScriptWaluigi;
extern Vec mstory1_BabyBowserPosWaluigi;
extern const Vec D_80115500_mstory1;
void mstory1_BabyBowserIdleWaluigi();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptWaluigi.obj = obj;
    mstory1_BabyBowserScriptWaluigi.unk8 = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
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
    mstory1_BabyBowserPosWaluigi = D_80115500_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserPosWaluigi.x, mstory1_BabyBowserPosWaluigi.y, mstory1_BabyBowserPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserPosWaluigi.x, -5.0f, mstory1_BabyBowserPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_BabyBowserIdleWaluigi);
    mstory1_BabyBowserScriptWaluigi.func = mstory1_IdleStepWaluigi;
    while (1) {
        mstory1_BabyBowserScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Baby Bowser.
void mstory1_BabyBowserIdleWaluigi(void) {
}

const Vec D_80115750_mstory1 = { -150.0f, 0.0f, 480.0f };

const Vec D_8011575C_mstory1 = { 650.0f, 0.0f, 480.0f };

const Vec D_80115768_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80115774_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80115780_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_8011578C_mstory1 = { 100.0f, 0.0f, 300.0f };

extern const Vec D_8011578C_mstory1;
extern const Vec D_801157A4_mstory1;
extern const Vec D_801157B0_mstory1;
extern const Vec D_801157BC_mstory1;
void mstory1_ExitSetA(void);

// A step of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserStep1Waluigi(omObjData *obj) {
    static const Vec D_80115798_mstory1 = { 900.0f, 0.0f, 300.0f };
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    while (!(mstory1_CastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjMoveTo(obj, &D_8011578C_mstory1, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157BC_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157A4_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157B0_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115798_mstory1, 20);
    mstory1_ExitSetA();
    mstory1_CastWaluigi[4].func = mstory1_IdleStepWaluigi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory1_BabyBowserCopyScriptWaluigi;
extern Vec mstory1_BabyBowserCopyPosWaluigi;
extern const Vec D_8011550C_mstory1;
void mstory1_BabyBowserCopyIdleWaluigi();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcWaluigi(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptWaluigi.obj = obj;
    mstory1_BabyBowserCopyScriptWaluigi.unk8 = 0;
    original = (&mstory1_BabyBowserCopyScriptWaluigi)[-1].obj;
    obj->model[1] = Hu3DModelLink(original->model[1]);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
    Hu3DMotionCopy(obj->model[1], original->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BabyBowserCopyPosWaluigi = D_8011550C_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosWaluigi.x, mstory1_BabyBowserCopyPosWaluigi.y, mstory1_BabyBowserCopyPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosWaluigi.x, -5.0f, mstory1_BabyBowserCopyPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleWaluigi);
    mstory1_BabyBowserCopyScriptWaluigi.func = mstory1_IdleStepWaluigi;
    while (1) {
        mstory1_BabyBowserCopyScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

const Vec D_801157A4_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_801157B0_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_801157BC_mstory1 = { 0.0f, -90.0f, 0.0f };

extern const Vec D_801157E0_mstory1;
extern const Vec D_801157EC_mstory1;

// A step of the copy of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserCopyStep1Waluigi(omObjData *obj) {
    static const Vec D_801157C8_mstory1 = { -100.0f, 0.0f, 300.0f };
    static const Vec D_801157D4_mstory1 = { 700.0f, 0.0f, 300.0f };
    omObjData *other;
    s16 model;

    other = mstory1_CastWaluigi[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    while (!(mstory1_CastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjMoveTo(obj, (Vec *)&D_801157C8_mstory1, 30);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157EC_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157E0_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801157EC_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjMoveTo(obj, (Vec *)&D_801157D4_mstory1, 20);
    mstory1_CastWaluigi[5].func = mstory1_IdleStepWaluigi;
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleWaluigi(void) {
}

extern Vec mstory1_StarPosWaluigi;
extern const Vec D_80115518_mstory1;
void mstory1_StarIdleWaluigi();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcWaluigi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptWaluigi.obj = obj;
    mstory1_StarScriptWaluigi.unk8 = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWaluigi);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory1_StarPosWaluigi = D_80115518_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosWaluigi.x, mstory1_StarPosWaluigi.y, mstory1_StarPosWaluigi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosWaluigi.x, -5.0f, mstory1_StarPosWaluigi.z);
    omPrcSetDestructor(0, mstory1_StarIdleWaluigi);
    mstory1_StarScriptWaluigi.func = mstory1_IdleStepWaluigi;
    mstory1_StarFloatAngleWaluigi = 1;
    while (1) {
        mstory1_StarScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleWaluigi(void) {
}

const Vec D_801157E0_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_801157EC_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_801157F8_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115804_mstory1 = { 166.66666f, 0.0f, 150.0f };

extern const Vec D_80115804_mstory1;
extern const Vec D_8011581C_mstory1;
extern const Vec D_80115828_mstory1;
extern const Vec D_80115834_mstory1;

// A step of the Millennium Star: its part of the conversation.
void mstory1_StarStep1Waluigi(omObjData *obj) {
    static const Vec D_80115810_mstory1 = { 700.0f, 0.0f, 150.0f };

    mstory1_ObjRotTo(obj, &D_80115828_mstory1, 20);
    mstory1_ObjMoveTo(obj, &D_80115804_mstory1, 20);
    mstory1_ObjRotTo(obj, &D_80115834_mstory1, 10);
    while (!(mstory1_CastWaluigi[3].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory1_ObjMoveToEx(obj, &D_8011581C_mstory1, 10, 0);
    while (!(mstory1_CastWaluigi[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &D_80115828_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115810_mstory1, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWaluigi[6].func = mstory1_IdleStepWaluigi;
}

// A step of the Millennium Star: turns.
void mstory1_StarStep2Waluigi(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80115840_mstory1, 20);
    mstory1_StarStepFuncWaluigi = mstory1_IdleStepWaluigi;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatWaluigi(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatAngleWaluigi != 0) {
        model = mstory1_StarScriptWaluigi.obj->model[1];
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
} mstory1_StampScriptWaluigi;
extern Vec mstory1_StampPosWaluigi;
extern const Vec D_80115524_mstory1;
extern const s32 D_80115854_mstory1[];
void mstory1_StampIdleWaluigi();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcWaluigi(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptWaluigi.obj = obj;
    mstory1_StampScriptWaluigi.unk8 = 0;
    obj->model[1] = ModelRead3(D_80115854_mstory1[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosWaluigi = D_80115524_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosWaluigi.x, mstory1_StampPosWaluigi.y, mstory1_StampPosWaluigi.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_CameraModelWaluigi = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_CameraModelWaluigi, 60.0f);
    HuParticleFlagSet(mstory1_CameraModelWaluigi, 1, 0);
    Hu3DModelAttrChange(mstory1_CameraModelWaluigi, 4, 4);
    omPrcSetDestructor(0, mstory1_StampIdleWaluigi);
    mstory1_StampScriptWaluigi.func = mstory1_IdleStepWaluigi;
    while (1) {
        mstory1_StampScriptWaluigi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Star Stamp.
void mstory1_StampIdleWaluigi(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot;
extern Vec mstory1_StampPathPosWaluigi[];
extern Vec mstory1_StampPathTimeWaluigi[];
// A step of the Star Stamp: flies along a path with sound, then shows or hides models.
void mstory1_StampStep1Waluigi(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateWaluigi(mstory1_StampPathPosWaluigi, 0);
    path[1] = (SplinePath *)mstory1_PathCreateWaluigi(mstory1_StampPathTimeWaluigi, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_CameraModelWaluigi, 4, 0);
    HuParticleFlagSet(mstory1_CameraModelWaluigi, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalWaluigi(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_CameraModelWaluigi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = mstory1_StarScriptWaluigi.obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[2]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptWaluigi)[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalWaluigi(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_CameraModelWaluigi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelWaluigi, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeWaluigi((UnkBufferHeader *)path[0]);
    mstory1_PathFreeWaluigi((UnkBufferHeader *)path[1]);
    mstory1_StampScriptWaluigi.unk8 = 1;
    mstory1_StampScriptWaluigi.func = mstory1_IdleStepWaluigi;
}

// Turn one character toward another.
void mstory1_ObjFaceWaluigi(omObjData *arg0, omObjData *arg1) {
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

const Vec D_8011581C_mstory1 = { 216.66666f, 0.0f, 150.0f };

const Vec D_80115828_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_80115834_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115840_mstory1 = { 0.0f, 10.0f, 0.0f };
const u32 D_8011584C_mstory1[] = { 0x1d0003, 0x1d0004 };

const s32 D_80115854_mstory1[] = { 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start a character voice.
void mstory1_VoiceStartWaluigi(s32 idx, s32 se) {
    if (mstory1_CastWaluigi[idx].unk0C == 0) {
        mstory1_CastWaluigi[idx].unk0C = 1;
        mstory1_CastWaluigi[idx].unk10 = se;
        switch (idx) {
            case 0:
                mstory1_CastWaluigi[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (mstory1_IsPlayerChr(5) == 0) {
                    mstory1_CastWaluigi[idx].unk14 = CharFXPlay(se, 5);
                } else {
                    mstory1_CastWaluigi[idx].unk14 = CharFXPlay(se, 1);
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
extern StorySound mstory1_VoiceWaluigi[];

// Stop a character voice.
void mstory1_VoiceStopWaluigi(s32 index) {
    if (mstory1_VoiceWaluigi[index].active == 1) {
        mstory1_VoiceWaluigi[index].active = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceWaluigi[index].seNo);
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
void mstory1_VoiceProcWaluigi(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastWaluigi[i].unk0C == 1 && HmfModelData[mstory1_CastWaluigi[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory1_CastWaluigi[i].unk10;
                switch (i) {
                    case 0:
                        mstory1_CastWaluigi[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(5) == 0) {
                            mstory1_CastWaluigi[i].unk14 = CharFXPlay(se, 5);
                        } else {
                            mstory1_CastWaluigi[i].unk14 = CharFXPlay(se, 1);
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
