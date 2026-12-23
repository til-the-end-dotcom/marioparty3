// Game messages: the large animated words on screen (START, FINISH, WINNER, DRAW, the timer and so
// on). There are 8 message slots (gMesData). GMesCreate fills a slot, GMesExec runs one handler per
// frame for each, chosen by mesNo (GMES_MES_* in game/gamemes.h). A handler returns 0 when its
// message is over. In a handler, frame counts frames, step is usually its current step, duration is
// how long it stays and x/y are its position. stat 4 or gMesCloseF makes it finish at once. Letters
// are sprites loaded once and reused.

#include "game/gamemes.h"
#include "game/audio.h"
#include "game/gamework_data.h"
#include "game/sprite.h"
#include "game/data.h"
#include "gcc/string.h"
#include "stdarg.h"
#include "include_asm.h"

f32 sindf(f32);
void *HuMemMemoryAllocPerm(u32 size);
void HuMemMemoryFreePerm(void *ptr);

extern Gfx *gMainGfxPos;
extern s8 HmfPauseF;

typedef struct {
    /* 0x00 */ u8 mesNo;
    /* 0x01 */ u8 stat;
    /* 0x02 */ s8 unk02;
    /* 0x03 */ u8 tpLvl;
    /* 0x04 */ s16 frame;
    /* 0x06 */ s16 duration;
    /* 0x08 */ s16 step;
    /* 0x0A */ s16 work;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s16 strGId[16];
    /* 0x40 */ s16 strSprId[16];
    /* 0x60 */ f32 x;
    /* 0x64 */ f32 y;
    /* 0x68 */ f32 scaleX;
    /* 0x6C */ f32 scaleY;
    /* 0x70 */ f32 angle;
} GAMEMES; // Size 0x74

s32 GMesStartAExec(GAMEMES *gMes, Gfx **);
s32 GMesStartBExec(GAMEMES *gMes, Gfx **);
s32 GMesStartCExec(GAMEMES *gMes, Gfx **);
s32 GMesStart3Exec(GAMEMES *gMes, Gfx **);
s32 GMesStart4Exec(GAMEMES *gMes, Gfx **);
s32 GMesStart5Exec(GAMEMES *gMes, Gfx **);
s32 GMesMgStartExec(GAMEMES *gMes, Gfx **);
s32 GMesStart7Exec(GAMEMES *gMes, Gfx **);
s32 GMesStart8Exec(GAMEMES *gMes, Gfx **);
s32 GMesStart9Exec(GAMEMES *gMes, Gfx **);
s32 GMesStart10Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinishAExec(GAMEMES *gMes, Gfx **);
s32 GMesFinishBExec(GAMEMES *gMes, Gfx **);
s32 GMesFinish13Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish14Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish15Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish16Exec(GAMEMES *gMes, Gfx **);
s32 GMesMgFinishExec(GAMEMES *gMes, Gfx **);
s32 GMesFinish18Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish19Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish20Exec(GAMEMES *gMes, Gfx **);
s32 GMesFinish21Exec(GAMEMES *gMes, Gfx **);
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **);
s32 GMesLoserExec(GAMEMES *gMes, Gfx **);
s32 GMesTextZoomExec(GAMEMES *gMes, Gfx **);
s32 GMesTextExec(GAMEMES *gMes, Gfx **);
s32 GMesTimerExec(GAMEMES *gMes, Gfx **);
s32 GMesRecordExec(GAMEMES *gMes, Gfx **);
s32 GMesTimeUpExec(GAMEMES *gMes, Gfx **);
s32 GMesGoalExec(GAMEMES *gMes, Gfx **);
s32 GMesGameOverExec(GAMEMES *gMes, Gfx **);
s32 GMesReadyGoExec(GAMEMES *gMes, Gfx **);
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **);
s32 GMesDrawExec(GAMEMES *gMes, Gfx **);
s32 GMesWinners3Exec(GAMEMES *gMes, Gfx **);
s32 GMesWinners4Exec(GAMEMES *gMes, Gfx **);
s32 GMesGotItemExec(GAMEMES *gMes, Gfx **);
s32 GMesGotItemBExec(GAMEMES *gMes, Gfx **);
s32 GMesWinnerYGet(void);
s32 GMesWinners3YOfsGet(void);

extern s8 D_800B1A50_main;
extern u8 gMesCloseF;
extern u8 gMesSprKeepF;
extern s8 gMesTimerId;
extern s16 gMesWaitTimer;
extern s16 D_800B1A58_main[];
extern s16 D_800B1A70_main[];
extern s16 GMesLowerGlyphTbl[];
extern s16 GMesUpperGlyphTbl[];
extern s16 GMesUpperAltGlyphTbl[];
extern s16 GMesSymbolGlyphTbl[];
extern s16 GMesSymbolAltGlyphTbl[];
extern s16 GMesKanaGlyphTbl[];
extern GAMEMES gMesData[];
extern s32 omovl;
extern u16 omSysExitReq;
u16 GMesCharConvert(u16);
s16 GMesStrCreate(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y);
s32 GMesPictureExec(GAMEMES *gMes, s32, s32);

// Return the current minigame number.
s32 GMesMgIndexGet(void) {
    return GwSystem.minigame_index;
}

// Clear the message slots and mark every cached letter sprite as not loaded.
void GMesInit(void) {
    s16 i;

    D_800B1A50_main = 0;
    for (i = 0; i < 8; i++) {
        gMesData[i].mesNo = 0;
    }
    for (i = 0; i < 9; i++) {
        D_800B1A58_main[i] = D_800B1A70_main[i] = -1;
    }
    for (i = 0; i < 27; i++) {
        GMesLowerGlyphTbl[i] = GMesUpperGlyphTbl[i] = GMesUpperAltGlyphTbl[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        GMesSymbolGlyphTbl[i] = GMesSymbolAltGlyphTbl[i] = -1;
    }
    for (i = 0; i < 37; i++) {
        GMesKanaGlyphTbl[i] = -1;
    }
    gMesCloseF = FALSE;
    gMesTimerId = -1;
    gMesSprKeepF = 0;
}

// Run every active message for one frame. When the last one ends, the letter sprites are freed.
void GMesExec(Gfx **gfx) {
    s16 result = FALSE;
    s16 i, j;

    if (HmfPauseF != 0 && !gMesCloseF) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (gMesData[i].stat != GMES_STAT_NONE) {
            GAMEMES *gMes = &gMesData[i];

            switch (gMes->mesNo) {
                case GMES_MES_0:
                    result = GMesStartAExec(gMes, gfx);
                    break;
                case GMES_MES_1:
                    result = GMesStartBExec(gMes, gfx);
                    break;
                case GMES_MES_2:
                    result = GMesStartCExec(gMes, gfx);
                    break;
                case GMES_MES_3:
                    result = GMesStart3Exec(gMes, gfx);
                    break;
                case GMES_MES_4:
                    result = GMesStart4Exec(gMes, gfx);
                    break;
                case GMES_MES_5:
                    result = GMesStart5Exec(gMes, gfx);
                    break;
                case GMES_MES_MG_START:
                    result = GMesMgStartExec(gMes, gfx);
                    break;
                case GMES_MES_7:
                    result = GMesStart7Exec(gMes, gfx);
                    break;
                case GMES_MES_8:
                    result = GMesStart8Exec(gMes, gfx);
                    break;
                case GMES_MES_9:
                    result = GMesStart9Exec(gMes, gfx);
                    break;
                case GMES_MES_10:
                    result = GMesStart10Exec(gMes, gfx);
                    break;
                case GMES_MES_11:
                    result = GMesFinishAExec(gMes, gfx);
                    break;
                case GMES_MES_12:
                    result = GMesFinishBExec(gMes, gfx);
                    break;
                case GMES_MES_13:
                    result = GMesFinish13Exec(gMes, gfx);
                    break;
                case GMES_MES_14:
                    result = GMesFinish14Exec(gMes, gfx);
                    break;
                case GMES_MES_15:
                    result = GMesFinish15Exec(gMes, gfx);
                    break;
                case GMES_MES_16:
                    result = GMesFinish16Exec(gMes, gfx);
                    break;
                case GMES_MES_MG_FINISH:
                    result = GMesMgFinishExec(gMes, gfx);
                    break;
                case GMES_MES_18:
                    result = GMesFinish18Exec(gMes, gfx);
                    break;
                case GMES_MES_19:
                    result = GMesFinish19Exec(gMes, gfx);
                    break;
                case GMES_MES_20:
                    result = GMesFinish20Exec(gMes, gfx);
                    break;
                case GMES_MES_21:
                    result = GMesFinish21Exec(gMes, gfx);
                    break;
                case GMES_MES_MG_LOSER:
                    result = GMesLoserExec(gMes, gfx);
                    break;
                case GMES_MES_24:
                    result = GMesTextZoomExec(gMes, gfx);
                    break;
                case GMES_MES_25:
                    result = GMesTextExec(gMes, gfx);
                    break;
                case GMES_MES_TIMER:
                    result = GMesTimerExec(gMes, gfx);
                    break;
                case GMES_MES_MG_RECORD:
                    result = GMesRecordExec(gMes, gfx);
                    break;
                case GMES_MES_31:
                    result = GMesTimeUpExec(gMes, gfx);
                    break;
                case GMES_MES_33:
                    result = GMesGoalExec(gMes, gfx);
                    break;
                case GMES_MES_29:
                    result = GMesGameOverExec(gMes, gfx);
                    break;
                case GMES_MES_28:
                    result = GMesReadyGoExec(gMes, gfx);
                    break;
                case GMES_MES_MG_DRAW:
                    result = GMesDrawExec(gMes, gfx);
                    break;
                case GMES_MES_MG_WINNER:
                    result = GMesWinnerExec(gMes, gfx);
                    break;
                case GMES_MES_MG_WINNERS_2:
                    result = GMesWinners2Exec(gMes, gfx);
                    break;
                case GMES_MES_MG_WINNERS_3:
                    result = GMesWinners3Exec(gMes, gfx);
                    break;
                case GMES_MES_MG_WINNERS_4:
                    result = GMesWinners4Exec(gMes, gfx);
                    break;
                case GMES_MES_36:
                    result = GMesGotItemExec(gMes, gfx);
                    break;
                case GMES_MES_37:
                    result = GMesGotItemBExec(gMes, gfx);
                    break;
            }
            gMes->frame++;
            if (gMes->frame >= 0x4000) {
                gMes->frame = 0x2000;
            }
            if (result == FALSE) {
                gMes->stat = GMES_STAT_NONE;
                if (gMesSprKeepF == 0) {
                    for (j = 0; j < GMES_MAX; j++) {
                        if (gMesData[j].stat != GMES_STAT_NONE && gMesData[j].mesNo != GMES_MES_TIMER) {
                            break;
                        }
                    }
                    if (j == GMES_MAX) {
                        GMesGlyphKill();
                    }
                }
            }
        }
    }
}

// Start a message of type mesNo; the extra arguments depend on the type. Returns the slot, or
// GMES_ID_NONE.
s16 GMesCreate(s16 mesNo, ...) {
    GAMEMES *gMes;
    va_list args;
    s32 chr;
    s16 mesId;
    s16 i;

    va_start(args, mesNo);
    for (mesId = 0; mesId < GMES_MAX; mesId++) {
        if (gMesData[mesId].stat == GMES_STAT_NONE) {
            break;
        }
    }
    if (mesId == GMES_MAX) {
        return GMES_ID_NONE;
    }
    gMes = &gMesData[mesId];
    gMes->stat = GMES_STAT_EXIST;
    gMes->mesNo = mesNo;
    gMes->frame = 0;
    gMes->x = 160.0f;
    gMes->y = 120.0f;
    gMes->scaleY = 1.0f;
    gMes->scaleX = 1.0f;
    gMes->angle = 0;
    gMes->tpLvl = 0xFF;
    gMes->duration = 0x3C;
    gMes->unk0E = 0;
    gMes->unk0C = 0;
    gMes->work = 0;
    gMes->step = 0;
    gMes->unk10 = gMes->unk14 = 0.0f;
    for (i = 0; i < GMES_STRMAX; i++) {
        gMes->strSprId[i] = gMes->strGId[i] = HUSPR_NONE;
    }
    switch (mesNo) {
        case GMES_MES_0:
        case GMES_MES_1:
        case GMES_MES_2:
        case GMES_MES_11:
        case GMES_MES_12:
        case GMES_MES_13:
        case GMES_MES_31:
        case GMES_MES_33:
            gMes->duration = 0x2D;
            break;
        case GMES_MES_MG_DRAW:
            gMes->duration = 0x82;
            break;
        case GMES_MES_MG_RECORD:
            gMes->x = 160.0f;
            gMes->y = 180.0f;
            break;
        case GMES_MES_MG_WINNER:
            gMes->unk0E = chr = va_arg(args, s32);
            gMes->y = GMesWinnerYGet();
            gMes->duration = 0x78;
            break;
        case GMES_MES_29:
        case GMES_MES_36:
        case GMES_MES_37:
            gMes->duration = 0x78;
            break;
        case GMES_MES_MG_LOSER:
            gMes->unk0E = chr = va_arg(args, s32);
            break;
        case GMES_MES_24:
        case GMES_MES_25:
            gMes->unk1C = va_arg(args, s32);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->scaleX = va_arg(args, f64);
            gMes->scaleY = va_arg(args, f64);
            gMes->unk02 = va_arg(args, s32);
            break;
        case GMES_MES_TIMER:
            gMesTimerId = mesId;
            gMes->step = va_arg(args, s32);
            gMes->x = va_arg(args, s32);
            gMes->y = va_arg(args, s32);
            gMes->x = 160.0f;
            gMes->y = 28.0f;
            break;
        case GMES_MES_MG_WINNERS_2:
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            gMes->duration = 0x78;
            break;
        case GMES_MES_MG_WINNERS_3:
            gMes->work = chr = va_arg(args, s32);
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            gMes->y = GMesWinners3YOfsGet();
            gMes->duration = 0x78;
            break;
        case GMES_MES_MG_WINNERS_4:
            gMes->step = chr = va_arg(args, s32);
            gMes->work = chr = va_arg(args, s32);
            gMes->unk0C = chr = va_arg(args, s32);
            gMes->unk0E = chr = va_arg(args, s32);
            gMes->duration = 0x78;
            break;
    }
    gMesWaitTimer = 0x5A;
    va_end(args);
    return mesId;
}

