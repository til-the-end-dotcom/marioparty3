#include "common.h"
#include "game/object.h"
#include "../ovl_81_name/ovl_81.h"
#include "mgResultDuel.h"

void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
MgResultDuelMotion *Hu3DModelObjGroupGet(s16, char *);

void mgResultDuel_UpdateBankBurst(omObjData *obj);
void mgResultDuel_UpdatePayout(void);
void mgResultDuel_UpdateHostFlight(void);
void mgResultDuel_UpdateHostOutcome(void);
void mgResultDuel_UpdateBankCounter();
void mgResultDuel_UpdateBankSettle(omObjData *obj);
void mgResultDuel_Close(void);
void mgResultDuel_BankDestroy(omObjData *);
void mgResultDuel_BankIdle(omObjData *);

void mgResultDuel_LeftWalkIn();
void mgResultDuel_RightWalkIn();

void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);

void mgResultDuel_InitCoins(s32);
void mgResultDuel_UpdateCoins(void);

void mgResultDuel_LeftDraw();
void mgResultDuel_RightLose();

void mgResultDuel_LeftReady();
void mgResultDuel_RightReady();

void mgResultDuel_WaitMotionThenPay(void);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

#define MRD_ORD mgResultDuel_PlayerNo
void MBDStatusPosSet(s32, s16, s16);
void MBDStatusScaleSet(s32, f32, f32);
void mgResultDuel_UpdateSystem(omObjData *);
void mgResultDuel_CheckExit(void);
void mgResultDuel_BankProc(void);
void mgResultDuel_LeftProc(void);
void mgResultDuel_RightProc(void);
void mgResultDuel_CoinProc(void);
void mgResultDuel_HostProc(void);

extern char mgResultDuel_BellName[];

// Overlay entry: finds the winner, works out the prize and creates the actors.
void mgResultDuel_OverlayMain(void) {
    s16 coins[2];
    s8 num;
    s8 group;
    s8 player;
    s8 winner;

    num = 0;
    for (group = 0; group < 4; group++) {
        for (player = 0; player < 4; player++) {
            if (group == GwPlayer[player].group) {
                MRD_ORD[num] = player;
                num++;
                if (num >= 4) {
                    goto done;
                }
            }
        }
        if (num >= 4) {
            break;
        }
    }
done:
    omInitObjMan(50, 20);
    HmfSprInit(0x78);
    MBDStatusInit();
    MBDStatusPosSet(0, mgResultDuel_StatusPos[0], mgResultDuel_StatusPos[1]);
    MBDStatusPosSet(1, mgResultDuel_StatusPos[2], mgResultDuel_StatusPos[3]);
    MBDStatusScaleSet(0, 0.0f, 0.0f);
    MBDStatusScaleSet(1, 0.0f, 0.0f);
    Hu3DCamInit(1);
    MBDBackArchiveInit(D_128CC60);
    MBDBackLoad(0x17);
    MBDCameraNearFarSet(1000.0f, 10000.0f);
    coins[0] = GwPlayer[MRD_ORD[0]].gameCoin + GwPlayer[MRD_ORD[0]].bonusCoin;
    coins[1] = GwPlayer[MRD_ORD[1]].gameCoin + GwPlayer[MRD_ORD[1]].bonusCoin;
    if (coins[0] >= coins[1]) {
        if (coins[0] == coins[1]) {
            mgResultDuel_WinSide = 2;
            mgResultDuel_PrizeCoins = 0;
        } else {
            // winner is a player number, but it is used below as an index into the two-entry
            // player table again. The game coins can then come from the wrong player. This
            // looks like a mistake in the original game.
            winner = MRD_ORD[0];
            mgResultDuel_WinSide = -1;
            mgResultDuel_PrizeCoins = GwPlayer[MRD_ORD[winner]].gameCoin + GwPlayer[winner].bonusCoin;
            if (GwSystem.bank_coins == 0) {
                if (GwSystem.current_turn < 11) {
                    mgResultDuel_PrizeCoins *= 2;
                } else if (GwSystem.current_turn < 20) {
                    mgResultDuel_PrizeCoins *= 3;
                } else {
                    mgResultDuel_PrizeCoins *= 4;
                }
            }
        }
    } else {
        winner = MRD_ORD[1];
        mgResultDuel_WinSide = 1;
        mgResultDuel_PrizeCoins = GwPlayer[MRD_ORD[winner]].gameCoin + GwPlayer[winner].bonusCoin;
        if (GwSystem.bank_coins == 0) {
            if (GwSystem.current_turn < 11) {
                mgResultDuel_PrizeCoins *= 2;
            } else if (GwSystem.current_turn < 20) {
                mgResultDuel_PrizeCoins *= 3;
            } else {
                mgResultDuel_PrizeCoins *= 4;
            }
        }
    }
    if (coins[0] != coins[1]) {
        if (coins[0] >= coins[1]) {
            GwPlayer[MRD_ORD[0]].gamePrize += mgResultDuel_PrizeCoins;
        } else {
            GwPlayer[MRD_ORD[1]].gamePrize += mgResultDuel_PrizeCoins;
        }
    }
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 50.0f, 100.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omAddPrcObj(mgResultDuel_LeftProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultDuel_RightProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultDuel_BankProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultDuel_HostProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultDuel_CoinProc, 0x1001, 0x2000, 0);
    omAddObj(10, 0, 0, -1, mgResultDuel_UpdateSystem);
    omAddObj(10, 0, 0, -1, (void (*)(omObjData *))mgResultDuel_CheckExit);
    WipeCreateIn(0xFF, 16);
}

