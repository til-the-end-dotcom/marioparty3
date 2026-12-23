#include "common.h"
#include "mgresultdealer.h"
extern s8 mgresultdealer_FadeDispF;

extern s16 mgresultdealer_GameCoins;
extern s16 mgresultdealer_Multiplier;
extern s8 mgresultdealer_PlayerNo;
extern omObjData *mgresultdealer_ActorProc;

extern void (*mgresultdealer_ActorFunc)(void);

void espAttrSet(u16, u16);

void HmfModelLightSet(s16, s32);
void Hu3DCamAttach(s16, s32);


typedef struct MrdlSprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u16 data;
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 anim;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 pad[0x1A];
} MrdlSprModelEntry;

typedef struct MrdlSprAnim {
    /* 0x00 */ s16 frames;
    /* 0x02 */ s16 pad[3];
} MrdlSprAnim;

typedef struct MrdlSprData {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ MrdlSprAnim *anims;
    /* 0x14 */ u8 pad2[4];
} MrdlSprData;

extern MrdlSprModelEntry *D_800CBB60_main;
s16 HmfSprModelLink(s16, s32);
void Hu3DModelObjAllAttrChange(s16, s32, s32);

// Create the falling coins
void mgresultdealer_CoinsCreate(void) {
    omObjData *obj;
    void *data;
    s8 i;

    obj = omAddObj(20, 81, 0, -1, NULL);
    mgresultdealer_CoinObj = obj;
    data = DataRead(0x210026);
    mgresultdealer_CoinModel = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(D_800CBB60_main[mgresultdealer_CoinModel].model, 0x70000000, 0x70000000);
    for (i = 0; i < 40; i++) {
        mgresultdealer_Coins[i].active = 0;
        mgresultdealer_Coins[i].spr = HmfSprModelLink(mgresultdealer_CoinModel, 8);
        mgresultdealer_Coins[i].timer = 0;
        obj->model[i + 1] = D_800CBB60_main[mgresultdealer_Coins[i].spr].model;
        Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
        Hu3DModelCameraSet(obj->model[i + 1], 1);
        Hu3DMotionSpeedSet(obj->model[i + 1], 2.0f);
        Hu3DModelScaleSet(D_800CBB60_main[i + 1].model, 1.5f, 1.5f, 1.5f);
    }
    data = DataRead(0xC);
    mgresultdealer_CoinModel2 = HmfSprModelCreate(data, 0x2BD, 8);
    DataClose(data);
    Hu3DModelObjAllAttrChange(D_800CBB60_main[mgresultdealer_CoinModel2].model, 0x70000000, 0x70000000);
    Hu3DModelScaleSet(D_800CBB60_main[mgresultdealer_CoinModel2].model, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 40; i++) {
        mgresultdealer_Coins2[i].active = 0;
        mgresultdealer_Coins2[i].spr = HmfSprModelLink(mgresultdealer_CoinModel2, 8);
        mgresultdealer_Coins2[i].timer = 0;
        obj->model[i + 41] = D_800CBB60_main[mgresultdealer_Coins2[i].spr].model;
        Hu3DModelPosSet(obj->model[i + 41], 0.0f, 400.0f, 0.0f);
        Hu3DModelCameraSet(obj->model[i + 41], 1);
        Hu3DMotionSpeedSet(obj->model[i + 41], 1.0f);
        Hu3DModelScaleSet(D_800CBB60_main[i + 41].model, 3.0f, 3.0f, 3.0f);
    }
    obj->model[0] = -1;
    mgresultdealer_CoinsOnF = 0;
    mgresultdealer_CoinsDoneF = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    omPrcSetDestructor(0, mgresultdealer_CoinsStub);
    mgresultdealer_CoinFunc = mgresultdealer_CoinsUpdate;
    while (TRUE) {
        mgresultdealer_CoinFunc(obj);
        HuPrcVSleep();
    }
}

