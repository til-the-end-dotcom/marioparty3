#include "common.h"
#include "msetup.h"

typedef struct MsCurItem {
    /* 0x0 */ s16 spr;
    /* 0x2 */ s16 on;
    /* 0x4 */ s16 off;
    /* 0x6 */ s16 state;
} MsCurItem;

typedef struct MsCurPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} MsCurPos;

typedef struct MsCurWork {
    /* 0x00 */ MsCurItem *items;
    /* 0x04 */ MsCurPos pos;
    /* 0x08 */ MsCurPos *tbl;
    /* 0x0C */ s16 cursor;
    /* 0x0E */ s16 cmd;
    /* 0x10 */ s16 time;
    /* 0x12 */ s16 pad;
    /* 0x14 */ s16 kind;
    /* 0x16 */ s16 num;
    /* 0x18 */ s16 result;
} MsCurWork;

typedef struct MsCurIcons {
    s16 order[4];
    s16 slot[4];
    s16 spr[4];
    s16 espr[4];
} MsCurIcons;

extern s32 msetup_CursorSprTbl[];
extern s16 msetup_CharVoiceTbl[];
extern s32 msetup_PartyCharMesTbl[];
extern s32 msetup_DuelCharMesTbl[];
extern s32 msetup_RoomCharMesTbl[];
extern s32 msetup_StoryRoomCharMesTbl[];
extern s16 msetup_PartnerSel;
s16 msetup_CursorMoveGet(MsCurPos *, u8 *, s32, s16, s16, s16);

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC
extern MotionLinkWork *HmfAnimTbl;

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
void msetup_PanelPairCreate(Array2D *, s32, f32);
void msetup_PanelsDynamicFree(s16 (*)[18], s32);
void msetup_PanelsSpin(void *, s16, s16, f32, f32, f32, f32, s16);
void msetup_SummarySet(Process *, s32, s16, s16);
extern s32 msetup_SummaryProcess;
extern s32 msetup_BoardSprTbl[];
extern s32 msetup_DuelBoardSprTbl[];
extern s32 msetup_BoardMesTbl[];
extern s32 msetup_DuelBoardMesTbl[];
extern s16 msetup_Type;
extern s16 msetup_FirstPad;
extern u8 msetup_BoardNo; // board index chosen
extern s16 msetup_MesWin;
typedef struct MsetupSel5 {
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
} MsetupSel5;
extern MsetupSel5 msetup_Sel;

typedef struct MsetupStepData {
    char step[0x04];
    s16 result;
} MsetupStepData;

s32 _CheckFlag(s32);            /* extern */
s16 HuSprResRead(void *); /* extern */

s32 msetup_BoardSelect(MsetupStepData *stepData);

void msetup_PlayersCreate(s32, s32);

void msetup_PlayersRemove(s32, s32);

s32 HuAnimDataRead(void *);

extern s32 msetup_SummaryWork[];
void msetup_SummaryProc(void);

typedef struct MsetupSwirlInitPart {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ f32 height;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} MsetupSwirlInitPart; // size 0x30

typedef struct MsetupSwirlInitWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ MsetupSwirlInitPart *particles;
} MsetupSwirlInitWork;

void HuParticleSetup(s16, s32, s32, void (*)(s16));
void msetup_SwirlUpdate(s16);

typedef struct MsetupSummarySlots {
    /* 0x00 */ s16 cmd[2];
    /* 0x04 */ s16 mdl[8];
    /* 0x14 */ s16 spr[8];
} MsetupSummarySlots;

s16 msetup_TwoChoiceSelect(s32, s32, s32 *, s32);
extern s32 msetup_HandicapMesTbl[];

s16 msetup_TwoChoiceSelect(s32, s32, s32 *, s32);
extern s32 msetup_BonusMesTbl[];

s16 msetup_TwoChoiceSelect(s32, s32, s32 *, s32);
extern s32 msetup_DuelHandicapMesTbl[];

typedef struct MsetupPlayerCmd {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 cmd;
    /* 0x04 */ char unk04[0x10];
} MsetupPlayerCmd; // sizeof 0x14
extern MsetupPlayerCmd msetup_PlayerCmdTbl[];

extern s32 msetup_DuelMinigameMesTbl[];
extern s32 msetup_MinigameMesTbl[];

typedef struct MsetupSparkleWork {
    /* 0x00 */ Vec pos[4];
    /* 0x30 */ s16 spread[5];
    /* 0x3A */ s16 num;
} MsetupSparkleWork;

s32 HuWinAttrGet(s16);

typedef struct MsetupSparkleCount {
    /* 0x00 */ char unk00[0x3A];
    /* 0x3A */ s16 num;
} MsetupSparkleCount;

