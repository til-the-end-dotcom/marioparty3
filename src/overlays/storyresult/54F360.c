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
extern s16 HuWinPri;

void storyResult_SprMemberSet(s16, s16, s16, s16, s16, s16);
s16 storyResult_ChartPageShow(s16, StoryResultWork *);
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

s16 storyResult_GradeTallyShowFor(s32, u8, u8 *);

s16 MgStoryRankTotalGet(s16);
void MgStoryNextAskProc(void);
extern s16 MgStoryPadNo;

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

void storyResult_ExitUpdate(omObjData *);

extern s16 storyResult_NextEvent;
extern s16 storyResult_NextOvl;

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

f32 HuCurveInterp(f32 *, f32 *, f32);
extern Vec storyResult_CameraRot;
extern f32 storyResult_CameraFov;

extern StoryMgSetup storyResult_MgSetup;
extern u16 storyResult_PadNo;

// Count the grades in the saved copy of the chart.
s16 storyResult_SavedGradeCount(void) {
    s16 num = (u8)GwStory.savedCopy[0xF] != 0;
    s32 i;

    for (i = 0; i < 12; i++) {
        if ((u8)GwStory.savedCopy[i + 3] != 0) {
            num++;
        }
    }
    return num;
}

void SLSaveStoryNoCopy(s32);

// Save the story in progress: copy the current grades aside and set the flag that such a save
// exists.
void storyResult_StorySaveCopy(void) {
    s32 i;

    GwStory.savedCopy[0] = GwStory.stage;
    GwStory.savedCopy[1] = GwStory.chr;
    GwStory.savedCopy[2] = GwStory.difficulty;
    GwStory.savedCopy[15] = GwStory.lastGrade;
    for (i = 0; i < 12; i++) {
        GwStory.savedCopy[i + 3] = GwStory.grades[i];
    }
    _ClearFlag(0x28);
    _SetFlag(0x18);
    if (_CheckFlag(0x20) != 0) {
        _SetFlag(0x29);
    } else {
        _ClearFlag(0x29);
    }
    SLSaveStoryNoCopy(1);
}

// Count the grades in the character's record.
s16 storyResult_RecordGradeCount(void) {
    s16 chr;
    s16 num;
    s32 i;

    chr = GwStory.chr;
    num = GwStory.recordLastGrade[chr] != 0;
    for (i = 0; i < 12; i++) {
        if (GwStory.recordGrades[chr][i] != 0) {
            num++;
        }
    }
    return num;
}

// Save the current grades as the character's record.
void storyResult_RecordSave(void) {
    s16 chr;
    s32 i;

    chr = GwStory.chr;
    GwStory.recordLastGrade[chr] = GwStory.lastGrade;
    for (i = 0; i < 12; i++) {
        GwStory.recordGrades[chr][i] = GwStory.grades[i];
    }
    GwStory.recordDifficulty[chr] = GwStory.difficulty;
    _ClearFlag(0x28);
    if (_CheckFlag(0x20) != 0) {
        _SetFlag(0x29);
    } else {
        _ClearFlag(0x29);
    }
    SLSaveStoryNoCopy(1);
}

