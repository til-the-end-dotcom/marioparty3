// The dice block and its number, the hidden blocks (star, item, coins) that are hit the
// same way, and music volume fades.
// Dice types: 0 normal (1..10), 3 rolls 1..3, 5 rolls nothing. Mode 1 is the turn order
// roll, where no two players may get the same number.

#include "common.h"
#include "EE660.h"
#include "101840.h"
#include "105D50.h"
#include "1006F0.h"
#include "FA250.h"
#include "10C230.h"
#include "113520.h"
#include "FFB10.h"
#include "F5070.h"
#include "106A50.h"
#include "ECA50.h"
#include "F5E80.h"

typedef struct DiceRollWork {
    s32 playerNo;
    s32 state;
} DiceRollWork;

typedef struct DiceRollData {
    s32 playerNo;
    s32 state;
    char unk_08[8];
} DiceRollData; //sizeof 0x10

typedef struct MBKakusiWork {
    /* 0x00 */ s32  playerNo;
    /* 0x04 */ s32  state;
    /* 0x08 */ s32  itemId;    // also indexes the D_8010197C texture table
    /* 0x0C */ char unk_0C[4];
} MBKakusiWork;

typedef struct StarTarget {
    char unk_00[0xC];
    Vec coords;
} StarTarget;

extern s32 D_80100D90_shared_board;
extern s16 mbDiceNumberPosTbl[3][2];
extern u8 mbHitBlockWaitF;
extern f32 D_800A0A7C_main;
extern u8 D_80105700_shared_board;
extern s32 D_80100D60_shared_board[6];
extern s32 D_80100D78_shared_board[6];
extern s8 D_80105704_shared_board;
extern u8 mbDiceNum;
extern f32 mbDiceHeight;
extern u8 mbDiceMode;
extern u8 mbDiceDispF;

static void sMBDiceNumberPosSet(s32 playerNo, s32 idx, s32 x, s32 y);

// Start the player's block sound once the block is waiting.
void MBDiceSoundStart(s32 playerNo) {
    MBDiceWork* entry;

    entry = &MBDiceData[playerNo];
    if ((entry->sfxId == -1) && (entry->blockObj->work[0] == 1)) {
        entry->sfxId = HuAudFXPlay(0x100);
    }
}

// Block states in work[0]: 0 appear and spin, 1 bob while waiting, 2 break apart.
static void sMBDiceBlockMain(omObjData *obj) {
    MBDiceWork *entry;
    f32 size;
    f32 scale;
    f32 decay;
    s32 i;

    entry = &MBDiceData[obj->work[3]];
    if (mbDiceMode == 1) {
        size = 1.0f;
    } else {
        size = 0.1f;
    }

    switch (obj->work[0]) {
        case 0:
            if (HmfPauseF != 0) {
                return;
            }
            obj->trans.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight;

            scale = (sindf(obj->work[1] * 2) * entry->unk48 * size) + size;
            obj->scale.x = obj->scale.y = obj->scale.z = scale;

            if (D_80105700_shared_board == 0) {
                obj->rot.y += 22.5f;
            } else {
                obj->rot.y -= 22.5f;
            }
            obj->work[1] = (obj->work[1] + 25) % 180;

            decay = entry->unk48 - 0.05;
            entry->unk48 = decay;
            if (decay <= 0.0f) {
                entry->unk48 = 0.0f;
                obj->scale.x = obj->scale.y = obj->scale.z = size;
                obj->work[1] = 0;
                obj->work[0] = 1;

                if (mbDiceMode == 1) {
                    for (i = 0; i < 4; i++) {
                        if (MBDiceData[i].sfxId != -1) {
                            break;
                        }
                    }
                    
                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            return;
                        } else {
                            entry->sfxId = HuAudFXPlay(0x100);
                            return;
                        }
                    }
                    entry->sfxId = MBDiceData[i].sfxId;
                } else if ((entry->sfxPauseF == 0) && (entry->type != 5) &&
                           (mbDiceMode != 2) &&
                           (mbDiceDispF != 0)) {
                    entry->sfxId = HuAudFXPlay(0x100);
                    return;
                }
            }
            break;

        case 1:
            if (HmfPauseF == 0) {
                obj->trans.y = GwPlayer[obj->work[3]].player_obj->coords.y
                              + mbDiceHeight
                              + (sindf(obj->work[1] * 2) * 10.0f * size);
                obj->work[1] = (obj->work[1] + 5) % 180;
                return;
            }
            break;

        case 2:
            D_800A0A7C_main = entry->unk48;
            Hu3DModelObjAllAttrChange(*obj->model, 0x22000, 0x20000);
            Hu3DModelExplodeSet(*obj->model, entry->explodeTime, entry->explodeScale, 2);
            if (HmfPauseF == 0) {
                entry->unk48 += 39.0f;
                entry->explodeTime += 0.05f;
                entry->explodeScale = ((10.0f - entry->explodeScale) / 30.0f) + entry->explodeScale;
                if (entry->explodeTime > 1.0f) {
                    MBDiceBlockKill(obj->work[3]);
                }
            }
            break;
    }
}

// Keep the rolled number above the player and move it toward its place on screen.
static void sMBDiceNumberMain(omObjData *obj) {
    MBDiceWork *entry;
    Vec pos;
    f32 pos2d[2];
    u32 idx;

    entry = &MBDiceData[obj->work[3]];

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

    HuSprScaleSet(entry->sprites[obj->work[1]], 0, obj->scale.x / 2.0f, obj->scale.x / 2.0f);
    HuSprScaleSet(entry->sprites[obj->work[1]], 1, obj->scale.x / 2.0f, obj->scale.x / 2.0f);

    idx = obj->work[1];
    HuSprAnmSet(entry->sprites[idx], 0, entry->rollValue[idx] % 10, 0);
    HuSprAnmModeSet(entry->sprites[obj->work[1]], 0, 1);

    idx = obj->work[1];
    HuSprAnmSet(entry->sprites[idx], 1, entry->rollValue[idx] / 10, 0);
    HuSprAnmModeSet(entry->sprites[obj->work[1]], 1, 1);

    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, pos2d);

    HuSprPosSet(entry->sprites[obj->work[1]], 0, pos2d[0], pos2d[1] - 8.0f);

    if ((pos2d[0] >= 0.0f) && (pos2d[0] <= 320.0f) &&
        (pos2d[1] >= 0.0f) && (pos2d[1] <= 240.0f)) {
        sMBDiceNumberPosSet(obj->work[3], obj->work[1], 160,
                                         120 - (s32)(MBCameraZoomGet() * 24.0f));
    }
}

