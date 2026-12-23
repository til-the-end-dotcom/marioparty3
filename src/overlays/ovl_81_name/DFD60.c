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

// The argument is not used: this always makes partner 7, the Piranha Plant.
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
s32 MBDPartnerMotionSet(s32 playerIndex, s32 frontOrBackIndex, s16 motion, u16 attr) {
    s32 partnerCount = 0;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (playerIndex == CUR_PLAYER) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (frontOrBackIndex == PARTNER_FRONT) {
        if ((player->stats.partners.frontID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.frontID] != NULL)) {
            MBDMotionSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT], motion, attr);
            partnerCount++;
        }
    }

    if (frontOrBackIndex == PARTNER_BACK) {
        if ((player->stats.partners.backID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.backID] != NULL)) {
            MBDMotionSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK], motion, attr);
            partnerCount++;
        }
    }
    return partnerCount;
}

// Blend a partner to a motion.
s32 MBDPartnerMotionShiftSet(s32 playerIndex, s32 partnerNo, s16 motion, s16 start, u16 blendTime, u16 attr) {
    s32 partnerCount = 0;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    u16 frontAttr = attr;

    if (playerIndex == CUR_PLAYER) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (partnerNo == 0) {
        if ((player->stats.partners.frontID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.frontID] != NULL)) {
            if (player->stats.partners.frontID == PARTNER_THWOMP) {
                frontAttr &= ~4;
            }
            MBDMotionShiftSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT], motion, start, blendTime, frontAttr);
            partnerCount++;
        }
    }

    if (partnerNo == 1) {
        if ((player->stats.partners.backID != PARTNER_NONE) && (mbdPartnerMotionFileTbl[player->stats.partners.backID] != NULL)) {
            if (player->stats.partners.backID == PARTNER_THWOMP) {
                attr &= ~4;
            }
            MBDMotionShiftSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK], motion, start, blendTime, attr);
            partnerCount++;
        }
    }

    return partnerCount;
}

// Put the partners back to their idle motion.
void MBDPartnerMotionReset(s32 playerIndex) {
    Object *frontPartnerObj = Duel_PartnerObjects[playerIndex][PARTNER_FRONT];
    Object *backPartnerObj;

    if (frontPartnerObj != NULL) {
        Hu3DMotionClear(frontPartnerObj->omObj1->model[0]);
    }

    backPartnerObj = Duel_PartnerObjects[playerIndex][1];
    if (backPartnerObj != NULL) {
        Hu3DMotionClear(backPartnerObj->omObj1->model[0]);
    }
}

// Set the motion speed of the partners.
void MBDPartnerMotionSpeedSet(s32 playerIndex, f32 speed) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);

    if (playerIndex == PARTNER_NONE) {
        playerIndex = MBDGetCurrentPlayerIndex();
    }

    if (player->stats.partners.frontID != PARTNER_NONE) {
        Hu3DMotionSpeedSet(Duel_PartnerObjects[playerIndex][PARTNER_FRONT]->omObj1->model[0], speed);
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        Hu3DMotionSpeedSet(Duel_PartnerObjects[playerIndex][PARTNER_BACK]->omObj1->model[0], speed);
    }
}

// Get the attacking and defending partners for one lane.
void MBDPartnerPairGet(s32 lane, s32 *attackerId, s32 *defenderId) {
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

    switch (lane) {
        case 0:
            *attackerId = curPlayer->stats.partners.frontID;
            *defenderId = opponent->stats.partners.backID;
            return;
        case 1:
            *attackerId = curPlayer->stats.partners.backID;
            *defenderId = opponent->stats.partners.frontID;
            return;
        case 2:
            *attackerId = curPlayer->stats.partners.backID;
            *defenderId = opponent->stats.partners.backID;
            return;
        case 3:
            *attackerId = curPlayer->stats.partners.frontID;
            *defenderId = opponent->stats.partners.frontID;
            return;
    }
}

