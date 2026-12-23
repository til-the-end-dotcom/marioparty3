#include "common.h"

// Shared minigame code: story mode mini-game result window and the return to the board or next stage.

typedef struct MgStoryWinPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
} MgStoryWinPos;

typedef struct MgStoryWinSprDef {
    /* 0x00 */ s32 file;
    /* 0x04 */ MgStoryWinPos pos;
} MgStoryWinSprDef;

typedef struct MgStoryWinSpr {
    /* 0x00 */ MgStoryWinPos pos;
    /* 0x04 */ s16 spr;
    /* 0x06 */ s16 maxAlpha;
    /* 0x08 */ s16 fade;
    /* 0x0A */ s16 shownF;
} MgStoryWinSpr; // sizeof 0xC

typedef struct MgStoryWinRect {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
} MgStoryWinRect;

typedef struct MgStoryWinParam {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 index;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
} MgStoryWinParam;

typedef struct MgStoryWinWork {
    /* 0x000 */ MgStoryWinParam *param;
    /* 0x004 */ MgStoryWinSpr spr[23];
    /* 0x118 */ s16 playerNo;
    /* 0x11A */ s16 win[6];
    /* 0x126 */ s16 winFade[6];
    /* 0x132 */ s16 grp;
    /* 0x134 */ s16 markSprs[4];
    /* 0x13C */ s16 countGrp;
    /* 0x13E */ s16 countSpr;
    /* 0x140 */ s16 countFade;
} MgStoryWinWork; // sizeof 0x144

extern MgStoryWinSprDef D_800EB950_minigame[15];
extern s32 D_800EB9C8_minigame[];
extern s32 D_800EB9E4_minigame[];
extern s32 D_800EB9FC_minigame[];
extern s32 D_800EBA14_minigame[];
extern s32 D_800EBA24_minigame[];
extern u8 D_800EBA40_minigame[];
extern u8 D_800EBA4C_minigame[];
extern u8 D_800EBA58_minigame[][3];
extern MgStoryWinRect D_800EBA70_minigame[];
extern u8 D_800EBAF4_minigame[];
extern s16 D_800D6B62_main;

void MgStorySprInit(s16, s16, s16, s16, s16, s16);
s16 MgStoryPageShow(s16, MgStoryWinWork *);
extern s32 D_800EBABC_minigame[];
s16 MgStoryRankTotalGet(s16 player);
void HuWinMesTPLvlSet(s16, s16);

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 state;
} MgStoryWinState;

typedef struct MinigamePrcWork {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 state;
} MinigamePrcWork;

typedef struct MinigameE8F78Data {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 state;
} MinigameE8F78Data;

// Sets up one sprite of the result window.
void MgStorySprInit(s16 group, s16 index, s16 spr, s16 prio, s16 x, s16 y) {
    HuSprAlphaSet(group, index, 0x100);
    HuSprAttrReset(group, index, 0xFFFF);
    HuSprAttrSet(group, index, 0x9000);
    HuSprScaleSet(group, index, 1.0f, 1.0f);
    HuSprAnmModeSet(group, index, 0);
    HuSprResSet(group, index, spr, 0);
    HuSprPriSet(group, index, prio);
    HuSprPosSet(group, index, x, y);
}

extern u8 D_800EBAD4_minigame[];
extern u8 D_800EBACC_minigame[];
extern MgStoryWinPos D_800EBAA0_minigame[];

