#include "SpinyDesert.h"

// Returns the space beside the current star.
s16 MB3Ev_StarGuideMasuGet(void) {
    return mb3ev_StarGuideMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]];
}

// Shuffles the order of the eight star places and picks the decoy star.
void MB3Ev_StarShuffle(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 a;
    s32 b;
    s32 temp;

    for (i = 0; i < 60; i++) {
        a = rand8() & 7;
        b = rand8() & 7;
        if (a != b && a >= mb3ev_StarMinOrder[b] && b >= mb3ev_StarMinOrder[a]) {
            temp = mb3ev_StarOrder[a];
            mb3ev_StarOrder[a] = mb3ev_StarOrder[b];
            mb3ev_StarOrder[b] = temp;
            temp = mb3ev_StarMinOrder[a];
            mb3ev_StarMinOrder[a] = mb3ev_StarMinOrder[b];
            mb3ev_StarMinOrder[b] = temp;
        }
    }
    for (i = 0; i < MB3_STAR_NUM; i++) {
        system->star_spawn_indices[i] = mb3ev_StarOrder[i];
    }
    do {
        GwSystem.boardData.halfWordBytes[0] = system->star_spawn_indices[MBRand(6.0f) + 1];
    } while (GwSystem.boardData.halfWordBytes[0] == 7);
    GWBoardFlagClear(0x12);
}

// Moves on to the next star place, reshuffling after the last one, and picks a new decoy.
void MB3Ev_StarNextPos(void) {
    GW_SYSTEM *loc;
    s32 sp7;
    s32 sp0;

    loc = &GwSystem;
    loc->current_star_spawn++;
    if (loc->current_star_spawn >= 8) {
        sp7 = loc->star_spawn_indices[7];
        loc->current_star_spawn = 0;
        GWBoardFlagSet(4);
        MB3Ev_StarShuffle();
        sp0 = loc->star_spawn_indices[0];
        if ((sp7 ^ sp0) == 0) {
            loc->star_spawn_indices[0] = loc->star_spawn_indices[7];
            loc->star_spawn_indices[7] = sp0;
        }
    }
    if (loc->current_star_spawn >= 7) {
        GwSystem.boardData.halfWordBytes[0] = loc->star_spawn_indices[MBRand(6.0f)];
    } else {
        GwSystem.boardData.halfWordBytes[0] = loc->star_spawn_indices[MBRand(7 - loc->current_star_spawn) + loc->current_star_spawn + 1];
    }
    GWBoardFlagClear(0x12);
}

// Sets the star space flags and space types for the real star and the decoy.
void MB3Ev_StarMasuInit(void) {
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    for (i = 0; i < MB3_STAR_NUM; i++) {
        GWBoardFlagSet(mb3ev_StarFlag[i]);
    }
    MBMasuTypeSet(mb3ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], 14);
    GWBoardFlagClear(mb3ev_StarFlag[system->star_spawn_indices[system->current_star_spawn]]);
    if (GwSystem.boardData.halfWordBytes[0] != -1) {
        MBMasuTypeSet(mb3ev_StarMasu[GwSystem.boardData.halfWordBytes[0]], 14);
    }
}

// Returns 1 if `space` has the real star, 2 if it has the decoy, otherwise 0.
s32 MB3Ev_StarCheck(s16 space) {
    GW_SYSTEM *system = &GwSystem;
    s32 i;

    for (i = 0; i < MB3_STAR_NUM; i++) {
        if (space == mb3ev_StarMasu[i]) {
            if (i == system->star_spawn_indices[system->current_star_spawn]) {
                system->unk_0E = mb3ev_StarFlag[i];
                return 1;
            }
            if (i == GwSystem.boardData.halfWordBytes[0]) {
                return 2;
            }
            break;
        }
    }
    return 0;
}

// Process that makes a star guide appear at the space in its user data.
void MB3Ev_StarGuideIn(void) {
    SpaceData *space = HuPrcCurrentGet()->user_data;
    Object *model;
    s32 obj;
    f32 scale;
    f32 angle;
    s32 i;

    HuAudFXPlay(0x11B);
    mb3ev_StarGuideInMdl = MBModelCreate(0x3A, NULL);
    model = mb3ev_StarGuideInMdl;
    func_800461B4_main(model->omObj1->model[0]);
    model->flags |= 4;
    func_800ECC54_shared_board(model);
    HuVecCopy3F(&model->coords, &space->coords);
    model->velocity.x = 50.0f;
    obj = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(obj, 2.0f, 20.0f, 1.0f);
    func_8000D018_main(obj, 30.0f);
    func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
    func_8001C8A8_main(obj, 1);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        func_8000D018_main(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        func_8000D018_main(obj, scale * 30.0f);
        HuPrcVSleep();
    }

    func_8000D018_main(obj, scale * 30.0f);
    HuPrcSleep(30);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    while (1) {
        func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (scale > 0.6f) {
            scale -= 0.04f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        if (model->velocity.x > 10.0f) {
            model->velocity.x -= 1.2f;
        }
        func_8000D018_main(obj, scale * 30.0f);
        func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        if ((model->velocity.x <= 10.0f) & (scale <= 0.6f)) {
            if (angle == 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, 0.0f);
    func_8000D044_main(obj);
    mb3ev_StarGuideInProc = 0;
    omDelPrcObj(NULL);
}

// Makes the guide hop and waits until it has landed.
void MB3Ev_StarGuideJump(UnkMBGuideData *guide) {
    Object *obj;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;

    HuPrcSleep(3);
    while (obj->velocity.z != 0.0f) {
        HuPrcVSleep();
    }
}

// The star tour: the guide shows both star places, in random order.
void MB3Ev_StarMapView(void) {
    UnkMBGuideData *guide;
    Process *proc;
    SpaceData *first;
    SpaceData *second;
    SpaceData *temp;
    s32 mesNum;
    GW_SYSTEM *system = &GwSystem;

    D_800A12D4_main = 0;
    guide = MBGuideCreate(0, 0);
    HuAudSeqPlay(0x12);
    MBGuideFaceCreate(guide->obj, 2, 0xF, 0xA007E);
    func_800FFF44_shared_board();
    MBModelDispOff(mb3_StarGuideMdl[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    MBModelDispOff(mb3_StarGuideMdl[GwSystem.boardData.halfWordBytes[0]]);
    WipeCreateIn(2, 0x10);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    func_800E6FCC_shared_board();
    func_800E9730_shared_board(3.0f);
    MB3Ev_StarGuideJump(guide);

    first = MBMasuGet(mb3ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
    second = MBMasuGet(mb3ev_StarGuideMasu[GwSystem.boardData.halfWordBytes[0]]);

    if (MBRandCheck100(50) != 0) {
        temp = first;
        first = second;
        second = temp;
    }

    if ((system->current_star_spawn == 0) && (GWBoardFlagCheck(4) == 0)) {
        mesNum = 0x5E09;
    } else {
        mesNum = 0x5E0A;
    }

    func_8005B43C_main(guide->amount, mesNum, -1, -1);
    func_80060C14_main(guide->amount, 1);
    HuAudFXPlay(0x2A7);
    temp = first;
    func_800EE2C0_shared_board(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    func_80060EA8_main(guide->amount, 1);
    func_8001FDE8_main(guide->obj->omObj1->model[0]);

    MBCameraPos3DSet(&temp->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);

    MBMotionSet(guide->obj, -1, 2);
    proc = omAddPrcObj(MB3Ev_StarGuideIn, 0x4800, 0, 0);
    mb3ev_StarGuideInProc = proc;
    proc->user_data = temp;
    HuPrcSleep(30);
    D_800CC69C_main[guide->amount].unk20 = 1;
    HuPrcVSleep();
    func_80060C14_main(guide->amount, 1);
    func_800EE2C0_shared_board(guide->amount);
    MBMotionShiftSet(guide->obj, -1, 0, 6, 2);
    func_80060EA8_main(guide->amount, 1);

    while (mb3ev_StarGuideInProc != NULL) {
        HuPrcVSleep();
    }
    temp = second;
    MBCameraPos3DSet(&temp->coords);
    MBCameraSpeedSet(5.0f);
    HuPrcSleep(5);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(5);

    proc = omAddPrcObj(MB3Ev_StarGuideIn, 0x4800, 0, 0);
    mb3ev_StarGuideInProc = proc;
    proc->user_data = temp;
    HuPrcSleep(30);
    D_800CC69C_main[guide->amount].unk20 = 1;
    HuPrcVSleep();
    func_80060C14_main(guide->amount, 1);
    func_800EE2C0_shared_board(guide->amount);
    func_80060EA8_main(guide->amount, 1);

    HuAudSeqFadeOut(0x5A);
    HuPrcSleep(30);
    WipeCreateOut(2, 0x10);
    HuPrcSleep(0x11);
    D_800A12D4_main = 1;
    func_80100130_shared_board();
    func_80046558_main(mb3ev_StarGuideInMdl->omObj1->model[0]);
    MBModelKill(mb3ev_StarGuideInMdl);
    MBModelDispOn(mb3_StarGuideMdl[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]]);
    MBModelDispOn(mb3_StarGuideMdl[GwSystem.boardData.halfWordBytes[0]]);
    MBGuideKill(guide);
    MBExit();
    omOvlReturnEx(1);
    omOvlKill();
    HuPrcVSleep();
}

// Process that flies the star to the player and adds it to their total.
void MB3Ev_StarGet(void) {
    Object *playerModel = HuPrcCurrentGet()->user_data;
    GW_PLAYER *player = MBPlayerGet(-1);
    Object *model;
    Vec camPos;
    f32 scale;
    f32 angle;
    s32 obj;
    s32 i;

    HuAudFXPlay(0x11B);
    model = MBModelCreate(0x1A, NULL);
    model->flags |= 4;
    func_800ECC54_shared_board(model);
    if (MBMasuLinkMasuIdGet(MBPlayerGet(-1)->clink, MBPlayerGet(-1)->cidx) == 0x8E) {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 15.0f;
    } else {
        HuVecCopyXYZ(&model->coords, playerModel->coords.x, playerModel->coords.y + 10.0f, playerModel->coords.z + 30.0f);
        HuVecCopyXYZ(&camPos, gCameraList->pos.x, gCameraList->pos.y, gCameraList->pos.z);
        model->velocity.x = 35.0f;
    }

    obj = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(obj, 1.0f, 20.0f, 1.0f);
    func_8000D018_main(obj, 15.0f);
    func_8001C8A8_main(obj, 1);
    func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);

    scale = 0.0f;
    for (i = 0; i < 6; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale += 0.5f;
        func_8000D018_main(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        scale -= 0.4f;
        func_8000D018_main(obj, scale * 15.0f);
        HuPrcVSleep();
    }

    func_8000D018_main(obj, scale * 15.0f);
    HuPrcSleep(20);
    HuAudFXPlay(0x132);

    angle = 0.0f;
    HuVecCopyXYZ(&camPos, player->player_obj->coords.x, player->player_obj->coords.y - 10.0f, player->player_obj->coords.z);
    MBPlayerPosMoveCreate(&model->coords, &camPos, &model->coords, 40);

    for (i = 0; i < 40; i++) {
        func_8008A2A0_main(HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        scale -= 0.05f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8000D018_main(obj, scale * 15.0f);
        func_8000CFA4_main(obj, model->coords.x, model->coords.y + model->velocity.x, model->coords.z);
        HuPrcVSleep();
    }

    MBModelKill(model);
    func_8000D044_main(obj);
    MBVecForwardSet(&player->player_obj->rot);
    MBPlayerVibrate(-1, 5);
    if (mb3ev_StarStolenF != 0) {
        func_8004A670_main(0xE);
    } else {
        HuAudSeqPlay(0x6F);
    }

    GwPlayer[GwSystem.current_player_index].star += 1;
    if (GwPlayer[GwSystem.current_player_index].star >= 100) {
        GwPlayer[GwSystem.current_player_index].star = 99;
    }

    MBPlayerMotionSet(-1, 6, 0);
    func_8004ACE0_main(0x262, GwSystem.current_player_index);
    if (mb3ev_StarStolenF != 0) {
        HuPrcSleep(16);
        func_80003A70_main(D_800CDBC8_main);
        func_8004A918_main(0x6F);
        func_8004A880_main(0);
        HuPrcSleep(110);
        func_80003B70_main(D_800CDBC8_main, 0);
        func_8004A72C_main(0xF);
    } else {
        HuPrcSleep(60);
    }
    omDelPrcObj(NULL);
}

// Runs MB3Ev_StarGet and waits for it. `source` is the object the star comes from.
void MB3Ev_StarGetExec(void *source) {
    Process *proc;

    mbItemBtnF = 0;
    proc = omAddPrcObj(MB3Ev_StarGet, 0x4800U, 0, 0);
    proc->user_data = source;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    mbItemBtnF = 1;
}

// Lets the current player look around the map.
void MB3_MapScroll(void) {
    mbCameraBtnF = 1;
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    omPrcResetStatBit(HuPrcCurrentGet(), 0x80);
    mbCameraBtnF = 0;
    mbItemBtnF = 1;
}

// Map view used from item menus. It leaves the camera button flag alone.
void MB3_MapScrollCancel(void) {
    mbItemBtnF = 0;
    omPrcSetStatBit(HuPrcCurrentGet(), 0x80);
    MBMapScrollExec(GwPlayer[GwSystem.current_player_index].pad);
    mbItemBtnF = 1;
}

// Shows the button help shown while choosing a path.
void MB3_BranchHelpStart(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    mb3_BranchStickHelp = func_800E210C_shared_board(0, 0x92, 1);
    mb3_BranchBtnHelp = func_800E210C_shared_board(1, 0xA0, 1);
    mb3_BranchItemHelp = func_800E210C_shared_board(0xD, 0xAE, 1);
    mb3_BranchMapScrollHelp = func_800E210C_shared_board(3, 0xBC, 1);
    mb3_BranchMapOverheadHelp = func_800E210C_shared_board(0xB, 0xCA, 1);
    HuPrcSleep(3);
    mbCameraBtnF = 1;
    D_800D51F8_main = 1;
}

// Removes the path choice help.
void MB3_BranchHelpEnd(void) {
    mbCameraBtnF = 0;
    D_800D51F8_main = 0;
    MBHelpWinKill(mb3_BranchStickHelp);
    MBHelpWinKill(mb3_BranchBtnHelp);
    MBHelpWinKill(mb3_BranchItemHelp);
    MBHelpWinKill(mb3_BranchMapScrollHelp);
    MBHelpWinKill(mb3_BranchMapOverheadHelp);
}

// Runs the shop item menu. A computer player's choice is entered for them.
s32 MB3_ComShopItemChoice(u8 *enabled) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = MB3_ComShopItemCalc();
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < 9; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = func_8005E1D8_main(mbDlgWinId, i, 0);
        if (i == -1) {
            return -1;
        }
    } while (enabled[i] == 0);
    return i;
}

// Runs the shop's first menu, for people and computer players.
s32 MB3_ComShopEnterChoice(void) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1; // dead store; matches func_800FA104_shared_board
                presses = MB3_ComShopEnterCalc();
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    func_8005E1D8_main(mbDlgWinId, 0, 1);
}

// Computer player: decides whether to ask Boo for a star (1), coins (0) or nothing (2).
void MB3_ComTeresaTypeCalc(void) {
    s32 current;
    s32 i;
    s32 j;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if ((i != current) && (GwPlayer[i].star != 0)) {
            break;
        }
    }

    if (i != MB_MAX_PLAYERS) {
        if (GwPlayer[current].coin >= 50) {
            if (MBRand(100.0f) < (GwPlayer[current].coin + 10)) {
                mb3_ComTeresaType = 1;
                if (GwPlayer[current].star < STARS_MAX) {
                    return;
                }
            }
        }
    }

    for (j = 0; j < MB_MAX_PLAYERS; j++) {
        if ((j != current) && (GwPlayer[j].coin >= 5)) {
            break;
        }
    }

    if (j != MB_MAX_PLAYERS) {
        mb3_ComTeresaType = 0;
        return;
    }
    mb3_ComTeresaType = 2;
}

// Computer player: picks whom Boo should steal from.
void MB3_ComTeresaTargetCalc(void) {
    s32 byRank[MB_MAX_PLAYERS];
    s32 current;
    s32 target;
    s32 rank;
    s32 i;

    current = GwSystem.current_player_index;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        byRank[i] = -1;
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        rank = MBPlayerStealRankGet(i);
        while (1) {
            if (byRank[rank] == -1) {
                break;
            }
            rank++;
        }
        byRank[rank] = i;
    }

    MB3_ComTeresaTypeCalc();

    if (mb3_ComTeresaType == 1) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = byRank[i];
            if ((target != current) && (GwPlayer[target].star != 0)) {
                mb3_ComTeresaPlayer = target;
                break;
            }
        }
    } else if (mb3_ComTeresaType == 0) {
        for (i = 0; i < MB_MAX_PLAYERS; i++) {
            target = byRank[i];
            if ((target != current) && (GwPlayer[target].coin >= 5)) {
                mb3_ComTeresaPlayer = target;
                break;
            }
        }
    }

    if (i == MB_MAX_PLAYERS) {
        mb3_ComTeresaType = 2;
    }
}

// Runs one of Boo's menus. `menuType` selects the type menu (0) or the player menu (1).
s32 MB3_ComTeresaChoice(u8 *enabled, s32 menuType, s32 noCancel) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                if (menuType == 0) {
                    MB3_ComTeresaTargetCalc();
                    presses = mb3_ComTeresaType + 1;
                } else {
                    presses = mb3_ComTeresaPlayer + 1;
                }
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    while (1) {
        i = func_8005E1D8_main(mbDlgWinId, i, noCancel);
        if (noCancel == 0) {
            if (i == -1) {
                return -1;
            }
        }
        if (enabled[i] != 0) {
            return i;
        }
    }
}

// Boo menu: coins or a star.
s32 MB3_ComTeresaTypeChoice(s32 enabled) {
    return MB3_ComTeresaChoice(enabled, 0, 1);
}

// Boo menu: which player.
s32 MB3_ComTeresaPlayerChoice(s32 enabled) {
    return MB3_ComTeresaChoice(enabled, 1, 0);
}

// Entry point 0: sets board index 2 and starts overlay 0x47.
void MB3_BoardInit(void) {
    GwSystem.current_board_index = 2;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192U);
}

// Entry point 1: resets the board's saved state for a new game.
void MB3_SaveInit(void) {
    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    GWBoardFlagSet(3);
    MB3Ev_StarShuffle();
    GwSystem.bank_coins = 0;
    GwSystem.slow_dice_flags = 0;
    GwSystem.forceShopHost = 0;
    GwSystem.wackyWatchUsedState = 0;
    GwSystem.boardData.halfWordBytes[2] = 0;
    omOvlReturnEx(1);
}

void MBObjectSetup(s32 arg0, s16 arg1, s32 arg2, s32 unused);
void MBMasuBlockTblExtSet(s16 *arg0);
void MBMasuBlockTblSet(s16 *arg0);
void MBMasuStarSet(s32 arg0, s16 arg1);
void func_800EBDAC_shared_board(void);
extern s16 mb3_MasuBlockTblExt[];
extern s16 mb3_MasuBlockTbl[];
void MB3_StarGuideCreateAll(void);
void MB3_TeresaGuideCreateAll(void);
void MB3_BankCoinCreateAll(void);
void MB3_GateCreateAll(void);
void MB3_BankMapIconCreate(void);
void MB3_ShopMapIconCreate(void);
void MB3Ev_Teresa(void);
void MB3Ev_ItemMajinLamp(void);
void MB3Ev_ItemMajinLampStar(void);
void MB3Ev_ItemWarpBlock(void);
void MB3Ev_ItemKinoko(void);
void MB3Ev_ItemShake(void);
void MB3Ev_KSuitStart(void);
void MB3Ev_KSuitEnd(void);
void MB3Ev_ItemShopPhone(void);
void MB3Ev_ItemKoopaPhone(void);
void MB3Ev_ItemStarYoke(void);
void MB3Ev_ItemKeyManUse(void);
void MB3Ev_ItemNullUse(void);
void MB3Ev_ItemExchangeBox(void);
void MB3Ev_ItemGambleCoin(void);
void MB3Ev_ItemAfter5(void);
void MB3_KinokoIconInitAll(void);
void MB3Ev_ItemKoopaNKinoko(void);
void MB3Ev_ItemNKinoko(void);
void MB3Ev_ItemKoopaRKinoko(void);
void MB3Ev_ItemRKinoko(void);
void MB3Ev_ItemRobBox(void);
void MB3Ev_JumpObjMain(void);
s32 MB3_ComItemDecide(void);

// Sets up lights, item event hooks, stars, guides, bank, gates and floating icons.
void MB3_ObjectSetup(void) {
    s32 i;

    omInitObjMan(0xA0, 0x28);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(2, 0xC8, 0xC8, 0xC8);
    MBObjectSetup(9, 0x23C, 0xB, 0);
    MBMasuBlockTblExtSet(mb3_MasuBlockTblExt);
    MBMasuBlockTblSet(mb3_MasuBlockTbl);
    MBItemHookSet(0, &MB3Ev_Teresa);
    MBItemHookSet(1, &MB3Ev_ItemMajinLamp);
    MBItemHookSet(9, &MB3Ev_ItemMajinLampStar);
    MBItemHookSet(2, &MB3Ev_ItemWarpBlock);
    MBItemHookSet(3, &MB3Ev_ItemRobBox);
    MBItemHookSet(4, &MB3Ev_KSuitStart);
    MBItemHookSet(5, &MB3Ev_KSuitEnd);
    MBItemHookSet(6, &MB3Ev_ItemKinoko);
    MBItemHookSet(7, &MB3Ev_ItemShake);
    MBItemHookSet(8, &MB3Ev_ItemPhoneMove);
    MBItemHookSet(0xA, &MB3Ev_ItemNKinoko);
    MBItemHookSet(0xB, &MB3Ev_ItemRKinoko);
    MBItemHookSet(0xE, &MB3Ev_ItemShopPhone);
    MBItemHookSet(0xF, &MB3Ev_ItemKoopaPhone);
    MBItemHookSet(0x10, &MB3Ev_ItemStarYoke);
    MBItemHookSet(0x11, &MB3Ev_ItemKeyManUse);
    MBItemHookSet(0x12, &MB3Ev_ItemNullUse);
    MBItemHookSet(0x13, &MB3Ev_ItemExchangeBox);
    MBItemHookSet(0x14, &MB3Ev_ItemGambleCoin);
    MBItemHookSet(0x15, &MB3Ev_ItemAfter5);
    MBItemHookSet(0xC, &MB3Ev_ItemKoopaNKinoko);
    MBItemHookSet(0xD, &MB3Ev_ItemKoopaRKinoko);
    MBComItemDecideHookSet(MB3_ComItemDecide);

    for (i = 0; i < MB3_STAR_NUM; i++) {
        MBMasuStarSet(i, mb3ev_StarGuideMasu[i]);
    }

    if (GWBoardFlagCheck(0xE) != 0) {
        GWBoardFlagClear(0xE);
        MB3Ev_StarNextPos();
    }

    MB3Ev_StarMasuInit();
    MB3_StarGuideCreateAll();
    MB3_TeresaGuideCreateAll();
    MB3_BankCoinCreateAll();
    MB3_GateCreateAll();
    MB3_BankMapIconCreate();
    MB3_ShopMapIconCreate();
    MB3_KinokoIconInitAll();
    func_800EBDAC_shared_board();
    omAddPrcObj(MB3Ev_JumpObjMain, 0x4800, 0, 0);
}

// Entry point 2: first time the board is loaded.
void MB3_Create() {
    HuAudSeqPlay(0x1A);
    D_800CE198_main = 0x1A;
    func_800F8D6C_shared_board(0x1A);
    Hu3DCamInit(2);
    MB3_ObjectSetup();
    MBMasuEventTblAdd(mb3_CommonEventTbl);
    MBMasuEventTblAdd(mb3_SpecialEventTbl);
    MBHatenaFuncSet(MB3Ev_SandHole);
    MBMasuEventTblAdd(mb3_TeresaEventTbl);
    MBMasuEventTblAdd(mb3_TurnStatusEventTbl);
    MBStart(0);
}

// Entry point 3: the board is loaded again, such as after a minigame.
void MB3_BoardReload(void) {
    Hu3DCamInit(1U);
    MB3_ObjectSetup();
    MBStart(1U);
}

extern s16 mb3_StarGuideObjMasu[];
extern s16 mb3_StarGuideMapPos[][2];

// Creates the guide model at star place `place` and its map icon.
void MB3_StarGuideCreate(s16 place) {
    Object *obj;

    if (mb3_StarGuideMdl[place] != NULL) {
        return;
    }
    obj = MBModelCreate(0x3A, NULL);
    func_8001FA68_main(obj->omObj1->model[0]);
    func_8001F9E4_main(obj->omObj1->model[0], 0xFF);
    func_8001FA68_main(obj->omObj2->model[0]);
    func_8001F9E4_main(obj->omObj2->model[0], 0xFF);
    func_800461B4_main(obj->omObj1->model[0]);
    if (mb3_StarGuideBaseMdl == NULL) {
        mb3_StarGuideBaseMdl = obj;
    }
    mb3_StarGuideMdl[place] = obj;
    obj->flags |= 2;
    HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
    obj->velocity.x = 10.0f;
    mb3_StarGuideFloatProc[place] = func_800EDB98_shared_board(obj, 6.0f, 2.0f);
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb3_StarGuideObjMasu[place])->coords);
    GwSystem.boardData.halfWordBytes[1] = func_800D771C_shared_board(0xB, obj, mb3_StarGuideMapPos[place][0], mb3_StarGuideMapPos[place][1]);
}

// Stops the floating processes of the star guides.
void MB3_StarGuideKill(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (mb3_StarGuideFloatProc[i] != NULL) {
            omDelPrcObj(mb3_StarGuideFloatProc[i]);
            mb3_StarGuideFloatProc[i] = NULL;
        }
    }
}

// Creates the guides for star places not yet taken, and for the decoy.
void MB3_StarGuideCreateAll(void) {
    s32 i;

    mb3_StarGuideBaseMdl = 0;
    for (i = 0; i < 8; i++) {
        mb3_StarGuideMdl[i] = 0;
        mb3_StarGuideFloatProc[i] = 0;
        MBKinokoEffKillHookSet(MB3_StarGuideKill);
        if (GWBoardFlagCheck(mb3_StarGuideFlag[i]) == 0) {
            MB3_StarGuideCreate(i);
        }
    }
    if (GwSystem.boardData.halfWordBytes[0] != -1) {
        MB3_StarGuideCreate(GwSystem.boardData.halfWordBytes[0]);
    }
}

// Creates the hidden Boo model and its map icon.
void MB3_TeresaGuideCreate(s16 teresaNo) {
    Object *obj;

    if (mb3_TeresaGuideMdl[teresaNo] != NULL) {
        return;
    }
    if (mb3_TeresaGuideBaseMdl == NULL) {
        obj = MBModelCreate(0xA, NULL);
        func_8001FA68_main(obj->omObj1->model[0]);
        func_8001FA68_main(obj->omObj2->model[0]);
        mb3_TeresaGuideBaseMdl = obj;
    } else {
        obj = MBModelLinkCreate(mb3_TeresaGuideBaseMdl);
    }
    MBModelDispOff(obj);
    mb3_TeresaGuideMdl[teresaNo] = obj;
    obj->flags |= 2;
    obj->velocity.x = 15.0f;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb3_TeresaGuideMasu[teresaNo])->coords);
    func_800D771C_shared_board(0xA, obj, mb3_TeresaGuideMapPos[teresaNo][0], mb3_TeresaGuideMapPos[teresaNo][1]);
}

// Creates the board's Boo.
void MB3_TeresaGuideCreateAll(void) {
    s32 i;

    mb3_TeresaGuideBaseMdl = 0;
    for (i = 0; i < 1; i++) {
        mb3_TeresaGuideMdl[i] = 0;
        MB3_TeresaGuideCreate(i);
    }
}

// Shows one coin in each bank pile for every ten coins banked (five at most).
void MB3_BankCoinHide(void) {
    s32 count;
    s32 i;
    s32 bank;

    for (bank = 0; bank < 2; bank++) {
        count = (GwSystem.bank_coins + 9) / 10;
        if (count > 5) {
            count = 5;
        }
        for (i = 0; i < count; i++) {
            MBModelDispOn(mb3_BankCoinMdl[(bank * 5) + i]);
        }
        for (; i < 5; i++) {
            MBModelDispOff(mb3_BankCoinMdl[(bank * 5) + i]);
        }
    }
}

// Creates one coin of the bank piles, hidden.
void MB3_BankCoinCreate(s16 coinNo) {
    Object *obj;

    if (mb3_BankCoinMdl[coinNo] != NULL) {
        return;
    }
    if (mb3_BankCoinBaseMdl == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        mb3_BankCoinBaseMdl = obj;
    } else {
        obj = MBModelLinkCreate(mb3_BankCoinBaseMdl);
    }
    mb3_BankCoinMdl[coinNo] = obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(mb3_BankCoinMasu[coinNo / 5])->coords);
    HuVecAdd(&obj->coords, &mb3_BankCoinOfs[coinNo % 5], &obj->coords);
    obj->omObj1->rot.x = mb3_BankCoinRot[coinNo % 5].x;
    obj->omObj1->rot.z = mb3_BankCoinRot[coinNo % 5].z;
    MBModelDispOff(obj);
}

// Creates all ten bank coins and shows the right number.
void MB3_BankCoinCreateAll(void) {
    s32 i;

    mb3_BankCoinBaseMdl = NULL;
    for (i = 0; i < 10; i++) {
        mb3_BankCoinMdl[i] = NULL;
        MB3_BankCoinCreate(i);
    }
    MB3_BankCoinHide();
}

// Creates one locked gate, turned to face along its path.
void MB3_GateCreate(s16 gateNo) {
    Object *obj;
    SpaceData *space;
    char pad[4];

    if (mb3_GateMdl[gateNo] == NULL) {
        if (mb3_GateBaseMdl == NULL) {
            obj = MBModelCreate(mb3_GateMdlTbl[GwSystem.current_board_index][0],
                                mb3_GateMotTbl[GwSystem.current_board_index]);
            MBModelTempAllocFree(obj);
            mb3_GateBaseMdl = obj;
        } else {
            obj = MBModelLinkCreate(mb3_GateBaseMdl);
        }
        mb3_GateMdl[gateNo] = obj;
        obj->flags |= 2;
        func_8001C814_main(obj->omObj1->model[0], 2, 1);
        HuVecCopy3F(&obj->coords, &MBMasuGet(mb3_GateMasu[gateNo])->coords);

        space = MBMasuGet(mb3_GateDirMasu[gateNo][0]);
        MBVecDirGet(&MBMasuGet(mb3_GateDirMasu[gateNo][1])->coords,
                    &space->coords, &obj->rot);
        func_800D771C_shared_board(0xC, obj,
                                   mb3_GateMapPos[gateNo][0],
                                   mb3_GateMapPos[gateNo][1]);
    }
}

