#include "common.h"
#include "mstory1.h"
u8 HuSprAnimDataLoad(s32);
extern s32 mstory1_PlayerOrder[];
extern s32 mstory1_SeenF;
extern s32 mstory1_PadNo;
void mstory1_CameraApply();
void mstory1_MainUpdate(omObjData *);
void mstory1_ExitWatch();
void mstory1_SceneryCreate();
void mstory1_SceneWario(void);
void mstory1_SceneYoshi(void);
void mstory1_SceneDk(void);
void mstory1_OvlEntry(void);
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
extern s16 mstory1_TumbleFaceAnimWario;
extern s16 mstory1_TumbleFaceAnim2Wario;
void mstory1_TumbleStep1Wario();
f32 HuCurveInterp(f32 *, f32 *, f32);
extern s32 mstory1_StampCardDoneF;
extern s32 mstory1_SceneState;
extern s16 mstory1_MesWin;
extern s16 mstory1_DoorModel;
extern u16 mstory1_CourtyardSpr;
void mstory1_ObjMoveToEx(omObjData *, Vec *, s32, s32);
void mstory1_ObjMoveToBEx(omObjData *, Vec *, s32, s32);
void mstory1_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory1_StampCardStamp;
void mstory1_StampCardProc(void);
extern const Vec mstory1_PlayerTurn7Wario;
extern void (*mstory1_PlayerStepFuncWario)(void);
void mstory1_IdleStepWario(void);
extern const Vec mstory1_PlayerTurn8Wario;
extern void (*mstory1_PlayerStepFuncWario)(void);
extern const Vec mstory1_StarTurn2Wario;
extern void (*mstory1_StarStepFuncWario)(void);
extern const Vec mstory1_TumbleGoal3Wario;
extern const Vec mstory1_TumbleTurn10Wario;
extern void (*mstory1_TumbleStepFuncWario)(void);
extern MotionLinkWork *HmfAnimTbl;
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
s32 mstory1_MotionEndCheck(s16 model);
extern s16 mstory1_TumbleFaceLinkWario;
extern s16 mstory1_TumbleFaceAnim4Wario;
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void espAttrSet(u16, u16);
extern s32 mstory1_StarFloatFWario;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_StarScriptWario;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory1_CameraPos;
extern Vec mstory1_CameraTarget;
extern Vec mstory1_CameraUp;
extern s8 mstory1_ExitStartedF;
void SLSaveCommon(s32);
void mstory1_MainUpdate(omObjData *obj);
void mstory1_ExitWatch(omObjData *obj);
void mstory1_SceneryCreate(void);
void mstory1_SceneryHide(void);
void mstory1_SceneryShow(void);
void mstory1_CameraApply(void);
void mstory1_ExitRequest(void);
void mstory1_StampCardStart(s32 place);
extern s32 mstory1_StampPictureFiles[];
extern s16 mstory1_StampPicturePos[][2];
extern s16 mstory1_StampCardSpr[];
extern s16 mstory1_StampCardMarkSpr[];
extern s16 mstory1_StampCardFadeSpr;
void mstory1_EmptyProcA(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
s32 mstory1_StampCardDoneGet(void);
void mstory1_EmptyProcB(void);
void mstory1_ModelFaceSet(s16 model, s16 faceLink, s16 motion);
void mstory1_MesWinShow(void);
void mstory1_MesWinHide(void);
void mstory1_MesSay(s32 mesNo);
void mstory1_MesStart(s32 mesNum);
void mstory1_MesWait(void);
s32 mstory1_IsPlayerChr(s32 chr);
void mstory1_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames);
void mstory1_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjMoveToB(omObjData *obj, Vec *goal, s32 frames);
void mstory1_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn);
void mstory1_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory1_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn);
void mstory1_ObjMoveToBXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory1_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn);
void mstory1_ObjRotTo(omObjData *obj, Vec *rot, s32 frames);
void mstory1_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames);
void mstory1_MotionEndWait(s16 model);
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
void mstory1_PathFreeWario(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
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
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory1Cast; // sizeof 0x18
extern MStory1Cast mstory1_CastWario[];
extern s32 CharModelFileTbl[][6];
extern const s32 mstory1_PlayerMotion5FilesWario[];
extern const s32 mstory1_PlayerMotion6FilesWario[];
extern const s32 mstory1_PlayerMotion7FilesWario[];
extern const s32 mstory1_PlayerMotion9FilesWario[];
extern s16 mstory1_PlayerFaceWario[4];
extern Vec mstory1_PlayerPosWario;
extern const Vec mstory1_PlayerStartPosWario;
void mstory1_PlayerIdleWario(void);
// Process: create the player's character and run its steps.
void mstory1_PlayerProcWario(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory1_CastWario[0].obj = obj;
    mstory1_CastWario[0].flags = 0;
    mstory1_CastWario[0].voiceOn = 0;
    chr = GwStory.chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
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
    MotionRead(obj, 5, mstory1_PlayerMotion5FilesWario[chr]);
    MotionRead(obj, 6, mstory1_PlayerMotion6FilesWario[chr]);
    MotionRead(obj, 7, mstory1_PlayerMotion7FilesWario[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory1_PlayerMotion9FilesWario[chr]);
    MotionRead(obj, 10, HuCharDataIdGet(chr, 0x9B));
    mstory1_PlayerFaceWario[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory1_PlayerFaceWario[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory1_PlayerFaceWario[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory1_PlayerFaceWario[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceWario[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory1_PlayerPosWario = mstory1_PlayerStartPosWario;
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

const Vec mstory1_PlayerStartPosWario = { -120.0f, 0.0f, 480.0f };

const Vec mstory1_TumbleStartPosWario = { 38.0f, 100.0f, 214.0f };

const Vec mstory1_RivalStartPosWario = { 150.0f, 0.0f, 384.0f };

const Vec mstory1_BowserStartPosWario = { -800.0f, 0.0f, 480.0f };

const Vec mstory1_BabyBowserStartPosWario = { -700.0f, 0.0f, 300.0f };

const Vec mstory1_BabyBowserCopyStartPosWario = { -800.0f, 0.0f, 300.0f };

const Vec mstory1_StarStartPosWario = { 0.0f, 200.0f, 150.0f };

const Vec mstory1_StampStartPosWario = { 0.0f, 200.0f, 100.0f };

const s32 mstory1_PlayerMotion5FilesWario[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory1_PlayerMotion6FilesWario[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory1_PlayerMotion7FilesWario[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory1_PlayerMotion9FilesWario[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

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
void mstory1_TumbleStep3Wario(omObjData *obj);
void mstory1_TumbleStep2Wario(omObjData *obj);
void mstory1_StarStep1Wario(omObjData *obj);
void mstory1_BowserStep1Wario(omObjData *obj);
void mstory1_VoiceStartWario(s32, s32);
void mstory1_VoiceStopWario(s32);
extern s16 mstory1_SparkleModelWario;
// mstory1_PlayerFaceWario from its third entry on.
extern s16 mstory1_PlayerFaceFrom2Wario[];

// The long middle of the scene, led by the player's character: it takes out the item in its hand
// and carries on the conversation while it moves between set spots, until the scene asks to end.
void mstory1_PlayerStep1Wario(omObjData *obj) {
    static const Vec mstory1_PlayerTurn1Wario = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn5Wario = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory1_PlayerTurn6Wario = { 0.0f, 90.0f, 0.0f };
    static const Vec mstory1_UnusedVec1Wario = { 0.0f, -90.0f, 0.0f };
    static const Vec mstory1_UnusedVec2Wario = { 146.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal3Wario = { 730.0f, 0.0f, 480.0f };
    static const Vec mstory1_UnusedVec3Wario = { 196.66666f, 0.0f, 480.0f };
    static const Vec mstory1_PlayerGoal1Wario = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory1_PlayerGoal2Wario = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory1_PlayerTurn3Wario = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory1_PlayerTurn4Wario = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory1_PlayerTurn2Wario = { 0.0f, -26.565f, 0.0f };
    omObjData *star;
    s16 model;
    s32 voice;
    MStory1Part *part;
    s32 i;
    f32 scale;
    f32 frame;

    model = obj->model[1];
    HuPrcSleep(70);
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
    while (!(mstory1_CastWario[7].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory1_CastWario[7].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelWario, 4, 4);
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
    mstory1_StampCardStart(0);
    while (mstory1_StampCardDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A16 : 0x5B06);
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
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn1Wario, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Wario[0]);
    mstory1_MotionEndWait(model);
    voice = CharFXPlay(0x262, GwStory.chr);
    HuPrcSleep(30);
    star = mstory1_CastWario[6].obj;
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn2Wario, 3);
    mstory1_ObjMoveTo(star, (Vec *)&mstory1_PlayerGoal1Wario, 5);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn3Wario, 3);
    mstory1_CastWario[1].func = (void (*)(void))mstory1_TumbleStep3Wario;
    HuAudFXPlay(0x219);
    HuAudFXStop(voice);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Wario[1]);
    mstory1_ObjRotTo(star, (Vec *)&mstory1_PlayerTurn4Wario, 3);
    mstory1_ObjMoveToEx(star, (Vec *)&mstory1_PlayerGoal2Wario, 10, 0);
    mstory1_MotionEndWait(model);
    HuAudSeqPlay(0x26);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn5Wario, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.chr, mstory1_PlayerFaceFrom2Wario[-2]);
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_MesSay(0x5A17);
        mstory1_MesSay(0x5A18);
    } else {
        mstory1_MesSay(0x5B07);
        mstory1_MesSay(0x5B08);
    }
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    mstory1_CastWario[6].func = (void (*)(void))mstory1_StarStep1Wario;
    mstory1_CastWario[1].func = (void (*)(void))mstory1_TumbleStep2Wario;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_CastWario[3].func = (void (*)(void))mstory1_BowserStep1Wario;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 2);
    mstory1_VoiceStartWario(0, 0x1F);
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_PlayerTurn6Wario, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_PlayerGoal3Wario, 50);
    mstory1_VoiceStopWario(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWario[0].func = mstory1_IdleStepWario;
}

// The player's character plays one motion to the end, waits, then goes back to standing.
void mstory1_PlayerStep2Wario(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

// The player's character turns to a set angle.
void mstory1_PlayerStep3Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn7Wario, 10);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

// The player's character turns to a second set angle.
void mstory1_PlayerStep4Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_PlayerTurn8Wario, 10);
    mstory1_PlayerStepFuncWario = mstory1_IdleStepWario;
}

const Vec mstory1_PlayerTurn7Wario = { 0.0f, 150.0f, 0.0f };

const Vec mstory1_PlayerTurn8Wario = { 0.0f, 162.4f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_TumbleScriptWario;
extern Vec mstory1_TumblePosWario;
extern const Vec mstory1_TumbleStartPosWario;
extern s32 mstory1_TumbleMotionWario[3];
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory1_TumbleIdleWario(void);
// Process: create Tumble and run its steps.
void mstory1_TumbleProcWario(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_TumbleScriptWario.obj = obj;
    mstory1_TumbleScriptWario.flags = 0;
    mstory1_TumbleScriptWario.voiceOn = 0;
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
    mstory1_TumblePosWario = mstory1_TumbleStartPosWario;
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

const Vec mstory1_TumbleTurn7Wario = { -5.0f, 300.0f, 0.0f };

extern const Vec mstory1_TumbleTurn7Wario;
extern const Vec mstory1_TumbleTurn3Wario;
extern const Vec mstory1_TumbleTurn4Wario;
extern const Vec mstory1_TumbleTurn2Wario;
extern const Vec mstory1_TumbleTurn9Wario;
extern const Vec mstory1_TumbleTurn8Wario;
extern const Vec mstory1_TumbleGoal2Wario;
extern const Vec mstory1_TumbleGoal1Wario;
extern const Vec mstory1_TumbleTurn5Wario;
extern const Vec mstory1_TumbleTurn6Wario;
void mstory1_StarStep2Wario();
void mstory1_StampStep1Wario();

// Tumble moves to two spots and speaks, starting the steps of the player's character and the
// Millennium Star as he goes. The lines differ when the player is the usual rival.
void mstory1_TumbleStep1Wario(omObjData *obj) {
    static const Vec mstory1_TumbleTurn1Wario = { 10.0f, 378.9f, 0.0f };

    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep2Wario;
    mstory1_CastWario[6].func = (void (*)(void))mstory1_StarStep2Wario;
    mstory1_ObjRotTo(obj, (Vec *)&mstory1_TumbleTurn1Wario, 30);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal1Wario, 20);
    HuPrcSleep(30);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn2Wario, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal2Wario, 15);
    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep3Wario;
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_ObjRotToXYZ(mstory1_CastWario[0].obj, 0.0f, 162.4744f, 0.0f, 10);
        mstory1_ObjRotTo(obj, &mstory1_TumbleTurn3Wario, 15);
        HuPrcSleep(20);
        mstory1_ObjRotTo(obj, &mstory1_TumbleTurn4Wario, 10);
        mstory1_ObjRotTo(mstory1_CastWario[6].obj, &mstory1_TumbleTurn5Wario, 10);
    } else {
        mstory1_ObjRotTo(obj, &mstory1_TumbleTurn3Wario, 10);
        mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnim2Wario);
        mstory1_MesWinShow();
        mstory1_MesSay(0x5B04);
        mstory1_MesWinHide();
        mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnimWario);
        mstory1_ObjRotToXYZ(mstory1_CastWario[0].obj, 0.0f, 162.4744f, 0.0f, 10);
        mstory1_ObjRotTo(mstory1_CastWario[6].obj, &mstory1_TumbleTurn5Wario, 10);
        mstory1_ObjRotTo(obj, &mstory1_TumbleTurn4Wario, 20);
    }
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A15 : 0x5B05);
    mstory1_MesWinHide();
    Hu3DMotionShiftSet(mstory1_CastWario[6].obj->model[1], HmfModelData[mstory1_CastWario[6].obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(mstory1_CastWario[6].obj, &mstory1_TumbleTurn6Wario, 10);
    mstory1_CastWario[7].func = (void (*)(void))mstory1_StampStep1Wario;
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn7Wario, 20);
    Hu3DMotionShiftSet(mstory1_CastWario[0].obj->model[1], HmfModelData[mstory1_CastWario[0].obj->motion[10]].motionNo, 0, 10, 2);
    while (!(mstory1_CastWario[7].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_CastWario[0].func = (void (*)(void))mstory1_PlayerStep1Wario;
    HuPrcSleep(40);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn8Wario, 50);
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn9Wario, 40);
    mstory1_CastWario[1].func = mstory1_IdleStepWario;
}

// Tumble turns, moves away and is hidden.
void mstory1_TumbleStep2Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_TumbleTurn10Wario, 10);
    mstory1_ObjMoveTo(obj, &mstory1_TumbleGoal3Wario, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_TumbleStepFuncWario = mstory1_IdleStepWario;
}

// Tumble hops once on the spot and changes face.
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
    mstory1_ModelFaceSet(obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnim4Wario);
    mstory1_TumbleStepFuncWario = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_RivalScriptWario;
extern Vec mstory1_RivalPosWario;
extern const Vec mstory1_RivalStartPosWario;
void mstory1_RivalIdleWario();
void mstory1_RivalStep1Wario();

// Process: create the rival and run its steps.
void mstory1_RivalProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_RivalScriptWario.obj = obj;
    mstory1_RivalScriptWario.flags = 0;
    mstory1_RivalScriptWario.voiceOn = 0;
    if (mstory1_IsPlayerChr(4) == 0) {
        obj->model[1] = ModelRead3(0x500A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory1_StageModelWario);
        MotionRead(obj, 0, 0x50000);
        MotionRead(obj, 1, 0x1D0063);
        MotionRead(obj, 2, 0x1D0064);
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
    mstory1_RivalPosWario = mstory1_RivalStartPosWario;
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

const Vec mstory1_TumbleTurn3Wario = { 20.0f, 320.0f, 0.0f };
const Vec mstory1_UnusedVec4Wario = { 0.0f, 450.0f, 0.0f };

const Vec mstory1_TumbleTurn4Wario = { 0.0f, 225.0f, 0.0f };

const Vec mstory1_TumbleTurn2Wario = { 0.0f, 134.2f, 0.0f };

const Vec mstory1_TumbleTurn9Wario = { 0.0f, 320.0f, 0.0f };

const Vec mstory1_TumbleTurn8Wario = { -30.0f, 260.0f, 0.0f };

const Vec mstory1_TumbleGoal2Wario = { 238.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal1Wario = { 88.0f, 100.0f, 360.0f };

const Vec mstory1_TumbleTurn5Wario = { 30.0f, -20.0f, 0.0f };

const Vec mstory1_TumbleTurn6Wario = { 0.0f, 0.0f, 0.0f };
const Vec mstory1_UnusedVec5Wario = { 384.66666f, 100.0f, 214.0f };

const Vec mstory1_TumbleGoal3Wario = { 918.0f, 100.0f, 214.0f };

const Vec mstory1_TumbleTurn10Wario = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec6Wario = { 0.0f, 270.0f, 0.0f };

// The rival speaks one message, lets Tumble start, then walks off and is hidden. When the player is
// this rival's character, Luigi's voice is used and the message is left out.
void mstory1_RivalStep1Wario(omObjData *obj) {
    static const Vec mstory1_RivalGoal1Wario = { 200.0f, 0.0f, 1200.0f };

    HuPrcSleep(10);
    if (mstory1_IsPlayerChr(4) == 0) {
        CharFXPlay(0x26B, 4);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    if (mstory1_IsPlayerChr(4) == 0) {
        mstory1_ModelFaceSet(mstory1_CastWario[1].obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnim2Wario);
        mstory1_MesWinShow();
        mstory1_MesSay(0x5A14);
        mstory1_MesWinHide();
        mstory1_ModelFaceSet(mstory1_CastWario[1].obj->model[1], mstory1_TumbleFaceLinkWario, mstory1_TumbleFaceAnimWario);
    }
    mstory1_CastWario[1].func = mstory1_TumbleStep1Wario;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    if (mstory1_IsPlayerChr(4) == 0) {
        CharFXPlay(0x286, 4);
    } else {
        CharFXPlay(0x286, 1);
    }
    mstory1_VoiceStartWario(2, 40);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_RivalGoal1Wario, 40);
    mstory1_VoiceStopWario(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_CastWario[2].func = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BowserScriptWario;
extern Vec mstory1_BowserPosWario;
extern const Vec mstory1_BowserStartPosWario;
void mstory1_BowserIdleWario();

// Process: create Bowser and run its steps.
void mstory1_BowserProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BowserScriptWario.obj = obj;
    mstory1_BowserScriptWario.flags = 0;
    mstory1_BowserScriptWario.voiceOn = 0;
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
    mstory1_BowserPosWario = mstory1_BowserStartPosWario;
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

const Vec mstory1_BowserGoal1Wario = { 0.0f, 0.0f, 480.0f };

extern const Vec mstory1_BowserGoal1Wario;
extern const Vec mstory1_BowserTurn1Wario;
extern const Vec mstory1_BowserTurn4Wario;
extern const Vec mstory1_BowserTurn2Wario;
extern const Vec mstory1_BowserTurn3Wario;
void mstory1_BabyBowserStep1Wario(omObjData *obj);
void mstory1_BabyBowserCopyStep1Wario(omObjData *obj);

// Bowser appears and speaks, comes forward, calls in Baby Bowser and the copy of Baby Bowser, and
// talks with them.
void mstory1_BowserStep1Wario(omObjData *obj) {
    static const Vec mstory1_BowserGoal2Wario = { 800.0f, 0.0f, 480.0f };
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
    mstory1_CastWario[4].func = (void (*)(void))mstory1_BabyBowserStep1Wario;
    mstory1_CastWario[5].func = (void (*)(void))mstory1_BabyBowserCopyStep1Wario;
    mstory1_ObjMoveTo(obj, &mstory1_BowserGoal1Wario, 60);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Wario, 20);
    HuAudFXPlay(0x29C);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1A : 0x5B0A);
    mstory1_MesWinHide();
    mstory1_CastWario[3].flags |= 1;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(30);
    while (!(mstory1_CastWario[4].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn2Wario, 10);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1C : 0x5B0C);
    mstory1_MesWinHide();
    mstory1_CastWario[3].flags |= 2;
    while (!(mstory1_CastWario[5].flags & 1)) {
        HuPrcVSleep();
    }
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn3Wario, 10);
    HuPrcSleep(50);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn1Wario, 15);
    HuPrcSleep(30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(30);
    HuAudFXPlay(0x29E);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1E : 0x5B0E);
    mstory1_MesWinHide();
    mstory1_CastWario[3].flags |= 4;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BowserTurn4Wario, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_BowserGoal2Wario, 50);
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ExitRequest();
    mstory1_CastWario[3].func = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory1_BabyBowserScriptWario;
extern Vec mstory1_BabyBowserPosWario;
extern const Vec mstory1_BabyBowserStartPosWario;
void mstory1_BabyBowserIdleWario();

// Process: create Baby Bowser and run its steps.
void mstory1_BabyBowserProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserScriptWario.obj = obj;
    mstory1_BabyBowserScriptWario.flags = 0;
    mstory1_BabyBowserScriptWario.voiceOn = 0;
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
    mstory1_BabyBowserPosWario = mstory1_BabyBowserStartPosWario;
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

extern const Vec mstory1_BabyBowserGoal1Wario;
extern const Vec mstory1_BabyBowserGoal2Wario;
extern const Vec mstory1_BabyBowserTurn1Wario;
extern const Vec mstory1_BabyBowserTurn3Wario;
extern const Vec mstory1_BabyBowserTurn2Wario;
extern const Vec mstory1_BabyBowserTurn4Wario;

// Baby Bowser appears, hops, looks from side to side and speaks his part of the talk with Bowser.
void mstory1_BabyBowserStep1Wario(omObjData *obj) {
    s16 model;

    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserGoal1Wario, 30);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn1Wario, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastWario[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn2Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn3Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn1Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn4Wario, 10);
    HuAudFXPlay(0x2A0);
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1B : 0x5B0B);
    mstory1_MesWinHide();
    mstory1_CastWario[4].flags |= 1;
    while (!(mstory1_CastWario[3].flags & 4)) {
        HuPrcVSleep();
    }
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserTurn3Wario, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserGoal2Wario, 20);
    mstory1_CastWario[4].func = mstory1_IdleStepWario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} mstory1_BabyBowserCopyScriptWario;
