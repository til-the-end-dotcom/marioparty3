#include "common.h"
#include "overlays/minigame.h"
#include "toadstoolTitan.h"

// Toadstool Titan: brick blocks, a Super Mushroom and a giant player. toadstoolTitan_Main runs the
// game state by state; toadstoolTitan_PlayMain drives the blocks and the mushroom, and
// toadstoolTitan_PlayerMain a player.
u8 HuSprAnimDataLoad(s32);

u8 omCameraViewAdd(void);
s16 HuParticleBurstCreate(s32, s32);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(s32);
void toadstoolTitan_Setup(omObjData *);
void toadstoolTitan_BlockCreate(omObjData *);
void toadstoolTitan_ObjectCreate(omObjData *);
void toadstoolTitan_CameraMain(omObjData *);
void toadstoolTitan_Player0Init(omObjData *);
void toadstoolTitan_Player1Init(omObjData *);
void toadstoolTitan_Player2Init(omObjData *);
void toadstoolTitan_Player3Init(omObjData *);
extern u8 D_800CD6A6_main;
extern f32 D_800EB73C_minigame;
extern f32 D_800EB760_minigame;
extern f32 D_800EB764_minigame;
extern f32 D_800EB768_minigame;
extern f32 D_800EB76C_minigame;
extern u8 D_800EBEB0_minigame[];
extern const s16 toadstoolTitan_PreloadChars[];
extern u8 toadstoolTitan_UnusedF591[];
extern MgFlowData toadstoolTitan_FlowData;
extern omObjData *toadstoolTitan_BlockObj[];
extern omObjData *toadstoolTitan_StageObj;
extern omObjData *toadstoolTitan_PlayerObj[];

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern s32 toadstoolTitan_CameraInitF;
extern Vec toadstoolTitan_CameraRot;
extern f32 toadstoolTitan_CameraZoom;
extern Vec toadstoolTitan_CameraCenter;

extern omObjData *D_800D6A40_main;
extern f32 toadstoolTitan_BgmPos;

// Set up the screen, lights, objects and the minigame intro.
void toadstoolTitan_Init(void) {
    s32 i;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(32);
    omInitObjMan(100, 0);
    omSysObjInit();
    D_800CD280_main = 1;
    omCameraInit(1);
    D_800CD6A6_main = omCameraViewAdd();
    ScissorSet(D_800CD6A6_main, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(D_800CD6A6_main, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    MgPhysicsInit();
    D_800EB73C_minigame = 15.0f;
    D_800EB760_minigame = 18.0f;
    D_800EB764_minigame = 13.5f;
    D_800EB768_minigame = 9.0f;
    D_800EB76C_minigame = 4.5f;
    MgShadowTypeSet(1);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 73.0f, 95.0f);
    HmfLightColorSet(0, 0x80, 0x80, 0x80);
    HmfLightDirSet(1, 0.0f, 95.0f, 55.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(2, 0.0f, 95.0f, 55.0f);
    HmfLightColorSet(2, 0xFF, 0xFF, 0xFF);
    omAddObj(0, 0, 0, -1, toadstoolTitan_Setup);
    MgStageObjSet((u16)D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = toadstoolTitan_StageObj = omAddObj(4, 58, 58, -1, toadstoolTitan_ObjectCreate);
    omSetStatBit(toadstoolTitan_StageObj, 0xA0);
    for (i = 0; i < 9; i++) {
        D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = toadstoolTitan_BlockObj[i] = omAddObj(2, 2, 2, -1, toadstoolTitan_BlockCreate);
    }
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = toadstoolTitan_PlayerObj[0] = omAddObj(3, 12, 60, -1, toadstoolTitan_Player0Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = toadstoolTitan_PlayerObj[1] = omAddObj(3, 12, 60, -1, toadstoolTitan_Player1Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = toadstoolTitan_PlayerObj[2] = omAddObj(3, 12, 60, -1, toadstoolTitan_Player2Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = toadstoolTitan_PlayerObj[3] = omAddObj(3, 12, 60, -1, toadstoolTitan_Player3Init);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, toadstoolTitan_CameraMain), 0xA0);
    WipeCreateIn(0xFF, 30);
    GMesPreload(toadstoolTitan_PreloadChars, 1);
    toadstoolTitan_FlowData.type = 0;
    toadstoolTitan_FlowData.openDelay = 45;
    toadstoolTitan_FlowData.timer = 1800;
    toadstoolTitan_FlowData.timeDisplay = 2;
    toadstoolTitan_FlowData.timerMode = 1;
    toadstoolTitan_FlowData.finishDelay = 60;
    toadstoolTitan_FlowData.closeDelay = 165;
    toadstoolTitan_FlowData.unk04 = 0;
    toadstoolTitan_FlowData.unk05 = 0;
    toadstoolTitan_FlowData.timeLimit = -1;
    MgFlowInit(&toadstoolTitan_FlowData);
}

// Empty function.
void toadstoolTitan_Empty(void) {
}

typedef struct TitanPlayerEntry {
    /* 0x00 */ s8 chr;
    /* 0x01 */ s8 player;
    /* 0x02 */ s8 group;
    /* 0x03 */ s8 pad;
    /* 0x04 */ s8 difficulty;
    /* 0x05 */ char unk05;
    /* 0x06 */ s16 face;    // probably the face shown during play
    /* 0x08 */ s16 winFace; // probably
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ s32 winMotion; // with the character in the upper half; also played as a voice
} TitanPlayerEntry;
typedef struct TitanMusic {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
} TitanMusic;
extern u32 toadstoolTitan_StateTime;
extern u8 toadstoolTitan_ExitTime;
extern s16 toadstoolTitan_ItemState;
extern s8 toadstoolTitan_Winner;
extern u16 toadstoolTitan_ExitF;
extern s16 toadstoolTitan_State;
extern u32 toadstoolTitan_ItemTime;
extern TitanPlayerEntry *toadstoolTitan_Player[];
extern TitanPlayerEntry toadstoolTitan_PlayerData[4];
extern s8 toadstoolTitan_GiantPlayerNo;
extern u8 toadstoolTitan_PlayerStateTbl[4];
extern u8 toadstoolTitan_ShakeTime;
extern u8 toadstoolTitan_HumanCount;
extern TitanMusic toadstoolTitan_Music;
extern u8 toadstoolTitan_PlayerGroup[4];
extern u8 toadstoolTitan_StartPos[4];
void toadstoolTitan_Main(void);

// Reset the game state and give each player a random starting side.
void toadstoolTitan_Setup(omObjData *obj) {
    s32 i;
    s32 group;

    toadstoolTitan_ExitF = 0;
    toadstoolTitan_State = 0;
    toadstoolTitan_StateTime = 0;
    toadstoolTitan_Winner = 5;
    toadstoolTitan_ExitTime = 0;
    toadstoolTitan_ItemState = 0;
    toadstoolTitan_ItemTime = 0;
    toadstoolTitan_GiantPlayerNo = -1;
    toadstoolTitan_PlayerStateTbl[0] = toadstoolTitan_PlayerStateTbl[1] = toadstoolTitan_PlayerStateTbl[2] = toadstoolTitan_PlayerStateTbl[3] = 0;
    toadstoolTitan_ShakeTime = 0;
    toadstoolTitan_HumanCount = 0;
    toadstoolTitan_Music.unk00 = toadstoolTitan_Music.unk01 = 0;
    toadstoolTitan_BgmPos = -1.0f;
    for (i = 0; i < 4; i++) {
        toadstoolTitan_Player[i] = &toadstoolTitan_PlayerData[i];
        bzero(toadstoolTitan_Player[i], sizeof(TitanPlayerEntry));
    }
    for (i = 0; i < 4; i++) {
        group = toadstoolTitan_PlayerGroup[i] = GwPlayer[i].group;
        toadstoolTitan_Player[group]->player = i;
        toadstoolTitan_Player[group]->pad = GwPlayer[i].pad;
        toadstoolTitan_Player[group]->chr = GwPlayer[i].chr;
        toadstoolTitan_Player[group]->group = group;
        toadstoolTitan_Player[group]->difficulty = (GwPlayer[i].stat & 1) ? GwPlayer[i].cpu_difficulty : -1;
        toadstoolTitan_HumanCount += (toadstoolTitan_Player[group]->difficulty == -1);
    }
    for (i = 0; i < 4; i++) {
        toadstoolTitan_StartPos[i] = rand8() & 3;
        for (group = 0; group < i; group++) {
            if (toadstoolTitan_StartPos[i] == toadstoolTitan_StartPos[group]) {
                i--;
                break;
            }
        }
    }
    obj->func = (void (*)(omObjData *))toadstoolTitan_Main;
}

const s16 toadstoolTitan_PreloadChars[] = {
    -32160, -32159, -32158, -32157, -32156, -32155, -32154, -32153, -32152, -32151, -32150, -32149,
    -32148, -32147, -32146, -32145, -32144, -32143, -32142, -32141, -32140, -32139, -32138, -32137,
    -32136, -32135, -32177, -32176, -32175, -32174, -32173, -32172, -32171, -32170, -32169, -32168, 0, 0,
};

/* TitanPlayerEntry is defined above toadstoolTitan_Setup */

typedef struct TitanHud {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ char unk01[0x11];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ char unk13[9];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
} TitanHud;

/* TitanMusic is defined above toadstoolTitan_Setup */

typedef struct TitanPlayerWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ char unk40[0x1C];
    /* 0x5C */ s32 unk5C;
} TitanPlayerWork;

extern TitanHud toadstoolTitan_Result;
extern s16 toadstoolTitan_WaitTime;
typedef struct TitanChrTbl {
    s32 v[8];
} TitanChrTbl;
const TitanChrTbl toadstoolTitan_ChrTbl = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
extern s16 D_800D037E_main;
void toadstoolTitan_BgmTimeSet(void);
void CharVoicePlay(s32);
void HuCharTexAnimStart(s16, s16, s16, s16);

// States of toadstoolTitan_Main.
enum {
    TT_STATE_INTRO,
    TT_STATE_START,
    TT_STATE_PLAY,
    TT_STATE_FINISH,
    TT_STATE_CELEBRATE,
    TT_STATE_DRAW_WAIT,
    TT_STATE_TIME_UP,
    TT_STATE_EXIT,
};

// Runs the states; see the enum above.
void toadstoolTitan_Main(void) {
    s16 i;
    TitanPlayerWork *work;

    toadstoolTitan_StateTime++;
    MgFlowUpdate();
    switch (toadstoolTitan_State) {
        case TT_STATE_INTRO:
            if (MgFlowStateGet() == 1) {
                toadstoolTitan_State = TT_STATE_START;
                toadstoolTitan_StateTime = 0;
            }
            break;
        case TT_STATE_START:
            if (toadstoolTitan_StateTime == 0x3D && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqPlay(0x38);
                toadstoolTitan_Music.unk00 = 1;
            }
            if (MgFlowStateGet() == 2) {
                toadstoolTitan_State = TT_STATE_PLAY;
                toadstoolTitan_StateTime = 0;
            }
            break;
        case TT_STATE_PLAY:
            if (toadstoolTitan_StateTime == 1) {
                toadstoolTitan_BgmTimeSet();
            }
            if (toadstoolTitan_Winner == 5) {
                if (MgFlowStateGet() == 3) {
                    if (toadstoolTitan_Winner == 5) {
                        toadstoolTitan_State = TT_STATE_TIME_UP;
                        toadstoolTitan_Winner = 4;
                        if (toadstoolTitan_ItemState == 5) {
                            toadstoolTitan_ItemTime = 0x96;
                        }
                    } else {
                        toadstoolTitan_State = TT_STATE_FINISH;
                    }
                    toadstoolTitan_StateTime = 0;
                }
            } else {
                toadstoolTitan_State = TT_STATE_FINISH;
                toadstoolTitan_StateTime = 0;
            }
            if (toadstoolTitan_State != TT_STATE_FINISH) {
                break;
            }
        case TT_STATE_FINISH:
            if (toadstoolTitan_StateTime == 0) {
                if (MgFlowStateGet() != 3) {
                    MgFlowStateNext();
                }
                // toadstoolTitan_Result is the flow data from offset 0x06: result type, winner, delays
                toadstoolTitan_Result.unk00 = 0;
                toadstoolTitan_Result.unk12 = toadstoolTitan_Player[toadstoolTitan_Winner]->player;
                GwPlayer[toadstoolTitan_Player[toadstoolTitan_Winner]->player].bonusCoin = 10;
                toadstoolTitan_Music.unk00 = 0;
                if (toadstoolTitan_Music.unk01 != 0 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                    HuAudSubSeqVolFadeOut(0x3C);
                    toadstoolTitan_Music.unk01 = 0;
                }
            }
            if (toadstoolTitan_StateTime == 2) {
                MgFlowResultDelaySet(0x1E);
                toadstoolTitan_WaitTime = 0x3C;
            }
            if (MgFlowStateGet() == 4) {
                toadstoolTitan_State = TT_STATE_CELEBRATE;
                toadstoolTitan_StateTime = 0;
            }
            break;
        case TT_STATE_TIME_UP:
            if (toadstoolTitan_StateTime == 1) {
                toadstoolTitan_Result.unk00 = 4;
                toadstoolTitan_Result.unk1C = 0x5A;
                toadstoolTitan_Result.unk1E = 0x90;
                toadstoolTitan_Music.unk00 = 0;
                if (toadstoolTitan_Music.unk01 != 0 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                    HuAudSubSeqVolFadeOut(0x3C);
                    toadstoolTitan_Music.unk01 = 0;
                }
            }
            if (toadstoolTitan_StateTime == 0x40 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqStop();
            }
            if (toadstoolTitan_StateTime == 0x43 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqVolFadeIn(3);
            }
            if (MgFlowStateGet() == 4) {
                toadstoolTitan_State = TT_STATE_DRAW_WAIT;
                toadstoolTitan_StateTime = 0;
            }
            break;
        case TT_STATE_CELEBRATE:
            if (toadstoolTitan_StateTime == 0x18 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqStop();
            }
            if (toadstoolTitan_StateTime == 0x1B && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqVolFadeIn(3);
            }
            if (toadstoolTitan_StateTime == 0x1D && toadstoolTitan_ItemState == 9) {
                TitanChrTbl tbl = toadstoolTitan_ChrTbl;

                HuCharTexAnimStart(toadstoolTitan_PlayerObj[toadstoolTitan_Winner]->model[0], 1,
                                   tbl.v[toadstoolTitan_Player[toadstoolTitan_Winner]->chr],
                                   toadstoolTitan_Player[toadstoolTitan_Winner]->winFace);
                MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[toadstoolTitan_Winner], 0xD,
                                       HuCharDataIdGet(toadstoolTitan_Player[toadstoolTitan_Winner]->chr, (rand8() & 1) ? 0x2F : 0x30), 1, 0x78);
                CharVoicePlay(toadstoolTitan_Player[toadstoolTitan_Winner]->winMotion);
                HuSndMusStop(D_800D037E_main);
            }
            if (toadstoolTitan_StateTime == 0x1E && toadstoolTitan_ItemState == 9) {
                MgPlayerMotionSet(toadstoolTitan_PlayerObj[toadstoolTitan_Winner], 0xD);
            }
        case TT_STATE_DRAW_WAIT:
            if (toadstoolTitan_State == TT_STATE_DRAW_WAIT) {
                if (toadstoolTitan_StateTime == 1) {
                    for (i = 0; i < 4; i++) {
                        MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[i], 0xE, HuCharDataIdGet(toadstoolTitan_Player[i]->chr, 0x3A), 1, 0x78);
                    }
                    HuSndMusStop(D_800D037E_main);
                }
                if (toadstoolTitan_State == TT_STATE_DRAW_WAIT && toadstoolTitan_StateTime >= 2) {
                    for (i = 0; i < 4; i++) {
                        work = toadstoolTitan_PlayerObj[i]->data;
                        if (work->unk5C != 0x1000 && work->unk38 == 1000.0f) {
                            work->unk3C = 0;
                            MgPlayerMotionSet(toadstoolTitan_PlayerObj[i], 0xE);
                        }
                    }
                }
            }
            if (MgFlowStateGet() == 5) {
                toadstoolTitan_State = TT_STATE_EXIT;
                toadstoolTitan_StateTime = 0;
            }
            break;
        case TT_STATE_EXIT:
            if (toadstoolTitan_StateTime == 1) {
                WipeCreateOut(0, 0x14);
            } else if (toadstoolTitan_StateTime >= 0x20) {
                toadstoolTitan_ExitF = 1;
            }
            break;
    }
    if (toadstoolTitan_ExitF != 0 || D_800D530C_main != 0) {
        if (D_800D530C_main != 0) {
            if (toadstoolTitan_ExitTime == 0) {
                WipeCreateOut(0, 0x14);
                HuAudSeqFadeOut(0x14);
                HuAudSubSeqVolFadeOut(0x14);
                HuAudFXFadeOutAll(0x14);
            }
            toadstoolTitan_ExitTime++;
            if (toadstoolTitan_ExitTime == 0x15 && D_800D6A40_main != NULL) {
                HuSndMusStop(D_800CDBC8_main);
                HuSndMusStop(D_800D037E_main);
            }
            if (toadstoolTitan_ExitTime == 0x17 && D_800D6A40_main != NULL && toadstoolTitan_BgmPos != -1.0f) {
                HuSndMusVolSet(D_800CDBC8_main, toadstoolTitan_BgmPos);
            }
            if (toadstoolTitan_ExitTime >= 0x19) {
                HuSndMusStop(D_800CDBC8_main);
                HuSndMusStop(D_800D037E_main);
                omOvlReturnEx(1);
            }
        } else {
            HuSndMusStop(D_800CDBC8_main);
            HuSndMusStop(D_800D037E_main);
            omOvlReturnEx(1);
        }
    }
}

// Remember the music position when play starts.
void toadstoolTitan_BgmTimeSet(void) {
    ToadstoolTitanWork *work;

    if (D_800D6A40_main != NULL) {
        work = D_800D6A40_main->data;
        toadstoolTitan_BgmPos = work->unk24 = work->unk2C = HuSndMusVolGet(D_800CDBC8_main);
    }
}

typedef struct TitanBoardWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ s8 unk3;
    /* 0x04 */ s8 unk4;
    /* 0x05 */ char unk05[0xAF];
} TitanBoardWork;
extern u8 toadstoolTitan_BlockCreateNo;
extern u8 toadstoolTitan_BlockState[];
void MgObjBoxWallSet(omObjData *, f32, f32, f32, f32, f32, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);

