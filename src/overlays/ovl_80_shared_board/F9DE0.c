#include "common.h"
#include "105D50.h"
#include "ECA50.h"
#include "FA250.h"

// The Koopa suit (KSuit) model worn over a player, and the extra fifth "player" slot.

// TODO: properly split data/rodata in F5E80.c and F9DE0.c

extern u16 mbKSuitMotTbl[24];
extern u32 D_801011A0_shared_board;
extern char *D_801011C0_shared_board[];
extern u32 D_801011E0_shared_board;
extern omObjData *D_80101200_shared_board;
extern s16 mbKSuitMasuNo;
extern Object *D_80105710_shared_board;

// void MBKSuitKill(void);
// void Hu3DModelObjReplace(s16, s32, s16, const char*);
// void MBMasuLinkFind(s16 arg0, s8 *chainOut, s8 *linkOut);
// void MBMotionKill(s16 arg0);
// s16 MBMotionFileCreate(s32);

const char D_801021F0_shared_board[] = " 1 VS 1 GAME";
const char D_80102200_shared_board[] = " BATTLE GAME";
const char D_80102210_shared_board[] = " ITEM   GAME";
const char D_80102220_shared_board[] = " 2 VS 2 GAME";
const char D_80102230_shared_board[] = " 1 VS 3 GAME";
const char D_80102240_shared_board[] = "4=PLAYER GAME";

const u32 mbTelopLast5FrameTbl[] = { 258, 0x03030303, 0x03040000 };
const u32 mbTelopPlayerFileTbl[] = { 0x00EE00EF, 0x00F000F1, 0x00F200F3, 0x00F400F5 };

const char D_8010226C_shared_board[] = "c005_000-bmerge1";
const char D_80102280_shared_board[] = "Luigi1-atama_1";
const char D_80102290_shared_board[] = "c003_000-head_1";
const char D_801022A0_shared_board[] = "C002_000b-bmerge10_1";
const char D_801022B8_shared_board[] = "c001_000-atama_2";
const char D_801022CC_shared_board[] = "atama_2";

// char const D_8010226C_shared_board[] = "c005_000-bmerge1";
// char const D_80102280_shared_board[] = "Luigi1-atama_1";
// char const D_80102290_shared_board[] = "c003_000-head_1";
// char const D_801022A0_shared_board[] = "C002_000b-bmerge10_1";
// char const D_801022B8_shared_board[] = "c001_000-atama_2";
// char const D_801022CC_shared_board[] = "atama_3";


// const char D_801022CC_shared_board[] = "atama_3";

extern const char D_801022CC_shared_board[];

// Defined after the INCLUDE_RODATA lines so gcc switches back to .rodata for the "atama_3" literal.
// Keep the suit model on top of the player wearing it.
static void MBKSuitMain(omObjData *obj) {
    GW_PLAYER *player;

    player = MBPlayerGet(obj->work[0]);
    HuVecCopy3F(&mbKSuitModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&mbKSuitModel->rot, &player->player_obj->rot);
    HuVecCopy3F(&mbKSuitModel->scale, &player->player_obj->scale);
    mbKSuitModel->velocity.x = player->player_obj->velocity.x;
    mbKSuitModel->flags &= ~1;
    mbKSuitModel->flags = mbKSuitModel->flags | (player->player_obj->flags & 1);
}

void MBKSuitKill(void);
void Hu3DModelObjReplace(s16, char *, s16, const char *);

// Make the suit for the current player. For player index 4 and up it makes model 8 instead.
Object *MBKSuitCreate(void) {
    GW_PLAYER *player;
    Object *model;
    omObjData *obj;
    u32 playerNo;

    playerNo = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MBKSuitKill();
    if (playerNo < 4) {
        mbKSuitModel = MBModelCreate(0x23, &D_801011A0_shared_board);
        obj = omAddObj(0x3FFF, 0U, 0U, -1, MBKSuitMain);
        D_80101200_shared_board = obj;
        obj->work[0] = playerNo & 0xFF;
        Hu3DModelObjReplace(player->player_obj->omObj1->model[0], D_801011C0_shared_board[GwPlayer[playerNo].chr], mbKSuitModel->omObj1->model[0], "atama_3");
        HuVecCopy3F(&mbKSuitModel->coords, &player->player_obj->coords);
    } else {
        model = MBModelCreate(8, &D_801011E0_shared_board);
        mbKSuitModel = model;
        GwPlayer[4].player_obj = model;
        MBModelDispOff(model);
    }
    return mbKSuitModel;
}

void MBKSuitKill(void) {
    if (mbKSuitModel != NULL) {
        MBModelKill(mbKSuitModel);
        mbKSuitModel = NULL;
    }
    if (D_80101200_shared_board != NULL) {
        omDelObj(D_80101200_shared_board);
        D_80101200_shared_board = NULL;
    }
}

// Forget the model and object; MBKSuitClose removes them.
void MBKSuitInit(void) {
    mbKSuitModel = NULL;
    D_80101200_shared_board = NULL;
}

void MBKSuitClose(void) {
    MBKSuitKill();
}

void MBKSuitMotionSet(s16 motionNo, s32 attr) {
    MBMotionSet(mbKSuitModel, motionNo, attr);
}

void MBKSuitMotionShiftSet(s16 motionNo, s16 start, s16 blendTime, s32 attr) {
    MBMotionShiftSet(mbKSuitModel, motionNo, start, blendTime, attr);
}

// Move that model to D_80105710's position and give the fifth player the path
// position of the space set below.
void MBKSuitMasuPut(void) {
    HuVecCopy3F(&mbKSuitModel->coords, &D_80105710_shared_board->coords);
    MBMasuLinkFind(mbKSuitMasuNo, &GwPlayer[4].clink, &GwPlayer[4].clink + 1);
    MBMasuLinkFind(mbKSuitMasuNo, &GwPlayer[4].nlink, &GwPlayer[4].nlink + 1);
    GwPlayer[4].nidx = GwPlayer[4].nidx + 1;
}

void MBKSuitMasuSet(s16 masuNo) {
    mbKSuitMasuNo = masuNo;
}

// Note: despite the name this calls MBModelDispOff (hides the suit).
void MBKSuitDispOn(void) {
    if (mbKSuitModel != NULL) {
        MBModelDispOff(mbKSuitModel);
    }
}

// Note: despite the name this calls MBModelDispOn (shows the suit).
void MBKSuitDispOff(void) {
    if (mbKSuitModel != NULL) {
        MBModelDispOn(mbKSuitModel);
    }
}

// Load the suit's version of motion file fileNum into motion slot motionNo.
void MBKSuitMotionLoad(s32 motionNo, s32 fileNum) {
    omObjData *objData;
    s16 motion;
    s32 dataNum;
    u32 i;
    Object *obj = mbKSuitModel;

    objData = obj->omObj1;

    for (i = 0; i < ARRAY_COUNT(mbKSuitMotTbl); i += 2) {
        if (mbKSuitMotTbl[i] == fileNum) {
            break;
        }
    }

    dataNum = mbKSuitMotTbl[i + 1] | 0x000A0000;
    motion = objData->motion[motionNo];

    if ((motion != -1) && (obj->unk46 != motionNo)) {
        MBMotionKill(motion);
    }

    objData->motion[motionNo] = MBMotionFileCreate(dataNum);
}
