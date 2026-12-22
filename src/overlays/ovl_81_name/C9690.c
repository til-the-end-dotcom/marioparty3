#include "common.h"
#include "ovl_81.h"

extern s16 mbdWarpSwapPlayer1;
extern s16 mbdWarpSwapPlayer2;
extern s16 mbdWarpLink;
extern s16 mbdWarpLinkIdx;
extern s16 mbdWarpPrevLink;
extern s16 mbdWarpPrevIdx;

void MBDWarpPipeLightAnim(s32);

static void MBDItemWarpBlockSwap(void);

extern Vec mbdWarpPos;
extern Vec mbdWarpPartnerFrontPos;
extern Vec mbdWarpPartnerBackPos;
void sMBDWarpInProc(void);

void MBDVecForwardSet(Vec *);

s32 MBDWarpPipeCreate(Vec *);
void MBDWarpPipeKill(void);
void MBDWarpPipeBobStart(void);
void MBDWarpPipeBobStop(void);
void MBDWarpPipeLowerQuiet(s32);
void sMBDWarpCameraProc(void);
void sMBDWarpLightProc(void);
void MBDPlayerMakeWay(s32, s32);

// Reset the warp block's player swap state.
void MBDItemWarpBlockSwapInit(void) {
    mbdWarpSwapPlayer1 = -1;
    mbdWarpSwapPlayer2 = -1;
}

// Nonzero if the two values differ in their low 16 bits.
s32 MBDPlayerNoDiffCheck(s16 arg0, s16 arg1) {
    return arg0 != arg1;
}

// Remember the two players to swap, putting the current player first.
void sMBDItemWarpBlockSwapSet(s16 arg0, s16 arg1) {
    if (arg1 == MBDGetCurrentPlayerIndex()) {
        mbdWarpSwapPlayer1 = arg1;
        mbdWarpSwapPlayer2 = arg0;
        return;
    }
    mbdWarpSwapPlayer1 = arg0;
    mbdWarpSwapPlayer2 = arg1;
}

// Swap the turn order with the other player, if there is one.
s32 MBDPlayerTurnSwapOther(void) {
    s16 order[2];
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s32 i;
    s32 other;

    for (i = 0; i < 2; i++) {
        order[i] = i;
    }
    for (i = 0; i < 2; i++) {
        other = order[i];
        if (player->turn != other && MBDPlayerNoDiffCheck(player->turn, other) != 0) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    sMBDItemWarpBlockSwapSet(player->turn, other);
    return 1;
}

void MBDPlayerScaleSet(s16, Vec *);
void MBDCameraSnap(Vec *, s32);
void MBDPlayerMasuSwap(s16, s16);
void MBDPlayerPosMasuSet(s16, s16);
extern s16 D_800CE1D0_main;
s16 MBDMasuLinkMasuIdGet(u16, u16);

// The two players shrink into warp blocks and come out at each other's spaces.
static void MBDItemWarpBlockSwap(void) {
    GW_PLAYER *temp_s4;
    GW_PLAYER *temp_s5;
    GW_PLAYER *playerCopy;
    Object *playerObj;
    Object *playerObjSecond;
    Object *model;
    f32 temp_f0;
    f32 temp_f2;
    s32 i;

    MBDCameraFocusModeSet(0);
    temp_s4 = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    temp_s5 = MBDGetPlayerStruct(mbdWarpSwapPlayer2);
    temp_s4->stat |= 4;
    temp_s5->stat |= 4;
    playerObj = temp_s4->player_obj;
    playerObjSecond = temp_s5->player_obj;
    HuAudFXPlay(0x1F5);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 0; i < 15; i++) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObj->scale.x = temp_f2;
        playerObj->scale.y = temp_f0;
        playerObj->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }

    playerObj->scale.x = 0.0f;
    playerObj->scale.y = 0.0f;
    playerObj->scale.z = 0.0f;
    MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);

    HuPrcVSleep();
    playerObj->flags &= ~2;
    MBDModelDispOff(playerObj);
    MBDModelKill(model);
    HuAudFXPlay(0x1F5);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObjSecond->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer2, 1);

    for (i = 0; i < 15; i++) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObjSecond->scale.x = temp_f2;
        playerObjSecond->scale.y = temp_f0;
        playerObjSecond->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer2, &playerObjSecond->scale);
        HuPrcVSleep();
    }

    playerCopy = temp_s4;
    MBDModelKill(model);
    D_800CE1D0_main = 0;
    MBDPlayerMasuSwap(mbdWarpSwapPlayer1, mbdWarpSwapPlayer2);
    MBDPlayerPosMasuSet(mbdWarpSwapPlayer1, MBDMasuLinkMasuIdGet(playerCopy->clink, temp_s4->cidx));
    MBDPlayerPosMasuSet(mbdWarpSwapPlayer2, MBDMasuLinkMasuIdGet(temp_s5->clink, temp_s5->cidx));
    MBDPartnerPosSet(mbdWarpSwapPlayer1);
    MBDPartnerPosSet(mbdWarpSwapPlayer2);
    HuAudFXPlay(0x1F5);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObjSecond->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer2, 1);

    for (i = 14; i >= 0; i--) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObjSecond->scale.x = temp_f2;
        playerObjSecond->scale.y = temp_f0;
        playerObjSecond->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer2, &playerObjSecond->scale);
        HuPrcVSleep();
    }

    MBDModelKill(model);
    WipeCreateOut(0, 0x10);
    HuPrcSleep(0x10);
    MBDCameraSnap(&playerObj->coords, 1);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    WipeCreateIn(0, 0x10);
    HuPrcSleep(0x10);
    HuAudFXPlay(0x1F5);
    playerObj->flags |= 2;
    MBDModelDispOn(playerObj);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 14; i >= 0; i--) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObj->scale.x = temp_f2;
        playerObj->scale.y = temp_f0;
        playerObj->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }

    MBDModelKill(model);
    playerCopy->stat &= ~4;
    temp_s5->stat &= ~4;
    if (mbdWarpSwapPlayer1 != MBDGetCurrentPlayerIndex()) {
        HuPrcSleep(15);
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBDCameraSnap(&MBDGetPlayerStruct(-1)->player_obj->coords, 1);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }
    HuPrcSleep(15);
    MBDDlgWinExecCenter(0x1F2E);
    MBDCameraFocusModeSet(1);
    MBDItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}