// OR of the states of all messages except the timer.
s32 GMesStatGet(void) {
    s16 stat;
    s16 i;

    for (i = 0, stat = GMES_STAT_NONE; i < GMES_MAX; i++) {
        if (gMesData[i].mesNo != GMES_MES_TIMER) {
            stat |= gMesData[i].stat;
        }
    }
    return stat;
}

// State of one message.
u8 GMesStatGetId(s16 mesId) {
    return gMesData[mesId].stat;
}

// Set how long a message stays; -1 means as long as possible.
void GMesDurationSet(s16 mesId, s16 frames) {
    if (frames == -1) {
        frames = 0x7FFF;
    }
    gMesData[mesId].duration = frames;
}

// Set a message's position.
void GMesPosSet(s16 mesId, f32 x, f32 y) {
    gMesData[mesId].x = x;
    gMesData[mesId].y = y;
}

// Ask a message to end.
void GMesKill(s16 mesId) {
    if (gMesData[mesId].stat != 0) {
        gMesData[mesId].stat = 4;
    }
}

// End every message now.
void GMesClose(void) {
    gMesTimerId = -1;
    gMesCloseF = TRUE;
    GMesExec(&gMainGfxPos);
    gMesCloseF = FALSE;
    GMesGlyphKill();
    gMesSprKeepF = 0;
}

// Returns 1 while the game should still wait: it is paused, practice mode is being quit, a message
// is running, or the short delay after it has not passed.
s32 GMesBusyCheck(void) {
    s32 stat;

    if (HmfPauseF != 0) {
        return 1;
    }
    if (omSysExitReq != 0) {
        return 1;
    }
    stat = GMesStatGet();
    if (stat == 0 || (stat & 2)) {
        if (--gMesWaitTimer < 0) {
            return 0;
        }
    }
    return 1;
}

// Set the delay, in frames, used by GMesBusyCheck.
void GMesDelaySet(s16 frames) {
    gMesWaitTimer = frames;
}

// Free the cached letter sprites, keeping the digits while a timer is shown.
void GMesGlyphKill(void) {
    s16 i;

    for (i = 0; i < 9; i++) {
        if (i == 2 && gMesTimerId != -1) {
            continue;
        }
        if (D_800B1A58_main[i] != -1) {
            HuSprKill(D_800B1A58_main[i]);
        }
        if (D_800B1A70_main[i] != -1) {
            HuSprKill(D_800B1A70_main[i]);
        }
        D_800B1A58_main[i] = D_800B1A70_main[i] = -1;
    }
    for (i = 0; i < 27; i++) {
        if (GMesLowerGlyphTbl[i] != -1) {
            HuSprKill(GMesLowerGlyphTbl[i]);
        }
        if (GMesUpperGlyphTbl[i] != -1) {
            HuSprKill(GMesUpperGlyphTbl[i]);
        }
        if (GMesUpperAltGlyphTbl[i] != -1) {
            HuSprKill(GMesUpperAltGlyphTbl[i]);
        }
        GMesLowerGlyphTbl[i] = GMesUpperGlyphTbl[i] = GMesUpperAltGlyphTbl[i] = -1;
    }
    for (i = 0; i < 16; i++) {
        if (GMesSymbolGlyphTbl[i] != -1) {
            HuSprKill(GMesSymbolGlyphTbl[i]);
        }
        if (GMesSymbolAltGlyphTbl[i] != -1) {
            HuSprKill(GMesSymbolAltGlyphTbl[i]);
        }
        GMesSymbolGlyphTbl[i] = GMesSymbolAltGlyphTbl[i] = -1;
    }
    for (i = 0; i < 37; i++) {
        if (GMesKanaGlyphTbl[i] != -1) {
            HuSprKill(GMesKanaGlyphTbl[i]);
        }
        GMesKanaGlyphTbl[i] = -1;
    }
}

// Free the sprite groups of one message.
void GMesSprKill(GAMEMES *gMes) {
    s16 i;

    for (i = 0; i < 16; i++) {
        if (gMes->strGId[i] != -1) {
            HuSprGrpKill(gMes->strGId[i]);
        }
        if (gMes->strSprId[i] != -1) {
            HuSprKill(gMes->strSprId[i]);
        }
    }
}

typedef struct HuGMesFx {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 startX;
    /* 0x0C */ f32 startY;
    /* 0x10 */ f32 endX;
    /* 0x14 */ f32 endY;
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ f32 scaleX;
    /* 0x24 */ f32 scaleY;
    /* 0x28 */ f32 angle;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 alpha;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u32 time;
} HuGMesFx; // size 0x3C

extern HuGMesFx gMesFxData[];
extern u16 omPauseEnableF;
extern u8 omPauseDisableF;

const char GMesStartStr[] = "START";

extern const char GMesStartStr[];
void GMesStartHook(s32 unused);

// Type 0, "START": the letters open vertically, hold, then close.
s32 GMesStartAExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n = 5;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, GMesStartStr, 1, -1, -1);
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 0.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
            }
            gMes->step = 1;
            break;
        case 1:
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, gMes->frame * 0.05f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->frame * 12);
            }
            if (gMes->frame >= 20) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 3;
                gMes->work = 0;
            }
            break;
        case 3:
            gMes->stat = 2;
            gMes->work += 6;
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, cosdf(gMes->work));
            }
            if (gMes->frame >= gMes->duration) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            omPauseEnableF = 1;
            ret = 0;
            break;
    }
    if (gMes->frame == 10) {
        HuAudFXPlay(0x251);
    }
    if (gMes->frame == 38) {
        GMesStartHook(GMesMgIndexGet());
    }
    return ret;
}

// Type 1, another "START" animation.
s32 GMesStartBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = GMesStartStr;

    n = strlen(str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str, 1, -1, -1);
            gMes->scaleY = gMes->scaleX = 0.3f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->tpLvl = 0;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->step = 1;
            gMes->work = 0;
            gMes->unk0C = 0;
            gMes->unk0E = 9;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->scaleX = gMes->unk10 + 0.3f;
            gMes->scaleY = gMes->unk10 + 0.3f;
            gMes->y = 120.0f - sindf(gMes->work) * 20.0f;
            gMes->tpLvl += 12;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->work += gMes->unk0E;
            gMes->unk0C += 4;
            gMes->unk10 += 0.035f;
            if (gMes->frame >= 20) {
                gMes->step = 2;
                HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            break;
        case 2:
            gMes->stat = 2;
            if (gMes->frame >= gMes->duration) {
                gMes->step = 3;
            }
            break;
        case 3:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            omPauseEnableF = 1;
            ret = 0;
            break;
    }
    if (gMes->frame == 10) {
        HuAudFXPlay(0x251);
    }
    if (gMes->frame == 38) {
        GMesStartHook(GMesMgIndexGet());
    }
    return ret;
}

// Type 2, another "START" animation.
s32 GMesStartCExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    char *str = GMesStartStr;

    n = strlen(str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str, 1, -1, -1);
            gMes->scaleY = gMes->scaleX = 0.3f;
            gMes->x = 160.0f;
            gMes->y = 40.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, 40);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
            }
            gMes->step = 1;
            gMes->work = 0;
            gMes->unk0C = 0;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            gMes->scaleX = gMes->unk10 + 0.3f;
            gMes->scaleY = gMes->unk10 + 0.3f;
            gMes->x = 160.0f;
            gMes->y += gMes->unk14;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, sindf(gMes->unk0C) * 255.0f);
            }
            gMes->unk0C += 6;
            gMes->unk10 += 0.046666667f;
            gMes->unk14 += 0.8f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->unk14 = -5.0f;
                HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
                for (i = 0; i < n; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->y += gMes->unk14;
            gMes->unk14 += 1.5f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->unk14 = -3.0f;
                HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
                gMes->step = 3;
            }
            break;
        case 3:
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->y += gMes->unk14;
            gMes->unk14 += 1.5f;
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                HuSprPosSet(gMes->strGId[0], 0, gMes->x, 120);
                gMes->step = 4;
            }
            break;
        case 4:
            gMes->stat = 2;
            if (gMes->frame >= gMes->duration) {
                gMes->step = 5;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            omPauseEnableF = 1;
            ret = 0;
            break;
    }
    if (gMes->frame == 10) {
        HuAudFXPlay(0x251);
    }
    if (gMes->frame == 38) {
        GMesStartHook(GMesMgIndexGet());
    }
    return ret;
}

extern const char GMesStartStr[];
void GMesStartHook(s32 unused);

// Shared part of the START types 3 to 10: build the word, reset the per-letter effect data, play
// the sound and clean up at the end.
s32 GMesStartCommon(GAMEMES *gMes) {
    HuGMesFx *fx;
    s32 i;
    s32 ret;
    s32 n = 5;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 6;
    }
    ret = 1;
    switch (gMes->step) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 0:
            for (i = 0; i < 32; i++) {
                fx = &gMesFxData[i];
                fx->x = fx->y = fx->velX = fx->velY = fx->angle = fx->unk2C = 0.0f;
                fx->scaleX = fx->scaleY = 1.0f;
                fx->alpha = 0x80;
                fx->unk34 = 0;
                fx->time = 0;
            }
            GMesStrCreate(gMes, GMesStartStr, 1, -1, -1);
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
            }
            gMes->duration = gMes->frame = gMes->work = gMes->unk0C = gMes->unk0E = 0;
            gMes->x = gMes->y = 0.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            gMes->angle = 0.0f;
            gMes->unk1C = 0;
            break;
        case 6:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            omPauseEnableF = 1;
            ret = 0;
            break;
    }
    if (gMes->frame == 60) {
        HuAudFXPlay(0x251);
    }
    if (gMes->frame == 80) {
        GMesStartHook(GMesMgIndexGet());
    }
    return ret;
}

// Type 3, a "START" animation.
s32 GMesStart3Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n = 5;
    f32 scale;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->angle = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                HuSprAttrSet(gMes->strGId[0], i + 1, 2);
            }
            gMes->step = 1;
            break;
        case 1:
            fx = gMesFxData;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else if (gMes->frame >= 11) {
                fx->angle += 18.0f;
                if (fx->angle > 360.0f) {
                    fx->angle -= 360.0f;
                }
                scale = cosdf(fx->angle);
                if (scale < 0.0f) {
                    scale = -scale;
                    for (i = 0; i < n; i++) {
                        HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, scale);
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, scale);
                    }
                }
            } else {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            for (i = 0; i < n; i++) {
                HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

extern f32 gMesStart4PosTbl[][2];

// Type 4, a "START" animation.
s32 GMesStart4Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    f32 t;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    n = 5;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->startX = fx->x = gMesStart4PosTbl[i][0];
                fx->startY = fx->y = gMesStart4PosTbl[i][1];
                fx->endX = i * 22 - (n - 1) * 11;
                fx->endY = 0.0f;
                fx->angle = fx->unk2C = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            gMes->unk0C = 0;
            gMes->work = 0;
            break;
        case 1:
            if (gMes->frame >= 61) {
                gMes->step = 2;
                gMes->unk0C = 0;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    t = 0.0f;
                    if (gMes->frame > (30.0f / n) * i) {
                        if (fx->time > 30) {
                            t = 1.0f;
                        } else {
                            t = fx->time * (1.0f / 30.0f);
                            fx->time++;
                        }
                    }
                    fx->x = t * (fx->endX - fx->startX) + fx->startX;
                    fx->y = t * (fx->endY - fx->startY) + fx->startY;
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 5, a "START" animation.
s32 GMesStart5Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    n = 5;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                fx->angle = fx->unk2C = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                HuSprAttrSet(gMes->strGId[0], i + 1, 2);
            }
            gMes->step = 1;
            gMes->unk0E = 0;
            gMes->unk0C = 0;
            gMes->work = 0;
            break;
        case 1:
            if (gMes->frame >= 61) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else if (gMes->frame >= 11) {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    if (gMes->frame - 10 > (50.0f / n) * i) {
                        if (fx->time > 50.0f / n) {
                            scale = 1.0f;
                            fx->angle = 0.0f;
                        } else {
                            fx->time++;
                            fx->angle += 18.0f;
                            if (fx->angle > 360.0f) {
                                fx->angle -= 360.0f;
                            }
                            scale = cosdf(fx->angle);
                        }
                    } else {
                        fx->time = 0;
                        fx->angle = 180.0f;
                        scale = -1.0f;
                    }
                    if (scale < 0.0f) {
                        scale = -scale;
                        HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, scale);
                    } else {
                        HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, scale);
                    }
                }
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->time = 0;
                    HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 6 (GMES_MES_MG_START), the minigame "START".