extern MrdlSprData *HuAnimDataTbl;
void HmfSprFrameSet(s16, s32);

// Drop new coins and move the ones in the air
void mgresultdealer_CoinsUpdate(omObjData *obj) {
    MrdlSprModelEntry *spr;
    MrdlSprAnim *anim;
    MrdlSprData *sd;
    f32 x;
    f32 y;
    f32 z;
    s32 dropMax;
    s32 t;
    s16 airNum;
    u8 dropF;
    s8 dropNum;
    s8 i;

    if (mgresultdealer_CoinsOnF == 0) {
        return;
    }
    t = mgresultdealer_CoinCount < mgresultdealer_CoinShownMax;
    dropF = t;
    if (t == 1) {
        dropNum = 0;
        for (i = 0; i < 40; i++) {
            if (mgresultdealer_Coins[i].active != 0) {
                continue;
            }
            if (mgresultdealer_CoinTimer % mgresultdealer_CoinInterval != 0) {
                continue;
            }
            spr = &D_800CBB60_main[mgresultdealer_Coins[i].spr];
            sd = &HuAnimDataTbl[spr->data];
            anim = &sd->anims[spr->anim];
            Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
            if (mgresultdealer_CoinTotal >= 20) {
                dropMax = (rand8() & 1) + 1;
            } else {
                dropMax = 1;
            }
            Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
            mgresultdealer_Coins[i].pos.x = (u8)(rand8() % 60) - 30;
            mgresultdealer_Coins[i].pos.y = 400.0f;
            mgresultdealer_Coins[i].pos.z = (u8)(rand8() % 60) - 30;
            mgresultdealer_Coins[i].active = 1;
            mgresultdealer_Coins[i].speed = 0.98f;
            spr->frame = (u8)rand8() % anim->frames;
            spr->unk8 = 0;
            mgresultdealer_CoinCount++;
            if (mgresultdealer_CoinCount >= mgresultdealer_CoinShownMax) {
                break;
            }
            if (++dropNum >= dropMax) {
                break;
            }
        }
    }
    airNum = 0;
    for (i = 0; i < 40; i++) {
        if (mgresultdealer_Coins[i].active == 1) {
            x = mgresultdealer_Coins[i].pos.x;
            y = mgresultdealer_Coins[i].pos.y;
            z = mgresultdealer_Coins[i].pos.z;
            Hu3DModelPosSet(obj->model[i + 1], x, y, z);
            mgresultdealer_Coins[i].pos.y -= mgresultdealer_Coins[i].speed;
            mgresultdealer_Coins[i].speed += 0.98f;
            mgresultdealer_Coins[i].timer++;
            if (y <= 152.5f) {
                mgresultdealer_Coins[i].active = 0;
                Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                Hu3DModelAttrChange(obj->model[i + 41], 4, 0);
                Hu3DModelPosSet(obj->model[i + 41], x, y, z);
                Hu3DMotionTimeSet(obj->model[i + 41], 0.0f);
                HmfSprFrameSet(mgresultdealer_Coins2[i].spr, 0);
                HuAudFXPlay(9);
                if (mgresultdealer_CoinVibrateF == 0) {
                    if (!(GwPlayer[mgresultdealer_PlayerNo].stat & 1)) {
                        omVibrate(mgresultdealer_PlayerNo, 5, 0, 5);
                    }
                    mgresultdealer_CoinVibrateF = 1;
                }
            }
            airNum++;
        }
    }
    if (airNum == 0 && dropF != 1) {
        if (mgresultdealer_CoinEndSeF == 0) {
            HuAudFXPlay(0x517);
            mgresultdealer_CoinEndSeF = 1;
        }
        mgresultdealer_CoinsDoneF = 1;
    }
    mgresultdealer_CoinTimer++;
}

// Does nothing
void mgresultdealer_CoinsStub(void) {
}

