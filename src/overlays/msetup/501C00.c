#include "common.h"
#include "msetup.h"

typedef s16 Array2D[2][18];

void espTPLvlSet(u16, s16);
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espScaleSet(u16, f32, f32);
void espKill(u16);
void Hu3DModelKill(s16);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);
void Hu3DModelAttrChange(s16, s32, s32);
void HuSprKill(s16);
void msetup_MesSet(s32);
s32 msetup_MesWait();
void msetup_MesClear();
s32 msetup_PadTrigGet(s16, s16 *);
void msetup_ArrowsKill(void *);
omObjData *msetup_ArrowsCreate(s32, s32, s32);
void msetup_PanelPairCreate(Array2D *, s32, s32);
void msetup_PanelsDynamicFree(Array2D *, s32);
void msetup_PanelsSpin(Array2D *, s32, s32, f32, f32, f32, f32, s32);
void msetup_SummarySet(s32, s32, s16, s16);
extern s32 msetup_SummaryProcess;
extern s32 msetup_BoardSprTbl[];
extern s32 msetup_DuelBoardSprTbl[];
extern s32 msetup_BoardMesTbl[];
extern s32 msetup_DuelBoardMesTbl[];
extern s16 msetup_Type;
extern s16 msetup_FirstPad;
extern u8 msetup_BoardNo; // board index chosen
extern s32 msetup_RandSeed;
typedef struct MsetupStepData {
    char step[0x04];
    s16 result;
} MsetupStepData;

s32 _CheckFlag(s32);            /* extern */
s16 HuSprResRead(void *); /* extern */

s32 msetup_BoardSelect(MsetupStepData *stepData);

void msetup_RuleMapMain(s16);

extern s32 msetup_RoomStepTbl;
void msetup_RoomMain(s32 *);

extern s16 msetup_StepNo;
typedef struct MsetupBoardSel {
    /* 0x00 */ u8 chr;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ u8 cpuLevel0;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ u8 handicap[4];
    /* 0x0C */ u8 humanNum;
    /* 0x0D */ u8 comNum;
} MsetupBoardSel;
extern MsetupBoardSel msetup_Chrs;
void msetup_MesInsert(u32, s8);
extern s16 msetup_PlayerNum;
void msetup_PlayersRemoveAll(s16);
typedef struct MsetupPlayerCmd {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 cmd;
    /* 0x04 */ char unk04[0x10];
} MsetupPlayerCmd; // sizeof 0x14
extern MsetupPlayerCmd msetup_PlayerCmdTbl[];
extern u8 msetup_ComNum;
extern s16 msetup_MesWinType;
void msetup_PlayersCreateAll(s16);
extern s16 msetup_StepResult;

extern s8 msetup_BonusFlag;

void msetup_SummaryCmd(s32, s32);

extern u16 msetup_ExitTimer;
extern f32 msetup_CameraFov;
extern void (*msetup_TypeProcTbl[])(void);
extern s16 msetup_ShadowModel;
extern s16 msetup_WipeTime;
extern f32 msetup_CameraFar;
extern f32 msetup_CameraNear;
extern s16 msetup_ExitType;
extern Vec msetup_CameraRot;
extern s16 msetup_WipeType;
void msetup_ExitWatch(omObjData *);
void msetup_CameraProc(void);
void msetup_SelInit(void);

// Overlay entry point: set up the camera, lights and the camera process, then start the process for
// the setup type given by the overlay event.
void msetup_OvlEntry(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 0x19);
    HuWinInit();
    omSysObjInit();
    Hu3DBGColorF = 1;
    msetup_CameraNear = 80.0f;
    msetup_CameraFar = 6000.0f;
    msetup_CameraFov = 58.0f;
    Hu3DCamSetPerspective(0, 58.0f, 80.0f, 6000.0f);
    msetup_CameraRot.x = 0.0f;
    msetup_CameraRot.y = 0.0f;
    msetup_CameraRot.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    msetup_ShadowModel = -1;
    omAddObj(10000, 0, 0, -1, msetup_ExitWatch);
    HmfLightMaxSet(3);
    HmfLightColorSet(2, 0, 0, 0);
    HmfLightDirSet(2, 0.0f, 0.0f, 100.0f);
    HmfLightColorSet(3, 0xF0, 0xF0, 0xF0);
    HmfLightDirSet(3, 0.0f, 100.0f, 0.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    Hu3DBGColorSet(0x10, 0x10, 0xF0);
    omPrcSetStatBit(omAddPrcObj(msetup_CameraProc, 0x1100, 0x400, 0), 0xA0);
    msetup_ExitType = 0;
    msetup_SelInit();
    msetup_Type = -1;
    switch (omovlevtno) {
        case 0:
            msetup_Type = 0;
            break;
        case 1:
            msetup_Type = 1;
            break;
        case 2:
            msetup_Type = 2;
            break;
        case 3:
            msetup_Type = 3;
            break;
        case 4:
            msetup_Type = 4;
            break;
        case 5:
            msetup_Type = 5;
            break;
        case 6:
            msetup_Type = 6;
            break;
        case 7:
            msetup_Type = 7;
            break;
        case 8:
            msetup_Type = 8;
            break;
    }
    if (msetup_Type < 0) {
        msetup_ExitTimer = 1;
    } else {
        omAddPrcObj(msetup_TypeProcTbl[msetup_Type], 0x3F00, 0x1000, 0);
    }
    if (msetup_Type == 4) {
        WipeColorSet(0xFF, 0xFF, 0xFF);
    } else {
        WipeColorSet(0, 0, 0);
    }
    msetup_WipeType = 11;
    msetup_WipeTime = 20;
}

typedef struct MsetupMdlPose {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 motionAttr;
    /* 0x0C */ s32 mode;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} MsetupMdlPose; // sizeof 0x28
void msetup_ModelPosSet(MsetupMdlPose *, s16);
extern s16 msetup_ModelTbl[];
extern s16 msetup_ModelMotionTbl[];

extern s16 msetup_RumbleFlag;
extern u8 msetup_RumbleTimer;
extern u8 msetup_Pads[];
void msetup_ExitUpdate(void);

// Rumble the players' controllers while the lift is leaving. When the exit timer runs out (or, at
// 0, when omSysExitReq is set), start the wipe out.
void msetup_ExitWatch(omObjData *obj) {
    s32 i;

    if (msetup_RumbleFlag != 0) {
        msetup_RumbleTimer--;
        if (msetup_RumbleTimer == 0) {
            for (i = 0; i < msetup_Chrs.humanNum; i++) {
                RepeatVibrator(msetup_Pads[i], 5, 0, 5);
            }
            msetup_RumbleTimer = 10;
        }
    }
    if (msetup_ExitTimer == 0) {
        if (omSysExitReq != 0) {
            goto exit;
        }
        return;
    }
    if (msetup_ExitTimer != 1) {
        msetup_ExitTimer--;
        return;
    }
exit:
    if (msetup_Type == 4) {
        WipeColorSet(0xFF, 0xFF, 0xFF);
        msetup_WipeType = 11;
    } else {
        msetup_WipeType = 2;
    }
    if (msetup_WipeType >= 0) {
        WipeCreateOut(msetup_WipeType, msetup_WipeTime);
    }
    if (msetup_ExitType == 0) {
        HuAudSeqFadeOut(15);
    }
    obj->func = (void *)msetup_ExitUpdate;
}

extern s16 msetup_NextOvl;
extern s16 msetup_ExitEvent;

