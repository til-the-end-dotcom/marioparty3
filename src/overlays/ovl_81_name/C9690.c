#include "common.h"
#include "ovl_81.h"

extern s16 mbdWarpSwapPlayer1;
extern s16 mbdWarpSwapPlayer2;
extern s16 mbdWarpLink;
extern s16 mbdWarpLinkIdx;
extern s16 mbdWarpPrevLink;
extern s16 mbdWarpPrevIdx;

void MBDHostLightAnim(s32);

static void MBDItemWarpBlockSwap(void);

extern Vec mbdWarpPos;
extern Vec mbdWarpPartnerFrontPos;
extern Vec mbdWarpPartnerBackPos;
void sMBDWarpInProc(void);

void MBDVecForwardSet(Vec *);

s32 MBDHostCreate(Vec *);
void MBDHostKill(void);
void MBDHostBobStart(void);
void MBDHostBobStop(void);
void MBDHostLowerQuiet(s32);
void sMBDWarpHostLightProc(void);
void sMBDWarpLightProc(void);
void MBDPlayerMakeWay(s32, s32);

// Reset the warp block's player swap state.
void MBDItemWarpBlockSwapInit(void) {
    mbdWarpSwapPlayer1 = -1;
    mbdWarpSwapPlayer2 = -1;
}

// Nonzero if the two values differ in their low 16 bits.
s32 MBDPlayerNoDiffCheck(s16 a, s16 b) {
    return a != b;
}

// Remember the two players to swap, putting the current player first.
void sMBDItemWarpBlockSwapSet(s16 playerNo, s16 otherNo) {
    if (otherNo == MBDGetCurrentPlayerIndex()) {
        mbdWarpSwapPlayer1 = otherNo;
        mbdWarpSwapPlayer2 = playerNo;
        return;
    }
    mbdWarpSwapPlayer1 = playerNo;
    mbdWarpSwapPlayer2 = otherNo;
}

// Note the current player and the other one as the pair to swap. Returns 0 if there is no other.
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
extern s16 mbdPartnerDirUsedF;
s16 MBDMasuLinkMasuIdGet(u16, u16);

// The two players shrink into warp blocks and come out at each other's spaces.
static void MBDItemWarpBlockSwap(void) {
    GW_PLAYER *player1;
    GW_PLAYER *player2;
    GW_PLAYER *player1Copy;
    Object *obj1;
    Object *obj2;
    Object *effect;
    f32 height;
    f32 width;
    s32 i;

    MBDCameraFocusModeSet(0);
    player1 = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    player2 = MBDGetPlayerStruct(mbdWarpSwapPlayer2);
    player1->stat |= 4;
    player2->stat |= 4;
    obj1 = player1->player_obj;
    obj2 = player2->player_obj;
    HuAudFXPlay(0x1F5);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &obj1->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 0; i < 15; i++) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
        obj1->scale.x = width;
        obj1->scale.y = height;
        obj1->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &obj1->scale);
        HuPrcVSleep();
    }

    obj1->scale.x = 0.0f;
    obj1->scale.y = 0.0f;
    obj1->scale.z = 0.0f;
    MBDPlayerScaleSet(mbdWarpSwapPlayer1, &obj1->scale);

    HuPrcVSleep();
    obj1->flags &= ~2;
    MBDModelDispOff(obj1);
    MBDModelKill(effect);
    HuAudFXPlay(0x1F5);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &obj2->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer2, 1);

    for (i = 0; i < 15; i++) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
        obj2->scale.x = width;
        obj2->scale.y = height;
        obj2->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer2, &obj2->scale);
        HuPrcVSleep();
    }

    player1Copy = player1;
    MBDModelKill(effect);
    mbdPartnerDirUsedF = 0;
    MBDPlayerMasuSwap(mbdWarpSwapPlayer1, mbdWarpSwapPlayer2);
    MBDPlayerPosMasuSet(mbdWarpSwapPlayer1, MBDMasuLinkMasuIdGet(player1Copy->clink, player1->cidx));
    MBDPlayerPosMasuSet(mbdWarpSwapPlayer2, MBDMasuLinkMasuIdGet(player2->clink, player2->cidx));
    MBDPartnerPosSet(mbdWarpSwapPlayer1);
    MBDPartnerPosSet(mbdWarpSwapPlayer2);
    HuAudFXPlay(0x1F5);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &obj2->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer2, 1);

    for (i = 14; i >= 0; i--) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
        obj2->scale.x = width;
        obj2->scale.y = height;
        obj2->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer2, &obj2->scale);
        HuPrcVSleep();
    }

    MBDModelKill(effect);
    WipeCreateOut(0, 0x10);
    HuPrcSleep(0x10);
    MBDCameraSnap(&obj1->coords, 1);
    MBDPlayerMakeWay(0, 1);
    MBDPlayerMakeWay(1, 1);
    WipeCreateIn(0, 0x10);
    HuPrcSleep(0x10);
    HuAudFXPlay(0x1F5);
    obj1->flags |= 2;
    MBDModelDispOn(obj1);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &obj1->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 14; i >= 0; i--) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
        obj1->scale.x = width;
        obj1->scale.y = height;
        obj1->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &obj1->scale);
        HuPrcVSleep();
    }

    MBDModelKill(effect);
    player1Copy->stat &= ~4;
    player2->stat &= ~4;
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

