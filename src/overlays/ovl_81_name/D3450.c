#include "common.h"
#include "ovl_81.h"

SpaceData *MBDMasuGet(s16 spaceIdx);

typedef struct UnkVecStruct2 {
    Vec pos;
    Vec target;
    Vec *out;
    f32 speed;
} UnkVecStruct2; // sizeof 0x20

void MBDMasuPosGet(s16 playerNo, s16 spaceIdx, Vec *out);

GW_PLAYER *MBDGetPlayerStruct(s32 playerNo);

f32 MBDVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);
f32 MBDVecAngleGet(Vec *vec);

typedef struct MBStarPosView {
    /* 0x00 */ char unk_00[8];
    /* 0x08 */ Vec pos;
} MBStarPosView; // sizeof?

typedef struct MBStarWorkView {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ Vec unk_0C;
} MBStarWorkView; /* size >= 0x18 */

typedef struct UnkChillyWaters {
    Vec coords;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    Object *unk_18;
    u16 unk_1C;
    char unk_1E[2];
} UnkChillyWaters; // sizeof 0x20

typedef struct UnkThing {
    Object *unk_00;
    Object *unk_04;
    s32 unk_08;
    s32 unk_0C;
    char unk_10[0x10];
} UnkThing;

typedef struct SnowmanMoveWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dest;
    /* 0x18 */ Vec *out;
    /* 0x1C */ f32 speed;
} SnowmanMoveWork;
void sMBDPosStepProc(void);

void sMBDPosMoveLineProc(void);

typedef struct UnkProcess {
    /* 0x00 */ Vec from;
    /* 0x0C */ Vec to;
    /* 0x18 */ Vec *out;
    /* 0x1C */ s32 interpolationTime;
} UnkProcess;

void MBDPlayerPathGet(s16, Vec *, Vec *, Vec *, Vec *);

void MBDObjJumpStart(Object *, f32, f32);

s16 MBDMasuLinkMasuIdGet(u16, u16);

typedef struct UnkVecStruct {
    Vec from;
    Vec to;
    Vec *out;
    s32 frames;
    s32 spinF;
} UnkVecStruct; // sizeof 0x24
void sMBDVecTurnProc(void);

extern s32 mbdMesSpeedTbl[];
void MBDMesSpeedSet(s32 speed);

typedef struct NameEventArgs {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 time;
    /* 0x08 */ char unk08[8];
} NameEventArgs;
void sMBDPartnerFrontJoinProc(void);

Process *MBDPartnerFrontReturnCreate(s32, s32);

Process *MBDPartnerBackReturnCreate(s32, s32);

typedef struct NamePrcArgs {
    /* 0x00 */ s32 playerNo;
    /* 0x04 */ s32 time;
    /* 0x08 */ char unk08[8];
} NamePrcArgs; // sizeof 0x10
void sMBDPartnerBackJoinProc(void);

typedef struct NamePrcFloatArgs {
    /* 0x00 */ f32 playerNo;
    /* 0x04 */ f32 speed;
    /* 0x08 */ char unk08[8];
} NamePrcFloatArgs; // sizeof 0x10
void sMBDPartnerFrontWalkProc(void);

void sMBDPartnerBackWalkProc(void);

// Get where a player stands on a space.
void MBDMasuPosGet(s16 playerNo, s16 spaceIdx, Vec *out) {
    SpaceData *space = MBDMasuGet(spaceIdx);

    out->x = space->coords.x;
    out->y = space->coords.y;
    out->z = space->coords.z;
}

// Put a player on a space.
void MBDPlayerPosMasuSet(s16 playerNo, s16 spaceIdx) {
    MBDMasuPosGet(playerNo, spaceIdx, &GwPlayer[playerNo].player_obj->coords);
}

// Unit vector pointing from the first point to the second.
void MBDVecDirGet(Vec *from, Vec *to, Vec *dir) {
    HuVecSubtract(dir, to, from);
    MBDVecNormalize(dir);
}

// Make a player face a point.
void MBDPlayerDirPosSet(s16 playerIdx, Vec *pos) {
    Object *playerObj;

    playerObj = MBDGetPlayerStruct(playerIdx)->player_obj;
    MBDVecDirGet(&playerObj->coords, pos, &playerObj->rot);
}

