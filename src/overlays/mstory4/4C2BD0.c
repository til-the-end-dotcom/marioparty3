#include "common.h"
#include "mstory4.h"
f32 Hu3DMotionShiftTimeGet(s16);

typedef struct Unk {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s16 (*unk_04)[2];
} Unk; // sizeof 0x8
extern const Unk mstory4_DotList[6];
extern const s32 mstory4_DotGroupSizeList[];
extern s16 mstory4_DotSpr[];
extern s16 mstory4_DotSprId;
extern s16 mstory4_ParticleModel;

extern Vec mstory4_TumbleRotWaluigi1;
extern Vec mstory4_TumbleRotWaluigi3;
extern Vec mstory4_TumbleRotWaluigi4;
extern Vec mstory4_TumbleRotWaluigi5;
extern Vec mstory4_TumbleRotWaluigi6;
extern Vec mstory4_TumbleRotWaluigi7;
extern Vec mstory4_TumblePosWaluigi1;
extern Vec mstory4_TumblePosWaluigi2;
extern Vec mstory4_TumbleRotWaluigi8;
extern Vec mstory4_TumbleRotWaluigi9;

extern Vec mstory4_StarFlyOffset;
extern void (*mstory4_StarStepFuncEnding)(void);

typedef struct PtclEnt {
    /* 0x00 */ u8 r, g, b, a;
    /* 0x04 */ f32 life;
    /* 0x08 */ f32 scale;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ f32 frame;
    /* 0x28 */ f32 anim;
    /* 0x2C */ char unk2C[4];
} PtclEnt; // sizeof 0x30
typedef struct PtclWork {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 tick;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 decay;
    /* 0x0C */ f32 decayDiv;
    /* 0x10 */ char unk10[0x48];
    /* 0x58 */ PtclEnt *entries;
} PtclWork;
extern u8 mstory4_SparkScaleList[];

extern s32 mstory4_VoiceHandle;

extern s32 mstory4_EndPictureFiles[];

extern Vec mstory4_TumblePosEnding1;

extern s32 mstory4_WinnerSprList[];
extern s16 mstory4_WinnerPosList[][2];
extern s16 mstory4_WinnerPosOffsetList[];
extern u16 mstory4_WinnerSpr[];

extern s16 mstory4_StageModelWaluigi;
void mstory4_PlayerProcWaluigi(void);
void mstory4_TumbleProcWaluigi(void);
void mstory4_RivalProcWaluigi(void);
void mstory4_StarProcWaluigi(void);
void mstory4_StarFloatWaluigi(void);
void mstory4_StampProcWaluigi(void);
void mstory4_VoiceProcWaluigi(void);

extern s16 mstory4_StageModelEnding;
void mstory4_PlayerProcEnding(void);
void mstory4_TumbleProcEnding(void);
void mstory4_StarProcEnding(void);
void mstory4_LightFloatEnding(void);
void mstory4_StarFloatEnding(void);
void mstory4_ScriptProc(void);
void mstory4_VoiceProcEnding(void);

void mstory4_TumbleStep1Waluigi();
void mstory4_VoiceStartWaluigi(s32, s32);
void mstory4_VoiceStopWaluigi(s32);
extern s16 mstory4_TumbleFaceAnim2Waluigi;

f32 HuCurveInterp(f32 *, f32 *, f32);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

typedef struct ParticleEntry {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ char unk08[0x28];
} ParticleEntry; // sizeof 0x30

typedef struct ParticleSetup {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0xA];
    /* 0x10 */ f32 range;
    /* 0x14 */ f32 timer;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec pos;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ ParticleEntry *entries;
} ParticleSetup;

typedef struct ParticleHmf {
    /* 0x00 */ char unk00[0x1A];
    /* 0x1A */ s16 count;
} ParticleHmf;

s32 mstory4_ParticleEmit(s16 modelId, f32 x, f32 y, f32 z);

void mstory4_ParticleObjUpdate(omObjData *obj);
s16 mstory4_ParticleModelCreate(s32 dataNum, s32 attr);