// Run the host's light effect during the warp.
void sMBDWarpHostLightProc(void) {
    MBDHostLightAnim(1);
    HuPrcSleep(-1);
}

// Show the warp light effect above the player.
void sMBDWarpLightProc(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(-1);
    s16 effect = HuParticleEmitterCreate(0x110012, 0x2A9);
    s32 i;

    Hu3DModelCameraSet(effect, 1);
    HuParticleEmitterParamSet(effect, 1.0f, 30.0f, 1.0f);
    HuParticleEmitterWidthSet(effect, 10.0f);
    for (i = 0; i < 30; i++) {
        HuParticleEmitterPosSet(effect, player->player_obj->coords.x, player->player_obj->coords.y + 30.0f, player->player_obj->coords.z);
        HuPrcVSleep();
    }
    HuParticleEmitterKill(effect);
    omDelPrcObj(NULL);
}

// Animate the player leaving by warp.
void sMBDWarpOutProc(void) {
    GW_PLAYER *player;
    Object *playerObj;
    Object *effect;
    Process *cameraProc;
    f32 height;
    f32 width;
    s32 i;
    s32 link;
    s32 idx;

    MBDCameraFocusModeSet(0);
    player = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    player->stat |= 4;
    playerObj = player->player_obj;
    MBDHostCreate(&playerObj->coords);
    MBDHostLowerQuiet(1);
    MBDHostBobStart();
    cameraProc = omAddPrcObj(sMBDWarpHostLightProc, 10, 0, 0);
    HuPrcSleep(10);
    HuAudFXPlay(0x1F7);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 0; i < 15; i++) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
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
    playerObj->flags &= ~2;
    MBDModelDispOff(playerObj);
    MBDModelKill(effect);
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
    mbdPartnerDirUsedF = 0;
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
    omDelPrcObj(cameraProc);
    MBDHostBobStop();
    MBDHostKill();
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
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &playerObj->coords);
    MBDPlayerVibrate(mbdWarpSwapPlayer1, 1);

    for (i = 14; i >= 0; i--) {
        height = (f32)i / 15.0f;
        width = 1.0f - height;
        height += 1.0f;
        playerObj->scale.x = width;
        playerObj->scale.y = height;
        playerObj->scale.z = width;
        MBDPlayerScaleSet(mbdWarpSwapPlayer1, &playerObj->scale);
        HuPrcVSleep();
    }

    MBDModelKill(effect);
    player->stat &= ~4;
    HuPrcSleep(15);
    MBDCameraFocusModeSet(1);
    MBDItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}
void sMBDWarpOutProc(void);

// Warp the player out to another space and wait.
void MBDWarpOutCreate(s16 link, s16 index, s16 prevLink, s16 prevIndex) {
    Process *process;

    mbdWarpSwapPlayer1 = MBDGetCurrentPlayerIndex();
    mbdWarpLink = link;
    mbdWarpLinkIdx = index;
    mbdWarpPrevLink = prevLink;
    mbdWarpPrevIdx = prevIndex;
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, omAddPrcObj(sMBDWarpOutProc, 0x1003, 0, 0));
    HuPrcChildWait();
}

// Animate the player arriving by warp.
void sMBDWarpInProc(void) {
    GW_PLAYER *player = MBDGetPlayerStruct(mbdWarpSwapPlayer1);
    Object *playerObj;
    Object *effect;
    Object *partner;
    f32 t;
    f32 width;
    f32 height;
    s32 i;

    player->stat |= 4;
    playerObj = player->player_obj;
    HuAudFXPlay(0x1F7);
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    playerObj->flags &= ~2;
    HuVecCopy3F(&effect->coords, &playerObj->coords);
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
    MBDModelKill(effect);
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
    effect = MBDModelCreate(0x1F, NULL);
    MBDMotionSet(effect, -1, 0);
    HuVecCopy3F(&effect->coords, &playerObj->coords);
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
    MBDModelKill(effect);
    player->stat &= ~4;
    HuPrcSleep(15);
    MBDItemWarpBlockSwapInit();
    omDelPrcObj(NULL);
}

// Warp the player in and wait.
void MBDWarpInCreate(s16 playerNo, Vec *pos, Vec *frontPos, Vec *backPos) {
    Process *current;

    mbdWarpSwapPlayer1 = playerNo;
    HuVecCopy3F(&mbdWarpPos, pos);
    HuVecCopy3F(&mbdWarpPartnerFrontPos, frontPos);
    HuVecCopy3F(&mbdWarpPartnerBackPos, backPos);
    current = HuPrcCurrentGet();
    HuPrcChildLink(current, omAddPrcObj(sMBDWarpInProc, 0x1003, 0, 0));
    HuPrcChildWait();
}
