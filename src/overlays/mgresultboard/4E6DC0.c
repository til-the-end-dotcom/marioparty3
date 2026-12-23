#include "common.h"
#include "../ovl_80_shared_board/105D50.h"
#include "mgResultBoard.h"

extern MgResultRank mgResultBoard_OldRanking[4];
extern MgResultRank mgResultBoard_Ranking[4];
extern s8 mgResultBoard_ExitF;

void espTPLvlSet(u16, u8);
void espAttrSet(u16, u16);
void espColorSet(u16, u8, u8, u8);
void mgResultBoard_DimDraw(Gfx **, s32, s32);
void mgResultBoard_CoinIconProc(void);
void mgResultBoard_FaceProc(void);
void mgResultBoard_DigitProc(void);
void mgResultBoard_PlaceProc(void);
void mgResultBoard_StarIconProc(void);
void mgResultBoard_SceneStart(void);
void mgResultBoard_ResultsUpdate(omObjData *);
void mgResultBoard_CameraInit(void);
void mgResultBoard_ExitCheck(omObjData *);
void mgResultBoard_BackInit(void);
void mgResultBoard_FrameSpriteCreate(void);
void mgResultBoard_RankingMake(void);
void MBBackDataInit(u32);
void MBBackCreate(s32, s32);
void mgResultBoard_DimCreate(void);
extern const s32 mgResultBoard_BackList[];
void MBBackClose(void);
void MBBackKill(void);
s32 mgResultBoard_RowSpin(s8);
s32 mgResultBoard_RowShow(s8);
s32 mgResultBoard_PlaceShow(s32, s32);
s32 mgResultBoard_CoinGainShow(s32, s16);
s32 mgResultBoard_CoinTotalShow(s8, s16);
void mgResultBoard_RowDim(s32);
void mgResultBoard_RowLight(s32);
void mgResultBoard_CountSoundStart(s32);
void mgResultBoard_CountSoundStop(void);
s32 mgResultBoard_CoinGainTurn(s32, s8, s16);

typedef struct Unk {
    s32 unk_00;
} Unk;

extern Unk mgResultBoard_DigitObj; // unknown size
extern u32 mgResultBoard_State;
extern f32 mgResultBoard_Speed;
extern s32 mgResultBoard_StartF;
extern s32 mgResultBoard_Timer;
extern s8 mgResultBoard_Counter;
s32 mgResultBoard_PlaceTurn(omObjData *, s8, s8); /* extern */
extern omObjData *mgResultBoard_PlaceObj;

// updates mg star coins on results scene load
// Set up the views, add up the coins won and start the scene.
void mgResultBoard_OverlayMain(void) {
    omObjData *obj;
    s32 minigameType;
    s8 i;

    omInitObjMan(0x1E, 0x1E);
    omCameraInitMulti(2);
    for (i = 0; i < 2; i++) {
        ScissorSet(i, 0.0f, 0.0f, 320.0f, 240.0f);
        ViewportSet(i, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        Hu3DCamSetPerspective(i, 30.0f, 80.0f, 8000.0f);
    }

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 2;
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    minigameType = D_800A6D44_main[GwSystem.minigame_index - 1].minigameType;

    if (minigameType < MINIGAME_ITEM) {
        if (minigameType >= MINIGAME_4P) {
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                u16 newMgStarCoins = GwPlayer[i].gameCoin + GwPlayer[i].bonusCoin + GwPlayer[i].gamePrize;
                GwPlayer[i].gamePrize = newMgStarCoins;
            }
        }
    }

    mgResultBoard_RankingMake();
    omAddPrcObj(mgResultBoard_SceneStart, 0x1001, 0x2000, 0);
    omAddObj(0, 0, 0, -1, mgResultBoard_ResultsUpdate);
    omAddObj(0, 0, 0, -1, mgResultBoard_ExitCheck);
    mgResultBoard_BackInit();
    mgResultBoard_FrameSpriteCreate();
    mgResultBoard_CameraInit();
}

