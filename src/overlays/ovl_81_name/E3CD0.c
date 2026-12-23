#include "common.h"
#include "ovl_81.h"

// this file is a duplicate of 10C230.c in ovl_80_shared_board
typedef struct MBDFocusObjView {
    char unk_00[0xC];
    Vec pos;
    char unk_18[0x18];
    f32 yOfs;
} MBDFocusObjView;

void HuAudSeqStop(void);
extern s32 mbdHelpBarWin1;
extern s32 mbdHelpBarWin2;
extern s32 mbdHelpBarWin3;
extern s32 mbdHelpBarWin4;
extern MBDFocusObjView *mbdFocusObj;
extern Vec *mbdFocusPos;
extern Vec mbdFocusPosCopy;
extern s16 mbdExitWork;
extern s16 mbReturnWipeType;
extern f32 mbCameraZoomKeep;
extern s16 mbdPartnerDirUsedF;
extern s16 D_800CE206;
extern s16 mbdPartnerDiceUsedF;
extern s16 mbdTurnStartDoneF;
extern s32 mbdMgReturnHook;
extern void (*mbdFocusProc)(void);
extern s32 mbdBoardOvlTbl[];
extern s32 mbdBoardNameMesTbl[];
extern s16 __osMaxControllers;
extern s16 D_800CE206;
extern s32 mbdExitOvl;
extern s16 mbdExitEvent;
extern u8 mbdLandingFeeTbl[];

s16 MBDMasuLinkMasuIdGet(u16, u16);
void MBDMasuPosGet(s16, s16, Vec *);
void MBDVecDirGet(Vec *, Vec *, Vec *);

SpaceData *MBDMasuGet(s16 spaceIdx);
Process *MBDPlayerPosMoveCreate(Vec *, Vec *, Vec *, s32);
extern Vec mbdMakeWayPos[2];
extern Vec mbdMakeWayPath[2][2];

// Remember an overlay to go to; MBDOvlCallExec takes it off the stack and goes there.
void MBDOvlCall(s32 id, s16 event, u16 stat) {
    omOvlHisData *overlay = &mbovlhis[mbovlhisidx++];

    if (id != -2) {
        if (id == -1) {
            id = omovlhis[omovlhisidx].overlayID;
            overlay->overlayID = id;
        } else {
            overlay->overlayID = id;
        }
    } else {
        id = mbdBoardNameMesTbl[GwSystem.current_board_index];
        overlay->overlayID = id;
    }

    overlay->event = event;
    overlay->stat = stat;

    if (mbovlhisidx >= ARRAY_COUNT(mbovlhis)) {
        mbovlhisidx = ARRAY_COUNT(mbovlhis) - 1;
    }
}

// Set up the board overlay and its history.
void MBDOvlCallInit(void) {
    Hu3DDitherModeLast.unk_02 = 1;
    mbovlhisidx = 0;

    if (GWBoardFlagCheck(1) == 0) {
        MBDOvlCall(-2, 1, 0x4190);
        MBDOvlCall(mbdBoardOvlTbl[GwSystem.current_board_index], 0, 0x4190);
    }
    MBDSaveInit();
    MBDMesSpeedLevelSet(GwSystem.message_speed);
    _ClearFlag(0xC);
    mbOvlExitF = 0;
}

// Switch to another overlay.
void MBDOvlCallExec(void) {
    omOvlHisData *overlay;

    D_800D4190_main.stat = 1;
    if (mbovlhisidx != 0) {
        mbovlhisidx--;
        overlay = &mbovlhis[mbovlhisidx];
        omOvlCallEx(overlay->overlayID, overlay->event, overlay->stat);
        return;
    }
    if (Hu3DDitherModeLast.unk_02 != 0) {
        D_800D4190_main.stat = 0;
        omOvlCallEx(mbdBoardNameMesTbl[GwSystem.current_board_index], 2, 0x4190);
        return;
    }
    if (mbOvlExitF != 0) {
        _SetFlag(0xC);
    } else {
        _ClearFlag(0xC);
    }
    omOvlReturnEx(1);
}

// Mark the overlay call as finished.
void MBDOvlCallClose(void) {
    Hu3DDitherModeLast.unk_02 = 0;
}

// Check whether we returned from another overlay.
s16 MBDOvlReturnCheck(void) {
    return D_800D4190_main.stat;
}

// Remember an overlay to call.
void sMBDOvlEventCall(s16 event) {
    s16 idx = mbovlhisidx;

    mbovlhis[mbovlhisidx].event = event;
    mbovlhisidx = idx + 1;
    if (mbovlhisidx >= 5) {
        mbovlhisidx = 4;
    }
    MBDOvlCall(-2, 3, 0x4190);
    omOvlReturnEx(1);
}

// Get the board game mode.
s32 MBDGameModeGet(void) {
    return mbGameMode;
}

// Let a human player who is not busy play their character's voice with the L button.
void sMBDPlayerVoiceProc(omObjData *obj) {
    s32 *args = HuPrcCurrentGet()->user_data;

    while (1) {
        if (
            (MBDPlayerComCheck(args[0]) == 0) &&
            (mbPlayerVoiceDisableF == 0) &&
            ((GwSystem.current_player_index != args[0]) || (mbCurPlayerVoiceOffF == 0)) &&
            (ContBtnDown[GwPlayer[args[0]].pad] & 0x20)) {
            CharFXPlayPlayer(0x2BD, args[0]);
        }
        HuPrcVSleep();
    }
}

// Create the board's players, partners and systems.
void MBDObjectSetup(s32 backNo, s16 masuFile) {
    Process *proc;
    UnkOvl81_1 *args;
    s32 frontPartnerID;
    s32 backPartnerID;
    Object *playerObj;
    s32 i;

    MBDBoardSprInit();
    MBDBackArchiveInit(hvq_data_ROM_START);

    if (backNo >= 0) {
        MBDBackLoad(backNo);
    }

    MBDMasuInit();

    if (masuFile >= 0) {
        MBDMasuDataRead(0x13, masuFile);
    }

    MBDModelInit();
    MBDPlayerModelInit();
    MBDPlayerModelRebuild(0);
    MBDPlayerModelRebuild(1);

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        MBDModelTempAllocFree(MBDGetPlayerStruct(i)->player_obj);
        playerObj = MBDGetPlayerStruct(i)->player_obj;
        playerObj->flags |= 2;
        MBDModelDispOn(MBDGetPlayerStruct(i)->player_obj);
    }

    Hu3DMotionClear(MBDGetPlayerStruct(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBDGetPlayerStruct(1)->player_obj->omObj1->model[0]);
    MBDPartnerMotionReset(0);
    MBDPartnerMotionReset(1);
    MBDSprSetInit();
    MBDMgCallInit();
    MBDCoinChangeInit();
    MBDTelopInit();
    MBDStatusInit();

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        frontPartnerID = GwPlayer[i].stats.partners.frontID;
        backPartnerID = GwPlayer[i].stats.partners.backID;
        GwPlayer[i].stats.partners.frontID = PARTNER_KOOPA; //?
        GwPlayer[i].stats.partners.backID = PARTNER_KOOPA;  //?
        MBDStatusPartnerFrontSet(i);
        MBDStatusPartnerBackSet(i);
        GwPlayer[i].stats.partners.frontID = frontPartnerID;
        GwPlayer[i].stats.partners.backID = backPartnerID;
        MBDStatusPartnerFrontSet(i);
        MBDStatusPartnerBackSet(i);
    }

    MBDDiceInit();
    HuWinInit();
    MBDDlgWinFlagInit();

    mbdExitType = -1;
    D_800D1360.unk_20 = 0;
    mbdExitArg = 0;
    MBDScissorFullSet();
    mbdFocusProc = NULL;
    mbdHatenaFunc = 0;
    mbdMoveStepHook = 0;
    mbdMgReturnHook = 0;
    for (i = 0; i < 2; i++) {
        proc = omAddPrcObj(sMBDPlayerVoiceProc, 0, 0, 0x40);
        args = HuMemMemoryAlloc(proc->heap, sizeof(UnkOvl81_1));
        proc->user_data = args;
        args->unk_00 = i;
        omPrcSetStatBit(proc, 0xA0);
    }
}

// Shut down everything the board created.
void MBDExit(void) {
    MBDDiceKillAll();
    MBDStatusKillAll();
    MBDTelopClose();
    MBDCoinChangeKillAll();
    MBDMgCallClose();
    MBDSprSetKillAll();
    HuWinAllKill();
    MBDPlayerModelKillAll();
    MBDModelKillAll();
    MBDMasuDataKill();
    MBDMasuBmpClose();
    MBDBackKill();
    MBDBackClose();
    MBDBackStateInit();
    MBDBoardSprKillAll();

    if (mbdFocusProc != NULL) {
        mbdFocusProc();
    }

    MBDHelpBarClose();
}