// Turn a partner's power into the damage of its attack. Some partners change the number.
// 0xC8, 0xC9 and 0xCA take 1, 2 or 4 stars and HP; 0x12C (a 10% roll) is probably a miss.
// The last argument is not used.
void MBDPartnerDamageAdjust(u32 partnerID, s32 defenderId, s32 *damageAmount, s32 *backfire, s32 unused) {
    *backfire = 0;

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
            if (defenderId != -1) {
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
                if (defenderId != -1) {
                    // related to miss chance potentially? gets a 10% chance of something...
                    if (MBDRand(10.0f) == 0) {
                        *damageAmount = 0x12C;
                    }
                }
            }
        }
    }

    switch (defenderId) {
        case 4:
            if (*damageAmount == 0xC8) {
                *backfire = 1;
            } else if (*damageAmount == 0xC9) {
                *backfire = 2;
            } else if (*damageAmount == 0xCA) {
                *backfire = 4;
            } else {
                if ((*damageAmount > 0) && (*damageAmount != 0x64)) {
                    if (*damageAmount != 0x12C) {
                        *backfire = *damageAmount;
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

    if ((*backfire > 0) && ((*backfire < 0xC8) || (*backfire >= 0xCA)) && (*backfire != 0xCA) && (MBDRand(10.0f) == 0)) {
        *backfire = 0x12C;
    }
}

// Show a message about a partner.
void MBDPartnerMesShow(s32 mesNo, s32 str0, s32 str1, s32 playerNo) {
    u8 mess[128];
    u8 name0[32];
    s16 winId;
    u8 name1[32];
    s16 size[2];

    if (str0 != 0) {
        HuWinStrConvert(name0, str0);
        HuWinInsertMesSizeSet((u32)name0, 0);
    }
    if (str1 != 0) {
        HuWinStrConvert(name1, str1);
        HuWinInsertMesSizeSet((u32)name1, 1);
    }

    HuWinStrConvert(mess, mesNo);
    HuWinMesMaxSizeGet(1, size, (u32)mess);
    winId = HuWinPortraitCreate(-1, 0xA0 - size[0] / 2, 0x78 - size[1] / 2, size[0], size[1], 0);

    if (str0 != 0) {
        HuWinInsertMesSet(winId, (u32)name0, 0);
    }
    if (str1 != 0) {
        HuWinInsertMesSet(winId, (u32)name1, 1);
    }

    HuWinMesSet(winId, (u32)mess, -1, -1);
    HuWinPortraitOpen(winId);

    if (playerNo == -1) {
        MBDWinAnyInputWait(winId);
    } else {
        MBDWinInputWait(winId, playerNo);
    }
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
}

// Play out one partner attack.
void MBDPartnerAttackExec(s32 lane) {
    s32 attackerId;
    s32 defenderId;
    s32 damage;
    s32 backfire;
    s32 poweredUp;
    s32 partnerNo;
    Object *attackerObj;
    Object *defenderObj;
    s32 counterFlags;
    s32 jingle;
    void (*func4)(void);
    void (*func3)(void);
    GW_PLAYER *opposingPlayer;
    GW_PLAYER *player;
    Object *effect;
    Object *effect2;
    Process *proc;
    s32 curPlayerIndex;
    s32 opposingPlayerIndex;
    s32 volume;
    s32 hitFlags;
    s32 enemyNo;
    s32 i;

    poweredUp = 0;
    curPlayerIndex = MBDGetCurrentPlayerIndex();
    opposingPlayerIndex = curPlayerIndex ^ 1;
    player = MBDGetPlayerStruct(curPlayerIndex);
    opposingPlayer = MBDGetPlayerStruct(opposingPlayerIndex);
    proc = HuPrcCurrentGet();
    MBDBackTileReqOne();
    MBDPartnerAttackMotionReset();
    MBDPartnerPairGet(lane, &attackerId, &defenderId);

    if (attackerId == 0xA) {
        switch (lane) {
            case 0:
                lane = 3;
                break;
            case 3:
                lane = 0;
                break;
            case 2:
                lane = 1;
                break;
            case 1:
                lane = 2;
                break;
        }
    }

    mbdPauseWork = lane;
    MBDPartnerPairGet(lane, &attackerId, &defenderId);

    if (attackerId == (-1)) {
        HuPrcChildLink(proc, MBDCameraZoomMotStart(1.0f));
        HuPrcChildWait();
        MBDDlgWinExecCenter(0x1E00);
        HuPrcChildLink(proc, MBDCameraZoomMotStart(1.7f));
        HuPrcChildWait();
    } else {
        damage = 0;
        enemyNo = 0;
        partnerNo = 0;
        counterFlags = 0;
        hitFlags = 0;
        switch (lane) {
            case 0:
                mbdPartnerDamagePtr = &player->stats.partners.frontHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerBackIdPtr = &player->stats.partners.frontID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.backID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.frontID;
                poweredUp = player->stats.partners.frontPoweredUp;
                damage = player->stats.partners.frontPower;
                partnerNo = 0;
                enemyNo = 1;
                break;
            case 2:
                mbdPartnerDamagePtr = &player->stats.partners.backHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerBackIdPtr = &player->stats.partners.backID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.backID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.frontID;
                poweredUp = player->stats.partners.backPoweredUp;
                damage = player->stats.partners.backPower;
                partnerNo = 1;
                enemyNo = 1;
                break;
            case 1:
                mbdPartnerDamagePtr = &player->stats.partners.backHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerBackIdPtr = &player->stats.partners.backID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.frontID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.backID;
                poweredUp = player->stats.partners.backPoweredUp;
                damage = player->stats.partners.backPower;
                partnerNo = 1;
                enemyNo = 0;
                break;
            case 3:
                mbdPartnerDamagePtr = &player->stats.partners.frontHp;
                mbdPartnerEnemyFrontHpPtr = &opposingPlayer->stats.partners.frontHp;
                mbdPartnerEnemyBackHpPtr = &opposingPlayer->stats.partners.backHp;
                mbdPartnerBackIdPtr = &player->stats.partners.frontID;
                mbdPartnerEnemyFrontIdPtr = &opposingPlayer->stats.partners.frontID;
                mbdPartnerEnemyBackIdPtr = &opposingPlayer->stats.partners.backID;
                poweredUp = player->stats.partners.frontPoweredUp;
                damage = player->stats.partners.frontPower;
                partnerNo = 0;
                enemyNo = 0;
                break;
        }

        attackerObj = MBDGetPlayerPartnerRef(curPlayerIndex, partnerNo);
        defenderObj = MBDGetPlayerPartnerRef(opposingPlayerIndex, enemyNo);
        mbItemBtnF = 0;
        volume = 0x7F;
        HuPrcChildLink(proc, MBDCameraZoomMotStart(1.0f));

        while (HuPrcChildGet(proc) != 0) {
            HuSndMusVolSet(D_800CDBC8_main, volume);
            volume = ((volume - 5) > 0) ? (volume - 5) : (0);
            HuPrcVSleep();
        }

        HuSndMusPause(D_800CDBC8_main);
        HuSndMusVolSet(D_800CDBC8_main, 0x7F);
        jingle = HuAudSubSeqPlay(0x17);
        MBDPlayerVibrate(0, 2);
        MBDPlayerVibrate(1, 2);
        HuPrcChildLink(proc, MBDTurnStartLogoCreate());
        HuPrcChildWait();
        HuPrcChildLink(proc, MBDCameraZoomMotStart(3.0f));
        HuPrcChildWait();
        MBDStatusFlipOut(-1);
        HuVecCopy3F(&mbdSavedPlayerPos, &player->player_obj->coords);
        MBDCameraFocusModeSet(4);
        MBDCameraFocusVecSet(&mbdSavedPlayerPos);
        HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &attackerObj->coords, &mbdSavedPlayerPos, 4.0f));
        HuPrcChildWait();
        MBDCameraFocusVecSet(&attackerObj->coords);
        MBDPartnerDamageAdjust(attackerId, defenderId, &damage, &backfire, poweredUp);
        mbdPartnerCoinGain = 0;
        mbdPartnerCoinLoss = 0;

    loop_38:
        if (opposingPlayer->star != 0) {
            if (damage == 0x12C) {
                damage = 0;
                hitFlags |= 8;
            } else if (damage == 0xC8) {
                opposingPlayer->star--;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }
                *mbdPartnerEnemyFrontHpPtr -= 1;
                *mbdPartnerEnemyBackHpPtr -= 1;
                damage = 0;
                hitFlags |= 4;
            } else if (damage == 0xC9) {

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

                damage = 0;
                hitFlags |= 0x10;
            } else if (damage == 0xCA) {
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
                damage = 0;
                hitFlags |= 0x20;
            } else if (damage < 0) {
                opposingPlayer->star += damage;
                if (opposingPlayer->star < 0) {
                    opposingPlayer->star = 0;
                }

                mbdPartnerCoinLoss = -damage;
                damage = 0;
                hitFlags |= 2;
            } else if (damage > 0) {
                *mbdPartnerEnemyFrontHpPtr -= damage;
                if ((*mbdPartnerEnemyFrontHpPtr) < 0) {
                    mbdPartnerCoinGain = (*mbdPartnerEnemyFrontHpPtr) + damage;
                    if (damage != 0x64) {
                        damage = *mbdPartnerEnemyFrontHpPtr;
                    } else {
                        damage = 0;
                    }
                    *mbdPartnerEnemyFrontHpPtr = 0;
                } else {
                    mbdPartnerCoinGain = damage;
                    damage = 0;
                }
                hitFlags |= 1;
                goto loop_38;
            }

            mbdPartnerResultF = 0;

            if (opposingPlayer->star <= 0) {
                mbdPartnerResultF = 1;
            }

            if ((*mbdPartnerEnemyFrontHpPtr) <= 0) {
                if (backfire == 0) {
                    mbdPartnerResultF |= 8;
                    mbdPartnerResultF |= 2 << enemyNo;
                } else {
                    mbdPartnerResultF |= 0x10;
                }
            }

            if ((*mbdPartnerEnemyBackHpPtr) <= 0) {
                mbdPartnerResultF |= 2 << (enemyNo ^ 1);
            }

            for (i = 255; i > 64; i -= 16) {
                MBDBackTPLvlSet(i);
                HuPrcVSleep();
            }

            MBDBackTPLvlSet(0x40);
            HuPrcChildLink(proc, MBDDicePanelCreate(curPlayerIndex, *mbdPartnerBackIdPtr, &player->player_obj->coords, &opposingPlayer->player_obj->coords, 1));
            effect = MBDModelCreate(0x36, 0);
            HuVecCopy3F(&effect->coords, &attackerObj->coords);
            Hu3DMotionAttrChange(effect->omObj1->model[0], 2, 0);
            HuAudFXPlay(0x1CC);
            MBDModelMotionWait(effect);
            MBDModelKill(effect);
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
                PartnersBaseStats[*mbdPartnerBackIdPtr].func1(curPlayerIndex, opposingPlayerIndex, attackerObj, defenderObj, hitFlags, poweredUp);
            }

            MBDCoinScatterClose();
            mbdPartnerCoinGain = 0;
            mbdPartnerCoinLoss = 0;

        loop_99:
            if (player->star != 0) {
                if (backfire == 0x12C) {
                    backfire = 0;
                    counterFlags |= 8;
                } else if (backfire < 0) {
                    player->star += (u8)backfire;
                    if (player->star < 0) {
                        player->star = 0;
                    }
                    mbdPartnerCoinLoss = -backfire;
                    backfire = 0;
                    counterFlags |= 2;
                } else if (backfire > 0) {
                    *mbdPartnerDamagePtr -= backfire;
                    if ((*mbdPartnerDamagePtr) < 0) {
                        mbdPartnerCoinGain = (*mbdPartnerDamagePtr) + backfire;
                        backfire = *mbdPartnerDamagePtr;
                        *mbdPartnerDamagePtr = 0;
                    } else {
                        mbdPartnerCoinGain = backfire;
                        backfire = 0;
                    }
                    counterFlags |= 1;
                    goto loop_99;
                }

                mbdPartnerAttackedF = 0;
                if (player->star <= 0) {
                    mbdPartnerAttackedF = 1;
                }

                if ((*mbdPartnerDamagePtr) <= 0) {
                    mbdPartnerAttackedF |= 8;
                    mbdPartnerAttackedF |= 2 << partnerNo;
                }

                if (counterFlags != 0) {
                    HuVecCopy3F(&mbdSavedPlayerPos, MBDFocusPlayerGet());
                    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
                    MBDCameraFocusModeSet(4);
                    HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &defenderObj->coords, &mbdSavedPlayerPos, 4.0f));
                    HuPrcChildWait();
                    MBDCameraFocusVecSet(&defenderObj->coords);
                    HuPrcChildLink(proc, MBDDicePanelCreate(opposingPlayerIndex, *mbdPartnerEnemyFrontIdPtr, &opposingPlayer->player_obj->coords, &player->player_obj->coords, 0));
                    effect2 = MBDModelCreate(0x36, 0);
                    HuVecCopy3F(&effect2->coords, &defenderObj->coords);
                    Hu3DMotionAttrChange(effect2->omObj1->model[0], 2, 0);
                    HuAudFXPlay(0x1CC);
                    MBDModelMotionWait(effect2);
                    MBDModelKill(effect2);
                    HuPrcChildWait();
                    switch (lane) {
                        case 0:
                            lane = 1;
                            break;
                        case 3:
                            lane = 3;
                            break;
                        case 2:
                            lane = 2;
                            break;
                        case 1:
                            lane = 0;
                            break;
                    }

                    mbdPauseWork = lane;
                    MBDCoinScatterInit();

                    if (((*mbdPartnerEnemyFrontIdPtr) != (-1)) && (PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2 != 0)) {
                        s8 temp = *mbdPartnerBackIdPtr;
                        mbdPartnerResultId2 = !(temp) == 0 ? temp : -1;
                        mbdPartnerResultId1 = -1;
                        PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2(opposingPlayerIndex, curPlayerIndex, defenderObj, attackerObj, counterFlags, poweredUp + 0x10);
                    }
                    MBDCoinScatterClose();
                }

                if ((*mbdPartnerBackIdPtr) != (-1)) {
                    func3 = PartnersBaseStats[*mbdPartnerBackIdPtr].func3;
                    if (func3 != 0) {
                        func3();
                    }
                }

                if ((*mbdPartnerEnemyFrontIdPtr) != (-1)) {
                    func4 = PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func4;
                    if (func4 != 0) {
                        func4();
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
                HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &player->player_obj->coords, &mbdSavedPlayerPos, 4.0f));
                HuPrcChildWait();
                MBDCameraFocusModeSet(1);
                mbItemBtnF = 1;
            }
        }

        if (jingle != (-1)) {
            HuSndMusFadeOut(jingle, 0x1E);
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
    f32 radius = 10.0f;
    Vec2f pos;
    void *win;
    Process *proc;
    s32 i;
    f32 angle;
    f32 x;
    UnkBoard4 *set;
    s32 oneDigit;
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
            x = objs[i]->coords.x + sindf(angle + angles[i]) * radius;
            HuVecCopyXYZ(&targets[i], x, objs[i]->coords.y, objs[i]->coords.z + cosdf(angle + angles[i]) * radius);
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
        set = MBDSprSetCreate(4, 2);
        oneDigit = count < 10;
        for (; i < 4; i++) {
            if (i == 0) {
                file = DataRead(0x130132);
            } else {
                file = DataRead(0x1300CF);
            }
            set->sprites[i] = HuSprResRead(file);
            DataClose(file);
            switch (i) {
                case 0:
                    HuSprResSet(set->group, i, set->sprites[i], 0);
                    break;
                case 1:
                    HuSprResSet(set->group, i, set->sprites[i], 12);
                    break;
                case 2:
                    if (!oneDigit) {
                        HuSprResSet(set->group, i, set->sprites[i], count / 10);
                    } else {
                        HuSprResSet(set->group, i, set->sprites[i], count);
                    }
                    break;
                case 3:
                    if (!oneDigit) {
                        HuSprResSet(set->group, i, set->sprites[i], count % 10);
                    } else {
                        HuSprResSet(set->group, i, set->sprites[i], 0);
                        HuSprAttrSet(set->group, i, 0x8000);
                    }
                    break;
            }
            HuSprPriSet(set->group, i, 0x2010 - i);
            HuSprAttrSet(set->group, i, 0);
            if (i == 0) {
                HuSprPosSet(set->group, 0, pos.x, pos.y);
            } else if (!oneDigit) {
                HuSprPosSet(set->group, i, (i - 1) * 10 - 10, 0);
            } else {
                HuSprPosSet(set->group, i, (i - 1) * 10 - 5, 0);
            }
        }
        for (i = 0; i < 30; i++) {
            HuSprPosSet(set->group, 0, pos.x, pos.y - i);
            HuPrcVSleep();
        }
        MBDSprSetKill(set);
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
    Object *coin;

    mbdCoinScatterNum = 0;
    mbdCoinScatterTurn = 0;
    coin = MBDModelCreate(0x3C, 0);
    mbdCoinScatterModel = coin;
    MBDModelTempAllocFree(coin);
    MBDModelDispOff(mbdCoinScatterModel);
}