extern Vec mstory1_BabyBowserCopyPosWario;
extern const Vec mstory1_BabyBowserCopyStartPosWario;
void mstory1_BabyBowserCopyIdleWario();

// Process: create the copy of Baby Bowser and run its steps.
void mstory1_BabyBowserCopyProcWario(void) {
    omObjData *obj;
    omObjData *original;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_BabyBowserCopyScriptWario.obj = obj;
    mstory1_BabyBowserCopyScriptWario.flags = 0;
    mstory1_BabyBowserCopyScriptWario.voiceOn = 0;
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
    mstory1_BabyBowserCopyPosWario = mstory1_BabyBowserCopyStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory1_BabyBowserCopyPosWario.x, mstory1_BabyBowserCopyPosWario.y, mstory1_BabyBowserCopyPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_BabyBowserCopyPosWario.x, -5.0f, mstory1_BabyBowserCopyPosWario.z);
    omPrcSetDestructor(0, mstory1_BabyBowserCopyIdleWario);
    mstory1_BabyBowserCopyScriptWario.func = mstory1_IdleStepWario;
    while (1) {
        mstory1_BabyBowserCopyScriptWario.func(obj);
        HuPrcVSleep();
    }
}

extern const Vec mstory1_BabyBowserCopyGoal1Wario;
extern const Vec mstory1_BabyBowserCopyGoal2Wario;
extern const Vec mstory1_BabyBowserCopyTurn1Wario;
extern const Vec mstory1_BabyBowserCopyTurn2Wario;
extern const Vec mstory1_BabyBowserCopyTurn3Wario;
extern const Vec mstory1_BabyBowserCopyTurn4Wario;

