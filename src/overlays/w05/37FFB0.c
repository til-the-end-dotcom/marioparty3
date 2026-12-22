#include "common.h"

void func_800EC3E4_shared_board(void);

typedef struct UnkStar {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ Vec pos;
} UnkStar; // sizeof?

typedef struct UnkStarWork {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ Vec unk_0C;
} UnkStarWork; /* size >= 0x18 */

typedef struct UnkChillyWaters {
    Vec coords;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    Object *unk_18;
    u16 unk_1C;
    char unk_1E[2];
} UnkChillyWaters; // sizeof 0x20

typedef struct {
    /* 0x00 */ Object *obj1;
    /* 0x04 */ Object *obj2;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 flag;
} ModelAnimWork;

typedef struct {
    /* 0x00 */ Vec unk00;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ Object *model;
    /* 0x1C */ u16 unk1C;
} ModelFadeWork;

typedef struct {
    u8 unk[4];
} Unk4Bytes;

typedef struct ChanceTable {
    /* 0x00 */ s32 entries[4];
} ChanceTable; // size 0x10

typedef struct StarChaseWork {
    /* 0x00 */ Vec dir;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ Vec pos;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ ChanceTable chaseChanceA;
    /* 0x30 */ ChanceTable chaseChanceB;
    /* 0x40 */ ChanceTable eventTableA;
    /* 0x50 */ ChanceTable eventTableB;
} StarChaseWork; // size 0x60

typedef struct WarpBlockSwapWork {
    /* 0x00 */ s16 startX;
    /* 0x02 */ s16 startY;
    /* 0x04 */ s16 endX;
    /* 0x06 */ s16 endY;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 spriteGroup;
} WarpBlockSwapWork;

SpaceData *MBMasuGet(s16);

extern s16 mbItemBtnF;

s32 MBRand(f32);

s16 MBComTreeExec(void *);

GW_PLAYER *MBPlayerGet(s32 playerIndex);
s16 MBMasuLinkMasuIdGet(u16, u16);

void MBMoveBackMasuSet(s16 playerNo, s16 arg1, s16 arg2);

extern u32 *D_80101734_shared_board[];
void MBDlgWinClose(void);
void MBDlgWinInsertCreate(s16 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void MBDlgWinKill(void);
s32 MBItemFindEmpty(s32 arg0);
void MBItemRemoveEmpty(s32 arg0);
s32 MBItemSelNoGet(void);
Object *MBModelCreate(u8 arg0, u32 *arg1);
void MBModelKill(Object *arg0);
void MBPlayerMotionLoad(s32 arg0, s32 arg1, s32 arg2);
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength);
void MBStatusItemPosSet(s32 playerNo, s32 arg1, s16 arg2, s16 arg3);
void MBStatusItemPriSet(s32 playerNo, s32 arg1, u16 arg2);
void MBStatusItemSprKill(s32 playerIndex);
void MBStatusItemTPLvlSet(s32 playerNo, s32 arg1, s16 arg2);
void MBWinInsertOpen(s32 arg0, char *arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
void func_800E2260_shared_board(s32 arg0, char *arg1);
void func_800EC3C0_shared_board(s32 arg0);
s32 func_800EF0D8_shared_board(s32 arg0);

void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);

s32 func_800D771C_shared_board(s8 arg0, Object *arg1, s16 arg2, s16 arg3);
Process *func_800EDB98_shared_board(Object *arg0, f32 arg1, f32 arg2);

void MBModelDispOff(Object *arg0);
Object *MBModelLinkCreate(Object *src);
s32 func_800D771C_shared_board(s8 arg0, Object *arg1, s16 arg2, s16 arg3);

void MBModelDispOff(Object *arg0);
Object *MBModelLinkCreate(Object *src);
void MBModelTempAllocFree(Object *arg0);

void MBMotionSet(Object *arg0, s16 arg1, u16 arg2);

void func_800D7790_shared_board(s8 arg0, Vec *arg1, s16 arg2, s16 arg3);

void func_800D7790_shared_board(s8 arg0, Vec *arg1, s16 arg2, s16 arg3);

s32 MBMasuEventCall(s16 arg0, s16 arg1);
s16 func_800FF834_shared_board(void);

void func_800F6848_shared_board(s32 playerNo, s32 arg1, f32 *arg2, f32 *arg3);

void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);

void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusItemScaleSet(s32 playerNo, s32 arg1, f32 arg2, f32 arg3);

u16 MBMotionCheck(Object *arg0);
void MBMotionSet(Object *arg0, s16 arg1, u16 arg2);
void func_800D9A40_shared_board(Object *arg0);

s16 MBRandCheck100(s8 arg0);

void MBMapScrollExec(s32 arg0);
extern GW_PLAYER GwPlayer[5]; // 5 players due to remnants of mp2's bowser bomb
extern GW_SYSTEM GwSystem;
extern s16 mbCameraBtnF;

s32 MBCameraStopCheck(void);
Unk3 *func_800E210C_shared_board(s16 arg0, s16 arg1, u8 arg2);
extern s16 mbCameraBtnF;

void MBHelpWinKill(Unk3 *arg0);
extern s16 mbCameraBtnF;

s32 func_800EDC40_shared_board(void);
extern GW_PLAYER GwPlayer[5]; // 5 players due to remnants of mp2's bowser bomb
extern GW_SYSTEM GwSystem;
extern s16 mbDlgWinId;

s16 MBWinCreate(s16 arg0, s16 *arg1, s16 arg2);
void func_800EBF98_shared_board(s16 arg0, s32 arg1);
extern s16 mbDlgWinId;

s32 func_800EDC40_shared_board(void);
extern GW_PLAYER GwPlayer[5]; // 5 players due to remnants of mp2's bowser bomb
extern GW_SYSTEM GwSystem;
extern s16 mbDlgWinId;

#include "game/board.h"
s32 BoardPlayerRankCalc(s32 player);
s16 MBPlayerTurnGet(void);
void func_800DA778_shared_board(s32 arg0);

#include "game/board.h"
#include "w05.h"
s32 BoardPlayerRankCalc(s32 player);
s16 MBPlayerTurnGet(void);
void func_800DA778_shared_board(s32 arg0);

void func_800ED20C_shared_board(s32, s32, s32);

extern u8 D_800CB99C_main;
extern s32 D_8010197C_shared_board[];

void MBStatusItemRotSet(s32 playerNo, s32 arg1, f32 arg2);

void func_800EE688_shared_board(Object *arg0, f32 arg1, f32 arg2);

void MBStatusItemOfsApply(s32 playerNo, s32 arg1, f32 arg2, f32 arg3);

void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
extern u16 D_800C9520_main[];
extern s32 D_80101040_shared_board[];

Process *MBCameraZoomMotStart(f32 arg0);
extern s8 D_800A12D0_main;
extern s16 D_800C9930_main;
extern s16 D_800CE198_main;

u16 func_800D9E80_shared_board(Object *arg0);
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern u8 D_80100F94_shared_board[];
extern HmfModel *HmfModelData;


typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink;
typedef BranchLink BranchPair[2];
typedef s16 SpaceTriple[3];

void func_8001ED54_main(s16 arg0);
void func_800D9F5C_name_81(Object *arg0, Vec *arg1, s32 arg2);


extern s16 D_800CDBC8_main;

void MBCameraSpeedSet(f32 arg0);
void func_800E9730_shared_board(f32 arg0);
extern s32 D_800A12D4_main;

void Hu3DModelScaleSet(s16, f32, f32, f32);
Object *MBModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, u32 *arg4);
extern void *HuMemAllocTag(s32 size, s16 tag);

void MBModelDispOn(Object *);

void func_800E6FBC_shared_board(void);
void func_800E6FCC_shared_board(void);

void func_8004AE00_main(s16, s16);
#define W05_ABS(x) ((x) < 0.0f ? -(x) : (x))

// Returns the space where the guide shows the current star.
s16 MB5Ev_StarGuideMasuGet(void) {
    return mb5ev_starGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffles the order of the 8 star places, keeping the swap limits in mb5ev_starSwapMinIndex.
void MB5Ev_StarShuffle(void) {
    s32 i;
    s32 idx1;
    s32 idx2;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 0x3C; i++) {
        idx1 = rand8() & 7;
        idx2 = rand8() & 7;

        if (idx1 != idx2) {
            if (idx1 < mb5ev_starSwapMinIndex[idx2]) {
                continue;
            }
            if (idx2 < mb5ev_starSwapMinIndex[idx1]) {
                continue;
            }
            {
                s32 temp = mb5ev_starShuffleOrder[idx1];
                mb5ev_starShuffleOrder[idx1] = mb5ev_starShuffleOrder[idx2];
                mb5ev_starShuffleOrder[idx2] = temp;
                temp = mb5ev_starSwapMinIndex[idx1];
                mb5ev_starSwapMinIndex[idx1] = mb5ev_starSwapMinIndex[idx2];
                mb5ev_starSwapMinIndex[idx2] = temp;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        loc->star_spawn_indices[i] = mb5ev_starShuffleOrder[i];
    }
}

// Moves on to the next star place. After the last one it reshuffles and avoids repeating a place.
void MB5Ev_StarNextPos(void) {
    GW_SYSTEM *loc;
    s32 lastPlace;
    s32 firstPlace;

    loc = &GwSystem;
    loc->current_star_spawn++;
    if (loc->current_star_spawn >= 8) {
        lastPlace = loc->star_spawn_indices[7];
        loc->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB5Ev_StarShuffle();
        firstPlace = loc->star_spawn_indices[0];
        if ((lastPlace ^ firstPlace) == 0) {
            loc->star_spawn_indices[0] = loc->star_spawn_indices[7];
            loc->star_spawn_indices[7] = firstPlace;
        }
    }
}

// Turns the current star place into a star space.
void MB5Ev_StarMasuInit(void) {
    s32 i;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 8; i++) {
        GWBoardFlagSet(mb5ev_starFlag[i]);
    }
    MBMasuTypeSet(mb5ev_starMasu[loc->star_spawn_indices[loc->current_star_spawn]], 0xE);
    GWBoardFlagClear(mb5ev_starFlag[loc->star_spawn_indices[loc->current_star_spawn]]);
}

// Returns 1 if the space is where the star is now.
s32 MB5Ev_StarCheck(s16 space) {
    GW_SYSTEM *sys = &GwSystem;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (space == mb5ev_starMasu[i]) {
            if (i == sys->star_spawn_indices[sys->current_star_spawn]) {
                sys->unk_0E = mb5ev_starFlag[i];
                return 1;
            }
            break;
        }
    }
    return 0;
}

// Process: makes the star guide appear at a space, spinning and shrinking in.
void MB5Ev_StarGuideIn(void) {
    SpaceData *space = HuPrcCurrentGet()->user_data;
    Object *model;
    s32 obj;
    f32 scale;
    f32 angle;
    s32 i;

    HuAudFXPlay(0x11B);
    mb5ev_starGuideInModel = MBModelCreate(0x3A, NULL);
    model = mb5ev_starGuideInModel;
    func_800461B4_main(model->omObj1->model[0]);
    model->flags |= 4;
    func_800ECC54_shared_board(model);
    HuVecCopy3F(&model->coords, &space->coords);
    model->velocity.x = 50.0f;
    obj = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(obj, 2.0f, 20.0f, 1.0f);
    func_8000D018_main(obj, 30.0f);
    func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
    func_8001C8A8_main(obj, 1);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        func_8000D018_main(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        func_8000D018_main(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    func_8000D018_main(obj, scale * 30.0f);
    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (scale > 0.6f) {
            scale -= 0.04f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        if (model->velocity.x > 10.0f) {
            model->velocity.x -= 1.2f;
        }
        func_8000D018_main(obj, scale * 30.0f);
        func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        if ((model->velocity.x <= 10.0f) & (scale <= 0.6f)) {
            if (angle == 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, 0.0f);
    func_8000D044_main(obj);
    mb5ev_starGuideInProc = 0;
    omDelPrcObj(NULL);
}

// Waits for the guide's scale animation to finish.
void MB5Ev_StarGuideScaleWait(omObjData **arg) {
    omObjData *s0 = *arg;

    s0->scale.y = 4.0f;
    s0->scale.z = -0.6f;
    HuPrcSleep(3);
    while (s0->scale.z != 0.0f) {
        HuPrcVSleep();
    }
}

// Process: the guide shows everyone where the next star is, then leaves this overlay.
void MB5Ev_StarMapView(void) {
    struct UnkMBGuideData *data;
    GW_SYSTEM *loc = &GwSystem;
    SpaceData *space;
    s32 idx;

    D_800A12D4_main = 0;
    data = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(data->obj, 2, 0xF, mb5ev_starGuideFaceTbl[0]);
    func_800FFF44_shared_board();
    MBModelDispOff(mb5_starGuideModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    func_800E6FCC_shared_board();
    func_800E9730_shared_board(3.0f);
    MB5Ev_StarGuideScaleWait((omObjData **)data);
    func_8005B43C_main(
        data->amount,
        (loc->current_star_spawn == 0 && GWBoardFlagCheck(4) == 0)
            ? (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E00)
            : (((loc->current_board_index == 2) ? 0x5E09 : 0) | 0x5E01),
        -1, -1);
    func_80060C14_main(data->amount, 1);
    HuAudFXPlay(0x2A7);
    func_800EE2C0_shared_board(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    func_80060EA8_main(data->amount, 1);
    func_8001FDE8_main(data->obj->omObj1->model[0]);
    if (loc->current_board_index != 2 || (rand8() & 1)) {
        space = MBMasuGet(mb5ev_starGuideMasu[loc->star_spawn_indices[loc->current_star_spawn]]);
    }
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);
    idx = MBRand(7.0f);
    MBGuideFaceSet(data->obj, mb5ev_starGuideFaceTbl[idx]);
    MBMotionSet(data->obj, -1, 2);
    if (loc->current_board_index != 2) {
        Process *prc = omAddPrcObj(MB5Ev_StarGuideIn, 0x4800, 0, 0);
        mb5ev_starGuideInProc = (s32)prc;
        prc->user_data = space;
        HuPrcSleep(30);
    } else {
        mb5ev_starGuideInProc = 0;
    }
    func_8005B43C_main(data->amount, mb5ev_starGuideMesTbl[idx], -1, -1);
    func_80060C14_main(data->amount, 1);
    func_800EE2C0_shared_board(data->amount);
    MBMotionShiftSet(data->obj, -1, 0, 6, 2);
    func_80060EA8_main(data->amount, 1);
    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    func_80100130_shared_board();
    func_80046558_main(mb5ev_starGuideInModel->omObj1->model[0]);
    MBModelKill(mb5ev_starGuideInModel);
    MBModelDispOn(mb5_starGuideModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    MBGuideKill(data);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Process: the current player receives a star (99 at most).
void MB5Ev_StarGet(void) {
    Object *playerModel = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = MBPlayerGet(-1);
    Object *model;
    Vec camPos;
    f32 scale;
    f32 angle;
    s32 obj;
    s32 i;

    HuAudFXPlay(0x11B);
    model = MBModelCreate(0x1A, NULL);
    model->flags |= 4;
    func_800ECC54_shared_board(model);
    if (MBMasuLinkMasuIdGet(MBPlayerGet(-1)->clink, MBPlayerGet(-1)->cidx) == 0x4F) {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 35.0f;
    }

    obj = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(obj, 1.0f, 20.0f, 1.0f);
    func_8000D018_main(obj, 15.0f);
    func_8001C8A8_main(obj, 1);
    func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        func_8000D018_main(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        func_8000D018_main(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    func_8000D018_main(obj, scale * 15.0f);
    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    HuVecCopyXYZ(&camPos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&model->coords, &camPos, &model->coords, 40);

    for (i = 0; i < 40; i++) {
        func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8000D018_main(obj, scale * 15.0f);
        func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(model);
    func_8000D044_main(obj);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);
    if (mb5ev_starGetInBooEventF != 0) {
        func_8004A670_main(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star += 1;
    if (GwPlayer[GwSystem.current_player_index].star >= 100) {
        GwPlayer[GwSystem.current_player_index].star = 99;
    }

    MBPlayerMotionSet(-1, 6, 0);
    func_8004ACE0_main(0x262, GwSystem.current_player_index);
    if (mb5ev_starGetInBooEventF != 0) {
        HuPrcSleep(16);
        func_80003A70_main(D_800CDBC8_main);
        func_8004A918_main(0x6F);
        func_8004A880_main(0);
        HuPrcSleep(110);
        func_80003B70_main(D_800CDBC8_main, 0);
        func_8004A72C_main(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB5Ev_StarGet and waits for it.
void MB5Ev_StarGetStart(Object *arg) {
    Process *prc;

    mbItemBtnF = 0;
    prc = omAddPrcObj(MB5Ev_StarGet, 0x4800, 0, 0);
    prc->user_data = arg;
    HuPrcChildLink(HuPrcCurrentGet(), prc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Lets the current player look around the board, then restores the buttons.
void MB5_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Same, without touching the camera button or clearing the process status bit.
void MB5_MapScrollSimple(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// Opens the button help windows shown while choosing a direction.
void MB5_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb5_branchHelpWinA = func_800E210C_shared_board(0, 0x92, 1);
    mb5_branchHelpWinB = func_800E210C_shared_board(1, 0xA0, 1);
    mb5_branchHelpWinC = func_800E210C_shared_board(0xD, 0xAE, 1);
    mb5_branchHelpWinD = func_800E210C_shared_board(3, 0xBC, 1);
    mb5_branchHelpWinE = func_800E210C_shared_board(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Closes those help windows.
void MB5_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb5_branchHelpWinA);
    MBHelpWinKill(mb5_branchHelpWinB);
    MBHelpWinKill(mb5_branchHelpWinC);
    MBHelpWinKill(mb5_branchHelpWinD);
    MBHelpWinKill(mb5_branchHelpWinE);
}

const u8 mb5ev_choicePadBit[] = { 1, 2, 4, 8 };

// Shop item menu, answered by the player or by the computer.
s32 MB5_ShopItemChoiceGet(u8 *enabled) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb5ev_choicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comDelay = MB5_ComShopItemChoice();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < 9; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = func_8005E1D8_main(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Shop question menu, answered by the player or by the computer.
s32 MB5_ShopEnterChoiceGet(void) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb5ev_choicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comDelay = 1; // dead store; matches func_800FA104_shared_board
                comDelay = MB5_ComShopEnterChoice();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    func_8005E1D8_main(mbDlgWinId, 0, 1);
}

// Computer player: decides whether Boo should take coins, a star, or nothing.
void MB5_ComTeresaTypeDecide(void) {
    s32 i;
    s32 cur = GwSystem.current_player_index;

    for (i = 0; i < 4; i++) {
        if (i != cur && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i != 4) {
        if (GwPlayer[cur].coin >= 50) {
            if (MBRand(100.0f) < GwPlayer[cur].coin + 10) {
                mb5_comTeresaType = 1;
                if (GwPlayer[cur].star < 99) {
                    return;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (i != cur && GwPlayer[i].coin >= 5) {
            break;
        }
    }
    if (i != 4) {
        mb5_comTeresaType = 0;
    } else {
        mb5_comTeresaType = 2;
    }
}

// Computer player: also picks who Boo should take from.
void MB5_ComTeresaTargetDecide(void) {
    s32 playerByRank[MB_MAX_PLAYERS];
    s32 current;
    s32 target;
    s32 rank;
    s32 i;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        playerByRank[i] = -1;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        rank = MBPlayerStealRankGet(i);
        while (1) {
            if (playerByRank[rank] == -1) {
                break;
            }
            rank++;
        }
        playerByRank[rank] = i;
    }

    MB5_ComTeresaTypeDecide();

    if (mb5_comTeresaType == 1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].star != 0)) {
                mb5_comTeresaTarget = target;
                break;
            }
        }
    } else if (mb5_comTeresaType == 0) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].coin >= 5)) {
                mb5_comTeresaTarget = target;
                break;
            }
        }
    }

    if (i == MB_MAX_PLAYERS) {
        mb5_comTeresaType = 2;
    }
}

// Boo menu, answered by the player or by the computer.
s32 MB5_TeresaChoiceGet(u8 *enabled, s32 askPlayer, s32 cancelMode) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb5ev_choicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (askPlayer == 0) {
                    MB5_ComTeresaTargetDecide();
                    comDelay = mb5_comTeresaType + 1;
                } else {
                    comDelay = mb5_comTeresaTarget + 1;
                }
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    while (1) {
        i = func_8005E1D8_main(mbDlgWinId, i, cancelMode);
        if (cancelMode == 0) {
            if (i == -1) {
                return -1;
            }
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Boo menu: what to take.
s32 MB5_TeresaTypeChoiceGet(s32 enabled) {
    return MB5_TeresaChoiceGet(enabled, 0, 1);
}

// Boo menu: who to take from.
s32 MB5_TeresaPlayerChoiceGet(s32 enabled) {
    return MB5_TeresaChoiceGet(enabled, 1, 0);
}

// Entry 0: records that this is board index 4 (Creepy Cavern) and moves on to another overlay.
void MB5_BoardInit(void) {
    GwSystem.current_board_index = 4;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192U);
}

// Entry 1: sets up the board's saved state for a new game.
void MB5_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    GWBoardFlagSet(3);
    MB5Ev_StarShuffle();
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.wackyWatchUsedState = 0;
    GwSystem.boardData.halfWordBytes[0] = 0;
    MB5Ev_TollItemRoll();
    GwSystem.boardData.halfWordBytes[3] = 0;
    GwSystem.boardData.halfWordBytes[4] = 1;
    omOvlReturnEx(1);
}

void MBObjectSetup(s32 arg0, s16 arg1, s32 arg2, s32 unused);
void MBMasuBlockTblExtSet(s16 *arg0);
void MBMasuBlockTblSet(s16 *arg0);
void MBMasuStarSet(s32 arg0, s16 arg1);
void func_800EBDAC_shared_board(void);
void MBMasuArrowAngleAdd(f32 arg0);
f32 MBVecAngleGet(Vec *arg0);

// Sets up lights, item hooks, star places and the board's models.
void MB5_ObjectSetup(void) {
    Vec direction;
    SpaceData *space;
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(0xF, 0x23E, 0x11, 0);
    MBMasuBlockTblExtSet(mb5_masuBlockTblExt);
    MBMasuBlockTblSet(mb5_masuBlockTbl);
    MBMasuArrowAngleAdd(0.0f);
    space = MBMasuGet(0x93);
    MBVecDirGet(&space->coords, &MBMasuGet(0x94)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    MBMasuArrowAngleAdd(0.0f);
    MBMasuArrowAngleAdd(0.0f);
    space = MBMasuGet(0x76);
    MBVecDirGet(&space->coords, &MBMasuGet(0x77)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    MBMasuArrowAngleAdd(0.0f);
    MBItemHookSet(0, &MB5Ev_Teresa);
    MBItemHookSet(1, &MB5Ev_ItemMajinLamp);
    MBItemHookSet(9, &MB5Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB5Ev_ItemWarpBlock);
    MBItemHookSet(3, &MB5Ev_ItemRobBox);
    MBItemHookSet(4, &MB5Ev_KSuitStart);
    MBItemHookSet(5, &MB5Ev_KSuitEnd);
    MBItemHookSet(6, &MB5Ev_ItemKinoko);
    MBItemHookSet(7, &MB5Ev_ItemShake);
    MBItemHookSet(8, &MB5Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB5Ev_ItemNKinoko);
    MBItemHookSet(0xB, &MB5Ev_ItemRKinoko);
    MBItemHookSet(0xE, &MB5Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB5Ev_ItemKoopaPhone);
    MBItemHookSet(0x10, &MB5Ev_ItemStarYoke);
    MBItemHookSet(0x11, &MB5Ev_ItemKeyManUse);
    MBItemHookSet(0x12, &MB5Ev_ItemNullUse);
    MBItemHookSet(0x13, &MB5Ev_ItemExchangeBox);
    MBItemHookSet(0x14, &MB5Ev_ItemGambleCoin);
    MBItemHookSet(0x15, &MB5Ev_ItemAfter5);
    MBItemHookSet(0xC, &MB5Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB5Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(MB5_ComItemDecide);

    for (i = 0; i < 8; i++) {
        MBMasuStarSet(i, mb5ev_starGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB5Ev_StarNextPos();
    }

    MB5Ev_StarMasuInit();
    MB5_StarGuideCreateAll();
    MB5_TeresaGuideCreateAll();
    MB5_BankCoinCreateAll();
    MB5_KeyGateCreateAll();
    MB5_KeyGateMapIconSet();
    MB5_ShopMapIconSet();
    MB5Ev_StatusMarkCreateAll();
    func_800EBDAC_shared_board();
    omAddPrcObj(MB5Ev_TollObjProc, 0x4800, 0, 0);
    omAddPrcObj(MB5_CartPlatformProc, 0x4800, 0, 0);
}

// Entry 2: starts the board normally, with its music and space events.
void MB5_Create(void) {
    HuAudSeqPlay(0x1c);
    D_800CE198_main = 0x1c;
    func_800F8D6C_shared_board(0x1c);
    Hu3DCamInit(2);
    MB5_ObjectSetup();
    MBMasuEventTblAdd(mb5ev_eventTbl1);
    MBMasuEventTblAdd(mb5ev_eventTbl2);
    MBHatenaFuncSet(MB5Ev_Hatena);
    MBMasuEventTblAdd(mb5ev_eventTbl3);
    MBMasuEventTblAdd(mb5ev_eventTbl4);
    MBStart(0);
}

// Entry 3: rebuilds the board when play comes back to it.
void MB5_BoardReload(void) {
    Hu3DCamInit(1U);
    MB5_ObjectSetup();
    MBStart(1U);
}

// Creates the guide that stands at star place i.
void MB5_StarGuideCreate(s16 index) {
    Object *obj;

    if (mb5_starGuideModel[index] != NULL) {
        return;
    }
    obj = MBModelCreate(0x3A, NULL);
    func_800461B4_main(obj->omObj1->model[0]);
    if (mb5_starGuideModelBase == NULL) {
        mb5_starGuideModelBase = obj;
    }
    mb5_starGuideModel[index] = obj;
    obj->flags |= 2;
    HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->velocity.x = 10.0f;
    mb5_starGuideEffProc[index] = func_800EDB98_shared_board(obj, 6.0f, 2.0f);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb5_starGuideModelMasu[index])->coords);
    func_800D771C_shared_board(0xB, obj, mb5_starGuideMapIconOfs[index][0], mb5_starGuideMapIconOfs[index][1]);
}

// Kills the guides' effect processes.
void MB5_StarGuideEffKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (mb5_starGuideEffProc[i] != NULL) {
            omDelPrcObj(mb5_starGuideEffProc[i]);
            mb5_starGuideEffProc[i] = NULL;
        }
    }
}

// Creates a guide at every star place whose flag is clear.
void MB5_StarGuideCreateAll(void) {
    s32 i;

    mb5_starGuideModelBase = NULL;
    for (i = 0; i < 8; i++) {
        mb5_starGuideModel[i] = NULL;
        mb5_starGuideEffProc[i] = NULL;
        MBKinokoEffKillHookSet(MB5_StarGuideEffKill);
        if (GWBoardFlagCheck(mb5_starGuideHideFlag[i]) == 0) {
            MB5_StarGuideCreate(i);
        }
    }
}

// Creates Boo at his space.
void MB5_TeresaGuideCreate(s16 index) {
    Object *obj;

    if (mb5_teresaModel[index] != NULL) {
        return;
    }
    if (mb5_teresaModelBase == NULL) {
        obj = MBModelCreate(0xA, NULL);
        func_8001FA68_main(obj->omObj1->model[0]);
        func_8001FA68_main(obj->omObj2->model[0]);
        mb5_teresaModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb5_teresaModelBase);
    }
    MBModelDispOff(obj);
    mb5_teresaModel[index] = obj;
    obj->flags |= 2;
    obj->velocity.x = 15.0f;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb5_teresaMasu[index])->coords);
    func_800D771C_shared_board(0xA, obj, mb5_teresaMapIconOfs[index][0], mb5_teresaMapIconOfs[index][1]);
}

void MB5_TeresaGuideCreateAll(void) {
    s32 i;

    mb5_teresaModelBase = 0;
    for (i = 0; i < 1; i++) {
        mb5_teresaModel[i] = 0;
        MB5_TeresaGuideCreate(i);
    }
}

// Shows one coin model per 10 coins in the bank, up to 5 at each bank.
void MB5_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb5_bankCoinModel[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb5_bankCoinModel[(bank * 5) + i]);
        }
    }
}

// Creates one of the 10 bank coin models.
void MB5_BankCoinCreate(s16 index) {
    Object *obj;

    if (mb5_bankCoinModel[index] != NULL) {
        return;
    }
    if (mb5_bankCoinModelBase == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        mb5_bankCoinModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb5_bankCoinModelBase);
    }
    mb5_bankCoinModel[index] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb5_bankCoinMasu[index / 5])->coords);
    HuVecAdd(&obj->coords, &mb5_bankCoinOfs[index % 5], &obj->coords);
    obj->omObj1->rot.x = mb5_bankCoinRot[index % 5].x;
    obj->omObj1->rot.z = mb5_bankCoinRot[index % 5].z;
    MBModelDispOff(obj);
}

void MB5_BankCoinCreateAll(void) {
    s32 i;

    mb5_bankCoinModelBase = NULL;
    for (i = 0; i < 10; i++) {
        mb5_bankCoinModel[i] = NULL;
        MB5_BankCoinCreate(i);
    }
    MB5_BankCoinUpdate();
}

// Creates one of the two skeleton key gates.
void MB5_KeyGateCreate(s16 index) {
    Object *obj;
    SpaceData *space;
    char pad[4];

    if (mb5_keyGateModel[index] == NULL) {
        if (mb5_keyGateModelBase == NULL) {
            obj = MBModelCreate(mb5_keyGateModelByBoard[GwSystem.current_board_index][0],
                                mb5_keyGateMotionByBoard[GwSystem.current_board_index]);
            MBModelTempAllocFree(obj);
            mb5_keyGateModelBase = obj;
        } else {
            obj = MBModelLinkCreate(mb5_keyGateModelBase);
        }
        mb5_keyGateModel[index] = obj;
        obj->flags |= 2;
        func_8001C814_main(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb5_keyGateMasu[index])->coords);

        space = MBMasuGet(mb5_keyGateDirMasu[index][0]);
        MBVecDirGet(&MBMasuGet(mb5_keyGateDirMasu[index][1])->coords,
                    &space->coords, &obj->rot);
        func_800D771C_shared_board(0xC, obj,
                                   mb5_keyGateModelIconOfs[index][0],
                                   mb5_keyGateModelIconOfs[index][1]);
    }
}

