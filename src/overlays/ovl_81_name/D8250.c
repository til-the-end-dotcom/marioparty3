#include "common.h"
#include "ovl_81.h"

typedef struct NameF1340Args {
    /* 0x00 */ s32 arg0;
    /* 0x04 */ s16 arg2;
} NameF1340Args;

typedef struct NamePauseMesWork {
    /* 0x00 */ s32 *mes;
    /* 0x04 */ u16 unk_04;
} NamePauseMesWork;

extern u32 mbdPlayerMotionFileTbl[];
extern u8 mbdPlayerModelTbl[];
extern s16 mbdPauseWinSize[];
extern s32 mbdPauseMesConfirm;
extern s8 D_800A176D_main;
extern s16 mbdGuideFlag;
extern s16 D_800D10F2_main;
extern s16 mbdGuideShownF;
extern UnkMBGuideData *mbdGuideData;
extern s32 mbdPauseCharSprTbl[];
extern s32 mbdPauseIconSprTbl[];
extern s8 mbdPausePadIconTbl[];
extern s8 mbdPauseComIconTbl[];
extern s16 mbdPauseCursorXTbl[];
extern s16 mbdPauseCursorYTbl[];
extern s16 mbdPauseCursorMoveTbl[][4];
extern u16 D_800C9520_main[];
extern s16 mbdPauseArg;
extern s32 mbdPauseTurnNumF;
extern s16 mbdPauseWinId1;
extern s16 mbdPauseWinId2;
extern u16 D_800D5558_main[];
extern u8 mbdPauseColorTbl[][3];
extern s32 mbdPauseColorNo;
extern s32 mbdPauseMesExplainTbl[];
extern s32 mbdPauseMesComMgTbl[];
extern s32 mbdPauseMesSpeedTbl[];
extern s32 mbdPauseMesWalkTbl[];
extern s32 mbdPauseMesSaveTbl[];
extern s32 mbdPauseMesQuit2;
extern s32 mbdPauseMesQuit1;
extern s16 mbdPauseCursorRedraw;
extern u32 *mbdPlayerMotionTbl[];
extern u8 mbdPlayerModelNoMotTbl[];
extern u8 mbdPauseComLevelTbl[];
extern s32 mbdPauseHelpMesTbl[];
extern s32 mbdPauseMapFileTbl[];
extern s32 mbdPauseHelpWin1;
extern s32 mbdPauseHelpWin2;
extern s16 mbdPauseCursorSel;
extern s32 mbdPauseQuitMes[];
extern s32 mbdPauseMesTurnTbl[];
extern s32 mbdPauseMesQuit3;

s32 HuCharDataIdTableGet(s16, s16, s16);
void Duel_ClearPartnerObjects(void);
s32 MBDStatusHideCheck(void);
void sMBDPausePadCursorPosSet(UnkBoard4 *, s16);
void sMBDPausePadFlashSet(s16 arg0);
void sMBDPausePadFlashMain(void);
void MBDPauseDlgMesSet(s16 arg0, s32 arg1);
void sMBDPausePadSwap(GW_PLAYER *arg0, s16 arg1);
s32 sMBDPausePadNextGet(GW_PLAYER *arg0, s16 arg1);
void MBDPlayerComLevelSet(s32 player, u8 difficulty);
void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);
UnkBoard8 *MBDPauseTurnNumCreate(void);
void MBDGuidePosSet(UnkMBGuideData *arg0, s16 arg1, s16 arg2);
static s32 sMBDPausePadHumanCheck(s16 arg0);
static s16 MBDPauseMainScrExec(s32 arg0);
static s32 MBDPausePadCfgExec(s32 arg0);
static s32 MBDPauseOptionExec(s32 arg0);
static s32 MBDPauseQuitWinExec(s32 arg0);
GW_PLAYER *MBDGetPlayerStruct(s32);
void MBDModelChange(Object *, u8);
void MBDPartnerMotionSpeedSet(s32, f32);
void MBDPartnerModelKillAll(void);
void Hu3DModelAttrChange(s16, s32, s32);
void HuCharTexAnimAttrChange(s16, s16, s32, s32);
u8 HuSprAnimDataLoad(s32);
void HuCharTexAnimStart(s16, s16, s16, s16);
void MBDPauseMesMain(void);
UnkMBGuideData *MBDGuideCreate(u32 *arg0, s32 arg1);
void MBDGuideKill(UnkMBGuideData *arg0);
void sMBDPauseGuideMove(UnkMBGuideData *arg0, s16 arg1);
Process *MBDPauseMesCreate(s32 arg0, s32 arg1, s32 arg2);
void sMBDPauseMesKill(Process *arg0);
s16 sMBDPauseWinInputGet(void);
void sMBDPauseOptionSprSet(UnkBoard8 *arg0, s32 arg1);

// is there some kind of macro at play here? the cast to u8 is weird because `work` used to be u8[] in mp1/mp2
void MBDGuideFaceCreate(Object *arg0, s16 arg1, s16 arg2, s32 arg3) {
    arg0->omObj1->work[0] = (u8)HuCharTexAnimLoad(arg0->omObj1->model[0], arg1, arg2, arg3);
    arg0->omObj1->work[1] = (u8)arg1;
    arg0->omObj1->work[2] = (u8)arg2;
}

// Create a player's eye animation.
void MBDPlayerEyeMotionCreate(GW_PLAYER *player, s16 arg1, s16 arg2) {
    s16 chr = player->chr;
    Object *obj = player->player_obj;
    s32 r = HuCharDataIdTableGet(chr, arg1, arg2);

    if (r != -1) {
        obj->omObj1->work[0] = (u8)HuCharTexAnimLoad(obj->omObj1->model[0], arg1, chr, r);
        obj->omObj1->work[1] = (u8)arg1;
        obj->omObj1->work[2] = (u8)chr;
    }
}

// Empty.
void MBDStub2(void) {
}

