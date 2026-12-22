#include "common.h"

void chancetime_PairTurnOut();
void chancetime_TrumpetBurst(omObjData *);
extern s32 chancetime_burstShown;
extern s16 chancetime_faceAnim1Low;
extern s16 chancetime_faceLinkLow;

void chancetime_PairBlowAgain(omObjData *);

extern s32 chancetime_hopDone;
extern s32 chancetime_introDone;
void chancetime_PairRaiseStart(omObjData *);
extern void (*chancetime_pairFunc)();
extern s32 chancetime_hopping;

void chancetime_PairHop(omObjData *);

void chancetime_MoveOverTime(omObjData *, Vec *, s32, s32);
void chancetime_PairBlowAgainStart(omObjData *obj);

void chancetime_RotateOverTime(omObjData *, Vec *, s32);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern Vec D_80114E40_mstory1;
extern void (*D_801158F4_mstory1)(void);
void func_801081D8_mstory1(void);

extern Vec D_80114E4C_mstory1;
extern void (*D_801158F4_mstory1)(void);
void func_801081D8_mstory1(void);

extern Vec D_80115050_mstory1;
extern void (*D_80115984_mstory1)(void);
void func_801081D8_mstory1(void);

extern Vec D_80114F00_mstory1;
extern Vec D_80114F0C_mstory1;
extern void (*D_8011590C_mstory1)(void);

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
extern MotionLinkWork *HmfAnimTbl;

typedef struct ChanceCast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
} ChanceCast;
extern ChanceCast chancetime_pair;

s32 chancetime_MotionEndedCheck(s16 model);
void chancetime_PairTurnIn(omObjData *obj);

void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);

extern ChanceCast chancetime_trumpeters[];
extern Vec chancetime_trumpeter0Pos;
extern const char chancetime_faceAnimName[];
extern void (*chancetime_trumpeter0Func)(void);
void HmfAnimFlagSet(s16, s32, s32);
void chancetime_Trumpeter0Intro(omObjData *);

extern f32 chancetime_slideX;
void chancetime_PlayerEnter(void);
void chancetime_PairIdle(void);

extern f32 chancetime_turnBackAngleLeft;
extern f32 chancetime_turnBackAngleRight;
void chancetime_PairSlideOut(omObjData *);

typedef struct SprModelEntry {
    /* 0x00 */ s16 model;
    /* 0x02 */ char unk_02[0x22];
} SprModelEntry; // sizeof 0x24
extern SprModelEntry *D_800CBB60_main;
void chancetime_PairDestroy(void);
extern s32 chancetime_faceAnims[2];
extern s32 chancetime_faceLink;
extern s16 chancetime_burstSprites[];
s16 HuAnimDataRead(void *);

