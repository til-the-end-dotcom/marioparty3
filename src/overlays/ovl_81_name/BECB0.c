#include "common.h"
#include "ovl_81.h"

SpaceData *MBDMasuGet(s16 spaceIdx);
UnkBoard2 *MBDArrowCreate(s32 modelType);
UnkEA790Struct *MBDArrowSelCreate(void);
void MBDArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags);

UnkBoard2 *MBDArrowSelArrowGet(UnkEA790Struct *sel, s16 index);

s16 MBDPadStickTiltCheck(s16 padNo, f32 min);
f32 MBDVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);

static void sMBDArrowSelProc(void);
static void sMBDArrowSelPadProc(void);
GW_PLAYER *MBDGetPlayerStruct(s32 playerNo);

void MBDVecDirGet(Vec *from, Vec *to, Vec *dir);

f32 HuVecDot3F(Vec *, Vec *);

// Apply selector messages and make the selected arrow pulse. After a confirm,
// the other arrows shrink away over 30 frames and the process ends.
void sMBDArrowSelProc(void) {
    s32 mesg;
    s32 ret;
    UnkEA790Struct *work;
    Vec *scale;
    f32 scaleX;
    f32 scaleZ;
    f32 speed;
    f32 angle;
    s16 timer;
    s16 sel;
    s16 delay;
    s32 i;

    timer = -1;
    work = HuPrcCurrentGet()->user_data;
    sel = work->selected;
    angle = 0.0f;
    delay = 0;

    while (timer != 0) {
        HuPrcVSleep();

        if (timer < 0) {
            if (delay == 0) {
                ret = osRecvMesg(&work->mesgQueue, (OSMesg *)&mesg, 0);
                if (ret == -1) {
                    mesg = ret;
                }
                if (work->flags & 1) {
                    delay = 8;
                }
            } else {
                mesg = -1;
                delay--;
            }

            switch (mesg) {
                case -1:
                    break;
                case -2:
                    work->selected++;
                    if (work->selected >= work->num) {
                        work->selected = 0;
                    }
                    break;
                case -3:
                    work->selected--;
                    if (work->selected < 0) {
                        work->selected = work->num - 1;
                    }
                    break;
                case -4:
                    if (work->selected >= 0) {
                        HuAudFXPlay(3);
                        mbCameraBtnF = 0;
                        mbBranchHelpF = 0;
                        timer = 30;
                    }
                    break;
                case -5:
                    HuAudFXPlay(4);
                    work->selected = -1;
                    timer = 0;
                    break;
                case -6:
                    work->selected = -1;
                    break;
                default:
                    if (mesg < work->num) {
                        work->selected = mesg;
                    }
                    break;
            }

            if (sel != work->selected) {
                HuAudFXPlay(1);
                if (sel >= 0) {
                    HuVecCopyXYZ(&MBDArrowSelArrowGet(work, sel)->obj->scale, 1.0f, 1.0f, 1.0f);
                    angle = 0.0f;
                }
                sel = work->selected;
            }
        }

        if (sel >= 0) {
            f32 fullTurn;
            if (timer >= 0) {
                speed = 50.0f;
            } else {
                speed = 25.0f;
            }
            angle += speed;
            fullTurn = 360.0f;
            if (angle > fullTurn) {
                angle -= fullTurn;
            }
            scaleZ = (cosdf(angle) * 0.3f) + 1.2f;
            scaleX = (cosdf(angle) * 0.2f) + 1.2f;
            HuVecCopyXYZ(&MBDArrowSelArrowGet(work, sel)->obj->scale, scaleX, 1.0f, scaleZ);
        }

        if (timer > 0) {
            timer--;
            scaleZ = timer * (1.0f / 30.0f);
            for (i = 0; i < work->num; i++) {
                if (i != sel) {
                    scale = &MBDArrowSelArrowGet(work, i)->obj->scale;
                    HuVecMulScalar(scale, scaleZ, scale);
                }
            }
        }
    }
    omDelPrcObj(NULL);
}

