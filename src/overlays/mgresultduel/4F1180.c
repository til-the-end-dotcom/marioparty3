#include "common.h"
#include "game/object.h"
#include "../ovl_81_name/ovl_81.h"
#include "mgResultDuel.h"

void mgResultDuel_UpdateBankBurst(void);
void mgResultDuel_UpdatePayout(void);
void mgResultDuel_UpdateHostFlight();
void mgResultDuel_UpdateHostOutcome();
void mgResultDuel_UpdateBankCounter(void);
void mgResultDuel_UpdateBankSettle(void);
void mgResultDuel_Close(void);
void mgResultDuel_BankDestroy(omObjData *);
void mgResultDuel_BankIdle(omObjData *);
void mgResultDuel_LeftWalkIn(omObjData *obj);
void mgResultDuel_RightWalkIn(omObjData *obj);
void HmfAnimHide(HmfData *);
void HmfAnimShow(HmfData *);
void mgResultDuel_InitCoins(s32);
void mgResultDuel_UpdateCoins(omObjData *);
void mgResultDuel_LeftDraw();
void mgResultDuel_RightLose();
void mgResultDuel_LeftReady();
void mgResultDuel_RightReady();
void mgResultDuel_WaitMotionThenPay();
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void mgResultDuel_LeftDestroy(void);
void mgResultDuel_LeftIdle(void);

void HmfSprFrameSet(s16, s32);
void mgResultDuel_StartBankSettle(void);
void mgResultDuel_CoinIdle(void);
void mgResultDuel_StartOutcome(s8);

// Creates the left player and runs its state.
void mgResultDuel_LeftProc(void) {
    omObjData *obj;
    s32 chr;

    obj = omAddObj(0x14, 5, 8, -1, NULL);
    mgResultDuel_Left.unk_00 = obj;
    chr = GwPlayer[mgResultDuel_PlayerNo[0]].chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][3], 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelPosSet(obj->model[1], -460.0f, 0.0f, 2300.0f);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], -460.0f, -5.0f, 2300.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x25));
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultDuel_LeftDestroy);
    mgResultDuel_Left.objFunc = mgResultDuel_LeftIdle;
    while (1) {
        mgResultDuel_Left.objFunc(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultDuel_LeftIdle(void) {
}

// Motion played while the coins arrive.
void mgResultDuel_LeftReady(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 30, 2);
    mgResultDuel_LeftState = mgResultDuel_LeftIdle;
}

// Win motion, then waits for it to end.
void mgResultDuel_LeftWin(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 30, 0);
    mgResultDuel_LeftState = mgResultDuel_WaitMotionThenPay;
}

// Lose motion.
void mgResultDuel_LeftLose(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 0);
    mgResultDuel_LeftState = mgResultDuel_LeftIdle;
}

// Lose motion on a draw, then waits for it to end.
void mgResultDuel_LeftDraw(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 0);
    mgResultDuel_LeftState = mgResultDuel_WaitMotionThenPay;
}

// Empty destructor.
void mgResultDuel_LeftDestroy(void) {
}

void mgResultDuel_StartHostFlight(void);
void mgResultDuel_StartDraw(void);

// Walks in from the left, then sends for the host, or goes on if it is a draw.
void mgResultDuel_LeftWalkIn(omObjData *obj) {
    f32 x;
    f32 rot;

    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    for (x = 0.0f; x < 240.0f; x += 16.0f) {
        Hu3DModelPosSet(obj->model[1], x + -460.0f, 0.0f, 2300.0f);
        Hu3DModelPosSet(obj->model[2], x + -460.0f, -5.0f, 2300.0f);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(obj->model[1], rot = -220.0f, 0.0f, 2300.0f);
    Hu3DModelPosSet(obj->model[2], rot, -5.0f, 2300.0f);
    for (rot = 90.0f; rot >= 0.0f; rot -= 8.0f) {
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 30, 2);
    mgResultDuel_LeftState = mgResultDuel_LeftIdle;
    if (mgResultDuel_WinSide != 2) {
        mgResultDuel_StartHostFlight();
    } else {
        mgResultDuel_StartDraw();
    }
}

void mgResultDuel_RightDestroy(void);
void mgResultDuel_RightIdle(void);

// Creates the right player and runs its state.
void mgResultDuel_RightProc(void) {
    omObjData *obj;
    s32 chr;

    obj = omAddObj(0x14, 5, 8, -1, NULL);
    mgResultDuel_Right.unk_00 = obj;
    chr = GwPlayer[mgResultDuel_RightPlayerNo].chr;
    obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][3], 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelPosSet(obj->model[1], 460.0f, 0.0f, 2300.0f);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], 460.0f, -5.0f, 2300.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x25));
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultDuel_RightDestroy);
    mgResultDuel_Right.objFunc = mgResultDuel_RightIdle;
    while (1) {
        mgResultDuel_Right.objFunc(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultDuel_RightIdle(void) {
}

// Motion played while the coins arrive.
void mgResultDuel_RightReady(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].motionNo, 0, 30, 2);
    mgResultDuel_RightState = mgResultDuel_RightIdle;
}

