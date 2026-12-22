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
        HuSprPosSet(mbdBackLayerSprSet->unk_0A, i, mbdBackLayerPos[i][0], mbdBackLayerPos[i][1]);
    }
}

// Create the map view arrows.
UnkBoard4 *sMBDMapScrollArrowCreate(void) {
    UnkBoard4 *temp_v0;
    omObjData *temp_v0_2;
    void *temp_s4;
    s32 i;

    temp_v0 = MBDSprSetCreate(4, 0);
    mbdBackLayerSprSet = temp_v0;
    temp_s4 = DataRead(0x001301D4);

    for (i = 0; i < UNK_ARR_SIZE; i++) {
        temp_v0->unk_0C[i] = HuSprResRead(temp_s4);
        HuSprResSet(temp_v0->unk_0A, i, temp_v0->unk_0C[i], 0);
        HuSprPriSet(temp_v0->unk_0A, i, 0);
        HuSprAttrSet(temp_v0->unk_0A, i, 0x8000);
        HuSprPosSet(temp_v0->unk_0A, i, mbdBackLayerStartTbl[i][0], mbdBackLayerStartTbl[i][1]);
        mbdBackLayerPos[i][0] = mbdBackLayerStartTbl[i][0];
        mbdBackLayerPos[i][1] = mbdBackLayerStartTbl[i][1];
        HuSprZRotSet(temp_v0->unk_0A, i, mbdBackLayerRotTbl[i]);
    }

    DataClose(temp_s4);
    temp_v0_2 = omAddObj(0x1000, 0, 0, -1, sMBDMapScrollArrowMain);
    mbdBackLayerObj = temp_v0_2;
    omSetStatBit(temp_v0_2, 0x20);
    return temp_v0;
}

// Remove the map view arrows.
void sMBDMapScrollArrowKill(UnkBoard4 *arg0) {
    omDelObj(mbdBackLayerObj);
    MBDSprSetKill(arg0);
}

// Hide the arrows whose bit is set (directions the camera cannot move).
void sMBDMapScrollArrowDispSet(UnkBoard4 *arg0, u16 arg1) {
    s32 var_v0;
    s32 i;

    for (i = 0; i < 4; i++) {
        var_v0 = arg1 >> i;
        if (var_v0 & 1) {
            HuSprAttrSet(arg0->unk_0A, i, 0x8000);
        } else {
            HuSprAttrReset(arg0->unk_0A, i, 0x8000);
        }
    }
}

// Scroll the map view layers with the camera.
void sMBDBackLayerScroll(UnkBoard4 *arg0, s32 arg1) {
    Vec2f sp10;
    Vec2f sp18;

    MBDCameraPos2DGet(&sp10);
    HuSprPosSet(arg0->unk_0A, 2, (mbdBackLayerPosTbl[2][0] + (sp10.x / 9.0f)), (mbdBackLayerPosTbl[2][1] + (sp10.y / 9.0f)));
    MBDCamera3Dto2D(&GwPlayer[0].player_obj->coords, &sp18);
    HuSprPosSet(arg0->unk_0A, 3, (mbdBackLayerPosTbl[3][0] + (sp10.x / 9.0f) + ((sp18.x - 160.0f) / 9.0f)), ((mbdBackLayerPosTbl[3][1] + (sp10.y / 9.0f) + ((sp18.y - 120.0f) / 9.0f)) - 4.0f));
    MBDCamera3Dto2D(&GwPlayer[1].player_obj->coords, &sp18);
    HuSprPosSet(arg0->unk_0A, 4, (mbdBackLayerPosTbl[4][0] + (sp10.x / 9.0f) + ((sp18.x - 160.0f) / 9.0f)), ((mbdBackLayerPosTbl[4][1] + (sp10.y / 9.0f) + ((sp18.y - 120.0f) / 9.0f)) - 4.0f));

    if (arg1 == 0) {
        HuSprAttrSet(arg0->unk_0A, 3, 0x8000);
        HuSprAttrReset(arg0->unk_0A, 4, 0x8000);
        return;
    }

    HuSprAttrReset(arg0->unk_0A, 3, 0x8000);
    HuSprAttrSet(arg0->unk_0A, 4, 0x8000);
}