// Process: start the model processes and fill in the rows.
void mgResultBoard_SceneStart(void) {
    mgResultBoard_StartF = 0;
    HuPrcSleep(2);
    omAddPrcObj(mgResultBoard_PlaceProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBoard_FaceProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBoard_CoinIconProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBoard_StarIconProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBoard_DigitProc, 0x1001, 0x2000, 0);
    HuPrcVSleep();
    mgResultBoard_RowShow(0);
    mgResultBoard_RowShow(1);
    mgResultBoard_RowShow(2);
    mgResultBoard_RowShow(3);
    mgResultBoard_StartF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// main state machine behind scoreboard and how it animates
// Count the coins, add them to the totals and reorder the rows.
void mgResultBoard_ResultsUpdate(omObjData *arg0) {
    MgResultRank *temp_v0_13;
    s32 coinTotal;
    s32 currentCoin;
    s16 changed;
    s32 temp_v0;
    s8 changes;
    u16 buttonPressed;
    u16 cpuCount;
    s32 arrived;
    s32 turningNum;
    u32 state;
    s32 var_v1_3;
    MgResultRank *temp_a0_5;
    s8 i;
    s8 playerIdx;

    turningNum = 0;
    state = mgResultBoard_State;
    arrived = 0;

    switch (state) {
        case 0:
            HuAudSeqPlay(0x14);
            mgResultBoard_Timer = 0;
            state++;
            break;
        case 1:
            if (mgResultBoard_StartF == 1) {
                WipeCreateIn(0xFF, 0x10);
                state++;
            }
            break;
        case 2:
            mgResultBoard_Timer++;
            if (mgResultBoard_Timer >= 0x14) {
                mgResultBoard_Counter = 0;
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 3:
            mgResultBoard_Timer++;
            if (mgResultBoard_Timer >= ((s32)(40.0f / mgResultBoard_Speed) + (s32)(15.0f / mgResultBoard_Speed))) {
                mgResultBoard_Timer = 0;
                mgResultBoard_Counter = 0;
                state++;
            }
            break;
        case 4:
            mgResultBoard_Counter = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                coinTotal = GwPlayer[mgResultBoard_Ranking[i].playerNo].bonusCoin;
                coinTotal += GwPlayer[mgResultBoard_Ranking[i].playerNo].gameCoin;
                if (coinTotal <= 0) {
                    mgResultBoard_Counter++;
                }
            }

            if (mgResultBoard_Counter >= 4) {
                mgResultBoard_Timer = 0;
                state = 0x10;
            } else {
                mgResultBoard_Counter = 0;
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 5:
            arrived = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                playerIdx = mgResultBoard_Ranking[i].playerNo;
                coinTotal = GwPlayer[playerIdx].gameCoin;
                coinTotal += GwPlayer[playerIdx].bonusCoin;
                if (coinTotal > 0) {
                    turningNum++;
                    arrived = mgResultBoard_CoinGainShow(i, ((((rand8()) << 8) | (rand8())) % 1000));
                    mgResultBoard_RowLight(i);
                } else {
                    mgResultBoard_RowDim(i);
                }
            }

            if (arrived == 1) {
                if (++mgResultBoard_Timer >= 2) {
                    mgResultBoard_Timer = 0;
                    state++;
                }
            }
            break;
        case 6:
            arrived = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                coinTotal = GwPlayer[mgResultBoard_Ranking[i].playerNo].gameCoin;
                coinTotal += GwPlayer[mgResultBoard_Ranking[i].playerNo].bonusCoin;
                if (coinTotal > 0) {
                    arrived = mgResultBoard_CoinGainShow(i, coinTotal);
                    mgResultBoard_RowLight(i);
                    turningNum++;
                } else {
                    mgResultBoard_RowDim(i);
                }
            }

            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                coinTotal = GwPlayer[mgResultBoard_Ranking[i].playerNo].bonusCoin;
                if (coinTotal >= 10) {
                    mgResultBoard_PlaceShow(i, 4);
                    turningNum++;
                }
            }
            if (arrived == 1) {
                mgResultBoard_Timer = 0;
                state++;
            }

            break;
        case 7:
            mgResultBoard_Timer++;
            if (!(mgResultBoard_Timer < ((s32)(40.0f / mgResultBoard_Speed) + (s32)(15.0f / mgResultBoard_Speed)))) {
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 8:
            arrived = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                coinTotal = GwPlayer[mgResultBoard_Ranking[i].playerNo].gameCoin;
                coinTotal += GwPlayer[mgResultBoard_Ranking[i].playerNo].bonusCoin;
                if (coinTotal > 0) {
                    turningNum++;
                    arrived = mgResultBoard_CoinTotalShow(i, ((((rand8()) << 8) | (rand8())) % 1000));
                    mgResultBoard_RowLight(i);

                } else {
                    mgResultBoard_RowDim(i);
                }
            }

            if (arrived == 1) {
                mgResultBoard_Timer++;
                if (mgResultBoard_Timer >= 2) {
                    mgResultBoard_Timer = 0;
                    state++;
                }
                break;
            }
            break;
        case 9:
            arrived = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                currentCoin = GwPlayer[mgResultBoard_Ranking[i].playerNo].coin;
                coinTotal = GwPlayer[mgResultBoard_Ranking[i].playerNo].gameCoin;
                if ((coinTotal += GwPlayer[mgResultBoard_Ranking[i].playerNo].bonusCoin) > 0) {
                    arrived = mgResultBoard_CoinTotalShow(i, currentCoin + coinTotal);
                    mgResultBoard_RowLight(i);
                    turningNum++;
                } else {
                    mgResultBoard_RowDim(i);
                }
            }

            if (arrived == 1) {
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 10:
            mgResultBoard_Timer++;
            if (!(mgResultBoard_Timer < ((s32)(40.0f / mgResultBoard_Speed) + (s32)(15.0f / mgResultBoard_Speed)))) {
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 11:
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                mgResultBoard_OldRanking[i] = mgResultBoard_Ranking[i];
                playerIdx = mgResultBoard_Ranking[i].playerNo;
                currentCoin = GwPlayer[playerIdx].coin;
                coinTotal = GwPlayer[playerIdx].gameCoin;
                coinTotal += GwPlayer[playerIdx].bonusCoin;

                if (currentCoin + coinTotal < 0x3E8) {
                    GwPlayer[playerIdx].coin = currentCoin + coinTotal;
                } else {
                    GwPlayer[playerIdx].coin = 0x3E7;
                }
                GwPlayer[playerIdx].gameCoin = 0;
                GwPlayer[playerIdx].bonusCoin = 0;
            }
            state++;
            mgResultBoard_RankingMake();
            break;
        case 12:
            mgResultBoard_Counter = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                changes = 0;
                if (mgResultBoard_Ranking[i].place != mgResultBoard_OldRanking[i].place) {
                    mgResultBoard_Counter++;
                    changes = 1;
                }

                if (mgResultBoard_Ranking[i].playerNo != mgResultBoard_OldRanking[i].playerNo) {
                    mgResultBoard_Counter++;
                    changes++;
                }

                if (mgResultBoard_OldRanking[i].bonusCoin >= 10) {
                    mgResultBoard_Counter++;
                    changes++;
                }

                if (changes > 0) {
                    playerIdx = mgResultBoard_Ranking[i].playerNo; //??? why does this help so much
                    if (GwPlayer[playerIdx].stat & 1) {
                        continue;
                    } else {
                        omVibrate(playerIdx, 5, 0, 5);
                    }
                }
            }

            if (mgResultBoard_Counter == 0) {
                mgResultBoard_Timer = 0;
                state = 0xF;
            } else {
                mgResultBoard_Counter = 0;
                state++;
            }
            break;
        case 13:
            arrived = 0;
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                changed = mgResultBoard_Ranking[i].place != mgResultBoard_OldRanking[i].place;
                if (mgResultBoard_Ranking[i].playerNo != mgResultBoard_OldRanking[i].playerNo) {
                    changed = 1;
                }
                if (mgResultBoard_OldRanking[i].bonusCoin >= 10) {
                    changed = 1;
                }
                if (changed == 1) {
                    arrived = mgResultBoard_RowSpin(i);
                    mgResultBoard_RowLight(i);
                    turningNum += 1;
                } else {
                    mgResultBoard_RowDim(i);
                }
            }

            if (arrived == 1) {
                mgResultBoard_Counter += 1;
            }
            if (mgResultBoard_Counter >= 2) {
                mgResultBoard_Counter = 0;
                state++;
            }
            break;
        case 14:
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                changed = mgResultBoard_Ranking[i].place != mgResultBoard_OldRanking[i].place;
                if (mgResultBoard_Ranking[i].playerNo != mgResultBoard_OldRanking[i].playerNo) {
                    changed = 1;
                }
                if (mgResultBoard_OldRanking[i].bonusCoin >= 10) {
                    changed = 1;
                }
                if (changed == 1) {
                    arrived = mgResultBoard_RowShow(i);
                    mgResultBoard_RowLight(i);
                    turningNum++;
                }
            }

            if (arrived == 1) {
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 15:
            mgResultBoard_Timer++;
            if (mgResultBoard_Timer >= 30) {
                for (i = 0; i < MB_MAX_PLAYERS; i++) {
                    mgResultBoard_RowLight(i);
                }
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 16:
            mgResultBoard_Timer++;
            if (mgResultBoard_Timer >= 40) {
                mgResultBoard_Timer = 0;
                state++;
            }
            break;
        case 17:
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                MBPlayerCoinAdd(i, 0);
            }
            WipeCreateOut(0, 0x14);
            HuAudSeqFadeOut(0x1E);
            state++;
            break;
        case 18:
            if (WipeStatGet() == 0) {
                GMesGlyphKill();
                MBBackKill();
                MBBackClose();
                omOvlReturnEx(1);
            }
            break;
    }

    if (turningNum > 0) {
        mgResultBoard_CountSoundStart(turningNum);
    } else {
        mgResultBoard_CountSoundStop();
    }

    mgResultBoard_State = state;
    buttonPressed = 0;
    cpuCount = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            buttonPressed |= D_800CDA7C_main[GwPlayer[i].pad];
        } else {
            cpuCount++;
        }
    }

    mgResultBoard_Speed = ((buttonPressed & 0x8000) || (cpuCount >= 4)) ? 4.0f : 1.0f;
}

