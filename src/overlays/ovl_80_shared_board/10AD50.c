// The item space: Toad or Baby Bowser comes down, the player answers a question and
// is given up to three items.

#include "common.h"
#include "101840.h"
#include "105D50.h"
#include "106A50.h"
#include "F5E80.h"
#include "ECA50.h"
#include "FA250.h"
#include "106640.h"
#include "FFB10.h"

extern Object *mbItemMasuModel;
extern Object *mbItemMasuObj;
extern Object* mbItemMasuGiveModel;

extern s32 mbItemMasuGiveTbl[3];
extern s32 D_80105634_shared_board; //TODO: fake symbol
extern s32 D_80105638_shared_board; //TODO: fake symbol
extern f32 mbItemMasuSpinAngle;
extern s32 mbItemMasuToadF;
extern s32 mbItemMasuParticle;
extern s32 mbItemMasuRareItem;

static void sMBItemMasuToadNone(void);
static void sMBItemMasuToadThree(void);
static void sMBItemMasuToadKeys(void);
static void sMBItemMasuToadRare(void);
static void sMBItemMasuToadTwo(void);
static void sMBItemMasuToadMushrooms(void);
static void sMBItemMasuKoopaOne(void);
static void sMBItemMasuKoopaTwo(void);
static void sMBItemMasuKoopaThree(void);
static void sMBItemMasuKoopaKeys(void);
static void sMBItemMasuKoopaWarp(void);
static void sMBItemMasuKoopaNone(void);


// item ids
s32 mbItemMasuItemTbl[] = {
    ITEM_MUSHROOM, ITEM_SKELETON_KEY, ITEM_BOO_REPELLENT,
    ITEM_DUEL_GLOVE, ITEM_WARP_BLOCK, ITEM_GOLDEN_MUSHROOM,
    ITEM_MAGIC_LAMP, ITEM_CELLULAR_SHOPPER
};

// rare item ids?
s32 mbItemMasuRareTbl[] = {
    ITEM_KOOPA_KARD, ITEM_BARTER_BOX, ITEM_LUCKY_CHARM,
    ITEM_WACKY_WATCH
};

s32 mbItemMasuKoopaTbl[] = {
    ITEM_SKELETON_KEY, ITEM_PLUNDER_CHEST, ITEM_BOWSER_PHONE,
    ITEM_WARP_BLOCK, ITEM_BOO_BELL, ITEM_BOWSER_SUIT,
    ITEM_POISON_MUSHROOM, ITEM_REVERSE_MUSHROOM, ITEM_LUCKY_LAMP
};

f32 mbItemMasuPosTbl[][2] = {
    { 88.0f, 44.0f }, { 245.0f, 44.0f }, { 88.0f, 220.0f }, { 245.0f, 220.0f }
};

s32 D_80101A94_shared_board[] = {
    [ITEM_MUSHROOM] 0,
    [ITEM_SKELETON_KEY] 0,
    [ITEM_POISON_MUSHROOM] 0,
    [ITEM_REVERSE_MUSHROOM] 0,
    [ITEM_CELLULAR_SHOPPER] 0,
    [ITEM_WARP_BLOCK] 0,
    [ITEM_PLUNDER_CHEST] 0,
    [ITEM_BOWSER_PHONE] 0,
    [ITEM_DUEL_GLOVE] 0,
    [ITEM_LUCKY_LAMP] 0,
    [ITEM_GOLDEN_MUSHROOM] 0,
    [ITEM_BOO_BELL] 0,
    [ITEM_BOO_REPELLENT] 0,
    [ITEM_BOWSER_SUIT] 0,
    [ITEM_MAGIC_LAMP] 0,
    [ITEM_KOOPA_KARD] 0x00003C0E,
    [ITEM_BARTER_BOX] 0x00003C10,
    [ITEM_LUCKY_CHARM] 0x00003C11,
    [ITEM_WACKY_WATCH] 0x00003C0F
};

void (*D_80101AE0_shared_board[])(void) = {
    sMBItemMasuToadNone,
    sMBItemMasuToadThree,
    sMBItemMasuToadKeys,
    sMBItemMasuToadRare,
    sMBItemMasuToadTwo,
    sMBItemMasuToadMushrooms
};

void (*D_80101AF8_shared_board[])(void) = {
    sMBItemMasuKoopaOne,
    sMBItemMasuKoopaTwo,
    sMBItemMasuKoopaThree,
    sMBItemMasuKoopaKeys,
    sMBItemMasuKoopaWarp,
    sMBItemMasuKoopaNone
};

s32 mbItemMasuToadMesTbl[] = {
    0x00003C03, 0x00003C04, 0x00003C05, 0x00003C06, 0x00003C07
};