// Start the warp block swap.
void MBDItemWarpBlockSwapCreate(void) {
    Process *proc;

    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, omAddPrcObj(MBDItemWarpBlockSwap, 0x1003, 0, 0));
    HuPrcChildWait();
}

// Get the player chosen by the warp block.
s16 MBDItemWarpBlockSwapPlayerGet(void) {
    return mbdWarpSwapPlayer1;
}

// Move the camera during the warp.
void sMBDWarpCameraProc(void) {
    MBDWarpPipeLightAnim(1);
    HuPrcSleep(-1);
}

// Show the warp light effect above the player.
void sMBDWarpLightProc(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s16 spr = HuParticleEmitterCreate(0x110012, 0x2A9);
    s32 i;

    Hu3DModelCameraSet(spr, 1);
    HuParticleEmitterParamSet(spr, 1.0f, 30.0f, 1.0f);
    HuParticleEmitterWidthSet(spr, 10.0f);
    for (i = 0; i < 30; i++) {
        HuParticleEmitterPosSet(spr, player->player_obj->coords.x, player->player_obj->coords.y + 30.0f, player->player_obj->coords.z);
        HuPrcVSleep();
    }
    HuParticleEmitterKill(spr);
    omDelPrcObj(NULL);
}

// Animate the player leaving by warp.
void sMBDWarpOutProc(void) {
    GW_PLAYER *player;
    Object *playerObj;
    Object *model;
    Process *process;
    f32 temp_f0;
    f32 temp_f2;
    s32 i;
    s32 link;
    s32 idx;

    MBDCameraFocusModeSet(0);
    player = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    player->stat |= 4;
    playerObj = player->player_obj;
    MBDWarpPipeCreate(&playerObj->coords);
    MBDWarpPipeLowerQuiet(1);
    MBDWarpPipeBobStart();
    process = omAddPrcObj(sMBDWarpCameraProc, 10, 0, 0);
    HuPrcSleep(10);
    HuAudFXPlay(0x1F7);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 0; i < 15; i++) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObj->scale.x = temp_f2;
        playerObj->scale.y = temp_f0;
        playerObj->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }

    playerObj->scale.x = 0.0f;
    playerObj->scale.y = 0.0f;
    playerObj->scale.z = 0.0f;
    MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
    HuPrcVSleep();
    playerObj->flags &= ~2;
    MBDModelDispOff(playerObj);
    MBDModelKill(model);
    player->clink = player->nlink = player->blink = mbdWarpLink;
    player->cidx = mbdWarpLinkIdx;
    player->nidx = mbdWarpLinkIdx + 1;
    player->bidx = mbdWarpLinkIdx - 1;
    player->nnlink = -1;
    player->nnidx = -1;
    if (mbdWarpPrevLink != -1) {
        player->blink = mbdWarpPrevLink;
    }
    if (mbdWarpPrevIdx != -1) {
        player->bidx = mbdWarpPrevIdx;
    }
    player->rev = 0;
    D_800CE1D0_main = 0;
    MBDPlayerPosMasuSet(mbdWarpSwapPlayer1, MBDMasuLinkMasuIdGet(player->clink, player->cidx));
    if (GwSystem.current_board_index == 5 && GwSystem.boardData.halfWordBytes[0] != 0) {
        player->rev = 1;
        link = player->nlink;
        idx = player->nidx;
        player->nlink = player->blink;
        player->nidx = player->bidx;
        player->blink = link;
        player->bidx = idx;
    }
    WipeCreateOut(0, 0x10);
    HuPrcSleep(0x10);
    omDelPrcObj(process);
    MBDWarpPipeBobStop();
    MBDWarpPipeKill();
    MBDCameraSnap(&playerObj->coords, 1);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    WipeCreateIn(0, 0x10);
    HuPrcSleep(0x10);
    omAddPrcObj(sMBDWarpLightProc, 10, 0, 0);
    HuPrcSleep(10);
    HuAudFXPlay(0x1F8);
    playerObj->flags |= 2;
    MBDModelDispOn(playerObj);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 14; i >= 0; i--) {
        temp_f0 = (f32)i / 15.0f;
        temp_f2 = 1.0f - temp_f0;
        temp_f0 += 1.0f;
        playerObj->scale.x = temp_f2;
        playerObj->scale.y = temp_f0;
        playerObj->scale.z = temp_f2;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }

    MBDModelKill(model);
    player->stat &= ~4;
    HuPrcSleep(15);
    MBDCameraFocusModeSet(1);
    MBDItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}
