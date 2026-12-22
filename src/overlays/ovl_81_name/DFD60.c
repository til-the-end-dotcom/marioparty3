#include "common.h"
#include "ovl_81.h"
typedef struct NameCoinPrcData {
    /* 0x00 */ s32 order;
    /* 0x04 */ Object *obj;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 motion;
    /* 0x10 */ s32 flag;
    /* 0x14 */ s32 se;
} NameCoinPrcData;
extern void (*mbdCoinScatterFunc)(void);
Object *MBDModelLinkCreate(Object *);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
void MBDObjJumpStart(Object *, f32, f32);
void MBDObjJumpWait(Object *);
f32 MBDVecAngleGet(Vec *);
void *MBDPlayerVibrateObjCreate(s16, s16, s32);
void MBDPlayerVibrateObjKill(void *);
void MBDModelAnimCreate(s32, Vec *, Vec *, f32);
void HuSndSeVolSet(s16, s32);

// Forget the partner model pointers.
void Duel_ClearPartnerObjects(void) {
    s32 i, j;

    // TODO: unhardcode loop conditions
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            Duel_PartnerObjects[i][j] = NULL;
        }
    }
}

// Remove all partner models.
void MBDPartnerModelKillAll(void) {
    s32 i;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        MBDPartnerModelKill(i);
    }

    if (mbdPartnerProc != NULL) {
        omDelPrcObj(mbdPartnerProc);
        mbdPartnerProc = NULL;
    }
}

// partnerNo arg goes unused?
Object *MBDPartnerModelCreateDefault(s32 partnerNo) {
    return MBDPartnerModelCreate(7);
}

// Create a partner's model.
Object *MBDPartnerModelCreate(s32 partnerID) {
    Object *obj = MBDModelCreate(PartnersBaseStats[partnerID].unk_00, mbdPartnerMotionFileTbl[partnerID]);

    if (partnerID == PARTNER_BOO) {
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelTPLvlSet(obj->omObj1->model[0], 0xFF);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        Hu3DModelTPLvlSet(obj->omObj2->model[0], 0xFF);
    }

    MBDModelTempAllocFree(obj);
    return obj;
}

// Create the models of a player's partners.
void MBDPartnerModelInit(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (Duel_PartnerObjects[playerIndex][PARTNER_FRONT] != NULL) {
        MBDModelKill(Duel_PartnerObjects[playerIndex][PARTNER_FRONT]);
        Duel_PartnerObjects[playerIndex][PARTNER_FRONT] = NULL;
    }

    if (player->stats.partners.frontID != PARTNER_NONE) {
        if (player->stats.partners.frontID == PARTNER_PIRANHA_PLANT) {
            Duel_PartnerObjects[playerIndex][PARTNER_FRONT] = MBDPartnerModelCreateDefault(playerIndex);
        } else {
            Duel_PartnerObjects[playerIndex][PARTNER_FRONT] = MBDPartnerModelCreate(player->stats.partners.frontID);
        }
    }

    if (Duel_PartnerObjects[playerIndex][1] != NULL) {
        MBDModelKill(Duel_PartnerObjects[playerIndex][1]);
        Duel_PartnerObjects[playerIndex][1] = NULL;
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        if (player->stats.partners.backID == PARTNER_PIRANHA_PLANT) {
            Duel_PartnerObjects[playerIndex][PARTNER_BACK] = MBDPartnerModelCreateDefault(playerIndex);
        } else {
            Duel_PartnerObjects[playerIndex][PARTNER_BACK] = MBDPartnerModelCreate(player->stats.partners.backID);
        }
    }
}

// Make one partner's model again.
void MBDPartnerModelChange(s32 playerIndex, s32 partnerNo) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Object *partnerObj = Duel_PartnerObjects[playerIndex][partnerNo];
    s32 partnerID;

    if (partnerObj != NULL) {
        MBDModelKill(partnerObj);
        Duel_PartnerObjects[playerIndex][partnerNo] = NULL;
    }

    if (partnerNo == PARTNER_KOOPA) {
        partnerID = player->stats.partners.frontID;
    } else {
        partnerID = player->stats.partners.backID;
    }

    if (partnerID != PARTNER_NONE) {
        if (partnerID == PARTNER_PIRANHA_PLANT) {
            Duel_PartnerObjects[playerIndex][partnerNo] = MBDPartnerModelCreateDefault(playerIndex);
        } else {
            Duel_PartnerObjects[playerIndex][partnerNo] = MBDPartnerModelCreate(partnerID);
        }
    }
}

// Remove a player's partner models.
void MBDPartnerModelKill(s32 playerIndex) {
    s32 i;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        if (Duel_PartnerObjects[playerIndex][i] != NULL) {
            MBDModelKill(Duel_PartnerObjects[playerIndex][i]);
            Duel_PartnerObjects[playerIndex][i] = NULL;
        }
    }
}

// Remove models of partners that are gone.
void MBDPartnerEmptyCleanUp(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (player->stats.partners.frontID == PARTNER_NONE) {
        if (Duel_PartnerObjects[playerIndex][PARTNER_FRONT] != NULL) {
            MBDModelKill(Duel_PartnerObjects[playerIndex][PARTNER_FRONT]);
            Duel_PartnerObjects[playerIndex][PARTNER_FRONT] = NULL;
            MBDPartnerClear(playerIndex, PARTNER_FRONT);
        }
    }

    if (player->stats.partners.backID == PARTNER_NONE) {
        if (Duel_PartnerObjects[playerIndex][PARTNER_BACK] != NULL) {
            MBDModelKill(Duel_PartnerObjects[playerIndex][1]);
            Duel_PartnerObjects[playerIndex][PARTNER_BACK] = NULL;
            MBDPartnerClear(playerIndex, PARTNER_BACK);
        }
    }
}

// Give a player a partner with its starting values.
void MBDPartnerSet(s32 playerIndex, s32 partnerID, s32 frontOrBackIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    switch (frontOrBackIndex) {
        case PARTNER_FRONT:
            player->stats.partners.frontID = partnerID;
            player->stats.partners.frontPoweredUp = POWERUP_NONE;
            player->stats.partners.frontHp = PartnersBaseStats[partnerID].hp;
            player->stats.partners.frontCost = PartnersBaseStats[partnerID].cost;
            player->stats.partners.frontPower = PartnersBaseStats[partnerID].power;
            break;
        case PARTNER_BACK:
            player->stats.partners.backID = partnerID;
            player->stats.partners.backPoweredUp = POWERUP_NONE;
            player->stats.partners.backHp = PartnersBaseStats[partnerID].hp;
            player->stats.partners.backCost = PartnersBaseStats[partnerID].cost;
            player->stats.partners.backPower = PartnersBaseStats[partnerID].power;
            break;
    }

    if (player->stats.partners.frontID != PARTNER_NONE) {
        player->stats.partners.frontPower = PartnersBaseStats[player->stats.partners.frontID].power;
        player->stats.partners.frontCost = PartnersBaseStats[player->stats.partners.frontID].cost;
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        player->stats.partners.backPower = PartnersBaseStats[player->stats.partners.backID].power;
        player->stats.partners.backCost = PartnersBaseStats[player->stats.partners.backID].cost;
    }

    if (playerIndex == 0) {
        GWBoardFlagClear(0x12);
    } else {
        GWBoardFlagClear(0x13);
    }
}