s32 GMesMgStartExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    n = 5;
    switch (gMes->step) {
        case 0:
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 0.3f, 0.3f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0x80);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->frame >= 61) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else if (gMes->frame >= 39) {
                scale = 1.0f;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            } else if (gMes->frame >= 31) {
                scale = 1.5f - (gMes->frame - 30.0f) * 0.5f * 0.125f;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            } else if (gMes->frame >= 11) {
                scale = (gMes->frame - 10) * 1.2f * 0.05f + 0.3f;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            } else {
                scale = 0.3f;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            }
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 7, a "START" animation.
s32 GMesStart7Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    n = 5;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = -120.0f - i * (0.2f * 36);
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->frame >= 61) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else if (gMes->work == 0) {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    if (fx->unk34 == 0) {
                        fx->velY += (7.2f / 10);
                        fx->y += fx->velY;
                        if (fx->y > 0.0f) {
                            fx->y = fx->velY = -fx->velY * 0.5f;
                            fx->unk34 = 1;
                        }
                    } else {
                        fx->velY += (7.2f / 10);
                        fx->y += fx->velY;
                        if (fx->y > 0.0f) {
                            fx->y = 0.0f;
                            fx->velY = 0.0f;
                        }
                    }
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 8, a "START" animation.
s32 GMesStart8Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    n = 5;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = i * (0.2f * 36) + 144.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->frame >= 61) {
                gMes->step = 2;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            } else if (gMes->work == 0) {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    if (fx->unk34 == 0) {
                        fx->velY += -(7.2f / 10);
                        fx->y += fx->velY;
                        if (fx->y < 0.0f) {
                            fx->y = fx->velY = fx->velY * 0.5f;
                            fx->unk34 = 1;
                        }
                    } else {
                        fx->velY += (7.2f / 10);
                        fx->y += fx->velY;
                        if (fx->y > 0.0f) {
                            fx->y = 0.0f;
                            fx->velY = 0.0f;
                        }
                    }
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 9, a "START" animation.
s32 GMesStart9Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    f32 x0 = 0.0f;
    f32 y0 = 0.0f;
    f32 x1 = 0.0f;
    f32 y1 = 0.0f;
    f32 rate;
    f32 x;
    f32 y;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    HuGMesFx *fx;

    ret = GMesStartCommon(gMes);
    rate = 1.0f;
    left = 55.0f;
    right = 265.0f;
    top = 12.0f;
    bottom = 228.0f;
    n = 5;
    switch (gMes->step) {
        case 0:
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0x80);
            }
            HuSprPosSet(gMes->strGId[0], 0, 0, 0);
            gMes->step = 1;
            gMes->work = 0;
            gMes->unk0C = 0;
            break;
        case 1:
            if (gMes->work < 4) {
                if (gMes->work == 0) {
                    x0 = left;
                    y0 = top;
                    x1 = right;
                    y1 = (bottom - top) * 0.5f;
                    if (gMes->unk0C < 5) {
                        rate = gMes->unk0C * 0.2f;
                        gMes->unk0C++;
                    } else {
                        gMes->work = 1;
                        gMes->unk0C = 0;
                    }
                } else if (gMes->work == 1) {
                    x0 = right;
                    y0 = (bottom - top) * 0.5f;
                    x1 = (right - left) * 0.5f;
                    y1 = bottom;
                    if (gMes->unk0C < 7) {
                        rate = gMes->unk0C * (1.0f / 7.0f);
                        gMes->unk0C++;
                    } else {
                        gMes->work = 2;
                        gMes->unk0C = 0;
                    }
                } else if (gMes->work == 2) {
                    x0 = (right - left) * 0.5f;
                    y0 = bottom;
                    x1 = left;
                    y1 = 120.0f;
                    if (gMes->unk0C < 8) {
                        rate = gMes->unk0C * 0.125f;
                        gMes->unk0C++;
                    } else {
                        gMes->work = 3;
                        gMes->unk0C = 0;
                    }
                } else if (gMes->work == 3) {
                    x0 = left;
                    y0 = 120.0f;
                    x1 = 160.0f;
                    y1 = 120.0f;
                    if (gMes->unk0C < 10) {
                        rate = gMes->unk0C * 0.1f;
                        gMes->unk0C++;
                    } else {
                        gMes->work = 4;
                        gMes->unk0C = 0;
                    }
                }
                x = (x1 - x0) * rate + x0;
                y = (y1 - y0) * rate + y0;
            } else {
                x = 160.0f;
                y = 120.0f;
                gMes->step = 2;
                gMes->unk0C = 0;
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->alpha = 0xFF;
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, x, y);
            break;
        case 2:
            if (gMes->frame >= 90) {
                gMes->step = 5;
                gMes->work = 0;
            }
            break;
        case 5:
            if (gMes->work < 6) {
                scale = cosdf(gMes->work * 15.0f);
                gMes->work++;
            } else {
                scale = 0.0f;
                gMes->step = 6;
            }
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
            }
            gMes->stat = 2;
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 10: same as type 9.
s32 GMesStart10Exec(GAMEMES *gMes, Gfx **gfx) {
    return GMesStart9Exec(gMes, gfx);
}

// Mark all 16 strings of a message empty, then add the first one.
s16 GMesStrCreateFirst(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gMes->strGId[i] = -1;
        gMes->strSprId[i] = -1;
    }
    return GMesStrCreate(gMes, str, flags, x, y);
}

s16 GMesStrCreateScale(GAMEMES *gMes, const char *, u8, s16, s16, f32, f32);
// Add a string of letter sprites to a message at normal scale. x or y of -1 centers it.
s16 GMesStrCreate(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y) {
    return GMesStrCreateScale(gMes, str, flags, x, y, 1.0f, 1.0f);
}

u32 GMesCharSprGet(u8 *, u8);
s16 HuWinStrLen(u8 *str);

// Add a string as a sprite group, one sprite per letter, spaced by letter kind. Returns the
// string's number.
// Flag 1 selects the large font.
s16 GMesStrCreateScale(GAMEMES *gMes, const char *str, u8 flags, s16 x, s16 y, f32 sx, f32 sy) {
    s16 group;
    s16 i;
    s16 code;
    s16 w;
    s16 width;
    s16 j;
    u8 *p;
    u32 ret;
    s16 n;
    s16 yofs;

    code = -1;
    n = HuWinStrLen((u8 *)str);
    for (i = 0; i < 16; i++) {
        if (gMes->strSprId[i] == -1 && gMes->strGId[i] == -1) {
            break;
        }
    }
    group = gMes->strGId[i] = HuSprGrpCreate(n + 1, 5);
    if (flags & 1) {
        w = 22;
    } else {
        w = 15;
    }
    p = (u8 *)str;
    width = 0;
    for (; *p != 0; p++) {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 0xD0 && *p <= 0xEF)) {
            width += 10;
        } else if (*p == '\\') {
            width += (w == 15) ? 4 : 8;
        } else if (*p == 0x10 || *p == 0x20) {
            width += (w == 15) ? 8 : 11;
        } else {
            width += w;
        }
    }
    if (x == -1) {
        x = -(width / 2) + w * sx / 2.0f;
    } else {
        x = -x * sx;
    }
    if (y == -1) {
        y = 0;
    } else {
        y = -y * sy;
    }
    for (j = 1; *(u8 *)str != 0; j++) {
        ret = GMesCharSprGet((u8 *)str, flags);
        code = ret >> 16;
        HuSprResSet(group, j, code, ret & 0xFF);
        yofs = 0;
        if (*(u8 *)str >= 0xD0) {
            yofs = (*p < 0xF0) ? -2 : 0;
        }
        HuSprPosSet(group, j, x, yofs);
        HuSprAlphaSet(group, j, 0xFF);
        HuSprPriSet(group, j, 5);
        HuSprAttrReset(group, j, 0xFFFF);
        HuSprAttrSet(group, j, 0x1008);
        if ((*(u8 *)str >= 'a' && *(u8 *)str <= 'z') || (*(u8 *)str >= 0xD0 && *(u8 *)str <= 0xEF)) {
            x += 10;
        } else if (*(u8 *)str == '\\') {
            x += (w == 15) ? 8 : 12;
        } else if (*(u8 *)str == 0x10 || *(u8 *)str == 0x20) {
            x += (w == 15) ? 8 : 11;
        } else {
            x = x + w * sx;
        }
        HuSprParentSet(group, j, 0);
        if ((u8)str[1] >= 0x80 && (u8)str[1] <= 0x81) {
            str++;
        }
        str++;
    }
    HuSprResSet(group, 0, code, 0);
    HuSprAttrSet(group, 0, 0x8000);
    HuSprParentSet(group, 0, -1);
    return i;
}

s32 GMesCharKindGet(u8 *str, s32 flag, s32 *out);
s16 GMesSprLoad(s16 fileNum);
s16 GMesGlyphSprGet(u8 c, s32 flag);
extern s16 gMesSymSprId86;
extern s16 gMesSymSprId88;
extern s16 gMesSymSprId89;
extern s16 gMesSymSprId8A;
extern s16 gMesSymSprId8B;
extern s16 gMesSymSprId87;

// Sprite (upper 16 bits) and animation frame (lower 16 bits) for the character at str.
u32 GMesCharSprGet(u8 *str, u8 flags) {
    s32 extra;
    s32 kind;
    u8 c;
    u16 id;
    s16 *p;

    c = str[0];
    extra = 0;
    kind = GMesCharKindGet(str, 0, &extra);
    if (kind == 2) {
        if (flags & 1) {
            p = &gMesSymSprId87;
            if (*p == -1) {
                id = *p = GMesSprLoad(0x87);
            } else {
                id = gMesSymSprId87;
            }
        } else {
            p = &gMesSymSprId86;
            if (*p == -1) {
                id = *p = GMesSprLoad(0x86);
            } else {
                id = gMesSymSprId86;
            }
        }
    } else if (kind == 4) {
        p = &gMesSymSprId88;
        if (*p == -1) {
            id = *p = GMesSprLoad(0x88);
        } else {
            id = gMesSymSprId88;
        }
    } else if (kind == 5) {
        p = &gMesSymSprId89;
        if (*p == -1) {
            id = *p = GMesSprLoad(0x89);
        } else {
            id = gMesSymSprId89;
        }
    } else if (kind == 6) {
        p = &gMesSymSprId8A;
        if (*p == -1) {
            id = *p = GMesSprLoad(0x8A);
        } else {
            id = gMesSymSprId8A;
        }
    } else if (kind == 7) {
        p = &gMesSymSprId8B;
        if (*p == -1) {
            id = *p = GMesSprLoad(0x8B);
        } else {
            id = gMesSymSprId8B;
        }
    } else if (kind == 8) {
        id = GMesGlyphSprGet(c, flags);
    } else if (kind == 0) {
        id = GMesGlyphSprGet(c, flags);
    } else if (kind == 1) {
        id = GMesGlyphSprGet(c, flags);
    } else {
        extra = 0;
        id = GMesGlyphSprGet(c, flags);
    }
    return (id << 16) | extra;
}

extern u8 gMesKanaMarkCodeTbl[];
extern u8 gMesKanaCodeTbl[];