// Add one flying coin.
Process *MBDCoinScatterCreate(s32 obj, s32 count, s16 *motion, f32 *flag, f32 *se) {
    Process *proc;
    u8 *order;
    UnkBoard5 *data;

    proc = omAddPrcObj(sMBDCoinScatterProc, 0, 0, 0x40);
    data = HuMemMemoryAlloc(proc->heap, sizeof(UnkBoard5));
    proc->user_data = data;
    order = mbdCoinScatterNum;
    mbdCoinScatterNum++;
    data->unk_00 = order;
    data->unk_04 = obj;
    data->unk_08 = count;
    data->unk_0C = motion;
    data->unk_10 = flag;
    data->unk_14 = se;
    return proc;
}

// Aim the camera for the flying coins.
void MBDCoinScatterCameraSet(Vec *pos) {
    HuVecCopy3F(&mbdCoinScatterCameraPos, pos);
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
void MBDPartnerFuncSet(PartnerFunc *attackFuncs, PartnerFunc *counterFuncs) {
    s32 i;

    for (i = 0; i < 12; i++) {
        PartnersBaseStats[i].func1 = attackFuncs[i];
    }

    for (i = 0; i < 12; i++) {
        PartnersBaseStats[i].func2 = counterFuncs[i];
    }
}

// Load a partner's motions.
void MBDPartnerMotionLoad(s32 partnerID) {
    s32 *files;
    s32 i;

    files = mbdPartnerMotionTbl[partnerID];
    if (files == NULL) {
        mbdPartnerMotionNum = 0;
        return;
    }

    mbdPartnerMotionNum = *files++;

    for (i = 0; i < mbdPartnerMotionNum; i++) {
        mbdPartnerMotions[i] = Hu3DMotionCreate(DataRead(*files++), 8);
    }
}

// Free the loaded partner motions.
void MBDStatusItemDispSetAll(void) {
    s32 i;

    for (i = 0; i < mbdPartnerMotionNum; i++) {
        Hu3DMotionKill(mbdPartnerMotions[i]);
    }
}

// Play a loaded partner motion.
void MBDPartnerMotionPlay(Object *obj, s16 motionNo, s16 attr) {
    if (motionNo <= mbdPartnerMotionNum) {
        Hu3DMotionSet(obj->omObj1->model[0], mbdPartnerMotions[motionNo]);
        Hu3DMotionAttrChange(obj->omObj1->model[0], -1, attr);
    }
}

// Blend to a loaded partner motion.
void MBDPartnerMotionPlayShift(Object *obj, s16 motionNo, s16 start, s16 blendTime, s16 attr) {
    Hu3DMotionShiftSet(obj->omObj1->model[0], mbdPartnerMotions[motionNo], start, blendTime, attr);
}

// Clear the attack motion counts.
void MBDPartnerAttackMotionReset(void) {
    mbdPartnerAttackMotionNum = 0;
    mbdPartnerAttackMotionBusy = 0;
}

// Load a partner's attack motions.
void MBDPartnerAttackMotionLoad(s32 partnerID) {
    s32 *files;
    s32 i;

    files = mbdPartnerAttackMotionTbl[partnerID];
    if (files == NULL) {
        mbdPartnerAttackMotionNum = 0;
        return;
    }

    mbdPartnerAttackMotionNum = *files++;

    for (i = 0; i < mbdPartnerAttackMotionNum; i++) {
        mbdPartnerAttackMotions[i] = Hu3DMotionCreate(DataRead(*files++), 8);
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
void MBDPartnerAttackMotionPlay(Object *obj, s16 motionNo, u16 attr) {
    if (motionNo < mbdPartnerAttackMotionNum) {
        Hu3DMotionSet(obj->omObj1->model[0], mbdPartnerAttackMotions[motionNo]);
        Hu3DMotionAttrChange(obj->omObj1->model[0], -1, attr);
    }
}

// Set a motion, loading the attack set if needed.
void MBDPartnerAttackMotionSet(Object *obj, s32 motionNo, s32 attr) {
    if (obj->unk8 == 0x2C) {
        if (mbdPartnerAttackMotionNum == 0) {
            MBDPartnerAttackMotionLoad(7);
        }
        MBDPartnerAttackMotionPlay(obj, motionNo - 1, attr);
        return;
    }
    MBDMotionSet(obj, motionNo, attr);
}

// Set the attacking partner's HP to 0.
void MBDPartnerDamageTargetClear(void) {
    *mbdPartnerDamagePtr = 0;
}

// Does nothing.
void MBDStub4(void) {
}

// Page through the descriptions of the 12 partners until B is pressed.
void sMBDPartnerChoiceProc(void) {
    s16 size[2];
    u16 winId;
    s32 helpWin1;
    UnkBoard4 *set;
    u16 *unused;
    s32 helpWin2;
    s32 helpWin3;
    s32 page;
    u8 playerPad;
    void *data;
    s32 playerIndex = (s32)HuPrcCurrentGet()->user_data;
    const s32 files[3] = { 0x001300D3, 0x001300D2, 0x001300D4 };
    s32 i;

    playerPad = GwPlayer[playerIndex].pad;
    page = 0;
    HuWinSizeTabSet(0x78);
    HuWinMesRangeSizeGet(size, 0x4F00, 0x4F0A);
    winId = HuWinPortraitCreate(mbdPartnerChoiceSpeaker[0], 0xA0 - size[0] / 2, 0x3C, size[0], size[1], 0);
    HuWinTabSet(winId, 0x78);
    HuWinBGColSet(winId, 1, 0xB9, 0xE7);
    HuWinMesSet(winId, mbdPartnerChoiceMes[0], -1, -1);
    HuWinPortraitOpen(winId);
    set = MBDSprSetCreate(3, 2);

    for (i = 0; i < 3; i++) {
        data = DataRead(files[i]);
        set->sprites[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(set->group, i, set->sprites[i], 0);
        HuSprPriSet(set->group, i, 1U);
        HuSprAttrSet(set->group, i, 0U);
        if (i == 0) {
            HuSprPosSet(set->group, 0, 0xA0, 0x7E);
        } else {
            HuSprPosSet(set->group, i, 0, i * 0xE);
        }
    }

    helpWin1 = MBDHelpWinPosCreate(0x10, 0xA0, 0);
    helpWin2 = MBDHelpWinPosCreate(0x11, 0xAE, 0);
    helpWin3 = MBDHelpWinPosCreate(4, 0xBC, 0);

    while (1) {
        if (D_800C9520_main[playerPad] & B_BUTTON) {
            break;
        }
        if (D_800D0590_main[playerPad] & 1) {
            page++;
            page %= 12;
            HuWinMesClear(winId);
            HuWinMesSet(winId, mbdPartnerChoiceMes[page], -1, -1);
            HuWinPortraitChange(winId, mbdPartnerChoiceSpeaker[page]);
        }
        if (D_800D0590_main[playerPad] & 2) {
            page--;
            if (page < 0) {
                page = 0xB;
            }
            HuWinMesClear(winId);
            HuWinMesSet(winId, mbdPartnerChoiceMes[page], -1, -1);
            HuWinPortraitChange(winId, mbdPartnerChoiceSpeaker[page]);
        }
        HuPrcVSleep();
    }

    MBDSprSetKill(set);
    MBDHelpWinKill(helpWin1);
    MBDHelpWinKill(helpWin2);
    MBDHelpWinKill(helpWin3);
    HuWinPortraitClose(winId, 0);
    HuWinKill(winId);
    omDelPrcObj(0);
}

// Open the partner descriptions and wait.
void MBDPartnerChoiceExec(void *playerIndex) {
    Process *parent;
    Process *proc;

    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(sMBDPartnerChoiceProc, 0x1005, 0, 0);
    proc->user_data = playerIndex;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
}

// Play a partner attack whose results the caller gives: the stars and HP each side loses.
// (ownDamage is taken from the HP pointer itself, not from the HP, which looks like a bug.)
void MBDDuelCoinChoiceExec(s32 playerIndex, s32 partnerNo, s32 enemyNo, s32 stars, s32 damage, s32 ownStars, s32 ownDamage) {
    Object *ref1;
    Object *ref2;
    s32 poweredUp;
    Process *proc;
    GW_PLAYER *player;
    GW_PLAYER *opp;
    Object *obj;
    Object *obj2;
    s32 oppIndex;
    s32 hitFlags;
    s32 counterFlags;
    s32 i;

    oppIndex = playerIndex ^ 1;
    player = MBDGetPlayerStruct(playerIndex);
    opp = MBDGetPlayerStruct(oppIndex);
    counterFlags = 0;
    proc = HuPrcCurrentGet();
    mbdPartnerCoinLoss = stars;
    mbdPartnerCoinGain = damage;
    hitFlags = (stars != 0) * 2;
    if (damage != 0) {
        hitFlags |= 1;
    }
    if (hitFlags == 0 && ownStars != -1 && ownDamage != -1) {
        hitFlags |= 8;
    }
    if (ownStars > 0) {
        counterFlags |= 2;
    }
    if (ownDamage > 0) {
        counterFlags |= 1;
    }
    MBDPartnerAttackMotionReset();
    if (partnerNo == 0) {
        mbdPartnerDamagePtr = &player->stats.partners.frontHp;
        mbdPartnerBackIdPtr = &player->stats.partners.frontID;
        poweredUp = player->stats.partners.frontPoweredUp;
    } else {
        mbdPartnerDamagePtr = &player->stats.partners.backHp;
        mbdPartnerBackIdPtr = &player->stats.partners.backID;
        poweredUp = player->stats.partners.backPoweredUp;
    }
    if (enemyNo == 0) {
        mbdPartnerEnemyFrontHpPtr = &opp->stats.partners.frontHp;
        mbdPartnerEnemyFrontIdPtr = &opp->stats.partners.frontID;
        mbdPartnerEnemyBackHpPtr = &opp->stats.partners.backHp;
        mbdPartnerEnemyBackIdPtr = &opp->stats.partners.backID;
    } else if (enemyNo == 1) {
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
    ref1 = MBDGetPlayerPartnerRef(playerIndex, partnerNo);
    ref2 = MBDGetPlayerPartnerRef(oppIndex, enemyNo);
    HuPrcChildLink(proc, MBDCameraZoomMotStart(3.0f));
    HuPrcChildWait();
    MBDStatusFlipOut(-1);
    HuVecCopy3F(&mbdSavedPlayerPos, &player->player_obj->coords);
    MBDCameraFocusModeSet(4);
    MBDCameraFocusVecSet(&mbdSavedPlayerPos);
    HuPrcChildLink(proc, MBDPosMoveCreate(&mbdSavedPlayerPos, &ref1->coords, &mbdSavedPlayerPos, 4.0f));
    HuPrcChildWait();
    MBDCameraFocusVecSet(&ref1->coords);
    if (damage == 200) {
        *mbdPartnerEnemyFrontHpPtr -= 1;
        *mbdPartnerEnemyBackHpPtr -= 1;
        opp->star -= 1;
    } else {
        if (mbdPartnerEnemyFrontHpPtr != NULL) {
            *mbdPartnerEnemyFrontHpPtr -= damage;
        }
        opp->star -= stars;
    }
    if (ownDamage > 0) {
        mbdPartnerDamagePtr -= ownDamage;
    }
    if (ownStars > 0) {
        player->star -= ownStars;
    }
    for (i = 255; i > 64; i -= 16) {
        MBDBackTPLvlSet(i);
        HuPrcVSleep();
    }
    MBDBackTPLvlSet(0x40);
    HuPrcChildLink(proc, MBDDicePanelCreate(playerIndex, *mbdPartnerBackIdPtr, &player->player_obj->coords, &opp->player_obj->coords, 1));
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
        PartnersBaseStats[*mbdPartnerBackIdPtr].func1(playerIndex, oppIndex, ref1, ref2, hitFlags, poweredUp);
    }
    MBDCoinScatterClose();
    if (counterFlags != 0) {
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
            PartnersBaseStats[*mbdPartnerEnemyFrontIdPtr].func2(oppIndex, playerIndex, ref2, ref1, counterFlags, poweredUp + 0x10);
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
        MBDPartnerEmptyCleanUp(playerIndex);
        MBDStatusPartnerFrontHide(playerIndex);
        MBDStatusPartnerBackHide(playerIndex);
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

// Show the message for the current player's pair of partners, if there is one.
void MBDPartnerSwapExec(void) {
    s32 ids[1][2];
    GW_PLAYER *player;
    s32 i;
    // TODO: these vars seem rather fake
    s32 *second;
    s32(*table)[2];

    player = MBDGetPlayerStruct(CUR_PLAYER);
    if ((player->stats.partners.frontID != PARTNER_NONE) && (player->stats.partners.backID != PARTNER_NONE)) {
        if (player->stats.partners.frontID < player->stats.partners.backID) {
            ids[0][PARTNER_FRONT] = player->stats.partners.frontID;
            ids[0][PARTNER_BACK] = player->stats.partners.backID;
        } else {
            ids[0][PARTNER_FRONT] = player->stats.partners.backID;
            ids[0][PARTNER_BACK] = player->stats.partners.frontID;
        }

        for (i = 0, table = mbdPartnerChoiceMesTbl; i < 5; i++) {
            if (ids[0][PARTNER_FRONT] == table[i][PARTNER_FRONT]) {
                second = &mbdPartnerChoiceMesTbl[i][PARTNER_BACK];
                if (ids[0][PARTNER_BACK] == second[PARTNER_FRONT]) {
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
