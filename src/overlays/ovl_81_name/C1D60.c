#include "common.h"
#include "ovl_81.h"

extern u8 mbdDiceDispF;

extern u8 mbdDiceDispF;

extern u8 mbdDiceDispF;

extern s8 mbdDiceWork;

extern u8 mbdDiceDispF;
extern f32 D_800A0A7C_main;
void MBDDiceBlockKill(s32 playerNo);

void sMBDDiceNumberPosSet(s32 playerNo, s32 numberNo, s32 x, s32 y);

void sMBDDiceNumberPosSet(s32 playerNo, s32 numberNo, s32 x, s32 y);

void sMBDDiceNumberMain(omObjData *);
void sMBDDiceNumberFollowMain(omObjData *);
void MBDDiceNumberSprCreate(s32);
void sMBDDiceNumberPosSet(s32 playerNo, s32 numberNo, s32 x, s32 y);

extern u8 mbdHitBlockWaitF;
extern u8 mbdDiceMode;
extern f32 mbdDiceHeight;

typedef struct UnkDice2 {
    s32 unk0;
    s32 unk4;
} UnkDice2;

typedef struct UnkSharedBoard {
    s32 playerNo;
    s32 unk_04;
    char unk_08[8];
} UnkSharedBoard; // sizeof 0x10
static void sMBDKakusiStarProc(void);

extern s32 mbdDiceBlockModelTbl[];
extern s32 mbdDiceBlockAnimTbl[];

// Starts the dice rolling sound once.
void MBDDiceRollSfxPlay(s32 player) {
    UnkDiceRelated *dice = &MBDiceData[player];

    if (dice->sfxId == -1 && dice->blockObj->work[0] == 1) {
        if (dice->type == 1) {
            dice->sfxId = HuAudFXPlay(0x1D5);
        } else {
            dice->sfxId = HuAudFXPlay(0x100);
        }
    }
}

// Block states in work[0]: 0 appear and spin, 1 bob while waiting, 2 break apart.
void sMBDDiceBlockMain(omObjData *obj) {
    UnkDiceRelated *dice;
    f32 baseScale;
    f32 scale;
    f32 decay;
    s32 i;

    dice = &MBDiceData[obj->work[3]];
    if (mbdDiceMode == 1) {
        baseScale = 1.0f;
    } else {
        baseScale = 0.1f;
    }

    switch (obj->work[0]) {
        case 0:
            if (HmfPauseF != 0) {
                return;
            }
            obj->trans.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbdDiceHeight;

            scale = (sindf(obj->work[1] * 2) * dice->unk48 * baseScale) + baseScale;
            obj->scale.x = obj->scale.y = obj->scale.z = scale;

            obj->rot.y += 22.5f;
            obj->work[1] = (obj->work[1] + 25) % 180;

            decay = dice->unk48 - 0.05;
            dice->unk48 = decay;
            if (decay <= 0.0f) {
                dice->unk48 = 0.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = baseScale;
                obj->work[1] = 0;
                obj->work[0] = 1;

                if (mbdDiceMode == 1) {
                    for (i = 0; i < 4; i++) {
                        if (MBDiceData[i].sfxId != -1) {
                            break;
                        }
                    }

                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            dice->sfxId = HuAudFXPlay(0x10B);
                        } else {
                            dice->sfxId = HuAudFXPlay(0x100);
                        }
                        return;
                    } else {
                        dice->sfxId = MBDiceData[i].sfxId;
                        return;
                    }
                } else if ((dice->sfxPauseF != 0) || (mbdDiceMode == 2) ||
                           (dice->type == 2) || (mbdDiceDispF == 0)) {
                    return;
                } else if (dice->type == 1) {
                    dice->sfxId = HuAudFXPlay(0x1D5);
                } else {
                    dice->sfxId = HuAudFXPlay(0x100);
                }
            }
            break;

        case 1:
            if (HmfPauseF == 0) {
                obj->trans.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbdDiceHeight + (sindf(obj->work[1] * 2) * 10.0f * baseScale);
                obj->work[1] = (obj->work[1] + 5) % 180;
                return;
            }
            break;

        case 2:
            D_800A0A7C_main = dice->unk48;
            Hu3DModelObjAllAttrChange(*obj->model, 0x22000, 0x20000);
            Hu3DModelExplodeSet(*obj->model, dice->explodeTime, dice->explodeScale, 2);
            if (HmfPauseF == 0) {
                dice->unk48 += 39.0f;
                dice->explodeTime += 0.05f;
                dice->explodeScale = ((10.0f - dice->explodeScale) / 30.0f) + dice->explodeScale;
                if (dice->explodeTime > 1.0f) {
                    MBDDiceBlockKill(obj->work[3]);
                }
            }
            break;
    }
}

