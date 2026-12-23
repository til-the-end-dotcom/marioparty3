#include "common.h"
#include "game/gamework_data.h"
#include "game/object.h"
#include "game/wipe.h"
#include "../ovl_80_shared_board/FA250.h"
#include "mgResultBattle.h"

extern const s32 mgResultBattle_BackTbl[];

extern MRBHookObj mgResultBattle_Carrier;

// Overlay entry: lists the players by group, then starts the scene. Leaves at once if
// bonusCoin is 3 for everyone.
void mgResultBattle_OverlayMain(void) {
    s16 noRankNum;
    s16 num;
    s16 i;
    s16 j;

    num = 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < MB_MAX_PLAYERS; j++) {
            if (i != GwPlayer[j].group) {
                continue;
            }
            mgResultBattle_PlaceOrder[num] = j;
            num++;

            if (num >= 4) {
                break;
            }
        }
        if (num >= 4) {
            break;
        }
    }
    HmfSprInit(0x78);
    omInitObjMan(0x1E, 0x1E);
    omCameraInitMulti(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 8000.0f);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);

    for (noRankNum = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].bonusCoin == 3) {
            noRankNum++;
        }
    }

    if (noRankNum >= 4) {
        GMesGlyphKill();
        MBBackKill();
        MBBackClose();
        omOvlReturnEx(1);
        return;
    }
    mgResultBattle_CalcPayout();
    omAddPrcObj(mgResultBattle_HudProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBattle_CarrierProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBattle_StandProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBattle_PlayerProc, 0x1001, 0x2000, 0);
    omAddPrcObj(mgResultBattle_CoinProc, 0x1001, 0x2000, 0);
    omAddObj(0, 0, 0, -1, mgResultBattle_UpdateSystem);
    omAddObj(0, 0, 0, -1, mgResultBattle_CheckExit);
    mgResultBattle_InitBack();
    mgResultBattle_InitCamera();
    WipeCreateIn(0xFF, 0x10);
}

// Runs the scene: starts the carrier, then adds the coins and leaves.
void mgResultBattle_UpdateSystem(omObjData *obj) {
    s32 step;
    s32 i;
    s32 total;
    s16 capped;

    step = mgResultBattle_State;
    switch (step) {
        case 0:
            HuAudSeqPlay(0x15);
            mgResultBattle_Timer = 0;
            step++;
            break;
        case 1:
            step++;
            break;
        case 2:
            if (mgResultBattle_Timer++ >= 6) {
                mgResultBattle_StartCarrier();
                mgResultBattle_Timer = 0;
                step++;
            }
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                total = GwPlayer[i].coin + GwPlayer[i].gameCoin;
                capped = 999;
                if (total < 1000) {
                    capped = total;
                }
                GwPlayer[i].coin = capped;
                MBPlayerCoinAdd(i, 0);
            }
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            step++;
            break;
        case 5:
            if (WipeStatGet() == 0) {
                GMesGlyphKill();
                MBBackKill();
                MBBackClose();
                omOvlReturnEx(1);
            }
            break;
    }
    mgResultBattle_State = step;
}

// Places the camera.
void mgResultBattle_InitCamera(void) {
    CZoom = 2300.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 390.0f;
    Center.z = -460.0f;
}

// Leaves early when omSysExitReq is 1.
void mgResultBattle_CheckExit(omObjData *obj) {
    if (omSysExitReq == 1) {
        if (mgResultBattle_ExitFadeF == 0) {
            WipeCreateOut(0, 0x14);
            mgResultBattle_ExitFadeF = 1;
            return;
        }
        if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(0x1E);
            HuAudFXFadeOutAll(0x1E);
            GMesGlyphKill();
            MBBackKill();
            MBBackClose();
            omOvlReturnEx(1);
        }
    }
}

// Loads the background of the current board.
void mgResultBattle_InitBack(void) {
    GW_SYSTEM *system = &GwSystem;

    MBBackDataInit((u32)hvq_data_ROM_START);

    if (!(system->playMode & 2)) {
        MBBackCreate(mgResultBattle_BackTbl[system->current_board_index], 0);
    } else {
        MBBackCreate(0x17, 0);
    }
    mgResultBattle_InitBackShade();
}

// Registers the background shade.
void mgResultBattle_InitBackShade(void) {
    Hu3DHookFuncCreate(0, mgResultBattle_DrawBackShade, 0);
}

