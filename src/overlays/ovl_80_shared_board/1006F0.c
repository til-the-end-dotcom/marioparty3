// Players on the board: positions on spaces, facing, walking between spaces and
// other small turn helpers.

#include "common.h"
#include "105D50.h"
#include "FA250.h"
#include "EC3B0.h"
#include "10C230.h"
#include "101840.h"

typedef struct UnkProcess {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ Vec *outVec;
    /* 0x1C */ s32 interpolationTime;
} UnkProcess;

extern s32 mbWinComWaitTbl[];

// Copy a space's position to out; playerNo is not used. The player placing and moving functions
// call it.
void MBMasuPosGet(s16 playerNo, s16 spaceIdx, Vec* out) {
    SpaceData* space = MBMasuGet(spaceIdx);

    out->x = space->coords.x;
    out->y = space->coords.y;
    out->z = space->coords.z;
}

// Put a player's model on a space. Used when a board starts and when players swap places.
void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx) {
    MBMasuPosGet(playerNo, spaceIdx, &GwPlayer[playerNo].player_obj->coords);
}

// Unit vector pointing from the first point to the second.
void MBVecDirGet(Vec *from, Vec *to, Vec *dir) {
    HuVecSubtract(dir, to, from);
    MBVecNormalize(dir);
}

// Make a player face a point.
void MBPlayerDirPosSet(s16 playerIdx, Vec* pos) {
    Object* playerObj;

    playerObj = MBPlayerGet(playerIdx)->player_obj;
    MBVecDirGet(&playerObj->coords, pos, &playerObj->rot);
}

// Make a model face a space.
void MBModelDirMasuSet(Object* model, s16 masuNo) {
    MBVecDirGet(&model->coords, &MBMasuGet(masuNo)->coords, &model->rot);
}

// Set a vector to (0, 0, 1), the forward direction. Callers turn models toward it.
void MBVecForwardSet(Vec* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
}

// Turn a player's model to face forward. Called by the main turn loop and the tutorial board.
void MBPlayerForwardSet(s16 playerNo) {
    MBVecForwardSet(&MBPlayerGet(playerNo)->player_obj->rot);
}

// Tilt and turn a model toward the camera.
void MBModelCameraFace(Object* obj) {
    Vec dir;
    Vec flatDir;

    HuVecSubtract(&dir, &gCameraList->pos, &obj->coords);
    HuVecCopyXYZ(&flatDir, dir.x, 0.0f, dir.z);
    obj->omObj1->rot.x = -MBVecAngleBetweenGet(&dir, &flatDir);
    MBVecDirGet(&obj->coords, &gCameraList->pos, &dir);
    obj->omObj1->rot.y = MBVecAngleGet(&dir);
    obj->omObj1->rot.z = 0;
}

// Swap the board positions of two players.
void MBPlayerMasuSwap(s16 playerNoOne, s16 playerNoTwo) {
    GW_PLAYER* playerOne = MBPlayerGet(playerNoOne);
    GW_PLAYER* playerTwo = MBPlayerGet(playerNoTwo);
    u8 prevClink;
    u8 prevCidx;
    u8 prevNlink;
    u8 prevNidx;
    u8 prevBlink;
    u8 prevBidx;
    u8 prevRev;

    prevClink = playerOne->clink;
    playerOne->clink = playerTwo->clink;
    playerTwo->clink = prevClink;
    prevCidx = playerOne->cidx;
    playerOne->cidx = playerTwo->cidx;
    playerTwo->cidx = prevCidx;
    prevNlink = playerOne->nlink;
    playerOne->nlink = playerTwo->nlink;
    playerTwo->nlink = prevNlink;
    prevNidx = playerOne->nidx;
    playerOne->nidx = playerTwo->nidx;
    playerTwo->nidx = prevNidx;
    prevBlink = playerOne->blink;
    playerOne->blink = playerTwo->blink;
    playerTwo->blink = prevBlink;
    prevBidx = playerOne->bidx;
    playerOne->bidx = playerTwo->bidx;
    playerTwo->bidx = prevBidx;
    prevRev = playerOne->rev;
    playerOne->rev &= ~1;
    playerOne->rev = (prevRev & ~1) | (playerTwo->rev & 1);
    playerTwo->rev = (playerTwo->rev & ~1) | (prevRev & 1);
}

