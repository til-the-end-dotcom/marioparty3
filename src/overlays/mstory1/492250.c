#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);

extern s16 mstory1_StageModelWario;
void mstory1_PlayerProcWario(void);
void mstory1_TumbleProcWario(void);
void mstory1_RivalProcWario(void);
void mstory1_BowserProcWario(void);
void mstory1_BabyBowserProcWario(void);
void mstory1_BabyBowserCopyProcWario(void);
void mstory1_StarProcWario(void);
void mstory1_StarFloatWario(void);
void mstory1_StampProcWario(void);
void mstory1_VoiceProcWario(void);
void mstory1_MesWinCreate(void);

f32 HuCurveInterp(f32 *, f32 *, f32);

extern const Vec D_80115250_mstory1;
extern void (*mstory1_PlayerStepFuncWario)(void);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
void mstory1_IdleStepWario(void);

extern const Vec D_8011525C_mstory1;
extern void (*mstory1_PlayerStepFuncWario)(void);

extern const Vec D_80115460_mstory1;
extern void (*mstory1_StarStepFuncWario)(void);

extern const Vec D_8011531C_mstory1;
void mstory1_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2);
extern const Vec D_80115310_mstory1;
extern void (*mstory1_TumbleStepFuncWario)(void);

extern s16 mstory1_TumbleFaceLinkWario;
extern s16 D_80115B66_mstory1;

extern s32 mstory1_StarFloatAngleWario;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_StarScriptWario;

