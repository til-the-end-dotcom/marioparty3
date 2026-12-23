#include "common.h"
#include "curtainCall.h"

extern Process *curtainCall_QuestionPrc;

void curtainCall_Setup(void);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];

extern CurtainCallEntry curtainCall_Entry[50];

extern omObjData *curtainCall_Host;
void curtainCall_HostCreate(omObjData *);

extern CurtainCallHighlight curtainCall_Highlight;
extern s16 curtainCall_PlaceX3[];
extern s16 curtainCall_PlaceX5[];
extern s16 curtainCall_PlaceX6[];
extern s8 curtainCall_Unused228[];
extern s8 curtainCall_Unused22C[];
extern s8 curtainCall_Unused234[];
extern s8 curtainCall_QuestionFromFront[];
extern s16 curtainCall_BgFile;
extern u16 curtainCall_BgSprite;
extern f32 curtainCall_BgX;
extern f32 curtainCall_BgY;
extern f32 curtainCall_Unused4FC;
void curtainCall_HighlightCreate(omObjData *obj);

void curtainCall_StageCreate(omObjData *);

void curtainCall_QuestionProc(void);

extern s8 curtainCall_Phase;

extern u16 D_800D530C_main;
void curtainCall_ExitWait(omObjData *obj);

extern CurtainCallParadeSlot curtainCall_Parade[];
extern omObjData *curtainCall_Actor;
void curtainCall_ActorCreate(omObjData *);

extern s8 curtainCall_State;
extern s16 curtainCall_Timer;
extern s8 curtainCall_Round;
extern s8 curtainCall_SoundDone;
void curtainCall_CameraInit(void);
void curtainCall_PlayersAdd(void);
void curtainCall_StateUpdate(omObjData *);

extern CurtainCallPlayer curtainCall_Player[];
void curtainCall_PlayerMotionSet(omObjData *obj, s8 motion);
void curtainCall_PlayerFaceSet(omObjData *obj, u8 anim);

extern s16 curtainCall_FaceAnim[];
extern s32 curtainCall_FaceData[][3];

extern s8 curtainCall_ResultChar[];
extern s8 curtainCall_OutCount;
extern s8 curtainCall_ResultPlayer[];

void CharVoicePlay(s32);
extern s32 curtainCall_CharVoice[];

extern s16 curtainCall_QuestionHeader[];
extern s16 curtainCall_QuestionText[];
extern s8 curtainCall_QuestionNo[];

void curtainCall_ViewCreate(void);
extern const s16 curtainCall_PreloadCharFile[];
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;

extern s8 curtainCall_HaltFrame;
extern s16 curtainCall_ParadeTime;

extern s8 curtainCall_FirstOut[];
extern s8 curtainCall_CorrectCount;

extern MgCamDef curtainCall_ViewTbl[];

extern s8 curtainCall_ParadeSpeed2[][3];
extern s8 curtainCall_ParadeSpeed3[][4];
extern s8 curtainCall_SpeedPattern;
extern s16 curtainCall_HaltTime[2];
void HuMtxTransF(f32 *, f32, f32, f32);
void curtainCall_PlayerCreate(omObjData *);
void curtainCall_HostUpdate(omObjData *);
void curtainCall_ParadeHaltMotion(void);

extern omObjData *curtainCall_ActorSource;
extern s16 curtainCall_SharedModel[];

extern s32 D_800A178C_main[][6];
extern u16 curtainCall_PlayerFaceFile[][3];
extern s16 curtainCall_SharedModel[];
void curtainCall_PlayerUpdate(omObjData *);

// Set up the overlay.
void curtainCall_Init(void) {
    curtainCall_Setup();
}

// Add to an angle and keep it in 0 to 360 degrees.
f32 curtainCall_AngleAdd(f32 angle, f32 delta) {
    angle += delta;
    while (angle >= 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

// Clear the object table.
void curtainCall_EntryInit(void) {
    CurtainCallEntry *work;
    u32 i;

    for (i = 0, work = curtainCall_Entry; i < 50; i++, work++) {
        work->obj = NULL;
        work->unk_04 = 0;
        work->unk_06 = 0;
        work->unk_08 = 0;
        work->unk_0A = 0;
        work->unk_0C = 0;
        work->unk_0E = 0;
        work->unk_10 = 0;
        work->unk_12 = 0;
        work->unk_14 = 0;
        work->unk_16 = 0;
        work->unk_18 = 0;
        work->unk_1C = 0;
        work->unk_20 = 0;
        work->unk_24 = 0;
        work->unk_28 = 0;
        work->unk_2C = 0;
        work->unk_30 = 0;
        work->unk_34 = 0;
        work->unk_38 = 0;
        work->unk_3C = 0;
        work->unk_40 = -1;
        work->unk_42 = -1;
        work->unk_44.x = work->unk_44.y = work->unk_44.z = 0.0f;
        work->unk_50.x = work->unk_50.y = work->unk_50.z = 0.0f;
        work->unk_5C.x = work->unk_5C.y = work->unk_5C.z = 0.0f;
        work->unk_68 = 0.0f;
        work->unk_6C = 0.0f;
        work->unk_70 = 0.0f;
        work->unk_74 = 0.0f;
        work->unk_78.x = work->unk_78.y = work->unk_78.z = 0.0f;
    }
}

// Clear a player's pad input.
void curtainCall_PadClear(s32 player) {
    D_800CDA7C_main[GwPlayer[player].pad] = 0;
    D_800D5558_main[GwPlayer[player].pad] = 0;
    D_800CBB6E_main[GwPlayer[player].pad] = 0;
    D_800D20A1_main[GwPlayer[player].pad] = 0;
}

// Random number from 0 to the limit minus 1.
s32 curtainCall_Random(s32 max) {
    return (s32)(rand8() & 0xFF) % max;
}

// Start a motion.
void curtainCall_MotionSet(omObjData *obj, u16 motion, s16 attr) {
    if (motion < 10) {
        Hu3DMotionCopy(obj->model[0], obj->motion[motion]);
        Hu3DMotionAttrChange(obj->model[0], attr, attr);
    }
}

// Play part of a motion.
void curtainCall_MotionSetRange(omObjData *obj, u16 motion, s16 start, s16 end, s16 attr) {
    if (motion < 10) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[motion]].unk02, start, end, attr);
    }
}

// Turn toward an angle; TRUE while still turning.
s8 curtainCall_TurnStep(omObjData *obj, f32 target) {
    if (obj->rot.y != target) {
        obj->rot.y = curtainCall_AngleAdd(obj->rot.y, 10.0f);
        return 1;
    }
    return 0;
}

// Move the camera with a controller and print its values (debug).
void curtainCall_CameraDebug(s32 padNo) {
    s16 conNo = padNo;
    s16 i;

    if ((u16)padNo >= 4) {
        osSyncPrintf("\n ConNo False! \n");
        return;
    }
    if (D_800CDA7C_main[conNo] & 0x400) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = curtainCall_AngleAdd(CRotM[i].x, 1.0f);
        }
    }
    if (D_800CDA7C_main[GwPlayer[0].pad] & 0x800) {
        for (i = 0; i < 1; i++) {
            CRotM[i].x = curtainCall_AngleAdd(CRotM[i].x, -1.0f);
        }
    }
    if (D_800CDA7C_main[conNo] & 0x200) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = curtainCall_AngleAdd(CRotM[i].y, 1.0f);
        }
    }
    if (D_800CDA7C_main[conNo] & 0x100) {
        for (i = 0; i < 1; i++) {
            CRotM[i].y = curtainCall_AngleAdd(CRotM[i].y, -1.0f);
        }
    }
    if ((u16)D_800CDA7C_main[conNo] & 0x8000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 0x4000) {
        for (i = 0; i < 1; i++) {
            CZoomM[i] -= 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 2) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x -= 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 1) {
        for (i = 0; i < 1; i++) {
            CenterM[i].x += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 8) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y += 10.0f;
        }
    }
    if (D_800CDA7C_main[conNo] & 4) {
        for (i = 0; i < 1; i++) {
            CenterM[i].y -= 10.0f;
        }
    }
    if (D_800D5558_main[conNo] & 0x2000) {
        osSyncPrintf("\n");
        for (i = 0; i < 1; i++) {
            osSyncPrintf("CameraNo / %d   Zoom / %f\n", i, CZoomM[i]);
            osSyncPrintf("Rot:   X / %f   Y / %f   Z / %f\n", CRotM[i].x, CRotM[i].y, CRotM[i].z);
            osSyncPrintf("Center:   X / %f   Y / %f   Z / %f\n", CenterM[i].x, CenterM[i].y, CenterM[i].z);
        }
    }
}