extern TextWindow *D_800CC69C_main;

extern s8 D_800CBB6E_main[];

typedef struct MsetupMpAttr {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ s8 unk03;
    /* 0x04 */ char unk04[5];
    /* 0x09 */ u8 unk09;
    /* 0x0A */ char unk0A[6];
} MsetupMpAttr; // sizeof 0x10

typedef struct MsetupMpAttrList {
    /* 0x00 */ char unk00[0x84];
    /* 0x84 */ MsetupMpAttr *ents;
} MsetupMpAttrList;

extern s16 msetup_PlayerNumSlotTbl[4][4];
extern s16 msetup_PlayerNumSlot3Tbl[4][4];
extern Vec msetup_PlayerNumPanelPosTbl[];

void HmfAnimSpeedSet(s16, f32);
u16 HmfAnimRead(void *, s32, char *);
extern s32 msetup_PlayerNumSprTbl[];
extern f32 msetup_PlayerNumSlotRotTbl[];
extern f32 msetup_HumanNumTbl[];
extern s32 msetup_PlayerNumMesTbl[];
extern char msetup_PanelTexName[];

// Set bit 0x80 of an entry in a list at offset 0x84, probably a material of a model. Not called
// from C.
void msetup_MpAttrFlagSet(MsetupMpAttrList *menu, s16 i) {
    if (menu->ents[i].unk03 != -1) {
        menu->ents[i].unk09 |= 0x80;
    }
}

// Clear bit 0x80 of such an entry. Not called from C.
void msetup_MpAttrFlagClear(MsetupMpAttrList *menu, s16 i) {
    if (menu->ents[i].unk03 != -1) {
        menu->ents[i].unk09 &= 0x7F;
    }
}

typedef struct MsetupTexEnt {
    /* 0x00 */ char name[0x22];
    /* 0x22 */ u16 hash;
    /* 0x24 */ char unk24[0x10];
} MsetupTexEnt; // sizeof 0x34
extern MsetupTexEnt *HuTexTbl;
s16 HmfStringHash(char *);
s32 strcmp(const char *, const char *);
void osSyncPrintf(const char *, ...);

// Find the material that uses the named texture, or -1. The original name is mSetupGetMpAttrIdx.
s16 msetup_MpAttrIdxGet(s16 mdl, char *name) {
    HmfData *hmf;
    MsetupTexEnt *found;
    s32 i;
    s16 hash;

    hmf = HmfModelData[mdl].hmf;
    hash = HmfStringHash(name);
    found = NULL;
    for (i = 0; i < 128; i++) {
        if (HuTexTbl[i].hash == hash && strcmp(HuTexTbl[i].name, name) == 0) {
            found = &HuTexTbl[i];
            break;
        }
    }
    if (i == 128 || found == NULL) {
        osSyncPrintf("Can't Find TextureName! mSetupGetMpAttrIdx\n");
        return -1;
    }
    for (i = 0; i < hmf->unk12; i++) {
        if ((void *)hmf->unk84[i].unkC == found) {
            break;
        }
    }
    if (i >= hmf->unk12) {
        i = -1;
    }
    return i;
}

// Find the closest free cursor position in the given direction, or -1. A position is in the
// direction when the two unit vectors differ by at most 0.5.
s16 msetup_CursorNearFind(MsCurPos *pos, u8 *used, s16 n, s16 cur, s16 dx, s16 dy) {
    f32 cx;
    f32 cy;
    f32 len;
    f32 best;
    f32 vx;
    f32 vy;
    f32 d;
    f32 nx;
    f32 ny;
    f32 ux;
    f32 uy;
    s16 sel;
    s16 i;

    cx = pos[cur].x;
    cy = pos[cur].y;
    len = HuSqrtf(dx * dx + dy * dy);
    if (len == 0.0f) {
        return cur;
    }
    ux = dx / len;
    uy = dy / len;
    best = 100000.0f;
    sel = -1;
    for (i = 0; i < n; i++) {
        if (i == cur || used[i] != 0) {
            continue;
        }
        vx = cx - pos[i].x;
        vy = cy - pos[i].y;
        d = HuSqrtf(vx * vx + vy * vy);
        if (d != 0.0f) {
            nx = vx / d;
            ny = vy / d;
        } else {
            nx = ny = 0.0f;
        }
        vx = ux - nx;
        vy = uy - ny;
        ny = vx * vx + vy * vy;
        if (!(ny > 0.25f) && d < best) {
            best = d;
            sel = i;
        }
    }
    return sel;
}

s16 msetup_CursorNearFind(MsCurPos *, u8 *, s16, s16, s16, s16);

