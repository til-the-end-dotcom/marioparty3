#include "common.h"
#include "../ovl_81_name/ovl_81.h"
#include "storyResult.h"

extern u8 storyResult_StageKindList[];
extern StoryResultSprDef storyResult_SprDefList[15];
extern s32 storyResult_MarkSprList[];
extern s32 storyResult_CharSprList[];
extern s32 storyResult_CharNameMesList[];
extern s32 storyResult_DifficultyMesList[];
extern s32 storyResult_OverallGradeMesList[];
extern u8 storyResult_ColorCycleList[];
extern u8 storyResult_ColorCycleList2[];
extern u8 storyResult_GradeColorList[][3];
extern StoryResultWinDef storyResult_WinDefList[];
extern s16 D_800D6B62_main;

void storyResult_SprMemberSet(s16, s16, s16, s16, s16, s16);
void storyResult_ChartPageShow(s16, StoryResultWork *);
s16 storyResult_OverallGradeGet(s16);
void HuWinMesTPLvlSet(s16, s16);

void storyResult_CameraSet(Vec *);
Process *storyResult_RecordProcCreate(s16 *, s16);
extern u16 storyResult_ExitTimer;
extern s16 storyResult_BackBoardF;
extern s16 storyResult_ExitSoundType;
extern Vec storyResult_CameraDefList[];
extern s16 storyResult_ExitWipeTime;
extern s16 storyResult_ExitWipeType;
extern s32 storyResult_RandSeed;

static void storyResult_CameraApply(void);

extern u8 storyResult_BonusGradeList[];

s16 storyResult_GradeTallyShowFor(s32, s32, u8 *);

s16 MgStoryRankTotalGet(s16);
void MgStoryNextAskProc(void);
extern s16 D_800EBAF0_minigame;

void storyResult_CameraProc(void);
void storyResult_RecordScreenProc(void);
extern Vec storyResult_CameraRot;
extern f32 storyResult_CameraFov;
extern s16 storyResult_ExitType;
extern f32 storyResult_CameraNear;
extern f32 storyResult_CameraFar;
extern u16 omovlstat;
void MgStoryNextGoto(void);
void storyResult_ExitWatch(omObjData *);
void storyResult_MgSetupInit(void);
s16 storyResult_StageWonCheck(void);
void storyResult_StageResultProc(void);
void storyResult_DebugScreenProc(void);

// Set up the camera and lights, then start the screen that was asked for.
void storyResult_OvlEntry(void) {
    omInitObjMan(51, 25);
    switch (omovlevtno) {
        case 0:
            if (storyResult_StageWonCheck() == 0) {
                return;
            }
            break;
        case 2:
            MgStoryNextGoto();
            return;
    }
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    HuWinInit();
    D_800CD280_main = 0;
    storyResult_CameraNear = 80.0f;
    storyResult_CameraFar = 6000.0f;
    storyResult_CameraFov = 58.0f;
    Hu3DCamSetPerspective(0, 58.0f, 80.0f, 6000.0f);
    storyResult_CameraRot.x = 0.0f;
    storyResult_CameraRot.y = 0.0f;
    storyResult_CameraRot.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    storyResult_CameraApply();
    omAddObj(10000, 0, 0, -1, storyResult_ExitWatch);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 0xF0, 0xF0, 0xF0);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    Hu3DBGColorSet(0x10, 0x10, 0xF0);
    omPrcSetStatBit(omAddPrcObj(storyResult_CameraProc, 0x1100, 0x400, 0), 0xA0);
    storyResult_ExitType = 0;
    storyResult_MgSetupInit();
    switch (omovlevtno) {
        case 0:
            if (omovlstat & 0x4000) {
                omAddPrcObj(storyResult_StageResultProc, 0x3F00, 0x1000, 0);
            }
            break;
        case 1:
            omAddPrcObj(storyResult_RecordScreenProc, 0x3F00, 0x1000, 0);
            break;
        case 2:
            break;
        case 3:
            omAddPrcObj(storyResult_DebugScreenProc, 0x3F00, 0x1000, 0);
            break;
    }
    WipeColorSet(0, 0, 0);
    storyResult_ExitWipeType = 2;
    storyResult_ExitWipeTime = 20;
}