const s16 mgResultDuel_StatusPos[] = { 30, 40, 194, 40 };

void mgResultDuel_StartWalkIn(void);

// Runs the scene: starts the players walking in, then leaves at the end.
void mgResultDuel_UpdateSystem(omObjData *obj) {
    s32 step;
    s16 loser;

    step = mgResultDuel_State;
    switch (step) {
        case 0:
            HuAudSeqPlay(0x16);
            mgResultDuel_Timer = 0;
            step++;
            break;
        case 1:
            step += ++mgResultDuel_Timer >= 20;
            break;
        case 2:
            mgResultDuel_StartWalkIn();
            step++;
            break;
        case 4:
            if (mgResultDuel_WinSide != 2) {
                if (mgResultDuel_WinSide == -1) {
                    loser = mgResultDuel_PlayerNo[0];
                } else {
                    loser = mgResultDuel_PlayerNo[1];
                }
                GwPlayer[loser].gameCoin = 0;
                GwPlayer[loser].bonusCoin = 0;
            }
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            step++;
            break;
        case 5:
            if (WipeStatGet() == 0) {
                mgResultDuel_Close();
                omOvlReturnEx(1);
            }
            break;
    }
    mgResultDuel_State = step;
}

// Leaves early when omSysExitReq is 1.
void mgResultDuel_CheckExit(void) {
    if (omSysExitReq == 1) {
        if (mgResultDuel_ExitFadeF == 0) {
            WipeCreateOut(0, 0x14);
            mgResultDuel_ExitFadeF = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            mgResultDuel_Close();
            omOvlReturnEx(1);
        }
    }
}

// Frees the background and status display.
void mgResultDuel_Close(void) {
    MBDBackKill();
    MBDBackClose();
    MBDStatusKillAll();
}