// Turn the stick or D-pad into a direction and find the next cursor position.
s16 msetup_CursorMoveGet(MsCurPos *pos, u8 *buf, s32 a2, s16 a3, s16 pad, s16 btn) {
    s16 dx;
    s16 dy;

    dx = -D_800CBB6E_main[pad];
    dy = D_800D20A1_main[pad];
    if (btn & 0x200) {
        if (dx < 30) {
            dx = 100;
        }
    } else if (btn & 0x100) {
        if (dx > -30) {
            dx = -100;
        }
    }
    if (btn & 0x800) {
        if (dy < 30) {
            dy = 100;
        }
    } else if (btn & 0x400) {
        if (dy > -30) {
            dy = -100;
        }
    }
    return msetup_CursorNearFind(pos, buf, a2, a3, dx, dy);
}

// Held buttons of a pad, with the stick added as direction bits.
s16 msetup_PadDirGet(s16 pad) {
    u16 buttons = D_800CDA7C_main[pad];
    s8 stickY = D_800D20A1_main[pad];
    s8 stickX = D_800CBB6E_main[pad];

    if (stickX > 30) {
        buttons |= 0x100;
    } else if (stickX < -30) {
        buttons |= 0x200;
    }
    if (stickY > 30) {
        buttons |= 0x800;
    } else if (stickY < -30) {
        buttons |= 0x400;
    }
    return buttons;
}

// Buttons and stick directions newly pressed since the last call.
s32 msetup_PadTrigGet(s16 pad, s16 *prev) {
    u16 old;
    s16 cur;

    old = *prev;
    cur = msetup_PadDirGet(pad);
    old &= cur;
    old ^= cur;
    *prev = cur;
    return (s16)old;
}

typedef struct MsetupSlideWork {
    /* 0x00 */ MsCurPos pos;
    /* 0x04 */ MsCurPos *tbl;
    /* 0x08 */ s32 file;
    /* 0x0C */ s16 idx;
    /* 0x0E */ s16 cmd;
    /* 0x10 */ s16 time;
    /* 0x12 */ s16 attr;
} MsetupSlideWork;

// A sprite that slides to the position chosen in its work and fades in or out.
void msetup_SlideSprProc(void) {
    MsetupSlideWork *w;
    MsCurPos *pos;
    s16 file;
    u16 spr;
    s16 cmd;
    s16 visible;
    s16 alpha;
    s16 step;
    s16 time;
    s16 x;
    s16 y;
    s16 tx;
    s16 ty;
    s16 fx;
    s16 fy;
    s16 dx;
    s16 dy;
    s16 idx;
    f32 s;

    w = HuPrcCurrentGet()->user_data;
    pos = &w->pos;
    file = espFileLoad(w->file);
    spr = InitEspriteSlot(file, w->attr, 1);
    espPriSet(spr, 1);
    x = tx = w->pos.x;
    y = ty = w->pos.y;
    espPosSet(spr, x, y);
    espDispOff(spr);
    visible = 0;
    alpha = 0;
    step = 0;
    idx = w->idx;
    time = 0;
    cmd = w->cmd;
    fx = x;
    fy = y;
    dy = 0;
    dx = 0;
    while (TRUE) {
        if (cmd != w->cmd) {
            switch (w->cmd) {
                case 0:
                    break;
                case 1:
                    step = 0x40;
                    if (!visible) {
                        alpha = 0;
                        espTPLvlSet(spr, 0);
                        espDispOn(spr);
                        visible = 1;
                    }
                    break;
                case 2:
                    if (visible) {
                        step = -0x40;
                    }
                    break;
                case -1:
                    espKill(spr);
                    HuSprKill(file);
                    w->cmd = 100;
                    while (TRUE) {
                        HuPrcVSleep();
                    }
            }
            cmd = w->cmd;
        }
        if (idx != w->idx) {
            idx = w->idx;
            if (w->tbl != NULL) {
                pos->x = w->tbl[idx].x;
                pos->y = w->tbl[idx].y;
            }
        }
        if (tx != pos->x || ty != pos->y) {
            tx = pos->x;
            ty = pos->y;
            time = w->time;
            if (time != 0) {
                fx = x;
                fy = y;
                dx = tx - x;
                dy = ty - y;
            }
        }
        if (step != 0) {
            alpha += step;
            if (alpha >= 0x100) {
                alpha = 0xFF;
                step = 0;
            } else if (alpha < 0) {
                alpha = 0;
                step = 0;
                espDispOff(spr);
                visible = 0;
            }
            espTPLvlSet(spr, alpha);
        }
        if ((x != tx) | (y != ty)) {
            if (time == 0) {
                x = tx;
                y = ty;
            } else {
                time--;
                s = sindf(90.0f / w->time * (w->time - time));
                x = fx + dx * s;
                y = fy + dy * s;
            }
            espPosSet(spr, x, y);
        }
        HuPrcVSleep();
    }
}