// Process: load the two trumpeters at the sides, their trumpets and burst effects.
void chancetime_PairProc(void) {
    omObjData *obj;
    void *data;
    s32 anim;
    u16 sprite;
    s8 i;

    chancetime_pair.obj = obj = omAddObj(20, 10, 16, -1, NULL);

    obj->model[1] = ModelRead3(0xA0000, 0x2A9);
    Hu3DModelPosSet(obj->model[1], -200.0f, 0.0f, -50.0f);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], -200.0f, -5.0f, -50.0f);
    Hu3DModelCameraSet(obj->model[2], 2);

    data = DataRead(0xA002A);
    chancetime_faceAnims[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chancetime_faceAnimName);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(chancetime_faceAnims[0], 1, 0);
    HmfAnimBankSet((s16)chancetime_faceAnims[0], 0);
    chancetime_faceLink =
        HmfAnimLink(HmfModelData[obj->model[1]].hmf, chancetime_faceAnims[0], 0, chancetime_faceAnimName);
    data = DataRead(0xA002B);
    chancetime_faceAnims[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);

    obj->model[3] = ModelRead3(0xA0000, 0x2A9);
    Hu3DModelPosSet(obj->model[3], 200.0f, 0.0f, -50.0f);
    Hu3DModelCameraSet(obj->model[3], 2);
    data = DataRead(0xA002A);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->model[3]].hmf, data, 0, chancetime_faceAnimName);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelDynamicFree(obj->model[3]);
    HmfAnimFlagSet(anim, 1, 0);
    HmfAnimBankSet(anim, 0);
    obj->model[4] = Hu3DModelLink(obj->model[2]);
    Hu3DModelPosSet(obj->model[4], 200.0f, -5.0f, -50.0f);
    Hu3DModelCameraSet(obj->model[4], 2);

    obj->model[5] = ModelRead3(0x1C0008, 0x2B9);
    Hu3DModelCameraSet(obj->model[5], 2);
    Hu3DModelAttrChange(obj->model[5], 0x4000, 0x4000);
    Hu3DMotionAttrChange(obj->model[5], 2, 2);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DMotionAttrChange(obj->model[5], 1, 1);
    obj->model[6] = ModelRead3(0x1C0008, 0x2B9);
    Hu3DModelCameraSet(obj->model[6], 2);
    Hu3DModelAttrChange(obj->model[6], 0x4000, 0x4000);
    Hu3DMotionAttrChange(obj->model[6], 2, 2);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DMotionAttrChange(obj->model[6], 1, 1);

    for (i = 0; i < 2; i++) {
        data = DataRead(0xB);
        sprite = HmfSprModelCreate(data, 0x6BD, 8);
        HuMemMemoryFreePerm(data);
        Hu3DModelAttrChange(D_800CBB60_main[sprite].model, 4, 4);
        Hu3DModelPosSet(D_800CBB60_main[sprite].model, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(D_800CBB60_main[sprite].model, 3.0f, 3.0f, 3.0f);
        Hu3DMotionAttrChange(D_800CBB60_main[sprite].model, 2, 0);
        Hu3DModelObjAllAttrChange(D_800CBB60_main[sprite].model, 0x70000000, 0x70000000);
        Hu3DModelCameraSet(D_800CBB60_main[sprite].model, 2);
        obj->model[i + 7] = D_800CBB60_main[sprite].model;
        chancetime_burstSprites[i] = sprite;
    }

    MotionRead(obj, 0, 0xA0001);
    MotionRead(obj, 1, 0xA0006);
    MotionRead(obj, 2, 0xA000F);
    MotionRead(obj, 3, 0xA0010);
    MotionRead(obj, 4, 0xA0011);
    MotionRead(obj, 5, 0xA000C);
    MotionRead(obj, 6, 0xA000D);
    MotionRead(obj, 7, 0xA000E);
    MotionRead(obj, 8, 0xA001C);
    MotionRead(obj, 9, 0xA001D);
    MotionRead(obj, 10, 0xA001E);
    MotionRead(obj, 11, 0xA0016);
    MotionRead(obj, 12, 0xA0018);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionCopy(obj->model[3], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DMotionAttrChange(obj->model[3], 2, 0);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    omPrcSetDestructor(0, chancetime_PairDestroy);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
    chancetime_pairFunc = chancetime_PairIdle;
    while (TRUE) {
        chancetime_pairFunc(obj);
        HuPrcVSleep();
    }
}

// Do nothing.
void chancetime_ActorIdle(void) {
}

// Do nothing.
void chancetime_PairIdle(void) {
}

// Do nothing.
void chancetime_PairDestroy(void) {
}

// Play the two trumpeters' next motion. Only PairRaise selects it.
void chancetime_PairRaiseStart(omObjData *obj) {
    Hu3DMotionCopy(obj->model[1], obj->motion[2]);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DMotionCopy(obj->model[3], obj->motion[2]);
    Hu3DMotionAttrChange(obj->model[3], 2, 0);
    chancetime_pairFunc = chancetime_PairTurnIn;
}

void chancetime_PairGetTrumpets();
extern f32 chancetime_turnAngle;

// Turn the two toward each other. Part of the trumpet routine that nothing starts.
void chancetime_PairTurnIn(omObjData *obj) {
    chancetime_turnAngle += 8.0f;
    Hu3DModelRotSet(obj->model[1], 0.0f, chancetime_turnAngle, 0.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, -chancetime_turnAngle, 0.0f);
    if (chancetime_turnAngle >= 45.0f) {
        chancetime_turnAngle = 45.0f;
        Hu3DModelRotSet(obj->model[1], 0.0f, 45.0f, 0.0f);
        Hu3DModelRotSet(obj->model[3], 0.0f, -chancetime_turnAngle, 0.0f);
        if (D_800CCF58_main[HmfModelData[obj->model[1]].unk02].unk02 <= HmfModelData[obj->model[1]].unk40) {
            chancetime_pairFunc = chancetime_PairGetTrumpets;
            chancetime_turnAngle = 0.0f;
        }
    }
}
void chancetime_PairBlow(omObjData *obj);

// Show the trumpets. Part of the trumpet routine that nothing starts.
void chancetime_PairGetTrumpets(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].unk02, 0, 30, 2);
    Hu3DMotionAttrChange(obj->model[5], 1, 0);
    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[3]].unk02, 0, 30, 2);
    Hu3DMotionAttrChange(obj->model[6], 1, 0);
    chancetime_pairFunc = chancetime_PairBlow;
}

void Hu3DModelHookSet(s16, s16, char *);
extern const char chancetime_itemHookName[];