// Classify a character (capital, small, digit, symbol, hiragana, katakana) and give its index in
// that kind.
s32 GMesCharKindGet(u8 *str, s32 flag, s32 *out) {
    u16 c;
    u8 next;
    s32 i;
    s32 v;

    c = str[0];
    next = str[1];
    *out = 0;
    if (c >= 'A' && c <= 'Z') {
        *out = c - 'A';
        return 0;
    }
    if (c >= 'a' && c <= 'z') {
        *out = c - 'a';
        return 1;
    }
    if (c >= '0' && c <= '9') {
        *out = c - '0';
        return 2;
    }
    if (flag == 0) {
        if (c >= 0x86 && c <= 0xBD) {
            if (next >= 0x80 && next <= 0x81) {
                for (i = 0; i < 20; i++) {
                    if (c == gMesKanaMarkCodeTbl[i]) {
                        break;
                    }
                }
                if (next == 0x81) {
                    i += 5;
                }
                *out = i;
                return 5;
            }
            for (i = 0; i < 55; i++) {
                if (c == gMesKanaCodeTbl[i]) {
                    break;
                }
            }
            *out = i;
            return 4;
        }
        if (c >= 0xC6 && c <= 0xFD) {
            c -= 0x40;
            if (next >= 0x80 && next <= 0x81) {
                for (i = 0; i < 20; i++) {
                    if (c == gMesKanaMarkCodeTbl[i]) {
                        break;
                    }
                }
                if (next == 0x81) {
                    i += 5;
                }
                *out = i;
                return 7;
            }
            for (i = 0; i < 55; i++) {
                if (c == gMesKanaCodeTbl[i]) {
                    break;
                }
            }
            *out = i;
            return 6;
        }
    } else {
        if (c >= 0x90 && c <= 0xAF) {
            return 8;
        }
        if (c >= 0xD0 && c <= 0xEF) {
            return 8;
        }
    }
    switch (c) {
        case 0x7D:
            *out = 6;
            break;
        case 0x82:
            *out = 10;
            break;
        case 0x85:
            *out = 7;
            break;
        case 0xC2:
            *out = 1;
            break;
        case 0xC4:
            *out = 1;
            break;
        case 0xC6:
            *out = 8;
            break;
        case 0x5C:
            *out = 5;
            break;
        case 0x84:
            *out = 2;
            break;
        case 0xC3:
            *out = 3;
            break;
        case 0xC5:
            *out = 3;
            break;
        case 0xC7:
            *out = 9;
            break;
        case 0x3D:
            *out = 4;
            break;
    }
    return 3;
}

// Width of one character, written to width.
s32 GMesCharWidthGet(u8 *str, s32 isAltSet, u16 flags, s32 *width) {
    u16 c = str[0];
    u8 c1 = str[1];
    s32 w;

    w = 15;
    if (flags & 1) {
        w = 22;
    }
    *width = w;
    if (c >= 'A' && c <= 'Z') {
        *width = w;
        return 0;
    }
    if (c >= 'a' && c <= 'z') {
        *width = 10;
        return 1;
    }
    if (c >= '0' && c <= '9') {
        *width = w;
        return 2;
    }
    if (isAltSet == 0) {
        if (c >= 0x86 && c <= 0xBD) {
            if (c1 == 0x80 || c1 == 0x81) {
                *width = w;
                return 5;
            }
            *width = w;
            return 4;
        }
        if (c >= 0xC6 && c <= 0xFD) {
            if (c1 == 0x80 || c1 == 0x81) {
                *width = w;
                return 7;
            }
            *width = w;
            return 6;
        }
    } else {
        if ((c >= 0x90 && c <= 0xAF) || (c >= 0xD0 && c <= 0xEF)) {
            *width = w;
            return 8;
        }
    }
    switch (c) {
        case 0x10:
        case 0x20:
            if (flags & 1) {
                *width = 8;
            } else {
                *width = 11;
            }
            break;
        case 0x5C:
            if (str[0] != 0x5C) {
                return 3;
            }
            if (flags & 1) {
                *width = 4;
            } else {
                *width = 8;
            }
            break;
        case 0x3D:
        case 0x7D:
        case 0x80:
        case 0x84:
        case 0x90:
        case 0xA0:
        case 0xB0:
        case 0xC0:
        case 0xD0:
        case 0xFF:
            break;
    }
    return 3;
}

// Load a letter sprite from the message data.
s16 GMesSprLoad(s16 fileNum) {
    void *data = DataReadTemp(fileNum | 0xC0000);
    s16 ret = HuSprResRead(data);

    DataCloseTemp(data);
    return ret;
}

extern s16 GMesLowerGlyphTbl[];
extern s16 GMesUpperGlyphTbl[];
extern s16 GMesUpperAltGlyphTbl[];
extern volatile u8 gMesKanaGlyphCodeTbl[];

// Return the sprite of a letter or symbol, loading it the first time.
s16 GMesGlyphSprGet(u8 c, s32 flag) {
    s16 *p;
    s32 file;
    s32 idx;
    void *data;
    s16 ret;

    idx = 0;
    switch (c) {
        case 0x7D:
            idx = 6;
            break;
        case 0x82:
            idx = 10;
            break;
        case 0x85:
            idx = 7;
            break;
        case 0xC2:
        case 0xC4:
            idx = 1;
            break;
        case 0xC6:
            idx = 8;
            break;
        case 0x5C:
            idx = 5;
            break;
        case 0x84:
            idx = 2;
            break;
        case 0xC3:
            idx = 3;
            break;
        case 0xC5:
            idx = 3;
            break;
        case 0xC7:
            idx = 8;
            break;
        case 0x3D:
            idx = 4;
            break;
    }
    if ((u8)(c - 'A') < 26) {
        if (flag & 1) {
            file = c - 'A' + 0xC003F;
            p = &GMesUpperAltGlyphTbl[c - 'A'];
        } else {
            file = c - 'A' + 0xC0000;
            p = &GMesUpperGlyphTbl[c - 'A'];
        }
    } else if ((u8)(c - 'a') < 26) {
        file = c - 'a' + 0xC0025;
        p = &GMesLowerGlyphTbl[c - 'a'];
    } else if ((u8)(c + 0x70) < 0x20 || (u8)(c + 0x30) < 0x20) {
        for (idx = 0; idx < 36; idx++) {
            if (c == gMesKanaGlyphCodeTbl[idx]) {
                break;
            }
        }
        file = idx + 0xC0061;
        p = &GMesKanaGlyphTbl[idx];
    } else if (flag & 1) {
        file = idx + 0xC0059;
        p = &GMesSymbolAltGlyphTbl[idx];
    } else {
        file = idx + 0xC001A;
        p = &GMesSymbolGlyphTbl[idx];
    }
    if (*p != -1) {
        return *p;
    }
    data = DataReadTemp(file);
    ret = HuSprResRead(data);
    *p = ret;
    DataCloseTemp(data);
    return ret;
}

// Free one message's sprites and the cached letters.
void GMesKillAllSpr(GAMEMES *gMes) {
    GMesSprKill(gMes);
    GMesGlyphKill();
}

// Type 11, a "FINISH" picture (data 0xC0090).
s32 GMesFinishAExec(GAMEMES *gMes, Gfx **gfx) {
    return GMesPictureExec(gMes, 0xC0090, 0x253);
}

// Show a given string with a sound. Over the last 10 frames it shrinks and fades while it hops up
// and falls.
s32 GMesStrExec(GAMEMES *gMes, char *str, s32 seNo) {
    f32 len;
    f32 i;
    f32 t;

    len = strlen(str);
    if (gMes->frame == 0) {
        GMesStrCreate(gMes, str, 1, -1, -1);
        HuSprPosSet(gMes->strGId[0], 0, 160, gMes->y);
        gMes->step = -1000;
        gMes->work = 300;
        HuAudFXPlay(seNo);
        omPauseDisableF = 1;
        omPauseEnableF = 0;
    }
    if (gMes->frame > gMes->duration || gMesCloseF || gMes->stat == 4) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->frame > gMes->duration - 10) {
        gMes->stat = 2;
        t = gMes->frame - (gMes->duration - 10);
        for (i = 0.0f; i < len; i++) {
            HuSprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f - t / 6.0f, 1.8f - t / 6.0f);
            HuSprAlphaSet(gMes->strGId[0], i + 1.0f, 255.0f - t * 25.5f);
        }
        gMes->step += gMes->work;
        gMes->y += gMes->step / 100.0f;
        HuSprPosSet(gMes->strGId[0], 0, 160, gMes->y);
    } else {
        for (i = 0.0f; i < len; i++) {
            HuSprScaleSet(gMes->strGId[0], i + 1.0f, 1.8f, 1.8f);
        }
    }
    return 1;
}

// Animate a two layer word picture from dataNum, with the given sound.
s32 GMesPictureExec(GAMEMES *gMes, s32 dataNum, s32 seNo) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, dataNum);
            HuAudFXPlay(seNo);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->angle = 0.0f;
            gMes->tpLvl = 0xFF;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            HuSprZRotSet(gMes->strGId[0], 0, gMes->angle);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->frame >= 25) {
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->x += 8.0f;
            gMes->y -= 6.0f;
            gMes->scaleY = gMes->scaleX -= 0.06f;
            gMes->tpLvl -= 17;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
            }
            if (gMes->frame > gMes->duration - 10) {
                gMes->stat = 2;
            }
            if (gMes->frame >= 40) {
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            if (gMes->frame >= gMes->duration) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// Type 12, another "FINISH" picture animation.
s32 GMesFinishBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0090);
            HuAudFXPlay(0x253);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, 0xFF);
            }
            gMes->step = 1;
            gMes->work = 0;
            gMes->unk0C = 0;
            gMes->unk0E = 9;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            if (gMes->frame >= 25) {
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->scaleX = 1.0f - gMes->unk10;
            gMes->scaleY = 1.0f - gMes->unk10;
            gMes->x = 160.0f;
            gMes->y = 120.0f - sindf(gMes->work) * 50.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, cosdf(gMes->unk0C) * 255.0f);
            }
            gMes->work += gMes->unk0E;
            gMes->unk0C += 4;
            gMes->unk10 += 0.035f;
            if (gMes->frame > gMes->duration - 10) {
                gMes->stat = 2;
            }
            if (gMes->frame >= gMes->duration) {
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// Type 13, the "FINISH" picture (data 0xC0090), which bounces twice and then shrinks away.
s32 GMesFinish13Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0090);
            HuAudFXPlay(0x253);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->scaleY = gMes->scaleX = 1.0f;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, 0xFF);
            }
            gMes->step = 1;
            break;
        case 1:
            if (gMes->frame >= 10) {
                gMes->step = 2;
                gMes->unk14 = -4.0f;
            }
            break;
        case 2:
            gMes->y += gMes->unk14;
            gMes->unk14 += 1.5f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->unk14 = -6.0f;
                gMes->step = 3;
            }
            break;
        case 3:
            gMes->y += gMes->unk14;
            gMes->unk14 += 1.5f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->y >= 120.0f) {
                gMes->y = 120.0f;
                gMes->unk14 = -10.0f;
                gMes->unk10 = 0.0f;
                gMes->step = 4;
                gMes->work = 0;
                gMes->unk0C = 0;
            }
            break;
        case 4:
            gMes->y += gMes->unk14;
            gMes->unk10 += 0.058333334f;
            gMes->scaleX = 1.0f - gMes->unk10;
            gMes->scaleY = 1.0f - gMes->unk10;
            gMes->unk0C += 7;
            gMes->unk14 += 1.0f;
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, cosdf(gMes->unk0C) * 255.0f);
            }
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            if (gMes->frame > gMes->duration - 10) {
                gMes->stat = 2;
            }
            if (++gMes->work >= 12) {
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
                gMes->step = 5;
            }
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= gMes->duration) {
                gMes->step = 6;
            }
            break;
        case 6:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// Shared part of the FINISH types 14 to 21: build the word, play the sound and clean up at the end.
s32 GMesFinishCommon(GAMEMES *gMes) {
    HuGMesFx *fx;
    s32 i;
    s32 ret;
    s32 n = 6;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 6;
    }
    ret = 1;
    switch (gMes->step) {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 0:
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            for (i = 0; i < 32; i++) {
                fx = &gMesFxData[i];
                fx->x = fx->y = fx->velX = fx->velY = fx->angle = fx->unk2C = 0.0f;
                fx->scaleX = fx->scaleY = 1.0f;
                fx->alpha = 0xFF;
                fx->unk34 = 0;
                fx->time = 0;
            }
            gMes->duration = gMes->frame = gMes->work = gMes->unk0C = gMes->unk0E = 0;
            gMes->x = gMes->y = 0.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            gMes->angle = 0.0f;
            gMes->unk1C = 0;
            GMesStrCreate(gMes, "FINISH", 1, -1, -1);
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 0.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
            }
            break;
        case 6:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame == 0) {
        HuAudFXPlay(0x253);
    }
    return ret;
}