// Keep the rolled number above the player and move it toward its place on screen.
void sMBDDiceNumberMain(omObjData *obj) {
    UnkDiceRelated *dice;
    Vec pos;
    Vec2f screenPos;
    f32 scale;
    u32 numberNo;

    dice = &MBDiceData[obj->work[3]];

    if ((obj->work[0] == 0) && (HmfPauseF == 0)) {
        obj->scale.x = (sindf(obj->rot.x) * obj->scale.z) + 1.0f;
        obj->rot.x += 20.0f;
        obj->scale.z -= 0.15;

        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }

    HuSprScaleSet(dice->sprites[obj->work[1]], 0, obj->scale.x / 2.0f, obj->scale.x / 2.0f);
    HuSprScaleSet(dice->sprites[obj->work[1]], 1, obj->scale.x / 2.0f, obj->scale.x / 2.0f);

    numberNo = obj->work[1];
    HuSprAnmSet(dice->sprites[numberNo], 0, dice->rollValue[numberNo] % 10, 0);
    HuSprAnmModeSet(dice->sprites[obj->work[1]], 0, 1);

    numberNo = obj->work[1];
    HuSprAnmSet(dice->sprites[numberNo], 1, dice->rollValue[numberNo] / 10, 0);
    HuSprAnmModeSet(dice->sprites[obj->work[1]], 1, 1);

    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbdDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBDCamera3Dto2D(&pos, &screenPos);

    HuSprPosSet(dice->sprites[obj->work[1]], 0, screenPos.x, screenPos.y - 8.0f);

    if ((screenPos.x >= 0.0f) && (screenPos.x <= 320.0f) &&
        (screenPos.y >= 0.0f) && (screenPos.y <= 240.0f)) {
        sMBDDiceNumberPosSet(obj->work[3], obj->work[1], 160,
                              120 - (s32)(MBDCameraZoomGet() * 24.0f));
    }
}

// Keep the dice number above the player.
void sMBDDiceNumberFollowMain(omObjData *obj) {
    UnkDiceRelated *dice;
    Vec pos;
    Vec2f screenPos;
    f32 scale;
    s8 numberNo;

    dice = &MBDiceData[obj->work[3]];

    if ((obj->work[0] == 0) && (HmfPauseF == 0)) {
        obj->scale.x = (sindf(obj->rot.x) * obj->scale.z) + 1.0f;

        obj->rot.x += 20.0f;
        if (obj->rot.x >= 360.0f) {
            obj->rot.x -= 360.0f;
        }

        obj->scale.z -= 0.05;
        if (obj->scale.z <= 0.0f) {
            obj->scale.x = 1.0f;
            obj->work[0] = 1;
        }
    }

    HuSprScaleSet(dice->sprites[dice->rollValueIdx], 0, obj->scale.x, obj->scale.x);

    numberNo = dice->rollValueIdx;
    HuSprAnmSet(dice->sprites[numberNo], 0, dice->rollValue[numberNo], 0);
    HuSprAnmModeSet(dice->sprites[dice->rollValueIdx], 0, 1);

    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbdDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBDCamera3Dto2D(&pos, &screenPos);

    HuSprPosSet(dice->sprites[dice->rollValueIdx], 0, screenPos.x, screenPos.y);
}