// Set the color the player's box shows for the kind of space landed on.
void MBPlayerMasuColorSet(s16 playerNo, s16 spaceType) {
    GW_PLAYER* player = MBPlayerGet(playerNo);
    u8 newColor;

    switch (spaceType) {
    case SPACE_BLUE:
        newColor = 1;
        break;
    case SPACE_RED:
    case SPACE_BOWSER:
        newColor = 2;
        break;
    case SPACE_NONE:
    case SPACE_HAPPENING:
    case SPACE_CHANCE_TIME:
    case SPACE_ITEM:
    case SPACE_BANK:
    case SPACE_BATTLE:
    case SPACE_GAME_GUY:
        newColor = 4;
        break;
    default:
        newColor = 0;
        break;
    }
    player->color = newColor;
}

// Return the stars of all players added together. Not called by any C code.
s16 MBTotalStarGet(void) {
    s32 starTotal = 0;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        starTotal += MBPlayerGet(i)->star;
    }
    return starTotal;
}

// True with roughly the given percent chance.
s16 MBRandCheck100(s8 percent) {
    u8 randByte = rand8();
    s32 chance = percent;
    return (randByte * 99 >> 8) < chance;
}

// Return the turns left, counting the current one. The computer player's decision trees use it.
s16 MBTurnRemain(void) {
    GW_SYSTEM *system = &GwSystem;

    return system->total_turns - system->current_turn + 1;
}

// 1 if the stick is pushed at least this far.
s32 MBPadStickTiltCheck(s16 padNo, f32 min) {
    Vec stick;
    s32 tilted;

    stick.x = HuPadStkX[padNo];
    stick.y = 0.0f;
    stick.z = HuPadStkY[padNo];
    
    if (!(min <= HuVecGetLength3F(&stick))) {
        tilted = 0;
    } else {
        tilted = 1;
    }
    return tilted;
}

// Set the computer player's message wait from a small table.
void MBWinComWaitSpeedSet(s16 index) {
    MBWinComWaitSet(mbWinComWaitTbl[index]);
}

typedef struct UnkVecStruct {
    Vec from;
    Vec to;
    Vec* out;
    s32 frames;
    s32 spin;
} UnkVecStruct; //sizeof 0x24

typedef struct UnkVecStruct2 {
    Vec from;
    Vec to;
    Vec* out;
    f32 speed;
} UnkVecStruct2; //sizeof 0x20

// Rotate a direction from one heading to another over a number of frames, optionally
// with two extra full turns.
static void sMBVecTurnProc(void) {
    UnkVecStruct* work = HuPrcCurrentGet()->user_data;
    s32 frames = work->frames;
    f32 angle = MBVecAngleGet(&work->from);
    f32 step = MBVecAngleGet(&work->to) - angle;
    f32 framesF;
    
    if (step < -180.0f) {
        step += 360.0f;
    }
    if (step > 180.0f) {
        step -= 360.0f;
    }
    
    framesF = (f32) frames;
    step = step / framesF;
    
    if (work->spin != 0) {
        if (step >= 0.0f) {
            step += 720.0f / framesF;
        } else {
            step -= 720.0f / framesF;
        }
    }

    for (angle = 0.0f; work->frames != 0; ) {
        HuVecCopy3F(work->out, &work->from);
        angle += step;
        MBVecRotateY(work->out, angle);
        work->frames--;
        HuPrcVSleep();        
    }

    omDelPrcObj(NULL);
}

// Start turning a direction from one heading to another over some frames.
Process* MBVecTurnCreate(Vec* from, Vec* to, Vec* out, s32 frames) {
    Process* proc = omAddPrcObj(sMBVecTurnProc, 0x4002U, 0, 0x80);
    UnkVecStruct* work = HuMemMemoryAlloc(proc->heap, sizeof(UnkVecStruct));

    proc->user_data = work;
    HuVecCopyXYZ(&work->from, from->x, 0.0f, from->z);
    HuVecCopyXYZ(&work->to, to->x, 0.0f, to->z);
    work->out = out;
    work->frames = frames;
    work->spin = 0;
    return proc;
}