// Creates both locked gates.
void MB3_GateCreateAll(void) {
    s32 i;

    mb3_GateBaseMdl = NULL;
    for (i = 0; i < 2; i++) {
        mb3_GateMdl[i] = 0;
        MB3_GateCreate(i);
    }
}

// Process that plays the second gate opening sound after a delay.
void MB3_GateLateSfx(void) {
    HuPrcSleep(mb3_GateLateSfxDelay[GwSystem.current_board_index]);
    HuAudFXPlay((s16)mb3_GateLateSfx[GwSystem.current_board_index]);
    omDelPrcObj(NULL);
}

// Opens gate `gateNo`. `side` picks the side it is opened from.
void MB3_GateOpen(s32 gateNo, s32 side) {
    MBMotionSet(mb3_GateMdl[gateNo], (side - 1), 0);
    func_8001C814_main(mb3_GateMdl[gateNo]->omObj1->model[0], 5, 0);

    if (mb3_GateOpenSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb3_GateOpenSfx[GwSystem.current_board_index]);
    }

    if (mb3_GateLateSfx[GwSystem.current_board_index] != -1) {
        omAddPrcObj(MB3_GateLateSfx, 0x1000U, 0, 0);
    }
}

// Waits according to the walk speed, then closes the gate.
void MB3_GateCloseProc(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 gateNo = (s32)HuPrcCurrentGet()->user_data;
    s32 sleepTime;

    switch (system->walk_speed) {
        case 0:
            HuPrcSleep(5);
            break;
        case 1:
            HuPrcSleep(10);
            break;
        default:
            HuPrcSleep(15);
            break;
    }

    func_8001C814_main(mb3_GateMdl[gateNo]->omObj1->model[0], 1, 4);

    if (mb3_GateCloseSfx[GwSystem.current_board_index] != -1) {
        HuAudFXPlay(mb3_GateCloseSfx[GwSystem.current_board_index]);
    }

    omDelPrcObj(NULL);
}

// Starts closing gate `gateNo`.
void MB3_GateClose(s32 gateNo) {
    Process *process = omAddPrcObj(MB3_GateCloseProc, 0x1000, 0, 0);

    process->user_data = (void *)gateNo;
}

// Adds the map icons for the two banks.
void MB3_BankMapIconCreate(void) {
    s32 i;

    mb3_GateBaseMdl = NULL;
    for (i = 0; i < 2; i++) {
        func_800D7790_shared_board(8, &MBMasuGet(mb3_BankMapMasu[i])->coords, mb3_BankMapPos[i][0], mb3_BankMapPos[i][1]);
    }
}

// Adds the map icons for the two shops.
void MB3_ShopMapIconCreate(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_800D7790_shared_board(9, &MBMasuGet(mb3_ShopMapMasu[i])->coords, mb3_ShopMapPos[i][0], mb3_ShopMapPos[i][1]);
    }
}

// Walks a list of star places and returns 1 if the decoy comes before any place that still has a star.
s32 MB3_StarAheadCheck(s16 *list) {
    s32 i = 0;
    s32 found = 0;

    for (; i < 8; i++, list++) {
        if (*list == GwSystem.boardData.halfWordBytes[0]) {
            found = 1;
            break;
        }
        if (GWBoardFlagCheck(mb3_StarAheadFlag[*list]) == 0) {
            break;
        }
    }
    return found;
}

const u8 mb3_PadBitTbl[] = { 1, 2, 4, 8, 0, 0, 0, 0 };

extern s16 mb3ev_StarAheadList1[];
extern s16 mb3ev_StarAheadList2[];
extern s16 mb3ev_StarAheadList3[];
extern s16 mb3ev_StarAheadList4[];
extern s16 mb3ev_StarAheadList5[];
extern s16 mb3ev_StarAheadList6[];
extern s16 mb3ev_StarAheadList7[];

// Records, per player, whether the decoy star is the next star ahead of them.
s32 MB3Ev_StarAheadFlagSet(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 *list;

    switch (MBMasuLinkMasuIdGet(player->clink, player->cidx)) {
        case 0x79:
            list = mb3ev_StarAheadList1;
            break;
        case 0x84:
            list = mb3ev_StarAheadList2;
            break;
        case 0x89:
            list = mb3ev_StarAheadList3;
            break;
        case 0x8A:
            list = mb3ev_StarAheadList4;
            break;
        case 0x8B:
            list = mb3ev_StarAheadList5;
            break;
        case 0x6F:
            list = mb3ev_StarAheadList6;
            break;
        default:
            list = mb3ev_StarAheadList7;
            break;
    }
    if (MB3_StarAheadCheck(list)) {
        GwSystem.boardData.halfWordBytes[2] |= 1 << GwSystem.current_player_index;
    } else {
        GwSystem.boardData.halfWordBytes[2] &= ~(1 << GwSystem.current_player_index);
    }
    return 0;
}

// Path event: moves the player on to a fixed space.
void MB3Ev_BranchMerge1(void) {
    MBMoveNextMasuSet(-1, 1, 7);
}

// Reverse-direction junction: asks for a path, or turns back at the end of a move.
void MB3Ev_Branch1Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x6D) {
        if (player->rev & 0x80) {
            if (mbWalkNum != 0) {
                MB3Ev_BranchMain((s16(*)[3])mb3ev_Branch1RevMasu, &mb3ev_Branch1RevLink, &mb3ev_Branch1RevComTree);
            } else {
                MBMoveBackMasuSet(-1, 1, 8);
            }
        } else {
            MBMoveBackMasuSet(-1, 1, 6);
        }
    }
}

// Junction with a fixed route when arriving from space 0x41.
void MB3Ev_Branch2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x41 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 2, 0);
        player->rev &= ~1;
    } else {
        MB3Ev_BranchMain(mb3ev_Branch2Masu, mb3ev_Branch2Link, mb3ev_Branch2ComTree);
    }
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB3Ev_Branch3(void) {
    MB3Ev_BranchMain(mb3ev_Branch3Masu, mb3ev_Branch3Link, mb3ev_Branch3ComTree);
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB3Ev_Branch4(void) {
    MB3Ev_BranchMain(mb3ev_Branch4Masu, mb3ev_Branch4Link, mb3ev_Branch4ComTree);
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB3Ev_Branch5(void) {
    MB3Ev_BranchMain(mb3ev_Branch5Masu, mb3ev_Branch5Link, mb3ev_Branch5ComTree);
    omDelPrcObj(NULL);
}

// Junction with a fixed route when arriving from space 0x32.
void MB3Ev_Branch6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 masu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    if (masu == 0x32 && !(player->rev & 0x80)) {
        MBMoveNextMasuSet(-1, 9, 0);
        player->rev &= ~1;
    } else {
        MB3Ev_BranchMain(mb3ev_Branch6Masu, mb3ev_Branch6Link, mb3ev_Branch6ComTree);
    }
    omDelPrcObj(NULL);
}

// Junction: asks which path to take.
void MB3Ev_Branch7(void) {
    MB3Ev_BranchMain(mb3ev_Branch7Masu, mb3ev_Branch7Link, mb3ev_Branch7ComTree);
    omDelPrcObj(NULL);
}

// Junction used only when walking in reverse.
void MB3Ev_Branch8Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB3Ev_BranchMain(mb3ev_Branch8RevMasu, mb3ev_Branch8RevLink, mb3ev_Branch8RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB3Ev_Branch9Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB3Ev_BranchMain(mb3ev_Branch9RevMasu, mb3ev_Branch9RevLink, mb3ev_Branch8RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB3Ev_Branch10Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB3Ev_BranchMain(mb3ev_Branch10RevMasu, mb3ev_Branch10RevLink, mb3ev_Branch10RevComTree);
    }
}

// Junction used only when walking in reverse.
void MB3Ev_Branch11Rev(void) {
    if ((MBPlayerGet(-1)->rev & 0x80) && mbWalkNum != 0) {
        MB3Ev_BranchMain(mb3ev_Branch11RevMasu, mb3ev_Branch11RevLink, mb3ev_Branch11RevComTree);
    }
}

// Reverse-direction junction with three paths. Computer players choose at random.
void MB3Ev_Branch12Rev(void) {
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 win;
    s32 choice;
    s32 count;

    if ((player->rev & 0x80) && mbWalkNum != 0) {
        MBPlayerMotionSet(-1, -1, 2);
        HuPrcVSleep();
        MB3_BranchHelpStart();
        switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
            case 0x62:
                win = func_800D76A0_shared_board(GwSystem.current_player_index, mb3ev_Branch12RevChoice1);
                choice = MBRand(3.0f);
                break;
            case 0x46:
                win = func_800D76A0_shared_board(GwSystem.current_player_index, mb3ev_Branch12RevChoice2);
                choice = 2;
                break;
            case 0x45:
                win = func_800D76A0_shared_board(GwSystem.current_player_index, mb3ev_Branch12RevChoice3);
                choice = MBRand(3.0f);
                break;
            default:
                win = func_800D76A0_shared_board(GwSystem.current_player_index, mb3ev_Branch12RevChoice4);
                choice = MBRand(3.0f);
                break;
        }
        func_800D742C_shared_board(win, GwSystem.current_player_index, 0);
        if (MBPlayerComCheck(-1) != 0) {
            count = choice;
            for (choice = 0; choice < count; choice++) {
                func_800D7250_shared_board(win, -2);
            }
            func_800D7250_shared_board(win, -4);
        }
        choice = func_800D7518_shared_board(win);
        func_800D6CA0_shared_board(win);
        MB3_BranchHelpEnd();
        switch (MBMasuLinkMasuIdGet(player->blink, player->bidx)) {
            case 0x62:
                switch (choice) {
                    case 0:
                        MBMoveNextMasuSet(-1, 9, 7);
                        player->rev &= ~1;
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 10, 6);
                        player->rev |= 1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 12, 1);
                        player->rev |= 1;
                        break;
                }
                break;
            case 0x46:
                switch (choice) {
                    case 0:
                        MBMoveNextMasuSet(-1, 9, 5);
                        player->rev |= 1;
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 10, 6);
                        player->rev |= 1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 12, 1);
                        player->rev |= 1;
                        break;
                }
                break;
            case 0x45:
                switch (choice) {
                    case 0:
                        MBMoveNextMasuSet(-1, 9, 5);
                        player->rev |= 1;
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 9, 7);
                        player->rev &= ~1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 12, 1);
                        player->rev |= 1;
                        break;
                }
                break;
            default:
                switch (choice) {
                    case 0:
                        MBMoveNextMasuSet(-1, 9, 5);
                        player->rev |= 1;
                        break;
                    case 1:
                        MBMoveNextMasuSet(-1, 9, 7);
                        player->rev &= ~1;
                        break;
                    default:
                        MBMoveNextMasuSet(-1, 10, 6);
                        player->rev |= 1;
                        break;
                }
                break;
        }
    }
}

// Path event: arriving from space 0x3B, sends the player the fixed way.
void MB3Ev_BranchMerge2(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x3b) {
        MBMoveNextMasuSet(-1, 0xb, 0xb);
    }
}

// Path event for arrival from space 0x43.
void MB3Ev_BranchMerge3(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x43) {
        MBMoveNextMasuSet(-1, 1, 0xd);
    }
}

// Path event for arrival from space 0x08.
void MB3Ev_BranchMerge4(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 8) {
        MBMoveNextMasuSet(-1, 2, 9);
    }
}

// Path event for arrival from space 0x09.
void MB3Ev_BranchMerge5(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 9) {
        MBMoveNextMasuSet(-1, 2, 2);
    }
}

// Path event for arrival from space 0x0D.
void MB3Ev_BranchMerge6(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xd) {
        MBMoveNextMasuSet(-1, 2, 9);
    }
}

// Path event for arrival from space 0x0F.
void MB3Ev_BranchMerge7(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0xf) {
        MBMoveNextMasuSet(-1, 4, 2);
    }
}

// Path event for arrival from space 0x54.
void MB3Ev_BranchMerge8(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x54) {
        MBMoveNextMasuSet(-1, 4, 2);
    }
}

// Path event for arrival from space 0x5B.
void MB3Ev_BranchMerge9(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5b) {
        MBMoveNextMasuSet(-1, 5, 0xa);
    }
}

// Path event for arrival from space 0x2A.
void MB3Ev_BranchMerge10(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x2a) {
        MBMoveNextMasuSet(-1, 5, 0x19);
    }
}

// Path event for arrival from space 0x2F.
void MB3Ev_BranchMerge11(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x2f) {
        MBMoveNextMasuSet(-1, 5, 0x14);
    }
}

// Path event for arrival from space 0x8B.
void MB3Ev_BranchMerge12(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x8b) {
        MBMoveNextMasuSet(-1, 5, 0x19);
    }
}

// Path event for arrival from space 0x5E.
void MB3Ev_BranchMerge13(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x5e) {
        MBMoveNextMasuSet(-1, 8, 1);
    }
}

// Path event for arrival from space 0x51.
void MB3Ev_BranchMerge14(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x51) {
        MBMoveNextMasuSet(-1, 5, 0x12);
    }
}

// Path event for arrival from space 0x42.
void MB3Ev_BranchMerge15(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x42) {
        MBMoveNextMasuSet(-1, 1, 0xd);
    }
}

// Path event for arrival from space 0x44.
void MB3Ev_BranchMerge16(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x44) {
        MBMoveNextMasuSet(-1, 9, 6);
    }
}

// Path event for arrival from space 0x33.
void MB3Ev_BranchMerge17(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x33) {
        MBMoveNextMasuSet(-1, 8, 1);
    }
}

// Path event for arrival from space 0x02.
void MB3Ev_BranchMerge18(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 2) {
        MBMoveNextMasuSet(-1, 0xb, 0xb);
    }
}

// Runs a menu at a gate. A computer player takes the first choice.
s32 MB3Ev_YesNoChoiceGet(s32 comChoice) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                presses = 1;
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    func_8005E1D8_main(mbDlgWinId, 0, 1);
}

// Locked gate: offers to use a Skeleton Key, and turns the player aside if the gate stays shut.
void MB3Ev_KeyManMasu(void) {
    GW_PLAYER *player;
    Process *proc;
    UnkVibrateProcess *vib;
    s32 masu;
    s32 faceSpace;
    s32 next;
    s32 arg;
    s32 ret;
    s32 a;
    s32 b;
    s32 blocked = 1;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);

    if ((((masu == 0x74) | (masu == 0x8C)) == 0 || !(player->rev & FLAG_REV)) &&
        (((masu == 0x75) | (masu == 0x8D)) == 0 || (player->rev & FLAG_REV))) {
        MBPlayerMotionSet(-1, -1, 2);

        if (MBItemFind(system->current_player_index, ITEM_SKELETON_KEY) != -1) {
            func_800DBEC0_shared_board(system->current_player_index);
            switch (masu) {
                case 0x75:
                case 0x74:
                    func_800ED20C_shared_board(-1, 8, 0x7D);
                    break;
                default:
                    func_800ED20C_shared_board(-1, 8, 0x7E);
            }

            proc = HuPrcCurrentGet();
            HuPrcChildLink(proc, MBCameraZoomMotStart(1.6f));
            HuPrcChildWait();
            MBPlayerVibrate(-1, 1);

            while (1) {
                MBDlgWinCreate(0x38, 0x4103);
                ret = MB3Ev_YesNoChoiceGet(0);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (ret) {
                    case 0:
                        MBDlgWinExec(0x38, 0x4104);
                        GwPlayer[system->current_player_index]
                            .itemNo[MBItemFind(system->current_player_index, ITEM_SKELETON_KEY)] = ITEM_NONE;

                        MBItemRemoveEmpty(GwSystem.current_player_index);
                        MBStatusItemIconSprReinit(-1);

                        switch (masu) {
                            case 0x74:
                                MB3_GateOpen(0, 0);
                                break;
                            case 0x75:
                                MB3_GateOpen(0, 1);
                                break;
                            case 0x8C:
                                MB3_GateOpen(1, 0);
                                break;
                            default:
                                MB3_GateOpen(1, 1);
                                break;
                        }
                        blocked = 0;
                        vib = MBPlayerVibrateObjCreate(-1, 2, 5);
                        HuPrcSleep(0x14);
                        MBPlayerVibrateObjKill(vib);
                        break;
                    case 1:
                        MBDlgWinExec(0x38, 0x4105);
                        break;
                    case 2:
                        MB3_MapScroll();
                        continue;
                }
                break;
            }
            func_800DB884_shared_board(system->current_player_index);
            proc = HuPrcCurrentGet();
            HuPrcChildLink(proc, MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
        } else {
            MBDlgWinExec(-1, 0x4106);
        }

        if (blocked != 0) {
            switch (masu) {
                case 0x74:
                    MBMoveNextMasuSet(-1, 0xA, 1);
                    player->rev |= 1;
                    break;
                case 0x75:
                    MBMoveNextMasuSet(-1, 0xA, 5);
                    player->rev &= ~1;
                    break;
                case 0x8C:
                    MBMoveNextMasuSet(-1, 0xB, 2);
                    player->rev |= 1;
                    break;
                default:
                    MBMoveNextMasuSet(-1, 0xB, 6);
                    player->rev &= ~1;
                    break;
            }
        }
    }
    omDelPrcObj(NULL);
}

// Empty. Called at the end of the bank event.
void MB3Ev_BankMasuEnd(void) {
}

// Fixes the route after the star space when the player came from space 99.
void MB3Ev_StarMasuRoute(void) {
    GW_PLAYER *player = MBPlayerGet(-1);

    if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == 2 && MBMasuLinkMasuIdGet(player->blink, player->bidx) == 99) {
        MBMoveNextMasuSet(-1, 9, 6);
    }
}

// Empty. Called at the end of the Boo event.
void MB3Ev_TeresaEnd(void) {
}

