#include "common.h"
#include "ovl_81.h"

SpaceData *MBDMasuGet(s16 spaceIdx);

typedef struct UnkVecStruct2 {
    Vec unk_00;
    Vec coords; //?
    Vec *unk_18;
    f32 unk_1C;
} UnkVecStruct2; // sizeof 0x20

void MBDMasuPosGet(s16 playerNo, s16 spaceIdx, Vec *out);

GW_PLAYER *MBDGetPlayerStruct(s32 playerNo);

f32 MBDVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);
f32 MBDVecAngleGet(Vec *arg0);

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
    /* 0x00 */ Vec vec1;
    /* 0x0C */ Vec vec2;
    /* 0x18 */ Vec *outVec;
    /* 0x1C */ s32 interpolationTime;
} UnkProcess;

void MBDPlayerPathGet(s16, Vec *, Vec *, Vec *, Vec *);

void MBDObjJumpStart(Object *, f32, f32);

s16 MBDMasuLinkMasuIdGet(u16, u16);

typedef struct UnkVecStruct {
    Vec unk_00;
    Vec coords; //?
    Vec *unk_18;
    s32 unk_1C;
    s32 unk_20;
} UnkVecStruct; // sizeof 0x24
void sMBDVecTurnProc(void);

extern s32 mbdMesSpeedTbl[];
void MBDMesSpeedSet(s32 arg0);

typedef struct NameEventArgs {
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 arg;
    /* 0x08 */ char unk08[8];
} NameEventArgs;
void sMBDPartnerFrontJoinProc(void);

Process *MBDPartnerFrontReturnCreate(s32, s32);

Process *MBDPartnerBackReturnCreate(s32, s32);

typedef struct NamePrcArgs {
    /* 0x00 */ s32 arg0;
    /* 0x04 */ s32 arg1;
    /* 0x08 */ char unk08[8];
} NamePrcArgs; // sizeof 0x10
void sMBDPartnerBackJoinProc(void);