s32 mgResultBoard_FaceTurn(s32, s32, s8, s8); /* extern */
s32 mgResultBoard_StarTurn(s32, s32, s16);    /* extern */
s32 mgResultBoard_CoinTurn(s32, s32, s16);    /* extern */
extern s32 mgResultBoard_FaceObj;

// Turn every part of a row, with random values until it has arrived.
s32 mgResultBoard_RowSpin(s8 row) {
    u16 random;
    s32 arrived;

    random = rand16();
    arrived = 0;

    if (mgResultBoard_PlaceTurn(mgResultBoard_PlaceObj, row, random & 3) == 1) {
        arrived = 1;
        random = rand16();
    }
    if (mgResultBoard_FaceTurn(mgResultBoard_FaceObj, row, mgResultBoard_Ranking[random & 3].character, ((random / 8) % 3)) == 1) {
        random = rand16();
    }
    if (mgResultBoard_StarTurn(mgResultBoard_DigitObj.unk_00, row, ((random) % 100)) == 1) {
        random = rand16();
    }
    if (mgResultBoard_CoinTurn(mgResultBoard_DigitObj.unk_00, row, ((random) % 1000)) == 1) {
        rand8();
        rand8();
    }
    return arrived;
}

// Turn every part of a row to the player's current values.
s32 mgResultBoard_RowShow(s8 row) {
    s32 arrived;

    arrived = mgResultBoard_PlaceTurn(mgResultBoard_PlaceObj, row, mgResultBoard_Ranking[row].place) == 1;
    mgResultBoard_FaceTurn(mgResultBoard_FaceObj, row, mgResultBoard_Ranking[row].character, mgResultBoard_Ranking[row].expression);
    mgResultBoard_StarTurn(mgResultBoard_DigitObj.unk_00, row, mgResultBoard_Ranking[row].star);
    mgResultBoard_CoinTurn(mgResultBoard_DigitObj.unk_00, row, mgResultBoard_Ranking[row].coin);
    return arrived;
}