// Show the question window until answering ends.
void curtainCall_QuestionProc(void) {
    u16 win;

    win = HuWinStyledCreate(0xAF, 0x5C, 10);

    ((void (*)(s16, s32))HuWinStyledOpen)(win, 1);
    HuWinInsertMesSet(win, curtainCall_QuestionText[curtainCall_QuestionNo[0]], 0);
    HuWinMesSet(win, curtainCall_QuestionHeader[curtainCall_QuestionNo[-1]], -1, -1);
    while (TRUE) {
        if (HuWinStatGet(win) == 0) {
            break;
        }
        HuPrcVSleep();
    }
    while (TRUE) {
        if (curtainCall_Phase == 4) {
            break;
        }
        HuPrcVSleep();
    }
    ((void (*)(s16, s32))HuWinStyledClose)(win, 1);
    HuWinStyledKill(win);
    HuWinAllKill();
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Start the question window process.
void curtainCall_QuestionOpen(void) {
    D_800D6A58_main = 1;
    HuWinInit();
    curtainCall_QuestionPrc = omAddPrcObj(curtainCall_QuestionProc, 0x3F00, 0x800, 0);
}

// Remove the question window.
void curtainCall_QuestionClose(void) {
    if (curtainCall_QuestionPrc != NULL) {
        HuWinAllKill();
        do {

        } while (omDelPrcObj(curtainCall_QuestionPrc) != 0);
        curtainCall_QuestionPrc = NULL;
    }
}

// Clear the flag set while the question was shown.
void curtainCall_QuestionDone(void) {
    D_800D6A58_main = 0;
}

// Show or hide part of the stage by phase.
void curtainCall_StageUpdate(omObjData *obj) {
    switch (curtainCall_Phase) {
        case 3:
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            break;
        case 5:
            Hu3DModelAttrChange(obj->model[2], 4, 0);
            break;
    }
}

// Create the background picture, curtain and stage.
void curtainCall_StageCreate(omObjData *obj) {
    curtainCall_BgX = 160.0f;
    curtainCall_BgY = 120.0f;
    curtainCall_Unused4FC = 45.0f;
    curtainCall_BgFile = espFileLoad(0x430000);
    curtainCall_BgSprite = InitEspriteSlot(curtainCall_BgFile, 0, 0);
    espAttrSet(curtainCall_BgSprite, 0x5000);
    espPosSet(curtainCall_BgSprite, curtainCall_BgX, curtainCall_BgY);
    obj->model[0] = ModelRead3(0x430001, 0x299);
    obj->model[1] = ModelRead3(0x430002, 0x299);
    obj->model[2] = ModelRead3(0x430003, 0x299);
    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
    Hu3DMotionTimeSet(obj->model[0], 60.0f);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    obj->func = curtainCall_StageUpdate;
}

// Add the stage object.
void curtainCall_StageAdd(void) {
    curtainCall_Entry[0].obj = omAddObj(500, 4, 2, -1, curtainCall_StageCreate);
}

extern s32 curtainCall_Unused120[];

// Change a player's face.
void curtainCall_PlayerFaceSet(omObjData *obj, u8 anim) {
    u8 idx = obj->work[0];
    u8 chr = GwPlayer[idx].chr;

    HmfAnimKill(curtainCall_FaceAnim[idx]);
    curtainCall_FaceAnim[idx] = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, curtainCall_FaceData[idx][anim], 0, curtainCall_Unused120[chr]);
}

const char curtainCall_DebugName0[] = "c301l_0_DEF";

const char curtainCall_DebugName1[] = "c300l_0_DEF";

const char curtainCall_DebugName2[] = "c005l_0_DEF";

const char curtainCall_DebugName3[] = "c004l_0_DEF";

const char curtainCall_DebugName4[] = "c003l_0_DEF";

const char curtainCall_DebugName5[] = "c002l_0_DEF";

const char curtainCall_DebugName6[] = "c001l_0_DEF";

const char curtainCall_DebugName7[] = "c000l_0_DEF";

// Open or close a player's answer speech bubble; TRUE when done.
s8 curtainCall_BubbleScale(omObjData *obj, s8 mode) {
    CurtainCallPlayer *slot = &curtainCall_Player[obj->work[0]];

    switch (mode) {
        case 0:
            if (slot->scale.y == 0.05f) {
                Hu3DModelAttrChange(obj->model[2], 4, 0);
                Hu3DModelAttrChange(obj->model[3], 4, 0);
            }
            if (slot->scale.y < 1.0f) {
                slot->scale.y += 0.19f;
            } else {
                slot->scale.y = 1.0f;
                Hu3DModelScaleSet(obj->model[2], slot->scale.x, slot->scale.y, slot->scale.z);
                Hu3DModelScaleSet(obj->model[3], slot->scale.x, slot->scale.y, slot->scale.z);
                return 1;
            }
            break;
        case 1:
            if (slot->scale.y > 0.05f) {
                slot->scale.y -= 0.19;
            } else {
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[3], 4, 4);
                slot->scale.y = 0.05f;
                Hu3DModelScaleSet(obj->model[2], slot->scale.x, slot->scale.y, slot->scale.z);
                Hu3DModelScaleSet(obj->model[3], slot->scale.x, slot->scale.y, slot->scale.z);
                return 1;
            }
            break;
    }
    Hu3DModelScaleSet(obj->model[2], slot->scale.x, slot->scale.y, slot->scale.z);
    Hu3DModelScaleSet(obj->model[3], slot->scale.x, slot->scale.y, slot->scale.z);
    return 0;
}

typedef struct CurtainCallPlayerMotion {
    omObjData *obj;
    s16 out;
    s16 motion;
} CurtainCallPlayerMotion;

// Change a player's motion if it is not already playing.
void curtainCall_PlayerMotionSet(omObjData *obj, s8 motion) {
    u32 index = obj->work[0];
    s8 chr = GwPlayer[index].chr;
    CurtainCallPlayerMotion *ctl = (CurtainCallPlayerMotion *)&curtainCall_Player[index];
    s8 attr = 0;

    if (ctl->motion != motion) {
        switch (motion) {
            case 4:
            case 5:
            case 6:
            case 8:
                attr = 0;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
                attr = 2;
                break;
        }
        Hu3DMotionSpeedSet(obj->model[0], 1.0f);
        curtainCall_MotionSetRange(obj, motion, 0, 10, attr);
        ctl->motion = motion;
        if (motion == 4) {
            CharVoicePlay((curtainCall_CharVoice[chr] << 16) | 0x2F);
        }
    }
}

// Show a player winning or losing at the end.
void curtainCall_PlayerResultUpdate(omObjData *obj) {
    CurtainCallPlayer *slot;

    if ((s8)curtainCall_State < 5) {
        curtainCall_PlayerMotionSet(obj, 3);
        return;
    }
    slot = &curtainCall_Player[obj->work[0]];
    if (slot->out != 0) {
        curtainCall_PlayerMotionSet(obj, 5);
        if (slot->soundDone == 0) {
            slot->soundDone++;
            curtainCall_PlayerFaceSet(obj, 2);
        }
    } else {
        curtainCall_PlayerMotionSet(obj, 4);
        if (slot->soundDone == 0) {
            slot->soundDone++;
            curtainCall_PlayerFaceSet(obj, 1);
        }
    }
}

// Computer player: move the stick at random now and then.
void curtainCall_ComStickRandom(omObjData *obj) {
    if ((curtainCall_Timer & 0xF) == 0) {
        switch (curtainCall_Random(3)) {
            case 0:
                D_800CBB6E_main[obj->work[3]] = 0;
                break;
            case 1:
                D_800CBB6E_main[obj->work[3]] = 10;
                break;
            case 2:
                D_800CBB6E_main[obj->work[3]] = -10;
                break;
        }
    }
}

