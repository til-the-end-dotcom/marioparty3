#include "common.h"

extern s8 chancetime_machineReady;
extern s32 chancetime_reelSpinning;
extern s32 chancetime_tradeDone;
extern s32 chancetime_openingDone;
extern s8 chancetime_unusedFEC8;
extern s8 chancetime_unusedFEC9;
extern s32 chancetime_unusedFEC4;
extern void (*chancetime_tradeFunc)();
extern s32 chancetime_spinWaitFrames;
extern s32 chancetime_promptReelArg;

void chancetime_ReelPrompt();

void chancetime_UpdateReels(omObjData *);
void chancetime_TradeRun();
void chancetime_OpeningMessage();

extern s8 chancetime_promptReel;
void chancetime_ReelSpin(s8);
void chancetime_ReelSpinWait(void);

extern omObjData *chancetime_reelsObj;
extern u16 chancetime_slotCovers[];

extern s8 chancetime_machineFalling;
extern void (*chancetime_reelsFunc)();
void chancetime_MachineDrop(void);

typedef struct ChanceReel {
    /* 0x00 */ s8 state; // 0 idle, 1 stop asked, 2 stopping, 3 stopped, 4 spinning
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 pos;
    /* 0x0C */ f32 stopPos;
    /* 0x10 */ s16 shownItem;
    /* 0x12 */ s16 nextItem;
    /* 0x14 */ s16 faceAnim[3];
    /* 0x1A */ s8 count;
    /* 0x1B */ s8 item[13];
} ChanceReel; // sizeof 0x28
extern s32 chancetime_reelsStarted;
extern s32 chancetime_reelSoundOn[];
extern ChanceReel chancetime_reels[];
extern s32 chancetime_reelSounds[3];

typedef struct ChanceTimePos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 y;
} ChanceTimePos;
extern ChanceTimePos chancetime_machinePos;
extern f32 chancetime_machineHeight;
extern f32 chancetime_machineSpeed;
extern u16 chancetime_machineBaseSprite;
s32 chancetime_PairHopDoneCheck(void);

s32 MBWinComWaitGet(void);
void chancetime_PairRest(void);
void chancetime_PairTalk(void);
void chancetime_PairFaceCenter(void);
void chancetime_OpeningDone(void);
extern s32 chancetime_window;

extern const s32 chancetime_promptMes[];
s32 MBWinComWaitGet(void);
void chancetime_PairRest(void);
void chancetime_PairTalk(void);
void chancetime_ReelSpinStart(void);
extern s32 chancetime_window;

void chancetime_PairHopStart(void);
void chancetime_MachineWaitHop(void);
extern f32 chancetime_machineAnchor[];
extern s32 chancetime_impactSeen;

void chancetime_ShowReelBlock(s8);

void MBStatusDuelMapInit(s32, s32);
void MBStatusDuelPlayerSet(s32, s32);
void func_800F5F60_shared_board(void);
void func_800F5F7C_shared_board(void);
void func_800F7108_shared_board(void);
void chancetime_PlayerCheer(void);
void chancetime_PlayerNeutralReact(void);
void chancetime_PlayerSad(void);
void chancetime_TradeIdle(void);
void chancetime_Transfer(omObjData *);
void chancetime_AnnounceTrade(omObjData *);
extern s32 chancetime_panelsShown;
extern const Vec chancetime_blockPos[];
extern const s32 chancetime_charNameMes[];
extern const s32 chancetime_amountMes[];
extern const s32 chancetime_nothingMes[];
extern const s32 chancetime_notEnoughMes[];
extern const s32 chancetime_resultMes[];

typedef struct ChanceReelSpeed {
    /* 0x00 */ f32 accel;
    /* 0x04 */ f32 max;
} ChanceReelSpeed;

extern s8 chancetime_prizeResult;

typedef struct ChanceTimeSize {
    /* 0x00 */ s16 w;
    /* 0x02 */ s16 h;
} ChanceTimeSize;
extern char *chancetime_blockFaceNames[];
extern s16 chancetime_frameDrawModel;
extern s16 chancetime_frameAnim;
extern HuSprite *chancetime_frameSprite;
extern void *chancetime_frameImage;
extern void *chancetime_framePalette;
extern ChanceTimeSize chancetime_frameSize;
extern s16 chancetime_blockFaceAnims[][3];
extern s8 chancetime_turnTier;
void HmfAnimFlagSet(s16, s32, s32);
s16 espFileLoad(s32);
void chancetime_DrawMachineFrame(Gfx **, s32, s32);
void chancetime_ReelsDestroy(void);
void chancetime_InitReels(s8);
void chancetime_HideReelBlocks(void);
void chancetime_ReelsRun(omObjData *);

typedef struct ChancePrize {
    /* 0x00 */ s16 coin;
    /* 0x02 */ s16 star;
} ChancePrize;
typedef struct ChanceTrade {
    /* 0x00 */ f32 coin[2];
    /* 0x08 */ f32 star[2];
    /* 0x10 */ s32 player[2];
} ChanceTrade;
typedef struct ChanceFly {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
} ChanceFly;
extern const ChancePrize chancetime_prizeAmounts[];
extern ChanceFly chancetime_flyers[];
extern s16 chancetime_starShadows[];
extern s16 chancetime_coinSprites[];
extern s8 chancetime_playerOrder[];
extern s8 chancetime_reelResults[];
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
void espScaleSet(u16, f32, f32);
void HuParticleEmitterParamSet(s16, f32, f32, f32);
void HuParticleEmitterPosSet(s16, f32, f32, f32);
void HuParticleFlagSet(s16, s32, s32);

