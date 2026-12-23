#include "common.h"
#include "F5E80.h"
#include "105D50.h"
#include "106A50.h"
#include "F2910.h"
#include "ECA50.h"
#include "101840.h"
#include "106640.h"
#include "F5B90.h"
#include "1006F0.h"
#include "FA250.h"
#include "10C230.h"

// Message window input, jumping and face animation for models, player ranking, and the
// pause menu.

typedef struct UnkPauseMesWork {
    /* 0x00 */ s32 *mes;
    /* 0x04 */ u16 winId;
} UnkPauseMesWork;

extern s16 D_80105564_shared_board;
extern s16 D_801015FC_shared_board[];
extern s16 D_80101604_shared_board[];
extern s16 D_80105560_shared_board[];
extern s32 D_80101514_shared_board[];
extern s32 D_800A12C0_main;
extern s32 D_800A12C4_main;
extern s16 D_801014EA_shared_board;
extern s32 D_801014EC_shared_board;
extern s16 D_8010555A_shared_board;
extern s16 D_8010555E_shared_board;
extern UnkMBGuideData* D_80105550_shared_board;
extern s32 D_80105558_shared_board;
extern s32 D_8010555C_shared_board;
extern s32 D_80101560_shared_board[];
extern s32 D_80101568_shared_board[];
extern s32 D_80101570_shared_board[];
extern s32 D_8010157C_shared_board[];
extern s32 D_80101588_shared_board[];
extern s32 D_80101594_shared_board;
extern s32 D_80101598_shared_board;
extern s8 D_801015EC_shared_board[8];
extern s8 D_801015F4_shared_board[8];
extern s16 D_801015FC_shared_board[4];
extern s16 D_80101604_shared_board[4];
extern s16 D_8010160C_shared_board[4][4];
extern s32 D_801015A8_shared_board[];
extern s32 D_801015C8_shared_board[];
extern s32 D_80101520_shared_board[];
extern s32 D_80101540_shared_board[];
extern s32 D_8010159C_shared_board;
extern s16 D_80105556_shared_board;
extern s32 D_801015A0_shared_board;
extern s16 D_801014E8_shared_board;
extern u16 D_800D5558_main[];
extern s32 D_801014F0_shared_board;
extern u8 D_801014F4_shared_board[][3];
extern s32 D_801014D0_shared_board[];
extern s32 D_80101504_shared_board[];
extern s8 D_800A176D_main;
extern s16 D_800C9930_main;
extern s16 D_800D10F2_main;
extern s16 D_80105554_shared_board;
extern UnkBoard D_80105718_shared_board[16];
extern u8 D_801014C0_shared_board[];

u8 HuSprAnimDataLoad(s32); //TODO: mismatches signature in 276470.c in vine with me
static void sMBWinComWaitNextSet(s32 frames);
static void sMBWinInputExec(s32, s32, s32);
static void sMBWinPairInputExec(s32 winId, s32 playerNo1, s32 playerNo2, s32 textF);
static void sMBWinAnyInputExec(s32 winId, s32 textF);

// Set how long the computer player looks at a message.
void MBWinComWaitSet(s32 frames) {
    D_800A12C4_main = frames;
    sMBWinComWaitNextSet(frames);
}

s32 MBWinComWaitGet(void) {
    return D_800A12C4_main;
}

static void sMBWinComWaitNextSet(s32 frames) {
    D_800A12C0_main = frames;
}

void MBWinInputWait(s32 winId, s32 playerNo) {
    sMBWinInputExec(winId, playerNo, 0);
}

void MBWinInputTextWait(s32 winId, s32 playerNo) {
    sMBWinInputExec(winId, playerNo, 1);
}

// Let one player (or the computer) answer a window. With textF set, also stop
// waiting once the window has flag 0x200.
static void sMBWinInputExec(s32 winId, s32 playerNo, s32 textF) {
    s16 padInput[MB_MAX_PLAYERS];
    s32 hasCom = 0;
    u8 padBit[MB_MAX_PLAYERS] = {1, 2, 4, 8};
    s32 i;

    hasCom = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == playerNo) {
            if (GwPlayer[i].stat & 1) {
                hasCom = 1;
                padInput[GwPlayer[i].pad] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBit[GwPlayer[i].pad]);
                padInput[GwPlayer[i].pad] = -1;
            }
        } else {
            padInput[GwPlayer[i].pad] = 0;
        }
    }

    if (hasCom != 0) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
    } else {
        HuWinComKeyGet(padInput[0], padInput[1], padInput[2], padInput[3]);
    }

    if (textF == 0) {
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
            HuPrcVSleep();
        }
        D_800CC69C_main[winId].unk20 = 7;
    }
    HuWinComKeyReset();
}

void MBWinPairInputWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBWinPairInputExec(winId, playerNo1, playerNo2, 0);
}

void MBWinPairInputTextWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBWinPairInputExec(winId, playerNo1, playerNo2, 1);
}

// The same for either of two players.
static void sMBWinPairInputExec(s32 winId, s32 playerNo1, s32 playerNo2, s32 textF) {
    s16 padInput[MB_MAX_PLAYERS];
    u8 padBit[MB_MAX_PLAYERS] = {1, 2, 4, 8};
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i == playerNo1) || (i == playerNo2)) {
            if (GwPlayer[i].stat & 1) {
                padInput[GwPlayer[i].pad] = -0x8000;
            } else {
                mask |= padBit[GwPlayer[i].pad];
                padInput[GwPlayer[i].pad] = -1;
            }
        } else {
            padInput[GwPlayer[i].pad] = 0;
        }
    }

    if (mask) {
        HuWinPadMaskSet(winId, mask);
        HuWinComKeyGet(padInput[0], padInput[1], padInput[2], padInput[3]);
    } else {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        HuWinComKeyWait(padInput[0], padInput[1], padInput[2], padInput[3], D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
    }

    if (textF == 0) {
        while (HuWinStatGet(winId) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
            HuPrcVSleep();
        }
        D_800CC69C_main[winId].unk20 = 7;
    }
    HuWinComKeyReset();
}

void MBWinAnyInputWait(s32 winId) {
    sMBWinAnyInputExec(winId, 0);
}

void MBWinAnyInputTextWait(s32 winId) {
    sMBWinAnyInputExec(winId, 1);
}

// The same for any human player.
static void sMBWinAnyInputExec(s32 winId, s32 textF) {
    s16 padInput[MB_MAX_PLAYERS];
    u8 padBit[MB_MAX_PLAYERS] = {1, 2, 4, 8};
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }

    if (i == 4) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
        if (textF == 0) {
            while (HuWinStatGet(winId) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
                HuPrcVSleep();
            }
            D_800CC69C_main[winId].unk20 = 7;
        }
    } else {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (GwPlayer[i].stat & 1) {
                padInput[GwPlayer[i].pad] = 0;
            } else {
                mask |= padBit[GwPlayer[i].pad];
                padInput[GwPlayer[i].pad] = -1;
            }
        }
        HuWinPadMaskSet(winId, mask);
        HuWinComKeyGet(padInput[0], padInput[1], padInput[2], padInput[3]);
        if (textF == 0) {
            while (HuWinStatGet(winId) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(winId) != 0) && !(HuWinAttrGet(winId) & 0x200)) {
                HuPrcVSleep();
            }
            D_800CC69C_main[winId].unk20 = 7;
        }
    }
    HuWinComKeyReset();
}