// Object function that keeps the rolled number on screen above the player. It first bounces the
// number's scale, which settles at 1.
static void sMBDiceNumberFollowMain(omObjData *obj) {
    MBDiceWork *entry;
    Vec pos;
    f32 pos2d[2];
    s8 idx;

    entry = &MBDiceData[obj->work[3]];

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

    HuSprScaleSet(entry->sprites[entry->rollValueIdx], 0, obj->scale.x, obj->scale.x);

    idx = entry->rollValueIdx;
    HuSprAnmSet(entry->sprites[idx], 0, entry->rollValue[idx], 0);
    HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, 1);

    pos.x = GwPlayer[obj->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[obj->work[3]].player_obj->coords.y + mbDiceHeight + obj->trans.y;
    pos.z = GwPlayer[obj->work[3]].player_obj->coords.z;
    MBCamera3Dto2D(&pos, pos2d);

    HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d[0], pos2d[1]);
}

// Clear all rolled and forced numbers.
void MBDiceValInit(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < DICE_TOTAL; j++) {
            MBDiceData[i].rollValue[j] = 0;
            MBDiceData[i].predecidedRollValue[j] = 0;
        }
    }
    mbDiceRolledF = 0;
}

// Reset the dice state of every player.
void MBDiceInit(void) {
    MBDiceWork *entry;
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

    mbDiceMode = 0;
    D_80105704_shared_board = 1;
    mbDiceHeight = 25.0f;
    mbDiceDispF = 1;
    mbDiceNum = 1;
}

// Make the sprites for the player's current number.
void MBDiceNumberSprCreate(s32 playerNo) {
    MBDiceWork *entry;
    void *data;
    s32 i;

    entry = &MBDiceData[playerNo];

    if ((playerNo != 0) && (MBDiceData[0].numAnim != -1)) {
        entry->numAnim = MBDiceData[0].numAnim;
        MBDiceData[0].animUseNum++;
    } else if ((entry->rollValueIdx == 0) || (mbDiceNum == 1)) {
        data = DataRead(0x13020D);
        entry->numAnim = HuSprResRead(data);
        entry->animUseNum = 1;
        DataClose(data);
    }

    entry->sprites[entry->rollValueIdx] = HuSprGrpCreate(2, 5);

    for (i = 0; i < 2; i++) {
        HuSprResSet(entry->sprites[entry->rollValueIdx], i, entry->numAnim, 0);
        HuSprPriSet(entry->sprites[entry->rollValueIdx], i, 0x4000);
        HuSprAttrSet(entry->sprites[entry->rollValueIdx], i, 0x9000);
        HuSprAnmSpeedSet(entry->sprites[entry->rollValueIdx], i, 0.0f);
        HuSprScaleSet(entry->sprites[entry->rollValueIdx], i, 0.0f, 0.0f);
        HuSprAnmSet(entry->sprites[entry->rollValueIdx], i, 0, 0);
        HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], i, 1);
    }

    entry->keepSprF = 1;
}

// Show the player's current rolled number.
void MBDiceNumberDisp(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *obj;
    Vec pos;
    f32 pos2d[2];
    s8 idx;

    entry = &MBDiceData[playerNo];

    if (entry->rollValue[entry->rollValueIdx] != 0) {
        if ((entry->blockObj == NULL) || (entry->blockObj->work[0] == 2)) {
            pos.x = GwPlayer[playerNo].player_obj->coords.x;
            pos.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
            pos.z = GwPlayer[playerNo].player_obj->coords.z;
            MBCamera3Dto2D(&pos, pos2d);

            if (entry->sprites[entry->rollValueIdx] == -1) {
                MBDiceNumberSprCreate(playerNo);
                entry->keepSprF = 0;
            } else {
                idx = entry->rollValueIdx;
                HuSprAnmSet(entry->sprites[idx], 0, entry->rollValue[idx], 0);
                HuSprPriSet(entry->sprites[entry->rollValueIdx], 0, 0x4000);
                HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, 1);
            }

            if ((MBOvlReturnCheck() == 0) && (mbDiceMode == 0)) {
                sMBDiceNumberPosSet(playerNo, entry->rollValueIdx, pos2d[0], pos2d[1] - 8.0f);
            } else {
                HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d[0], pos2d[1]);
            }

            if ((pos2d[0] >= 0.0f) && (pos2d[0] <= 320.0f) &&
                (pos2d[1] >= 0.0f) && (pos2d[1] <= 240.0f)) {
                HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, 160,
                                    120 - (s32)(MBCameraZoomGet() * 24.0f));
            }

            HuSprAttrReset(entry->sprites[entry->rollValueIdx], 0, 0x8000);

            if (entry->numObj == NULL) {
                if ((MBOvlReturnCheck() == 0) && (mbDiceMode == 0)) {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberMain);
                    entry->numObj = obj;
                    obj->scale.z = 3.0f;
                    obj->work[1] = entry->rollValueIdx;
                } else {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberFollowMain);
                    entry->numObj = obj;
                    obj->scale.z = 1.0f;
                }
                obj->work[0] = 0;
                obj->work[3] = playerNo;
                obj->scale.x = 0.0f;
                obj->rot.x = 270.0f;
                obj->trans.y = 0.0f;
            }
        }
    }
}

// Choose the number: a forced value if one was set, otherwise random for the dice type.
static void sMBDiceValDecide(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    s8 forcedRoll;
    s32 i;

    if ((entry->keepSprF == 0) ) {
        if ((entry->rollValueIdx == 0)) {
            MBDiceNumberKill(playerNo);
        }
    }

    entry->keepSprF = 0;

    if (mbDiceMode == 1) {
        do {
            if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                entry->predecidedRollValue[entry->rollValueIdx] = 0;
            } else {
                entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
            }

            for (i = 0; i < 5; i++) {
                if (i == playerNo) {
                    continue;
                }
                if (MBDiceData[i].rollValue[MBDiceData[i].rollValueIdx] == entry->rollValue[entry->rollValueIdx]) {
                    break;
                }
            }
        } while (i != 5);
    } else {
        switch (entry->type) {
            case 0:
            case 1:
            case 2:
            case 4:
                forcedRoll = entry->predecidedRollValue[entry->rollValueIdx];
                if (forcedRoll != 0) {
                    entry->rollValue[entry->rollValueIdx] = forcedRoll;
                    entry->predecidedRollValue[entry->rollValueIdx] = 0;
                } else {
                    entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
                }
                break;

            case 3:
                entry->rollValue[entry->rollValueIdx] = (rand8() % 3) + 1;
                break;

            case 5:
                entry->rollValue[entry->rollValueIdx] = 0;
                break;
        }
    }

    MBDiceNumberDisp(playerNo);
}