void MB5_KeyGateCreateAll(void) {
    s32 i;

    mb5_keyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        mb5_keyGateModel[i] = 0;
        MB5_KeyGateCreate(i);
    }
}

// Process: plays the gate's second sound after a delay.
void MB5Ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb5_keyGateOpenSfx2Delay[GwSystem.current_board_index]);
    HuAudFXPlay((s16)mb5_keyGateOpenSfx2[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate with the given motion and sounds.
void MB5Ev_KeyGateOpen(s32 gate, s32 motion) {
    MBMotionSet(mb5_keyGateModel[gate], motion - 1, 0);
    func_8001C814_main(mb5_keyGateModel[gate]->omObj1->model[0], 5, 0);
    if (mb5_keyGateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb5_keyGateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb5_keyGateOpenSfx2[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB5Ev_KeyGateSoundProc, 0x1000, 0, 0);
    }
}

// Process: closes a gate after a delay that depends on the walking speed.
void MB5Ev_KeyGateCloseProc(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 gate = (s32)HuPrcCurrentGet()->user_data;
    s32 sleepTime;

    switch (system->walk_speed) {
        case 0:
            HuPrcSleep(5);
            break;
        case 1:
            HuPrcSleep(10);
            break;
        default:
            HuPrcSleep(15);
            break;
    }

    func_8001C814_main(mb5_keyGateModel[gate]->omObj1->model[0], 1, 4);

    if (mb5_keyGateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb5_keyGateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

void MB5Ev_KeyGateCloseStart(s32 gate) {
    Process *process = omAddPrcObj(MB5Ev_KeyGateCloseProc, 0x1000, 0, 0);

    process->user_data = (void *)gate;
}

// Adds the map icons for the gates.
void MB5_KeyGateMapIconSet(void) {
    s32 i;

    mb5_keyGateModelBase = 0;
    for (i = 0; i < 2; i++) {
        func_800D7790_shared_board(8, &MBMasuGet(mb5_keyGateIconMasu[i])->coords,
                                   mb5_keyGateMapIconOfs[i][0], mb5_keyGateMapIconOfs[i][1]);
    }
}

// Adds the map icons for the two shop spaces.
void MB5_ShopMapIconSet(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_800D7790_shared_board(9, &MBMasuGet(mb5_shopIconMasu[i])->coords,
                                   mb5_shopMapIconOfs[i][0], mb5_shopMapIconOfs[i][1]);
    }
}

// Returns 1 if the current player does not hold the item the toll asks for.
s32 MB5Ev_TollItemLacked(void) {
    s32 ret = 1;
    s32 i;
    s32 item;

    for (i = 0; i < 3; i++) {
        item = GwPlayer[GwSystem.current_player_index].itemNo[i];
        switch (GwSystem.boardData.halfWordBytes[2]) {
            case 0:
                if (item == 1) {
                    ret = 0;
                }
                break;
            case 1:
                if (item == 0) {
                    ret = 0;
                }
                break;
            case 2:
                if (item == 2) {
                    ret = 0;
                }
                break;
        }
    }
    return ret;
}

// Sets the next space when the player came from the given space.
void MB5Ev_Redirect(s32 masu, s32 nextLink, s32 nextIdx) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == masu) {
        MBMoveNextMasuSet(-1, (s16)nextLink, (s16)nextIdx);
    }
}

// Shows the junction only to a player walking backwards.
void MB5Ev_BranchRevOnly(s16 (*spaces)[3], s32 *count, void **list) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB5Ev_BranchMain(spaces, count, list);
    }
}

void MB5Ev_BranchMerge(void) {
    MBMoveNextMasuSet(-1, 1, 2);
}

void MB5Ev_RedirectFrom12(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x6c) {
        MBMoveBackMasuSet(-1, 1, 2);
    }
}

// Junction handled when coming from a particular space.
void MB5Ev_Junction61(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x2A && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 3, 0);
        player->rev &= ~1;
    } else {
        MB5Ev_BranchMain(mb5ev_junction61Masu, mb5ev_junction61Link, mb5ev_junction61Tree);
    }
    omDelPrcObj(NULL);
}

// Junction 1: the current player chooses a direction.
void MB5Ev_Branch1(void) {
    MB5Ev_BranchMain(mb5ev_branch1Masu, mb5ev_branch1Link, mb5ev_branch1Tree);
    omDelPrcObj(NULL);
}

// Junction 2. The toll comes first unless the player arrived from space 0x8D.
void MB5Ev_Branch2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8d) {
        MB5Ev_Toll();
    } else {
        MB5Ev_BranchMain(mb5ev_branch2Masu, mb5ev_branch2Link, mb5ev_branch2Tree);
    }
    omDelPrcObj(NULL);
}

void MB5Ev_Branch3(void) {
    MB5Ev_BranchMain(mb5ev_branch3Masu, mb5ev_branch3Link, mb5ev_branch3Tree);
    omDelPrcObj(NULL);
}

void MB5Ev_Branch4(void) {
    MB5Ev_BranchMain(mb5ev_branch4Masu, mb5ev_branch4Link, mb5ev_branch4Tree);
    omDelPrcObj(NULL);
}

void MB5Ev_Branch5(void) {
    MB5Ev_BranchMain(mb5ev_branch5Masu, mb5ev_branch5Link, mb5ev_branch5Tree);
    omDelPrcObj(NULL);
}

void MB5Ev_Branch6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x61 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 0xF, 0);
        player->rev &= ~1;
    } else {
        MB5Ev_BranchMain(mb5ev_branch6Masu, mb5ev_branch6Link, mb5ev_branch6Tree);
    }
    omDelPrcObj(NULL);
}

// Junction 7. The toll comes first unless the player arrived from space 0x8A.
void MB5Ev_Branch7(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8a) {
        MB5Ev_Toll();
    } else {
        MB5Ev_BranchMain(mb5ev_branch7Masu, mb5ev_branch7Link, mb5ev_branch7Tree);
    }
    omDelPrcObj(NULL);
}

void MB5Ev_BranchRev1(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev1Masu, mb5ev_branchRev1Link, mb5ev_branchRev1Tree);
}

void MB5Ev_BranchRev2(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev2Masu, mb5ev_branchRev2Link, mb5ev_branchRev2Tree);
}

void MB5Ev_BranchRev3(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev3Masu, mb5ev_branchRev3Link, mb5ev_branchRev3Tree);
}

void MB5Ev_BranchRev4(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev4Masu, mb5ev_branchRev4Link, mb5ev_branchRev4Tree);
}

void MB5Ev_BranchRev5(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev5Masu, mb5ev_branchRev5Link, mb5ev_branchRev5Tree);
}

void MB5Ev_BranchRev6(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev6Masu, mb5ev_branchRev6Link, mb5ev_branchRev6Tree);
}

void MB5Ev_BranchRev7(void) {
    MB5Ev_BranchRevOnly(mb5ev_branchRev7Masu, mb5ev_branchRev7Link, mb5ev_branchRev7Tree);
}

void MB5Ev_Redirect1(void) {
    MB5Ev_Redirect(0x1C, 4, 9);
}

void MB5Ev_Redirect2(void) {
    MB5Ev_Redirect(0x96, 4, 9);
}

void MB5Ev_Redirect3(void) {
    MB5Ev_Redirect(0x1F, 3, 0);
}

// Junction for a player walking backwards, otherwise a redirect.
void MB5Ev_BranchRev8(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB5Ev_BranchMain(mb5ev_branchRev8Masu, &mb5ev_branchRev8Link, mb5ev_branchRev8Tree);
    } else {
        MB5Ev_Redirect(0x58, 1, 9);
    }
}

void MB5Ev_Redirect4(void) {
    MB5Ev_Redirect(0x23, 3, 4);
}

void MB5Ev_Redirect5(void) {
    MB5Ev_Redirect(0x8C, 3, 4);
}

void MB5Ev_Redirect6(void) {
    MB5Ev_Redirect(0x70, 0xE, 0x10);
}

void MB5Ev_Redirect7(void) {
    MB5Ev_Redirect(0x28, 0xE, 4);
}

void MB5Ev_Redirect8(void) {
    MB5Ev_Redirect(0x12, 0xE, 0x10);
}

void MB5Ev_Redirect9(void) {
    MB5Ev_Redirect(0x13, 4, 3);
}

void MB5Ev_Redirect10(void) {
    MB5Ev_Redirect(0x73, 1, 9);
}

void MB5Ev_TollUnlessFrom8B(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8b) {
        MB5Ev_Toll();
    }
}

// Redirect, then check whether to offer the cart ride.
void MB5Ev_RedirectCart1(void) {
    MB5Ev_Redirect(0x54, 0x10, 0x11);
    MB5Ev_CartRideCheck();
}

void MB5Ev_Redirect11(void) {
    MB5Ev_Redirect(0x56, 0x10, 4);
}

void MB5Ev_Redirect12(void) {
    MB5Ev_Redirect(0x38, 0x10, 0x11);
}

// Redirect, then check whether to offer the cart ride.
void MB5Ev_RedirectCart2(void) {
    MB5Ev_Redirect(0x5E, 9, 0xC);
    MB5Ev_CartRideCheck();
}

void MB5Ev_Redirect13(void) {
    MB5Ev_Redirect(0x5F, 0xF, 2);
}

void MB5Ev_Redirect14(void) {
    MB5Ev_Redirect(0x44, 9, 0xC);
}

void MB5Ev_Redirect15(void) {
    MB5Ev_Redirect(0x4A, 0xB, 6);
}

void MB5Ev_Redirect16(void) {
    MB5Ev_Redirect(0x8A, 0x10, 0);
}

void MB5Ev_Redirect17(void) {
    MB5Ev_Redirect(0x5A, 0xF, 4);
}

void MB5Ev_Redirect18(void) {
    MB5Ev_Redirect(0x5C, 9, 4);
}

void MB5Ev_Redirect19(void) {
    MB5Ev_Redirect(0x87, 0xB, 6);
}

void MB5Ev_TollUnlessFrom8C(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x8c) {
        MB5Ev_Toll();
    }
}