// Set the function (kept in mbdMgReturnHook) run when a turn resumes in game mode 10, after the
// minigame that MBDCurPlayerTurnProc starts.
void MBDMgReturnHookSet(s32 func) {
    mbdMgReturnHook = func;
}

// Set the function called at each step of a move. It returns -1 to keep walking, or the
// result of an interruption for MBDPartnerAttackExec.
void MBDMoveStepHookSet(s32 func) {
    mbdMoveStepHook = func;
}

// Set the function run on a Happening space.
void MBDHatenaSpaceFuncSet(process_func func) {
    mbdHatenaFunc = func;
}

// Set a function to run when the board shuts down.
void MBDKinokoEffKillHookSet(void (*func)(void)) {
    mbdFocusProc = func;
}

// Remember the number of the board's music.
void MBDBoardMusicNoSet(s32 musicNo) {
    mbBoardMusicNo = musicNo;
}

// Returns the number of the board's music.
s16 MBDBoardMusicNoGet(void) {
    return mbBoardMusicNo;
}

// Reset the saved board state for a new game.
void MBDSaveInit(void) {
    GW_PLAYER *player;
    GW_SYSTEM *system = &GwSystem;
    GW_COMMON *common = &GwCommon;
    s32 i, j;

    mbGameMode = 0;
    mbWalkNum = 0;
    mbdPartnerDirUsedF = 0;
    mbdPartnerDiceUsedF = 0;
    mbdTurnStartDoneF = 0;
    mbCameraZoomKeep = 1.4f;
    MBDMgCallHisInit();
    MBDDiceValueClearAll();
    mbReturnWipeType = -1;
    mbSubMusId = -1;
    D_800CE206 = 0;
    mbCurPlayerVoiceOffF = 1;
    mbPlayerVoiceDisableF = 0;

    if (((common->unk9E == 3) | (common->unk9E == 1)) != 0) {
        common->unk9E = 2;
    }

    if (common->unk9F == 3) {
        common->unk9F = 0;
    }

    if (common->unkA0 == 3) {
        common->unkA0 = 1;
    }

    if (common->unkA1 == 3) {
        common->unkA1 = 1;
    }

    if (common->unkA2 == 3) {
        common->unkA2 = 0;
    }

    system->save_mode = common->unk9E;
    system->show_minigame_explanations = common->unk9F;
    system->message_speed = common->unkA0;
    system->walk_speed = common->unkA1;
    system->show_com_minigames = common->unkA2;

    if (GWBoardFlagCheck(1) == 0) {
        system->current_turn = 1;
        system->current_player_index = 0;
        system->minigame_index = 0;

        if (system->total_turns == -1U) { //?
            system->total_turns = 50;
        } else {
            system->total_turns = 20;
        }

        for (i = 0; i < MBD_MAX_PLAYERS; i++) {
            player = MBDGetPlayerStruct(i);
            player->coin = 0;
            player->gamePrize = 0;
            player->coinPrize = 0;
            player->stats.partners.frontID = -1;
            player->stats.partners.backID = -1;
            player->stats.partners.frontPoweredUp = 0;
            player->stats.partners.backPoweredUp = 0;
            player->stats.partners.frontHp = 0;
            player->stats.partners.backHp = 0;
            player->stats.partners.frontCost = 0;
            player->stats.partners.backCost = 0;
            player->stats.partners.frontPower = 0;
            player->stats.partners.backPower = 0;

            for (j = 0; j < ARRAY_COUNT(player->itemNo); j++) {
                player->itemNo[j] = -1;
            }

            player->itemTurn = 0;
            player->rev = 0;
        }

#ifdef BUG_FIX
        for (i = 0; i < ARRAY_COUNT(GwSystem.boardData.halfWordBytes); i++) {
            GwSystem.boardData.halfWordBytes[i] = 0;
        }
#else
        // potentially this used to be 16 in length, then was shortened?
        for (i = 0; i < 16; i++) {
            GwSystem.boardData.halfWordBytes[i] = 0;
        }
#endif

        GWBoardFlagClear(0x12);
        GWBoardFlagClear(0x13);
        GWBoardFlagClear(0x14);
        GWBoardFlagClear(0x15);
        GWBoardFlagClear(0x16);
        GWBoardFlagClear(0x17);
        GWBoardFlagClear(1);
        GWBoardFlagClear(0x11);

        if (GwSystem.playMode & 4) {
            if (_CheckFlag(0x28) != 0) {
                GWBoardFlagSet(0);
                return;
            }
            GWBoardFlagClear(0);
            return;
        }

        if (_CheckFlag(0x17) != 0) {
            GWBoardFlagSet(0);
            return;
        }

        GWBoardFlagClear(0);
    }
}

// Set what the camera follows: 1 the current player, 2 a fixed position, 3 stay put,
// 4 a given vector, 5 the focus object.
void MBDCameraFocusModeSet(s32 mode) {
    mbdExitWork = mode;
}

// Get what the camera follows.
s16 MBDCameraFocusModeGet(void) {
    return mbdExitWork;
}

// Point the camera at a fixed position.
void MBDCameraFocusStaticPosSet(Vec *pos) {
    mbdFocusPosCopy = *pos;
}

// Make the camera follow a position.
void MBDCameraFocusVecSet(Vec *pos) {
    mbdFocusPos = pos;
}

// Get the camera focus position.
Vec *MBDFocusPlayerGet(void) {
    return mbdFocusPos;
}

// Set the object the camera follows.
void MBDFocusObjSet(MBDFocusObjView *obj) {
    mbdFocusObj = obj;
}

// Keep the camera on its target.
void MBDCameraFocusProc(void) {
    Vec2f pos2d;
    Vec pos;

    while (1) {
        switch (mbdExitWork) {
            case 1:
                MBDCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
                break;
            case 2:
                MBDCameraPos3DSet(&mbdFocusPosCopy);
                break;
            case 4:
                MBDCameraPos3DSet(mbdFocusPos);
                break;
            case 5:
                HuVecCopy3F(&pos, &mbdFocusObj->pos);
                pos.y += mbdFocusObj->yOfs;
                MBDCameraPos3DSet(&pos);
                break;
            case 3:
                MBDCameraPos2DGet(&pos2d);
                MBDCameraPos2DSet(&pos2d);
                break;
        }
        HuPrcVSleep();
    }
}

// Pass the turn and count rounds.
void MBDNextPlayerTurn(void) {
    GW_SYSTEM *system = &GwSystem;

    system->current_player_index++;
    if ((system->current_player_index >= 2) && (system->current_player_index = 0, (mbTurnOnF == 0))) {
        system->current_turn++;
        if ((system->current_board_index == 4) && (system->total_turns == 50)) {
            if (system->current_turn > 20) {
                system->current_turn = 19;
            }
        } else if (system->current_turn >= 20) {
            system->current_turn = 20;
        }
    }
}

// Wait for an exit request, then leave the board.
void sMBDOvlExitProc(void) {
    do {
        HuPrcVSleep();
    } while (WipeStatGet() != 0);

    while (1) {
        HuPrcVSleep();
        if (omSysExitReq == 0) {
            if (mbdExitType < 0) {
                continue;
            }
        }

        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }

        if (mbdExitArg != 0) {
            HuAudSeqFadeOut(0x5A);
            mbSubMusId = mbSubMusId;
            if (mbSubMusId != -1) {
                HuSndMusFadeOut(mbSubMusId, 0x5A);
                mbSubMusId = -1;
                HuAudSeqStop();
            }
            if (D_800CE206 != 0) {
                HuAudSeqStop();
                D_800CE206 = 0;
            }
        }

        WipeCreateOut((s32)D_800D1360.unk_20, 0x10);
        HuPrcSleep(0x11);
        MBDExit();
        if (mbdExitType & 0x20) {
            mbOvlExitF = 1;
            if (GwSystem.current_board_index == 5) {
                _CheckFlag(9);
            }
            MBDOvlCall(0x62, 0, 0x4190);
            MBDOvlCallClose();
        }
        if (mbdExitType & 1) {
            MBDNextPlayerTurn();
        }
        if (mbdExitType & 2) {
            MBDOvlCall(0x70, 0, 0x192);
        }
        if (mbdExitType & 8) {
            MBDOvlCall(mbdExitOvl, mbdExitEvent, 0x192);
        }
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

// Play the sound for passing a space.
void MBDMasuPassSoundPlay(s16 spaceType) {
    spaceType -= 2;

    switch (spaceType) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            HuAudFXPlay(0x101);
            break;
    }
}