// Create one brick block and its shadow.
void toadstoolTitan_BlockCreate(omObjData *obj) {
    f32 posX[9] = { 0.0f, 110.0f, 250.0f, 250.0f, 110.0f, -110.0f, -250.0f, -250.0f, -110.0f };
    f32 posZ[9] = { 0.0f, -230.0f, -110.0f, 110.0f, 240.0f, 240.0f, 110.0f, -110.0f, -230.0f };
    TitanBoardWork *work;

    if (toadstoolTitan_BlockCreateNo == 0) {
        obj->model[0] = ModelRead3(0x370000, 0xBD);
    } else {
        obj->model[0] = Hu3DModelLink(toadstoolTitan_BlockObj[0]->model[0]);
    }
    omSetTra(obj, posX[toadstoolTitan_BlockCreateNo] * 1.11, 375.0f, posZ[toadstoolTitan_BlockCreateNo] * 1.11 + 20.0);
    omSetSca(obj, 0.6666667f, 0.6666667f, 0.6666667f);
    if (toadstoolTitan_BlockCreateNo == 0) {
        obj->model[1] = ModelRead3(0x370001, 0xBD);
    } else {
        obj->model[1] = Hu3DModelLink(toadstoolTitan_BlockObj[0]->model[1]);
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    Hu3DModelScaleSet(obj->model[1], 0.6666667f, 0.6666667f, 0.6666667f);
    work = obj->data = HuMemAllocTag(sizeof(TitanBoardWork), 0x7918);
    memset(work, 0, sizeof(TitanBoardWork));
    work->unk3 = 1;
    MgObjBoxWallSet(obj, 50.0f, 100.0f, -60.0f, -60.0f, 60.0f,
                           (toadstoolTitan_BlockCreateNo == 4 || toadstoolTitan_BlockCreateNo == 5) ? 120.0f : 60.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 6.0f);
    work->unk4 = toadstoolTitan_BlockCreateNo + 1;
    toadstoolTitan_BlockState[toadstoolTitan_BlockCreateNo] = 0;
    toadstoolTitan_BlockCreateNo++;
    obj->func = NULL;
}

extern s16 toadstoolTitan_SprIds[];
extern s16 toadstoolTitan_AnimIds[];
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
void func_800E1468_minigame(omObjData *);
void toadstoolTitan_PlayMain(omObjData *);

// Model data of a model number.
static inline HmfModel *TitanHmf(s16 mdl) {
    return &HmfModelData[mdl];
}

// Create the Super Mushroom, the stars, the sparkles, the puffs and the brick pieces.
void toadstoolTitan_ObjectCreate(omObjData *obj) {
    s32 files[1] = { 0x37000C };
    TitanBoardWork *work;
    s16 i;
    f32 scale;

    obj->model[0] = -1;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    work = obj->data = HuMemAllocTag(sizeof(TitanBoardWork), 0x7918);
    memset(work, 0, sizeof(TitanBoardWork));
    work->unk3 = 1;
    MgObjBoxSet(obj, 0.0f, -475.0f, -425.0f, 475.0f, 425.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 6.0f);
    func_800E1468_minigame(obj);
    work->unk4 = 0;
    for (i = 0; i < 1; i++) {
        toadstoolTitan_AnimIds[i] = espFileLoad(files[i]);
        toadstoolTitan_SprIds[i] = InitEspriteSlot(toadstoolTitan_AnimIds[i], 0, 0);
        espDispOff(toadstoolTitan_SprIds[i]);
    }
    // 0x370002 is the Super Mushroom
    obj->model[1] = ModelRead3(0x370002, 0x4BD);
    Hu3DModelScaleSet(obj->model[1], 0.6666667f, 0.6666667f, 0.6666667f);
    Hu3DModelRotSet(obj->model[1], -23.0f, 0.0f, 0.0f);
    // 0x370003 is a star: five circle the player, a sixth is the flash
    obj->model[3] = ModelRead3(0x370003, 0x404AD);
    Hu3DModelColorChangeInit(obj->model[3]);
    for (i = 1; i < 5; i++) {
        obj->model[i + 3] = Hu3DModelLink(obj->model[3]);
    }
    obj->model[2] = ModelRead3(0x370003, 0x404AD);
    Hu3DModelColorChangeInit(obj->model[2]);
    for (i = 0; i < 3; i++) {
        obj->model[i + 26] = ModelRead3(0x1001F, 0x8BD);
        Hu3DModelScaleSet(obj->model[i + 26], 2.5f, 2.5f, 2.5f);
        Hu3DModelObjAllAttrChange(obj->model[i + 26], 0x70000000, 0x70000000);
        TitanHmf(obj->model[i + 26])->unk44 = 1.55f;
    }
    // brick pieces and their shadows
    for (i = 0; i < 14; i++) {
        s32 tbl[6] = { 4, 5, 6, 7, 8, 9 };

        scale = 0.5f;
        {
            if (i < 6) {
                obj->model[i + 29] = ModelRead3(tbl[i % 6] | 0x370000, 0x4BD);
            } else {
                obj->model[i + 29] = Hu3DModelLink(obj->model[i % 6 + 29]);
            }
            Hu3DModelObjAllAttrChange(obj->model[i + 29], 0x70000000, 0x70000000);
            if (i == 0) {
                obj->model[43] = ModelRead3(9, 0xBD);
            } else {
                obj->model[i + 43] = Hu3DModelLink(obj->model[43]);
            }
            Hu3DModelScaleSet(obj->model[i + 29], scale, scale, scale);
            scale = 0.875f;
            Hu3DModelScaleSet(obj->model[i + 43], scale, scale, scale);
        }
    }
    // two smoke puffs per block: 0x37000A when it comes or goes, 0x37000B when smashed
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            obj->model[8] = ModelRead3(0x37000A, 0x8BD);
        } else {
            obj->model[i + 8] = Hu3DModelLink(obj->model[8]);
        }
        Hu3DModelPosSet(obj->model[i + 8], toadstoolTitan_BlockObj[i]->trans.x, toadstoolTitan_BlockObj[i]->trans.y + 25.0f, toadstoolTitan_BlockObj[i]->trans.z + 125.0f);
        Hu3DModelRotSet(obj->model[i + 8], -23.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 8], 2.5f, 2.5f, 2.5f);
        obj->model[i + 17] = ModelRead3(0x37000B, 0x8BD);
        Hu3DModelPosSet(obj->model[i + 17], toadstoolTitan_BlockObj[i]->trans.x, toadstoolTitan_BlockObj[i]->trans.y - 100.0f, toadstoolTitan_BlockObj[i]->trans.z);
        Hu3DModelRotSet(obj->model[i + 17], -23.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 17], 0.75f, 0.75f, 0.75f);
    }
    obj->model[57] = ModelRead3(0x37000A, 0x8BD);
    Hu3DModelScaleSet(obj->model[57], 2.0f, 2.0f, 2.0f);
    obj->func = toadstoolTitan_PlayMain;
}

