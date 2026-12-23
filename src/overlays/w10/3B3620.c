#include "common.h"
#include "game/board.h"

// w10: the rules tutorial board. A guide character walks the four players through dice,
// spaces, items, hidden blocks and turn order with scripted demonstrations.
// The script is w10_TutorialProc; most other functions are steps it uses.

extern s16 w10_GuideMotionReq;
extern s16 w10_ImageGrpId;
extern s16 w10_ImageSprId;
extern s32 w10_Masu25Model;
extern Object *w10_Masu24Model;

void w10_Masu25ModelCreate(void);
void w10_Masu24ModelCreate(void);

void MBCameraViewSnap(Vec *);

extern Object *w10_DescendModel;
extern Object *w10_DescendSubModel;

extern Object *w10_KuriboModel;
extern Object *w10_KuriboSubModel;

GW_PLAYER *MBPlayerGet(s32 playerIndex);

GW_PLAYER *MBPlayerGet(s32 playerIndex);
void MBStatusColorSet(s32, s32);

typedef struct W10SprWork {
    /* 0x00 */ s16 grpId;
    /* 0x02 */ s16 sprId[3];
} W10SprWork;

s32 MBCameraStopCheck(void);
void MBCameraSpeedSet(f32);

extern s32 w10_Masu2FModel[2];
void w10_Masu2FModelCreate(s16);

extern s16 w10_CameraMasu;

typedef struct W10WindowArgs {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} W10WindowArgs;
void MBWinAllPadInputWait(s32);

typedef struct W10Window {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 window;
} W10Window;

Object *MBModelCreate(u8, u32 *);
SpaceData *MBMasuGet(s16);
void MBModelDispOff(Object *);

void MBGuidePosSet(UnkMBGuideData* guide, s16 x, s16 ofsY);

void MBMotionSet(Object *, s32, s32);
u16 MBMotionCheck(Object *);

Process *MBCameraZoomMotStart(f32);
void MBDiceValForceSet(s8, s16);
Process *MBDiceRollCreate(s8);

extern s32 w10_ImageFileTbl[];

Object *MBModelLinkCreate(Object *src);
void MBModelTempAllocFree(Object* object);
extern Object *w10_Masu2FModelBase;
extern Vec w10_Masu2FOffsetTbl[];
extern Vec w10_Masu2FRotTbl[];

extern Object *w10_SpinModel;
extern s32 w10_SpinF;

void MBMoveNextMasuSet(s16 playerNo, s16 link, s16 idx);
s32 MBPlayerComCheck(s16 playerNo);
void MBPlayerMotionSet(s32 playerNo, s16 motionNo, u16 attr);
void MBArrowSelKill(void *arrows);
s32 MBArrowSelMesgSend(void *arrows, s32 count);
s32 MBArrowSelStart(void *arrows, s16 playerNo, s32 choice);
s32 MBArrowSelWait(void *arrows);
void *MBArrowSelSpacesCreate(s16 playerNo, s16* spaces);
extern s16 w10_BranchArrowData[];
extern s16 w10_BranchComCountTbl[];

UnkBoard8 *MBSprSetCreate(s16 memberNum, s16 type);
void MBSprSetKill(UnkBoard8* set);

// Set the board number and go to the next overlay.
void w10_GameStart(void) {
    GwSystem.current_board_index = 6;
    omInitObjMan(0xA, 0);
    omOvlGotoEx(0x47, 0, 0x192U);
}

extern u8 w10_CharTbl[][2];

// Put all players on the start space with the tutorial's characters.
void w10_PlayerSetup(void) {
    s32 i;
    u8 *tbl;

    omInitObjMan(10, 0);
    MBMoveMasuSet(0, 0, 0);
    MBMoveMasuSet(1, 0, 0);
    MBMoveMasuSet(2, 0, 0);
    MBMoveMasuSet(3, 0, 0);
    for (i = 0, tbl = w10_CharTbl[0]; i < 4; i++) {
        MBPlayerGet(i)->chr = tbl[i * 2 + 1];
    }
    omOvlReturnEx(1);
}

extern s32 w10_Masu25ModelProc;
s32 MBModelFloatCreate(Object *, f32, f32);

// Create the model on space 0x25.
void w10_Masu25ModelCreate(void) {
    Object *obj;

    if (w10_Masu25Model == 0) {
        obj = MBModelCreate(0x3A, NULL);
        HuAuraCreateDefault(obj->omObj1->model[0]);
        MBModelTempAllocFree(obj);
        w10_Masu25Model = (s32)obj;
        obj->flags |= 2;
        HuVecCopyXYZ(&obj->scale, 0.6f, 0.6f, 0.6f);
        obj->velocity.x = 10.0f;
        w10_Masu25ModelProc = MBModelFloatCreate(obj, 6.0f, 2.0f);
        HuVecCopy3F(&obj->coords, &MBMasuGet(0x25)->coords);
    }
}

// Forget the old model on space 0x25 and create it again.
void w10_Masu25ModelInit(void) {
    w10_Masu25Model = 0;
    w10_Masu25ModelCreate();
}

// Create the model on space 0x24.
void w10_Masu24ModelCreate(void) {
    Object *obj;

    if (w10_Masu24Model == NULL) {
        obj = MBModelCreate(10, NULL);
        Hu3DModelColorChangeInit(obj->omObj1->model[0]);
        Hu3DModelColorChangeInit(obj->omObj2->model[0]);
        w10_Masu24Model = obj;
        obj->flags |= 2;
        obj->velocity.x = 15.0f;
        HuVecCopy3F(&obj->coords, &MBMasuGet(0x24)->coords);
        MBModelDispOff(obj);
    }
}

// Forget the old model on space 0x24 and create it again.
void w10_Masu24ModelInit(void) {
    w10_Masu24Model = 0;
    w10_Masu24ModelCreate();
}

// Create one of the two coin models by space 0x2F.
void w10_Masu2FModelCreate(s16 index) {
    Object *obj;

    if (w10_Masu2FModel[index] != 0) {
        return;
    }
    if (w10_Masu2FModelBase == NULL) {
        obj = MBModelCreate(0x1E, NULL);
        MBModelTempAllocFree(obj);
        w10_Masu2FModelBase = obj;
    } else {
        obj = MBModelLinkCreate(w10_Masu2FModelBase);
    }
    w10_Masu2FModel[index] = (s32)obj;
    obj->flags |= 2;
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x2F)->coords);
    HuVecAdd(&obj->coords, &w10_Masu2FOffsetTbl[index], &obj->coords);
    obj->omObj1->rot.x = w10_Masu2FRotTbl[index].x;
    obj->omObj1->rot.z = w10_Masu2FRotTbl[index].z;
}

// Create both coin models by space 0x2F.
void w10_Masu2FModelInit(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        w10_Masu2FModel[i] = 0;
        w10_Masu2FModelCreate(i);
    }
}

// Wait for the camera to stop.
void w10_CameraStopWait(void) {
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    HuPrcVSleep();
    HuPrcSleep(3);
}

// Does nothing.
void w10_Stub(void) {
}

// Junction: show the arrows (computer players follow a fixed list) and take the path.
void w10_BranchProc(void) {
    void *arrow;
    s32 choice;
    s32 i;
    s32 count;

    MBPlayerMotionSet(-1, -1, 2);
    w10_CameraStopWait();
    arrow = MBArrowSelSpacesCreate(-1, w10_BranchArrowData);
    MBArrowSelStart(arrow, -1, 0);
    if (MBPlayerComCheck(-1)) {
        count = w10_BranchComCountTbl[GwSystem.boardData.halfWordBytes[0]++];
        for (i = 0; i < count; i++) {
            MBArrowSelMesgSend(arrow, -2);
        }
        MBArrowSelMesgSend(arrow, -4);
    }
    choice = MBArrowSelWait(arrow);
    MBArrowSelKill(arrow);
    w10_Stub();
    if (choice == 0) {
        MBMoveNextMasuSet(-1, 1, 0);
    } else {
        MBMoveNextMasuSet(-1, 2, 0);
    }
    omDelPrcObj(NULL);
}

// Make all four players computer controlled.
void w10_PlayerComSet(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBPlayerGet(i)->stat |= 1;
    }
}

// Run the wipe out effect and wait for it.
void w10_ScissorWipeOutExec(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBScissorWipeOut());
    HuPrcChildWait();
}

// Run the wipe in effect and wait for it.
void w10_ScissorWipeInExec(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBScissorWipeIn());
    HuPrcChildWait();
}

extern s32 w10_PictureFileTbl[];

// Show a framed picture from w10_PictureFileTbl.
W10SprWork *w10_PictureCreate(s16 index, s16 x, s16 y) {
    W10SprWork *work = HuMemMemoryAllocTemp(sizeof(W10SprWork));
    void *data;

    work->grpId = HuSprGrpCreate(3, 0);
    data = DataRead(0x130000);
    work->sprId[0] = HuSprResRead(data);
    HuSprResSet(work->grpId, 0, work->sprId[0], 0);
    HuSprPriSet(work->grpId, 0, 11);
    HuSprAttrSet(work->grpId, 0, 0x1000);
    HuSprPosSet(work->grpId, 0, x + 5, y);
    DataClose(data);
    data = DataRead(0x130001);
    work->sprId[1] = HuSprResRead(data);
    HuSprResSet(work->grpId, 1, work->sprId[1], 0);
    HuSprPriSet(work->grpId, 1, 12);
    HuSprAttrSet(work->grpId, 1, 0x1000);
    HuSprPosSet(work->grpId, 1, x + 5, y);
    HuSprAlphaSet(work->grpId, 1, 0xFF);
    HuSprColorSet(work->grpId, 1, 0x1F, 0xB0, 0x3F);
    DataClose(data);
    data = DataRead(w10_PictureFileTbl[index]);
    work->sprId[2] = HuSprResRead(data);
    HuSprResSet(work->grpId, 2, work->sprId[2], 0);
    HuSprPriSet(work->grpId, 2, 10);
    HuSprAttrSet(work->grpId, 2, 0x1000);
    HuSprPosSet(work->grpId, 2, x, y);
    DataClose(data);
    return work;
}