// Once the wipe is done, leave the overlay in the way msetup_ExitType asks for.
void msetup_ExitUpdate(void) {
    s32 stat;

    if (WipeStatGet() == 0) {
        HuWinAllKill();
        msetup_ExitHook();
        stat = 20;
        switch (msetup_ExitType) {
            case 0:
            default:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(msetup_NextOvl, msetup_ExitEvent, stat);
                break;
            case 1:
                omOvlGotoEx(msetup_NextOvl, msetup_ExitEvent, stat);
                break;
            case 3:
                omOvlGotoEx(msetup_NextOvl, msetup_ExitEvent, 0x4090);
                break;
            case 4:
                omOvlGotoEx(msetup_NextOvl, msetup_ExitEvent, 0x92);
                break;
        }
    }
}

// Load and place the models of a table that ends with data number -1.
void msetup_ModelsCreate(MsetupMdlPose *p) {
    s16 i;
    s16 m;

    for (i = 0; p->dataNum != -1; i++, p++) {
        m = msetup_ModelTbl[i] = ModelRead3(p->dataNum, p->attr);
        msetup_ModelPosSet(p, m);
        msetup_ModelMotionTbl[i] = HmfModelData[m].motionNo;
        if (msetup_ModelMotionTbl[i] != -1) {
            Hu3DMotionAttrChange(m, -1, p->motionAttr);
        }
    }
}