// Process: load the three spinning blocks and the machine around them.
void chancetime_ReelsProc(void) {
    omObjData *obj;
    void *data;
    HuSprite *sprite;
    s32 anim;
    s16 group;
    s8 i;

    chancetime_reelsObj = obj = omAddObj(20, 16, 0, -1, NULL);

    obj->model[1] = ModelRead3(0x1C0009, 0x229);
    data = DataRead(0x1C0002);
    chancetime_blockFaceAnims[0][0] =
        HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, chancetime_blockFaceNames[0]);
    HmfAnimFlagSet(chancetime_blockFaceAnims[0][0], 1, 1);
    HmfAnimBankSet(chancetime_blockFaceAnims[0][0], 0);
    HuMemMemoryFreePerm(data);
    for (i = 1; i < 3; i++) {
        chancetime_blockFaceAnims[0][i] = HmfAnimLink(HmfModelData[obj->model[1]].hmf, chancetime_blockFaceAnims[0][0],
                                                         0, chancetime_blockFaceNames[i]);
        HmfAnimFlagSet(chancetime_blockFaceAnims[0][i], 1, 1);
        HmfAnimBankSet(chancetime_blockFaceAnims[0][i], 0);
    }
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 0);
    Hu3DModelCameraSet(obj->model[1], 1);

    obj->model[2] = ModelRead3(0x1C0009, 0x229);
    for (i = 0; i < 3; i++) {
        chancetime_blockFaceAnims[1][i] = HmfAnimLink(HmfModelData[obj->model[2]].hmf, chancetime_blockFaceAnims[0][0],
                                                         0, chancetime_blockFaceNames[i]);
        HmfAnimFlagSet(chancetime_blockFaceAnims[1][i], 1, 1);
        HmfAnimBankSet(chancetime_blockFaceAnims[1][i], 0);
    }
    Hu3DModelRemakeStatic(obj->model[2]);
    Hu3DModelDynamicFree(obj->model[2]);
    Hu3DMotionAttrChange(obj->model[2], 2, 0);
    Hu3DModelCameraSet(obj->model[2], 1);

    obj->model[3] = ModelRead3(0x1C0009, 0x229);
    data = DataRead(0x1C0003);
    chancetime_blockFaceAnims[2][0] =
        HmfAnimCreate(HmfModelData[obj->model[3]].hmf, data, 0, chancetime_blockFaceNames[0]);
    HmfAnimFlagSet(chancetime_blockFaceAnims[2][0], 1, 1);
    HmfAnimBankSet(chancetime_blockFaceAnims[2][0], 0);
    HuMemMemoryFreePerm(data);
    for (i = 1; i < 3; i++) {
        chancetime_blockFaceAnims[2][i] = HmfAnimLink(HmfModelData[obj->model[3]].hmf, chancetime_blockFaceAnims[2][0],
                                                         0, chancetime_blockFaceNames[i]);
        HmfAnimFlagSet(chancetime_blockFaceAnims[2][i], 1, 1);
        HmfAnimBankSet(chancetime_blockFaceAnims[2][i], 0);
    }
    Hu3DModelRemakeStatic(obj->model[3]);
    Hu3DModelDynamicFree(obj->model[3]);
    Hu3DMotionAttrChange(obj->model[3], 2, 0);
    Hu3DModelCameraSet(obj->model[3], 1);

    chancetime_frameAnim = anim = espFileLoad(0x1C0000);
    group = HuSprGrpCreate(1, 0);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprResSet(group, 0, anim, 0);
    chancetime_frameSprite = sprite = HuSprGet(group, 0);
    chancetime_frameImage = sprite->unk_84->unk08;
    chancetime_framePalette = sprite->unk_84->unk0C;
    chancetime_frameSize.w = sprite->unk_84->unk14;
    chancetime_frameSize.h = sprite->unk_84->unk16;
    chancetime_frameDrawModel = Hu3DHookFuncCreate(0, chancetime_DrawMachineFrame, 2);
    Hu3DModelCameraSet(chancetime_frameDrawModel, 1);

    data = DataRead(0x1C0007);
    for (i = 0; i < 3; i++) {
        chancetime_slotCovers[i] = InitEspriteSlot(HuSprResRead(data), 0, 0);
        espDispOff(chancetime_slotCovers[i]);
    }
    HuMemMemoryFreePerm(data);
    anim = espFileLoad(0x1C0004);
    chancetime_machineBaseSprite = InitEspriteSlot(anim, 0, 0);
    espDispOff(chancetime_machineBaseSprite);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[1], -111.0f, 486.0f, -541.0f);
    Hu3DModelPosSet(obj->model[2], 119.0f, 486.0f, -541.0f);
    Hu3DModelPosSet(obj->model[3], 3.0f, 265.0f, -541.0f);
    chancetime_InitReels(chancetime_turnTier);
    chancetime_HideReelBlocks();
    omPrcSetDestructor(0, chancetime_ReelsDestroy);
    chancetime_reelsFunc = chancetime_ReelsRun;
    while (TRUE) {
        chancetime_reelsFunc(obj);
        HuPrcVSleep();
    }
}

// Update the spinning blocks.
void chancetime_ReelsRun(omObjData *obj) {
    chancetime_UpdateReels(obj);
}