// Clear every player's rolled numbers.
void MBDDiceValueClearAll(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            MBDiceData[i].rollValue[j] = 0;
            MBDiceData[i].predecidedRollValue[j] = 0;
        }
    }
}

// Reset the dice state of all players.
void MBDDiceInit(void) {
    UnkDiceRelated *entry;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        entry = &MBDiceData[i];

        for (j = 0; j < DICE_TOTAL; j++) {
            entry->sprites[j] = -1;
            entry->predecidedRollValue[j] = 0;
        }

        entry->rollValueIdx = 0;
        entry->modelId = -1;
        entry->unk_18 = -1;
        entry->unk_30 = NULL;
        entry->unk_26 = -1;
        entry->numAnim = -1;
        entry->animUseNum = 0;
        entry->blockObj = NULL;
        entry->unk_38 = NULL;
        entry->numObj = NULL;
        entry->keepSprF = 0;
        entry->sfxId = -1;
        entry->sfxPauseF = 0;
        entry->nextType = -1;
    }

    mbdDiceMode = 0;
    mbdDiceWork = 1;
    mbdDiceHeight = 25.0f;
    mbdDiceDispF = 1;
    mbdDiceDispF = 1;
}

// Create the sprites for one digit of the roll.
void MBDDiceNumberSprCreate(s32 playerNo) {
    UnkDiceRelated *dice;
    void *data;
    s32 i;

    dice = &MBDiceData[playerNo];

    if ((playerNo != 0) && (MBDiceData[0].numAnim != -1)) {
        dice->numAnim = MBDiceData[0].numAnim;
        MBDiceData[0].animUseNum++;
    } else {
        data = DataRead(0x13020D);
        dice->numAnim = HuSprResRead(data);
        dice->animUseNum = 1;
        DataClose(data);
    }

    dice->sprites[dice->rollValueIdx] = HuSprGrpCreate(2, 5);

    for (i = 0; i < 2; i++) {
        HuSprResSet(dice->sprites[dice->rollValueIdx], i, dice->numAnim, 0);
        HuSprPriSet(dice->sprites[dice->rollValueIdx], i, 0x4000);
        HuSprAttrSet(dice->sprites[dice->rollValueIdx], i, 0x9000);
        HuSprAnmSpeedSet(dice->sprites[dice->rollValueIdx], i, 0.0f);
        HuSprScaleSet(dice->sprites[dice->rollValueIdx], i, 0.0f, 0.0f);
        HuSprAnmSet(dice->sprites[dice->rollValueIdx], i, 0, 0);
        HuSprAnmModeSet(dice->sprites[dice->rollValueIdx], i, 1);
    }

    dice->keepSprF = 1;
}