// Set the guide's face.
void MBDGuideFaceSet(Object *obj, s32 arg) {
    HuAnimDataRelease(obj->omObj1->work[0]);
    obj->omObj1->work[0] = HuSprAnimDataLoad(arg);
    HuCharTexAnimStart(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
}

// Change a player's eye animation.
void MBDPlayerEyeMotionSet(GW_PLAYER *player, s16 arg1) {
    Object *obj = player->player_obj;
    s32 r = HuCharDataIdTableGet((s16)obj->omObj1->work[2], (s16)obj->omObj1->work[1], arg1);

    if (r != -1) {
        HuAnimDataRelease(obj->omObj1->work[0]);
        obj->omObj1->work[0] = HuSprAnimDataLoad(r);
        HuCharTexAnimStart(obj->omObj1->model[0], obj->omObj1->work[1], obj->omObj1->work[2], obj->omObj1->work[0]);
    }
}

// Turn the eye animation on.
void MBDPlayerEyeOn(Object *obj) {
    HuCharTexAnimAttrChange((s16)obj->omObj1->work[1], (s16)obj->omObj1->work[2], 1, 1);
}

// Turn the eye animation off.
void MBDPlayerEyeOff(Object *obj) {
    HuCharTexAnimAttrChange((s16)obj->omObj1->work[1], (s16)obj->omObj1->work[2], 1, 0);
}

// Get the text number used by the pause menu.
s32 MBDPauseMesNumGet(s32 arg0) {
    return arg0;
}

// Show a number with digit sprites.
void sMBDPauseNumSprSet(UnkBoard8 *arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    u8 temp_s0;
    void *temp_s5;
    s32 i;

    temp_s5 = DataRead(0x13008A);
    sprintf(D_800D5218_main, "%2d", arg2);

    for (i = 0; i < 2; i++) {
        temp_s0 = D_800D5218_main[i];
        arg0->model[arg1] = HuSprResRead(temp_s5);
        if (temp_s0 != 0x20) {
            HuSprResSet(arg0->spriteGroup, arg1, arg0->model[arg1], temp_s0 - 0x30);
        } else {
            HuSprResSet(arg0->spriteGroup, arg1, arg0->model[arg1], 0xA);
        }

        HuSprPriSet(arg0->spriteGroup, arg1, 7);
        HuSprAttrSet(arg0->spriteGroup, arg1, 0x01001000);
        HuSprPosSet(arg0->spriteGroup, arg1, arg3, arg4);
        HuSprColorSet(arg0->spriteGroup, arg1, mbdPauseColorTbl[mbdPauseColorNo][0], mbdPauseColorTbl[mbdPauseColorNo][1], mbdPauseColorTbl[mbdPauseColorNo][2]);
        arg1 += 1;
        arg3 += 0xE;
    }
    DataClose(temp_s5);
}

// Create the turn counter of the pause menu.
UnkBoard8 *MBDPauseTurnNumCreate(void) {
    UnkBoard8 *board = (UnkBoard8 *)MBDSprSetCreate(0x10, 0);
    void *data;

    if (GwSystem.playMode & 4) {
        data = DataRead(0x13008B);
        mbdPauseColorNo = 2;
    } else if (GwSystem.total_turns == 20) {
        mbdPauseColorNo = 0;
        data = DataRead(0x130084);
    } else {
        mbdPauseColorNo = 1;
        data = DataRead(0x130086);
    }
    board->model[0] = HuSprResRead(data);
    HuSprResSet(board->spriteGroup, 0, board->model[0], 0);
    HuSprPriSet(board->spriteGroup, 0, 7);
    HuSprAttrSet(board->spriteGroup, 0, 0x1000);
    HuSprPosSet(board->spriteGroup, 0, 0xA0, 0x73);
    HuSprColorSet(board->spriteGroup, 0, mbdPauseColorTbl[mbdPauseColorNo][0], mbdPauseColorTbl[mbdPauseColorNo][1], mbdPauseColorTbl[mbdPauseColorNo][2]);
    DataClose(data);
    if (GwSystem.total_turns == 20) {
        data = DataRead(0x130088);
    } else {
        data = DataRead(0x130089);
    }
    board->model[1] = HuSprResRead(data);
    HuSprResSet(board->spriteGroup, 1, board->model[1], 0);
    HuSprPriSet(board->spriteGroup, 1, 7);
    HuSprAttrSet(board->spriteGroup, 1, 0x1000);
    HuSprPosSet(board->spriteGroup, 1, 0xA0, 0x90);
    HuSprColorSet(board->spriteGroup, 1, mbdPauseColorTbl[mbdPauseColorNo][0], mbdPauseColorTbl[mbdPauseColorNo][1], mbdPauseColorTbl[mbdPauseColorNo][2]);
    DataClose(data);
    if (GwSystem.total_turns == 20) {
        sMBDPauseNumSprSet(board, 2, 20, 0xCB, 0x90);
        sMBDPauseNumSprSet(board, 4, GwSystem.current_turn, 0xA1, 0x90);
    }
    data = DataRead(0x130083);
    board->model[6] = HuSprResRead(data);
    HuSprResSet(board->spriteGroup, 6, board->model[6], 0);
    HuSprPriSet(board->spriteGroup, 6, 7);
    HuSprAttrSet(board->spriteGroup, 6, 0x1000);
    HuSprPosSet(board->spriteGroup, 6, 0xA0, 0x3C);
    DataClose(data);
    data = DataRead(mbdPauseMapFileTbl[GwSystem.current_board_index]);
    board->model[7] = HuSprResRead(data);
    HuSprResSet(board->spriteGroup, 7, board->model[7], 0);
    HuSprPriSet(board->spriteGroup, 7, 6);
    HuSprAttrSet(board->spriteGroup, 7, 0x1000);
    HuSprPosSet(board->spriteGroup, 7, 0xA0, 0x22);
    DataClose(data);
    return board;
}

// Remove the turn counter.
void sMBDPauseTurnNumKill(UnkBoard4 *arg0) {
    MBDSprSetKill(arg0);
}

// First page of the pause menu.
s16 MBDPauseMainScrExec(s32 arg0) {
    Unk3 *temp_s2;
    Unk3 *temp_s3;
    s16 var_s0;
    UnkBoard8 *temp_s1;

    temp_s3 = MBDHelpWinPosCreate(0xA, 0xAE, 0);
    temp_s2 = MBDHelpWinPosCreate(5, 0xBC, 0);
    temp_s1 = MBDPauseTurnNumCreate();
    HuPrcVSleep();

    while (1) {
        HuPrcVSleep();
        if (D_800D5558_main[arg0] & 0x8000) {
            var_s0 = 4;
            break;
        } else if (D_800D5558_main[arg0] & 0x1000) {
            var_s0 = 0;
            break;
        }
    }

    sMBDPauseTurnNumKill(temp_s1);
    MBDHelpWinKill(temp_s3);
    MBDHelpWinKill(temp_s2);
    return var_s0;
}

// Move the guide in the pause menu.
void sMBDPauseGuideMove(UnkMBGuideData *arg0, s16 arg1) {
    s32 i;
    Object *obj;
    s16 temp_s2;
    s16 temp = arg0->spriteGroup;

    obj = arg0->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    temp_s2 = (arg1 - temp) / 14;

    for (i = 0; i < 14; i++) {
        temp = arg0->spriteGroup;
        MBDGuidePosSet(arg0, (temp + temp_s2), 8);
        HuPrcVSleep();
    }
    MBDGuidePosSet(arg0, arg1, 8);
}

// Set the message of the pause window.
void MBDPauseDlgMesSet(s16 arg0, s32 arg1) {
    HuWinMesClear(arg0);
    HuWinMesSet(arg0, MBDPauseMesNumGet(arg1), -1, -1);
}

// Set the help message.
void MBDPauseHelpMesSet(s32 window, s16 index) {
    HuWinMesClear(window);
    HuWinMesSet(window, mbdPauseHelpMesTbl[index], -2, -2);
}

// Create a help message window.
s32 MBDPauseHelpMesCreate(s16 arg0, s16 arg1, s16 arg2) {
    s16 sp18[2];
    s16 sp20[2];
    s32 win;

    HuWinMesMaxSizeGet(1, sp18, mbdPauseHelpMesTbl[0]);
    HuWinMesMaxSizeGet(1, sp20, mbdPauseHelpMesTbl[1]);

    if (sp20[0] > sp18[0]) {
        mbdPauseWinSize[0] = sp20[0];
    } else {
        mbdPauseWinSize[0] = sp18[0];
    }
    mbdPauseWinSize[1] = sp18[1];
    arg1 += 0xA0;
    win = HuWinCreate(arg1 - (mbdPauseWinSize[0] / 2), arg2,
                             mbdPauseWinSize[0], mbdPauseWinSize[1], 0, 4);
    HuWinPriSet(win, 9);
    HuWinBGTPLvlSet(win, 0);
    HuWinMesSpeedSet(win, 0);
    HuWinAttrChange(win, 0, 0x20000);
    MBDPauseHelpMesSet(win, arg0);
    return win;
}

// Run a pause menu message window.
void MBDPauseMesMain(void) {
    NamePauseMesWork *work;
    s32 *mes;
    s16 sel;
    s16 sel2;
    s16 prev;
    s32 help;
    s32 i;
    GW_SYSTEM *system;

    work = HuPrcCurrentGet()->user_data;

    mes = work->mes;
    sel = work->unk_04;
    system = &GwSystem;
    prev = -1;

    if (mbdPauseTurnNumF != 0) {
        mbdPauseHelpWin1 = MBDPauseHelpMesCreate(0, 0, 0x92);
        mbdPauseHelpWin2 = MBDPauseHelpMesCreate(2, 0x64, 0x92);
    }

    while (1) {
        if (mbdPauseTurnNumF != 0) {
            sel2 = mbdPauseCursorSel;
        } else {
            sel2 = HuWinChoiceNoGet(sel);
        }

        if (((sel2 != prev) && (sel2 != -1)) || (mbdPauseCursorRedraw != 0)) {
            if ((mbdPauseCursorRedraw == 0) && (mbdPauseTurnNumF != 0)) {
                switch (sel2) {
                    case 0:
                    case 7:
                        MBDPauseHelpMesSet(mbdPauseHelpWin1, 0);
                        break;
                    default:
                        MBDPauseHelpMesSet(mbdPauseHelpWin1, 1);
                }
            }

            prev = sel2;
            mbdPauseCursorRedraw = 0;

            switch (mes[prev]) {
                case 0x5102:
                    for (i = 0; i < 2; i++) {
                        if (GwPlayer[i].stat & 1) {
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5104), i);
                        } else {
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5103), i);
                        }
                    }
                    break;

                case 0x5105:
                    if (system->show_minigame_explanations == 0) {
                        HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5106), 0);
                    } else {
                        HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5107), 0);
                    }
                    break;

                case 0x5108:
                    switch (system->message_speed) {
                        case 0:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5109), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x510A), 0);
                            break;
                        case 2:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x510B), 0);
                            break;
                    }
                    break;

                case 0x510C:
                    switch (system->save_mode) {
                        case 0:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x510D), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x510E), 0);
                            break;
                        case 2:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x510F), 0);
                            break;
                    }
                    break;

                case 0x5121:
                    switch (system->walk_speed) {
                        case 0:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5122), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5123), 0);
                            break;
                        case 2:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5124), 0);
                            break;
                    }
                    break;

                case 0x5127:
                    switch (system->show_com_minigames) {
                        case 0:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5128), 0);
                            break;
                        case 1:
                            HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x5129), 0);
                            break;
                    }
                    break;

                case 0x512C:
                    if (_CheckFlag(0x20) != 0) {
                        HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x512B), 0);
                    } else {
                        HuWinInsertMesSet(mbdGuideData->amount, MBDPauseMesNumGet(0x512A), 0);
                    }
                    break;
            }

            MBDPauseDlgMesSet(mbdGuideData->amount, mes[prev]);
        }
        HuPrcVSleep();
    }
}

