#include "common.h"
#include "overlays/minigame.h"
#include "awfulTower.h"

u8 HuSprAnimDataLoad(s32);

void omCameraViewAddMulti(s32);
s16 HuParticleBurstCreate(s32, s32);
void Hu3DGridHitListInit(void *, s32);
void MgStageObjSet(s32);
void awfulTower_Setup(omObjData *);
void awfulTower_TowerCreate(omObjData *);
void awfulTower_CoinCreate(omObjData *);
void awfulTower_SolidBoxCreate(omObjData *);
void awfulTower_ModelCreate(omObjData *);
void awfulTower_Player0Init(omObjData *);
void awfulTower_Player1Init(omObjData *);
void awfulTower_Player2Init(omObjData *);
void awfulTower_Player3Init(omObjData *);
extern omObjData *D_800EBE70_minigame[];
extern u8 D_800EBEB0_minigame[];
extern MgFlowData awfulTower_FlowData;
extern const s16 awfulTower_PreloadChars[];
extern s16 awfulTower_CoinEffectId[];
extern omObjData *awfulTower_TowerObj;
extern omObjData *awfulTower_FloorObj[4][3];
extern omObjData *awfulTower_CoinObj[];
extern omObjData *awfulTower_PlayerObj[];
extern omObjData *awfulTower_StageObj;

void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjBoxWallSet(omObjData *, f32, f32, f32, f32, f32, f32);
typedef struct AwfulTowerHostWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} AwfulTowerHostWork; // sizeof 0xB4

typedef struct {
    s32 v[4];
} AwfulTowerI4;

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x06 */ char unk06[0x1E];
} AwfulTowerSprGrp; // Size 0x24

extern AwfulTowerI4 awfulTower_ViewLeft;
extern AwfulTowerI4 awfulTower_ViewRight;
extern Gfx awfulTower_BackDl[];
extern f32 awfulTower_ViewY[];
extern s16 awfulTower_SprIds[];
extern u32 awfulTower_StateTime;
extern s16 awfulTower_State;
extern s8 awfulTower_Winner;
extern f32 D_800D54FC_main[][3];
extern AwfulTowerSprGrp *D_800CD1DC_main;
extern Gfx *gMainGfxPos;