// Delete the player's rolled number object, if there is one. Called after a dice roll.
void MBDiceNumberObjKill(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];

    if (entry->numObj != NULL) {
        omDelObj(entry->numObj);
        entry->numObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
s32 MBDiceNumberKill(s32 playerNo) {
    s32 count = 0;
    MBDiceWork *entry = &MBDiceData[playerNo];
    s32 i;

    for (i = 0; i < DICE_TOTAL; i++) {
        if (entry->sprites[i] != -1) {
            count++;
            HuSprGrpKill(entry->sprites[i]);
            entry->sprites[i] = -1;
        }
    }

    if (entry->numAnim != -1) {
        if (entry->animUseNum != 0) {
            entry->animUseNum--;
            if (entry->animUseNum == 0) {
                HuSprKill(entry->numAnim);
                entry->numAnim = -1;
            }
        }
        count++;
    }

    if (entry->numObj != NULL) {
        omDelObj(entry->numObj);
        entry->numObj = NULL;
        count++;
    }

    return count;
}

// Count the number down by one (one step of movement), removing it at zero.
void MBDiceNumberDec(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];

    entry->rollValue[entry->rollValueIdx]--;
    if (entry->rollValue[entry->rollValueIdx] <= 0) {
        MBDiceNumberKill(playerNo);
    }
}

// Hide the player's dice block model, if there is one.
void MBDiceBlockDispOff(s32 playerNo) {
    if (MBDiceData[playerNo].modelId != -1) {
        Hu3DModelAttrChange(MBDiceData[playerNo].modelId, 4, 4);
    }
}

// Hide the player's dice block and keep MBDiceBlockDispOn from showing it again. Called by item
// events.
void MBDiceBlockHide(s32 playerNo) {
    mbDiceDispF = 0;
    MBDiceBlockDispOff(playerNo);
}

// Show the player's dice block model, unless dice display has been turned off.
void MBDiceBlockDispOn(s32 playerNo) {
    if (mbDiceDispF != 0) {
        if (MBDiceData[playerNo].modelId != -1) {
            Hu3DModelAttrChange(MBDiceData[playerNo].modelId, 4, 0);
        }
    }
}

// Turn dice display back on and show the player's dice block.
void MBDiceBlockShow(s32 playerNo) {
    mbDiceDispF = 1;
    MBDiceBlockDispOn(playerNo);
}

// Force the type of the player's next block.
void MBDiceTypeNextSet(s32 playerNo, s8 type) {
    MBDiceData[playerNo].nextType = type;
}

// Make the player's dice block with the texture for its type. Returns the sound handle.
s16 MBDiceBlockCreate(s32 playerNo) {
    MBDiceWork *entry;
    omObjData *dice;
    f32 range;
    s8 num;
    s32 rot;
    s32 tile;
    s32 i;
    s16 sfx;

    D_80105700_shared_board = 0;
    entry = &MBDiceData[playerNo];
    
    if (entry->modelId != -1) {
        return -1;
    }
    
    if (entry->rollValueIdx == 0) {
        MBDiceNumberKill(playerNo);
    }

    if (entry->nextType != -1) {
        entry->type = entry->nextType;
        entry->nextType = -1;
    } else {
        entry->type = 0;
        if (GWBoardFlagCheck(0x10) != 0) {
            entry->type = 3;
            GWBoardFlagClear(0x10);
        }
        if (mbDiceNum == 2) {
            entry->type = 2;
        } else if (mbDiceNum == 3) {
            entry->type = 4;
            if (entry->rollValueIdx == 0) {
                if (mbDiceRolledF != 0) {
                    range = 6.0f;
                } else {
                    range = 10.0f;
                }
                if (MBRand(range) == 0) {
                    num = (rand8() % 10) + 1;
                    entry->predecidedRollValue[1] = num;
                    entry->predecidedRollValue[0] = num;
                    D_80105700_shared_board = 1;
                }
            }
        }
        if (GWBoardFlagCheck(0x11) != 0) {
            entry->type = 5;
        }
    }

    entry->modelId = Hu3DModelCreate(DataRead(D_80100D60_shared_board[entry->type]), 0x6A9);
    Hu3DModelCameraSet(entry->modelId, 1);
    Hu3DModelScaleSet(entry->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(entry->modelId, 0x20000, 0x20000);

    if (entry->type != 5) {
        entry->faceData = DataRead(D_80100D78_shared_board[entry->type]);
        entry->faceAnim[0] = HmfAnimCreate(HmfModelData[entry->modelId].hmf, entry->faceData, 0, "tile01_DEF");
        entry->faceAnim[1] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, "tile02_DEF");
        entry->faceAnim[2] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, "tile03_DEF");
        entry->faceAnim[3] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, "tile04_DEF");
        entry->faceAnim[4] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, "tile06_DEF");
        entry->faceAnim[5] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, "tile10_DEF");

        tile = rand8() % 10;
        rot = rand8() & 3;
        for (i = 0; i < 6; i++) {
            if ((entry->type < 3)) {
                if ((entry->type >= 0)) {
                    HmfAnimBankSet(entry->faceAnim[i], rot);
                }
            }
            HmfAnimFrameSet(entry->faceAnim[i], tile);
        }
    } else {
        entry->faceData = NULL;
        for (i = 0; i < 6; i++) {
            entry->faceAnim[i] = -1;
        }
        Hu3DMotionAttrChange(entry->modelId, 0, 2);
    }

    Hu3DModelRemakeStatic(entry->modelId);
    Hu3DModelVtxBufferCopy(entry->modelId);

    dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
    entry->blockObj = dice;
    *dice->model = entry->modelId;
    omSetStatBit(dice, 0xA0);

    dice->trans.x = GwPlayer[playerNo].player_obj->coords.x;
    dice->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
    dice->trans.z = GwPlayer[playerNo].player_obj->coords.z;

    if (D_80105700_shared_board == 0) {
        dice->rot.y = -90.0f;
    } else {
        dice->rot.y = 90.0f;
    }
    dice->scale.z =
    dice->scale.y =
    dice->scale.x =
    dice->rot.x =
    dice->rot.z = 0.0f;
    dice->work[0] = 0;
    dice->work[1] = 0x87;
    dice->work[2] = 0;
    dice->work[3] = playerNo;

    entry->unk48 = 1.0f;
    entry->explodeTime = 0.0f;
    entry->explodeScale = 1.0f;

    mbDiceMode = 0;
    sfx = -1;
    if (D_80100D90_shared_board != 0) {
        switch (entry->type) {
            case 0:
                if (mbDiceMode != 2) {
                    sfx = HuAudFXPlay(0x102);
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
            case 3:
                HuAudFXPlay(0x102);
                break;
            case 4:
                HuAudFXPlay(0x110);
                break;
            case 5:
                HuAudFXPlay(0x10F);
                break;
            default:
                HuAudFXPlay(0x10E);
                break;
        }
    }

    D_80100D90_shared_board = 1;
    return sfx;
}