// Darkens the whole screen behind the models.
void mgResultBattle_DrawBackShade(Gfx **dl, s32 arg1, s32 arg2) {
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

// Works out each share of the pot and the leftover, and sorts the players by rank.
void mgResultBattle_CalcPayout(void) {
    s32 byPlace[4];
    s32 placeOf[4];
    s8 placeCount[4];
    s32 i;
    s32 r;
    s32 num;
    s32 sum;
    s32 tieKind;
    s32 total;
    s32 player;
    s8 divF;

    for (i = 0, r = 0; i < 4; i++) {
        r += GwPlayer[i].bonusCoin >= 3;
    }
    if (r >= 4) {
        mgResultBattle_Leftover = 0;
        for (i = 0; i < 4; i++) {
            GwPlayer[i].gameCoin = 0;
            GwPlayer[i].coin += GwPlayer[i].checkCoin;
        }
        return;
    }
    sum = 0;
    num = 0;
    for (r = 0; r < 4; r++) {
        for (i = 0; i < 4; i++) {
            if (r == GwPlayer[i].bonusCoin) {
                num++;
                placeOf[i] = sum;
            }
        }
        sum += num;
        num = 0;
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].bonusCoin = placeOf[i];
    }
    for (i = 0; i < 4; i++) {
        placeCount[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        placeCount[GwPlayer[i].bonusCoin]++;
    }
    tieKind = 0;
    if (placeCount[0] == 1 && placeCount[1] == 1 && placeCount[2] == 1 && placeCount[3] == 1) {
        tieKind = 0;
    } else if (placeCount[0] == 2 && placeCount[2] == 2) {
        tieKind = 2;
    } else if (placeCount[0] == 2) {
        tieKind = 1;
    } else if (placeCount[0] == 3) {
        tieKind = 3;
    } else if (placeCount[1] == 2) {
        tieKind = 4;
    } else if (placeCount[1] == 3) {
        tieKind = 5;
    } else if (placeCount[2] == 2) {
        tieKind = 6;
    } else if (placeCount[0] == 4) {
        tieKind = 7;
    }
    total = 0;
    divF = mgResultBattle_ShareDivF[tieKind];
    for (i = 0; i < 4; i++) {
        if (divF == 0) {
            GwPlayer[i].gameCoin = mbBattleCoinNum * mgResultBattle_ShareTbl[tieKind][GwPlayer[i].bonusCoin];
        } else if (mgResultBattle_ShareTbl[tieKind][GwPlayer[i].bonusCoin] != 0.0f) {
            GwPlayer[i].gameCoin = mbBattleCoinNum / mgResultBattle_ShareTbl[tieKind][GwPlayer[i].bonusCoin];
        } else {
            GwPlayer[i].gameCoin = 0;
        }
        total += GwPlayer[i].gameCoin;
    }
    mgResultBattle_Leftover = mbBattleCoinNum - total;
    switch (tieKind) {
        case 4:
            if (mgResultBattle_Leftover == 2) {
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].bonusCoin == 1) {
                        GwPlayer[i].gameCoin += 1;
                    }
                }
                mgResultBattle_Leftover = 0;
            }
            break;
        case 5:
            if (mgResultBattle_Leftover == 3) {
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].bonusCoin == 1) {
                        GwPlayer[i].gameCoin += 1;
                    }
                }
                mgResultBattle_Leftover = 0;
            }
            break;
        case 6:
            if (mgResultBattle_Leftover == 2) {
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].bonusCoin == 0) {
                        GwPlayer[i].gameCoin += 2;
                        break;
                    }
                }
                mgResultBattle_Leftover = 0;
            }
            break;
    }
    num = 0;
    for (i = 0; i < 4; i++) {
        for (r = 0; r < 4; r++) {
            player = (s8)mgResultBattle_PlaceOrder[r];
            if (i == GwPlayer[player].bonusCoin) {
                byPlace[num++] = player;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        mgResultBattle_PlaceOrder[i] = byPlace[i];
    }
}

extern Vec mgResultBattle_PlacePos[4];

// Creates the four player models and runs their states.
void mgResultBattle_PlayerProc(void) {
    omObjData *obj;
    s32 i;
    s32 chr;

    for (i = 0; i < 4; i++) {
        obj = omAddObj(0x14, 4, 8, -1, NULL);
        mgResultBattle_PlayerObj[i].obj = obj;
        chr = GwPlayer[(s8)mgResultBattle_PlaceOrder[i]].chr;
        obj->model[1] = ModelRead3(CharModelFileTbl[chr][0] | CharModelFileTbl[chr][1], 0x2B9);
        Hu3DMotionAttrChange(obj->model[1], 2, 2);
        obj->model[2] = ModelRead3(9, 0x2B9);
        Hu3DModelPosSet(obj->model[2], 0.0f, -5.0f, 0.0f);
        MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
        MotionRead(obj, 1, HuCharDataIdGet(chr, 0x2F));
        MotionRead(obj, 2, HuCharDataIdGet(chr, 0x36));
        MotionRead(obj, 3, HuCharDataIdGet(chr, 0x25));
        Hu3DMotionCopy(obj->model[1], obj->motion[0]);
        Hu3DMotionAttrChange(obj->model[1], 2, 2);
        Hu3DModelPosSet(obj->model[1], mgResultBattle_PlacePos[i].x, mgResultBattle_PlacePos[i].y, mgResultBattle_PlacePos[i].z);
        Hu3DModelPosSet(obj->model[2], mgResultBattle_PlacePos[i].x, mgResultBattle_PlacePos[i].y, mgResultBattle_PlacePos[i].z);
        obj->trans.x = 0.0f;
        obj->trans.y = 0.0f;
        obj->trans.z = 0.0f;
        Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
        omPrcSetDestructor(0, mgResultBattle_PlayerDestroy);
        mgResultBattle_PlayerObj[i].func = mgResultBattle_PlayerIdle;
    }
    while (1) {
        for (i = 0; i < 4; i++) {
            mgResultBattle_PlayerObj[i].func(obj);
            HuPrcVSleep();
        }
    }
}

// Empty destructor.
void mgResultBattle_PlayerDestroy(void) {
}

// Empty state.
void mgResultBattle_PlayerIdle(void) {
}

// Plays the happy or sad motion for each player.
void mgResultBattle_StartPlayerReactions(void) {
    s16 coins;
    omObjData *obj;
    s32 i;
    s32 motion;
    s32 player;

    for (i = 0; i < 4; i++) {
        obj = mgResultBattle_PlayerObj[i].obj;
        player = (s8)mgResultBattle_PlaceOrder[i];
        coins = GwPlayer[player].gameCoin;
        motion = 1;
        if (coins > 0) {
            CharFXPlayPlayer(0x274, player);
        } else {
            motion = 2;
        }
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[motion]].motionNo, 0, 20, 0);
    }
    mgResultBattle_PlayerState = mgResultBattle_UpdatePlayerWaitEnd;
}