#define gSPScisTextureRectangle_MP(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy)                                                                                                  \
    {                                                                                                                                                                            \
        Gfx *_g = (pkt);                                                                                                                                                         \
        _g->words.w0 = (_SHIFTL(G_TEXRECT, 24, 8) |                                                                                                                              \
                        _SHIFTL(MAX((s16)(xh), 0), 12, 12) |                                                                                                                     \
                        _SHIFTL(MAX((s16)(yh), 0), 0, 12));                                                                                                                      \
        _g->words.w1 = (_SHIFTL((tile), 24, 3) |                                                                                                                                 \
                        _SHIFTL(MAX((s16)(xl), 0), 12, 12) |                                                                                                                     \
                        _SHIFTL(MAX((s16)(yl), 0), 0, 12));                                                                                                                      \
        gImmp1(pkt, G_RDPHALF_1,                                                                                                                                                 \
               (_SHIFTL(((s) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | \
                _SHIFTL(((t) - (((s32)(yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); \
        gImmp1(pkt, G_RDPHALF_2, (_SHIFTL((s16)(dsdx), 16, 16) | _SHIFTL((s16)(dtdy), 0, 16)));                                                                                  \
    }

void awfulTower_BackDraw(void);

typedef struct AwtPlayerNo {
    /* 0x00 */ char unk00[0x59];
    /* 0x59 */ s8 player;
} AwtPlayerNo;

extern HmfModel *HmfModelData;
typedef struct HmfUnk98F {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 unk08;
} HmfUnk98F;

extern s32 D_800A178C_main[][6];
void awfulTower_PlayerMain(omObjData *);

typedef struct AwfulTowerSpr24 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char unk04[0x20];
} AwfulTowerSpr24;
extern AwfulTowerSpr24 *D_800CBB60_main;
s16 HuAnimDataRead(void *);

typedef struct AwfulWorkB4 {
    char pad0[3];
    u8 unk3;
    u8 unk4;
    char pad5[0xAF];
} AwfulWorkB4;

extern s16 awfulTower_ViewMaskLow[][2];

// Set up the screen, lights, objects and the minigame intro.
void awfulTower_Init(void) {
    AwfulTowerI4 left;
    AwfulTowerI4 right;
    omObjData *obj;
    s32 i;
    s32 j;

    Hu3DAnimInit(50);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(32);
    omInitObjMan(100, 0);
    omSysObjInit();
    D_800CD280_main = 1;
    omCameraInit(4);
    omCameraViewAddMulti(4);
    for (i = 0; i < 4; i++) {
        left = awfulTower_ViewLeft;
        right = awfulTower_ViewRight;
        ScissorSet(i, left.v[i], 0.0f, right.v[i], 240.0f);
        ViewportSet(i, 640.0f, 480.0f, 511.0f, i * 272 + 236, 480.0f, 511.0f);
        Hu3DCamSetPerspective(i, 7.152669f, 8000.0f, 16000.0f);
        CenterM[i].x = 0.0f;
        CenterM[i].y = 650.0f;
        CenterM[i].z = 0.0f;
        CRotM[i].x = 0.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 12000.0f;
    }
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    MgPhysicsInit();
    MgShadowTypeSet(1);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 80.0f, 130.0f);
    HmfLightColorSet(0, 0x80, 0x80, 0x90);
    HmfLightDirSet(1, 20.0f, 80.0f, 110.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xF0);
    omAddObj(0, 0, 0, -1, awfulTower_Setup);
    awfulTower_StageObj = omAddObj(4, 21, 21, -1, awfulTower_ModelCreate);
    omSetStatBit(awfulTower_StageObj, 0xA0);
    MgStageObjSet((u16)D_800EBE28_minigame);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = awfulTower_TowerObj = omAddObj(2, 21, 21, -1, awfulTower_TowerCreate);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = awfulTower_FloorObj[i][j] = omAddObj(2, 4, 4, -1, awfulTower_SolidBoxCreate);
        }
    }
    for (i = 0; i < 5; i++) {
        D_800EBE70_minigame[(u16)D_800EC1B8_minigame++] = awfulTower_CoinObj[i] = omAddObj(2, 4, 2, -1, awfulTower_CoinCreate);
    }
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = awfulTower_PlayerObj[0] = omAddObj(3, 12, 60, -1, awfulTower_Player0Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = awfulTower_PlayerObj[1] = omAddObj(3, 12, 60, -1, awfulTower_Player1Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = awfulTower_PlayerObj[2] = omAddObj(3, 12, 60, -1, awfulTower_Player2Init);
    D_800EC598_minigame[(u16)D_800EC280_minigame++] = awfulTower_PlayerObj[3] = omAddObj(3, 12, 60, -1, awfulTower_Player3Init);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    obj->work[0] = 4;
    omSetStatBit(obj, 0xA0);
    WipeCreateIn(0xFF, 30);
    GMesPreload(awfulTower_PreloadChars, 1);
    awfulTower_FlowData.type = 0;
    awfulTower_FlowData.openDelay = 60;
    awfulTower_FlowData.timer = 1800;
    awfulTower_FlowData.timeDisplay = 2;
    awfulTower_FlowData.timerMode = 1;
    awfulTower_FlowData.finishDelay = 75;
    awfulTower_FlowData.closeDelay = 165;
    awfulTower_FlowData.unk04 = 0;
    awfulTower_FlowData.unk05 = 0;
    awfulTower_FlowData.timeLimit = -1;
    MgFlowInit(&awfulTower_FlowData);
    for (i = 0; i < 4; i++) {
        awfulTower_CoinEffectId[i] = HuParticleBurstCreate(0x6A9, 4);
    }
}

// Draw callback for the background.
void awfulTower_BackDrawCall(void) {
    awfulTower_BackDraw();
}

typedef struct AwtEntry {
    /* 0x00 */ s8 chr;
    /* 0x01 */ s8 player;
    /* 0x02 */ u8 lane;
    /* 0x03 */ s8 pad;
    /* 0x04 */ s8 cpuLevel; // -1 for a human player
    /* 0x05 */ char unk05[3];
    /* 0x08 */ s32 winMotion;
} AwtEntry;
extern AwtEntry *awfulTower_Player[];
extern u16 awfulTower_ExitF;
extern u8 awfulTower_ExitTime;
extern u8 awfulTower_TopCount;
extern u8 awfulTower_CoinState[][5];
extern AwtEntry awfulTower_PlayerEntries[];
extern u8 awfulTower_LaneNo[];
void awfulTower_Main(void);

// Reset the game state and read the players.
void awfulTower_Setup(omObjData *obj) {
    s32 i;
    s32 lane;

    awfulTower_ExitF = 0;
    awfulTower_State = 0;
    awfulTower_StateTime = 0;
    awfulTower_Winner = 5;
    awfulTower_ExitTime = 0;
    awfulTower_TopCount = 0;
    awfulTower_ViewY[0] = 650.0f;
    awfulTower_ViewY[1] = 650.0f;
    awfulTower_ViewY[2] = 650.0f;
    awfulTower_ViewY[3] = 650.0f;
    for (i = 0; i < 4; i++) {
        awfulTower_CoinState[i][0] = awfulTower_CoinState[i][1] = awfulTower_CoinState[i][2] =
            awfulTower_CoinState[i][3] = awfulTower_CoinState[i][4] = 1;
        awfulTower_Player[i] = &awfulTower_PlayerEntries[i];
        bzero(awfulTower_Player[i], sizeof(AwtEntry));
    }
    for (i = 0; i < 4; i++) {
        lane = awfulTower_LaneNo[i] = GwPlayer[i].group;
        awfulTower_Player[lane]->player = i;
        awfulTower_Player[lane]->pad = GwPlayer[i].pad;
        awfulTower_Player[lane]->chr = GwPlayer[i].chr;
        awfulTower_Player[lane]->lane = lane;
        awfulTower_Player[lane]->cpuLevel = (GwPlayer[i].stat & 1) ? GwPlayer[i].cpu_difficulty : -1;
    }
    obj->func = (void (*)(omObjData *))awfulTower_Main;
}

const s16 awfulTower_PreloadChars[] = {
    -32160, -32159, -32158, -32157, -32156, -32155, -32154, -32153, -32152, -32151, -32150, -32149,
    -32148, -32147, -32146, -32145, -32144, -32143, -32142, -32141, -32140, -32139, -32138, -32137,
    -32136, -32135, -32177, -32176, -32175, -32174, -32173, -32172, -32171, -32170, -32169, -32168, 0, 0,
};

/* AwtEntry is defined above awfulTower_Setup */

typedef struct AwtHud {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ char unk01[0x11];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ char unk13[0xB];
    /* 0x1E */ s16 unk1E;
} AwtHud;

typedef struct AwtTblA {
    u8 v[8];
} AwtTblA;

typedef struct AwtTblB {
    s32 v[8];
} AwtTblB;

typedef struct AwtTblC {
    s32 v[2][8];
} AwtTblC;

typedef struct AwtMot {
    s16 unk0;
    s16 unk2;
} AwtMot;

const AwtTblA awfulTower_ChrTbl = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
const AwtTblB awfulTower_ChrMotionTbl = { { 2, 3, 7, 4, 5, 6, 8, 9 } };
const AwtTblC awfulTower_ChrMotionFiles = { { { 164, 164, 164, 164, 164, 164, 164, 27 }, { 165, 165, 165, 165, 165, 165, 165, 28 } } };
extern AwtHud awfulTower_Result;
extern s16 awfulTower_ResultTime;
extern AwtMot awfulTower_WinMotion;
void CharVoicePlay(s32);
void HuCharTexAnimStart(s16, s16, s16, s16);

// States of awfulTower_Main.
enum {
    AT_STATE_INTRO,
    AT_STATE_START,
    AT_STATE_PLAY,
    AT_STATE_FINISH,
    AT_STATE_CELEBRATE,
    AT_STATE_DRAW_WAIT,
    AT_STATE_TIME_UP,
    AT_STATE_EXIT,
};

// Runs the states; see the enum above.
void awfulTower_Main(void) {
    AwtTblA a = awfulTower_ChrTbl;
    AwtTblB b = awfulTower_ChrMotionTbl;
    AwtTblC c = awfulTower_ChrMotionFiles;
    s8 chr;
    s16 i;

    awfulTower_StateTime++;
    switch (awfulTower_State) {
        case AT_STATE_INTRO:
            if (awfulTower_StateTime == 0x33 && awfulTower_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqPlay(0x33);
            }
            break;
        case AT_STATE_FINISH:
            if (awfulTower_TopCount >= 0x14) {
                MgFlowStateNext();
            }
            break;
    }
    MgFlowUpdate();
    switch (awfulTower_State) {
        case AT_STATE_INTRO:
            if (MgFlowStateGet() == 1) {
                awfulTower_State = AT_STATE_START;
                awfulTower_StateTime = 0;
            }
            break;
        case AT_STATE_START:
            if (MgFlowStateGet() == 2) {
                awfulTower_State = AT_STATE_PLAY;
                awfulTower_StateTime = 0;
            }
            break;
        case AT_STATE_PLAY:
            if (awfulTower_Winner == 5) {
                if (MgFlowStateGet() == 3) {
                    if (awfulTower_Winner == 5) {
                        awfulTower_State = AT_STATE_TIME_UP;
                        awfulTower_Winner = 4;
                    } else {
                        awfulTower_State = AT_STATE_FINISH;
                    }
                    awfulTower_StateTime = 0;
                }
            } else {
                awfulTower_State = AT_STATE_FINISH;
                awfulTower_StateTime = 0;
            }
            if (awfulTower_State != AT_STATE_FINISH) {
                break;
            }
        case AT_STATE_FINISH:
            if (awfulTower_StateTime == 0) {
                awfulTower_ResultTime = 0xD2;
                if (MgFlowStateGet() != 3) {
                    MgFlowStateNext();
                }
                awfulTower_Result.unk00 = 0;
                awfulTower_Result.unk12 = awfulTower_Player[awfulTower_Winner]->player;
                GwPlayer[awfulTower_Player[awfulTower_Winner]->player].bonusCoin = 10;
            }
            if (awfulTower_StateTime == 2) {
                MgFlowResultDelaySet(0x1E);
            }
            if (MgFlowStateGet() == 4) {
                awfulTower_State = AT_STATE_CELEBRATE;
                awfulTower_StateTime = 0;
            }
            break;
        case AT_STATE_TIME_UP:
            if (awfulTower_StateTime == 1) {
                awfulTower_Result.unk00 = 4;
                awfulTower_Result.unk1E = 0x90;
            }
            if (MgFlowStateGet() == 4) {
                awfulTower_State = AT_STATE_DRAW_WAIT;
                awfulTower_StateTime = 0;
            }
            break;
        case AT_STATE_CELEBRATE:
            if (awfulTower_StateTime == 1) {
                chr = awfulTower_Player[awfulTower_Winner]->chr;
                awfulTower_PlayerObj[awfulTower_Winner]->model[9] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x4AD);
                awfulTower_WinMotion.unk0 = HuCharTexAnimLoad(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 1, a.v[chr], (b.v[chr] << 16) | c.v[0][chr]);
                awfulTower_WinMotion.unk2 = ((s16(*)(s32))HuSprAnimDataLoad)((b.v[chr] << 16) | c.v[1][chr]);
                Hu3DModelDynamicFree(awfulTower_PlayerObj[awfulTower_Winner]->model[9]);
                Hu3DModelCameraSet(awfulTower_PlayerObj[awfulTower_Winner]->model[9], awfulTower_ViewMaskLow[awfulTower_Winner][0]);
                Hu3DModelAttrChange(awfulTower_PlayerObj[awfulTower_Winner]->model[0], 4, 4);
                Hu3DModelAttrChange(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 4, 0);
                Hu3DMotionTimeSet(awfulTower_PlayerObj[awfulTower_Winner]->model[9], HmfModelData[awfulTower_PlayerObj[awfulTower_Winner]->model[0]].unk40);
                Hu3DMotionAttrChange(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 2, 2);
                HmfModelData[awfulTower_PlayerObj[awfulTower_Winner]->model[9]].pos.x = awfulTower_PlayerObj[awfulTower_Winner]->trans.x;
                HmfModelData[awfulTower_PlayerObj[awfulTower_Winner]->model[9]].pos.y = awfulTower_PlayerObj[awfulTower_Winner]->trans.y;
                HmfModelData[awfulTower_PlayerObj[awfulTower_Winner]->model[9]].pos.z = awfulTower_PlayerObj[awfulTower_Winner]->trans.z;
            }
            if (awfulTower_StateTime < 16) {
                Hu3DModelRotSet(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 0.0f, awfulTower_StateTime / 15.0f * 90.0f + -90.0f, 0.0f);
            }
            if (awfulTower_StateTime == 0x1E) {
                Hu3DMotionCopy(awfulTower_PlayerObj[awfulTower_Winner]->model[9], awfulTower_PlayerObj[awfulTower_Winner]->model[10]);
                Hu3DMotionAttrChange(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 2, 0);
                HuCharTexAnimStart(awfulTower_PlayerObj[awfulTower_Winner]->model[9], 1, a.v[awfulTower_Player[awfulTower_Winner]->chr], awfulTower_WinMotion.unk2);
                CharVoicePlay(awfulTower_Player[awfulTower_Winner]->winMotion);
            }
        case AT_STATE_DRAW_WAIT:
            if (awfulTower_State == AT_STATE_DRAW_WAIT && awfulTower_StateTime == 1) {
                for (i = 0; i < 4; i++) {
                    MgPlayerMotionSet(awfulTower_PlayerObj[i], 0xE);
                }
            }
            if (MgFlowStateGet() == 5) {
                awfulTower_State = AT_STATE_EXIT;
                awfulTower_StateTime = 0;
            }
            break;
        case AT_STATE_EXIT:
            if (awfulTower_StateTime == 1) {
                WipeCreateOut(0, 0x14);
            } else if (awfulTower_StateTime >= 0x20) {
                awfulTower_ExitF = 1;
            }
            break;
    }
    if (awfulTower_ExitF != 0 || D_800D530C_main != 0) {
        if (D_800D530C_main != 0) {
            if (awfulTower_ExitTime == 0) {
                WipeCreateOut(0, 0x14);
                HuAudSeqFadeOut(0x14);
                HuAudFXFadeOutAll(0x14);
            }
            awfulTower_ExitTime++;
            if (awfulTower_ExitTime >= 0x19) {
                omOvlReturnEx(1);
            }
        } else {
            HuAudSeqFadeOut(0x1E);
            omOvlReturnEx(1);
        }
    }
}

void Hu3DModelLightCreate(s16, s32);
void Hu3DModelLightColorSet(s16, s32, s32, s32);
void Hu3DModelLightDirSet(s16, f32, f32, f32);
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
void func_800E1468_minigame(omObjData *);

// Create the tower.
void awfulTower_TowerCreate(omObjData *obj) {
    AwfulTowerHostWork *work;

    obj->model[0] = -1;
    obj->model[0] = ModelRead(0x460006, 0x499);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x600, 0);
    Hu3DModelLightCreate(obj->model[0], 1);
    Hu3DModelLightColorSet(obj->model[0], 0xFF, 0xFF, 0xFF);
    Hu3DModelLightDirSet(obj->model[0], 0.0f, 0.0f, 127.0f);
    obj->trans.y = obj->trans.z = 0.0f;
    obj->trans.x = 1500.0f;
    obj->trans.y = -60.0f;
    obj->trans.z = 300.0f;
    omSetRot(obj, 90.0f, 0.0f, 0.0f);
    omSetSca(obj, 1000.0f, 1.0f, 1.0f);
    work = HuMemAllocTag(sizeof(AwfulTowerHostWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(AwfulTowerHostWork));
    work->unk03 = 1;
    MgObjBoxSet(obj, 0.0f, -670.0f, -380.0f, 670.0f, 250.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 6.0f);
    func_800E1468_minigame(obj);
    work->unk04 = 0;
    obj->func = NULL;
}

typedef struct AwfulTowerCoinWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 unk34;
    /* 0x38 */ char unk38[4];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 unk50;
    /* 0x52 */ u8 unk52;
    /* 0x53 */ char unk53;
    /* 0x54 */ u8 active;
    /* 0x55 */ u8 spr;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ char unk5C[0x1C];
    /* 0x78 */ s32 unk78;
    /* 0x7C */ s32 unk7C;
    /* 0x80 */ char unk80[4];
    /* 0x84 */ s32 unk84[8];
    /* 0xA4 */ s32 (*hit)(omObjData *, omObjData *);
    /* 0xA8 */ char unkA8[4];
} AwfulTowerCoinWork;
// A player picks up a coin: count it and hide the coin.
s32 awfulTower_CoinGet(omObjData *src, omObjData *obj) {
    AwfulTowerCoinWork *work = obj->data;

    GwPlayer[((AwtPlayerNo *)src->data)->player].gameCoin++;
    HuAudFXPlay(9);
    work->active = 0;
    work->unk78 = 0;
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    return 1;
}

extern s32 awfulTower_CoinSprId[];
extern s16 awfulTower_CoinSprFile;
void MgObjSpriteModelSet(omObjData *, s32, s32, s32);
void MgObjScaleSet(omObjData *, f32, f32, f32);
u8 HmfSprModelLink(s16, s32);

// Create one coin object.
void awfulTower_CoinCreate(omObjData *obj) {
    AwfulTowerCoinWork *work;
    s16 i;
    s32 pad[2];

    obj->data = HuMemAllocTag(sizeof(AwfulTowerCoinWork), 0x7918);
    memset(obj->data, 0, sizeof(AwfulTowerCoinWork));
    work = obj->data;
    if (awfulTower_CoinSprId[0] == -1) {
        MgObjSpriteModelSet(obj, 0x210026, 0x41D, 8);
        awfulTower_CoinSprId[0] = work->spr;
    } else {
        work->spr = HmfSprModelLink(awfulTower_CoinSprFile, 8);
        obj->model[0] = D_800CBB60_main[work->spr].unk0;
        Hu3DModelObjAllAttrChange(obj->model[0], 0x70000000, 0x70000000);
    }
    work->unk44 = 0;
    work->unk48 = 40.0f;
    work->unk34 = 50.0f;
    work->unk3C = 0;
    work->unk78 = 0;
    work->unk52 = 3;
    work->unk7C = 2000;
    work->unk50 = 0;
    work->unk40 = 0;
    work->unk58 = 1.2f;
    work->unk56 = 0;
    work->active = 1;
    for (i = 0; i < 9; i++) {
        work->unk84[i] = 0;
    }
    work->hit = awfulTower_CoinGet;
    MgObjScaleSet(obj, 3.0f, 3.0f, 3.0f);
    Hu3DModelAttrChange(obj->model[0], 4, 4);
    obj->func = NULL;
}

// Create an invisible solid box.
void awfulTower_SolidBoxCreate(omObjData *obj) {
    AwfulTowerHostWork *work;

    obj->model[0] = -1;
    obj->trans.z = 250.0f;
    obj->trans.y = 250.0f;
    obj->trans.x = 250.0f;
    work = HuMemAllocTag(sizeof(AwfulTowerHostWork), 0x7918);
    obj->data = work;
    memset(work, 0, sizeof(AwfulTowerHostWork));
    work->unk03 = 1;
    MgObjBoxWallSet(obj, 50.0f, 100.0f, -50.0f, -50.0f, 50.0f, 50.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 6.0f);
    work->unk04 = 0;
    obj->func = NULL;
}

// Load a sprite file and make a 3D sprite model from it.
s16 awfulTower_SprModelCreate(s32 dataNum, s16 *out) {
    void *data = DataRead(dataNum);
    s16 id = HuAnimDataRead(data);
    s16 spr;

    HuMemMemoryFreePerm(data);
    spr = HmfSprModelCreate((void *)-1, 0x6B9, 0);
    *out = spr;
    D_800CBB60_main[(u16)spr].unk2 = id;
    return D_800CBB60_main[(u16)spr].unk0;
}

typedef struct AwtBlockWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 unk4;
} AwtBlockWork;
extern s16 awfulTower_AnimIds[];
extern s16 awfulTower_SprModels[][3];
// The camera mask bit of each climber's view (1, 2, 4, 8), one word per view.
extern s16 awfulTower_ViewMask[][2];
void awfulTower_DrawMain(omObjData *);

// Load the stage models and sprites.
void awfulTower_ModelCreate(omObjData *obj) {
    s32 files[4] = { 0x0046000A, 0x0046000B, 0x0046000C, 0x0046000D };
    s16 i;
    s16 j;
    s16 k;
    s16 *cb;

    for (i = 0; i < 4; i++) {
        awfulTower_AnimIds[i] = espFileLoad(files[i]);
        awfulTower_SprIds[i] = InitEspriteSlot(awfulTower_AnimIds[i] = espFileLoad(files[i]), 0, 0);
        espDispOff(awfulTower_SprIds[i]);
    }
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 4; i++) {
            s32 base[3] = { 8, 12, 16 };
            s32 file[3] = { 7, 8, 9 };

            obj->model[i + base[j]] = awfulTower_SprModelCreate(file[j] | 0x460000, &awfulTower_SprModels[i][j]);
            Hu3DModelAttrChange(obj->model[i + base[j]], 4, 4);
            Hu3DModelCameraSet(obj->model[i + base[j]], *awfulTower_ViewMaskLow[i]);
            if (j < 2) {
                Hu3DModelScaleSet(obj->model[i + base[j]], 6.0525f, 6.0525f, 6.0525f);
            } else {
                Hu3DModelScaleSet(obj->model[i + base[j]], 3.02625f, 3.02625f, 3.02625f);
            }
        }
    }
    for (i = 0; i < 5; i++) {
        f32 xs[5] = { 1.0f, -1.0f, 1.0f, -1.0f, 0.25f };
        f32 ys[5] = { 13.5f, 8.5f, 24.0f, 34.0f, 40.5f };
        AwfulTowerCoinWork *work = awfulTower_CoinObj[i]->data;

        awfulTower_CoinObj[i]->trans.x = xs[i] * 150.0f;
        awfulTower_CoinObj[i]->trans.y = ys[i] * 100.0f + 50.0f;
        awfulTower_CoinObj[i]->trans.z = 0.0f;
        work->unk56 = i;
        Hu3DModelAttrChange(awfulTower_CoinObj[i]->model[0], 4, 0);
    }
    for (i = 0; i < 3; i++) {
        s32 bodies[3] = { 2, 3, 4 };

        obj->model[i] = ModelRead3(bodies[i] | 0x460000, 0x4BD);
    }
    obj->model[20] = ModelRead3(0x460005, 0x4BD);
    Hu3DModelCameraSet(obj->model[20], 0);
    Hu3DModelScaleSet(obj->model[20], 0.666666f, 0.666666f, 0.666666f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            ((AwtBlockWork *)awfulTower_FloorObj[i][j]->data)->unk4 = j + i * 3 + 1;
            for (k = 0; k < 3; k++) {
                cb = awfulTower_ViewMask[i];
                awfulTower_FloorObj[i][j]->model[k + 1] = Hu3DModelLink(awfulTower_StageObj->model[j]);
                Hu3DModelAttrChange(awfulTower_FloorObj[i][j]->model[k + 1], 4, 4);
                Hu3DModelScaleSet(awfulTower_FloorObj[i][j]->model[k + 1], 0.666666f, 0.666666f, 0.666666f);
                Hu3DModelCameraSet(awfulTower_FloorObj[i][j]->model[k + 1], cb[1]);
            }
        }
    }
    obj->model[3] = ModelRead3(0xA011A, 0x4BD);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DModelPosSet(obj->model[3], 0.0f, 4500.0f, 300.0f);
    Hu3DModelScaleSet(obj->model[3], 0.5f, 0.5f, 0.5f);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 3) {
            obj->model[i + 4] = ModelRead3((i == 3) ? 0x460001 : 0x460000, 0x4B9);
        } else {
            obj->model[i + 4] = Hu3DModelLink(obj->model[4]);
        }
        Hu3DModelCameraSet(obj->model[i + 4], 0xF);
        Hu3DMotionAttrChange(obj->model[i + 4], 1, 1);
        Hu3DModelPosSet(obj->model[i + 4], 0.0f, i * 1120.0 - 9.0, -300.0f);
        Hu3DModelScaleSet(obj->model[i + 4], 0.75f, 0.75f, 0.75f);
    }
    obj->func = awfulTower_DrawMain;
}