// Show the player's current rolled number.
void MBDDiceNumberDraw(s32 playerNo) {
    UnkDiceRelated *dice;
    omObjData *numberObj;
    Vec pos;
    Vec2f screenPos;
    s8 numberNo;

    dice = &MBDiceData[playerNo];

    if (dice->rollValue[dice->rollValueIdx] != 0) {
        if ((dice->blockObj == NULL) || (dice->blockObj->work[0] == 2)) {
            pos.x = GwPlayer[playerNo].player_obj->coords.x;
            pos.y = GwPlayer[playerNo].player_obj->coords.y + mbdDiceHeight;
            pos.z = GwPlayer[playerNo].player_obj->coords.z;
            MBDCamera3Dto2D(&pos, &screenPos);

            if (dice->sprites[dice->rollValueIdx] == -1) {
                MBDDiceNumberSprCreate(playerNo);
                dice->keepSprF = 0;
            } else {
                numberNo = dice->rollValueIdx;
                HuSprAnmSet(dice->sprites[numberNo], 0, dice->rollValue[numberNo], 0);
                HuSprPriSet(dice->sprites[dice->rollValueIdx], 0, 0x4000);
                HuSprAnmModeSet(dice->sprites[dice->rollValueIdx], 0, 1);
            }

            if ((MBDOvlReturnCheck() == 0) && (mbdDiceMode == 0)) {
                sMBDDiceNumberPosSet(playerNo, dice->rollValueIdx, screenPos.x, screenPos.y - 8.0f);
            } else {
                HuSprPosSet(dice->sprites[dice->rollValueIdx], 0, screenPos.x, screenPos.y);
            }

            if ((screenPos.x >= 0.0f) && (screenPos.x <= 320.0f) &&
                (screenPos.y >= 0.0f) && (screenPos.y <= 240.0f)) {
                HuSprPosSet(dice->sprites[dice->rollValueIdx], 0, 160,
                                   120 - (s32)(MBDCameraZoomGet() * 24.0f));
            }

            HuSprAttrReset(dice->sprites[dice->rollValueIdx], 0, 0x8000);

            if (dice->numObj == NULL) {
                if ((MBDOvlReturnCheck() == 0) && (mbdDiceMode == 0)) {
                    numberObj = omAddObj(-0x8000, 0, 0, -1, sMBDDiceNumberMain);
                    dice->numObj = numberObj;
                    numberObj->scale.z = 3.0f;
                    numberObj->work[1] = dice->rollValueIdx;
                } else {
                    numberObj = omAddObj(-0x8000, 0, 0, -1, sMBDDiceNumberFollowMain);
                    dice->numObj = numberObj;
                    numberObj->scale.z = 1.0f;
                }
                numberObj->work[0] = 0;
                numberObj->work[3] = playerNo;
                numberObj->scale.x = 0.0f;
                numberObj->rot.x = 270.0f;
                numberObj->trans.y = 0.0f;
            }
        }
    }
}

s32 MBDDiceNumberKill(s32);

// Choose the number: a forced value if one was set, otherwise random for the dice type.
void sMBDDiceValDecide(s32 playerNo) {
    UnkDiceRelated *dice = &MBDiceData[playerNo];
    s32 i;

    if ((dice->keepSprF == 0)) {
        if ((dice->rollValueIdx == 0)) {
            MBDDiceNumberKill(playerNo);
        }
    }

    dice->keepSprF = 0;

    if (mbdDiceMode == 1) {
        do {
            if (dice->predecidedRollValue[dice->rollValueIdx] != 0) {
                dice->rollValue[dice->rollValueIdx] = dice->predecidedRollValue[dice->rollValueIdx];
                dice->predecidedRollValue[dice->rollValueIdx] = 0;
            } else {
                dice->rollValue[dice->rollValueIdx] = (rand8() % 10) + 1;
            }

            for (i = 0; i < 5; i++) {
                if (i == playerNo) {
                    continue;
                }
                if (MBDiceData[i].rollValue[MBDiceData[i].rollValueIdx] == dice->rollValue[dice->rollValueIdx]) {
                    break;
                }
            }
        } while (i != 5);
    } else {
        switch (dice->type) {
            case 0:
            case 1:
                if (dice->predecidedRollValue[dice->rollValueIdx] != 0) {
                    dice->rollValue[dice->rollValueIdx] = dice->predecidedRollValue[dice->rollValueIdx];
                    dice->predecidedRollValue[dice->rollValueIdx] = 0;
                } else {
                    dice->rollValue[dice->rollValueIdx] = (rand8() % 10) + 1;
                }
                break;
            case 2:
                if (dice->predecidedRollValue[dice->rollValueIdx] != 0) {
                    dice->rollValue[dice->rollValueIdx] = dice->predecidedRollValue[dice->rollValueIdx];
                    dice->predecidedRollValue[dice->rollValueIdx] = 0;
                } else {
                    dice->rollValue[dice->rollValueIdx] = (rand8() % 3) + 1;
                }
                break;
        }
    }

    MBDDiceNumberDraw(playerNo);
}