typedef struct {
    s16 start;
    s16 end;
} CurtainCallTiming;
extern u8 curtainCall_ComPlanOdds[4][16];
extern s8 curtainCall_Difficulty[];
extern s8 curtainCall_AnswerKind;
extern CurtainCallTiming curtainCall_ComTiming[];
extern s8 curtainCall_Choice[];
void curtainCall_ComStickRandom(omObjData *);

// Computer player: pick an answer, right or wrong by difficulty.
void curtainCall_ComInput(omObjData *obj) {
    CurtainCallPlayer *work;
    u8 pad;
    s8 idx;
    s8 r;
    s8 lvl;

    pad = obj->work[3];
    idx = obj->work[0];
    work = (CurtainCallPlayer *)&curtainCall_Entry[idx + 1];
    if (obj->work[1] == 0) {
        return;
    }
    curtainCall_PadClear(idx);
    switch (curtainCall_Phase) {
        case 0:
            r = curtainCall_Random(100);
            lvl = curtainCall_Round;
            switch (curtainCall_Difficulty[idx]) {
                case 0:
                    if (r < curtainCall_ComPlanOdds[0][lvl * 5 + 0]) {
                        work->comPlan = 1;
                    } else if (r < curtainCall_ComPlanOdds[0][lvl * 5 + 1]) {
                        work->comPlan = 2;
                    } else if (r < curtainCall_ComPlanOdds[0][lvl * 5 + 2]) {
                        work->comPlan = 3;
                    } else if (r < curtainCall_ComPlanOdds[0][lvl * 5 + 3]) {
                        work->comPlan = 4;
                    } else if (r < curtainCall_ComPlanOdds[0][lvl * 5 + 4]) {
                        work->comPlan = 5;
                    } else if (r < 100) {
                        work->comPlan = 6;
                    }
                    break;
                case 1:
                    if (r < curtainCall_ComPlanOdds[1][lvl * 5 + 0]) {
                        work->comPlan = 1;
                    } else if (r < curtainCall_ComPlanOdds[1][lvl * 5 + 1]) {
                        work->comPlan = 2;
                    } else if (r < curtainCall_ComPlanOdds[1][lvl * 5 + 2]) {
                        work->comPlan = 3;
                    } else if (r < curtainCall_ComPlanOdds[1][lvl * 5 + 3]) {
                        work->comPlan = 4;
                    } else if (r < curtainCall_ComPlanOdds[1][lvl * 5 + 4]) {
                        work->comPlan = 5;
                    } else if (r < 100) {
                        work->comPlan = 6;
                    }
                    break;
                case 2:
                    if (r < curtainCall_ComPlanOdds[2][lvl * 5 + 0]) {
                        work->comPlan = 1;
                    } else if (r < curtainCall_ComPlanOdds[2][lvl * 5 + 1]) {
                        work->comPlan = 2;
                    } else if (r < curtainCall_ComPlanOdds[2][lvl * 5 + 2]) {
                        work->comPlan = 3;
                    } else if (r < curtainCall_ComPlanOdds[2][lvl * 5 + 3]) {
                        work->comPlan = 4;
                    } else if (r < curtainCall_ComPlanOdds[2][lvl * 5 + 4]) {
                        work->comPlan = 5;
                    } else if (r < 100) {
                        work->comPlan = 6;
                    }
                    break;
                case 3:
                    if (r < curtainCall_ComPlanOdds[3][lvl * 5 + 0]) {
                        work->comPlan = 1;
                    } else if (r < curtainCall_ComPlanOdds[3][lvl * 5 + 1]) {
                        work->comPlan = 2;
                    } else if (r < curtainCall_ComPlanOdds[3][lvl * 5 + 2]) {
                        work->comPlan = 3;
                    } else if (r < curtainCall_ComPlanOdds[3][lvl * 5 + 3]) {
                        work->comPlan = 4;
                    } else if (r < curtainCall_ComPlanOdds[3][lvl * 5 + 4]) {
                        work->comPlan = 5;
                    } else if (r < 100) {
                        work->comPlan = 6;
                    }
                    break;
            }
            switch (work->comPlan) {
                case 1:
                case 2:
                    curtainCall_ComTiming[idx].start = 230 - curtainCall_Random(70);
                    curtainCall_ComTiming[idx].end = curtainCall_Random(20) + 20;
                    break;
                case 3:
                case 4:
                    curtainCall_ComTiming[idx].start = curtainCall_Random(20) + 20;
                    break;
                case 5:
                case 6:
                    curtainCall_ComTiming[idx].start = 120 - curtainCall_Random(60);
                    break;
            }
            work->comDir = curtainCall_Random(2);
            work->comDone = curtainCall_Random(3);
            break;
        case 3:
            switch (work->comPlan) {
                case 1:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Timer == curtainCall_ComTiming[idx].start) {
                        work->bubbleStep = 2;
                        HuAudFXPlayPlayerChecked(0x417, obj->work[0]);
                    } else if (curtainCall_Timer == curtainCall_ComTiming[idx].end) {
                        if (curtainCall_Choice[idx] != curtainCall_AnswerKind) {
                            work->bubbleStep = 4;
                            HuAudFXPlayPlayerChecked(0x418, obj->work[0]);
                        }
                    } else if (curtainCall_Timer < curtainCall_ComTiming[idx].end) {
                        if (curtainCall_Choice[idx] != curtainCall_AnswerKind) {
                            if (work->comDir != 0) {
                                D_800CBB6E_main[(s8)pad] = 10;
                            } else {
                                D_800CBB6E_main[(s8)pad] = -10;
                            }
                        }
                    }
                    break;
                case 2:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Timer == curtainCall_ComTiming[idx].start) {
                        work->bubbleStep = 2;
                        HuAudFXPlayPlayerChecked(0x417, obj->work[0]);
                    } else if (curtainCall_Timer == curtainCall_ComTiming[idx].end) {
                        work->bubbleStep = 4;
                        HuAudFXPlayPlayerChecked(0x418, obj->work[0]);
                    } else if (curtainCall_Timer < curtainCall_ComTiming[idx].end) {
                        if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                            if (work->comDir != 0) {
                                D_800CBB6E_main[(s8)pad] = 10;
                            } else {
                                D_800CBB6E_main[(s8)pad] = -10;
                            }
                        }
                    }
                    break;
                case 3:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Choice[idx] != curtainCall_AnswerKind) {
                        if (work->comDir != 0) {
                            D_800CBB6E_main[(s8)pad] = 10;
                        } else {
                            D_800CBB6E_main[(s8)pad] = -10;
                        }
                    }
                    break;
                case 4:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                        if (work->comDir != 0) {
                            D_800CBB6E_main[(s8)pad] = 10;
                        } else {
                            D_800CBB6E_main[(s8)pad] = -10;
                        }
                    }
                    break;
                case 5:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                        if (work->comDone == 0) {
                            work->bubbleStep = 2;
                            HuAudFXPlayPlayerChecked(0x417, obj->work[0]);
                            work->comDone = 1;
                        }
                    } else {
                        if (work->comDir != 0) {
                            D_800CBB6E_main[(s8)pad] = 10;
                        } else {
                            D_800CBB6E_main[(s8)pad] = -10;
                        }
                    }
                    break;
                case 6:
                    if (curtainCall_Timer > curtainCall_ComTiming[idx].start) {
                        curtainCall_ComStickRandom(obj);
                    } else if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                        if (work->comDir != 0) {
                            D_800CBB6E_main[(s8)pad] = 10;
                        } else {
                            D_800CBB6E_main[(s8)pad] = -10;
                        }
                    } else {
                        if (work->comDone == 0) {
                            work->bubbleStep = 2;
                            HuAudFXPlayPlayerChecked(0x417, obj->work[0]);
                            work->comDone = 1;
                        }
                    }
                    break;
            }
            break;
    }
}

// Play the motions of a player who is out.
void curtainCall_PlayerOutUpdate(omObjData *obj) {
    CurtainCallPlayer *slot = &curtainCall_Player[obj->work[0]];
    CurtainCallPlayer *lead = &curtainCall_Player[curtainCall_FirstOut[0]];

    if (slot->outMotionStep != 1000 && curtainCall_CorrectCount >= 2 && (s8)curtainCall_Round < 2) {
        if (curtainCall_FirstOut[0] == obj->work[0] || curtainCall_FirstOut[1] == (s8)curtainCall_Round) {
            curtainCall_PlayerMotionSet(obj, 7);
            slot->outMotionStep = 1000;
        } else if (HmfModelData[lead->obj->model[0]].unk40 == 0.0f && slot->motion != 7) {
            curtainCall_MotionSet(obj, 7, 2);
            slot->motion = 7;
            slot->outMotionStep = 1000;
        }
    }
}