// Drop the machine in with a bounce; the pair hops on impact.
void chancetime_MachineDrop(void) {
    Vec pos;
    Vec2f screen;

    chancetime_machineSpeed += 1.2f;
    chancetime_machineSpeed = chancetime_machineSpeed > 30.0f ? 30.0f : chancetime_machineSpeed;
    chancetime_machineHeight -= chancetime_machineSpeed;
    if (chancetime_machineHeight < 0.0f) {
        chancetime_machineSpeed *= -0.1f;
        chancetime_machineHeight = 0.0f;
        if (chancetime_impactSeen == 0) {
            chancetime_PairHopStart();
            chancetime_impactSeen = 1;
        }
        if (chancetime_machineSpeed >= -0.24000001f) {
            chancetime_impactSeen = 0;
            chancetime_reelsFunc = chancetime_MachineWaitHop;
            chancetime_machineHeight = 0.0f;
            return;
        }
    }
    pos.x = 0.0f;
    pos.y = chancetime_machineAnchor[0] + chancetime_machineHeight - 168.0f;
    pos.z = chancetime_machineAnchor[1];
    Hu3DCam3DToScreen(0, &pos, &screen);
    chancetime_machinePos.x = 74;
    chancetime_machinePos.y = (s32)(screen.y - 120.0f + 25.0f);
    espPosSet(chancetime_machineBaseSprite, 161, chancetime_machinePos.y + 46);
    espPosSet(chancetime_slotCovers[0], chancetime_machinePos.x + 51, chancetime_machinePos.y + 46);
    espPosSet(chancetime_slotCovers[1], chancetime_machinePos.x + 124, chancetime_machinePos.y + 46);
    espPosSet(chancetime_slotCovers[2], chancetime_machinePos.x + 87, chancetime_machinePos.y + 116);
}

// Hold the machine until the pair's hop is over.
void chancetime_MachineWaitHop(void) {
    chancetime_machinePos.x = 74;
    chancetime_machinePos.y = 25;
    espPosSet(chancetime_machineBaseSprite, 161, 71);
    espPosSet(chancetime_slotCovers[0], chancetime_machinePos.x + 51, chancetime_machinePos.y + 46);
    espPosSet(chancetime_slotCovers[1], chancetime_machinePos.x + 124, chancetime_machinePos.y + 46);
    espPosSet(chancetime_slotCovers[2], chancetime_machinePos.x + 87, chancetime_machinePos.y + 116);
    if (chancetime_PairHopDoneCheck() == 1) {
        chancetime_machineHeight = 600.0f;
        chancetime_machineSpeed = 0.0f;
        chancetime_machineFalling = 0;
        chancetime_machineReady = 1;
        chancetime_reelsFunc = chancetime_ReelsRun;
    }
}

// Do nothing.
void chancetime_ReelsDestroy(void) {
}

// Draw the machine's picture, clipped to the screen, as a set of thin strips.
void chancetime_DrawMachineFrame(Gfx **gfxPtr, s32 unused1, s32 unused2) {
    Gfx *gfx;
    s16 spanX[2];
    s16 spanY[2];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 screenX;
    s16 screenY;
    s16 drawW;
    s16 row;
    s16 rows;
    s16 drawn;

    w = chancetime_frameSize.w;
    h = chancetime_frameSize.h;
    x = chancetime_machinePos.x;
    y = chancetime_machinePos.y;
    if (x + w < 0 || x >= 320) {
        return;
    }
    if (y + h < 0 || y >= 240) {
        return;
    }

    spanX[0] = x >= 0 ? 0 : -x;
    spanX[1] = x + w <= 320 ? w : 320 - x;
    if (x < 0) {
        screenX = 0;
    } else if (x >= 319) {
        screenX = 319;
    } else {
        screenX = x;
    }
    drawW = spanX[1] - spanX[0];
    spanY[0] = y >= 0 ? 0 : -y;
    spanY[1] = y + h <= 240 ? h : 240 - y;
    if (y < 0) {
        screenY = 0;
    } else if (y >= 319) {
        screenY = 319;
    } else {
        screenY = y;
    }

    gfx = *gfxPtr;
    gDPPipeSync(gfx++);
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gSPClearGeometryMode(gfx++, G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR |
                                    G_LOD | G_SHADING_SMOOTH);
    gSPSetGeometryMode(gfx++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 255);
    gDPSetRenderMode(gfx++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    gDPSetCombineMode(gfx++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadTLUT_pal256(gfx++, chancetime_framePalette);

    rows = 4;
    drawn = 0;
    for (row = spanY[0]; row < spanY[1]; row += rows) {
        if (row + rows > spanY[1]) {
            rows = spanY[1] - row;
        }
        gDPLoadTextureTile(gfx++, chancetime_frameImage, G_IM_FMT_CI, G_IM_SIZ_8b, w, h, spanX[0], row, spanX[1] - 1,
                           row + rows - 1, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK,
                           G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, 0, drawW << 2, rows << 2);
        gSPTextureRectangle(gfx++, screenX << 2, (drawn + screenY) << 2, (drawW + screenX) << 2,
                            (drawn + rows + screenY) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        drawn += rows;
    }
    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 104, 52, 215, 163);
    *gfxPtr = gfx;
}

void HmfAnimFrameSet(s32, u8);
extern const s8 chancetime_prizeStrips[][13];
extern s16 chancetime_blockFaceAnims[][3];
extern s8 chancetime_playerOrder[];
extern s8 chancetime_reelResults[];

// Fill the two character reels and the prize reel for this turn tier.
void chancetime_InitReels(s8 tier) {
    s8 i;
    s8 j;
    s8 pos;

    chancetime_reelsStarted = 0;
    for (i = 0; i < 3; i++) {
        chancetime_reelSoundOn[i] = 0;
        chancetime_reelResults[i] = -1;
        chancetime_reels[i].state = 0;
        chancetime_reels[i].shownItem = 2;
        chancetime_reels[i].nextItem = 4;
        chancetime_reels[i].speed = 0.0f;
        chancetime_reels[i].stopPos = -1.0f;
    }
    for (i = 0; i < 2; i++) {
        pos = rand8() & 3;
        for (j = 0; j < 4; j++) {
            chancetime_reels[i].item[pos] = GwPlayer[chancetime_playerOrder[j]].chr;
            if (++pos >= 4) {
                pos = 0;
            }
        }
        chancetime_reels[i].count = 4;
    }
    pos = rand8() % 13;
    for (j = 0; j < 13; j++) {
        chancetime_reels[2].item[pos] = chancetime_prizeStrips[tier][j];
        if (++pos >= 13) {
            pos = 0;
        }
    }
    chancetime_reels[2].count = 13;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            chancetime_reels[i].faceAnim[j] = chancetime_blockFaceAnims[i][j];
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            HmfAnimFrameSet(chancetime_reels[i].faceAnim[j], chancetime_reels[i].item[2 - j]);
        }
    }
}