// Places the rank marks for stages 'start' to 'end'.
s16 MgStoryMarksSet(u8 *marks, s16 secondPage, s16 start, s16 end, MgStoryWinSpr *stageSpr, MgStoryWinSpr *rankSpr, MgStoryWinWork *w) {
    u8 *order;
    u16 grp;
    u16 *spr;
    u16 s;
    s16 x;
    s16 y;
    u16 x0;
    u16 y0;
    s32 i;
    s16 ret;
    s16 m;

    order = (secondPage) ? D_800EBAD4_minigame : D_800EBACC_minigame;
    grp = w->grp;
    spr = (u16 *)w->markSprs;
    x0 = w->param->x;
    y0 = w->param->y;
    ret = -1;
    for (i = start; i < end; i++, order++, rankSpr++, stageSpr++) {
        m = marks[*order] - 1;
        if (m < 0) {
            ret = i;
            break;
        }
        stageSpr->fade = 1;
        stageSpr->shownF = 1;
        s = spr[(s16)m];
        rankSpr->pos = D_800EBAA0_minigame[i];
        x = x0 + rankSpr->pos.x;
        y = y0 + rankSpr->pos.y;
        MgStorySprInit(grp, i + 0x10, s, 0x4B0, x, y);
        rankSpr->fade = 1;
        rankSpr->shownF = 1;
    }
    return ret;
}

// Counts each rank and shows the totals.
s16 MgStoryMarkCountSet(MgStoryWinWork *w) {
    u8 cnt[4];
    u8 *marks;
    u8 rank;
    s32 i;
    s16 k;
    s16 n;
    s16 y;
    s16 grp;
    u16 x;
    u16 x0;
    s16 c;

    for (i = 0; i < 4; i++) {
        cnt[i] = 0;
    }
    if (w->playerNo < 0) {
        rank = GwStory.unkF;
        marks = GwStory.unk3;
    } else {
        rank = GwStory.unk58[w->playerNo];
        marks = GwStory.unk10[w->playerNo];
    }
    if (rank != 0) {
        cnt[rank - 1]++;
    }
    for (i = 0; i < 12; i++, marks++) {
        if (*marks != 0) {
            cnt[*marks - 1]++;
        }
    }
    y = w->param->y - 8;
    x0 = w->param->x - 54;
    n = 0;
    grp = w->countGrp;
    for (k = 3; k >= 0; k--, y += 14) {
        x = x0;
        c = cnt[k];
        for (i = 0; i < c; i++, x += 12) {
            HuSprPosSet(grp, n, x, y);
            HuSprAlphaSet(grp, n, 0);
            HuSprAttrReset(grp, n, 0x8000);
            n++;
        }
    }
    for (k = n; k < 13; k++) {
        HuSprAttrSet(grp, k, 0x8000);
    }
    w->winFade[5] = 1;
    w->countFade = 1;
    return 0;
}

// Draws one page of the window.
s16 MgStoryPageShow(s16 page, MgStoryWinWork *w) {
    s16 second;
    MgStoryWinSpr *spr;
    MgStoryWinSpr *rankSpr;
    u8 *marks;

    HuWinMesClear(w->win[4]);
    HuWinMesSet(w->win[4], D_800EBABC_minigame[page], -2, -1);
    w->winFade[4] = 1;
    if (page < 2) {
        second = 0;
        spr = &w->spr[2];
        if (page == 1) {
            second = 1;
            spr = &w->spr[8];
        }
        if (w->playerNo < 0) {
            marks = GwStory.unk3;
        } else {
            marks = GwStory.unk10[w->playerNo];
        }
        rankSpr = &w->spr[16];
        return MgStoryMarksSet(marks, second, 0, 6, spr, rankSpr, w);
    }
    if (page == 2) {
        if (w->playerNo < 0) {
            marks = &GwStory.unkF;
        } else {
            marks = &GwStory.unk58[w->playerNo];
        }
        spr = &w->spr[14];
        rankSpr = &w->spr[22];
        return MgStoryMarksSet(marks, 0, 6, 7, spr, rankSpr, w);
    }
    return MgStoryMarkCountSet(w);
}

