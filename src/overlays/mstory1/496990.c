#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);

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

f32 HuCurveInterp(f32 *, f32 *, f32);

extern const Vec mstory1_PlayerTurn8Dk;
extern void (*mstory1_PlayerStepFuncDk)(void);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
void mstory1_IdleStepDk(void);

extern const Vec mstory1_PlayerTurn9Dk;
extern void (*mstory1_PlayerStepFuncDk)(void);

extern const Vec mstory1_StarTurn3Dk;
extern void (*mstory1_StarStepFuncDk)(void);

extern s16 mstory1_TumbleFaceLinkDk;
extern s16 mstory1_TumbleFaceAnim4Dk;
extern void (*mstory1_TumbleStepFuncDk)(void);

extern s32 mstory1_StarFloatFDk;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_StarScriptDk;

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
void mstory1_PathFreeDk(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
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
    omAddPrcObj(mstory1_VoiceProcDk, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory1_StageModelDk, 4, 4);
}

// Step that does nothing.
void mstory1_IdleStepDk(void) {
}

typedef struct MStory1Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastDk[];

extern s32 CharModelFileTbl[][6];
extern const s32 mstory1_PlayerMotion5FilesDk[];
extern const s32 mstory1_PlayerMotion6FilesDk[];
extern const s32 mstory1_PlayerMotion7FilesDk[];
extern const s32 mstory1_PlayerMotion9FilesDk[];
extern s16 mstory1_PlayerFaceDk[4];
extern Vec mstory1_PlayerPosDk;
extern const Vec mstory1_PlayerStartPosDk;
void mstory1_PlayerIdleDk(void);