// Remove a partner from a player.
void MBDPartnerClear(s32 playerIndex, s32 frontOrBackIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    switch (frontOrBackIndex) {
        case PARTNER_FRONT:
            player->stats.partners.frontID = PARTNER_NONE;
            player->stats.partners.frontPoweredUp = 0;
            player->stats.partners.frontHp = 0;
            player->stats.partners.frontCost = 0;
            player->stats.partners.frontPower = 0;
            break;
        case PARTNER_BACK:
            player->stats.partners.backID = PARTNER_NONE;
            player->stats.partners.backPoweredUp = 0;
            player->stats.partners.backHp = 0;
            player->stats.partners.backCost = 0;
            player->stats.partners.backPower = 0;
            break;
    }

    if (player->stats.partners.frontID != PARTNER_NONE) {
        player->stats.partners.frontPower = PartnersBaseStats[player->stats.partners.frontID].power * player->stats.partners.frontPoweredUp;
        player->stats.partners.frontCost = PartnersBaseStats[player->stats.partners.frontID].cost * player->stats.partners.frontPoweredUp;
    }
    if (player->stats.partners.backID != PARTNER_NONE) {
        player->stats.partners.backPower = PartnersBaseStats[player->stats.partners.backID].power * player->stats.partners.backPoweredUp;
        player->stats.partners.backCost = PartnersBaseStats[player->stats.partners.backID].cost * player->stats.partners.backPoweredUp;
    }

    // TODO: what are these flags?
    if (playerIndex == 0) {
        GWBoardFlagClear(0x12);
    } else {
        GWBoardFlagClear(0x13);
    }
}

// swaps front and back partners for playerIndex player
void Duel_SwapPartnerPositions(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    s32 frontID = player->stats.partners.frontID;
    s32 frontHP = player->stats.partners.frontHp;
    s32 frontPoweredUp = player->stats.partners.frontPoweredUp;
    s32 frontCost = player->stats.partners.frontCost;
    s32 frontPower = player->stats.partners.frontPower;
    Object *tempPartner;

    player->stats.partners.frontID = player->stats.partners.backID;
    player->stats.partners.frontHp = player->stats.partners.backHp;
    player->stats.partners.frontPoweredUp = player->stats.partners.backPoweredUp;
    player->stats.partners.frontCost = player->stats.partners.backCost;
    player->stats.partners.frontPower = player->stats.partners.backPower;

    player->stats.partners.backID = frontID;
    player->stats.partners.backHp = frontHP;
    player->stats.partners.backPoweredUp = frontPoweredUp;
    player->stats.partners.backCost = frontCost;
    player->stats.partners.backPower = frontPower;

    tempPartner = Duel_PartnerObjects[playerIndex][PARTNER_FRONT];
    Duel_PartnerObjects[playerIndex][PARTNER_FRONT] = Duel_PartnerObjects[playerIndex][PARTNER_BACK];
    Duel_PartnerObjects[playerIndex][PARTNER_BACK] = tempPartner;

    MBDPartnerPosSet(playerIndex);
    MBDStatusPartnerFrontSet(playerIndex);
    MBDStatusPartnerBackSet(playerIndex);
}

// Power up a player's partners.
void Duel_PowerUpPartners(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if ((player->stats.partners.frontID != PARTNER_NONE) && (player->stats.partners.frontPoweredUp == POWERUP_NONE)) {
        player->stats.partners.frontPoweredUp = 2;
        player->stats.partners.frontHp *= 2;
        player->stats.partners.frontCost *= 2;
        player->stats.partners.frontPower *= 2;
    }
    if ((player->stats.partners.backID != PARTNER_NONE) &&
        (player->stats.partners.backPoweredUp == POWERUP_NONE)) {
        player->stats.partners.backPoweredUp = 2;
        player->stats.partners.backHp *= 2;
        player->stats.partners.backCost *= 2;
        player->stats.partners.backPower *= 2;
    }
}

// Undo the partner power-up.
void Duel_PowerDownPartners(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if ((player->stats.partners.frontID != PARTNER_NONE) && (player->stats.partners.frontPoweredUp == POWERUP_ACTIVE)) {
        player->stats.partners.frontPoweredUp = POWERUP_NONE;
        player->stats.partners.frontHp = (player->stats.partners.frontHp + 1) / 2;
        player->stats.partners.frontCost = player->stats.partners.frontCost / 2;
        player->stats.partners.frontPower = player->stats.partners.frontPower / 2;
    }
    if ((player->stats.partners.backID != PARTNER_NONE) && (player->stats.partners.backPoweredUp == POWERUP_ACTIVE)) {
        player->stats.partners.backPoweredUp = POWERUP_NONE;
        player->stats.partners.backHp = (player->stats.partners.backHp + 1) / 2;
        player->stats.partners.backCost = player->stats.partners.backCost / 2;
        player->stats.partners.backPower = player->stats.partners.backPower / 2;
    }
}

// Get a player's partner model.
Object *MBDGetPlayerPartnerRef(s32 playerIndex, s32 frontOrBackIndex) {
    return Duel_PartnerObjects[playerIndex][frontOrBackIndex];
}

// Get the total salary of a player's partners.
s32 MBDPartnerCostTotalGet(s32 playerIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    s32 totalPartnerCost = 0;

    if (player->stats.partners.frontID != PARTNER_NONE) {
        totalPartnerCost = player->stats.partners.frontCost;
    }
    if (player->stats.partners.backID != PARTNER_NONE) {
        totalPartnerCost += player->stats.partners.backCost;
    }
    return totalPartnerCost;
}

// Set a partner's motion.
s32 MBDPartnerMotionSet(s32 playerIndex, s32 frontOrBackIndex, s16 arg2, u16 arg3) {
    s32 partnerCount = 0;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (playerIndex == CUR_PLAYER) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (frontOrBackIndex == PARTNER_FRONT) {
        if ((player->stats.partners.frontID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.frontID] != NULL)) {
            MBDMotionSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT], arg2, arg3);
            partnerCount++;
        }
    }

    if (frontOrBackIndex == PARTNER_BACK) {
        if ((player->stats.partners.backID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.backID] != NULL)) {
            MBDMotionSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK], arg2, arg3);
            partnerCount++;
        }
    }
    return partnerCount;
}

// Blend a partner to a motion.
s32 MBDPartnerMotionShiftSet(s32 playerIndex, s32 arg1, s16 arg2, s16 arg3, u16 arg4, u16 flags) {
    s32 partnerCount = 0;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    u16 flagsCopy = flags;

    if (playerIndex == CUR_PLAYER) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (arg1 == 0) {
        if ((player->stats.partners.frontID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.frontID] != NULL)) {
            if (player->stats.partners.frontID == PARTNER_THWOMP) {
                flagsCopy &= ~4;
            }
            MBDMotionShiftSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT], arg2, arg3, arg4, flagsCopy);
            partnerCount++;
        }
    }

    if (arg1 == 1) {
        if ((player->stats.partners.backID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.backID] != NULL)) {
            if (player->stats.partners.backID == PARTNER_THWOMP) {
                flags &= ~4;
            }
            MBDMotionShiftSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK], arg2, arg3, arg4, flags);
            partnerCount++;
        }
    }

    return partnerCount;
}

// Put the partners back to their idle motion.
void MBDPartnerMotionReset(s32 arg0) {
    Object *frontPartnerObj = Duel_PartnerObjects[arg0][PARTNER_FRONT];
    Object *backPartnerObj;

    if (frontPartnerObj != NULL) {
        Hu3DMotionClear(frontPartnerObj->omObj1->model[0]);
    }

    backPartnerObj = Duel_PartnerObjects[arg0][1];
    if (backPartnerObj != NULL) {
        Hu3DMotionClear(backPartnerObj->omObj1->model[0]);
    }
}

// Set the motion speed of the partners.
void MBDPartnerMotionSpeedSet(s32 playerIndex, f32 arg1) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (playerIndex == PARTNER_NONE) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (player->stats.partners.frontID != PARTNER_NONE) {
        Hu3DMotionSpeedSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT]->omObj1->model[0], arg1);
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        Hu3DMotionSpeedSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK]->omObj1->model[0], arg1);
    }
}

// Get the attacking and defending partners for one lane.
void MBDPartnerPairGet(s32 arg0, s32 *arg1, s32 *arg2) {
    GW_PLAYER *curPlayer = NULL;
    GW_PLAYER *opponent = NULL;
    s32 i;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        if (i == MBDGetCurrentPlayerIndex()) {
            curPlayer = MBDGetPlayerStruct(i);
        } else {
            opponent = MBDGetPlayerStruct(i);
        }
    }

    switch (arg0) {
        case 0:
            *arg1 = curPlayer->stats.partners.frontID;
            *arg2 = opponent->stats.partners.backID;
            return;
        case 1:
            *arg1 = curPlayer->stats.partners.backID;
            *arg2 = opponent->stats.partners.frontID;
            return;
        case 2:
            *arg1 = curPlayer->stats.partners.backID;
            *arg2 = opponent->stats.partners.backID;
            return;
        case 3:
            *arg1 = curPlayer->stats.partners.frontID;
            *arg2 = opponent->stats.partners.frontID;
            return;
    }
}

