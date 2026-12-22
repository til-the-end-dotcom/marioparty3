#include "common.h"

extern const Vec mstory2_EndTumbleProcData1;
extern Vec mstory2_EndTumbleProcData3;
extern s16 mstory2_EndTumbleProcData4[];
void mstory2_EndIdle(void);
void mstory2_EndTumbleIdle(void);
extern f32 mstory2_EndTumbleUpdateData1;
extern f32 mstory2_EndStarUpdateData1;
extern f32 mstory2_EndStarUpdateData2;
extern f32 mstory2_EndStarUpdateData3;
extern s32 mstory2_EndStarUpdateData4;
extern s16 mstory2_SceneEndData1;
void mstory2_EndScriptProc(void);
void mstory2_EndTumbleProc();
void mstory2_EndStarProc(void);
void mstory2_MesWinShow(void);
void mstory2_MesWinHide(void);
void mstory2_MesSay(s32);
void mstory2_MesWinCreate(void);
s16 mstory2_MesChoiceGet(void);
void mstory2_EndAnswerA(void);
void mstory2_EndAnswerB(void);
extern s16 mstory2_EndAnswerBData1;
extern s16 mstory2_EndAnswerAData2;
void mstory2_ModelFaceSet(s16, s16, s16);
void mstory2_ExitSetA(void);
typedef struct MStory2Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} MStory2Cast; // sizeof 0x14
extern MStory2Cast mstory2_VoiceProcPeachData1[];
typedef struct StoryObjState {
    omObjData *obj;
    void (*func)(omObjData *);
    s32 unk_08;
} StoryObjState;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_StarProcPeachData2;
extern HmfModel *HmfModelData;
typedef struct MStory2Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ void (*func)(void);
} MStory2Actor;
extern Vec mstory2_StarTurnBPeachData1;
typedef struct MStory2ObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
} MStory2ObjCtl;
extern MStory2ObjCtl mstory2_EndScriptProcData1;
void mstory2_EndAsk(omObjData *);
void mstory2_EndScriptKill(void);
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
extern Vec mstory2_TumbleMoveToPeachData1;
extern Vec mstory2_TumbleMoveAwayPeachData1;
extern Vec mstory2_TumbleSettlePeachData1;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} mstory2_SpotProcPeachData2;

// Start the last scene, with a question for the player.
void mstory2_SceneEnd(void) {
    mstory2_MesWinCreate();
    mstory2_SceneEndData1 = ModelRead3(9, 0x2B9);
    omAddPrcObj(mstory2_EndTumbleProc, 0x1001, 0x1000, 0);
    omAddPrcObj(mstory2_EndStarProc, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    omAddPrcObj(mstory2_EndScriptProc, 0x1001, 0x1000, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(mstory2_SceneEndData1, 4, 4);
}

// Step that does nothing.
void mstory2_EndIdle(void) {
}

// Run the last scene script.
void mstory2_EndScriptProc(void) {
    omObjData *obj = omAddObj(0x14, 0, 0, -1, NULL);

    mstory2_EndScriptProcData1.obj = obj;
    mstory2_EndScriptProcData1.unk08 = 0;
    mstory2_EndScriptProcData1.func = mstory2_EndAsk;
    omPrcSetDestructor(0, mstory2_EndScriptKill);
    while (TRUE) {
        mstory2_EndScriptProcData1.func(obj);
        HuPrcVSleep();
    }
}

// Destructor of the script.
void mstory2_EndScriptKill(void) {
}

// Ask the question and act on the answer.
void mstory2_EndAsk(omObjData *obj) {
    s16 choice;

    HuPrcSleep(40);
    HuAudFXPlay(0x159);
    mstory2_MesWinShow();
    mstory2_MesSay(0x5A7F);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[1]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(0x5A80);
    choice = mstory2_MesChoiceGet();
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[0]].unk02, 0, 10, 2);
    switch (choice) {
        case 0:
            mstory2_VoiceProcPeachData1[14].func = mstory2_EndAnswerA;
            break;
        case 1:
            mstory2_VoiceProcPeachData1[14].func = mstory2_EndAnswerB;
            break;
    }
}

extern s16 mstory2_EndAnswerAData1;
void mstory2_EndTumbleUpdate(omObjData *);
void mstory2_ExitSetB(void);