// Place a model. Mode 2 scales the position by 5.
void msetup_ModelPosSet(MsetupMdlPose *def, s16 mdl) {
    switch ((u32)def->mode) {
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

typedef struct MsetupMdlSlot {
    /* 0x00 */ s16 mdl;
    /* 0x02 */ s16 attr;
} MsetupMdlSlot;

// Load and place n models and store their numbers in out.
void msetup_ModelsCreateTo(MsetupMdlPose *p, MsetupMdlSlot *out, s32 n) {
    s16 i;
    s16 m;

    if (p == NULL || out == NULL) {
        return;
    }
    for (i = 0; i < n; p++, i++, out++) {
        m = out->mdl = ModelRead3(p->dataNum, p->attr);
        msetup_ModelPosSet(p, m);
        out->attr = HmfModelData[m].motionNo;
        if (out->attr >= 0) {
            Hu3DMotionAttrChange(m, -1, p->motionAttr);
        }
    }
}

// Step the overlay's own random number generator. A seed of 0 is replaced by a new one.
s32 msetup_RandStep(u32 seed) {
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

// Advance the overlay's random seed.
void msetup_RandNext(void) {
    msetup_RandSeed = msetup_RandStep(msetup_RandSeed);
}

// Random number from 0 to max - 1.
u32 msetup_RandMod(u32 max) {
    s32 next;

    next = msetup_RandStep(msetup_RandSeed);
    msetup_RandSeed = next;
    return (u32)(next & 0x7FFFFFFF) % max;
}

typedef struct MsetupCamSet {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 fov;
} MsetupCamSet;

// Apply a camera setting.
void msetup_CameraSet(MsetupCamSet *c) {
    f32 fov;

    CRot = c->rot;
    msetup_CameraRot = CRot;
    Center = c->center;
    CZoom = c->zoom;
    fov = c->fov;
    if (fov != msetup_CameraFov) {
        msetup_CameraFov = fov;
        Hu3DCamSetPerspective(0, fov, msetup_CameraNear, msetup_CameraFar);
    }
}

extern s8 msetup_CameraFixedFlag;
extern Vec msetup_CameraFixedTarget;
extern Vec msetup_CameraFixedPos;
extern f32 omOutViewDataX[];
extern f32 omOutViewDist;
extern f32 omOutViewBack;
#define MS_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MS_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MS_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Every frame, work out the camera position and up vector and apply them.
void msetup_CameraProc(void) {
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

    while (TRUE) {
        if (msetup_CameraFixedFlag == 0) {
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
            len = HuSqrtf(dx * dx + dy * dy + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            up.x = MS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            up.y = MS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            up.z = MS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            pos = msetup_CameraFixedPos;
            at = msetup_CameraFixedTarget;
            up.x = 0.0f;
            up.y = 1.0f;
            up.z = 0.0f;
        }
        omOutViewDataX[0] = pos.x;
        omOutViewDataX[1] = pos.z;
        omOutViewDataX[-1] = CRot.y;
        omOutViewDataX[2] = gCameraList->fov[0];
        omOutViewDataX[3] = omOutViewDist;
        omOutViewDataX[4] = omOutViewBack;
        Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

typedef struct MsetupCamKey {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 fov;
    /* 0x20 */ f32 t;
} MsetupCamKey; // sizeof 0x24
f32 HuCurveInterp(f32 *, f32 *, f32);
extern Vec msetup_CameraRot;
extern f32 msetup_CameraFov;

// Move the camera along a spline through the key list, calling cb every frame. The list ends with a
// zoom of 0.
void msetup_CameraPathPlay(MsetupCamKey *keys, f32 speed, void (*cb)(s16, s16, s16)) {
    f32 out[10];
    f32 val[4];
    f32 time[4];
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *d;
    f32 *o;
    MsetupCamKey *key;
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
    void (*f)(s16, s16, s16);

    f = cb;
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
        time[0] = keys[seg - 1].t;
        time[1] = keys[seg].t;
        time[2] = keys[seg + 1].t;
        time[3] = keys[seg + 2].t;
        a = (f32 *)&keys[seg - 1];
        b = (f32 *)&keys[seg];
        c = (f32 *)&keys[seg + 1];
        d = (f32 *)&keys[seg + 2];
        o = out;
        for (j = 0; j < 8; j++) {
            val[0] = *a++;
            val[1] = *b++;
            val[2] = *c++;
            val[3] = *d++;
            *o++ = HuCurveInterp(val, time, i);
        }
        Center.x = out[3];
        Center.y = out[4];
        Center.z = out[5];
        msetup_CameraRot.x = CRot.x = out[0];
        msetup_CameraRot.y = CRot.y = out[1];
        msetup_CameraRot.z = CRot.z = out[2];
        CZoom = out[6];
        gCameraList->fov[0] = msetup_CameraFov = out[7];
        if (cb != NULL) {
            f((s32)total, seg, i);
        }
        HuPrcVSleep();
    }
    seg++;
    msetup_CameraRot.x = CRot.x = keys[seg].rot.x;
    msetup_CameraRot.y = CRot.y = keys[seg].rot.y;
    msetup_CameraRot.z = CRot.z = keys[seg].rot.z;
    CZoom = keys[seg].zoom;
    Center.x = keys[seg].center.x;
    Center.y = keys[seg].center.y;
    Center.z = keys[seg].center.z;
    gCameraList->fov[0] = msetup_CameraFov = keys[seg].fov;
    HuWinPauseF = 0;
}

typedef struct MsetupSel {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ u8 chr[4];
    /* 0x08 */ u8 cpuLevel[4];
    /* 0x0C */ u8 handicap[4];
    /* 0x10 */ u8 humanNum;
    /* 0x11 */ u8 comNum;
    /* 0x12 */ u8 turns;
    /* 0x13 */ u8 bonusOn;
    /* 0x14 */ u8 padNum;
    /* 0x15 */ u8 boardNo;
    /* 0x16 */ u8 gameLength;
    /* 0x17 */ u8 easyOnly;
} MsetupSel;
extern MsetupSel msetup_Sel;

// Reset the choices and give controllers to the players, connected ones first.
void msetup_SelInit(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 n;

    for (i = 0; i < 4; i++) {
        msetup_Sel.pad[i] = 0xFF;
        msetup_Sel.chr[i] = i;
        msetup_Sel.cpuLevel[i] = 0xFF;
        msetup_Sel.handicap[i] = 0;
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (CheckControllerRead(i)) {
            msetup_Sel.pad[n] = i;
            n++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (msetup_Sel.pad[i] == 0xFF) {
            for (j = 0; j < 4; j++) {
                for (k = 0; k < 4; k++) {
                    if (msetup_Sel.pad[k] == j) {
                        break;
                    }
                }
                if (k == 4) {
                    break;
                }
            }
            msetup_Sel.pad[i] = j;
        }
    }
    msetup_Sel.turns = 0;
    msetup_Sel.gameLength = 0;
    msetup_Sel.bonusOn = 0;
    msetup_Sel.padNum = n;
    msetup_Sel.humanNum = 0;
    msetup_Sel.comNum = 4;
    msetup_Sel.boardNo = 0;
    msetup_Sel.easyOnly = 0;
    msetup_FirstPad = msetup_Sel.pad[0];
}

extern s16 msetup_IntroDoneFlag;

// Lower a star by a random amount and put it at a random angle around the lift. Returns the angle.
f32 msetup_StarPlace(Vec *v, u32 mask, f32 radius) {
    f32 ang;
    u32 n;

    n = ((u32(*)(void))msetup_RandNext)() & mask;
    v->y -= n;
    n = ((u32(*)(void))msetup_RandNext)() & 0x7FFFFFFF;
    if (msetup_IntroDoneFlag != 0) {
        n %= 120;
        n += 120;
    } else {
        n %= 360;
    }
    ang = n;
    v->x = radius * sindf(ang);
    v->z = radius * cosdf(ang);
    return ang;
}

typedef struct MsetupScrollWork {
    /* 0x00 */ f32 cloudY[3];
    /* 0x0C */ f32 skyY[3];
    /* 0x18 */ f32 cloudRot;
    /* 0x1C */ Vec starPos[3];
    /* 0x40 */ Vec cometPos[6];
} MsetupScrollWork;

// Move the sky and cloud walls and the stars upward and wrap them around, so that the lift seems
// to be going down.
void msetup_BackgroundUpdate(omObjData *obj) {
    MsetupScrollWork *w;
    Vec *v;
    f32 y;
    u16 mdl;
    s32 i;

    w = obj->data;
    for (i = 0; i < 3; i++) {
        mdl = obj->model[4 + i];
        y = w->cloudY[i];
        y += 100.0f;
        if (y >= 4000.0f) {
            y -= 12000.0f;
        }
        Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, w->cloudRot, 0.0f);
        w->cloudY[i] = y;
    }
    w->cloudRot += 2.0f;
    for (i = 0; i < 3; i++) {
        mdl = obj->model[1 + i];
        y = w->skyY[i];
        y += 60.0f;
        if (y >= 4000.0f) {
            y -= 12000.0f;
        }
        Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
        w->skyY[i] = y;
    }
    for (i = 0; i < 3; i++) {
        mdl = obj->model[7 + i];
        v = &w->starPos[i];
        v->y += 40.0f;
        if (v->y > 1000.0f) {
            v->y -= 12000.0f;
            msetup_StarPlace(v, 0xFFF, 900.00006f);
        }
        Hu3DModelPosSet(mdl, v->x, v->y, v->z);
    }
    for (i = 0; i < 6; i++) {
        mdl = obj->model[10 + i];
        v = &w->cometPos[i];
        v->y += 75.0f;
        if (v->y > 1000.0f) {
            v->y -= 12000.0f;
            y = msetup_StarPlace(v, 0xFFF, 906.00006f);
            Hu3DModelRotSet(mdl, 0.0f, y - 180.0f, 0.0f);
        }
        Hu3DModelPosSet(mdl, v->x, v->y, v->z);
    }
}

extern omObjData *msetup_BackgroundObj;
void *HuMemAllocTag(s32, s32);

// Create the background behind the lift: three cloud walls, three starry sky walls, three big
// stars and six shooting stars.
omObjData *msetup_BackgroundCreate(void) {
    omObjData *obj;
    MsetupScrollWork *w;
    Vec *v;
    f32 y;
    s16 base;
    s16 mdl;
    s32 i;

    msetup_IntroDoneFlag = 0;
    msetup_BackgroundObj = obj = omAddObj(0x17D0, 0x10, 0, -1, msetup_BackgroundUpdate);
    if (obj == NULL) {
        return NULL;
    }
    obj->model[0] = -1;
    w = HuMemAllocTag(0x88, 0x7918);
    memset(w, 0, 0x88);
    obj->data = w;
    y = 0.0f;
    base = -1;
    for (i = 0; i < 3; i++) {
        if (base < 0) {
            base = mdl = ModelRead3(0x140000, 0x2B9);
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->model[4 + i] = mdl;
        Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
        Hu3DModelScaleSet(mdl, 1.2f, 2.0f, 1.2f);
        w->cloudY[i] = y;
        y -= 4000.0f;
    }
    w->cloudRot = 0.0f;
    y = w->cloudRot;
    base = -1;
    for (i = 0; i < 3; i++) {
        if (base < 0) {
            base = mdl = ModelRead3(0x140004, 0x299);
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->model[1 + i] = mdl;
        Hu3DModelPosSet(mdl, 0.0f, y, 0.0f);
        Hu3DModelScaleSet(mdl, 1.2f, 2.0f, 1.2f);
        w->skyY[i] = y;
        y -= 4000.0f;
    }
    base = -1;
    for (i = 0; i < 3; i++) {
        if (base < 0) {
            base = mdl = ModelRead3(0x140002, 0x299);
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->model[7 + i] = mdl;
        v = &w->starPos[i];
        v->y = 0.0f;
        msetup_StarPlace(v, 0x1FFF, 900.00006f);
        Hu3DModelPosSet(mdl, v->x, v->y, v->z);
    }
    base = -1;
    for (i = 0; i < 6; i++) {
        if (base < 0) {
            base = mdl = ModelRead3(0x140005, 0x299);
        } else {
            mdl = Hu3DModelLink(base);
        }
        obj->model[10 + i] = mdl;
        v = &w->cometPos[i];
        v->y = 0.0f;
        y = msetup_StarPlace(v, 0x1FFF, 906.00006f);
        Hu3DModelPosSet(mdl, v->x, v->y, v->z);
        Hu3DModelRotSet(mdl, 0.0f, y - 180.0f, 0.0f);
    }
    return obj;
}

// Party setup step: number of players.
s16 msetup_PartyPlayerNumStep(s32 cursor) {
    msetup_StepNo = 1;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult < 0) {
        cursor--;
    } else {
        cursor++;
    }
    return cursor;
}

// Party setup step: characters. Then the characters appear on the lift.
s16 msetup_PartyCharStep(s16 sel) {
    s32 i;

    msetup_StepNo = 2;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult != -1) {
        msetup_MesWinType = 0;
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
        msetup_PlayersCreateAll(msetup_PlayerNum);
        for (i = 4; i != 0; i--) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x2DB);
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 1;
        }
        while (msetup_PlayerCmdTbl[3].cmd != 0) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Party setup step: computer skill levels. Skipped when there are no computer players.
s16 msetup_PartyCpuLevelStep(s16 sel) {
    s32 i;

    if (msetup_ComNum != 0) {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 7;
        }
        msetup_StepNo = 3;
        while (TRUE) {
            HuPrcVSleep();
            if (msetup_StepNo == 0) {
                break;
            }
        }
    } else {
        msetup_MesWinType = 1;
    }
    if (msetup_StepResult == -1) {
        HuAudFXPlay(0x2E4);
        msetup_PlayersRemoveAll(msetup_PlayerNum);
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

typedef struct MsetupStep {
    /* 0x00 */ s16 num;
    /* 0x02 */ s16 step;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ s16 result;
} MsetupStep;
extern MsetupStep msetup_StepWork;

// Party setup step: whether to use handicaps, then the star count of each player.
s16 msetup_PartyHandicapStep(s16 sel) {
    s32 i;

    if (msetup_StepWork.result < 0) {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 10;
        }
    }
    msetup_StepWork.step = 6;
    do {
        HuPrcVSleep();
    } while (msetup_StepWork.step != 0);
    if (msetup_StepWork.result == 0) {
        msetup_StepWork.step = 4;
        do {
            HuPrcVSleep();
        } while (msetup_StepWork.step != 0);
        if (msetup_StepWork.result >= 0) {
            sel++;
        }
    } else {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_Chrs.handicap[i] = 0;
        }
        if (msetup_StepWork.result < 0) {
            sel--;
        } else {
            sel++;
        }
    }
    return sel;
}

void msetup_MesAttrWait(s32, s32);

// Party setup step: board.
s16 msetup_PartyBoardStep(s16 sel) {
    s32 i;

    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 12;
    }
    msetup_MesWinType = 2;
    HuPrcVSleep();
    msetup_MesAttrWait(0x4000, 0x4000);
    msetup_StepNo = 8;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult < 0) {
        msetup_SummaryCmd(msetup_SummaryProcess, 0xFF);
    } else {
        msetup_SummaryCmd(msetup_SummaryProcess, 1);
    }
    msetup_MesWinType = 1;
    HuPrcVSleep();
    msetup_MesAttrWait(0x4000, 0x4000);
    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 11;
    }
    HuPrcVSleep();
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Party setup step: number of turns.
s16 msetup_PartyTurnStep(s32 cursor) {
    msetup_StepNo = 5;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult == -1) {
        msetup_SummaryCmd(msetup_SummaryProcess, 3);
    } else {
        msetup_SummaryCmd(msetup_SummaryProcess, 4);
    }
    if (msetup_StepResult < 0) {
        cursor--;
    } else {
        cursor++;
    }
    return cursor;
}

extern s8 msetup_EasyFlag;

// Party setup step: all Mini-Games or easy ones only.
s16 msetup_PartyMinigameStep(s16 sel) {
    s32 i;

    msetup_StepNo = 0xD;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult == 0) {
        msetup_EasyFlag = 0;
    } else {
        msetup_EasyFlag = 1;
    }
    if (msetup_StepResult == -1) {
        msetup_SummaryCmd(msetup_SummaryProcess, 6);
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Party setup step: bonus stars on or off.
s16 msetup_PartyBonusStep(s32 value) {
    msetup_StepNo = 7;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult == 0) {
        msetup_BonusFlag = 1;
    } else {
        msetup_BonusFlag = 0;
    }
    if (msetup_StepResult < 0) {
        value--;
    } else {
        value++;
    }
    return value;
}

// Party setup step: confirm the settings. -2 starts the game, 0 starts the setup over.
s16 msetup_PartyConfirmStep(s16 sel) {
    msetup_StepResult = 0;
    msetup_MesSet(0x152D);
    if (msetup_MesWait() == 0) {
        msetup_MesSet(0x152F);
        msetup_MesWait();
        sel = -2;
        HuAudFXPlay(0x2A6);
    } else {
        msetup_MesSet(0x152E);
        if (msetup_MesWait() == 0) {
            msetup_SummaryCmd(msetup_SummaryProcess, 9);
            HuAudFXPlay(0x2E4);
            msetup_PlayersRemoveAll(msetup_PlayerNum);
            sel = 0;
        } else {
            msetup_StepResult = -1;
            sel--;
        }
    }
    return sel;
}

// Camera path callback: start music 9 on frame 0x31.
void msetup_IntroPathCallback(s32 arg0, s32 arg1, s16 arg2) {
    if (arg2 == 0x31) {
        HuAudSeqPlay(9);
    }
}

extern s32 msetup_LiftModelTbl[];
extern MsetupCamSet msetup_CameraStart;
extern MsetupCamKey msetup_CameraPathIn[];
extern MsetupCamKey msetup_CameraPathBack[];
extern MsetupCamKey msetup_CameraPathStart[];
void msetup_StepProc(void);
void msetup_TumbleProc(void);
extern s32 msetup_PartyStepTbl[];
s32 msetup_SummaryCreate(void);

// Setup for a party game on a board (the game calls it Battle Royal).
void msetup_PartyMain(void) {
    s16 state[2];
    Process *proc;
    s16 i;
    s32 j;

    msetup_PlayerNum = 4;
    _ClearFlag(0);
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[2], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    proc = omAddPrcObj(msetup_StepProc, 0xBB8, 0x1000, 0);
    memset(&msetup_StepWork.step, 0, 6);
    msetup_StepWork.result = -1;
    proc->user_data = &msetup_StepWork.step;
    msetup_SummaryProcess = msetup_SummaryCreate();
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    msetup_CameraSet(&msetup_CameraStart);
    HuPrcVSleep();
    WipeCreateIn(msetup_WipeType, 0x10);
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    state[0] = 1;
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    if (_CheckFlag(0x1A) == 0) {
        _SetFlag(0x1A);
        msetup_MesSet(0x1500);
        msetup_MesWait();
    }
    msetup_MesSet(0x1502);
    msetup_MesWait();
    i = 0;
    do {
        i = ((s16(*)(s16))msetup_PartyStepTbl[i])(i);
    } while (i >= 0);
    msetup_SummaryCmd(msetup_SummaryProcess, 8);
    msetup_MesWinType = 0;
    if (i < -1) {
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0xC;
        }
        HuPrcVSleep();
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0x10;
        }
        HuAudSeqFadeOut(0x186);
        msetup_RumbleFlag = 1;
        HuAudFXPlay(0x2DF);
        msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
        GwSystem.current_board_index = msetup_Sel.boardNo;
        GwSystem.total_turns = msetup_Sel.turns;
        GwSystem.current_game_length = msetup_Sel.gameLength;
        for (j = 0; j < msetup_PlayerNum; j++) {
            GwPlayer[j].chr = msetup_Sel.chr[j];
            GwPlayer[j].star = msetup_Sel.handicap[j];
            GwPlayer[j].coin = 0;
            GwPlayer[j].pad = msetup_Sel.pad[j];
            if (msetup_Sel.cpuLevel[j] < 4) {
                GwPlayer[j].cpu_difficulty = msetup_Sel.cpuLevel[j];
                GwPlayer[j].stat = 1;
            } else {
                GwPlayer[j].cpu_difficulty = 1;
                GwPlayer[j].stat = 0;
            }
        }
        if (msetup_Sel.bonusOn) {
            _SetFlag(0x1B);
        } else {
            _ClearFlag(0x1B);
        }
        if (msetup_Sel.easyOnly) {
            _SetFlag(0x20);
        } else {
            _ClearFlag(0x20);
        }
        msetup_ExitType = 4;
        msetup_NextOvl = 0x47;
        msetup_ExitEvent = 0;
    } else {
        msetup_ExitTimer = 0x4B;
        HuAudFXPlay(0x2EC);
        msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
    }
    msetup_SummaryCmd(msetup_SummaryProcess, 0xFF);
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Duel setup step: one or two players.
s16 msetup_DuelPlayerNumStep(s32 cursor) {
    msetup_StepNo = 9;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult < 0) {
        cursor--;
    } else {
        cursor++;
    }
    return cursor;
}

