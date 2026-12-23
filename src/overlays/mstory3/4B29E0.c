#include "common.h"
#include "mstory3.h"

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
void mstory3_MesWinShow(void);
void mstory3_MesWinHide(void);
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
extern s16 mstory3_PlayerChrMario;
extern u16 mstory3_RivalChrMario;
extern u8 mstory3_RivalChrLowMario;
struct UnkBufferHeader *mstory3_PathCreate(Vec *, s32);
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

extern Vec mstory3_FrontRotMario;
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
extern Vec mstory3_StarTurnBRotMario;
extern MStory3Actor mstory3_TumbleActorMario;

extern void (*mstory3_RivalFuncMario)(void);

// Overlay entry point.
//
// Cast slots, Mario scene: 0 player, 1 rival, 2 Tumble, 3 Millennium Star, 4 stamp, 5 script.
// Waluigi scene: 0 player, 1 Daisy, 2 Waluigi, 3 Tumble, 4 Star, 5 Koopa, 6 and 7 the Baby
// Bowsers, 8 stamps, 9 dust cloud, 10 script.
void mstory3_OvlEntry(void) {
    mstory3_SceneSetup();
}

// Set the light color.
void mstory3_LightSet(void) {
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
}

// Copy the view values to the camera.
void mstory3_CameraApply(void) {
    D_800CE17C_main[0] = mstory3_CameraPos.x;
    D_800CE17C_main[1] = mstory3_CameraPos.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &mstory3_CameraPos, &mstory3_CameraTarget, &mstory3_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Set up the screen and camera.
void mstory3_CameraInit(void) {
    omObjData *obj;

    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))mstory3_CameraApply);
    omSetStatBit(obj, 0xA0);
    ((void (*)(omObjData *))mstory3_CameraApply)(obj);
}

// Start the camera object.
void mstory3_ObjectsInit(void) {
    HuWinInit();
}

extern s16 mstory3_PlayerOrder[];
// List the players in group order.
void mstory3_PlayerOrderMake(void) {
    s16 order;
    s16 player;
    s16 count;

    count = 0;
    for (order = 0; order < 4; order++) {
        for (player = 0; player < 4; player++) {
            if (order == GwPlayer[player].group) {
                mstory3_PlayerOrder[count++] = player;
            }
            if (count >= 4) {
                break;
            }
        }
        if (count >= 4) {
            break;
        }
    }
}

void mstory3_MainUpdate(omObjData *obj);
void mstory3_ExitWatch();
extern s32 mstory3_SceneFlags[];
extern void (*mstory3_SceneFuncs[])(void);
extern s16 mstory3_SkipAllowedF;
extern s16 mstory3_ControllerNo;
// Set up everything and start a scene. The player's story step, kept in the first player's coin
// count, picks it: 0 is the Waluigi scene, anything higher the Mario scene.
void mstory3_SceneSetup(void) {
    s16 n;

    HmfSprInit(0x20);
    omInitObjMan(0x20, 0x20);
    mstory3_LightSet();
    mstory3_CameraInit();
    mstory3_ObjectsInit();
    mstory3_PlayerOrderMake();
    n = GwPlayer[0].coin;
    if (GwPlayer[0].coin >= 2) {
        n = 1;
    }
    omAddObj(0, 0, 0, -1, mstory3_MainUpdate);
    omAddObj(0, 0, 0, -1, mstory3_ExitWatch);
    mstory3_SceneryCreate();
    if (_CheckFlag(mstory3_SceneFlags[n]) != 0) {
        mstory3_SkipAllowedF = 1;
    } else {
        _SetFlag(mstory3_SceneFlags[n]);
    }
    for (mstory3_ControllerNo = 0; mstory3_ControllerNo < 4; mstory3_ControllerNo++) {
        if (CheckControllerRead(mstory3_ControllerNo) != 0) {
            break;
        }
    }
    if (mstory3_ControllerNo >= 4) {
        mstory3_ControllerNo = 0;
    }
    mstory3_SceneFuncs[n]();
    WipeCreateIn(2, 0x10);
}