// Make a model face a space.
void MBDModelDirMasuSet(Object *obj, s16 spaceIdx) {
    MBDVecDirGet(&obj->coords, &MBDMasuGet(spaceIdx)->coords, &obj->rot);
}

// Set a direction to face forward.
void MBDVecForwardSet(Vec *out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 1.0f;
}

// Turn a player to face forward.
void MBDPlayerForwardSet(s16 playerNo) {
    MBDVecForwardSet(&MBDGetPlayerStruct(playerNo)->player_obj->rot);
}

// Tilt and turn a model toward the camera.
void MBDModelFaceCamera(Object *obj) {
    Vec dir;
    Vec flatDir;

    HuVecSubtract(&dir, &gCameraList->pos, &obj->coords);
    HuVecCopyXYZ(&flatDir, dir.x, 0.0f, dir.z);
    obj->omObj1->rot.x = -MBDVecAngleBetweenGet(&dir, &flatDir);
    MBDVecDirGet(&obj->coords, &gCameraList->pos, &dir);
    obj->omObj1->rot.y = MBDVecAngleGet(&dir);
    obj->omObj1->rot.z = 0;
}

// Swap the board positions of two players.
void MBDPlayerMasuSwap(s16 playerNoOne, s16 playerNoTwo) {
    GW_PLAYER *playerOne = MBDGetPlayerStruct(playerNoOne);
    GW_PLAYER *playerTwo = MBDGetPlayerStruct(playerNoTwo);
    u8 prev_clink;
    u8 prev_cidx;
    u8 prev_nlink;
    u8 prev_nidx;
    u8 prev_blink;
    u8 prev_bidx;
    u8 prev_nnlink;
    u8 prev_nnidx;
    u8 prev_rev;

    prev_clink = playerOne->clink;
    playerOne->clink = playerTwo->clink;
    playerTwo->clink = prev_clink;
    prev_cidx = playerOne->cidx;
    playerOne->cidx = playerTwo->cidx;
    playerTwo->cidx = prev_cidx;
    prev_nlink = playerOne->nlink;
    playerOne->nlink = playerTwo->nlink;
    playerTwo->nlink = prev_nlink;
    prev_nidx = playerOne->nidx;
    playerOne->nidx = playerTwo->nidx;
    playerTwo->nidx = prev_nidx;
    prev_blink = playerOne->blink;
    playerOne->blink = playerTwo->blink;
    playerTwo->blink = prev_blink;
    prev_bidx = playerOne->bidx;
    playerOne->bidx = playerTwo->bidx;
    playerTwo->bidx = prev_bidx;
    prev_nnlink = playerOne->nnlink;
    playerOne->nnlink = playerTwo->nnlink;
    playerTwo->nnlink = prev_nnlink;
    prev_nnidx = playerOne->nnidx;
    playerOne->nnidx = playerTwo->nnidx;
    playerTwo->nnidx = prev_nnidx;
    prev_rev = playerOne->rev;
    prev_nnidx = playerTwo->rev;
    playerOne->rev = prev_nnidx;
    playerTwo->rev = prev_rev;
}

// Count all players' stars.
s16 MBDTotalStarGet(void) {
    s32 total = 0;
    s32 i;

    for (i = 0; i < 2; i++) {
        total += MBDGetPlayerStruct(i)->star;
    }
    return total;
}

// True with roughly the given percent chance.
s16 MBDRandCheck100(s8 percent) {
    u8 randByte = rand8();
    s32 chance = percent;
    return (randByte * 99 >> 8) < chance;
}

// Get the number of turns left.
s16 MBDTurnLeftGet(void) {
    GW_SYSTEM *system = &GwSystem;

    return system->total_turns - system->current_turn + 1;
}