// Type 14, a "FINISH" animation.
s32 GMesFinish14Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 s;
    HuGMesFx *fx;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                fx->angle = fx->unk2C = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->angle += 42.0f;
                    if (fx->angle > 360.0f) {
                        fx->angle -= 360.0f;
                    }
                    s = cosdf(fx->angle);
                    if (s < 0.0f) {
                        s = -s;
                        HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    } else {
                        HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    }
                }
            }
            s = gMes->unk0C / 30.0f;
            if (s > 1.0f) {
                s = 1.0f;
            }
            gMes->unk0C++;
            gMes->x = 160.0f;
            gMes->y = 120.0f - s * 180.0f * s;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            break;
        case 7:
            break;
    }
    return ret;
}

extern f32 gMesFinishPosTbl[][2];

// Type 15, a "FINISH" animation.
s32 GMesFinish15Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 t;
    HuGMesFx *fx;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->startX = fx->x = gMesFinishPosTbl[i][0];
                fx->startY = fx->y = gMesFinishPosTbl[i][1];
                fx->endX = i * 22 - (n - 1) * 11;
                fx->endY = 0.0f;
                fx->angle = fx->unk2C = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->endX, fx->endY);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    t = 0.0f;
                    if (gMes->frame > 20.0f / n * i + 30.0f) {
                        if (fx->time > 20) {
                            t = 1.0f;
                        } else {
                            t = fx->time * 0.05f;
                            fx->time++;
                        }
                    }
                    fx->x = t * (fx->startX - fx->endX) + fx->endX;
                    fx->y = t * (fx->startY - fx->endY) + fx->endY;
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 16, a "FINISH" animation.
s32 GMesFinish16Exec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 s;
    HuGMesFx *fx;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                fx->angle = fx->unk2C = 180.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->angle += 42.0f;
                    if (fx->angle > 360.0f) {
                        fx->angle -= 360.0f;
                    }
                    s = cosdf(fx->angle);
                    if (s < 0.0f) {
                        s = -s;
                        HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    } else {
                        HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    }
                }
            }
            s = gMes->unk0C / 30.0f;
            if (s > 1.0f) {
                s = 1.0f;
            }
            gMes->unk0C++;
            gMes->x = 160.0f;
            gMes->y = 180.0f * s * s + 120.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 17 (GMES_MES_MG_FINISH), the minigame "FINISH".
s32 GMesMgFinishExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n;
    f32 scale;
    f32 t;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            for (i = 0; i < n; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xE1);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else if (gMes->frame >= 51) {
                t = (gMes->unk0C - 20.0f) / 10.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                gMes->unk0C++;
                scale = 1.5f - t * 1.4f * t;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            } else {
                t = gMes->unk0C / 20.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                gMes->unk0C++;
                scale = t * t * 0.5f + 1.0f;
                for (i = 0; i < n; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
            }
            break;
        case 6:
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 18, a "FINISH" animation.
s32 GMesFinish18Exec(GAMEMES *gMes, Gfx **gfx) {
    HuGMesFx *fx;
    s32 i;
    s32 ret;
    s32 n;
    f32 t;
    f32 step;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                t = 0.0f;
                for (i = 0; i < n; i++) {
                    step = 10.0f / n;
                    fx = &gMesFxData[i];
                    if (gMes->frame > step * i + 30.0f) {
                        if (fx->time >= 26) {
                            t = 1.0f;
                        } else {
                            t = fx->time * 0.04f;
                            fx->time++;
                        }
                        if (t > 1.0f) {
                            t = 1.0f;
                        }
                    }
                    fx->y = -t * t * 180.0f;
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 6:
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 19, a "FINISH" animation.
s32 GMesFinish19Exec(GAMEMES *gMes, Gfx **gfx) {
    HuGMesFx *fx;
    s32 i;
    s32 ret;
    s32 n;
    f32 t;
    f32 step;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, fx->scaleX, fx->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, fx->alpha);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                    HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                t = 0.0f;
                for (i = 0; i < n; i++) {
                    step = 10.0f / n;
                    fx = &gMesFxData[i];
                    if (gMes->frame > step * i + 30.0f) {
                        if (fx->time >= 26) {
                            t = 1.0f;
                        } else {
                            t = fx->time * 0.04f;
                            fx->time++;
                        }
                        if (t > 1.0f) {
                            t = 1.0f;
                        }
                    }
                    fx->y = t * t * 180.0f;
                    HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
                }
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 3:
            break;
        case 4:
            break;
        case 6:
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 20, a "FINISH" animation.
s32 GMesFinish20Exec(GAMEMES *gMes, Gfx **gfx) {
    HuGMesFx *fx;
    s32 i;
    s32 ret;
    s32 n;
    f32 s;

    ret = GMesFinishCommon(gMes);
    n = 6;
    switch (gMes->step) {
        case 0:
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            for (i = 0; i < n; i++) {
                fx = &gMesFxData[i];
                fx->x = i * 22 - (n - 1) * 11;
                fx->y = 0.0f;
                HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xE1);
                HuSprPosSet(gMes->strGId[0], i + 1, fx->x, fx->y);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->step = 2;
            break;
        case 2:
            if (gMes->frame >= 30) {
                gMes->step = 5;
                gMes->unk0C = 0;
                gMes->work = 0;
            }
            HuSprPosSet(gMes->strGId[0], 0, 0xA0, 0x78);
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            gMes->stat = 2;
            if (gMes->frame >= 61) {
                for (i = 0; i < n; i++) {
                        HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                gMes->unk0C = 0;
                gMes->step = 6;
            } else {
                for (i = 0; i < n; i++) {
                    fx = &gMesFxData[i];
                    fx->angle += 28.0f;
                    if (fx->angle > 360.0f) {
                        fx->angle -= 360.0f;
                    }
                    s = cosdf(fx->angle);
                    if (s < 0.0f) {
                        s = -s;
                        HuSprAttrSet(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    } else {
                        HuSprAttrReset(gMes->strGId[0], i + 1, 2);
                        HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, s);
                    }
                }
            }
            s = gMes->unk0C / 30.0f;
            if (s > 1.0f) {
                s = 1.0f;
            }
            gMes->unk0C++;
            gMes->x = 160.0f - ((n + 2) * 11 + 240) * s;
            gMes->y = 120.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, 0x78);
            break;
        case 6:
            break;
        case 7:
            break;
    }
    return ret;
}

// Type 21: same as type 20.
s32 GMesFinish21Exec(GAMEMES *gMes, Gfx **gfx) {
    return GMesFinish20Exec(gMes, gfx);
}

// Make a sprite group from two pictures (dataNum and the one after it), the second drawn as a
// shine.
void GMesPictureCreate(GAMEMES *gMes, s32 dataNum) {
    void *data;
    s16 spr0;
    s16 spr1;
    s16 group;

    data = DataReadTemp(dataNum);
    gMes->strSprId[0] = spr0 = HuSprResRead(data);
    DataCloseTemp(data);
    data = DataReadTemp(dataNum + 1);
    gMes->strSprId[1] = spr1 = HuSprResRead(data);
    DataCloseTemp(data);
    gMes->strGId[0] = group = HuSprGrpCreate(2, 5);
    HuSprResSet(group, 0, spr0, 0);
    HuSprAlphaSet(group, 0, 0xFF);
    HuSprPriSet(group, 0, 5);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, 0x1008);
    HuSprPosSet(group, 0, 0xA0, gMes->y);
    HuSprParentSet(group, 0, -1);
    HuSprResSet(group, 1, spr1, 0);
    HuSprAlphaSet(group, 1, 0xFF);
    HuSprPriSet(group, 1, 6);
    HuSprAttrReset(group, 1, 0xFFFF);
    HuSprAttrSet(group, 1, 0x1008);
    HuSprColorSet(group, 1, 0x45, 2, 0x85);
    HuSprParentSet(group, 1, 0);
}

const char gMesAllNameStr[] = "  ALL\t";

const char gMesDaisyNameStr[] = " DAISY ";

const char gMesWaluigiNameStr[] = " WALUIGI ";

const char gMesDkNameStr[] = "\t DK\t  ";

const char gMesWarioNameStr[] = " WARIO ";

const char gMesYoshiNameStr[] = " YOSHI ";

const char gMesPeachNameStr[] = " PEACH ";

const char gMesLuigiNameStr[] = " LUIGI ";

const char gMesMarioNameStr[] = " MARIO ";

extern char *gMesCharNameTbl[];
typedef struct {
    char str[6];
} GMesStr6;
const GMesStr6 gMesStrWon = { { 87, 79, 78, 196, 32, 0 } };

// One winner: the character's name and "WON!".
s32 GMesWinnerExec(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 buf = gMesStrWon;
    f32 len1;
    f32 len2;
    f32 total;
    f32 i;
    f32 scale;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->unk0E]);
    len2 = strlen(buf.str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0E], 1, -1, -1, 1.0f, 1.0f);
            GMesStrCreateScale(gMes, buf.str, 1, -1, -1, 1.0f, 1.0f);
            total = len1 + len2 + 1.0f;
            gMes->work = 160.0f - total * 17.6f / 2.0f + len1 * 17.6f / 2.0f;
            gMes->x = gMes->work;
            gMes->scaleX = gMes->scaleY = 1.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->unk0C = 160.0f - total * 17.6f / 2.0f + (len1 * 17.6f + 17.6f) + len2 * 17.6f / 2.0f;
            gMes->x = gMes->unk0C;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
            }
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            gMes->y = sindf(gMes->unk14) + gMes->y;
            gMes->x = gMes->unk0C + sindf(gMes->unk10);
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 5;
            }
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f * 0.8f;
                for (i = 0.0f; i < len1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale, scale);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, scale, scale);
                }
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

// The character's name and "LOST".
s32 GMesLoserExec(GAMEMES *gMes, Gfx **gfx) {
    char buf[] = "LOST";
    f32 len1;
    f32 len2;
    f32 x;
    f32 t;
    s16 i;

    len1 = strlen(gMesCharNameTbl[gMes->step]);
    len2 = strlen(buf);
    if (gMes->frame == 0) {
        GMesStrCreate(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1);
        GMesStrCreate(gMes, buf, 1, -1, -1);
        x = (320.0f - (len1 + len2 + 1.0f) * 24.0f) / 2.0f;
        HuSprPosSet(gMes->strGId[0], 0, x + len1 * 24.0f / 2.0f, gMes->y + 40.0f);
        HuSprPosSet(gMes->strGId[1], 0, 320.0f - x - len2 * 24.0f / 2.0f, gMes->y + 40.0f);
        for (i = 0; i < len1; i++) {
            HuSprAttrSet(gMes->strGId[0], i + 1, 0x8000);
        }
        for (i = 0; i < len2; i++) {
            HuSprAttrSet(gMes->strGId[1], i + 1, 0x8000);
        }
        gMes->work = 0;
    }
    if (gMesCloseF || gMes->stat == 4) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->frame >= 81) {
        gMes->stat = 2;
    }
    if (gMes->frame >= 51) {
        if (!(++gMes->work & 0x40)) {
            return 1;
        }
        {
            t = gMes->work & 0x1F;
            t = cosdf(t * (360.0f / 31.0f)) * 55.0f + 200.0f;
            for (i = 0; i < len1; i++) {
                HuSprAlphaSet(gMes->strGId[0], i + 1, t);
            }
            for (i = 0; i < len2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, t);
            }
        }
    } else {
        t = gMes->frame;
        if (t <= 30.0f) {
            for (i = 0; i < len1; i++) {
                HuSprAttrReset(gMes->strGId[0], i + 1, 0x8000);
                HuSprAlphaSet(gMes->strGId[0], i + 1, t * 8.5f);
            }
        }
        t = gMes->frame - 20;
        if (t <= 30.0f && t > 0.0f) {
            for (i = 0; i < len2; i++) {
                HuSprAttrReset(gMes->strGId[1], i + 1, 0x8000);
                HuSprAlphaSet(gMes->strGId[1], i + 1, t * 8.5f);
            }
        }
    }
    return 1;
}

s32 GMesStrConvert(u8 *dst, u8 *src);

// Type 24: custom text that stretches in and shrinks out.
s32 GMesTextZoomExec(GAMEMES *gMes, Gfx **gfx) {
    u8 *buf;
    f32 i;
    f32 s;

    if (gMes->frame == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        GMesStrConvert(buf, (u8 *)gMes->unk1C);
        GMesStrCreate(gMes, buf, gMes->unk02, -1, -1);
        gMes->step = strlen(buf);
        HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->frame > gMes->duration || gMesCloseF != 0 || gMes->stat == 4) {
        GMesSprKill(gMes);
        return 0;
    }
    if (gMes->frame < 14) {
        s = sindf(gMes->frame * 10.0f) + (1.0f - sindf(130.0f));
        for (i = 0.0f; i < gMes->step;) {
            i += 1.0f;
            HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, s * gMes->scaleY);
        }
    }
    if (gMes->frame > gMes->duration - 10) {
        gMes->stat = 2;
        s = cosdf((gMes->frame - (gMes->duration - 10)) * 9.0f);
        for (i = 0.0f; i < gMes->step;) {
            i += 1.0f;
            HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, s * gMes->scaleY);
        }
    }
    return 1;
}