const s8 chancetime_prizeStrips[][13] = {
    { 4, 2, 8, 3, 7, 4, 8, 2, 3, 0, 3, 5, 8 },
    { 0, 3, 6, 1, 8, 7, 2, 8, 4, 5, 0, 7, 2 },
    { 1, 7, 5, 4, 7, 1, 0, 6, 2, 0, 7, 8, 6 },
};

const char chancetime_nodePie[] = "pie_DEF";

const char chancetime_nodeRui[] = "rui_DEF";

const char chancetime_nodeMar[] = "mar_DEF";

const char chancetime_nameCoin20[] = "coin_x20_DEF";

const char chancetime_nameCoin30[] = "coin_x30_DEF";

const char chancetime_nameCoinAll[] = "coin_all_DEF";

const ChanceReelSpeed chancetime_reelSpeeds[3] = { { 10.0f, 10.0f }, { 20.0f, 20.0f }, { 40.0f, 40.0f } };

// Spin, stop and read out the three reels.
void chancetime_UpdateReels(omObjData *obj) {
    ChanceReel *reel;
    s16 pos;
    s16 next;
    s8 i;
    s8 j;

    for (i = 0; i < 3; i++) {
        reel = &chancetime_reels[i];
        if (reel->state == 4) {
            reel->speed += chancetime_reelSpeeds[chancetime_reelsStarted - 1].accel;
            reel->speed = reel->speed > chancetime_reelSpeeds[chancetime_reelsStarted - 1].max
                              ? chancetime_reelSpeeds[chancetime_reelsStarted - 1].max
                              : reel->speed;
        }
        if (reel->state == 1) {
            reel->stopPos = ((s32)(reel->pos / 100.0f) + 1) * 100.0f;
            reel->state = 2;
        }
        reel->pos += reel->speed;
        reel->speed *= 0.98f;
        if (reel->state == 2) {
            if (reel->pos >= reel->stopPos) {
                reel->pos = reel->stopPos;
                reel->speed = 0.0f;
                reel->state = 3;
            }
        }
        if (reel->pos >= 200.0f) {
            reel->pos -= 200.0f;
            reel->nextItem = reel->nextItem >= reel->count ? reel->nextItem - reel->count : reel->nextItem;
            pos = reel->nextItem;
            reel->shownItem = pos;
            for (j = 0; j < 3; j++) {
                HmfAnimFrameSet(reel->faceAnim[j], reel->item[pos]);
                next = pos - 1;
                next = next < 0 ? reel->count + next : next;
                pos = next;
            }
            reel->nextItem += 2;
            reel->nextItem = reel->nextItem >= reel->count ? reel->nextItem - reel->count : reel->nextItem;
        }
        if (reel->state == 3) {
            next = reel->shownItem + (s32)(reel->pos / 100.0f) - 2;
            next = next < 0 ? reel->count + next : next;
            next = next >= reel->count ? next - reel->count : next;
            chancetime_reelResults[i] = reel->item[next];
            reel->state = 0;
        }
        Hu3DModelPosSet(obj->model[i + 1], chancetime_blockPos[i].x, chancetime_blockPos[i].y - reel->pos,
                        chancetime_blockPos[i].z);
    }
}

// Start one reel. A second character reel leaves out the character already picked.
void chancetime_ReelSpin(s8 reel) {
    s8 i;
    s8 count;

    chancetime_reelsStarted += 1;
    switch (chancetime_reelsStarted) {
        case 1:
            chancetime_reelSounds[0] = HuAudFXPlay(0x4F9);
            chancetime_reelSoundOn[0] = 1;
            break;
        case 2:
            chancetime_reelSounds[1] = HuAudFXPlay(0x4FA);
            chancetime_reelSoundOn[1] = 1;
            break;
        case 3:
            chancetime_reelSounds[2] = HuAudFXPlay(0x4FB);
            chancetime_reelSoundOn[2] = 1;
            break;
    }
    chancetime_reels[reel].state = 4;
    if (reel < 2) {
        if (chancetime_reelResults[1 - reel] != -1) {
            count = 0;
            for (i = 0; i < 4; i++) {
                if (chancetime_reelResults[1 - reel] != GwPlayer[chancetime_playerOrder[i]].chr) {
                    chancetime_reels[reel].item[count] = GwPlayer[chancetime_playerOrder[i]].chr;
                    count++;
                }
            }
            chancetime_reels[reel].count = 3;
            for (i = 0; i < 3; i++) {
                HmfAnimFrameSet(chancetime_reels[reel].faceAnim[i], chancetime_reels[reel].item[2 - i]);
            }
        }
    }
    chancetime_ShowReelBlock(reel);
}

// Ask one reel to stop.
void chancetime_ReelStop(s8 reel) {
    switch (chancetime_reelsStarted) {
        case 1:
            if (chancetime_reelSoundOn[0] == 1) {
                HuAudFXStop((s16)chancetime_reelSounds[0]);
            }
            HuAudFXPlay(0x4FC);
            break;
        case 2:
            if (chancetime_reelSoundOn[1] == 1) {
                HuAudFXStop((s16)chancetime_reelSounds[1]);
            }
            HuAudFXPlay(0x4FD);
            break;
        case 3:
            if (chancetime_reelSoundOn[2] == 1) {
                HuAudFXStop((s16)chancetime_reelSounds[2]);
            }
            HuAudFXPlay(0x4FE);
            break;
    }
    chancetime_reels[reel].state = 1;
}