// Turn a row's place to a value.
s32 mgResultBoard_PlaceShow(s32 arg0, s32 arg1) {
    if (mgResultBoard_PlaceTurn(mgResultBoard_PlaceObj, arg0, arg1) ^ 1) {
        return 0;
    } else {
        return 1;
    }
}

// Turn a row's coin number to an amount won (other digit colour).
s32 mgResultBoard_CoinGainShow(s32 arg0, s16 arg1) {
    return mgResultBoard_CoinGainTurn(mgResultBoard_DigitObj.unk_00, arg0, arg1);
}

// Turn a row's coin number to a total.
s32 mgResultBoard_CoinTotalShow(s8 arg0, s16 arg1) {
    return mgResultBoard_CoinTurn(mgResultBoard_DigitObj.unk_00, arg0, arg1);
}

// Set the four cameras.
void mgResultBoard_CameraInit(void) {
    f32 fov = 30.0f;
    s8 i;

    CZoom = 1652.7628f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 26.4f;
    Center.z = -1050.0f;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        CRotM[i] = CRot;
        CenterM[i] = Center;
        CZoomM[i] = CZoom;
        Hu3DCamSetPerspective(i, fov, 80.0f, 8000.0f);
    }
}

// Leave early if asked to quit.
void mgResultBoard_ExitCheck(omObjData *arg0) {
    if (D_800D530C_main == 1) {
        if (mgResultBoard_ExitF == 0) {
            WipeCreateOut(0, 0x14);
            mgResultBoard_ExitF = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(30);
            GMesGlyphKill();
            MBBackKill();
            MBBackClose();
            omOvlReturnEx(1);
        }
    }
}