// Process that runs the story result window. param->state tells it what to do: 1 open, 2 close,
// 3 next page, 4 previous page, 0xFF end. It sets the state back to 0 when done.
void MgStoryResultProc(void) {
    s16 col[3];
    s16 step[3];
    s32 mess[4];
    MgStoryWinParam *param;
    s16 *colWin;
    u8 *tblStart;
    u8 *tbl;
    s16 grp;
    s16 prevState;
    s16 shown;
    s16 waitFade;
    s16 speed1;
    s16 alpha2;
    s16 hasKind;
    u16 period;
    s16 counter;
    s16 colAnim;
    s16 page;
    s16 shownPage;
    s16 pageChange;
    s16 kind;
    MgStoryWinWork *work;
    MgStoryWinSprDef *def;
    MgStoryWinSpr *e;
    s16 *p;
    s16 *win;
    s32 i;
    s16 j;
    s16 prio;
    s16 spr;
    s16 x;
    s16 tx;
    s16 y;
    s16 alpha1;
    s16 speed2;
    s32 done;
    s16 tp;

    param = HuPrcCurrentGet()->user_data;
    work = HuMemAllocTag(sizeof(MgStoryWinWork), 0x7918);
    memset(work, 0, sizeof(MgStoryWinWork));
    work->param = param;
    page = 0;
    shownPage = 0;
    for (e = work->spr, i = 0; i < 23; i++, e++) {
        e->spr = -1;
        e->maxAlpha = 0x100;
        e->fade = 0;
        e->shownF = 0;
    }
    work->countGrp = work->countSpr = -1;
    hasKind = 0;
    kind = -1;
    switch (param->mode) {
        case 0:
        default:
            hasKind = 1;
            kind = MgStoryRankTotalGet(param->index);
            mess[0] = 0x6101;
            mess[2] = D_800EBA14_minigame[GwStory.unk5E[param->index]];
            mess[3] = D_800EBA24_minigame[kind];
            work->playerNo = param->index;
            break;
        case 1:
            param->index = GwStory.unk1;
            hasKind = 1;
            kind = MgStoryRankTotalGet(-1);
            mess[0] = 0x6101;
            mess[2] = D_800EBA14_minigame[GwStory.unk2];
            mess[3] = D_800EBA24_minigame[kind];
            work->playerNo = -1;
            break;
        case 2:
            param->index = GwStory.unk1;
            mess[0] = 0x6100;
            mess[2] = D_800EBA14_minigame[GwStory.unk2];
            work->playerNo = -1;
            if (GwStory.unk0 == 12) {
                hasKind = 1;
                kind = MgStoryRankTotalGet(-1);
                page = 2;
                shownPage = 2;
                mess[3] = D_800EBA24_minigame[kind];
            } else {
                page = D_800EBAF4_minigame[GwStory.unk0];
                shownPage = page;
            }
            break;
    }
    mess[1] = D_800EB9FC_minigame[param->index];
    grp = HuSprGrpCreate(23, 0);
    for (j = 0, def = D_800EB950_minigame, e = work->spr, i = 0; i < 15U; i++, j++, def++, e++) {
        prio = 0x4B0;
        spr = espFileLoad(def->file);
        e->spr = spr;
        e->pos = def->pos;
        x = e->pos.x + param->x;
        y = e->pos.y + param->y;
        if (i >= 2) {
            prio = 0x4AF;
        }
        MgStorySprInit(grp, j, spr, prio, x, y);
    }
    HuSprScaleSet(grp, 1, 1.0f, 1.02f);
    HuSprColorSet(grp, 1, 0, 0, 0);
    HuSprAlphaSet(grp, 1, 0xFF);
    work->spr[1].maxAlpha = 0xFF;
    work->grp = grp;
    spr = espFileLoad(D_800EB9E4_minigame[param->index]);
    work->spr[15].spr = spr;
    work->spr[15].pos.x = -96;
    work->spr[15].pos.y = -74;
    x = work->spr[15].pos.x + param->x;
    y = param->y - 74;
    MgStorySprInit(grp, 15, spr, 0x4B0, x, y);
    for (p = work->markSprs, i = 0; i < 4; i++, p++) {
        *p = espFileLoad(D_800EB9C8_minigame[i]);
    }
    work->countGrp = HuSprGrpCreate(13, 0);
    work->countSpr = espFileLoad(0x15001D);
    y = param->y - 28;
    for (i = 0; i < 13; i++) {
        tx = param->x + (s16)(i * 12 - 24);
        MgStorySprInit(work->countGrp, i, work->countSpr, 0x4B0, tx, y);
    }
    D_800D6B62_main = 400;
    win = work->win;
    p = work->winFade;
    x = param->x;
    y = param->y;
    for (i = 0; i < 6U; i++, win++, p++) {
        *win = HuWinCreate(x + D_800EBA70_minigame[i].x, y + D_800EBA70_minigame[i].y,
                                  D_800EBA70_minigame[i].w, D_800EBA70_minigame[i].h, 0, 12);
        HuWinMesSpeedSet(*win, 0);
        HuWinBGTPLvlSet(*win, 0);
        HuWinMesPalSet(*win, 2, 0xFF, 0, 0);
        HuWinMesPalSet(*win, 4, 0, 0x90, 0);
        HuWinMesPalSet(*win, 5, 0, 0xB0, 0xC0);
        HuWinMesPalSet(*win, 6, 0xFF, 0xAD, 0);
        HuWinMesPalFirstSet(*win, 0x40, 0x40, 0x40);
        HuWinBGColSet(*win, 0, 0, 0);
        HuWinMesColSet(*win, 7);
        HuWinMesTPLvlSet(*win, 0);
        *p = 0;
    }
    win = work->win;
    HuWinMesSet(win[0], mess[0], -1, -1);
    HuWinMesSet(win[1], mess[1], -1, -1);
    HuWinMesSet(win[2], mess[2], -1, -1);
    work->winFade[0] = work->winFade[1] = work->winFade[2] = 1;
    if (hasKind) {
        HuWinMesSet(win[3], mess[3], -1, -1);
        work->winFade[3] = 1;
        HuWinMesPalSet(win[3], 7, D_800EBA58_minigame[kind][0], D_800EBA58_minigame[kind][1], D_800EBA58_minigame[kind][2]);
    }
    HuWinMesSet(win[5], 0x6111, -1, -1);
    MgStoryPageShow(page, work);
    prevState = 0;
    work->countFade = 0;
    shown = 0;
    waitFade = 0;
    pageChange = 0;
    speed1 = 0;
    alpha1 = 0;
    speed2 = 0;
    alpha2 = 0;
    colAnim = 0;
    counter = 0;
    period = 0;
    colWin = &work->win[3];
    do {
        if ((prevState == 1 || prevState == 2) && work->winFade[0] == 0) {
            param->state = 0;
        }
        if (waitFade != 0) {
            if (speed1 == 0 && speed2 == 0) {
                waitFade = 0;
                param->state = 0;
            }
        }
        if (pageChange != 0) {
            if (speed1 == 0 && speed2 == 0) {
                pageChange = 0;
                MgStoryPageShow(page, work);
                alpha1 = 0;
                speed1 = 0x33;
                alpha2 = 0;
                speed2 = 0x33;
                waitFade = 1;
            }
        } else if (shownPage != page) {
            alpha1 = 0xFF;
            speed1 = -0x33;
            alpha2 = 0xFF;
            speed2 = -0x33;
            work->winFade[4] = 1;
            if (shownPage == 3) {
                work->winFade[5] = 1;
                work->countFade = 1;
            }
            for (e = work->spr, i = 0; i < 23; i++, e++) {
                if (e->shownF > 0) {
                    e->shownF = 0;
                    e->fade = 1;
                }
            }
            shownPage = page;
            pageChange = 1;
        }
        if (prevState != param->state) {
            e = work->spr;
            switch (param->state) {
                case 0:
                    break;
                case 1:
                    if (shown == 0) {
                        shown = 1;
                        alpha1 = 0;
                        speed1 = 0x24;
                        alpha2 = 0;
                        e[0].fade = 1;
                        e[1].fade = 1;
                        e[15].fade = 1;
                        speed2 = 0x24;
                        if (kind == 4) {
                            colAnim = 1;
                            tbl = D_800EBA40_minigame;
                            tblStart = tbl;
                            period = 6;
                        } else if (kind == 3) {
                            colAnim = 1;
                            tbl = D_800EBA4C_minigame;
                            tblStart = tbl;
                            period = 8;
                        }
                    }
                    break;
                case 2:
                    if (shown != 0) {
                        shown = 0;
                        alpha1 = 0xFF;
                        speed1 = -0x24;
                        alpha2 = 0xFF;
                        speed2 = -0x24;
                        e[0].fade = 1;
                        e[1].fade = 1;
                        e[15].fade = 1;
                        for (p = work->winFade, i = 0; i < 5; i++, p++) {
                            *p = 1;
                        }
                        if (shownPage == 3) {
                            work->winFade[5] = 1;
                            work->countFade = 1;
                        }
                        for (e = work->spr, i = 0; i < 23; i++, e++) {
                            if (e->shownF > 0) {
                                e->shownF = 0;
                                e->fade = 1;
                            }
                        }
                    }
                    break;
                case 3:
                    page++;
                    if (page >= 4) {
                        page = 0;
                    }
                    break;
                case 4:
                    page--;
                    if (page < 0) {
                        page = 3;
                    }
                    break;
                case 0xFF:
                    break;
            }
            prevState = param->state;
        }
        if (colAnim != 0) {
            if (counter != 0) {
                counter--;
                col[0] -= step[0];
                col[1] -= step[1];
                col[2] -= step[2];
                HuWinMesPalSet(*colWin, 7, (u8)col[0], (u8)col[1], (u8)col[2]);
            } else {
                col[0] = tbl[0];
                col[1] = tbl[1];
                col[2] = tbl[2];
                HuWinMesPalSet(*colWin, 7, (u8)col[0], (u8)col[1], (u8)col[2]);
                tbl += 3;
                if (tbl[0] == 0 && tbl[1] == 0 && tbl[2] == 0) {
                    tbl = tblStart;
                }
                tp = period;
                step[0] = (col[0] - tbl[0]) / tp;
                step[1] = (col[1] - tbl[1]) / tp;
                step[2] = (col[2] - tbl[2]) / tp;
                counter = tp - 1;
            }
        }
        if (speed1 != 0) {
            alpha1 += speed1;
            done = 0;
            if (alpha1 >= 0xFF) {
                speed1 = 0;
                alpha1 = 0xFF;
                done = 1;
            } else if (alpha1 <= 0) {
                speed1 = 0;
                alpha1 = 0;
                done = 1;
            }
            for (e = work->spr, i = 0; i < 23; i++, e++) {
                if (e->fade > 0) {
                    if (e->fade == 1) {
                        e->fade = 2;
                        HuSprAttrReset(grp, i, 0x8000);
                    }
                    if ((s16)done) {
                        e->fade = 0;
                    }
                    if (alpha1 == 0) {
                        HuSprAttrSet(grp, i, 0x8000);
                    }
                    if (alpha1 >= e->maxAlpha) {
                        HuSprAlphaSet(grp, i, e->maxAlpha);
                    } else {
                        HuSprAlphaSet(grp, i, alpha1);
                    }
                }
            }
            if (work->countFade != 0) {
                if (done) {
                    work->countFade = 0;
                }
                x = work->countGrp;
                for (i = 0; i < 13; i++) {
                    if (alpha1 == 0) {
                        HuSprAttrSet(x, i, 0x8000);
                    }
                    HuSprAlphaSet(x, i, alpha1);
                }
            }
        }
        if (speed2 != 0) {
            alpha2 += speed2;
            done = 0;
            if (alpha2 >= 0xFF) {
                speed2 = 0;
                alpha2 = 0xFF;
                done = 1;
            } else if (alpha2 <= 0) {
                speed2 = 0;
                alpha2 = 0;
                done = 1;
            }
            for (win = work->win, p = work->winFade, i = 0; i < 6; i++, win++, p++) {
                if (*p > 0) {
                    if ((s16)done) {
                        *p = 0;
                    }
                    HuWinMesTPLvlSet(*win, alpha2);
                }
            }
        }
        HuPrcVSleep();
    } while (prevState != 0xFF);
    HuSprGrpKill(grp);
    for (e = work->spr, i = 0; i < 23U; i++, e++) {
        if (e->spr >= 0) {
            HuSprKill(e->spr);
        }
    }
    HuSprGrpKill(work->countGrp);
    HuSprKill(work->countSpr);
    for (p = work->markSprs, i = 0; i < 4; i++, p++) {
        if (*p >= 0) {
            HuSprKill(*p);
        }
    }
    for (win = work->win, i = 0; i < 6U; i++, win++) {
        HuWinKill(*win);
    }
    HuMemFree(work);
    param->state = 0;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Starts that process.
Process *MgStoryResultCreate(s16 mode, s16 index) {
    MgStoryWinParam *param;
    Process *process;

    if (mode == 0 || mode == 1) {
        if (MgStoryRankTotalGet(index) < 0) {
            return NULL;
        }
    }
    param = HuMemAllocTag(sizeof(MgStoryWinParam), 0x7918);
    memset(param, 0, sizeof(MgStoryWinParam));
    param->x = 160;
    param->y = 120;
    param->mode = mode;
    param->index = index;
    process = omAddPrcObj(MgStoryResultProc, 0x4000, 0x800, 0);
    process->user_data = param;
    return process;
}

// Asks it to close, waits and frees it.
s32 MgStoryResultKill(Process *process) {
    MinigameE8F78Data *data;
    s32 result;

    if (process == NULL) {
        return 0;
    }
    data = process->user_data;
    data->state = 0xFF;
    while (data->state != 0) {
        HuPrcVSleep();
    }
    result = omDelPrcObj(process);
    HuMemFree(data);
    return result;
}

// Sends the window process a new state.
s16 MgStoryResultParamSet(Process *process, s16 state) {
    MgStoryWinState *work = process->user_data;

    work->state = state;
    return state;
}

// Reads the window process's state.
s16 MgStoryResultParamGet(Process *process) {
    MgStoryWinState *work = process->user_data;

    return work->state;
}

// Sleeps until the process reaches a state.
void MgStoryResultWait(Process *process, s16 state) {
    MinigamePrcWork *work = process->user_data;

    while (work->state != state) {
        HuPrcVSleep();
    }
}

extern u8 D_800EBAE4_minigame[];
extern u8 D_800EBADC_minigame[];
extern u8 D_800EBAEC_minigame[];

// Overall rank (0 to 4) from the points of all stage ranks, or -1 if not all stages are done.
s16 MgStoryRankTotalGet(s16 player) {
    u8 *rank;
    u8 *marks;
    s16 sum;
    s32 i;
    s16 j;

    if (player >= 6) {
        return -1;
    }
    if (player < 0) {
        rank = &GwStory.unkF;
        marks = GwStory.unk3;
    } else {
        rank = &GwStory.unk58[player];
        marks = GwStory.unk10[player];
    }
    if (*rank == 0) {
        return -1;
    }
    if (*rank > 4) {
        *rank = 4;
    }
    sum = D_800EBAE4_minigame[*rank];
    for (i = 0; i < 12; i++, marks++) {
        if (*marks == 0) {
            return -1;
        }
        if (*marks > 4) {
            *marks = 4;
        }
        sum += D_800EBADC_minigame[*marks];
    }
    for (j = 0; j < 4; j++) {
        if (sum < D_800EBAEC_minigame[j]) {
            break;
        }
    }
    return j;
}

extern s16 D_800EBAF0_minigame;
void espTPLvlSet(u16, s32);
void espAttrSet(u16, s32);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);

