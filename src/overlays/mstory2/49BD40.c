#include "common.h"

extern u8 mstory2_PlayerVoiceChrWario;

extern s16 mstory2_ModelRootWario;
extern s16 mstory2_PlayerChrWario;
extern u16 mstory2_RivalChrWario;
void mstory2_VoiceProcWario(void);
void mstory2_ScriptProcWario(void);
void mstory2_PlayerProcWario(void);
void mstory2_RivalProcWario(void);
void mstory2_TumbleProcWario(void);
void mstory2_StarProcWario(void);
void mstory2_StarFloatWario(void);
void mstory2_StampProcWario(void);
void mstory2_MesWinCreate(void);

extern s16 mstory2_ModelRootYoshi;
extern s16 mstory2_PlayerChrYoshi;
extern u16 mstory2_RivalChrYoshi;
void mstory2_VoiceProcYoshi(void);
void mstory2_ScriptProcYoshi(void);
void mstory2_PlayerProcYoshi(void);
void mstory2_RivalProcYoshi(void);
void mstory2_TumbleProcYoshi(void);
void mstory2_StarProcYoshi(void);
void mstory2_StarFloatYoshi(void);
void mstory2_StampProcYoshi(void);

extern s16 mstory2_ModelRootDK;
extern s16 mstory2_PlayerChrDK;
extern u16 mstory2_RivalChrDK;
void mstory2_VoiceProcDK(void);
void mstory2_ScriptProcDK(void);
void mstory2_PlayerProcDK(void);
void mstory2_RivalProcDK(void);
void mstory2_TumbleProcDK(void);
void mstory2_StarProcDK(void);
void mstory2_StarFloatDK(void);
void mstory2_StampProcDK(void);

typedef struct MStoryVec4 {
    Vec v[4];
} MStoryVec4;
extern MStoryVec4 mstory2_ScriptOpenWarioRots;
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_MesSayName(s32);
void mstory2_ScriptMainWario(void);

void mstory2_IdleStepDK();

void mstory2_IdleStepYoshi();

void mstory2_IdleStepWario();

f32 HuCurveInterp(f32 *, f32 *, f32);


typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

struct UnkBufferHeader;
extern Vec mstory2_ScriptMainDKPathPoints[];
extern Vec mstory2_ScriptMainDKPathPoints2[];
extern Vec mstory2_Rot1;
extern Vec mstory2_Rot2;
extern Vec mstory2_Rot3;
extern Vec mstory2_Rot4;
extern Vec mstory2_Rot5;
extern Vec mstory2_Rot6;
extern Vec mstory2_Rot7;
extern s16 mstory2_ScriptFaceAnimDK[];
extern s16 mstory2_ScriptFaceAnimIdDK;
extern s16 mstory2_ScriptFaceSlotDK;
extern u8 mstory2_RivalVoiceChrDK;
void HuParticleFlagSet(s16, s32, s32);
void mstory2_ObjMoveArc(omObjData *, Vec *, s32, s32);
struct UnkBufferHeader *mstory2_PathCreateSceneYoshi(Vec *, s16);
void mstory2_PathEvalSceneYoshi(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeSceneYoshi(struct UnkBufferHeader *);
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ObjMoveTo(omObjData *, Vec *, s32);
void mstory2_MotionEndWait(s16);
void mstory2_TransitionStart(void);
void mstory2_ExitSetA(void);
void mstory2_PlayerHoldCardDK();
void mstory2_PlayerActADK();
void mstory2_TumbleMoveToDK();
void mstory2_StarFaceRivalDK();
void mstory2_RivalStepUpDK();
void mstory2_TumbleDescendDK();
void mstory2_StarTurnADK();
void mstory2_TumbleFacePlayerDK();
void mstory2_TumbleMoveAwayDK();
void mstory2_StarTurnBDK();
void mstory2_PlayerMoveADK();
void mstory2_RivalMoveADK();
void mstory2_PlayerMoveBDK();
void mstory2_RivalMoveBDK();
void mstory2_RivalActDK();

struct UnkBufferHeader;
typedef struct MStory2Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} MStory2Cast; // sizeof 0x14
extern Vec mstory2_ScriptMainYoshiPathPoints[];
extern Vec mstory2_ScriptMainYoshiPathPoints2[];
extern Vec mstory2_RotYoshi1;
extern Vec mstory2_RotYoshi2;
extern Vec mstory2_RotYoshi3;
extern Vec mstory2_RotYoshi4;
extern Vec mstory2_RotYoshi5;
extern Vec mstory2_RotYoshi6;
extern Vec mstory2_RotYoshi7;
extern s16 mstory2_ScriptFaceAnimYoshi[];
extern s16 mstory2_ScriptFaceAnimIdYoshi;
extern s16 mstory2_ScriptFaceSlotYoshi;
extern u8 mstory2_RivalVoiceChrYoshi;
struct UnkBufferHeader *mstory2_PathCreateSceneWario(Vec *, s16);
void mstory2_PathEvalSceneWario(struct UnkBufferHeader *, f32, Vec *);
void mstory2_PathFreeSceneWario(struct UnkBufferHeader *);
void mstory2_PlayerHoldCardYoshi();
void mstory2_PlayerActAYoshi();
void mstory2_TumbleMoveToYoshi();
void mstory2_StarFaceRivalYoshi();
void mstory2_RivalStepUpYoshi();
void mstory2_TumbleDescendYoshi();
void mstory2_StarTurnAYoshi();
void mstory2_TumbleFacePlayerYoshi();
void mstory2_TumbleMoveAwayYoshi();
void mstory2_StarTurnBYoshi();
void mstory2_PlayerMoveAYoshi();
void mstory2_RivalMoveAYoshi();
void mstory2_PlayerMoveBYoshi();
void mstory2_RivalMoveBYoshi();
void mstory2_RivalActYoshi();