// Attach the trumpets to their hands and blow. Part of the trumpet routine that nothing starts.
void chancetime_PairBlow(omObjData *obj) {
    if (Hu3DMotionShiftTimeGet(obj->model[1]) >= 5.0f) {
        Hu3DModelHookSet(obj->model[5], obj->model[1], chancetime_itemHookName);
        Hu3DModelAttrChange(obj->model[5], 4, 0);
        Hu3DMotionAttrChange(obj->model[5], 1, 0);
        Hu3DModelHookSet(obj->model[6], obj->model[3], chancetime_itemHookName);
        Hu3DModelAttrChange(obj->model[6], 4, 0);
        Hu3DMotionAttrChange(obj->model[6], 1, 0);
        chancetime_TrumpetBurst(obj);
        chancetime_pairFunc = chancetime_ActorIdle;
    }
}

// Blow the trumpets again. Only PairBlowAgain selects it.
void chancetime_PairBlowAgainStart(omObjData *obj) {
    Hu3DMotionAttrChange(obj->model[5], 1, 1);
    Hu3DMotionAttrChange(obj->model[6], 1, 1);
    Hu3DMotionTimeSet(obj->model[5], 0.0f);
    Hu3DMotionTimeSet(obj->model[6], 0.0f);
    Hu3DMotionAttrChange(obj->model[5], 2, 0);
    Hu3DMotionAttrChange(obj->model[6], 2, 0);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 30, 0);
    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[2]].unk02, 0, 30, 0);
    chancetime_pairFunc = (void (*)())chancetime_PairBlowAgain;
}

// Put the trumpets away after the burst. Part of the trumpet routine that nothing starts.
void chancetime_PairBlowAgain(omObjData *obj) {
    f32 frame = Hu3DMotionShiftTimeGet(obj->model[1]);

    if (chancetime_burstShown == 0)
        if (frame >= 20.0f) {
            Hu3DModelAttrChange(obj->model[5], 0x4000, 0);
            Hu3DModelAttrChange(obj->model[5], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 0x4000, 0);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            chancetime_TrumpetBurst(obj);
            chancetime_burstShown = 1;
        }
    if (frame < 0.0f) {
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
        Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[1]].unk02, 0, 30, 2);
        chancetime_burstShown = 0;
        chancetime_FaceAnimSet(obj->model[1], chancetime_faceLinkLow, chancetime_faceAnim1Low);
        chancetime_pairFunc = chancetime_PairTurnOut;
    }
}

// Turn the two back. Part of the trumpet routine that nothing starts.
void chancetime_PairTurnOut(omObjData *obj) {
    s8 done = 0;

    chancetime_turnBackAngleLeft += 8.0f;
    if (chancetime_turnBackAngleLeft >= 45.0f) {
        chancetime_turnBackAngleLeft = 45.0f;
        done = 1;
    }
    Hu3DModelRotSet(obj->model[1], 0.0f, 45.0f - chancetime_turnBackAngleLeft, 0.0f);
    chancetime_turnBackAngleRight += 8.0f;
    if (chancetime_turnBackAngleRight >= 135.0f) {
        chancetime_turnBackAngleRight = 135.0f;
        done++;
    }
    Hu3DModelRotSet(obj->model[3], 0.0f, chancetime_turnBackAngleRight + -45.0f, 0.0f);
    if (done >= 2) {
        Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[1]].unk02, 0, 30, 2);
        chancetime_turnBackAngleLeft = chancetime_turnBackAngleRight = 0.0f;
        chancetime_pairFunc = chancetime_PairSlideOut;
    }
}

// Slide the right one off and start the player's entrance. Nothing starts this routine.
void chancetime_PairSlideOut(omObjData *obj) {
    s8 done = 0;

    chancetime_slideX += 30.0f;
    if (chancetime_slideX >= 250.0f) {
        chancetime_slideX = 250.0f;
        done = 1;
    }
    Hu3DModelPosSet(obj->model[3], chancetime_slideX + 200.0f, 0.0f, -50.0f);
    Hu3DModelPosSet(obj->model[4], chancetime_slideX + 200.0f, -5.0f, -50.0f);
    if (done == 1) {
        chancetime_slideX = 0.0f;
        Hu3DModelAttrChange(obj->model[3], 4, 4);
        Hu3DModelAttrChange(obj->model[4], 4, 4);
        chancetime_PlayerEnter();
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
        Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
        chancetime_pairFunc = chancetime_PairIdle;
    }
}

extern f32 chancetime_hopFrame;