s32 GMesStrConvert(u8 *dst, u8 *src);

// Type 25: custom text, shown still.
s32 GMesTextExec(GAMEMES *gMes, Gfx **gfx) {
    u8 *buf;
    f32 i;

    if (gMes->frame == 0) {
        buf = HuMemMemoryAllocPerm(0x100);
        GMesStrConvert(buf, (u8 *)gMes->unk1C);
        GMesStrCreate(gMes, buf, gMes->unk02, -1, -1);
        gMes->step = strlen(buf);
        HuMemMemoryFreePerm(buf);
    }
    if (gMes->frame > gMes->duration || gMesCloseF != 0 || gMes->stat == 4) {
        GMesSprKill(gMes);
        return 0;
    }
    HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
    HuSprZRotSet(gMes->strGId[0], 0, gMes->angle);
    for (i = 0.0f; i < gMes->step;) {
        i += 1.0f;
        HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
        HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
    }
    return 1;
}

// Per-frame update of the two-digit timer message: draw the number, animate it and play a sound.
// Returns FALSE once it has been deleted. Called by GMesExec.
s32 GMesTimerExec(GAMEMES *gMes, Gfx **gfx) {
    f32 scale;
    u8 value;
    u8 digit;

    if (gMes->frame == 0) {
        GMesStrCreate(gMes, "99", 0, -1, -1);
        HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
        HuSprAlphaSet(gMes->strGId[0], 1, 0x100);
        HuSprAlphaSet(gMes->strGId[0], 2, 0x100);
        gMes->work = 0;
    }
    value = gMes->step % 100;
    digit = value / 10;
    if (digit == 0) {
        HuSprAttrSet(gMes->strGId[0], 1, 0x8000);
    } else {
        HuSprAttrReset(gMes->strGId[0], 1, 0x8000);
    }
    HuSprAnmSet(gMes->strGId[0], 1, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 1, 1);
    digit = value % 10;
    HuSprAnmSet(gMes->strGId[0], 2, digit, 0);
    HuSprAnmModeSet(gMes->strGId[0], 2, 1);
    switch (gMes->work) {
        case 0:
            if (gMes->frame < 14) {
                scale = sindf(gMes->frame * 10.0f) * 5.0f + (1.0f - sindf(130.0f) * 5.0f);
                HuSprScaleSet(gMes->strGId[0], 1, scale, scale);
                HuSprScaleSet(gMes->strGId[0], 2, scale, scale);
            } else {
                gMes->work = 1;
            }
            break;
        case 1:
            if (gMes->unk0E != gMes->step && gMes->step < 6) {
                gMes->unk0C = 0;
                if (gMes->step != 0) {
                    gMes->work = 3;
                    HuAudFXPlay(8);
                }
            } else {
                HuSprAlphaSet(gMes->strGId[0], 1, 0x100);
                HuSprAlphaSet(gMes->strGId[0], 2, 0x100);
            }
            break;
        case 2:
            if (gMes->unk0C < 10) {
                HuSprAlphaSet(gMes->strGId[0], 1, 230 - gMes->unk0C * 23);
                HuSprAlphaSet(gMes->strGId[0], 2, 230 - gMes->unk0C * 23);
            } else {
                gMes->work = 1;
                gMes->stat = GMES_STAT_KILL;
            }
            gMes->unk0C++;
            break;
        case 3:
            if (gMes->unk0C < 11) {
                scale = 1.0f + sindf(gMes->unk0C * 18.0f);
                HuSprScaleSet(gMes->strGId[0], 1, scale, scale);
                HuSprScaleSet(gMes->strGId[0], 2, scale, scale);
                scale = 230.0f - sindf(gMes->unk0C * 18.0f) * 60.0f;
                HuSprAlphaSet(gMes->strGId[0], 1, scale);
                HuSprAlphaSet(gMes->strGId[0], 2, scale);
            } else {
                gMes->work = 1;
            }
            gMes->unk0C++;
            break;
    }
    gMes->unk0E = gMes->step;
    if (gMesCloseF || gMes->stat == GMES_STAT_KILL) {
        GMesSprKill(gMes);
        gMesTimerId = -1;
        return FALSE;
    }
    return TRUE;
}

// Set the value of the timer message.
void GMesTimerValueSet(s16 value) {
    if (gMesTimerId < 0 || value < 0) {
        return;
    }
    gMesData[gMesTimerId].step = value;
}

// Put the timer into its closing step.
void GMesTimerEnd(void) {
    if (gMesTimerId < 0) {
        return;
    }
    gMesData[gMesTimerId].work = 2;
    gMesData[gMesTimerId].unk0C = 0;
}

// "NEW RECORD".
s32 GMesRecordExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    f32 x;
    char *str1 = "NEW";
    char *str2 = "RECORD";

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str1, 1, -1, -1);
            GMesStrCreate(gMes, str2, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->scaleX - n1 * 11 * gMes->scaleY);
            HuSprPosSet(gMes->strGId[0], 0, gMes->x - 160.0f + x, gMes->y);
            gMes->tpLvl = 0;
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            x = (n1 + n2 + 1) * 11 * gMes->scaleX - n2 * 11 * gMes->scaleY + 160.0f;
            gMes->angle = 0.0f;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x - 160.0f + x, gMes->y);
            HuSprZRotSet(gMes->strGId[1], 0, gMes->angle);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->step = 1;
            gMes->unk10 = 90.0f;
            break;
        case 1:
            gMes->unk10 += 21.0f;
            gMes->scaleX += 0.016666668f;
            gMes->scaleY = 1.0f - sindf(gMes->unk10) * 0.5f;
            x = 160.0f - ((n1 + n2 + 1) * 11 * gMes->scaleX - n1 * 11 * gMes->scaleX);
            gMes->angle += 12.0f;
            gMes->tpLvl += 8;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x - 160.0f + x, gMes->y);
            HuSprZRotSet(gMes->strGId[0], 0, gMes->angle);
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            x = (n1 + n2 + 1) * 11 * gMes->scaleX - n2 * 11 * gMes->scaleX + 160.0f;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x - 160.0f + x, gMes->y);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            if (gMes->frame >= 30) {
                gMes->stat = 2;
                HuSprZRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < n1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                gMes->work = 30;
                gMes->step = 2;
            }
            break;
        case 2:
            if (--gMes->work == -1) {
                gMes->work = 0xFF;
                gMes->step = 3;
            }
            break;
        case 3:
            if ((gMes->work -= 16) <= 0) {
                gMes->work = 0;
                gMes->step = 4;
            }
            for (i = 0; i < n1; i++) {
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->work);
            }
            for (i = 0; i < n2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->work);
            }
            if (gMes->frame >= 61) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame == 10) {
        HuAudFXPlay(0x252);
    }
    if (gMes->frame >= 56) {
        gMes->stat = 2;
    }
    return ret;
}

// Type 31, the "TIME UP" picture (data 0xC0092).
s32 GMesTimeUpExec(GAMEMES *gMes, Gfx **gfx) {
    s32 ret;
    s32 i;
    f32 s;

    if (gMesCloseF != 0 || gMes->stat == 4) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0092);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = 1.0f;
            gMes->scaleY = 1.0f;
            gMes->tpLvl = 0xFF;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
            }
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            s = sindf(gMes->unk10) * 0.2f + 1.0f;
            gMes->scaleY = gMes->scaleX = s;
            gMes->unk10 += 15.0f;
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->frame > gMes->duration - 10) {
                gMes->stat = 2;
                gMes->tpLvl -= 25;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
                }
            }
            if (gMes->frame > gMes->duration) {
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

// Type 33, "GOAL" (data 0xC0094).
s32 GMesGoalExec(GAMEMES *gMes, Gfx **gfx) {
    s32 ret;
    s32 i;
    f32 s;

    if (gMesCloseF != 0 || gMes->stat == 4) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0094);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = 1.0f;
            gMes->scaleY = 1.0f;
            gMes->tpLvl = 0xFF;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
            }
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            if (gMes->frame >= 10) {
                gMes->step = 2;
            }
            break;
        case 2:
            s = sindf(gMes->unk10) * 0.3f + 1.0f;
            gMes->scaleY = gMes->scaleX = s;
            gMes->unk10 += 20.0f;
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->frame >= 40) {
                gMes->tpLvl -= 51;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
                }
            }
            if (gMes->frame >= gMes->duration) {
                gMes->stat = 2;
                gMes->step = 3;
                for (i = 0; i < 2; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i, 0);
                }
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    return ret;
}

#ifndef ABS
#define ABS(x) ((x) < 0 ? -(x) : (x))
#endif

// Type 29, "GAME OVER" (data 0xC0098).
s32 GMesGameOverExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    f32 scale;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0098);
            HuSprColorSet(gMes->strGId[0], 1, 0x45, 2, 0x85);
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, 120);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, 0.0f, 2.0f);
            }
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->scaleX = sindf(gMes->unk10);
            gMes->scaleY = 2.0f - (1.0f - cosdf(gMes->unk10));
            gMes->unk10 += 9.0f;
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->frame < 10) {
                break;
            }
            gMes->step = 2;
            gMes->unk10 = 90.0f;
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
            }
        case 2:
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            gMes->scaleX = 1.5f - ABS(sindf(gMes->unk10)) * 0.5f;
            gMes->scaleY = ABS(sindf(gMes->unk10)) * 0.7f + 0.3f;
            gMes->unk10 += 12.0f;
            if (gMes->frame >= 25) {
                for (i = 0; i < 2; i++) {
                }
                gMes->step = 3;
                gMes->unk10 = 0.0f;
            }
            break;
        case 3:
            gMes->tpLvl = cosdf(gMes->unk10) * 55.0f + 200.0f;
            gMes->unk10 += 20.0f;
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f;
            } else {
                scale = 1.0f;
            }
            for (i = 0; i < 2; i++) {
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl * scale);
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame == 10) {
        HuAudFXPlay(0x24F);
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

// Type 28: "READY", then "GO!".
s32 GMesReadyGoExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    char *str1 = "READY";
    char *str2 = "GO\xC4";

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 6;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str1, 1, -1, -1);
            GMesStrCreate(gMes, str2, 1, -1, -1);
            gMes->scaleX = 0.5f;
            gMes->tpLvl = 0;
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            for (i = 0; i < n2; i++) {
                HuSprAttrSet(gMes->strGId[1], i + 1, 0x8000);
            }
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            gMes->step = 1;
            gMes->unk0C = 0;
            gMes->work = 0;
            break;
        case 1:
            gMes->scaleX += 0.1f;
            gMes->tpLvl += 25;
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            if (gMes->frame >= 10) {
                for (i = 0; i < n1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.5f, 1.5f);
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            if (gMes->frame >= 35) {
                gMes->step = 3;
            }
            break;
        case 3:
            gMes->scaleX += 0.05f;
            gMes->tpLvl -= 51;
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            if (gMes->frame >= 40) {
                for (i = 0; i < n1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            gMes->scaleX = gMes->scaleY = sindf(gMes->work * 15) * 3.0f;
            for (i = 0; i < n2; i++) {
                HuSprAttrReset(gMes->strGId[1], i + 1, 0x8000);
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleY);
            }
            gMes->work++;
            if (gMes->frame >= 50) {
                GMesStartHook(GMesMgIndexGet());
                gMes->step = 5;
                gMes->tpLvl = 0xFF;
            }
            break;
        case 5:
            gMes->stat = 2;
            gMes->tpLvl -= 51;
            for (i = 0; i < n2; i++) {
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            gMes->unk0C++;
            if (gMes->frame >= 55) {
                for (i = 0; i < n2; i++) {
                    HuSprAttrSet(gMes->strGId[1], i + 1, 0x8000);
                }
                gMes->step = 6;
            }
            break;
        case 6:
            GMesSprKill(gMes);
            omPauseDisableF = 0;
            omPauseEnableF = 1;
            ret = 0;
            break;
    }
    return ret;
}

// Two winners' names and "WON!".
s32 GMesWinners2Exec(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 buf = gMesStrWon;
    f32 len1;
    f32 len2;
    f32 len3;
    f32 i;
    f32 scale;
    s32 ret;

    len1 = strlen(gMesCharNameTbl[gMes->unk0C]);
    len2 = strlen(gMesCharNameTbl[gMes->unk0E]);
    len3 = strlen(buf.str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0C], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0E], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreate(gMes, buf.str, 1, -1, -1);
            gMes->x = 80.0f;
            gMes->y = 0.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
            }
            gMes->x = 240.0f;
            if (gMes->unk0C == 5) {
                gMes->x = 256.0f;
            }
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
            }
            for (i = 0.0f; i < len3; i++) {
                HuSprAttrSet(gMes->strGId[2], i + 1, 0x8000);
            }
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 1.5f;
            break;
        case 1:
            gMes->unk10 += gMes->unk14;
            gMes->y += gMes->unk10;
            gMes->x = 80.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->x = 240.0f;
            if (gMes->unk0C == 5) {
                gMes->x = 256.0f;
            }
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            if (gMes->frame >= 15) {
                gMes->step = 2;
                gMes->unk10 = -12.0f;
                gMes->unk14 = 1.0f;
            }
            break;
        case 2:
            gMes->unk10 += gMes->unk14;
            gMes->y += gMes->unk10;
            gMes->x = 80.0f;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            gMes->x = 240.0f;
            if (gMes->unk0C == 5) {
                gMes->x = 256.0f;
            }
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            if (gMes->frame >= 25) {
                gMes->step = 3;
                gMes->work = gMes->y;
            }
            break;
        case 3:
            gMes->x = 170.0f;
            gMes->y = 145.0f;
            gMes->scaleX = gMes->scaleY = 1.0f;
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                HuSprAttrReset(gMes->strGId[2], i + 1, 0x8000);
            }
            gMes->step = 4;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 4:
            gMes->x = sindf(gMes->unk10) + 160.0f;
            gMes->y = sindf(gMes->unk14) + 145.0f;
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 5;
            }
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f;
                for (i = 0.0f; i < len1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, scale * 0.8f);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, 0.8f, scale * 0.8f);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprScaleSet(gMes->strGId[2], i + 1, 1.0f, scale);
                }
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