// Duel setup step: characters.
s16 msetup_DuelCharStep(s16 sel) {
    s32 i;

    msetup_StepNo = 2;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult != -1) {
        msetup_MesWinType = 0;
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
        msetup_PlayersCreateAll(msetup_PlayerNum);
        HuAudFXPlay(0x2DB);
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 1;
        }
        while (msetup_PlayerCmdTbl[1].cmd != 0) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Duel setup step: computer skill level. Skipped when there is no computer player.
s16 msetup_DuelCpuLevelStep(s16 sel) {
    s32 i;

    if (msetup_ComNum != 0) {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 6;
        }
        msetup_StepNo = 3;
        while (TRUE) {
            HuPrcVSleep();
            if (msetup_StepNo == 0) {
                break;
            }
        }
    } else {
        msetup_MesWinType = 1;
    }
    if (msetup_StepResult == -1) {
        HuAudFXPlay(0x2E4);
        msetup_PlayersRemoveAll(msetup_PlayerNum);
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Duel setup step: whether to use handicaps, then each player's starting level. Without handicaps
// both start at 5.
s16 msetup_DuelHandicapStep(s16 sel) {
    s32 i;

    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 14;
    }
    msetup_StepWork.step = 11;
    do {
        HuPrcVSleep();
    } while (msetup_StepWork.step != 0);
    if (msetup_StepWork.result == 0) {
        msetup_StepWork.step = 10;
        do {
            HuPrcVSleep();
        } while (msetup_StepWork.step != 0);
        if (msetup_StepWork.result >= 0) {
            sel++;
        }
    } else {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_Chrs.handicap[i] = 5;
        }
        if (msetup_StepWork.result < 0) {
            sel--;
        } else {
            sel++;
        }
    }
    return sel;
}