extern s32 mstory2_MapShowDoneF;
extern s16 mstory2_SceneState;
extern u16 mstory2_BlackSpr;
extern s16 mstory2_MesWin;
extern s16 mstory2_TransitionModel;
extern MStory2Cast mstory2_ActorsWario[];
extern omObjData *mstory2_RivalObjWario;
extern s32 mstory2_RivalObjYoshi;
extern MStory2Cast mstory2_ActorsYoshi[];
extern MStory2Cast mstory2_ActorsDK[];
extern s32 mstory2_RivalObjDK;
extern s32 mstory2_ActorsPeach;
extern s32 mstory2_RivalObjPeach;

void mstory2_ObjFace(omObjData *arg0, omObjData *arg1);

void mstory2_SceneSetup(void);

void mstory2_ObjMoveToEx(omObjData *, Vec *, s32, s32);

extern u16 D_800D530C_main;

void mstory2_ExitStart(omObjData *);

void mstory2_ObjRotTo(omObjData *, Vec *, s32);

extern s32 mstory2_MapShowPlace;
void mstory2_MapShowProc(void);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern Vec mstory2_PlayerMoveBWarioDest;
extern void (*mstory2_StarStepFuncWario)(void);
void mstory2_IdleStepWario(void);

extern Vec mstory2_PlayerMoveBYoshiDest;
extern void (*mstory2_StarStepFuncYoshi)(void);
void mstory2_IdleStepYoshi(void);

extern Vec mstory2_PlayerMoveBDKDest;
extern void (*mstory2_StarStepFuncDK)(void);
void mstory2_IdleStepDK(void);

extern Vec mstory2_PlayerMoveBPeachDest;
extern void (*mstory2_StarStepFuncPeach)(void);
void mstory2_IdleStepPeach(void);

extern void (*mstory2_TumbleStepFuncWario)(void);

extern void (*mstory2_TumbleStepFuncYoshi)(void);

extern void (*mstory2_TumbleStepFuncDK)(void);

extern void (*mstory2_TumbleStepFuncPeach)(void);

void mstory2_ExitUpdate();

s32 mstory2_MotionEndCheck(s16 model);

typedef struct StoryObjState {
    omObjData *obj;
    void (*func)(omObjData *);
    s32 unk_08;
} StoryObjState;
extern StoryObjState mstory2_ScriptActorWario;
void mstory2_ScriptOpenWario(omObjData *);

extern StoryObjState mstory2_ScriptActorYoshi;
void mstory2_ScriptOpenYoshi(omObjData *);

extern StoryObjState mstory2_ScriptActorDK;
void mstory2_ScriptOpenDK(omObjData *);

