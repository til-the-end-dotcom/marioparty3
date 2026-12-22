#include "common.h"
#include "ovl_81.h"

extern u8 mbdDiceDispF;

extern u8 mbdDiceDispF;

extern u8 mbdDiceDispF;

extern s8 mbdDiceWork;

extern u8 mbdDiceDispF;
extern f32 D_800A0A7C_main;
void MBDDiceBlockKill(s32 arg0);

void sMBDDiceNumberPosSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void sMBDDiceNumberPosSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void sMBDDiceNumberMain(omObjData *);
void sMBDDiceNumberFollowMain(omObjData *);
void MBDDiceNumberSprCreate(s32);
void sMBDDiceNumberPosSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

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
    UnkDiceRelated *dice = &D_800CDBD0_main[player];

    if (dice->unk28 == -1 && dice->dice->work[0] == 1) {
        if (dice->unk_0A == 1) {
            dice->unk28 = HuAudFXPlay(0x1D5);
        } else {
            dice->unk28 = HuAudFXPlay(0x100);
        }
    }
}

// Block states in work[0]: 0 appear and spin, 1 bob while waiting, 2 break apart.
void sMBDDiceBlockMain(omObjData *arg0) {
    UnkDiceRelated *entry;
    f32 base;
    f32 scale;
    f32 decay;
    s32 i;

    entry = &D_800CDBD0_main[arg0->work[3]];
    if (mbdDiceMode == 1) {
        base = 1.0f;
    } else {
        base = 0.1f;
    }

    switch (arg0->work[0]) {
        case 0:
            if (HmfPauseF != 0) {
                return;
            }
            arg0->trans.y = GwPlayer[arg0->work[3]].player_obj->coords.y + mbdDiceHeight;

            scale = (sindf(arg0->work[1] * 2) * entry->unk48 * base) + base;
            arg0->scale.x = arg0->scale.y = arg0->scale.z = scale;

            arg0->rot.y += 22.5f;
            arg0->work[1] = (arg0->work[1] + 25) % 180;

            decay = entry->unk48 - 0.05;
            entry->unk48 = decay;
            if (decay <= 0.0f) {
                entry->unk48 = 0.0f;
                arg0->scale.x = arg0->scale.y = arg0->scale.z = base;
                arg0->work[1] = 0;
                arg0->work[0] = 1;

                if (mbdDiceMode == 1) {
                    for (i = 0; i < 4; i++) {
                        if (D_800CDBD0_main[i].unk28 != -1) {
                            break;
                        }
                    }

                    if (i == 4) {
                        if (GwSystem.current_board_index == 8) {
                            entry->unk28 = HuAudFXPlay(0x10B);
                        } else {
                            entry->unk28 = HuAudFXPlay(0x100);
                        }
                        return;
                    } else {
                        entry->unk28 = D_800CDBD0_main[i].unk28;
                        return;
                    }
                } else if ((entry->unk2A != 0) || (mbdDiceMode == 2) ||
                           (entry->unk_0A == 2) || (mbdDiceDispF == 0)) {
                    return;
                } else if (entry->unk_0A == 1) {
                    entry->unk28 = HuAudFXPlay(0x1D5);
                } else {
                    entry->unk28 = HuAudFXPlay(0x100);
                }
            }
            break;

        case 1:
            if (HmfPauseF == 0) {
                arg0->trans.y = GwPlayer[arg0->work[3]].player_obj->coords.y + mbdDiceHeight + (sindf(arg0->work[1] * 2) * 10.0f * base);
                arg0->work[1] = (arg0->work[1] + 5) % 180;
                return;
            }
            break;

        case 2:
            D_800A0A7C_main = entry->unk48;
            Hu3DModelObjAllAttrChange(*arg0->model, 0x22000, 0x20000);
            Hu3DModelExplodeSet(*arg0->model, entry->unk40, entry->unk44, 2);
            if (HmfPauseF == 0) {
                entry->unk48 += 39.0f;
                entry->unk40 += 0.05f;
                entry->unk44 = ((10.0f - entry->unk44) / 30.0f) + entry->unk44;
                if (entry->unk40 > 1.0f) {
                    MBDDiceBlockKill(arg0->work[3]);
                }
            }
            break;
    }
}