s16 mstory4_ParticleHmfCreate(s32 dataNum, s32 attr);
void mstory4_ParticleHook(s16);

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

extern s32 mstory4_StampCardDoneF;
extern s32 mstory4_SceneState;
extern s16 mstory4_MesWin;
extern s16 mstory4_DoorModel;
extern u16 mstory4_CourtyardSpr;

void mstory4_ObjMoveToEx(omObjData *, Vec *, s32, s32);

void mstory4_ObjMoveToBEx(omObjData *, Vec *, s32, s32);

void HuParticleFlagSet(s32, s32, s32);

extern u16 mstory4_EndPictureSprs[];

void mstory4_ObjRotTo(omObjData *, Vec *, s32);

extern s32 mstory4_StampCardStamp;
void mstory4_StampCardProc(void);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern Vec mstory4_PlayerRotWaluigi6;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);
void mstory4_IdleStepWaluigi(void);

extern Vec mstory4_PlayerRotWaluigi7;
extern void (*mstory4_PlayerStepFuncWaluigi)(void);

extern Vec mstory4_StarRotWaluigi2;
extern void (*mstory4_StarStepFuncWaluigi)(void);

extern Vec mstory4_TumbleRotWaluigi10;
extern Vec mstory4_TumblePosWaluigi3;
extern void (*mstory4_TumbleStepFuncWaluigi)();

void espTPLvlSet(u16, s16);

extern void (*mstory4_PlayerStepFuncEnding)(void);

extern void (*mstory4_TumbleStepFuncEnding)(void);

extern u16 mstory4_EndPictureSprLast;
extern s16 mstory4_EndPictureSprIdLast;

s32 mstory4_MotionEndCheck(s16 model);

typedef struct UnkModel {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x14];
    /* 0x18 */ omObjData *obj2;
} UnkModel; // sizeof 0x1C

typedef struct MStory4SeCast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 voiceOn;
    /* 0x10 */ s32 voiceSe;
    /* 0x14 */ s32 voiceHandle;
} MStory4SeCast; // sizeof 0x18
extern MStory4SeCast mstory4_CastEnding[];

extern s16 mstory4_TumbleFaceSlotWaluigi;
extern s16 mstory4_TumbleFaceAnim3Waluigi;

extern s16 mstory4_TumbleFaceAnim4Waluigi;

void espAttrSet(u16, u16);

extern s32 mstory4_StarFloatFWaluigi;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_StarScriptWaluigi;

extern s32 mstory4_StarFloatF;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 flags;
    s32 voiceOn;
} mstory4_StarScriptEnding;
extern s32 mstory4_StarFloatStopF;

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory4_CameraEye;
extern Vec mstory4_CameraTarget;
extern Vec mstory4_CameraUp;

typedef struct MStory4SeSlot {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} MStory4SeSlot; // sizeof 0x18
extern MStory4SeSlot mstory4_VoiceEnding[];

extern s32 mstory4_PadNo;

typedef struct MStory4ModelWork {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
} MStory4ModelWork;

typedef struct MStory4Sound {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} MStory4Sound; // sizeof 0x18
extern MStory4Sound mstory4_VoiceWaluigi[];

typedef struct MStory4ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} MStory4ObjCtl;
extern MStory4ObjCtl mstory4_ScriptSlot;
void mstory4_ScriptStep1(omObjData *);

extern omObjData *mstory4_TumbleObj;

typedef struct MStory4PosWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ Vec pos;
} MStory4PosWork;
void mstory4_FireworkProc(void);

extern s16 mstory4_EndPictureSprIds[];

extern u16 mstory4_RayBurstSprs[2][2];
extern s16 mstory4_RayBurstSprId;

extern s32 mstory4_PlayerOrder[];
extern s32 mstory4_SeenF;
void mstory4_CameraApply();
void mstory4_MainUpdate(omObjData *);
void mstory4_ExitWatch();
void mstory4_SceneryCreate();
void mstory4_SceneWaluigi(void);
void mstory4_SceneEnding(void);