// Show the background of the current board and darken it.
void mgResultBoard_BackInit(void) {
    GW_SYSTEM *system = &GwSystem;

    MBBackDataInit((u32)hvq_data_ROM_START);

    if (!(system->playMode & 2)) {
        MBBackCreate(mgResultBoard_BackList[system->current_board_index], 0);
    } else {
        MBBackCreate(0x17, 0);
    }
    mgResultBoard_DimCreate();
}

// Add the layer that darkens the background.
void mgResultBoard_DimCreate(void) {
    Hu3DModelCameraSet(Hu3DHookFuncCreate(0, mgResultBoard_DimDraw, 2), 1);
}

// Draw a half-transparent black rectangle over the screen.
void mgResultBoard_DimDraw(Gfx **dl, s32 arg1, s32 arg2) {
    Gfx *gfx = *dl;

    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_SHADING_SMOOTH | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 0, 0, 0, 127);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetFillColor(gfx++, 0x10001);
    gDPFillRectangle(gfx++, 0, 0, 319, 239);
    *dl = gfx;
}

// Create the two background sprites.
void mgResultBoard_FrameSpriteCreate(void) {
    u16 sprite;

    sprite = InitEspriteSlot(espFileLoad(0x18000A), 0, 0);
    espPosSet(sprite, 0xA0, 0x20);
    espAttrSet(sprite, 0x1000);
    espTPLvlSet(sprite, 0xFF);
    espColorSet(sprite, 0xFF, 0xFF, 0xFF);
    espPosSet(InitEspriteSlot(espFileLoad(0x180009), 0, 0), 0xA0, 0x20);
}