// Waits for the motion, then for A or 40 frames, and ends the scene.
void mgResultBattle_UpdatePlayerWaitEnd(omObjData *obj) {
    s32 pressed;
    s32 t;
    s32 i;

    HuPrcSleep(5);
    while (!(Hu3DMotionShiftTimeGet(obj->model[1]) < 0.0f)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        if (Hu3DMotionData[HmfModelData[obj->model[1]].motionNo].unk02 <= HmfModelData[obj->model[1]].motionTime) {
            pressed = 0;
            for (t = 0; t < 40; t++) {
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].stat & 1) && (HuPadBtnDown[GwPlayer[i].pad] & 0x8000)) {
                        pressed = 1;
                        break;
                    }
                }
                if (pressed == 1) {
                    break;
                }
                HuPrcVSleep();
            }
            mgResultBattle_State = 4;
            break;
        }
        HuPrcVSleep();
    }
    mgResultBattle_PlayerState = mgResultBattle_PlayerIdle;
}

const s32 mgResultBattle_BackTbl[] = { 4, 7, 10, 13, 16, 19 };
const f32 mgResultBattle_ShareTbl[][4] = {
    { 0.7f, 0.3f, 0.0f, 0.0f },
    { 0.5f, 0.0f, 0.0f, 0.0f },
    { 0.5f, 0.0f, 0.0f, 0.0f },
    { 3.0f, 0.0f, 0.0f, 0.0f },
    { 0.6f, 0.2f, 0.0f, 0.0f },
    { 0.7f, 0.1f, 0.0f, 0.0f },
    { 0.7f, 0.3f, 0.0f, 0.0f },
    { 0.25f, 0.0f, 0.0f, 0.0f },
};
const s8 mgResultBattle_ShareDivF[] = { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 67, -106, 0, 0, 0, 0, 0, 0 };

// "item_hook" is used by 4F4980.c, but its bytes sit in this file's rodata.
const char mgResultBattle_HookName[] = "item_hook";