// Per-frame player update: choose, lock in and react to the answer.
void curtainCall_PlayerUpdate(omObjData *obj) {
    s8 pad = obj->work[3];
    s8 idx = obj->work[0];
    CurtainCallPlayer *slot = &curtainCall_Player[idx];

    if (curtainCall_State != 2) {
        if (curtainCall_State >= 3) {
            obj->func = curtainCall_PlayerResultUpdate;
        }
        return;
    }
    if (slot->out != 0) {
        curtainCall_PlayerOutUpdate(obj);
        return;
    }
    curtainCall_ComInput(obj);
    switch (curtainCall_Phase) {
        case 0:
            curtainCall_PlayerMotionSet(obj, 0);
            break;
        case 3:
            if (slot->bubbleStep == 1) {
                if (slot->scrollDir <= 0 && D_800CBB6E_main[pad] < -5) {
                    if ((s32)slot->scrollX == -180) {
                        slot->scrollX = 0.0f;
                    }
                    slot->scrollDir = 1;
                    curtainCall_Choice[idx] = (curtainCall_Choice[idx] + 1) % 3;
                }
                if (slot->scrollDir >= 0 && D_800CBB6E_main[pad] > 5) {
                    if ((s32)slot->scrollX == 0) {
                        slot->scrollX = -180.0f;
                    }
                    slot->scrollDir = -1;
                    curtainCall_Choice[idx] = curtainCall_Choice[idx] != 0 ? curtainCall_Choice[idx] - 1 : 2;
                }
            }
        case 2:
            if (curtainCall_TurnStep(obj, 0.0f) != 0) {
                curtainCall_PlayerMotionSet(obj, 2);
            } else if (slot->motion != 3) {
                curtainCall_PlayerMotionSet(obj, 1);
            }
            break;
        case 4:
        case 5:
            if (curtainCall_TurnStep(obj, 180.0f) != 0) {
                curtainCall_PlayerMotionSet(obj, 2);
            } else {
                curtainCall_PlayerMotionSet(obj, 3);
            }
            curtainCall_CorrectCount = 0;
            slot->revealTime = 0;
            break;
        case 6:
            if (slot->revealTime < 30) {
                curtainCall_TurnStep(obj, 0.0f);
                curtainCall_PlayerMotionSet(obj, 2);
            } else if (slot->revealTime == 30) {
                if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                    curtainCall_PlayerMotionSet(obj, 6);
                    curtainCall_CorrectCount++;
                } else {
                    curtainCall_PlayerMotionSet(obj, 8);
                    if (slot->soundDone == 0) {
                        slot->soundDone++;
                        CharFXPlayPlayer(0x286, obj->work[0]);
                    }
                }
            } else if (slot->revealTime > 70) {
                if (curtainCall_Choice[idx] == curtainCall_AnswerKind) {
                    if (curtainCall_CorrectCount != 1) {
                        if (curtainCall_Round != 2) {
                            if (curtainCall_TurnStep(obj, 180.0f) != 0) {
                                curtainCall_PlayerMotionSet(obj, 2);
                            } else {
                                curtainCall_PlayerMotionSet(obj, 3);
                            }
                        } else {
                            curtainCall_PlayerMotionSet(obj, 3);
                        }
                    } else {
                        curtainCall_PlayerMotionSet(obj, 3);
                    }
                } else {
                    slot->out = 1;
                    if (curtainCall_FirstOut[0] < 0) {
                        curtainCall_FirstOut[0] = idx;
                        curtainCall_FirstOut[1] = curtainCall_Round;
                    } else {
                        curtainCall_PlayerMotionSet(obj, 3);
                    }
                }
            }
            slot->revealTime++;
            break;
    }
    if (slot->scrollDir > 0) {
        slot->scrollX -= 4.0f;
        if ((s32)slot->scrollX % 60 == 0) {
            slot->scrollDir = 0;
        }
    }
    if (slot->scrollDir < 0) {
        slot->scrollX += 4.0f;
        if ((s32)slot->scrollX % 60 == 0) {
            slot->scrollDir = 0;
        }
    }
    Hu3DModelPosSet(obj->model[3], obj->trans.x + slot->scrollX, slot->bubbleY, obj->trans.z);
    switch (curtainCall_Phase) {
        case 0:
            slot->scrollX = 0.0f;
            curtainCall_Choice[idx] = 0;
            slot->bubbleStep = 0;
            slot->outMotionStep = 0;
            break;
        case 3:
            switch (slot->bubbleStep) {
                case 1:
                    if ((s32)slot->scrollX % 60 == 0 && (D_800D5558_main[pad] & 0x8000)) {
                        HuAudFXPlayPlayerChecked(0x417, obj->work[0]);
                        slot->bubbleStep = 2;
                    }
                    break;
                case 2:
                    if (curtainCall_BubbleScale(obj, 1) != 0) {
                        slot->bubbleStep = 3;
                        curtainCall_PlayerMotionSet(obj, 3);
                    }
                    break;
                case 3:
                    if (D_800D5558_main[pad] & 0x4000) {
                        HuAudFXPlayPlayerChecked(0x418, obj->work[0]);
                        slot->bubbleStep = 4;
                    }
                    break;
                case 4:
                    if (curtainCall_BubbleScale(obj, 0) != 0) {
                        slot->bubbleStep = 1;
                        curtainCall_PlayerMotionSet(obj, 1);
                    }
                    break;
                case 0:
                    if (curtainCall_BubbleScale(obj, 0) != 0) {
                        slot->bubbleStep = 1;
                    }
                    break;
            }
            break;
        case 4:
            if (curtainCall_BubbleScale(obj, 0) != 0) {
                slot->bubbleStep = 1;
            }
            break;
        case 6:
            if (curtainCall_BubbleScale(obj, 1) != 0) {
                slot->bubbleStep = 0;
            }
            break;
    }
}

// Load one player's character and answer speech bubble.
void curtainCall_PlayerCreate(omObjData *obj) {
    s8 idx = obj->work[0];
    CurtainCallPlayer *slot = &curtainCall_Player[idx];
    u16 chr = GwPlayer[idx].chr;
    s32 body = D_800A178C_main[chr][0];
    s8 i;

    obj->model[0] = ModelRead3(body | D_800A178C_main[chr][3], 0x2A9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0x6C));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x2C));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 0x36));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 7, HuCharDataIdGet(chr, 0x63));
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x3A));
    for (i = 0; i < 3; i++) {
        curtainCall_FaceData[idx][i] = DataRead(body | curtainCall_PlayerFaceFile[chr][i]);
    }
    curtainCall_FaceAnim[idx] =
        HmfAnimCreate(HmfModelData[obj->model[0]].hmf, curtainCall_FaceData[idx][0], 0, curtainCall_Unused120[chr]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    if (obj->work[0] == 0) {
        obj->model[1] = ModelRead(0, 0xC9);
        Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
        obj->model[2] = ModelRead3(0x430004, 0x288);
        Hu3DModelRemakeStatic(obj->model[2]);
        Hu3DModelDynamicFree(obj->model[2]);
        obj->model[3] = ModelRead3(0x430005, 0x288);
        Hu3DModelObjAllAttrChange(obj->model[3], 0x80000000, 0x80000000);
        Hu3DModelRemakeStatic(obj->model[3]);
        Hu3DModelDynamicFree(obj->model[3]);
        curtainCall_SharedModel[0] = obj->model[1];
        curtainCall_SharedModel[1] = obj->model[2];
        curtainCall_SharedModel[2] = obj->model[3];
    } else {
        obj->model[1] = Hu3DModelLink(curtainCall_SharedModel[0]);
        obj->model[2] = Hu3DModelLink(curtainCall_SharedModel[1]);
        obj->model[3] = Hu3DModelLink(curtainCall_SharedModel[2]);
    }
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DMotionTimeSet(obj->model[2], curtainCall_Random(50));
    switch (obj->work[1]) {
        case 0:
            obj->trans.x = -225.0f;
            obj->trans.z = 0.0f;
            obj->trans.y = 3.0f;
            break;
        case 1:
            obj->trans.x = -75.0f;
            obj->trans.z = 10.0f;
            obj->trans.y = 5.0f;
            break;
        case 2:
            obj->trans.x = 75.0f;
            obj->trans.z = 0.0f;
            obj->trans.y = 3.0f;
            break;
        case 3:
            obj->trans.x = 225.0f;
            obj->trans.z = 10.0f;
            obj->trans.y = 5.0f;
            break;
    }
    slot->bubbleY = obj->trans.y + 160.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[2], obj->trans.x, slot->bubbleY, obj->trans.z);
    Hu3DModelPosSet(obj->model[3], obj->trans.x, slot->bubbleY, obj->trans.z);
    obj->rot.x = 0.0f;
    obj->rot.y = 180.0f;
    obj->rot.z = 0.0f;
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    obj->scale.x = 0.8f;
    obj->scale.y = 0.8f;
    obj->scale.z = 0.8f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    slot->scale.x = 1.0f;
    slot->scale.y = 0.05f;
    slot->scale.z = 1.0f;
    Hu3DModelScaleSet(obj->model[2], slot->scale.x, slot->scale.y, slot->scale.z);
    Hu3DModelScaleSet(obj->model[3], slot->scale.x, slot->scale.y, slot->scale.z);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    curtainCall_MotionSet(obj, 3, 2);
    slot->motion = 3;
    curtainCall_Choice[idx] = 0;
    curtainCall_FirstOut[0] = -1;
    curtainCall_FirstOut[1] = -1;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    Hu3DModelCameraSet(obj->model[2], 1);
    Hu3DModelCameraSet(obj->model[3], 1);
    obj->work[1] = GwPlayer[idx].stat & 1;
    curtainCall_Difficulty[idx] = GwPlayer[idx].cpu_difficulty;
    obj->work[3] = GwPlayer[idx].pad;
    obj->func = curtainCall_PlayerUpdate;
}