typedef struct NamePrcFloatArgs {
    /* 0x00 */ f32 value;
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
void MBDVecDirGet(Vec *arg0, Vec *arg1, Vec *arg2) {
    HuVecSubtract(arg2, arg1, arg0);
    MBDVecNormalize(arg2);
}

// Make a player face a point.
void MBDPlayerDirPosSet(s16 playerIdx, Vec *arg1) {
    Object *playerObj;

    playerObj = MBDGetPlayerStruct(playerIdx)->player_obj;
    MBDVecDirGet(&playerObj->coords, arg1, &playerObj->rot);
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

// Tilt and turn a model towards the camera.
void MBDModelFaceCamera(Object *obj) {
    Vec sp10;
    Vec sp20;

    HuVecSubtract(&sp10, &gCameraList->pos, &obj->coords);
    HuVecCopyXYZ(&sp20, sp10.x, 0.0f, sp10.z);
    obj->omObj1->rot.x = -MBDVecAngleBetweenGet(&sp10, &sp20);
    MBDVecDirGet(&obj->coords, &gCameraList->pos, &sp10);
    obj->omObj1->rot.y = MBDVecAngleGet(&sp10);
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
s16 MBDRandCheck100(s8 arg0) {
    u8 randByte = rand8();
    s32 chance = arg0;
    return (randByte * 99 >> 8) < chance;
}

// Get the number of turns left.
s16 MBDTurnLeftGet(void) {
    GW_SYSTEM *system = &GwSystem;

    return system->total_turns - system->current_turn + 1;
}

// 1 if the stick is pushed at least this far.
s32 MBDPadStickTiltCheck(s16 arg0, f32 arg1) {
    Vec sp10;
    s32 var_v0;

    sp10.x = D_800CBB6E_main[arg0];
    sp10.y = 0.0f;
    sp10.z = D_800D20A1_main[arg0];

    if (!(arg1 <= HuVecGetLength3F(&sp10))) {
        var_v0 = 0;
    } else {
        var_v0 = 1;
    }
    return var_v0;
}

// Set the message speed from the option level.
void MBDMesSpeedLevelSet(s32 index) {
    MBDMesSpeedSet(mbdMesSpeedTbl[(s16)index]);
}

// Rotate a direction from one heading to another over a number of frames, optionally
// with two extra full turns.
void sMBDVecTurnProc(void) {
    UnkVecStruct *temp_s0 = HuPrcCurrentGet()->user_data;
    s32 temp_s1 = temp_s0->unk_1C;
    f32 var_f22 = MBDVecAngleGet(&temp_s0->unk_00);
    f32 var_f20 = MBDVecAngleGet(&temp_s0->coords) - var_f22;
    f32 temp_f2;

    if (var_f20 < -180.0f) {
        var_f20 += 360.0f;
    }
    if (var_f20 > 180.0f) {
        var_f20 -= 360.0f;
    }

    temp_f2 = (f32)temp_s1;
    var_f20 = var_f20 / temp_f2;

    if (temp_s0->unk_20 != 0) {
        if (var_f20 >= 0.0f) {
            var_f20 += 720.0f / temp_f2;
        } else {
            var_f20 -= 720.0f / temp_f2;
        }
    }

    for (var_f22 = 0.0f; temp_s0->unk_1C != 0;) {
        HuVecCopy3F(temp_s0->unk_18, &temp_s0->unk_00);
        var_f22 += var_f20;
        MBDVecRotateY(temp_s0->unk_18, var_f22);
        temp_s0->unk_1C--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

// Start turning a direction over some frames.
Process *MBDVecTurnCreate(Vec *arg0, Vec *arg1, Vec *arg2, s32 arg3) {
    Process *temp_v0 = omAddPrcObj(sMBDVecTurnProc, 0x4002U, 0, 0x80);
    UnkVecStruct *temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkVecStruct));

    temp_v0->user_data = temp_v0_2;
    HuVecCopyXYZ(&temp_v0_2->unk_00, arg0->x, 0.0f, arg0->z);
    HuVecCopyXYZ(&temp_v0_2->coords, arg1->x, 0.0f, arg1->z);
    temp_v0_2->unk_18 = arg2;
    temp_v0_2->unk_1C = arg3;
    temp_v0_2->unk_20 = 0;
    return temp_v0;
}

// Same, applied through the model matrix.
Process *MBDVecTurnMtxCreate(Vec *arg0, Vec *arg1, Vec *arg2, s32 arg3) {
    Process *temp_v0 = omAddPrcObj(sMBDVecTurnProc, 0x4002U, 0, 0x80);
    UnkVecStruct *temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(UnkVecStruct));

    temp_v0->user_data = temp_v0_2;
    HuVecCopyXYZ(&temp_v0_2->unk_00, arg0->x, 0.0f, arg0->z);
    HuVecCopyXYZ(&temp_v0_2->coords, arg1->x, 0.0f, arg1->z);
    temp_v0_2->unk_18 = arg2;
    temp_v0_2->unk_1C = arg3;
    temp_v0_2->unk_20 = 1;
    return temp_v0;
}

// Turn a player towards a space over a number of frames.
void MBDPlayerTurnToMasu(s16 playerNo, s32 arg1, s16 masuAbsIndex) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    Vec sp10;

    HuVecSubtract(&sp10, &MBDMasuGet(masuAbsIndex)->coords, &player->player_obj->coords);
    MBDVecNormalize(&sp10);
    MBDVecTurnCreate(&player->player_obj->rot, &sp10, &player->player_obj->rot, arg1);
}

// Move a position in a straight line over a fixed number of frames.
void MBDPosMoveProc(omObjData *obj) {
    UnkProcess *temp_s0 = HuPrcCurrentGet()->user_data;
    s32 interpolationTime = temp_s0->interpolationTime;

    while (temp_s0->interpolationTime) {
        HuVecSubtract(temp_s0->outVec, &temp_s0->vec2, &temp_s0->vec1);
        HuVecMulScalar(temp_s0->outVec, 1.0f - ((1.0f / (f32)interpolationTime) * (f32)(temp_s0->interpolationTime - 1)), temp_s0->outVec);
        HuVecAdd(temp_s0->outVec, temp_s0->outVec, &temp_s0->vec1);
        temp_s0->interpolationTime--;
        HuPrcVSleep();
    }

    omDelPrcObj(NULL);
}

// Start moving a player to a position.
Process *MBDPlayerPosMoveCreate(Vec *arg0, Vec *arg1, Vec *outVec, s32 interpolationTime) {
    Process *interpolationProcess = omAddPrcObj(MBDPosMoveProc, 0x4002, 0, 0x50);
    UnkProcess *temp_v0_2 = HuMemMemoryAlloc(interpolationProcess->heap, sizeof(UnkProcess));

    interpolationProcess->user_data = temp_v0_2;
    temp_v0_2->vec1 = *arg0;
    temp_v0_2->vec2 = *arg1;
    temp_v0_2->outVec = outVec;
    temp_v0_2->interpolationTime = interpolationTime;
    return interpolationProcess;
}

// given a playerNo and interpolation time, walks a player to the next space
void MBDPlayerPosMoveSet(s16 arg0, s32 arg1) {
    Vec sp10;
    Vec sp20;
    Vec sp30;
    GW_PLAYER *player;
    Process *proc;

    player = MBDGetPlayerStruct(arg0);
    MBDMasuPosGet(arg0, MBDMasuLinkMasuIdGet(player->clink, player->cidx), &sp10);
    MBDMasuPosGet(arg0, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &sp20);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&sp10, &sp20, &sp30);
    } else {
        MBDVecDirGet(&sp20, &sp10, &sp30);
    }
    MBDVecTurnCreate(&player->player_obj->rot, &sp30, &player->player_obj->rot, arg1);
    proc = MBDPlayerPosMoveCreate(&sp10, &sp20, &player->player_obj->coords, arg1);
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
}

