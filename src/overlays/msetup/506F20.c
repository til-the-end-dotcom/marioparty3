#include "common.h"
#include "msetup.h"

typedef struct MsPlayerWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ s16 player;
    /* 0x12 */ s16 cmd;
} MsPlayerWork;

extern u8 HuTexAnimCharSlot[][3];
extern u8 HuCharTexAnimTbl[][3];
extern s16 msetup_ShadowModel;
extern s32 msetup_CharModelTbl[];
extern u8 msetup_CharTexAnimFlagTbl[];
extern s32 msetup_CharMotionTbl[];
extern s32 msetup_CharStoryMotionTbl[];
extern s32 msetup_CharMotion2Tbl[];
extern s32 msetup_CpuLevelSprTbl[];
extern s32 msetup_HandicapSprTbl[];
extern s32 msetup_DuelLevelSprTbl[];
extern u8 msetup_IconAlphaTbl[];
extern u16 msetup_StoryMotionTypeBits;
extern u8 msetup_Chrs[];
extern u8 msetup_CpuLevels[];
extern u8 msetup_Handicaps[];
s16 MotionModelRead(s32);
void Hu3DCam3DToViewport(s32, Vec *, f32 *);
void msetup_SwirlEmit(s16, f32, f32, f32);
s16 msetup_SwirlCreate(s32, s32);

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
void msetup_PanelPairCreate(Array2D *, s32, s32);
void msetup_PanelsDynamicFree(Array2D *, s32);
void msetup_PanelsSpin(Array2D *, s32, s32, f32, f32, f32, f32, s32);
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
typedef struct MsetupStepData {
    char step[0x04];
    s16 result;
} MsetupStepData;

s32 _CheckFlag(s32);            /* extern */
s16 HuSprResRead(void *); /* extern */

s32 msetup_BoardSelect(MsetupStepData *stepData);

void msetup_PlayersCreate(s16, s16);

void msetup_PlayersRemove(s16, s16);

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

extern TextWindow *HuWinData;

extern s8 HuPadStkX[];

void msetup_SparkleEmitterSet(omObjData *obj, s16 index, s16 value, f32 x, f32 y, f32 z);
extern omObjData *msetup_SparkleObj;

// Fly Tumble and the shadow in a spiral down to their place, with sparkles.
void msetup_TumbleSpiralMove(s16 m0, s16 m3) {
    f32 ang;
    f32 t;
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 r;
    s32 i;
    f32 dAng;
    f32 dY;
    f32 dT;

    ang = 330.0f;
    dAng = -4.0f;
    t = 0.0f;
    dT = 5.625f;
    y = 260.0f;
    dY = -18.571428f;
    x = -86.0f;
    z = 617.0f;
    for (i = 0; i < 15; i++) {
        Hu3DModelPosSet(m0, x, y, z);
        Hu3DModelPosSet(m3, x, 0.0f, z);
        r = y + 100.0f;
        msetup_SparkleEmitterSet(msetup_SparkleObj, 0, 100, x, r, z);
        msetup_SparkleEmitterSet(msetup_SparkleObj, 1, 100, x, r, z);
        r = (1.0 - y * 0.009) * 0.6;
        if (r < 0.0f) {
            r = 0.0f;
        }
        Hu3DModelScaleSet(m3, r, 1.0f, r);
        ang += dAng;
        y += dY;
        t += dT;
        r = 500.0f - sindf(t) * 500.0f;
        x = r * sindf(ang) + 194.0f;
        z = r * cosdf(ang) + 197.0f;
        HuPrcVSleep();
    }
    Hu3DModelPosSet(m0, 194.0f, 0.0f, 197.0f);
    Hu3DModelPosSet(m3, 194.0f, 0.0f, 197.0f);
}

typedef struct MsetupAnimSlot {
    /* 0x00 */ s16 link;
    /* 0x02 */ s16 anim;
    /* 0x04 */ s16 motion;
} MsetupAnimSlot;

typedef struct MsetupMdlSlot {
    /* 0x00 */ s16 mdl;
    /* 0x02 */ s16 attr;
} MsetupMdlSlot;