// Add the four players in random places.
void curtainCall_PlayersAdd(void) {
    s8 pool[4];
    s8 unused[4];
    CurtainCallPlayer *slot;
    omObjData *obj;
    u16 kind = 0;
    s8 i;
    s8 j;
    s8 count;
    s8 pick;

    for (i = 0; i < 4; i++) {
        pool[i] = i;
        unused[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                kind = 0;
                break;
            case 1:
                kind = 1;
                break;
            case 2:
                kind = 2;
                break;
            case 3:
                kind = 3;
                break;
        }
        slot = &curtainCall_Player[i];
        obj = omAddObj(700, 5, 10, -1, curtainCall_PlayerCreate);
        obj->work[0] = kind;
        slot->obj = obj;
        pick = curtainCall_Random(4 - i);
        obj->work[1] = pool[pick];
        unused[pool[pick]] = 0;
        for (j = 0, count = 0; j < 4; j++) {
            if (unused[j] != 0) {
                pool[count] = j;
                count++;
            }
        }
    }
}

typedef struct CurtainCallParadeId {
    /* 0x00 */ s8 id;
    /* 0x01 */ char unk01[7];
} CurtainCallParadeId;

extern u8 D_800D6A90_main;
extern s8 curtainCall_HopHeight[];
extern f32 curtainCall_HopScale[];
extern s16 curtainCall_KindSound[];
extern s8 curtainCall_AnswerPlace;
extern CurtainCallParadeId curtainCall_ParadeKind[];

// Show one parade character and make it hop when it is the answer.
void curtainCall_ActorUpdate(omObjData *obj) {
    s8 index = obj->work[0];
    CurtainCallActor *slot = &((CurtainCallActor *)&curtainCall_Actor)[index];

    if (curtainCall_State < 2) {
        return;
    }
    switch (curtainCall_Phase) {
        case 0:
            slot->hopStep = 0;
            slot->soundDone = 0;
            if (index >= 4) {
                obj->trans.y = 190.0f;
            } else {
                obj->trans.y = 125.0f;
            }
            slot->scale.x = slot->scale.z = 1.0f;
            break;
        case 1:
            if (omPauseChk() + D_800D6A90_main != 0) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 0);
            }
            break;
        case 2:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            break;
        case 3:
            break;
        case 6:
            if (curtainCall_AnswerPlace == curtainCall_ParadeKind[index].id) {
                if (curtainCall_State < 3 || (curtainCall_State == 3 && slot->hopStep != 0)) {
                    obj->trans.y += curtainCall_HopHeight[slot->hopStep];
                    slot->scale.x = slot->scale.z = curtainCall_HopScale[slot->hopStep];
                    slot->hopStep = (slot->hopStep + 1) % 25;
                    if (slot->soundDone == 0) {
                        slot->soundDone++;
                        HuAudFXPlay(curtainCall_KindSound[curtainCall_AnswerKind]);
                    }
                }
            }
        case 4:
        case 5:
            if (omPauseChk() + D_800D6A90_main != 0) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            } else {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(obj->model[1], 4, 0);
            }
            break;
    }
    if (curtainCall_State >= 4) {
        if (slot->hopDelay > 0) {
            slot->hopDelay--;
        } else {
            obj->trans.y += curtainCall_HopHeight[slot->hopStep];
            slot->scale.x = slot->scale.z = curtainCall_HopScale[slot->hopStep];
            slot->hopStep = (slot->hopStep + 1) % 25;
        }
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 125.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], slot->scale.x, slot->scale.y, slot->scale.z);
}

// Create one of the six parade characters.
void curtainCall_ActorCreate(omObjData *obj) {
    s8 index = obj->work[0];
    CurtainCallActor *slot = &((CurtainCallActor *)&curtainCall_Actor)[index];

    switch (index) {
        case 0:
            obj->model[0] = ModelRead3(0xA008E, 0x2B9);
            MotionRead(obj, 0, 0xA0097);
            MotionRead(obj, 1, 0xA0098);
            MotionRead(obj, 2, 0xA0099);
            obj->work[1] = 0;
            curtainCall_SharedModel[0] = obj->model[0];
            curtainCall_ActorSource = obj;
            break;
        case 1:
            obj->model[0] = Hu3DModelLink(curtainCall_SharedModel[0]);
            obj->work[1] = 0;
            obj->motion[0] = curtainCall_ActorSource->motion[0];
            obj->motion[1] = curtainCall_ActorSource->motion[1];
            obj->motion[2] = curtainCall_ActorSource->motion[2];
            break;
        case 2:
            obj->model[0] = ModelRead3(0xA00A5, 0x2B9);
            MotionRead(obj, 0, 0xA00A8);
            MotionRead(obj, 1, 0xA00A9);
            MotionRead(obj, 2, 0xA00AA);
            obj->work[1] = 1;
            curtainCall_SharedModel[0] = obj->model[0];
            curtainCall_ActorSource = obj;
            break;
        case 3:
            obj->model[0] = Hu3DModelLink(curtainCall_SharedModel[0]);
            obj->work[1] = 1;
            obj->motion[0] = curtainCall_ActorSource->motion[0];
            obj->motion[1] = curtainCall_ActorSource->motion[1];
            obj->motion[2] = curtainCall_ActorSource->motion[2];
            break;
        case 4:
            obj->model[0] = ModelRead3(0xA00C5, 0x2B9);
            MotionRead(obj, 0, 0xA00CB);
            MotionRead(obj, 1, 0xA00CC);
            MotionRead(obj, 2, 0xA00CD);
            obj->work[1] = 2;
            curtainCall_SharedModel[0] = obj->model[0];
            curtainCall_ActorSource = obj;
            break;
        case 5:
            obj->model[0] = Hu3DModelLink(curtainCall_SharedModel[0]);
            obj->work[1] = 2;
            obj->motion[0] = curtainCall_ActorSource->motion[0];
            obj->motion[1] = curtainCall_ActorSource->motion[1];
            obj->motion[2] = curtainCall_ActorSource->motion[2];
            break;
    }
    curtainCall_MotionSet(obj, 0, 2);
    if (obj->work[0] == 0) {
        obj->model[1] = ModelRead(0, 0xC9);
        Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
        Hu3DModelRemakeStatic(obj->model[1]);
        Hu3DModelDynamicFree(obj->model[1]);
        HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
        curtainCall_SharedModel[1] = obj->model[1];
    } else {
        obj->model[1] = Hu3DModelLink(curtainCall_SharedModel[1]);
    }
    obj->trans.x = -1500.0f;
    obj->trans.y = 125.0f;
    obj->trans.z = -725.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 125.0f, obj->trans.z);
    if (index == 0 || index == 1) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    if (index == 2 || index == 3) {
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    if (index == 4 || index == 5) {
        obj->scale.x = obj->scale.y = obj->scale.z = 0.52f;
        Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    }
    slot->scale.x = slot->scale.z = 1.0f;
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = curtainCall_ActorUpdate;
}