// Start the machine falling in.
void chancetime_MachineDropStart(void) {
    s32 i;

    chancetime_machineFalling = 1;
    chancetime_machineReady = 0;
    for (i = 0; i < 3; i++) {
        espDispOn(chancetime_slotCovers[i]);
    }
    espDispOn(chancetime_slotCovers[3]);
    chancetime_reelsFunc = chancetime_MachineDrop;
}

// Returns 1 once the machine is in place.
s8 chancetime_MachineReadyCheck(void) {
    return chancetime_machineReady;
}

// Hide the three blocks.
void chancetime_HideReelBlocks(void) {
    omObjData *obj = chancetime_reelsObj;
    s8 i;

    for (i = 0; i < 3; i++) {
        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
    }
}

// Swap one slot's cover picture for its spinning block.
void chancetime_ShowReelBlock(s8 reel) {
    omObjData *obj = chancetime_reelsObj;

    espDispOff(chancetime_slotCovers[reel]);
    Hu3DModelAttrChange(obj->model[reel + 1], 4, 0);
}

// Set flags nothing else reads. Nothing in this overlay calls it.
void chancetime_UnusedFlagsSet(void) {
    chancetime_unusedFEC4 = 0;
    chancetime_unusedFEC8 = 1;
    chancetime_unusedFEC9 = 0;
}

// Change two of those flags. Nothing in this overlay calls it.
void chancetime_UnusedFlagsClear(void) {
    chancetime_unusedFEC8 = 0;
    chancetime_unusedFEC9 = 1;
}

s16 ModelRead2(s32, s32);
s16 espFileLoad(s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);
void espScaleSet(u16, f32, f32);
s16 HuParticleEmitterCreate(s32, s32);
void HuParticleEmitterParamSet(s16, f32, f32, f32);
void HuParticleEmitterWidthSet(s16, f32);
void HuParticleFlagSet(s16, s32, s32);
void HuWinPadMaskSet(s16, s16);
void HuWinStyledPriSet(s16, s32);
void chancetime_TradeDestroy(void);
void chancetime_TradeIdle(void);
extern s16 D_800D10F2_main;
extern s32 chancetime_window;
extern s16 chancetime_starShadows[];
extern s16 chancetime_coinSprites[];
extern omObjData *chancetime_tradeObj;
extern s8 chancetime_playerOrder[];

// Process: create the message window and the coins and stars used in the trade.
void chancetime_TradeProc(void) {
    omObjData *obj;
    HmfModel *model;
    s16 sprite;
    s8 i;

    obj = omAddObj(20, 21, 0, -1, NULL);
    chancetime_tradeObj = obj;
    model = &HmfModelData[D_800D10F2_main];
    model->unk00 = (model->unk00 & 0xF9) | 3;
    Hu3DModelCameraSet(D_800D10F2_main, 2);
    sprite = espFileLoad(0x210026);
    for (i = 0; i < 20; i++) {
        chancetime_coinSprites[i] = InitEspriteSlot(sprite, 0, 1);
        espPriSet(chancetime_coinSprites[i], 0);
        espDispOff(chancetime_coinSprites[i]);
        espAnimFrameSet(chancetime_coinSprites[i], 0, 0);
        espAnimTypeSet(chancetime_coinSprites[i], 1);
        espScaleSet(chancetime_coinSprites[i], 0.5f, 0.5f);
    }
    obj->model[1] = ModelRead2(0x1301CC, 0x2B9);
    Hu3DModelScaleSet(obj->model[1], 0.5f, 0.5f, 0.5f);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelCameraSet(obj->model[1], 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    for (i = 1; i < 10; i++) {
        obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
        Hu3DModelScaleSet(obj->model[i + 1], 0.5f, 0.5f, 0.5f);
        Hu3DModelCameraSet(obj->model[i + 1], 4);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 2);
    }
    for (i = 0; i < 10; i++) {
        chancetime_starShadows[i] = HuParticleEmitterCreate(0xB0004, 0x6A9);
        HuParticleEmitterParamSet(chancetime_starShadows[i], 4.0f, 20.0f, 4.0f);
        HuParticleEmitterWidthSet(chancetime_starShadows[i], 60.0f);
        Hu3DModelCameraSet(chancetime_starShadows[i], 4);
        HuParticleFlagSet(chancetime_starShadows[i], 1, 0);
        Hu3DModelAttrChange(chancetime_starShadows[i], 4, 4);
    }
    chancetime_window = HuWinStyledCreate(100, 160, 14);
    HuWinStyledPriSet(chancetime_window, 5);
    if (!(GwPlayer[chancetime_playerOrder[0]].stat & 1)) {
        HuWinPadMaskSet(chancetime_window, 1 << GwPlayer[chancetime_playerOrder[0]].pad);
    }
    omPrcSetDestructor(0, chancetime_TradeDestroy);
    chancetime_tradeFunc = chancetime_TradeIdle;
    while (TRUE) {
        chancetime_tradeFunc(obj);
        HuPrcVSleep();
    }
}

// Do nothing.
void chancetime_TradeDestroy(void) {
}

// Do nothing.
void chancetime_TradeIdle(void) {
}

// Prompt for one reel and start it spinning.
void chancetime_ReelPromptStart(s8 reel) {
    chancetime_reelSpinning = 0;
    chancetime_promptReelArg = reel;
    chancetime_tradeFunc = chancetime_ReelPrompt;
}