// Send a message to the arrow selection process.
s32 MBDArrowSelMesgSend(UnkEA790Struct *work, s32 message) {
    if (work->proc != NULL) {
        return osSendMesg(&work->mesgQueue, (void *)message, 0);
    }
    return -1;
}

// Read the player's stick and pick the arrow within 38 degrees of it. A confirms.
void sMBDArrowSelPadProc(void) {
    Vec stick;
    Vec diff;
    UnkEA790Struct *work;
    GW_PLAYER *player;
    s32 sel;
    s32 i;
    s16 run;

    run = 1;
    work = HuPrcCurrentGet()->user_data;
    player = work->player;
    sel = work->selected;

    while (run) {
        HuPrcVSleep();

        stick.x = HuPadStkX[work->pad];
        stick.z = HuPadStkY[work->pad];
        stick.z = -stick.z;
        stick.y = 0.0f;

        if (MBDPadStickTiltCheck(work->pad, 40.0f) != 0) {
            for (i = 0; i < work->num; i++) {
                HuVecSubtract(&diff,
                              &MBDArrowSelArrowGet(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (MBDVecAngleBetweenGet(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        MBDArrowSelMesgSend(work, sel);
                    }
                    break;
                }
            }
        }

        if ((ContBtnDown[work->pad] & 0x8000) && (sel >= 0)) {
            sel = -4;
            MBDArrowSelMesgSend(work, sel);
            run = 0;
        }
    }
    omDelPrcObj(NULL);
}

// Start the selector for a player. Returns 1 if that player is computer controlled,
// in which case the caller has to send the choice itself.
s32 MBDArrowSelStart(UnkEA790Struct *work, s16 playerNo, s32 flags) {
    GW_PLAYER *player;
    Process *proc;

    if (work->proc == NULL) {
        proc = omAddPrcObj(sMBDArrowSelProc, 0xEFFF, 0x1000, 0);
        work->proc = proc;
        proc->user_data = work;
        osCreateMesgQueue(&work->mesgQueue, &work->mesgBuf, 0x10);
        work->flags = flags | work->flags;
        player = MBDGetPlayerStruct(playerNo);
        if (player->stat & 1) {
            work->flags |= 1;
            MBDArrowSelMesgSend(work, -1);
        } else {
            work->pad = player->pad;
            omAddPrcObj(sMBDArrowSelPadProc, 0xEFFF, 0x1000, 0)->user_data = work;
        }
        return player->stat & 1;
    }
    return -1;
}

// Wait until the choice is made and return the arrow's index (-1 if cancelled).
s32 MBDArrowSelWait(UnkEA790Struct *work) {
    if (work->proc != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), work->proc);
        HuPrcChildWait();
        work->proc = NULL;
    }
    return work->selected;
}

// Put the arrow a set distance from one point toward another, facing that way.
void MBDArrowPlace(UnkBoard2 *arrow, Vec *origin, Vec *target, f32 distance) {
    Vec dir;

    MBDVecDirGet(origin, target, &dir);
    HuVecCopy3F(&arrow->obj->rot, &dir);
    HuVecMulScalar(&dir, distance, &dir);
    HuVecAdd(&arrow->obj->coords, &dir, origin);
}

// Make a selector with one arrow around the player for each space in the list
// (a negative entry ends the list).
UnkEA790Struct *sMBDArrowSelSpacesCreate(s16 playerNo, s16 *spaces, s32 modelType) {
    GW_PLAYER *player;
    UnkBoard2 *arrow;
    UnkEA790Struct *sel;

    player = MBDGetPlayerStruct(playerNo);
    sel = MBDArrowSelCreate();
    sel->player = player;
    for (; *spaces >= 0; spaces++) {
        arrow = MBDArrowCreate(modelType);
        MBDArrowPlace(arrow, &player->player_obj->coords, &MBDMasuGet(*spaces)->coords, 12.0f);
        MBDArrowSelAdd(sel, arrow, 0);
    }

    return sel;
}

// Let the player pick between spaces, using the default mode.
void MBDArrowSelSpacesExec(s16 playerNo, s16 *spaces) {
    sMBDArrowSelSpacesCreate(playerNo, spaces, 0);
}