extern u8 D_128CC60[];
extern s8 D_800CE20A_main;
extern s32 storyResult_StageBackList[];
extern s32 storyResult_StageNameMesList[];
extern s32 storyResult_GradeMesList[];
extern u8 storyResult_NextSceneList[];
s16 storyResult_StageGradeGet(void);
Process *storyResult_ChartCreate(s16, s16);
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espPosSet(u16, s16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espTPLvlSet(u16, s32);

// Process: grade the stage just played, show the chart and choose what comes next.
void storyResult_StageResultProc(void) {
    StoryResultArg *arg;
    s16 grade;
    u16 bg;
    u16 spr;
    u16 fade;
    s16 win;
    s32 x;
    s32 y;
    s16 a;
    s32 ok;

    grade = storyResult_StageGradeGet();
    if (GwStory.stage < 12) {
        GwStory.grades[GwStory.stage] = grade;
    } else {
        GwStory.lastGrade = grade;
    }
    x = 0xA0;
    y = 0x78;
    arg = storyResult_ChartCreate(2, GwStory.chr)->user_data;
    HuPrcVSleep();
    storyResult_BackBoardF = 1;
    MBDBackArchiveInit(D_128CC60);
    MBDBackLoad(storyResult_StageBackList[GwStory.stage]);
    MBDCameraNearFarSet(1000.0f, 10000.0f);
    if (GwStory.stage == 12) {
        bg = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
        espAttrSet(bg, 0x4000);
        espPriSet(bg, 0xF001);
        espPosSet(bg, 0xA0, 0x78);
    }
    spr = InitEspriteSlot(espFileLoad(0x140064), 0, 1);
    espAttrSet(spr, 0x4000);
    espPriSet(spr, 0xF000);
    espScaleSet(spr, 10.0f, 8.0f);
    espPosSet(spr, x, y);
    espColorSet(spr, 0, 0, 0);
    espTPLvlSet(spr, 0x40);
    Hu3DBGColorF = 1;
    fade = InitEspriteSlot(espFileLoad(0x150001), 0, 1);
    espPriSet(fade, 0x258);
    espPosSet(fade, x, y + 0x54);
    espTPLvlSet(fade, 0);
    espDispOff(fade);
    win = HuWinCreate(x - 0x70, y + 0x43, 0xE0, 0x2A, 0, 12);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0);
    HuWinPriSet(win, 1);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0x40, 0x40, 0x40);
    HuWinBGColSet(win, 0, 0, 0);
    HuWinMesColSet(win, 7);
    HuWinMesTPLvlSet(win, 0xFF);
    if (GwStory.stage >= 12) {
        HuAudSeqPlay(0x26);
        storyResult_ExitSoundType = 0;
    }
    WipeCreateIn(storyResult_ExitWipeType, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    arg->state = 1;
    espDispOn(fade);
    for (a = 0; a < 0x101; a += 0x24) {
        espTPLvlSet(fade, a);
        HuPrcVSleep();
    }
    while (arg->state != 0) {
        HuPrcVSleep();
    }
    HuWinInsertMesSet(win, storyResult_StageNameMesList[GwStory.stage], 0);
    HuWinInsertMesSet(win, storyResult_GradeMesList[grade], 1);
    HuWinMesSet(win, 0x6126, -1, -1);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    if (GwStory.stage >= 12) {
        omOvlHisChg(0, 0x7D, 1, 0x4090);
        omovlhisidx++;
        storyResult_ExitType = 1;
        storyResult_NextOvl = 0x75;
        storyResult_NextEvent = 0;
        D_800CE20A_main = 0xE;
    } else {
        if (GwStory.stage == 11) {
            _SetFlag(0x2F);
            _SetFlag(0x31);
        } else if (GwStory.stage == 10) {
            _SetFlag(0x2E);
            _SetFlag(0x30);
        }
        GwStory.stage++;
        if (GwStory.stage >= 13) {
            GwStory.stage = 12;
        }
        if (storyResult_StageKindList[GwStory.stage] == 1) {
            GwSystem.playMode = 6;
        } else {
            GwSystem.playMode = 5;
        }
        storyResult_ExitType = 1;
        storyResult_NextOvl = 0x75;
        storyResult_NextEvent = 0;
        D_800CE20A_main = storyResult_NextSceneList[GwStory.stage];
        while (TRUE) {
            arg->state = 10;
            do {
                HuPrcVSleep();
            } while (arg->state != 0);
            HuWinMesSet(win, 0x6127, -1, -1);
            while (HuWinStatGet(win) != 0) {
                HuPrcVSleep();
            }
            if (HuWinChoiceWait(win, 0, 0) == 0) {
                ok = 1;
                if (storyResult_SavedGradeCount() != 0) {
                    arg->state = 11;
                    do {
                        HuPrcVSleep();
                    } while (arg->state != 0);
                    HuWinMesSet(win, 0x6129, -1, -1);
                    while (HuWinStatGet(win) != 0) {
                        HuPrcVSleep();
                    }
                    if (HuWinChoiceWait(win, 0, 0) != 0) {
                        ok = 0;
                    }
                }
                HuWinMesClear(win);
                if (ok) {
                    HuWinMesSet(win, 0x612C, -1, -1);
                    HuPrcVSleep();
                    storyResult_StorySaveCopy();
                    arg->state = 10;
                    HuWinMesSet(win, 0x612A, -1, -1);
                    while (HuWinStatGet(win) != 0) {
                        HuPrcVSleep();
                    }
                    break;
                }
                continue;
            }
            HuWinMesClear(win);
            break;
        }
    }
    storyResult_ExitTimer = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern u16 storyResult_CharRecordFlagList[];
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espPosSet(u16, s16, s16);
void espTPLvlSet(u16, s32);
Process *storyResult_ChartCreate(s16, s16);
s32 storyResult_ChartKill(Process *);

// Process: show the finished chart and ask about saving it as the record.
void storyResult_RecordProc(void) {
    s16 arrows[2];
    StoryResultPos pos[2];
    s16 *out;
    s16 fadeSpr;
    s16 arrowSpr;
    StoryResultArg *arg;
    Process *prc;
    s16 fade;
    s16 win;
    s16 i;
    s16 side;
    s16 wave;
    s16 waveStep;
    s16 savedNum;
    s32 ok;
    f32 offset;

    out = HuPrcCurrentGet()->user_data;
    fadeSpr = espFileLoad(0x150001);
    fade = InitEspriteSlot(fadeSpr, 0, 1);
    espPriSet(fade, 0x258);
    espPosSet(fade, 0xA0, 0xCC);
    espTPLvlSet(fade, 0);
    espDispOff(fade);
    win = HuWinCreate(0x30, 0xBB, 0xE0, 0x2A, 0, 12);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0);
    HuWinPriSet(win, 1);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0x40, 0x40, 0x40);
    HuWinBGColSet(win, 0, 0, 0);
    HuWinMesColSet(win, 7);
    HuWinMesTPLvlSet(win, 0xFF);
    pos[0].x = 0x19;
    pos[1].x = 0x127;
    pos[1].y = 0x82;
    pos[0].y = 0x82;
    arrowSpr = espFileLoad(0x150003);
    for (i = 0; i < 2; i++) {
        arrows[i] = InitEspriteSlot(arrowSpr, 0, 1);
        espPriSet(arrows[i], 0x64);
        espPosSet(arrows[i], pos[i].x, pos[i].y);
        espTPLvlSet(arrows[i], 0);
        espDispOff(arrows[i]);
    }
    espAttrSet(arrows[1], 1);
    prc = storyResult_ChartCreate(1, -1);
    if (prc == NULL) {
        *out = -3;
        while (TRUE) {
            HuPrcVSleep();
        }
    }
    arg = prc->user_data;
    HuPrcVSleep();
    arg->state = 1;
    espDispOn(fade);
    espDispOn(arrows[0]);
    espDispOn(arrows[1]);
    for (i = 0; i < 0x101; i += 0x24) {
        espTPLvlSet(fade, i);
        espTPLvlSet(arrows[0], i);
        espTPLvlSet(arrows[1], i);
        HuPrcVSleep();
    }
    HuWinMesSet(win, 0x6128, -1, -1);
    side = 0;
    HuPrcVSleep();
    wave = 0;
    waveStep = 0;
    while (TRUE) {
        if (HuPadBtnDown[*(s16 *)&storyResult_PadNo] & 0x8000) {
            HuAudFXPlay(2);
            break;
        }
        if (arg->state == 0) {
            if ((HuPadBtnDown[*(s16 *)&storyResult_PadNo] & 0x100) || HuPadStkX[*(s16 *)&storyResult_PadNo] >= 31) {
                HuAudFXPlay(1);
                arg->state = 3;
                wave = 180;
                waveStep = -22;
                side = 1;
            } else if ((HuPadBtnDown[*(s16 *)&storyResult_PadNo] & 0x200) || HuPadStkX[*(s16 *)&storyResult_PadNo] < -30) {
                HuAudFXPlay(1);
                arg->state = 4;
                wave = 180;
                waveStep = 22;
                side = 0;
            }
        }
        if (waveStep != 0) {
            wave += waveStep;
            if (wave < 0 || wave > 360) {
                waveStep = 0;
                espPosSet(arrows[0], pos[0].x, pos[0].y);
                espPosSet(arrows[1], pos[1].x, pos[1].y);
            } else {
                offset = sindf(wave) * 8.0f;
                espPosSet(arrows[side], pos[side].x + offset, pos[side].y);
            }
        }
        HuPrcVSleep();
    }
    HuWinMesClear(win);
    for (i = 0x100; i >= 0; i -= 0x24) {
        espTPLvlSet(arrows[0], i);
        espTPLvlSet(arrows[1], i);
        HuPrcVSleep();
    }
    espDispOff(arrows[0]);
    espDispOff(arrows[1]);
    if (GwStory.difficulty >= 2) {
        _SetFlag(0x2D);
    }
    _ClearFlag(0x28);
    _ClearFlag(0x18);
    while (TRUE) {
        arg->state = 10;
        do {
            HuPrcVSleep();
        } while (arg->state != 0);
        HuWinMesSet(win, 0x6127, -1, -1);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        if (HuWinChoiceWait(win, 0, 0) == 0) {
            ok = 1;
            savedNum = storyResult_RecordGradeCount();
            if (savedNum != 0) {
                if (savedNum >= 13) {
                    HuWinMesSet(win, 0x612D, -1, -1);
                    while (HuWinStatGet(win) != 0) {
                        HuPrcVSleep();
                    }
                    arg->state = 9;
                    do {
                        HuPrcVSleep();
                    } while (arg->state != 0);
                    HuWinMesSet(win, 0x612E, -1, -1);
                } else {
                    arg->state = 9;
                    do {
                        HuPrcVSleep();
                    } while (arg->state != 0);
                    HuWinMesSet(win, 0x6129, -1, -1);
                }
                while (HuWinStatGet(win) != 0) {
                    HuPrcVSleep();
                }
                if (HuWinChoiceWait(win, 0, 0) != 0) {
                    ok = 0;
                }
            }
            HuWinMesClear(win);
            if (ok) {
                HuWinMesSet(win, 0x612C, -1, -1);
                HuPrcVSleep();
                if (GwStory.chr < 6) {
                    _SetFlag(storyResult_CharRecordFlagList[GwStory.chr]);
                }
                storyResult_RecordSave();
                arg->state = 10;
                HuWinMesSet(win, 0x612A, -1, -1);
                while (HuWinStatGet(win) != 0) {
                    HuPrcVSleep();
                }
                HuWinMesClear(win);
                break;
            }
            continue;
        }
        HuWinMesClear(win);
        break;
    }
    storyResult_ExitType = 3;
    storyResult_NextOvl = 0x7C;
    storyResult_NextEvent = 6;
    *out = -1;
    arg->state = 2;
    for (i = 0x100; i >= 0; i -= 0x24) {
        espTPLvlSet(fade, i);
        HuPrcVSleep();
    }
    espDispOff(fade);
    while (arg->state != 0) {
        HuPrcVSleep();
    }
    storyResult_ChartKill(prc);
    espKill(fade);
    espKill(arrows[0]);
    espKill(arrows[1]);
    HuSprKill(fadeSpr);
    HuSprKill(arrowSpr);
    HuWinKill(win);
    *out = -3;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern u16 storyResult_PadNo;