// Shows the story result window with page arrows until B (result -2) or Start (result -1) is
// pressed, then closes it.
void MgStoryNextAskProc(void) {
    s16 arrow[2];
    MgStoryWinPos pos[2];
    s16 barAnim;
    s16 arrowAnim;
    s16 win;
    s16 backAnim;
    s16 back;
    s16 bar;
    s16 *result;
    Process *process;
    s16 i;
    s16 side;
    s16 angle;
    s16 speed;
    s16 index;
    f32 offset;

    result = HuPrcCurrentGet()->user_data;
    backAnim = espFileLoad(0x140064);
    back = InitEspriteSlot(backAnim, 0, 1);
    espPriSet(back, 0x4BA);
    espScaleSet(back, 10.0f, 8.0f);
    espPosSet(back, 160, 120);
    espColorSet(back, 0, 0, 0);
    espTPLvlSet(back, 0);
    espDispOff(back);
    barAnim = espFileLoad(0x150001);
    bar = InitEspriteSlot(barAnim, 0, 1);
    espPriSet(bar, 0x258);
    espPosSet(bar, 160, 204);
    espTPLvlSet(bar, 0);
    espDispOff(bar);
    win = HuWinCreate(48, 187, 224, 42, 0, 12);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0);
    HuWinPriSet(win, 1);
    HuWinMesPalSet(win, 2, 0xFF, 0, 0);
    HuWinMesPalSet(win, 4, 0, 0x90, 0);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 6, 0xFF, 0xAD, 0);
    HuWinMesPalFirstSet(win, 0x40, 0x40, 0x40);
    HuWinBGColSet(win, 0, 0, 0);
    HuWinMesColSet(win, 7);
    HuWinMesTPLvlSet(win, 0xFF);
    pos[0].x = 25;
    pos[1].x = 295;
    pos[0].y = pos[1].y = 130;
    arrowAnim = espFileLoad(0x150003);
    for (i = 0; i < 2; i++) {
        arrow[i] = InitEspriteSlot(arrowAnim, 0, 1);
        espPriSet(arrow[i], 0x64);
        espPosSet(arrow[i], pos[i].x, pos[i].y);
        espTPLvlSet(arrow[i], 0);
        espDispOff(arrow[i]);
    }
    espAttrSet(arrow[1], 1);
    if (*result < 0) {
        index = GwStory.unk1;
    } else {
        index = *result;
    }
    process = MgStoryResultCreate(0, index);
    HuPrcVSleep();
    MgStoryResultParamSet(process, 1);
    espDispOn(bar);
    espDispOn(arrow[0]);
    espDispOn(arrow[1]);
    espDispOn(back);
    for (i = 0; i <= 256; i += 36) {
        espTPLvlSet(bar, i);
        espTPLvlSet(arrow[0], i);
        espTPLvlSet(arrow[1], i);
        if (i <= 128) {
            espTPLvlSet(back, i);
        }
        HuPrcVSleep();
    }
    HuWinMesSet(win, 0x6125, -1, -1);
    HuPrcVSleep();
    side = 0;
    angle = 0;
    speed = 0;
    while (1) {
        if (D_800D5558_main[D_800EBAF0_minigame] & 0x4000) {
            HuAudFXPlay(4);
            *result = -2;
            break;
        }
        if (D_800D5558_main[D_800EBAF0_minigame] & 0x1000) {
            HuAudFXPlay(2);
            *result = -1;
            break;
        }
        if (MgStoryResultParamGet(process) == 0) {
            if ((D_800D5558_main[D_800EBAF0_minigame] & 0x100) || D_800CBB6E_main[D_800EBAF0_minigame] > 30) {
                HuAudFXPlay(1);
                MgStoryResultParamSet(process, 3);
                angle = 180;
                speed = -22;
                side = 1;
            } else if ((D_800D5558_main[D_800EBAF0_minigame] & 0x200) || D_800CBB6E_main[D_800EBAF0_minigame] < -30) {
                HuAudFXPlay(1);
                MgStoryResultParamSet(process, 4);
                angle = 180;
                speed = 22;
                side = 0;
            }
        }
        if (speed != 0) {
            angle += speed;
            if (angle < 0 || angle > 360) {
                speed = 0;
                espPosSet(arrow[0], pos[0].x, pos[0].y);
                espPosSet(arrow[1], pos[1].x, pos[1].y);
            } else {
                offset = sindf(angle) * 8.0f;
                espPosSet(arrow[side], pos[side].x + offset, pos[side].y);
            }
        }
        HuPrcVSleep();
    }
    MgStoryResultParamSet(process, 2);
    HuWinMesClear(win);
    for (i = 256; i >= 0; i -= 36) {
        espTPLvlSet(bar, i);
        espTPLvlSet(arrow[0], i);
        espTPLvlSet(arrow[1], i);
        if (i <= 128) {
            espTPLvlSet(back, i);
        }
        HuPrcVSleep();
    }
    espDispOff(bar);
    espDispOff(arrow[0]);
    espDispOff(arrow[1]);
    espDispOff(back);
    MgStoryResultWait(process, 0);
    MgStoryResultKill(process);
    espKill(back);
    espKill(bar);
    espKill(arrow[0]);
    espKill(arrow[1]);
    HuSprKill(backAnim);
    HuSprKill(barAnim);
    HuSprKill(arrowAnim);
    HuWinKill(win);
    omDelPrcObj(NULL);
    *result = -3;
    while (1) {
        HuPrcVSleep();
    }
}