// draws a message?
Process *MBDPauseMesCreate(s32 arg0, s32 arg1, s32 arg2) {
    Process *process = omAddPrcObj(MBDPauseMesMain, 0x1005, 0, 0x40);
    NameF1340Args *args = HuMemMemoryAlloc(process->heap, sizeof(NameF1340Args));

    process->user_data = args;
    args->arg0 = arg0;
    args->arg2 = arg2;
    mbdPauseTurnNumF = arg1;
    return process;
}

// Remove a pause message.
void sMBDPauseMesKill(Process *arg0) {
    if (mbdPauseTurnNumF != 0) {
        HuWinKill(mbdPauseWinId1);
        HuWinKill(mbdPauseWinId2);
    }
    omDelPrcObj(arg0);
}

// Create the quit question window.
s16 MBDPauseQuitMesCreate(s32 mess, s16 y) {
    s16 size[2];
    s16 window;

    HuWinMesMaxSizeGet(1, size, mess);
    window = HuWinCreate(160 - size[0] / 2, y, size[0], size[1], 0, 0);
    HuWinMesSet(window, mess, -1, -1);
    return window;
}

// Read the input for a pause window.
s16 sMBDPauseWinInputGet(void) {
    s16 var_t0;
    s16 var_a1;

    var_t0 = 0;
    var_a1 = D_800CC69C_main->unk64;
    while (D_800CC69C_main[var_a1].unk64 != -1) {
        if (D_800CC69C_main[var_a1].unk_38 & 0x40) {
            var_t0 |= (u8)D_800CC69C_main[var_a1].unk20; // TODO: why required cast?
        }
        var_a1 = D_800CC69C_main[var_a1].unk64;
    }

    if (GwSystem.playMode & 4) {
        var_t0 = 1;
    }
    return var_t0;
}

// Show the current value of one option.
void sMBDPauseOptionSprSet(UnkBoard8 *arg0, s32 arg1) {
    void *data;
    s32 dataNum;
    GW_SYSTEM *system = &GwSystem;

    switch (arg1) {
        case 1:
            dataNum = mbdPauseMesExplainTbl[system->show_minigame_explanations];
            break;
        case 2:
            dataNum = mbdPauseMesComMgTbl[system->show_com_minigames];
            break;
        case 5:
            dataNum = mbdPauseMesSpeedTbl[system->message_speed];
            break;
        case 4:
            dataNum = mbdPauseMesWalkTbl[system->walk_speed];
            break;
        case 6:
            dataNum = mbdPauseMesSaveTbl[system->save_mode];
            break;
        case 3:
            if (_CheckFlag(0x20) != 0) {
                dataNum = mbdPauseMesQuit2;
            } else {
                dataNum = mbdPauseMesQuit1;
            }
            break;
        default:
            return;
    }

    data = DataRead(dataNum);
    HuSprKill(arg0->model[arg1]);
    arg0->model[arg1] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(arg0->spriteGroup, arg1, arg0->model[arg1], 0);
    HuSprPriSet(arg0->spriteGroup, arg1, 8);
    HuSprAttrSet(arg0->spriteGroup, arg1, 0x1000);
    HuSprPosSet(arg0->spriteGroup, arg1,
                       ((arg1 % 4) << 6) + 0x46,
                       ((arg1 / 4) * 0x3C) + 0x3C);
    mbdPauseCursorRedraw = 1;
}

