#include "common.h"
#include "ovl_81.h"

typedef struct Name81Slot {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
} Name81Slot;

typedef struct Name81Alloc {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ Vec *unk0C;
} Name81Alloc; // sizeof 0x10

extern s32 D_800A12C4_main;
extern s32 D_800A12C0_main;
extern s32 mbdChoiceDefault;
extern UnkBoard mbdFollowObjs[16];
extern u16 D_800D5558_main[];
extern Name81Slot mbdLandSlots[];

void sMBDWinComWaitNextSet(s32);
void sMBDWinInputExec(s32, s32, s32);
void sMBDWinPairInputExec(s32, s32, s32, s32);
void sMBDWinAnyInputExec(s32, s32);
s32 MBDObjJumpCheck(Object *arg0);
static void sMBDMotionEndShiftMain(omObjData *func);
s32 sMBDObjMoveStepMain(s32, Vec *, f32, s32);
s32 MBDMotionCheck(void *);
void Hu3DModelHookSet(s16, s16, s32);
void Hu3DModelAttrChange(s16, s32, s32);
f32 MBDVecAngleGet(Vec *arg0);
void MBDVecDirGet(Vec *, Vec *, Vec *);
f32 MBDVecAngleGet(Vec *);

// Set the message speed.
void MBDMesSpeedSet(s32 arg0) {
    D_800A12C4_main = arg0;
    sMBDWinComWaitNextSet(arg0);
}

// Get the message speed.
s32 MBDMesSpeedGet(void) {
    return D_800A12C4_main;
}

// Set how long a computer player waits before the next window.
void sMBDWinComWaitNextSet(s32 arg0) {
    D_800A12C0_main = arg0;
}

// Wait for one player to close the window.
void MBDWinInputWait(s32 arg0, s32 arg1) {
    sMBDWinInputExec(arg0, arg1, 0);
}

// Wait for one player while the text prints.
void MBDWinInputTextWait(s32 arg0, s32 arg1) {
    sMBDWinInputExec(arg0, arg1, 1);
}

// Let one player (or the computer) answer a window.
void sMBDWinInputExec(s32 arg0, s32 arg1, s32 arg2) {
    s16 sp18[MB_MAX_PLAYERS];
    s32 hasCom = 0;
    u8 sp20[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    s32 sp2C;
    s32 i;

    hasCom = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == arg1) {
            if (GwPlayer[i].stat & 1) {
                hasCom = 1;
                sp18[GwPlayer[i].pad] = -0x8000;
            } else {
                HuWinPadMaskSet(arg0, sp20[GwPlayer[i].pad]);
                sp18[GwPlayer[i].pad] = -1;
            }
        } else {
            sp18[GwPlayer[i].pad] = 0;
        }
    }

    if (hasCom != 0) {
        HuWinAttrChange(arg0, 2, 2);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
    } else {
        HuWinComKeyGet(sp18[0], sp18[1], sp18[2], sp18[3]);
    }

    if (arg2 == 0) {
        while (HuWinStatGet(arg0) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(arg0) != 0) && !(HuWinAttrGet(arg0) & 0x200)) {
            HuPrcVSleep();
        }
        D_800CC69C_main[arg0].unk20 = 7;
    }
    HuWinComKeyReset();
}

// Wait for either of two players to close the window.
void MBDWinPairInputWait(s32 arg0, s32 arg1, s32 arg2) {
    sMBDWinPairInputExec(arg0, arg1, arg2, 0);
}

// Wait for either of two players while the text prints.
void MBDWinPairInputTextWait(s32 arg0, s32 arg1, s32 arg2) {
    sMBDWinPairInputExec(arg0, arg1, arg2, 1);
}

// The same for either of two players.
void sMBDWinPairInputExec(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp18[MB_MAX_PLAYERS];
    u8 sp20[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i == arg1) || (i == arg2)) {
            if (GwPlayer[i].stat & 1) {
                sp18[GwPlayer[i].pad] = -0x8000;
            } else {
                mask |= sp20[GwPlayer[i].pad];
                sp18[GwPlayer[i].pad] = -1;
            }
        } else {
            sp18[GwPlayer[i].pad] = 0;
        }
    }

    if (mask) {
        HuWinPadMaskSet(arg0, mask);
        HuWinComKeyGet(sp18[0], sp18[1], sp18[2], sp18[3]);
    } else {
        HuWinAttrChange(arg0, 2, 2);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        HuWinComKeyWait(sp18[0], sp18[1], sp18[2], sp18[3], D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
    }

    if (arg3 == 0) {
        while (HuWinStatGet(arg0) != 0) {
            HuPrcVSleep();
        }
    } else {
        while ((HuWinStatGet(arg0) != 0) && !(HuWinAttrGet(arg0) & 0x200)) {
            HuPrcVSleep();
        }
        D_800CC69C_main[arg0].unk20 = 7;
    }
    HuWinComKeyReset();
}