typedef struct MsetupArrowPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} MsetupArrowPos; // sizeof 0x04

typedef struct MsetupArrowWork {
    /* 0x00 */ f32 angle;
    /* 0x04 */ f32 speed;
    /* 0x08 */ MsetupArrowPos pos[2];
} MsetupArrowWork; // sizeof 0x10

// Fade the two arrows in or out, or bump one of them, as work[0] asks.
void msetup_ArrowsUpdate(omObjData *obj) {
    MsetupArrowWork *w = obj->data;
    s32 alpha;
    u16 spr;
    s16 x;
    s16 y;
    f32 offset;

    if (obj->work[0] != obj->work[3]) {
        switch (obj->work[0]) {
            case 0:
                break;
            case 1:
                obj->work[2] = 0;
                espDispOn(obj->model[0]);
                espDispOn(obj->model[1]);
                break;
            case 2:
                obj->work[2] = 255;
                break;
            case 3:
                if (obj->work[3] == 4) {
                    alpha = obj->work[2];
                    spr = obj->model[alpha];
                    x = w->pos[alpha].x;
                    y = w->pos[alpha].y;
                    espPosSet(spr, x, y);
                }
                obj->work[2] = 0;
                obj->work[1] = 5;
                w->angle = 360.0f;
                w->speed = -36.0f;
                break;
            case 4:
                if (obj->work[3] == 3) {
                    alpha = obj->work[2];
                    spr = obj->model[alpha];
                    x = w->pos[alpha].x;
                    y = w->pos[alpha].y;
                    espPosSet(spr, x, y);
                }
                obj->work[2] = 1;
                obj->work[1] = 5;
                w->angle = 0.0f;
                w->speed = 36.0f;
                break;
            case 255:
                espKill(obj->model[0]);
                espKill(obj->model[1]);
                HuSprKill(obj->model[2]);
                HuSprKill(obj->model[3]);
                obj->work[0] = 0;
                break;
        }
        obj->work[3] = obj->work[0];
    }
    switch (obj->work[3]) {
        case 0:
            break;
        case 1:
            alpha = obj->work[2] + obj->work[1];
            if (alpha >= 256) {
                alpha = 255;
                obj->work[0] = 0;
            }
            obj->work[2] = alpha;
            espTPLvlSet(obj->model[0], alpha);
            espTPLvlSet(obj->model[1], alpha);
            break;
        case 2:
            alpha = obj->work[2] - obj->work[1];
            if (alpha < 0) {
                alpha = 0;
                espDispOff(obj->model[0]);
                espDispOff(obj->model[1]);
                obj->work[0] = 0;
            }
            obj->work[2] = alpha;
            espTPLvlSet(obj->model[0], alpha);
            espTPLvlSet(obj->model[1], alpha);
            break;
        case 3:
        case 4:
            alpha = obj->work[2];
            spr = obj->model[alpha];
            x = w->pos[alpha].x;
            y = w->pos[alpha].y;
            if (obj->work[1] == 0) {
                obj->work[0] = 0;
            } else {
                obj->work[1]--;
                w->angle += w->speed;
                offset = sindf(w->angle);
                offset *= 12.0f;
                x += offset;
            }
            espPosSet(spr, x, y);
            break;
    }
}

// Delete the arrows.
void msetup_ArrowsKill(void *arrows) {
    omObjData *obj = arrows;

    espKill(obj->model[0]);
    espKill(obj->model[1]);
    HuSprKill(obj->model[2]);
    HuSprKill(obj->model[3]);
    HuMemFree(obj->data);
    omDelObj(obj);
}

typedef struct MsetupArrowsInit {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ s16 x1;
    /* 0x0E */ s16 y1;
} MsetupArrowsInit; // sizeof 0x10
void msetup_ArrowsUpdate(omObjData *);
void *HuMemAllocTag(s32, s32);

// Create a pair of arrows at x0 and x1.
omObjData *msetup_ArrowsCreate(s32 x0, s32 x1, s32 y) {
    omObjData *obj;
    MsetupArrowsInit *init;
    s16 file;
    u16 spr;
    s16 i;

    obj = omAddObj(0x17D0, 4, 0, -1, msetup_ArrowsUpdate);
    if (obj == NULL) {
        return NULL;
    }
    omSetStatBit(obj, 0x100);
    init = HuMemAllocTag(0x10, 0x7918);
    memset(init, 0, 0x10);
    obj->data = init;
    file = espFileLoad(0x140012);
    i = InitEspriteSlot(file, 0, 1);
    spr = obj->model[0] = i;
    obj->model[2] = file;
    espPriSet(spr, 0x4800);
    espPosSet(spr, x0, y);
    espDispOff(spr);
    init->x0 = x0;
    init->y0 = y;
    file = espFileLoad(0x140013);
    spr = obj->model[1] = InitEspriteSlot(file, 0, 1);
    obj->model[3] = file;
    espPriSet(spr, 0x4800);
    espPosSet(spr, x1, y);
    espDispOff(spr);
    init->x1 = x1;
    init->y1 = y;
    for (i = 0; i < 4; i++) {
        obj->work[i] = 0;
    }
    return obj;
}

