#include "common.h"
#include "msetup.h"

extern s16 msetup_FirstPad;
void espAttrSet(u16, s32);
void msetup_StoryMain(void);

f32 HuSprPos3DSet(s16, s16, s16, f32, f32, f32);
extern s16 Hu3DCamBufNo;

// Place a sprite at a 3D position, scaled by its distance.
void msetup_SprPos3DSet(s16 grp, s16 mem, s16 cam, f32 x, f32 y, f32 z, f32 scale) {
    HuSprite *spr;
    HuCamera *c;
    f64 d;

    spr = HuSprGrpData[grp]->members[mem];
    c = &gCameraList[cam];
    d = HuSprPos3DSet(grp, mem, cam, x, y, z);
    if (d != 0.0) {
        spr->depthScaleX = c->viewports[Hu3DCamBufNo].vp.vscale[0] * scale / 4.0 / d / 1.3333333730697632;
        spr->depthScaleY = c->viewports[Hu3DCamBufNo].vp.vscale[1] * scale / 4.0 / d;
    }
}

typedef struct MsetupStoryWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 cmd;
    /* 0x0E */ s16 kind;
    /* 0x10 */ s16 result;
    /* 0x12 */ s16 pad;
} MsetupStoryWork;

typedef struct MsCurPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} MsCurPos;

typedef struct MsetupSlideWork {
    /* 0x00 */ MsCurPos pos;
    /* 0x04 */ MsCurPos *tbl;
    /* 0x08 */ s32 file;
    /* 0x0C */ s16 idx;
    /* 0x0E */ s16 cmd;
    /* 0x10 */ s16 time;
    /* 0x12 */ s16 attr;
} MsetupSlideWork;

typedef struct MsSignPiece {
    /* 0x00 */ s32 file;
    /* 0x04 */ Vec ofs;
} MsSignPiece;

extern Vec *msetup_StoryPathTbl[];
extern MsSignPiece msetup_CharSignSparkleTbl[];
extern MsSignPiece msetup_LevelSignSparkleTbl[];
extern MsSignPiece msetup_MinigameSignSparkleTbl[];
extern MsSignPiece msetup_CharSignSprTbl[];
extern MsSignPiece msetup_LevelSign4SprTbl[];
extern MsSignPiece msetup_LevelSign3SprTbl[];
extern MsSignPiece msetup_MinigameSignSprTbl[];
extern Vec msetup_CloudOfsTbl[];
extern Vec msetup_CloudRotTbl[];
extern MsCurPos *msetup_SignCursorPosTbl[];
extern s32 msetup_SignCursorSprTbl[];
extern u8 msetup_SignCursorStartTbl[];
extern s16 msetup_StoryCharVoiceTbl[];
extern MsCurPos msetup_CharCursorPosTbl[];
s16 msetup_CursorMoveGet(MsCurPos *, u8 *, s32, s16, s16, s16);
s32 msetup_PadTrigGet(s16, s16 *);
void msetup_SlideSprProc(void);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);
void Hu3DModelAttrChange(s16, s32, s32);
void RepeatVibrator(s16, s16, s16, s16);