void sMBDWarpOutProc(void);

// Warp the player out to another space and wait.
void MBDWarpOutCreate(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Process *cur;

    mbdWarpSwapPlayer1 = MBDGetCurrentPlayerIndex();
    mbdWarpLink = arg0;
    mbdWarpLinkIdx = arg1;
    mbdWarpPrevLink = arg2;
    mbdWarpPrevIdx = arg3;
    cur = HuPrcCurrentGet();
    HuPrcChildLink(cur, omAddPrcObj(sMBDWarpOutProc, 0x1003, 0, 0));
    HuPrcChildWait();
}

// Animate the player arriving by warp.
void sMBDWarpInProc(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    Object *playerObj;
    Object *model;
    Object *partner;
    f32 t;
    f32 width;
    f32 height;
    s32 i;

    player->stat |= 4;
    playerObj = player->player_obj;
    HuAudFXPlay(0x1F7);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    playerObj->flags &= ~2;
    HuVecCopy3F(&model->coords, &playerObj->coords);
    for (i = 0; i < 15; i++) {
        t = i / 15.0f;
        width = 1.0f - t;
        height = t + 1.0f;
        playerObj->scale.x = width;
        playerObj->scale.y = height;
        playerObj->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }
    playerObj->scale.x = 0.0f;
    playerObj->scale.y = 0.0f;
    playerObj->scale.z = 0.0f;
    MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
    HuPrcVSleep();
    MBDModelDispOff(playerObj);
    MBDModelKill(model);
    HuVecCopy3F(&playerObj->coords, &mbdWarpPos);
    MBDVecForwardSet(&playerObj->rot);
    partner = MBDGetPlayerPartnerRef(mbdWarpSwapPlayer1, 0);
    if (partner != NULL) {
        HuVecCopy3F(&partner->coords, &mbdWarpPartnerFrontPos);
        MBDVecForwardSet(&partner->rot);
    }
    partner = MBDGetPlayerPartnerRef(mbdWarpSwapPlayer1, 1);
    if (partner != NULL) {
        HuVecCopy3F(&partner->coords, &mbdWarpPartnerBackPos);
        MBDVecForwardSet(&partner->rot);
    }
    HuPrcVSleep();
    HuAudFXPlay(0x1F8);
    playerObj->flags |= 2;
    MBDModelDispOn(playerObj);
    model = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(model, -1, 0);
    HuVecCopy3F(&model->coords, &playerObj->coords);
    for (i = 14; i >= 0; i--) {
        t = i / 15.0f;
        width = 1.0f - t;
        height = t + 1.0f;
        playerObj->scale.x = width;
        playerObj->scale.y = height;
        playerObj->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }
    MBDModelKill(model);
    player->stat &= ~4;
    HuPrcSleep(15);
    MBDItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}

// Warp the player in and wait.
void MBDWarpInCreate(s16 mode, Vec *pos, Vec *target, Vec *up) {
    Process *current;

    mbdWarpSwapPlayer1 = mode;
    HuVecCopy3F(&mbdWarpPos, pos);
    HuVecCopy3F(&mbdWarpPartnerFrontPos, target);
    HuVecCopy3F(&mbdWarpPartnerBackPos, up);
    current = HuPrcCurrentGet();
    HuPrcChildLink(current, omAddPrcObj(sMBDWarpInProc, 0x1003, 0, 0));
    HuPrcChildWait();
}