// Build the spline path used by the Wario scene.
PathInfo *mstory1_PathCreateWario(Vec *pts, s16 flags) {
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
void mstory1_PathEvalWario(SplinePath *sp, f32 t, Vec *out) {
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
void mstory1_PathFreeWario(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

// Start the processes of the Wario scene.
void mstory1_SceneWario(void) {
    mstory1_MesWinCreate();
    mstory1_StageModelWario = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory1_PlayerProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_TumbleProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_RivalProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BowserProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserCopyProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarProcWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarFloatWario, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StampProcWario, 0x384, 0x800, 0);
    omAddPrcObj(mstory1_VoiceProcWario, 0x384, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory1_StageModelWario, 4, 4);
}

// Step that does nothing.
void mstory1_IdleStepWario(void) {
}

typedef struct MStory1Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastWario[];
extern s32 D_800A178C_main[][6];
extern const s32 D_80115120_mstory1[];
extern const s32 D_80115140_mstory1[];
extern const s32 D_80115160_mstory1[];
extern const s32 D_80115180_mstory1[];
extern s16 D_80115B54_mstory1[4];
extern Vec mstory1_PlayerPosWario;
extern const Vec D_801150C0_mstory1;
void mstory1_PlayerIdleWario(void);
// Process: create the player's character and run its steps.
void mstory1_PlayerProcWario(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastWario[0].obj = obj;
    mstory1_CastWario[0].flags = 0;
    mstory1_CastWario[0].unk0C = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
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
    MotionRead(obj, 5, D_80115120_mstory1[chr]);
    MotionRead(obj, 6, D_80115140_mstory1[chr]);
    MotionRead(obj, 7, D_80115160_mstory1[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, D_80115180_mstory1[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    D_80115B54_mstory1[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    D_80115B54_mstory1[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    D_80115B54_mstory1[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    D_80115B54_mstory1[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115B54_mstory1[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosWario = D_801150C0_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_PlayerPosWario.x, mstory1_PlayerPosWario.y, mstory1_PlayerPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_PlayerPosWario.x, -5.0f, mstory1_PlayerPosWario.z);
    Hu3DModelPosSet(obj->model[4], mstory1_PlayerPosWario.x, mstory1_PlayerPosWario.y, mstory1_PlayerPosWario.z);
    omPrcSetDestructor(0, mstory1_PlayerIdleWario);
    mstory1_CastWario[0].func = mstory1_IdleStepWario;
    while (TRUE) {
        ((void (*)(omObjData *))mstory1_CastWario[0].func)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory1_PlayerIdleWario(void) {
}

const Vec D_801150C0_mstory1 = { -120.0f, 0.0f, 480.0f };

const Vec D_801150CC_mstory1 = { 38.0f, 100.0f, 214.0f };

const Vec D_801150D8_mstory1 = { 150.0f, 0.0f, 384.0f };

const Vec D_801150E4_mstory1 = { -800.0f, 0.0f, 480.0f };

const Vec D_801150F0_mstory1 = { -700.0f, 0.0f, 300.0f };

const Vec D_801150FC_mstory1 = { -800.0f, 0.0f, 300.0f };

const Vec D_80115108_mstory1 = { 0.0f, 200.0f, 150.0f };

const Vec D_80115114_mstory1 = { 0.0f, 200.0f, 100.0f };

const s32 D_80115120_mstory1[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 D_80115140_mstory1[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 D_80115160_mstory1[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 D_80115180_mstory1[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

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
void mstory1_MapShowStart(s32 arg0);
s32 mstory1_MapShowDoneGet(void);
void mstory1_MesWinShow(void);
void mstory1_MesWinHide(void);
void mstory1_MesSay(s32 mesNo);
s32 mstory1_IsPlayerChr(s32 arg0);
void mstory1_ObjMoveToEx(omObjData *arg0, Vec *arg1, s32 arg2, s32 arg3);
void mstory1_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory1_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4);
void mstory1_MotionEndWait(s16 model);
void mstory1_TumbleStep3Wario(omObjData *obj);
void mstory1_TumbleStep2Wario(omObjData *arg0);
void mstory1_StarStep1Wario(omObjData *obj);
void mstory1_BowserStep1Wario(omObjData *obj);
void mstory1_VoiceStartWario(s32, s32);
void mstory1_VoiceStopWario(s32);
extern s16 mstory1_CameraModelWario;
extern s16 D_80115B58_mstory1[];

// A step of the player's character: its part of the conversation.
void mstory1_PlayerStep1Wario(omObjData *obj) {
    static const Vec D_801151A0_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_801151AC_mstory1 = { 0.0f, 180.0f, 0.0f };
    static const Vec D_801151B8_mstory1 = { 0.0f, 90.0f, 0.0f };
    static const Vec D_801151C4_mstory1 = { 0.0f, -90.0f, 0.0f };
    static const Vec D_801151D0_mstory1 = { 146.66666f, 0.0f, 480.0f };
    static const Vec D_801151DC_mstory1 = { 730.0f, 0.0f, 480.0f };
    static const Vec D_801151E8_mstory1 = { 196.66666f, 0.0f, 480.0f };
    static const Vec D_801151F4_mstory1 = { -100.0f, 0.0f, 350.0f };
    static const Vec D_80115200_mstory1 = { -100.0f, 0.0f, 150.0f };
    static const Vec D_8011520C_mstory1 = { 0.0f, 20.0f, 0.0f };
    static const Vec D_80115218_mstory1 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80115224_mstory1 = { 0.0f, -26.565f, 0.0f };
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
    while (!(mstory1_CastWario[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastWario[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelWario, 4, 4);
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
    mstory1_MapShowStart(1);
    while (mstory1_MapShowDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A25 : 0x5B16);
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
    mstory1_ObjRotTo(obj, (Vec *)&D_801151A0_mstory1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115B58_mstory1[0]);
    mstory1_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    obj1 = mstory1_CastWario[6].obj;
    mstory1_ObjRotTo(obj1, (Vec *)&D_80115224_mstory1, 3);
    mstory1_ObjMoveTo(obj1, (Vec *)&D_801151F4_mstory1, 5);
    mstory1_ObjRotTo(obj1, (Vec *)&D_8011520C_mstory1, 3);
    mstory1_CastWario[1].func = (void (*)(void))mstory1_TumbleStep3Wario;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115B58_mstory1[1]);
    mstory1_ObjRotTo(obj1, (Vec *)&D_80115218_mstory1, 3);
    mstory1_ObjMoveToEx(obj1, (Vec *)&D_80115200_mstory1, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&D_801151AC_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115B58_mstory1[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A26 : 0x5B17);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastWario[6].func = (void (*)(void))mstory1_StarStep1Wario;
    mstory1_CastWario[1].func = (void (*)(void))mstory1_TumbleStep2Wario;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_CastWario[3].func = (void (*)(void))mstory1_BowserStep1Wario;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    mstory1_VoiceStartWario(0, 0x1F);
    mstory1_ObjRotTo(obj, (Vec *)&D_801151B8_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_801151DC_mstory1, 50);
    mstory1_VoiceStopWario(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWario[0].func = mstory1_IdleStepWario;
}

// A step of the player's character: changes motion.
void mstory1_PlayerStep2Wario(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

// A step of the player's character: turns.
void mstory1_PlayerStep3Wario(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80115250_mstory1, 10);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

// A step of the player's character: turns.
void mstory1_PlayerStep4Wario(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_8011525C_mstory1, 10);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

const Vec D_80115250_mstory1 = { 0.0f, 150.0f, 0.0f };

const Vec D_8011525C_mstory1 = { 0.0f, 162.4f, 0.0f };

extern MotionLinkWork *HmfAnimTbl;
void mstory1_ModelFaceSet(s16 model, s16 index, s16 motion);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_TumbleScriptWario;
extern Vec mstory1_TumblePosWario;
extern const Vec D_801150CC_mstory1;
extern s32 mstory1_TumbleMotionWario[3];
extern s16 mstory1_TumbleFaceAnimWario;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleWario(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcWario(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptWario.obj = obj;
    mstory1_TumbleScriptWario.unk8 = 0;
    mstory1_TumbleScriptWario.unkC = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory1_TumblePosWario = D_801150CC_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_TumblePosWario.x, mstory1_TumblePosWario.y, mstory1_TumblePosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_TumblePosWario.x, -5.0f, mstory1_TumblePosWario.z);
    data = DataRead(0xA007E);
    mstory1_TumbleMotionWario[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory1_TumbleFaceAnimWario, 1, 0);
    HmfAnimBankSet(mstory1_TumbleFaceAnimWario, 0);
    mstory1_TumbleFaceLinkWario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory1_TumbleFaceAnimWario, 0, "c204n_0_DEF");
    mstory1_TumbleMotionWario[0] = HmfAnimTbl[mstory1_TumbleMotionWario[0]].unk_00;
    data = DataRead(0xA0080);
    mstory1_TumbleMotionWario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory1_TumbleMotionWario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnimWario);
    omPrcSetDestructor(0, mstory1_TumbleIdleWario);
    mstory1_TumbleScriptWario.func = mstory1_IdleStepWario;
    while (TRUE) {
        mstory1_TumbleScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory1_TumbleIdleWario(void) {
}

const Vec D_80115274_mstory1 = { -5.0f, 300.0f, 0.0f };

extern const Vec D_80115274_mstory1;
extern const Vec D_8011528C_mstory1;
extern const Vec D_801152A4_mstory1;
extern const Vec D_801152B0_mstory1;
extern const Vec D_801152BC_mstory1;
extern const Vec D_801152C8_mstory1;
extern const Vec D_801152D4_mstory1;
extern const Vec D_801152E0_mstory1;
extern const Vec D_801152EC_mstory1;
extern const Vec D_801152F8_mstory1;
extern s16 D_80115B62_mstory1;
void mstory1_StarStep2Wario();
void mstory1_StampStep1Wario();
const Vec D_80115280_mstory1 = { 10.0f, 378.9f, 0.0f };

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep1Wario(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep2Wario;
    mstory1_CastWario[6].func = (void (*)(void))mstory1_StarStep2Wario;
    mstory1_ObjRotTo(obj, (Vec *)&D_80115280_mstory1, 30);
    mstory1_ObjMoveTo(obj, &D_801152E0_mstory1, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &D_801152B0_mstory1, 10);
    mstory1_ObjMoveTo(obj, &D_801152D4_mstory1, 15);
    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep3Wario;
    mstory1_ObjRotTo(obj, &D_8011528C_mstory1, 10);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, D_80115B62_mstory1);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A23 : 0x5B14);
    mstory1_MesWinHide();
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnimWario);
    mstory1_ObjRotToXYZ(mstory1_CastWario[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory1_ObjRotTo(mstory1_CastWario[6].obj, &D_801152EC_mstory1, 10);
    mstory1_ObjRotTo(obj, &D_801152A4_mstory1, 20);
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[1]].unk02, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A24 : 0x5B15);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastWario[6].obj, &D_801152F8_mstory1, 10);
    mstory1_CastWario[7].func = (void (*)(void))mstory1_StampStep1Wario;
    mstory1_ObjRotTo(obj, &D_80115274_mstory1, 20);
    Hu3DMotionShiftSet(mstory1_CastWario[0].obj->model[1], HmfModelData[mstory1_CastWario[0].obj->motion[10]].unk02, 0, 10, 2);
    while (!(mstory1_CastWario[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep1Wario;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &D_801152C8_mstory1, 50);
    mstory1_ObjRotTo(obj, &D_801152BC_mstory1, 40);
    mstory1_CastWario[1].func = (void (*)(void))mstory1_IdleStepWario;
}

// A step of Tumble: its part of the conversation.
void mstory1_TumbleStep2Wario(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_8011531C_mstory1, 10);
    mstory1_ObjMoveTo(arg0, &D_80115310_mstory1, 50);
    Hu3DModelAttrChange(arg0->model[1], 4, 4);
    Hu3DModelAttrChange(arg0->model[2], 4, 4);
    mstory1_TumbleStepFuncWario = mstory1_IdleStepWario;
}

// A step of Tumble: places models.
void mstory1_TumbleStep3Wario(omObjData *obj) {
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, D_80115B66_mstory1);
    mstory1_TumbleStepFuncWario = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_RivalScriptWario;
extern Vec mstory1_RivalPosWario;
extern const Vec D_801150D8_mstory1;
void mstory1_RivalIdleWario();
void mstory1_RivalStep1Wario();

// Process: create the rival and run its steps.
void mstory1_RivalProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptWario.obj = obj;
    mstory1_RivalScriptWario.unk8 = 0;
    mstory1_RivalScriptWario.unkC = 0;
    if (mstory1_IsPlayerChr(3) == 0) {
        obj->model[1] = ModelRead3(0x400A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
        MotionRead(obj, 0, 0x40000);
        MotionRead(obj, 1, 0x1D0059);
        MotionRead(obj, 2, 0x1D005A);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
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
    mstory1_RivalPosWario = D_801150D8_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_RivalPosWario.x, mstory1_RivalPosWario.y, mstory1_RivalPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_RivalPosWario.x, -5.0f, mstory1_RivalPosWario.z);
    omPrcSetDestructor(0, mstory1_RivalIdleWario);
    mstory1_RivalScriptWario.func = mstory1_RivalStep1Wario;
    while (1) {
        mstory1_RivalScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the rival.
void mstory1_RivalIdleWario(void) {
}

const Vec D_8011528C_mstory1 = { 20.0f, 320.0f, 0.0f };
const Vec D_80115298_mstory1 = { 0.0f, 450.0f, 0.0f };

const Vec D_801152A4_mstory1 = { 0.0f, 225.0f, 0.0f };

const Vec D_801152B0_mstory1 = { 0.0f, 134.2f, 0.0f };

const Vec D_801152BC_mstory1 = { 0.0f, 320.0f, 0.0f };

const Vec D_801152C8_mstory1 = { -30.0f, 260.0f, 0.0f };

const Vec D_801152D4_mstory1 = { 238.0f, 100.0f, 214.0f };

const Vec D_801152E0_mstory1 = { 88.0f, 100.0f, 360.0f };

const Vec D_801152EC_mstory1 = { 30.0f, -20.0f, 0.0f };

const Vec D_801152F8_mstory1 = { 0.0f, 0.0f, 0.0f };
const Vec D_80115304_mstory1 = { 384.66666f, 100.0f, 214.0f };

const Vec D_80115310_mstory1 = { 918.0f, 100.0f, 214.0f };

const Vec D_8011531C_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80115328_mstory1 = { 0.0f, 270.0f, 0.0f };

const Vec D_80115334_mstory1 = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory1_RivalStepFuncWario)(void);
void mstory1_TumbleStep1Wario();

// A step of the rival: its part of the conversation.
void mstory1_RivalStep1Wario(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(3) == 0) {
        CharFXPlay(0x26B, 3);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory1_TumbleStepFuncWario = mstory1_TumbleStep1Wario;
    HuPrcSleep(70);
    if (mstory1_IsPlayerChr(3) == 0) {
        CharFXPlay(0x286, 3);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    mstory1_VoiceStartWario(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115334_mstory1, 40);
    mstory1_VoiceStopWario(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_RivalStepFuncWario = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BowserScriptWario;
extern Vec mstory1_BowserPosWario;
extern const Vec D_801150E4_mstory1;
void mstory1_BowserIdleWario();

// Process: create Bowser and run its steps.
void mstory1_BowserProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptWario.obj = obj;
    mstory1_BowserScriptWario.unk8 = 0;
    mstory1_BowserScriptWario.unkC = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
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
    mstory1_BowserPosWario = D_801150E4_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BowserPosWario.x, mstory1_BowserPosWario.y, mstory1_BowserPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BowserPosWario.x, -5.0f, mstory1_BowserPosWario.z);
    omPrcSetDestructor(0, mstory1_BowserIdleWario);
    mstory1_BowserScriptWario.func = mstory1_IdleStepWario;
    while (1) {
        mstory1_BowserScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Bowser.
void mstory1_BowserIdleWario(void) {
}

extern const Vec D_80115340_mstory1;
extern const Vec D_80115358_mstory1;
extern const Vec D_8011537C_mstory1;
extern const Vec D_80115388_mstory1;
void mstory1_BabyBowserStep1Wario(omObjData *obj);
void mstory1_BabyBowserCopyStep1Wario(omObjData *obj);
void mstory1_IdleStepWario();
void mstory1_ExitSetA(void);

// A step of Bowser: its part of the conversation.
void mstory1_BowserStep1Wario(omObjData *obj) {
    u16 model;

    HuPrcSleep(60);
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A27 : 0x5B18);
    mstory1_MesWinHide();
    mstory1_CastWario[4].func = (void (*)(void))mstory1_BabyBowserStep1Wario;
    mstory1_CastWario[5].func = (void (*)(void))mstory1_BabyBowserCopyStep1Wario;
    mstory1_ObjMoveTo(obj, &D_80115340_mstory1, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80115358_mstory1, 20);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A28 : 0x5B19);
    mstory1_MesWinHide();
    mstory1_CastWario[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    while (!(mstory1_CastWario[4].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_8011537C_mstory1, 10);
    mstory1_CastWario[3].flags |= 2;
    while (!(mstory1_CastWario[5].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &D_80115388_mstory1, 10);
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &D_80115358_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x29E);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2B : 0x5B1C);
    mstory1_MesWinHide();
    mstory1_CastWario[3].flags |= 4;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    HuPrcSleep(40);
    mstory1_CastWario[3].flags |= 8;
    HuPrcSleep(20);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2C : 0x5B1D);
    mstory1_MesWinHide();
    HuPrcSleep(40);
    mstory1_ExitSetA();
    mstory1_CastWario[3].func = (void (*)(void))mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory1_BabyBowserScriptWario;
extern Vec mstory1_BabyBowserPosWario;
extern const Vec D_801150F0_mstory1;
void mstory1_BabyBowserIdleWario();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptWario.obj = obj;
    mstory1_BabyBowserScriptWario.unk8 = 0;
    mstory1_BabyBowserScriptWario.unkC = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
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
    mstory1_BabyBowserPosWario = D_801150F0_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserPosWario.x, mstory1_BabyBowserPosWario.y, mstory1_BabyBowserPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserPosWario.x, -5.0f, mstory1_BabyBowserPosWario.z);
    omPrcSetDestructor(0, mstory1_BabyBowserIdleWario);
    mstory1_BabyBowserScriptWario.func = mstory1_IdleStepWario;
    while (1) {
        mstory1_BabyBowserScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Baby Bowser.
void mstory1_BabyBowserIdleWario(void) {
}

extern const Vec D_80115394_mstory1;
extern const Vec D_801153AC_mstory1;
extern const Vec D_801153B8_mstory1;
extern const Vec D_801153C4_mstory1;
extern const Vec D_801153D0_mstory1;

// A step of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserStep1Wario(omObjData *obj) {
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &D_80115394_mstory1, 30);
    mstory1_ObjRotTo(obj, &D_801153AC_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastWario[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801153C4_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801153B8_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801153AC_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801153D0_mstory1, 10);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A29 : 0x5B1A);
    mstory1_MesWinHide();
    mstory1_CastWario[4].flags |= 1;
    while (!(mstory1_CastWario[3].flags & 8)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
        mstory1_MotionEndWait(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory1_BabyBowserCopyScriptWario;
extern Vec mstory1_BabyBowserCopyPosWario;
extern const Vec D_801150FC_mstory1;
void mstory1_BabyBowserCopyIdleWario();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcWario(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptWario.obj = obj;
    mstory1_BabyBowserCopyScriptWario.unk8 = 0;
    mstory1_BabyBowserCopyScriptWario.unkC = 0;
    original = (&mstory1_BabyBowserCopyScriptWario)[-1].obj;
    obj->model[1] = Hu3DModelLink(original->model[1]);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
    Hu3DMotionCopy(obj->model[1], original->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BabyBowserCopyPosWario = D_801150FC_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosWario.x, mstory1_BabyBowserCopyPosWario.y, mstory1_BabyBowserCopyPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosWario.x, -5.0f, mstory1_BabyBowserCopyPosWario.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleWario);
    mstory1_BabyBowserCopyScriptWario.func = mstory1_IdleStepWario;
    while (1) {
        mstory1_BabyBowserCopyScriptWario.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec D_801153DC_mstory1;
extern const Vec D_801153F4_mstory1;
extern const Vec D_80115400_mstory1;
extern const Vec D_8011540C_mstory1;
extern const Vec D_80115418_mstory1;

// A step of the copy of Baby Bowser: its part of the conversation.
void mstory1_BabyBowserCopyStep1Wario(omObjData *obj) {
    omObjData *other;
    s16 model;

    other = mstory1_CastWario[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &D_801153DC_mstory1, 30);
    mstory1_ObjRotTo(obj, &D_801153F4_mstory1, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastWario[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_80115400_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_8011540C_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory1_ObjRotTo(obj, &D_801153F4_mstory1, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    while (!(mstory1_CastWario[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &D_80115418_mstory1, 10);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2A : 0x5B1B);
    mstory1_MesWinHide();
    mstory1_CastWario[5].flags |= 1;
    while (!(mstory1_CastWario[3].flags & 8)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 0);
        mstory1_MotionEndWait(model);
    }
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleWario(void) {
}

extern Vec mstory1_StarPosWario;
extern const Vec D_80115108_mstory1;
void mstory1_StarIdleWario();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptWario.obj = obj;
    mstory1_StarScriptWario.unk8 = 0;
    mstory1_StarScriptWario.unkC = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory1_StarPosWario = D_80115108_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosWario.x, mstory1_StarPosWario.y, mstory1_StarPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosWario.x, -5.0f, mstory1_StarPosWario.z);
    omPrcSetDestructor(0, mstory1_StarIdleWario);
    mstory1_StarScriptWario.func = mstory1_IdleStepWario;
    mstory1_StarFloatAngleWario = 1;
    while (1) {
        mstory1_StarScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleWario(void) {
}

const Vec D_80115340_mstory1 = { 0.0f, 0.0f, 480.0f };
const Vec D_8011534C_mstory1 = { 800.0f, 0.0f, 480.0f };

const Vec D_80115358_mstory1 = { 0.0f, 0.0f, 0.0f };
const Vec D_80115364_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80115370_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_8011537C_mstory1 = { 0.0f, -40.0f, 0.0f };

const Vec D_80115388_mstory1 = { 0.0f, 40.0f, 0.0f };

const Vec D_80115394_mstory1 = { -300.0f, 0.0f, 350.0f };
const Vec D_801153A0_mstory1 = { 500.0f, 0.0f, 350.0f };

const Vec D_801153AC_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_801153B8_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_801153C4_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_801153D0_mstory1 = { 0.0f, 30.0f, 0.0f };

const Vec D_801153DC_mstory1 = { 300.0f, 0.0f, 350.0f };
const Vec D_801153E8_mstory1 = { 1100.0f, 0.0f, 350.0f };

const Vec D_801153F4_mstory1 = { 0.0f, 0.0f, 0.0f };

const Vec D_80115400_mstory1 = { 0.0f, 90.0f, 0.0f };

const Vec D_8011540C_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115418_mstory1 = { 0.0f, -30.0f, 0.0f };
const Vec D_80115424_mstory1 = { 166.66666f, 0.0f, 150.0f };

extern const Vec D_80115448_mstory1;
const Vec D_80115430_mstory1 = { 700.0f, 0.0f, 150.0f };
const Vec D_8011543C_mstory1 = { 216.66665649414062f, 0.0f, 150.0f };

// A step of the Millennium Star: its part of the conversation.
void mstory1_StarStep1Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &D_80115448_mstory1, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&D_80115430_mstory1, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_StarStepFuncWario = mstory1_IdleStepWario;
}

// A step of the Millennium Star: turns.
void mstory1_StarStep2Wario(omObjData *arg0) {
    mstory1_ObjRotTo(arg0, &D_80115460_mstory1, 20);
    mstory1_StarStepFuncWario = mstory1_IdleStepWario;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatWario(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatAngleWario != 0) {
        model = mstory1_StarScriptWario.obj->model[1];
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
} mstory1_StampScriptWario;
extern Vec mstory1_StampPosWario;
extern const Vec D_80115114_mstory1;
extern const s32 D_80115470_mstory1[];
void mstory1_StampIdleWario();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcWario(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptWario.obj = obj;
    mstory1_StampScriptWario.unk8 = 0;
    mstory1_StampScriptWario.unkC = 0;
    obj->model[1] = ModelRead3(D_80115470_mstory1[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosWario = D_80115114_mstory1;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosWario.x, mstory1_StampPosWario.y, mstory1_StampPosWario.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_CameraModelWario = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_CameraModelWario, 60.0f);
    HuParticleFlagSet(mstory1_CameraModelWario, 1, 0);
    Hu3DModelAttrChange(mstory1_CameraModelWario, 4, 4);
    omPrcSetDestructor(0, mstory1_StampIdleWario);
    mstory1_StampScriptWario.func = mstory1_IdleStepWario;
    while (1) {
        mstory1_StampScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Star Stamp.
void mstory1_StampIdleWario(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot;
extern Vec mstory1_StampPathPosWario[];
extern Vec mstory1_StampPathTimeWario[];
// A step of the Star Stamp: flies along a path with sound, then shows or hides models.
void mstory1_StampStep1Wario(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateWario(mstory1_StampPathPosWario, 0);
    path[1] = (SplinePath *)mstory1_PathCreateWario(mstory1_StampPathTimeWario, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_CameraModelWario, 4, 0);
    HuParticleFlagSet(mstory1_CameraModelWario, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalWario(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_CameraModelWario, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = mstory1_StarScriptWario.obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[2]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptWario)[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalWario(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_CameraModelWario, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_CameraModelWario, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeWario((UnkBufferHeader *)path[0]);
    mstory1_PathFreeWario((UnkBufferHeader *)path[1]);
    mstory1_StampScriptWario.unk8 = 1;
    mstory1_StampScriptWario.func = mstory1_IdleStepWario;
}

// Turn one character toward another.
void mstory1_ObjFaceWario(omObjData *arg0, omObjData *arg1) {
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

const Vec D_80115448_mstory1 = { 0.0f, 90.0f, 0.0f };
const Vec D_80115454_mstory1 = { 0.0f, -90.0f, 0.0f };

const Vec D_80115460_mstory1 = { 0.0f, 10.0f, 0.0f };
const u32 D_8011546C_mstory1[] = { 0x1d0003 };

const s32 D_80115470_mstory1[] = { 0x1D0004, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start a character voice.
void mstory1_VoiceStartWario(s32 idx, s32 se) {
    if (mstory1_CastWario[idx].unk0C == 0) {
        mstory1_CastWario[idx].unk0C = 1;
        mstory1_CastWario[idx].unk10 = se;
        switch (idx) {
            case 0:
                mstory1_CastWario[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (mstory1_IsPlayerChr(3) == 0) {
                    mstory1_CastWario[idx].unk14 = CharFXPlay(se, 3);
                } else {
                    mstory1_CastWario[idx].unk14 = CharFXPlay(se, 1);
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
extern StorySound mstory1_VoiceWario[];

// Stop a character voice.
void mstory1_VoiceStopWario(s32 index) {
    if (mstory1_VoiceWario[index].active == 1) {
        mstory1_VoiceWario[index].active = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceWario[index].seNo);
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
void mstory1_VoiceProcWario(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastWario[i].unk0C == 1 && HmfModelData[mstory1_CastWario[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory1_CastWario[i].unk10;
                switch (i) {
                    case 0:
                        mstory1_CastWario[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(3) == 0) {
                            mstory1_CastWario[i].unk14 = CharFXPlay(se, 3);
                        } else {
                            mstory1_CastWario[i].unk14 = CharFXPlay(se, 1);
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