// Show the prompt for the reel.
void chancetime_ReelPrompt(void) {
    s32 slot = chancetime_promptReelArg;

    HuWinMesClear(chancetime_window);
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinAttrChange(chancetime_window, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
    }
    chancetime_PairTalk();
    HuWinMesSet(chancetime_window, chancetime_promptMes[slot], -1, -1);
    HuWinStyledOpen(chancetime_window, 1);
    while (HuWinStatGet(chancetime_window) != 0) {
        HuPrcVSleep();
    }
    HuWinStyledClose(chancetime_window, 1);
    chancetime_PairRest();
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinComKeyReset();
    }
    chancetime_promptReel = slot;
    chancetime_tradeFunc = chancetime_ReelSpinStart;
}

// Start the reel spinning.
void chancetime_ReelSpinStart(void) {
    chancetime_ReelSpin(chancetime_promptReel);
    chancetime_tradeFunc = chancetime_ReelSpinWait;
}

// Wait 10 frames before the player may hit.
void chancetime_ReelSpinWait(void) {
    s32 frames;

    frames = chancetime_spinWaitFrames + 1;
    chancetime_spinWaitFrames = frames;
    if (frames >= 0xA) {
        chancetime_reelSpinning = 1;
        chancetime_spinWaitFrames = 0;
        chancetime_tradeFunc = chancetime_TradeIdle;
    }
}

// Returns 1 once the reel is spinning.
s32 chancetime_ReelSpinningCheck(void) {
    return chancetime_reelSpinning;
}

// Start the trade.
void chancetime_TradeStart(void) {
    chancetime_tradeDone = 0;
    chancetime_tradeFunc = chancetime_TradeRun;
}

// Show the result, move the coins or stars, and have the player react.
void chancetime_TradeRun(omObjData *obj) {
    s32 players[2];
    s32 coin = GwPlayer[chancetime_playerOrder[0]].coin;
    s32 star = GwPlayer[chancetime_playerOrder[0]].star;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (chancetime_reelResults[i] == GwPlayer[j].chr) {
                players[i] = j;
                break;
            }
        }
    }
    chancetime_AnnounceTrade(obj);
    HuPrcSleep(10);
    chancetime_panelsShown = 1;
    MBStatusDuelMapInit(players[0], players[1]);
    func_800F7108_shared_board();
    MBStatusDuelPlayerSet(players[0], players[1]);
    func_800F5F60_shared_board();
    func_800F5F7C_shared_board();
    HuPrcSleep(40);
    chancetime_Transfer(obj);
    if (coin + 1 == GwPlayer[chancetime_playerOrder[0]].coin) {
        chancetime_PlayerNeutralReact();
    } else if (coin < GwPlayer[chancetime_playerOrder[0]].coin) {
        chancetime_PlayerCheer();
    } else {
        if (star < GwPlayer[chancetime_playerOrder[0]].star) {
            chancetime_PlayerCheer();
        } else if (GwPlayer[chancetime_playerOrder[0]].coin < coin) {
            chancetime_PlayerSad();
        } else if (GwPlayer[chancetime_playerOrder[0]].star < star) {
            chancetime_PlayerSad();
        } else {
            chancetime_PlayerNeutralReact();
        }
    }
    HuPrcSleep(30);
    chancetime_tradeDone = 1;
    chancetime_tradeFunc = chancetime_TradeIdle;
}

// Returns 1 once the trade is over.
s32 chancetime_TradeDoneCheck(void) {
    return chancetime_tradeDone;
}