// Free a picture's sprites.
void w10_PictureKill(W10SprWork *work) {
    HuSprKill(work->sprId[0]);
    HuSprKill(work->sprId[1]);
    HuSprKill(work->sprId[2]);
    HuSprGrpKill(work->grpId);
    HuMemMemoryFreeTemp(work);
}

// Show one full picture.
void w10_ImageCreate(s16 index, s16 x, s16 y) {
    void *data;

    w10_ImageGrpId = HuSprGrpCreate(1, 0);
    data = DataRead(w10_ImageFileTbl[index]);
    w10_ImageSprId = HuSprResRead(data);
    HuSprResSet(w10_ImageGrpId, 0, w10_ImageSprId, 0);
    HuSprPriSet(w10_ImageGrpId, 0, 11);
    HuSprAttrSet(w10_ImageGrpId, 0, 0x1000);
    HuSprPosSet(w10_ImageGrpId, 0, x, y);
    DataClose(data);
}

extern s16 w10_PanelGrpId;
extern s16 w10_PanelSprId;

// Open a green panel from a thin line over 6 frames.
void w10_PanelOpen(s16 x, s16 y) {
    void *data;
    f32 scale;

    w10_PanelGrpId = HuSprGrpCreate(1, 0);
    data = DataRead(0x130015);
    w10_PanelSprId = HuSprResRead(data);
    HuSprResSet(w10_PanelGrpId, 0, w10_PanelSprId, 0);
    HuSprPriSet(w10_PanelGrpId, 0, 12);
    HuSprAttrSet(w10_PanelGrpId, 0, 0x1000);
    HuSprColorSet(w10_PanelGrpId, 0, 0, 0xFF, 0);
    HuSprPosSet(w10_PanelGrpId, 0, x, y);
    HuSprScaleSet(w10_PanelGrpId, 0, 1.0f, 0.0f);
    DataClose(data);
    for (scale = 0.0f; scale < 1.0f; scale += 1.0f / 6.0f) {
        HuSprScaleSet(w10_PanelGrpId, 0, 1.0f, scale);
        HuPrcVSleep();
    }
    HuSprScaleSet(w10_PanelGrpId, 0, 1.0f, 1.0f);
}

// Remove the picture.
void w10_ImageKill(void) {
    HuSprKill(w10_ImageSprId);
    HuSprGrpKill(w10_ImageGrpId);
}

extern s16 w10_PanelGrpId;
extern s16 w10_PanelSprId;

// Shrink the panel closed and free it.
void w10_PanelClose(void) {
    f32 scale;

    for (scale = 1.0f; scale > 0.0f; scale -= 1.0f / 6.0f) {
        HuSprScaleSet(w10_PanelGrpId, 0, 1.0f, scale);
        HuPrcVSleep();
    }
    HuSprScaleSet(w10_PanelGrpId, 0, 1.0f, 0.0f);
    HuSprKill(w10_PanelSprId);
    HuSprGrpKill(w10_PanelGrpId);
}

extern Vec w10_CameraPos;
void MBCameraPos3DSet(Vec *pos);
void MBBackDecodeSlow(void);

// Follow the current player, or w10_CameraMasu (-2 means w10_CameraPos).
void w10_CameraProc(void) {
    w10_CameraMasu = -1;
    MBPlayerPosFixSet(0, 1);
    MBPlayerPosFixSet(1, 1);
    MBPlayerPosFixSet(2, 1);
    MBPlayerPosFixSet(3, 1);
    WipeCreateIn(2, 16);
    WipeColorSet(255, 255, 255);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    MBBackDecodeSlow();
    while (TRUE) {
        if (w10_CameraMasu < 0) {
            if (w10_CameraMasu == -2) {
                MBCameraPos3DSet(&w10_CameraPos);
            } else {
                MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
            }
        } else {
            MBCameraPos3DSet(&MBMasuGet(w10_CameraMasu)->coords);
        }
        HuPrcVSleep();
    }
}

// Set the space the camera goes to.
void w10_CameraMasuSet(s16 masuId) {
    w10_CameraMasu = masuId;
    MBCameraSpeedSet(4.0f);
}

// Wait for the camera to arrive, then restore its speed.
void w10_CameraMoveWait(void) {
    HuPrcSleep(3);
    while (MBCameraStopCheck() != 0) {
        HuPrcVSleep();
    }
    MBCameraSpeedSet(-1.0f);
}

// Reset every player's space color.
void w10_PlayerColorReset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        GW_PLAYER *player = MBPlayerGet(i);

        player->color = 0;
        player->stat &= ~2;
    }
}

// Show each player's color on the status display.
void w10_StatusColorUpdate(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        MBStatusColorSet(i, MBPlayerGet(i)->color);
    }
}

void MBPlayerForwardSet(s16 playerNo);
void MBPlayerPosFixSet(s32 playerNo, s32 frames);
void MBCameraZoomSet(f32 zoom);

// Pass the turn to the next player.
void w10_PlayerNext(void) {
    GW_PLAYER *player;
    s32 i;
    s8 next;

    next = GwSystem.current_player_index + 1;
    // The do-while is needed to match (keeps the address from being shared).
    do {
        do {
        } while (0);
        GwSystem.current_player_index = next;
    } while (0);
    if (next >= 4) {
        GwSystem.current_player_index = 0;
    }
    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        MBPlayerForwardSet(i);
        MBMotionSet(player->player_obj, -1, 2);
        MBPlayerPosFixSet(i, 1);
    }
    MBCameraZoomSet(1.0f);
}

// Jump the camera into place.
void w10_CameraSnap(Vec *pos) {
    MBCameraViewSnap(pos);
}

// Show the turn banner of the current player.
void w10_TurnTelopExec(void) {
    Process *process;

    process = HuPrcCurrentGet();
    HuPrcChildLink(process, MBTelopCreate(GwSystem.current_player_index));
    HuPrcChildWait();
}

// Zoom in and roll a dice block that gives the number passed in.
void w10_DiceExec(s16 number) {
    Process *curProc;
    Process *self;
    Process *child;
    // Both arms are the same. This form is needed to match.
    if (self || GwSystem.current_player_index) {
        MBDiceValForceSet(GwSystem.current_player_index, number);
        curProc = HuPrcCurrentGet();
        self = curProc;
    } else {
        MBDiceValForceSet(GwSystem.current_player_index, number);
        curProc = HuPrcCurrentGet();
        self = curProc;
    }
    do {
        HuPrcChildLink(self, MBCameraZoomMotStart(1.3f));
        child = MBDiceRollCreate(GwSystem.current_player_index);
        HuPrcChildWait();
        HuPrcChildLink(self, child);
    } while (0);
    HuPrcChildWait();
}

s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
s32 MBDiceValGet(s32 playerNo);
s32 MBPlayerJumpCheck(s32 playerNo);
void MBDiceNumberDec(s32 playerNo);
void MBMasuPopStart(s16 spaceIdx);
Process *MBVecSpinCreate(Vec* from, Vec* to, Vec* out, s32 frames);
void MBStatusPulseStop(s32 playerNo);