// Duel setup step: board.
s16 msetup_DuelBoardStep(s16 sel) {
    s32 i;

    msetup_StepNo = 8;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult < 0) {
        msetup_SummaryCmd(msetup_SummaryProcess, 0xFF);
    } else {
        msetup_SummaryCmd(msetup_SummaryProcess, 1);
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Duel setup step: number of turns.
s16 msetup_DuelTurnStep(s32 cursor) {
    msetup_StepNo = 5;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult == -1) {
        msetup_SummaryCmd(msetup_SummaryProcess, 3);
    } else {
        msetup_SummaryCmd(msetup_SummaryProcess, 4);
    }
    if (msetup_StepResult < 0) {
        cursor--;
    } else {
        cursor++;
    }
    return cursor;
}

// Duel setup step: all Mini-Games or easy ones only.
s16 msetup_DuelMinigameStep(s16 sel) {
    s32 i;

    msetup_StepNo = 0xD;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult == 0) {
        msetup_EasyFlag = 0;
    } else {
        msetup_EasyFlag = 1;
    }
    if (msetup_StepResult == -1) {
        msetup_SummaryCmd(msetup_SummaryProcess, 6);
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Duel setup step: confirm the settings. -2 starts the game, 0 starts the setup over.
s16 msetup_DuelConfirmStep(s16 sel) {
    msetup_StepResult = 0;
    msetup_MesSet(0x241B);
    if (msetup_MesWait() == 0) {
        msetup_MesSet(0x241D);
        msetup_MesWait();
        sel = -2;
        HuAudFXPlay(0x2A6);
    } else {
        msetup_MesSet(0x241C);
        if (msetup_MesWait() == 0) {
            msetup_SummaryCmd(msetup_SummaryProcess, 9);
            HuAudFXPlay(0x2E4);
            msetup_PlayersRemoveAll(msetup_PlayerNum);
            sel = 0;
        } else {
            msetup_StepResult = -1;
            sel--;
        }
    }
    return sel;
}

extern s32 msetup_DuelStepTbl[];

// Setup for a duel game on a duel board.
void msetup_DuelMain(void) {
    s16 state[2];
    Process *proc;
    s16 i;
    s32 j;

    msetup_PlayerNum = 2;
    _ClearFlag(0);
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[1], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    proc = omAddPrcObj(msetup_StepProc, 0xBB8, 0x1000, 0);
    memset(&msetup_StepWork.step, 0, 6);
    msetup_StepWork.result = -1;
    proc->user_data = &msetup_StepWork.step;
    msetup_SummaryProcess = msetup_SummaryCreate();
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    msetup_CameraSet(&msetup_CameraStart);
    HuPrcVSleep();
    for (j = 0; j < msetup_PlayerNum; j++) {
        msetup_Sel.handicap[j] = 5;
    }
    WipeCreateIn(msetup_WipeType, 0x10);
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    state[0] = 1;
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    if (_CheckFlag(0x19) == 0) {
        _SetFlag(0x19);
        msetup_MesSet(0x2400);
        msetup_MesWait();
    }
    msetup_MesSet(0x2402);
    msetup_MesWait();
    i = 0;
    do {
        i = ((s16(*)(s16))msetup_DuelStepTbl[i])(i);
    } while (i >= 0);
    msetup_SummaryCmd(msetup_SummaryProcess, 8);
    msetup_MesWinType = 0;
    if (i < -1) {
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0xC;
        }
        HuPrcVSleep();
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0x10;
        }
        HuAudSeqFadeOut(0x186);
        msetup_RumbleFlag = 1;
        HuAudFXPlay(0x2DF);
        msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
        GwSystem.current_board_index = msetup_Sel.boardNo;
        GwSystem.total_turns = msetup_Sel.turns;
        for (j = 0; j < msetup_PlayerNum; j++) {
            GwPlayer[j].chr = msetup_Sel.chr[j];
            GwPlayer[j].star = msetup_Sel.handicap[j];
            GwPlayer[j].coin = 0;
            GwPlayer[j].pad = msetup_Sel.pad[j];
            if (msetup_Sel.cpuLevel[j] < 4) {
                GwPlayer[j].cpu_difficulty = msetup_Sel.cpuLevel[j];
                GwPlayer[j].stat = 1;
            } else {
                GwPlayer[j].cpu_difficulty = 1;
                GwPlayer[j].stat = 0;
            }
        }
        if (msetup_Sel.easyOnly) {
            _SetFlag(0x20);
        } else {
            _ClearFlag(0x20);
        }
        msetup_ExitType = 3;
        msetup_NextOvl = 0x5A;
        msetup_ExitEvent = 0;
    } else {
        msetup_ExitTimer = 0x4B;
        HuAudFXPlay(0x2EC);
        msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
    }
    msetup_SummaryCmd(msetup_SummaryProcess, 0xFF);
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern u8 msetup_StoryBoardTbl[];
extern u8 msetup_StoryDuelFlagTbl[];
extern u8 msetup_StoryRivalTbl[];