// Add the six parade characters.
void curtainCall_ActorsAdd(void) {
    s16 i;
    omObjData *obj;

    for (i = 0; i < 6; i++) {
        obj = omAddObj(800, 3, 4, -1, curtainCall_ActorCreate);
        curtainCall_Parade[i].obj = obj;
        obj->work[0] = i;
        curtainCall_Actor = obj;
        omSetStatBit(obj, 0xA0);
    }
}

// Keep the host's shadow in place.
void curtainCall_HostUpdate(omObjData *obj) {
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 127.0f, obj->trans.z);
}

// Create the host.
void curtainCall_HostCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0xA0000, 0x2B9);
    MotionRead(obj, 0, 0xA000C);
    curtainCall_MotionSet(obj, 0, 2);
    obj->model[1] = ModelRead(0, 0xC9);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x80000000, 0);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HuMtxTransF(HmfModelData[obj->model[1]].mtx, 0.0f, 0.0f, 0.0f);
    obj->trans.x = -450.0f;
    obj->trans.y = 125.0f;
    obj->trans.z = -350.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    obj->scale.x = 0.8f;
    obj->scale.y = 0.8f;
    obj->scale.z = 0.8f;
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelCameraSet(obj->model[0], 1);
    Hu3DModelCameraSet(obj->model[1], 1);
    obj->func = curtainCall_HostUpdate;
}

// Add the host object.
void curtainCall_HostAdd(void) {
    curtainCall_Host = omAddObj(600, 3, 2, -1, curtainCall_HostCreate);
}

// Light up the answer's place, then fade out.
void curtainCall_HighlightUpdate(omObjData *obj) {
    CurtainCallHighlight *fade = &curtainCall_Highlight;

    switch (curtainCall_Phase) {
        case 0:
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            break;
        case 5:
            switch (curtainCall_Round) {
                case 0:
                    obj->trans.x = (f32)curtainCall_PlaceX3[curtainCall_AnswerPlace] + (f32)curtainCall_Unused228[curtainCall_AnswerPlace];
                    break;
                case 1:
                    obj->trans.x = (f32)curtainCall_PlaceX5[curtainCall_AnswerPlace] + (f32)curtainCall_Unused22C[curtainCall_AnswerPlace];
                    break;
                case 2:
                    obj->trans.x = (f32)curtainCall_PlaceX6[curtainCall_AnswerPlace] + (f32)curtainCall_Unused234[curtainCall_AnswerPlace];
                    break;
            }
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            break;
    }
    if (curtainCall_State >= 3) {
        if (fade->alpha <= 0) {
            fade->alpha = 0;
            Hu3DModelAttrChange(obj->model[0], 4, 4);
        } else {
            fade->alpha -= 5;
            Hu3DModelTPLvlSet(obj->model[0], fade->alpha);
        }
    }
}

void curtainCall_HighlightUpdate(omObjData *);
extern s16 curtainCall_HighlightAlpha;

// Create the highlight, hidden.
void curtainCall_HighlightCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x430006, 0x2A8);
    Hu3DModelColorChangeInit(obj->model[0]);
    Hu3DModelTPLvlSet(obj->model[0], 210);
    obj->trans.x = 0.0f;
    obj->trans.y = 125.0f;
    obj->trans.z = -725.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, -725.0f);
    curtainCall_HighlightAlpha = 255;
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelCameraSet(obj->model[0], 1);
    obj->func = curtainCall_HighlightUpdate;
}

// Add the highlight object.
void curtainCall_HighlightAdd(void) {
    curtainCall_Highlight.obj = omAddObj(900, 1, 1, -1, curtainCall_HighlightCreate);
}

// Animate the characters while the parade halts.
void curtainCall_ParadeHaltMotion(void) {
    s8 i;
    s8 timer = curtainCall_HaltFrame;

    for (i = 0; i < 6; i++) {
        switch (timer) {
            case 0:
                curtainCall_MotionSetRange(curtainCall_Parade[i].obj, 1, 0, 5, 2);
                break;
            case 25:
                curtainCall_MotionSetRange(curtainCall_Parade[i].obj, 2, 0, 5, 2);
                break;
            case 50:
                curtainCall_MotionSetRange(curtainCall_Parade[i].obj, 0, 0, 5, 2);
                break;
        }
    }
    if (timer == 50) {
        curtainCall_ParadeTime++;
        curtainCall_HaltFrame = 0;
    } else {
        curtainCall_HaltFrame++;
    }
}

// Move the parade, halting and changing speed by round.
void curtainCall_ParadeMove(void) {
    s8 speed = 0;
    s8 i;
    s16 time;

    if (curtainCall_ParadeTime == curtainCall_HaltTime[0] || curtainCall_ParadeTime == curtainCall_HaltTime[1]) {
        curtainCall_ParadeHaltMotion();
        return;
    }
    time = ++curtainCall_ParadeTime;
    switch (curtainCall_Round) {
        case 0:
            speed = 6;
            break;
        case 1:
            if (time < 60) {
                speed = 6;
            } else if (time < 105) {
                speed = curtainCall_ParadeSpeed2[curtainCall_SpeedPattern][0];
            } else if (time < 150) {
                speed = 6;
            } else if (time < 195) {
                speed = curtainCall_ParadeSpeed2[curtainCall_SpeedPattern][1];
            } else if (time < 240) {
                speed = 6;
            } else if (time < 285) {
                speed = curtainCall_ParadeSpeed2[curtainCall_SpeedPattern][2];
            } else {
                speed = 6;
            }
            break;
        case 2:
            if (time < 60) {
                speed = 6;
            } else if (time < 105) {
                speed = curtainCall_ParadeSpeed3[curtainCall_SpeedPattern][0];
            } else if (time < 150) {
                speed = 6;
            } else if (time < 195) {
                speed = curtainCall_ParadeSpeed3[curtainCall_SpeedPattern][1];
            } else if (time < 240) {
                speed = curtainCall_ParadeSpeed3[curtainCall_SpeedPattern][2];
            } else if (time < 285) {
                speed = 6;
            } else if (time < 330) {
                speed = curtainCall_ParadeSpeed3[curtainCall_SpeedPattern][3];
            } else {
                speed = 6;
            }
            break;
    }
    for (i = 0; i < 6; i++) {
        if (curtainCall_Parade[i].active != 0) {
            curtainCall_Parade[i].obj->trans.x += speed;
        }
    }
}

// List the players still in and count those out.
void curtainCall_ResultCollect(void *unused) {
    CurtainCallPlayerOut *slot;
    s8 i;
    s8 n;

    curtainCall_OutCount = 0;
    for (i = 0; i < 4; i++) {
        curtainCall_ResultChar[i] = 0;
    }
    for (i = 0, n = 0; i < 4; i++) {
        slot = &curtainCall_Player[i];
        if (slot->out == 0) {
            curtainCall_ResultChar[n] = GwPlayer[slot->obj->work[0]].chr;
            curtainCall_ResultPlayer[n] = ((u8 *)slot->obj->work)[3];
            n++;
        } else {
            curtainCall_OutCount++;
        }
    }
}