// what does this do? (arg4 is unused)
void MBDPartnerDamageAdjust(u32 partnerID, s32 arg1, s32 *damageAmount, s32 *arg3, s32 arg4) {
    *arg3 = 0;

    switch (partnerID) {
        case PARTNER_KOOPA:
        case PARTNER_GOOMBA:
        case PARTNER_TOAD:
        case PARTNER_BOO:
        case PARTNER_WHOMP:
        case PARTNER_SNIFIT:
        case PARTNER_PIRANHA_PLANT:
        case PARTNER_MR_BLIZZARD:
            break;
        case PARTNER_BOB_OMB:
            *damageAmount = -*damageAmount;
            break;
        case PARTNER_THWOMP:
            if (arg1 != -1) {
                *damageAmount = 100;
            } else {
                *damageAmount = 0;
            }
            break;
        case PARTNER_BABY_BOWSER:
            if (MBDRand(100.0f) < 40) {
                *damageAmount *= 3;
            } else {
                *damageAmount = 0;
            }
            break;
        case PARTNER_CHOMP:
            if (*damageAmount == 4) {
                *damageAmount = 0xCA;
            } else if (*damageAmount == 2) {
                *damageAmount = 0xC9;
            } else {
                *damageAmount = 0xC8;
            }
            break;
    }

    if (*damageAmount > 0) {
        if ((*damageAmount < 0xC8) || (*damageAmount >= 0xCA)) {
            if (*damageAmount != 0xCA) {
                if (arg1 != -1) {
                    // related to miss chance potentially? gets a 10% chance of something...
                    if (MBDRand(10.0f) == 0) {
                        *damageAmount = 0x12C;
                    }
                }
            }
        }
    }

    switch (arg1) {
        case 4:
            if (*damageAmount == 0xC8) {
                *arg3 = 1;
            } else if (*damageAmount == 0xC9) {
                *arg3 = 2;
            } else if (*damageAmount == 0xCA) {
                *arg3 = 4;
            } else {
                if ((*damageAmount > 0) && (*damageAmount != 0x64)) {
                    if (*damageAmount != 0x12C) {
                        *arg3 = *damageAmount;
                    }
                }
            }
            break;

        case -1:
            if ((*damageAmount > 0) && ((*damageAmount < 0xC8) || (*damageAmount >= 0xCA)) && (*damageAmount != 0xCA)) {
                *damageAmount = -*damageAmount;
            }
            break;
    }

    if ((*arg3 > 0) && ((*arg3 < 0xC8) || (*arg3 >= 0xCA)) && (*arg3 != 0xCA) && (MBDRand(10.0f) == 0)) {
        *arg3 = 0x12C;
    }
}

// Show a message about a partner.
void MBDPartnerMesShow(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp18[128];
    u8 sp98[32];
    s16 temp_v0;
    u8 spB8[32];
    s16 spD8[2];

    if (arg1 != 0) {
        HuWinStrConvert(sp98, arg1);
        HuWinInsertMesSizeSet((u32)sp98, 0);
    }
    if (arg2 != 0) {
        HuWinStrConvert(spB8, arg2);
        HuWinInsertMesSizeSet((u32)spB8, 1);
    }

    HuWinStrConvert(sp18, arg0);
    HuWinMesMaxSizeGet(1, spD8, (u32)sp18);
    temp_v0 = HuWinPortraitCreate(-1, 0xA0 - spD8[0] / 2, 0x78 - spD8[1] / 2, spD8[0], spD8[1], 0);

    if (arg1 != 0) {
        HuWinInsertMesSet(temp_v0, (u32)sp98, 0);
    }
    if (arg2 != 0) {
        HuWinInsertMesSet(temp_v0, (u32)spB8, 1);
    }

    HuWinMesSet(temp_v0, (u32)sp18, -1, -1);
    HuWinPortraitOpen(temp_v0);

    if (arg3 == -1) {
        MBDWinAnyInputWait(temp_v0);
    } else {
        MBDWinInputWait(temp_v0, arg3);
    }
    HuWinPortraitClose(temp_v0, 0);
    HuWinKill(temp_v0);
}

