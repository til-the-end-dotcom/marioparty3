#include "common.h"
#include "../ovl_80_shared_board/F5E80.h"
#include "../ovl_80_shared_board/101840.h"
#include "../ovl_80_shared_board/113750.h"
#include "../ovl_80_shared_board/ECA50.h"
#include "../ovl_80_shared_board/FA250.h"
#include "../ovl_80_shared_board/10C230.h"
#include "../ovl_80_shared_board/EAB00.h"
#include "w02.h"

void MBWinCloseKill(void);

typedef struct {
    /* 0x00 */ Object *obj1;
    /* 0x04 */ Object *obj2;
    /* 0x08 */ s32 motionNo;
    /* 0x0C */ s32 stopF;
} ModelAnimWork;

typedef struct {
    u8 unk[4];
} Unk4Bytes;

typedef struct UnkStar {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ Vec pos;
} UnkStar; // sizeof?

typedef struct UnkStarWork {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ Vec unk_0C;
} UnkStarWork; /* size >= 0x18 */

typedef struct SparkleWork {
    Vec vel;
    f32 alpha;
    f32 grow;
    f32 fade;
    Object *model;
    u16 killF;
    char unk_1E[2];
} SparkleWork; // sizeof 0x20

GW_PLAYER *MBPlayerGet(s32 playerIndex);

s16 MBComTreeExec(void *);

s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);

void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);

extern u32 *D_80101734_shared_board[];
void MBDlgWinClose(void);
void MBDlgWinInsertCreate(s16 portrait, s32 mesNo, s32 str0, s32 str1, s32 str2, s32 str3, s32 str4);
void MBDlgWinKill(void);
s32 MBItemFindEmpty(s32 playerNo);
void MBItemRemoveEmpty(s32 playerNo);
s32 MBItemSelNoGet(void);
Object *MBModelCreate(u8 modelNo, u32* motionList);
void MBModelKill(Object* object);
void MBPlayerMotionLoad(s32 playerNo, s32 motionNo, s32 fileNum);
void MBPlayerVibrate(s16 playerIndex, s16 vibrationStrength);
s32 MBRand(f32 num);
void MBStatusItemPosSet(s32 playerNo, s32 itemNo, s16 x, s16 y);
void MBStatusItemPriSet(s32 playerNo, s32 itemNo, u16 priority);
void MBStatusItemSprKill(s32 playerIndex);
void MBStatusItemTPLvlSet(s32 playerNo, s32 itemNo, s16 tpLvl);
void MBWinInsertOpen(s32 mesNo, char *str0, u32 str1, u32 str2, u32 str3, u32 str4);
void func_800E2260_shared_board(s32 playerNo, char *text);
void MBWinWaitForPlayer(s32 playerNo);
s32 func_800EF0D8_shared_board(s32 notCurrentF);

void MBMasuTypeSet(s16 spaceIdx, s32 newSpaceType);

s32 MBCameraStopCheck(void);
Unk3 *MBHelpWinCreate(s16 type, s16 y, u8 hideable);

void MBHelpWinKill(Unk3 *work);

SpaceData *MBMasuGet(s16 spaceIdx);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);
Process *MBModelFloatCreate(Object* model, f32 speed, f32 range);

SpaceData *MBMasuGet(s16 spaceIdx);
void MBModelDispOff(Object* object);
Object *MBModelLinkCreate(Object *src);
s32 MBMapFullIconObjAdd(s8 type, Object* obj, s16 ofsX, s16 ofsY);

SpaceData *MBMasuGet(s16 spaceIdx);
void MBModelDispOff(Object* object);
Object *MBModelLinkCreate(Object *src);
void MBModelTempAllocFree(Object* object);

s32 MBMasuEventCall(s16 spaceIdx, s16 type);
s16 func_800FF834_shared_board(void);

void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);

s32 MBWinComWaitGet(void);

void MBStatusItemPosGet(s32 playerIndex, s32 itemIndex, s32 *xPos, s32 *yPos);
void MBStatusItemScaleSet(s32 playerNo, s32 itemNo, f32 xScale, f32 yScale);

void MBComTargetPlayerSet(s32 playerNo);

void MBComTargetPlayerSet(s32 playerNo);

s16 MBRandCheck100(s8 percent);

extern GW_PLAYER GwPlayer[5]; // 5 players due to remnants of mp2's bowser bomb
extern GW_SYSTEM GwSystem;
extern s16 mbDlgWinId;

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
void MBStatusItemSprPosGet(s32 playerNo, s32 itemNo, f32 *x, f32 *y);

typedef struct W02ModelWork {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 range;
    /* 0x0C */ f32 speed;
    /* 0x10 */ char unk10[0xC];
    /* 0x1C */ f32 x;
    /* 0x20 */ f32 y;
    /* 0x24 */ f32 z;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ HmfModelData_UnkBC_Unk58_Struct *unk58;
} W02ModelWork; // sizeof 0x5C

extern u8 D_800CB99C_main;
extern s32 D_8010197C_shared_board[];

extern Object *D_801011FC_shared_board;
extern HmfModel *HmfModelData;

extern HmfModel *HmfModelData;

void MBStatusItemRotSet(s32 playerNo, s32 itemNo, f32 angle);

void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
void *MBPlayerVibrateObjCreate(s16 playerNo, s16 vibrateStrength, s32 sleepTime);
extern u16 D_800C9520_main[];
extern s32 D_80101040_shared_board[];

u16 MBMotionStartCheck(Object* object);
extern D_800CCF58_main_Struct *D_800CCF58_main;
extern u8 D_80100F94_shared_board[];


typedef struct BranchLink {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 idx;
    /* 0x04 */ s16 rev;
} BranchLink;
typedef BranchLink BranchPair[2];
typedef s16 SpaceTriple[3];

void Hu3DModelFaceReverse(s16 modelId);
void MBDDebugComboKill(Object *obj, Vec *pos, s32 frames);

f32 MBVecAngleGet(Vec *vec);


extern s16 D_800CDBC8_main;

void MBStatusItemOfsApply(s32 playerNo, s32 itemNo, f32 ofsX, f32 ofsY);

void MBModelDispOn(Object *);

void HuParticleSetup(s16, s32, s32, void *);

Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime);
Process *MBPosStepCreate(Vec *, Vec *, Vec *, f32);
void MBMasuLinkFind(s16 spaceIdx, s8 *chainOut, s8 *linkOut);
void MBCameraPosWarp(Vec* pos, s32 priF);
void HuSndSeFadeOutAll(s32);
s32 MBPlayerComCheck(s16 playerNo);

UnkBoard8 *MBSprSetCreate(s16, s16);
void MBSprSetKill(UnkBoard8 *);
s16 MBPlayerTurnGet(void);

// Sets a model's rotation matrix to a turn of "angle" degrees around the Z axis.
#define MODEL_MTX_ROT_Z(obj, angle)                                                                                       \
    sincosdf(angle, &HmfModelData[(obj)->omObj1->model[0]].mtx[1], &HmfModelData[(obj)->omObj1->model[0]].mtx[0]);        \
    HmfModelData[(obj)->omObj1->model[0]].mtx[4] = -HmfModelData[(obj)->omObj1->model[0]].mtx[1];                         \
    HmfModelData[(obj)->omObj1->model[0]].mtx[5] = HmfModelData[(obj)->omObj1->model[0]].mtx[0];                          \
    HmfModelData[(obj)->omObj1->model[0]].mtx[2] = HmfModelData[(obj)->omObj1->model[0]].mtx[3] =                         \
        HmfModelData[(obj)->omObj1->model[0]].mtx[7] = HmfModelData[(obj)->omObj1->model[0]].mtx[6] =                     \
            HmfModelData[(obj)->omObj1->model[0]].mtx[8] = HmfModelData[(obj)->omObj1->model[0]].mtx[9] =                 \
                HmfModelData[(obj)->omObj1->model[0]].mtx[11] = HmfModelData[(obj)->omObj1->model[0]].mtx[12] =           \
                    HmfModelData[(obj)->omObj1->model[0]].mtx[13] = HmfModelData[(obj)->omObj1->model[0]].mtx[14] = 0.0f; \
    HmfModelData[(obj)->omObj1->model[0]].mtx[10] = HmfModelData[(obj)->omObj1->model[0]].mtx[15] = 1.0f;

// Returns the space where the guide shows the current star.
s16 MB2Ev_StarGuideMasuGet(void) {
    return mb2ev_StarGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffles the order of the 8 star places, keeping the swap limits in mb2ev_StarSwapMinIndex.
void MB2Ev_StarShuffle(void) {
    s32 i;
    s32 idx1;
    s32 idx2;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 0x3C; i++) {
        idx1 = rand8() & 7;
        idx2 = rand8() & 7;

        if (idx1 != idx2) {
            if (idx1 < mb2ev_StarSwapMinIndex[idx2]) {
                continue;
            }
            if (idx2 < mb2ev_StarSwapMinIndex[idx1]) {
                continue;
            }
            {
                s32 swap = mb2ev_StarShuffleOrder[idx1];
                mb2ev_StarShuffleOrder[idx1] = mb2ev_StarShuffleOrder[idx2];
                mb2ev_StarShuffleOrder[idx2] = swap;
                swap = mb2ev_StarSwapMinIndex[idx1];
                mb2ev_StarSwapMinIndex[idx1] = mb2ev_StarSwapMinIndex[idx2];
                mb2ev_StarSwapMinIndex[idx2] = swap;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        loc->star_spawn_indices[i] = mb2ev_StarShuffleOrder[i];
    }
}

// Moves on to the next star place. After the last one it reshuffles and avoids repeating a place.
void MB2Ev_StarNextPos(void) {
    GW_SYSTEM *loc;
    s32 lastPlace;
    s32 firstPlace;

    loc = &GwSystem;
    loc->current_star_spawn++;
    if (loc->current_star_spawn >= 8) {
        lastPlace = loc->star_spawn_indices[7];
        loc->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB2Ev_StarShuffle();
        firstPlace = loc->star_spawn_indices[0];
        if ((lastPlace ^ firstPlace) == 0) {
            loc->star_spawn_indices[0] = loc->star_spawn_indices[7];
            loc->star_spawn_indices[7] = firstPlace;
        }
    }
}

// Turns the current star place into a star space.
void MB2Ev_StarMasuInit(void) {
    s32 i;
    GW_SYSTEM *loc = &GwSystem;

    for (i = 0; i < 8; i++) {
        GWBoardFlagSet(mb2ev_StarFlag[i]);
    }
    MBMasuTypeSet(mb2ev_StarMasu[loc->star_spawn_indices[loc->current_star_spawn]], 0xE);
    GWBoardFlagClear(mb2ev_StarFlag[loc->star_spawn_indices[loc->current_star_spawn]]);
}

// Returns 1 if the space is where the star is now.
s32 MB2Ev_StarCheck(s16 space) {
    GW_SYSTEM *sys = &GwSystem;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (space == mb2ev_StarMasu[i]) {
            if (i == sys->star_spawn_indices[sys->current_star_spawn]) {
                sys->unk_0E = mb2ev_StarFlag[i];
                return 1;
            }
            break;
        }
    }
    return 0;
}

// Process: makes the Millennium Star appear at a space, spinning and shrinking in.
void MB2Ev_MillenniumStarIn(void) {
    SpaceData *space = HuPrcCurrentGet()->user_data;
    Object *model;
    s32 obj;
    f32 scale;
    f32 angle;
    s32 i;

    HuAudFXPlay(0x11B);
    mb2ev_MillenniumStarInModel = MBModelCreate(0x3A, NULL);
    model = mb2ev_MillenniumStarInModel;
    HuAuraCreateDefault(model->omObj1->model[0]);
    model->flags |= 4;
    MBModelCameraFace(model);
    HuVecCopy3F(&model->coords, &space->coords);
    model->velocity.x = 50.0f;
    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 2.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 30.0f);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
    Hu3DModelCameraSet(obj, 1);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 30.0f);
    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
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
        HuParticleEmitterWidthSet(obj, scale * 30.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        if ((model->velocity.x <= 10.0f) & (scale <= 0.6f)) {
            if (angle == 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, 0.0f);
    HuParticleEmitterKill(obj);
    mb2ev_MillenniumStarInProc = 0;
    omDelPrcObj(NULL);
}

// Makes the guide (Tumble) hop and waits until it has landed.
void MB2Ev_StarGuideJumpWait(omObjData **guide) {
    omObjData *obj = *guide;

    obj->scale.y = 4.0f;
    obj->scale.z = -0.6f;
    HuPrcSleep(3);
    while (obj->scale.z != 0.0f) {
        HuPrcVSleep();
    }
}

#define GET_STAR_MODEL() mb2_MillenniumStarModel[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]

// Process: the guide shows everyone where the next star is, then leaves this overlay.
void MB2Ev_StarMapView(void) {
    UnkMBGuideData *guide;
    Process *proc;
    SpaceData *space;
    s32 face;
    s32 mesNum;
    GW_SYSTEM *system = &GwSystem;

    D_800A12D4_main = 0;
    guide = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(guide->obj, 2, 0xF, mb2ev_StarGuideFaceTbl[0]);
    MBPlayerMapModelSet();
    MBModelDispOff(GET_STAR_MODEL());
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBBackDecodeSlow();
    MBCameraScrollDivSet(3.0f);
    MB2Ev_StarGuideJumpWait(guide);

    if ((system->current_star_spawn == 0) && (GWBoardFlagCheck(4) == 0)) {
        if (system->current_board_index == 2) {
            mesNum = 0x5E09;
        } else {
            mesNum = 0x5E00;
        }
    } else {
        if (system->current_board_index == 2) {
            mesNum = 0x5E09;
        } else {
            mesNum = 0x5E01;
        }
    }
    HuWinMesSet(guide->amount, mesNum, -1, -1);
    HuWinStyledOpen(guide->amount, 1);
    HuAudFXPlay(0x2A7);
    MBWinAnyInputTextWait(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    HuWinStyledClose(guide->amount, 1);
    Hu3DMotionClear(guide->obj->omObj1->model[0]);

    if ((system->current_board_index != SPINY_DESERT) || (rand8() & 1)) {
        space = MBMasuGet(mb2ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
    }
    MBCameraPos3DSet(&space->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);

    face = MBRand(7.0f);
    MBGuideFaceSet(guide->obj, mb2ev_StarGuideFaceTbl[face]);
    MBMotionSet(guide->obj, -1, 2);

    if (system->current_board_index != 2) {
        proc = omAddPrcObj(MB2Ev_MillenniumStarIn, 0x4800, 0, 0);
        mb2ev_MillenniumStarInProc = proc;
        proc->user_data = space;
        HuPrcSleep(30);
    } else {
        mb2ev_MillenniumStarInProc = NULL;
    }

    HuWinMesSet(guide->amount, mb2ev_StarGuideMesTbl[face], -1, -1);
    HuWinStyledOpen(guide->amount, 1);
    MBWinAnyInputTextWait(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    HuWinStyledClose(guide->amount, 1);

    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    MBPlayerMapModelReset();
    HuAuraKill(mb2ev_MillenniumStarInModel->omObj1->model[0]);
    MBModelKill(mb2ev_MillenniumStarInModel);
    MBModelDispOn(GET_STAR_MODEL());
    MBGuideKill(guide);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Process: the current player receives a star (99 at most).
void MB2Ev_StarGet(void) {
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
    MBModelCameraFace(model);
    if (MBMasuLinkMasuIdGet(MBPlayerGet(-1)->clink, MBPlayerGet(-1)->cidx) == 0x79) {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 35.0f;
    }

    obj = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(obj, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(obj, 15.0f);
    Hu3DModelCameraSet(obj, 1);
    HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    HuParticleEmitterWidthSet(obj, scale * 15.0f);
    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    HuVecCopyXYZ(&camPos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&model->coords, &camPos, &model->coords, 40);

    for (i = 0; i < 40; i++) {
        HuMtxRotYF(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuParticleEmitterWidthSet(obj, scale * 15.0f);
        HuParticleEmitterPosSet(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuParticleEmitterKill(obj);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);
    if (mb2ev_StarGetInBooEventF != 0) {
        HuAudSeqVolFadeOut(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star += 1;
    if (GwPlayer[GwSystem.current_player_index].star >= 100) {
        GwPlayer[GwSystem.current_player_index].star = 99;
    }

    MBPlayerMotionSet(-1, 6, 0);
    CharFXPlayPlayer(0x262, GwSystem.current_player_index);
    if (mb2ev_StarGetInBooEventF != 0) {
        HuPrcSleep(16);
        HuSndMusPause(D_800CDBC8_main);
        HuAudSubSeqPlaySilent(0x6F);
        HuAudSubSeqVolFadeIn(0);
        HuPrcSleep(110);
        HuSndMusResume(D_800CDBC8_main, 0);
        HuAudSeqVolFadeIn(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB2Ev_StarGet and waits for it.
void MB2Ev_StarGetStart(void *guide) {
    Process *process;

    mbItemBtnF = 0;
    process = omAddPrcObj(MB2Ev_StarGet, 0x4800U, 0, 0);
    process->user_data = guide;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Lets the current player look around the board, then restores the buttons.
void MB2_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Same, without touching the camera button or clearing the process status bit.
void MB2_MapScrollCancel(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// Opens the button help windows shown while choosing a direction.
void MB2_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb2_BranchStickHelp = MBHelpWinCreate(0, 0x92, 1);
    mb2_BranchBtnHelp = MBHelpWinCreate(1, 0xA0, 1);
    mb2_BranchItemHelp = MBHelpWinCreate(0xD, 0xAE, 1);
    mb2_BranchMapScrollHelp = MBHelpWinCreate(3, 0xBC, 1);
    mb2_BranchMapOverheadHelp = MBHelpWinCreate(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Closes those help windows.
void MB2_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb2_BranchStickHelp);
    MBHelpWinKill(mb2_BranchBtnHelp);
    MBHelpWinKill(mb2_BranchItemHelp);
    MBHelpWinKill(mb2_BranchMapScrollHelp);
    MBHelpWinKill(mb2_BranchMapOverheadHelp);
}

const u8 mb2ev_ChoicePadBit[] = { 1, 2, 4, 8 };

// Shop item menu, answered by the player or by the computer.
s32 MB2_ComShopItemChoice(u8 *enabled) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb2ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comDelay = MB2_ComShopItemCalc();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < 9; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Shop question menu, answered by the player or by the computer.
s32 MB2_ComShopEnterChoice(void) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb2ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comDelay = 1; // dead store; matches sMBKettouChoiceExec
                comDelay = MB2_ComShopEnterCalc();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Computer player: decides whether to ask Boo for a star (1), coins (0) or nothing (2).
void MB2_ComTeresaTypeCalc(void) {
    s32 current;
    s32 i;
    s32 j;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i != current) && (GwPlayer[i].star != 0)) {
            break;
        }
    }

    if (i != MB_MAX_PLAYERS) {
        if (GwPlayer[current].coin >= 50) {
            if (MBRand(100.0f) < (GwPlayer[current].coin + 10)) {
                mb2_ComTeresaType = 1;
                if (GwPlayer[current].star < STARS_MAX) {
                    return;
                }
            }
        }
    }

    for (j = 0; j < MB_MAX_PLAYERS; j++) {
        if ((j != current) && (GwPlayer[j].coin >= 5)) {
            break;
        }
    }

    if (j != MB_MAX_PLAYERS) {
        mb2_ComTeresaType = 0;
        return;
    }
    mb2_ComTeresaType = 2;
}

// Computer player: also picks who Boo should take from.
void MB2_ComTeresaTargetCalc(void) {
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

    MB2_ComTeresaTypeCalc();

    if (mb2_ComTeresaType == 1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].star != 0)) {
                mb2_ComTeresaTarget = target;
                break;
            }
        }
    } else if (mb2_ComTeresaType == 0) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = playerByRank[i];
            if ((target != current) && (GwPlayer[target].coin >= 5)) {
                mb2_ComTeresaTarget = target;
                break;
            }
        }
    }

    if (i == MB_MAX_PLAYERS) {
        mb2_ComTeresaType = 2;
    }
}

// Boo menu, answered by the player or by the computer.
s32 MB2_ComTeresaChoice(u8 *enabled, s32 askPlayer, s32 cancelMode) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb2ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (askPlayer == 0) {
                    MB2_ComTeresaTargetCalc();
                    comDelay = mb2_ComTeresaType + 1;
                } else {
                    comDelay = mb2_ComTeresaTarget + 1;
                }
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    while (1) {
        i = HuWinChoiceWait(mbDlgWinId, i, cancelMode);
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
s32 MB2_TeresaTypeChoiceGet(s32 enabled) {
    return MB2_ComTeresaChoice(enabled, 0, 1);
}

// Boo menu: who to take from.
s32 MB2_TeresaPlayerChoiceGet(s32 enabled) {
    return MB2_ComTeresaChoice(enabled, 1, 0);
}

// Entry 0: records that this is board 1 (Deep Bloober Sea) and moves on to another overlay.
void MB2_BoardInit(void) {
    GwSystem.current_board_index = 1;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192U);
}

// Entry 1: sets up the board's saved state for a new game.
void MB2_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 11, 0);
    MBMoveMasuSet(1, 11, 0);
    MBMoveMasuSet(2, 11, 0);
    MBMoveMasuSet(3, 11, 0);
    GWBoardFlagSet(3);
    MB2Ev_StarShuffle();
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.wackyWatchUsedState = 0;
    GwSystem.boardData.halfWordBytes[0] = 0;
    GwSystem.boardData.halfWordBytes[1] = MBRand(4.0f);
    omOvlReturnEx(1);
}

// Sets up lights, item hooks, star places and the board's models.
void MB2_ObjectSetup(void) {
    Vec direction;
    SpaceData *space;
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(6, 0x23B, 8, 0);
    MBMasuBlockTblExtSet(mb2_MasuBlockTblExt);
    MBMasuBlockTblSet(mb2_MasuBlockTbl);
    space = MBMasuGet(0x69);
    MBVecDirGet(&space->coords, &MBMasuGet(0x6D)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    space = MBMasuGet(0x73);
    MBVecDirGet(&space->coords, &MBMasuGet(0x6C)->coords, &direction);
    MBMasuArrowAngleAdd(MBVecAngleGet(&direction) + 180.0f);
    MBItemHookSet(0, &MB2Ev_Teresa); // boo event
    MBItemHookSet(1, &MB2Ev_ItemMajinLamp); // magic lamp
    MBItemHookSet(9, &MB2Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB2Ev_ItemWarpBlock); // warp block
    MBItemHookSet(3, &MB2Ev_ItemRobBox); // plunder chest
    MBItemHookSet(4, &MB2Ev_KSuitStart); // activate bowser suit
    MBItemHookSet(5, &MB2Ev_KSuitEnd); // when landing on a space as bowser suit
    MBItemHookSet(6, &MB2Ev_ItemKinoko); // mushroom/golden mushroom/bowser suit
    MBItemHookSet(7, &MB2Ev_ItemShake); // dueling glove/boo bell (?)
    MBItemHookSet(8, &MB2Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB2Ev_ItemNKinoko); // poison mushroom
    MBItemHookSet(0xB, &MB2Ev_ItemRKinoko); // reverse mushroom
    MBItemHookSet(0xE, &MB2Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB2Ev_ItemKoopaPhone);  // bowser phone
    MBItemHookSet(0x10, &MB2Ev_ItemStarYoke); // lucky lamp
    MBItemHookSet(0x11, &MB2Ev_ItemKeyManUse); // skeleton key throw away event
    MBItemHookSet(0x12, &MB2Ev_ItemNullUse); // boo repellant/koopa kard thrown away
    MBItemHookSet(0x13, &MB2Ev_ItemExchangeBox); // barter box
    MBItemHookSet(0x14, &MB2Ev_ItemGambleCoin); // game guy coin
    MBItemHookSet(0x15, &MB2Ev_ItemAfter5); // wacky watch
    MBItemHookSet(0xC, &MB2Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB2Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(MB2_ComItemDecide);

    for (i = 0; i < 8; i++) {
        MBMasuStarSet(i, mb2ev_StarGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB2Ev_StarNextPos();
    }

    MB2Ev_StarMasuInit();
    MB2_MillenniumStarCreateAll();
    MB2_TeresaGuideCreateAll();
    MB2_BankCoinCreateAll();
    MB2_KeyGateCreateAll();
    MB2_BankMapIconCreate();
    MB2_ShopMapIconCreate();
    MB2_CrossCreatureCreate();
    MB2_WhirlDialCreate();
    MB2_GuessMarkCreateAll();
    MB2Ev_StatusMarkCreateAll();
    MBMasuTypeListCreate();
}

// Entry 2: starts the board normally, with its music and space events.
void MB2_Create(void) {
    HuAudSeqPlay(0x19);
    D_800CE198_main = 0x19;
    func_800F8D6C_shared_board(0x19);
    Hu3DCamInit(2);
    MB2_ObjectSetup();
    MBMasuEventTblAdd(mb2ev_EventTbl1);
    MBMasuEventTblAdd(mb2ev_EventTbl2);
    MBHatenaFuncSet(MB2Ev_Hatena);
    MBMasuEventTblAdd(mb2ev_EventTbl3);
    MBMasuEventTblAdd(mb2ev_EventTbl4);
    MBStart(0);
}

// Entry 3: rebuilds the board when play comes back to it.
void MB2_BoardReload(void) {
    Hu3DCamInit(1U);
    MB2_ObjectSetup();
    MBStart(1U);
}

// Creates the Millennium Star that stands at star place i.
void MB2_MillenniumStarCreate(s16 index) {
    Object *obj;

    if (mb2_MillenniumStarModel[index] != NULL) {
        return;
    }
    obj = MBModelCreate(0x3A, NULL);
    HuAuraCreateDefault(obj->omObj1->model[0]);
    if (mb2_MillenniumStarModelBase == NULL) {
        mb2_MillenniumStarModelBase = obj;
    }
    mb2_MillenniumStarModel[index] = obj;
    obj->flags |= 2;
    HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->velocity.x = 10.0f;
    mb2_MillenniumStarEffProc[index] = MBModelFloatCreate(obj, 6.0f, 2.0f);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb2_MillenniumStarModelMasu[index])->coords);
    MBMapFullIconObjAdd(0xB, obj, mb2_MillenniumStarMapIconOfs[index][0], mb2_MillenniumStarMapIconOfs[index][1]);
}

// Kills the Millennium Stars' effect processes.
void MB2_MillenniumStarEffKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (mb2_MillenniumStarEffProc[i] != NULL) {
            omDelPrcObj(mb2_MillenniumStarEffProc[i]);
            mb2_MillenniumStarEffProc[i] = NULL;
        }
    }
}

// Creates a Millennium Star at every star place whose flag is clear.
void MB2_MillenniumStarCreateAll(void) {
    s32 i;

    mb2_MillenniumStarModelBase = NULL;
    for (i = 0; i < 8; i++) {
        mb2_MillenniumStarModel[i] = NULL;
        mb2_MillenniumStarEffProc[i] = NULL;
        MBKinokoEffKillHookSet(MB2_MillenniumStarEffKill);
        if (GWBoardFlagCheck(mb2_MillenniumStarHideFlag[i]) == 0) {
            MB2_MillenniumStarCreate(i);
        }
    }
}

// Creates Boo at his space.
void MB2_TeresaGuideCreate(s16 index) {
    Object *obj;

    if (mb2_TeresaModel[index] != NULL) {
        return;
    }
    if (mb2_TeresaModelBase == NULL) {
        obj = MBModelCreate(0xA, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        mb2_TeresaModelBase = obj;
    } else {
        obj = MBModelLinkCreate(mb2_TeresaModelBase);
    }
    MBModelDispOff(obj);
    mb2_TeresaModel[index] = obj;
    obj->flags |= 2;
    obj->velocity.x = 15.0f;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb2_TeresaMasu[index])->coords);
    MBMapFullIconObjAdd(0xA, obj, mb2_TeresaMapIconOfs[index][0], mb2_TeresaMapIconOfs[index][1]);
}

// Create the Boo models.
void MB2_TeresaGuideCreateAll(void) {
    s32 i;

    mb2_TeresaModelBase = 0;
    for (i = 0; i < 1; i++) {
        mb2_TeresaModel[i] = 0;
        MB2_TeresaGuideCreate(i);
    }
}

// Shows one coin in each bank pile for every ten coins banked (five at most).
void MB2_BankCoinUpdate(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb2_BankCoinMdl[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb2_BankCoinMdl[(bank * 5) + i]);
        }
    }
}

