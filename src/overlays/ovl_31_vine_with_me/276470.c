#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/gamework_data.h"
#include "game/hmflight.h"
#include "game/hmfman.h"
#include "game/object.h"
#include "game/pause.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "include_asm.h"
#include "vineWithMe.h"


void omCameraInit(u8 arg0);
void omCameraViewAddMulti(s32);

void HmfSprInit(s32);
s32 Hu3DMotionBake(s32, s32);
void Hu3DMotionBakeSet(s32, s32, s16);
void Hu3DMotionBakeKill(s32);
s16 HuCharTexAnimLoad(s16 model, s32 arg1, s16 arg2, s32 arg3);
void HuCharTexAnimStart(s16, s16, s16, s16);
s16 HuSprAnimDataLoad(s32);
s32 HuCharDataIdGet(s16, s16);

f32 atan2df(f32, f32);

f32 cosdf(f32);

f32 sindf(f32);

// esprite
extern D_800CD1DC_main_Struct *D_800CD1DC_main;

// pad
extern u16 D_800D5558_main[];

// save
s32 _CheckFlag(s32);

// unknown
extern u8 D_800CD280_main;
extern u16 D_800D530C_main;

extern Gfx *gMainGfxPos;


void vineWithMe_Setup(omObjData *obj);

void vineWithMe_Main(omObjData *obj);
void vineWithMe_ModelCreate(omObjData *obj);
void vineWithMe_DrawMain(omObjData *obj);
void vineWithMe_BackDraw(void);
void vineWithMe_BackGfxDraw(Gfx **gfxP, s32 unused1, s32 unused2);
void vineWithMe_Player0Init(omObjData *obj);
void vineWithMe_Player1Init(omObjData *obj);
void vineWithMe_PlayerCreate(omObjData *obj, s8 playerNo, s32 unused);
void vineWithMe_Player0Main(omObjData *obj);
void vineWithMe_Player1Main(omObjData *obj);
void vineWithMe_PlayerMain(omObjData *obj, s8 side, s8 playerNo);

static f32 vineWithMe_GrabAngle[2];
static f32 vineWithMe_FlySpeedX[2];
static f32 vineWithMe_FlySpeedY[2];
static f32 vineWithMe_PrevGrabX[2];
static f32 vineWithMe_PrevGrabY[2];
static f32 vineWithMe_FallPointX0[2];
static f32 vineWithMe_FallPointX1[2];
static f32 vineWithMe_FallPointX2[2];
static f32 vineWithMe_VineSegX[4][9][14]; // x step of each segment, by vine length, segment and time
static f32 vineWithMe_VineSegY[4][9][14];
static f32 vineWithMe_VineSegZ[4][9][14];
static f32 vineWithMe_VineSegAngle[4][9][14];
static f32 vineWithMe_VineSegRot[8][9][14];
static VineWithMeSwinger vineWithMe_SwingerData[2];
static VineWithMeSwinger *vineWithMe_Swinger[4];
static f32 vineWithMe_ProgressX[2]; // shown on the progress bar
static s8 vineWithMe_ProgressBlend[4];
static s32 vineWithMe_BackScrollStep[2];
static s32 vineWithMe_SeId;
static f32 vineWithMe_ViewScaleInv;
static u8 vineWithMe_Unused0[4]; // unused?
static s16 vineWithMe_AnimIds[17];
static omObjData *vineWithMe_SwingerObj[2];
static s8 vineWithMe_Winner;
static u8 vineWithMe_PlantAnimOfs[8];
static u8 vineWithMe_PlantKind[8];
static omObjData *vineWithMe_StageObj;
static s32 vineWithMe_BackTileNo[2];
static f32 vineWithMe_ViewCenterY;
static u8 vineWithMe_ExitTime;
static f32 vineWithMe_ViewCenterX;
static u16 vineWithMe_ExitF;
// Original sizes unknown; split to keep each array below the assembler's
// 0x10-byte minimum 8-byte alignment for common symbols.
static u8 vineWithMe_Unused1[0xC]; // unused?
static u8 vineWithMe_Unused2[8];   // unused?
static s32 vineWithMe_StateTime;
static u8 vineWithMe_Unused3[4]; // unused?
static f32 vineWithMe_BackScrollPos[2][4]; // scroll position of each background layer, per player
static s8 vineWithMe_LandedF[2];
static s16 vineWithMe_FallSoundF;
static f32 vineWithMe_ProgressNextX[2];
static f32 vineWithMe_ViewScale;
static f32 vineWithMe_ViewOfsX;
static f32 vineWithMe_CameraDropY;
static f32 vineWithMe_PlantX[8];
static s32 vineWithMe_PlantAnim[2];
static f32 vineWithMe_ViewOfsY;
static s16 vineWithMe_State;
static VineWithMeSprites vineWithMe_SprData;
static s32 vineWithMe_PrevStateTime;
static u8 vineWithMe_PlayerNo[8];
static u32 vineWithMe_PlantTime[8];

MgFlowData vineWithMe_FlowData = { 0 };

u32 vineWithMe_StateLength[] = { 102, 60, -1, -1, -1, -1, 300 };

u32 vineWithMe_IntroTime = 0;

// TODO: the following arrays work but trigger multiple warnings: "missing braces around initializer"
// Ideally we should use these and remove the u32 arrays below.
/*
Gfx vineWithMe_BackInitDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 320, 240),
    gsSPEndDisplayList()
};

Gfx vineWithMe_GfxInitDl[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsDPSetRenderMode(G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 320, 240),
    gsSPEndDisplayList()
};
*/

u32 vineWithMe_BackInitDl[] = {
    0xE7000000, 0x00000000, 0xE3000A01, 0x00000000, 0xFCFFFFFF, 0xFFFCF279, 0xE200001C, 0x00504240,
    0xE2001E01, 0x00000000, 0xE3000C00, 0x00000000, 0xE3001201, 0x00002000, 0xED000000, 0x005003C0,
    0xDF000000, 0x00000000
};

u32 vineWithMe_GfxInitDl[] = {
    0xE7000000, 0x00000000, 0xE3000A01, 0x00000000, 0xFCFFFFFF, 0xFFFCF279, 0xE200001C, 0x00552048,
    0xE2001E01, 0x00000000, 0xE3000C00, 0x00000000, 0xE3001201, 0x00002000, 0xED000000, 0x005003C0,
    0xDF000000, 0x00000000
};

u8 vineWithMe_BackFrameToggle = 0;

s8 vineWithMe_VineLengths[][6] = { // length of the 6 vines around each player
    { 6, 6, 5, 7, 5, 4 },
    { 6, 4, 6, 4, 5, 6 }
};

s8 vineWithMe_CurVine[] = { 0, 0, 0, 0 }; // which of the 6 the player is on
s8 vineWithMe_SwingPhase[] = { 1, 1, 0, 0 }; // see vineWithMe.h
s8 vineWithMe_VineSideToggle[] = { 0, 0, 0, 0 };
s8 vineWithMe_CourseVineLengths[] = { 6, 6, 5, 7, 5, 4, 7, 8, 7, 6, 5, 4, 5, 6, 7, 5, 0, 0, 0, 0, 0, 0, 0, 0 }; // vine lengths along the whole course
s8 vineWithMe_VinesPassed[] = { 0, 0, 0, 0 };
f32 vineWithMe_PlayerX[] = { 0.0f, 0.0f };
f32 vineWithMe_GrabX[] = { 0.0f, 0.0f };
f32 vineWithMe_GrabY[] = { 0.0f, 0.0f };
f32 vineWithMe_GrabLength[] = { 6.0f, 6.0f }; // how far down the vine the player is
f32 vineWithMe_FallTime[] = { 0.0f, 0.0f };
u8 vineWithMe_AimAssistF = 0;
f32 vineWithMe_ScrollSpeed[] = { 0.0f, 0.0f };
u8 vineWithMe_ButtonDelay[] = { 0, 0, 0, 0 };
u8 vineWithMe_HoldTime[] = { 0, 0, 0, 0 }; // frames on the current vine
s8 vineWithMe_VineHiddenF[] = { 0, 0, 0, 0, 0, 0, 0, 0 }; // by vine length minus 4, set after a win
u32 vineWithMe_SwingClock = 0; // shared frame counter for the vine swing

const s16 vineWithMe_PreloadChars[] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267,
    0x8268, 0x8269, 0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F,
    0x8270, 0x8271, 0x8272, 0x8273, 0x8274, 0x8275, 0x8276, 0x8277,
    0x8278, 0x8279, 0x0000, 0x0000
};

// Set up the two half-screen views, lights, objects and the minigame intro.
void vineWithMe_Init(void) {
    omObjData *stageObj;
    omObjData *viewObj;

    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    D_800CD280_main = 1;
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 120.0f);
    ScissorSet(1, 0.0f, 120.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 240.0f, 511.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 640.0f, 720.0f, 511.0f);
    Hu3DCamSetPerspective(0, 22.619865f, 1000.0f, 22000.0f);
    Hu3DCamSetPerspective(1, 22.619865f, 1000.0f, 22000.0f);
    HmfLightMaxSet(2);
    HmfLightDirSet(0, 0.0f, 0.0f, 90.0f);
    HmfLightColorSet(0, 0x90, 0x90, 0x90);
    HmfLightDirSet(1, 0.0f, 65.0f, 90.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    CenterM[0].x = 0.0f;
    CenterM[0].y = -300.0f;
    CenterM[0].z = 0.0f;
    CRotM[0].x = 0.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 3750.0f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = -270.0f;
    CenterM[1].z = 0.0f;
    CRotM[1].x = 0.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 3750.0f;
    omAddObj(0, 0, 0, -1, vineWithMe_Setup);
    stageObj = omAddObj(8, 23, 23, -1, vineWithMe_ModelCreate);
    vineWithMe_StageObj = stageObj;
    omSetStatBit(stageObj, 0xA0);
    vineWithMe_SwingerObj[0] = omAddObj(3, 26, 7, -1, vineWithMe_Player0Init);
    vineWithMe_SwingerObj[1] = omAddObj(3, 26, 7, -1, vineWithMe_Player1Init);
    viewObj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    viewObj->work[0] = 2;
    omSetStatBit(viewObj, 0xA0);
    GMesPreload(vineWithMe_PreloadChars, 1);
    WipeCreateIn(0xFF, 0x10);
    vineWithMe_FlowData.type = 4;
    vineWithMe_FlowData.openDelay = -1;
    vineWithMe_FlowData.timer = 5400;
    vineWithMe_FlowData.timeDisplay = 0;
    vineWithMe_FlowData.timerMode = 1;
    vineWithMe_FlowData.finishDelay = 60;
    vineWithMe_FlowData.closeDelay = 165;
    vineWithMe_FlowData.unk04 = 0;
    vineWithMe_FlowData.unk05 = 0;
    vineWithMe_FlowData.timeLimit = -1;
    MgFlowInit(&vineWithMe_FlowData);
}

