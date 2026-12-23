#include "common.h"
#include "105D50.h"
#include "EA790.h"
#include "FA250.h"
#include "1006F0.h"
#include "EC3B0.h"

// Running the arrow selector: a process that animates the choice, fed by
// messages from the player's controller or from the computer player's logic.
// Messages: 0 and up = select that arrow, -2 next, -3 previous, -4 confirm,
// -5 cancel, -6 clear the selection.

// UnkBoard2* MBArrowCreate(s32);
// UnkEA790Struct* MBArrowSelCreate(void);
// void MBArrowSelAdd(void*, UnkBoard2*, s32);
// s32 MBArrowSelMesgSend(UnkEA790Struct*, s32);
// UnkBoard2* MBArrowSelArrowGet(UnkEA790Struct*, s16);
// f32 MBVecAngleBetweenGet(Vec*, Vec*);
// s16 MBPadStickTiltCheck(s16, f32);

// Apply selector messages and make the selected arrow pulse. After a confirm,
// the other arrows shrink away over 30 frames and the process ends.
static void sMBArrowSelProc(void) {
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
                    HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->scale, 1.0f, 1.0f, 1.0f);
                    angle = 0.0f;
                }
                sel = work->selected;
            }
        }

        if (sel >= 0) {
            f32 temp;
            if (timer >= 0) {
                speed = 50.0f;
            } else {
                speed = 25.0f;
            }
            angle += speed;
            temp = 360.0f;
            if (angle > temp) {
                angle -= temp;
            }
            scaleZ = (cosdf(angle) * 0.3f) + 1.2f;
            scaleX = (cosdf(angle) * 0.2f) + 1.2f;
            HuVecCopyXYZ(&MBArrowSelArrowGet(work, sel)->obj->scale, scaleX, 1.0f, scaleZ);
        }

        if (timer > 0) {
            timer--;
            scaleZ = timer * (1.0f / 30.0f);
            for (i = 0; i < work->num; i++) {
                if (i != sel) {
                    scale = &MBArrowSelArrowGet(work, i)->obj->scale;
                    HuVecMulScalar(scale, scaleZ, scale);
                }
            }
        }
    }
    omDelPrcObj(NULL);
}

// Send a message to the selector. Returns -1 if it is not running.
s32 MBArrowSelMesgSend(UnkEA790Struct* sel, s32 mesg) {
    if (sel->proc != NULL) {
        return osSendMesg(&sel->mesgQueue, (void* ) mesg, 0);
    }
    return - 1;
}

// Read the player's stick and pick the arrow within 38 degrees of it. A confirms.
static void sMBArrowSelPadProc(void) {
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

        if (MBPadStickTiltCheck(work->pad, 40.0f) != 0) {
            for (i = 0; i < work->num; i++) {
                HuVecSubtract(&diff,
                              &MBArrowSelArrowGet(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (MBVecAngleBetweenGet(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        MBArrowSelMesgSend(work, sel);
                    }
                    break;
                }
            }
        }

        if ((ContBtnDown[work->pad] & 0x8000) && (sel >= 0)) {
            sel = -4;
            MBArrowSelMesgSend(work, sel);
            run = 0;
        }
    }
    omDelPrcObj(NULL);
}


// Start the selector for a player. Returns 1 if that player is computer controlled,
// in which case the caller has to send the choice itself.
s32 MBArrowSelStart(UnkEA790Struct* sel, s16 playerNo, s32 flags) {
    GW_PLAYER* player;
    Process* proc;

    if (sel->proc == NULL) {
        proc = omAddPrcObj(sMBArrowSelProc, 0xEFFF, 0x1000, 0);
        sel->proc = proc;
        proc->user_data = sel;
        osCreateMesgQueue(&sel->mesgQueue, &sel->mesgBuf, 0x10);
        sel->flags = flags | sel->flags;
        player = MBPlayerGet(playerNo);
        if (player->stat & 1) {
            sel->flags |= 1;
            MBArrowSelMesgSend(sel, -1);
        } else {
            sel->pad = player->pad;
            omAddPrcObj(sMBArrowSelPadProc, 0xEFFF, 0x1000, 0)->user_data = sel;
        }
        return player->stat & 1;
    }
    return -1;
}

// Wait until the choice is made and return the arrow's index (-1 if cancelled).
s32 MBArrowSelWait(UnkEA790Struct* sel) {
    if (sel->proc != NULL) {
        HuPrcChildLink(HuPrcCurrentGet(), sel->proc);
        HuPrcChildWait();
        sel->proc = NULL;
    }
    return sel->selected;
}

// Put the arrow a set distance from one point towards another, facing that way.
void MBArrowPlace(UnkBoard2* arrow, Vec* from, Vec* to, f32 dist) {
    Vec dir;

    MBVecDirGet(from, to, &dir);
    HuVecCopy3F(&arrow->obj->rot, &dir);
    HuVecMulScalar(&dir, dist, &dir);
    HuVecAdd(&arrow->obj->coords, &dir, from);
}

// Make a selector with one arrow around the player for each space in the list
// (a negative entry ends the list).
static UnkEA790Struct* sMBArrowSelSpacesCreate(s16 playerNo, s16* spaces, s32 modelNo) {
    GW_PLAYER* player;
    UnkBoard2* arrow;
    UnkEA790Struct* sel;

    player = MBPlayerGet(playerNo);
    sel = MBArrowSelCreate();
    sel->player = player;
    for (; *spaces >= 0; spaces++) {
        arrow = MBArrowCreate(modelNo);
        MBArrowPlace(arrow, &player->player_obj->coords, &MBMasuGet(*spaces)->coords, 18.0f);
        MBArrowSelAdd(sel, arrow, 0);
    }
    
    return sel;
}

// A selector over the listed spaces, with the default arrow model.
UnkEA790Struct* MBArrowSelSpacesCreate(s16 playerNo, s16* spaces) {
    return sMBArrowSelSpacesCreate(playerNo, spaces, 0);
}