// Runs a menu. For a computer player, `comRule` is 0 or 1 (random player, weighted by rank), 2 (take `comChoice`) or a decision tree.
s32 MB3_ChoiceGet(s32 comRule, s32 comChoice) {
    s32 presses = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 padBits[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)padBits = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                switch (comRule) {
                    case 0:
                        presses = func_800EF0D8_shared_board(0) + 1;
                        break;
                    case 1:
                        presses = func_800EF0D8_shared_board(1) + 1;
                        break;
                    case 2:
                        presses = comChoice + 1;
                        break;
                    default:
                        presses = MBComTreeExec((void *)comRule) + 1;
                        break;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, padBits[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (presses != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; presses != 0; j++) {
            if (--presses == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = -0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    return func_8005E1D8_main(mbDlgWinId, 0, 1);
}

// Shows message `mesNum` in a window for player `playerNo`.
void MB3_PlayerMesShow(s16 charId, s32 mesNum, s16 align, s32 playerNo) {
    s16 winSize[2];
    s16 winId;

    func_80060394_main(1, winSize, mesNum);
    winId = MBWinCreate(charId, winSize, align);
    mbDlgWinId = winId;
    func_8005B43C_main(winId, mesNum, -1, -1);
    func_80061388_main(winId);
    func_800EBF98_shared_board(winId, playerNo);
    func_80061A5C_main(winId, 0);
    func_8005F364_main(winId);
}

// Process that keeps the selected item icon hidden.
void MB3_ItemIconHide(void) {
    while (TRUE) {
        MBStatusItemAttrSet(GwSystem.current_player_index, MBItemSelNoGet(), 0x8000);
        HuPrcVSleep();
    }
}

// Passing a star space: sells the real star for 20 coins, or makes the decoy vanish.
void MB3Ev_StarMasu(void) {
    GW_SYSTEM *loc;
    Object *star;
    SpaceData *space;
    s32 spaceIdx;
    s16 choice;
    s32 i;
    f32 size;
    f32 scale;

    spaceIdx = MBMasuCurGet();
    loc = &GwSystem;
    spaceIdx = MB3Ev_StarCheck(spaceIdx);
    if ((s16)spaceIdx == 1) {
        func_800DBEC0_shared_board(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        func_800ED20C_shared_board(-1, 8, MB3Ev_StarGuideMasuGet());
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuPrcSleep(20);
        HuAudFXPlay(0x159);
        if (GwPlayer[loc->current_player_index].itemTurn != 0) {
            MBDlgWinInsertCreate(0x16, 0x4805, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (GwPlayer[loc->current_player_index].star >= 99) {
            MBDlgWinExec(0x16, 0x4804);
            if (D_800A12D0_main != 0) {
                func_800039A4_main(D_800C9930_main, 60);
                func_80003310_main(D_800CE198_main);
                func_8004A670_main(0);
                func_8004A72C_main(0x5A);
                D_800C9930_main = -1;
            }
            func_800DB884_shared_board(loc->current_player_index);
            HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
            HuPrcChildWait();
        } else {
            if (GwPlayer[loc->current_player_index].coin >= 20) {
            purchaseMenu:
                MBDlgWinInsertCreate(0x16, 0x4800, GwPlayer[loc->current_player_index].chr + 0x1C00, 0, 0, 0, 0);
                choice = MB3_ChoiceGet(2, 0);
                MBDlgWinClose();
                MBDlgWinKill();
                switch (choice) {
                    case 0:
                        MBCoinChangeCreate(loc->current_player_index, -20);
                        MBCoinTakeCreate(loc->current_player_index, -20);
                        HuPrcSleep(30);
                        MBDlgWinExec(0x16, 0x4802);
                        if (D_800A12D0_main != 0) {
                            func_8004A950_main();
                            func_800039A4_main(D_800C9930_main, 60);
                            D_800C9930_main = -1;
                        } else {
                            HuAudSeqFadeOut(0x5A);
                        }
                        MB3Ev_StarGetExec((void *)mb3_StarGuideBaseMdl);
                        HuPrcSleep(30);
                        func_800EDA58_shared_board();
                        func_800FF7F0_shared_board(2);
                        break;
                    case 1:
                        if (D_800A12D0_main != 0) {
                            func_800039A4_main(D_800C9930_main, 60);
                            func_80003310_main(D_800CE198_main);
                            func_8004A670_main(0);
                            func_8004A72C_main(0x5A);
                            D_800C9930_main = -1;
                        }
                        MBDlgWinExec(0x16, 0x4803);
                        func_800DB884_shared_board(loc->current_player_index);
                        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                        HuPrcChildWait();
                        break;
                    case 2:
                        MB3_MapScroll();
                        goto purchaseMenu;
                    default:
                        break;
                }
            } else {
                MBDlgWinExec(0x16, 0x4801);
                if (D_800A12D0_main != 0) {
                    func_800039A4_main(D_800C9930_main, 60);
                    func_80003310_main(D_800CE198_main);
                    func_8004A670_main(0);
                    func_8004A72C_main(0x5A);
                    D_800C9930_main = -1;
                }
                func_800DB884_shared_board(loc->current_player_index);
                HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
                HuPrcChildWait();
            }
        }
    }
    if ((s16)spaceIdx == 2) {
        func_800DBEC0_shared_board(loc->current_player_index);
        MBPlayerMotionSet(-1, -1, 2);
        func_800ED20C_shared_board(-1, 8, mb3ev_StarGuideMasu[GwSystem.boardData.halfWordBytes[0]]);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
        HuPrcSleep(20);
        HuAudFXPlay(0x19C);
        star = mb3_StarGuideMdl[GwSystem.boardData.halfWordBytes[0]];
        for (i = 0xFF; i > 0; i -= 10) {
            func_8001F9E4_main(star->omObj1->model[0], i);
            func_8001F9E4_main(star->omObj2->model[0], i);
            HuPrcVSleep();
        }
        MBModelDispOff(star);
        GWBoardFlagSet(0x12);
        func_800D7770_shared_board(GwSystem.boardData.halfWordBytes[1]);
        space = MBMasuGet(mb3ev_StarMasu[GwSystem.boardData.halfWordBytes[0]]);
        size = space->rot.x;
        for (scale = size; scale > 0.0f; scale -= size / 10.0f) {
            HuVecCopyXYZ(&space->rot, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&space->rot, 0.0f, 0.0f, 0.0f);
        MBMasuTypeSet(mb3ev_StarMasu[GwSystem.boardData.halfWordBytes[0]], 1);
        func_800EBDAC_shared_board();
        for (; scale < size; scale += size / 10.0f) {
            HuVecCopyXYZ(&space->rot, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&space->rot, size, size, size);
        GwSystem.boardData.halfWordBytes[0] = -1;
        MBDlgResultWinExec(0x800);
        func_800DB884_shared_board(loc->current_player_index);
        HuPrcChildLink(HuPrcCurrentGet(), MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB3Ev_StarMasuRoute();
}

// Passing a bank: pay 5 coins, or collect everything when landing on it or using a Koopa Kard.
void MB3Ev_BankMasu(void) {
    Object *model;
    Object *effectModel;
    SpaceData *spaceA;
    SpaceData *spaceB;
    GW_SYSTEM *sys;
    Vec *vec;
    s16 mgId;
    s32 choice;
    s32 flag;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    char numStr[0x10];
    char totalStr[0x10];
    Vec bankDir;

    flag = 0;
    mgId = MBMasuCurGet();
    sys = &GwSystem;
    spaceA = NULL;
    spaceB = NULL;
    if (func_800DCD9C_shared_board(sys->current_player_index) <= 0) {
        MBPlayerVibrate(-1, 3);
    }
    MBPlayerMotionSet(-1, -1, 2);

    switch (mgId) {
        case 0x1C:
            func_800ED20C_shared_board(-1, 8, 0x7B);
            spaceA = MBMasuGet(0x7B);
            spaceB = MBMasuGet(0x1C);
            break;
        case 0x5F:
            func_800ED20C_shared_board(-1, 8, 0x78);
            spaceA = MBMasuGet(0x78);
            spaceB = MBMasuGet(0x5F);
            break;
    }

    HuPrcSleep(8);
    if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
        func_800DBEC0_shared_board(sys->current_player_index);
    }
    HuAudFXPlay(0x114);

    model = MBModelCreate(0x32, NULL);
    MBModelTempAllocFree(model);
    vec = &bankDir;
    HuVecSubtract(vec, &spaceB->coords, &spaceA->coords);
    MBVecNormalize(vec);
    HuVecCopy3F(&model->rot, vec);
    model->scale.y = 0.0f;
    HuVecCopy3F(&model->coords, &spaceA->coords);
    MBMotionSet(model, -1, 1);
    func_800D9A40_shared_board(model);

    effectModel = MBModelCreate(0x35, mb3_BankMotTbl);
    MBModelTempAllocFree(effectModel);
    HuVecCopy3F(&effectModel->rot, vec);
    HuVecCopy3F(&effectModel->coords, &spaceA->coords);
    effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 0.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    if (50.0f < angle) {
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        do {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
            angle -= scaleStep;
        } while (50.0f < angle);
    }

    model->scale.z = model->scale.x = model->scale.y = 1.0f;
    func_800D9A40_shared_board(effectModel);

    if (MBItemFind(-1, 0xF) != -1) {
    dialogLoop:
        MBDlgWinInsertCreate(-1, 0x3A1D, 0, 0, 0, 0, 0);
        choice = MB3_ChoiceGet((s32)mb3_KoopaKardComTree, 0);
        MBDlgWinClose();
        MBDlgWinKill();
        switch (choice) {
            case 0:
                flag = 1;
                break;
            case 2:
                MB3_MapScroll();
                goto dialogLoop;
        }
    }

    MBMotionSet(model, -1, 0);
    func_8001C92C_main(model->omObj1->model[0], 1.2f);
    while (MBMotionCheck(model) == 0) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x259);
    MBMotionSet(effectModel, 0, 0);
    while (MBMotionCheck(effectModel) == 0) {
        HuPrcVSleep();
    }
    MBMotionSet(effectModel, -1, 2);

    if (flag != 0) {
        sprintf(numStr, "%d", GwSystem.bank_coins);
        if (GwSystem.bank_coins != 0) {
            MBDlgWinInsertCreate(2, 0x3A1E, (s32)numStr, 0, 0, 0, 0);
        } else {
            MBDlgWinInsertCreate(2, 0x3A1F, 0, 0, 0, 0, 0);
        }
        func_800EC9DC_shared_board();
        MBDlgWinClose();
        MBDlgWinKill();

        if (GwSystem.bank_coins != 0) {
            mbItemBtnF = 0;
            MB3Ev_KoopaKardUse();
            mbItemBtnF = 1;
        } else {
            MBDlgWinInsertCreate(2, 0x3A21, 0, 0, 0, 0, 0);
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
            GwPlayer[sys->current_player_index].itemNo[MBItemFind(-1, 0xF)] = -1;
            MBItemRemoveEmpty(sys->current_player_index);
            MBStatusItemIconSprReinit(sys->current_player_index);
        }

        if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
            func_800DB884_shared_board(sys->current_player_index);
        }
    } else {
        if (func_800DCD9C_shared_board(sys->current_player_index) > 0) {
            if ((GwPlayer[sys->current_player_index].coin != 0) && (GwPlayer[sys->current_player_index].coin < 5)) {
                sprintf(numStr, "%d", GwPlayer[sys->current_player_index].coin);
                sprintf(totalStr, "%d", GwSystem.bank_coins + GwPlayer[sys->current_player_index].coin);
                MBDlgWinInsertCreate(2, 0x1201, (s32)numStr, (s32)totalStr, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += GwPlayer[sys->current_player_index].coin;
                MB3_BankCoinHide();
                MBCoinChangeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                MBCoinTakeCreate(sys->current_player_index, -GwPlayer[sys->current_player_index].coin);
                HuPrcSleep(30);
                func_800EC6A8_shared_board();
            } else if (GwPlayer[sys->current_player_index].coin == 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1202, (s32)numStr, 0, 0, 0, 0);
            } else {
                sprintf(numStr, "%d", GwSystem.bank_coins + 5);
                MBDlgWinInsertCreate(2, 0x1200, (s32)numStr, 0, 0, 0, 0);
                MBDlgWinClose();
                GwSystem.bank_coins += 5;
                MB3_BankCoinHide();
                MBCoinChangeCreate(sys->current_player_index, -5);
                MBCoinTakeCreate(sys->current_player_index, -5);
                HuPrcSleep(30);
                func_800EC6A8_shared_board();
            }
            func_800EC9DC_shared_board();
            MBDlgWinClose();
            MBDlgWinKill();
            func_800DB884_shared_board(sys->current_player_index);
            HuPrcSleep(10);
        } else {
            if (GwSystem.bank_coins != 0) {
                sprintf(numStr, "%d", GwSystem.bank_coins);
                MBDlgWinInsertCreate(2, 0x1203, (s32)numStr, 0, 0, 0, 0);
                func_800EC9DC_shared_board();
                MBDlgWinClose();
                MBCoinChangeCreate(sys->current_player_index, GwSystem.bank_coins);
                MBCoinTakeCreate(sys->current_player_index, GwSystem.bank_coins);
                GwSystem.bank_coins = 0;
                MB3_BankCoinHide();
                MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
                MBPlayerMotionSet(-1, 5, 0);
                func_8004ACE0_main(0x274, sys->current_player_index);
                HuPrcSleep(30);
                MBPlayerMotionSet(-1, -1, 2);
                func_800EC6A8_shared_board();
                func_800EC9DC_shared_board();
                MBDlgWinClose();
                MBDlgWinKill();
            } else {
                MBDlgWinExec(2, 0x1204);
            }
        }
    }

    HuAudFXPlay(0x115);
    MBMotionSet(model, -1, 4);
    func_8001C92C_main(model->omObj1->model[0], 1.2f);
    func_8001C6A8_main(
        model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
    while (func_800D9E80_shared_board(model) == 0) {
        HuPrcVSleep();
    }
    MBModelDispOff(effectModel);

    speed = 1.0f / sindf(50.0f);
    angle = 50.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 90.0f;
    for (; angle < scaleLimit; angle += scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    angle = 90.0f;
    scaleK = 0.2f;
    scaleBase = 0.8f;
    scaleStep = 11.25f;
    scaleLimit = 0.0f;
    for (; scaleLimit < angle; angle -= scaleStep) {
        model->scale.y = sindf(angle) * speed;
        wave = sindf(angle) * speed;
        model->scale.x = wave * scaleK + scaleBase;
        wave = sindf(angle) * speed;
        model->scale.z = wave * scaleK + scaleBase;
        HuPrcVSleep();
    }

    model->scale.y = 0;
    model->scale.x = 0;
    model->scale.z = 0;
    MBModelKill(model);
    MBModelKill(effectModel);
    MB3Ev_BankMasuEnd();
}

// Returns the menu position of item `itemId` in the current shop list, or -1.
s32 MB3_ShopItemIdxGet(s32 itemId) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb3_ShopMenuEnable[i] != 0) {
            if (mb3_ShopItemTbl[mb3_ShopMenuHost]
                              [mb3_ShopMenuList][i] == itemId) {
                return i;
            }
        }
    }
    return -1;
}

// Returns the number of items in the current shop list.
s32 MB3_ShopItemNumGet(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (mb3_ShopItemTbl[mb3_ShopMenuHost]
                          [mb3_ShopMenuList][i] == -1) {
            break;
        }
    }
    return i;
}

// Process that squashes and stretches the sprite in its user data.
void MB3_ShopSprBounce(void) {
    s32 sprite = (s32)HuPrcCurrentGet()->user_data;
    f32 angle;
    f32 scaleX;

    MBPlayerGet(GwSystem.current_player_index);
    MBPlayerVibrate(-1, 2);
    HuAudFXPlay(0x15A);
    for (angle = 0.0f; angle < 180.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 1.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.5f);
        HuPrcVSleep();
    }
    for (; angle < 360.0f; angle += 20.0f) {
        scaleX = sindf(angle) * 0.5f + 1.0f;
        HuSprScaleSet(sprite, 0, scaleX, 1.0f - sindf(angle) * 0.25f);
        HuPrcVSleep();
    }
    HuSprScaleSet(sprite, 0, 1.0f, 1.0f);
    omDelPrcObj(NULL);
}

// The shop: greets, lists items that depend on turn and rank, and sells one.
void MB3Ev_ShopMasu(void) {
    GW_SYSTEM *system = &GwSystem;
    SpaceData *spaceA;
    SpaceData *spaceB;
    Object *model;
    Object *playerObj;
    Unk3 *helpWin;
    void *data;
    Process *prc;
    u8 enabled[9];
    u8 itemFlags[6][4];
    Vec shopDir;
    s32 dlgWin;
    s16 shopIdx;
    s32 flag2;
    s32 id;
    s32 slot;
    s32 row;
    s32 row2;
    s32 sel;
    s32 choice;
    s32 count;
    s32 item;
    s8 *itemPtr;
    s8(*shopTable)[5][7];
    s8(*shopItems)[7];
    s32 timer;
    s32 randVal;
    s32 i;
    s32 j;
    s32 grp;
    s32 grp2;
    s16 spriteId;
    s32 spriteId2;
    s16 sprY;
    s16 masuId;
    s16 camMasu;
    GW_PLAYER *player;
    Object *effectModel;
    f32 angle;
    f32 speed;
    f32 scaleK;
    f32 scaleBase;
    f32 scaleStep;
    f32 scaleLimit;
    f32 wave;
    f32 scale;
    player = MBPlayerGet(-1);
    spaceA = NULL;
    spaceB = NULL;
    model = NULL;
    effectModel = NULL;
    MBPlayerMotionSet(-1, -1, 2);

    masuId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    switch (masuId) {
        case 0x6E:
            camMasu = 0x76;
            spaceA = MBMasuGet(0x76);
            spaceB = MBMasuGet(0x6E);
            mb3_ShopNo = 0;
            break;
        case 0x71:
            camMasu = 0x77;
            spaceA = MBMasuGet(0x77);
            spaceB = MBMasuGet(0x71);
            mb3_ShopNo = 1;
            break;
        default:
            camMasu = -1;
            break;
    }

    if (camMasu != -1) {
        func_800ED20C_shared_board(-1, 8, camMasu);
        HuPrcSleep(8);
    }
    func_800DBEC0_shared_board(system->current_player_index);

    switch (GwSystem.forceShopHost) {
        case 0:
            shopIdx = !MBRandCheck100(0x42);
            break;
        case 1:
            shopIdx = 0;
            break;
        default:
            shopIdx = 1;
            break;
    }

    dlgWin = 3;
    if (shopIdx != 0) {
        dlgWin = 5;
    }

    if (camMasu != -1) {
        flag2 = (shopIdx << 1) >> 1;
        id = (-shopIdx & 0x31) | 0x30;
        HuAudFXPlay(0x114);
        model = MBModelCreate(id, NULL);
        MBModelTempAllocFree(model);
        HuVecSubtract(&shopDir, &spaceB->coords, &spaceA->coords);
        MBVecNormalize(&shopDir);
        HuVecCopy3F(&model->rot, &shopDir);
        model->scale.y = 0.0f;
        MBMotionSet(model, -1, 1);
        func_800D9A40_shared_board(model);
        HuVecCopy3F(&model->coords, &spaceA->coords);

        if (flag2 != 0) {
            effectModel = MBModelCreate(0x39, mb3_ShopMotTbl2);
        } else {
            effectModel = MBModelCreate(0x1B, mb3_ShopMotTbl1);
        }
        MBModelTempAllocFree(effectModel);
        HuVecCopy3F(&effectModel->rot, &shopDir);
        HuVecCopy3F(&effectModel->coords, &spaceA->coords);
        effectModel->scale.y = effectModel->scale.x = effectModel->scale.z = 1.2f;
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 0.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        for (; 50.0f < angle; angle -= scaleStep) {
            scaleK = 0.2f;
            scaleBase = 0.8f;
            scaleStep = 11.25f;
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = model->scale.x = model->scale.z = 1.0f;
        func_800D9A40_shared_board(effectModel);
        MBMotionSet(model, -1, 0);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, 0, 0);

        if (shopIdx != 0) {
            HuAudFXPlay(0x2A0);
        } else {
            if (GwPlayer[system->current_player_index].coin < 5 || MBItemFindEmpty(system->current_player_index) == -1) {
                HuAudFXPlay(0x29A);
            } else if (system->current_turn != system->total_turns) {
                HuAudFXPlay(0x298);
            } else {
                HuAudFXPlay(0x29A);
            }
        }

        while (MBMotionCheck(effectModel) == 0) {
            HuPrcVSleep();
        }
        MBMotionSet(effectModel, -1, 2);
    }

    if (system->current_turn == system->total_turns) {
        MBDlgWinExec(dlgWin, mb3_ShopLastTurnMes[shopIdx]);
        goto end;
    }
    if (MBItemFindEmpty(system->current_player_index) == -1) {
        MBDlgWinExec(dlgWin, mb3_ShopBagFullMes[shopIdx]);
        goto end;
    }
    if (GwPlayer[system->current_player_index].coin < 5) {
        MBDlgWinExec(dlgWin, mb3_ShopNoCoinMes[shopIdx]);
        goto end;
    }

itemSelect:
    MBDlgWinCreate(dlgWin, mb3_ShopEnterMes[shopIdx]);
    choice = MB3_ComShopEnterChoice();
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 0:

        restart:
            i = BoardGetTurnTier(-1);
            row = mb3_ShopListNoTbl[shopIdx][i][BoardPlayerRankCalc(system->current_player_index)];
            count = 0;
            for (j = 0; j < 7; j++) {
                if (mb3_ShopItemTbl[shopIdx][row][j] == -1) {
                    continue;
                }
                if (mb3_ShopItemTbl[shopIdx][row][j] >= 6) {
                    break;
                }
                enabled[j] = 1;
                count++;
            }
            i = 0;
            for (; j < 7; j++, i++) {
                enabled[j] = 1;
                itemFlags[i][0] = 0;
                if (mb3_ShopItemTbl[shopIdx][row][j] == -1) {
                    continue;
                }
                if (D_80100F94_shared_board[mb3_ShopItemTbl[shopIdx][row][j]] >
                    GwPlayer[system->current_player_index].coin) {
                    enabled[j] = 0;
                    itemFlags[i][0] = 1;
                }
                itemFlags[i][1] = 0;
                count++;
            }
            for (; j < 9; j++) {
                enabled[j] = 1;
            }

            MBDlgWinInsertCreate(dlgWin, mb3_ShopListMes[row][slot = shopIdx], (s32)itemFlags[0],
                                 (s32)itemFlags[1], (s32)itemFlags[2], (s32)itemFlags[3], (s32)itemFlags[4]);
            func_800ECAA8_shared_board(0);
            mb3_ShopMenuHost = slot;
            mb3_ShopMenuList = row;
            mb3_ShopMenuEnable = enabled;
            sel = MB3_ComShopItemChoice(enabled);
            MBDlgWinClose();
            MBDlgWinKill();

            if (sel == count) {
                mbItemBtnF = 0;
                MBItemSelNoClear();
                MBItemDescExec(system->current_player_index);
                mbItemBtnF = 1;
                goto restart;
            }
            if (sel == count + 1 || sel == -1) {
                goto itemSelect;
            }

            playerObj = player->player_obj;
            i = shopIdx;
            shopTable = mb3_ShopItemTbl;
            shopItems = shopTable[i];
            itemPtr = (s8 *)(row * 7);
            itemPtr += (s32)shopItems;
            itemPtr += sel;
            MBCoinChangeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            MBCoinTakeCreate(system->current_player_index, -D_80100F94_shared_board[*itemPtr]);
            HuPrcSleep(30);

            if (*itemPtr == 0x13) {
                item = i + 0x13;
            } else {
                GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] =
                    mb3_ShopItemTbl[shopIdx][row][sel];
                item = mb3_ShopItemTbl[shopIdx][row][sel];
            }

            grp = HuSprGrpCreate(1, 5);
            i = 0;
            data = DataRead(D_8010197C_shared_board[item]);
            spriteId = func_80055810_main(data);
            DataClose(data);
            func_80055024_main(grp, 0, spriteId, 0);
            HuSprPriSet(grp, 0, 0xA);
            func_800550F4_main(grp, 0, 0);
            HuSprAttrSet(grp, 0, 0x180C);
            func_80054904_main(grp, 0, 0xA0, 0x5A);
            func_80055458_main(grp, 0, 0);
            MBVecForwardSet(&shopDir);
            func_800ED128_shared_board(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);
            HuAudFXPlay(0x19);
            for (; i < 10; i++) {
                func_80055458_main(grp, 0, i * 25);
                HuPrcVSleep();
            }
            func_80055458_main(grp, 0, 0x100);

            if (mb3_ShopItemTbl[shopIdx][row][sel] == 0x13) {
                while (MBItemFindEmpty(system->current_player_index) != -1) {
                    row2 = mb3_ShopRandomListNoTbl[shopIdx][BoardGetTurnTier(-1)]
                                         [BoardPlayerRankCalc(system->current_player_index)];
                    randVal = MBRand(100.0f);
                    for (i = 0; i < 10; i++) {
                        if (randVal < mb3_ShopRandomPctTbl[shopIdx][row2][i]) {
                            break;
                        }
                    }
                    item = mb3_ShopRandomItemTbl[shopIdx][i];

                    if (camMasu != -1) {
                        helpWin = func_800E210C_shared_board(0x15, 0xA0, 1);
                    } else {
                        playerObj->flags |= 0x10;
                        helpWin = func_800E210C_shared_board(0x15, 0xA0, 0);
                    }
                    timer = 30;

                    if ((*(u16 *)((u8 *)D_800C9520_main + (GwPlayer[system->current_player_index].pad << 1)) & 0x8000) == 0) {
                        row = (s32)D_800C9520_main;
                        while (1) {
                            if (MBPlayerComCheck(-1) != 0) {
                                timer--;
                                if (timer == -1) {
                                    break;
                                }
                            }
                            HuPrcVSleep();
                            if (((u16 *)row)[GwPlayer[system->current_player_index].pad] & 0x8000) {
                                break;
                            }
                        }
                    }
                    MBHelpWinKill(helpWin);

                    MBPlayerMotionSet(system->current_player_index, 2, 0);
                    func_800EE688_shared_board(playerObj, 2.0f, -0.3f);
                    HuPrcSleep(5);
                    prc = omAddPrcObj(MB3_ShopSprBounce, 0x4002, 0, 0);
                    prc->user_data = (void *)grp;
                    func_800EE6C0_shared_board(playerObj);
                    MBPlayerMotionSet(-1, -1, 2);

                    grp2 = HuSprGrpCreate(1, 5);
                    i = 0;
                    data = DataRead(D_8010197C_shared_board[item]);
                    spriteId2 = func_80055810_main(data);
                    DataClose(data);
                    func_80055024_main(grp2, 0, spriteId2, 0);
                    HuSprPriSet(grp2, 0, 0xB);
                    func_800550F4_main(grp2, 0, 0);
                    HuSprAttrSet(grp2, 0, 0x1000);
                    func_80054904_main(grp2, 0, 0xA0, 0x5A);
                    func_80055458_main(grp2, 0, 0);
                    MBVecForwardSet(&shopDir);
                    func_800ED128_shared_board(&player->player_obj->rot, &shopDir, &player->player_obj->rot, 0xA);

                    sprY = 0x5A;
                    scale = 0.0f;
                    do {
                        func_80054904_main(grp2, 0, 0xA0, sprY);
                        func_80055458_main(grp2, 0, i * 25);
                        HuSprScaleSet(grp2, 0, scale, scale);
                        i++;
                        HuPrcVSleep();
                        sprY -= 3;
                        scale += 0.1f;
                    } while (i < 10);
                    HuSprScaleSet(grp2, 0, 1.0f, 1.0f);
                    func_80055458_main(grp2, 0, 0x100);
                    HuPrcSleep(10);
                    GwPlayer[system->current_player_index].itemNo[MBItemFindEmpty(system->current_player_index)] = item;
                    HuSprGrpKill(grp2);
                    HuSprKill(spriteId2);
                }
                if (camMasu == -1) {
                    playerObj->flags &= ~0x10;
                }
            }

            HuPrcSleep(5);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            func_8004ACE0_main(0x274, system->current_player_index);
            HuPrcSleep(20);
            HuPrcVSleep();
            func_800F2388_shared_board(-1, -1, 0, 5, 2);
            HuPrcSleep(10);
            HuSprGrpKill(grp);
            HuSprKill(spriteId);
            break;
        case 1:
            MBDlgWinExec(dlgWin, mb3_ShopLeaveMes[shopIdx]);
            break;
        case 2:
            if (camMasu == -1) {
                MB3_MapScrollCancel();
                D_800CB99C_main = 1;
                func_80049FB8_main();
            } else {
                MB3_MapScroll();
            }
            goto itemSelect;
    }

end:
    if (camMasu != -1) {
        HuAudFXPlay(0x115);
        MBMotionSet(model, -1, 4);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        func_8001C6A8_main(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (func_800D9E80_shared_board(model) == 0) {
            HuPrcVSleep();
        }
        MBModelDispOff(effectModel);

        speed = 1.0f / sindf(50.0f);
        angle = 50.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 90.0f;
        for (; angle < scaleLimit; angle += scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        angle = 90.0f;
        scaleK = 0.2f;
        scaleBase = 0.8f;
        scaleStep = 11.25f;
        scaleLimit = 0.0f;
        for (; scaleLimit < angle; angle -= scaleStep) {
            model->scale.y = sindf(angle) * speed;
            wave = sindf(angle) * speed;
            model->scale.x = wave * scaleK + scaleBase;
            wave = sindf(angle) * speed;
            model->scale.z = wave * scaleK + scaleBase;
            HuPrcVSleep();
        }

        model->scale.y = 0;
        model->scale.x = 0;
        model->scale.z = 0;
        MBModelKill(model);
        MBModelKill(effectModel);
    }
    func_800DB884_shared_board(system->current_player_index);
    HuPrcSleep(10);
}

// Fades a model in.
void MB3_TeresaFadeIn(Object *model) {
    s32 i;

    MBModelDispOn(model);

    for (i = 0; i < 256; i += 12, HuPrcVSleep()) {
        func_8001F9E4_main(model->omObj1->model[0], i);
        func_8001F9E4_main(model->omObj2->model[0], i);
    }
    func_8001F9E4_main(model->omObj1->model[0], 0xFF);
    func_8001F9E4_main(model->omObj2->model[0], 0xFF);
}

// Fades a model out and hides it.
void MB3_TeresaFadeOut(Object *model) {
    s32 i;

    for (i = 255; i >= 0; i -= 12, HuPrcVSleep()) {
        func_8001F9E4_main(model->omObj1->model[0], i);
        func_8001F9E4_main(model->omObj2->model[0], i);
    }

    func_8001F9E4_main(model->omObj1->model[0], 0);
    func_8001F9E4_main(model->omObj2->model[0], 0);
    MBModelDispOff(model);
}

// Boo takes a star from the player, unless a Boo Repellent stops it. Returns 1 if taken.
s32 MB3Ev_TeresaStarSteal(s32 playerIndex) {
    s32 blockedF = 0;
    s16 grp;
    void *data;
    s16 spriteId;
    s32 i;
    s32 duration;
    Process *process;

    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    func_800550F4_main(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, mb3_TeresaSprPos[playerIndex].x,
                       mb3_TeresaSprPos[playerIndex].y);
    func_80055458_main(grp, 0, 0);
    HuAudFXPlay(0x134);

    for (i = 0; i < 0x11; i++) {
        func_80054904_main(grp, 0,
                           (i * mb3_TeresaSprDir[playerIndex].x) +
                               mb3_TeresaSprPos[playerIndex].x,
                           (i * mb3_TeresaSprDir[playerIndex].y) +
                               mb3_TeresaSprPos[playerIndex].y);
        func_80055458_main(grp, 0, i << 4);
        HuPrcVSleep();
    }
    func_80055458_main(grp, 0, 0xFF);

    if (MBItemFind(playerIndex, 0xC) != -1) {
        blockedF = 1;
        process = omAddPrcObj(MB3_BooRepellentUse, 0x4002, 0, 0);
        process->user_data = (void *)playerIndex;
    }

    if (!blockedF) {
        GwPlayer[playerIndex].star--;
    }
    MBPlayerVibrate(playerIndex, 5);
    HuAudFXPlay(0x257);

    duration = blockedF ? 0x78 : 0x1E;
    for (i = 0; i < duration; i++) {
        func_80054904_main(grp, 0,
                           (mb3_TeresaSprDir[playerIndex].x * 16.0f) +
                               mb3_TeresaSprPos[playerIndex].x,
                           (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                               mb3_TeresaSprPos[playerIndex].y +
                               (sindf(i * 90) * 4.0f));
        HuPrcVSleep();
    }

    for (i = 0x10; i >= 0; i--) {
        func_80054904_main(grp, 0,
                           (i * mb3_TeresaSprDir[playerIndex].x) +
                               mb3_TeresaSprPos[playerIndex].x,
                           (i * mb3_TeresaSprDir[playerIndex].y) +
                               mb3_TeresaSprPos[playerIndex].y);
        func_80055458_main(grp, 0, i << 4);
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    return !blockedF;
}

// Process that waits for the message to be closed.
void MB3_TeresaMesWait(void) {
    func_800EC3E4_shared_board();
    omDelPrcObj(NULL);
}

// The coin tug of war: the victim taps A to save coins. Returns the coins lost, -1 for all, or -2 if blocked.
s32 MB3Ev_TeresaSteal(s32 playerIndex) {
    s32 blockedF;
    s16 grp;
    void *data;
    s16 spriteId;
    s16 playerGrp;
    s16 playerSpriteId;
    s32 i;
    s32 state;
    s32 ret;
    s16 delay;
    s32 angle;
    s32 presses;
    void *vib;
    Process *process;

    blockedF = 0;
    grp = HuSprGrpCreate(1, 5);
    data = DataRead(0x13020E);
    spriteId = func_80055810_main(data);
    DataClose(data);
    func_80055024_main(grp, 0, spriteId, 0);
    HuSprPriSet(grp, 0, 0xA);
    func_800550F4_main(grp, 0, 0);
    HuSprAttrSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, mb3_TeresaSprPos[playerIndex].x,
                       mb3_TeresaSprPos[playerIndex].y);
    func_80055458_main(grp, 0, 0);

    {
        playerGrp = HuSprGrpCreate(1, 5);
        ret = 0;
        data = DataRead(D_80101040_shared_board[GwPlayer[playerIndex].chr]);
        playerSpriteId = func_80055810_main(data);
        DataClose(data);
        func_80055024_main(playerGrp, 0, playerSpriteId, 0);
        HuSprPriSet(playerGrp, 0, 0xA);
        func_800550F4_main(playerGrp, 0, 1);
        if (playerIndex & 1) {
            HuSprAttrSet(playerGrp, 0, 0x1001);
        } else {
            HuSprAttrSet(playerGrp, 0, 0x1000);
        }
        if (MBItemFind(playerIndex, 0xC) != -1) {
            HuSprAttrSet(playerGrp, 0, 0x8000);
        }
        func_80054904_main(playerGrp, 0,
                           mb3_TeresaSprPos[playerIndex].x -
                               (mb3_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                           mb3_TeresaSprPos[playerIndex].y +
                               (mb3_TeresaSprDir[playerIndex].y * 16.0f));
        func_80055458_main(playerGrp, 0, 0);
        HuAudFXPlay(0x133);

        for (i = 0; i < 0x11; i++) {
            func_80054904_main(grp, 0,
                               (i * mb3_TeresaSprDir[playerIndex].x) +
                                   mb3_TeresaSprPos[playerIndex].x,
                               (i * mb3_TeresaSprDir[playerIndex].y) +
                                   mb3_TeresaSprPos[playerIndex].y);
            func_80055458_main(grp, 0, i << 4);
            func_80055458_main(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
        func_80055458_main(grp, 0, 0xFF);
        func_80055458_main(playerGrp, 0, 0xFF);

        MBWinInsertOpen(MBItemFind(playerIndex, 0xC) == -1 ? 0x620E : 0x620F,
                        (char *)mbCharNameMesTbl[GwPlayer[playerIndex].chr], 0, 0, 0, 0);
        MBPlayerVibrate(playerIndex, 2);
        func_800EC3C0_shared_board(playerIndex);
        if (MBItemFind(playerIndex, 0xC) != -1) {
            omAddPrcObj(MB3_TeresaMesWait, 0x1000, 0, 0);
            HuPrcSleep(0x14);
        }

        presses = 0;
        state = 0;
        if (MBItemFind(playerIndex, 0xC) != -1) {
            presses = 1;
            blockedF = 1;
            process = omAddPrcObj(MB3_BooRepellentUse, 0x4002, 0, 0);
            process->user_data = (void *)playerIndex;
        }
        HuAudFXPlay(0x133);
        vib = MBPlayerVibrateObjCreate(playerIndex, 3, 5);
        delay = MBRand(10.0f) + 1;
        i = 0;
        angle = 0;

        for (; i < 0x78; i++, delay--) {
            if (delay == 0) {
                HuAudFXPlay(0x257);
                delay = MBRand(15.0f) + 0x1E;
            }
            state -= !(state < 2);
            if (state == 0) {
                func_80054904_main(
                    grp, 0,
                    (mb3_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].x,
                    (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].y + (sindf(i * 90) * 2.0f));
            } else if (state == 9) {
                func_80054904_main(
                    grp, 0,
                    (mb3_TeresaSprDir[playerIndex].x * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].x + (sindf(angle * 90) * 2.0f),
                    (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].y);
                func_80054904_main(
                    playerGrp, 0,
                    mb3_TeresaSprPos[playerIndex].x - 8.0f +
                        (sindf(angle * 90) * 2.0f),
                    (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].y);
                angle++;
            }

            if (GwPlayer[playerIndex].stat & 1) {
                if (state == 0) {
                    goto tryInput;
                } else {
                    if (GwPlayer[playerIndex].cpu_difficulty == 0) {
                        if ((6 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 1) {
                        if ((7 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if (GwPlayer[playerIndex].cpu_difficulty == 2) {
                        if ((8 - MBRand(3.0f)) >= state) {
                            goto tryInput;
                        }
                    } else if ((9 - MBRand(2.0f)) >= state) {
                        goto tryInput;
                    }
                }
            } else if (D_800C9520_main[GwPlayer[playerIndex].pad] & 0x8000) {
            tryInput:
                if (!blockedF) {
                    presses++;
                    state = 10;
                    if (!ret) {
                        func_80055140_main(playerGrp, 0, 1, 0);
                        func_800550F4_main(playerGrp, 0, 1);
                        ret = 1;
                        func_80054904_main(
                            playerGrp, 0, mb3_TeresaSprPos[playerIndex].x - 8.0f,
                            (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                                mb3_TeresaSprPos[playerIndex].y);
                    }
                }
            }
            if ((state == 0) && (ret == 1)) {
                func_80055140_main(playerGrp, 0, 0, 0);
                func_800550F4_main(playerGrp, 0, 1);
                ret = 0;
                func_80054904_main(
                    playerGrp, 0,
                    mb3_TeresaSprPos[playerIndex].x -
                        (mb3_TeresaSprDir[playerIndex].x * 16.0f) - 8.0f,
                    (mb3_TeresaSprDir[playerIndex].y * 16.0f) +
                        mb3_TeresaSprPos[playerIndex].y);
            }
            HuPrcVSleep();
        }
    }

    MBPlayerVibrateObjKill(vib);
    if (!blockedF) {
        omAddPrcObj(MB3_TeresaMesWait, 0x1000, 0, 0);
    }

    if (presses == 0) {
        for (i = 0x10; i >= 0; i -= 2) {
            func_80054904_main(grp, 0,
                               (i * mb3_TeresaSprDir[playerIndex].x) +
                                   mb3_TeresaSprPos[playerIndex].x,
                               (i * mb3_TeresaSprDir[playerIndex].y) +
                                   mb3_TeresaSprPos[playerIndex].y);
            func_80055458_main(grp, 0, i << 4);
            func_80055458_main(playerGrp, 0, i << 4);
            HuPrcVSleep();
        }
    } else {
        for (i = 0x10; i >= -0x10; i -= 2) {
            func_80054904_main(grp, 0,
                               (i * mb3_TeresaSprDir[playerIndex].x) +
                                   mb3_TeresaSprPos[playerIndex].x,
                               (i * mb3_TeresaSprDir[playerIndex].y) +
                                   mb3_TeresaSprPos[playerIndex].y);
            func_80054904_main(playerGrp, 0,
                               ((i - 0x10) * mb3_TeresaSprDir[playerIndex].x) +
                                   mb3_TeresaSprPos[playerIndex].x - 8.0f,
                               (i * mb3_TeresaSprDir[playerIndex].y) +
                                   mb3_TeresaSprPos[playerIndex].y);
            if (blockedF) {
                i -= 2;
            }
            HuPrcVSleep();
        }
        func_80055140_main(playerGrp, 0, 0, 0);
        func_800550F4_main(playerGrp, 0, 1);
        for (i = 0x10; i >= 0; i -= 2) {
            func_80055458_main(grp, 0, i << 4);
            HuPrcVSleep();
        }
    }

    HuSprGrpKill(grp);
    HuSprKill(spriteId);
    HuSprGrpKill(playerGrp);
    HuSprKill(playerSpriteId);

    ret = -2;
    if (!blockedF) {
        for (i = 0; i < ARRAY_COUNTU(mb3_TeresaCoinTurnTbl); i++) {
            if ((GwSystem.current_turn >= mb3_TeresaCoinTurnTbl[i][0]) &&
                (GwSystem.current_turn <= mb3_TeresaCoinTurnTbl[i][1])) {
                break;
            }
        }
        ret = mb3_TeresaCoinTurnTbl[i][2];
        for (i = 0; i < ARRAY_COUNTU(mb3_TeresaCoinSaveTbl); i++) {
            if ((presses >= mb3_TeresaCoinSaveTbl[i][0]) &&
                (presses <= mb3_TeresaCoinSaveTbl[i][1])) {
                break;
            }
        }
        ret -= mb3_TeresaCoinSaveTbl[i][2];
        if (ret >= GwPlayer[playerIndex].coin) {
            ret = -1;
        }
    }
    return ret;
}

// Process for one spinning coin rising into the object in its user data.
void MB3Ev_TeresaCoin(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb3_TeresaCoinBaseMdl);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_8008A2A0_main(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one coin effect.
void MB3Ev_TeresaCoinCreate(void *target) {
    Process *process = omAddPrcObj(MB3Ev_TeresaCoin, 0x1000, 0, 0);

    process->user_data = target;
}

// The Boo event: choose coins (5) or a star (50) and whom to steal from.
void MB3Ev_Teresa(void) {
    char inserts[4][16];
    u8 choices[8];
    Vec direction;
    s32 rankedPlayers[3];
    Object *model = NULL;
    SpaceData *space;
    Vec *spaceCoords;
    GW_PLAYER *player;
    GW_SYSTEM *sys;
    Process *process;
    void *coinEffect;
    s32 resultAmount;
    s32 selectedByCpu;
    s16 target;
    s32 menuResult;
    s32 playerChoice;
    s32 rank;
    s32 count;
    s32 i;
    s32 j;
    s32 amountDifference;
    s16 spaceId;
    f32 angle;
    f32 scale;
    f32 rate;
    f32 teresaHeight;
    Object *teresaMdl;
    s32 linkedF;
    s32 estimatedAmount;
    s16 camMasu;
    s16 menu;
    s32 cameraSet;

    resultAmount = 0;
    estimatedAmount = resultAmount;
    MBMasuCurGet();
    sys = &GwSystem;
    player = MBPlayerGet(-1);
    cameraSet = func_800DBEC0_shared_board(sys->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    menu = 0;
    spaceId = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    if (spaceId != 0x8E) {
        linkedF = -1;
        camMasu = -1;
        teresaMdl = MBModelLinkCreate(mb3_TeresaGuideBaseMdl);
        MBModelDispOff(teresaMdl);
        teresaHeight = 30.0f;
        teresaMdl->velocity.x = teresaHeight;
        space = MBMasuGet(spaceId);
        HuVecCopyXYZ(&teresaMdl->coords, space->coords.x, space->coords.y + 10.0f, space->coords.z);
    } else {
        linkedF = 0;
        camMasu = 0x6C;
        space = MBMasuGet(0x6C);
        teresaMdl = mb3_TeresaGuideMdl[0];
        HuAudFXPlay(0x125);
        model = MBModelCreate(0x33, NULL);
        if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
            func_8001ED54_main(model->omObj1->model[0]);
        }
        func_8001C448_main(model->omObj1->model[0]);
        MBModelTempAllocFree(model);
        spaceCoords = &space->coords;
        HuVecSubtract(&direction, &MBMasuGet(spaceId)->coords, spaceCoords);
        MBVecNormalize(&direction);
        HuVecCopy3F(&model->rot, &direction);
        model->scale.y = 0.0f;
        HuVecCopy3F(&model->coords, spaceCoords);
        MBMotionSet(model, -1, 1);
        MBModelDispOn(model);
        scale = 1.0f / sindf(50.0f);
        for (angle = 0.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (; angle > 50.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.99f + 0.01f;
            model->scale.z = sindf(angle) * scale * 0.99f + 0.01f;
            if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 1.0f;
        model->scale.x = 1.0f;
        model->scale.z = 1.0f;
        if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
            model->scale.x = -1.0f;
        }
        MBMotionSet(model, -1, 0);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        while (MBMotionCheck(model) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x257);
    MB3_TeresaFadeIn(teresaMdl);
    space = MBMasuGet(spaceId);
    spaceId = camMasu;
    if (spaceId != -1) {
        func_800D9F5C_name_81(teresaMdl, &space->coords, 5);
        func_800ED20C_shared_board(-1, 5, spaceId);
        HuPrcSleep(5);
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.6f));
        HuPrcChildWait();
    }

    if (GwPlayer[sys->current_player_index].coin < 5) {
        MBDlgWinExec(7, 0x6201);
        goto finishMenu;
    }

restartMenu:
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index &&
            (GwPlayer[i].coin != 0 || GwPlayer[i].star != 0)) {
            break;
        }
    }
    if (i >= 4) {
        MBDlgWinExec(7, 0x6202);
        goto finishMenu;
    }
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].coin != 0) {
            break;
        }
    }
    if (i == 4) {
        inserts[0][0] = 1;
        choices[0] = 0;
    } else {
        inserts[0][0] = 8;
        choices[0] = 1;
    }
    inserts[0][1] = 0;
    for (i = 0; i < 4; i++) {
        if (i != sys->current_player_index && GwPlayer[i].star != 0) {
            break;
        }
    }
    if (i == 4) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].coin < 50) {
        goto starChoiceUnavailable;
    }
    if (GwPlayer[sys->current_player_index].star < 99) {
        goto starChoiceAvailable;
    }

starChoiceUnavailable: {
    inserts[1][0] = 1;
    choices[1] = 0;
    goto starChoiceDone;
}

starChoiceAvailable: {
    inserts[1][0] = 8;
    choices[1] = 1;
}

starChoiceDone:
    inserts[1][1] = 0;
    choices[3] = 1;
    choices[2] = 1;
    MBDlgWinInsertCreate(7, 0x6200, (s32)inserts[0], (s32)inserts[1], 0, 0, 0);
    menuResult = MB3_ComTeresaTypeChoice(choices);
    menu = menuResult;
    MBDlgWinClose();
    MBDlgWinKill();
    switch ((s16)menuResult) {
        case 0:
        case 1:
            goto selectPlayer;
        case 2:
            goto menuResultTwo;
        case 3:
            goto menuResultThree;
        default:
            goto finishMenu;
    }

selectPlayer:
    i = 0;
    j = 0;
    while (i < 4) {
        if (i == sys->current_player_index) {
            choices[j] = 0;
            inserts[j][0] = 1;
        } else if (menu == 0) {
            if (GwPlayer[i].coin == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        } else {
            if (GwPlayer[i].star == 0) {
                choices[j] = 0;
                inserts[j][0] = 1;
            } else {
                choices[j] = 1;
                inserts[j][0] = 8;
            }
        }
        func_800E2260_shared_board(i, &inserts[j][1]);
        i++;
        j++;
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(7, 0x5C02, (s32)inserts[0], (s32)inserts[1], (s32)inserts[2], (s32)inserts[3], 0);
    playerChoice = MB3_ComTeresaPlayerChoice(choices);
    target = playerChoice;
    MBDlgWinClose();
    selectedByCpu = 0;
    MBDlgWinKill();
    switch ((s16)playerChoice) {
        case -1:
            goto restartMenu;
        case 4:
            goto selectCpuPlayer;
        case 5:
            if (linkedF == -1) {
                MB3_MapScrollCancel();
                D_800CB99C_main = 1;
                func_80049FB8_main();
            } else {
                MB3_MapScroll();
            }
            goto selectPlayer;
        default:
            goto playerSelected;
    }

selectCpuPlayer: {
    i = 0;
    count = 0;
    while (i < 4) {
        for (j = 0; j < 4; j++) {
            if (i == BoardPlayerRankCalc(j) && sys->current_player_index != j) {
                rankedPlayers[count++] = j;
            }
        }
        i++;
    }
    rank = MBRand(100.0f);
    for (i = 0; i < 3; i++) {
        if (rank < mb3_TeresaComRankPct[i]) {
            break;
        }
    }
    if (menu != 0) {
        while (GwPlayer[rankedPlayers[i]].star == 0 || rankedPlayers[i] == sys->current_player_index) {
            i--;
        }
    } else {
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
        i = 2;
        while (i >= 0 &&
               (GwPlayer[rankedPlayers[i]].coin == 0 || rankedPlayers[i] == sys->current_player_index)) {
            i--;
        }
    }
    target = rankedPlayers[i];
    selectedByCpu = 1;
}

playerSelected:
    if (menu == 0) {
        MBCoinChangeCreate(sys->current_player_index, -5);
        MBCoinTakeCreate(sys->current_player_index, -5);
    } else {
        MBCoinChangeCreate(sys->current_player_index, -50);
        MBCoinTakeCreate(sys->current_player_index, -50);
    }
    HuPrcSleep(30);
    if (menu == 1) {
        if (selectedByCpu != 0) {
            MBDlgWinExec(7, 0x6206);
        }
    } else {
        for (i = 0; (u32)i < 6; i++) {
            if (GwSystem.current_turn >= mb3_TeresaCoinTurnTbl[i][0] &&
                GwSystem.current_turn <= mb3_TeresaCoinTurnTbl[i][1]) {
                break;
            }
        }
        estimatedAmount = mb3_TeresaCoinTurnTbl[i][2];
        if (selectedByCpu == 0) {
            MBDlgWinExec(7, MBRand(6.0f) + 0x6207);
        } else {
            MBDlgWinExec(7, 0x620D);
        }
    }
    MB3_TeresaFadeOut(teresaMdl);
    if (menu == 0) {
        resultAmount = MB3Ev_TeresaSteal(target);
        MB3_TeresaFadeIn(teresaMdl);
        if (resultAmount != -2) {
            if (resultAmount == -1) {
                resultAmount = GwPlayer[target].coin;
                sprintf(inserts[0], "%d", resultAmount);
                MBDlgWinInsertCreate(7, 0x6214, (s32)inserts[0], 0, 0, 0, 0);
            } else {
                sprintf(inserts[0], "%d", resultAmount);
                amountDifference = estimatedAmount - resultAmount;
                for (i = 0; i < 4; i++) {
                    if (amountDifference >= mb3_TeresaResultTbl[i]) {
                        break;
                    }
                }
                MBDlgWinInsertCreate(7, i + 0x6210, (s32)inserts[0], 0, 0, 0, 0);
            }
            MBDlgWinClose();
            MBDlgWinKill();
        }
        if (resultAmount != -2) {
            mbItemBtnF = 0;
            rate = (f32)resultAmount / 90.0f;
            angle = 0.0f;
            mb3_TeresaCoinBaseMdl = MBModelCreate(0x19, NULL);
            MBModelTempAllocFree(mb3_TeresaCoinBaseMdl);
            MBModelDispOff(mb3_TeresaCoinBaseMdl);
            coinEffect = MBPlayerVibrateObjCreate(target, 3, 5);
            while (resultAmount != 0) {
                angle += rate;
                if (angle >= 1.0f) {
                    angle -= 1.0f;
                    MB3Ev_TeresaCoinCreate((s32)teresaMdl);
                    MBCoinTakeCreate(sys->current_player_index, 1);
                    MBCoinTakeCreateSound(target, -1, 0);
                    resultAmount--;
                }
                HuPrcVSleep();
            }
            MBPlayerVibrateObjKill(coinEffect);
            HuPrcSleep(20);
            MBModelKill(mb3_TeresaCoinBaseMdl);
            MBVecForwardSet(&MBPlayerGet(-1)->player_obj->rot);
            MBPlayerMotionSet(-1, 5, 0);
            HuPrcSleep(5);
            func_8004ACE0_main(0x274, sys->current_player_index);
            HuPrcSleep(45);
            mbItemBtnF = 1;
            goto outcomeDone;
        }
    } else {
        i = MB3Ev_TeresaStarSteal(target);
        MB3_TeresaFadeIn(teresaMdl);
        if (i != 0) {
            MBDlgWinExec(7, 0x6205);
            mb3ev_StarStolenF = 1;
            MB3Ev_StarGetExec(teresaMdl);
            mb3ev_StarStolenF = 0;
            goto outcomeDone;
        } else {
            resultAmount = -2;
        }
    }

outcomeDone:
    if (linkedF == -1) {
        HuPrcSleep(20);
        MBPlayerMotionSet(-1, -1, 2);
    }
    if (resultAmount == -2) {
        HuPrcSleep(30);
        MBDlgWinExec(7, 0x6215);
    }
    goto finishMenu;

menuResultTwo:
    MB3_TeresaFadeOut(teresaMdl);
    MBDlgWinExec(7, 0x6203);
    goto finishMenu;

menuResultThree:
    if (linkedF == -1) {
        MB3_MapScrollCancel();
        D_800CB99C_main = 1;
        func_80049FB8_main();
    } else {
        MB3_MapScroll();
    }
    goto restartMenu;

finishMenu:
    if (menu != 2) {
        MB3_TeresaFadeOut(teresaMdl);
    }
    MBVecForwardSet(&teresaMdl->rot);
    if (linkedF == -1) {
        MBModelKill(teresaMdl);
    }
    if (camMasu != -1) {
        HuAudFXPlay(0x126);
        MBMotionSet(model, -1, 4);
        func_8001C92C_main(model->omObj1->model[0], 1.2f);
        func_8001C6A8_main(
            model->omObj1->model[0], D_800CCF58_main[HmfModelData[model->omObj1->model[0]].unk02].unk02);
        while (func_800D9E80_shared_board(model) == 0) {
            HuPrcVSleep();
        }
        scale = 1.0f / sindf(50.0f);
        for (angle = 50.0f; angle < 90.0f; angle += 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        for (angle = 90.0f; angle > 0.0f; angle -= 11.25f) {
            model->scale.y = sindf(angle) * scale;
            model->scale.x = sindf(angle) * scale * 0.2f + 0.8f;
            model->scale.z = sindf(angle) * scale * 0.2f + 0.8f;
            if (mb3_TeresaMirrorF[sys->current_board_index] != 0) {
                model->scale.x = -model->scale.x;
            }
            HuPrcVSleep();
        }
        model->scale.y = 0.0f;
        model->scale.x = 0.0f;
        model->scale.z = 0.0f;
        MBModelKill(model);
    }
    if (cameraSet != 0) {
        func_800DB884_shared_board(sys->current_player_index);
    }
    if (linkedF != -1) {
        process = HuPrcCurrentGet();
        HuPrcChildLink(process, MBCameraZoomMotStart(1.3f));
        HuPrcChildWait();
    }
    MB3Ev_TeresaEnd();
}

// Event: closes the first gate.
void MB3_GateClose0(void) {
    MB3_GateClose(0);
}

// Event: closes the second gate.
void MB3_GateClose1(void) {
    MB3_GateClose(1);
}

// Creates a sparkle that drifts by `vel`, grows by `grow` and fades by `fade` each frame.
omObjData *MB3_SparkleCreate(Vec *pos, f32 grow, f32 fade, s16 killF, Vec *vel, s32 type) {
    Object *model;
    SparkleWork *work;
    omObjData *obj;

    obj = omAddObj(0x1F4, 0, 0, -1, MB3_SparkleUpdate);
    work = obj->data = HuMemAllocTag(sizeof(SparkleWork), 0x7918);
    work->alpha = 255.0f;
    work->grow = grow;
    work->fade = fade;

    HuVecCopy3F(&work->vel, vel);
    if (type != 0) {
        model = MBModelFileCreate(0x1301F8, 0, 1.0f, 0.0f, 0);
    } else {
        model = MBModelFileCreate(0x1301F7, 0, 1.0f, 0.0f, 0);
    }

    Hu3DModelScaleSet(model->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    model->coords.x = pos->x;
    model->coords.y = pos->y;
    model->coords.z = pos->z;
    func_8001FA68_main(model->omObj1->model[0]);
    func_8001F9E4_main(model->omObj1->model[0], 0xFF);
    work->model = model;
    work->killF = killF;
    return obj;
}

// Moves, grows and fades one sparkle.
void MB3_SparkleUpdate(omObjData *obj) {
    SparkleWork *data = obj->data;
    Object *model = data->model;
    f32 scale;
    f32 alpha;

    HuVecAdd(&model->coords, &model->coords, &data->vel);
    scale = model->scale.z + data->grow;
    model->scale.z = scale;
    model->scale.y = scale;
    model->scale.x = scale;
    alpha = data->alpha - data->fade;
    data->alpha = alpha;
    if (alpha < 0.0f) {
        data->alpha = 0.0f;
        if (data->killF != 0) {
            MBModelKill(data->model);
            omDelObj(obj);
            return;
        }
        omSetStatBit(obj, 8);
    }
    func_8001F9E4_main(model->omObj1->model[0], (u8)data->alpha);
}

// Magic lamp: carries the player to the star space. Never returns.
void MB3Ev_ItemMajinLamp(void) {
    Vec pos;
    s8 link;
    s8 index;
    GW_PLAYER *player;
    Object *lamp;
    UnkVibrateProcess *vib;
    s32 angle;
    s32 i;
    GW_SYSTEM *system = &GwSystem;

    player = MBPlayerGet(CUR_PLAYER);
    MB3_ItemUseIn();
    lamp = MBModelCreate(0x24, NULL);
    Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
    for (lamp->coords.y = 100.0f; lamp->coords.y > 30.0f;) {
        lamp->coords.y -= 1.0f;
        HuPrcVSleep();
    }

    HuAudFXPlay(0x127);
    func_8004A7C4_main(0xB4);
    vib = MBPlayerVibrateObjCreate(CUR_PLAYER, 4, 5);

    angle = 0xB4;
    i = 0;
    while (angle < 0x438) {
        VecTbl8 particleDir = mb3_SparkleDirTbl;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB3_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir.v[(i / 2) & 7], 0);
        }
        angle += 0x14;
        HuPrcVSleep();
        i++;
    }

    MBPlayerVibrateObjKill(vib);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    func_800EB24C_shared_board(
        mb3ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]], &link, &index);
    player->clink = link;
    player->cidx = index;
    player->nlink = link;
    player->nidx = index + 1;
    player->blink = link;
    player->bidx = index - 1;
    player->rev &= ~FLAG_REV;
    func_800FC9E0_shared_board();
    HuAudFXPlay(0x128);
    func_8004A0E0_main();

    while (1) {
        VecTbl8 particleDir2 = mb3_SparkleDirTbl;

        lamp->coords.y = (2.0f * sindf(angle)) + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, lamp->coords.x, lamp->coords.y, lamp->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB3_SparkleCreate(&pos, 0.1f, 2.0f, 1, &particleDir2.v[(i / 2) & 7], 0);
        }
        i++;
        HuPrcVSleep();
        angle += 0x14;
        if (angle == 0x500) {
            func_80003A70_main(0);
        }
    }
}

// Runs the star space event after the magic lamp.
void MB3Ev_ItemMajinLampStar(void) {
    s16 ret;

    D_800A12D0_main = 1;
    MBMasuEventCall(mb3ev_StarMasu[GwSystem.star_spawn_indices[GwSystem.current_star_spawn]], 1);
    D_800A12D0_main = 0;
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(-1);
    }
}

// Warp Block: swaps places with a random player and runs the new space's event.
void MB3Ev_ItemWarpBlock(void) {
    s32 currentPlayerIndex;
    GW_PLAYER *player;
    s16 playerIndex;
    s16 spaceIndex;
    s16 fxId;
    s16 ret;

    currentPlayerIndex = GwSystem.current_player_index;
    player = MBPlayerGet(CUR_PLAYER);
    MB3_ItemUseIn();
    func_800DCA64_shared_board(currentPlayerIndex);
    MBPlayerVibrate(CUR_PLAYER, 3);
    GWBoardFlagSet(0x11);
    func_800DC128_shared_board(currentPlayerIndex);
    playerIndex = func_800EF0D8_shared_board(1);
    func_8004A0E0_main();
    func_800FC8A4_shared_board();
    HuPrcSleep(5);
    HuPrcSleep(25);
    MBPlayerMotionSet(currentPlayerIndex, 2, 0);
    func_800EE688_shared_board(GwPlayer[currentPlayerIndex].player_obj, 2.0f, -0.3f);
    HuPrcSleep(5);
    func_800DCBCC_shared_board(currentPlayerIndex);
    func_800F2388_shared_board(currentPlayerIndex, CUR_PLAYER, 0, 10, 2);
    HuPrcSleep(20);
    MBItemWarpBlockSwapInit();
    MBItemWarpBlockSwapPlayerSet(playerIndex);
    MBItemWarpBlockSwapCreate();
    GWBoardFlagClear(0x11);
    fxId = func_800DC128_shared_board(currentPlayerIndex);
    HuAudFXStop(fxId);
    func_800DC06C_shared_board(currentPlayerIndex);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    func_800DCD2C_shared_board(currentPlayerIndex, CUR_PLAYER);
    spaceIndex = MBMasuLinkMasuIdGet(player->clink, player->cidx);
    MBMasuCurSet(spaceIndex);
    MBMasuEventCall(spaceIndex, 1);
    ret = func_800FF834_shared_board();
    if (ret >= 0) {
        HuPrcSleep(CUR_PLAYER);
    }
    func_800DAA40_shared_board(currentPlayerIndex);
}

// Process that slides a sprite and the item icon from one point to another.
void MB3Ev_ItemMove(void) {
    Process *process = HuPrcCurrentGet();
    WarpBlockSwapWork *work = process->user_data;
    f32 deltaX;
    f32 deltaY;
    f32 spriteX;
    f32 spriteY;
    s32 i;

    deltaX = (f32)(work->endX - work->startX) / (f32)work->duration;
    deltaY = (f32)(work->endY - work->startY) / (f32)work->duration;
    func_800F6848_shared_board(GwSystem.current_player_index, MBItemSelNoGet(), &spriteX, &spriteY);

    for (i = 1; i <= work->duration; i++) {
        if (work->spriteGroup != -1) {
            func_80054904_main(work->spriteGroup, 0,
                               work->startX + (deltaX * i), work->startY + (deltaY * i));
        }

        MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                           spriteX + (deltaX * i), spriteY + (deltaY * i));
        HuPrcVSleep();
    }

    if (work->spriteGroup != -1) {
        func_80054904_main(work->spriteGroup, 0, work->endX, work->endY);
    }

    MBStatusItemPosSet(GwSystem.current_player_index, MBItemSelNoGet(),
                       work->endX + spriteX - work->startX,
                       work->endY + spriteY - work->startY);
    omDelPrcObj(NULL);
}

// Starts that slide. A duration of -1 means 25 frames.
Process *MB3Ev_ItemMoveCreate(s32 spriteGroup, s16 startX, s16 startY, s16 endX, s16 endY, s16 duration) {
    Process *process;
    WarpBlockSwapWork *work;

    process = omAddPrcObj(MB3Ev_ItemMove, 0x4002, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    work->startX = startX;
    work->startY = startY;
    work->endX = endX;
    work->endY = endY;
    if (duration == -1) {
        duration = 25;
    }
    work->duration = duration;
    work->spriteGroup = spriteGroup;
    return process;
}

// Mushroom: the item flies to the player and fades into them.
void MB3Ev_ItemKinoko(void) {
    GW_SYSTEM *system = &GwSystem;
    Process *process;
    f32 position[2];
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MB3Ev_ItemMoveCreate(
                                mbItemCursorGrpId, position[0], position[1],
                                mb3_ItemMoveDestPos[system->current_player_index].x,
                                mb3_ItemMoveDestPos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        MBStatusItemOfsApply(system->current_player_index,
                             MBItemSelNoGet(), 0, 2.0f);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    MBPlayerMotionSet(-1, 5, 0);
    func_8004ACE0_main(0x274, system->current_player_index);
    HuPrcSleep(50);
    MBPlayerMotionSet(-1, -1, 2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item cursor from the menu to the player and fades it out.
void MB3_ItemUseIn(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    MB3Ev_ItemMoveCreate(
        mbItemCursorGrpId, position[0], position[1],
        mb3_ItemUsePos[system->current_player_index].x,
        mb3_ItemUsePos[system->current_player_index].y, -1);
    HuPrcSleep(20);

    for (i = 1; i < 10; i++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (i * 25));
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuPrcSleep(2);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the item cursor to the status panel and fades it out.
void MB3_ItemCursorToStatus(void) {
    f32 position[2];
    s32 targetX;
    s32 targetY;
    Process *process;
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    func_800F6848_shared_board(GwSystem.current_player_index,
                               MBItemSelNoGet(), &position[0], &position[1]);
    MBStatusItemPosGet(-1, MBItemSelNoGet(), &targetX, &targetY);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB3Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     targetX, targetY, -1));
    HuPrcChildWait();

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Shows the used item rocking, then fading.
void MB3Ev_ItemShake(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;
    s32 j;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB3Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb3_ItemMoveDestPos[system->current_player_index].x,
                                     mb3_ItemMoveDestPos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    if ((GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 0xB) ||
        (GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] == 8)) {
        HuAudFXPlay(0x141);
    }

    for (i = 0; i <= 1080; i += 30) {
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
    }

    for (j = 1; j < 10; j++) {
        MBStatusItemTPLvlSet(system->current_player_index,
                             MBItemSelNoGet(), 255 - (j * 25));
        MBStatusItemRotSet(system->current_player_index,
                           MBItemSelNoGet(), sindf(i) * 30.0f);
        HuPrcVSleep();
        i += 30;
    }

    MBStatusItemTPLvlSet(system->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Moves the used item to the player and fades it.
void MB3Ev_ItemPhoneMove(void) {
    GW_SYSTEM *system = &GwSystem;
    f32 position[2];
    Process *process;
    s32 i;

    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB3Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb3_ItemMoveDestPos[system->current_player_index].x,
                                     mb3_ItemMoveDestPos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);

    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - (i * 25));
        HuPrcVSleep();
    }

    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
}

// Slides an item icon to `target`. mode 0 fades out, 1 fades in, 2 plays a sound.
void MB3_ItemSprMove(s32 playerNo, s32 slot, s32 duration, f32 *target, s32 mode) {
    f32 position[2];
    f32 stepX;
    f32 stepY;
    f32 scale;
    s32 i;

    if (mode == 2) {
        HuAudFXPlay(0x145);
    }

    func_800F6848_shared_board(playerNo, slot, &position[0], &position[1]);
    stepX = (target[0] - position[0]) / duration;
    stepY = (target[1] - position[1]) / duration;

    for (i = 2; duration != 0; duration--, i++) {
        position[0] += stepX;
        position[1] += stepY;
        MBStatusItemPosSet(playerNo, slot, position[0], position[1]);

        if ((mode == 1) && (i < 11)) {
            MBStatusItemTPLvlSet(playerNo, slot, i * 25);
            scale = i * 0.07f;
            MBStatusItemScaleSet(playerNo, slot, scale + 0.3f,
                                 (f32)((f64)scale + mb3_ItemSprScaleOfs));
        }
        HuPrcVSleep();
    }

    MBStatusItemPosSet(playerNo, slot, target[0], target[1]);

    if (mode == 0) {
        for (i = 1; i < 10; i++) {
            MBStatusItemTPLvlSet(playerNo, slot, 255 - (i * 25));
            MBStatusItemScaleSet(playerNo, slot, 1.0f - (i * 0.1f), 1.0f - (i * 0.1f));
            HuPrcVSleep();
        }
        MBStatusItemTPLvlSet(playerNo, slot, 0);
    }
}

const VecTbl8 mb3_SparkleDirTbl = {
    {
        { 1.0f, 1.0f, 1.0f },
        { 1.0f, 2.0f, 1.0f },
        { 0.0f, 2.0f, 1.0f },
        { -1.0f, 1.0f, 1.0f },
        { -1.0f, -1.0f, 1.0f },
        { 0.0f, -1.0f, 1.0f },
        { -1.0f, 2.0f, 1.0f },
        { 1.0f, -1.0f, 1.0f },
    },
};

const f64 mb3_ItemSprScaleOfs = 0.3;

// Turns the player into Bowser with the Bowser Suit.
void MB3Ev_KSuitStart(void) {
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitCreate();
    MBModelDispOff(D_801011FC_shared_board);
    D_801011FC_shared_board->omObj1->scale.x = 0.0f;
    D_801011FC_shared_board->omObj1->scale.y = 0.0f;
    D_801011FC_shared_board->omObj1->scale.z = 0.0f;
    MBPlayerVibrate(-1, 3);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    func_8001C258_main(model->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(model->omObj1->model[0], 0x1800);
    func_8001C448_main(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOff(player->player_obj);
    MBModelDispOn(D_801011FC_shared_board);

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
    HuPrcSleep(20);
    func_8004ACE0_main(0x274, GwSystem.current_player_index);
    MBKSuitMotionSet(5, 2);
    HuPrcSleep(40);
    MBKSuitMotionSet(-1, 2);
    MBDlgResultWinExec(0x3A14);
}

// Takes the Bowser Suit off.
void MB3Ev_KSuitEnd(void) {
    Vec direction;
    GW_PLAYER *player;
    Object *model;
    f32 scale;
    f32 angle;

    player = MBPlayerGet(-1);
    MBKSuitMotionSet(-1, 2);
    MBVecForwardSet(&direction);
    func_800ED128_shared_board(&player->player_obj->rot, &direction, &player->player_obj->rot, 8);
    HuPrcSleep(8);
    HuAudFXPlay(0x143);

    model = MBModelCreate(0x22, NULL);
    func_8001C258_main(model->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(model->omObj1->model[0], 0x1800);
    func_8001C448_main(model->omObj1->model[0]);
    HuVecCopy3F(&model->coords, &player->player_obj->coords);

    angle = 0.0f;
    for (scale = 1.0f; scale < 10.0f; scale = (f32)((f64)scale + 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelDispOn(player->player_obj);
    MBKSuitKill();

    for (; scale >= 1.0f; scale = (f32)((f64)scale - 0.5)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    MBModelKill(model);
}

// Process for one sprite flying out of the phone, in one of five directions.
void MB3_PhoneEffect(void) {
    s32 item = (s32)HuPrcCurrentGet()->user_data;
    void *vibrate = MBPlayerVibrateObjCreate(-1, 1, 5);
    s32 group = (s16)HuSprGrpCreate(1, 0);
    s32 alpha;
    f32 angle;
    f32 x;
    f32 y;

    func_80055024_main(group, 0, mb3_PhoneSprLo, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x1000);
    func_800F6848_shared_board(GwSystem.current_player_index, MBItemSelNoGet(), &x, &y);
    x += 20.0f;
    y -= 20.0f;
    func_80054904_main(group, 0, x, y);
    func_80055420_main(group, 0, 0xFF, 0xFF, 0);
    alpha = 255;
    angle = mb3_PhoneEffectAngle[item];
    do {
        x += cosdf(angle) * 5.0f;
        y -= sindf(angle) * 5.0f;
        func_80054904_main(group, 0, x, y);
        func_80055458_main(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 20;
    } while (alpha >= 0);
    func_80055458_main(group, 0, 0);
    MBPlayerVibrateObjKill(vibrate);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// Cellular Shopper: choose a shop and buy from it without going there.
void MB3Ev_ItemShopPhone(void) {
    GW_SYSTEM *system = &GwSystem;
    void *data;
    s32 choice;
    s32 i;
    Process *proc;
    s32 sfx;

    data = DataRead(0x1301B8);
    mb3_PhoneSpr = func_80055810_main(data);
    DataClose(data);
    MB3Ev_ItemPhoneMove();
retry:
    MBDlgWinInsertCreate(-1, 0x3A01, 0, 0, 0, 0, 0);
    choice = MB3_ChoiceGet((s32)mb3_ShopPhoneComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice < 2) {
        if (choice >= 0) {
            GwSystem.forceShopHost = choice + 1;
            goto chosen;
        }
    }
    {
        proc = omAddPrcObj(MB3_ItemIconHide, 0, 0, 0);
        omPrcSetStatBit(proc, 0x80);
        MB3_MapScrollCancel();
        D_800CB99C_main = 1;
        func_80049FB8_main();
        omDelPrcObj(proc);
        func_800FC8A4_shared_board();
        goto retry;
    }
chosen:
    HuPrcSleep(30);
    HuAudFXPlay(0x147);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB3_PhoneEffect, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    for (i = 0; i < 5; i++) {
        proc = omAddPrcObj(MB3_PhoneEffect, 0x4002, 0, 0);
        proc->user_data = (void *)i;
        HuPrcChildLink(HuPrcCurrentGet(), proc);
        HuPrcSleep(3);
    }
    HuPrcChildWait();
    HuPrcSleep(20);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    HuSprKill(mb3_PhoneSprLo);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    sfx = 0x2A0;
    if (choice == 0) {
        sfx = 0x29A;
        if (GwPlayer[system->current_player_index].coin >= 5) {
            sfx = 0x298;
            if (system->current_turn == system->total_turns) {
                goto last_turn;
            }
        }
    }
    HuAudFXPlay(sfx);
    goto done;
last_turn:
    HuAudFXPlay(0x29A);
done:
    MB3Ev_ShopMasu();
    GwSystem.forceShopHost = 0;
}

// Bowser Phone: sends Bowser to a chosen player.
void MB3Ev_ItemKoopaPhone(void) {
    GW_SYSTEM *loc;
    void *data;
    s32 choice;
    Process *process;
    s32 one;

    loc = &GwSystem;
    data = DataRead(0x001301B8);
    mb3_PhoneSpr = func_80055810_main(data);
    DataClose(data);
    MB3Ev_ItemPhoneMove();

    {
        s32 i;

        HuPrcSleep(30);
        HuAudFXPlay(0x147);
        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB3_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);

        for (i = 0; i < 5; i++) {
            process = omAddPrcObj(MB3_PhoneEffect, 0x4002, 0, 0);
            process->user_data = (void *)i;
            HuPrcChildLink(HuPrcCurrentGet(), process);
            HuPrcSleep(3);
        }
        HuPrcChildWait();
        HuPrcSleep(20);
    }

    HuAudFXPlay(0x29F);
retry:
    MBDlgWinInsertCreate(4, 0x3A0A,
                         mbCharNameMesTbl[GwPlayer[0].chr],
                         mbCharNameMesTbl[GwPlayer[1].chr],
                         mbCharNameMesTbl[GwPlayer[2].chr],
                         mbCharNameMesTbl[GwPlayer[3].chr], 0);
    if (GwPlayer[loc->current_player_index].coin != 0) {
        choice = MB3_ChoiceGet(1, 0);
    } else {
        choice = MB3_ChoiceGet(2, loc->current_player_index);
    }
    MBDlgWinClose();
    MBDlgWinKill();

    switch (choice) {
        case 4:
            choice = func_800EF0D8_shared_board(0);
            MBDlgWinInsertCreate(4, 0x3A0C, 0, 0, 0, 0, 0);
            break;
        case 5:
            process = omAddPrcObj(MB3_ItemIconHide, 0, 0, 0);
            omPrcSetStatBit(process, 0x80);
            MB3_MapScrollCancel();
            one = 1;
            D_800CB99C_main = one;
            func_80049FB8_main();
            omDelPrcObj(process);
            func_800FC8A4_shared_board();
            goto retry;
        default:
            MBDlgWinInsertCreate(4, 0x3A0B,
                                 (s32)((char **)0x801014A0)[GwPlayer[choice].chr],
                                 0, 0, 0, 0);
            break;
    }
    MBDlgWinClose();
    MBDlgWinKill();

    HuAudFXPlay(0x29C);
    GwPlayer[loc->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(loc->current_player_index);
    MBStatusItemTPLvlSet(loc->current_player_index,
                         MBItemSelNoGet(), 0);
    HuSprKill(mb3_PhoneSpr);

    if (func_800DEB2C_shared_board(loc->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FCA4C_shared_board();
    func_800FF794_shared_board(0x50, 0, 3, 1);
    func_800FC8A4_shared_board();
    func_800FF7F0_shared_board(2);
    func_8004A0E0_main();
    HuPrcSleep(-1);
}

// Lucky Lamp: moves the current star to its next place.
void MB3Ev_ItemStarYoke(void) {
    s32 i;
    s32 j;
    s32 wipeStarted;
    GW_SYSTEM *system = &GwSystem;
    Object *lamp;
    Object *starModel;
    Object *targetStar;
    Process *process;
    Process *dialogProcess;
    Vec direction;
    Vec pos;
    Vec destination;
    s32 angle;
    s32 alpha;
    f32 speed;
    f32 rotation;
    void *dialog;

    {
        GW_PLAYER *player;

        player = MBPlayerGet(-1);
        lamp = MBModelCreate(0x3C, NULL);
        MBMotionSet(lamp, -1, 1);
        Hu3DModelScaleSet(lamp->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&lamp->coords, &player->player_obj->coords);
        lamp->velocity.x = 30.0f;
        lamp->flags |= 1;
        HuVecCopyXYZ(&lamp->scale, 0.0f, 0.0f, 0.0f);
        MBModelDispOff(lamp);
        MB3_ItemUseIn();

        {
            s32 itemSlot = MBItemFind(-1, 9);

            GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
        }
        MBItemRemoveEmpty(system->current_player_index);

        starModel = MBModelCreate(0x3D, NULL);
        func_8001FA68_main(starModel->omObj1->model[0]);
        func_8001F9E4_main(starModel->omObj1->model[0], 0xFF);
        Hu3DModelScaleSet(starModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopy3F(&starModel->coords, &player->player_obj->coords);
        starModel->coords.y = 100.0f;
        while (starModel->coords.y > 30.0f) {
            starModel->coords.y -= 1.0f;
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x127);
    func_800039A4_main(D_800CDBC8_main, 0xB4);
    dialog = MBPlayerVibrateObjCreate(-1, 3, 5);

    for (angle = 180, i = 0; angle < 1080; angle += 20, i++) {
        VecTbl8 velocities = mb3_SparkleDirTbl;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB3_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities.v[(i / 2) & 7], 1);
        }
        HuPrcVSleep();
    }

    alpha = 0xFF;
    speed = 0.0f;
    while (1) {
        VecTbl8 velocities2 = mb3_SparkleDirTbl;

        starModel->coords.y = sindf((f32)angle) * 2.0f + 30.0f;
        if (i & 1) {
            HuVecCopyXYZ(&pos, starModel->coords.x, starModel->coords.y, starModel->coords.z);
            pos.x -= 15.0f;
            pos.y += 15.0f;
            MB3_SparkleCreate(&pos, 0.1f, 2.0f, 1,
                              &velocities2.v[(i / 2) & 7], 1);
        }

        if (alpha > 0) {
            func_8001F9E4_main(starModel->omObj1->model[0], alpha & 0xFF);
            alpha -= 12;
        } else {
            MBModelDispOff(starModel);
            func_800D9A40_shared_board(lamp);
            speed += 0.1f;
            lamp->scale.z = speed;
            lamp->scale.y = speed;
            lamp->scale.x = speed;
            if (speed > 1.0f) {
                HuAudSeqPlay(0x3D);
                break;
            }
        }
        i++;
        HuPrcVSleep();
    }

    lamp->scale.x = lamp->scale.y = lamp->scale.z = 1.0f;
    dialogProcess = func_800EDB98_shared_board(lamp, 3.0f, 2.0f);
    MBPlayerVibrateObjKill(dialog);
    HuPrcSleep(30);
    MBDlgWinExec(0x3C, 0x3A2F);
    omDelPrcObj(dialogProcess);

    i = 1;
    lamp->coords.y -= lamp->velocity.x;
    HuVecSubtract(&direction, &gCameraList->pos, &lamp->coords);
    MBVecNormalize(&direction);
    lamp->coords.y += lamp->velocity.x;

    while (lamp->velocity.x < 1800.0f) {
        lamp->coords.x += direction.x * 40.2f;
        lamp->velocity.x += direction.y * 40.0f;
        lamp->coords.z += direction.z * 40.2f;
        if ((lamp->velocity.x > 300.0f) && (i != 0)) {
            i = 0;
            WipeColorSet(0xFF, 0xFF, 0xFF);
            WipeCreateOut(0xB, 0x32);
            HuAudFXPlay(0x128);
        }
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    {
        SpaceData *space;
        SpaceData *nextSpace;

        space = MBMasuGet(mb3ev_StarMasu[system->star_spawn_indices[system->current_star_spawn]]);
        nextSpace = MBMasuGet(mb3ev_StarGuideMasu[system->star_spawn_indices[system->current_star_spawn]]);
        HuVecCopy3F(&destination, &space->coords);
        MBCameraPos3DSet(&destination);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&destination);
        lamp->flags &= ~1;
        HuVecCopy3F(&lamp->coords, &space->coords);
        HuVecSubtract(&direction, &nextSpace->coords, &space->coords);
        MBVecNormalize(&direction);
        lamp->coords.x -= direction.x * 20.0f;
        lamp->coords.z -= direction.z * 20.0f;
    }

    HuAudFXPlay(0x129);
    WipeCreateIn(0xB, 0x32);
    lamp->velocity.x = 100.0f;
    while (lamp->velocity.x > 30.0f) {
        HuPrcVSleep();
        lamp->velocity.x -= 3.0f;
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   func_800ED128_shared_board(&lamp->rot,
                                              &direction,
                                              &lamp->rot, 0x10));
    i = 0;
    HuPrcChildWait();
    dialogProcess = func_800EDB98_shared_board(lamp, 3.0f, 2.0f);
    MBDlgWinExec(0x3C, 0x3A30);
    HuAudFXPlay(0x12C);
    MBMotionSet(lamp, -1, 0);
    HuPrcSleep(20);

    wipeStarted = 1;
    for (j = 0; j < 8; j++) {
        if (mb3_StarGuideFloatProc[j] != NULL) {
            omDelPrcObj(mb3_StarGuideFloatProc[j]);
            mb3_StarGuideFloatProc[j] = NULL;
        }
    }

    targetStar = mb3_StarGuideMdl[system->star_spawn_indices[system->current_star_spawn]];
    HuAudSeqFadeOut(0x5A);
    rotation = 0.0f;
    while (targetStar->velocity.x < 400.0f) {
        targetStar->velocity.x += 3.0f;
        targetStar->coords.x += direction.x * 3.0f;
        targetStar->coords.z += direction.z * 3.0f;
        targetStar->rot.x = -sindf(rotation);
        targetStar->rot.z = cosdf(rotation);
        rotation += 45.0f;
        if (rotation > 360.0f) {
            rotation -= 360.0f;
        }
        if ((targetStar->velocity.x > 50.0f) && (wipeStarted != 0)) {
            if (func_800DEB2C_shared_board(system->current_player_index) == 3) {
                GWBoardFlagSet(0x17);
            } else {
                GWBoardFlagClear(0x17);
            }
            wipeStarted = 0;
            WipeColorSet(0, 0, 0);
            omDelPrcObj(dialogProcess);
            func_800EDA58_shared_board();
            func_800FC8A4_shared_board();
            func_800FF7F0_shared_board(2);
            func_800FCA14_shared_board();
            func_8004A0E0_main();
        }
        HuPrcVSleep();
    }
    HuPrcSleep(-1);
}

// Skeleton Key used from the menu: offers to keep it or throw it away.
void MB3Ev_ItemKeyManUse(void) {
    GW_SYSTEM *system = &GwSystem;
    s32 player;
    Process *process;
    s32 group;
    void *sprite;
    s32 spriteCount;
    s32 i;
    f32 position[2];
    s32 result;

    player = GwSystem.current_player_index;
    group = HuSprGrpCreate(1, 0);
    sprite = DataRead(D_8010197C_shared_board[1]);
    spriteCount = func_80055810_main(sprite);
    DataClose(sprite);
    func_80055024_main(group, 0, spriteCount, 0);
    HuSprPriSet(group, 0, 0x4780);
    HuSprAttrSet(group, 0, 0x9000);
    func_80055140_main(mbItemCursorGrpId, 0, 1, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuPrcSleep(20);
    HuAudFXPlay(0x145);
    MBStatusSprPosGet(mbItemCursorGrpId, 0, &position[0], &position[1]);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB3Ev_ItemMoveCreate(mbItemCursorGrpId, position[0], position[1],
                                     mb3_ItemMoveDestPos[system->current_player_index].x,
                                     mb3_ItemMoveDestPos[system->current_player_index].y, -1));
    HuPrcChildWait();
    HuPrcSleep(10);
    func_80055140_main(mbItemCursorGrpId, 0, 0, 0);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    for (i = 1; i < 10; i++) {
        func_80055458_main(mbItemCursorGrpId, 0, 255 - i * 25);
        HuPrcVSleep();
    }
    func_80055458_main(mbItemCursorGrpId, 0, 0);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    GwPlayer[player].itemNo[MBItemSelNoGet()] = -1;
    MBStatusItemTPLvlSet(player, MBItemSelNoGet(), 0);
    func_800F6848_shared_board(player, MBItemSelNoGet(), &position[0], &position[1]);
    func_80054904_main(group, 0, position[0], position[1]);
    HuSprAttrReset(group, 0, 0x8000);
    MBItemRemoveEmpty(player);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
retry:
    MBDlgWinInsertCreate(0x38, 0x4100, 0, 0, 0, 0, 0);
    result = MB3_ChoiceGet((s32)&mb3_KeyUseComTree, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    switch (result) {
        case 0:
            MBDlgWinInsertCreate(0x38, 0x4101, 0, 0, 0, 0, 0);
            break;
        case 1:
            MBDlgWinInsertCreate(0x38, 0x4102, 0, 0, 0, 0, 0);
            HuSprAttrSet(group, 0, 0x8000);
            GwPlayer[player].itemNo[MBItemFindEmpty(player)] = 1;
            MBItemRemoveEmpty(player);
            GwSystem.cur_player_used_item &= ~1;
            break;
        default:
            HuSprAttrSet(group, 0, 0x8000);
            MB3_MapScrollCancel();
            D_800CB99C_main = 1;
            func_80049FB8_main();
            HuSprAttrReset(group, 0, 0x8000);
            goto retry;
    }
    MBDlgWinClose();
    MBDlgWinKill();
    if (result == 0) {
        HuPrcSleep(10);
        for (i = 1; i < 0x40; i++) {
            func_80055458_main(group, 0, (u16)(255.0f - (f32)i * 3.984f));
            HuPrcVSleep();
        }
        func_80055458_main(group, 0, 0);
    }
    HuSprGrpKill(group);
    HuSprKill(spriteCount);
}

// Process for one puff that grows and fades at the threatened player.
void MB3_BooRepellentPuff(void) {
    s32 playerIndex;
    s32 group;
    s16 setupGroup;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    f32 scale;
    s32 alpha;

    playerIndex = (s32)HuPrcCurrentGet()->user_data;
    group = HuSprGrpCreate(1, 0);
    setupGroup = group;
    func_80055024_main(setupGroup, 0, mb3_BooPuffSpr, 0);
    HuSprPriSet(setupGroup, 0, 9);
    HuSprAttrSet(setupGroup, 0, 0x1000);
    MBStatusItemPosGet(mb3_BooPuffPlayer, 0, &xPos, &yPos);

    xPos = (s32)((mb3_TeresaSprDir[mb3_BooPuffPlayer].x * 16.0f) +
                 mb3_TeresaSprPos[mb3_BooPuffPlayer].x);
    yPos = (s32)((mb3_TeresaSprDir[mb3_BooPuffPlayer].y * 16.0f) +
                 mb3_TeresaSprPos[mb3_BooPuffPlayer].y);
    func_80054904_main(
        setupGroup, 0, (f32)xPos + mb3_BooPuffOfs[playerIndex].x,
        (f32)yPos + mb3_BooPuffOfs[playerIndex].y);
    func_80055420_main(group, 0, 0xFF, 0xFF, 0xFF);
    func_80055458_main(group, 0, 0xFF);

    scale = 0.0f;
    alpha = 0xFF;
    while (alpha >= 0) {
        HuSprScaleSet(group, 0, scale, scale);
        func_80055458_main(group, 0, alpha);
        HuPrcVSleep();
        alpha -= 10;
        scale += 0.1f;
    }

    func_80055458_main(group, 0, 0);
    HuSprGrpKill(group);
    omDelPrcObj(NULL);
}

// A Boo Repellent is sprayed to block Boo, and is used up.
void MB3_BooRepellentUse(void) {
    Process *proc;
    void *file;
    s32 grpId;
    s32 charmSpr;
    s32 booSpr;
    s32 sfx;
    s32 x;
    s32 startX;
    s32 playerNo;
    s32 y;
    s32 i;
    s32 j;
    s32 alpha;

    playerNo = (s32)HuPrcCurrentGet()->user_data;

    file = DataRead(0x21002C);
    booSpr = func_80055810_main(file);
    DataClose(file);
    file = DataRead(0x1301BA);
    charmSpr = func_80055810_main(file);
    DataClose(file);
    file = DataRead(0x1301B9);
    mb3_BooPuffSpr = func_80055810_main(file);
    DataClose(file);

    grpId = HuSprGrpCreate(2, 2);
    func_800550F4_main(grpId, 0, 1);
    func_80055024_main(grpId, 0, booSpr, 0xC);
    HuSprPriSet(grpId, 0, 9);
    HuSprAttrSet(grpId, 0, 0x1000);
    func_800554C4_main(grpId, 0, -1);
    func_80055024_main(grpId, 1, charmSpr, 0);
    HuSprPriSet(grpId, 1, 9);
    HuSprAttrSet(grpId, 1, 0x9000);
    func_80055420_main(grpId, 1, 0xFF, 0xFF, 0xFF);
    func_80055458_main(grpId, 1, 0xFF);
    HuSprScaleSet(grpId, 1, 2.0f, 2.0f);
    func_800554C4_main(grpId, 1, 0);

    if (playerNo & 1) {
        x = 0xC8;
        HuSprAttrSet(grpId, 0, 1);
        HuSprAttrSet(grpId, 1, 1);
        func_80054904_main(grpId, 1, 0x14, -5);
    } else {
        x = 0x78;
        func_80054904_main(grpId, 1, -0x14, -5);
    }

    if (playerNo < 2) {
        y = -0x20;
    } else {
        y = 0x110;
    }

    HuPrcSleep(0x14);
    GwPlayer[playerNo].itemNo[MBItemFind(playerNo, ITEM_BOO_REPELLENT)] = ITEM_NONE;
    MBItemRemoveEmpty(playerNo);
    MBStatusItemIconSprReinit(playerNo);

    // TODO: this sure is some cod...
    while (1) {
        if (playerNo < 2) {
            y += 5;
            if (y > 50) {
                break;
            }
        } else {
            y -= 5;
            if (y < 210) {
                break;
            }
        }
    loop:
        func_80054904_main(grpId, 0, x, y);
        HuPrcVSleep();

        if (playerNo < 2) {
            y += 5;
            if (y < 51) {
                goto loop;
            }
            break;
        }
    }

    HuPrcSleep(0xA);
    HuSprAttrReset(grpId, 1, 0x8000);
    sfx = HuAudFXPlay(0x14C);
    mb3_BooPuffPlayer = playerNo;

    for (j = 0; j < 4; j++) {
        for (i = 0; i < 6; i++) {
            proc = omAddPrcObj(MB3_BooRepellentPuff, 0x4002, 0, 0);
            proc->user_data = (void *)i;
            HuPrcSleep(2);
        }
        HuPrcSleep(5);
    }

    HuPrcChildLink(HuPrcCurrentGet(), proc);
    HuPrcChildWait();
    HuAudFXStop(sfx);
    func_80055458_main(grpId, 1, 0);

    for (alpha = 0xFF; alpha >= 0; alpha -= 30) {
        func_80055458_main(grpId, 0, alpha);
        HuPrcVSleep();
    }

    func_80055458_main(grpId, 0, 0);
    HuSprGrpKill(grpId);
    HuSprKill(mb3_BooPuffSpr);
    HuSprKill(charmSpr);
    HuSprKill(booSpr);
    omDelPrcObj(NULL);
}

// Fades out an item that has no effect.
void MB3Ev_ItemNullUse(void) {
    s32 i;

    HuPrcSleep(10);
    for (i = 1; i < 64; i++) {
        MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 255.0f - (i * 3.984f));
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(GwSystem.current_player_index, MBItemSelNoGet(), 0);
}

// Process for one coin rising into the Koopa Kard.
void MB3_BankCoinFly(void) {
    Object *src = HuPrcCurrentGet()->user_data;
    Object *obj = MBModelLinkCreate(mb3_BankCoinFlyBaseMdl);
    f32 angle;

    HuVecCopy3F(&obj->coords, &src->coords);
    HuVecCopyXYZ(&obj->scale, 2.0f, 2.0f, 2.0f);
    obj->velocity.x = src->velocity.x + 10.0f;
    MBModelDispOn(obj);
    angle = MBRand(360.0f);
    while (TRUE) {
        HuPrcVSleep();
        obj->velocity.x += 1.5;
        if (src->velocity.x + 35.0f <= obj->velocity.x) {
            break;
        }
        angle += 40.0f;
        func_8008A2A0_main(HmfModelData[obj->omObj1->model[0]].mtx, angle);
    }
    MBModelKill(obj);
    omDelPrcObj(NULL);
}

// Starts one bank coin effect.
void MB3_BankCoinFlyCreate(void *target) {
    Process *process = omAddPrcObj(MB3_BankCoinFly, 0x1000, 0, 0);

    process->user_data = target;
}

// Spins the Koopa Kard until told to stop, then shrinks it and uses the card up.
void MB3_KoopaKardSpin(void) {
    s32 *done = HuPrcCurrentGet()->user_data;
    f32 angle = 0.0f;
    f32 scale = 1.0f;
    GW_SYSTEM *system = &GwSystem;

    while (1) {
        mb3_KoopaKardMdl->rot.x = -sindf(angle);
        mb3_KoopaKardMdl->rot.z = cosdf(angle);
        angle += 30.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }

        if (*done != 0) {
            mb3_KoopaKardMdl->scale.x =
                mb3_KoopaKardMdl->scale.y =
                    mb3_KoopaKardMdl->scale.z = scale;
            scale -= 0.1f;
            if (scale <= 0.0f) {
                break;
            }
        }
        HuPrcVSleep();
    }

    mb3_KoopaKardMdl->scale.x =
        mb3_KoopaKardMdl->scale.y =
            mb3_KoopaKardMdl->scale.z = 0.0f;
    GwPlayer[system->current_player_index].itemNo[MBItemFind(CUR_PLAYER, ITEM_KOOPA_KARD)] = ITEM_NONE;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBModelKill(mb3_KoopaKardMdl);
    omDelPrcObj(NULL);
}

// Koopa Kard: moves all the bank's coins to the player.
void MB3Ev_KoopaKardUse(void) {
    s32 pos[2];
    UnkVibrateProcess *vib;
    Object *coin;
    void *file;
    s32 sprId;
    s32 amount;
    s32 n;
    f32 step;
    f32 frac;
    s32 done = 0;
    GW_SYSTEM *system = &GwSystem;

    mbItemCursorGrpId = HuSprGrpCreate(1, 5);
    file = DataRead(D_80101040_shared_board[GwPlayer[system->current_player_index].chr]);
    sprId = func_80055810_main(file);
    DataClose(file);
    func_80055024_main(mbItemCursorGrpId, 0, sprId, 0);
    HuSprPriSet(mbItemCursorGrpId, 0, 0xA);
    func_800550F4_main(mbItemCursorGrpId, 0, 1);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000);
    MBStatusItemPosGet(-1, 0, &pos[0], &pos[1]);
    func_80054904_main(mbItemCursorGrpId, 0, pos[0], pos[1]);

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(1);
    MBStatusGrow(-1);
    MBItemSelNoSet(MBItemFind(CUR_PLAYER, 0xF));
    MB3_ItemUseIn();

    mb3_KoopaKardMdl = MBModelCreate(0x44, NULL);
    HuVecCopy3F(&mb3_KoopaKardMdl->coords,
                &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    mb3_KoopaKardMdl->velocity.x = 100.0f;
    while (mb3_KoopaKardMdl->velocity.x > 30.0f) {
        mb3_KoopaKardMdl->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);
    omAddPrcObj(MB3_KoopaKardSpin, 0x4002, 0, 0)->user_data = &done;
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    amount = GwSystem.bank_coins;
    step = (f32)amount / 30.0f;
    frac = 0.0f;
    coin = MBModelCreate(0x19, NULL);
    mb3_BankCoinFlyBaseMdl = coin;
    MBModelTempAllocFree(coin);
    MBModelDispOff(mb3_BankCoinFlyBaseMdl);

    while (amount != 0) {
        frac += step;
        n = 0;
        while (frac >= 1.0f) {
            frac -= 1.0f;
            n++;
        }
        if (n != 0) {
            MB3_BankCoinFlyCreate(mb3_KoopaKardMdl);
            if ((amount - n) < 0) {
                n = amount;
            }
            amount -= n;
            MBPlayerCoinAdd(system->current_player_index, n);
            HuAudFXPlay(0x106);
            GwSystem.bank_coins -= n;
            MB3_BankCoinHide();
            HuPrcSleep(5);
        }
    }

    MBPlayerVibrateObjKill(vib);
    done = 1;
    HuPrcSleep(0x14);
    MBModelKill(mb3_BankCoinFlyBaseMdl);
    MBVecForwardSet(&MBPlayerGet(CUR_PLAYER)->player_obj->rot);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(5);
    func_8004ACE0_main(0x274, system->current_player_index);
    HuPrcSleep(0x2D);
    MBPlayerMotionSet(-1, -1, 2);
}

// Player menu for items. `barterF` picks which stored computer target to use.
s32 MB3_ComTargetPlayerChoice(u8 *enabled, s32 barterF) {
    s32 delay = 0;
    s16 inputs[MB_MAX_PLAYERS];
    u8 buttons[MB_MAX_PLAYERS];
    s32 i;
    s32 j;

    *(Unk4Bytes *)buttons = *(Unk4Bytes *)mb3_PadBitTbl;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i == GwSystem.current_player_index) {
            if (GwPlayer[i].stat & 1) {
                delay = 1; // Required for matching register allocation.
                if (barterF != 0) {
                    delay = mb3_ComBarterTarget + 1;
                } else {
                    delay = mb3_ComRobTarget + 1;
                }
                inputs[GwPlayer[i].pad] = 0x400;
            } else {
                func_8005FE54_main(mbDlgWinId, buttons[GwPlayer[i].pad]);
                inputs[GwPlayer[i].pad] = -1;
            }
        } else {
            inputs[GwPlayer[i].pad] = 0;
        }
    }

    if (delay != 0) {
        func_8005B63C_main(mbDlgWinId, 2, 2);
        for (j = 0; delay != 0; j++) {
            if (--delay == 0) {
                inputs[GwPlayer[GwSystem.current_player_index].pad] = 0x8000;
            }
            if (j == 0) {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3],
                                   func_800EDC40_shared_board());
            } else {
                func_8005F698_main(inputs[0], inputs[1], inputs[2], inputs[3], 5);
            }
        }
    } else {
        func_8005F744_main(inputs[0], inputs[1], inputs[2], inputs[3]);
    }

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (enabled[i] == 0) {
            func_8006010C_main(mbDlgWinId, i);
        }
    }

    i = 0;
    do {
        i = func_8005E1D8_main(mbDlgWinId, i, 1);
    } while (enabled[i] == 0);
    return i;
}

// Process that fades out the other player's item icons.
void MB3_BarterItemHide(void) {
    Process *prc = HuPrcCurrentGet();
    s32 playerIdx = (s32)prc->user_data;
    s32 j;
    s32 val;
    s32 unk[2]; // unreferenced; preserves an 8-byte stack slot

    MBPlayerVibrate(((s16 *)&prc->user_data)[1], 4);

    for (val = 0x80; val > 0; val -= 0xA) {
        for (j = 0; j < 3; j++) {
            if (GwPlayer[playerIdx].itemNo[j] != -1) {
                MBStatusItemTPLvlSet(playerIdx, j, val);
            }
        }
        HuPrcVSleep();
    }

    for (j = 0; j < 3; j++) {
        if (GwPlayer[playerIdx].itemNo[j] != -1) {
            MBStatusItemTPLvlSet(playerIdx, j, 0);
        }
    }
    omDelPrcObj(NULL);
}

// Process that lays out and fades in the current player's item icons.
void MB3_BarterItemShow(void) {
    Process *process = HuPrcCurrentGet();
    s32 playerIndex = (s32)process->user_data;
    GW_SYSTEM *system = &GwSystem;
    s32 i;
    s32 alpha;
    s32 itemIndex;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;

    for (i = 0, itemIndex = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            MBStatusItemScaleSet(system->current_player_index, i, 1.0f, 1.0f);
            MBStatusItemPosGet(playerIndex, itemIndex, &xPos, &yPos);
            MBStatusItemPosSet(system->current_player_index, i, xPos, yPos);
            itemIndex += (i != MBItemSelNoGet());
        }
    }

    for (alpha = 0; alpha < 0x80; alpha += 0x14) {
        for (i = 0; i < 3; i++) {
            if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
                if (i != MBItemSelNoGet()) {
                    MBStatusItemTPLvlSet(system->current_player_index, i, alpha);
                }
            }
        }
        HuPrcVSleep();
    }

    for (i = 0; i < 3; i++) {
        if (GwPlayer[system->current_player_index].itemNo[i] != -1) {
            if (i != MBItemSelNoGet()) {
                MBStatusItemTPLvlSet(system->current_player_index, i, 0x80);
            }
        }
    }
    omDelPrcObj(NULL);
}

// Barter Box: swaps all items with a chosen player.
void MB3Ev_ItemExchangeBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Vec2f position;
    Vec2f target;
    s32 xPos;
    s16 fadeGroup;
    s32 yPos;
    u16 spriteId;
    Object *box;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer;
    s32 noAnimation = 0;
    s32 itemCount;
    s32 itemSlot;
    s32 sleepTime;
    s32 i;
    s32 j;
    s32 item;
    f32 angle;
    f32 angleStep;
    f32 spinStep;
    f32 scale;
    f32 scaleY;
    f32 itemAngle;
    f32 scaleZ;
    f32 finalScale;

    MB3_ItemUseIn();
    box = MBModelCreate(0x20, NULL);
    func_8001C2FC_main(box->omObj1->model[0], 0x20000, 0x20000);
    func_8001C448_main(box->omObj1->model[0]);
    func_8001C954_main(box->omObj1->model[0]);
    func_8001C514_main(box->omObj1->model[0]);
    Hu3DModelScaleSet(box->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&box->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(box->omObj1->model[0], 2, 1);
    box->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (box->velocity.x > 30.0f) {
        box->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    for (itemSlot = 0; itemSlot < 4; itemSlot++) {
        if (GwSystem.current_player_index == itemSlot) {
            playerNames[itemSlot][0] = 1;
            choices[itemSlot] = 0;
        } else {
            playerNames[itemSlot][0] = 8;
            choices[itemSlot] = 1;
        }
        func_800E2260_shared_board(itemSlot, &playerNames[itemSlot][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB3_ComTargetPlayerChoice(choices, 1);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    itemSlot = MBItemSelNoGet();
    if (GwPlayer[GwSystem.current_player_index].itemNo[itemSlot] == 0x10 &&
        MBItemFindEmpty(GwSystem.current_player_index) == 1 && MBItemFindEmpty(targetPlayer) == 0) {
        noAnimation = 1;
    }

    if (!noAnimation) {
        HuAudFXPlay(0x149);
        func_8001C814_main(box->omObj1->model[0], 1, 0);
        HuPrcSleep(20);
        position.x = 160.0f;
        position.y = 84.0f;
        for (itemSlot = 0; itemSlot < 3; itemSlot++) {
            for (j = 0; j < 3; j++) {
                spriteId = 0x4790;
                if (j == itemSlot) {
                    spriteId = 0x4786;
                }
                MBStatusItemPriSet(system->current_player_index, j, spriteId);
            }
            if (GwPlayer[system->current_player_index].itemNo[itemSlot] != -1) {
                if (itemSlot != MBItemSelNoGet()) {
                    MB3_ItemSprMove(system->current_player_index, itemSlot, 10, &position.x, 0);
                    HuPrcSleep(2);
                }
            }
        }
        func_8001C814_main(box->omObj1->model[0], 4, 4);
        while (HmfModelData[box->omObj1->model[0]].unk40 != 0.0f) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x150);
        HuPrcSleep(20);
        process = omAddPrcObj(MB3_BarterItemHide, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        HuAudFXPlay(0x151);

        angle = 0.0f;
        spinStep = 5.0f;
        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            spinStep += 2.0f;
            if (spinStep > 45.0f) {
                spinStep = 45.0f;
                if (i++ >= 31) {
                    break;
                }
            }
            HuPrcVSleep();
        }

        i = 0;
        while (1) {
            box->rot.x = -sindf(angle);
            box->rot.z = cosdf(angle);
            angle += spinStep;
            if (angle > 360.0f) {
                angle -= 360.0f;
                if (++i >= 2) {
                    break;
                }
            }
            spinStep -= 2.0f;
            if (spinStep < 5.0f) {
                spinStep = 5.0f;
            }
            HuPrcVSleep();
        }
        box->rot.x = 0.0f;
        box->rot.z = 1.0f;
        HuAudFXPlay(0x152);
        for (itemSlot = 0; itemSlot < 1441; itemSlot += 40) {
            scale = itemSlot;
            angleStep = sindf(scale) / 1.5f + 1.0f;
            scaleY = sindf(scale) / 1.5f + 1.0f;
            scaleZ = sindf(scale) / 1.5f + 1.0f;
            HuVecCopyXYZ(&box->scale, angleStep, scaleY, scaleZ);
            HuPrcVSleep();
        }

        HuAudFXPlay(0x149);
        func_8001C814_main(box->omObj1->model[0], 4, 0);
        HuPrcSleep(20);
        process = omAddPrcObj(MB3_BarterItemShow, 0x4800, 0, 0);
        process->user_data = (void *)targetPlayer;
        itemCount = MBItemFindEmpty(targetPlayer);
        target.y = 70.0f;

        switch (itemCount) {
            case 0:
                break;
            case 1:
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB3_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB3_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                break;
            case 2:
                target.x = 130.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB3_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 190.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB3_ItemSprMove(targetPlayer, 1, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB3_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB3_ItemSprMove(targetPlayer, 1, 7, &target.x, 2);
                break;
            default:
                target.x = 110.0f;
                MBStatusItemPosSet(targetPlayer, 0, 160, 84);
                MB3_ItemSprMove(targetPlayer, 0, 10, &target.x, 1);
                target.x = 210.0f;
                MBStatusItemPosSet(targetPlayer, 1, 160, 84);
                MB3_ItemSprMove(targetPlayer, 1, 10, &target.x, 1);
                target.x = 160.0f;
                MBStatusItemPosSet(targetPlayer, 2, 160, 84);
                MB3_ItemSprMove(targetPlayer, 2, 10, &target.x, 1);
                HuPrcSleep(20);
                MBStatusItemPosGet(system->current_player_index, 0, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 0, 0x4790);
                MB3_ItemSprMove(targetPlayer, 0, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 1, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 1, 0x478F);
                MB3_ItemSprMove(targetPlayer, 1, 7, &target.x, 2);
                MBStatusItemPosGet(system->current_player_index, 2, &xPos, &yPos);
                target.x = xPos;
                target.y = yPos;
                MBStatusItemPriSet(targetPlayer, 2, 0x478E);
                MB3_ItemSprMove(targetPlayer, 2, 7, &target.x, 2);
                break;
        }
        HuPrcSleep(2);
    }

    itemSlot = MBItemSelNoGet();
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    for (itemSlot = 0; itemSlot < 3; itemSlot++) {
        item = GwPlayer[targetPlayer].itemNo[itemSlot];
        GwPlayer[targetPlayer].itemNo[itemSlot] = GwPlayer[system->current_player_index].itemNo[itemSlot];
        GwPlayer[system->current_player_index].itemNo[itemSlot] = item;
    }
    if (!noAnimation) {
        MBStatusItemSprKill(-1);
        MBStatusItemSprKill(targetPlayer);
        sleepTime = 10;
    } else {
        sleepTime = 20;
    }
    HuPrcSleep(sleepTime);
    HuAudFXPlay(0x15B);
    finalScale = 0.1f;
    for (i = 0; i < 20; i++) {
        finalScale += 0.044999998f;
        func_8001D558_main(box->omObj1->model[0], finalScale, finalScale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(box);

    if (noAnimation) {
        func_8004ACE0_main(0x286, system->current_player_index);
        MBPlayerMotionSet(-1, 3, 0);
        HuPrcSleep(70);
    } else {
        func_8004ACE0_main(0x274, system->current_player_index);
        MBPlayerMotionSet(-1, 5, 0);
        HuPrcSleep(50);
    }
    func_800F2388_shared_board(-1, -1, 0, 10, 2);
    MBDlgWinInsertCreate(-1, noAnimation ? 0x3A2E : 0x3A2D,
                         mbCharNameMesTbl[GwPlayer[system->current_player_index].chr],
                         mbCharNameMesTbl[GwPlayer[targetPlayer].chr], 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
}

// Process that plays an effect over the Game Guy model.
void MB3_GambleGuyEffect(void) {
    EffectWork *data = HuPrcCurrentGet()->user_data;
    Object *effect = data->effect;
    Object *target = data->target;

    MBMotionSet(effect, -1, data->motion);
    HuVecCopy3F(&effect->coords, &target->coords);
    effect->coords.y += target->velocity.x - 10.0f;
    func_800D9A40_shared_board(effect);
    while (MBMotionCheck(effect) == 0 && data->stopF == 0) {
        HuPrcVSleep();
    }
    MBModelKill(effect);
    omDelPrcObj(0);
}

// Process that flies the Game Guy model up, to the chosen player and back down.
void MB3_GambleGuyFly(void) {
    s32 *processFlag = HuPrcCurrentGet()->user_data;
    Object *gameGuyModel = mb3_GambleGuyMdl;
    Object *model;
    Process *process;
    EffectWork *work;
    s32 effect;
    f32 angle;
    f32 angleStep;
    f32 fallSpeed;
    f32 scale;
    s32 i;

    model = MBModelCreate(0x45, NULL);
    MBModelDispOff(model);
    effect = func_8000CED8_main(0xB0004, 0xAA9);
    func_8000CD00_main(effect, 1.0f, 20.0f, 1.0f);
    func_8000D018_main(effect, 10.0f);
    func_8001C8A8_main(effect, 1);
    HuAudFXPlay(0x24C);

    angle = 0.0f;
    angleStep = 2.0f;
    while (angleStep < 80.0f) {
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        angleStep += 1.0f;
        if (angleStep > 80.0f) {
            angleStep = 80.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14A);
    while (gameGuyModel->velocity.x < 110.0f) {
        gameGuyModel->velocity.x += 7.0f;
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    *processFlag = 0;
    while (*processFlag == 0) {
        if (mb3_GambleTarget != -1) {
            HuVecCopy3F(&gameGuyModel->coords,
                        &MBPlayerGet(mb3_GambleTarget)->player_obj->coords);
            func_8000CFA4_main(effect, gameGuyModel->coords.x,
                               gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x14B);
    fallSpeed = 3.0f;
    while (gameGuyModel->velocity.x > 30.0f) {
        gameGuyModel->velocity.x -= fallSpeed;
        if (fallSpeed > 1.0f) {
            fallSpeed -= 0.2f;
        }
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    while (1) {
        gameGuyModel->rot.x = -sindf(angle);
        gameGuyModel->rot.z = cosdf(angle);
        angle += angleStep;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        if (angleStep > 15.0f) {
            angleStep -= 3.0f;
        } else {
            angleStep -= 0.5f;
        }
        if (angleStep < 1.0f) {
            break;
        }
        func_8000CFA4_main(effect, gameGuyModel->coords.x,
                           gameGuyModel->coords.y + gameGuyModel->velocity.x, gameGuyModel->coords.z);
        HuPrcVSleep();
    }

    func_8000D044_main(effect);
    process = omAddPrcObj(MB3_GambleGuyEffect, 0x4800, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x20);
    process->user_data = work;
    work->effect = model;
    work->target = gameGuyModel;
    work->motion = 0;
    work->stopF = 0;
    HuPrcSleep(3);
    *processFlag = 0;
    HuAudFXPlay(0x24D);

    i = 0;
    scale = 0.1f;
    for (; i < 20; i++) {
        scale += 0.044999998f;
        func_8001D558_main(gameGuyModel->omObj1->model[0], scale, scale * 10.0f, 1);
        HuPrcVSleep();
    }
    MBModelKill(gameGuyModel);
    omDelPrcObj(NULL);
}

// Lucky Charm: the chosen player stakes all coins on a luck minigame.
void MB3Ev_ItemGambleCoin(void) {
    Object *coinModel;
    Object *gameGuyModel;
    Object *playerObj;
    Process *process;
    GW_SYSTEM *system;
    s32 choice;
    s32 itemSlot;
    s32 rewardIndex;
    s32 randomValue;
    s32 rewardAmount;
    s32 i;
    struct {
        s32 processFlag;
        s32 pad;
        char rewardText[0x10];
    } locals;

    system = &GwSystem;
    MB3_ItemUseIn();
    itemSlot = MBItemFind(-1, 0x11);
    GwPlayer[system->current_player_index].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusItemIconSprReinit(system->current_player_index);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    coinModel = MBModelCreate(0x3E, 0);
    Hu3DModelScaleSet(coinModel->omObj1->model[0], 0, 0, 0);
    MBModelTempAllocFree(coinModel);
    coinModel->velocity.x = 30.0f;
    MBModelDispOff(coinModel);

    gameGuyModel = MBModelCreate(0x43, 0);
    mb3_GambleGuyMdl = gameGuyModel;
    func_8001C2FC_main(gameGuyModel->omObj1->model[0], 0x20000, 0x20000);
    func_8001C448_main(gameGuyModel->omObj1->model[0]);
    func_8001C954_main(gameGuyModel->omObj1->model[0]);
    func_8001C514_main(gameGuyModel->omObj1->model[0]);
    HuVecCopy3F(&gameGuyModel->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(gameGuyModel->omObj1->model[0], 2, 1);
    gameGuyModel->velocity.x = 100.0f;
    HuAudFXPlay(0x14B);
    while (gameGuyModel->velocity.x > 30.0f) {
        gameGuyModel->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

selectPlayer:
    MBDlgWinInsertCreate(-1, 0x5C00, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB3_ChoiceGet(0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (choice >= 0) {
        if (choice < 4) {
            goto validChoice;
        }
        if (choice == 4) {
            choice = func_800EF0D8_shared_board(0);
            goto validChoice;
        }
    }
    MB3_MapScrollCancel();
    D_800CB99C_main = 1;
    func_80049FB8_main();
    goto selectPlayer;

validChoice:
    locals.processFlag = 1;
    process = omAddPrcObj(MB3_GambleGuyFly, 0x4002, 0, 0);
    process->user_data = &locals.processFlag;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    if (choice != system->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        mb3_GambleTarget = choice;
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&MBPlayerGet(choice)->player_obj->coords);
        MBCameraPos3DSet(&MBPlayerGet(choice)->player_obj->coords);
        HuPrcVSleep();
        HuPrcSleep(10);
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    } else {
        HuPrcSleep(30);
        mb3_GambleTarget = choice;
    }

    locals.processFlag = 1;
    while (locals.processFlag != 0) {
        HuPrcVSleep();
    }

    playerObj = MBPlayerGet(choice)->player_obj;
    process = func_800EDB98_shared_board(coinModel, 5.0f, 2.0f);
    HuVecCopy3F(&coinModel->coords, &playerObj->coords);
    func_800D9A40_shared_board(coinModel);
    coinModel->scale.x = coinModel->scale.y = coinModel->scale.z = 0.0f;
    while (coinModel->scale.x < 1.0f) {
        coinModel->scale.x = coinModel->scale.y = coinModel->scale.z += 0.2f;
        HuPrcVSleep();
    }

    MBPlayerVibrate(choice, 4);
    HuAudFXPlay(0x2A1);
    if (GwPlayer[choice].coin != 0) {
        MB3_PlayerMesShow(10, 0x2F00, -1, choice);
        GwPlayer[choice].gameCoin = GwPlayer[choice].coin;
        MBCoinChangeCreate(choice, -GwPlayer[choice].coin);
        MBCoinTakeCreate(choice, -GwPlayer[choice].coin);
        HuPrcSleep(30);
        MB3_PlayerMesShow(10, 0x2F02, -1, choice);
        omDelPrcObj(process);
        while (coinModel->velocity.x >= 10.0f) {
            coinModel->velocity.x -= 2.0f;
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        while (coinModel->velocity.x < 100.0f) {
            coinModel->velocity.x += 4.0f;
            playerObj->velocity.x += 4.0f;
            HuPrcVSleep();
        }
    } else {
        MB3_PlayerMesShow(10, 0x2F01, -1, choice);
        omDelPrcObj(process);
        while (coinModel->velocity.x <= 100.0f) {
            coinModel->velocity.x += 4.0f;
            HuPrcVSleep();
        }
        MBModelKill(coinModel);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (MBPlayerComCheck((s16)choice) != 0 && system->show_com_minigames != 0) {
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBModelKill(coinModel);
        func_800EE688_shared_board(playerObj, 0, 0);
        playerObj->velocity.x = 0.0f;
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        randomValue = MBRand(100.0f) + 1;
        for (rewardIndex = 0; rewardIndex < 7; rewardIndex++) {
            if (randomValue <= mb3_GambleRewardTbl[rewardIndex].threshold) {
                break;
            }
        }
        if (mb3_GambleRewardTbl[rewardIndex].multiplier != 0) {
            rewardAmount = GwPlayer[choice].gameCoin * mb3_GambleRewardTbl[rewardIndex].multiplier;
            if (rewardAmount >= 1000) {
                rewardAmount = 999;
            }
            sprintf(locals.rewardText, "%d", rewardAmount);
            MBDlgWinInsertCreate(-1, 0x2F03, (s32)locals.rewardText, 0, 0, 0, 0);
            MBDlgWinClose();
            MBDlgWinKill();
            MBCoinChangeCreate(choice, rewardAmount);
            MBCoinTakeCreate(choice, rewardAmount);
            HuPrcSleep(20);
        } else {
            MBDlgWinExec(-1, 0x2F04);
        }
        HuPrcSleep(10);
        WipeCreateOut(9, 0x10);
        HuPrcSleep(0x11);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcSleep(5);
        WipeCreateIn(9, 0x10);
        HuPrcSleep(0x11);
        return;
    }

    if (func_800DEB2C_shared_board(system->current_player_index) == 3) {
        GWBoardFlagSet(0x17);
    } else {
        GWBoardFlagClear(0x17);
    }
    for (i = 0; i < 4; i++) {
        GwPlayer[i].group = 1;
    }
    MBPlayerGet(choice)->group = 0;
    randomValue = MBRand(100.0f);
    for (rewardIndex = 0; (u32)rewardIndex < 3; rewardIndex++) {
        if (randomValue < mb3_GambleMgPct[rewardIndex]) {
            break;
        }
    }
    if (rewardIndex == 3) {
        rewardIndex = 2;
    }
    system->minigame_index = mb3_GambleMgTbl[rewardIndex];
    GwSystem.playerIndexVisitingBowser = choice;
    func_800FC998_shared_board();
    func_8004A0E0_main();
    func_800FF7F0_shared_board(2);
    HuPrcSleep(-1);
}

// Slides a sprite to `destPos` over `duration` frames.
void MB3Ev_After5ItemMove(s32 grp, s32 duration, f32 *destPos) {
    f32 curX;
    f32 curY;
    f32 stepX;
    f32 stepY;

    MBStatusSprPosGet((s16)grp, 0, &curX, &curY);
    stepX = (destPos[0] - curX) / duration;
    stepY = (destPos[1] - curY) / duration;
    while (duration != 0) {
        curX += stepX;
        curY += stepY;
        func_80054904_main(grp, 0, curX, curY);
        HuPrcVSleep();
        duration--;
    }
    func_80054904_main(grp, 0, destPos[0], destPos[1]);
}

// Process that places and fades in one of the Wacky Watch sprites.
void MB3Ev_After5LineShow(void) {
    s32 idx;
    s32 divisor;
    s32 i;

    idx = (s32)HuPrcCurrentGet()->user_data;
    divisor = 10;

    switch (idx) {
        case 0:
            func_80054904_main(mb3_After5GrpId[idx], 0, 0xB1, 0x2C);
            break;
        case 1:
            func_80054904_main(mb3_After5GrpId[idx], 0, 0x7A, 0x39);
            break;
        default:
            func_80054904_main(mb3_After5GrpId[idx], 0, 0xA0, 0x98);
            divisor = 30;
            break;
    }

    HuSprAttrReset(mb3_After5GrpId[idx], 0, 0x8000U);
    for (i = 0; i < 255; i += 255 / divisor) {
        func_80055458_main(mb3_After5GrpId[idx], 0, i & 0xFFFF);
        HuPrcVSleep();
    }

    func_80055458_main(mb3_After5GrpId[idx], 0, 0xFF);
    omDelPrcObj(0);
}

// Fades the color of the last Wacky Watch sprite.
void MB3Ev_After5NumFade(omObjData *obj) {
    RGB2 color;
    RGB2 step;
    s32 i;
    s32 j;

    for (i = 0; i <= 0; i++) {
        color.r = mb3_After5ColorTbl[i].r;
        color.g = mb3_After5ColorTbl[i].g;
        color.b = mb3_After5ColorTbl[i].b;

        step.r = (mb3_After5ColorTbl[i + 1].r - color.r) / 30;
        step.g = (mb3_After5ColorTbl[i + 1].g - color.g) / 30;
        step.b = (mb3_After5ColorTbl[i + 1].b - color.b) / 30;

        for (j = 0; j < 30; j++) {
            func_80055420_main(mb3_After5GrpId[3], 0, color.r, color.g, color.b);
            color.r += step.r;
            color.g += step.g;
            color.b += step.b;
            HuPrcVSleep();
        }
        func_80055420_main(mb3_After5GrpId[3], 0, mb3_After5ColorTbl[i + 1].r, mb3_After5ColorTbl[i + 1].g, mb3_After5ColorTbl[i + 1].b);
        HuPrcSleep(0xA);
    }

    omDelPrcObj(0);
}

// Process for the spinning effect model, advanced by the flag in its user data.
void MB3Ev_After5Effect(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    Object *model;
    f32 scale;
    f32 angle;
    f32 wait_angle_step;

    HuAudFXPlay(0x143);
    model = mb3_After5EffectMdl;
    func_800D9A40_shared_board(model);

    angle = 0.0f;
    for (scale = 1.0f; scale < 18.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 1) {
        wait_angle_step = 20.0f;
        while (*state != 1) {
            func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += wait_angle_step;
            HuPrcVSleep();
        }
    }

    for (; scale < 40.0f; scale = (f32)((f64)scale + 0.8)) {
        HuVecCopyXYZ(&model->scale, scale, scale, scale);
        func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
        angle += 20.0f;
        HuPrcVSleep();
    }

    if (*state != 2) {
        scale = 20.0f;
        while (*state != 2) {
            func_8008A430_main(&HmfModelData[model->omObj1->model[0]].mtx, angle);
            angle += scale;
            HuPrcVSleep();
        }
    }

    MBModelKill(model);
    omDelPrcObj(0);
}

// Wacky Watch: plays the animation and sets the "last five turns" state.
void MB3Ev_ItemAfter5(void) {
    s32 numSpr[4];
    f32 destPos[2];
    s32 iconX;
    s32 iconY;
    f32 startX;
    f32 startY;
    s32 effectState;
    Process *proc;
    f32 scale;
    f32 angle;
    s32 endX;
    s32 watchGrp;
    s32 watchSpr;
    void *vib;
    s32 shownF;
    s32 passedF;
    void *file;
    Object *effectMdl;
    s32 i;
    s32 j;
    GW_SYSTEM *system = &GwSystem;
    s32 temp;

    watchGrp = HuSprGrpCreate(1, 0);
    file = DataRead(D_8010197C_shared_board[18]);
    watchSpr = func_80055810_main(file);
    DataClose(file);
    func_80055024_main(watchGrp, 0, watchSpr, 0);
    HuSprPriSet(watchGrp, 0, 0x4776U);
    HuSprAttrSet(watchGrp, 0, 0x1000U);
    for (i = 0; i < 4; i++) {
        mb3_After5GrpId[i] = HuSprGrpCreate(1, 0);
        file = DataRead((i + 0x1BB) | 0x130000);
        numSpr[i] = func_80055810_main(file);
        DataClose(file);
        func_80055024_main(mb3_After5GrpId[i], 0, numSpr[i], 0);
        HuSprPriSet(mb3_After5GrpId[i], 0, 0x4780U);
        HuSprAttrSet(mb3_After5GrpId[i], 0, 0x980CU);
        func_80055458_main(mb3_After5GrpId[i], 0, 0U);
        func_80055420_main(mb3_After5GrpId[i], 0, 0xFF, 0xFF, 0);
    }
    effectMdl = MBModelCreate(0x46, NULL);
    mb3_After5EffectMdl = effectMdl;
    func_8001C258_main(effectMdl->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(effectMdl->omObj1->model[0], 0x1800);
    func_8001C448_main(effectMdl->omObj1->model[0]);
    Hu3DModelScaleSet(effectMdl->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&effectMdl->coords, &MBPlayerGet(CUR_PLAYER)->player_obj->coords);
    MBModelTempAllocFree(effectMdl);
    MBModelDispOff(effectMdl);
    HuSprAttrSet(mbItemCursorGrpId, 0, 0x8000U);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0);
    MBStatusItemPosGet(system->current_player_index, MBItemSelNoGet(), &iconX, &iconY);
    func_80054904_main(watchGrp, 0, iconX, iconY);
    destPos[0] = 160.0f;
    destPos[1] = 76.0f;
    HuAudFXPlay(0x145);
    MB3Ev_After5ItemMove(watchGrp, 0x1E, destPos);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
    MBItemRemoveEmpty(system->current_player_index);
    MBStatusShrink(CUR_PLAYER);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(CUR_PLAYER);
    HuPrcSleep(0x1E);
    destPos[0] = 203.0f;
    destPos[1] = 44.0f;
    MB3Ev_After5ItemMove(watchGrp, 0xA, destPos);
    proc = omAddPrcObj(MB3Ev_After5LineShow, 0x4002U, 0, 0);
    proc->user_data = NULL;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[0] -= 76.0f;
    HuAudFXPlay(0x14D);
    MB3Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    proc = omAddPrcObj(MB3Ev_After5LineShow, 0x4002U, 0, 0);
    proc->user_data = (void *)1;
    HuPrcChildLink(HuPrcCurrentGet(), proc);
    destPos[1] += 64.0f;
    HuAudFXPlay(0x14D);
    MB3Ev_After5ItemMove(watchGrp, 0xA, destPos);
    HuPrcChildWait();
    HuPrcSleep(0xA);
    HuAudFXPlay(0x14E);
    MBStatusSprPosGet((s16)watchGrp, 0, &startX, &startY);
    for (angle = 0.0f, shownF = 0; angle < 90.0f; angle += 3.6f) {
        func_80054904_main(watchGrp, 0, ((cosdf((2.0f * angle) + 270.0f) * 80.0f) + startX), (((1.0f - cosdf(angle)) * 90.0f) + startY));
        if (!(angle > 54.0f)) {
            passedF = 0;
        } else {
            passedF = 1;
        }
        temp = passedF != 0;
        if (temp && shownF == 0) {
            shownF = 1;
            proc = omAddPrcObj(MB3Ev_After5LineShow, 0x4002U, 0, 0);
            proc->user_data = (void *)2;
            HuPrcChildLink(HuPrcCurrentGet(), proc);
        }
        HuPrcVSleep();
    }

    endX = (s16)(s32)((cosdf(450.0f) * 80.0f) + startX);
    func_80054904_main(watchGrp, 0, endX, (((1.0f - cosdf(90.0f)) * 90.0f) + startY));

    for (j = 255; j > 0; j -= 0x19, HuPrcVSleep()) {
        func_80055458_main(watchGrp, 0, j);
    }

    HuSprGrpKill(watchGrp);
    HuSprKill(watchSpr);
    HuPrcChildWait();

    for (i = 0; i < 3; i++) {
        HuSprAttrSet(mb3_After5GrpId[i], 0, 0x8000);
    }

    HuSprAttrReset(mb3_After5GrpId[3], 0, 0x8000U);
    func_80055458_main(mb3_After5GrpId[3], 0, 0xFFU);
    func_80054904_main(mb3_After5GrpId[3], 0, 0xA0, 0x78);
    HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB3Ev_After5NumFade, 0x4002U, 0, 0));
    effectState = 0;
    omAddPrcObj(MB3Ev_After5Effect, 0x4002U, 0, 0)->user_data = &effectState;
    HuPrcChildWait();
    HuAudFXPlay(0x14F);
    vib = MBPlayerVibrateObjCreate(-1, 4, 5);

    for (i = 0; i <= 2880; i += 50) {
        scale = (sindf(i) / 2.0f) + 1.0f;
        HuSprScaleSet(mb3_After5GrpId[3], 0, scale, (sindf(i) / 3.0f) + 1.0f);
        if (i >= (2880 / 2 + 1)) {
            effectState = 1;
        }
        HuPrcVSleep();
    }

    HuAudFXPlay(0x129);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreateOut(0xB, 0x32);
    MBPlayerVibrateObjKill(vib);

    for (angle = 0.0f; WipeStatGet() != 0; angle += 0.1f) {
        HuSprScaleSet(mb3_After5GrpId[3], 0, angle, angle);
        HuPrcVSleep();
    }

    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    effectState = 2;
    for (i = 0; i < 4; i++) {
        HuSprGrpKill(mb3_After5GrpId[i]);
        HuSprKill(numSpr[i]);
    }

    WipeCreateIn(0xB, 0x5A);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }

    MBDlgResultWinExec(0x3A23);
    GwSystem.wackyWatchUsedState = 2;
}

// Shared junction logic: shows the choices for the space arrived from and moves the player.
void MB3Ev_BranchMain(SpaceTriple *masu, s32 *linkTbl, void **comTrees) {
    BranchPair *links = (BranchPair *)linkTbl;
    DecisionTreeNonLeafNode **trees = (DecisionTreeNonLeafNode **)comTrees;
    GW_PLAYER *player;
    UnkEA790Struct *win;
    BranchLink *link;
    s32 fromMasu;
    s32 sel;
    s32 count;
    s32 row;
    s32 col;
    s32 i;
    s16 *choiceTbl;
    DecisionTreeNonLeafNode **tree;

    link = links[0];
    tree = trees;
    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB3_BranchHelpStart();
    player = MBPlayerGet(GwSystem.current_player_index);
    fromMasu = MBMasuLinkMasuIdGet(player->blink, player->bidx);

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 2; col++) {
            if (masu[row][col] == fromMasu) {
                break;
            }
        }
        if (col == 2) {
            break;
        }
    }

    choiceTbl = masu[row];
    link += row * 2;
    win = func_800D76A0_shared_board(GwSystem.current_player_index, choiceTbl);
    func_800D742C_shared_board(win, GwSystem.current_player_index, 0);

    if (MBPlayerComCheck(-1)) {
        count = MBComTreeExec(tree[row]);
        for (i = 0; i < count; i++) {
            func_800D7250_shared_board(win, -2);
        }
        func_800D7250_shared_board(win, -4);
    }

    sel = func_800D7518_shared_board(win);
    func_800D6CA0_shared_board(win);
    MB3_BranchHelpEnd();

    if (sel) {
        link++;
    }

    MBMoveNextMasuSet(-1, link->link, link->idx);
    switch (link->rev) {
        case 0:
            player->rev &= ~1;
            break;
        case 1:
            player->rev |= 1;
            break;
    }
}

// Removes one player's circling mushroom icon.
void MB3_KinokoIconKill(s32 playerNo) {
    if (mb3_KinokoIconObj[playerNo] != NULL) {
        omDelObj(mb3_KinokoIconObj[playerNo]);
        mb3_KinokoIconObj[playerNo] = NULL;
    }
    if (mb3_KinokoIconMdl[playerNo] != NULL) {
        MBModelKill(mb3_KinokoIconMdl[playerNo]);
        mb3_KinokoIconMdl[playerNo] = NULL;
    }
}

// Deletes the objects that move the mushroom icons.
void MB3_KinokoIconObjKillAll(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (mb3_KinokoIconObj[i] != NULL) {
            omDelObj(mb3_KinokoIconObj[i]);
            mb3_KinokoIconObj[i] = NULL;
        }
    }
}

// Keeps a mushroom icon circling its player.
void MB3_KinokoIconUpdate(omObjData *obj) {
    GW_PLAYER *player;
    Object *model;
    s32 playerNo;

    playerNo = obj->work[0];

    if ((GwSystem.current_player_index == 4) && (obj->work[2] == 0)) {
        if (obj->work[1] == 0) {
            obj->work[1] = 0x28;
            return;
        }
        obj->work[1]--;
        if (obj->work[1] != 0) {
            return;
        }
        obj->work[2] = 1;
    }

    player = MBPlayerGet(playerNo);
    model = mb3_KinokoIconMdl[playerNo];
    HuVecCopy3F(&model->coords, &player->player_obj->coords);
    model->velocity.x = player->player_obj->velocity.x + 20.0f;
    HuVecCopy3F(&model->rot, &player->player_obj->rot);
    model->coords.x += sindf(obj->rot.x) * obj->trans.x;
    model->coords.z += cosdf(obj->rot.x) * obj->trans.x;

    obj->rot.x += 5.0f;
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->trans.x <= 5.0f) {
        obj->trans.x += 0.25f;
    }

    if (player->player_obj->flags & 8) {
        func_800D9A40_shared_board(model);
    } else {
        MBModelDispOff(model);
    }
}

// Creates or re-shows a player's mushroom icon of the given type.
void MB3_KinokoIconCreate(s32 playerNo, s32 type) {
    GW_PLAYER *player;
    Object *obj;
    s32 modelId;

    player = MBPlayerGet(playerNo);

    if (mb3_KinokoIconMdl[playerNo] == NULL) {
        switch (type) {
            case 0:
                modelId = 0x3F;
                break;
            case 1:
                modelId = 0x40;
                break;
            case 2:
                modelId = 0x41;
                break;
            default:
                modelId = 0x42;
                break;
        }

        obj = MBModelCreate(modelId, NULL);
        MBModelTempAllocFree(obj);
        mb3_KinokoIconMdl[playerNo] = obj;
        obj->flags |= 2;
        HuVecCopy3F(&obj->coords, &player->player_obj->coords);
        obj->velocity.x = 20.0f;
        MBVecForwardSet(&obj->rot);
    } else {
        func_800D9A40_shared_board(mb3_KinokoIconMdl[playerNo]);
    }
}

// Starts the circling movement for a player's icon.
void MB3_KinokoIconOrbitStart(u32 playerNo) {
    omObjData *icon = omAddObj(0x3FFF, 0, 0, -1, MB3_KinokoIconUpdate);

    mb3_KinokoIconObj[playerNo] = icon;
    icon->work[0] = playerNo;
    mb3_KinokoIconObj[playerNo]->work[1] = 0;
    mb3_KinokoIconObj[playerNo]->work[2] = 0;
    mb3_KinokoIconObj[playerNo]->rot.x = MBRand(360.0f);
    mb3_KinokoIconObj[playerNo]->trans.x = 0.0f;
}

// Recreates the icons from each player's status flags.
void MB3_KinokoIconInitAll(void) {
    s32 type;
    s32 i;

    for (i = 0; i < 4; i++) {
        mb3_KinokoIconObj[i] = 0;
        mb3_KinokoIconMdl[i] = 0;

        if (MBPlayerGet(i)->rev & 2) {
            type = 0;
        } else {
            type = -1;
        }

        if (MBPlayerGet(i)->rev & 4) {
            type = 1;
        }
        if (MBPlayerGet(i)->rev & 0x20) {
            type = 2;
        }
        if (MBPlayerGet(i)->rev & 0x40) {
            type = 3;
        }
        if (type != -1) {
            MB3_KinokoIconCreate(i, type);
            MB3_KinokoIconOrbitStart(i);
        }
    }

    func_800F8D54_shared_board(&MB3_KinokoIconObjKillAll);
}

// At turn start, announces a pending poison mushroom effect and clears it.
void MB3Ev_NKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    f32 scale;

    if ((((*slowDiceFlags >> loc->current_player_index) & 1))) {
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        if ((player->rev & 0x20) || ((player->rev & 8) && !(player->rev & 2))) {
            MBDlgWinExec(-1, 0x4219);
        } else {
            MBDlgWinExec(-1, 0x3A07);
        }

        if (player->rev & 2) {
            if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB3_KinokoIconKill(loc->current_player_index);
        }
        if (player->rev & 8) {
            if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB3_KinokoIconKill(loc->current_player_index);
        }
        player->rev &= 0xD5;
    }
}

// If the player has status flag 8 (another slow dice effect), ends it with its message.
void MB3Ev_ItemKoopaNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    s16 *slowDiceFlags = &loc->slow_dice_flags;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 8) {
        func_800DCA64_shared_board(loc->current_player_index);
        GWBoardFlagSet(0x10);
        *slowDiceFlags &= ~(1 << loc->current_player_index);
        MBDlgWinExec(-1, 0x4219);
        if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB3_KinokoIconKill(loc->current_player_index);
        player->rev &= 0xD7;
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Stops a controller rumble after one second.
void MB3_VibrateKillProc() {
    void *data;
    s32 i;

    i = 0x3C;
    data = HuPrcCurrentGet()->user_data;

    while (i != 0) {
        HuPrcVSleep();
        i--;
    }

    MBPlayerVibrateObjKill(data);
    omDelPrcObj(NULL);
}

// Poison Mushroom: gives a chosen player slow dice.
void MB3Ev_ItemNKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    UnkVibrateProcess *vib;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB3_ChoiceGet(2, mb3_ComNKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    GwSystem.slow_dice_flags |= 1 << targetPlayer;
    player = MBPlayerGet(targetPlayer);

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }

    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);
    MBStatusShrink(-1);
    MBStatusItemDispSetAll(0);
    MBStatusGrow(-1);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB3_KinokoIconKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 2;
    MB3_KinokoIconCreate(targetPlayer, 0);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    MB3_KinokoIconOrbitStart(targetPlayer);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    omAddPrcObj(MB3_VibrateKillProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (player->rev & 0x80) {
        MBDlgWinExec(-1, 0x3A09);
    }
    MBDlgWinExec(-1, 0x3A06);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        GWBoardFlagSet(0x10);
        MBDlgWinExec(-1, 0x3A07);
        for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
            HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, scale, scale, scale);
            HuPrcVSleep();
        }
        HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, 0.0f, 0.0f, 0.0f);
        MB3_KinokoIconKill(loc->current_player_index);
        func_800DCA64_shared_board(GwSystem.current_player_index);
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(GwSystem.current_player_index);
        HuPrcSleep(0xF);
        GwSystem.slow_dice_flags &= ~(1 << GwSystem.current_player_index);
        player->rev &= ~2;
    }
}

// At turn start, announces a pending reverse effect and clears it.
void MB3Ev_RKinokoTurnStart(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x80) {
        if ((player->rev & 0x40) || ((player->rev & 0x10) && !(player->rev & 4))) {
            MBDlgWinExec(-1, 0x421C);
        } else {
            MBDlgWinExec(-1, 0x3A03);
        }
        if (player->rev & 4) {
            if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB3_KinokoIconKill(loc->current_player_index);
        }
        if (player->rev & 0x10) {
            if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
                for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                    HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                    HuPrcVSleep();
                }
            }
            MB3_KinokoIconKill(loc->current_player_index);
        }
        player->rev &= 0xAB;
    }
}

// If the player has status flag 0x10 (another reverse effect), ends it with its message.
void MB3Ev_ItemKoopaRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    f32 scale;

    if (player->rev & 0x10) {
        func_800DCA64_shared_board(loc->current_player_index);
        MBDlgWinExec(-1, 0x421C);
        if (mb3_KinokoIconMdl[loc->current_player_index] != NULL) {
            for (scale = 1.0f; scale >= 0.0f; scale -= 0.08f) {
                HuVecCopyXYZ(&mb3_KinokoIconMdl[loc->current_player_index]->scale, scale, scale, scale);
                HuPrcVSleep();
            }
        }
        MB3_KinokoIconKill(loc->current_player_index);
        player->rev &= 0xAF;
        MBPlayerVibrate(-1, 2);
        func_800DC128_shared_board(loc->current_player_index);
        HuPrcSleep(0xF);
    }
}

// Reverse Mushroom: makes a chosen player walk backwards.
void MB3Ev_ItemRKinoko(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player;
    s32 choice;
    s16 targetPlayer;
    s16 previousPlayer;
    f32 scale;
    f32 hudScale;
    UnkVibrateProcess *vib;

    MBDlgWinInsertCreate(-1, 0x5C01, GwPlayer[0].chr + 0x1C00, GwPlayer[1].chr + 0x1C00,
                         GwPlayer[2].chr + 0x1C00, GwPlayer[3].chr + 0x1C00, 0);
    choice = MB3_ChoiceGet(2, mb3_ComRKinokoTarget);
    MBDlgWinClose();
    MBDlgWinKill();

    if (choice >= MB_MAX_PLAYERS) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else if (choice < 0) {
        targetPlayer = func_800EF0D8_shared_board(0);
    } else {
        targetPlayer = choice;
    }

    player = MBPlayerGet(targetPlayer);
    player->rev |= 0x80;

    for (scale = 1.0f, hudScale = 1.0f; scale > 0.0f;) {
        scale -= 0.1f;
        hudScale += 0.07f;
        MBStatusItemScaleSet(loc->current_player_index, MBItemSelNoGet(), scale, hudScale);
        HuPrcVSleep();
    }
    MBStatusItemTPLvlSet(loc->current_player_index, MBItemSelNoGet(), 0);

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&player->player_obj->coords);
        MBCameraPos3DSet(&player->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        D_800A12D8_main = 1;
        HuPrcSleep(0x10);
    }

    MB3_KinokoIconKill(targetPlayer);
    player->rev = (player->rev & 0x99) | 4;
    MBPlayerVibrate(targetPlayer, 3);
    MB3_KinokoIconCreate(targetPlayer, 1);
    for (scale = 0.0f; scale <= 1.0f; scale += 0.08f) {
        HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    HuVecCopyXYZ(&mb3_KinokoIconMdl[targetPlayer]->scale, 1.0f, 1.0f, 1.0f);

    if (targetPlayer == loc->current_player_index) {
        MBPlayerMotionSet(targetPlayer, 4, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, 4, 2);
    }
    CharFXPlay(0x286, GwPlayer[targetPlayer].chr);
    vib = MBPlayerVibrateObjCreate(targetPlayer, 1, 5);
    MB3_KinokoIconOrbitStart(targetPlayer);
    omAddPrcObj(MB3_VibrateKillProc, 0x4002, 0, 0)->user_data = vib;
    HuPrcSleep(0x14);

    previousPlayer = loc->current_player_index;
    loc->current_player_index = targetPlayer;
    if (((previousPlayer == targetPlayer) && (func_800DEB2C_shared_board(previousPlayer) == 3)) ||
        ((GwSystem.slow_dice_flags >> targetPlayer) & 1)) {
        MBDlgWinExec(-1, 0x3A05);
    }
    MBDlgWinExec(-1, 0x3A02);
    loc->current_player_index = previousPlayer;
    if (targetPlayer == (s8)previousPlayer) {
        MBPlayerMotionSet(-1, -1, 2);
    } else {
        MBMotionSet(MBPlayerGet(targetPlayer)->player_obj, -1, 2);
        D_800A12D8_main = 0;
    }

    if (targetPlayer != loc->current_player_index) {
        WipeCreateOut(0, 0x10);
        HuPrcSleep(0x10);
        MBCameraFocusModeSet(1);
        MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
        HuPrcVSleep();
        WipeCreateIn(0, 0x10);
        HuPrcSleep(0x10);
    }

    if (targetPlayer == loc->current_player_index) {
        MB3Ev_RKinokoTurnStart();
    }
}

// Plunder Chest: takes a random item from a chosen player.
void MB3Ev_ItemRobBox(void) {
    char playerNames[4][16];
    u8 choices[16];
    Object *chest;
    Process *process;
    GW_SYSTEM *system = &GwSystem;
    s32 targetPlayer = 0;
    s32 itemSlot;
    s32 i;
    f32 angle;
    u32 *motion;

    MB3_ItemUseIn();
    chest = MBModelCreate(0x21, NULL);
    Hu3DModelScaleSet(chest->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&chest->coords, &MBPlayerGet(-1)->player_obj->coords);
    func_8001C814_main(chest->omObj1->model[0], 2, 1);
    chest->velocity.x = 100.0f;
    HuAudFXPlay(0x142);
    while (chest->velocity.x > 30.0f) {
        chest->velocity.x -= 1.0f;
        HuPrcVSleep();
    }

    if (targetPlayer != 0) {
        for (i = 0; i < 1081; i += 30) {
            angle = sindf((f32)i) / 2.0f + 1.0f;
            HuVecCopyXYZ(&chest->scale, angle, sindf((f32)i) / 2.0f + 1.0f,
                         sindf((f32)i) / 2.0f + 1.0f);
            HuPrcVSleep();
        }
    }

    HuAudFXPlay(0x149);
    func_8001C814_main(chest->omObj1->model[0], 1, 0);
    HuPrcSleep(20);

    for (i = 0; i < 4; i++) {
        if (GwSystem.current_player_index == i) {
            playerNames[i][0] = 1;
            choices[i] = 0;
        } else {
            playerNames[i][0] = 8;
            choices[i] = 1;
        }
        func_800E2260_shared_board(i, &playerNames[i][1]);
    }
    choices[4] = 1;
    choices[5] = 1;
    MBDlgWinInsertCreate(-1, 0x5C01, (s32)playerNames[0], (s32)playerNames[1], (s32)playerNames[2],
                         (s32)playerNames[3], 0);
    targetPlayer = MB3_ComTargetPlayerChoice(choices, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    if (targetPlayer == 4) {
        targetPlayer = func_800EF0D8_shared_board(1);
    }

    if (GwPlayer[targetPlayer].itemNo[0] == -1) {
        MBPlayerMotionSet(-1, 3, 0);
        func_8004ACE0_main(0x286, system->current_player_index);
        HuPrcSleep(60);
        func_800E2260_shared_board(targetPlayer, playerNames[0]);
        MBWinInsertOpen(0x3A0F, playerNames[0], 0, 0, 0, 0);
        func_800EC3C0_shared_board(system->current_player_index);
        func_800EC3E4_shared_board();
        func_800F2388_shared_board(-1, -1, 0, 10, 2);
        MBModelKill(chest);
        GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] = -1;
        MBItemRemoveEmpty(system->current_player_index);
        return;
    }

    itemSlot = MBItemFindEmpty(targetPlayer);
    if (itemSlot == -1) {
        itemSlot = 3;
    }
    itemSlot = MBRand((f32)itemSlot);
    GwPlayer[system->current_player_index].itemNo[MBItemSelNoGet()] =
        GwPlayer[targetPlayer].itemNo[itemSlot];
    GwPlayer[targetPlayer].itemNo[itemSlot] = -1;
    MBItemRemoveEmpty(targetPlayer);
    MBPlayerVibrate((s16)targetPlayer, 3);
    if (MBItemSelNoGet() == itemSlot) {
        MBStatusItemTPLvlSet(targetPlayer, MBItemSelNoGet(), 0);
    }
    MBStatusItemSprKill(-1);
    MBStatusItemPosSet(system->current_player_index, MBItemSelNoGet(),
                       mb3_RobItemSrcPos[system->current_player_index].x,
                       mb3_RobItemSrcPos[system->current_player_index].y);
    MBStatusItemTPLvlSet(system->current_player_index, MBItemSelNoGet(), 0x100);
    MBStatusItemTPLvlSet(targetPlayer, itemSlot, 0);
    MBStatusItemPriSet(system->current_player_index, MBItemSelNoGet(), 0x4786);
    process = HuPrcCurrentGet();
    HuPrcChildLink(process,
                   MB3Ev_ItemMoveCreate(-1,
                                     mb3_RobItemSrcPos[system->current_player_index].x,
                                     mb3_RobItemSrcPos[system->current_player_index].y,
                                     mb3_RobItemDestPos[system->current_player_index].x,
                                     mb3_RobItemDestPos[system->current_player_index].y, 5));
    HuPrcChildWait();
    func_8004ACE0_main(0x274, system->current_player_index);
    MBPlayerMotionLoad(system->current_player_index, 5, 0x31);
    MBPlayerMotionSet(-1, 5, 0);
    HuPrcSleep(50);
    func_800F2388_shared_board(system->current_player_index, -1, 0, 10, 2);
    HuPrcSleep(11);
    motion = D_80101734_shared_board[0];
    for (i = 6; i != 0; i--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    MBModelKill(chest);
    MBDlgWinInsertCreate(-1, 0x3A0D, GwPlayer[targetPlayer].chr + 0x1C00,
                         GwPlayer[system->current_player_index].chr + 0x1C00, 0, 0, 0);
    MBDlgWinClose();
    MBDlgWinKill();
    MB3_ItemCursorToStatus();
}

extern s32 mb3ev_JumpGuideState[4];

// Process for the on-screen guide during the jump event. It shows the stage the player is at.
void MB3Ev_JumpGuideSpr(void) {
    s32 spr[3][4];
    s32 base;
    s32 num;
    s32 grp;
    Process *proc;
    Unk3 *help;
    void *data;
    s32 cgrp;
    f32 f;
    f32 angle;
    f32 step;
    s32 i;
    s32 j;
    s32 count;
    s32 flag;
    s32 done;
    s32 alpha;

    i = 0;
    proc = HuPrcCurrentGet();
    data = DataRead(0x1300F7);
    base = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300F8);
    spr[0][0] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FB);
    spr[0][1] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300F9);
    spr[0][2] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FA);
    spr[0][3] = func_80055810_main(data);
    DataClose(data);
    data = DataRead(0x1300FC);
    num = func_80055810_main(data);
    DataClose(data);
    do {
        data = DataRead((GwPlayer[i].chr + 8) | 0x210000);
        spr[1][i] = func_80055810_main(data);
        DataClose(data);
        i++;
    } while (i < 4);

    grp = HuSprGrpCreate(1, 5);
    func_80055024_main(grp, 0, base, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    func_80054904_main(grp, 0, 0xA0, 0x5A);

    f = 0.0f;
    step = 30.0f;
    count = 0;
    flag = 0;
    while (TRUE) {
        if (f >= 90.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (f >= 180.0f && f <= 360.0f) {
            HuSprAttrSet(grp, 0, 2);
        } else {
            HuSprAttrReset(grp, 0, 2);
        }
        angle = f;
        if (f >= 180.0f) {
            angle = f - 180.0f;
        }
        HuSprScaleSet(grp, 0, 1.0f, sindf(angle));
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprAttrReset(grp, 0, 2);
    HuSprScaleSet(grp, 0, 1.0f, 1.0f);

    help = func_800E210C_shared_board(0x14, 0xA0, 1);
    for (i = 0; i < 4; i++) {
        cgrp = spr[2][i] = HuSprGrpCreate(6, 5);
        func_80055024_main(cgrp, 0, num, 0);
        func_800550F4_main(cgrp, 0, 0);
        HuSprAttrReset(cgrp, 0, 0xFFFF);
        if (mb3ev_JumpGuideState[i] != 0) {
            HuSprAttrSet(cgrp, 0, 8);
        } else {
            HuSprAttrSet(cgrp, 0, 0x8000);
        }
        HuSprPriSet(cgrp, 0, 0x1000);
        func_800554C4_main(cgrp, 0, -1);
        func_80055024_main(cgrp, 1, spr[1][i], 0);
        func_800550F4_main(cgrp, 1, 0);
        HuSprAttrReset(cgrp, 1, 0xFFFF);
        if (mb3ev_JumpGuideState[i] != 0) {
            HuSprAttrSet(cgrp, 1, 8);
        } else {
            HuSprAttrSet(cgrp, 1, 0x8000);
        }
        HuSprPriSet(cgrp, 1, 0x1000);
        func_80054904_main(cgrp, 1, 0, -9);
        func_800554C4_main(cgrp, 1, 0);
        for (j = 0; j < 4; j++) {
            func_80055024_main(cgrp, j + 2, spr[0][j], 0);
            func_800550F4_main(cgrp, j + 2, 1);
            HuSprAttrReset(cgrp, j + 2, 0xFFFF);
            if (mb3ev_JumpGuideState[i] == j + 1) {
                HuSprAttrSet(cgrp, j + 2, 8);
            } else {
                HuSprAttrSet(cgrp, j + 2, 0x8000);
            }
            HuSprPriSet(cgrp, j + 2, 0x1000);
            func_80054904_main(cgrp, j + 2, 0, 9);
            func_800554C4_main(cgrp, j + 2, 0);
        }
        func_80054904_main(cgrp, 0, i * 70 + 55, 200);
    }
    HuPrcSleep(20);

    f = 90.0f;
    count = 0;
    done = 0;
    flag = 0;
    alpha = 255;
    while (TRUE) {
        if (f >= 360.0f && flag == 0) {
            flag = 1;
            count++;
        }
        if (f >= 360.0f) {
            flag = 0;
            f -= 360.0f;
        }
        if (done == 0 && count != 0) {
            if (f >= 90.0f && f < 180.0f) {
                done = 1;
            }
        }
        if (done != 0) {
            alpha -= 21;
            if (alpha <= 0) {
                alpha = 0;
            }
        }
        func_80055458_main(grp, 0, alpha);
        if (count >= 2) {
            break;
        }
        HuPrcVSleep();
        f += step;
    }
    HuSprScaleSet(grp, 0, 1.0f, 0.0f);
    HuSprGrpKill(grp);
    HuSprKill(base);
    proc->user_data = (void *)1;

    i = 0;
    while (TRUE) {
        switch (mb3ev_JumpGuideState[i]) {
            case 0:
                for (j = 0; j < 6; j++) {
                    HuSprAttrSet(spr[2][i], j, 0x8000);
                }
                break;
            case 1:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 2, 0x8000);
                break;
            case 2:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 3, 0x8000);
                break;
            case 3:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 4, 0x8000);
                break;
            case 4:
                for (j = 0; j < 6; j++) {
                    HuSprAttrReset(spr[2][i], j, 0x8000);
                }
                for (j = 0; j < 4; j++) {
                    HuSprAttrSet(spr[2][i], j + 2, 0x8000);
                }
                HuSprAttrReset(spr[2][i], 5, 0x8000);
                break;
            default:
                goto end;
        }
        i++;
        if (i >= 4) {
            i = 0;
            HuPrcVSleep();
        }
    }
end:
    MBHelpWinKill(help);
    HuSprKill(num);
    for (i = 0; i < 4; i++) {
        HuSprKill(spr[0][i]);
        HuSprKill(spr[1][i]);
        HuSprGrpKill(spr[2][i]);
    }
    omDelPrcObj(NULL);
}

// Scrolls the texture of the first sand hole model.
void MB3Ev_SandHoleScroll1(omObjData *obj) {
    func_8001E888_main(mb3ev_SandHoleMdl->omObj1->model[0], 0.0f, obj->trans.x, 64, 64, "R3-cyl4", 0);
    obj->trans.x += 1.0f;
    if (obj->trans.x >= 64.0f) {
        obj->trans.x -= 64.0f;
    }
    if (obj->trans.y >= 64.0f) {
        obj->trans.y -= 64.0f;
    }
    if (obj->trans.x <= -64.0f) {
        obj->trans.x += 64.0f;
    }
    if (obj->trans.y <= -64.0f) {
        obj->trans.y += 64.0f;
    }
}

// Scrolls the texture of the second sand hole model.
void MB3Ev_SandHoleScroll2(omObjData *obj) {
    func_8001E888_main(mb3ev_SandHoleMdl->omObj1->model[0], 0.0f, obj->trans.x, 64, 64, "R3-cyl5_2", 0);
    obj->trans.x += 1.0f;
    if (obj->trans.x >= 64.0f) {
        obj->trans.x -= 64.0f;
    }
    if (obj->trans.y >= 64.0f) {
        obj->trans.y -= 64.0f;
    }
    if (obj->trans.x <= -64.0f) {
        obj->trans.x += 64.0f;
    }
    if (obj->trans.y <= -64.0f) {
        obj->trans.y += 64.0f;
    }
}

// Creates the two objects that are jumped over, then idles.
void MB3Ev_JumpObjMain(void) {
    Object *obj;

    obj = MBModelCreate(0x4A, NULL);
    mb3ev_JumpObj1Mdl = obj;
    MBModelTempAllocFree(obj);
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x85)->coords);
    obj = MBModelCreate(0x4B, NULL);
    mb3ev_JumpObj2Mdl = obj;
    MBModelTempAllocFree(obj);
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x87)->coords);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Makes a jump object pulse and wobble after a failed jump.
void MB3Ev_JumpObjHit(void) {
    Object *obj;
    omObjData *model;
    f32 angle;
    f32 scale;
    f32 amp;
    s32 count;

    if (HuPrcCurrentGet()->user_data == NULL) {
        obj = mb3ev_JumpObj1Mdl;
    } else {
        obj = mb3ev_JumpObj2Mdl;
    }
    angle = 0.0f;
    scale = 1.0f;
    do {
        HuVecCopyXYZ(&obj->scale, scale, scale, scale);
        scale = sindf(angle) * 0.3f + 1.0f;
        HuPrcVSleep();
        angle += 22.5f;
    } while (angle < 90.0f);
    count = 0;
    model = obj->omObj1;
    model->rot.z = 0.0f;
    angle = model->rot.z;
    amp = 5.0f;
    do {
        obj->omObj1->rot.z = sindf(angle) * amp;
        if (angle > 360.0f) {
            count++;
            angle -= 360.0f;
            amp -= 1.0f;
        }
        HuPrcVSleep();
        angle += 45.0f;
    } while (count < 4);
    obj->omObj1->rot.z = 0.0f;
    omDelPrcObj(NULL);
}

extern s32 mb3ev_Jump1Choice[];
extern s32 mb3ev_Jump2Choice[];
extern s32 mb3ev_JumpStartChoice[];

#define W03_STEP(obj, dir)                              \
    (obj)->coords.x = (dir).x * 2.0f + (obj)->coords.x; \
    (obj)->coords.z = (dir).z * 2.0f + (obj)->coords.z

// The timed jump event: press A near each object, or be thrown to another part of the board.
void MB3Ev_Jump(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    Object *obj = player->player_obj;
    Vec dir;
    Vec pos;
    SpaceData *space;
    Process *process;
    void *vib;
    u32 *motion;
    s32 comFirst;
    s32 comSecond;
    s32 second;
    s32 state;
    s32 win;
    s32 count;
    s32 presses;
    s32 i;
    s32 n;

    mbItemBtnF = 0;
    MBStatusHideAll();
    func_800DBEC0_shared_board(system->current_player_index);
    MBPlayerMotionSet(-1, -1, 2);
    comFirst = MBComTreeExec(mb3ev_Jump1ComTree);
    comSecond = MBComTreeExec(mb3ev_Jump2ComTree);
    func_800E6FCC_shared_board();
    func_800ED20C_shared_board(system->current_player_index, 10, 0x85);
    MBPlayerMotionSet(-1, 0, 2);
    space = MBMasuGet(0x85);
    HuVecCopy3F(&pos, &obj->coords);
    HuVecSubtract(&dir, &space->coords, &obj->coords);
    MBVecNormalize(&dir);
    pos.x -= dir.x * 20.0f;
    pos.z -= dir.z * 20.0f;
    process = func_800ED75C_shared_board(&obj->coords, &pos, &obj->coords, 2.0f);
    HuPrcChildLink(HuPrcCurrentGet(), process);
    HuPrcChildWait();
    MBPlayerMotionSet(-1, -1, 2);

    for (i = 0; i < 4; i++) {
        mb3ev_JumpGuideState[i] = 0;
    }
    mb3ev_JumpGuideProc = omAddPrcObj(MB3Ev_JumpGuideSpr, 0x4800, 0, 0);
    while (mb3ev_JumpGuideProc->user_data == NULL) {
        HuPrcVSleep();
    }
    mb3ev_JumpGuideState[system->current_player_index] = 1;
    MBPlayerMotionSet(-1, 1, 2);
    MBVecDirGet(&obj->coords, &MBMasuGet(0x73)->coords, &obj->rot);

    i = 0;
    second = 0;
    while (TRUE) {
        W03_STEP(obj, obj->rot);
        if (HuVecDistance(&obj->coords, &mb3ev_JumpObj1Mdl->coords) < 44.0f && i != 2) {
            mb3ev_JumpGuideState[system->current_player_index] = 2;
        }
        if (HuVecDistance(&obj->coords, &mb3ev_JumpObj1Mdl->coords) < 40.0f) {
            if (HuVecDistance(&obj->coords, &mb3ev_JumpObj1Mdl->coords) < 20.0f) {
                break;
            }
            if ((D_800C9520_main[GwPlayer[system->current_player_index].pad] & 0x8000) && i != 2) {
                i = 1;
                break;
            }
            if (MBPlayerComCheck(system->current_player_index) && comFirst == 0) {
                i = 1;
                break;
            }
        } else if (D_800C9520_main[GwPlayer[system->current_player_index].pad] & 0x8000) {
            i = 2;
            mb3ev_JumpGuideState[system->current_player_index] = 4;
        }
        HuPrcVSleep();
    }

    if (i == 1) {
        func_8004ACE0_main(0x3A, system->current_player_index);
        func_8004ACE0_main(0x274, system->current_player_index);
        mb3ev_JumpGuideState[system->current_player_index] = 3;
        MBPlayerMotionSet(-1, 2, 0);
        func_800EE688_shared_board(obj, 7.0f, -0.5f);
        i = 0;
        while (func_800EE694_shared_board(obj)) {
            W03_STEP(obj, obj->rot);
            if (i > 20) {
                mb3ev_JumpGuideState[system->current_player_index] = 1;
            }
            HuPrcVSleep();
            i++;
        }
        func_8004ACE0_main(0x31, system->current_player_index);
        MBPlayerMotionSet(-1, 1, 2);

        i = 0;
        second = 1;
        while (TRUE) {
            W03_STEP(obj, obj->rot);
            if (HuVecDistance(&obj->coords, &mb3ev_JumpObj2Mdl->coords) < 44.0f) {
                mb3ev_JumpGuideState[system->current_player_index] = 2;
            }
            if (HuVecDistance(&obj->coords, &mb3ev_JumpObj2Mdl->coords) < 40.0f) {
                if (HuVecDistance(&obj->coords, &mb3ev_JumpObj2Mdl->coords) < 20.0f) {
                    break;
                }
                if (D_800C9520_main[GwPlayer[system->current_player_index].pad] & 0x8000) {
                    i = 1;
                    break;
                }
                if (MBPlayerComCheck(system->current_player_index) && comSecond == 0) {
                    i = 1;
                    break;
                }
            }
            HuPrcVSleep();
        }

        if (i != 0) {
            func_8004ACE0_main(0x3A, system->current_player_index);
            func_8004ACE0_main(0x274, system->current_player_index);
            mb3ev_JumpGuideState[system->current_player_index] = 3;
            MBPlayerMotionSet(-1, 2, 0);
            func_800EE688_shared_board(obj, 7.0f, -0.5f);
            while (func_800EE694_shared_board(obj)) {
                W03_STEP(obj, obj->rot);
                HuPrcVSleep();
            }
            func_8004ACE0_main(0x31, system->current_player_index);
            MBPlayerMotionSet(-1, 1, 2);
            HuVecCopy3F(&pos, &MBMasuGet(0x73)->coords);
            HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&obj->coords, &pos, &obj->coords, 2.0f));
            HuPrcChildWait();
            MBPlayerMotionSet(-1, -1, 2);
            HuPrcSleep(10);
            mb3ev_JumpGuideState[0] = -1;
            MBStatusShowAll();
            func_800DB884_shared_board(system->current_player_index);
            HuPrcSleep(10);
            mbItemBtnF = 1;
            player->clink = 6;
            player->cidx = 4;
            player->nlink = 6;
            player->nidx = 5;
            player->blink = 6;
            player->bidx = 3;
            if (player->rev & 0x80) {
                MB3_BranchHelpStart();
                win = func_800D76A0_shared_board(system->current_player_index, mb3ev_JumpStartChoice);
                func_800D742C_shared_board(win, system->current_player_index, 0);
                if (MBPlayerComCheck(-1)) {
                    count = MBComTreeExec(mb3ev_JumpStartComTree);
                    for (i = 0; i < count; i++) {
                        func_800D7250_shared_board(win, -2);
                    }
                    func_800D7250_shared_board(win, -4);
                }
                i = func_800D7518_shared_board(win);
                func_800D6CA0_shared_board(win);
                MB3_BranchHelpEnd();
                if (i == 0) {
                    MBMoveNextMasuSet(-1, 6, 3);
                    player->rev |= 1;
                } else {
                    MBMoveNextMasuSet(-1, 6, 5);
                    player->rev &= ~1;
                }
            }
            func_800E6FBC_shared_board();
            omDelPrcObj(NULL);
            return;
        }
    }

    vib = MBPlayerVibrateObjCreate(-1, 2, 5);
    HuAudFXPlay(0x19A);
    func_8004ACE0_main(0x286, system->current_player_index);
    mb3ev_JumpGuideState[system->current_player_index] = 4;
    MBPlayerMotionLoad(system->current_player_index, 5, 0x1A);
    MBPlayerMotionSet(-1, 5, 2);
    if (second == 0) {
        space = MBMasuGet(0x71);
    } else {
        space = MBMasuGet(0x19);
    }
    omAddPrcObj(MB3Ev_JumpObjHit, 0x4800, 0, 0)->user_data = (void *)second;
    MBVecDirGet(&obj->coords, &space->coords, &dir);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            WipeCreateOut(11, 16);
        }
        func_800EE688_shared_board(obj, 7.0f, -0.5f);
        while (func_800EE694_shared_board(obj)) {
            W03_STEP(obj, dir);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x19B);
    }
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    if (second == 0) {
        space = MBMasuGet(0x6F);
    } else {
        space = MBMasuGet(0x19);
    }
    HuVecCopy3F(&dir, &space->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&dir);
    func_800E6FBC_shared_board();
    HuPrcSleep(5);
    HuVecCopyXYZ(&mb3ev_JumpObj1Mdl->scale, 1.0f, 1.0f, 1.0f);
    HuVecCopyXYZ(&mb3ev_JumpObj2Mdl->scale, 1.0f, 1.0f, 1.0f);
    WipeCreateIn(11, 16);
    if (second == 0) {
        HuVecCopyXYZ(&obj->coords, 113.0f, 0.0f, -30.0f);
    } else {
        HuVecCopyXYZ(&obj->coords, -153.0f, 0.0f, -5.0f);
    }
    if (second == 0) {
        player->clink = 11;
        player->cidx = 11;
        player->nlink = 11;
        player->nidx = 11;
        player->blink = 11;
        player->bidx = 10;
    } else {
        player->clink = 5;
        player->cidx = 10;
        player->nlink = 5;
        player->nidx = 11;
        player->blink = 5;
        player->bidx = 9;
    }
    for (i = 0; i < 4; i++) {
        if (i != system->current_player_index) {
            MBPlayerPosFixSet(i, 0x14);
        }
    }
    MBVecDirGet(&obj->coords, &space->coords, &pos);
    for (i = 0; i < 2; i++) {
        func_800EE688_shared_board(obj, 7.0f, -0.5f);
        while (func_800EE694_shared_board(obj)) {
            W03_STEP(obj, pos);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x19B);
    }
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    MBCameraFocusModeSet(1);
    MBPlayerVibrateObjKill(vib);
    mb3ev_JumpGuideState[0] = -1;
    MBPlayerMotionLoad(system->current_player_index, 6, 0xF);
    MBPlayerMotionSet(-1, 6, 0);
    MBPlayerMotionWait(-1);
    MBPlayerMotionSet(-1, -1, 2);
    motion = D_80101734_shared_board[0];
    for (n = 6; n != 0; n--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 5, ((u16 *)motion)[1]);
    motion = D_80101734_shared_board[0];
    for (n = 7; n != 0; n--) {
        motion++;
    }
    MBPlayerMotionLoad(system->current_player_index, 6, ((u16 *)motion)[1]);
    MBStatusShowAll();
    MBDlgResultWinExec(0x700);
    func_800DB884_shared_board(system->current_player_index);
    HuPrcSleep(10);
    mbItemBtnF = 1;

    if (second == 0) {
        if (player->rev & 0x80) {
            MB3_BranchHelpStart();
            win = func_800D76A0_shared_board(system->current_player_index, mb3ev_Jump1Choice);
            func_800D742C_shared_board(win, system->current_player_index, 0);
            if (MBPlayerComCheck(-1)) {
                switch (system->star_spawn_indices[system->current_star_spawn]) {
                    case 6:
                        count = 2;
                        if (GwPlayer[system->current_player_index].coin < 20) {
                            count = 1;
                        }
                        if (GwPlayer[system->current_player_index].coin >= 20 && mbWalkNum >= 2) {
                            count = 2;
                        }
                        break;
                    case 7:
                        count = 2;
                        if (GwPlayer[system->current_player_index].coin < 20) {
                            count = 1;
                        }
                        if (GwPlayer[system->current_player_index].coin >= 20 && mbWalkNum >= 5) {
                            count = 0;
                        }
                        break;
                    default:
                        count = 2;
                        if (GwPlayer[system->current_player_index].coin >= 5 && mbWalkNum >= 4) {
                            count = 1;
                        }
                        break;
                }
                for (i = 0; i < count; i++) {
                    func_800D7250_shared_board(win, -2);
                }
                func_800D7250_shared_board(win, -4);
            }
            i = func_800D7518_shared_board(win);
            func_800D6CA0_shared_board(win);
            MB3_BranchHelpEnd();
            switch (i) {
                case 0:
                    MBMoveNextMasuSet(-1, 1, 0);
                    player->rev &= ~1;
                    break;
                case 1:
                    MBMoveNextMasuSet(-1, 11, 10);
                    player->rev |= 1;
                    break;
                default:
                    MBMoveNextMasuSet(-1, 12, 0);
                    player->rev &= ~1;
                    break;
            }
        } else {
            HuPrcChildLink(HuPrcCurrentGet(), omAddPrcObj(MB3Ev_Branch7, 0x4800, 0, 0));
            HuPrcChildWait();
        }
    } else if (player->rev & 0x80) {
        MB3_BranchHelpStart();
        win = func_800D76A0_shared_board(system->current_player_index, mb3ev_Jump2Choice);
        func_800D742C_shared_board(win, system->current_player_index, 0);
        if (MBPlayerComCheck(-1)) {
            switch (system->star_spawn_indices[system->current_star_spawn]) {
                case 2:
                    presses = 0;
                    break;
                case 1:
                    presses = 2;
                    break;
                default:
                    presses = 1;
                    if (GwPlayer[system->current_player_index].coin < 20) {
                        presses = mbWalkNum == 3;
                    }
                    break;
            }
            for (i = 0; i < presses; i++) {
                func_800D7250_shared_board(win, -2);
            }
            func_800D7250_shared_board(win, -4);
        }
        i = func_800D7518_shared_board(win);
        func_800D6CA0_shared_board(win);
        MB3_BranchHelpEnd();
        switch (i) {
            case 0:
                MBMoveNextMasuSet(-1, 5, 9);
                player->rev |= 1;
                break;
            case 1:
                MBMoveNextMasuSet(-1, 5, 11);
                player->rev &= ~1;
                break;
            default:
                MBMoveNextMasuSet(-1, 6, 9);
                player->rev |= 1;
                break;
        }
    }
    omDelPrcObj(NULL);
}

// Process that lowers one caught player over one second.
void MB3Ev_SandSink(void) {
    s32 i;
    GW_PLAYER *player = MBPlayerGet((s32)HuPrcCurrentGet()->user_data);

    for (i = 0; i < 60; i++) {
        player->player_obj->velocity.x -= 0.41666666f;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Process that launches one player out at the destination.
void MB3Ev_SandWarpOut(void) {
    W03WarpWork *work = HuPrcCurrentGet()->user_data;
    GW_SYSTEM *system = &GwSystem;
    s32 playerNo = work->playerNo;
    GW_PLAYER *player = MBPlayerGet(playerNo);
    SpaceData *dest;
    Object *model;

    if (mb3ev_SandWarpDestMasu == MBMasuGet(0x7F)) {
        dest = MBMasuGet(0x24);
    } else {
        dest = MBMasuGet(0x4E);
    }
    func_8004AC98_main(0x199, system->current_player_index);
    player->player_obj->velocity.x = 0.0f;
    HuVecCopy3F(&player->player_obj->coords, &mb3ev_SandWarpDestMasu->coords);
    model = MBModelCreate(0x36, NULL);
    HuVecCopy3F(&model->coords, &mb3ev_SandWarpDestMasu->coords);
    MBMotionSet(model, -1, 0);
    func_800EE688_shared_board(player->player_obj, 15.0f, -0.1f);
    HuPrcSleep(10);
    player->player_obj->velocity.x = 100.0f;
    HuVecCopy3F(&player->player_obj->coords, &dest->coords);
    player->player_obj->coords.x += mb3ev_SandWarpOfs[mb3ev_SandWarpNum + work->slot].x;
    player->player_obj->coords.z += mb3ev_SandWarpOfs[mb3ev_SandWarpNum + work->slot].y;
    func_800EE688_shared_board(player->player_obj, 0.0f, -1.0f);
    func_800EE6C0_shared_board(player->player_obj);
    MBPlayerVibrate(playerNo, 1);
    MBModelKill(model);
    if (mb3ev_SandWarpDestMasu == MBMasuGet(0x7F)) {
        player->clink = 5;
        player->cidx = 20;
        player->nlink = 5;
        player->nidx = 21;
        player->blink = 5;
        player->bidx = 19;
    } else {
        player->clink = 2;
        player->cidx = 2;
        player->nlink = 2;
        player->nidx = 3;
        player->blink = 2;
        player->bidx = 1;
    }
    omDelPrcObj(NULL);
}

// Process that pushes a player toward the sand hole. Add 4 to the player number for the second hole.
void MB3Ev_SandPull(void) {
    s32 com = 0;
    s32 playerNo = (s32)HuPrcCurrentGet()->user_data;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    SpaceData *space;
    Vec dir;
    f32 speed;

    if (playerNo >= 4) {
        com = 1;
        playerNo -= 4;
    }
    player = MBPlayerGet(playerNo);
    if (com == 0) {
        space = MBMasuGet(0x80);
    } else {
        space = MBMasuGet(0x7F);
    }
    MBPlayerMotionSet(-1, 2, 0);
    func_800EE688_shared_board(player->player_obj, 15.0f, -2.5f);
    func_800EE6C0_shared_board(player->player_obj);
    HuVecSubtract(&dir, &player->player_obj->coords, &space->coords);
    MBVecNormalize(&dir);
    HuVecCopy3F(&player->player_obj->rot, &dir);
    func_8004ACE0_main(0x286, playerNo);
    if (playerNo == system->current_player_index) {
        MBPlayerMotionSet(-1, 1, 2);
        MBPlayerSpeedSet(system->current_player_index, 1.5f);
    } else {
        MBMotionSet(player->player_obj, 1, 2);
        func_8001C92C_main(player->player_obj->omObj1->model[0], 1.5f);
    }
    for (speed = 1.0f; speed > 0.0f; speed -= 0.1f) {
        player->player_obj->coords.x += speed * dir.x;
        player->player_obj->coords.z += speed * dir.z;
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

void MB3Ev_SandHoleScroll1(omObjData *obj);
void MB3Ev_SandHoleScroll2(omObjData *obj);
extern s16 mb3ev_SandHole1EventMasu[];
extern s16 mb3ev_SandHole1Masu[];
extern s16 mb3ev_SandHole2Masu[];

// The ? space event: a sand hole swallows everyone near it and throws them out elsewhere.
void MB3Ev_SandHole(void) {
    Vec focus;
    void *vib[4];
    s32 anim;
    s16 *event;
    s16 *list;
    GW_PLAYER *player;
    SpaceData *space;
    SpaceData *dest;
    Object *effect;
    omObjData *scroll;
    Process *process;
    W03WarpWork *work;
    void *data;
    s32 masu;
    s32 slot;
    s32 i;
    f32 scale;

    mbItemBtnF = 0;
    D_800A12D8_main = 1;
    MBStatusHideAll();
    event = mb3ev_SandHole1EventMasu;
    player = MBPlayerGet(-1);
    /* The outer loop never repeats, but is needed to match. */
    while (*event != -1) {
        for (; *event != -1; event++) {
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *event) {
                break;
            }
        }
        if (*event != -1) {
            break;
        }
    }
    if (*event != -1) {
        mb3ev_SandHoleMdl = MBModelCreate(0x47, NULL);
        space = MBMasuGet(0x80);
        list = mb3ev_SandHole1Masu;
    } else {
        mb3ev_SandHoleMdl = MBModelCreate(0x48, NULL);
        space = MBMasuGet(0x7F);
        list = mb3ev_SandHole2Masu;
    }
    func_8001C954_main(mb3ev_SandHoleMdl->omObj1->model[0]);
    HuVecCopy3F(&mb3ev_SandHoleMdl->coords, &space->coords);
    HuVecCopyXYZ(&mb3ev_SandHoleMdl->scale, 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&focus, &player->player_obj->coords);
    MBCameraFocusModeSet(4);
    MBCameraFocusVecSet(&focus);
    HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&focus, &space->coords, &focus, 10));
    HuPrcChildWait();
    MBCameraFocusModeSet(2);
    MBCameraFocusStaticPosSet(&focus);
    HuPrcSleep(10);
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                vib[i] = MBPlayerVibrateObjCreate(i, 1, 5);
            }
        }
    }
    HuAudFXPlay(0x198);
    if (*event != -1) {
        scroll = omAddObj(0x1000, 0, 0, -1, MB3Ev_SandHoleScroll1);
    } else {
        scroll = omAddObj(0x1000, 0, 0, -1, MB3Ev_SandHoleScroll2);
    }
    scroll->trans.x = 0.0f;
    for (scale = scroll->trans.x; scale < 1.0f; scale += 0.1f) {
        HuVecCopyXYZ(&mb3ev_SandHoleMdl->scale, scale, scale, scale);
        HuPrcVSleep();
    }
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                if (*event != -1) {
                    func_800ED20C_shared_board(i, 10, 0x80);
                } else {
                    func_800ED20C_shared_board(i, 10, 0x7F);
                }
            }
        }
    }
    if (*event != -1) {
        list = mb3ev_SandHole1Masu;
    } else {
        list = mb3ev_SandHole2Masu;
    }
    HuPrcSleep(10);
    effect = MBModelCreate(0x49, NULL);
    HuVecCopy3F(&effect->coords, &space->coords);
    data = DataRead(0x130205);
    anim = (s16)HmfAnimCreate(HmfModelData[effect->omObj1->model[0]].hmf, data, 0, "f_heleye_I8");
    func_80032FC0_main(anim, 0, 0);
    DataClose(data);
    func_8001C258_main(effect->omObj1->model[0], 0x180, 0);
    func_8001C8E4_main(effect->omObj1->model[0], 0x1800);
    func_8001C448_main(effect->omObj1->model[0]);
    HuPrcSleep(12);
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                process = omAddPrcObj(MB3Ev_SandPull, 0x4800, 0, 0);
                if (*event != -1) {
                    process->user_data = (void *)i;
                } else {
                    process->user_data = (void *)(i + 4);
                }
                HuPrcChildLink(HuPrcCurrentGet(), process);
            }
        }
    }
    HuPrcChildWait();
    if (*event != -1) {
        list = mb3ev_SandHole1Masu;
    } else {
        list = mb3ev_SandHole2Masu;
    }
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                HuPrcChildLink(HuPrcCurrentGet(), MBPlayerPosMoveCreate(&player->player_obj->coords, &space->coords, &player->player_obj->coords, 60));
                omAddPrcObj(MB3Ev_SandSink, 0x4800, 0, 0)->user_data = (void *)i;
            }
        }
    }
    HuPrcChildWait();
    if (*event != -1) {
        list = mb3ev_SandHole1Masu;
    } else {
        list = mb3ev_SandHole2Masu;
    }
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                MBPlayerVibrateObjKill(vib[i]);
            }
        }
    }
    WipeCreateOut(11, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    if (*event != -1) {
        mb3ev_SandWarpDestMasu = space = MBMasuGet(0x7F);
        list = mb3ev_SandHole1Masu;
    } else {
        mb3ev_SandWarpDestMasu = space = MBMasuGet(0x80);
        list = mb3ev_SandHole2Masu;
    }
    HuVecCopy3F(&focus, &space->coords);
    MBCameraFocusModeSet(2);
    MBCameraFocusStaticPosSet(&focus);
    omDelObj(scroll);
    func_80033354_main(anim);
    MBModelKill(effect);
    MBModelKill(mb3ev_SandHoleMdl);
    if (*event != -1) {
        masu = 0x24;
        dest = MBMasuGet(0x24);
    } else {
        masu = 0x4E;
        dest = MBMasuGet(0x4E);
    }
    mb3ev_SandWarpNum = 0;
    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == masu) {
            HuVecCopy3F(&player->player_obj->coords, &dest->coords);
            player->player_obj->coords.x += mb3ev_SandWarpOfs[mb3ev_SandWarpNum].x;
            player->player_obj->coords.z += mb3ev_SandWarpOfs[mb3ev_SandWarpNum].y;
            mb3ev_SandWarpNum++;
        }
    }
    MBCameraZoomSet(1.1f);
    HuPrcSleep(5);
    WipeCreateIn(4, 16);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    slot = 0;
    for (; *list != -1; list++) {
        for (i = 0; i < 4; i++) {
            player = MBPlayerGet(i);
            if (MBMasuLinkMasuIdGet(player->clink, player->cidx) == *list) {
                HuVecCopyXYZ(&player->player_obj->rot, 0.0f, 0.0f, 1.0f);
                if (i == GwSystem.current_player_index) {
                    MBPlayerMotionSet(-1, -1, 2);
                } else {
                    MBMotionSet(player->player_obj, -1, 2);
                }
                process = omAddPrcObj(MB3Ev_SandWarpOut, 0x4800, 0, 0x40);
                process->user_data = work = HuMemMemoryAlloc(process->heap, 0x20);
                work->playerNo = i;
                work->slot = slot;
                HuPrcChildLink(HuPrcCurrentGet(), process);
                slot++;
                HuPrcSleep(10);
            }
        }
    }
    HuPrcChildWait();
    MBStatusShowAll();
    if (MBKettouPlayerBitGet(0) != 0) {
        func_800E6FCC_shared_board();
        player = MBPlayerGet(-1);
        MBCameraFocusModeSet(4);
        MBCameraFocusVecSet(&focus);
        HuPrcChildLink(HuPrcCurrentGet(), func_800ED5E0_shared_board(&focus, &player->player_obj->coords, &focus, 2.0f));
        HuPrcChildWait();
        func_800E6FBC_shared_board();
        MBCameraFocusModeSet(2);
        MBCameraFocusStaticPosSet(&focus);
    }
    D_800A12D8_main = 0;
    mbItemBtnF = 1;
    omDelPrcObj(NULL);
}