// The copy of Baby Bowser appears and makes the same moves as Baby Bowser, then speaks its own
// lines.
void mstory1_BabyBowserCopyStep1Wario(omObjData *obj) {
    omObjData *other;
    s16 model;

    other = mstory1_CastWario[4].obj;
    model = obj->model[1];
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserCopyGoal1Wario, 30);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Wario, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    while (!(mstory1_CastWario[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].motionNo, 0, 10, 0);
    mstory1_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn2Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn3Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn1Wario, 5);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn4Wario, 5);
    while (!(mstory1_CastWario[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory1_MesWinShow();
    mstory1_MesSay(mstory1_IsPlayerChr(4) == 0 ? 0x5A1D : 0x5B0D);
    mstory1_MesWinHide();
    mstory1_CastWario[5].flags |= 1;
    while (!(mstory1_CastWario[3].flags & 4)) {
        HuPrcVSleep();
    }
    model = obj->model[1];
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjRotTo(obj, &mstory1_BabyBowserCopyTurn2Wario, 10);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].motionNo, 0, 10, 2);
    mstory1_ObjMoveTo(obj, &mstory1_BabyBowserCopyGoal2Wario, 20);
    mstory1_CastWario[5].func = mstory1_IdleStepWario;
}

// Nothing to free for the copy of Baby Bowser.
void mstory1_BabyBowserCopyIdleWario(void) {
}