// Creates one of the 10 bank coin models.
void MB2_BankCoinCreate(s16 index) {
    Object *obj;

    if (mb2_BankCoinMdl[index] != NULL) {
        return;
    }
    if (mb2_BankCoinBaseMdl == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        mb2_BankCoinBaseMdl = obj;
    } else {
        obj = MBModelLinkCreate(mb2_BankCoinBaseMdl);
    }
    mb2_BankCoinMdl[index] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb2_BankCoinMasu[index / 5])->coords);
    HuVecAdd(&obj->coords, &mb2_BankCoinOfs[index % 5], &obj->coords);
    obj->omObj1->rot.x = mb2_BankCoinRot[index % 5].x;
    obj->omObj1->rot.z = mb2_BankCoinRot[index % 5].z;
    MBModelDispOff(obj);
}

// Create the coin models of the banks.
void MB2_BankCoinCreateAll(void) {
    s32 i;

    mb2_BankCoinBaseMdl = NULL;
    for (i = 0; i < 10; i++) {
        mb2_BankCoinMdl[i] = NULL;
        MB2_BankCoinCreate(i);
    }
    MB2_BankCoinUpdate();
}

// Creates one of the two skeleton key gates.
void MB2_KeyGateCreate(s16 index) {
    Object *obj;
    SpaceData *space;
    char pad[4];

    if (mb2_KeyGateModel[index] == NULL) {
        if (mb2_KeyGateModelBase == NULL) {
            obj = MBModelCreate(mb2_KeyGateModelByBoard[GwSystem.current_board_index][0],
                                mb2_KeyGateMotionByBoard[GwSystem.current_board_index]);
            MBModelTempAllocFree(obj);
            mb2_KeyGateModelBase = obj;
        } else {
            obj = MBModelLinkCreate(mb2_KeyGateModelBase);
        }
        mb2_KeyGateModel[index] = obj;
        obj->flags |= 2;
        Hu3DMotionAttrChange(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb2_KeyGateMasu[index])->coords);

        space = MBMasuGet(mb2_KeyGateDirMasu[index][0]);
        MBVecDirGet(&MBMasuGet(mb2_KeyGateDirMasu[index][1])->coords,
                    &space->coords, &obj->rot);
        MBMapFullIconObjAdd(0xC, obj,
                                   mb2_KeyGateModelIconOfs[index][0],
                                   mb2_KeyGateModelIconOfs[index][1]);
    }
}

// Create both Skeleton Key gates.
void MB2_KeyGateCreateAll(void) {
    s32 i;

    mb2_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        mb2_KeyGateModel[i] = 0;
        MB2_KeyGateCreate(i);
    }
}

// Process: plays the gate's second sound after a delay.
void MB2Ev_KeyGateSoundProc(void) {
    HuPrcSleep(mb2_KeyGateOpenSfx2Delay[GwSystem.current_board_index]);
    HuAudFXPlay((s16)mb2_KeyGateOpenSfx2[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens a gate with the given motion and sounds.
void MB2Ev_KeyGateOpen(s32 gate, s32 motion) {
    MBMotionSet(mb2_KeyGateModel[gate], (motion - 1), 0);
    Hu3DMotionAttrChange(mb2_KeyGateModel[gate]->omObj1->model[0], 5, 0);

    if (mb2_KeyGateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb2_KeyGateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb2_KeyGateOpenSfx2[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB2Ev_KeyGateSoundProc, 0x1000U, 0, 0);
    }
}

// Process: closes a gate after a delay that depends on the walking speed.
void MB2Ev_KeyGateCloseProc(void) {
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

    Hu3DMotionAttrChange(mb2_KeyGateModel[gate]->omObj1->model[0], 1, 4);

    if (mb2_KeyGateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb2_KeyGateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

// Start closing a gate.
void MB2Ev_KeyGateCloseStart(s32 gate) {
    Process *process = omAddPrcObj(MB2Ev_KeyGateCloseProc, 0x1000, 0, 0);

    process->user_data = (void *)gate;
}

// Adds the map icons for the two banks.
void MB2_BankMapIconCreate(void) {
    s32 i;

    mb2_KeyGateModelBase = NULL;
    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(8, &MBMasuGet(mb2_BankMapIconMasu[i])->coords, mb2_BankMapIconOfs[i][0], mb2_BankMapIconOfs[i][1]);
    }
}

// Adds the map icons for the two shop spaces.
void MB2_ShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBMapFullIconPosAdd(9, &MBMasuGet(mb2_ShopMapIconMasu[i])->coords, mb2_ShopMapIconOfs[i][0], mb2_ShopMapIconOfs[i][1]);
    }
}

// Creates the dial that is spun at the start of the whirlpool event.
void MB2_WhirlDialCreate(void) {
    Object *model;
    SpaceData *space;

    space = MBMasuGet(0x81);
    model = MBModelFileCreate(0x13016D, -1, 0.8f, 0.0f, NULL);
    MBModelTempAllocFree(model);
    mb2_WhirlDialModel = model;
    model->flags |= 2;
    model->rot.x = sindf(-138.0f);
    model->rot.z = cosdf(-138.0f);
    HuVecCopy3F(&model->coords, &space->coords);
}

// Creates the model that carries players in the crossing event.
void MB2_CrossCreatureCreate(void) {
    Object *model;
    SpaceData *space;

    space = MBMasuGet(0x7B);
    model = MBModelFileCreate(0x13016B, -1, 1.0f, 0.0f, NULL);
    MBModelTempAllocFree(model);
    mb2_CrossCreatureModel = model;
    model->flags |= 2;
    HuVecCopy3F(&model->coords, &space->coords);
}

// Shows a mark for each crossing answer that has been used.
void MB2_GuessMarkUpdate(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if ((GwSystem.boardData.halfWordBytes[0] >> i) & 1) {
            MBModelDispOn((Object *)mb2_GuessMarkModel[i]);
        } else {
            MBModelDispOff((Object *)mb2_GuessMarkModel[i]);
        }
    }
}

// Create one guess mark.
void MB2_GuessMarkCreate(s16 index) {
    Object *obj;

    if (mb2_GuessMarkModel[index] == 0) {
        obj = MBModelFileCreate(0x13016C, -1, 1.0f, 0.0f, NULL);
        MBModelTempAllocFree(obj);
        mb2_GuessMarkModel[index] = (s32)obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb2_GuessMarkMasu[index])->coords);
        obj->coords.x -= 4.0f;
        obj->coords.z -= 2.0f;
    }
}

// Create all the guess marks.
void MB2_GuessMarkCreateAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        mb2_GuessMarkModel[i] = 0;
        MB2_GuessMarkCreate(i);
    }
    MB2_GuessMarkUpdate();
}

// Returns 1 if 3 or more of the 4 crossing answers have been used.
s32 MB2Ev_GuessManyUsed(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        count += (GwSystem.boardData.halfWordBytes[0] >> i) & 1;
    }
    return count >= 3;
}

// Where paths join: send the player on to chain 0, index 15, from either side.
void MB2Ev_BranchMerge(void) {
    MBMoveNextMasuSet(-1, 0, 0xF);
    MBMoveBackMasuSet(-1, 0, 0xF);
}

// Junction 1: the current player chooses a direction.
void MB2Ev_Branch1(void) {
    MB2Ev_BranchMain(mb2ev_Branch1Masu, mb2ev_Branch1Link, mb2ev_Branch1Tree);
    omDelPrcObj(NULL);
}

// Coming from space 0x26 without flag 0x80: go on to chain 0, index 0.
// Otherwise the player chooses the way.
void MB2Ev_Branch2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x26 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 0, 0);
        player->rev &= ~1;
    } else {
        MB2Ev_BranchMain(mb2ev_Branch2Masu, mb2ev_Branch2Link, mb2ev_Branch2Tree);
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch3(void) {
    MB2Ev_BranchMain(mb2ev_Branch3Masu, mb2ev_Branch3Link, mb2ev_Branch3Tree);
    omDelPrcObj(NULL);
}

// Coming from space 0x59 without flag 0x80: go on to chain 10, index 0.
// Otherwise the player chooses the way.
void MB2Ev_Branch4(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x59 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 10, 0);
        player->rev &= ~1;
    } else {
        MB2Ev_BranchMain(mb2ev_Branch4Masu, mb2ev_Branch4Link, mb2ev_Branch4Tree);
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch5(void) {
    MB2Ev_BranchMain(mb2ev_Branch5Masu, mb2ev_Branch5Link, mb2ev_Branch5Tree);
}

// Runs junction 5 for a player walking backwards with steps left.
void MB2Ev_Branch5Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB2Ev_Branch5();
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch6(void) {
    MB2Ev_BranchMain(mb2ev_Branch6Masu, mb2ev_Branch6Link, mb2ev_Branch6Tree);
}

// Runs junction 6 for a player walking backwards with steps left.
void MB2Ev_Branch6Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB2Ev_Branch6();
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch7(void) {
    MB2Ev_BranchMain(mb2ev_Branch7Masu, mb2ev_Branch7Link, mb2ev_Branch7Tree);
}

// Runs junction 7 for a player walking backwards with steps left.
void MB2Ev_Branch7Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB2Ev_Branch7();
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch8(void) {
    MB2Ev_BranchMain(mb2ev_Branch8Masu, mb2ev_Branch8Link, mb2ev_Branch8Tree);
}

// Runs junction 8 for a player walking backwards with steps left.
void MB2Ev_Branch8Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB2Ev_Branch8();
    }
}

// Passing event of a junction: let the player choose the way.
void MB2Ev_Branch9(void) {
    MB2Ev_BranchMain(mb2ev_Branch9Masu, mb2ev_Branch9Link, mb2ev_Branch9Tree);
}

// Handles space 0x67 for a player walking backwards.
void MB2Ev_Branch9Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if ((player->rev & 0x80) && mbWalkNum != 0 && MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x67) {
        MB2Ev_Branch9();
    } else if ((player->rev & 0x80) && MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x67) {
        MBMoveBackMasuSet(-1, 0, 16);
        MBMoveNextMasuSet(-1, 0, 14);
    } else if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x67) {
        MBMoveBackMasuSet(-1, 0, 14);
    }
}

// The redirect functions below set the next space when the player came from a given space.
void MB2Ev_RedirectFrom12(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x12) {
        MBMoveNextMasuSet(-1, 4, 5);
    }
}

// If the player came from space 0x23, set the next space to path 0, step 20.
void MB2Ev_RedirectFrom23(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x23) {
        MBMoveNextMasuSet(-1, 0, 0x14);
    }
}

// If the player came from space 0x24, set the next space to path 0, step 5.
void MB2Ev_RedirectFrom24(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x24) {
        MBMoveNextMasuSet(-1, 0, 5);
    }
}

// If the player came from space 0x42, set the next space to path 0, step 20.
void MB2Ev_Redirect4(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x42) {
        MBMoveNextMasuSet(-1, 0, 0x14);
    }
}

// If the player came from space 0x9, set the next space to path 5, step 0.
void MB2Ev_Redirect5(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 9) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// If the player came from space 0x85, set the next space to path 4, step 5.
void MB2Ev_Redirect6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x85) {
        MBMoveNextMasuSet(-1, 4, 5);
    }
}

// If the player came from space 0x28, set the next space to path 2, step 7.
void MB2Ev_Redirect7(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x28) {
        MBMoveNextMasuSet(-1, 2, 7);
    }
}

// If the player came from space 0xD, set the next space to path 5, step 0.
void MB2Ev_Redirect8(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xd) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// If the player came from space 0x2B, set the next space to path 5, step 0.
void MB2Ev_Redirect9(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x2b) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// If the player came from space 0x38, set the next space to path 6, step 11.
void MB2Ev_Redirect10(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x38) {
        MBMoveNextMasuSet(-1, 6, 0xb);
    }
}

// If the player came from space 0x69, set the next space to path 6, step 11.
void MB2Ev_Redirect11(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x69) {
        MBMoveNextMasuSet(-1, 6, 0xb);
    }
}

// If the player came from space 0x5C, set the next space to path 7, step 18.
void MB2Ev_Redirect12(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5c) {
        MBMoveNextMasuSet(-1, 7, 0x12);
    }
}

// If the player came from space 0x87, set the next space to path 7, step 22.
void MB2Ev_Redirect13(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x87) {
        MBMoveNextMasuSet(-1, 7, 0x16);
    }
}

// If the player came from space 0x88, set the next space to path 6, step 5.
void MB2Ev_Redirect14(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x88) {
        MBMoveNextMasuSet(-1, 6, 5);
    }
}

// If the player came from space 0x50, set the next space to path 7, step 22.
void MB2Ev_Redirect15(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x50) {
        MBMoveNextMasuSet(-1, 7, 0x16);
    }
}

// If the player came from space 0x56, set the next space to path 5, step 0.
void MB2Ev_Redirect16(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x56) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// If the player came from space 0x2A, set the next space to path 5, step 0.
void MB2Ev_Redirect17(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x2a) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// If the player came from space 0xC, set the next space to path 5, step 0.
void MB2Ev_Redirect18(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xc) {
        MBMoveNextMasuSet(-1, 5, 0);
    }
}