// Junction before the jump event: take the jump route or walk past.
void MB3Ev_JumpBranch(void) {
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 win;
    s32 choice;
    s32 i;
    s32 count;
    Process *process;

    MBPlayerMotionSet(-1, -1, 2);
    HuPrcVSleep();
    MB3_BranchHelpStart();
    if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4A) {
        win = func_800D76A0_shared_board(system->current_player_index, mb3ev_JumpBranchChoiceA);
    } else {
        win = func_800D76A0_shared_board(system->current_player_index, mb3ev_JumpBranchChoiceB);
    }
    func_800D742C_shared_board(win, system->current_player_index, 0);
    if (MBPlayerComCheck(-1) != 0) {
        if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4A) {
            count = MBComTreeExec(mb3ev_JumpBranchComTreeA);
        } else {
            count = MBComTreeExec(mb3ev_JumpBranchComTreeB);
        }
        for (i = 0; i < count; i++) {
            func_800D7250_shared_board(win, -2);
        }
        func_800D7250_shared_board(win, -4);
    }
    choice = func_800D7518_shared_board(win);
    func_800D6CA0_shared_board(win);
    MB3_BranchHelpEnd();
    if (choice == 0) {
        process = omAddPrcObj(MB3Ev_Jump, 0x4800, 0, 0);
        HuPrcChildLink(HuPrcCurrentGet(), process);
        HuPrcChildWait();
    } else if (MBMasuLinkMasuIdGet(player->blink, player->bidx) == 0x4A) {
        MBMoveNextMasuSet(-1, 9, 14);
    } else {
        MBMoveNextMasuSet(-1, 9, 12);
    }
    omDelPrcObj(NULL);
}