// Fly coins or stars from the giver to the receiver.
void chancetime_Transfer(omObjData *obj) {
    ChanceTrade trade;
    f32 offsetY;
    u16 isStar;
    s32 started;
    s32 finished;
    s32 interval;
    s16 coins;
    s16 stars;
    f32 step;
    f32 lost;
    f32 gained;
    f32 value;
    f32 wave;
    f32 scale;
    f32 x;
    f32 y;
    s32 timer;
    s32 count;
    s32 time;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (chancetime_reelResults[i] == GwPlayer[chancetime_playerOrder[j]].chr) {
                trade.player[i] = chancetime_playerOrder[j];
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        trade.coin[i] = GwPlayer[trade.player[i]].coin;
        trade.star[i] = GwPlayer[trade.player[i]].star;
    }
    // The first two values of count are never used. They have no visible effect, but are needed to match.
    count = coins = chancetime_prizeAmounts[chancetime_prizeResult].coin;
    count = stars = chancetime_prizeAmounts[chancetime_prizeResult].star;
    if (coins > 0) {
        if (GwPlayer[trade.player[0]].coin < coins) {
            coins = GwPlayer[trade.player[0]].coin;
        }
        isStar = 0;
    } else {
        if (stars > GwPlayer[trade.player[0]].star) {
            stars = GwPlayer[trade.player[0]].star;
        }
        isStar = 1;
    }
    if (isStar == 0) {
        if (coins <= 0) {
            return;
        }
    } else {
        if (stars <= 0) {
            return;
        }
    }
    if (isStar == 0) {
        offsetY = 0.0f;
        count = coins;
        if (count > 20) {
            count = 20;
        }
        step = (f32)coins / count;
    } else {
        offsetY = 16.0f;
        count = stars;
        if (count > 10) {
            count = 10;
        }
        step = (f32)stars / count;
    }
    lost = gained = 0.0f;
    interval = 20 / count;
    interval = interval < 5 ? 5 : interval;
    for (i = 0; i < 20; i++) {
        chancetime_flyers[i].state = 0;
        chancetime_flyers[i].timer = 0;
    }
    timer = 0;
    started = 0;
    finished = 0;
    while (finished < count) {
        for (i = 0; i < 20; i++) {
            switch (chancetime_flyers[i].state) {
                case 0:
                    if (timer > interval) {
                        if (started < count) {
                            chancetime_flyers[i].state = 1;
                            timer = 0;
                            started++;
                            if (isStar == 0) {
                                lost += step;
                                value = trade.coin[0] - lost;
                                if (value >= 0.0f) {
                                    GwPlayer[trade.player[0]].coin = (u32)value;
                                } else {
                                    GwPlayer[trade.player[0]].coin = 0;
                                }
                                HuAudFXPlay(0x109);
                            } else {
                                lost += step;
                                value = trade.star[0] - lost;
                                if (value >= 0.0f) {
                                    GwPlayer[trade.player[0]].star = (u32)value;
                                } else {
                                    GwPlayer[trade.player[0]].star = 0;
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (isStar == 0) {
                        espDispOn(chancetime_coinSprites[i]);
                        espAnimTypeSet(chancetime_coinSprites[i], 1);
                        espAnimFrameSet(chancetime_coinSprites[i], 0, 0);
                        espPosSet(chancetime_coinSprites[i], 80, 74.0f - offsetY);
                    } else {
                        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
                        Hu3DModelAttrChange(chancetime_starShadows[i], 4, 0);
                        HuParticleFlagSet(chancetime_starShadows[i], 1, 1);
                        Hu3DModelPosSet(obj->model[i + 1], -170.0f, 375.0f, 0.0f);
                        HuParticleEmitterPosSet(chancetime_starShadows[i], -170.0f, 375.0f, 0.0f);
                    }
                    chancetime_flyers[i].timer = 0;
                    chancetime_flyers[i].state = 3;
                    break;
                case 2:
                    chancetime_flyers[i].state = 0;
                    if (isStar == 0) {
                        espDispOff(chancetime_coinSprites[i]);
                        gained += step;
                        value = gained + trade.coin[1];
                        if (value <= 999.0f) {
                            GwPlayer[trade.player[1]].coin = value;
                        } else {
                            GwPlayer[trade.player[1]].coin = 999;
                        }
                        HuAudFXPlay(0x106);
                    } else {
                        Hu3DModelAttrChange(obj->model[i + 1], 4, 4);
                        HuParticleFlagSet(chancetime_starShadows[i], 1, 0);
                        gained += step;
                        value = gained + trade.star[1];
                        if (value <= 99.0f) {
                            GwPlayer[trade.player[1]].star = value;
                        } else {
                            GwPlayer[trade.player[1]].star = 99;
                        }
                        HuAudFXPlay(0x11B);
                    }
                    finished++;
                    break;
                case 3:
                    time = chancetime_flyers[i].timer;
                    if (isStar == 0) {
                        x = time * 8.5f;
                        wave = sindf(time * 9.0f);
                        y = wave * 32.0f;
                        espPosSet(chancetime_coinSprites[i], x + 80.0f, 74.0f - y - offsetY);
                        scale = wave * 0.5f + 0.5f;
                        espScaleSet(chancetime_coinSprites[i], scale, scale);
                        chancetime_flyers[i].timer++;
                        if (time >= 20) {
                            chancetime_flyers[i].state = 2;
                        }
                    } else {
                        x = time * 9.25f;
                        wave = sindf(time * 4.5f);
                        y = wave * 88.0f;
                        Hu3DModelPosSet(obj->model[i + 1], x + -170.0f, y + 375.0f, 0.0f);
                        HuParticleEmitterPosSet(chancetime_starShadows[i], x + -170.0f, y + 375.0f, 0.0f);
                        scale = wave * 0.5f + 0.5f;
                        Hu3DModelScaleSet(obj->model[i + 1], scale, scale, scale);
                        Hu3DModelRotSet(obj->model[i + 1], 0.0f, time * 15.0f, 0.0f);
                        scale = wave * 2.0f + 4.0f;
                        HuParticleEmitterParamSet(chancetime_starShadows[i], scale, 20.0f, scale);
                        chancetime_flyers[i].timer++;
                        if (time >= 40) {
                            chancetime_flyers[i].state = 2;
                        }
                    }
                    break;
            }
        }
        timer++;
        HuPrcVSleep();
    }
    if (isStar == 0) {
        value = trade.coin[0] - coins;
        if (value >= 0.0f) {
            GwPlayer[trade.player[0]].coin = value;
        } else {
            GwPlayer[trade.player[0]].coin = 0;
        }
        value = coins + trade.coin[1];
        if (value <= 999.0f) {
            GwPlayer[trade.player[1]].coin = value;
        } else {
            GwPlayer[trade.player[1]].coin = 999;
        }
    } else {
        value = trade.star[0] - stars;
        if (value >= 0.0f) {
            GwPlayer[trade.player[0]].star = value;
        } else {
            GwPlayer[trade.player[0]].star = 0;
        }
        value = stars + trade.star[1];
        if (value <= 99.0f) {
            GwPlayer[trade.player[1]].star = value;
        } else {
            GwPlayer[trade.player[1]].star = 99;
        }
    }
    MBPlayerCoinAdd(trade.player[1], 0);
    HuPrcSleep(30);
}

// Start the opening message.
void chancetime_OpeningMessageStart(void) {
    chancetime_openingDone = 0;
    chancetime_tradeFunc = chancetime_OpeningMessage;
}

// Show the opening message.
void chancetime_OpeningMessage(void) {
    HuWinMesClear(chancetime_window);
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinAttrChange(chancetime_window, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
    }
    chancetime_PairTalk();
    chancetime_PairFaceCenter();
    HuAudFXPlay(0x298);
    HuWinMesSet(chancetime_window, 0x1B00, -1, -1);
    HuWinStyledOpen(chancetime_window, 1);
    while (HuWinStatGet(chancetime_window) != 0) {
        HuPrcVSleep();
    }
    HuWinStyledClose(chancetime_window, 1);
    chancetime_PairRest();
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinComKeyReset();
    }
    chancetime_tradeFunc = chancetime_OpeningDone;
}

// Returns 1 once the opening message is closed.
s32 chancetime_OpeningDoneCheck(void) {
    return chancetime_openingDone;
}

// Mark the opening message as done.
void chancetime_OpeningDone(void) {
    chancetime_openingDone = 1;
    chancetime_tradeFunc = chancetime_TradeIdle;
}

// Say what was rolled, and whether the giver had enough.
void chancetime_ShowResult(s32 result, s32 total, s32 taken) {
    s32 i;
    s32 mess;

    for (i = 0; i < 2; i++) {
        HuWinInsertMesSet(chancetime_window, chancetime_charNameMes[chancetime_reelResults[i]], i);
    }
    if (chancetime_prizeResult < 5) {
        if (chancetime_amountMes[chancetime_prizeResult] != 0) {
            HuWinInsertMesSet(chancetime_window, chancetime_amountMes[chancetime_prizeResult], 2);
        }
    } else {
        if (chancetime_amountMes[chancetime_prizeResult] != 0) {
            HuWinInsertMesSet(chancetime_window, chancetime_amountMes[chancetime_prizeResult], 3);
        }
    }
    HuWinMesClear(chancetime_window);
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinAttrChange(chancetime_window, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
    }
    chancetime_PairTalk();
    HuWinMesSet(chancetime_window, chancetime_resultMes[result], -1, -1);
    HuWinStyledOpen(chancetime_window, 1);
    while (HuWinStatGet(chancetime_window) != 0) {
        HuPrcVSleep();
    }
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinAttrChange(chancetime_window, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, MBWinComWaitGet());
    }
    if (taken < total) {
        if (taken > 0) {
            mess = chancetime_notEnoughMes[result];
            if (mess != 0) {
                HuWinStyledClose(chancetime_window, 1);
                HuWinMesSet(chancetime_window, mess, -1, -1);
                HuAudFXPlay(0x29A);
                HuWinStyledOpen(chancetime_window, 1);
                while (HuWinStatGet(chancetime_window) != 0) {
                    HuPrcVSleep();
                }
            }
        } else {
            HuWinStyledClose(chancetime_window, 1);
            HuWinMesSet(chancetime_window, chancetime_nothingMes[result], -1, -1);
            HuAudFXPlay(0x29A);
            HuWinStyledOpen(chancetime_window, 1);
            while (HuWinStatGet(chancetime_window) != 0) {
                HuPrcVSleep();
            }
        }
    }
    HuWinStyledClose(chancetime_window, 1);
    chancetime_PairRest();
    if (GwPlayer[chancetime_playerOrder[0]].stat & 1) {
        HuWinComKeyReset();
    }
    chancetime_tradeFunc = chancetime_ReelSpinStart;
}

typedef struct ChanceTimeTrade {
    /* 0x00 */ s16 coins;
    /* 0x02 */ s16 stars;
} ChanceTimeTrade;

extern const ChanceTimeTrade chancetime_prizeCosts[];
// Work out how much the giver can pay and announce it.
void chancetime_AnnounceTrade(omObjData *obj) {
    s32 players[4];
    s32 i;
    s32 j;
    s16 coins;
    s32 needCoins;
    s32 needStars;
    s16 stars;
    u16 useStars;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (chancetime_reelResults[i] == GwPlayer[chancetime_playerOrder[j]].chr) {
                players[i] = chancetime_playerOrder[j];
                break;
            }
        }
    }
    coins = chancetime_prizeCosts[chancetime_prizeResult].coins;
    needCoins = chancetime_prizeCosts[chancetime_prizeResult].coins;
    needStars = chancetime_prizeCosts[chancetime_prizeResult].stars;
    stars = needStars;
    if (needCoins > 0) {
        if (GwPlayer[players[0]].coin < needCoins) {
            coins = GwPlayer[players[0]].coin;
        }
        useStars = FALSE;
    } else {
        if (stars > GwPlayer[players[0]].star) {
            stars = GwPlayer[players[0]].star;
        }
        useStars = TRUE;
    }
    if (!useStars) {
        chancetime_ShowResult(chancetime_prizeResult, needCoins, coins);
    } else {
        chancetime_ShowResult(chancetime_prizeResult, needStars, stars);
    }
}