// Reset the game state and put the two players on their sides.
void vineWithMe_Setup(omObjData *obj) {
    s32 i;

    vineWithMe_ExitF = 0;
    vineWithMe_State = 0;
    vineWithMe_PrevStateTime = 0;
    vineWithMe_StateTime = 0;
    vineWithMe_Winner = 0;
    vineWithMe_ExitTime = 0;
    vineWithMe_BackScrollPos[0][0] = vineWithMe_BackScrollPos[1][0] = 1000.0f;
    vineWithMe_BackScrollPos[0][1] = vineWithMe_BackScrollPos[1][1] = 700.0f;
    vineWithMe_BackScrollPos[0][2] = vineWithMe_BackScrollPos[1][2] = 0.0f;
    vineWithMe_BackScrollPos[0][3] = vineWithMe_BackScrollPos[1][3] = 450.0f;
    vineWithMe_BackTileNo[0] = vineWithMe_BackTileNo[1] = 0;
    vineWithMe_BackScrollStep[0] = vineWithMe_BackScrollStep[1] = 0;
    vineWithMe_ProgressX[0] = vineWithMe_ProgressX[1] = 0.0f;
    vineWithMe_ProgressNextX[0] = vineWithMe_ProgressNextX[1] = 0.0f;
    vineWithMe_ProgressBlend[0] = vineWithMe_ProgressBlend[1] = 0;
    vineWithMe_CameraDropY = 0.0f;
    vineWithMe_LandedF[0] = vineWithMe_LandedF[1] = 0;
    vineWithMe_ViewScaleInv = 1.0f;
    vineWithMe_ViewScale = 1.0f;
    vineWithMe_ViewCenterY = 0.5f;
    vineWithMe_ViewCenterX = 0.5f;
    vineWithMe_SeId = -1;
    for (i = 0; i < 2; i++) {
        vineWithMe_Swinger[i] = &vineWithMe_SwingerData[i];
        bzero(vineWithMe_Swinger[i], sizeof(VineWithMeSwinger));
    }
    vineWithMe_PlayerNo[0] = vineWithMe_PlayerNo[1] = 4;
    for (i = 0; i < 4; i++) {
        s32 group = GwPlayer[i].group;

        if (group < 2) {
            if (vineWithMe_PlayerNo[group] == 4) {
                vineWithMe_PlayerNo[group] = i;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        vineWithMe_Swinger[i]->order = i;
        vineWithMe_Swinger[i]->pad = GwPlayer[vineWithMe_PlayerNo[i]].pad;
        vineWithMe_Swinger[i]->chr = GwPlayer[vineWithMe_PlayerNo[i]].chr;
        vineWithMe_Swinger[i]->side = i;
        vineWithMe_Swinger[i]->cpuLevel = (GwPlayer[vineWithMe_PlayerNo[i]].stat & 1) ? GwPlayer[vineWithMe_PlayerNo[i]].cpu_difficulty : -1;
    }
    Hu3DHookFuncCreate(0, vineWithMe_BackGfxDraw, 2);
    obj->func = vineWithMe_Main;
}

// Runs the states; see the enum above.
void vineWithMe_Main(omObjData *obj) {
    s32 stateTime;
    u8 side;

    vineWithMe_PrevStateTime = vineWithMe_StateTime;
    vineWithMe_StateTime++;
    vineWithMe_FallSoundF = 0;
    CenterM[0].x = 0.0f;
    CenterM[0].y = -300.0f;
    CenterM[0].z = 0.0f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = -270.0f;
    CenterM[1].z = 0.0f;
    if (vineWithMe_StateTime >= vineWithMe_StateLength[vineWithMe_State]) {
        vineWithMe_StateTime = vineWithMe_StateTime - vineWithMe_StateLength[vineWithMe_State];
        vineWithMe_State++;
    }
    switch (vineWithMe_State) {
        case 1:
        case 5:
            break;
        case 0:
            if (vineWithMe_StateTime == 1 && vineWithMe_ExitF == 0 && D_800D530C_main == 0) {
                vineWithMe_SeId = HuAudFXPlay(0x495);
            }
            if (vineWithMe_StateTime == 28 && vineWithMe_ExitF == 0 && D_800D530C_main == 0) {
                HuAudSeqPlay(0x30);
            }
            if (vineWithMe_StateTime == 30) {
                MgFlowStateNext();
            }
            break;
        case 2:
            if (vineWithMe_FlowData.timer == 900) {
                GMesCreate(GMES_MES_TIMER, 0x1F, 0xA0, 0x18);
                vineWithMe_FlowData.timeDisplay = 2;
            }
            if (vineWithMe_Winner == 0) {
                break;
            }
            vineWithMe_State = 3;
            vineWithMe_StateTime = 0;
            /* fallthrough */
        case 3:
            if (vineWithMe_StateTime < vineWithMe_PrevStateTime) {
                MgFlowStateNext();
                vineWithMe_Winner--;
                vineWithMe_FlowData.resultType = 0;
                vineWithMe_FlowData.winner = vineWithMe_PlayerNo[vineWithMe_Winner];
            }
            if (vineWithMe_StateTime == 2 && vineWithMe_StateTime != vineWithMe_Winner) {
                MgFlowResultDelaySet(0x1E);
            }
            if (vineWithMe_StateTime == 15 && vineWithMe_SeId != -1) {
                HuAudFXFadeOut(vineWithMe_SeId, 0xF);
                vineWithMe_SeId = -1;
            }
            break;
        case 4:
            stateTime = vineWithMe_StateTime;
            if (stateTime == 1) {
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].pos.x = vineWithMe_SwingerObj[vineWithMe_Winner]->trans.x;
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].pos.y = vineWithMe_SwingerObj[vineWithMe_Winner]->trans.y;
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].pos.z = vineWithMe_SwingerObj[vineWithMe_Winner]->trans.z;
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].rot.x = vineWithMe_SwingerObj[vineWithMe_Winner]->rot.x;
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].rot.y = vineWithMe_SwingerObj[vineWithMe_Winner]->rot.y;
                HmfModelData[vineWithMe_SwingerObj[vineWithMe_Winner]->model[1]].rot.z = vineWithMe_SwingerObj[vineWithMe_Winner]->rot.z;
                Hu3DModelAttrChange(vineWithMe_SwingerObj[vineWithMe_Winner]->model[1], 4, 0);
                Hu3DModelAttrChange(vineWithMe_SwingerObj[vineWithMe_Winner]->model[0], 4, 4);
                GwPlayer[vineWithMe_PlayerNo[vineWithMe_Winner]].bonusCoin = 10;
                if (vineWithMe_LandedF[1 - vineWithMe_Winner] != 0) {
                    Hu3DMotionCopy(vineWithMe_SwingerObj[stateTime - vineWithMe_Winner]->model[0], vineWithMe_SwingerObj[stateTime - vineWithMe_Winner]->motion[6]);
                }
            }
            if (vineWithMe_StateTime == 30) {
                s32 chrMotionNos[] = { 0, 1, 2, 3, 4, 5, 6, 7 };

                HuCharTexAnimStart(vineWithMe_SwingerObj[vineWithMe_Winner]->model[1], 1, chrMotionNos[vineWithMe_Swinger[vineWithMe_Winner]->chr], vineWithMe_Swinger[vineWithMe_Winner]->unk08);
                Hu3DMotionCopy(vineWithMe_SwingerObj[vineWithMe_Winner]->model[1], vineWithMe_SwingerObj[vineWithMe_Winner]->motion[5]);
                CharVoicePlay(vineWithMe_Swinger[vineWithMe_Winner]->winMotion);
            }
            break;
    }
    MgFlowUpdate();
    switch (vineWithMe_State) {
        case 2:
            if (vineWithMe_Winner != 0 || MgFlowStateGet() != 3) {
                break;
            }
            vineWithMe_State = 3;
            vineWithMe_StateTime = 0;
            vineWithMe_Winner = 2;
            vineWithMe_FlowData.resultType = 4;
            vineWithMe_FlowData.finishDelay = 90;
            vineWithMe_FlowData.closeDelay = 144;
            /* fallthrough */
        case 3:
            if (MgFlowStateGet() == 4) {
                vineWithMe_State = (vineWithMe_Winner == 2) ? 5 : 4;
                vineWithMe_StateTime = 0;
            }
            break;
        case 4:
        case 5:
            if (MgFlowStateGet() != 5) {
                break;
            }
            vineWithMe_State = 6;
            vineWithMe_StateTime = 0;
            /* fallthrough */
        case 6:
            if (vineWithMe_StateTime < vineWithMe_PrevStateTime) {
                WipeCreateOut(0, 0x14);
            } else if (vineWithMe_StateTime >= 32) {
                vineWithMe_ExitF = 1;
            }
            break;
    }
    // TODO: why 2U?
    if (_CheckFlag(0xF) && D_800D530C_main == 0 && vineWithMe_ExitTime == 0 && vineWithMe_State == (u32)VW_STATE_PLAY) {
        for (side = 0; side < 2; side++) {
            if (vineWithMe_Swinger[side]->cpuLevel == -1 && (D_800D5558_main[vineWithMe_Swinger[side]->pad] & 0x10)) {
                vineWithMe_ExitTime = 1;
            }
        }
    }
    if (vineWithMe_ExitF == 0 && D_800D530C_main == 0 && vineWithMe_ExitTime == 0) {
        return;
    }
    if (D_800D530C_main != 0 && vineWithMe_ExitTime == 0) {
        vineWithMe_ExitTime = 1;
    }
    if (vineWithMe_ExitTime != 0) {
        if (vineWithMe_ExitTime == 1) {
            WipeCreateOut(0, 0x14);
            HuAudSeqFadeOut(0x14);
            HuAudFXFadeOutAll(0x14);
        }
        vineWithMe_ExitTime++;
        if (vineWithMe_ExitTime < 25) {
            return;
        }
    }
    HuAudSeqFadeOut(0x1E);
    Hu3DMotionBakeKill(vineWithMe_PlantAnim[0]);
    Hu3DMotionBakeKill(vineWithMe_PlantAnim[1]);
    omOvlReturnEx(1);
}

// Load the jungle, vines and sprites.
void vineWithMe_ModelCreate(omObjData *obj) {
    s32 animFiles[] = {
        0x0052000D,
        0x0052000C,
        0x00520009,
        0x0052000A,
        0x0052000B,
        0x0052000E,
        0x00210008,
        0x00210009,
        0x0021000A,
        0x0021000B,
        0x0021000C,
        0x0021000D,
        0x0021000E,
        0x0021000F,
        0x0052000F,
        0x00520010,
        0x00520011
    };
    s16 i;

    for (i = 0; i < 17; i++) {
        vineWithMe_AnimIds[i] = espFileLoad(animFiles[i]);
        vineWithMe_SprData.sprites[i] = InitEspriteSlot(vineWithMe_AnimIds[i], 0, 0);
        espDispOff(vineWithMe_SprData.sprites[i]);
    }
    obj->model[0] = ModelRead3(0x520008, 0x23D);
    Hu3DModelCameraSet(obj->model[0], 1);
    omSetTra(obj, 1950.0f, 172.0f, 0.0f);
    omSetSca(obj, 1.0f, 0.594f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 5.0f);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelCameraSet(obj->model[1], 2);
    Hu3DModelPosSet(obj->model[1], 1950.0f, 172.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 0.594f, 0.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 5.0f);
    obj->model[6] = ModelRead3(8, 0xA3D);
    Hu3DModelCameraSet(obj->model[6], 1);
    Hu3DModelPosSet(obj->model[6], 300.0f, -350.0f, 0.0f);
    obj->model[7] = Hu3DModelLink(obj->model[6]);
    Hu3DModelCameraSet(obj->model[7], 2);
    Hu3DModelPosSet(obj->model[7], 300.0f, -350.0f, 0.0f);
    obj->model[10] = ModelRead3(0x520007, 0x23D);
    Hu3DModelCameraSet(obj->model[10], 1);
    Hu3DModelPosSet(obj->model[10], 475.0f, -370.0f, 0.0f);
    obj->model[11] = Hu3DModelLink(obj->model[10]);
    Hu3DModelCameraSet(obj->model[11], 2);
    Hu3DModelPosSet(obj->model[11], 475.0f, -370.0f, 0.0f);
    obj->model[2] = ModelRead3(0x520001, 0x619);
    Hu3DModelCameraSet(obj->model[2], 1);
    Hu3DModelPosSet(vineWithMe_StageObj->model[2], 375.0f, -375.0f, -250.0f);
    Hu3DModelScaleSet(vineWithMe_StageObj->model[2], 1.4375f, 1.4375f, 1.0f);
    obj->model[3] = Hu3DModelLink(obj->model[2]);
    Hu3DModelCameraSet(obj->model[3], 2);
    Hu3DModelPosSet(obj->model[3], 375.0f, -375.0f, -250.0f);
    Hu3DModelScaleSet(obj->model[3], 1.4375f, 1.4375f, 1.0f);
    obj->model[8] = ModelRead3(0x520006, 0x23D);
    Hu3DModelCameraSet(obj->model[8], 1);
    Hu3DModelPosSet(obj->model[8], 475.0f, -300.0f, 0.0f);
    obj->model[9] = Hu3DModelLink(obj->model[8]);
    Hu3DModelCameraSet(obj->model[9], 2);
    Hu3DModelPosSet(obj->model[9], 475.0f, -300.0f, 0.0f);
    obj->model[4] = ModelRead3(0x520002, 0x49D);
    Hu3DModelPosSet(obj->model[4], 325.0f, -650.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[4], 0.5f, 0.5f, 1.0f);
    Hu3DMotionAttrChange(obj->model[4], 3, 0);
    Hu3DModelCameraSet(obj->model[4], 1);
    obj->model[5] = Hu3DModelLink(obj->model[4]);
    Hu3DModelPosSet(obj->model[5], 325.0f, -650.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[5], 0.5f, 0.5f, 1.0f);
    Hu3DMotionAttrChange(obj->model[5], 3, 0);
    Hu3DModelCameraSet(obj->model[5], 2);
    for (i = 0; i < 8; i++) {
        vineWithMe_PlantTime[i] = 90;
        vineWithMe_SprData.plantSide[i] = 0;
        obj->model[12 + i] = ModelRead3(0x520003, 0x6BD);
        Hu3DModelRotSet(obj->model[12 + i], 0.0f, 0.0f, 0.0f);
        Hu3DMotionAttrChange(obj->model[12 + i], 2, 2);
        Hu3DModelCameraSet(obj->model[12 + i], 0);
        Hu3DMotionClear(obj->model[12 + i]);
    }
    for (i = 0; i < 2; i++) {
        s32 modelFiles[] = { 4, 5 };

        MotionRead(obj, i, modelFiles[i] | 0x520000);
        Hu3DMotionCopy(obj->model[12 + i], obj->motion[i]);
        vineWithMe_PlantAnim[i] = Hu3DMotionBake(obj->model[12 + i], 2);
        Hu3DModelKill(obj->motion[i]);
    }
    for (i = 0; i < 8; i++) {
        Hu3DMotionCopy(obj->model[12 + i], obj->motion[0]);
    }
    obj->func = vineWithMe_DrawMain;
}