// The draw message (data 0xC0096).
s32 GMesDrawExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    f32 scale;
    s32 ret;

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 3;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesPictureCreate(gMes, 0xC0096);
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->x = 160.0f;
            gMes->y = 120.0f;
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->angle = 0.0f;
            gMes->tpLvl = 0xFF;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            HuSprZRotSet(gMes->strGId[0], 0, gMes->angle);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl);
            }
            gMes->step = 1;
            break;
        case 1:
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.05f;
            gMes->angle += 36.0f;
            HuSprZRotSet(gMes->strGId[0], 0, gMes->angle);
            for (i = 0; i < 2; i++) {
                HuSprScaleSet(gMes->strGId[0], i, gMes->scaleX, gMes->scaleY);
            }
            if (gMes->frame >= 10) {
                HuSprZRotSet(gMes->strGId[0], 0, 0.0f);
                for (i = 0; i < 2; i++) {
                    HuSprScaleSet(gMes->strGId[0], i, 1.0f, 1.0f);
                }
                gMes->step = 2;
                gMes->unk10 = 0.0f;
            }
            break;
        case 2:
            gMes->tpLvl = cosdf(gMes->unk10) * 55.0f + 200.0f;
            gMes->unk10 += 20.0f;
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f;
            } else {
                scale = 1.0f;
            }
            for (i = 0; i < 2; i++) {
                HuSprAlphaSet(gMes->strGId[0], i, gMes->tpLvl * scale);
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 3;
            }
            break;
        case 3:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame == 30) {
        HuAudFXPlay(0x255);
    }
    if (gMes->frame == gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

// Three winners' names and "WON!".
s32 GMesWinners3Exec(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 buf = gMesStrWon;
    s32 from[8] = { 95, 80, 210, 80, 155, 140, 170, 145 };
    s32 to[8] = { 240, 117, 80, 117, 160, 80, 160, 145 };
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 i;
    f32 scale;
    s32 ret;
    s32 dx;
    s32 dy;

    len1 = strlen(gMesCharNameTbl[gMes->work]);
    len2 = strlen(gMesCharNameTbl[gMes->unk0C]);
    len3 = strlen(gMesCharNameTbl[gMes->unk0E]);
    len4 = strlen(buf.str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    switch (gMes->step) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->work], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0C], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0E], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreate(gMes, buf.str, 1, -1, -1);
            gMes->x = from[0];
            gMes->y += from[1];
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->tpLvl = 0;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->x = from[2];
            gMes->y = from[3];
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            gMes->x = from[4];
            gMes->y = from[5];
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->tpLvl);
            }
            for (i = 0.0f; i < len4; i++) {
                HuSprAttrSet(gMes->strGId[3], i + 1, 0x8000);
            }
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            dx = to[0] - from[0];
            dy = to[1] - from[1];
            gMes->x = from[0] + gMes->unk10 / 30.0f * dx;
            gMes->y = from[1] + gMes->unk10 / 30.0f * dy;
            gMes->scaleX = gMes->scaleY = gMes->unk10 / 30.0f * 0.5f + 0.5f;
            gMes->tpLvl += 8;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            dx = to[2] - from[2];
            dy = to[3] - from[3];
            gMes->x = from[2] + gMes->unk10 / 30.0f * dx;
            gMes->y = from[3] + gMes->unk10 / 30.0f * dy;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            dx = to[4] - from[4];
            dy = to[5] - from[5];
            gMes->x = from[4] + gMes->unk10 / 30.0f * dx;
            gMes->y = from[5] + gMes->unk10 / 30.0f * dy;
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->tpLvl);
            }
            gMes->unk10 += 1.0f;
            if (gMes->frame >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->x = from[6];
            gMes->y = from[7];
            gMes->scaleX = gMes->scaleY = 1.0f;
            HuSprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                HuSprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, 0xFF);
                HuSprAttrReset(gMes->strGId[3], i + 1, 0x8000);
            }
            gMes->step = 3;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 0.0f;
            break;
        case 3:
            gMes->x = to[6] + sindf(gMes->unk10);
            gMes->y = to[7] + sindf(gMes->unk14);
            HuSprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            gMes->unk10 += 90.0f;
            gMes->unk14 += 45.0f;
            if (gMes->unk10 >= 360.0f) {
                gMes->unk10 = 0.0f;
            }
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f;
                for (i = 0.0f; i < len1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, 0.8f, scale * 0.8f);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, 0.8f, scale * 0.8f);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprScaleSet(gMes->strGId[2], i + 1, 0.8f, scale * 0.8f);
                }
                for (i = 0.0f; i < len4; i++) {
                    HuSprScaleSet(gMes->strGId[3], i + 1, 1.0f, scale);
                }
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 5;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

extern s32 GMesWinners4StartPosTbl[5][2];
extern s32 GMesWinners4MidPosTbl[4][2];
extern s32 gMesWin4PosTbl[2];
extern s32 GMesWinners4EndPosTbl[4][2];

// Four winners' names and "WON!".
s32 GMesWinners4Exec(GAMEMES *gMes, Gfx **gfx) {
    GMesStr6 buf = gMesStrWon;
    f32 len1;
    f32 len2;
    f32 len3;
    f32 len4;
    f32 len5;
    f32 i;
    f32 scale;
    s32 ret;
    s32 dx;
    s32 dy;

    len1 = strlen(gMesCharNameTbl[gMes->step]);
    len2 = strlen(gMesCharNameTbl[gMes->work]);
    len3 = strlen(gMesCharNameTbl[gMes->unk0C]);
    len4 = strlen(gMesCharNameTbl[gMes->unk0E]);
    len5 = strlen(buf.str);
    if (gMesCloseF || gMes->stat == 4) {
        gMes->unk10 = 5.0f;
    }
    ret = 1;
    switch ((s32)gMes->unk10) {
        case 0:
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->step], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->work], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0C], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, gMesCharNameTbl[gMes->unk0E], 1, -1, -1, 0.8f, 1.0f);
            GMesStrCreateScale(gMes, buf.str, 1, -1, -1, 0.8f, 1.0f);
            gMes->x = GMesWinners4StartPosTbl[0][0];
            gMes->y = GMesWinners4StartPosTbl[0][1];
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->tpLvl = 0;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->x = GMesWinners4StartPosTbl[1][0];
            gMes->y = GMesWinners4StartPosTbl[1][1];
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            gMes->x = GMesWinners4StartPosTbl[2][0];
            gMes->y = GMesWinners4StartPosTbl[2][1];
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->tpLvl);
            }
            gMes->x = GMesWinners4StartPosTbl[3][0];
            gMes->y = GMesWinners4StartPosTbl[3][1];
            HuSprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                HuSprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, gMes->tpLvl);
            }
            for (i = 0.0f; i < len5; i++) {
                HuSprAttrSet(gMes->strGId[4], i + 1, 0x8000);
            }
            gMes->unk10 = 1.0f;
            gMes->unk14 = 0.0f;
            break;
        case 1:
            dx = GMesWinners4MidPosTbl[0][0] - GMesWinners4StartPosTbl[0][0];
            dy = GMesWinners4MidPosTbl[0][1] - GMesWinners4StartPosTbl[0][1];
            gMes->x = GMesWinners4StartPosTbl[0][0] + gMes->unk14 / 30.0f * dx;
            gMes->y = GMesWinners4StartPosTbl[0][1] + gMes->unk14 / 30.0f * dy;
            gMes->scaleX = gMes->scaleY = gMes->unk14 / 30.0f * 0.5f + 0.5f;
            gMes->tpLvl += 8;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            dx = GMesWinners4MidPosTbl[1][0] - GMesWinners4StartPosTbl[1][0];
            dy = GMesWinners4MidPosTbl[1][1] - GMesWinners4StartPosTbl[1][1];
            gMes->x = GMesWinners4StartPosTbl[1][0] + gMes->unk14 / 30.0f * dx;
            gMes->y = GMesWinners4StartPosTbl[1][1] + gMes->unk14 / 30.0f * dy;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            dx = GMesWinners4MidPosTbl[2][0] - GMesWinners4StartPosTbl[2][0];
            dy = GMesWinners4MidPosTbl[2][1] - GMesWinners4StartPosTbl[2][1];
            gMes->x = GMesWinners4StartPosTbl[2][0] + gMes->unk14 / 30.0f * dx;
            gMes->y = GMesWinners4StartPosTbl[2][1] + gMes->unk14 / 30.0f * dy;
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[2], i + 1, gMes->tpLvl);
            }
            dx = GMesWinners4MidPosTbl[3][0] - GMesWinners4StartPosTbl[3][0];
            dy = GMesWinners4MidPosTbl[3][1] - GMesWinners4StartPosTbl[3][1];
            gMes->x = GMesWinners4StartPosTbl[3][0] + gMes->unk14 / 30.0f * dx;
            gMes->y = GMesWinners4StartPosTbl[3][1] + gMes->unk14 / 30.0f * dy;
            HuSprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len4; i++) {
                HuSprScaleSet(gMes->strGId[3], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[3], i + 1, gMes->tpLvl);
            }
            gMes->unk14 += 1.0f;
            if (gMes->frame >= 30) {
                for (i = 0.0f; i < len1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                for (i = 0.0f; i < len4; i++) {
                    HuSprAlphaSet(gMes->strGId[3], i + 1, 0xFF);
                }
                gMes->unk10 = 2.0f;
            }
            break;
        case 2:
            gMes->x = GMesWinners4StartPosTbl[4][0];
            gMes->y = GMesWinners4StartPosTbl[4][1];
            gMes->scaleX = gMes->scaleY = 1.0f;
            HuSprPosSet(gMes->strGId[4], 0, gMes->x, gMes->y);
            for (i = 0.0f; i < len5; i++) {
                HuSprScaleSet(gMes->strGId[4], i + 1, gMes->scaleX * 0.8f, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[4], i + 1, 0xFF);
                HuSprAttrReset(gMes->strGId[4], i + 1, 0x8000);
            }
            gMes->unk10 = 3.0f;
            gMes->unk14 = 0.0f;
            break;
        case 3:
            dx = GMesWinners4EndPosTbl[0][0] - GMesWinners4MidPosTbl[0][0];
            dy = GMesWinners4EndPosTbl[0][1] - GMesWinners4MidPosTbl[0][1];
            gMes->x = GMesWinners4MidPosTbl[0][0] + gMes->unk14 / 10.0f * dx;
            gMes->y = GMesWinners4MidPosTbl[0][1] + gMes->unk14 / 10.0f * dy;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            dx = GMesWinners4EndPosTbl[1][0] - GMesWinners4MidPosTbl[1][0];
            dy = GMesWinners4EndPosTbl[1][1] - GMesWinners4MidPosTbl[1][1];
            gMes->x = GMesWinners4MidPosTbl[1][0] + gMes->unk14 / 10.0f * dx;
            gMes->y = GMesWinners4MidPosTbl[1][1] + gMes->unk14 / 10.0f * dy;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            dx = GMesWinners4EndPosTbl[2][0] - GMesWinners4MidPosTbl[2][0];
            dy = GMesWinners4EndPosTbl[2][1] - GMesWinners4MidPosTbl[2][1];
            gMes->x = GMesWinners4MidPosTbl[2][0] + gMes->unk14 / 10.0f * dx;
            gMes->y = GMesWinners4MidPosTbl[2][1] + gMes->unk14 / 10.0f * dy;
            HuSprPosSet(gMes->strGId[2], 0, gMes->x, gMes->y);
            dx = GMesWinners4EndPosTbl[3][0] - GMesWinners4MidPosTbl[3][0];
            dy = GMesWinners4EndPosTbl[3][1] - GMesWinners4MidPosTbl[3][1];
            gMes->x = GMesWinners4MidPosTbl[3][0] + gMes->unk14 / 10.0f * dx;
            gMes->y = GMesWinners4MidPosTbl[3][1] + gMes->unk14 / 10.0f * dy;
            HuSprPosSet(gMes->strGId[3], 0, gMes->x, gMes->y);
            gMes->unk14 += 1.0f;
            if (gMes->frame >= 40) {
                gMes->unk10 = 4.0f;
                gMes->unk14 = 0.0f;
                gMes->unk18 = 0.0f;
            }
            break;
        case 4:
            gMes->x = gMesWin4PosTbl[0] + sindf(gMes->unk14);
            gMes->y = gMesWin4PosTbl[1] + sindf(gMes->unk18);
            HuSprPosSet(gMes->strGId[4], 0, gMes->x, gMes->y);
            gMes->unk14 += 90.0f;
            gMes->unk18 += 45.0f;
            if (gMes->unk14 >= 360.0f) {
                gMes->unk14 = 0.0f;
            }
            if (gMes->unk18 >= 360.0f) {
                gMes->unk18 = 0.0f;
            }
            if (gMes->frame > gMes->duration - 10) {
                scale = (gMes->duration - gMes->frame) / 10.0f;
                for (i = 0.0f; i < len1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, scale * 0.8f, 0.8f);
                }
                for (i = 0.0f; i < len2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, scale * 0.8f, 0.8f);
                }
                for (i = 0.0f; i < len3; i++) {
                    HuSprScaleSet(gMes->strGId[2], i + 1, scale * 0.8f, 0.8f);
                }
                for (i = 0.0f; i < len4; i++) {
                    HuSprScaleSet(gMes->strGId[3], i + 1, scale * 0.8f, 0.8f);
                }
                for (i = 0.0f; i < len5; i++) {
                    HuSprScaleSet(gMes->strGId[4], i + 1, scale, 1.0f);
                }
            }
            if (gMes->frame >= gMes->duration) {
                gMes->unk10 = 5.0f;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

const char gMesStrGot[] = "GOT";

extern const char gMesStrGot[];

// Type 36: "GOT ITEM!".
s32 GMesGotItemExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    f32 alpha;
    char *str1 = gMesStrGot;
    char *str2 = "ITEM\xC4";

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 4;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str1, 1, -1, -1);
            GMesStrCreate(gMes, str2, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->x = cosdf(0.0f) * 55.0f + 149.0f;
            gMes->y = sindf(0.0f) * 55.0f + 120.0f;
            gMes->tpLvl = 0;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->x = cosdf(180.0f) * 55.0f + 149.0f;
            gMes->y = sindf(180.0f) * 55.0f + 120.0f;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, 0);
            }
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            gMes->unk14 = 180.0f;
            break;
        case 1:
            gMes->unk10 += 12.0f;
            gMes->unk14 += 12.0f;
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.033333335f;
            gMes->x = cosdf(gMes->unk10) * 55.0f + 149.0f;
            gMes->y = sindf(gMes->unk10) * 55.0f + 120.0f;
            gMes->tpLvl += 17;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->x = cosdf(gMes->unk14) * 55.0f + 149.0f;
            gMes->y = sindf(gMes->unk14) * 55.0f + 120.0f;
            HuSprPosSet(gMes->strGId[1], 0, gMes->x, gMes->y);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            if (gMes->frame >= 15) {
                gMes->step = 2;
                gMes->unk10 = 630.0f;
            }
            break;
        case 2:
            gMes->scaleY = gMes->scaleX = sindf(gMes->unk10) * 0.1f + 1.1f;
            gMes->unk10 += 36.0f;
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
            }
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleX, gMes->scaleX);
            }
            if (gMes->frame >= 35) {
                for (i = 0; i < n1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                }
                for (i = 0; i < n2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                }
                gMes->step = 3;
            }
            break;
        case 3:
            if (gMes->frame > gMes->duration - 10) {
                alpha = (gMes->duration - gMes->frame) / 10.0f * 255.0f;
                for (i = 0; i < n1; i++) {
                    HuSprAlphaSet(gMes->strGId[0], i + 1, alpha);
                }
                for (i = 0; i < n2; i++) {
                    HuSprAlphaSet(gMes->strGId[1], i + 1, alpha);
                }
            }
            if (gMes->frame >= gMes->duration) {
                gMes->step = 4;
            }
            break;
        case 4:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame == 1) {
        HuAudFXPlay(0x260);
    }
    if (gMes->frame > gMes->duration - 5) {
        gMes->stat = 2;
    }
    return ret;
}