// Set how many sparkle emitters are used, at most 4.
s16 msetup_SparkleCountSet(omObjData *obj, s16 value) {
    MsetupSparkleCount *work;

    if (obj == NULL) {
        return 0;
    }
    work = obj->data;
    if (value >= 5) {
        value = 4;
    }
    work->num = value;
    return value;
}

// Set the position and spread of a sparkle emitter.
void msetup_SparkleEmitterSet(omObjData *obj, s16 index, s16 value, f32 x, f32 y, f32 z) {
    MsetupSparkleWork *work;

    if (obj != NULL) {
        work = obj->data;
        if (index < work->num) {
            work->pos[index].x = x;
            work->pos[index].y = y;
            work->pos[index].z = z;
            work->spread[index] = value;
        }
    }
}

extern f32 msetup_SparkleParamA;
extern f32 msetup_SparkleParamB;
extern f32 msetup_SparkleParamC;
void HuParticleEmit(s16, f32, f32, f32);

// While work[0] is 1, emit a particle at each emitter.
void msetup_SparkleUpdate(omObjData *obj) {
    s16 spreadIn;
    s32 mdl;
    MsetupSparkleWork *w;
    s32 i;
    s32 spread;
    s16 emitter;
    Vec *p;
    f32 dx;
    f32 dz;
    s32 pad[2];
    mdl = obj->model[0];
    emitter = mdl;
    if (obj->work[1] != obj->work[2]) {
        HuParticleEmitterParamSet(emitter, msetup_SparkleParamA, msetup_SparkleParamB, msetup_SparkleParamC);
        obj->work[2] = obj->work[1];
    }
    w = obj->data;
    switch (obj->work[0]) {
        case 0:
            break;

        case 1:
            for (i = 0; i < w->num; i++) {
                spreadIn = w->spread[i];
                spread = spreadIn;
                p = &w->pos[i];
                dx = ((rand8() * spread) / 256) - (spread / 2);
                dz = ((rand8() * spread) / 256) - (spread / 2);
                HuParticleEmit(emitter, dx + p->x, p->y, dz + p->z);
            }

            break;
    }
}

typedef struct MsetupSparkleBC {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ char unk14[8];
    /* 0x1C */ f32 centerX;
    /* 0x20 */ f32 centerY;
    /* 0x24 */ f32 centerZ;
} MsetupSparkleBC;
void *HuMemAllocTag(s32, s32);
s16 HuParticleModelCreate(s32, s32);
void msetup_SparkleUpdate(omObjData *);
extern omObjData *msetup_SparkleObj;

// Create the sparkle particle object.
omObjData *msetup_SparkleCreate(void) {
    omObjData *obj;
    void *w;
    s16 mdl;
    MsetupSparkleBC *bc;

    msetup_SparkleObj = obj = omAddObj(0x17D0, 1, 0, -1, msetup_SparkleUpdate);
    if (obj == NULL) {
        return NULL;
    }
    omSetStatBit(obj, 0x100);
    w = HuMemAllocTag(0x3C, 0x7918);
    memset(w, 0, 0x3C);
    obj->data = w;
    mdl = obj->model[0] = HuParticleModelCreate(0x110012, 0x289);
    bc = (MsetupSparkleBC *)HmfModelData[mdl].unkBC;
    bc->centerX = bc->centerY = bc->centerZ = 0.0f;
    bc->unk10 = 100.0f;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->work[0] = 0;
    obj->work[1] = 0;
    obj->work[2] = 0xFF;
    obj->work[3] = 0;
    return obj;
}

typedef struct MsetupRing {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 mdl;
    /* 0x1A */ s16 anim;
    /* 0x1C */ s16 slot;
    /* 0x1E */ s16 prevSlot;
    /* 0x20 */ s16 flags;
    /* 0x22 */ char pad22[2];
} MsetupRing; // sizeof 0x24
extern Vec msetup_PanelStartPos;

