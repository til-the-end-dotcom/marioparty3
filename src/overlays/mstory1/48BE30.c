#include "common.h"
#include "mstory1.h"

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

// Set up the screen, pick the scene by how many rivals are behind, and start it.
//
// Cast slots: 0 the player, 1 Tumble, 2 the rival, 3 Bowser, 4 Baby Bowser, 5 his copy, 6 the
// Millennium Star, 7 the stamp. Characters signal each other with the flags of their slot.
void mstory1_OvlEntry(void) {
    static void (*const scenes[])(void) = { mstory1_SceneWario, mstory1_SceneYoshi, mstory1_SceneDk };
    static const s32 flags[] = { 0x34, 0x36, 0x38 };
    omObjData *obj;
    s16 cnt;
    s16 order;
    s16 player;
    s16 scene;

    cnt = 0;
    for (order = 0; order < 4; order++) {
        for (player = 0; player < 4; player++) {
            if (order == GwPlayer[player].group) {
                mstory1_PlayerOrder[cnt] = player;
                cnt++;
                if (cnt >= 4) {
                    break;
                }
            }
        }
        if (cnt >= 4) {
            break;
        }
    }
    HmfSprInit(0x3C);
    omInitObjMan(0x1E, 0x1E);
    HuWinInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))mstory1_CameraApply);
    omSetStatBit(obj, 0xA0);
    mstory1_CameraApply(obj);
    omAddObj(0, 0, 0, -1, mstory1_MainUpdate);
    omAddObj(0, 0, 0, -1, (void (*)(omObjData *))mstory1_ExitWatch);
    mstory1_SceneryCreate();
    for (mstory1_PadNo = 0; mstory1_PadNo < 4; mstory1_PadNo++) {
        if (CheckControllerRead((s16)mstory1_PadNo) != 0) {
            break;
        }
    }
    if (mstory1_PadNo >= 4) {
        mstory1_PadNo = 0;
    }
    scene = GwPlayer[0].coin;
    if (GwPlayer[0].coin >= 3) {
        scene = 2;
    }
    scenes[scene]();
    if (_CheckFlag(flags[scene]) != 0) {
        mstory1_SeenF = 1;
    } else {
        _SetFlag(flags[scene]);
    }
    WipeCreateIn(2, 0x10);
}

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


extern Vec mstory1_PlayerTurn7Wario;
extern void (*mstory1_PlayerStepFuncWario)(void);
void mstory1_IdleStepWario(void);

extern Vec mstory1_PlayerTurn8Wario;
extern void (*mstory1_PlayerStepFuncWario)(void);

extern Vec mstory1_StarTurn2Wario;
extern void (*mstory1_StarStepFuncWario)(void);

extern Vec mstory1_TumbleGoal3Wario;
extern Vec mstory1_TumbleTurn10Wario;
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

// Run the scene: start the music, wait for the fade in, let Start skip a scene already seen,
// then fade out and leave.
void mstory1_MainUpdate(omObjData *obj) {
    s32 next = mstory1_SceneState;

    switch (next) {
        case 0:
            HuAudSeqPlay(0x26);
            next++;
            break;
        case 1:
            next += WipeStatGet() == 0;
            break;
        case 2:
            if (mstory1_SeenF == 1) {
                if (D_800D5558_main[mstory1_PadNo] & 0x1000) {
                    next++;
                }
            }
            break;
        case 3:
            WipeCreateOut(2, 0x14);
            HuAudSeqFadeOut(0x1E);
            next++;
            break;
        case 4:
            if (WipeStatGet() == 0) {
                HuWinAllKill();
                SLSaveCommon(1);
                omOvlReturnEx(1);
            }
            break;
    }
    mstory1_SceneState = next;
}

// Fade out and leave when another part of the game asks for it.
void mstory1_ExitWatch(omObjData *obj) {
    if (D_800D530C_main == 1) {
        if (mstory1_ExitStartedF == 0) {
            WipeCreateOut(2, 20);
            HuAudSeqFadeOut(30);
            mstory1_ExitStartedF = 1;
        } else if (WipeStatGet() == 0) {
            HuWinAllKill();
            SLSaveCommon(1);
            omOvlReturnEx(1);
        }
    }
}

