#include "common.h"
#include "game/gamework_data.h"
#include "game/object.h"
#include "game/wipe.h"
#include "../ovl_80_shared_board/FA250.h"
#include "mgResultBattle.h"

extern s32 mgResultBattle_BackTbl[];

extern omObjData *mgResultBattle_Carrier;

extern const Vec mgResultBattle_PlacePos[4];

// Creates the rank stands and runs their state.
void mgResultBattle_StandProc(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x14, 8, 8, -1, NULL);
    mgResultBattle_StandObj = obj;
    obj->model[0] = ModelRead3(0x1B0005, 0x2B9);
    for (i = 0; i < 4; i++) {
        obj->model[i + 1] = ModelRead3(mgResultBattle_StandModelFiles[GwPlayer[(s8)mgResultBattle_PlaceOrder[i]].bonusCoin], 0x16B9);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DMotionAttrChange(obj->model[i + 1], 1, 1);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        Hu3DModelPosSet(obj->model[i + 1], mgResultBattle_PlacePos[i].x, mgResultBattle_PlacePos[i].y, mgResultBattle_PlacePos[i].z);
        Hu3DModelRotSet(obj->model[i + 1], 0.0f, mgResultBattle_StandRotY[i], 0.0f);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
        Hu3DMotionTimeSet(obj->model[i + 1], Hu3DMotionData[HmfModelData[obj->model[i + 1]].motionNo].unk02);
        Hu3DMotionAttrChange(obj->model[i + 1], 1, 1);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = -5.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultBattle_StandDestroy);
    mgResultBattle_StandState = mgResultBattle_UpdateStands;
    HuPrcSleep(2);
    while (1) {
        mgResultBattle_StandState(obj);
        HuPrcVSleep();
    }
}

// Empty destructor.
void mgResultBattle_StandDestroy(void) {
}

const u32 mgResultBattle_LeftoverWeight[] = { 10, 20, 30, 40 };

const Vec mgResultBattle_PlacePos[4] = { { -450.0f, 0.0f, 0.0f }, { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f }, { 450.0f, 0.0f, 0.0f } };

const s32 mgResultBattle_StandModelFiles[] = { 0x1B0001, 0x1B0002, 0x1B0003, 0x1B0004 };

const f32 mgResultBattle_StandRotY[] = { 10.0f, 2.0f, -2.0f, -10.0f };

// Keeps each player on the "chara" node of their stand.
void mgResultBattle_UpdateStands(omObjData *obj) {
    f32 mtx[4][4];
    s32 i;
    s16 model;

    for (i = 0; i < 4; i++) {
        model = obj->model[i + 1];
        Hu3DMotionObjMtxGet(model, HmfModelData[model].motionTime, "chara", mtx);
        Hu3DModelPosSet(mgResultBattle_PlayerObj[i].obj->model[1],
                        mtx[3][0] + mgResultBattle_PlacePos[i].x,
                        mtx[3][1] + mgResultBattle_PlacePos[i].y,
                        mtx[3][2] + mgResultBattle_PlacePos[i].z);
    }
}

// Plays the stand motions again from the start. Nothing in the overlay calls it.
void mgResultBattle_RestartStandMotion(void) {
    omObjData *obj = mgResultBattle_StandObj;
    s32 i;

    for (i = 0; i < 4; i++) {
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
        Hu3DMotionAttrChange(obj->model[i + 1], 1, 0);
        Hu3DMotionTimeSet(obj->model[i + 1], 0);
    }
}