// Create n spinning panels at the start position.
void msetup_PanelsCreate(void *panels, s32 n, f32 rotY, s32 link) {
    MsetupRing *r;
    Vec *rot;
    s16 base;
    u16 mdl;
    s32 i;

    base = -1;
    for (i = 0; i < n; i++) {
        if (base < 0 || link == 0) {
            mdl = base = ModelRead3(0x140003, 0x2A9);
        } else {
            mdl = Hu3DModelLink(base);
        }
        ((MsetupRing *)panels)[i].mdl = mdl;
        ((MsetupRing *)panels)[i].flags = 0;
        r = &((MsetupRing *)panels)[i];
        rot = &r->rot;
        r->rot.x = r->rot.z = 0.0f;
        if (i != 0) {
            r->rot.y = rotY + 180.0f;
        } else {
            rot->y = rotY;
        }
        Hu3DModelRotSet(mdl, rot->x, rot->y, rot->z);
        r->pos = msetup_PanelStartPos;
        Hu3DModelPosSet(mdl, r->pos.x, r->pos.y, r->pos.z);
        Hu3DModelScaleSet(mdl, 0.1f, 0.1f, 0.1f);
        HuPrcVSleep();
    }
}

void msetup_PanelsCreate(void *, s32, f32, s32);

// Create n panels that share their model data.
void msetup_PanelPairCreate(Array2D *panels, s32 num, f32 rotY) {
    msetup_PanelsCreate(panels, num, rotY, 1);
}

// Call Hu3DModelDynamicFree on each panel model.
void msetup_PanelsDynamicFree(s16 (*panel)[18], s32 n) {
    s32 i;

    for (i = 0; i < n; i++, panel++) {
        Hu3DModelDynamicFree((*panel)[12]);
    }
}

typedef struct MsetupRingGoal {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
} MsetupRingGoal;