// Stop the number following the player.
void MBDDiceNumberFollowKill(s32 playerNo) {
    UnkDiceRelated *dice;
    omObjData *numberObj;
    dice = &MBDiceData[playerNo];
    numberObj = dice->numObj;
    if (numberObj != NULL) {
        omDelObj(numberObj);
        dice->numObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
s32 MBDDiceNumberKill(s32 playerNo) {
    s32 count = 0;
    UnkDiceRelated *dice = &MBDiceData[playerNo];
    s32 i;

    for (i = 0; i < DICE_TOTAL; i++) {
        if (dice->sprites[i] != -1) {
            count++;
            HuSprGrpKill(dice->sprites[i]);
            dice->sprites[i] = -1;
        }
    }

    if (dice->numAnim != -1) {
        if (dice->animUseNum != 0) {
            dice->animUseNum--;
            if (dice->animUseNum == 0) {
                HuSprKill(dice->numAnim);
                dice->numAnim = -1;
            }
        }
        count++;
    }

    if (dice->numObj != NULL) {
        omDelObj(dice->numObj);
        dice->numObj = NULL;
        count++;
    }

    return count;
}

// Count the number down by one (one step of movement), removing it at zero.
void MBDDiceNumberDecrement(s32 player) {
    UnkDiceRelated *dice = &MBDiceData[player];

    dice->rollValue[dice->rollValueIdx]--;
    if (dice->rollValue[dice->rollValueIdx] <= 0) {
        MBDDiceNumberKill(player);
    }
}

// Hide the dice block.
void MBDDiceBlockDispOff(s32 player) {
    if (MBDiceData[player].modelId != -1) {
        Hu3DModelAttrChange(MBDiceData[player].modelId, 4, 4);
    }
}

// Remove the dice number drawn over the block.
void MBDDiceBlockNumberKill(s32 playerNo) {
    mbdDiceDispF = 0;
    MBDDiceBlockDispOff(playerNo);
}

// Show the dice block.
void MBDDiceBlockDispOn(s32 playerNo) {
    if (mbdDiceDispF != 0) {
        if (MBDiceData[playerNo].modelId != -1) {
            Hu3DModelAttrChange(MBDiceData[playerNo].modelId, 4, 0);
        }
    }
}

// Make the dice block visible again.
void MBDDiceBlockShow(s32 playerNo) {
    mbdDiceDispF = 1;
    MBDDiceBlockDispOn(playerNo);
}

// Choose which kind of dice block is made next.
void MBDDiceTypeNextSet(s32 playerNo, s8 type) {
    MBDiceData[playerNo].nextType = type;
}

// Create a player's dice block.
s16 MBDDiceBlockCreate(s32 player) {
    UnkDiceRelated *dice = &MBDiceData[player];
    omObjData *obj;
    u8 color;
    s32 number;
    s16 sound;
    s32 i;

    if (dice->modelId != -1) {
        return -1;
    }
    if (dice->rollValueIdx == 0) {
        MBDDiceNumberKill(player);
    }
    if (dice->nextType != -1) {
        dice->type = dice->nextType;
        dice->nextType = -1;
    } else {
        dice->type = 0;
    }
    dice->modelId = Hu3DModelCreate(DataRead(mbdDiceBlockModelTbl[dice->type]), 0x6A9);
    Hu3DModelCameraSet(dice->modelId, 1);
    Hu3DModelScaleSet(dice->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(dice->modelId, 0x20000, 0x20000);
    dice->faceData = DataRead(mbdDiceBlockAnimTbl[dice->type]);
    dice->faceAnim[0] = HmfAnimCreate(HmfModelData[dice->modelId].hmf, dice->faceData, 0, "tile01_DEF");
    dice->faceAnim[1] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, "tile02_DEF");
    dice->faceAnim[2] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, "tile03_DEF");
    dice->faceAnim[3] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, "tile04_DEF");
    dice->faceAnim[4] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, "tile06_DEF");
    dice->faceAnim[5] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, "tile10_DEF");
    number = (u8)(rand8() % 10);
    color = rand8() & 3;
    for (i = 0; i < 6; i++) {
        switch (dice->type) {
            case 0:
            case 1:
                HmfAnimBankSet(dice->faceAnim[i], color);
                break;
        }
        HmfAnimFrameSet(dice->faceAnim[i], number);
    }
    Hu3DModelRemakeStatic(dice->modelId);
    Hu3DModelVtxBufferCopy(dice->modelId);
    dice->blockObj = obj = omAddObj(-0x8000, 1, 1, -1, sMBDDiceBlockMain);
    obj->model[0] = dice->modelId;
    omSetStatBit(obj, 0xA0);
    obj->trans.x = GwPlayer[player].player_obj->coords.x;
    obj->trans.y = GwPlayer[player].player_obj->coords.y + mbdDiceHeight;
    obj->trans.z = GwPlayer[player].player_obj->coords.z;
    obj->rot.y = -90.0f;
    obj->rot.x = obj->rot.z = 0.0f;
    obj->scale.x = 0.0f;
    obj->scale.y = 0.0f;
    obj->scale.z = 0.0f;
    obj->work[0] = 0;
    obj->work[1] = 0x87;
    obj->work[2] = 0;
    obj->work[3] = player;
    dice->unk48 = 1.0f;
    dice->explodeTime = 0.0f;
    dice->explodeScale = 1.0f;
    mbdDiceMode = 0;
    sound = -1;
    switch (dice->type) {
        case 0:
            if (mbdDiceMode != 2) {
                sound = HuAudFXPlay(0x102);
            } else {
                HuAudFXPlay(0x10E);
            }
            break;
        case 1:
            HuAudFXPlay(0x102);
            break;
        case 2:
            HuAudFXPlay(0x111);
            break;
        default:
            HuAudFXPlay(0x10E);
            break;
    }
    return sound;
}