// Run the options page of the pause menu.
static s32 MBDPauseOptionExec(s32 arg0) {
    void *data;
    Process *mesProc;
    UnkBoard4 *icons;
    UnkBoard4 *cursor;
    s32 dataNum;
    s8 ret;
    s16 sel;
    s16 prevSel;
    s32 i;
    u8 sleepFlag;
    GW_SYSTEM *system;
    GW_COMMON *common = &GwCommon;
    s8 temp;

    ret = 4;
    sel = 0;
    prevSel = 0;
    mesProc = NULL;
    icons = NULL;
    cursor = NULL;
    sleepFlag = 0;
    system = &GwSystem;

    if (!mbdGuideShownF) {
        sel = mbdPauseCursorSel;
        prevSel = sel;
        icons = MBDSprSetCreate(8, 0);

        for (i = 0; i < 8; i++) {
            switch (i) {
                case 0:
                    if ((sMBDPauseWinInputGet()) != 0) {
                        dataNum = mbdPauseMesQuit3;
                    } else {
                        dataNum = mbdPauseMesTurnTbl[0];
                    }
                    break;
                case 1:
                    dataNum = mbdPauseMesExplainTbl[system->show_minigame_explanations];
                    break;
                case 2:
                    dataNum = mbdPauseMesComMgTbl[system->show_com_minigames];
                    break;
                case 5:
                    dataNum = mbdPauseMesSpeedTbl[system->message_speed];
                    break;
                case 4:
                    dataNum = mbdPauseMesWalkTbl[system->walk_speed];
                    break;
                case 6:
                    dataNum = mbdPauseMesSaveTbl[system->save_mode];
                    break;
                case 3:
                    if (_CheckFlag(0x20) != 0) {
                        dataNum = mbdPauseMesQuit2;
                    } else {
                        dataNum = mbdPauseMesQuit1;
                    }
                    break;
                default:
                    dataNum = mbdPauseMesTurnTbl[i];
                    break;
            }

            data = DataRead(dataNum);
            icons->unk_0C[i] = HuSprResRead(data);
            DataClose(data);
            HuSprResSet(icons->unk_0A, i, icons->unk_0C[i], 0);
            HuSprPriSet(icons->unk_0A, i, 8);
            HuSprAttrSet(icons->unk_0A, i, 0x1000);
            HuSprPosSet(icons->unk_0A, i,
                               ((i % 4) << 6) + 0x46,
                               ((i / 4) * 0x3C) + 0x3C);
        }

        if (mbdGuideData == NULL) {
            HuPrcVSleep();
            mbdGuideData = MBDGuideCreate(0, 8);
            HuVecCopyXYZ(&mbdGuideData->obj->scale, 1.0f, 1.0f, 1.0f);
            HuWinTabSet(mbdGuideData->amount, 0x2C);
            MBDModelTempAllocFree(mbdGuideData->obj);
            Hu3DModelAttrChange(mbdGuideData->obj->omObj1->model[0], 0x8000, 0x8000);
            mbdGuideData->obj->flags |= 0x10;
            MBDGuidePosSet(mbdGuideData, 0x104, 8);
            sMBDPauseGuideMove(mbdGuideData, 0x69);
            HuWinStyledPriSet(mbdGuideData->amount, 5);
            HuWinStyledOpen(mbdGuideData->amount, 1);
        }

        cursor = MBDSprSetCreate(1, 0);
        data = DataRead(0x13009C);
        cursor->unk_0C[0] = HuSprResRead(data);
        DataClose(data);
        HuSprResSet(cursor->unk_0A, 0, cursor->unk_0C[0], 0);
        HuSprPriSet(cursor->unk_0A, 0, 7);
        HuSprAttrSet(cursor->unk_0A, 0, 0x1000);
        HuSprPosSet(cursor->unk_0A, 0,
                           ((mbdPauseCursorSel % 4) * 64) + 0x2A,
                           ((mbdPauseCursorSel / 4) * 60) + 0x20);

        mesProc = MBDPauseMesCreate((s32)mbdPauseQuitMes, 1, -1);

    restart:
        while (1) {
            HuPrcVSleep();

            if (D_800D0590_main[arg0] & 0x200) {
                sel--;
                if ((sel == 3) || (sel == -1)) {
                    sel += 4;
                }
            }
            if (D_800D0590_main[arg0] & 0x100) {
                sel++;
                if ((sel == 4) || (sel == 8)) {
                    sel -= 4;
                }
            }
            if (D_800D0590_main[arg0] & 0x800) {
                sel -= 4;
                if (sel < 0) {
                    sel += 8;
                }
            }
            if (D_800D0590_main[arg0] & 0x400) {
                sel += 4;
                if (sel >= 8) {
                    sel -= 8;
                }
            }

            if (D_800C9520_main[arg0] & 0x8000) {
                HuAudFXPlay(2);
                break;
            }
            if (D_800C9520_main[arg0] & 0x4000) {
                HuAudFXPlay(4);
                sel = -1;
                break;
            }

            if (sel != -1) {
                mbdPauseCursorSel = sel;
            }
            if (prevSel != sel) {
                prevSel = sel;
                HuAudFXPlay(1);
            }
            HuSprPosSet(cursor->unk_0A, 0,
                               ((mbdPauseCursorSel % 4) * 64) + 0x2A,
                               ((mbdPauseCursorSel / 4) * 0x3C) + 0x20);
        }

        switch (sel) {
            case 0:
                if ((sMBDPauseWinInputGet()) == 0) {
                    ret = 2;
                }
                break;
            case 1:
                system->show_minigame_explanations ^= 1;
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 1);
                break;
            case 2:
                system->show_com_minigames ^= 1;
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 2);
                break;
            case 5:
                temp = (system->message_speed + 1);
                system->message_speed = temp % 3;
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 5);
                break;
            case 4:
                temp = (system->walk_speed + 1);
                system->walk_speed = temp % 3;
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 4);
                break;
            case 6:
                temp = (system->save_mode + 1);
                system->save_mode = temp % 3;
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 6);
                break;
            case 3:
                if (_CheckFlag(0x20) != 0) {
                    _ClearFlag(0x20);
                } else {
                    _SetFlag(0x20);
                }
                sMBDPauseOptionSprSet((UnkBoard8 *)icons, 3);
                break;
            case 7:
                ret = 9;
                break;
            case -1:
                ret = 1;
                break;
        }

        common->unk9E = system->save_mode;
        common->unk9F = system->show_minigame_explanations;
        common->unkA0 = system->message_speed;
        common->unkA1 = system->walk_speed;
        common->unkA2 = system->show_com_minigames;
        MBDMesSpeedLevelSet(common->unkA0);
        if ((ret == 2) || (ret == 9)) {
            MBDSprSetKill(icons);
            MBDSprSetKill(cursor);
            icons = NULL;
            cursor = NULL;
        }
    } else {
        ret = 0;
    }

    switch (ret) {
        case 0:
        case 1:
            if (mbdGuideData != NULL) {
                HuWinStyledClose(mbdGuideData->amount, 1);
                sMBDPauseGuideMove(mbdGuideData, 0x104);
                MBDGuideKill(mbdGuideData);
                mbdGuideData = NULL;
                if (icons != NULL) {
                    MBDSprSetKill(icons);
                    MBDSprSetKill(cursor);
                }
                sleepFlag = 1;
            }
            break;
        case 4:
            goto restart;
    }

    if (mesProc != NULL) {
        sMBDPauseMesKill(mesProc);
    }
    if (sleepFlag != 0) {
        HuPrcSleep(5);
    }
    return ret;
}