// Create the player's block model above the player, with up to six face animations, and the object
// that runs it. Does nothing if the player already has a block.
static void sMBDiceBlockFileCreate(s32 playerNo, s32 modelDataNum, s32 texDataNum, char *nameTbl[]) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    omObjData *dice;
    s32 i;

    if (entry->modelId == -1) {
        if (mbDiceMode == 1) {
            mbDiceHeight = 250.0f;
        } else {
            mbDiceHeight = 25.0f;
        }

        MBDiceNumberKill(playerNo);
        entry->type = 0;

        entry->modelId = Hu3DModelCreate(DataRead(modelDataNum), 0x6A9);
        Hu3DModelCameraSet(entry->modelId, 1);
        Hu3DModelScaleSet(entry->modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(entry->modelId, 0x20000, 0x20000);
        
        
        if (texDataNum != -1) {
            entry->faceData = DataRead(texDataNum);
        } else {
            entry->faceData = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (nameTbl[i] != 0) {
                if (i == 0) {
                    entry->faceAnim[0] = HmfAnimCreate(HmfModelData[entry->modelId].hmf, entry->faceData, 0, nameTbl[0]);
                } else {
                    entry->faceAnim[1] = HmfAnimLink(HmfModelData[entry->modelId].hmf, entry->faceAnim[0], 0, nameTbl[i]);
                }
            } else {
                entry->faceAnim[i] = -1;
            }
        }

        Hu3DModelRemakeStatic(entry->modelId);
        Hu3DModelVtxBufferCopy(entry->modelId);
        D_80105700_shared_board = 0;

        dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
        entry->blockObj = dice;
        dice->model[0] = entry->modelId;
        omSetStatBit(dice, 0xA0);
        dice->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        dice->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        dice->trans.z = GwPlayer[playerNo].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z =
        dice->scale.y =
        dice->scale.x =
        dice->rot.x =
        dice->rot.z = 0.0f;
        dice->work[0] = 0;
        dice->work[1] = 0x87;
        dice->work[2] = 0;
        dice->work[3] = playerNo;

        entry->unk48 = 1.0f;
        entry->explodeTime = 0.0f;
        entry->explodeScale = 1.0f;

        HuAudFXPlay(0x10E);
    }
}

// Create the plain hit block (file 0x1301FB, no face animations) and set dice mode 2. Used for
// hidden block events.
static void sMBHitBlockCreate(s32 playerNo) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL}; //TODO: is this right?

    sMBDiceBlockFileCreate(playerNo, 0x1301FB, -1, anims);
    mbDiceMode = 2;
}

s32 const pad2[2] = {0 , 0};

// Free the player's dice or hit block: its models, face animations, data and objects.
void MBDiceBlockKill(s32 playerNo) {
    MBDiceWork *entry = &MBDiceData[playerNo];
    s32 i;

    if (entry->modelId != -1) {
        Hu3DModelKill(entry->modelId);
        for (i = 0; i < 6; i++) {
            if (entry->faceAnim[i] != -1) {
                HmfAnimKill2(entry->faceAnim[i]);
            }
        }
        if (entry->faceData != NULL) {
            DataClose(entry->faceData);
        }
        omDelObj(entry->blockObj);
        entry->blockObj = NULL;
        entry->modelId = -1;
    }

    if (entry->unk_18 != -1) {
        Hu3DModelKill(entry->unk_18);
        entry->unk_18 = -1;
        if (entry->unk_38 != NULL) {
            omDelObj(entry->unk_38);
            entry->unk_38 = NULL;
        }
    }

    if (entry->unk_26 != -1) {
        HmfAnimKill2(entry->unk_26);
        entry->unk_26 = -1;
    }

    if (entry->unk_30 != NULL) {
        DataClose(entry->unk_30);
        entry->unk_30 = NULL;
    }
}

// Free the blocks and rolled numbers of all five dice work entries. Called by MBExit.
void MBDiceKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MBDiceBlockKill(i);
        MBDiceNumberKill(i);
    }
}

// The player hits the block: roll the number and break the block.
void MBDiceBlockHit(s32 playerNo) {
    MBDiceWork *entry;
    s32 count;
    s32 i;

    entry = &MBDiceData[playerNo];

    if (entry->modelId != -1) {
        entry->blockObj->work[0] = 2;

        if (mbDiceMode != 2) {
            sMBDiceValDecide(playerNo);
        }

        
        if (mbDiceMode == 1) {
            count = 0;
            for (i = 0; i < 4; i++) {
                if (MBDiceData[i].sfxId != -1) {
                    count++;
                }
            }
        } else {
            count = 1;
        }

        if (count == 1) {
            HuAudFXStop(entry->sfxId);
        }
        entry->sfxId = -1;
        entry->sfxPauseF = 0;

        if ((mbDiceMode == 2) || (entry->type == 5)) {
            HuAudFXPlay(0x10D);
        } else {
            HuAudFXPlay(0x103);
        }
        
    }
}