// Load the dice block model.
void sMBDDiceBlockFileCreate(s32 playerNo, s32 modelFile, s32 animFile, char *texNames[]) {
    UnkDiceRelated *dice = &MBDiceData[playerNo];
    omObjData *obj;
    f32 height;
    s32 i;

    if (dice->modelId == -1) {
        if (mbdDiceMode == 1) {
            mbdDiceHeight = 250.0f;
        } else {
            mbdDiceHeight = 25.0f;
        }

        MBDDiceNumberKill(playerNo);
        dice->type = 0;

        dice->modelId = Hu3DModelCreate(DataRead(modelFile), 0x6A9);
        Hu3DModelCameraSet(dice->modelId, 1);
        Hu3DModelScaleSet(dice->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(dice->modelId, 0x20000, 0x20000);

        if (animFile != -1) {
            dice->faceData = DataRead(animFile);
        } else {
            dice->faceData = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (texNames[i] != 0) {
                if (i == 0) {
                    dice->faceAnim[0] = HmfAnimCreate(HmfModelData[dice->modelId].hmf, dice->faceData, 0, texNames[0]);
                } else {
                    dice->faceAnim[1] = HmfAnimLink(HmfModelData[dice->modelId].hmf, dice->faceAnim[0], 0, texNames[i]);
                }
            } else {
                dice->faceAnim[i] = -1;
            }
        }

        Hu3DModelRemakeStatic(dice->modelId);
        Hu3DModelVtxBufferCopy(dice->modelId);

        obj = omAddObj(-0x8000, 1, 1, -1, sMBDDiceBlockMain);
        dice->blockObj = obj;
        obj->model[0] = dice->modelId;
        omSetStatBit(obj, 0xA0);
        obj->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        obj->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbdDiceHeight;
        obj->trans.z = GwPlayer[playerNo].player_obj->coords.z;
        obj->rot.y = -90.0f;
        obj->scale.z =
            obj->scale.y =
                obj->scale.x =
                    obj->rot.x =
                        obj->rot.z = 0.0f;
        obj->work[0] = 0;
        obj->work[1] = 0x87;
        obj->work[2] = 0;
        obj->work[3] = playerNo;

        dice->unk48 = 1.0f;
        dice->explodeTime = 0.0f;
        dice->explodeScale = 1.0f;

        HuAudFXPlay(0x10E);
    }
}

// Remove a player's dice block.
void MBDDiceBlockKill(s32 playerNo) {
    UnkDiceRelated *dice = &MBDiceData[playerNo];
    s16 id;
    s32 i;

    if (dice->modelId != -1) {
        Hu3DModelKill(dice->modelId);
        for (i = 0; i < 6; i++) {
            if (dice->faceAnim[i] != -1) {
                HmfAnimKill2(dice->faceAnim[i]);
            }
        }
        if (dice->faceData != NULL) {
            DataClose(dice->faceData);
        }
        omDelObj(dice->blockObj);
        dice->blockObj = NULL;
        dice->modelId = -1;
    }

    if (dice->unk_18 != -1) {
        Hu3DModelKill(dice->unk_18);
        dice->unk_18 = -1;
        if (dice->unk_38 != NULL) {
            omDelObj(dice->unk_38);
            dice->unk_38 = NULL;
        }
    }

    if (dice->unk_26 != -1) {
        HmfAnimKill2(dice->unk_26);
        dice->unk_26 = -1;
    }

    if (dice->unk_30 != NULL) {
        DataClose(dice->unk_30);
        dice->unk_30 = NULL;
    }
}

// Remove every dice block and number.
void MBDDiceKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MBDDiceBlockKill(i);
        MBDDiceNumberKill(i);
    }
}