// Stage object update: after a win, zoom the two half views toward the winner; draw the background;
// play the intro, in which a giant Piranha Plant (models 8 and 9 the upper jaw, 10 and 11 the lower
// jaw and stem) rises, bites the branch the swingers stood on (2 and 3) and pulls it down; and
// animate the Piranha Plants that come up where a swinger fell. (TODO from the matching work: it
// does not match with -Wa,--vr4300mul-off.)
void vineWithMe_DrawMain(omObjData *obj) {
    f32 bottom;
    f32 viewportX;
    f32 viewportY;
    f32 sinkY;
    f32 t;
    f32 viewportH;
    f32 viewportW;
    f32 top;
    f32 right;
    f32 left;
    f32 upperJawY;
    f32 lowerJawY;
    s32 animFrame;
    s32 animTime;
    s32 plantTime;
    s32 i;

    if (vineWithMe_State == VW_STATE_WIN && vineWithMe_StateTime < 0x1F) {
        vineWithMe_ViewScale = (1.0f - vineWithMe_StateTime / 30.0f) * 1.0 + (vineWithMe_StateTime / 30.0f) * 2.375;
        vineWithMe_ViewCenterX = (1.0f - vineWithMe_StateTime / 30.0f) * 0.5 + (vineWithMe_StateTime / 30.0f) * 0.77200000000000002;
        vineWithMe_ViewCenterY = (1.0f - vineWithMe_StateTime / 30.0f) * 0.5 + (vineWithMe_StateTime / 30.0f) * (vineWithMe_Winner != 0 ? 0.780000000000000027 : 0.220000000000000001);
        viewportW = vineWithMe_ViewScale * 320.0f * 2.0f;
        viewportH = vineWithMe_ViewScale * 240.0f * 2.0f;
        left = -vineWithMe_ViewCenterX * vineWithMe_ViewScale + 0.5;
        top = -vineWithMe_ViewCenterY * vineWithMe_ViewScale + 0.5;
        right = left + vineWithMe_ViewScale * 1.0;
        bottom = top + vineWithMe_ViewScale * 0.5;
        viewportX = left + vineWithMe_ViewScale * 0.5;
        viewportY = top + vineWithMe_ViewScale * 0.25;
        left = (left < 0.0) ? 0.0f : (left > 1.0) ? 1.0f
                                                           : left;
        top = (top < 0.0) ? 0.0f : (top > 1.0) ? 1.0f
                                                           : top;
        right = (right < 0.0) ? 0.0f : (right > 1.0) ? 1.0f
                                                           : right;
        bottom = (bottom < 0.0) ? 0.0f : (bottom > 1.0) ? 1.0f
                                                              : bottom;
        left *= 320.0f;
        top *= 240.0f;
        right *= 320.0f;
        bottom *= 240.0f;
        viewportX *= 1280.0f;
        viewportY *= 960.0f;
        ScissorSet(0, left, top, right, bottom);
        ViewportSet(0, viewportW, viewportH, 511.0f, viewportX, viewportY, 511.0f);
        left = -vineWithMe_ViewCenterX * vineWithMe_ViewScale + 0.5;
        top = -vineWithMe_ViewCenterY * vineWithMe_ViewScale + 0.5;
        right = left + vineWithMe_ViewScale * 1.0;
        bottom = top + vineWithMe_ViewScale * 1.0;
        viewportX = left + vineWithMe_ViewScale * 0.5;
        viewportY = top + vineWithMe_ViewScale * 0.75;
        top += vineWithMe_ViewScale * 0.5;
        left = (left < 0.0) ? 0.0f : (left > 1.0) ? 1.0f
                                                           : left;
        top = (top < 0.0) ? 0.0f : (top > 1.0) ? 1.0f
                                                           : top;
        right = (right < 0.0) ? 0.0f : (right > 1.0) ? 1.0f
                                                           : right;
        bottom = (bottom < 0.0) ? 0.0f : (bottom > 1.0) ? 1.0f
                                                              : bottom;
        left *= 320.0f;
        top *= 240.0f;
        right *= 320.0f;
        bottom *= 240.0f;
        viewportX *= 1280.0f;
        viewportY *= 960.0f;
        ScissorSet(1, left, top, right, bottom);
        ViewportSet(1, viewportW, viewportH, 511.0f, viewportX, viewportY, 511.0f);
    }
    vineWithMe_ViewScaleInv = 1.0f / vineWithMe_ViewScale;
    vineWithMe_ViewOfsX = (-vineWithMe_ViewCenterX * vineWithMe_ViewScale + 0.5) * 320.0 * 4.0;
    vineWithMe_ViewOfsY = (-vineWithMe_ViewCenterY * vineWithMe_ViewScale + 0.5) * 240.0 * 4.0;
    vineWithMe_BackDraw();
    if (omPauseChk() != 0) {
        return;
    }
    upperJawY = -300.0f;
    lowerJawY = -375.0f;
    if (vineWithMe_State == VW_STATE_INTRO && vineWithMe_StateTime == 90) {
        vineWithMe_IntroTime++;
    }
    if (vineWithMe_IntroTime != 0 && vineWithMe_IntroTime < 120) {
        HmfModelData[obj->model[8]].pos.x = HmfModelData[obj->model[10]].pos.x =
            HmfModelData[obj->model[9]].pos.x = HmfModelData[obj->model[11]].pos.x =
                HmfModelData[obj->model[4]].pos.x = HmfModelData[obj->model[5]].pos.x = 375.0f;
        HmfModelData[obj->model[6]].pos.x = HmfModelData[obj->model[7]].pos.x = 300.0f;
        if (vineWithMe_IntroTime == 1) {
            Hu3DModelAttrChange(obj->model[8], 4, 0);
            Hu3DModelAttrChange(obj->model[9], 4, 0);
            Hu3DModelAttrChange(obj->model[10], 4, 0);
            Hu3DModelAttrChange(obj->model[11], 4, 0);
        }
        if (vineWithMe_IntroTime == 4) {
            Hu3DMotionTimeSet(obj->model[4], 0.0f);
            Hu3DMotionTimeSet(obj->model[5], 0.0f);
            Hu3DModelAttrChange(obj->model[4], 4, 0);
            Hu3DModelAttrChange(obj->model[5], 4, 0);
            Hu3DModelTaskModeSet(vineWithMe_SwingerObj[0]->model[0], 0x400);
            Hu3DModelTaskModeSet(vineWithMe_SwingerObj[1]->model[0], 0x400);
        }
        if (vineWithMe_IntroTime != 0 && vineWithMe_IntroTime < 0xE) {
            t = 1.0 - vineWithMe_IntroTime / 13.0f;
            t = 1.0f - t * t;
            lowerJawY = t * 600.0 + -975.0;
            Hu3DModelPosSet(obj->model[10], 375.0f, lowerJawY, 0.0f);
            Hu3DModelPosSet(obj->model[11], 375.0f, lowerJawY, 0.0f);
            if (vineWithMe_IntroTime != 0 && vineWithMe_IntroTime < 0xE) {
                t = 1.0 - vineWithMe_IntroTime / 13.0f;
                t = 1.0f - t * t;
                upperJawY = t * 700.0 + -1000.0;
                Hu3DModelPosSet(obj->model[8], 375.0f, upperJawY, 0.0f);
                Hu3DModelPosSet(obj->model[9], 375.0f, upperJawY, 0.0f);
            }
        }
        if (vineWithMe_IntroTime >= 12 && vineWithMe_IntroTime < 21) {
            f32 upperJawBounce[9] = { 80.0f, 90.0f, 110.0f, 110.0f, -20.0f, -10.0f, -20.0f, -15.0f, -20.0f };
            f32 lowerJawBounce[9] = { -5.0f, -15.0f, -35.0f, -35.0f, -20.0f, -10.0f, -20.0f, -15.0f, -20.0f };
            f32 cameraBounce[9] = { 0.0f, 0.0f, 0.0f, 0.0f, -31.0f, -20.0f, -31.0f, -25.0f, -31.0f };

            Hu3DModelPosSet(obj->model[8], 375.0f, upperJawY - 75.0 + upperJawBounce[vineWithMe_IntroTime - 12], 0.0f);
            Hu3DModelPosSet(obj->model[9], 375.0f, upperJawY - 75.0 + upperJawBounce[vineWithMe_IntroTime - 12], 0.0f);
            Hu3DModelPosSet(obj->model[10], 375.0f, lowerJawY + lowerJawBounce[vineWithMe_IntroTime - 12], 0.0f);
            Hu3DModelPosSet(obj->model[11], 375.0f, lowerJawY + lowerJawBounce[vineWithMe_IntroTime - 12], 0.0f);
            vineWithMe_CameraDropY = cameraBounce[vineWithMe_IntroTime - 12];
            HmfModelData[obj->model[2]].pos.y += ((vineWithMe_CameraDropY + 0.75) / 15.0) * 16.0;
            HmfModelData[obj->model[3]].pos.y += ((vineWithMe_CameraDropY + 0.75) / 15.0) * 16.0;
        }
        if (vineWithMe_IntroTime == 16) {
            Hu3DMotionTimeSet(obj->model[6], 0.0f);
            Hu3DModelAttrChange(obj->model[6], 4, 0);
            Hu3DModelAttrChange(obj->model[7], 4, 0);
            Hu3DModelTaskModeSet(obj->model[2], 0);
            Hu3DModelTaskModeSet(obj->model[3], 0);
            Hu3DModelTaskModeSet(obj->model[10], 0);
            Hu3DModelTaskModeSet(obj->model[11], 0);
            HuAudFXPlay(0x491);
            omVibrate(vineWithMe_PlayerNo[0], 2, 2, 0x14);
            omVibrate(vineWithMe_PlayerNo[1], 2, 2, 0x14);
        }
        if (vineWithMe_IntroTime >= 21 && vineWithMe_IntroTime < 46) {
            vineWithMe_CameraDropY = -31.25f;
            HmfModelData[obj->model[2]].pos.y += -33.3333333333333357;
            HmfModelData[obj->model[3]].pos.y += -33.3333333333333357;
        }
        if (vineWithMe_IntroTime >= 46 && vineWithMe_IntroTime < 86) {
            t = (vineWithMe_IntroTime - 45) / 40.0;
            t = t * t * 0.75 + t * 0.25;
            Hu3DModelPosSet(obj->model[8], 375.0f, sinkY = -395.0 - t * 600.0, 0.0f);
            Hu3DModelPosSet(obj->model[9], 375.0f, sinkY, 0.0f);
            Hu3DModelPosSet(obj->model[10], 375.0f, sinkY, 0.0f);
            Hu3DModelPosSet(obj->model[11], 375.0f, sinkY, 0.0f);
            vineWithMe_CameraDropY = -30.0 - t * 600.0;
            HmfModelData[obj->model[2]].pos.y += (vineWithMe_CameraDropY / 15.0) * 16.0;
            HmfModelData[obj->model[3]].pos.y += (vineWithMe_CameraDropY / 15.0) * 16.0;
        }
        if (vineWithMe_IntroTime == 86) {
            Hu3DModelAttrChange(obj->model[8], 4, 4);
            Hu3DModelAttrChange(obj->model[9], 4, 4);
            Hu3DModelAttrChange(obj->model[10], 4, 4);
            Hu3DModelAttrChange(obj->model[11], 4, 4);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            Hu3DModelAttrChange(obj->model[3], 4, 4);
        }
        if (++vineWithMe_IntroTime == 120) {
            Hu3DModelAttrChange(obj->model[4], 4, 4);
            Hu3DModelAttrChange(obj->model[6], 4, 4);
            Hu3DModelAttrChange(obj->model[7], 4, 4);
        }
        HmfModelData[obj->model[8]].pos.x -= vineWithMe_ProgressBlend[2] * 450.0;
        HmfModelData[obj->model[10]].pos.x -= vineWithMe_ProgressBlend[2] * 450.0;
        HmfModelData[obj->model[9]].pos.x -= vineWithMe_ProgressBlend[3] * 450.0;
        HmfModelData[obj->model[11]].pos.x -= vineWithMe_ProgressBlend[3] * 450.0;
        HmfModelData[obj->model[6]].pos.x -= vineWithMe_ProgressBlend[2] * 450.0;
        HmfModelData[obj->model[7]].pos.x -= vineWithMe_ProgressBlend[3] * 450.0;
        HmfModelData[obj->model[4]].pos.x -= vineWithMe_ProgressBlend[2] * 450.0;
        HmfModelData[obj->model[5]].pos.x -= vineWithMe_ProgressBlend[3] * 450.0;
    }
    for (i = 0; i < 8; i++) {
        plantTime = vineWithMe_PlantTime[i];
        if (plantTime == 30) {
            Hu3DModelPosSet(obj->model[12 + i], vineWithMe_PlantX[i], -840.0 - vineWithMe_SprData.plantSide[i] * 30.0, 0.0f);
            Hu3DModelRotSet(obj->model[12 + i], 0.0f, ((rand8() & 0xFF) / 256.0) * 96.0 - 48.0 + ((vineWithMe_PlantKind[i] + 1) % 3 - 1) * 0.0, 0.0f);
            Hu3DMotionBakeSet(obj->model[12 + i], vineWithMe_PlantAnim[vineWithMe_PlantKind[i] == 3], 0);
            Hu3DMotionAttrChange(obj->model[12 + i], 2, 2);
            Hu3DModelAttrChange(obj->model[12 + i], 4, 0);
            Hu3DModelCameraSet(obj->model[12 + i], vineWithMe_SprData.plantSide[i] != 0 ? 2 : 1);
        } else if (plantTime == 89) {
            Hu3DModelAttrChange(obj->model[12 + i], 4, 4);
        } else if (plantTime >= 31 && plantTime < 36) {
            Hu3DModelPosSet(obj->model[12 + i], vineWithMe_PlantX[i], -840.0 - vineWithMe_SprData.plantSide[i] * 30.0 + (plantTime - 0x1E) * 40.0, 0.0f);
        } else if (plantTime >= 79) {
            Hu3DModelPosSet(obj->model[12 + i], vineWithMe_PlantX[i], -640.0 - vineWithMe_SprData.plantSide[i] * 30.0 - (plantTime - 79.0) * (plantTime - 79.0) - (plantTime - 0x4F) * 10.0, 0.0f);
        } else {
            Hu3DModelPosSet(obj->model[12 + i], vineWithMe_PlantX[i], -640.0 - vineWithMe_SprData.plantSide[i] * 30.0, 0.0f);
            Hu3DMotionTimeSet(obj->model[12 + i], plantTime - 30.0);
        }
        if (plantTime >= 31 && plantTime < 89) {
            animTime = (plantTime - 30 + vineWithMe_PlantAnimOfs[i] / 2) * 2;
            if (vineWithMe_PlantKind[i] == 3) {
                animFrame = animTime / 60;
                animFrame = animTime - animFrame * 60;
            } else {
                animFrame = animTime / 74;
                animFrame = animTime - animFrame * 74;
            }
            Hu3DMotionBakeSet(obj->model[12 + i], vineWithMe_PlantAnim[vineWithMe_PlantKind[i] == 3], animFrame);
            if (vineWithMe_PlantKind[i] != 3 && vineWithMe_FallSoundF == 0) {
                if (animFrame == 18 || animFrame == 38 || animFrame == 58) {
                    HuAudFXPlay(0x494);
                }
            }
        }
        vineWithMe_PlantTime[i] += (vineWithMe_PlantTime[i] < 90);
    }
    vineWithMe_ProgressBlend[0] -= (vineWithMe_ProgressBlend[0] > 0);
    vineWithMe_ProgressBlend[1] -= (vineWithMe_ProgressBlend[1] > 0);
}