// Entry point 4: loads the board for the opening star tour.
void MB3Ev_OpStarMapView() {
    Hu3DCamInit(2);
    CameraScissorSet(1, &mb3_OpScissorRect);
    MB3_ObjectSetup();
    MBStart(2);
    omAddPrcObj(MB3Ev_StarMapView, 0x1005, 0x1000, 0);
}

// Computer player: picks the best ranked rival to poison.
s32 MB3_ComNKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    for (i = 0, bestRank = 99, best = MBPlayerTurnGet(); i < 4; i++) {
        if (i != MBPlayerTurnGet()) {
            func_800DA778_shared_board(i);
            if ((MBComTreeExec(&mb3_ComNKinokoTargetTree) == 0) &&
                (BoardPlayerRankCalc(i) < bestRank)) {
                bestRank = BoardPlayerRankCalc(i);
                best = i;
            }
        }
    }
    return best;
}

// Computer player: picks a rival (or itself) for the Reverse Mushroom.
s32 MB3_ComRKinokoTargetGet(void) {
    s32 best;
    s32 bestRank;
    s32 i;

    best = MBPlayerTurnGet();
    if (MBComTreeExec(&mb3_ComRKinokoPickTree) != 0) {
        for (i = 0, bestRank = 99; i < 4; i++) {
            if (i != MBPlayerTurnGet()) {
                func_800DA778_shared_board(i);
                if ((MBComTreeExec(&mb3_ComRKinokoTargetTree) == 0) &&
                    (BoardPlayerRankCalc(i) < bestRank)) {
                    bestRank = BoardPlayerRankCalc(i);
                    best = i;
                }
            }
        }
    }
    return best;
}