// TODO: what is this?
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
    UnkBoard4 *temp_s2;
    void *temp_v0;
    s32 i;

    temp_s2 = MBDSprSetCreate(5, 0);
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            temp_v0 = DataRead(mbdBackLayerBaseFileTbl[GwSystem.current_board_index]);
        } else if (i == 1) {
            temp_v0 = DataRead(mbdBackLayerSubFileTbl[GwSystem.current_board_index]);
        } else {
            temp_v0 = DataRead(mbdBackLayerFileTbl[i]);
        }

        temp_s2->unk_0C[i] = HuSprResRead(temp_v0);
        HuSprResSet(temp_s2->unk_0A, i, temp_s2->unk_0C[i], 0);
        HuSprPriSet(temp_s2->unk_0A, i, 0);
        if (i == 0) {
            HuSprAttrSet(temp_s2->unk_0A, 0, 0x1000);
            HuSprAlphaSet(temp_s2->unk_0A, 0, 0x80U);
        } else {
            HuSprAttrSet(temp_s2->unk_0A, i, 0);
        }
        HuSprPosSet(temp_s2->unk_0A, i, mbdBackLayerPosTbl[i][0], mbdBackLayerPosTbl[i][1]);
        DataClose(temp_v0);
    }
    mbdBackLayerProc = omAddPrcObj(sMBDBackLayerProc, 0x1005, 0, 0);
    sMBDBackLayerScroll(temp_s2, 1);
    return temp_s2;
}

// Remove the map view layers.
void MBDBackLayerKill(UnkBoard4 *arg0) {
    MBDSprSetKill(arg0);
    omDelPrcObj(mbdBackLayerProc);
}

// Show small player models for the map view.
void MBDPlayerSmallModelCreate(void) {
    GW_PLAYER *temp_v0;
    s32 i;
    Object **obj;
    Object *temp_a0;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        temp_v0 = MBDGetPlayerStruct(i);
        mbdSmallModels[i] = MBDModelFileCreate(mbdSmallModelFileTbl[temp_v0->chr], 9, 1.0f, mbdSmallModelShadowTbl[temp_v0->chr], 0);
        obj = &mbdSmallModels[i]; // TODO: this is odd
        Hu3DModelScaleSet(mbdSmallModels[i]->omObj1->model[0], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet((*obj)->omObj2->model[0], 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&(*obj)->scale, mbdSmallModelScaleTbl[temp_v0->chr], mbdSmallModelScaleTbl[temp_v0->chr], mbdSmallModelScaleTbl[temp_v0->chr]);
    }

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        temp_v0 = MBDGetPlayerStruct(i);
        temp_a0 = temp_v0->player_obj;
        temp_v0->player_obj = mbdSmallModels[i];
        mbdSmallModels[i] = temp_a0;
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
    GW_PLAYER *temp_v0;
    Object *temp_a0;
    s32 i;

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        temp_v0 = MBDGetPlayerStruct(i);
        temp_a0 = temp_v0->player_obj;
        temp_v0->player_obj = mbdSmallModels[i];
        mbdSmallModels[i] = temp_a0;
    }

    for (i = 0; i < MBD_MAX_PLAYERS; i++) {
        temp_v0 = MBDGetPlayerStruct(i);
        MBDModelDispOn(temp_v0->player_obj);
        MBDModelKill(mbdSmallModels[i]);
    }
}

