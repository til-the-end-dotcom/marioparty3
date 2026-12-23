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
s16 msetup_TwoChoiceSelect(s32, s32, s32 *, s32);
extern s32 msetup_HandicapMesTbl[];
extern s32 msetup_BonusMesTbl[];
extern s32 msetup_DuelHandicapMesTbl[];
typedef struct MsetupPlayerCmd {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 cmd;
    /* 0x04 */ char unk04[0x10];
} MsetupPlayerCmd; // sizeof 0x14
extern MsetupPlayerCmd msetup_PlayerCmdTbl[];
extern s32 msetup_DuelMinigameMesTbl[];
extern s32 msetup_MinigameMesTbl[];
extern s8 D_800CBB6E_main[];
extern s16 msetup_PlayerNumSlotTbl[4][4];
extern s16 msetup_PlayerNumSlot3Tbl[4][4];
extern Vec msetup_PlayerNumPanelPosTbl[];
void HmfAnimSpeedSet(s16, f32);
u16 HmfAnimRead(void *, s32, char *);
extern s32 msetup_PlayerNumSprTbl[];
extern f32 msetup_PlayerNumSlotRotTbl[];
extern f32 msetup_HumanNumTbl[];
extern s32 msetup_PlayerNumMesTbl[];
extern const char msetup_PanelTexName[];
s16 msetup_CursorMoveGet(MsCurPos *pos, u8 *buf, s32 a2, s16 a3, s16 pad, s16 btn);
s32 msetup_PadTrigGet(s16 pad, s16 *prev);
typedef struct MsetupSlideWork {
    /* 0x00 */ MsCurPos pos;
    /* 0x04 */ MsCurPos *tbl;
    /* 0x08 */ s32 file;
    /* 0x0C */ s16 idx;
    /* 0x0E */ s16 cmd;
    /* 0x10 */ s16 time;
    /* 0x12 */ s16 attr;
} MsetupSlideWork;
void msetup_SlideSprProc(void);
void msetup_ArrowsKill(void *arrows);
omObjData *msetup_ArrowsCreate(s32 x0, s32 x1, s32 y);
omObjData *msetup_SparkleCreate(void);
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
void msetup_PanelsCreate(void *panels, s32 n, f32 rotY, s32 link);
void msetup_PanelsCreate(void *, s32, f32, s32);
void msetup_PanelPairCreate(Array2D *panels, s32 num, f32 rotY);
void msetup_PanelsDynamicFree(s16 (*panel)[18], s32 n);
typedef struct MsetupRingGoal {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
} MsetupRingGoal;
void msetup_PanelsMove(MsetupRing *ring, MsetupRingGoal *goal, s16 n, s16 steps, s16 *mdls, s16 cnt, f32 scale0, f32 scale1);
void msetup_PanelsSpin(void *panels, s16 n, s16 steps, f32 rotY, f32 posY, f32 scale0, f32 scale1, s16 cnt);
void msetup_SummarySet(Process *process, s32 slot, s16 mdl, s16 spr);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);

typedef struct MsetupPanelWork {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 sel;
} MsetupPanelWork;

typedef struct MsetupPanelPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} MsetupPanelPos;

typedef struct MsetupPanelWin {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} MsetupPanelWin;

extern s32 msetup_PartnerSprTbl[];
extern MsetupPanelPos msetup_PartnerSprPosTbl[];
extern MsetupPanelWin msetup_PartnerWinTbl[];
extern s32 msetup_PartnerFaceSprTbl[];
extern s32 msetup_PartnerDescMesTbl[];
extern s32 msetup_PartnerNameMesTbl[];
extern u8 msetup_PartnerStatTbl[][3];