const u8 pad[4] = {0, 0, 0, 0};

// Wait until a window is dismissed on any controller.
void MBWinAllPadInputWait(s32 winId) {
    HuWinPadMaskSet(winId, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    while ((HuWinStatGet(winId)) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Start a jump with the given speed and gravity.
void MBModelJumpSet(Object* object, f32 speed, f32 gravity) {
    object->velocity.y = speed;
    object->velocity.z = gravity;
}

// 1 while the jump is going on.
s32 MBModelJumpCheck(Object* object) {
    if (object->velocity.z == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

// Wait for the jump to end.
void MBModelJumpWait(Object* object) {
    while (MBModelJumpCheck(object) != 0) {
        HuPrcVSleep();
    }
}

//unused
void MBMotionEndShiftInit(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105718_shared_board); i++) {
        D_80105718_shared_board[i].unk_04 = NULL;
        D_80105718_shared_board[i].unk_08 = NULL;
    }
}

//unused
void MBMotionEndShiftClose(void) {
    UnkBoard* slot;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(D_80105718_shared_board); i++) {
        slot = &D_80105718_shared_board[i];
        if (slot->unk_08 != NULL) {
            omDelObj(slot->unk_08);
            slot->unk_08 = NULL;
        }
    }
}

// When the current motion ends, blend to the stored next motion.
static void sMBMotionEndShiftMain(omObjData *obj) {
    UnkBoard *slot;

    slot = &D_80105718_shared_board[obj->work[0]];
    if (HmfModelData[slot->unk_04->omObj1->model[0]].unk40 ==
        D_800CCF58_main[HmfModelData[slot->unk_04->omObj1->model[0]].unk02].unk02) {
        MBMotionShiftSet(slot->unk_04, slot->unk_00, 0, 0xA, slot->unk_02);
        slot->unk_04 = NULL;
        slot->unk_08 = NULL;
        omDelObj(obj);
    }
}

// Queue a motion to blend into when the current one ends. Returns the slot, or -1.
u32 MBMotionEndShiftSet(Object *object, s16 motionNo, s16 attr) {
    omObjData *obj;
    UnkBoard *slot;
    s32 i;
    s32 slotNo;

    for (i = 0; i < ARRAY_COUNT(D_80105718_shared_board); i++) {
        slot = &D_80105718_shared_board[i];
        if (slot->unk_08 == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(D_80105718_shared_board)) {
        obj = omAddObj(0x2000, 0, 0, -1, sMBMotionEndShiftMain);
        slot->unk_08 = obj;
        obj->work[0] = i;
        slot->unk_04 = object;
        slot->unk_00 = motionNo;
        slot->unk_02 = attr;
        slotNo = i;
    } else {
        slotNo = -1;
    }
    return slotNo;
}

//unused
void MBMotionShiftSetQuick(Object *object, s16 motionNo, s32 attr) {
    MBMotionShiftSet(object, motionNo, 0, 0xA, attr);
}

// Wait for a model's motion to reach its end.
void MBModelMotionWait(Object *object) {
    while (!(MBMotionCheck(object) & 1)) {
        HuPrcVSleep();
    }
}

// Rank by stars then coins; 0 is first place.
s32 BoardPlayerRankCalc(s32 playerNo) {
    s32 rank;
    s32 i;
    s32 score[4];

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        score[i] = MBPlayerScoreGet(i);
    }

    for (rank = 0, i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i != playerNo) && (score[playerNo] < score[i])) {
            rank++;
        }
    }
    return rank;
}

// The same rank, counting the bonus stars when board flag 0xF is set.
s32 MBPlayerStealRankGet(s32 playerNo) {
    s32 max;
    s32 rank;
    s32 i;
    s32 score[MB_MAX_PLAYERS];

    if (GWBoardFlagCheck(0xF) == 0) {
        return BoardPlayerRankCalc(playerNo);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        score[i] = MBPlayerScoreGet(i);
    }

    // calc what the highest mg coin total is
    for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
        if (max < GwPlayer[i].gamePrize) {
            max = GwPlayer[i].gamePrize;
        }
    }

    // award players 1000 points (a star) for having the highest mg coin total
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].gamePrize == max) {
            score[i] += 1000;
        }
    }

    // calc what the highest amount of coins collected was
    for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
        if (max < GwPlayer[i].coinPrize) {
            max = GwPlayer[i].coinPrize;
        }
    }

    // award players 1000 points (a star) for having the highest amount of coins
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].coinPrize == max) {
            score[i] += 1000;
        }
    }

    // calc what the highest amount of happening spaces landed on was
    for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
        if (max < GwPlayer[i].stats.prize.hatenaPrize) {
            max = GwPlayer[i].stats.prize.hatenaPrize;
        }
    }

    // award players 1000 points (a star) for landing on the most happening spaces
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (GwPlayer[i].stats.prize.hatenaPrize == max) {
            score[i] += 1000;
        }
    }

    for (i = 0, rank = 0; i < MB_MAX_PLAYERS; i++) {
        if (i != playerNo) {
            rank += score[playerNo] < score[i];
        }
    }

    return rank;
}

// Stars and coins as one number.
s32 MBPlayerScoreGet(s32 playerNo) {
    return GwPlayer[playerNo].star * 1000 + GwPlayer[playerNo].coin;
}

//unused
// Final score, including the bonus stars when board flag 0xF is set.
s32 MBPlayerResultScoreGet(s32 playerNo) {
    s32 max;
    s32 i;
    s32 total;

    total = (GwPlayer[playerNo].star * 1000) + GwPlayer[playerNo].coin;

    if (GWBoardFlagCheck(0xF) != 0) {
        // calc what the highest mg coin total is
        for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
            if (max < GwPlayer[i].gamePrize) {
                max = GwPlayer[i].gamePrize;
            }
        }

        if (GwPlayer[playerNo].gamePrize == max) {
            total += 1000;
        }

        // calc what the highest amount of coins collected was
        for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
            if (max < GwPlayer[i].coinPrize) {
                max = GwPlayer[i].coinPrize;
            }
        }

        if (GwPlayer[playerNo].coinPrize == max) {
            total += 1000;
        }

        for (i = 0, max = -100000; i < MB_MAX_PLAYERS; i++) {
            if (max < GwPlayer[i].stats.prize.hatenaPrize) {
                max = GwPlayer[i].stats.prize.hatenaPrize;
            }
        }

        if (GwPlayer[playerNo].stats.prize.hatenaPrize == max) {
            total += 1000;
        }
    }
    return total;
}