// Lines for the first answer.
void mstory2_EndAnswerA(void) {
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[3]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[12].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[12].obj->motion[0]].unk02, 0, 10, 0);
    mstory2_ModelFaceSet(mstory2_VoiceProcPeachData1[12].obj->model[1], mstory2_EndAnswerAData2, mstory2_EndAnswerAData1);
    mstory2_VoiceProcPeachData1[12].func = mstory2_EndTumbleUpdate;
    mstory2_VoiceProcPeachData1[12].state = 1;
    mstory2_MesWinShow();
    mstory2_MesSay(0x5A81);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[0]].unk02, 0, 10, 2);
    mstory2_VoiceProcPeachData1[13].state = 1;
    mstory2_VoiceProcPeachData1[12].state = 2;
    HuPrcSleep(20);
    while (TRUE) {
        if (mstory2_VoiceProcPeachData1[12].state == 3) {
            break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        HmfModelData[mstory2_VoiceProcPeachData1[12].obj->model[1]].pos.y += 30.0f;
        HmfModelData[mstory2_VoiceProcPeachData1[13].obj->model[1]].pos.y += 60.0f;
        HmfModelData[mstory2_VoiceProcPeachData1[12].obj->model[2]].scale.x = HmfModelData[mstory2_VoiceProcPeachData1[12].obj->model[2]].scale.z = HmfModelData[mstory2_VoiceProcPeachData1[12].obj->model[2]].scale.z - 0.075f;
        HmfModelData[mstory2_VoiceProcPeachData1[13].obj->model[2]].scale.x = HmfModelData[mstory2_VoiceProcPeachData1[13].obj->model[2]].scale.z = HmfModelData[mstory2_VoiceProcPeachData1[13].obj->model[2]].scale.z - 0.075f;
        if (HmfModelData[mstory2_VoiceProcPeachData1[12].obj->model[1]].pos.y >= 500.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mstory2_ExitSetB();
    mstory2_VoiceProcPeachData1[13].func = mstory2_EndIdle;
    mstory2_VoiceProcPeachData1[12].func = mstory2_EndIdle;
    mstory2_VoiceProcPeachData1[14].func = mstory2_EndIdle;
}

// Lines for the second answer.
void mstory2_EndAnswerB(void) {
    mstory2_ModelFaceSet(mstory2_VoiceProcPeachData1[12].obj->model[1], mstory2_EndAnswerAData2, mstory2_EndAnswerBData1);
    HuPrcSleep(20);
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[2]].unk02, 0, 10, 2);
    mstory2_MesWinShow();
    mstory2_MesSay(0x5A82);
    mstory2_MesWinHide();
    Hu3DMotionShiftSet(mstory2_VoiceProcPeachData1[13].obj->model[1], HmfModelData[mstory2_VoiceProcPeachData1[13].obj->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(30);
    mstory2_ExitSetA();
    mstory2_VoiceProcPeachData1[13].func = mstory2_EndIdle;
    mstory2_VoiceProcPeachData1[12].func = mstory2_EndIdle;
    mstory2_VoiceProcPeachData1[14].func = mstory2_EndIdle;
}

const Vec mstory2_EndTumbleProcData1 = { 138.0f, 100.0f, 514.0f };

const Vec mstory2_EndStarProcData1 = { 0.0f, 225.0f, 400.0f };
const Vec mstory2_MenuData42 = { 0.0f, 0.0f, 0.0f };

const char mstory2_EndTumbleProcData2[] = "c204n_0_DEF";

// Create Tumble.
void mstory2_EndTumbleProc(void) {
    omObjData *obj = omAddObj(0x14, 20, 20, -1, NULL);
    void *data;

    mstory2_VoiceProcPeachData1[12].obj = obj;
    mstory2_VoiceProcPeachData1[12].state = 0;
    mstory2_VoiceProcPeachData1[12].func = mstory2_EndIdle;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneEndData1);
    MotionRead(obj, 0, 0xA0076);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_EndTumbleProcData3 = mstory2_EndTumbleProcData1;
    Hu3DModelPosSet(obj->model[1], mstory2_EndTumbleProcData3.x, mstory2_EndTumbleProcData3.y, mstory2_EndTumbleProcData3.z);
    Hu3DModelPosSet(obj->model[2], mstory2_EndTumbleProcData3.x, -5.0f, mstory2_EndTumbleProcData3.z);
    data = DataRead(0xA0082);
    mstory2_EndTumbleProcData4[0] = HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, mstory2_EndTumbleProcData2);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mstory2_EndTumbleProcData4[0], 1, 0);
    HmfAnimBankSet(mstory2_EndTumbleProcData4[0], 0);
    mstory2_EndAnswerAData2 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_EndTumbleProcData4[0], 0, mstory2_EndTumbleProcData2);
    data = DataRead(0xA0084);
    mstory2_EndTumbleProcData4[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_EndAnswerAData2 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mstory2_EndTumbleProcData4[0], 0, mstory2_EndTumbleProcData2);
    data = DataRead(0xA0080);
    mstory2_EndTumbleProcData4[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mstory2_ModelFaceSet(obj->model[1], mstory2_EndAnswerAData2, mstory2_EndTumbleProcData4[0]);
    omPrcSetDestructor(0, mstory2_EndTumbleIdle);
    while (TRUE) {
        mstory2_VoiceProcPeachData1[12].func(obj);
        HuPrcVSleep();
    }
}