// Start a shower of the given number of coins (at most 50 are shown)
void mgresultdealer_CoinsStart(s32 coins) {
    omObjData *obj;
    s32 capped;
    s8 i;

    obj = mgresultdealer_CoinObj;
    if (coins > 0) {
        capped = 999;
        if (coins < 1000) {
            capped = coins;
        }
        coins = capped;
        mgresultdealer_CoinTotal = coins;
        mgresultdealer_CoinCount = 0;
        mgresultdealer_CoinTimer = 0;
        if (coins <= 50) {
            mgresultdealer_CoinShownMax = capped;
        } else {
            mgresultdealer_CoinShownMax = 50;
        }
        if (coins > 40) {
            mgresultdealer_CoinInterval = 100 / (mgresultdealer_CoinShownMax + 1);
        } else if (coins > 20) {
            mgresultdealer_CoinInterval = 80 / (mgresultdealer_CoinShownMax + 1);
        } else {
            mgresultdealer_CoinInterval = 60 / (mgresultdealer_CoinShownMax + 1);
        }
        for (i = 0; i < 40; i++) {
            mgresultdealer_Coins[i].active = 0;
            mgresultdealer_Coins[i].timer = 0;
            mgresultdealer_Coins[i].pos.x = mgresultdealer_Coins[i].pos.y = mgresultdealer_Coins[i].pos.z = 0.0f;
            mgresultdealer_Coins[i].speed = 0.98f;
            Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
            Hu3DModelPosSet(obj->model[i + 1], 0.0f, 400.0f, 0.0f);
        }
        mgresultdealer_CoinsOnF = 1;
        mgresultdealer_CoinsDoneF = 0;
    }
}

// Return whether the coin shower is over
s8 mgresultdealer_CoinsDoneCheck(void) {
    return mgresultdealer_CoinsDoneF;
}


// Create the picture and the screen fade
void mgresultdealer_FadeCreate(void) {
    omObjData *obj;
    s16 sprite;
    s16 group;
    HuSprite *spr;
    s16 model;

    obj = omAddObj(20, 1, 0, -1, NULL);
    mgresultdealer_FadeProc.obj = obj;
    sprite = espFileLoad(0x190001);
    mgresultdealer_PictureSprId = sprite;
    group = HuSprGrpCreate(1, 0);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprResSet(group, 0, sprite, 0);
    spr = HuSprGet(group, 0);
    mgresultdealer_PictureSpr = spr;
    mgresultdealer_PictureData = spr->unk_84->unk00->unk00;
    model = Hu3DHookFuncCreate(0, mgresultdealer_FadeDraw, 2);
    mgresultdealer_FadeModel = model;
    Hu3DModelCameraSet(model, 1);
    mgresultdealer_FadeReq = 0;
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    omPrcSetDestructor(0, mgresultdealer_FadeStub);
    mgresultdealer_FadeProc.func = mgresultdealer_FadeUpdate;
    while (TRUE) {
        mgresultdealer_FadeProc.func(obj);
        HuPrcVSleep();
    }
}

// Raise the fade over 30 frames
void mgresultdealer_FadeUpdate(void) {
    f32 f;

    if (mgresultdealer_FadeReq != 0) {
        f = 8.5f;
        mgresultdealer_FadeAlphaSet(mgresultdealer_FadeTimer * f);
        if (++mgresultdealer_FadeTimer >= 30) {
            mgresultdealer_FadeAlphaSet(0xFF);
            mgresultdealer_FadeDoneF = 1;
            mgresultdealer_FadeReq = 0;
        }
    }
}

// Does nothing
void mgresultdealer_FadeStub(void) {
}

// Start the screen fade
void mgresultdealer_FadeStart(void) {
    mgresultdealer_FadeReq = 1;
    mgresultdealer_FadeDoneF = 0;
    mgresultdealer_FadeTimer = 0;
    mgresultdealer_FadeDispOn();
    mgresultdealer_FadeAlphaSet(0U);
}