extern const u8 mgResultBoard_PlaceExpression[];

// Sort the players by stars and coins and work out places.
void mgResultBoard_RankingMake(void) {
    s32 rank[4];
    s32 score[2];
    MgResultRank swap;
    s32 i;
    s32 j;
    s32 n;
    s32 place;
    s32 count;

    for (i = 0; i < 4; i++) {
        mgResultBoard_Ranking[i].playerNo = i;
        mgResultBoard_Ranking[i].place = 0;
        mgResultBoard_Ranking[i].expression = 0;
        mgResultBoard_Ranking[i].character = GwPlayer[i].chr;
        mgResultBoard_Ranking[i].star = GwPlayer[i].star;
        mgResultBoard_Ranking[i].coin = GwPlayer[i].coin;
        mgResultBoard_Ranking[i].gameCoin = GwPlayer[i].gameCoin;
        mgResultBoard_Ranking[i].gameCoin += GwPlayer[i].bonusCoin;
        mgResultBoard_Ranking[i].bonusCoin = GwPlayer[i].bonusCoin;
    }
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            score[0] = mgResultBoard_Ranking[i].star * 1000 + mgResultBoard_Ranking[i].coin;
            score[1] = mgResultBoard_Ranking[j].star * 1000 + mgResultBoard_Ranking[j].coin;
            if (score[0] < score[1]) {
                swap = mgResultBoard_Ranking[i];
                mgResultBoard_Ranking[i] = mgResultBoard_Ranking[j];
                mgResultBoard_Ranking[j] = swap;
            } else if (score[0] == score[1] && mgResultBoard_Ranking[i].playerNo > mgResultBoard_Ranking[j].playerNo) {
                swap = mgResultBoard_Ranking[i];
                mgResultBoard_Ranking[i] = mgResultBoard_Ranking[j];
                mgResultBoard_Ranking[j] = swap;
            }
        }
    }
    n = 0;
    mgResultBoard_Ranking[0].place = 0;
    mgResultBoard_Ranking[0].expression = mgResultBoard_PlaceExpression[0];
    for (i = 1; i < 4; i++) {
        score[0] = mgResultBoard_Ranking[i - 1].star * 1000 + mgResultBoard_Ranking[i - 1].coin;
        score[1] = mgResultBoard_Ranking[i].star * 1000 + mgResultBoard_Ranking[i].coin;
        n += score[0] != score[1];
        mgResultBoard_Ranking[i].place = n;
    }
    place = 0;
    count = 0;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            if (j == mgResultBoard_Ranking[i].place) {
                count++;
                rank[i] = place;
            }
        }
        place += count;
        count = 0;
    }
    for (i = 0; i < 4; i++) {
        mgResultBoard_Ranking[i].place = rank[i];
        mgResultBoard_Ranking[i].expression = mgResultBoard_PlaceExpression[rank[i]];
    }
}

extern omObjData *mgResultBoard_StarIconObj;
extern omObjData *mgResultBoard_CoinIconObj;

// Set a row's models to the look used for a player who won nothing.
void mgResultBoard_RowDim(s32 i) {
    omObjData *obj;

    obj = mgResultBoard_PlaceObj;
    Hu3DModelCameraSet(obj->model[i + 1], 1);
    Hu3DModelCameraSet(obj->model[i + 5], 1);
    obj = (omObjData *)mgResultBoard_FaceObj;
    Hu3DModelCameraSet(obj->model[i + 1], 1);
    Hu3DModelCameraSet(obj->model[i + 5], 1);
    obj = mgResultBoard_StarIconObj;
    Hu3DModelCameraSet(obj->model[i + 1], 1);
    obj = mgResultBoard_CoinIconObj;
    Hu3DModelCameraSet(obj->model[i + 1], 1);
    obj = (omObjData *)mgResultBoard_DigitObj.unk_00;
    Hu3DModelCameraSet(obj->model[i * 2 + 1], 1);
    Hu3DModelCameraSet(obj->model[i * 2 + 2], 1);
    Hu3DModelCameraSet(obj->model[i * 2 + 21], 1);
    Hu3DModelCameraSet(obj->model[i * 2 + 22], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 9], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 10], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 11], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 29], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 30], 1);
    Hu3DModelCameraSet(obj->model[i * 3 + 31], 1);
}