void storyResult_ExitUpdate(omObjData *);

// Wait for an exit request, then fade the screen and music out.
void storyResult_ExitWatch(omObjData *obj) {
    if (storyResult_ExitTimer == 0) {
        if (D_800D530C_main != 0) {
            goto wipe;
        }
    } else if (storyResult_ExitTimer != 1) {
        storyResult_ExitTimer--;
    } else {
    wipe:
        if (storyResult_ExitWipeType >= 0) {
            WipeCreateOut(storyResult_ExitWipeType, storyResult_ExitWipeTime);
        }
        switch (storyResult_ExitSoundType) {
            case 1:
                HuAudSeqFadeOut(30);
                break;
            case 2:
                HuAudSeqFadeOut(81);
                break;
        }
        obj->func = storyResult_ExitUpdate;
    }
}

extern s16 storyResult_NextEvent;
extern s16 storyResult_NextOvl;

// When the fade is over, clean up and go to the next overlay.
void storyResult_ExitUpdate(omObjData *obj) {
    s32 stat;

    if (WipeStatGet() != 0) {
        return;
    }
    if (storyResult_BackBoardF != 0) {
        MBDBackKill();
        MBDBackClose();
    }
    HuWinAllKill();
    stat = 20;
    switch (storyResult_ExitType) {
        case 0:
        default:
            omOvlReturnEx(1);
            break;
        case 2:
            omOvlCallEx(storyResult_NextOvl, storyResult_NextEvent, stat);
            break;
        case 1:
            omOvlGotoEx(storyResult_NextOvl, storyResult_NextEvent, stat);
            break;
        case 3:
            omOvlGotoEx(storyResult_NextOvl, storyResult_NextEvent, 0x4090);
            break;
        case 4:
            omOvlGotoEx(storyResult_NextOvl, storyResult_NextEvent, 0x92);
            break;
    }
}



// Set a model's position and angles from its table entry.
void storyResult_ModelPlace(StoryMdlDef *def, s16 mdl) {
    switch (def->mode) {
        case 0:
            break;
        case 1:
            Hu3DModelPosSet(mdl, def->pos.x, def->pos.y, def->pos.z);
            Hu3DModelRotSet(mdl, def->rot.x, def->rot.y, def->rot.z);
            break;
        case 2:
            Hu3DModelPosSet(mdl, def->pos.x * 5.0f, def->pos.y * 5.0f, def->pos.z * 5.0f);
            Hu3DModelRotSet(mdl, def->rot.x, def->rot.y, def->rot.z);
            break;
    }
}

// Create the models listed in a table.
void storyResult_ModelListCreate(StoryMdlDef *def, StoryMdl *out, s32 n) {
    s16 i;
    s16 mdl;
    s32 mot;

    if (def == NULL || out == NULL) {
        return;
    }
    for (i = 0; i < n; i++) {
        out->mdl = ModelRead3(def->file, def->attr);
        mdl = out->mdl;
        storyResult_ModelPlace(def, mdl);
        mot = HmfModelData[mdl].unk02;
        out->mot = mot;
        if (mot >= 0) {
            Hu3DMotionAttrChange(mdl, -1, def->motAttr);
        }
        def++;
        out++;
    }
}

// Step the overlay's own random number generator. A seed of 0 is replaced with a new one.
s32 storyResult_RandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Step the random number generator once.
void storyResult_RandUpdate(void) {
    storyResult_RandSeed = storyResult_RandStep(storyResult_RandSeed);
}

// Random number from 0 to max - 1.
u32 storyResult_RandMod(u32 max) {
    s32 next;

    next = storyResult_RandStep(storyResult_RandSeed);
    storyResult_RandSeed = next;
    return (u32)(next & 0x7FFFFFFF) % max;
}