// The player hits the block: roll the number and break the block.
void MBDDiceBlockHit(s32 playerNo) {
    UnkDiceRelated *dice;
    s32 rolling;
    s32 i;

    dice = &MBDiceData[playerNo];

    if (dice->modelId != -1) {
        dice->blockObj->work[0] = 2;

        if (mbdDiceMode != 2) {
            sMBDDiceValDecide(playerNo);
        }

        if (mbdDiceMode == 1) {
            rolling = 0;
            for (i = 0; i < 4; i++) {
                if (MBDiceData[i].sfxId != -1) {
                    rolling++;
                }
            }
        } else {
            rolling = 1;
        }

        if (rolling == 1) {
            HuAudFXStop(dice->sfxId);
        }
        dice->sfxId = -1;
        dice->sfxPauseF = 0;

        if (mbdDiceMode == 2) {
            HuAudFXPlay(0x10D);
        } else {
            HuAudFXPlay(0x103);
        }
    }
}

// Switch the dice to show-only mode, drawn high above.
void MBDDiceModeShowSet(void) {
    mbdDiceMode = 1;
    mbdDiceHeight = 250.0f;
}

// Check whether a player has a dice block.
s32 MBDDiceBlockCheck(s32 playerNo) {
    if (~MBDiceData[playerNo].modelId) {
        return 1;
    } else {
        return 0;
    }
}

// Set the rolled number.
void MBDDiceRollValueSet(s32 playerNo, s32 value) {
    MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx] = value;
}

// Decide what the next roll will be.
void MBDDiceRollPredecidedSet(s32 playerNo, s32 value) {
    MBDiceData[playerNo].predecidedRollValue[MBDiceData[playerNo].rollValueIdx] = value;
}

// Get the rolled number.
s32 MBDDiceRollValueGet(s32 playerNo) {
    return MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx];
}

typedef struct Name81DiceProc {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 state;
} Name81DiceProc;
extern u8 mbdKakusiStarFlag;
s16 MBDDiceBlockCreate(s32);
void MBDObjJumpStart(Object *, f32, f32);
void MBDPlayerMotionSetCur(s32 playerNo, s16 motion, s32 attr);
void MBDPlayerMotionShiftCur(s32 playerNo, s16 motion, s16 start, s16 blendTime, u16 attr);