// Move the panels to goal positions over a number of frames, scaling extra models with them.
void msetup_PanelsMove(MsetupRing *ring, MsetupRingGoal *goal, s16 n, s16 steps, s16 *mdls, s16 cnt, f32 scale0, f32 scale1) {
    MsetupRing *r;
    Vec p;
    f32 t;
    f32 a;
    f32 rot;
    f32 dScale;
    s16 mdl;
    s32 i;
    s32 j;
    s32 k;
    Vec *rv;
    MsetupRingGoal *g;

    dScale = scale1 - scale0;
    for (j = 0; j < steps; j++) {
        t = (f32)j / steps;
        for (i = 0; i < n; i++) {
            if (ring[i].flags & 1) {
                continue;
            }
            mdl = ring[i].mdl;
            r = &ring[i];
            g = &goal[i];
            p.x = (g->pos.x - r->pos.x) * t;
            p.y = (g->pos.y - r->pos.y) * t;
            p.z = (g->pos.z - r->pos.z) * t;
            p.x += r->pos.x;
            p.y += r->pos.y;
            p.z += r->pos.z;
            rv = &r->rot;
            if (r->rot.y > 180.0f) {
                a = r->rot.y - 360.0f;
                rot = (g->rotY - a) * t + a;
            } else {
                rot = (goal[i].rotY - rv->y) * t + rv->y;
            }
            Hu3DModelRotSet(mdl, rv->x, rot, rv->z);
            Hu3DModelPosSet(mdl, p.x, p.y, p.z);
        }
        a = scale0 + t * dScale;
        if (mdls != NULL) {
            for (k = 0; k < cnt; k++) {
                if (mdls[k] >= 0) {
                    Hu3DModelScaleSet(mdls[k], a, a, a);
                }
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < n; i++) {
        if (ring[i].flags & 1) {
            continue;
        }
        mdl = ring[i].mdl;
        r = &ring[i];
        r->pos = goal[i].pos;
        r->rot.y = goal[i].rotY;
        Hu3DModelPosSet(mdl, r->pos.x, r->pos.y, r->pos.z);
        Hu3DModelRotSet(mdl, r->rot.x, r->rot.y, r->rot.z);
    }
    if (mdls != NULL) {
        for (k = 0; k < cnt; k++) {
            if (mdls[k] >= 0) {
                Hu3DModelScaleSet(mdls[k], scale1, scale1, scale1);
            }
        }
    }
}

// Spin the panels while moving and scaling them, with sparkles.
void msetup_PanelsSpin(void *panels, s16 n, s16 steps, f32 rotY, f32 posY, f32 scale0, f32 scale1, s16 cnt) {
    MsetupRing *r;
    f32 dRot;
    f32 dPos;
    f32 dScale;
    Vec *rot;
    s16 mdl;
    s32 i;
    Vec *pos;

    if ((msetup_SparkleObj != NULL) & (cnt != 0)) {
        msetup_SparkleObj->work[0] = 1;
        msetup_SparkleObj->work[1] = 1;
        cnt = msetup_SparkleCountSet(msetup_SparkleObj, cnt);
    } else {
        cnt = 0;
    }
    dRot = rotY / steps;
    dPos = posY / steps;
    dScale = (scale1 - scale0) / steps;
    for (; steps != 0; steps--) {
        r = panels;
        for (i = 0; i < n; i++) {
            if (r->flags & 1) {
                continue;
            }
            mdl = r->mdl;
            pos = &r->pos;
            rot = &r->rot;
            r->rot.y += dRot;
            if (r->rot.y >= 360.0f) {
                r->rot.y -= 360.0f;
            }
            if (rot->y < 0.0f) {
                rot->y += 360.0f;
            }
            pos->y += dPos;
            Hu3DModelRotSet(mdl, rot->x, rot->y, rot->z);
            Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
            Hu3DModelScaleSet(mdl, scale0, scale0, scale0);
            if (i < cnt) {
                msetup_SparkleEmitterSet(msetup_SparkleObj, i, 120, pos->x, pos->y, pos->z);
            }
            r++;
        }
        scale0 += dScale;
        HuPrcVSleep();
    }
    r = panels;
    for (i = 0; i < n; i++) {
        if (!(r->flags & 1)) {
            Hu3DModelScaleSet(r->mdl, scale1, scale1, scale1);
            r++;
        }
    }
    if (cnt != 0) {
        msetup_SparkleObj->work[0] = 0;
    }
}

typedef struct MsetupSummaryWork {
    /* 0x00 */ s16 cmd;
    /* 0x02 */ s16 pad;
    /* 0x04 */ s16 mdl[8];
    /* 0x14 */ s16 spr[8];
} MsetupSummaryWork;
extern f32 msetup_SummaryScaleTbl[];

// Show the icons of the chosen board and turn count at the top of the screen. Commands: 1 show
// the board, 2 hide it, 3 hide and free it, 4 to 6 the same for the turns, 8 hide both, 9 hide
// and free both, 0xFF delete everything.
void msetup_SummaryProc(void) {
    f32 scale[2];
    f32 step[2];
    s16 flag[4];
    s16 speed[1];
    s16 alpha[1];
    MsetupSummaryWork *w;
    s16 *mdl;
    s16 *spr;
    s16 prev;
    s16 id;
    s16 j;
    s32 i;

    w = HuPrcCurrentGet()->user_data;
    mdl = w->mdl;
    spr = w->spr;
    for (i = 0; i < 8; i++) {
        mdl[i] = -1;
        spr[i] = -1;
        flag[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        step[i] = 0.0f;
    }
    for (i = 0; i < 1; i++) {
        speed[i] = 0;
    }
    w->cmd = 0;
    prev = 0;
    while (TRUE) {
        if (prev != w->cmd) {
            switch (w->cmd) {
                case 0:
                    break;
                case 1:
                    if (mdl[0] >= 0 && mdl[2] >= 0) {
                        scale[0] = 0.0f;
                        step[0] = 1.0f / 7;
                        id = mdl[0];
                        Hu3DModelAttrChange(id, 4, 0);
                        Hu3DModelPosSet(id, 260.0f, 345.0f, -40.0f);
                        Hu3DModelRotSet(id, 0.0f, 180.0f, 0.0f);
                        alpha[0] = 0;
                        speed[0] = 25;
                        id = mdl[2];
                        if ((s16)msetup_Type == 0) {
                            espScaleSet(id, 0.8f, 0.8f);
                        } else if ((s16)msetup_Type == 1) {
                            espScaleSet(id, 0.8f, 0.8f);
                        }
                        espPosSet(id, 0x107, 0x30);
                        espDispOn(id);
                        flag[0] = 0;
                        flag[2] = 0;
                    }
                    w->cmd = 0;
                    break;
                case 3:
                    flag[0] = 1;
                    flag[2] = 1;
                case 2:
                    if (mdl[0] >= 0 && mdl[2] >= 0) {
                        step[0] = -1.0f / 7;
                        alpha[0] = 255;
                        speed[0] = -36;
                    }
                    w->cmd = 0;
                    break;
                case 4:
                    if (mdl[1] >= 0) {
                        scale[1] = 0.0f;
                        step[1] = 1.0f / 7;
                        id = mdl[1];
                        Hu3DModelAttrChange(id, 4, 0);
                        Hu3DModelPosSet(id, 260.0f, 175.0f, -80.0f);
                        Hu3DModelRotSet(id, 0.0f, 180.0f, 0.0f);
                        flag[1] = 0;
                    }
                    w->cmd = 0;
                    break;
                case 6:
                    flag[1] = 1;
                case 5:
                    if (mdl[1] >= 0) {
                        step[1] = -1.0f / 7;
                    }
                    w->cmd = 0;
                    break;
                case 9:
                    for (i = 0; i < 8; i++) {
                        if (mdl[i] >= 0) {
                            flag[i] = 1;
                        }
                    }
                case 8:
                    for (id = 0, i = 0; i < 2; i++, id++) {
                        if (mdl[id] >= 0) {
                            step[i] = -1.0f / 7;
                        }
                    }
                    for (id = 2, i = 0; i < 1; i++, id++) {
                        if (mdl[id] >= 0) {
                            speed[i] = -36;
                        }
                    }
                    break;
                case 0xFF:
                    for (id = 0, i = 0; i < 2; i++, id++) {
                        if (spr[id] >= 0) {
                            HmfAnimKill2(spr[id]);
                        }
                        if (mdl[id] >= 0) {
                            Hu3DModelKill(mdl[id]);
                        }
                    }
                    id = 2;
                    for (i = 0; i < 1; i++) {
                        if (mdl[id] >= 0) {
                            espKill(mdl[id]);
                        }
                        if (spr[id] >= 0) {
                            HuSprKill(spr[id]);
                        }
                    }
                    for (i = 0; i < 2; i++) {
                        step[i] = 0.0f;
                    }
                    for (i = 0; i < 1; i++) {
                        speed[i] = 0;
                    }
                    w->cmd = 0;
                    break;
            }
            prev = w->cmd;
        }
        for (i = 0; i < 2; i++) {
            if (step[i] == 0.0f) {
                continue;
            }
            {
                j = i;
                id = mdl[j];
                if (id >= 0) {
                    scale[i] += step[i];
                    if (msetup_SummaryScaleTbl[j] <= scale[i]) {
                        scale[i] = msetup_SummaryScaleTbl[j];
                        step[i] = 0.0f;
                    } else if (scale[i] <= 0.0f) {
                        scale[i] = 0.0f;
                        step[i] = 0.0f;
                        Hu3DModelAttrChange(id, 4, 4);
                        if (flag[j] != 0) {
                            if (spr[j] >= 0) {
                                HmfAnimKill2(spr[j]);
                                spr[j] = -1;
                            }
                            Hu3DModelKill(id);
                            flag[j] = 0;
                            mdl[j] = -1;
                            id = -1;
                        }
                    }
                    if (id >= 0) {
                        Hu3DModelScaleSet(id, scale[i], scale[i], scale[i]);
                    }
                }
            }
        }
        for (i = 0; i < 1; i++) {
            if (speed[i] != 0) {
                j = i + 2;
                id = mdl[j];
                if (id >= 0) {
                    alpha[i] += speed[i];
                    if (alpha[i] >= 256) {
                        alpha[i] = 255;
                        speed[i] = 0;
                    } else if (alpha[i] < 0) {
                        alpha[i] = 0;
                        speed[i] = 0;
                        espDispOff(id);
                        if (flag[j] != 0) {
                            espKill(id);
                            if (spr[j] >= 0) {
                                HuSprKill(spr[j]);
                                spr[j] = -1;
                            }
                            flag[j] = 0;
                            mdl[j] = -1;
                            id = -1;
                        }
                    }
                    if (id >= 0) {
                        espTPLvlSet(id, alpha[i]);
                    }
                }
            }
        }
        HuPrcVSleep();
    }
}

// Start the summary process.
void msetup_SummaryCreate(void) {
    omAddPrcObj(msetup_SummaryProc, 0x3F00, 0x600, 0)->user_data = msetup_SummaryWork;
}

// Send a command to the summary process, or read it when val is 0.
s16 msetup_SummaryCmd(Process *process, s16 val) {
    s16 *w = process->user_data;

    if (val == 0) {
        return *w;
    }
    *w = val;
    return val;
}

// Give the summary process the model or sprite of one of its slots.
void msetup_SummarySet(Process *process, s32 slot, s16 mdl, s16 spr) {
    MsetupSummarySlots *work = process->user_data;

    work->mdl[(s16)slot] = mdl;
    work->spr[(s16)slot] = spr;
}

void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

// Turn a hook matrix of a model into a world position.
void msetup_HookPosGet(s16 mdl, Vec *out, f32 (*hook)[4]) {
    f32 mtx[4][4];
    f32 res[4][4];
    HmfModel *m;

    m = &HmfModelData[mdl];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);

// Screen position of a named part of a model.
void msetup_HookScreenPosGet(s16 mdl, char *name, Vec2f *out) {
    f32 mtx[4][4];
    Vec pos;

    Hu3DMotionObjMtxGet(mdl, HmfModelData[mdl].unk40, name, mtx);
    msetup_HookPosGet(mdl, &pos, mtx);
    Hu3DCam3DToScreen(0, &pos, out);
}