// Set the board, turns and players of the current story mode stage.
void msetup_StoryPlayersSet(void) {
    u8 others[4];
    s16 isDuel;
    u8 rival;
    s8 star;
    s32 n;
    s32 i;
    u32 r;
    u8 c;
    u32 a;
    u32 b;
    GwSystem.current_board_index = msetup_StoryBoardTbl[GwStory.stage];
    GwSystem.current_game_length = 0;
    isDuel = msetup_StoryDuelFlagTbl[GwStory.stage];
    star = 0;
    if (isDuel == 1) {
        GwSystem.total_turns = 20;
        star = 5;
    } else {
        GwSystem.total_turns = 15;
    }
    GwPlayer[0].chr = GwStory.chr;
    GwPlayer[0].star = star;
    GwPlayer[0].pad = msetup_FirstPad;
    GwPlayer[0].cpu_difficulty = 1;
    GwPlayer[0].stat = 0;
    GwPlayer[0].coin = 0;
    rival = msetup_StoryRivalTbl[GwStory.stage];
    if (rival == GwStory.chr) {
        rival = 1;
    }
    n = 0;
    if (isDuel == 1) {
        GwPlayer[1].chr = rival;
        GwPlayer[1].star = star;
        GwPlayer[1].pad = msetup_Pads[1];
        GwPlayer[1].cpu_difficulty = GwStory.difficulty;
        GwPlayer[1].stat = 1;
        GwPlayer[1].coin = 0;
        return;
    }
    c = 0;
    do {
        if (c != GwStory.chr) {
            if (c != rival) {
                others[n++] = c;
            }
        }
        c++;
    } while (n < 4);
    for (n = 0x60; n != 0; n--) {
        r = ((u32(*)(void))msetup_RandNext)();
        a = r & 3;
        b = (r >> 2) & 3;
        c = others[a];
        others[a] = others[b];
        others[b] = c;
    }

    i = 1;
    if (GwStory.stage >= 11) {
        GwPlayer[i].chr = rival;
        GwPlayer[i].star = star;
        GwPlayer[i].pad = msetup_Pads[i];
        GwPlayer[i].cpu_difficulty = GwStory.difficulty;
        GwPlayer[i].stat = 1;
        GwPlayer[i].coin = 0;
        i++;
    }
    for (n = 0; i < 4; i++, n++) {
        GwPlayer[i].chr = others[n];
        GwPlayer[i].star = star;
        GwPlayer[i].pad = msetup_Pads[i];
        GwPlayer[i].cpu_difficulty = GwStory.difficulty;
        GwPlayer[i].stat = 1;
        GwPlayer[i].coin = 0;
    }
}

extern s32 msetup_StoryRoundMesTbl[];
void msetup_StoryPlayersSet(void);

// Introduction to a story mode board game, then start it.
void msetup_StoryPartyMain(void) {
    s16 state[2];
    Process *proc;
    s32 i;
    s32 loop;

    msetup_PlayerNum = 4;
    msetup_StoryPlayersSet();
    msetup_Sel.boardNo = GwSystem.current_board_index;
    msetup_Sel.turns = GwSystem.total_turns;
    msetup_Sel.easyOnly = _CheckFlag(0x29);
    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_Sel.chr[i] = GwPlayer[i].chr;
        msetup_Sel.handicap[i] = GwPlayer[i].star;
        msetup_Sel.pad[i] = GwPlayer[i].pad;
        if (GwPlayer[i].stat & 1) {
            msetup_Sel.cpuLevel[i] = GwPlayer[i].cpu_difficulty;
        } else {
            msetup_Sel.cpuLevel[i] = 0xFF;
        }
    }
    msetup_Sel.humanNum = 1;
    msetup_Sel.comNum = 3;
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[2], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    proc = omAddPrcObj(msetup_StepProc, 0xBB8, 0x1000, 0);
    memset(&msetup_StepWork.step, 0, 6);
    msetup_StepWork.result = -1;
    proc->user_data = &msetup_StepWork.step;
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    msetup_CameraSet(&msetup_CameraStart);
    msetup_PlayersCreateAll(msetup_PlayerNum);
    HuPrcVSleep();
    WipeCreateIn(msetup_WipeType, 0x10);
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    state[0] = 1;
    HuAudFXPlay(0x2DB);
    msetup_PlayerCmdTbl[0].cmd = 1;
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    msetup_MesClear();
    msetup_MesInsert(msetup_Sel.chr[0] + 0x1C00, 0);
    msetup_MesSet(0x1A00);
    msetup_MesWait();
    msetup_MesSet(msetup_StoryRoundMesTbl[msetup_Sel.boardNo]);
    msetup_MesWait();
    msetup_MesSet(0x1A07);
    msetup_MesWait();
    msetup_MesClear();
    msetup_MesWinType = 2;
    msetup_StepWork.step = 0xC;
    do {
        HuPrcVSleep();
    } while (msetup_StepWork.step != 0);
    msetup_MesWinType = 1;
    HuPrcVSleep();
    msetup_MesAttrWait(0x4000, 0x4000);
    msetup_MesSet(0x1A08);
    msetup_MesWait();
    msetup_MesWinType = 0;
    HuAudFXPlay(0x2DB);
    for (i = 1; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 1;
    }
    i = 7;
    do {
        i--;
        HuPrcVSleep();
    } while (i != 0);
    msetup_PlayerCmdTbl[0].cmd = 0x11;
    while (msetup_PlayerCmdTbl[msetup_PlayerNum - 1].cmd != 0) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesSet(0x1A09);
    msetup_MesWait();
    msetup_MesSet(0x1A0A);
    msetup_MesWait();
    msetup_MesSet(0x1A0B);
    msetup_MesWait();
    msetup_MesSet(msetup_Sel.easyOnly ? 0x1A10 : 0x1A0F);
    msetup_MesWait();
    msetup_MesSet(0x1A0C);
    msetup_MesWait();
    loop = 1;
    do {
        msetup_MesSet(0x1A0D);
        if (msetup_MesWait() == 0) {
            msetup_MesSet(0x1A0E);
            msetup_MesWait();
            HuAudFXPlay(0x2A6);
            msetup_MesWinType = 0;
            for (i = 0; i < msetup_PlayerNum; i++) {
                msetup_PlayerCmdTbl[i].cmd = 0x10;
            }
            HuAudSeqFadeOut(0x186);
            msetup_RumbleFlag = 1;
            HuAudFXPlay(0x2DF);
            msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
            _ClearFlag(0);
            _ClearFlag(0x28);
            _SetFlag(0x1B);
            if (msetup_Sel.easyOnly) {
                _SetFlag(0x20);
            } else {
                _ClearFlag(0x20);
            }
            GwSystem.playMode = 5;
            msetup_ExitType = 4;
            msetup_NextOvl = 0x47;
            msetup_ExitEvent = 0;
            omOvlHisChg(0, 0x7D, 0, 0x4090);
            omovlhisidx++;
            loop = 0;
        } else {
            msetup_MesSet(0x1501);
            if (msetup_MesWait() == 0) {
                loop = 0;
                msetup_MesWinType = 0;
                msetup_ExitTimer = 0x4B;
                HuAudFXPlay(0x2EC);
                msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
            }
        }
    } while (loop != 0);
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s32 msetup_StoryDuelRoundMesTbl[];
extern s32 msetup_StoryRivalMesTbl[];
extern s32 msetup_StoryLuigiMesTbl[];

