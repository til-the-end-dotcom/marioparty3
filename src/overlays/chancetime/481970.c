#include "common.h"
#include "chancetime.h"

extern s32 chancetime_panelsShown;

extern s8 chancetime_exitStarted;
void chancetime_Cleanup(void);

void espAttrSet(u16, s32);

typedef struct {
    s8 first, second, third;
} CtmPick;
extern CtmPick chancetime_reelOrder;
extern u8 chancetime_reelOrderLastTwo[];
extern s8 chancetime_playerOrder[];
extern s8 chancetime_turnTier;
void chancetime_UpdateScene(omObjData *);
void chancetime_PlayerProc(void);
void chancetime_PairProc(void);
void chancetime_Trumpeter0Proc(void);
void chancetime_Trumpeter1Proc(void);
void chancetime_Trumpeter2Proc(void);
void chancetime_Trumpeter3Proc(void);
void chancetime_Trumpeter4Proc(void);
void chancetime_Trumpeter5Proc(void);
void chancetime_Trumpeter6Proc(void);
void chancetime_ReelsProc(void);
void chancetime_TradeProc(void);
void chancetime_CameraInit(void);
void chancetime_CheckExitRequest(void);
void chancetime_CreateBackground(void);

// Entry point: order the players, draw the block order and create every process.
void chancetime_Main(void) {
    omObjData *obj;
    s16 n;
    s16 p;
    s16 i;
    u32 r;
    u8 c;
    u8 t;

    n = 0;
    for (i = 0; i < 4; i++) {
        for (p = 0; p < 4; p++) {
            if (i == GwPlayer[p].group) {
                chancetime_playerOrder[n] = p;
                n++;
                if (n >= 4) {
                    goto done;
                }
            }
        }
        if (n >= 4) {
            break;
        }
    }
done:
    chancetime_turnTier = BoardGetTurnTier(-1);
    r = (u8)(rand8() % 10) + 1;
    if (r < 8) {
        chancetime_reelOrder.first = 2;
        chancetime_reelOrder.second = 0;
        chancetime_reelOrder.third = 1;
    } else if (r < 10) {
        chancetime_reelOrder.first = 0;
        chancetime_reelOrder.second = 1;
        chancetime_reelOrder.third = 2;
    } else {
        chancetime_reelOrder.first = 1;
        chancetime_reelOrder.second = 0;
        chancetime_reelOrder.third = 2;
    }
    for (i = 0; i < 5; i++) {
        if (rand8() & 1) {
            t = chancetime_reelOrderLastTwo[0];
            chancetime_reelOrderLastTwo[0] = chancetime_reelOrderLastTwo[1];
            chancetime_reelOrderLastTwo[1] = t;
        }
    }
    omInitObjMan(30, 20);
    HuWinInit();
    HmfSprInit(0x50);
    omCameraInitMulti(3);
    ScissorSet(0, 104.0f, 52.0f, 215.0f, 163.0f);
    ScissorSet(1, 0.0f, 0.0f, 320.0f, 240.0f);
    ScissorSet(2, 0.0f, 0.0f, 320.0f, 240.0f);
    for (i = 0; i < 3; i++) {
        ViewportSet(i, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
        Hu3DCamSetPerspective(i, 30.0f, 80.0f, 8000.0f);
    }
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 3;
    omAddPrcObj(chancetime_PlayerProc, 0x1001, 0x2000, 0);
    omAddPrcObj(chancetime_PairProc, 0x1001, 0x2000, 0);
    omAddPrcObj(chancetime_Trumpeter0Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter1Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter2Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter3Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter4Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter5Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_Trumpeter6Proc, 0x1001, 0x1000, 0);
    omAddPrcObj(chancetime_ReelsProc, 0x1001, 0x2000, 0);
    omAddPrcObj(chancetime_TradeProc, 0x1001, 0x2000, 0);
    omAddObj(0, 0, 0, -1, chancetime_UpdateScene);
    omAddObj(0, 0, 0, -1, (void (*)(omObjData *))chancetime_CheckExitRequest);
    chancetime_CameraInit();
    chancetime_CreateBackground();
    WipeCreateIn(0xFF, 16);
}

void chancetime_PlayerEnter(void);
s32 chancetime_PlayerReadyCheck(void);
void chancetime_PlayerHitStart(s8);
s32 chancetime_PlayerHitDoneCheck(void);
s32 chancetime_IntroDoneCheck(void);
void chancetime_MachineDropStart(void);
s32 chancetime_MachineReadyCheck(void);
void chancetime_ReelPromptStart(s8);
s32 chancetime_ReelSpinningCheck(void);
void chancetime_TradeStart(void);
s32 chancetime_TradeDoneCheck(void);
void chancetime_OpeningMessageStart(void);
s32 chancetime_OpeningDoneCheck(void);
extern s8 chancetime_sceneState;
extern s32 chancetime_sceneTimer;

// Run the whole event: the fanfare, the reel machine, the three blocks, then the trade.
void chancetime_UpdateScene(omObjData *obj) {
    f32 fov = 30.0f;
    s32 state = chancetime_sceneState;
    s8 i;

    switch (state) {
        case 0:
            chancetime_sceneTimer = 0;
            state++;
            break;
        case 1:
            if (chancetime_sceneTimer++ >= 7) {
                HuAudSeqPlay(0x42);
                HuAudFXPlay(0x4FF);
                chancetime_sceneTimer = 0;
                state++;
            }
            break;
        case 2:
            state += chancetime_IntroDoneCheck() != 0;
            break;
        case 3:
            if (++chancetime_sceneTimer >= 0) {
                chancetime_MachineDropStart();
                HuAudFXPlay(0x500);
                state++;
            }
            break;
        case 4:
            if (chancetime_MachineReadyCheck() == 1) {
                chancetime_sceneTimer = 0;
                state++;
            }
            break;
        case 5:
            chancetime_PlayerEnter();
            chancetime_sceneTimer = 0;
            state++;
            break;
        case 6:
            if (chancetime_PlayerReadyCheck() == 1) {
                chancetime_OpeningMessageStart();
                state++;
            }
            break;
        case 7:
            state += chancetime_OpeningDoneCheck() != 0;
            break;
        case 8:
            chancetime_ReelPromptStart(chancetime_reelOrder.first);
            state++;
            break;
        case 9:
            if (chancetime_ReelSpinningCheck() == 1) {
                chancetime_sceneTimer = 0;
                state++;
            }
            break;
        case 10:
            if (++chancetime_sceneTimer > 0) {
                chancetime_PlayerHitStart(chancetime_reelOrder.first);
                state++;
            }
            break;
        case 11:
            state += chancetime_PlayerHitDoneCheck() == 1;
            break;
        case 12:
            chancetime_ReelPromptStart(chancetime_reelOrder.second);
            state++;
            break;
        case 13:
            if (chancetime_ReelSpinningCheck() == 1) {
                chancetime_sceneTimer = 0;
                state++;
            }
            break;
        case 14:
            if (++chancetime_sceneTimer > 0) {
                chancetime_PlayerHitStart(chancetime_reelOrder.second);
                state++;
            }
            break;
        case 15:
            state += chancetime_PlayerHitDoneCheck() == 1;
            break;
        case 16:
            chancetime_ReelPromptStart(chancetime_reelOrder.third);
            state++;
            break;
        case 17:
            if (chancetime_ReelSpinningCheck() == 1) {
                chancetime_sceneTimer = 0;
                state++;
            }
            break;
        case 18:
            if (++chancetime_sceneTimer > 0) {
                chancetime_PlayerHitStart(chancetime_reelOrder.third);
                state++;
            }
            break;
        case 19:
            state += chancetime_PlayerHitDoneCheck() == 1;
            break;
        case 20:
            chancetime_TradeStart();
            state++;
            break;
        case 21:
            state += chancetime_TradeDoneCheck() != 0;
            break;
        case 22:
            WipeCreateOut(0, 20);
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            state++;
            break;
        case 23:
            if (WipeStatGet() == 0) {
                GMesClose();
                chancetime_Cleanup();
                omOvlReturnEx(1);
            }
            break;
    }
    chancetime_sceneState = state;
    for (i = 0; i < 4; i++) {
        CRotM[i] = CRot;
        CenterM[i] = Center;
        CZoomM[i] = CZoom;
        Hu3DCamSetPerspective(i, fov, 80.0f, 8000.0f);
    }
}

// Set the camera.
void chancetime_CameraInit(void) {
    CRot.x = 0.1f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 230.0f;
    Center.z = 920.0f;
    CZoom = 100.0f;
}

// When D_800D530C_main is set, wipe out and leave.
void chancetime_CheckExitRequest(void) {
    if (D_800D530C_main == 1) {
        if (chancetime_exitStarted == 0) {
            WipeCreateOut(0, 20);
            chancetime_exitStarted = 1;
        } else if (WipeStatGet() == 0) {
            HuAudSeqFadeOut(30);
            HuAudFXFadeOutAll(30);
            GMesClose();
            chancetime_Cleanup();
            omOvlReturnEx(1);
        }
    }
}

// Show the two background sprites.
void chancetime_CreateBackground(void) {
    u16 sprite;

    sprite = InitEspriteSlot(espFileLoad(0x1C0001), 0, 0);
    espPosSet(sprite, 160, 180);
    espAttrSet(sprite, 0x4000);
    sprite = InitEspriteSlot(espFileLoad(0x1C0005), 0, 0);
    espPosSet(sprite, 160, 60);
    espAttrSet(sprite, 0x4000);
}

// Close down shared things before leaving.
void chancetime_Cleanup(void) {
    HuWinAllKill();
    if (chancetime_panelsShown == 1) {
        MBStatusDuelClose();
    }
}