// Process that handles the hidden star found in a block.
void sMBDKakusiStarProc(void) {
    Name81DiceProc *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                mbdDiceWork = 0;
                MBDDiceBlockCreate(work->playerNo);
                mbdDiceWork = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (((GwPlayer[work->playerNo].stat & 1) || (HuPadBtnDown[GwPlayer[work->playerNo].pad] & A_BUTTON)) && !(HmfModelData[MBDiceData[work->playerNo].modelId].attr & 4) && GWBoardFlagCheck(0x11) == 0 && mbdKakusiStarFlag == 0) {
                    work->state++;
                    MBDPlayerMotionSetCur(work->playerNo, 1, 0);
                    MBDObjJumpStart(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbBranchHelpF = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    MBDDiceBlockHit(work->playerNo);
                    MBDPlayerMotionShiftCur(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                HuPrcSleep(20);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Start the hidden star process.
Process *MBDKakusiStarCreate(s32 playerNo) {
    Process *proc = omAddPrcObj(sMBDKakusiStarProc, 0, 0, 0x40);
    UnkSharedBoard *work = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->unk_04 = 0;
    return proc;
}

// Read the hidden star block flag.
u8 MBDKakusiStarFlagGet(void) {
    return mbdHitBlockWaitF;
}

// Set the hidden star block flag.
void MBDKakusiStarFlagSet(void) {
    mbdHitBlockWaitF = 1;
}

// Clear the hidden star block flag.
void MBDKakusiStarFlagClear(void) {
    mbdHitBlockWaitF = 0;
}

// Stop the rolling sound and remember to restart it.
void MBDDiceRollSfxPause(s32 playerNo) {
    UnkDiceRelated *dice = &MBDiceData[playerNo];

    if (dice->sfxId != -1) {
        HuAudFXStop(dice->sfxId);
        dice->sfxId = -1;
    }
    dice->sfxPauseF = 1;
}

// Restart the rolling sound after a pause.
void MBDDiceRollSfxResume(s32 playerNo) {
    UnkDiceRelated *dice;

    dice = &MBDiceData[playerNo];
    if ((dice->sfxPauseF == 1) && (dice->modelId != -1)) {
        if ((dice->blockObj != NULL) && (dice->blockObj->work[0] != 2) && (mbdDiceMode != 2)) {
            if (dice->type == 1) {
                dice->sfxId = HuAudFXPlay(0x1D5);
            } else {
                dice->sfxId = HuAudFXPlay(0x100);
            }
        }
    }
    dice->sfxPauseF = 0;
}

// Set the dice mode.
void MBDDiceModeSet(u8 mode) {
    mbdDiceMode = mode;
}

// Set which of the numbers is current.
void MBDDiceValIdxSet(s32 playerNo, s8 index) {
    MBDiceData[playerNo].rollValueIdx = index;
}

// Place a number, showing the second digit when it is 10 or more.
void sMBDDiceNumberPosSet(s32 playerNo, s32 numberNo, s32 x, s32 y) {
    UnkDiceRelated *dice;

    dice = &MBDiceData[playerNo];

    if (dice->rollValue[numberNo] >= 10) {
        HuSprAttrReset(dice->sprites[numberNo], 1, 0x8000);
        HuSprPosSet(dice->sprites[numberNo], 0, x + 10, y);
        HuSprPosSet(dice->sprites[numberNo], 1, -0x1C, 0);
    } else {
        HuSprAttrSet(dice->sprites[numberNo], 1, 0x8000);
        HuSprPosSet(dice->sprites[numberNo], 0, x, y);
    }
}

// Put the dice block back over the player.
void MBDDiceBlockPosReset(s32 player) {
    UnkDiceRelated *dice = &MBDiceData[player];

    if (dice->blockObj != NULL) {
        dice->blockObj->trans.x = GwPlayer[player].player_obj->coords.x;
        dice->blockObj->trans.y = GwPlayer[player].player_obj->coords.y + mbdDiceHeight;
        dice->blockObj->trans.z = GwPlayer[player].player_obj->coords.z;
    }
}