//unused
// Wait for a human to press A or B (half a second if all are computers).
void MBPlayerButtonWait(void) {
    s32 i;

    HuPrcSleep(2);
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }

    if (i == MB_MAX_PLAYERS) {
        HuPrcSleep(30);
        return;
    }

    while (1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (!(GwPlayer[i].stat & 1) &&
                (D_800D5558_main[GwPlayer[i].pad] & (A_BUTTON | B_BUTTON))) {
                break;
            }
        }

        if (i == MB_MAX_PLAYERS) {
            HuPrcVSleep();
        } else {
            break;
        }
    }
}

// Random number from 0 to one less than num.
s32 MBRand(f32 num) { // 800EFE20 in duel mode,
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by num
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * num;

    return scaledRandom;
}

// is there some kind of macro at play here? the cast to u8 is weird because `work` used to be u8[] in mp1/mp2
void MBGuideFaceCreate(Object *object, s16 variant, s16 chr, s32 dataNum) {
    object->omObj1->work[0] = (u8)HuCharTexAnimLoad(object->omObj1->model[0], variant, chr, dataNum);
    object->omObj1->work[1] = (u8)variant;
    object->omObj1->work[2] = (u8)chr;
}

// Empty.
void func_800EF068_shared_board(void) {
}

void MBGuideFaceSet(Object* object, s32 dataNum) {
    HuAnimDataRelease(object->omObj1->work[0]);
    object->omObj1->work[0] = HuSprAnimDataLoad(dataNum);
    HuCharTexAnimStart(object->omObj1->model[0], object->omObj1->work[1], object->omObj1->work[2], object->omObj1->work[0]);
}

// Pick a player index at random, weighted by rank.
s32 func_800EF0D8_shared_board(s32 notCurrentF) {
    s32 randVal;
    s32 count;
    s32 rankOrder[MB_MAX_PLAYERS];
    s32 i, j;

    for (i = 0, count = 0; i < MB_MAX_PLAYERS; i++) {
        for (j = 0; j < MB_MAX_PLAYERS; j++) {
            if (BoardPlayerRankCalc(j) == i) {
                rankOrder[count++] = j;
            }
        }
    }

    while (1) {
        randVal = MBRand(100.0f);
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            if (D_801014C0_shared_board[i] < randVal) {
                continue;
            } else {
                break;
            }
        }

        if (notCurrentF != 0 && rankOrder[i] == GwSystem.current_player_index) {
            continue;
        } else {
            break;
        }
    }

    // for some reason this requires reassigning i
    i = rankOrder[i];
    if (i >= MB_MAX_PLAYERS) {
        i = GwSystem.current_player_index + 1;
        i = (i < MB_MAX_PLAYERS) ? i : 0;
    }

    return i;
}

s32 MBPauseMesNumGet(s32 mesNo) {
    return mesNo;
}

static void sMBPauseNumSprSet(UnkBoard8* sprite, s16 memberNo, s16 num, s16 x, u16 y) {
    u8 digit;
    void* data;
    s32 i;

    data = DataRead(0x13008A);
    sprintf(D_800D5218_main, "%2d", num);
    
    for (i = 0; i < 2; i++) {
        digit = D_800D5218_main[i];
        sprite->model[memberNo] = HuSprResRead(data);
        if (digit != 0x20) {
            HuSprResSet(sprite->spriteGroup, memberNo, sprite->model[memberNo], digit - 0x30);
        } else {
            HuSprResSet(sprite->spriteGroup, memberNo, sprite->model[memberNo], 0xA);
        }
        
        HuSprPriSet(sprite->spriteGroup, memberNo, 7);
        HuSprAttrSet(sprite->spriteGroup, memberNo, 0x01001000);
        HuSprPosSet(sprite->spriteGroup, memberNo, x, y);
        HuSprColorSet(sprite->spriteGroup, memberNo, D_801014F4_shared_board[D_801014F0_shared_board][0], D_801014F4_shared_board[D_801014F0_shared_board][1], D_801014F4_shared_board[D_801014F0_shared_board][2]);
        memberNo += 1;
        x += 0xE;        
    }
    DataClose(data);
}

static UnkBoard8* MBPauseTurnNumCreate(void) {
    UnkBoard8* sprite;
    void* data2;
    void* data3;
    void* data;

    sprite = MBSprSetCreate(0x10, 0);
    D_801014F0_shared_board = GwSystem.current_game_length;
    if (GwSystem.playMode & 4) {
        data = DataRead(0x13008B);
        D_801014F0_shared_board = 4;
    } else {
        data = DataRead(D_80101504_shared_board[GwSystem.current_game_length]);
    }
    sprite->model[0] = HuSprResRead(data);
    HuSprResSet(sprite->spriteGroup, 0, sprite->model[0], 0);
    HuSprPriSet(sprite->spriteGroup, 0, 7);
    HuSprAttrSet(sprite->spriteGroup, 0, 0x1000);
    HuSprPosSet(sprite->spriteGroup, 0, 0xA0, 0x73);
    HuSprColorSet(sprite->spriteGroup, 0, D_801014F4_shared_board[D_801014F0_shared_board][0], D_801014F4_shared_board[D_801014F0_shared_board][1], D_801014F4_shared_board[D_801014F0_shared_board][2]);
    DataClose(data);
    data2 = DataRead(0x130088);
    sprite->model[1] = HuSprResRead(data2);
    HuSprResSet(sprite->spriteGroup, 1, sprite->model[1], 0);
    HuSprPriSet(sprite->spriteGroup, 1, 7);
    HuSprAttrSet(sprite->spriteGroup, 1, 0x1000);
    HuSprPosSet(sprite->spriteGroup, 1, 0xA0, 0x90);
    HuSprColorSet(sprite->spriteGroup, 1, D_801014F4_shared_board[D_801014F0_shared_board][0], D_801014F4_shared_board[D_801014F0_shared_board][1], D_801014F4_shared_board[D_801014F0_shared_board][2]);
    DataClose(data2);
    sMBPauseNumSprSet(sprite, 2, GwSystem.total_turns, 0xCB, 0x90);
    sMBPauseNumSprSet(sprite, 4, GwSystem.current_turn, 0xA1, 0x90);
    data3 = DataRead(D_801014D0_shared_board[GwSystem.current_board_index]);
    sprite->model[6] = HuSprResRead(data3);
    HuSprResSet(sprite->spriteGroup, 6, sprite->model[6], 0);
    HuSprPriSet(sprite->spriteGroup, 6, 7);
    HuSprAttrSet(sprite->spriteGroup, 6, 0x1000);
    HuSprPosSet(sprite->spriteGroup, 6, 0xA0, 0x3C);
    DataClose(data3);
    return sprite;
}

static void sMBPauseTurnNumKill(UnkBoard8* sprite) {
    MBSprSetKill(sprite);
}