// Set the camera from a table entry.
void storyResult_CameraSet(Vec *arg) {
    StoryCamDef *c = (StoryCamDef *)arg;
    f32 fov;

    CRot = c->rot;
    storyResult_CameraRot = CRot;
    Center = c->center;
    CZoom = c->zoom;
    fov = c->fov;
    if (fov != storyResult_CameraFov) {
        storyResult_CameraFov = fov;
        Hu3DCamSetPerspective(0, fov, storyResult_CameraNear, storyResult_CameraFar);
    }
}

extern s8 storyResult_CameraFixedF;
extern Vec storyResult_CameraFixedTarget;
extern Vec storyResult_CameraFixedEye;
extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
#define SR_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define SR_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define SR_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Point the game camera using the current angles, center and zoom.
void storyResult_CameraApply(void) {
    Vec pos;
    Vec at;
    Vec up;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    if (storyResult_CameraFixedF == 0) {
        rx = CRot.x;
        ry = CRot.y;
        rz = CRot.z;
        pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
        pos.y = -sindf(rx) * CZoom + Center.y;
        pos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
        at.x = Center.x;
        at.y = Center.y;
        at.z = Center.z;
        ux = sindf(ry) * sindf(rx);
        uy = cosdf(rx);
        uz = cosdf(ry) * sindf(rx);
        dx = at.x - pos.x;
        dy = at.y - pos.y;
        dz = at.z - pos.z;
        len = dx * dx + dy * dy;
        len = HuSqrtf(len + dz * dz);
        dx /= len;
        dy /= len;
        dz /= len;
        up.x = SR_ROT_X(dx, dy, dz, rz, ux, uy, uz);
        up.y = SR_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
        up.z = SR_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
    } else {
        pos = storyResult_CameraFixedEye;
        at = storyResult_CameraFixedTarget;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
    }
    D_800CE17C_main[0] = pos.x;
    D_800CE17C_main[1] = pos.z;
    D_800CE17C_main[-1] = CRot.y;
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
}

// Process: apply the camera every frame.
void storyResult_CameraProc(void) {
    while (1) {
        storyResult_CameraApply();
        HuPrcVSleep();
    }
}

f32 HuCurveInterp(f32 *, f32 *, f32);

// Move the camera smoothly through a list of camera positions.
void storyResult_CameraPathRun(StoryResultCamKey *keys, f32 speed, void (*cb)(s16, s16, s16)) {
    f32 out[10];
    f32 points[4];
    f32 times[4];
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *d;
    f32 *o;
    StoryResultCamKey *key;
    f32 total;
    f32 px;
    f32 py;
    f32 pz;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    s16 i;
    s16 seg;
    s16 j;
    void (*func)(s16, s16, s16);

    func = cb;
    total = px = py = pz = 0.0f;
    for (i = 0, key = keys; key->zoom != 0.0f; i++, key = &keys[i]) {
        if (speed != 0.0f) {
            x = sindf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.x;
            y = -sindf(key->rot.x) * key->zoom + key->center.y;
            z = cosdf(key->rot.y) * cosdf(key->rot.x) * key->zoom + key->center.z;
            if (i > 0) {
                dx = px - x;
                dy = py - y;
                dz = pz - z;
                dx = dx * dx + dy * dy;
                len = HuSqrtf(dx + dz * dz);
                if (len == 0.0f) {
                    len = speed * 10.0f;
                }
                total += len / speed;
                key->t = total;
            }
            px = x;
            py = y;
            pz = z;
        } else {
            total = key->t;
        }
    }
    total -= 10.0f;
    for (i = 10, seg = 1; i < total; i++) {
        if (i > keys[seg + 1].t) {
            seg++;
        }
        times[0] = keys[seg - 1].t;
        times[1] = keys[seg].t;
        times[2] = keys[seg + 1].t;
        times[3] = keys[seg + 2].t;
        a = (f32 *)&keys[seg - 1];
        b = (f32 *)&keys[seg];
        c = (f32 *)&keys[seg + 1];
        d = (f32 *)&keys[seg + 2];
        o = out;
        for (j = 0; j < 8; j++) {
            points[0] = *a++;
            points[1] = *b++;
            points[2] = *c++;
            points[3] = *d++;
            *o++ = HuCurveInterp(points, times, i);
        }
        Center.x = out[3];
        Center.y = out[4];
        Center.z = out[5];
        storyResult_CameraRot.x = CRot.x = out[0];
        storyResult_CameraRot.y = CRot.y = out[1];
        storyResult_CameraRot.z = CRot.z = out[2];
        CZoom = out[6];
        gCameraList->fov[0] = storyResult_CameraFov = out[7];
        if (cb != NULL) {
            func((s32)total, seg, i);
        }
        HuPrcVSleep();
    }
    seg++;
    storyResult_CameraRot.x = CRot.x = keys[seg].rot.x;
    storyResult_CameraRot.y = CRot.y = keys[seg].rot.y;
    storyResult_CameraRot.z = CRot.z = keys[seg].rot.z;
    CZoom = keys[seg].zoom;
    Center.x = keys[seg].center.x;
    Center.y = keys[seg].center.y;
    Center.z = keys[seg].center.z;
    gCameraList->fov[0] = storyResult_CameraFov = keys[seg].fov;
    D_800CB99C_main = 0;
}