// https://decomp.me/scratch/mEGSE
typedef struct {
    s32 v[4];
} VwTblI;
typedef struct {
    f32 v[4];
} VwTblF;
typedef struct {
    f32 v[2][4];
} VwTblOff;
void *memset(void *, int, unsigned int);

#define VW_X(e) ((s32)((e) * vineWithMe_ViewScale + vineWithMe_ViewOfsX))
#define VW_Y(e) ((s32)((e) * vineWithMe_ViewScale + vineWithMe_ViewOfsY))
#define VW_SC ((s32)(vineWithMe_ViewScaleInv * 1024.0f))

// Draw the background of both halves.
void vineWithMe_BackDraw(void) {
    VwTblI layerWidth = { { 150, 150, 150, 80 } };
    VwTblI layerHeight = { { 100, 100, 119, 119 } };
    VwTblI layerPeriod = { { 150, 150, 150, 144 } };
    VwTblI scrollNo = { { 0, 0, 1, 2 } };
    VwTblI layerY = { { 19, 19, 0, 0 } };
    VwTblI stripHeight = { { 12, 12, 12, 15 } };
    VwTblI stripNum = { { 9, 9, 10, 8 } };
    s32 endTile[2] = { 0 };
    VwTblOff layerX = { { { 0.0f, 0.0f, 0.0f, 12.0f }, { 0.0f, 0.0f, 0.0f, 12.0f } } };
    VwTblF scrollRate = { { 0.05f, 0.05f, 0.1f, 0.16f } };
    VwTblI layerSprite = { { 2, 4, 1, 0 } };
    HuSprite *sp;
    s16 *spriteId;
    HuSprite_Unk84_Unk00_Struct *img;
    s16 i;
    s16 n;
    s16 r;
    s16 j;
    s16 k;
    s32 stripTop;
    s32 stripBottom;
    s32 v;
    s32 s0;
    s32 dsdx;
    s32 x;
    s16 *tbl;
    s32 d;
    s32 *pa;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            if (i != 1) {
                if (vineWithMe_BackScrollPos[j][scrollNo.v[i]] > (f32)layerPeriod.v[i] / scrollRate.v[i]) {
                    vineWithMe_BackScrollPos[j][scrollNo.v[i]] -= (f32)layerPeriod.v[i] / scrollRate.v[i];
                    vineWithMe_BackTileNo[j] += (i == 3);
                    vineWithMe_BackScrollStep[j] += (i == 0);
                }
                if (vineWithMe_BackScrollPos[j][scrollNo.v[i]] < 0.0) {
                    vineWithMe_BackScrollPos[j][scrollNo.v[i]] += (f32)layerPeriod.v[i] / scrollRate.v[i];
                    vineWithMe_BackTileNo[j] -= (i == 3);
                    vineWithMe_BackScrollStep[j] -= (i == 0);
                }
            }
            layerX.v[j][i] -= vineWithMe_BackScrollPos[j][scrollNo.v[i]] * scrollRate.v[i];
        }
    }
    gSPDisplayList(gMainGfxPos++, vineWithMe_BackInitDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    for (i = 0, n = 0; i < 4; n++, i++) {
        tbl = vineWithMe_SprData.sprites;
        if (i != 0 || n != 1) {
            spriteId = &tbl[layerSprite.v[i]];
        } else {
            spriteId = &tbl[3];
        }
        sp = HuSprGet(D_800CD1DC_main[*spriteId].unk04, 0);
        img = &sp->unk_84->unk00[sp->unk_90];
        if (i != 20) {
            gDPLoadTLUT_pal256(gMainGfxPos++, sp->unk_84->unk0C);
        } else {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, sp->unk_84->unk0C);
        }
        for (r = 0; r < stripNum.v[i]; r++) {
            if (i != 20) {
                gDPLoadTextureTile(gMainGfxPos++, img->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, layerWidth.v[i], 0, 0, r * stripHeight.v[i], layerWidth.v[i], r * stripHeight.v[i] + stripHeight.v[i], 0,
                                   G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureTile_4b(gMainGfxPos++, img->unk00, G_IM_FMT_CI, layerWidth.v[i], 0, 0, r * stripHeight.v[i], layerWidth.v[i], r * stripHeight.v[i] + stripHeight.v[i], 0,
                                      G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            for (j = 0; j < 2; j++) {
                stripTop = r * stripHeight.v[i];
                if (layerHeight.v[i] < stripTop) {
                    continue;
                }
                stripBottom = stripTop + stripHeight.v[i] + 1;
                stripBottom = (stripBottom > layerHeight.v[i]) ? layerHeight.v[i] : stripBottom;
                for (k = 0; k < 4; k++) {
                    if (i == 0 && k + vineWithMe_BackScrollStep[j] >= 3) {
                        v = 0; // does nothing: keeps the second i == 0 test from being merged into this one
                        continue;
                    }
                    if (i == 0 && !((k + n + vineWithMe_BackScrollStep[j] + 16) & 1)) {
                        continue;
                    }
                    if (i == 1 && k + vineWithMe_BackScrollStep[j] < 3) {
                        continue;
                    }
                    if (i == 3) {
                        v = k + vineWithMe_BackTileNo[j];
                        if (v == 0 || v == 8) {
                            endTile[j] = v = (v == 8) ? 2 : 1;
                            continue;
                        }
                    }
                    if (VW_X(k * layerPeriod.v[i] * 4 + (s32)(layerX.v[j][i] * 4.0f)) < 0xA00 &&
                        VW_Y((stripTop + layerY.v[i] + j * 0x79) * 4) < 0x780) {
                        gSPScisTextureRectangle(gMainGfxPos++,
                                                VW_X(k * layerPeriod.v[i] * 4 + (s32)(layerX.v[j][i] * 4.0f)),
                                                VW_Y((stripTop + layerY.v[i] + j * 0x79) * 4),
                                                VW_X((k * layerPeriod.v[i] + layerWidth.v[i]) * 4 + (s32)(layerX.v[j][i] * 4.0f)),
                                                VW_Y((stripBottom + layerY.v[i] + j * 0x79) * 4),
                                                0, 0, (r * stripHeight.v[i]) << 5, VW_SC, VW_SC);
                    }
                }
            }
        }
        if (i == 0 && n == 0) {
            i--;
        } else if (i == 1) {
            gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
            gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
        }
    }
    if (endTile[0] != 0 || endTile[1] != 0) {
        i = 3;
        sp = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[14]].unk04, 0);
        img = &sp->unk_84->unk00[sp->unk_90];
        gDPLoadTLUT_pal256(gMainGfxPos++, sp->unk_84->unk0C);
        for (r = 0; r < stripNum.v[i]; r++) {
            gDPLoadTextureTile(gMainGfxPos++, img->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 54, 0, 0, r * stripHeight.v[i], 54, r * stripHeight.v[i] + stripHeight.v[i], 0,
                               G_TX_MIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            for (j = 0; j < 2; j++) {
                stripTop = r * stripHeight.v[i];
                if (layerHeight.v[i] < stripTop) {
                    continue;
                }
                stripBottom = stripTop + stripHeight.v[i] + 1;
                stripBottom = (stripBottom > layerHeight.v[i]) ? layerHeight.v[i] : stripBottom;
                for (k = 0; k < 4; k++) {
                    if (vineWithMe_BackTileNo[j] + k == 0 || vineWithMe_BackTileNo[j] + k == 8) {
                        s0 = 0x36, dsdx = (endTile[j] == 1) ? (s0 = 0, 0x400) : -0x400;
#define VW_FX (k * layerPeriod.v[i] + 10 - (endTile[j] == 1 ? 12 : 0))
                        if (VW_X(VW_FX * 4 + (s32)(layerX.v[j][i] * 4.0f)) < 0xA00 &&
                            VW_Y((stripTop + layerY.v[i] + j * 0x7D - 2) * 4) < 0x780) {
                            gSPScisTextureRectangle(gMainGfxPos++,
                                                    VW_X((VW_FX + (endTile[j] == 1 ? 0 : 1)) * 4 + (s32)(layerX.v[j][i] * 4.0f)),
                                                    VW_Y((stripTop + layerY.v[i] + j * 0x7D - 2) * 4),
                                                    VW_X((VW_FX + (endTile[j] != 1 ? 0x37 : 0x36)) * 4 + (s32)(layerX.v[j][i] * 4.0f)),
                                                    VW_Y((stripBottom + layerY.v[i] + j * 0x7D - 2) * 4),
                                                    0, s0 << 5, (r * stripHeight.v[i]) << 5, (s32)(dsdx * vineWithMe_ViewScaleInv), VW_SC);
                        }
#undef VW_FX
                    }
                }
            }
        }
    }
    if (vineWithMe_State < 3 || vineWithMe_Winner >= 2) {
        sp = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[15]].unk04, 0);
        img = &sp->unk_84->unk00[sp->unk_90];
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
        i = 3;
        for (r = 0; r < 4; r++) {
            gDPLoadTextureTile(gMainGfxPos++, img->unk00, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 0, 0, r * 8, 64, r * 8 + 8 + (r != 3 ? 1 : 0), 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            d = -2;
            for (j = 0; j < 2; j++) {
                s16 c;
                if (vineWithMe_BackTileNo[j] < 5) {
                    continue;
                }
                x = ((-vineWithMe_BackTileNo[j] + 7) * layerPeriod.v[i] + 0x79) * 4 + (s32)(layerX.v[j][i] * 4.0);
                c = 0x39;
                if (VW_X(x) < 0xA00 && VW_Y((c + j * 0x7D + (d + r * 8)) * 4) < 0x780) {
                    gSPScisTextureRectangle(gMainGfxPos++,
                                            VW_X(x),
                                            VW_Y((c + j * 0x7D + (d + r * 8)) * 4),
                                            VW_X(x + 0xFC),
                                            VW_Y((c + j * 0x7D + (d + r * 8) + 7 + (r != 3 ? 1 : 0)) * 4),
                                            0, 0, r << 8, (s16)VW_SC, (s16)VW_SC);
                }
            }
        }
    }
}