// Play out one partner attack.
void MBDPartnerAttackExec(s32 arg0) {
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    s32 sp24;
    s32 sp2C;
    s32 sp34;
    Object *sp3C;
    Object *sp44;
    s32 sp4C;
    s32 sp54;
    void (*temp_v0_10)(void);
    void (*temp_v0_9)(void);
    GW_PLAYER *opposingPlayer;
    GW_PLAYER *player;
    Object *temp_v0_6;
    Object *temp_v0_8;
    Process *temp_s6;
    s32 curPlayerIndex;
    s32 opposingPlayerIndex;
    s32 var_s0;
    s32 var_s1;
    s32 var_s5;
    s32 i;

    sp2C = 0;
    curPlayerIndex = MBDGetCurrentPlayerIndex();
    opposingPlayerIndex = curPlayerIndex ^ 1;
    player = MBDGetPlayerStruct(curPlayerIndex);
    opposingPlayer = MBDGetPlayerStruct(opposingPlayerIndex);
    temp_s6 = HuPrcCurrentGet();
    MBDBackTileReqOne();
    MBDPartnerAttackMotionReset();
    MBDPartnerPairGet(arg0, &sp18, &sp1C);

    if (sp18 == 0xA) {
        switch (arg0) {
            case 0:
                arg0 = 3;
                break;
            case 3:
                arg0 = 0;
                break;
            case 2:
                arg0 = 1;
                break;
            case 1:
                arg0 = 2;
                break;
        }
    }

    mbdPauseWork = arg0;
    MBDPartnerPairGet(arg0, &sp18, &sp1C);

    if (sp18 == (-1)) {
        HuPrcChildLink(temp_s6, MBDCameraZoomMotStart(1.0f));
        HuPrcChildWait();
        MBDDlgWinExecCenter(0x1E00);
        HuPrcChildLink(temp_s6, MBDCameraZoomMotStart(1.7f));
        HuPrcChildWait();
    } else {
        sp20 = 0;
        var_s5 = 0;
        sp34 = 0;
        sp4C = 0;
        var_s1 = 0;
        switch (arg0) {
            case 0:
                mbdPartnerDamagePtr = &player->stats.partners.frontHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerBackIdPtr = &player->stats.partners.frontID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.backID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.frontID;
                sp2C = player->stats.partners.frontPoweredUp;
                sp20 = player->stats.partners.frontPower;
                sp34 = 0;
                var_s5 = 1;
                break;
            case 2:
                mbdPartnerDamagePtr = &player->stats.partners.backHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerBackIdPtr = &player->stats.partners.backID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.backID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.frontID;
                sp2C = player->stats.partners.backPoweredUp;
                sp20 = player->stats.partners.backPower;
                sp34 = 1;
                var_s5 = 1;
                break;
            case 1:
                mbdPartnerDamagePtr = &player->stats.partners.backHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerBackIdPtr = &player->stats.partners.backID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.frontID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.backID;
                sp2C = player->stats.partners.backPoweredUp;
                sp20 = player->stats.partners.backPower;
                sp34 = 1;
                var_s5 = 0;
                break;
            case 3:
                mbdPartnerDamagePtr = &player->stats.partners.frontHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerBackIdPtr = &player->stats.partners.frontID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.frontID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.backID;
                sp2C = player->stats.partners.frontPoweredUp;
                sp20 = player->stats.partners.frontPower;
                sp34 = 0;
                var_s5 = 0;
                break;
        }

        sp3C = MBDGetPlayerPartnerRef(curPlayerIndex, sp34);
        sp44 = MBDGetPlayerPartnerRef(opposingPlayerIndex, var_s5);
        mbItemBtnF = 0;
        var_s0 = 0x7F;
        HuPrcChildLink(temp_s6, MBDCameraZoomMotStart(1.0f));

        while (HuPrcChildGet(temp_s6) != 0) {
            HuSndMusVolSet(D_800CDBC8_main, var_s0);
            var_s0 = ((var_s0 - 5) > 0) ? (var_s0 - 5) : (0);
            HuPrcVSleep();
        }

        HuSndMusPause(D_800CDBC8_main);
        HuSndMusVolSet(D_800CDBC8_main, 0x7F);
        sp54 = HuAudSubSeqPlay(0x17);
        MBDPlayerVibrate(0, 2);
        MBDPlayerVibrate(1, 2);
        HuPrcChildLink(temp_s6, MBDTurnStartLogoCreate());
        HuPrcChildWait();
        HuPrcChildLink(temp_s6, MBDCameraZoomMotStart(3.0f));
        HuPrcChildWait();
        MBDStatusFlipOut(-1);
        HuVecCopy3F(&mbdSavedPlayerPos, &player->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&mbdSavedPlayerPos);
        HuPrcChildLink(temp_s6, MBDPosMoveCreate(&mbdSavedPlayerPos, &sp3C->coords, &mbdSavedPlayerPos, 4.0f));
        HuPrcChildWait();
        MBDCameraFocusVecSet(&sp3C->coords);
        MBDPartnerDamageAdjust(sp18, sp1C, &sp20, &sp24, sp2C);
        mbdPartnerCoinGain = 0;
        mbdPartnerCoinLoss = 0;

    loop_38:
        if (opposingPlayer->star != 0) {
            if (sp20 == 0x12C) {
                sp20 = 0;
                var_s1 |= 8;
            } else if (sp20 == 0xC8) {
                opposingPlayer->star--;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }
                *mbdPartnerEnemyFrontHpPtr -= 1;
                *mbdPartnerEnemyBackHpPtr -= 1;
                sp20 = 0;
                var_s1 |= 4;
            } else if (sp20 == 0xC9) {

                opposingPlayer->star -= 2;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }

                *mbdPartnerEnemyFrontHpPtr -= 2;
                if ((*mbdPartnerEnemyFrontHpPtr) < 0) {
                    *mbdPartnerEnemyFrontHpPtr = 0;
                }

                *mbdPartnerEnemyBackHpPtr -= 2;
                if ((*mbdPartnerEnemyBackHpPtr) < 0) {
                    *mbdPartnerEnemyBackHpPtr = 0;
                }

                sp20 = 0;
                var_s1 |= 0x10;
            } else if (sp20 == 0xCA) {
                opposingPlayer->star -= 4;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }

                *mbdPartnerEnemyFrontHpPtr -= 4;
                if ((*mbdPartnerEnemyFrontHpPtr) < 0) {
                    *mbdPartnerEnemyFrontHpPtr = 0;
                }

                *mbdPartnerEnemyBackHpPtr -= 4;
                if ((*mbdPartnerEnemyBackHpPtr) < 0) {
                    *mbdPartnerEnemyBackHpPtr = 0;
                }
                sp20 = 0;
                var_s1 |= 0x20;
            } else if (sp20 < 0) {
                opposingPlayer->star += sp20;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }

                mbdPartnerCoinLoss = -sp20;
                sp20 = 0;
                var_s1 |= 2;
            } else if (sp20 > 0) {
                *mbdPartnerEnemyFrontHpPtr -= sp20;
                if ((*mbdPartnerEnemyFrontHpPtr) < 0) {
                    mbdPartnerCoinGain = (*mbdPartnerEnemyFrontHpPtr) + sp20;
                    if (sp20 != 0x64) {
                        sp20 = *mbdPartnerEnemyFrontHpPtr;
                    } else {
                        sp20 = 0;
                    }
                    *mbdPartnerEnemyFrontHpPtr = 0;
                } else {
                    mbdPartnerCoinGain = sp20;
                    sp20 = 0;
                }
                var_s1 |= 1;
                goto loop_38;
            }

            mbdPartnerResultF = 0;

            if (opposingPlayer->star <= 0) {
                mbdPartnerResultF = 1;
            }

            if ((*mbdPartnerEnemyFrontHpPtr) <= 0) {
                if (sp24 == 0) {
                    mbdPartnerResultF |= 8;
                    mbdPartnerResultF |= 2 << var_s5;
                } else {
                    mbdPartnerResultF |= 0x10;
                }
            }

            if ((*mbdPartnerEnemyBackHpPtr) <= 0) {
                mbdPartnerResultF |= 2 << (var_s5 ^ 1);
            }

            for (i = 255; i > 64; i -= 16) {
                MBDBackTPLvlSet(i);
                HuPrcVSleep();
            }

            MBDBackTPLvlSet(0x40);
            HuPrcChildLink(temp_s6, MBDDicePanelCreate(curPlayerIndex, *mbdPartnerBackIdPtr, &player->player_obj->coords, &opposingPlayer->player_obj->coords, 1));
            temp_v0_6 = MBDModelCreate(0x36, 0);
            HuVecCopy3F(&temp_v0_6->coords, &sp3C->coords);
            Hu3DMotionAttrChange(temp_v0_6->omObj1->model[0], 2, 0);
            HuAudFXPlay(0x1CC);
            MBDModelMotionWait(temp_v0_6);
            MBDModelKill(temp_v0_6);
            HuPrcChildWait();

            if (curPlayerIndex == 0) {
                if (GWBoardFlagCheck(0x12) != 0) {
                    HuAudFXPlay(0x20E);
                }
            } else if (GWBoardFlagCheck(0x13) != 0) {
                HuAudFXPlay(0x20E);
            }

            MBDCoinScatterInit();

            if (PartnersBaseStats[*mbdPartnerBackIdPtr].func1 != 0) {
                mbdPartnerResultId2 = (mbdPartnerEnemyFrontIdPtr == 0) ? (-1) : (*mbdPartnerEnemyFrontIdPtr);
                mbdPartnerResultId1 = (mbdPartnerEnemyBackIdPtr == 0) ? (-1) : (*mbdPartnerEnemyBackIdPtr);
                PartnersBaseStats[*mbdPartnerBackIdPtr].func1(curPlayerIndex, opposingPlayerIndex, sp3C, sp44, var_s1, sp2C);
            }

            MBDCoinScatterClose();
            mbdPartnerCoinGain = 0;
            mbdPartnerCoinLoss = 0;

        loop_99:
            if (player->star != 0) {
                if (sp24 == 0x12C) {
                    sp24 = 0;
                    sp4C |= 8;
                } else if (sp24 < 0) {
                    player->star += (u8)sp24;
                    if (player->star < 0) {
                        player->star = 0;
                    }
                    mbdPartnerCoinLoss = -sp24;
                    sp24 = 0;
                    sp4C |= 2;
                } else if (sp24 > 0) {
                    *mbdPartnerDamagePtr -= sp24;
                    if ((*mbdPartnerDamagePtr) < 0) {
                        mbdPartnerCoinGain = (*mbdPartnerDamagePtr) + sp24;
                        sp24 = *mbdPartnerDamagePtr;
                        *mbdPartnerDamagePtr = 0;
                    } else {
                        mbdPartnerCoinGain = sp24;
                        sp24 = 0;
                    }
                    sp4C |= 1;
                    goto loop_99;
                }

                mbdPartnerAttackedF = 0;
                if (player->star <= 0) {
                    mbdPartnerAttackedF = 1;
                }

                if ((*mbdPartnerDamagePtr) <= 0) {
                    mbdPartnerAttackedF |= 8;
                    mbdPartnerAttackedF |= 2 << sp34;
                }

                if (sp4C != 0) {
                    HuVecCopy3F(&mbdSavedPlayerPos, MBDFocusPlayerGet());
                    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
                    MBDCameraFocusModeSet(4);
                    HuPrcChildLink(temp_s6, MBDPosMoveCreate(&mbdSavedPlayerPos, &sp44->coords, &mbdSavedPlayerPos, 4.0f));
                    HuPrcChildWait();
                    MBDCameraFocusVecSet(&sp44->coords);
                    HuPrcChildLink(temp_s6, MBDDicePanelCreate(opposingPlayerIndex, *mbdPartnerEnemyFrontIdPtr, &opposingPlayer->player_obj->coords, &player->player_obj->coords, 0));
                    temp_v0_8 = MBDModelCreate(0x36, 0);
                    HuVecCopy3F(&temp_v0_8->coords, &sp44->coords);
                    Hu3DMotionAttrChange(temp_v0_8->omObj1->model[0], 2, 0);
                    HuAudFXPlay(0x1CC);
                    MBDModelMotionWait(temp_v0_8);
                    MBDModelKill(temp_v0_8);
                    HuPrcChildWait();
                    switch (arg0) {
                        case 0:
                            arg0 = 1;
                            break;
                        case 3:
                            arg0 = 3;
                            break;
                        case 2:
                            arg0 = 2;
                            break;
                        case 1:
                            arg0 = 0;
                            break;
                    }

                    mbdPauseWork = arg0;
                    MBDCoinScatterInit();

                    if (((*mbdPartnerEnemyFrontIdPtr) != (-1)) && (PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2 != 0)) {
                        s8 temp = *mbdPartnerBackIdPtr;
                        mbdPartnerResultId2 = !(temp) == 0 ? temp : -1;
                        mbdPartnerResultId1 = -1;
                        PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2(opposingPlayerIndex, curPlayerIndex, sp44, sp3C, sp4C, sp2C + 0x10);
                    }
                    MBDCoinScatterClose();
                }

                if ((*mbdPartnerBackIdPtr) != (-1)) {
                    temp_v0_9 = PartnersBaseStats[*mbdPartnerBackIdPtr].func3;
                    if (temp_v0_9 != 0) {
                        temp_v0_9();
                    }
                }

                if ((*mbdPartnerEnemyFrontIdPtr) != (-1)) {
                    temp_v0_10 = PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func4;
                    if (temp_v0_10 != 0) {
                        temp_v0_10();
                    }
                }

                if ((*mbdPartnerDamagePtr) <= 0) {
                    *mbdPartnerBackIdPtr = -1;
                    *mbdPartnerDamagePtr = 0;
                    MBDPartnerEmptyCleanUp(curPlayerIndex);
                    MBDStatusPartnerFrontHide(curPlayerIndex);
                    MBDStatusPartnerBackHide(curPlayerIndex);
                }

                if ((*mbdPartnerEnemyFrontHpPtr) <= 0) {
                    *mbdPartnerEnemyFrontIdPtr = -1;
                    *mbdPartnerEnemyFrontHpPtr = 0;
                    MBDPartnerEmptyCleanUp(opposingPlayerIndex);
                    MBDStatusPartnerFrontHide(opposingPlayerIndex);
                    MBDStatusPartnerBackHide(opposingPlayerIndex);
                }

                if ((*mbdPartnerEnemyBackHpPtr) <= 0) {
                    *mbdPartnerEnemyBackIdPtr = -1;
                    *mbdPartnerEnemyBackHpPtr = 0;
                    MBDPartnerEmptyCleanUp(opposingPlayerIndex);
                    MBDStatusPartnerFrontHide(opposingPlayerIndex);
                    MBDStatusPartnerBackHide(opposingPlayerIndex);
                }

                for (i = 64; i < 255; i += 16) {
                    MBDBackTPLvlSet(i);
                    HuPrcVSleep();
                }

                MBDBackTPLvlSet(0xFF);
                MBDStatusFlipIn(-1);
                HuVecCopy3F(&mbdSavedPlayerPos, MBDFocusPlayerGet());
                MBDCameraFocusVecSet(&mbdSavedPlayerPos);
                MBDCameraFocusModeSet(4);
                HuPrcChildLink(temp_s6, MBDPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos, 4.0f));
                HuPrcChildWait();
                MBDCameraFocusModeSet(1);
                mbItemBtnF = 1;
            }
        }

        if (sp54 != (-1)) {
            HuSndMusFadeOut(sp54, 0x1E);
            HuSndMusResume(D_800CDBC8_main, 0x5A);
        }
    }

    MBDPartnerAttackMotionKill();
    MBDBackTileReqAll();
}