// Ask whether to quit.
s32 MBDPauseQuitWinExec(s32 arg0) {
    Process *temp_s3;
    s16 temp_v0;
    s16 temp;

    temp_v0 = MBDPauseQuitMesCreate(MBDPauseMesNumGet(0x511E), 0x36);
    HuWinPriSet(temp_v0, 5);
    HuWinBGTPLvlSet(temp_v0, 0xFF);
    HuWinMesSet(temp_v0, MBDPauseMesNumGet(0x511E), -1, -1);
    HuWinMesSpeedSet(temp_v0, 0);

    while ((HuWinStatGet(temp_v0)) != 0) {
        HuPrcVSleep();
    }

    temp_s3 = MBDPauseMesCreate(&mbdPauseMesConfirm, 0, temp_v0);
    HuWinPadMaskSet(temp_v0, 1 << arg0);
    temp = HuWinChoiceWait(temp_v0, 0, 0);
    if (temp == 1) {
        mbdGuideShownF = 1;
    }
    sMBDPauseMesKill(temp_s3);
    HuWinKill(temp_v0);
    return 4;
}

// 1 if a human player is on this controller port.
s32 sMBDPausePadHumanCheck(s16 arg0) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        player = MBDGetPlayerStruct(i);
        if (!(player->stat & 1)) {
            if (player->pad == arg0) {
                return 1;
            }
        }
    }
    return 0;
}

// Swap the controllers of two players.
void sMBDPausePadSwap(GW_PLAYER *arg0, s16 arg1) {
    GW_PLAYER *player;
    s32 i;
    u8 pad;

    pad = arg0->pad;
    if (arg1 < 4) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            player = MBDGetPlayerStruct(i);
            if (player->pad != arg1) {
                continue;
            }
            player->pad = pad;
            arg0->pad = arg1;
            arg0->stat &= ~1;
            return;
        }
    } else {
        arg0->stat |= 1;
    }
}

// Get the next free controller number.
s32 sMBDPausePadNextGet(GW_PLAYER *arg0, s16 arg1) {
    s32 count;
    s32 port;
    u32 i;

    if (MBDPlayerComCheck(arg0->turn) != 0) {
        count = 4;
        if (arg1 > 0) {
            port = 0;
        } else {
            port = 3;
        }
        for (; count != 0; count--) {
            if ((sMBDPausePadHumanCheck(port) == 0) &&
                (CheckControllerRead(port) != 0)) {
                return port;
            }
            port += arg1;
        }
        return 4;
    }

    // TODO: reg alloc hack
    port = (arg1 - 1) >= 0;
    if (port) {
        i = arg0->pad + 1;
    } else {
        i = arg0->pad - 1;
    }

    for (; i < 4; i += arg1) {
        if ((sMBDPausePadHumanCheck(i) == 0)) {
            if (CheckControllerRead(i) != 0) {
                return i;
            }
        }
    }
    return 4;
}

// Start flashing a controller icon.
void sMBDPausePadFlashSet(s16 arg0) {
    mbdPauseArg = arg0;
}

// Place the cursor arrows on the controller page.
void sMBDPausePadCursorPosSet(UnkBoard4 *arg0, s16 i) {
    HuSprPosSet(arg0->unk_0A, 0, mbdPauseCursorXTbl[i] - 50, mbdPauseCursorYTbl[i] - 8);
    HuSprPosSet(arg0->unk_0A, 1, mbdPauseCursorXTbl[i] + 50, mbdPauseCursorYTbl[i] + 4);
    HuSprPosSet(arg0->unk_0A, 2, mbdPauseCursorXTbl[i] - 50, mbdPauseCursorYTbl[i] + 4);
}

// Flash the controller icon.
void sMBDPausePadFlashMain(void) {
    f32 var_f20;
    s32 var_v0;
    UnkBoard8 *temp_s1;

    temp_s1 = HuPrcCurrentGet()->user_data;
    var_f20 = 0.0f;
    while (1) {
        HuPrcVSleep();
        if (mbdPauseArg != 0) {
            var_v0 = (s16)(sindf(var_f20) * 255.0f); // TODO: s16 cast
            if (var_v0 < 0) {
                var_v0 = -var_v0;
            }
            var_f20 += 6.0f;
            if (var_f20 > 360.0f) {
                var_f20 -= 360.0f;
            }
            HuSprColorSet(temp_s1->spriteGroup, 1, 0xFFU, var_v0, 0U);
            HuSprColorSet(temp_s1->spriteGroup, 2, 0xFFU, var_v0, 0U);
            HuSprAttrReset(temp_s1->spriteGroup, 1, 0x8000);
            HuSprAttrReset(temp_s1->spriteGroup, 2, 0x8000);
        } else {
            var_f20 = 0.0f;
            HuSprAttrSet(temp_s1->spriteGroup, 1, 0x8000);
            HuSprAttrSet(temp_s1->spriteGroup, 2, 0x8000);
        }
    }
}