s16 msetup_SparkleCountSet(omObjData *obj, s16 value);
void msetup_TumbleSpiralMove(s16, s16);
void msetup_FaceMotionSet(s16 model, s16 *index, s16 motion);

// Tumble's entrance.
void msetup_TumbleEnter(MsetupMdlSlot *slots, MsetupAnimSlot *anim, s16 *motion) {
    u16 m0;
    u16 m3;

    m0 = slots[0].mdl;
    m3 = slots[3].mdl;
    msetup_SparkleObj->work[0] = 1;
    msetup_SparkleObj->work[1] = 1;
    msetup_SparkleCountSet(msetup_SparkleObj, 2);
    Hu3DModelAttrChange(m0, 4, 0);
    Hu3DModelAttrChange(m3, 4, 0);
    msetup_TumbleSpiralMove(m0, m3);
    msetup_SparkleObj->work[0] = 0;
    HuAudFXPlay(0x135);
    Hu3DMotionAttrChange(m0, 2, 0);
    while (HmfModelData[(s16)m0].motionTime < 40.0) {
        HuPrcVSleep();
    }
    Hu3DMotionCopy(m0, slots[2].mdl);
    while (HmfModelData[(s16)m0].motionTime < 45.0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2A8);
    msetup_FaceMotionSet(m0, &anim->link, *motion);
    while (HmfModelData[(s16)m0].motionTime < 80.0) {
        HuPrcVSleep();
    }
    Hu3DMotionSet(m0, slots[0].attr);
    Hu3DMotionAttrChange(m0, 2, 2);
}

extern s32 msetup_TumbleModelTbl[];
void msetup_ModelsCreateTo(void *, MsetupMdlSlot *, s32);
void msetup_TumbleEnter(MsetupMdlSlot *, MsetupAnimSlot *, s16 *);
void msetup_MesWinProc(void);
void Hu3DMotionSet(s16, s16);
s16 msetup_FaceAnimSet(s16 model, MsetupAnimSlot *slot, s32 dataNum, char *name);

// Create Tumble and carry out the commands written to the process's work value.
void msetup_TumbleProc(void) {
    s16 *state;
    MsetupMdlSlot slots[4];
    MsetupAnimSlot anim;
    s16 motion;
    s16 cur;
    s16 m3;
    u16 m0;
    state = HuPrcCurrentGet()->user_data;
    omAddPrcObj(msetup_MesWinProc, 0x3F00, 0x800, 0);
    msetup_ModelsCreateTo(msetup_TumbleModelTbl, slots, 4);
    m0 = slots[0].mdl;
    m3 = slots[3].mdl;
    Hu3DModelScaleSet(m3, 0.6f, 1.0f, 0.6f);
    Hu3DMotionSet(m0, slots[1].attr);
    Hu3DMotionAttrChange(m0, 2, 2);
    anim.link = -1;
    motion = msetup_FaceAnimSet(m0, &anim, 0xA007E, "c204n_0_DEF");
    msetup_FaceMotionSet(m0, &anim.link, -1);
    cur = 0;
    while (1) {
        if (cur != (*state)) {
            cur = *state;
        }
        switch (cur) {
            case 0:
                break;

            case 1:
                msetup_TumbleEnter(slots, &anim, &motion);
                *state = 0;
                break;

            case 2:
                Hu3DModelAttrChange(m0, 4, 4);
                Hu3DModelAttrChange(m3, 4, 4);
                *state = 0;
                break;
        }

        HuPrcVSleep();
    }
}

// Replace a model's face animation and return its motion number.
s16 msetup_FaceAnimSet(s16 model, MsetupAnimSlot *slot, s32 dataNum, char *name) {
    void *data;
    s32 anim;
    s16 motion;
    s16 idx;

    if (slot->link >= 0) {
        HmfAnimKill(slot->link);
        HmfAnimKill(slot->anim);
    }
    data = DataRead(dataNum);
    anim = HmfAnimCreate(HmfModelData[model].hmf, data, 0, name);
    slot->anim = anim;
    idx = anim;
    HmfAnimFlagSet(idx, 1, 1);
    DataClose(data);
    motion = HmfAnimTbl[idx].unk_00;
    slot->motion = motion;
    slot->link = HmfAnimLink(HmfModelData[model].hmf, anim, 0, name);
    Hu3DModelRemakeStatic(model);
    return motion;
}