// Win motion, then waits for it to end.
void mgResultDuel_RightWin(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].motionNo, 0, 30, 0);
    mgResultDuel_RightState = mgResultDuel_WaitMotionThenPay;
}

// Lose motion.
void mgResultDuel_RightLose(omObjData *obj) {
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].motionNo, 0, 30, 0);
    mgResultDuel_RightState = mgResultDuel_RightIdle;
}

// Walks in from the right.
void mgResultDuel_RightWalkIn(omObjData *obj) {
    f32 x;
    f32 rot;

    Hu3DModelRotSet(obj->model[1], 0.0f, -90.0f, 0.0f);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    for (x = 0.0f; x < 240.0f; x += 16.0f) {
        Hu3DModelPosSet(obj->model[1], 460.0f - x, 0.0f, 2300.0f);
        Hu3DModelPosSet(obj->model[2], 460.0f - x, -5.0f, 2300.0f);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(obj->model[1], rot = 220.0f, 0.0f, 2300.0f);
    Hu3DModelPosSet(obj->model[2], rot, -5.0f, 2300.0f);
    for (rot = 90.0f; rot >= 0.0f; rot -= 8.0f) {
        Hu3DModelRotSet(obj->model[1], 0.0f, -rot, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].motionNo, 0, 30, 2);
    mgResultDuel_RightState = mgResultDuel_RightIdle;
}

// Empty destructor.
void mgResultDuel_RightDestroy(void) {
}

// Starts both players walking in.
void mgResultDuel_StartWalkIn(void) {
    mgResultDuel_LeftState = mgResultDuel_LeftWalkIn;
    mgResultDuel_RightState = mgResultDuel_RightWalkIn;
}

// Gets the winner ready for the coins.
void mgResultDuel_StartWinnerReady(s8 side) {
    if (side == -1) {
        mgResultDuel_LeftState = mgResultDuel_LeftReady;
    } else {
        mgResultDuel_RightState = mgResultDuel_RightReady;
    }
}

void HuAudFXPanSet(s16, s32);

// Plays both voices and starts the win and lose motions.
void mgResultDuel_StartOutcome(s8 side) {
    HuPrcSleep(2);
    if (side == -1) {
        HuAudFXPanSet(CharFXPlayPlayer(0x28F, mgResultDuel_PlayerNo[0]), 0x20);
        HuAudFXPanSet(CharFXPlayPlayer(0x26B, mgResultDuel_PlayerNo[1]), 0x60);
        mgResultDuel_LeftState = mgResultDuel_LeftWin;
        mgResultDuel_RightState = mgResultDuel_RightLose;
    } else {
        HuAudFXPanSet(CharFXPlayPlayer(0x26B, mgResultDuel_PlayerNo[0]), 0x20);
        HuAudFXPanSet(CharFXPlayPlayer(0x28F, mgResultDuel_PlayerNo[1]), 0x60);
        mgResultDuel_LeftState = mgResultDuel_LeftLose;
        mgResultDuel_RightState = mgResultDuel_RightWin;
    }
    mgResultDuel_StartHostOutcome();
}

// Starts both draw motions.
void mgResultDuel_StartDraw(void) {
    HuPrcSleep(2);
    mgResultDuel_LeftState = mgResultDuel_LeftDraw;
    mgResultDuel_RightState = mgResultDuel_RightLose;
}

// Waits, then starts the payout. The motion time is read only once.
void mgResultDuel_WaitMotionThenPay(omObjData *obj) {
    s16 model;
    f32 time;
    f32 end;

    model = obj->model[1];
    time = HmfModelData[model].motionTime;
    end = Hu3DMotionData[HmfModelData[model].motionNo].unk02;
    while (end <= time) {
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    mgResultDuel_StartPayout();
    while (TRUE) {
        HuPrcVSleep();
    }
}

s16 HmfSprModelLink(s16, s32);
void Hu3DModelObjAllAttrChange(s16, s32, s32);
void mgResultDuel_CoinIdle(void);
void mgResultDuel_CoinDestroy(void);

// Creates the coin and sparkle models and runs their state.
void mgResultDuel_CoinProc(void) {
    omObjData *obj;
    void *data;
    s8 i;

    obj = omAddObj(20, 42, 0, -1, NULL);
    mgResultDuel_CoinObj = obj;
    data = DataRead(0x210026);
    mgResultDuel_CoinSprModel = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(HmfSprData[mgResultDuel_CoinSprModel].model, 0x70000000, 0x70000000);
    for (i = 0; i < 20; i++) {
        mgResultDuel_Coins[i].active = 0;
        mgResultDuel_Coins[i].spr = HmfSprModelLink(mgResultDuel_CoinSprModel, 8);
        mgResultDuel_Coins[i].timer = 0;
        obj->model[i + 1] = HmfSprData[mgResultDuel_Coins[i].spr].model;
        Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
        Hu3DModelCameraSet(obj->model[i + 1], 1);
        Hu3DMotionSpeedSet(obj->model[i + 1], 2.0f);
        Hu3DModelScaleSet(HmfSprData[i + 1].model, 1.5f, 1.5f, 1.5f);
    }
    data = DataRead(0xC);
    mgResultDuel_SparkSprModel = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(HmfSprData[mgResultDuel_SparkSprModel].model, 0x70000000, 0x70000000);
    Hu3DModelScaleSet(HmfSprData[mgResultDuel_SparkSprModel].model, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 20; i++) {
        mgResultDuel_Sparks[i].active = 0;
        mgResultDuel_Sparks[i].spr = HmfSprModelLink(mgResultDuel_SparkSprModel, 8);
        mgResultDuel_Sparks[i].timer = 0;
        obj->model[i + 21] = HmfSprData[mgResultDuel_Sparks[i].spr].model;
        Hu3DModelPosSet(obj->model[i + 21], 0.0f, 400.0f, 0.0f);
        Hu3DModelCameraSet(obj->model[i + 21], 1);
        Hu3DMotionSpeedSet(obj->model[i + 21], 1.0f);
        Hu3DModelScaleSet(HmfSprData[i + 21].model, 3.0f, 3.0f, 3.0f);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultDuel_CoinDestroy);
    mgResultDuel_CoinState = mgResultDuel_CoinIdle;
    while (TRUE) {
        ((void (*)(omObjData *))mgResultDuel_CoinState)(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultDuel_CoinIdle(void) {
}

// Empty destructor.
void mgResultDuel_CoinDestroy(void) {
}

// Resets the coins for a payout of n, at most 50.
void mgResultDuel_InitCoins(s32 num) {
    omObjData *obj;
    s8 i;

    obj = mgResultDuel_CoinObj;
    if (num <= 0) {
        return;
    }
    num = (num > 50) ? 50 : num;
    mgResultDuel_CoinTotal = num;
    mgResultDuel_CoinsLaunched = 0;
    mgResultDuel_CoinFrame = 0;
    mgResultDuel_CoinsLanded = 0;
    if (num <= 100) {
        mgResultDuel_CoinLaunchNum = num;
    } else {
        mgResultDuel_CoinLaunchNum = 100;
    }
    mgResultDuel_CoinInterval = 4;
    for (i = 0; i < 20; i++) {
        mgResultDuel_Coins[i].active = 0;
        mgResultDuel_Coins[i].timer = 0;
        mgResultDuel_Coins[i].offsetX = mgResultDuel_Coins[i].offsetY = mgResultDuel_Coins[i].offsetZ = 0.0f;
        mgResultDuel_Coins[i].vel = -10.0f;
        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
    }
}

// Starts throwing n coins toward one side.
void mgResultDuel_StartCoins(s32 num, u8 side) {
    mgResultDuel_CoinSide = side;
    mgResultDuel_InitCoins(num);
    mgResultDuel_CoinState = (void (*)(void))mgResultDuel_UpdateCoins;
}

// Launches coins and flies them in an arc. Each becomes a sparkle at the end.
void mgResultDuel_UpdateCoins(omObjData *obj) {
    MrdSprModelEntry *spr;
    MrdAnimBank *bank;
    MrdAnimEntry *anim;
    f32 x;
    f32 y;
    f32 z;
    s32 launchMax;
    s32 model;
    s8 madeNum;
    s32 player;
    s8 i;

    if (mgResultDuel_CoinsLaunched < mgResultDuel_CoinLaunchNum) {
        madeNum = 0;
        for (i = 0; i < 20; i++) {
            if (mgResultDuel_Coins[i].active != 1 && mgResultDuel_CoinFrame % mgResultDuel_CoinInterval == 0) {
                spr = &HmfSprData[mgResultDuel_Coins[i].spr];
                bank = &HuAnimDataTbl[spr->unk2];
                anim = &bank->anims[spr->unk6];
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                if (mgResultDuel_CoinTotal >= 20) {
                    launchMax = (rand8() & 1) + 1;
                } else {
                    launchMax = 1;
                }
                Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
                mgResultDuel_Coins[i].offsetX = rand8() % 40 - 20;
                mgResultDuel_Coins[i].offsetY = rand8() % 40 - 20;
                mgResultDuel_Coins[i].offsetZ = rand8() % 40 - 20;
                mgResultDuel_Coins[i].active = 1;
                mgResultDuel_Coins[i].timer = 0;
                spr->unk4 = rand8() % anim->count;
                spr->unk8 = 0;
                if (++mgResultDuel_CoinsLaunched >= mgResultDuel_CoinLaunchNum || ++madeNum >= launchMax) {
                    break;
                }
            }
        }
    } else if (mgResultDuel_BankSettleF == 0) {
        mgResultDuel_StartBankSettle();
        mgResultDuel_BankSettleF = 1;
    }
    for (i = 0; i < 20; i++) {
        if (mgResultDuel_Coins[i].active != 0) {
            x = mgResultDuel_Coins[i].timer * 8.8f + mgResultDuel_Coins[i].offsetX;
            y = sindf(mgResultDuel_Coins[i].timer * 7.2f) * 170.0f + mgResultDuel_Coins[i].offsetY;
            z = mgResultDuel_Coins[i].offsetZ;
            model = obj->model[i + 1];
            Hu3DModelPosSet(model, x * (s8)mgResultDuel_CoinSide, y + 170.0f, z + 2300.0f);
            mgResultDuel_Coins[i].timer++;
            if (mgResultDuel_Coins[i].timer >= 25) {
                mgResultDuel_CoinsLanded++;
                mgResultDuel_Coins[i].active = 0;
                model = obj->model[i + 1];
                Hu3DModelAttrChange(model, 4, 4);
                model = obj->model[i + 21];
                Hu3DModelAttrChange(model, 4, 0);
                model = obj->model[i + 21];
                Hu3DModelPosSet(model, x * (s8)mgResultDuel_CoinSide, y + 170.0f, z + 2300.0f);
                model = obj->model[i + 21];
                Hu3DMotionTimeSet(model, 0.0f);
                HmfSprFrameSet(mgResultDuel_Sparks[i].spr, 0);
                HuAudFXPlay(9);
                if (mgResultDuel_VibratedF == 0) {
                    if (mgResultDuel_WinSide == -1) {
                        player = mgResultDuel_PlayerNo[0];
                    } else {
                        player = mgResultDuel_RightPlayerNo;
                    }
                    if (!(GwPlayer[player].stat & 1)) {
                        omVibrate(player, 5, 0, 5);
                    }
                    mgResultDuel_VibratedF = 1;
                }
            }
        }
    }
    mgResultDuel_CoinFrame++;
    if (mgResultDuel_CoinTotal <= mgResultDuel_CoinsLanded) {
        mgResultDuel_BankSettleF = 0;
        mgResultDuel_StartOutcome(mgResultDuel_WinSide);
        mgResultDuel_CoinState = mgResultDuel_CoinIdle;
    }
}

// Starts the payout.
void mgResultDuel_StartPayout(void) {
    mgResultDuel_CoinState = mgResultDuel_UpdatePayout;
}

void MBDCoinChangePosCreate(s32 playerNo, s32 amount, s32 x, s32 y);
void MBDPlayerCoinAdd(s32 playerNo, s32 amount);

// Adds the prize to the winner's status display.
void mgResultDuel_UpdatePayout(void) {
    Vec pos;
    Vec2f screenPos;
    omObjData *obj;
    s16 player;

    MBDStatusBounceIn(-1);
    if (mgResultDuel_WinSide != 2) {
        if (mgResultDuel_WinSide == -1) {
            obj = mgResultDuel_Left.unk_00;
        } else {
            obj = mgResultDuel_Right.unk_00;
        }
        pos.x = HmfModelData[obj->model[1]].pos.x;
        pos.y = HmfModelData[obj->model[1]].pos.y + 120.0f;
        pos.z = HmfModelData[obj->model[1]].pos.z;
        Hu3DCam3DToScreen(0, &pos, &screenPos);
        MBDCoinChangeInit();
        if (mgResultDuel_WinSide == -1) {
            player = mgResultDuel_PlayerNo[0];
            MBDCoinChangePosCreate(mgResultDuel_PlayerNo[0], mgResultDuel_PrizeCoins, screenPos.x, screenPos.y);
        } else {
            player = mgResultDuel_RightPlayerNo;
            MBDCoinChangePosCreate(mgResultDuel_RightPlayerNo, mgResultDuel_PrizeCoins, screenPos.x, screenPos.y);
        }
        HuPrcSleep(20);
        MBDPlayerCoinAdd(player, mgResultDuel_PrizeCoins);
        HuPrcSleep(20);
        MBDCoinChangeKillAll();
    } else {
        HuPrcSleep(40);
    }
    mgResultDuel_StartBankCounter();
    mgResultDuel_CoinState = mgResultDuel_CoinIdle;
}

const char mgResultDuel_BellName[] = "bell";

void HmfAnimFlagSet(s16, s32, s32);
s16 HuAnimDataRead(void *);
void mgResultDuel_HostIdle(void);
void mgResultDuel_HostDestroy(void);
void mgResultDuel_SetModelMotion(s16 model, s16 index, s16 motion);

// Creates the host and runs its state.
void mgResultDuel_HostProc(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(20, 5, 6, -1, NULL);
    mgResultDuel_Host.unk_00 = obj;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    data = DataRead(0xA007E);
    mgResultDuel_HostMotions[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, "c204n_0_DEF");
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(mgResultDuel_HostMotion0Low, 1, 0);
    HmfAnimBankSet(mgResultDuel_HostMotion0Low, 0);
    mgResultDuel_HostAnimSlot = HmfAnimLink(HmfModelData[obj->model[1]].hmf, mgResultDuel_HostMotion0Low, 0, "c204n_0_DEF");
    mgResultDuel_HostMotions[0] = HmfAnimTbl[mgResultDuel_HostMotions[0]].unk_00;
    data = DataRead(0xA0081);
    mgResultDuel_HostMotions[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0084);
    mgResultDuel_HostMotions[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    mgResultDuel_SetModelMotion(obj->model[1], mgResultDuel_HostAnimSlot, mgResultDuel_HostMotion0Low);
    obj->model[2] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[2], 0.0f, -5.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0xA0077);
    MotionRead(obj, 2, 0xA0078);
    MotionRead(obj, 3, 0xA007A);
    MotionRead(obj, 4, 0xA007B);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], 700.0f, 300.0f, 1600.0f);
    Hu3DModelPosSet(obj->model[2], 700.0f, -5.0f, 1600.0f);
    omPrcSetDestructor(0, mgResultDuel_HostDestroy);
    mgResultDuel_Host.objFunc = (void (*)(omObjData *))mgResultDuel_HostIdle;
    while (TRUE) {
        mgResultDuel_Host.objFunc(obj);
        HuPrcVSleep();
    }
}

// Empty state.
void mgResultDuel_HostIdle(void) {
}

f32 HuCurveInterp(f32 *, f32 *, f32);
void mgResultDuel_StartBankBurst(void);

// Flies the host to the bank along a spline, hits it, and moves beside it.
void mgResultDuel_UpdateHostFlight(omObjData *obj) {
    f32 points[4];
    f32 pos[3];
    omObjData *bank;
    s32 seg;
    u8 burstF;
    f32 t;
    f32 x;
    f32 z;
    f32 offsetY;
    s8 i;
    s8 j;

    bank = mgResultDuel_Bank.unk_00;
    burstF = 0;
    x = 700.0f;
    z = 1600.0f;
    Hu3DModelPosSet(obj->model[1], x, 300.0f, z);
    seg = 0;
    Hu3DModelPosSet(obj->model[2], x, -0.5f, z);
    HuPrcVSleep();
    t = 0.0f;
    while (TRUE) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                points[j] = mgResultDuel_HostPath[j + seg][i];
            }
            pos[i] = HuCurveInterp(points, &mgResultDuel_HostPathKeys[seg], t);
        }
        t += 1.0f;
        if (mgResultDuel_HostPathEnds[seg] <= t) {
            seg++;
            if (seg + 3 >= 5) {
                break;
            }
        }
        Hu3DModelPosSet(obj->model[1], pos[0], pos[1], pos[2]);
        Hu3DModelPosSet(obj->model[2], pos[0], -0.5f, pos[2]);
        HuPrcVSleep();
    }
    x = pos[0];
    z = pos[2];
    Hu3DModelPosSet(obj->model[1], x, pos[1], z);
    Hu3DModelPosSet(obj->model[2], x, -0.5f, z);
    mgResultDuel_SetModelMotion(obj->model[1], mgResultDuel_HostAnimSlot, mgResultDuel_HostMotion1Low);
    HuPrcSleep(12);
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].motionNo, 0, 10, 0);
    for (i = 0; i < 6; i++) {
        offsetY = sindf(i * 15.0f) * 120.0f;
        Hu3DModelPosSet(obj->model[1], x, pos[1] - offsetY, z);
        if (i >= 2 && !burstF) {
            burstF = 1;
            mgResultDuel_StartBankBurst();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(2);
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].motionNo, 0, 30, 2);
    for (i = 0; i < 12; i++) {
        offsetY = cosdf(i * 7.5f) * 120.0f;
        Hu3DModelPosSet(obj->model[1], x, pos[1] - offsetY, z);
        HuPrcVSleep();
    }
    x = HmfModelData[bank->model[1]].pos.x;
    z = HmfModelData[bank->model[1]].pos.z;
    Hu3DModelPosSet(obj->model[1], x, pos[1], z);
    Hu3DModelPosSet(obj->model[2], x, -0.5f, z);
    HuPrcVSleep();
    for (i = 0; i < 10; i++) {
        offsetY = sindf(i * 9.0f) * 50.0f;
        Hu3DModelPosSet(obj->model[1], x, offsetY + pos[1], z);
        HuPrcVSleep();
    }
    mgResultDuel_HostState = mgResultDuel_HostIdle;
}

