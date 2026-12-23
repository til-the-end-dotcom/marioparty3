#include "common.h"
#include "ovl_81.h"

#define UNK_ARR_SIZE 4

extern s32 D_800D41B0_main[];
extern u16 D_800D5546_main[];

extern omObjData *mbdBackLayerObj;
extern UnkBoard4 *mbdBackLayerSprSet;
extern s16 mbdBackLayerPos[UNK_ARR_SIZE][2];
extern UnkBoard4 *mbdBackLayerSpr;
extern Process *mbdBackLayerProc;
extern Object *mbdSmallModels[MBD_MAX_PLAYERS];
extern f32 mbdSavedCameraZoom;
extern Vec2f mbdSavedCameraPos2D;

f32 mbdSmallModelShadowTbl[] = {
    0.8999999762f, 0.8999999762f, 1.200000048f,
    1.100000024f, 1.100000024f,
    1.5f, 0.8999999762f, 1.200000048f
};

s16 mbdBackLayerLimitTbl[UNK_ARR_SIZE][2] = {
    { 0x22, 0x80 }, { 0x11E, 0x80 }, { 0xA0, 0x18 }, { 0xA0, 0xD8 }
};

s16 mbdBackLayerStartTbl[UNK_ARR_SIZE][2] = {
    { 0x0092, 0x0080 }, { 0x00AE, 0x0080 }, { 0x00A0, 0x006C }, { 0x00A0, 0x0084 }
};

s16 mbdBackLayerSpeedTbl[UNK_ARR_SIZE][2] = {
    { 0xFFF0, 0x0000 }, { 0x0010, 0x0000 }, { 0x0000, 0xFFF4 }, { 0x0000, 0x000C }
};

f32 mbdBackLayerRotTbl[UNK_ARR_SIZE] = {
    90.0f, -90.0f, 0.0f, 180.0f
};

s16 mbdBackLayerPosTbl[][2] = {
    { 0x00F0, 0x0034 }, { 0x00F0, 0x0034 }, { 0x00F0, 0x0034 }, { 0x00F0, 0x0034 }, { 0x00F0, 0x0034 }
};

s32 mbdBackLayerFileTbl[] = {
    0x00130117, 0x00130118, 0x00130119, 0x0013011A, 0x0013011B
};

s32 mbdBackLayerBaseFileTbl[] = {
    0x00130117, 0x00130136, 0x00130138, 0x0013013B, 0x0013013D, 0x0013013F
};

s32 mbdBackLayerSubFileTbl[] = {
    0x00130118, 0x00130137, 0x00130139, 0x0013013C, 0x0013013E, 0x00130140
};

s32 mbdSmallModelFileTbl[] = {
    0x001300B3, 0x001300B4, 0x001300B5, 0x001300B6, 0x001300B7, 0x001300B8, 0x001300B9, 0x001300BA
};

f32 mbdSmallModelScaleTbl[] = {
    0.6499999762f,
    0.6499999762f,
    0.6499999762f,
    0.6499999762f,
    0.6499999762f,
    0.5849999785f,
    0.6499999762f,
    0.6499999762f,
};

// Slide the four arrows out to their places near the screen edges.
void sMBDMapScrollArrowMain(omObjData *obj) {
    s32 i;

    for (i = 0; i < UNK_ARR_SIZE; i++) {
        mbdBackLayerPos[i][0] += mbdBackLayerSpeedTbl[i][0];
        mbdBackLayerPos[i][1] += mbdBackLayerSpeedTbl[i][1];
        if (mbdBackLayerSpeedTbl[i][0] < 0) {
            if (mbdBackLayerPos[i][0] < mbdBackLayerLimitTbl[i][0]) {
                mbdBackLayerPos[i][0] = mbdBackLayerLimitTbl[i][0];
            }
        }

        if (mbdBackLayerSpeedTbl[i][0] > 0) {
            if (mbdBackLayerPos[i][0] > mbdBackLayerLimitTbl[i][0]) {
                mbdBackLayerPos[i][0] = mbdBackLayerLimitTbl[i][0];
            }
        }

        if (mbdBackLayerSpeedTbl[i][1] < 0) {
            if (mbdBackLayerPos[i][1] < mbdBackLayerLimitTbl[i][1]) {
                mbdBackLayerPos[i][1] = mbdBackLayerLimitTbl[i][1];
            }
        }

        if (mbdBackLayerSpeedTbl[i][1] > 0) {
            if (mbdBackLayerPos[i][1] > mbdBackLayerLimitTbl[i][1]) {
                mbdBackLayerPos[i][1] = mbdBackLayerLimitTbl[i][1];
            }
        }
        HuSprPosSet(mbdBackLayerSprSet->group, i, mbdBackLayerPos[i][0], mbdBackLayerPos[i][1]);
    }
}