s32 mbItemMasuKoopaMesTbl[] = {
    0x00003C15, 0x00003C16, 0x00003C17,
    0x00003C18, 0x00003C19, 0x00003C1A
};

// Object: bob the two models of the item space's host up and down during the visit.
static void sMBItemMasuFloatMain(omObjData *obj) {
    mbItemMasuModel->coords.y = -sindf(obj->rot.x) * 3.0f;
    mbItemMasuObj->coords.y = -sindf(obj->rot.x) * 3.0f;
    obj->rot.x += 3.0f;
}

// Object: spin the model of the item being handed over.
static void sMBItemMasuSpinMain(omObjData *obj) {
    mbItemMasuSpinAngle += 20.0f;
    if (mbItemMasuSpinAngle >= 360.0f) {
        mbItemMasuSpinAngle -= 360.0f;
    }

    HuMtxRotZF(&HmfModelData[mbItemMasuGiveModel->omObj1->model[0]].mtx, mbItemMasuSpinAngle);
}

// Let the player (or the computer) pick an entry of the open choice window. enableTbl
// has one byte for each entry (NULL allows all); the computer moves comSteps - 1 entries
// down and then presses A.
static s32 sMBItemMasuChoiceExec(s32 enableTbl, s32 noCancelF, s32 comSteps, s32 choiceNum) {
    s16 comInput[MB_MAX_PLAYERS];
    u8 padBit[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 i;
    s32 j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comInput[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBit[GwPlayer[i].pad]);
                comInput[GwPlayer[i].pad] = -1;
            }

        } else {
            comInput[GwPlayer[i].pad] = 0;
        }
    }

    if (comSteps != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comSteps != 0; j++) {
            if (--comSteps == 0) {
                comInput[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(comInput[0], comInput[1], comInput[2], comInput[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(comInput[0], comInput[1], comInput[2], comInput[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(comInput[0], comInput[1], comInput[2], comInput[3]);
    }
    for (i = 0; i < choiceNum; i++) {
        if ((enableTbl != 0) && ((u8 *)enableTbl)[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;

    while (1) {
        i = HuWinChoiceWait(mbDlgWinId, i, noCancelF);
        if (noCancelF != 0) {
            if ((enableTbl == 0) || ((((u8 *)enableTbl)[i] != 0))) {
                return i;
            }
        } else if (i == -1) {
            return -1;
        } else {
            if ((enableTbl == 0) || ((((u8 *)enableTbl)[i] != 0))) {
                return i;
            }
        }
    }
}

// Fill the give list with random items, no two the same in a row.
void sMBItemMasuItemPick(void) {
    s32 prev;
    s32 i;
    s32 *slot;

    prev = -1;
    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        slot = &mbItemMasuGiveTbl[i];
        while (1) {
            *slot = mbItemMasuItemTbl[MBRand(ARRAY_COUNT(mbItemMasuItemTbl))];
            if (*slot != prev) {
                prev = *slot;
                break;
            }
        }
    }
}

#ifdef NON_MATCHING
// more readable version of the function as the matching version is very jank
// Pick one rare item. The Wacky Watch is only handed out once.
void sMBItemMasuRarePick(void) {
    s32 *temp2 = mbItemMasuRareTbl;
    s32 itemID;

    while (1) {
        itemID = temp2[MBRand(ARRAY_COUNT(mbItemMasuRareTbl))];
        mbItemMasuGiveTbl[0] = itemID;

        if (itemID == ITEM_WACKY_WATCH && GwSystem.unk_52 == WATCH_AVAILABLE) {
            GwSystem.unk_52 = 1;
            break;
        }

        if (itemID != ITEM_WACKY_WATCH) {
            break;
        }
    }

    D_80105634_shared_board = -1;
    mbItemMasuRareItem = itemID;
}
#else
// TODO: cleanup this jank function
void sMBItemMasuRarePick(void) {
    s32 itemID;
    
    while (1) {
        itemID = mbItemMasuGiveTbl[0] = mbItemMasuRareTbl[MBRand(ARRAY_COUNT(mbItemMasuRareTbl))];
        if (itemID != ITEM_WACKY_WATCH) {
            break;
        }

        //is wacky watch to get here
        if (GwSystem.wackyWatchUsedState == WATCH_AVAILABLE) {
            if (itemID == ITEM_WACKY_WATCH) {
                GwSystem.wackyWatchUsedState = WATCH_ISSUED;
            }
            break;
        }
        if (itemID != ITEM_WACKY_WATCH) {
            GwSystem.wackyWatchUsedState = WATCH_ISSUED;
        }
    }

    D_80105634_shared_board = -1;
    mbItemMasuRareItem = itemID;
}
#endif

// Fill the give list from Baby Bowser's items.
void sMBItemMasuKoopaPick(void) {
    s32 prev;
    s32 i;
    s32 *slot;

    prev = -1;
    for (i = 0; i < ARRAY_COUNT(GwPlayer->itemNo); i++) {
        slot = &mbItemMasuGiveTbl[i];
        while (1) {
            *slot = mbItemMasuKoopaTbl[MBRand(ARRAY_COUNT(mbItemMasuKoopaTbl))];
            if (*slot != prev) {
                prev = *slot;
                break;
            }
        }
    }
}

// Show each item in the give list flying to the player's box and put it in an empty slot.
void sMBItemMasuItemGive(s32 rareF) {
    f32 screenPos[2];
    GW_PLAYER *player;
    MBSprSet *sprite;
    f32 scale;
    f32 maxScale;
    omObjData *obj;
    s32 playerNo;
    s32 itemId;
    s32 giveNo;
    void *data;
    s32 i;

    player = MBPlayerGet(CUR_PLAYER);
    playerNo = MBPlayerTurnGet();
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);

    giveNo = 0;
    if (rareF == 0) {
        maxScale = 5.0f;
    } else {
        maxScale = 10.0f;
    }

    while ((MBItemFindEmpty(playerNo) != ITEM_NONE) && (mbItemMasuGiveTbl[giveNo] != -1)) {
        if (mbItemMasuToadF != 0) {
            mbItemMasuGiveModel = MBModelCreate(0x22, NULL);
        } else {
            mbItemMasuGiveModel = MBModelFileCreate(0xB0036, -1, 1.0f, 0, 0);
        }
        Hu3DModelAttrChange(mbItemMasuGiveModel->omObj1->model[0], 0x180, 0);
        Hu3DModelTaskModeSet(mbItemMasuGiveModel->omObj1->model[0], 0x1800);
        Hu3DModelRemakeStatic(mbItemMasuGiveModel->omObj1->model[0]);
        HuVecCopy3F(&mbItemMasuGiveModel->coords, &player->player_obj->coords);
        mbItemMasuGiveModel->coords.y += 25.0f;
        MBCamera3Dto2D(&mbItemMasuGiveModel->coords, screenPos);
        HuAudFXPlay(0x143);
        mbItemMasuSpinAngle = 0;

        obj = omAddObj(0x1F4, 0, 0, -1, sMBItemMasuSpinMain);
        for (scale = 1.0f; scale < maxScale; scale += 0.5) {
            HuVecCopyXYZ(&mbItemMasuGiveModel->scale, scale, scale, scale);
            HuPrcVSleep();
        }

        scale = scale - 0.5f;

        HuAudFXPlay(0x11C);
        itemId = mbItemMasuGiveTbl[giveNo++];
        sprite = MBSprSetCreate(1, 0);
        data = DataRead(mbItemSprFileTbl[itemId]);
        sprite->model[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(sprite->spriteGroup, 0, sprite->model[0], 0);
        HuSprAttrReset(sprite->spriteGroup, 0, 0xFFFF);
        HuSprAttrSet(sprite->spriteGroup, 0, 0x1000);
        HuSprPriSet(sprite->spriteGroup, 0, 0x1000U);
        HuSprPosSet(sprite->spriteGroup, 0, screenPos[0], screenPos[1]);

        for (i = 0; i < 15; i++) {
            HuSprAlphaSet(sprite->spriteGroup, 0, ((i * 16) + i));
            HuPrcVSleep();
        }

        HuSprAlphaSet(sprite->spriteGroup, 0, 0xFF);

        if (rareF == 1) {
            MBDlgWinInsertCreateY(-1, 0x3C0D, D_80101A94_shared_board[mbItemMasuRareItem], 0, 0, 0, 0, 0x8C);
            MBDlgWinClose();
            MBDlgWinKill();
        }
        for (i = 0; i < 70; i += 5) {
            // this sure is a line of code
            HuSprPosSet(sprite->spriteGroup, 0, (((sindf(i) * (mbItemMasuPosTbl[playerNo][0] - screenPos[0])) + screenPos[0])), ((screenPos[1] - (sindf((i + 0x5A)) * (mbItemMasuPosTbl[playerNo][1] - screenPos[1]))) + (mbItemMasuPosTbl[playerNo][1] - screenPos[1])));
            HuSprAlphaSet(sprite->spriteGroup, 0, (256.0 - (i * 1.5)));
            HuSprScaleSet(sprite->spriteGroup, 0, (1.0f - (i / 200.0f)), (1.0f - (i / 200.0f)));
            HuPrcVSleep();
        }

        MBSprSetKill(sprite);
        GwPlayer[playerNo].itemNo[MBItemFindEmpty(playerNo)] = itemId;
        MBStatusItemSprKill(playerNo);

        for (; scale >= 1.0f; scale -= 0.5) {
            HuVecCopyXYZ(&mbItemMasuGiveModel->scale, scale, scale, scale);
            HuPrcVSleep();
        }

        omDelObj(obj);
        MBModelKill(mbItemMasuGiveModel);
    }

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
}

// probably a file split here
static void sMBItemMasuToadNone(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C08);
}

// Toad's result: give three random items.
static void sMBItemMasuToadThree(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C09);
    sMBItemMasuItemPick();
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_TOAD, 0x3C0A);
}

// Toad gives all skeleton keys
static void sMBItemMasuToadKeys(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C0B);
    mbItemMasuGiveTbl[0] =
        mbItemMasuGiveTbl[1] =
            mbItemMasuGiveTbl[2] = ITEM_SKELETON_KEY;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_TOAD, 0x3C0A);
}

// Toad's result: give one rare item.
static void sMBItemMasuToadRare(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C0C);
    sMBItemMasuRarePick();
    sMBItemMasuItemGive(1);
    MBDlgWinExec(CHAR_TOAD, 0x3C0A);
}

// Toad's result: give two random items.
static void sMBItemMasuToadTwo(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C12);
    sMBItemMasuItemPick();
    D_80105638_shared_board = -1;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_TOAD, 0x3C0A);
}