extern Vec mstory1_StarPosWario;
extern const Vec mstory1_StarStartPosWario;
void mstory1_StarIdleWario();

// Process: create the Millennium Star and run its steps.
void mstory1_StarProcWario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory1_StarScriptWario.obj = obj;
    mstory1_StarScriptWario.flags = 0;
    mstory1_StarScriptWario.voiceOn = 0;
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
    mstory1_StarPosWario = mstory1_StarStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory1_StarPosWario.x, mstory1_StarPosWario.y, mstory1_StarPosWario.z);
    Hu3DModelPosSet(obj->model[2], mstory1_StarPosWario.x, -5.0f, mstory1_StarPosWario.z);
    omPrcSetDestructor(0, mstory1_StarIdleWario);
    mstory1_StarScriptWario.func = mstory1_IdleStepWario;
    mstory1_StarFloatFWario = 1;
    while (1) {
        mstory1_StarScriptWario.func(obj);
        HuPrcVSleep();
    }
}

// Nothing to free for the Millennium Star.
void mstory1_StarIdleWario(void) {
}

const Vec mstory1_BowserTurn1Wario = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BowserTurn4Wario = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec7Wario = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BowserTurn2Wario = { 0.0f, -40.0f, 0.0f };

const Vec mstory1_BowserTurn3Wario = { 0.0f, 40.0f, 0.0f };