// Change which controller each player uses and whether it is a computer.
static s32 MBDPausePadCfgExec(s32 arg0) {
    s16 sel;
    UnkBoard4 *panel;
    UnkBoard4 *chr;
    UnkBoard4 *icon;
    UnkBoard4 *cursor;
    UnkBoard4 *bg;
    Process *proc;
    GW_PLAYER *player;
    void *data;
    s32 mess;
    s16 dir;
    s32 i;
    s32 diff;

    mess = 0;
    sel = 0;
    for (i = 0; i < 2; i++) {
        if ((MBDPlayerComCheck(i) == 0) && (GwPlayer[i].pad == arg0)) {
            sel = i;
            break;
        }
    }

    bg = MBDSprSetCreate(1, 0);
    data = DataRead(0x1300AA);
    bg->unk_0C[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(bg->unk_0A, 0, bg->unk_0C[0], 0);
    HuSprPriSet(bg->unk_0A, 0, 8);
    HuSprAttrSet(bg->unk_0A, 0, 0x1000);
    HuSprPosSet(bg->unk_0A, 0, 0xA0, (mbdPauseCursorYTbl[0] + mbdPauseCursorYTbl[1]) / 2);

    panel = MBDSprSetCreate(4, 0);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            data = DataRead(0x1300A7);
            panel->unk_0C[2] = HuSprResRead(data);
            DataClose(data);
        }
        HuSprResSet(panel->unk_0A, i + 2, panel->unk_0C[2], 0);
        HuSprPriSet(panel->unk_0A, i + 2, 8);
        HuSprAttrSet(panel->unk_0A, i + 2, 0x1000);
        HuSprPosSet(panel->unk_0A, i + 2, mbdPauseCursorXTbl[i], mbdPauseCursorYTbl[i]);
    }

    chr = MBDSprSetCreate(2, 0);
    for (i = 0; i < 2; i++) {
        data = DataRead(mbdPauseCharSprTbl[MBDGetPlayerStruct(i)->chr]);
        chr->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(chr->unk_0A, i, chr->unk_0C[i], 0);
        HuSprPriSet(chr->unk_0A, i, 7);
        HuSprAttrSet(chr->unk_0A, i, 0x1000);
        HuSprPosSet(chr->unk_0A, i, mbdPauseCursorXTbl[i] - 0x14, mbdPauseCursorYTbl[i] + 4);
        DataClose(data);
        if (i != 0) {
            HuSprAttrSet(chr->unk_0A, i, 1);
        }
    }

    icon = MBDSprSetCreate(9, 0);
    for (i = 0; i < 9; i++) {
        data = DataRead(mbdPauseIconSprTbl[i]);
        icon->unk_0C[i] = HuSprResRead(data);
        DataClose(data);
    }
    for (i = 0; i < 2; i++) {
        if (MBDPlayerComCheck(i) != 0) {
            HuSprResSet(icon->unk_0A, i,
                               icon->unk_0C[mbdPauseComIconTbl[GwPlayer[i].cpu_difficulty * 2 + 0]], 0);
            HuSprResSet(icon->unk_0A, i + 2,
                               icon->unk_0C[mbdPauseComIconTbl[GwPlayer[i].cpu_difficulty * 2 + 1]], 0);
            HuSprPosSet(icon->unk_0A, i,
                               mbdPauseCursorXTbl[i] + 0x10,
                               mbdPauseCursorYTbl[i] - 6);
        } else {
            HuSprResSet(icon->unk_0A, i,
                               icon->unk_0C[mbdPausePadIconTbl[GwPlayer[i].pad * 2]], 0);
            HuSprResSet(icon->unk_0A, i + 2,
                               icon->unk_0C[mbdPausePadIconTbl[GwPlayer[i].pad * 2]], 0);
            HuSprPosSet(icon->unk_0A, i,
                               mbdPauseCursorXTbl[i] + 0x10,
                               mbdPauseCursorYTbl[i] + 2);
            HuSprAttrSet(icon->unk_0A, i + 2, 0x8000);
        }
        HuSprPriSet(icon->unk_0A, i, 7);
        HuSprAttrSet(icon->unk_0A, i, 0x01001000);
        HuSprPriSet(icon->unk_0A, i + 2, 7);
        HuSprAttrSet(icon->unk_0A, i + 2, 0x01001000);
        HuSprPosSet(icon->unk_0A, i + 2,
                           mbdPauseCursorXTbl[i] + 0x10,
                           mbdPauseCursorYTbl[i] + 0xA);
    }

    cursor = MBDSprSetCreate(3, 0);
    data = DataRead(0x13009C);
    cursor->unk_0C[0] = HuSprResRead(data);
    HuSprResSet(cursor->unk_0A, 0, cursor->unk_0C[0], 0);
    HuSprAttrSet(cursor->unk_0A, 0, 0x1808);
    HuSprPriSet(cursor->unk_0A, 0, 8);
    DataClose(data);

    data = DataRead(0x1300A9);
    cursor->unk_0C[1] = HuSprResRead(data);
    HuSprResSet(cursor->unk_0A, 1, cursor->unk_0C[1], 0);
    HuSprAttrSet(cursor->unk_0A, 1, 0x9808);
    HuSprPriSet(cursor->unk_0A, 1, 8);
    HuSprColorSet(cursor->unk_0A, 1, 0xFF, 0, 0);
    HuSprAttrSet(cursor->unk_0A, 1, 1);
    DataClose(data);

    data = DataRead(0x1300A9);
    cursor->unk_0C[2] = HuSprResRead(data);
    HuSprResSet(cursor->unk_0A, 2, cursor->unk_0C[2], 0);
    HuSprAttrSet(cursor->unk_0A, 2, 0x9808);
    HuSprPriSet(cursor->unk_0A, 2, 8);
    HuSprColorSet(cursor->unk_0A, 2, 0xFF, 0, 0);
    DataClose(data);

    sMBDPausePadCursorPosSet(cursor, sel);
    sMBDPausePadFlashSet(0);
    proc = omAddPrcObj(sMBDPausePadFlashMain, 0x1005, 0, 0);
    proc->user_data = cursor;

    do {
        if (mess != 0x5112) {
            mess = 0x5112;
            MBDPauseDlgMesSet(mbdGuideData->amount, 0x5112);
        }
        HuPrcVSleep();

        dir = -1;
        if (D_800C9520_main[arg0] & 0x800)
            dir = 0;
        if (D_800C9520_main[arg0] & 0x400)
            dir = 1;
        if (D_800C9520_main[arg0] & 0x200)
            dir = 2;
        if (D_800C9520_main[arg0] & 0x100)
            dir = 3;

        if (dir != -1) {
            sel += mbdPauseCursorMoveTbl[sel][dir];
            sMBDPausePadCursorPosSet(cursor, sel);
            HuAudFXPlay(1);
        } else if (D_800D5558_main[arg0] & 0x8000) {
            HuAudFXPlay(2);
            player = MBDGetPlayerStruct(sel);
            sMBDPausePadFlashSet(1);
            diff = player->cpu_difficulty;
            i = (MBDPlayerComCheck(sel) != 0) ? 4 : -1;

            while (1) {
                HuPrcVSleep();
                if (mess != 0x5113) {
                    mess = 0x5113;
                    MBDPauseDlgMesSet(mbdGuideData->amount, 0x5113);
                }

                if (D_800C9520_main[arg0] & 0x200) {
                    if ((i != 4) || (diff == 0)) {
                        i = sMBDPausePadNextGet(player, -1);
                        if (i == 4) {
                            diff = _CheckFlag(0x2D) ? 3 : 2;
                        }
                    } else {
                        diff--;
                    }
                    MBDPlayerComLevelSet(sel, diff);
                    HuAudFXPlay(1);
                } else if (D_800C9520_main[arg0] & 0x100) {
                    if (_CheckFlag(0x2D) != 0) {
                        if ((i != 4) || (diff == 3)) {
                            i = sMBDPausePadNextGet(player, 1);
                            diff = -(i != 4) & diff;
                        } else {
                            diff++;
                        }

                    } else if ((i != 4) || (diff == 2)) {
                        i = sMBDPausePadNextGet(player, 1);
                        diff = -(i != 4) & diff;
                    } else {
                        diff++;
                    }
                    MBDPlayerComLevelSet(sel, diff);
                    HuAudFXPlay(1);
                }

                if (i >= 0) {
                    sMBDPausePadSwap(player, i);
                    if (MBDPlayerComCheck(sel) != 0) {
                        HuSprResSet(icon->unk_0A, sel,
                                           icon->unk_0C[mbdPauseComIconTbl[GwPlayer[sel].cpu_difficulty * 2 + 0]], 0);
                        HuSprResSet(icon->unk_0A, sel + 2,
                                           icon->unk_0C[mbdPauseComIconTbl[GwPlayer[sel].cpu_difficulty * 2 + 1]], 0);
                        HuSprPosSet(icon->unk_0A, sel,
                                           mbdPauseCursorXTbl[sel] + 0x10,
                                           mbdPauseCursorYTbl[sel] - 6);
                        HuSprAttrReset(icon->unk_0A, sel + 2, 0x8000);
                    } else {
                        HuSprResSet(icon->unk_0A, sel,
                                           icon->unk_0C[mbdPausePadIconTbl[GwPlayer[sel].pad * 2]], 0);
                        HuSprPosSet(icon->unk_0A, sel,
                                           mbdPauseCursorXTbl[sel] + 0x10,
                                           mbdPauseCursorYTbl[sel] + 2);
                        HuSprAttrSet(icon->unk_0A, sel + 2, 0x8000);
                    }
                }

                if (D_800C9520_main[arg0] & 0x8000) {
                    HuAudFXPlay(2);
                    MBDPlayerComLevelSet(sel, diff);
                    break;
                }
                if (D_800C9520_main[arg0] & 0x4000) {
                    HuAudFXPlay(4);
                    break;
                }
            }

            sMBDPausePadFlashSet(0);
            HuPrcVSleep();
        }
    } while (!(D_800D5558_main[arg0] & 0x4000));

    HuAudFXPlay(4);
    omDelPrcObj(proc);
    MBDSprSetKill(cursor);
    MBDSprSetKill(icon);
    MBDSprSetKill(chr);
    MBDSprSetKill(panel);
    MBDSprSetKill(bg);
    return 4;
}