// Toad's result: give three mushrooms.
static void sMBItemMasuToadMushrooms(void) {
    MBDlgWinExec(CHAR_TOAD, 0x3C13);
    mbItemMasuGiveTbl[0] =
        mbItemMasuGiveTbl[1] =
            mbItemMasuGiveTbl[2] = ITEM_MUSHROOM;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_TOAD, 0x3C0A);
}

// Baby Bowser's result: give one item.
static void sMBItemMasuKoopaOne(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1C);
    sMBItemMasuKoopaPick();
    D_80105634_shared_board = -1;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1D);
}

// Baby Bowser's result: give two items.
static void sMBItemMasuKoopaTwo(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1E);
    sMBItemMasuKoopaPick();
    D_80105638_shared_board = -1;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1D);
}

// Baby Bowser's result: give three items.
static void sMBItemMasuKoopaThree(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1F);
    sMBItemMasuKoopaPick();
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1D);
}

// Baby bowser gives all skeleton keys
static void sMBItemMasuKoopaKeys(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C20);
    mbItemMasuGiveTbl[0] =
        mbItemMasuGiveTbl[1] =
            mbItemMasuGiveTbl[2] = ITEM_SKELETON_KEY;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1D);
}

// Baby bowser gives warp blocks from item space
static void sMBItemMasuKoopaWarp(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C21);
    mbItemMasuGiveTbl[0] =
        mbItemMasuGiveTbl[1] =
            mbItemMasuGiveTbl[2] = ITEM_WARP_BLOCK;
    sMBItemMasuItemGive(0);
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1D);
}