// First page of the pause menu.
static s16 MBPauseMainScrExec(s32 padNo) {
    Unk3* help1;
    Unk3* help0;
    s16 ret;
    UnkBoard8* turnNum;

    help0 = MBHelpWinCreate(0xA, 0xAE, 0);
    help1 = MBHelpWinCreate(5, 0xBC, 0);
    turnNum = MBPauseTurnNumCreate();
    HuPrcVSleep();

    while (1) {
        HuPrcVSleep();
        if (D_800D5558_main[padNo] & 0x8000) {
            ret = 4;
            break;
        } else if (D_800D5558_main[padNo] & 0x1000) {
            ret = 0;
            break;
        }       
    }

    sMBPauseTurnNumKill(turnNum);
    MBHelpWinKill(help0);
    MBHelpWinKill(help1);
    return ret;
}

static void sMBPauseGuideMove(UnkMBGuideData* guide, s16 x) {
    s32 i;
    Object* object;
    s16 step;
    s16 curX = guide->spriteGroup;
    
    object = guide->obj;
    object->velocity.y = 4.0f;
    object->velocity.z = -0.5f;
    step = (x - curX) / 14;

    for (i = 0; i < 14; i++) {
        curX = guide->spriteGroup;
        MBGuidePosSet(guide, (curX + step), 8);
        HuPrcVSleep();        
    }
    MBGuidePosSet(guide, x, 8);
}

static void MBPauseDlgMesSet(s16 winId, s32 mesNo) {
    HuWinMesClear(winId);
    HuWinMesSet(winId, MBPauseMesNumGet(mesNo), -1, -1);
}

static void MBPauseHelpMesSet(s32 winId, s16 helpNo) {
    HuWinMesClear(winId);
    HuWinMesSet(winId, D_80101514_shared_board[helpNo], -2, -2);
}

static s32 MBPauseHelpMesCreate(s16 helpNo, s16 x, s16 y) {
    s16 size0[2];
    s16 size1[2];
    s32 winId;

    HuWinMesMaxSizeGet(1, size0, D_80101514_shared_board[0]);
    HuWinMesMaxSizeGet(1, size1, D_80101514_shared_board[1]);

    if (size1[0] > size0[0]) {
        D_80105560_shared_board[0] = size1[0];
    } else {
        D_80105560_shared_board[0] = size0[0];
    }
    D_80105560_shared_board[1] = size0[1];
    x += 0xA0;
    winId = HuWinCreate(x - (D_80105560_shared_board[0] / 2), y,
                              D_80105560_shared_board[0], D_80105560_shared_board[1], 0, 4);
    HuWinPriSet(winId, 9);
    HuWinBGTPLvlSet(winId, 0);
    HuWinMesSpeedSet(winId, 0);
    HuWinAttrChange(winId, 0, 0x20000);
    MBPauseHelpMesSet(winId, helpNo);
    return winId;
}

static void MBPauseMesMain(void) {
    UnkPauseMesWork *work;
    s32 *mes;
    s16 winId;
    s16 choice;
    s16 prevChoice;
    s32 i;
    GW_SYSTEM* system;

    work = HuPrcCurrentGet()->user_data;
    
    mes = work->mes;
    winId = work->winId;
    system = &GwSystem;
    prevChoice = -1;

    if (D_801014EC_shared_board != 0) {
        D_80105558_shared_board = MBPauseHelpMesCreate(0, 0, 0x92);
        D_8010555C_shared_board = MBPauseHelpMesCreate(2, 0x64, 0x92);
    }

    while (1) {
        if (D_801014EC_shared_board != 0) {
            choice = D_801014E8_shared_board;
        } else {
            choice = HuWinChoiceNoGet(winId);
        }

        if (((choice != prevChoice) && (choice != -1)) || (D_801014EA_shared_board != 0)) {
            if ((D_801014EA_shared_board == 0) && (D_801014EC_shared_board != 0)) {
                switch (choice) {
                case 0:
                case 7:
                    MBPauseHelpMesSet(D_80105558_shared_board, 0);
                    break;
                default:
                    MBPauseHelpMesSet(D_80105558_shared_board, 1);
                }
            }

            prevChoice = choice;
            D_801014EA_shared_board = 0;

            switch (mes[prevChoice]) {
            case 0x5101:
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].stat & 1) {
                        HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5104), i);
                    } else {
                        HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5103), i);
                    }
                }
                break;

            case 0x5105:
                if (system->show_minigame_explanations == 0) {
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5106), 0);
                } else {
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5107), 0);
                }
                break;

            case 0x5108:
                switch (system->message_speed) {
                case 0:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5109), 0);
                    break;
                case 1:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x510A), 0);
                    break;
                case 2:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x510B), 0);
                    break;
                }
                break;

            case 0x510C:
                switch (system->save_mode) {
                case 0:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x510D), 0);
                    break;
                case 1:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x510E), 0);
                    break;
                case 2:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x510F), 0);
                    break;
                }
                break;

            case 0x5121:
                switch (system->walk_speed) {
                case 0:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5122), 0);
                    break;
                case 1:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5123), 0);
                    break;
                case 2:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5124), 0);
                    break;
                }
                break;

            case 0x5127:
                switch (system->show_com_minigames) {
                case 0:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5128), 0);
                    break;
                case 1:
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x5129), 0);
                    break;
                }
                break;

            case 0x512C:
                if (_CheckFlag(0x20) != 0) {
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x512B), 0);
                } else {
                    HuWinInsertMesSet(D_80105550_shared_board->amount, MBPauseMesNumGet(0x512A), 0);
                }
                break;
            }

            MBPauseDlgMesSet(D_80105550_shared_board->amount, mes[prevChoice]);
        }
        HuPrcVSleep();
    }
}

// Start the process that shows the message for the entry selected in a window.
static Process* MBPauseMesCreate(s32* mesList, s32 helpF, s16 winId) {
    Process* proc;
    UnkPauseMesWork* work;

    proc = omAddPrcObj(MBPauseMesMain, 0x1005, 0, 0x40);
    work = HuMemMemoryAlloc(proc->heap, sizeof(UnkPauseMesWork));
    proc->user_data = work;
    work->mes = mesList;
    work->winId = winId;
    D_801014EC_shared_board = helpF;
    return proc;
}

static void sMBPauseMesKill(Process* proc) {
    if (D_801014EC_shared_board != 0) {
        HuWinKill(D_8010555A_shared_board);
        HuWinKill(D_8010555E_shared_board);
    }
    omDelPrcObj(proc);
}

static s16 MBPauseQuitMesCreate(s32 mesNo, s16 y) {
    s16 size[2];
    s16 winId;

    HuWinMesMaxSizeGet(1, size, mesNo);
    winId = HuWinCreate(0xA0 - size[0] / 2, y, size[0], size[1], 0, 0);
    HuWinMesSet(winId, mesNo, -1, -1);
    return winId;
}