// Run one page of the pause menu.
s16 MBDPauseModeExec(s16 arg0, s32 arg1) {
    switch (arg0) {
        case 1:
            return MBDPauseMainScrExec(arg1);
        case 2:
            return MBDPausePadCfgExec(arg1);
        case 4:
            return MBDPauseOptionExec(arg1);
        case 9:
            return MBDPauseQuitWinExec(arg1);
        default:
            return 0;
    }
}

// Run the pause menu.
void MBDPauseMain(void) {
    UnkBoard8 *temp_s1;
    s16 var_s2;
    s16 temp_v0;
    s32 temp_s3;
    void *temp_v0_2;

    temp_s3 = (s32)HuPrcCurrentGet()->user_data;
    var_s2 = 1;
    temp_v0 = MBDStatusHideCheck();

    if (temp_v0 != 0) {
        MBDStatusHideAll();
    }

    HuPrcVSleep();
    HmfPauseF = 1;
    temp_s1 = MBDSprSetCreate(1, 0);
    temp_v0_2 = DataRead(0x13025D);
    temp_s1->model[0] = HuSprResRead(temp_v0_2);
    HuSprResSet(temp_s1->spriteGroup, 0, temp_s1->model[0], 0U);
    HuSprPriSet(temp_s1->spriteGroup, 0, 9U);
    HuSprAttrSet(temp_s1->spriteGroup, 0, 0x1000);
    HuSprPosSet(temp_s1->spriteGroup, 0, 0xA0, 0x78);
    HuSprScaleSet(temp_s1->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(temp_s1->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(temp_v0_2);

    do {
        HuPrcVSleep();
        var_s2 = MBDPauseModeExec(var_s2, temp_s3);
    } while (var_s2 != 0);

    if (mbdGuideShownF == 0) {
        HmfPauseF = 0;
    }

    MBDSprSetKill(temp_s1);

    if (temp_v0 != 0) {
        MBDStatusShowAll();
    }

    omDelPrcObj(NULL);
}

// Open the pause menu.
void MBDPauseCreate(s32 arg0) {
    Process *temp_s1_2;
    Process *temp_v0;
    s16 var_a0;
    s32 temp_s1;
    s32 temp_s2;
    s32 var_v0;
    s32 i;

    MBDMasuSprDispOff();
    D_800CB99C_main = 1;
    omAllPause();
    temp_s2 = _CheckFlag(0x20) != 0;

    for (i = 0; i < 4; i++) {
        if (CheckControllerRead(i) != 0) {
            ResetVibrator(i);
        }
    }

    HuAudSeqVolSet(0x60);
    if (D_800C9930_main != -1) {
        HuSndMusVolSet(D_800C9930_main, 0x60);
    }

    Hu3DModelLayerSet(D_800D10F2_main, 2);
    Hu3DModelCameraSet(D_800D10F2_main, 1);
    mbdGuideData = 0;
    mbdGuideFlag = 0;
    mbdGuideShownF = 0;
    temp_s1_2 = HuPrcCurrentGet();
    temp_v0 = omAddPrcObj(MBDPauseMain, 0xEFFFU, 0x1000, 0);
    temp_v0->user_data = (void *)arg0;
    omPrcSetStatBit(temp_v0, 0x80);
    HuPrcChildLink(temp_s1_2, temp_v0);
    HuPrcChildWait();
    Hu3DModelLayerSet(D_800D10F2_main, 6);
    HuAudSeqVolSet(0x7F);
    if (D_800C9930_main != -1) {
        HuSndMusVolSet(D_800C9930_main, 0x7F);
    }
    if (((_CheckFlag(0x20) != 0) && (temp_s2 == 0)) || ((_CheckFlag(0x20) == 0) && (temp_s2 != 0))) {
        MBDMgCallHisInit();
    }
    if (mbdGuideShownF != 0) {
        D_800A176D_main = 0;
        HuAudSeqFadeOut(0x5A);
        if (D_800C9930_main != -1) {
            HuSndMusFadeOut(D_800C9930_main, 0x5A);
            D_800C9930_main = -1;
            HuAudSeqStop();
        }
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x11);
        MBDExit();
        MBDOvlCallClose();
        if (GwSystem.playMode & 4) {
            omOvlReturnEx(3);
        } else {
            omOvlReturnEx(1);
        }

        omOvlKill();
        HuPrcVSleep();
    }
    omAllResume();
    D_800CB99C_main = 0;
    MBDMasuSprDispOn();
}

// Get the number of the player whose turn it is.
s16 MBDGetCurrentPlayerIndex(void) {
    return GwSystem.current_player_index;
}

// Get a player's data; -1 means the current player.
GW_PLAYER *MBDGetPlayerStruct(s32 player) {
    if (player < 0) {
        player = MBDGetCurrentPlayerIndex();
    }
    return &GwPlayer[player];
}

// Return 1 if it is this player's turn.
s32 MBDPlayerCurrentCheck(s16 arg0) {
    return arg0 == GwSystem.current_player_index;
}

// Nonzero if the player is computer controlled.
s32 MBDPlayerComCheck(s16 playerIndex) {
    return MBDGetPlayerStruct((s32)playerIndex)->stat & 1;
}

// Change coins, kept within 0..999, and record the most ever held.
void MBDPlayerCoinAdd(s32 playerNo, s32 amount) {
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(playerNo);
    player->coin = player->coin + amount;
    if (player->coin > 999) {
        player->coin = 999;
    }
    if (player->coin < 0) {
        player->coin = 0;
    }
    if (player->coinPrize <= player->coin) {
        player->coinPrize = player->coin;
    }
}

// Return 1 if the player has at least this many coins.
s32 MBDPlayerCoinEnoughCheck(s32 arg0, s32 arg1) {
    return (MBDGetPlayerStruct(arg0)->coin < arg1) ^ 1;
}

// Set the motion only if this is the current player.
void MBDPlayerMotionSetCur(s32 arg0, s16 arg1, s32 arg2) {
    GW_PLAYER *temp_s0;

    temp_s0 = MBDGetPlayerStruct(arg0);
    if (temp_s0 == MBDGetPlayerStruct(-1)) {
        MBDMotionSet(temp_s0->player_obj, arg1, arg2 & 0xFFFF);
    }
}

// Set the motion of the current player and partners.
void MBDPlayerMotionSet(s32 playerNo, s32 motion, s32 arg2) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    if (player == MBDGetPlayerStruct(-1)) {
        MBDMotionSet(player->player_obj, motion, arg2);
        if ((s16)motion < 4) {
            MBDPartnerMotionSet(playerNo, 0, motion, arg2);
            MBDPartnerMotionSet(playerNo, 1, motion, arg2);
        }
    }
}