// Set dice mode 1 with the block 250 units up. Called for the turn order rolls.
void MBDiceTurnOrderSet(void) {
    mbDiceMode = 1;
    mbDiceHeight = 250.0f;
}

// Return 1 if the player has a dice block model, 0 if not. Not called by any C code.
s32 MBDiceBlockCheck(s32 playerNo) {
    if (~MBDiceData[playerNo].modelId) {
        return 1;
    } else {
        return 0;
    }
}

// Set the value of the player's current roll. Called by board events.
void MBDiceValSet(s32 playerNo, s32 val) {
    MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx] = val;
}

// Decide what the next roll will be.
void MBDiceValForceSet(s32 playerNo, s32 val) {
    MBDiceData[playerNo].predecidedRollValue[MBDiceData[playerNo].rollValueIdx] = val;
}

// Return the value of the player's current roll.
s32 MBDiceValGet(s32 playerNo) {
    return MBDiceData[playerNo].rollValue[MBDiceData[playerNo].rollValueIdx];
}

// Run the rolls for a turn, including the doubles and triples coin bonuses when more
// than one block is used.
static void sMBDiceRollProc(void) {
    f32 scale1;
    f32 scale2;
    f32 scale3;
    f32 scale4;
    f32 scale5;
    f32 scale6;
    f32 scale7;
    f32 scale8;
    f32 scale9;
    f32 scale10;
    f32 angle;
    f32 angle2;
    s32 angleI;
    s32 timer;
    s32 rollNum;
    s32 i, j;
    DiceRollWork *work;
    MBDiceWork *entry;
    timer = 0;
    work = HuPrcCurrentGet()->user_data;
    entry = &MBDiceData[work->playerNo];
    rollNum = 0;
    while (1) {
        switch (work->state) {
            case 0:
                D_80105704_shared_board = 0;
                MBDiceBlockCreate(work->playerNo);
                D_80105704_shared_board = 1;
                work->state++;
                HuPrcSleep(0x14);
                break;
            case 1:
                if (((GwPlayer[work->playerNo].stat & 1) || (HuPadBtnDown[GwPlayer[work->playerNo].pad] & 0x8000)) && !(HmfModelData[MBDiceData[work->playerNo].modelId].attr & 4) && (GWBoardFlagCheck(0x11) == 0)) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;
            case 2:
                if (++timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 0xA, 2);
                    work->state++;
                }
                break;
            case 3:
                HuPrcSleep(20);
                rollNum++;
                if (rollNum != mbDiceNum) {
                    HuPrcSleep(10);
                    timer = 0;
                    MBDiceNumberObjKill(work->playerNo);
                    {
                        s16 *xPtr = &mbDiceNumberPosTbl[rollNum-1][0];
                        s16 *yPtr = &mbDiceNumberPosTbl[rollNum-1][1];
                        sMBDiceNumberPosSet(work->playerNo, entry->rollValueIdx, *xPtr, *yPtr);
                    }
                    entry->rollValueIdx++;
                    work->state = 0;
                } else {
                    if (mbDiceNum != 1) {
                        HuPrcSleep(10);
                        MBDiceNumberObjKill(work->playerNo);
                        {
                            s16 *xPtr = &mbDiceNumberPosTbl[rollNum-1][0];
                            s16 *yPtr = &mbDiceNumberPosTbl[rollNum-1][1];
                            sMBDiceNumberPosSet(work->playerNo, entry->rollValueIdx, *xPtr, *yPtr);
                        }
                        HuPrcSleep(20);
                        if (mbDiceNum == 2) {
                            if (entry->rollValue[0] != entry->rollValue[1]) {
                            } else {
                                HuAudFXPlay(0x15D);
                                if (entry->rollValue[0] == 7) {
                                    MBPlayerVibrate(-1, 3);
                                } else {
                                    MBPlayerVibrate(-1, 2);
                                }
                                for (j = 0; j < 37; j++) {
                                    angle = (f32)(((j * 4) + j) * 4);
                                    scale1 = (sindf(angle) * 0.5f) + 1.0f;
                                    HuSprScaleSet(entry->sprites[0], 0, scale1, (sindf(angle) * 0.5f) + 1.0f);
                                    scale2 = (sindf(angle) * 0.5f) + 1.0f;
                                    HuSprScaleSet(entry->sprites[1], 0, scale2, (sindf(angle) * 0.5f) + 1.0f);
                                    if (entry->rollValue[0] == 0xA) {
                                        scale3 = (sindf(angle) * 0.5f) + 1.0f;
                                        HuSprScaleSet(entry->sprites[0], 1, scale3, (sindf(angle) * 0.5f) + 1.0f);
                                        scale4 = (sindf(angle) * 0.5f) + 1.0f;
                                        HuSprScaleSet(entry->sprites[1], 1, scale4, (sindf(angle) * 0.5f) + 1.0f);
                                    }
                                    HuPrcVSleep();
                                }
                                if (entry->rollValue[0] == 7) {
                                    MBDlgWinExec(0x16, 0x3A24);
                                    MBCoinChangeCreate(work->playerNo, 20);
                                    MBCoinTakeCreate(work->playerNo, 20);
                                } else {
                                    MBDlgWinExec(0x16, 0x3A26);
                                    MBCoinChangeCreate(work->playerNo, 10);
                                    MBCoinTakeCreate(work->playerNo, 10);
                                }
                                CharFXPlayPlayer(0x274, work->playerNo);
                                MBPlayerMotionSet(work->playerNo, 5, 0);
                                HuPrcSleep(0x1E);
                                MBPlayerMotionSet(work->playerNo, -1, 2);
                            }
                        } else {
                            if (mbDiceNum == 3) {
                                if ((entry->rollValue[0] == entry->rollValue[1]) && (entry->rollValue[0] == entry->rollValue[2])) {
                                    if (entry->rollValue[0] == 7) {
                                        mbItemBtnF = 0;
                                        HuAudFXPlay(0x15E);
                                        HuAudSeqVolFadeOut(0);
                                        HuAudSubSeqPlaySilent(0x69);
                                        HuAudSubSeqVolFadeIn(0);
                                        HuAudSubSeqResumeSet(0xF);
                                        MBPlayerVibrate(-1, 4);
                                    } else {
                                        HuAudFXPlay(0x15D);
                                        MBPlayerVibrate(-1, 3);
                                    }
                                    for (i = 0; i < 73; i++, HuPrcVSleep()) {
                                        timer = i;
                                        angleI = (i * 4) + timer;
                                        angle2 = (f32)(angleI * 4);
                                        scale5 = (sindf(angle2) * 0.5f) + 1.0f;
                                        HuSprScaleSet(entry->sprites[0], 0, scale5, (sindf(angleI) * 0.5f) + 1.0f);
                                        scale6 = (sindf(angle2) * 0.5f) + 1.0f;
                                        HuSprScaleSet(entry->sprites[1], 0, scale6, (sindf(angleI) * 0.5f) + 1.0f);
                                        scale7 = (sindf(angle2) * 0.5f) + 1.0f;
                                        HuSprScaleSet(entry->sprites[2], 0, scale7, (sindf(angleI) * 0.5f) + 1.0f);
                                        if (entry->rollValue[0] == 0xA) {
                                            scale8 = (sindf(angle2) * 0.5f) + 1.0f;
                                            HuSprScaleSet(entry->sprites[0], 1, scale8, (sindf(angleI) * 0.5f) + 1.0f);
                                            scale9 = (sindf(angle2) * 0.5f) + 1.0f;
                                            HuSprScaleSet(entry->sprites[1], 1, scale9, (sindf(angleI) * 0.5f) + 1.0f);
                                            scale10 = (sindf(angle2) * 0.5f) + 1.0f;
                                            HuSprScaleSet(entry->sprites[2], 1, scale10, (sindf(angleI) * 0.5f) + 1.0f);
                                        }
                                    }
                                    if (entry->rollValue[0] == 7) {
                                        MBDlgWinExec(0x16, 0x3A25);
                                        MBCoinChangeCreate(work->playerNo, 50);
                                        MBCoinTakeCreate(work->playerNo, 50);
                                        mbDiceRolledF = 1;
                                    } else {
                                        MBDlgWinExec(0x16, 0x3A24);
                                        MBCoinChangeCreate(work->playerNo, 20);
                                        MBCoinTakeCreate(work->playerNo, 20);
                                    }
                                    CharFXPlayPlayer(0x274, work->playerNo);
                                    MBPlayerMotionSet(work->playerNo, 5, 0);
                                    HuPrcSleep(0x1E);
                                    if (entry->rollValue[0] == 7) {
                                        mbItemBtnF = 1;
                                    }
                                    MBPlayerMotionSet(work->playerNo, -1, 2);
                                }
                            }
                        }
                        for (timer = 0; timer < 50; HuPrcVSleep(), timer += 2) {
                            sMBDiceNumberPosSet(work->playerNo, 0, mbDiceNumberPosTbl[0][0] + timer, mbDiceNumberPosTbl[0][1] + (timer / 2));
                            sMBDiceNumberPosSet(work->playerNo, 1, mbDiceNumberPosTbl[1][0] - timer, mbDiceNumberPosTbl[1][1] + (timer / 2));
                            if (mbDiceNum == 3) {
                                sMBDiceNumberPosSet(work->playerNo, 2, mbDiceNumberPosTbl[2][0], mbDiceNumberPosTbl[2][1] + (timer / 2));
                            }
                        }
                        if (mbDiceNum == 2) {
                            HuAudFXPlay(0x140);
                        } else if (mbDiceNum == 3) {
                            HuAudFXPlay(0x146);
                        }
                        mbDiceNum = 1;
                        entry->rollValueIdx = 0;
                        entry->rollValue[0] += entry->rollValue[1] + entry->rollValue[2];
                        entry->rollValue[2] = 0;
                        entry->rollValue[1] = 0;
                        MBDiceNumberKill(work->playerNo);
                        MBDiceNumberDisp(work->playerNo);
                        HuPrcSleep(20);
                    }
                    omDelPrcObj(0);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Start the dice roll process for a player and return it.
Process* MBDiceRollCreate(s32 playerNo) {
    Process* proc = omAddPrcObj(sMBDiceRollProc, 0, 0, 0x40);
    DiceRollData* work = HuMemMemoryAlloc(proc->heap, sizeof(DiceRollData));

    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    return proc;
}

// The star comes out of the hidden block and goes to the player.
static void sMBKakusiStarGetProc(void) {
    Vec pos;
    GW_PLAYER* player;
    Object* star;
    Object* playerObj;
    Vec* starPos;
    f32 scale;
    f32 angle;
    s32 effect;
    StarTarget* target;
    s32 i;

    target = HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(CUR_PLAYER);
    HuAudFXPlay(0x11B);
    star = MBModelCreate(0x1AU, NULL);
    star->flags |= 4;
    MBModelCameraFace(star);
    HuVecCopyXYZ(&star->coords, target->coords.x, target->coords.y + 10.0f, target->coords.z - 10.0f);
    HuVecCopyXYZ(&pos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
    star->velocity.x = 15.0f;
    effect = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(effect, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(effect, 15.0f);
    Hu3DModelCameraSet(effect, 1);
    HuParticleEmitterPosSet(effect, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);
    
    for (scale = 0.0f, i = 0; i < 6; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(effect, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(effect, scale * 15.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(effect, scale * 15.0f);
    HuPrcSleep(0x14);
    MBHitBlockWaitSet();

    //? this seems overlay complex for how simple it is
    while (1) {
        if (mbHitBlockWaitF != 0) {
            HuPrcVSleep();
        } else {
            break;
        }        
    }

    
    HuAudFXPlay(0x132);
    angle = 0.0f;
    playerObj = player->player_obj;
    HuVecCopyXYZ(&pos, playerObj->coords.x, playerObj->coords.y - 10.0f, playerObj->coords.z);
    starPos = &star->coords;
    MBPlayerPosMoveCreate(starPos, &pos, starPos, 0x28);

    for (i = 0; i < 0x28; i++) {
        HuMtxRotYF(HmfModelData[star->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&star->scale, scale, scale, scale);
        HuParticleEmitterWidthSet(effect, scale * 15.0f);
        HuParticleEmitterPosSet(effect, star->coords.x, star->coords.y + star->velocity.x, star->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(star);
    HuParticleEmitterKill(effect);
    MBPlayerVibrate(-1, 5);
    HuAudSeqVolFadeOut(0xE);

    GwPlayer[GwSystem.current_player_index].star++;

    if (GwPlayer[GwSystem.current_player_index].star > STARS_MAX) {
        GwPlayer[GwSystem.current_player_index].star = STARS_MAX;
    }
    
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlayPlayer(0x262, GwSystem.current_player_index);
    HuPrcSleep(16);
    HuSndMusPause(HuAudSeqId);
    HuAudSubSeqPlaySilent(0x6F);
    HuAudSubSeqVolFadeIn(0);
    HuPrcSleep(110);
    HuSndMusResume(HuAudSeqId, 0);
    HuAudSeqVolFadeIn(0xF);
    omDelPrcObj(NULL);
}

// Run sMBKakusiStarGetProc as a child process and wait for it, with item buttons turned off.
static void sMBKakusiStarGet(void* playerObj) {
    Process* proc;

    mbItemBtnF = 0;
    proc = omAddPrcObj(sMBKakusiStarGetProc, 0x4800U, 0, 0);
    proc->user_data = playerObj;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Process for a hidden Star block: the block appears, the player jumps into it and then the Star
// is awarded.
static void sMBKakusiStarProc(void) {
    MBKakusiWork *work;
    s32 timer;

    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_80105704_shared_board = 0;
                sMBHitBlockCreate(work->playerNo);
                D_80105704_shared_board = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (mbHitBlockWaitF == 0) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                sMBKakusiStarGet(GwPlayer[work->playerNo].player_obj);
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Hidden star block.
Process* MBKakusiStarCreate(s32 playerNo) {
    Process* proc;
    MBKakusiWork* work;

    proc = omAddPrcObj(sMBKakusiStarProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(MBKakusiWork));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

// Hidden item block: show the item and give it if there is a free slot.
static void sMBKakusiItemProc(void) {
    MBKakusiWork *work;
    f32 scale, amp, angle;
    s32 grp, anim;
    s32 gotItem, timer, i;
    void *data;

    gotItem = 0;
    work = HuPrcCurrentGet()->user_data;
    timer = 0;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_80105704_shared_board = 0;
                sMBHitBlockCreate(work->playerNo);
                D_80105704_shared_board = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (mbHitBlockWaitF == 0) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;

            case 2:
                timer++;
                if (timer >= 5) {
                    MBDiceBlockHit(work->playerNo);
                    MBPlayerMotionShiftSet(work->playerNo, -1, 0, 10, 2);
                    work->state++;
                }
                break;

            case 3:
                HuAudFXPlay(0x19);
                grp = HuSprGrpCreate(1, 5);
                data = DataRead(mbItemSprFileTbl[work->itemId]);
                anim = HuSprResRead(data);
                DataClose(data);
                HuSprResSet(grp, 0, anim, 0);
                HuSprPriSet(grp, 0, 0xB);
                HuSprAnmModeSet(grp, 0, 0);
                HuSprAttrSet(grp, 0, 0x180C);
                HuSprPosSet(grp, 0, 160, 90);
                HuSprAlphaSet(grp, 0, 0);

                amp = 1.0f / sindf(20.0f);
                
                for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
                    //temp variables seem to not impact codegen?
                    f32 scaleX = sindf(angle) * amp * 0.8f + 0.2f;
                    f32 scaleY = sindf(angle) * amp * 0.8f + 0.2f;
                    HuSprScaleSet(grp, 0, scaleX, scaleY);
                    HuSprAlphaSet(grp, 0, 0x100);
                    HuPrcVSleep();
                }
                
                while (angle > 20.0f) {
                    f32 scaleX = sindf(angle) * amp * 0.8f + 0.2f;
                    f32 scaleY = sindf(angle) * amp * 0.8f + 0.2f;
                    HuSprScaleSet(grp, 0, scaleX, scaleY);
                    HuPrcVSleep();
                    angle -= 11.25f;
                }
                HuSprScaleSet(grp, 0, 1.0f, 1.0f);
                HuSprAlphaSet(grp, 0, 0x100);

                MBHitBlockWaitSet();
                HuPrcSleep(5);
                while (!MBHitBlockWaitGet()) {
                    HuPrcVSleep();
                }
                MBHitBlockWaitReset();
                HuPrcSleep(10);

                if (MBItemFindEmpty(work->playerNo) != -1) {
                    gotItem = 1;
                    GwPlayer[work->playerNo].itemNo[MBItemFindEmpty(work->playerNo)] = work->itemId;
                    HuAudFXPlay(0x10);
                } else {
                    for (i = 1; i < 64; i++) {
                        HuSprAlphaSet(grp, 0, 255.0f - (i * 3.984f));
                        HuPrcVSleep();
                    }
                    HuSprAlphaSet(grp, 0, 0);
                }

                HuSprKill(anim);
                HuSprGrpKill(grp);

                if (gotItem != 0) {
                    CharFXPlayPlayer(0x274, work->playerNo);
                    MBPlayerMotionSet(work->playerNo, 5, 0);
                } else {
                    CharFXPlayPlayer(0x286, work->playerNo);
                    MBPlayerMotionSet(work->playerNo, 3, 0);
                }
                
                MBPlayerMotionWait(work->playerNo);
                MBPlayerMotionShiftSet(work->playerNo, -1, 0, 10, 2);
                MBHitBlockWaitSet();
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Start the hidden item block process for a player with the given item and return it.
Process* MBKakusiItemCreate(s32 playerNo, s32 itemId) {
    Process* proc;
    MBKakusiWork* work;

    proc = omAddPrcObj(sMBKakusiItemProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(MBKakusiWork));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    work->itemId = itemId;
    mbHitBlockWaitF = 0;
    return proc;
}

// Process that shows a coin model at an object's x and z for five frames, turning it, then deletes
// it.
static void sMBCoinPopMain(void) {
    Object* coin;
    Object* object;
    f32 angle;
    s32 i;
    
    object = HuPrcCurrentGet()->user_data;
    coin = MBModelCreate(0x19U, NULL);
    HuVecCopyXYZ(&coin->coords, object->coords.x, 0.0f, object->coords.z);
    HuVecCopyXYZ(&coin->scale, 2.0f, 2.0f, 2.0f);
    coin->velocity.x = 35.0f;
    angle = (f32) MBRand(360.0f);

    for (i = 0; i < 5; i++) {
        HuPrcVSleep();
        coin->velocity.x += 3.0f;
        angle += 40.0f;
        HuMtxRotYF(HmfModelData[coin->omObj1->model[0]].mtx, angle);
    }

    MBModelKill(coin);
    omDelPrcObj(NULL);
}

// Start the coin effect over an object. Called by sMBKakusiCoinProc.
static void sMBCoinPopCreate(void* object) {
    omAddPrcObj(sMBCoinPopMain, 0x4800, 0, 0)->user_data = object;
}

// Hidden coin block: 20 coins, one at a time.
static void sMBKakusiCoinProc(void) {
    MBKakusiWork *work;
    s32 i;

    work = HuPrcCurrentGet()->user_data;

    while (TRUE) {
        switch (work->state) {
            case 0:
                D_80105704_shared_board = 0;
                sMBHitBlockCreate(work->playerNo);
                D_80105704_shared_board = 1;
                work->state++;
                HuPrcSleep(20);
                break;

            case 1:
                if (mbHitBlockWaitF == 0) {
                    work->state++;
                    mbCameraBtnF = 0;
                    mbItemUseBtnF = 0;
                }
                break;

            case 2:
                MBHitBlockWaitSet();
                for (i = 0; i < 20; i++) {
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(GwPlayer[work->playerNo].player_obj, 8.0f, -2.4f);
                    HuPrcSleep(2);
                    sMBCoinPopCreate(GwPlayer[work->playerNo].player_obj);
                    MBCoinTakeCreate(work->playerNo, 1);
                    if (i == 19) {
                        MBDiceBlockHit(work->playerNo);
                    }
                    MBModelJumpWait(GwPlayer[work->playerNo].player_obj);
                }
                CharFXPlayPlayer(0x274, work->playerNo);
                MBPlayerMotionSet(work->playerNo, 5, 0);
                HuPrcSleep(30);
                MBPlayerMotionSet(work->playerNo, -1, 2);
                work->state++;
                break;

            case 3:
                omDelPrcObj(NULL);
                break;
        }
        HuPrcVSleep();
    }
}

// Start the hidden coin block process for a player and return it.
Process* MBKakusiCoinCreate(s32 playerNo) {
    Process* proc;
    MBKakusiWork* work;

    proc = omAddPrcObj(sMBKakusiCoinProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(MBKakusiWork));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

// Return the hit block wait flag.
u8 MBHitBlockWaitGet(void) {
    return mbHitBlockWaitF;
}

// Set the hit block wait flag, which holds a hidden block process back.
void MBHitBlockWaitSet(void) {
    mbHitBlockWaitF = 1;
}

// Clear the hit block wait flag.
void MBHitBlockWaitReset(void) {
    mbHitBlockWaitF = 0;
}


// Stop the player's dice sound and remember that it was paused. Called when the game is paused.
void MBDiceSoundStop(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];

    if (entry->sfxId != -1) {
        HuAudFXStop(entry->sfxId);
        entry->sfxId = -1;
    }
    entry->sfxPauseF = 1;
}

// Restart the dice sound stopped by MBDiceSoundStop, if the block is still rolling.
void MBDiceSoundResume(s32 playerNo) {
    MBDiceWork* entry;
    
    entry = &MBDiceData[playerNo];
    if ((entry->sfxPauseF == 1) && (entry->modelId != -1)) {
        if ((entry->blockObj != NULL) && (entry->blockObj->work[0] != 2) && (entry->type != 5) && (mbDiceMode != 2)) {
            entry->sfxId = HuAudFXPlay(0x100);
        }
    }
    entry->sfxPauseF = 0;
}

// Set the dice mode. Not called by any C code.
void MBDiceModeSet(s8 mode) {
    mbDiceMode = mode;
}

//unused
void MBDiceValIdxSet(s32 playerNo, s32 idx) {
    MBDiceData[playerNo].rollValueIdx = idx;
}

// Set how many dice blocks the next roll uses.
void MBDiceNumSet(s32 playerNo, s32 num) {
    mbDiceNum = num;
}

// Place a number, showing the second digit when it is 10 or more.
static void sMBDiceNumberPosSet(s32 playerNo, s32 idx, s32 x, s32 y) {
    MBDiceWork *entry;

    entry = &MBDiceData[playerNo];

    if (entry->rollValue[idx] >= 10) {
        HuSprAttrReset(entry->sprites[idx], 1, 0x8000);
        HuSprPosSet(entry->sprites[idx], 0, x + 10, y);
        HuSprPosSet(entry->sprites[idx], 1, -0x1C, 0);
    } else {
        HuSprAttrSet(entry->sprites[idx], 1, 0x8000);
        HuSprPosSet(entry->sprites[idx], 0, x, y);
    }
}

// Move the player's dice block back above the player. Not called by any C code.
void MBDiceBlockPosReset(s32 playerNo) {
    MBDiceWork* entry = &MBDiceData[playerNo];
    
    if (entry->blockObj != NULL) {
        entry->blockObj->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        entry->blockObj->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        entry->blockObj->trans.z = GwPlayer[playerNo].player_obj->coords.z;
    }
}

// Return the type of the player's dice.
s32 MBDiceTypeGet(s32 playerNo) {
    return MBDiceData[playerNo].type;
}

// Process that raises the music volume from 96 to 127 in steps, then ends.
static void sMBMusicFadeUpProc(void) {
    f32 volume = 96.0f;

    HuAudSeqVolSet(0x60);

    while (volume < 127.0f) {
        HuPrcVSleep();
        volume += 1.9375f;
        if (volume >= 127.0f) {
            volume = 127.0f;
        }
        HuAudSeqVolSet(volume);
    }
    omDelPrcObj(NULL);
}

// Process that lowers the music volume from 127 to 96 in steps, then ends.
static void sMBMusicFadeDownProc(void) {
    f32 volume = 127.0f;
    
    HuAudSeqVolSet(0x7F);
    while (volume > 96.0f) {
        HuPrcVSleep();
        volume -= 1.9375f;
        if (volume <= 96.0f) {
            volume = 96.0f;
        }
        HuAudSeqVolSet(volume);
    }
    omDelPrcObj(NULL);
}

// Fade the music between full volume (127) and 96.
void MBMusicFadeDown(void) {
    omAddPrcObj(sMBMusicFadeDownProc, 0xEFFF, 0, 0);
}

// Start the music volume fade up. Called by MBStart.
void MBMusicFadeUp(void) {
    omAddPrcObj(sMBMusicFadeUpProc, 0xEFFF, 0, 0);
}