// Set up the screen and start the scene picked by the player's story step (kept in the first
// player's coin count): 0 is the Waluigi scene, anything higher the ending.
//
// Cast slots, Waluigi scene: 0 player, 1 Tumble, 2 Waluigi, 3 Millennium Star, 4 Star Stamp.
// The ending: 0 player, 1 Tumble, 2 Millennium Star, 3 script.
void mstory4_OvlEntry(void) {
    static void (*const funcs[])(void) = { mstory4_SceneWaluigi, mstory4_SceneEnding };
    static const s32 flags[] = { 0x3E, 0x3F };
    omObjData *obj;
    s16 count;
    s16 order;
    s16 player;
    s16 scene;

    count = 0;
    for (order = 0; order < 4; order++) {
        for (player = 0; player < 4; player++) {
            if (order == GwPlayer[player].group) {
                mstory4_PlayerOrder[count] = player;
                count++;
                if (count >= 4) {
                    break;
                }
            }
        }
        if (count >= 4) {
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
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))mstory4_CameraApply);
    omSetStatBit(obj, 0xA0);
    mstory4_CameraApply(obj);
    omAddObj(0, 0, 0, -1, mstory4_MainUpdate);
    omAddObj(0, 0, 0, -1, (void (*)(omObjData *))mstory4_ExitWatch);
    mstory4_SceneryCreate();
    for (mstory4_PadNo = 0; mstory4_PadNo < 4; mstory4_PadNo++) {
        if (CheckControllerRead((s16)mstory4_PadNo) != 0) {
            break;
        }
    }
    if (mstory4_PadNo >= 4) {
        mstory4_PadNo = 0;
    }
    scene = GwPlayer[0].coin;
    if (GwPlayer[0].coin >= 2) {
        scene = 1;
    }
    funcs[scene]();
    if (_CheckFlag(flags[scene]) != 0) {
        mstory4_SeenF = 1;
    } else {
        _SetFlag(flags[scene]);
    }
    WipeCreateIn(2, 0x10);
}

extern s32 mstory4_CameraMode;
// Run the scene: start the music, wait for the fade in, let Start skip a scene already seen,
// then fade out and leave.
void mstory4_MainUpdate(omObjData *obj) {
    s32 next = mstory4_SceneState;

    switch (next) {
        case 0:
            HuAudSeqPlay(0x26);
            next++;
            break;
        case 1:
            next += WipeStatGet() == 0;
            break;
        case 2:
            if (mstory4_SeenF == 1) {
                if (HuPadBtnDown[mstory4_PadNo] & 0x1000) {
                    next++;
                }
            }
            break;
        case 3:
            if (GwPlayer[0].coin == 0) {
                WipeCreateOut(2, 0x14);
            } else {
                WipeCreateOut(0xB, 0x14);
            }
            next++;
            break;
        case 4:
            if (WipeStatGet() == 0) {
                if (mstory4_CameraMode == 1) {
                    MBDBackKill();
                    MBDBackClose();
                }
                HuWinAllKill();
                SLSaveCommon(1);
                omOvlReturnEx(1);
            }
            break;
    }
    mstory4_SceneState = next;
}

extern s8 mstory4_ExitStartedF;

// Fade out and leave when another part of the game asks for it.
void mstory4_ExitWatch(void) {
    s32 type;

    if (omSysExitReq == 1) {
        if (mstory4_ExitStartedF == 0) {
            if (GwPlayer[0].coin == 0) {
                WipeCreateOut(2, 20);
            } else {
                WipeCreateOut(11, 20);
            }
            mstory4_ExitStartedF = 1;
        } else if (WipeStatGet() == 0) {
            HuWinAllKill();
            if (mstory4_CameraMode == 1) {
                MBDBackKill();
                MBDBackClose();
            }
            SLSaveCommon(1);
            omOvlReturnEx(1);
        }
    }
}

// Play the door model from its start, with its sound.
void mstory4_DoorOpen(void) {
    Hu3DMotionAttrChange(mstory4_DoorModel, 4, 0);
    Hu3DMotionAttrChange(mstory4_DoorModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory4_DoorModel, 0.0f);
    HuAudFXPlay(0x217);
}