// Create the map view arrows.
UnkBoard4 *sMBDMapScrollArrowCreate(void) {
    UnkBoard4 *set;
    omObjData *obj;
    void *data;
    s32 i;

    set = MBDSprSetCreate(4, 0);
    mbdBackLayerSprSet = set;
    data = DataRead(0x001301D4);

    for (i = 0; i < UNK_ARR_SIZE; i++) {
        set->sprites[i] = HuSprResRead(data);
        HuSprResSet(set->group, i, set->sprites[i], 0);
        HuSprPriSet(set->group, i, 0);
        HuSprAttrSet(set->group, i, 0x8000);
        HuSprPosSet(set->group, i, mbdBackLayerStartTbl[i][0], mbdBackLayerStartTbl[i][1]);
        mbdBackLayerPos[i][0] = mbdBackLayerStartTbl[i][0];
        mbdBackLayerPos[i][1] = mbdBackLayerStartTbl[i][1];
        HuSprZRotSet(set->group, i, mbdBackLayerRotTbl[i]);
    }

    DataClose(data);
    obj = omAddObj(0x1000, 0, 0, -1, sMBDMapScrollArrowMain);
    mbdBackLayerObj = obj;
    omSetStatBit(obj, 0x20);
    return set;
}

// Remove the map view arrows.
void sMBDMapScrollArrowKill(UnkBoard4 *set) {
    omDelObj(mbdBackLayerObj);
    MBDSprSetKill(set);
}

// Hide the arrows whose bit is set (directions the camera cannot move).
void sMBDMapScrollArrowDispSet(UnkBoard4 *set, u16 hideBits) {
    s32 bits;
    s32 i;

    for (i = 0; i < 4; i++) {
        bits = hideBits >> i;
        if (bits & 1) {
            HuSprAttrSet(set->group, i, 0x8000);
        } else {
            HuSprAttrReset(set->group, i, 0x8000);
        }
    }
}

// Scroll the map view layers with the camera.
void sMBDBackLayerScroll(UnkBoard4 *set, s32 marker) {
    Vec2f camPos;
    Vec2f screenPos;

    MBDCameraPos2DGet(&camPos);
    HuSprPosSet(set->group, 2, (mbdBackLayerPosTbl[2][0] + (camPos.x / 9.0f)), (mbdBackLayerPosTbl[2][1] + (camPos.y / 9.0f)));
    MBDCamera3Dto2D(&GwPlayer[0].player_obj->coords, &screenPos);
    HuSprPosSet(set->group, 3, (mbdBackLayerPosTbl[3][0] + (camPos.x / 9.0f) + ((screenPos.x - 160.0f) / 9.0f)), ((mbdBackLayerPosTbl[3][1] + (camPos.y / 9.0f) + ((screenPos.y - 120.0f) / 9.0f)) - 4.0f));
    MBDCamera3Dto2D(&GwPlayer[1].player_obj->coords, &screenPos);
    HuSprPosSet(set->group, 4, (mbdBackLayerPosTbl[4][0] + (camPos.x / 9.0f) + ((screenPos.x - 160.0f) / 9.0f)), ((mbdBackLayerPosTbl[4][1] + (camPos.y / 9.0f) + ((screenPos.y - 120.0f) / 9.0f)) - 4.0f));

    if (marker == 0) {
        HuSprAttrSet(set->group, 3, 0x8000);
        HuSprAttrReset(set->group, 4, 0x8000);
        return;
    }

    HuSprAttrReset(set->group, 3, 0x8000);
    HuSprAttrSet(set->group, 4, 0x8000);
}

// Scroll the layers every frame, switching which player marker shows every 32 frames.
void sMBDBackLayerProc(void) {
    s32 counter = 32;

    while (1) {
        UnkBoard4 *data = mbdBackLayerSpr;
        s32 adjusted = (counter < 0) ? (counter + 0x1F) : counter;
        sMBDBackLayerScroll(data, adjusted >> 5);

        counter++;
        if (counter >= 64) {
            counter = 0;
        }

        HuPrcVSleep();
    }
}