// Play the sound for landing on a space.
void MBDMasuStopSoundPlay(s16 spaceType) {
    spaceType -= 2;

    switch (spaceType) {
        case 3:
            if (GwSystem.current_board_index == 5) {
                HuAudFXPlay(0x1D4);
            } else {
                HuAudFXPlay(0x1D3);
            }
            break;
        case 8:
            HuAudFXPlay(0x1D2);
            break;
        case 1:
            HuAudFXPlay(0x12E);
            break;
        case 0:
        case 4:
        case 6:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            HuAudFXPlay(0x108);
    }
}

// Get the sideways offset on the current path.
void MBDPlayerSideOfsGet(s32 playerNo, Vec *out) {
    Vec cur;
    Vec next;
    Vec prev;
    Vec dir;
    Vec back;
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    f32 length;

    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->clink, player->cidx), &cur);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->nlink, player->nidx), &next);
    MBDMasuPosGet(playerNo, MBDMasuLinkMasuIdGet(player->blink, player->bidx), &prev);
    MBDVecDirGet(&cur, &next, &dir);
    length = HuVecGetLength3F(&dir);
    MBDVecDirGet(&cur, &prev, &back);
    HuVecAdd(&dir, &dir, &back);
    if (HuVecGetLength3F(&dir) <= length) {
        MBDVecDirGet(&cur, &next, &dir);
        MBDVecRotateY(&dir, 90.0f);
        MBDVecNormalize(&dir);
        if (GwSystem.current_board_index == 4 && player->clink == 6 && player->cidx == 0) {
            HuVecMulScalar(&dir, 24.0f, &dir);
        } else {
            HuVecMulScalar(&dir, 16.968f, &dir);
        }
    } else {
        MBDVecNormalize(&dir);
        HuVecMulScalar(&dir, 24.0f, &dir);
    }
    HuVecCopy3F(out, &dir);
}

// Move a waiting player aside.
void MBDPlayerMakeWay(s32 playerNo, s32 time) {
    Vec offset;
    Vec front;
    Vec back;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBDGetPlayerStruct(playerNo);
    SpaceData *space = MBDMasuGet(MBDMasuLinkMasuIdGet(player->clink, player->cidx));
    GW_PLAYER *current;
    Object *partner;
    s32 shared;

    if (system->current_player_index == playerNo) {
        HuVecCopy3F(&player->player_obj->coords, &space->coords);
        MBDPartnerPosSet(playerNo);
        return;
    }
    current = MBDGetPlayerStruct(system->current_player_index);
    if (player->clink == current->clink && player->cidx == current->cidx) {
        shared = 1;
    } else {
        shared = 0;
    }
    HuVecCopy3F(&mbdMakeWayPos[playerNo], &space->coords);
    if (shared == 1) {
        MBDPlayerSideOfsGet(playerNo, &offset);
        HuVecAdd(&mbdMakeWayPos[playerNo], &mbdMakeWayPos[playerNo], &offset);
    }
    if (time < 2) {
        HuVecCopy3F(&player->player_obj->coords, &mbdMakeWayPos[playerNo]);
    } else {
        MBDPlayerPosMoveCreate(&player->player_obj->coords, &mbdMakeWayPos[playerNo], &player->player_obj->coords, time);
    }
    MBDPartnerOfsGet(playerNo, &front, &back);
    if (player->stats.partners.frontID != -1) {
        partner = MBDGetPlayerPartnerRef(playerNo, 0);
        HuVecCopyXYZ(&mbdMakeWayPath[playerNo][0], mbdMakeWayPos[playerNo].x + front.x,
                     mbdMakeWayPos[playerNo].y + front.y, mbdMakeWayPos[playerNo].z + front.z);
        if (time < 2) {
            HuVecCopy3F(&partner->coords, &mbdMakeWayPath[playerNo][0]);
        } else {
            MBDPlayerPosMoveCreate(&partner->coords, &mbdMakeWayPath[playerNo][0], &partner->coords, time);
        }
    }
    if (player->stats.partners.backID != -1) {
        partner = MBDGetPlayerPartnerRef(playerNo, 1);
        HuVecCopyXYZ(&mbdMakeWayPath[playerNo][1], mbdMakeWayPos[playerNo].x + back.x,
                     mbdMakeWayPos[playerNo].y + back.y, mbdMakeWayPos[playerNo].z + back.z);
        if (time < 2) {
            HuVecCopy3F(&partner->coords, &mbdMakeWayPath[playerNo][1]);
        } else {
            MBDPlayerPosMoveCreate(&partner->coords, &mbdMakeWayPath[playerNo][1], &partner->coords, time);
        }
    }
}

SpaceData *MBDMasuGet(s16 spaceIdx);
f32 MBDVecAngleGet(Vec *vec);
extern f32 mbdPlayerShareAngleTbl1[][2];
extern f32 mbdPlayerShareAngleTbl2[][2];

