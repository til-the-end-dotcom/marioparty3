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

// The dice block and its number, the hidden blocks (star, item, coins) that are hit the
// same way, and music volume fades.
// Dice types: 0 normal (1..10), 3 rolls 1..3, 5 rolls nothing. Mode 1 is the turn order
// roll, where no two players may get the same number.

typedef struct DiceRollWork {
    s32 playerNo;
    s32 state;
} DiceRollWork;

typedef struct DiceRollData {
    s32 playerNo;
    s32 state;
    char unk_08[8];
} DiceRollData; //sizeof 0x10

typedef struct UnkCoinProc {
    /* 0x00 */ s32  playerNo;
    /* 0x04 */ s32  state;
    /* 0x08 */ s32  itemId;    // also indexes the D_8010197C texture table
    /* 0x0C */ char unk_0C[4];
} UnkCoinProc;

typedef struct StarTarget {
    char unk_00[0xC];
    Vec coords;
} StarTarget;

extern s32 D_80100D90_shared_board;
extern s16 D_80100D94_shared_board[3][2];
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
    UnkDiceRelated* entry;

    entry = &D_800CDBD0_main[playerNo];
    if ((entry->unk28 == -1) && (entry->dice->work[0] == 1)) {
        entry->unk28 = HuAudFXPlay(0x100);
    }
}

// Block states in work[0]: 0 appear and spin, 1 bob while waiting, 2 break apart.
static void sMBDiceBlockMain(omObjData *obj) {
    UnkDiceRelated *entry;
    f32 size;
    f32 scale;
    f32 decay;
    s32 i;

    entry = &D_800CDBD0_main[obj->work[3]];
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
                        if (D_800CDBD0_main[i].unk28 != -1) {
                            break;
                        }
                    }
                    
                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            return;
                        } else {
                            entry->unk28 = HuAudFXPlay(0x100);
                            return;
                        }
                    }
                    entry->unk28 = D_800CDBD0_main[i].unk28;
                } else if ((entry->unk2A == 0) && (entry->unk_0A != 5) &&
                           (mbDiceMode != 2) &&
                           (mbDiceDispF != 0)) {
                    entry->unk28 = HuAudFXPlay(0x100);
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
            Hu3DModelExplodeSet(*obj->model, entry->unk40, entry->unk44, 2);
            if (HmfPauseF == 0) {
                entry->unk48 += 39.0f;
                entry->unk40 += 0.05f;
                entry->unk44 = ((10.0f - entry->unk44) / 30.0f) + entry->unk44;
                if (entry->unk40 > 1.0f) {
                    MBDiceBlockKill(obj->work[3]);
                }
            }
            break;
    }
}

// Keep the rolled number above the player and move it towards its place on screen.
static void sMBDiceNumberMain(omObjData *obj) {
    UnkDiceRelated *entry;
    Vec pos;
    f32 pos2d[2];
    u32 idx;

    entry = &D_800CDBD0_main[obj->work[3]];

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

static void sMBDiceNumberFollowMain(omObjData *obj) {
    UnkDiceRelated *entry;
    Vec pos;
    f32 pos2d[2];
    s8 idx;

    entry = &D_800CDBD0_main[obj->work[3]];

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
            D_800CDBD0_main[i].rollValue[j] = 0;
            D_800CDBD0_main[i].predecidedRollValue[j] = 0;
        }
    }
    D_800CC0C0_main = 0;
}

// Reset the dice state of every player.
void MBDiceInit(void) {
    UnkDiceRelated *entry;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        entry = &D_800CDBD0_main[i];

        for (j = 0; j < DICE_TOTAL; j++) {
            entry->sprites[j] = -1;
            entry->predecidedRollValue[j] = 0;
        }

        entry->rollValueIdx = 0;
        entry->unk_16 = -1;
        entry->unk_18 = -1;
        entry->unk_30 = NULL;
        entry->unk_26 = -1;
        entry->unk_14 = -1;
        entry->unk_0C = 0;
        entry->dice = NULL;
        entry->unk_38 = NULL;
        entry->omObj = NULL;
        entry->unk_0B = 0;
        entry->unk28 = -1;
        entry->unk2A = 0;
        entry->unk_09 = -1;
    }

    mbDiceMode = 0;
    D_80105704_shared_board = 1;
    mbDiceHeight = 25.0f;
    mbDiceDispF = 1;
    mbDiceNum = 1;
}