extern const char gMesStrGot[];

// Type 37, a second "GOT ITEM" message with a different mark.
s32 GMesGotItemBExec(GAMEMES *gMes, Gfx **gfx) {
    s32 i;
    s32 ret;
    s32 n1;
    s32 n2;
    s32 n3;
    char *str1 = gMesStrGot;
    char *str2 = "ITEM";
    char *str3 = "\xC3";

    if (gMesCloseF || gMes->stat == 4) {
        gMes->step = 5;
    }
    ret = 1;
    n1 = strlen(str1);
    n2 = strlen(str2);
    n3 = strlen(str3);
    switch (gMes->step) {
        case 0:
            GMesStrCreate(gMes, str1, 1, -1, -1);
            GMesStrCreate(gMes, str2, 1, -1, -1);
            GMesStrCreate(gMes, str3, 1, -1, -1);
            gMes->scaleX = gMes->scaleY = 0.5f;
            gMes->x = 99.0f;
            gMes->y = 45.0f;
            gMes->tpLvl = 0;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->work = 189;
            gMes->unk0C = 195;
            HuSprPosSet(gMes->strGId[1], 0, gMes->work, 195);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            HuSprPosSet(gMes->strGId[2], 0, gMes->work, gMes->unk0C);
            for (i = 0; i < n3; i++) {
                HuSprAttrSet(gMes->strGId[2], 1, 0x8000);
                HuSprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
            }
            omPauseDisableF = 1;
            omPauseEnableF = 0;
            gMes->step = 1;
            gMes->unk10 = 0.0f;
            break;
        case 1:
            gMes->unk10 += 12.0f;
            gMes->scaleY = gMes->scaleX = gMes->scaleX + 0.033333335f;
            gMes->x = sindf(gMes->unk10) * 20.0f + 94.0f;
            gMes->y += 5.0f;
            gMes->tpLvl += 17;
            HuSprPosSet(gMes->strGId[0], 0, gMes->x, gMes->y);
            for (i = 0; i < n1; i++) {
                HuSprScaleSet(gMes->strGId[0], i + 1, gMes->scaleX, gMes->scaleX);
                HuSprAlphaSet(gMes->strGId[0], i + 1, gMes->tpLvl);
            }
            gMes->work = sindf(gMes->unk10) * 20.0f + 194.0f;
            gMes->unk0C -= 5;
            HuSprPosSet(gMes->strGId[1], 0, gMes->work, gMes->unk0C);
            for (i = 0; i < n2; i++) {
                HuSprScaleSet(gMes->strGId[1], i + 1, gMes->scaleY, gMes->scaleY);
                HuSprAlphaSet(gMes->strGId[1], i + 1, gMes->tpLvl);
            }
            if (gMes->frame >= 15) {
                gMes->work = 330;
                HuSprPosSet(gMes->strGId[2], 0, 330, gMes->unk0C);
                for (i = 0; i < n1; i++) {
                    HuSprScaleSet(gMes->strGId[0], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[0], i + 1, 0xFF);
                }
                for (i = 0; i < n2; i++) {
                    HuSprScaleSet(gMes->strGId[1], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[1], i + 1, 0xFF);
                }
                for (i = 0; i < n3; i++) {
                    HuSprAttrReset(gMes->strGId[2], i + 1, 0x8000);
                    HuSprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                    HuSprAlphaSet(gMes->strGId[2], i + 1, 0xFF);
                }
                gMes->step = 2;
            }
            break;
        case 2:
            gMes->work -= 16;
            HuSprPosSet(gMes->strGId[2], 0, gMes->work, gMes->unk0C);
            if (gMes->frame >= 20) {
                gMes->step = 3;
                gMes->unk10 = 630.0f;
            }
            break;
        case 3:
            gMes->scaleX = sindf(gMes->unk10) * 0.5f + 1.5f;
            gMes->unk10 += 36.0f;
            for (i = 0; i < n3; i++) {
                HuSprScaleSet(gMes->strGId[2], i + 1, gMes->scaleX, gMes->scaleX);
            }
            if (gMes->frame >= 40) {
                for (i = 0; i < n3; i++) {
                    HuSprScaleSet(gMes->strGId[2], i + 1, 1.0f, 1.0f);
                }
                gMes->step = 4;
            }
            break;
        case 4:
            if (gMes->frame >= gMes->duration) {
                gMes->step = 5;
            }
            break;
        case 5:
            GMesSprKill(gMes);
            ret = 0;
            break;
    }
    if (gMes->frame >= 31) {
        gMes->stat = 2;
    }
    return ret;
}

u32 GMesCharSprGet(u8 *, u8);
s32 GMesStrConvert(u8 *dst, u8 *src);

// Load the letter sprites a string needs before it is shown, and keep them loaded.
void GMesPreload(const s16 *str, s32 flags) {
    u8 *buf = HuMemMemoryAllocPerm(0x200);
    u8 *p = buf;

    GMesStrConvert(buf, (u8 *)str);
    while (*p != 0) {
        GMesCharSprGet(p, flags);
        if (p[1] >= 0x80 && p[1] <= 0x81) {
            p++;
        }
        p++;
    }
    gMesSprKeepF = 1;
    HuMemMemoryFreePerm(buf);
}

u8 HuWinCharIndexGet(u8 *str);
extern u8 gMesCharCodeTbl[];
extern u8 gMesCharCodeTbl3[];
extern u8 gMesCharCodeTbl2[];
extern u8 gMesCharCodeTbl4[];

// Convert one two byte character to a font code; the low byte 0x80 or 0x81 marks a voiced mark.
u16 GMesCharConvert(u16 sjis) {
    u16 c;
    s32 i;

    for (i = 0; gMesCharCodeTbl[i] != 0; i += 2) {
        c = (gMesCharCodeTbl[i] << 8) | gMesCharCodeTbl[i + 1];
        if (c == sjis) {
            c = (gMesCharCodeTbl3[i] << 8) | gMesCharCodeTbl3[i + 1];
            return (HuWinCharIndexGet((u8 *)&c) << 8) | 0x80;
        }
    }
    for (i = 0; gMesCharCodeTbl2[i] != 0; i += 2) {
        c = (gMesCharCodeTbl2[i] << 8) | gMesCharCodeTbl2[i + 1];
        if (c == sjis) {
            c = (gMesCharCodeTbl4[i] << 8) | gMesCharCodeTbl4[i + 1];
            return (HuWinCharIndexGet((u8 *)&c) << 8) | 0x81;
        }
    }
    return HuWinCharIndexGet((u8 *)&sjis) << 8;
}

s32 GMesStrConvert(u8 *dst, u8 *src);
// Convert a two byte string to font codes. Returns the length including the terminator.
s32 GMesStrConvert(u8 *dst, u8 *src) {
    u16 c;
    s32 len = 0;
    u8 *s = src;

    while (*s != 0) {
        c = GMesCharConvert((s[0] << 8) | s[1]);
        if (c & 0xFF) {
            dst[0] = c >> 8;
            dst[1] = c;
            dst += 2;
            s += 2;
            len += 2;
        } else {
            *dst = c >> 8;
            dst++;
            len++;
            s += 2;
        }
    }
    *dst = 0;
    return len + 1;
}

// Same as GMesStrConvert.
s32 GMesStrConvertCall(void *dst, void *src) {
    return GMesStrConvert(dst, src);
}

// Empty.
void GMesStartHook(s32 unused) {
}

// Height of the winner message, which depends on the overlay.
s32 GMesWinnerYGet(void) {
    switch (omovl) {
        case 0x1:
        case 0x2:
        case 0x6:
        case 0x1B:
        case 0x1D:
        case 0x1E:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x34:
        case 0x38:
        case 0x41:
            return 120;
        case 0xF:
            return 190;
        case 0x13:
        case 0x27:
        case 0x2C:
        case 0x43:
            return 160;
        default:
            return 180;
    }
}

// Height setting for the three winner message, which depends on the overlay.
s32 GMesWinners3YOfsGet(void) {
    switch (omovl) {
        case 2:
            return 20;
        case 3:
            return -20;
        default:
            return 0;
    }
}