// 1 if the direction to the next space falls in the angle range for the number of other players
// standing on this space or the next one.
s32 MBDPlayerHopCheck(s32 playerNo) {
    Vec dir;
    GW_PLAYER *player;
    GW_PLAYER *other;
    f32 angle;
    SpaceData *space;
    SpaceData *nextSpace;
    s32 nextNum;
    s32 hereNum;
    s32 i;
    Vec *temp;

    player = MBDGetPlayerStruct(playerNo);
    nextNum = 0;
    hereNum = 0;

    for (i = 0; i < 2; i++) {
        if (i == playerNo) {
            continue;
        }
        other = MBDGetPlayerStruct(i);
        if (player->clink == other->clink) {
            hereNum += player->cidx == other->cidx;
        }
        if (player->nlink == other->clink) {
            nextNum += player->nidx == other->cidx;
        }
    }

    space = MBDMasuGet(MBDMasuLinkMasuIdGet(player->clink, player->cidx));
    HuVecSubtract(&dir, &MBDMasuGet(MBDMasuLinkMasuIdGet(player->nlink, player->nidx))->coords, &space->coords);
    angle = MBDVecAngleGet(&dir);
    if ((hereNum == 0) || (!(mbdPlayerShareAngleTbl1[hereNum][0] < angle)) || (!(angle <= mbdPlayerShareAngleTbl1[hereNum][1]))) {
        if (nextNum != 0) {
            if (mbdPlayerShareAngleTbl2[nextNum][0] < 0.0f) {
                angle -= 360.0f;
            }
            if (!(mbdPlayerShareAngleTbl2[nextNum][0] < angle) || (!(angle <= mbdPlayerShareAngleTbl2[nextNum][1]))) {
                return 0;
            } else {
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 1;
    }
}

// Coins paid for landing on the other character's space; goes up every five turns.
u8 MBDLandingFeeGet(void) {
    s32 phase = (GwSystem.current_turn - 1) / 5;

    if (phase > 3) {
        phase = 3;
    }
    return mbdLandingFeeTbl[phase];
}

// Show the button help.
void MBDHelpBarOpen(void) {
    if (mbdHelpBarWin1 == 0) {
        mbdHelpBarWin1 = MBDHelpWinPosCreate(2, 0xAE, 1);
    }
    if (mbdHelpBarWin3 == 0) {
        mbdHelpBarWin3 = MBDHelpWinPosCreate(3, 0xCA, 1);
    }
    if (mbdHelpBarWin4 == 0) {
        mbdHelpBarWin4 = MBDHelpWinPosCreate(0xD, 0xBC, 1);
    }
}

// Remove the button help.
void MBDHelpBarClose(void) {
    if (mbdHelpBarWin1 != 0) {
        MBDHelpWinKill(mbdHelpBarWin1);
        mbdHelpBarWin1 = 0;
    }
    if (mbdHelpBarWin2 != 0) {
        MBDHelpWinKill(mbdHelpBarWin2);
        mbdHelpBarWin2 = 0;
    }
    if (mbdHelpBarWin3 != 0) {
        MBDHelpWinKill(mbdHelpBarWin3);
        mbdHelpBarWin3 = 0;
    }
    if (mbdHelpBarWin4 != 0) {
        MBDHelpWinKill(mbdHelpBarWin4);
        mbdHelpBarWin4 = 0;
    }
}

// Switch the game mode for a warp.
void MBDGameModeWarpSet(void) {
    mbGameMode = 7;
    D_800D1360.unk_20 = 8;
    MBDHelpBarClose();
}

// Run the current player's turn.
void MBDCurPlayerTurnProc(void) {
    Process *proc;
    GW_PLAYER *player;

    player = MBDGetPlayerStruct(CUR_PLAYER);
    proc = HuPrcCurrentGet();
    mbItemBtnF = 0;
    Hu3DMotionClear(player->player_obj->omObj1->model[0]);
    MBDPartnerMotionReset(GwSystem.current_player_index);
    mbCurPlayerVoiceOffF = 0;
    HuPrcChildLink(proc, MBDMgCallCreate());
    HuPrcChildWait();
    mbGameMode = 10;
    mbdExitType = 2;
    mbdExitArg = 1;
    D_800D1360.unk_20 = 10;
    GwPlayer[0].group = 0;
    GwPlayer[1].group = 1;
    GwPlayer[2].group = 2;
    GwPlayer[3].group = 3;
}

extern s32 D_800A12CC_main;
extern s32 mbPlayerVoiceDisableF;
extern s16 mbExitWipeType;
extern s32 mbdEventResult;

extern process_func mbdHatenaFunc;
extern u8 mbdMgPickTbl[];
extern u8 mbdMgPickRateTbl[4];
void Duel_PowerUpPartners(s32);
Process *MBDCameraZoomMotStart(f32);
void MBDCameraZoomSet(f32);
Object *MBDGetPlayerPartnerRef(s32, s32);
GW_PLAYER *MBDGetPlayerStruct(s32);
s32 SLSaveDuel(s32);
void SLAssignSparePads(void);
Object *MBDModelCreate(u8, s32 *);
void MBDModelTempAllocFree(Object *);
void MBDModelKill(Object *);
void MBDMotionSet(Object *, s16, u16);
void MBDMotionShiftSet(Object *, s16, s16, s16, u16);
void MBDDiceRollSfxPlay(s32);
void MBDDiceNumberDraw(s32);
s32 MBDDiceNumberKill(s32);
void MBDDiceNumberDecrement(s32);
void MBDDiceTypeNextSet(s32, s8);
s32 MBDDiceRollValueGet(s32);
Process *MBDKakusiStarCreate(s32);
void MBDCoinChangeStatusCreate(s32, s32);
void MBDCoinChangeCreate(s32, s32);
Process *MBDTelopCreate(s32);
Process *MBDSideBannerCreate(s32);
void MBDMasuPopCreate(s16);
s32 MBDMasuEventCall(s16, s16);
void MBDMasuCurSet(s16);
s16 MBDMasuCurGet(void); // s32 in D1190.c
void MBDMasuItemAdd(s16, s32);
void MBDMasuItemTypeApply(void);
s32 MBDMasuItemOwnerGet(s16);
s32 MBDMasuItemCountGet(s32);
void MBDMasuTypeListInit(void);
void MBDWinOpen(s32);
void MBDWinInsertOpen(s32, char *, u32, u32, u32, u32);
void MBDDlgWinTextWaitCur(s32);
void MBDDlgWinCloseCur(void);
void MBDDlgWinExecCenter(s32);
void MBDDlgWinExec(s16, s32);
void MBDDlgWinExecAny(s16, s32);
void MBDVecForwardSet(Vec *);
void MBDPlayerForwardSet(s16);
Process *MBDVecTurnCreate(Vec *, Vec *, Vec *, s32);
Process *MBDPosMoveCreate(Vec *, Vec *, Vec *, f32);
void MBDPlayerWalkExec(s16, f32);
void MBDPlayerRotReset(s32);
s32 MBDHostCreate(Vec *);
void MBDHostKill(void);
Process *MBDObjBobCreate(Object *, f32, f32);
void MBDHostBobStart(void);
void MBDHostBobStop(void);
void MBDHostLowerQuiet(s32);
void MBDHostRaiseExec(s32);
void MBDHostLightAnim(s32);
s32 MBDHostGuideAppear(Vec *);
void MBDObjJumpStart(Object *, f32, f32);
void MBDModelMotionWait(void *);
s32 MBDRand(f32);
s32 MBDPlayerComCheck(s16);
void MBDPlayerMotionSetCur(s32, s16, s32);
void MBDPlayerMotionSet(s32, s32, s32);
void MBDPlayerMotionShiftCur(s32, s16, s16, s16, u16);
void MBDPlayerMotionShiftAll(s32, s16, s16, s16, u16);
void MBDPlayerMotionSpeedSet(s32, f32);
Process *MBDScissorWipeOutStart(void);
Process *MBDScissorWipeInStart(void);
s32 MBDScissorWipeInCheck(void);
void MBDCoinTakeCreate(s32, s32);
void MBDStatusFlipOut(s32);
void MBDPartnerMotionReset(s32);
void MBDPartnerAttackExec(s32);
void MBDPartnerMotionLoad(s32);
void MBDPartnerMotionKillAll(void);
void MBDPartnerMotionPlay(Object *, s16, s16);
void MBDPlayerMakeWay(s32, s32);
void MBDPlayerVibrate(s16, s16);
void *MBDPlayerVibrateObjCreate(s16, s16, s32);
void MBDPlayerVibrateObjKill(void *);

// Object as this overlay allocates it: one more field than the shared struct
typedef struct NameWalkObject {
    /* 0x00 */ Object obj;
    /* 0x48 */ s16 unk48;
} NameWalkObject;

#define OPPONENT ((s8)(system->current_player_index ^ 1))

// Duel board main loop: a duplicate of 10C230.c's in ovl_80_shared_board, cut down to two players
void MBDCurPlayerTurnCreate(void) {
    Vec forward;
    GW_SYSTEM *system = &GwSystem;
    Process *proc;
    Process *dice;
    GW_PLAYER *player;
    GW_PLAYER *enemy;
    SpaceData *space;
    Object *partner;
    Process *child;
    void *effect;
    s16 masu;
    s32 amount;
    s32 result;
    s32 i;

    dice = NULL;
    proc = HuPrcCurrentGet();

    while (1) {
        if ((mbGameMode == 0 || mbGameMode == 1) && system->current_player_index == 0) {
            if (!GWBoardFlagCheck(1) && system->current_turn >= 2) {
                switch (system->save_mode) {
                    case 1:
                        system->save_mode = 2;
                    case 0: {
                        s16 size[4];
                        s16 win;
                        s16 win2;

                        _SetFlag(0);
                        GWBoardFlagSet(0);
                        HuWinMesMaxSizeGet(1, size, 0x5900);
                        win = HuWinCreate(0, 0, size[0], size[1], 0, 2);
                        HuWinBGTPLvlSet(win, 0);
                        HuWinMesSet(win, 0x5900, -1, -1);
                        HuWinMesSpeedSet(win, 0);
                        while (HuWinStatGet(win) != 0) {
                            HuPrcVSleep();
                        }
                        if (system->playMode & 4) {
                            _SetFlag(0x18);
                            _SetFlag(0x28);
                            SLSaveStory(1);
                        } else {
                            _SetFlag(0x17);
                            SLSaveDuel(1);
                        }
                        HuWinKill(win);
                        HuWinMesMaxSizeGet(1, size, 0x5901);
                        win2 = HuWinCreate(0, 0, size[0], size[1], 0, 2);
                        HuWinBGTPLvlSet(win2, 0);
                        HuWinMesSet(win2, 0x5901, -1, -1);
                        HuWinMesSpeedSet(win2, 0);
                        HuPrcSleep(15);
                        HuWinKill(win2);
                        break;
                    }
                }
            }
            GWBoardFlagClear(1);
            mbCurPlayerVoiceOffF = 0;
            mbdEventResult = MBDMasuEventCall(-2, 7);
        }

        mbCurPlayerVoiceOffF = 1;
        for (i = 0; i < 2; i++) {
            MBDGetPlayerStruct(i);
            MBDPlayerMakeWay(i, 1);
        }
        player = MBDGetPlayerStruct(system->current_player_index);
        SLAssignSparePads();
        GwPlayer[2].stat |= 1;
        GwPlayer[3].stat |= 1;
        masu = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
        MBDMasuGet(masu);

        if (mbGameMode == 0 || mbGameMode == 1) {
            goto turnStart;
        }
        while (WipeStatGet() != 0) {
            HuPrcVSleep();
        }
        mbItemBtnF = 1;

        switch (mbGameMode) {
        turnStart:
            MBDMasuEventCall(-4, 7);
            Hu3DMotionClear(MBDGetPlayerStruct(0)->player_obj->omObj1->model[0]);
            Hu3DMotionClear(MBDGetPlayerStruct(1)->player_obj->omObj1->model[0]);
            MBDPartnerMotionReset(0);
            MBDPartnerMotionReset(1);
            MBDPlayerMotionSet(-1, -1, 2);
            MBDCameraFocusModeSet(1);
            if (D_800A12CC_main == 0) {
                mbCameraZoomKeep = 1.4f;
                MBDCameraZoomSet(1.4f);
                HuPrcChildLink(proc, MBDScissorWipeInStart());
            } else if (MBDScissorWipeInCheck() == 0) {
                mbCameraZoomKeep = 1.4f;
                MBDCameraZoomSet(1.4f);
                HuPrcChildLink(proc, MBDScissorWipeInStart());
            } else {
                mbCameraZoomKeep = 1.4f;
                HuPrcChildLink(proc, MBDCameraZoomMotStart(1.4f));
            }
            HuPrcChildWait();
            default:
                HuPrcSleep(4);
                MBDPlayerVibrate(-1, 3);
                HuPrcChildLink(proc, MBDTelopCreate(system->current_player_index));
                HuPrcChildWait();
                MBDMasuEventCall(-5, 7);
            case 7:
            diceRoll: {
                MBDHelpBarOpen();
                mbCameraZoomKeep = 1.7f;
                HuPrcChildLink(proc, MBDCameraZoomMotStart(1.7f));
                if (mbdPartnerDiceUsedF == 0) {
                    dice = MBDKakusiStarCreate(system->current_player_index);
                }
                HuPrcChildWait();
                HuPrcSleep(1);
                mbCameraBtnF = 1;
                mbItemBtnF = 1;
                mbBranchHelpF = 1;
                if (mbdPartnerDiceUsedF != 0) {
                    GWBoardFlagClear(0x11);
                    MBDDiceRollSfxPlay(system->current_player_index);
                }
                HuPrcChildLink(proc, dice);
                HuPrcChildWait();
                MBDHelpBarClose();
                mbCameraBtnF = 0;
                mbBranchHelpF = 0;
                mbWalkNum = MBDDiceRollValueGet(system->current_player_index);
                MBDPlayerRotReset(system->current_player_index);
                if (!(player->rev & 2)) {
                    MBDPlayerMotionShiftAll(-1, 0, 0, 5, 2);
                } else {
                    MBDPlayerMotionShiftAll(-1, 0, 0, 5, 6);
                }

                while (mbWalkNum != 0) {
                    s16 link;
                    s16 idx;

                    MBDMasuEventCall(masu, 8);
                    if (mbdMoveStepHook != 0) {
                        enemy = MBDGetPlayerStruct(OPPONENT);
                        result = ((s32(*)(void))mbdMoveStepHook)();
                        if (result != -1) {
                            MBDPlayerMotionSet(-1, -1, 2);
                            MBDDiceNumberKill(player->turn);
                            mbPlayerVoiceDisableF = 1;
                            MBDPartnerAttackExec(result);
                            mbPlayerVoiceDisableF = 0;
                            if (mbTurnOnF != 0) {
                                enemy->star = player->star = 5;
                            }
                            if (enemy->star <= 0 || player->star <= 0) {
                                HuPrcChildLink(proc, MBDCameraZoomMotStart(1.7f));
                                HuPrcChildWait();
                                goto duelEnd;
                            }
                            MBDDiceNumberDraw(player->turn);
                            HuPrcChildLink(proc, MBDCameraZoomMotStart(1.7f));
                            HuPrcChildWait();
                            if (!(player->rev & 2)) {
                                MBDPlayerMotionShiftAll(-1, 0, 0, 5, 2);
                            } else {
                                MBDPlayerMotionShiftAll(-1, 0, 0, 5, 6);
                            }
                        }
                    }

                    link = player->clink;
                    idx = player->cidx;
                    player->clink = player->nlink;
                    player->cidx = player->nidx;
                    MBDPlayerMakeWay(OPPONENT, system->walk_speed * 7 + 8);
                    player->clink = link;
                    player->cidx = idx;

                    space = MBDMasuGet(MBDMasuLinkMasuIdGet(player->nlink, player->nidx));
                    if (((NameWalkObject *)player->player_obj)->unk48 != 0) {
                        if (!(player->rev & 2)) {
                            MBDPlayerMotionShiftAll(-1, 0, 0, 5, 2);
                        } else {
                            MBDPlayerMotionShiftAll(-1, 0, 0, 5, 6);
                        }
                    }
                    if (system->current_board_index == 4 && space->unk_02 == 2) {
                        s32 se = HuAudFXPlay(0x1EC);

                        MBDPlayerMotionSet(-1, -1, 2);
                        MBDPlayerMotionSpeedSet(-1, 1.0f);
                        effect = MBDPlayerVibrateObjCreate(-1, 1, 5);
                        MBDPlayerWalkExec(system->current_player_index, 0.73f);
                        MBDPlayerVibrateObjKill(effect);
                        HuAudFXStop(se);
                        HuPrcSleep(10);
                    } else {
                        switch (system->walk_speed) {
                            case 0:
                                MBDPlayerMotionSpeedSet(-1, 1.5f);
                                MBDPlayerWalkExec(system->current_player_index, 5.0f);
                                break;
                            case 1:
                                MBDPlayerMotionSpeedSet(-1, 1.0f);
                                MBDPlayerWalkExec(system->current_player_index, 4.0f);
                                break;
                            case 2:
                                MBDPlayerMotionSpeedSet(-1, 0.75f);
                                MBDPlayerWalkExec(system->current_player_index, 3.0f);
                                break;
                        }
                        MBDPlayerMotionSpeedSet(-1, 1.0f);
                    }

                    player->blink = player->clink;
                    player->bidx = player->cidx;
                    player->clink = player->nlink;
                    player->cidx = player->nidx;
                    if (!(player->rev & 1)) {
                        player->nidx = player->nidx + 1;
                    } else {
                        player->nidx = player->nidx - 1;
                    }
                    masu = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
                    space = MBDMasuGet(masu);
                    MBDMasuCurSet(masu);
                    switch (space->space_type) {
                        case 2:
                        case 3:
                        case 5:
                        case 6:
                        case 8:
                        case 10:
                        case 11:
                        case 12:
                        case 13:
                        case 14:
                        case 15:
                        case 16:
                        case 17:
                        case 18:
                            MBDDiceNumberDecrement(system->current_player_index);
                            mbWalkNum--;
                            MBDMasuPopCreate(masu);
                            break;
                    }
                    if (mbWalkNum != 0) {
                        MBDMasuPassSoundPlay(space->space_type);
                    } else {
                        MBDMasuStopSoundPlay(space->space_type);
                    }
                    mbdEventResult = MBDMasuEventCall(masu, 1);
                    if (mbdExitType < 0) {
                        continue;
                    }
                    mbGameMode = 2;
                    HuPrcSleep(-1);
                    case 2:
                        if (mbdEventResult & 1) {
                            masu = MBDMasuCurGet();
                            mbdEventResult = MBDMasuEventCall(masu, 2);
                            if (mbdExitType >= 0) {
                                mbGameMode = 3;
                                HuPrcSleep(-1);
                            }
                        }
                    case 3:
                    walkStop:
                        if (mbdEventResult & 2) {
                            mbWalkNum = 0;
                            continue;
                        }
                        MBDDiceNumberDraw(system->current_player_index);
                        HuPrcSleep(10);
                }

                if (mbdTurnStartDoneF == -1) {
                    mbdTurnStartDoneF = 0;
                } else {
                    if ((player->stats.partners.frontID == 7 || player->stats.partners.backID == 7) && mbdPartnerDiceUsedF == 0 && mbdPartnerDirUsedF == 0 &&
                        (MBDRand(100.0f) < 50 || mbdTurnStartDoneF != 0)) {
                        Vec dir;
                        Vec oldRot;

                        mbdTurnStartDoneF = 0;
                        MBDVecForwardSet(&forward);
                        MBDVecTurnCreate(&player->player_obj->rot, &forward, &player->player_obj->rot, 8);
                        MBDPlayerMotionSet(-1, -1, 2);
                        MBDPartnerMotionLoad(7);
                        if (player->stats.partners.backID == 7) {
                            partner = MBDGetPlayerPartnerRef(system->current_player_index, 1);
                        } else {
                            partner = MBDGetPlayerPartnerRef(system->current_player_index, 0);
                        }
                        MBDVecDirGet(&partner->coords, &player->player_obj->coords, &dir);
                        HuVecCopy3F(&oldRot, &partner->rot);
                        MBDVecTurnCreate(&partner->rot, &dir, &partner->rot, 2);
                        MBDPartnerMotionPlay(partner, 2, 0);
                        HuPrcSleep(5);
                        child = HuPrcCurrentGet();
                        HuPrcChildLink(child, MBDCameraZoomMotStart(2.0f));
                        MBDDiceTypeNextSet(system->current_player_index, 2);
                        dice = MBDKakusiStarCreate(system->current_player_index);
                        GWBoardFlagSet(0x11);
                        MBDModelMotionWait(partner);
                        MBDPartnerMotionPlay(partner, 3, 2);
                        MBDWinOpen(0x4F0D);
                        MBDDlgWinTextWaitCur(system->current_player_index);
                        MBDDlgWinCloseCur();
                        MBDMotionShiftSet(partner, -1, 0, 5, 2);
                        MBDVecTurnCreate(&partner->rot, &oldRot, &partner->rot, 6);
                        HuPrcSleep(6);
                        MBDPartnerMotionKillAll();
                        MBDCameraFocusModeSet(1);
                        mbdPartnerDiceUsedF = 1;
                        goto diceRoll;
                    }
                }

                mbdPartnerDiceUsedF = 0;
                if (mbdPartnerDirUsedF != 0) {
                    s8 link = player->nlink;
                    s8 idx = player->nidx;

                    player->nlink = player->blink;
                    player->nidx = player->bidx;
                    player->blink = link;
                    player->bidx = idx;
                    player->rev = 0;
                    mbdPartnerDirUsedF = 0;
                }
                MBDPlayerMotionSet(-1, -1, 2);
                masu = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
                // Count the kind of space landed on, one s16 per player: halfWordBytes[2] is 0x42
                // Happening,
    // [4] 0x46 Game Guy, [6] 0x4A Reverse, [8] 0x4E Mini-Game, [10] 0x52 Power Up, [12] 0x56 basic.
                switch (MBDMasuGet(masu)->space_type) {
                    case 2:
                        MBDPlayerVibrate(-1, 2);
                        GwSystem.boardData.halfWordBytes[player->turn + 2]++;
                        break;
                    case 3:
                        MBDPlayerVibrate(-1, 3);
                        GwSystem.boardData.halfWordBytes[player->turn + 4]++;
                        break;
                    case 5:
                        if (system->current_board_index != 5) {
                            MBDPlayerVibrate(-1, 1);
                        } else {
                            MBDPlayerVibrate(-1, 3);
                        }
                        GwSystem.boardData.halfWordBytes[player->turn + 6]++;
                        break;
                    case 8:
                        MBDPlayerVibrate(-1, 0);
                        GwSystem.boardData.halfWordBytes[player->turn + 8]++;
                        break;
                    case 10:
                        MBDPlayerVibrate(-1, 2);
                        GwSystem.boardData.halfWordBytes[player->turn + 10]++;
                        break;
                    case 6:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    case 17:
                    case 18:
                        GwSystem.boardData.halfWordBytes[player->turn + 12]++;
                        break;
                }
                mbGameMode = 4;
                mbdEventResult = MBDMasuEventCall(masu, 3);
                if (mbdExitType < 0) {
                    goto spaceEvent;
                }
                HuPrcSleep(-1);
            }
            case 4:
                if (mbdEventResult & 1) {
                    mbdEventResult = MBDMasuEventCall(MBDMasuCurGet(), 4);
                    if (mbdExitType >= 0) {
                        mbGameMode = 5;
                        HuPrcSleep(-1);
                    }
                }
            case 5:
                HuPrcSleep(30);
            spaceEvent:
                MBDVecForwardSet(&forward);
                MBDVecTurnCreate(&player->player_obj->rot, &forward, &player->player_obj->rot, 8);
                masu = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
                space = MBDMasuGet(masu);
                switch (space->space_type) {
                    Vec focus;
                    char text[16];
                    Object *partners[2];
                    Object *guy;
                    Process *guyProc;
                    s32 coins;

                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    case 17:
                    case 18:
                        amount = ((s32(*)(void))MBDLandingFeeGet)();
                        if (space->space_type - 11 == GwPlayer[system->current_player_index].chr) {
                            MBDPlayerVibrate(-1, 1);
                            MBDCoinChangeCreate(system->current_player_index, amount);
                            MBDCoinTakeCreate(system->current_player_index, amount);
                            HuPrcSleep(30);
                            break;
                        }
                        MBDPlayerVibrate(-1, 2);
                        if (player->stats.partners.frontID == 2 || player->stats.partners.backID == 2) {
                            Object *helper;

                            if (player->stats.partners.backID == 2) {
                                helper = MBDGetPlayerPartnerRef(system->current_player_index, 1);
                            } else {
                                helper = MBDGetPlayerPartnerRef(system->current_player_index, 0);
                            }
                            HuPrcChildLink(proc, MBDCameraZoomMotStart(2.0f));
                            HuPrcChildWait();
                            HuVecCopy3F(&focus, &player->player_obj->coords);
                            MBDCameraFocusModeSet(4);
                            MBDCameraFocusVecSet(&focus);
                            HuPrcChildLink(proc, MBDPosMoveCreate(&focus, &helper->coords, &focus, 2.0f));
                            HuPrcChildWait();
                            MBDVecForwardSet(&forward);
                            MBDVecTurnCreate(&helper->rot, &forward, &helper->rot, 8);
                            HuPrcSleep(8);
                            MBDPartnerMotionLoad(2);
                            HuAudFXPlay(0x298);
                            MBDPartnerMotionPlay(helper, 1, 0);
                            MBDModelMotionWait(helper);
                            MBDMotionSet(helper, -1, 2);
                            MBDPartnerMotionKillAll();
                            MBDDlgWinExecCenter(0x1F1C);
                            MBDCameraFocusModeSet(3);
                            break;
                        }
                        if (GwPlayer[system->current_player_index].coin == 0) {
                            amount = 0;
                            MBDDlgWinExecCenter(0x1F1B);
                        } else if (GwPlayer[system->current_player_index].coin < amount) {
                            amount = GwPlayer[system->current_player_index].coin;
                        }
                        if (amount != 0) {
                            MBDCoinChangeCreate(system->current_player_index, -amount);
                            MBDCoinTakeCreate(system->current_player_index, -amount);
                            HuPrcSleep(30);
                            MBDCoinChangeStatusCreate(MBDMasuItemOwnerGet(masu), amount);
                            MBDCoinTakeCreate(MBDMasuItemOwnerGet(masu), amount);
                            HuPrcSleep(30);
                        }
                        break;
                    case 6:
                        HuPrcSleep(8);
                        MBDMasuItemAdd(masu, system->current_player_index);
                        MBDMasuItemTypeApply();
                        MBDMasuTypeListInit();
                        HuAudFXPlay(0x201);
                        break;
                    case 2:
                        if (mbdHatenaFunc != NULL) {
                            HuPrcChildLink(proc, omAddPrcObj(mbdHatenaFunc, 0x4800, 0, 0));
                            HuPrcChildWait();
                        }
                        break;
                    case 3:
                        HuPrcSleep(8);
                        guy = MBDModelCreate(0x3D, NULL);
                        MBDModelTempAllocFree(guy);
                        HuVecCopy3F(&guy->coords, &player->player_obj->coords);
                        guy->velocity.x = 100.0f;
                        while (guy->velocity.x >= 30.0f) {
                            guy->velocity.x -= 2.0f;
                            HuPrcVSleep();
                        }
                        guyProc = MBDObjBobCreate(guy, 5.0f, 2.0f);
                        if (GwPlayer[system->current_player_index].coin != 0) {
                            HuAudFXPlay(0x2A1);
                            MBDDlgWinExec(10, 0x2F00);
                            GwPlayer[system->current_player_index].gameCoin = GwPlayer[system->current_player_index].coin;
                            MBDCoinChangeCreate(system->current_player_index, -GwPlayer[system->current_player_index].coin);
                            MBDCoinTakeCreate(system->current_player_index, -GwPlayer[system->current_player_index].coin);
                            HuPrcSleep(30);
                            MBDDlgWinExec(10, 0x2F02);
                            omDelPrcObj(guyProc);
                            while (guy->velocity.x >= 10.0f) {
                                guy->velocity.x -= 2.0f;
                                HuPrcVSleep();
                            }
                            MBDObjJumpStart(guy, 2.0f, 0.0001f);
                            MBDObjJumpStart(player->player_obj, 2.0f, 0.0001f);
                            HuPrcSleep(30);
                        } else {
                            HuAudFXPlay(0x2A1);
                            MBDDlgWinExec(10, 0x2F01);
                            omDelPrcObj(guyProc);
                            while (guy->velocity.x <= 100.0f) {
                                guy->velocity.x += 4.0f;
                                HuPrcVSleep();
                            }
                            MBDModelKill(guy);
                            goto turnEnd;
                        }
                        if (MBDPlayerComCheck(system->current_player_index) != 0 && system->show_com_minigames != 0) {
                            s32 roll = MBDRand(1000.0f);

                            if (roll < 500) {
                                GwPlayer[system->current_player_index].gameCoin = 0;
                                GwPlayer[system->current_player_index].bonusCoin = 0;
                            } else if (roll < 870) {
                                GwPlayer[system->current_player_index].bonusCoin = 2;
                            } else if (roll < 950) {
                                GwPlayer[system->current_player_index].bonusCoin = 4;
                            } else if (roll < 985) {
                                GwPlayer[system->current_player_index].bonusCoin = 8;
                            } else if (roll < 995) {
                                GwPlayer[system->current_player_index].bonusCoin = 16;
                            } else if (roll < 999) {
                                GwPlayer[system->current_player_index].bonusCoin = 32;
                            } else {
                                GwPlayer[system->current_player_index].bonusCoin = 64;
                            }
                            WipeCreateOut(9, 16);
                            HuPrcSleep(17);
                            MBDModelKill(guy);
                            MBDObjJumpStart(player->player_obj, 0.0f, 0.0f);
                            player->player_obj->velocity.x = 0.0f;
                            HuPrcSleep(5);
                            WipeCreateIn(9, 16);
                            HuPrcSleep(17);
                        } else {
                            u32 j;
                            s32 roll;

                            mbGameMode = 8;
                            mbdExitType = 2;
                            mbdExitArg = 1;
                            mbExitWipeType = 9;
                            GwPlayer[OPPONENT].group = 1;
                            GwPlayer[2].group = 1;
                            GwPlayer[3].group = 1;
                            player->group = 0;
                            roll = MBDRand(100.0f);
                            for (j = 0; j < 4; j++) {
                                if (roll < mbdMgPickRateTbl[j]) {
                                    break;
                                }
                            }
                            if (j == 4) {
                                j = 3;
                            }
                            system->minigame_index = mbdMgPickTbl[j];
                            HuPrcSleep(-1);
                        }
                    gameGuyResult:
                        if (MBDPlayerComCheck(system->current_player_index) != 0 && system->show_com_minigames != 0) {
                            coins = GwPlayer[system->current_player_index].gameCoin * GwPlayer[system->current_player_index].bonusCoin;
                            if (coins >= 999) {
                                coins = 999;
                            }
                            sprintf(text, "%d", coins);
                            if (coins != 0) {
                                MBDWinInsertOpen(0x2F03, text, 0, 0, 0, 0);
                                MBDDlgWinTextWaitCur(system->current_player_index);
                                MBDDlgWinCloseCur();
                            } else {
                                MBDDlgWinExecCenter(0x2F04);
                                MBDPlayerMotionSetCur(-1, 2, 0);
                                CharFXPlayPlayer(0x286, system->current_player_index);
                                MBDModelMotionWait(player->player_obj);
                                HuPrcSleep(20);
                                MBDPlayerMotionShiftCur(-1, -1, 0, 5, 2);
                            }
                        }
                        if (GwPlayer[system->current_player_index].gameCoin != 0 && GwPlayer[system->current_player_index].bonusCoin != 0) {
                            MBDCoinChangeCreate(system->current_player_index,
                                                  GwPlayer[system->current_player_index].gameCoin * GwPlayer[system->current_player_index].bonusCoin);
                            MBDCoinTakeCreate(system->current_player_index,
                                                  GwPlayer[system->current_player_index].gameCoin * GwPlayer[system->current_player_index].bonusCoin);
                            if (MBDPlayerComCheck(system->current_player_index) != 0 && system->show_com_minigames != 0) {
                                HuPrcSleep(20);
                                MBDPlayerMotionSetCur(-1, 6, 0);
                                CharFXPlayPlayer(0x274, system->current_player_index);
                                MBDModelMotionWait(player->player_obj);
                                MBDPlayerMotionShiftCur(-1, -1, 0, 5, 2);
                            }
                        }
                        if (MBDPlayerComCheck(system->current_player_index) != 0 && system->show_com_minigames != 0) {
                            break;
                        }
                        goto waitEnd;
                    case 8:
                        HuPrcSleep(8);
                        MBDStatusFlipOut(-1);
                        MBDHostGuideAppear(&player->player_obj->coords);
                        HuAudFXPlay(0x2A7);
                        MBDDlgWinExec(21, 0x1F2F);
                        MBDCurPlayerTurnProc();
                        mbGameMode = 9;
                        HuPrcSleep(-1);
                    waitEnd:
                        HuPrcSleep(30);
                        break;
                    case 10:
                        if (player->stats.partners.frontID == -1 && player->stats.partners.backID == -1) {
                            MBDDlgWinExecCenter(0x1F1E);
                        } else if ((player->stats.partners.frontID != -1 && player->stats.partners.frontPoweredUp == 2) ||
                                   (player->stats.partners.backID != -1 && player->stats.partners.backPoweredUp == 2)) {
                            MBDDlgWinExecCenter(0x1F1F);
                        } else {
                            MBDHostCreate(&player->player_obj->coords);
                            MBDHostLowerQuiet(1);
                            MBDHostBobStart();
                            HuAudFXPlay(0x159);
                            MBDDlgWinExec(22, 0x1F1D);
                            HuAudFXPlay(0x1F6);
                            effect = MBDPlayerVibrateObjCreate(-1, 0, 5);
                            MBDHostLightAnim(0);
                            MBDPlayerVibrateObjKill(effect);
                            MBDHostBobStop();
                            MBDHostRaiseExec(2);
                            MBDHostKill();
                            partners[0] = NULL;
                            partners[1] = NULL;
                            if (player->stats.partners.frontID != -1) {
                                partners[0] = MBDModelCreate(0x38, NULL);
                                MBDModelTempAllocFree(partners[0]);
                                HuVecCopy3F(&partners[0]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 0)->coords);
                                Hu3DMotionAttrChange(partners[0]->omObj1->model[0], 2, 0);
                            }
                            if (player->stats.partners.backID != -1) {
                                partners[1] = MBDModelCreate(0x38, NULL);
                                MBDModelTempAllocFree(partners[1]);
                                HuVecCopy3F(&partners[1]->coords, &MBDGetPlayerPartnerRef(system->current_player_index, 1)->coords);
                                Hu3DMotionAttrChange(partners[1]->omObj1->model[0], 2, 0);
                            }
                            HuAudFXPlay(0x1FA);
                            if (partners[0] != NULL) {
                                MBDModelMotionWait(partners[0]);
                                MBDModelKill(partners[0]);
                            }
                            if (partners[1] != NULL) {
                                MBDModelMotionWait(partners[1]);
                                MBDModelKill(partners[1]);
                            }
                            Duel_PowerUpPartners(system->current_player_index);
                            HuPrcChildLink(proc, MBDSideBannerCreate(0));
                            HuPrcChildWait();
                        }
                        break;
                    case 5:
                        if (system->current_board_index != 5) {
                            MBDDiceTypeNextSet(system->current_player_index, 1);
                            if (mbdPartnerDirUsedF == 0) {
                                s8 link = player->nlink;
                                s8 idx = player->nidx;

                                player->nlink = player->blink;
                                player->nidx = player->bidx;
                                player->blink = link;
                                player->bidx = idx;
                            }
                            player->rev = 7;
                            mbdPartnerDirUsedF = 1;
                            goto diceRoll;
                        }
                        break;
                    case -1:
                    boardEvent:
                        MBDPlayerMotionSet(-1, -1, 2);
                        HuPrcSleep(30);
                        if (mbdMgReturnHook != 0) {
                            ((void (*)(void))mbdMgReturnHook)();
                        }
                        mbdEventResult = 0;
                        goto walkStop;
                }
                mbGameMode = 6;
                mbdEventResult = MBDMasuEventCall(masu, 5);
                if (mbdExitType < 0) {
                    goto turnEnd;
                }
                HuPrcSleep(-1);
            case 6:
                HuPrcSleep(30);
                goto turnEnd;
            case 8:
                goto gameGuyResult;
            case 9:
                goto waitEnd;
            case 10:
                goto boardEvent;
        }
    turnEnd:
        mbItemBtnF = 0;
        if (system->current_player_index > 0 && system->total_turns >= 0 && system->current_turn >= system->total_turns) {
        duelEnd:
            HuAudFXPlay(0x20C);
            MBDHostGuideAppear(&player->player_obj->coords);
            HuAudFXPlay(0x2A6);
            MBDDlgWinExecAny(21, 0x2000);
            GwSystem.boardData.halfWordBytes[0] = MBDMasuItemCountGet(0);
            GwSystem.boardData.halfWordBytes[1] = MBDMasuItemCountGet(1);
            mbdExitType = 32;
            mbdExitArg = 1;
            mbExitWipeType = 2;
            HuPrcSleep(-1);
        }
        HuPrcSleep(4);
        HuPrcChildLink(proc, MBDScissorWipeOutStart());
        HuPrcChildWait();
        MBDNextPlayerTurn();
        for (i = 0; i < 2; i++) {
            MBDPlayerForwardSet(i);
            MBDMotionSet(MBDGetPlayerStruct(i)->player_obj, -1, 2);
        }
        HuPrcVSleep();
        MBDCameraSnapPlayer(NULL);
        mbGameMode = 1;
    }
}

// Save and return to the previous overlay.
void sMBDOvlReturnProc(void) {
    HuPrcVSleep();
    MBDMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    MBDExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

extern u8 WipeState;
s16 MBDGetCurrentPlayerIndex(void);
void MBDDiceRollSfxPause(s32 playerNo);
void MBDDiceRollSfxResume(s32 playerNo);
void MBDPauseCreate(s32 padNo);
void MBDPartnerDescExec(s32 player);
void MBDMapScrollExec(s32 padIdx);

// Watch the buttons for the pause menu and the other controls usable during a turn.
void sMBDPadProc(void) {
    Vec2f pos;
    s32 curPlayerNo;
    s32 i;
    s32 pad;

    while (TRUE) {
        HuPrcVSleep();
        if (WipeStatGet() != 0) {
            continue;
        }
        if (mbItemBtnF == 0) {
            continue;
        }
        if (WipeState == 3) {
            continue;
        }
        curPlayerNo = MBDGetCurrentPlayerIndex();
        for (i = 0; i < 4; i++) {
            if (ContBtnDown[i] & START_BUTTON) {
                MBDDiceRollSfxPause(curPlayerNo);
                MBDCameraPos2DGet(&pos);
                MBDCameraPos2DSet(&pos);
                MBDPauseCreate(i);
                MBDDiceRollSfxResume(curPlayerNo);
                break;
            }
            if (i < 2 && MBDPlayerComCheck(i) == 0) {
                pad = GwPlayer[i].pad;
                if (i == curPlayerNo) {
                    if (mbBranchHelpF != 0 && (ContBtnDown[pad] & B_BUTTON)) {
                        MBDDiceRollSfxPause(i);
                        HuWinPauseF = 1;
                        omAllPause();
                        MBDPartnerDescExec(i);
                        omAllResume();
                        HuWinPauseF = 0;
                        MBDDiceRollSfxResume(i);
                        break;
                    }
                    if (mbCameraBtnF != 0 && (ContBtnDown[pad] & R_TRIG)) {
                        MBDDiceRollSfxPause(curPlayerNo);
                        MBDMapScrollExec(pad);
                        MBDDiceRollSfxResume(curPlayerNo);
                        break;
                    }
                }
            }
        }
    }
}

void MBDPlayerPosMasuSet(s16, s16);
void MBDCurPlayerTurnCreate(void);
void sMBDPadProc(void);

// Entry point: set the board up and start the loop.
void MBDStart(u32 mode) {
    GW_PLAYER *player;
    s32 i;

    for (i = 0; i < 2; i++) {
        s16 masuID;
        player = MBDGetPlayerStruct(i);
        masuID = MBDMasuLinkMasuIdGet(player->clink, player->cidx);
        MBDPlayerPosMasuSet(i, masuID);
        MBDPartnerPosSet(i);
    }

    MBDBackTileReqAll();
    MBDCameraZoomSpeedSet(1.0f);
    MBDCameraSpeedSet(-1.0f);
    Hu3DBGColorF = 1;
    switch (mode) {
        case 0:
            switch (mbGameMode) {
                case 0:
                case 1:
                    WipeCreateIn(0, 0);
                    MBDScissorClosedSet();
                    break;
                default:
                    if (mbReturnWipeType != -1) {
                        if (mbReturnWipeType == 0) {
                            WipeColorSet(255, 255, 255);
                        } else {
                            WipeColorSet(0, 0, 0);
                        }
                        WipeCreateIn(mbReturnWipeType, 0x10);
                        mbReturnWipeType = -1;
                        MBDPlayerVibrate(0, 0);
                        MBDPlayerVibrate(1, 0);
                    } else {
                        WipeCreateIn(0xFF, 0x10);
                    }
                    MBDCameraZoomSet(mbCameraZoomKeep);
                    MBDScissorFullSet();
                    break;
            }
            MBDCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
            omAddPrcObj(MBDCurPlayerTurnCreate, 0xEFFF, 0x4000, 0);
            omAddPrcObj(sMBDOvlExitProc, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(sMBDPadProc, 0x1001, 0, 0), 0x80);
            mbCameraBtnF = 0;
            mbItemBtnF = 0;
            mbBranchHelpF = 0;
            omAddPrcObj(MBDCameraFocusProc, 0x1005, 0, 0);
            MBDCameraFocusModeSet(1);
            if (HuSndMusVolGet(HuAudSeqId) < 0x7F) {
                MBDMusicFadeUp();
                return;
            }
            return;
        case 1:
            MBDCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
            omAddPrcObj(sMBDOvlExitProc, 0x1005, 0, 0);
            omPrcSetStatBit(omAddPrcObj(sMBDOvlReturnProc, 0x1005, 0, 0), 0x80);
            mbCameraBtnF = 1;
            return;
        case 2:
            MBDStatusHideAll();
            MBDCameraFocusModeSet(0);
            break;
    }
}

// Leave the board overlay.
void MBDOvlExit(s16 wipeType) {
    Hu3DDitherModeLast.unk_02 = 1;
    mbdExitType = MBD_EXIT_OVL;
    D_800D1360.unk_20 = wipeType;
    mbdExitArg = 0;
}

// Set the wipe used when the board comes back (-1 for the usual one).
void MBDReturnWipeSet(s32 wipeType) {
    mbReturnWipeType = wipeType;
}

// Ask to leave the board for another overlay.
void MBDOvlExitEvent(s32 ovl, s16 event, s16 wipeType, s16 fadeMusicF) {
    mbdExitOvl = ovl;
    mbdExitEvent = event;
    mbdExitType = MBD_EXIT_EVENT;
    D_800D1360.unk_20 = wipeType;
    mbdExitArg = fadeMusicF;
}

// Leave to run an event overlay.
void MBDExitOvlSet(s32 ovl, s16 event, s16 wipeType) {
    MBDOvlExitEvent(ovl, event, wipeType, 0);
}

// Note that practice was quit.
void MBDPracticeQuitSet(void) {
    omSysExitReq = 1;
}

// Leave to run a minigame.
void MBDOvlExitMinigame(s16 wipeType, s16 fadeMusicF) {
    mbdExitType = MBD_EXIT_MINIGAME;
    D_800D1360.unk_20 = wipeType;
    mbdExitArg = fadeMusicF;
    MBDOvlCallClose();
}

// Get the reason for leaving.
s16 MBDExitTypeGet(void) {
    return mbdExitType;
}

// Jump the camera to a position or the current player.
void MBDCameraSnapPlayer(Vec *pos) {
    f32 zoomSpeed;
    f32 speed;
    Vec *target;

    target = pos;
    MBDBackDecodeStop();
    MBDBackDecodeStart();
    speed = MBDCameraSpeedGet();
    MBDCameraSpeedSet(-1.0f);
    zoomSpeed = MBDCameraScrollDivGet();
    MBDCameraZoomSpeedSet(1.0f);
    MBDBackTileReqAll();
    if (target == NULL) {
        target = &MBDGetPlayerStruct(CUR_PLAYER)->player_obj->coords;
    }
    MBDCameraPos3DSet(target);
    HuPrcVSleep();
    MBDCameraZoomSpeedSet(zoomSpeed);
    MBDCameraSpeedSet(speed);
}
