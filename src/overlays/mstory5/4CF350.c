#include "common.h"
#include "mstory5.h"
u8 HuSprAnimDataLoad(s32);
extern s32 mstory5_ScriptStepMario11Data1;
extern s16 mstory5_ScriptStepMario11Data2;
void HuAudFXVolSet(s16, s8);

void mstory5_ScriptStepMario11();

extern Vec mstory5_EffectStepMario2Data1;

extern const Vec mstory5_ScriptStepMario6Data1;

extern Vec mstory5_TumbleStepPeach2Data1;
extern Vec mstory5_TumbleStepPeach2Data2;
extern Vec mstory5_TumbleStepPeach2Data3;
extern Vec mstory5_TumbleStepPeach2Data4;

extern Vec mstory5_BowserStepPeach1Data1;
extern Vec mstory5_BowserStepPeach1Data2;
extern Vec mstory5_BowserStepPeach1Data3;
extern Vec mstory5_BowserStepPeach1Data4;
extern Vec mstory5_BowserStepPeach1Data5;
extern Vec mstory5_BowserStepPeach1Data6;
extern Vec mstory5_BowserStepPeach1Data7;
void mstory5_SparkStepPeach1(void);
void mstory5_GuestStepPeach1(omObjData *obj);
void mstory5_GuestCopyStepPeach1(omObjData *obj);
extern void (*mstory5_SparkProcPeachData2)(void);

typedef struct MsObjSlot5 {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot5;
extern MsObjSlot5 mstory5_StarProcMarioData3[];

extern s16 mstory5_ScenePeachData1;
void mstory5_PlayerProcPeach(void);
void mstory5_TumbleProcPeach(void);
void mstory5_RivalProcPeach(void);
void mstory5_SparkProcPeach(void);
void mstory5_BowserProcPeach(void);
void mstory5_GuestProcPeach(void);
void mstory5_GuestCopyProcPeach(void);
void mstory5_StarProcPeach(void);
void mstory5_StarFloatPeach1(void);
void mstory5_EffectProcPeach(void);
void mstory5_VoiceProcPeach(void);
void mstory5_MesWinCreate(void);

typedef struct MStory5Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory5Motion;

typedef struct MStory5Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MStory5Cast; // sizeof 0x18

f32 HuCurveInterp(f32 *, f32 *, f32);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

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

extern s32 mstory5_MapShowStartData1;
extern s32 mstory5_MainUpdateData1;
extern s16 mstory5_MesWin;
extern s16 mstory5_TransitionModel;
extern u16 mstory5_BlackSpr;

void mstory5_ObjMoveToEx(omObjData *, Vec *, s32, s32);

void mstory5_ObjMoveToBEx(omObjData *, Vec *, s32, s32);

void mstory5_StarStepMario1(void);

void mstory5_StarStepMario3(void);

extern MStory5Cast mstory5_Actors[];
typedef struct MStory5ObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} MStory5ObjSlot;
extern MStory5ObjSlot mstory5_DaisyProcMarioData2;

void mstory5_ObjFaceMario(omObjData *arg0, omObjData *arg1);

void mstory5_ObjRotTo(omObjData *, Vec *, s32);

extern s32 mstory5_MapShowStartData2;
void mstory5_MapShowProc(void);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern const Vec mstory5_PlayerStepMario3Data1;
extern void (*mstory5_PlayerProcMarioData7)(void);
void mstory5_IdleStepMario(void);

extern const Vec mstory5_StarStepMario6Data1;
extern void (*mstory5_StarStepMario6Data2)(void);

extern const Vec mstory5_ScriptStepMario4Data1;
extern void (*mstory5_StarStepMario6Data2)(void);

extern Vec mstory5_PlayerStepPeach3Data1;
extern void (*mstory5_PlayerStepPeach2Data1)(void);
void mstory5_IdleStepPeach(void);

extern Vec mstory5_PlayerStepPeach4Data1;
extern void (*mstory5_PlayerStepPeach2Data1)(void);

extern Vec mstory5_StarStepPeach2Data1;
extern void (*mstory5_StarStepPeach1Data10)(void);

extern void (*mstory5_TumbleProcMarioData4)();

s32 mstory5_MotionEndCheck(s16 model);

extern s16 mstory5_TumbleProcPeachData6;
extern s16 mstory5_TumbleStepPeach3Data2;
extern void (*mstory5_TumbleStepPeach3Data1)(void);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void espAttrSet(u16, u16);

extern s32 mstory5_StarProcPeachData1;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_StarProcPeachData3;

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec mstory5_CameraApplyData1;
extern Vec mstory5_CameraApplyData2;
extern Vec mstory5_CameraApplyData3;

extern HmfModel *HmfModelData;

extern s32 mstory5_OvlEntryData2;

typedef struct MStory5Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} MStory5Actor;
extern MStory5Actor mstory5_PlayerStepMario1Data9;

extern MStory5Actor mstory5_PlayerStepMario1Data10;

extern s32 mstory5_ScriptStepMario1Data1[];
extern void (*mstory5_TumbleStepMario4Data11)(void);

extern s8 mstory5_ExitWatchData1;
void SLSaveCommon(s32);

extern void (*mstory5_DaisyStepMario2Data1)(void);

extern void (*mstory5_TumbleStepMario4Data12)(void);

extern s32 mstory5_OvlEntryData1;
void mstory5_MainUpdate(omObjData *obj);
void mstory5_ExitWatch(omObjData *obj);
void mstory5_TransitionCreate(void);
void mstory5_CameraApply();
void mstory5_ScenePeach(void);
void mstory5_SceneMario(void);

// Overlay entry points table.
void mstory5_OvlEntry(void) {
    static void (*const funcs[])(void) = { mstory5_ScenePeach, mstory5_SceneMario };
    static const s32 flags[] = { 0x3A, 0x3C };
    omObjData *obj;
    s16 n;

    HmfSprInit(0x3C);
    omInitObjMan(0x1E, 0x1E);
    HuWinInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))mstory5_CameraApply);
    omSetStatBit(obj, 0xA0);
    mstory5_CameraApply(obj);
    omAddObj(0, 0, 0, -1, mstory5_MainUpdate);
    omAddObj(0, 0, 0, -1, mstory5_ExitWatch);
    mstory5_TransitionCreate();
    for (mstory5_OvlEntryData2 = 0; mstory5_OvlEntryData2 < 4; mstory5_OvlEntryData2++) {
        if (CheckControllerRead((s16)mstory5_OvlEntryData2) != 0) {
            break;
        }
    }
    if (mstory5_OvlEntryData2 >= 4) {
        mstory5_OvlEntryData2 = 0;
    }
    n = GwPlayer[0].coin;
    if (GwPlayer[0].coin >= 2) {
        n = 1;
    }
    funcs[n]();
    if (_CheckFlag(flags[n]) != 0) {
        mstory5_OvlEntryData1 = 1;
    } else {
        _SetFlag(flags[n]);
    }
    WipeCreateIn(2, 0x10);
}