// Wait for any player to close the window.
void MBDWinAnyInputWait(s32 arg0) {
    sMBDWinAnyInputExec(arg0, 0);
}

// Let a player pick a choice in a window.
void MBDPlayerChoiceExec(s32 arg0) {
    sMBDWinAnyInputExec(arg0, 1);
}

// Set the starting choice.
void MBDChoiceDefaultSet(s32 arg0) {
    mbdChoiceDefault = arg0;
}

// The same for any human player.
void sMBDWinAnyInputExec(s32 arg0, s32 arg1) {
    s16 sp18[MB_MAX_PLAYERS];
    u8 sp20[MB_MAX_PLAYERS] = { 1, 2, 4, 8 };
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < mbdChoiceDefault; i++) {
        if (!(GwPlayer[i].stat & 1)) {
            break;
        }
    }

    if (i == mbdChoiceDefault) {
        HuWinAttrChange(arg0, 2, 2);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, D_800A12C0_main);
        D_800A12C0_main = D_800A12C4_main;
        if (arg1 == 0) {
            while (HuWinStatGet(arg0) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(arg0) != 0) && !(HuWinAttrGet(arg0) & 0x200)) {
                HuPrcVSleep();
            }
            D_800CC69C_main[arg0].unk20 = 7;
        }
    } else {
        for (i = 0; i < mbdChoiceDefault; i++) {
            if (GwPlayer[i].stat & 1) {
                sp18[GwPlayer[i].pad] = 0;
            } else {
                mask |= sp20[GwPlayer[i].pad];
                sp18[GwPlayer[i].pad] = -1;
            }
        }
        HuWinPadMaskSet(arg0, mask);
        HuWinComKeyGet(sp18[0], sp18[1], sp18[2], sp18[3]);
        if (arg1 == 0) {
            while (HuWinStatGet(arg0) != 0) {
                HuPrcVSleep();
            }
        } else {
            while ((HuWinStatGet(arg0) != 0) && !(HuWinAttrGet(arg0) & 0x200)) {
                HuPrcVSleep();
            }
            D_800CC69C_main[arg0].unk20 = 7;
        }
    }
    HuWinComKeyReset();
}

