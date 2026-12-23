#include "common.h"
#include "mstory3.h"

extern u8 mstory3_PlayerChrLowMario;

extern s16 mstory3_ModelRootMario;
extern s16 mstory3_PlayerChrMario;
extern u16 mstory3_RivalChrMario;
void mstory3_VoiceProcMario(void);
void mstory3_ScriptProcMario(void);
void mstory3_PlayerProcMario(void);
void mstory3_RivalProcMario(void);
void mstory3_TumbleProcMario(void);
void mstory3_StarProcMario(void);
void mstory3_StarFloatMario(void);
void mstory3_StampProcMario(void);
void mstory3_MesWinCreate(void);

typedef struct MStoryVec4 {
    Vec v[4];
} MStoryVec4;
void mstory3_MesWinShow(void);
void mstory3_MesWinHide(void);
void mstory3_ScriptMainMario(void);

void mstory3_IdleStepMario();

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;
f32 HuCurveInterp(f32 *, f32 *, f32);
struct UnkBufferHeader;
void HuParticleFlagSet(s16, s32, s32);
void mstory3_ObjMoveArc(omObjData *, Vec *, s32, s32);
void mstory3_ModelFaceSet(s16, s16, s16);
void mstory3_ObjMoveTo(omObjData *, Vec *, s32);
void mstory3_MotionEndWait(s16);
void mstory3_MesSay(s32);
void mstory3_DoorOpen(void);
void mstory3_ExitRequest(void);
struct UnkBufferHeader;
typedef struct MStory2Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
    /* 0x08 */ s32 signal;
    /* 0x0C */ s32 motionSoundOn;
    /* 0x10 */ s32 motionSound;
} MStory2Cast; // sizeof 0x14
extern Vec mstory3_StampPathMario[];
extern Vec mstory3_StampReturnPathMario[];
extern Vec mstory3_StarTurnRotMario;
extern Vec mstory3_RivalTurnRotMario;
extern Vec mstory3_TumbleTurnRotMario;
extern Vec mstory3_TumbleEndRotMario;
extern Vec mstory3_RivalToTumbleRotMario;
extern Vec mstory3_StarEndRotMario;
extern Vec mstory3_PlayerEndRotMario;
extern s16 mstory3_TumbleFaceAnimMario[];
extern s16 mstory3_TumbleFaceAnimCMario;
extern s16 mstory3_TumbleFaceSlotMario;
extern u8 mstory3_RivalChrLowMario;
struct UnkBufferHeader *mstory3_PathCreate(Vec *, s16);
void mstory3_PathEval(struct UnkBufferHeader *, f32, Vec *);
void mstory3_PathFree(struct UnkBufferHeader *);
void mstory3_PlayerHoldCardMario();
void mstory3_PlayerPutCardAwayMario();
void mstory3_TumbleHopMario();
void mstory3_StarFaceRivalMario();
void mstory3_RivalStepUpMario();
void mstory3_TumbleDescendMario();
void mstory3_StarTurnAMario();
void mstory3_TumbleFacePlayerMario();
void mstory3_TumbleMoveAwayMario();
void mstory3_StarTurnBMario();
void mstory3_PlayerMoveAMario();
void mstory3_RivalMoveAMario();
void mstory3_PlayerMoveBMario();
void mstory3_RivalMoveBMario();
void mstory3_RivalActMario();
extern s32 mstory3_StampCardDoneF;
extern s16 mstory3_SceneState;
extern u16 mstory3_CourtyardSpr;
extern s16 mstory3_MesWin;
extern s16 mstory3_DoorModel;
void mstory3_SceneSetup(void);
void mstory3_ObjMoveToEx(omObjData *, Vec *, s32, s32);
extern MStory2Cast mstory3_ActorsMario[];
extern omObjData *mstory3_RivalObjMario;
void mstory3_ObjFace(omObjData *obj, omObjData *target);
void SLSaveCommon(s32);
extern u16 omSysExitReq;
void mstory3_ExitStart(omObjData *);
void mstory3_ObjRotTo(omObjData *, Vec *, s32);
extern s32 mstory3_StampCardStamp;
void mstory3_StampCardProc(void);
typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;
extern const Vec mstory3_FrontRotMario;
extern void (*mstory3_StarFuncMario)(void);
void mstory3_IdleStepMario(void);
extern void (*mstory3_TumbleFuncMario)(void);
void mstory3_ExitUpdate();
s32 mstory3_MotionEndCheck(s16 model);
typedef struct StoryObjState {
    omObjData *obj;
    void (*func)(omObjData *);
    s32 signal;
} StoryObjState;
extern StoryObjState mstory3_ScriptActorMario;
void mstory3_ScriptOpenMario(omObjData *);
void espAttrSet(u16, u16);
extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
} mstory3_StarActorMario;
extern s16 mstory3_StarHoldFMario;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory3_CameraPos;
extern Vec mstory3_CameraTarget;
extern Vec mstory3_CameraUp;
extern HmfModel *HmfModelData;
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
typedef struct MStory3Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ void (*func)(void);
} MStory3Actor;
extern const Vec mstory3_StarTurnBRotMario;
extern MStory3Actor mstory3_TumbleActorMario;
extern void (*mstory3_RivalFuncMario)(void);
void mstory3_CourtyardHide(void);
void mstory3_CourtyardShow(void);
extern const s32 mstory3_StampPictureFiles[];
extern const s16 mstory3_StampPicturePos[][2];
extern s16 mstory3_StampPictureSprs[];
extern s16 mstory3_StampCardSparkleSprs[];
extern s16 mstory3_StampCardFadeSpr;
void mstory3_EmptyProc(void);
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
// Build a smooth path through a list of points. A point of (9999, 9999, 9999) ends the list.
struct UnkBufferHeader *mstory3_PathCreate(Vec *pts, s16 flags) {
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
    return (struct UnkBufferHeader *)info;
}