// Make the sprites for the player's current number.
void MBDiceNumberSprCreate(s32 playerNo) {
    UnkDiceRelated *entry;
    void *data;
    s32 i;

    entry = &D_800CDBD0_main[playerNo];

    if ((playerNo != 0) && (D_800CDBD0_main[0].unk_14 != -1)) {
        entry->unk_14 = D_800CDBD0_main[0].unk_14;
        D_800CDBD0_main[0].unk_0C++;
    } else if ((entry->rollValueIdx == 0) || (mbDiceNum == 1)) {
        data = DataRead(0x13020D);
        entry->unk_14 = HuSprResRead(data);
        entry->unk_0C = 1;
        DataClose(data);
    }

    entry->sprites[entry->rollValueIdx] = HuSprGrpCreate(2, 5);

    for (i = 0; i < 2; i++) {
        HuSprResSet(entry->sprites[entry->rollValueIdx], i, entry->unk_14, 0);
        HuSprPriSet(entry->sprites[entry->rollValueIdx], i, 0x4000);
        HuSprAttrSet(entry->sprites[entry->rollValueIdx], i, 0x9000);
        HuSprAnmSpeedSet(entry->sprites[entry->rollValueIdx], i, 0.0f);
        HuSprScaleSet(entry->sprites[entry->rollValueIdx], i, 0.0f, 0.0f);
        HuSprAnmSet(entry->sprites[entry->rollValueIdx], i, 0, 0);
        HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], i, 1);
    }

    entry->unk_0B = 1;
}

