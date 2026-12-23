#include "common.h"
#include "ovl_81.h"

typedef struct Name81Slot {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
} Name81Slot;

typedef struct Name81Alloc {
    /* 0x00 */ s32 obj;
    /* 0x04 */ u16 num;
    /* 0x06 */ u16 idx;
    /* 0x08 */ f32 speed;
    /* 0x0C */ Vec *points;
} Name81Alloc; // sizeof 0x10

extern s32 D_800A12C4_main;
extern s32 D_800A12C0_main;
extern s32 mbdChoicePlayerNum;
extern UnkBoard mbdMotionEndShiftObjs[16];
extern u16 D_800D5558_main[];
extern Name81Slot mbdLandSlots[];

void sMBDWinComWaitNextSet(s32);
void sMBDWinInputExec(s32, s32, s32);
void sMBDWinPairInputExec(s32, s32, s32, s32);
void sMBDWinAnyInputExec(s32, s32);
s32 MBDObjJumpCheck(Object *obj);
static void sMBDMotionEndShiftMain(omObjData *obj);
s32 sMBDObjMoveStepMain(s32, Vec *, f32, s32);
s32 MBDMotionCheck(void *);
void Hu3DModelHookSet(s16, s16, s32);
void Hu3DModelAttrChange(s16, s32, s32);
f32 MBDVecAngleGet(Vec *vec);
void MBDVecDirGet(Vec *, Vec *, Vec *);
f32 MBDVecAngleGet(Vec *);

// Set the message speed.
void MBDMesSpeedSet(s32 speed) {
    D_800A12C4_main = speed;
    sMBDWinComWaitNextSet(speed);
}

// Get the message speed.
s32 MBDMesSpeedGet(void) {
    return D_800A12C4_main;
}

// Set how long a computer player waits before the next window.
void sMBDWinComWaitNextSet(s32 wait) {
    D_800A12C0_main = wait;
}

// Wait for one player to close the window.
void MBDWinInputWait(s32 winId, s32 playerNo) {
    sMBDWinInputExec(winId, playerNo, 0);
}

// Wait for one player while the text prints.
void MBDWinInputTextWait(s32 winId, s32 playerNo) {
    sMBDWinInputExec(winId, playerNo, 1);
}