// 1 if the stick is pushed at least this far.
s32 MBDPadStickTiltCheck(s16 padNo, f32 min) {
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

// Set the message speed from the option level.
void MBDMesSpeedLevelSet(s32 index) {
    MBDMesSpeedSet(mbdMesSpeedTbl[(s16)index]);
}

// Rotate a direction from one heading to another over a number of frames, optionally
// with two extra full turns.
void sMBDVecTurnProc(void) {
    UnkVecStruct *work = HuPrcCurrentGet()->user_data;
    s32 frames = work->frames;
    f32 angle = MBDVecAngleGet(&work->from);
    f32 step = MBDVecAngleGet(&work->to) - angle;
    f32 framesF;

    if (step < -180.0f) {
        step += 360.0f;
    }
    if (step > 180.0f) {
        step -= 360.0f;
    }

    framesF = (f32)frames;
    step = step / framesF;

    if (work->spinF != 0) {
        if (step >= 0.0f) {
            step += 720.0f / framesF;
        } else {
            step -= 720.0f / framesF;
        }
    }

    for (angle = 0.0f; work->frames != 0;) {
        HuVecCopy3F(work->out, &work->from);
        angle += step;
        MBDVecRotateY(work->out, angle);
        work->frames--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

// Start turning a direction over some frames.
Process *MBDVecTurnCreate(Vec *from, Vec *to, Vec *out, s32 frames) {
    Process *proc = omAddPrcObj(sMBDVecTurnProc, 0x4002U, 0, 0x80);
    UnkVecStruct *work = HuMemMemoryAlloc(proc->heap, sizeof(UnkVecStruct));

    proc->user_data = work;
    HuVecCopyXYZ(&work->from, from->x, 0.0f, from->z);
    HuVecCopyXYZ(&work->to, to->x, 0.0f, to->z);
    work->out = out;
    work->frames = frames;
    work->spinF = 0;
    return proc;
}

// Same, with two extra full turns on the way.
Process *MBDVecTurnSpinCreate(Vec *from, Vec *to, Vec *out, s32 frames) {
    Process *proc = omAddPrcObj(sMBDVecTurnProc, 0x4002U, 0, 0x80);
    UnkVecStruct *work = HuMemMemoryAlloc(proc->heap, sizeof(UnkVecStruct));

    proc->user_data = work;
    HuVecCopyXYZ(&work->from, from->x, 0.0f, from->z);
    HuVecCopyXYZ(&work->to, to->x, 0.0f, to->z);
    work->out = out;
    work->frames = frames;
    work->spinF = 1;
    return proc;
}

// Turn a player toward a space over a number of frames.
void MBDPlayerTurnToMasu(s16 playerNo, s32 frames, s16 masuAbsIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    Vec dir;

    HuVecSubtract(&dir, &MBDMasuGet(masuAbsIndex)->coords, &player->player_obj->coords);
    MBDVecNormalize(&dir);
    MBDVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, frames);
}

// Move a position in a straight line over a fixed number of frames.
void MBDPosMoveProc(omObjData *obj) {
    UnkProcess *work = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = work->interpolationTime;

    while (work->interpolationTime) {
        HuVecSubtract(work->out, &work->to, &work->from);
        HuVecMulScalar(work->out, 1.0f - ((1.0f / (f32)interpolationTime) * (f32)(work->interpolationTime - 1)), work->out);
        HuVecAdd(work->out, work->out, &work->from);
        work->interpolationTime--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

// Start moving a player to a position.
Process *MBDPlayerPosMoveCreate(Vec *from, Vec *to, Vec *outVec, s32 interpolationTime) {
    Process *interpolationProcess = omAddPrcObj(MBDPosMoveProc, 0x4002, 0, 0x50);
    UnkProcess *work = HuMemMemoryAlloc(interpolationProcess->heap, sizeof(UnkProcess));

    interpolationProcess->user_data = work;
    work->from = *from;
    work->to = *to;
    work->out = outVec;
    work->interpolationTime = interpolationTime;
    return interpolationProcess;
}

// given a playerNo and interpolation time, walks a player to the next space
void MBDPlayerPosMoveSet(s16 playerNo, s32 frames) {
    Vec from;
    Vec to;
    Vec dir;
    GW_PLAYER *player;
    Process *proc;

    player = MBDGetPlayerStruct(playerNo);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->clink, player->cidx), &from);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &to);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&from, &to, &dir);
    } else {
        MBDVecDirGet(&to, &from, &dir);
    }
    MBDVecTurnCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, frames);
    proc = MBDPlayerPosMoveCreate(&from, &to, &player->player_obj->coords, frames);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
}

// Does nothing.
void MBDStub1(void) {
}