// Keep the rolled number above the player and move it towards its place on screen.
void sMBDDiceNumberMain(omObjData *arg0) {
    UnkDiceRelated *entry;
    Vec pos;
    Vec2f pos2d;
    f32 scale;
    u32 roll;

    entry = &D_800CDBD0_main[arg0->work[3]];

    if ((arg0->work[0] == 0) && (HmfPauseF == 0)) {
        arg0->scale.x = (sindf(arg0->rot.x) * arg0->scale.z) + 1.0f;
        arg0->rot.x += 20.0f;
        arg0->scale.z -= 0.15;

        if (arg0->rot.x >= 360.0f) {
            arg0->rot.x -= 360.0f;
        }
        if (arg0->scale.z <= 0.0f) {
            arg0->scale.x = 1.0f;
            arg0->work[0] = 1;
        }
    }

    HuSprScaleSet(entry->sprites[arg0->work[1]], 0, arg0->scale.x / 2.0f, arg0->scale.x / 2.0f);
    HuSprScaleSet(entry->sprites[arg0->work[1]], 1, arg0->scale.x / 2.0f, arg0->scale.x / 2.0f);

    roll = arg0->work[1];
    HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll] % 10, 0);
    HuSprAnmModeSet(entry->sprites[arg0->work[1]], 0, 1);

    roll = arg0->work[1];
    HuSprAnmSet(entry->sprites[roll], 1, entry->rollValue[roll] / 10, 0);
    HuSprAnmModeSet(entry->sprites[arg0->work[1]], 1, 1);

    pos.x = GwPlayer[arg0->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[arg0->work[3]].player_obj->coords.y + mbdDiceHeight + arg0->trans.y;
    pos.z = GwPlayer[arg0->work[3]].player_obj->coords.z;
    MBDCamera3Dto2D(&pos, &pos2d);

    HuSprPosSet(entry->sprites[arg0->work[1]], 0, pos2d.x, pos2d.y - 8.0f);

    if ((pos2d.x >= 0.0f) && (pos2d.x <= 320.0f) &&
        (pos2d.y >= 0.0f) && (pos2d.y <= 240.0f)) {
        sMBDDiceNumberPosSet(arg0->work[3], arg0->work[1], 160,
                              120 - (s32)(MBDCameraZoomGet() * 24.0f));
    }
}

// Keep the dice number above the player.
void sMBDDiceNumberFollowMain(omObjData *arg0) {
    UnkDiceRelated *entry;
    Vec pos;
    Vec2f pos2d;
    f32 scale;
    s8 roll;

    entry = &D_800CDBD0_main[arg0->work[3]];

    if ((arg0->work[0] == 0) && (HmfPauseF == 0)) {
        arg0->scale.x = (sindf(arg0->rot.x) * arg0->scale.z) + 1.0f;

        arg0->rot.x += 20.0f;
        if (arg0->rot.x >= 360.0f) {
            arg0->rot.x -= 360.0f;
        }

        arg0->scale.z -= 0.05;
        if (arg0->scale.z <= 0.0f) {
            arg0->scale.x = 1.0f;
            arg0->work[0] = 1;
        }
    }

    HuSprScaleSet(entry->sprites[entry->rollValueIdx], 0, arg0->scale.x, arg0->scale.x);

    roll = entry->rollValueIdx;
    HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll], 0);
    HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, 1);

    pos.x = GwPlayer[arg0->work[3]].player_obj->coords.x;
    pos.y = GwPlayer[arg0->work[3]].player_obj->coords.y + mbdDiceHeight + arg0->trans.y;
    pos.z = GwPlayer[arg0->work[3]].player_obj->coords.z;
    MBDCamera3Dto2D(&pos, &pos2d);

    HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d.x, pos2d.y);
}

// Clear every player's rolled numbers.
void MBDDiceValueClearAll(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            D_800CDBD0_main[i].rollValue[j] = 0;
            D_800CDBD0_main[i].predecidedRollValue[j] = 0;
        }
    }
}

// Reset the dice state of all players.
void MBDDiceInit(void) {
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

    mbdDiceMode = 0;
    mbdDiceWork = 1;
    mbdDiceHeight = 25.0f;
    mbdDiceDispF = 1;
    mbdDiceDispF = 1;
}