const char mstory2_MenuData43[4] = "";

// Step that does nothing.
void mstory2_EndTumbleIdle(void) {
}

// Move Tumble.
void mstory2_EndTumbleUpdate(omObjData *obj) {
    if (mstory2_VoiceProcPeachData1[12].state == 1) {
        HmfModelData[obj->model[1]].pos.y += mstory2_EndTumbleUpdateData1 * mstory2_EndTumbleUpdateData1 * (mstory2_EndTumbleUpdateData1 >= 0.0f ? -8.75f : 8.75f);
        if (mstory2_EndTumbleUpdateData1 > 1.5f) {
            mstory2_EndTumbleUpdateData1 = -1.5f;
        } else {
            mstory2_EndTumbleUpdateData1 += 0.2f;
        }
    } else if (mstory2_VoiceProcPeachData1[12].state == 2) {
        HmfModelData[obj->model[1]].pos.y += mstory2_EndTumbleUpdateData1 * mstory2_EndTumbleUpdateData1 * (mstory2_EndTumbleUpdateData1 >= 0.0f ? -8.75f : 8.75f);
        if (mstory2_EndTumbleUpdateData1 > 1.5f) {
            mstory2_EndTumbleUpdateData1 = 0.0f;
            Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
            mstory2_VoiceProcPeachData1[12].func = mstory2_EndIdle;
            mstory2_VoiceProcPeachData1[12].state = 3;
        } else {
            mstory2_EndTumbleUpdateData1 += 0.2f;
        }
    }
}

extern const Vec mstory2_EndStarProcData1;
extern Vec mstory2_EndStarProcData2;
extern s16 mstory2_SceneEndData1;
void mstory2_EndStarIdle(void);
void mstory2_EndStarUpdate(omObjData *obj);

// Create the Millennium Star.
void mstory2_EndStarProc(void) {
    omObjData *obj = omAddObj(0x14, 20, 20, -1, NULL);

    mstory2_VoiceProcPeachData1[13].obj = obj;
    mstory2_VoiceProcPeachData1[13].state = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    obj->model[2] = Hu3DModelLink(mstory2_SceneEndData1);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0129);
    MotionRead(obj, 2, 0xA0125);
    MotionRead(obj, 3, 0xA0128);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mstory2_EndStarProcData2 = mstory2_EndStarProcData1;
    Hu3DModelPosSet(obj->model[1], mstory2_EndStarProcData2.x, mstory2_EndStarProcData2.y, mstory2_EndStarProcData2.z);
    Hu3DModelPosSet(obj->model[2], mstory2_EndStarProcData2.x, -5.0f, mstory2_EndStarProcData2.z);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    omPrcSetDestructor(0, mstory2_EndStarIdle);
    mstory2_VoiceProcPeachData1[13].func = mstory2_EndStarUpdate;
    while (1) {
        mstory2_VoiceProcPeachData1[13].func(obj);
        HuPrcVSleep();
    }
}

// Step that does nothing.
void mstory2_EndStarIdle(void) {
}

// Make the Millennium Star float.
void mstory2_EndStarUpdate(omObjData *obj) {
    mstory2_EndStarUpdateData3 = HmfModelData[obj->model[1]].pos.y;
    mstory2_EndStarUpdateData2 = sindf(mstory2_EndStarUpdateData1) * 15.0f + 15.0f;
    mstory2_EndStarUpdateData1 += 2.0f;
    if (mstory2_EndStarUpdateData1 >= 360.0f) {
        mstory2_EndStarUpdateData1 -= 360.0f;
    }
    if (mstory2_EndStarUpdateData4 != 1) {
        Hu3DModelPosSet(obj->model[1], 0.0f, mstory2_EndStarUpdateData2 + 225.0f, 400.0f);
    }
}