// Returns 1 if the player holds at least as many items as there are turns left.
s32 MB3_ComItemMustUseCheck() {
    s32 turnsLeft;
    s32 freeSlot;
    GW_SYSTEM *loc;
    loc = &GwSystem;

    turnsLeft = loc->total_turns - loc->current_turn + 1;

    freeSlot = MBItemFindEmpty(-1);
    if (freeSlot == -1) {
        freeSlot = 3;
    }

    return (freeSlot < turnsLeft) ? 0 : 1;
}

// Returns 0, by chance, if a rival holds a Plunder Chest or Barter Box, otherwise 1.
s32 MB3_ComThiefItemCheck(s32 basePct, s32 levelPct) {
    s32 ret;
    s32 i;
    s32 j;

    ret = 1;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        if (i != GwSystem.current_player_index) {
            for (j = 0; j < ARRAY_COUNT(GwPlayer->itemNo); j++) {
                if ((GwPlayer[i].itemNo[j] == ITEM_PLUNDER_CHEST) ||
                    (GwPlayer[i].itemNo[j] == ITEM_BARTER_BOX)) {
                    break;
                }
            }
            if (j < 3) {
                break;
            }
        }
    }

    if ((i < MB_MAX_PLAYERS) && MBRandCheck100(basePct + (levelPct * GwPlayer[i].cpu_difficulty)) != 0) {
        ret = 0;
    }

    return ret;
}