// Let one player (or the computer) answer a window.
void sMBDWinInputExec(s32 winId, s32 playerNo, s32 textF) {
    s16 inputs[MB_MAX_PLAYERS];
    s32 hasCom = 0;
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 unused;
    s32 i;

    hasCom = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == playerNo) {
            if (GwPlayer[i].stat & 1) {
                hasCom = 1;
                inputs[GwPlayer[i].pad] = -0x8000;
            } else {
                HuWinPadMaskSet(winId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (hasCom != 0) {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
    } else {
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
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

// Wait for either of two players to close the window.
void MBDWinPairInputWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBDWinPairInputExec(winId, playerNo1, playerNo2, 0);
}

// Wait for either of two players while the text prints.
void MBDWinPairInputTextWait(s32 winId, s32 playerNo1, s32 playerNo2) {
    sMBDWinPairInputExec(winId, playerNo1, playerNo2, 1);
}

// The same, for a window that either of two players can answer.
void sMBDWinPairInputExec(s32 winId, s32 playerNo1, s32 playerNo2, s32 textF) {
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 humanMask;
    s32 i;

    humanMask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i == playerNo1) || (i == playerNo2)) {
            if (GwPlayer[i].stat & 1) {
                inputs[GwPlayer[i].pad] = -0x8000;
            } else {
                humanMask |= padBits[GwPlayer[i].pad];
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (humanMask) {
        HuWinPadMaskSet(winId, humanMask);
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
    } else {
        HuWinAttrChange(winId, 2, 2);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
        HuWinComKeyWait(inputs[0], inputs[1], inputs[2], inputs[3], D_800A12C0_main);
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

// Wait for any player to close the window.
void MBDWinAnyInputWait(s32 winId) {
    sMBDWinAnyInputExec(winId, 0);
}

// Let a player pick a choice in a window.
void MBDPlayerChoiceExec(s32 winId) {
    sMBDWinAnyInputExec(winId, 1);
}

// Set how many players, counted from the first, can answer a choice window.
void MBDChoicePlayerNumSet(s32 playerNum) {
    mbdChoicePlayerNum = playerNum;
}

// Wait on a window that any of the human players can answer.
void sMBDWinAnyInputExec(s32 winId, s32 textF) {
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 humanMask;
    s32 i;

    humanMask = 0;
    for (i = 0; i < mbdChoicePlayerNum; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }

    if (i == mbdChoicePlayerNum) {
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
        for (i = 0; i < mbdChoicePlayerNum; i++) {
            if (GwPlayer[i].stat & 1) {
                inputs[GwPlayer[i].pad] = 0;
            } else {
                humanMask |= padBits[GwPlayer[i].pad];
                inputs[GwPlayer[i].pad] = -1;
            }
        }
        HuWinPadMaskSet(winId, humanMask);
        HuWinComKeyGet(inputs[0], inputs[1], inputs[2], inputs[3]);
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

// Wait for the choice in a window.
void MBDDlgWinChoiceWait(s32 winId) {
    HuWinPadMaskSet(winId, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    while ((HuWinStatGet(winId)) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Start a jump with the given speed and gravity.
void MBDObjJumpStart(Object *obj, f32 speed, f32 gravity) {
    obj->velocity.y = speed;
    obj->velocity.z = gravity;
}

// Return 1 while an object is jumping.
s32 MBDObjJumpCheck(Object *obj) {
    if (obj->velocity.z == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

// Wait until an object lands.
void MBDObjJumpWait(Object *obj) {
    while (MBDObjJumpCheck(obj) != 0) {
        HuPrcVSleep();
    }
}

// Clear the landing slots. Nothing calls this.
void MBDLandSlotClear(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbdLandSlots[i].unk00 = 0;
        mbdLandSlots[i].unk04 = 0;
    }
}

// Cancel every waiting motion change. Nothing calls this.
void MBDMotionEndShiftKillAll(void) {
    UnkBoard *follow;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdMotionEndShiftObjs); i++) {
        follow = &mbdMotionEndShiftObjs[i];
        if (follow->unk_08 != NULL) {
            omDelObj(follow->unk_08);
            follow->unk_08 = NULL;
        }
    }
}

// When the current motion ends, blend to the stored next motion.
void sMBDMotionEndShiftMain(omObjData *obj) {
    UnkBoard *follow;

    follow = &mbdMotionEndShiftObjs[obj->work[0]];
    if (HmfModelData[follow->unk_04->omObj1->model[0]].unk40 ==
        D_800CCF58_main[HmfModelData[follow->unk_04->omObj1->model[0]].unk02].unk02) {
        MBDMotionShiftSet(follow->unk_04, follow->unk_00, 0, 0xA, (u16)follow->unk_02);
        follow->unk_04 = NULL;
        follow->unk_08 = NULL;
        omDelObj(obj);
    }
}

// Blend a model to the given motion when its current one ends. Returns the slot, or -1.
u32 MBDMotionEndShiftCreate(Object *model, s16 motion, s16 attr) {
    omObjData *obj;
    UnkBoard *follow;
    s32 i;
    s32 slot;

    for (i = 0; i < ARRAY_COUNT(mbdMotionEndShiftObjs); i++) {
        follow = &mbdMotionEndShiftObjs[i];
        if (follow->unk_08 == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(mbdMotionEndShiftObjs)) {
        obj = omAddObj(0x2000, 0, 0, -1, sMBDMotionEndShiftMain);
        follow->unk_08 = obj;
        obj->work[0] = i;
        follow->unk_04 = model;
        follow->unk_00 = motion;
        follow->unk_02 = attr;
        slot = i;
    } else {
        slot = -1;
    }
    return slot;
}

// Blend to a motion. Nothing calls this.
void MBDMotionShiftStart(Object *obj, s16 motion, s32 attr) {
    MBDMotionShiftSet(obj, motion, 0, 0xA, attr & 0xFFFF);
}

// Wait until a model's motion ends.
void MBDModelMotionWait(void *obj) {
    while (!(MBDMotionCheck(obj) & 1)) {
        HuPrcVSleep();
    }
}

// Wait until a model's motion time is 0.
void MBDModelMotionStartWait(s32 obj) {
    do {
        HuPrcVSleep();
    } while (!(MBDModelMotionStartCheck(obj) & 1));
}

// Get a player's rank by stars, then coins.
s32 MBDPlayerRankGet(s32 player) {
    s32 scores[2];
    s32 i;
    s32 rank;

    for (i = 0; i < 2; i++) {
        scores[i] = GwPlayer[i].star * 1000 + GwPlayer[i].coin;
    }
    for (i = 0, rank = 0; i < 2; i++) {
        if (i != player) {
            rank += scores[player] < scores[i];
        }
    }
    return rank;
}

// Get a player's score used for ranking.
s32 MBDPlayerScoreGet(s32 playerNo) {
    return GwPlayer[playerNo].star * 1000 + GwPlayer[playerNo].coin;
}

// Wait until a human player presses A or B.
void MBDPlayerAcceptWait(void) {
    s32 i;

    HuPrcSleep(2);
    for (i = 0; i < 2; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }

    if (i == 2) {
        HuPrcSleep(30);
        return;
    }

    while (1) {
        for (i = 0; i < 2; i++) {
            if (!(GwPlayer[i].stat & 1) &&
                (D_800D5558_main[GwPlayer[i].pad] & (A_BUTTON | B_BUTTON))) {
                break;
            }
        }

        if (i == 2) {
            HuPrcVSleep();
        } else {
            break;
        }
    }
}

// Nothing calls this.
// Wait for a human to press A or B (half a second if all are computers).
void MBDPlayerAcceptWaitMes(void) {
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

// Random number from 0 to one less than range.
s32 MBDRand(f32 range) { // the party boards have this at 800EEF80
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by range
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * range;

    return scaledRandom;
}

// Step an object toward a target, keeping the direction in the object.
s32 MBDObjMoveStepKeep(s32 obj, Vec *target, f32 speed) {
    return sMBDObjMoveStepMain(obj, target, speed, obj + 0x18);
}

// Step an object toward a target.
void MBDObjMoveStep(s32 obj, Vec *target, f32 speed) {
    s32 dir[4];

    sMBDObjMoveStepMain(obj, target, speed, (s32)dir);
}

// Move an object one step and report arrival.
s32 sMBDObjMoveStepMain(s32 obj, Vec *target, f32 speed, s32 dir) {
    f32 dist = HuVecDistance(&((Object *)obj)->coords, target);

    if (dist == 0.0f) {
        return 1;
    }
    MBDVecDirGet(&((Object *)obj)->coords, target, (Vec *)dir);
    if (speed <= dist) {
        ((Object *)obj)->coords.x += speed * ((Vec *)dir)->x;
        ((Object *)obj)->coords.y += speed * ((Vec *)dir)->y;
        ((Object *)obj)->coords.z += speed * ((Vec *)dir)->z;
        return 0;
    }
    HuVecCopy3F(&((Object *)obj)->coords, target);
    return 1;
}

// Make a path of points for an object.
Name81Alloc *MBDObjPathCreate(s32 obj, f32 speed, s16 num, Vec *points) {
    Name81Alloc *path = HuMemMemoryAllocPerm(sizeof(Name81Alloc));

    path->obj = obj;
    path->num = num;
    path->idx = 0;
    path->speed = speed;
    path->points = points;
    return path;
}

// Move one step along the path.
s32 MBDObjPathStep(Name81Alloc *path) {
    u16 prev;

    if (MBDObjMoveStepKeep(path->obj, &path->points[path->idx], path->speed) == 0) {
        return FALSE;
    }
    prev = path->idx;
    if (++path->idx >= path->num) {
        path->idx = prev;
    }
    return TRUE;
}

// Turn an object a step toward a target.
s32 MBDObjTurnStep(Object *obj, Vec *target, f32 speed) {
    Vec dir;
    f32 goal;
    f32 angle;
    f32 diff;

    speed *= 1.2f;
    MBDVecDirGet(&obj->coords, target, &dir);
    goal = MBDVecAngleGet(&dir);
    angle = MBDVecAngleGet(&obj->rot);
    diff = goal - angle;
    if (fabs(diff) > speed) {
        if (diff < 0.0f) {
            diff += 360.0f;
        }
        if (diff < 180.0f) {
            if (speed < diff) {
                angle += speed;
            } else {
                angle += diff;
            }
        } else {
            if (speed < 360.0f - diff) {
                angle -= speed;
            } else {
                angle -= 360.0f - diff;
            }
        }
    } else {
        angle = goal;
    }
    dir.x = sindf(angle);
    dir.z = cosdf(angle);
    obj->rot = dir;
    return angle == goal;
}

// Zoom and move the camera over some frames.
void MBDCameraZoomMove(Vec *pos, f32 from, f32 to, u32 frames) {
    f32 step;

    frames = frames * 1.2f;
    step = (to - from) / frames;
    while (TRUE) {
        from += step;
        if (step >= 0.0f) {
            if (from >= to) {
                from = to;
            }
        } else if (from <= to) {
            from = to;
        }
        MBDCameraZoomSet(from);
        MBDCameraPos3DSet(pos);
        if (step >= 0.0f ? from >= to : from <= to) {
            break;
        }
        HuPrcVSleep();
    }
}

// Attach a model to another model's hook.
void MBDModelHookSet(Object *obj, s32 hook, s16 model) {
    Hu3DModelHookSet(model, obj->omObj1->model[0], hook);
    Hu3DModelAttrChange(model, 0x4000, 0x4000);
}

// Clear the hook flag of a model.
void MBDModelHookAttrClear(s16 model) {
    Hu3DModelAttrChange(model, 0x4000, 0);
}

// Create an empty window.
s16 MBDWinBlankCreate(s16 x, s16 y, s16 w, s16 h) {
    s16 win = HuWinCreate(x, y, w, h, 0, 0);
    s32 id = win;

    HuWinBGTPLvlSet(id, 200);
    HuWinStub(win);
    HuWinAttrChange(id, 64, 64);
    HuWinMesSpeedSet(id, 0);
    return win;
}