// Hop once, 50 units high.
void chancetime_PairHop(omObjData *obj) {
    Hu3DModelPosSet(obj->model[1], -200.0f, sindf(chancetime_hopFrame * 18.0f) * 50.0f, -50.0f);
    Hu3DModelPosSet(obj->model[3], 200.0f, sindf(chancetime_hopFrame * 18.0f) * 50.0f, -50.0f);
    chancetime_hopFrame += 1.0f;
    if (chancetime_hopFrame >= 10.0f) {
        chancetime_hopFrame = 0.0f;
        Hu3DModelPosSet(obj->model[1], -200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[3], 200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[2], -200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[4], 200.0f, 0.0f, -50.0f);
        chancetime_hopping = 0;
        chancetime_hopDone = 1;
        chancetime_pairFunc = chancetime_ActorIdle;
    }
}

extern f32 chancetime_smallHopFrame;

// Hop once, 20 units high. Nothing in this overlay selects it.
void chancetime_PairSmallHop(omObjData *obj) {
    Hu3DModelPosSet(obj->model[1], -200.0f, sindf(chancetime_smallHopFrame * 36.0f) * 20.0f, -50.0f);
    Hu3DModelPosSet(obj->model[3], 200.0f, sindf(chancetime_smallHopFrame * 36.0f) * 20.0f, -50.0f);
    chancetime_smallHopFrame += 1.0f;
    if (chancetime_smallHopFrame >= 5.0f) {
        chancetime_smallHopFrame = 0.0f;
        Hu3DModelPosSet(obj->model[1], -200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[3], 200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[2], -200.0f, 0.0f, -50.0f);
        Hu3DModelPosSet(obj->model[4], 200.0f, 0.0f, -50.0f);
        chancetime_hopping = 0;
        chancetime_hopDone = 1;
        chancetime_pairFunc = chancetime_ActorIdle;
    }
}

// Start the trumpet routine. Nothing in this overlay calls it.
void chancetime_PairRaise(void) {
    chancetime_pairFunc = chancetime_PairRaiseStart;
}

// Select the second blow. Nothing in this overlay calls it.
void chancetime_PairBlowAgainSet(void) {
    chancetime_pairFunc = (void (*)(void))chancetime_PairBlowAgainStart;
}

// Start the hop.
void chancetime_PairHopStart(void) {
    chancetime_hopping = 1;
    chancetime_hopDone = 0;
    chancetime_pairFunc = (void (*)(void))chancetime_PairHop;
}

// Returns 1 once the hop is over.
s32 chancetime_PairHopDoneCheck(void) {
    return chancetime_hopDone;
}

void HmfSprFrameSet(s16, s32);
void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
extern const char chancetime_itemHookName[];
extern s16 chancetime_burstSprites[];

// Show a burst effect at each trumpet.
void chancetime_TrumpetBurst(omObjData *obj) {
    f32 mtx[4][4];
    Vec pos;
    f32 angle;
    f32 time;

    time = HmfModelData[obj->model[1]].unk40;
    Hu3DMotionObjMtxGet(obj->model[1], time, chancetime_itemHookName, mtx);
    angle = -HmfModelData[obj->model[1]].rot.y;
    pos.x = cosdf(angle) * mtx[3][0] - sindf(angle) * mtx[3][2];
    pos.y = mtx[3][1];
    pos.z = sindf(angle) * mtx[3][0] + cosdf(angle) * mtx[3][2];
    Hu3DModelPosSet(obj->model[7], HmfModelData[obj->model[1]].pos.x + pos.x, HmfModelData[obj->model[1]].pos.y + pos.y - 100.0f, HmfModelData[obj->model[1]].pos.z + pos.z + 80.0f);
    Hu3DModelAttrChange(obj->model[7], 4, 0);
    Hu3DMotionAttrChange(obj->model[7], 2, 0);
    Hu3DMotionAttrChange(obj->model[7], 1, 0);
    HmfSprFrameSet(chancetime_burstSprites[0], 0);
    time = HmfModelData[obj->model[3]].unk40;
    Hu3DMotionObjMtxGet(obj->model[3], time, chancetime_itemHookName, mtx);
    angle = -HmfModelData[obj->model[3]].rot.y;
    pos.x = cosdf(angle) * mtx[3][0] - sindf(angle) * mtx[3][2];
    pos.y = mtx[3][1];
    pos.z = sindf(angle) * mtx[3][0] + cosdf(angle) * mtx[3][2];
    Hu3DModelPosSet(obj->model[8], HmfModelData[obj->model[3]].pos.x + pos.x, HmfModelData[obj->model[3]].pos.y + pos.y - 100.0f, HmfModelData[obj->model[3]].pos.z + pos.z + 80.0f);
    Hu3DModelAttrChange(obj->model[8], 4, 0);
    Hu3DMotionAttrChange(obj->model[8], 2, 0);
    Hu3DMotionAttrChange(obj->model[8], 1, 0);
    HmfSprFrameSet(chancetime_burstSprites[1], 0);
}