typedef struct TitanPlWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ char unk40[0x10];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52[4];
    /* 0x56 */ u8 headBox; // the block hit from below, 1 to 9; 0 none
    /* 0x57 */ char unk57[2];
    /* 0x59 */ s8 unk59;
    /* 0x5A */ char unk5A[0x6A];
    /* 0xC4 */ s8 unkC4;
    /* 0xC5 */ s8 unkC5;
} TitanPlWork;
typedef struct TitanBytes8 {
    u8 v[8];
} TitanBytes8;
extern u8 D_800D6A90_main;
extern s16 D_800D418E_main;
extern s16 D_800CDBC8_main;
extern f32 toadstoolTitan_ViewLeft;
extern f32 toadstoolTitan_ViewTop;
extern f32 toadstoolTitan_ViewRight;
extern f32 toadstoolTitan_ViewBottom;
extern u8 toadstoolTitan_DebrisActiveF[];
extern u8 toadstoolTitan_BlockSmashTime[];
extern u8 toadstoolTitan_BlockPuffTime;
extern s16 toadstoolTitan_StarTime;
extern s16 toadstoolTitan_StarFadeTime;
extern f32 toadstoolTitan_StarRadius;
extern f32 toadstoolTitan_StarAngle;
extern f32 toadstoolTitan_StarFlashScale;
extern f32 toadstoolTitan_StarFlashAlpha;
extern u16 toadstoolTitan_SparkleCycle;
extern s16 toadstoolTitan_SparkleTimes[];
extern f32 toadstoolTitan_DebrisX[];
extern f32 toadstoolTitan_DebrisY[];
extern f32 toadstoolTitan_DebrisZ[];
extern f32 toadstoolTitan_DebrisVelX[];
extern f32 toadstoolTitan_DebrisVelY[];
extern f32 toadstoolTitan_DebrisVelZ[];
extern f32 toadstoolTitan_ItemVelY;
extern f32 toadstoolTitan_ItemVelX;
extern f32 toadstoolTitan_ItemZ;
extern f32 toadstoolTitan_ItemVelZ;
extern f32 toadstoolTitan_ItemX;
extern s8 toadstoolTitan_GiantMusicF;
extern u8 toadstoolTitan_HitBlock;
extern u8 toadstoolTitan_KnockSide[];
extern f32 toadstoolTitan_ItemY;
extern f32 toadstoolTitan_ShakeAngle;
void Hu3DCam3DToViewport(s32, Vec *, f32 *);
void Hu3DMtxCopy(f32 (*)[4], f32 (*)[4]);
void MgPlayerSquashUpdate(omObjData *);
void MgPlayerHitFlagSet(omObjData *, u8, s32);
void toadstoolTitan_BackDraw(s16 x0, s16 y0, s16 x1, s16 y1);
void toadstoolTitan_MotionTimeSet(s16 model, s16 time);
// Per-frame update of the camera shake, the blocks, the mushroom and the effects.
void toadstoolTitan_PlayMain(omObjData *obj) {
    TitanPlWork *work;
    omObjData *pl;
    f32 zoom;
    f32 k;
    f32 growScale;
    f32 shrinkScale;
    f32 kd;
    f32 kt;
    f32 fade;
    f32 starAngle;
    f32 shakeDir;
    f32 blockCount;
    f32 bestDist;
    f32 cx;
    f32 cy;
    f32 cz;
    s32 i;
    s32 j;
    s32 n;
    s32 debrisCount;
    s32 tries;
    u8 v;
    s32 hitNo;
    s32 deg;
    s16 cyc;
    s16 sparkle;

    i = 0;
    if (toadstoolTitan_State == 4 && toadstoolTitan_StateTime - 30 < 20) {
        f32 scr[4];
        f32 ctr[2];
        Vec a;
        Vec b;
        Vec t;

        {
            omObjData *o = toadstoolTitan_PlayerObj[toadstoolTitan_Winner];

            b.x = o->trans.x;
            b.y = o->trans.y + 75.0f;
            b.z = o->trans.z;
            a = b;
            t.x = o->trans.x + 25.0f;
            t.y = o->trans.y + 75.0f;
            t.z = o->trans.z;
            b = t;
        }
        ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        Hu3DCam3DToViewport(0, &a, &scr[0]);
        Hu3DCam3DToViewport(0, &b, &scr[2]);
        {
            f32 w = (scr[2] - scr[0]) * 12.0f;

            scr[2] = w + scr[0];
            scr[0] = scr[0] - w;
        }
        scr[1] -= (scr[2] - scr[0]) * 0.75 * 0.5;
        scr[3] += (scr[2] - scr[0]) * 0.75 * 0.5;
        {
            f32 p = 1.0f - (toadstoolTitan_StateTime - 30) / 20.0f;
            f32 sparkle;

            p = 1.0f - p * p * p * p;
            sparkle = 1.0f - p;
            scr[0] = p * scr[0] + sparkle * 0.0f;
            scr[1] = p * scr[1] + sparkle * 0.0f;
            scr[2] = p * scr[2] + sparkle * 320.0f;
            scr[3] = p * scr[3] + sparkle * 240.0f;
        }
        zoom = 320.0f / (scr[2] - scr[0]);
        if (scr[0] < 0.0f) {
            scr[2] -= scr[0];
            scr[0] -= scr[0];
        }
        if (scr[1] < 0.0f) {
            scr[3] -= scr[1];
            scr[1] -= scr[1];
        }
        if (scr[2] > 320.0f) {
            f32 w = scr[2] - 320.0f;

            scr[0] -= w;
            scr[2] -= w;
        }
        if (scr[3] > 240.0f) {
            f32 w = scr[3] - 240.0f;

            scr[1] -= w;
            scr[3] -= w;
        }
        ctr[0] = (scr[0] + scr[2]) * 0.5;
        ctr[1] = (scr[1] + scr[3]) * 0.5;
        toadstoolTitan_ViewLeft = (s32)((0.0f - ctr[0]) / (scr[0] - ctr[0]) * (0.0f - ctr[0]) + ctr[0]);
        toadstoolTitan_ViewTop = (s32)((0.0f - ctr[1]) / (scr[1] - ctr[1]) * (0.0f - ctr[1]) + ctr[1]);
        toadstoolTitan_ViewRight = (s32)((320.0f - ctr[0]) / (scr[2] - ctr[0]) * (320.0f - ctr[0]) + ctr[0]);
        toadstoolTitan_ViewBottom = (s32)((240.0f - ctr[1]) / (scr[3] - ctr[1]) * (240.0f - ctr[1]) + ctr[1]);
        {
            f32 w0;
            f32 w1;
            f32 w2;
            f32 w3;

            w0 = 0.0f;
            if (scr[0] != 0.0f) {
                w0 = 0.0f - (scr[0] - 0.0f) * zoom;
            }
            toadstoolTitan_ViewLeft = w0;
            w1 = 0.0f;
            if (scr[1] != 0.0f) {
                w1 = 0.0f - (scr[1] - 0.0f) * zoom;
            }
            toadstoolTitan_ViewTop = w1;
            w2 = 320.0f;
            if (scr[2] != 320.0f) {
                w2 = 320.0f - (scr[2] - 320.0f) * zoom;
            }
            toadstoolTitan_ViewRight = w2;
            w3 = 240.0f;
            if (scr[3] != 240.0f) {
                w3 = 240.0f - (scr[3] - 240.0f) * zoom;
            }
            toadstoolTitan_ViewBottom = w3;
        }
        ViewportSet(0, (s32)(zoom * 640.0f), (s32)(zoom * 480.0f), 511.0f,
                    (s32)((toadstoolTitan_ViewLeft + toadstoolTitan_ViewRight) / 2.0 * 4.0),
                    (s32)((toadstoolTitan_ViewTop + toadstoolTitan_ViewBottom) / 2.0 * 4.0), 511.0f);
    } else if (toadstoolTitan_ShakeTime != 0 && toadstoolTitan_ShakeTime < 13) {
        if ((u16)omPauseChk() + D_800D6A90_main == 0) {
            shakeDir = toadstoolTitan_ShakeAngle + (rand8() / 255.0) * 30.0 - 15.0;
        } else {
            shakeDir = toadstoolTitan_ShakeAngle;
        }
        toadstoolTitan_ViewLeft = (s16)(sindf(shakeDir) * 0.5 * ((toadstoolTitan_ShakeTime % 2) == 0 ? toadstoolTitan_ShakeTime : -toadstoolTitan_ShakeTime));
        toadstoolTitan_ViewRight = toadstoolTitan_ViewLeft + 320.0f;
        toadstoolTitan_ViewTop = (s16)(cosdf(shakeDir) * 0.5 * ((toadstoolTitan_ShakeTime % 2) == 0 ? toadstoolTitan_ShakeTime : -toadstoolTitan_ShakeTime));
        toadstoolTitan_ViewBottom = toadstoolTitan_ViewTop + 240.0f;
        v = toadstoolTitan_ShakeTime;
        toadstoolTitan_ShakeTime = ((u16)omPauseChk() + D_800D6A90_main == 0) ? v - 1 : v;
        ViewportSet(0, 640.0f, 480.0f, 511.0f,
                    (s32)((toadstoolTitan_ViewLeft + toadstoolTitan_ViewRight) / 2.0 * 4.0),
                    (s32)((toadstoolTitan_ViewTop + toadstoolTitan_ViewBottom) / 2.0 * 4.0), 511.0f);
    } else if (toadstoolTitan_ShakeTime == 13) {
        toadstoolTitan_ShakeTime -= ((u16)omPauseChk() + D_800D6A90_main == 0) ? 1 : 0;
    }
    toadstoolTitan_BackDraw(toadstoolTitan_ViewLeft, toadstoolTitan_ViewTop, toadstoolTitan_ViewRight, toadstoolTitan_ViewBottom);
    if ((u16)omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    toadstoolTitan_ItemTime++;
    switch (toadstoolTitan_ItemState) {
        case 0:
            if (toadstoolTitan_ItemTime >= 47) {
                toadstoolTitan_ItemState = 7;
                toadstoolTitan_ItemTime = 0;
                for (n = 0; n < 4; n++) {
                    s16 chr = toadstoolTitan_Player[n]->chr;

                    toadstoolTitan_PlayerObj[n]->model[6] = ModelRead3(5, 0x88D);
                    toadstoolTitan_PlayerObj[n]->model[7] = ModelRead3(8, 0x88D);
                    toadstoolTitan_PlayerObj[n]->model[8] = ModelRead3(7, 0x88D);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 1, HuCharDataIdGet(chr, 1), 1, 0);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 2, HuCharDataIdGet(chr, 2), 1, 0);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 0x11, HuCharDataIdGet(chr, 0xE), 1, 0xF);
                    MgPlayerMotionRegister(toadstoolTitan_PlayerObj[n], 0x1E, HuCharDataIdGet(chr, 0x20), 2, 0);
                    MgPlayerMotionRegister(toadstoolTitan_PlayerObj[n], 0x1F, HuCharDataIdGet(chr, 0x21), 2, 0);
                    MgPlayerMotionRegister(toadstoolTitan_PlayerObj[n], 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 5, HuCharDataIdGet(chr, 3), 0, 0);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 8, HuCharDataIdGet(chr, 6), 1, 0x1B);
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[n], 0xC, HuCharDataIdGet(chr, 0x25), 1, 0x78);
                }
            }
            break;
        case 1:
        case 2:
            tries = 0;
            i = rand8() & 3;
            for (; tries < 4; tries++) {
                i++;
                i %= 4;
                work = toadstoolTitan_PlayerObj[i]->data;
                if (toadstoolTitan_ItemState == 1 && toadstoolTitan_ItemTime < 4) {
                    // in the first moments no mushroom comes out: it moves to another block
                    hitNo = work->headBox;
                    if (hitNo < 1 || hitNo > 9) {
                        continue;
                    }
                    if (toadstoolTitan_BlockState[(s8)hitNo - 1] == 2) {
                        s32 c1 = 0;
                        s16 v1 = rand8() % 9;

                        for (; c1 < 9; c1++) {
                            s32 k1 = (c1 + v1) % 9;

                            if (toadstoolTitan_BlockState[k1] == 1) {
                                toadstoolTitan_BlockState[(s8)work->headBox - 1] = 1;
                                toadstoolTitan_BlockState[k1] = 2;
                                break;
                            }
                        }
                    }
                }
                hitNo = work->headBox;
                if (hitNo >= 1 && hitNo <= 9 && toadstoolTitan_BlockState[(s8)hitNo - 1] != 3) {
                    n = (s8)hitNo - 1;
                    if (toadstoolTitan_BlockState[n] == 2) {
                        work->unk38 += 0.5;
                        HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk0E = HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk0C;
                        toadstoolTitan_HitBlock = n;
                        for (j = 0; j < 9; j++) {
                            toadstoolTitan_BlockState[j] = toadstoolTitan_BlockState[j] != 0;
                        }
                        toadstoolTitan_BlockState[n] = 3;
                        toadstoolTitan_ItemState = 2;
                        toadstoolTitan_ItemTime = 0;
                        toadstoolTitan_GiantPlayerNo = i;
                    } else if (toadstoolTitan_BlockState[n] != 3) {
                        toadstoolTitan_BlockState[n] = 0;
                        work->unkC5 = HuAudFXPlayPlayerChecked(0x3A5, work->unk59);
                        work->unkC4 = -1;
                        for (j = 0; j < 4; j++) {
                            MgPlayerHitFlagSet(toadstoolTitan_PlayerObj[j], n + 1, 1);
                        }
                        Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[0], 4, 4);
                        Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[1], 4, 4);
                        Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 17], 4, 0);
                        toadstoolTitan_MotionTimeSet(toadstoolTitan_StageObj->model[n + 17], 0);
                        toadstoolTitan_BlockSmashTime[n] = 1;
                        for (debrisCount = 0, j = 0; debrisCount < 4 && j < 14; j++) {
                            if (toadstoolTitan_DebrisActiveF[j] != 0) {
                                continue;
                            }
                            toadstoolTitan_DebrisActiveF[j] = 1;
                            toadstoolTitan_DebrisX[j] = (debrisCount & 1) ? 25.0f : -25.0f;
                            toadstoolTitan_DebrisY[j] = (debrisCount / 2) ? 25.0f : -25.0f;
                            toadstoolTitan_DebrisZ[j] = rand8() / 255.0 * 50.0 - 25.0;
                            toadstoolTitan_DebrisVelX[j] = rand8() / 255.0 * 15.0;
                            toadstoolTitan_DebrisVelY[j] = 30.0 - rand8() / 255.0 * 10.0;
                            toadstoolTitan_DebrisVelY[j] = HuSqrtf(toadstoolTitan_DebrisVelX[j] * toadstoolTitan_DebrisVelX[j] + toadstoolTitan_DebrisVelY[j] * toadstoolTitan_DebrisVelY[j]);
                            toadstoolTitan_DebrisVelZ[j] = rand8() / 255.0 * 20.0;
                            toadstoolTitan_DebrisVelX[j] = (toadstoolTitan_DebrisX[j] < 0.0f) ? -toadstoolTitan_DebrisVelX[j] : toadstoolTitan_DebrisVelX[j];
                            toadstoolTitan_DebrisVelZ[j] = (toadstoolTitan_DebrisZ[j] < 0.0f) ? -toadstoolTitan_DebrisVelZ[j] : toadstoolTitan_DebrisVelZ[j];
                            toadstoolTitan_DebrisX[j] += toadstoolTitan_BlockObj[n]->trans.x;
                            toadstoolTitan_DebrisY[j] += toadstoolTitan_BlockObj[n]->trans.y;
                            toadstoolTitan_DebrisZ[j] += toadstoolTitan_BlockObj[n]->trans.z;
                            Hu3DModelAttrChange(obj->model[j + 29], 4, 0);
                            Hu3DModelAttrChange(obj->model[j + 43], 4, 0);
                            debrisCount++;
                        }
                    }
                }
            }
            if (toadstoolTitan_ItemState == 1) {
                break;
            }
            if (toadstoolTitan_ItemTime >= 55) {
                toadstoolTitan_ItemState = 3;
                toadstoolTitan_ItemTime = 0;
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[1], 4, 4);
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[56], 4, 4);
                HuSndMusVolSet(D_800CDBC8_main, toadstoolTitan_BgmPos);
                break;
            }
            if (toadstoolTitan_ItemTime == 35) {
                blockCount = 0.0f;
                for (n = 0; n < 9; n++) {
                    if (toadstoolTitan_BlockState[n] != 0) {
                        blockCount += 1.0f;
                        Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 8], 4, 0);
                        toadstoolTitan_MotionTimeSet(toadstoolTitan_StageObj->model[n + 8], 0);
                    }
                }
                toadstoolTitan_BlockPuffTime = 1;
                if (blockCount > 0.0f) {
                    HuAudFXPlay(0x3A9);
                }
            } else if (toadstoolTitan_ItemTime == 42) {
                for (n = 0; n < 9; n++) {
                    toadstoolTitan_BlockState[n] = 0;
                    for (j = 0; j < 4; j++) {
                        MgPlayerHitFlagSet(toadstoolTitan_PlayerObj[j], n + 1, 1);
                    }
                }
            } else if (toadstoolTitan_ItemTime == 45) {
                for (n = 0; n < 9; n++) {
                    Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[0], 4, 4);
                    Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[1], 4, 4);
                }
            }
            if (toadstoolTitan_ItemTime < 7) {
                f32 y = 2.0f * (f32)((toadstoolTitan_ItemTime + 1) / 7.0) - 1.0f;

                y = -(y * y - 1.0f);
                toadstoolTitan_BlockObj[toadstoolTitan_HitBlock]->trans.y = y * 25.0f + 375.0f;
                HmfModelData[toadstoolTitan_BlockObj[toadstoolTitan_HitBlock]->model[0]].pos.y = y * 25.0f + 375.0f;
            } else if (toadstoolTitan_ItemTime - 12 < 33) {
                if (toadstoolTitan_ItemTime < 35) {
                    k = (toadstoolTitan_ItemTime - 12) / 23.0;
                } else {
                    k = 1.0f;
                }
                Hu3DModelAttrChange(obj->model[1], 4, 0);
                Hu3DModelPosSet(obj->model[1], toadstoolTitan_BlockObj[toadstoolTitan_HitBlock]->trans.x, k * 75.0f + toadstoolTitan_BlockObj[toadstoolTitan_HitBlock]->trans.y + 12.5, toadstoolTitan_BlockObj[toadstoolTitan_HitBlock]->trans.z - 25.0f);
                if (toadstoolTitan_ItemTime == 12) {
                    HuAudFXPlay(0x3A8);
                    {
                        s32 jj;

                        for (jj = 0; jj < 4; jj++) {
                            TitanPlWork *w2 = toadstoolTitan_PlayerObj[i]->data;

                            w2->unkC4 = -1;
                            w2->unkC5 = -1;
                        }
                    }
                }
            } else if (toadstoolTitan_ItemTime >= 45) {
                bestDist = 32767.0f;
                j = -1;
                if (toadstoolTitan_ItemTime == 45) {
                    deg = rand8() / 256.0 * 360.0;
                    toadstoolTitan_ItemX = HmfModelData[obj->model[1]].pos.x;
                    toadstoolTitan_ItemY = HmfModelData[obj->model[1]].pos.y;
                    toadstoolTitan_ItemZ = HmfModelData[obj->model[1]].pos.z;
                    toadstoolTitan_ItemVelX = cosdf(deg) * 7.0f;
                    toadstoolTitan_ItemVelZ = -sindf(deg) * 7.0f;
                    toadstoolTitan_ItemVelY = 0.0f;
                }
                toadstoolTitan_ItemX += toadstoolTitan_ItemVelX;
                toadstoolTitan_ItemY += toadstoolTitan_ItemVelY;
                toadstoolTitan_ItemZ += toadstoolTitan_ItemVelZ;
                toadstoolTitan_ItemVelY -= 3.0f;
                if (toadstoolTitan_ItemY < 50.0f) {
                    toadstoolTitan_ItemY = 50.0f;
                    toadstoolTitan_ItemVelY = 0.0f;
                }
                if (toadstoolTitan_ItemX < -450.0f) {
                    toadstoolTitan_ItemX = -toadstoolTitan_ItemX - 900.0f;
                    toadstoolTitan_ItemVelX = -toadstoolTitan_ItemVelX;
                }
                if (toadstoolTitan_ItemX > 450.0f) {
                    toadstoolTitan_ItemX = -toadstoolTitan_ItemX + 900.0f;
                    toadstoolTitan_ItemVelX = -toadstoolTitan_ItemVelX;
                }
                if (toadstoolTitan_ItemZ < -400.0f) {
                    toadstoolTitan_ItemZ = -toadstoolTitan_ItemZ - 800.0f;
                    toadstoolTitan_ItemVelZ = -toadstoolTitan_ItemVelZ;
                }
                if (toadstoolTitan_ItemZ > 400.0f) {
                    toadstoolTitan_ItemZ = -toadstoolTitan_ItemZ + 800.0f;
                    toadstoolTitan_ItemVelZ = -toadstoolTitan_ItemVelZ;
                }
                Hu3DModelPosSet(obj->model[1], toadstoolTitan_ItemX, toadstoolTitan_ItemY, toadstoolTitan_ItemZ);
                Hu3DModelPosSet(obj->model[56], toadstoolTitan_ItemX, 0.0f, toadstoolTitan_ItemZ);
                Hu3DModelAttrChange(obj->model[56], 4, 0);
                for (n = 0; n < 4; n++) {
                    f32 ex;
                    f32 ey;
                    f32 ez;

                    ex = toadstoolTitan_PlayerObj[n]->trans.x - toadstoolTitan_ItemX;
                    ey = (toadstoolTitan_PlayerObj[n]->trans.y + 75.0f - toadstoolTitan_ItemY) / 1.75;
                    ez = toadstoolTitan_PlayerObj[n]->trans.z - toadstoolTitan_ItemZ;
                    {
                        f32 dist = HuSqrtf(ex * ex + ey * ey + ez * ez);

                        if (dist <= 100.0f && dist < bestDist) {
                            j = n;
                            bestDist = dist;
                        }
                    }
                }
                if (j != -1) {
                    toadstoolTitan_GiantPlayerNo = j;
                    toadstoolTitan_ItemTime = 54;
                } else {
                    toadstoolTitan_ItemTime = 46;
                }
                if ((u16)toadstoolTitan_State - 5 < 2u) {
                    toadstoolTitan_ItemState = 9;
                    toadstoolTitan_ItemTime = 0;
                    Hu3DModelAttrChange(obj->model[1], 4, 4);
                    Hu3DModelAttrChange(obj->model[56], 4, 4);
                    Hu3DModelAttrChange(obj->model[57], 4, 0);
                    Hu3DModelPosSet(obj->model[57], toadstoolTitan_ItemX, toadstoolTitan_ItemY, toadstoolTitan_ItemZ);
                    toadstoolTitan_MotionTimeSet(obj->model[57], 6);
                }
            }
            break;
        case 3:
            if ((u16)toadstoolTitan_State - 5 < 2u && toadstoolTitan_ItemTime >= 2 && toadstoolTitan_StarFadeTime == 0) {
                toadstoolTitan_ItemState = 9;
                toadstoolTitan_ItemTime = 0;
                MgPlayerMotionSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 0);
                toadstoolTitan_StarFadeTime = 1;
            }
            if (toadstoolTitan_ItemTime == 1) {
                toadstoolTitan_StarTime = 1;
                if (toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                    HuAudSeqVolFadeOut(0x5A);
                    toadstoolTitan_Music.unk00 = 0;
                }
                HuAudFXPlay(0x3AB);
                omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 1.0f, 1.0f, 1.0f);
                if ((u16)toadstoolTitan_State - 5 >= 2u) {
                    MgPlayerMotionSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 0xC);
                }
                Hu3DModelTaskModeSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->model[0], 0x800);
                for (n = 0; n < 5; n++) {
                    Hu3DModelTaskModeSet(toadstoolTitan_StageObj->model[n + 3], 0x800);
                }
            } else if (toadstoolTitan_ItemTime == 46) {
                MgPlayerMotionSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 0);
            } else if (toadstoolTitan_ItemTime >= 55) {
                toadstoolTitan_ItemState = 4;
                toadstoolTitan_ItemTime = 0;
                for (n = 0; n < 5; n++) {
                    Hu3DModelTaskModeSet(toadstoolTitan_StageObj->model[n + 3], 0x400);
                }
            }
            break;
        case 4:
            if (toadstoolTitan_ItemTime == 3) {
                TitanPlWork *w4 = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;

                w4->unkC5 = HuAudFXPlayPlayerChecked(0x3A7, w4->unk59);
                w4->unkC4 = -1;
                omVibrate(toadstoolTitan_Player[toadstoolTitan_GiantPlayerNo]->player, 10, 0, 10);
            }
            Hu3DModelScaleSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->model[1], toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.x, toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.y, toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.z);
            if (toadstoolTitan_ItemTime < 24) {
                TitanBytes8 tbl = { { 0, 0, 1, 0, 1, 1, 0, 1 } };

                growScale = tbl.v[toadstoolTitan_ItemTime & 7];
                growScale = (toadstoolTitan_ItemTime < 12) ? growScale * 0.5 + 1.0 : 2.0 - growScale * 0.5;
                omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], growScale, growScale, growScale);
            } else {
                omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 2.0f, 2.0f, 2.0f);
            }
            if (toadstoolTitan_ItemTime >= 35) {
                TitanPlWork *w3 = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;

                if (toadstoolTitan_State == 2) {
                    w3->unk50 |= 0x400;
                }
                toadstoolTitan_ItemState = 5;
                toadstoolTitan_ItemTime = (toadstoolTitan_State != 2) ? 150 : 0;
                Hu3DModelTaskModeSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->model[0], 0x400);
                if (toadstoolTitan_State == 2 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                    HuSndMusPause(D_800CDBC8_main);
                    HuAudSubSeqPlay(0x45);
                    toadstoolTitan_GiantMusicF = 1;
                }
            }
            break;
        case 5:
            omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 2.0f, 2.0f, 2.0f);
            if (toadstoolTitan_ItemTime >= 150) {
                ((TitanPlWork *)toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data)->unk50 &= ~0x400;
                toadstoolTitan_ItemState = 6;
                toadstoolTitan_ItemTime = 0;
                if (toadstoolTitan_State == 2 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0) {
                    HuAudSubSeqVolFadeOut(0x28);
                    toadstoolTitan_GiantMusicF = 0;
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (toadstoolTitan_PlayerStateTbl[i] != 0) {
                        continue;
                    }
                    if (toadstoolTitan_GiantPlayerNo == i) {
                        continue;
                    }
                    if (toadstoolTitan_State != 2) {
                        continue;
                    }
                    {
                        f32 dx;
                        f32 dy;
                        f32 dz;

                        pl = toadstoolTitan_PlayerObj[i];
                        dx = pl->trans.x - toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x;
                        dx = dx * dx;
                        dy = pl->trans.y - toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.y;
                        dy = dy * 0.5;
                        dy = dy * dy;
                        dz = pl->trans.z - toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z;
                        dz = dz * dz;
                        if (dx + dy + dz < 22500.0f && pl->trans.y < 270.0f) {
                            TitanPlWork *w5 = pl->data;

                            w5->unk50 |= 0x400;
                            w5->unkC5 = HuAudFXPlayPlayerChecked(0x3A6, w5->unk59);
                            w5->unkC4 = -1;
                            omVibrate(toadstoolTitan_Player[i]->player, 20, 0, 20);
                            toadstoolTitan_PlayerStateTbl[i] = 1;
                            toadstoolTitan_KnockSide[i] = (toadstoolTitan_PlayerObj[i]->trans.x < toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x) ? 0 : 1;
                            {
                                u8 v5 = toadstoolTitan_HumanCount;

                                toadstoolTitan_HumanCount = (toadstoolTitan_Player[i]->difficulty == -1) ? v5 - 1 : v5;
                            }
                            for (n = 0, j = 0; n < 4; n++) {
                                j += toadstoolTitan_PlayerStateTbl[n] != 0;
                            }
                            if (j == 3) {
                                toadstoolTitan_Winner = toadstoolTitan_GiantPlayerNo;
                                toadstoolTitan_ItemTime = 120;
                            }
                        }
                    }
                }
                i = 0;
            }
            break;
        case 6:
            if (toadstoolTitan_ItemTime < 24) {
                TitanBytes8 tbl2 = { { 0, 1, 0, 1, 0, 1, 0, 1 } };

                shrinkScale = tbl2.v[toadstoolTitan_ItemTime & 7];
                shrinkScale = (toadstoolTitan_ItemTime < 6) ? shrinkScale * 0.5 + 1.5 : 1.5 - shrinkScale * 0.5;
                omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], shrinkScale, shrinkScale, shrinkScale);
                if (toadstoolTitan_ItemTime == 1) {
                    TitanPlWork *w6 = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;

                    w6->unkC5 = HuAudFXPlayPlayerChecked(0x3A4, w6->unk59);
                    w6->unkC4 = -1;
                }
            } else {
                omSetSca(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 1.0f, 1.0f, 1.0f);
            }
            Hu3DModelScaleSet(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->model[1], toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.x, toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.y, toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->scale.z);
            if (toadstoolTitan_ItemTime == 13) {
                if (toadstoolTitan_State == 2) {
                    toadstoolTitan_ItemState = 7;
                    toadstoolTitan_ItemTime = 0;
                } else {
                    toadstoolTitan_ItemState = 9;
                    toadstoolTitan_ItemTime = 0;
                    MgPlayerMotionRegisterData(toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo], 0xD,
                                           HuCharDataIdGet(toadstoolTitan_Player[toadstoolTitan_GiantPlayerNo]->chr, toadstoolTitan_Player[i]->winMotion), 1, 0x78);
                }
            }
            break;
        case 7:
            if (toadstoolTitan_ItemTime == 1) {
                for (n = 0; n < 9; n++) {
                    Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 8], 4, 0);
                    toadstoolTitan_MotionTimeSet(toadstoolTitan_StageObj->model[n + 8], 0);
                }
                toadstoolTitan_BlockPuffTime = 1;
                HuAudFXPlay(0x3A9);
                if (toadstoolTitan_State == 2 && toadstoolTitan_ExitF == 0 && D_800D530C_main == 0 && toadstoolTitan_Music.unk00 == 0) {
                    HuSndMusStop(D_800D037E_main);
                    HuSndMusResume(D_800CDBC8_main, 0);
                    HuAudSeqVolFadeIn(0x23);
                    toadstoolTitan_Music.unk00 = 1;
                }
            }
            if (toadstoolTitan_ItemTime == 10) {
                toadstoolTitan_ItemState = 1;
                toadstoolTitan_ItemTime = 0;
                for (n = 0; n < 9; n++) {
                    toadstoolTitan_BlockState[n] = 1;
                    Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[0], 4, 0);
                    Hu3DModelAttrChange(toadstoolTitan_BlockObj[n]->model[1], 4, 0);
                    for (j = 0; j < 4; j++) {
                        MgPlayerHitFlagSet(toadstoolTitan_PlayerObj[j], n + 1, 2);
                    }
                }
                n = rand8() % 9;
                j = rand8() % 9;
                while (n == j) {
                    j = rand8() % 9;
                }
                toadstoolTitan_BlockState[j] = 2;
                toadstoolTitan_BlockState[n] = 2;
            }
            break;
        case 9:
            if (toadstoolTitan_State >= 3 && toadstoolTitan_Winner < 4 && toadstoolTitan_ItemTime >= 7) {
                TitanPlWork *w9 = toadstoolTitan_PlayerObj[toadstoolTitan_Winner]->data;

                w9->unk3C = (w9->unk3C < -10.0f)  ? w9->unk3C + 9.0f - w9->unk3C * 0.1
                            : (w9->unk3C > 10.0f) ? w9->unk3C - 9.0f - w9->unk3C * 0.1
                                                  : 0.0f;
            }
            break;
    }
    for (i = 0; i < 4; i++) {
        work = toadstoolTitan_PlayerObj[i]->data;
        work->headBox = 0;
        if (toadstoolTitan_PlayerStateTbl[i] != 0 && toadstoolTitan_PlayerStateTbl[i] < 60) {
            MgPlayerMotionSet(toadstoolTitan_PlayerObj[i], 0x12);
            HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk40 = 0.0f;
            HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk44 = 0.0f;
            MgPlayerMotionUpdate(toadstoolTitan_PlayerObj[i]);
            HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk0E = HmfModelData[toadstoolTitan_PlayerObj[i]->model[0]].unk0C;
            MgPlayerSquashUpdate(toadstoolTitan_PlayerObj[i]);
            toadstoolTitan_PlayerObj[i]->trans.x += sindf(toadstoolTitan_PlayerObj[i]->rot.z) * -50.0f;
            toadstoolTitan_PlayerObj[i]->trans.y += cosdf(toadstoolTitan_PlayerObj[i]->rot.z) * 50.0f;
            toadstoolTitan_PlayerObj[i]->rot.y += 33.0f;
            toadstoolTitan_PlayerObj[i]->rot.z += 33.0f;
            toadstoolTitan_PlayerObj[i]->rot.x = 0.0f;
            toadstoolTitan_PlayerObj[i]->trans.x += toadstoolTitan_KnockSide[i] ? 30.0f : -30.0f;
            toadstoolTitan_PlayerObj[i]->trans.y += (toadstoolTitan_PlayerStateTbl[i] < 14) ? (1.0 - toadstoolTitan_PlayerStateTbl[i] / 13.0) * 65.0 + 15.0 : 15.0;
            toadstoolTitan_PlayerObj[i]->trans.x -= sindf(toadstoolTitan_PlayerObj[i]->rot.z) * -50.0f;
            toadstoolTitan_PlayerObj[i]->trans.y -= cosdf(toadstoolTitan_PlayerObj[i]->rot.z) * 50.0f;
            toadstoolTitan_PlayerStateTbl[i]++;
            if (toadstoolTitan_PlayerStateTbl[i] == 15) {
                work->unkC5 = CharFXPlayPlayer(0x286, work->unk59);
                work->unkC4 = -1;
            }
        }
    }
    for (n = 0; n < 9; n++) {
        if (toadstoolTitan_BlockSmashTime[n] != 0) {
            if (toadstoolTitan_BlockSmashTime[n] >= 61) {
                toadstoolTitan_BlockSmashTime[n] = 0;
                Hu3DModelAttrChange(obj->model[n + 17], 4, 4);
            } else {
                toadstoolTitan_BlockSmashTime[n]++;
            }
        }
    }
    if (toadstoolTitan_BlockPuffTime != 0) {
        if (toadstoolTitan_BlockPuffTime >= 19) {
            toadstoolTitan_BlockPuffTime = 0;
            for (n = 0; n < 9; n++) {
                Hu3DModelAttrChange(obj->model[n + 8], 4, 4);
            }
        } else {
            toadstoolTitan_BlockPuffTime++;
        }
    }
    for (n = 0; n < 14; n++) {
        if (toadstoolTitan_DebrisActiveF[n] != 0) {
            if (toadstoolTitan_DebrisActiveF[n] >= 13) {
                toadstoolTitan_DebrisActiveF[n] = 0;
                Hu3DModelAttrChange(obj->model[n + 29], 4, 4);
                Hu3DModelAttrChange(obj->model[n + 43], 4, 4);
            } else {
                toadstoolTitan_DebrisActiveF[n]++;
                toadstoolTitan_DebrisVelY[n] -= 5.0f;
                toadstoolTitan_DebrisX[n] += toadstoolTitan_DebrisVelX[n];
                toadstoolTitan_DebrisY[n] += toadstoolTitan_DebrisVelY[n];
                toadstoolTitan_DebrisZ[n] += toadstoolTitan_DebrisVelZ[n];
                if (toadstoolTitan_DebrisY[n] < 0.0f) {
                    toadstoolTitan_DebrisY[n] = 0.0f;
                    toadstoolTitan_DebrisVelY[n] = -toadstoolTitan_DebrisVelY[n] * 0.3;
                }
                Hu3DModelPosSet(obj->model[n + 29], toadstoolTitan_DebrisX[n], toadstoolTitan_DebrisY[n], toadstoolTitan_DebrisZ[n]);
                Hu3DModelPosSet(obj->model[n + 43], toadstoolTitan_DebrisX[n], 0.0f, toadstoolTitan_DebrisZ[n]);
            }
        }
    }
    if (toadstoolTitan_StarTime != 0 && toadstoolTitan_StarFadeTime == 0) {
        HuCamera *camera = gCameraList;
        HuCamMtxs *cam = &camera->mtxs[D_800D418E_main];
        f32 mtx[4][4];

        toadstoolTitan_StarRadius = toadstoolTitan_StarFlashScale = 0.0f;
        if (toadstoolTitan_StarTime == 1) {
            Hu3DModelTPLvlSet(obj->model[3], 0xFF);
            for (n = 0; n < 5; n++) {
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 3], 4, 0);
            }
        } else if (toadstoolTitan_StarTime == 55) {
            for (n = 0; n < 5; n++) {
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 3], 4, 4);
            }
        }
        if (toadstoolTitan_StarTime >= 1 && toadstoolTitan_StarTime <= 54) {
            if (toadstoolTitan_StarTime < 15) {
                kd = 1.0 - toadstoolTitan_StarTime / 15.0;
                kt = 1.0f - kd * kd * kd;
                toadstoolTitan_StarRadius = kt * 100.0f;
            } else {
                toadstoolTitan_StarRadius = 90.0f;
            }
            if (toadstoolTitan_StarTime < 45) {
                toadstoolTitan_StarRadius += toadstoolTitan_StarTime / 45.0 * 125.0;
            }
            if (toadstoolTitan_StarTime >= 45 && toadstoolTitan_StarTime <= 55) {
                kd = 1.0 - (toadstoolTitan_StarTime - 45) / 10.0;
                kt = 1.0 - (kd * kd * 0.75 + kd * 0.25);
                toadstoolTitan_StarRadius = 215.0f - kt * 180.0f;
            }
            if (toadstoolTitan_StarTime < 55) {
                kt = toadstoolTitan_StarTime / 45.0;
                toadstoolTitan_StarAngle += kt * 7.0f + 8.0f;
            }
            if (toadstoolTitan_StarTime >= 45 && toadstoolTitan_StarTime <= 54) {
                kd = 1.0 - (toadstoolTitan_StarTime - 45) / 10.0;
                kt = 1.0 - (kd * kd * 0.75 + kd * 0.25);
                toadstoolTitan_StarAngle += kt * 12.0f;
            }
        }
        if (toadstoolTitan_StarTime == 55) {
            for (n = 0; n < 5; n++) {
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[2], 4, 0);
            }
        } else if (toadstoolTitan_StarTime == 85) {
            for (n = 0; n < 5; n++) {
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[2], 4, 4);
            }
        }
        if (toadstoolTitan_StarTime >= 55 && toadstoolTitan_StarTime <= 84) {
            kd = 1.0 - (toadstoolTitan_StarTime - 55) / 30.0;
            kt = kd * kd * 0.75 + kd * 0.25;
            toadstoolTitan_StarFlashScale = 2.0 * (1.0f - kt) + 1.0;
            if (toadstoolTitan_StarTime >= 75) {
                toadstoolTitan_StarAngle += 5.0f;
            } else {
                toadstoolTitan_StarAngle += (1.0 - (toadstoolTitan_StarTime - 55) / 30.0) * 15.0;
            }
            toadstoolTitan_StarFlashAlpha = 1.0 - (toadstoolTitan_StarTime - 55) / 30.0;
        }
        if (toadstoolTitan_StarRadius > 0.0f) {
            for (n = 0; n < 5; n++) {
                f32 w;
                f32 iw;

                if (toadstoolTitan_StarTime >= 45) {
                    w = (toadstoolTitan_StarTime - 45) / 10.0;
                } else {
                    w = 0.0f;
                }
                iw = 1.0f - w;
                cx = w * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x + iw * HmfModelData[obj->model[1]].pos.x;
                cy = (toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.y + 175.0f) * w + iw * HmfModelData[obj->model[1]].pos.y;
                cz = (toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z + 85.0f) * w + iw * HmfModelData[obj->model[1]].pos.z;
                guMtxL2F(mtx, &cam->lookAtMtx);
                starAngle = n * 72;
                Hu3DMtxTransApply((Mtx *)mtx, cosdf(starAngle + toadstoolTitan_StarAngle) * toadstoolTitan_StarRadius + cx,
                                   sindf(starAngle + toadstoolTitan_StarAngle) * toadstoolTitan_StarRadius + cy, cz);
                mtx[0][0] = 0.45f;
                mtx[0][1] = 0.0f;
                mtx[0][2] = 0.0f;
                mtx[1][0] = 0.0f;
                mtx[1][1] = 0.45f;
                mtx[1][2] = 0.0f;
                mtx[2][0] = 0.0f;
                mtx[2][1] = 0.0f;
                mtx[2][2] = 0.45f;
                Hu3DMtxCopy(HmfModelData[toadstoolTitan_StageObj->model[n + 3]].mtx, mtx);
            }
        }
        if (toadstoolTitan_StarFlashScale > 0.0f) {
            cx = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x;
            cy = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.y + 175.0f;
            cz = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z + 85.0f;
            guMtxL2F(mtx, &cam->lookAtMtx);
            Hu3DMtxTransApply((Mtx *)mtx, cx, cy, cz);
            mtx[0][0] = -sindf(toadstoolTitan_StarAngle) * toadstoolTitan_StarFlashScale;
            mtx[0][1] = cosdf(toadstoolTitan_StarAngle) * toadstoolTitan_StarFlashScale;
            mtx[0][2] = 0.0f;
            mtx[1][0] = cosdf(toadstoolTitan_StarAngle) * toadstoolTitan_StarFlashScale;
            mtx[1][1] = sindf(toadstoolTitan_StarAngle) * toadstoolTitan_StarFlashScale;
            mtx[1][2] = 0.0f;
            mtx[2][0] = 0.0f;
            mtx[2][1] = 0.0f;
            mtx[2][2] = toadstoolTitan_StarFlashScale;
            Hu3DMtxCopy(HmfModelData[toadstoolTitan_StageObj->model[2]].mtx, mtx);
            Hu3DModelTPLvlSet(obj->model[2], (u32)(toadstoolTitan_StarFlashAlpha * 255.0f));
        }
        if (++toadstoolTitan_StarTime == 90) {
            toadstoolTitan_StarTime = 0;
        }
    } else if (toadstoolTitan_StarFadeTime != 0) {
        fade = 1.0 - toadstoolTitan_StarFadeTime / 20.0;
        Hu3DModelTPLvlSet(obj->model[3], (s32)(fade * fade * 255.0f));
        if (++toadstoolTitan_StarFadeTime == 20) {
            toadstoolTitan_StarFadeTime = 0;
            toadstoolTitan_StarTime = 0;
            for (n = 0; n < 5; n++) {
                Hu3DModelAttrChange(toadstoolTitan_StageObj->model[n + 3], 4, 4);
            }
        }
    }
    if (toadstoolTitan_ItemState == 5) {
        toadstoolTitan_SparkleCycle = cyc = (s16)(toadstoolTitan_SparkleCycle + 1) % 51;
        if ((s16)(cyc % 17) == 0) {
            sparkle = cyc / 17;
            toadstoolTitan_SparkleTimes[sparkle] = 0;
            toadstoolTitan_MotionTimeSet(obj->model[sparkle + 26], 0);
            Hu3DModelAttrChange(obj->model[sparkle + 26], 4, 0);
            Hu3DModelPosSet(obj->model[sparkle + 26], toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x * 0.9, 300.0f, toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z - 15.0f);
        }
    } else {
        toadstoolTitan_SparkleCycle = 0;
    }
    for (n = 0; n < 3; n++) {
        toadstoolTitan_SparkleTimes[n] += (toadstoolTitan_SparkleTimes[n] < 55) ? 1 : 0;
        if (toadstoolTitan_SparkleTimes[n] >= 55) {
            toadstoolTitan_SparkleTimes[n] = 55;
            Hu3DModelAttrChange(obj->model[n + 26], 4, 4);
        }
    }
}