// Introduction to a story mode duel, then start it.
void msetup_StoryDuelMain(void) {
    s16 state[2];
    Process *proc;
    s32 i;
    s32 loop;

    msetup_PlayerNum = 2;
    msetup_StoryPlayersSet();
    msetup_Sel.boardNo = GwSystem.current_board_index;
    msetup_Sel.turns = GwSystem.total_turns;
    msetup_Sel.easyOnly = _CheckFlag(0x29);
    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_Sel.chr[i] = GwPlayer[i].chr;
        msetup_Sel.handicap[i] = GwPlayer[i].star;
        msetup_Sel.pad[i] = GwPlayer[i].pad;
        if (GwPlayer[i].stat & 1) {
            msetup_Sel.cpuLevel[i] = GwPlayer[i].cpu_difficulty;
        } else {
            msetup_Sel.cpuLevel[i] = 0xFF;
        }
    }
    msetup_Sel.humanNum = 1;
    msetup_Sel.comNum = 1;
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[1], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    proc = omAddPrcObj(msetup_StepProc, 0xBB8, 0x1000, 0);
    memset(&msetup_StepWork.step, 0, 6);
    msetup_StepWork.result = -1;
    proc->user_data = &msetup_StepWork.step;
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    msetup_CameraSet(&msetup_CameraStart);
    msetup_PlayersCreateAll(msetup_PlayerNum);
    HuPrcVSleep();
    WipeCreateIn(msetup_WipeType, 0x10);
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    state[0] = 1;
    HuAudFXPlay(0x2DB);
    msetup_PlayerCmdTbl[0].cmd = 1;
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    msetup_MesInsert(msetup_Sel.chr[0] + 0x1C00, 0);
    msetup_MesSet(0x2900);
    msetup_MesWait();
    msetup_MesSet(msetup_StoryDuelRoundMesTbl[msetup_Sel.boardNo]);
    msetup_MesWait();
    msetup_MesSet(0x2907);
    msetup_MesWait();
    msetup_StepWork.step = 0xC;
    do {
        HuPrcVSleep();
    } while (msetup_StepWork.step != 0);
    msetup_MesSet(0x2908);
    msetup_MesWait();
    HuAudFXPlay(0x2DB);
    for (i = 1; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 1;
    }
    i = 7;
    do {
        i--;
        HuPrcVSleep();
    } while (i != 0);
    msetup_PlayerCmdTbl[0].cmd = 0x11;
    while (msetup_PlayerCmdTbl[msetup_PlayerNum - 1].cmd != 0) {
        HuPrcVSleep();
    }
    if (msetup_Sel.chr[1] != 1) {
        msetup_MesSet(msetup_StoryRivalMesTbl[msetup_Sel.chr[1]]);
    } else {
        msetup_MesSet(msetup_StoryLuigiMesTbl[msetup_Sel.boardNo]);
    }
    msetup_MesWait();
    msetup_MesSet(0x2914);
    msetup_MesWait();
    msetup_MesSet(0x2915);
    msetup_MesWait();
    msetup_MesSet(0x2916);
    msetup_MesWait();
    msetup_MesSet(msetup_Sel.easyOnly ? 0x291A : 0x2919);
    msetup_MesWait();
    loop = 1;
    do {
        msetup_MesSet(0x2917);
        if (msetup_MesWait() == 0) {
            msetup_MesSet(0x2918);
            msetup_MesWait();
            HuAudFXPlay(0x2A6);
            msetup_MesWinType = 0;
            for (i = 0; i < msetup_PlayerNum; i++) {
                msetup_PlayerCmdTbl[i].cmd = 0x10;
            }
            HuAudSeqFadeOut(0x186);
            msetup_RumbleFlag = 1;
            HuAudFXPlay(0x2DF);
            msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
            _ClearFlag(0);
            _ClearFlag(0x28);
            if (msetup_Sel.easyOnly) {
                _SetFlag(0x20);
            } else {
                _ClearFlag(0x20);
            }
            GwSystem.playMode = 6;
            msetup_ExitType = 3;
            msetup_NextOvl = 0x5A;
            msetup_ExitEvent = 0;
            omOvlHisChg(0, 0x7D, 0, 0x4090);
            omovlhisidx++;
            loop = 0;
        } else {
            msetup_MesSet(0x1501);
            if (msetup_MesWait() == 0) {
                loop = 0;
                msetup_MesWinType = 0;
                msetup_ExitTimer = 0x4B;
                HuAudFXPlay(0x2EC);
                msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
            }
        }
    } while (loop != 0);
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Mini-Game Room setup step: greeting.
s16 msetup_RoomGreetStep(s16 sel) {
    if (msetup_StepResult < 0) {
        return sel - 1;
    }
    msetup_MesSet(0x4900);
    msetup_MesWait();
    msetup_MesSet(0x4902);
    msetup_MesWait();
    return sel + 1;
}

// Mini-Game Room setup step in story mode: greeting with the character's name.
s16 msetup_StoryRoomGreetStep(s16 sel) {
    if (msetup_StepResult < 0) {
        return sel - 1;
    }
    msetup_MesInsert(msetup_Chrs.chr + 0x1C00, 0);
    msetup_MesSet(0x4A00);
    msetup_MesWait();
    msetup_MesSet(0x4A02);
    msetup_MesWait();
    return sel + 1;
}

void msetup_PlayersCreate(s32, s32);

// Story mode Mini-Game Room setup step: choose the computer characters.
s16 msetup_StoryRoomCharStep(s16 sel) {
    s32 i;

    msetup_StepNo = 2;
    do {
        HuPrcVSleep();
    } while (msetup_StepNo != 0);
    if (msetup_StepResult != -1) {
        msetup_MesWinType = 0;
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
        msetup_PlayersCreate(1, msetup_PlayerNum);
        for (i = 4; i != 0; i--) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x2DB);
        for (i = 1; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 1;
        }
        for (i = 7; i != 0; i--) {
            HuPrcVSleep();
        }
        msetup_PlayerCmdTbl[0].cmd = 0x11;
        while (msetup_PlayerCmdTbl[msetup_PlayerNum - 1].cmd != 0) {
            HuPrcVSleep();
        }
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Story mode Mini-Game Room setup step: computer skill levels.
s16 msetup_StoryRoomCpuLevelStep(s16 sel) {
    s32 i;

    if (msetup_ComNum != 0) {
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 7;
        }
        msetup_StepNo = 3;
        while (TRUE) {
            HuPrcVSleep();
            if (msetup_StepNo == 0) {
                break;
            }
        }
    } else {
        msetup_MesWinType = 1;
    }
    if (msetup_StepResult == -1) {
        HuAudFXPlay(0x2E4);
        msetup_PlayersRemove(1, msetup_PlayerNum);
    }
    if (msetup_StepResult < 0) {
        sel--;
    } else {
        sel++;
    }
    return sel;
}

// Mini-Game Room setup step: confirm the settings. -2 starts, 1 chooses again.
s16 msetup_RoomConfirmStep(s16 sel) {
    msetup_StepResult = 0;
    msetup_MesSet(0x4919);
    if (msetup_MesWait() == 0) {
        msetup_MesSet(0x491B);
        msetup_MesWait();
        sel = -2;
        HuAudFXPlay(0x2A6);
    } else {
        msetup_MesSet(0x491A);
        if (msetup_MesWait() == 0) {
            HuAudFXPlay(0x2E4);
            msetup_PlayersRemoveAll(msetup_PlayerNum);
            sel = 1;
        } else {
            msetup_StepResult = -1;
            sel--;
        }
    }
    return sel;
}

void msetup_PlayersRemove(s32, s32);

// Story mode confirm step. Choosing again keeps the first character on the lift.
s16 msetup_StoryRoomConfirmStep(s16 sel) {
    msetup_StepResult = 0;
    msetup_MesSet(0x4919);
    if (msetup_MesWait() == 0) {
        msetup_MesSet(0x491B);
        msetup_MesWait();
        sel = -2;
        HuAudFXPlay(0x2A6);
    } else {
        msetup_MesSet(0x491A);
        if (msetup_MesWait() == 0) {
            HuAudFXPlay(0x2E4);
            msetup_PlayersRemove(1, msetup_PlayerNum);
            sel = 1;
        } else {
            msetup_StepResult = -1;
            sel--;
        }
    }
    return sel;
}