// Like the turn above, with the extra spins.
Process* MBVecSpinCreate(Vec* from, Vec* to, Vec* out, s32 frames) {
    Process* proc = MBVecTurnCreate(from, to, out, frames);
    ((UnkVecStruct*)(proc->user_data))->spin = 1;
    return proc;
}

// Turn a player toward a space over a number of frames.
void MBPlayerTurnMasu(s16 playerNo, s32 frames, s16 masuAbsIndex) {
    GW_PLAYER* player = MBPlayerGet(playerNo);
    Vec dir;

    HuVecSubtract(&dir, &MBMasuGet(masuAbsIndex)->coords, &player->player_obj->coords);
    MBVecNormalize(&dir);
    MBVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, frames);
}

// Move a position in a straight line over a fixed number of frames.
void MBPosMoveProc(omObjData *obj) {
    UnkProcess *work = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = work->interpolationTime;

    while (work->interpolationTime) {
        HuVecSubtract(work->outVec, &work->to, &work->from);
        HuVecMulScalar(work->outVec, 1.0f - ((1.0f / (f32)interpolationTime) * (f32)(work->interpolationTime - 1)), work->outVec);
        HuVecAdd(work->outVec, work->outVec, &work->from);
        work->interpolationTime--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

// Start a straight move from one point to another over a number of frames.
Process *MBPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime) {
    Process *interpolationProcess = omAddPrcObj(MBPosMoveProc, 0x4002, 0, 0x50);
    UnkProcess *work = HuMemMemoryAlloc(interpolationProcess->heap, sizeof(UnkProcess));

    interpolationProcess->user_data = work;
    work->from = *from;
    work->to = *to;
    work->outVec = outVec;
    work->interpolationTime = interpolationTime;
    return interpolationProcess;
}

// given a playerNo and interpolation time, walks a player to the next space
void MBPlayerPosMoveSet(s16 playerNo, s32 interpolationFrameTotal) {
    Vec from;
    Vec to;
    Process *proc;
    GW_PLAYER *player = MBPlayerGet(playerNo);

    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->clink, player->cidx), &from);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->nlink, player->nidx), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    proc = MBPlayerPosMoveCreate(&from, &to, &player->player_obj->coords, interpolationFrameTotal);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
}

// Move a position toward a target at a fixed speed, ending exactly on it.
static void sMBPosStepProc(void) {
    UnkVecStruct2* work = HuPrcCurrentGet()->user_data;
    f32 speed = work->speed;
    Vec* target = &work->to;
    
    while (!(HuVecDistance(&work->from, target) < speed)) {
        HuVecSubtract(work->out, target, &work->from);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->from);
        HuVecCopy3F(&work->from, work->out);
        HuPrcVSleep();
    }

    HuVecCopy3F(work->out, &work->to);
    omDelPrcObj(NULL);
}

// Start a move toward a target at a fixed speed.
Process* MBPosStepCreate(Vec* from, Vec* to, Vec* out, f32 speed) {
    Process* proc = omAddPrcObj(sMBPosStepProc, 0x4002, 0, 0x50);
    UnkVecStruct2* work = HuMemMemoryAlloc(proc->heap, sizeof(UnkVecStruct2));

    proc->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}


// Process: move a point toward a target by a fixed step each frame and end after the step taken
// from within one step of it. MBPosStepEndCreate starts it.
static void sMBPosStepEndProc(void) {
    UnkVecStruct2* work = HuPrcCurrentGet()->user_data;
    f32 speed = work->speed;
    s32 done = 0;

    while (1) {
        if (HuVecDistance(&work->from, &work->to) < speed) {
            done = 1;
        }
        HuVecSubtract(work->out, &work->to, &work->from);
        MBVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->from);
        HuVecCopy3F(&work->from, work->out);
            
        if (done != 0) {
            break;
        }
        HuPrcVSleep();
    }
    

    omDelPrcObj(NULL);
}