const Vec mstory1_BabyBowserGoal1Wario = { -300.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserGoal2Wario = { 500.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserTurn1Wario = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserTurn3Wario = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_BabyBowserTurn2Wario = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BabyBowserTurn4Wario = { 0.0f, 30.0f, 0.0f };

const Vec mstory1_BabyBowserCopyGoal1Wario = { 300.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserCopyGoal2Wario = { 1100.0f, 0.0f, 350.0f };

const Vec mstory1_BabyBowserCopyTurn1Wario = { 0.0f, 0.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn2Wario = { 0.0f, 90.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn3Wario = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_BabyBowserCopyTurn4Wario = { 0.0f, -30.0f, 0.0f };
const Vec mstory1_UnusedVec8Wario = { 166.66666f, 0.0f, 150.0f };

extern const Vec mstory1_StarTurn1Wario;
const Vec mstory1_StarGoal1Wario = { 700.0f, 0.0f, 150.0f };
const Vec mstory1_UnusedVec9Wario = { 216.66665649414062f, 0.0f, 150.0f };

// The Millennium Star turns, moves away and is hidden.
void mstory1_StarStep1Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_StarTurn1Wario, 10);
    mstory1_ObjMoveTo(obj, (Vec *)&mstory1_StarGoal1Wario, 50);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory1_StarStepFuncWario = mstory1_IdleStepWario;
}

// The Millennium Star turns to a new angle.
void mstory1_StarStep2Wario(omObjData *obj) {
    mstory1_ObjRotTo(obj, &mstory1_StarTurn2Wario, 20);
    mstory1_StarStepFuncWario = mstory1_IdleStepWario;
}

// Make the Millennium Star float up and down.
void mstory1_StarFloatWario(void) {
    f32 angle = 0.0f;
    s16 model;
    Vec pos;
    f32 y;

    if (mstory1_StarFloatFWario != 0) {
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
    s32 flags;
    s32 voiceOn;
} mstory1_StampScriptWario;
extern Vec mstory1_StampPosWario;
extern const Vec mstory1_StampStartPosWario;
extern const s32 mstory1_StampFilesWario[];
void mstory1_StampIdleWario();

// Process: create the Star Stamp and run its steps.
void mstory1_StampProcWario(void) {
    omObjData *obj;
    s16 sparkle;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory1_StampScriptWario.obj = obj;
    mstory1_StampScriptWario.flags = 0;
    mstory1_StampScriptWario.voiceOn = 0;
    obj->model[1] = ModelRead3(mstory1_StampFilesWario[0], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory1_StampPosWario = mstory1_StampStartPosWario;
    Hu3DModelPosSet(obj->model[1], mstory1_StampPosWario.x, mstory1_StampPosWario.y, mstory1_StampPosWario.z);
    sparkle = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory1_SparkleModelWario = sparkle;
    HuParticleEmitterParamSet(sparkle, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory1_SparkleModelWario, 60.0f);
    HuParticleFlagSet(mstory1_SparkleModelWario, 1, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelWario, 4, 4);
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
    s32 flags;
    s32 voiceOn;
    s32 voiceSe;
    s32 voiceHandle;
} MsObjSlot;
extern Vec mstory1_StampPathInWario[];
extern Vec mstory1_StampPathSpinWario[];
// The new stamp appears and flies along a first path with sparkles following it, then spins
// along a second path and vanishes.
void mstory1_StampStep1Wario(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *star;
    s32 i;

    path[0] = (SplinePath *)mstory1_PathCreateWario(mstory1_StampPathInWario, 0);
    path[1] = (SplinePath *)mstory1_PathCreateWario(mstory1_StampPathSpinWario, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory1_SparkleModelWario, 4, 0);
    HuParticleFlagSet(mstory1_SparkleModelWario, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory1_PathEvalWario(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory1_SparkleModelWario, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    star = mstory1_StarScriptWario.obj;
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[2]].motionNo, 0, 10, 0);
    HuPrcSleep(20);
    ((MsObjSlot *)&mstory1_StarScriptWario)[1].flags |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(star->model[1], HmfModelData[star->motion[0]].motionNo, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory1_PathEvalWario(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory1_SparkleModelWario, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory1_SparkleModelWario, 4, 4);
    HuAudFXPlay(0x21A);
    mstory1_PathFreeWario((UnkBufferHeader *)path[0]);
    mstory1_PathFreeWario((UnkBufferHeader *)path[1]);
    mstory1_StampScriptWario.flags = 1;
    mstory1_StampScriptWario.func = mstory1_IdleStepWario;
}

// Turn one character toward another. Unused.
void mstory1_ObjFaceWario(omObjData *obj, omObjData *target) {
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

const Vec mstory1_StarTurn1Wario = { 0.0f, 90.0f, 0.0f };
const Vec mstory1_UnusedVec10Wario = { 0.0f, -90.0f, 0.0f };

const Vec mstory1_StarTurn2Wario = { 0.0f, 10.0f, 0.0f };

const s32 mstory1_StampFilesWario[] = { 0x1D0003, 0x1D0004, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D0009 };

// Start the repeated voice of a character (cast 0 is the player, 2 the rival).
void mstory1_VoiceStartWario(s32 idx, s32 se) {
    if (mstory1_CastWario[idx].voiceOn == 0) {
        mstory1_CastWario[idx].voiceOn = 1;
        mstory1_CastWario[idx].voiceSe = se;
        switch (idx) {
            case 0:
                mstory1_CastWario[idx].voiceHandle = CharFXPlay(se, GwStory.chr);
                break;
            case 2:
                if (mstory1_IsPlayerChr(4) == 0) {
                    mstory1_CastWario[idx].voiceHandle = CharFXPlay(se, 4);
                } else {
                    mstory1_CastWario[idx].voiceHandle = CharFXPlay(se, 1);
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
extern StorySound mstory1_VoiceWario[];

// Stop a character voice.
void mstory1_VoiceStopWario(s32 index) {
    if (mstory1_VoiceWario[index].voiceOn == 1) {
        mstory1_VoiceWario[index].voiceOn = 0;
        switch (index) {
            case 0:
            case 2:
                HuAudFXStop(mstory1_VoiceWario[index].voiceHandle);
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
void mstory1_VoiceProcWario(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 8; i++) {
            if (mstory1_CastWario[i].voiceOn == 1 && HmfModelData[mstory1_CastWario[i].obj->model[1]].motionTime == 0.0f) {
                se = mstory1_CastWario[i].voiceSe;
                switch (i) {
                    case 0:
                        mstory1_CastWario[i].voiceHandle = CharFXPlay(se, GwStory.chr);
                        break;
                    case 2:
                        if (mstory1_IsPlayerChr(4) == 0) {
                            mstory1_CastWario[i].voiceHandle = CharFXPlay(se, 4);
                        } else {
                            mstory1_CastWario[i].voiceHandle = CharFXPlay(se, 1);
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
