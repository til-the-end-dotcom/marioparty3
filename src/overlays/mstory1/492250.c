#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);

extern s16 mstory1_StageModelYoshi;
void mstory1_PlayerProcYoshi(void);
void mstory1_TumbleProcYoshi(void);
void mstory1_RivalProcYoshi(void);
void mstory1_BowserProcYoshi(void);
void mstory1_BabyBowserProcYoshi(void);
void mstory1_BabyBowserCopyProcYoshi(void);
void mstory1_StarProcYoshi(void);
void mstory1_StarFloatYoshi(void);
void mstory1_StampProcYoshi(void);
void mstory1_VoiceProcYoshi(void);
void mstory1_MesWinCreate(void);

f32 HuCurveInterp(f32 *, f32 *, f32);

extern const Vec mstory1_PlayerTurn7Yoshi;
extern void (*mstory1_PlayerStepFuncYoshi)(void);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
void mstory1_IdleStepYoshi(void);

extern const Vec mstory1_PlayerTurn8Yoshi;
extern void (*mstory1_PlayerStepFuncYoshi)(void);

extern const Vec mstory1_StarTurn2Yoshi;
extern void (*mstory1_StarStepFuncYoshi)(void);

extern const Vec mstory1_TumbleTurn10Yoshi;
void mstory1_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
extern const Vec mstory1_TumbleGoal3Yoshi;
extern void (*mstory1_TumbleStepFuncYoshi)(void);

extern s16 mstory1_TumbleFaceLinkYoshi;
extern s16 mstory1_TumbleFaceAnim4Yoshi;

extern s32 mstory1_StarFloatFYoshi;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_StarScriptYoshi;