void storyResult_RecordProc(void);

// Start the record process.
Process *storyResult_RecordProcCreate(s16 *out, s16 player) {
    s32 grade;
    Process *prc;

    grade = storyResult_OverallGradeGet(player);
    if (grade < 0) {
        *out = -1;
        return NULL;
    }
    if (grade >= 4) {
        _SetFlag(0x1D);
    }
    _SetFlag(0x1E);
    *out = player;
    MgStoryPadNo = storyResult_PadNo;
    prc = omAddPrcObj(storyResult_RecordProc, 0x4000, 0x800, 0);
    prc->user_data = out;
    return prc;
}

// Process: the record screen over its background.
void storyResult_RecordScreenProc(void) {
    s16 sp10;

    Hu3DBGColorF = 0;
    storyResult_CameraSet(&storyResult_CameraDefList[0]);
    storyResult_BackBoardF = 1;
    MBDBackArchiveInit(hvq_data_ROM_START);
    MBDBackLoad(0x20);
    MBDCameraNearFarSet(1000.0f, 10000.0f);
    storyResult_ExitWipeType = 0xB;
    WipeCreateIn(0xB, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    storyResult_RecordProcCreate(&sp10, -1);
    while (sp10 >= -1) {
        HuPrcVSleep();
    }
    storyResult_ExitWipeType = 0xB;
    storyResult_ExitWipeTime = 0x36;
    storyResult_ExitSoundType = 2;
    storyResult_ExitTimer = 1;

    while (1) {
        HuPrcVSleep();
    }
}

// Start the process that asks what to do next.
Process *storyResult_NextAskCreate(s16 *handle, s16 id) {
    Process *process;

    if (MgStoryRankTotalGet(id) < 0) {
        *handle = -1;
        return NULL;
    }
    *handle = id;
    MgStoryPadNo = 0;
    process = omAddPrcObj(MgStoryNextAskProc, 0x4000, 0x800, 0);
    process->user_data = handle;
    return process;
}

// Developer screen: fill the chart with test grades.
void storyResult_DebugScreenProc(void) {
    s16 status;
    u16 spr;
    s32 i;
    s32 j;
    s16 v;
    Hu3DBGColorF = 0;
    storyResult_CameraSet(storyResult_CameraDefList);
    spr = InitEspriteSlot(espFileLoad(0x140067), 0, 0);
    espAttrSet(spr, 0x4000);
    espPosSet(spr, 160, 120);
    WipeCreateIn(storyResult_ExitWipeType, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    for (i = 0, v = 4; i < 12; i++) {
        GwStory.grades[i] = 4;
        v++;
        if (v >= 5) {
            v = 1;
        }
    }
    GwStory.lastGrade = 4;
    GwStory.difficulty = 3;
    GwStory.savedCopy[2] = 1;
    GwStory.savedCopy[15] = 0;
    GwStory.savedCopy[1] = 4;
    GwStory.savedCopy[0] = 4;
    for (i = 0, v = 4; i < 12; i++) {
        if (i >= (u8)GwStory.savedCopy[0]) {
            v = 0;
        }
        GwStory.savedCopy[i + 3] = v;
        v++;
        if (v >= 5) {
            v = 1;
        }
    }
    for (j = 0; j < 6; j++) {
        GwStory.recordDifficulty[j] = j & 3;
        GwStory.recordLastGrade[j] = 4;
        for (i = 0; i < 12; i++) {
            GwStory.recordGrades[j][i] = 4;
        }
    }
    i = 0;
    if (HuPadBtn[0] & 4) {
        i |= 1;
    }
    if (HuPadBtn[0] & 1) {
        i |= 2;
    }
    if (HuPadBtn[0] & 8) {
        i |= 4;
    }
    storyResult_NextAskCreate(&status, i);
    while (status >= 0) {
        HuPrcVSleep();
    }
    storyResult_ExitTimer = 1;
    while (1) {
        HuPrcVSleep();
    }
}

// Set up one sprite of a sprite group.
void storyResult_SprMemberSet(s16 group, s16 index, s16 spr, s16 prio, s16 x, s16 y) {
    HuSprAlphaSet(group, index, 0x100);
    HuSprAttrReset(group, index, 0xFFFF);
    HuSprAttrSet(group, index, 0x9000);
    HuSprScaleSet(group, index, 1.0f, 1.0f);
    HuSprAnmModeSet(group, index, 0);
    HuSprResSet(group, index, spr, 0);
    HuSprPriSet(group, index, prio);
    HuSprPosSet(group, index, x, y);
}

extern StoryResultPos storyResult_MarkPosList[];
extern u8 storyResult_BoardStageList[];
extern u8 storyResult_DuelStageList[];

// Show the grade marks for a range of places on a page: the six board stages, the six duel stages
// (duelPage) or the last battle.
s16 storyResult_GradeMarksShow(u8 *marks, s16 duelPage, s16 start, s16 end, StoryResultEnt *dstEnt, StoryResultEnt *dstMark, StoryResultWork *w) {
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
    s16 grade;

    order = (duelPage) ? storyResult_DuelStageList : storyResult_BoardStageList;
    grp = w->grp;
    spr = (u16 *)w->spr;
    x0 = w->arg->x;
    y0 = w->arg->y;
    ret = -1;
    for (i = start; i < end; i++, order++, dstMark++, dstEnt++) {
        grade = marks[*order] - 1;
        if (grade < 0) {
            ret = i;
            break;
        }
        dstEnt->state = 1;
        dstEnt->unkA = 1;
        s = spr[(s16)grade];
        dstMark->pos = storyResult_MarkPosList[i];
        x = x0 + dstMark->pos.x;
        y = y0 + dstMark->pos.y;
        storyResult_SprMemberSet(grp, i + 0x10, s, 0x4B0, x, y);
        dstMark->state = 1;
        dstMark->unkA = 1;
    }
    return ret;
}

// Show how many of each grade the chart has.
s16 storyResult_GradeTallyShow(StoryResultWork *w) {
    u8 counts[4];
    u8 *marks;
    u8 lastGrade;
    s32 i;
    s16 k;
    s16 n;
    s16 y;
    s16 grp;
    u16 x;
    u16 x0;
    s16 c;

    for (i = 0; i < 4; i++) {
        counts[i] = 0;
    }
    if (w->player < 0) {
        lastGrade = GwStory.lastGrade;
        marks = GwStory.grades;
    } else {
        lastGrade = GwStory.recordLastGrade[w->player];
        marks = GwStory.recordGrades[w->player];
    }
    if (lastGrade != 0) {
        counts[lastGrade - 1]++;
    }
    for (i = 0; i < 12; i++, marks++) {
        if (*marks != 0) {
            counts[*marks - 1]++;
        }
    }
    y = w->arg->y - 8;
    x0 = w->arg->x - 54;
    n = 0;
    grp = w->grp2;
    for (k = 3; k >= 0; k--, y += 14) {
        x = x0;
        c = counts[k];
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
    w->winFlag[5] = 1;
    w->fade2 = 1;
    return 0;
}

// Show how many of each grade a given set of grades has.
s16 storyResult_GradeTallyShowFor(s32 work, u8 lastGrade, u8 *marks) {
    StoryResultWork *w;
    u8 counts[4];
    s32 i;
    s16 k;
    s16 n;
    s16 y;
    s16 grp;
    u16 x;
    u16 x0;
    s16 c;

    w = (StoryResultWork *)work;
    for (i = 0; i < 4; i++) {
        counts[i] = 0;
    }
    if (lastGrade != 0) {
        counts[lastGrade - 1]++;
    }
    for (i = 0; i < 12; i++, marks++) {
        if (*marks != 0) {
            counts[*marks - 1]++;
        }
    }
    y = w->arg->y - 8;
    x0 = w->arg->x - 54;
    n = 0;
    grp = w->grp2;
    for (k = 3; k >= 0; k--, y += 14) {
        x = x0;
        c = counts[k];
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
    w->winFlag[5] = 1;
    w->fade2 = 1;
    return 0;
}

// Show the grade counts of the character's record.
s16 storyResult_GradeTallyShowRecord(s32 work) {
    return storyResult_GradeTallyShowFor(work, GwStory.recordLastGrade[GwStory.chr], GwStory.recordGrades[GwStory.chr]);
}

// Show the grade counts of the saved copy.
s16 storyResult_GradeTallyShowSaved(s32 work) {
    return storyResult_GradeTallyShowFor(work, (u8)GwStory.savedCopy[0xF], (u8 *)&GwStory.savedCopy[3]);
}

extern s32 storyResult_PageMesList[];

// Fill in one page of the chart. Pages: 0 board stages, 1 duel stages, 2 last battle, 3 and 5 grade
// counts of the current chart, 4 of the character's record, 6 of the saved copy.
s16 storyResult_ChartPageShow(s16 page, StoryResultWork *w) {
    StoryResultEnt *next;
    s16 ret = -1;
    s16 duelPage;
    StoryResultEnt *ent;
    u8 *marks;

    HuWinMesClear(w->win[4]);
    HuWinMesSet(w->win[4], storyResult_PageMesList[page], -2, -1);
    w->winFlag[4] = 1;
    duelPage = 0;
    if (page < 2) {
        ent = &w->ent[2];
        if (page == 1) {
            duelPage = 1;
            ent = &w->ent[8];
        }
        if (w->player < 0) {
            marks = GwStory.grades;
        } else {
            marks = GwStory.recordGrades[w->player];
        }
        next = &w->ent[0x10];
        ret = storyResult_GradeMarksShow(marks, duelPage, 0, 6, ent, next, w);
    } else if (page == 2) {
        if (w->player < 0) {
            marks = &GwStory.lastGrade;
        } else {
            marks = &GwStory.recordLastGrade[w->player];
        }
        ent = &w->ent[0xE];
        next = &w->ent[0x16];
        ret = storyResult_GradeMarksShow(marks, 0, 6, 7, ent, next, w);
    } else if (page == 3) {
        ret = storyResult_GradeTallyShow(w);
    } else if (page == 4) {
        ret = storyResult_GradeTallyShowRecord((s32)w);
    } else if (page == 5) {
        ret = storyResult_GradeTallyShow(w);
    } else if (page == 6) {
        ret = storyResult_GradeTallyShowSaved((s32)w);
    }
    return ret;
}

// Process: create the grade chart and animate it until told to close.
void storyResult_ChartProc(void) {
    s16 cur[3];
    s16 delta[3];
    s32 ids[4];
    StoryResultArg *arg;
    s16 *colWin;
    u8 *cycBase;
    s16 grp;
    s16 state;
    s16 toggle;
    s16 fadeWait;
    s16 alphaStep;
    s16 alpha2;
    s16 alphaStep2;
    s16 showColor;
    s16 period;
    s16 timer;
    s16 cycling;
    s16 page;
    s16 prevPage;
    s16 changing;
    s16 colorIdx;
    s16 c;
    s16 hasPartner;
    s16 flag6;
    StoryResultWork *work;
    StoryResultEnt *e;
    StoryResultSprDef *def;
    s16 *p;
    s16 *q;
    u8 *cyc;
    s32 i;
    s16 j;
    s16 spr;
    s16 x;
    s16 y;
    s16 alpha;
    s32 id;
    s16 val;
    s16 px;
    s16 py;

    arg = HuPrcCurrentGet()->user_data;
    work = HuMemAllocTag(0x150, 0x7918);
    memset(work, 0, 0x150);
    work->arg = arg;
    page = 0;
    prevPage = 0;
    e = work->ent;
    hasPartner = 0;
    for (i = 0; i < 0x18; i++, e++) {
        e->spr = -1;
        e->maxAlpha = 0x100;
        e->state = 0;
        e->unkA = 0;
    }
    work->grp2 = work->spr2 = -1;
    colorIdx = -1;
    ids[3] = 0;
    switch (arg->mode) {
        case 0:
        default:
            showColor = 1;
            colorIdx = storyResult_OverallGradeGet(arg->player);
            ids[0] = 0x6101;
            ids[2] = storyResult_DifficultyMesList[GwStory.recordDifficulty[arg->player]];
            ids[3] = storyResult_OverallGradeMesList[colorIdx];
            work->player = arg->player;
            break;
        case 1:
            arg->player = GwStory.chr;
            showColor = 1;
            colorIdx = storyResult_OverallGradeGet(-1);
            ids[0] = 0x6101;
            ids[2] = storyResult_DifficultyMesList[GwStory.difficulty];
            ids[3] = storyResult_OverallGradeMesList[colorIdx];
            work->player = -1;
            break;
        case 2:
            if (storyResult_SavedGradeCount() != 0) {
                hasPartner = 1;
            }
            arg->player = GwStory.chr;
            ids[0] = 0x6100;
            ids[2] = storyResult_DifficultyMesList[GwStory.difficulty];
            work->player = -1;
            showColor = 1;
            if (GwStory.stage == 0xC) {
                colorIdx = storyResult_OverallGradeGet(-1);
                page = 2;
                prevPage = 2;
            } else {
                page = storyResult_StageKindList[GwStory.stage];
                prevPage = page;
            }
            break;
    }
    ids[1] = storyResult_CharNameMesList[arg->player];
    grp = HuSprGrpCreate(0x18, 0);
    j = 0;
    def = storyResult_SprDefList;
    e = work->ent;
    for (i = 0; i < 15U; i++, j++, def++, e++) {
        val = 0x4B0;
        e->spr = spr = espFileLoad(def->id);
        e->pos = def->pos;
        x = e->pos.x + arg->x;
        y = e->pos.y + arg->y;
        if (i >= 2) {
            val = 0x4AF;
        }
        storyResult_SprMemberSet(grp, j, spr, val, x, y);
    }
    HuSprScaleSet(grp, 1, 1.0f, 1.02f);
    if (arg->mode == 2) {
        HuSprColorSet(grp, 1, 0, 0, 0);
        HuSprAlphaSet(grp, 1, 0xFF);
    } else {
        HuSprColorSet(grp, 1, 0, 0, 0);
        HuSprAlphaSet(grp, 1, 0xFF);
    }
    work->ent[1].maxAlpha = 0xFF;
    work->grp = grp;
    spr = espFileLoad(storyResult_CharSprList[arg->player]);
    work->ent[15].spr = spr;
    work->ent[15].pos.x = -0x60;
    work->ent[15].pos.y = -0x4A;
    px = work->ent[15].pos.x + arg->x;
    py = arg->y - 0x4A;
    storyResult_SprMemberSet(grp, 15, spr, 0x4B0, px, py);
    if (hasPartner != 0) {
        spr = espFileLoad(storyResult_CharSprList[((u8 *)GwStory.savedCopy)[1]]);
        work->ent[23].spr = spr;
        work->ent[23].pos.x = -0x60;
        work->ent[23].pos.y = -0x4A;
        px = work->ent[23].pos.x + arg->x;
        py = arg->y - 0x4A;
        storyResult_SprMemberSet(grp, 23, spr, 0x4B0, px, py);
    }
    p = work->spr;
    for (i = 0; i < 4; i++, p++) {
        *p = espFileLoad(storyResult_MarkSprList[i]);
    }
    work->grp2 = HuSprGrpCreate(0xD, 0);
    work->spr2 = espFileLoad(0x15001D);
    y = arg->y - 0x1C;
    for (i = 0; i < 0xD; i++) {
        px = arg->x + (s16)(i * 12 - 24);
        storyResult_SprMemberSet(work->grp2, i, work->spr2, 0x4B0, px, y);
    }
    HuWinPri = 0x190;
    p = work->win;
    q = work->winFlag;
    x = arg->x;
    y = arg->y;
    for (i = 0; i < 6U; i++, p++, q++) {
        *p = HuWinCreate(x + storyResult_WinDefList[i].x, y + storyResult_WinDefList[i].y,
                                storyResult_WinDefList[i].w, storyResult_WinDefList[i].h, 0, 0xC);
        HuWinMesSpeedSet(*p, 0);
        HuWinBGTPLvlSet(*p, 0);
        HuWinMesPalSet(*p, 2, 0xFF, 0x40, 0x40);
        HuWinMesPalSet(*p, 5, 0, 0xB0, 0xC0);
        HuWinMesPalSet(*p, 4, 0x60, 0xFF, 0x40);
        HuWinMesPalSet(*p, 6, 0xFF, 0xFF, 0x40);
        HuWinMesPalFirstSet(*p, 0x40, 0x40, 0x40);
        HuWinBGColSet(*p, 0, 0, 0);
        HuWinMesColSet(*p, 7);
        HuWinMesTPLvlSet(*p, 0);
        *q = 0;
    }
    p = work->win;
    q = work->winFlag;
    HuWinMesSet(work->win[0], ids[0], -1, -1);
    HuWinMesSet(work->win[1], ids[1], -1, -1);
    HuWinMesSet(work->win[2], ids[2], -1, -1);
    work->winFlag[0] = work->winFlag[1] = work->winFlag[2] = 1;
    if (showColor != 0) {
        if (ids[3] != 0) {
            HuWinMesSet(work->win[3], ids[3], -1, -1);
        }
        q[3] = 1;
        HuWinMesPalSet(p[3], 7, storyResult_GradeColorList[colorIdx][0], storyResult_GradeColorList[colorIdx][1],
                           storyResult_GradeColorList[colorIdx][2]);
    }
    HuWinMesSet(p[5], 0x6111, -1, -1);
    storyResult_ChartPageShow(page, work);
    state = 0;
    work->fade2 = 0;
    toggle = 0;
    fadeWait = 0;
    changing = 0;
    alphaStep = 0;
    alpha = 0;
    alphaStep2 = 0;
    alpha2 = 0;
    cycling = 0;
    timer = 0;
    period = 0;
    colWin = &work->win[3];
    flag6 = 0;
    do {
        if ((state == 1 || state == 2) && work->winFlag[0] == 0) {
            arg->state = 0;
        }
        if (fadeWait != 0 && ((alphaStep == 0) & (alphaStep2 == 0))) {
            fadeWait = 0;
            arg->state = 0;
        }
        if (changing != 0) {
            if (alphaStep == 0 && alphaStep2 == 0) {
                changing = 0;
                storyResult_ChartPageShow(page, work);
                alpha = 0;
                alphaStep = 0x33;
                alpha2 = 0;
                alphaStep2 = 0x33;
                fadeWait = 1;
                if (page >= 4) {
                    if (flag6 != 0) {
                        flag6 = 0;
                        if (page == 6) {
                            e = &work->ent[23];
                        } else {
                            e = &work->ent[15];
                        }
                        e->state = 1;
                    }
                    id = 0;
                    if (page == 5) {
                        HuWinMesSet(work->win[0], ids[0], -1, -1);
                        HuWinMesSet(work->win[1], ids[1], -1, -1);
                        HuWinMesSet(work->win[2], ids[2], -1, -1);
                        id = ids[3];
                        c = colorIdx;
                    } else if (page == 4) {
                        c = storyResult_OverallGradeGet(GwStory.chr);
                        HuWinMesSet(work->win[2], storyResult_DifficultyMesList[GwStory.recordDifficulty[GwStory.chr]], -1, -1);
                        id = 0;
                        if (c < 0) {
                            HuWinMesSet(work->win[0], 0x6100, -1, -1);
                        } else {
                            HuWinMesSet(work->win[0], 0x6101, -1, -1);
                            id = storyResult_OverallGradeMesList[c];
                        }
                    } else if (page == 6) {
                        c = storyResult_OverallGradeGet(-2);
                        HuWinMesSet(work->win[1], storyResult_CharNameMesList[((u8 *)GwStory.savedCopy)[1]], -1, -1);
                        HuWinMesSet(work->win[2], storyResult_DifficultyMesList[((u8 *)GwStory.savedCopy)[2]], -1, -1);
                        id = 0;
                        if (c < 0) {
                            HuWinMesSet(work->win[0], 0x6100, -1, -1);
                        } else {
                            HuWinMesSet(work->win[0], 0x6101, -1, -1);
                            id = storyResult_OverallGradeMesList[c];
                        }
                    }
                    if (id != 0) {
                        HuWinMesSet(work->win[3], id, -1, -1);
                        HuWinMesPalSet(work->win[3], 7, storyResult_GradeColorList[c][0], storyResult_GradeColorList[c][1],
                                           storyResult_GradeColorList[c][2]);
                        if (c == 4) {
                            cycling = 1;
                            cyc = cycBase = storyResult_ColorCycleList;
                            period = 6;
                        } else if (c == 3) {
                            cycling = 1;
                            cyc = cycBase = storyResult_ColorCycleList2;
                            period = 8;
                        }
                    } else {
                        HuWinMesClear(work->win[3]);
                    }
                    for (i = 0; i < 4; i++) {
                        work->winFlag[i] = 1;
                    }
                }
            }
        } else if (prevPage != page) {
            alpha = 0xFF;
            alphaStep = -0x33;
            alpha2 = 0xFF;
            alphaStep2 = -0x33;
            work->winFlag[4] = 1;
            if (prevPage >= 3) {
                work->winFlag[5] = 1;
                work->fade2 = 1;
            }
            for (e = work->ent, i = 0; i < 0x18; i++, e++) {
                if (e->unkA > 0) {
                    e->unkA = 0;
                    e->state = 1;
                }
            }
            if (page >= 4) {
                cycling = 0;
                for (i = 0; i < 4; i++) {
                    work->winFlag[i] = 1;
                }
            }
            if (page == 6 || prevPage == 6) {
                flag6 = 1;
                if (page == 6) {
                    e = &work->ent[15];
                } else {
                    e = &work->ent[23];
                }
                e->state = 2;
            }
            prevPage = page;
            changing = 1;
        }
        if (state != arg->state) {
            e = work->ent;
            switch (arg->state) {
                case 0:
                    break;
                case 0xFF:
                    break;
                case 1:
                    if (toggle == 0) {
                        toggle = 1;
                        alphaStep = 0x24;
                        alpha2 = 0;
                        alphaStep2 = 0x24;
                        e[0].state = toggle;
                        e[1].state = toggle;
                        e[15].state = toggle;
                        alpha = 0;
                        if (colorIdx == 4) {
                            cycling = 1;
                            cyc = cycBase = storyResult_ColorCycleList;
                            period = 6;
                        } else if (colorIdx == 3) {
                            cycling = 1;
                            cyc = cycBase = storyResult_ColorCycleList2;
                            period = 8;
                        }
                    }
                    break;
                case 2:
                    if (toggle != 0) {
                        toggle = 0;
                        alpha = 0xFF;
                        alphaStep = -0x24;
                        alpha2 = 0xFF;
                        alphaStep2 = -0x24;
                        e[0].state = 1;
                        e[1].state = 1;
                        e[15].state = 1;
                        for (q = work->winFlag, i = 0; i < 5; i++, q++) {
                            *q = 1;
                        }
                        e = work->ent;
                        if (prevPage >= 3) {
                            work->winFlag[5] = 1;
                            work->fade2 = 1;
                        }
                        for (i = 0; i < 0x18; i++, e++) {
                            if (e->unkA > 0) {
                                e->unkA = 0;
                                e->state = 1;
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
                case 5:
                    i = 0;
                    goto setpage;
                case 6:
                    i = 1;
                    goto setpage;
                case 7:
                    i = 2;
                    goto setpage;
                case 8:
                    i = 3;
                    goto setpage;
                case 9:
                    i = 4;
                    goto setpage;
                case 10:
                    i = 5;
                    if (page != 4 && page != 6) {
                        arg->state = 8;
                        i = 3;
                    }
                    goto setpage;
                case 11:
                    i = 6;
                setpage:
                    if (page == i) {
                        arg->state = 0;
                    }
                    page = i;
                    break;
            }
            state = arg->state;
        }
        if (cycling != 0) {
            if (timer != 0) {
                timer--;
                cur[0] -= delta[0];
                cur[1] -= delta[1];
                cur[2] -= delta[2];
                HuWinMesPalSet(*colWin, 7, (u8)cur[0], (u8)cur[1], (u8)cur[2]);
            } else {
                cur[0] = cyc[0];
                cur[1] = cyc[1];
                cur[2] = cyc[2];
                HuWinMesPalSet(*colWin, 7, (u8)cur[0], (u8)cur[1], (u8)cur[2]);
                cyc += 3;
                if (cyc[0] == 0 && cyc[1] == 0 && cyc[2] == 0) {
                    cyc = cycBase;
                }
                delta[0] = (cur[0] - cyc[0]) / period;
                delta[1] = (cur[1] - cyc[1]) / period;
                delta[2] = (cur[2] - cyc[2]) / period;
                timer = period - 1;
            }
        }
        if (alphaStep != 0) {
            alpha += alphaStep;
            val = 0;
            if (alpha >= 0xFF) {
                alphaStep = 0;
                alpha = 0xFF;
                val = 1;
            } else if (alpha <= 0) {
                alphaStep = 0;
                alpha = 0;
                val = 1;
            }
            for (e = work->ent, i = 0; i < 0x18; i++, e++) {
                if (e->state > 0) {
                    if (e->state == 1) {
                        e->state = 2;
                        HuSprAttrReset(grp, i, 0x8000);
                    }
                    if (val) {
                        e->state = 0;
                    }
                    if (alpha == 0) {
                        HuSprAttrSet(grp, i, 0x8000);
                    }
                    if (alpha >= e->maxAlpha) {
                        HuSprAlphaSet(grp, i, e->maxAlpha);
                    } else {
                        HuSprAlphaSet(grp, i, alpha);
                    }
                }
            }
            if (work->fade2 != 0) {
                if (val) {
                    work->fade2 = 0;
                }
                x = work->grp2;
                for (i = 0; i < 0xD; i++) {
                    if (alpha == 0) {
                        HuSprAttrSet(x, i, 0x8000);
                    }
                    HuSprAlphaSet(x, i, alpha);
                }
            }
        }
        if (alphaStep2 != 0) {
            alpha2 += alphaStep2;
            val = 0;
            if (alpha2 >= 0xFF) {
                alphaStep2 = 0;
                alpha2 = 0xFF;
                val = 1;
            } else if (alpha2 <= 0) {
                alphaStep2 = 0;
                alpha2 = 0;
                val = 1;
            }
            for (p = work->win, q = work->winFlag, i = 0; i < 6; i++, p++, q++) {
                if (*q > 0) {
                    if (val) {
                        *q = 0;
                    }
                    HuWinMesTPLvlSet(*p, alpha2);
                }
            }
        }
        HuPrcVSleep();
    } while (state != 0xFF);
    HuSprGrpKill(grp);
    for (e = work->ent, i = 0; i < 0x17U; i++, e++) {
        if (e->spr >= 0) {
            HuSprKill(e->spr);
        }
    }
    p = work->spr;
    HuSprGrpKill(work->grp2);
    HuSprKill(work->spr2);
    for (i = 0; i < 4; i++, p++) {
        if (*p >= 0) {
            HuSprKill(*p);
        }
    }
    for (p = work->win, i = 0; i < 6U; i++, p++) {
        HuWinKill(*p);
    }
    HuMemFree(work);
    arg->state = 0;
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern u8 storyResult_GradeScoreList[];
extern u8 storyResult_OverallScoreList[];
extern u8 storyResult_OverallLimitList[];

// Work out the overall grade from the twelve stage grades and the last battle's, or -1 if not
// finished.
s16 storyResult_OverallGradeGet(s16 player) {
    u8 *last;
    u8 *marks;
    s16 sum;
    s32 i;
    s16 j;

    if (player >= 6) {
        return -1;
    }
    if (player < 0) {
        if (player == -2) {
            last = (u8 *)&GwStory.savedCopy[15];
            marks = (u8 *)&GwStory.savedCopy[3];
        } else {
            last = &GwStory.lastGrade;
            marks = GwStory.grades;
        }
    } else {
        last = &GwStory.recordLastGrade[player];
        marks = GwStory.recordGrades[player];
    }
    if (*last == 0) {
        return -1;
    }
    if (*last > 4) {
        *last = 4;
    }
    sum = storyResult_OverallScoreList[*last];
    for (i = 0; i < 12; i++, marks++) {
        if (*marks == 0) {
            return -1;
        }
        if (*marks > 4) {
            *marks = 4;
        }
        sum += storyResult_GradeScoreList[*marks];
    }
    for (j = 0; j < 4; j++) {
        if (sum < storyResult_OverallLimitList[j]) {
            break;
        }
    }
    return j;
}

// Start a grade chart process. Mode 0 shows a character's record, 1 the current grades as a
// finished chart and 2 the chart after a stage.
Process *storyResult_ChartCreate(s16 mode, s16 player) {
    StoryResultArg *arg;
    Process *prc;

    if ((mode == 0 || mode == 1) && storyResult_OverallGradeGet(player) < 0) {
        return NULL;
    }
    arg = HuMemAllocTag(0xC, 0x7918);
    memset(arg, 0, 0xC);
    arg->x = 0xA0;
    arg->y = 0x78;
    arg->mode = mode;
    arg->player = player;
    prc = omAddPrcObj(storyResult_ChartProc, 0x4000, 0x1000, 0);
    prc->user_data = arg;
    return prc;
}

// Ask a grade chart to close and free it.
s32 storyResult_ChartKill(Process *process) {
    StoryResultPrcData *data;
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

// Grade a four-player stage from the lead in stars and coins.
s32 storyResult_BoardGradeGet(s16 player) {
    s16 stars;
    s16 best;
    s32 i;

    s32 ret;
    s16 coins;
    u32 better;

    stars = GwPlayer[player].star;
    best = 0;
    for (i = 0; i < 4; i++) {
        if (i != player && best < GwPlayer[i].star) {
            best = GwPlayer[i].star;
        }
    }
    i = stars - best;
    if (i >= 2) {
        ret = 4;
    } else if (i == 1) {
        ret = 3;
    } else {
        coins = GwPlayer[player].coin;
        best = 0;
        for (i = 0; i < 4; i++) {
            if (i != player && GwPlayer[i].star >= stars && best < GwPlayer[i].coin) {
                best = GwPlayer[i].coin;
            }
        }
        better = coins > best;
        ret = 1;
        if (better) {
            ret = 2;
        }
    }
    return ret;
}

// Grade a duel stage from the lead in stars.
s16 storyResult_DuelGradeGet(s16 player) {
    s32 lead;
    s16 grade;
    s8 stars;
    s8 oppStars;
    s32 opp;

    stars = GwPlayer[player].star;
    opp = player == 0;
    oppStars = GwPlayer[opp].star;
    lead = stars - oppStars;
    if (lead >= 3) {
        grade = 4;
    } else if (lead == 2) {
        grade = 3;
    } else if (lead == 1) {
        grade = 2;
    } else {
        grade = 1;
    }
    return grade;
}

// Grade the last kind of stage from the player's bonus coin value.
s32 storyResult_BonusGradeGet(s16 player) {
    s16 index = GwPlayer[player].bonusCoin;
    s32 ret = 0;

    if (index >= 0) {
        ret = storyResult_BonusGradeList[index];
    }
    return ret;
}

s32 storyResult_BoardGradeGet(s16 p);

// Grade the stage just played according to its kind.
s16 storyResult_StageGradeGet(void) {
    s16 mode;
    s16 n;
    s16 chr;
    s16 i;
    s16 ret;

    mode = storyResult_StageKindList[GwStory.stage];
    n = 4;
    if (mode != 0) {
        n = 2;
    }
    chr = GwStory.chr;
    for (i = 0; i < n; i++) {
        if (GwPlayer[i].chr == chr) {
            break;
        }
    }
    if (i >= n) {
        return 0;
    }
    ret = 0;
    switch (mode) {
        case 0:
            ret = storyResult_BoardGradeGet(i);
            break;
        case 1:
            ret = storyResult_DuelGradeGet(i);
            break;
        case 2:
            ret = storyResult_BonusGradeGet(i);
            break;
    }
    return ret;
}