// Set the face animation's motion, or hide the animation when motion is -1.
void msetup_FaceMotionSet(s16 model, s16 *index, s16 motion) {
    MotionLinkWork *work;

    if (*index >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[*index];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

// Read an animation from the file system.
s16 msetup_AnimDataLoad(s32 dirAndFile) {
    void *data = DataRead(dirAndFile);
    s16 result = HuAnimDataRead(data);

    DataClose(data);
    return result;
}

extern s16 msetup_MesWinTbl[2];
extern s16 msetup_MesWinType;
void HuWinStyledTPLvlSet(s16, s32);

// Create the message windows and switch between them as msetup_MesWinType changes.
void msetup_MesWinProc(void) {
    s16 win;
    s16 prev;

    win = HuWinStyledCreate(0xFA, 0xCC, 8);
    HuWinPadMaskSet(win, 1 << msetup_FirstPad);
    HuWinStyledTPLvlSet(win, 0xE0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    msetup_MesWin = msetup_MesWinTbl[0] = win;
    win = HuWinStyledCreate(0xFA, 0xCC, 0x12);
    HuWinPadMaskSet(win, 1 << msetup_FirstPad);
    HuWinStyledTPLvlSet(win, 0xE0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    msetup_MesWinTbl[1] = win;
    msetup_MesWinType = 0;
    prev = 0;
loop: {
    if (prev != msetup_MesWinType) {
        switch (msetup_MesWinType) {
            case 0:
                HuWinStyledClose(msetup_MesWin, 1);
                break;
            case 1:
                win = msetup_MesWin;
                msetup_MesWin = msetup_MesWinTbl[0];
                goto show;
            case 2:
                win = msetup_MesWin;
                msetup_MesWin = msetup_MesWinTbl[1];
            show:
                if (prev != 0) {
                    HuWinStyledClose(win, 1);
                }
                HuWinMesClear(msetup_MesWin);
                HuWinStyledOpen(msetup_MesWin, 1);
                break;
        }
        prev = msetup_MesWinType;
    }
    HuPrcVSleep();
}
    goto loop;
}

// Show a message in the current window.
void msetup_MesSet(s32 mesId) {
    HuWinMesSet(msetup_MesWin, mesId, -1, -1);
}

// Wait for the message and return the choice.
s32 msetup_MesWait(void) {
    while (HuWinStatGet(msetup_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[msetup_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(msetup_MesWin, 0, 0);
    }
    return 0;
}

// Like msetup_MesWait, passing 1 as the second argument of HuWinChoiceWait.
s32 msetup_MesWaitChoice1(void) {
    while (HuWinStatGet(msetup_MesWin) != 0) {
        HuPrcVSleep();
    }
    if (HuWinData[msetup_MesWin].choiceNum != 0) {
        return HuWinChoiceWait(msetup_MesWin, 1, 0);
    }
    return 0;
}

// Set the text inserted into messages.
void msetup_MesInsert(u32 mesId, s8 slot) {
    HuWinInsertMesSet(msetup_MesWin, mesId, slot);
}

// Clear the message window.
void msetup_MesClear(void) {
    HuWinMesClear(msetup_MesWin);
}

// Wait while the masked, inverted window attributes equal value.
void msetup_MesAttrWait(s32 mask, s32 value) {
    while ((~HuWinAttrGet(msetup_MesWin) & mask) == value) {
        HuPrcVSleep();
    }
}

// Call HuWinAttrChange on the current window.
void msetup_MesAttrChange(s32 set, s32 reset) {
    HuWinAttrChange(msetup_MesWin, set, reset);
}

// Read the button value of the current window.
s16 msetup_MesKeyGet(void) {
    return HuWinData[msetup_MesWin].btn;
}

typedef struct MsetupPlayer {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ s16 player;
    /* 0x12 */ s16 cmd;
} MsetupPlayer; // sizeof 0x14
extern MsetupPlayer msetup_Players[];
extern Vec msetup_CharPosTbl[];
extern Vec msetup_DuelCharPosTbl[];
extern f32 msetup_CharRotTbl[];
extern f32 msetup_DuelCharRotTbl[];
extern s16 msetup_CharDelayTbl[];
extern Process *msetup_PlayerProcTbl[];
void msetup_PlayerProc(void);

// Start a process for each character standing on the lift, from start up to end.
void msetup_PlayersCreate(s16 start, s16 end) {
    Vec *pos;
    f32 *rot;
    s32 i;
    s16 wait;
    Vec *v;
    Process *proc;

    if (end != 2) {
        pos = msetup_CharPosTbl;
        rot = msetup_CharRotTbl;
    } else {
        pos = msetup_DuelCharPosTbl;
        rot = msetup_DuelCharRotTbl;
    }
    wait = msetup_CharDelayTbl[msetup_Type];
    for (i = start; i < end; i++) {
        msetup_Players[i].cmd = 0;
        msetup_Players[i].player = i;
        msetup_Players[i].pos = pos[i];
        v = &msetup_Players[i].pos;
        msetup_Players[i].rotY = rot[i];
        proc = omAddPrcObj(msetup_PlayerProc, 0x4000, 0xC00, 0);
        msetup_PlayerProcTbl[i] = proc;
        proc->user_data = v;
        if (wait != 0) {
            HuPrcSleep(wait);
        }
    }
}

// Start the characters from 0 up to num.
void msetup_PlayersCreateAll(s16 num) {
    msetup_PlayersCreate(0, num);
}

// Remove the characters from start up to end.
void msetup_PlayersRemove(s16 start, s16 end) {
    s32 i;
    s32 last;

    last = end - 1;
    for (i = start; i < end; i++) {
        msetup_Players[i].cmd = 0xC;
    }
    while (msetup_Players[last].cmd != 0) {
        HuPrcVSleep();
    }
    for (i = start; i < end; i++) {
        msetup_Players[i].cmd = 2;
    }
    while (msetup_Players[last].cmd != 0) {
        HuPrcVSleep();
    }
    for (i = 30; i != 0; i--) {
        HuPrcVSleep();
    }
    for (i = start; i < end; i++) {
        msetup_Players[i].cmd = 0x12;
    }
    HuPrcVSleep();
    while (msetup_Players[last].cmd != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    for (i = start; i < end; i++) {
        omDelPrcObj(msetup_PlayerProcTbl[i]);
        msetup_PlayerProcTbl[i] = NULL;
    }
    HuPrcVSleep();
    HuPrcVSleep();
}

// Remove the characters from 0 up to num.
void msetup_PlayersRemoveAll(s16 num) {
    msetup_PlayersRemove(0, num);
}

// Return a character's command and, if value is not negative, replace it.
s16 msetup_PlayerCmdSet(s16 index, s16 value) {
    s16 old = msetup_PlayerCmdTbl[index].cmd;

    if (value >= 0) {
        msetup_PlayerCmdTbl[index].cmd = value;
    }
    return old;
}

// One character on the lift: its model, icons and motions, driven by the command in its work.
void msetup_PlayerProc(void) {
    s16 ofs[2];
    f32 scr[2];
    s16 spr[4];
    s16 espr[4];
    s16 alpha[4];
    s16 speed[4];
    s16 target[4];
    s16 flag[4];
    s16 motion[4];
    s16 model;
    s16 no;
    s16 link;
    s16 sprite;
    s16 chr;
    s16 useAlt;
    s16 playing;
    MsPlayerWork *w;
    Vec *pos;
    HmfModel *m;
    s16 cmd;
    s32 file;
    s32 id;
    s32 i;
    f32 scale;
    f32 step;

    w = HuPrcCurrentGet()->user_data;
    for (i = 0; i < 4; i++) {
        espr[i] = -1;
        spr[i] = -1;
        speed[i] = 0;
        target[i] = 0;
        alpha[i] = 0;
        flag[i] = 0;
    }
    motion[0] = -1;
    motion[1] = -1;
    chr = msetup_Chrs[w->player];
    model = ModelRead3(msetup_CharModelTbl[chr], 0x2A9);
    no = model;
    Hu3DMotionAttrChange(no, 2, 2);
    Hu3DModelAttrChange(no, 4, 4);
    pos = &w->pos;
    Hu3DModelPosSet(no, w->pos.x, w->pos.y, w->pos.z);
    Hu3DModelRotSet(no, 0.0f, w->rotY, 0.0f);
    motion[3] = HmfModelData[no].motionNo;
    HuPrcVSleep();
    if (msetup_CharTexAnimFlagTbl[chr]) {
        HuCharTexAnimLoad(no, 1, chr, HuCharDataIdGet(chr, 0xA4));
    } else {
        HuCharTexAnimLoad(no, 0, chr, HuCharDataIdGet(chr, 0xA3));
    }
    Hu3DModelDynamicFree(no);
    HuPrcVSleep();
    if (msetup_ShadowModel < 0) {
        no = msetup_ShadowModel = ModelRead3(9, 0x299);
    } else {
        no = Hu3DModelLink(msetup_ShadowModel);
    }
    link = no;
    Hu3DModelAttrChange(no, 4, 4);
    Hu3DModelPosSet(no, pos->x, 0.0f, pos->z);
    HuPrcVSleep();
    useAlt = 0;
    if ((msetup_StoryMotionTypeBits >> msetup_Type) & 1) {
        useAlt = 1;
        id = msetup_CharStoryMotionTbl[chr];
    } else {
        id = msetup_CharMotionTbl[chr];
    }
    cmd = 0;
    motion[0] = MotionModelRead(id);
    HuPrcVSleep();
    motion[1] = MotionModelRead(msetup_CharMotion2Tbl[chr]);
    HuPrcVSleep();
    sprite = msetup_SwirlCreate(0x110012, 0x289);
    scale = 0.0f;
    step = 0.0f;
    playing = 0;
    do {
        HuPrcVSleep();
        if (cmd != w->cmd) {
            cmd = w->cmd;
        }
        switch (cmd) {
            case 1:
                for (i = 15; i != 0; i--) {
                    msetup_SwirlEmit(sprite, pos->x, pos->y + 50.0f, pos->z);
                    HuPrcVSleep();
                }
                w->cmd = 3;
                break;
            case 3:
                Hu3DModelAttrChange(model, 4, 0);
                Hu3DModelAttrChange(link, 4, 0);
                if (motion[0] >= 0 && (!useAlt || w->player != 0)) {
                    Hu3DMotionCopy(model, motion[0]);
                    playing = 1;
                }
                scale = 0.0f;
                step = 1.0f / 15;
                for (i = 15; i != 0; i--) {
                    scale += step;
                    Hu3DModelScaleSet(model, scale, 1.0f, scale);
                    Hu3DModelScaleSet(link, scale, 1.0f, scale);
                    HuPrcVSleep();
                }
                w->cmd = 0;
                break;
            case 2:
                scale = 1.0f;
                step = 1.0f / 7;
                w->cmd = 4;
                break;
            case 4:
                scale -= step;
                if (scale <= 0.0f) {
                    scale = 0.0f;
                    Hu3DModelAttrChange(model, 4, 4);
                    Hu3DModelAttrChange(link, 4, 4);
                    w->cmd = 0;
                }
                Hu3DModelScaleSet(model, scale, 1.0f, scale);
                Hu3DModelScaleSet(link, scale, 1.0f, scale);
                msetup_SwirlEmit(sprite, pos->x, pos->y + 50.0f, pos->z);
                break;
            case 11:
                for (i = 0; i < 4; i++) {
                    if (espr[i] >= 0) {
                        espDispOn(espr[i]);
                        target[i] = msetup_IconAlphaTbl[i];
                        speed[i] = (u8)(msetup_IconAlphaTbl[i] / 5);
                    }
                }
                w->cmd = 0;
                break;
            case 12:
                for (i = 0; i < 4; i++) {
                    target[i] = 0;
                    speed[i] = -alpha[i] / 5;
                }
                w->cmd = 0;
                break;
            case 13:
                i = msetup_Handicaps[w->player];
                if ((s16)(i - 1) >= 0) {
                    file = msetup_DuelLevelSprTbl[(s16)(i - 1)];
                    no = 2;
                    ofs[0] = 28;
                    ofs[1] = -48;
                    goto show;
                }
                break;
            case 15:
                flag[2] = 1;
            case 14:
                no = 2;
                goto hide;
            case 5:
                file = msetup_CpuLevelSprTbl[msetup_CpuLevels[w->player]];
                no = 0;
                ofs[0] = 8;
                ofs[1] = -6;
                goto show;
            case 7:
                flag[0] = 1;
            case 6:
                no = 0;
                goto hide;
            case 8:
                file = msetup_HandicapSprTbl[msetup_Handicaps[w->player]];
                no = 1;
                ofs[0] = 16;
                ofs[1] = -30;
            show:
                if (espr[no] >= 0) {
                    espKill(espr[no]);
                }
                if (spr[no] >= 0) {
                    HuSprKill(spr[no]);
                }
                flag[no] = 0;
                spr[no] = espFileLoad(file);
                espr[no] = InitEspriteSlot(spr[no], 0, 1);
                espPriSet(espr[no], 1);
                Hu3DCam3DToViewport(0, pos, scr);
                espPosSet(espr[no], ofs[0] + scr[0], ofs[1] + scr[1]);
                espTPLvlSet(espr[no], 0);
                espDispOn(espr[no]);
                target[no] = msetup_IconAlphaTbl[no];
                speed[no] = (u8)(msetup_IconAlphaTbl[no] / 7);
                w->cmd = 0;
                break;
            case 10:
                flag[1] = 1;
            case 9:
                no = 1;
            hide:
                target[no] = 0;
                speed[no] = -alpha[no] / 7;
                w->cmd = 0;
                if (alpha[no] == 0 && flag[no] != 0) {
                    flag[no] = 0;
                    if (espr[no] >= 0) {
                        espKill(espr[no]);
                        espr[no] = -1;
                    }
                    if (spr[no] >= 0) {
                        HuSprKill(spr[no]);
                        spr[no] = -1;
                    }
                }
                break;
            case 16:
                if (motion[1] >= 0) {
                    Hu3DMotionCopy(model, motion[1]);
                }
                w->cmd = 0;
                break;
            case 17:
                if (motion[0] >= 0) {
                    Hu3DMotionShiftSet(model, HmfModelData[motion[0]].motionNo, 0, 6, 0);
                }
                w->cmd = 0;
                playing = 1;
                break;
            case 18:
                cmd = -1;
                break;
            case 0:
                break;
        }
        if (playing) {
            if (Hu3DMotionData[HmfModelData[model].motionNo].unk02 <= HmfModelData[model].motionTime) {
                Hu3DMotionShiftSet(model, motion[3], 0, 30, 2);
                playing = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (espr[i] >= 0 && speed[i] != 0) {
                alpha[i] += speed[i];
                if (speed[i] < 0) {
                    if (alpha[i] <= target[i]) {
                        alpha[i] = target[i];
                        speed[i] = 0;
                    }
                } else {
                    if (alpha[i] >= target[i]) {
                        alpha[i] = target[i];
                        speed[i] = 0;
                    }
                }
                espTPLvlSet(espr[i], alpha[i]);
                if (alpha[i] == 0) {
                    espDispOff(espr[i]);
                    if (flag[i]) {
                        flag[i] = 0;
                        if (espr[i] >= 0) {
                            espKill(espr[i]);
                            espr[i] = -1;
                        }
                        if (spr[i] >= 0) {
                            HuSprKill(spr[i]);
                            spr[i] = -1;
                        }
                    }
                }
            }
        }
    } while (cmd >= 0);
    for (i = 0; i < 4; i++) {
        if (espr[i] >= 0) {
            espKill(espr[i]);
        }
        if (spr[i] >= 0) {
            HuSprKill(spr[i]);
        }
    }
    if (HuTexAnimCharSlot[chr][1] != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[chr][1]);
        HmfAnimKill(HuCharTexAnimTbl[chr][1]);
        HuTexAnimCharSlot[chr][1] = 0xFF;
    }
    Hu3DModelKill(model);
    Hu3DModelKill(link);
    if (msetup_ShadowModel == link) {
        msetup_ShadowModel = -1;
    }
    for (i = 0; i < 2; i++) {
        if (motion[i] >= 0) {
            Hu3DModelKill(motion[i]);
        }
    }
    Hu3DModelKill(sprite);
    w->cmd = 0;
    while (1) {
        HuPrcVSleep();
    }
}