// Creates the coin number sprites and runs their state.
void mgResultBattle_HudProc(void) {
    omObjData *obj;
    s16 sprite;
    s16 sprite2;
    s32 i;
    s32 j;

    obj = omAddObj(20, 0, 0, -1, NULL);
    mgResultBattle_HudObj = obj;
    sprite = espFileLoad(0x1B0006);
    for (j = 0; j < 4; j++) {
        mgResultBattle_NumBackSlot[j] = InitEspriteSlot(sprite, 0, 0);
        espDispOff(mgResultBattle_NumBackSlot[j]);
    }
    sprite2 = espFileLoad(0x1B0007);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            mgResultBattle_DigitSlot[i][j] = InitEspriteSlot(sprite2, 0, 0);
            espDispOff(mgResultBattle_DigitSlot[i][j]);
        }
    }
    omPrcSetDestructor(0, mgResultBattle_HudDestroy);
    mgResultBattle_HudState = mgResultBattle_HudIdle;
    while (TRUE) {
        ((void (*)(omObjData *))mgResultBattle_HudState)(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultBattle_HudIdle(void) {
}

// Empty destructor.
void mgResultBattle_HudDestroy(void) {
}

// Starts showing the payouts.
void mgResultBattle_StartPayoutDisplay(void) {
    mgResultBattle_HudState = mgResultBattle_ShowPayout;
}

// Shows each player's payout above them, then starts the reactions.
void mgResultBattle_ShowPayout(void) {
    Vec pos;
    Vec2f scr;
    Vec2f spot[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        pos.x = HmfModelData[mgResultBattle_PlayerObj[i].obj->model[1]].pos.x;
        pos.y = HmfModelData[mgResultBattle_PlayerObj[i].obj->model[1]].pos.y;
        pos.z = HmfModelData[mgResultBattle_PlayerObj[i].obj->model[1]].pos.z;
        Hu3DCam3DToScreen(0, &pos, &scr);
        espPosSet(mgResultBattle_NumBackSlot[i], scr.x, (s32)scr.y - 48);
        espDispOn(mgResultBattle_NumBackSlot[i]);
        espScaleSet(mgResultBattle_NumBackSlot[i], 0.0f, 0.0f);
        spot[i] = scr;
    }
    for (i = 0; i < 20; i++) {
        sindf(i * 4.5f);
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        espScaleSet(mgResultBattle_NumBackSlot[i], 1.0f, 1.0f);
        mgResultBattle_ShowCoinNum(i, spot[i].x, (s32)spot[i].y - 48);
    }
    mgResultBattle_StartPlayerReactions();
    HuPrcSleep(50);
    mgResultBattle_HudState = mgResultBattle_HudIdle;
}

// Draws one payout as two or three digit sprites.
void mgResultBattle_ShowCoinNum(s16 place, s16 x, s16 y) {
    s32 coin = GwPlayer[(s8)mgResultBattle_PlaceOrder[place]].gameCoin;

    if (coin < 10) {
        espDispOn(mgResultBattle_DigitSlot[place][0]);
        espDispOn(mgResultBattle_DigitSlot[place][1]);
        espPosSet(mgResultBattle_DigitSlot[place][0], x - 6, y - 18);
        espPosSet(mgResultBattle_DigitSlot[place][1], x + 4, y - 18);
        espImageSet(mgResultBattle_DigitSlot[place][0], 11);
        espImageSet(mgResultBattle_DigitSlot[place][1], coin % 10);
    } else {
        espDispOn(mgResultBattle_DigitSlot[place][0]);
        espDispOn(mgResultBattle_DigitSlot[place][1]);
        espDispOn(mgResultBattle_DigitSlot[place][2]);
        espPosSet(mgResultBattle_DigitSlot[place][0], x - 11, y - 18);
        espPosSet(mgResultBattle_DigitSlot[place][1], x - 1, y - 18);
        espPosSet(mgResultBattle_DigitSlot[place][2], x + 9, y - 18);
        if (coin < 100) {
            espImageSet(mgResultBattle_DigitSlot[place][0], 11);
        } else {
            espImageSet(mgResultBattle_DigitSlot[place][0], coin / 100 % 10);
        }
        espImageSet(mgResultBattle_DigitSlot[place][1], coin / 10 % 10);
        espImageSet(mgResultBattle_DigitSlot[place][2], coin % 10);
    }
}

// Hides one payout. Nothing in the overlay calls it.
void mgResultBattle_HideCoinNum(s16 index) {
    espDispOff(mgResultBattle_NumBackSlot[index]);
    espDispOff(mgResultBattle_DigitSlot[index][0]);
    espDispOff(mgResultBattle_DigitSlot[index][1]);
    espDispOff(mgResultBattle_DigitSlot[index][2]);
}