// Build the spline path used by the Yoshi scene.
PathInfo *mstory1_PathCreateYoshi(Vec *pts, s16 flags) {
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
void mstory1_PathEvalYoshi(SplinePath *sp, f32 t, Vec *out) {
    f32 val[4];
    f32 time[4];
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
            time[0] = -(1.0f - tm[sp->n - 1][0]);
        } else {
            time[0] = tm[i - 1][0];
        }
        time[1] = tm[i][0];
        if (i >= sp->n - 1) {
            time[2] = tm[sp->n - 1][1];
        } else {
            time[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            time[3] = tm[sp->n - 1][1];
        } else {
            time[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            val[0] = pos[sp->n - 1].x;
        } else {
            val[0] = pos[i - 1].x;
        }
        val[1] = pos[i].x;
        if (i >= sp->n - 1) {
            val[2] = pos[0].x;
        } else {
            val[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[0].x;
        } else {
            val[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(val, time, t);
        if (i == 0) {
            val[0] = pos[sp->n - 1].y;
        } else {
            val[0] = pos[i - 1].y;
        }
        val[1] = pos[i].y;
        if (i >= sp->n - 1) {
            val[2] = pos[0].y;
        } else {
            val[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[0].y;
        } else {
            val[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(val, time, t);
        if (i == 0) {
            val[0] = pos[sp->n - 1].z;
        } else {
            val[0] = pos[i - 1].z;
        }
        val[1] = pos[i].z;
        if (i >= sp->n - 1) {
            val[2] = pos[0].z;
        } else {
            val[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[0].z;
        } else {
            val[3] = pos[i + 2].z;
        }
    } else {
        if (i == 0) {
            time[0] = -1.0f;
        } else {
            time[0] = tm[i - 1][0];
        }
        time[1] = tm[i][0];
        if (i >= sp->n - 1) {
            time[2] = tm[sp->n - 1][1];
        } else {
            time[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            time[3] = tm[sp->n - 1][1];
        } else {
            time[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            val[0] = pos[0].x;
        } else {
            val[0] = pos[i - 1].x;
        }
        val[1] = pos[i].x;
        if (i >= sp->n - 1) {
            val[2] = pos[sp->n - 1].x;
        } else {
            val[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[sp->n - 1].x;
        } else {
            val[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(val, time, t);
        if (i == 0) {
            val[0] = pos[0].y;
        } else {
            val[0] = pos[i - 1].y;
        }
        val[1] = pos[i].y;
        if (i >= sp->n - 1) {
            val[2] = pos[sp->n - 1].y;
        } else {
            val[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[sp->n - 1].y;
        } else {
            val[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(val, time, t);
        if (i == 0) {
            val[0] = pos[0].z;
        } else {
            val[0] = pos[i - 1].z;
        }
        val[1] = pos[i].z;
        if (i >= sp->n - 1) {
            val[2] = pos[sp->n - 1].z;
        } else {
            val[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            val[3] = pos[sp->n - 1].z;
        } else {
            val[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(val, time, t);
}

// Free a path.
void mstory1_PathFreeYoshi(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the processes of the Yoshi scene.
void mstory1_SceneYoshi(void) {
    mstory1_MesWinCreate();
    mstory1_StageModelYoshi = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory1_PlayerProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_TumbleProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_RivalProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BowserProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_BabyBowserCopyProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarProcYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StarFloatYoshi, 0x1001, 0x800, 0);
    omAddPrcObj(mstory1_StampProcYoshi, 0x384, 0x800, 0);
    omAddPrcObj(mstory1_VoiceProcYoshi, 0x384, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory1_StageModelYoshi, 4, 4);
}

// Step that does nothing.
void mstory1_IdleStepYoshi(void) {
}

typedef struct MStory1Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastYoshi[];
extern s32 CharModelFileTbl[][6];
extern const s32 mstory1_PlayerMotion5FilesYoshi[];
extern const s32 mstory1_PlayerMotion6FilesYoshi[];
extern const s32 mstory1_PlayerMotion7FilesYoshi[];
extern const s32 mstory1_PlayerMotion9FilesYoshi[];
extern s16 mstory1_PlayerFaceYoshi[4];
extern Vec mstory1_PlayerPosYoshi;
extern const Vec mstory1_PlayerStartPosYoshi;
void mstory1_PlayerIdleYoshi(void);
// Process: create the player's character and run its steps.
void mstory1_PlayerProcYoshi(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastYoshi[0].obj = obj;
    mstory1_CastYoshi[0].flags = 0;
    mstory1_CastYoshi[0].voiceOn = 0;
    chr = GwStory.chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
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
    MotionRead(obj, 5, mstory1_PlayerMotion5FilesYoshi[chr]);
    MotionRead(obj, 6, mstory1_PlayerMotion6FilesYoshi[chr]);
    MotionRead(obj, 7, mstory1_PlayerMotion7FilesYoshi[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory1_PlayerMotion9FilesYoshi[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    mstory1_PlayerFaceYoshi[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory1_PlayerFaceYoshi[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory1_PlayerFaceYoshi[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory1_PlayerFaceYoshi[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceYoshi[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosYoshi = mstory1_PlayerStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_PlayerPosYoshi.x, mstory1_PlayerPosYoshi.y, mstory1_PlayerPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_PlayerPosYoshi.x, -5.0f, mstory1_PlayerPosYoshi.z);
    Hu3DModelPosSet(obj->model[4], mstory1_PlayerPosYoshi.x, mstory1_PlayerPosYoshi.y, mstory1_PlayerPosYoshi.z);
    omPrcSetDestructor(0, mstory1_PlayerIdleYoshi);
    mstory1_CastYoshi[0].func = mstory1_IdleStepYoshi;
    while (TRUE) {
        ((void (*)(omObjData *))mstory1_CastYoshi[0].func)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory1_PlayerIdleYoshi(void) {
}

const Vec mstory1_PlayerStartPosYoshi = { -120.0f, 0.0f, 480.0f };

const Vec mstory1_TumbleStartPosYoshi = { 38.0f, 100.0f, 214.0f };

const Vec mstory1_RivalStartPosYoshi = { 150.0f, 0.0f, 384.0f };

const Vec mstory1_BowserStartPosYoshi = { -800.0f, 0.0f, 480.0f };

const Vec mstory1_BabyBowserStartPosYoshi = { -700.0f, 0.0f, 300.0f };

const Vec mstory1_BabyBowserCopyStartPosYoshi = { -800.0f, 0.0f, 300.0f };

const Vec mstory1_StarStartPosYoshi = { 0.0f, 200.0f, 150.0f };

const Vec mstory1_StampStartPosYoshi = { 0.0f, 200.0f, 100.0f };

const s32 mstory1_PlayerMotion5FilesYoshi[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory1_PlayerMotion6FilesYoshi[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory1_PlayerMotion7FilesYoshi[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory1_PlayerMotion9FilesYoshi[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

typedef struct MStory1Part {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory1Part;

MStory1Part *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory1_StampCardStart(s32 place);
s32 mstory1_StampCardDoneGet(void);
void mstory1_MesWinShow(void);
void mstory1_MesWinHide(void);
void mstory1_MesSay(s32 mesNo);
s32 mstory1_IsPlayerChr(s32 chr);
void mstory1_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory1_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory1_MotionEndWait(s16 model);
void mstory1_TumbleStep3Yoshi(omObjData *obj);
void mstory1_TumbleStep2Yoshi(omObjData *obj);
void mstory1_StarStep1Yoshi(omObjData *obj);
void mstory1_BowserStep1Yoshi(omObjData *obj);
void mstory1_VoiceStartYoshi(s32, s32);
void mstory1_VoiceStopYoshi(s32);
extern s16 mstory1_SparkleModelYoshi;
// mstory1_PlayerFaceYoshi from its third entry on.
extern s16 mstory1_PlayerFaceFrom2Yoshi[];

// The long middle of the scene, led by the player's character: it takes out the item in its hand
// and carries on the conversation while it moves between set spots, until the scene asks to end.
void mstory1_PlayerStep1Yoshi(omObjData *obj) {
    static const Vec mstory1_PlayerTurn1Yoshi = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn5Yoshi = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory1_PlayerTurn6Yoshi = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory1_UnusedVec1Yoshi = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory1_UnusedVec2Yoshi = { 146.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal3Yoshi = { 730.0f, 0.0f, 480.0f };
    static const Vec mstory1_UnusedVec3Yoshi = { 196.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal1Yoshi = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory1_PlayerGoal2Yoshi = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory1_PlayerTurn3Yoshi = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory1_PlayerTurn4Yoshi = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn2Yoshi = { 0.0f, -26.565f, 0.0f };
    omObjData *star;
    s16 model;
    s32 voice;
    MStory1Part *part;
    s32 i;
    f32 scale;
    f32 frame;

    HuPrcSleep(20);
    model = obj->model[1];
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    while (!(mstory1_CastYoshi[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastYoshi[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelYoshi, 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x47);
    part = Hu3DModelObjGroupGet(model, "item_hook");
    for (i = 0; i < 10; i++) {
        scale = sindf(i * 18.0f) * 0.8 + 1.0;
        part->scale.x = scale;
        part->scale.y = scale;
        part->scale.z = scale;
        part->scale2.x = scale;
        part->scale2.y = scale;
        part->scale2.z = scale;
        HuPrcVSleep();
    }
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].motionNo, "item_hook", 0x1B, 0x45);
    mstory1_StampCardStart(1);
    while (mstory1_StampCardDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A25 : 0x5B16);
    mstory1_MesWinHide();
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
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn1Yoshi, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Yoshi[0]);
    mstory1_MotionEndWait(model);
    voice = CharFXPlay(0x262, GwStory.chr);
    HuPrcSleep(30);
    star = mstory1_CastYoshi[6].obj;
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn2Yoshi, 3);
    mstory1_ObjMoveTo(star, (Vec *)&mstory1_PlayerGoal1Yoshi, 5);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn3Yoshi, 3);
    mstory1_CastYoshi[1].func = (void (*)(void))mstory1_TumbleStep3Yoshi;
    HuAudFXPlay(0x219);
    HuAudFXStop(voice);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Yoshi[1]);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn4Yoshi, 3);
    mstory1_ObjMoveToEx(star, (Vec *)&mstory1_PlayerGoal2Yoshi, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn5Yoshi, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Yoshi[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastYoshi[6].obj->model[1], HmfModelData[mstory1_CastYoshi[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A26 : 0x5B17);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastYoshi[6].obj->model[1], HmfModelData[mstory1_CastYoshi[6].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastYoshi[6].func = (void (*)(void))mstory1_StarStep1Yoshi;
    mstory1_CastYoshi[1].func = (void (*)(void))mstory1_TumbleStep2Yoshi;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_CastYoshi[3].func = (void (*)(void))mstory1_BowserStep1Yoshi;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_VoiceStartYoshi(0, 0x1F);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn6Yoshi, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_PlayerGoal3Yoshi, 50);
    mstory1_VoiceStopYoshi(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastYoshi[0].func = mstory1_IdleStepYoshi;
}

// The player's character plays one motion to the end, waits, then goes back to standing.
void mstory1_PlayerStep2Yoshi(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_PlayerStepFuncYoshi = mstory1_IdleStepYoshi;
}

// The player's character turns to a set angle.
void mstory1_PlayerStep3Yoshi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn7Yoshi, 10);
    mstory1_PlayerStepFuncYoshi = mstory1_IdleStepYoshi;
}

// The player's character turns to a second set angle.
void mstory1_PlayerStep4Yoshi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn8Yoshi, 10);
    mstory1_PlayerStepFuncYoshi = mstory1_IdleStepYoshi;
}

const Vec mstory1_PlayerTurn7Yoshi = { 0.0f, 150.0f, 0.0f };

const Vec mstory1_PlayerTurn8Yoshi = { 0.0f, 162.4f, 0.0f };

extern MotionLinkWork *HmfAnimTbl;
void mstory1_ModelFaceSet(s16 model, s16 faceLink, s16 motion);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_TumbleScriptYoshi;
extern Vec mstory1_TumblePosYoshi;
extern const Vec mstory1_TumbleStartPosYoshi;
extern s32 mstory1_TumbleMotionYoshi[3];
extern s16 mstory1_TumbleFaceAnimYoshi;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleYoshi(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcYoshi(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptYoshi.obj = obj;
    mstory1_TumbleScriptYoshi.flags = 0;
    mstory1_TumbleScriptYoshi.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory1_TumblePosYoshi = mstory1_TumbleStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_TumblePosYoshi.x, mstory1_TumblePosYoshi.y, mstory1_TumblePosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_TumblePosYoshi.x, -5.0f, mstory1_TumblePosYoshi.z);
    data = DataRead(0xA007E);
    mstory1_TumbleMotionYoshi[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory1_TumbleFaceAnimYoshi, 1, 0);
    HmfAnimBankSet(mstory1_TumbleFaceAnimYoshi, 0);
    mstory1_TumbleFaceLinkYoshi = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory1_TumbleFaceAnimYoshi, 0, "c204n_0_DEF");
    mstory1_TumbleMotionYoshi[0] = HmfAnimTbl[mstory1_TumbleMotionYoshi[0]].unk_00;
    data = DataRead(0xA0080);
    mstory1_TumbleMotionYoshi[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory1_TumbleMotionYoshi[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkYoshi, mstory1_TumbleFaceAnimYoshi);
    omPrcSetDestructor(0, mstory1_TumbleIdleYoshi);
    mstory1_TumbleScriptYoshi.func = mstory1_IdleStepYoshi;
    while (TRUE) {
        mstory1_TumbleScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory1_TumbleIdleYoshi(void) {
}

const Vec mstory1_TumbleTurn7Yoshi = { -5.0f, 300.0f, 0.0f };

extern const Vec mstory1_TumbleTurn7Yoshi;
extern const Vec mstory1_TumbleTurn3Yoshi;
extern const Vec mstory1_TumbleTurn5Yoshi;
extern const Vec mstory1_TumbleTurn2Yoshi;
extern const Vec mstory1_TumbleTurn9Yoshi;
extern const Vec mstory1_TumbleTurn8Yoshi;
extern const Vec mstory1_TumbleGoal2Yoshi;
extern const Vec mstory1_TumbleGoal1Yoshi;
extern const Vec mstory1_TumbleTurn4Yoshi;
extern const Vec mstory1_TumbleTurn6Yoshi;
extern s16 mstory1_TumbleFaceAnim2Yoshi;
void mstory1_StarStep2Yoshi();
void mstory1_StampStep1Yoshi();
const Vec mstory1_TumbleTurn1Yoshi = { 10.0f, 378.9f, 0.0f };

// Tumble moves to two spots and speaks, starting the steps of the player's character and the
// Millennium Star as he goes. The lines differ when the player is the usual rival.
void mstory1_TumbleStep1Yoshi(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory1_CastYoshi[0].func = (void (*)(void))mstory1_PlayerStep2Yoshi;
    mstory1_CastYoshi[6].func = (void (*)(void))mstory1_StarStep2Yoshi;
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_TumbleTurn1Yoshi, 30);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal1Yoshi, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn2Yoshi, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal2Yoshi, 15);
    mstory1_CastYoshi[0].func = (void (*)(void))mstory1_PlayerStep3Yoshi;
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn3Yoshi, 10);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkYoshi, mstory1_TumbleFaceAnim2Yoshi);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A23 : 0x5B14);
    mstory1_MesWinHide();
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkYoshi, mstory1_TumbleFaceAnimYoshi);
    mstory1_ObjRotToXYZ(mstory1_CastYoshi[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory1_ObjRotTo(mstory1_CastYoshi[6].obj, &mstory1_TumbleTurn4Yoshi, 10);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn5Yoshi, 20);
    Hu3DMotionShiftSet(mstory1_CastYoshi[6].obj->model[1], HmfModelData[mstory1_CastYoshi[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A24 : 0x5B15);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastYoshi[6].obj->model[1], HmfModelData[mstory1_CastYoshi[6].obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastYoshi[6].obj, &mstory1_TumbleTurn6Yoshi, 10);
    mstory1_CastYoshi[7].func = (void (*)(void))mstory1_StampStep1Yoshi;
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn7Yoshi, 20);
    Hu3DMotionShiftSet(mstory1_CastYoshi[0].obj->model[1], HmfModelData[mstory1_CastYoshi[0].obj->motion[10]].motionNo, 0, 10, 2);
    while (!(mstory1_CastYoshi[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastYoshi[0].func = (void (*)(void))mstory1_PlayerStep1Yoshi;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn8Yoshi, 50);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn9Yoshi, 40);
    mstory1_CastYoshi[1].func = (void (*)(void))mstory1_IdleStepYoshi;
}

// Tumble turns, moves away and is hidden.
void mstory1_TumbleStep2Yoshi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn10Yoshi, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal3Yoshi, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_TumbleStepFuncYoshi = mstory1_IdleStepYoshi;
}

// Tumble hops once on the spot and changes face.
void mstory1_TumbleStep3Yoshi(omObjData *obj) {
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkYoshi, mstory1_TumbleFaceAnim4Yoshi);
    mstory1_TumbleStepFuncYoshi = mstory1_IdleStepYoshi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_RivalScriptYoshi;
extern Vec mstory1_RivalPosYoshi;
extern const Vec mstory1_RivalStartPosYoshi;
void mstory1_RivalIdleYoshi();
void mstory1_RivalStep1Yoshi();

// Process: create the rival and run its steps.
void mstory1_RivalProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptYoshi.obj = obj;
    mstory1_RivalScriptYoshi.flags = 0;
    mstory1_RivalScriptYoshi.voiceOn = 0;
    if (mstory1_IsPlayerChr(3) == 0) {
        obj->model[1] = ModelRead3(0x400A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
        MotionRead(obj, 0, 0x40000);
        MotionRead(obj, 1, 0x1D0059);
        MotionRead(obj, 2, 0x1D005A);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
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
    mstory1_RivalPosYoshi = mstory1_RivalStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_RivalPosYoshi.x, mstory1_RivalPosYoshi.y, mstory1_RivalPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_RivalPosYoshi.x, -5.0f, mstory1_RivalPosYoshi.z);
    omPrcSetDestructor(0, mstory1_RivalIdleYoshi);
    mstory1_RivalScriptYoshi.func = mstory1_RivalStep1Yoshi;
    while (1) {
        mstory1_RivalScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the rival.
void mstory1_RivalIdleYoshi(void) {
}

const Vec mstory1_TumbleTurn3Yoshi = { 20.0f, 320.0f, 0.0f };
const Vec mstory1_UnusedVec4Yoshi = { 0.0f, 450.0f, 0.0f };

const Vec mstory1_TumbleTurn5Yoshi = { 0.0f, 225.0f, 0.0f };

const Vec mstory1_TumbleTurn2Yoshi = { 0.0f, 134.2f, 0.0f };

const Vec mstory1_TumbleTurn9Yoshi = { 0.0f, 320.0f, 0.0f };

const Vec mstory1_TumbleTurn8Yoshi = { -30.0f, 260.0f, 0.0f };

const Vec mstory1_TumbleGoal2Yoshi = { 238.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal1Yoshi = { 88.0f, 100.0f, 360.0f };

const Vec mstory1_TumbleTurn4Yoshi = { 30.0f, -20.0f, 0.0f };

const Vec mstory1_TumbleTurn6Yoshi = { 0.0f, 0.0f, 0.0f };
const Vec mstory1_UnusedVec5Yoshi = { 384.66666f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal3Yoshi = { 918.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleTurn10Yoshi = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec6Yoshi = { 0.0f, 270.0f, 0.0f };

const Vec mstory1_RivalGoal1Yoshi = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory1_RivalStepFuncYoshi)(void);
void mstory1_TumbleStep1Yoshi();

// The rival makes a sound, lets Tumble start, then walks off and is hidden. Luigi's voice is used
// when the player is this rival's character.
void mstory1_RivalStep1Yoshi(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(3) == 0) {
        CharFXPlay(0x26B, 3);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory1_TumbleStepFuncYoshi = mstory1_TumbleStep1Yoshi;
    HuPrcSleep(70);
    if (mstory1_IsPlayerChr(3) == 0) {
        CharFXPlay(0x286, 3);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    mstory1_VoiceStartYoshi(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_RivalGoal1Yoshi, 40);
    mstory1_VoiceStopYoshi(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_RivalStepFuncYoshi = mstory1_IdleStepYoshi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BowserScriptYoshi;
extern Vec mstory1_BowserPosYoshi;
extern const Vec mstory1_BowserStartPosYoshi;
void mstory1_BowserIdleYoshi();

// Process: create Bowser and run its steps.
void mstory1_BowserProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptYoshi.obj = obj;
    mstory1_BowserScriptYoshi.flags = 0;
    mstory1_BowserScriptYoshi.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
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
    mstory1_BowserPosYoshi = mstory1_BowserStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_BowserPosYoshi.x, mstory1_BowserPosYoshi.y, mstory1_BowserPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BowserPosYoshi.x, -5.0f, mstory1_BowserPosYoshi.z);
    omPrcSetDestructor(0, mstory1_BowserIdleYoshi);
    mstory1_BowserScriptYoshi.func = mstory1_IdleStepYoshi;
    while (1) {
        mstory1_BowserScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Bowser.
void mstory1_BowserIdleYoshi(void) {
}

extern const Vec mstory1_BowserGoal1Yoshi;
extern const Vec mstory1_BowserTurn1Yoshi;
extern const Vec mstory1_BowserTurn2Yoshi;
extern const Vec mstory1_BowserTurn3Yoshi;
void mstory1_BabyBowserStep1Yoshi(omObjData *obj);
void mstory1_BabyBowserCopyStep1Yoshi(omObjData *obj);
void mstory1_IdleStepYoshi();
void mstory1_ExitRequest(void);

// Bowser appears and speaks, comes forward, calls in Baby Bowser and the copy of Baby Bowser, and
// talks with them.
void mstory1_BowserStep1Yoshi(omObjData *obj) {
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
    mstory1_CastYoshi[4].func = (void (*)(void))mstory1_BabyBowserStep1Yoshi;
    mstory1_CastYoshi[5].func = (void (*)(void))mstory1_BabyBowserCopyStep1Yoshi;
    mstory1_ObjMoveTo(obj, &mstory1_BowserGoal1Yoshi, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Yoshi, 20);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A28 : 0x5B19);
    mstory1_MesWinHide();
    mstory1_CastYoshi[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(30);
    while (!(mstory1_CastYoshi[4].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn2Yoshi, 10);
    mstory1_CastYoshi[3].flags |= 2;
    while (!(mstory1_CastYoshi[5].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn3Yoshi, 10);
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuAudFXPlay(0x29E);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2B : 0x5B1C);
    mstory1_MesWinHide();
    mstory1_CastYoshi[3].flags |= 4;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(40);
    mstory1_CastYoshi[3].flags |= 8;
    HuPrcSleep(20);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2C : 0x5B1D);
    mstory1_MesWinHide();
    HuPrcSleep(40);
    mstory1_ExitRequest();
    mstory1_CastYoshi[3].func = (void (*)(void))mstory1_IdleStepYoshi;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BabyBowserScriptYoshi;
extern Vec mstory1_BabyBowserPosYoshi;
extern const Vec mstory1_BabyBowserStartPosYoshi;
void mstory1_BabyBowserIdleYoshi();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptYoshi.obj = obj;
    mstory1_BabyBowserScriptYoshi.flags = 0;
    mstory1_BabyBowserScriptYoshi.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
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
    mstory1_BabyBowserPosYoshi = mstory1_BabyBowserStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserPosYoshi.x, mstory1_BabyBowserPosYoshi.y, mstory1_BabyBowserPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserPosYoshi.x, -5.0f, mstory1_BabyBowserPosYoshi.z);
    omPrcSetDestructor(0, mstory1_BabyBowserIdleYoshi);
    mstory1_BabyBowserScriptYoshi.func = mstory1_IdleStepYoshi;
    while (1) {
        mstory1_BabyBowserScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Baby Bowser.
void mstory1_BabyBowserIdleYoshi(void) {
}

extern const Vec mstory1_BabyBowserGoal1Yoshi;
extern const Vec mstory1_BabyBowserTurn1Yoshi;
extern const Vec mstory1_BabyBowserTurn3Yoshi;
extern const Vec mstory1_BabyBowserTurn2Yoshi;
extern const Vec mstory1_BabyBowserTurn4Yoshi;

// Baby Bowser appears, hops, looks from side to side and speaks his part of the talk with Bowser.
void mstory1_BabyBowserStep1Yoshi(omObjData *obj) {
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserGoal1Yoshi, 30);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn1Yoshi, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastYoshi[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn2Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn3Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn1Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn4Yoshi, 10);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A29 : 0x5B1A);
    mstory1_MesWinHide();
    mstory1_CastYoshi[4].flags |= 1;
    while (!(mstory1_CastYoshi[3].flags & 8)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
        mstory1_MotionEndWait(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} mstory1_BabyBowserCopyScriptYoshi;
extern Vec mstory1_BabyBowserCopyPosYoshi;
extern const Vec mstory1_BabyBowserCopyStartPosYoshi;
void mstory1_BabyBowserCopyIdleYoshi();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcYoshi(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptYoshi.obj = obj;
    mstory1_BabyBowserCopyScriptYoshi.flags = 0;
    mstory1_BabyBowserCopyScriptYoshi.voiceOn = 0;
    original = (&mstory1_BabyBowserCopyScriptYoshi)[-1].obj;
    obj->model[1] = Hu3DModelLink(original->model[1]);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
    Hu3DMotionCopy(obj->model[1], original->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory1_BabyBowserCopyPosYoshi = mstory1_BabyBowserCopyStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosYoshi.x, mstory1_BabyBowserCopyPosYoshi.y, mstory1_BabyBowserCopyPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosYoshi.x, -5.0f, mstory1_BabyBowserCopyPosYoshi.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleYoshi);
    mstory1_BabyBowserCopyScriptYoshi.func = mstory1_IdleStepYoshi;
    while (1) {
        mstory1_BabyBowserCopyScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec mstory1_BabyBowserCopyGoal1Yoshi;
extern const Vec mstory1_BabyBowserCopyTurn1Yoshi;
extern const Vec mstory1_BabyBowserCopyTurn2Yoshi;
extern const Vec mstory1_BabyBowserCopyTurn3Yoshi;
extern const Vec mstory1_BabyBowserCopyTurn4Yoshi;

// The copy of Baby Bowser appears and makes the same moves as Baby Bowser, then speaks its own
// lines.
void mstory1_BabyBowserCopyStep1Yoshi(omObjData *obj) {
    omObjData *other;
    s16 model;

    other = mstory1_CastYoshi[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserCopyGoal1Yoshi, 30);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Yoshi, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastYoshi[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn2Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn3Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Yoshi, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastYoshi[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn4Yoshi, 10);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(3) == 0 ? 0x5A2A : 0x5B1B);
    mstory1_MesWinHide();
    mstory1_CastYoshi[5].flags |= 1;
    while (!(mstory1_CastYoshi[3].flags & 8)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
        mstory1_MotionEndWait(model);
    }
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleYoshi(void) {
}

extern Vec mstory1_StarPosYoshi;
extern const Vec mstory1_StarStartPosYoshi;
void mstory1_StarIdleYoshi();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcYoshi(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptYoshi.obj = obj;
    mstory1_StarScriptYoshi.flags = 0;
    mstory1_StarScriptYoshi.voiceOn = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA0127);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelYoshi);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory1_StarPosYoshi = mstory1_StarStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosYoshi.x, mstory1_StarPosYoshi.y, mstory1_StarPosYoshi.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosYoshi.x, -5.0f, mstory1_StarPosYoshi.z);
    omPrcSetDestructor(0, mstory1_StarIdleYoshi);
    mstory1_StarScriptYoshi.func = mstory1_IdleStepYoshi;
    mstory1_StarFloatFYoshi = 1;
    while (1) {
        mstory1_StarScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleYoshi(void) {
}

const Vec mstory1_BowserGoal1Yoshi = { 0.0f, 0.0f, 480.0f };
const Vec mstory1_UnusedVec7Yoshi = { 800.0f, 0.0f, 480.0f };

const Vec mstory1_BowserTurn1Yoshi = { 0.0f, 0.0f, 0.0f };
const Vec mstory1_UnusedVec8Yoshi = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec9Yoshi = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BowserTurn2Yoshi = { 0.0f, -40.0f, 0.0f };

const Vec mstory1_BowserTurn3Yoshi = { 0.0f, 40.0f, 0.0f };

const Vec mstory1_BabyBowserGoal1Yoshi = { -300.0f, 0.0f, 350.0f };
const Vec mstory1_UnusedVec10Yoshi = { 500.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserTurn1Yoshi = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserTurn3Yoshi = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_BabyBowserTurn2Yoshi = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BabyBowserTurn4Yoshi = { 0.0f, 30.0f, 0.0f };

const Vec mstory1_BabyBowserCopyGoal1Yoshi = { 300.0f, 0.0f, 350.0f };
const Vec mstory1_UnusedVec11Yoshi = { 1100.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserCopyTurn1Yoshi = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn2Yoshi = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn3Yoshi = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn4Yoshi = { 0.0f, -30.0f, 0.0f };
const Vec mstory1_UnusedVec12Yoshi = { 166.66666f, 0.0f, 150.0f };

extern const Vec mstory1_StarTurn1Yoshi;
const Vec mstory1_StarGoal1Yoshi = { 700.0f, 0.0f, 150.0f };
const Vec mstory1_UnusedVec13Yoshi = { 216.66665649414062f, 0.0f, 150.0f };

// The Millennium Star turns, moves away and is hidden.
void mstory1_StarStep1Yoshi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_StarTurn1Yoshi, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_StarGoal1Yoshi, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_StarStepFuncYoshi = mstory1_IdleStepYoshi;
}

// The Millennium Star turns to a new angle.
void mstory1_StarStep2Yoshi(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_StarTurn2Yoshi, 20);
    mstory1_StarStepFuncYoshi = mstory1_IdleStepYoshi;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatYoshi(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatFYoshi != 0) {
        model = mstory1_StarScriptYoshi.obj->model[1];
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
} mstory1_StampScriptYoshi;
extern Vec mstory1_StampPosYoshi;
extern const Vec mstory1_StampStartPosYoshi;
extern const s32 mstory1_StampFilesYoshi[];
void mstory1_StampIdleYoshi();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcYoshi(void) {
    omObjData *obj;
    s16 sparkle;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptYoshi.obj = obj;
    mstory1_StampScriptYoshi.flags = 0;
    mstory1_StampScriptYoshi.voiceOn = 0;
    obj->model[1] = ModelRead3(mstory1_StampFilesYoshi[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosYoshi = mstory1_StampStartPosYoshi;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosYoshi.x, mstory1_StampPosYoshi.y, mstory1_StampPosYoshi.z);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_SparkleModelYoshi = sparkle;
    HuParticleEmitterParamSet(sparkle, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_SparkleModelYoshi, 60.0f);
    HuParticleFlagSet(mstory1_SparkleModelYoshi, 1, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelYoshi, 4, 4);
    omPrcSetDestructor(0, mstory1_StampIdleYoshi);
    mstory1_StampScriptYoshi.func = mstory1_IdleStepYoshi;
    while (1) {
        mstory1_StampScriptYoshi.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Star Stamp.
void mstory1_StampIdleYoshi(void) {
}

typedef struct MsObjSlot {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot;
extern Vec mstory1_StampPathInYoshi[];
extern Vec mstory1_StampPathSpinYoshi[];
// The new stamp appears and flies along a first path with sparkles following it, then spins
// along a second path and vanishes.
void mstory1_StampStep1Yoshi(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *star;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateYoshi(mstory1_StampPathInYoshi, 0);
    path[1] = (SplinePath *)mstory1_PathCreateYoshi(mstory1_StampPathSpinYoshi, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelYoshi, 4, 0);
    HuParticleFlagSet(mstory1_SparkleModelYoshi, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalYoshi(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_SparkleModelYoshi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    star = mstory1_StarScriptYoshi.obj;
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptYoshi)[1].flags |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[0]].motionNo, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalYoshi(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_SparkleModelYoshi, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelYoshi, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeYoshi((UnkBufferHeader *)path[0]);
    mstory1_PathFreeYoshi((UnkBufferHeader *)path[1]);
    mstory1_StampScriptYoshi.flags = 1;
    mstory1_StampScriptYoshi.func = mstory1_IdleStepYoshi;
}

// Turn one character toward another. Unused.
void mstory1_ObjFaceYoshi(omObjData *obj, omObjData *target) {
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

const Vec mstory1_StarTurn1Yoshi = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec14Yoshi = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_StarTurn2Yoshi = { 0.0f, 10.0f, 0.0f };
const u32 mstory1_EarlierStampFilesYoshi[] = { 0x1d0003 };

const s32 mstory1_StampFilesYoshi[] = { 0x1D0004, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start the repeated voice of a character (cast 0 is the player, 2 the rival).
void mstory1_VoiceStartYoshi(s32 idx, s32 se) {
    if (mstory1_CastYoshi[idx].voiceOn == 0) {
        mstory1_CastYoshi[idx].voiceOn = 1;
        mstory1_CastYoshi[idx].voiceSe = se;
        switch (idx) {
            case 0:
                mstory1_CastYoshi[idx].voiceHandle = CharFXPlay(se, GwStory.chr);
                break;
            case 2:
                if (mstory1_IsPlayerChr(3) == 0) {
                    mstory1_CastYoshi[idx].voiceHandle = CharFXPlay(se, 3);
                } else {
                    mstory1_CastYoshi[idx].voiceHandle = CharFXPlay(se, 1);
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
    /* 0x00 */ s32 voiceOn;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 voiceHandle;
    /* 0x0C */ char unk0C[0xC];
} StorySound; // sizeof 0x18
extern StorySound mstory1_VoiceYoshi[];

// Stop a character voice.
void mstory1_VoiceStopYoshi(s32 index) {
    if (mstory1_VoiceYoshi[index].voiceOn == 1) {
        mstory1_VoiceYoshi[index].voiceOn = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceYoshi[index].voiceHandle);
                break;
            case 1:
            case 3:
            case 4:
            case 5:
                break;
        }
    }
}

// Process: play each repeated voice again whenever its character's motion starts over.
void mstory1_VoiceProcYoshi(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastYoshi[i].voiceOn == 1 && HmfModelData[mstory1_CastYoshi[i].obj->model[1]].motionTime == 0.0f) {
                se = mstory1_CastYoshi[i].voiceSe;
                switch (i) {
                    case 0:
                        mstory1_CastYoshi[i].voiceHandle = CharFXPlay(se, GwStory.chr);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(3) == 0) {
                            mstory1_CastYoshi[i].voiceHandle = CharFXPlay(se, 3);
                        } else {
                            mstory1_CastYoshi[i].voiceHandle = CharFXPlay(se, 1);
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