// Run the scene: start the music, wait for the fade in, let Start skip a scene already seen,
// then start leaving.
void mstory3_MainUpdate(omObjData *obj) {
    s16 next = mstory3_SceneState;

    switch (mstory3_SceneState) {
        case 0:
            HuAudSeqPlay(0x26);
            next++;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                next++;
            }
            break;
        case 2:
            if (mstory3_SkipAllowedF == 1 && (HuPadBtnDown[mstory3_ControllerNo] & 0x1000)) {
                next++;
            }
            break;
        case 3:
            obj->func = mstory3_ExitStart;
            next++;
            break;
        default:
            obj->func = mstory3_ExitStart;
            break;
    }
    mstory3_SceneState = next;
}

// Ask to fade out and leave the overlay.
void mstory3_ExitRequest(void) {
    mstory3_SceneState = 3;
}

// Leave the overlay once the fade is done.
void mstory3_ExitUpdate(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0U);
        HuWinAllKill();
        SLSaveCommon(1);
        omOvlReturnEx(1);
    }
}

// Start fading out.
void mstory3_ExitStart(omObjData *obj) {
    WipeCreateOut(2, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = mstory3_ExitUpdate;
}

// Start the exit when another part of the game asks for it.
void mstory3_ExitWatch(omObjData *obj) {
    if (omSysExitReq == 1) {
        obj->func = mstory3_ExitStart;
    }
}

typedef struct {
    s16 v[4];
} MStory3PadMask4;
typedef struct {
    MStory3PadMask4 a;
    MStory3PadMask4 b;
} MStory3PadMask8;
extern MStory3PadMask4 mstory3_PadMaskNone;
extern MStory3PadMask4 mstory3_PadMaskEach;
// Create the message window.
void mstory3_MesWinCreate(void) {
    MStory3PadMask8 masks;

    masks.a = mstory3_PadMaskNone;
    masks.b = mstory3_PadMaskEach;
    mstory3_MesWin = HuWinStyledCreate(0xA0, 0xC2, 0x14);
    masks.a.v[mstory3_ControllerNo] = -1;
    HuWinAttrChange(mstory3_MesWin, 2, 0);
    HuWinPadMaskSet(mstory3_MesWin, masks.b.v[mstory3_ControllerNo]);
    HuWinComKeyGet(masks.a.v[0], masks.a.v[1], masks.a.v[2], masks.a.v[3]);
}

// Open the message window.
void mstory3_MesWinShow(void) {
    HuWinMesClear(mstory3_MesWin);
    HuWinStyledOpen(mstory3_MesWin, 1);
}

// Close the message window.
void mstory3_MesWinHide(void) {
    HuWinStyledClose(mstory3_MesWin, 1);
}

// Show a message and wait for it.
void mstory3_MesSay(s32 mesNo) {
    HuWinMesSet(mstory3_MesWin, mesNo, -1, -1);
    while (HuWinStatGet(mstory3_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Show a message with the character name filled in.
void mstory3_MesSayName(s32 mess) {
    HuWinMesSet(mstory3_MesWin, mess, -1, -1);
    HuWinInsertMesSet(mstory3_MesWin, GwStory.chr + 0x1C00, 0);
    while (HuWinStatGet(mstory3_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Return the choice the player made.
s16 mstory3_MesChoiceGet(void) {
    return HuWinChoiceWait(mstory3_MesWin, 0, 1);
}

// Show the courtyard picture.
void mstory3_CourtyardShow(void) {
    espDispOn(mstory3_CourtyardSpr);
}

// Hide the courtyard picture.
void mstory3_CourtyardHide(void) {
    espDispOff(mstory3_CourtyardSpr);
}

// Play the door model from its start, with its sound.
void mstory3_DoorOpen(void) {
    Hu3DMotionAttrChange(mstory3_DoorModel, 4, 0);
    Hu3DMotionAttrChange(mstory3_DoorModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory3_DoorModel, 0.0f);
    Hu3DMotionSpeedSet(mstory3_DoorModel, 2.0f);
}

// Hold the door model on its last frame.
void mstory3_DoorHoldOpen(void) {
    Hu3DMotionAttrChange(mstory3_DoorModel, 4, 4);
    Hu3DMotionAttrChange(mstory3_DoorModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory3_DoorModel, HmfModelData[mstory3_DoorModel].motionTime);
}

// Turn and tip the door model over a few frames.
void mstory3_DoorSpin(void) {
    s16 i;

    i = 0;
    HmfModelData[mstory3_DoorModel].rot.y += -10.6f;
    for (; i < 5; i++) {
        HmfModelData[mstory3_DoorModel].rot.x += 17.84f;
        HuPrcVSleep();
    }
}

// Create the backdrop: a picture of Peach's castle courtyard and a door model.
void mstory3_SceneryCreate(void) {
    mstory3_CourtyardSpr = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(mstory3_CourtyardSpr, 160, 120);
    espAttrSet(mstory3_CourtyardSpr, 0x4000);
    mstory3_DoorModel = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(mstory3_DoorModel, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(mstory3_DoorModel, 2, 0);
    Hu3DMotionAttrChange(mstory3_DoorModel, 1, 1);
}

// Start showing the Stamp Card with a new stamp (0 to 6).
void mstory3_StampCardStart(s32 place) {
    mstory3_StampCardStamp = place;
    mstory3_StampCardDoneF = 0;
    omAddPrcObj(mstory3_StampCardProc, 0x1000, 0x800, 0);
}

void mstory3_CourtyardHide(void);
void mstory3_CourtyardShow(void);
extern s32 mstory3_StampPictureFiles[];
extern s16 mstory3_StampPicturePos[][2];
extern s16 mstory3_StampPictureSprs[];
extern s16 mstory3_StampCardSparkleSprs[];
extern s16 mstory3_StampCardFadeSpr;
void mstory3_EmptyProc(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);

// Process: show the Stamp Card with the stamps already owned, fade in the new one and ring it
// with sparkles.
void mstory3_StampCardProc(void) {
    void *data;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    mstory3_StampPictureSprs[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(mstory3_StampPictureSprs[0], 0xA0, 0x78);
    espDispOff(mstory3_StampPictureSprs[0]);
    for (j = 0; j < 7; j++) {
        mstory3_StampPictureSprs[j + 1] = InitEspriteSlot(espFileLoad(mstory3_StampPictureFiles[j]), 0, 0);
        espPosSet(mstory3_StampPictureSprs[j + 1], mstory3_StampPicturePos[j][0] + 0x30, mstory3_StampPicturePos[j][1] + 0x30);
        espAttrSet(mstory3_StampPictureSprs[j + 1], 8);
        espDispOff(mstory3_StampPictureSprs[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (j = 0; j < 8; j++) {
        mstory3_StampCardSparkleSprs[j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
        x = mstory3_StampPicturePos[mstory3_StampCardStamp][0] + 0x30;
        y = mstory3_StampPicturePos[mstory3_StampCardStamp][1] + 0x30;
        angle = j * 45.0f;
        x = x + cosdf(angle) * 32.0f;
        y = y - sindf(angle) * 32.0f;
        espPosSet(mstory3_StampCardSparkleSprs[j], x, y);
        espAttrSet(mstory3_StampCardSparkleSprs[j], 0x1000);
        espColorSet(mstory3_StampCardSparkleSprs[j], 0xFF, 0xFF, 0xC0);
        espAttrSet(mstory3_StampCardSparkleSprs[j], 8);
        espScaleSet(mstory3_StampCardSparkleSprs[j], 1.5f, 1.5f);
        espTPLvlSet(mstory3_StampCardSparkleSprs[j], 0xFF);
        espDispOff(mstory3_StampCardSparkleSprs[j]);
    }
    HuMemMemoryFreePerm(data);
    mstory3_StampCardFadeSpr = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(mstory3_StampCardFadeSpr, 0xA0, 0x78);
    espScaleSet(mstory3_StampCardFadeSpr, 40.0f, 30.0f);
    espAttrSet(mstory3_StampCardFadeSpr, 0);
    espDispOff(mstory3_StampCardFadeSpr);
    omPrcSetDestructor(0, mstory3_EmptyProc);
    espDispOn(mstory3_StampCardFadeSpr);
    espTPLvlSet(mstory3_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory3_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory3_StampCardFadeSpr, 0x100);
    for (j = 0; j < mstory3_StampCardStamp; j++) {
        espDispOn(mstory3_StampPictureSprs[j + 1]);
    }
    mstory3_CourtyardHide();
    espDispOn(mstory3_StampPictureSprs[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory3_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory3_StampCardFadeSpr);
    espTPLvlSet(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1], 0);
    espDispOn(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1], 0xFF);
    espScaleSet(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1], 1.0f, 1.0f);
    HuAudFXPlay(0x131);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(mstory3_StampCardSparkleSprs[j], 0, 0);
        espAnimTypeSet(mstory3_StampCardSparkleSprs[j], 1);
        espDispOn(mstory3_StampCardSparkleSprs[j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(mstory3_StampCardSparkleSprs[j]);
    }
    if (mstory3_StampCardStamp != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        espDispOn(mstory3_StampCardFadeSpr);
        espTPLvlSet(mstory3_StampCardFadeSpr, 0);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory3_StampCardFadeSpr, j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espTPLvlSet(mstory3_StampCardFadeSpr, 0x100);
        HuPrcSleep(3);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory3_StampCardFadeSpr, 255.0f - j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espDispOff(mstory3_StampCardFadeSpr);
        HuPrcSleep(80);
    }
    espDispOn(mstory3_StampCardFadeSpr);
    espTPLvlSet(mstory3_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory3_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory3_StampCardFadeSpr, 0x100);
    espDispOff(mstory3_StampPictureSprs[mstory3_StampCardStamp + 1]);
    espDispOff(mstory3_StampPictureSprs[0]);
    mstory3_CourtyardShow();
    HuPrcSleep(30);
    for (j = 0; j < mstory3_StampCardStamp; j++) {
        espDispOff(mstory3_StampPictureSprs[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory3_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory3_StampCardFadeSpr);
    mstory3_StampCardDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Returns whether the Stamp Card has finished.
s32 mstory3_StampCardDoneGet(void) {
    return mstory3_StampCardDoneF;
}

// Does nothing.
void mstory3_EmptyProc(void) {
}

// Set or remove the face animation of a model.
void mstory3_ModelFaceSet(s16 model, s16 faceSlot, s16 motion) {
    MotionLinkWork *work;

    if (faceSlot >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[faceSlot];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Move a character to a point, turned the way it goes, with its shadow on the ground.
void mstory3_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames) {
    mstory3_ObjMoveToEx(obj, goal, frames, 1);
}

// Move a character to a point over some frames; if turn is set, turn it that way first. Its
// shadow stays on the ground.
void mstory3_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// ObjMoveTo with the point given as three numbers.
void mstory3_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory3_ObjMoveTo(obj, &pos, frames);
}

// ObjMoveToEx with the point given as three numbers.
void mstory3_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory3_ObjMoveToEx(obj, &pos, frames, turn);
}

// Turn a character to a rotation over some frames, slowing down at the end.
void mstory3_ObjRotTo(omObjData *obj, Vec *rot, s32 frames) {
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

// ObjRotTo with the rotation given as three numbers.
void mstory3_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory3_ObjRotTo(obj, &pos, frames);
}

// Wait for a motion to finish.
void mstory3_MotionEndWait(s16 model) {
    HuPrcSleep(10);
    while (mstory3_MotionEndCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// Return nonzero when a motion has finished.
s32 mstory3_MotionEndCheck(s16 model) {
    f32 frame = Hu3DMotionShiftTimeGet(model);
    s32 ret = 0;

    if (frame == -1.0f) {
        if (Hu3DMotionData[HmfModelData[model].motionNo].unk02 <= HmfModelData[model].motionTime) {
            ret = -1;
        }
    }
    return ret;
}

// Move a character and its shadow straight ahead at a speed for some frames.
void mstory3_ObjStepForward(omObjData *obj, f32 speed, s32 frames) {
    f32 dx;
    f32 dz;
    f32 t;
    s16 count;

    count = frames;
    dx = speed * sindf(HmfModelData[obj->model[1]].rot.y);
    dz = speed * cosdf(HmfModelData[obj->model[1]].rot.y);
    for (t = 0.0f; t < count; t += 1.0f) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[1]].pos.x += dx;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[1]].pos.z += dz;
        HuPrcVSleep();
    }
}

// Move a character and its shadow straight back for some frames.
void mstory3_ObjStepBack(omObjData *obj, f32 speed, s16 frames) {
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
void mstory3_ObjFace(omObjData *obj, omObjData *target) {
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

// Move a character to a point, second way: the shadow follows 5 units below.
void mstory3_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// Move a character toward a point that lies toward -x: at a steady speed for 50 frames, then
// faster and faster until it gets there.
void mstory3_ObjMoveArc(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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