// Animate one coin knocked out by an attack.
void sMBDCoinScatterProc(void) {
    Object *objs[12];
    Vec targets[12];
    NameCoinPrcData *data = HuPrcCurrentGet()->user_data;
    s32 order = data->order;
    Object *obj = data->obj;
    s32 count = data->count;
    s32 motion = data->motion;
    s32 flag = data->flag;
    s32 se = data->se;
    f32 angles[12] = { 45.0f, -45.0f, 135.0f, 225.0f, 90.0f, 270.0f, 180.0f, 0.0f, 60.0f, -30.0f, 150.0f, 240.0f };
    f32 r = 10.0f;
    Vec2f pos;
    void *win;
    Process *proc;
    s32 i;
    f32 angle;
    f32 x;
    UnkBoard4 *spr;
    s32 small;
    s32 tens;
    void *file;
    s32 n;

    win = NULL;
    proc = HuPrcCurrentGet();
    while (order != mbdCoinScatterTurn) {
        HuPrcVSleep();
    }
    if (mbdCoinScatterFunc != NULL) {
        mbdCoinScatterFunc();
    }
    HuPrcChildLink(proc, MBDPosMoveCreate(&mbdCoinScatterCameraPos, &obj->coords, &mbdCoinScatterCameraPos, 4.0f));
    HuPrcChildWait();
    if ((motion != -1) & (count != -1)) {
        MBDMotionSet(obj, motion, 0);
    }
    if (count != -1) {
        for (i = 0; i < count; i++) {
            objs[i] = MBDModelLinkCreate(mbdCoinScatterModel);
            HuVecCopy3F(&objs[i]->coords, &obj->coords);
            sincosdf(-45.0f, &HmfModelData[objs[i]->omObj1->model[0]].mtx[6], &HmfModelData[objs[i]->omObj1->model[0]].mtx[5]);
            HmfModelData[objs[i]->omObj1->model[0]].mtx[9] = -HmfModelData[objs[i]->omObj1->model[0]].mtx[6];
            HmfModelData[objs[i]->omObj1->model[0]].mtx[10] = HmfModelData[objs[i]->omObj1->model[0]].mtx[5];
            HmfModelData[objs[i]->omObj1->model[0]].mtx[1] =
                HmfModelData[objs[i]->omObj1->model[0]].mtx[2] =
                    HmfModelData[objs[i]->omObj1->model[0]].mtx[3] =
                        HmfModelData[objs[i]->omObj1->model[0]].mtx[4] =
                            HmfModelData[objs[i]->omObj1->model[0]].mtx[7] =
                                HmfModelData[objs[i]->omObj1->model[0]].mtx[8] =
                                    HmfModelData[objs[i]->omObj1->model[0]].mtx[11] =
                                        HmfModelData[objs[i]->omObj1->model[0]].mtx[12] =
                                            HmfModelData[objs[i]->omObj1->model[0]].mtx[13] =
                                                HmfModelData[objs[i]->omObj1->model[0]].mtx[14] = 0.0f;
            HmfModelData[objs[i]->omObj1->model[0]].mtx[0] =
                HmfModelData[objs[i]->omObj1->model[0]].mtx[15] = 1.0f;
        }
    }
    if (se == -1) {
        if (obj == GwPlayer[0].player_obj) {
            CharFXPlayPlayer(0x286, 0);
            win = MBDPlayerVibrateObjCreate(0, 4, 6);
        } else if (obj == GwPlayer[1].player_obj) {
            CharFXPlayPlayer(0x286, 1);
            win = MBDPlayerVibrateObjCreate(1, 4, 6);
        }
    } else {
        s32 seTbl[12] = { 0x25A, 0x25B, 0x29A, 0x256, 0x257, 0x25D, 0x2A3, 0x2A4, 0x2A2, 0x258, 0x2A5, 0x2A0 };

        if (se >= 0 && se < 12) {
            s16 h = HuAudFXPlay(seTbl[se]);

            if (se == 2) {
                HuSndSeVolSet(h, 0x77);
            }
        }
    }
    if (count != -1) {
        for (i = 0; i < count; i++) {
            MBDObjJumpStart(objs[i], 5.0f, -1.0f);
            angle = MBDVecAngleGet(&objs[i]->rot);
            x = objs[i]->coords.x + sindf(angle + angles[i]) * r;
            HuVecCopyXYZ(&targets[i], x, objs[i]->coords.y, objs[i]->coords.z + cosdf(angle + angles[i]) * r);
            HuPrcChildLink(proc, MBDPlayerPosMoveCreate(&objs[i]->coords, &targets[i], &objs[i]->coords, 30));
        }
        MBDObjJumpWait(objs[0]);
        for (i = 0; i < count; i++) {
            MBDObjJumpStart(objs[i], 2.5f, -0.5f);
        }
        MBDObjJumpWait(objs[0]);
        for (i = 0; i < count; i++) {
            MBDObjJumpStart(objs[i], 1.0f, -0.2f);
        }
        MBDObjJumpWait(objs[0]);
        HuPrcChildWait();
        for (i = 0; i < count; i++) {
            MBDModelKill(objs[i]);
        }
    }
    if (win != NULL) {
        MBDPlayerVibrateObjKill(win);
    }
    if (count != -1) {
        s32 seTbl2[4] = { 0x208, 0x209, 0x20A, 0x20B };

        n = (count - 1) / 3;
        if (n < 0) {
            n = 0;
        }
        if (n >= 4) {
            n = 3;
        }
        i = 0;
        HuAudFXPlay(seTbl2[n]);
        MBDCamera3Dto2D(&obj->coords, &pos);
        spr = MBDSprSetCreate(4, 2);
        small = count < 10;
        for (; i < 4; i++) {
            if (i == 0) {
                file = DataRead(0x130132);
            } else {
                file = DataRead(0x1300CF);
            }
            spr->unk_0C[i] = HuSprResRead(file);
            DataClose(file);
            switch (i) {
                case 0:
                    HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], 0);
                    break;
                case 1:
                    HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], 12);
                    break;
                case 2:
                    if (!small) {
                        HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], count / 10);
                    } else {
                        HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], count);
                    }
                    break;
                case 3:
                    if (!small) {
                        HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], count % 10);
                    } else {
                        HuSprResSet(spr->unk_0A, i, spr->unk_0C[i], 0);
                        HuSprAttrSet(spr->unk_0A, i, 0x8000);
                    }
                    break;
            }
            HuSprPriSet(spr->unk_0A, i, 0x2010 - i);
            HuSprAttrSet(spr->unk_0A, i, 0);
            if (i == 0) {
                HuSprPosSet(spr->unk_0A, 0, pos.x, pos.y);
            } else if (!small) {
                HuSprPosSet(spr->unk_0A, i, (i - 1) * 10 - 10, 0);
            } else {
                HuSprPosSet(spr->unk_0A, i, (i - 1) * 10 - 5, 0);
            }
        }
        for (i = 0; i < 30; i++) {
            HuSprPosSet(spr->unk_0A, 0, pos.x, pos.y - i);
            HuPrcVSleep();
        }
        MBDSprSetKill(spr);
    }
    if (flag != 0 && !(flag & 1)) {
        MBDPartnerAttackMotionSet(obj, 2, 0);
        MBDModelMotionWait(obj);
        {
            Vec ofs[3] = { { 0.0f, 0.5f, 0.0f }, { -0.5f, 0.5f, 0.0f }, { 0.5f, 0.5f, 0.0f } };

            for (i = 0; i < 3; i++) {
                MBDModelAnimCreate(0x4E, &obj->coords, &ofs[i], 2.0f);
            }
        }
        HuPrcVSleep();
        HuAudFXPlay(0x1CB);
        MBDModelDispOff(obj);
        Hu3DMotionClear(obj->omObj1->model[0]);
        HuPrcSleep(40);
    } else {
        MBDMotionSet(obj, -1, 2);
    }
    mbdCoinScatterNum--;
    mbdCoinScatterTurn++;
    omDelPrcObj(NULL);
}