// Move a position toward a target at a fixed speed, ending exactly on it.
void sMBDPosStepProc(void) {
    UnkVecStruct2 *work = HuPrcCurrentGet()->user_data;
    f32 speed = work->speed;
    Vec *target = &work->target;

    while (!(HuVecDistance(&work->pos, target) < speed)) {
        HuVecSubtract(work->out, target, &work->pos);
        MBDVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->pos);
        HuVecCopy3F(&work->pos, work->out);
        HuPrcVSleep();
    }

    HuVecCopy3F(work->out, &work->target);
    omDelPrcObj(NULL);
}

// Start moving a position to a target.
Process *MBDPosMoveCreate(Vec *from, Vec *to, Vec *out, f32 speed) {
    Process *proc;
    SnowmanMoveWork *work;

    proc = omAddPrcObj(sMBDPosStepProc, 0x4002, 0, 0x50);
    work = HuMemMemoryAlloc(proc->heap, sizeof(SnowmanMoveWork));
    proc->user_data = work;
    work->pos = *from;
    work->dest = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}

// Move a position in a straight line at a fixed speed.
void sMBDPosMoveLineProc(void) {
    SnowmanMoveWork *work = HuPrcCurrentGet()->user_data;
    s32 done = FALSE;
    f32 speed = work->speed;
    Vec *dest = &work->dest;

    while (TRUE) {
        HuVecSubtract(work->out, dest, &work->pos);
        MBDVecNormalize(work->out);
        HuVecMulScalar(work->out, speed, work->out);
        HuVecAdd(work->out, work->out, &work->pos);
        HuVecCopy3F(&work->pos, work->out);
        if (HuVecDistance(&work->pos, dest) < speed) {
            done = TRUE;
        }
        if (done) {
            break;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Like MBDPosMoveCreate, but the last move is a full step instead of stopping on the target.
Process *MBDPosMoveLineCreate(Vec *from, Vec *to, Vec *out, f32 speed) {
    Process *proc;
    SnowmanMoveWork *work;

    proc = omAddPrcObj(sMBDPosMoveLineProc, 0x4002, 0, 0x50);
    work = HuMemMemoryAlloc(proc->heap, sizeof(SnowmanMoveWork));
    proc->user_data = work;
    work->pos = *from;
    work->dest = *to;
    work->out = out;
    work->speed = speed;
    return proc;
}

// Walk a player to the next space at a fixed speed and wait.
void MBDPlayerPosStepSet(s16 playerNo, f32 speed) {
    Vec from;
    Vec to;
    GW_PLAYER *player;
    Process *proc;

    player = MBDGetPlayerStruct(playerNo);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->clink, player->cidx), &from);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &to);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&from, &to, &player->player_obj->rot);
    } else {
        MBDVecDirGet(&to, &from, &player->player_obj->rot);
    }
    proc = MBDPosMoveCreate(&from, &to, &player->player_obj->coords, speed);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
}

// Get the next path positions and direction of a player.
void MBDPlayerPathGet(s16 playerNo, Vec *cur, Vec *next, Vec *after, Vec *dir) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    s16 id;

    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->clink, player->cidx), cur);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), next);
    if (player->nnlink >= 0 && player->nnidx >= 0) {
        MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nnlink, player->nnidx), after);
    } else {
        if (!(player->rev & 1)) {
            id = MBDMasuLinkMasuIdGet(player->nlink, player->nidx + 1);
        } else {
            id = MBDMasuLinkMasuIdGet(player->nlink, player->nidx - 1);
        }
        MBDMasuPosGet(playerNo, id, after);
    }
    if (!(player->rev & 4)) {
        MBDVecDirGet(cur, next, dir);
    } else {
        MBDVecDirGet(next, cur, dir);
    }
}