// Sets up the players and jumps to the next overlay.
void MgStoryNextGoto(void) {
    s32 overlay;
    s16 event;
    s32 stat;
    s16 count;
    s32 group;
    s16 swapF;
    s32 i;
    GW_PLAYER *player0;
    GW_PLAYER *player;
    GW_PLAYER *tmp;

    switch (D_800EBAF4_minigame[GwStory.unk0]) {
        case 0:
            _ClearFlag(0x28);
            _ClearFlag(0);
            _SetFlag(0x1B);
            stat = 0x92;
            overlay = 0x47;
            event = 0;
            count = 4;
            group = 0;
            break;
        case 1:
            _ClearFlag(0x28);
            _ClearFlag(0);
            stat = 0x4090;
            overlay = 0x5A;
            event = 0;
            count = 2;
            group = 5;
            break;
        case 2:
        default:
            stat = 0x92;
            overlay = 0x70;
            event = 0;
            omOvlHisChg(-1, 0x70, 0, 0x92);
            GwSystem.minigame_index = 0x42;
            GwSystem.show_minigame_explanations = 0;
            GwPlayer[0].group = 0;
            GwPlayer[0].chr = GwStory.unk1;
            GwPlayer[0].cpu_difficulty = GwStory.unk2;
            for (i = 1; i < 4; i++) {
                GwPlayer[i].group = 1;
                GwPlayer[i].cpu_difficulty = GwStory.unk2;
                GwPlayer[i].chr = 6;
            }
            count = 2;
            group = 0;
            break;
    }
    swapF = 1;
    for (i = 0; i < count; i++) {
        GwPlayer[i].star = group;
        GwPlayer[i].coin = 0;
        if (GwPlayer[i].chr == GwStory.unk1) {
            GwPlayer[i].stat = 0;
            if (swapF) {
                swapF = 0;
                if (i != 0) {
                    player = &GwPlayer[i];
                    player0 = &GwPlayer[0];
                    tmp = HuMemAllocTag(sizeof(GW_PLAYER), 0x7918);
                    *tmp = *player0;
                    *player0 = *player;
                    *player = *tmp;
                    HuMemFree(tmp);
                }
            }
        } else {
            GwPlayer[i].stat = 1;
        }
    }
    omOvlHisChg(0, 0x7D, 0, 0x4090);
    omovlhisidx++;
    omOvlGotoEx(overlay, event, stat);
}