// Get the position at a point along a path.
void mstory3_PathEval(struct UnkBufferHeader *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].x;
        out->y = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].y;
        out->z = ((SplinePath *)sp)->pos[((SplinePath *)sp)->n - 1].z;
        return;
    }
    tm = ((SplinePath *)sp)->time;
    for (i = 0; i < ((SplinePath *)sp)->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= ((SplinePath *)sp)->n - 1) {
        i--;
    }
    tm = ((SplinePath *)sp)->time;
    if (((SplinePath *)sp)->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[((SplinePath *)sp)->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= ((SplinePath *)sp)->n - 1) {
            k[2] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            k[3] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = ((SplinePath *)sp)->pos;
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            k[2] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            k[3] = tm[((SplinePath *)sp)->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = ((SplinePath *)sp)->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].x;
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].y;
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
        if (i >= ((SplinePath *)sp)->n - 1) {
            p[2] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= ((SplinePath *)sp)->n - 1) {
            p[3] = pos[((SplinePath *)sp)->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

// Free a path.
void mstory3_PathFree(UnkBufferHeader *path) {
    HuMemFree(path->unk_0C);
    HuMemFree(path);
}

// Start the scene with Mario (Luigi if the player is Mario).
void mstory3_SceneMario(void) {

    mstory3_PlayerChrMario = GwStory.chr;
    if (mstory3_PlayerChrMario == 0) {
        mstory3_RivalChrMario = 1;
    } else {
        mstory3_RivalChrMario = 0;
    }
    mstory3_MesWinCreate();
    mstory3_ModelRootMario = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory3_PlayerProcMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_RivalProcMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_TumbleProcMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_StarProcMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_StampProcMario, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory3_ScriptProcMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_StarFloatMario, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory3_VoiceProcMario, 0x1001, 0x1000, 0);
    Hu3DModelAttrChange(mstory3_ModelRootMario, 4, 4);
}

// Step that does nothing.
void mstory3_IdleStepMario(void) {
}

// While a character has motion sound on, play its sound each time its motion restarts (player and
// rival).
void mstory3_VoiceProcMario(void) {
    s16 se;
    f32 z;
    s32 vol;

    while (TRUE) {
        if (mstory3_ActorsMario[0].motionSoundOn == 1 && HmfModelData[mstory3_ActorsMario[0].obj->model[1]].motionTime == 0.0f) {
            CharFXPlay(mstory3_ActorsMario[0].motionSound, mstory3_PlayerChrLowMario);
        }
        if (mstory3_ActorsMario[1].motionSoundOn == 1 && HmfModelData[mstory3_ActorsMario[1].obj->model[1]].motionTime == 0.0f) {
            se = CharFXPlay(mstory3_ActorsMario[1].motionSound, mstory3_RivalChrLowMario);
            z = HmfModelData[mstory3_ActorsMario[1].obj->model[1]].pos.z;
            if (z <= 0.0f) {
                vol = z / 15.0f + 127.0f;
            } else {
                vol = 127;
            }
            HuAudFXVolSet(se, vol);
        }
        HuPrcVSleep();
    }
}

// Run the scene script.
void mstory3_ScriptProcMario(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory3_ScriptActorMario.obj = obj;
    mstory3_ScriptActorMario.signal = 0;
    mstory3_ScriptActorMario.func = mstory3_ScriptOpenMario;
    while (TRUE) {
        mstory3_ScriptActorMario.func(obj);
        HuPrcVSleep();
    }
}

void mstory3_SceneWaluigi(void);
void *const mstory3_SceneFuncs[] = { mstory3_SceneWaluigi, mstory3_SceneMario };

const u32 mstory3_SceneFlags[] = { 61, 59 };

const u32 mstory3_PadMaskNone[] = { 0, 0 };

const u32 mstory3_PadMaskEach[] = { 0x00010002, 0x00040008 };

const s32 mstory3_StampPictureFiles[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };

const s16 mstory3_StampPicturePos[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { -15632, 0 },
    { 0, 0 },
    { 17392, 0 },
};

const Vec mstory3_RivalStartPosMario = { 608.1f, -85.8f, -1390.3f };

const Vec mstory3_TumbleStartPosMario = { 238.0f, 100.0f, 214.0f };

const Vec mstory3_StarStartPosMario = { 0.0f, 200.0f, 150.0f };

const Vec mstory3_StampStartPosMario = { 0.0f, 200.0f, 100.0f };
const Vec mstory3_UnusedVecMario = { 0.0f, 0.0f, 0.0f };

// First lines of the scene.
void mstory3_ScriptOpenMario(omObjData *obj) {
    MStoryVec4 pos = {
        { { 20.0f, -20.0f, 0.0f }, { 0.0f, 225.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 300.0f, 0.0f } },
    };
    s32 mess;

    HuPrcSleep(40);
    mstory3_ObjRotTo(mstory3_ActorsMario[3].obj, &pos.v[0], 10);
    mstory3_ObjRotTo(mstory3_ActorsMario[2].obj, &pos.v[1], 10);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory3_ActorsMario[3].obj->model[1], HmfModelData[mstory3_ActorsMario[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_MesWinShow();
    mess = 0x5B38;
    if (mstory3_PlayerChrMario != 0) {
        mess = 0x5A45;
    }
    mstory3_MesSay(mess);
    mstory3_MesWinHide();
    Hu3DMotionShiftSet(mstory3_ActorsMario[3].obj->model[1], HmfModelData[mstory3_ActorsMario[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(mstory3_ActorsMario[3].obj, &pos.v[2], 10);
    mstory3_ObjRotTo(mstory3_ActorsMario[2].obj, &pos.v[3], 10);
    mstory3_ActorsMario[5].func = mstory3_ScriptMainMario;
}

// Main part of the scene.
void mstory3_ScriptMainMario(void) {
    s16 frames = 0;
    Vec pos;
    struct UnkBufferHeader *path[2];
    Vec spots[6] = {
        { 150.0f, 0.0f, 384.0f },
        { 0.0f, 200.0f, 300.0f },
        { 0.0f, 200.0f, 150.0f },
        { 300.0f, 25.0f, 400.0f },
        { 300.0f, 125.0f, 400.0f },
        { 238.0f, 100.0f, 214.0f },
    };
    f32 t;
    s16 i;

    Hu3DModelAttrChange(mstory3_ActorsMario[4].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory3_ActorsMario[4].obj->model[2], 4, 0);
    HuParticleFlagSet(mstory3_ActorsMario[4].obj->model[2], 1, 1);
    HuAudFXPlay(0x215);
    path[0] = mstory3_PathCreate(mstory3_StampPathMario, 0);
    for (i = 0; i < 40.0f; i++) {
        if (i == 30) {
            Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[9]].motionNo, 0, 10, 2);
        }
        t = i * 0.025f;
        mstory3_PathEval(path[0], t * t, &pos);
        Hu3DModelPosSet(mstory3_ActorsMario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory3_ActorsMario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory3_PathFree(path[0]);
    mstory3_ActorsMario[0].func = mstory3_PlayerHoldCardMario;
    while (TRUE) {
        if (mstory3_ActorsMario[0].signal == 1) {
            pos.x -= 0.19999999f;
            pos.y -= 2.0f;
            pos.z += 1.0f;
            Hu3DModelPosSet(mstory3_ActorsMario[4].obj->model[1], pos.x, pos.y, pos.z);
            HuParticleEmitterPosSet(mstory3_ActorsMario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
            if (frames++ == 30.0f) {
                frames = 0;
                break;
            }
        }
        HuPrcVSleep();
    }
    HuAudFXVolSet(CharFXPlay(0x2BD, mstory3_RivalChrLowMario), 0x50);
    HuPrcSleep(30);
    Hu3DModelAttrChange(mstory3_ActorsMario[1].obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory3_ActorsMario[1].obj->model[2], 4, 0);
    mstory3_DoorOpen();
    HuPrcSleep(10);
    mstory3_ActorsMario[0].func = mstory3_PlayerPutCardAwayMario;
    mstory3_ActorsMario[2].func = mstory3_TumbleHopMario;
    while (TRUE) {
        pos.x += 1.0f;
        pos.y += 10.0f;
        pos.z -= 5.0f;
        Hu3DModelPosSet(mstory3_ActorsMario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory3_ActorsMario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        if (frames++ == 6.0f) {
            break;
        }
        HuPrcVSleep();
    }
    mstory3_StampReturnPathMario[0].x = pos.x;
    mstory3_StampReturnPathMario[0].y = pos.y;
    mstory3_StampReturnPathMario[0].z = pos.z;
    mstory3_ObjRotTo(mstory3_ActorsMario[3].obj, &mstory3_StarTurnRotMario, 5);
    mstory3_ActorsMario[3].func = mstory3_StarFaceRivalMario;
    while (TRUE) {
        if (mstory3_ActorsMario[2].signal == 5) {
            break;
        }
        HuPrcVSleep();
    }
    mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
    HuPrcSleep(30);
    mstory3_ActorsMario[1].motionSoundOn = 1;
    mstory3_ActorsMario[1].motionSound = 40;
    Hu3DMotionSpeedSet(mstory3_ActorsMario[0].obj->model[1], 0.25f);
    Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[10]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[2]].motionNo, 0, 10, 2);
    mstory3_ObjMoveArc(mstory3_ActorsMario[1].obj, spots, 180, 1);
    mstory3_ActorsMario[1].motionSoundOn = 0;
    Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionSpeedSet(mstory3_ActorsMario[0].obj->model[1], 1.0f);
    mstory3_ModelFaceSet(mstory3_ActorsMario[2].obj->model[1], mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[0]);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[3]].motionNo, 0, 10, 2);
    HuPrcSleep(60);
    mstory3_ModelFaceSet(mstory3_ActorsMario[2].obj->model[1], mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[0]);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(mstory3_ActorsMario[1].obj, &mstory3_RivalTurnRotMario, 10);
    if (mstory3_PlayerChrMario != 0) {
        mstory3_ObjMoveToEx(mstory3_ActorsMario[2].obj, &spots[3], 15, 0);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(mstory3_ActorsMario[1].obj, &mstory3_RivalToTumbleRotMario, 10);
        Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[5]].motionNo, 0, 10, 0);
        HuPrcSleep(10);
        Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[2]].motionNo, 0, 10, 2);
        mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[5]].motionNo, 0, 10, 0);
        mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[0]].motionNo, 0, 10, 2);
        Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[0]].motionNo, 0, 10, 2);
        mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
        mstory3_ObjMoveTo(mstory3_ActorsMario[2].obj, &spots[4], 8);
        mstory3_ObjRotTo(mstory3_ActorsMario[2].obj, &mstory3_TumbleTurnRotMario, 10);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[1]].motionNo, 0, 10, 2);
        mstory3_ObjRotTo(mstory3_ActorsMario[1].obj, &mstory3_RivalTurnRotMario, 5);
        Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[0]].motionNo, 0, 10, 2);
        mstory3_ActorsMario[3].func = mstory3_IdleStepMario;
        mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
        mstory3_ObjRotTo(mstory3_ActorsMario[3].obj, &mstory3_StarEndRotMario, 5);
        mstory3_ObjRotTo(mstory3_ActorsMario[0].obj, &mstory3_PlayerEndRotMario, 5);
        mstory3_MesWinShow();
        mstory3_MesSay(0x5A46);
        mstory3_MesWinHide();
    } else {
        for (i = 0; i < 2; i++) {
            mstory3_ObjMoveToEx(mstory3_ActorsMario[2].obj, &spots[3], 15, 0);
            Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory3_ObjRotTo(mstory3_ActorsMario[1].obj, &mstory3_RivalToTumbleRotMario, 10);
            Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[5]].motionNo, 0, 10, 0);
            HuPrcSleep(10);
            Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[2]].motionNo, 0, 10, 2);
            mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
            if (i == 0) {
                Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[5]].motionNo, 0, 10, 0);
                mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
            }
            Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[0]].motionNo, 0, 10, 2);
            Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[0]].motionNo, 0, 10, 2);
            mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
            mstory3_ObjMoveTo(mstory3_ActorsMario[2].obj, &spots[4], 8);
            mstory3_ObjRotTo(mstory3_ActorsMario[2].obj, &mstory3_TumbleTurnRotMario, 10);
            Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[1]].motionNo, 0, 10, 2);
            mstory3_ObjRotTo(mstory3_ActorsMario[1].obj, &mstory3_RivalTurnRotMario, 5);
            Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[0]].motionNo, 0, 10, 2);
            mstory3_ActorsMario[3].func = mstory3_IdleStepMario;
            mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
            mstory3_ObjRotTo(mstory3_ActorsMario[3].obj, &mstory3_StarEndRotMario, 5);
            mstory3_ObjRotTo(mstory3_ActorsMario[0].obj, &mstory3_PlayerEndRotMario, 5);
            mstory3_MesWinShow();
            mstory3_ActorsMario[1].func = mstory3_RivalActMario;
            mstory3_MesSay(i + 0x5B39);
            mstory3_MesWinHide();
            Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[8]].motionNo, 0, 10, 0);
            mstory3_MotionEndWait(mstory3_ActorsMario[0].obj->model[1]);
        }
        mstory3_MotionEndWait(mstory3_ActorsMario[1].obj->model[1]);
    }
    Hu3DMotionShiftSet(mstory3_ActorsMario[0].obj->model[1], HmfModelData[mstory3_ActorsMario[0].obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[1].func = mstory3_RivalStepUpMario;
    mstory3_ActorsMario[2].func = mstory3_TumbleDescendMario;
    mstory3_ActorsMario[3].func = mstory3_StarTurnAMario;
    path[1] = mstory3_PathCreate(mstory3_StampReturnPathMario, 0);
    for (i = 0; i < 50.0f; i++) {
        t = i * 0.02f;
        mstory3_PathEval(path[1], t * t, &pos);
        Hu3DModelPosSet(mstory3_ActorsMario[4].obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory3_ActorsMario[4].obj->model[2], pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    mstory3_PathFree(path[1]);
    Hu3DModelAttrChange(mstory3_ActorsMario[4].obj->model[1], 4, 4);
    Hu3DModelAttrChange(mstory3_ActorsMario[4].obj->model[2], 4, 4);
    HuParticleFlagSet(mstory3_ActorsMario[4].obj->model[2], 1, 0);
    HuPrcSleep(5);
    mstory3_ModelFaceSet(mstory3_ActorsMario[2].obj->model[1], mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimCMario);
    Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[2].func = mstory3_TumbleFacePlayerMario;
    HuPrcSleep(10);
    mstory3_ObjMoveTo(mstory3_ActorsMario[2].obj, &spots[5], 60);
    HuPrcSleep(30);
    mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
    mstory3_ObjRotTo(mstory3_ActorsMario[2].obj, &mstory3_TumbleEndRotMario, 10);
    mstory3_MesWinShow();
    mstory3_MesSay(mstory3_PlayerChrMario == 0 ? 0x5A47 : 0x5B3B);
    mstory3_MesWinHide();
    HuPrcSleep(30);
    mstory3_StarHoldFMario = 1;
    spots[2].y = spots[1].y = HmfModelData[mstory3_ActorsMario[3].obj->model[1]].pos.y;
    mstory3_ObjMoveTo(mstory3_ActorsMario[3].obj, &spots[1], 3);
    HuAudFXPlay(0x217);
    mstory3_ActorsMario[2].func = mstory3_TumbleMoveAwayMario;
    mstory3_ActorsMario[3].func = mstory3_StarTurnBMario;
    mstory3_ActorsMario[0].func = mstory3_PlayerMoveAMario;
    mstory3_ActorsMario[1].func = mstory3_RivalMoveAMario;
    HuAudFXPlayPlayerChecked(mstory3_PlayerChrMario + 0x2AC, 0);
    HuAudFXPlayPlayerChecked(mstory3_RivalChrMario + 0x2AC, 1);
    mstory3_StarHoldFMario = 0;
    mstory3_ObjMoveToEx(mstory3_ActorsMario[3].obj, &spots[2], 5, 0);
    while (TRUE) {
        if (mstory3_ActorsMario[2].signal == 1) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory3_ActorsMario[3].obj->model[1], HmfModelData[mstory3_ActorsMario[3].obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_MesWinShow();
    mstory3_MesSay(mstory3_PlayerChrMario != 0 ? 0x5A48 : 0x5B3C);
    mstory3_MesWinHide();
    Hu3DMotionShiftSet(mstory3_ActorsMario[3].obj->model[1], HmfModelData[mstory3_ActorsMario[3].obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[0].func = mstory3_PlayerMoveBMario;
    mstory3_ActorsMario[1].func = mstory3_RivalMoveBMario;
    while (TRUE) {
        if (mstory3_ActorsMario[0].signal == 10 && mstory3_ActorsMario[1].signal == 10) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    mstory3_ExitRequest();
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[3].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[4].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[1].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[5].func = mstory3_IdleStepMario;
}

typedef struct MsMotTbl {
    s32 v[8][3];
} MsMotTbl;
extern s32 CharModelFileTbl[][6];
extern char *mstory3_PlayerFaceNamesMario[];
extern s16 mstory3_PlayerFaceAnimMario[3];
extern void (*mstory3_PlayerFuncMario)(omObjData *);
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
extern s16 mstory3_PlayerFaceSlotMario;
void mstory3_PlayerIdleMario(void);
// Create the player character and run its steps.
void mstory3_PlayerProcMario(void) {
    MsMotTbl motions = { {
        { 0x40, 0x3E, 0x42 },
        { 0x4B, 0x48, 0x4D },
        { 0x54, 0x52, 0x56 },
        { 0x5D, 0x5B, 0x5F },
        { 0x67, 0x65, 0x69 },
        { 0x70, 0x6E, 0x72 },
        { 0x4B, 0x48, 0x4D },
        { 0x54, 0x52, 0x56 },
    } };
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory3_ActorsMario[0].obj = obj;
    mstory3_ActorsMario[0].signal = 0;
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[0].motionSoundOn = 0;
    mstory3_ActorsMario[0].motionSound = 0x1F;
    obj->model[1] = ModelRead3(CharModelFileTbl[mstory3_PlayerChrMario][0] | CharModelFileTbl[mstory3_PlayerChrMario][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootMario);
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    obj->model[4] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(mstory3_PlayerChrMario, 0));
    MotionRead(obj, 1, HuCharDataIdGet(mstory3_PlayerChrMario, 1));
    MotionRead(obj, 2, HuCharDataIdGet(mstory3_PlayerChrMario, 2));
    MotionRead(obj, 3, motions.v[mstory3_PlayerChrMario][0] | 0x1D0000);
    MotionRead(obj, 4, motions.v[mstory3_PlayerChrMario][1] | 0x1D0000);
    MotionRead(obj, 5, HuCharDataIdGet(mstory3_PlayerChrMario, 0x72));
    MotionRead(obj, 6, HuCharDataIdGet(mstory3_PlayerChrMario, 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(mstory3_PlayerChrMario, 0x33));
    MotionRead(obj, 8, motions.v[mstory3_PlayerChrMario][2] | 0x1D0000);
    MotionRead(obj, 9, HuCharDataIdGet(mstory3_PlayerChrMario, 0x9B));
    MotionRead(obj, 10, HuCharDataIdGet(mstory3_PlayerChrMario, 0x9C));
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelPosSet(obj->model[1], -120.0f, 0.0f, 480.0f);
    Hu3DModelPosSet(obj->model[2], -120.0f, -5.0f, 480.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 162.4f, 0.0f);
    if (mstory3_PlayerChrMario == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    data = DataRead(HuCharDataIdGet(mstory3_PlayerChrMario, 0xA4));
    mstory3_PlayerFaceAnimMario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory3_PlayerFaceNamesMario[mstory3_PlayerChrMario]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_PlayerFaceAnimMario[0], 1, 0);
    HmfAnimBankSet(mstory3_PlayerFaceAnimMario[0], 0);
    mstory3_PlayerFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimMario[0], 0, mstory3_PlayerFaceNamesMario[mstory3_PlayerChrMario]);
    data = DataRead(HuCharDataIdGet(mstory3_PlayerChrMario, 0xA9));
    mstory3_PlayerFaceAnimMario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_PlayerFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_PlayerFaceAnimMario[0], 0, mstory3_PlayerFaceNamesMario[mstory3_PlayerChrMario]);
    data = DataRead(HuCharDataIdGet(mstory3_PlayerChrMario, 0xAA));
    mstory3_PlayerFaceAnimMario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotMario, mstory3_PlayerFaceAnimMario[0]);
    omPrcSetDestructor(0, mstory3_PlayerIdleMario);
    while (TRUE) {
        mstory3_ActorsMario[0].func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the player process; does nothing.
void mstory3_PlayerIdleMario(void) {
}

const char mstory3_FaceNameDaisyMario[] = "c301l_0_DEF";

const char mstory3_FaceNameWaluigiMario[] = "c300l_0_DEF";

const char mstory3_FaceNameDkMario[] = "c005l_0_DEF";

const char mstory3_FaceNameWarioMario[] = "c004l_0_DEF";

const char mstory3_FaceNameYoshiMario[] = "c003l_0_DEF";

const char mstory3_FaceNamePeachMario[] = "c002l_0_DEF";

const char mstory3_FaceNameLuigiMario[] = "c001l_0_DEF";

const char mstory3_FaceNameMarioMario[] = "c000l_0_DEF";

// Take out the card item, show Stamp Card stamp 5 (Beauty), and put the card away.
void mstory3_PlayerHoldCardMario(omObjData *obj) {
    s16 model = obj->model[1];

    HuPrcSleep(20);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], obj->model[1], "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(model);
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[0].signal = 1;
}

void mstory3_PlayerFaceRivalMario(s32);
// Play the card motions backward to put it away.
void mstory3_PlayerPutCardAwayMario(omObjData *obj) {
    s16 model = obj->model[1];
    f32 frame;

    Hu3DMotionCopy(model, obj->motion[4]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[3]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, Hu3DMotionData[HmfModelData[model].motionNo].unk02);
    do {
        frame = HmfModelData[model].motionTime;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    mstory3_ActorsMario[0].func = mstory3_PlayerFaceRivalMario;
}

// Keep the player turned to the rival.
void mstory3_PlayerFaceRivalMario(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjMario);
}

extern s16 mstory3_PlayerFaceAnimCMario;
extern s16 mstory3_RivalFaceAnimCMario;
extern s16 mstory3_RivalFaceSlotMario;
void mstory3_ObjStepForward(omObjData *obj, f32 speed, s32 frames);

// Step forward, change the player's and the rival's faces, and play a motion on each.
void mstory3_PlayerStepUpMario(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[0].motionSoundOn = 1;
    mstory3_ActorsMario[0].motionSound = 31;
    mstory3_ObjStepForward(obj, 3.5f, 15);
    mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotMario, mstory3_PlayerFaceAnimCMario);
    mstory3_ModelFaceSet(mstory3_ActorsMario[1].obj->model[1], mstory3_RivalFaceSlotMario, mstory3_RivalFaceAnimCMario);
    mstory3_ActorsMario[0].motionSoundOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].motionNo, 0, 10, 2);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[4]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
}

const Vec mstory3_PlayerMoveARotMario = { 0.0f, 180.0f, 0.0f };
// First move of the player into place.
void mstory3_PlayerMoveAMario(omObjData *obj) {
    Vec end = mstory3_PlayerMoveARotMario;
    Vec start = { HmfModelData[obj->model[1]].pos.x - 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotMario, mstory3_PlayerFaceAnimMario[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory3_ObjMoveTo(obj, &start, 10);
    mstory3_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ModelFaceSet(obj->model[1], mstory3_PlayerFaceSlotMario, mstory3_PlayerFaceAnimMario[0]);
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
}

extern s32 mstory3_RivalSignalMario;
void mstory3_TumbleSettleMario();
// Second move of the player: walk off.
void mstory3_PlayerMoveBMario(omObjData *obj) {
    Vec end = mstory3_FrontRotMario;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &end, 10);
    mstory3_ActorsMario[2].func = mstory3_TumbleSettleMario;
    HuAudFXPlayPlayerChecked(mstory3_PlayerChrMario + 0x275, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    mstory3_ActorsMario[0].signal = 10;
    while (TRUE) {
        if (mstory3_RivalSignalMario == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory3_ActorsMario[0].motionSoundOn = 1;
    mstory3_ActorsMario[0].motionSound = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory3_ObjMoveTo(obj, &start, 60);
    mstory3_ActorsMario[0].motionSoundOn = 0;
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
}

extern char *mstory3_RivalFaceNamesMario[];
extern const Vec mstory3_RivalStartPosMario;
extern Vec mstory3_RivalPosMario;
extern s16 mstory3_RivalFaceAnimMario[];
void mstory3_RivalIdleMario(void);

// Create the rival and run its steps.
void mstory3_RivalProcMario(void) {
    s16 rivalChrs[2];
    s32 standInMotions[2];
    s32 isStandIn;
    s8 who;
    omObjData *obj;
    void *data;

    rivalChrs[0] = 0;
    rivalChrs[1] = 1;
    standInMotions[0] = 0x3B;
    standInMotions[1] = 0x44;
    isStandIn = mstory3_PlayerChrMario == 0;
    who = isStandIn;
    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory3_ActorsMario[1].obj = obj;
    mstory3_ActorsMario[1].signal = 0;
    mstory3_ActorsMario[1].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[1].motionSoundOn = 0;
    mstory3_ActorsMario[1].motionSound = 0x1F;
    if (!isStandIn) {
        obj->model[1] = ModelRead3(0x200A0, 0x2A9);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2A9);
    }
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootMario);
    obj->model[3] = ModelRead3(0x83, 0x2B9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(rivalChrs[who], 0));
    MotionRead(obj, 1, HuCharDataIdGet(rivalChrs[who], 1));
    MotionRead(obj, 2, HuCharDataIdGet(rivalChrs[who], 2));
    MotionRead(obj, 3, HuCharDataIdGet(rivalChrs[who], 0x13));
    MotionRead(obj, 4, HuCharDataIdGet(rivalChrs[who], 0x72));
    MotionRead(obj, 5, standInMotions[who] | 0x1D0000);
    MotionRead(obj, 6, HuCharDataIdGet(rivalChrs[who], 0x21));
    MotionRead(obj, 7, HuCharDataIdGet(rivalChrs[who], 0x33));
    MotionRead(obj, 8, HuCharDataIdGet(rivalChrs[who], 0x2F));
    if (mstory3_PlayerChrMario == 0) {
        MotionRead(obj, 9, 0x1D0045);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory3_RivalPosMario = mstory3_RivalStartPosMario;
    Hu3DModelPosSet(obj->model[1], mstory3_RivalPosMario.x, mstory3_RivalPosMario.y, mstory3_RivalPosMario.z);
    Hu3DModelPosSet(obj->model[2], mstory3_RivalPosMario.x, mstory3_RivalPosMario.y - -5.0f, mstory3_RivalPosMario.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, -14.48f, 0.0f);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA4));
    mstory3_RivalFaceAnimMario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory3_RivalFaceNamesMario[who]);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_RivalFaceAnimMario[0], 1, 0);
    HmfAnimBankSet(mstory3_RivalFaceAnimMario[0], 0);
    mstory3_RivalFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_RivalFaceAnimMario[0], 0, mstory3_RivalFaceNamesMario[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xA9));
    mstory3_RivalFaceAnimMario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_RivalFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_RivalFaceAnimMario[0], 0, mstory3_RivalFaceNamesMario[who]);
    data = DataRead(HuCharDataIdGet(rivalChrs[who], 0xAA));
    mstory3_RivalFaceAnimMario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_ModelFaceSet(obj->model[1], mstory3_RivalFaceSlotMario, mstory3_RivalFaceAnimMario[0]);
    omPrcSetDestructor(0, mstory3_RivalIdleMario);
    while (TRUE) {
        mstory3_ActorsMario[1].func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the rival process; does nothing.
void mstory3_RivalIdleMario(void) {
}

void mstory3_PlayerStepUpMario(omObjData *obj);

// Step forward, then start the player's step forward.
void mstory3_RivalStepUpMario(omObjData *obj) {
    mstory3_ActorsMario[1].motionSoundOn = 1;
    mstory3_ActorsMario[1].motionSound = 31;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjStepForward(obj, 4.5f, 15);
    mstory3_ActorsMario[1].motionSoundOn = 0;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ActorsMario[1].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[0].func = mstory3_PlayerStepUpMario;
}

extern const Vec mstory3_RivalMoveARotMario;
// First move of the rival into place.
void mstory3_RivalMoveAMario(omObjData *obj) {
    Vec end = mstory3_RivalMoveARotMario;
    Vec start = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    mstory3_ModelFaceSet(obj->model[1], mstory3_RivalFaceSlotMario, mstory3_RivalFaceAnimMario[1]);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[6]].motionNo, 0, 10, 0);
    mstory3_ObjMoveTo(obj, &start, 10);
    mstory3_MotionEndWait(obj->model[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &end, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 10, 2);
    mstory3_ModelFaceSet(obj->model[1], mstory3_RivalFaceSlotMario, mstory3_RivalFaceAnimMario[0]);
    mstory3_ActorsMario[1].func = mstory3_IdleStepMario;
}

extern s32 mstory3_PlayerSignalMario;
// Second move of the rival: walk off.
void mstory3_RivalMoveBMario(omObjData *obj) {
    Vec end = mstory3_FrontRotMario;
    Vec start = { HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, 1200.0f };

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 10, 2);
    mstory3_ObjRotTo(obj, &end, 10);
    HuAudFXPlayPlayerChecked(mstory3_RivalChrMario + 0x275, 1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[7]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    mstory3_ActorsMario[1].signal = 10;
    while (TRUE) {
        if (mstory3_PlayerSignalMario == 10) {
            break;
        }
        HuPrcVSleep();
    }
    mstory3_ActorsMario[1].motionSoundOn = 1;
    mstory3_ActorsMario[1].motionSound = 0x28;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 10, 2);
    HuPrcSleep(10);
    mstory3_ObjMoveTo(obj, &start, 60);
    mstory3_ActorsMario[1].motionSoundOn = 0;
    mstory3_ActorsMario[0].func = mstory3_IdleStepMario;
}

// The rival plays a motion and waits for it to end.
void mstory3_RivalActMario(omObjData *obj) {
    omObjData *rival = mstory3_RivalObjMario;

    Hu3DMotionShiftSet(rival->model[1], HmfModelData[rival->motion[9]].motionNo, 0, 10, 0);
    mstory3_MotionEndWait(obj->model[1]);
    mstory3_RivalFuncMario = mstory3_IdleStepMario;
}

const Vec mstory3_FrontRotMario = { 0.0f, 0.0f, 0.0f };

const Vec mstory3_RivalMoveARotMario = { 0.0f, -180.0f, 0.0f };

extern Vec mstory3_TumblePosMario;
extern const Vec mstory3_TumbleStartPosMario;
void mstory3_TumbleIdleMario(void);
// Create Tumble and run its steps.
void mstory3_TumbleProcMario(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(10, 20, 20, -1, NULL);
    mstory3_ActorsMario[2].obj = obj;
    mstory3_ActorsMario[2].signal = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootMario);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory3_TumblePosMario = mstory3_TumbleStartPosMario;
    Hu3DModelPosSet(obj->model[1], mstory3_TumblePosMario.x, mstory3_TumblePosMario.y, mstory3_TumblePosMario.z);
    Hu3DModelPosSet(obj->model[2], mstory3_TumblePosMario.x, -5.0f, mstory3_TumblePosMario.z);
    Hu3DModelRotSet(obj->model[1], 20.0f, 320.0f, 0.0f);
    data = DataRead(0xA007E);
    mstory3_TumbleFaceAnimMario[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory3_TumbleFaceAnimMario[0], 1, 0);
    HmfAnimBankSet(mstory3_TumbleFaceAnimMario[0], 0);
    mstory3_TumbleFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_TumbleFaceAnimMario[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0083);
    mstory3_TumbleFaceAnimMario[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_TumbleFaceSlotMario = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory3_TumbleFaceAnimMario[0], 0, "c204n_0_DEF");
    data = DataRead(0xA0080);
    mstory3_TumbleFaceAnimMario[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[0]);
    omPrcSetDestructor(0, mstory3_TumbleIdleMario);
    mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
    while (TRUE) {
        mstory3_ActorsMario[2].func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the Tumble process; does nothing.
void mstory3_TumbleIdleMario(void) {
}

const Vec mstory3_TumbleHopRotMario = { 0.0f, 167.0f, 0.0f };
void mstory3_TumbleFaceRivalMario();
// Tumble hops and turns, then faces the rival.
void mstory3_TumbleHopMario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory3_TumbleHopRotMario;
    s16 i;
    f32 y;
    s32 wait;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory3_ModelFaceSet(model, mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[1]);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory3_ObjRotTo(obj, &end, 5);
    mstory3_ModelFaceSet(model, mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[0]);
    Hu3DMotionShiftSet(mstory3_ActorsMario[1].obj->model[1], HmfModelData[mstory3_ActorsMario[1].obj->motion[8]].motionNo, 0, 10, 0);
    wait = 35;
    if (mstory3_PlayerChrMario != 0) {
        wait = 30;
    }
    HuPrcSleep(wait);
    HuAudFXVolSet(CharFXPlay(0x28F, mstory3_RivalChrLowMario), 0x60);
    mstory3_ActorsMario[2].func = mstory3_TumbleFaceRivalMario;
    mstory3_ActorsMario[2].signal = 5;
}

// Keep Tumble turned to the rival.
void mstory3_TumbleFaceRivalMario(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjMario);
}