// Walk the front partner along the path.
void sMBDPartnerFrontWalkProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    f32 *args = HuPrcCurrentGet()->user_data;
    s16 player = args[0];
    f32 speed = args[1];
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    Process *proc;
    Object *partner;
    f32 heading;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 0);
    if (!(gwPlayer->rev & 4)) {
        HuVecCopy3F(&from, &partner->coords);
        HuVecCopy3F(&to, &mid);
        HuVecCopy3F(&partner->rot, &dir);
    } else {
        MBDVecDirGet(&gwPlayer->player_obj->coords, &partner->coords, &partner->rot);
        HuVecCopy3F(&from, &partner->coords);
        HuVecCopy3F(&to, &start);
    }
    HuPrcChildLink(proc, MBDPosMoveLineCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    if (gwPlayer->rev & 4) {
        heading = MBDVecAngleGet(&dir);
    } else {
        MBDVecDirGet(&mid, &end, &dir);
        heading = MBDVecAngleGet(&dir);
    }
    angle = heading + 0.0f;
    to.x = sindf(angle) * 12.0f + mid.x;
    to.z = cosdf(angle) * 12.0f + mid.z;
    to.y = mid.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPosMoveCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start the front partner walking.
Process *MBDPartnerFrontWalkCreate(s16 playerNo, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerFrontWalkProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->speed = speed;
    return process;
}

// Walk the back partner along the path.
void sMBDPartnerBackWalkProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    f32 *args = HuPrcCurrentGet()->user_data;
    s16 player = args[0];
    f32 speed = args[1];
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    Process *proc;
    Object *partner;
    f32 heading;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 1);
    if (!(gwPlayer->rev & 4)) {
        MBDVecDirGet(&partner->coords, &gwPlayer->player_obj->coords, &partner->rot);
        HuVecCopy3F(&from, &partner->coords);
        HuVecCopy3F(&to, &start);
    } else {
        HuVecCopy3F(&partner->rot, &dir);
        HuVecCopy3F(&from, &partner->coords);
        HuVecCopy3F(&to, &mid);
    }
    HuPrcChildLink(proc, MBDPosMoveLineCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    if (!(gwPlayer->rev & 4)) {
        heading = MBDVecAngleGet(&dir);
    } else {
        MBDVecDirGet(&end, &mid, &dir);
        heading = MBDVecAngleGet(&dir);
    }
    angle = heading + 180.0f;
    to.x = sindf(angle) * 12.0f + mid.x;
    to.z = cosdf(angle) * 12.0f + mid.z;
    to.y = mid.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPosMoveCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start the back partner walking.
Process *MBDPartnerBackWalkCreate(s16 playerNo, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerBackWalkProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->speed = speed;
    return process;
}

// Walk a player and partners one space.
void MBDPlayerWalkExec(s16 playerNo, f32 speed) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    Process *proc = HuPrcCurrentGet();

    if (player->stats.partners.frontID != -1) {
        HuPrcChildLink(proc, MBDPartnerFrontWalkCreate(playerNo, speed));
    }
    if (player->stats.partners.backID != -1) {
        HuPrcChildLink(proc, MBDPartnerBackWalkCreate(playerNo, speed));
    }
    MBDPlayerPosStepSet(playerNo, speed);
    player->nnlink = -1;
    player->nnidx = -1;
}

// Set the player's position on the space links (current, next and previous).
void MBDMoveMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(playerNo);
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

// Advance the player's path links by one space.
void MBDMoveNextMasuSet(s16 playerNo, s16 link, s16 idx) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    if (link > -1) {
        player->nlink = link;
    }
    if (idx > -1) {
        player->nidx = idx;
    }
}

// Make the current player walk in reverse.
void MBDPlayerRevFlagSet(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    player->rev |= 1;
}

// Make the current player walk forward.
void MBDPlayerRevFlagClear(void) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(-1);
    player->rev &= 0xFE;
}

// Turn a player along the path.
void MBDPlayerRotReset(s32 playerNo) {
    Vec from;
    Vec to;
    GW_PLAYER *player;
    s16 id;

    player = MBDGetPlayerStruct(playerNo);
    id = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
    MBDMasuPosGet(playerNo, id, &from);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &to);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&from, &to, &player->player_obj->rot);
    } else {
        MBDVecDirGet(&to, &from, &player->player_obj->rot);
    }
}