// Move the current player space by space until the roll is used up.
void w10_PlayerWalk(void) {
    Vec dir;
    GW_SYSTEM *system = &GwSystem;
    GW_PLAYER *player;
    SpaceData *space;
    s16 masu;
    s16 steps;
    s16 link;
    s16 idx;
    s32 i;

    player = MBPlayerGet(-1);
    masu = 0;
    steps = MBDiceValGet(system->current_player_index);
    MBPlayerMotionSet(-1, 0, 2);
    while (steps != 0) {
        link = player->clink;
        idx = player->cidx;
        player->clink = player->nlink;
        player->cidx = player->nidx;
        for (i = 0; i < 4; i++) {
            MBPlayerPosFixSet(i, 0xA);
        }
        player->clink = link;
        player->cidx = idx;
        space = MBMasuGet(MBMasuLinkMasuIdGet(player->nlink, player->nidx));
        if ((space->unk_02 & 0x8000) || MBPlayerJumpCheck(system->current_player_index)) {
            CharFXPlayPlayer(0x3A, system->current_player_index);
            MBPlayerMotionSet(-1, 2, 0);
            player->player_obj->velocity.y = 4.0f;
            player->player_obj->velocity.z = -0.5f;
            switch (system->walk_speed) {
                case 0:
                    player->player_obj->velocity.y = 8.0f;
                    player->player_obj->velocity.z = -2.0f;
                    MBPlayerPosMoveSet(system->current_player_index, 7);
                    break;
                case 1:
                    player->player_obj->velocity.y = 4.0f;
                    player->player_obj->velocity.z = -0.5f;
                    MBPlayerPosMoveSet(system->current_player_index, 0xF);
                    break;
                case 2:
                    player->player_obj->velocity.y = 2.0f;
                    player->player_obj->velocity.z = -0.125f;
                    MBPlayerPosMoveSet(system->current_player_index, 0x1E);
                    break;
            }
        } else {
            if (player->player_obj->unk46 != 0) {
                MBPlayerMotionSet(-1, 0, 2);
            }
            switch (system->walk_speed) {
                case 0:
                    Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 2.0f);
                    MBPlayerPosMoveSet(system->current_player_index, 5);
                    break;
                case 1:
                    Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 1.0f);
                    MBPlayerPosMoveSet(system->current_player_index, 0xA);
                    break;
                case 2:
                    Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 0.75f);
                    MBPlayerPosMoveSet(system->current_player_index, 0xF);
                    break;
            }
            Hu3DMotionSpeedSet(player->player_obj->omObj1->model[0], 1.0f);
        }
        player->clink = player->nlink;
        player->cidx = player->nidx;
        player->nidx = player->nidx + 1;
        masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        space = MBMasuGet(masu);
        MBMasuCurSet(masu);
        switch (space->space_type) {
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 9:
            case 12:
            case 15:
                steps--;
                MBDiceNumberDec(system->current_player_index);
                MBMasuPopStart(masu);
                break;
        }
        if (steps != 0) {
            switch (space->space_type) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 6:
                case 7:
                case 9:
                case 12:
                case 15:
                    HuAudFXPlay(0x101);
                    break;
                case 14:
                    HuAudFXPlay(0x123);
                    break;
            }
        } else {
            switch (space->space_type) {
                case 4:
                case 6:
                    HuAudFXPlay(0x108);
                    break;
                case 1:
                    HuAudFXPlay(0x121);
                    break;
                case 2:
                    HuAudFXPlay(0x122);
                    break;
                case 12:
                    HuAudFXPlay(0x124);
                    break;
                case 5:
                    HuAudFXPlay(0x12F);
                    break;
                case 9:
                case 15:
                    HuAudFXPlay(0x12E);
                    break;
                case 7:
                    HuAudFXPlay(0x130);
                    break;
                case 14:
                    HuAudFXPlay(0x123);
                    break;
            }
        }
        MBMasuEventCall(masu, 1);
    }
    MBPlayerMotionSet(-1, -1, 2);
    MBMasuEventCall(masu, 3);
    MBVecForwardSet(&dir);
    MBVecSpinCreate(&player->player_obj->rot, &dir, &player->player_obj->rot, 8);
    MBStatusPulseStop(system->current_player_index);
}

s16 MBMasuLinkMasuIdGet(u16, u16);

// Color the space and give or take 3 coins for blue and red spaces.
void w10_MasuEffectExec(void) {
    GW_SYSTEM *sys = &GwSystem;
    GW_PLAYER *player = MBPlayerGet(-1);
    SpaceData *space = MBMasuGet(MBMasuLinkMasuIdGet(player->clink, player->cidx));

    MBPlayerMasuColorSet(-1, space->space_type);
    MBStatusColorSet(sys->current_player_index, player->color);
    switch (space->space_type) {
        case 1:
            MBCoinChangeCreate(sys->current_player_index, 3);
            MBCoinTakeCreate(sys->current_player_index, 3);
            HuPrcSleep(30);
            break;
        case 2:
            MBCoinChangeCreate(sys->current_player_index, -3);
            MBCoinTakeCreate(sys->current_player_index, -3);
            HuPrcSleep(30);
            break;
    }
}

// Show a message and wait for it to be read.
void w10_MesExec(W10Window *win, s32 mesNo) {
    HuWinMesSet(win->window, mesNo, -1, -1);
    HuWinStyledOpen(win->window, 1);
    MBWinAllPadInputWait(win->window);
    HuWinStyledClose(win->window, 1);
    HuWinMesClear(win->window);
    HuPrcVSleep();
}

// Start a message in a window.
void w10_MesSet(W10Window *win, s32 mesNo) {
    HuWinMesSet(win->window, mesNo, -1, -1);
    HuWinStyledOpen(win->window, 1);
}

// Show a message and wait until it has been printed.
void w10_MesDrawWait(W10WindowArgs *args, s32 mesNo) {
    HuWinMesSet(args->window, mesNo, -1, -1);
    HuWinStyledOpen(args->window, 1);
    while (HuWinStatGet(args->window) != 0) {
        HuPrcVSleep();
    }
}

// Wait for the window to be dismissed.
void w10_MesWait(W10WindowArgs *args) {
    MBWinAllPadInputWait(args->window);
    HuWinStyledClose(args->window, 1);
    HuWinMesClear(args->window);
    HuPrcVSleep();
}

