#include "common.h"
#include "game/gamework_data.h"
#include "game/object.h"
#include "game/wipe.h"
#include "../ovl_80_shared_board/FA250.h"
#include "mgResultBattle.h"

extern s32 mgResultBattle_BackTbl[];

extern MRBHookObj mgResultBattle_Carrier;

extern Vec mgResultBattle_PlacePos[4];

// Creates the coin and sparkle models and runs their state.
void mgResultBattle_CoinProc(void) {
    omObjData *obj;
    void *data;
    u16 coinSpr;
    u16 sparkSpr;
    s32 i;

    obj = omAddObj(0x14, 0x58, 8, -1, NULL);
    mgResultBattle_CoinObj = obj;
    data = DataRead(0x210026);
    coinSpr = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(D_800CBB60_main[coinSpr].model, 0x70000000, 0x70000000);
    data = DataRead(0xC);
    sparkSpr = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(D_800CBB60_main[sparkSpr].model, 0x70000000, 0x70000000);
    for (i = 0; i < 40; i++) {
        mgResultBattle_Coins[i].state = 1;
        mgResultBattle_Coins[i].coinSpr = HmfSprModelLink(coinSpr, 8);
        mgResultBattle_Coins[i].sparkSpr = HmfSprModelLink(sparkSpr, 8);
        mgResultBattle_Coins[i].delay = 0;
        mgResultBattle_Coins[i].velY = 0.0f;
        mgResultBattle_Coins[i].floorY = 0.0f;
        obj->model[i + 1] = D_800CBB60_main[mgResultBattle_Coins[i].coinSpr].model;
        Hu3DMotionSpeedSet(obj->model[i + 1], 2.0f);
        Hu3DModelScaleSet(D_800CBB60_main[i + 1].model, 3.0f, 3.0f, 3.0f);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        obj->model[i + 41] = D_800CBB60_main[mgResultBattle_Coins[i].sparkSpr].model;
        Hu3DModelScaleSet(D_800CBB60_main[i + 41].model, 3.0f, 3.0f, 3.0f);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultBattle_CoinDestroy);
    mgResultBattle_CoinState = mgResultBattle_UpdateCoins;
    while (1) {
        mgResultBattle_CoinState(obj);
        HuPrcVSleep();
    }
}

// Empty destructor.
void mgResultBattle_CoinDestroy(void) {
}

// Lets every controller vibrate once more.
void mgResultBattle_ClearVibrateF(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mgResultBattle_VibratedF[i] = 0;
    }
}

// Drops the coins and turns each into a sparkle when it lands.
void mgResultBattle_UpdateCoins(omObjData *obj) {
    s32 i;
    s32 j;

    for (i = 0; i < 40; i++) {
        switch (mgResultBattle_Coins[i].state) {
            case 1:
                break;
            case 4:
                if (--mgResultBattle_Coins[i].delay > 0) {
                    break;
                }
                mgResultBattle_Coins[i].state = 2;
            case 2:
                Hu3DModelScaleSet(obj->model[i + 1], 1.5f, 1.5f, 1.5f);
                Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                Hu3DModelPosSet(obj->model[i + 1], mgResultBattle_Coins[i].pos.x, mgResultBattle_Coins[i].pos.y, mgResultBattle_Coins[i].pos.z);
                mgResultBattle_Coins[i].pos.y -= mgResultBattle_Coins[i].velY;
                mgResultBattle_Coins[i].velY += 4.0f;
                if (mgResultBattle_Coins[i].pos.y <= mgResultBattle_Coins[i].floorY) {
                    HuAudFXPlay(0x106);
                    for (j = 0; j < 4; j++) {
                        if (!(GwPlayer[(s8)mgResultBattle_PlaceOrder[j]].stat & 1) && mgResultBattle_VibratedF[j] == 0) {
                            if (((mgResultBattle_PlacePos[j].x - mgResultBattle_Coins[i].pos.x) > 0.0f
                                     ? (mgResultBattle_PlacePos[j].x - mgResultBattle_Coins[i].pos.x)
                                     : -(mgResultBattle_PlacePos[j].x - mgResultBattle_Coins[i].pos.x)) < 100.0f) {
                                omVibrate((s8)mgResultBattle_PlaceOrder[j], 5, 0, 5);
                                mgResultBattle_VibratedF[j] = 1;
                                break;
                            }
                        }
                    }
                    mgResultBattle_Coins[i].state = 1;
                    Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                    HmfSprFrameSet(mgResultBattle_Coins[i].sparkSpr, 0);
                    Hu3DModelPosSet(obj->model[i + 41], mgResultBattle_Coins[i].pos.x, mgResultBattle_Coins[i].floorY, mgResultBattle_Coins[i].pos.z);
                    Hu3DModelAttrChange(obj->model[i + 41], 4, 0);
                }
                break;
        }
    }
}

// Queues up to n coins near a point, one frame apart.
void mgResultBattle_DropCoins(f32 x, f32 y, f32 z, s32 count, f32 floorY) {
    s32 queued;
    s32 i;

    queued = 0;
    for (i = 0; i < 40; i++) {
        if (mgResultBattle_Coins[i].state == 1) {
            mgResultBattle_Coins[i].state = 4;
            mgResultBattle_Coins[i].delay = queued++;
            mgResultBattle_Coins[i].pos.x = x + (u8)(rand8() % 50);
            mgResultBattle_Coins[i].pos.y = y;
            mgResultBattle_Coins[i].pos.z = z + (u8)(rand8() % 50);
            mgResultBattle_Coins[i].velY = 0.0f;
            mgResultBattle_Coins[i].floorY = floorY;
        }
        if (queued >= count) {
            break;
        }
    }
}