// Empty destructor.
void mgResultDuel_HostDestroy(void) {
}

// Switches an animated model to another motion. -1 turns the animation off.
void mgResultDuel_SetModelMotion(s16 model, s16 link, s16 motion) {
    MotionLinkWork *work;

    if (link >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[link];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Sends the host to the bank.
void mgResultDuel_StartHostFlight(void) {
    mgResultDuel_HostState = mgResultDuel_UpdateHostFlight;
}

// Starts the host's result motion.
void mgResultDuel_StartHostOutcome(void) {
    mgResultDuel_HostState = mgResultDuel_UpdateHostOutcome;
}

// Sets the host's result motion once.
void mgResultDuel_UpdateHostOutcome(omObjData *obj) {
    mgResultDuel_SetModelMotion(obj->model[1], mgResultDuel_HostAnimSlot, mgResultDuel_HostMotion2Low);
    mgResultDuel_HostState = mgResultDuel_HostIdle;
}

const f32 mgResultDuel_HostPath[5][3] = {
    { 1000.0f, 2000.0f, 1500.0f },
    { 600.0f, 600.0f, 1800.0f },
    { 300.0f, 50.0f, 2000.0f },
    { 0.0f, 300.0f, 2300.0f },
    { 0.0f, 800.0f, 2400.0f },
};

const f32 mgResultDuel_HostPathKeys[] = { 0.0f, 5.0f };

const f32 mgResultDuel_HostPathEnds[] = { 15.0f, 40.0f, 80.0f, 0.0f, 0.0f, 0.0f };