static s16 sMBPauseWinInputGet(void) {
    s16 flags;
    s16 idx;

    flags = 0;
    idx = D_800CC69C_main->unk64;
    while (D_800CC69C_main[idx].unk64 != -1) {
        if (D_800CC69C_main[idx].unk_38 & 0x40) {
            flags |= (u8)D_800CC69C_main[idx].unk20; //TODO: why required cast?
        }
        idx = D_800CC69C_main[idx].unk64;
    }

    if (GwSystem.playMode & 4) {
        flags = 1;
    }
    return flags;
}

// Show the current value of one option.
static void sMBPauseOptionSprSet(UnkBoard8 *icons, s32 optionNo) {
    void *data;
    s32 dataNum;
    GW_SYSTEM* system = &GwSystem;

    switch (optionNo) {
    case 1:
        dataNum = D_80101560_shared_board[system->show_minigame_explanations];
        break;
    case 2:
        dataNum = D_80101568_shared_board[system->show_com_minigames];
        break;
    case 5:
        dataNum = D_80101570_shared_board[system->message_speed];
        break;
    case 4:
        dataNum = D_8010157C_shared_board[system->walk_speed];
        break;
    case 6:
        dataNum = D_80101588_shared_board[system->save_mode];
        break;
    case 3:
        if (_CheckFlag(0x20) != 0) {
            dataNum = D_80101598_shared_board;
        } else {
            dataNum = D_80101594_shared_board;
        }
        break;
    default:
        return;
    }

    data = DataRead(dataNum);
    HuSprKill(icons->model[optionNo]);
    icons->model[optionNo] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(icons->spriteGroup, optionNo, icons->model[optionNo], 0);
    HuSprPriSet(icons->spriteGroup, optionNo, 8);
    HuSprAttrSet(icons->spriteGroup, optionNo, 0x1000);
    HuSprPosSet(icons->spriteGroup, optionNo,
                        ((optionNo % 4) << 6) + 0x46,
                        ((optionNo / 4) * 0x3C) + 0x3C);
    D_801014EA_shared_board = 1;
}


static s32 MBPauseOptionExec(s32 padNo) {
    void *data;
    Process *mesProc;
    UnkBoard8 *icons;
    UnkBoard8 *cursor;
    s32 dataNum;
    s8 ret;
    s16 sel;
    s16 prevSel;
    s32 i;
    u8 sleepFlag;
    GW_SYSTEM* system;
    GW_COMMON* common = &GwCommon;
    s8 next;

    ret = 4;
    sel = 0;
    prevSel = 0;
    mesProc =  NULL;
    icons = NULL; // s4
    cursor = NULL;
    sleepFlag = 0;
    system = &GwSystem;
    
    if (!D_80105556_shared_board) {
        sel = D_801014E8_shared_board;
        prevSel = sel;
        icons = MBSprSetCreate(8, 0);
        
        for (i = 0; i < 8; i++) {
            switch (i) {
            case 0:
                if ((sMBPauseWinInputGet()) != 0) {
                    dataNum = D_8010159C_shared_board;
                } else {
                    dataNum = D_80101540_shared_board[0];
                }
                break;
            case 1:
                dataNum = D_80101560_shared_board[system->show_minigame_explanations];
                break;
            case 2:
                dataNum = D_80101568_shared_board[system->show_com_minigames];
                break;
            case 5:
                dataNum = D_80101570_shared_board[system->message_speed];
                break;
            case 4:
                dataNum = D_8010157C_shared_board[system->walk_speed];
                break;
            case 6:
                dataNum = D_80101588_shared_board[system->save_mode];
                break;
            case 3:
                if (_CheckFlag(0x20) != 0) {
                    dataNum = D_80101598_shared_board;
                } else {
                    dataNum = D_80101594_shared_board;
                }
                break;
            default:
                dataNum = D_80101540_shared_board[i];
                break;
            }
    
            data = DataRead(dataNum);
            icons->model[i] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(icons->spriteGroup, i, icons->model[i], 0);
            HuSprPriSet(icons->spriteGroup, i, 8);
            HuSprAttrSet(icons->spriteGroup, i, 0x1000);
            HuSprPosSet(icons->spriteGroup, i,
                                ((i % 4) << 6) + 0x46,
                                ((i / 4) * 0x3C) + 0x3C);
        }
    
        if (D_80105550_shared_board == NULL) {
            HuPrcVSleep();
            D_80105550_shared_board = MBGuideCreate(0, 8);
            HuWinTabSet(D_80105550_shared_board->amount, 0x2D);
            MBModelTempAllocFree(D_80105550_shared_board->obj);
            Hu3DModelAttrChange(D_80105550_shared_board->obj->omObj1->model[0], 0x8000, 0x8000);
            D_80105550_shared_board->obj->flags |= 0x10;
            MBGuidePosSet(D_80105550_shared_board, 0x104, 8);
            sMBPauseGuideMove(D_80105550_shared_board, 0x69);
            HuWinStyledPriSet(D_80105550_shared_board->amount, 5);
            HuWinStyledOpen(D_80105550_shared_board->amount, 1);
        }
    
        cursor = MBSprSetCreate(1, 0);
        data = DataRead(0x13009C);
        cursor->model[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(cursor->spriteGroup, 0, cursor->model[0], 0);
        HuSprPriSet(cursor->spriteGroup, 0, 7);
        HuSprAttrSet(cursor->spriteGroup, 0, 0x1000);
        HuSprPosSet(cursor->spriteGroup, 0,
                            ((D_801014E8_shared_board % 4) * 64) + 0x2A,
                            ((D_801014E8_shared_board / 4) * 60) + 0x20);
    
        mesProc = MBPauseMesCreate(D_80101520_shared_board, 1, -1);
    
    restart:
        while (1) {
            HuPrcVSleep();
    
            if (D_800D0590_main[padNo] & 0x200) {
                sel--;
                if ((sel == 3) || (sel == -1)) {
                    sel += 4;
                }
            }
            if (D_800D0590_main[padNo] & 0x100) {
                sel++;
                if ((sel == 4) || (sel == 8)) {
                    sel -= 4;
                }
            }
            if (D_800D0590_main[padNo] & 0x800) {
                sel -= 4;
                if (sel < 0) {
                    sel += 8;
                }
            }
            if (D_800D0590_main[padNo] & 0x400) {
                sel += 4;
                if (sel >= 8) {
                    sel -= 8;
                }
            }
    
            if (D_800C9520_main[padNo] & 0x8000) {
                HuAudFXPlay(2);
                break;
            }
            if (D_800C9520_main[padNo] & 0x4000) {
                HuAudFXPlay(4);
                sel = -1;
                break;
            }
    
            if (sel != -1) {
                D_801014E8_shared_board = sel;
            }
            if (prevSel != sel) {
                prevSel = sel;
                HuAudFXPlay(1);
            }
            HuSprPosSet(cursor->spriteGroup, 0,
                                ((D_801014E8_shared_board % 4) * 64) + 0x2A,
                                ((D_801014E8_shared_board / 4) * 0x3C) + 0x20);
        }
    
        switch (sel) {
        case 0:
            if ((sMBPauseWinInputGet()) == 0) {
                ret = 2;
            }
            break;
        case 1:
            system->show_minigame_explanations ^= 1;
            sMBPauseOptionSprSet(icons, 1);
            break;
        case 2:
            system->show_com_minigames ^= 1;
            sMBPauseOptionSprSet(icons, 2);
            break;
        case 5:
            next = (system->message_speed + 1);
            system->message_speed = next % 3;
            sMBPauseOptionSprSet(icons, 5);
            break;
        case 4:
            next = (system->walk_speed + 1);
            system->walk_speed = next % 3;
            sMBPauseOptionSprSet(icons, 4);
            break;
        case 6:
            next = (system->save_mode + 1);
            system->save_mode = next % 3;
            sMBPauseOptionSprSet(icons, 6);
            break;
        case 3:
            if (_CheckFlag(0x20) != 0) {
                _ClearFlag(0x20);
            } else {
                _SetFlag(0x20);
            }
            sMBPauseOptionSprSet(icons, 3);
            break;
        case 7:
            ret = 9;
            break;
        case -1:
            ret = 1;
            break;
        }
    
        common->unk9E = system->save_mode;
        common->unk9F = system->show_minigame_explanations;
        common->unkA0 = system->message_speed;
        common->unkA1 = system->walk_speed;
        common->unkA2 = system->show_com_minigames;
        func_800ECF9C_shared_board(common->unkA0);
        if ((ret == 2) || (ret == 9)) {
            MBSprSetKill(icons);
            MBSprSetKill(cursor);
            icons = NULL;
            cursor = NULL;
        }
    } else {
        ret = 0;
    }

    switch (ret) {
    case 0:
    case 1:
        if (D_80105550_shared_board != NULL) {
            HuWinStyledClose(D_80105550_shared_board->amount, 1);
            sMBPauseGuideMove(D_80105550_shared_board, 0x104);
            MBGuideKill(D_80105550_shared_board);
            D_80105550_shared_board = NULL;
            if (icons != NULL) {
                MBSprSetKill(icons);
                MBSprSetKill(cursor);
            }
            sleepFlag = 1;
        }
        break;
    case 4:
        goto restart;
    }

    if (mesProc != NULL) {
        sMBPauseMesKill(mesProc);
    }
    if (sleepFlag != 0) {
        HuPrcSleep(5);
    }
    return ret;
}

static s32 MBPauseQuitWinExec(s32 padNo) {
    Process* mesProc;
    s16 winId;
    s16 choice;

    winId = MBPauseQuitMesCreate(MBPauseMesNumGet(0x511E), 0x36);
    HuWinPriSet(winId, 5);
    HuWinBGTPLvlSet(winId, 0xFF);
    HuWinMesSet(winId, MBPauseMesNumGet(0x511E), -1, -1);
    HuWinMesSpeedSet(winId, 0);
    
    while ((HuWinStatGet(winId)) != 0) {
        HuPrcVSleep();
    }
    
    mesProc = MBPauseMesCreate(&D_801015A0_shared_board, 0, winId);
    HuWinPadMaskSet(winId, 1 << padNo);
    choice = HuWinChoiceWait(winId, 0, 0);
    if (choice == 1) {
        D_80105556_shared_board = 1;
    }
    omDelPrcObj(mesProc);
    HuWinKill(winId);
    return 4;
}

// 1 if a human player is on this controller port.
static s32 sMBPausePadHumanCheck(s16 padNo) {
    GW_PLAYER* player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBPlayerGet(i);
        if (!(player->stat & 1)) {
            if (player->pad == padNo) {
                return 1;
            }
        }
    }
    return 0;
}