// Swing the player count panels to a new selection.
void msetup_PlayerNumPanelsRotate(MsetupRing *ring, s16 n, s16 row) {
    Vec pos;
    s16 *slots[4];
    Vec *prev;
    f32 w;
    s32 i;
    s32 t;

    if (n == 3) {
        for (i = 0; i < 4; i++) {
            slots[i] = msetup_PlayerNumSlot3Tbl[i];
        }
    } else {
        for (i = 0; i < 4; i++) {
            slots[i] = msetup_PlayerNumSlotTbl[i];
        }
    }
    for (i = 0; i < n; i++) {
        ring[i].slot = slots[row][i];
    }
    for (t = 0; t < 15; t++) {
        w = sindf(t * 6.428571f);
        for (i = 0; i < n; i++) {
            prev = &msetup_PlayerNumPanelPosTbl[ring[i].prevSlot];
            pos = msetup_PlayerNumPanelPosTbl[ring[i].slot];
            pos.x -= prev->x;
            pos.y -= prev->y;
            pos.z -= prev->z;
            pos.x = w * pos.x;
            pos.y = w * pos.y;
            pos.z = w * pos.z;
            pos.x += prev->x;
            pos.y += prev->y;
            pos.z += prev->z;
            Hu3DModelPosSet(ring[i].mdl, pos.x, pos.y, pos.z);
            if (ring[i].slot == 0) {
                Hu3DModelRotSet(ring[i].mdl, 0, sindf(t * 6.428571f) * 180.0f, 0);
            } else if (ring[i].prevSlot == 0) {
                Hu3DModelRotSet(ring[i].mdl, 0, 180.0f - sindf(t * 6.428571f) * 180.0f, 0);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < n; i++) {
        prev = &msetup_PlayerNumPanelPosTbl[ring[i].slot];
        Hu3DModelPosSet(ring[i].mdl, prev->x, prev->y, prev->z);
        ring[i].pos = *prev;
        ring[i].prevSlot = ring[i].slot;
    }
}

// Step 1: choose how many people play a party game.
s16 msetup_PartyPlayerNumSelect(MsetupStepData *stepData) {
    MsetupRing ring[4];
    Vec p;
    s16 *slots[4];
    s16 prev;
    omObjData *arrows;
    MsetupRing *r;
    Vec *goal;
    Vec *rot;
    s16 total;
    s16 n;
    s16 row;
    s16 mdl;
    s16 j;
    s16 slot;
    s16 redraw;
    s32 btn;
    s32 i;
    s32 num;
    f32 t;
    f32 rotY;

    arrows = NULL;
    total = msetup_Sel.padNum;
    if (stepData->result < 0) {
        i = msetup_Sel.humanNum;
        for (row = 0; row < 4; row++) {
            if (i == msetup_HumanNumTbl[row]) {
                break;
            }
        }
        row = row < 4 ? row : 0;
        stepData->result = row;
    } else {
        if (stepData->result >= 4) {
            stepData->result = 0;
        }
        row = stepData->result;
    }
    num = total;
    if (num < msetup_HumanNumTbl[row]) {
        for (row = 0; row < 4; row++) {
            if (num == msetup_HumanNumTbl[row]) {
                break;
            }
        }
        row = row < 4 ? row : 0;
        stepData->result = row;
    }
    msetup_MesClear();
    n = total;
    if (n < 2) {
        n = 2;
    }
    for (i = 0; i < n; i++) {
        mdl = ModelRead3(0x140003, 0x2A9);
        ring[i].mdl = mdl;
        ring[i].anim = HmfAnimRead(HmfModelData[mdl].hmf, msetup_PlayerNumSprTbl[i], msetup_PanelTexName);
        HmfAnimSpeedSet(ring[i].anim, 0.75f);
        Hu3DModelRemakeStatic(mdl);
        Hu3DModelDynamicFree(mdl);
        ring[i].flags = 0;
        r = &ring[i];
        rot = &r->rot;
        r->rot.x = r->rot.y = r->rot.z = 0.0f;
        if (i & 1) {
            r->rot.y = 180.0f;
        }
        Hu3DModelRotSet(mdl, rot->x, rot->y, rot->z);
        r->pos = msetup_PanelStartPos;
        Hu3DModelPosSet(mdl, r->pos.x, r->pos.y, r->pos.z);
        Hu3DModelScaleSet(mdl, 0.1f, 0.1f, 0.1f);
        HuPrcVSleep();
    }
    if (n == 3) {
        for (i = 0; i < 4; i++) {
            slots[i] = msetup_PlayerNumSlot3Tbl[i];
        }
    } else {
        for (i = 0; i < 4; i++) {
            slots[i] = msetup_PlayerNumSlotTbl[i];
        }
    }
    if (total >= 2) {
        arrows = msetup_ArrowsCreate(0x40, 0x100, 0x40);
    }
    msetup_MesSet(0x1503);
    msetup_MesWait();
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, n, 15, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    if (total >= 2) {
        arrows->work[0] = 1;
        arrows->work[1] = 0x24;
        for (j = 0; j < 7; j++) {
            t = j / 7.0f;
            for (i = 0; i < n; i++) {
                slot = slots[row][i];
                r = &ring[i];
                goal = &msetup_PlayerNumPanelPosTbl[slot];
                p.x = (goal->x - r->pos.x) * t;
                p.y = (goal->y - r->pos.y) * t;
                p.z = (goal->z - r->pos.z) * t;
                p.x += r->pos.x;
                p.y += r->pos.y;
                p.z += r->pos.z;
                rotY = (msetup_PlayerNumSlotRotTbl[slot] - r->rot.y) * t;
                rotY += r->rot.y;
                mdl = r->mdl;
                Hu3DModelRotSet(mdl, r->rot.x, rotY, r->rot.z);
                Hu3DModelPosSet(mdl, p.x, p.y, p.z);
            }
            HuPrcVSleep();
        }
        for (i = 0; i < n; i++) {
            slot = slots[row][i];
            r = &ring[i];
            r->pos = msetup_PlayerNumPanelPosTbl[slot];
            r->rot.y = msetup_PlayerNumSlotRotTbl[slot];
            mdl = r->mdl;
            Hu3DModelPosSet(mdl, r->pos.x, r->pos.y, r->pos.z);
            Hu3DModelRotSet(mdl, r->rot.x, r->rot.y, r->rot.z);
        }
    } else {
        Hu3DModelAttrChange(ring[1].mdl, 4, 4);
        rotY = ring[0].rot.y;
        t = 180.0f / 7.0f;
        mdl = ring[0].mdl;
        for (j = 0; j < 7; j++) {
            rotY += t;
            if (rotY > 360.0f) {
                rotY -= 360.0f;
            }
            Hu3DModelRotSet(mdl, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        ring[0].rot.y = rotY;
    }
    for (i = 0; i < n; i++) {
        ring[i].slot = ring[i].prevSlot = slots[row][i];
    }
    redraw = 1;
    msetup_PadTrigGet(msetup_FirstPad, &prev);
    while (1) {
        if (redraw != 0) {
            msetup_MesSet(msetup_PlayerNumMesTbl[stepData->result]);
            redraw = 0;
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, &prev);
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            msetup_MesSet(0x1501);
            if (msetup_MesWait() == 0) {
                stepData->result = -1;
                break;
            }
            msetup_MesSet(0x1503);
            msetup_MesWait();
            redraw = 1;
            btn = msetup_PadTrigGet(msetup_FirstPad, &prev);
        } else if (btn & 0x8000) {
            HuAudFXPlay(2);
            i = msetup_HumanNumTbl[stepData->result];
            msetup_Sel.humanNum = i;
            msetup_Sel.comNum = 4 - i;
            for (i = 0; i < msetup_Sel.humanNum; i++) {
                RepeatVibrator(msetup_Sel.pad[i], 10, 0, 10);
            }
            break;
        }
        if (total >= 2) {
            if (btn & 0x900) {
                stepData->result++;
                if (stepData->result >= total) {
                    stepData->result = 0;
                }
                arrows->work[0] = 4;
            } else if (btn & 0x600) {
                stepData->result--;
                if (stepData->result < 0) {
                    stepData->result = total - 1;
                }
                arrows->work[0] = 3;
            }
        }
        if (row != stepData->result) {
            HuAudFXPlay(1);
            msetup_PlayerNumPanelsRotate(ring, n, stepData->result);
            redraw = 1;
            row = stepData->result;
        }
        HuPrcVSleep();
    }
    if (total >= 2) {
        arrows->work[0] = 2;
        arrows->work[1] = 0x11;
    } else {
        rotY = ring[0].rot.y;
        t = 180.0f / 7.0f;
        mdl = ring[0].mdl;
        for (j = 0; j < 7; j++) {
            rotY += t;
            if (rotY > 360.0f) {
                rotY -= 360.0f;
            }
            Hu3DModelRotSet(mdl, 0.0f, rotY, 0.0f);
            HuPrcVSleep();
        }
        ring[0].rot.y = rotY;
        Hu3DModelAttrChange(ring[1].mdl, 4, 0);
    }
    msetup_MesClear();
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, n, 7, 360.0f, 400.0f, 1.0f, 0.1f, 4);
    if (total >= 2) {
        msetup_ArrowsKill(arrows);
    }
    for (i = 0; i < n; i++) {
        HmfAnimKill2(ring[i].anim);
        Hu3DModelKill(ring[i].mdl);
    }
    return 0;
}

// Show the duel partner of the character under the cursor: face, stats and description.
void msetup_PartnerInfoProc(void) {
    s16 spr[8];
    s16 spr2[8];
    s16 file[8];
    s16 win[2];
    MsetupPanelWork *w;
    s32 i;
    s16 j;
    s16 grp;
    s16 grp2;
    s16 id;
    s16 shown;
    s16 sel;
    s16 cur;
    u16 mode;
    u16 data;
    w = HuPrcCurrentGet()->user_data;
    grp2 = -1;
    for (i = 0; i < 8; i++) {
        spr2[i] = -1;
        spr[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        win[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        file[i] = espFileLoad(msetup_PartnerFaceSprTbl[i]);
        if (i & 1) {
            HuPrcVSleep();
        }
    }
    grp = HuSprGrpCreate(8, 0);
    for (j = 0; j < 8; j++) {
        if (j == 7) {
            data = file[w->sel];
        } else {
            data = espFileLoad(msetup_PartnerSprTbl[j]);
            spr[j] = data;
        }
        HuSprAlphaSet(grp, j, 0x100);
        HuSprAttrReset(grp, j, 0xFFFF);
        HuSprAttrSet(grp, j, 0x9000);
        HuSprScaleSet(grp, j, 1.0f, 1.0f);
        HuSprAnmModeSet(grp, j, 1);
        HuSprResSet(grp, j, data, 0);
        HuSprPriSet(grp, j, 0x3A98);
        HuSprPosSet(grp, j, msetup_PartnerSprPosTbl[j].x, msetup_PartnerSprPosTbl[j].y);
        HuPrcVSleep();
    }
    for (i = 0, j = 4, sel = w->sel; i < 2; i++, j++) {
        HuSprImageSet(grp, j, msetup_PartnerStatTbl[sel][i]);
    }
    for (i = 0; i < 2; i++) {
        id = HuWinCreate(msetup_PartnerWinTbl[i].x, msetup_PartnerWinTbl[i].y, msetup_PartnerWinTbl[i].w, msetup_PartnerWinTbl[i].h, 0, 0xC);
        win[i] = id;
        HuWinMesSpeedSet(id, 0);
        HuWinBGTPLvlSet(id, 0);
        HuWinBGColSet(id, 0xFF, 0xFF, 0xFF);
        HuWinMesClear(id);
        HuWinDispOff(id);
        HuPrcVSleep();
    }
    shown = 0;
    HuWinComKeyReset();
    cur = w->sel;
    mode = 0;
    do {
        if ((s16)mode != w->mode) {
            switch (w->mode) {
                case 0:
                    break;
                case 1:
                    for (i = 0; i < 8; i++) {
                        HuSprAttrReset(grp, i, 0x8000);
                    }
                    cur = -1;
                    HuWinDispOn(win[0]);
                    shown = 1;
                    HuWinDispOn(win[1]);
                    break;
                case 2:
                    for (i = 0; i < 8; i++) {
                        HuSprAttrSet(grp, i, 0x8000);
                    }
                    shown = 0;
                    HuWinDispOff(win[0]);
                    HuWinDispOff(win[1]);
                    break;
                case 3:
                    break;
            }
            mode = w->mode;
        }
        if (shown != 0) {
            if (cur != w->sel) {
                sel = w->sel;
                HuSprResSet(grp, 7, file[sel], 0);
                for (i = 0, j = 4; i < 3; i++, j++) {
                    HuSprImageSet(grp, j, msetup_PartnerStatTbl[sel][i]);
                }
                HuWinMesSet(win[0], msetup_PartnerDescMesTbl[sel], -1, -1);
                HuWinMesClear(win[1]);
                HuWinMesSet(win[1], msetup_PartnerNameMesTbl[sel], -2, -1);
                cur = w->sel;
            }
        }
        HuPrcVSleep();
    } while ((s16)mode != 3);
    for (i = 0; i < 8; i++) {
        if (file[i] >= 0) {
            HuSprKill(file[i]);
        }
    }
    for (i = 0; i < 8; i++) {
        if (spr[i] >= 0) {
            HuSprKill(spr[i]);
        }
    }
    if (grp >= 0) {
        HuSprGrpKill(grp);
    }
    if (grp2 >= 0) {
        HuSprGrpKill(grp2);
    }
    for (i = 0; i < 2; i++) {
        if (win[i] >= 0) {
            HuWinKill(win[i]);
        }
    }
    w->mode = 0;
    while (1) {
        HuPrcVSleep();
    }
}

// One character selection cursor: kinds 0 to 3 are human players, kind 4 picks the computer
// characters. An item state is 0 when free, 0x10 under a cursor, -1 when locked and kind + n
// once chosen. result is 1 when done, -1 when backed out.
void msetup_CursorProc(void) {
    MsCurIcons ic;
    u8 buf[8];
    s16 padbuf;
    MsCurPos *pos;
    s32 *tbl;
    s16 sprId;
    s16 espr;
    s16 lastCmd;
    s16 active;
    s16 alpha;
    s16 alphaSpd;
    s16 curX;
    s16 curY;
    s16 startX;
    s16 startY;
    s16 tgtX;
    s16 tgtY;
    s16 dX;
    s16 dY;
    s16 offX;
    s16 offY;
    s16 lastCursor;
    s16 timer;
    s16 setGlobal;
    MsCurWork *w;
    s16 cursor;
    s16 count;
    s16 selecting;
    s16 dirty;
    s32 btn;
    s32 i;
    s16 res;
    f32 t;

    w = HuPrcCurrentGet()->user_data;
    setGlobal = 0;
    switch (msetup_Type) {
        default:
        case 0:
            tbl = msetup_PartyCharMesTbl;
            break;
        case 1:
            tbl = msetup_DuelCharMesTbl;
            setGlobal = 1;
            break;
        case 5:
            tbl = msetup_RoomCharMesTbl;
            break;
        case 6:
            tbl = msetup_StoryRoomCharMesTbl;
            break;
    }
    if (w->kind < 0) {
        sprId = espFileLoad(0x11000E);
        espr = InitEspriteSlot(sprId, 0, 1);
    } else {
        sprId = espFileLoad(0x140042);
        espr = InitEspriteSlot(sprId, w->kind, 1);
    }
    espPriSet(espr, 1);
    pos = &w->pos;
    offX = (w->kind & 1) ? 1 : -1;
    offY = (w->kind & 2) ? 1 : -1;
    if (w->tbl != NULL && w->cursor >= 0) {
        w->pos.x = offX + w->tbl[w->cursor].x;
        w->pos.y = offY + w->tbl[w->cursor].y;
    }
    curX = tgtX = pos->x;
    curY = tgtY = pos->y;
    espPosSet(espr, curX, curY);
    espDispOff(espr);
    active = 0;
    alpha = 0;
    alphaSpd = 0;
    lastCursor = w->cursor;
    timer = 0;
    lastCmd = w->cmd;
    startX = curX;
    startY = curY;
    dY = 0;
    dX = 0;
    cursor = lastCursor;
    w->result = 0;
    count = 0;
    selecting = 0;
    for (i = 0; i < w->num; i++) {
        ic.order[i] = w->kind + (s16)(i + 1);
    }
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        ic.espr[i] = -1;
        ic.spr[i] = -1;
    }
    for (i = 0; i < w->num; i++) {
        ic.spr[i] = espFileLoad(msetup_CursorSprTbl[w->kind]);
        ic.espr[i] = InitEspriteSlot(ic.spr[i], 0, 1);
        espPriSet(ic.espr[i], 2);
        espScaleSet(ic.espr[i], 0.75f, 0.75f);
        espTPLvlSet(ic.espr[i], 0x100);
        espDispOff(ic.espr[i]);
    }
    dirty = 0;
    HuPrcVSleep();
    if (setGlobal) {
        msetup_PartnerSel = cursor;
    }
    while (1) {
        if (lastCmd != w->cmd) {
            switch (w->cmd) {
                case 1:
                    alphaSpd = 0x40;
                    if (active == 0) {
                        if (w->result == 1) {
                            count--;
                            i = ic.slot[count];
                            if (ic.order[count] == w->items[i].state) {
                                w->items[i].state = 0;
                                HuSprAttrSet(w->items[i].spr, w->items[i].off, 0x8000);
                                HuSprAttrReset(w->items[i].spr, w->items[i].on, 0x8000);
                                espDispOff(ic.espr[count]);
                            }
                        }
                        w->result = 0;
                        alpha = 0;
                        espTPLvlSet(espr, 0);
                        espDispOn(espr);
                        msetup_PadTrigGet(w->pad, &padbuf);
                        msetup_PadTrigGet(w->pad, &padbuf);
                        active = 1;
                        dirty = 1;
                        cursor = lastCursor;
                        selecting = 1;
                        if (!(w->items[cursor].state & 0xFFEF)) {
                            w->items[cursor].state = 0x10;
                        }
                    }
                    break;
                case 2:
                    if (active) {
                        alphaSpd = -0x40;
                        active = 0;
                        selecting = 0;
                        if (!(w->items[cursor].state & 0xFFEF)) {
                            w->items[cursor].state = 0;
                        }
                        HuSprAttrSet(w->items[cursor].spr, w->items[cursor].off, 0x8000);
                        HuSprAttrReset(w->items[cursor].spr, w->items[cursor].on, 0x8000);
                    }
                    break;
                case 0:
                    break;
                case -1:
                    espKill(espr);
                    HuSprKill(sprId);
                    for (i = 0; i < 4; i++) {
                        if (ic.espr[i] >= 0) {
                            espKill(ic.espr[i]);
                        }
                        if (ic.spr[i] >= 0) {
                            HuSprKill(ic.spr[i]);
                        }
                    }
                    w->cmd = 100;
                    while (1) {
                        HuPrcVSleep();
                    }
            }
            lastCmd = w->cmd;
        }
        if (active) {
            if (dirty) {
                if (w->kind == 4) {
                    msetup_MesSet(tbl[cursor]);
                }
                if (setGlobal) {
                    msetup_PartnerSel = cursor;
                }
                HuSprAttrSet(w->items[cursor].spr, w->items[cursor].on, 0x8000);
                HuSprAttrReset(w->items[cursor].spr, w->items[cursor].off, 0x8000);
                dirty = 0;
            }
            btn = msetup_PadTrigGet(w->pad, &padbuf);
            if (btn & 0x4000) {
                HuAudFXPlay(4);
                if (count != 0) {
                    count--;
                    i = ic.slot[count];
                    if (ic.order[count] == w->items[i].state) {
                        w->items[i].state = 0;
                        if (i == cursor) {
                            w->items[i].state = 0x10;
                        } else {
                            HuSprAttrSet(w->items[i].spr, w->items[i].off, 0x8000);
                            HuSprAttrReset(w->items[i].spr, w->items[i].on, 0x8000);
                        }
                        espDispOff(ic.espr[count]);
                    }
                    w->result = 0;
                    selecting = 1;
                } else {
                    w->result = -1;
                }
            } else if (selecting) {
                if ((btn & 0x8000) && !(w->items[cursor].state & 0xFFEF)) {
                    if (w->kind != 4) {
                        HuAudFXPlayPlayer(msetup_CharVoiceTbl[cursor], w->pad);
                        RepeatVibrator(w->pad, 5, 0, 5);
                    } else {
                        HuAudFXPlay(msetup_CharVoiceTbl[cursor]);
                    }
                    w->items[cursor].state = ic.order[count];
                    HuSprAttrSet(w->items[cursor].spr, w->items[cursor].on, 0x8000);
                    HuSprAttrReset(w->items[cursor].spr, w->items[cursor].off, 0x8000);
                    ic.slot[count] = cursor;
                    espPosSet(ic.espr[count], tgtX, tgtY + 13);
                    espDispOn(ic.espr[count]);
                    count++;
                    if (count >= w->num) {
                        w->result = 1;
                        selecting = 0;
                    } else {
                        for (i = cursor + 1; i < 8; i++) {
                            if (w->items[i].state == 0) {
                                break;
                            }
                        }
                        if (i >= 8) {
                            for (i = 0; i < cursor; i++) {
                                if (w->items[i].state == 0) {
                                    break;
                                }
                            }
                            if (i >= 8) {
                                i = 0;
                            }
                        }
                        cursor = i;
                        w->cursor = cursor;
                        w->items[cursor].state = 0x10;
                        dirty = 1;
                    }
                }
            }
            if (selecting && (btn & 0xF00)) {
                for (i = 0; i < 8; i++) {
                    buf[i] = w->items[i].state;
                }
                res = msetup_CursorMoveGet(w->tbl, buf, 8, cursor, w->pad, btn);
                if (res >= 0) {
                    HuAudFXPlay(1);
                    if (!(w->items[cursor].state & 0xFFEF)) {
                        w->items[cursor].state = 0;
                    }
                    HuSprAttrSet(w->items[cursor].spr, w->items[cursor].off, 0x8000);
                    HuSprAttrReset(w->items[cursor].spr, w->items[cursor].on, 0x8000);
                    cursor = res;
                    w->cursor = cursor;
                    w->items[cursor].state = 0x10;
                    dirty = 1;
                }
            }
        }
        if (lastCursor != w->cursor) {
            lastCursor = w->cursor;
            if (w->tbl != NULL) {
                pos->x = offX + w->tbl[lastCursor].x;
                pos->y = offY + w->tbl[lastCursor].y;
            }
            cursor = lastCursor;
        }
        if (tgtX != pos->x || tgtY != pos->y) {
            tgtX = pos->x;
            tgtY = pos->y;
            if ((timer = w->time) != 0) {
                startX = curX;
                startY = curY;
                dX = tgtX - curX;
                dY = tgtY - curY;
            }
        }
        if (alphaSpd != 0) {
            alpha += alphaSpd;
            if (alpha >= 0x100) {
                alpha = 0xFF;
                alphaSpd = 0;
                w->cmd = 0;
            } else if (alpha < 0) {
                alpha = 0;
                alphaSpd = 0;
                espDispOff(espr);
                active = 0;
                w->cmd = 0;
            }
            espTPLvlSet(espr, alpha);
        }
        if ((curX != tgtX) | (curY != tgtY)) {
            if (timer == 0) {
                curX = tgtX;
                curY = tgtY;
            } else {
                timer--;
                t = sindf(90.0f / w->time * (w->time - timer));
                curX = startX + dX * t;
                curY = startY + dY * t;
            }
            espPosSet(espr, curX, curY);
        }
        HuPrcVSleep();
    }
}

extern MsetupRingGoal msetup_CharPanelGoalTbl;
extern MsetupRingGoal msetup_PanelCenterGoalTbl;
extern u8 msetup_SelectCharTbl[];
extern s32 msetup_CharPickedSprTbl[];
extern s32 msetup_CharPointNameTbl[];
extern s32 msetup_CharSprTbl[];
extern s32 msetup_CharSelectMesTbl[];
extern s32 msetup_DuelCharSelectMesTbl[];
extern Process *msetup_PartnerProcess;
extern s16 msetup_PartnerWork[];
void msetup_PartnerInfoProc(void);
void msetup_HookScreenPosGet(s16, s32, f32 *);

// Step 2: choose the characters.
s16 msetup_CharSelect(MsetupStepData *stepData) {
    MsetupRing ring[2];
    MsCurItem items[8];
    MsCurWork work[4];
    Process *prc[4];
    s16 spr[16];
    f32 xy[2];
    MsCurPos tbl[8];
    s32 file[2];
    s8 order[4];
    s16 mdl;
    s32 *msg;
    s16 grp;
    s16 com;
    s16 n;
    s16 start;
    s16 espr;
    s16 cspr;
    MsCurWork *w;
    MsCurItem *it;
    s16 total;
    s16 state;
    s16 owner;
    s16 ok;
    s16 a;
    s16 j;
    s32 i;
    s32 l;
    s32 k;
    s16 cnt;

    msetup_MesClear();
    stepData->result = 0;
    msetup_PartnerProcess = NULL;
    cspr = -1;
    espr = -1;
    switch (msetup_Type) {
        case 0:
        default:
            msg = msetup_CharSelectMesTbl;
            break;
        case 1:
            msg = msetup_DuelCharSelectMesTbl;
            msetup_PartnerWork[0] = 0;
            msetup_PartnerWork[1] = 0;
            msetup_PartnerProcess = omAddPrcObj(msetup_PartnerInfoProc, 0x3F00, 0x600, 0);
            msetup_PartnerProcess->user_data = msetup_PartnerWork;
            break;
    }
    msetup_PanelPairCreate((Array2D *)ring, 2, 90.0f);
    msetup_PanelsDynamicFree((s16(*)[18])ring, 2);
    mdl = ModelRead3(0x140007, 0x289);
    Hu3DModelRemakeStatic(mdl);
    Hu3DModelAttrChange(mdl, 4, 4);
    Hu3DModelScaleSet(mdl, 1.2f, 1.2f, 1.2f);
    Hu3DModelPosSet(mdl, 0.0f, 300.0f, -280.0f);
    Hu3DMotionAttrChange(mdl, 1, 1);
    grp = HuSprGrpCreate(16, 0);
    for (i = 0; i < 8; i++) {
        msetup_HookScreenPosGet(mdl, msetup_CharPointNameTbl[i], xy);
        file[0] = msetup_CharSprTbl[i];
        file[1] = msetup_CharPickedSprTbl[i];
        owner = 0;
        if (i == 3) {
            if (_CheckFlag(0x2E) == 0) {
                owner = -1;
            }
        } else if (i == 7) {
            if (_CheckFlag(0x2F) == 0) {
                owner = -1;
            }
        }
        if (owner == -1) {
            file[0] = 0x14001C;
            file[1] = 0x14001C;
        }
        items[i].spr = grp;
        items[i].on = i;
        items[i].off = i + 8;
        items[i].state = owner;
        tbl[i].x = xy[0] + 6.0f;
        tbl[i].y = xy[1] - 2.0f;
        for (l = 0, k = i; l < 2; l++, k += 8) {
            s16 id = espFileLoad(file[l]);

            spr[k] = id;
            HuSprAlphaSet(grp, k, 0x100);
            HuSprAttrReset(grp, k, 0xFFFF);
            HuSprAttrSet(grp, k, 0x9000);
            HuSprScaleSet(grp, k, 1.0f, 1.0f);
            HuSprAnmModeSet(grp, k, 0);
            HuSprResSet(grp, k, id, 0);
            HuSprPriSet(grp, k, 600);
            HuSprPosSet(grp, k, xy[0], xy[1]);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        prc[i] = NULL;
        order[i] = -1;
    }
    n = msetup_Sel.humanNum;
    com = msetup_Sel.comNum;
    total = n;
    cnt = n;
    if (com != 0) {
        total = cnt + 1;
    }
    for (i = 0; i < n; i++) {
        if (items[i].state == 0) {
            order[i] = i;
        } else {
            for (j = i + 1; j < 8; j++) {
                if (items[j].state == 0) {
                    break;
                }
            }
            if (j >= 8) {
                j = i;
            }
            order[i] = j;
        }
    }
    for (i = 0; i < total; i++) {
        prc[i] = omAddPrcObj(msetup_CursorProc, 0x3F00, 0x800, 0);
        w = &work[i];
        prc[i]->user_data = w;
        w->items = items;
        w->tbl = tbl;
        w->cmd = 0;
        if (i < n) {
            w->kind = i;
            w->pad = msetup_Sel.pad[i];
            w->cursor = order[i];
            w->time = 4;
            w->num = 1;
        } else {
            w->kind = 4;
            w->pad = msetup_FirstPad;
            w->cursor = 0;
            w->time = 0;
            w->num = com;
        }
        w->result = 0;
    }
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, 2, 15, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    Hu3DModelPosSet(mdl, 0.0f, 300.0f, -280.0f);
    Hu3DModelAttrChange(mdl, 4, 0);
    msetup_PanelsMove(ring, &msetup_CharPanelGoalTbl, 2, 7, &mdl, 1, 0.1f, 1.2f);
    for (i = 0; i < 8; i++) {
        HuSprAttrReset(grp, i, 0x8000);
    }
    for (a = 0; a < 0x100; a += 0x24) {
        for (i = 0; i < 8; i++) {
            HuSprAlphaSet(grp, i, a);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 8; i++) {
        HuSprAlphaSet(grp, i, 0x100);
    }
    switch (msetup_Type) {
        case 0:
        default:
            start = 0;
            state = 0;
            break;
        case 1:
            start = 2;
            state = 2;
            msetup_PartnerWork[1] = 0;
            msetup_PartnerWork[0] = 1;
            break;
        case 6:
            start = 3;
            state = 3;
            i = msetup_Sel.chr[0];
            for (j = 0; j < 8; j++) {
                if (msetup_SelectCharTbl[j] == i) {
                    break;
                }
            }
            if (j >= 8) {
                j = 0;
            }
            items[j].state = 1;
            it = &items[j];
            cspr = espFileLoad(msetup_CursorSprTbl[0]);
            espr = InitEspriteSlot(cspr, 0, 1);
            espPriSet(espr, 2);
            espScaleSet(espr, 0.75f, 0.75f);
            espTPLvlSet(espr, 0x100);
            espPosSet(espr, tbl[j].x, tbl[j].y + 12);
            HuSprAttrSet(grp, it->on, 0x8000);
            HuSprAttrReset(grp, it->off, 0x8000);
            break;
    }
    do {
        switch (state) {
            case 0:
                msetup_MesSet(msg[0]);
                msetup_MesWait();
                for (i = 0; i < n; i++) {
                    work[i].cmd = 1;
                }
                do {
                    j = 0;
                    HuPrcVSleep();
                    ok = 1;
                    for (i = 0; i < n; i++) {
                        if (work[i].result > 0) {
                            j++;
                        }
                    }
                    if (work[0].result < 0) {
                        ok = 0;
                    }
                } while (ok && j < n);
                for (i = 0; i < n; i++) {
                    work[i].cmd = 2;
                    owner = work[i].kind + 1;
                    for (j = 0; j < 8; j++) {
                        if (owner == items[j].state) {
                            break;
                        }
                    }
                    msetup_Sel.chr[i] = msetup_SelectCharTbl[j];
                    msetup_Sel.cpuLevel[i] = 0xFF;
                }
                state = com ? 1 : -1;
                if (!ok) {
                    state = -1;
                    stepData->result = state;
                }
                break;
            case 1:
                msetup_MesSet(msg[com]);
                msetup_MesWait();
                w = &work[cnt];
                for (i = 0; i < 8; i++) {
                    if (items[i].state == 0) {
                        break;
                    }
                }
                if (i >= 8) {
                    i = 0;
                }
                w->time = 0;
                w->cursor = i;
                HuPrcVSleep();
                w->time = 4;
                w->cmd = 1;
                do {
                    HuPrcVSleep();
                } while (w->result == 0);
                w->cmd = 2;
                if (w->result < 0) {
                    state = start;
                } else {
                    for (j = 0; j < 8; j++) {
                        if (w->kind < items[j].state) {
                            i = cnt + (s16)(items[j].state - w->kind - 1);
                            if (i < 4) {
                                msetup_Sel.chr[i] = msetup_SelectCharTbl[j];
                                msetup_Sel.cpuLevel[i] = 1;
                            }
                        }
                    }
                    state = -1;
                }
                break;
            case 2:
                msetup_MesSet(msg[0]);
                msetup_MesWait();
                state = com ? 1 : -1;
                for (j = 0; j < n; j++) {
                    w = &work[j];
                    owner = w->kind + 1;
                    for (i = 0; i < 8; i++) {
                        if (owner == items[i].state) {
                            break;
                        }
                    }
                    if (i >= 8) {
                        for (i = 0; i < 8; i++) {
                            if (items[i].state == 0) {
                                break;
                            }
                        }
                        if (i >= 8) {
                            i = 0;
                        }
                    }
                    w->time = 0;
                    w->cursor = i;
                    HuPrcVSleep();
                    w->time = 4;
                    w->cmd = 1;
                    do {
                        HuPrcVSleep();
                    } while (w->result == 0);
                    w->cmd = 2;
                    if (w->result < 0) {
                        if (--j < 0) {
                            state = -1;
                            stepData->result = state;
                            break;
                        }
                        j--;
                        continue;
                    }
                    owner = work[j].kind + 1;
                    for (i = 0; i < 8; i++) {
                        if (owner == items[i].state) {
                            break;
                        }
                    }
                    msetup_Sel.chr[j] = msetup_SelectCharTbl[i];
                    msetup_Sel.cpuLevel[j] = 0xFF;
                }
                break;
            case 3:
                msetup_MesSet(msg[com]);
                msetup_MesWait();
                w = &work[cnt];
                for (i = 0; i < 8; i++) {
                    if (items[i].state == 0) {
                        break;
                    }
                }
                if (i >= 8) {
                    i = 0;
                }
                w->time = 0;
                w->cursor = i;
                HuPrcVSleep();
                w->time = 4;
                w->cmd = 1;
                do {
                    HuPrcVSleep();
                } while (w->result == 0);
                w->cmd = 2;
                if (w->result < 0) {
                    msetup_MesSet(0x1501);
                    if (msetup_MesWait() != 0) {
                        state = 3;
                    } else {
                        stepData->result = -1;
                        espDispOff(espr);
                        state = -1;
                    }
                } else {
                    for (j = 0; j < 8; j++) {
                        if (w->kind < items[j].state) {
                            i = cnt + (s16)(items[j].state - w->kind - 1);
                            if (i < 4) {
                                msetup_Sel.chr[i] = msetup_SelectCharTbl[j];
                                msetup_Sel.cpuLevel[i] = 1;
                            }
                        }
                    }
                    espDispOff(espr);
                    state = -1;
                }
                break;
        }
        HuPrcVSleep();
    } while (state >= 0);
    msetup_MesClear();
    if (msetup_PartnerProcess != NULL) {
        msetup_PartnerWork[0] = 2;
    }
    for (i = 0; i < 4; i++) {
        if (prc[i] != NULL) {
            work[i].cmd = -1;
        }
    }
    for (a = 0x100; a > 0; a -= 0x24) {
        for (i = 0; i < 16; i++) {
            HuSprAlphaSet(grp, i, a);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 16; i++) {
        HuSprAttrSet(grp, i, 0x8000);
    }
    msetup_PanelsMove(ring, &msetup_PanelCenterGoalTbl, 2, 7, &mdl, 1, 1.2f, 0.0f);
    if (msetup_PartnerProcess != NULL) {
        msetup_PartnerWork[0] = 3;
    }
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 1);
    if (msetup_PartnerProcess != NULL) {
        omDelPrcObj(msetup_PartnerProcess);
    }
    for (i = 0; i < 4; i++) {
        if (prc[i] != NULL) {
            omDelPrcObj(prc[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(ring[i].mdl);
    }
    HuSprGrpKill(grp);
    for (i = 0; i < 16; i++) {
        HuSprKill(spr[i]);
    }
    Hu3DModelKill(mdl);
    if (espr >= 0) {
        espKill(espr);
    }
    if (cspr >= 0) {
        HuSprKill(cspr);
    }
    return 0;
}

const char msetup_PanelTexName[] = "03tex_DEF";

const char msetup_TexNameWaluigi[] = "waruigi_DEF";

const char msetup_TexNameDonkey[] = "donkey_DEF";

const char msetup_TexNameWario[] = "wario_DEF";

const char msetup_TexNameYoshi[] = "yoshi_DEF";

const char msetup_TexNameDaisy[] = "daisy_DEF";

const char msetup_TexNamePeach[] = "peach_DEF";

const char msetup_TexNameLuigi[] = "ruigi_DEF";

const char msetup_TexNameMario[] = "mario_DEF";

const char msetup_PointNameWaluigi[] = "waluigi";

const char msetup_PointNameDonkey[] = "donkey";

const char msetup_PointNameWario[] = "wario";

const char msetup_PointNameYoshi[] = "yoshi";

const char msetup_PointNameDaisy[] = "daisy";

const char msetup_PointNamePeach[] = "peach";

const char msetup_PointNameLuigi[] = "luigi";

const char msetup_PointNameMario[] = "mario";

const char msetup_PointNameKobetu[] = "kobetu";

const char msetup_PointNameZenin[] = "zenin";

const char msetup_PointNameSTuyoi[] = "s_tuyoi";

const char msetup_PointNameTuyoi[] = "tuyoi";

const char msetup_PointNameFutuu[] = "futuu";

const char msetup_PointNameYowai[] = "yowai";

typedef struct MsetupLabelLocal {
    /* 0x00 */ s16 files[6];
    /* 0x0C */ s16 pad[2];
    /* 0x10 */ f32 pos[2];
    /* 0x18 */ s16 alpha[4];
    /* 0x20 */ s16 speed[4];
    /* 0x28 */ s16 on[4];
    /* 0x30 */ s16 delay[4];
} MsetupLabelLocal;

typedef struct MsetupLabelWork {
    /* 0x00 */ s16 cmd;
    /* 0x02 */ s16 mdl;
    /* 0x04 */ s16 mode;
} MsetupLabelWork;

void msetup_HookScreenPosGet(s16, s32, f32 *);
extern s32 msetup_SkillPointNameTbl[];
extern s32 msetup_SkillSprTbl[];
extern s16 msetup_SkillLabelFirstTbl[];
extern s16 msetup_SkillLabelLastTbl[];

// Fade the labels on the skill board in and out.
void msetup_SkillLabelProc(void) {
    MsetupLabelLocal l;
    MsetupLabelWork *w;
    s16 grp;
    s16 mdl;
    s32 i;
    s16 j;
    s32 k;
    s16 last;
    u16 first;
    u16 end;

    w = HuPrcCurrentGet()->user_data;
    mdl = w->mdl;
    grp = HuSprGrpCreate(6, 0);
    for (k = 0; k < 6; k++) {
        j = espFileLoad(msetup_SkillSprTbl[k]);
        l.files[k] = j;
        HuSprAlphaSet(grp, k, 0);
        HuSprAttrReset(grp, k, 0xFFFF);
        HuSprAttrSet(grp, k, 0x9000);
        HuSprScaleSet(grp, k, 1.0f, 1.0f);
        HuSprAnmModeSet(grp, k, 0);
        HuSprResSet(grp, k, j, 0);
        HuSprPriSet(grp, k, 0x258);
    }
    for (k = 0; k < 2; k++) {
        l.alpha[k] = 0;
        l.speed[k] = 0;
        l.on[k] = 0;
        l.delay[k] = 0;
    }
    last = 0;
    while (TRUE) {
        if (last != w->cmd) {
            switch (w->cmd) {
                case 0:
                    break;
                case 1:
                    j = 0;
                    goto show;
                case 3:
                    j = 1;
                show:
                    if (l.on[j] == 0) {
                        l.alpha[j] = 0;
                        l.speed[j] = 0x24;
                        l.on[j] = 1;
                        l.delay[j] = 3;
                    }
                    w->cmd = 0;
                    break;
                case 2:
                    j = 0;
                    goto hide;
                case 4:
                    j = 1;
                hide:
                    if (l.on[j] != 0) {
                        l.alpha[j] = 0x100;
                        l.speed[j] = -0x24;
                        l.delay[j] = 0;
                    }
                    w->cmd = 0;
                    break;
                case 5:
                    j = 0;
                    i = 0;
                    if (l.on[0] != 0 && l.on[1] == 0) {
                        i = 1;
                    } else if (l.on[1] != 0 && l.on[0] == 0) {
                        j = 1;
                        i = 0;
                    }
                    if ((j != 0) | (i != 0)) {
                        l.alpha[j] = 0x100;
                        l.speed[j] = -0x55;
                        l.delay[j] = 0;
                        l.alpha[i] = 0;
                        l.speed[i] = 0x55;
                        l.on[i] = 1;
                        l.delay[i] = 4;
                    }
                    w->cmd = 0;
                    break;
                case 6:
                    for (j = 0; j < 2; j++) {
                        if (l.on[j] != 0) {
                            l.alpha[j] = 0x100;
                            l.speed[j] = -0x24;
                            l.delay[j] = 0;
                        }
                    }
                    w->cmd = 0;
                    break;
                case 7:
                    w->cmd = -1;
                    break;
            }
            last = w->cmd;
        }
        for (i = 0; i < 2; i++) {
            if (l.on[i] == 0) {
                continue;
            }
            if (l.delay[i] != 0) {
                l.delay[i]--;
                continue;
            }
            first = msetup_SkillLabelFirstTbl[i];
            end = msetup_SkillLabelLastTbl[i];
            if (i == 1 && w->mode == 3) {
                end--;
            }
            for (k = (s16)first; k <= (s16)end; k++) {
                msetup_HookScreenPosGet(mdl, msetup_SkillPointNameTbl[k], l.pos);
                HuSprPosSet(grp, k, l.pos[0], l.pos[1]);
            }
            if (l.speed[i] != 0) {
                j = l.alpha[i];
                l.alpha[i] += l.speed[i];
                if (l.alpha[i] <= 0) {
                    l.alpha[i] = 0;
                    l.speed[i] = 0;
                    l.on[i] = 0;
                    for (k = (s16)first; k <= (s16)end; k++) {
                        HuSprAttrSet(grp, k, 0x8000);
                    }
                } else if (l.alpha[i] >= 0x100) {
                    l.alpha[i] = 0x100;
                    l.speed[i] = 0;
                } else if (j == 0) {
                    for (k = (s16)first; k <= (s16)end; k++) {
                        HuSprAttrReset(grp, k, 0x8000);
                    }
                }
                for (k = (s16)first; k <= (s16)end; k++) {
                    HuSprAlphaSet(grp, k, l.alpha[i]);
                }
            }
        }
        HuPrcVSleep();
        if (last < 0) {
            break;
        }
    }
    HuSprGrpKill(grp);
    for (k = 0; k < 6; k++) {
        if (l.files[k] >= 0) {
            HuSprKill(l.files[k]);
        }
    }
    w->cmd = 0;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s32 msetup_SkillSameMesTbl[];

// Choose one skill level for all computers or separate ones. Returns 0 (all), 1 (separate) or -1.
s16 msetup_SkillSameSelect(s16 sel, s16 *btnPrev, MsCurWork *w) {
    s16 last;
    s32 btn;

    msetup_MesSet(0x1514);
    last = -1;
    msetup_MesWait();
    w->cursor = sel;
    HuPrcVSleep();
    w->time = 4;
    w->cmd = 1;
    msetup_PadTrigGet(msetup_FirstPad, btnPrev);
    while (TRUE) {
        if (last != sel) {
            last = sel;
            msetup_MesSet(msetup_SkillSameMesTbl[sel]);
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, btnPrev);
        if (btn & 0x900) {
            sel = 0;
        } else if (btn & 0x600) {
            sel = 1;
        }
        if (sel != w->cursor) {
            HuAudFXPlay(1);
            w->cursor = sel;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            sel = -1;
            break;
        }
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            break;
        }
        HuPrcVSleep();
    }
    w->cmd = 2;
    return sel;
}

void msetup_MesInsert(u32, s8);

// Choose the computer skill level or levels. Returns -1 when backed out.
s16 msetup_SkillLevelSelect(separate, levels, btnPrev, w)
s16 separate;
u16 levels;
s16 *btnPrev;
MsCurWork *w;
{
    s16 order[4];
    s16 c;
    s16 cnt;
    s16 i;
    s16 last;
    s16 sel;
    s32 btn;
    s32 msg;
    s32 j;
    s16 k;

    c = msetup_Sel.humanNum;
    cnt = msetup_Sel.comNum;
    for (i = 0; c < 4; i++, c++) {
        order[i] = c;
    }
    i = 0;
    last = -1;
    w->time = 0;
    sel = msetup_Sel.cpuLevel[order[0]];
    w->cursor = sel;
    HuPrcVSleep();
    HuPrcVSleep();
    w->time = 4;
    w->cmd = 1;
    msetup_PadTrigGet(msetup_FirstPad, btnPrev);
    while (TRUE) {
        if (last != i) {
            if (separate) {
                msetup_MesInsert(msetup_Sel.chr[order[i]] + 0x1C00, 0);
                msg = 0x1518;
            } else {
                msg = 0x1517;
            }
            last = i;
            msetup_MesSet(msg);
            sel = msetup_Sel.cpuLevel[order[i]];
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, btnPrev);
        if (btn & 0x900) {
            sel++;
            if (sel >= (s16)levels) {
                sel = levels - 1;
            }
        } else if (btn & 0x600) {
            sel--;
            if (sel < 0) {
                sel = 0;
            }
        }
        if (sel != w->cursor) {
            HuAudFXPlay(1);
            w->cursor = sel;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            if (separate == 0 || --i < 0) {
                sel = -1;
                break;
            }
            msetup_PlayerCmdTbl[order[i]].cmd = 6;
        }
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            if (separate) {
                k = order[i];
                msetup_Sel.cpuLevel[k] = sel;
                msetup_PlayerCmdTbl[k].cmd = 5;
                i++;
                if (i >= cnt) {
                    break;
                }
            } else {
                for (j = 0; j < cnt; j++) {
                    k = order[j];
                    msetup_Sel.cpuLevel[k] = sel;
                    msetup_PlayerCmdTbl[k].cmd = 5;
                }
                break;
            }
        }
        HuPrcVSleep();
    }
    w->cmd = 2;
    return sel;
}

extern s32 msetup_SlideSprTbl[];
extern MsCurPos msetup_SkillCursorPos4[];
extern MsCurPos *msetup_SkillCursorPosTbl[];
extern MsetupRingGoal msetup_PanelCenterGoalTbl;
extern MsetupRingGoal msetup_SkillPanelGoalTbl;
extern s16 msetup_MesWinType;
extern u8 msetup_ComNum;

// Step 3: choose computer skill levels.
s16 msetup_CpuLevelSelect(s32 data) {
    Process *procs[2];
    MsetupSlideWork slides[2];
    MsetupLabelWork help;
    Array2D rings;
    s16 mdl;
    s16 btnPrev;
    Process *helpPrc;
    Process *prc;
    MsetupSlideWork *s;
    f32 rot;
    s16 r;
    s16 sel;
    s16 state;
    s32 i;
    s32 mode;

    ((MsetupStepData *)data)->result = 0;
    msetup_MesClear();
    msetup_PanelPairCreate(&rings, 2, 90.0f);
    msetup_PanelsDynamicFree(rings, 2);
    mdl = ModelRead3(0x140007, 0x289);
    Hu3DModelRemakeStatic(mdl);
    Hu3DModelAttrChange(mdl, 4, 4);
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(mdl, 0.0f, -300.0f, -280.0f);
    Hu3DMotionAttrChange(mdl, 1, 1);
    if (_CheckFlag(0x2D)) {
        Hu3DMotionTimeSet(mdl, D_800CCF58_main[HmfModelData[mdl].unk02].unk02);
        mode = 4;
    } else {
        Hu3DMotionTimeSet(mdl, 0.0f);
        mode = 3;
    }
    if (msetup_ComNum == 1) {
        Hu3DModelRotSet(mdl, 180.0f, 0.0f, 0.0f);
    }
    help.cmd = 0;
    help.mdl = mdl;
    help.mode = mode;
    helpPrc = omAddPrcObj(msetup_SkillLabelProc, 0x3F00, 0x800, 0);
    helpPrc->user_data = &help;
    for (i = 0; i < 2; i++) {
        prc = omAddPrcObj(msetup_SlideSprProc, 0x3F00, 0x800, 0);
        procs[i] = prc;
        s = &slides[i];
        prc->user_data = s;
        s->pos.x = 0xA0;
        s->pos.y = 0x78;
        if (i == 1 && mode == 4) {
            s->tbl = msetup_SkillCursorPos4;
        } else {
            s->tbl = msetup_SkillCursorPosTbl[i];
        }
        s->file = msetup_SlideSprTbl[1 - i];
        s->idx = -1;
        s->cmd = 0;
        s->time = 0;
        s->attr = 0;
    }
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(&rings, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    Hu3DModelPosSet(mdl, 0.0f, 300.0f, -280.0f);
    msetup_MesWinType = 1;
    Hu3DModelScaleSet(mdl, 0.1f, 0.1f, 0.1f);
    Hu3DModelAttrChange(mdl, 4, 0);
    if (msetup_ComNum == 1) {
        help.cmd = 3;
    } else {
        help.cmd = 1;
    }
    msetup_PanelsMove((MsetupRing *)rings, &msetup_SkillPanelGoalTbl, 2, 7, &mdl, 1, 0.1f, 1.2f);
    state = (msetup_ComNum == 1) ? 2 : 1;
    sel = 0;
    do {
        switch (state) {
            case 1:
                r = msetup_SkillSameSelect(sel, &btnPrev, (MsCurWork *)&slides[0]);
                if (r < 0) {
                    ((MsetupStepData *)data)->result = -1;
                    state = -1;
                } else {
                    sel = r;
                    state++;
                    rot = 0.0f;
                    help.cmd = 5;
                    for (i = 0; i < 7; i++) {
                        rot += 180.0f / 7.0f;
                        Hu3DModelRotSet(mdl, rot, 0.0f, 0.0f);
                        HuPrcVSleep();
                    }
                }
                break;
            case 2:
                if (msetup_SkillLevelSelect(sel, mode, &btnPrev, (MsCurWork *)&slides[1]) < 0) {
                    if (msetup_ComNum == 1) {
                        ((MsetupStepData *)data)->result = -1;
                        state = -1;
                    } else {
                        state = 1;
                        rot = 180.0f;
                        help.cmd = 5;
                        for (i = 0; i < 7; i++) {
                            rot -= 180.0f / 7.0f;
                            Hu3DModelRotSet(mdl, rot, 0.0f, 0.0f);
                            HuPrcVSleep();
                        }
                    }
                } else {
                    state = -1;
                }
                break;
        }
        HuPrcVSleep();
    } while (state > 0);
    help.cmd = 6;
    msetup_PanelsMove((MsetupRing *)rings, &msetup_PanelCenterGoalTbl, 2, 7, &mdl, 1, 1.1f, 0.0f);
    slides[0].cmd = -1;
    slides[1].cmd = -1;
    help.cmd = 7;
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(&rings, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 1);
    omDelPrcObj(helpPrc);
    omDelPrcObj(procs[0]);
    omDelPrcObj(procs[1]);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(rings[i][12]);
    }
    Hu3DModelKill(mdl);
    return 0;
}

u16 HmfAnimRead(void *, s32, char *);
void HmfAnimFlagSet(s16, s32, s32);
extern const char msetup_PanelTexName[];

// A spinning panel with two choices. Writes the choice, or -1, to the step result.
s16 msetup_TwoChoiceSelect(s32 data, s32 animData, s32 *msgs, s32 sel) {
    Array2D panels;
    s16 btnPrev;
    f32 rot;
    f32 step;
    omObjData *arrows;
    s16 anim;
    s16 panelMdl;
    s16 last;
    s16 dir;
    s32 btn;
    s32 i;

    ((MsetupStepData *)data)->result = sel;
    msetup_MesClear();
    msetup_PanelPairCreate(&panels, 2, 0);
    panelMdl = panels[0][12];
    anim = HmfAnimRead(HmfModelData[panelMdl].hmf, animData, msetup_PanelTexName);
    Hu3DModelRemakeStatic(panelMdl);
    HmfAnimFlagSet(anim, 1, 1);
    msetup_PanelsDynamicFree(panels, 2);
    HmfAnimBankSet(anim, sel & 0xFF);
    arrows = msetup_ArrowsCreate(0x60, 0xE0, 0x48);
    if (msgs != NULL) {
        msetup_MesSet(msgs[0]);
        msetup_MesWait();
    }
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(&panels, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.52f, 1);
    arrows->work[0] = 1;
    arrows->work[1] = 36;
    Hu3DModelAttrChange(panels[1][12], 4, 4);
    for (rot = 0.0f; rot < 180.0f; rot += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, rot, 0);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(panelMdl, 0, 180.0f, 0);
    last = -1;
    msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    while (TRUE) {
        if (msgs != NULL && last != (s16)sel) {
            last = sel;
            msetup_MesSet(msgs[(s16)sel + 1]);
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            break;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            sel = -1;
            break;
        }
        dir = 0;
        if (btn & 0x900) {
            dir = 1;
        } else if (btn & 0x600) {
            dir = -1;
        }
        if (dir != 0) {
            HuAudFXPlay(1);
            sel ^= 1;
            if (dir > 0) {
                arrows->work[0] = 4;
                step = 45.0f;
            } else {
                arrows->work[0] = 3;
                step = -45.0f;
            }
            i = 4;
            rot = 180.0f;
            do {
                rot += step;
                Hu3DModelRotSet(panelMdl, 0, rot, 0);
                i--;
                HuPrcVSleep();
            } while (i != 0);
            HmfAnimBankSet(anim, sel & 0xFF);
            i = 4;
            rot = 0.0f;
            do {
                rot += step;
                Hu3DModelRotSet(panelMdl, 0, rot, 0);
                i--;
                HuPrcVSleep();
            } while (i != 0);
        }
        HuPrcVSleep();
    }
    ((MsetupStepData *)data)->result = sel;
    arrows->work[0] = 2;
    arrows->work[1] = 17;
    for (rot = 180.0f; rot < 360.0f; rot += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, rot, 0);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(panelMdl, 0, 0.0f, 0);
    Hu3DModelAttrChange(panels[1][12], 4, 0);
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(&panels, 2, 7, 360.0f, 400.0f, 1.52f, 0.1f, 1);
    msetup_ArrowsKill(arrows);
    if (anim >= 0) {
        HmfAnimKill2(anim);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(panels[i][12]);
    }
    return 0;
}

// Step 6: use a handicap or not.
s16 msetup_HandicapUseSelect(s32 data) {
    return msetup_TwoChoiceSelect(data, 0x140021, msetup_HandicapMesTbl, 1);
}

// Step 7: bonus stars on or off.
s16 msetup_BonusSelect(s32 data) {
    return msetup_TwoChoiceSelect(data, 0x140022, msetup_BonusMesTbl, 0);
}

// Step 11: use a duel handicap or not.
s16 msetup_DuelHandicapUseSelect(s32 data) {
    return msetup_TwoChoiceSelect(data, 0x140021, msetup_DuelHandicapMesTbl, 1);
}

// Step 13: all Mini-Games or easy ones only.
s16 msetup_MinigameSetSelect(s32 data) {
    s32 *table = msetup_MinigameMesTbl;

    if (msetup_Type == 1) {
        table = msetup_DuelMinigameMesTbl;
    }
    return msetup_TwoChoiceSelect(data, 0x140050, table, 0);
}

// Step 8: choose the board.
s32 msetup_BoardSelect(MsetupStepData *stepData) {
#define MODE_PARTY 0
#define MODE_DUEL 1
#define FLAG_WALUIGIS_ISLAND 0x31
#define FLAG_BACKTRACK 0x30
    Array2D panels;
    s16 btnPrev;
    s32 *sprTbl;
    s32 boardCountMaxCopy;
    f32 amount;
    void *pictureData;
    omObjData *arrows;
    s16 prevBoardIndex;
    s16 backgroundEspriteSlot;
    s16 pictureSpr;
    s32 btn;
    s32 pictureY;
    s32 boardCountMax;
    s32 *mesTbl;
    s16 curBoardIndex;
    s16 panelMdl;
    s32 i;
    f32 pictureScale;

    mesTbl = NULL;
    sprTbl = NULL;
    curBoardIndex = msetup_BoardNo;
    stepData->result = 0;
    backgroundEspriteSlot = -1;
    pictureSpr = -1;
    boardCountMax = 6;
    pictureY = 70;
    pictureScale = 1.0f;

    switch (msetup_Type) { // current mode
        case MODE_PARTY:
            mesTbl = msetup_BoardMesTbl;
            sprTbl = msetup_BoardSprTbl; // party mode board backgrounds
            pictureScale = 1.0f;
            pictureY = 74;
            boardCountMax = 5;
            if (_CheckFlag(FLAG_WALUIGIS_ISLAND) != 0) {
                boardCountMax = 6;
            }
            break;
        case MODE_DUEL:
            mesTbl = msetup_DuelBoardMesTbl;
            sprTbl = msetup_DuelBoardSprTbl; // duel mode board backgrounds
            pictureY = 74;
            boardCountMax = 5;
            if (_CheckFlag(FLAG_BACKTRACK) != 0) {
                boardCountMax = 6;
            }
            break;
    }

    msetup_MesClear();
    msetup_PanelPairCreate(&panels, 2, 0);
    msetup_PanelsDynamicFree(panels, 2);
    panelMdl = panels[0][12];
    arrows = msetup_ArrowsCreate(0x40, 0x100, 0x48);
    msetup_MesSet(mesTbl[6]);
    msetup_MesWait();
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(&panels, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    Hu3DModelAttrChange(panels[1][12], 4, 4);

    for (amount = 0.0f; amount < 180.0f; amount += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, amount, 0);
        HuPrcVSleep();
    }

    Hu3DModelRotSet(panelMdl, 0, 180.0f, 0);
    arrows->work[0] = 1;
    arrows->work[1] = 36;

    for (amount = 1.0f; amount < 2.5f; amount += (3.0f / 14.0f)) {
        Hu3DModelScaleSet(panelMdl, amount, amount, amount);
        HuPrcVSleep();
    }

    Hu3DModelScaleSet(panelMdl, 2.5f, 2.5f, 2.5f);
    prevBoardIndex = -1;
    btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    boardCountMaxCopy = boardCountMax;
    while (1) {
        btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        if (btn & A_BUTTON) {
            HuAudFXPlay(2);
            break;
        }
        if (btn & B_BUTTON) {
            HuAudFXPlay(4);
            curBoardIndex = -1;
            break;
        }
        if (btn & (U_JPAD | R_JPAD)) {
            curBoardIndex++;
            curBoardIndex = (boardCountMaxCopy <= curBoardIndex) ? 0 : curBoardIndex;
            HuAudFXPlay(1);
            arrows->work[0] = 4;
        } else {
            if (btn & (D_JPAD | L_JPAD)) {
                if (--curBoardIndex < 0) {
                    curBoardIndex = boardCountMax - 1;
                }
                HuAudFXPlay(1);
                arrows->work[0] = 3;
            }
        }
        // check if background image should update
        if (prevBoardIndex != curBoardIndex) {
            if (backgroundEspriteSlot >= 0) {
                for (i = 255; i > 0; i -= (255 / 5)) {
                    espTPLvlSet(backgroundEspriteSlot, i);
                    HuPrcVSleep();
                }
                espKill(backgroundEspriteSlot);
                HuSprKill(pictureSpr);
            }
            pictureData = DataReadTemp(sprTbl[curBoardIndex]);
            pictureSpr = HuSprResRead(pictureData);
            DataCloseTemp(pictureData);
            backgroundEspriteSlot = InitEspriteSlot(pictureSpr, 0, 1);
            espAttrSet(backgroundEspriteSlot, 0x1000);
            espPriSet(backgroundEspriteSlot, 1);
            espPosSet(backgroundEspriteSlot, 0xA0, pictureY);
            espScaleSet(backgroundEspriteSlot, pictureScale, pictureScale);
            for (i = 0; i < 255; i += (255 / 5)) {
                espTPLvlSet(backgroundEspriteSlot, i);
                HuPrcVSleep();
            }
            espTPLvlSet(backgroundEspriteSlot, 0xFF);
            prevBoardIndex = curBoardIndex;
            msetup_MesSet(mesTbl[curBoardIndex]);
        }
        HuPrcVSleep();
    }

    stepData->result = curBoardIndex;
    if (curBoardIndex >= 0) {
        msetup_BoardNo = curBoardIndex;
    }

    arrows->work[0] = 2;
    arrows->work[1] = 17;

    for (i = 255; i > 0; i -= (255 / 5)) {
        espTPLvlSet(backgroundEspriteSlot, i);
        HuPrcVSleep();
    }

    espTPLvlSet(backgroundEspriteSlot, 0);

    for (amount = 2.5f; amount > 1.0f; amount += -(3.0f / 14.0f)) {
        Hu3DModelScaleSet(panelMdl, amount, amount, amount);
        HuPrcVSleep();
    }

    Hu3DModelScaleSet(panelMdl, 1.0f, 1.0f, 1.0f);

    for (amount = 180.0f; amount < 360.0f; amount += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, amount, 0);
        HuPrcVSleep();
    }

    Hu3DModelRotSet(panelMdl, 0, 0.0f, 0);
    Hu3DModelAttrChange(panels[1][12], 4, 0);
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(&panels, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 1);

    if (curBoardIndex >= 0) {
        msetup_SummarySet(msetup_SummaryProcess, 0, panels[0][12], -1);
        msetup_SummarySet(msetup_SummaryProcess, 2, backgroundEspriteSlot, pictureSpr);
        Hu3DModelKill(panels[1][12]);
    } else {
        for (i = 0; i < 2; i++) {
            Hu3DModelKill(panels[i][12]);
        }
        espKill(backgroundEspriteSlot);
        HuSprKill(pictureSpr);
    }
    msetup_ArrowsKill(arrows);
    return 0;
}

extern s32 msetup_StoryBoardMesTbl[];
extern s32 msetup_StoryDuelBoardMesTbl[];

// Step 12: show the board of the story mode stage.
s32 msetup_StoryBoardShow(MsetupStepData *stepData) {
    Array2D panels;
    s32 *sprTbl;
    f32 amount;
    void *pictureData;
    s16 backgroundEspriteSlot;
    s16 pictureSpr;
    s32 pictureY;
    s32 *mesTbl;
    u8 curBoardIndex;
    s16 panelMdl;
    s32 i;
    f32 pictureScale;

    mesTbl = NULL;
    sprTbl = NULL;
    curBoardIndex = msetup_BoardNo;
    stepData->result = 0;
    pictureY = 70;
    pictureScale = 1.0f;
    switch (msetup_Type) {
        case 2:
            mesTbl = msetup_StoryBoardMesTbl;
            sprTbl = msetup_BoardSprTbl;
            pictureScale = 1.0f;
            pictureY = 74;
            break;
        case 3:
            mesTbl = msetup_StoryDuelBoardMesTbl;
            sprTbl = msetup_DuelBoardSprTbl;
            pictureScale = 1.0f;
            pictureY = 74;
            break;
    }
    msetup_MesClear();
    msetup_PanelPairCreate(&panels, 2, 0);
    msetup_PanelsDynamicFree(panels, 2);
    panelMdl = panels[0][12];
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(&panels, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    Hu3DModelAttrChange(panels[1][12], 4, 4);
    for (amount = 0.0f; amount < 180.0f; amount += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, amount, 0);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(panelMdl, 0, 180.0f, 0);
    for (amount = 1.0f; amount < 2.5f; amount += (3.0f / 14.0f)) {
        Hu3DModelScaleSet(panelMdl, amount, amount, amount);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(panelMdl, 2.5f, 2.5f, 2.5f);
    pictureData = DataReadTemp(sprTbl[curBoardIndex]);
    pictureSpr = HuSprResRead(pictureData);
    DataCloseTemp(pictureData);
    backgroundEspriteSlot = InitEspriteSlot(pictureSpr, 0, 1);
    espAttrSet(backgroundEspriteSlot, 0x1000);
    espPriSet(backgroundEspriteSlot, 1);
    espPosSet(backgroundEspriteSlot, 0xA0, pictureY);
    espScaleSet(backgroundEspriteSlot, pictureScale, pictureScale);
    for (i = 0; i < 255; i += (255 / 7)) {
        espTPLvlSet(backgroundEspriteSlot, i);
        HuPrcVSleep();
    }
    espTPLvlSet(backgroundEspriteSlot, 0xFF);
    msetup_MesSet(mesTbl[curBoardIndex]);
    msetup_MesWait();
    for (i = 255; i > 0; i -= (255 / 7)) {
        espTPLvlSet(backgroundEspriteSlot, i);
        HuPrcVSleep();
    }
    for (amount = 2.5f; amount > 1.0f; amount += -(3.0f / 14.0f)) {
        Hu3DModelScaleSet(panelMdl, amount, amount, amount);
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(panelMdl, 1.0f, 1.0f, 1.0f);
    for (amount = 180.0f; amount < 360.0f; amount += (180.0f / 7.0f)) {
        Hu3DModelRotSet(panelMdl, 0, amount, 0);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(panelMdl, 0, 0.0f, 0);
    Hu3DModelAttrChange(panels[1][12], 4, 0);
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(&panels, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 1);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(panels[i][12]);
    }
    espKill(backgroundEspriteSlot);
    HuSprKill(pictureSpr);
    return 0;
}

extern const char msetup_PanelTexName[];
void HmfAnimFlagSet(s16, s32, s32);
u16 HmfAnimRead(void *, s32, char *);

// Step 4: each player's number of handicap stars, 0 to 9.
s16 msetup_HandicapStarSelect(s32 data) {
    MsetupStepData *stepData = (MsetupStepData *)data;
    MsetupRing ring[2];
    s16 btnPrev;
    s16 mdl;
    u16 anim;
    s16 last;
    s16 sel;
    s16 pl;
    s16 old;
    s16 dir;
    s32 neg;
    s32 i;
    s32 btn;
    f32 r;
    f32 step;
    omObjData *arrows;

    stepData->result = 0;
    sel = msetup_Sel.handicap[0];
    pl = 0;
    msetup_MesClear();
    msetup_PanelPairCreate((Array2D *)ring, 2, 0.0f);
    mdl = ring[0].mdl;
    anim = HmfAnimRead(HmfModelData[mdl].hmf, 0x140023, msetup_PanelTexName);
    Hu3DModelRemakeStatic(mdl);
    HmfAnimFlagSet(anim, 1, 1);
    msetup_PanelsDynamicFree((s16(*)[18])ring, 2);
    HmfAnimBankSet((s16)anim, sel);
    arrows = msetup_ArrowsCreate(0x60, 0xE0, 0x48);
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.4f, 1);
    arrows->work[0] = 1;
    arrows->work[1] = 0x24;
    Hu3DModelAttrChange(ring[1].mdl, 4, 4);
    for (r = 0.0f; r < 180.0f; r += 180.0f / 7.0f) {
        Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
    old = sel;
    last = -1;
    msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    while (1) {
        if (last != pl) {
            msetup_MesInsert(msetup_Sel.chr[pl] + 0x1C00, 0);
            msetup_MesSet(0x151C);
            last = pl;
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            msetup_Sel.handicap[pl] = sel;
            if (sel != 0) {
                msetup_PlayerCmdTbl[pl].cmd = 8;
            } else {
                msetup_PlayerCmdTbl[pl].cmd = 10;
            }
            pl++;
            if (pl >= 4) {
                stepData->result = 0;
                break;
            }
            sel = msetup_Sel.handicap[pl];
        } else if (btn & 0x4000) {
            HuAudFXPlay(4);
            pl--;
            if (pl < 0) {
                stepData->result = -1;
                break;
            }
            msetup_PlayerCmdTbl[pl].cmd = 9;
            sel = msetup_Sel.handicap[pl];
        }
        dir = 0;
        if (btn & 0x900) {
            sel++;
            if (sel >= 10) {
                sel = 0;
            }
            arrows->work[0] = 4;
        } else if (btn & 0x600) {
            sel--;
            if (sel < 0) {
                sel = 9;
            }
            arrows->work[0] = 3;
            dir = 1;
        }
        if (old != sel) {
            HuAudFXPlay(1);
            neg = dir;
            step = 45.0f;
            i = 4;
            if (neg) {
                step = -45.0f;
            }
            r = 180.0f;
            do {
                r += step;
                Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
                HuPrcVSleep();
            } while (--i != 0);
            HmfAnimBankSet((s16)anim, sel);
            i = 4;
            r = 0.0f;
            do {
                r += step;
                Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
                HuPrcVSleep();
            } while (--i != 0);
            old = sel;
        }
        HuPrcVSleep();
    }
    arrows->work[0] = 2;
    arrows->work[1] = 0x11;
    for (r = 180.0f; r < 360.0f; r += 180.0f / 7.0f) {
        Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(ring[1].mdl, 4, 0);
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, 2, 7, 360.0f, 400.0f, 1.4f, 0.1f, 1);
    msetup_ArrowsKill(arrows);
    if ((s16)anim >= 0) {
        HmfAnimKill2(anim);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(ring[i].mdl);
    }
    return 0;
}

// Which quarter the stick points to, 0 to 3, or -1 near the center.
s16 msetup_StickQuadrantGet(s16 pad) {
    u8 sx;
    u8 sy;
    f32 ang;
    s16 dir;

    sx = D_800CBB6E_main[pad];
    sy = D_800D20A1_main[pad];
    dir = 0;
    if ((u8)(sx + 30) < 61 && (u8)(sy + 30) < 61) {
        return -1;
    }
    ang = atan2df((s8)sx, (s8)sy);
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    if ((ang >= 0.0f) & (ang < 90.0f)) {
        dir = 0;
    } else if ((ang >= 90.0f) & (ang < 180.0f)) {
        dir = 1;
    } else if ((ang >= 180.0f) & (ang < 270.0f)) {
        dir = 2;
    } else if ((ang >= 270.0f) & (ang < 360.0f)) {
        dir = 3;
    }
    return dir;
}

extern const char msetup_PointName20Turn[];
extern const char msetup_PointName35Turn[];
extern const char msetup_PointName50Turn[];
extern const char msetup_PointNameQTurn[];
extern const char msetup_PointNameHari[];
extern f32 msetup_DialAngle;
extern f32 msetup_TurnModeRotTbl[];
extern s32 msetup_TurnModeMesTbl[];

// Choose Lite, Standard, Full or Custom on the dial.
s16 msetup_TurnModeSelect(s16 mdl, s16 anim, f32 (*mtx)[4], s16 *btnPrev, s32 start) {
    s32 hooks[4];
    s8 unused[4];
    f32 base[4][4][4];
    f32(*m)[4];
    f32 t;
    f32 rot;
    f32 target;
    f32 d;
    f32 s;
    s16 cur;
    s16 prev;
    s16 next;
    s16 i;
    s32 dir;
    s32 pad;
    s32 part;

    cur = start;
    hooks[0] = Hu3DModelObjGroupGet(mdl, msetup_PointName20Turn);
    Hu3DMtxCopy(base[0], hooks[0] + 0x58);
    hooks[1] = Hu3DModelObjGroupGet(mdl, msetup_PointName35Turn);
    Hu3DMtxCopy(base[1], hooks[1] + 0x58);
    hooks[2] = Hu3DModelObjGroupGet(mdl, msetup_PointName50Turn);
    Hu3DMtxCopy(base[2], hooks[2] + 0x58);
    hooks[3] = Hu3DModelObjGroupGet(mdl, msetup_PointNameQTurn);
    Hu3DMtxCopy(base[3], hooks[3] + 0x58);
    t = 0.0f;
    for (i = 0; i < 4; i++) {
        unused[i] = 0;
    }
    rot = msetup_DialAngle;
    target = msetup_TurnModeRotTbl[cur];
    prev = -1;
    while (TRUE) {
        u32 btn;
        pad = msetup_FirstPad;
        btn = msetup_PadTrigGet(pad, btnPrev);
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            cur = -1;
            break;
        }
        if (btn & 0x8000) {
            if (cur < 3) {
                HuAudFXPlay(0x139);
            } else {
                HuAudFXPlay(2);
            }
            break;
        }
        dir = btn >> 8;
        dir &= 0xF;
        if (dir != 0) {
            if (D_800CDA7C_main[msetup_FirstPad] & 0x300) {
                if (D_800CDA7C_main[msetup_FirstPad] & 0x100) {
                    next = cur + 1;
                    cur = next < 4 ? next : 0;
                    HuAudFXPlay(1);
                } else if (D_800CDA7C_main[msetup_FirstPad] & 0x200) {
                    next = cur - 1;
                    cur = next < 0 ? 3 : next;
                    HuAudFXPlay(1);
                }
            } else {
                dir = msetup_StickQuadrantGet(msetup_FirstPad);
                if (dir >= 0 && cur != dir) {
                    HuAudFXPlay(1);
                    cur = dir;
                }
            }
        }
        if (prev != cur) {
            msetup_MesSet(msetup_TurnModeMesTbl[cur]);
            msetup_DialAngle = target = msetup_TurnModeRotTbl[cur];
            if (prev >= 0) {
                m = (f32(*)[4])(hooks[prev] + 0x58);
                Hu3DMtxCopy(m, base[prev]);
                Hu3DMtxScaleApply(m, 1.0f, 1.0f, 1.0f);
            }
            prev = cur;
        }
        if (target != rot) {
            d = target - rot;
            s = fabsf(d);
            if (s > 180.0f) {
                d = -d;
            }
            if (d < 0.0f) {
                d = -24.0f;
            } else {
                d = 24.0f;
            }
            rot += d;
            if (rot > 360.0f) {
                rot -= 360.0f;
            } else if (rot < 0.0f) {
                rot += 360.0f;
            }
            m = (f32(*)[4])(Hu3DModelObjGroupGet(mdl, msetup_PointNameHari) + 0x58);
            Hu3DMtxCopy(m, mtx);
            Hu3DMtxRotApply(m, 0.0f, 0.0f, rot);
        }
        t += 12.0f;
        if (t >= 180.0f) {
            t -= 180.0f;
        }
        s = sindf(t) * 0.5f + 1.0f;
        m = (f32(*)[4])(hooks[cur] + 0x58);
        Hu3DMtxCopy(m, base[cur]);
        Hu3DMtxScaleApply(m, s, s, s);
        HuPrcVSleep();
    }
    m = (f32(*)[4])(hooks[prev] + 0x58);
    Hu3DMtxCopy(m, base[prev]);
    Hu3DMtxScaleApply(m, 1.0f, 1.0f, 1.0f);
    return cur;
}

// Choose the number of turns of a custom game.
s16 msetup_TurnCustomSelect(s16 mdl, s16 anim, s16 *btnPrev, s16 sel, MsetupRing *ring, omObjData *arrows) {
    f32 rot;
    s16 prev;
    s16 m;
    s16 next;
    u8 frame;
    s32 btn;
    s32 pad;

    HmfAnimBankSet(anim, sel);
    for (rot = 0.0f; rot <= 180.0f; rot += 25.714285f) {
        Hu3DModelRotSet(mdl, 0.0f, rot, 0.0f);
        HuPrcVSleep();
    }
    msetup_MesSet(0x1529);
    prev = -1;
    while (1) {
        pad = msetup_FirstPad;
        btn = msetup_PadTrigGet(pad, btnPrev);
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            sel = -1;
            break;
        }
        if (btn & 0x8000) {
            HuAudFXPlay(0x139);
            break;
        }
        if (btn & 0x900) {
            next = sel;
            next++;
            if (next >= 9) {
                next = 0;
            }
            sel = next;
            HuAudFXPlay(1);
            arrows->work[0] = 4;
        } else if (btn & 0x600) {
            sel--;
            if (sel < 0) {
                sel = 8;
            }
            HuAudFXPlay(1);
            arrows->work[0] = 3;
        }
        if (prev != sel) {
            frame = sel;
            HmfAnimBankSet(anim, frame);
            prev = sel;
        }
        HuPrcVSleep();
    }
    if (sel >= 0) {
        m = ring->mdl;
        Hu3DModelAttrChange(m, 4, 0);
        Hu3DModelRotSet(m, 0.0f, 180.0f, 0.0f);
        for (rot = 180.0f; rot < 360.0f; rot += 25.714285f) {
            Hu3DModelRotSet(mdl, 0.0f, rot, 0.0f);
            Hu3DModelRotSet(m, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
    } else {
        for (rot = 180.0f; rot >= 0.0f; rot -= 25.714285f) {
            Hu3DModelRotSet(mdl, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
    }
    return sel;
}

extern const char msetup_PointName20Turn[];
extern const char msetup_PointNameHari[];
extern const char msetup_PointNameMugen[];
extern f32 msetup_DialAngle;
extern f32 msetup_DuelTurnRotTbl[];
extern s32 msetup_DuelTurnMesTbl[];

// Choose Lite or Full mode for a duel on the dial.
s16 msetup_DuelTurnSelect(s16 mdl, s16 anim, f32 (*mtx)[4], s16 *btnPrev, s32 start) {
    s32 hooks[2];
    f32 base[2][4][4];
    f32(*m)[4];
    f32 t;
    f32 rot;
    f32 target;
    f32 d;
    f32 s;
    s16 cur;
    s16 prev;

    cur = start;
    hooks[0] = Hu3DModelObjGroupGet(mdl, msetup_PointName20Turn);
    Hu3DMtxCopy(base[0], hooks[0] + 0x58);
    hooks[1] = Hu3DModelObjGroupGet(mdl, msetup_PointNameMugen);
    Hu3DMtxCopy(base[1], hooks[1] + 0x58);
    t = 0.0f;
    rot = msetup_DialAngle;
    target = msetup_DuelTurnRotTbl[(s16)start];
    prev = -1;
    while (TRUE) {
        u32 btn;
        btn = msetup_PadTrigGet(msetup_FirstPad, btnPrev);
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            cur = -1;
            break;
        }
        if (btn & 0x8000) {
            HuAudFXPlay(0x139);
            break;
        }
        if (btn & 0x900) {
            if ((s16)cur != 0) {
                HuAudFXPlay(1);
            }
            cur = 0;
        } else if (btn & 0x600) {
            if ((s16)cur == 0) {
                HuAudFXPlay(1);
            }
            cur = 1;
        }
        if ((s16)prev != (s16)cur) {
            {
                s32 v = msetup_DuelTurnMesTbl[(s16)cur];
                msetup_MesSet(v);
            }
            msetup_DialAngle = target = msetup_DuelTurnRotTbl[(s16)cur];
            if ((s16)prev >= 0) {
                m = (f32(*)[4])(hooks[(s16)prev] + 0x58);
                Hu3DMtxCopy(m, base[(s16)prev]);
                Hu3DMtxScaleApply(m, 1.0f, 1.0f, 1.0f);
            }
            prev = cur;
        }
        if (target != rot) {
            d = target - rot;
            s = fabsf(d);
            if (s > 180.0f) {
                d = -d;
            }
            rot += (d < 0.0f) ? -24.0f : 24.0f;
            if (rot > 360.0f) {
                rot -= 360.0f;
            } else if (rot < 0.0f) {
                rot += 360.0f;
            }
            m = (f32(*)[4])(Hu3DModelObjGroupGet(mdl, msetup_PointNameHari) + 0x58);
            Hu3DMtxCopy(m, mtx);
            Hu3DMtxRotApply(m, 0.0f, 0.0f, rot);
        }
        t += 12.0f;
        if (t >= 180.0f) {
            t -= 180.0f;
        }
        s = sindf(t) * 0.5f + 1.0f;
        m = (f32(*)[4])(hooks[(s16)cur] + 0x58);
        Hu3DMtxCopy(m, base[(s16)cur]);
        Hu3DMtxScaleApply(m, s, s, s);
        HuPrcVSleep();
    }
    m = (f32(*)[4])(hooks[(s16)prev] + 0x58);
    Hu3DMtxCopy(m, base[(s16)prev]);
    Hu3DMtxScaleApply(m, 1.0f, 1.0f, 1.0f);
    return (s16)cur;
}

// Move a model by an offset.
void msetup_ModelPosAdd(s16 index, f32 x, f32 y, f32 z) {
    if (index >= 0 && HmfModelData[index].hmf != NULL) {
        HmfModelData[index].pos.x += x;
        HmfModelData[index].pos.y += y;
        HmfModelData[index].pos.z += z;
    }
}

const char msetup_PointName20Turn[] = "20turn";

const char msetup_PointName35Turn[] = "35turn";

const char msetup_PointName50Turn[] = "50turn";

const char msetup_PointNameQTurn[] = "q_turn";

const char msetup_PointNameHari[] = "hari";

const char msetup_PointNameMugen[] = "mugen";

typedef struct MsetupLength {
    /* 0x00 */ u8 turns;
    /* 0x01 */ u8 pad[3];
    /* 0x04 */ s8 gameLength;
} MsetupLength;

extern MsetupLength msetup_LengthSet;
extern u8 msetup_TurnModeTurnTbl[][2];
extern s16 msetup_CustomTurnTbl[];
extern const char msetup_PointName35Turn[];
extern const char msetup_PointName50Turn[];
extern const char msetup_PointNameQTurn[];
extern const char msetup_PointNameHari[];
extern const char msetup_PointNameMugen[];
extern f32 msetup_DialAngle;
s16 msetup_TurnModeSelect(s16, s16, f32 (*)[4], s16 *, s32);
s16 msetup_TurnCustomSelect(s16, s16, s16 *, s16, MsetupRing *, omObjData *);
s16 msetup_DuelTurnSelect(s16, s16, f32 (*)[4], s16 *, s32);

// Step 5: choose the number of turns.
s16 msetup_TurnSelect(s32 data) {
    MsetupStepData *stepData = (MsetupStepData *)data;
    MsetupRing ring[2];
    Vec pos;
    Vec rot;
    f32 mtx[4][4];
    s16 btnPrev;
    s16 mdl;
    u16 anim;
    omObjData *arrows;
    s32 msg;
    s32 i;
    s16 state;
    s16 sel;
    s16 ret;
    f32 r;
    s16 m0;
    MsetupLength *p;
    s16 m1;
    s16 m2;
    s16 a;
    f32 step;
    Vec *rp;

    stepData->result = 0;
    msetup_MesClear();
    msetup_PanelPairCreate((Array2D *)ring, 2, 0.0f);
    msetup_PanelsDynamicFree((s16(*)[18])ring, 2);
    mdl = ModelRead3(0x140008, 0x2A9);
    m0 = mdl;
    anim = HmfAnimRead(HmfModelData[mdl].hmf, 0x140024, "uramen_CIDX");
    Hu3DModelRemakeStatic(mdl);
    rot.x = rot.y = rot.z = 0.0f;
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    pos = msetup_PanelStartPos;
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelScaleSet(mdl, 0.1f, 0.1f, 0.1f);
    Hu3DMtxCopy(mtx, (f32(*)[4])(Hu3DModelObjGroupGet(mdl, msetup_PointNameHari) + 0x58));
    msg = 0;
    switch (msetup_Type) {
        case 0:
            Hu3DMtxScaleApply((f32(*)[4])(Hu3DModelObjGroupGet(m0, msetup_PointNameMugen) + 0x58), 0.0f, 0.0f, 0.0f);
            msg = 0x1524;
            break;
        case 1:
            Hu3DMtxScaleApply((f32(*)[4])(Hu3DModelObjGroupGet(m0, msetup_PointName35Turn) + 0x58), 0.0f, 0.0f, 0.0f);
            Hu3DMtxScaleApply((f32(*)[4])(Hu3DModelObjGroupGet(m0, msetup_PointName50Turn) + 0x58), 0.0f, 0.0f, 0.0f);
            Hu3DMtxScaleApply((f32(*)[4])(Hu3DModelObjGroupGet(m0, msetup_PointNameQTurn) + 0x58), 0.0f, 0.0f, 0.0f);
            msg = 0x242E;
            break;
    }
    arrows = msetup_ArrowsCreate(0x60, 0xE0, 0x48);
    msetup_MesSet(msg);
    i = 0;
    msetup_MesWait();
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.5f, 1);
    ring[0].pos.z -= 1.5f;
    ring[1].pos.z -= 1.5f;
    m1 = ring[1].mdl;
    Hu3DModelPosSet(m1, ring[1].pos.x, ring[1].pos.y, ring[1].pos.z);
    Hu3DModelAttrChange(m1, 4, 4);
    m0 = ring[0].mdl;
    Hu3DModelPosSet(m0, ring[0].pos.x, ring[0].pos.y, ring[0].pos.z);
    pos.y += 565.0f;
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    rot.y = 180.0f;
    Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
    rp = &ring[0].rot;
    step = 180.0f / 7.0f;
    for (; i < 7; i++) {
        rot.y += step;
        if (rot.y > 360.0f) {
            rot.y -= 360.0f;
        }
        Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
        rp->y += step;
        if (rp->y > 360.0f) {
            rp->y -= 360.0f;
        }
        Hu3DModelRotSet(m0, rp->x, rp->y, rp->z);
        HuPrcVSleep();
    }
    rot.y = 0.0f;
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
    Hu3DModelAttrChange(m0, 4, 4);
    state = 0;
    switch (msetup_Type) {
        case 0:
            state = 0;
            break;
        case 1:
            state = 2;
            break;
    }
    sel = 0;
    msetup_DialAngle = 0;
    msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    do {
        msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        switch (state) {
            case 0:
                sel = msetup_TurnModeSelect(mdl, anim, mtx, &btnPrev, sel);
                if (sel < 0) {
                    stepData->result = -1;
                } else if (sel < 3) {
                    msetup_LengthSet.turns = msetup_TurnModeTurnTbl[sel][0];
                    msetup_LengthSet.gameLength = sel;
                    sel = -1;
                } else {
                    sel = 0;
                    state++;
                }
                break;
            case 1:
                arrows->work[0] = 1;
                arrows->work[1] = 0x24;
                sel = msetup_TurnCustomSelect(mdl, anim, &btnPrev, sel, ring, arrows);
                if (sel < 0) {
                    sel = 3;
                    state--;
                } else {
                    msetup_LengthSet.turns = ((u8 *)msetup_CustomTurnTbl)[sel * 2 + 1];
                    msetup_LengthSet.gameLength = 3;
                    sel = -1;
                }
                arrows->work[0] = 2;
                arrows->work[1] = 0x24;
                break;
            case 2:
                sel = msetup_DuelTurnSelect(mdl, anim, mtx, &btnPrev, sel);
                if (sel < 0) {
                    stepData->result = -1;
                } else if (sel < 2) {
                    msetup_Sel.turns = (sel == 0) ? 0x14 : 0xFF;
                    sel = -1;
                } else {
                    stepData->result = -1;
                    sel = -1;
                }
                break;
        }
        HuPrcVSleep();
    } while (sel >= 0);
    msetup_MesClear();
    m0 = m1 = ring[1].mdl;
    Hu3DModelAttrChange(m1, 4, 0);
    Hu3DModelRotSet(m1, 0.0f, 180.0f, 0.0f);
    for (r = 0.0f; r < 180.0f; r += 180.0f / 7.0f) {
        Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
        Hu3DModelRotSet(ring[0].mdl, 0.0f, r, 0.0f);
        Hu3DModelRotSet(m0, 0.0f, r + 180.0f, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(ring[0].mdl, 4, 0);
    Hu3DModelAttrChange(mdl, 4, 4);
    ring[0].rot.y = 0.0f;
    ring[1].rot.y = 180.0f;
    ring[0].pos.z += 1.5f;
    ring[1].pos.z += 1.5f;
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, 2, 7, 360.0f, 400.0f, 1.5f, 0.1f, 2);
    msetup_ArrowsKill(arrows);
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(ring[i].mdl);
    }
    if (stepData->result >= 0) {
        switch (msetup_Type) {
            case 0:
                for (i = 0; i < 9; i++) {
                    if (msetup_LengthSet.turns == msetup_CustomTurnTbl[i]) {
                        break;
                    }
                }
                if (i >= 9) {
                    i = 0;
                }
                break;
            case 1:
                i = 2;
                if (msetup_LengthSet.turns == 0xFF) {
                    i = 9;
                }
                break;
        }
        a = anim;
        HmfAnimBankSet(a, i);
        msetup_SummarySet((Process *)msetup_SummaryProcess, 1, mdl, a);
    } else {
        if ((s16)anim >= 0) {
            HmfAnimKill2(anim);
        }
        Hu3DModelKill(mdl);
    }
    return 0;
}

extern f32 msetup_HumanNumTbl[];
extern s32 msetup_DuelPlayerNumMesTbl[];
extern s32 msetup_DuelNumSprTbl[];
extern const char msetup_PanelTexName[];
extern MsetupRingGoal msetup_DuelNumGoalTbl;
extern MsetupRingGoal msetup_DuelNumEndGoalTbl;
void HmfAnimSpeedSet(s16, f32);

// Step 9: one or two players for a duel.
s16 msetup_DuelPlayerNumSelect(s32 data) {
    MsetupStepData *stepData = (MsetupStepData *)data;
    MsetupRing ring[2];
    s16 btnPrev;
    s32 n;
    s32 fixed;
    s16 cnt;
    s16 m;
    s16 sel;
    s32 idx;
    s16 old;
    s16 redraw;
    s32 i;
    s16 mdl;
    s32 btn;
    omObjData *arrows;
    f32 s;
    f32 s2;
    f32 r;

    cnt = msetup_Sel.padNum;
    arrows = NULL;
    if (stepData->result < 0) {
        i = msetup_Sel.humanNum;
        for (sel = 0; sel < 2; sel++) {
            if (i == msetup_HumanNumTbl[sel]) {
                break;
            }
        }
        if (sel >= 2) {
            sel = 0;
        }
        stepData->result = sel;
    } else {
        if (stepData->result >= 2) {
            stepData->result = 0;
        }
        sel = stepData->result;
    }
    n = cnt;
    if (n < msetup_HumanNumTbl[sel]) {
        for (sel = 0; sel < 2; sel++) {
            if (n == msetup_HumanNumTbl[sel]) {
                break;
            }
        }
        if (sel >= 2) {
            sel = 0;
        }
        stepData->result = sel;
    }
    msetup_MesClear();
    if (cnt >= 2) {
        r = 90.0f;
    } else {
        r = 0.0f;
    }
    msetup_PanelsCreate(ring, 2, r, 0);
    for (i = 0; i < 2; i++) {
        mdl = ring[i].mdl;
        ring[i].anim = HmfAnimRead(HmfModelData[mdl].hmf, msetup_DuelNumSprTbl[i], msetup_PanelTexName);
        Hu3DModelRemakeStatic(mdl);
        HmfAnimSpeedSet(ring[i].anim, 0.75f);
    }
    msetup_PanelsDynamicFree((s16(*)[18])ring, 2);
    if (cnt >= 2) {
        arrows = msetup_ArrowsCreate(0x40, 0x100, 0x48);
    }
    msetup_MesSet(0x2403);
    msetup_MesWait();
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    if (cnt >= 2) {
        arrows->work[0] = 1;
        arrows->work[1] = 0x24;
        msetup_PanelsMove(ring, &msetup_DuelNumGoalTbl, 2, 7, NULL, 0, 0.0f, 1.0f);
        s = 1.0f;
        for (i = 4; i != 0; i--) {
            s += 0.1f;
            Hu3DModelScaleSet(ring[sel].mdl, s, s, s);
            HuPrcVSleep();
        }
    } else {
        Hu3DModelAttrChange(ring[1].mdl, 4, 4);
        r = ring[0].rot.y;
        s2 = 180.0f / 7.0f;
        m = ring[0].mdl;
        for (i = 0; i < 7; i++) {
            r += s2;
            if (r > 360.0f) {
                r -= 360.0f;
            }
            Hu3DModelRotSet(m, 0.0f, r, 0.0f);
            HuPrcVSleep();
        }
        ring[0].rot.y = r;
    }
    old = sel;
    redraw = 1;
    msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    fixed = cnt < 2;
    while (1) {
        if (redraw) {
            redraw = 0;
            idx = sel * 4;
            msetup_MesSet(*(s32 *)((u8 *)msetup_DuelPlayerNumMesTbl + idx));
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            stepData->result = sel;
            break;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            msetup_MesSet(0x2401);
            if (msetup_MesWait() == 0) {
                stepData->result = -1;
                break;
            }
            redraw = 1;
            msetup_MesSet(0x2403);
            msetup_MesWait();
            btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        }
        if (!fixed) {
            if (btn & 0x900) {
                sel++;
                if (sel >= 2) {
                    sel = 0;
                }
                arrows->work[0] = 4;
            } else if (btn & 0x600) {
                sel--;
                if (sel < 0) {
                    sel = 1;
                }
                arrows->work[0] = 3;
            }
        }
        if (old != sel) {
            HuAudFXPlay(1);
            s = 1.0f;
            s2 = 1.4f;
            for (i = 4; i != 0; i--) {
                s += 0.1f;
                s2 += -0.1f;
                Hu3DModelScaleSet(ring[sel].mdl, s, s, s);
                Hu3DModelScaleSet(ring[old].mdl, s2, s2, s2);
                HuPrcVSleep();
            }
            old = sel;
            redraw = 1;
        }
        HuPrcVSleep();
    }
    if (stepData->result >= 0) {
        i = msetup_HumanNumTbl[stepData->result];
        msetup_Sel.humanNum = i;
        msetup_Sel.comNum = 2 - i;
        for (i = 0; i < msetup_Sel.humanNum; i++) {
            RepeatVibrator(msetup_Sel.pad[i], 10, 0, 10);
        }
    }
    if (cnt >= 2) {
        arrows->work[0] = 2;
        arrows->work[1] = 0x11;
        msetup_PanelsMove(ring, &msetup_DuelNumEndGoalTbl, 2, 7, NULL, 0, 0.0f, 1.0f);
    } else {
        r = ring[0].rot.y;
        s2 = 180.0f / 7.0f;
        m = ring[0].mdl;
        for (i = 0; i < 7; i++) {
            r += s2;
            if (r > 360.0f) {
                r -= 360.0f;
            }
            Hu3DModelRotSet(m, 0.0f, r, 0.0f);
            HuPrcVSleep();
        }
        ring[0].rot.y = r;
        Hu3DModelAttrChange(ring[1].mdl, 4, 0);
    }
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 2);
    if (cnt >= 2) {
        msetup_ArrowsKill(arrows);
    }
    for (i = 0; i < 2; i++) {
        HmfAnimKill2(ring[i].anim);
        Hu3DModelKill(ring[i].mdl);
    }
    return 0;
}

void HmfAnimFlagSet(s16, s32, s32);
u16 HmfAnimRead(void *, s32, char *);
extern s16 msetup_DuelLevelTbl[];

// Step 10: each duel player's starting level, 1 to 5.
s16 msetup_DuelLevelSelect(s32 data) {
    MsetupStepData *stepData = (MsetupStepData *)data;
    MsetupRing ring[2];
    s16 btnPrev;
    s16 mdl;
    u16 anim;
    s16 last;
    s16 a;
    s16 sel;
    s16 pl;
    s16 old;
    s32 dir;
    s32 i;
    s32 btn;
    f32 r;
    f32 step;
    omObjData *arrows;

    stepData->result = 0;
    for (sel = 0; sel < 5; sel++) {
        if ((s16)msetup_Sel.handicap[0] == msetup_DuelLevelTbl[sel]) {
            break;
        }
    }
    if (sel >= 5) {
        sel = 0;
    }
    pl = 0;
    msetup_MesClear();
    msetup_PanelPairCreate((Array2D *)ring, 2, 0.0f);
    msetup_PanelsDynamicFree((s16(*)[18])ring, 2);
    mdl = ModelRead3(0x14000A, 0x2A9);
    anim = HmfAnimRead(HmfModelData[mdl].hmf, 0x140034, "sitagocoro_DEF");
    Hu3DModelRemakeStatic(mdl);
    Hu3DModelDynamicFree(mdl);
    a = anim;
    HmfAnimFlagSet(a, 1, 1);
    HmfAnimBankSet(a, sel);
    Hu3DModelAttrChange(mdl, 4, 4);
    arrows = msetup_ArrowsCreate(0x60, 0xE0, 0x48);
    HuAudFXPlay(0x2D9);
    msetup_PanelsSpin(ring, 2, 0xF, 720.0f, 565.0f, 0.1f, 1.0f, 1);
    arrows->work[0] = 1;
    arrows->work[1] = 0x24;
    Hu3DModelAttrChange(ring[1].mdl, 4, 4);
    Hu3DModelPosSet(mdl, msetup_PanelStartPos.x, msetup_PanelStartPos.y + 565.0f, msetup_PanelStartPos.z + 0.5f);
    Hu3DModelRotSet(mdl, 0.0f, 180.0f, 0.0f);
    Hu3DModelAttrChange(mdl, 4, 0);
    for (r = 0.0f; r < 180.0f; r += 180.0f / 7.0f) {
        Hu3DModelRotSet(ring[0].mdl, 0.0f, r, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, r + 180.0f, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(ring[0].mdl, 0.0f, 180.0f, 0.0f);
    old = sel;
    last = -1;
    msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
    while (1) {
        if (last != pl) {
            msetup_MesInsert(msetup_Sel.chr[pl] + 0x1C00, 0);
            msetup_MesSet(0x2413);
            last = pl;
        }
        btn = msetup_PadTrigGet(msetup_FirstPad, &btnPrev);
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            msetup_Sel.handicap[pl] = msetup_DuelLevelTbl[sel];
            msetup_PlayerCmdTbl[pl].cmd = 0xD;
            pl++;
            if (pl >= 2) {
                stepData->result = 0;
                break;
            }
            i = msetup_Sel.handicap[pl];
            for (sel = 0; sel < 5; sel++) {
                if (i == msetup_DuelLevelTbl[sel]) {
                    break;
                }
            }
            if (sel >= 5) {
                sel = 0;
            }
        } else if (btn & 0x4000) {
            HuAudFXPlay(4);
            pl--;
            if (pl < 0) {
                stepData->result = -1;
                break;
            }
            msetup_PlayerCmdTbl[pl].cmd = 0xE;
            i = msetup_Sel.handicap[pl];
            for (sel = 0; sel < 5; sel++) {
                if (i == msetup_DuelLevelTbl[sel]) {
                    break;
                }
            }
            if (sel >= 5) {
                sel = 0;
            }
        }
        i = 0;
        if (btn & 0x900) {
            sel++;
            if (sel >= 5) {
                sel = 0;
            }
            arrows->work[0] = 4;
        } else if (btn & 0x600) {
            sel--;
            if (sel < 0) {
                sel = 4;
            }
            arrows->work[0] = 3;
            i = 1;
        }
        if (old != sel) {
            HuAudFXPlay(1);
            dir = i;
            step = 45.0f;
            i = 4;
            if (dir) {
                step = -45.0f;
            }
            r = 0.0f;
            do {
                r += step;
                if (r < 0.0f) {
                    r += 360.0f;
                }
                Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
                Hu3DModelRotSet(ring[0].mdl, 0.0f, r + 180.0f, 0.0f);
                HuPrcVSleep();
            } while (--i != 0);
            HmfAnimBankSet((s16)anim, sel);
            i = 4;
            r = 180.0f;
            do {
                r += step;
                if (r >= 360.0f) {
                    r -= 360.0f;
                }
                Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
                Hu3DModelRotSet(ring[0].mdl, 0.0f, r + 180.0f, 0.0f);
                HuPrcVSleep();
            } while (--i != 0);
            old = sel;
        }
        HuPrcVSleep();
    }
    arrows->work[0] = 2;
    arrows->work[1] = 0x11;
    for (r = 0.0f; r < 180.0f; r += 180.0f / 7.0f) {
        Hu3DModelRotSet(mdl, 0.0f, r, 0.0f);
        Hu3DModelRotSet(ring[0].mdl, 0.0f, r + 180.0f, 0.0f);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(ring[1].mdl, 4, 0);
    Hu3DModelRotSet(ring[1].mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(mdl, 4, 4);
    HuAudFXPlay(0x2DA);
    msetup_PanelsSpin(ring, 2, 7, 360.0f, 400.0f, 1.0f, 0.1f, 2);
    msetup_ArrowsKill(arrows);
    if ((s16)anim >= 0) {
        HmfAnimKill2(anim);
    }
    if (mdl >= 0) {
        Hu3DModelKill(mdl);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(ring[i].mdl);
    }
    return 0;
}

// Step 0: does nothing.
s32 msetup_StepNone(void) {
    return 0;
}

extern MsCurItem msetup_ItemTbl[];
extern s16 (*msetup_StepTbl[])(s16 *);

// Run the step whose number is written to the step work, then write back its return value.
void msetup_StepProc(void) {
    s16 *w;
    s16 i;

    w = HuPrcCurrentGet()->user_data;
    for (i = 0; i < 4; i++) {
        msetup_ItemTbl[i].spr = -1;
        msetup_ItemTbl[i].on = -1;
        msetup_ItemTbl[i].off = -1;
        msetup_ItemTbl[i].state = -1;
    }
    msetup_SparkleCreate();
    i = 0;
    while (TRUE) {
        if (i != *w) {
            i = (u16)*w < 14 ? *w : 0;
        }
        *w = msetup_StepTbl[i](w);
        HuPrcVSleep();
    }
}