// Get the partners' offsets from the player.
void MBDPartnerOfsGet(s32 playerIndex, Vec *frontDir, Vec *backDir) {
    Vec start;
    Vec mid;
    Vec end;
    Vec dir;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    s16 playerNo = playerIndex;

    MBDPlayerPathGet(playerNo, &start, &mid, &end, &dir);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->blink, player->bidx), &end);
    if (!(player->rev & 4)) {
        f32 frontAngle;
        f32 backAngle;

        MBDVecDirGet(&start, &mid, &dir);
        frontAngle = MBDVecAngleGet(&dir) + 0.0f;
        frontDir->x = sindf(frontAngle) * 12.0f;
        frontDir->z = cosdf(frontAngle) * 12.0f;
        frontDir->y = 0.0f;
        MBDVecDirGet(&end, &start, &dir);
        backAngle = MBDVecAngleGet(&dir) + 180.0f;
        backDir->x = sindf(backAngle) * 12.0f;
        backDir->z = cosdf(backAngle) * 12.0f;
        backDir->y = 0.0f;
    } else {
        f32 frontAngle;
        f32 backAngle;

        MBDVecDirGet(&start, &end, &dir);
        frontAngle = MBDVecAngleGet(&dir) + 0.0f;
        frontDir->x = sindf(frontAngle) * 12.0f;
        frontDir->z = cosdf(frontAngle) * 12.0f;
        frontDir->y = 0.0f;
        MBDVecDirGet(&mid, &start, &dir);
        backAngle = MBDVecAngleGet(&dir) + 180.0f;
        backDir->x = sindf(backAngle) * 12.0f;
        backDir->z = cosdf(backAngle) * 12.0f;
        backDir->y = 0.0f;
    }
}

// Get the directions to the next and previous spaces.
void MBDPlayerPathDirGet(s32 playerIndex, Vec *frontDir, Vec *backDir) {
    Vec start;
    Vec mid;
    Vec end;
    Vec dir;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    s16 playerNo = playerIndex;

    MBDPlayerPathGet(playerNo, &start, &mid, &end, &dir);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->blink, player->bidx), &end);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&start, &mid, frontDir);
        MBDVecDirGet(&end, &start, backDir);
    } else {
        MBDVecDirGet(&start, &end, frontDir);
        MBDVecDirGet(&mid, &start, backDir);
    }
}

// Place the partners beside the player.
void MBDPartnerPosSet(s32 playerIndex) {
    Vec frontOfs;
    Vec backOfs;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Object *partner;

    MBDPartnerOfsGet(playerIndex, &frontOfs, &backOfs);

    if (player->stats.partners.frontID != PARTNER_NONE) {
        partner = MBDGetPlayerPartnerRef(playerIndex, PARTNER_FRONT);
        HuVecCopy3F(&partner->coords, &player->player_obj->coords);
        HuVecAdd(&partner->coords, &partner->coords, &frontOfs);
        MBDVecNormalize(&frontOfs);
        HuVecCopy3F(&partner->rot, &frontOfs);
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        partner = MBDGetPlayerPartnerRef(playerIndex, PARTNER_BACK);
        HuVecCopy3F(&partner->coords, &player->player_obj->coords);
        HuVecAdd(&partner->coords, &partner->coords, &backOfs);
        MBDVecNormalize(&backOfs);
        MBDVecRotateY(&backOfs, 180.0f);
        HuVecCopy3F(&partner->rot, &backOfs);
    }
}

// Turn and move the front partner into place.
void sMBDPartnerFrontJoinProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    s32 *args = HuPrcCurrentGet()->user_data;
    s32 time = args[1];
    s16 player = args[0];
    Process *proc;
    Object *partner;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 0);
    MBDVecDirGet(&start, &mid, &dir);
    angle = MBDVecAngleGet(&dir) + 0.0f;
    to.x = sindf(angle) * 12.0f + start.x;
    to.z = cosdf(angle) * 12.0f + start.z;
    to.y = start.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPlayerPosMoveCreate(&from, &to, &partner->coords, time));
    MBDObjJumpStart(partner, 5.0f, -5.0f / (time / 2));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start that movement.
Process *MBDPartnerFrontJoinCreate(s16 playerNo, s32 time) {
    Process *process = omAddPrcObj(sMBDPartnerFrontJoinProc, 0x4003, 0, 0x40);
    NameEventArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NameEventArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->time = time;
    return process;
}

// Step the front partner into place.
void sMBDPartnerFrontStepProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    f32 *args = HuPrcCurrentGet()->user_data;
    s16 player = args[0];
    f32 speed = args[1];
    Process *proc;
    Object *partner;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 0);
    MBDVecDirGet(&start, &mid, &dir);
    angle = MBDVecAngleGet(&dir) + 0.0f;
    to.x = sindf(angle) * 12.0f + start.x;
    to.z = cosdf(angle) * 12.0f + start.z;
    to.y = start.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPosMoveCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start that step.