// Set up the flying coins.
void MBDCoinScatterInit(void) {
    Object *temp_v0;

    mbdCoinScatterNum = 0;
    mbdCoinScatterTurn = 0;
    temp_v0 = MBDModelCreate(0x3C, 0);
    mbdCoinScatterModel = temp_v0;
    MBDModelTempAllocFree(temp_v0);
    MBDModelDispOff(mbdCoinScatterModel);
}

// Add one flying coin.
Process *MBDCoinScatterCreate(s32 arg0, s32 arg1, s16 *arg2, f32 *arg3, f32 *arg4) {
    Process *temp_v0;
    u8 *temp_a0;
    UnkBoard5 *temp_v0_2;

    temp_v0 = omAddPrcObj(sMBDCoinScatterProc, 0, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkBoard5));
    temp_v0->user_data = temp_v0_2;
    temp_a0 = mbdCoinScatterNum;
    mbdCoinScatterNum++;
    temp_v0_2->unk_00 = temp_a0;
    temp_v0_2->unk_04 = arg0;
    temp_v0_2->unk_08 = arg1;
    temp_v0_2->unk_0C = arg2;
    temp_v0_2->unk_10 = arg3;
    temp_v0_2->unk_14 = arg4;
    return temp_v0;
}

// Aim the camera for the flying coins.
void MBDCoinScatterCameraSet(Vec *arg0) {
    HuVecCopy3F(&mbdCoinScatterCameraPos, arg0);
    MBDCameraFocusVecSet(&mbdCoinScatterCameraPos);
}

// Wait for the coins, then free them.
void MBDCoinScatterClose(void) {
    while (mbdCoinScatterNum != 0) {
        HuPrcVSleep();
    }
    MBDModelKill(mbdCoinScatterModel);
}

// Set the attack functions of every partner.
void MBDPartnerFuncSet(PartnerFunc *arg0, PartnerFunc *arg1) {
    s32 i;

    for (i = 0; i < 12; i++) {
        PartnersBaseStats[i].func1 = arg0[i];
    }

    for (i = 0; i < 12; i++) {
        PartnersBaseStats[i].func2 = arg1[i];
    }
}

// Load a partner's motions.
void MBDPartnerMotionLoad(s32 arg0) {
    s32 *var_s1;
    s32 i;

    var_s1 = mbdPartnerMotionTbl[arg0];
    if (var_s1 == NULL) {
        mbdPartnerMotionNum = 0;
        return;
    }

    mbdPartnerMotionNum = *var_s1++;

    for (i = 0; i < mbdPartnerMotionNum; i++) {
        mbdPartnerMotions[i] = Hu3DMotionCreate(DataRead(*var_s1++), 8);
    }
}

// Show or hide the item icons.
void MBDStatusItemDispSetAll(void) {
    s32 i;

    for (i = 0; i < mbdPartnerMotionNum; i++) {
        Hu3DMotionKill(mbdPartnerMotions[i]);
    }
}

// Play a loaded partner motion.
void MBDPartnerMotionPlay(Object *arg0, s16 arg1, s16 arg2) {
    if (arg1 <= mbdPartnerMotionNum) {
        Hu3DMotionSet(arg0->omObj1->model[0], mbdPartnerMotions[arg1]);
        Hu3DMotionAttrChange(arg0->omObj1->model[0], -1, arg2);
    }
}

// Blend to a loaded partner motion.
void MBDPartnerMotionPlayShift(Object *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    Hu3DMotionShiftSet(arg0->omObj1->model[0], mbdPartnerMotions[arg1], arg2, arg3, arg4);
}

// Clear the attack motion counts.
void MBDPartnerAttackMotionReset(void) {
    mbdPartnerAttackMotionNum = 0;
    mbdPartnerAttackMotionBusy = 0;
}