// Create the backdrop: a picture of Peach's castle courtyard and a door model.
void mstory1_SceneryCreate(void) {
    mstory1_CourtyardSpr = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(mstory1_CourtyardSpr, 160, 120);
    espAttrSet(mstory1_CourtyardSpr, 0x4000);
    mstory1_DoorModel = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(mstory1_DoorModel, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(mstory1_DoorModel, 2, 0);
    Hu3DMotionAttrChange(mstory1_DoorModel, 1, 1);
}

// Hide the courtyard picture and the door.
void mstory1_SceneryHide(void) {
    Hu3DModelAttrChange(mstory1_DoorModel, 4, 4);
    espDispOff(mstory1_CourtyardSpr);
}

// Show the courtyard picture and the door.
void mstory1_SceneryShow(void) {
    Hu3DModelAttrChange(mstory1_DoorModel, 4, 0);
    espDispOn(mstory1_CourtyardSpr);
}

// Set the camera from its position, target and up vectors.
void mstory1_CameraApply(void) {
    D_800CE17C_main[0] = mstory1_CameraPos.x;
    D_800CE17C_main[1] = mstory1_CameraPos.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &mstory1_CameraPos, &mstory1_CameraTarget, &mstory1_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Ask for the scene to fade out and end.
void mstory1_ExitRequest(void) {
    mstory1_SceneState = 3;
}

// Start showing the Stamp Card with a new stamp (0 to 6).
void mstory1_StampCardStart(s32 place) {
    mstory1_StampCardStamp = place;
    mstory1_StampCardDoneF = 0;
    omAddPrcObj(mstory1_StampCardProc, 0x1000, 0x800, 0);
}

void mstory1_SceneryHide(void);
void mstory1_SceneryShow(void);
extern const s32 mstory1_StampPictureFiles[];
extern const s16 mstory1_StampPicturePos[][2];
extern s16 mstory1_StampCardSpr[];
extern s16 mstory1_StampCardMarkSpr[];
extern s16 mstory1_StampCardFadeSpr;
void mstory1_EmptyProcA(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);

// Process: show the Stamp Card with the stamps already owned, fade in the new one and ring it
// with sparkles. The seventh stamp also gets a white flash.
void mstory1_StampCardProc(void) {
    void *data;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    mstory1_StampCardSpr[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(mstory1_StampCardSpr[0], 0xA0, 0x78);
    espDispOff(mstory1_StampCardSpr[0]);
    for (j = 0; j < 7; j++) {
        mstory1_StampCardSpr[j + 1] = InitEspriteSlot(espFileLoad(mstory1_StampPictureFiles[j]), 0, 0);
        espPosSet(mstory1_StampCardSpr[j + 1], mstory1_StampPicturePos[j][0] + 0x30, mstory1_StampPicturePos[j][1] + 0x30);
        espAttrSet(mstory1_StampCardSpr[j + 1], 8);
        espDispOff(mstory1_StampCardSpr[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (j = 0; j < 8; j++) {
        mstory1_StampCardMarkSpr[j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
        x = mstory1_StampPicturePos[mstory1_StampCardStamp][0] + 0x30;
        y = mstory1_StampPicturePos[mstory1_StampCardStamp][1] + 0x30;
        angle = j * 45.0f;
        x = x + cosdf(angle) * 32.0f;
        y = y - sindf(angle) * 32.0f;
        espPosSet(mstory1_StampCardMarkSpr[j], x, y);
        espAttrSet(mstory1_StampCardMarkSpr[j], 0x1000);
        espColorSet(mstory1_StampCardMarkSpr[j], 0xFF, 0xFF, 0xC0);
        espAttrSet(mstory1_StampCardMarkSpr[j], 8);
        espScaleSet(mstory1_StampCardMarkSpr[j], 1.5f, 1.5f);
        espTPLvlSet(mstory1_StampCardMarkSpr[j], 0xFF);
        espDispOff(mstory1_StampCardMarkSpr[j]);
    }
    HuMemMemoryFreePerm(data);
    mstory1_StampCardFadeSpr = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(mstory1_StampCardFadeSpr, 0xA0, 0x78);
    espScaleSet(mstory1_StampCardFadeSpr, 40.0f, 30.0f);
    espAttrSet(mstory1_StampCardFadeSpr, 0);
    espDispOff(mstory1_StampCardFadeSpr);
    omPrcSetDestructor(0, mstory1_EmptyProcA);
    espDispOn(mstory1_StampCardFadeSpr);
    espTPLvlSet(mstory1_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory1_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory1_StampCardFadeSpr, 0x100);
    for (j = 0; j < mstory1_StampCardStamp; j++) {
        espDispOn(mstory1_StampCardSpr[j + 1]);
    }
    mstory1_SceneryHide();
    espDispOn(mstory1_StampCardSpr[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory1_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory1_StampCardFadeSpr);
    espTPLvlSet(mstory1_StampCardSpr[mstory1_StampCardStamp + 1], 0);
    espDispOn(mstory1_StampCardSpr[mstory1_StampCardStamp + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(mstory1_StampCardSpr[mstory1_StampCardStamp + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory1_StampCardSpr[mstory1_StampCardStamp + 1], 0xFF);
    espScaleSet(mstory1_StampCardSpr[mstory1_StampCardStamp + 1], 1.0f, 1.0f);
    HuAudFXPlay(0x131);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(mstory1_StampCardMarkSpr[j], 0, 0);
        espAnimTypeSet(mstory1_StampCardMarkSpr[j], 1);
        espDispOn(mstory1_StampCardMarkSpr[j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(mstory1_StampCardMarkSpr[j]);
    }
    if (mstory1_StampCardStamp != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        espDispOn(mstory1_StampCardFadeSpr);
        espTPLvlSet(mstory1_StampCardFadeSpr, 0);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory1_StampCardFadeSpr, j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espTPLvlSet(mstory1_StampCardFadeSpr, 0x100);
        HuPrcSleep(3);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory1_StampCardFadeSpr, 255.0f - j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espDispOff(mstory1_StampCardFadeSpr);
        HuPrcSleep(80);
    }
    espDispOn(mstory1_StampCardFadeSpr);
    espTPLvlSet(mstory1_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory1_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory1_StampCardFadeSpr, 0x100);
    espDispOff(mstory1_StampCardSpr[mstory1_StampCardStamp + 1]);
    espDispOff(mstory1_StampCardSpr[0]);
    mstory1_SceneryShow();
    HuPrcSleep(30);
    for (j = 0; j < mstory1_StampCardStamp; j++) {
        espDispOff(mstory1_StampCardSpr[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory1_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory1_StampCardFadeSpr);
    mstory1_StampCardDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Returns whether the Stamp Card has finished.
s32 mstory1_StampCardDoneGet(void) {
    return mstory1_StampCardDoneF;
}

// Does nothing.
void mstory1_EmptyProcA(void) {
}

// Unused.
void mstory1_EmptyProcB(void) {
}

// Restart a face animation on a model, or remove it with -1.
void mstory1_ModelFaceSet(s16 model, s16 faceLink, s16 motion) {
    MotionLinkWork *work;

    if (faceLink >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[faceLink];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Create the message window.
void mstory1_MesWinCreate(void) {
    mstory1_MesWin = HuWinStyledCreate(160, 194, 20);
    HuWinPadMaskSet(mstory1_MesWin, 1 << mstory1_PadNo);
    HuWinInsertMesSet(mstory1_MesWin, GwStory.unk1 + 0x1C00, 0);
}

// Open the message window.
void mstory1_MesWinShow(void) {
    HuWinMesClear(mstory1_MesWin);
    HuWinStyledOpen(mstory1_MesWin, 1);
}

// Close the message window.
void mstory1_MesWinHide(void) {
    HuWinStyledClose(mstory1_MesWin, 1);
}

// Show a message and wait for it.
void mstory1_MesSay(s32 mesNo) {
    HuWinMesSet(mstory1_MesWin, mesNo, -1, -1);
    while (HuWinStatGet(mstory1_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Show a message without waiting.
void mstory1_MesStart(s32 mesNum) {
    HuWinMesSet(mstory1_MesWin, mesNum, -1, -1);
}

// Wait for the message to finish.
void mstory1_MesWait(void) {
    while ((s16)HuWinStatGet(mstory1_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Returns -1 if the story mode player is the given character, else 0.
s32 mstory1_IsPlayerChr(s32 chr) {
    return -(chr == GwStory.unk1);
}

// Move a character to a point, turned the way it goes, with its shadow on the ground.
void mstory1_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames) {
    mstory1_ObjMoveToEx(obj, goal, frames, 1);
}

// Move a character to a point over some frames; if turn is set, turn it that way first. Its
// shadow stays on the ground.
void mstory1_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// As ObjMoveTo, but the shadow follows the height too. Unused.
void mstory1_ObjMoveToB(omObjData *obj, Vec *goal, s32 frames) {
    mstory1_ObjMoveToBEx(obj, goal, frames, 1);
}

// As ObjMoveToEx, but the shadow follows the height too. Unused.
void mstory1_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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
            Hu3DModelPosSet(obj->model[2], cur.x, cur.y, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    HuPrcVSleep();
}

// ObjMoveTo with the point given as three numbers.
void mstory1_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory1_ObjMoveTo(obj, &pos, frames);
}

// ObjMoveToEx with the point given as three numbers.
void mstory1_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory1_ObjMoveToEx(obj, &pos, frames, turn);
}

// ObjMoveToB with the point given as three numbers. Unused.
void mstory1_ObjMoveToBXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory1_ObjMoveToB(obj, &pos, frames);
}

// ObjMoveToBEx with the point given as three numbers. Unused.
void mstory1_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory1_ObjMoveToBEx(obj, &pos, frames, turn);
}

// Turn a character to a rotation over some frames, slowing down at the end.
void mstory1_ObjRotTo(omObjData *obj, Vec *rot, s32 frames) {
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

// Turn a character to a rotation given as three numbers.
void mstory1_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory1_ObjRotTo(obj, &pos, frames);
}

// Wait for a motion to finish.
void mstory1_MotionEndWait(s16 model) {
    HuPrcSleep(10);
    while (mstory1_MotionEndCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// Returns -1 when the model's motion has ended.
s32 mstory1_MotionEndCheck(s16 model) {
    f32 frame = Hu3DMotionShiftTimeGet(model);
    s32 ret = 0;

    if (frame == -1.0f) {
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            ret = -1;
        }
    }
    return ret;
}

// Move a character straight ahead for some frames. Unused.
void mstory1_ObjMoveForward(omObjData *obj, f32 speed, s16 frames) {
    f32 dx = speed * sindf(HmfModelData[obj->model[1]].rot.y);
    f32 dz = speed * cosdf(HmfModelData[obj->model[1]].rot.y);
    f32 i;

    for (i = 0.0f; i < frames; i += 1.0f) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[1]].pos.x += dx;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[1]].pos.z += dz;
        HuPrcVSleep();
    }
}


const s32 mstory1_StampPictureFiles[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };

const s16 mstory1_StampPicturePos[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};