// Creates the carrier models and runs its state.
void mgResultBattle_CarrierProc(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    mgResultBattle_Carrier.obj = obj;
    obj->model[1] = ModelRead3(0xA00A5, 0x2B9);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    obj->model[2] = ModelRead3(0x1B0000, 0x2B9);
    Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelHookSet(obj->model[2], obj->model[1], mgResultBattle_HookName);
    obj->model[3] = ModelRead3(0x130200, 0x2B9);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, 0xA00A6);
    MotionRead(obj, 1, 0xA00B6);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    mgResultBattle_HideCarrier();
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    omPrcSetDestructor(0, mgResultBattle_CarrierDestroy);
    mgResultBattle_Carrier.func = mgResultBattle_CarrierIdle;
    while (1) {
        ((void (*)(omObjData *))mgResultBattle_CarrierState)(obj);
        HuPrcVSleep();
    }
}

// Empty destructor.
void mgResultBattle_CarrierDestroy(void) {
}

// Empty state.
void mgResultBattle_CarrierIdle(void) {
}

// Starts the carrier's flight.
void mgResultBattle_StartCarrier(void) {
    mgResultBattle_CarrierState = mgResultBattle_UpdateCarrierDrop;
}

extern s32 mgResultBattle_LeftoverWeight[];

// Flies across dropping each share (at most 10 coin models each), then flies back with the leftover.
void mgResultBattle_UpdateCarrierDrop(void) {
    s32 weight[4];
    Vec2f pos;
    f32 angle;
    f32 step;
    f32 sway;
    s32 place;
    s32 i;
    s32 sum;
    s32 pick;
    s32 coins;

    place = 3;
    mgResultBattle_ShowCarrier();
    sway = 0.0f;
    HuAudFXPlay(0x25B);
    step = 0.0f;
    mgResultBattle_ClearVibrateF();
    for (i = 0; i < 60; i++) {
        angle = step * 2.6666667f + 10.0f;
        step += 1.0f;
        pos.x = cosdf(angle) * 750.0f;
        pos.y = -sindf(angle) * 400.0f;
        mgResultBattle_SetCarrierPos(pos.x + 0.0f, pos.y + 950.0f, 0.0f);
        mgResultBattle_SetCarrierRotZ(sindf(sway) * 25.0f);
        sway += 1.5f;
        if (place >= 0 && pos.x + 0.0f <= mgResultBattle_PlacePos[place].x) {
            coins = GwPlayer[(s8)mgResultBattle_PlaceOrder[place]].gameCoin;
            if (coins > 0) {
                if (coins > 10) {
                    coins = 10;
                }
                mgResultBattle_DropCoins(mgResultBattle_PlacePos[place].x, pos.y + 950.0f + 0.0f, 0.0f, coins,
                                             HmfModelData[mgResultBattle_PlayerObj[place].obj->model[1]].pos.y + 160.0f);
            }
            place--;
        }
        HuPrcVSleep();
    }
    sway = 0.0f;
    if (mgResultBattle_Leftover > 0) {
        HuPrcSleep(30);
        sum = 0;
        mgResultBattle_ClearVibrateF();
        for (i = 0; i < 4; i++) {
            weight[i] = mgResultBattle_LeftoverWeight[GwPlayer[i].bonusCoin];
            sum += weight[i];
        }
        pick = ((rand8() << 8) | rand8()) % sum + 1;
        sum = 0;
        place = 4;
        for (i = 0; i < 4; i++) {
            sum += weight[i];
            if (sum >= pick) {
                place = i;
                break;
            }
        }
        GwPlayer[(s8)mgResultBattle_PlaceOrder[place]].gameCoin += mgResultBattle_Leftover;
        step = 0.0f;
        for (i = 0; i < 40; i++) {
            angle = step * 4.0f + 10.0f;
            step += 1.0f;
            pos.x = -cosdf(angle) * 750.0f;
            pos.y = -sindf(angle) * 400.0f;
            mgResultBattle_SetCarrierPos(pos.x + 0.0f, pos.y + 950.0f, 0.0f);
            mgResultBattle_SetCarrierRotZ(-sindf(sway) * 25.0f);
            sway += 1.5f;
            if (place >= 0 && pos.x + 0.0f >= mgResultBattle_PlacePos[place].x) {
                coins = mgResultBattle_Leftover;
                if (coins > 0) {
                    if (coins > 10) {
                        coins = 10;
                    }
                    mgResultBattle_DropCoins(mgResultBattle_PlacePos[place].x, pos.y + 950.0f + 0.0f, 0.0f, coins,
                                                 HmfModelData[mgResultBattle_PlayerObj[place].obj->model[1]].pos.y + 160.0f);
                }
                place = -1;
            }
            HuPrcVSleep();
        }
    }
    mgResultBattle_HideCarrier();
    mgResultBattle_StartPayoutDisplay();
    mgResultBattle_Carrier.func = mgResultBattle_CarrierIdle;
}

// Moves the carrier.
void mgResultBattle_SetCarrierPos(f32 x, f32 y, f32 z) {
    omObjData *obj = mgResultBattle_Carrier.obj;

    Hu3DModelPosSet(obj->model[1], x, y, z);
    Hu3DModelPosSet(obj->model[3], x, y, z);
}

// Tilts the carrier.
void mgResultBattle_SetCarrierRotZ(f32 rotZ) {
    omObjData *obj = mgResultBattle_Carrier.obj;

    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, rotZ);
    Hu3DModelRotSet(obj->model[3], 0.0f, 0.0f, rotZ);
}

// Shows the carrier.
void mgResultBattle_ShowCarrier(void) {
    omObjData *obj = mgResultBattle_Carrier.obj;

    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
}

// Hides the carrier.
void mgResultBattle_HideCarrier(void) {
    omObjData *obj = mgResultBattle_Carrier.obj;

    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
}