// Show the player's current rolled number.
void MBDiceNumberDisp(s32 playerNo) {
    UnkDiceRelated *entry;
    omObjData *obj;
    Vec pos;
    f32 pos2d[2];
    s8 idx;

    entry = &D_800CDBD0_main[playerNo];

    if (entry->rollValue[entry->rollValueIdx] != 0) {
        if ((entry->dice == NULL) || (entry->dice->work[0] == 2)) {
            pos.x = GwPlayer[playerNo].player_obj->coords.x;
            pos.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
            pos.z = GwPlayer[playerNo].player_obj->coords.z;
            MBCamera3Dto2D(&pos, pos2d);

            if (entry->sprites[entry->rollValueIdx] == -1) {
                MBDiceNumberSprCreate(playerNo);
                entry->unk_0B = 0;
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

            if (entry->omObj == NULL) {
                if ((MBOvlReturnCheck() == 0) && (mbDiceMode == 0)) {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberMain);
                    entry->omObj = obj;
                    obj->scale.z = 3.0f;
                    obj->work[1] = entry->rollValueIdx;
                } else {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDiceNumberFollowMain);
                    entry->omObj = obj;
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
    UnkDiceRelated *entry = &D_800CDBD0_main[playerNo];
    s8 forcedRoll;
    s32 i;

    if ((entry->unk_0B == 0) ) {
        if ((entry->rollValueIdx == 0)) {
            MBDiceNumberKill(playerNo);
        }
    }

    entry->unk_0B = 0;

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
                if (D_800CDBD0_main[i].rollValue[D_800CDBD0_main[i].rollValueIdx] == entry->rollValue[entry->rollValueIdx]) {
                    break;
                }
            }
        } while (i != 5);
    } else {
        switch (entry->unk_0A) {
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

void MBDiceNumberObjKill(s32 playerNo) {
    UnkDiceRelated* entry = &D_800CDBD0_main[playerNo];

    if (entry->omObj != NULL) {
        omDelObj(entry->omObj);
        entry->omObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
s32 MBDiceNumberKill(s32 playerNo) {
    s32 count = 0;
    UnkDiceRelated *entry = &D_800CDBD0_main[playerNo];
    s32 i;

    for (i = 0; i < DICE_TOTAL; i++) {
        if (entry->sprites[i] != -1) {
            count++;
            HuSprGrpKill(entry->sprites[i]);
            entry->sprites[i] = -1;
        }
    }

    if (entry->unk_14 != -1) {
        if (entry->unk_0C != 0) {
            entry->unk_0C--;
            if (entry->unk_0C == 0) {
                HuSprKill(entry->unk_14);
                entry->unk_14 = -1;
            }
        }
        count++;
    }

    if (entry->omObj != NULL) {
        omDelObj(entry->omObj);
        entry->omObj = NULL;
        count++;
    }

    return count;
}

// Count the number down by one (one step of movement), removing it at zero.
void MBDiceNumberDec(s32 playerNo) {
    UnkDiceRelated* entry = &D_800CDBD0_main[playerNo];

    entry->rollValue[entry->rollValueIdx]--;
    if (entry->rollValue[entry->rollValueIdx] <= 0) {
        MBDiceNumberKill(playerNo);
    }
}

void MBDiceBlockDispOff(s32 playerNo) {
    if (D_800CDBD0_main[playerNo].unk_16 != -1) {
        Hu3DModelAttrChange(D_800CDBD0_main[playerNo].unk_16, 4, 4);
    }
}

void MBDiceBlockHide(s32 playerNo) {
    mbDiceDispF = 0;
    MBDiceBlockDispOff(playerNo);
}

void MBDiceBlockDispOn(s32 playerNo) {
    if (mbDiceDispF != 0) {
        if (D_800CDBD0_main[playerNo].unk_16 != -1) {
            Hu3DModelAttrChange(D_800CDBD0_main[playerNo].unk_16, 4, 0);
        }
    }
}

void MBDiceBlockShow(s32 playerNo) {
    mbDiceDispF = 1;
    MBDiceBlockDispOn(playerNo);
}

// Force the type of the player's next block.
void MBDiceTypeNextSet(s32 playerNo, s8 type) {
    D_800CDBD0_main[playerNo].unk_09 = type;
}

// Make the player's dice block with the texture for its type. Returns the sound handle.
s16 MBDiceBlockCreate(s32 playerNo) {
    UnkDiceRelated *entry;
    omObjData *dice;
    f32 range;
    s8 num;
    s32 rot;
    s32 tile;
    s32 i;
    s16 sfx;

    D_80105700_shared_board = 0;
    entry = &D_800CDBD0_main[playerNo];
    
    if (entry->unk_16 != -1) {
        return -1;
    }
    
    if (entry->rollValueIdx == 0) {
        MBDiceNumberKill(playerNo);
    }

    if (entry->unk_09 != -1) {
        entry->unk_0A = entry->unk_09;
        entry->unk_09 = -1;
    } else {
        entry->unk_0A = 0;
        if (GWBoardFlagCheck(0x10) != 0) {
            entry->unk_0A = 3;
            GWBoardFlagClear(0x10);
        }
        if (mbDiceNum == 2) {
            entry->unk_0A = 2;
        } else if (mbDiceNum == 3) {
            entry->unk_0A = 4;
            if (entry->rollValueIdx == 0) {
                if (D_800CC0C0_main != 0) {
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
            entry->unk_0A = 5;
        }
    }

    entry->unk_16 = Hu3DModelCreate(DataRead(D_80100D60_shared_board[entry->unk_0A]), 0x6A9);
    Hu3DModelCameraSet(entry->unk_16, 1);
    Hu3DModelScaleSet(entry->unk_16, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(entry->unk_16, 0x20000, 0x20000);

    if (entry->unk_0A != 5) {
        entry->unk_2C = DataRead(D_80100D78_shared_board[entry->unk_0A]);
        entry->unk_1A[0] = HmfAnimCreate(HmfModelData[entry->unk_16].hmf, entry->unk_2C, 0, "tile01_DEF");
        entry->unk_1A[1] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile02_DEF");
        entry->unk_1A[2] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile03_DEF");
        entry->unk_1A[3] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile04_DEF");
        entry->unk_1A[4] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile06_DEF");
        entry->unk_1A[5] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, "tile10_DEF");

        tile = rand8() % 10;
        rot = rand8() & 3;
        for (i = 0; i < 6; i++) {
            if ((entry->unk_0A < 3)) {
                if ((entry->unk_0A >= 0)) {
                    HmfAnimBankSet(entry->unk_1A[i], rot);
                }
            }
            HmfAnimFrameSet(entry->unk_1A[i], tile);
        }
    } else {
        entry->unk_2C = NULL;
        for (i = 0; i < 6; i++) {
            entry->unk_1A[i] = -1;
        }
        Hu3DMotionAttrChange(entry->unk_16, 0, 2);
    }

    Hu3DModelRemakeStatic(entry->unk_16);
    Hu3DModelVtxBufferCopy(entry->unk_16);

    dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
    entry->dice = dice;
    *dice->model = entry->unk_16;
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
    entry->unk40 = 0.0f;
    entry->unk44 = 1.0f;

    mbDiceMode = 0;
    sfx = -1;
    if (D_80100D90_shared_board != 0) {
        switch (entry->unk_0A) {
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

static void sMBDiceBlockFileCreate(s32 playerNo, s32 modelDataNum, s32 texDataNum, char *nameTbl[]) {
    UnkDiceRelated *entry = &D_800CDBD0_main[playerNo];
    omObjData *dice;
    s32 i;

    if (entry->unk_16 == -1) {
        if (mbDiceMode == 1) {
            mbDiceHeight = 250.0f;
        } else {
            mbDiceHeight = 25.0f;
        }

        MBDiceNumberKill(playerNo);
        entry->unk_0A = 0;

        entry->unk_16 = Hu3DModelCreate(DataRead(modelDataNum), 0x6A9);
        Hu3DModelCameraSet(entry->unk_16, 1);
        Hu3DModelScaleSet(entry->unk_16, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(entry->unk_16, 0x20000, 0x20000);
        
        
        if (texDataNum != -1) {
            entry->unk_2C = DataRead(texDataNum);
        } else {
            entry->unk_2C = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (nameTbl[i] != 0) {
                if (i == 0) {
                    entry->unk_1A[0] = HmfAnimCreate(HmfModelData[entry->unk_16].hmf, entry->unk_2C, 0, nameTbl[0]);
                } else {
                    entry->unk_1A[1] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, nameTbl[i]);
                }
            } else {
                entry->unk_1A[i] = -1;
            }
        }

        Hu3DModelRemakeStatic(entry->unk_16);
        Hu3DModelVtxBufferCopy(entry->unk_16);
        D_80105700_shared_board = 0;

        dice = omAddObj(-0x8000, 1, 1, -1, sMBDiceBlockMain);
        entry->dice = dice;
        dice->model[0] = entry->unk_16;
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
        entry->unk40 = 0.0f;
        entry->unk44 = 1.0f;

        HuAudFXPlay(0x10E);
    }
}

static void sMBHitBlockCreate(s32 playerNo) {
    char* anims[6] =  {NULL, NULL, NULL, NULL, NULL, NULL}; //TODO: is this right?

    sMBDiceBlockFileCreate(playerNo, 0x1301FB, -1, anims);
    mbDiceMode = 2;
}

s32 const pad2[2] = {0 , 0};

void MBDiceBlockKill(s32 playerNo) {
    UnkDiceRelated *entry = &D_800CDBD0_main[playerNo];
    s32 i;

    if (entry->unk_16 != -1) {
        Hu3DModelKill(entry->unk_16);
        for (i = 0; i < 6; i++) {
            if (entry->unk_1A[i] != -1) {
                HmfAnimKill2(entry->unk_1A[i]);
            }
        }
        if (entry->unk_2C != NULL) {
            DataClose(entry->unk_2C);
        }
        omDelObj(entry->dice);
        entry->dice = NULL;
        entry->unk_16 = -1;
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

void MBDiceKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MBDiceBlockKill(i);
        MBDiceNumberKill(i);
    }
}

// The player hits the block: roll the number and break the block.
void MBDiceBlockHit(s32 playerNo) {
    UnkDiceRelated *entry;
    s32 count;
    s32 i;

    entry = &D_800CDBD0_main[playerNo];

    if (entry->unk_16 != -1) {
        entry->dice->work[0] = 2;

        if (mbDiceMode != 2) {
            sMBDiceValDecide(playerNo);
        }

        
        if (mbDiceMode == 1) {
            count = 0;
            for (i = 0; i < 4; i++) {
                if (D_800CDBD0_main[i].unk28 != -1) {
                    count++;
                }
            }
        } else {
            count = 1;
        }

        if (count == 1) {
            HuAudFXStop(entry->unk28);
        }
        entry->unk28 = -1;
        entry->unk2A = 0;

        if ((mbDiceMode == 2) || (entry->unk_0A == 5)) {
            HuAudFXPlay(0x10D);
        } else {
            HuAudFXPlay(0x103);
        }
        
    }
}

void MBDiceTurnOrderSet(void) {
    mbDiceMode = 1;
    mbDiceHeight = 250.0f;
}

s32 MBDiceBlockCheck(s32 playerNo) {
    if (~D_800CDBD0_main[playerNo].unk_16) {
        return 1;
    } else {
        return 0;
    }
}

void MBDiceValSet(s32 playerNo, s32 val) {
    D_800CDBD0_main[playerNo].rollValue[D_800CDBD0_main[playerNo].rollValueIdx] = val;
}

// Decide what the next roll will be.
void MBDiceValForceSet(s32 playerNo, s32 val) {
    D_800CDBD0_main[playerNo].predecidedRollValue[D_800CDBD0_main[playerNo].rollValueIdx] = val;
}

s32 MBDiceValGet(s32 playerNo) {
    return D_800CDBD0_main[playerNo].rollValue[D_800CDBD0_main[playerNo].rollValueIdx];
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
    UnkDiceRelated *entry;
    timer = 0;
    work = HuPrcCurrentGet()->user_data;
    entry = &D_800CDBD0_main[work->playerNo];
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
                if (((GwPlayer[work->playerNo].stat & 1) || (D_800D5558_main[GwPlayer[work->playerNo].pad] & 0x8000)) && !(HmfModelData[D_800CDBD0_main[work->playerNo].unk_16].unk18 & 4) && (GWBoardFlagCheck(0x11) == 0)) {
                    work->state++;
                    MBPlayerMotionSet(work->playerNo, 2, 0);
                    MBModelJumpSet(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    D_800CDD64_main = 0;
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
                        s16 *xPtr = &D_80100D94_shared_board[rollNum-1][0];
                        s16 *yPtr = &D_80100D94_shared_board[rollNum-1][1];
                        sMBDiceNumberPosSet(work->playerNo, entry->rollValueIdx, *xPtr, *yPtr);
                    }
                    entry->rollValueIdx++;
                    work->state = 0;
                } else {
                    if (mbDiceNum != 1) {
                        HuPrcSleep(10);
                        MBDiceNumberObjKill(work->playerNo);
                        {
                            s16 *xPtr = &D_80100D94_shared_board[rollNum-1][0];
                            s16 *yPtr = &D_80100D94_shared_board[rollNum-1][1];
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
                                        D_800CC0C0_main = 1;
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
                            sMBDiceNumberPosSet(work->playerNo, 0, D_80100D94_shared_board[0][0] + timer, D_80100D94_shared_board[0][1] + (timer / 2));
                            sMBDiceNumberPosSet(work->playerNo, 1, D_80100D94_shared_board[1][0] - timer, D_80100D94_shared_board[1][1] + (timer / 2));
                            if (mbDiceNum == 3) {
                                sMBDiceNumberPosSet(work->playerNo, 2, D_80100D94_shared_board[2][0], D_80100D94_shared_board[2][1] + (timer / 2));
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
    HuSndMusPause(D_800CDBC8_main);
    HuAudSubSeqPlaySilent(0x6F);
    HuAudSubSeqVolFadeIn(0);
    HuPrcSleep(110);
    HuSndMusResume(D_800CDBC8_main, 0);
    HuAudSeqVolFadeIn(0xF);
    omDelPrcObj(NULL);
}

static void sMBKakusiStarGet(void* playerObj) {
    Process* proc;

    mbItemBtnF = 0;
    proc = omAddPrcObj(sMBKakusiStarGetProc, 0x4800U, 0, 0);
    proc->user_data = playerObj;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

static void sMBKakusiStarProc(void) {
    UnkCoinProc *work;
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
                    D_800CDD64_main = 0;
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
    UnkCoinProc* work;

    proc = omAddPrcObj(sMBKakusiStarProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(UnkCoinProc));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

// Hidden item block: show the item and give it if there is a free slot.
static void sMBKakusiItemProc(void) {
    UnkCoinProc *work;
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
                    D_800CDD64_main = 0;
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
                data = DataRead(D_8010197C_shared_board[work->itemId]);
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

Process* MBKakusiItemCreate(s32 playerNo, s32 itemId) {
    Process* proc;
    UnkCoinProc* work;

    proc = omAddPrcObj(sMBKakusiItemProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(UnkCoinProc));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    work->itemId = itemId;
    mbHitBlockWaitF = 0;
    return proc;
}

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

static void sMBCoinPopCreate(void* object) {
    omAddPrcObj(sMBCoinPopMain, 0x4800, 0, 0)->user_data = object;
}

// Hidden coin block: 20 coins, one at a time.
static void sMBKakusiCoinProc(void) {
    UnkCoinProc *work;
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
                    D_800CDD64_main = 0;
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

Process* MBKakusiCoinCreate(s32 playerNo) {
    Process* proc;
    UnkCoinProc* work;

    proc = omAddPrcObj(sMBKakusiCoinProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(UnkCoinProc));
    proc->user_data = work;
    work->playerNo = playerNo;
    work->state = 0;
    mbHitBlockWaitF = 0;
    return proc;
}

u8 MBHitBlockWaitGet(void) {
    return mbHitBlockWaitF;
}

void MBHitBlockWaitSet(void) {
    mbHitBlockWaitF = 1;
}

void MBHitBlockWaitReset(void) {
    mbHitBlockWaitF = 0;
}


void MBDiceSoundStop(s32 playerNo) {
    UnkDiceRelated* entry = &D_800CDBD0_main[playerNo];

    if (entry->unk28 != -1) {
        HuAudFXStop(entry->unk28);
        entry->unk28 = -1;
    }
    entry->unk2A = 1;
}

void MBDiceSoundResume(s32 playerNo) {
    UnkDiceRelated* entry;
    
    entry = &D_800CDBD0_main[playerNo];
    if ((entry->unk2A == 1) && (entry->unk_16 != -1)) {
        if ((entry->dice != NULL) && (entry->dice->work[0] != 2) && (entry->unk_0A != 5) && (mbDiceMode != 2)) {
            entry->unk28 = HuAudFXPlay(0x100);
        }
    }
    entry->unk2A = 0;
}

void MBDiceModeSet(s8 mode) {
    mbDiceMode = mode;
}

//unused
void MBDiceValIdxSet(s32 playerNo, s32 idx) {
    D_800CDBD0_main[playerNo].rollValueIdx = idx;
}

// Set how many dice blocks the next roll uses.
void MBDiceNumSet(s32 playerNo, s32 num) {
    mbDiceNum = num;
}

// Place a number, showing the second digit when it is 10 or more.
static void sMBDiceNumberPosSet(s32 playerNo, s32 idx, s32 x, s32 y) {
    UnkDiceRelated *entry;

    entry = &D_800CDBD0_main[playerNo];

    if (entry->rollValue[idx] >= 10) {
        HuSprAttrReset(entry->sprites[idx], 1, 0x8000);
        HuSprPosSet(entry->sprites[idx], 0, x + 10, y);
        HuSprPosSet(entry->sprites[idx], 1, -0x1C, 0);
    } else {
        HuSprAttrSet(entry->sprites[idx], 1, 0x8000);
        HuSprPosSet(entry->sprites[idx], 0, x, y);
    }
}

void MBDiceBlockPosReset(s32 playerNo) {
    UnkDiceRelated* entry = &D_800CDBD0_main[playerNo];
    
    if (entry->dice != NULL) {
        entry->dice->trans.x = GwPlayer[playerNo].player_obj->coords.x;
        entry->dice->trans.y = GwPlayer[playerNo].player_obj->coords.y + mbDiceHeight;
        entry->dice->trans.z = GwPlayer[playerNo].player_obj->coords.z;
    }
}

s32 MBDiceTypeGet(s32 playerNo) {
    return D_800CDBD0_main[playerNo].unk_0A;
}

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

void MBMusicFadeUp(void) {
    omAddPrcObj(sMBMusicFadeUpProc, 0xEFFF, 0, 0);
}