// Draw callback for the whole scene.
void awfulTower_DrawMain(omObjData *obj) {
    f32 t;
    f32 sq;

    awfulTower_BackDraw();
    if (awfulTower_State == 3) {
        if (awfulTower_StateTime == 1) {
            Hu3DModelAttrChange(obj->model[3], 4, 0);
            Hu3DModelCameraSet(obj->model[3], awfulTower_ViewMaskLow[awfulTower_Winner][0]);
        }
        if ((awfulTower_StateTime != 0) & (awfulTower_StateTime < 46)) {
            sq = awfulTower_StateTime / 45.0f;
            t = 1.0f - sq;
            sq = t * t;
            Hu3DModelPosSet(obj->model[3], 0.0f, sq * 700.0f + 4430.0, 300.0f);
        }
    }
    omPauseChk();
}

// Draw the background of each view.
void awfulTower_BackDraw(void) {
    s32 order[4] = { 3, 2, 1, 0 };
    AwfulTowerI4 startL = awfulTower_ViewLeft;
    AwfulTowerI4 startR = awfulTower_ViewRight;
    s32 startS[4] = { 0, 25, 25, 25 };
    s32 endL[4] = { 0, 0, 0, 0 };
    s32 endR[4] = { 320, 320, 320, 320 };
    s32 endS[4] = { 0, 0, 0, 0 };
    u8 drawOrder[4] = { 0, 1, 2, 3 };
    AwfulTowerI4 curL = awfulTower_ViewLeft;
    AwfulTowerI4 curR = awfulTower_ViewRight;
    HuSprite *spr;
    HuSprite_Unk84_Unk00_Struct *img;
    f32 rate;
    f32 w0;
    f32 w1;
    f32 scale;
    s16 i;
    s16 j;
    s16 k;
    s32 x0;
    s32 x1;
    s32 top;
    s32 bot;
    s16 p;
    s32 ofs;
    s32 xl;
    s32 xh;
    s32 yl;
    s32 yh;
    s32 s;
    s32 dsdx;

    rate = 0.0f;
    if (awfulTower_Winner < 4) {
        for (i = 0, k = 0; i < 4; i++) {
            if (awfulTower_Winner == i) {
                if (awfulTower_State == 4 && awfulTower_StateTime < 30) {
                    rate = 1.0f - awfulTower_StateTime / 29.0f;
                    rate = ((1.0f - rate) + 1.0f - rate * rate * rate) * 0.5;
                } else if (awfulTower_State == 7 ||
                           (awfulTower_State == 4 && awfulTower_StateTime >= 30)) {
                    rate = 1.0f;
                }
            } else {
                drawOrder[k++] = i;
            }
        }
        drawOrder[k] = awfulTower_Winner;
    }
    if (rate > 0.0f) {
        w0 = 1.0f - rate;
        w1 = 1.0f - w0;
        scale = ((w0 * 160.0f + w1 * 320.0f) - (w0 * 93.0f + w1 * 0.0f)) / (w0 * 67.0f + w1 * 113.0f);
        x0 = curL.v[awfulTower_Winner] =
            startL.v[awfulTower_Winner] * w0 + endL[awfulTower_Winner] * w1;
        x1 = curR.v[awfulTower_Winner] =
            startR.v[awfulTower_Winner] * w0 + endR[awfulTower_Winner] * w1;
        ScissorSet(awfulTower_Winner, x0, 0.0f, x1, 240.0f);
        ViewportSet(awfulTower_Winner, scale * 320.0f * 2.0f, scale * 240.0f * 2.0f, 511.0f,
                    ((awfulTower_Winner * 68 + 59) * w0 + w1 * 160.0f) * 4.0f, 480.0f, 511.0f);
        D_800D54FC_main[awfulTower_Winner][0] =
            w0 * awfulTower_ViewY[awfulTower_Winner] + w1 * 4605.0f;
        for (i = 0; i < 4; i++) {
            if (awfulTower_Winner != i) {
                if (i < awfulTower_Winner) {
                    curL.v[i] = MIN(x0, curL.v[i]);
                    curR.v[i] = MIN(x0, curR.v[i]);
                } else {
                    curL.v[i] = MAX(x1, curL.v[i]);
                    curR.v[i] = MAX(x1, curR.v[i]);
                }
            }
        }
    }
    gSPDisplayList(gMainGfxPos++, awfulTower_BackDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    for (i = 3; i >= 0; i--) {
        spr = HuSprGet(D_800CD1DC_main[awfulTower_SprIds[order[i]]].unk04, 0);
        img = &spr->unk_84->unk00[spr->unk_90];
        for (j = 0; j < 9; j++) {
            top = j * 16;
            bot = (top + 17 > 130) ? 130 : top + 17;
            if (i != 0) {
                gDPLoadTextureTile(gMainGfxPos++, (u8 *)img->unk00 + top * 114, G_IM_FMT_CI, G_IM_SIZ_8b, 114, 131,
                                   0, 0, 114, bot - top, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
            } else {
                gDPLoadTextureTile_4b(gMainGfxPos++, (u8 *)img->unk00 + top * 57, G_IM_FMT_CI, 114, 131,
                                      0, 0, 114, bot - top, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                                      G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
                gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
            }
            for (k = 0; k < 4; k++) {
                p = drawOrder[k];
                if (rate > 0.0f) {
                    if (curL.v[p] == curR.v[p]) {
                        continue;
                    }
                    gDPSetScissor(gMainGfxPos++, G_SC_NON_INTERLACE, curL.v[p], 0,
                                  curR.v[p] - (p == awfulTower_Winner), 240);
                }
                if (p == awfulTower_Winner) {
                    w0 = 1.0f - rate;
                    w1 = 1.0f - w0;
                } else {
                    w0 = 1.0f;
                    w1 = 0.0f;
                }
                ofs = (awfulTower_ViewY[p] - 650.0f) / 3850.0 * -284.0 + 284.0;
                xl = (startL.v[p] * w0 + endL[p] * w1) * 4.0f;
                xh = (startR.v[p] * w0 + endR[p] * w1) * 4.0f;
                yl = ((top + i * 131 - ofs - 120) * (w0 + w1 * 2.831858407079646) + 120.0) * 4.0;
                yh = ((bot + 2 + i * 131 - ofs - 120) * (w0 + w1 * 2.831858407079646) + 120.0) * 4.0 - 1.0;
                if (xl > 1280 || xh < 0) {
                    continue;
                }
                if (yl > 960 || yh < 0) {
                    continue;
                }
                s = (startS[p] * w0 + endS[p] * w1) * 32.0;
                dsdx = (w0 * 67.0f + w1 * 113.0f) / ((w0 * 160.0f + w1 * 320.0f) - (w0 * 93.0f + w1 * 0.0f)) * 1024.0;
                gSPScisTextureRectangle_MP(gMainGfxPos++, xl, yl, xh, yh, G_TX_RENDERTILE, s, 0, dsdx, dsdx);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        ScissorSet(i, curL.v[i], 0.0f, curR.v[i], 240.0f);
    }
}

typedef struct AwtObjData {
    /* 0x00 */ char unk00[0x4C];
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 unk50;
    /* 0x52 */ char unk52[7];
    /* 0x59 */ u8 player;
    /* 0x5A */ char unk5A[0x5A];
    /* 0xB4 */ f32 unkB4;
} AwtObjData;

void MgPlayerHitFlagSet(omObjData *, u8, s32);

// Set up one climber.
void awfulTower_PlayerCreate(omObjData *obj, s32 mtnCount, s32 fileCount, u16 idx, f32 x, f32 y, f32 z) {
    AwtTblB tbl = awfulTower_ChrMotionTbl;
    AwtObjData *data;
    AwtEntry *e;
    s32 k1;
    s32 k2;
    u16 chr;
    s16 *cb;
    s32 i;

    k1 = 0x4B9;
    k2 = 0x49D;
    chr = awfulTower_Player[idx]->chr;
    MgPhysicsInit();
    MgPlayerCreate(obj, mtnCount, fileCount, (u16)awfulTower_Player[idx]->player, k1, k2);
    Hu3DModelCameraSet(obj->model[0], (cb = awfulTower_ViewMask[idx])[1]);
    data = obj->data;
    data->player = awfulTower_Player[idx]->player;
    data->unk50 |= 0x400;
    data->unk4C = 1.0f;
    data->unkB4 = 1.0f;
    obj->model[6] = ModelRead3(5, 0x80D);
    Hu3DModelCameraSet(obj->model[6], cb[1]);
    Hu3DModelCameraSet(obj->model[9], cb[1]);
    e = awfulTower_Player[idx];
    e->winMotion = (rand8() & 1) ? 0x2F : 0x30;
    obj->model[10] = ModelRead3(HuCharDataIdGet(chr, (s16)awfulTower_Player[idx]->winMotion), k1 | 4);
    awfulTower_Player[idx]->winMotion |= tbl.v[chr] << 16;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 1, 0xF);
    MgPlayerMotionRegister(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegister(obj, 0x1E, HuCharDataIdGet(chr, 0x20), 2, 0);
    MgPlayerMotionRegister(obj, 0x1F, HuCharDataIdGet(chr, 0x21), 2, 0);
    MgPlayerMotionRegister(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x3A), 1, 0x78);
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    i = 0;
    do {
        i++;
        MgPlayerHitFlagSet(obj, i, 1);
    } while (i < 12);
    MgPlayerHitFlagSet(obj, 0, 2);
    MgPlayerHitFlagSet(obj, idx * 3 + 1, 2);
    MgPlayerHitFlagSet(obj, idx * 3 + 2, 2);
    MgPlayerHitFlagSet(obj, idx * 3 + 3, 2);
}

// Create player 0.
void awfulTower_Player0Init(omObjData *obj) {
    s32 chr = awfulTower_Player[0]->chr;
    s32 motion = D_800A178C_main[chr][1];
    s32 model = D_800A178C_main[chr][0];

    awfulTower_PlayerCreate(obj, model, motion, 0, 0.0f, 0.0f, 0);
    obj->func = awfulTower_PlayerMain;
}

// Create player 1.
void awfulTower_Player1Init(omObjData *obj) {
    s32 chr = awfulTower_Player[1]->chr;
    s32 motion = D_800A178C_main[chr][1];
    s32 model = D_800A178C_main[chr][0];

    awfulTower_PlayerCreate(obj, model, motion, 1, 0.0f, 0.0f, 0);
    obj->func = awfulTower_PlayerMain;
}

// Create player 2.
void awfulTower_Player2Init(omObjData *obj) {
    s32 chr = awfulTower_Player[2]->chr;
    s32 motion = D_800A178C_main[chr][1];
    s32 model = D_800A178C_main[chr][0];

    awfulTower_PlayerCreate(obj, model, motion, 2, 0.0f, 0.0f, 0);
    obj->func = awfulTower_PlayerMain;
}

// Create player 3.
void awfulTower_Player3Init(omObjData *obj) {
    s32 chr = awfulTower_Player[3]->chr;
    s32 motion = D_800A178C_main[chr][1];
    s32 model = D_800A178C_main[chr][0];

    awfulTower_PlayerCreate(obj, model, motion, 3, 0.0f, 0.0f, 0);
    obj->func = awfulTower_PlayerMain;
}

typedef struct AwtPlWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY; // 1000 while standing
    /* 0x3C */ f32 angle;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ char unk44[8];
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ char unk50[3];
    /* 0x53 */ s8 floorBox; // box stood on, -1 none
    /* 0x54 */ char unk54[2];
    /* 0x56 */ s8 headBox; // box hit from below, -1 none
    /* 0x57 */ char unk57[2];
    /* 0x59 */ s8 player;
    /* 0x5A */ char unk5A[0x5A];
    /* 0xB4 */ f32 unkB4;
    /* 0xB8 */ char unkB8[0xD];
    /* 0xC5 */ s8 unkC5;
} AwtPlWork;

typedef struct AwtPool {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 *unk4;
} AwtPool;

extern u32 awfulTower_FrameCount;
extern f32 awfulTower_GroundX[];
extern s8 awfulTower_CurFloor[];
extern s8 awfulTower_ResultFloor[];
extern s8 awfulTower_HeadFloor[];
extern s8 awfulTower_PrevLandState[];
extern u8 awfulTower_EnemyState[];
extern u8 awfulTower_EnemyHeight[];
extern u8 awfulTower_EnemyShotTimer[];
extern f32 awfulTower_ShotY[];
extern u8 awfulTower_RideFloor[];
extern f32 awfulTower_TopX[];
extern s8 awfulTower_ComTargetFloor[];
extern u8 awfulTower_ComJumpTime[];
extern u8 awfulTower_WinWalkTime;
extern f32 awfulTower_WinWalkX;
extern u8 awfulTower_EnemyShotPhase[];
extern f32 awfulTower_PrevX2[];
extern f32 awfulTower_PrevX[];
extern u8 awfulTower_JumpThroughF[];
extern s8 awfulTower_WallSide[];
extern s8 awfulTower_ComDelayRand[];
extern s8 awfulTower_ComDelay[];
extern s8 awfulTower_ComPressTime[];
extern u8 awfulTower_ComWaitCount[];
extern f32 awfulTower_ShotStartVelX[];
extern f32 awfulTower_ShotStartVelY[];
extern s32 awfulTower_ViewMask1;
extern s32 awfulTower_ViewMask2;
extern s32 awfulTower_ViewMask3;
extern f32 awfulTower_FloorY[];
extern f32 awfulTower_FloorMoveY[];
extern f32 awfulTower_EnemyX[];
extern f32 awfulTower_EnemyY[];
extern f32 awfulTower_EnemyVelX[];
extern f32 awfulTower_EnemyVelY[];
extern f32 awfulTower_ShotX[];
extern f32 awfulTower_ShotVelX[];
extern f32 awfulTower_ShotVelY[];
extern f32 awfulTower_ShotRot[];
extern f32 awfulTower_ShotRotVel[];
extern f32 awfulTower_ShotActiveF[];
extern f32 awfulTower_BobTbl[];
extern s16 D_800D056A_main[];
extern s16 D_800D1382_main[];
extern s16 D_800D1244_main[];
extern void *HuParticleBurstPool[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB760_minigame;
void MgPlayerMain(omObjData *);
void MgPlayerSePlay(AwtPlWork *, s32);
s32 MgPlayerMotionGet(omObjData *);
void MgPlayerEffectPlay(omObjData *, s32, f32, f32, f32, f32, f32);
s16 HuParticleBurstStart(s16, f32, f32, f32);
void HmfSprRestart(s16);
s16 HuAudFXPlayPlayerChecked(s16, s16);
s32 MgPlayerMotionSet(omObjData *, u16);
#define AWT_ABS(x) ((x) > 0 ? (x) : -(x))

// One climber, controlled by the pad or the computer.
void awfulTower_PlayerMain(omObjData *obj) {
    AwtPlWork *work = obj->data;
    s16 lane = awfulTower_LaneNo[work->player];
    AwtEntry *entry;
    u16 savedHeld;
    u16 savedPressed;
    u16 savedButtons3;
    u8 savedStickX;
    u8 savedStickY;
    u16 savedStick2X;
    u16 savedStick2Y;
    u8 savedFlowByte = 0xFF;
    u8 floorGroup[16] = { 0, 2, 1, 1, 0, 0, 2, 1, 2, 2, 1, 0, 1, 2, 2, 0 };
    f32 floorBaseY[16] = { 45.0f, 250.0f, 615.0f, 950.0f, 1100.0f, 1350.0f, 1600.0f, 1800.0f, 2150.0f, 2450.0f, 2850.0f, 3150.0f, 3400.0f, 3700.0f, 3950.0f, 4500.0f };
    u8 floorColumn[16] = { 0, 1, 2, 1, 0, 1, 2, 0, 1, 0, 1, 2, 1, 0, 2, 1 };
    u8 nearFloor[7] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
    f32 nearDist[7] = { 32000.0f, 32000.0f, 32000.0f, 32000.0f, 32000.0f, 32000.0f, 32000.0f };
    u8 stepFloor[3] = { 0xFF, 0xFF, 0xFF };
    f32 stepDist[3] = { 32000.0f, 32000.0f, 32000.0f };
    u8 coinNear[5];
    AwtPlWork *hitData;
    s32 winner;
    AwtPlWork *data;
    s32 i;
    s32 j;
    s32 k;
    f32 d;

    entry = awfulTower_Player[lane];
    if (awfulTower_State == 5 && awfulTower_StateTime == 1) {
        awfulTower_ResultFloor[lane] = awfulTower_CurFloor[lane];
        work->angle = 0.0f;
    }
    if (lane == 0) {
        s16 movePeriod[3] = { 60, 60, 60 };
        f32 moveOfs[3];
        f32 moveRange[3] = { 150.0f, 200.0f, 300.0f };

        if (awfulTower_FrameCount == 40) {
            for (i = 0; i < 15; i++) {
                awfulTower_FloorMoveY[i] = 0.0f;
            }
            for (i = 0; i < 55; i++) {
                awfulTower_BobTbl[i] = -1.0f;
            }
        }
        for (i = 0; i < 3; i++) {
            moveOfs[i] = ((awfulTower_FrameCount % movePeriod[i] < movePeriod[i] / 2) ? (awfulTower_FrameCount % movePeriod[i]) * 2.0 : (movePeriod[i] - awfulTower_FrameCount % movePeriod[i]) * 2.0) / movePeriod[i] * moveRange[i];
        }
        for (i = 0; i < 15; i++) {
            awfulTower_FloorY[i] = floorBaseY[i] + (!(i & 1) ? moveOfs[floorGroup[i]] : moveRange[floorGroup[i]] - moveOfs[floorGroup[i]]);
            awfulTower_FloorMoveY[i] += awfulTower_FloorY[i];
        }
    }
    {
        s8 pad = entry->pad;

        savedHeld = D_800CDA7C_main[pad];
        savedPressed = D_800D5558_main[pad];
        savedButtons3 = D_800D1244_main[pad];
        savedStickX = D_800CBB6E_main[pad];
        savedStickY = D_800D20A1_main[pad];
        savedStick2X = D_800D056A_main[pad];
        savedStick2Y = D_800D1382_main[pad];
        D_800D1382_main[pad] = 0;
        D_800D20A1_main[pad] = 0;
    }
    if (awfulTower_HeadFloor[lane] != 0 && awfulTower_FloorMoveY[awfulTower_HeadFloor[lane]] < 0.0f) {
        obj->trans.y += awfulTower_FloorMoveY[awfulTower_HeadFloor[lane]];
        awfulTower_RideFloor[lane] = awfulTower_HeadFloor[lane];
        if (work->velY < 0.0) {
            work->velY = 0.25f;
        }
    }
    if (awfulTower_RideFloor[lane] != 0 && awfulTower_JumpThroughF[lane] == 0) {
        if (obj->trans.y + 155.0f >= awfulTower_FloorY[awfulTower_RideFloor[lane]] - 50.0f) {
            obj->trans.y = awfulTower_FloorY[awfulTower_RideFloor[lane]] + -155.0f - 50.0f;
        }
    }
    for (i = 0; i < 15; i++) {
        d = awfulTower_FloorY[i] - awfulTower_ViewY[lane];
        if (!(d > 0.0f)) {
            d = -d;
        }
        for (j = 0; j < 7; j++) {
            if (d < nearDist[j]) {
                for (k = 5; k >= j; k--) {
                    nearFloor[k + 1] = nearFloor[k];
                    nearDist[k + 1] = nearDist[k];
                }
                nearFloor[j] = i;
                nearDist[j] = d;
                break;
            }
        }
    }
    for (i = 0; i < 7; i++) {
        f64 diff = awfulTower_FloorY[nearFloor[i]] - (obj->trans.y + 75.0);

        if (!(diff > 0.0)) {
            diff = -diff;
        }
        d = diff;
        for (j = 0; j < 3; j++) {
            if (d < stepDist[j]) {
                for (k = 2; k >= j; k--) {
                    stepFloor[k + 1] = stepFloor[k];
                    stepDist[k + 1] = stepDist[k];
                }
                stepFloor[j] = nearFloor[i];
                stepDist[j] = d;
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        omSetTra(awfulTower_FloorObj[lane][i], floorColumn[stepFloor[i]] * 150 - 150, awfulTower_FloorY[stepFloor[i]], 0.0f);
        if (stepFloor[i] == 0) {
            MgObjBoxWallSet(awfulTower_FloorObj[lane][i], 50.0f, 300.0f, -150.0f, -50.0f, 50.0f, 50.0f);
        } else {
            MgObjBoxWallSet(awfulTower_FloorObj[lane][i], 50.0f, 100.0f, -50.0f, -50.0f, 50.0f, 50.0f);
        }
        for (j = 0; j < 3; j++) {
            Hu3DModelAttrChange(awfulTower_FloorObj[lane][i]->model[j + 1], 4, 4);
        }
        if (lane == 0) {
            Hu3DModelAttrChange(awfulTower_StageObj->model[20], 4, 4);
            Hu3DModelCameraSet(awfulTower_StageObj->model[20], 0);
        }
    }
    {
        u8 groupCount[3] = { 0, 0, 0 };

        for (i = 0; i < 7; i++) {
            j = nearFloor[i];
            k = floorGroup[j];
            if (groupCount[k] < 3) {
                if (j == 14) {
                    Hu3DModelPosSet(awfulTower_StageObj->model[20], floorColumn[j] * 150 - 150, awfulTower_FloorY[j], 0.0f);
                    Hu3DModelAttrChange(awfulTower_StageObj->model[20], 4, 0);
                    HmfModelData[awfulTower_StageObj->model[20]].unk01 |= ((s32 *)awfulTower_ViewMask)[lane];
                } else {
                    Hu3DModelPosSet(awfulTower_FloorObj[lane][k]->model[groupCount[k] + 1], floorColumn[j] * 150 - 150, awfulTower_FloorY[j], 0.0f);
                    Hu3DModelAttrChange(awfulTower_FloorObj[lane][k]->model[groupCount[k] + 1], 4, 0);
                }
                groupCount[k]++;
            }
        }
    }
    if (awfulTower_ShotY[lane] > -1000.0f) {
        f32 dx;
        f32 dy;

        awfulTower_ShotVelY[lane] -= 4.0f;
        awfulTower_ShotX[lane] += awfulTower_ShotVelX[lane];
        awfulTower_ShotY[lane] += awfulTower_ShotVelY[lane];
        awfulTower_ShotRot[lane] += awfulTower_ShotRotVel[lane];
        Hu3DModelPosSet(awfulTower_StageObj->model[lane + 16], awfulTower_ShotX[lane], awfulTower_ShotY[lane], 0.0f);
        Hu3DModelRotSet(awfulTower_StageObj->model[lane + 16], 0.0f, 0.0f, awfulTower_ShotRot[lane]);
        dx = awfulTower_ShotX[lane] - obj->trans.x;
        dy = (awfulTower_ShotY[lane] - obj->trans.y - 75.0f) / 2.0;
        if (awfulTower_ShotActiveF[lane] != 0.0f && (awfulTower_State == 2 || awfulTower_State == 6) && dx * dx + dy * dy < 3600.0f) {
            hitData = obj->data;
            {
                f32 a;

                if (obj->trans.y > 3500.0f) {
                    a = 90.0f;
                } else {
                    a = -90.0f;
                }
                hitData->angle = a;
            }
            MgPlayerMotionSet(obj, 30);
            if (hitData->velY == 1000.0f) {
                hitData->unk40 = -D_800EB760_minigame;
            } else {
                hitData->unk40 = -D_800EB760_minigame;
                hitData->velY = -D_800EB744_minigame * 0.6f;
            }
            MgPlayerEffectPlay(obj, 6, (awfulTower_ShotX[lane] + obj->trans.x) / 2.0, (awfulTower_ShotY[lane] + obj->trans.y + 75.0f) / 2.0, 0.0f, 0.0f, 180.0f);
            CharFXPlayPlayer(0x286, hitData->player);
            MgPlayerSePlay(hitData, 8);
            omVibrate(hitData->player, 2, 2, 20);
            awfulTower_ShotActiveF[lane] = 0.0f;
        }
    }
    if (HmfModelData[obj->model[6]].unk40 >= 10.0f) {
        HmfModelData[obj->model[6]].unk40 = 0.0f;
        Hu3DModelAttrChange(obj->model[6], 4, 4);
    }
    if (entry->cpuLevel != -1 || (awfulTower_Winner == lane && awfulTower_State == 3 && awfulTower_StateTime >= 50)) {
        u8 comChance[4] = { 8, 9, 12, 14 };
        u8 comDelayRange[4] = { 18, 11, 6, 4 };
        u32 diff;

        if (entry->cpuLevel != -1) {
            diff = comChance[entry->cpuLevel];
        } else {
            diff = 16;
        }
        if (awfulTower_FrameCount % 60 == 0) {
            awfulTower_ComDelayRand[lane] = (entry->cpuLevel != -1) ? (u32)rand8() % comDelayRange[entry->cpuLevel] - comDelayRange[entry->cpuLevel] / 2U : 0;
        }
        D_800CDA7C_main[entry->pad] = 0;
        D_800D5558_main[entry->pad] = 0;
        D_800D1244_main[entry->pad] = 0;
        D_800CBB6E_main[entry->pad] = 0;
        D_800D20A1_main[entry->pad] = 0;
        D_800D056A_main[entry->pad] = 0;
        D_800D1382_main[entry->pad] = 0;
        if (awfulTower_ComJumpTime[lane] != 0 && awfulTower_CurFloor[lane] != -1 && awfulTower_CurFloor[lane] != awfulTower_ComTargetFloor[lane] - 1 && awfulTower_CurFloor[lane] != awfulTower_ComTargetFloor[lane]) {
            awfulTower_ComJumpTime[lane] = 0;
        }
        if (awfulTower_State == 2) {
            if (awfulTower_FrameCount % 60 == awfulTower_ComDelay[awfulTower_CurFloor[lane]] + ((awfulTower_CurFloor[lane] % 2) ? 20 : 50) + awfulTower_ComDelayRand[lane]) {
                if ((awfulTower_ComJumpTime[lane] == 0 || awfulTower_CurFloor[lane] == awfulTower_ComTargetFloor[lane]) && awfulTower_CurFloor[lane] != -1) {
                    u8 r;
                    u8 c;

                    awfulTower_ComWaitCount[lane] = r = ((c = awfulTower_ComWaitCount[lane]) < 5) ? c + 1 : c;
                }
            }
        }
        if (awfulTower_State == 2 && ((rand8() & 0xF) < diff || awfulTower_ComWaitCount[lane] >= 5)) {
            if (awfulTower_FrameCount % 60 == awfulTower_ComDelay[awfulTower_CurFloor[lane]] + ((awfulTower_CurFloor[lane] % 2) ? 20 : 50) + awfulTower_ComDelayRand[lane]) {
                if ((awfulTower_ComJumpTime[lane] == 0 || awfulTower_CurFloor[lane] == awfulTower_ComTargetFloor[lane]) && awfulTower_CurFloor[lane] != -1) {
                    awfulTower_ComJumpTime[lane] = 1;
                    awfulTower_ComTargetFloor[lane] = awfulTower_CurFloor[lane] + 1;
                    awfulTower_ComWaitCount[lane] = 0;
                }
            }
        }
        if (awfulTower_State == 3 && (winner = awfulTower_Winner) == lane && awfulTower_FrameCount % 60 == 27 && awfulTower_StateTime >= 40) {
            if ((awfulTower_ComJumpTime[winner] == 0 || awfulTower_CurFloor[winner] == awfulTower_ComTargetFloor[winner]) && awfulTower_CurFloor[lane] == 15) {
                awfulTower_ComJumpTime[lane] = 1;
                awfulTower_ComTargetFloor[lane] = awfulTower_CurFloor[lane] + 1;
                awfulTower_WinWalkTime = 1;
                awfulTower_WinWalkX = obj->trans.x;
            }
        }
        if (awfulTower_ComJumpTime[lane] == awfulTower_ComPressTime[awfulTower_ComTargetFloor[lane]] + 3) {
            D_800CDA7C_main[entry->pad] |= 0x8000;
            D_800D5558_main[entry->pad] = 0x8000;
        } else if (awfulTower_ComJumpTime[lane] > awfulTower_ComPressTime[awfulTower_ComTargetFloor[lane]] + 3) {
            D_800CDA7C_main[entry->pad] |= 0x8000;
        }
        if (awfulTower_ComJumpTime[lane] != 0) {
            f32 dx = (floorColumn[awfulTower_ComTargetFloor[lane] - 1] * 150 - 150) * 1.125 - obj->trans.x;
            s32 pad = entry->pad;

            if (dx > 30.0f) {
                D_800CBB6E_main[pad] = 60;
            } else if (dx > 15.0f) {
                D_800CBB6E_main[pad] = dx / 7.5 - 1.0;
            } else if (dx < -30.0f) {
                D_800CBB6E_main[pad] = -60;
            } else if (dx < -15.0f) {
                D_800CBB6E_main[pad] = dx / 7.5 + 1.0;
            } else {
                D_800CBB6E_main[pad] = 0;
            }
            D_800D056A_main[entry->pad] = D_800CBB6E_main[entry->pad] * 2;
            awfulTower_ComJumpTime[lane]++;
            awfulTower_ComJumpTime[lane] %= 60;
            if (D_800CBB6E_main[entry->pad] == 0 && awfulTower_CurFloor[lane] == awfulTower_ComTargetFloor[lane]) {
                awfulTower_ComJumpTime[lane] = 0;
            }
        }
        if (awfulTower_CurFloor[lane] == 0 && obj->trans.x < -40.0f) {
            awfulTower_ComJumpTime[lane] = 0;
            D_800CBB6E_main[entry->pad] = 60;
            D_800D056A_main[entry->pad] = D_800CBB6E_main[entry->pad] * 2;
        }
        if (awfulTower_CurFloor[lane] == 0 && obj->trans.x > 20.0f) {
            awfulTower_ComJumpTime[lane] = 0;
            D_800CBB6E_main[entry->pad] = -60;
            D_800D056A_main[entry->pad] = D_800CBB6E_main[entry->pad] * 2;
        }
        if (awfulTower_State == 3 && awfulTower_Winner == lane) {
            savedFlowByte = awfulTower_FlowData.state;
            awfulTower_FlowData.state = 2;
            work->unk4C = 0.5f;
            work->unkB4 = 1.5f;
        }
    }
    if (awfulTower_Winner == lane && ((awfulTower_State >= 4 && obj->trans.y >= 4550.0f) || (awfulTower_State == 3 && awfulTower_StateTime >= 30))) {
        omSetTra(awfulTower_FloorObj[awfulTower_Winner][2], 0.0f, 4500.0f, 0.0f);
        stepFloor[2] = 15;
        stepDist[2] = 4500.0f;
    }
    if (awfulTower_CurFloor[lane] == 15 && (awfulTower_State != 3 || awfulTower_StateTime < 30)) {
        D_800CBB6E_main[entry->pad] = 0;
        D_800D056A_main[entry->pad] = 0;
        D_800CDA7C_main[entry->pad] &= 0x7FFF;
        D_800D5558_main[entry->pad] &= 0x7FFF;
        D_800D1244_main[entry->pad] &= 0x7FFF;
    }
    if (awfulTower_WallSide[lane] != 0) {
        if (awfulTower_WallSide[lane] == ((D_800CBB6E_main[entry->pad] < 0) ? -1 : (D_800CBB6E_main[entry->pad] > 0) ? 1
                                                                                                                                  : 0)) {
            awfulTower_WallSide[lane] = 0;
            D_800CBB6E_main[entry->pad] = 0;
            D_800D056A_main[entry->pad] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        AwfulTowerCoinWork *coinData = awfulTower_CoinObj[i]->data;

        coinNear[i] = AWT_ABS(awfulTower_CoinObj[i]->trans.y - (obj->trans.y + 160.0)) < 200.0;
        coinData->active = awfulTower_CoinState[lane][i] != 0 && coinNear[i] != 0;
        coinData->unk48 = (work->velY != 1000.0f) ? 59.0f : 40.0f;
        if (i == 0 && obj->trans.x > 55.0f && obj->trans.y > 1275.0f && obj->trans.y < 1425.0f && work->velY >= 1.0f && work->velY < 1000.0f) {
            coinData->unk48 = 90.0f;
        }
        if (i == 2 && obj->trans.x > 55.0f && obj->trans.y > 2300.0f && obj->trans.y < 2450.0f && work->velY >= 1.0f && work->velY < 1000.0f) {
            coinData->unk48 = 90.0f;
        }
        if (i == 3 && obj->trans.x < -55.0f && obj->trans.y > 3300.0f && obj->trans.y < 3500.0f && work->velY >= 1.0f && work->velY < 1000.0f) {
            coinData->unk48 = 90.0f;
        }
    }
    if (awfulTower_RideFloor[lane] != 0) {
        D_800CDA7C_main[entry->pad] &= 0x7FFF;
    }
    if (awfulTower_Winner >= 4 || (awfulTower_State != 7 && (awfulTower_State != 4 || awfulTower_StateTime < 30))) {
        MgPlayerMain(obj);
    }
    if (awfulTower_State == 3 && awfulTower_WinWalkTime >= 12) {
        HuAudFXStop(work->unkC5);
    }
    if (awfulTower_State == 3 && lane == awfulTower_Winner && awfulTower_WinWalkTime != 0) {
        f32 walkInRate[18] = { 1.0f, 1.0f, 1.0f, 0.909788f, 0.819576f, 0.729364f, 0.639153f, 0.548941f, 0.458729f, 0.368517f, 0.278305f, 0.188094f, 0.097882f, 0.00767f, 0.005113f, 0.002557f, 0.0f, 0.0f };

        obj->trans.x = awfulTower_WinWalkX * walkInRate[awfulTower_WinWalkTime - 1];
        awfulTower_WinWalkTime = (awfulTower_WinWalkTime != 18) ? awfulTower_WinWalkTime + 1 : 0;
    }
    if (savedFlowByte != 0xFF) {
        awfulTower_FlowData.state = savedFlowByte;
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    for (i = 0; i < 3; i++) {
        if (work->velY != 1000.0f && AWT_ABS(obj->trans.x - awfulTower_FloorObj[lane][i]->trans.x) < 110.0f && AWT_ABS(obj->trans.y + 75.0f - awfulTower_FloorObj[lane][i]->trans.y) < 125.0f) {
            s32 faceRight = (work->angle >= 0.0f && work->angle < 180.0f);
            s32 boxLeft = (awfulTower_FloorObj[lane][i]->trans.x < obj->trans.x);

            if (faceRight == boxLeft) {
                awfulTower_WallSide[lane] = faceRight * 2 - 1;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        omObjData *coin = awfulTower_CoinObj[i];
        AwfulTowerCoinWork *coinData = coin->data;

        if (awfulTower_CoinState[lane][i] != 0 && coinNear[i] != 0 && coinData->active == 0) {
            s16 *mdl = ((AwtPool *)HuParticleBurstPool[awfulTower_CoinEffectId[lane]])->unk4;

            HuParticleBurstStart(awfulTower_CoinEffectId[lane], coin->trans.x, coin->trans.y, coin->trans.z);
            Hu3DModelCameraSet(mdl[1], awfulTower_ViewMaskLow[lane][0]);
            awfulTower_CoinState[lane][i] = 0;
        } else if (awfulTower_CoinState[lane][i] != 0 && AWT_ABS(awfulTower_CoinObj[i]->trans.y - awfulTower_ViewY[lane]) > 900.0f) {
            awfulTower_CoinState[lane][i] = 2;
        } else if (awfulTower_CoinState[lane][i] == 2) {
            awfulTower_CoinState[lane][i] = 1;
        }
        if (lane == 3) {
            s32 mask = ((awfulTower_CoinState[0][i] == 1) ? *(s32 *)awfulTower_ViewMask : 0) |
                       ((awfulTower_CoinState[1][i] == 1) ? awfulTower_ViewMask1 : 0) |
                       ((awfulTower_CoinState[2][i] == 1) ? awfulTower_ViewMask2 : 0) |
                       ((awfulTower_CoinState[3][i] == 1) ? awfulTower_ViewMask3 : 0);
            Hu3DModelAttrChange(awfulTower_CoinObj[i]->model[0], 4, 0);
            Hu3DModelCameraSet(awfulTower_CoinObj[i]->model[0], mask);
        }
    }
    if (awfulTower_ResultFloor[lane] > 0 && (u16)MgPlayerMotionGet(obj) == 14) {
        obj->trans.y = awfulTower_FloorY[awfulTower_ResultFloor[lane] - 1] + 50.0f;
    }
    data = obj->data;
    if (data->velY != 1000.0f && data->headBox != -1 && data->headBox != 0 && awfulTower_PrevLandState[lane] == -1) {
        HuAudFXPlayPlayerChecked((s8)(u8)entry->chr + 0xCB, data->player);
    }
    awfulTower_PrevLandState[lane] = (data->headBox != 0) ? data->headBox - 1 : -1;
    awfulTower_HeadFloor[lane] = (data->headBox != -1 && data->headBox != 0) ? stepFloor[(data->headBox - 1) % 3] : 0;
    if (data->headBox >= 0 && data->floorBox >= 0 && awfulTower_HeadFloor[lane] == stepFloor[(data->floorBox - 1) % 3] && awfulTower_HeadFloor[lane] < 15) {
        awfulTower_HeadFloor[lane]++;
        awfulTower_JumpThroughF[lane] = 1;
    } else {
        awfulTower_JumpThroughF[lane] = 0;
    }
    if (data->velY == 1000.0f) {
        awfulTower_RideFloor[lane] = 0;
    }
    data->headBox = -1;
    awfulTower_CurFloor[lane] = -1;
    if (data->floorBox >= 0) {
        awfulTower_CurFloor[lane] = (data->floorBox != 0) ? stepFloor[(data->floorBox - 1) % 3] + 1 : 0;
        if (awfulTower_CurFloor[lane] == 16) {
            u8 r;
            u8 c;

            awfulTower_TopCount = r = ((c = awfulTower_TopCount) < 255) ? c + 1 : c;
        }
        i = (data->floorBox != 0) ? stepFloor[(data->floorBox - 1) % 3] : 0;
        if (awfulTower_State == 2 && (awfulTower_EnemyState[lane] == 0 || awfulTower_EnemyState[lane] == 3) && i % 5 == 2) {
            if (awfulTower_EnemyState[lane] == 0) {
                awfulTower_EnemyX[lane] = 0.0f;
                awfulTower_EnemyVelX[lane] = 0.0f;
                awfulTower_EnemyVelY[lane] = -20.0f;
                awfulTower_EnemyY[lane] = awfulTower_ViewY[lane] + 900.0f;
                Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 8], 4, 0);
            }
            awfulTower_EnemyState[lane] = 1;
            awfulTower_EnemyHeight[lane] = i / 5;
            Hu3DModelScaleSet(awfulTower_StageObj->model[lane + 8], (awfulTower_EnemyHeight[lane] != 3) ? -6.0525f : 6.0525f, 6.0525f, 6.0525f);
            Hu3DModelScaleSet(awfulTower_StageObj->model[lane + 12], (awfulTower_EnemyHeight[lane] != 3) ? -6.0525f : 6.0525f, 6.0525f, 6.0525f);
        }
        if (awfulTower_EnemyState[lane] == 2 && (i % 5 == 0 || i % 5 == 4)) {
            awfulTower_EnemyState[lane] = 3;
        }
    }
    if (obj->trans.x <= -50.0f && obj->trans.y < 15.0f) {
        obj->trans.x = -40.0f;
    }
    if (data->velY != 1000.0) {
        data->unk4C = (data->velY < -0.05) ? 0.5f : 1.0f;
        data->unkB4 = (data->velY < -0.05) ? 1.5f : 1.0f;
        awfulTower_GroundX[lane] = obj->trans.x;
    } else {
        data->unk4C = 1.0f;
        data->unkB4 = 1.0f;
        awfulTower_GroundX[lane] = 32000.0f;
    }
    if (awfulTower_EnemyState[lane] != 0) {
        f32 targetY = 0.0f;
        f32 targetX = 0.0f;
        f32 enemyStopY[3] = { 1550.0f, 2650.0f, 3850.0f };
        f32 bob;
        f32 stepX;
        f32 stepY;

        switch (awfulTower_EnemyState[lane]) {
            case 1:
                targetX = (awfulTower_EnemyHeight[lane] != 3) ? 100.0f : -100.0f;
                targetY = enemyStopY[awfulTower_EnemyHeight[lane]];
                if (awfulTower_State != 2) {
                    awfulTower_EnemyState[lane] = 3;
                } else if (awfulTower_EnemyY[lane] <= targetY + 100.0f) {
                    awfulTower_EnemyState[lane] = 2;
                } else {
                    break;
                }
            case 2:
                targetX = (awfulTower_EnemyHeight[lane] != 3) ? 100.0f : -100.0f;
                targetY = enemyStopY[awfulTower_EnemyHeight[lane]];
                i = ((awfulTower_EnemyHeight[lane] == 0) ? 33 : (awfulTower_EnemyHeight[lane] == 1) ? 10
                                                                                                    : 41) -
                    awfulTower_EnemyShotPhase[lane];
                {
                    s32 t = (i < 0) ? i + 60 : i;

                    if (awfulTower_FrameCount % 60 == t && awfulTower_EnemyShotTimer[lane] == 0) {
                        awfulTower_EnemyShotTimer[lane] = 1;
                        {
                            u8 r;
                            u8 c;
                            awfulTower_EnemyShotPhase[lane] = r = ((c = awfulTower_EnemyShotPhase[lane]) < 30) ? c + 5 : c;
                        }
                        HmfSprRestart(awfulTower_SprModels[lane][1]);
                        Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 8], 4, 4);
                    }
                }
                if (awfulTower_State != 2) {
                    awfulTower_EnemyState[lane] = 3;
                }
            case 3:
                if (awfulTower_ViewY[lane] + 900.0f <= awfulTower_EnemyY[lane] || awfulTower_EnemyX[lane] >= 700.0f || awfulTower_EnemyX[lane] <= -700.0f) {
                    awfulTower_EnemyShotTimer[lane] = 0;
                    awfulTower_EnemyState[lane] = 0;
                    awfulTower_EnemyShotPhase[lane] = 0;
                    Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 8], 4, 4);
                    Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 12], 4, 4);
                } else if (awfulTower_EnemyState[lane] == 3) {
                    targetX = (awfulTower_EnemyHeight[lane] == 2) ? -1000.0f : 1000.0f;
                    targetY = awfulTower_ViewY[lane] + 1200.0f;
                }
                break;
        }
        if (awfulTower_EnemyState != 0) {
            bob = awfulTower_BobTbl[awfulTower_FrameCount % 55];
            stepX = (targetX - awfulTower_EnemyX[lane]) / 8.0f;
            stepX = (stepX < -22.0f) ? -22.0f : (stepX > 22.0f) ? 22.0f
                                                       : stepX;
            stepY = (targetY - awfulTower_EnemyY[lane]) / 12.0f;
            stepY = (stepY < -27.0f) ? -27.0f : (stepY > 27.0f) ? 27.0f
                                                       : stepY;
            awfulTower_EnemyVelX[lane] = (stepX < awfulTower_EnemyVelX[lane])
                                               ? ((awfulTower_EnemyVelX[lane] - 2.5 < stepX) ? stepX : awfulTower_EnemyVelX[lane] - 2.5)
                                               : ((awfulTower_EnemyVelX[lane] + 2.5 > stepX) ? stepX : awfulTower_EnemyVelX[lane] + 2.5);
            awfulTower_EnemyVelY[lane] = (stepY < awfulTower_EnemyVelY[lane])
                                               ? ((awfulTower_EnemyVelY[lane] - 2.5 < stepY) ? stepY : awfulTower_EnemyVelY[lane] - 2.5)
                                               : ((awfulTower_EnemyVelY[lane] + 2.5 > stepY) ? stepY : awfulTower_EnemyVelY[lane] + 2.5);
            awfulTower_EnemyX[lane] += awfulTower_EnemyVelX[lane];
            awfulTower_EnemyY[lane] += awfulTower_EnemyVelY[lane];
            if (bob == -1.0f) {
                bob = awfulTower_BobTbl[awfulTower_FrameCount % 55] = cosdf(awfulTower_FrameCount % 55 / 55.0 * 360.0);
            }
            Hu3DModelPosSet(awfulTower_StageObj->model[lane + 8], awfulTower_EnemyX[lane], awfulTower_EnemyY[lane] + bob * 15.0f, 0.0f);
            Hu3DModelPosSet(awfulTower_StageObj->model[lane + 12], awfulTower_EnemyX[lane], awfulTower_EnemyY[lane] + bob * 15.0f, 0.0f);
            if (awfulTower_EnemyShotTimer[lane] != 0) {
                if (awfulTower_EnemyShotTimer[lane] == 12) {
                    awfulTower_EnemyShotTimer[lane] = 0;
                    HmfSprRestart(awfulTower_SprModels[lane][0]);
                    Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 12], 4, 4);
                } else {
                    awfulTower_EnemyShotTimer[lane]++;
                    if (awfulTower_EnemyShotTimer[lane] == 8 && awfulTower_ShotY[lane] <= -1000.0f) {
                        awfulTower_ShotActiveF[lane] = 1.0f;
                        awfulTower_ShotX[lane] = awfulTower_EnemyX[lane];
                        awfulTower_ShotY[lane] = awfulTower_EnemyY[lane];
                        awfulTower_ShotVelX[lane] = awfulTower_ShotStartVelX[awfulTower_EnemyHeight[lane]];
                        awfulTower_ShotVelY[lane] = awfulTower_ShotStartVelY[awfulTower_EnemyHeight[lane]];
                        awfulTower_ShotRot[lane] = 0.0f;
                        awfulTower_ShotRotVel[lane] = (awfulTower_EnemyHeight[lane] != 3) ? 23.0f : -23.0f;
                        Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 16], 4, 0);
                        Hu3DModelPosSet(awfulTower_StageObj->model[lane + 16], awfulTower_ShotX[lane], awfulTower_ShotY[lane], 0.0f);
                        Hu3DModelRotSet(awfulTower_StageObj->model[lane + 16], 0.0f, 0.0f, awfulTower_ShotRot[lane]);
                    }
                }
            }
        }
    }
    if (awfulTower_HeadFloor[lane] != 0) {
        if (obj->trans.x < 5.0f && obj->trans.x > 0.0f && obj->trans.x - awfulTower_PrevX[lane] < -20.0f && awfulTower_PrevX[lane] - awfulTower_PrevX2[lane] > 10.0f) {
            obj->trans.x = awfulTower_PrevX[lane];
        }
        if (obj->trans.x > -5.0f && obj->trans.x < 0.0f && obj->trans.x - awfulTower_PrevX[lane] > 20.0f && awfulTower_PrevX[lane] - awfulTower_PrevX2[lane] < -10.0f) {
            obj->trans.x = awfulTower_PrevX[lane];
        }
    }
    awfulTower_PrevX2[lane] = awfulTower_PrevX[lane];
    awfulTower_PrevX[lane] = obj->trans.x;
    obj->trans.x = (obj->trans.x < -175.0f) ? -175.0f : (obj->trans.x > 175.0f) ? 175.0f
                                                                                : obj->trans.x;
    if (obj->trans.y > awfulTower_ViewY[lane]) {
        awfulTower_ViewY[lane] = obj->trans.y;
    }
    if (obj->trans.y < awfulTower_ViewY[lane] - 300.0f) {
        awfulTower_ViewY[lane] = obj->trans.y + 300.0f;
    }
    if (awfulTower_ViewY[lane] < 650.0f) {
        awfulTower_ViewY[lane] = 650.0f;
    }
    obj->trans.z = 0.0f;
    if (awfulTower_State == 0 && awfulTower_StateTime <= 90) {
        if (awfulTower_StateTime <= 75) {
            awfulTower_ViewY[lane] = (1.0f - awfulTower_StateTime / 75.0f) * 3625.0f + 1025.0f;
        }
        if (awfulTower_StateTime > 75) {
            f32 q = 1.0f - (awfulTower_StateTime - 75) / 15.0f;

            awfulTower_ViewY[lane] = q * 375.0f * q + 650.0f;
        }
    }
    if (awfulTower_ShotY[lane] > -1000.0f && (awfulTower_ShotY[lane] < awfulTower_ViewY[lane] - 850.0f || awfulTower_ViewY[lane] + 850.0f < awfulTower_ShotY[lane])) {
        awfulTower_ShotY[lane] = -1000.0f;
        Hu3DModelAttrChange(awfulTower_StageObj->model[lane + 16], 4, 4);
    }
    D_800D54FC_main[lane][0] = awfulTower_ViewY[lane];
    D_800CDA7C_main[entry->pad] = savedHeld;
    D_800D5558_main[entry->pad] = savedPressed;
    D_800D1244_main[entry->pad] = savedButtons3;
    D_800CBB6E_main[entry->pad] = savedStickX;
    D_800D20A1_main[entry->pad] = savedStickY;
    D_800D056A_main[entry->pad] = savedStick2X;
    D_800D1382_main[entry->pad] = savedStick2Y;
    if (lane == 3) {
        awfulTower_FrameCount++;
        for (i = 0; i < 15; i++) {
            awfulTower_FloorMoveY[i] = -awfulTower_FloorY[i];
        }
        if (awfulTower_Winner == 5) {
            s32 best = -1;
            s32 who = -1;

            for (i = 0; i < 4; i++) {
                if (awfulTower_CurFloor[i] == 15 && awfulTower_TopX[i] <= awfulTower_PlayerObj[i]->trans.x) {
                    j = rand8() & 0xFF;
                    if (best < j) {
                        who = i;
                        best = j;
                    }
                }
            }
            if (who >= 0) {
                awfulTower_Winner = who;
                if (awfulTower_PlayerObj[awfulTower_Winner]->trans.x < 105.0) {
                    awfulTower_PlayerObj[awfulTower_Winner]->trans.x = 105.0f;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (awfulTower_CurFloor[i] == 15) {
                awfulTower_TopX[i] = awfulTower_PlayerObj[i]->trans.x;
            } else {
                awfulTower_TopX[i] = 1000.0f;
            }
        }
    }
}

// Set a model's animation time.
void awfulTower_ModelAnimTimeSet(s16 model, s16 value) {
    HmfModel *m = &HmfModelData[model];

    *(f32 *)&m->hmf->unk98->unk08 = value;
}