// One sign of the story mode setup, carried by Lakitu (model 0xA0089): characters, level or
// Mini-Games. Commands: 1, 3, 4 and 7 fly to a point of its path, 2 does the same as 1 and dims
// the choices, 5 takes input (result is the choice, -1 for back), 6 leaves upward.
void msetup_StorySignProc(void) {
    MsetupSlideWork slide;
    Vec ofs[16];
    Vec pos;
    Vec prev;
    Vec start;
    Vec delta;
    s16 spr[16];
    s16 spr2[8];
    s16 angle[16];
    u8 buf[6];
    s16 padbuf;
    MsetupStoryWork *w;
    Vec *wp;
    MsSignPiece *icons;
    MsSignPiece *items;
    Vec *mofs;
    Vec *path;
    Vec *dst;
    s16 grp;
    s16 grp2;
    s16 grp3;
    s16 file;
    s16 nIcons;
    s16 nItems;
    s16 mdl;
    s16 mdl2;
    s16 lastCmd;
    s16 max;
    s32 i;
    s16 seg;
    s16 cur;
    s16 btn;
    f32 t;
    f32 len;
    f32 step;
    f32 x;
    f32 y;
    f32 z;

    step = 3.0f;
    w = HuPrcCurrentGet()->user_data;
    wp = &w->pos;
    switch (w->kind) {
        case 0:
        default:
            icons = msetup_CharSignSparkleTbl;
            nIcons = 10;
            items = msetup_CharSignSprTbl;
            nItems = 7;
            break;
        case 1:
            icons = msetup_LevelSignSparkleTbl;
            nIcons = 10;
            if (_CheckFlag(0x2D)) {
                items = msetup_LevelSign4SprTbl;
                nItems = 5;
                max = 4;
            } else {
                items = msetup_LevelSign3SprTbl;
                nItems = 5;
                max = 3;
            }
            break;
        case 2:
            icons = msetup_MinigameSignSparkleTbl;
            nIcons = 11;
            items = msetup_MinigameSignSprTbl;
            nItems = 4;
            break;
    }
    path = msetup_StoryPathTbl[w->kind];
    for (i = 0; i < nIcons; i++) {
        spr[i] = -1;
    }
    for (i = 0; i < nItems; i++) {
        spr2[i] = -1;
    }
    grp3 = -1;
    *wp = *path;
    grp = HuSprGrpCreate(nIcons, 0);
    for (i = 0; i < nIcons; i++) {
        spr[i] = espFileLoad(icons[i].file);
        HuSprAlphaSet(grp, i, 0x100);
        HuSprAttrReset(grp, i, 0xFFFF);
        HuSprAttrSet(grp, i, 0x1000);
        HuSprScaleSet(grp, i, 1.0f, 1.0f);
        HuSprAnmModeSet(grp, i, 0);
        HuSprResSet(grp, i, spr[i], 0);
        HuSprPriSet(grp, i, 600);
        HuSprColorSet(grp, i, 255, 255, 255);
        dst = &ofs[i];
        *dst = icons[i].ofs;
        angle[i] = (i * 90 + i * 5) % 360;
    }
    if (w->kind == 2) {
        HuSprScaleSet(grp, 0, 4.0f, 2.0f);
    }
    grp2 = HuSprGrpCreate(nItems, 0);
    for (i = 0; i < nItems; i++) {
        spr2[i] = espFileLoad(items[i].file);
        HuSprAttrReset(grp2, i, 0xFFFF);
        HuSprAttrSet(grp2, i, 0x1000);
        HuSprAnmModeSet(grp2, i, 0);
        HuSprResSet(grp2, i, spr2[i], 0);
        HuSprAlphaSet(grp2, i, 0x100);
        if (i != 0) {
            HuSprPriSet(grp2, i, 400);
            switch (w->kind) {
                case 0:
                    HuSprAttrSet(grp2, i, 0x9000);
                    break;
                case 1:
                    HuSprAlphaSet(grp2, i, 0x40);
                    break;
                case 2:
                    break;
            }
        } else {
            HuSprPriSet(grp2, i, 500);
        }
    }
    if (w->kind == 0) {
        grp3 = HuSprGrpCreate(nItems, 0);
        file = espFileLoad(0x140064);
        for (i = 0; i < nItems; i++) {
            HuSprAttrReset(grp3, i, 0xFFFF);
            HuSprAttrSet(grp3, i, 0x9000);
            HuSprAnmModeSet(grp3, i, 0);
            HuSprResSet(grp3, i, file, 0);
            HuSprAlphaSet(grp3, i, 0x80);
            HuSprPriSet(grp3, i, 450);
            HuSprColorSet(grp3, i, 0, 0, 0);
        }
    } else if (w->kind == 2) {
        HuSprPriSet(grp2, 1, 500);
        HuSprAlphaSet(grp2, 0, 0x40);
        HuSprAlphaSet(grp2, 1, 0x40);
    }
    mdl = ModelRead3(0xA0089, 0x29D);
    mdl2 = ModelRead3(0x140068, 0x29D);
    Hu3DMotionAttrChange(mdl, 2, 2);
    Hu3DModelAttrChange(mdl, 4, 0);
    Hu3DModelAttrChange(mdl2, 4, 0);
    Hu3DModelScaleSet(mdl, 0.8f, 0.8f, 0.8f);
    Hu3DModelScaleSet(mdl2, 0.8f, 0.8f, 0.8f);
    dst = &msetup_CloudRotTbl[w->kind];
    Hu3DModelRotSet(mdl, dst->x, dst->y, dst->z);
    Hu3DModelRotSet(mdl2, dst->x, dst->y, dst->z);
    mofs = &msetup_CloudOfsTbl[w->kind];
    pos.x = wp->x + mofs->x;
    pos.y = wp->y + mofs->y;
    pos.z = wp->z + mofs->z;
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelPosSet(mdl2, pos.x, pos.y, pos.z);
    omAddPrcObj(msetup_SlideSprProc, 0x3F00, 0x800, 0)->user_data = &slide;
    slide.pos.x = 160;
    slide.pos.y = 120;
    slide.tbl = msetup_SignCursorPosTbl[w->kind];
    slide.file = msetup_SignCursorSprTbl[w->kind];
    slide.idx = -1;
    slide.cmd = 0;
    slide.time = 0;
    slide.attr = 0;
    HuPrcVSleep();
    for (i = 0; i < sizeof(buf); i++) {
        buf[i] = 0;
    }
    prev.x = prev.y = prev.z = 0.0f;
    seg = 0;
    t = 0.0f;
    len = 0.0f;
    lastCmd = 0;
    cur = msetup_SignCursorStartTbl[w->kind];
    slide.idx = cur;
    slide.time = 4;
    msetup_PadTrigGet(msetup_FirstPad, &padbuf);
    while (TRUE) {
        if (lastCmd != w->cmd) {
            switch (w->cmd) {
                case 0:
                    break;
                case 6:
                    slide.cmd = 2;
                    start = path[seg];
                    pos = path[seg];
                    pos.y += 800.0f;
                    dst = &pos;
                    seg = 0;
                    goto move;
                case 4:
                    slide.cmd = 2;
                    start = path[seg];
                    dst = &path[0];
                    seg = 0;
                    goto move;
                case 3:
                    slide.cmd = 2;
                    start = path[seg];
                    dst = &path[2];
                    seg = 2;
                    goto move;
                case 7:
                    slide.cmd = 2;
                    start = path[seg];
                    dst = &path[3];
                    seg = 3;
                    goto move;
                case 2:
                    switch (w->kind) {
                        case 0:
                            for (i = 0; i < nItems; i++) {
                                HuSprAttrSet(grp3, i, 0x8000);
                            }
                            break;
                        case 1:
                            HuSprAlphaSet(grp2, cur + 1, 0x40);
                            break;
                    }
                case 1:
                    start = path[seg];
                    dst = &path[1];
                    seg = 1;
                move:
                    delta.x = dst->x - start.x;
                    delta.y = dst->y - start.y;
                    delta.z = dst->z - start.z;
                    if (delta.x == 0.0f && delta.y == 0.0f && delta.z == 0.0f) {
                        len = 0.0f;
                        t = 0.0f;
                        w->cmd = 0;
                    } else {
                        len = 30.0f;
                        t = 0.0f;
                    }
                    break;
                case 5:
                    msetup_PadTrigGet(msetup_FirstPad, &padbuf);
                    slide.cmd = 1;
                    switch (w->kind) {
                        case 0:
                            HuSprAttrReset(grp2, cur + 1, 0x8000);
                            break;
                        case 1:
                            HuSprAlphaSet(grp2, cur + 1, 0x100);
                            break;
                        case 2:
                            HuSprAlphaSet(grp2, cur, 0x100);
                            break;
                    }
                    break;
            }
            lastCmd = w->cmd;
        }
        if (len != 0.0f) {
            t += 1.0f;
            x = sindf(step * t);
            wp->x = x * delta.x + start.x;
            wp->y = x * delta.y + start.y;
            wp->z = x * delta.z + start.z;
            if (t >= len) {
                len = 0.0f;
                t = 0.0f;
                w->cmd = 0;
            }
        }
        for (i = 0; i < nIcons; i++) {
            dst = &ofs[i];
            x = wp->x + dst->x + sindf(angle[i]);
            y = wp->y + dst->y + cosdf(angle[i] * 2);
            z = wp->z + dst->z;
            angle[i] += 4;
            if (angle[i] > 360) {
                angle[i] -= 360;
            }
            msetup_SprPos3DSet(grp, i, 0, x, y, z, 2.5f);
        }
        for (i = 0; i < nItems; i++) {
            dst = &items[i].ofs;
            x = wp->x + dst->x;
            y = wp->y + dst->y;
            z = wp->z + dst->z;
            msetup_SprPos3DSet(grp2, i, 0, x, y, z, 2.5f);
            if (w->kind == 0) {
                msetup_SprPos3DSet(grp3, i, 0, x, y, z, 2.5f);
            }
        }
        pos.x = wp->x + mofs->x;
        pos.y = wp->y + mofs->y;
        pos.z = wp->z + mofs->z;
        Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(mdl2, pos.x, pos.y, pos.z);
        if (seg == 1 && prev.x == wp->x && prev.y == wp->y && prev.z == wp->z) {
            for (i = 0; i < nItems; i++) {
                HuSprScaleSet(grp2, i, 1.0f, 1.0f);
            }
        }
        prev.x = wp->x;
        prev.y = wp->y;
        prev.z = wp->z;
        btn = msetup_PadTrigGet(msetup_FirstPad, &padbuf);
        if (lastCmd == 5) {
            switch (w->kind) {
                case 0:
                    if (btn & 0xF00) {
                        i = msetup_CursorMoveGet(msetup_CharCursorPosTbl, buf, 6, cur, msetup_FirstPad, btn);
                        if (i >= 0 && i < sizeof(buf)) {
                            cur = i;
                        }
                        if (slide.idx != cur) {
                            HuAudFXPlay(1);
                            HuSprAttrSet(grp2, slide.idx + 1, 0x8000);
                            HuSprAttrReset(grp2, cur + 1, 0x8000);
                            slide.idx = cur;
                        }
                    }
                    if (btn & 0x8000) {
                        w->cmd = 0;
                        w->result = cur;
                        HuSprAttrReset(grp2, cur + 1, 0x8000);
                        HuAudFXPlay(msetup_StoryCharVoiceTbl[cur]);
                        RepeatVibrator(msetup_FirstPad, 5, 0, 5);
                        for (i = 1; i < nItems; i++) {
                            if (i != cur + 1) {
                                HuSprAttrReset(grp3, i, 0x8000);
                            }
                        }
                    } else if (btn & 0x4000) {
                        switch (w->kind) {
                            case 0:
                                HuAudFXPlay(5);
                                break;
                            case 1:
                                HuAudFXPlay(4);
                                w->cmd = 0;
                                w->result = -1;
                                break;
                        }
                    }
                    break;
                case 1:
                    if (btn & 0x600) {
                        cur++;
                        if (cur >= max) {
                            cur = max - 1;
                        }
                    } else if (btn & 0x900) {
                        cur--;
                        if (cur < 0) {
                            cur = 0;
                        }
                    }
                    if (slide.idx != cur) {
                        HuAudFXPlay(1);
                        HuSprAlphaSet(grp2, slide.idx + 1, 0x40);
                        HuSprAlphaSet(grp2, cur + 1, 0x100);
                        slide.idx = cur;
                    }
                    if (btn & 0x8000) {
                        HuAudFXPlay(2);
                        w->cmd = 0;
                        w->result = cur;
                    } else if (btn & 0x4000) {
                        HuAudFXPlay(4);
                        w->cmd = 0;
                        w->result = -1;
                        HuSprAlphaSet(grp2, slide.idx + 1, 0x40);
                    }
                    break;
                case 2:
                    if (btn & 0x600) {
                        cur = 0;
                    } else if (btn & 0x900) {
                        cur = 1;
                    }
                    if (slide.idx != cur) {
                        HuAudFXPlay(1);
                        HuSprAlphaSet(grp2, slide.idx, 0x40);
                        HuSprAlphaSet(grp2, cur, 0x100);
                        slide.idx = cur;
                        w->result = cur;
                    }
                    if (btn & 0x8000) {
                        HuAudFXPlay(2);
                        w->cmd = 0;
                        w->result = cur;
                    } else if (btn & 0x4000) {
                        HuAudFXPlay(4);
                        w->cmd = 0;
                        w->result = -1;
                        HuSprAlphaSet(grp2, slide.idx, 0x40);
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

/* MsetupStoryWork is defined above msetup_StorySignProc. */

void HuWinStyledTPLvlSet(s16, s32);
extern s16 msetup_StoryMesWin;
extern s16 msetup_WipeType;
extern s16 msetup_ExitType;
extern s16 msetup_ExitEvent;
extern s16 msetup_NextOvl;
extern s16 msetup_ExitTimer;
extern s8 D_800CE20A_main;
extern u8 msetup_StoryCharTbl[];
extern u8 msetup_StoryCamera[];
void msetup_CameraSet(void *);
void msetup_StorySignProc(void);

// Setup before story mode: character, level and Mini-Game setting.
void msetup_StoryMain(void) {
    MsetupStoryWork charSign;
    MsetupStoryWork levelSign;
    MsetupStoryWork miniSign;
    s16 a[8];
    s16 b[8];
    s32 i;
    s16 spr;
    s16 win;
    s32 state;
    s16 last;
    u16 chr;

    Hu3DBGColorF = 1;
    msetup_CameraSet(msetup_StoryCamera);
    for (i = 0; i < 6; i++) {
        b[6] = -1;
        a[6] = -1;
    }
    memset(&charSign, 0, sizeof(charSign));
    omAddPrcObj(msetup_StorySignProc, 0x3F00, 0x800, 0)->user_data = &charSign;
    charSign.kind = 0;
    charSign.pos.x = 0;
    charSign.pos.y = 0;
    charSign.pos.z = 0;
    memset(&levelSign, 0, sizeof(levelSign));
    omAddPrcObj(msetup_StorySignProc, 0x3F00, 0x800, 0)->user_data = &levelSign;
    levelSign.kind = 1;
    levelSign.pos.x = 0;
    levelSign.pos.y = 0;
    levelSign.pos.z = 0;
    memset(&miniSign, 0, sizeof(miniSign));
    omAddPrcObj(msetup_StorySignProc, 0x3F00, 0x800, 0)->user_data = &miniSign;
    miniSign.kind = 2;
    miniSign.pos.x = 0;
    miniSign.pos.y = 0;
    miniSign.pos.z = 0;
    spr = InitEspriteSlot(espFileLoad(0x140067), 0, 0);
    espAttrSet(spr, 0x4000);
    espPosSet(spr, 0xA0, 0x78);
    win = HuWinStyledCreate(0xA0, 0xCC, 0x13);
    msetup_StoryMesWin = win;
    HuWinPadMaskSet(win, 1 << msetup_FirstPad);
    HuWinStyledTPLvlSet(msetup_StoryMesWin, 0xE0);
    HuWinMesPalSet(msetup_StoryMesWin, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(msetup_StoryMesWin, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(msetup_StoryMesWin, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(msetup_StoryMesWin, 0);
    HuAudSeqPlay(0xA);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateIn(msetup_WipeType, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    state = 0;
    Hu3DBGColorF = 0;
    while (TRUE) {
        switch (state) {
            case 0:
                HuWinMesSet(msetup_StoryMesWin, 0x6000, -1, -1);
                while (HuWinStatGet(msetup_StoryMesWin) != 0) {
                    HuPrcVSleep();
                }
                state++;
                break;
            case 1:
                HuAudFXPlay(0x213);
                charSign.cmd = 2;
                do {
                    HuPrcVSleep();
                } while (charSign.cmd != 0);
                HuWinMesSet(msetup_StoryMesWin, 0x6001, -1, -1);
                charSign.cmd = 5;
                do {
                    HuPrcVSleep();
                } while (charSign.cmd != 0);
                HuWinMesClear(msetup_StoryMesWin);
                if (charSign.result >= 0) {
                    charSign.cmd = 3;
                    state++;
                }
                break;
            case 2:
                HuAudFXPlay(0x213);
                levelSign.cmd = 2;
                do {
                    HuPrcVSleep();
                } while (levelSign.cmd != 0);
                HuWinMesSet(msetup_StoryMesWin, 0x6002, -1, -1);
                levelSign.cmd = 5;
                do {
                    HuPrcVSleep();
                } while (levelSign.cmd != 0);
                HuWinMesClear(msetup_StoryMesWin);
                if (levelSign.result < 0) {
                    levelSign.cmd = 3;
                    state--;
                } else {
                    charSign.cmd = 4;
                    levelSign.cmd = 4;
                    state++;
                }
                break;
            case 3:
                HuAudFXPlay(0x213);
                miniSign.cmd = 2;
                do {
                    HuPrcVSleep();
                } while (miniSign.cmd != 0);
                HuWinMesSet(msetup_StoryMesWin, 0x6004, -1, -1);
                while (HuWinStatGet(msetup_StoryMesWin) != 0) {
                    HuPrcVSleep();
                }
                last = -1;
                miniSign.cmd = 5;
                do {
                    if (last != miniSign.result) {
                        last = miniSign.result;
                        if (miniSign.result != 0) {
                            HuWinMesSet(msetup_StoryMesWin, 0x6006, -1, -1);
                        } else {
                            HuWinMesSet(msetup_StoryMesWin, 0x6005, -1, -1);
                        }
                    }
                    HuPrcVSleep();
                } while (miniSign.cmd != 0);
                HuWinMesClear(msetup_StoryMesWin);
                if (miniSign.result < 0) {
                    miniSign.cmd = 3;
                    charSign.cmd = 3;
                    state--;
                } else {
                    miniSign.cmd = 7;
                    state++;
                }
                break;
            case 4:
                HuAudFXPlay(0x213);
                charSign.cmd = 7;
                levelSign.cmd = 7;
                do {
                    HuPrcVSleep();
                } while (levelSign.cmd != 0);
                HuWinMesSet(msetup_StoryMesWin, 0x6003, -1, -1);
                while (HuWinStatGet(msetup_StoryMesWin) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(msetup_StoryMesWin, 0, 0) != 0) {
                    charSign.cmd = 4;
                    levelSign.cmd = 4;
                    state--;
                } else {
                    state = -2;
                    chr = charSign.result;
                    if (chr < 6) {
                        GwStory.chr = msetup_StoryCharTbl[(s16)chr];
                        GwStory.difficulty = levelSign.result;
                        GwStory.stage = 0;
                        GwStory.lastGrade = 0;
                        for (i = 0; i < 12; i++) {
                            GwStory.grades[i] = 0;
                        }
                        GwSystem.playMode = 5;
                        if (miniSign.result == 1) {
                            _SetFlag(0x29);
                        } else {
                            _ClearFlag(0x29);
                        }
                        _ClearFlag(0x18);
                        _ClearFlag(0x28);
                        _ClearFlag(0);
                        GwStory.savedCopy[1] = GwStory.chr;
                        GwStory.savedCopy[0] = 0;
                        GwStory.savedCopy[15] = 0;
                        GwStory.savedCopy[2] = GwStory.difficulty;
                        for (i = 0; i < 12; i++) {
                            GwStory.savedCopy[3 + i] = 0;
                        }
                        SLSaveStory(1);
                    }
                    HuAudFXPlay(0x214);
                    charSign.cmd = 6;
                    levelSign.cmd = 6;
                    miniSign.cmd = 6;
                }
                HuWinMesClear(msetup_StoryMesWin);
                break;
        }
        HuPrcVSleep();
        if (state < 0) {
            break;
        }
    }
    if (state < -1) {
        msetup_ExitType = 1;
        msetup_NextOvl = 0x75;
        msetup_ExitEvent = 0;
        D_800CE20A_main = 1;
    }
    msetup_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}