// Count the scene through its fade and start states.
void mstory5_MainUpdate(omObjData *obj) {
    s32 next = mstory5_MainUpdateData1;

    switch (next) {
        case 0:
            HuAudSeqPlay(0x26);
            next++;
            break;
        case 1:
            next += WipeStatGet() == 0;
            break;
        case 2:
            if (mstory5_OvlEntryData1 == 1) {
                if (D_800D5558_main[mstory5_OvlEntryData2] & 0x1000) {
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
    mstory5_MainUpdateData1 = next;
}

// Fade out and leave when another part of the game asks for it.
void mstory5_ExitWatch(omObjData *obj) {
    if (D_800D530C_main == 1) {
        if (mstory5_ExitWatchData1 == 0) {
            WipeCreateOut(2, 20);
            HuAudSeqFadeOut(30);
            mstory5_ExitWatchData1 = 1;
        } else if (WipeStatGet() == 0) {
            HuWinAllKill();
            SLSaveCommon(1);
            omOvlReturnEx(1);
        }
    }
}

// Play the transition model from its start.
void mstory5_TransitionStart(void) {
    Hu3DMotionAttrChange(mstory5_TransitionModel, 4, 0);
    Hu3DMotionAttrChange(mstory5_TransitionModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory5_TransitionModel, 0.0f);
    HuAudFXPlay(0x216);
}

// Hold the transition model at its end.
void mstory5_TransitionEnd(void) {
    Hu3DMotionAttrChange(mstory5_TransitionModel, 4, 4);
    Hu3DMotionAttrChange(mstory5_TransitionModel, 1, 0);
    Hu3DMotionTimeSet((s32)mstory5_TransitionModel, (f32)D_800CCF58_main[HmfModelData[mstory5_TransitionModel].unk02].unk02);
}

// Create the transition model and sprite.
void mstory5_TransitionCreate(void) {
    mstory5_BlackSpr = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(mstory5_BlackSpr, 160, 120);
    espAttrSet(mstory5_BlackSpr, 0x4000);
    mstory5_TransitionModel = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(mstory5_TransitionModel, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(mstory5_TransitionModel, 2, 0);
    Hu3DMotionAttrChange(mstory5_TransitionModel, 1, 1);
}

// Show the model and hide the sprite.
void mstory5_TransitionHide(void) {
    Hu3DModelAttrChange(mstory5_TransitionModel, 4, 4);
    espDispOff(mstory5_BlackSpr);
}

// Hide the model and show the sprite.
void mstory5_TransitionShow(void) {
    Hu3DModelAttrChange(mstory5_TransitionModel, 4, 0);
    espDispOn(mstory5_BlackSpr);
}

// Copy the view values to the camera.
void mstory5_CameraApply(void) {
    D_800CE17C_main[0] = mstory5_CameraApplyData1.x;
    D_800CE17C_main[1] = mstory5_CameraApplyData1.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &mstory5_CameraApplyData1, &mstory5_CameraApplyData2, &mstory5_CameraApplyData3);
    Hu3DCamUpdateMtx(0);
}

// Request leaving the scene.
void mstory5_ExitSetA(void) {
    mstory5_MainUpdateData1 = 3;
}

// Start the picture that points out one of the places.
void mstory5_MapShowStart(s32 arg0) {
    mstory5_MapShowStartData2 = arg0;
    mstory5_MapShowStartData1 = 0;
    omAddPrcObj(mstory5_MapShowProc, 0x1000, 0x800, 0);
}

const s32 mstory5_MapShowProcData1[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };
const s16 mstory5_MapShowProcData2[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { 0, 0 },
};
extern s16 mstory5_MapShowProcData3[];
extern s16 mstory5_MapShowProcData4[];
extern s16 mstory5_MapShowProcData5;
void mstory5_EmptyProcA(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);

// Show the places and highlight the chosen one.
void mstory5_MapShowProc(void) {
    void *data;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    mstory5_MapShowProcData3[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(mstory5_MapShowProcData3[0], 0xA0, 0x78);
    espDispOff(mstory5_MapShowProcData3[0]);
    for (j = 0; j < 7; j++) {
        mstory5_MapShowProcData3[j + 1] = InitEspriteSlot(espFileLoad(mstory5_MapShowProcData1[j]), 0, 0);
        espPosSet(mstory5_MapShowProcData3[j + 1], mstory5_MapShowProcData2[j][0] + 0x30, mstory5_MapShowProcData2[j][1] + 0x30);
        espAttrSet(mstory5_MapShowProcData3[j + 1], 8);
        espDispOff(mstory5_MapShowProcData3[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (j = 0; j < 8; j++) {
        mstory5_MapShowProcData4[j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
        x = mstory5_MapShowProcData2[mstory5_MapShowStartData2][0] + 0x30;
        y = mstory5_MapShowProcData2[mstory5_MapShowStartData2][1] + 0x30;
        angle = j * 45.0f;
        x = x + cosdf(angle) * 32.0f;
        y = y - sindf(angle) * 32.0f;
        espPosSet(mstory5_MapShowProcData4[j], x, y);
        espAttrSet(mstory5_MapShowProcData4[j], 0x1000);
        espColorSet(mstory5_MapShowProcData4[j], 0xFF, 0xFF, 0xC0);
        espAttrSet(mstory5_MapShowProcData4[j], 8);
        espScaleSet(mstory5_MapShowProcData4[j], 1.5f, 1.5f);
        espTPLvlSet(mstory5_MapShowProcData4[j], 0xFF);
        espDispOff(mstory5_MapShowProcData4[j]);
    }
    HuMemMemoryFreePerm(data);
    mstory5_MapShowProcData5 = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(mstory5_MapShowProcData5, 0xA0, 0x78);
    espScaleSet(mstory5_MapShowProcData5, 40.0f, 30.0f);
    espAttrSet(mstory5_MapShowProcData5, 0);
    espDispOff(mstory5_MapShowProcData5);
    omPrcSetDestructor(0, mstory5_EmptyProcA);
    espDispOn(mstory5_MapShowProcData5);
    espTPLvlSet(mstory5_MapShowProcData5, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory5_MapShowProcData5, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory5_MapShowProcData5, 0x100);
    for (j = 0; j < mstory5_MapShowStartData2; j++) {
        espDispOn(mstory5_MapShowProcData3[j + 1]);
    }
    mstory5_TransitionHide();
    espDispOn(mstory5_MapShowProcData3[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory5_MapShowProcData5, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory5_MapShowProcData5);
    espTPLvlSet(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1], 0);
    espDispOn(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1], 0xFF);
    espScaleSet(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1], 1.0f, 1.0f);
    HuAudFXPlay(0x131);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(mstory5_MapShowProcData4[j], 0, 0);
        espAnimTypeSet(mstory5_MapShowProcData4[j], 1);
        espDispOn(mstory5_MapShowProcData4[j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(mstory5_MapShowProcData4[j]);
    }
    if (mstory5_MapShowStartData2 != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        espDispOn(mstory5_MapShowProcData5);
        espTPLvlSet(mstory5_MapShowProcData5, 0);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory5_MapShowProcData5, j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espTPLvlSet(mstory5_MapShowProcData5, 0x100);
        HuPrcSleep(3);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(mstory5_MapShowProcData5, 255.0f - j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espDispOff(mstory5_MapShowProcData5);
        HuPrcSleep(80);
    }
    espDispOn(mstory5_MapShowProcData5);
    espTPLvlSet(mstory5_MapShowProcData5, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory5_MapShowProcData5, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(mstory5_MapShowProcData5, 0x100);
    espDispOff(mstory5_MapShowProcData3[mstory5_MapShowStartData2 + 1]);
    espDispOff(mstory5_MapShowProcData3[0]);
    mstory5_TransitionShow();
    HuPrcSleep(30);
    for (j = 0; j < mstory5_MapShowStartData2; j++) {
        espDispOff(mstory5_MapShowProcData3[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(mstory5_MapShowProcData5, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(mstory5_MapShowProcData5);
    mstory5_MapShowStartData1 = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Return 1 when the highlight is over.
s32 mstory5_MapShowDoneGet(void) {
    return mstory5_MapShowStartData1;
}

// Does nothing.
void mstory5_EmptyProcA(void) {
}

// Does nothing.
void mstory5_EmptyProcB(void) {
}

// Set or remove the face animation of a model.
void mstory5_ModelFaceSet(s16 model, s16 index, s16 motion) {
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
void mstory5_MesWinCreate(void) {
    mstory5_MesWin = HuWinStyledCreate(160, 194, 20);
    HuWinPadMaskSet(mstory5_MesWin, 1 << mstory5_OvlEntryData2);
    HuWinInsertMesSet(mstory5_MesWin, GwStory.unk1 + 0x1C00, 0);
}

// Open the message window.
void mstory5_MesWinShow(void) {
    HuWinMesClear(mstory5_MesWin);
    HuWinStyledOpen(mstory5_MesWin, 1);
}

// Close the message window.
void mstory5_MesWinHide(void) {
    HuWinStyledClose(mstory5_MesWin, 1);
}

// Show a message and wait for it.
void mstory5_MesSay(s32 mesNo) {
    HuWinMesSet(mstory5_MesWin, mesNo, -1, -1);
    while (HuWinStatGet(mstory5_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Start showing a message.
void mstory5_MesStart(s32 arg0) {
    HuWinMesSet(mstory5_MesWin, arg0, -1, -1);
}

// Wait for the message to finish.
void mstory5_MesWait(void) {
    while ((s16)HuWinStatGet(mstory5_MesWin) != 0) {
        HuPrcVSleep();
    }
}

// Return nonzero if the player is the given character.
s32 mstory5_IsPlayerChr(s32 arg0) {
    return -(arg0 == GwStory.unk1);
}

// Move a character to a point.
void mstory5_ObjMoveTo(omObjData *arg0, Vec *arg1, s32 arg2) {
    mstory5_ObjMoveToEx(arg0, arg1, arg2, 1);
}

// Move a character to a point, with a flag.
void mstory5_ObjMoveToEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// Move a character to a point, second way.
void mstory5_ObjMoveToB(omObjData *arg0, Vec *arg1, s32 arg2) {
    mstory5_ObjMoveToBEx(arg0, arg1, arg2, 1);
}

// Move a character to a point, second way with a flag.
void mstory5_ObjMoveToBEx(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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

// Move a character to a point.
void mstory5_ObjMoveToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory5_ObjMoveTo(arg0, &pos, arg4);
}

// Move a character to a point, with a flag.
void mstory5_ObjMoveToXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory5_ObjMoveToEx(obj, &pos, arg4, arg5);
}

// Move a character to a point, second way.
void mstory5_ObjMoveToBXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory5_ObjMoveToB(arg0, &pos, arg4);
}

// Move a character to a point, second way with a flag.
void mstory5_ObjMoveToBXYZEx(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory5_ObjMoveToBEx(obj, &pos, arg4, arg5);
}

// Turn a character to a rotation.
void mstory5_ObjRotTo(omObjData *obj, Vec *rot, s32 frames) {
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
void mstory5_ObjRotToXYZ(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    mstory5_ObjRotTo(arg0, &pos, arg4);
}

// Wait for a motion to finish.
void mstory5_MotionEndWait(s16 model) {
    HuPrcSleep(10);
    while (mstory5_MotionEndCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// Return nonzero when a motion has finished.
s32 mstory5_MotionEndCheck(s16 model) {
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
void mstory5_ObjJump(omObjData *obj, f32 height, s32 time) {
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

// Move a character along an arc to a point.
void mstory5_ObjMoveArc(omObjData *obj, f32 dx, f32 dy, f32 dz, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    Vec accel;
    Vec dest;
    s16 model;
    f32 t;
    f32 sx;
    f32 sy;
    f32 sz;

    dest.x = dx;
    dest.y = dy;
    dest.z = dz;
    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest.x - start.x;
    diff.y = dest.y - start.y;
    diff.z = dest.z - start.z;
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
        if (cur.x <= dest.x) {
            cur.x = dest.x;
            cur.y = dest.y;
            cur.z = dest.z;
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
    Hu3DModelPosSet(model, dest.x, dest.y, dest.z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest.x, dest.y - 5.0f, dest.z);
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
// Build a smooth path through a list of points.
PathInfo *mstory5_PathCreate(Vec *pts, s16 flags) {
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
void mstory5_PathEval(SplinePath *sp, f32 t, Vec *out) {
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
void mstory5_PathFree(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

extern s16 mstory5_ModelRoot;
extern s16 mstory5_SceneMarioData1;
void mstory5_PlayerProcMario();
void mstory5_TumbleProcMario();
void mstory5_RivalProcMario();
void mstory5_DaisyProcMario();
void mstory5_BowserProcMario();
void mstory5_GuestProcMario();
void mstory5_GuestCopyProcMario();
void mstory5_StarProcMario();
void mstory5_ScriptProcAMario();
void mstory5_ScriptProcBMario();
void mstory5_EffectProcMario();
void mstory5_StarFloatMario1();
void mstory5_VoiceProcMario();

// Start the last scene with Mario.
void mstory5_SceneMario(void) {
    mstory5_MesWinCreate();
    mstory5_ModelRoot = ModelRead3(9, 0x2B9);
    mstory5_SceneMarioData1 = ModelRead3(0x83, 0x2B9);
    omAddPrcObj(mstory5_PlayerProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_TumbleProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_RivalProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_DaisyProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_BowserProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_GuestProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_GuestCopyProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_StarProcMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_ScriptProcAMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_ScriptProcBMario, 0x1002, 0x800, 0);
    omAddPrcObj(mstory5_EffectProcMario, 0x384, 0x800, 0);
    omAddPrcObj(mstory5_StarFloatMario1, 0x1001, 0x800, 0);
    omAddPrcObj(mstory5_VoiceProcMario, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory5_ModelRoot, 4, 4);
    Hu3DModelAttrChange(mstory5_SceneMarioData1, 4, 4);
}

// Step that does nothing.
void mstory5_IdleStepMario(void) {
}

extern s32 D_800A178C_main[][6];
extern const s32 mstory5_PlayerProcMarioData2[];
extern const s32 mstory5_PlayerProcMarioData3[];
extern const s32 mstory5_PlayerProcMarioData4[];
extern const s32 mstory5_PlayerProcMarioData5[];
extern const s32 mstory5_PlayerProcMarioData6[];
extern s16 mstory5_PlayerProcMarioData9[4];
extern Vec mstory5_PlayerProcMarioData8;
const Vec mstory5_PlayerProcMarioData1 = { -120.0f, 0.0f, 480.0f };
void mstory5_PlayerIdleMario1(void);

// Create the player character and run its steps.
void mstory5_PlayerProcMario(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    mstory5_Actors[0].obj = obj;
    mstory5_Actors[0].flags = 0;
    mstory5_Actors[0].unk0C = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    if (GwStory.unk1 == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = Hu3DModelLink(mstory5_SceneMarioData1);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x9C));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x21));
    MotionRead(obj, 5, mstory5_PlayerProcMarioData2[chr]);
    MotionRead(obj, 6, mstory5_PlayerProcMarioData3[chr]);
    MotionRead(obj, 7, mstory5_PlayerProcMarioData4[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, mstory5_PlayerProcMarioData5[chr]);
    MotionRead(obj, 10, mstory5_PlayerProcMarioData6[chr]);
    MotionRead(obj, 11, HuCharDataIdGet(chr, 0x72));
    MotionRead(obj, 12, HuCharDataIdGet(chr, 0x9B));
    mstory5_PlayerProcMarioData9[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    mstory5_PlayerProcMarioData9[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    mstory5_PlayerProcMarioData9[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    mstory5_PlayerProcMarioData9[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerProcMarioData9[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    mstory5_PlayerProcMarioData8 = mstory5_PlayerProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_PlayerProcMarioData8.x, mstory5_PlayerProcMarioData8.y, mstory5_PlayerProcMarioData8.z);
    Hu3DModelPosSet(obj->model[2], mstory5_PlayerProcMarioData8.x, -5.0f, mstory5_PlayerProcMarioData8.z);
    Hu3DModelPosSet(obj->model[4], mstory5_PlayerProcMarioData8.x, mstory5_PlayerProcMarioData8.y, mstory5_PlayerProcMarioData8.z);
    omPrcSetDestructor(0, mstory5_PlayerIdleMario1);
    mstory5_PlayerProcMarioData7 = mstory5_IdleStepMario;
    while (TRUE) {
        ((void (*)(omObjData *))mstory5_PlayerProcMarioData7)(obj);
        HuPrcVSleep();
    }
}

// Step of the player character that does nothing.
void mstory5_PlayerIdleMario1(void) {
}

const Vec mstory5_TumbleProcMarioData1 = { 38.0f, 100.0f, 214.0f };

const Vec mstory5_RivalProcMarioData1 = { 150.0f, 0.0f, 384.0f };

const Vec mstory5_DaisyProcMarioData1 = { 608.1f, -85.8f, -1390.3f };

const Vec mstory5_BowserProcMarioData1 = { 800.0f, 0.0f, 380.0f };

const Vec mstory5_GuestProcMarioData1 = { -700.0f, 0.0f, 300.0f };

const Vec mstory5_GuestCopyProcMarioData1 = { -900.0f, 0.0f, 300.0f };

const Vec mstory5_StarProcMarioData2 = { 0.0f, 200.0f, 150.0f };

const Vec mstory5_EffectProcMarioData1 = { 0.0f, 200.0f, 100.0f };

const s32 mstory5_PlayerProcMarioData2[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 mstory5_PlayerProcMarioData3[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 mstory5_PlayerProcMarioData4[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 mstory5_PlayerProcMarioData5[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

const s32 mstory5_PlayerProcMarioData6[] = { 0x1D003B, 0x1D0044, 0x1D004F, 0x1D0058, 0x1D0061, 0x1D006B, 0x1D003B, 0x1D003B };

MStory5Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void mstory5_PlayerFaceMario1(omObjData *obj);
void mstory5_TumbleStepMario2(omObjData *obj);
void mstory5_TumbleStepMario3(omObjData *obj);
void mstory5_TumbleStepMario4(omObjData *obj);
void mstory5_DaisyStepMario1(omObjData *obj);
void mstory5_StarStepMario5(omObjData *obj);
void mstory5_DaisyStepMario2(omObjData *obj);
void mstory5_BowserStepMario1(omObjData *obj);
void mstory5_GuestStepMario1(omObjData *obj);
void mstory5_GuestCopyStepMario1(omObjData *obj);
void mstory5_ScriptStepMario6(omObjData *obj);
void mstory5_VoiceStartMario(s32, s32);
void mstory5_VoiceStopMario(s32);
void mstory5_EffectFaceMario1(s32 arg0);
extern s16 mstory5_PlayerStepMario1Data11[];

// A step of the player character: moves, turns, changes motion, plays a voice, plays sound, shows messages, shows or hides models, places models.
void mstory5_PlayerStepMario1(omObjData *obj) {
    static const Vec mstory5_PlayerStepMario1Data1 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepMario1Data2 = { 0.0f, 180.0f, 0.0f };
    static const Vec mstory5_PlayerStepMario1Data3 = { -100.0f, 0.0f, 350.0f };
    static const Vec mstory5_PlayerStepMario1Data4 = { -100.0f, 0.0f, 150.0f };
    static const Vec mstory5_PlayerStepMario1Data5 = { 0.0f, 20.0f, 0.0f };
    static const Vec mstory5_PlayerStepMario1Data6 = { 0.0f, 0.0f, 0.0f };
    static const Vec mstory5_PlayerStepMario1Data7 = { 0.0f, -26.565f, 0.0f };
    static const Vec mstory5_PlayerStepMario1Data8 = { 0.0f, 45.0f, 0.0f };
    omObjData *obj0;
    omObjData *obj1;
    s16 model;
    s32 se;
    MStory5Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;
    Vec pos;

    HuPrcSleep(20);
    obj0 = mstory5_Actors[0].obj;
    obj0 = mstory5_Actors[7].obj;
    obj1 = mstory5_Actors[1].obj;
    model = obj->model[1];
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    while (!(mstory5_Actors[8].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(mstory5_Actors[8].obj->model[1], 4, 4);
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
    mstory5_MapShowStart(4);
    while (mstory5_MapShowDoneGet() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4B : 0x5B3F);
    mstory5_MesWinHide();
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
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepMario1Data1, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(model, 2, GwStory.unk1, mstory5_PlayerStepMario1Data11[0]);
    mstory5_MotionEndWait(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    mstory5_ObjRotTo(obj0, (Vec *)&mstory5_PlayerStepMario1Data7, 3);
    mstory5_ObjMoveTo(obj0, (Vec *)&mstory5_PlayerStepMario1Data3, 5);
    mstory5_ObjRotTo(obj0, (Vec *)&mstory5_PlayerStepMario1Data5, 3);
    mstory5_Actors[1].func = (void (*)(void))mstory5_TumbleStepMario3;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(model, 2, GwStory.unk1, mstory5_PlayerStepMario1Data11[1]);
    mstory5_ObjRotTo(obj0, (Vec *)&mstory5_PlayerStepMario1Data6, 3);
    mstory5_ObjMoveToEx(obj0, (Vec *)&mstory5_PlayerStepMario1Data4, 10, 0);
    mstory5_MotionEndWait(model);
    mstory5_ObjRotTo(obj, (Vec *)&mstory5_PlayerStepMario1Data2, 10);
    HuAudSeqPlay(0x26);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(model, 2, GwStory.unk1, mstory5_PlayerStepMario1Data11[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(mstory5_Actors[7].obj->model[1], HmfModelData[mstory5_Actors[7].obj->motion[1]].unk02, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4C : 0x5B40);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_Actors[7].obj->model[1], HmfModelData[mstory5_Actors[7].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_Actors[3].func = (void (*)(void))mstory5_DaisyStepMario1;
    mstory5_ObjRotToXYZ(mstory5_Actors[7].obj, 0.0f, 158.46f, 0.0f, 5);
    mstory5_Actors[1].func = (void (*)(void))mstory5_ScriptStepMario6;
    mstory5_Actors[7].func = (void (*)(void))mstory5_EffectFaceMario1;
    mstory5_PlayerStepMario1Data10.func = (void (*)(void))mstory5_PlayerFaceMario1;
    mstory5_ObjMoveToXYZEx(obj1, 238.0f, 100.0f, 214.0f, 10, 0);
    while (!(mstory5_Actors[3].flags & 8)) {
        HuPrcVSleep();
    }
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4D : 0x5B41);
    mstory5_MesWinHide();
    mstory5_Actors[3].flags |= 1;
    while (!(mstory5_Actors[3].flags & 4)) {
        HuPrcVSleep();
    }
    mstory5_PlayerStepMario1Data9.func = (void (*)(void))mstory5_TumbleStepMario4;
    while (!(mstory5_Actors[1].flags & 1)) {
        HuPrcVSleep();
    }
    mstory5_Actors[4].func = (void (*)(void))mstory5_BowserStepMario1;
    while (!(mstory5_Actors[4].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_PlayerStepMario1Data10.func = (void (*)(void))mstory5_StarStepMario5;
    mstory5_Actors[1].func = (void (*)(void))mstory5_TumbleStepMario2;
    mstory5_Actors[3].func = (void (*)(void))mstory5_DaisyStepMario2;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory5_VoiceStartMario(0, 0x1F);
    mstory5_ObjRotToXYZ(obj, 0.0f, 90.0f, 0.0f, 20);
    mstory5_ObjMoveToXYZ(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    mstory5_VoiceStopMario(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_Actors[5].func = (void (*)(void))mstory5_GuestStepMario1;
    mstory5_Actors[6].func = (void (*)(void))mstory5_GuestCopyStepMario1;
    HuPrcSleep(30);
    HuPrcSleep(40);
    HuAudFXPlay(0x2A0);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A57 : 0x5B4B);
    mstory5_MesWinHide();
    HuPrcSleep(30);
    mstory5_Actors[0].flags |= 1;
    HuPrcSleep(50);
    mstory5_ExitSetA();
    mstory5_Actors[0].func = mstory5_IdleStepMario;
}

// A step of the player character: changes motion.
void mstory5_PlayerStepMario2(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_PlayerProcMarioData7 = mstory5_IdleStepMario;
}

// A step of the player character: turns.
void mstory5_PlayerStepMario3(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_PlayerStepMario3Data1, 10);
    mstory5_PlayerProcMarioData7 = mstory5_IdleStepMario;
}

// Keep the player character turned to another character.
void mstory5_PlayerFaceMario1(omObjData *obj) {
    mstory5_ObjFaceMario(mstory5_Actors[0].obj, mstory5_Actors[3].obj);
}

const Vec mstory5_PlayerStepMario3Data1 = { 0.0f, 150.0f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_TumbleProcMarioData3;
extern Vec mstory5_TumbleProcMarioData5;
extern const Vec mstory5_TumbleProcMarioData1;
extern s32 mstory5_TumbleProcMarioData6[4];
extern s16 mstory5_TumbleProcMarioData7;
extern s16 mstory5_TumbleProcMarioData8;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void mstory5_TumbleIdleMario1(void);

const char mstory5_TumbleProcMarioData2[] = "c204n_0_DEF";

// Create Tumble and run its steps.
void mstory5_TumbleProcMario(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_TumbleProcMarioData3.obj = obj;
    mstory5_TumbleProcMarioData3.unk8 = 0;
    mstory5_TumbleProcMarioData3.unkC = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    mstory5_TumbleProcMarioData5 = mstory5_TumbleProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_TumbleProcMarioData5.x, mstory5_TumbleProcMarioData5.y, mstory5_TumbleProcMarioData5.z);
    Hu3DModelPosSet(obj->model[2], mstory5_TumbleProcMarioData5.x, -5.0f, mstory5_TumbleProcMarioData5.z);
    data = DataRead(0xA007E);
    mstory5_TumbleProcMarioData6[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory5_TumbleProcMarioData2);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory5_TumbleProcMarioData7, 1, 0);
    HmfAnimBankSet(mstory5_TumbleProcMarioData7, 0);
    mstory5_TumbleProcMarioData8 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory5_TumbleProcMarioData7, 0, mstory5_TumbleProcMarioData2);
    mstory5_TumbleProcMarioData6[0] = HmfAnimTbl[mstory5_TumbleProcMarioData6[0]].unk_00;
    data = DataRead(0xA0080);
    mstory5_TumbleProcMarioData6[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    mstory5_TumbleProcMarioData6[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0085);
    mstory5_TumbleProcMarioData6[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    omPrcSetDestructor(0, mstory5_TumbleIdleMario1);
    mstory5_TumbleProcMarioData3.func = mstory5_IdleStepMario;
    while (TRUE) {
        mstory5_TumbleProcMarioData4(obj);
        HuPrcVSleep();
    }
}

// Step of Tumble that does nothing.
void mstory5_TumbleIdleMario1(void) {
}

const Vec mstory5_TumbleStepMario1Data1 = { -5.0f, 300.0f, 0.0f };

extern s16 mstory5_TumbleStepMario1Data12;
void mstory5_EffectStepMario1(omObjData *);
extern const Vec mstory5_TumbleStepMario1Data9;
extern const Vec mstory5_TumbleStepMario1Data5;
extern const Vec mstory5_TumbleStepMario1Data8;
extern const Vec mstory5_TumbleStepMario1Data3;
extern const Vec mstory5_TumbleStepMario1Data10;
extern const Vec mstory5_TumbleStepMario1Data4;
extern const Vec mstory5_TumbleStepMario1Data11;
extern const Vec mstory5_TumbleStepMario1Data1;
extern const Vec mstory5_TumbleStepMario1Data7;
extern const Vec mstory5_TumbleStepMario1Data6;
void mstory5_PlayerStepMario2();
void mstory5_StarStepMario6();
void mstory5_PlayerStepMario3();
void mstory5_PlayerStepMario1();
void mstory5_IdleStepMario();
const Vec mstory5_TumbleStepMario1Data2 = { 10.0f, 378.9f, 0.0f };

// A step of Tumble: moves, turns, changes motion, shows messages.
void mstory5_TumbleStepMario1(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    mstory5_Actors[0].func = (void (*)(void))mstory5_PlayerStepMario2;
    mstory5_Actors[7].func = (void (*)(void))mstory5_StarStepMario6;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data2, 30);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepMario1Data9, 20);
    HuPrcSleep(30);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data5, 10);
    mstory5_ObjMoveTo(obj, &mstory5_TumbleStepMario1Data8, 15);
    mstory5_Actors[0].func = (void (*)(void))mstory5_PlayerStepMario3;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data3, 10);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario1Data12);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A49 : 0x5B3D);
    mstory5_MesWinHide();
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    mstory5_ObjRotToXYZ(mstory5_Actors[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    mstory5_ObjRotTo(mstory5_Actors[7].obj, &mstory5_TumbleStepMario1Data10, 10);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data4, 20);
    Hu3DMotionShiftSet(mstory5_Actors[7].obj->model[1], HmfModelData[mstory5_Actors[7].obj->motion[1]].unk02, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4A : 0x5B3E);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(mstory5_Actors[7].obj->model[1], HmfModelData[mstory5_Actors[7].obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjRotTo(mstory5_Actors[7].obj, &mstory5_TumbleStepMario1Data11, 10);
    mstory5_Actors[8].func = (void (*)(void))mstory5_EffectStepMario1;
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data1, 20);
    Hu3DMotionShiftSet(mstory5_Actors[0].obj->model[1], HmfModelData[mstory5_Actors[0].obj->motion[12]].unk02, 0, 10, 2);
    while (!(mstory5_Actors[8].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_Actors[0].func = (void (*)(void))mstory5_PlayerStepMario1;
    HuPrcSleep(40);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data7, 50);
    mstory5_ObjRotTo(obj, &mstory5_TumbleStepMario1Data6, 40);
    mstory5_Actors[1].func = (void (*)(void))mstory5_IdleStepMario;
}

// A step of Tumble: moves, turns, shows or hides models, places models.
void mstory5_TumbleStepMario2(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory5_ObjRotToXYZ(obj, 0.0f, 90.0f, 0.0f, 20);
    mstory5_ObjMoveToXYZ(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_TumbleProcMarioData4 = mstory5_IdleStepMario;
}

extern s16 mstory5_TumbleStepMario3Data1;

// A step of Tumble: places models.
void mstory5_TumbleStepMario3(omObjData *obj) {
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
    Hu3DModelPosSet(model, base.x, base.y, base.z);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario3Data1);
    mstory5_TumbleProcMarioData4 = mstory5_IdleStepMario;
}

extern s16 mstory5_TumbleStepMario4Data1;
extern const Vec mstory5_TumbleStepMario4Data2;
extern const Vec mstory5_TumbleStepMario4Data3;
extern const Vec mstory5_TumbleStepMario4Data4;
extern const Vec mstory5_TumbleStepMario4Data5;
extern const Vec mstory5_TumbleStepMario4Data6;
extern const Vec mstory5_TumbleStepMario4Data7;
extern const Vec mstory5_TumbleStepMario4Data8;
extern const Vec mstory5_TumbleStepMario4Data9;
extern const Vec mstory5_TumbleStepMario4Data10;
extern s16 mstory5_TumbleStepMario4Data13;
void mstory5_EffectStepMario2();
void mstory5_ScriptStepMario2();
void mstory5_ScriptStepMario7(void);
void mstory5_ScriptStepMario8();
void mstory5_TumbleFaceMario1(s32 arg0);
void mstory5_ScriptStepMario4(omObjData *arg0);
void mstory5_ScriptStepMario9(void);
void mstory5_ScriptStepMario10(void);
void mstory5_StarStepMario2(void);
extern void (*mstory5_TumbleStepMario4Data12)(void);
extern void (*mstory5_TumbleStepMario4Data11)(void);

// A step of Tumble: moves, turns, changes motion, plays a voice, plays sound, shows messages.
void mstory5_TumbleStepMario4(omObjData *obj) {
    omObjData *obj1 = mstory5_Actors[1].obj;
    omObjData *obj3 = mstory5_Actors[3].obj;
    omObjData *obj7 = mstory5_Actors[7].obj;
    omObjData *obj0 = mstory5_Actors[0].obj;

    while (!(mstory5_Actors[3].flags & 2)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToEx(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data9, 15, 0);
    mstory5_Actors[3].func = mstory5_IdleStepMario;
    mstory5_ObjRotTo(mstory5_Actors[3].obj, &mstory5_TumbleStepMario4Data4, 10);
    mstory5_ObjMoveToXYZEx(obj7, 0.0f, 200.0f, 150.0f, 15, 0);
    Hu3DMotionShiftSet(mstory5_Actors[0].obj->model[1], HmfModelData[mstory5_Actors[0].obj->motion[0]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(mstory5_Actors[3].obj->model[1], HmfModelData[mstory5_Actors[3].obj->motion[9]].unk02, 0, 30, 0);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(mstory5_Actors[1].obj->model[1], HmfModelData[mstory5_Actors[1].obj->motion[2]].unk02, 0, 30, 2);
    mstory5_MotionEndWait(mstory5_Actors[3].obj->model[1]);
    Hu3DMotionShiftSet(mstory5_Actors[3].obj->model[1], HmfModelData[mstory5_Actors[3].obj->motion[9]].unk02, 0, 30, 0);
    mstory5_MotionEndWait(mstory5_Actors[3].obj->model[1]);
    Hu3DMotionShiftSet(mstory5_Actors[3].obj->model[1], HmfModelData[mstory5_Actors[3].obj->motion[0]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(mstory5_Actors[1].obj->model[1], HmfModelData[mstory5_Actors[1].obj->motion[0]].unk02, 0, 30, 2);
    mstory5_Actors[1].func = mstory5_IdleStepMario;
    mstory5_ObjMoveTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data10, 8);
    mstory5_ObjRotTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data3, 10);
    mstory5_ObjRotTo(mstory5_Actors[3].obj, &mstory5_TumbleStepMario4Data2, 5);
    mstory5_Actors[7].func = mstory5_IdleStepMario;
    mstory5_Actors[0].func = mstory5_IdleStepMario;
    mstory5_ObjRotTo(mstory5_Actors[7].obj, &mstory5_TumbleStepMario4Data5, 5);
    mstory5_ObjRotTo(mstory5_Actors[0].obj, &mstory5_TumbleStepMario4Data6, 5);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4E : 0x5B42);
    mstory5_MesWinHide();
    mstory5_ObjMoveTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data9, 10);
    mstory5_ObjRotToXYZ(mstory5_Actors[7].obj, 15.0f, 20.0f, 0.0f, 5);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[1]].unk02, 0, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A4F : 0x5B43);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x27C);
    mstory5_ObjRotToXYZ(obj3, 0.0f, -110.0f, 0.0f, 5);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[4]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(obj3->model[1]);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[5]].unk02, 0, 10, 2);
    mstory5_ModelFaceSet(obj1->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario4Data13);
    mstory5_StarStepMario1();
    HuAudFXPlay(0x21C);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[4]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A50 : 0x5B44);
    mstory5_MesWinHide();
    mstory5_ObjRotToXYZ(obj7, 0.0f, 0.0f, 0.0f, 5);
    mstory5_Actors[8].func = mstory5_EffectStepMario2;
    HuPrcSleep(50);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[12]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(obj3->model[1]);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[0]].unk02, 0, 10, 2);
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
    mstory5_ObjRotToXYZ(obj0, 0.0f, 150.0f, 0.0f, 10);
    mstory5_ModelFaceSet(obj1->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    Hu3DMotionShiftSet(obj0->model[1], HmfModelData[obj0->motion[10]].unk02, 0, 10, 2);
    HuPrcSleep(100);
    mstory5_ObjMoveTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data10, 8);
    mstory5_ObjRotTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data3, 10);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A51 : 0x5B45);
    mstory5_MesWinHide();
    Hu3DMotionShiftSet(obj0->model[1], HmfModelData[obj0->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory5_Actors[3].obj->model[1], HmfModelData[mstory5_Actors[3].obj->motion[1]].unk02, 0, 30, 2);
    mstory5_Actors[3].func = mstory5_ScriptStepMario2;
    mstory5_Actors[7].func = (void (*)(void))mstory5_ScriptStepMario4;
    HuPrcSleep(70);
    mstory5_ModelFaceSet(obj1->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario1Data12);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[1]].unk02, 0, 10, 2);
    mstory5_Actors[1].func = (void (*)(void))mstory5_TumbleFaceMario1;
    mstory5_ObjMoveToXYZEx(obj1, 238.0f, 100.0f, 214.0f, 60, 0);
    mstory5_Actors[1].func = mstory5_IdleStepMario;
    mstory5_Actors[8].flags |= 0x10;
    while (!(mstory5_Actors[8].flags & 8)) {
        HuPrcVSleep();
    }
    mstory5_ObjRotToXYZ(obj1, 0.0f, -140.0f, 0.0f, 10);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A52 : 0x5B46);
    mstory5_MesWinHide();
    mstory5_ObjRotTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data3, 10);
    HuPrcSleep(20);
    mstory5_StarStepMario2();
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[0]].unk02, 0, 10, 2);
    mstory5_TumbleStepMario4Data1 = 1;
    mstory5_ObjMoveTo(mstory5_Actors[7].obj, &mstory5_TumbleStepMario4Data7, 3);
    HuAudFXPlay(0x219);
    CharFXPlay(0x2AB, GwStory.unk1);
    HuAudFXPlayPlayer(0x2B3, 1);
    mstory5_TumbleStepMario4Data12 = mstory5_ScriptStepMario7;
    mstory5_Actors[3].func = mstory5_ScriptStepMario8;
    mstory5_TumbleStepMario4Data1 = 0;
    mstory5_ObjMoveToEx(mstory5_Actors[7].obj, &mstory5_TumbleStepMario4Data8, 5, 0);
    mstory5_Actors[1].func = (void (*)(void))mstory5_TumbleStepMario3;
    HuPrcSleep(12);
    mstory5_ObjRotToXYZ(mstory5_Actors[1].obj, 0.0f, -135.0f, 0.0f, 10);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A53 : 0x5B47);
    mstory5_ObjRotTo(mstory5_Actors[1].obj, &mstory5_TumbleStepMario4Data3, 10);
    mstory5_StarStepMario1();
    HuAudFXPlay(0x21C);
    mstory5_ObjRotToXYZ(obj7, 20.0f, 10.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[4]].unk02, 0, 10, 2);
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A54 : 0x5B48);
    mstory5_MesWinHide();
    CharFXPlay(0x274, GwStory.unk1);
    HuAudFXPlayPlayer(0x27C, 1);
    mstory5_TumbleStepMario4Data12 = mstory5_ScriptStepMario9;
    mstory5_Actors[3].func = mstory5_ScriptStepMario10;
    HuPrcSleep(10);
    HuPrcSleep(40);
    mstory5_Actors[1].flags |= 1;
    mstory5_TumbleStepMario4Data11 = mstory5_IdleStepMario;
}

// Keep Tumble turned to another character.
void mstory5_TumbleFaceMario1(s32 arg0) {
    mstory5_ObjFaceMario(arg0, mstory5_Actors[0].obj);
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_RivalProcMarioData2;
extern Vec mstory5_RivalProcMarioData3;
extern const Vec mstory5_RivalProcMarioData1;
void mstory5_RivalIdleMario1();
void mstory5_RivalStepMario1();

// Create the rival and run its steps.
void mstory5_RivalProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_RivalProcMarioData2.obj = obj;
    mstory5_RivalProcMarioData2.unk8 = 0;
    mstory5_RivalProcMarioData2.unkC = 0;
    if (mstory5_IsPlayerChr(0) == 0) {
        obj->model[1] = ModelRead3(0x200A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
        MotionRead(obj, 0, 0x20000);
        MotionRead(obj, 1, 0x1D003C);
        MotionRead(obj, 2, 0x1D003D);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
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
    mstory5_RivalProcMarioData3 = mstory5_RivalProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_RivalProcMarioData3.x, mstory5_RivalProcMarioData3.y, mstory5_RivalProcMarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_RivalProcMarioData3.x, -5.0f, mstory5_RivalProcMarioData3.z);
    omPrcSetDestructor(0, mstory5_RivalIdleMario1);
    mstory5_RivalProcMarioData2.func = mstory5_RivalStepMario1;
    while (1) {
        mstory5_RivalProcMarioData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of the rival that does nothing.
void mstory5_RivalIdleMario1(void) {
}

const Vec mstory5_TumbleStepMario1Data3 = { 20.0f, 320.0f, 0.0f };
const Vec mstory5_MenuData1 = { 0.0f, 450.0f, 0.0f };

const Vec mstory5_TumbleStepMario1Data4 = { 0.0f, 225.0f, 0.0f };

const Vec mstory5_TumbleStepMario1Data5 = { 0.0f, 134.2f, 0.0f };

const Vec mstory5_TumbleStepMario1Data6 = { 0.0f, 320.0f, 0.0f };

const Vec mstory5_TumbleStepMario1Data7 = { -30.0f, 260.0f, 0.0f };

const Vec mstory5_TumbleStepMario1Data8 = { 238.0f, 100.0f, 214.0f };

const Vec mstory5_TumbleStepMario1Data9 = { 88.0f, 100.0f, 360.0f };

const Vec mstory5_TumbleStepMario1Data10 = { 30.0f, -20.0f, 0.0f };

const Vec mstory5_TumbleStepMario1Data11 = { 0.0f, 0.0f, 0.0f };
const Vec mstory5_MenuData2 = { 0.0f, 158.73f, 0.0f };
const Vec mstory5_MenuData3 = { 0.0f, 167.01f, 0.0f };
const Vec mstory5_MenuData4 = { 0.0f, 158.46f, 0.0f };

const Vec mstory5_TumbleStepMario4Data2 = { 0.0f, -70.43f, 0.0f };

const Vec mstory5_TumbleStepMario4Data3 = { 0.0f, -77.13f, 0.0f };
const Vec mstory5_MenuData5 = { 0.0f, -135.0f, 0.0f };
const Vec mstory5_MenuData6 = { 0.0f, 162.4f, 0.0f };
const Vec mstory5_MenuData7 = { 0.0f, -147.34f, 0.0f };
const Vec mstory5_MenuData8 = { 0.0f, 306.61f, 0.0f };

const Vec mstory5_TumbleStepMario4Data4 = { 0.0f, 90.0f, 0.0f };

const Vec mstory5_TumbleStepMario4Data5 = { 0.0f, 50.19f, 0.0f };

const Vec mstory5_TumbleStepMario4Data6 = { 0.0f, 100.78f, 0.0f };
const Vec mstory5_MenuData9 = { 150.0f, 0.0f, 384.0f };

const Vec mstory5_TumbleStepMario4Data7 = { 0.0f, 200.0f, 300.0f };

const Vec mstory5_TumbleStepMario4Data8 = { 0.0f, 200.0f, 150.0f };

const Vec mstory5_TumbleStepMario4Data9 = { 300.0f, 25.0f, 400.0f };

const Vec mstory5_TumbleStepMario4Data10 = { 300.0f, 125.0f, 400.0f };
const Vec mstory5_MenuData10 = { 238.0f, 100.0f, 214.0f };

const Vec mstory5_RivalStepMario1Data1 = { 200.0f, 0.0f, 1200.0f };
void mstory5_TumbleStepMario1();

// A step of the rival: moves, changes motion, plays a voice, shows or hides models.
void mstory5_RivalStepMario1(omObjData *obj) {
    HuPrcSleep(10);
    if (mstory5_IsPlayerChr(0) == 0) {
        CharFXPlay(0x26B, 0);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    mstory5_TumbleProcMarioData4 = mstory5_TumbleStepMario1;
    HuPrcSleep(70);
    if (mstory5_IsPlayerChr(0) == 0) {
        CharFXPlay(0x286, 0);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    mstory5_VoiceStartMario(2, 40);
    mstory5_ObjMoveTo(obj, (Vec *)&mstory5_RivalStepMario1Data1, 40);
    mstory5_VoiceStopMario(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_Actors[2].func = mstory5_IdleStepMario;
}

extern Vec mstory5_DaisyProcMarioData3;
extern const Vec mstory5_DaisyProcMarioData1;
extern s16 mstory5_DaisyProcMarioData4[4];
void mstory5_DaisyIdleMario1();

// Create Daisy and run its steps.
void mstory5_DaisyProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 0x10, -1, NULL);
    mstory5_DaisyProcMarioData2.obj = obj;
    mstory5_DaisyProcMarioData2.unk8 = 0;
    mstory5_DaisyProcMarioData2.unkC = 0;
    obj->model[1] = ModelRead3(0x90000, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    obj->model[3] = Hu3DModelLink(mstory5_SceneMarioData1);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, 0x90004);
    MotionRead(obj, 1, HuCharDataIdGet(7, 1));
    MotionRead(obj, 2, HuCharDataIdGet(7, 2));
    MotionRead(obj, 3, 0x9000C);
    MotionRead(obj, 4, 0x1D0079);
    MotionRead(obj, 5, 0x1D007B);
    MotionRead(obj, 6, 0x1D007C);
    MotionRead(obj, 7, HuCharDataIdGet(7, 0x7A));
    MotionRead(obj, 8, 0x70003);
    MotionRead(obj, 9, 0x1D0078);
    MotionRead(obj, 10, HuCharDataIdGet(7, 0x13));
    MotionRead(obj, 11, HuCharDataIdGet(7, 0x72));
    MotionRead(obj, 12, HuCharDataIdGet(7, 0x32));
    MotionRead(obj, 13, HuCharDataIdGet(7, 0x33));
    MotionRead(obj, 14, HuCharDataIdGet(7, 0x21));
    mstory5_DaisyProcMarioData4[0] = HuCharTexAnimLoad(obj->model[1], 2, 7, HuCharDataIdGet(7, 0xA4));
    mstory5_DaisyProcMarioData4[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xAA));
    mstory5_DaisyProcMarioData4[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xA5));
    mstory5_DaisyProcMarioData4[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xA6));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, 7, mstory5_DaisyProcMarioData4[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory5_DaisyProcMarioData3 = mstory5_DaisyProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_DaisyProcMarioData3.x, mstory5_DaisyProcMarioData3.y, mstory5_DaisyProcMarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_DaisyProcMarioData3.x, -5.0f, mstory5_DaisyProcMarioData3.z);
    omPrcSetDestructor(0, mstory5_DaisyIdleMario1);
    mstory5_DaisyProcMarioData2.func = mstory5_IdleStepMario;
    while (TRUE) {
        ((void (*)(omObjData *))mstory5_DaisyProcMarioData2.func)(obj);
        HuPrcVSleep();
    }
}

// Step of Daisy that does nothing.
void mstory5_DaisyIdleMario1(void) {
}

// A step of Daisy: moves, changes motion, plays a voice, plays sound, shows or hides models.
void mstory5_DaisyStepMario1(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_TransitionStart();
    HuPrcSleep(15);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    while (!(mstory5_Actors[1].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuAudFXVolSet(HuAudFXPlay(0x297), 0x5A);
    mstory5_MotionEndWait(model);
    mstory5_Actors[3].flags |= 8;
    while (!(mstory5_Actors[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    mstory5_VoiceStartMario(3, 40);
    HuAudFXVolSet(mstory5_Actors[3].unk14, 0x40);
    mstory5_TumbleStepMario4Data12 = mstory5_ScriptStepMario11;
    mstory5_ObjMoveArc(obj, 150.0f, 0.0f, 384.0f, 180, 1);
    mstory5_VoiceStopMario(3);
    mstory5_ModelFaceSet(mstory5_Actors[1].obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[10]].unk02, 0, 30, 2);
    mstory5_Actors[3].flags |= 4;
    HuPrcSleep(60);
    mstory5_ModelFaceSet(mstory5_Actors[1].obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    mstory5_Actors[3].flags |= 2;
    mstory5_Actors[3].func = mstory5_IdleStepMario;
}

// A step of Daisy: moves, turns, changes motion, plays a voice, shows or hides models, places models.
void mstory5_DaisyStepMario2(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_VoiceStartMario(3, 31);
    mstory5_ObjRotToXYZ(obj, 0.0f, 90.0f, 0.0f, 20);
    mstory5_ObjMoveToXYZ(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    mstory5_VoiceStopMario(3);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    mstory5_DaisyStepMario2Data1 = mstory5_IdleStepMario;
}

// A step of Daisy: changes motion.
void mstory5_DaisyStepMario3(omObjData *obj) {
    s16 model = obj->model[1];

    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_DaisyStepMario2Data1 = mstory5_IdleStepMario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_BowserProcMarioData2;
extern Vec mstory5_BowserProcMarioData3;
extern const Vec mstory5_BowserProcMarioData1;
void mstory5_BowserIdleMario1();

// Create Bowser and run its steps.
void mstory5_BowserProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x10, 8, -1, NULL);
    mstory5_BowserProcMarioData2.obj = obj;
    mstory5_BowserProcMarioData2.unk8 = 0;
    mstory5_BowserProcMarioData2.unkC = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    obj->model[3] = ModelRead3(0x1D0027, 0x2B9);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    MotionRead(obj, 3, 0x1D0031);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_BowserProcMarioData3 = mstory5_BowserProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_BowserProcMarioData3.x, mstory5_BowserProcMarioData3.y, mstory5_BowserProcMarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_BowserProcMarioData3.x, -5.0f, mstory5_BowserProcMarioData3.z);
    omPrcSetDestructor(0, mstory5_BowserIdleMario1);
    mstory5_BowserProcMarioData2.func = mstory5_IdleStepMario;
    while (1) {
        mstory5_BowserProcMarioData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of Bowser that does nothing.
void mstory5_BowserIdleMario1(void) {
}

void mstory5_StarStepMario7();
void mstory5_StarStepMario8();
void mstory5_ScriptStepMario1();
void mstory5_DaisyStepMario3();

#define M5MOT(o, m, t, l) Hu3DMotionShiftSet((o)->model[1], HmfModelData[(o)->motion[m]].unk02, 0, t, l)

// A step of Bowser: moves, turns, changes motion, plays a voice, plays sound, shows messages, shows or hides models, places models.
void mstory5_BowserStepMario1(omObjData *obj) {
    s16 model = obj->model[1];
    omObjData *obj3 = mstory5_Actors[3].obj;
    omObjData *obj7 = mstory5_Actors[7].obj;
    omObjData *obj0 = mstory5_Actors[0].obj;
    omObjData *obj1 = mstory5_Actors[1].obj;
    Vec rot;
    Vec pos;
    Vec vel;
    f32 scale;
    f32 scale2;
    f32 t;

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    mstory5_StarStepMario2();
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A55 : 0x5B49);
    mstory5_MesWinHide();
    mstory5_Actors[7].func = mstory5_StarStepMario7;
    M5MOT(obj3, 0, 10, 2);
    HuPrcSleep(40);
    mstory5_ObjRotToXYZ(obj3, 0.0f, -90.0f, 0.0f, 10);
    M5MOT(obj3, 1, 10, 2);
    mstory5_VoiceStartMario(3, 0x1F);
    mstory5_ObjMoveToXYZ(obj3, HmfModelData[obj3->model[1]].pos.x - 50.0f, HmfModelData[obj3->model[1]].pos.y, HmfModelData[obj3->model[1]].pos.z, 10);
    mstory5_VoiceStopMario(3);
    M5MOT(obj3, 0, 10, 2);
    while (!(mstory5_Actors[7].flags & 1)) {
        HuPrcVSleep();
    }
    mstory5_ObjMoveToXYZ(obj, 300.0f, 0.0f, 380.0f, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    mstory5_MotionEndWait(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ModelFaceSet(obj->model[1], mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario3Data1);
    mstory5_ObjRotToXYZ(obj3, 0.0f, 90.0f, 0.0f, 10);
    M5MOT(obj3, 7, 10, 0);
    HuAudFXPlay(0x2B3);
    mstory5_MotionEndWait(obj3->model[1]);
    M5MOT(obj3, 0, 10, 2);
    M5MOT(obj3, 8, 10, 0);
    HuPrcSleep(3);
    Hu3DMotionAttrChange(obj3->model[1], 1, 1);
    HuPrcSleep(10);
    Hu3DMotionAttrChange(obj3->model[1], 1, 0);
    HuPrcSleep(6);
    HuAudFXPlay(0x21D);
    mstory5_TumbleStepMario4Data11 = mstory5_ScriptStepMario1;
    mstory5_Actors[3].func = mstory5_DaisyStepMario3;
    Hu3DMotionTimeSet(obj0->model[4], 0.0f);
    Hu3DModelPosSet(obj0->model[4], 180.0f, 0.0f, 480.0f);
    Hu3DModelAttrChange(obj0->model[4], 4, 0);
    mstory5_Actors[1].func = (void (*)(void))mstory5_TumbleStepMario3;
    M5MOT(obj7, 5, 10, 2);
    mstory5_Actors[7].func = mstory5_StarStepMario8;
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    rot.x = HmfModelData[model].rot.x;
    rot.y = HmfModelData[model].rot.y;
    rot.z = HmfModelData[model].rot.z;
    scale = 1.0f;
    scale2 = 3.0f;
    vel.x = -111.666664f;
    vel.y = 66.666664f;
    vel.z = -100.0f;
    t = 0.0f;
    while (TRUE) {
        pos.x += vel.x;
        pos.y += vel.y;
        pos.z += vel.z;
        vel.x *= 0.85f;
        vel.y *= 0.85f;
        vel.z *= 0.85f;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(obj->model[2], pos.x, 0.0f, pos.z);
        rot.z += 2.25f;
        Hu3DModelRotSet(model, rot.x, rot.y, rot.z);
        Hu3DModelScaleSet(model, scale, scale, scale);
        scale = vel.z / -100.0f;
        Hu3DModelScaleSet(obj->model[2], scale2, 1.0f, scale2);
        scale2 -= 0.5f;
        if (scale2 < 0.0f) {
            scale2 = 0.0f;
        }
        if (t >= 20.0f) {
            break;
        }
        t += 1.0f;
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelPosSet(obj->model[3], HmfModelData[model].pos.x, HmfModelData[model].pos.y, HmfModelData[model].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    HuAudFXPlay(0x21E);
    while (!(mstory5_Actors[4].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(35);
    mstory5_Actors[7].flags |= 2;
    HuPrcSleep(50);
    mstory5_ObjRotToXYZ(obj3, 0.0f, 0.0f, 0.0f, 10);
    HuCharTexAnimStart(obj3->model[1], 2, 7, mstory5_PlayerStepMario1Data11[4]);
    M5MOT(obj3, 4, 10, 0);
    mstory5_MotionEndWait(obj3->model[1]);
    HuAudFXPlay(0x27C);
    M5MOT(obj3, 5, 10, 2);
    HuPrcSleep(20);
    mstory5_ObjRotToXYZ(obj3, 0.0f, -90.0f, 0.0f, 20);
    HuPrcSleep(10);
    mstory5_ObjRotToXYZ(obj1, 0.0f, -30.0f, 0.0f, 10);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A58 : 0x5B4C);
    mstory5_MesWinHide();
    mstory5_ObjRotToXYZ(obj1, 0.0f, 0.0f, 0.0f, 10);
    HuPrcSleep(60);
    mstory5_ObjRotToXYZ(obj7, 0.0f, 20.0f, 0.0f, 10);
    M5MOT(mstory5_Actors[7].obj, 2, 10, 2);
    mstory5_MesWinShow();
    mstory5_MesSay(mstory5_IsPlayerChr(0) == 0 ? 0x5A59 : 0x5B4D);
    mstory5_MesWinHide();
    M5MOT(obj7, 5, 10, 2);
    HuCharTexAnimStart(obj3->model[1], 2, 7, mstory5_PlayerStepMario1Data11[2]);
    mstory5_ObjRotToXYZ(obj3, 0.0f, 0.0f, 0.0f, 10);
    M5MOT(obj3, 13, 10, 0);
    mstory5_MotionEndWait(obj3->model[1]);
    M5MOT(obj3, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj3, 0.0f, 90.0f, 0.0f, 10);
    mstory5_Actors[4].flags |= 2;
    mstory5_Actors[4].func = mstory5_IdleStepMario;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_GuestProcMarioData2;
extern Vec mstory5_GuestProcMarioData3;
extern const Vec mstory5_GuestProcMarioData1;
void mstory5_GuestIdleMario1();

// Create the second guest model and run its steps.
void mstory5_GuestProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_GuestProcMarioData2.obj = obj;
    mstory5_GuestProcMarioData2.unk8 = 0;
    mstory5_GuestProcMarioData2.unkC = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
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
    mstory5_GuestProcMarioData3 = mstory5_GuestProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_GuestProcMarioData3.x, mstory5_GuestProcMarioData3.y, mstory5_GuestProcMarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_GuestProcMarioData3.x, -5.0f, mstory5_GuestProcMarioData3.z);
    omPrcSetDestructor(0, mstory5_GuestIdleMario1);
    mstory5_GuestProcMarioData2.func = mstory5_IdleStepMario;
    while (1) {
        mstory5_GuestProcMarioData2.func(obj);
        HuPrcVSleep();
    }
}

// Step of the second guest model that does nothing.
void mstory5_GuestIdleMario1(void) {
}

// A step of the second guest model: moves, turns, changes motion, shows or hides models, places models.
void mstory5_GuestStepMario1(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjMoveToXYZ(obj, 100.0f, pos.y, pos.z, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj, 0.0f, 210.0f, 0.0f, 10);
    while (!(mstory5_Actors[0].flags & 1)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
        mstory5_MotionEndWait(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} mstory5_GuestCopyProcMarioData2;
extern Vec mstory5_GuestCopyProcMarioData3;
extern const Vec mstory5_GuestCopyProcMarioData1;
void mstory5_GuestCopyIdleMario1();

// Create the copy of the guest model and run its steps.
void mstory5_GuestCopyProcMario(void) {
    omObjData *obj;
    omObjData *temp_s0;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mstory5_GuestCopyProcMarioData2.obj = obj;
    mstory5_GuestCopyProcMarioData2.unk8 = 0;
    mstory5_GuestCopyProcMarioData2.unkC = 0;
    temp_s0 = (&mstory5_GuestCopyProcMarioData2)[-1].obj;
    obj->model[1] = Hu3DModelLink(temp_s0->model[1]);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    Hu3DMotionCopy(obj->model[1], temp_s0->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    mstory5_GuestCopyProcMarioData3 = mstory5_GuestCopyProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_GuestCopyProcMarioData3.x, mstory5_GuestCopyProcMarioData3.y, mstory5_GuestCopyProcMarioData3.z);
    Hu3DModelPosSet(obj->model[2], mstory5_GuestCopyProcMarioData3.x, -5.0f, mstory5_GuestCopyProcMarioData3.z);
    omPrcSetDestructor(0, mstory5_GuestCopyIdleMario1);
    mstory5_GuestCopyProcMarioData2.func = mstory5_IdleStepMario;
    while (1) {
        mstory5_GuestCopyProcMarioData2.func(obj);
        HuPrcVSleep();
    }
}

// A step of the copy of the guest model: moves, turns, changes motion, shows or hides models, places models.
void mstory5_GuestCopyStepMario1(omObjData *obj) {
    s16 model = obj->model[1];
    omObjData *other = mstory5_Actors[5].obj;
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    mstory5_ObjMoveToXYZ(obj, -100.0f, pos.y, pos.z, 30);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    mstory5_ObjRotToXYZ(obj, 0.0f, 200.0f, 0.0f, 10);
    while (!(mstory5_Actors[0].flags & 1)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 2);
        mstory5_MotionEndWait(model);
    }
}

// Step of the copy of the guest model that does nothing.
void mstory5_GuestCopyIdleMario1(void) {
}

extern Vec mstory5_StarProcMarioData4;
extern const Vec mstory5_StarProcMarioData2;
extern s32 mstory5_StarProcMarioData1;
void mstory5_StarIdleMario1();
void Hu3DModelObjReplace(s16, char *, s16, char *);

// Create the Millennium Star and run its steps.
void mstory5_StarProcMario(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 10, 8, -1, NULL);
    mstory5_StarProcMarioData3[0].obj = obj;
    mstory5_StarProcMarioData3[0].unk8 = 0;
    mstory5_StarProcMarioData3[0].unkC = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA012E);
    MotionRead(obj, 3, 0xA0127);
    MotionRead(obj, 4, 0xA0126);
    MotionRead(obj, 5, 0xA012A);
    obj->model[2] = Hu3DModelLink(mstory5_ModelRoot);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    obj->model[3] = ModelRead3(0x1D002E, 0x6B9);
    obj->model[4] = ModelRead3(0x1D002E, 0x6B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelScaleSet(obj->model[5], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[5]);
    Hu3DModelObjReplace(obj->model[3], "c208nk0-r_eye", obj->model[5], "r_eye");
    Hu3DModelObjReplace(obj->model[4], "c208nk0-r_eye", obj->model[5], "l_eye");
    obj->model[6] = ModelRead3(0x1D002F, 0x6B9);
    obj->model[7] = ModelRead3(0x1D002F, 0x6B9);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    obj->model[8] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelAttrChange(obj->model[8], 4, 4);
    Hu3DModelScaleSet(obj->model[8], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[8]);
    Hu3DModelObjReplace(obj->model[6], "c208nk1-r_eye", obj->model[8], "r_eye");
    Hu3DModelObjReplace(obj->model[7], "c208nk1-r_eye", obj->model[8], "l_eye");
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    mstory5_StarProcMarioData4 = mstory5_StarProcMarioData2;
    Hu3DModelPosSet(obj->model[1], mstory5_StarProcMarioData4.x, mstory5_StarProcMarioData4.y, mstory5_StarProcMarioData4.z);
    Hu3DModelPosSet(obj->model[2], mstory5_StarProcMarioData4.x, -5.0f, mstory5_StarProcMarioData4.z);
    omPrcSetDestructor(0, mstory5_StarIdleMario1);
    mstory5_StarProcMarioData3[0].func = mstory5_IdleStepMario;
    mstory5_StarProcMarioData1 = 1;
    while (TRUE) {
        mstory5_StarProcMarioData3[0].func(obj);
        HuPrcVSleep();
    }
}

// A step of the Millennium Star: shows or hides models, places models.
void mstory5_StarStepMario1(void) {
    omObjData *obj = mstory5_StarProcMarioData3[0].obj;
    s16 m[2];

    m[0] = obj->model[1];
    m[1] = obj->model[5];
    Hu3DModelAttrChange(m[0], 4, 4);
    Hu3DModelAttrChange(m[1], 4, 0);
    HmfModelData[m[1]].pos.x = HmfModelData[m[0]].pos.x;
    HmfModelData[m[1]].pos.y = HmfModelData[m[0]].pos.y;
    HmfModelData[m[1]].pos.z = HmfModelData[m[0]].pos.z;
    HmfModelData[m[1]].rot.x = HmfModelData[m[0]].rot.x;
    HmfModelData[m[1]].rot.y = HmfModelData[m[0]].rot.y;
    HmfModelData[m[1]].rot.z = HmfModelData[m[0]].rot.z;
    HmfModelData[m[1]].scale.x = HmfModelData[m[0]].scale.x;
    HmfModelData[m[1]].scale.y = HmfModelData[m[0]].scale.y;
    HmfModelData[m[1]].scale.z = HmfModelData[m[0]].scale.z;
    obj->model[1] = m[1];
    obj->model[5] = m[0];
}

// A step of the Millennium Star.
void mstory5_StarStepMario2(void) {
    mstory5_StarStepMario1();
}

// A step of the Millennium Star: shows or hides models, places models.
void mstory5_StarStepMario3(void) {
    omObjData *obj = mstory5_StarProcMarioData3[0].obj;
    s16 m[2];

    m[0] = obj->model[1];
    m[1] = obj->model[8];
    Hu3DModelAttrChange(m[0], 4, 4);
    Hu3DModelAttrChange(m[1], 4, 0);
    HmfModelData[m[1]].pos.x = HmfModelData[m[0]].pos.x;
    HmfModelData[m[1]].pos.y = HmfModelData[m[0]].pos.y;
    HmfModelData[m[1]].pos.z = HmfModelData[m[0]].pos.z;
    HmfModelData[m[1]].rot.x = HmfModelData[m[0]].rot.x;
    HmfModelData[m[1]].rot.y = HmfModelData[m[0]].rot.y;
    HmfModelData[m[1]].rot.z = HmfModelData[m[0]].rot.z;
    HmfModelData[m[1]].scale.x = HmfModelData[m[0]].scale.x;
    HmfModelData[m[1]].scale.y = HmfModelData[m[0]].scale.y;
    HmfModelData[m[1]].scale.z = HmfModelData[m[0]].scale.z;
    obj->model[1] = m[1];
    obj->model[8] = m[0];
}

// A step of the Millennium Star.
void mstory5_StarStepMario4(void) {
    mstory5_StarStepMario3();
}

// Step of the Millennium Star that does nothing.
void mstory5_StarIdleMario1(void) {
}

// A step of the Millennium Star: moves, turns, shows or hides models, places models.
void mstory5_StarStepMario5(omObjData *obj) {
    omObjData *o = mstory5_StarProcMarioData3[0].obj;
    s16 model = o->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    mstory5_ObjRotToXYZ(o, 0.0f, 90.0f, 0.0f, 20);
    mstory5_ObjMoveToXYZ(o, pos.x + 1000.0f, pos.y, pos.z, 30);
    Hu3DModelAttrChange(o->model[1], 4, 4);
    Hu3DModelAttrChange(o->model[2], 4, 4);
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
}

// A step of the Millennium Star: turns.
void mstory5_StarStepMario6(omObjData *arg0) {
    mstory5_ObjRotTo(arg0, &mstory5_StarStepMario6Data1, 20);
    mstory5_StarStepMario6Data2 = mstory5_IdleStepMario;
}

// A step of the Millennium Star: turns, changes motion, places models.
void mstory5_StarStepMario7(void) {
    omObjData *objs[4];
    f32 dist[3];
    f32 spd[3];
    s32 time = 20;
    s32 i;
    s32 j;

    dist[0] = 150.0f;
    dist[1] = 350.0f;
    dist[2] = 400.0f;
    spd[0] = 150.0f / time;
    spd[1] = 350.0f / time;
    spd[2] = 400.0f / time;
    objs[0] = mstory5_Actors[0].obj;
    objs[1] = mstory5_Actors[1].obj;
    objs[2] = mstory5_Actors[7].obj;
    objs[3] = mstory5_Actors[3].obj;
    mstory5_ObjRotToXYZ(objs[0], 0.0f, 90.0f, 0.0f, 10);
    mstory5_ObjRotToXYZ(objs[1], 0.0f, 90.0f, 0.0f, 10);
    mstory5_ObjRotToXYZ(objs[2], 0.0f, 90.0f, 0.0f, 10);
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].pos.x -= spd[i];
            HmfModelData[objs[i]->model[2]].pos.x -= spd[i];
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    mstory5_Actors[7].flags |= 1;
    mstory5_Actors[7].func = mstory5_IdleStepMario;
}

typedef struct MStory5F3 {
    f32 v[3];
} MStory5F3;
extern const MStory5F3 mstory5_StarStepMario8Data1;
extern const MStory5F3 mstory5_StarStepMario8Data2;

// A step of the Millennium Star: changes motion.
void mstory5_StarStepMario8(void) {
    omObjData *objs[3];
    MStory5F3 turn = mstory5_StarStepMario8Data1;
    MStory5F3 tilt = mstory5_StarStepMario8Data2;
    s32 time = 20;
    s32 i;
    s32 j;

    objs[0] = mstory5_Actors[0].obj;
    objs[1] = mstory5_Actors[7].obj;
    objs[2] = mstory5_Actors[1].obj;
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].rot.y += 90.0f / time;
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    while (!(mstory5_Actors[7].flags & 2)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    time = 20;
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].rot.y -= turn.v[i] / time;
            HmfModelData[objs[i]->model[1]].rot.x += tilt.v[i] / time;
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    mstory5_Actors[7].func = mstory5_IdleStepMario;
}

// A step of the Millennium Star: turns.
void mstory5_StarStepMario9(omObjData *obj) {
    HuPrcSleep(60);
    mstory5_ObjRotToXYZ(obj, 0.0f, 30.0f, 0.0f, 50);
    mstory5_StarStepMario6Data2 = mstory5_IdleStepMario;
}

// Make the Millennium Star float up and down.
void mstory5_StarFloatMario1(void) {
    f32 angle = 0.0f;
    omObjData *obj;
    s32 model;
    Vec pos;
    f32 y;

    if (mstory5_StarProcMarioData1 != 0) {
        obj = mstory5_StarProcMarioData3[0].obj;
        pos.y = HmfModelData[obj->model[1]].pos.y;
        while (TRUE) {
            model = (u16)obj->model[1];
            pos.x = HmfModelData[(s16)model].pos.x;
            pos.z = HmfModelData[(s16)model].pos.z;
            y = sindf(angle) * 25.0f + 25.0f;
            angle += 2.0f;
            angle = (angle >= 360.0f) ? angle - 360.0f : angle;
            if (mstory5_TumbleStepMario4Data1 != 1) {
                Hu3DModelPosSet((s16)model, pos.x, y + pos.y, pos.z);
            }
            HuPrcVSleep();
        }
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory5_EffectProcMarioData3;
extern Vec mstory5_EffectProcMarioData4;
extern const Vec mstory5_EffectProcMarioData1;
extern const s32 mstory5_EffectProcMarioData2[];
extern s16 mstory5_EffectProcMarioData5;
void mstory5_EffectIdleMario1();

// Create the effect models and run its steps.
void mstory5_EffectProcMario(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    mstory5_EffectProcMarioData3.obj = obj;
    mstory5_EffectProcMarioData3.unk8 = 0;
    mstory5_EffectProcMarioData3.unkC = 0;
    obj->model[1] = ModelRead3(mstory5_EffectProcMarioData2[0], 0x20299);
    obj->model[2] = ModelRead3(mstory5_EffectProcMarioData2[1], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    mstory5_EffectProcMarioData4 = mstory5_EffectProcMarioData1;
    Hu3DModelPosSet(obj->model[1], mstory5_EffectProcMarioData4.x, mstory5_EffectProcMarioData4.y, mstory5_EffectProcMarioData4.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    mstory5_EffectProcMarioData5 = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(mstory5_EffectProcMarioData5, 60.0f);
    HuParticleFlagSet(mstory5_EffectProcMarioData5, 1, 0);
    Hu3DModelAttrChange(mstory5_EffectProcMarioData5, 4, 4);
    omPrcSetDestructor(0, mstory5_EffectIdleMario1);
    mstory5_EffectProcMarioData3.func = mstory5_IdleStepMario;
    while (1) {
        mstory5_EffectProcMarioData3.func(obj);
        HuPrcVSleep();
    }
}

// Step of the effect models that does nothing.
void mstory5_EffectIdleMario1(void) {
}

extern Vec mstory5_EffectStepMario1Data1[];
extern Vec mstory5_EffectStepMario1Data2[];
// A step of the effect models: changes motion, plays sound, shows or hides models, places models.
void mstory5_EffectStepMario1(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)mstory5_PathCreate(mstory5_EffectStepMario1Data1, 0);
    path[1] = (SplinePath *)mstory5_PathCreate(mstory5_EffectStepMario1Data2, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(mstory5_EffectProcMarioData5, 4, 0);
    HuParticleFlagSet(mstory5_EffectProcMarioData5, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory5_PathEval(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory5_EffectProcMarioData5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = mstory5_StarProcMarioData3[0].obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[3]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    mstory5_StarProcMarioData3[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        mstory5_PathEval(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(mstory5_EffectProcMarioData5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    HuParticleFlagSet(mstory5_EffectProcMarioData5, 1, 0);
    HuAudFXPlay(0x21A);
    mstory5_PathFree((UnkBufferHeader *)path[0]);
    mstory5_PathFree((UnkBufferHeader *)path[1]);
    mstory5_EffectProcMarioData3.unk8 = 1;
    mstory5_EffectProcMarioData3.func = mstory5_IdleStepMario;
}

// A step of the effect models: plays sound, shows or hides models, places models.
void mstory5_EffectStepMario2(omObjData *obj) {
    PathInfo *path;
    Vec pos;
    f32 t;
    s32 i;

    path = mstory5_PathCreate(&mstory5_EffectStepMario2Data1, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuParticleFlagSet(mstory5_EffectProcMarioData5, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        mstory5_PathEval((SplinePath *)path, t * t, &pos);
        pos.x += -100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory5_EffectProcMarioData5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    while (!(mstory5_Actors[8].flags & 0x10)) {
        HuPrcVSleep();
    }
    for (i = 0; i < 50; i++) {
        t = 1.0f - i * 0.02f;
        mstory5_PathEval((SplinePath *)path, t * t, &pos);
        pos.x += -100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(mstory5_EffectProcMarioData5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    HuParticleFlagSet(mstory5_EffectProcMarioData5, 1, 0);
    mstory5_PathFree((UnkBufferHeader *)path);
    mstory5_Actors[8].flags = 8;
    mstory5_Actors[8].func = mstory5_IdleStepMario;
}

// Turn one character toward another.
void mstory5_ObjFaceMario(omObjData *arg0, omObjData *arg1) {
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

// Keep the effect models turned to another character.
void mstory5_EffectFaceMario1(s32 arg0) {
    mstory5_ObjFaceMario(arg0, mstory5_DaisyProcMarioData2.obj);
}

// Run one script of the scene.
void mstory5_ScriptProcAMario(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory5_PlayerStepMario1Data9.obj = obj;
    mstory5_PlayerStepMario1Data9.unk08 = 0;
    mstory5_PlayerStepMario1Data9.unk0C = 0;
    mstory5_PlayerStepMario1Data9.func = (void *)mstory5_IdleStepMario;
    for (;;) {
        mstory5_PlayerStepMario1Data9.func(obj);
        HuPrcVSleep();
    }
}

// Run another script of the scene.
void mstory5_ScriptProcBMario(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    mstory5_PlayerStepMario1Data10.obj = obj;
    mstory5_PlayerStepMario1Data10.unk08 = 0;
    mstory5_PlayerStepMario1Data10.unk0C = 0;
    mstory5_PlayerStepMario1Data10.func = (void *)mstory5_IdleStepMario;
    for (;;) {
        mstory5_PlayerStepMario1Data10.func(obj);
        HuPrcVSleep();
    }
}

// A step of the scene: moves, shows messages.
void mstory5_ScriptStepMario1(void) {
    mstory5_MesWinShow();
    if (mstory5_IsPlayerChr(0) == 0) {
        mstory5_MesStart(0x5A56);
    } else {
        mstory5_MesStart(0x5B4A);
    }
    mstory5_MesWait();
    mstory5_MesWinHide();
    mstory5_ScriptStepMario1Data1[0] |= 0x10;
    mstory5_TumbleStepMario4Data11 = mstory5_IdleStepMario;
}

void mstory5_ObjJump(omObjData *, f32, s32);
void mstory5_ScriptStepMario5(void);

// A step of the scene: moves, changes motion, plays a voice.
void mstory5_ScriptStepMario2(omObjData *obj) {
    mstory5_ObjFaceMario(obj, mstory5_Actors[0].obj);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 30, 2);
    mstory5_VoiceStartMario(3, 31);
    mstory5_ObjJump(obj, 4.5f, 15);
    mstory5_VoiceStopMario(3);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    mstory5_Actors[3].func = mstory5_IdleStepMario;
    mstory5_TumbleStepMario4Data12 = mstory5_ScriptStepMario5;
}

// A step of the scene: places models.
void mstory5_ScriptStepMario3(omObjData *arg0) {
    while (TRUE) {
        s16 model = arg0->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[arg0->model[1]].pos.y = 100.0f;
    mstory5_TumbleProcMarioData4 = mstory5_IdleStepMario;
}

// A step of the scene: turns.
void mstory5_ScriptStepMario4(omObjData *arg0) {
    Vec pos = mstory5_ScriptStepMario4Data1;

    mstory5_ObjRotTo(arg0, &pos, 10);
    mstory5_StarStepMario6Data2 = mstory5_IdleStepMario;
}

extern s16 mstory5_ScriptStepMario5Data1;
void HuCharTexAnimStart(s16, s16, s16, s16);

// A step of the scene: moves, changes motion, plays a voice.
void mstory5_ScriptStepMario5(void) {
    omObjData *obj = mstory5_Actors[0].obj;

    mstory5_ObjFaceMario(obj, mstory5_Actors[3].obj);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].unk02, 0, 30, 2);
    mstory5_VoiceStartMario(0, 31);
    mstory5_ObjJump(obj, 3.5f, 15);
    mstory5_VoiceStopMario(0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_ScriptStepMario5Data1);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[11]].unk02, 0, 30, 2);
    HuCharTexAnimStart(mstory5_Actors[3].obj->model[1], 2, 7, mstory5_DaisyProcMarioData4[0]);
    Hu3DMotionShiftSet(mstory5_Actors[3].obj->model[1], HmfModelData[mstory5_Actors[3].obj->motion[11]].unk02, 0, 30, 2);
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
}

// A step of the scene: turns, places models.
void mstory5_ScriptStepMario6(omObjData *obj) {
    u16 model = obj->model[1];
    Vec pos;
    Vec rot;
    s16 i;
    f32 y;

    rot = mstory5_ScriptStepMario6Data1;
    pos.x = HmfModelData[(s16)model].pos.x;
    pos.y = HmfModelData[(s16)model].pos.y;
    pos.z = HmfModelData[(s16)model].pos.z;
    mstory5_ModelFaceSet(model, mstory5_TumbleProcMarioData8, mstory5_TumbleStepMario3Data1);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[(s16)model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mstory5_ObjRotTo(obj, &rot, 5);
    mstory5_ModelFaceSet(model, mstory5_TumbleProcMarioData8, mstory5_TumbleProcMarioData7);
    mstory5_Actors[1].flags |= 2;
    mstory5_Actors[1].func = (void (*)(void))mstory5_EffectFaceMario1;
}

extern const Vec mstory5_ScriptStepMario7Data1;

// A step of the scene: moves, turns, changes motion, shows or hides models, places models.
void mstory5_ScriptStepMario7(void) {
    Vec end = mstory5_ScriptStepMario7Data1;
    Vec pos;
    omObjData *obj = mstory5_Actors[0].obj;

    pos.x = HmfModelData[obj->model[1]].pos.x - 5.0f;
    pos.y = HmfModelData[obj->model[1]].pos.y;
    pos.z = 500.0f;
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DMotionTimeSet(obj->model[4], 0.0f);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerStepMario1Data11[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].unk02, 0, 30, 0);
    mstory5_ObjMoveTo(obj, &pos, 10);
    mstory5_MotionEndWait(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, mstory5_PlayerStepMario1Data11[-2]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    mstory5_ObjRotTo(obj, &end, 10);
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
}

extern const Vec mstory5_ScriptStepMario8Data1;

// A step of the scene: moves, turns, changes motion, shows or hides models, places models.
void mstory5_ScriptStepMario8(omObjData *obj) {
    Vec end = mstory5_ScriptStepMario8Data1;
    Vec pos = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    HuCharTexAnimStart(obj->model[1], 2, 7, mstory5_PlayerStepMario1Data11[5]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[14]].unk02, 0, 30, 0);
    mstory5_ObjMoveTo(obj, &pos, 10);
    mstory5_MotionEndWait(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, 7, mstory5_PlayerStepMario1Data11[2]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    mstory5_ObjRotTo(obj, &end, 10);
    mstory5_DaisyStepMario2Data1 = mstory5_IdleStepMario;
}

// A step of the scene: turns, changes motion.
void mstory5_ScriptStepMario9(void) {
    omObjData *obj = mstory5_Actors[0].obj;

    mstory5_ObjRotToXYZ(obj, 0.0f, 0.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
}

// A step of the scene: turns, changes motion.
void mstory5_ScriptStepMario10(void) {
    omObjData *obj = mstory5_DaisyProcMarioData2.obj;

    mstory5_ObjRotToXYZ(obj, 0.0f, 0.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[13]].unk02, 0, 10, 0);
    mstory5_DaisyProcMarioData2.func = mstory5_IdleStepMario;
}

const Vec mstory5_StarStepMario6Data1 = { 0.0f, 10.0f, 0.0f };

const MStory5F3 mstory5_StarStepMario8Data1 = { { 90.0f, 135.0f, 135.0f } };

const MStory5F3 mstory5_StarStepMario8Data2 = { { 0.0f, 10.0f, 20.0f } };
const u32 mstory5_MenuData11[] = { 0x1d0003, 0x1d0004, 0x1d0005, 0x1d0006 };

const s32 mstory5_EffectProcMarioData2[] = { 0x1D0007, 0x1D0008, 0x1D0009 };

const Vec mstory5_ScriptStepMario4Data1 = { 0.0f, 0.0f, 0.0f };

const Vec mstory5_ScriptStepMario6Data1 = { 0.0f, 167.0f, 0.0f };

const Vec mstory5_ScriptStepMario7Data1 = { 0.0f, 180.0f, 0.0f };

const Vec mstory5_ScriptStepMario8Data1 = { 0.0f, -180.0f, 0.0f };

// Start a character voice.
void mstory5_VoiceStartMario(s32 idx, s32 se) {
    if (mstory5_Actors[idx].unk0C == 0) {
        mstory5_Actors[idx].unk0C = 1;
        mstory5_Actors[idx].unk10 = se;
        switch (idx) {
            case 0:
                mstory5_Actors[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (mstory5_IsPlayerChr(0) == 0) {
                    mstory5_Actors[idx].unk14 = CharFXPlay(se, 0);
                } else {
                    mstory5_Actors[idx].unk14 = CharFXPlay(se, 1);
                }
                break;
            case 3:
                mstory5_Actors[idx].unk14 = CharFXPlay(se, 7);
                break;
            case 1:
            case 4:
            case 5:
            case 6:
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
extern StorySound mstory5_VoiceStopMarioData1[];

// Stop a character voice.
void mstory5_VoiceStopMario(s32 index) {
    if (mstory5_VoiceStopMarioData1[index].active == 1) {
        mstory5_VoiceStopMarioData1[index].active = 0;
        switch (index) {
            case 0:
            case 2:
            case 3:
                HuAudFXStop(mstory5_VoiceStopMarioData1[index].seNo);
                break;
            case 1:
            case 4:
            case 5:
            case 6:
                break;
        }
    }
}

// Play the voices in time with the motions.
void mstory5_VoiceProcMario(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 9; i++) {
            if (mstory5_Actors[i].unk0C == 1 && HmfModelData[mstory5_Actors[i].obj->model[1]].unk40 == 0.0f) {
                se = mstory5_Actors[i].unk10;
                switch (i) {
                    case 0:
                        mstory5_Actors[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (mstory5_IsPlayerChr(0) == 0) {
                            mstory5_Actors[i].unk14 = CharFXPlay(se, 0);
                        } else {
                            mstory5_Actors[i].unk14 = CharFXPlay(se, 1);
                        }
                        break;
                    case 3:
                        mstory5_Actors[i].unk14 = CharFXPlay(se, 7);
                        break;
                    case 1:
                    case 4:
                    case 5:
                    case 6:
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}

/* Unreferenced zero rodata that follows this function's jump table in the original. */
const s32 mstory5_MenuData12[3] = { 0, 0, 0 };

// A step of the scene.
void mstory5_ScriptStepMario11(void) {
    f32 vol;
    f32 step;
    s32 i;

    step = 0.35f;
    vol = 0.0f;
    if (mstory5_ScriptStepMario11Data1 == 1) {
        for (i = 0; i < 180; i++) {
            HuAudFXVolSet(mstory5_ScriptStepMario11Data2, (s32)vol + 0x40);
            vol += step;
            HuPrcVSleep();
        }
        HuAudFXVolSet(mstory5_ScriptStepMario11Data2, 0x7F);
    }
    mstory5_TumbleStepMario4Data12 = mstory5_IdleStepMario;
}