static void sMBPausePadSwap(GW_PLAYER* target, s16 padNo) {
    GW_PLAYER* player;
    s32 i;
    u8 pad;

    pad = target->pad;
    if (padNo < 4) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = MBPlayerGet(i);
            if (player->pad != padNo) {
                continue;
            }
            player->pad = pad;
            target->pad = padNo;
            target->stat &= ~1;
            return;
        }        
    } else {
        target->stat |= 1;
    }
}

static s32 sMBPausePadNextGet(GW_PLAYER *target, s16 dir) {
    s32 count;
    s32 padNo;
    u32 i;

    if (MBPlayerComCheck(target->turn) != 0) {
        count = 4;
        if (dir > 0) {
            padNo = 0;
        } else {
            padNo = 3;
        }
        for (; count != 0; count--) {
            if ((sMBPausePadHumanCheck(padNo) == 0) &&
                (CheckControllerRead(padNo) != 0)) {
                return padNo;
            }
            padNo += dir;
        }
        return 4;
    }

    //TODO: reg alloc hack
    padNo = (dir - 1) >= 0;
    if (padNo) {
        i = target->pad + 1;
    } else {
        i = target->pad - 1;
    }
    
    for (; i < 4; i += dir) {
        if ((sMBPausePadHumanCheck(i) == 0)) {
            if (CheckControllerRead(i) != 0) {
                return i;
            }
            
        }
    }
    return 4;
}

static void sMBPausePadFlashSet(s16 onF) {
    D_80105564_shared_board = onF;
}

static void sMBPausePadCursorPosSet(UnkBoard8* cursor, s16 playerNo) {
    HuSprPosSet(cursor->spriteGroup, 0, (D_801015FC_shared_board[playerNo] - 55), (D_80101604_shared_board[playerNo] - 8));
    HuSprPosSet(cursor->spriteGroup, 1, (D_801015FC_shared_board[playerNo] + 50), D_80101604_shared_board[playerNo]);
    HuSprPosSet(cursor->spriteGroup, 2, (D_801015FC_shared_board[playerNo] - 50), D_80101604_shared_board[playerNo]);
}

static void sMBPausePadFlashMain(void) {
    f32 angle;
    s32 green;
    UnkBoard8* cursor;

    cursor = HuPrcCurrentGet()->user_data;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        if (D_80105564_shared_board != 0) {
            green = (s16) (sindf(angle) * 255.0f); //TODO: s16 cast
            if (green < 0) {
                green = -green;
            }
            angle += 6.0f;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            HuSprColorSet(cursor->spriteGroup, 1, 0xFFU, green, 0U);
            HuSprColorSet(cursor->spriteGroup, 2, 0xFFU, green, 0U);
            HuSprAttrReset(cursor->spriteGroup, 1, 0x8000);
            HuSprAttrReset(cursor->spriteGroup, 2, 0x8000);
        } else {
            angle = 0.0f;
            HuSprAttrSet(cursor->spriteGroup, 1, 0x8000);
            HuSprAttrSet(cursor->spriteGroup, 2, 0x8000);
        }
    }
}