// Create the sprites for one digit of the roll.
void MBDDiceNumberSprCreate(s32 arg0) {
    UnkDiceRelated *entry;
    void *data;
    s32 i;

    entry = &D_800CDBD0_main[arg0];

    if ((arg0 != 0) && (D_800CDBD0_main[0].unk_14 != -1)) {
        entry->unk_14 = D_800CDBD0_main[0].unk_14;
        D_800CDBD0_main[0].unk_0C++;
    } else {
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
void MBDDiceNumberDraw(s32 arg0) {
    UnkDiceRelated *entry;
    omObjData *obj;
    Vec pos;
    Vec2f pos2d;
    s8 roll;

    entry = &D_800CDBD0_main[arg0];

    if (entry->rollValue[entry->rollValueIdx] != 0) {
        if ((entry->dice == NULL) || (entry->dice->work[0] == 2)) {
            pos.x = GwPlayer[arg0].player_obj->coords.x;
            pos.y = GwPlayer[arg0].player_obj->coords.y + mbdDiceHeight;
            pos.z = GwPlayer[arg0].player_obj->coords.z;
            MBDCamera3Dto2D(&pos, &pos2d);

            if (entry->sprites[entry->rollValueIdx] == -1) {
                MBDDiceNumberSprCreate(arg0);
                entry->unk_0B = 0;
            } else {
                roll = entry->rollValueIdx;
                HuSprAnmSet(entry->sprites[roll], 0, entry->rollValue[roll], 0);
                HuSprPriSet(entry->sprites[entry->rollValueIdx], 0, 0x4000);
                HuSprAnmModeSet(entry->sprites[entry->rollValueIdx], 0, 1);
            }

            if ((MBDOvlReturnCheck() == 0) && (mbdDiceMode == 0)) {
                sMBDDiceNumberPosSet(arg0, entry->rollValueIdx, pos2d.x, pos2d.y - 8.0f);
            } else {
                HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, pos2d.x, pos2d.y);
            }

            if ((pos2d.x >= 0.0f) && (pos2d.x <= 320.0f) &&
                (pos2d.y >= 0.0f) && (pos2d.y <= 240.0f)) {
                HuSprPosSet(entry->sprites[entry->rollValueIdx], 0, 160,
                                   120 - (s32)(MBDCameraZoomGet() * 24.0f));
            }

            HuSprAttrReset(entry->sprites[entry->rollValueIdx], 0, 0x8000);

            if (entry->omObj == NULL) {
                if ((MBDOvlReturnCheck() == 0) && (mbdDiceMode == 0)) {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDDiceNumberMain);
                    entry->omObj = obj;
                    obj->scale.z = 3.0f;
                    obj->work[1] = entry->rollValueIdx;
                } else {
                    obj = omAddObj(-0x8000, 0, 0, -1, sMBDDiceNumberFollowMain);
                    entry->omObj = obj;
                    obj->scale.z = 1.0f;
                }
                obj->work[0] = 0;
                obj->work[3] = arg0;
                obj->scale.x = 0.0f;
                obj->rot.x = 270.0f;
                obj->trans.y = 0.0f;
            }
        }
    }
}

s32 MBDDiceNumberKill(s32);

// Choose the number: a forced value if one was set, otherwise random for the dice type.
void sMBDDiceValDecide(s32 arg0) {
    UnkDiceRelated *entry = &D_800CDBD0_main[arg0];
    s32 i;

    if ((entry->unk_0B == 0)) {
        if ((entry->rollValueIdx == 0)) {
            MBDDiceNumberKill(arg0);
        }
    }

    entry->unk_0B = 0;

    if (mbdDiceMode == 1) {
        do {
            if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                entry->predecidedRollValue[entry->rollValueIdx] = 0;
            } else {
                entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
            }

            for (i = 0; i < 5; i++) {
                if (i == arg0) {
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
                if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                    entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                    entry->predecidedRollValue[entry->rollValueIdx] = 0;
                } else {
                    entry->rollValue[entry->rollValueIdx] = (rand8() % 10) + 1;
                }
                break;
            case 2:
                if (entry->predecidedRollValue[entry->rollValueIdx] != 0) {
                    entry->rollValue[entry->rollValueIdx] = entry->predecidedRollValue[entry->rollValueIdx];
                    entry->predecidedRollValue[entry->rollValueIdx] = 0;
                } else {
                    entry->rollValue[entry->rollValueIdx] = (rand8() % 3) + 1;
                }
                break;
        }
    }

    MBDDiceNumberDraw(arg0);
}