// Choose the place asked about and whether it counts from the front.
void curtainCall_QuestionPick(void) {
    s8 chars[8];
    s8 pick;
    s8 i;

    for (i = 0; i < 6; i++) {
        chars[curtainCall_Parade[i].id] = curtainCall_Parade[i].obj->work[1];
    }
    switch (curtainCall_Round) {
        case 0:
            pick = curtainCall_Random(3);
            curtainCall_AnswerKind = chars[pick];
            curtainCall_AnswerPlace = pick;
            curtainCall_QuestionFromFront[0] = curtainCall_Random(2);
            if (curtainCall_QuestionFromFront[0] != 0) {
                curtainCall_QuestionFromFront[1] = pick;
            } else {
                curtainCall_QuestionNo[0] = 2 - pick;
            }
            break;
        case 1:
            pick = curtainCall_Random(5);
            curtainCall_AnswerKind = chars[pick];
            curtainCall_AnswerPlace = pick;
            curtainCall_QuestionFromFront[0] = curtainCall_Random(2);
            if (curtainCall_QuestionFromFront[0] != 0) {
                curtainCall_QuestionFromFront[1] = pick;
            } else {
                curtainCall_QuestionNo[0] = 4 - pick;
            }
            break;
        case 2:
            pick = curtainCall_Random(6);
            curtainCall_AnswerKind = chars[pick];
            curtainCall_AnswerPlace = pick;
            curtainCall_QuestionFromFront[0] = curtainCall_Random(2);
            if (curtainCall_QuestionFromFront[0] != 0) {
                curtainCall_QuestionFromFront[1] = pick;
            } else {
                curtainCall_QuestionNo[0] = 5 - pick;
            }
            break;
    }
}

void HuAudFXStopId(s32);
void curtainCall_QuestionPick(void);
void curtainCall_ParadeMove(void);
extern u8 curtainCall_KindOrder[][3];
extern s16 curtainCall_ParadeStartX[];
extern s16 curtainCall_PlaceX3[];
extern s16 curtainCall_PlaceX5[];
extern s16 curtainCall_PlaceX6[];
extern s8 curtainCall_LastActor;

// Run one round by phase.
void curtainCall_RoundUpdate(void) {
    s8 pool[6];
    s8 avail[6];
    omObjData *obj;
    omObjData *curtain;
    s8 i;
    s8 j;
    s8 k;
    s8 r;
    s8 flip;
    CurtainCallEntry *base;
    CurtainCallActor *w;

    base = curtainCall_Entry;
    obj = base[0].obj;
    curtain = curtainCall_Entry[11].obj;
    switch (curtainCall_Phase) {
        case 0:
            switch (curtainCall_Round) {
                case 0:
                    curtainCall_Parade[0].active = curtainCall_Parade[2].active = curtainCall_Parade[4].active = 1;
                    curtainCall_Parade[1].active = curtainCall_Parade[3].active = curtainCall_Parade[5].active = 0;
                    r = curtainCall_Random(6);
                    curtainCall_Parade[0].id = curtainCall_KindOrder[r][0];
                    curtainCall_Parade[2].id = curtainCall_KindOrder[r][1];
                    curtainCall_Parade[4].id = curtainCall_KindOrder[r][2];
                    curtainCall_Parade[1].id = 3;
                    curtainCall_Parade[3].id = 4;
                    curtainCall_Parade[5].id = 5;
                    break;
                case 1:
                case 2:
                    for (i = 0; i < 6; i++) {
                        pool[i] = i;
                        avail[i] = 1;
                    }
                    for (i = 0; i < 6; i++) {
                        r = curtainCall_Random(6 - i);
                        curtainCall_Parade[i].id = pool[r];
                        avail[pool[r]] = 0;
                        for (j = 0, k = 0; j < 6; j++) {
                            if (avail[j] != 0) {
                                pool[k] = j;
                                k++;
                            }
                        }
                    }
                    for (i = 0; i < 6; i++) {
                        curtainCall_Parade[i].active = 1;
                        if (curtainCall_Round == 1 && curtainCall_Parade[i].id == 5) {
                            curtainCall_Parade[i].active = 0;
                        }
                    }
                    break;
            }
            switch (curtainCall_Round) {
                case 0:
                    curtainCall_HaltTime[0] = 108;
                    curtainCall_HaltTime[1] = 1000;
                    break;
                case 1:
                    curtainCall_HaltTime[0] = curtainCall_Random(75) + 60;
                    curtainCall_HaltTime[1] = curtainCall_Random(105) + 135;
                    curtainCall_SpeedPattern = curtainCall_Random(3);
                    break;
                case 2:
                    curtainCall_HaltTime[0] = curtainCall_Random(105) + 60;
                    curtainCall_HaltTime[1] = curtainCall_Random(135) + 165;
                    curtainCall_SpeedPattern = curtainCall_Random(6);
                    break;
            }
            for (i = 0; i < 6; i++) {
                if (curtainCall_Parade[i].active != 0) {
                    curtainCall_Parade[i].obj->trans.x = curtainCall_ParadeStartX[curtainCall_Parade[i].id];
                } else {
                    curtainCall_Parade[i].obj->trans.x = -1500.0f;
                }
            }
            curtainCall_HaltFrame = 0;
            curtainCall_ParadeTime = 0;
            Hu3DMotionSpeedSet(obj->model[0], -1.0f);
            for (i = 0; i < 6; i++) {
                switch (curtainCall_Round) {
                    case 0:
                        if (curtainCall_Parade[i].id == 2) {
                            curtainCall_LastActor = i;
                        }
                        break;
                    case 1:
                        if (curtainCall_Parade[i].id == 4) {
                            curtainCall_LastActor = i;
                        }
                        break;
                    case 2:
                        if (curtainCall_Parade[i].id == 5) {
                            curtainCall_LastActor = i;
                        }
                        break;
                }
            }
            curtainCall_QuestionPick();
            curtainCall_Phase = 1;
            break;
        case 1:
            if ((s32)HmfModelData[obj->model[0]].unk40 <= 0) {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            curtainCall_ParadeMove();
            if (curtainCall_Parade[curtainCall_LastActor].obj->trans.x >= 500.0f) {
                curtainCall_Phase = 2;
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                Hu3DModelAttrChange(curtain->model[0], 4, 0);
                Hu3DModelAttrChange(curtain->model[1], 4, 0);
            }
            break;
        case 2:
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            if (curtain->trans.x < 0.0f) {
                curtain->trans.x += 7.0f;
            } else {
                curtain->trans.x = 0.0f;
                HuAudFXPlay(0x298);
                GMesCreate(0x1A, 10, 0xA0, 0x1C);
                curtainCall_Timer = 301;
                curtainCall_QuestionOpen();
                HuAudFXPlay(0x414);
                curtainCall_Phase = 3;
            }
            break;
        case 3:
            if (curtainCall_Timer > 0) {
                curtainCall_Timer--;
                GMesTimerValueSet((curtainCall_Timer + 29) / 30);
            } else {
                GMesTimerEnd();
                HuAudFXStopId(0x414);
                curtainCall_Phase = 4;
            }
            break;
        case 4:
            if (curtain->trans.x > -450.0f) {
                curtain->trans.x -= 7.0f;
                if (curtain->trans.x < -300.0f && curtainCall_SoundDone == 0) {
                    HuAudSeqVolFadeOut(30);
                    curtainCall_SoundDone = 1;
                }
            } else {
                curtain->trans.x = -450.0f;
                Hu3DModelAttrChange(curtain->model[0], 4, 4);
                Hu3DModelAttrChange(curtain->model[1], 4, 4);
                curtainCall_SoundDone = 0;
                for (i = 0; i < 6; i++) {
                    if (curtainCall_Parade[i].active != 0) {
                        switch (curtainCall_Round) {
                            case 0:
                                curtainCall_Parade[i].obj->trans.x = curtainCall_PlaceX3[curtainCall_Parade[i].id];
                                break;
                            case 1:
                                curtainCall_Parade[i].obj->trans.x = curtainCall_PlaceX5[curtainCall_Parade[i].id];
                                break;
                            case 2:
                                curtainCall_Parade[i].obj->trans.x = curtainCall_PlaceX6[curtainCall_Parade[i].id];
                                break;
                        }
                    } else {
                        curtainCall_Parade[i].obj->trans.x = -1500.0f;
                    }
                }
                curtainCall_Phase = 5;
                HuAudFXPlay(0x419);
                curtainCall_QuestionClose();
            }
            break;
        case 5:
            curtainCall_QuestionDone();
            Hu3DMotionSpeedSet(obj->model[0], -1.0f);
            if ((s32)HmfModelData[obj->model[0]].unk40 <= 0) {
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                HuAudFXPlay(0x522);
                curtainCall_Timer = 100;
                curtainCall_Phase = 6;
            }
            break;
        case 6:
            if (curtainCall_Timer > 0) {
                curtainCall_Timer--;
                break;
            }
            switch (curtainCall_Round) {
                case 0:
                case 1:
                    curtainCall_ResultCollect(base);
                    if (curtainCall_OutCount >= 3) {
                        curtainCall_Round = 3;
                        flip = curtainCall_Random(2);
                        for (i = 0; i < 6; i++) {
                            for (j = 0; j < 6; j++) {
                                if (curtainCall_Parade[i].id == j) {
                                    w = (CurtainCallActor *)&curtainCall_Entry[5 + i];
                                    if (flip) {
                                        w->hopDelay = curtainCall_Parade[i].id * 5;
                                    } else {
                                        w->hopDelay = (5 - j) * 5;
                                    }
                                    break;
                                }
                            }
                        }
                        return;
                    }
                    break;
                case 2:
                    curtainCall_ResultCollect(base);
                    curtainCall_Round++;
                    flip = curtainCall_Random(2);
                    for (i = 0; i < 6; i++) {
                        for (j = 0; j < 6; j++) {
                            if (curtainCall_Parade[i].id == j) {
                                w = (CurtainCallActor *)&curtainCall_Entry[5 + i];
                                if (flip) {
                                    w->hopDelay = curtainCall_Parade[i].id * 5;
                                } else {
                                    w->hopDelay = (5 - j) * 5;
                                }
                                break;
                            }
                        }
                    }
                    return;
            }
            if (curtainCall_SoundDone == 0) {
                curtainCall_SoundDone = 1;
                HuAudFXFadeOutAll(30);
                HuAudSeqVolFadeIn(30);
            }
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            if ((s32)HmfModelData[obj->model[0]].unk40 >= 60) {
                Hu3DMotionTimeSet(obj->model[0], 60.0f);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                curtainCall_SoundDone = 0;
                curtainCall_Round++;
                curtainCall_Phase = 0;
            }
            break;
    }
}

// Set up the camera.
void curtainCall_CameraInit(void) {
    u32 i;

    for (i = 0; i < 1; i++) {
        CZoomM[i] = 1520.0f;
        CRotM[i].x = 347.14f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 225.0f;
        CenterM[i].z = -25.0f;
    }
}

// Leave the overlay.
void curtainCall_Exit(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Free the faces and leave once the screen has faded out.
void curtainCall_ExitWait(omObjData *obj) {
    s8 i;
    s8 j;

    if (WipeStatGet() == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 3; j++) {
                DataClose(curtainCall_FaceData[i][j]);
            }
            HmfAnimKill(curtainCall_FaceAnim[i]);
        }
        obj->func = (void (*)(omObjData *))curtainCall_Exit;
    }
}