// Skeleton key gate menu. A computer player takes the first answer.
s32 MB2Ev_YesNoChoiceGet(s32 ignored) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb2ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                comDelay = 1;
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 0x10);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Skeleton key gate: offers to use a key, then sends the player through or around.
void MB2Ev_KeyGate(void) {
    GW_SYSTEM *loc;
    GW_PLAYER *player;
    s32 flag;
    s32 choice;
    void *prc;
    s16 gateMasu;
    s16 masuId;

    loc = &GwSystem;
    player = MBPlayerGet(GwSystem.current_player_index);
    flag = 1;

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x6A) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) != 0x6B) {
            if (MBItemFind(GwSystem.current_player_index, 1) != -1) {
                MBDiceNumberKill(GwSystem.current_player_index);
                MBPlayerMotionSet(-1, -1, 2);
                gateMasu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                switch (gateMasu) {
                    case 0x85:
                    case 0x86:
                        MBPlayerTurnMasu(-1, 8, 0x6A);
                        break;
                    default:
                        MBPlayerTurnMasu(-1, 8, 0x6B);
                        break;
                }
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
                HuPrcChildWait();
                MBPlayerVibrate(-1, 1);

                while (1) {
                    MBDlgWinCreate(0x38, 0x4103);
                    choice = MB2Ev_YesNoChoiceGet(0);
                    MBDlgWinClose();
                    MBDlgWinKill();

                    switch (choice) {
                        case 0:
                            MBDlgWinExec(0x38, 0x4104);
                            GwPlayer[loc->current_player_index].itemNo[MBItemFind(loc->current_player_index, 1)] = -1;
                            MBItemRemoveEmpty(GwSystem.current_player_index);
                            MBStatusItemIconSprReinit(-1);
                            gateMasu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
                            switch (gateMasu) {
                                case 0x85:
                                    MB2Ev_KeyGateOpen(0, 0);
                                    break;
                                case 0x86:
                                    MB2Ev_KeyGateOpen(0, 1);
                                    break;
                                case 0x87:
                                    MB2Ev_KeyGateOpen(1, 0);
                                    break;
                                default:
                                    MB2Ev_KeyGateOpen(1, 1);
                                    break;
                            }
                            flag = 0;
                            prc = MBPlayerVibrateObjCreate(-1, 2, 5);
                            HuPrcSleep(0x14);
                            MBPlayerVibrateObjKill(prc);
                            break;
                        case 1:
                            MBDlgWinExec(0x38, 0x4105);
                            break;
                        case 2:
                            MB2_MapScroll();
                            continue;
                        default:
                            break;
                    }
                    break;
                }

                MBDiceNumberDisp(loc->current_player_index);
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                HuPrcChildWait();
            } else {
                MBDlgWinExec(-1, 0x4106);
            }
        }
    }

    if (flag != 0) {
        masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        switch (masuId) {
            case 0x85:
                MBMoveNextMasuSet(-1, 3, 0);
                player->rev |= 1;
                break;
            case 0x86:
                MBMoveNextMasuSet(-1, 3, 4);
                player->rev &= ~1;
                break;
            case 0x87:
                MBMoveNextMasuSet(-1, 9, 0);
                player->rev |= 1;
                break;
            default:
                MBMoveNextMasuSet(-1, 9, 4);
                player->rev &= ~1;
                break;
        }
    }

    omDelPrcObj(NULL);
}

// Empty.
void MB2Ev_BankEnd(void) {
}

// Empty.
void MB2Ev_Empty(void) {
}

// Empty.
void MB2Ev_TeresaEnd(void) {
}