// Create the map view layers.
void *MBDBackLayerCreate(void) {
    UnkBoard4 *set;
    void *data;
    s32 i;

    set = MBDSprSetCreate(5, 0);
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            data = DataRead(mbdBackLayerBaseFileTbl[GwSystem.current_board_index]);
        } else if (i == 1) {
            data = DataRead(mbdBackLayerSubFileTbl[GwSystem.current_board_index]);
        } else {
            data = DataRead(mbdBackLayerFileTbl[i]);
        }

        set->sprites[i] = HuSprResRead(data);
        HuSprResSet(set->group, i, set->sprites[i], 0);
        HuSprPriSet(set->group, i, 0);
        if (i == 0) {
            HuSprAttrSet(set->group, 0, 0x1000);
            HuSprAlphaSet(set->group, 0, 0x80U);
        } else {
            HuSprAttrSet(set->group, i, 0);
        }
        HuSprPosSet(set->group, i, mbdBackLayerPosTbl[i][0], mbdBackLayerPosTbl[i][1]);
        DataClose(data);
    }
    mbdBackLayerProc = omAddPrcObj(sMBDBackLayerProc, 0x1005, 0, 0);
    sMBDBackLayerScroll(set, 1);
    return set;
}

// Remove the map view layers.
void MBDBackLayerKill(UnkBoard4 *set) {
    MBDSprSetKill(set);
    omDelPrcObj(mbdBackLayerProc);
}

// Show small player models for the map view.
void MBDPlayerSmallModelCreate(void) {
    GW_PLAYER *player;
    s32 i;
    Object **obj;
    Object *model;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        player = MBDGetPlayerStruct(i);
        mbdSmallModels[i] = MBDModelFileCreate(mbdSmallModelFileTbl[player->chr], 9, 1.0f, mbdSmallModelShadowTbl[player->chr], 0);
        obj = &mbdSmallModels[i]; // TODO: this is odd
        Hu3DModelScaleSet(mbdSmallModels[i]->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet((*obj)->omObj2->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&(*obj)->scale, mbdSmallModelScaleTbl[player->chr], mbdSmallModelScaleTbl[player->chr], mbdSmallModelScaleTbl[player->chr]);
    }

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        player = MBDGetPlayerStruct(i);
        model = player->player_obj;
        player->player_obj = mbdSmallModels[i];
        mbdSmallModels[i] = model;
    }

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        MBDPlayerMakeWay(i, 1);
    }

    HuPrcVSleep();

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        MBDModelDispOff(mbdSmallModels[i]);
    }
}

// Put the normal player models back.
void MBDPlayerSmallModelRestore(void) {
    GW_PLAYER *player;
    Object *model;
    s32 i;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        player = MBDGetPlayerStruct(i);
        model = player->player_obj;
        player->player_obj = mbdSmallModels[i];
        mbdSmallModels[i] = model;
    }

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        player = MBDGetPlayerStruct(i);
        MBDModelDispOn(player->player_obj);
        MBDModelKill(mbdSmallModels[i]);
    }
}

// Switch to the small player models for the map view.
void sMBDMapScrollEnd(void) {
    MBDPlayerSmallModelCreate();
    MBDPartnerMotionReset(0);
    MBDPartnerMotionReset(1);
}

// Leave the map view.
void MBDMapViewRestore(void) {
    MBDPlayerSmallModelRestore();
    MBDStatusShowAll();
    MBDPartnerMotionSet(GwSystem.current_player_index, 0, -1, 2);
    MBDPartnerMotionSet(GwSystem.current_player_index, 1, -1, 2);
}