// Creates the bank and runs its state.
void mgResultDuel_BankProc(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 5, 8, -1, NULL);
    mgResultDuel_Bank.unk_00 = obj;
    obj->model[1] = ModelRead3(0xA011B, 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelScaleSet(obj->model[1], 0.9f, 0.9f, 0.9f);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    MotionRead(obj, 0, 0xA011C);
    MotionRead(obj, 1, 0xA011D);
    MotionRead(obj, 2, 0xA011E);
    MotionRead(obj, 3, 0xA011F);
    MotionRead(obj, 4, 0xA0120);
    Hu3DMotionCopy(obj->model[1], obj->motion[4]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mgResultDuel_SetBankCounter(obj, -1);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 2300.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 2300.0f);
    omPrcSetDestructor(0, mgResultDuel_BankDestroy);
    mgResultDuel_Bank.objFunc = mgResultDuel_BankIdle;
    while (1) {
        mgResultDuel_Bank.objFunc(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultDuel_BankIdle(omObjData *obj) {
}

void mgResultDuel_StartWinnerReady(s8);
void mgResultDuel_StartCoins(s32, s8);

// The bank squashes and throws out the coins.
void mgResultDuel_UpdateBankBurst(omObjData *obj) {
    s8 i;
    f32 scale;

    scale = 0.9f;
    Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].motionNo, 0, 30, 2);
    mgResultDuel_SetBankCounter(obj, HmfModelData[obj->motion[1]].motionNo);
    HuAudFXPlay(0x20F);
    for (i = 0; i < 4; i++) {
        Hu3DModelScaleSet(obj->model[1], 0.9f, 0.9f - sindf(i * 22.5f) * 0.24f, 0.9f);
        HuPrcVSleep();
    }
    HuPrcSleep(2);
    for (i = 0; i < 4; i++) {
        Hu3DModelScaleSet(obj->model[1], 0.9f, 0.9f - cosdf(i * 22.5f) * 0.24f, 0.9f);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(obj->model[1], 0.9f, 0.9f, 0.9f);
    HuAudFXPlay(0x20D);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 2);
    mgResultDuel_SetBankCounter(obj, HmfModelData[obj->motion[3]].motionNo);
    Hu3DMotionSpeedSet(obj->model[1], 2.0f);
    mgResultDuel_StartWinnerReady(mgResultDuel_WinSide);
    mgResultDuel_StartCoins(mgResultDuel_PrizeCoins, mgResultDuel_WinSide);
    mgResultDuel_BankState = (void (*)(void))mgResultDuel_BankIdle;
}

// Empty destructor.
void mgResultDuel_BankDestroy(omObjData *obj) {
}

// Starts the burst.
void mgResultDuel_StartBankBurst(void) {
    mgResultDuel_BankState = (void (*)(void))mgResultDuel_UpdateBankBurst;
}

// Starts settling the bank.
void mgResultDuel_StartBankSettle(void) {
    mgResultDuel_BankState = mgResultDuel_UpdateBankSettle;
}

// Plays the bank back to rest.
void mgResultDuel_UpdateBankSettle(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 0);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DMotionAttrChange(obj->model[1], 4, 4);
    mgResultDuel_SetBankCounter(obj, HmfModelData[obj->motion[3]].motionNo);
    Hu3DMotionSpeedSet(obj->model[1], 1.0f);
    while (HmfModelData[obj->model[1]].motionTime > 0.0f) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 30, 2);
    mgResultDuel_SetBankCounter(obj, HmfModelData[obj->motion[4]].motionNo);
    mgResultDuel_BankState = (void (*)(void))mgResultDuel_BankIdle;
}

// Starts the counter update.
void mgResultDuel_StartBankCounter(void) {
    mgResultDuel_BankState = mgResultDuel_UpdateBankCounter;
}

// Rolls an empty counter to 5, then ends the scene.
void mgResultDuel_UpdateBankCounter(omObjData *obj) {
    MgResultDuelMotion *counter;
    f32 roll;

    counter = Hu3DModelObjGroupGet(obj->model[1], mgResultDuel_BellName);
    counter->unk_14 = (GwSystem.bank_coins - 5) * 60;
    if (GwSystem.bank_coins == 0) {
        for (roll = 0.0f; roll >= -60.0f; roll -= 2.0f) {
            counter->unk_14 = (GwSystem.bank_coins - 5) * 60 + roll;
            HuPrcVSleep();
        }
        GwSystem.bank_coins = 5;
        HuPrcSleep(10);
    }
    mgResultDuel_State = 4;
    mgResultDuel_BankState = mgResultDuel_BankIdle;
}

// Puts the counter texture on the bank's motions at the current value.
void mgResultDuel_SetBankCounter(omObjData *obj, s32 motion) {
    Hu3DMotionTrackOff(obj->model[1], HmfModelData[obj->model[1]].motionNo, mgResultDuel_BellName, 0x4C, 0x46);
    if ((s16)motion >= 0) {
        Hu3DMotionTrackOff(obj->model[1], (s16)motion, mgResultDuel_BellName, 0x4C, 0x46);
    }
    Hu3DModelObjGroupGet(obj->model[1], mgResultDuel_BellName)->unk_14 = (GwSystem.bank_coins - 5) * 60;
}

void mgResultDuel_LeftDestroy(void);
void mgResultDuel_LeftIdle(void);