// Fade out and leave early when asked to.
void curtainCall_QuitCheck(omObjData *obj) {
    if (D_800D530C_main == 1) {
        curtainCall_QuestionClose();
        WipeCreateOut(0, 20);
        obj->func = curtainCall_ExitWait;
        HuAudSeqFadeOut(30);
        HuAudFXFadeOutAll(30);
    }
}

extern s16 curtainCall_StartTime;

// Run the main flow by state.
void curtainCall_StateUpdate(omObjData *obj) {
    switch (curtainCall_State) {
        case 0:
            GMesCreate(3);
            curtainCall_State = 1;
            curtainCall_StartTime = 0;
            break;
        case 1:
            if (GMesStatGet() == 0) {
                curtainCall_State = 2;
                curtainCall_Phase = 0;
            }
            if (++curtainCall_StartTime == 62) {
                HuAudSeqPlay(0x31);
            }
            break;
        case 2:
            curtainCall_RoundUpdate();
            if (curtainCall_Round == 3) {
                GMesCreate(14);
                HuAudSeqFadeOut(120);
                curtainCall_State = 3;
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                curtainCall_State = 4;
                curtainCall_Timer = 0;
            }
            break;
        case 4:
            if (curtainCall_OutCount == 4) {
                if (++curtainCall_Timer >= 16) {
                    curtainCall_State = 5;
                }
            } else {
                if (++curtainCall_Timer >= 16) {
                    curtainCall_State = 6;
                }
            }
            break;
        case 6:
            switch (curtainCall_OutCount) {
                case 0:
                    GMesCreate(0x23, curtainCall_ResultChar[0], curtainCall_ResultChar[1], curtainCall_ResultChar[2], curtainCall_ResultChar[3]);
                    GwPlayer[curtainCall_ResultPlayer[0]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[1]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[2]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[3]].bonusCoin = 10;
                    HuAudSeqPlay(0x66);
                    break;
                case 1:
                    GMesCreate(0x22, curtainCall_ResultChar[0], curtainCall_ResultChar[1], curtainCall_ResultChar[2]);
                    GwPlayer[curtainCall_ResultPlayer[0]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[1]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[2]].bonusCoin = 10;
                    HuAudSeqPlay(0x66);
                    break;
                case 2:
                    GMesCreate(0x1E, curtainCall_ResultChar[0], curtainCall_ResultChar[1]);
                    GwPlayer[curtainCall_ResultPlayer[0]].bonusCoin = 10;
                    GwPlayer[curtainCall_ResultPlayer[1]].bonusCoin = 10;
                    HuAudSeqPlay(0x66);
                    break;
                case 3:
                    GMesCreate(0x16, curtainCall_ResultChar[0]);
                    GwPlayer[curtainCall_ResultPlayer[0]].bonusCoin = 10;
                    HuAudSeqPlay(0x65);
                    break;
            }
            curtainCall_Timer = 15;
            curtainCall_State = 7;
            break;
        case 5:
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
            curtainCall_Timer = 15;
            curtainCall_State = 7;
            break;
        case 7:
            if (GMesStatGet() == 0 && --curtainCall_Timer <= 0) {
                WipeCreateOut(0, 20);
                obj->func = curtainCall_ExitWait;
            }
            break;
    }
}

// Create everything, fade in and start the flow.
void curtainCall_Start(omObjData *obj) {
    curtainCall_State = 0;
    curtainCall_Phase = 20;
    curtainCall_Timer = 0;
    curtainCall_Round = 0;
    curtainCall_QuestionPrc = NULL;
    curtainCall_SoundDone = 0;
    curtainCall_CameraInit();
    curtainCall_StageAdd();
    curtainCall_HighlightAdd();
    curtainCall_HostAdd();
    curtainCall_PlayersAdd();
    curtainCall_ActorsAdd();
    WipeCreateIn(255, 16);
    obj->func = curtainCall_StateUpdate;
}

// Do nothing.
void curtainCall_ViewUnused(void) {
}

// Set up the view object, scissor and viewport.
void curtainCall_ViewCreate(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 1;
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    omCameraViewAddMulti(1);
    for (i = 0; i < 1; i++) {
        ScissorSet(i, curtainCall_ViewTbl[i].scissor[0], curtainCall_ViewTbl[i].scissor[1], curtainCall_ViewTbl[i].scissor[2], curtainCall_ViewTbl[i].scissor[3]);
        ViewportSet(i, curtainCall_ViewTbl[i].viewport[0], curtainCall_ViewTbl[i].viewport[1], curtainCall_ViewTbl[i].viewport[2], curtainCall_ViewTbl[i].viewport[3], curtainCall_ViewTbl[i].viewport[4], curtainCall_ViewTbl[i].viewport[5]);
        Hu3DCamSetPerspective(i, curtainCall_ViewTbl[i].fov, 80.0f, 8000.0f);
    }
}

// Set up objects, lights and the two main objects.
void curtainCall_Setup(void) {
    Hu3DAnimInit(50);
    HmfSprInit(50);
    omInitObjMan(50, 3);
    omSysObjInit();
    curtainCall_ViewCreate();
    HmfLightMaxSet(1);
    HmfLightMaxSet(2);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(0, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, 0.0f, 90.0f, 560.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 90.0f, 560.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    GMesPreload(curtainCall_PreloadCharFile, 0);
    GMesPreload(curtainCall_PreloadCharFile, 1);
    omAddObj(1500, 0, 0, -1, curtainCall_Start);
    omAddObj(1500, 0, 0, -1, curtainCall_QuitCheck);
    curtainCall_EntryInit();
}

const s16 curtainCall_PreloadCharFile[] = { -32160, -32159, -32158, 0, 0, 0, 0, 0 };