typedef struct TitanSprGrp {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} TitanSprGrp;
extern TitanSprGrp *D_800CD1DC_main;
extern Gfx *gMainGfxPos;
extern Gfx toadstoolTitan_BackDl[];

// Draw the background.
void toadstoolTitan_BackDraw(s16 x0, s16 y0, s16 x1, s16 y1) {
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *img;
    f32 sx;
    f32 sy;
    f32 ox;
    f32 oy;
    f32 x;
    f32 y;
    f32 x2;
    f32 y2;
    s32 dsdx;
    s32 dtdy;
    s32 xl;
    s32 yl;
    s32 xh;
    s32 yh;
    s32 i;
    s32 j;

    sx = (x1 - x0) / 320.0;
    ox = x0;
    dsdx = 1.0 / sx * 1024.0;
    sy = (y1 - y0) / 240.0;
    oy = y0;
    dtdy = 1.0 / sy * 1024.0;
    gSPDisplayList(gMainGfxPos++, toadstoolTitan_BackDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    spr = HuSprGet(D_800CD1DC_main[toadstoolTitan_SprIds[0]].unk04, 0);
    img = &spr->unk_84->unk00[spr->unk_90];
    gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
    for (j = 0; j < 6; j++) {
        y = j * 40;
        y2 = y + 40.0f + ((j == 5) ? -0.75 : 1.0);
        for (i = 0; i < 8; i++) {
            x = i * 40;
            x2 = x + 40.0f + ((i < 7) ? 1.0f : 0.0f);
            xl = (sx * x + ox) * 4.0f;
            yl = (sy * y + oy) * 4.0f;
            xh = (sx * x2 + ox) * 4.0f;
            yh = (sy * y2 + oy) * 4.0f;
            if (xl > 1280 || yl > 960) {
                continue;
            }
            if (xh < 0 || yh < 0) {
                continue;
            }
            gDPLoadTextureTile(gMainGfxPos++, img->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 320, 240, (s32)x, (s32)y, (s32)x2, (s32)y2, 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(gMainGfxPos++, xl, yl, xh, yh, G_TX_RENDERTILE, x * 32.0f, y * 32.0f, dsdx, dtdy);
        }
    }
}

// Set a model's motion time.
void toadstoolTitan_MotionTimeSet(s16 model, s16 time) {
    Hu3DMotionTimeSet((s32)model, (f32)time);
}

// Per-frame camera update.
void toadstoolTitan_CameraMain(omObjData *obj) {
    Vec up;

    if (toadstoolTitan_CameraInitF == 0) {
        toadstoolTitan_CameraInitF = 1;
        toadstoolTitan_CameraCenter.x = 0.0f;
        toadstoolTitan_CameraCenter.y = 868.0f;
        toadstoolTitan_CameraCenter.z = 1561.0f;
        toadstoolTitan_CameraRot.x = 0.0f;
        toadstoolTitan_CameraRot.y = -100.0f;
        toadstoolTitan_CameraRot.z = -485.0f;
        toadstoolTitan_CameraZoom = 32.5f;
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    D_800CE17C_main[0] = toadstoolTitan_CameraCenter.x;
    D_800CE17C_main[1] = toadstoolTitan_CameraCenter.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = gCameraList->fov[0];
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPerspective(0, toadstoolTitan_CameraZoom, 800.0f, 2750.0f);
    Hu3DCamSetPositionOrientation(0, &toadstoolTitan_CameraCenter, &toadstoolTitan_CameraRot, &up);
    Hu3DCamUpdateMtx(0);
}

typedef struct TitanMotTbl {
    s32 v[2][8];
} TitanMotTbl;

typedef struct TitanSetupWork {
    /* 0x00 */ char unk00[0x59];
    /* 0x59 */ s8 player;
} TitanSetupWork;

extern const TitanChrTbl toadstoolTitan_ChrMotionTbl;
extern const TitanMotTbl toadstoolTitan_ChrMotionFiles;
void MgPhysicsInit(void);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void HmfAnimHide(void *);

// Load a player's character and place it.
void toadstoolTitan_PlayerCreate(omObjData *obj, s32 file0, s32 file3, u16 no, f32 x, f32 y, f32 z) {
    TitanChrTbl faceDirs = toadstoolTitan_ChrMotionTbl;
    TitanChrTbl chrTbl = toadstoolTitan_ChrTbl;
    TitanMotTbl faceFiles = toadstoolTitan_ChrMotionFiles;
    TitanPlayerEntry *entry;
    u16 chr;
    s32 k1;
    s32 k2;

    k1 = 0x4A9;
    k2 = 0x99;
    chr = toadstoolTitan_Player[no]->chr;
    MgPhysicsInit();
    MgPlayerCreate(obj, file0, file3, (u16)toadstoolTitan_Player[no]->player, k1, k2);
    omSetTra(obj, x, y, z);
    Hu3DModelPosSet(obj->model[1], x, 0.0f, z);
    ((TitanSetupWork *)obj->data)->player = toadstoolTitan_Player[no]->player;
    entry = toadstoolTitan_Player[no];
    entry->winMotion = (rand8() & 1) ? 0x2F : 0x30;
    toadstoolTitan_Player[no]->winMotion |= faceDirs.v[chr] << 16;
    toadstoolTitan_Player[no]->face = HuCharTexAnimLoad(obj->model[0], 1, chrTbl.v[chr], (faceDirs.v[chr] << 16) | faceFiles.v[0][chr]);
    toadstoolTitan_Player[no]->winFace = ((s16(*)(s32))HuSprAnimDataLoad)((faceDirs.v[chr] << 16) | faceFiles.v[1][chr]);
    HmfAnimHide(HmfModelData[obj->model[0]].hmf);
    Hu3DModelDynamicFree(obj->model[0]);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegister(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
}

extern s32 D_800A178C_main[][6];
/* toadstoolTitan_StartPos is declared above toadstoolTitan_Setup */
void toadstoolTitan_PlayerCreate(omObjData *obj, s32 file0, s32 file3, u16 no, f32 x, f32 y, f32 z);
void toadstoolTitan_PlayerMain(omObjData *);

// Create player 0.
void toadstoolTitan_Player0Init(omObjData *obj) {
    s32 file0;
    s32 file3;

    file3 = D_800A178C_main[toadstoolTitan_Player[0]->chr][3];
    file0 = D_800A178C_main[toadstoolTitan_Player[0]->chr][0];
    toadstoolTitan_PlayerCreate(obj, file0, file3, 0, (toadstoolTitan_StartPos[0] >> 1) ? -400.0f : 400.0f, 800.0f, (toadstoolTitan_StartPos[0] & 1) ? -350.0f : 350.0f);
    obj->func = toadstoolTitan_PlayerMain;
}

extern s8 *toadstoolTitan_ChrPtr;
extern u8 toadstoolTitan_StartSide;

// Create player 1.
void toadstoolTitan_Player1Init(omObjData *obj) {
    s32 file0;
    s32 file3;

    // ChrPtr is the pointer to the second player entry, StartSide the second start position
    file3 = D_800A178C_main[*toadstoolTitan_ChrPtr][3];
    file0 = D_800A178C_main[*toadstoolTitan_ChrPtr][0];
    toadstoolTitan_PlayerCreate(obj, file0, file3, 1, (toadstoolTitan_StartSide >> 1) ? -400.0f : 400.0f, 800.0f, (toadstoolTitan_StartSide & 1) ? -350.0f : 350.0f);
    obj->func = toadstoolTitan_PlayerMain;
}

// Create player 2.
void toadstoolTitan_Player2Init(omObjData *obj) {
    s32 file0;
    s32 file3;

    file3 = D_800A178C_main[*(&toadstoolTitan_ChrPtr)[1]][3];
    file0 = D_800A178C_main[*(&toadstoolTitan_ChrPtr)[1]][0];
    toadstoolTitan_PlayerCreate(obj, file0, file3, 2, ((&toadstoolTitan_StartSide)[1] >> 1) ? -400.0f : 400.0f, 800.0f, ((&toadstoolTitan_StartSide)[1] & 1) ? -350.0f : 350.0f);
    obj->func = toadstoolTitan_PlayerMain;
}

// Create player 3.
void toadstoolTitan_Player3Init(omObjData *obj) {
    s32 file0;
    s32 file3;

    file3 = D_800A178C_main[*(&toadstoolTitan_ChrPtr)[2]][3];
    file0 = D_800A178C_main[*(&toadstoolTitan_ChrPtr)[2]][0];
    toadstoolTitan_PlayerCreate(obj, file0, file3, 3, ((&toadstoolTitan_StartSide)[2] >> 1) ? -400.0f : 400.0f, 800.0f, ((&toadstoolTitan_StartSide)[2] & 1) ? -350.0f : 350.0f);
    obj->func = toadstoolTitan_PlayerMain;
}

const TitanChrTbl toadstoolTitan_ChrMotionTbl = { { 2, 3, 7, 4, 5, 6, 8, 9 } };

const TitanMotTbl toadstoolTitan_ChrMotionFiles = { { { 164, 164, 164, 164, 164, 164, 164, 27 }, { 165, 165, 165, 165, 165, 165, 165, 28 } } };

typedef struct TitanCtlWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[0xC];
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52;
    /* 0x53 */ s8 floorBox; // stage box stood on, -1 none (in the air)
    /* 0x54 */ s8 unk54;
    /* 0x55 */ char unk55[4];
    /* 0x59 */ s8 unk59;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ char unk60[0x5E];
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ char unkC0[5];
    /* 0xC5 */ s8 unkC5;
} TitanCtlWork;

typedef struct TitanAiTbl {
    s16 v[22][4];
} TitanAiTbl;

const TitanAiTbl toadstoolTitan_ComParamTbl = {
    {
        { 0, 0, 0, 0 },
        { 300, 300, 200, 150 },
        { 11, 9, 6, 3 },
        { 6, 6, 6, 6 },
        { 11, 9, 5, 2 },
        { 4, 4, 3, 1 },
        { -30, -40, -40, -200 },
        { 15, 20, 20, 100 },
        { 45, 35, 25, 25 },
        { 1, 1, 1, 15 },
        { 36, 46, 56, 66 },
        { 1, 1, 1, 1 },
        { 20, 20, 15, 15 },
        { 35, 25, 12, 8 },
        { 0, 0, 6, 6 },
        { 1, 8, 4, 5 },
        { 0, 24, 16, 32 },
        { 1, 8, 24, 1 },
        { 14, 9, 6, 0 },
        { 6, 8, 5, 7 },
        { 0, 0, 0, 0 },
        { 1, 1, 1, 1 },
    },
};
extern u8 toadstoolTitan_GiantChargeF;
extern u8 toadstoolTitan_ComState[];
extern s16 toadstoolTitan_ComTarget[];
extern s16 toadstoolTitan_ComWait[];
extern f32 toadstoolTitan_ComAimOfsX[];
extern f32 toadstoolTitan_ComAimOfsZ[];
extern f32 toadstoolTitan_GiantChargeAngle;
extern s16 toadstoolTitan_MotionTime[];
extern f32 D_800EB75C_minigame;
extern s16 D_800D1244_main[];
extern s16 D_800D056A_main[];
extern s16 D_800D1382_main[];
extern s8 D_800D20A1_main[];
extern s8 D_800CBB6E_main[];
extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[4];

#define TITAN_DEC(a) a[idx] -= (a[idx] > 0) ? 1 : 0;

#define TITAN_ABS(x) (((x) > 0.0f) ? (x) : -(x))
#define TITAN_TBL(row) (tbl.v[row][pl->difficulty])
#define TITAN_RAND(row) (TITAN_TBL(row) + (u8)rand8() % TITAN_TBL((row) + 1))
#define TITAN_LEN(dx, dz, def) ((((dx) != 0.0f) | ((dz) != 0.0f)) ? HuSqrtf((dx) * (dx) + (dz) * (dz)) : (def))

// One player, controlled by the pad or the computer.
void toadstoolTitan_PlayerMain(omObjData *obj) {
    s8 status[4];
    TitanAiTbl tbl;
    TitanCtlWork *work;
    TitanPlayerEntry *pl;
    s16 idx;
    s32 i;
    s32 best;
    f32 bestDist;
    f32 dz;
    f32 dx;
    f32 len;
    s16 saveHeld;
    u16 savePressed;
    s16 saveD1244;
    s8 saveStickX;
    s8 saveStickY;
    s16 saveD056A;
    s16 saveD1382;

    work = obj->data;
    idx = toadstoolTitan_PlayerGroup[work->unk59];
    pl = toadstoolTitan_Player[idx];
    // status is filled but never read
    if (idx == 0) {
        for (i = 0; i < 4; i++) {
            status[i] = (toadstoolTitan_PlayerObj[i]->trans.y <= 0.0f) ? 1 : (toadstoolTitan_PlayerStateTbl[i] != 0) * 2;
        }
    }
    saveHeld = D_800CDA7C_main[pl->pad];
    savePressed = D_800D5558_main[pl->pad];
    saveD1244 = D_800D1244_main[pl->pad];
    saveStickX = D_800CBB6E_main[pl->pad];
    saveStickY = D_800D20A1_main[pl->pad];
    saveD056A = D_800D056A_main[pl->pad];
    saveD1382 = D_800D1382_main[pl->pad];
    if (pl->difficulty != -1) {
        tbl = toadstoolTitan_ComParamTbl;
        D_800CDA7C_main[pl->pad] = 0;
        D_800D5558_main[pl->pad] = 0;
        D_800D1244_main[pl->pad] = 0;
        D_800CBB6E_main[pl->pad] = 0;
        D_800D20A1_main[pl->pad] = 0;
        D_800D056A_main[pl->pad] = 0;
        D_800D1382_main[pl->pad] = 0;
        if (toadstoolTitan_PlayerStateTbl[idx] != 0) {
            toadstoolTitan_ComState[idx] = 13;
        }
        if (toadstoolTitan_ItemState == 2) {
            if (toadstoolTitan_ItemTime >= ((toadstoolTitan_GiantPlayerNo == idx) ? 10U : 30U)) {
                if (toadstoolTitan_ComState[idx] >= 1 && toadstoolTitan_ComState[idx] <= 3) {
                    toadstoolTitan_ComState[idx] = 10;
                    toadstoolTitan_ComTarget[idx] = 0;
                }
            }
        }
        if (toadstoolTitan_ItemState == 3 && ((toadstoolTitan_ComState[idx] >= 1 && toadstoolTitan_ComState[idx] <= 3) || (toadstoolTitan_ComState[idx] >= 10 && toadstoolTitan_ComState[idx] <= 12))) {
            toadstoolTitan_ComState[idx] = (toadstoolTitan_GiantPlayerNo == idx) ? 4 : 7;
            toadstoolTitan_ComTarget[idx] = 0;
        }
        if (toadstoolTitan_ItemState == 7 && ((toadstoolTitan_ComState[idx] >= 4 && toadstoolTitan_ComState[idx] <= 6) || (toadstoolTitan_ComState[idx] >= 7 && toadstoolTitan_ComState[idx] <= 9))) {
            toadstoolTitan_ComState[idx] = 1;
            toadstoolTitan_ComTarget[idx] = TITAN_RAND(12);
            toadstoolTitan_ComWait[idx] = 0;
        }
        switch (toadstoolTitan_ComState[idx]) {
            case 0:
                toadstoolTitan_ComState[idx] = 1;
                toadstoolTitan_ComTarget[idx] = 5;
            case 1:
                TITAN_DEC(toadstoolTitan_ComTarget);
                if (toadstoolTitan_ComTarget[idx] > 0) {
                    break;
                }
                i = 0;
                bestDist = 16777216.0f;
                best = -1;
                for (; i < 9; i++) {
                    if (toadstoolTitan_BlockState[i] != 0) {
                        dx = obj->trans.x - toadstoolTitan_BlockObj[i]->trans.x;
                        dz = obj->trans.z - toadstoolTitan_BlockObj[i]->trans.z;
                        len = dx * dx + dz * dz + (u8)rand8() / 255.0 * TITAN_TBL(1) * TITAN_TBL(1);
                        if (len < bestDist) {
                            bestDist = len;
                            best = i;
                        }
                    }
                }
                if (best == -1) {
                    goto retry;
                }
                toadstoolTitan_ComState[idx] = 2;
                toadstoolTitan_ComTarget[idx] = best;
                toadstoolTitan_ComWait[idx] = 0;
                break;
            case 2:
            case 3:
                dx = toadstoolTitan_BlockObj[toadstoolTitan_ComTarget[idx]]->trans.x - obj->trans.x;
                dz = toadstoolTitan_BlockObj[toadstoolTitan_ComTarget[idx]]->trans.z - obj->trans.z;
                len = TITAN_LEN(dx, dz, 16777216.0f);
                D_800CBB6E_main[pl->pad] = dx / len * ((len > 33.0f) ? 1.0 : len / 33.0) * TITAN_TBL(10);
                D_800D20A1_main[pl->pad] = -(dz / len * ((len > 33.0f) ?: len / 33.0) * TITAN_TBL(10));
                if (obj->trans.y > 375.0f && work->unk38 == 1000.0f) {
                    D_800CBB6E_main[pl->pad] = 0;
                    D_800D20A1_main[pl->pad] = 66;
                }
                if (toadstoolTitan_ComState[idx] == 3 && toadstoolTitan_ComWait[idx] == 0 && obj->trans.y <= 0.0f) {
                    toadstoolTitan_ComState[idx] = 2;
                    toadstoolTitan_ComWait[idx] = 0;
                } else if (toadstoolTitan_ComState[idx] == 2 && toadstoolTitan_ComWait[idx] == 0 && obj->trans.y <= 0.0f && (len < 50.0f || work->unk54 != -1)) {
                    switch ((len < 50.0f) ? 1 : (u8)((u8)rand8() % 5) >> 1) {
                        case 0:
                            break;
                        case 1:
                            toadstoolTitan_ComState[idx] = 3;
                            D_800D5558_main[pl->pad] |= 0x8000U;
                            toadstoolTitan_ComWait[idx] = TITAN_RAND(4);
                            break;
                        case 2:
                            toadstoolTitan_ComState[idx] = 1;
                            toadstoolTitan_ComTarget[idx] = TITAN_RAND(2);
                            break;
                    }
                }
                if (toadstoolTitan_ComState[idx] == 3) {
                    D_800CDA7C_main[pl->pad] |= 0x8000U;
                }
                TITAN_DEC(toadstoolTitan_ComWait);
                if (toadstoolTitan_BlockState[toadstoolTitan_ComTarget[idx]] == 0) {
                    toadstoolTitan_ComState[idx] = 1;
                    toadstoolTitan_ComTarget[idx] = TITAN_RAND(2);
                }
                break;
            case 4:
                TITAN_DEC(toadstoolTitan_ComTarget);
                {
                    TitanCtlWork *w = toadstoolTitan_PlayerObj[idx]->data;
                    if (toadstoolTitan_ComTarget[idx] > 0) {
                        break;
                    }
                    if (w->unk5C == 0x8000) {
                        break;
                    }
                }
                i = 0;
                bestDist = 16777216.0f;
                best = -1;
                for (; i < 4; i++) {
                    if (i != idx && toadstoolTitan_PlayerStateTbl[i] == 0) {
                        dx = obj->trans.x - toadstoolTitan_PlayerObj[i]->trans.x;
                        dz = obj->trans.z - toadstoolTitan_PlayerObj[i]->trans.z;
                        len = dx * dx + dz * dz + TITAN_TBL(6) + (u8)rand8() % TITAN_TBL(7);
                        if (len < bestDist) {
                            bestDist = len;
                            best = i;
                        }
                    }
                }
                if (best == -1) {
                retry:
                    toadstoolTitan_ComTarget[idx] = 1;
                    break;
                }
                toadstoolTitan_ComState[idx] = 5;
                toadstoolTitan_ComTarget[idx] = best;
                if (TITAN_RAND(14) >= 8) {
                    dx = TITAN_ABS(toadstoolTitan_PlayerObj[best]->trans.x) - 350.0f;
                    dz = TITAN_ABS(toadstoolTitan_PlayerObj[best]->trans.z) - 350.0f;
                    if (dx * dx + dz * dz < 62500.0f) {
                        toadstoolTitan_ComTarget[idx] += 4;
                        toadstoolTitan_ComAimOfsX[idx] = toadstoolTitan_ComAimOfsZ[idx] = 0.0f;
                        if (TITAN_ABS(toadstoolTitan_PlayerObj[best]->trans.x - obj->trans.x) < TITAN_ABS(toadstoolTitan_PlayerObj[best]->trans.z - obj->trans.z)) {
                            toadstoolTitan_ComAimOfsX[idx] = (u8)rand8() / 255.0 * 200.0 * ((toadstoolTitan_PlayerObj[best]->trans.x < 0.0f) ? 1 : -1);
                        } else {
                            toadstoolTitan_ComAimOfsZ[idx] = (u8)rand8() / 255.0 * 200.0 * ((toadstoolTitan_PlayerObj[best]->trans.z < 0.0f) ? 1 : -1);
                        }
                    }
                }
                break;
            case 5:
            case 6:
                dx = toadstoolTitan_PlayerObj[(s16)(toadstoolTitan_ComTarget[idx] % 4)]->trans.x - obj->trans.x + ((toadstoolTitan_ComTarget[idx] >= 4) ? toadstoolTitan_ComAimOfsX[idx] : 0.0f);
                dz = toadstoolTitan_PlayerObj[(s16)(toadstoolTitan_ComTarget[idx] % 4)]->trans.z - obj->trans.z + ((toadstoolTitan_ComTarget[idx] >= 4) ? toadstoolTitan_ComAimOfsZ[idx] : 0.0f);
                len = TITAN_LEN(dx, dz, 16777216.0f);
                D_800CBB6E_main[pl->pad] = dx / len * ((len > 33.0f) ? 66.0f : 2.0f * len);
                D_800D20A1_main[pl->pad] = -(dz / len * ((len > 33.0f) ? 66.0f : 2.0f * len));
                if (toadstoolTitan_ComState[idx] == 5 && toadstoolTitan_ComWait[idx] <= 0 && toadstoolTitan_GiantChargeF != 0) {
                    toadstoolTitan_ComState[idx] = 6;
                    toadstoolTitan_ComWait[idx] = 0;
                }
                TITAN_DEC(toadstoolTitan_ComWait);
                if (toadstoolTitan_ComState[idx] == 6 && toadstoolTitan_GiantChargeF == 0) {
                    toadstoolTitan_ComState[idx] = 4;
                    toadstoolTitan_ComTarget[idx] = TITAN_RAND(8);
                }
                break;
            case 7:
                TITAN_DEC(toadstoolTitan_ComTarget);
                if (toadstoolTitan_ComTarget[idx] <= 0) {
                    toadstoolTitan_ComState[idx] = 8;
                    toadstoolTitan_ComTarget[idx] = -1;
                    toadstoolTitan_ComWait[idx] = 0;
                }
                break;
            case 8:
            case 9:
                if (toadstoolTitan_ComTarget[idx] == -1) {
                    f32 bestScore;
                    f32 nx;
                    f32 nz;

                    bestScore = 100.0f;
                    dx = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x - obj->trans.x;
                    dz = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z - obj->trans.z;
                    len = ((dx != 0.0f) | (dz != 0.0f)) ? 1.0f / HuSqrtf(dx * dx + dz * dz) : 0.000001f;
                    nx = dx * len;
                    nz = dz * len;
                    for (i = 0, best = 0; i < 4; i++) {
                        f32 cx;
                        f32 cz;
                        f32 score;
                        f32 near;
                        f32 ux;
                        f32 uz;

                        cx = (i < 2) ? -400.0f : 400.0f;
                        dx = cx - obj->trans.x;
                        cz = ((i + 1) % 4 < 2) ? -350.0f : 350.0f;
                        dz = cz - obj->trans.z;
                        len = TITAN_LEN(dx, dz, 16777216.0f);
                        ux = dx / len;
                        uz = dz / len;
                        score = nx * ux + nz * uz + 1.0f;
                        if (len != 16777216.0f) {
                            if (len > 500.0f) {
                                near = 0.0f;
                            } else {
                                near = 1.0 - len / 500.0;
                            }
                        } else {
                            near = 10.0f;
                        }
                        score = score * score + near * near * 4.0f;
                        if (toadstoolTitan_ComState[idx] == 9) {
                            TitanCtlWork *ow = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;
                            f32 s;
                            f32 c;
                            f32 sx;
                            f32 sz;
                            f32 hz;
                            f32 hx;
                            f32 ex;
                            f32 ez;

                            s = sindf(ow->unk3C);
                            c = cosdf(ow->unk3C);
                            dx = TITAN_ABS(s);
                            sx = (s < 0.0f) ? -1.0f : 1.0f;
                            dz = TITAN_ABS(c);
                            sz = (c < 0.0f) ? -1.0f : 1.0f;
                            hz = 1000.0f;
                            if (dz < dx) {
                                hz = (401.0f - sx * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x) / dx * dz + sz * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z;
                            }
                            if (hz > 351.0f) {
                                hx = (351.0f - sz * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z) / dz * dx + sx * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x;
                                if (hx > 401.0f) {
                                    hz = (401.0f - sx * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x) / dx * dz + sz * toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z;
                                    hx = 401.0f;
                                } else {
                                    hz = 351.0f;
                                }
                            } else {
                                hx = 401.0f;
                            }
                            hx = hx * sx - cx;
                            hz = hz * sz - cz;
                            len = ((hx != 0.0f) | (hz != 0.0f)) ? HuSqrtf(hx * hx + hz * hz) : 0.0f;
                            score = score + ((len > 600.0f) ? 0.0 : (1.0 - len / 600.0) * 8.0);
                        }
                        if ((toadstoolTitan_ComState[idx] == 8 || toadstoolTitan_ComState[idx] == 9) & (score < bestScore)) {
                            best = i;
                            bestScore = score;
                        }
                        if (bestScore != 100.0f) {
                            toadstoolTitan_ComTarget[idx] = best;
                        }
                    }
                }
                dx = ((toadstoolTitan_ComTarget[idx] < 2) ? -400.0f : 400.0f) - obj->trans.x;
                dz = (((toadstoolTitan_ComTarget[idx] + 1) % 4 < 2) ? -350.0f : 350.0f) - obj->trans.z;
                len = TITAN_LEN(dx, dz, 16777216.0f);
                D_800CBB6E_main[pl->pad] = dx / len * ((len > 70.0f) ? 70.0f : (len > 35.0f) ? len
                                                                                             : 0.0f);
                D_800D20A1_main[pl->pad] = -(dz / len * ((len > 70.0f) ? 70.0f : (len > 35.0f) ? len
                                                                                               : 0.0f));
                if (toadstoolTitan_GiantChargeF != 0) {
                    TITAN_DEC(toadstoolTitan_ComWait);
                    if (toadstoolTitan_ComWait[idx] <= 0) {
                        toadstoolTitan_ComState[idx] = 9;
                        toadstoolTitan_ComTarget[idx] = -1;
                        {
                            s16 *p = &toadstoolTitan_ComWait[idx];
                            s32 b = TITAN_TBL(19);
                            s32 r = (u8)rand8();
                            s32 a = TITAN_TBL(18);

                            *p = (toadstoolTitan_HumanCount == 0) ? (a += 5) + r % (b + 12) : a + r % b;
                        }
                    }
                } else {
                    TITAN_DEC(toadstoolTitan_ComWait);
                    if (toadstoolTitan_ComWait[idx] <= 0) {
                        toadstoolTitan_ComState[idx] = 8;
                        toadstoolTitan_ComTarget[idx] = -1;
                        toadstoolTitan_ComWait[idx] = TITAN_RAND(18);
                    }
                }
                if (work->unk38 != 1000.0f) {
                    D_800CDA7C_main[pl->pad] |= 0x8000U;
                } else if (toadstoolTitan_HumanCount != 0 && TITAN_RAND(16) >= 32) {
                    TitanCtlWork *ow;
                    f32 x0;
                    f32 z0;
                    f32 x1;
                    f32 z1;
                    f32 vx0;
                    f32 vz0;
                    f32 vx1;
                    f32 vz1;
                    s32 n;

                    x0 = obj->trans.x;
                    z0 = obj->trans.z;
                    x1 = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.x;
                    z1 = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->trans.z;
                    ow = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;
                    n = 0;
                    vx0 = sindf(work->unk3C) * work->unk40;
                    vz0 = cosdf(work->unk3C) * work->unk40;
                    vx1 = sindf(ow->unk3C) * ow->unk40;
                    vz1 = cosdf(ow->unk3C) * ow->unk40;
                    for (; n < 6; n++) {
                        if ((x0 - x1) * (x0 - x1) + (z0 - z1) * (z0 - z1) < 22500.0f) {
                            D_800CDA7C_main[pl->pad] |= 0x8000U;
                            D_800D5558_main[pl->pad] |= 0x8000U;
                            D_800D1244_main[pl->pad] |= 0x8000U;
                            break;
                        }
                        x0 += vx0;
                        z0 += vz0;
                        x1 += vx1;
                        z1 += vz1;
                    }
                }
                break;
            case 10:
                TITAN_DEC(toadstoolTitan_ComTarget);
                if (toadstoolTitan_ComTarget[idx] <= 0) {
                    toadstoolTitan_ComState[idx] = 11;
                    toadstoolTitan_ComTarget[idx] = 0;
                    toadstoolTitan_ComWait[idx] = 0;
                }
                break;
            case 11:
            case 12:
                dx = HmfModelData[toadstoolTitan_StageObj->model[1]].pos.x - obj->trans.x;
                dz = HmfModelData[toadstoolTitan_StageObj->model[1]].pos.z - obj->trans.z;
                len = TITAN_LEN(dx, dz, 16777216.0f);
                D_800CBB6E_main[pl->pad] = dx / len * ((len > 33.0f) ? 1.0 : len / 33.0) * TITAN_TBL(10);
                D_800D20A1_main[pl->pad] = -(dz / len * ((len > 33.0f) ?: len / 33.0) * TITAN_TBL(10));
                if (toadstoolTitan_ComState[idx] == 12 && toadstoolTitan_ComWait[idx] == 0 && obj->trans.y <= 0.0f) {
                    toadstoolTitan_ComState[idx] = 11;
                    toadstoolTitan_ComWait[idx] = 0;
                } else if (toadstoolTitan_ComState[idx] == 11 && toadstoolTitan_ComWait[idx] == 0 && obj->trans.y <= 0.0f && (pl->difficulty > 0) & (len < 50.0f) && (u32)toadstoolTitan_ItemTime >= 42) {
                    s32 ok = 1;

                    if (!(len < 50.0f)) {
                        ok = (rand8() & 3) < 3;
                    }
                    if (ok == 1) {
                        toadstoolTitan_ComState[idx] = 12;
                        D_800D5558_main[pl->pad] |= 0x8000U;
                        toadstoolTitan_ComWait[idx] = TITAN_RAND(4);
                    }
                }
                if (toadstoolTitan_ComState[idx] == 12) {
                    D_800CDA7C_main[pl->pad] |= 0x8000U;
                }
                TITAN_DEC(toadstoolTitan_ComWait);
                break;
        }
        D_800D056A_main[pl->pad] = D_800CBB6E_main[pl->pad] * 2;
        D_800D1382_main[pl->pad] = D_800D20A1_main[pl->pad] * 2;
    }
    if (toadstoolTitan_ItemState == 3 && toadstoolTitan_GiantPlayerNo == idx) {
        D_800CDA7C_main[pl->pad] = 0;
        D_800D5558_main[pl->pad] = 0;
        D_800D1244_main[pl->pad] = 0;
        D_800CBB6E_main[pl->pad] = 0;
        D_800D20A1_main[pl->pad] = 0;
        D_800D056A_main[pl->pad] = 0;
        D_800D1382_main[pl->pad] = 0;
    } else if (toadstoolTitan_ItemState == 5 && toadstoolTitan_GiantPlayerNo == idx) {
        D_800CDA7C_main[pl->pad] = 0;
        D_800D5558_main[pl->pad] = 0;
        D_800D1244_main[pl->pad] = 0;
    }
    if (toadstoolTitan_ItemState == 5 && toadstoolTitan_GiantPlayerNo == idx) {
        D_800EB73C_minigame = 30.0f;
        D_800EB75C_minigame = 1.6666666f;
        {
            f32 walk = 18.0f;
            f32 slow;

            D_800EB760_minigame = 36.0f;
            D_800EB764_minigame = 27.0f;
            slow = 9.0f;
            D_800EB768_minigame = walk;
            D_800EB76C_minigame = slow;
        }
    }
    if (toadstoolTitan_ItemState == 5 && toadstoolTitan_GiantPlayerNo == idx) {
        if (toadstoolTitan_GiantChargeF == 0 && work->unk40 > 9.0f) {
            f32 ang;

            toadstoolTitan_GiantChargeF = 1;
            if (D_800CBB6E_main[pl->pad] * D_800CBB6E_main[pl->pad] + D_800D20A1_main[pl->pad] * D_800D20A1_main[pl->pad] >= 1601) {
                if (D_800CBB6E_main[pl->pad] == 0) {
                    ang = 0.0f;
                    if (D_800D20A1_main[pl->pad] >= 0) {
                        ang = 180.0f;
                    }
                } else {
                    ang = atan2df(D_800CBB6E_main[pl->pad], -D_800D20A1_main[pl->pad]);
                }
                work->unk3C = ang;
            }
            toadstoolTitan_GiantChargeAngle = work->unk3C;
        }
        if (toadstoolTitan_GiantChargeF != 0) {
            D_800CBB6E_main[pl->pad] = sindf(toadstoolTitan_GiantChargeAngle) * 63.0f + (s8)(D_800CBB6E_main[pl->pad] / 6);
            D_800D20A1_main[pl->pad] = cosdf(toadstoolTitan_GiantChargeAngle) * -63.0f + (s8)(D_800D20A1_main[pl->pad] / 6);
            D_800D056A_main[pl->pad] = D_800CBB6E_main[pl->pad] * 2;
            D_800D1382_main[pl->pad] = D_800D20A1_main[pl->pad] * 2;
        }
    } else if (toadstoolTitan_ItemState != 5) {
        toadstoolTitan_GiantChargeF = 0;
    }
    if ((toadstoolTitan_ItemState == 3 || toadstoolTitan_ItemState == 4 || toadstoolTitan_ItemState == 6) && idx != toadstoolTitan_GiantPlayerNo) {
        TitanCtlWork *ow = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;

        ow->unkBE = 1;
        ow->unk50 |= 0x200;
    }
    if (toadstoolTitan_State >= 3 && work->floorBox == -1) {
        D_800CBB6E_main[pl->pad] = (u8)rand8() % 40;
        D_800D20A1_main[pl->pad] = (u8)rand8() % 40;
        D_800D056A_main[pl->pad] = D_800CBB6E_main[pl->pad] * 2;
        D_800D1382_main[pl->pad] = D_800D20A1_main[pl->pad] * 2;
    }
    if (work->floorBox >= 5 && work->floorBox <= 6 && obj->trans.z > 330.0f) {
        obj->trans.z = 330.0f;
    }
    if (obj->trans.y >= 425.0f && obj->trans.z > 345.0f) {
        obj->trans.z = 345.0f;
    }
    if ((toadstoolTitan_State != 0 || !(toadstoolTitan_StateTime >= 46 && toadstoolTitan_StateTime <= 54)) && ((toadstoolTitan_ItemState != 4 && toadstoolTitan_ItemState != 6) || toadstoolTitan_GiantPlayerNo != idx) && toadstoolTitan_PlayerStateTbl[idx] == 0) {
        MgPlayerMain(obj);
        toadstoolTitan_MotionTime[idx] = -1;
    } else if (toadstoolTitan_MotionTime[idx] == -1 || toadstoolTitan_MotionTime[idx] > HmfModelData[obj->model[0]].unk40) {
        toadstoolTitan_MotionTime[idx] = HmfModelData[obj->model[0]].unk40;
    } else {
        Hu3DMotionTimeSet(obj->model[0], toadstoolTitan_MotionTime[idx]);
    }
    if (toadstoolTitan_State == 0 && (toadstoolTitan_StateTime < 10 || idx != 0)) {
        HuAudFXStop(work->unkC5);
    }
    if ((toadstoolTitan_ItemState == 3 || toadstoolTitan_ItemState == 4 || toadstoolTitan_ItemState == 6) && idx != toadstoolTitan_GiantPlayerNo) {
        TitanCtlWork *ow = toadstoolTitan_PlayerObj[toadstoolTitan_GiantPlayerNo]->data;

        ow->unkBE = 0;
        ow->unk50 &= ~0x200;
    }
    if (toadstoolTitan_State == 0 && toadstoolTitan_StateTime < 10) {
        work->unk38 = 0.0f;
    }
    if (toadstoolTitan_GiantPlayerNo == idx && toadstoolTitan_ItemState == 5) {
        omSetSca(obj, 2.0f, 2.0f, 2.0f);
        if (toadstoolTitan_GiantChargeF != 0 && ((work->unk3C > -145.0f && work->unk3C < -35.0f && obj->trans.x <= -400.0f) || (work->unk3C > 35.0f && work->unk3C < 145.0f && obj->trans.x >= 400.0f) || ((work->unk3C > 125.0f || work->unk3C < -125.0f) && obj->trans.z <= -350.0f) || (work->unk3C > -55.0f && work->unk3C < 55.0f && obj->trans.z >= 350.0f))) {
            obj->trans.x = (obj->trans.x <= -400.0f) ? -400.0f : (obj->trans.x >= 400.0f) ? 400.0f
                                                                                          : obj->trans.x;
            obj->trans.z = (obj->trans.z <= -350.0f) ? -350.0f : (obj->trans.z >= 350.0f) ? 350.0f
                                                                                          : obj->trans.z;
            work->unk40 = -D_800EB768_minigame;
            MgPlayerMotionSet(obj, 0x1E);
            omVibrate(work->unk59, 20, 0, 20);
            for (i = 0; i < 4; i++) {
                if (toadstoolTitan_PlayerStateTbl[i] == 0 && toadstoolTitan_Player[i]->player != work->unk59) {
                    omVibrate(toadstoolTitan_Player[i]->player, 10, 0, 10);
                }
            }
            toadstoolTitan_GiantChargeF = 0;
            toadstoolTitan_ShakeTime = 13;
            toadstoolTitan_ShakeAngle = work->unk3C;
            HuAudFXPlay(0x3AA);
        }
    }
    D_800EB73C_minigame = 15.0f;
    D_800EB75C_minigame = 3.3333333f;
    D_800EB760_minigame = 18.0f;
    D_800EB764_minigame = 13.5f;
    D_800EB768_minigame = 9.0f;
    D_800EB76C_minigame = 4.5f;
    D_800CDA7C_main[pl->pad] = saveHeld;
    D_800D5558_main[pl->pad] = savePressed;
    D_800D1244_main[pl->pad] = saveD1244;
    D_800CBB6E_main[pl->pad] = saveStickX;
    D_800D20A1_main[pl->pad] = saveStickY;
    D_800D056A_main[pl->pad] = saveD056A;
    D_800D1382_main[pl->pad] = saveD1382;
    if (toadstoolTitan_PlayerStateTbl[idx] >= 60) {
        Hu3DModelAttrChange(obj->model[0], 4, 4);
    }
    if (toadstoolTitan_PlayerStateTbl[idx] != 0) {
        Hu3DModelAttrChange(obj->model[1], 4, 4);
    } else {
        Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    }
}