// Menu answered by the player or the computer. comMode says how the computer picks: 0 or 1
// a random player, 2 the answer in comChoice, else the decision tree at that address.
s32 MB2Ev_ChoiceGet(s32 comMode, s32 comChoice) {
    s32 comDelay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb2ev_ChoicePadBit;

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
                HuWinPadMaskSet(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (comDelay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; comDelay != 0; j++) {
            if (--comDelay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    return HuWinChoiceWait(mbDlgWinId, 0, 1);
}

// Shows a message in a window, waits for the player, then closes the window.
void MB2Ev_MesWinShow(s16 winType, s32 mesId, s16 winArg, s32 playerIndex) {
    s16 size[2];
    s16 win;

    HuWinMesMaxSizeGet(1, size, mesId);
    win = MBWinCreate(winType, size, winArg);
    mbDlgWinId = win;
    HuWinMesSet(win, mesId, -1, -1);
    HuWinPortraitOpen(win);
    MBWinPlayerWait(win, playerIndex);
    HuWinPortraitClose(win, 0);
    HuWinKill(win);
}

// Process: keeps the selected item icon hidden.
void MB2Ev_ItemHideLoop(void) {
    while (TRUE) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// Star space: sells a star for 20 coins.
void MB2Ev_StarMasu(void) {
    GW_SYSTEM *loc;
    s16 spaceIdx;
    s16 choice;

    spaceIdx = MBMasuCurGet();
    loc = &GwSystem;
    spaceIdx = MB2Ev_StarCheck(spaceIdx);
    if (spaceIdx == 1) {
        MBDiceNumberKill(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        MBPlayerTurnMasu(-1, 8, MB2Ev_StarGuideMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuAudFXPlay(0x159);

        if (GwPlayer[loc->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
        }

        if (GwPlayer[loc->current_player_index].star >= 99) {
            MBDlgWinExec(0x16, 0x4804);
        } else {
            if (GwPlayer[loc->current_player_index].coin >= 20) {
            purchaseMenu:
                MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
                choice = MB2Ev_ChoiceGet(2, 0);
                MBDlgWinClose();
                MBDlgWinKill();

                switch (choice) {
                    case 0:
                        MBCoinChangeCreate(loc->current_player_index, -20);
                        MBCoinTakeCreate(loc->current_player_index, -20);
                        HuPrcSleep(30);
                        MBDlgWinExec(0x16, 0x4802);
                        if (D_800A12D0_main != 0) {
                            HuAudSeqStop();
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            D_800C9930_main = -1;
                        } else {
                            HuAudSeqFadeOut(0x5A);
                        }
                        MB2Ev_StarGetStart(mb2_MillenniumStarModelBase);
                        HuPrcSleep(30);
                        func_800EDA58_shared_board();
                        func_800FF7F0_shared_board(2);
                        MB2Ev_Empty();
                        return;
                    case 1:
                        if (D_800A12D0_main != 0) {
                            HuSndMusFadeOut(D_800C9930_main, 60);
                            HuSndMusStart(D_800CE198_main);
                            HuAudSeqVolFadeOut(0);
                            HuAudSeqVolFadeIn(0x5A);
                            D_800C9930_main = -1;
                        }
                        MBDlgWinExec(0x16, 0x4803);
                        MBDiceNumberDisp(loc->current_player_index);
                        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                        HuPrcChildWait();
                        MB2Ev_Empty();
                        return;
                    case 2:
                        MB2_MapScroll();
                        goto purchaseMenu;
                    default:
                        MB2Ev_Empty();
                        return;
                }
            } else {
                MBDlgWinExec(0x16, 0x4801);
            }
        }

        if (D_800A12D0_main != 0) {
            HuSndMusFadeOut(D_800C9930_main, 60);
            HuSndMusStart(D_800CE198_main);
            HuAudSeqVolFadeOut(0);
            HuAudSeqVolFadeIn(0x5A);
            D_800C9930_main = -1;
        }

        MBDiceNumberDisp(loc->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }

    MB2Ev_Empty();
}

// Bank space: pay 5 coins when passing, or collect the bank when landing.
void MB2Ev_BankMasu(void) {
    Object *model;
    Object *effectModel;
    SpaceData *spaceA;
    SpaceData *spaceB;
    GW_SYSTEM *sys;
    Vec *dir;
    s16 mgId;
    s32 choice;
    s32 flag;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 scaleTmp;
    char numStr[0x10];
    char totalStr[0x10];
    Vec dirBuf;

    flag = 0;
    mgId = MBMasuCurGet();
    sys = &GwSystem;
    spaceA = NULL;
    spaceB = NULL;
    if (MBDiceValGet(sys->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (mgId) {
        case 0x21:
            MBPlayerTurnMasu(-1, 8, 0x6E);
            spaceA = MBMasuGet(0x6E);
            spaceB = MBMasuGet(0x21);
            break;
        case 0x4B:
            MBPlayerTurnMasu(-1, 8, 0x70);
            spaceA = MBMasuGet(0x70);
            spaceB = MBMasuGet(0x4B);
            break;
    }

    HuPrcSleep(8);
    if (MBDiceValGet(sys->current_player_index) > 0) {
        MBDiceNumberKill(sys->current_player_index);
    }
    HuAudFXPlay(0x114);

    model = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(model);
    dir = &dirBuf;
    HuVecSubtract(dir, &spaceB->coords, &spaceA->coords);
    MBVecNormalize(dir);
    HuVecCopy3F(&model->rot, dir);
    model->scale.y = 0.0f;
    HuVecCopy3F(&model->coords, &spaceA->coords);
    MBMotionSet(model, -1, 1);
    MBModelDispFlagOn(model);

    effectModel = MBModelCreate(0x35, mb2ev_BankMotionTbl);
    MBModelTempAllocFree(effectModel);
    HuVecCopy3F(&effectModel->rot, dir);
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
        scaleTmp = sindf(angle) * speed;
        model->scale.x = scaleTmp * scaleK + scaleBase;
        scaleTmp = sindf(angle) * speed;
        model->scale.z = scaleTmp * scaleK + scaleBase;
        HuPrcVSleep();
    }

    if (50.0f < angle) {
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        do {
            model->scale.y = sindf(angle) * speed;
            scaleTmp = sindf(angle) * speed;
            model->scale.x = scaleTmp * scaleK + scaleBase;
            scaleTmp = sindf(angle) * speed;
            model->scale.z = scaleTmp * scaleK + scaleBase;
            HuPrcVSleep();
            angle -= scaleStep;
        } while (50.0f < angle);
    }

    model->scale.z = model->scale.x = model->scale.y = 1.0f;
    MBModelDispFlagOn(effectModel);

    if (MBItemFind(-1, 0xF) != -1) {
    dialogLoop:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        choice = MB2Ev_ChoiceGet((s32)mb2ev_BankComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                flag = 1;
                break;
            case 2:
                MB2_MapScroll();
                goto dialogLoop;
        }
    }

    MBMotionSet(model, -1, 0);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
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
        sprintf(numStr, "%d", GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)numStr, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, 0, 0, 0, 0, 0);
        }
        MBDlgWinNextWait();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB2Ev_KoopaKard();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            GwPlayer[sys->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
            MBItemRemoveEmpty(sys->current_player_index);
            MBStatusItemIconSprReinit(sys->current_player_index);
        }

        if (MBDiceValGet(sys->current_player_index) > 0) {
            MBDiceNumberDisp(sys->current_player_index);
        }
    } else {
        if (MBDiceValGet(sys->current_player_index) > 0) {
            if ((GwPlayer[sys->current_player_index].coin != 0) && (GwPlayer[sys->current_player_index].coin < 5)) {
                sprintf(numStr, "%d", GwPlayer[sys->current_player_index].coin);
                sprintf(totalStr, "%d", GwSystem.bank_coins + GwPlayer[sys->current_player_index].coin);
                MBDlgWinInsertCreate(2, 0x1201, (s32)numStr, (s32)totalStr, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += GwPlayer[sys->current_player_index].coin;
                MB2_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                MBCoinTakeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                HuPrcSleep(30);
                MBDlgWinReopen();
            } else if (GwPlayer[sys->current_player_index].coin == 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1202, (s32)numStr, 0, 0, 0, 0);
            } else {
                sprintf(numStr, "%d", GwSystem.bank_coins + 5);
                MBDlgWinInsertCreate(2, 0x1200, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += 5;
                MB2_BankCoinUpdate();
                MBCoinChangeCreate(sys->current_player_index, -5);
                MBCoinTakeCreate(sys->current_player_index, -5);
                HuPrcSleep(30);
                MBDlgWinReopen();
            }
            MBDlgWinNextWait();
            MBDlgWinClose();
            MBDlgWinKill();
            MBDiceNumberDisp(sys->current_player_index);
            HuPrcSleep(10);
        } else {
            if (GwSystem.bank_coins != 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1203, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBCoinChangeCreate(sys->current_player_index, GwSystem.bank_coins);
                MBCoinTakeCreate(sys->current_player_index, GwSystem.bank_coins);
                GwSystem.bank_coins = 0;
                MB2_BankCoinUpdate();
                MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
                MBPlayerMotionSet(-1, 5, 0);
                CharFXPlayPlayer(0x274, sys->current_player_index);
                HuPrcSleep(30);
                MBPlayerMotionSet(-1, -1, 2);
                MBDlgWinReopen();
                MBDlgWinNextWait();
                MBDlgWinClose();
                MBDlgWinKill();
            } else {
                MBDlgWinExec(2, 0x1204);
            }
        }
    }

    HuAudFXPlay(0x115);
    MBMotionSet(model, -1, 4);
    Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
    Hu3DMotionTimeSet(
        model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
    while (MBMotionStartCheck(model) == 0) {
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
        scaleTmp = sindf(angle) * speed;
        model->scale.x = scaleTmp * scaleK + scaleBase;
        scaleTmp = sindf(angle) * speed;
        model->scale.z = scaleTmp * scaleK + scaleBase;
        HuPrcVSleep();
    }

    angle = 90.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 0.0f;
    for (; scaleLimit < angle; angle -= scaleStep) {
        model->scale.y = sindf(angle) * speed;
        scaleTmp = sindf(angle) * speed;
        model->scale.x = scaleTmp * scaleK + scaleBase;
        scaleTmp = sindf(angle) * speed;
        model->scale.z = scaleTmp * scaleK + scaleBase;
        HuPrcVSleep();
    }

    model->scale.y = 0;
    model->scale.x = 0;
    model->scale.z = 0;
    MBModelKill(model);
    MBModelKill(effectModel);
    MB2Ev_BankEnd();
}

// Returns the position of an item in the shop's current list, or -1.
s32 MB2Ev_ShopItemIndexGet(s32 item) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb2ev_ShopItemEnabled[i] != 0) {
            if (mb2ev_ShopItemList[mb2ev_ShopCurShop]
                              [mb2ev_ShopCurList][i] == item) {
                return i;
            }
        }
    }
    return -1;
}

// Returns how many items the shop's current list has.
s32 MB2Ev_ShopItemCountGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb2ev_ShopItemList[mb2ev_ShopCurShop]
                          [mb2ev_ShopCurList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process: squashes and stretches an item sprite.
void MB2Ev_ShopItemSprBounce(void) {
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
void MB2Ev_ShopMasu(void) {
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
    Vec dir;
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
    f32 scaleTmp;
    f32 scale;
    player = MBPlayerGet(-1);
    spaceA = NULL;
    spaceB = NULL;
    model = NULL;
    effectModel = NULL;
    MBPlayerMotionSet(-1, -1, 2);

    masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    switch (masuId) {
        case 0x73:
            camMasu = 0x6C;
            spaceA = MBMasuGet(0x6C);
            spaceB = MBMasuGet(0x73);
            mb2ev_ShopSide = 0;
            break;
        case 0x69:
            camMasu = 0x6D;
            spaceA = MBMasuGet(0x6D);
            spaceB = MBMasuGet(0x69);
            mb2ev_ShopSide = 1;
            break;
        default:
            camMasu = -1;
            break;
    }

    if (camMasu != -1) {
        MBPlayerTurnMasu(-1, 8, camMasu);
        HuPrcSleep(8);
    }
    MBDiceNumberKill(system->current_player_index);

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
        HuVecSubtract(&dir, &spaceB->coords, &spaceA->coords);
        MBVecNormalize(&dir);
        HuVecCopy3F(&model->rot, &dir);
        model->scale.y = 0.0f;
        MBMotionSet(model, -1, 1);
        MBModelDispFlagOn(model);
        HuVecCopy3F(&model->coords, &spaceA->coords);

        if (flag2 != 0) {
            effectModel = MBModelCreate(0x39, mb2ev_ShopMotionTblB);
        } else {
            effectModel = MBModelCreate(0x1B, mb2ev_ShopMotionTblA);
        }
        MBModelTempAllocFree(effectModel);
        HuVecCopy3F(&effectModel->rot, &dir);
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
            scaleTmp = sindf(angle) * speed;
            model->scale.x = scaleTmp * scaleK + scaleBase;
            scaleTmp = sindf(angle) * speed;
            model->scale.z = scaleTmp * scaleK + scaleBase;
            HuPrcVSleep();
        }

        for (; 50.0f < angle; angle -= scaleStep) {
            scaleK = 0.2f;
            scaleBase = 0.8f;
            scaleStep = 11.25f;
            model->scale.y = sindf(angle) * speed;
            scaleTmp = sindf(angle) * speed;
            model->scale.x = scaleTmp * scaleK + scaleBase;
            scaleTmp = sindf(angle) * speed;
            model->scale.z = scaleTmp * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = model->scale.x = model->scale.z = 1.0f;
        MBModelDispFlagOn(effectModel);
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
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
        MBDlgWinExec(dlgWin, mb2ev_ShopLastTurnMes[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb2ev_ShopFullMes[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb2ev_ShopNoCoinMes[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb2ev_ShopWelcomeMes[shopIdx]);
    choice = MB2_ComShopEnterChoice();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb2ev_ShopListByTurnRank[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb2ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb2ev_ShopItemList[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb2ev_ShopItemList[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb2ev_ShopItemList[shopIdx][row][j]] >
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

            MBDlgWinInsertCreate(dlgWin, mb2ev_ShopListMesTbl[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb2ev_ShopCurShop = slot;
            mb2ev_ShopCurList = row;
            mb2ev_ShopItemEnabled = enabled;
            sel = MB2_ComShopItemChoice(enabled);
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
            shopTable = mb2ev_ShopItemList;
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
                    mb2ev_ShopItemList[shopIdx][row][sel];
                item = mb2ev_ShopItemList[shopIdx][row][sel];
            }

            grp = HuSprGrpCreate(1, 5);
            i = 0;
            data = DataRead(D_8010197C_shared_board[item]);
            spriteId = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(grp, 0, spriteId, 0);
            HuSprPriSet(grp, 0, 0xA);
            HuSprAnmModeSet(grp, 0, 0);
            HuSprAttrSet(grp, 0, 0x180C);
            HuSprPosSet(grp, 0, 0xA0, 0x5A);
            HuSprAlphaSet(grp, 0, 0);
            MBVecForwardSet(&dir);
            MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 0xA);
            HuAudFXPlay(0x19);
            for (; i < 10; i++) {
                HuSprAlphaSet(grp, 0, i * 25);
                HuPrcVSleep();
            }
            HuSprAlphaSet(grp, 0, 0x100);

            if (mb2ev_ShopItemList[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb2ev_ShopGiftRowByTurnRank[shopIdx][BoardGetTurnTier(-1)]
                                         [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb2ev_ShopGiftOdds[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb2ev_ShopGiftItem[shopIdx][i];

                    if (camMasu != -1) {
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 1);
                    } else {
                        playerObj->flags |= 0x10;
                        helpWin = MBHelpWinCreate(0x15, 0xA0, 0);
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
                    MBModelJumpSet(playerObj, 2.0f, -0.3f);
                    HuPrcSleep(5);
                    prc = omAddPrcObj(MB2Ev_ShopItemSprBounce, 0x4002, 0, 0);
                    prc->user_data = (void *)grp;
                    MBModelJumpWait(playerObj);
                    MBPlayerMotionSet(-1, -1, 2);

                    grp2 = HuSprGrpCreate(1, 5);
                    i = 0;
                    data = DataRead(D_8010197C_shared_board[item]);
                    spriteId2 = HuSprResRead(data);
                    DataClose(data);
                    HuSprResSet(grp2, 0, spriteId2, 0);
                    HuSprPriSet(grp2, 0, 0xB);
                    HuSprAnmModeSet(grp2, 0, 0);
                    HuSprAttrSet(grp2, 0, 0x1000);
                    HuSprPosSet(grp2, 0, 0xA0, 0x5A);
                    HuSprAlphaSet(grp2, 0, 0);
                    MBVecForwardSet(&dir);
                    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 0xA);

                    sprY = 0x5A;
                    scale = 0.0f;
                    do {
                        HuSprPosSet(grp2, 0, 0xA0, sprY);
                        HuSprAlphaSet(grp2, 0, i * 25);
                        HuSprScaleSet(grp2, 0, scale, scale);
                        i++;
                        HuPrcVSleep();
                        sprY -= 3;
                        scale += 0.1f;
                    } while (i < 10);
                    HuSprScaleSet(grp2, 0, 1.0f, 1.0f);
                    HuSprAlphaSet(grp2, 0, 0x100);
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
            CharFXPlayPlayer(0x274, system->current_player_index);
            HuPrcSleep(20);
            HuPrcVSleep();
            MBPlayerMotionShiftSet(-1, -1, 0, 5, 2);
            HuPrcSleep(10);
            HuSprGrpKill(grp);
            HuSprKill(spriteId);
            break;
        case 1:
            MBDlgWinExec(dlgWin, mb2ev_ShopLeaveMes[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB2_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB2_MapScroll();
            }
            goto itemSelect;
    }

end:
    if (camMasu != -1) {
        HuAudFXPlay(0x115);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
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
            scaleTmp = sindf(angle) * speed;
            model->scale.x = scaleTmp * scaleK + scaleBase;
            scaleTmp = sindf(angle) * speed;
            model->scale.z = scaleTmp * scaleK + scaleBase;
            HuPrcVSleep();
        }

        angle = 90.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 0.0f;
        for (; scaleLimit < angle; angle -= scaleStep) {
            model->scale.y = sindf(angle) * speed;
            scaleTmp = sindf(angle) * speed;
            model->scale.x = scaleTmp * scaleK + scaleBase;
            scaleTmp = sindf(angle) * speed;
            model->scale.z = scaleTmp * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = 0;
        model->scale.x = 0;
        model->scale.z = 0;
        MBModelKill(model);
        MBModelKill(effectModel);
    }
    MBDiceNumberDisp(system->current_player_index);
    HuPrcSleep(10);
}

// Fades a model in.
void MB2Ev_TeresaFadeIn(Object *model) {
    s32 i;

    MBModelDispOn(model);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(model->omObj1->model[0], i);
        Hu3DModelTPLvlSet(model->omObj2->model[0], i);
    }
    Hu3DModelTPLvlSet(model->omObj1->model[0], 0xFF);
    Hu3DModelTPLvlSet(model->omObj2->model[0], 0xFF);
}

// Fades a model out and hides it.
void MB2Ev_TeresaFadeOut(Object *model) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        Hu3DModelTPLvlSet(model->omObj1->model[0], i);
        Hu3DModelTPLvlSet(model->omObj2->model[0], i);
    }

    Hu3DModelTPLvlSet(model->omObj1->model[0], 0);
    Hu3DModelTPLvlSet(model->omObj2->model[0], 0);
    MBModelDispOff(model);
}

// Takes a star from a player, unless Boo Repellent stops it. Returns 1 if taken.
s32 MB2Ev_TeresaStarSteal(s32 playerIndex) {
    s32 hasRareItem = 0;
    s16 grp;
    void *data;
    s16 spriteId;
    s32 i;
    s32 duration;
    Process *process;

    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb2ev_TeresaSprPos[playerIndex].x,
                       mb2ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 0x11; i++) {
        HuSprPosSet(grp, 0,
                           (i * mb2ev_TeresaSprDir[playerIndex].x) +
                               mb2ev_TeresaSprPos[playerIndex].x,
                           (i * mb2ev_TeresaSprDir[playerIndex].y) +
                               mb2ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprAlphaSet(grp, 0, 0xFF);

    if (MBItemFind(playerIndex, 0xC) != -1) {
        hasRareItem = 1;
        process = omAddPrcObj(MB2Ev_BooRepellent, 0x4002, 0, 0);
        process->user_data = (void *)playerIndex;
    }

    if (!hasRareItem) {
        GwPlayer[playerIndex].star--;
    }
    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    duration = hasRareItem ? 0x78 : 0x1E;
    for (i = 0; i < duration; i++) {
        HuSprPosSet(grp, 0,
                           (mb2ev_TeresaSprDir[playerIndex].x * 16.0f) +
                               mb2ev_TeresaSprPos[playerIndex].x,
                           (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                               mb2ev_TeresaSprPos[playerIndex].y +
                               (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 0x10; i >= 0; i--) {
        HuSprPosSet(grp, 0,
                           (i * mb2ev_TeresaSprDir[playerIndex].x) +
                               mb2ev_TeresaSprPos[playerIndex].x,
                           (i * mb2ev_TeresaSprDir[playerIndex].y) +
                               mb2ev_TeresaSprPos[playerIndex].y);
        HuSprAlphaSet(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    return !hasRareItem;
}

// Process: closes the message window and removes it.
void MB2Ev_MesWinCloseProc(void) {
    MBWinCloseKill();
    omDelPrcObj(NULL);
}

// Takes coins from a player, who presses A to lower the loss. Returns the coins taken.
s32 MB2Ev_TeresaSteal(s32 playerIndex) {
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
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, mb2ev_TeresaSprPos[playerIndex].x,
                       mb2ev_TeresaSprPos[playerIndex].y);
    HuSprAlphaSet(grp, 0, 0);

    {
        playerGrp = HuSprGrpCreate(1, 5);
        playerSpriteVisible = 0;
        data = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
        playerSpriteId = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(playerGrp, 0, playerSpriteId, 0);
        HuSprPriSet(playerGrp, 0, 0xA);
        HuSprAnmModeSet(playerGrp, 0, 1);
        if (playerIndex & 1) {
            HuSprAttrSet(playerGrp, 0, 0x1001);
        } else {
            HuSprAttrSet(playerGrp, 0, 0x1000);
        }
        if (MBItemFind(playerIndex, 0xC) != -1) {
            HuSprAttrSet(playerGrp, 0, 0x8000);
        }
        HuSprPosSet(playerGrp, 0,
                           mb2ev_TeresaSprPos[playerIndex].x -
                               (mb2ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                           mb2ev_TeresaSprPos[playerIndex].y +
                               (mb2ev_TeresaSprDir[playerIndex].y * 16.0f));
        HuSprAlphaSet(playerGrp, 0, 0);
        HuAudFXPlay(0x133);

        for (i = 0; i < 0x11; i++) {
            HuSprPosSet(grp, 0,
                               (i * mb2ev_TeresaSprDir[playerIndex].x) +
                                   mb2ev_TeresaSprPos[playerIndex].x,
                               (i * mb2ev_TeresaSprDir[playerIndex].y) +
                                   mb2ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
        HuSprAlphaSet(grp, 0, 0xFF);
        HuSprAlphaSet(playerGrp, 0, 0xFF);

        MBWinInsertOpen(MBItemFind(playerIndex, 0xC) == -1 ? 0x620E : 0x620F,
                        (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
        MBPlayerVibrate(playerIndex, 2);
        MBWinWaitForPlayer(playerIndex);
        if (MBItemFind(playerIndex, 0xC) != -1) {
            omAddPrcObj(MB2Ev_MesWinCloseProc, 0x1000, 0, 0);
            HuPrcSleep(0x14);
        }

        attempts = 0;
        state = 0;
        if (MBItemFind(playerIndex, 0xC) != -1) {
            attempts = 1;
            hasRareItem = 1;
            process = omAddPrcObj(MB2Ev_BooRepellent, 0x4002, 0, 0);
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
                HuSprPosSet(
                    grp, 0,
                    (mb2ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].x,
                    (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].y + (sindf(i * 90) * 2.0f));
            } else if (state == 9) {
                HuSprPosSet(
                    grp, 0,
                    (mb2ev_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].x + (sindf(angle * 90) * 2.0f),
                    (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].y);
                HuSprPosSet(
                    playerGrp, 0,
                    mb2ev_TeresaSprPos[playerIndex].x - 8.0f +
                        (sindf(angle * 90) * 2.0f),
                    (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].y);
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
                        HuSprAnmSet(playerGrp, 0, 1, 0);
                        HuSprAnmModeSet(playerGrp, 0, 1);
                        playerSpriteVisible = 1;
                        HuSprPosSet(
                            playerGrp, 0, mb2ev_TeresaSprPos[playerIndex].x - 8.0f,
                            (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                                mb2ev_TeresaSprPos[playerIndex].y);
                    }
                }
            }
            if ((state == 0) && (playerSpriteVisible == 1)) {
                HuSprAnmSet(playerGrp, 0, 0, 0);
                HuSprAnmModeSet(playerGrp, 0, 1);
                playerSpriteVisible = 0;
                HuSprPosSet(
                    playerGrp, 0,
                    mb2ev_TeresaSprPos[playerIndex].x -
                        (mb2ev_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                    (mb2ev_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb2ev_TeresaSprPos[playerIndex].y);
            }
            HuPrcVSleep();
        }
    }

    MBPlayerVibrateObjKill(dialog);
    if (!hasRareItem) {
        omAddPrcObj(MB2Ev_MesWinCloseProc, 0x1000, 0, 0);
    }

    if (attempts == 0) {
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprPosSet(grp, 0,
                               (i * mb2ev_TeresaSprDir[playerIndex].x) +
                                   mb2ev_TeresaSprPos[playerIndex].x,
                               (i * mb2ev_TeresaSprDir[playerIndex].y) +
                                   mb2ev_TeresaSprPos[playerIndex].y);
            HuSprAlphaSet(grp, 0, i << 4);
            HuSprAlphaSet(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2) {
            HuSprPosSet(grp, 0,
                               (i * mb2ev_TeresaSprDir[playerIndex].x) +
                                   mb2ev_TeresaSprPos[playerIndex].x,
                               (i * mb2ev_TeresaSprDir[playerIndex].y) +
                                   mb2ev_TeresaSprPos[playerIndex].y);
            HuSprPosSet(playerGrp, 0,
                               ((i - 0x10) * mb2ev_TeresaSprDir[playerIndex].x) +
                                   mb2ev_TeresaSprPos[playerIndex].x - 8.0f,
                               (i * mb2ev_TeresaSprDir[playerIndex].y) +
                                   mb2ev_TeresaSprPos[playerIndex].y);
            if (hasRareItem) {
                i -= 2;
            }
            HuPrcVSleep();
        }
        HuSprAnmSet(playerGrp, 0, 0, 0);
        HuSprAnmModeSet(playerGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2) {
            HuSprAlphaSet(grp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    HuSprGrpKill(playerGrp);
    HuSprKill(playerSpriteId);

    playerSpriteVisible = -2;
    if (!hasRareItem) {
        for (i = 0; i < ARRAY_COUNTU(mb2ev_TeresaCoinByTurn); i++) {
            if ((GwSystem.current_turn >= mb2ev_TeresaCoinByTurn[i][0]) &&
                (GwSystem.current_turn <= mb2ev_TeresaCoinByTurn[i][1])) {
                break;
            }
        }
        playerSpriteVisible = mb2ev_TeresaCoinByTurn[i][2];
        for (i = 0; i < ARRAY_COUNTU(mb2ev_TeresaCoinCutByPress); i++) {
            if ((attempts >= mb2ev_TeresaCoinCutByPress[i][0]) &&
                (attempts <= mb2ev_TeresaCoinCutByPress[i][1])) {
                break;
            }
        }
        playerSpriteVisible -= mb2ev_TeresaCoinCutByPress[i][2];
        if (playerSpriteVisible >= GwPlayer[playerIndex].coin) {
            playerSpriteVisible = -1;
        }
    }
    return playerSpriteVisible;
}

// Process: one coin flying to Boo.
void MB2Ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb2ev_TeresaCoinModel);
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
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Start one of Boo's flying coins.
void MB2Ev_TeresaCoinCreate(void *teresa) {
    Process *process = omAddPrcObj(MB2Ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = teresa;
}

// The Boo event: take coins or a star from another player. Also run by the Boo Bell.
void MB2Ev_Teresa(void) {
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
    cameraSet = MBDiceNumberKill(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    menu = 0;
    spaceId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    if (spaceId != 0x79) {
        modelIsLinked = -1;
        camMasu = -1;
        boo = MBModelLinkCreate(mb2_TeresaModelBase);
        MBModelDispOff(boo);
        booVelocity = 30.0f;
        boo->velocity.x = booVelocity;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&boo->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        modelIsLinked = 0;
        camMasu = 0x66;
        space = MBMasuGet(0x66);
        boo = mb2_TeresaModel[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
            Hu3DModelFaceReverse(model->omObj1->model[0]);
        }
        Hu3DModelRemakeStatic(model->omObj1->model[0]);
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
            if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB2Ev_TeresaFadeIn(boo);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        MBDDebugComboKill(boo, &space->coords, 5);
        MBPlayerTurnMasu(-1, 5, spaceId);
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
    menuResult = MB2_TeresaTypeChoiceGet(choices);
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
    playerChoice = MB2_TeresaPlayerChoiceGet(choices);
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
                MB2_MapScrollCancel();
                D_800CB99C_main = 1;
                omAllPause();
            } else {
                MB2_MapScroll();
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
        if (rank < mb2ev_TeresaComRankOdds[i]) {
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
            if (GwSystem.current_turn >= mb2ev_TeresaCoinByTurn[i][0] &&
                GwSystem.current_turn <= mb2ev_TeresaCoinByTurn[i][1]) {
                break;
            }
        }
        estimatedAmount = mb2ev_TeresaCoinByTurn[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB2Ev_TeresaFadeOut(boo);
    if (menu == 0) {
        resultAmount = MB2Ev_TeresaSteal(target);
        MB2Ev_TeresaFadeIn(boo);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], "%d", resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], "%d", resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb2ev_TeresaResultMesLimit[i]) {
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
            mb2ev_TeresaCoinModel = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb2ev_TeresaCoinModel);
            MBModelDispOff(mb2ev_TeresaCoinModel);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB2Ev_TeresaCoinCreate((s32)boo);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb2ev_TeresaCoinModel);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            CharFXPlayPlayer(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB2Ev_TeresaStarSteal(target);
        MB2Ev_TeresaFadeIn(boo);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb2ev_StarGetInBooEventF = 1;
            MB2Ev_StarGetStart(boo);
            mb2ev_StarGetInBooEventF = 0;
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
    MB2Ev_TeresaFadeOut(boo);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (modelIsLinked == -1) {
        MB2_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
    } else {
        MB2_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB2Ev_TeresaFadeOut(boo);
    }
    MBVecForwardSet(&boo->rot);
    if (modelIsLinked == -1) {
        MBModelKill(boo);
    }
    if (camMasu != -1) {
        HuAudFXPlay(0x126);
        MBMotionSet(model, -1, 4);
        Hu3DMotionSpeedSet(model->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (MBMotionStartCheck(model) == 0) {
            HuPrcVSleep();
        }
        scale = 1.0f / sindf(50.0f);
        for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb2ev_TeresaMirrorByBoard[sys->current_board_index] != 0) {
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
        MBDiceNumberDisp(sys->current_player_index);
    }
    if (modelIsLinked != -1) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB2Ev_TeresaEnd();
}

// Close the first gate.
void MB2Ev_KeyGate1Close(void) {
    MB2Ev_KeyGateCloseStart(0);
}

// Close the second gate.
void MB2Ev_KeyGate2Close(void) {
    MB2Ev_KeyGateCloseStart(1);
}

// Creates one sparkle that drifts, grows and fades.
omObjData *MB2Ev_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killWhenDone, Vec *velocity, s32 altColor) {
    Object *model;
    SparkleWork *work;
    omObjData *obj;

    obj = omAddObj(0x1F4, 0, 0, -1, MB2Ev_SparkleMain);
    work = obj->data = HuMemAllocTag(sizeof(SparkleWork), 0x7918);
    work->alpha = 255.0f;
    work->grow = grow;
    work->fade = fade;

    HuVecCopy3F(&work->vel, velocity);
    if (altColor != 0) {
        model = MBModelFileCreate(0x1301F8, 0, 1.0f, 0.0f, 0);
    } else {
        model = MBModelFileCreate(0x1301F7, 0, 1.0f, 0.0f, 0);
    }

    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    model->coords.x = pos->x;
    model->coords.y = pos->y;
    model->coords.z = pos->z;
    Hu3DModelColorChangeInit(model->omObj1->model[0]);
    Hu3DModelTPLvlSet(model->omObj1->model[0], 0xFF);
    work->model = model;
    work->killF = killWhenDone;
    return obj;
}

// Update the sparkle effect.
void MB2Ev_SparkleMain(omObjData *obj) {
    SparkleWork *data = obj->data;
    Object *model = data->model;
    f32 scale;
    f32 alpha;

    HuVecAdd(&model->coords, &model->coords, &data->vel);
    scale = model->scale.z + data->grow;
    model->scale.z = scale;
    model->scale.y = scale;
    model->scale.x = scale;
    alpha = data->alpha - data->fade;
    data->alpha = alpha;
    if (alpha < 0.0f) {
        data->alpha = 0.0f;
        if (data->killF != 0) {
            MBModelKill(data->model);
            omDelObj(obj);
            return;
        }
        omSetStatBit(obj, 8);
    }
    Hu3DModelTPLvlSet(model->omObj1->model[0], (u8)data->alpha);
}

const VecTbl8 mb2ev_SparkleDir = {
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

const f64 mb2ev_ItemScaleOfs = 0.3;

// Magic Lamp: takes the player to the star.
void MB2Ev_ItemMajinLamp(void) {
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
    MB2Ev_ItemUseStart();
    lamp = MBModelCreate(0x24, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    HuAudSubSeqVolFadeOut(0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 4, 5);

    angle = 0xB4;
    i = 0;
    while (angle < 0x438) {
        VecTbl8 particleDir = mb2ev_SparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB2Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir.v[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    MBMasuLinkFind(
        mb2ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->clink = link;
    player->cidx = index;
    player->nlink = link;
    player->nidx = index + 1;
    player->blink = link;
    player->bidx = index - 1;
    player->rev &= ~FLAG_REV;
    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    omAllResume();

    while (1) {
        VecTbl8 particleDir2 = mb2ev_SparkleDir;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB2Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2.v[(i / 2) & 7], 0);
        }
        i++;
        HuPrcVSleep();
        angle += 0x14;
        if (angle == 0x500) {
            HuSndMusPause(0);
        }
    }
}

// Runs the star space the Magic Lamp landed on.
void MB2Ev_ItemMajinLampStar(void) {
    s16 ret;

    D_800A12D0_main = 1;
    MBMasuEventCall(mb2ev_StarMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(-1);
    }
}

// Warp Block: swaps the player with another one.
void MB2Ev_ItemWarpBlock(void) {
    s32 currentPlayerIndex;
    GW_PLAYER *player;
    s16 playerIndex;
    s16 spaceIndex;
    s16 fxId;
    s16 ret;

    currentPlayerIndex = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MB2Ev_ItemUseStart();
    MBDiceBlockKill(currentPlayerIndex);
    MBPlayerVibrate(CUR_PLAYER, 3);
    GWBoardFlagSet(0x11);
    MBDiceBlockCreate(currentPlayerIndex);
    playerIndex = func_800EF0D8_shared_board(1);
    omAllResume();
    MBHelpBoardKill();
    HuPrcSleep(5);
    HuPrcSleep(25);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    MBModelJumpSet(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    MBDiceBlockHit(currentPlayerIndex);
    MBPlayerMotionShiftSet(currentPlayerIndex, CUR_PLAYER, 0, 10, 2);
    HuPrcSleep(20);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(playerIndex);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    fxId = MBDiceBlockCreate(currentPlayerIndex);
    HuAudFXStop(fxId);
    MBDiceBlockHide(currentPlayerIndex);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    MBDiceValSet(currentPlayerIndex, CUR_PLAYER);
    spaceIndex = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(spaceIndex);
    MBMasuEventCall(spaceIndex, 1);
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(CUR_PLAYER);
    }
    MBDiceSoundStart(currentPlayerIndex);
}

// Process: slides an item sprite and icon from one point to another.
void MB2Ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            HuSprPosSet(work->spriteGroup, 0,
                               work->startX + (deltaX * i), work->startY + (deltaY * i));
        }

        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        HuSprPosSet(work->spriteGroup, 0, work->endX, work->endY);
    }

    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       work->endX + spriteX - work->startX,
                       work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

// Starts sliding an item picture from one point to another. A duration of -1 means 25 frames.
Process *MB2Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(MB2Ev_ItemMove, 0x4002, 0, 0x40);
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
void MB2Ev_ItemKinoko(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB2Ev_ItemMoveCreate(
                                mbItemCursorGrpId, position[0], position[1],
                                mb2ev_ItemUsePos[system->current_player_index].x,
                                mb2ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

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
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the chosen item off the list and fades it out.
void MB2Ev_ItemUseStart(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB2Ev_ItemMoveCreate(
        mbItemCursorGrpId, position[0], position[1],
        mb2ev_ItemStartPos[system->current_player_index].x,
        mb2ev_ItemStartPos[system->current_player_index].y, -1);
    HuPrcSleep(20);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item sprite to its slot in the status panel.
void MB2Ev_ItemToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusItemSprPosGet(GwSystem.current_player_index,
                               MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB2Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     targetX, targetY, -1));
    HuPrcChildWait();

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// The item moves to the middle, rocks and fades.
void MB2Ev_ItemShake(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;
    s32 j;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB2Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb2ev_ItemUsePos[system->current_player_index].x,
                                     mb2ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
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
void MB2Ev_ItemPhoneMove(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;

    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB2Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb2ev_ItemUsePos[system->current_player_index].x,
                                     mb2ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves one item icon to a point, optionally fading it in or out.
void MB2Ev_ItemSlotMove(s32 playerIndex, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepX;
    f32 stepY;
    f32 scale;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    MBStatusItemSprPosGet(playerIndex, slot, &position[0], &position[1]);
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
                                 (f32)((f64)scale + mb2ev_ItemScaleOfs));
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

// Puts the Bowser Suit on.
void MB2Ev_KSuitStart(void) {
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
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuPrcSleep(20);
    CharFXPlayPlayer(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Takes the Bowser Suit off.
void MB2Ev_KSuitEnd(void) {
    Vec direction;
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    MBVecTurnCreate(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
}

// Process: one signal mark flying out of the phone.
void MB2Ev_ItemPhoneWave(void) {
    s32 item = (s32)HuPrcCurrentGet()->user_data;
    void *vibrate = MBPlayerVibrateObjCreate(-1, 1, 5);
    s32 group = (s16)HuSprGrpCreate(1, 0);
    s32 alpha;
    f32 angle;
    f32 x;
    f32 y;

    HuSprResSet(group, 0, mb2ev_PhoneWaveSprId, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x1000);
    MBStatusItemSprPosGet(GwSystem.current_player_index, MBItemSelNoGet(), &x, &y);
    x += 20.0f;
    y -= 20.0f;
    HuSprPosSet(group, 0, x, y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0);
    alpha = 255;
    angle = mb2ev_PhoneWaveAngle[item];
    do {
        x += cosdf(angle) * 5.0f;
        y -= sindf(angle) * 5.0f;
        HuSprPosSet(group, 0, x, y);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 20;
    } while (alpha >= 0);
    HuSprAlphaSet(group, 0, 0);
    MBPlayerVibrateObjKill(vibrate);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Shop phone: choose a shop and buy from here.
void MB2Ev_ItemShopPhone(void) {
    GW_SYSTEM *system = &GwSystem;
    void *data;
    s32 choice;
    s32 i;
    Process *proc;
    s32 sfx;

    data = DataRead(0x1301B8);
    mb2ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB2Ev_ItemPhoneMove();
retry:
    MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
    choice = MB2Ev_ChoiceGet((s32)mb2ev_ShopPhoneComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice < 2) {
        if (choice >= 0) {
            GwSystem.forceShopHost = choice + 1;
            goto chosen;
        }
    }
    {
        proc = omAddPrcObj(MB2Ev_ItemHideLoop, 0, 0, 0);
        omPrcSetStatBit(proc, 0x80);
        MB2_MapScrollCancel();
        D_800CB99C_main = 1;
        omAllPause();
        omDelPrcObj(proc);
        MBHelpBoardKill();
        goto retry;
    }
chosen:
    HuPrcSleep(30);
    HuAudFXPlay(0x147);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB2Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB2Ev_ItemPhoneWave, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb2ev_PhoneWaveSprId);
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
    MB2Ev_ShopMasu();
    GwSystem.forceShopHost = 0;
}

// Bowser Phone: send Bowser to a chosen player.
void MB2Ev_ItemKoopaPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb2ev_PhoneSprId = HuSprResRead(data);
    DataClose(data);
    MB2Ev_ItemPhoneMove();

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB2Ev_ItemPhoneWave, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB2Ev_ItemPhoneWave, 0x4002, 0, 0);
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
        choice = MB2Ev_ChoiceGet(1, 0);
    } else {
        choice = MB2Ev_ChoiceGet(2, loc->current_player_index);
    }
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 4:
            choice = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            process = omAddPrcObj(MB2Ev_ItemHideLoop, 0, 0, 0);
            omPrcSetStatBit(process, 0x80);
            MB2_MapScrollCancel();
            one = 1;
            D_800CB99C_main = one;
            omAllPause();
            omDelPrcObj(process);
            MBHelpBoardKill();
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
    HuSprKill(mb2ev_PhoneSprId);

    if (MBDiceTypeGet(loc->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FCA4C_shared_board();
    MBExitOvlDataSet(0x50, 0, 3, 1);
    MBHelpBoardKill();
    func_800FF7F0_shared_board(2);
    omAllResume();
    HuPrcSleep(-1);
}

// Lucky Lamp: moves the star to the next place.
void MB2Ev_ItemStarYoke(void) {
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
        MB2Ev_ItemUseStart();

        {
            s32 itemSlot = MBItemFind(-1, 9);

            GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
        }
        MBItemRemoveEmpty(system->current_player_index);

        starModel = MBModelCreate(0x3D, NULL);
        Hu3DModelColorChangeInit(starModel->omObj1->model[0]);
        Hu3DModelTPLvlSet(starModel->omObj1->model[0], 0xFF);
        Hu3DModelScaleSet(starModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&starModel->coords, &player->player_obj->coords);
        starModel->coords.y = 100.0f;
        while (starModel->coords.y > 30.0f) {
            starModel->coords.y -= 1.0f;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x127);
    HuSndMusFadeOut(D_800CDBC8_main, 0xB4);
    dialog = MBPlayerVibrateObjCreate(-1, 3, 5);

    for (angle = 180, i = 0; angle < 1080; angle += 20, i++) {
        VecTbl8 velocities = mb2ev_SparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB2Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities.v[(i / 2) & 7], 1);
        }
        HuPrcVSleep();
    }

    alpha = 0xFF;
    speed = 0.0f;
    while (1) {
        VecTbl8 velocities2 = mb2ev_SparkleDir;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB2Ev_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities2.v[(i / 2) & 7], 1);
        }

        if (alpha > 0) {
            Hu3DModelTPLvlSet(starModel->omObj1->model[0], alpha & 0xFF);
            alpha -= 12;
        } else {
            MBModelDispOff(starModel);
            MBModelDispFlagOn(lamp);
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
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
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

        space = MBMasuGet(mb2ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]]);
        nextSpace = MBMasuGet(mb2ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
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
                   MBVecTurnCreate(&lamp->rot,
                                              &direction,
                                              &lamp->rot, 0x10));
    i = 0;
    HuPrcChildWait();
    dialogProcess = MBModelFloatCreate(lamp, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(lamp, -1, 0);
    HuPrcSleep(20);

    wipeStarted = 1;
    for (j = 0; j < 8; j++) {
        if (mb2_MillenniumStarEffProc[j] != NULL) {
            omDelPrcObj(mb2_MillenniumStarEffProc[j]);
            mb2_MillenniumStarEffProc[j] = NULL;
        }
    }

    targetStar = mb2_MillenniumStarModel[system->star_spawn_indices[system->current_star_spawn]];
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
            if (MBDiceTypeGet(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            wipeStarted = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(dialogProcess);
            func_800EDA58_shared_board();
            MBHelpBoardKill();
            func_800FF7F0_shared_board(2);
            func_800FCA14_shared_board();
            omAllResume();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(-1);
}

// Skeleton Key thrown away from the item menu: may be kept or dropped.
void MB2Ev_ItemKeyManUse(void) {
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
    spriteCount = HuSprResRead(sprite);
    DataClose(sprite);
    HuSprResSet(group, 0, spriteCount, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x9000);
    HuSprAnmSet(mbItemCursorGrpId, 0, 1, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB2Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb2ev_ItemUsePos[system->current_player_index].x,
                                     mb2ev_ItemUsePos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    HuSprAnmSet(mbItemCursorGrpId, 0, 0, 0);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    for (i = 1; i < 10; i++) {
        HuSprAlphaSet(mbItemCursorGrpId, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    HuSprAlphaSet(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    GwPlayer[player].itemNo[MBItemSelNoGet()] = -1;
    MBStatusItemTPLvlSet(player, MBItemSelNoGet(), 0);
    MBStatusItemSprPosGet(player, MBItemSelNoGet(), &position[0], &position[1]);
    HuSprPosSet(group, 0, position[0], position[1]);
    HuSprAttrReset(group, 0, 0x8000);
    MBItemRemoveEmpty(player);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
retry:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    result = MB2Ev_ChoiceGet((s32)&mb2ev_KeyDropComTree, 0);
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
            MB2_MapScrollCancel();
            D_800CB99C_main = 1;
            omAllPause();
            HuSprAttrReset(group, 0, 0x8000);
            goto retry;
    }
    MBDlgWinClose();
    MBDlgWinKill();
    if (result == 0) {
        HuPrcSleep(10);
        for (i = 1; i < 0x40; i++) {
            HuSprAlphaSet(group, 0, (u16)(255.0f - (f32)i * 3.984f));
            HuPrcVSleep();
        }
        HuSprAlphaSet(group, 0, 0);
    }
    HuSprGrpKill(group);
    HuSprKill(spriteCount);
}

// Process: one puff of spray.
void MB2Ev_BooRepellentPuff(void) {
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
    HuSprResSet(setupGroup, 0, mb2ev_BooRepellentPuffSpr, 0);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    MBStatusItemPosGet(mb2ev_BooRepellentPlayer, 0, &xPos, &yPos);

    xPos = (s32)((mb2ev_TeresaSprDir[mb2ev_BooRepellentPlayer].x * 16.0f) +
                 mb2ev_TeresaSprPos[mb2ev_BooRepellentPlayer].x);
    yPos = (s32)((mb2ev_TeresaSprDir[mb2ev_BooRepellentPlayer].y * 16.0f) +
                 mb2ev_TeresaSprPos[mb2ev_BooRepellentPlayer].y);
    HuSprPosSet(
        setupGroup, 0, (f32)xPos + mb2ev_BooRepellentPuffOfs[playerIndex].x,
        (f32)yPos + mb2ev_BooRepellentPuffOfs[playerIndex].y);
    HuSprColorSet(group, 0, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(group, 0, 0xFF);

    scale = 0.0f;
    alpha = 0xFF;
    while (alpha >= 0) {
        HuSprScaleSet(group, 0, scale, scale);
        HuSprAlphaSet(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 10;
        scale += 0.1f;
    }

    HuSprAlphaSet(group, 0, 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Process: uses up Boo Repellent and drives Boo away.
void MB2Ev_BooRepellent(void) {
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
    booSpr = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301BA);
    charmSpr = HuSprResRead(file);
    DataClose(file);
    file = DataRead(0x1301B9);
    mb2ev_BooRepellentPuffSpr = HuSprResRead(file);
    DataClose(file);

    grpId = HuSprGrpCreate(2, 2);
    HuSprAnmModeSet(grpId, 0, 1);
    HuSprResSet(grpId, 0, booSpr, 0xC);
    HuSprPriSet(grpId, 0, 9);
    HuSprAttrSet(grpId, 0, 0x1000);
    HuSprParentSet(grpId, 0, -1);
    HuSprResSet(grpId, 1, charmSpr, 0);
    HuSprPriSet(grpId, 1, 9);
    HuSprAttrSet(grpId, 1, 0x9000);
    HuSprColorSet(grpId, 1, 0xFF, 0xFF, 0xFF);
    HuSprAlphaSet(grpId, 1, 0xFF);
    HuSprScaleSet(grpId, 1, 2.0f, 2.0f);
    HuSprParentSet(grpId, 1, 0);

    if (playerNo & 1) {
        x = 0xC8;
        HuSprAttrSet(grpId, 0, 1);
        HuSprAttrSet(grpId, 1, 1);
        HuSprPosSet(grpId, 1, 0x14, -5);
    } else {
        x = 0x78;
        HuSprPosSet(grpId, 1, -0x14, -5);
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
        HuSprPosSet(grpId, 0, x, y);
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
    mb2ev_BooRepellentPlayer = playerNo;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            proc = omAddPrcObj(MB2Ev_BooRepellentPuff, 0x4002, 0, 0);
            proc->user_data = (void *)i;
            HuPrcSleep(2);
        }
        HuPrcSleep(5);
    }

    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    HuAudFXStop(sfx);
    HuSprAlphaSet(grpId, 1, 0);

    for (alpha = 0xFF; alpha >= 0; alpha -= 30) {
        HuSprAlphaSet(grpId, 0, alpha);
        HuPrcVSleep();
    }

    HuSprAlphaSet(grpId, 0, 0);
    HuSprGrpKill(grpId);
    HuSprKill(mb2ev_BooRepellentPuffSpr);
    HuSprKill(charmSpr);
    HuSprKill(booSpr);
    omDelPrcObj(NULL);
}

// Fades out an item that has no use from the menu.
void MB2Ev_ItemNullUse(void) {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process: one coin flying from the card.
void MB2Ev_KoopaKardCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb2ev_KoopaKardCoinModel);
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
        HuMtxRotYF(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Start a flying coin for Koopa Kard.
void MB2Ev_KoopaKardCoinCreate(void *card) {
    Process *process = omAddPrcObj(MB2Ev_KoopaKardCoin, 0x1000, 0, 0);

    process->user_data = card;
}

// Process: spins the card, then shrinks it and uses the item up.
void MB2Ev_KoopaKardSpin(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *system = &GwSystem;

    while (1) {
        mb2ev_KoopaKardModel->rot.x = -sindf(angle);
        mb2ev_KoopaKardModel->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }

        if (*done != 0) {
            mb2ev_KoopaKardModel->scale.x =
                mb2ev_KoopaKardModel->scale.y =
                    mb2ev_KoopaKardModel->scale.z = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    mb2ev_KoopaKardModel->scale.x =
        mb2ev_KoopaKardModel->scale.y =
            mb2ev_KoopaKardModel->scale.z = 0.0f;
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_KOOPA_KARD)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBModelKill(mb2ev_KoopaKardModel);
    omDelPrcObj(NULL);
}

// Koopa Kard: the current player takes all the bank's coins.
void MB2Ev_KoopaKard(void) {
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
    spriteId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbItemCursorGrpId, 0, spriteId, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 10);
    HuSprAnmModeSet(mbItemCursorGrpId, 0, 1);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    MBStatusItemPosGet(-1, 0, &positionX, &positionY);
    HuSprPosSet(mbItemCursorGrpId, 0, positionX, positionY);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    MBItemSelNoSet(MBItemFind(-1, 0xF));
    MB2Ev_ItemUseStart();

    mb2ev_KoopaKardModel = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb2ev_KoopaKardModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    mb2ev_KoopaKardModel->velocity.x = 100.0f;
    while (30.0f < mb2ev_KoopaKardModel->velocity.x) {
        mb2ev_KoopaKardModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB2Ev_KoopaKardSpin, 0x4002, 0, 0)->user_data = &flag;
    process = MBPlayerVibrateObjCreate(-1, 4, 5);

    bankCoins = GwSystem.bank_coins;
    coinStep = (f32)bankCoins / 30.0f;
    coinProgress = 0.0f;
    mb2ev_KoopaKardCoinModel = MBModelCreate(0x19, NULL);
    MBModelTempAllocFree(mb2ev_KoopaKardCoinModel);
    MBModelDispOff(mb2ev_KoopaKardCoinModel);
    if (bankCoins != 0) {
        while (bankCoins != 0) {
            coinProgress += coinStep;
            coinCount = 0;
            while (coinProgress >= 1.0f) {
                coinProgress -= 1.0f;
                coinCount++;
            }
            if (coinCount != 0) {
                MB2Ev_KoopaKardCoinCreate(mb2ev_KoopaKardModel);
                if (bankCoins - coinCount < 0) {
                    coinCount = bankCoins;
                }
                bankCoins -= coinCount;
                MBPlayerCoinAdd(system->current_player_index, coinCount);
                HuAudFXPlay(0x106);
                GwSystem.bank_coins -= coinCount;
                MB2_BankCoinUpdate();
                HuPrcSleep(5);
            }
        }
    }

    MBPlayerVibrateObjKill(process);
    flag = 1;
    HuPrcSleep(20);
    MBModelKill(mb2ev_KoopaKardCoinModel);
    MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    CharFXPlayPlayer(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Menu choosing another player for an item.
s32 MB2Ev_ItemTargetChoiceGet(u8 *enabled, s32 barter) {
    s32 delay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)buttons = *(Unk4Bytes *)mb2ev_ChoicePadBit;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                delay = 1; // Required for matching register allocation.
                if (barter != 0) {
                    delay = mb2_ComBarterTarget + 1;
                } else {
                    delay = mb2_ComPlunderTarget + 1;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                HuWinPadMaskSet(mbDlgWinId, buttons[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (delay != 0) {
        HuWinAttrChange(mbDlgWinId, 2, 2);
        for (j = 0; delay != 0; j++) {
            if (--delay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x8000;
            }
            if (j == 0) {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3],
                                   MBWinComWaitGet());
            } else {
                HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            HuWinChoiceDisable(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = HuWinChoiceWait(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Process: fades out a player's item icons.
void MB2Ev_ItemStatusFadeOut(void) {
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
void MB2Ev_ItemStatusFadeIn(void) {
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
void MB2Ev_ItemExchangeBox(void) {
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

    MB2Ev_ItemUseStart();
    box = MBModelCreate(0x20, NULL);
    Hu3DModelObjAllAttrChange(box->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(box->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(box->omObj1->model[0]);
    Hu3DModelDynamicFree(box->omObj1->model[0]);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(box->omObj1->model[0], 2, 1);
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
    targetPlayer = MB2Ev_ItemTargetChoiceGet(choices, 1);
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
        Hu3DMotionAttrChange(box->omObj1->model[0], 1, 0);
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
                    MB2Ev_ItemSlotMove(system->current_player_index, itemSlot, 10, &position.x, 0);
                    HuPrcSleep(2);
                }
            }
        }
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 4);
        while (HmfModelData[box->omObj1->model[0]].unk40 != 0.0f) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x150);
        HuPrcSleep(20);
        process = omAddPrcObj(MB2Ev_ItemStatusFadeOut, 0x4800, 0, 0);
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
        Hu3DMotionAttrChange(box->omObj1->model[0], 4, 0);
        HuPrcSleep(20);
        process = omAddPrcObj(MB2Ev_ItemStatusFadeIn, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB2Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB2Ev_ItemSlotMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB2Ev_ItemSlotMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB2Ev_ItemSlotMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB2Ev_ItemSlotMove(targetPlayer, 2, 7, &target.x, 2);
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
        Hu3DModelExplodeSet(box->omObj1->model[0], finalScale, finalScale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(box);

    if (noAnimation) {
        CharFXPlayPlayer(0x286, system->current_player_index);
        MBPlayerMotionSet(-1, 3, 0);
        HuPrcSleep(70);
    } else {
        CharFXPlayPlayer(0x274, system->current_player_index);
        MBPlayerMotionSet(-1, 5, 0);
        HuPrcSleep(50);
    }
    MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
    MBDlgWinInsertCreate(-1, noAnimation ? 0x3A2E : 0x3A2D,
                         mbCharNameMesTbl[GwPlayer[system->current_player_index].chr],
                         mbCharNameMesTbl[GwPlayer[targetPlayer].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
}

// Process: plays a short model animation above the Lucky Charm.
void MB2Ev_GameGuyPoof(void) {
    ModelAnimWork *data = HuPrcCurrentGet()->user_data;
    Object *obj1 = data->obj1;
    Object *obj2 = data->obj2;

    MBMotionSet(obj1, -1, data->motionNo);
    HuVecCopy3F(&obj1->coords, &obj2->coords);
    obj1->coords.y += obj2->velocity.x - 10.0f;
    MBModelDispFlagOn(obj1);
    while (MBMotionCheck(obj1) == 0 && data->stopF == 0) {
        HuPrcVSleep();
    }
    MBModelKill(obj1);
    omDelPrcObj(0);
}

// Process: flies the Lucky Charm to the chosen player.
void MB2Ev_LuckyCharmMove(void) {
    s32 *processFlag = HuPrcCurrentGet()->user_data;
    Object *luckyCharmModel = mb2ev_LuckyCharmModel;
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
    effect = HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuParticleEmitterParamSet(effect, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(effect, 10.0f);
    Hu3DModelCameraSet(effect, 1);
    HuAudFXPlay(0x24C);

    angle = 0.0f;
    angleStep = 2.0f;
    while (angleStep < 80.0f) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        angleStep += 1.0f;
        if (angleStep > 80.0f) {
            angleStep = 80.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14A);
    while (luckyCharmModel->velocity.x < 110.0f) {
        luckyCharmModel->velocity.x += 7.0f;
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    *processFlag = 0;
    while (*processFlag == 0) {
        if (mb2ev_GameGuyTarget != -1) {
            HuVecCopy3F(&luckyCharmModel->coords,
                        &MBPlayerGet(mb2ev_GameGuyTarget)->player_obj->coords);
            HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                               luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14B);
    fallSpeed = 3.0f;
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= fallSpeed;
        if (fallSpeed > 1.0f) {
            fallSpeed -= 0.2f;
        }
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        luckyCharmModel->rot.x = -sindf(angle);
        luckyCharmModel->rot.z = cosdf(angle);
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
        HuParticleEmitterPosSet(effect, luckyCharmModel->coords.x,
                           luckyCharmModel->coords.y + luckyCharmModel->velocity.x, luckyCharmModel->coords.z);
        HuPrcVSleep();
    }

    HuParticleEmitterKill(effect);
    process = omAddPrcObj(MB2Ev_GameGuyPoof, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x20);
    process->user_data = work;
    work->obj1 = model;
    work->obj2 = luckyCharmModel;
    work->motionNo = 0;
    work->stopF = 0;
    HuPrcSleep(3);
    *processFlag = 0;
    HuAudFXPlay(0x24D);

    i = 0;
    scale = 0.1f;
    for (; i < 20; i++) {
        scale += 0.044999998f;
        Hu3DModelExplodeSet(luckyCharmModel->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(luckyCharmModel);
    omDelPrcObj(NULL);
}

// Lucky Charm: Game Guy makes the chosen player stake all their coins on a luck minigame.
void MB2Ev_ItemGambleCoin(void) {
    Object *gameGuyModel;
    Object *luckyCharmModel;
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
    MB2Ev_ItemUseStart();
    itemSlot = MBItemFind(-1, 0x11);
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    gameGuyModel = MBModelCreate(0x3E, 0);
    Hu3DModelScaleSet(gameGuyModel->omObj1->model[0], 0, 0, 0);
    MBModelTempAllocFree(gameGuyModel);
    gameGuyModel->velocity.x = 30.0f;
    MBModelDispOff(gameGuyModel);

    luckyCharmModel = MBModelCreate(0x43, 0);
    mb2ev_LuckyCharmModel = luckyCharmModel;
    Hu3DModelObjAllAttrChange(luckyCharmModel->omObj1->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(luckyCharmModel->omObj1->model[0]);
    Hu3DModelVtxBufferCopy(luckyCharmModel->omObj1->model[0]);
    Hu3DModelDynamicFree(luckyCharmModel->omObj1->model[0]);
    HuVecCopy3F(&luckyCharmModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(luckyCharmModel->omObj1->model[0], 2, 1);
    luckyCharmModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (luckyCharmModel->velocity.x > 30.0f) {
        luckyCharmModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

selectPlayer:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB2Ev_ChoiceGet(0, 0);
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
    MB2_MapScrollCancel();
    D_800CB99C_main = 1;
    omAllPause();
    goto selectPlayer;

validChoice:
    locals.processFlag = 1;
    process = omAddPrcObj(MB2Ev_LuckyCharmMove, 0x4002, 0, 0);
    process->user_data = &locals.processFlag;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    if (choice != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb2ev_GameGuyTarget = choice;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(choice)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(choice)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(10);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(30);
        mb2ev_GameGuyTarget = choice;
    }

    locals.processFlag = 1;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(choice)->player_obj;
    process = MBModelFloatCreate(gameGuyModel, 5.0f, 2.0f);
    HuVecCopy3F(&gameGuyModel->coords, &playerObj->coords);
    MBModelDispFlagOn(gameGuyModel);
    gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z = 0.0f;
    while (gameGuyModel->scale.x < 1.0f) {
        gameGuyModel->scale.x = gameGuyModel->scale.y = gameGuyModel->scale.z += 0.2f;
        HuPrcVSleep();
    }

    MBPlayerVibrate(choice, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[choice].coin != 0) {
        MB2Ev_MesWinShow(10, 0x2F00, -1, choice);
        GwPlayer[choice].gameCoin = GwPlayer[choice].coin;
        MBCoinChangeCreate(choice, -GwPlayer[choice].coin);
        MBCoinTakeCreate(choice, -GwPlayer[choice].coin);
        HuPrcSleep(30);
        MB2Ev_MesWinShow(10, 0x2F02, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x >= 10.0f) {
            gameGuyModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        while (gameGuyModel->velocity.x < 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB2Ev_MesWinShow(10, 0x2F01, -1, choice);
        omDelPrcObj(process);
        while (gameGuyModel->velocity.x <= 100.0f) {
            gameGuyModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(gameGuyModel);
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
        MBModelKill(gameGuyModel);
        MBModelJumpSet(playerObj, 0, 0);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        randomValue = MBRand(100.0f) + 1;
        for (rewardIndex = 0; rewardIndex < 7; rewardIndex++) {
            if (randomValue <= mb2ev_GameGuyReward[rewardIndex].threshold) {
                break;
            }
        }
        if (mb2ev_GameGuyReward[rewardIndex].multiplier != 0) {
            rewardAmount = GwPlayer[choice].gameCoin * mb2ev_GameGuyReward[rewardIndex].multiplier;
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

    if (MBDiceTypeGet(system->current_player_index) == 3) {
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
        if (randomValue < mb2ev_GameGuyGameOdds[rewardIndex]) {
            break;
        }
    }
    if (rewardIndex == 3) {
        rewardIndex = 2;
    }
    system->minigame_index = mb2ev_GameGuyGameTbl[rewardIndex];
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FC998_shared_board();
    omAllResume();
    func_800FF7F0_shared_board(2);
    HuPrcSleep(-1);
}

// Moves a sprite to a point over some frames.
void MB2Ev_After5ItemMove(s32 sprGrp, s32 frames, f32 *target) {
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
        HuSprPosSet(sprGrp, 0, curX, curY);
        HuPrcVSleep();
        frames--;
    }
    HuSprPosSet(sprGrp, 0, target[0], target[1]);
}

// Process: fades in one of the number sprites.
void MB2Ev_After5LineShow(void) {
    s32 idx;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    divisor = 10;

    switch (idx) {
        case 0:
            HuSprPosSet(mb2ev_After5GrpId[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            HuSprPosSet(mb2ev_After5GrpId[idx], 0, 0x7A, 0x39);
            break;
        default:
            HuSprPosSet(mb2ev_After5GrpId[idx], 0, 0xA0, 0x98);
            divisor = 30;
            break;
    }

    HuSprAttrReset(mb2ev_After5GrpId[idx], 0, 0x8000U);
    for (i = 0; i < 255; i += 255 / divisor) {
        HuSprAlphaSet(mb2ev_After5GrpId[idx], 0, i & 0xFFFF);
        HuPrcVSleep();
    }

    HuSprAlphaSet(mb2ev_After5GrpId[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Changes the color of the last number.
void MB2Ev_After5NumFade(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i;
    s32 j;

    for (i = 0; i <= 0; i++) {
        color.r = mb2ev_After5Color[i].r;
        color.g = mb2ev_After5Color[i].g;
        color.b = mb2ev_After5Color[i].b;

        step.r = (mb2ev_After5Color[i + 1].r - color.r) / 30;
        step.g = (mb2ev_After5Color[i + 1].g - color.g) / 30;
        step.b = (mb2ev_After5Color[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            HuSprColorSet(mb2ev_After5GrpId[3], 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        HuSprColorSet(mb2ev_After5GrpId[3], 0, mb2ev_After5Color[i + 1].r, mb2ev_After5Color[i + 1].g, mb2ev_After5Color[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Process: the growing, spinning effect.
void MB2Ev_After5Effect(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    Object *model;
    f32 scale;
    f32 angle;
    f32 wait_angle_step;

    HuAudFXPlay(0x143);
    model = mb2ev_After5Model;
    MBModelDispFlagOn(model);

    angle = 0.0f;
    for (scale = 1.0f; scale < 18.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 1) {
        wait_angle_step = 20.0f;
        while (*state != 1) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += wait_angle_step;
            HuPrcVSleep();
        }
    }

    for (; scale < 40.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 2) {
        scale = 20.0f;
        while (*state != 2) {
            HuMtxRotZF(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += scale;
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    omDelPrcObj(0);
}

// Wacky Watch: makes it the last 5 turns.
void MB2Ev_ItemAfter5(void) {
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
    s32 pastPoint;
    void *data;
    Object *model;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 showF;
    s16 grp;

    itemGrp = HuSprGrpCreate(1, 0);
    data = DataRead(D_8010197C_shared_board[18]);
    itemSprId = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(itemGrp, 0, itemSprId, 0);
    HuSprPriSet(itemGrp, 0, 0x4776U);
    HuSprAttrSet(itemGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb2ev_After5GrpId[i] = HuSprGrpCreate(1, 0);
        data = DataRead((i + 0x1BB) | 0x130000);
        sprIds[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(mb2ev_After5GrpId[i], 0, sprIds[i], 0);
        HuSprPriSet(mb2ev_After5GrpId[i], 0, 0x4780U);
        HuSprAttrSet(mb2ev_After5GrpId[i], 0, 0x980CU);
        HuSprAlphaSet(mb2ev_After5GrpId[i], 0, 0U);
        HuSprColorSet(mb2ev_After5GrpId[i], 0, 0xFF, 0xFF, 0);
    }
    model = MBModelCreate(0x46, NULL);
    mb2ev_After5Model = model;
    Hu3DModelAttrChange(model->omObj1->model[0], 0x180, 0);
    Hu3DModelTaskModeSet(model->omObj1->model[0], 0x1800);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    grp = itemGrp;
    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&model->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(model);
    MBModelDispOff(model);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    HuSprPosSet(grp, 0, iconX, iconY);
    target[0] = 160.0f;
    target[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB2Ev_After5ItemMove(itemGrp, 0x1E, target);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    target[0] = 203.0f;
    target[1] = 44.0f;
    MB2Ev_After5ItemMove(itemGrp, 0xA, target);
    process = omAddPrcObj(MB2Ev_After5LineShow, 0x4002U, 0, 0);
    process->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB2Ev_After5ItemMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    process = omAddPrcObj(MB2Ev_After5LineShow, 0x4002U, 0, 0);
    process->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), process);
    target[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB2Ev_After5ItemMove(itemGrp, 0xA, target);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet(grp, 0, &startX, &startY);
    for (angle = 0.0f, lastShown = 0; angle < 90.0f; angle += 3.6f) {
        HuSprPosSet(itemGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            pastPoint = 0;
        } else {
            pastPoint = 1;
        }
        showF = pastPoint != 0;
        if (showF && lastShown == 0) {
            lastShown = 1;
            process = omAddPrcObj(MB2Ev_After5LineShow, 0x4002U, 0, 0);
            process->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), process);
        }
        HuPrcVSleep();
    }

    x = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    HuSprPosSet(itemGrp, 0, x, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        HuSprAlphaSet(itemGrp, 0, j);
    }

    HuSprGrpKill(itemGrp);
    HuSprKill(itemSprId);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb2ev_After5GrpId[i], 0, 0x8000);
    }

    HuSprAttrReset(mb2ev_After5GrpId[3], 0, 0x8000U);
    HuSprAlphaSet(mb2ev_After5GrpId[3], 0, 0xFFU);
    HuSprPosSet(mb2ev_After5GrpId[3], 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB2Ev_After5NumFade, 0x4002U, 0, 0));
    effectState = 0;
    omAddPrcObj(MB2Ev_After5Effect, 0x4002U, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vibrate = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scaleX = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb2ev_After5GrpId[3], 0, scaleX, (sindf(i) / 3.0f) + 1.0f);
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
        HuSprScaleSet(mb2ev_After5GrpId[3], 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb2ev_After5GrpId[i]);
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
void MB2Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **treeTbl) {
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
    s16 *choiceTbl;
    DecisionTreeNonLeafNode **tree;

    link = links[0];
    tree = trees;
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB2_BranchHelpStart();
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

    choiceTbl = masu[row];
    link += row * 2;
    win = MBArrowSelSpacesCreate(GwSystem.current_player_index, choiceTbl);
    MBArrowSelStart(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(tree[row]);
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(win, -2);
        }
        MBArrowSelMesgSend(win, -4);
    }

    sel = MBArrowSelWait(win);
    MBArrowSelKill(win);
    MB2_BranchHelpEnd();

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
void MB2Ev_StatusMarkKill(s32 playerIndex) {
    if (mb2ev_StatusMarkObj[playerIndex] != NULL) {
        omDelObj(mb2ev_StatusMarkObj[playerIndex]);
        mb2ev_StatusMarkObj[playerIndex] = NULL;
    }
    if (mb2ev_StatusMarkModel[playerIndex] != NULL) {
        MBModelKill(mb2ev_StatusMarkModel[playerIndex]);
        mb2ev_StatusMarkModel[playerIndex] = NULL;
    }
}

// Delete the status marks of all players.
void MB2Ev_StatusMarkObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb2ev_StatusMarkObj[i] != NULL) {
            omDelObj(mb2ev_StatusMarkObj[i]);
            mb2ev_StatusMarkObj[i] = NULL;
        }
    }
}

// Keeps the model circling its player.
void MB2Ev_StatusMarkMain(omObjData *obj) {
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
    model = mb2ev_StatusMarkModel[playerNo];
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
        MBModelDispFlagOn(model);
    } else {
        MBModelDispOff(model);
    }
}

// Creates or re-shows a player's mushroom icon of the given type.
void MB2Ev_StatusMarkModelCreate(s32 playerNo, s32 type) {
    GW_PLAYER *player;
    Object *obj;
    s32 modelId;

    player = MBPlayerGet(playerNo);

    if (mb2ev_StatusMarkModel[playerNo] == NULL) {
        switch (type) {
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
        mb2ev_StatusMarkModel[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        MBModelDispFlagOn(mb2ev_StatusMarkModel[playerNo]);
    }
}

// Starts the circling movement for a player's icon.
void MB2Ev_StatusMarkObjCreate(u32 playerIndex) {
    omObjData *obj = omAddObj(0x3FFF, 0, 0, -1, MB2Ev_StatusMarkMain);

    mb2ev_StatusMarkObj[playerIndex] = obj;
    obj->work[0] = playerIndex;
    mb2ev_StatusMarkObj[playerIndex]->work[1] = 0;
    mb2ev_StatusMarkObj[playerIndex]->work[2] = 0;
    mb2ev_StatusMarkObj[playerIndex]->rot.x = MBRand(360.0f);
    mb2ev_StatusMarkObj[playerIndex]->trans.x = 0.0f;
}

// Recreates the models from each player's status bits.
void MB2Ev_StatusMarkCreateAll(void) {
    s32 markType;
    s32 i;

    for (i = 0; i < 4; i++) {
        mb2ev_StatusMarkObj[i] = 0;
        mb2ev_StatusMarkModel[i] = 0;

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
            MB2Ev_StatusMarkModelCreate(i, markType);
            MB2Ev_StatusMarkObjCreate(i);
        }
    }

    func_800F8D54_shared_board(&MB2Ev_StatusMarkObjKillAll);
}

// Start of turn: announces and clears a Poison Mushroom.
void MB2Ev_NKinokoTurnStart(void) {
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
            if (mb2ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb2ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB2Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 8) {
            if (mb2ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb2ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB2Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xD5;
    }
}

void MBDiceBlockKill(s32);
void MBDiceBlockCreate(s32);

// Item hook 0xC: removes the status with bit 8.
void MB2Ev_ItemKoopaNKinoko(void) {
    GW_SYSTEM *sys = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 8) {
        MBDiceBlockKill(sys->current_player_index);
        GWBoardFlagSet(0x10);
        GwSystem.slow_dice_flags &= ~(1 << sys->current_player_index);
        MBDlgWinExec(-1, 0x4219);
        if (mb2ev_StatusMarkModel[sys->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb2ev_StatusMarkModel[sys->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB2Ev_StatusMarkKill(sys->current_player_index);
        player->rev &= ~0x28;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(sys->current_player_index);
        HuPrcSleep(15);
    }
}

// Process: stops a rumble after 60 frames.
void MB2Ev_VibrateStopProc() {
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
void MB2Ev_ItemNKinoko(void) {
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
    choice = MB2Ev_ChoiceGet(2, mb2_ComNKinokoTarget);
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

    MB2Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 2;
    MB2Ev_StatusMarkModelCreate(targetPlayer, 0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    MB2Ev_StatusMarkObjCreate(targetPlayer);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    omAddPrcObj(MB2Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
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
            HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, 0.0f, 0.0f, 0.0f);
        MB2Ev_StatusMarkKill(loc->current_player_index);
        MBDiceBlockKill(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// Start of turn: announces and clears a Reverse Mushroom.
void MB2Ev_RKinokoTurnStart(void) {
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
            if (mb2ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb2ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB2Ev_StatusMarkKill(loc->current_player_index);
        }
        if (player->rev & 0x10) {
            if (mb2ev_StatusMarkModel[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb2ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB2Ev_StatusMarkKill(loc->current_player_index);
        }
        player->rev &= 0xAB;
    }
}

// Item hook 0xD: removes the status with bit 0x10.
void MB2Ev_ItemKoopaRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x10) {
        MBDiceBlockKill(loc->current_player_index);
        MBDlgWinExec(-1, 0x421C);
        if (mb2ev_StatusMarkModel[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb2ev_StatusMarkModel[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB2Ev_StatusMarkKill(loc->current_player_index);
        player->rev &= 0xAF;
        MBPlayerVibrate(-1, 2);
        MBDiceBlockCreate(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Reverse Mushroom used on a chosen player.
void MB2Ev_ItemRKinoko(void) {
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
    choice = MB2Ev_ChoiceGet(2, mb2_ComRKinokoTarget);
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

    MB2Ev_StatusMarkKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(targetPlayer, 3);
    MB2Ev_StatusMarkModelCreate(targetPlayer, 1);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb2ev_StatusMarkModel[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    MB2Ev_StatusMarkObjCreate(targetPlayer);
    omAddPrcObj(MB2Ev_VibrateStopProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (((previousPlayer == targetPlayer) && (MBDiceTypeGet(previousPlayer) == 3)) ||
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
        MB2Ev_RKinokoTurnStart();
    }
}

// Plunder Chest: takes a random item from another player.
void MB2Ev_ItemRobBox(void) {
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

    MB2Ev_ItemUseStart();
    chest = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(chest->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&chest->coords, &MBPlayerGet(-1)->player_obj->coords);
    Hu3DMotionAttrChange(chest->omObj1->model[0], 2, 1);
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
    Hu3DMotionAttrChange(chest->omObj1->model[0], 1, 0);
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
    targetPlayer = MB2Ev_ItemTargetChoiceGet(choices, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[targetPlayer].itemNo[0] == -1) {
        MBPlayerMotionSet(-1, 3, 0);
        CharFXPlayPlayer(0x286, system->current_player_index);
        HuPrcSleep(60);
        func_800E2260_shared_board(targetPlayer, playerNames[0]);
        MBWinInsertOpen(0x3A0F, playerNames[0], 0, 0, 0, 0);
        MBWinWaitForPlayer(system->current_player_index);
        MBWinCloseKill();
        MBPlayerMotionShiftSet(-1, -1, 0, 10, 2);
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
                       mb2ev_RobItemStartPos[system->current_player_index].x,
                       mb2ev_RobItemStartPos[system->current_player_index].y);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(targetPlayer, itemSlot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB2Ev_ItemMoveCreate(-1,
                                     mb2ev_RobItemStartPos[system->current_player_index].x,
                                     mb2ev_RobItemStartPos[system->current_player_index].y,
                                     mb2ev_RobItemEndPos[system->current_player_index].x,
                                     mb2ev_RobItemEndPos[system->current_player_index].y, 5));
    HuPrcChildWait();
    CharFXPlayPlayer(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(50);
    MBPlayerMotionShiftSet(system->current_player_index, -1, 0, 10, 2);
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
    MB2Ev_ItemToStatus();
}

// The player picks one of the 4 answers not used yet. Returns 0 to 3.
s32 MB2Ev_CrossGuess(void) {
    s32 playerNo = (s16)MBPlayerTurnGet();
    s32 files[5] = { 0x1301E1, 0x1301E2, 0x1301E3, 0x1301E4, 0x1301E5 };
    Vec2f pos[5] = {
        { 160.0f, 120.0f },
        { -68.0f, -8.0f },
        { -23.0f, -8.0f },
        { 23.0f, -8.0f },
        { 68.0f, -8.0f },
    };
    UnkBoard8 *window;
    UnkBoard8 *cursor;
    Unk3 *helpA;
    Unk3 *helpB;
    void *data;
    s32 timer;
    s32 sel;
    s32 old;
    s32 i;

    window = MBSprSetCreate(5, 2);
    for (i = 0; i < 5; i++) {
        data = DataRead(files[i]);
        window->model[i] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(window->spriteGroup, i, window->model[i], 0);
        HuSprAttrReset(window->spriteGroup, i, 0xFFFF);
        HuSprAttrSet(window->spriteGroup, i, 0);
        HuSprPriSet(window->spriteGroup, i, 0x1000);
        HuSprPosSet(window->spriteGroup, i, pos[i].x, pos[i].y);
    }
    for (i = 1; i < 5; i++) {
        if ((GwSystem.boardData.halfWordBytes[0] >> (i - 1)) & 1) {
            HuSprAttrSet(window->spriteGroup, i, 0x8000);
        }
    }
    cursor = MBSprSetCreate(1, 2);
    data = DataRead(0x1301E6);
    cursor->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(cursor->spriteGroup, 0, cursor->model[0], 0);
    HuSprAttrReset(cursor->spriteGroup, 0, 0xFFFF);
    HuSprAttrSet(cursor->spriteGroup, 0, 0);
    HuSprPriSet(cursor->spriteGroup, 0, 0xFFF);
    for (i = 0; i < 4; i++) {
        if (!((GwSystem.boardData.halfWordBytes[0] >> i) & 1)) {
            break;
        }
    }
    sel = i;
    HuSprPosSet(cursor->spriteGroup, 0, pos[0].x + pos[sel + 1].x, pos[0].y + pos[sel + 1].y - 36.0f);
    helpA = MBHelpWinCreate(0, 0xB4, 1);
    helpB = MBHelpWinCreate(1, 0xC2, 1);
    timer = 10;
    while (1) {
        old = sel;
        HuPrcVSleep();
        if (MBPlayerComCheck(-1) != 0) {
            timer--;
            if (timer == 0) {
                HuAudFXPlay(0x18E);
                break;
            }
            if (timer % 3 != 0) {
                continue;
            }
            if (MBRand(5.0f) == 0) {
                goto left;
            }
            if (MBRand(5.0f) == 0) {
                goto right;
            }
            continue;
        }
        if (D_800C9520_main[GwPlayer[playerNo].pad] & 0x8000) {
            HuAudFXPlay(0x18E);
            break;
        }
        if (D_800C9520_main[GwPlayer[playerNo].pad] & 0x200) {
        left:
            do {
                sel--;
                if (sel < 0) {
                    sel = 3;
                }
            } while ((GwSystem.boardData.halfWordBytes[0] >> sel) & 1);
        }
        if (D_800C9520_main[GwPlayer[playerNo].pad] & 0x100) {
        right:
            do {
                sel++;
                if (sel >= 4) {
                    sel = 0;
                }
            } while ((GwSystem.boardData.halfWordBytes[0] >> sel) & 1);
        }
        if (old != sel) {
            HuSprPosSet(cursor->spriteGroup, 0, pos[0].x + pos[sel + 1].x, pos[0].y + pos[sel + 1].y - 36.0f);
        }
    }
    GwSystem.boardData.halfWordBytes[0] |= 1 << sel;
    MB2_GuessMarkUpdate();
    HuSprPosSet(cursor->spriteGroup, 0, pos[0].x + pos[sel + 1].x, pos[0].y + pos[sel + 1].y - 16.0f);
    HuSprAttrSet(window->spriteGroup, sel + 1, 0x8000);
    HuPrcSleep(20);
    MBHelpWinKill(helpA);
    MBHelpWinKill(helpB);
    MBSprSetKill(window);
    MBSprSetKill(cursor);
    return sel;
}

// Crossing event: a right answer carries the player across. Also handles the junctions there.
void MB2Ev_CrossEvent(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 prevMasu = MBMasuLinkMasuIdGet(player->blink, player->bidx);
    GW_SYSTEM *system = &GwSystem;
    Vec focus;
    Vec dir;
    s16 masuTbl[2] = { 0x82, 0x83 };
    s32 side;
    SpaceData *space;
    SpaceData *destSpace;
    Object *model;
    Object *effect;
    UnkEA790Struct *choice;
    u32 *motion;
    f32 scale;
    s32 result;
    s32 i;
    s32 j;
    s32 k;

    switch (prevMasu) {
        case 0xA:
        case 0x57:
            MB2Ev_BranchMain(mb2ev_CrossBranchMasu, mb2ev_CrossBranchLink, mb2ev_CrossBranchTree);
            side = MBMasuLinkMasuIdGet(player->nlink, player->nidx) != 0x2A;
            MBDiceNumberKill(system->current_player_index);
            MBPlayerMotionSet(-1, -1, 2);
            MBPlayerTurnMasu(-1, 5, 0x77);
            MBDlgWinExec(0x3B, 0x600);
            if (MB2Ev_CrossGuess() == GwSystem.boardData.halfWordBytes[1]) {
                MBPlayerMotionLoad(system->current_player_index, 5, 0x1A);
                MBPlayerMotionLoad(system->current_player_index, 6, 0xF);
                if (GwPlayer[system->current_player_index].itemTurn == 0) {
                    HuPrcVSleep();
                    for (i = 1; i < 8; i++) {
                        for (j = 0; j < mb2ev_CrossMotionFile[0]; j++) {
                            mb2ev_CrossMotionTbl[i][j + 1] = HuCharDataIdGet(i, mb2ev_CrossMotionFile[j + 1]);
                        }
                    }
                    model = MBModelCreate(mb2ev_CrossModelByChar[GwPlayer[system->current_player_index].chr][0],
                                          mb2ev_CrossMotionTbl[GwPlayer[system->current_player_index].chr]);
                    MBModelTempAllocFree(model);
                    model->flags |= 1;
                    MBMotionSet(model, 0, 2);
                    Hu3DMotionSpeedSet(model->omObj1->model[0], 0.5f);
                    MBModelDispOff(model);
                } else {
                    model = player->player_obj;
                }
                space = MBMasuGet(masuTbl[side]);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 20));
                MBPlayerMotionSet(-1, 0, 2);
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 0.5f);
                MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
                HuPrcChildWait();
                HuAudFXPlay(0x18F);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&mb2_CrossCreatureModel->coords, &space->coords, &mb2_CrossCreatureModel->coords, 10));
                HuPrcSleep(2);
                MBVecDirGet(&player->player_obj->coords, &mb2_CrossCreatureModel->coords, &dir);
                MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 5);
                HuPrcSleep(6);
                MBModelDispOff(mb2_CrossCreatureModel);
                HuAudFXPlay(0x190);
                effect = MBModelFileCreate(0xB0013, -1, 10.0f, 0.0f, NULL);
                Hu3DModelTaskModeSet(effect->omObj1->model[0], 0);
                Hu3DModelAttrChange(effect->omObj1->model[0], 0x180, 0);
                Hu3DModelRemakeStatic(effect->omObj1->model[0]);
                Hu3DMotionAttrChange(effect->omObj1->model[0], 2, 0);
                Hu3DMotionSpeedSet(effect->omObj1->model[0], 0.5f);
                HuVecCopy3F(&effect->coords, &player->player_obj->coords);
                space = MBMasuGet(masuTbl[side]);
                destSpace = MBMasuGet(masuTbl[side ^ 1]);
                HuVecCopy3F(&focus, &player->player_obj->coords);
                MBCameraFocusModeSet(4);
                MBCameraFocusVecSet(&focus);
                MBPlayerPosMoveCreate(&focus, &destSpace->coords, &focus, 60);
                MBPlayerVibrate(-1, 4);
                MBVecForwardSet(&player->player_obj->rot);
                MBPlayerMotionSet(GwSystem.current_player_index, 5, 2);
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 0.5f);
                player->player_obj->flags |= 1;
                HuVecSubtract(&dir, &destSpace->coords, &space->coords);
                player->stat |= 4;
                mbItemBtnF = 0;
                CharFXPlayPlayer(0x286, system->current_player_index);
                if (GwPlayer[system->current_player_index].itemTurn == 0) {
                    MBModelDispOff(player->player_obj);
                    HuVecCopy3F(&model->coords, &player->player_obj->coords);
                    HuVecCopy3F(&model->rot, &player->player_obj->rot);
                    MBModelDispOn(model);
                } else {
                    model = player->player_obj;
                }
                for (i = 0; i <= 180; i += 3) {
                    player->player_obj->velocity.x = sindf(i) * 100.0f;
                    model->velocity.x = sindf(i) * 100.0f;
                    if (i < 90) {
                        player->player_obj->coords.z = sindf(i) * 100.0f + space->coords.z + i * dir.z / 90.0f;
                        player->player_obj->coords.x = sindf(i) * 10.0f + space->coords.x + i * dir.x / 90.0f;
                        model->coords.z = sindf(i) * 100.0f + space->coords.z + i * dir.z / 90.0f;
                        model->coords.x = sindf(i) * 10.0f + space->coords.x + i * dir.x / 90.0f;
                    } else {
                        player->player_obj->coords.z = sindf(i) * 100.0f + destSpace->coords.z;
                        player->player_obj->coords.x = sindf(i) * 10.0f + destSpace->coords.x;
                        model->coords.z = sindf(i) * 100.0f + destSpace->coords.z;
                        model->coords.x = sindf(i) * 10.0f + destSpace->coords.x;
                    }
                    if (i < 90) {
                        scale = i / 40.0f + 1.0f;
                    } else {
                        scale = (180 - i) / 40.0f + 1.0f;
                    }
                    if (scale < 1.0f) {
                        scale = 1.0f;
                    }
                    HuVecCopyXYZ(&player->player_obj->scale, scale, scale, scale);
                    HuVecCopyXYZ(&model->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
                if (GwPlayer[system->current_player_index].itemTurn == 0) {
                    MBModelDispOn(player->player_obj);
                    MBModelKill(model);
                }
                mbItemBtnF = 1;
                player->stat &= ~4;
                player->player_obj->flags &= ~1;
                HuVecCopy3F(&player->player_obj->coords, &destSpace->coords);
                player->player_obj->velocity.x = 0.0f;
                MBCameraFocusModeSet(1);
                MBPlayerMotionSet(GwSystem.current_player_index, 4, 2);
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 1.0f);
                HuPrcSleep(20);
                space = MBMasuGet(0x7B);
                HuVecCopy3F(&mb2_CrossCreatureModel->coords, &space->coords);
                MBModelDispOn(mb2_CrossCreatureModel);
                MBModelKill(effect);
                MBDlgResultWinExec(0x601);
                MBPlayerMotionSet(GwSystem.current_player_index, 6, 0);
                MBPlayerMotionWait(GwSystem.current_player_index);
                MBPlayerMotionSet(GwSystem.current_player_index, -1, 2);
                motion = D_80101734_shared_board[0];
                for (i = 6; i != 0; i--) {
                    motion++;
                }
                MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
                motion = D_80101734_shared_board[0];
                for (i = 7; i != 0; i--) {
                    motion++;
                }
                MBPlayerMotionLoad(system->current_player_index, 6, ((u16 *)motion)[1]);
                GwSystem.boardData.halfWordBytes[0] = 0;
                GwSystem.boardData.halfWordBytes[1] = MBRand(4.0f);
                MB2_GuessMarkUpdate();
                if (side == 0) {
                    MBMoveMasuSet(system->current_player_index, 13, 0);
                    MBMoveNextMasuSet(system->current_player_index, 4, 0);
                } else {
                    MBMoveMasuSet(system->current_player_index, 12, 0);
                    MBMoveNextMasuSet(system->current_player_index, 6, 0);
                }
            } else {
                HuPrcSleep(2);
                space = MBMasuGet(masuTbl[side]);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 20));
                MBPlayerMotionSet(-1, 0, 2);
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 0.5f);
                MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
                HuPrcChildWait();
                if (side == 0) {
                    MBMoveMasuSet(system->current_player_index, 12, 0);
                    MBMoveNextMasuSet(system->current_player_index, 6, 0);
                } else {
                    MBMoveMasuSet(system->current_player_index, 13, 0);
                    MBMoveNextMasuSet(system->current_player_index, 4, 0);
                }
                HuPrcSleep(5);
            }
            MBDiceNumberDisp(system->current_player_index);
            HuPrcSleep(10);
            break;
        case 0xC:
        case 0x83:
            MBPlayerMotionSet(-1, -1, 2);
            MBPlayerTurnMasu(-1, 8, 0x77);
            HuPrcSleep(8);
            MBDlgResultWinExec(0x602);
            MBPlayerMotionSet(-1, -1, 2);
            HuPrcVSleep();
            MB2_BranchHelpStart();
            choice = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb2ev_CrossSideAMasu);
            MBArrowSelStart(choice, GwSystem.current_player_index, 0);
            if (MBPlayerComCheck(-1) != 0) {
                if (MBComTreeExec(mb2ev_CrossSideAComTree1) == 0) {
                    j = 0;
                } else {
                    j = 1;
                    if (MBComTreeExec(mb2ev_CrossSideAComTree2) != 0) {
                        j = 2;
                    }
                }
                for (k = 0; k < j; k++) {
                    MBArrowSelMesgSend(choice, -2);
                }
                MBArrowSelMesgSend(choice, -4);
            }
            result = MBArrowSelWait(choice);
            MBArrowSelKill(choice);
            MB2_BranchHelpEnd();
            switch (result) {
                case 0:
                    MBMoveNextMasuSet(-1, 2, 14);
                    player->rev |= 1;
                    break;
                case 1:
                    MBMoveNextMasuSet(-1, 10, 8);
                    player->rev |= 1;
                    break;
                default:
                    MBMoveNextMasuSet(-1, 6, 0);
                    player->rev &= ~1;
                    break;
            }
            break;
        case 0x2A:
        case 0x82:
            MBPlayerMotionSet(-1, -1, 2);
            MBPlayerTurnMasu(-1, 8, 0x77);
            HuPrcSleep(8);
            MBDlgResultWinExec(0x602);
            MBPlayerMotionSet(-1, -1, 2);
            HuPrcVSleep();
            MB2_BranchHelpStart();
            choice = MBArrowSelSpacesCreate(GwSystem.current_player_index, mb2ev_CrossSideBMasu);
            MBArrowSelStart(choice, GwSystem.current_player_index, 0);
            if (MBPlayerComCheck(-1) != 0) {
                if (MBComTreeExec(mb2ev_CrossSideBComTree1) == 0) {
                    j = 0;
                } else {
                    j = 1;
                    if (MBComTreeExec(mb2ev_CrossSideBComTree2) != 0) {
                        j = 2;
                    }
                }
                for (k = 0; k < j; k++) {
                    MBArrowSelMesgSend(choice, -2);
                }
                MBArrowSelMesgSend(choice, -4);
            }
            result = MBArrowSelWait(choice);
            MBArrowSelKill(choice);
            MB2_BranchHelpEnd();
            switch (result) {
                case 0:
                    MBMoveNextMasuSet(-1, 4, 0);
                    player->rev &= ~1;
                    break;
                case 1:
                    MBMoveNextMasuSet(-1, 2, 14);
                    player->rev |= 1;
                    break;
                default:
                    MBMoveNextMasuSet(-1, 10, 8);
                    player->rev |= 1;
                    break;
            }
            break;
    }
}

// Creates the whirlpool particle effect.
void MB2Ev_WhirlFxCreate(void) {
    SpaceData *space = MBMasuGet(0x78);
    s16 model;

    model = ModelRead3(0xB0033, 0xAA9);
    mb2ev_WhirlFxModel = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, MB2Ev_WhirlFxUpdate);
    MB2Ev_WhirlFxPosSet(model, space->coords.x + 142.0f, space->coords.y, space->coords.z);
    MB2Ev_WhirlFxSpeedSet(model, 1.0f, 1000.0f);
    mb2ev_WhirlFxOn = 0;
    mb2ev_WhirlFxObj = omAddObj(2000, 10, 10, -1, (omObjFunc)MB2Ev_WhirlFxMain);
}

// Update the whirl effect.
void MB2Ev_WhirlFxMain(void) {
    s32 i;

    if (mb2ev_WhirlFxOn != 0) {
        for (i = 0; i < mb2ev_WhirlFxSpawnRate; i++) {
            MB2Ev_WhirlFxSpawn(mb2ev_WhirlFxModel);
        }
    }
}

// Start the whirl effect.
void MB2Ev_WhirlFxStart(void) {
    mb2ev_WhirlFxOn = 1;
}

// Stop the whirl effect.
void MB2Ev_WhirlFxStop(void) {
    mb2ev_WhirlFxOn = 0;
}

// Remove the whirl effect.
void MB2Ev_WhirlFxKill(void) {
    Hu3DModelKill(mb2ev_WhirlFxModel);
    omDelObj(mb2ev_WhirlFxObj);
}

// Set the whirl particles' speed toward the center (negative flies outward) and the
// distance at which they are drawn full size.
void MB2Ev_WhirlFxSpeedSet(s16 model, f32 speed, f32 range) {
    W02ModelWork *fx = (W02ModelWork *)HmfModelData[model].unkBC;

    fx->range = range;
    fx->speed = speed;
}

// Move the whirl effect.
void MB2Ev_WhirlFxPosSet(s16 model, f32 x, f32 y, f32 z) {
    W02ModelWork *fx = (W02ModelWork *)HmfModelData[model].unkBC;

    fx->x = x;
    fx->y = y;
    fx->z = z;
}

// Starts one free particle on a ring around the center.
void MB2Ev_WhirlFxSpawn(s16 model) {
    HmfData *data = HmfModelData[model].hmf;
    W02ModelWork *work = (W02ModelWork *)HmfModelData[model].unkBC;
    HmfModelData_UnkBC_Unk58_Struct *p = work->unk58;
    s16 i;
    s16 count;

    i = 0;
    count = data->unk1A;
    for (; i < count; i++, p++) {
        if (p->unk08 <= 0.0f) {
            f32 radius = (u8)(rand8() / 10) + 300;
            f32 angle = ((rand8() * 50) >> 8) + 15;

            p->unk0C = sindf(angle) * radius + work->x;
            p->unk10 = 0.0f;
            p->unk14 = cosdf(angle) * radius + work->z;
            if (work->speed > 0.0f) {
                p->unk18 = p->unk1C = p->unk20 = 0.0f;
            } else {
                f32 dx = work->x - p->unk0C;
                f32 dy = work->y - p->unk10;
                f32 dz = work->z - p->unk14;

                radius = HuSqrtf(dx * dx + dy * dy + dz * dz);

                p->unk18 = dx / radius * work->speed;
                p->unk1C = dy / radius * work->speed;
                p->unk20 = dz / radius * work->speed;
                p->unk0C = work->x;
                p->unk10 = work->y;
                p->unk14 = work->z;
            }
            p->unk08 = 1.0f;
            break;
        }
    }
}

// Model hook: moves the particles, towards the center if the speed is positive.
void MB2Ev_WhirlFxUpdate(s16 modelId) {
    HmfData *hmf = HmfModelData[modelId].hmf;
    HmfModelData_UnkBC_Struct *effect = HmfModelData[modelId].unkBC;
    s16 count = hmf->unk1A;
    HmfModelData_UnkBC_Unk58_Struct *particle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 size;
    f32 speed;
    s16 i;

    if (effect->unk02 == 0) {
        effect->unk04 &= ~4;
        particle = effect->unk58;
        for (i = 0; i < count; i++, particle++) {
            particle->unk0C = particle->unk10 = particle->unk14 = 0.0f;
            particle->unk24 = particle->unk28 = particle->unk2C = 0.0f;
            particle->unk08 = 0.0f;
            particle->unk04 = 1.0f;
        }
        effect->unk02++;
    }
    particle = effect->unk58;
    for (i = 0; i < count; i++, particle++) {
        if (particle->unk08 > 0.0f) {
            if (effect->unk0C > 0.0f) {
                particle->unk0C += particle->unk18;
                particle->unk10 += particle->unk1C;
                particle->unk14 += particle->unk20;
                dx = effect->unk1C.x - particle->unk0C;
                dy = effect->unk1C.y - particle->unk10;
                dz = effect->unk1C.z - particle->unk14;
                speed = HuSqrtf(dx * dx + dy * dy + dz * dz);
                dist = speed;
                size = speed / 1000.0f * 3.0f;
                if (speed < 100.0f || size < 0.1f) {
                    particle->unk08 = 0.0f;
                } else {
                    particle->unk08 = size;
                    speed = (effect->unk08 - speed) / speed;
                    if (speed < 0.05f) {
                        speed = 0.05f;
                    }
                    speed *= effect->unk0C;
                    particle->unk18 = dx / dist * speed;
                    particle->unk1C = dy / dist * speed;
                    particle->unk20 = dz / dist * speed;
                }
            } else {
                particle->unk0C += particle->unk18;
                particle->unk10 += particle->unk1C;
                particle->unk14 += particle->unk20;
                particle->unk18 *= 0.98;
                particle->unk1C *= 0.98f;
                particle->unk20 *= 0.98f;
                particle->unk08 -= 0.001f;
                if (particle->unk08 < 0.0f) {
                    particle->unk08 = 0.0f;
                }
            }
        } else {
            particle->unk08 = 0.0f;
        }
    }
}

// Process: flips in the sprite that tells players to start pressing.
void MB2Ev_ActionTimeSpr(void) {
    void *data;
    s32 spriteId;
    s32 grp;
    s32 count;
    s32 wrapped;
    s32 fading;
    s32 mask;
    s32 clampedAlpha;
    s32 alpha;
    f32 angle;
    f32 speed;

    data = DataRead(0x1300F7);
    spriteId = HuSprResRead(data);
    DataClose(data);
    grp = HuSprGrpCreate(1, 5);
    HuSprResSet(grp, 0, spriteId, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, 0xA0, 0x5A);

    angle = 0.0f;
    speed = 30.0f;
    count = 0;
    wrapped = 0;

    while (1) {
        if (angle >= 90.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (angle >= 180.0f && angle <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle >= 180.0f ? angle - 180.0f : angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);
    HuPrcSleep(20);

    angle = 90.0f;
    count = 0;
    fading = 0;
    wrapped = 0;
    alpha = 255;

    while (1) {
        if (angle >= 360.0f && wrapped == 0) {
            wrapped = 1;
            count++;
        }
        if (angle >= 360.0f) {
            wrapped = 0;
            angle -= 360.0f;
        }
        if (fading == 0 && count != 0) {
            if (angle >= 90.0f && angle < 180.0f) {
                fading = 1;
            }
        }
        if (fading != 0) {
            alpha -= 21;
            mask = -(alpha > 0);
            clampedAlpha = mask & alpha;
            alpha = clampedAlpha;
        }
        HuSprAlphaSet(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        angle += speed;
    }

    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    omDelPrcObj(NULL);
}

// Start showing the sprites that prompt the player to act.
Process *MB2Ev_ActionTimeSprStart(void) {
    return omAddPrcObj(MB2Ev_ActionTimeSpr, 4096, 0, 0);
}

// Whirlpool event: players near it press A repeatedly or are swept away.
void MB2Ev_Whirlpool(void) {
    Vec camPos;
    Vec target;
    Vec home[4];
    Vec move[4];
    Vec step[4];
    f32 scale[4];
    s32 presses[4];
    void *vib[4];
    SpaceData *space;
    SpaceData *exitSpace;
    GW_PLAYER *current;
    GW_PLAYER *player;
    Object *model;
    Unk3 *help;
    u32 *motion;
    f32 stretch;
    W02MasuEntry *entry;
    s32 result;
    s32 mask;
    s32 caught;
    s16 win;
    s32 angle;
    s32 played;
    s32 i;
    s32 j;

    space = MBMasuGet(0x78);
    exitSpace = MBMasuGet(0x52);
    current = MBPlayerGet(-1);
    MBStatusHideAll();
    HuVecAdd(&target, &space->coords, &exitSpace->coords);
    HuVecMulScalar(&target, 0.5f, &target);
    target.z -= 40.0f;
    HuVecCopy3F(&camPos, &current->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&camPos);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&camPos, &target, &camPos, 40));
    HuPrcChildWait();
    MBDlgWinExec(0x39, 0x400);

    result = MBRand(7.0f);
    if (result >= 1 && result <= 3) {
        result = 1;
    }
    if (result >= 4 && result <= 6) {
        result = 2;
    }
    j = 0;
    i = 0;
    angle = -138;
    HuAudFXPlay(0x192);
    while (TRUE) {
        mb2_WhirlDialModel->rot.x = sindf(angle);
        mb2_WhirlDialModel->rot.z = cosdf(angle);
        if (j >= 5) {
            if (result == 0) {
                if (angle >= -180 && angle + i < -179) {
                    angle = -180;
                    break;
                }
            }
            if (result == 1) {
                if (angle >= -90 && angle + i < -89) {
                    angle = -90;
                    break;
                }
            }
            if (result == 2) {
                if (angle >= -135 && angle + i < -134) {
                    angle = -135;
                    break;
                }
            }
        }
        angle += i;
        i -= 2;
        if (angle < -360) {
            j++;
            angle += 360;
        }
        if (i < -50) {
            i = -50;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(0x193);
    mb2_WhirlDialModel->rot.x = sindf(angle);
    mb2_WhirlDialModel->rot.z = cosdf(angle);

    angle = 0;
    for (i = 0; i < 30; i++) {
        angle += 39.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        stretch = cosdf(angle) * 0.3f + 1.0f;
        cosdf(angle);
        HuVecCopyXYZ(&mb2_WhirlDialModel->scale, 1.0f, 1.0f, stretch);
        HuPrcVSleep();
    }

    mb2ev_WhirlFxSpawnRate = 1;
    mask = 0;
    MB2Ev_WhirlFxCreate();
    exitSpace = MBMasuGet(0x53);
    HuVecCopy3F(&target, &exitSpace->coords);
    target.z -= 20.0f;
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&camPos, &target, &camPos, 30));
    HuPrcChildWait();
    model = MBModelFileCreate(0x130169, -1, 1.0f, 0.0f, NULL);
    Hu3DModelAttrChange(model->omObj1->model[0], 0x80000, 0x80000);
    Hu3DModelRemakeStatic(model->omObj1->model[0]);
    MBModelTempAllocFree(model);
    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
            case 0x50:
            case 0x51:
            case 0x52:
            case 0x53:
            case 0x54:
            case 0x55:
                mask |= 1 << i;
                vib[i] = MBPlayerVibrateObjCreate(i, 1, 5);
                break;
        }
    }
    D_800A12D8_main = 1;
    MB2Ev_WhirlFxStart();
    HuAudFXPlay(0x194);
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            player = MBPlayerGet(i);
            MBPlayerMotionLoad(i, 5, 0x3D);
            MBPlayerMotionLoad(i, 6, 0x3B);
            MBMotionSet(player->player_obj, 5, 2);
            MBVecDirGet(&space->coords, &player->player_obj->coords, &player->player_obj->rot);
            HuVecCopy3F(&home[i], &player->player_obj->coords);
            HuVecSubtract(&move[i], &space->coords, &player->player_obj->coords);
            HuVecMulScalar(&move[i], 0.1f, &move[i]);
            HuVecAdd(&move[i], &move[i], &player->player_obj->coords);
            move[i].y = (i - 1) * 7.0f + move[i].y;
            HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &move[i], &player->player_obj->coords, 20));
            player->player_obj->flags |= 1;
        }
    }
    HuPrcChildWait();
    HuPrcChildLink(HuPrcCurrentGet(), MB2Ev_ActionTimeSprStart());
    HuPrcSleep(30);
    win = HuWinCreate(0x66, 0xB2, 0x74, 0x18, 0, 0);
    HuWinBGTPLvlSet(win, 0x100);
    HuWinBGColSet(win, 0x8C, 0xC8, 0x3C);
    help = MBHelpWinCreate(0x16, 0xB4, 1);
    HuPrcChildWait();
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            MBMotionSet(MBPlayerGet(i)->player_obj, 6, 2);
        }
    }
    HuPrcSleep(10);
    for (i = 0; i < 4; i++) {
        presses[i] = 0;
        scale[i] = 1.0f;
        player = MBPlayerGet(i);
        HuVecSubtract(&move[i], &space->coords, &player->player_obj->coords);
        HuVecMulScalar(&move[i], 0.002f, &move[i]);
    }
    for (j = 0; j < 120; j++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (mask & (1 << i)) {
                if (MBPlayerComCheck(i)) {
                    if (MBRand(5.0f) == 0 || GwSystem.star_spawn_indices[GwSystem.current_star_spawn] == 7) {
                        presses[i]++;
                        if (scale[i] == 0.0f) {
                            scale[i] = 1.0f;
                        } else {
                            scale[i] += 0.3f;
                        }
                        if (scale[i] > 3.0f) {
                            scale[i] = 3.0f;
                        }
                    }
                } else if (D_800C9520_main[GwPlayer[i].pad] & 0x8000) {
                    presses[i]++;
                    if (scale[i] == 0.0f) {
                        scale[i] = 1.0f;
                    } else {
                        scale[i] += 0.3f;
                    }
                    if (scale[i] > 3.0f) {
                        scale[i] = 3.0f;
                    }
                }
                HuVecCopy3F(&step[i], &move[i]);
                if (scale[i] < 1.0f) {
                    HuVecMulScalar(&step[i], 1.0f - scale[i] / 2.0f, &step[i]);
                } else {
                    HuVecMulScalar(&step[i], 0.3f, &step[i]);
                }
                HuVecAdd(&player->player_obj->coords, &step[i], &player->player_obj->coords);
                scale[i] -= 0.1f;
                if (scale[i] < 0.0f) {
                    scale[i] = 0.0f;
                }
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], scale[i]);
            }
        }
        MB2Ev_WhirlFxSpeedSet(mb2ev_WhirlFxModel, j / 24.0f + 1.0f, 1000.0f);
        HuPrcVSleep();
    }
    MB2Ev_WhirlFxStop();
    played = 0;
    HuSndSeFadeOutAll(30);
    MBHelpWinKill(help);
    HuWinKill(win);
    for (i = 0, caught = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        if (mask & (1 << i)) {
            MBPlayerVibrateObjKill(vib[i]);
            if (presses[i] >= 25) {
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 2.0f);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &home[i], &player->player_obj->coords, 20));
            } else {
                Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 2.0f);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 10));
                caught |= 1 << i;
                if (played == 0) {
                    played = 1;
                    HuAudFXPlay(0x195);
                }
            }
        }
    }
    HuPrcSleep(20);
    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        if (!(caught & (1 << i))) {
            player->player_obj->flags &= ~1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            player = MBPlayerGet(i);
            MBMotionSet(player->player_obj, -1, 2);
            motion = D_80101734_shared_board[0];
            for (j = 6; j != 0; j--) {
                motion++;
            }
            MBPlayerMotionLoad(i, 5, ((u16 *)motion)[1]);
            motion = D_80101734_shared_board[0];
            for (j = 7; j != 0; j--) {
                motion++;
            }
            MBPlayerMotionLoad(i, 6, ((u16 *)motion)[1]);
            MBVecForwardSet(&player->player_obj->rot);
        }
    }

    if (caught != 0) {
        mb2ev_WhirlFxSpawnRate = 2;
        MB2Ev_WhirlFxSpeedSet(mb2ev_WhirlFxModel, -40.0f, 1000.0f);
        MB2Ev_WhirlFxStart();
        HuAudFXPlay(0x196);
        HuPrcSleep(30);
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (caught & (1 << i)) {
                MBPlayerMotionLoad(i, 5, 0x3C);
                MBPlayerMotionLoad(i, 6, 7);
                MBMotionSet(player->player_obj, 5, 0);
                HuPrcVSleep();
                Hu3DMotionAttrChange(player->player_obj->omObj1->model[0], 2, 1);
                exitSpace = MBMasuGet(0x7A);
                HuVecCopy3F(&player->player_obj->coords, &exitSpace->coords);
                HuVecSubtract(&move[i], &MBMasuGet((mb2ev_WhirlExitMasu + result)->masuId)->coords, &player->player_obj->coords);
                HuVecMulScalar(&move[i], 2.5f, &move[i]);
                HuVecAdd(&move[i], &move[i], &player->player_obj->coords);
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &move[i], &player->player_obj->coords, 15));
                MBVecDirGet(&player->player_obj->coords, &move[i], &player->player_obj->rot);
                HuAudFXPlay(0x197);
                HuPrcSleep(5);
            }
        }
        HuPrcSleep(5);
        WipeCreateOut(4, 16);
        while (WipeStatGet()) {
            HuPrcVSleep();
        }
        HuPrcChildWait();
        MB2Ev_WhirlFxKill();
        MBModelKill(model);
        entry = mb2ev_WhirlLandMasu[1];
        entry += result;
        space = MBMasuGet(entry->masuId);
        exitSpace = MBMasuGet(mb2ev_WhirlLandMasu[0][result].masuId);
        MBCameraFocusVecSet(&exitSpace->coords);
        MBCameraPosWarp(&exitSpace->coords, 0);
        HuPrcVSleep();
        MBCameraFocusModeSet(3);
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (caught & (1 << i)) {
                MBMasuLinkFind((mb2ev_WhirlLandMasu[0] + result)->masuId, &player->clink, &player->cidx);
                player->nlink = player->blink = player->clink;
                player->nidx = player->cidx + 1;
                player->bidx = player->cidx - 1;
            }
        }
        for (i = 0; i < 4; i++) {
            if (!(caught & (1 << i))) {
                MBPlayerPosFixSet(i, 1);
            }
        }
        WipeCreateIn(4, 16);
        while (WipeStatGet()) {
            HuPrcVSleep();
        }
        j = 0;
        for (i = 0; i < 4; i++) {
            if (caught & (1 << i)) {
                player = MBPlayerGet(i);
                {
                    s32 speeds[3] = { 20, 20, 30 };

                    HuPrcChildLink(HuPrcCurrentGet(),
                                   MBPosStepCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, speeds[result]));
                    MBVecDirGet(&player->player_obj->coords, &space->coords, &player->player_obj->rot);
                    HuPrcChildWait();
                    HuAudFXPlay(GwPlayer[i].chr + 0x287);
                    MBPlayerVibrate(i, 3);
                    MBMotionSet(player->player_obj, 6, 0);
                    player->player_obj->flags &= ~1;
                    MBVecForwardSet(&player->player_obj->rot);
                    HuVecCopy3F(&move[i], &exitSpace->coords);
                    move[i].x += mb2ev_WhirlLandOfs[j].x;
                    move[i].z += mb2ev_WhirlLandOfs[j].y;
                    j++;
                    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &move[i], &player->player_obj->coords, 16));
                    MBModelJumpSet(player->player_obj, 15.0f, -1.875f);
                    HuPrcChildWait();
                    MBModelJumpWait(player->player_obj);
                    MBMotionSet(player->player_obj, 4, 2);
                }
            }
        }
        HuPrcSleep(20);
        for (i = 0; i < 4; i++) {
            if (caught & (1 << i)) {
                player = MBPlayerGet(i);
                motion = D_80101734_shared_board[0];
                for (j = 6; j != 0; j--) {
                    motion++;
                }
                MBPlayerMotionLoad(i, 5, ((u16 *)motion)[1]);
                motion = D_80101734_shared_board[0];
                for (j = 7; j != 0; j--) {
                    motion++;
                }
                MBPlayerMotionLoad(i, 6, ((u16 *)motion)[1]);
            }
        }
        MBStatusShowAll();
    } else {
        HuVecCopy3F(&target, &current->player_obj->coords);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&camPos, &target, &camPos, 20));
        HuPrcChildWait();
        MBStatusShowAll();
        MBCameraFocusModeSet(3);
        MB2Ev_WhirlFxKill();
        MBModelKill(model);
    }
    HuVecCopyXYZ(&mb2_WhirlDialModel->scale, 1.0f, 1.0f, 1.0f);
    mb2_WhirlDialModel->rot.x = sindf(-138.0f);
    mb2_WhirlDialModel->rot.z = cosdf(-138.0f);
    D_800A12D8_main = 0;
}

// Carries the current player from this space to its partner space.
void MB2Ev_CarryEvent(s16 masu) {
    GW_PLAYER *player = MBPlayerGet(-1);
    SpaceData *space = MBMasuGet(0x72);
    SpaceData *destSpace;
    Vec2f scr;
    Vec focus;
    Vec target;
    Object *obj;
    void *vib;
    s32 offScreen;
    s32 dest;
    s32 i;

    dest = 0;
    for (i = 0; i < ARRAY_COUNTU(mb2ev_CarryMasuPair); i += 2) {
        if (mb2ev_CarryMasuPair[i] == masu) {
            dest = mb2ev_CarryMasuPair[i + 1];
            break;
        }
    }
    destSpace = MBMasuGet(dest);
    MBCamera3Dto2D(&space->coords, &scr);
    if (scr.x >= 24.0f && scr.x <= 296.0f && scr.y >= 12.0f && scr.y <= 228.0f) {
        offScreen = 0;
        HuVecCopy3F(&target, &space->coords);
        HuVecCopy3F(&focus, &player->player_obj->coords);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&focus);
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &target, &focus, 20));
        HuPrcChildWait();
    } else {
        offScreen = 1;
        WipeCreateOut(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuVecCopy3F(&focus, &space->coords);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&focus);
        MBCameraPosWarp(&focus, 0);
        HuPrcVSleep();
        WipeCreateIn(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
    }
    MBDlgWinExec(0x3A, 0x500);
    HuVecAdd(&target, &player->player_obj->coords, &destSpace->coords);
    HuVecMulScalar(&target, 0.5f, &target);
    if (offScreen == 0) {
        HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &target, &focus, 20));
        HuPrcChildWait();
    } else {
        WipeCreateOut(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        HuVecCopy3F(&focus, &target);
        MBCameraPosWarp(&focus, 0);
        HuPrcVSleep();
        WipeCreateIn(4, 16);
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
    }
    obj = MBModelFileCreate(0x13016A, -1, 1.0f, 0.0f, NULL);
    HuVecCopy3F(&obj->coords, &player->player_obj->coords);
    obj->velocity.x = 150.0f;
    for (i = 90; i <= 180; i += 3) {
        obj->velocity.x = sindf(i) * 150.0f;
        MODEL_MTX_ROT_Z(obj, 180 - i)
        HuPrcVSleep();
    }
    MBMasuLinkFind(dest, &player->clink, &player->cidx);
    MBMoveMasuSet(MBPlayerTurnGet(), player->clink, player->cidx);
    for (i = 0; i < 4; i++) {
        if (MBPlayerTurnGet() != i) {
            MBPlayerPosFixSet(i, 5);
        }
    }
    HuAudFXPlay(0x191);
    vib = MBPlayerVibrateObjCreate(-1, 2, 5);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &destSpace->coords, &player->player_obj->coords, 18));
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&obj->coords, &destSpace->coords, &obj->coords, 18));
    for (i = 0; i <= 180; i += 10) {
        obj->velocity.x = sindf(i) * 50.0f;
        MODEL_MTX_ROT_Z(obj, -sindf(i) * 30.0f)
        player->player_obj->velocity.x = sindf(i) * 50.0f;
        HuPrcVSleep();
    }
    MBPlayerVibrateObjKill(vib);
    player->player_obj->velocity.x = 0.0f;
    for (i = 0; i <= 90; i += 10) {
        obj->velocity.x = sindf(i) * 150.0f;
        MODEL_MTX_ROT_Z(obj, i)
        HuPrcVSleep();
    }
    MBModelKill(obj);
    MBCameraFocusModeSet(3);
    HuPrcSleep(5);
}

// Process for ? spaces: whirlpool on spaces 0x50-0x55, otherwise the carry event.
void MB2Ev_Hatena(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    HuPrcSleep(8);
    if (masu < 0x56) {
        if (masu >= 0x50) {
            MB2Ev_Whirlpool();
        } else {
            MB2Ev_CarryEvent(masu);
        }
    } else {
        MB2Ev_CarryEvent(masu);
    }
    omDelPrcObj(NULL);
}

// Entry 4: sets up the board and shows the star.
void MB2Ev_OpStarMapView() {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb2_OpCameraScissor);
    MB2_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB2Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks who gets the Poison Mushroom.
s32 MB2_ComNKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data;
    GW_SYSTEM *loc = &GwSystem;

    data = mb2_ComNKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(mb2_ComNKinokoSelfTree) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Computer player: picks who gets the Reverse Mushroom.
s32 MB2_ComRKinokoTargetGet(void) {
    s32 i;
    DecisionTreeNonLeafNode *data1;
    DecisionTreeNonLeafNode *data2;
    GW_SYSTEM *loc = &GwSystem;

    data1 = mb2_ComRKinokoSelfTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    data2 = mb2_ComRKinokoTargetTrees[loc->star_spawn_indices[loc->current_star_spawn]];
    MBComTargetPlayerSet(loc->current_player_index);
    if (MBComTreeExec(data1) == 0) {
        return loc->current_player_index;
    }
    for (i = 0; i < 4; i++) {
        if (i != loc->current_player_index) {
            MBComTargetPlayerSet(i);
            if (MBComTreeExec(data2) == 0) {
                return i;
            }
        }
    }
    MBRand(4.0f);
}

// Computer player: returns 1 if it holds at least as many items as there are turns left.
s32 MB2_ComItemUseUrgent() {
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

// When another player holds a Plunder Chest or Barter Box, returns 0 with a chance set
// by that player's difficulty, else 1.
s32 MB2_ComThiefItemCheck(s32 baseOdds, s32 oddsPerLevel) {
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

s16 MBPlayerTurnGet(void);

// Computer player: returns the item slot to use, or -1.
s32 MB2_ComItemDecide(void) {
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
                if (MB2_ComItemUseUrgent() != 0) {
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
                if (MBRandCheck100(70) != 0 && MB2_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB2_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb2_ComGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB2_ComItemUseUrgent() != 0) {
                    break;
                }
                if (MBComTreeExec(mb2_ComKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb2_ComWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb2_ComNKinokoTree) == 0) {
                    s32 target = MB2_ComNKinokoTargetGet();

                    mb2_ComNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb2_ComRKinokoTree) == 0) {
                    s32 target = MB2_ComRKinokoTargetGet();

                    mb2_ComRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb2_ComPlunderTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb2_ComPlunderTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb2_ComPlunderTarget == -1) {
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
                for (i = 0, mb2_ComBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb2_ComBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb2_ComBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB2_ComThiefItemCheck(0x32, 0xA) == 0) {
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
                if (MB2_ComThiefItemCheck(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb2_ComMagicLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB2_ComItemUseUrgent() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb2_ComLuckyLampTree) != 0) {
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
s32 MB2_ComShopItemCalc(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 found;
    s32 i;
    u32 flag = 1;

    for (i = 0; i < 16; i++) {
        u8 val = mb2_ComShopItemPrio[player->chr][i];

        found = MB2Ev_ShopItemIndexGet(val);
        if (found == -1) {
            continue;
        }
        if (D_80100F94_shared_board[val] + 20 > GwPlayer[loc->current_player_index].coin) {
            continue;
        }
        if (MBRandCheck100(mb2_ComShopItemOdds[player->chr][i]) != 0) {
            break;
        }
    }
    if (i == 16) {
        found = -1;
    }

    if (found != -1) {
        if (MB2Ev_ShopItemIndexGet(0xE) == found) {
            return found + 1;
        }
        if (MB2Ev_ShopItemIndexGet(0xB) == found && D_80100F94_shared_board[0xB] + 50 <= GwPlayer[loc->current_player_index].coin) {
            return found + 1;
        }
        if (MB2Ev_ShopItemIndexGet(0x4) == found && MBItemFind(loc->current_player_index, 0x4) != -1) {
            found = -1;
            flag = 0;
        }
    }

    if (MBComTreeExec(mb2_ComShopKeyTree[mb2ev_ShopSide]) == 0 && GwPlayer[loc->current_player_index].coin >= D_80100F94_shared_board[1]) {
        s32 route = MB2Ev_ShopItemIndexGet(1);

        if (route != -1) {
            return route + 1;
        }
    }
    if (found != -1) {
        return found + 1;
    }

    i = MBComTreeExec(mb2_ComShopExtraTree[mb2ev_ShopSide]);
    if (i == 0) {
        for (; i < 16; i++) {
            u8 val = mb2_ComShopItemPrio[player->chr][i];

            if (val == 4 && flag == 0) {
                continue;
            }
            found = MB2Ev_ShopItemIndexGet(val);
            if (found == -1) {
                continue;
            }
            if (D_80100F94_shared_board[val] > GwPlayer[loc->current_player_index].coin) {
                continue;
            }
            if (MBRandCheck100(mb2_ComShopItemOdds[player->chr][i]) != 0) {
                return found + 1;
            }
        }
    }

    found = MB2Ev_ShopItemIndexGet(0);
    if (found != -1) {
        return found + 1;
    }
    mb2_ComShopLeaveF = 1;
    return MB2Ev_ShopItemCountGet() + 2;
}

// Computer player: answers the shop question.
s32 MB2_ComShopEnterCalc(void) {
    if (mb2_ComShopLeaveF != 0) {
        mb2_ComShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb2_ComShopEnterTree[mb2ev_ShopSide]) + 1;
}