// Stop the number following the player.
void MBDDiceNumberFollowKill(s32 arg0) {
    UnkDiceRelated *temp_s0;
    omObjData *temp_a0;
    temp_s0 = &D_800CDBD0_main[arg0];
    temp_a0 = temp_s0->omObj;
    if (temp_a0 != NULL) {
        omDelObj(temp_a0);
        temp_s0->omObj = NULL;
    }
}

// Remove the number sprites. Returns how many things were removed.
s32 MBDDiceNumberKill(s32 arg0) {
    s32 count = 0;
    UnkDiceRelated *entry = &D_800CDBD0_main[arg0];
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
void MBDDiceNumberDecrement(s32 player) {
    UnkDiceRelated *dice = &D_800CDBD0_main[player];

    dice->rollValue[dice->rollValueIdx]--;
    if (dice->rollValue[dice->rollValueIdx] <= 0) {
        MBDDiceNumberKill(player);
    }
}

// Hide the dice block.
void MBDDiceBlockDispOff(s32 player) {
    if (D_800CDBD0_main[player].unk_16 != -1) {
        Hu3DModelAttrChange(D_800CDBD0_main[player].unk_16, 4, 4);
    }
}

// Remove the dice number drawn over the block.
void MBDDiceBlockNumberKill(s32 arg0) {
    mbdDiceDispF = 0;
    MBDDiceBlockDispOff(arg0);
}

// Show the dice block.
void MBDDiceBlockDispOn(s32 arg0) {
    if (mbdDiceDispF != 0) {
        if (D_800CDBD0_main[arg0].unk_16 != -1) {
            Hu3DModelAttrChange(D_800CDBD0_main[arg0].unk_16, 4, 0);
        }
    }
}

// Make the dice block visible again.
void MBDDiceBlockShow(s32 arg0) {
    mbdDiceDispF = 1;
    MBDDiceBlockDispOn(arg0);
}

// Choose which kind of dice block is made next.
void MBDDiceTypeNextSet(s32 arg0, s8 arg1) {
    D_800CDBD0_main[arg0].unk_09 = arg1;
}

// Create a player's dice block.
s16 MBDDiceBlockCreate(s32 player) {
    UnkDiceRelated *dice = &D_800CDBD0_main[player];
    omObjData *obj;
    u8 color;
    s32 face;
    s16 sound;
    s32 i;

    if (dice->unk_16 != -1) {
        return -1;
    }
    if (dice->rollValueIdx == 0) {
        MBDDiceNumberKill(player);
    }
    if (dice->unk_09 != -1) {
        dice->unk_0A = dice->unk_09;
        dice->unk_09 = -1;
    } else {
        dice->unk_0A = 0;
    }
    dice->unk_16 = Hu3DModelCreate(DataRead(mbdDiceBlockModelTbl[dice->unk_0A]), 0x6A9);
    Hu3DModelCameraSet(dice->unk_16, 1);
    Hu3DModelScaleSet(dice->unk_16, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(dice->unk_16, 0x20000, 0x20000);
    dice->unk_2C = DataRead(mbdDiceBlockAnimTbl[dice->unk_0A]);
    dice->unk_1A[0] = HmfAnimCreate(HmfModelData[dice->unk_16].hmf, dice->unk_2C, 0, "tile01_DEF");
    dice->unk_1A[1] = HmfAnimLink(HmfModelData[dice->unk_16].hmf, dice->unk_1A[0], 0, "tile02_DEF");
    dice->unk_1A[2] = HmfAnimLink(HmfModelData[dice->unk_16].hmf, dice->unk_1A[0], 0, "tile03_DEF");
    dice->unk_1A[3] = HmfAnimLink(HmfModelData[dice->unk_16].hmf, dice->unk_1A[0], 0, "tile04_DEF");
    dice->unk_1A[4] = HmfAnimLink(HmfModelData[dice->unk_16].hmf, dice->unk_1A[0], 0, "tile06_DEF");
    dice->unk_1A[5] = HmfAnimLink(HmfModelData[dice->unk_16].hmf, dice->unk_1A[0], 0, "tile10_DEF");
    face = (u8)(rand8() % 10);
    color = rand8() & 3;
    for (i = 0; i < 6; i++) {
        switch (dice->unk_0A) {
            case 0:
            case 1:
                HmfAnimBankSet(dice->unk_1A[i], color);
                break;
        }
        HmfAnimFrameSet(dice->unk_1A[i], face);
    }
    Hu3DModelRemakeStatic(dice->unk_16);
    Hu3DModelVtxBufferCopy(dice->unk_16);
    dice->dice = obj = omAddObj(-0x8000, 1, 1, -1, sMBDDiceBlockMain);
    obj->model[0] = dice->unk_16;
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
    dice->unk40 = 0.0f;
    dice->unk44 = 1.0f;
    mbdDiceMode = 0;
    sound = -1;
    switch (dice->unk_0A) {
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
void sMBDDiceBlockFileCreate(s32 arg0, s32 arg1, s32 arg2, char *arg3[]) {
    UnkDiceRelated *entry = &D_800CDBD0_main[arg0];
    omObjData *dice;
    f32 height;
    s32 i;

    if (entry->unk_16 == -1) {
        if (mbdDiceMode == 1) {
            mbdDiceHeight = 250.0f;
        } else {
            mbdDiceHeight = 25.0f;
        }

        MBDDiceNumberKill(arg0);
        entry->unk_0A = 0;

        entry->unk_16 = Hu3DModelCreate(DataRead(arg1), 0x6A9);
        Hu3DModelCameraSet(entry->unk_16, 1);
        Hu3DModelScaleSet(entry->unk_16, 0.0f, 0.0f, 0.0f);
        Hu3DModelObjAllAttrChange(entry->unk_16, 0x20000, 0x20000);

        if (arg2 != -1) {
            entry->unk_2C = DataRead(arg2);
        } else {
            entry->unk_2C = NULL;
        }

        for (i = 0; i < 6; i++) {
            if (arg3[i] != 0) {
                if (i == 0) {
                    entry->unk_1A[0] = HmfAnimCreate(HmfModelData[entry->unk_16].hmf, entry->unk_2C, 0, arg3[0]);
                } else {
                    entry->unk_1A[1] = HmfAnimLink(HmfModelData[entry->unk_16].hmf, entry->unk_1A[0], 0, arg3[i]);
                }
            } else {
                entry->unk_1A[i] = -1;
            }
        }

        Hu3DModelRemakeStatic(entry->unk_16);
        Hu3DModelVtxBufferCopy(entry->unk_16);

        dice = omAddObj(-0x8000, 1, 1, -1, sMBDDiceBlockMain);
        entry->dice = dice;
        dice->model[0] = entry->unk_16;
        omSetStatBit(dice, 0xA0);
        dice->trans.x = GwPlayer[arg0].player_obj->coords.x;
        dice->trans.y = GwPlayer[arg0].player_obj->coords.y + mbdDiceHeight;
        dice->trans.z = GwPlayer[arg0].player_obj->coords.z;
        dice->rot.y = -90.0f;
        dice->scale.z =
            dice->scale.y =
                dice->scale.x =
                    dice->rot.x =
                        dice->rot.z = 0.0f;
        dice->work[0] = 0;
        dice->work[1] = 0x87;
        dice->work[2] = 0;
        dice->work[3] = arg0;

        entry->unk48 = 1.0f;
        entry->unk40 = 0.0f;
        entry->unk44 = 1.0f;

        HuAudFXPlay(0x10E);
    }
}

// Remove a player's dice block.
void MBDDiceBlockKill(s32 arg0) {
    UnkDiceRelated *entry = &D_800CDBD0_main[arg0];
    s16 id;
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

// Remove every dice block and number.
void MBDDiceKillAll(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        MBDDiceBlockKill(i);
        MBDDiceNumberKill(i);
    }
}

// The player hits the block: roll the number and break the block.
void MBDDiceBlockHit(s32 arg0) {
    UnkDiceRelated *entry;
    s32 count;
    s32 i;

    entry = &D_800CDBD0_main[arg0];

    if (entry->unk_16 != -1) {
        entry->dice->work[0] = 2;

        if (mbdDiceMode != 2) {
            sMBDDiceValDecide(arg0);
        }

        if (mbdDiceMode == 1) {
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
s32 MBDDiceBlockCheck(s32 arg0) {
    if (~D_800CDBD0_main[arg0].unk_16) {
        return 1;
    } else {
        return 0;
    }
}

// Set the rolled number.
void MBDDiceRollValueSet(s32 arg0, s32 arg1) {
    D_800CDBD0_main[arg0].rollValue[D_800CDBD0_main[arg0].rollValueIdx] = arg1;
}

// Decide what the next roll will be.
void MBDDiceRollPredecidedSet(s32 arg0, s32 arg1) {
    D_800CDBD0_main[arg0].predecidedRollValue[D_800CDBD0_main[arg0].rollValueIdx] = arg1;
}

// Get the rolled number.
s32 MBDDiceRollValueGet(s32 arg0) {
    return D_800CDBD0_main[arg0].rollValue[D_800CDBD0_main[arg0].rollValueIdx];
}

typedef struct Name81DiceProc {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 state;
} Name81DiceProc;
extern u8 mbdKakusiStarFlag;
s16 MBDDiceBlockCreate(s32);
void MBDObjJumpStart(Object *, f32, f32);
void MBDPlayerMotionSetCur(s32 arg0, s16 arg1, s32 arg2);
void MBDPlayerMotionShiftCur(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4);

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
                if (((GwPlayer[work->playerNo].stat & 1) || (D_800D5558_main[GwPlayer[work->playerNo].pad] & A_BUTTON)) && !(HmfModelData[D_800CDBD0_main[work->playerNo].unk_16].unk18 & 4) && GWBoardFlagCheck(0x11) == 0 && mbdKakusiStarFlag == 0) {
                    work->state++;
                    MBDPlayerMotionSetCur(work->playerNo, 1, 0);
                    MBDObjJumpStart(GwPlayer[work->playerNo].player_obj, 2.0f, -0.3f);
                    mbCameraBtnF = 0;
                    D_800D51F8_main = 0;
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
    UnkSharedBoard *temp_v0_2 = HuMemMemoryAlloc(proc->heap, sizeof(UnkSharedBoard));

    proc->user_data = temp_v0_2;
    temp_v0_2->playerNo = playerNo;
    temp_v0_2->unk_04 = 0;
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
void MBDDiceRollSfxPause(s32 arg0) {
    UnkDiceRelated *temp_s0 = &D_800CDBD0_main[arg0];

    if (temp_s0->unk28 != -1) {
        HuAudFXStop(temp_s0->unk28);
        temp_s0->unk28 = -1;
    }
    temp_s0->unk2A = 1;
}

// Restart the rolling sound after a pause.
void MBDDiceRollSfxResume(s32 arg0) {
    UnkDiceRelated *temp_s0;

    temp_s0 = &D_800CDBD0_main[arg0];
    if ((temp_s0->unk2A == 1) && (temp_s0->unk_16 != -1)) {
        if ((temp_s0->dice != NULL) && (temp_s0->dice->work[0] != 2) && (mbdDiceMode != 2)) {
            if (temp_s0->unk_0A == 1) {
                temp_s0->unk28 = HuAudFXPlay(0x1D5);
            } else {
                temp_s0->unk28 = HuAudFXPlay(0x100);
            }
        }
    }
    temp_s0->unk2A = 0;
}

// Set the dice mode.
void MBDDiceModeSet(u8 arg0) {
    mbdDiceMode = arg0;
}

//unused
void MBDDiceValIdxSet(s32 arg0, s8 arg1) {
    D_800CDBD0_main[arg0].rollValueIdx = arg1;
}

// Place a number, showing the second digit when it is 10 or more.
void sMBDDiceNumberPosSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    UnkDiceRelated *entry;

    entry = &D_800CDBD0_main[arg0];

    if (entry->rollValue[arg1] >= 10) {
        HuSprAttrReset(entry->sprites[arg1], 1, 0x8000);
        HuSprPosSet(entry->sprites[arg1], 0, arg2 + 10, arg3);
        HuSprPosSet(entry->sprites[arg1], 1, -0x1C, 0);
    } else {
        HuSprAttrSet(entry->sprites[arg1], 1, 0x8000);
        HuSprPosSet(entry->sprites[arg1], 0, arg2, arg3);
    }
}

// Put the dice block back over the player.
void MBDDiceBlockPosReset(s32 player) {
    UnkDiceRelated *dice = &D_800CDBD0_main[player];

    if (dice->dice != NULL) {
        dice->dice->trans.x = GwPlayer[player].player_obj->coords.x;
        dice->dice->trans.y = GwPlayer[player].player_obj->coords.y + mbdDiceHeight;
        dice->dice->trans.z = GwPlayer[player].player_obj->coords.z;
    }
}