// Shared Mini-Game Room setup: run the step list, then go to the Mini-Game mode overlay.
void msetup_RoomMain(s32 *tbl) {
    s16 state[2];
    Process *proc;
    s16 i;
    s32 j;

    msetup_PlayerNum = 4;
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[0], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    proc = omAddPrcObj(msetup_StepProc, 0xBB8, 0x1000, 0);
    memset(&msetup_StepWork.step, 0, 6);
    msetup_StepWork.result = -1;
    proc->user_data = &msetup_StepWork.step;
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    if (msetup_Type == 6) {
        msetup_PlayersCreate(0, 1);
    }
    msetup_CameraSet(&msetup_CameraStart);
    HuPrcVSleep();
    WipeCreateIn(msetup_WipeType, 0x10);
    msetup_StepResult = 0;
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    if (msetup_Type == 6) {
        HuAudFXPlay(0x2DB);
        msetup_PlayerCmdTbl[0].cmd = 1;
    }
    state[0] = 1;
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    i = 0;
    do {
        i = ((s16(*)(s16))tbl[i])(i);
    } while (i >= 0);
    msetup_MesWinType = 0;
    if (i < -1) {
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0xC;
        }
        HuPrcVSleep();
        for (j = 0; j < msetup_PlayerNum; j++) {
            msetup_PlayerCmdTbl[j].cmd = 0x10;
        }
        HuAudSeqFadeOut(0x186);
        msetup_RumbleFlag = 1;
        HuAudFXPlay(0x2DF);
        msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
        for (j = 0; j < msetup_PlayerNum; j++) {
            GwPlayer[j].chr = msetup_Sel.chr[j];
            GwPlayer[j].star = msetup_Sel.handicap[j];
            GwPlayer[j].coin = 0;
            GwPlayer[j].pad = msetup_Sel.pad[j];
            if (msetup_Sel.cpuLevel[j] < 4) {
                GwPlayer[j].cpu_difficulty = msetup_Sel.cpuLevel[j];
                GwPlayer[j].stat = 1;
            } else {
                GwPlayer[j].cpu_difficulty = 1;
                GwPlayer[j].stat = 0;
            }
        }
        msetup_ExitType = 1;
        msetup_NextOvl = 0x69;
        msetup_ExitEvent = 0;
    } else {
        msetup_ExitTimer = 0x4B;
        HuAudFXPlay(0x2EC);
        msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
    }
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Mini-Game Room setup with the player count and characters chosen here.
void msetup_RoomMultiMain(void) {
    msetup_RoomMain(&msetup_RoomStepTbl);
}

extern s32 msetup_StoryRoomStepTbl;

// Mini-Game Room setup for one player with the story mode character against three computers.
void msetup_RoomStoryMain(void) {
    msetup_Chrs.humanNum = 1;
    msetup_Chrs.comNum = 3;
    msetup_Chrs.chr = GwStory.chr;
    msetup_Chrs.cpuLevel0 = 0xFF;
    msetup_RoomMain(&msetup_StoryRoomStepTbl);
}

extern s32 msetup_PartyRuleMesTbl[];
extern s32 msetup_DuelRuleMesTbl[];
s32 msetup_MesKeyGet(void);
omObjData *msetup_SparkleCreate(void);

// Introduce the party (mode 0) or duel (mode 1) rule explanation with fixed computer players, then
// start it.
void msetup_RuleMapMain(s16 mode) {
    s16 state[2];
    Process *proc;
    s32 *tbl;
    s32 i;
    s32 star;

    switch (mode) {
        default:
        case 0:
            msetup_PlayerNum = 4;
            msetup_Sel.humanNum = 1;
            msetup_Sel.comNum = 3;
            msetup_Sel.chr[0] = 3;
            msetup_Sel.chr[1] = 2;
            msetup_Sel.chr[2] = 0;
            msetup_Sel.chr[3] = 4;
            tbl = msetup_PartyRuleMesTbl;
            i = 2;
            break;
        case 1:
            msetup_PlayerNum = 2;
            msetup_Sel.humanNum = 1;
            msetup_Sel.comNum = 1;
            msetup_Sel.chr[0] = 0;
            msetup_Sel.chr[1] = 1;
            tbl = msetup_DuelRuleMesTbl;
            i = 1;
            break;
    }
    Hu3DModelPosSet(ModelRead3(msetup_LiftModelTbl[i], 0x2B9), 0.0f, -37.5f, 100.0f);
    msetup_BackgroundCreate();
    msetup_SparkleCreate();
    proc = omAddPrcObj(msetup_TumbleProc, 0x3E8, 0x600, 0);
    memset(state, 0, 4);
    proc->user_data = state;
    msetup_CameraSet(&msetup_CameraStart);
    msetup_PlayersCreateAll(msetup_PlayerNum);
    HuPrcVSleep();
    WipeCreateIn(msetup_WipeType, 0x10);
    HuAudFXPlay(0x2D8);
    msetup_CameraPathPlay(msetup_CameraPathIn, 22.0f, (void (*)(s16, s16, s16))msetup_IntroPathCallback);
    msetup_IntroDoneFlag = 1;
    state[0] = 1;
    HuAudFXPlay(0x2DB);
    for (i = 0; i < msetup_PlayerNum; i++) {
        msetup_PlayerCmdTbl[i].cmd = 1;
    }
    while (state[0] == 1) {
        HuPrcVSleep();
    }
    msetup_MesWinType = 1;
    msetup_MesAttrWait(0x4000, 0x4000);
    msetup_MesClear();
    for (i = 0; i < 4; i++) {
        msetup_MesSet(tbl[i]);
        msetup_MesWait();
        if (msetup_MesKeyGet() & 0x4000) {
            msetup_MesSet(tbl[4]);
            if (msetup_MesWait() == 0) {
                break;
            }
        }
    }
    if (i < 4) {
        msetup_MesWinType = 0;
        msetup_ExitTimer = 0x4B;
        HuAudFXPlay(0x2EC);
        msetup_CameraPathPlay(msetup_CameraPathBack, 25.0f, NULL);
    } else {
        HuAudFXPlay(0x2A6);
        msetup_MesWinType = 0;
        for (i = 0; i < msetup_PlayerNum; i++) {
            msetup_PlayerCmdTbl[i].cmd = 0x10;
        }
        HuAudSeqFadeOut(0x186);
        msetup_RumbleFlag = 1;
        HuAudFXPlay(0x2DF);
        msetup_CameraPathPlay(msetup_CameraPathStart, 22.0f, NULL);
        _ClearFlag(0);
        GwSystem.current_board_index = 6;
        GwSystem.total_turns = 20;
        GwSystem.current_game_length = 0;
        switch (mode) {
            default:
            case 0:
                msetup_ExitType = 4;
                msetup_NextOvl = 0x47;
                msetup_ExitEvent = 0;
                star = 0;
                break;
            case 1:
                msetup_ExitType = 3;
                msetup_NextOvl = 0x5A;
                msetup_ExitEvent = 0;
                star = 5;
                break;
        }
        for (i = 0; i < msetup_PlayerNum; i++) {
            GwPlayer[i].chr = msetup_Sel.chr[i];
            GwPlayer[i].star = star;
            GwPlayer[i].pad = msetup_FirstPad;
            GwPlayer[i].cpu_difficulty = 1;
            GwPlayer[i].stat = 1;
            GwPlayer[i].coin = 0;
        }
    }
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Rule map introduction for party games.
void msetup_PartyRuleMapMain(void) {
    msetup_RuleMapMain(0);
}

// Rule map introduction for duel games.
void msetup_DuelRuleMapMain(void) {
    msetup_RuleMapMain(1);
}

// Does nothing. Called just before the overlay exits.
void msetup_ExitHook(void) {
}