// Like MBPosStepCreate, but the last move is a full step instead of stopping on the target.
Process* MBPosStepEndCreate(Vec* from, Vec* to, Vec* out, f32 speed) {
    Process* proc = omAddPrcObj(sMBPosStepEndProc, 0x4002, 0, 0x50);
    UnkVecStruct2* work = HuMemMemoryAlloc(proc->heap, sizeof(UnkVecStruct2));

    proc->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}

// Walk a player to the next space at a fixed speed and wait.
void MBPlayerPosStepSet(s16 playerNo, f32 speed) {
    Vec from;
    Vec to;
    GW_PLAYER* player;
    Process* proc;

    player = MBPlayerGet(playerNo);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->clink, player->cidx), &from);
    MBMasuPosGet(playerNo, MBMasuLinkMasuIdGet(player->nlink, player->nidx), &to);
    MBVecDirGet(&from, &to, &player->player_obj->rot);
    proc = MBPosStepCreate(&from, &to, &player->player_obj->coords, speed);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
}

// Set the player's position on the space links (current, next and previous).
void MBMoveMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER* player;

    player = MBPlayerGet(playerNo);
    if (link > -1) {
        player->clink = link;
        player->nlink = link;
        player->blink = link;
    }
    if (idx > -1) {
        player->cidx = idx;
        player->nidx = idx + 1;
        player->bidx = idx - 1;
    }
}


// Set the link and space a player moves to next; -1 keeps the old value. Board events use it.
void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER* player = MBPlayerGet(playerNo);

    if (link > -1) {
        player->nlink = link;
    }
    if (idx> -1) {
        player->nidx = idx;
    }
}

// Set the link and space behind a player; -1 keeps the old value. Board events use it.
void MBMoveBackMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER* player = MBPlayerGet(playerNo);

    if (link > -1) {
        player->blink = link;
    }
    if (idx > -1) {
        player->bidx = idx;
    }
}

// Called when a player has got the Star. Marks its space as no longer the Star space and sets
// flag 0xE, which makes the board pick the next one when it is set up again. If the Star moves
// (flag 3), goes on to the board's event 4, the view of the new place, and returns 1.
s32 MBStarGetExitCheck(void) {
    s32 ret = 0;

    GWBoardFlagSet(GwSystem.unk_0E);
    GWBoardFlagSet(0xE);
    if (MBOvlReturnCheck() == 1) {
        if (GWBoardFlagCheck(3) != 0) {
            MBOvlCall(-2, 4, 0x192);
            ret = 1;
        }
    } else if (GWBoardFlagCheck(3) != 0) {
        MBExitOvlSet(-2, 4, 2);
        ret = 1;
    }
    return ret;
}

typedef struct MBModelFloatWork {
    Object* obj;
    f32 speed;
    f32 range;
    f32 baseY;
} MBModelFloatWork;

// Bob a model up and down.
static void sMBModelFloatProc(void) {
    MBModelFloatWork* work = HuPrcCurrentGet()->user_data;
    Object* model = work->obj;
    f32 speed = work->speed;
    f32 range = work->range;
    f32 baseY = work->baseY;
    f32 angle = 0.0f;

    while (1) {
        f32 y = baseY - (sindf(angle) * range);
        angle += speed;
        model->velocity.x = y;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        HuPrcVSleep();        
    }
}

// Start bobbing a model: speed is in degrees per frame, range the height.
Process* MBModelFloatCreate(Object* model, f32 speed, f32 range) {
    Process* proc = omAddPrcObj(sMBModelFloatProc, 0xA, 0, 0x40);
    MBModelFloatWork* work = HuMemMemoryAlloc(proc->heap, sizeof(MBModelFloatWork));

    proc->user_data = work;
    work->obj = model;
    work->speed = speed;
    work->range = range;
    work->baseY = model->velocity.x;
    return proc;
}