const u32 D_8010FD20_chancetime[] = { 125, 71, 198, 71, 161, 141 };

const Vec chancetime_blockPos[3] = {
    { -111.0f, 486.0f, -541.0f },
    { 119.0f, 486.0f, -541.0f },
    { 3.0f, 265.0f, -541.0f },
};

const s32 chancetime_promptMes[3] = { 0x1B01, 0x1B02, 0x1B03 };

const ChancePrize chancetime_prizeAmounts[] = {
    { 1000, 0 },
    { 30, 0 },
    { 20, 0 },
    { 10, 0 },
    { 1, 0 },
    { 0, 1000 },
    { 0, 3 },
    { 0, 2 },
    { 0, 1 },
};

const s32 chancetime_resultMes[] = { 6924, 6918, 6918, 6918, 6916, 6926, 6921, 6921, 6921 };

const s32 chancetime_notEnoughMes[] = { 0, 6919, 6919, 6919, 0, 0, 6922, 6922, 6922 };

const s32 chancetime_nothingMes[] = { 6925, 6920, 6920, 6920, 6917, 6927, 6923, 6923, 6923 };

const s32 chancetime_amountMes[] = { 0, 6938, 6937, 6936, 0, 0, 6941, 6940, 6939 };

const s32 chancetime_charNameMes[] = { 6928, 6929, 6930, 6931, 6932, 6933, 6934, 6935 };

const ChanceTimeTrade chancetime_prizeCosts[] = {
    { 1000, 0 },
    { 30, 0 },
    { 20, 0 },
    { 10, 0 },
    { 1, 0 },
    { 0, 1000 },
    { 0, 3 },
    { 0, 2 },
    { 0, 1 },
};