// Return whether the fade has finished
s8 mgresultdealer_FadeDoneCheck(void) {
    return mgresultdealer_FadeDoneF;
}

// Draw the darkening rectangle
void mgresultdealer_FadeDraw(Gfx **gfx, s32 arg1, s32 arg2) {
    Gfx *g;
    s32 i;
    s32 alpha;

    if (mgresultdealer_FadeDispF != 0) {
        alpha = mgresultdealer_FadeAlpha;
        g = *gfx;
        gDPPipeSync(g++);
        gDPSetCycleType(g++, G_CYC_1CYCLE);
        gSPClearGeometryMode(g++, 0x3F0604);
        gSPSetGeometryMode(g++, 0x200404);
        gDPSetTexturePersp(g++, G_TP_NONE);
        gDPSetPrimColor(g++, 0, 0, 0, 0, 0, alpha);
        gDPSetRenderMode(g++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombine(g++, 0x119623, 0xFF2FFFFF);
        gDPSetTextureLUT(g++, G_TT_NONE);
        for (i = 0; i < 240; i += 10) {
            gDPLoadTextureTile_4b(g++, mgresultdealer_PictureData, G_IM_FMT_I, 320, 240, 0, i, 319, i + 9, 0,
                                  G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                                  G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTileSize(g++, G_TX_RENDERTILE, 0, 0, 320 << 2, 10 << 2);
            gSPTextureRectangle(g++, 0, i << 2, 320 << 2, (i + 10) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
        *gfx = g;
    }
}

// Show the darkening rectangle
void mgresultdealer_FadeDispOn(void) {
    mgresultdealer_FadeDispF = 1;
}

// Hide the darkening rectangle
void mgresultdealer_FadeDispOff(void) {
    mgresultdealer_FadeDispF = 0;
}

// Set how dark the rectangle is
void mgresultdealer_FadeAlphaSet(u8 alpha) {
    mgresultdealer_FadeAlpha = alpha;
}

void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
void espTPLvlSet(u16, s32);
void espSpeedSet(u16, f32);

// Create the digits of coins, multiplier and total
void mgresultdealer_ScoreCreate(void) {
    omObjData *obj;
    s16 x;
    s16 digit;
    s16 sign;
    s8 i;

    obj = omAddObj(20, 0, 0, -1, NULL);
    mgresultdealer_ScoreObj = obj;
    mgresultdealer_ScoreSprs[1] = mgresultdealer_GameCoins / 100 % 10;
    mgresultdealer_ScoreSprs[2] = mgresultdealer_GameCoins / 10 % 10;
    mgresultdealer_ScoreSprs[3] = mgresultdealer_GameCoins % 10;
    mgresultdealer_ScoreSprs[8] = mgresultdealer_Multiplier / 100 % 10;
    mgresultdealer_ScoreSprs[9] = mgresultdealer_Multiplier / 10 % 10;
    mgresultdealer_ScoreSprs[10] = mgresultdealer_Multiplier % 10;
    mgresultdealer_ScoreSprs[15] = 0;
    mgresultdealer_ScoreSprs[16] = 0;
    mgresultdealer_ScoreSprs[17] = 0;
    digit = espFileLoad(0x190005);
    mgresultdealer_ScoreSprs[22] = InitEspriteSlot(digit, 0, 1);
    espTPLvlSet(mgresultdealer_ScoreSprs[22], 0x7F);
    espPosSet(mgresultdealer_ScoreSprs[22], 0xA9, 0x60);
    espDispOff(mgresultdealer_ScoreSprs[22]);
    x = 0x5C;
    digit = espFileLoad(0x190004);
    mgresultdealer_ScoreSprs[21] = InitEspriteSlot(digit, 0, 1);
    espPosSet(mgresultdealer_ScoreSprs[21], 0xA3, 0x5A);
    espDispOff(mgresultdealer_ScoreSprs[21]);
    digit = espFileLoad(0x190009);
    mgresultdealer_ScoreSprs[0] = InitEspriteSlot(digit, 0, 1);
    espPosSet(mgresultdealer_ScoreSprs[0], 0x4C, 0x5A);
    espAnimFrameSet(mgresultdealer_ScoreSprs[0], 0, 0);
    espSpeedSet(mgresultdealer_ScoreSprs[0], 2.0f);
    espAnimTypeSet(mgresultdealer_ScoreSprs[0], 0);
    espDispOff(mgresultdealer_ScoreSprs[0]);
    digit = espFileLoad(0xC0086);
    for (i = 0; i < 3; i++) {
        mgresultdealer_ScoreSprs[i + 4] = InitEspriteSlot(digit, 0, 0);
        espPosSet(mgresultdealer_ScoreSprs[i + 4], x, 0x5A);
        espAnimFrameSet(mgresultdealer_ScoreSprs[i + 4], mgresultdealer_ScoreSprs[i + 1], 0);
        espDispOff(mgresultdealer_ScoreSprs[i + 4]);
        x += 16;
    }
    sign = espFileLoad(0xC008C);
    mgresultdealer_ScoreSprs[7] = InitEspriteSlot(sign, 0, 0);
    espPosSet(mgresultdealer_ScoreSprs[7], x, 0x5A);
    espAnimFrameSet(mgresultdealer_ScoreSprs[7], 0, 0);
    espDispOff(mgresultdealer_ScoreSprs[7]);
    x += 16;
    for (i = 0; i < 3; i++) {
        mgresultdealer_ScoreSprs[i + 11] = InitEspriteSlot(digit, 0, 0);
        espPosSet(mgresultdealer_ScoreSprs[i + 11], x, 0x5A);
        espAnimFrameSet(mgresultdealer_ScoreSprs[i + 11], mgresultdealer_ScoreSprs[i + 8], 0);
        espDispOff(mgresultdealer_ScoreSprs[i + 11]);
        x += 16;
    }
    mgresultdealer_ScoreSprs[14] = InitEspriteSlot(sign, 0, 0);
    espPosSet(mgresultdealer_ScoreSprs[14], x, 0x5A);
    espAnimFrameSet(mgresultdealer_ScoreSprs[14], 3, 0);
    espDispOff(mgresultdealer_ScoreSprs[14]);
    x += 16;
    for (i = 0; i < 3; i++) {
        mgresultdealer_ScoreSprs[i + 18] = InitEspriteSlot(digit, 0, 0);
        espPosSet(mgresultdealer_ScoreSprs[i + 18], x, 0x5A);
        espAnimFrameSet(mgresultdealer_ScoreSprs[i + 18], mgresultdealer_ScoreSprs[i + 15], 0);
        espDispOff(mgresultdealer_ScoreSprs[i + 18]);
        x += 16;
    }
    omPrcSetDestructor(0, mgresultdealer_ScoreStub);
    mgresultdealer_ScoreFunc = mgresultdealer_ScoreCountWait;
    while (TRUE) {
        ((void (*)(omObjData *))mgresultdealer_ScoreFunc)(obj);
        HuPrcVSleep();
    }
}

// Wait 15 frames, then start counting the total (or finish if it is zero)
void mgresultdealer_ScoreCountWait(void) {
    if (mgresultdealer_ScoreOnF != 0) {
        if (++mgresultdealer_ScoreWaitTimer >= 15) {
            mgresultdealer_ScoreWaitTimer = 0;
            if (mgresultdealer_GameCoins * mgresultdealer_Multiplier == 0) {
                mgresultdealer_ScoreOnF = 0;
                mgresultdealer_ScoreDoneF = 1;
                mgresultdealer_ScoreWaitTimer = 0;
                mgresultdealer_ScoreCountedF = 0;
                mgresultdealer_ScoreFunc = mgresultdealer_ScorePopOut;
            } else {
                espAnimFrameSet(mgresultdealer_ScoreSprs[0], 0, 0);
                espAnimTypeSet(mgresultdealer_ScoreSprs[0], 1);
                espDispOn(mgresultdealer_ScoreSprs[0]);
                mgresultdealer_ScoreFunc = mgresultdealer_ScoreCountUp;
            }
        }
    }
}

// Count the total up to coins times multiplier
void mgresultdealer_ScoreCountUp(void) {
    s32 total;
    s32 capped;
    s16 shown;
    s8 i;

    if (mgresultdealer_ScoreOnF != 0) {
        total = mgresultdealer_GameCoins * mgresultdealer_Multiplier;
        if (total < 1000) {
            capped = total;
        } else {
            capped = 999;
        }
        total = capped;
        shown = total / 28.0f * mgresultdealer_ScoreCountStep;
        mgresultdealer_ScoreSprs[15] = shown / 100 % 10;
        mgresultdealer_ScoreSprs[16] = shown / 10 % 10;
        mgresultdealer_ScoreSprs[17] = shown % 10;
        for (i = 0; i < 3; i++) {
            espAnimTypeSet(mgresultdealer_ScoreSprs[i + 18], 1);
            espAnimFrameSet(mgresultdealer_ScoreSprs[i + 18], mgresultdealer_ScoreSprs[i + 15], 0);
        }
        if (shown < 10) {
            espDispOff(mgresultdealer_ScoreSprs[18]);
            espDispOff(mgresultdealer_ScoreSprs[19]);
        } else if (shown < 100) {
            espDispOff(mgresultdealer_ScoreSprs[18]);
            espDispOn(mgresultdealer_ScoreSprs[19]);
        } else {
            espDispOn(mgresultdealer_ScoreSprs[18]);
            espDispOn(mgresultdealer_ScoreSprs[19]);
        }
        espDispOn(mgresultdealer_ScoreSprs[20]);
        if (mgresultdealer_ScoreShown < shown) {
            HuAudFXPlay(9);
            mgresultdealer_ScoreShown = shown;
        }
        if (++mgresultdealer_ScoreCountStep >= 28) {
            HuAudFXPlay(9);
            shown = total;
            mgresultdealer_ScoreSprs[15] = shown / 100 % 10;
            mgresultdealer_ScoreSprs[16] = shown / 10 % 10;
            mgresultdealer_ScoreSprs[17] = shown % 10;
            for (i = 0; i < 3; i++) {
                espAnimTypeSet(mgresultdealer_ScoreSprs[i + 18], 1);
                espAnimFrameSet(mgresultdealer_ScoreSprs[i + 18], mgresultdealer_ScoreSprs[i + 15], 0);
            }
            if (shown < 10) {
                espDispOff(mgresultdealer_ScoreSprs[18]);
                espDispOff(mgresultdealer_ScoreSprs[19]);
            } else if (shown < 100) {
                espDispOff(mgresultdealer_ScoreSprs[18]);
                espDispOn(mgresultdealer_ScoreSprs[19]);
            } else {
                espDispOn(mgresultdealer_ScoreSprs[18]);
                espDispOn(mgresultdealer_ScoreSprs[19]);
            }
            espDispOn(mgresultdealer_ScoreSprs[20]);
            espAnimTypeSet(mgresultdealer_ScoreSprs[0], 0);
            mgresultdealer_ScoreShown = 0;
            mgresultdealer_ScoreFunc = mgresultdealer_ScoreEndWait;
        }
    }
}

// Short wait after the count is complete
void mgresultdealer_ScoreEndWait(void) {
    if (mgresultdealer_ScoreOnF != 0) {
        if (++mgresultdealer_ScoreEndTimer >= 15) {
            mgresultdealer_ScoreOnF = 0;
            mgresultdealer_ScoreDoneF = 1;
            mgresultdealer_ScoreEndTimer = 0;
            mgresultdealer_ScoreCountedF = 0;
            mgresultdealer_ScoreFunc = mgresultdealer_ScorePopOut;
        }
    }
}

// Does nothing
void mgresultdealer_ScoreStub(void) {
}

// Start the score count
void mgresultdealer_ScoreStart(void) {
    mgresultdealer_ScoreOnF = 1;
    mgresultdealer_ScoreDoneF = 0;
    mgresultdealer_ScoreCountStep = 0;
    mgresultdealer_ScoreDispOn();
}

// Return whether the digits have appeared
s32 mgresultdealer_ScoreShownCheck(void) {
    return mgresultdealer_ScoreShownF;
}

// Return whether the count has finished
s32 mgresultdealer_ScoreCountedCheck(void) {
    return mgresultdealer_ScoreCountedF;
}

void espScaleSet(u16, f32, f32);

// Show the score digits without leading zeros
void mgresultdealer_ScoreDispOn(void) {
    s32 i;

    mgresultdealer_ScoreShownF = 0;
    espDispOn(mgresultdealer_ScoreSprs[21]);
    espDispOn(mgresultdealer_ScoreSprs[22]);
    espDispOn(mgresultdealer_ScoreSprs[0]);
    espDispOn(mgresultdealer_ScoreSprs[7]);
    espDispOn(mgresultdealer_ScoreSprs[14]);
    if ((s16)mgresultdealer_ScoreSprs[1] == 0) {
        espDispOff(mgresultdealer_ScoreSprs[4]);
        if ((s16)mgresultdealer_ScoreSprs[2] == 0) {
            espDispOff(mgresultdealer_ScoreSprs[5]);
        } else {
            espDispOn(mgresultdealer_ScoreSprs[5]);
        }
    } else {
        espDispOn(mgresultdealer_ScoreSprs[4]);
        espDispOn(mgresultdealer_ScoreSprs[5]);
    }
    espDispOn(mgresultdealer_ScoreSprs[6]);
    if ((s16)mgresultdealer_ScoreSprs[8] == 0) {
        espDispOff(mgresultdealer_ScoreSprs[11]);
        if ((s16)mgresultdealer_ScoreSprs[9] == 0) {
            espDispOff(mgresultdealer_ScoreSprs[12]);
        } else {
            espDispOn(mgresultdealer_ScoreSprs[12]);
        }
    } else {
        espDispOn(mgresultdealer_ScoreSprs[11]);
        espDispOn(mgresultdealer_ScoreSprs[12]);
    }
    espDispOn(mgresultdealer_ScoreSprs[13]);
    if ((s16)mgresultdealer_ScoreSprs[15] == 0) {
        espDispOff(mgresultdealer_ScoreSprs[18]);
        if ((s16)mgresultdealer_ScoreSprs[16] == 0) {
            espDispOff(mgresultdealer_ScoreSprs[19]);
        } else {
            espDispOn(mgresultdealer_ScoreSprs[19]);
        }
    } else {
        espDispOn(mgresultdealer_ScoreSprs[18]);
        espDispOn(mgresultdealer_ScoreSprs[19]);
    }
    espDispOn(mgresultdealer_ScoreSprs[20]);
    espScaleSet(mgresultdealer_ScoreSprs[21], 1.0f, 0.0f);
    espScaleSet(mgresultdealer_ScoreSprs[22], 1.0f, 0.0f);
    espScaleSet(mgresultdealer_ScoreSprs[0], 1.0f, 0.0f);
    espScaleSet(mgresultdealer_ScoreSprs[7], 1.0f, 0.0f);
    espScaleSet(mgresultdealer_ScoreSprs[14], 1.0f, 0.0f);
    for (i = 0; i < 3; i++) {
        espScaleSet(mgresultdealer_ScoreSprs[i + 4], 1.0f, 0.0f);
        espScaleSet(mgresultdealer_ScoreSprs[i + 11], 1.0f, 0.0f);
        espScaleSet(mgresultdealer_ScoreSprs[i + 18], 1.0f, 0.0f);
    }
    mgresultdealer_ScoreFunc = mgresultdealer_ScorePopIn;
}

// Hide all the score digits
void mgresultdealer_ScoreDispOff(void) {
    s8 i;

    espDispOff(mgresultdealer_ScoreSprs[21]);
    espDispOff(mgresultdealer_ScoreSprs[22]);
    espDispOff(mgresultdealer_ScoreSprs[0]);
    espDispOff(mgresultdealer_ScoreSprs[7]);
    espDispOff(mgresultdealer_ScoreSprs[14]);
    for (i = 0; i < 3; i++) {
        espDispOff(mgresultdealer_ScoreSprs[i + 4]);
        espDispOff(mgresultdealer_ScoreSprs[i + 11]);
        espDispOff(mgresultdealer_ScoreSprs[i + 18]);
    }
}

// Return whether the score sequence is over
s8 mgresultdealer_ScoreDoneCheck(void) {
    return mgresultdealer_ScoreDoneF;
}

// Grow the score digits into view
void mgresultdealer_ScorePopIn(void) {
    f32 s;
    s32 t;
    s32 i;

    s = 0.0f;
    for (t = 0; t < 10; t++) {
        espScaleSet(mgresultdealer_ScoreSprs[21], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[22], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[0], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[7], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[14], 1.0f, s);
        for (i = 0; i < 3; i++) {
            espScaleSet(mgresultdealer_ScoreSprs[i + 4], 1.0f, s);
            espScaleSet(mgresultdealer_ScoreSprs[i + 11], 1.0f, s);
            espScaleSet(mgresultdealer_ScoreSprs[i + 18], 1.0f, s);
        }
        s = sindf(t * 9.0f) * 1.1f;
        HuPrcVSleep();
    }
    espScaleSet(mgresultdealer_ScoreSprs[21], 1.0f, 1.0f);
    espScaleSet(mgresultdealer_ScoreSprs[22], 1.0f, 1.0f);
    espScaleSet(mgresultdealer_ScoreSprs[0], 1.0f, 1.0f);
    espScaleSet(mgresultdealer_ScoreSprs[7], 1.0f, 1.0f);
    espScaleSet(mgresultdealer_ScoreSprs[14], 1.0f, 1.0f);
    for (i = 0; i < 3; i++) {
        espScaleSet(mgresultdealer_ScoreSprs[i + 4], 1.0f, 1.0f);
        espScaleSet(mgresultdealer_ScoreSprs[i + 11], 1.0f, 1.0f);
        espScaleSet(mgresultdealer_ScoreSprs[i + 18], 1.0f, 1.0f);
    }
    mgresultdealer_ScoreShownF = 1;
    mgresultdealer_ScoreFunc = mgresultdealer_ScoreCountWait;
}

// Shrink the score digits away and hide them
void mgresultdealer_ScorePopOut(void) {
    f32 s;
    s32 t;
    s32 i;

    s = 1.0f;
    for (t = 0; t < 5; t++) {
        espScaleSet(mgresultdealer_ScoreSprs[21], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[22], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[0], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[7], 1.0f, s);
        espScaleSet(mgresultdealer_ScoreSprs[14], 1.0f, s);
        for (i = 0; i < 3; i++) {
            espScaleSet(mgresultdealer_ScoreSprs[i + 4], 1.0f, s);
            espScaleSet(mgresultdealer_ScoreSprs[i + 11], 1.0f, s);
            espScaleSet(mgresultdealer_ScoreSprs[i + 18], 1.0f, s);
        }
        s = cosdf(t * 18.0f);
        HuPrcVSleep();
    }
    mgresultdealer_ScoreDispOff();
    mgresultdealer_ScoreCountedF = 1;
    mgresultdealer_ScoreFunc = mgresultdealer_ScoreCountWait;
}