extern DecisionTreeNonLeafNode mb3_ComGoldKinokoTree[];
extern DecisionTreeNonLeafNode mb3_ComKSuitTree[];
extern DecisionTreeNonLeafNode mb3_ComWarpBlockTree[];
extern DecisionTreeNonLeafNode mb3_ComNKinokoTree[];
extern DecisionTreeNonLeafNode mb3_ComRKinokoTree[];
extern DecisionTreeNonLeafNode mb3_ComMajinLampTree[];
extern DecisionTreeNonLeafNode mb3_ComLuckyLampTree[];

// Computer player: chooses which item slot to use, or -1.
s32 MB3_ComItemDecide(void) {
    s32 curPlayer = MBPlayerTurnGet();
    GW_SYSTEM *loc = &GwSystem;
    s32 results[3];
    s32 item;
    s32 i;
    s32 j;
    s32 count;
    s32 best;
    s32 slot;

    if (GwSystem.cur_player_used_item & 1) {
        return -1;
    }
    for (slot = 0; slot < 3; slot++) {
        results[slot] = -1;
        item = GwPlayer[curPlayer].itemNo[slot];
        switch (item) {
            case ITEM_NONE:
                continue;
            case ITEM_SKELETON_KEY:
            case ITEM_BOO_REPELLENT:
            case ITEM_KOOPA_KARD:
                for (i = 0, count = 0; i < 3; i++) {
                    if (GwPlayer[curPlayer].itemNo[i] == item) {
                        count++;
                    }
                }
                if (count < 2) {
                    continue;
                }
                break;
            case ITEM_WACKY_WATCH:
                if (loc->total_turns == loc->current_turn) {
                    if (MBPlayerStealRankGet(loc->current_player_index) != 0) {
                        break;
                    }
                }
                if (loc->total_turns - loc->current_turn < 6) {
                    continue;
                }
                if (MBPlayerStealRankGet(loc->current_player_index) == 0) {
                    break;
                }
                continue;
            case ITEM_MUSHROOM:
            case ITEM_LUCKY_CHARM:
                if (MB3_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBRandCheck100(80) == 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_PHONE:
                if (GwPlayer[curPlayer].coin == 0) {
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (i != curPlayer && GwPlayer[i].coin == 0) {
                        break;
                    }
                }
                if (i >= 4) {
                    break;
                }
                if (MBRandCheck100(70) != 0 && MB3_ComItemMustUseCheck() == 0) {
                    continue;
                }
                break;
            case ITEM_GOLDEN_MUSHROOM:
                if (MB3_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBComTreeExec(mb3_ComGoldKinokoTree) != 0) {
                    continue;
                }
                break;
            case ITEM_BOWSER_SUIT:
                if (MB3_ComItemMustUseCheck() != 0) {
                    break;
                }
                if (MBComTreeExec(mb3_ComKSuitTree) != 0) {
                    continue;
                }
                break;
            case ITEM_WARP_BLOCK:
                if (MBComTreeExec(mb3_ComWarpBlockTree) != 0) {
                    continue;
                }
                break;
            case ITEM_POISON_MUSHROOM:
                if (MBComTreeExec(mb3_ComNKinokoTree) == 0) {
                    s32 target = MB3_ComNKinokoTargetGet();

                    mb3_ComNKinokoTarget = target;
                    if ((GwSystem.slow_dice_flags >> target) & 1) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_REVERSE_MUSHROOM:
                if (MBComTreeExec(mb3_ComRKinokoTree) == 0) {
                    s32 target = MB3_ComRKinokoTargetGet();

                    mb3_ComRKinokoTarget = target;
                    if (GwPlayer[target].rev & 0x80) {
                        continue;
                    }
                    break;
                }
                continue;
            case ITEM_PLUNDER_CHEST:
                for (i = 0, best = 0, mb3_ComRobTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                if (best < D_80100FA8_shared_board[it]) {
                                    best = D_80100FA8_shared_board[it];
                                    mb3_ComRobTarget = i;
                                }
                            }
                        }
                    }
                }
                if (mb3_ComRobTarget == -1) {
                    continue;
                }
                if (best >= 4) {
                    break;
                }
                if (MBRandCheck100(5) == 0) {
                    continue;
                }
                break;
            case ITEM_BARTER_BOX:
                for (i = 0, best = 0; i < 3; i++) {
                    if (i != slot) {
                        s8 it = GwPlayer[loc->current_player_index].itemNo[i];

                        if (it != -1) {
                            best += D_80100FA8_shared_board[it];
                        }
                    }
                }
                for (i = 0, mb3_ComBarterTarget = -1; i < 4; i++) {
                    if (i != curPlayer) {
                        count = 0;
                        for (j = 0; j < 3; j++) {
                            s8 it = GwPlayer[i].itemNo[j];

                            if (it != -1) {
                                count += D_80100FA8_shared_board[it];
                            }
                        }
                        if (best < count) {
                            mb3_ComBarterTarget = i;
                            best = count;
                        }
                    }
                }
                if (mb3_ComBarterTarget == -1) {
                    continue;
                }
                break;
            case ITEM_BOO_BELL:
                if (MB3_ComThiefItemCheck(0x32, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_CELLULAR_SHOPPER:
                if (loc->total_turns == loc->current_turn) {
                    continue;
                }
                if (GwPlayer[curPlayer].coin < 5) {
                    continue;
                }
                break;
            case ITEM_MAGIC_LAMP:
                if (MB3_ComThiefItemCheck(0x3C, 0xA) == 0) {
                    break;
                }
                if (GwPlayer[curPlayer].coin < 20) {
                    continue;
                }
                if (MBComTreeExec(mb3_ComMajinLampTree) != 0) {
                    continue;
                }
                break;
            case ITEM_DUEL_GLOVE:
                if (GwPlayer[curPlayer].coin < 10 && MB3_ComItemMustUseCheck() == 0) {
                    continue;
                }
                break;
            case ITEM_LUCKY_LAMP:
                if (MBComTreeExec(mb3_ComLuckyLampTree) != 0) {
                    continue;
                }
                break;
        }
        results[slot] = GwPlayer[curPlayer].itemNo[slot];
    }
    slot = 0;
    i = 0;
    for (j = 0; j < 3; j++) {
        item = results[j];
        if (item == -1) {
            continue;
        }
        if (loc->total_turns == loc->current_turn) {
            if (item == ITEM_WACKY_WATCH) {
                return j;
            }
        }
        if (slot < D_80100FF4_shared_board[results[j]]) {
            i = j;
            slot = D_80100FF4_shared_board[results[j]];
        }
    }
    if (slot == 0) {
        return -1;
    }
    return i;
}

// Computer player: chooses what to buy, as the number of menu presses plus one.
s32 MB3_ComShopItemCalc(void) {
    GW_SYSTEM *loc = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    s32 found;
    s32 i;
    u32 flag = 1;

    for (i = 0; i < 16; i++) {
        u8 val = mb3_ComShopItemTbl[player->chr][i];

        found = MB3_ShopItemIdxGet(val);
        if (found == -1) {
            continue;
        }
        if (D_80100F94_shared_board[val] + 20 > GwPlayer[loc->current_player_index].coin) {
            continue;
        }
        if (MBRandCheck100(mb3_ComShopItemPct[player->chr][i]) != 0) {
            break;
        }
    }
    if (i == 16) {
        found = -1;
    }

    if (found != -1) {
        if (MB3_ShopItemIdxGet(0xE) == found) {
            return found + 1;
        }
        if (MB3_ShopItemIdxGet(0xB) == found && D_80100F94_shared_board[0xB] + 50 <= GwPlayer[loc->current_player_index].coin) {
            return found + 1;
        }
        if (MB3_ShopItemIdxGet(0x4) == found && MBItemFind(loc->current_player_index, 0x4) != -1) {
            found = -1;
            flag = 0;
        }
    }

    if (MBComTreeExec(mb3_ComShopKeyTree[mb3_ShopNo]) == 0 && GwPlayer[loc->current_player_index].coin >= D_80100F94_shared_board[1]) {
        s32 route = MB3_ShopItemIdxGet(1);

        if (route != -1) {
            return route + 1;
        }
    }
    if (found != -1) {
        return found + 1;
    }

    i = MBComTreeExec(mb3_ComShopSkipTree[mb3_ShopNo]);
    if (i == 0) {
        for (; i < 16; i++) {
            u8 val = mb3_ComShopItemTbl[player->chr][i];

            if (val == 4 && flag == 0) {
                continue;
            }
            found = MB3_ShopItemIdxGet(val);
            if (found == -1) {
                continue;
            }
            if (D_80100F94_shared_board[val] > GwPlayer[loc->current_player_index].coin) {
                continue;
            }
            if (MBRandCheck100(mb3_ComShopItemPct[player->chr][i]) != 0) {
                return found + 1;
            }
        }
    }

    found = MB3_ShopItemIdxGet(0);
    if (found != -1) {
        return found + 1;
    }
    mb3_ComShopLeaveF = 1;
    return MB3_ShopItemNumGet() + 2;
}

// Computer player: answers the shop's first menu.
s32 MB3_ComShopEnterCalc(void) {
    if (mb3_ComShopLeaveF != 0) {
        mb3_ComShopLeaveF = 0;
        return 2;
    }
    return MBComTreeExec(mb3_ComShopEnterTree[mb3_ShopNo]) + 1;
}