// Baby Bowser's result: only a message, no item.
static void sMBItemMasuKoopaNone(void) {
    MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C1B);
}

// Run the whole visit: fly in, ask the question, pick a result by chance according
// to the answer, hand it out and fly away.
static void sMBItemMasuProc(void) {
    GW_PLAYER *player;
    f32 range;
    omObjData *floatObj;
    s32 choice;
    s32 roll;
    s32 result;
    s32 comSteps;
    void (*dispatch_func)();

    player = MBPlayerGet(CUR_PLAYER);

    if (mbItemMasuToadF != 0) {
        mbItemMasuModel = MBModelCreate(9, NULL);
        mbItemMasuObj = MBModelFileCreate(0x1301C8, -1, 1.0f, 0, 0);
        mbItemMasuParticle = HuParticleEmitterCreate(0xB0004, 0xAA9);
        HuAudFXPlay(0x119);
    } else {
        mbItemMasuModel = MBModelCreate(0x39, NULL);
        mbItemMasuObj = MBModelFileCreate(0x130203, -1, 1.0f, 0, 0);
        mbItemMasuParticle = HuParticleEmitterCreate(0xB0005, 0xAA9);
        HuAudFXPlay(0x11A);
    }

    Hu3DModelCameraSet(mbItemMasuParticle, 1);
    HuParticleEmitterParamSet(mbItemMasuParticle, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(mbItemMasuParticle, 15.0f);
    MBModelTempAllocFree(mbItemMasuModel);
    mbItemMasuModel->flags |= 1;
    MBModelTempAllocFree(mbItemMasuObj);
    HuVecCopy3F(&mbItemMasuModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbItemMasuObj->coords, &player->player_obj->coords);

    mbItemMasuModel->velocity.x = 120.0f;
    mbItemMasuObj->velocity.x = 120.0f;

    while (mbItemMasuModel->velocity.x > 50.0f) {
        HuParticleEmitterPosSet(mbItemMasuParticle, mbItemMasuModel->coords.x, mbItemMasuModel->velocity.x - 10.0f, mbItemMasuModel->coords.z);
        HuPrcVSleep();
        mbItemMasuModel->velocity.x -= 2.0f;
        mbItemMasuObj->velocity.x -= 2.0f;
    }

    floatObj = omAddObj(0x1F4, 0, 0, -1, sMBItemMasuFloatMain);
    floatObj->rot.x = 180.0f;
    comSteps = 0;

    if (mbItemMasuToadF != 0) {
        HuAudFXPlay(0x298);
        MBDlgWinExec(CHAR_TOAD, 0x3C02);
        MBDlgWinCreate(CHAR_TOAD, mbItemMasuToadMesTbl[MBRand(ARRAY_COUNT(mbItemMasuToadMesTbl))]);
        if (player->stat & PLAYER_IS_CPU) {
            range = 3.0f;
            comSteps = MBRand(range) + 1;
        }
    } else {
        HuAudFXPlay(0x2A0);
        MBDlgWinExec(CHAR_BABY_BOWSER, 0x3C14);
        MBDlgWinCreate(CHAR_BABY_BOWSER, mbItemMasuKoopaMesTbl[MBRand(ARRAY_COUNT(mbItemMasuKoopaMesTbl))]);
        if (player->stat & PLAYER_IS_CPU) {
            range = 2.0f;
            comSteps = MBRand(range) + 1;
        }
    }

    choice = sMBItemMasuChoiceExec(0, 1, comSteps, -1);
    MBDlgWinClose();
    MBDlgWinKill();
    roll = MBRand(10.0f);
    if (mbItemMasuToadF != 0) {
        switch (choice) {
            case 0:
                if (roll < 4) {
                    result = 0;
                } else if (roll < 8) {
                    result = 1;
                } else {
                    result = 2;
                }
                break;

            case 1:
                if (roll < 2) {
                    result = 3;
                } else if (roll >= 8) {
                    result = 1;
                } else {
                    if (MBItemFindEmpty(MBPlayerTurnGet()) == 2) {
                        result = 1;
                    } else {
                        result = 4;
                    }
                }
                break;

            case 2:
            default:
                if (roll < 3) {
                    result = 3;
                } else if (roll < 7) {
                    result = 1;
                } else if (roll < 9) {
                    result = 5;
                } else {
                    result = 2;
                }
                break;
        }

        dispatch_func = D_80101AE0_shared_board[result];
    } else {
        if (choice == 0) {
            if (roll < 2) {
                result = 0;
            } else if (roll < 6) {
                if (MBItemFindEmpty(MBPlayerTurnGet()) == 2) {
                    result = 2;
                } else {
                    result = 1;
                }
            } else if (roll < 8) {
                result = 2;
            } else if (roll < 9) {
                result = 3;
            } else {
                result = 4;
            }
        } else {
            if (roll < 2) {
                result = 5;
            } else if (roll < 6) {
                result = 2;
            } else if (roll < 8) {
                result = 3;
            } else {
                result = 4;
            }
        }

        dispatch_func = D_80101AF8_shared_board[result];
    }

    dispatch_func();
    omDelObj(floatObj);

    while (mbItemMasuModel->velocity.x < 120.0f) {
        HuParticleEmitterPosSet(mbItemMasuParticle, mbItemMasuModel->coords.x, mbItemMasuModel->velocity.x - 10.0f, mbItemMasuModel->coords.z);
        HuPrcVSleep();
        mbItemMasuModel->velocity.x += 4.0f;
        mbItemMasuObj->velocity.x += 4.0f;
    }

    HuParticleEmitterKill(mbItemMasuParticle);
    MBModelKill(mbItemMasuModel);
    MBModelKill(mbItemMasuObj);
}

// Run Toad's item space visit. Called by the main turn loop.
void MBItemMasuToadExec(void) {
    mbItemMasuToadF = 1;
    sMBItemMasuProc();
}

// Run Baby Bowser's item space visit. Called by the main turn loop.
void MBItemMasuKoopaExec(void) {
    mbItemMasuToadF = 0;
    sMBItemMasuProc();
}