// Show a message that any controller can advance.
void w10_MesExecAllPad(W10WindowArgs *args, s32 mesNo) {
    HuWinPadMaskSet(args->window, 15);
    HuWinComKeyGet(-1, -1, -1, -1);
    HuWinMesSet(args->window, mesNo, -1, -1);
    while (HuWinStatGet(args->window) != 0) {
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Make a model jump and wait for it to land.
void w10_ModelJump(Object **objp) {
    Object *obj = *objp;

    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.6f;
    MBMotionSet(*objp, 0, 0);
    HuPrcSleep(3);
    while (!MBMotionCheck(*objp)) {
        HuPrcVSleep();
    }
    MBMotionSet(*objp, -1, 2);
}

// Hop the guide to a new screen x position.
void w10_GuideMove(UnkMBGuideData *guide, s16 x) {
    s32 i;
    Object *obj;
    s16 step;
    s16 curX = guide->spriteGroup;

    obj = guide->obj;
    obj->velocity.y = 4.0f;
    obj->velocity.z = -0.5f;
    step = (x - curX) / 14;

    for (i = 0; i < 14; i++) {
        curX = guide->spriteGroup;
        MBGuidePosSet(guide, (curX + step), 0);
        HuPrcVSleep();
    }
    MBGuidePosSet(guide, x, 0);
}

// Change the guide's motion when another part asks for it.
void w10_GuideMotionProc(void) {
    Object **objp = HuPrcCurrentGet()->user_data;
    s16 request;

    while (TRUE) {
        HuPrcVSleep();
        if (w10_GuideMotionReq == -1) {
            continue;
        }
        if (w10_GuideMotionReq == -2) {
            w10_GuideMotionReq = -1;
            MBMotionShiftSet(*objp, -1, 0, 10, 0);
        } else {
            MBMotionShiftSet(*objp, w10_GuideMotionReq, 0, 10, 0);
        }
        request = w10_GuideMotionReq;
        w10_GuideMotionReq = -1;
        while (!MBMotionCheck(*objp) && w10_GuideMotionReq == -1) {
            HuPrcVSleep();
        }
        switch (request) {
            case 1:
                MBMotionSet(*objp, 3, 2);
                break;
            case 2:
                MBMotionSet(*objp, 4, 2);
                break;
            default:
                MBMotionSet(*objp, -1, 2);
                break;
        }
    }
}

// Ask for a guide motion.
void w10_GuideMotionSet(s16 motionNo) {
    w10_GuideMotionReq = motionNo;
}

// Bob the two lowered models up and down.
void w10_DescendBobMain(omObjData *obj) {
    w10_DescendModel->coords.y = -sindf(obj->rot.x) * 3.0f;
    w10_DescendSubModel->coords.y = -sindf(obj->rot.x) * 3.0f;
    obj->rot.x += 3.0f;
}

// Bob the Goomba models up and down.
void w10_KuriboBobMain(omObjData *obj) {
    w10_KuriboModel->coords.y = sindf(obj->rot.x) * 3.0f;
    w10_KuriboSubModel->coords.y = sindf(obj->rot.x) * 3.0f;
    obj->rot.x += 10.0f;
}

void MBModelKill(Object* object);
Object *MBModelFileCreate(s32, s32, f32, f32, u32 *);

// Lower Toad (board object 9) on his platform above the player, wait for the script, then lift
// him away.
// The user_data flag steps 0 -> 1 (arrived) -> 2 (leave) -> 3 (gone).
void w10_ToadDescendProc(void) {
    s32 *state;
    GW_PLAYER *player;
    s32 eff;
    s32 wait;
    omObjData *obj;

    state = HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(-1);
    w10_DescendModel = MBModelCreate(9, NULL);
    w10_DescendSubModel = MBModelFileCreate(0x1301C8, -1, 1.0f, 0.0f, NULL);
    eff = (s16)HuParticleEmitterCreate(0xB0004, 0xAA9);
    HuAudFXPlay(0x119);
    Hu3DModelCameraSet(eff, 1);
    HuParticleEmitterParamSet(eff, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(eff, 15.0f);
    MBModelTempAllocFree(w10_DescendModel);
    w10_DescendModel->flags |= 1;
    MBModelTempAllocFree(w10_DescendSubModel);
    HuVecCopy3F(&w10_DescendModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&w10_DescendSubModel->coords, &player->player_obj->coords);
    w10_DescendModel->velocity.x = 120.0f;
    w10_DescendSubModel->velocity.x = 120.0f;

    while (w10_DescendModel->velocity.x > 50.0f) {
        HuParticleEmitterPosSet(eff, w10_DescendModel->coords.x, w10_DescendModel->velocity.x - 10.0f, w10_DescendModel->coords.z);
        HuPrcVSleep();
        w10_DescendModel->velocity.x -= 4.0f;
        w10_DescendSubModel->velocity.x -= 4.0f;
    }
    obj = omAddObj(0x1F4, 0, 0, -1, w10_DescendBobMain);
    obj->rot.x = 180.0f;

    wait = 1;
    if (state != NULL) {
        *state = wait;
    } else {
        *state = wait;
    }
    do {
        HuPrcVSleep();
    } while (*state == wait);
    while (w10_DescendModel->velocity.x < 120.0f) {
        HuParticleEmitterPosSet(eff, w10_DescendModel->coords.x, w10_DescendModel->velocity.x - 10.0f, w10_DescendModel->coords.z);
        HuPrcVSleep();
        w10_DescendModel->velocity.x += 4.0f;
        w10_DescendSubModel->velocity.x += 4.0f;
    }
    *state = 3;
    HuParticleEmitterKill(eff);
    MBModelKill(w10_DescendModel);
    MBModelKill(w10_DescendSubModel);
    omDelObj(obj);
    omDelPrcObj(NULL);
}

// Lower Baby Bowser (board object 0x39) on his platform in the same way.
void w10_BabyBowserDescendProc(void) {
    s32 *state;
    GW_PLAYER *player;
    s32 eff;
    s32 wait;
    omObjData *obj;

    state = HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(-1);
    w10_DescendModel = MBModelCreate(0x39, NULL);
    w10_DescendSubModel = MBModelFileCreate(0x130203, -1, 1.0f, 0.0f, NULL);
    eff = (s16)HuParticleEmitterCreate(0xB0005, 0xAA9);
    HuAudFXPlay(0x11A);
    Hu3DModelCameraSet(eff, 1);
    HuParticleEmitterParamSet(eff, 1.0f, 20.0f, 1.0f);
    HuParticleEmitterWidthSet(eff, 15.0f);
    MBModelTempAllocFree(w10_DescendModel);
    w10_DescendModel->flags |= 1;
    MBModelTempAllocFree(w10_DescendSubModel);
    HuVecCopy3F(&w10_DescendModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&w10_DescendSubModel->coords, &player->player_obj->coords);
    w10_DescendModel->velocity.x = 120.0f;
    w10_DescendSubModel->velocity.x = 120.0f;

    while (w10_DescendModel->velocity.x > 50.0f) {
        HuParticleEmitterPosSet(eff, w10_DescendModel->coords.x, w10_DescendModel->velocity.x - 10.0f, w10_DescendModel->coords.z);
        HuPrcVSleep();
        w10_DescendModel->velocity.x -= 4.0f;
        w10_DescendSubModel->velocity.x -= 4.0f;
    }
    obj = omAddObj(0x1F4, 0, 0, -1, w10_DescendBobMain);
    obj->rot.x = 180.0f;

    wait = 1;
    if (state != NULL) {
        *state = wait;
    } else {
        *state = wait;
    }
    do {
        HuPrcVSleep();
    } while (*state == wait);
    while (w10_DescendModel->velocity.x < 120.0f) {
        HuParticleEmitterPosSet(eff, w10_DescendModel->coords.x, w10_DescendModel->velocity.x - 10.0f, w10_DescendModel->coords.z);
        HuPrcVSleep();
        w10_DescendModel->velocity.x += 4.0f;
        w10_DescendSubModel->velocity.x += 4.0f;
    }
    *state = 3;
    HuParticleEmitterKill(eff);
    MBModelKill(w10_DescendModel);
    MBModelKill(w10_DescendSubModel);
    omDelObj(obj);
    omDelPrcObj(NULL);
}

// Same as above with the model the board uses for the battle Goomba.
void w10_KuriboDescendProc(void) {
    s32 *state;
    GW_PLAYER *player;
    omObjData *obj;
    s32 wait;

    state = HuPrcCurrentGet()->user_data;
    player = MBPlayerGet(-1);
    w10_KuriboModel = MBModelCreate(0xC, NULL);
    Hu3DModelScaleSet(w10_KuriboModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    Hu3DMotionClear(w10_KuriboModel->omObj1->model[0]);

    w10_KuriboModel->flags |= 1;
    w10_KuriboSubModel = MBModelCreate(0x1F, NULL);

    Hu3DModelScaleSet(w10_KuriboSubModel->omObj1->model[0], 0.0f, 0.0f, 0.0f);
    HuVecCopy3F(&w10_KuriboModel->coords, &player->player_obj->coords);
    HuVecCopy3F(&w10_KuriboSubModel->coords, &player->player_obj->coords);

    w10_KuriboModel->velocity.x = 120.0f;
    w10_KuriboSubModel->velocity.x = 122.0f;

    while (w10_KuriboModel->velocity.x > 30.0f) {
        HuPrcVSleep();
        w10_KuriboModel->velocity.x -= 2.0f;
        w10_KuriboSubModel->velocity.x -= 2.0f;
    }
    obj = omAddObj(0x1F4, 0, 0, -1, w10_KuriboBobMain);
    obj->rot.x = 180.0f;

    wait = 1;
    if (state != NULL) {
        *state = wait;
    } else {
        *state = wait;
    }
    do {
        HuPrcVSleep();
    } while (*state == wait);
    while (w10_KuriboModel->velocity.x < 120.0f) {
        HuPrcVSleep();
        w10_KuriboModel->velocity.x += 2.0f;
        w10_KuriboSubModel->velocity.x += 2.0f;
    }
    *state = 3;
    MBModelKill(w10_KuriboModel);
    MBModelKill(w10_KuriboSubModel);
    omDelObj(obj);
    omDelPrcObj(NULL);
}

// Lower Game Guy (board object 0x3E) to the current player.
void w10_GameGuyDescendProc(void) {
    s32 *state = HuPrcCurrentGet()->user_data;
    s32 waiting;
    GW_PLAYER *player = MBPlayerGet(-1);
    Process *proc;

    w10_DescendModel = MBModelCreate(0x3E, 0);
    MBModelTempAllocFree(w10_DescendModel);
    HuVecCopy3F(&w10_DescendModel->coords, &player->player_obj->coords);
    w10_DescendModel->velocity.x = 100.0f;
    do {
        w10_DescendModel->velocity.x -= 2.0f;
        HuPrcVSleep();
    } while (w10_DescendModel->velocity.x >= 30.0f);
    waiting = 1;
    proc = MBModelFloatCreate(w10_DescendModel, 5.0f, 2.0f);
    *state = waiting;
    do {
        HuPrcVSleep();
    } while (*state == 1);
    omDelPrcObj(proc);
    while (w10_DescendModel->velocity.x < 100.0f) {
        w10_DescendModel->velocity.x += 2.0f;
        HuPrcVSleep();
    }
    *state = 3;
    MBModelKill(w10_DescendModel);
    omDelPrcObj(0);
}

extern s32 w10_PopupType;
void MBModelDispFlagOn(Object* object);
u16 MBMotionStartCheck(Object* object);
extern u32 w10_ToadMotionFiles;
extern u32 w10_BabyBowserMotionFiles;

// Pop a model up at a space, show a character in it, then shrink it away.
void w10_PopupProc(void) {
    s32 *state;
    Object *m1;
    Object *m2;
    f32 k;
    f32 t;
    s16 id;
    s32 num;

    state = HuPrcCurrentGet()->user_data;
    num = w10_PopupType;
    id = num ? 0x31 : 0x30;
    HuAudFXPlay(0x114);
    m1 = MBModelCreate(id, NULL);
    MBModelTempAllocFree(m1);
    HuVecCopyXYZ(&m1->rot, 0.0f, 0.0f, 1.0f);
    m1->scale.y = 0.0f;
    MBMotionSet(m1, -1, 1);
    MBModelDispFlagOn(m1);
    HuVecCopy3F(&m1->coords, &MBMasuGet(0x2B)->coords);
    if (w10_PopupType) {
        m2 = MBModelCreate(0x39, &w10_BabyBowserMotionFiles);
    } else {
        m2 = MBModelCreate(0x1B, &w10_ToadMotionFiles);
    }
    MBModelTempAllocFree(m2);
    HuVecCopy3F(&m2->rot, &m1->rot);
    HuVecCopy3F(&m2->coords, &m1->coords);
    m2->scale.y = m2->scale.x = m2->scale.z = 1.2f;
    MBModelDispOff(m2);
    k = 1.0f / sindf(50.0f);
    for (t = 0.0f; t < 90.0f; t += 11.25f) {
        m1->scale.y = sindf(t) * k;
        m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
        m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
        HuPrcVSleep();
    }
    for (; t > 50.0f; t -= 11.25f) {
        m1->scale.y = sindf(t) * k;
        m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
        m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
        HuPrcVSleep();
    }
    m1->scale.y = m1->scale.x = m1->scale.z = 1.0f;
    MBModelDispFlagOn(m2);
    MBMotionSet(m1, -1, 0);
    Hu3DMotionSpeedSet(m1->omObj1->model[0], 1.2f);
    while (!MBMotionCheck(m1)) {
        HuPrcVSleep();
    }
    MBMotionSet(m2, 0, 0);
    HuAudFXPlay(w10_PopupType ? 0x2A0 : 0x298);
    while (!MBMotionCheck(m2)) {
        HuPrcVSleep();
    }
    MBMotionSet(m2, -1, 2);
    num = 1;
    *state = num;
    while (*state == num) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x115);
    MBMotionSet(m1, -1, 4);
    Hu3DMotionSpeedSet(m1->omObj1->model[0], 1.2f);
    Hu3DMotionTimeSet(m1->omObj1->model[0], D_800CCF58_main[HmfModelData[m1->omObj1->model[0]].unk02].unk02);
    while (!MBMotionStartCheck(m1)) {
        HuPrcVSleep();
    }
    MBModelDispOff(m2);
    k = 1.0f / sindf(50.0f);
    for (t = 50.0f; t < 90.0f; t += 11.25f) {
        m1->scale.y = sindf(t) * k;
        m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
        m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
        HuPrcVSleep();
    }
    for (t = 90.0f; t > 0.0f; t -= 11.25f) {
        m1->scale.y = sindf(t) * k;
        m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
        m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
        HuPrcVSleep();
    }
    m1->scale.y = 0.0f;
    m1->scale.x = 0.0f;
    m1->scale.z = 0.0f;
    MBModelKill(m1);
    MBModelKill(m2);
    *state = 3;
    omDelPrcObj(NULL);
}

extern s32 w10_DemoPanelState[4];

// Panel with a face and a state icon for each player during the demonstration.
void w10_DemoPanelProc(void) {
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
    base = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300F8);
    spr[0][0] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FB);
    spr[0][1] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300F9);
    spr[0][2] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FA);
    spr[0][3] = HuSprResRead(data);
    DataClose(data);
    data = DataRead(0x1300FC);
    num = HuSprResRead(data);
    DataClose(data);
    do {
        data = DataRead((GwPlayer[i].chr + 8) | 0x210000);
        spr[1][i] = HuSprResRead(data);
        DataClose(data);
        i++;
    } while (i < 4);

    grp = HuSprGrpCreate(1, 5);
    HuSprResSet(grp, 0, base, 0);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1008);
    HuSprPriSet(grp, 0, 0x1000);
    HuSprPosSet(grp, 0, 0xA0, 0x5A);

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

    help = MBHelpWinCreate(0x14, 0xA0, 1);
    for (i = 0; i < 4; i++) {
        cgrp = spr[2][i] = HuSprGrpCreate(6, 5);
        HuSprResSet(cgrp, 0, num, 0);
        HuSprAnmModeSet(cgrp, 0, 0);
        HuSprAttrReset(cgrp, 0, 0xFFFF);
        if (w10_DemoPanelState[i] != 0) {
            HuSprAttrSet(cgrp, 0, 8);
        } else {
            HuSprAttrSet(cgrp, 0, 0x8000);
        }
        HuSprPriSet(cgrp, 0, 0x1000);
        HuSprParentSet(cgrp, 0, -1);
        HuSprResSet(cgrp, 1, spr[1][i], 0);
        HuSprAnmModeSet(cgrp, 1, 0);
        HuSprAttrReset(cgrp, 1, 0xFFFF);
        if (w10_DemoPanelState[i] != 0) {
            HuSprAttrSet(cgrp, 1, 8);
        } else {
            HuSprAttrSet(cgrp, 1, 0x8000);
        }
        HuSprPriSet(cgrp, 1, 0x1000);
        HuSprPosSet(cgrp, 1, 0, -9);
        HuSprParentSet(cgrp, 1, 0);
        for (j = 0; j < 4; j++) {
            HuSprResSet(cgrp, j + 2, spr[0][j], 0);
            HuSprAnmModeSet(cgrp, j + 2, 1);
            HuSprAttrReset(cgrp, j + 2, 0xFFFF);
            if (w10_DemoPanelState[i] == j + 1) {
                HuSprAttrSet(cgrp, j + 2, 8);
            } else {
                HuSprAttrSet(cgrp, j + 2, 0x8000);
            }
            HuSprPriSet(cgrp, j + 2, 0x1000);
            HuSprPosSet(cgrp, j + 2, 0, 9);
            HuSprParentSet(cgrp, j + 2, 0);
        }
        HuSprPosSet(cgrp, 0, i * 70 + 55, 200);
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
        HuSprAlphaSet(grp, 0, alpha);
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
        switch (w10_DemoPanelState[i]) {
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

// Show the model at space 0x2E until told to stop.
void w10_SpinModelProc(void) {
    Object *obj;

    w10_SpinF = 0;
    obj = MBModelCreate(0x4E, NULL);
    w10_SpinModel = obj;
    MBModelTempAllocFree(obj);
    HuVecCopy3F(&obj->coords, &MBMasuGet(0x2E)->coords);
    HuVecCopyXYZ(&obj->rot, 0.0f, 0.0f, -1.0f);
    obj->velocity.x = 15.0f;
    while (w10_SpinF == 0) {
        HuPrcVSleep();
    }
    while (w10_SpinF != 0) {
        obj->omObj1->rot.z -= 15.0f;
        if (obj->omObj1->rot.z < 0.0f) {
            obj->omObj1->rot.z += 360.0f;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

typedef struct W10RunWork {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 place;
    /* 0x0C */ s32 unk0C;
} W10RunWork; // sizeof 0x10
typedef struct W10Offset {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
} W10Offset; // sizeof 8
extern W10Offset w10_PlaceOffsetTbl[];
Process *MBVecTurnCreate(Vec* from, Vec* to, Vec* out, s32 frames);
void MBPlayerTurnMasu(s32, s32, s32);
Process *MBPosStepCreate(Vec* from, Vec* to, Vec* out, f32 speed);
Process *MBPosStepEndCreate(Vec* from, Vec* to, Vec* out, f32 speed);
void MBModelJumpSet(Object* object, f32 speed, f32 gravity);
void MBModelJumpWait(Object *);
void MBPlayerMotionShiftSet(s32 playerNo, s16 motionNo, s16 start, s16 blendTime, u16 attr);

// Demonstration run: react as the spinning model gets close (player 2 jumps it).
void w10_DemoRunProc(void) {
    Vec pos;
    W10RunWork *work;
    Object *target;
    GW_PLAYER *player;
    Object *obj;
    Process *process;
    SpaceData *from;
    SpaceData *to;
    s32 place;

    work = HuPrcCurrentGet()->user_data;
    target = w10_SpinModel;
    player = MBPlayerGet(work->player);
    obj = player->player_obj;
    place = work->place;
    process = HuPrcCurrentGet();
    MBPlayerTurnMasu((s16)work->player, 8, 0x2E);
    while (HuVecDistance(&obj->coords, &target->coords) > place * 20.0f + 30.0f + 20.0f) {
        HuPrcVSleep();
    }
    w10_DemoPanelState[work->player] = 2;
    while (HuVecDistance(&obj->coords, &target->coords) > place * 20.0f + 30.0f) {
        HuPrcVSleep();
    }
    if (work->player == 1) {
        w10_DemoPanelState[1] = 3;
        CharFXPlayPlayer(0x274, work->player);
        CharFXPlayPlayer(0x3A, work->player);
        if (work->player == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, 2, 0);
        } else {
            MBMotionSet(obj, 2, 0);
        }
        MBModelJumpSet(obj, 7.0f, -0.45f);
        MBModelJumpWait(obj);
        CharFXPlayPlayer(0x31, work->player);
        MBPlayerMotionShiftSet(work->player, -1, 0, 5, 2);
        if (work->player == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, -1, 2);
        } else {
            MBMotionSet(obj, -1, 2);
        }
    } else {
        w10_DemoPanelState[work->player] = 4;
        CharFXPlayPlayer(0x286, work->player);
        if (work->player == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, 1, 2);
        } else {
            MBMotionSet(obj, 1, 2);
        }
        from = MBMasuGet(0x26);
        to = MBMasuGet(0x10);
        HuVecCopy3F(&pos, &from->coords);
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(process, MBPosStepEndCreate(&obj->coords, &pos, &obj->coords, 2.0f));
        HuPrcChildWait();
        HuVecCopy3F(&pos, &to->coords);
        pos.x += w10_PlaceOffsetTbl[place].x;
        pos.z += w10_PlaceOffsetTbl[place].z;
        MBVecDirGet(&obj->coords, &pos, &obj->rot);
        HuPrcChildLink(process, MBPosStepCreate(&obj->coords, &pos, &obj->coords, 2.0f));
        HuPrcChildWait();
        if (work->player == GwSystem.current_player_index) {
            MBPlayerMotionSet(-1, -1, 2);
        } else {
            MBMotionSet(obj, -1, 2);
        }
        HuVecCopyXYZ(&pos, 0.0f, 0.0f, 1.0f);
        MBVecTurnCreate(&player->player_obj->rot, &pos, &player->player_obj->rot, 5);
        HuPrcSleep(5);
    }
    omDelPrcObj(NULL);
}

extern s32 w10_GuideFaceStartId;
extern s32 w10_GuideFaceId;
extern u32 w10_KoopaMotionFiles;
extern s32 w10_PopupType;
extern s32 w10_PauseOffF;
extern UnkMBGuideData *w10_Guide;
extern Process *w10_DemoPanelProcess;
void MBCameraFocusVecSet(Vec *pos);
void MBExit(void);
UnkMBGuideData *MBGuideCreate(u32* motionList, s32 ofsY);
void MBGuideFaceCreate(Object *object, s16 variant, s16 chr, s32 dataNum);
void MBGuideFaceSet(Object* object, s32 dataNum);
void MBGuideKill(UnkMBGuideData* guide);
void MBMgCallClose(void);
void MBMgCallListCreate(s32 typeNo);
Process *MBMgCallTutorialCreate(void);
void MBModelDispOn(Object* object);
s32 MBStatusDispMoveSet(s32 mode);
void MBStatusHideAll(void);
void MBVecNormalize(Vec *vec);
void MBVsSprCreate(void);
void MBVsSprKill(void);
void MBModelDispFlagOn(Object* object);
u16 MBMotionStartCheck(Object* object);
void MBMgCallListStart(void);
Process *MBPosStepCreate(Vec* from, Vec* to, Vec* out, f32 speed);
s32 MBStatusMoveCheck(void);
void func_800F7108_shared_board(void);
void func_800F884C_shared_board(void);
void w10_PlayerNext(void);
void w10_PlayerWalk(void);
void w10_GameGuyDescendProc(void);
void w10_PopupProc(void);
void w10_DemoRunProc(void);
void w10_KakusiExplainExec(W10Window *win);
#define W10_MES(n) w10_MesExec((W10Window *)w10_Guide, n)
#define W10_STEP(n)          \
    w10_PictureKill(spr);  \
    w10_MasuEffectExec();     \
    w10_ScissorWipeOutExec();     \
    w10_PlayerNext();     \
    w10_CameraSnap(NULL); \
    w10_ScissorWipeInExec();     \
    w10_StatusColorUpdate();     \
    w10_TurnTelopExec();     \
    w10_DiceExec(n);    \
    w10_PlayerWalk();     \
    HuPrcVSleep()

void MBGuidePosSet(UnkMBGuideData* guide, s16 x, s16 ofsY);

// The tutorial script.
void w10_TutorialProc(void) {
    s32 flag;
    Vec *pp;
    Vec *dp;
    Process *prc;
    W10SprWork *spr;
    SpaceData *from;
    SpaceData *to;
    Object *m1;
    Object *m2;
    Vec *src;
    SpaceData *masu;
    Vec *v;
    Process *p;
    s32 *w1;
    s32 *w2;
    s32 *w3;
    f32 t;
    f32 k;
    s16 se;
    s32 i;
    s32 j;

    prc = HuPrcCurrentGet();
    GwSystem.boardData.halfWordBytes[0] = 0;
    w10_PlayerComSet();
    w10_Guide = MBGuideCreate(0, 0);
    HuWinMesPalSet(w10_Guide->amount, 4, 0, 0xB0, 0xC0);
    HuVecCopyXYZ(&w10_Guide->obj->scale, 1.1f, 1.1f, 1.1f);
    w10_Guide->obj->coords.x -= 1.0f;
    w10_Guide->obj->coords.y -= 2.0f;
    MBGuideFaceCreate(w10_Guide->obj, 2, 0xF, w10_GuideFaceStartId);
    MBGuidePosSet(w10_Guide, 0x42, 0);
    HuWinAttrChange(w10_Guide->amount, 0x40, 0x40);
    w10_PlayerColorReset();
    w10_StatusColorUpdate();
    HuPrcSleep(3);
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(3);
    W10_MES(0x1608);
    w10_TurnTelopExec();
    W10_MES(0x1609);
    w10_DiceExec(1);
    W10_MES(0x160A);
    w10_PlayerWalk();
    HuPrcVSleep();
    W10_MES(0x160B);
    spr = w10_PictureCreate(0, 0x64, 0x5A);
    W10_MES(0x160C);
    W10_STEP(2);
    spr = w10_PictureCreate(1, 0x64, 0x5A);
    W10_MES(0x160D);
    w10_GuideMotionSet(-2);
    W10_STEP(3);
    spr = w10_PictureCreate(2, 0x64, 0x5A);
    W10_MES(0x160E);
    W10_STEP(5);
    spr = w10_PictureCreate(3, 0x64, 0x5A);
    W10_MES(0x160F);
    w10_PictureKill(spr);
    w10_MasuEffectExec();
    HuPrcSleep(0xA);
    W10_MES(0x1610);
    w10_ScissorWipeOutExec();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_ScissorWipeInExec();
    w10_PlayerColorReset();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(4);
    w10_PlayerWalk();
    HuPrcVSleep();
    spr = w10_PictureCreate(4, 0x64, 0x5A);
    W10_MES(0x1611);
    W10_STEP(5);
    spr = w10_PictureCreate(5, 0x64, 0x5A);
    W10_MES(0x1612);
    flag = 0;
    omAddPrcObj(w10_ToadDescendProc, 0x4800, 0, 0)->user_data = &flag;
    do {
        HuPrcVSleep();
    } while (flag == 0);
    W10_MES(0x1613);
    flag = 2;
    do {
        HuPrcVSleep();
    } while (flag == 2);
    HuPrcSleep(4);
    flag = 0;
    omAddPrcObj(w10_BabyBowserDescendProc, 0x4800, 0, 0)->user_data = &flag;
    do {
        HuPrcVSleep();
    } while (flag == 0);
    W10_MES(0x1614);
    flag = 2;
    do {
        HuPrcVSleep();
    } while (flag == 2);
    W10_STEP(1);
    spr = w10_PictureCreate(9, 0x64, 0x5A);
    flag = 0;
    omAddPrcObj(w10_KuriboDescendProc, 0x4800, 0, 0)->user_data = &flag;
    while (flag == 0) {
        HuPrcVSleep();
    }
    W10_MES(0x1615);
    flag = 2;
    do {
        HuPrcVSleep();
    } while (flag == 2);
    W10_STEP(1);
    spr = w10_PictureCreate(6, 0x64, 0x5A);
    flag = 0;
    omAddPrcObj(w10_GameGuyDescendProc, 0x4800, 0, 0)->user_data = &flag;
    while (flag == 0) {
        HuPrcVSleep();
    }
    W10_MES(0x1616);
    flag = 2;
    do {
        HuPrcVSleep();
    } while (flag == 2);
    w10_PictureKill(spr);
    w10_MasuEffectExec();
    w10_ScissorWipeOutExec();
    w10_PlayerNext();
    w10_CameraSnap(NULL);
    w10_ScissorWipeInExec();
    w10_StatusColorUpdate();
    w10_TurnTelopExec();
    w10_DiceExec(1);
    w10_PlayerWalk();
    w10_KakusiExplainExec(w10_Guide);
    w10_MasuEffectExec();
    func_800F7108_shared_board();
    W10_MES(0x161A);
    MBStatusDispMoveSet(4);
    w10_GuideMove(w10_Guide, -30);
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    W10_MES(0x161B);
    HuPrcChildLink(prc, MBMgCallTutorialCreate());
    HuPrcChildWait();
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 1);
    HuPrcSleep(0x1E);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    W10_MES(0x161C);
    MBVsSprKill();
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 1);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    W10_MES(0x161D);
    MBVsSprKill();
    MBStatusColorSet(0, 1);
    MBStatusColorSet(1, 2);
    MBStatusColorSet(2, 2);
    MBStatusColorSet(3, 2);
    MBStatusDispMoveSet(2);
    MBVsSprCreate();
    while (MBStatusMoveCheck() != 0) {
        HuPrcVSleep();
    }
    W10_MES(0x161E);
    MBStatusColorSet(0, 2);
    MBStatusColorSet(1, 1);
    MBStatusColorSet(2, 1);
    MBStatusColorSet(3, 1);
    W10_MES(0x161F);
    HuPrcSleep(0xF);
    HuPrcSleep(1);
    GwSystem.minigame_index = -1;
    MBMgCallListCreate(-1);
    W10_MES(0x1620);
    MBMgCallListStart();
    MBStatusDispMoveSet(5);
    while (GwSystem.minigame_index == -1) {
        HuPrcVSleep();
    }
    MBVsSprKill();
    MBMgCallClose();
    W10_MES(0x1621);
    MBStatusHideAll();
    MBBackDecodeSlow();
    Hu3DMotionClear(MBPlayerGet(0)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(1)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(2)->player_obj->omObj1->model[0]);
    Hu3DMotionClear(MBPlayerGet(3)->player_obj->omObj1->model[0]);
    w10_GuideMove(w10_Guide, 105);
    W10_MES(0x1622);
    w10_CameraMasuSet(0x2D);
    w10_CameraMoveWait();
    {
        Vec dir;
        Vec pos;

        from = MBMasuGet(0x2D);
        to = MBMasuGet(0x15);
        HuAudFXPlay(0x114);
        m1 = MBModelCreate(0x32, NULL);
        MBModelTempAllocFree(m1);
        dp = &dir;
        HuVecSubtract(dp, &to->coords, &from->coords);
        MBVecNormalize(dp);
        HuVecCopy3F(&m1->rot, dp);
        m1->scale.y = 0.0f;
        HuVecCopy3F(&m1->coords, &from->coords);
        MBMotionSet(m1, -1, 1);
        MBModelDispFlagOn(m1);
        m2 = MBModelCreate(0x35, &w10_KoopaMotionFiles);
        MBModelTempAllocFree(m2);
        HuVecCopy3F(&m2->rot, dp);
        HuVecCopy3F(&m2->coords, &from->coords);
        m2->scale.y = m2->scale.x = m2->scale.z = 1.2f;
        MBModelDispOff(m2);
        k = 1.0f / sindf(50.0f);
        for (t = 0.0f; t < 90.0f; t += 11.25f) {
            m1->scale.y = sindf(t) * k;
            m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        for (; t > 50.0f; t -= 11.25f) {
            m1->scale.y = sindf(t) * k;
            m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        m1->scale.z = m1->scale.x = m1->scale.y = 1.0f;
        MBModelDispFlagOn(m2);
        MBMotionSet(m1, -1, 0);
        Hu3DMotionSpeedSet(m1->omObj1->model[0], 1.2f);
        while (!MBMotionCheck(m1)) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x259);
        MBMotionSet(m2, 0, 0);
        while (!MBMotionCheck(m2)) {
            HuPrcVSleep();
        }
        MBMotionSet(m2, -1, 2);
        W10_MES(0x1623);
        HuPrcSleep(0xA);
        HuAudFXPlay(0x115);
        MBMotionSet(m1, -1, 4);
        Hu3DMotionSpeedSet(m1->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(m1->omObj1->model[0], D_800CCF58_main[HmfModelData[m1->omObj1->model[0]].unk02].unk02);
        while (!MBMotionStartCheck(m1)) {
            HuPrcVSleep();
        }
        MBModelDispOff(m2);
        k = 1.0f / sindf(50.0f);
        for (t = 50.0f; t < 90.0f; t += 11.25f) {
            m1->scale.y = sindf(t) * k;
            m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        for (t = 90.0f; t > 0.0f; t -= 11.25f) {
            m1->scale.y = sindf(t) * k;
            m1->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m1->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        m1->scale.y = 0.0f;
        m1->scale.x = 0.0f;
        m1->scale.z = 0.0f;
        MBModelKill(m1);
        MBModelKill(m2);
        w10_CameraMasuSet(0x2A);
        w10_CameraMoveWait();
        W10_MES(0x1624);
        HuPrcSleep(0xA);
        flag = 0;
        w10_PopupType = 0;
        omAddPrcObj(w10_PopupProc, 0x4800, 0, 0)->user_data = &flag;
        while (flag == 0) {
            HuPrcVSleep();
        }
        w10_MesDrawWait((W10WindowArgs *)w10_Guide, 0x1625);
        flag = 2;
        do {
            HuPrcVSleep();
        } while (flag != 3);
        flag = 0;
        w10_PopupType = 1;
        omAddPrcObj(w10_PopupProc, 0x4800, 0, 0)->user_data = &flag;
        while (flag == 0) {
            HuPrcVSleep();
        }
        w10_MesExecAllPad((W10WindowArgs *)w10_Guide, 0x1626);
        flag = 2;
        do {
            HuPrcVSleep();
        } while (flag != 3);
        W10_MES(0x1627);
        W10_MES(0x1628);
        w10_CameraMasuSet(0x25);
        w10_CameraMoveWait();
        HuAudFXPlay(0x159);
        W10_MES(0x1629);
        HuPrcSleep(0xA);
        w10_CameraMasuSet(0x24);
        w10_CameraMoveWait();
        HuAudFXPlay(0x125);
        m2 = MBModelCreate(0x33, NULL);
        Hu3DModelRemakeStatic(m2->omObj1->model[0]);
        MBModelTempAllocFree(m2);
        HuVecCopyXYZ(&m2->rot, 1.0f, 0.0f, 0.0f);
        m2->scale.y = 0.0f;
        HuVecCopy3F(&m2->coords, &MBMasuGet(0x24)->coords);
        MBMotionSet(m2, -1, 1);
        MBModelDispOn(m2);
        k = 1.0f / sindf(50.0f);
        for (t = 0.0f; t < 90.0f; t += 11.25f) {
            m2->scale.y = sindf(t) * k;
            m2->scale.x = sindf(t) * k * 0.99f + 0.01f;
            m2->scale.z = sindf(t) * k * 0.99f + 0.01f;
            HuPrcVSleep();
        }
        for (; t > 50.0f; t -= 11.25f) {
            m2->scale.y = sindf(t) * k;
            m2->scale.x = sindf(t) * k * 0.99f + 0.01f;
            m2->scale.z = sindf(t) * k * 0.99f + 0.01f;
            HuPrcVSleep();
        }
        m2->scale.z = m2->scale.x = m2->scale.y = 1.0f;
        MBMotionSet(m2, -1, 0);
        Hu3DMotionSpeedSet(m2->omObj1->model[0], 1.2f);
        while (!MBMotionCheck(m2)) {
            HuPrcVSleep();
        }
        HuAudFXPlay(0x257);
        i = 0;
        MBModelDispOn(w10_Masu24Model);
        for (; i < 256; i += 12) {
            Hu3DModelTPLvlSet(w10_Masu24Model->omObj1->model[0], i);
            Hu3DModelTPLvlSet(w10_Masu24Model->omObj2->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(w10_Masu24Model->omObj1->model[0], 255);
        Hu3DModelTPLvlSet(w10_Masu24Model->omObj2->model[0], 255);
        W10_MES(0x162A);
        for (i = 255; i >= 0; i -= 12) {
            Hu3DModelTPLvlSet(w10_Masu24Model->omObj1->model[0], i);
            Hu3DModelTPLvlSet(w10_Masu24Model->omObj2->model[0], i);
            HuPrcVSleep();
        }
        Hu3DModelTPLvlSet(w10_Masu24Model->omObj1->model[0], 0);
        Hu3DModelTPLvlSet(w10_Masu24Model->omObj2->model[0], 0);
        MBModelDispOff(w10_Masu24Model);
        HuAudFXPlay(0x126);
        MBMotionSet(m2, -1, 4);
        Hu3DMotionSpeedSet(m2->omObj1->model[0], 1.2f);
        Hu3DMotionTimeSet(m2->omObj1->model[0], D_800CCF58_main[HmfModelData[m2->omObj1->model[0]].unk02].unk02);
        while (!MBMotionStartCheck(m2)) {
            HuPrcVSleep();
        }
        k = 1.0f / sindf(50.0f);
        for (t = 50.0f; t < 90.0f; t += 11.25f) {
            m2->scale.y = sindf(t) * k;
            m2->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m2->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        for (t = 90.0f; t > 0.0f; t -= 11.25f) {
            m2->scale.y = sindf(t) * k;
            m2->scale.x = sindf(t) * k * 0.2f + 0.8f;
            m2->scale.z = sindf(t) * k * 0.2f + 0.8f;
            HuPrcVSleep();
        }
        m2->scale.y = 0.0f;
        m2->scale.x = 0.0f;
        m2->scale.z = 0.0f;
        MBModelKill(m2);
        w10_GuideMove(w10_Guide, -30);
        w10_CameraMasuSet(0x22);
        w10_CameraMoveWait();
        w10_PauseOffF = 1;
        for (j = 0; j < 4; j++) {
            w10_DemoPanelState[j] = 0;
        }
        w10_DemoPanelProcess = omAddPrcObj(w10_DemoPanelProc, 0x4800, 0, 0);
        while (w10_DemoPanelProcess->user_data == NULL) {
            HuPrcVSleep();
        }
        W10_MES(0x162B);
        W10_MES(0x162C);
        w10_DemoPanelState[0] = 1;
        w10_DemoPanelState[1] = 1;
        w10_DemoPanelState[2] = 1;
        p = omAddPrcObj(w10_DemoRunProc, 0x4800, 0, 0x40);
        w1 = HuMemMemoryAlloc(p->heap, 0x20);
        p->user_data = w1;
        w1[0] = 0;
        w1[1] = 0;
        w1[2] = 0;
        w1[3] = 0;
        p = omAddPrcObj(w10_DemoRunProc, 0x4800, 0, 0x40);
        w2 = HuMemMemoryAlloc(p->heap, 0x20);
        p->user_data = w2;
        w2[0] = 1;
        w2[1] = 0;
        w2[2] = 0;
        w2[3] = 0;
        p = omAddPrcObj(w10_DemoRunProc, 0x4800, 0, 0x40);
        w3 = HuMemMemoryAlloc(p->heap, 0x20);
        p->user_data = w3;
        w3[0] = 2;
        w3[1] = 0;
        w3[2] = 1;
        w3[3] = 0;
        se = HuAudFXPlay(0x185);
        w10_SpinF = 1;
        masu = MBMasuGet(0x26);
        pp = &pos;
        src = &masu->coords;
        HuVecCopy3F(pp, src);
        pos.x += 100.0f;
        v = &w10_SpinModel->coords;
        HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(v, pp, v, 2.0f));
        w10_CameraMasuSet(-2);
        HuVecCopy3F(&w10_CameraPos, &MBMasuGet(0x22)->coords);
        MBCameraFocusVecSet(&w10_CameraPos);
        HuPrcChildLink(HuPrcCurrentGet(), MBPosStepCreate(&w10_CameraPos, src, &w10_CameraPos, 2.0f));
        HuPrcChildWait();
        HuAudFXFadeOut(se, 0x1E);
        w10_DemoPanelState[0] = -1;
        w10_PauseOffF = 0;
        w10_GuideMove(w10_Guide, 105);
        W10_MES(0x162D);
        w10_PanelOpen(0xA0, 0x4C);
        HuPrcSleep(0xA);
        w10_ImageCreate(0, 0xA0, 0x4C);
        W10_MES(0x162E);
        w10_ImageKill();
        w10_ImageCreate(1, 0xA0, 0x4C);
        W10_MES(0x162F);
        w10_ImageKill();
        w10_ImageCreate(2, 0xA0, 0x4C);
        W10_MES(0x1630);
        w10_ImageKill();
        HuPrcSleep(0xA);
        w10_PanelClose();
        HuPrcSleep(0xA);
        W10_MES(0x1631);
        W10_MES(0x1632);
        MBGuideFaceSet(w10_Guide->obj, w10_GuideFaceId);
        HuPrcSleep(0x1E);
        HuAudSeqFadeOut(0x3C);
        WipeCreateOut(2, 0x10);
        WipeColorSet(0xFF, 0xFF, 0xFF);
        HuPrcSleep(0x10);
        MBGuideKill(w10_Guide);
        MBExit();
        func_800F884C_shared_board();
        omOvlReturnEx(1);
        omOvlKill();
        HuPrcVSleep();
    }
}

Process *MBKakusiStarCreate(s32);
Process *MBKakusiCoinCreate(s32);
Process *MBKakusiItemCreate(s32, s32);
u8 MBHitBlockWaitGet(void);
void MBHitBlockWaitSet(void);
void MBHitBlockWaitReset(void);

// Show the hidden star, item and coin blocks one after another.
void w10_KakusiExplainExec(W10Window *win) {
    GW_SYSTEM *sys = &GwSystem;
    Process *self = HuPrcCurrentGet();
    Process *proc;

    HuPrcChildLink(self, MBCameraZoomMotStart(1.6f));
    proc = MBKakusiStarCreate(sys->current_player_index);
    MBHitBlockWaitSet();
    HuPrcChildWait();
    w10_MesSet(win, 0x1617);
    MBHitBlockWaitReset();
    while (!MBHitBlockWaitGet()) {
        HuPrcVSleep();
    }
    w10_MesWait((W10WindowArgs *)win);
    MBHitBlockWaitReset();
    HuPrcChildLink(self, proc);
    HuPrcChildWait();
    proc = MBKakusiCoinCreate(sys->current_player_index);
    MBHitBlockWaitSet();
    MBHitBlockWaitReset();
    while (!MBHitBlockWaitGet()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(self, proc);
    HuPrcChildWait();
    w10_MesExec(win, 0x1618);
    proc = MBKakusiItemCreate(sys->current_player_index, 0);
    MBHitBlockWaitSet();
    MBHitBlockWaitReset();
    while (!MBHitBlockWaitGet()) {
        HuPrcVSleep();
    }
    HuPrcChildLink(self, proc);
    HuPrcChildWait();
    w10_MesExec(win, 0x1619);
    HuPrcChildLink(self, MBCameraZoomMotStart(1.3f));
    HuPrcChildWait();
    HuPrcSleep(1);
}

// Ask whether to quit the tutorial. Returns 1 for yes.
s16 w10_QuitConfirmExec(s32 player) {
    UnkBoard8 *back;
    UnkBoard8 *frame;
    void *data;
    s16 size[2];
    s16 win;
    s16 choice;

    HuAudSeqVolSet(0x60);
    back = MBSprSetCreate(1, 0);
    data = DataRead(0x13025D);
    back->model[0] = HuSprResRead(data);
    HuSprResSet(back->spriteGroup, 0, back->model[0], 0);
    HuSprPriSet(back->spriteGroup, 0, 9);
    HuSprAttrSet(back->spriteGroup, 0, 0x1000);
    HuSprPosSet(back->spriteGroup, 0, 0xA0, 0x78);
    HuSprScaleSet(back->spriteGroup, 0, 40.0f, 30.0f);
    HuSprColorAlphaSet(back->spriteGroup, 0, 0, 0, 0, 0xC0);
    DataClose(data);
    frame = MBSprSetCreate(2, 0);
    data = DataRead(0x130009);
    frame->model[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(frame->spriteGroup, 0, frame->model[0], 0);
    HuSprPriSet(frame->spriteGroup, 0, 8);
    HuSprAttrSet(frame->spriteGroup, 0, 0x1000);
    HuSprPosSet(frame->spriteGroup, 0, 0x9E, 0x78);
    HuSprColorSet(frame->spriteGroup, 0, 0x89, 0xCA, 0xB2);
    HuWinMesMaxSizeGet(1, size, 0x1633);
    win = HuWinCreate(0x49, 0x4B, size[0], size[1], 0, 2);
    HuWinPriSet(win, 5);
    HuWinBGTPLvlSet(win, 0);
    HuWinStub(win);
    HuWinMesPalSet(win, 7, 0, 0, 0xE0);
    HuWinMesPalSet(win, 0, 0x89, 0xCA, 0xB2);
    HuWinMesPalSet(win, 4, 0, 0x80, 0);
    HuWinBGColSet(win, 0x89, 0xCA, 0xB2);
    HuWinMesSet(win, 0x1633, -1, -1);
    HuWinMesSpeedSet(win, 0);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    HuWinPadMaskSet(win, 1 << player);
    choice = HuWinChoiceWait(win, 0, 0);
    HuWinKill(win);
    HuAudSeqVolSet(0x7F);
    MBSprSetKill(back);
    MBSprSetKill(frame);
    return choice == 1;
}

s16 MBPlayerTurnGet(void);
void MBDiceSoundStop(s32);
void MBDiceSoundResume(s32);
void func_800F884C_shared_board(void);
s16 w10_QuitConfirmExec(s32 player);
extern s32 w10_PauseOffF;

extern u8 D_800CC0BA_main;
extern s8 HmfPauseF;

// START opens the quit window.
void w10_PauseProc(void) {
    Vec2f pos;
    s32 turn;
    s32 i;

    w10_PauseOffF = 0;
    while (1) {
        HuPrcVSleep();
        if (WipeStatGet() != 0 || D_800CC0BA_main == 3) {
            continue;
        }
        turn = MBPlayerTurnGet();
        for (i = 0; i < 4; i++) {
            if (!(D_800C9520_main[i] & 0x1000) || w10_PauseOffF != 0) {
                continue;
            }
            MBDiceSoundStop(turn);
            MBCameraPos2DGet(&pos);
            MBCameraPos2DSet(&pos);
            D_800CB99C_main = 1;
            omAllPause();
            HmfPauseF = 1;
            if (w10_QuitConfirmExec(i)) {
                HuAudSeqFadeOut(90);
                WipeCreateOut(0, 16);
                HuPrcSleep(17);
                omDelPrcObj(w10_Masu25ModelProc);
                MBExit();
                func_800F884C_shared_board();
                omOvlReturnEx(1);
                omOvlKill();
                HuPrcVSleep();
            }
            HmfPauseF = 0;
            omAllResume();
            D_800CB99C_main = 0;
            MBDiceSoundResume(turn);
            break;
        }
    }
}

void MBObjectSetup(s32 backNo, s16 masuFileNo, s32 mapArg, s32 unused);
void MBVecDirGet(Vec *from, Vec *to, Vec *dir);
f32 MBVecAngleGet(Vec *vec);
void MBMasuArrowAngleAdd(f32 angle);
void MBMasuEventTblAdd(void *table);
void MBPlayerPosMasuSet(s16 playerNo, s16 spaceIdx);
void MBPlayerForwardSet(s16 playerNo);
s16 MBMasuLinkMasuIdGet(u16 linkIdx, u16 spaceIdx);
void MBMasuTypeListCreate(void);
void MBBackDecodeFast(void);
void MBCameraScrollDivSet(f32 div);
void MBCameraSpeedSet(f32 speed);
void w10_TutorialProc(void);
void w10_PauseProc(void);
extern s32 w10_MasuEvtTbl[];

// Set up the board.
void w10_BoardStart(void) {
    Vec dir;
    SpaceData *space;
    GW_PLAYER *player;
    s16 masu;
    s32 i;

    Hu3DCamInit(2);
    omInitObjMan(0x50, 0x28);
    omSysObjInit();
    HmfLightMaxSet(1);
    HmfLightColorSet(0, 0x78, 0x78, 0x78);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -100.0f, 100.0f, 300.0f);
    MBObjectSetup(0x15, 0x240, 0, 0);
    space = MBMasuGet(0x2A);
    MBVecDirGet(&space->coords, &MBMasuGet(0x2B)->coords, &dir);
    MBMasuArrowAngleAdd(MBVecAngleGet(&dir) + 180.0f);
    for (i = 0; i < 4; i++) {
        MBPlayerGet(i)->coin = 10;
    }
    w10_Masu25ModelInit();
    w10_Masu24ModelInit();
    w10_Masu2FModelInit();
    MBMasuEventTblAdd(w10_MasuEvtTbl);
    for (i = 0; i < 4; i++) {
        player = MBPlayerGet(i);
        masu = MBMasuLinkMasuIdGet(player->clink, player->cidx);
        MBPlayerPosMasuSet(i, masu);
        MBPlayerForwardSet(i);
    }
    MBMasuTypeListCreate();
    MBBackDecodeFast();
    MBCameraScrollDivSet(1.0f);
    MBCameraSpeedSet(-1.0f);
    MBCameraPos3DSet(&MBPlayerGet(-1)->player_obj->coords);
    omAddPrcObj(w10_TutorialProc, 0xEFFF, 0, 0);
    omAddPrcObj(w10_CameraProc, 0x1005, 0, 0);
    omPrcSetStatBit(omAddPrcObj(w10_PauseProc, 0x1005, 0, 0), 0x80);
    omAddPrcObj(w10_SpinModelProc, 0x4800, 0, 0);
}