// Change which controller each player uses and whether it is a computer.
static s32 MBPausePadCfgExec(s32 padNo) {
    s16 sel;
    UnkBoard8* panel;
    UnkBoard8* chr;
    UnkBoard8* icon;
    UnkBoard8* cursor;
    UnkBoard8* bg;
    Process* flashProc;
    GW_PLAYER* player;
    void* data;
    s32 mess;
    s16 dir;
    s32 i;
    s32 level;

    mess = 0;
    sel = 0;
    for (i = 0; i < 4; i++) {
        if ((MBPlayerComCheck(i) == 0) && (GwPlayer[i].pad == padNo)) {
            sel = i;
            break;
        }
    }

    bg = MBSprSetCreate(1, 0);
    data = DataRead(0x1300AA);
    bg->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(bg->spriteGroup, 0, bg->model[0], 0);
    HuSprPriSet(bg->spriteGroup, 0, 8);
    HuSprAttrSet(bg->spriteGroup, 0, 0x1000);
    HuSprPosSet(bg->spriteGroup, 0, 0xAA, 0x58);

    panel = MBSprSetCreate(4, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            data = DataRead(0x13010F);
            panel->model[0] = HuSprResRead(data);
            DataClose(data);
        }
        HuSprResSet(panel->spriteGroup, i, panel->model[0], 0);
        HuSprPriSet(panel->spriteGroup, i, 8);
        HuSprAttrSet(panel->spriteGroup, i, 0x1000);
        HuSprPosSet(panel->spriteGroup, i,
                            D_801015FC_shared_board[i],
                            D_80101604_shared_board[i]);
        HuSprColorSet(panel->spriteGroup, i, 0, 0, 0xFF);
    }

    chr = MBSprSetCreate(4, 0);
    for (i = 0; i < 4; i++) {
        data = DataRead(D_801015A8_shared_board[MBPlayerGet(i)->chr]);
        chr->model[i] = HuSprResRead(data);
        HuSprResSet(chr->spriteGroup, i, chr->model[i], 0);
        HuSprPriSet(chr->spriteGroup, i, 7);
        HuSprAttrSet(chr->spriteGroup, i, 0x1000);
        HuSprPosSet(chr->spriteGroup, i,
                            D_801015FC_shared_board[i],
                            D_80101604_shared_board[i]);
        DataClose(data);
    }

    icon = MBSprSetCreate(9, 0);
    for (i = 0; i < 9; i++) {
        data = DataRead(D_801015C8_shared_board[i]);
        icon->model[i] = HuSprResRead(data);
        DataClose(data);
    }
    for (i = 0; i < 4; i++) {
        if (MBPlayerComCheck(i) != 0) {
            HuSprResSet(icon->spriteGroup, i,
                icon->model[D_801015F4_shared_board[GwPlayer[i].cpu_difficulty * 2 + 0]], 0);
            HuSprResSet(icon->spriteGroup, i + 4,
                icon->model[D_801015F4_shared_board[GwPlayer[i].cpu_difficulty * 2 + 1]], 0);
            HuSprPosSet(icon->spriteGroup, i,
                D_801015FC_shared_board[i] + 0x12,
                D_80101604_shared_board[i] - 0xA);
        } else {
            HuSprResSet(icon->spriteGroup, i,
                icon->model[D_801015EC_shared_board[GwPlayer[i].pad * 2]], 0);
            HuSprResSet(icon->spriteGroup, i + 4,
                icon->model[D_801015EC_shared_board[GwPlayer[i].pad * 2]], 0);
            HuSprPosSet(icon->spriteGroup, i,
                D_801015FC_shared_board[i] + 0x12,
                D_80101604_shared_board[i]);
            HuSprAttrSet(icon->spriteGroup, i + 4, 0x8000);
        }
        HuSprPriSet(icon->spriteGroup, i, 7);
        HuSprAttrSet(icon->spriteGroup, i, 0x01001000);
        HuSprPriSet(icon->spriteGroup, i + 4, 7);
        HuSprAttrSet(icon->spriteGroup, i + 4, 0x01001000);
        HuSprPosSet(icon->spriteGroup, i + 4,
            D_801015FC_shared_board[i] + 0x12,
            D_80101604_shared_board[i] + 6);
    }

    cursor = MBSprSetCreate(3, 0);
    data = DataRead(0x13009C);
    cursor->model[0] = HuSprResRead(data);
    HuSprResSet(cursor->spriteGroup, 0, cursor->model[0], 0);
    HuSprAttrSet(cursor->spriteGroup, 0, 0x1808);
    HuSprPriSet(cursor->spriteGroup, 0, 6);
    DataClose(data);

    data = DataRead(0x1300A9);
    cursor->model[1] = HuSprResRead(data);
    HuSprResSet(cursor->spriteGroup, 1, cursor->model[1], 0);
    HuSprAttrSet(cursor->spriteGroup, 1, 0x9808);
    HuSprPriSet(cursor->spriteGroup, 1, 6);
    HuSprColorSet(cursor->spriteGroup, 1, 0xFF, 0, 0);
    HuSprAttrSet(cursor->spriteGroup, 1, 1);
    DataClose(data);

    data = DataRead(0x1300A9);
    cursor->model[2] = HuSprResRead(data);
    HuSprResSet(cursor->spriteGroup, 2, cursor->model[2], 0);
    HuSprAttrSet(cursor->spriteGroup, 2, 0x9808);
    HuSprPriSet(cursor->spriteGroup, 2, 6);
    HuSprColorSet(cursor->spriteGroup, 2, 0xFF, 0, 0);
    DataClose(data);

    sMBPausePadCursorPosSet(cursor, sel);
    sMBPausePadFlashSet(0);
    flashProc = omAddPrcObj(sMBPausePadFlashMain, 0x1005, 0, 0);
    flashProc->user_data = cursor;

    do {
        if (mess != 0x5112) {
            mess = 0x5112;
            MBPauseDlgMesSet(D_80105550_shared_board->amount, 0x5112);
        }
        HuPrcVSleep();

        dir = -1;
        if (D_800C9520_main[padNo] & 0x800) dir = 0;
        if (D_800C9520_main[padNo] & 0x400) dir = 1;
        if (D_800C9520_main[padNo] & 0x200) dir = 2;
        if (D_800C9520_main[padNo] & 0x100) dir = 3;

        if (dir != -1) {
            sel += D_8010160C_shared_board[sel][dir];
            sMBPausePadCursorPosSet(cursor, sel);
            HuAudFXPlay(1);
        } else if (D_800D5558_main[padNo] & 0x8000) {
            HuAudFXPlay(2);
            player = MBPlayerGet(sel);
            sMBPausePadFlashSet(1);
            level = player->cpu_difficulty;
            i = (MBPlayerComCheck(sel) != 0) ? 4 : -1;

            while (1) {
                HuPrcVSleep();
                if (mess != 0x5113) {
                    mess = 0x5113;
                    MBPauseDlgMesSet(D_80105550_shared_board->amount, 0x5113);
                }

                if (D_800C9520_main[padNo] & 0x200) {
                    if ((i != 4) || (level == 0)) {
                        i = sMBPausePadNextGet(player, -1);
                        if (i == 4) {
                            level = _CheckFlag(0x2D) ? 3 : 2;
                        }
                    } else {
                        level--;
                    }
                    MBPlayerComLevelSet(sel, level);
                    HuAudFXPlay(1);
                } else if (D_800C9520_main[padNo] & 0x100) {
                    if (_CheckFlag(0x2D) != 0) {
                        if ((i != 4) || (level == 3)) {
                            i = sMBPausePadNextGet(player, 1);
                            level = -(i != 4) & level;
                        } else {
                            level++;
                        }
                        
                    } else if ((i != 4) || (level == 2)) {
                        i = sMBPausePadNextGet(player, 1);
                        level = -(i != 4) & level;
                    } else {
                        level++;
                    }
                    MBPlayerComLevelSet(sel, level);
                    HuAudFXPlay(1);
                }

                if (i >= 0) {
                    sMBPausePadSwap(player, i);
                    if (MBPlayerComCheck(sel) != 0) {
                        HuSprResSet(icon->spriteGroup, sel,
                            icon->model[D_801015F4_shared_board[GwPlayer[sel].cpu_difficulty * 2 + 0]], 0);
                        HuSprResSet(icon->spriteGroup, sel + 4,
                            icon->model[D_801015F4_shared_board[GwPlayer[sel].cpu_difficulty * 2 + 1]], 0);
                        HuSprPosSet(icon->spriteGroup, sel,
                            D_801015FC_shared_board[sel] + 0x12,
                            D_80101604_shared_board[sel] - 0xA);
                        HuSprAttrReset(icon->spriteGroup, sel + 4, 0x8000);
                    } else {
                        HuSprResSet(icon->spriteGroup, sel,
                            icon->model[D_801015EC_shared_board[GwPlayer[sel].pad * 2]], 0);
                        HuSprPosSet(icon->spriteGroup, sel,
                            D_801015FC_shared_board[sel] + 0x12,
                            D_80101604_shared_board[sel]);
                        HuSprAttrSet(icon->spriteGroup, sel + 4, 0x8000);
                    }
                }

                if (D_800C9520_main[padNo] & 0x8000) {
                    HuAudFXPlay(2);
                    MBPlayerComLevelSet(sel, level);
                    break;
                }
                if (D_800C9520_main[padNo] & 0x4000) {
                    HuAudFXPlay(4);
                    break;
                }
            }

            sMBPausePadFlashSet(0);
            HuPrcVSleep();
        }
    } while (!(D_800D5558_main[padNo] & 0x4000));

    HuAudFXPlay(4);
    omDelPrcObj(flashProc);
    MBSprSetKill(cursor);
    MBSprSetKill(icon);
    MBSprSetKill(chr);
    MBSprSetKill(panel);
    MBSprSetKill(bg);
    return 4;
}