// Load a partner's attack motions.
void MBDPartnerAttackMotionLoad(s32 arg0) {
    s32 *var_s1;
    s32 i;

    var_s1 = mbdPartnerAttackMotionTbl[arg0];
    if (var_s1 == NULL) {
        mbdPartnerAttackMotionNum = 0;
        return;
    }

    mbdPartnerAttackMotionNum = *var_s1++;

    for (i = 0; i < mbdPartnerAttackMotionNum; i++) {
        mbdPartnerAttackMotions[i] = Hu3DMotionCreate(DataRead(*var_s1++), 8);
    }
}

// Free the attack motions.
void MBDPartnerAttackMotionKill(void) {
    s32 i;

    while (mbdPartnerAttackMotionBusy != 0) {
        HuPrcVSleep();
    }

    for (i = 0; i < mbdPartnerAttackMotionNum; i++) {
        Hu3DMotionKill(mbdPartnerAttackMotions[i]);
    }
}

// Play an attack motion.
void MBDPartnerAttackMotionPlay(Object *arg0, s16 arg1, u16 arg2) {
    if (arg1 < mbdPartnerAttackMotionNum) {
        Hu3DMotionSet(arg0->omObj1->model[0], mbdPartnerAttackMotions[arg1]);
        Hu3DMotionAttrChange(arg0->omObj1->model[0], -1, arg2);
    }
}

// Set a motion, loading the attack set if needed.
void MBDPartnerAttackMotionSet(Object *arg0, s32 arg1, s32 arg2) {
    if (arg0->unk8 == 0x2C) {
        if (mbdPartnerAttackMotionNum == 0) {
            MBDPartnerAttackMotionLoad(7);
        }
        MBDPartnerAttackMotionPlay(arg0, arg1 - 1, arg2);
        return;
    }
    MBDMotionSet(arg0, arg1, arg2);
}

// hide item icons
void MBDPartnerDamageTargetClear(void) {
    *mbdPartnerDamagePtr = 0;
}

// Does nothing.
void MBDStub4(void) {
}

// Ask a player to choose between two partners.
void sMBDPartnerChoiceProc(void) {
    s16 sp18[2];
    u16 sp36;
    s32 sp3C;
    UnkBoard4 *temp_s4;
    u16 *temp_s1;
    s32 temp_fp;
    s32 temp_s7;
    s32 var_s3;
    u8 playerPad;
    void *temp_v0_2;
    s32 playerIndex = (s32)HuPrcCurrentGet()->user_data;
    const s32 sp20[3] = { 0x001300D3, 0x001300D2, 0x001300D4 };
    s32 i;

    playerPad = GwPlayer[playerIndex].pad;
    var_s3 = 0;
    HuWinSizeTabSet(0x78);
    HuWinMesRangeSizeGet(sp18, 0x4F00, 0x4F0A);
    sp36 = HuWinPortraitCreate(mbdPartnerChoiceSpeaker[0], 0xA0 - sp18[0] / 2, 0x3C, sp18[0], sp18[1], 0);
    HuWinTabSet(sp36, 0x78);
    HuWinBGColSet(sp36, 1, 0xB9, 0xE7);
    HuWinMesSet(sp36, mbdPartnerChoiceMes[0], -1, -1);
    HuWinPortraitOpen(sp36);
    temp_s4 = MBDSprSetCreate(3, 2);

    for (i = 0; i < 3; i++) {
        temp_v0_2 = DataRead(sp20[i]);
        temp_s4->unk_0C[i] = HuSprResRead(temp_v0_2);
        DataClose(temp_v0_2);
        HuSprResSet(temp_s4->unk_0A, i, temp_s4->unk_0C[i], 0);
        HuSprPriSet(temp_s4->unk_0A, i, 1U);
        HuSprAttrSet(temp_s4->unk_0A, i, 0U);
        if (i == 0) {
            HuSprPosSet(temp_s4->unk_0A, 0, 0xA0, 0x7E);
        } else {
            HuSprPosSet(temp_s4->unk_0A, i, 0, i * 0xE);
        }
    }

    sp3C = MBDHelpWinPosCreate(0x10, 0xA0, 0);
    temp_fp = MBDHelpWinPosCreate(0x11, 0xAE, 0);
    temp_s7 = MBDHelpWinPosCreate(4, 0xBC, 0);

    while (1) {
        if (D_800C9520_main[playerPad] & B_BUTTON) {
            break;
        }
        if (D_800D0590_main[playerPad] & 1) {
            var_s3++;
            var_s3 %= 12;
            HuWinMesClear(sp36);
            HuWinMesSet(sp36, mbdPartnerChoiceMes[var_s3], -1, -1);
            HuWinPortraitChange(sp36, mbdPartnerChoiceSpeaker[var_s3]);
        }
        if (D_800D0590_main[playerPad] & 2) {
            var_s3--;
            if (var_s3 < 0) {
                var_s3 = 0xB;
            }
            HuWinMesClear(sp36);
            HuWinMesSet(sp36, mbdPartnerChoiceMes[var_s3], -1, -1);
            HuWinPortraitChange(sp36, mbdPartnerChoiceSpeaker[var_s3]);
        }
        HuPrcVSleep();
    }

    MBDSprSetKill(temp_s4);
    MBDHelpWinKill(sp3C);
    MBDHelpWinKill(temp_fp);
    MBDHelpWinKill(temp_s7);
    HuWinPortraitClose(sp36, 0);
    HuWinKill(sp36);
    omDelPrcObj(0);
}

// Run the partner choice and wait.
void MBDPartnerChoiceExec(void *arg0) {
    Process *curProcess;
    Process *newProcess;

    curProcess = HuPrcCurrentGet();
    newProcess = omAddPrcObj(sMBDPartnerChoiceProc, 0x1005, 0, 0);
    newProcess->user_data = arg0;
    omPrcSetStatBit(newProcess, 0x80);
    HuPrcChildLink(curProcess, newProcess);
    HuPrcChildWait();
}