extern StoryMgSetup storyResult_MgSetup;
extern u16 storyResult_PadNo;

// Put the players in controller order for the next mini-game.
void storyResult_MgSetupInit(void) {
    s16 i;
    s16 n;
    s16 c;
    s16 j;

    for (i = 0; i < 4; i++) {
        storyResult_MgSetup.order[i] = 0xFF;
        storyResult_MgSetup.slot[i] = i;
        storyResult_MgSetup.team[i] = 0xFF;
        storyResult_MgSetup.flag[i] = 0;
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (CheckControllerRead(i) != 0) {
            storyResult_MgSetup.order[n] = i;
            n++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (storyResult_MgSetup.order[i] == 0xFF) {
            for (c = 0; c < 4; c++) {
                for (j = 0; j < 4; j++) {
                    if (storyResult_MgSetup.order[j] == c) {
                        break;
                    }
                }
                if (j == 4) {
                    break;
                }
            }
            storyResult_MgSetup.order[i] = c;
        }
    }
    storyResult_MgSetup.unk12 = 0;
    storyResult_MgSetup.unk16 = 0;
    storyResult_MgSetup.unk13 = 0;
    storyResult_MgSetup.humans = n;
    storyResult_MgSetup.unk10 = 0;
    storyResult_MgSetup.unk11 = 4;
    storyResult_MgSetup.unk15 = 0;
    storyResult_PadNo = storyResult_MgSetup.order[0];
}

extern u16 kakusiMasuItemHis[];
extern s8 D_800CE20A_main;

// Check that the player's character won the stage. If not, leave for the losing screen.
s16 storyResult_StageWonCheck(void) {
    s16 won;
    s16 i;
    u16 winner;

    won = 0;
    switch (storyResult_StageKindList[GwStory.unk0]) {
        case 0:
            if ((winner = kakusiMasuItemHis[0]) < 6 && GwStory.unk1 == GwPlayer[(s16)winner].chr) {
                won++;
            }
            break;
        case 1:
            if (((s16 *)kakusiMasuItemHis)[2] == 0) {
                if ((winner = kakusiMasuItemHis[0]) < 6 && GwStory.unk1 == GwPlayer[(s16)winner].chr) {
                    won++;
                }
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                if (GwPlayer[i].chr == GwStory.unk1) {
                    break;
                }
            }
            if (i < 2 && GwPlayer[i].bonusCoin >= 0) {
                won++;
            }
            break;
        default:
            won++;
            break;
    }
    if (won == 0) {
        storyResult_ExitType = 1;
        storyResult_NextOvl = 0x75;
        storyResult_NextEvent = 0;
        D_800CE20A_main = 15;
        omOvlGotoEx(0x75, 0, 0x14);
    }
    return won;
}