Process *MBDPartnerFrontStepCreate(s16 playerNo, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerFrontStepProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->speed = speed;
    return process;
}

// Start the front partner returning, at once or walking.
Process *MBDPartnerFrontReturnCreate(s32 player, s32 instant) {
    Process *process = NULL;

    if (MBDGetPlayerStruct(player)->stats.partners.frontID != -1) {
        if (instant) {
            process = MBDPartnerFrontJoinCreate(player, 15);
        } else {
            process = MBDPartnerFrontStepCreate(player, 3.0f);
        }
    }
    return process;
}

// Return the front partner and wait.
void MBDPartnerFrontReturnExec(s32 playerNo) {
    Process *process;

    if (GwSystem.current_board_index == 3) {
        process = MBDPartnerFrontReturnCreate(playerNo, 1);
    } else {
        process = MBDPartnerFrontReturnCreate(playerNo, 0);
    }
    if (process != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), process);
        HuPrcChildWait();
    }
}

// Turn and move the back partner into place.
void sMBDPartnerBackJoinProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    s32 *args = HuPrcCurrentGet()->user_data;
    s16 player = args[0];
    s32 time = args[1];
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    Process *proc;
    Object *partner;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    MBDMasuPosGet(player, MBDMasuLinkMasuIdGet(gwPlayer->blink, gwPlayer->bidx), &end);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 1);
    MBDVecDirGet(&end, &start, &dir);
    angle = MBDVecAngleGet(&dir) + 180.0f;
    to.x = sindf(angle) * 12.0f + start.x;
    to.z = cosdf(angle) * 12.0f + start.z;
    to.y = start.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPlayerPosMoveCreate(&from, &to, &partner->coords, time));
    MBDObjJumpStart(partner, 5.0f, -5.0f / (time / 2));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start that movement.
Process *MBDPartnerBackJoinCreate(s16 playerNo, s32 time) {
    Process *process = omAddPrcObj(sMBDPartnerBackJoinProc, 0x4003, 0, 0x40);
    NamePrcArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->time = time;
    return process;
}

// Step the back partner into place.
void sMBDPartnerBackStepProc(void) {
    Vec start;
    Vec mid;
    Vec end;
    Vec from;
    Vec to;
    Vec dir;
    f32 *args = HuPrcCurrentGet()->user_data;
    s16 player = args[0];
    f32 speed = args[1];
    GW_PLAYER *gwPlayer = MBDGetPlayerStruct(player);
    Process *proc;
    Object *partner;
    f32 angle;

    MBDPlayerPathGet(player, &start, &mid, &end, &dir);
    MBDMasuPosGet(player, MBDMasuLinkMasuIdGet(gwPlayer->blink, gwPlayer->bidx), &end);
    proc = HuPrcCurrentGet();
    partner = MBDGetPlayerPartnerRef(player, 1);
    MBDVecDirGet(&end, &start, &dir);
    angle = MBDVecAngleGet(&dir) + 180.0f;
    to.x = sindf(angle) * 12.0f + start.x;
    to.z = cosdf(angle) * 12.0f + start.z;
    to.y = start.y;
    HuVecCopy3F(&from, &partner->coords);
    HuVecCopy3F(&partner->rot, &dir);
    HuPrcChildLink(proc, MBDPosMoveCreate(&from, &to, &partner->coords, speed));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start that step.
Process *MBDPartnerBackStepCreate(s16 playerNo, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerBackStepProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->playerNo = playerNo;
    args->speed = speed;
    return process;
}

// Start the back partner returning, at once or walking.
Process *MBDPartnerBackReturnCreate(s32 player, s32 instant) {
    Process *process = NULL;

    if (MBDGetPlayerStruct(player)->stats.partners.backID != -1) {
        if (instant) {
            process = MBDPartnerBackJoinCreate(player, 15);
        } else {
            process = MBDPartnerBackStepCreate(player, 3.0f);
        }
    }
    return process;
}

// Return the back partner and wait.
void MBDPartnerBackReturnExec(s32 playerNo) {
    Process *process;

    if (GwSystem.current_board_index == 3) {
        process = MBDPartnerBackReturnCreate(playerNo, 1);
    } else {
        process = MBDPartnerBackReturnCreate(playerNo, 0);
    }
    if (process != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), process);
        HuPrcChildWait();
    }
}