// Move the view with the D-pad/stick until the player leaves, then restore the camera.
void sMBDMapScrollProc(void) {
    Vec2f pos;
    f32 zoomSpeed;
    f32 speed;
    s16 *unused;
    s32 padNo;
    UnkBoard4 *arrows;
    s32 helpWin1;
    s16 hideTime;
    s32 helpWin2;
    s32 hadNumber;
    s16 sixteen;
    f32 sixteenFloat;

    helpWin2 = 0;

    // TODO: do-while(0) required for matching
    do {
        padNo = (s32)HuPrcCurrentGet()->user_data;
        hadNumber = 0;
        hideTime = 0;
        speed = MBDCameraSpeedGet();
        if ((MBDOvlReturnCheck()) == 0) {
            hadNumber = MBDDiceNumberKill(GwSystem.current_player_index);
            MBDDiceBlockDispOff(GwSystem.current_player_index);
            HuAudSeqVolSet(0x60);
        }
        sMBDMapScrollEnd();
        arrows = sMBDMapScrollArrowCreate();
        helpWin1 = MBDHelpWinPosCreate(4, 0xA0, 0);
        if (D_800D41B0_main[4] != 0) {
            helpWin2 = MBDHelpWinPosCreate(6, 0x3C, 0);
        }
        mbdBackLayerSpr = MBDBackLayerCreate();
        MBDCameraSpeedSet(3.5f);

        do {
            sixteen = 16;
            HuPrcVSleep();
            MBDCameraPos2DGet(&pos);
            sMBDMapScrollArrowDispSet(arrows, MBDCameraPos2DSet(&pos));

            if (D_800D5546_main[padNo] & 0x200) {
                pos.x -= sixteen;
                hideTime = 0xF;
            }
            if (D_800D5546_main[padNo] & 0x100) {
                pos.x += sixteen;
                hideTime = 0xF;
            }
            if (D_800D5546_main[padNo] & 0x800) {
                pos.y -= sixteen;
                hideTime = 0xF;
            }
            if (D_800D5546_main[padNo] & 0x400) {
                pos.y += sixteen;
                hideTime = 0xF;
            }

            MBDCameraPos2DSet(&pos);

            if (hideTime != 0) {
                hideTime -= 1;
                MBDStatusHideAll();
            } else {
                MBDStatusShowAll();
            }

            if (GwPlayer[GwSystem.current_player_index].stat & 1) {
                HuWinComKeyReset();
                goto label; // break doesn't work here for some reason
            }
        } while (mbCameraBtnF != 0 && !(D_800C9520_main[padNo] & 0xE010));

        while (1) {
        label:
            MBDHelpWinKill(helpWin1);
            if (helpWin2 != 0) {
                MBDHelpWinKill(helpWin2);
            }
            sMBDMapScrollArrowKill(arrows);
            MBDBackLayerKill(mbdBackLayerSpr);
            WipeCreateOut(0, 4);
            HuPrcSleep(4);
            if ((MBDOvlReturnCheck()) == 0) {
                MBDBackDecodeStop();
                MBDBackDecodeStart();
                MBDCameraSpeedSet(-1.0f);
                zoomSpeed = MBDCameraScrollDivGet();
                MBDCameraZoomSpeedSet(1.0f);
                MBDBackTileReqAll();
                MBDCameraZoomSet(mbdSavedCameraZoom);
                MBDCameraPos2DSet(&mbdSavedCameraPos2D);
                HuPrcVSleep();
                MBDCameraZoomSpeedSet(zoomSpeed);
                if (hadNumber != 0) {
                    MBDDiceNumberDraw(GwSystem.current_player_index);
                }
                MBDDiceBlockDispOn(GwSystem.current_player_index);
                MBDMapViewRestore();
                HuAudSeqVolSet(0x7F);
                WipeCreateIn(0, 4);
                HuPrcSleep(4);
                MBDCameraSpeedSet(speed);
                omDelPrcObj(0);
                return;
            } else {
                break;
            }
            HuWinComKeyReset();
        }
        MBDMapViewRestore();
        MBDCameraSpeedSet(speed);
        omDelPrcObj(0);
    } while (0);
}

// Keep the camera on the current player while zooming out.
void sMBDMapScrollFollowProc(void) {
    while (1) {
        MBDCameraPos3DSet(&GwPlayer[GwSystem.current_player_index].player_obj->coords);
        HuPrcVSleep();
    }
}

// Let the player look around the map.
void MBDMapScrollExec(s32 padIdx) {
    Process *proc;
    Process *proc2;
    Process *procObj;

    mbdSavedCameraZoom = MBDCameraZoomGet();
    MBDCameraPos2DGet(&mbdSavedCameraPos2D);
    D_800CB99C_main = 1;
    omAllPause();
    MBDBackTileReqOne();
    procObj = omAddPrcObj(sMBDMapScrollFollowProc, 0x1005, 0, 0);
    omPrcSetStatBit(procObj, 0x20);
    proc = HuPrcCurrentGet();
    HuPrcChildLink(proc, MBDCameraZoomMotStart(1.0f));
    HuPrcChildWait();
    omDelPrcObj(procObj);
    proc2 = HuPrcCurrentGet();
    procObj = omAddPrcObj(sMBDMapScrollProc, 0x1005, 0, 0);
    procObj->user_data = (void *)padIdx;
    omPrcSetStatBit(procObj, 0x80);
    HuPrcChildLink(proc2, procObj);
    HuPrcChildWait();
    omAllResume();
    D_800CB99C_main = 0;
    MBDBackTileReqAll();
}