extern StoryObjState mstory2_ScriptActorPeach;
void mstory2_ScriptOpenPeach(omObjData *);

void espAttrSet(u16, u16);

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorWario;
extern s16 mstory2_StarFloatStopFWario;

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorYoshi;
extern s16 mstory2_StarFloatStopFYoshi;

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarActorDK;
extern s16 mstory2_StarFloatStopFDK;

extern omObjData *mstory2_StarActorPeach;
extern s16 mstory2_StarFloatStopFPeach;

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory2_CameraPos;
extern Vec mstory2_CameraTarget;
extern Vec mstory2_CameraUp;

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

typedef struct MStory2Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ void (*func)(void);
} MStory2Actor;
extern Vec mstory2_StarTurnBYoshiPos;
extern MStory2Actor mstory2_ExtraActorYoshi;

extern Vec mstory2_StarTurnBDKPos;
extern MStory2Actor mstory2_ExtraActorDK;

extern Vec mstory2_StarTurnBPeachPos;
extern MStory2Actor mstory2_ExtraActorPeach;

extern void (*mstory2_RivalStepFuncWario)(void);

extern void (*mstory2_RivalStepFuncYoshi)(void);

extern void (*mstory2_RivalStepFuncDK)(void);

extern void (*mstory2_RivalStepFuncPeach)(void);

typedef struct MStory2ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
} MStory2ObjCtl;
extern MStory2ObjCtl mstory2_EndScriptActorEnd;
void mstory2_EndAsk(omObjData *);
void mstory2_EndScriptKill(void);

extern s16 mstory2_ExitType;
extern s16 mstory2_PlayerCoins;
void MgStoryNextGoto(void);
void SLSaveCommon(s32);

// Overlay entry point.
void mstory2_OvlEntry(void) {
    mstory2_SceneSetup();
}

// Set the light color.
void mstory2_LightSet(void) {
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
}

// Copy the view values to the camera.
void mstory2_CameraApply(void) {
    D_800CE17C_main[0] = mstory2_CameraPos.x;
    D_800CE17C_main[1] = mstory2_CameraPos.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &mstory2_CameraPos, &mstory2_CameraTarget, &mstory2_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Set up the screen and camera.
void mstory2_CameraInit(void) {
    omObjData *obj;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))mstory2_CameraApply);
    omSetStatBit(obj, 0xA0);
    ((void (*)(omObjData *))mstory2_CameraApply)(obj);
}

// Start the camera object.
void mstory2_ObjectsInit(void) {
    HuWinInit();
}

extern s16 mstory2_PlayerOrder[];
// List the players in group order.
void mstory2_PlayerOrderMake(void) {
    s16 g;
    s16 p;
    s16 n;

    n = 0;
    for (g = 0; g < 4; g++) {
        for (p = 0; p < 4; p++) {
            if (g == GwPlayer[p].group) {
                mstory2_PlayerOrder[n++] = p;
            }
            if (n >= 4) {
                break;
            }
        }
        if (n >= 4) {
            break;
        }
    }
}

extern const s32 mstory2_OpponentFlags[];
extern void (*const mstory2_SceneFuncs[])(void);
extern s16 mstory2_DebugEnabledF;
extern s16 mstory2_ControllerNo;
void mstory2_MainUpdate(omObjData *obj);
void mstory2_ExitWatch();
// Set up everything and start the scene for the current opponent.
void mstory2_SceneSetup(void) {
    HmfSprInit(0x20);
    omInitObjMan(0x20, 0x20);
    mstory2_LightSet();
    mstory2_CameraInit();
    mstory2_ObjectsInit();
    mstory2_PlayerOrderMake();
    mstory2_PlayerCoins = GwPlayer[0].coin;
    if (mstory2_PlayerCoins >= 5) {
        mstory2_PlayerCoins = 4;
    }
    omAddObj(0, 0, 0, -1, mstory2_MainUpdate);
    omAddObj(0, 0, 0, -1, mstory2_ExitWatch);
    mstory2_TransitionCreate();
    if (mstory2_PlayerCoins != 0) {
        if (_CheckFlag(mstory2_OpponentFlags[mstory2_PlayerCoins]) != 0) {
            mstory2_DebugEnabledF = 1;
        } else {
            _SetFlag(mstory2_OpponentFlags[mstory2_PlayerCoins]);
        }
    }
    for (mstory2_ControllerNo = 0; mstory2_ControllerNo < 4; mstory2_ControllerNo++) {
        if (CheckControllerRead(mstory2_ControllerNo) != 0) {
            break;
        }
    }
    if (mstory2_ControllerNo >= 4) {
        mstory2_ControllerNo = 0;
    }
    mstory2_SceneFuncs[mstory2_PlayerCoins]();
    WipeCreateIn(2, 0x10);
}