// Hold the door model on its last frame.
void mstory4_DoorHoldOpen(void) {
    Hu3DMotionAttrChange(mstory4_DoorModel, 4, 4);
    Hu3DMotionAttrChange(mstory4_DoorModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory4_DoorModel, (f32)Hu3DMotionData[HmfModelData[mstory4_DoorModel].motionNo].unk02);
}

// Create the backdrop: a picture of Peach's castle courtyard and a door model.
void mstory4_SceneryCreate(void) {
    mstory4_CourtyardSpr = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(mstory4_CourtyardSpr, 160, 120);
    espAttrSet(mstory4_CourtyardSpr, 0x4000);
    mstory4_DoorModel = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(mstory4_DoorModel, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(mstory4_DoorModel, 2, 0);
    Hu3DMotionAttrChange(mstory4_DoorModel, 1, 1);
}

// Hide the door model and the courtyard picture.
void mstory4_SceneryHide(void) {
    Hu3DModelAttrChange(mstory4_DoorModel, 4, 4);
    espDispOff(mstory4_CourtyardSpr);
}

// Show the door model and the courtyard picture.
void mstory4_SceneryShow(void) {
    Hu3DModelAttrChange(mstory4_DoorModel, 4, 0);
    espDispOn(mstory4_CourtyardSpr);
}

// Copy the view values to the camera.
void mstory4_CameraApply(void) {
    D_800CE17C_main[0] = mstory4_CameraEye.x;
    D_800CE17C_main[1] = mstory4_CameraEye.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &mstory4_CameraEye, &mstory4_CameraTarget, &mstory4_CameraUp);
    Hu3DCamUpdateMtx(0);
}

// Ask for the scene to fade out and end.
void mstory4_ExitRequest(void) {
    mstory4_SceneState = 3;
}

// Start showing the Stamp Card with a new stamp (0 to 6).
void mstory4_StampCardStart(s32 place) {
    mstory4_StampCardStamp = place;
    mstory4_StampCardDoneF = 0;
    omAddPrcObj(mstory4_StampCardProc, 0x1000, 0x800, 0);
}

extern const s32 mstory4_StampPictureFiles[];
extern const s16 mstory4_StampPicturePos[][2];
extern s16 mstory4_StampCardSprs[];
extern s16 mstory4_StampCardSparkleSprs[][8];
extern s16 mstory4_StampCardFadeSpr;
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
void mstory4_EmptyProcA(void);