// Lower Tumble to height 100.
void mstory3_TumbleDescendMario(omObjData *obj) {
    while (TRUE) {
        s16 model = obj->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[obj->model[1]].pos.y = 100.0f;
    mstory3_TumbleFuncMario = mstory3_IdleStepMario;
}

const Vec mstory3_TumbleMoveAwayRotMario = { 0.0f, -135.0f, 0.0f };
// Tumble hops and turns away.
void mstory3_TumbleMoveAwayMario(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec end = mstory3_TumbleMoveAwayRotMario;
    s16 i;
    f32 y;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory3_ModelFaceSet(model, mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[1]);
    Hu3DMotionShiftSet(mstory3_ActorsMario[2].obj->model[1], HmfModelData[mstory3_ActorsMario[2].obj->motion[0]].motionNo, 0, 10, 2);
    for (i = 0; i < 15; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    mstory3_ObjRotTo(obj, &end, 10);
    mstory3_ActorsMario[2].func = mstory3_IdleStepMario;
    mstory3_ActorsMario[2].signal = 1;
}

const Vec mstory3_TumbleSettleRotMario = { 0.0f, -53.39f, 0.0f };
// Tumble turns, then keeps facing the player.
void mstory3_TumbleSettleMario(omObjData *obj) {
    Vec pos = mstory3_TumbleSettleRotMario;

    mstory3_ModelFaceSet(obj->model[1], mstory3_TumbleFaceSlotMario, mstory3_TumbleFaceAnimMario[0]);
    mstory3_ObjRotTo(obj, &pos, 10);
    while (TRUE) {
        mstory3_ObjFace(mstory3_ActorsMario[2].obj, mstory3_ActorsMario[0].obj);
        HuPrcVSleep();
    }
}

// Keep Tumble turned to the player.
void mstory3_TumbleFacePlayerMario(s32 obj) {
    mstory3_ObjFace(obj, mstory3_ActorsMario[0].obj);
}

extern Vec mstory3_StarPosMario;
extern const Vec mstory3_StarStartPosMario;
void mstory3_StarIdleMario();

// Create the Millennium Star and run its steps.
void mstory3_StarProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory3_StarActorMario.obj = obj;
    mstory3_StarActorMario.signal = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory3_ModelRootMario);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory3_StarPosMario = mstory3_StarStartPosMario;
    Hu3DModelPosSet(obj->model[1], mstory3_StarPosMario.x, mstory3_StarPosMario.y, mstory3_StarPosMario.z);
    Hu3DModelPosSet(obj->model[2], mstory3_StarPosMario.x, -5.0f, mstory3_StarPosMario.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory3_StarIdleMario);
    mstory3_StarActorMario.func = mstory3_IdleStepMario;
    while (1) {
        mstory3_StarActorMario.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the Star process; does nothing.
void mstory3_StarIdleMario(void) {
}

// Bob the Star up and down unless the script holds it still.
void mstory3_StarFloatMario(void) {
    f32 angle = 0.0f;
    omObjData *obj = mstory3_StarActorMario.obj;
    Vec pos;
    f32 y;

    pos.y = HmfModelData[obj->model[1]].pos.y;
    while (TRUE) {
        pos.x = HmfModelData[obj->model[1]].pos.x;
        pos.z = HmfModelData[obj->model[1]].pos.z;
        y = sindf(angle) * 25.0f + 25.0f;
        angle += 2.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (mstory3_StarHoldFMario != 1) {
            Hu3DModelPosSet(obj->model[1], pos.x, y + pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

// Keep the Star turned to the rival.
void mstory3_StarFaceRivalMario(s32 obj) {
    mstory3_ObjFace(obj, mstory3_RivalObjMario);
}

// Turn the Star to the front.
void mstory3_StarTurnAMario(omObjData *obj) {
    Vec pos = mstory3_FrontRotMario;

    mstory3_ObjRotTo(obj, &pos, 10);
    mstory3_StarFuncMario = mstory3_IdleStepMario;
}

// Turn Tumble's model, then stop the Star's step.
void mstory3_StarTurnBMario(void) {
    Vec pos = mstory3_StarTurnBRotMario;

    mstory3_ObjRotTo(mstory3_TumbleActorMario.obj, &pos, 10);
    mstory3_TumbleActorMario.func = mstory3_IdleStepMario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 signal;
    s32 motionSoundOn;
} mstory3_StampActorMario;
extern Vec mstory3_StampPosMario;
extern const Vec mstory3_StampStartPosMario;
void mstory3_StampKillMario();

// Create the Star Stamp model and its glow, and run their steps.
void mstory3_StampProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0xA, 0x14, 0x14, -1, NULL);
    mstory3_StampActorMario.obj = obj;
    mstory3_StampActorMario.signal = 0;
    mstory3_StampActorMario.func = mstory3_IdleStepMario;
    obj->model[1] = ModelRead3(0x1D0007, 0x20299);
    obj->model[2] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory3_StampPosMario = mstory3_StampStartPosMario;
    Hu3DModelPosSet(obj->model[1], mstory3_StampPosMario.x, mstory3_StampPosMario.y, mstory3_StampPosMario.z);
    HuParticleEmitterParamSet(obj->model[2], 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(obj->model[2], 60.0f);
    HuParticleFlagSet(obj->model[2], 1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    omPrcSetDestructor(0, mstory3_StampKillMario);
    while (1) {
        mstory3_StampActorMario.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the stamp process; does nothing.
void mstory3_StampKillMario(void) {
}

const Vec mstory3_StarTurnBRotMario = { 0.0f, -53.390015f, 0.0f };
const Vec mstory3_UnusedVecEndMario = { 0.0f, 0.0f, 0.0f };

const f32 mstory3_StarPosAWaluigi[] = { -100.0f, 0.0f, 350.0f };

const f32 mstory3_StarPosBWaluigi[] = { -100.0f, 0.0f, 150.0f };

const u32 mstory3_PlayerRotAWaluigi[] = { 0, 0x43226666, 0 };

const u32 mstory3_StarRotAWaluigi[] = { 0x41F00000, 0xC1A00000, 0 };

const u32 mstory3_TumbleRotAWaluigi[] = { 0, 0x43610000, 0 };

const u32 mstory3_StarRotBWaluigi[] = { 0, 0, 0 };

const u32 mstory3_TumbleRotBWaluigi[] = { 0xC0A00000, 0x43960000, 0 };

const f32 mstory3_TumbleRotCWaluigi[] = { -30.0f, 260.0f, 0.0f };

const u32 mstory3_TumbleRotDWaluigi[] = { 0, 0x43A00000, 0 };

const u32 mstory3_PlayerRotBWaluigi[] = { 0, 0, 0 };

const u32 mstory3_StarRotCWaluigi[] = { 0, 0xC1D40000, 0 };

const u32 mstory3_StarRotDWaluigi[] = { 0, 0, 0 };

const u32 mstory3_PlayerRotCWaluigi[] = { 0, 0x43340000, 0 };

const f32 mstory3_RivalJumpPosWaluigi[] = { 180.0f, 0.0f, 780.0f };

const u32 mstory3_RivalRotAWaluigi[] = { 0, 0xC321A8F6, 0 };

const u32 mstory3_KoopaRotAWaluigi[] = { 0, 0x42700000, 0 };

const u32 mstory3_PlayerMotionTblWaluigi[] = {
    62, 64, 65, 67, 72, 75, 76, 78, 82, 84, 85, 87, 91, 93, 94, 96, 101, 103, 104, 106, 110, 112, 113,
    115, 72, 75, 76, 78, 82, 84, 85, 87,
};