// Skeleton key gate: offers to use a key, then sends the player through or around.
void MB5Ev_KeyGate(void) {
    GW_PLAYER *player;
    Process *proc;
    UnkVibrateProcess *vib;
    s32 masu;
    s32 ret;
    s32 blocked = 1;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    switch (masu) {
        case 0x74:
        case 0x88:
            switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
                case 0x75:
                    MBMoveNextMasuSet(-1, 0x10, 7);
                    omDelPrcObj(NULL);
                    return;
                case 0x89:
                    MBMoveNextMasuSet(-1, 0xE, 5);
                    omDelPrcObj(NULL);
                    return;
            }
            break;
        case 0x73:
        case 0x87:
            switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
                case 0x75:
                case 0x89:
                    omDelPrcObj(NULL);
                    return;
            }
            break;
    }
    MBPlayerMotionSet(-1, -1, 2);

    if (MBItemFind(system->current_player_index, ITEM_SKELETON_KEY) != -1) {
        func_800DBEC0_shared_board(system->current_player_index);
        switch (masu) {
            case 0x73:
            case 0x74:
                func_800ED20C_shared_board(-1, 8, 0x75);
                break;
            default:
                func_800ED20C_shared_board(-1, 8, 0x89);
        }

        proc = HuPrcCurrentGet();
        HuPrcChildLink(proc, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        MBPlayerVibrate(-1, 1);

        while (1) {
            MBDlgWinCreate(0x38, 0x4103);
            ret = MB5Ev_ChoiceGet(2, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            switch (ret) {
                case 0:
                    MBDlgWinExec(0x38, 0x4104);
                    GwPlayer[system->current_player_index]
                        .itemNo[MBItemFind(system->current_player_index, ITEM_SKELETON_KEY)] = ITEM_NONE;

                    MBItemRemoveEmpty(GwSystem.current_player_index);
                    MBStatusItemIconSprReinit(-1);

                    switch (masu) {
                        case 0x73:
                            MB5Ev_KeyGateOpen(0, 0);
                            break;
                        case 0x74:
                            MB5Ev_KeyGateOpen(0, 1);
                            break;
                        case 0x87:
                            MB5Ev_KeyGateOpen(1, 0);
                            break;
                        default:
                            MB5Ev_KeyGateOpen(1, 1);
                            break;
                    }
                    blocked = 0;
                    vib = MBPlayerVibrateObjCreate(-1, 2, 5);
                    HuPrcSleep(0x14);
                    MBPlayerVibrateObjKill(vib);
                    break;
                case 1:
                    MBDlgWinExec(0x38, 0x4105);
                    break;
                case 2:
                    MB5_MapScroll();
                    continue;
            }
            break;
        }
        func_800DB884_shared_board(system->current_player_index);
        proc = HuPrcCurrentGet();
        HuPrcChildLink(proc, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    } else {
        MBDlgWinExec(-1, 0x4106);
    }

    if (blocked != 0) {
        switch (masu) {
            case 0x73:
                MBMoveNextMasuSet(-1, 7, 0);
                player->rev |= 1;
                break;
            case 0x74:
                MBMoveNextMasuSet(-1, 0x10, 7);
                player->rev &= ~1;
                break;
            case 0x87:
                MBMoveNextMasuSet(-1, 0xD, 0);
                player->rev |= 1;
                break;
            default:
                MBMoveNextMasuSet(-1, 0xE, 5);
                player->rev &= ~1;
                break;
        }
    }
    omDelPrcObj(NULL);
}

// Empty.
void MB5Ev_BankEnd(void) {
}

// Empty.
void MB5Ev_Empty(void) {
}

// Empty.
void MB5Ev_TeresaEnd(void) {
}

// Menu answered by the player or the computer. The first argument says how the computer picks.
s32 MB5Ev_ChoiceGet(s32 comMode, s32 comChoice) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb5ev_choicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                switch (comMode) {
                    case 0:
                        comDelay = func_800EF0D8_shared_board(0) + 1;
                        break;
                    case 1:
                        comDelay = func_800EF0D8_shared_board(1) + 1;
                        break;
                    case 2:
                        comDelay = comChoice + 1;
                        break;
                    default:
                        comDelay = MBComTreeExec((void *)comMode) + 1;
                        break;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    return func_8005E1D8_main(mbDlgWinId, 0, 1);
}

// Shows a message in a window and closes it.
void MB5Ev_MesWinShow(s16 winType, s32 mesId, s16 winArg, s32 playerIndex) {
    s16 size[2];
    s16 winId;

    func_80060394_main(1, size, mesId);
    winId = MBWinCreate(winType, size, winArg);
    mbDlgWinId = winId;
    func_8005B43C_main(winId, mesId, -1, -1);
    func_80061388_main(winId);
    func_800EBF98_shared_board(winId, playerIndex);
    func_80061A5C_main(winId, 0);
    func_8005F364_main(winId);
}

// Process: keeps the selected item icon hidden.
void MB5Ev_ItemHideLoop(void) {
    while (TRUE) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// Star space: sells a star for 20 coins.
void MB5Ev_StarMasu(void) {
    GW_SYSTEM *loc;
    s16 spaceIdx;
    s16 choice;

    spaceIdx = MBMasuCurGet();
    loc = &GwSystem;
    spaceIdx = MB5Ev_StarCheck(spaceIdx);
    if (spaceIdx == 1) {
        func_800DBEC0_shared_board(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        func_800ED20C_shared_board(-1, 8, MB5Ev_StarGuideMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuAudFXPlay(0x159);

        if (GwPlayer[loc->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
        }

        if (GwPlayer[loc->current_player_index].star >= 99) {
            MBDlgWinExec(0x16, 0x4804);
        } else {
            if (GwPlayer[loc->current_player_index].coin >= 20) {
            purchaseMenu:
                MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
                choice = MB5Ev_ChoiceGet(2, 0);
                MBDlgWinClose();
                MBDlgWinKill();

                switch (choice) {
                    case 0:
                        MBCoinChangeCreate(loc->current_player_index, -20);
                        MBCoinTakeCreate(loc->current_player_index, -20);
                        HuPrcSleep(30);
                        MBDlgWinExec(0x16, 0x4802);
                        if (D_800A12D0_main != 0) {
                            func_8004A950_main();
                            func_800039A4_main(D_800C9930_main, 60);
                            D_800C9930_main = -1;
                        } else {
                            HuAudSeqFadeOut(0x5A);
                        }
                        MB5Ev_StarGetStart(mb5_starGuideModelBase);
                        HuPrcSleep(30);
                        func_800EDA58_shared_board();
                        func_800FF7F0_shared_board(2);
                        MB5Ev_Empty();
                        return;
                    case 1:
                        if (D_800A12D0_main != 0) {
                            func_800039A4_main(D_800C9930_main, 60);
                            func_80003310_main(D_800CE198_main);
                            func_8004A670_main(0);
                            func_8004A72C_main(0x5A);
                            D_800C9930_main = -1;
                        }
                        MBDlgWinExec(0x16, 0x4803);
                        func_800DB884_shared_board(loc->current_player_index);
                        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                        HuPrcChildWait();
                        MB5Ev_Empty();
                        return;
                    case 2:
                        MB5_MapScroll();
                        goto purchaseMenu;
                    default:
                        MB5Ev_Empty();
                        return;
                }
            } else {
                MBDlgWinExec(0x16, 0x4801);
            }
        }

        if (D_800A12D0_main != 0) {
            func_800039A4_main(D_800C9930_main, 60);
            func_80003310_main(D_800CE198_main);
            func_8004A670_main(0);
            func_8004A72C_main(0x5A);
            D_800C9930_main = -1;
        }

        func_800DB884_shared_board(loc->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }

    MB5Ev_Empty();
}

// Bank space: pay 5 coins when passing, or collect the bank when landing.
void MB5Ev_BankMasu(void) {
    Object *model;
    Object *effectModel;
    SpaceData *spaceA;
    SpaceData *spaceB;
    GW_SYSTEM *sys;
    Vec *vec;
    s16 mgId;
    s32 choice;
    s32 flag;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 sp38;
    char sp20[0x10];
    char sp30[0x10];
    Vec sp40;

    flag = 0;
    mgId = MBMasuCurGet();
    sys = &GwSystem;
    spaceA = NULL;
    spaceB = NULL;
    if (func_800DCD9C_shared_board(sys->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (mgId) {
        case 0x21:
            func_800ED20C_shared_board(-1, 8, 0x6D);
            spaceA = MBMasuGet(0x6D);
            spaceB = MBMasuGet(0x21);
            break;
        case 0x45:
            func_800ED20C_shared_board(-1, 8, 0x79);
            spaceA = MBMasuGet(0x79);
            spaceB = MBMasuGet(0x45);
            break;
    }

    HuPrcSleep(8);
    if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
        func_800DBEC0_shared_board(sys->current_player_index);
    }
    HuAudFXPlay(0x114);

    model = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(model);
    vec = &sp40;
    HuVecSubtract(vec, &spaceB->coords, &spaceA->coords);
    MBVecNormalize(vec);
    HuVecCopy3F(&model->rot, vec);
    model->scale.y = 0.0f;
    HuVecCopy3F(&model->coords, &spaceA->coords);
    MBMotionSet(model, -1, 1);
    func_800D9A40_shared_board(model);

    effectModel = MBModelCreate(0x35, mb5ev_bankMotionTbl);
    MBModelTempAllocFree(effectModel);
    HuVecCopy3F(&effectModel->rot, vec);
    HuVecCopy3F(&effectModel->coords, &spaceA->coords);
    effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 0.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        sp38 = sindf(angle) * speed;
        model->scale.x = sp38 * scaleK + scaleBase;
        sp38 = sindf(angle) * speed;
        model->scale.z = sp38 * scaleK + scaleBase;
        HuPrcVSleep();
    }

    if (50.0f < angle) {
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        do {
            model->scale.y = sindf(angle) * speed;
            sp38 = sindf(angle) * speed;
            model->scale.x = sp38 * scaleK + scaleBase;
            sp38 = sindf(angle) * speed;
            model->scale.z = sp38 * scaleK + scaleBase;
            HuPrcVSleep();
            angle -= scaleStep;
        } while (50.0f < angle);
    }

    model->scale.z = model->scale.x = model->scale.y = 1.0f;
    func_800D9A40_shared_board(effectModel);

    if (MBItemFind(-1, 0xF) != -1) {
    dialogLoop:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        choice = MB5Ev_ChoiceGet((s32)mb5ev_bankComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                flag = 1;
                break;
            case 2:
                MB5_MapScroll();
                goto dialogLoop;
        }
    }

    MBMotionSet(model, -1, 0);
    func_8001C92C_main(model->omObj1->model[0], 1.2f);
    while (MBMotionCheck(model) == 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x259);
    MBMotionSet(effectModel, 0, 0);
    while (MBMotionCheck(effectModel) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(effectModel, -1, 2);

    if (flag != 0) {
        sprintf(sp20, "%d", GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)sp20, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, 0, 0, 0, 0, 0);
        }
        func_800EC9DC_shared_board();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB5Ev_KoopaKard();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
            GwPlayer[sys->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
            MBItemRemoveEmpty(sys->current_player_index);
            MBStatusItemIconSprReinit(sys->current_player_index);
        }

        if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
            func_800DB884_shared_board(sys->current_player_index);
        }
    } else {
        if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
            if ((GwPlayer[sys->current_player_index].coin != 0) && (GwPlayer[sys->current_player_index].coin < 5)) {
                sprintf(sp20, "%d", GwPlayer[sys->current_player_index].coin);
                sprintf(sp30, "%d", GwSystem.bank_coins + GwPlayer[sys->current_player_index].coin);
                MBDlgWinInsertCreate(2, 0x1201, (s32)sp20, (s32)sp30, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += GwPlayer[sys->current_player_index].coin;
                MB5_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                MBCoinTakeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                HuPrcSleep(30);
                func_800EC6A8_shared_board();
            } else if (GwPlayer[sys->current_player_index].coin == 0) {
                sprintf(sp20, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1202, (s32)sp20, 0, 0, 0, 0);
            } else {
                sprintf(sp20, "%d", GwSystem.bank_coins + 5);
                MBDlgWinInsertCreate(2, 0x1200, (s32)sp20, 0, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += 5;
                MB5_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -5);
                MBCoinTakeCreate(sys->current_player_index, -5);
                HuPrcSleep(30);
                func_800EC6A8_shared_board();
            }
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
            func_800DB884_shared_board(sys->current_player_index);
            HuPrcSleep(10);
        } else {
            if (GwSystem.bank_coins != 0) {
                sprintf(sp20, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1203, (s32)sp20, 0, 0, 0, 0);
                func_800EC9DC_shared_board();
                MBDlgWinClose();
                MBCoinChangeCreate(sys->current_player_index, GwSystem.bank_coins);
                MBCoinTakeCreate(sys->current_player_index, GwSystem.bank_coins);
                GwSystem.bank_coins = 0;
                MB5_BankCoinUpdate();
                MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
                MBPlayerMotionSet(-1, 5, 0);
                func_8004ACE0_main(0x274, sys->current_player_index);
                HuPrcSleep(30);
                MBPlayerMotionSet(-1, -1, 2);
                func_800EC6A8_shared_board();
                func_800EC9DC_shared_board();
                MBDlgWinClose();
                MBDlgWinKill();
            } else {
                MBDlgWinExec(2, 0x1204);
            }
        }
    }

    HuAudFXPlay(0x115);
    MBMotionSet(model, -1, 4);
    func_8001C92C_main(model->omObj1->model[0], 1.2f);
    func_8001C6A8_main(
        model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
    while (func_800D9E80_shared_board(model) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 50.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        sp38 = sindf(angle) * speed;
        model->scale.x = sp38 * scaleK + scaleBase;
        sp38 = sindf(angle) * speed;
        model->scale.z = sp38 * scaleK + scaleBase;
        HuPrcVSleep();
    }

    angle = 90.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 0.0f;
    for (; scaleLimit < angle; angle -= scaleStep) {
        model->scale.y = sindf(angle) * speed;
        sp38 = sindf(angle) * speed;
        model->scale.x = sp38 * scaleK + scaleBase;
        sp38 = sindf(angle) * speed;
        model->scale.z = sp38 * scaleK + scaleBase;
        HuPrcVSleep();
    }

    model->scale.y = 0;
    model->scale.x = 0;
    model->scale.z = 0;
    MBModelKill(model);
    MBModelKill(effectModel);
    MB5Ev_BankEnd();
}

// Returns the position of an item in the shop's current list, or -1.
s32 MB5Ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb5ev_shopItemEnabled[i] != 0) {
            if (mb5ev_shopItemList[mb5ev_shopCurShop]
                              [mb5ev_shopCurList][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Returns how many items the shop's current list has.
s32 MB5Ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb5ev_shopItemList[mb5ev_shopCurShop]
                          [mb5ev_shopCurList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process: squashes and stretches an item sprite.
void MB5Ev_ShopItemSprBounce(void) {
    s32 sprite = (s32)HuPrcCurrentGet()->user_data;
    f32 angle;
    f32 scaleX;

    MBPlayerGet(GwSystem.current_player_index);
    MBPlayerVibrate(-1, 2);
    HuAudFXPlay(0x15A);
    for (angle = 0.0f; angle < 180.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 1.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.5f);
        HuPrcVSleep();
    }
    for (; angle < 360.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 0.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.25f);
        HuPrcVSleep();
    }
    HuSprScaleSet(sprite, 0, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// Item shop. Also used by the shop phone item.
void MB5Ev_ShopMasu(void) {
    GW_SYSTEM *system = &GwSystem;
    SpaceData *spaceA;
    SpaceData *spaceB;
    Object *model;
    Object *playerObj;
    Unk3 *helpWin;
    void *data;
    Process *prc;
    u8 enabled[9];
    u8 itemFlags[6][4];
    Vec sp48;
    s32 dlgWin;
    s16 shopIdx;
    s32 flag2;
    s32 id;
    s32 slot;
    s32 row;
    s32 row2;
    s32 sel;
    s32 choice;
    s32 count;
    s32 item;
    s8 *itemPtr;
    s8(*shopTable)[5][7];
    s8(*shopItems)[7];
    s32 timer;
    s32 randVal;
    s32 i;
    s32 j;
    s32 grp;
    s32 grp2;
    s16 spriteId;
    s32 spriteId2;
    s16 sprY;
    s16 masuId;
    s16 camMasu;
    GW_PLAYER *player;
    Object *effectModel;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 sp38;
    f32 scale;
    player = MBPlayerGet(-1);
    spaceA = NULL;
    spaceB = NULL;
    model = NULL;
    effectModel = NULL;
    MBPlayerMotionSet(-1, -1, 2);

    masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    switch (masuId) {
        case 0x93:
            camMasu = 0x94;
            spaceA = MBMasuGet(0x94);
            spaceB = MBMasuGet(0x93);
            mb5ev_shopSide = 0;
            break;
        case 0x76:
            camMasu = 0x77;
            spaceA = MBMasuGet(0x77);
            spaceB = MBMasuGet(0x76);
            mb5ev_shopSide = 1;
            break;
        default:
            camMasu = -1;
            break;
    }

    if (camMasu != -1) {
        func_800ED20C_shared_board(-1, 8, camMasu);
        HuPrcSleep(8);
    }
    func_800DBEC0_shared_board(system->current_player_index);

    switch (GwSystem.forceShopHost) {
        case 0:
            shopIdx = !MBRandCheck100(0x42);
            break;
        case 1:
            shopIdx = 0;
            break;
        default:
            shopIdx = 1;
            break;
    }

    dlgWin = 3;
    if (shopIdx != 0) {
        dlgWin = 5;
    }

    if (camMasu != -1) {
        flag2 = (shopIdx << 1) >> 1;
        id = (-shopIdx & 0x31) | 0x30;
        HuAudFXPlay(0x114);
        model = MBModelCreate(id, NULL);
        MBModelTempAllocFree(model);
        HuVecSubtract(&sp48, &spaceB->coords, &spaceA->coords);
        MBVecNormalize(&sp48);
        HuVecCopy3F(&model->rot, &sp48);
        model->scale.y = 0.0f;
        MBMotionSet(model, -1, 1);
        func_800D9A40_shared_board(model);
        HuVecCopy3F(&model->coords, &spaceA->coords);

        if (flag2 != 0) {
            effectModel = MBModelCreate(0x39, mb5ev_shopMotionTblB);
        } else {
            effectModel = MBModelCreate(0x1B, mb5ev_shopMotionTblA);
        }
        MBModelTempAllocFree(effectModel);
        HuVecCopy3F(&effectModel->rot, &sp48);
        HuVecCopy3F(&effectModel->coords, &spaceA->coords);
        effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 0.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            sp38 = sindf(angle) * speed;
            model->scale.x = sp38 * scaleK + scaleBase;
            sp38 = sindf(angle) * speed;
            model->scale.z = sp38 * scaleK + scaleBase;
            HuPrcVSleep();
        }

        for (; 50.0f < angle; angle -= scaleStep) {
            scaleK = 0.2f;
            scaleBase = 0.8f;
            scaleStep = 11.25f;
            model->scale.y = sindf(angle) * speed;
            sp38 = sindf(angle) * speed;
            model->scale.x = sp38 * scaleK + scaleBase;
            sp38 = sindf(angle) * speed;
            model->scale.z = sp38 * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = model->scale.x = model->scale.z = 1.0f;
        func_800D9A40_shared_board(effectModel);
        MBMotionSet(model, -1, 0);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, 0, 0);

        if (shopIdx != 0) {
            HuAudFXPlay(0x2A0);
        } else {
            if (GwPlayer[system->current_player_index].coin < 5 || MBItemFindEmpty(system->current_player_index) == -1) {
                HuAudFXPlay(0x29A);
            } else if (system->current_turn != system->total_turns) {
                HuAudFXPlay(0x298);
            } else {
                HuAudFXPlay(0x29A);
            }
        }

        while (MBMotionCheck(effectModel) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, -1, 2);
    }

    if (system->current_turn == system->total_turns) {
        MBDlgWinExec(dlgWin, mb5ev_shopLastTurnMes[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb5ev_shopFullMes[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb5ev_shopNoCoinMes[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb5ev_shopWelcomeMes[shopIdx]);
    choice = MB5_ShopEnterChoiceGet();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb5ev_shopListByTurnRank[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb5ev_shopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb5ev_shopItemList[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb5ev_shopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb5ev_shopItemList[shopIdx][row][j]] >
                    GwPlayer[system->current_player_index].coin) {
                    enabled[j] = 0;
                    itemFlags[i][0] = 1;
                }
                itemFlags[i][1] = 0;
                count++;
            }
            for (; j < 9; j++) {
                enabled[j] = 1;
            }

            MBDlgWinInsertCreate(dlgWin, mb5ev_shopListMesTbl[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb5ev_shopCurShop = slot;
            mb5ev_shopCurList = row;
            mb5ev_shopItemEnabled = enabled;
            sel = MB5_ShopItemChoiceGet(enabled);
            MBDlgWinClose();
            MBDlgWinKill();

            if (sel == count) {
                mbItemBtnF = 0;
                MBItemSelNoClear();
                MBItemDescExec(system->current_player_index);
                mbItemBtnF = 1;
                goto restart;
            }
            if (sel == count + 1 || sel == -1) {
                goto itemSelect;
            }

            playerObj = player->player_obj;
            i = shopIdx;
            shopTable = mb5ev_shopItemList;
            shopItems = shopTable[i];
            itemPtr = (s8 *)(row * 7);
            itemPtr += (s32)shopItems;
            itemPtr += sel;
            MBCoinChangeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            MBCoinTakeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            HuPrcSleep(30);

            if (*itemPtr == 0x13) {
                item = i + 0x13;
            } else {
                GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] =
                    mb5ev_shopItemList[shopIdx][row][sel];
                item = mb5ev_shopItemList[shopIdx][row][sel];
            }

            grp = HuSprGrpCreate(1, 5);
            i = 0;
            data = DataRead(D_8010197C_shared_board[item]);
            spriteId = func_80055810_main(data);
            DataClose(data);
            func_80055024_main(grp, 0, spriteId, 0);
            HuSprPriSet(grp, 0, 0xA);
            func_800550F4_main(grp, 0, 0);
            HuSprAttrSet(grp, 0, 0x180C);
            func_80054904_main(grp, 0, 0xA0, 0x5A);
            func_80055458_main(grp, 0, 0);
            MBVecForwardSet(&sp48);
            func_800ED128_shared_board(&player->player_obj->rot, &sp48, &player->player_obj->rot, 0xA);
            HuAudFXPlay(0x19);
            for (; i < 10; i++) {
                func_80055458_main(grp, 0, i * 25);
                HuPrcVSleep();
            }
            func_80055458_main(grp, 0, 0x100);

            if (mb5ev_shopItemList[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb5ev_shopGiftRowByTurnRank[shopIdx][BoardGetTurnTier(-1)]
                                         [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb5ev_shopGiftOdds[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb5ev_shopGiftItem[shopIdx][i];

                    if (camMasu != -1) {
                        helpWin = func_800E210C_shared_board(0x15, 0xA0, 1);
                    } else {
                        playerObj->flags |= 0x10;
                        helpWin = func_800E210C_shared_board(0x15, 0xA0, 0);
                    }
                    timer = 30;

                    if ((*(u16 *)((u8 *)D_800C9520_main + (GwPlayer[system->current_player_index].pad << 1)) & 0x8000) == 0) {
                        row = (s32)D_800C9520_main;
                        while (1) {
                            if (MBPlayerComCheck(-1) != 0) {
                                timer--;
                                if (timer == -1) {
                                    break;
                                }
                            }
                            HuPrcVSleep();
                            if (((u16 *)row)[GwPlayer[system->current_player_index].pad] & 0x8000) {
                                break;
                            }
                        }
                    }
                    MBHelpWinKill(helpWin);

                    MBPlayerMotionSet(system->current_player_index, 2, 0);
                    func_800EE688_shared_board(playerObj, 2.0f, -0.3f);
                    HuPrcSleep(5);
                    prc = omAddPrcObj(MB5Ev_ShopItemSprBounce, 0x4002, 0, 0);
                    prc->user_data = (void *)grp;
                    func_800EE6C0_shared_board(playerObj);
                    MBPlayerMotionSet(-1, -1, 2);

                    grp2 = HuSprGrpCreate(1, 5);
                    i = 0;
                    data = DataRead(D_8010197C_shared_board[item]);
                    spriteId2 = func_80055810_main(data);
                    DataClose(data);
                    func_80055024_main(grp2, 0, spriteId2, 0);
                    HuSprPriSet(grp2, 0, 0xB);
                    func_800550F4_main(grp2, 0, 0);
                    HuSprAttrSet(grp2, 0, 0x1000);
                    func_80054904_main(grp2, 0, 0xA0, 0x5A);
                    func_80055458_main(grp2, 0, 0);
                    MBVecForwardSet(&sp48);
                    func_800ED128_shared_board(&player->player_obj->rot, &sp48, &player->player_obj->rot, 0xA);

                    sprY = 0x5A;
                    scale = 0.0f;
                    do {
                        func_80054904_main(grp2, 0, 0xA0, sprY);
                        func_80055458_main(grp2, 0, i * 25);
                        HuSprScaleSet(grp2, 0, scale, scale);
                        i++;
                        HuPrcVSleep();
                        sprY -= 3;
                        scale += 0.1f;
                    } while (i < 10);
                    HuSprScaleSet(grp2, 0, 1.0f, 1.0f);
                    func_80055458_main(grp2, 0, 0x100);
                    HuPrcSleep(10);
                    GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] = item;
                    HuSprGrpKill(grp2);
                    HuSprKill(spriteId2);
                }
                if (camMasu == -1) {
                    playerObj->flags &= ~0x10;
                }
            }

            HuPrcSleep(5);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            func_8004ACE0_main(0x274, system->current_player_index);
            HuPrcSleep(20);
            HuPrcVSleep();
            func_800F2388_shared_board(-1, -1, 0, 5, 2);
            HuPrcSleep(10);
            HuSprGrpKill(grp);
            HuSprKill(spriteId);
            break;
        case 1:
            MBDlgWinExec(dlgWin, mb5ev_shopLeaveMes[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB5_MapScrollSimple();
                D_800CB99C_main = 1;
                func_80049FB8_main();
            } else {
                MB5_MapScroll();
            }
            goto itemSelect;
    }

end:
    if (camMasu != -1) {
        HuAudFXPlay(0x115);
        MBMotionSet(model, -1, 4);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        func_8001C6A8_main(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (func_800D9E80_shared_board(model) == 0) {
            HuPrcVSleep();
        }
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 50.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            sp38 = sindf(angle) * speed;
            model->scale.x = sp38 * scaleK + scaleBase;
            sp38 = sindf(angle) * speed;
            model->scale.z = sp38 * scaleK + scaleBase;
            HuPrcVSleep();
        }

        angle = 90.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 0.0f;
        for (; scaleLimit < angle; angle -= scaleStep) {
            model->scale.y = sindf(angle) * speed;
            sp38 = sindf(angle) * speed;
            model->scale.x = sp38 * scaleK + scaleBase;
            sp38 = sindf(angle) * speed;
            model->scale.z = sp38 * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = 0;
        model->scale.x = 0;
        model->scale.z = 0;
        MBModelKill(model);
        MBModelKill(effectModel);
    }
    func_800DB884_shared_board(system->current_player_index);
    HuPrcSleep(10);
}

void MB5Ev_TeresaFadeIn(Object *model) {
    s32 i;

    MBModelDispOn(model);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        func_8001F9E4_main(model->omObj1->model[0], i);
        func_8001F9E4_main(model->omObj2->model[0], i);
    }
    func_8001F9E4_main(model->omObj1->model[0], 0xFF);
    func_8001F9E4_main(model->omObj2->model[0], 0xFF);
}

void MB5Ev_TeresaFadeOut(Object *model) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        func_8001F9E4_main(model->omObj1->model[0], i);
        func_8001F9E4_main(model->omObj2->model[0], i);
    }

    func_8001F9E4_main(model->omObj1->model[0], 0);
    func_8001F9E4_main(model->omObj2->model[0], 0);
    MBModelDispOff(model);
}

// Takes a star from a player, unless Boo Repellent stops it. Returns 1 if taken.
s32 MB5Ev_TeresaStarSteal(s32 playerIndex) {
    s32 hasRareItem = 0;
    s16 grp;
    void *data;
    s16 spriteId;
    s32 i;
    s32 duration;
    Process *process;

    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    func_800550F4_main(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, mb5ev_teresaSprPos[playerIndex].x,
                       mb5ev_teresaSprPos[playerIndex].y);
    func_80055458_main(grp, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 0x11; i++) {
        func_80054904_main(grp, 0,
                           (i * mb5ev_teresaSprDir[playerIndex].x) +
                               mb5ev_teresaSprPos[playerIndex].x,
                           (i * mb5ev_teresaSprDir[playerIndex].y) +
                               mb5ev_teresaSprPos[playerIndex].y);
        func_80055458_main(grp, 0, i << 4);
        HuPrcVSleep();
    }
    func_80055458_main(grp, 0, 0xFF);

    if (MBItemFind(playerIndex, 0xC) != -1) {
        hasRareItem = 1;
        process = omAddPrcObj(MB5Ev_BooRepellent, 0x4002, 0, 0);
        process->user_data = (void *)playerIndex;
    }

    if (!hasRareItem) {
        GwPlayer[playerIndex].star--;
    }
    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    duration = hasRareItem ? 0x78 : 0x1E;
    for (i = 0; i < duration; i++) {
        func_80054904_main(grp, 0,
                           (mb5ev_teresaSprDir[playerIndex].x * 16.0f) +
                               mb5ev_teresaSprPos[playerIndex].x,
                           (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                               mb5ev_teresaSprPos[playerIndex].y +
                               (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 0x10; i >= 0; i--) {
        func_80054904_main(grp, 0,
                           (i * mb5ev_teresaSprDir[playerIndex].x) +
                               mb5ev_teresaSprPos[playerIndex].x,
                           (i * mb5ev_teresaSprDir[playerIndex].y) +
                               mb5ev_teresaSprPos[playerIndex].y);
        func_80055458_main(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    return !hasRareItem;
}

void MB5Ev_MesWinCloseProc(void) {
    func_800EC3E4_shared_board();
    omDelPrcObj(NULL);
}

// Takes coins from a player, who presses A to lower the loss. Returns the coins taken.
s32 MB5Ev_TeresaSteal(s32 playerIndex) {
    s32 hasRareItem;
    s16 grp;
    void *data;
    s16 spriteId;
    s16 playerGrp;
    s16 playerSpriteId;
    s32 i;
    s32 state;
    s32 playerSpriteVisible;
    s16 delay;
    s32 angle;
    s32 attempts;
    void *dialog;
    Process *process;

    hasRareItem = 0;
    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    func_800550F4_main(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, mb5ev_teresaSprPos[playerIndex].x,
                       mb5ev_teresaSprPos[playerIndex].y);
    func_80055458_main(grp, 0, 0);

    {
        playerGrp = HuSprGrpCreate(1, 5);
        playerSpriteVisible = 0;
        data = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
        playerSpriteId = func_80055810_main(data);
        DataClose(data);
        func_80055024_main(playerGrp, 0, playerSpriteId, 0);
        HuSprPriSet(playerGrp, 0, 0xA);
        func_800550F4_main(playerGrp, 0, 1);
        if (playerIndex & 1) {
            HuSprAttrSet(playerGrp, 0, 0x1001);
        } else {
            HuSprAttrSet(playerGrp, 0, 0x1000);
        }
        if (MBItemFind(playerIndex, 0xC) != -1) {
            HuSprAttrSet(playerGrp, 0, 0x8000);
        }
        func_80054904_main(playerGrp, 0,
                           mb5ev_teresaSprPos[playerIndex].x -
                               (mb5ev_teresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                           mb5ev_teresaSprPos[playerIndex].y +
                               (mb5ev_teresaSprDir[playerIndex].y * 16.0f));
        func_80055458_main(playerGrp, 0, 0);
        HuAudFXPlay(0x133);

        for (i = 0; i < 0x11; i++) {
            func_80054904_main(grp, 0,
                               (i * mb5ev_teresaSprDir[playerIndex].x) +
                                   mb5ev_teresaSprPos[playerIndex].x,
                               (i * mb5ev_teresaSprDir[playerIndex].y) +
                                   mb5ev_teresaSprPos[playerIndex].y);
            func_80055458_main(grp, 0, i << 4);
            func_80055458_main(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
        func_80055458_main(grp, 0, 0xFF);
        func_80055458_main(playerGrp, 0, 0xFF);

        MBWinInsertOpen(MBItemFind(playerIndex, 0xC) == -1 ? 0x620E : 0x620F,
                        (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
        MBPlayerVibrate(playerIndex, 2);
        func_800EC3C0_shared_board(playerIndex);
        if (MBItemFind(playerIndex, 0xC) != -1) {
            omAddPrcObj(MB5Ev_MesWinCloseProc, 0x1000, 0, 0);
            HuPrcSleep(0x14);
        }

        attempts = 0;
        state = 0;
        if (MBItemFind(playerIndex, 0xC) != -1) {
            attempts = 1;
            hasRareItem = 1;
            process = omAddPrcObj(MB5Ev_BooRepellent, 0x4002, 0, 0);
            process->user_data = (void *)playerIndex;
        }
        HuAudFXPlay(0x133);
        dialog = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
        delay = MBRand(10.0f) + 1;
        i = 0;
        angle = 0;

        for (; i < 0x78; i++, delay--) {
            if (delay == 0) {
                HuAudFXPlay(0x257);
                delay = MBRand(15.0f) + 0x1E;
            }
            state -= !(state < 2);
            if (state == 0) {
                func_80054904_main(
                    grp, 0,
                    (mb5ev_teresaSprDir[playerIndex].x * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].x,
                    (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].y + (sindf(i * 90) * 2.0f));
            } else if (state == 9) {
                func_80054904_main(
                    grp, 0,
                    (mb5ev_teresaSprDir[playerIndex].x * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].x + (sindf(angle * 90) * 2.0f),
                    (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].y);
                func_80054904_main(
                    playerGrp, 0,
                    mb5ev_teresaSprPos[playerIndex].x - 8.0f +
                        (sindf(angle * 90) * 2.0f),
                    (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].y);
                angle++;
            }

            if (GwPlayer[playerIndex].stat & 1) {
                if (state == 0) {
                    goto tryInput;
                } else {
                    if (GwPlayer[playerIndex].cpu_difficulty == 0) {
                        if ((6 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 1) {
                        if ((7 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 2) {
                        if ((8 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if ((9 - MBRand(2.0f)) >= state) {
                        goto tryInput;
                    }
                }
            } else if (D_800C9520_main[GwPlayer[playerIndex].pad] & 0x8000) {
            tryInput:
                if (!hasRareItem) {
                    attempts++;
                    state = 10;
                    if (!playerSpriteVisible) {
                        func_80055140_main(playerGrp, 0, 1, 0);
                        func_800550F4_main(playerGrp, 0, 1);
                        playerSpriteVisible = 1;
                        func_80054904_main(
                            playerGrp, 0, mb5ev_teresaSprPos[playerIndex].x - 8.0f,
                            (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                                mb5ev_teresaSprPos[playerIndex].y);
                    }
                }
            }
            if ((state == 0) && (playerSpriteVisible == 1)) {
                func_80055140_main(playerGrp, 0, 0, 0);
                func_800550F4_main(playerGrp, 0, 1);
                playerSpriteVisible = 0;
                func_80054904_main(
                    playerGrp, 0,
                    mb5ev_teresaSprPos[playerIndex].x -
                        (mb5ev_teresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                    (mb5ev_teresaSprDir[playerIndex].y * 16.0f) +
                        mb5ev_teresaSprPos[playerIndex].y);
            }
            HuPrcVSleep();
        }
    }

    MBPlayerVibrateObjKill(dialog);
    if (!hasRareItem) {
        omAddPrcObj(MB5Ev_MesWinCloseProc, 0x1000, 0, 0);
    }

    if (attempts == 0) {
        for (i = 0x10; i >= 0; i -= 2) {
            func_80054904_main(grp, 0,
                               (i * mb5ev_teresaSprDir[playerIndex].x) +
                                   mb5ev_teresaSprPos[playerIndex].x,
                               (i * mb5ev_teresaSprDir[playerIndex].y) +
                                   mb5ev_teresaSprPos[playerIndex].y);
            func_80055458_main(grp, 0, i << 4);
            func_80055458_main(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2) {
            func_80054904_main(grp, 0,
                               (i * mb5ev_teresaSprDir[playerIndex].x) +
                                   mb5ev_teresaSprPos[playerIndex].x,
                               (i * mb5ev_teresaSprDir[playerIndex].y) +
                                   mb5ev_teresaSprPos[playerIndex].y);
            func_80054904_main(playerGrp, 0,
                               ((i - 0x10) * mb5ev_teresaSprDir[playerIndex].x) +
                                   mb5ev_teresaSprPos[playerIndex].x - 8.0f,
                               (i * mb5ev_teresaSprDir[playerIndex].y) +
                                   mb5ev_teresaSprPos[playerIndex].y);
            if (hasRareItem) {
                i -= 2;
            }
            HuPrcVSleep();
        }
        func_80055140_main(playerGrp, 0, 0, 0);
        func_800550F4_main(playerGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2) {
            func_80055458_main(grp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    HuSprGrpKill(playerGrp);
    HuSprKill(playerSpriteId);

    playerSpriteVisible = -2;
    if (!hasRareItem) {
        for (i = 0; i < ARRAY_COUNTU(mb5ev_teresaCoinByTurn); i++) {
            if ((GwSystem.current_turn >= mb5ev_teresaCoinByTurn[i][0]) &&
                (GwSystem.current_turn <= mb5ev_teresaCoinByTurn[i][1])) {
                break;
            }
        }
        playerSpriteVisible = mb5ev_teresaCoinByTurn[i][2];
        for (i = 0; i < ARRAY_COUNTU(mb5ev_teresaCoinCutByPress); i++) {
            if ((attempts >= mb5ev_teresaCoinCutByPress[i][0]) &&
                (attempts <= mb5ev_teresaCoinCutByPress[i][1])) {
                break;
            }
        }
        playerSpriteVisible -= mb5ev_teresaCoinCutByPress[i][2];
        if (playerSpriteVisible >= GwPlayer[playerIndex].coin) {
            playerSpriteVisible = -1;
        }
    }
    return playerSpriteVisible;
}

// Process: one coin flying to Boo.
void MB5Ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb5ev_teresaCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_8008A2A0_main(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

void MB5Ev_TeresaCoinCreate(void *teresa) {
    Process *process = omAddPrcObj(MB5Ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = teresa;
}

// The Boo event: take coins or a star from another player. Also run by the Boo Bell.
void MB5Ev_Teresa(void) {
    char inserts[4][16];
    u8 choices[8];
    Vec direction;
    s32 rankedPlayers[3];
    Object *model = NULL;
    SpaceData *space;
    Vec *spaceCoords;
    GW_PLAYER *player;
    GW_SYSTEM *sys;
    Process *process;
    void *coinEffect;
    s32 resultAmount;
    s32 selectedByCpu;
    s16 target;
    s32 menuResult;
    s32 playerChoice;
    s32 rank;
    s32 count;
    s32 i;
    s32 j;
    s32 amountDifference;
    s16 spaceId;
    f32 angle;
    f32 scale;
    f32 rate;
    f32 booVelocity;
    Object *boo;
    s32 modelIsLinked;
    s32 estimatedAmount;
    s16 camMasu;
    s16 menu;
    s32 cameraSet;

    resultAmount = 0;
    estimatedAmount = resultAmount;
    MBMasuCurGet();
    sys = &GwSystem;
    player = MBPlayerGet(-1);
    cameraSet = func_800DBEC0_shared_board(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    menu = 0;
    spaceId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    if (spaceId != 0x4F) {
        modelIsLinked = -1;
        camMasu = -1;
        boo = MBModelLinkCreate(mb5_teresaModelBase);
        MBModelDispOff(boo);
        booVelocity = 30.0f;
        boo->velocity.x = booVelocity;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&boo->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        modelIsLinked = 0;
        camMasu = 0x63;
        space = MBMasuGet(0x63);
        boo = mb5_teresaModel[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
            func_8001ED54_main(model->omObj1->model[0]);
        }
        func_8001C448_main(model->omObj1->model[0]);
        MBModelTempAllocFree(model);
        spaceCoords = &space->coords;
        HuVecSubtract(&direction, &MBMasuGet(spaceId)->coords, spaceCoords);
        MBVecNormalize(&direction);
        HuVecCopy3F(&model->rot, &direction);
        model->scale.y = 0.0f;
        HuVecCopy3F(&model->coords, spaceCoords);
        MBMotionSet(model, -1, 1);
        MBModelDispOn(model);
        scale = 1.0f / sindf(50.0f);
        for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB5Ev_TeresaFadeIn(boo);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        func_800D9F5C_name_81(boo, &space->coords, 5);
        func_800ED20C_shared_board(-1, 5, spaceId);
        HuPrcSleep(5);
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
    }

    if (GwPlayer[sys->current_player_index].coin < 5) {
        MBDlgWinExec(7, 0x6201);
        goto finishMenu;
    }

restartMenu:
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index &&
            (GwPlayer[i].coin != 0 || GwPlayer[i].star != 0)) {
            break;
        }
    }
    if (i >= 4) {
        MBDlgWinExec(7, 0x6202);
        goto finishMenu;
    }
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].coin != 0) {
            break;
        }
    }
    if (i == 4) {
        inserts[0][0] = 1;
        choices[0] = 0;
    } else {
        inserts[0][0] = 8;
        choices[0] = 1;
    }
    inserts[0][1] = 0;
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i == 4) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].coin < 50) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].star < 99) {
        goto starChoiceAvailable;
    }

starChoiceUnavailable: {
    inserts[1][0] = 1;
    choices[1] = 0;
    goto starChoiceDone;
}

starChoiceAvailable: {
    inserts[1][0] = 8;
    choices[1] = 1;
}

starChoiceDone:
    inserts[1][1] = 0;
    choices[3] = 1;
    choices[2] = 1;
    MBDlgWinInsertCreate(7, 0x6200, (s32)inserts[0], (s32)inserts[1], 0, 0, 0);
    menuResult = MB5_TeresaTypeChoiceGet(choices);
    menu = menuResult;
    MBDlgWinClose();
    MBDlgWinKill();
    switch ((s16)menuResult) {
        case 0:
        case 1:
            goto selectPlayer;
        case 2:
            goto menuResultTwo;
        case 3:
            goto menuResultThree;
        default:
            goto finishMenu;
    }

selectPlayer:
    i = 0;
    j = 0;
    while (i < 4) {
        if (i == sys->current_player_index) {
            choices[j] = 0;
            inserts[j][0] = 1;
        } else if (menu == 0) {
            if (GwPlayer[i].coin == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        } else {
            if (GwPlayer[i].star == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        }
        func_800E2260_shared_board(i, &inserts[j][1]);
        i++;
        j++;
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(7, 0x5C02, (s32)inserts[0], (s32)inserts[1], (s32)inserts[2], (s32)inserts[3], 0);
    playerChoice = MB5_TeresaPlayerChoiceGet(choices);
    target = playerChoice;
    MBDlgWinClose();
    selectedByCpu = 0;
    MBDlgWinKill();
    switch ((s16)playerChoice) {
        case -1:
            goto restartMenu;
        case 4:
            goto selectCpuPlayer;
        case 5:
            if (modelIsLinked == -1) {
                MB5_MapScrollSimple();
                D_800CB99C_main = 1;
                func_80049FB8_main();
            } else {
                MB5_MapScroll();
            }
            goto selectPlayer;
        default:
            goto playerSelected;
    }

selectCpuPlayer: {
    i = 0;
    count = 0;
    while (i < 4) {
        for (j = 0; j < 4; j++) {
            if (i == BoardPlayerRankCalc(j) && sys->current_player_index != j) {
                rankedPlayers[count++] = j;
            }
        }
        i++;
    }
    rank = MBRand(100.0f);
    for (i = 0; i < 3; i++) {
        if (rank < mb5ev_teresaComRankOdds[i]) {
            break;
        }
    }
    if (menu != 0) {
        while (GwPlayer[rankedPlayers[i]].star == 0 || rankedPlayers[i] == sys->current_player_index) {
            i--;
        }
    } else {
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
        i = 2;
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
    }
    target = rankedPlayers[i];
    selectedByCpu = 1;
}

playerSelected:
    if (menu == 0) {
        MBCoinChangeCreate(sys->current_player_index, -5);
        MBCoinTakeCreate(sys->current_player_index, -5);
    } else {
        MBCoinChangeCreate(sys->current_player_index, -50);
        MBCoinTakeCreate(sys->current_player_index, -50);
    }
    HuPrcSleep(30);
    if (menu == 1) {
        if (selectedByCpu != 0) {
            MBDlgWinExec(7, 0x6206);
        }
    } else {
        for (i = 0; (u32)i < 6; i++) {
            if (GwSystem.current_turn >= mb5ev_teresaCoinByTurn[i][0] &&
                GwSystem.current_turn <= mb5ev_teresaCoinByTurn[i][1]) {
                break;
            }
        }
        estimatedAmount = mb5ev_teresaCoinByTurn[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB5Ev_TeresaFadeOut(boo);
    if (menu == 0) {
        resultAmount = MB5Ev_TeresaSteal(target);
        MB5Ev_TeresaFadeIn(boo);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], "%d", resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], "%d", resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb5ev_teresaResultMesLimit[i]) {
                        break;
                    }
                }
                MBDlgWinInsertCreate(7, i + 0x6210, (s32)inserts[0], 0, 0, 0, 0);
            }
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (resultAmount != -2) {
            mbItemBtnF = 0;
            rate = (f32)resultAmount / 90.0f;
            angle = 0.0f;
            mb5ev_teresaCoinModel = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb5ev_teresaCoinModel);
            MBModelDispOff(mb5ev_teresaCoinModel);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB5Ev_TeresaCoinCreate((s32)boo);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb5ev_teresaCoinModel);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            func_8004ACE0_main(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB5Ev_TeresaStarSteal(target);
        MB5Ev_TeresaFadeIn(boo);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb5ev_starGetInBooEventF = 1;
            MB5Ev_StarGetStart(boo);
            mb5ev_starGetInBooEventF = 0;
            goto outcomeDone;
        } else {
            resultAmount = -2;
        }
    }

outcomeDone:
    if (modelIsLinked == -1) {
        HuPrcSleep(20);
        MBPlayerMotionSet(-1, -1, 2);
    }
    if (resultAmount == -2) {
        HuPrcSleep(30);
        MBDlgWinExec(7, 0x6215);
    }
    goto finishMenu;

menuResultTwo:
    MB5Ev_TeresaFadeOut(boo);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (modelIsLinked == -1) {
        MB5_MapScrollSimple();
        D_800CB99C_main = 1;
        func_80049FB8_main();
    } else {
        MB5_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB5Ev_TeresaFadeOut(boo);
    }
    MBVecForwardSet(&boo->rot);
    if (modelIsLinked == -1) {
        MBModelKill(boo);
    }
    if (camMasu != -1) {
        HuAudFXPlay(0x126);
        MBMotionSet(model, -1, 4);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        func_8001C6A8_main(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (func_800D9E80_shared_board(model) == 0) {
            HuPrcVSleep();
        }
        scale = 1.0f / sindf(50.0f);
        for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb5ev_teresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 0.0f;
        model->scale.x = 0.0f;
        model->scale.z = 0.0f;
        MBModelKill(model);
    }
    if (cameraSet != 0) {
        func_800DB884_shared_board(sys->current_player_index);
    }
    if (modelIsLinked != -1) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB5Ev_TeresaEnd();
}

void MB5Ev_KeyGate1Close(void) {
    MB5Ev_KeyGateCloseStart(0);
}

void MB5Ev_KeyGate2Close(void) {
    MB5Ev_KeyGateCloseStart(1);
}

// Creates one sparkle that drifts, grows and fades.
omObjData *MB5Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor) {
    Object *model;
    UnkChillyWaters *work;
    omObjData *obj;
    s32 var_a0;

    obj = omAddObj(0x1F4, 0, 0, -1, MB5Ev_SparkleMain);
    work = obj->data = HuMemAllocTag(sizeof(UnkChillyWaters), 0x7918);
    work->unk_0C = 255.0f;
    work->unk_10 = grow;
    work->unk_14 = fade;

    HuVecCopy3F(&work->coords, velocity);
    if (altColor != 0) {
        model = MBModelFileCreate(0x1301F8, 0, 1.0f, 0.0f, 0);
    } else {
        model = MBModelFileCreate(0x1301F7, 0, 1.0f, 0.0f, 0);
    }

    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    model->coords.x = pos->x;
    model->coords.y = pos->y;
    model->coords.z = pos->z;
    func_8001FA68_main(model->omObj1->model[0]);
    func_8001F9E4_main(model->omObj1->model[0], 0xFF);
    work->unk_18 = model;
    work->unk_1C = killWhenDone;
    return obj;
}

void MB5Ev_SparkleMain(omObjData *object) {
    Object *obj;
    UnkChillyWaters *temp_s0;
    f32 temp_f0;

    temp_s0 = object->data;
    obj = temp_s0->unk_18;
    HuVecAdd(&obj->coords, &obj->coords, &temp_s0->coords);
    temp_f0 = obj->scale.z + temp_s0->unk_10;
    obj->scale.z = temp_f0;
    obj->scale.y = temp_f0;
    obj->scale.x = temp_f0;
    temp_s0->unk_0C = temp_s0->unk_0C - temp_s0->unk_14;
    if (temp_s0->unk_0C < 0.0f) {
        temp_s0->unk_0C = 0.0f;
        if (temp_s0->unk_1C != 0) {
            MBModelKill(temp_s0->unk_18);
            omDelObj(object);
            return;
        }
        omSetStatBit(object, 8);
    }
    func_8001F9E4_main(obj->omObj1->model[0], temp_s0->unk_0C);
}

const VecTbl8 mb5ev_sparkleDir = {
    {
        { 1.0f, 1.0f, 1.0f },
        { 1.0f, 2.0f, 1.0f },
        { 0.0f, 2.0f, 1.0f },
        { -1.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, 1.0f },
        { 0.0f, -1.0f, 1.0f },
        { -1.0f, 2.0f, 1.0f },
        { 1.0f, -1.0f, 1.0f },
    },
};

// Magic Lamp: takes the player to the star.
void MB5Ev_ItemMajinLamp(void) {
    Vec pos;
    s8 link;
    s8 index;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    MB5Ev_ItemUseStart();
    lamp = MBModelCreate(0x24, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    func_8004A7C4_main(0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 4, 5);

    angle = 0xB4;
    i = 0;
    while (angle < 0x438) {
        VecTbl8 particleDir = mb5ev_sparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB5Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir.v[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    func_800EB24C_shared_board(
        mb5ev_starMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->clink = link;
    player->cidx = index;
    player->nlink = link;
    player->nidx = index + 1;
    player->blink = link;
    player->bidx = index - 1;
    player->rev &= ~FLAG_REV;
    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    func_8004A0E0_main();

    while (1) {
        VecTbl8 particleDir2 = mb5ev_sparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB5Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2.v[(i / 2) & 7], 0);
        }
        i++;
        HuPrcVSleep();
        angle += 0x14;
        if (angle == 0x500) {
            func_80003A70_main(0);
        }
    }
}

// Runs the star space the Magic Lamp landed on.
void MB5Ev_ItemMajinLampStar(void) {
    s16 ret;

    D_800A12D0_main = 1;
    MBMasuEventCall(mb5ev_starMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(-1);
    }
}

// Warp Block: swaps the player with another one.
void MB5Ev_ItemWarpBlock(void) {
    s32 currentPlayerIndex;
    GW_PLAYER *player;
    s16 playerIndex;
    s16 spaceIndex;
    s16 fxId;
    s16 ret;

    currentPlayerIndex = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MB5Ev_ItemUseStart();
    func_800DCA64_shared_board(currentPlayerIndex);
    MBPlayerVibrate(CUR_PLAYER, 3);
    GWBoardFlagSet(0x11);
    func_800DC128_shared_board(currentPlayerIndex);
    playerIndex = func_800EF0D8_shared_board(1);
    func_8004A0E0_main();
    func_800FC8A4_shared_board();
    HuPrcSleep(5);
    HuPrcSleep(25);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    func_800EE688_shared_board(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    func_800DCBCC_shared_board(currentPlayerIndex);
    func_800F2388_shared_board(currentPlayerIndex, CUR_PLAYER, 0, 10, 2);
    HuPrcSleep(20);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(playerIndex);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    fxId = func_800DC128_shared_board(currentPlayerIndex);
    HuAudFXStop(fxId);
    func_800DC06C_shared_board(currentPlayerIndex);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    func_800DCD2C_shared_board(currentPlayerIndex, CUR_PLAYER);
    spaceIndex = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(spaceIndex);
    MBMasuEventCall(spaceIndex, 1);
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(CUR_PLAYER);
    }
    func_800DAA40_shared_board(currentPlayerIndex);
}

// Process: slides an item sprite and icon from one point to another.
void MB5Ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    func_800F6848_shared_board(GwSystem.current_player_index, MBItemSelNoGet(), &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            func_80054904_main(work->spriteGroup, 0,
                               work->startX + (deltaX * i), work->startY + (deltaY * i));
        }

        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        func_80054904_main(work->spriteGroup, 0, work->endX, work->endY);
    }

    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       work->endX + spriteX - work->startX,
                       work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

Process *MB5Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY,
                           s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(MB5Ev_ItemMove, 0x4002, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    if (duration == -1) {
        duration = 25;
    }
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

// Mushroom items: the item moves to the player and is used.
void MB5Ev_ItemKinoko(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    f32 position[2];
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB5Ev_ItemMoveCreate(
                                mbItemCursorGrpId, position[0], position[1],
                                mb5ev_itemUsePos[system->current_player_index].x,
                                mb5ev_itemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        MBStatusItemOfsApply(system->current_player_index,
                             MBItemSelNoGet(), 0, 2.0f);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    MBPlayerMotionSet(-1, 5, 0);
    func_8004ACE0_main(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the chosen item off the list and fades it out.
void MB5Ev_ItemUseStart(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB5Ev_ItemMoveCreate(
        mbItemCursorGrpId, position[0], position[1],
        mb5ev_itemStartPos[system->current_player_index].x,
        mb5ev_itemStartPos[system->current_player_index].y, -1);
    HuPrcSleep(20);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item sprite to its slot in the status panel.
void MB5Ev_ItemToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    func_800F6848_shared_board(GwSystem.current_player_index,
                               MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB5Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     targetX, targetY, -1));
    HuPrcChildWait();

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// The item moves to the middle, rocks and fades.
void MB5Ev_ItemShake(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;
    s32 j;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB5Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb5ev_itemUsePos[system->current_player_index].x,
                                     mb5ev_itemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    if ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 0xB) ||
        (GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 8)) {
        HuAudFXPlay(0x141);
    }

    for (i = 0; i <= 1080; i += 30) {
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
    }

    for (j = 1; j < 10; j++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (j * 25));
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
        i += 30;
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves a phone item to the middle.
void MB5Ev_ItemPhoneMove(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB5Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb5ev_itemUsePos[system->current_player_index].x,
                                     mb5ev_itemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves one item icon to a point, optionally fading it in or out.
void MB5Ev_ItemSlotMove(s32 playerIndex, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepX;
    f32 stepY;
    f32 scale;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    func_800F6848_shared_board(playerIndex, slot, &position[0], &position[1]);
    stepX = (target[0] - position[0]) / duration;
    stepY = (target[1] - position[1]) / duration;

    for (i = 2; duration != 0; duration--, i++) {
        position[0] += stepX;
        position[1] += stepY;
        MBStatusItemPosSet(playerIndex, slot, position[0], position[1]);

        if ((mode == 1) && (i < 11)) {
            MBStatusItemTPLvlSet(playerIndex, slot, i * 25);
            scale = i * 0.07f;
            MBStatusItemScaleSet(playerIndex, slot, scale + 0.3f,
                                 (f32)((f64)scale + mb5ev_itemScaleOfs));
        }
        HuPrcVSleep();
    }

    MBStatusItemPosSet(playerIndex, slot, target[0], target[1]);

    if (mode == 0) {
        for (i = 1; i < 10; i++) {
            MBStatusItemTPLvlSet(playerIndex, slot, 255 - (i * 25));
            MBStatusItemScaleSet(playerIndex, slot, 1.0f - (i * 0.1f), 1.0f - (i * 0.1f));
            HuPrcVSleep();
        }
        MBStatusItemTPLvlSet(playerIndex, slot, 0);
    }
}

const f64 mb5ev_itemScaleOfs = 0.3;

// Puts the Bowser Suit on.
void MB5Ev_KSuitStart(void) {
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitCreate();
    MBModelDispOff(D_801011FC_shared_board);
    D_801011FC_shared_board->omObj1->scale.x = 0.0f;
    D_801011FC_shared_board->omObj1->scale.y = 0.0f;
    D_801011FC_shared_board->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    func_8001C258_main(model->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(model->omObj1->model[0], 0x1800);
    func_8001C448_main(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuPrcSleep(20);
    func_8004ACE0_main(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Takes the Bowser Suit off.
void MB5Ev_KSuitEnd(void) {
    Vec direction;
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    func_800ED128_shared_board(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    func_8001C258_main(model->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(model->omObj1->model[0], 0x1800);
    func_8001C448_main(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
}

// Process: one signal mark flying out of the phone.
void MB5Ev_ItemPhoneWave(void) {
    s32 item = (s32)HuPrcCurrentGet()->user_data;
    void *vibrate = MBPlayerVibrateObjCreate(-1, 1, 5);
    s32 group = (s16)HuSprGrpCreate(1, 0);
    s32 alpha;
    f32 angle;
    f32 x;
    f32 y;

    func_80055024_main(group, 0, mb5ev_phoneWaveSprId, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x1000);
    func_800F6848_shared_board(GwSystem.current_player_index, MBItemSelNoGet(), &x, &y);
    x += 20.0f;
    y -= 20.0f;
    func_80054904_main(group, 0, x, y);
    func_80055420_main(group, 0, 0xFF, 0xFF, 0);
    alpha = 255;
    angle = mb5ev_phoneWaveAngle[item];
    do {
        x += cosdf(angle) * 5.0f;
        y -= sindf(angle) * 5.0f;
        func_80054904_main(group, 0, x, y);
        func_80055458_main(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 20;
    } while (alpha >= 0);
    func_80055458_main(group, 0, 0);
    MBPlayerVibrateObjKill(vibrate);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Shop phone: choose a shop and buy from here.
void MB5Ev_ItemShopPhone(void) {
    GW_SYSTEM *system = &GwSystem;
    void *data;
    s32 choice;
    s32 i;
    Process *proc;
    s32 sfx;

    data = DataRead(0x1301B8);
    mb5ev_phoneSprId = func_80055810_main(data);
    DataClose(data);
    MB5Ev_ItemPhoneMove();
retry:
    MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
    choice = MB5Ev_ChoiceGet((s32)mb5ev_shopPhoneComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice < 2) {
        if (choice >= 0) {
            GwSystem.forceShopHost = choice + 1;
            goto chosen;
        }
    }
    {
        proc = omAddPrcObj(MB5Ev_ItemHideLoop, 0, 0, 0);
        omPrcSetStatBit(proc, 0x80);
        MB5_MapScrollSimple();
        D_800CB99C_main = 1;
        func_80049FB8_main();
        omDelPrcObj(proc);
        func_800FC8A4_shared_board();
        goto retry;
    }
chosen:
    HuPrcSleep(30);
    HuAudFXPlay(0x147);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB5Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB5Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb5ev_phoneWaveSprId);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    sfx = 0x2A0;
    if (choice == 0) {
        sfx = 0x29A;
        if (GwPlayer[system->current_player_index].coin >= 5) {
            sfx = 0x298;
            if (system->current_turn == system->total_turns) {
                goto last_turn;
            }
        }
    }
    HuAudFXPlay(sfx);
    goto done;
last_turn:
    HuAudFXPlay(0x29A);
done:
    MB5Ev_ShopMasu();
    GwSystem.forceShopHost = 0;
}

// Bowser Phone: send Bowser to a chosen player.
void MB5Ev_ItemKoopaPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb5ev_phoneSprId = func_80055810_main(data);
    DataClose(data);
    MB5Ev_ItemPhoneMove();

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB5Ev_ItemPhoneWave, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB5Ev_ItemPhoneWave, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);
    }

    HuAudFXPlay(0x29F);
retry:
    MBDlgWinInsertCreate(4, 0x3A0A,
                         mbCharNameMesTbl[GwPlayer[0].chr],
                         mbCharNameMesTbl[GwPlayer[1].chr],
                         mbCharNameMesTbl[GwPlayer[2].chr],
                         mbCharNameMesTbl[GwPlayer[3].chr], 0);
    if (GwPlayer[loc->current_player_index].coin != 0) {
        choice = MB5Ev_ChoiceGet(1, 0);
    } else {
        choice = MB5Ev_ChoiceGet(2, loc->current_player_index);
    }
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 4:
            choice = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            process = omAddPrcObj(MB5Ev_ItemHideLoop, 0, 0, 0);
            omPrcSetStatBit(process, 0x80);
            MB5_MapScrollSimple();
            one = 1;
            D_800CB99C_main = one;
            func_80049FB8_main();
            omDelPrcObj(process);
            func_800FC8A4_shared_board();
            goto retry;
        default:
            MBDlgWinInsertCreate(4, 0x3A0B,
                                 (s32)((char **)0x801014A0)[GwPlayer[choice].chr],
                                 0, 0, 0, 0);
            break;
    }
    MBDlgWinClose();
    MBDlgWinKill();

    HuAudFXPlay(0x29C);
    GwPlayer[loc->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemTPLvlSet(loc->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprKill(mb5ev_phoneSprId);

    if (func_800DEB2C_shared_board(loc->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FCA4C_shared_board();
    func_800FF794_shared_board(0x50, 0, 3, 1);
    func_800FC8A4_shared_board();
    func_800FF7F0_shared_board(2);
    func_8004A0E0_main();
    HuPrcSleep(-1);
}

// Lucky Lamp: moves the star to the next place.
void MB5Ev_ItemStarYoke(void) {
    s32 i;
    s32 j;
    s32 wipeStarted;
    GW_SYSTEM *system = &GwSystem;
    Object *lamp;
    Object *starModel;
    Object *targetStar;
    Process *process;
    Process *dialogProcess;
    Vec direction;
    Vec pos;
    Vec destination;
    s32 angle;
    s32 alpha;
    f32 speed;
    f32 rotation;
    void *dialog;

    {
        GW_PLAYER *player;

        player = MBPlayerGet(-1);
        lamp = MBModelCreate(0x3C, NULL);
        MBMotionSet(lamp, -1, 1);
        Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
        lamp->velocity.x = 30.0f;
        lamp->flags |= 1;
        HuVecCopyXYZ(&lamp->scale, 0.0f, 0.0f, 0.0f);
        MBModelDispOff(lamp);
        MB5Ev_ItemUseStart();

        {
            s32 itemSlot = MBItemFind(-1, 9);

            GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
        }
        MBItemRemoveEmpty(system->current_player_index);

        starModel = MBModelCreate(0x3D, NULL);
        func_8001FA68_main(starModel->omObj1->model[0]);
        func_8001F9E4_main(starModel->omObj1->model[0], 0xFF);
        Hu3DModelScaleSet(starModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&starModel->coords, &player->player_obj->coords);
        starModel->coords.y = 100.0f;
        while (starModel->coords.y > 30.0f) {
            starModel->coords.y -= 1.0f;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x127);
    func_800039A4_main(D_800CDBC8_main, 0xB4);
    dialog = MBPlayerVibrateObjCreate(-1, 3, 5);

    for (angle = 180, i = 0; angle < 1080; angle += 20, i++) {
        VecTbl8 velocities = mb5ev_sparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB5Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities.v[(i / 2) & 7], 1);
        }
        HuPrcVSleep();
    }

    alpha = 0xFF;
    speed = 0.0f;
    while (1) {
        VecTbl8 velocities2 = mb5ev_sparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB5Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities2.v[(i / 2) & 7], 1);
        }

        if (alpha > 0) {
            func_8001F9E4_main(starModel->omObj1->model[0], alpha & 0xFF);
            alpha -= 12;
        } else {
            MBModelDispOff(starModel);
            func_800D9A40_shared_board(lamp);
            speed += 0.1f;
            lamp->scale.z = speed;
            lamp->scale.y = speed;
            lamp->scale.x = speed;
            if (speed > 1.0f) {
                HuAudSeqPlay(0x3D);
                break;
            }
        }
        i++;
        HuPrcVSleep();
    }

    lamp->scale.x = lamp->scale.y = lamp->scale.z = 1.0f;
    dialogProcess = func_800EDB98_shared_board(lamp, 3.0f, 2.0f);
    MBPlayerVibrateObjKill(dialog);
    HuPrcSleep(30);
    MBDlgWinExec(0x3C, 0x3A2F);
    omDelPrcObj(dialogProcess);

    i = 1;
    lamp->coords.y -= lamp->velocity.x;
    HuVecSubtract(&direction, &gCameraList->pos, &lamp->coords);
    MBVecNormalize(&direction);
    lamp->coords.y += lamp->velocity.x;

    while (lamp->velocity.x < 1800.0f) {
        lamp->coords.x += direction.x * 40.2f;
        lamp->velocity.x += direction.y * 40.0f;
        lamp->coords.z += direction.z * 40.2f;
        if ((lamp->velocity.x > 300.0f) && (i != 0)) {
            i = 0;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x32);
            HuAudFXPlay(0x128);
        }
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    {
        SpaceData *space;
        SpaceData *nextSpace;

        space = MBMasuGet(mb5ev_starMasu[system->star_spawn_indices[system->current_star_spawn]]);
        nextSpace = MBMasuGet(mb5ev_starGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
        HuVecCopy3F(&destination, &space->coords);
        MBCameraPos3DSet(&destination);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&destination);
        lamp->flags &= ~1;
        HuVecCopy3F(&lamp->coords, &space->coords);
        HuVecSubtract(&direction, &nextSpace->coords, &space->coords);
        MBVecNormalize(&direction);
        lamp->coords.x -= direction.x * 20.0f;
        lamp->coords.z -= direction.z * 20.0f;
    }

    HuAudFXPlay(0x129);
    WipeCreateIn(0xB, 0x32);
    lamp->velocity.x = 100.0f;
    while (lamp->velocity.x > 30.0f) {
        HuPrcVSleep();
        lamp->velocity.x -= 3.0f;
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   func_800ED128_shared_board(&lamp->rot,
                                              &direction,
                                              &lamp->rot, 0x10));
    i = 0;
    HuPrcChildWait();
    dialogProcess = func_800EDB98_shared_board(lamp, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(lamp, -1, 0);
    HuPrcSleep(20);

    wipeStarted = 1;
    for (j = 0; j < 8; j++) {
        if (mb5_starGuideEffProc[j] != NULL) {
            omDelPrcObj(mb5_starGuideEffProc[j]);
            mb5_starGuideEffProc[j] = NULL;
        }
    }

    targetStar = mb5_starGuideModel[system->star_spawn_indices[system->current_star_spawn]];
    HuAudSeqFadeOut(0x5A);
    rotation = 0.0f;
    while (targetStar->velocity.x < 400.0f) {
        targetStar->velocity.x += 3.0f;
        targetStar->coords.x += direction.x * 3.0f;
        targetStar->coords.z += direction.z * 3.0f;
        targetStar->rot.x = -sindf(rotation);
        targetStar->rot.z = cosdf(rotation);
        rotation += 45.0f;
        if (rotation > 360.0f) {
            rotation -= 360.0f;
        }
        if ((targetStar->velocity.x > 50.0f) && (wipeStarted != 0)) {
            if (func_800DEB2C_shared_board(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            wipeStarted = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(dialogProcess);
            func_800EDA58_shared_board();
            func_800FC8A4_shared_board();
            func_800FF7F0_shared_board(2);
            func_800FCA14_shared_board();
            func_8004A0E0_main();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(-1);
}

// Skeleton Key thrown away from the item menu: may be kept or dropped.
void MB5Ev_ItemKeyManUse(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 player;
    Process *process;
    s32 group;
    void *sprite;
    s32 spriteCount;
    s32 i;
    f32 position[2];
    s32 result;

    player = GwSystem.current_player_index;
    group = HuSprGrpCreate(1, 0);
    sprite = DataRead(D_8010197C_shared_board[1]);
    spriteCount = func_80055810_main(sprite);
    DataClose(sprite);
    func_80055024_main(group, 0, spriteCount, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x9000);
    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB5Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb5ev_itemUsePos[system->current_player_index].x,
                                     mb5ev_itemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    GwPlayer[player].itemNo[MBItemSelNoGet()] = -1;
    MBStatusItemTPLvlSet(player, MBItemSelNoGet(), 0);
    func_800F6848_shared_board(player, MBItemSelNoGet(), &position[0], &position[1]);
    func_80054904_main(group, 0, position[0], position[1]);
    HuSprAttrReset(group, 0, 0x8000);
    MBItemRemoveEmpty(player);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
retry:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    result = MB5Ev_ChoiceGet((s32)&mb5ev_keyDropComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    switch (result) {
        case 0:
            MBDlgWinInsertCreate(0x38, 0x4101, 0, 0, 0, 0, 0);
            break;
        case 1:
            MBDlgWinInsertCreate(0x38, 0x4102, 0, 0, 0, 0, 0);
            HuSprAttrSet(group, 0, 0x8000);
            GwPlayer[player].itemNo[MBItemFindEmpty(player)] = 1;
            MBItemRemoveEmpty(player);
            GwSystem.cur_player_used_item &= ~1;
            break;
        default:
            HuSprAttrSet(group, 0, 0x8000);
            MB5_MapScrollSimple();
            D_800CB99C_main = 1;
            func_80049FB8_main();
            HuSprAttrReset(group, 0, 0x8000);
            goto retry;
    }
    MBDlgWinClose();
    MBDlgWinKill();
    if (result == 0) {
        HuPrcSleep(10);
        for (i = 1; i < 0x40; i++) {
            func_80055458_main(group, 0, (u16)(255.0f - (f32)i * 3.984f));
            HuPrcVSleep();
        }
        func_80055458_main(group, 0, 0);
    }
    HuSprGrpKill(group);
    HuSprKill(spriteCount);
}

// Process: one puff of spray.
void MB5Ev_BooRepellentPuff(void) {
    s32 playerIndex;
    s32 group;
    s16 setupGroup;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    f32 scale;
    s32 alpha;

    playerIndex = (s32)HuPrcCurrentGet()->user_data;
    group = HuSprGrpCreate(1, 0);
    setupGroup = group;
    func_80055024_main(setupGroup, 0, mb5ev_booRepellentSprId, 0);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    MBStatusItemPosGet(mb5ev_booRepellentPlayer, 0, &xPos, &yPos);

    xPos = (s32)((mb5ev_teresaSprDir[mb5ev_booRepellentPlayer].x * 16.0f) +
                 mb5ev_teresaSprPos[mb5ev_booRepellentPlayer].x);
    yPos = (s32)((mb5ev_teresaSprDir[mb5ev_booRepellentPlayer].y * 16.0f) +
                 mb5ev_teresaSprPos[mb5ev_booRepellentPlayer].y);
    func_80054904_main(
        setupGroup, 0, (f32)xPos + mb5ev_booRepellentPuffOfs[playerIndex].x,
        (f32)yPos + mb5ev_booRepellentPuffOfs[playerIndex].y);
    func_80055420_main(group, 0, 0xFF, 0xFF, 0xFF);
    func_80055458_main(group, 0, 0xFF);

    scale = 0.0f;
    alpha = 0xFF;
    while (alpha >= 0) {
        HuSprScaleSet(group, 0, scale, scale);
        func_80055458_main(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 10;
        scale += 0.1f;
    }

    func_80055458_main(group, 0, 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Process: uses up Boo Repellent and drives Boo away.
void MB5Ev_BooRepellent(void) {
    Process *proc;
    void *file;
    s32 grpId;
    s32 charmSpr;
    s32 booSpr;
    s32 sfx;
    s32 x;
    s32 startX;
    s32 playerNo;
    s32 y;
    s32 i;
    s32 j;
    s32 alpha;

    playerNo = (s32)HuPrcCurrentGet()->user_data;

    file = DataRead(0x21002C);
    booSpr = func_80055810_main(file);
    DataClose(file);
    file = DataRead(0x1301BA);
    charmSpr = func_80055810_main(file);
    DataClose(file);
    file = DataRead(0x1301B9);
    mb5ev_booRepellentSprId = func_80055810_main(file);
    DataClose(file);

    grpId = HuSprGrpCreate(2, 2);
    func_800550F4_main(grpId, 0, 1);
    func_80055024_main(grpId, 0, booSpr, 0xC);
    HuSprPriSet(grpId, 0, 9);
    HuSprAttrSet(grpId, 0, 0x1000);
    func_800554C4_main(grpId, 0, -1);
    func_80055024_main(grpId, 1, charmSpr, 0);
    HuSprPriSet(grpId, 1, 9);
    HuSprAttrSet(grpId, 1, 0x9000);
    func_80055420_main(grpId, 1, 0xFF, 0xFF, 0xFF);
    func_80055458_main(grpId, 1, 0xFF);
    HuSprScaleSet(grpId, 1, 2.0f, 2.0f);
    func_800554C4_main(grpId, 1, 0);

    if (playerNo & 1) {
        x = 0xC8;
        HuSprAttrSet(grpId, 0, 1);
        HuSprAttrSet(grpId, 1, 1);
        func_80054904_main(grpId, 1, 0x14, -5);
    } else {
        x = 0x78;
        func_80054904_main(grpId, 1, -0x14, -5);
    }

    if (playerNo < 2) {
        y = -0x20;
    } else {
        y = 0x110;
    }

    HuPrcSleep(0x14);
    GwPlayer[playerNo].itemNo[MBItemFind(playerNo, ITEM_BOO_REPELLENT)] = ITEM_NONE;
    MBItemRemoveEmpty(playerNo);
    MBStatusItemIconSprReinit(playerNo);

    // TODO: this sure is some cod...
    while (1) {
        if (playerNo < 2) {
            y += 5;
            if (y > 50) {
                break;
            }
        } else {
            y -= 5;
            if (y < 210) {
                break;
            }
        }
    loop:
        func_80054904_main(grpId, 0, x, y);
        HuPrcVSleep();

        if (playerNo < 2) {
            y += 5;
            if (y < 51) {
                goto loop;
            }
            break;
        }
    }

    HuPrcSleep(0xA);
    HuSprAttrReset(grpId, 1, 0x8000);
    sfx = HuAudFXPlay(0x14C);
    mb5ev_booRepellentPlayer = playerNo;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            proc = omAddPrcObj(MB5Ev_BooRepellentPuff, 0x4002, 0, 0);
            proc->user_data = (void *)i;
            HuPrcSleep(2);
        }
        HuPrcSleep(5);
    }

    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    HuAudFXStop(sfx);
    func_80055458_main(grpId, 1, 0);

    for (alpha = 0xFF; alpha >= 0; alpha -= 30) {
        func_80055458_main(grpId, 0, alpha);
        HuPrcVSleep();
    }

    func_80055458_main(grpId, 0, 0);
    HuSprGrpKill(grpId);
    HuSprKill(mb5ev_booRepellentSprId);
    HuSprKill(charmSpr);
    HuSprKill(booSpr);
    omDelPrcObj(NULL);
}

// Fades out an item that has no use from the menu.
void MB5Ev_ItemNullUse(void) {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process: one coin flying from the card.
void MB5Ev_KoopaKardCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb5ev_koopaKardCoinModel);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_8008A2A0_main(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

void MB5Ev_KoopaKardCoinCreate(void *card) {
    Process *process = omAddPrcObj(MB5Ev_KoopaKardCoin, 0x1000, 0, 0);

    process->user_data = card;
}

// Process: spins the card, then shrinks it and uses the item up.
void MB5Ev_KoopaKardSpin(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *system = &GwSystem;

    while (1) {
        mb5ev_koopaKardModel->rot.x = -sindf(angle);
        mb5ev_koopaKardModel->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }

        if (*done != 0) {
            mb5ev_koopaKardModel->scale.x =
                mb5ev_koopaKardModel->scale.y =
                    mb5ev_koopaKardModel->scale.z = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    mb5ev_koopaKardModel->scale.x =
        mb5ev_koopaKardModel->scale.y =
            mb5ev_koopaKardModel->scale.z = 0.0f;
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_KOOPA_KARD)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBModelKill(mb5ev_koopaKardModel);
    omDelPrcObj(NULL);
}

// Koopa Kard: the current player takes all the bank's coins.
void MB5Ev_KoopaKard(void) {
    s32 flag = 0;
    GW_SYSTEM *system = &GwSystem;
    void *data;
    UnkVibrateProcess *process;
    s32 positionX;
    s32 positionY;
    s32 bankCoins;
    s32 coinCount;
    s32 spriteId;
    f32 coinStep;
    f32 coinProgress;

    mbItemCursorGrpId = HuSprGrpCreate(1, 5);
    data = DataRead(D_80101040_shared_board[GwPlayer[system->current_player_index].chr]);
    spriteId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(mbItemCursorGrpId, 0, spriteId, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 10);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    MBStatusItemPosGet(-1, 0, &positionX, &positionY);
    func_80054904_main(mbItemCursorGrpId, 0, positionX, positionY);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    MBItemSelNoSet(MBItemFind(-1, 0xF));
    MB5Ev_ItemUseStart();

    mb5ev_koopaKardModel = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb5ev_koopaKardModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    mb5ev_koopaKardModel->velocity.x = 100.0f;
    while (30.0f < mb5ev_koopaKardModel->velocity.x) {
        mb5ev_koopaKardModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB5Ev_KoopaKardSpin, 0x4002, 0, 0)->user_data = &flag;
    process = MBPlayerVibrateObjCreate(-1, 4, 5);

    bankCoins = GwSystem.bank_coins;
    coinStep = (f32)bankCoins / 30.0f;
    coinProgress = 0.0f;
    mb5ev_koopaKardCoinModel = MBModelCreate(0x19, NULL);
    MBModelTempAllocFree(mb5ev_koopaKardCoinModel);
    MBModelDispOff(mb5ev_koopaKardCoinModel);
    if (bankCoins != 0) {
        while (bankCoins != 0) {
            coinProgress += coinStep;
            coinCount = 0;
            while (coinProgress >= 1.0f) {
                coinProgress -= 1.0f;
                coinCount++;
            }
            if (coinCount != 0) {
                MB5Ev_KoopaKardCoinCreate(mb5ev_koopaKardModel);
                if (bankCoins - coinCount < 0) {
                    coinCount = bankCoins;
                }
                bankCoins -= coinCount;
                MBPlayerCoinAdd(system->current_player_index, coinCount);
                HuAudFXPlay(0x106);
                GwSystem.bank_coins -= coinCount;
                MB5_BankCoinUpdate();
                HuPrcSleep(5);
            }
        }
    }

    MBPlayerVibrateObjKill(process);
    flag = 1;
    HuPrcSleep(20);
    MBModelKill(mb5ev_koopaKardCoinModel);
    MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    func_8004ACE0_main(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Menu choosing another player for an item.
s32 MB5Ev_ItemTargetChoiceGet(u8 *enabled, s32 barter) {
    s32 delay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)buttons = *(Unk4Bytes *)mb5ev_choicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                delay = 1; // Required for matching register allocation.
                if (barter != 0) {
                    delay = mb5_comBarterTarget + 1;
                } else {
                    delay = mb5_comPlunderTarget + 1;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, buttons[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (delay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; delay != 0; j++) {
            if (--delay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3],
                                   func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = func_8005E1D8_main(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Process: fades out a player's item icons.
void MB5Ev_ItemStatusFadeOut(void) {
    Process *prc = HuPrcCurrentGet();
    s32 playerIdx = (s32)prc->user_data;
    s32 j;
    s32 val;
    s32 unk[2]; // unreferenced; preserves an 8-byte stack slot

    MBPlayerVibrate(((s16 *)&prc->user_data)[1], 4);

    for (val = 0x80; val > 0; val -= 0xA) {
        for (j = 0; j < 3; j++) {
            if (GwPlayer[playerIdx].itemNo[j] != -1) {
                MBStatusItemTPLvlSet(playerIdx, j, val);
            }
        }
        HuPrcVSleep();
    }

    for (j = 0; j < 3; j++) {
        if (GwPlayer[playerIdx].itemNo[j] != -1) {
            MBStatusItemTPLvlSet(playerIdx, j, 0);
        }
    }
    omDelPrcObj(NULL);
}

// Process: puts your icons over another player's slots and fades them in.
void MB5Ev_ItemStatusFadeIn(void) {
    Process *process = HuPrcCurrentGet();
    s32 playerIndex = (s32)process->user_data;
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 alpha;
    s32 itemIndex;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;

    for (i = 0, itemIndex = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            MBStatusItemScaleSet(system->current_player_index, i, 1.0f, 1.0f);
            MBStatusItemPosGet(playerIndex, itemIndex, &xPos, &yPos);
            MBStatusItemPosSet(system->current_player_index, i, xPos, yPos);
            itemIndex += (i != MBItemSelNoGet());
        }
    }

    for (alpha = 0; alpha < 0x80; alpha += 0x14) {
        for (i = 0; i < 3; i++) {
            if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
                if (i != MBItemSelNoGet()) {
                    MBStatusItemTPLvlSet(system->current_player_index, i, alpha);
                }
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            if (i != MBItemSelNoGet()) {
                MBStatusItemTPLvlSet(system->current_player_index, i, 0x80);
            }
        }
    }
    omDelPrcObj(NULL);
}

// Barter Box: swaps all items with another player.
void MB5Ev_ItemExchangeBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Vec2f position;
    Vec2f target;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    u16 spriteId;
    Object *box;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer;
    s32 noAnimation = 0;
    s32 itemCount;
    s32 itemSlot;
    s32 sleepTime;
    s32 i;
    s32 j;
    s32 item;
    f32 angle;
    f32 angleStep;
    f32 spinStep;
    f32 scale;
    f32 scaleY;
    f32 itemAngle;
    f32 scaleZ;
    f32 finalScale;

    MB5Ev_ItemUseStart();
    box = MBModelCreate(0x20, NULL);
    func_8001C2FC_main(box->omObj1->model[0], 0x20000, 0x20000);
    func_8001C448_main(box->omObj1->model[0]);
    func_8001C954_main(box->omObj1->model[0]);
    func_8001C514_main(box->omObj1->model[0]);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(box->omObj1->model[0], 2, 1);
    box->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (box->velocity.x > 30.0f) {
        box->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    for (itemSlot = 0; itemSlot < 4; itemSlot++) {
        if (GwSystem.current_player_index == itemSlot) {
            playerNames[itemSlot][0] = 1;
            choices[itemSlot] = 0;
        } else {
            playerNames[itemSlot][0] = 8;
            choices[itemSlot] = 1;
        }
        func_800E2260_shared_board(itemSlot, &playerNames[itemSlot][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB5Ev_ItemTargetChoiceGet(choices, 1);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    itemSlot = MBItemSelNoGet();
    if (GwPlayer[GwSystem.current_player_index].itemNo[itemSlot] == 0x10 &&
        MBItemFindEmpty(GwSystem.current_player_index) == 1 && MBItemFindEmpty(targetPlayer) == 0) {
        noAnimation = 1;
    }

    if (!noAnimation) {
        HuAudFXPlay(0x149);
        func_8001C814_main(box->omObj1->model[0], 1, 0);
        HuPrcSleep(20);
        position.x = 160.0f;
        position.y = 84.0f;
        for (itemSlot = 0; itemSlot < 3; itemSlot++) {
            for (j = 0; j < 3; j++) {
                spriteId = 0x4790;
                if (j == itemSlot) {
                    spriteId = 0x4786;
                }
                MBStatusItemPriSet(system->current_player_index, j, spriteId);
            }
            if (GwPlayer[system->current_player_index].itemNo[itemSlot] != -1) {
                if (itemSlot != MBItemSelNoGet()) {
                    MB5Ev_ItemSlotMove(system->current_player_index, itemSlot, 10, &position.x, 0);
                    HuPrcSleep(2);
                }
            }
        }
        func_8001C814_main(box->omObj1->model[0], 4, 4);
        while (HmfModelData[box->omObj1->model[0]].unk40 != 0.0f) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x150);
        HuPrcSleep(20);
        process = omAddPrcObj(MB5Ev_ItemStatusFadeOut, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        HuAudFXPlay(0x151);

        angle = 0.0f;
        spinStep = 5.0f;
        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            spinStep += 2.0f;
            if (spinStep > 45.0f) {
                spinStep = 45.0f;
                if (i++ >= 31) {
                    break;
                }
            }
            HuPrcVSleep();
        }

        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
                if (++i >= 2) {
                    break;
                }
            }
            spinStep -= 2.0f;
            if (spinStep < 5.0f) {
                spinStep = 5.0f;
            }
            HuPrcVSleep();
        }
        box->rot.x = 0.0f;
        box->rot.z = 1.0f;
        HuAudFXPlay(0x152);
        for (itemSlot = 0; itemSlot < 1441; itemSlot += 40) {
            scale = itemSlot;
            angleStep = sindf(scale) / 1.5f + 1.0f;
            scaleY = sindf(scale) / 1.5f + 1.0f;
            scaleZ = sindf(scale) / 1.5f + 1.0f;
            HuVecCopyXYZ(&box->scale, angleStep, scaleY, scaleZ);
            HuPrcVSleep();
        }

        HuAudFXPlay(0x149);
        func_8001C814_main(box->omObj1->model[0], 4, 0);
        HuPrcSleep(20);
        process = omAddPrcObj(MB5Ev_ItemStatusFadeIn, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB5Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB5Ev_ItemSlotMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB5Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB5Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB5Ev_ItemSlotMove(targetPlayer, 2, 7, &target.x, 2);
                break;
        }
        HuPrcSleep(2);
    }

    itemSlot = MBItemSelNoGet();
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    for (itemSlot = 0; itemSlot < 3; itemSlot++) {
        item = GwPlayer[targetPlayer].itemNo[itemSlot];
        GwPlayer[targetPlayer].itemNo[itemSlot] = GwPlayer[system->current_player_index].itemNo[itemSlot];
        GwPlayer[system->current_player_index].itemNo[itemSlot] = item;
    }
    if (!noAnimation) {
        MBStatusItemSprKill(-1);
        MBStatusItemSprKill(targetPlayer);
        sleepTime = 10;
    } else {
        sleepTime = 20;
    }
    HuPrcSleep(sleepTime);
    HuAudFXPlay(0x15B);
    finalScale = 0.1f;
    for (i = 0; i < 20; i++) {
        finalScale += 0.044999998f;
        func_8001D558_main(box->omObj1->model[0], finalScale, finalScale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(box);

    if (noAnimation) {
        func_8004ACE0_main(0x286, system->current_player_index);
        MBPlayerMotionSet(-1, 3, 0);
        HuPrcSleep(70);
    } else {
        func_8004ACE0_main(0x274, system->current_player_index);
        MBPlayerMotionSet(-1, 5, 0);
        HuPrcSleep(50);
    }
    func_800F2388_shared_board(-1, -1, 0, 10, 2);
    MBDlgWinInsertCreate(-1, noAnimation ? 0x3A2E : 0x3A2D,
                         mbCharNameMesTbl[GwPlayer[system->current_player_index].chr],
                         mbCharNameMesTbl[GwPlayer[targetPlayer].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
}

// Process: plays a short model animation above the Game Guy model.
void MB5Ev_GameGuyPoof(void) {
    ModelAnimWork *data = HuPrcCurrentGet()->user_data;
    Object *obj1 = data->obj1;
    Object *obj2 = data->obj2;

    MBMotionSet(obj1, -1, data->state);
    HuVecCopy3F(&obj1->coords, &obj2->coords);
    obj1->coords.y += obj2->velocity.x - 10.0f;
    func_800D9A40_shared_board(obj1);
    while (MBMotionCheck(obj1) == 0 && data->flag == 0) {
        HuPrcVSleep();
    }
    MBModelKill(obj1);
    omDelPrcObj(0);
}

// Process: flies the Game Guy model to the chosen player.
void MB5Ev_GameGuyMove(void) {
    s32 *processFlag = HuPrcCurrentGet()->user_data;
    Object *gameGuyModel = mb5ev_gameGuyModel;
    Object *model;
    Process *process;
    ModelAnimWork *work;
    s32 effect;
    f32 angle;
    f32 angleStep;
    f32 fallSpeed;
    f32 scale;
    s32 i;

    model = MBModelCreate(0x45, NULL);
    MBModelDispOff(model);
    effect = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(effect, 1.0f, 20.0f, 1.0f);
    func_8000D018_main(effect, 10.0f);
    func_8001C8A8_main(effect, 1);
    HuAudFXPlay(0x24C);

    angle = 0.0f;
    angleStep = 2.0f;
    while (angleStep < 80.0f) {
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        angleStep += 1.0f;
        if (angleStep > 80.0f) {
            angleStep = 80.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14A);
    while (gameGuyModel->velocity.x < 110.0f) {
        gameGuyModel->velocity.x += 7.0f;
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    *processFlag = 0;
    while (*processFlag == 0) {
        if (mb5ev_gameGuyTarget != -1) {
            HuVecCopy3F(&gameGuyModel->coords,
                        &MBPlayerGet(mb5ev_gameGuyTarget)->player_obj->coords);
            func_8000CFA4_main(effect, gameGuyModel->coords.x,
                               gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14B);
    fallSpeed = 3.0f;
    while (gameGuyModel->velocity.x > 30.0f) {
        gameGuyModel->velocity.x -= fallSpeed;
        if (fallSpeed > 1.0f) {
            fallSpeed -= 0.2f;
        }
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (angleStep > 15.0f) {
            angleStep -= 3.0f;
        } else {
            angleStep -= 0.5f;
        }
        if (angleStep < 1.0f) {
            break;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    func_8000D044_main(effect);
    process = omAddPrcObj(MB5Ev_GameGuyPoof, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x20);
    process->user_data = work;
    work->obj1 = model;
    work->obj2 = gameGuyModel;
    work->state = 0;
    work->flag = 0;
    HuPrcSleep(3);
    *processFlag = 0;
    HuAudFXPlay(0x24D);

    i = 0;
    scale = 0.1f;
    for (; i < 20; i++) {
        scale += 0.044999998f;
        func_8001D558_main(gameGuyModel->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(gameGuyModel);
    omDelPrcObj(NULL);
}

// Game Guy item: the chosen player gambles all their coins.
void MB5Ev_ItemGambleCoin(void) {
    Object *coinModel;
    Object *gameGuyModel;
    Object *playerObj;
    Process *process;
    GW_SYSTEM *system;
    s32 choice;
    s32 itemSlot;
    s32 rewardIndex;
    s32 randomValue;
    s32 rewardAmount;
    s32 i;
    struct {
        s32 processFlag;
        s32 pad;
        char rewardText[0x10];
    } locals;

    system = &GwSystem;
    MB5Ev_ItemUseStart();
    itemSlot = MBItemFind(-1, 0x11);
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    coinModel = MBModelCreate(0x3E, 0);
    Hu3DModelScaleSet(coinModel->omObj1->model[0], 0, 0, 0);
    MBModelTempAllocFree(coinModel);
    coinModel->velocity.x = 30.0f;
    MBModelDispOff(coinModel);

    gameGuyModel = MBModelCreate(0x43, 0);
    mb5ev_gameGuyModel = gameGuyModel;
    func_8001C2FC_main(gameGuyModel->omObj1->model[0], 0x20000, 0x20000);
    func_8001C448_main(gameGuyModel->omObj1->model[0]);
    func_8001C954_main(gameGuyModel->omObj1->model[0]);
    func_8001C514_main(gameGuyModel->omObj1->model[0]);
    HuVecCopy3F(&gameGuyModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(gameGuyModel->omObj1->model[0], 2, 1);
    gameGuyModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (gameGuyModel->velocity.x > 30.0f) {
        gameGuyModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

selectPlayer:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB5Ev_ChoiceGet(0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice >= 0) {
        if (choice < 4) {
            goto validChoice;
        }
        if (choice == 4) {
            choice = func_800EF0D8_shared_board(0);
            goto validChoice;
        }
    }
    MB5_MapScrollSimple();
    D_800CB99C_main = 1;
    func_80049FB8_main();
    goto selectPlayer;

validChoice:
    locals.processFlag = 1;
    process = omAddPrcObj(MB5Ev_GameGuyMove, 0x4002, 0, 0);
    process->user_data = &locals.processFlag;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    if (choice != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb5ev_gameGuyTarget = choice;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(choice)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(choice)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(10);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(30);
        mb5ev_gameGuyTarget = choice;
    }

    locals.processFlag = 1;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(choice)->player_obj;
    process = func_800EDB98_shared_board(coinModel, 5.0f, 2.0f);
    HuVecCopy3F(&coinModel->coords, &playerObj->coords);
    func_800D9A40_shared_board(coinModel);
    coinModel->scale.x = coinModel->scale.y = coinModel->scale.z = 0.0f;
    while (coinModel->scale.x < 1.0f) {
        coinModel->scale.x = coinModel->scale.y = coinModel->scale.z += 0.2f;
        HuPrcVSleep();
    }

    MBPlayerVibrate(choice, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[choice].coin != 0) {
        MB5Ev_MesWinShow(10, 0x2F00, -1, choice);
        GwPlayer[choice].gameCoin = GwPlayer[choice].coin;
        MBCoinChangeCreate(choice, -GwPlayer[choice].coin);
        MBCoinTakeCreate(choice, -GwPlayer[choice].coin);
        HuPrcSleep(30);
        MB5Ev_MesWinShow(10, 0x2F02, -1, choice);
        omDelPrcObj(process);
        while (coinModel->velocity.x >= 10.0f) {
            coinModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        while (coinModel->velocity.x < 100.0f) {
            coinModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB5Ev_MesWinShow(10, 0x2F01, -1, choice);
        omDelPrcObj(process);
        while (coinModel->velocity.x <= 100.0f) {
            coinModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(coinModel);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBPlayerComCheck((s16)choice) != 0 && system->show_com_minigames != 0) {
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBModelKill(coinModel);
        func_800EE688_shared_board(playerObj, 0, 0);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        randomValue = MBRand(100.0f) + 1;
        for (rewardIndex = 0; rewardIndex < 7; rewardIndex++) {
            if (randomValue <= mb5ev_gameGuyReward[rewardIndex].threshold) {
                break;
            }
        }
        if (mb5ev_gameGuyReward[rewardIndex].multiplier != 0) {
            rewardAmount = GwPlayer[choice].gameCoin * mb5ev_gameGuyReward[rewardIndex].multiplier;
            if (rewardAmount >= 1000) {
                rewardAmount = 999;
            }
            sprintf(locals.rewardText, "%d", rewardAmount);
            MBDlgWinInsertCreate(-1, 0x2F03, (s32)locals.rewardText, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(choice, rewardAmount);
            MBCoinTakeCreate(choice, rewardAmount);
            HuPrcSleep(20);
        } else {
            MBDlgWinExec(-1, 0x2F04);
        }
        HuPrcSleep(10);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (func_800DEB2C_shared_board(system->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].group = 1;
    }
    MBPlayerGet(choice)->group = 0;
    randomValue = MBRand(100.0f);
    for (rewardIndex = 0; (u32)rewardIndex < 3; rewardIndex++) {
        if (randomValue < mb5ev_gameGuyGameOdds[rewardIndex]) {
            break;
        }
    }
    if (rewardIndex == 3) {
        rewardIndex = 2;
    }
    system->minigame_index = mb5ev_gameGuyGameTbl[rewardIndex];
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FC998_shared_board();
    func_8004A0E0_main();
    func_800FF7F0_shared_board(2);
    HuPrcSleep(-1);
}

// Moves a sprite to a point over some frames.
void MB5Ev_After5SprMove(s32 sprGrp, s32 frames, f32 *target) {
    f32 curX;
    f32 curY;
    f32 stepX;
    f32 stepY;

    MBStatusSprPosGet((s16)sprGrp, 0, &curX, &curY);
    stepX = (target[0] - curX) / frames;
    stepY = (target[1] - curY) / frames;
    while (frames != 0) {
        curX += stepX;
        curY += stepY;
        func_80054904_main(sprGrp, 0, curX, curY);
        HuPrcVSleep();
        frames--;
    }
    func_80054904_main(sprGrp, 0, target[0], target[1]);
}

// Process: fades in one of the number sprites.
void MB5Ev_After5NumShow(void) {
    s32 idx;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    divisor = 10;

    switch (idx) {
        case 0:
            func_80054904_main(mb5ev_after5SprGrp[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            func_80054904_main(mb5ev_after5SprGrp[idx], 0, 0x7A, 0x39);
            break;
        default:
            func_80054904_main(mb5ev_after5SprGrp[idx], 0, 0xA0, 0x98);
            divisor = 30;
            break;
    }

    HuSprAttrReset(mb5ev_after5SprGrp[idx], 0, 0x8000U);
    for (i = 0; i < 255; i += 255 / divisor) {
        func_80055458_main(mb5ev_after5SprGrp[idx], 0, i & 0xFFFF);
        HuPrcVSleep();
    }

    func_80055458_main(mb5ev_after5SprGrp[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Changes the color of the last number.
void MB5Ev_After5NumColor(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i;
    s32 j;

    for (i = 0; i <= 0; i++) {
        color.r = mb5ev_after5Color[i].r;
        color.g = mb5ev_after5Color[i].g;
        color.b = mb5ev_after5Color[i].b;

        step.r = (mb5ev_after5Color[i + 1].r - color.r) / 30;
        step.g = (mb5ev_after5Color[i + 1].g - color.g) / 30;
        step.b = (mb5ev_after5Color[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            func_80055420_main(mb5ev_after5SprGrp[3], 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        func_80055420_main(mb5ev_after5SprGrp[3], 0, mb5ev_after5Color[i + 1].r, mb5ev_after5Color[i + 1].g, mb5ev_after5Color[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Process: the growing, spinning effect.
void MB5Ev_After5Effect(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    Object *model;
    f32 scale;
    f32 angle;
    f32 wait_angle_step;

    HuAudFXPlay(0x143);
    model = mb5ev_after5Model;
    func_800D9A40_shared_board(model);

    angle = 0.0f;
    for (scale = 1.0f; scale < 18.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 1) {
        wait_angle_step = 20.0f;
        while (*state != 1) {
            func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += wait_angle_step;
            HuPrcVSleep();
        }
    }

    for (; scale < 40.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 2) {
        scale = 20.0f;
        while (*state != 2) {
            func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += scale;
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    omDelPrcObj(0);
}

// Wacky Watch: makes it the last 5 turns.
void MB5Ev_ItemAfter5(void) {
    s32 sprIds[4];
    f32 target[2];
    s32 iconX;
    s32 iconY;
    f32 startX;
    f32 startY;
    s32 effectState;
    Process *process;
    f32 scaleX;
    f32 angle;
    s32 x;
    s32 itemGrp;
    s32 itemSprId;
    void *vibrate;
    s32 lastShown;
    s32 var_v0;
    s32 pastPoint;
    void *data;
    Object *model;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 temp;
    s16 grp;

    itemGrp = HuSprGrpCreate(1, 0);
    data = DataRead(D_8010197C_shared_board[18]);
    itemSprId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(itemGrp, 0, itemSprId, 0);
    HuSprPriSet(itemGrp, 0, 0x4776U);
    HuSprAttrSet(itemGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb5ev_after5SprGrp[i] = HuSprGrpCreate(1, 0);
        data = DataRead((i + 0x1BB) | 0x130000);
        sprIds[i] = func_80055810_main(data);
        DataClose(data);
        func_80055024_main(mb5ev_after5SprGrp[i], 0, sprIds[i], 0);
        HuSprPriSet(mb5ev_after5SprGrp[i], 0, 0x4780U);
        HuSprAttrSet(mb5ev_after5SprGrp[i], 0, 0x980CU);
        func_80055458_main(mb5ev_after5SprGrp[i], 0, 0U);
        func_80055420_main(mb5ev_after5SprGrp[i], 0, 0xFF, 0xFF, 0);
    }
    model = MBModelCreate(0x46, NULL);
    mb5ev_after5Model = model;
    func_8001C258_main(model->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(model->omObj1->model[0], 0x1800);
    func_8001C448_main(model->omObj1->model[0]);
    grp = itemGrp;
    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&model->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(model);
    MBModelDispOff(model);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    func_80054904_main(grp, 0, iconX, iconY);
    target[0] = 160.0f;
    target[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB5Ev_After5SprMove(itemGrp, 0x1E, target);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    target[0] = 203.0f;
    target[1] = 44.0f;
    MB5Ev_After5SprMove(itemGrp, 0xA, target);
    process = omAddPrcObj(MB5Ev_After5NumShow, 0x4002U, 0, 0);
    process->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB5Ev_After5SprMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    process = omAddPrcObj(MB5Ev_After5NumShow, 0x4002U, 0, 0);
    process->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB5Ev_After5SprMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet(grp, 0, &startX, &startY);
    for (angle = 0.0f, lastShown = 0; angle < 90.0f; angle += 3.6f) {
        func_80054904_main(itemGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            pastPoint = 0;
        } else {
            pastPoint = 1;
        }
        temp = pastPoint != 0;
        if (temp && lastShown == 0) {
            lastShown = 1;
            process = omAddPrcObj(MB5Ev_After5NumShow, 0x4002U, 0, 0);
            process->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), process);
        }
        HuPrcVSleep();
    }

    x = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    func_80054904_main(itemGrp, 0, x, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        func_80055458_main(itemGrp, 0, j);
    }

    HuSprGrpKill(itemGrp);
    HuSprKill(itemSprId);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb5ev_after5SprGrp[i], 0, 0x8000);
    }

    HuSprAttrReset(mb5ev_after5SprGrp[3], 0, 0x8000U);
    func_80055458_main(mb5ev_after5SprGrp[3], 0, 0xFFU);
    func_80054904_main(mb5ev_after5SprGrp[3], 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB5Ev_After5NumColor, 0x4002U, 0, 0));
    effectState = 0;
    omAddPrcObj(MB5Ev_After5Effect, 0x4002U, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vibrate = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scaleX = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb5ev_after5SprGrp[3], 0, scaleX, (sindf(i) / 3.0f) + 1.0f);
        if (i >= (2880 / 2 + 1)) {
            effectState = 1;
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x129);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x32);
    MBPlayerVibrateObjKill(vibrate);

    for (angle = 0.0f; WipeStatGet() != 0; angle += 0.1f) {
        HuSprScaleSet(mb5ev_after5SprGrp[3], 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb5ev_after5SprGrp[i]);
        HuSprKill(sprIds[i]);
    }

    WipeCreateIn(0xB, 0x5A);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBDlgResultWinExec(0x3A23);
    GwSystem.wackyWatchUsedState = 2;
}

// Shows the direction arrows at a junction and applies the choice.
void MB5Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **treeTbl) {
    BranchPair *links = (BranchPair *)linkTbl;
    DecisionTreeNonLeafNode **trees = (DecisionTreeNonLeafNode **)treeTbl;
    GW_PLAYER *player;
    UnkEA790Struct *win;
    BranchLink *link;
    s32 back;
    s32 sel;
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s16 *temp;
    DecisionTreeNonLeafNode **tree;

    link = links[0];
    tree = trees;
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB5_BranchHelpStart();
    player = MBPlayerGet(GwSystem.current_player_index);
    back = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 2; col++) {
            if (masu[row][col] == back) {
                break;
            }
        }
        if (col == 2) {
            break;
        }
    }

    temp = masu[row];
    link += row * 2;
    win = func_800D76A0_shared_board(GwSystem.current_player_index, temp);
    func_800D742C_shared_board(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(tree[row]);
        for (i = 0; i < count; i++) {
            func_800D7250_shared_board(win, -2);
        }
        func_800D7250_shared_board(win, -4);
    }

    sel = func_800D7518_shared_board(win);
    func_800D6CA0_shared_board(win);
    MB5_BranchHelpEnd();

    if (sel) {
        link++;
    }

    MBMoveNextMasuSet(-1, link->link, link->idx);
    switch (link->rev) {
        case 0:
            player->rev &= ~1;
            break;
        case 1:
            player->rev |= 1;
            break;
    }
}

// Removes the model that follows a player with a mushroom effect.
void MB5Ev_StatusMarkKill(s32 playerIndex) {
    if (mb5ev_statusMarkObj[playerIndex] != NULL) {
        omDelObj(mb5ev_statusMarkObj[playerIndex]);
        mb5ev_statusMarkObj[playerIndex] = NULL;
    }
    if (mb5ev_statusMarkModel[playerIndex] != NULL) {
        MBModelKill(mb5ev_statusMarkModel[playerIndex]);
        mb5ev_statusMarkModel[playerIndex] = NULL;
    }
}

void MB5Ev_StatusMarkObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb5ev_statusMarkObj[i] != NULL) {
            omDelObj(mb5ev_statusMarkObj[i]);
            mb5ev_statusMarkObj[i] = NULL;
        }
    }
}

// Keeps the model circling its player.
void MB5Ev_StatusMarkMain(omObjData *obj) {
    GW_PLAYER *player;
    Object *model;
    s32 playerNo;

    playerNo = obj->work[0];

    if ((GwSystem.current_player_index == 4) && (obj->work[2] == 0)) {
        if (obj->work[1] == 0) {
            obj->work[1] = 0x28;
            return;
        }
        obj->work[1]--;
        if (obj->work[1] != 0) {
            return;
        }
        obj->work[2] = 1;
    }

    player = MBPlayerGet(playerNo);
    model = mb5ev_statusMarkModel[playerNo];
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->velocity.x = player->player_obj->velocity.x + 20.0f;
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    model->coords.x += sindf(obj->rot.x) * obj->trans.x;
    model->coords.z += cosdf(obj->rot.x) * obj->trans.x;

    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->trans.x <= 5.0f) {
        obj->trans.x += 0.25f;
    }

    if (player->player_obj->flags & 8) {
        func_800D9A40_shared_board(model);
    } else {
        MBModelDispOff(model);
    }
}

void MB5Ev_StatusMarkModelCreate(s32 arg0, s32 arg1) {
    GW_PLAYER *player = MBPlayerGet(arg0);
    Object *obj;
    u8 modelId;

    if (mb5ev_statusMarkModel[arg0] == NULL) {
        switch (arg1) {
            case 0:
                modelId = 0x3F;
                break;
            case 1:
                modelId = 0x40;
                break;
            case 2:
                modelId = 0x41;
                break;
            default:
                modelId = 0x42;
                break;
        }

        obj = MBModelCreate(modelId, NULL);
        MBModelTempAllocFree(obj);
        mb5ev_statusMarkModel[arg0] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        func_800D9A40_shared_board(mb5ev_statusMarkModel[arg0]);
    }
}

void MB5Ev_StatusMarkObjCreate(s32 index) {
    mb5ev_statusMarkObj[index] = omAddObj(0x3FFF, 0, 0, -1, MB5Ev_StatusMarkMain);
    mb5ev_statusMarkObj[index]->work[0] = index;
    mb5ev_statusMarkObj[index]->work[1] = 0;
    mb5ev_statusMarkObj[index]->work[2] = 0;
    mb5ev_statusMarkObj[index]->rot.x = MBRand(360.0f);
    mb5ev_statusMarkObj[index]->trans.x = 0.0f;
}

// Recreates the models from each player's status bits.
void MB5Ev_StatusMarkCreateAll(void) {
    s32 markType;
    s32 i;

    for (i = 0; i < 4; i++) {
        mb5ev_statusMarkObj[i] = 0;
        mb5ev_statusMarkModel[i] = 0;

        if (MBPlayerGet(i)->rev & 2) {
            markType = 0;
        } else {
            markType = -1;
        }

        if (MBPlayerGet(i)->rev & 4) {
            markType = 1;
        }
        if (MBPlayerGet(i)->rev & 0x20) {
            markType = 2;
        }
        if (MBPlayerGet(i)->rev & 0x40) {
            markType = 3;
        }
        if (markType != -1) {
            MB5Ev_StatusMarkModelCreate(i, markType);
            MB5Ev_StatusMarkObjCreate(i);
        }
    }

    func_800F8D54_shared_board(&MB5Ev_StatusMarkObjKillAll);
}

// Start of turn: announces and clears a Poison Mushroom.
void MB5Ev_NKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    f32 scale;

    if ((((*slowDiceFlags >> loc->current_player_index) & 1))) {
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        if ((player->rev & 0x20) || ((player->rev & 8) && !(player->rev & 2))) {
            MBDlgWinExec(-1, 0x4219);
        } else {
            MBDlgWinExec(-1, 0x3A07);
        }

        if (player->rev & 2) {
            if (mb5ev_statusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb5ev_statusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB5Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 8) {
            if (mb5ev_statusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb5ev_statusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB5Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xD5;
    }
}

void func_800DCA64_shared_board(s32);
void func_800DC128_shared_board(s32);

// Item hook 0xC: removes the status with bit 8.
void MB5Ev_ItemKoopaNKinoko(void) {
    GW_SYSTEM *sys = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 8) {
        func_800DCA64_shared_board(sys->current_player_index);
        GWBoardFlagSet(0x10);
        GwSystem.slow_dice_flags &= ~(1 << sys->current_player_index);
        MBDlgWinExec(-1, 0x4219);
        if (mb5ev_statusMarkModel[sys->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb5ev_statusMarkModel[sys->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB5Ev_StatusMarkKill(sys->current_player_index);
        player->rev &= ~0x28;
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(sys->current_player_index);
        HuPrcSleep(15);
    }
}

// Process: stops a rumble after 60 frames.
void MB5Ev_VibrateStopProc() {
    void *data;
    s32 i;

    i = 0x3C;
    data = HuPrcCurrentGet()->user_data;

    while (i != 0) {
        HuPrcVSleep();
        i--;
    }

    MBPlayerVibrateObjKill(data);
    omDelPrcObj(NULL);
}

// Poison Mushroom used on a chosen player.
void MB5Ev_ItemNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    UnkVibrateProcess *vib;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB5Ev_ChoiceGet(2, mb5_comNKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    GwSystem.slow_dice_flags |= 1 << targetPlayer;
    player = MBPlayerGet(targetPlayer);

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB5Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 2;
    MB5Ev_StatusMarkModelCreate(targetPlayer, 0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    MB5Ev_StatusMarkObjCreate(targetPlayer);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    omAddPrcObj(MB5Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (player->rev & 0x80) {
        MBDlgWinExec(-1, 0x3A09);
    }
    MBDlgWinExec(-1, 0x3A06);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        GWBoardFlagSet(0x10);
        MBDlgWinExec(-1, 0x3A07);
        for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
            HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, 0.0f, 0.0f, 0.0f);
        MB5Ev_StatusMarkKill(loc->current_player_index);
        func_800DCA64_shared_board(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// Start of turn: announces and clears a Reverse Mushroom.
void MB5Ev_RKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x80) {
        if ((player->rev & 0x40) || ((player->rev & 0x10) && !(player->rev & 4))) {
            MBDlgWinExec(-1, 0x421C);
        } else {
            MBDlgWinExec(-1, 0x3A03);
        }
        if (player->rev & 4) {
            if (mb5ev_statusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb5ev_statusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB5Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 0x10) {
            if (mb5ev_statusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb5ev_statusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB5Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xAB;
    }
}

// Item hook 0xD: removes the status with bit 0x10.
void MB5Ev_ItemKoopaRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x10) {
        func_800DCA64_shared_board(loc->current_player_index);
        MBDlgWinExec(-1, 0x421C);
        if (mb5ev_statusMarkModel[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb5ev_statusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB5Ev_StatusMarkKill(loc->current_player_index);
        player->rev &= 0xAF;
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Reverse Mushroom used on a chosen player.
void MB5Ev_ItemRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;
    UnkVibrateProcess *vib;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB5Ev_ChoiceGet(2, mb5_comRKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    player = MBPlayerGet(targetPlayer);
    player->rev |= 0x80;

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB5Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(targetPlayer, 3);
    MB5Ev_StatusMarkModelCreate(targetPlayer, 1);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb5ev_statusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    MB5Ev_StatusMarkObjCreate(targetPlayer);
    omAddPrcObj(MB5Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (((previousPlayer == targetPlayer) && (func_800DEB2C_shared_board(previousPlayer) == 3)) ||
        ((GwSystem.slow_dice_flags >> targetPlayer) & 1)) {
        MBDlgWinExec(-1, 0x3A05);
    }
    MBDlgWinExec(-1, 0x3A02);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        MB5Ev_RKinokoTurnStart();
    }
}

// Plunder Chest: takes a random item from another player.
void MB5Ev_ItemRobBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Object *chest;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer = 0;
    s32 itemSlot;
    s32 i;
    f32 angle;
    u32 *motion;

    MB5Ev_ItemUseStart();
    chest = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(chest->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&chest->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(chest->omObj1->model[0], 2, 1);
    chest->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (chest->velocity.x > 30.0f) {
        chest->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    if (targetPlayer != 0) {
        for (i = 0; i < 1081; i += 30) {
            angle = sindf((f32)i) / 2.0f + 1.0f;
            HuVecCopyXYZ(&chest->scale, angle, sindf((f32)i) / 2.0f + 1.0f,
                         sindf((f32)i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x149);
    func_8001C814_main(chest->omObj1->model[0], 1, 0);
    HuPrcSleep(20);

    for (i = 0; i < 4; i++) {
        if (GwSystem.current_player_index == i) {
            playerNames[i][0] = 1;
            choices[i] = 0;
        } else {
            playerNames[i][0] = 8;
            choices[i] = 1;
        }
        func_800E2260_shared_board(i, &playerNames[i][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB5Ev_ItemTargetChoiceGet(choices, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[targetPlayer].itemNo[0] == -1) {
        MBPlayerMotionSet(-1, 3, 0);
        func_8004ACE0_main(0x286, system->current_player_index);
        HuPrcSleep(60);
        func_800E2260_shared_board(targetPlayer, playerNames[0]);
        MBWinInsertOpen(0x3A0F, playerNames[0], 0, 0, 0, 0);
        func_800EC3C0_shared_board(system->current_player_index);
        func_800EC3E4_shared_board();
        func_800F2388_shared_board(-1, -1, 0, 10, 2);
        MBModelKill(chest);
        GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
        MBItemRemoveEmpty(system->current_player_index);
        return;
    }

    itemSlot = MBItemFindEmpty(targetPlayer);
    if (itemSlot == -1) {
        itemSlot = 3;
    }
    itemSlot = MBRand((f32)itemSlot);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] =
        GwPlayer[targetPlayer].itemNo[itemSlot];
    GwPlayer[targetPlayer].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(targetPlayer);
    MBPlayerVibrate((s16)targetPlayer, 3);
    if (MBItemSelNoGet() == itemSlot) {
        MBStatusItemTPLvlSet(targetPlayer, MBItemSelNoGet(), 0);
    }
    MBStatusItemSprKill(-1);
    MBStatusItemPosSet(system->current_player_index, MBItemSelNoGet(),
                       mb5ev_robItemStartPos[system->current_player_index].x,
                       mb5ev_robItemStartPos[system->current_player_index].y);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(targetPlayer, itemSlot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB5Ev_ItemMoveCreate(-1,
                                     mb5ev_robItemStartPos[system->current_player_index].x,
                                     mb5ev_robItemStartPos[system->current_player_index].y,
                                     mb5ev_robItemEndPos[system->current_player_index].x,
                                     mb5ev_robItemEndPos[system->current_player_index].y, 5));
    HuPrcChildWait();
    func_8004ACE0_main(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(50);
    func_800F2388_shared_board(system->current_player_index, -1, 0, 10, 2);
    HuPrcSleep(11);
    motion = D_80101734_shared_board[0];
    for (i = 6; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    MBModelKill(chest);
    MBDlgWinInsertCreate(-1, 0x3A0D, GwPlayer[targetPlayer].chr + 0x1C00,
                         GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MB5Ev_ItemToStatus();
}

// Writes a player's path position from a table, picked by which track was used.
void MB5Ev_CartPlayerLinkSet(u8 *dst, s32 index, u8 *table) {
    u8 *entry = &table[index * 12];

    dst[0xF] = entry[1];
    entry += 2;
    dst[0x10] = entry[1];
    entry += 2;
    dst[0x11] = entry[1];
    entry += 2;
    dst[0x12] = entry[1];
    entry += 2;
    dst[0x15] = entry[1];
    dst[0x16] = entry[3];
}

// Process: shows a panel for each player with that player's state in the cart event.
void MB5Ev_CartPanelProc(void) {
    s32 spr[3][4];
    s32 base;
    s32 num;
    s32 grp;
    Process *proc;
    Unk3 *help;
    void *data;
    s32 cgrp;
    f32 f;
    f32 angle;
    f32 step;
    s32 i;
    s32 j;
    s32 count;
    s32 flag;
    s32 done;
    s32 alpha;

    i = 0;
    proc = HuPrcCurrentGet();
    data = DataRead(0x1300F7);
    base = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300F8);
    spr[0][0] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FB);
    spr[0][1] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300F9);
    spr[0][2] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FA);
    spr[0][3] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FC);
    num = func_80055810_main(data);
    DataClose(data);
    do {
        data = DataRead((GwPlayer[i].chr + 8) | 0x210000);
        spr[1][i] = func_80055810_main(data);
        DataClose(data);
        i++;
    } while (i < 4);

    grp = HuSprGrpCreate(1, 5);
    func_80055024_main(grp, 0, base, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, 0xA0, 0x5A);

    f = 0.0f;
    step = 30.0f;
    count = 0;
    flag = 0;
    while (TRUE) {
        if (f >= 90.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (f >= 180.0f && f <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        angle = f;
        if (f >= 180.0f) {
            angle = f - 180.0f;
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);

    help = func_800E210C_shared_board(0x14, 0xA0, 1);
    for (i = 0; i < 4; i++) {
        cgrp = spr[2][i] = HuSprGrpCreate(6, 5);
        func_80055024_main(cgrp, 0, num, 0);
        func_800550F4_main(cgrp, 0, 0);
        HuSprAttrReset(cgrp, 0, 0xFFFF);
        if (mb5ev_cartPlayerState[i] != 0) {
            HuSprAttrSet(cgrp, 0, 8);
        } else {
            HuSprAttrSet(cgrp, 0, 0x8000);
        }
        HuSprPriSet(cgrp, 0, 0x1000);
        func_800554C4_main(cgrp, 0, -1);
        func_80055024_main(cgrp, 1, spr[1][i], 0);
        func_800550F4_main(cgrp, 1, 0);
        HuSprAttrReset(cgrp, 1, 0xFFFF);
        if (mb5ev_cartPlayerState[i] != 0) {
            HuSprAttrSet(cgrp, 1, 8);
        } else {
            HuSprAttrSet(cgrp, 1, 0x8000);
        }
        HuSprPriSet(cgrp, 1, 0x1000);
        func_80054904_main(cgrp, 1, 0, -9);
        func_800554C4_main(cgrp, 1, 0);
        for (j = 0; j < 4; j++) {
            func_80055024_main(cgrp, j + 2, spr[0][j], 0);
            func_800550F4_main(cgrp, j + 2, 1);
            HuSprAttrReset(cgrp, j + 2, 0xFFFF);
            if (mb5ev_cartPlayerState[i] == j + 1) {
                HuSprAttrSet(cgrp, j + 2, 8);
            } else {
                HuSprAttrSet(cgrp, j + 2, 0x8000);
            }
            HuSprPriSet(cgrp, j + 2, 0x1000);
            func_80054904_main(cgrp, j + 2, 0, 9);
            func_800554C4_main(cgrp, j + 2, 0);
        }
        func_80054904_main(cgrp, 0, i * 70 + 55, 200);
    }
    HuPrcSleep(20);

    f = 90.0f;
    count = 0;
    done = 0;
    flag = 0;
    alpha = 255;
    while (TRUE) {
        if (f >= 360.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (done == 0 && count != 0) {
            if (f >= 90.0f && f < 180.0f) {
                done = 1;
            }
        }
        if (done != 0) {
            alpha -= 21;
            if (alpha <= 0) {
                alpha = 0;
            }
        }
        func_80055458_main(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(base);
    proc->user_data = (void *)1;

    i = 0;
    while (TRUE) {
        switch (mb5ev_cartPlayerState[i]) {
            case 0:
                for (j = 0; j < 6; j++) {
                    HuSprAttrSet(spr[2][i], j, 0x8000);
                }
                break;
            case 1:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 2, 0x8000);
                break;
            case 2:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 3, 0x8000);
                break;
            case 3:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 4, 0x8000);
                break;
            case 4:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 5, 0x8000);
                break;
            default:
                goto end;
        }
        i++;
        if (i >= 4) {
            i = 0;
            HuPrcVSleep();
        }
    }
end:
    MBHelpWinKill(help);
    HuSprKill(num);
    for (i = 0; i < 4; i++) {
        HuSprKill(spr[0][i]);
        HuSprKill(spr[1][i]);
        HuSprGrpKill(spr[2][i]);
    }
    omDelPrcObj(NULL);
}

// Process for ? spaces: the toll demo on spaces 2 and 0x4C, otherwise a cart rolls through.
void MB5Ev_Hatena(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x2:
        case 0x4C:
            MB5Ev_TollDemo();
            break;
        case 0x1A:
        case 0x1E:
        case 0x35:
        case 0x4D:
        case 0x51:
        case 0x57:
            MB5Ev_CartPass1();
            break;
        default:
            MB5Ev_CartPass2();
            break;
    }
    omDelPrcObj(NULL);
}

// Picks which item the toll asks for next.
void MB5Ev_TollItemRoll(void) {
    s32 roll = MBRand(10.0f);
    s16 value;

    if (roll < 6) {
        value = 0;
    } else if (roll < 8) {
        value = 1;
    } else {
        value = 2;
    }
    GwSystem.boardData.halfWordBytes[1] = value;
    GwSystem.boardData.halfWordBytes[2] = -1;
}

// Toll: asks for a particular item to change which way the path goes.
void MB5Ev_Toll(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    void *data;
    s32 *tree;
    s32 item;
    s32 choice;
    s32 i;
    s32 grp;
    s32 sprite;

    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x8E:
            if (GwSystem.boardData.halfWordBytes[0] != 0) {
                MB5Ev_BranchMain(mb5ev_branch2Masu, mb5ev_branch2Link, mb5ev_branch2Tree);
                return;
            }
            break;
        case 0x7C:
            if (GwSystem.boardData.halfWordBytes[0] == 0) {
                MB5Ev_BranchMain(mb5ev_branch7Masu, mb5ev_branch7Link, mb5ev_branch7Tree);
                return;
            }
            break;
        case 3:
            if (GwSystem.boardData.halfWordBytes[0] != 0) {
                return;
            }
            break;
        default:
            if (GwSystem.boardData.halfWordBytes[0] == 0) {
                MBMoveNextMasuSet(-1, 0xF, 6);
                player->rev |= 1;
                return;
            }
            break;
    }
    func_800DBEC0_shared_board(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 3:
        case 0x8E:
            func_800ED20C_shared_board(-1, 8, 0x8D);
            break;
        default:
            func_800ED20C_shared_board(-1, 8, 0x8B);
            break;
    }
    HuPrcSleep(8);
    switch (GwSystem.boardData.halfWordBytes[1]) {
        case 0:
            item = 1;
            break;
        case 1:
            item = 0;
            break;
        default:
            item = 2;
            break;
    }
    GwSystem.boardData.halfWordBytes[2] = GwSystem.boardData.halfWordBytes[1];
    HuAudFXPlay(0x1AC);
    if (MBItemFind(system->current_player_index, item) != -1) {
        MBDlgWinExec(0xC, 0xC01);
    retry:
        MBDlgWinInsertCreate(0xC, 0xC02, GwSystem.boardData.halfWordBytes[1] + 0xC03, 0, 0, 0, 0);
        switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            case 0x8E:
                tree = mb5ev_tollComTree1;
                break;
            case 3:
                tree = mb5ev_tollComTree2;
                break;
            case 0x7C:
                tree = mb5ev_tollComTree3;
                break;
            default:
                tree = mb5ev_tollComTree4;
                break;
        }
        choice = MB5Ev_ChoiceGet((s32)tree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                HuPrcSleep(0x14);
                grp = HuSprGrpCreate(1, 5);
                data = DataRead(D_8010197C_shared_board[item]);
                sprite = func_80055810_main(data);
                DataClose(data);
                func_80055024_main(grp, 0, sprite, 0);
                HuSprPriSet(grp, 0, 0xA);
                func_800550F4_main(grp, 0, 0);
                HuSprAttrSet(grp, 0, 0x180C);
                func_80054904_main(grp, 0, 0xA0, 0x5A);
                func_80055458_main(grp, 0, 0);
                GwPlayer[system->current_player_index].itemNo[MBItemFind(system->current_player_index, item)] = ITEM_NONE;
                MBItemRemoveEmpty(system->current_player_index);
                MBStatusItemIconSprReinit(-1);
                HuAudFXPlay(0x145);
                for (i = 0; i < 0x100; i += 0x19) {
                    func_80055458_main(grp, 0, i);
                    HuPrcVSleep();
                }
                func_80055458_main(grp, 0, 0x100);
                HuPrcSleep(0x1E);
                for (i = 0x100; i > 0; i -= 0xC) {
                    func_80055458_main(grp, 0, i);
                    HuPrcVSleep();
                }
                HuSprKill(sprite);
                HuSprGrpKill(grp);
                MBDlgWinExec(0xC, 0xC06);
                mb5ev_tollAnimRequest = 1;
                do {
                    HuPrcVSleep();
                } while (mb5ev_tollAnimRequest != 0);
                MB5Ev_TollItemRoll();
                func_800DB884_shared_board(system->current_player_index);
                HuPrcSleep(0xA);
                switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
                    case 0x8E:
                        MB5Ev_BranchMain(mb5ev_branch2Masu, mb5ev_branch2Link, mb5ev_branch2Tree);
                        break;
                    case 0x7C:
                        MB5Ev_BranchMain(mb5ev_branch7Masu, mb5ev_branch7Link, mb5ev_branch7Tree);
                        break;
                    case 3:
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 0xF, 6);
                        player->rev |= 1;
                        break;
                }
                return;
            case 1:
                MBDlgWinExec(0xC, 0xC07);
                break;
            default:
                MB5_MapScroll();
                goto retry;
        }
    } else {
        MBDlgWinInsertCreate(0xC, 0xC08, GwSystem.boardData.halfWordBytes[1] + 0xC03, 0, 0, 0, 0);
        func_800EC9DC_shared_board();
        MBDlgWinClose();
        MBDlgWinKill();
    }
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x8E:
            if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 2) {
                MBMoveNextMasuSet(-1, 4, 0);
                player->rev &= ~1;
            } else {
                MBMoveNextMasuSet(-1, 3, 3);
                player->rev |= 1;
            }
            break;
        case 0x7C:
            if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4C) {
                MBMoveNextMasuSet(-1, 0xC, 0);
                player->rev &= ~1;
            } else {
                MBMoveNextMasuSet(-1, 0xF, 3);
                player->rev |= 1;
            }
            break;
        case 3:
            MBMoveNextMasuSet(-1, 0xE, 3);
            player->rev &= ~1;
            break;
        default:
            MBMoveNextMasuSet(-1, 0x10, 1);
            player->rev &= ~1;
            break;
    }
    func_800DB884_shared_board(system->current_player_index);
    HuPrcSleep(0xA);
}

// Moves the camera to the toll and shows the path changing.
void MB5Ev_TollDemo(void) {
    Vec pos;
    GW_PLAYER *player;
    SpaceData *space;

    player = MBPlayerGet(-1);
    HuPrcSleep(0x14);
    func_800E6FCC_shared_board();
    space = MBMasuGet(0x62);
    HuVecCopy3F(&pos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&pos, &space->coords, &pos, 0xA));
    HuPrcChildWait();
    MBCameraFocusModeSet(2);
    MBCameraFocusStaticPosSet(&pos);
    mb5ev_tollAnimRequest = 1;
    while (mb5ev_tollAnimRequest != 0) {
        HuPrcVSleep();
    }
    MBDlgResultWinExec(0xC00);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&pos, &player->player_obj->coords, &pos, 0xA));
    HuPrcChildWait();
    MBCameraFocusModeSet(1);
    func_800E6FBC_shared_board();
}

// Process: one falling piece.
void MB5Ev_TollDebris(void) {
    s32 side = (s32)HuPrcCurrentGet()->user_data;
    Object *model = MBModelCreate(0x4D, NULL);

    MBModelTempAllocFree(model);
    HuVecCopy3F(&model->coords, &MBMasuGet(0x62)->coords);
    model->velocity.x = 150.0f;
    switch (side) {
        case 0:
            model->coords.z -= 30.0f;
            HuPrcSleep(2);
            break;
        case 1:
            model->coords.x += 20.0f;
            model->coords.z += 30.0f;
            break;
        default:
            model->coords.x -= 15.0f;
            model->coords.z += 40.0f;
            HuPrcSleep(5);
            break;
    }
    func_800EE688_shared_board(model, 0.0f, -1.0f);
    func_800EE6C0_shared_board(model);
    MBModelKill(model);
    omDelPrcObj(NULL);
}

s16 MBCameraFocusModeGet(void);
extern Vec D_8010125C_shared_board;

// Process: the toll's model, which flips when the path changes.
void MB5Ev_TollObjProc(void) {
    Vec pos;
    Object *obj;
    GW_PLAYER *player;
    Process *process;
    f32 angle;
    f32 z;
    s32 i;
    s32 moved;
    s32 mode;

    obj = MBModelCreate(0xB, mb5ev_tollMotionTbl);
    MBModelTempAllocFree(obj);
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x62)->coords);
    HuVecCopyXYZ(&obj->scale, 2.5f, 2.5f, 2.5f);
    HuVecCopyXYZ(&obj->rot, -1.0f, 0.0f, 0.0f);
    if (GwSystem.boardData.halfWordBytes[0] != 0) {
        MBMotionSet(obj, 1, 2);
    } else {
        MBMotionSet(obj, 2, 2);
    }
    while (TRUE) {
        if (mb5ev_tollAnimRequest != 0) {
            player = MBPlayerGet(-1);
            HuAudFXPlay(0x1AC);
            if (GwSystem.boardData.halfWordBytes[0] != 0) {
                MBMotionSet(obj, 0, 0);
                while (MBMotionCheck(obj) == 0) {
                    HuPrcVSleep();
                }
                GwSystem.boardData.halfWordBytes[0] = 0;
            } else {
                MBMotionSet(obj, 0, 4);
                func_8001C6A8_main(*obj->omObj1->model, D_800CCF58_main[HmfModelData[*obj->omObj1->model].unk02].unk02);
                while (func_800D9E80_shared_board(obj) == 0) {
                    HuPrcVSleep();
                }
                GwSystem.boardData.halfWordBytes[0] = 1;
            }
            HuAudFXPlay(0x1AD);
            for (i = 0; i < 3; i++) {
                process = omAddPrcObj(MB5Ev_TollDebris, 0x4800, 0, 0);
                process->user_data = (void *)i;
                HuPrcChildLink(HuPrcCurrentGet(), process);
            }
            MBPlayerVibrate(-1, 3);
            HuVecCopyXYZ(&pos, D_8010125C_shared_board.x, D_8010125C_shared_board.y, D_8010125C_shared_board.z);
            moved = 0;
            mode = MBCameraFocusModeGet();
            MBCameraFocusModeSet(4);
            MBCameraFocusVecSet(&pos);
            z = pos.z;
            for (angle = 0.0f; angle < 900.0f; angle += 90.0f) {
                HuVecCopyXYZ(&pos, pos.x, pos.y, z + sindf(angle) * 3.0f);
                if (moved == 0 && angle > 450.0f) {
                    moved = 1;
                    func_800EE688_shared_board(player->player_obj, 5.0f, -1.0f);
                }
                HuPrcVSleep();
            }
            HuVecCopyXYZ(&pos, pos.x, pos.y, pos.z);
            MBCameraFocusModeSet(mode);
            func_800EE6C0_shared_board(player->player_obj);
            HuPrcChildWait();
            if (GwSystem.boardData.halfWordBytes[0] != 0) {
                MBMotionSet(obj, 1, 2);
            } else {
                MBMotionSet(obj, 2, 2);
            }
            mb5ev_tollAnimRequest = 0;
        }
        HuPrcVSleep();
    }
}

// Process: creates the two sliding platforms on the side they were left.
void MB5_CartPlatformProc(void) {
    Object *obj;
    s16 space;

    obj = MBModelCreate(13, NULL);
    mb5ev_cartPlatform1 = obj;
    MBModelTempAllocFree(obj);
    space = 0x97;
    if (GwSystem.boardData.halfWordBytes[3] != 0) {
        space = 0x7F;
    }
    HuVecCopy3F(&obj->coords, &MBMasuGet(space)->coords);
    HuVecCopyXYZ(&obj->scale, 1.3f, 1.3f, 1.3f);
    obj = MBModelCreate(13, NULL);
    mb5ev_cartPlatform2 = obj;
    MBModelTempAllocFree(obj);
    space = 0x71;
    if (GwSystem.boardData.halfWordBytes[4] != 0) {
        space = 0x85;
    }
    HuVecCopy3F(&obj->coords, &MBMasuGet(space)->coords);
    HuVecCopyXYZ(&obj->scale, 1.3f, 1.3f, 1.3f);
    while (TRUE) {
        HuPrcVSleep();
    }
}

typedef struct W05MasuEventWork {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 arg;
    /* 0x08 */ s32 order;
    /* 0x0C */ s32 kind;
    /* 0x10 */ char unk10[0x10];
} W05MasuEventWork;
Process *func_800ED75C_shared_board(Vec *, Vec *, Vec *, f32);
Process *func_800ED5E0_shared_board(Vec *, Vec *, Vec *, f32);

// Process: moves a player on the track out of the cart's way, with a rumble.
void MB5Ev_CartHitPlayer(void) {
    Vec pos;
    W05MasuEventWork *work;
    Object *target;
    Object *obj;
    GW_PLAYER *player;
    Process *proc;
    SpaceData *from;
    SpaceData *to;
    void *vib;
    Vec *dst;
    Vec2f *offset;
    s32 base;
    s32 order;
    s32 type;
    s32 mess;

    work = HuPrcCurrentGet()->user_data;
    target = mb5ev_cartModel;
    player = MBPlayerGet(work->player);
    obj = player->player_obj;
    base = work->arg;
    order = work->order;
    type = work->kind;
    proc = HuPrcCurrentGet();
    switch (type) {
        case 0:
            mess = 0x92;
            break;
        case 1:
            mess = 0x91;
            break;
        case 2:
            mess = 0x90;
            break;
        default:
            mess = 0x8F;
            break;
    }
    func_800ED20C_shared_board((s16)work->player, 8, mess);
    while (HuVecDistance(&obj->coords, &target->coords) > order * 20.0f + 30.0f) {
        HuPrcVSleep();
    }
    vib = MBPlayerVibrateObjCreate(work->player, 0, 5);
    func_8004ACE0_main(0x286, work->player);
    if (work->player == GwSystem.current_player_index) {
        MBPlayerMotionSet(-1, 1, 2);
    } else {
        MBMotionSet(obj, 1, 2);
    }
    switch (type) {
        case 0:
            from = MBMasuGet(0x35);
            to = MBMasuGet(0x36);
            break;
        case 1:
            from = MBMasuGet(0x1A);
            to = MBMasuGet(0x1B);
            break;
        case 2:
            from = MBMasuGet(0x82);
            to = MBMasuGet(0x43);
            break;
        default:
            from = MBMasuGet(0x6F);
            to = MBMasuGet(0x11);
            break;
    }
    HuVecCopy3F(&pos, &from->coords);
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(proc, func_800ED75C_shared_board(&obj->coords, &pos, &obj->coords, 2.0f));
    HuPrcChildWait();
    HuVecCopy3F(&pos, &to->coords);
    dst = &pos;
    // Both checks on type have identical arms and compile to nothing. They are needed to match
    // (MB5Ev_CartDodgePlayer picks its offset by type at the same step).
    if (type == 2) {
        offset = &mb5ev_cartStandOfs[base + order];
    } else {
        offset = &mb5ev_cartStandOfs[base + order];
    }
    if (type == 2) {
        dst->x += offset->x;
        dst->z += offset->y;
    } else {
        dst->x += offset->x;
        dst->z += offset->y;
    }
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(proc, func_800ED5E0_shared_board(&obj->coords, &pos, &obj->coords, 2.0f));
    HuPrcChildWait();
    MBPlayerVibrateObjKill(vib);
    if (work->player == GwSystem.current_player_index) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(obj, -1, 2);
    }
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 1.0f);
    func_800ED128_shared_board(&player->player_obj->rot, &pos, &player->player_obj->rot, 5);
    // Do-nothing check, needed to match: the extra use of proc keeps it in s7.
    if (proc != NULL) {
        MB5Ev_CartPlayerLinkSet((u8 *)player, type, mb5ev_cartPlayerLinkTbl);
    } else {
        MB5Ev_CartPlayerLinkSet((u8 *)player, type, mb5ev_cartPlayerLinkTbl);
    }
    omDelPrcObj(NULL);
}

Process *func_800ED75C_shared_board(Vec *, Vec *, Vec *, f32);
Process *func_800ED5E0_shared_board(Vec *, Vec *, Vec *, f32);

// Process: the same for players by the second set of spaces.
void MB5Ev_CartDodgePlayer(void) {
    Vec pos;
    W05MasuEventWork *work;
    Object *target;
    Object *obj;
    GW_PLAYER *player;
    Process *proc;
    SpaceData *from;
    SpaceData *to;
    Vec2f *offset;
    s32 order;
    s32 type;
    s32 mess;

    work = HuPrcCurrentGet()->user_data;
    target = mb5ev_cartModel;
    player = MBPlayerGet(work->player);
    obj = player->player_obj;
    order = work->order;
    type = work->kind;
    proc = HuPrcCurrentGet();
    switch (type) {
        case 0:
            mess = 0x92;
            break;
        case 1:
            mess = 0x91;
            break;
        case 2:
            mess = 0x90;
            break;
        default:
            mess = 0x8F;
            break;
    }
    func_800ED20C_shared_board((s16)work->player, 8, mess);
    while (HuVecDistance(&obj->coords, &target->coords) > order * 20.0f + 30.0f) {
        HuPrcVSleep();
    }
    func_8004ACE0_main(0x286, work->player);
    if (work->player == GwSystem.current_player_index) {
        MBPlayerMotionSet(-1, 1, 2);
    } else {
        MBMotionSet(obj, 1, 2);
    }
    switch (type) {
        case 0:
            from = MBMasuGet(0x35);
            to = MBMasuGet(0x36);
            break;
        case 1:
            from = MBMasuGet(0x1A);
            to = MBMasuGet(0x1B);
            break;
        case 2:
            from = MBMasuGet(0x40);
            to = MBMasuGet(0x43);
            break;
        default:
            from = MBMasuGet(0x10);
            to = MBMasuGet(0x11);
            break;
    }
    HuVecCopy3F(&pos, &from->coords);
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(proc, func_800ED75C_shared_board(&obj->coords, &pos, &obj->coords, 2.0f));
    HuPrcChildWait();
    HuVecCopy3F(&pos, &from->coords);
    if (type == 2) {
        pos.z += -30.0f;
    } else {
        pos.z += 30.0f;
    }
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(proc, func_800ED5E0_shared_board(&obj->coords, &pos, &obj->coords, 2.0f));
    HuPrcChildWait();
    MBPlayerMotionSet(-1, -1, 2);
    if (type == 2) {
        HuVecCopyXYZ(&pos, -1.0f, 0.0f, 0.5f);
    } else {
        HuVecCopyXYZ(&pos, 1.0f, 0.0f, -0.5f);
    }
    func_800ED128_shared_board(&player->player_obj->rot, &pos, &player->player_obj->rot, 5);
    HuPrcSleep(0x1E);
    MBPlayerMotionSet(-1, 0, 2);
    HuVecCopy3F(&pos, &to->coords);
    if (type == 2) {
        pos.x += mb5ev_cartDodgeOfsA.x;
        pos.z += mb5ev_cartDodgeOfsA.y;
    } else {
        pos.x += mb5ev_cartDodgeOfsB.x;
        pos.z += mb5ev_cartDodgeOfsB.y;
    }
    MBVecDirGet(&obj->coords, &pos, &obj->rot);
    HuPrcChildLink(proc, func_800ED5E0_shared_board(&obj->coords, &pos, &obj->coords, 1.5f));
    HuPrcChildWait();
    if (work->player == GwSystem.current_player_index) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(obj, -1, 2);
    }
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 1.0f);
    func_800ED128_shared_board(&player->player_obj->rot, &pos, &player->player_obj->rot, 5);
    MB5Ev_CartPlayerLinkSet((u8 *)player, type, mb5ev_cartPlayerLinkTbl);
    omDelPrcObj(NULL);
}

// Process: rocks a platform while it slides.
void MB5Ev_CartPlatformWobble(void) {
    Object *obj;
    SpaceData *space;
    f32 angle;

    switch ((s32)HuPrcCurrentGet()->user_data) {
        case 0:
            space = MBMasuGet(0x80);
            obj = mb5ev_cartPlatform1;
            break;
        case 1:
            space = MBMasuGet(0x6E);
            obj = mb5ev_cartPlatform1;
            break;
        case 2:
            space = MBMasuGet(0x86);
            obj = mb5ev_cartPlatform2;
            break;
        default:
            space = MBMasuGet(0x72);
            obj = mb5ev_cartPlatform2;
            break;
    }
    angle = 0.0f;
    while (TRUE) {
        obj->omObj1->rot.x = sindf(angle) * 5.0f;
        angle += 45.0f;
        if (angle < 360.0f) {
            angle -= 360.0f;
        }
        if ((space->coords.x - obj->coords.x < 0.0f ? -(space->coords.x - obj->coords.x) : space->coords.x - obj->coords.x) <= 2.0f) {
            break;
        }
        HuPrcVSleep();
    }
    obj->omObj1->rot.x = 0.0f;
    omDelPrcObj(NULL);
}

// Process: slides a platform to its other side once the cart has passed.
void MB5Ev_CartPlatformMove(void) {
    Vec pos;
    s32 type;
    s32 passed;
    s32 masu;
    f32 speed;
    f32 a;
    f32 b;
    Object *obj;
    Object *target;
    SpaceData *space;

    type = (s32)HuPrcCurrentGet()->user_data;
    target = mb5ev_cartModel;
    switch (type) {
        case 0:
        case 1:
            obj = mb5ev_cartPlatform1;
            break;
        default:
            obj = mb5ev_cartPlatform2;
            break;
    }
    HuVecCopy3F(&pos, &obj->coords);
    pos.z = target->coords.z;
    while (TRUE) {
        switch (type) {
            case 0:
            case 2:
                a = target->coords.x;
                b = obj->coords.x;
                break;
            default:
                a = obj->coords.x;
                b = target->coords.x;
                break;
        }
        if (a - b < -5.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&obj->coords, &pos, &obj->coords, 10));
    passed = 0;
    speed = 10.0f;
    while (TRUE) {
        obj->velocity.x = speed + obj->velocity.x;
        if (passed != 0 && obj->velocity.x <= 7.5f) {
            break;
        }
        if (obj->velocity.x > 7.5f) {
            passed = 1;
        }
        HuPrcVSleep();
        speed -= 2.0f;
    }
    obj->velocity.x = 7.5f;
    HuAudFXPlay(0x1AE);
    HuAudFXPlay(0x1AF);
    switch (type) {
        case 0:
            masu = 0x80;
            break;
        case 1:
            masu = 0x6E;
            break;
        case 2:
            masu = 0x86;
            break;
        default:
            masu = 0x72;
            break;
    }
    space = MBMasuGet(masu);
    HuVecCopy3F(&pos, &space->coords);
    omAddPrcObj(MB5Ev_CartPlatformWobble, 0x4800, 0, 0)->user_data = (void *)type;
    while (TRUE) {
        switch (type) {
            case 0:
            case 2:
                obj->coords.x -= 2.0f;
                break;
            default:
                obj->coords.x += 2.0f;
                break;
        }
        if ((space->coords.x - obj->coords.x < 0.0f ? -(space->coords.x - obj->coords.x) : space->coords.x - obj->coords.x) <= 2.0f) {
            break;
        }
        HuPrcVSleep();
    }
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&obj->coords, &pos, &obj->coords, 10));
    passed = 0;
    speed = 8.0f;
    while (TRUE) {
        obj->velocity.x = speed + obj->velocity.x;
        if (passed != 0 && obj->velocity.x <= 0.0f) {
            break;
        }
        if (obj->velocity.x > 0.0f) {
            passed = 1;
        }
        HuPrcVSleep();
        speed -= 2.0f;
    }
    obj->velocity.x = 0.0f;
    HuAudFXPlay(0x1AE);
    HuAudFXPlay(0x1AF);
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

void MB5Ev_CartRideCamera(void) {
    s32 type = (s32)HuPrcCurrentGet()->user_data;
    s32 mess;

    HuPrcSleep(10);
    switch (type) {
        case 0:
            mess = 0x91;
            break;
        case 1:
            mess = 0x92;
            break;
        case 2:
            mess = 0x8F;
            break;
        default:
            mess = 0x90;
            break;
    }
    func_800ED20C_shared_board(-1, 8, mess);
    omDelPrcObj(NULL);
}

// Process: the player presses A to jump onto the cart as it arrives.
void MB5Ev_CartJump(void) {
    GW_SYSTEM *sys;
    Vec pos;
    Vec rot;
    GW_PLAYER *player;
    Object *cart;
    SpaceData *space;
    f32 speed;
    s32 type;
    s32 state;
    s32 pressed;
    s32 passed;
    s32 turned;
    s32 masu;

    pressed = 0;
    type = (s32)HuPrcCurrentGet()->user_data;
    sys = &GwSystem;
    player = MBPlayerGet(-1);
    cart = mb5ev_cartModel;
    HuVecCopy3F(&pos, &player->player_obj->coords);
    pos.z = cart->coords.z;
    state = 0;
    while (TRUE) {
        switch (type) {
            case 0:
            case 2:
                if (cart->coords.x - player->player_obj->coords.x < 46.0f && state != 2) {
                    mb5ev_cartPlayerState[sys->current_player_index] = 2;
                }
                if (cart->coords.x - player->player_obj->coords.x < 42.0f) {
                    if ((D_800C9520_main[GwPlayer[sys->current_player_index].pad] & 0x8000) && state == 0) {
                        state = 1;
                        pressed = 1;
                    }
                }
                if (cart->coords.x - player->player_obj->coords.x < 22.0f) {
                    goto reached;
                }
                if (pressed == 0) {
                    if ((D_800C9520_main[GwPlayer[sys->current_player_index].pad] & 0x8000) && state != 2) {
                        func_8004ACE0_main(0x286, sys->current_player_index);
                        state = 2;
                        mb5ev_cartPlayerState[sys->current_player_index] = 4;
                        MBPlayerMotionSet(-1, 4, 2);
                    }
                } else {
                    pressed = 0;
                }
                break;
            default:
                if (player->player_obj->coords.x - cart->coords.x < 46.0f && state != 2) {
                    mb5ev_cartPlayerState[sys->current_player_index] = 2;
                }
                if (player->player_obj->coords.x - cart->coords.x < 42.0f) {
                    if ((D_800C9520_main[GwPlayer[sys->current_player_index].pad] & 0x8000) && state == 0) {
                        state = 1;
                        pressed = 1;
                    }
                }
                if (player->player_obj->coords.x - cart->coords.x < 22.0f) {
                    goto reached;
                }
                if (pressed == 0) {
                    if ((D_800C9520_main[GwPlayer[sys->current_player_index].pad] & 0x8000) && state != 2) {
                        func_8004ACE0_main(0x286, sys->current_player_index);
                        state = 2;
                        mb5ev_cartPlayerState[sys->current_player_index] = 4;
                        MBPlayerMotionSet(-1, 4, 2);
                    }
                } else {
                    pressed = 0;
                }
                break;
        }
        HuPrcVSleep();
    }
reached:
    if (MBPlayerComCheck(sys->current_player_index) != 0) {
        if (MBComTreeExec(mb5ev_cartJumpComTree) == 0) {
            state = 1;
        }
    }
    if (state == 1) {
        func_8004ACE0_main(0x3A, sys->current_player_index);
        mb5ev_cartPlayerState[sys->current_player_index] = 3;
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &pos, &player->player_obj->coords, 10));
        MBPlayerMotionSet(-1, 2, 0);
        passed = 0;
        speed = 10.0f;
        while (TRUE) {
            player->player_obj->velocity.x = speed + player->player_obj->velocity.x;
            if (passed != 0 && player->player_obj->velocity.x <= 7.5f) {
                break;
            }
            if (player->player_obj->velocity.x > 7.5f) {
                passed = 1;
            }
            HuPrcVSleep();
            speed -= 2.0f;
        }
        player->player_obj->velocity.x = 7.5f;
        func_8004ACE0_main(0x31, sys->current_player_index);
        func_8004ACE0_main(0x274, sys->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        omAddPrcObj(MB5Ev_CartRideCamera, 0x4800, 0, 0)->user_data = (void *)type;
        mb5ev_cartRiding = 1;
        switch (type) {
            case 0:
                masu = 0x7F;
                break;
            case 1:
                masu = 0x97;
                break;
            case 2:
                masu = 0x85;
                break;
            default:
                masu = 0x71;
                break;
        }
        space = MBMasuGet(masu);
        HuVecCopy3F(&pos, &space->coords);
        turned = 0;
        while (TRUE) {
            switch (type) {
                case 0:
                case 2:
                    player->player_obj->coords.x -= 2.0f;
                    break;
                default:
                    player->player_obj->coords.x += 2.0f;
                    break;
            }
            if (W05_ABS(player->player_obj->coords.x - space->coords.x) <= 2.0f) {
                break;
            }
            if (W05_ABS(player->player_obj->coords.x - space->coords.x) <= 24.0f && turned == 0) {
                turned = 1;
                HuVecCopyXYZ(&rot, 0.0f, 0.0f, -1.0f);
                func_800ED128_shared_board(&player->player_obj->rot, &rot, &player->player_obj->rot, 5);
            }
            HuPrcVSleep();
        }
        func_8004ACE0_main(0x3A, sys->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &pos, &player->player_obj->coords, 10));
        MBPlayerMotionSet(-1, 2, 0);
        passed = 0;
        speed = 8.0f;
        while (TRUE) {
            player->player_obj->velocity.x = speed + player->player_obj->velocity.x;
            if (passed != 0 && player->player_obj->velocity.x <= 0.0f) {
                break;
            }
            if (player->player_obj->velocity.x > 0.0f) {
                passed = 1;
            }
            HuPrcVSleep();
            speed -= 2.0f;
        }
        player->player_obj->velocity.x = 0.0f;
        func_8004ACE0_main(0x31, sys->current_player_index);
        func_8004ACE0_main(0x274, sys->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        HuVecCopyXYZ(&pos, 0.0f, 0.0f, 1.0f);
        func_800ED128_shared_board(&player->player_obj->rot, &pos, &player->player_obj->rot, 10);
    } else if (state == 0) {
        func_8004ACE0_main(0x286, sys->current_player_index);
        mb5ev_cartPlayerState[sys->current_player_index] = 4;
        MBPlayerMotionSet(-1, 4, 2);
    }
    omDelPrcObj(NULL);
}

// Process: pans the cart's sound as it moves.
void MB5Ev_CartSound(void) {
    s32 type;
    s16 snd;
    Object *obj;
    SpaceData *start;
    SpaceData *end;
    SpaceData *goal;
    s32 pan;

    type = (s32)HuPrcCurrentGet()->user_data;
    obj = mb5ev_cartModel;
    snd = HuAudFXPlay(0x1B0);
    switch (type) {
        case 0:
        case 1:
            start = MBMasuGet(0x91);
            end = MBMasuGet(0x92);
            break;
        default:
            start = MBMasuGet(0x8F);
            end = MBMasuGet(0x90);
            break;
    }
    switch (type) {
        case 0:
            goal = MBMasuGet(0x91);
            break;
        case 1:
            goal = MBMasuGet(0x92);
            break;
        case 2:
            goal = MBMasuGet(0x8F);
            break;
        default:
            goal = MBMasuGet(0x90);
            break;
    }
    while (obj->coords.x != goal->coords.x) {
        pan = W05_ABS(start->coords.x - obj->coords.x) * 64.0f / W05_ABS(start->coords.x - end->coords.x) + 32.0f;
        func_8004AE00_main(snd, pan);
        HuPrcVSleep();
    }
    HuAudFXStop(snd);
    omDelPrcObj(NULL);
}

// Direction choice after a ride, for a player walking backwards.
void MB5Ev_CartBranch(void) {
    GW_SYSTEM *sys = &GwSystem;
    GW_PLAYER *player;
    s16 *masu;
    s32 *tree;
    s32 win;
    s32 count;
    s32 i;

    MB5_BranchHelpStart();
    player = MBPlayerGet(-1);
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x7E:
            masu = mb5ev_cartBranchMasu1;
            break;
        case 0x96:
            masu = mb5ev_cartBranchMasu2;
            break;
        case 0x84:
            masu = mb5ev_cartBranchMasu3;
            break;
        default:
            masu = mb5ev_cartBranchMasu4;
            break;
    }
    win = func_800D76A0_shared_board(sys->current_player_index, masu);
    func_800D742C_shared_board(win, sys->current_player_index, 0);
    if (MBPlayerComCheck(-1) != 0) {
        switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            case 0x7E:
                tree = mb5ev_cartBranchComTree1;
                break;
            case 0x96:
                tree = mb5ev_cartBranchComTree2;
                break;
            case 0x84:
                tree = mb5ev_cartBranchComTree3;
                break;
            default:
                tree = mb5ev_cartBranchComTree4;
                break;
        }
        count = MBComTreeExec(tree);
        for (i = 0; i < count; i++) {
            func_800D7250_shared_board(win, -2);
        }
        func_800D7250_shared_board(win, -4);
    }
    i = func_800D7518_shared_board(win);
    func_800D6CA0_shared_board(win);
    MB5_BranchHelpEnd();
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x7E:
            if (i == 0) {
                MBMoveNextMasuSet(-1, 0x10, 0x11);
                player->rev |= 1;
            } else {
                MBMoveNextMasuSet(-1, 8, 1);
                player->rev &= ~1;
            }
            break;
        case 0x96:
            if (i == 0) {
                MBMoveNextMasuSet(-1, 2, 0);
                player->rev |= 1;
            } else {
                MBMoveNextMasuSet(-1, 2, 2);
                player->rev &= ~1;
            }
            break;
        case 0x84:
            if (i == 0) {
                MBMoveNextMasuSet(-1, 9, 0xC);
                player->rev |= 1;
            } else {
                MBMoveNextMasuSet(-1, 0xA, 1);
                player->rev &= ~1;
            }
            break;
        default:
            if (i == 0) {
                MBMoveNextMasuSet(-1, 5, 0);
                player->rev |= 1;
            } else {
                MBMoveNextMasuSet(-1, 5, 2);
                player->rev &= ~1;
            }
            break;
    }
    omDelPrcObj(NULL);
}

// Starts a process for each player standing on one of the listed spaces.
void MB5Ev_CartMovePlayers(s16 *spaces, s32 kind, s32 mode, s32 arg) {
    s32 count = 0;
    GW_PLAYER *player;
    Process *process;
    W05MasuEventWork *work;
    GW_SYSTEM *sys = &GwSystem;
    s32 i;

    do {
        for (i = 0; i < 4; i++) {
            if (i == sys->current_player_index && mode == 0) {
                continue;
            }
            player = MBPlayerGet(i);
            if (*spaces == MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
                if (mode == 2) {
                    process = omAddPrcObj(MB5Ev_CartDodgePlayer, 0x4800, 0, 0x40);
                } else {
                    process = omAddPrcObj(MB5Ev_CartHitPlayer, 0x4800, 0, 0x40);
                }
                work = HuMemMemoryAlloc(process->heap, sizeof(W05MasuEventWork));
                process->user_data = work;
                work->player = i;
                work->arg = arg;
                work->order = count;
                work->kind = kind;
                count++;
            }
        }
        spaces++;
    } while (*spaces != -1);
}

Process *func_800ED5E0_shared_board(Vec *, Vec *, Vec *, f32);

// Moves the players on the landing space apart. Returns how many there were.
s32 MB5Ev_CartLineUp(s32 which) {
    Vec pos[4];
    GW_PLAYER *player;
    SpaceData *space;
    s32 id;
    s32 count;
    s32 i;

    switch (which) {
        case 0:
            id = 0x36;
            space = MBMasuGet(0x36);
            break;
        case 1:
            id = 0x1B;
            space = MBMasuGet(0x1B);
            break;
        case 2:
            id = 0x43;
            space = MBMasuGet(0x43);
            break;
        default:
            id = 0x11;
            space = MBMasuGet(0x11);
            break;
    }
    for (i = 0, count = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        if (id == MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            HuVecCopy3F(&pos[i], &space->coords);
            pos[i].x += mb5ev_cartStandOfs[count].x;
            pos[i].z += mb5ev_cartStandOfs[count].y;
            func_800ED5E0_shared_board(&player->player_obj->coords, &pos[i], &player->player_obj->coords, 2.0f);
            count++;
        }
    }
    return count;
}

// Offers a cart ride across for 5 coins and runs it.
void MB5Ev_CartRide(void) {
    GW_SYSTEM *sys = &GwSystem;
    Vec pos;
    GW_PLAYER *player;
    Object *gate;
    Object *cart;
    SpaceData *space;
    SpaceData *target;
    s32 *tree;
    s32 choice;
    s32 type;
    s32 i;

    player = MBPlayerGet(-1);
    mb5ev_cartRiding = 0;
    func_800DBEC0_shared_board(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x96:
            func_800ED20C_shared_board(-1, 8, 0x97);
            space = MBMasuGet(0x6E);
            target = MBMasuGet(0x97);
            gate = mb5ev_cartPlatform1;
            type = 0;
            break;
        case 0x7E:
            func_800ED20C_shared_board(-1, 8, 0x7F);
            space = MBMasuGet(0x80);
            target = MBMasuGet(0x7F);
            gate = mb5ev_cartPlatform1;
            type = 1;
            break;
        case 0x70:
            func_800ED20C_shared_board(-1, 8, 0x71);
            space = MBMasuGet(0x72);
            target = MBMasuGet(0x71);
            gate = mb5ev_cartPlatform2;
            type = 2;
            break;
        default:
            func_800ED20C_shared_board(-1, 8, 0x85);
            space = MBMasuGet(0x86);
            target = MBMasuGet(0x85);
            gate = mb5ev_cartPlatform2;
            type = 3;
            break;
    }
    HuPrcSleep(8);
    if (GwPlayer[sys->current_player_index].coin < 5) {
        MBDlgWinExec(8, 0xD01);
        func_800DB884_shared_board(sys->current_player_index);
        goto end;
    }
    HuAudFXPlay(0x1AE);
retry:
    MBDlgWinInsertCreate(8, 0xD00, 0, 0, 0, 0, 0);
    switch (type) {
        case 0:
            tree = mb5ev_cartComTree1;
            break;
        case 1:
            tree = mb5ev_cartComTree2;
            break;
        case 2:
            tree = mb5ev_cartComTree3;
            break;
        default:
            tree = mb5ev_cartComTree4;
            break;
    }
    choice = MB5Ev_ChoiceGet((s32)tree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    switch (choice) {
        case 0:
            MBCoinChangeCreate(sys->current_player_index, -5);
            MBCoinTakeCreate(sys->current_player_index, -5);
            HuPrcSleep(30);
            MBDlgWinExec(8, 0xD03);
            break;
        case 1:
            MBDlgWinExec(8, 0xD02);
            func_800DB884_shared_board(sys->current_player_index);
            goto end;
        default:
            MB5_MapScroll();
            goto retry;
    }
    mbItemBtnF = 0;
    D_800A12D8_main = 1;
    MBStatusHideAll();
    func_800E6FCC_shared_board();
    HuVecCopy3F(&pos, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&pos);
    HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.2f));
    HuPrcChildWait();
    func_800EE688_shared_board(gate, 10.0f, -1.0f);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&gate->coords, &space->coords, &gate->coords, 20));
    MBPlayerMotionSet(-1, 0, 2);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &target->coords, &player->player_obj->coords, 20));
    HuPrcChildWait();
    func_800EE6C0_shared_board(gate);
    HuAudFXPlay(0x1AE);
    HuAudFXPlay(0x1AF);
    MBPlayerMotionSet(-1, -1, 2);
    func_800ED20C_shared_board(-1, 8, MBMasuLinkMasuIdGet(player->clink, player->cidx));
    HuPrcSleep(8);
    for (i = 0; i < 4; i++) {
        mb5ev_cartPlayerState[i] = 0;
    }
    mb5ev_cartPanelProc = omAddPrcObj(MB5Ev_CartPanelProc, 0x4800, 0, 0);
    while (mb5ev_cartPanelProc->user_data == NULL) {
        HuPrcVSleep();
    }
    mb5ev_cartPlayerState[sys->current_player_index] = 1;
    switch (type) {
        case 0:
            space = MBMasuGet(0x92);
            target = MBMasuGet(0x91);
            break;
        case 1:
            space = MBMasuGet(0x91);
            target = MBMasuGet(0x92);
            break;
        case 2:
            space = MBMasuGet(0x90);
            target = MBMasuGet(0x8F);
            break;
        default:
            space = MBMasuGet(0x8F);
            target = MBMasuGet(0x90);
            break;
    }
    MB5Ev_CartMovePlayers(mb5ev_cartHitMasu[type], type, 0, MB5Ev_CartLineUp(type));
    cart = MBModelCreate(0x4C, NULL);
    mb5ev_cartModel = cart;
    MBModelTempAllocFree(cart);
    HuVecCopy3F(&cart->coords, &space->coords);
    switch (type) {
        case 0:
            cart->coords.x += 0.8f;
            HuVecCopyXYZ(&cart->rot, -1.0f, 0.0f, 0.0f);
            break;
        case 1:
            HuVecCopyXYZ(&cart->rot, 1.0f, 0.0f, 0.0f);
            break;
        case 2:
            cart->coords.x += 1.5f;
            HuVecCopyXYZ(&cart->rot, -1.0f, 0.0f, 0.0f);
            break;
        default:
            cart->coords.x -= 1.5f;
            HuVecCopyXYZ(&cart->rot, 1.0f, 0.0f, 0.0f);
            break;
    }
    HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&cart->coords, &target->coords, &cart->coords, 2.0f));
    omAddPrcObj(MB5Ev_CartSound, 0x4800, 0, 0)->user_data = (void *)type;
    omAddPrcObj(MB5Ev_CartPlatformMove, 0x4800, 0, 0)->user_data = (void *)type;
    omAddPrcObj(MB5Ev_CartJump, 0x4800, 0, 0)->user_data = (void *)type;
    space = MBMasuGet(MBMasuLinkMasuIdGet(player->clink, player->cidx));
    switch (type) {
        case 0:
            while (cart->coords.x - space->coords.x > -10.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x7E);
            target = MBMasuGet(0x7F);
            break;
        case 1:
            while (space->coords.x - cart->coords.x > -10.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x96);
            target = MBMasuGet(0x97);
            break;
        case 2:
            while (cart->coords.x - space->coords.x > -10.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x84);
            target = MBMasuGet(0x85);
            break;
        default:
            while (space->coords.x - cart->coords.x > -10.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x70);
            target = MBMasuGet(0x71);
            break;
    }
    HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&pos, &space->coords, &pos, 2.0f));
    HuPrcChildWait();
    MBModelKill(cart);
    mb5ev_cartPlayerState[0] = -1;
    if (mb5ev_cartRiding != 0) {
        MBPlayerMotionSet(-1, 0, 2);
        func_800EE688_shared_board(gate, 10.0f, -1.0f);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&gate->coords, &target->coords, &gate->coords, 20));
        func_800DB884_shared_board(sys->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 20));
        HuPrcChildWait();
        func_800DB884_shared_board(sys->current_player_index);
        HuAudFXPlay(0x1AE);
        HuAudFXPlay(0x1AF);
        MBPlayerMotionSet(-1, -1, 2);
        MBCameraFocusModeSet(1);
        func_800EE6C0_shared_board(gate);
        func_800E6FBC_shared_board();
        MBStatusShowAll();
        D_800A12D8_main = 0;
        mbItemBtnF = 1;
        switch (type) {
            case 0:
                player->clink = 8;
                player->cidx = 0;
                player->nlink = 8;
                player->nidx = 1;
                player->blink = 0x10;
                player->bidx = 0x11;
                break;
            case 1:
                player->clink = 2;
                player->cidx = 1;
                player->nlink = 2;
                player->nidx = 2;
                player->blink = 2;
                player->bidx = 0;
                break;
            case 2:
                player->clink = 0xA;
                player->cidx = 0;
                player->nlink = 0xA;
                player->nidx = 1;
                player->blink = 9;
                player->bidx = 0xC;
                break;
            default:
                player->clink = 5;
                player->cidx = 1;
                player->nlink = 5;
                player->nidx = 2;
                player->blink = 5;
                player->bidx = 0;
                break;
        }
        if (player->rev & 0x80) {
            HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB5Ev_CartBranch, 0x4800, 0, 0));
            HuPrcChildWait();
        }
    } else {
        WipeCreateOut(0xB, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        func_800E6FBC_shared_board();
        HuVecCopy3F(&gate->coords, &target->coords);
        HuVecCopy3F(&pos, &player->player_obj->coords);
        MBCameraFocusVecSet(&pos);
        HuPrcSleep(5);
        MBCameraFocusModeSet(1);
        WipeCreateIn(0xB, 0x10);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        MBPlayerMotionSet(-1, 0, 2);
        func_800DB884_shared_board(sys->current_player_index);
        switch (type) {
            case 0:
                space = MBMasuGet(0x96);
                break;
            case 1:
                space = MBMasuGet(0x7E);
                break;
            case 2:
                space = MBMasuGet(0x70);
                break;
            default:
                space = MBMasuGet(0x84);
                break;
        }
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 20));
        HuPrcChildWait();
        MBStatusShowAll();
        D_800A12D8_main = 0;
        mbItemBtnF = 1;
    }
    switch (type) {
        case 0:
        case 1:
            GwSystem.boardData.halfWordBytes[3] ^= 1;
            break;
        default:
            GwSystem.boardData.halfWordBytes[4] ^= 1;
            break;
    }
end:
    HuPrcSleep(10);
}

// Offers the ride if the platform is on the player's side.
void MB5Ev_CartRideCheck(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x96:
            if (GwSystem.boardData.halfWordBytes[3] == 0) {
                MB5Ev_CartRide();
            }
            break;
        case 0x7E:
            if (GwSystem.boardData.halfWordBytes[3] != 0) {
                MB5Ev_CartRide();
            }
            break;
        case 0x70:
            if (GwSystem.boardData.halfWordBytes[4] == 0) {
                MB5Ev_CartRide();
            }
            break;
        default:
            if (GwSystem.boardData.halfWordBytes[4] != 0) {
                MB5Ev_CartRide();
            }
            break;
    }
}

// The cart rolls through without a rider and the platform changes side.
void MB5Ev_CartPass(s32 type, SpaceData *start) {
    Vec pos;
    GW_PLAYER *player = MBPlayerGet(-1);
    SpaceData *from;
    SpaceData *to;
    SpaceData *home;
    SpaceData *space;
    Object *gate;
    Object *cart;

    D_800A12D8_main = 1;
    WipeCreateOut(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&mb5ev_cartCameraPos, &start->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&mb5ev_cartCameraPos);
    HuPrcSleep(5);
    func_800E6FCC_shared_board();
    MB5Ev_CartMovePlayers(mb5ev_cartHitMasu[type], type, 1, MB5Ev_CartLineUp(type));
    if (type == 2 || type == 3) {
        MB5Ev_CartMovePlayers(mb5ev_cartDodgeMasu[type], type, 2, 0);
    }
    switch (type) {
        case 0:
            from = MBMasuGet(0x92);
            to = MBMasuGet(0x91);
            gate = mb5ev_cartPlatform1;
            home = MBMasuGet(0x7F);
            break;
        case 1:
            from = MBMasuGet(0x91);
            to = MBMasuGet(0x92);
            home = MBMasuGet(0x97);
            gate = mb5ev_cartPlatform1;
            break;
        case 2:
            from = MBMasuGet(0x90);
            to = MBMasuGet(0x8F);
            home = MBMasuGet(0x85);
            gate = mb5ev_cartPlatform2;
            break;
        default:
            from = MBMasuGet(0x8F);
            to = MBMasuGet(0x90);
            gate = mb5ev_cartPlatform2;
            home = MBMasuGet(0x71);
            break;
    }
    mb5ev_cartModel = cart = MBModelCreate(0x4C, NULL);
    MBModelTempAllocFree(cart);
    HuVecCopy3F(&cart->coords, &from->coords);
    switch (type) {
        case 0:
            cart->coords.x += 0.8f;
            HuVecCopyXYZ(&cart->rot, -1.0f, 0.0f, 0.0f);
            break;
        case 1:
            HuVecCopyXYZ(&cart->rot, 1.0f, 0.0f, 0.0f);
            break;
        case 2:
            cart->coords.x += 1.5f;
            HuVecCopyXYZ(&cart->rot, -1.0f, 0.0f, 0.0f);
            break;
        default:
            cart->coords.x -= 2.0f;
            HuVecCopyXYZ(&cart->rot, 1.0f, 0.0f, 0.0f);
            break;
    }
    HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&cart->coords, &to->coords, &cart->coords, 2.0f));
    omAddPrcObj(MB5Ev_CartSound, 0x4800, 0, 0)->user_data = (void *)type;
    omAddPrcObj(MB5Ev_CartPlatformMove, 0x4800, 0, 0)->user_data = (void *)type;
    WipeCreateIn(4, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuVecCopy3F(&pos, &start->coords);
    switch (type) {
        case 0:
            while (cart->coords.x - pos.x > 20.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x35);
            break;
        case 1:
            while (pos.x - cart->coords.x > 20.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x1A);
            break;
        case 2:
            while (cart->coords.x - pos.x > 20.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x40);
            break;
        default:
            while (pos.x - cart->coords.x > 20.0f) {
                HuPrcVSleep();
            }
            space = MBMasuGet(0x10);
            break;
    }
    HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&mb5ev_cartCameraPos, &space->coords, &mb5ev_cartCameraPos, 2.0f));
    HuPrcChildWait();
    MBModelKill(cart);
    func_800EE688_shared_board(gate, 10.0f, -1.0f);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&gate->coords, &home->coords, &gate->coords, 20));
    HuPrcChildWait();
    HuAudFXPlay(0x1AE);
    HuAudFXPlay(0x1AF);
    switch (type) {
        case 0:
        case 1:
            GwSystem.boardData.halfWordBytes[3] ^= 1;
            break;
        default:
            GwSystem.boardData.halfWordBytes[4] ^= 1;
            break;
    }
    if (MBKettouPlayerBitGet(0) != 0) {
        HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&mb5ev_cartCameraPos, &player->player_obj->coords, &mb5ev_cartCameraPos, 2.0f));
        HuPrcChildWait();
    }
    func_800E6FBC_shared_board();
    D_800A12D8_main = 0;
}

void MB5Ev_CartPass1(void) {
    s32 type;
    s32 space;

    if (GwSystem.boardData.halfWordBytes[3] == 0) {
        type = 0;
        space = 0x1A;
    } else {
        type = 1;
        space = 0x35;
    }
    MB5Ev_CartPass(type, MBMasuGet(space));
}

void MB5Ev_CartPass2(void) {
    s32 type;
    s32 space;

    if (GwSystem.boardData.halfWordBytes[4] == 0) {
        type = 2;
        space = 0x10;
    } else {
        type = 3;
        space = 0x40;
    }
    MB5Ev_CartPass(type, MBMasuGet(space));
}

// Entry 4: sets up the board and shows the star.
void MB5_OpStarMapView() {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb5_opCameraScissor);
    MB5_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB5Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks who gets the Poison Mushroom.
s32 MB5_ComNKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    for (i = 0, bestRank = 99, best = MBPlayerTurnGet(); i < 4; i++) {
        if (i != MBPlayerTurnGet()) {
            func_800DA778_shared_board(i);
            if ((MBComTreeExec(&mb5_comNKinokoSelfTree) == 0) &&
                (BoardPlayerRankCalc(i) < bestRank)) {
                bestRank = BoardPlayerRankCalc(i);
                best = i;
            }
        }
    }
    return best;
}

// Computer player: picks who gets the Reverse Mushroom.
s32 MB5_ComRKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    best = MBPlayerTurnGet();
    if (MBComTreeExec(&mb5_comRKinokoSelfTree) != 0) {
        for (i = 0, bestRank = 99; i < 4; i++) {
            if (i != MBPlayerTurnGet()) {
                func_800DA778_shared_board(i);
                if ((MBComTreeExec(&mb5_comRKinokoTargetTree) == 0) &&
                    (BoardPlayerRankCalc(i) < bestRank)) {
                    bestRank = BoardPlayerRankCalc(i);
                    best = i;
                }
            }
        }
    }
    return best;
}

// Returns 1 if the player holds at least as many items as there are turns left.
s32 MB5_ComItemUseUrgent() {
    s32 turnsLeft;
    s32 itemCount;
    GW_SYSTEM *loc;
    loc = &GwSystem;

    turnsLeft = loc->total_turns - loc->current_turn + 1;

    itemCount = MBItemFindEmpty(-1);
    if (itemCount == -1) {
        itemCount = 3;
    }

    return (itemCount < turnsLeft) ? 0 : 1;
}

// Random check used when another player holds a Plunder Chest or Barter Box.
s32 MB5_ComStealGuardRoll(s32 baseOdds, s32 oddsPerLevel) {
    s32 result = 1;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 j;

        if (i == GwSystem.current_player_index) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (GwPlayer[i].itemNo[j] == ITEM_PLUNDER_CHEST || GwPlayer[i].itemNo[j] == ITEM_BARTER_BOX) {
                break;
            }
        }
        if (j < 3) {
            break;
        }
    }
    if (i < 4) {
        result &= -!MBRandCheck100((s8)(baseOdds + oddsPerLevel * GwPlayer[i].cpu_difficulty));
    }
    return result;
}

extern s32 D_80100FA8_shared_board[];
extern s32 D_80100FF4_shared_board[];

// Computer player: returns the item slot to use, or -1.
s32 MB5_ComItemDecide(void) {
    s32 curPlayer = MBPlayerTurnGet();
    GW_SYSTEM *loc = &GwSystem;
    s32 results[3];
    s32 item;
    s32 i;
    s32 j;
    s32 count;
    s32 best;
    s32 slot;

    if (GwSystem.cur_player_used_item & 1) {
        return -1;
    }
    for (slot = 0; slot < 3; slot++) {
        results[slot] = -1;
        item = GwPlayer[curPlayer].itemNo[slot];
        switch (item) {
            case ITEM_NONE:
                continue;
            case ITEM_SKELETON_KEY:
            case ITEM_BOO_REPELLENT:
            case ITEM_KOOPA_KARD:
                for (i = 0, count = 0; i < 3; i++) {
                    if (GwPlayer[curPlayer].itemNo[i] == item) {
                        count++;
                    }
                }
                if (count < 2) {
                    continue;
                }
                break;
            case ITEM_WACKY_WATCH:
                if (loc->total_turns == loc->current_turn) {
                    if (MBPlayerStealRankGet(loc->current_player_index) != 0) {
                        break;
                    }
                }
                if (loc->total_turns - loc->current_turn < 6) {
                    continue;
                }
                if (MBPlayerStealRankGet(loc->current_player_index) == 0) {
                    break;
                }
                continue;
            case ITEM_MUSHROOM:
            case ITEM_LUCKY_CHARM:
                if (MB5_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBRandCheck100(80) == 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_PHONE:
                if (GwPlayer[curPlayer].coin == 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (i != curPlayer && GwPlayer[i].coin == 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    break;
                }
                if (MBRandCheck100(70) != 0 && MB5_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB5_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb5_comGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB5_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb5_comKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb5_comWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb5_comNKinokoTree) == 0) {
                    s32 target = MB5_ComNKinokoTargetGet();

                    mb5_comNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb5_comRKinokoTree) == 0) {
                    s32 target = MB5_ComRKinokoTargetGet();

                    mb5_comRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb5_comPlunderTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb5_comPlunderTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb5_comPlunderTarget == -1) {
                    continue;
                }
                if (best >= 4) {
                    break;
                }
                if (MBRandCheck100(5) == 0) {
                    continue;
                }
                break;
            case ITEM_BARTER_BOX:
                for (i = 0, best = 0; i < 3; i++) {
                    if (i != slot) {
                        s8 it = GwPlayer[loc->current_player_index].itemNo[i];

                        if (it != -1) {
                            best += D_80100FA8_shared_board[it];
                        }
                    }
                }
                for (i = 0, mb5_comBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb5_comBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb5_comBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB5_ComStealGuardRoll(0x32, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_CELLULAR_SHOPPER:
                if (loc->total_turns == loc->current_turn) {
                    continue;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_MAGIC_LAMP:
                if (MB5_ComStealGuardRoll(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb5_comMagicLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB5_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb5_comLuckyLampTree) != 0) {
                    continue;
                }
                break;
        }
        results[slot] = GwPlayer[curPlayer].itemNo[slot];
    }
    slot = 0;
    i = 0;
    for (j = 0; j < 3; j++) {
        item = results[j];
        if (item == -1) {
            continue;
        }
        if (loc->total_turns == loc->current_turn) {
            if (item == ITEM_WACKY_WATCH) {
                return j;
            }
        }
        if (slot < D_80100FF4_shared_board[results[j]]) {
            i = j;
            slot = D_80100FF4_shared_board[results[j]];
        }
    }
    if (slot == 0) {
        return -1;
    }
    return i;
}

// Computer player: picks what to buy.
s32 MB5_ComShopItemChoice(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 found;
    s32 i;
    u32 flag = 1;

    for (i = 0; i < 16; i++) {
        u8 val = mb5_comShopItemPrio[player->chr][i];

        found = MB5Ev_ShopItemIndexGet(val);
        if (found == -1) {
            continue;
        }
        if (D_80100F94_shared_board[val] + 20 > GwPlayer[loc->current_player_index].coin) {
            continue;
        }
        if (MBRandCheck100(mb5_comShopItemOdds[player->chr][i]) != 0) {
            break;
        }
    }
    if (i == 16) {
        found = -1;
    }

    if (found != -1) {
        if (MB5Ev_ShopItemIndexGet(0xE) == found) {
            return found + 1;
        }
        if (MB5Ev_ShopItemIndexGet(0xB) == found && D_80100F94_shared_board[0xB] + 50 <= GwPlayer[loc->current_player_index].coin) {
            return found + 1;
        }
        if (MB5Ev_ShopItemIndexGet(0x4) == found && MBItemFind(loc->current_player_index, 0x4) != -1) {
            found = -1;
            flag = 0;
        }
    }

    if (MBComTreeExec(mb5_comShopMushroomTree[mb5ev_shopSide]) == 0 && GwPlayer[loc->current_player_index].coin >= D_80100F94_shared_board[1]) {
        s32 route = MB5Ev_ShopItemIndexGet(1);

        if (route != -1) {
            return route + 1;
        }
    }
    if (found != -1) {
        return found + 1;
    }

    i = MBComTreeExec(mb5_comShopExtraTree[mb5ev_shopSide]);
    if (i == 0) {
        for (; i < 16; i++) {
            u8 val = mb5_comShopItemPrio[player->chr][i];

            if (val == 4 && flag == 0) {
                continue;
            }
            found = MB5Ev_ShopItemIndexGet(val);
            if (found == -1) {
                continue;
            }
            if (D_80100F94_shared_board[val] > GwPlayer[loc->current_player_index].coin) {
                continue;
            }
            if (MBRandCheck100(mb5_comShopItemOdds[player->chr][i]) != 0) {
                return found + 1;
            }
        }
    }

    found = MB5Ev_ShopItemIndexGet(0);
    if (found != -1) {
        return found + 1;
    }
    mb5_comShopLeaveF = 1;
    return MB5Ev_ShopItemCountGet() + 2;
}

// Computer player: answers the shop question.
s32 MB5_ComShopEnterChoice(void) {
    if (mb5_comShopLeaveF != 0) {
        mb5_comShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb5_comShopEnterTree[mb5ev_shopSide]) + 1;
}