extern s32 chancetime_unusedFB08;

// Return the two to their resting motion.
void chancetime_PairRest(void) {
    omObjData *obj = chancetime_pair.obj;

    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[5]].unk02, 0, 30, 2);
    chancetime_unusedFB08 = 0;
    chancetime_pair.func = chancetime_PairIdle;
}

void chancetime_ActorIdle(void);

// Play the two trumpeters' motion for while a message is shown.
void chancetime_PairTalk(void) {
    omObjData *obj = chancetime_pair.obj;

    chancetime_pair.func = chancetime_ActorIdle;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(obj->model[3], HmfModelData[obj->motion[4]].unk02, 0, 30, 2);
}

// Restart a face animation on a model, or remove it.
void chancetime_FaceAnimSet(s16 model, s16 index, s16 motion) {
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

// Process: the first of the trumpeters that run in at the start.
void chancetime_Trumpeter0Proc(void) {
    omObjData *obj;
    omObjData *cast;
    void *data;
    s32 anim;

    obj = omAddObj(20, 4, 0, -1, NULL);
    chancetime_trumpeters[0].obj = obj;
    cast = chancetime_pair.obj;
    obj->model[1] = ModelRead3(0xA0000, 0x2A9);
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter0Pos.x, chancetime_trumpeter0Pos.y, chancetime_trumpeter0Pos.z);
    Hu3DModelCameraSet(obj->model[1], 2);
    data = DataRead(0xA002A);
    anim = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chancetime_faceAnimName);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(anim, 1, 0);
    HmfAnimBankSet(anim, 0);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter0Pos.x, chancetime_trumpeter0Pos.y, chancetime_trumpeter0Pos.z);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 30, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeters[0].func = (void (*)(void))chancetime_Trumpeter0Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeter0Func)(obj);
        HuPrcVSleep();
    }
}

void chancetime_TurnAndWalk(omObjData *obj, f32 x, f32 y, f32 z, s32 time);
void chancetime_TitleProc(void);
extern void (*chancetime_trumpeter0Func)(void);
// Hop, play the motions, bring up the title, jump forward and leave.
void chancetime_Trumpeter0Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    Vec pos;
    f32 y;
    f32 vy;
    s32 i;
    s32 j;

    model = obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(2);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(3);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[8]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    omAddPrcObj(chancetime_TitleProc, 0x1001, 0x2000, 0);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    vy = 20.0f;
    while (TRUE) {
        HmfModelData[model].pos.y += vy;
        HmfModelData[model].pos.z += 20.0f;
        if (HmfModelData[model].pos.z >= -250.0f) {
            HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
            HmfModelData[obj->model[2]].pos.y = 0.0f;
            HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
            Hu3DModelAttrChange(obj->model[2], 4, 0);
        }
        if (HmfModelData[model].pos.y <= 0.0f) {
            break;
        }
        vy -= 3.0f;
        HuPrcVSleep();
    }
    HmfModelData[model].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
    HmfModelData[obj->model[2]].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, 0.0f, 0.0f, 500.0f, 5);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter0Func = chancetime_ActorIdle;
}

extern ChanceCast chancetime_trumpeters[];
extern Vec chancetime_trumpeter1Pos;
extern void (*chancetime_trumpeter1Func)(void);
void chancetime_Trumpeter1Intro(omObjData *obj);

// Process: the second trumpeter.
void chancetime_Trumpeter1Proc(void) {
    omObjData *obj;
    omObjData *cast;
    omObjData *src;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[1].obj = obj;
    cast = chancetime_pair.obj;
    src = chancetime_trumpeters[0].obj;
    obj->model[1] = Hu3DModelLink(src->model[1]);
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter1Pos.x, chancetime_trumpeter1Pos.y, chancetime_trumpeter1Pos.z);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = Hu3DModelLink(src->model[2]);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter1Pos.x, chancetime_trumpeter1Pos.y, chancetime_trumpeter1Pos.z);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    chancetime_trumpeters[1].func = (void (*)(void))chancetime_Trumpeter1Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeter1Func)(obj);
        HuPrcVSleep();
    }
}

extern void (*chancetime_trumpeter1Func)(void);
void chancetime_TurnAndWalk(omObjData *obj, f32 x, f32 y, f32 z, s32 time);
// Hop, play the motions, walk to the left and disappear.
void chancetime_Trumpeter1Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    f32 y;
    s32 i;
    s32 j;

    model = obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(4);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(1);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[9]].unk02, 0, 10, 0);
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, -400.0f, 0.0f, 300.0f, 10);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter1Func = chancetime_ActorIdle;
}