// Restore the board after the map view.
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
    Vec2f sp10;
    f32 temp_f20;
    f32 temp_f22;
    s16 *temp_s0;
    s32 temp_s2;
    UnkBoard4 *temp_s3;
    s32 temp_s6;
    s16 var_s1;
    s32 var_s4;
    s32 var_s7;
    s16 sixteen;
    f32 sixteenFloat;

    var_s4 = 0;

    // TODO: do-while(0) required for matching
    do {
        temp_s2 = (s32)HuPrcCurrentGet()->user_data;
        var_s7 = 0;
        var_s1 = 0;
        temp_f22 = MBDCameraSpeedGet();
        if ((MBDOvlReturnCheck()) == 0) {
            var_s7 = MBDDiceNumberKill(GwSystem.current_player_index);
            MBDDiceBlockDispOff(GwSystem.current_player_index);
            HuAudSeqVolSet(0x60);
        }
        sMBDMapScrollEnd();
        temp_s3 = sMBDMapScrollArrowCreate();
        temp_s6 = MBDHelpWinPosCreate(4, 0xA0, 0);
        if (D_800D41B0_main[4] != 0) {
            var_s4 = MBDHelpWinPosCreate(6, 0x3C, 0);
        }
        mbdBackLayerSpr = MBDBackLayerCreate();
        MBDCameraSpeedSet(3.5f);

        do {
            sixteen = 16;
            HuPrcVSleep();
            MBDCameraPos2DGet(&sp10);
            sMBDMapScrollArrowDispSet(temp_s3, MBDCameraPos2DSet(&sp10));

            if (D_800D5546_main[temp_s2] & 0x200) {
                sp10.x -= sixteen;
                var_s1 = 0xF;
            }
            if (D_800D5546_main[temp_s2] & 0x100) {
                sp10.x += sixteen;
                var_s1 = 0xF;
            }
            if (D_800D5546_main[temp_s2] & 0x800) {
                sp10.y -= sixteen;
                var_s1 = 0xF;
            }
            if (D_800D5546_main[temp_s2] & 0x400) {
                sp10.y += sixteen;
                var_s1 = 0xF;
            }

            MBDCameraPos2DSet(&sp10);

            if (var_s1 != 0) {
                var_s1 -= 1;
                MBDStatusHideAll();
            } else {
                MBDStatusShowAll();
            }

            if (GwPlayer[GwSystem.current_player_index].stat & 1) {
                HuWinComKeyReset();
                goto label; // break doesn't work here for some reason
            }
        } while (mbCameraBtnF != 0 && !(D_800C9520_main[temp_s2] & 0xE010));

        while (1) {
        label:
            MBDHelpWinKill(temp_s6);
            if (var_s4 != 0) {
                MBDHelpWinKill(var_s4);
            }
            sMBDMapScrollArrowKill(temp_s3);
            MBDBackLayerKill(mbdBackLayerSpr);
            WipeCreateOut(0, 4);
            HuPrcSleep(4);
            if ((MBDOvlReturnCheck()) == 0) {
                MBDBackDecodeStop();
                MBDBackDecodeStart();
                MBDCameraSpeedSet(-1.0f);
                temp_f20 = MBDCameraScrollDivGet();
                MBDCameraZoomSpeedSet(1.0f);
                MBDBackTileReqAll();
                MBDCameraZoomSet(mbdSavedCameraZoom);
                MBDCameraPos2DSet(&mbdSavedCameraPos2D);
                HuPrcVSleep();
                MBDCameraZoomSpeedSet(temp_f20);
                if (var_s7 != 0) {
                    MBDDiceNumberDraw(GwSystem.current_player_index);
                }
                MBDDiceBlockDispOn(GwSystem.current_player_index);
                MBDMapViewRestore();
                HuAudSeqVolSet(0x7F);
                WipeCreateIn(0, 4);
                HuPrcSleep(4);
                MBDCameraSpeedSet(temp_f22);
                omDelPrcObj(0);
                return;
            } else {
                break;
            }
            HuWinComKeyReset();
        }
        MBDMapViewRestore();
        MBDCameraSpeedSet(temp_f22);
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