void mstory2_SceneEnd(void);
void mstory2_SceneWario(void);
void mstory2_SceneYoshi(void);
void mstory2_SceneDK(void);
void mstory2_ScenePeach(void);
void (*const mstory2_SceneFuncs[])(void) = {
    mstory2_SceneEnd, mstory2_SceneWario, mstory2_SceneYoshi, mstory2_SceneDK,
    mstory2_ScenePeach,
};

const s32 mstory2_OpponentFlags[] = { -1, 51, 53, 55, 57 };

// Count the scene through its fade and start states.
void mstory2_MainUpdate(omObjData *obj) {
    s16 next = mstory2_SceneState;

    switch (mstory2_SceneState) {
        case 0:
            HuAudSeqPlay(mstory2_PlayerCoins == 0 ? 0x2C : 0x26);
            next++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                next++;
            }
            break;
        case 2:
            if (mstory2_PlayerCoins != 0 && mstory2_DebugEnabledF == 1 && (D_800D5558_main[mstory2_ControllerNo] & 0x1000)) {
                next++;
            }
            break;
        case 4:
            mstory2_ExitType = 1;
        case 3:
        default:
            obj->func = mstory2_ExitStart;
            break;
    }
    mstory2_SceneState = next;
}

// Request the first way of leaving.
void mstory2_ExitSetA(void) {
    mstory2_SceneState = 3;
}

// Request the second way of leaving.
void mstory2_ExitSetB(void) {
    mstory2_SceneState = 4;
}

// Leave the overlay once the fade is done.
void mstory2_ExitUpdate(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0);
        HuWinAllKill();
        if (mstory2_ExitType == 0) {
            if (mstory2_PlayerCoins != 0) {
                SLSaveCommon(1);
            }
            omOvlReturnEx(1);
        } else if (mstory2_ExitType == 1) {
            MgStoryNextGoto();
        }
    }
}