extern ChanceCast chancetime_trumpeters[];
extern Vec chancetime_trumpeter2Pos;
extern void (*chancetime_trumpeter2Func)(void);
void chancetime_Trumpeter2Intro(omObjData *obj);

// Process: the third trumpeter.
void chancetime_Trumpeter2Proc(void) {
    omObjData *obj;
    omObjData *cast;
    omObjData *src;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[2].obj = obj;
    cast = chancetime_pair.obj;
    src = chancetime_trumpeters[0].obj;
    obj->model[1] = Hu3DModelLink(src->model[1]);
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter2Pos.x, chancetime_trumpeter2Pos.y, chancetime_trumpeter2Pos.z);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = Hu3DModelLink(src->model[2]);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter2Pos.x, chancetime_trumpeter2Pos.y, chancetime_trumpeter2Pos.z);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    chancetime_trumpeters[2].func = (void (*)(void))chancetime_Trumpeter2Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeter2Func)(obj);
        HuPrcVSleep();
    }
}

extern void (*chancetime_trumpeter2Func)(void);
// Hop, play the motions, walk to the left and disappear.
void chancetime_Trumpeter2Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    f32 y;
    s32 i;
    s32 j;

    model = obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(1);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(4);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[9]].unk02, 0, 10, 0);
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, -200.0f, 0.0f, 300.0f, 10);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter2Func = chancetime_ActorIdle;
}

extern ChanceCast chancetime_trumpeters[];
extern Vec chancetime_trumpeter3Pos;
extern void (*chancetime_trumpeter3Func)(void);
void chancetime_Trumpeter3Intro(omObjData *obj);

// Process: the fourth trumpeter.
void chancetime_Trumpeter3Proc(void) {
    omObjData *obj;
    omObjData *cast;
    omObjData *src;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[3].obj = obj;
    cast = chancetime_pair.obj;
    src = chancetime_trumpeters[0].obj;
    obj->model[1] = Hu3DModelLink(src->model[1]);
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter3Pos.x, chancetime_trumpeter3Pos.y, chancetime_trumpeter3Pos.z);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = Hu3DModelLink(src->model[2]);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter3Pos.x, chancetime_trumpeter3Pos.y, chancetime_trumpeter3Pos.z);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    chancetime_trumpeters[3].func = (void (*)(void))chancetime_Trumpeter3Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeter3Func)(obj);
        HuPrcVSleep();
    }
}

extern void (*chancetime_trumpeter3Func)(void);
// Hop, play the motions, walk to the right and disappear.
void chancetime_Trumpeter3Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    f32 y;
    s32 i;
    s32 j;

    model = obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(3);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(2);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[10]].unk02, 0, 10, 0);
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, 200.0f, 0.0f, 300.0f, 10);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter3Func = chancetime_ActorIdle;
}

extern ChanceCast chancetime_trumpeters[];
extern Vec chancetime_trumpeter4Pos;
extern void (*chancetime_trumpeter4Func)(void);
void chancetime_Trumpeter4Intro(omObjData *obj);

// Process: the fifth trumpeter.
void chancetime_Trumpeter4Proc(void) {
    omObjData *obj;
    omObjData *cast;
    omObjData *src;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[4].obj = obj;
    cast = chancetime_pair.obj;
    src = chancetime_trumpeters[0].obj;
    obj->model[1] = Hu3DModelLink(src->model[1]);
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter4Pos.x, chancetime_trumpeter4Pos.y, chancetime_trumpeter4Pos.z);
    Hu3DModelCameraSet(obj->model[1], 2);
    obj->model[2] = Hu3DModelLink(src->model[2]);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter4Pos.x, chancetime_trumpeter4Pos.y, chancetime_trumpeter4Pos.z);
    Hu3DModelCameraSet(obj->model[2], 2);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    chancetime_trumpeters[4].func = (void (*)(void))chancetime_Trumpeter4Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeter4Func)(obj);
        HuPrcVSleep();
    }
}

extern void (*chancetime_trumpeter4Func)(void);
// Hop, play the motions, walk to the right and disappear.
void chancetime_Trumpeter4Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    f32 y;
    s32 i;
    s32 j;

    model = obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(4);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(1);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[10]].unk02, 0, 10, 0);
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, 400.0f, 0.0f, 300.0f, 10);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter4Func = chancetime_ActorIdle;
}

extern Vec chancetime_trumpeter5Pos;
void chancetime_Trumpeter5Intro(omObjData *obj);