// Set a row's models back to the normal look.
void mgResultBoard_RowLight(s32 i) {
    omObjData *obj;

    obj = mgResultBoard_PlaceObj;
    Hu3DModelCameraSet(obj->model[i + 1], 2);
    Hu3DModelCameraSet(obj->model[i + 5], 2);
    obj = (omObjData *)mgResultBoard_FaceObj;
    Hu3DModelCameraSet(obj->model[i + 1], 2);
    Hu3DModelCameraSet(obj->model[i + 5], 2);
    obj = mgResultBoard_StarIconObj;
    Hu3DModelCameraSet(obj->model[i + 1], 2);
    obj = mgResultBoard_CoinIconObj;
    Hu3DModelCameraSet(obj->model[i + 1], 2);
    obj = (omObjData *)mgResultBoard_DigitObj.unk_00;
    Hu3DModelCameraSet(obj->model[i * 2 + 1], 2);
    Hu3DModelCameraSet(obj->model[i * 2 + 2], 2);
    Hu3DModelCameraSet(obj->model[i * 2 + 21], 2);
    Hu3DModelCameraSet(obj->model[i * 2 + 22], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 9], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 10], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 11], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 29], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 30], 2);
    Hu3DModelCameraSet(obj->model[i * 3 + 31], 2);
}

extern s32 mgResultBoard_CountSoundOn;
extern s32 mgResultBoard_FastSoundOn;
extern s32 mgResultBoard_CountSoundTimer;
extern s16 mgResultBoard_CountSound;
extern s16 mgResultBoard_FastSound;

// Start the counting sound (a faster one when sped up).
void mgResultBoard_CountSoundStart(s32 arg0) {
    s32 *flag;

    if (arg0 > 0) {
        if (mgResultBoard_Speed == 4.0f) {
            flag = &mgResultBoard_CountSoundOn;
            if (*flag == 0) {
                mgResultBoard_CountSound = HuAudFXPlay(0x11E);
                *flag = 1;
            }
        } else {
            flag = &mgResultBoard_FastSoundOn;
            if (*flag == 0) {
                mgResultBoard_FastSound = HuAudFXPlay(0x11F);
                *flag = 1;
            }
        }
    }
    mgResultBoard_CountSoundTimer = 0x14;
}

// Stop the counting sound and play its ending.
void mgResultBoard_CountSoundStop(void) {
    s32 i;
    s32 *flag;

    if (mgResultBoard_Speed == 4.0f) {
        mgResultBoard_CountSoundTimer = 0;
    }
    if (mgResultBoard_CountSoundTimer > 0) {
        mgResultBoard_CountSoundTimer--;
    } else {
        for (i = 0; i < 3; i++) {
            flag = &(&mgResultBoard_CountSoundOn)[i];
            if (*flag == 1) {
                HuAudFXStop((&mgResultBoard_CountSound)[i]);
                *flag = 0;
                HuAudFXPlay(0x15F);
            }
        }
    }
}

const s32 mgResultBoard_BackList[] = { 4, 7, 10, 13, 16, 19 };

const u8 mgResultBoard_PlaceExpression[] = { 1, 0, 0, 2 };

const u32 mgResultBoard_FaceFrameList[] = { 0x00010203, 0x04050607, 0x08090A0B, 0x0C0D0E0F, 0x10111213, 0x14151617 };