static s16 MBPauseModeExec(s16 pageNo, s32 padNo) {
    switch (pageNo) {
    case 1:
        return MBPauseMainScrExec(padNo);
    case 2:
        return MBPausePadCfgExec(padNo);
    case 4:
        return MBPauseOptionExec(padNo);
    case 9:
        return MBPauseQuitWinExec(padNo);
    default:
        return 0;
    }
}

static void MBPauseMain(void) {
    UnkBoard8* back;
    s16 pageNo;
    s16 statusF;
    s32 padNo;
    void* data;

    padNo = (s32)HuPrcCurrentGet()->user_data;
    pageNo = 1;
    statusF = MBStatusHideCheck();
    
    if (statusF != 0) {
        MBStatusHideAll();
    }
    
    HuPrcVSleep();
    HmfPauseF = 1;
    back = MBSprSetCreate(1, 0);
    data = DataRead(0x13025D);
    back->model[0] = HuSprResRead(data);
    HuSprResSet(back->spriteGroup, 0, back->model[0], 0U);
    HuSprPriSet(back->spriteGroup, 0, 9U);
    HuSprAttrSet(back->spriteGroup, 0, 0x1000);
    HuSprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    HuSprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    
    do {
        HuPrcVSleep();
        pageNo = MBPauseModeExec(pageNo, padNo);
    } while (pageNo != 0);
    
    if (D_80105556_shared_board == 0) {
        HmfPauseF = 0;
    }
    
    MBSprSetKill(back);
    
    if (statusF != 0) {
        MBStatusShowAll();
    }
    
    omDelPrcObj(NULL);
}

void MBPauseCreate(s32 padNo) {
    Process* parent;
    Process* proc;
    s32 prevFlag;
    s32 i;

    MBMasuSprDispOff();
    D_800CB99C_main = 1;
    omAllPause();
    prevFlag = _CheckFlag(0x20) != 0;
    
    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) != 0) {
            ResetVibrator(i);
        }        
    }

    if (D_800C9930_main != -1) {
        HuSndMusVolSet(D_800C9930_main, 0x60);
    } else {
        HuAudSeqVolSet(0x60);
    }
    
    Hu3DModelLayerSet(D_800D10F2_main, 2);
    Hu3DModelCameraSet(D_800D10F2_main, 1);
    D_80105550_shared_board = 0;
    D_80105554_shared_board = 0;
    D_80105556_shared_board = 0;
    parent = HuPrcCurrentGet();
    proc = omAddPrcObj(MBPauseMain, 0xEFFFU, 0x1000, 0);
    proc->user_data = (void*)padNo;
    omPrcSetStatBit(proc, 0x80);
    HuPrcChildLink(parent, proc);
    HuPrcChildWait();
    Hu3DModelLayerSet(D_800D10F2_main, 6);
    if (D_800C9930_main != -1) {
        HuSndMusVolSet(D_800C9930_main, 0x7F);
    } else {
        HuAudSeqVolSet(0x7F);
    }
    if (((_CheckFlag(0x20) != 0) && (prevFlag == 0)) || ((_CheckFlag(0x20) == 0) && (prevFlag != 0))) {
        MBMgCallHisInit();
    }
    if (D_80105556_shared_board != 0) {
        D_800A176D_main = 0;
        HuAudSeqFadeOut(0x5A);
        if (D_800C9930_main != -1) {
            HuSndMusFadeOut(D_800C9930_main, 0x5A);
            D_800C9930_main = -1;
            HuAudSeqStop();
        }
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x11);
        MBExit();
        func_800F884C_shared_board();
        if (GwSystem.playMode & 4) {
            omOvlReturnEx(3);
        } else {
            omOvlReturnEx(1);
        }
        
        omOvlKill();
        HuPrcVSleep();
    }
    omAllResume();
    D_800CB99C_main = 0;
    MBMasuSprDispOn();
}