// Wait for the choice in a window.
void MBDDlgWinChoiceWait(s32 arg0) {
    HuWinPadMaskSet(arg0, 0xF);
    HuWinComKeyGet(-1, -1, -1, -1);
    while ((HuWinStatGet(arg0)) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Start a jump with the given speed and gravity.
void MBDObjJumpStart(Object *arg0, f32 arg1, f32 arg2) {
    arg0->velocity.y = arg1;
    arg0->velocity.z = arg2;
}

// Return 1 while an object is jumping.
s32 MBDObjJumpCheck(Object *arg0) {
    if (arg0->velocity.z == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

// Wait until an object lands.
void MBDObjJumpWait(Object *arg0) {
    while (MBDObjJumpCheck(arg0) != 0) {
        HuPrcVSleep();
    }
}

//unused
void MBDLandSlotClear(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        mbdLandSlots[i].unk00 = 0;
        mbdLandSlots[i].unk04 = 0;
    }
}

//unused
void MBDFollowObjKillAll(void) {
    UnkBoard *temp_s1;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(mbdFollowObjs); i++) {
        temp_s1 = &mbdFollowObjs[i];
        if (temp_s1->unk_08 != NULL) {
            omDelObj(temp_s1->unk_08);
            temp_s1->unk_08 = NULL;
        }
    }
}

// When the current motion ends, blend to the stored next motion.
void sMBDMotionEndShiftMain(omObjData *func) {
    UnkBoard *temp_s0;

    temp_s0 = &mbdFollowObjs[func->work[0]];
    if (HmfModelData[temp_s0->unk_04->omObj1->model[0]].unk40 ==
        D_800CCF58_main[HmfModelData[temp_s0->unk_04->omObj1->model[0]].unk02].unk02) {
        MBDMotionShiftSet(temp_s0->unk_04, temp_s0->unk_00, 0, 0xA, (u16)temp_s0->unk_02);
        temp_s0->unk_04 = NULL;
        temp_s0->unk_08 = NULL;
        omDelObj(func);
    }
}

// Make a follower for a model.
u32 MBDFollowObjCreate(Object *arg0, s16 arg1, s16 arg2) {
    omObjData *obj;
    UnkBoard *temp_s1;
    s32 i;
    s32 ret;

    for (i = 0; i < ARRAY_COUNT(mbdFollowObjs); i++) {
        temp_s1 = &mbdFollowObjs[i];
        if (temp_s1->unk_08 == NULL) {
            break;
        }
    }

    if (i != ARRAY_COUNT(mbdFollowObjs)) {
        obj = omAddObj(0x2000, 0, 0, -1, sMBDMotionEndShiftMain);
        temp_s1->unk_08 = obj;
        obj->work[0] = i;
        temp_s1->unk_04 = arg0;
        temp_s1->unk_00 = arg1;
        temp_s1->unk_02 = arg2;
        ret = i;
    } else {
        ret = -1;
    }
    return ret;
}

//unused
void MBDMotionShiftStart(Object *arg0, s16 arg1, s32 arg2) {
    MBDMotionShiftSet(arg0, arg1, 0, 0xA, arg2 & 0xFFFF);
}

// Wait until a model's motion ends.
void MBDModelMotionWait(void *arg0) {
    while (!(MBDMotionCheck(arg0) & 1)) {
        HuPrcVSleep();
    }
}

// Wait until a model's motion time is 0.
void MBDModelMotionStartWait(s32 arg0) {
    do {
        HuPrcVSleep();
    } while (!(MBDModelMotionStartCheck(arg0) & 1));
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
s32 MBDPlayerScoreGet(s32 arg0) {
    return GwPlayer[arg0].star * 1000 + GwPlayer[arg0].coin;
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

//unused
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

// Random number from 0 to one less than arg0.
s32 MBDRand(f32 arg0) { // 800EEF80 in party mode
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by arg0
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * arg0;

    return scaledRandom;
}

// Step an object toward a target, keeping the direction in the object.
s32 MBDObjMoveStepKeep(s32 arg0, Vec *arg1, f32 arg2) {
    return sMBDObjMoveStepMain(arg0, arg1, arg2, arg0 + 0x18);
}

// Step an object toward a target.
void MBDObjMoveStep(s32 arg0, Vec *arg1, f32 arg2) {
    s32 buf[4];

    sMBDObjMoveStepMain(arg0, arg1, arg2, (s32)buf);
}

// Move an object one step and report arrival.
s32 sMBDObjMoveStepMain(s32 arg0, Vec *target, f32 speed, s32 arg3) {
    f32 dist = HuVecDistance(&((Object *)arg0)->coords, target);

    if (dist == 0.0f) {
        return 1;
    }
    MBDVecDirGet(&((Object *)arg0)->coords, target, (Vec *)arg3);
    if (speed <= dist) {
        ((Object *)arg0)->coords.x += speed * ((Vec *)arg3)->x;
        ((Object *)arg0)->coords.y += speed * ((Vec *)arg3)->y;
        ((Object *)arg0)->coords.z += speed * ((Vec *)arg3)->z;
        return 0;
    }
    HuVecCopy3F(&((Object *)arg0)->coords, target);
    return 1;
}

// Make a path of points for an object.
Name81Alloc *MBDObjPathCreate(s32 arg0, f32 arg1, s16 arg2, Vec *arg3) {
    Name81Alloc *p = HuMemMemoryAllocPerm(sizeof(Name81Alloc));

    p->unk00 = arg0;
    p->unk04 = arg2;
    p->unk06 = 0;
    p->unk08 = arg1;
    p->unk0C = arg3;
    return p;
}

// Move one step along the path.
s32 MBDObjPathStep(Name81Alloc *p) {
    u16 prev;

    if (MBDObjMoveStepKeep(p->unk00, &p->unk0C[p->unk06], p->unk08) == 0) {
        return FALSE;
    }
    prev = p->unk06;
    if (++p->unk06 >= p->unk04) {
        p->unk06 = prev;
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
void MBDModelHookSet(Object *obj, s32 arg1, s16 model) {
    Hu3DModelHookSet(model, obj->omObj1->model[0], arg1);
    Hu3DModelAttrChange(model, 0x4000, 0x4000);
}

// Clear the hook flag of a model.
void MBDModelHookAttrClear(s16 arg0) {
    Hu3DModelAttrChange(arg0, 0x4000, 0);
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