// Does nothing.
void MBDStub1(void) {
}

// Move a position towards a target at a fixed speed, ending exactly on it.
void sMBDPosStepProc(void) {
    UnkVecStruct2 *temp_s0 = HuPrcCurrentGet()->user_data;
    f32 temp_f20 = temp_s0->unk_1C;
    Vec *temp_s1 = &temp_s0->coords;

    while (!(HuVecDistance(&temp_s0->unk_00, temp_s1) < temp_f20)) {
        HuVecSubtract(temp_s0->unk_18, temp_s1, &temp_s0->unk_00);
        MBDVecNormalize(temp_s0->unk_18);
        HuVecMulScalar(temp_s0->unk_18, temp_f20, temp_s0->unk_18);
        HuVecAdd(temp_s0->unk_18, temp_s0->unk_18, &temp_s0->unk_00);
        HuVecCopy3F(&temp_s0->unk_00, temp_s0->unk_18);
        HuPrcVSleep();
    }

    HuVecCopy3F(temp_s0->unk_18, &temp_s0->coords);
    omDelPrcObj(NULL);
}

// Start moving a position to a target.
Process *MBDPosMoveCreate(Vec *arg0, Vec *arg1, Vec *out, f32 speed) {
    Process *temp_v0;
    SnowmanMoveWork *temp_v0_2;

    temp_v0 = omAddPrcObj(sMBDPosStepProc, 0x4002, 0, 0x50);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(SnowmanMoveWork));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->pos = *arg0;
    temp_v0_2->dest = *arg1;
    temp_v0_2->out = out;
    temp_v0_2->speed = speed;
    return temp_v0;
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

// Like MBDPosStepCreate, but the last move is a full step instead of stopping on the target.
Process *MBDPosMoveLineCreate(Vec *arg0, Vec *arg1, Vec *out, f32 speed) {
    Process *temp_v0;
    SnowmanMoveWork *temp_v0_2;

    temp_v0 = omAddPrcObj(sMBDPosMoveLineProc, 0x4002, 0, 0x50);
    temp_v0_2 = HuMemMemoryAlloc(temp_v0->heap, sizeof(SnowmanMoveWork));
    temp_v0->user_data = temp_v0_2;
    temp_v0_2->pos = *arg0;
    temp_v0_2->dest = *arg1;
    temp_v0_2->out = out;
    temp_v0_2->speed = speed;
    return temp_v0;
}