// Start fading out.
void mstory2_ExitStart(omObjData *obj) {
    WipeCreateOut(2, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = mstory2_ExitUpdate;
}

// Start the exit when another part of the game asks for it.
void mstory2_ExitWatch(omObjData *arg0) {
    if (D_800D530C_main == 1) {
        arg0->func = mstory2_ExitStart;
    }
}

typedef struct {
    s16 v[4];
} MesWinBytes4;
typedef struct {
    MesWinBytes4 a;
    MesWinBytes4 b;
} MesWinBytes8;
extern const MesWinBytes4 mstory2_PadMaskNone;
extern const MesWinBytes4 mstory2_PadMaskEach;
// Create the message window.
void mstory2_MesWinCreate(void) {
    MesWinBytes8 t;

    t.a = mstory2_PadMaskNone;
    t.b = mstory2_PadMaskEach;
    mstory2_MesWin = HuWinStyledCreate(0xA0, 0xC2, 0x14);
    t.a.v[mstory2_ControllerNo] = -1;
    HuWinAttrChange(mstory2_MesWin, 2, 0);
    HuWinPadMaskSet(mstory2_MesWin, t.b.v[mstory2_ControllerNo]);
    HuWinComKeyGet(t.a.v[0], t.a.v[1], t.a.v[2], t.a.v[3]);
}

// Open the message window.
void mstory2_MesWinShow(void) {
    HuWinMesClear(mstory2_MesWin);
    HuWinStyledOpen(mstory2_MesWin, 1);
}

// Close the message window.
void mstory2_MesWinHide(void) {
    HuWinStyledClose(mstory2_MesWin, 1);
}

// Show a message and wait for it.
void mstory2_MesSay(s32 mesNo) {
    HuWinMesSet(mstory2_MesWin, mesNo, -1, -1);
    while (HuWinStatGet(mstory2_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Show a message with the character name filled in.
void mstory2_MesSayName(s32 mess) {
    HuWinMesSet(mstory2_MesWin, mess, -1, -1);
    HuWinInsertMesSet(mstory2_MesWin, GwStory.unk1 + 0x1C00, 0);
    while (HuWinStatGet(mstory2_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Return the choice the player made.
s16 mstory2_MesChoiceGet(void) {
    return HuWinChoiceWait(mstory2_MesWin, 0, 1);
}

// Show the dark sprite.
void mstory2_BlackDispOn(void) {
    espDispOn(mstory2_BlackSpr);
}

// Hide the dark sprite.
void mstory2_BlackDispOff(void) {
    espDispOff(mstory2_BlackSpr);
}

// Play the transition model from its start.
void mstory2_TransitionStart(void) {
    HuAudFXPlay(0x216);
    Hu3DMotionAttrChange(mstory2_TransitionModel, 4, 0);
    Hu3DMotionAttrChange(mstory2_TransitionModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory2_TransitionModel, 0.0f);
    Hu3DMotionSpeedSet(mstory2_TransitionModel, 2.0f);
}

// Hold the transition model at its end.
void mstory2_TransitionEnd(void) {
    Hu3DMotionAttrChange(mstory2_TransitionModel, 4, 4);
    Hu3DMotionAttrChange(mstory2_TransitionModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory2_TransitionModel, HmfModelData[mstory2_TransitionModel].unk40);
}

// Turn the transition model away.
void mstory2_TransitionSpin(void) {
    s16 i;

    i = 0;
    HmfModelData[mstory2_TransitionModel].rot.y += -10.6f;
    for (; i < 5; i++) {
        HmfModelData[mstory2_TransitionModel].rot.x += 17.84f;
        HuPrcVSleep();
    }
}

// Create the transition model and sprite.
void mstory2_TransitionCreate(void) {
    mstory2_BlackSpr = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(mstory2_BlackSpr, 160, 120);
    espAttrSet(mstory2_BlackSpr, 0x4000);
    mstory2_TransitionModel = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(mstory2_TransitionModel, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(mstory2_TransitionModel, 2, 0);
    Hu3DMotionAttrChange(mstory2_TransitionModel, 1, 1);
}

// Start the picture that points out one of the places.
void mstory2_MapShowStart(s32 place) {
    mstory2_MapShowPlace = place;
    mstory2_MapShowDoneF = 0;
    omAddPrcObj(mstory2_MapShowProc, 0x1000, 0x800, 0);
}

void mstory2_BlackDispOff(void);
void mstory2_BlackDispOn(void);
extern const s32 mstory2_MapPlaceImages[];
extern const s16 mstory2_MapPlacePos[][2];
extern s16 mstory2_MapPlaceSprs[];
extern s16 mstory2_MapMarkSprs[];
extern s16 mstory2_MapBackSpr;
void mstory2_EmptyProc(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);

// Show the places and highlight the chosen one.
void mstory2_MapShowProc(void) {
    void *data;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    mstory2_MapPlaceSprs[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(mstory2_MapPlaceSprs[0], 0xA0, 0x78);
    espDispOff(mstory2_MapPlaceSprs[0]);
    for (j = 0; j < 7; j++) {
        mstory2_MapPlaceSprs[j + 1] = InitEspriteSlot(espFileLoad(mstory2_MapPlaceImages[j]), 0, 0);
        espPosSet(mstory2_MapPlaceSprs[j + 1], mstory2_MapPlacePos[j][0] + 0x30, mstory2_MapPlacePos[j][1] + 0x30);
        espAttrSet(mstory2_MapPlaceSprs[j + 1], 8);
        espDispOff(mstory2_MapPlaceSprs[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (j = 0; j < 8; j++) {
        mstory2_MapMarkSprs[j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
        x = mstory2_MapPlacePos[mstory2_MapShowPlace][0] + 0x30;
        y = mstory2_MapPlacePos[mstory2_MapShowPlace][1] + 0x30;
        angle = j * 45.0f;
        x = x + cosdf(angle) * 32.0f;
        y = y - sindf(angle) * 32.0f;
        espPosSet(mstory2_MapMarkSprs[j], x, y);
        espAttrSet(mstory2_MapMarkSprs[j], 0x1000);
        espColorSet(mstory2_MapMarkSprs[j], 0xFF, 0xFF, 0xC0);
        espAttrSet(mstory2_MapMarkSprs[j], 8);
        espScaleSet(mstory2_MapMarkSprs[j], 1.5f, 1.5f);
        espTPLvlSet(mstory2_MapMarkSprs[j], 0xFF);
        espDispOff(mstory2_MapMarkSprs[j]);
    }
    HuMemMemoryFreePerm(data);
    mstory2_MapBackSpr = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(mstory2_MapBackSpr, 0xA0, 0x78);
    espScaleSet(mstory2_MapBackSpr, 40.0f, 30.0f);
    espAttrSet(mstory2_MapBackSpr, 0);
    espDispOff(mstory2_MapBackSpr);
    omPrcSetDestructor(0, mstory2_EmptyProc);
    espDispOn(mstory2_MapBackSpr);
    espTPLvlSet(mstory2_MapBackSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory2_MapBackSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory2_MapBackSpr, 0x100);
    for (j = 0; j < mstory2_MapShowPlace; j++) {
        espDispOn(mstory2_MapPlaceSprs[j + 1]);
    }
    mstory2_BlackDispOff();
    espDispOn(mstory2_MapPlaceSprs[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory2_MapBackSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory2_MapBackSpr);
    espTPLvlSet(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1], 0);
    espDispOn(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1], 0xFF);
    espScaleSet(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1], 1.0f, 1.0f);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(mstory2_MapMarkSprs[j], 0, 0);
        espAnimTypeSet(mstory2_MapMarkSprs[j], 1);
        espDispOn(mstory2_MapMarkSprs[j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(mstory2_MapMarkSprs[j]);
    }
    if (mstory2_MapShowPlace != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        espDispOn(mstory2_MapBackSpr);
        espTPLvlSet(mstory2_MapBackSpr, 0);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory2_MapBackSpr, j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espTPLvlSet(mstory2_MapBackSpr, 0x100);
        HuPrcSleep(3);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory2_MapBackSpr, 255.0f - j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espDispOff(mstory2_MapBackSpr);
        HuPrcSleep(80);
    }
    espDispOn(mstory2_MapBackSpr);
    espTPLvlSet(mstory2_MapBackSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory2_MapBackSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory2_MapBackSpr, 0x100);
    espDispOff(mstory2_MapPlaceSprs[mstory2_MapShowPlace + 1]);
    espDispOff(mstory2_MapPlaceSprs[0]);
    mstory2_BlackDispOn();
    HuPrcSleep(30);
    for (j = 0; j < mstory2_MapShowPlace; j++) {
        espDispOff(mstory2_MapPlaceSprs[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory2_MapBackSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory2_MapBackSpr);
    mstory2_MapShowDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Return 1 when the highlight is over.
s32 mstory2_MapShowDoneGet(void) {
    return mstory2_MapShowDoneF;
}

// Does nothing.
void mstory2_EmptyProc(void) {
}

// Set or remove the face animation of a model.
void mstory2_ModelFaceSet(s16 model, s16 index, s16 motion) {
    MotionLinkWork *work;

    if (index >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[index];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Move a character to a point.
void mstory2_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames) {
    mstory2_ObjMoveToEx(obj, goal, frames, 1);
}

// Move a character to a point, with a flag.
void mstory2_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;

    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest->x - start.x;
    diff.y = dest->y - start.y;
    diff.z = dest->z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        cur.y = t * step.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        if (obj->model[2] >= 0) {
            Hu3DModelPosSet(obj->model[2], cur.x, -5.0f, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest->x, -5.0f, dest->z);
    }
    HuPrcVSleep();
}

// Move a character to a point.
void mstory2_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory2_ObjMoveTo(obj, &pos, frames);
}

// Move a character to a point, with a flag.
void mstory2_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory2_ObjMoveToEx(obj, &pos, frames, turn);
}

// Turn a character to a rotation.
void mstory2_ObjRotTo(omObjData *obj, Vec *rot, s32 frames) {
    s16 model = obj->model[1];
    Vec start;
    Vec diff;
    Vec cur;
    f32 t;
    f32 angle;

    start.x = HmfModelData[model].rot.x;
    start.y = HmfModelData[model].rot.y;
    start.z = HmfModelData[model].rot.z;
    diff.x = rot->x - start.x;
    diff.y = rot->y - start.y;
    diff.z = rot->z - start.z;
    for (t = 0.0f; t < frames; t += 1.0f) {
        angle = 90.0f / frames * t;
        cur.x = sindf(angle) * diff.x + start.x;
        cur.y = sindf(angle) * diff.y + start.y;
        cur.z = sindf(angle) * diff.z + start.z;
        Hu3DModelRotSet(model, cur.x, cur.y, cur.z);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(model, rot->x, rot->y, rot->z);
    HuPrcVSleep();
}

// Turn a character to a rotation.
void mstory2_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory2_ObjRotTo(obj, &pos, frames);
}

// Wait for a motion to finish.
void mstory2_MotionEndWait(s16 model) {
    HuPrcSleep(10);
    while (mstory2_MotionEndCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// Return nonzero when a motion has finished.
s32 mstory2_MotionEndCheck(s16 model) {
    f32 frame = Hu3DMotionShiftTimeGet(model);
    s32 ret = 0;

    if (frame == -1.0f) {
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            ret = -1;
        }
    }
    return ret;
}

// Make a character jump forward.
void mstory2_ObjJump(omObjData *obj, f32 height, s32 time) {
    f32 dx;
    f32 dz;
    f32 t;
    s16 n;

    n = time;
    dx = height * sindf(HmfModelData[obj->model[1]].rot.y);
    dz = height * cosdf(HmfModelData[obj->model[1]].rot.y);
    for (t = 0.0f; t < n; t += 1.0f) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[1]].pos.x += dx;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[1]].pos.z += dz;
        HuPrcVSleep();
    }
}

// Move a character forward at a speed.
void mstory2_ObjWalk(omObjData *obj, f32 speed, s16 frames) {
    f32 dx;
    f32 dz;
    f32 i;

    dx = speed * sindf(HmfModelData[obj->model[1]].rot.y);
    dz = speed * cosdf(HmfModelData[obj->model[1]].rot.y);
    for (i = 0.0f; i < frames; i += 1.0f) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[1]].pos.x -= dx;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[1]].pos.z -= dz;
        HuPrcVSleep();
    }
}

// Turn one character toward another.
void mstory2_ObjFace(omObjData *arg0, omObjData *arg1) {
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

// Move a character along an arc to a point.
void mstory2_ObjMoveArc(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    Vec accel;
    s16 model;
    f32 t;
    f32 sx;
    f32 sy;
    f32 sz;

    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest->x - start.x;
    diff.y = dest->y - start.y;
    diff.z = dest->z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    sx = diff.x / t;
    accel.x = sx / 90.0f;
    sy = diff.y / t;
    accel.y = sy / 90.0f;
    sz = diff.z / t;
    accel.z = sz / 90.0f;
    step.x = sx;
    step.y = sy;
    step.z = sz;
    cur.x = start.x;
    cur.y = start.y;
    cur.z = start.z;
    for (t = 0.0f; t < frames; t += 1.0f) {
        if (t < 50.0f) {
            cur.x += step.x;
            cur.y += step.y;
            cur.z += step.z;
        } else {
            step.x += accel.x;
            cur.x = step.x + cur.x;
            step.y += accel.y;
            cur.y = step.y + cur.y;
            step.z += accel.z;
            cur.z = step.z + cur.z;
        }
        if (cur.x <= dest->x) {
            cur.x = dest->x;
            cur.y = dest->y;
            cur.z = dest->z;
            Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
            if (obj->model[2] >= 0) {
                Hu3DModelPosSet(obj->model[2], cur.x, cur.y - 5.0f, cur.z);
            }
            break;
        }
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        if (obj->model[2] >= 0) {
            Hu3DModelPosSet(obj->model[2], cur.x, cur.y - 5.0f, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest->x, dest->y - 5.0f, dest->z);
    }
    HuPrcVSleep();
}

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

const MesWinBytes4 mstory2_PadMaskNone = { { 0, 0, 0, 0 } };

const MesWinBytes4 mstory2_PadMaskEach = { { 1, 2, 4, 8 } };

const s32 mstory2_MapPlaceImages[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };

const s16 mstory2_MapPlacePos[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { 0, 0 },
};