// Process: create the player's character and run its steps.
void mstory1_PlayerProcDk(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastDk[0].obj = obj;
    mstory1_CastDk[0].flags = 0;
    chr = GwStory.chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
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
    MotionRead(obj, 5, mstory1_PlayerMotion5FilesDk[chr]);
    MotionRead(obj, 6, mstory1_PlayerMotion6FilesDk[chr]);
    MotionRead(obj, 7, mstory1_PlayerMotion7FilesDk[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory1_PlayerMotion9FilesDk[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    mstory1_PlayerFaceDk[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory1_PlayerFaceDk[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory1_PlayerFaceDk[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory1_PlayerFaceDk[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceDk[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosDk = mstory1_PlayerStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_PlayerPosDk.x, mstory1_PlayerPosDk.y, mstory1_PlayerPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_PlayerPosDk.x, -5.0f, mstory1_PlayerPosDk.z);
    Hu3DModelPosSet(obj->model[4], mstory1_PlayerPosDk.x, mstory1_PlayerPosDk.y, mstory1_PlayerPosDk.z);
    omPrcSetDestructor(0, mstory1_PlayerIdleDk);
    mstory1_CastDk[0].func = mstory1_IdleStepDk;
    while (TRUE) {
        ((void (*)(omObjData *))mstory1_CastDk[0].func)(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the player's character.
void mstory1_PlayerIdleDk(void) {
}

const Vec mstory1_PlayerStartPosDk = { -120.0f, 0.0f, 480.0f };

const Vec mstory1_TumbleStartPosDk = { 38.0f, 100.0f, 214.0f };

const Vec mstory1_RivalStartPosDk = { 150.0f, 0.0f, 384.0f };

const Vec mstory1_BowserStartPosDk = { -800.0f, 0.0f, 480.0f };

const Vec mstory1_BabyBowserStartPosDk = { -700.0f, 0.0f, 300.0f };

const Vec mstory1_BabyBowserCopyStartPosDk = { -800.0f, 0.0f, 300.0f };

const Vec mstory1_StarStartPosDk = { 0.0f, 200.0f, 150.0f };

const Vec mstory1_StampStartPosDk = { 0.0f, 200.0f, 100.0f };

const s32 mstory1_PlayerMotion5FilesDk[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory1_PlayerMotion6FilesDk[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory1_PlayerMotion7FilesDk[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory1_PlayerMotion9FilesDk[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

typedef struct MStory1Part {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory1Part;

/* MStory1Cast moved above mstory1_PlayerProcDk */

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
void mstory1_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory1_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory1_MotionEndWait(s16 model);
void mstory1_TumbleStep2Dk(omObjData *obj);
void mstory1_TumbleStep3Dk(omObjData *obj);
void mstory1_BowserStep1Dk(omObjData *obj);
void mstory1_StarStep1Dk(omObjData *obj);
void mstory1_VoiceStartDk(s32, s32);
void mstory1_VoiceStopDk(s32);
extern s16 mstory1_SparkleModelDk;
// mstory1_PlayerFaceDk from its third entry on.
extern s16 mstory1_PlayerFaceFrom2Dk[];

// The long middle of the scene, led by the player's character: it takes out the item in its hand
// and carries on the conversation while it moves between set spots, until the scene asks to end.
void mstory1_PlayerStep1Dk(omObjData *obj) {
    static const Vec mstory1_PlayerTurn1Dk = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn5Dk = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory1_PlayerTurn6Dk = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory1_PlayerTurn7Dk = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory1_PlayerGoal3Dk = { 146.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal5Dk = { 730.0f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal4Dk = { 196.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal1Dk = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory1_PlayerGoal2Dk = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory1_PlayerTurn3Dk = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory1_PlayerTurn4Dk = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn2Dk = { 0.0f, -26.565f, 0.0f };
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
    while (!(mstory1_CastDk[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastDk[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelDk, 4, 4);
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
    mstory1_StampCardStart(2);
    while (mstory1_StampCardDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A33 : 0x5B25);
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
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn1Dk, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Dk[0]);
    mstory1_MotionEndWait(model);
    voice = CharFXPlay(0x262, GwStory.chr);
    HuPrcSleep(30);
    star = mstory1_CastDk[6].obj;
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn2Dk, 3);
    mstory1_ObjMoveTo(star, (Vec *)&mstory1_PlayerGoal1Dk, 5);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn3Dk, 3);
    mstory1_CastDk[1].func = (void (*)(void))mstory1_TumbleStep3Dk;
    HuAudFXPlay(0x219);
    HuAudFXStop(voice);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Dk[1]);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn4Dk, 3);
    mstory1_ObjMoveToEx(star, (Vec *)&mstory1_PlayerGoal2Dk, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn5Dk, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Dk[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A34 : 0x5B26);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastDk[6].func = (void (*)(void))mstory1_StarStep1Dk;
    mstory1_CastDk[1].func = (void (*)(void))mstory1_TumbleStep2Dk;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_CastDk[3].func = (void (*)(void))mstory1_BowserStep1Dk;
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn6Dk, 20);
    mstory1_VoiceStartDk(0, 0x1F);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_PlayerGoal3Dk, 20);
    mstory1_VoiceStopDk(0);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn7Dk, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastDk[3].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_VoiceStartDk(0, 0x1F);
    mstory1_ObjMoveToEx(obj, (Vec *)&mstory1_PlayerGoal4Dk, 10, 0);
    mstory1_VoiceStopDk(0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn6Dk, 10);
    mstory1_VoiceStartDk(0, 0x1F);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_PlayerGoal5Dk, 30);
    mstory1_VoiceStopDk(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastDk[0].func = mstory1_IdleStepDk;
}

// The player's character plays one motion to the end, waits, then goes back to standing.
void mstory1_PlayerStep2Dk(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_PlayerStepFuncDk = mstory1_IdleStepDk;
}

// The player's character turns to a set angle.
void mstory1_PlayerStep3Dk(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn8Dk, 10);
    mstory1_PlayerStepFuncDk = mstory1_IdleStepDk;
}

// The player's character turns to a second set angle.
void mstory1_PlayerStep4Dk(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn9Dk, 10);
    mstory1_PlayerStepFuncDk = mstory1_IdleStepDk;
}

const Vec mstory1_PlayerTurn8Dk = { 0.0f, 150.0f, 0.0f };

const Vec mstory1_PlayerTurn9Dk = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_TumbleScriptDk;
extern Vec mstory1_TumblePosDk;
extern const Vec mstory1_TumbleStartPosDk;
extern s32 mstory1_TumbleMotionDk[3];
extern s16 mstory1_TumbleFaceAnimDk;
extern MotionLinkWork *HmfAnimTbl;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleDk(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcDk(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptDk.obj = obj;
    mstory1_TumbleScriptDk.flags = 0;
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
    mstory1_TumblePosDk = mstory1_TumbleStartPosDk;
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
    mstory1_TumbleScriptDk.func = mstory1_IdleStepDk;
    while (TRUE) {
        mstory1_TumbleScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Tumble.
void mstory1_TumbleIdleDk(void) {
}

const Vec mstory1_TumbleTurn7Dk = { -5.0f, 300.0f, 0.0f };

extern const Vec mstory1_TumbleTurn7Dk;
extern const Vec mstory1_TumbleTurn3Dk;
extern const Vec mstory1_TumbleTurn5Dk;
extern const Vec mstory1_TumbleTurn2Dk;
extern const Vec mstory1_TumbleTurn9Dk;
extern const Vec mstory1_TumbleTurn8Dk;
extern const Vec mstory1_TumbleGoal2Dk;
extern const Vec mstory1_TumbleGoal1Dk;
extern const Vec mstory1_TumbleTurn4Dk;
extern const Vec mstory1_TumbleTurn6Dk;
extern s16 mstory1_TumbleFaceAnim2Dk;
void mstory1_ModelFaceSet(s16 model, s16 faceLink, s16 motion);
void mstory1_PlayerStep2Dk();
void mstory1_PlayerStep3Dk();
void mstory1_PlayerStep1Dk();
void mstory1_StarStep2Dk();
void mstory1_StampStep1Dk();
const Vec mstory1_TumbleTurn1Dk = { 10.0f, 378.9f, 0.0f };

// Tumble moves to two spots and speaks, starting the steps of the player's character and the
// Millennium Star as he goes. The lines differ when the player is the usual rival.
void mstory1_TumbleStep1Dk(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep2Dk;
    mstory1_CastDk[6].func = (void (*)(void))mstory1_StarStep2Dk;
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_TumbleTurn1Dk, 30);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal1Dk, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn2Dk, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal2Dk, 15);
    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep3Dk;
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn3Dk, 10);
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnim2Dk);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A31 : 0x5B23);
    mstory1_MesWinHide();
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnimDk);
    mstory1_ObjRotToXYZ(mstory1_CastDk[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory1_ObjRotTo(mstory1_CastDk[6].obj, &mstory1_TumbleTurn4Dk, 10);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn5Dk, 20);
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A32 : 0x5B24);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastDk[6].obj->model[1], HmfModelData[mstory1_CastDk[6].obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastDk[6].obj, &mstory1_TumbleTurn6Dk, 10);
    mstory1_CastDk[7].func = (void (*)(void))mstory1_StampStep1Dk;
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn7Dk, 20);
    Hu3DMotionShiftSet(mstory1_CastDk[0].obj->model[1], HmfModelData[mstory1_CastDk[0].obj->motion[10]].motionNo, 0, 10, 2);
    while (!(mstory1_CastDk[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastDk[0].func = (void (*)(void))mstory1_PlayerStep1Dk;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn8Dk, 50);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn9Dk, 40);
    mstory1_CastDk[1].func = (void (*)(void))mstory1_IdleStepDk;
}

extern const Vec mstory1_TumbleGoal3Dk;
extern const Vec mstory1_TumbleGoal4Dk;
extern const Vec mstory1_TumbleTurn10Dk;
extern const Vec mstory1_TumbleTurn11Dk;

// Tumble moves aside, waits for Bowser's signal, moves on to another spot and is hidden.
void mstory1_TumbleStep2Dk(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn10Dk, 20);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal3Dk, 20);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn11Dk, 10);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn10Dk, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal4Dk, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastDk[1].func = mstory1_IdleStepDk;
}

// Tumble hops once on the spot and changes face.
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkDk, mstory1_TumbleFaceAnim4Dk);
    mstory1_TumbleStepFuncDk = mstory1_IdleStepDk;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_RivalScriptDk;
extern Vec mstory1_RivalPosDk;
extern const Vec mstory1_RivalStartPosDk;
void mstory1_RivalIdleDk();
void mstory1_RivalStep1Dk();

// Process: create the rival and run its steps.
void mstory1_RivalProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptDk.obj = obj;
    mstory1_RivalScriptDk.flags = 0;
    if (mstory1_IsPlayerChr(5) == 0) {
        obj->model[1] = ModelRead3(0x600A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
        MotionRead(obj, 0, 0x60000);
        MotionRead(obj, 1, 0x1D006C);
        MotionRead(obj, 2, 0x1D006D);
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
    mstory1_RivalPosDk = mstory1_RivalStartPosDk;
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

const Vec mstory1_TumbleTurn3Dk = { 20.0f, 320.0f, 0.0f };
const Vec mstory1_UnusedVec1Dk = { 0.0f, 450.0f, 0.0f };

const Vec mstory1_TumbleTurn5Dk = { 0.0f, 225.0f, 0.0f };

const Vec mstory1_TumbleTurn2Dk = { 0.0f, 134.2f, 0.0f };

const Vec mstory1_TumbleTurn9Dk = { 0.0f, 320.0f, 0.0f };

const Vec mstory1_TumbleTurn8Dk = { -30.0f, 260.0f, 0.0f };

const Vec mstory1_TumbleGoal2Dk = { 238.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal1Dk = { 88.0f, 100.0f, 360.0f };

const Vec mstory1_TumbleTurn4Dk = { 30.0f, -20.0f, 0.0f };

const Vec mstory1_TumbleTurn6Dk = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_TumbleGoal3Dk = { 384.66666f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal4Dk = { 918.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleTurn10Dk = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_TumbleTurn11Dk = { 0.0f, 270.0f, 0.0f };

const Vec mstory1_RivalGoal1Dk = { 200.0f, 0.0f, 1200.0f };
extern void (*mstory1_RivalStepFuncDk)(void);
void mstory1_TumbleStep1Dk();

// The rival makes a sound, lets Tumble start, then walks off and is hidden. Luigi's voice is used when
// the player is this rival's character.
void mstory1_RivalStep1Dk(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(5) == 0) {
        CharFXPlay(0x26B, 5);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory1_TumbleStepFuncDk = mstory1_TumbleStep1Dk;
    HuPrcSleep(70);
    if (mstory1_IsPlayerChr(5) == 0) {
        CharFXPlay(0x286, 5);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    mstory1_VoiceStartDk(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_RivalGoal1Dk, 40);
    mstory1_VoiceStopDk(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_RivalStepFuncDk = mstory1_IdleStepDk;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BowserScriptDk;
extern Vec mstory1_BowserPosDk;
extern const Vec mstory1_BowserStartPosDk;
void mstory1_BowserIdleDk();

// Process: create Bowser and run its steps.
void mstory1_BowserProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptDk.obj = obj;
    mstory1_BowserScriptDk.flags = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelDk);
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
    mstory1_BowserPosDk = mstory1_BowserStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_BowserPosDk.x, mstory1_BowserPosDk.y, mstory1_BowserPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BowserPosDk.x, -5.0f, mstory1_BowserPosDk.z);
    omPrcSetDestructor(0, mstory1_BowserIdleDk);
    mstory1_BowserScriptDk.func = mstory1_IdleStepDk;
    while (1) {
        mstory1_BowserScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Bowser.
void mstory1_BowserIdleDk(void) {
}

extern const Vec mstory1_BowserGoal1Dk;
extern const Vec mstory1_BowserGoal2Dk;
extern const Vec mstory1_BowserTurn1Dk;
extern const Vec mstory1_BowserTurn2Dk;
void mstory1_BabyBowserStep1Dk(omObjData *obj);
void mstory1_BabyBowserCopyStep1Dk(omObjData *obj);

// Bowser appears and speaks, comes forward, calls in Baby Bowser and the copy of Baby Bowser, and
// talks with them.
void mstory1_BowserStep1Dk(omObjData *obj) {
    u16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A35 : 0x5B27);
    mstory1_MesWinHide();
    mstory1_CastDk[3].flags |= 2;
    mstory1_ObjMoveTo(obj, &mstory1_BowserGoal1Dk, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A36 : 0x5B28);
    mstory1_MesWinHide();
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Dk, 20);
    mstory1_CastDk[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn2Dk, 10);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Dk, 10);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn2Dk, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuAudFXPlay(0x29D);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(5) == 0 ? 0x5A37 : 0x5B29);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &mstory1_BowserGoal2Dk, 50);
    mstory1_CastDk[4].func = mstory1_BabyBowserStep1Dk;
    mstory1_CastDk[5].func = mstory1_BabyBowserCopyStep1Dk;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_CastDk[3].func = mstory1_IdleStepDk;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BabyBowserScriptDk;
extern Vec mstory1_BabyBowserPosDk;
extern const Vec mstory1_BabyBowserStartPosDk;
void mstory1_BabyBowserIdleDk();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptDk.obj = obj;
    mstory1_BabyBowserScriptDk.flags = 0;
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
    mstory1_BabyBowserPosDk = mstory1_BabyBowserStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserPosDk.x, mstory1_BabyBowserPosDk.y, mstory1_BabyBowserPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserPosDk.x, -5.0f, mstory1_BabyBowserPosDk.z);
    omPrcSetDestructor(0, mstory1_BabyBowserIdleDk);
    mstory1_BabyBowserScriptDk.func = mstory1_IdleStepDk;
    while (1) {
        mstory1_BabyBowserScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for Baby Bowser.
void mstory1_BabyBowserIdleDk(void) {
}

const Vec mstory1_BowserGoal1Dk = { -150.0f, 0.0f, 480.0f };

const Vec mstory1_BowserGoal2Dk = { 650.0f, 0.0f, 480.0f };

const Vec mstory1_BowserTurn1Dk = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BowserTurn2Dk = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec2Dk = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BabyBowserGoal1Dk = { 100.0f, 0.0f, 300.0f };

extern const Vec mstory1_BabyBowserGoal1Dk;
extern const Vec mstory1_BabyBowserTurn2Dk;
extern const Vec mstory1_BabyBowserTurn3Dk;
extern const Vec mstory1_BabyBowserTurn1Dk;
void mstory1_ExitRequest(void);

// Baby Bowser appears, hops, looks from side to side and speaks his part of the talk with Bowser.
void mstory1_BabyBowserStep1Dk(omObjData *obj) {
    static const Vec mstory1_BabyBowserGoal2Dk = { 900.0f, 0.0f, 300.0f };
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserGoal1Dk, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn1Dk, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn2Dk, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(30);
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn3Dk, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_BabyBowserGoal2Dk, 20);
    mstory1_ExitRequest();
    mstory1_CastDk[4].func = mstory1_IdleStepDk;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} mstory1_BabyBowserCopyScriptDk;
extern Vec mstory1_BabyBowserCopyPosDk;
extern const Vec mstory1_BabyBowserCopyStartPosDk;
void mstory1_BabyBowserCopyIdleDk();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcDk(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptDk.obj = obj;
    mstory1_BabyBowserCopyScriptDk.flags = 0;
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
    mstory1_BabyBowserCopyPosDk = mstory1_BabyBowserCopyStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosDk.x, mstory1_BabyBowserCopyPosDk.y, mstory1_BabyBowserCopyPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosDk.x, -5.0f, mstory1_BabyBowserCopyPosDk.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleDk);
    mstory1_BabyBowserCopyScriptDk.func = mstory1_IdleStepDk;
    while (1) {
        mstory1_BabyBowserCopyScriptDk.func(obj);
        HuPrcVSleep();
    }
}

const Vec mstory1_BabyBowserTurn2Dk = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserTurn3Dk = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_BabyBowserTurn1Dk = { 0.0f, -90.0f, 0.0f };

extern const Vec mstory1_BabyBowserCopyTurn2Dk;
extern const Vec mstory1_BabyBowserCopyTurn1Dk;

// The copy of Baby Bowser appears and makes the same moves as Baby Bowser, then speaks its own
// lines.
void mstory1_BabyBowserCopyStep1Dk(omObjData *obj) {
    static const Vec mstory1_BabyBowserCopyGoal1Dk = { -100.0f, 0.0f, 300.0f };
    static const Vec mstory1_BabyBowserCopyGoal2Dk = { 700.0f, 0.0f, 300.0f };
    omObjData *other;
    s16 model;

    other = mstory1_CastDk[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_BabyBowserCopyGoal1Dk, 30);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Dk, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn2Dk, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(30);
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Dk, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_BabyBowserCopyGoal2Dk, 20);
    mstory1_CastDk[5].func = mstory1_IdleStepDk;
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleDk(void) {
}

extern Vec mstory1_StarPosDk;
extern const Vec mstory1_StarStartPosDk;
void mstory1_StarIdleDk();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcDk(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptDk.obj = obj;
    mstory1_StarScriptDk.flags = 0;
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
    mstory1_StarPosDk = mstory1_StarStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosDk.x, mstory1_StarPosDk.y, mstory1_StarPosDk.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosDk.x, -5.0f, mstory1_StarPosDk.z);
    omPrcSetDestructor(0, mstory1_StarIdleDk);
    mstory1_StarScriptDk.func = mstory1_IdleStepDk;
    mstory1_StarFloatFDk = 1;
    while (1) {
        mstory1_StarScriptDk.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleDk(void) {
}

const Vec mstory1_BabyBowserCopyTurn2Dk = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn1Dk = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec3Dk = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_StarGoal1Dk = { 166.66666f, 0.0f, 150.0f };

extern const Vec mstory1_StarGoal1Dk;
extern const Vec mstory1_StarGoal2Dk;
extern const Vec mstory1_StarTurn1Dk;
extern const Vec mstory1_StarTurn2Dk;

// The Millennium Star moves aside, shifts again at two of Bowser's signals, then moves away and is
// hidden.
void mstory1_StarStep1Dk(omObjData *obj) {
    static const Vec mstory1_StarGoal3Dk = { 700.0f, 0.0f, 150.0f };

    mstory1_ObjRotTo(obj, &mstory1_StarTurn1Dk, 20);
    mstory1_ObjMoveTo(obj, &mstory1_StarGoal1Dk, 20);
    mstory1_ObjRotTo(obj, &mstory1_StarTurn2Dk, 10);
    while (!(mstory1_CastDk[3].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(50);
    mstory1_ObjMoveToEx(obj, &mstory1_StarGoal2Dk, 10, 0);
    while (!(mstory1_CastDk[3].flags & 1)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_ObjRotTo(obj, &mstory1_StarTurn1Dk, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_StarGoal3Dk, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastDk[6].func = mstory1_IdleStepDk;
}

// The Millennium Star turns to a new angle.
void mstory1_StarStep2Dk(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_StarTurn3Dk, 20);
    mstory1_StarStepFuncDk = mstory1_IdleStepDk;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatDk(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatFDk != 0) {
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
    s32 flags;
    s32 voiceOn;
} mstory1_StampScriptDk;
extern Vec mstory1_StampPosDk;
extern const Vec mstory1_StampStartPosDk;
extern const s32 mstory1_StampFilesDk[];
void mstory1_StampIdleDk();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcDk(void) {
    omObjData *obj;
    s16 sparkle;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptDk.obj = obj;
    mstory1_StampScriptDk.flags = 0;
    obj->model[1] = ModelRead3(mstory1_StampFilesDk[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosDk = mstory1_StampStartPosDk;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosDk.x, mstory1_StampPosDk.y, mstory1_StampPosDk.z);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_SparkleModelDk = sparkle;
    HuParticleEmitterParamSet(sparkle, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_SparkleModelDk, 60.0f);
    HuParticleFlagSet(mstory1_SparkleModelDk, 1, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelDk, 4, 4);
    omPrcSetDestructor(0, mstory1_StampIdleDk);
    mstory1_StampScriptDk.func = mstory1_IdleStepDk;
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
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot;
extern Vec mstory1_StampPathInDk[];
extern Vec mstory1_StampPathSpinDk[];
// The new stamp appears and flies along a first path with sparkles following it, then spins
// along a second path and vanishes.
void mstory1_StampStep1Dk(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *star;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateDk(mstory1_StampPathInDk, 0);
    path[1] = (SplinePath *)mstory1_PathCreateDk(mstory1_StampPathSpinDk, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelDk, 4, 0);
    HuParticleFlagSet(mstory1_SparkleModelDk, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalDk(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_SparkleModelDk, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    star = mstory1_StarScriptDk.obj;
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptDk)[1].flags |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[0]].motionNo, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalDk(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_SparkleModelDk, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelDk, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeDk((UnkBufferHeader *)path[0]);
    mstory1_PathFreeDk((UnkBufferHeader *)path[1]);
    mstory1_StampScriptDk.flags = 1;
    mstory1_StampScriptDk.func = mstory1_IdleStepDk;
}

// Turn one character toward another. Unused.
void mstory1_ObjFaceDk(omObjData *obj, omObjData *target) {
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

const Vec mstory1_StarGoal2Dk = { 216.66666f, 0.0f, 150.0f };

const Vec mstory1_StarTurn1Dk = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_StarTurn2Dk = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_StarTurn3Dk = { 0.0f, 10.0f, 0.0f };
const u32 mstory1_EarlierStampFilesDk[] = { 0x1d0003, 0x1d0004 };

const s32 mstory1_StampFilesDk[] = { 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start the repeated voice of a character (cast 0 is the player, 2 the rival).
void mstory1_VoiceStartDk(s32 idx, s32 se) {
    if (mstory1_CastDk[idx].voiceOn == 0) {
        mstory1_CastDk[idx].voiceOn = 1;
        mstory1_CastDk[idx].voiceSe = se;
        switch (idx) {
            case 0:
                mstory1_CastDk[idx].voiceHandle = CharFXPlay(se, GwStory.chr);
                break;
            case 2:
                if (mstory1_IsPlayerChr(5) == 0) {
                    mstory1_CastDk[idx].voiceHandle = CharFXPlay(se, 5);
                } else {
                    mstory1_CastDk[idx].voiceHandle = CharFXPlay(se, 1);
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
extern StorySound mstory1_VoiceDk[];

// Stop a character voice.
void mstory1_VoiceStopDk(s32 index) {
    if (mstory1_VoiceDk[index].voiceOn == 1) {
        mstory1_VoiceDk[index].voiceOn = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceDk[index].voiceHandle);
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
void mstory1_VoiceProcDk(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastDk[i].voiceOn == 1 && HmfModelData[mstory1_CastDk[i].obj->model[1]].motionTime == 0.0f) {
                se = mstory1_CastDk[i].voiceSe;
                switch (i) {
                    case 0:
                        mstory1_CastDk[i].voiceHandle = CharFXPlay(se, GwStory.chr);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(5) == 0) {
                            mstory1_CastDk[i].voiceHandle = CharFXPlay(se, 5);
                        } else {
                            mstory1_CastDk[i].voiceHandle = CharFXPlay(se, 1);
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