// Process: the sixth, using the left model of the pair.
void chancetime_Trumpeter5Proc(void) {
    omObjData *cast = chancetime_pair.obj;
    omObjData *obj;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[5].obj = obj;
    obj->model[1] = cast->model[1];
    obj->model[2] = cast->model[2];
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter5Pos.x, chancetime_trumpeter5Pos.y, chancetime_trumpeter5Pos.z);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter5Pos.x, chancetime_trumpeter5Pos.y, chancetime_trumpeter5Pos.z);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeters[5].func = (void (*)(void))chancetime_Trumpeter5Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeters[5].func)(obj);
        HuPrcVSleep();
    }
}


extern void (*chancetime_trumpeter5Func)(void);
// Hop, play the motions, jump forward and end the introduction.
void chancetime_Trumpeter5Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    Vec pos;
    f32 y;
    f32 vy;
    s32 i;
    s32 j;

    model = chancetime_pair.obj->model[1];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(3);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(2);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[9]].unk02, 0, 10, 0);
    HuPrcSleep(42);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    vy = 20.0f;
    while (TRUE) {
        HmfModelData[model].pos.y += vy;
        HmfModelData[model].pos.z += 10.0f;
        if (HmfModelData[model].pos.z >= -250.0f) {
            HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
            HmfModelData[obj->model[2]].pos.y = 0.0f;
            HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
            Hu3DModelAttrChange(obj->model[2], 4, 0);
        }
        if (HmfModelData[model].pos.y <= 0.0f) {
            break;
        }
        vy -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[model].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
    HmfModelData[obj->model[2]].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[5]].unk02, 0, 10, 2);
    chancetime_introDone = 1;
    chancetime_trumpeter5Func = chancetime_ActorIdle;
}

extern Vec chancetime_trumpeter6Pos;
void chancetime_Trumpeter6Intro(omObjData *obj);

// Process: the seventh, using the right model of the pair.
void chancetime_Trumpeter6Proc(void) {
    omObjData *cast = chancetime_pair.obj;
    omObjData *obj;

    obj = omAddObj(0x14, 4, 0, -1, NULL);
    chancetime_trumpeters[6].obj = obj;
    obj->model[1] = cast->model[3];
    obj->model[2] = cast->model[4];
    Hu3DModelPosSet(obj->model[1], chancetime_trumpeter6Pos.x, chancetime_trumpeter6Pos.y, chancetime_trumpeter6Pos.z);
    Hu3DModelPosSet(obj->model[2], chancetime_trumpeter6Pos.x, chancetime_trumpeter6Pos.y, chancetime_trumpeter6Pos.z);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeters[6].func = (void (*)(void))chancetime_Trumpeter6Intro;
    while (TRUE) {
        ((void (*)(omObjData *))chancetime_trumpeters[6].func)(obj);
        HuPrcVSleep();
    }
}


extern void (*chancetime_trumpeter6Func)(void);
// Hop, play the motions, jump forward, walk to the right and disappear.
void chancetime_Trumpeter6Intro(omObjData *obj) {
    s16 model;
    omObjData *cast;
    Vec pos;
    f32 y;
    f32 vy;
    s32 i;
    s32 j;

    model = chancetime_pair.obj->model[3];
    cast = chancetime_pair.obj;
    HuPrcSleep(5);
    HuPrcSleep(4);
    y = HmfModelData[model].pos.y;
    for (j = 0; j < 3; j++) {
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
        for (i = 0; i < 9; i++) {
            HmfModelData[model].pos.y = y + sindf(i * 20.0f) * 50.0f;
            HuPrcVSleep();
        }
    }
    HmfModelData[model].pos.y = y;
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[0]].unk02, 0, 10, 2);
    HuPrcSleep(1);
    for (j = 0; j < 1; j++) {
        for (i = 0; i < 2; i++) {
            Hu3DMotionShiftSet(model, HmfModelData[cast->motion[5]].unk02, 0, 10, 0);
            Hu3DMotionSpeedSet(model, 1.5f);
            chancetime_WaitMotionEnd(model);
        }
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[6]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
        Hu3DMotionShiftSet(model, HmfModelData[cast->motion[7]].unk02, 0, 10, 0);
        Hu3DMotionSpeedSet(model, 1.5f);
        chancetime_WaitMotionEnd(model);
    }
    HuPrcSleep(1);
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[10]].unk02, 0, 10, 0);
    HuPrcSleep(42);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[cast->motion[12]].unk02, 0, 10, 0);
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    vy = 20.0f;
    while (TRUE) {
        HmfModelData[model].pos.y += vy;
        HmfModelData[model].pos.z += 10.0f;
        if (HmfModelData[model].pos.z >= -250.0f) {
            HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
            HmfModelData[obj->model[2]].pos.y = 0.0f;
            HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
            Hu3DModelAttrChange(obj->model[2], 4, 0);
        }
        if (HmfModelData[model].pos.y <= 0.0f) {
            break;
        }
        vy -= 3.0f;
        HuPrcVSleep();
    }
    HmfModelData[model].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.x = HmfModelData[model].pos.x;
    HmfModelData[obj->model[2]].pos.y = 0.0f;
    HmfModelData[obj->model[2]].pos.z = HmfModelData[model].pos.z;
    Hu3DMotionShiftSet(model, HmfModelData[cast->motion[1]].unk02, 0, 10, 2);
    chancetime_TurnAndWalk(obj, 400.0f, 0.0f, 300.0f, 10);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    chancetime_trumpeter6Func = chancetime_ActorIdle;
}