// Ask how many coins to use.
void MBDDuelCoinChoiceExec(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object *ref1;
    Object *ref2;
    s32 prize;
    Process *proc;
    GW_PLAYER *player;
    GW_PLAYER *opp;
    Object *obj;
    Object *obj2;
    s32 oppIndex;
    s32 flags;
    s32 flags2;
    s32 i;

    oppIndex = arg0 ^ 1;
    player = MBDGetPlayerStruct(arg0);
    opp = MBDGetPlayerStruct(oppIndex);
    flags2 = 0;
    proc = HuPrcCurrentGet();
    mbdPartnerCoinLoss = arg3;
    mbdPartnerCoinGain = arg4;
    flags = (arg3 != 0) * 2;
    if (arg4 != 0) {
        flags |= 1;
    }
    if (flags == 0 && arg5 != -1 && arg6 != -1) {
        flags |= 8;
    }
    if (arg5 > 0) {
        flags2 |= 2;
    }
    if (arg6 > 0) {
        flags2 |= 1;
    }
    MBDPartnerAttackMotionReset();
    if (arg1 == 0) {
        mbdPartnerDamagePtr = &player->stats.partners.frontHp;
        mbdPartnerBackIdPtr = &player->stats.partners.frontID;
        prize = player->stats.partners.frontPoweredUp;
    } else {
        mbdPartnerDamagePtr = &player->stats.partners.backHp;
        mbdPartnerBackIdPtr = &player->stats.partners.backID;
        prize = player->stats.partners.backPoweredUp;
    }
    if (arg2 == 0) {
        mbdPartnerEnemyFrontHpPtr = &opp->stats.partners.frontHp;
        mbdPartnerEnemyFrontIdPtr = &opp->stats.partners.frontID;
        mbdPartnerEnemyBackHpPtr = &opp->stats.partners.backHp;
        mbdPartnerEnemyBackIdPtr = &opp->stats.partners.backID;
    } else if (arg2 == 1) {
        mbdPartnerEnemyFrontHpPtr = &opp->stats.partners.backHp;
        mbdPartnerEnemyFrontIdPtr = &opp->stats.partners.backID;
        mbdPartnerEnemyBackHpPtr = &opp->stats.partners.frontHp;
        mbdPartnerEnemyBackIdPtr = &opp->stats.partners.frontID;
    } else {
        mbdPartnerEnemyFrontHpPtr = NULL;
        mbdPartnerEnemyFrontIdPtr = NULL;
        mbdPartnerEnemyBackHpPtr = NULL;
        mbdPartnerEnemyBackIdPtr = NULL;
    }
    ref1 = MBDGetPlayerPartnerRef(arg0, arg1);
    ref2 = MBDGetPlayerPartnerRef(oppIndex, arg2);
    HuPrcChildLink(proc, MBDCameraZoomMotStart(3.0f));
    HuPrcChildWait();
    MBDStatusFlipOut(-1);
    HuVecCopy3F(&mbdSavedPlayerPos, &player->player_obj->coords);
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
    HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &ref1->coords, &mbdSavedPlayerPos, 4.0f));
    HuPrcChildWait();
    MBDCameraFocusVecSet(&ref1->coords);
    if (arg4 == 200) {
        *mbdPartnerEnemyFrontHpPtr -= 1;
        *mbdPartnerEnemyBackHpPtr -= 1;
        opp->star -= 1;
    } else {
        if (mbdPartnerEnemyFrontHpPtr != NULL) {
            *mbdPartnerEnemyFrontHpPtr -= arg4;
        }
        opp->star -= arg3;
    }
    if (arg6 > 0) {
        mbdPartnerDamagePtr -= arg6;
    }
    if (arg5 > 0) {
        player->star -= arg5;
    }
    for (i = 255; i > 64; i -= 16) {
        MBDBackTPLvlSet(i);
        HuPrcVSleep();
    }
    MBDBackTPLvlSet(0x40);
    HuPrcChildLink(proc, MBDDicePanelCreate(arg0, *mbdPartnerBackIdPtr, &player->player_obj->coords, &opp->player_obj->coords, 1));
    obj = MBDModelCreate(0x36, 0);
    HuVecCopy3F(&obj->coords, &ref1->coords);
    Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 0);
    HuAudFXPlay(0x1CC);
    MBDModelMotionWait(obj);
    MBDModelKill(obj);
    HuPrcChildWait();
    MBDCoinScatterInit();
    if (PartnersBaseStats[*mbdPartnerBackIdPtr].func1 != 0) {
        mbdPartnerResultId2 = (mbdPartnerEnemyFrontIdPtr == 0) ? (-1) : (*mbdPartnerEnemyFrontIdPtr);
        mbdPartnerResultId1 = (mbdPartnerEnemyBackIdPtr == 0) ? (-1) : (*mbdPartnerEnemyBackIdPtr);
        PartnersBaseStats[*mbdPartnerBackIdPtr].func1(arg0, oppIndex, ref1, ref2, flags, prize);
    }
    MBDCoinScatterClose();
    if (flags2 != 0) {
        HuVecCopy3F(&mbdSavedPlayerPos, MBDFocusPlayerGet());
        MBDCameraFocusVecSet(&mbdSavedPlayerPos);
        MBDCameraFocusModeSet(4);
        HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &ref2->coords, &mbdSavedPlayerPos, 4.0f));
        HuPrcChildWait();
        MBDCameraFocusVecSet(&ref2->coords);
        HuPrcChildLink(proc, MBDDicePanelCreate(oppIndex, *mbdPartnerEnemyFrontIdPtr, &opp->player_obj->coords, &player->player_obj->coords, 0));
        obj2 = MBDModelCreate(0x36, 0);
        HuVecCopy3F(&obj2->coords, &ref2->coords);
        Hu3DMotionAttrChange(obj2->omObj1->model[0], 2, 0);
        HuAudFXPlay(0x1CC);
        MBDModelMotionWait(obj2);
        MBDModelKill(obj2);
        HuPrcChildWait();
        MBDCoinScatterInit();
        if (((*mbdPartnerEnemyFrontIdPtr) != (-1)) && (PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2 != 0)) {
            s8 temp = *mbdPartnerBackIdPtr;
            mbdPartnerResultId2 = !(temp) == 0 ? temp : -1;
            mbdPartnerResultId1 = -1;
            PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2(oppIndex, arg0, ref2, ref1, flags2, prize + 0x10);
        }
        MBDCoinScatterClose();
    }
    if ((*mbdPartnerBackIdPtr) != (-1)) {
        if (PartnersBaseStats[*mbdPartnerBackIdPtr].func3 != 0) {
            PartnersBaseStats[*mbdPartnerBackIdPtr].func3();
        }
    }
    if (mbdPartnerEnemyFrontIdPtr != NULL && (*mbdPartnerEnemyFrontIdPtr) != (-1)) {
        if (PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func4 != 0) {
            PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func4();
        }
    }
    if ((*mbdPartnerDamagePtr) <= 0) {
        *mbdPartnerBackIdPtr = -1;
        *mbdPartnerDamagePtr = 0;
        MBDPartnerEmptyCleanUp(arg0);
        MBDStatusPartnerFrontHide(arg0);
        MBDStatusPartnerBackHide(arg0);
    }
    if (mbdPartnerEnemyFrontHpPtr != NULL && (*mbdPartnerEnemyFrontHpPtr) <= 0) {
        *mbdPartnerEnemyFrontIdPtr = -1;
        *mbdPartnerEnemyFrontHpPtr = 0;
        MBDPartnerEmptyCleanUp(oppIndex);
        MBDStatusPartnerFrontHide(oppIndex);
        MBDStatusPartnerBackHide(oppIndex);
    }
    if (mbdPartnerEnemyBackHpPtr != NULL && (*mbdPartnerEnemyBackHpPtr) <= 0) {
        *mbdPartnerEnemyBackIdPtr = -1;
        *mbdPartnerEnemyBackHpPtr = 0;
        MBDPartnerEmptyCleanUp(oppIndex);
        MBDStatusPartnerFrontHide(oppIndex);
        MBDStatusPartnerBackHide(oppIndex);
    }
    for (i = 64; i < 255; i += 16) {
        MBDBackTPLvlSet(i);
        HuPrcVSleep();
    }
    MBDBackTPLvlSet(0xFF);
    MBDStatusFlipIn(-1);
    HuVecCopy3F(&mbdSavedPlayerPos, MBDFocusPlayerGet());
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
    MBDCameraFocusModeSet(4);
    HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos, 4.0f));
    HuPrcChildWait();
    MBDCameraFocusModeSet(1);
    MBDPartnerAttackMotionKill();
}

// Let the player swap front and back partners.
void MBDPartnerSwapExec(void) {
    s32 sp20[1][2];
    GW_PLAYER *player;
    s32 i;
    // TODO: these vars seem rather fake
    s32 *new_var2;
    s32(*new_var3)[2];

    player = MBDGetPlayerStruct(CUR_PLAYER);
    if ((player->stats.partners.frontID != PARTNER_NONE) && (player->stats.partners.backID != PARTNER_NONE)) {
        if (player->stats.partners.frontID < player->stats.partners.backID) {
            sp20[0][PARTNER_FRONT] = player->stats.partners.frontID;
            sp20[0][PARTNER_BACK] = player->stats.partners.backID;
        } else {
            sp20[0][PARTNER_FRONT] = player->stats.partners.backID;
            sp20[0][PARTNER_BACK] = player->stats.partners.frontID;
        }

        for (i = 0, new_var3 = mbdPartnerChoiceMesTbl; i < 5; i++) {
            if (sp20[0][PARTNER_FRONT] == new_var3[i][PARTNER_FRONT]) {
                new_var2 = &mbdPartnerChoiceMesTbl[i][PARTNER_BACK];
                if (sp20[0][PARTNER_BACK] == new_var2[PARTNER_FRONT]) {
                    MBDDlgWinInsertCreate(0x16, mbdDuelCoinMesTbl[i], mbdPartnerNameMesTbl[player->stats.partners.frontID], mbdPartnerNameMesTbl[player->stats.partners.backID], 0, 0, 0);
                    MBDDlgWinPromptWait();
                    MBDDlgWinPromptWait();
                    MBDDlgWinClose();
                    MBDDlgWinKill();
                    return;
                }
            }
        }
    }
}