// Draw the scrolling jungle background, each player's face on the progress line and the picture at
// the goal. (TODO from the matching work: it only matches with -Wa,--vr4300mul-off.)
void vineWithMe_BackGfxDraw(Gfx **gfxP, s32 unused1, s32 unused2) {
    f32 backX[2];
    s16 side;
    s16 col;
    s16 row;
    s16 half;
    s32 goalX;
    s32 faceX;
    s32 stripEnd;
    s32 halfNo;
    s32 texRight;
    HuSprite_Unk84_Unk00_Struct *tex;
    HuSprite_Unk84_Unk00_Struct *faceTex;
    HuSprite *spr;
    s32 texX;

    vineWithMe_BackFrameToggle = (vineWithMe_BackFrameToggle == 0);
    if (vineWithMe_BackFrameToggle != 0) {
        return;
    }
    gSPDisplayList(gMainGfxPos++, vineWithMe_GfxInitDl);
    gDPSetTextureLUT(gMainGfxPos++, G_TT_RGBA16);
    spr = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[16]].unk04, 0);
    tex = &spr->unk_84->unk00[spr->unk_90];
    gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_TEX_EDGE, G_RM_AA_TEX_EDGE2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
    for (side = 0; side < 2; side++) {
        if (vineWithMe_BackScrollPos[side][3] > 720.0) {
            vineWithMe_BackScrollPos[side][3] -= 654.5454545454545;
        }
        if (vineWithMe_BackScrollPos[side][3] < 0.0) {
            vineWithMe_BackScrollPos[side][3] += 654.5454545454545;
        }
        backX[side] = -vineWithMe_BackScrollPos[side][3] * 0.22;
    }
    for (row = 0; row < 3; row++) {
        s32 stripH = 15;

        gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 124, 0, 0, row * stripH, 124, row * stripH + 15, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        for (half = 0; half < 2; half++) {
            s32 stripY = row * stripH;

            if (stripY >= 0x1D) {
                continue;
            }
            stripEnd = stripY + stripH + 1;
            for (col = 0; col < 4; col++) {
                s32 colX = col * 0x24 * 4;

                if ((s32)((col * 0x240 + (s32)(backX[half] * 4.0f)) * vineWithMe_ViewScale + vineWithMe_ViewOfsX) < 0xA00) {
                    if ((s32)((stripY + half * 0x79) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY) < 0x780) {
                        gSPScisTextureRectangle(gMainGfxPos++,
                                                (s32)((col * 0x24 * 4 * 4 + (s32)(backX[half] * 4.0f)) * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                                (s32)((stripY + half * 0x79) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                                (s32)(((colX + 0x7C) * 4 + (s32)(backX[half] * 4.0f)) * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                                (s32)(((stripEnd >= 0x1D) ? (half * 0x79 * 4 + 0x6E) : ((stripEnd + half * 0x79) * 4)) * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                                0, 0, row * stripH * 32, (s32)(vineWithMe_ViewScaleInv * 1024.0f), (s32)(vineWithMe_ViewScaleInv * 1024.0f));
                    }
                }
            }
        }
    }
    spr = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[5]].unk04, 0);
    tex = &spr->unk_84->unk00[spr->unk_90];
    gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_OPA_SURF, G_RM_AA_OPA_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_NONE);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0x00);
    for (col = 0; col < 6; col++) {
        gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 320, 0,
                              col * 0x3B, 0, col * 0x3B + 0x3C, 0x22, 0,
                              G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        texX = col * 0x3B;
        texRight = texX + 0x3C;
        texRight = MIN(0x140, texRight);
        if ((s32)(texX * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX) < 0xA00) {
            if ((s32)(vineWithMe_ViewScale * 412.0f + vineWithMe_ViewOfsY) < 0x780) {
                gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
                gSPScisTextureRectangle(gMainGfxPos++,
                                        (s32)(texX * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                        (s32)(vineWithMe_ViewScale * 412.0f + vineWithMe_ViewOfsY),
                                        (s32)(texRight * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                        (s32)(vineWithMe_ViewScale * 548.0f + vineWithMe_ViewOfsY),
                                        0, texX * 32, 0, (s32)(vineWithMe_ViewScaleInv * 1024.0f), (s32)(vineWithMe_ViewScaleInv * 1024.0f));
            }
        }
    }
    gDPSetCombineMode(gMainGfxPos++, G_CC_DECALRGBA, G_CC_DECALRGBA);
    gDPSetRenderMode(gMainGfxPos++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetAlphaCompare(gMainGfxPos++, G_AC_THRESHOLD);
    gDPSetBlendColor(gMainGfxPos++, 0x00, 0x00, 0x00, 0xE0);
    for (side = 0; side < 2; side++) {
        faceX = (vineWithMe_ProgressX[side] * (1.0 - vineWithMe_ProgressBlend[side] / 20.0) + vineWithMe_ProgressNextX[side] * (vineWithMe_ProgressBlend[side] / 20.0)) * 14.0 + 32.0;
        spr = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[6 + vineWithMe_Swinger[side]->chr]].unk04, 0);
        tex = faceTex = &spr->unk_84->unk00[spr->unk_90];
        if (vineWithMe_Swinger[side]->chr == 7) {
            gDPLoadTLUT_pal256(gMainGfxPos++, spr->unk_84->unk0C);
        } else {
            gDPLoadTLUT_pal16(gMainGfxPos++, 0, spr->unk_84->unk0C);
        }
        if ((s32)(faceX * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX) < 0xA00 && (s32)((side * 64 + 0x1A0) * vineWithMe_ViewScale + vineWithMe_ViewOfsY) < 0x780) {
            if (vineWithMe_Swinger[side]->chr == 7) {
                gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, G_IM_SIZ_8b, 18, 0, 0, 0, 18, 18, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            } else {
                gDPLoadTextureTile_4b(gMainGfxPos++, tex->unk00, G_IM_FMT_CI, 18, 0, 0, 0, 18, 18, 0, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            }
            gSPScisTextureRectangle(gMainGfxPos++,
                                    (s32)(faceX * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                    (s32)((side * 0x12 + 0x66) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                    (s32)((faceX + 0x12) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                    (s32)(((side * 0x12 + 0x78) * 4 - 3) * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                    0, 0, 0, (s32)(vineWithMe_ViewScaleInv * 1024.0f), (s32)(vineWithMe_ViewScaleInv * 1024.0f));
        }
    }
    gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
    if (vineWithMe_State >= VW_STATE_FINISH && vineWithMe_Winner < 2) {
        spr = HuSprGet(D_800CD1DC_main[vineWithMe_SprData.sprites[15]].unk04, 0);
        tex = &spr->unk_84->unk00[spr->unk_90];
        gDPSetTextureLUT(gMainGfxPos++, G_TT_NONE);
        for (row = 0; row < 4; row++) {
            gDPLoadTextureTile(gMainGfxPos++, tex->unk00, G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, 0,
                               0, row * 8, 64, row * 8 + 8 + (row != 3), 0,
                               G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            for (halfNo = 0; halfNo < 2; halfNo++) {
                s32 goalBaseX;
                s32 goalY = 0x37;

                if (vineWithMe_BackTileNo[halfNo] < 5) {
                    continue;
                }
                goalBaseX = (-vineWithMe_BackTileNo[halfNo] + 7) * 0x240 + 0x1E4;
                goalX = goalBaseX + (s32)((12.0 - vineWithMe_BackScrollPos[halfNo][2] * 0.16) * 4.0);
                if ((s32)(goalX * vineWithMe_ViewScale + vineWithMe_ViewOfsX) >= 0xA00) {
                    continue;
                }
                if ((s32)((halfNo * 0x7D + (row * 8 + (goalY - 2))) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY) >= 0x780) {
                    continue;
                }
                gSPScisTextureRectangle(gMainGfxPos++,
                                        (s32)(goalX * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                        (s32)((halfNo * 0x7D + (row * 8 + goalY)) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                        (s32)((goalX + 0xFC) * vineWithMe_ViewScale + vineWithMe_ViewOfsX),
                                        (s32)((halfNo * 0x7D + (row * 8 + goalY) + 7 + (row != 3 ? 2 : 0)) * 4 * vineWithMe_ViewScale + vineWithMe_ViewOfsY),
                                        0, 0, row * 256, (s32)(vineWithMe_ViewScaleInv * 1024.0f), (s32)(vineWithMe_ViewScaleInv * 1024.0f));
            }
        }
    }
    gDPPipeSync(gMainGfxPos++);
    gDPSetBlendColor(gMainGfxPos++, 0xFF, 0xFF, 0xFF, 0x00);
    gDPPipeSync(gMainGfxPos++);
}

// Create the first swinger.
void vineWithMe_Player0Init(omObjData *obj) {
    vineWithMe_PlayerCreate(obj, 0, 0);
    obj->func = vineWithMe_Player0Main;
}

// Create the second swinger.
void vineWithMe_Player1Init(omObjData *obj) {
    vineWithMe_PlayerCreate(obj, 1, 1);
    obj->func = vineWithMe_Player1Main;
}

// Load a swinger's character model and motions.
void vineWithMe_PlayerCreate(omObjData *obj, s8 playerNo, s32 unused) {
    s32 charDirs[] = { 2, 3, 7, 4, 5, 6, 8, 9 };
    s32 model0Files[] = { 162, 162, 162, 162, 162, 162, 162, 3 };
    s32 model1Files[] = { 160, 160, 160, 160, 160, 160, 160, 0 };
    s32 chrMotionNos[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
    s32 extraFiles[][8] = {
        { 164, 164, 164, 164, 164, 164, 164, 27 },
        { 165, 165, 165, 165, 165, 165, 165, 28 }
    };
    u16 chr;
    u16 i;

    chr = vineWithMe_Swinger[playerNo]->chr;
    obj->model[0] = ModelRead3((charDirs[chr] << 16) | model0Files[chr], 0x4B9);
    obj->model[1] = ModelRead3((charDirs[chr] << 16) | model1Files[chr], 0x4AD);
    vineWithMe_Swinger[playerNo]->unk06 = HuCharTexAnimLoad(obj->model[1], 1, chrMotionNos[chr], (charDirs[chr] << 16) | extraFiles[0][chr]);
    vineWithMe_Swinger[playerNo]->unk08 = HuSprAnimDataLoad((charDirs[chr] << 16) | extraFiles[1][chr]);
    Hu3DModelDynamicFree(obj->model[1]);
    vineWithMe_Swinger[playerNo]->winMotion = (rand8() & 1) ? 0x2F : 0x30;
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x42));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x43));
    MotionRead(obj, 3, HuCharDataIdGet(chr, (chr == 5) ? 5 : 0x1F));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x1F));
    MotionRead(obj, 5, HuCharDataIdGet(chr, vineWithMe_Swinger[playerNo]->winMotion));
    MotionRead(obj, 6, HuCharDataIdGet(chr, 0x3A));
    vineWithMe_Swinger[playerNo]->winMotion |= (charDirs[chr] << 16);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x600, 0x400);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x600, 0x400);
    Hu3DMotionCopy(obj->model[0], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    Hu3DModelCameraSet(obj->model[0], (playerNo != 0) ? 2 : 1);
    Hu3DModelCameraSet(obj->model[1], (playerNo != 0) ? 2 : 1);
    for (i = 0; i < 24; i++) {
        if (i == 0) {
            obj->model[2] = ModelRead3(0x520000, 0x4B9);
        } else {
            obj->model[i + 2] = Hu3DModelLink(obj->model[2]);
        }
        Hu3DModelPosSet(obj->model[i + 2], 0.0f, i * -50.0, 0.0f);
        Hu3DModelRotSet(obj->model[i + 2], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[i + 2], 1.0f, 1.0f, 1.0f);
        Hu3DModelCameraSet(obj->model[i + 2], (playerNo != 0) ? 2 : 1);
    }
    vineWithMe_ExitF = 0;
}

// Per-frame update of the first swinger.
void vineWithMe_Player0Main(omObjData *obj) {
    vineWithMe_PlayerMain(obj, 0, 0);
}

// Per-frame update of the second swinger.
void vineWithMe_Player1Main(omObjData *obj) {
    vineWithMe_PlayerMain(obj, 1, 1);
}

// One swinger: swing, let go and catch the next vine. A swinger who misses every vine falls among
// Piranha Plants and is brought back to the vine they let go of, with a short wait before the
// button works again. The first to land on the goal wins.
void vineWithMe_PlayerMain(omObjData *obj, s8 side, s8 playerNo) {
    f32 tipX[6];
    f32 tipY[6];
    f32 tipAngle[6];
    f32 nodeX[6][9];
    f32 nodeY[6][9];
    f32 nodeAngle[6][9];
    VineWithMeSwinger *swinger;
    f32 prevPlayerX;
    s8 letGo;
    s32 swingFrame;
    f32 swingAngle;
    f32 dy;
    f32 simTipY;
    f32 aimSpeedX;
    f32 segRot;
    f32 length;
    f32 goalX;
    f32 turnT;
    f32 endLen;
    f32 dx;
    f32 grabLen;
    f32 simTipX;
    f32 grabFrac;
    f32 endFrac;
    f32 segZ;
    f32 segX;
    f32 aimX;
    f32 rotY;
    f32 aimSpeedY;
    f32 aimY;
    f64 restX;
    s32 endSeg;
    s32 grabSeg;
    s32 slot;
    s32 mirrored;
    s32 simSign;
    s32 dirSign;
    s32 nextVine;
    s32 aimFrame;
    s32 plantNo;
    s32 count;
    s32 j;
    s32 i;
    s32 step;
    s32 nearStartF;
    s32 span;
    s8 aheadFrame;
    u32 frame;

    swinger = vineWithMe_Swinger[playerNo];
    prevPlayerX = vineWithMe_PlayerX[side];
    letGo = 0;
    swingFrame = vineWithMe_SwingClock / 14;
    swingFrame = vineWithMe_SwingClock % 14;
    if (vineWithMe_SwingClock == 0 && playerNo == 0) {
        s32 lengthCounts[] = { 2, 4, 3, 4, 2 };

        for (j = 0; j < 15; j++) {
            do {
                i = (rand8() % 5) & 0xFF;
            } while (lengthCounts[i] == 0);
            lengthCounts[i]--;
            vineWithMe_CourseVineLengths[j + 1] = i + 4;
        }
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 5; i++) {
                vineWithMe_VineLengths[j][i + 1] = vineWithMe_CourseVineLengths[i + 1];
            }
        }
    }
    if (vineWithMe_SwingClock == 0) {
        prevPlayerX = 900.0f;
    }
    if (vineWithMe_SwingClock == 0x2A) {
        letGo = 1;
    } else if (vineWithMe_SwingClock < 0x56 || vineWithMe_State >= VW_STATE_FINISH) {
        letGo = -1;
    }
    if (playerNo == 0) {
        for (step = (vineWithMe_SwingClock != 0) * 13; step < 14; step++) {
            slot = (step + vineWithMe_SwingClock) % 14;
            frame = step + vineWithMe_SwingClock;
            for (i = 0; i < 5; i++) {
                f32 swingSpeeds[] = { 8.75f, 7.75f, 6.5f, 5.25f, 4.0f };

                segZ = 0.0f;
                segX = 0.0f;
                swingAngle = sindf(frame * swingSpeeds[i] * 0.9375) * -80.0 - 90.0;
                for (j = 0; j < i + 4; j++) {
                    if (swingAngle > 90.0) {
                        segRot = swingAngle - 270.0;
                    } else {
                        segRot = swingAngle + 90.0;
                    }
                    segRot = segRot * ((f32)j * 0.25 / 10.0 + 0.75) - 90.0;
                    vineWithMe_VineSegX[i][j][slot] = segX;
                    vineWithMe_VineSegZ[i][j][slot] = segZ;
                    vineWithMe_VineSegRot[i][j][slot] = segRot;
                    segX += cosdf(segRot) * 50.0;
                    segZ += sindf(segRot) * 50.0;
                }
                vineWithMe_VineSegX[i][j][slot] = segX;
                vineWithMe_VineSegZ[i][j][slot] = segZ;
                vineWithMe_VineSegRot[i][j][slot] = vineWithMe_VineSegRot[i][j - 1][slot];
            }
        }
    }
    vineWithMe_ScrollSpeed[side] = (vineWithMe_GrabX[side] > vineWithMe_PlayerX[side])
                                        ? ((vineWithMe_GrabX[side] - vineWithMe_PlayerX[side]) * 0.0625 + 20.0)
                                        : 20.0f;
    if (!(vineWithMe_FallTime[side] >= 10.0f) && (vineWithMe_State != VW_STATE_INTRO) && (vineWithMe_State != VW_STATE_READY || vineWithMe_StateTime >= 5)) {
        if (vineWithMe_GrabY[side] > -550.0) {
            if (vineWithMe_SwingPhase[side] == 1) {
                f64 fake_ft0 = vineWithMe_CurVine[side] * 450.0 + 400.0;

                restX = fake_ft0;
                if (vineWithMe_PlayerX[side] < restX && vineWithMe_ScrollSpeed[side] > 0.0) {
                    vineWithMe_PlayerX[side] = MIN(restX, vineWithMe_PlayerX[side] + vineWithMe_ScrollSpeed[side]);
                }
            } else {
                f64 fake_ft0 = vineWithMe_GrabX[side] + 400.0;

                restX = fake_ft0;
                if (vineWithMe_PlayerX[side] < restX && vineWithMe_ScrollSpeed[side] > 0.0) {
                    vineWithMe_PlayerX[side] = MIN(restX, vineWithMe_PlayerX[side] + vineWithMe_ScrollSpeed[side]);
                }
            }
        }
    }
    if (vineWithMe_VinesPassed[side] <= 0 && vineWithMe_PlayerX[side] <= 550.0f) {
        vineWithMe_PlayerX[side] += -vineWithMe_VinesPassed[side] * 450.0 - (vineWithMe_PlayerX[side] - 550.0);
    }
    if (vineWithMe_VinesPassed[side] >= 12 && vineWithMe_PlayerX[side] >= 1250.0f) {
        vineWithMe_PlayerX[side] -= (vineWithMe_VinesPassed[side] - 12) * 450.0 + vineWithMe_PlayerX[side] - 1250.0;
    }
    if (vineWithMe_PlayerX[side] > 1375.0) {
        vineWithMe_PlayerX[side] -= 450.0;
        prevPlayerX -= 450.0;
        vineWithMe_GrabX[side] -= 450.0;
        vineWithMe_PrevGrabX[side] -= 450.0;
        vineWithMe_VinesPassed[side]++;
        if (vineWithMe_FallTime[side] > 0.0f) {
            vineWithMe_FallPointX0[side] -= 450.0;
            vineWithMe_FallPointX1[side] -= 450.0;
            vineWithMe_FallPointX2[side] -= 450.0;
        }
        for (i = 0; i < 8; i++) {
            if (vineWithMe_SprData.plantSide[i] == side) {
                vineWithMe_PlantX[i] -= 450.0;
            }
        }
        vineWithMe_CurVine[side]--;
        vineWithMe_VineSideToggle[side] = (vineWithMe_VineSideToggle[side] == 0);
        for (i = 0; i < 5; i++) {
            vineWithMe_VineLengths[side][i] = vineWithMe_VineLengths[side][i + 1];
        }
        vineWithMe_VineLengths[side][5] = vineWithMe_CourseVineLengths[vineWithMe_VinesPassed[side] + 5];
    }
    if (vineWithMe_PlayerX[side] < 875.0 && vineWithMe_VinesPassed[side] > 0 && (vineWithMe_State != VW_STATE_INTRO || vineWithMe_SwingPhase[side] != 2)) {
        vineWithMe_PlayerX[side] += 450.0;
        prevPlayerX += 450.0;
        vineWithMe_GrabX[side] += 450.0;
        vineWithMe_PrevGrabX[side] += 450.0;
        vineWithMe_VinesPassed[side]--;
        if (vineWithMe_FallTime[side] > 0.0f) {
            vineWithMe_FallPointX0[side] += 450.0;
            vineWithMe_FallPointX1[side] += 450.0;
            vineWithMe_FallPointX2[side] += 450.0;
        }
        for (i = 0; i < 8; i++) {
            if (vineWithMe_SprData.plantSide[i] == side) {
                vineWithMe_PlantX[i] += 450.0;
            }
        }
        vineWithMe_CurVine[side]++;
        vineWithMe_VineSideToggle[side] = (vineWithMe_VineSideToggle[side] == 0);
        for (i = 5; i > 0; i--) {
            vineWithMe_VineLengths[side][i] = vineWithMe_VineLengths[side][i - 1];
        }
        vineWithMe_VineLengths[side][0] = vineWithMe_CourseVineLengths[vineWithMe_VinesPassed[side]];
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrChange(obj->model[2 + i * 4 + j], 4, 4);
        }
    }
    for (j = 0; j < 5; j++) {
        if (vineWithMe_State >= 4 && vineWithMe_Winner != 2 && vineWithMe_StateTime >= 30 && (s32)(-vineWithMe_VineSegRot[j][0][swingFrame] + 540.0f) % 360 < 271) {
            vineWithMe_VineHiddenF[j] = 1;
        }
    }
    for (i = 0; i < 6; i++) {
        mirrored = (vineWithMe_VineSideToggle[side] + i) % 2;
        dirSign = 1 - ((vineWithMe_VineSideToggle[side] + i) % 2) * 2;
        nearStartF = (vineWithMe_PlayerX[side] < 900.0f);
        if (vineWithMe_VineLengths[side][i] != 0) {
            tipX[i] = i * 450.0;
            tipY[i] = 0.0f;
            for (j = 0; j < vineWithMe_VineLengths[side][i]; j++) {
                nodeX[i][j] = tipX[i] + vineWithMe_VineSegX[vineWithMe_VineLengths[side][i] - 4][j][swingFrame] * dirSign;
                nodeY[i][j] = vineWithMe_VineSegY[vineWithMe_VineLengths[side][i]][j][swingFrame];
                nodeAngle[i][j + 1] = (mirrored != 0)
                                                ? (-vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame] + 540.0f)
                                                : vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame];
            }
            tipX[i] += vineWithMe_VineSegX[vineWithMe_VineLengths[side][i] - 4][j][swingFrame] * dirSign;
            nodeX[i][j] = tipX[i];
            tipY[i] = nodeY[i][j] = vineWithMe_VineSegY[vineWithMe_VineLengths[side][i]][j][swingFrame];
            nodeAngle[i][0] = nodeAngle[i][1];
            tipAngle[i] = (mirrored != 0)
                               ? (-vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame] + 540.0f)
                               : vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame];
            for (j = 0; j < vineWithMe_VineLengths[side][i]; j += 2) {
                span = (j + 1 == vineWithMe_VineLengths[side][i]) ? 1 : 2;
                dx = nodeX[i][j + span] - nodeX[i][j];
                dy = nodeY[i][j + span] - nodeY[i][j];
                length = HuSqrtf(dx * dx + dy * dy);
                Hu3DModelPosSet(obj->model[2 + i * 4 + (j >> 1)], nodeX[i][j] - (nearStartF && i == 5) * 450.0 * 6.0, nodeY[i][j], 0.0f);
                Hu3DModelRotSet(obj->model[2 + i * 4 + (j >> 1)], 0.0f, 0.0f, (nodeAngle[i][j + 1] + nodeAngle[i][j + span]) / 2.0 + 90.0);
                Hu3DModelScaleSet(obj->model[2 + i * 4 + (j >> 1)], 1.0f, length / 50.0, 1.0f);
                // HoldTime has 4 entries, so from index 4 on this reads vineWithMe_VineHiddenF.
                if (vineWithMe_VineLengths[side][i] >= 4 && vineWithMe_HoldTime[vineWithMe_VineLengths[side][i]] == 0) {
                    Hu3DModelAttrChange(obj->model[2 + i * 4 + (j >> 1)], 4, 0);
                }
            }
            for (; j < 8; j += 2) {
                Hu3DModelAttrChange(obj->model[2 + i * 4 + (j >> 1)], 4, 4);
            }
        }
    }
    if (vineWithMe_SwingPhase[side] == 1) {
        vineWithMe_HoldTime[side] += (vineWithMe_HoldTime[side] < 0xFF);
        if (vineWithMe_GrabLength[side] < vineWithMe_VineLengths[side][vineWithMe_CurVine[side]] && vineWithMe_GrabLength[side] + 0.4375 >= vineWithMe_VineLengths[side][vineWithMe_CurVine[side]]) {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 4, 2);
        }
        vineWithMe_GrabLength[side] += 0.4375;
        if (vineWithMe_VineLengths[side][vineWithMe_CurVine[side]] <= vineWithMe_GrabLength[side]) {
            vineWithMe_GrabLength[side] = vineWithMe_VineLengths[side][vineWithMe_CurVine[side]];
            if (vineWithMe_ButtonDelay[side] >= 0xFF) {
                vineWithMe_ButtonDelay[side] = 0xF;
            }
        }
        grabLen = vineWithMe_GrabLength[side];
        grabSeg = grabLen;
        grabFrac = grabLen - grabSeg;
        vineWithMe_GrabX[side] = (grabFrac == 0.0)
                                            ? nodeX[vineWithMe_CurVine[side]][grabSeg]
                                            : (nodeX[vineWithMe_CurVine[side]][grabSeg] * (1.0 - grabFrac) + grabFrac * nodeX[vineWithMe_CurVine[side]][grabSeg + 1]);
        vineWithMe_GrabY[side] = (grabFrac == 0.0)
                                            ? nodeY[vineWithMe_CurVine[side]][grabSeg]
                                            : (nodeY[vineWithMe_CurVine[side]][grabSeg] * (1.0 - grabFrac) + grabFrac * nodeY[vineWithMe_CurVine[side]][grabSeg + 1]);
        vineWithMe_GrabAngle[side] = (grabFrac == 0.0)
                                            ? nodeAngle[vineWithMe_CurVine[side]][grabSeg]
                                            : (nodeAngle[vineWithMe_CurVine[side]][grabSeg] * (1.0 - grabFrac) + grabFrac * nodeAngle[vineWithMe_CurVine[side]][grabSeg + 1]);
        if (vineWithMe_ButtonDelay[side] == 0) {
            if (letGo != -1) {
                if (swinger->cpuLevel != -1) {
                    f32 simX = vineWithMe_GrabX[side];
                    f32 simY = vineWithMe_GrabY[side];
                    f32 simSpeedX = (simX - vineWithMe_PrevGrabX[side]) * 1.25;
                    f32 simSpeedY = (simY - vineWithMe_PrevGrabY[side]) * 1.25;
                    f32 simNodeX[10];
                    f32 simNodeY[10];
                    f32 simNodeAngle[10];
                    u8 cpuLookAhead[4] = { 4, 4, 6, 9 };
                    u8 cpuWait[4] = { 0x96, 0x5A, 0x3C, 0x14 };
                    u8 cpuRandom[4] = { 14, 6, 3, 2 };

                    if (vineWithMe_HoldTime[side] >= cpuWait[swinger->cpuLevel]) {
                        if (rand8() % cpuRandom[swinger->cpuLevel] == 0 || vineWithMe_CurVine[side] + vineWithMe_VinesPassed[side] == 0xF) {
                            for (aheadFrame = 0; aheadFrame < 14; aheadFrame++) {
                                if (aheadFrame < cpuLookAhead[swinger->cpuLevel]) {
                                    nextVine = vineWithMe_CurVine[side] + 1;
                                    if (nextVine < 6) {
                                        i = nextVine;
                                    } else {
                                        i = 5;
                                    }
                                    for (; i > vineWithMe_CurVine[side]; i--) {
                                        mirrored = (vineWithMe_VineSideToggle[side] + i) % 2;
                                        simSign = 1 - ((vineWithMe_VineSideToggle[side] + i) % 2) * 2;
                                        if (vineWithMe_VineLengths[side][i] != 0) {
                                            simTipX = i * 450.0;
                                            for (j = 0; j < vineWithMe_VineLengths[side][i]; j++) {
                                                simNodeX[j] = simTipX + vineWithMe_VineSegX[vineWithMe_VineLengths[side][i] - 4][j][swingFrame + aheadFrame] * simSign;
                                                simNodeY[j] = vineWithMe_VineSegY[vineWithMe_VineLengths[side][i]][j][swingFrame + aheadFrame];
                                                simNodeAngle[j + 1] = (mirrored != 0)
                                                                        ? (-vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame + aheadFrame] + 540.0f)
                                                                        : vineWithMe_VineSegAngle[vineWithMe_VineLengths[side][i]][j][swingFrame + aheadFrame];
                                            }
                                            simTipX += vineWithMe_VineSegX[vineWithMe_VineLengths[side][i] - 4][j][swingFrame + aheadFrame] * simSign;
                                            simNodeX[j] = simTipX;
                                            simTipY = vineWithMe_VineSegY[vineWithMe_VineLengths[side][i]][j][swingFrame + aheadFrame];
                                            simNodeY[j] = simTipY;
                                            simNodeAngle[0] = simNodeAngle[1];
                                            if (HuSqrtf((simX - simTipX) * (simX - simTipX) + (simY - simTipY) * (simY - simTipY)) < 90.0) {
                                                letGo = 1;
                                                goto block_213c;
                                            }
                                            for (j = vineWithMe_VineLengths[side][i] - 1; j >= 0; j--) {
                                                if (HuSqrtf((simX - simNodeX[j]) * (simX - simNodeX[j]) + (simY - simNodeY[j]) * (simY - simNodeY[j])) < 40.0) {
                                                    letGo = 1;
                                                    goto block_213c;
                                                }
                                            }
                                        }
                                    }
                                }
                                simSpeedY -= 2.5;
                                if (vineWithMe_HoldTime[side] >= cpuWait[swinger->cpuLevel] + 30 && simX + simSpeedX < (-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0 + 110.0 && (-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0 - 100.0 < simX + simSpeedX && simY + simSpeedY <= -182.5 && simY > -182.5) {
                                    letGo = 1;
                                    break;
                                }
                                simX += simSpeedX;
                                simY += simSpeedY;
                            }
                        }
                    }
                } else if (letGo != -1 && (D_800D5558_main[swinger->pad] & 0x8000)) {
                    letGo = 1;
                }
            }
        block_213c:
            if (letGo == 1) {
                vineWithMe_SwingPhase[side] = 0;
                vineWithMe_FlySpeedX[side] = vineWithMe_ScrollSpeed[side] = (vineWithMe_GrabX[side] - vineWithMe_PrevGrabX[side]) * 1.25;
                vineWithMe_FlySpeedY[side] = (vineWithMe_GrabY[side] - vineWithMe_PrevGrabY[side]) * 1.25;
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 0, 7, letGo);
                aimX = vineWithMe_GrabX[side];
                aimY = vineWithMe_GrabY[side];
                aimSpeedX = vineWithMe_FlySpeedX[side];
                aimSpeedY = vineWithMe_FlySpeedY[side];
                for (aimFrame = 1; aimFrame < 60; aimFrame++) {
                    aimSpeedY -= 2.5;
                    if ((-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0 - 165.0 < aimX + aimSpeedX && aimY + aimSpeedY <= -182.5 && aimY > -182.5) {
                        break;
                    }
                    aimX += aimSpeedX;
                    aimY += aimSpeedY;
                }
                if (vineWithMe_AimAssistF != 0 && aimFrame < 60 && aimX + aimSpeedX >= (-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0 + 70.0) {
                    vineWithMe_FlySpeedX[side] = ((-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0 + 70.0 - vineWithMe_GrabX[side]) / (f32)aimFrame;
                }
            }
        }
    } else if (vineWithMe_SwingPhase[side] == 0) {
        vineWithMe_FlySpeedY[side] -= 2.5;
        vineWithMe_GrabX[side] += vineWithMe_FlySpeedX[side];
        vineWithMe_GrabY[side] += vineWithMe_FlySpeedY[side];
    } else if (vineWithMe_SwingPhase[side] == 2 && vineWithMe_SwingClock == 0x5C) {
        vineWithMe_SwingPhase[side] = 0;
        vineWithMe_GrabY[side] += 1.0;
        vineWithMe_FlySpeedX[side] = 10.0f;
        vineWithMe_FlySpeedY[side] = 30.0f;
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[3]].unk02, 0, 4, 1);
    }
    if (vineWithMe_SwingPhase[side] == 0) {
        if (vineWithMe_GrabY[side] <= -812.5 || vineWithMe_FallTime[side] > 0.0f) {
            if (vineWithMe_FallTime[side] == 10.0f) {
                vineWithMe_FallPointX0[side] = vineWithMe_GrabX[side];
                vineWithMe_FallPointX1[side] = vineWithMe_PlayerX[side];
                vineWithMe_FallPointX2[side] = vineWithMe_CurVine[side] * 450.0 + 400.0;
                if (vineWithMe_VinesPassed[side] <= 0 && vineWithMe_FallPointX2[side] <= 900.0f) {
                    vineWithMe_FallPointX2[side] += -vineWithMe_VinesPassed[side] * 450.0 - (vineWithMe_FallPointX2[side] - 900.0);
                }
                if (vineWithMe_VinesPassed[side] >= 12 && vineWithMe_FallPointX2[side] >= 1250.0f) {
                    vineWithMe_FallPointX2[side] -= (vineWithMe_VinesPassed[side] - 12) * 450.0 + vineWithMe_FallPointX2[side] - 1250.0;
                }
                vineWithMe_FlySpeedX[side] = 0.0f;
                vineWithMe_FlySpeedY[side] = 65.0f;
                if (vineWithMe_GrabX[side] < vineWithMe_PlayerX[side] - 900.0) {
                    vineWithMe_FallPointX0[side] = vineWithMe_PlayerX[side] - 900.0;
                }
                if (vineWithMe_GrabX[side] > vineWithMe_CurVine[side] * 450.0 + 800.0) {
                    vineWithMe_FallPointX0[side] = vineWithMe_CurVine[side] * 450.0 + 800.0;
                }
                vineWithMe_GrabAngle[side] = atan2df(-vineWithMe_FlySpeedY[side] * 0.5, -(vineWithMe_FallPointX0[side] * 0.96 + vineWithMe_CurVine[side] * 450.0 * 0.04 - vineWithMe_FallPointX0[side]) * 0.5);
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                Hu3DMotionAttrChange(obj->model[0], 1, 1);
            }
            if (vineWithMe_FallTime[side] == 20.0f) {
                for (plantNo = 0, count = 0; plantNo < 8; plantNo++) {
                    if (vineWithMe_PlantTime[plantNo] == 90) {
                        vineWithMe_PlantTime[plantNo] = (rand8() & 0xF) + 15;
                        vineWithMe_SprData.plantSide[plantNo] = side;
                        vineWithMe_PlantX[plantNo] = vineWithMe_FallPointX2[side] + (count - 1.5) * 440.0 + (rand8() - 0x80);
                        count++;
                        vineWithMe_PlantKind[plantNo] = rand8() & 3;
                        vineWithMe_PlantAnimOfs[plantNo] = rand8() % 74;
                        if (count >= 4) {
                            break;
                        }
                    }
                }
            }
            if (vineWithMe_FallTime[side] == 35.0f) {
                vineWithMe_FallTime[side] = 0.0f;
                vineWithMe_ButtonDelay[side] = 0xFF;
                vineWithMe_SwingPhase[side] = 1;
                vineWithMe_GrabLength[side] = 0;
                vineWithMe_GrabX[side] = tipX[vineWithMe_CurVine[side]];
                vineWithMe_GrabY[side] = tipY[vineWithMe_CurVine[side]];
                vineWithMe_GrabAngle[side] = tipAngle[vineWithMe_CurVine[side]];
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                Hu3DMotionAttrChange(obj->model[0], 2, 2);
            } else {
                vineWithMe_FallTime[side] += 1.0f;
                if (vineWithMe_FallTime[side] == 10.0f && vineWithMe_State >= VW_STATE_FINISH) {
                    vineWithMe_FallTime[side] -= 1.0f;
                }
                if (vineWithMe_FallTime[side] == 1.0f) {
                    CharFXPlayPlayer(0x286, vineWithMe_PlayerNo[side]);
                    HuAudFXPlayPlayerChecked(0x493, side);
                    omVibrate(vineWithMe_PlayerNo[side], 0xA, 0, 0xA);
                    vineWithMe_FallSoundF = 1;
                }
                if (vineWithMe_FallTime[side] < 10.0f) {
                    vineWithMe_GrabY[side] = -812.5f;
                    vineWithMe_FlySpeedX[side] = vineWithMe_FlySpeedY[side] = 0.0f;
                } else if (vineWithMe_FallTime[side] > 10.0f) {
                    vineWithMe_GrabX[side] = vineWithMe_FallPointX0[side] * ((35.0f - vineWithMe_FallTime[side]) / 25.0) + vineWithMe_CurVine[side] * 450.0 * ((vineWithMe_FallTime[side] - 10.0f) / 25.0);
                    vineWithMe_PlayerX[side] = vineWithMe_FallPointX1[side] * ((35.0f - vineWithMe_FallTime[side]) / 25.0) + vineWithMe_FallPointX2[side] * ((vineWithMe_FallTime[side] - 10.0f) / 25.0);
                }
            }
        } else {
            if (vineWithMe_VinesPassed[side] >= 8 || vineWithMe_State == VW_STATE_INTRO) {
                if (vineWithMe_VinesPassed[side] < 8) {
                    goalX = -vineWithMe_VinesPassed[side] * 450.0 - 75.0 + 435.0;
                } else {
                    goalX = (-vineWithMe_VinesPassed[side] + 12) * 450.0 + 1800.0;
                }
                if (vineWithMe_VinesPassed[side] >= 8 && goalX + 75.0 - (vineWithMe_AimAssistF == 0 ? 10.0 : 0.0) <= vineWithMe_GrabX[side] && vineWithMe_PrevGrabX[side] < goalX + 75.0 - (vineWithMe_AimAssistF == 0 ? 10.0 : 0.0) && vineWithMe_GrabY[side] > -182.5) {
                    vineWithMe_GrabX[side] = goalX + 70.0 - (vineWithMe_AimAssistF == 0 ? 10.0 : 0.0);
                    vineWithMe_GrabAngle[side] = 275.0f;
                    vineWithMe_FlySpeedX[side] /= 1.5;
                    Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                    Hu3DMotionTimeSet(obj->model[0], 8.0f);
                    Hu3DMotionAttrChange(obj->model[0], 1, 1);
                }
                if (vineWithMe_GrabX[side] < goalX + 135.0 && goalX - 165.0 < vineWithMe_GrabX[side] && vineWithMe_GrabY[side] <= -182.5 && vineWithMe_PrevGrabY[side] > -182.5) {
                    vineWithMe_SwingPhase[side] = 2;
                    vineWithMe_GrabX[side] =
                        (vineWithMe_GrabX[side] > goalX + 75.0)   ? (goalX + 75.0)
                        : (vineWithMe_GrabX[side] < goalX - 95.0) ? (goalX - 95.0)
                                                                              : vineWithMe_GrabX[side];
                    vineWithMe_GrabY[side] = (vineWithMe_State == VW_STATE_INTRO) ? -176.25f : -182.5f;
                    vineWithMe_GrabAngle[side] = 270.0f;
                    vineWithMe_FlySpeedX[side] = 0.0f;
                    vineWithMe_FlySpeedY[side] = 0;
                    if (vineWithMe_VinesPassed[side] >= 8) {
                        if (vineWithMe_Winner == 4) {
                            vineWithMe_Winner = (rand8() & 1) + 1;
                        }
                        if (vineWithMe_VinesPassed[side] >= 8 && vineWithMe_State == VW_STATE_PLAY && vineWithMe_Winner == 0) {
                            vineWithMe_Winner = (playerNo != 0) ? (side + 1) : 4;
                        }
                    }
                    Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                    Hu3DMotionTimeSet(obj->model[0], 8.0f);
                    Hu3DMotionAttrChange(obj->model[0], 3, 0);
                    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 0x14, 2);
                    if (vineWithMe_VinesPassed[side] < 8) {
                        Hu3DModelTaskModeSet(obj->model[0], 0);
                    }
                    if (vineWithMe_VinesPassed[side] >= 8 && (vineWithMe_State == VW_STATE_PLAY || (vineWithMe_State == VW_STATE_FINISH && vineWithMe_StateTime < 30))) {
                        vineWithMe_LandedF[side] = 1;
                    }
                }
            }
            if (vineWithMe_SwingPhase[side] == 0 && vineWithMe_SwingClock >= 0x66) {
                for (i = 5; i > vineWithMe_CurVine[side]; i--) {
                    if (vineWithMe_VineLengths[side][i] == 0) {
                        continue;
                    }
                    if (HuSqrtf((vineWithMe_GrabX[side] - tipX[i]) * (vineWithMe_GrabX[side] - tipX[i]) + (vineWithMe_GrabY[side] - tipY[i]) * (vineWithMe_GrabY[side] - tipY[i])) < 90.0) {
                        vineWithMe_SwingPhase[side] = 1;
                        vineWithMe_CurVine[side] = i;
                        vineWithMe_GrabLength[side] = vineWithMe_VineLengths[side][i];
                        vineWithMe_HoldTime[side] = 0;
                        vineWithMe_GrabX[side] = tipX[vineWithMe_CurVine[side]];
                        vineWithMe_GrabY[side] = tipY[vineWithMe_CurVine[side]];
                        vineWithMe_GrabAngle[side] = tipAngle[vineWithMe_CurVine[side]];
                        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
                        Hu3DMotionAttrChange(obj->model[0], 2, 2);
                        if (vineWithMe_CurVine[side] != 1) {
                            HuAudFXPlayPlayerChecked(0x492, side);
                        }
                        break;
                    }
                    for (j = vineWithMe_VineLengths[side][i] - 1; j >= 0; j--) {
                        if (HuSqrtf((vineWithMe_GrabX[side] - nodeX[i][j]) * (vineWithMe_GrabX[side] - nodeX[i][j]) + (vineWithMe_GrabY[side] - nodeY[i][j]) * (vineWithMe_GrabY[side] - nodeY[i][j])) < 40.0) {
                            vineWithMe_SwingPhase[side] = 1;
                            vineWithMe_CurVine[side] = i;
                            vineWithMe_GrabLength[side] = j;
                            vineWithMe_HoldTime[side] = 0;
                            vineWithMe_GrabX[side] = tipX[vineWithMe_CurVine[side]];
                            vineWithMe_GrabY[side] = tipY[vineWithMe_CurVine[side]];
                            vineWithMe_GrabAngle[side] = tipAngle[vineWithMe_CurVine[side]];
                            Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                            Hu3DMotionAttrChange(obj->model[0], 2, 2);
                            if (vineWithMe_CurVine[side] != 1) {
                                HuAudFXPlayPlayerChecked(0x492, side);
                            }
                            break;
                        }
                        if (vineWithMe_SwingPhase[side] == 1) {
                            break;
                        }
                    }
                }
            }
        }
    }
    if (vineWithMe_Winner == 4 && playerNo == 1) {
        vineWithMe_Winner = 2 - side;
    }
    if (vineWithMe_SwingPhase[side] == 1) {
        endLen = vineWithMe_GrabLength[side];
        endSeg = endLen;
        endFrac = endLen - endSeg;
        vineWithMe_GrabX[side] = (endFrac == 0.0)
                                            ? nodeX[vineWithMe_CurVine[side]][endSeg]
                                            : (nodeX[vineWithMe_CurVine[side]][endSeg] * (1.0 - endFrac) + endFrac * nodeX[vineWithMe_CurVine[side]][endSeg + 1]);
        vineWithMe_GrabY[side] = (endFrac == 0.0)
                                            ? nodeY[vineWithMe_CurVine[side]][endSeg]
                                            : (nodeY[vineWithMe_CurVine[side]][endSeg] * (1.0 - endFrac) + endFrac * nodeY[vineWithMe_CurVine[side]][endSeg + 1]);
        vineWithMe_GrabAngle[side] = (endFrac == 0.0)
                                            ? nodeAngle[vineWithMe_CurVine[side]][endSeg]
                                            : (nodeAngle[vineWithMe_CurVine[side]][endSeg] * (1.0 - endFrac) + endFrac * nodeAngle[vineWithMe_CurVine[side]][endSeg + 1]);
    }
    omSetTra(obj,
             vineWithMe_GrabX[side] + cosdf(vineWithMe_GrabAngle[side]) * 125.0,
             vineWithMe_GrabY[side] + sindf(vineWithMe_GrabAngle[side]) * 125.0,
             0.0f);
    if (vineWithMe_LandedF[side] > 0) {
        rotY = 90.0f;
        if (vineWithMe_LandedF[side] >= 0x33) {
            turnT = (vineWithMe_LandedF[side] - 50) / 10.0f;
            turnT = ((-cosdf(turnT * 180.0f) + 1.0f) / 2.0f) * 0.75 + turnT * 0.25;
            rotY = 90.0 - turnT * 95.0;
        }
        omSetRot(obj, 0, rotY, vineWithMe_GrabAngle[side] + 90.0);
        vineWithMe_LandedF[side] += (vineWithMe_LandedF[side] < 60);
        if (vineWithMe_State == VW_STATE_FINISH && vineWithMe_Winner != side) {
            vineWithMe_LandedF[side] = 0;
        }
    } else {
        omSetRot(obj, 0,
                 (vineWithMe_FallTime[side] > 0.0f && vineWithMe_GrabAngle[side] > -90.0) ? -90.0f : 90.0f,
                 vineWithMe_GrabAngle[side] + 90.0);
    }
    vineWithMe_ButtonDelay[side] -= (vineWithMe_ButtonDelay[side] != 0 && vineWithMe_ButtonDelay[side] < 0xFF);
    if (vineWithMe_State < 4 || vineWithMe_State == VW_STATE_DRAW || vineWithMe_Winner != side) {
        Hu3DModelAttrChange(obj->model[0], 4, (vineWithMe_ButtonDelay[side] != 0 && ((side + vineWithMe_SwingClock) & 1)) ? 4 : 0);
    }
    vineWithMe_PrevGrabX[side] = vineWithMe_GrabX[side];
    vineWithMe_PrevGrabY[side] = vineWithMe_GrabY[side];
    if (vineWithMe_VinesPassed[side] <= 0 && vineWithMe_PlayerX[side] <= 550.0f) {
        vineWithMe_PlayerX[side] += -vineWithMe_VinesPassed[side] * 450.0 - (vineWithMe_PlayerX[side] - 550.0);
    }
    if (vineWithMe_VinesPassed[side] >= 12 && vineWithMe_PlayerX[side] >= 1250.0f) {
        vineWithMe_PlayerX[side] -= (vineWithMe_VinesPassed[side] - 12) * 450.0 + vineWithMe_PlayerX[side] - 1250.0;
    }
    vineWithMe_BackScrollPos[side][0] += vineWithMe_PlayerX[side] - prevPlayerX;
    vineWithMe_BackScrollPos[side][1] += vineWithMe_PlayerX[side] - prevPlayerX;
    vineWithMe_BackScrollPos[side][2] += vineWithMe_PlayerX[side] - prevPlayerX;
    vineWithMe_BackScrollPos[side][3] += vineWithMe_PlayerX[side] - prevPlayerX;
    if (vineWithMe_VinesPassed[side] < 8) {
        Hu3DModelPosSet(vineWithMe_StageObj->model[side + 2],
                        ((-vineWithMe_PlayerX[side] - vineWithMe_VinesPassed[side] * 450.0 - 75.0) / 15.0) * 16.0 + vineWithMe_PlayerX[side] + 437.5,
                        (side != 0 ? -388.3333333333333 : -361.6666666666667) + (side != 0 ? 23.333333333333332 : 0.0) + 1.0,
                        -250.0f);
        Hu3DModelScaleSet(vineWithMe_StageObj->model[side + 2], 1.4375f, 1.4375f, 1.0f);
    } else {
        Hu3DModelAttrChange(vineWithMe_StageObj->model[side + 2], 4, 4);
        Hu3DModelAttrChange(vineWithMe_StageObj->model[side], 4, 0);
        if (side == 0) {
            omSetTra(vineWithMe_StageObj, (vineWithMe_VinesPassed[0] - 8) * -450.0 + 3750.0, 172.0f, 0);
        } else {
            Hu3DModelPosSet(vineWithMe_StageObj->model[1], (vineWithMe_VinesPassed[side] - 8) * -450.0 + 3750.0, 172.0f, 0.0f);
        }
    }
    CenterM[side].x = vineWithMe_PlayerX[side];
    if (vineWithMe_CurVine[side] + vineWithMe_VinesPassed[side] != vineWithMe_ProgressX[side]) {
        if (vineWithMe_ProgressX[side] <= 15.0f) {
            vineWithMe_ProgressNextX[side] = vineWithMe_ProgressX[side] * (1.0 - vineWithMe_ProgressBlend[side] / 20.0) + vineWithMe_ProgressNextX[side] * (vineWithMe_ProgressBlend[side] / 20.0);
            vineWithMe_ProgressX[side] = vineWithMe_CurVine[side] + vineWithMe_VinesPassed[side];
            vineWithMe_ProgressBlend[side] = 0x14;
        }
    }
    if (vineWithMe_SwingPhase[side] == 2 && vineWithMe_State >= 2U // TODO: why 2U?
        && vineWithMe_ProgressX[side] <= 15.0f) {
        vineWithMe_ProgressNextX[side] = vineWithMe_ProgressX[side] * (1.0 - vineWithMe_ProgressBlend[side] / 20.0) + vineWithMe_ProgressNextX[side] * (vineWithMe_ProgressBlend[side] / 20.0);
        vineWithMe_ProgressX[side] = 16.0f;
        vineWithMe_ProgressBlend[side] = 0x14;
    }
    if (vineWithMe_Winner == 2 && vineWithMe_ProgressX[side] > 15.0f && (vineWithMe_State == VW_STATE_FINISH || vineWithMe_State == VW_STATE_DRAW || vineWithMe_State == VW_STATE_EXIT)) {
        vineWithMe_ProgressX[side] = vineWithMe_ProgressX[side] * (1.0 - vineWithMe_ProgressBlend[side] / 20.0) + vineWithMe_ProgressNextX[side] * (vineWithMe_ProgressBlend[side] / 20.0);
        vineWithMe_ProgressNextX[side] = vineWithMe_ProgressX[side];
        vineWithMe_ProgressBlend[side] = 0;
    }
    vineWithMe_ProgressBlend[2 + side] = vineWithMe_VinesPassed[side];
    if (playerNo == 1) {
        vineWithMe_SwingClock++;
    }
}