// Blend to a motion only if this is the current player.
void MBDPlayerMotionShiftCur(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    GW_PLAYER *temp_s0;

    temp_s0 = MBDGetPlayerStruct(arg0);
    if (temp_s0 == MBDGetPlayerStruct(-1)) {
        MBDMotionShiftSet(temp_s0->player_obj, arg1, arg2, arg3, arg4 & 0xFFFF);
    }
}

// Blend the current player and partners to a motion.
void MBDPlayerMotionShiftAll(s32 playerNo, s16 motion, s16 arg2, s16 arg3, u16 arg4) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    if (player == MBDGetPlayerStruct(-1)) {
        MBDMotionShiftSet(player->player_obj, motion, arg2, arg3, arg4);
        if (motion < 4) {
            MBDPartnerMotionShiftSet(playerNo, 0, motion, arg2, arg3, arg4);
            MBDPartnerMotionShiftSet(playerNo, 1, motion, arg2, arg3, arg4);
        }
    }
}

// Set the motion speed of a player and partners.
void MBDPlayerMotionSpeedSet(s32 playerIndex, f32 arg1) {
    Hu3DMotionSpeedSet(MBDGetPlayerStruct(playerIndex)->player_obj->omObj1->model[0], arg1);
    MBDPartnerMotionSpeedSet(playerIndex, arg1);
}

// Set a computer player's difficulty.
void MBDPlayerComLevelSet(s32 player, u8 difficulty) {
    MBDGetPlayerStruct(player)->cpu_difficulty = mbdPauseComLevelTbl[difficulty];
}

// Does nothing.
void MBDStub3(void) {
}

// Set the size of a player and partners.
void MBDPlayerScaleSet(s32 player, Vec *pos) {
    GW_PLAYER *playerData = MBDGetPlayerStruct(player);

    HuVecCopy3F(&playerData->player_obj->scale, pos);
    if (playerData->stats.partners.frontID != -1) {
        HuVecCopy3F(&MBDGetPlayerPartnerRef(player, 0)->scale, pos);
    }
    if (playerData->stats.partners.backID != -1) {
        HuVecCopy3F(&MBDGetPlayerPartnerRef(player, 1)->scale, pos);
    }
}

// Hold the player model at normal size unless flag 0x04 is set.
void sMBDPlayerScaleProc(void) {
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;

    while (1) {
        HuPrcVSleep();
        if (player->stat & PLAYER_UNK_04) {
            continue;
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
}

// create player sprite
// Make a player's board model and its helper process. arg1 is the motion list,
// arg2 picks which of the two model tables to use.
void MBDPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    Process *proc;
    u8 chr;

    player->turn = playerNo;
    chr = player->chr;

    switch (arg2) {
        case 0:
            player->player_obj = MBDModelCreate(mbdPlayerModelTbl[chr], arg1);
            break;
        case 1:
        case 2:
            player->player_obj = MBDModelCreate(mbdPlayerModelNoMotTbl[chr], arg1);
            break;
    }

    proc = omAddPrcObj(sMBDPlayerScaleProc, 0x5000, 0, 0);
    player->unk_20 = proc;
    proc->user_data = player;
}

// Create a player's model with motions.
void MBDPlayerModelMotCreate(s16 arg0, s32 arg1) {
    MBDPlayerModelCreate((s32)arg0, arg1, 0);
}

// Make the model with the character's usual motion list.
void MBDPlayerModelDefaultCreate(s16 playerNo) {
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    MBDPlayerModelCreate(playerNo, mbdPlayerMotionTbl[player->chr], 0);
}

// Create a player's model without motions.
void MBDPlayerModelNoMotCreate(s16 arg0) {
    MBDGetPlayerStruct((s32)arg0);
    MBDPlayerModelCreate(arg0, 0, 0);
}

// Make a player's model and partners again.
void MBDPlayerModelRebuild(s32 arg0) {
    s16 playerNo = arg0;
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);

    MBDPlayerModelCreate(playerNo, mbdPlayerMotionTbl[player->chr], 0);
    MBDPartnerModelInit(playerNo);
    MBDPartnerPosSet(playerNo);
}

// Get the model number of a player.
u8 MBDPlayerModelIdGet(s16 player) {
    return mbdPlayerModelNoMotTbl[MBDGetPlayerStruct(player)->chr];
}

// Change a player's model.
void MBDPlayerModelChange(s16 player, u8 arg1) {
    MBDModelChange(MBDGetPlayerStruct(player)->player_obj, arg1);
}

// Remove a player's model.
void MBDPlayerModelKill(s16 arg0) {
    GW_PLAYER *temp_v0;
    void *temp_a0;

    temp_v0 = MBDGetPlayerStruct((s32)arg0);
    if (temp_v0->player_obj != NULL) {
        temp_a0 = temp_v0->unk_20;
        if (temp_a0 != NULL) {
            omDelPrcObj((Process *)temp_a0);
        }
        MBDModelKill(temp_v0->player_obj);
        temp_v0->player_obj = NULL;
    }
}

// Remove a player's model and partner models.
void MBDPlayerPartnerModelKill(s16 arg0) {
    MBDPlayerModelKill(arg0);
    MBDPartnerModelKill((s32)arg0);
}

// Clear the player model pointers and fill in each character's motion list
// from the first list.
void MBDPlayerModelInit(void) {
    s32 i, j;

    for (j = 0; j < 3; j++) {
        MBDGetPlayerStruct(j)->player_obj = NULL;
    }

    Duel_ClearPartnerObjects();

    for (i = 1; i < 8; i++) {
        for (j = 0; j < mbdPlayerMotionFileTbl[0]; j++) {
            mbdPlayerMotionTbl[i][j + 1] = HuCharDataIdGet(i, mbdPlayerMotionFileTbl[j + 1]);
        }
    }
}

// Remove all player models.
void MBDPlayerModelKillAll(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        MBDPlayerModelKill(i);
    }
    MBDPartnerModelKillAll();
}