// Returns -1 when the model's motion has ended.
s32 chancetime_MotionEndedCheck(s16 model) {
    f32 frame = Hu3DMotionShiftTimeGet(model);
    s32 ret = 0;

    if (frame == -1.0f) {
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            ret = -1;
        }
    }
    return ret;
}

// Wait at least 15 frames, then until the motion ends.
void chancetime_WaitMotionEnd(s16 model) {
    HuPrcSleep(15);
    while (chancetime_MotionEndedCheck(model) == 0) {
        HuPrcVSleep();
    }
}

// MoveTo with the target as three numbers. Nothing in this overlay calls it.
void chancetime_MoveToXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    chancetime_MoveTo(obj, &pos, frames);
}

// Walk to a point, turning to face it.
void chancetime_MoveTo(omObjData *obj, Vec *dest, s32 frames) {
    chancetime_MoveOverTime(obj, dest, frames, 1);
}

// Move in a straight line over some frames, optionally turning to face the way.
void chancetime_MoveOverTime(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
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
            Hu3DModelPosSet(obj->model[2], cur.x, 0.0f, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest->x, 0.0f, dest->z);
    }
    HuPrcVSleep();
}

// Ease the model to a rotation over some frames.
void chancetime_RotateOverTime(omObjData *obj, Vec *rot, s32 frames) {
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

// RotateOverTime with the angles as three numbers.
void chancetime_RotateOverTimeXYZ(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    chancetime_RotateOverTime(obj, &pos, frames);
}

// Heading from one point to another.
f32 chancetime_CalcYaw(Vec *from, Vec *to) {
    Vec diff;

    diff.x = to->x - from->x;
    diff.z = to->z - from->z;
    return -(atan2df(diff.z, diff.x) - 90.0f);
}

// Turn toward a point, then walk there.
void chancetime_TurnAndWalk(omObjData *obj, f32 x, f32 y, f32 z, s32 frames) {
    s16 id = obj->model[1];
    Vec from;
    Vec to;

    from.x = HmfModelData[id].pos.x;
    from.y = HmfModelData[id].pos.y;
    from.z = HmfModelData[id].pos.z;
    to.x = x;
    to.y = y;
    to.z = z;
    chancetime_RotateOverTimeXYZ(obj, 0.0f, chancetime_CalcYaw(&from, &to), 0.0f, 10);
    chancetime_MoveTo(obj, &to, frames);
}

// Process: pop up the title sprite, then grow and fade it.
void chancetime_TitleProc(void) {
    f32 scale = 0.0f;
    s16 file = espFileLoad(0x1C0006);
    s16 sprite = InitEspriteSlot(file, 0, 0);
    f32 t;
    s32 i;

    espPosSet(sprite, 160, 120);
    espDispOff(sprite);
    espScaleSet(sprite, scale, scale);
    espDispOn(sprite);
    for (i = 0; i < 5; i++) {
        scale = sindf(i * 18.0f) * 1.2f;
        espScaleSet(sprite, scale, scale);
        HuPrcVSleep();
    }
    HuAudFXPlay(0x261);
    scale = 1.0f;
    espScaleSet(sprite, scale, scale);
    HuPrcSleep(30);
    for (i = 0; i < 20; i++) {
        espScaleSet(sprite, scale, scale);
        t = sindf(i * 4.5f);
        espTPLvlSet(sprite, 256.0f - t * 256.0f);
        scale = t + 1.0f;
        HuPrcVSleep();
    }
    espDispOn(sprite);
    espKill(sprite);
    HuSprKill(file);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Returns 1 once the introduction is over.
s32 chancetime_IntroDoneCheck(void) {
    return chancetime_introDone;
}

// Turn the left one of the pair to 45 degrees.
void chancetime_PairFaceCentre(void) {
    omObjData *obj = chancetime_pair.obj;

    chancetime_RotateOverTimeXYZ(obj, 0.0f, 45.0f, 0.0f, 10);
}

const char chancetime_faceAnimName[] = "c160n_0_DEF";

const char chancetime_itemHookName[] = "item_hook";