// Process: show the Stamp Card with the stamps already owned, fade in the new one, ring it with
// sparkles and then make every stamp sparkle.
void mstory4_StampCardProc(void) {
    void *data;
    s32 i;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    mstory4_StampCardSprs[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(mstory4_StampCardSprs[0], 0xA0, 0x78);
    espDispOff(mstory4_StampCardSprs[0]);
    for (j = 0; j < 7; j++) {
        mstory4_StampCardSprs[j + 1] = InitEspriteSlot(espFileLoad(mstory4_StampPictureFiles[j]), 0, 0);
        espPosSet(mstory4_StampCardSprs[j + 1], mstory4_StampPicturePos[j][0] + 0x30, mstory4_StampPicturePos[j][1] + 0x30);
        espAttrSet(mstory4_StampCardSprs[j + 1], 8);
        espDispOff(mstory4_StampCardSprs[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 8; j++) {
            mstory4_StampCardSparkleSprs[i][j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
            x = mstory4_StampPicturePos[i][0] + 0x30;
            y = mstory4_StampPicturePos[i][1] + 0x30;
            angle = j * 45.0f;
            x = x + cosdf(angle) * 32.0f;
            y = y - sindf(angle) * 32.0f;
            espPosSet(mstory4_StampCardSparkleSprs[i][j], x, y);
            espAttrSet(mstory4_StampCardSparkleSprs[i][j], 0x1000);
            espColorSet(mstory4_StampCardSparkleSprs[i][j], 0xFF, 0xFF, 0xC0);
            espAttrSet(mstory4_StampCardSparkleSprs[i][j], 8);
            espScaleSet(mstory4_StampCardSparkleSprs[i][j], 1.5f, 1.5f);
            espTPLvlSet(mstory4_StampCardSparkleSprs[i][j], 0xFF);
            espDispOff(mstory4_StampCardSparkleSprs[i][j]);
        }
    }
    HuMemMemoryFreePerm(data);
    mstory4_StampCardFadeSpr = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(mstory4_StampCardFadeSpr, 0xA0, 0x78);
    espScaleSet(mstory4_StampCardFadeSpr, 40.0f, 30.0f);
    espAttrSet(mstory4_StampCardFadeSpr, 0);
    espDispOff(mstory4_StampCardFadeSpr);
    omPrcSetDestructor(0, mstory4_EmptyProcA);
    espDispOn(mstory4_StampCardFadeSpr);
    espTPLvlSet(mstory4_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory4_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory4_StampCardFadeSpr, 0x100);
    for (j = 0; j < mstory4_StampCardStamp; j++) {
        espDispOn(mstory4_StampCardSprs[j + 1]);
    }
    mstory4_SceneryHide();
    espDispOn(mstory4_StampCardSprs[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory4_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory4_StampCardFadeSpr);
    espTPLvlSet(mstory4_StampCardSprs[mstory4_StampCardStamp + 1], 0);
    espDispOn(mstory4_StampCardSprs[mstory4_StampCardStamp + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(mstory4_StampCardSprs[mstory4_StampCardStamp + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory4_StampCardSprs[mstory4_StampCardStamp + 1], 0xFF);
    espScaleSet(mstory4_StampCardSprs[mstory4_StampCardStamp + 1], 1.0f, 1.0f);
    HuAudFXPlay(0x131);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(mstory4_StampCardSparkleSprs[mstory4_StampCardStamp][j], 0, 0);
        espAnimTypeSet(mstory4_StampCardSparkleSprs[mstory4_StampCardStamp][j], 1);
        espDispOn(mstory4_StampCardSparkleSprs[mstory4_StampCardStamp][j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(mstory4_StampCardSparkleSprs[mstory4_StampCardStamp][j]);
    }
    HuPrcSleep(30);
    HuAudFXPlay(0x131);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 8; j++) {
            espAnimFrameSet(mstory4_StampCardSparkleSprs[i][j], 0, 0);
            espAnimTypeSet(mstory4_StampCardSparkleSprs[i][j], 1);
            espDispOn(mstory4_StampCardSparkleSprs[i][j]);
        }
    }
    HuPrcSleep(20);
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 8; j++) {
            espDispOff(mstory4_StampCardSparkleSprs[i][j]);
        }
    }
    if (mstory4_StampCardStamp != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        HuAudFXPlay(0x221);
        for (i = 0; i < 2; i++) {
            espDispOn(mstory4_StampCardFadeSpr);
            espTPLvlSet(mstory4_StampCardFadeSpr, 0);
            for (j = 0; j < 7; j++) {
                espTPLvlSet(mstory4_StampCardFadeSpr, j * (1.0f / 7.0f) * 255.0f);
                HuPrcVSleep();
            }
            espTPLvlSet(mstory4_StampCardFadeSpr, 0x100);
            HuPrcSleep(3);
            for (j = 0; j < 7; j++) {
                espTPLvlSet(mstory4_StampCardFadeSpr, 255.0f - j * (1.0f / 7.0f) * 255.0f);
                HuPrcVSleep();
            }
            espDispOff(mstory4_StampCardFadeSpr);
            HuPrcSleep(5);
        }
    }
    espDispOn(mstory4_StampCardFadeSpr);
    espTPLvlSet(mstory4_StampCardFadeSpr, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory4_StampCardFadeSpr, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory4_StampCardFadeSpr, 0x100);
    espDispOff(mstory4_StampCardSprs[mstory4_StampCardStamp + 1]);
    espDispOff(mstory4_StampCardSprs[0]);
    mstory4_SceneryShow();
    HuPrcSleep(30);
    for (j = 0; j < mstory4_StampCardStamp; j++) {
        espDispOff(mstory4_StampCardSprs[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory4_StampCardFadeSpr, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory4_StampCardFadeSpr);
    mstory4_StampCardDoneF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Returns whether the Stamp Card has finished.
s32 mstory4_StampCardDoneGet(void) {
    return mstory4_StampCardDoneF;
}

// Does nothing.
void mstory4_EmptyProcA(void) {
}

// Unused.
void mstory4_EmptyProcB(void) {
}

// Restart a face animation on a model, or remove it with -1.
void mstory4_ModelFaceSet(s16 model, s16 index, s16 motion) {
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

// Create the message window.
void mstory4_MesWinCreate(void) {
    mstory4_MesWin = HuWinStyledCreate(160, 194, 20);
    HuWinPadMaskSet(mstory4_MesWin, 1 << mstory4_PadNo);
    HuWinInsertMesSet(mstory4_MesWin, GwStory.chr + 0x1C00, 0);
}

// Open the message window.
void mstory4_MesWinShow(void) {
    HuWinMesClear(mstory4_MesWin);
    HuWinStyledOpen(mstory4_MesWin, 1);
}

// Close the message window.
void mstory4_MesWinHide(void) {
    HuWinStyledClose(mstory4_MesWin, 1);
}

// Show a message and wait for it.
void mstory4_MesSay(s32 mesNo) {
    HuWinMesSet(mstory4_MesWin, mesNo, -1, -1);
    while (HuWinStatGet(mstory4_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Show a message without waiting.
void mstory4_MesStart(s32 mesNum) {
    HuWinMesSet(mstory4_MesWin, mesNum, -1, -1);
}

// Wait for the message to finish.
void mstory4_MesWait(void) {
    while ((s16)HuWinStatGet(mstory4_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Returns -1 if the story mode player is the given character, else 0.
s32 mstory4_IsPlayerChr(s32 chr) {
    return -(chr == GwStory.chr);
}

// Move a character to a point, turned the way it goes, with its shadow on the ground.
void mstory4_ObjMoveTo(omObjData *obj, Vec *goal, s32 frames) {
    mstory4_ObjMoveToEx(obj, goal, frames, 1);
}

// Move a character to a point over some frames; if turn is set, turn it that way first. Its
// shadow stays on the ground.
void mstory4_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// Like ObjMoveTo, but the shadow model keeps the same height as the character.
void mstory4_ObjMoveToB(omObjData *obj, Vec *goal, s32 frames) {
    mstory4_ObjMoveToBEx(obj, goal, frames, 1);
}

// Like ObjMoveToEx, but the shadow model keeps the same height as the character.
void mstory4_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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
void mstory4_ObjMoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory4_ObjMoveTo(obj, &pos, frames);
}

// ObjMoveToEx with the point given as three numbers.
void mstory4_ObjMoveToXYZEx(void *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory4_ObjMoveToEx(obj, &pos, frames, turn);
}

// ObjMoveToB with the point given as three numbers.
void mstory4_ObjMoveToBXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory4_ObjMoveToB(obj, &pos, frames);
}

// ObjMoveToBEx with the point given as three numbers.
void mstory4_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 frames, s32 turn) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory4_ObjMoveToBEx(obj, &pos, frames, turn);
}

// Turn a character to a rotation over some frames.
void mstory4_ObjRotTo(omObjData *obj, Vec *rot, s32 frames) {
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
void mstory4_ObjRotToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory4_ObjRotTo(obj, &pos, frames);
}

// Wait for a motion to finish.
void mstory4_MotionEndWait(s16 model) {
    HuPrcSleep(10);
    while (mstory4_MotionEndCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// Returns -1 when the model's motion has ended.
s32 mstory4_MotionEndCheck(s16 model) {
    s32 ret;
    f32 r;

    r = Hu3DMotionShiftTimeGet(model);
    ret = 0;
    if (r == -1.0f) {
        if (Hu3DMotionData[HmfModelData[model].motionNo].unk02 <= HmfModelData[model].motionTime) {
            ret = -1;
        }
    }
    return ret;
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

const s32 mstory4_StampPictureFiles[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };

const s16 mstory4_StampPicturePos[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { 0, 0 },
};