// Walk a player to the next space at a fixed speed and wait.
void MBDPlayerPosStepSet(s16 arg0, f32 arg1) {
    Vec sp10;
    Vec sp20;
    GW_PLAYER *player;
    Process *proc;

    player = MBDGetPlayerStruct(arg0);
    MBDMasuPosGet(arg0, MBDMasuLinkMasuIdGet(player->clink, player->cidx), &sp10);
    MBDMasuPosGet(arg0, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &sp20);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&sp10, &sp20, &player->player_obj->rot);
    } else {
        MBDVecDirGet(&sp20, &sp10, &player->player_obj->rot);
    }
    proc = MBDPosMoveCreate(&sp10, &sp20, &player->player_obj->coords, arg1);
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
Process *MBDPartnerFrontWalkCreate(s16 value, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerFrontWalkProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->value = value;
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
Process *MBDPartnerBackWalkCreate(s16 value, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerBackWalkProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->value = value;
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
void MBDMoveNextMasuSet(s16 playerNo, s16 arg1, s16 arg2) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    if (arg1 > -1) {
        player->nlink = arg1;
    }
    if (arg2 > -1) {
        player->nidx = arg2;
    }
}

// Make the current player walk in reverse.
void MBDPlayerRevFlagSet(void) {
    GW_PLAYER *temp_v0;

    temp_v0 = MBDGetPlayerStruct(-1);
    temp_v0->rev |= 1;
}

// Make the current player walk forward.
void MBDPlayerRevFlagClear(void) {
    GW_PLAYER *temp_v0;

    temp_v0 = MBDGetPlayerStruct(-1);
    temp_v0->rev &= 0xFE;
}

// Turn a player along the path.
void MBDPlayerRotReset(s32 arg0) {
    Vec sp10;
    Vec sp20;
    GW_PLAYER *player;
    s16 id;

    player = MBDGetPlayerStruct(arg0);
    id = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
    MBDMasuPosGet(arg0, id, &sp10);
    MBDMasuPosGet(arg0, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &sp20);
    if (!(player->rev & 4)) {
        MBDVecDirGet(&sp10, &sp20, &player->player_obj->rot);
    } else {
        MBDVecDirGet(&sp20, &sp10, &player->player_obj->rot);
    }
}

// Get where the partners stand beside the player.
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
    Vec sp10;
    Vec sp20;
    GW_PLAYER *player = MBDGetPlayerStruct(playerIndex);
    Object *partner;

    MBDPartnerOfsGet(playerIndex, &sp10, &sp20);

    if (player->stats.partners.frontID != PARTNER_NONE) {
        partner = MBDGetPlayerPartnerRef(playerIndex, PARTNER_FRONT);
        HuVecCopy3F(&partner->coords, &player->player_obj->coords);
        HuVecAdd(&partner->coords, &partner->coords, &sp10);
        MBDVecNormalize(&sp10);
        HuVecCopy3F(&partner->rot, &sp10);
    }

    if (player->stats.partners.backID != PARTNER_NONE) {
        partner = MBDGetPlayerPartnerRef(playerIndex, PARTNER_BACK);
        HuVecCopy3F(&partner->coords, &player->player_obj->coords);
        HuVecAdd(&partner->coords, &partner->coords, &sp20);
        MBDVecNormalize(&sp20);
        MBDVecRotateY(&sp20, 180.0f);
        HuVecCopy3F(&partner->rot, &sp20);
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
Process *MBDPartnerFrontJoinCreate(s16 id, s32 arg) {
    Process *process = omAddPrcObj(sMBDPartnerFrontJoinProc, 0x4003, 0, 0x40);
    NameEventArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NameEventArgs));

    process->user_data = args;
    args->id = id;
    args->arg = arg;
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
Process *MBDPartnerFrontStepCreate(s16 value, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerFrontStepProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->value = value;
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
void MBDPartnerFrontReturnExec(s32 arg0) {
    Process *process;

    if (GwSystem.current_board_index == 3) {
        process = MBDPartnerFrontReturnCreate(arg0, 1);
    } else {
        process = MBDPartnerFrontReturnCreate(arg0, 0);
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
    s32 speed = args[1];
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
    HuPrcChildLink(proc, MBDPlayerPosMoveCreate(&from, &to, &partner->coords, speed));
    MBDObjJumpStart(partner, 5.0f, -5.0f / (speed / 2));
    HuPrcChildWait();
    omDelPrcObj(NULL);
}

// Start that movement.
Process *MBDPartnerBackJoinCreate(s16 arg0, s32 arg1) {
    Process *process = omAddPrcObj(sMBDPartnerBackJoinProc, 0x4003, 0, 0x40);
    NamePrcArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcArgs));

    process->user_data = args;
    args->arg0 = arg0;
    args->arg1 = arg1;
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
Process *MBDPartnerBackStepCreate(s16 value, f32 speed) {
    Process *process = omAddPrcObj(sMBDPartnerBackStepProc, 0x4003, 0, 0x40);
    NamePrcFloatArgs *args = HuMemMemoryAlloc(process->heap, sizeof(NamePrcFloatArgs));

    process->user_data = args;
    args->value = value;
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
void MBDPartnerBackReturnExec(s32 arg0) {
    Process *process;

    if (GwSystem.current_board_index == 3) {
        process = MBDPartnerBackReturnCreate(arg0, 1);
    } else {
        process = MBDPartnerBackReturnCreate(arg0, 0);
    }
    if (process != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), process);
        HuPrcChildWait();
    }
}
