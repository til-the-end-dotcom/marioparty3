#include "overlays/ovl_36.h"
#include "overlays/minigame.h"
#include "m254.h"
#include "gcc/memory.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/gamemes.h"
#include "game/gamework_data.h"
#include "game/hmflight.h"
#include "game/hmfman.h"
#include "game/wipe.h"
#include "mallocblock.h"
#include "include_asm.h"

#define PLAYERS_TOTAL 2

// C1F0
void omCameraInit(u8 arg0);
s32 omCameraViewAddMulti(s32 arg0);

// 14EA0
void HmfSprInit(s32);

// 20A20
void Hu3DAnimInit(s32);

// unknown
extern u16 D_800D530C_main;

enum {
    FGRP_CAMERA
};

void m254_InitEnvironment(void);
void m254_CreateMinigame(void);
void m254_CheckExitRequest(omObjData *object);
void m254_WaitExitWipeOut(omObjData *object);
void m254_ExitOverlay(omObjData *object);
void m254_InitMinigame(omObjData *object);
void m254_UpdateSystem(omObjData *object);
void m254_InitCourse(omObjData *object);
void m254_InitWalls(omObjData *object);
void m254_InitItems(omObjData *object);
void m254_InitPlayer(omObjData *object);
void m254_InitHud(omObjData *object);
void m254_InitEffects(omObjData *object);
void m254_InitCamera(FuncContext *ctx);
void m254_UpdateCameraFollow(FuncContext *ctx);
void m254_ExecMinigameStart(FuncContext *ctx);
void m254_BuildPath(Vec *, s16);
s16 m254_GetPathIndex(f32);
void m254_GenerateCourse(s32);

// BSS
typedef struct MotorPathPoint {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 length;
    /* 0x1C */ f32 invLength;
    /* 0x20 */ f32 dist;
} MotorPathPoint; // sizeof 0x24
typedef struct MotorPathPose {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
} MotorPathPose; // sizeof 0x1C
MotorPathPose m254_GetPathPose(s16, f32);
extern MotorPathPoint *m254_path;
extern MinigameData *m254_minigame; // m254_minigame
extern m254_Player *m254_players;
extern s16 m254_finishIndex;
extern s16 m254_courseNo;
extern s16 m254_playerId[];

extern Vec m254_coursePoints0[];
extern Vec m254_coursePoints1[];

extern s16 m254_startText[];
extern s16 m254_finishText[];
extern s16 m254_drawText[];

void m254_UpdateCameraAngles(void);

typedef struct MotorRooterExitWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 state;
} MotorRooterExitWork;

extern u16 m254_wallCount;

typedef struct MotorAnimData {
    /* 0x00 */ omObjData *object;
    /* 0x04 */ char unk04[0x2E];
    /* 0x32 */ s8 updateAnimation;
    /* 0x33 */ char unk33;
    /* 0x34 */ s16 motion;
} MotorAnimData;
extern s32 D_800A178C_main[][6];
typedef struct MotorMotionInfo {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[0x14];
} MotorMotionInfo; // sizeof 0x18
extern MotorMotionInfo *D_800CCF58_main;
omObjData *CharVoicePlayPanPlayer(u32, s16, s16);

typedef struct MotorWallAnimView {
    /* 0x00 */ omObjData *wallObj;
    /* 0x04 */ s16 wallSprites[21];
    /* 0x2E */ char unk2E[0x18];
    /* 0x46 */ s16 slotFrame[3];
} MotorWallAnimView;
typedef struct MotorWallAnimContext {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ MotorWallAnimView *view;
} MotorWallAnimContext;
void m254_BillModelFrameSet(u16 modelId, void *image, u16 frame);
void *HuSprResGet(s16 arg0);

extern s16 m254_winState;
extern s16 m254_drawState;
void m254_ExitOnWipeOut(MotorRooterExitWork *work);

typedef struct MotorBoostView {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ u32 flags;
    /* 0x0C */ char unk0C[4];
    /* 0x10 */ f32 speed;
    /* 0x14 */ s8 boostLevel;
    /* 0x15 */ char unk15[0x13];
    /* 0x28 */ s16 gaugeFade[18];
    /* 0x4C */ s16 boostTimer;
} MotorBoostView;
extern s16 m254_engineSe;
extern s16 m254_engineSePitch[];
extern s16 m254_boostTime[];

void m254_UpdateItems(omObjData *);
void m254_UpdateItemPickups(FuncContext *ctx);

typedef struct MotorModelTbl {
    /* 0x00 */ s32 file[2][2];
} MotorModelTbl;
extern MotorModelTbl m254_courseModelFiles;
void m254_UpdateCourse(omObjData *);

void Hu3DMtxRotApply(f32 *, f32, f32, f32);

void m254_ExecWinnerFinish(FuncContext *ctx);
void m254_ExecSpinOut(FuncContext *ctx);

void m254_PlaceItem(FuncContext *ctx);
void omVibrate(s16 player, s16 duration, s16 off, s16 on);
extern s16 m254_itemCount;

void m254_CheckCourseEnd(FuncContext *ctx);
void m254_ExecTimer(FuncContext *ctx);
void m254_UpdateComInput(FuncContext *ctx);
void m254_ExecEntrance(FuncContext *ctx);
extern s16 m254_startDelayDone;

void m254_UpdatePlayerPosition(FuncContext *ctx);
void m254_UpdateVehiclePosition(FuncContext *ctx);

f32 sqrtf(f32);

extern s32 m254_winFaceAnimFiles[];
extern const f64 m254_winCameraLead;
s16 HuCharTexAnimLoad(s16 model, s16 arg1, s16 arg2, s32 arg3);
void m254_ExecWinner(FuncContext *ctx);

typedef struct MotorSprite {
    /* 0x00 */ s8 state;
    /* 0x01 */ u8 groupId;
    /* 0x02 */ char unk02[4];
    /* 0x06 */ s16 alpha;
} MotorSprite; // sizeof 0x8
extern MotorSprite *m254_sprites;
extern s8 m254_gaugeFlashOn[];
extern s8 m254_gaugeFlashTimer[];
void HuSprAlphaSet(s16, s16, u16);

// Entry point of the overlay.
void m254_OverlayMain(void) {
    m254_InitEnvironment();
}

// Set up the two half-screen views and lights and create the first objects.
void m254_InitEnvironment(void) {
    omObjData *outView;

    Hu3DAnimInit(50);
    HmfSprInit(0x30);
    omInitObjMan(50, 0);
    omSysObjInit();
    outView = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    outView->work[0] = 2;
    omSetStatBit(outView, 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 152.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 60.0f, 40.0f, 4000.0f);
    ScissorSet(1, 168.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 60.0f, 40.0f, 4000.0f);
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    m254_CreateSystem();
    m254_CreateMinigame();
    omAddObj(100, 0, 0, -1, m254_InitMinigame);
    omAddObj(1000, 0, 0, -1, m254_CheckExitRequest);
    GMesPreload(m254_startText, 1);
    GMesPreload(m254_finishText, 1);
    GMesPreload(m254_drawText, 1);
}

// Find the two players, pick one of the two courses and lay out its items and walls.
void m254_CreateMinigame(void) {
    s16 player1Set = FALSE;
    s16 player2Set = FALSE;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            if (!player1Set) {
                m254_playerId[0] = i;
                player1Set = TRUE;
            }
        } else if (GwPlayer[i].group == 1) {
            if (!player2Set) {
                m254_playerId[1] = i;
                player2Set = TRUE;
            }
        }
    }
    m254_minigame = HuMemAllocTag(sizeof(MinigameData), 31000);
    memset(m254_minigame, 0, sizeof(MinigameData));
    m254_minigame->views = HuMemAllocTag(PLAYERS_TOTAL * sizeof(PlayerView), 31000);
    memset(m254_minigame->views, 0, PLAYERS_TOTAL * sizeof(PlayerView));
    m254_courseNo = (rand16() % 201) / 100;
    switch (m254_courseNo) {
        case 0:
            m254_finishIndex = 280;
            m254_BuildPath(m254_coursePoints0, 321);
            break;
        case 1:
            m254_finishIndex = 300;
            m254_BuildPath(m254_coursePoints1, 341);
            break;
        default:
            m254_finishIndex = 280;
            m254_BuildPath(m254_coursePoints0, 321);
            m254_courseNo = 0;
            break;
    }
    m254_GenerateCourse(0);
    m254_players = HuMemAllocTag(2 * sizeof(m254_Player), 31000); // PLAYERS_TOTAL?
    memset(m254_players, 0, 2 * sizeof(m254_Player));
}

// When practice is quit, start the wipe out.
void m254_CheckExitRequest(omObjData *object) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        object->func = m254_WaitExitWipeOut;
    }
}

// Wait for the wipe to finish.
void m254_WaitExitWipeOut(omObjData *object) {
    if (WipeStatGet() == 0) {
        object->func = m254_ExitOverlay;
    }
}

// Leave the minigame.
void m254_ExitOverlay(omObjData *object) {
    osViBlack(0);
    omOvlReturnEx(1);
}

// Keep both cameras' angles within 0 to 360 and run the camera functions.
void m254_UpdateCameraAngles(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        if (CRotM[i].x > 360.0f) {
            CRotM[i].x -= 360.0f;
        } else if (CRotM[i].x < 0.0f) {
            CRotM[i].x += 360.0f;
        }
        if (CRotM[i].y > 360.0f) {
            CRotM[i].y -= 360.0f;
        } else if (CRotM[i].y < 0.0f) {
            CRotM[i].y += 360.0f;
        }
    }
    m254_UpdateFuncGroup(0);
}

// Create the course, walls, items, HUD, effects and players for both sides, then wipe in.
void m254_InitMinigame(omObjData *object) {
    s16 i;

    Hu3DFogSet(0x3CA, 1000, 0xFF, 0xFF, 0xFF);
    MgPhysicsInit();
    MgShadowTypeSet(1);
    for (i = 0; i < 2; i++) {
        D_800EC1C0_minigame[i] = omAddObj(10, 2, 0, -1, m254_InitCourse);
        m254_minigame->views[i].wallObj = omAddObj(100, 21, 0, -1, m254_InitWalls);
        m254_minigame->views[i].itemObj = omAddObj(200, 15, 0, -1, m254_InitItems);
        omAddObj(500, 1, 0, -1, m254_InitHud);
        omAddObj(800, 5, 0, -1, m254_InitEffects);
        D_800EC598_minigame[i] = m254_players[i].object = omAddObj(300, 11, 40, -1, m254_InitPlayer);
    }
    memset(&m254_minigame->work, 0, sizeof(m254_minigame->work));
    m254_SetFunc(FGRP_CAMERA, 0, -1, NULL, m254_InitCamera, 0, FALSE);
    m254_SetFunc(1, 0, -1, NULL, m254_ExecMinigameStart, 0, FALSE);
    WipeCreateIn(0xFF, 0x10);
    object->func = m254_UpdateSystem;
}

// Every frame: run the game functions and the cameras.
void m254_UpdateSystem(omObjData *object) {
    m254_UpdateFuncGroup(1);
    m254_UpdateCameraAngles();
}

// Load one side's copy of the course model.
void m254_InitCourse(omObjData *object) {
    s32 modelAttr = 0x99;
    MotorModelTbl files = m254_courseModelFiles;
    s16 count[2] = { 2, 2 };
    s16 i;
    s16 cam;

    object->work[0] = m254_minigame->work.count[0];
    for (i = 0; i < count[m254_courseNo]; i++) {
        if (object->work[0] == 0) {
            object->model[i] = ModelRead3(files.file[m254_courseNo][i] | 0x570000, modelAttr);
        } else {
            object->model[i] = Hu3DModelLink(D_800EC1C0_minigame[0]->model[i]);
        }
        Hu3DModelPosSet(object->model[i], 0.0f, 0.0f, 0.0f);
    }
    m254_SyncWithModel(object);
    cam = 2;
    if (object->work[0] == 0) {
        cam = 1;
    }
    for (i = 0; i < count[m254_courseNo]; i++) {
        Hu3DModelCameraSet(object->model[i], cam);
    }
    m254_minigame->work.count[0]++;
    object->func = m254_UpdateCourse;
}

// Every frame: keep the object in step with its model.
void m254_UpdateCourse(omObjData *object) {
    m254_SyncWithModel(object);
}

typedef struct MotorReelFiles {
    /* 0x00 */ s32 file[7];
} MotorReelFiles;
extern MotorReelFiles m254_wallSpriteFiles;
s16 espFileLoad(s32);
void *HuSprResGet(s16);
s16 m254_CreateFrameBillModel(void *, f32);
void m254_SetWallGaps(PlayerView *view, s16 col);
void m254_PlaceWall(FuncContext *ctx);
void m254_AnimateWalls(MotorWallAnimContext *owner);
void m254_UpdateWallHits(FuncContext *ctx);
void m254_UpdateWalls(omObjData *object);

// Load one side's three wall slots and start their functions.
void m254_InitWalls(omObjData *object) {
    MotorReelFiles files = m254_wallSpriteFiles;
    PlayerView *view;
    FuncContext *ctx;
    s16 spr;
    s16 i;
    s16 j;
    s16 k;
    s16 cam;

    object->work[0] = m254_minigame->work.count[1];
    view = &m254_minigame->views[object->work[0]];
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 7; j++) {
            m254_minigame->views[object->work[0]].wallSprites[i * 7 + j] = spr = espFileLoad(files.file[j] | 0x570000);
            object->model[i * 7 + j] = m254_CreateFrameBillModel(HuSprResGet(spr), 1.0f);
            Hu3DModelScaleSet(object->model[i * 7 + j], 2.0f, 2.0f, 2.0f);
        }
        view->slotWall[i] = view->nextWall++;
        if (view->nextWall > (s16)m254_wallCount) {
            for (j = i * 7; j < i * 7 + 7; j++) {
                Hu3DModelAttrChange(object->model[j], 4, 4);
            }
            view->slotWall[i] = -1;
        } else {
            m254_SetWallGaps(view, i);
        }
        view->slotFrame[i] = rand16() % 3;
    }
    cam = 2;
    if (object->work[0] == 0) {
        cam = 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 7; j++) {
            Hu3DModelCameraSet(object->model[i * 7 + j], cam);
        }
    }
    m254_minigame->work.count[1]++;
    m254_SetFunc(2, 6, -1, &m254_minigame->views[object->work[0]], (void (*)(FuncContext *))m254_AnimateWalls, object->work[0], 0);
    ctx = m254_SetFunc(2, 7, -1, &m254_minigame->views[object->work[0]], m254_UpdateWallHits, object->work[0], 0);
    for (k = 0; k < 3; k++) {
        ctx->work.s16[0] = k;
        m254_PlaceWall(ctx);
    }
    m254_SyncWithModel(object);
    object->func = m254_UpdateWalls;
}

// Every frame: run the wall functions.
void m254_UpdateWalls(omObjData *object) {
    m254_UpdateFuncGroup(2);
    m254_SyncWithModel(object);
}

// Load one side's 15 item models.
void m254_InitItems(omObjData *object) {
    s32 modelAttr = 0x99;
    PlayerView *view;
    s16 i;
    s16 cam;

    object->work[0] = m254_minigame->work.count[3];
    view = &m254_minigame->views[object->work[0]];
    for (i = 0; i < 15; i++) {
        if (object->work[0] == 0) {
            object->model[i] = ModelRead3(0x570002, modelAttr);
        } else {
            object->model[i] = Hu3DModelLink(m254_minigame->views->itemObj->model[i]);
        }
        view->modelItem[i] = view->nextItem++;
        Hu3DModelScaleSet(object->model[i], 0.7f, 0.7f, 0.7f);
    }
    m254_SyncWithModel(object);
    cam = 2;
    if (object->work[0] == 0) {
        cam = 1;
    }
    for (i = 0; i < 15; i++) {
        Hu3DModelCameraSet(object->model[i], cam);
    }
    m254_minigame->work.count[3]++;
    m254_SetFunc(3, 5, -1, object, m254_UpdateItemPickups, 0, 0);
    object->func = m254_UpdateItems;
}

// Every frame: run the item functions.
void m254_UpdateItems(omObjData *object) {
    m254_UpdateFuncGroup(3);
    m254_SyncWithModel(object);
}

typedef struct MotorSetupSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 padId;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s32 flags;
    /* 0x0C */ f32 dist;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ u8 boostLevel;
    /* 0x15 */ char unk15;
    /* 0x16 */ s16 lane;
    /* 0x18 */ char unk18[0x74];
} MotorSetupSlot;
typedef struct MotorSetupData {
    /* 0x00 */ char unk00[0x57];
    /* 0x57 */ s8 padId;
} MotorSetupData;
void m254_UpdatePlayer(omObjData *);
void m254_CheckSteerInput(FuncContext *ctx);
void m254_UpdateBoost(FuncContext *ctx);
void m254_UpdatePlayerAnimation(FuncContext *ctx);
void m254_SetPlayerMotion(m254_Player *player, s16 motion, u8 update);

// Load a player's character, vehicle and shadow and add the player's functions.
void m254_InitPlayer(omObjData *object) {
    s32 vehicleFiles[2];
    s32 modelAttr;
    s16 chr;
    s32 charFile;
    s32 charFile2;
    MotorSetupData *data;
    s16 i;
    s16 cam;

    vehicleFiles[0] = 0;
    vehicleFiles[1] = 1;
    modelAttr = 0x289;
    object->work[0] = D_800EC280_minigame;
    object->work[1] = m254_playerId[D_800EC280_minigame];
    chr = GwPlayer[object->work[1]].chr;
    charFile = D_800A178C_main[GwPlayer[object->work[1]].chr][0];
    charFile2 = D_800A178C_main[GwPlayer[object->work[1]].chr][2];
    MgPlayerCreate(object, charFile, charFile2, object->work[1], modelAttr, 0x299);
    Hu3DModelAttrChange(object->model[1], 4, 4);
    Hu3DModelScaleSet(object->model[1], 0.2f, 0.2f, 0.2f);
    object->model[9] = ModelRead3(vehicleFiles[object->work[0]] | 0x570000, 0x299);
    Hu3DModelAttrChange(object->model[9], 4, 0);
    object->model[10] = ModelRead3(9, 0x99);
    Hu3DModelScaleSet(object->model[10], 0.4f, 0.4f, 0.4f);
    MgPlayerMotionRegisterData(object, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(object, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(object, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x3E7);
    MgPlayerMotionRegisterData(object, 0x15, HuCharDataIdGet(chr, 0x1F), 1, 0x3E7);
    MgPlayerMotionRegisterData(object, 0x26, HuCharDataIdGet(chr, 0x27), 1, 0);
    MgPlayerMotionRegisterData(object, 0x27, HuCharDataIdGet(chr, 0x28), 1, 0x63);
    object->trans.x = 0.0f;
    object->trans.y = -56.0f;
    object->trans.z = 100.0f;
    object->rot.y = 180.0f;
    object->scale.x = object->scale.y = object->scale.z = 0.2f;
    Hu3DModelPosSet(object->model[9], 0.0f, 0.0f, 200.0f);
    Hu3DModelRotSet(object->model[9], 0.0f, 180.0f, 0.0f);
    Hu3DModelAttrChange(object->model[10], 4, 4);
    m254_SetPlayerMotion(&m254_players[object->work[0]], 0x26, 1);
    D_800EC280_minigame++;
    data = object->data;
    ((MotorSetupSlot *)m254_players)[object->work[0]].flags = 1;
    ((MotorSetupSlot *)m254_players)[object->work[0]].padId = data->padId;
    ((MotorSetupSlot *)m254_players)[object->work[0]].lane = 0;
    ((MotorSetupSlot *)m254_players)[object->work[0]].boostLevel = 1;
    cam = 2;
    if (object->work[0] == 0) {
        cam = 1;
    }
    for (i = 0; i < 11; i++) {
        Hu3DModelCameraSet(object->model[i], cam);
    }
    m254_SetFunc(object->work[0] + 4, 5, -1, &m254_players[object->work[0]], m254_CheckSteerInput, 0, 0);
    m254_SetFunc(object->work[0] + 4, 9, -1, &m254_players[object->work[0]], m254_UpdatePlayerAnimation, 0, 0);
    m254_SetFunc(object->work[0] + 4, 4, -1, &m254_players[object->work[0]], m254_UpdateBoost, 0, 0);
    object->func = m254_UpdatePlayer;
}

// Every frame: run a player's functions.
void m254_UpdatePlayer(omObjData *obj) {
    m254_UpdateFuncGroup(obj->work[0] + 4);
    MgPlayerMotionUpdate(obj);
    if (obj->rot.x >= 360.0f) {
        obj->rot.x -= 360.0f;
    }
    if (obj->rot.x < 0.0f) {
        obj->rot.x += 360.0f;
    }
    if (obj->rot.y >= 360.0f) {
        obj->rot.y -= 360.0f;
    }
    if (obj->rot.y < 0.0f) {
        obj->rot.y += 360.0f;
    }
    if (obj->rot.z >= 360.0f) {
        obj->rot.z -= 360.0f;
    }
    if (obj->rot.z < 0.0f) {
        obj->rot.z += 360.0f;
    }
}

typedef struct MotorNameFiles {
    /* 0x00 */ s32 file[8];
} MotorNameFiles;
extern MotorNameFiles m254_mapIconFiles;
void m254_UpdateHud(void);

// Set up one side's boost gauge, progress bar and wall marks.
void m254_InitHud(omObjData *object) {
    MotorNameFiles files = m254_mapIconFiles;
    s16 spr;
    s16 i;
    f32 y;

    object->work[0] = m254_minigame->work.count[2];
    object->work[1] = m254_playerId[object->work[0]];
    m254_SetSpriteDispOn(m254_SetSprite(0xFFFF, 0x57, 7, 0, 0), 160, 120);
    for (i = 0; i < 5; i++) {
        spr = m254_SetSprite(0xFFFF, 0x21, 0x18, 0, 0);
        if (object->work[0] == 0) {
            m254_SetSpriteDispOn(spr, (s16)(i * 10 + 35), 25);
        } else {
            m254_SetSpriteDispOn(spr, (s16)(285 - i * 10), 25);
        }
    }
    for (i = 0; i < 5; i++) {
        spr = m254_players[object->work[0]].gaugeSprites[i] = m254_SetSprite(0xFFF, 0x21, 0x19, 0, 0x1000);
        if (object->work[0] == 0) {
            m254_SetSpriteDispOn(spr, (s16)(i * 10 + 35), 25);
        } else {
            m254_SetSpriteDispOn(spr, (s16)(285 - (4 - i) * 10), 25);
        }
        if (i == 0) {
            m254_sprites[spr].alpha = 255;
        } else {
            m254_sprites[spr].alpha = 0;
        }
        HuSprAlphaSet(m254_sprites[spr].groupId, 0, (u8)m254_sprites[spr].alpha);
        m254_players[object->work[0]].gaugeFade[i] = 0;
    }
    m254_players[object->work[0]].mapIconSprite = spr = m254_SetSprite(0xFFF, 0x21, files.file[GwPlayer[m254_playerId[object->work[0]]].chr], 0, 0);
    m254_SetSpriteDispOn(spr, (s16)(object->work[0] * 16 + 152), 220);
    for (i = 0; i < (s16)m254_wallCount; i++) {
        y = 220 - (s16)((m254_path[m254_minigame->views[object->work[0]].wallPos[i]].dist / m254_minigame->finishDist) * 180.0f);
        spr = m254_SetSprite(0xEFFF, 0x57, 0x11, 0, 0);
        m254_SetSpriteDispOn(spr, (s16)(object->work[0] * 16 + 152), (s16)y);
    }
    m254_minigame->work.count[2]++;
    object->func = (void (*)(omObjData *))m254_UpdateHud;
}

// Fade or flash the boost gauges and move the progress bar icons.
void m254_UpdateHud(void) {
    m254_Player *player = m254_players;
    MotorSprite *sprite;
    s16 busy;
    s16 i;
    s16 j;
    s16 x;
    s16 y;
    for (i = 0; i < 2; i++, player++) {
        busy = FALSE;
        for (j = 0; j < 5; j++) {
            if (player->gaugeFade[j] != 0) {
                busy = TRUE;
            }
        }
        if (!busy && player->boostLevel == 5) {
            if (m254_gaugeFlashOn[i] == 0) {
                for (j = 0; j < 5; j++) {
                    sprite = &m254_sprites[player->gaugeSprites[j]];
                    HuSprAlphaSet(sprite->groupId, 0, 0);
                }
                if (++m254_gaugeFlashTimer[i] >= 3) {
                    m254_gaugeFlashTimer[i] = 0;
                    m254_gaugeFlashOn[i] = 1;
                }
            } else {
                for (j = 0; j < 5; j++) {
                    sprite = &m254_sprites[player->gaugeSprites[j]];
                    HuSprAlphaSet(sprite->groupId, 0, 0xFF);
                }
                if (++m254_gaugeFlashTimer[i] >= 3) {
                    m254_gaugeFlashTimer[i] = 0;
                    m254_gaugeFlashOn[i] = 0;
                }
            }
        } else {
            for (j = 0; j < 5; j++) {
                sprite = &m254_sprites[player->gaugeSprites[j]];
                if (player->gaugeFade[j] == 0) {
                    HuSprAlphaSet(sprite->groupId, 0, (u8)sprite->alpha);
                } else if (player->gaugeFade[j] == 1) {
                    sprite->alpha += 10;
                    if (sprite->alpha >= 0xFF) {
                        sprite->alpha = 0xFF;
                        player->gaugeFade[j] = 0;
                    }
                    HuSprAlphaSet(sprite->groupId, 0, (u8)sprite->alpha);
                } else {
                    sprite->alpha -= 10;
                    if (sprite->alpha <= 0) {
                        sprite->alpha = 0;
                        player->gaugeFade[j] = 0;
                    }
                    HuSprAlphaSet(sprite->groupId, 0, (u8)sprite->alpha);
                }
            }
        }
        if (!(player->flags & 0x40)) {
            y = 0xDC - (s32)((player->dist / m254_minigame->finishDist) * 180.0f);
            x = i * 16 + 0x98;
            m254_SetSpriteDispOn(player->mapIconSprite, x, y);
        }
    }
}

extern u8 m254_effectColor[];
s16 espFileLoad(s32);
void *HuSprResGet(s16);
void m254_UpdateEffects(omObjData *);
s16 m254_CreateFrameBillModel(void *, f32);
s16 m254_CreateTintBillModel(void *, void *);

// Load one side's effect billboards, hidden.
void m254_InitEffects(omObjData *object) {
    s16 cam;
    s16 spr;
    s16 i;

    object->work[0] = m254_minigame->work.count[6];
    for (i = 0; i < 4; i++) {
        m254_minigame->views[object->work[0]].effectSprites[i] = spr = espFileLoad(0x570010);
        object->model[i] = m254_CreateTintBillModel(HuSprResGet(spr), m254_effectColor);
        Hu3DModelScaleSet(object->model[i], 2.0f, 2.0f, 1.0f);
        Hu3DModelAttrChange(object->model[i], 4, 4);
        m254_minigame->views[object->work[0]].effectFrames[i] = 0;
        m254_minigame->views[object->work[0]].burstDelay[i] = ((rand8() << 8) | rand8()) % 11;
        m254_minigame->views[object->work[0]].burstRepeat[i] = 0;
    }
    m254_minigame->views[object->work[0]].burstDoneCount = 0;
    m254_minigame->views[object->work[0]].effectSprites[i] = spr = espFileLoad(0x57000F);
    object->model[i] = m254_CreateFrameBillModel(HuSprResGet(spr), 1.0f);
    Hu3DModelScaleSet(object->model[i], 1.5f, 1.5f, 1.0f);
    Hu3DModelAttrChange(object->model[i], 4, 4);
    m254_minigame->views[object->work[0]].effectFrames[i] = 0;
    m254_SyncWithModel(object);
    cam = 2;
    if (object->work[0] == 0) {
        cam = 1;
    }
    for (i = 0; i < 5; i++) {
        Hu3DModelCameraSet(object->model[i], cam);
    }
    m254_minigame->work.count[6]++;
    object->func = m254_UpdateEffects;
}

void m254_PlaceEffect(omObjData *, s16, s16);
void m254_BillModelFrameColorSet(u16, void *, u16, u8 *);

// Play the pickup, hit and ending effects asked for in the player's effect flags.
void m254_UpdateEffects(omObjData *object) {
    s16 id = object->work[0];
    PlayerView *view = &m254_minigame->views[id];
    m254_Player *player = &m254_players[id];
    s16 i = 0;
    s16 j;

    if (player->speed == 0.0f) {
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrChange(object->model[i], 4, 4);
        }
        return;
    }
    if (player->effectFlags & 4) {
        for (i = 0; i < 4; i++) {
            if (view->burstDelay[i] != 99 && ++m254_minigame->work.count[id * 4 + i] > view->burstDelay[i]) {
                Hu3DModelAttrChange(object->model[i], 4, 0);
                m254_PlaceEffect(object, 4, i);
                m254_BillModelFrameColorSet(object->model[i], HuSprResGet(view->effectSprites[i]), view->effectFrames[i], m254_effectColor);
                if (++view->effectFrames[i] >= 15) {
                    if (view->burstRepeat[i] == 0) {
                        view->burstRepeat[i] = 1;
                        view->effectFrames[i] = 0;
                    } else {
                        Hu3DModelAttrChange(object->model[i], 4, 4);
                        m254_minigame->work.count[id * 4 + i] = 0;
                        view->burstDelay[i] = 99;
                        view->effectFrames[i] = 0;
                        if (++view->burstDoneCount >= 4) {
                            for (j = 0; j < 4; j++) {
                                view->burstRepeat[j] = 0;
                                view->burstDelay[j] = rand16() % 11;
                            }
                            player->effectFlags &= ~4;
                        }
                    }
                }
            }
        }
    } else if (player->effectFlags & 1) {
        Hu3DModelAttrChange(object->model[0], 4, 0);
        m254_PlaceEffect(object, 1, 0);
        m254_BillModelFrameColorSet(object->model[0], HuSprResGet(view->effectSprites[0]), view->effectFrames[0], m254_effectColor);
        if (++view->effectFrames[0] >= 15) {
            Hu3DModelAttrChange(object->model[0], 4, 4);
            player->effectFlags &= ~1;
            view->effectFrames[0] = 0;
        }
    }
    if (player->effectFlags & 2) {
        Hu3DModelAttrChange(object->model[4], 4, 0);
        m254_PlaceEffect(object, 2, 4);
        m254_BillModelFrameSet(object->model[4], HuSprResGet(view->effectSprites[4]), view->effectFrames[4]);
        if (++m254_minigame->work.effectTimer[object->work[0]] >= 2) {
            m254_minigame->work.effectTimer[object->work[0]] = 0;
            if (++view->effectFrames[4] >= 5) {
                Hu3DModelAttrChange(object->model[4], 4, 4);
                player->effectFlags &= ~2;
                view->effectFrames[4] = 0;
            }
        }
    }
    m254_SyncWithModel(object);
}

// Start both cameras at the beginning of the course.
void m254_InitCamera(FuncContext *ctx) {
    s16 i;

    for (i = 0; i < 2; i++) {
        CZoomM[i] = 100.0f;
        CenterM[i].x = m254_path->center.x;
        CenterM[i].y = m254_path->center.y;
        CenterM[i].z = m254_path->center.z;
        CRotM[i].x = m254_path->rot.x - 180.0f;
        CRotM[i].y = m254_path->rot.y;
        CRotM[i].z = m254_path->rot.z;
    }
    m254_ResetFunc(FGRP_CAMERA, ctx);
    m254_SetFunc(FGRP_CAMERA, 0, -1, NULL, m254_UpdateCameraFollow, 0, FALSE);
}

// Move each camera along the path with its player.
void m254_UpdateCameraFollow(FuncContext *ctx) {
    PlayerView *view;
    m254_Player *player;
    MotorPathPose pose;
    s16 pathIndex;
    s16 i;

    view = m254_minigame->views;
    player = m254_players;
    for (i = 0; i < 2; i++, player++, view++) {
        if (player->flags & 0x80) {
            continue;
        }
        pathIndex = m254_GetPathIndex(player->dist);
        pose = m254_GetPathPose(pathIndex, player->dist);
        CenterM[i].x = pose.pos.x;
        CenterM[i].y = pose.pos.y;
        CenterM[i].z = pose.pos.z;
        CRotM[i].x = pose.rot.x - 180.0f;
        CRotM[i].y = pose.rot.y;
        CRotM[i].z = pose.rot.z;
        if (CRotM[i].x > 360.0f) {
            CRotM[i].x -= 360.0f;
        } else if (CRotM[i].x < 0.0f) {
            CRotM[i].x += 360.0f;
        }
        if (CRotM[i].y > 360.0f) {
            CRotM[i].y -= 360.0f;
        } else if (CRotM[i].y < 0.0f) {
            CRotM[i].y += 360.0f;
        }
        player->pathIndex = pathIndex + 1;
        view->camPathIndex = pathIndex;
    }
}

// Swing the winner's camera ahead to look at them.
void m254_ExecCameraToWinner(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *object = player->object;
    s16 view = object->work[0];
    MotorPathPose pose;
    f32 t;
    s32 motion;

    if (ctx->state == 0) {
        pose = m254_GetPathPose(m254_GetPathIndex(player->dist + m254_winCameraLead), player->dist + m254_winCameraLead);
        ctx->work.f32[0] = pose.pos.x;
        ctx->work.f32[1] = pose.pos.y - 30.0;
        ctx->work.f32[2] = pose.pos.z;
        player->startPos.x = CenterM[view].x;
        player->startPos.y = CenterM[view].y;
        player->startPos.z = CenterM[view].z;
        ctx->work.s8[0] = ctx->work.s8[1] = ctx->work.s8[2] = 0;
        ctx->state = 1;
    }
    t = ctx->work.s8[0] / 30.0f;
    t = sindf(t * 90.0f);
    t = (t > 1.0f) ? 1.0f : t;
    CenterM[view].x = (ctx->work.f32[0] - player->startPos.x) * t + player->startPos.x;
    CenterM[view].y = (ctx->work.f32[1] - player->startPos.y) * t + player->startPos.y;
    CenterM[view].z = (ctx->work.f32[2] - player->startPos.z) * t + player->startPos.z;
    ctx->work.s8[0]++;
    if (ctx->work.s8[0] > 30) {
        motion = m254_winFaceAnimFiles[GwPlayer[m254_playerId[object->work[0]]].chr];
        HuCharTexAnimLoad(object->model[0], 2, GwPlayer[m254_playerId[object->work[0]]].chr, motion);
        m254_SetPlayerMotion(player, 0xD, 1);
        m254_ResetFunc(0, ctx);
        m254_SetFunc(1, 0, -1, player, m254_ExecWinner, 0, FALSE);
    }
}

// When a player reaches the finish, pick the winner (at random on a tie) and start both endings.
void m254_CheckCourseEnd(FuncContext *ctx) {
    m254_Player *player = m254_players;
    s16 count = 0;
    s16 reached[2] = { -1, -1 };
    s16 i;
    s16 loser;

    for (i = 0; i < 2; i++, player++) {
        if (!(player->flags & 0x40) && player->pathIndex == m254_finishIndex) {
            reached[count] = i;
            count++;
        }
    }
    if (count != 0) {
        if (count == 2) {
            i = ((rand8() << 8) | rand8()) % 2;
        } else {
            i = reached[0];
        }
        loser = i == 0;
        m254_players[i].flags |= 0x50;
        m254_players[loser].flags |= 0x41;
        HuAudSeqFadeOut(120);
        GMesCreate(0x11);
        GMesTimerEnd();
        m254_minigame->work.timerStop = 99.0f;
        m254_SetFunc(m254_players[i].object->work[0] + 4, 5, -1, &m254_players[i], m254_ExecWinnerFinish, 0, 0);
        m254_SetFunc(m254_players[loser].object->work[0] + 4, 5, -1, &m254_players[loser], m254_ExecSpinOut, 0, 0);
        m254_ResetFunc(1, ctx);
    }
}

void m254_ExecDraw(FuncContext *ctx);
void m254_ExecSpinOut(FuncContext *ctx);

// Count down 60 seconds. If time runs out, both players spin out.
void m254_ExecTimer(FuncContext *ctx) {
    s16 i;

    switch (ctx->state) {
        case 0:
            m254_minigame->timeLeft = 1800.0f;
            GMesCreate(0x1A, m254_minigame->timeLeft / 30.0f, 0xA0, 0x1C);
            GMesTimerValueSet((m254_minigame->timeLeft + 29.0f) / 30.0f);
            ctx->state = 1;
            break;
        case 1:
            if (m254_minigame->work.timerStop != 99.0f) {
                m254_minigame->timeLeft -= 1.0f;
                GMesTimerValueSet((m254_minigame->timeLeft + 29.0f) * (1.0f / 30.0f));
                if (m254_minigame->timeLeft < 0.0f) {
                    GMesTimerEnd();
                    m254_ResetFunc(1, ctx);
                    m254_SetFunc(1, 0, -1, NULL, m254_ExecDraw, 0, FALSE);
                    for (i = 0; i < 2; i++) {
                        m254_players[i].flags |= 0x41;
                        m254_SetFunc(m254_players[i].object->work[0] + 4, 5, -1, &m254_players[i], m254_ExecSpinOut, 0, FALSE);
                    }
                }
            }
            break;
    }
}

// Bring the players in, show START and give them control.
void m254_ExecMinigameStart(FuncContext *ctx) {
    m254_Player *player = m254_players;
    s16 i;

    if (ctx->state == 0) {
        ctx->work.s16[0] = 0;
        ctx->state = 1;
    }
    switch (++ctx->work.s16[0]) {
        case 10:
            for (i = 0; i < 2; i++, player++) {
                m254_SetFunc(i + 4, 0, -1, player, m254_ExecEntrance, 0, FALSE);
            }
            break;
        case 110:
            GMesCreate(6);
            HuAudFXPlay(0xE);
            HuAudSeqPlay(0x37);
            break;
        case 130:
            m254_startDelayDone = 1;
            break;
        default:
            if (m254_startDelayDone != 0 && GMesStatGet() == 2) {
                m254_SetFunc(1, 0, -1, NULL, m254_ExecTimer, 0, FALSE);
                for (i = 0; i < 2; i++, player++) {
                    player->flags = (player->flags & ~1) | 0x120;
                    player->speed = 1.0f;
                    player->boostTimer = 0;
                    if (GwPlayer[m254_playerId[i]].stat & 1) {
                        player->isCpu = 1;
                        m254_SetFunc(i + 4, 0, -1, player, m254_UpdateComInput, 0, FALSE);
                    } else {
                        player->isCpu = 0;
                    }
                }
                m254_ResetFunc(1, ctx);
                m254_SetFunc(1, 1, -1, NULL, m254_CheckCourseEnd, 0, FALSE);
            }
            break;
    }
}

// Show the win message and give the winner 10 coins, then leave.
void m254_ExecWinner(FuncContext *ctx) {
    omObjData *object = ((m254_Player *)ctx->data)->object;
    s16 count;

    if (m254_winState >= 2) {
        if (GMesStatGet() == 0) {
            m254_winState = 3;
        }
        if (m254_winState == 3) {
            if (++ctx->work.s16[0] >= 15) {
                m254_ResetFunc(1, ctx);
                m254_SetFunc(1, 0, -1, NULL, (void (*)(FuncContext *))m254_ExitOnWipeOut, 0, TRUE);
            }
        }
    } else {
        count = ctx->work.s16[0]++;
        if (count == 0) {
            HuAudSeqPlay(0x67);
            GMesCreate(0x16, GwPlayer[m254_playerId[object->work[0]]].chr);
            GwPlayer[m254_playerId[object->work[0]]].bonusCoin += 10;
        }
        if (GMesStatGet() != 0) {
            ctx->work.s16[0] = 0;
            m254_winState = 2;
        }
    }
}

// Show the finish and draw messages, then leave.
void m254_ExecDraw(FuncContext *ctx) {
    s16 count;

    if (m254_drawState >= 2) {
        if (GMesStatGet() == 0) {
            m254_drawState = 3;
        }
        if (m254_drawState == 3) {
            if (++ctx->work.s16[0] >= 15) {
                m254_ResetFunc(1, ctx);
                m254_SetFunc(1, 0, -1, NULL, (void (*)(FuncContext *))m254_ExitOnWipeOut, 0, TRUE);
            }
        }
    } else if (m254_drawState == 1) {
        count = ctx->work.s16[0]++;
        if (count == 15) {
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
        }
        if (GMesStatGet() != 0) {
            ctx->work.s16[0] = 0;
            m254_drawState = 2;
        }
    } else {
        count = ctx->work.s16[0]++;
        if (count == 0) {
            HuAudSeqFadeOut(120);
            GMesCreate(0x11);
        } else if (GMesStatGet() == 0) {
            ctx->work.s16[0] = 0;
            m254_drawState = 1;
        }
    }
}

// Wipe out and leave the minigame.
void m254_ExitOnWipeOut(MotorRooterExitWork *work) {
    switch (work->state) {
        case 0:
            WipeCreateOut(0, 20);
            work->state = 1;
            break;
        case 1:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
}

// Arrange a wall's seven pieces around the course, leaving its openings.
void m254_PlaceWall(FuncContext *ctx) {
    f32 rotX[16];
    f32 rotY[16];
    f32 mtx[16];
    Vec ofs;
    f32 pos[3];
    PlayerView *view = ctx->data;
    omObjData *object = view->wallObj;
    s16 lane = 0;
    s16 lanes0[7] = { 0, 1, 2, 3, -1, -2, -3 };
    s16 lanes2[7] = { 0, 1, 99, 2, -1, -2, -3 };
    s16 lanes3[7] = { 0, 1, 2, 3, -1, 99, -2 };
    s16 lanes1[7] = { 0, 1, 99, 2, -1, 99, -2 };
    s16 slot = view->slotWall[ctx->work.s16[0]];
    HmfModel *model;
    MotorPathPoint *point;
    s16 i;
    f32 angle;
    f32 pitch;

    for (i = 0; i < 7; i++) {
        model = &HmfModelData[object->model[ctx->work.s16[0] * 7 + i]];
        switch (view->wallType[slot]) {
            case 0:
                lane = view->wallLane[slot] + lanes0[i];
                break;
            case 1:
                lane = view->wallLane[slot] + lanes1[i];
                break;
            case 2:
                lane = view->wallLane[slot] + lanes2[i];
                break;
            case 3:
                lane = view->wallLane[slot] + lanes3[i];
                break;
        }
        if (lane > 50) {
            Hu3DModelPosSet(object->model[ctx->work.s16[0] * 7 + i], 0.0f, 200.0f, 0.0f);
            Hu3DModelAttrChange(object->model[ctx->work.s16[0] * 7 + i], 4, 4);
        } else {
            if (lane >= 8) {
                lane -= 8;
            }
            if (lane < 0) {
                lane += 8;
            }
            angle = lane * 45.0f;
            ofs.x = sindf(angle) * (80.0 * 0.7f);
            ofs.y = -cosdf(angle) * (80.0 * 0.7f);
            ofs.z = 0.0f;
            point = &m254_path[view->wallPos[slot]];
            pitch = point->rot.x - 180.0f;
            m254_MakeRotXMtx(rotX, pitch);
            m254_MakeRotYMtx(rotY, point->rot.y);
            m254_MultiplyMtx(rotX, rotY, mtx);
            m254_RotateOffset(mtx, &ofs, pos);
            model->pos.x = point->center.x + pos[0];
            model->pos.y = point->center.y + pos[1];
            model->pos.z = point->center.z + pos[2];
            model->rot.x = pitch;
            model->rot.y = point->rot.y;
            m254_MakeIdentityMtx((f32 *)model->mtx);
            Hu3DMtxRotApply((f32 *)model->mtx, 0.0f, 0.0f, angle);
        }
    }
}

// Step the wall pieces through their animation.
void m254_AnimateWalls(MotorWallAnimContext *ctx) {
    MotorWallAnimView *view = ctx->view;
    omObjData *obj = view->wallObj;
    s16 row;
    s16 col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 7; col++) {
            m254_BillModelFrameSet(obj->model[row * 7 + col], HuSprResGet(view->wallSprites[row * 7 + col]), view->slotFrame[row]);
        }
        view->slotFrame[row] = (view->slotFrame[row] + 1 >= 5) ? 0 : view->slotFrame[row] + 1;
    }
}

void m254_SetWallGaps(PlayerView *view, s16 col);
void m254_PlaceWall(FuncContext *ctx);

// Show nearby walls, take boost from a player who hits one, recycle passed walls and set the wall sound.
void m254_UpdateWallHits(FuncContext *ctx) {
    m254_Player *player = &m254_players[ctx->tag];
    PlayerView *view = ctx->data;
    omObjData *object = view->wallObj;
    s16 nearest = 9999;
    s16 slot;
    s16 i;
    s16 j;

    for (i = 0; i < 3; i++) {
        if ((slot = view->slotWall[i]) != -1) {
            if (view->wallPos[slot] - player->pathIndex < m254_minigame->viewRange) {
                for (j = i * 7; j < i * 7 + 7; j++) {
                    Hu3DModelAttrChange(object->model[j], 4, 0);
                }
            } else {
                for (j = i * 7; j < i * 7 + 7; j++) {
                    Hu3DModelAttrChange(object->model[j], 4, 4);
                }
            }
            if (nearest > view->wallPos[slot] - player->pathIndex) {
                nearest = view->wallPos[slot] - player->pathIndex;
            }
            ctx->work.s16[0] = i;
            if (!(player->flags & 0x42) && player->pathIndex == view->wallPos[slot]) {
                if (player->lane != view->slotGapLanes[i][0] && player->lane != view->slotGapLanes[i][1] && player->lane != view->slotGapLanes[i][2]) {
                    for (j = 0; j < 3; j++) {
                        if (player->boostLevel - 1 > 0) {
                            player->gaugeFade[--player->boostLevel] = 2;
                            player->speed -= 4.0f;
                        }
                    }
                    HuAudFXPlayPlayerChecked(0x4B0, player->object->work[0]);
                    HuAudFXPitchSet(m254_engineSe, m254_engineSePitch[player->boostLevel]);
                    player->flags |= 2;
                    player->effectFlags |= 2;
                    m254_SetPlayerMotion(player, 0x27, 1);
                    if (player->isCpu == 0) {
                        omVibrate(m254_playerId[ctx->tag], 2, 2, 20);
                    }
                }
            }
            if (view->camPathIndex > view->wallPos[slot] + 2) {
                view->slotWall[i] = view->nextWall++;
                if (view->nextWall > (s16)m254_wallCount) {
                    for (j = i * 7; j < i * 7 + 7; j++) {
                        Hu3DModelAttrChange(object->model[j], 4, 4);
                    }
                    view->slotWall[i] = -1;
                } else {
                    for (j = i * 7; j < i * 7 + 7; j++) {
                        Hu3DModelAttrChange(object->model[j], 4, 4);
                    }
                    m254_SetWallGaps(view, i);
                    m254_PlaceWall(ctx);
                }
            }
        }
    }
    if (player->wallSeStarted == 0) {
        s16 sound;

        player->wallSeStarted = 1;
        player->wallSeId = sound = HuAudFXPlayPlayer(0x4B2, ctx->tag);
        HuAudFXVolSet(sound, 0);
    }
    nearest += 3;
    if (nearest < 26) {
        nearest = (nearest < 0) ? 0 : nearest;
        HuAudFXVolSet(player->wallSeId, 127 - nearest * 3);
    } else {
        HuAudFXVolSet(player->wallSeId, 0);
    }
}

// Work out which lanes are open for a wall of each type.
void m254_SetWallGaps(PlayerView *view, s16 col) {
    s16 i;

    switch (view->wallType[view->slotWall[col]]) {
        case 0:
            view->slotGapLanes[col][0] = view->slotGapLanes[col][1] = view->slotGapLanes[col][2] = view->wallLane[view->slotWall[col]] + 4;
            break;
        case 1:
            view->slotGapLanes[col][0] = view->wallLane[view->slotWall[col]] + 4;
            view->slotGapLanes[col][1] = view->wallLane[view->slotWall[col]] + 5;
            view->slotGapLanes[col][2] = view->wallLane[view->slotWall[col]] + 3;
            break;
        case 2:
            view->slotGapLanes[col][0] = view->wallLane[view->slotWall[col]] + 4;
            view->slotGapLanes[col][1] = view->wallLane[view->slotWall[col]] + 4;
            view->slotGapLanes[col][2] = view->wallLane[view->slotWall[col]] + 3;
            break;
        case 3:
            view->slotGapLanes[col][0] = view->wallLane[view->slotWall[col]] + 4;
            view->slotGapLanes[col][1] = view->wallLane[view->slotWall[col]] + 4;
            view->slotGapLanes[col][2] = view->wallLane[view->slotWall[col]] + 5;
            break;
    }
    for (i = 0; i < 3; i++) {
        if (view->slotGapLanes[col][i] >= 8) {
            view->slotGapLanes[col][i] -= 8;
        }
        if (view->slotGapLanes[col][i] < 0) {
            view->slotGapLanes[col][i] += 8;
        }
    }
}

// Put one item in its lane on the course.
void m254_PlaceItem(FuncContext *ctx) {
    f32 rotX[16];
    f32 rotY[16];
    f32 mtx[16];
    Vec ofs;
    f32 pos[3];
    omObjData *object = ctx->data;
    PlayerView *view = &m254_minigame->views[object->work[0]];
    s16 i = ctx->work.s16[0];
    HmfModel *model = &HmfModelData[object->model[i]];
    MotorPathPoint *point;
    f32 angle;
    f32 pitch;

    angle = m254_minigame->itemLane[view->modelItem[i]] * 45.0f;
    ofs.x = sindf(angle) * (320.0 * 0.2f);
    ofs.y = -cosdf(angle) * (320.0 * 0.2f);
    ofs.z = -30.0f;
    point = &m254_path[m254_minigame->itemPos[view->modelItem[i]]];
    pitch = point->rot.x - 180.0f;
    m254_MakeRotXMtx(rotX, pitch);
    m254_MakeRotYMtx(rotY, point->rot.y);
    m254_MultiplyMtx(rotX, rotY, mtx);
    m254_RotateOffset(mtx, &ofs, pos);
    model->pos.x = m254_path[m254_minigame->itemPos[view->modelItem[i]]].center.x + pos[0];
    model->pos.y = m254_path[m254_minigame->itemPos[view->modelItem[i]]].center.y + pos[1];
    model->pos.z = m254_path[m254_minigame->itemPos[view->modelItem[i]]].center.z + pos[2];
    model->rot.x = pitch;
    model->rot.y = point->rot.y;
    m254_MakeIdentityMtx((f32 *)model->mtx);
    Hu3DMtxRotApply((f32 *)model->mtx, 0.0f, 0.0f, angle);
}

// Raise the boost level when a player runs into an item, and reuse passed items.
void m254_UpdateItemPickups(FuncContext *ctx) {
    omObjData *object = ctx->data;
    PlayerView *view = &m254_minigame->views[object->work[0]];
    m254_Player *player = &m254_players[object->work[0]];
    s16 i;

    if (ctx->work.s16[1] == player->pathIndex) {
        return;
    }
    for (i = 0; i < 15; i++) {
        if (view->modelItem[i] >= m254_itemCount) {
            Hu3DModelAttrChange(object->model[i], 4, 4);
        } else {
            ctx->work.s16[0] = i;
            m254_PlaceItem(ctx);
            if (player->pathIndex == m254_minigame->itemPos[view->modelItem[i]] && player->lane == m254_minigame->itemLane[view->modelItem[i]]) {
                if (player->boostLevel + 1 < 6) {
                    if (player->hopAngle > 90) {
                        player->hopAngle = 180 - player->hopAngle;
                    }
                    player->boostTimer = 0;
                    player->gaugeFade[player->boostLevel++] = 1;
                    player->speed += 4.0f;
                    player->flags |= 0x20;
                    player->effectFlags |= 1;
                    ctx->work.s16[1] = player->pathIndex;
                    HuAudFXPitchSet(m254_engineSe, m254_engineSePitch[player->boostLevel]);
                    HuAudFXPlayPlayer(0x4B1, player->object->work[0]);
                    if (player->isCpu == 0) {
                        omVibrate(m254_playerId[object->work[0]], 10, 0, 10);
                    }
                } else {
                    if (player->hopAngle > 90) {
                        player->hopAngle = 180 - player->hopAngle;
                    }
                    player->flags |= 0x20;
                    player->effectFlags |= 1;
                    ctx->work.s16[1] = player->pathIndex;
                    player->boostTimer = 0;
                    HuAudFXPlayPlayer(0x4B1, player->object->work[0]);
                    if (player->isCpu == 0) {
                        omVibrate(m254_playerId[object->work[0]], 10, 0, 10);
                    }
                }
            }
            if (view->camPathIndex > m254_minigame->itemPos[view->modelItem[i]]) {
                view->modelItem[i] = view->nextItem++;
            }
        }
    }
}

extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern u16 D_800CDA7C_main[];
extern s16 m254_controlType;

// Computer input: steer toward the next wall's opening or the next item.
// work.s8 by difficulty: [2] and [4] frames before a turn toward a gap or an item, [3] how much
// the look-ahead for walls varies, [5] how far it looks for items, [6] one turn in [6]+1 toward an
// item goes the wrong way, [7] it ignores items one frame in [7]+1.
void m254_UpdateComInput(FuncContext *ctx) {
    m254_Player *car = ctx->data;
    omObjData *obj = car->object;
    PlayerView *view = &m254_minigame->views[obj->work[0]];
    s32 player = obj->work[0];
    s16 best = 0;
    s32 itemPos;
    s32 itemNo;
    s32 unused[28];
    s16 nearest;
    s16 dist;
    s16 index;
    s16 diff;
    s16 i;

    if (ctx->state == 0) {
        switch (GwPlayer[m254_playerId[player]].cpu_difficulty) {
            case 0:
                ctx->work.s8[2] = 8;
                ctx->work.s8[3] = 7;
                ctx->work.s8[4] = 5;
                ctx->work.s8[5] = 3;
                ctx->work.s8[6] = 1;
                ctx->work.s8[7] = 1;
                break;
            case 1:
                ctx->work.s8[2] = 6;
                ctx->work.s8[3] = 5;
                ctx->work.s8[4] = 4;
                ctx->work.s8[5] = 4;
                ctx->work.s8[6] = 3;
                ctx->work.s8[7] = 3;
                break;
            case 2:
                ctx->work.s8[2] = 4;
                ctx->work.s8[3] = 3;
                ctx->work.s8[4] = 3;
                ctx->work.s8[5] = 5;
                ctx->work.s8[6] = 6;
                ctx->work.s8[7] = 6;
                break;
            case 3:
                ctx->work.s8[2] = 2;
                ctx->work.s8[3] = 1;
                ctx->work.s8[4] = 2;
                ctx->work.s8[5] = 6;
                ctx->work.s8[6] = 8;
                ctx->work.s8[7] = 10;
                break;
        }
        ctx->work.s16[1] = 8;
        ctx->state = 1;
    }

    D_800CBB6E_main[car->padId] = 0;
    D_800D20A1_main[car->padId] = 0;
    D_800CDA7C_main[car->padId] = 0;

    nearest = 999;
    for (i = 0; i < 3; i++) {
        if (view->slotWall[i] != -1) {
            if (car->pathIndex <= (index = view->wallPos[view->slotWall[i]])) {
                if (index < nearest) {
                    nearest = index;
                    best = i;
                }
            }
        }
    }

    if (nearest != 999 && car->pathIndex + ctx->work.s16[1] > view->wallPos[view->slotWall[best]]) {
        if (car->lane != view->slotGapLanes[best][0]) {
            diff = view->slotGapLanes[best][0] - car->lane;
            if (diff < 0) {
                diff += 7;
            }
            if (ctx->work.s8[0] > ctx->work.s8[2]) {
                ctx->work.s8[0] = 0;
                switch (m254_controlType) {
                    case 0:
                    case 1:
                        if (diff < 3) {
                            D_800CBB6E_main[car->padId] = 50;
                        } else {
                            if (diff < 4) {
                                rand16();
                            }
                            D_800CBB6E_main[car->padId] = -50;
                        }
                        break;
                    case 2:
                        if (diff < 3) {
                            D_800CDA7C_main[car->padId] = 0x8000;
                        } else {
                            if (diff < 4) {
                                rand16();
                            }
                            D_800CDA7C_main[car->padId] = 0x4000;
                        }
                        break;
                }
            } else {
                ctx->work.s8[0]++;
            }
        } else {
            ctx->work.s16[1] = 8 - rand16() % (ctx->work.s8[3] + 1);
        }
    } else {
        ctx->work.s8[0] = 0;
        if (rand16() % (ctx->work.s8[7] + 1) != 0) {
            nearest = 999;
            for (i = 0; i < 15; i++) {
                index = itemNo = view->modelItem[i];
                if (car->pathIndex < (dist = itemPos = m254_minigame->itemPos[itemNo])) {
                    if (itemPos < nearest) {
                        nearest = dist;
                        best = index;
                    }
                }
            }
            if (nearest != 999 && car->pathIndex + ctx->work.s8[5] > m254_minigame->itemPos[best]) {
                if (car->lane != m254_minigame->itemLane[best]) {
                    diff = m254_minigame->itemLane[best] - car->lane;
                    if (diff < 0) {
                        diff += 7;
                    }
                    if (ctx->work.s8[1] > ctx->work.s8[4]) {
                        ctx->work.s8[1] = 0;
                        switch (m254_controlType) {
                            case 0:
                            case 1:
                                if (diff < 3) {
                                    D_800CBB6E_main[car->padId] = 50;
                                } else {
                                    if (diff < 4) {
                                        rand16();
                                    }
                                    D_800CBB6E_main[car->padId] = -50;
                                }
                                if (rand16() % (ctx->work.s8[6] + 1) == 0) {
                                    D_800CBB6E_main[car->padId] *= -1;
                                }
                                break;
                            case 2:
                                if (diff < 3) {
                                    D_800CDA7C_main[car->padId] = 0x8000;
                                } else {
                                    if (diff < 4) {
                                        rand16();
                                    }
                                    D_800CDA7C_main[car->padId] = 0x4000;
                                }
                                if (rand16() % (ctx->work.s8[6] + 1) == 0) {
                                    D_800CDA7C_main[car->padId] = ~D_800CDA7C_main[car->padId];
                                    D_800CDA7C_main[car->padId] &= 0xC000;
                                }
                                break;
                        }
                    } else {
                        ctx->work.s8[1]++;
                    }
                }
            }
        }
    }
}

extern s8 D_800CBB6E_main[];
extern u16 D_800CDA7C_main[];
extern s16 m254_controlType;
void m254_TurnLane(FuncContext *ctx);

// Start turning a lane left or right from the stick (or A and B, by control type).
void m254_CheckSteerInput(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *object = player->object;

    if (player->flags & 0x13) {
        return;
    }
    switch (m254_controlType) {
        case 0:
        case 1:
            if (D_800CBB6E_main[player->padId] > 10) {
                if (ctx->work.s8[0] == 0) {
                    if (m254_controlType == 0) {
                        ctx->work.s8[0] = 1;
                    }
                    ctx->work.s8[1] = 0;
                    if (!(player->flags & 0xC)) {
                        player->flags |= 4;
                        m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 0);
                    } else {
                        ctx->work.s8[2] = 4;
                    }
                }
            } else if (D_800CBB6E_main[player->padId] < -10) {
                if (ctx->work.s8[1] == 0) {
                    ctx->work.s8[0] = 0;
                    if (m254_controlType == 0) {
                        ctx->work.s8[1] = 1;
                    }
                    if (!(player->flags & 0xC)) {
                        player->flags |= 8;
                        m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 1);
                    } else {
                        ctx->work.s8[2] = 8;
                    }
                }
            } else {
                ctx->work.s8[1] = 0;
                ctx->work.s8[0] = 0;
            }
            break;
        case 2:
            if (D_800CDA7C_main[player->padId] & 0x8000) {
                if (ctx->work.s8[0] == 0) {
                    ctx->work.s8[0] = 1;
                    ctx->work.s8[1] = 0;
                    if (!(player->flags & 0xC)) {
                        player->flags |= 4;
                        m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 0);
                    } else {
                        ctx->work.s8[2] = 4;
                    }
                }
            } else if (D_800CDA7C_main[player->padId] & 0x4000) {
                if (ctx->work.s8[1] == 0) {
                    ctx->work.s8[0] = 0;
                    ctx->work.s8[1] = 1;
                    if (!(player->flags & 0xC)) {
                        player->flags |= 8;
                        m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 1);
                    } else {
                        ctx->work.s8[2] = 8;
                    }
                }
            } else {
                ctx->work.s8[1] = 0;
                ctx->work.s8[0] = 0;
            }
            break;
    }
    if (m254_controlType != 1 && !(GwPlayer[m254_playerId[object->work[0]]].stat & 1) && !(player->flags & 0xC)) {
        switch (ctx->work.s8[2]) {
            case 4:
                player->flags |= 4;
                m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 0);
                break;
            case 8:
                player->flags |= 8;
                m254_SetFunc(object->work[0] + 4, 4, -1, player, m254_TurnLane, 0, 1);
                break;
        }
        ctx->work.s8[2] = 0;
    }
}

extern s8 m254_hitWobble[];

// Move the player along the course, with bobbing, hit wobble and pickup hop.
void m254_UpdatePlayerPosition(FuncContext *ctx) {
    f32 rotX[16];
    f32 rotY[16];
    f32 mtx[16];
    Vec ofs;
    f32 pos[3];
    m254_Player *player = ctx->data;
    omObjData *object = player->object;
    f32 depth = 0.0f;
    s16 cam = object->work[0];
    f32 angle;

    if (player->flags & 0x80) {
        m254_ResetFunc(object->work[0] + 4, ctx);
        return;
    }
    if (player->flags == 0) {
        ctx->work.s16[1] = 1;
        ctx->state = 1;
    }
    player->dist += player->speed;
    ctx->work.s16[0] = (ctx->work.s16[0] + 2 > 360) ? 0 : ctx->work.s16[0] + 2;
    ctx->work.f32[0] = sindf(ctx->work.s16[0]) * 20.0 * 0.05;
    if (player->flags & 2) {
        f32 wobble = m254_hitWobble[ctx->work.s8[0]];

        angle = wobble + player->angle;
        if (++ctx->work.s8[0] >= 4) {
            m254_SetPlayerMotion(player, 0x26, 0);
            ctx->work.s8[0] = 0;
            player->flags &= ~2;
        }
    } else {
        angle = player->angle;
    }
    if (player->flags & 0x20) {
        depth = sindf(player->hopAngle) * 30.0;
        player->hopAngle += 10;
        if (player->hopAngle > 180) {
            player->hopAngle = 0;
            player->flags &= ~0x20;
        }
    }
    player->drawBob = ctx->work.f32[0];
    player->drawAngle = angle;
    player->drawHop = depth;
    player->vehicleBob = ctx->work.f32[0];
    player->vehicleAngle = angle;
    player->vehicleHop = depth;
    ofs.x = sindf(angle) * (ctx->work.f32[0] + 80.0 * 0.7f);
    ofs.y = -cosdf(angle) * (ctx->work.f32[0] + 80.0 * 0.7f);
    ofs.z = -120.0 - depth;
    m254_MakeRotXMtx(rotX, CRotM[cam].x);
    m254_MakeRotYMtx(rotY, CRotM[cam].y);
    m254_MultiplyMtx(rotX, rotY, mtx);
    m254_RotateOffset(mtx, &ofs, pos);
    object->trans.x = CenterM[cam].x + pos[0];
    object->trans.y = CenterM[cam].y + pos[1];
    object->trans.z = CenterM[cam].z + pos[2];
    if (player->flags & 0x400) {
        object->rot.x = CRotM[cam].x;
        m254_MakeIdentityMtx((f32 *)HmfModelData[object->model[0]].mtx);
        Hu3DMtxRotApply((f32 *)HmfModelData[object->model[0]].mtx, 0.0f, player->spinRotY, 0.0f);
        object->rot.y = 0.0f;
    } else {
        object->rot.x = 360.0f - CRotM[cam].x;
        if (!(player->flags & 1)) {
            object->rot.y = CRotM[cam].y + 180.0f;
        }
        m254_MakeIdentityMtx((f32 *)HmfModelData[object->model[0]].mtx);
        Hu3DMtxRotApply((f32 *)HmfModelData[object->model[0]].mtx, 0.0f, 0.0f, 360.0f - angle);
    }
}

// Keep the vehicle and shadow under the player.
void m254_UpdateVehiclePosition(FuncContext *ctx) {
    f32 rotX[16];
    f32 rotY[16];
    f32 mtx[16];
    Vec ofs;
    f32 pos[3];
    m254_Player *player = ctx->data;
    omObjData *object = player->object;
    HmfModel *model = &HmfModelData[object->model[9]];
    s16 cam = object->work[0];
    f32 angle;
    f32 depth;

    if (player->flags & 0x80) {
        m254_ResetFunc(object->work[0] + 4, ctx);
        return;
    }
    if (!(player->flags & 0x200)) {
        ofs.x = sindf(player->vehicleAngle) * (player->vehicleBob + 80.0 * 0.7f);
        ofs.y = -cosdf(player->vehicleAngle) * (player->vehicleBob + 80.0 * 0.7f);
        ofs.z = -120.0 - player->vehicleHop;
        m254_MakeRotXMtx(rotX, CRotM[cam].x);
        m254_MakeRotYMtx(rotY, CRotM[cam].y);
        m254_MultiplyMtx(rotX, rotY, mtx);
        m254_RotateOffset(mtx, &ofs, pos);
        HmfModelData[object->model[9]].pos.x = CenterM[cam].x + pos[0];
        HmfModelData[object->model[9]].pos.y = CenterM[cam].y + pos[1];
        HmfModelData[object->model[9]].pos.z = CenterM[cam].z + pos[2];
    } else {
        Hu3DModelPosSet(object->model[9], object->trans.x, object->trans.y + 0.0, object->trans.z);
    }
    Hu3DModelRotSet(object->model[9], object->rot.x, object->rot.y, object->rot.z);
    if (player->flags & 0x400) {
        m254_MakeIdentityMtx((f32 *)model->mtx);
        Hu3DMtxRotApply((f32 *)model->mtx, 0.0f, player->spinRotY, 0.0f);
        model->rot.y = model->rot.z = 0.0f;
    } else {
        m254_MakeIdentityMtx((f32 *)model->mtx);
        Hu3DMtxRotApply((f32 *)model->mtx, 0.0f, 0.0f, 360.0f - player->angle);
    }
    if (!(player->flags & 0x200)) {
        angle = player->drawAngle;
        depth = player->drawHop;
        ofs.x = sindf(angle) * (player->drawBob + (80.0 * 0.7f + 10.0));
        ofs.y = -cosdf(angle) * (player->drawBob + (80.0 * 0.7f + 10.0));
        ofs.z = -120.0 - depth;
        m254_MakeRotXMtx(rotX, CRotM[cam].x);
        m254_MakeRotYMtx(rotY, CRotM[cam].y);
        m254_MultiplyMtx(rotX, rotY, mtx);
        m254_RotateOffset(mtx, &ofs, pos);
        HmfModelData[object->model[10]].pos.x = CenterM[cam].x + pos[0];
        HmfModelData[object->model[10]].pos.y = CenterM[cam].y + pos[1];
        HmfModelData[object->model[10]].pos.z = CenterM[cam].z + pos[2];
    } else {
        Hu3DModelAttrChange(object->model[10], 4, 0);
        Hu3DModelPosSet(object->model[10], object->trans.x, object->trans.y - 10.0 + 0.0, object->trans.z);
    }
    if (player->flags & 0x400) {
        Hu3DModelRotSet(object->model[10], object->rot.x, object->rot.y, 0.0f);
        m254_MakeIdentityMtx((f32 *)HmfModelData[object->model[10]].mtx);
        Hu3DMtxRotApply((f32 *)HmfModelData[object->model[10]].mtx, 0.0f, player->spinRotY, 0.0f);
    } else {
        Hu3DModelRotSet(object->model[10], object->rot.x, object->rot.y, object->rot.z);
        m254_MakeIdentityMtx((f32 *)HmfModelData[object->model[10]].mtx);
        Hu3DMtxRotApply((f32 *)HmfModelData[object->model[10]].mtx, 0.0f, 0.0f, 360.0f - player->angle);
    }
}

// Turn the player 45 degrees into the next lane.
void m254_TurnLane(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *object = player->object;

    if (player->flags & 2) {
        return;
    }
    switch (ctx->state) {
        case 0:
            ctx->work.s8[0] = 0;
            if (player->flags & 4) {
                ctx->work.f32[0] = player->angle;
                ctx->work.f32[1] = player->angle + 45.0f;
                player->lane = (player->lane + 1 >= 8) ? 0 : player->lane + 1;
            } else {
                player->lane = (player->lane - 1 < 0) ? 7 : player->lane - 1;
                ctx->work.f32[0] = player->angle;
                ctx->work.f32[1] = player->angle - 45.0f;
            }
            ctx->state = 1;
            break;
        case 1:
            player->angle = (ctx->work.f32[1] - ctx->work.f32[0]) * sindf(ctx->work.s8[0] / 4.0f * 90.0f) + ctx->work.f32[0];
            if (player->angle > 360.0f) {
                player->angle -= 360.0f;
            }
            if (player->angle < 0.0f) {
                player->angle += 360.0f;
            }
            ctx->work.s8[0]++;
            if (ctx->work.s8[0] > 4.0f) {
                player->flags &= ~0xC;
                m254_ResetFunc(object->work[0] + 4, ctx);
            }
            break;
    }
}

// Reach starting speed, then lose a boost level when its timer runs out.
void m254_UpdateBoost(FuncContext *ctx) {
    MotorBoostView *player = ctx->data;

    if (player->flags & 0x11) {
        return;
    }
    if (player->flags & 0x100) {
        if (player->speed < 20.0f) {
            player->speed += player->speed;
            if (player->speed > 20.0f) {
                player->speed = 20.0f;
            }
        } else {
            HuAudFXPitchSet(m254_engineSe, m254_engineSePitch[player->boostLevel]);
            player->flags &= ~0x100;
        }
    } else {
        player->boostTimer++;
        if (player->boostTimer > m254_boostTime[player->boostLevel]) {
            player->boostTimer = 0;
            if (player->boostLevel - 1 > 0) {
                player->boostLevel--;
                player->gaugeFade[player->boostLevel] = 2;
                player->speed -= 4.0f;
            }
            HuAudFXVolSet(m254_engineSe, 0x40);
            HuAudFXPitchSet(m254_engineSe, m254_engineSePitch[player->boostLevel]);
        }
    }
}

// Start the player's requested motion.
void m254_UpdatePlayerAnimation(FuncContext *ctx) {
    MotorAnimData *data = ctx->data;
    omObjData *object = data->object;
    HmfModel *model = &HmfModelData[object->model[0]];

    if (D_800CCF58_main[model->unk02].unk02 - 1 <= model->unk40) {
        data->updateAnimation = TRUE;
    }
    if (data->updateAnimation) {
        MgPlayerMotionSet(object, data->motion);
        data->updateAnimation = FALSE;
        if (data->motion == 13) {
            CharVoicePlayPanPlayer(D_800A178C_main[GwPlayer[m254_playerId[object->work[0]]].chr][0] | 0x2F, -1, 0);
        }
    }
}

// Request a motion for the player.
void m254_SetPlayerMotion(m254_Player *player, s16 motion, u8 update) {
    player->updateAnimation = update;
    player->motion = motion;
}

// Ride in from behind the camera at the start.
void m254_ExecEntrance(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *object = player->object;
    f32 t;

    if (ctx->state == 0) {
        ctx->work.s8[0] = 0;
        ctx->work.s16[0] = 0;
        ctx->work.f32[0] = -120.0f;
        ctx->work.f32[1] = 40.0f;
        ctx->state = 1;
        player->flags |= 0x200;
        m254_engineSe = HuAudFXPlayPlayer(0x4AF, player->object->work[0]);
        HuAudFXVolSet(m254_engineSe, 0x40);
        HuAudFXPitchSet(m254_engineSe, m254_engineSePitch[player->boostLevel]);
        m254_SetFunc(object->work[0] + 4, 8, -1, &m254_players[object->work[0]], m254_UpdateVehiclePosition, 0, FALSE);
    }
    t = ctx->work.s8[0];
    t = sindf(t / 80.0f) * 90.0f;
    t = (t > 1.0f) ? 1.0f : t;
    ctx->work.s16[0] = (ctx->work.s16[0] + 2 <= 360) ? ctx->work.s16[0] + 2 : 0;
    ctx->work.f32[2] = sindf(ctx->work.s16[0]) * 20.0 * 0.05;
    object->trans.z = (ctx->work.f32[0] - ctx->work.f32[1]) * t + ctx->work.f32[1];
    object->trans.y = ctx->work.f32[2] + -(80.0 * 0.7f);
    ctx->work.s8[0]++;
    if (ctx->work.s8[0] > 80) {
        m254_ResetFunc(object->work[0] + 4, ctx);
        m254_SetFunc(object->work[0] + 4, 7, -1, player, m254_UpdatePlayerPosition, 0, FALSE)->work.s16[0] = ctx->work.s16[0];
        player->flags &= ~0x200;
    }
}

extern Vec D_800D6AE4_main[];
void HuAudFXFadeOutAll(s16);
void m254_ExecJumpOff(FuncContext *ctx);

// Winner: slow to a stop and get ready to jump off.
void m254_ExecWinnerFinish(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *obj = player->object;
    s16 id = obj->work[0];
    s16 i;
    f32 t;

    if (player->flags & 0xC) {
        return;
    }
    switch (ctx->state) {
        case 0:
            ctx->work.s8[2] = 0;
            ctx->work.s16[0] = 1;
            ctx->work.f32[3] = obj->rot.y;
            player->targetRotY = D_800D6AE4_main[id].x + 90.0f;
            if (ctx->work.f32[3] > 360.0f) {
                ctx->work.f32[3] -= 360.0f;
            }
            if (ctx->work.f32[3] < 0.0f) {
                ctx->work.f32[3] += 360.0f;
            }
            if (player->targetRotY - ctx->work.f32[3] > 180.0f) {
                player->targetRotY -= 360.0f;
            }
            ctx->work.f32[2] = player->angle;
            if (player->angle > 180.0f) {
                ctx->work.f32[1] = 360.0f;
            } else {
                ctx->work.f32[1] = 0.0f;
            }
            ctx->work.f32[0] = player->speed / 40.0f;
            ctx->state = 1;
            player->flags |= 1;
            break;
        case 1:
            t = ctx->work.s8[2] / 15.0f;
            player->angle = (ctx->work.f32[1] - ctx->work.f32[2]) * t + ctx->work.f32[2];
            if (++ctx->work.s8[2] > 15) {
                HuAudFXFadeOutAll(0x78);
                ctx->state = 2;
                player->effectFlags |= 4;
                for (i = 0; i < 4; i++) {
                    m254_minigame->work.count[id * 4 + i] = 0;
                }
            }
            break;
        case 2:
            obj->rot.y = (player->targetRotY - ctx->work.f32[3]) * sindf(ctx->work.s16[0]) + ctx->work.f32[3];
            ctx->work.s16[0] = ctx->work.s16[0] * 2.0f;
            if (ctx->work.s16[0] > 90) {
                ctx->work.s16[0] = 90;
            }
            player->speed -= ctx->work.f32[0];
            if (++ctx->work.s16[5] > 6) {
                ctx->work.s16[5] = 0;
                if (player->boostLevel - 1 >= 0) {
                    player->boostLevel--;
                    player->gaugeFade[player->boostLevel] = 2;
                }
            }
            if (player->speed < 0.0f) {
                player->speed = 0.0f;
                player->flags |= 0x80;
                m254_SetFunc(obj->work[0] + 4, 5, -1, player, m254_ExecJumpOff, 0, 0);
                m254_ResetFunc(obj->work[0] + 4, ctx);
            }
            break;
    }
}

extern Vec D_800D6AE4_main[];
s16 CharFXPlay(s16 seId, u8 charNo);
void m254_ExecCameraToWinner(FuncContext *ctx);

// Winner jumps off the vehicle.
void m254_ExecJumpOff(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *obj = player->object;
    MotorPathPose pose;
    f32 t;

    if (ctx->state == 0) {
        pose = m254_GetPathPose(m254_GetPathIndex(player->dist + 60.0), player->dist + 60.0);
        ctx->work.f32[0] = pose.pos.x;
        ctx->work.f32[1] = pose.pos.y;
        ctx->work.f32[2] = pose.pos.z;
        ctx->work.f32[3] = D_800D6AE4_main[obj->work[0]].x;
        if (ctx->work.f32[3] <= -360.0f) {
            ctx->work.f32[3] += 360.0f;
        }
        player->startPos.x = obj->trans.x;
        player->startPos.y = obj->trans.y;
        player->startPos.z = obj->trans.z;
        player->targetRotY = obj->rot.y;
        ctx->work.s8[0] = ctx->work.s8[1] = ctx->work.s8[2] = 0;
        m254_SetPlayerMotion(player, 6, 1);
        CharFXPlay(0x3A, GwPlayer[m254_playerId[obj->work[0]]].chr);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        ctx->state = 1;
    }
    t = ctx->work.s8[0];
    t = sindf(t / 30.0f) * 90.0f;
    t = (t > 1.0f) ? 1.0f : t;
    obj->trans.x = (ctx->work.f32[0] - player->startPos.x) * t + player->startPos.x;
    obj->trans.z = (ctx->work.f32[2] - player->startPos.z) * t + player->startPos.z;
    obj->trans.y = m254_CalcQuadraticBezier(t, player->startPos.y, player->startPos.y + 60.0, player->startPos.y);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, player->startPos.y, obj->trans.z);
    t = ctx->work.s8[1];
    t = sindf(t / 10.0f) * 90.0f;
    t = (t > 1.0f) ? 1.0f : t;
    obj->rot.y = (ctx->work.f32[3] - player->targetRotY) * t + player->targetRotY;
    if (++ctx->work.s8[0] > 30) {
        m254_SetFunc(0, 0, -1, player, m254_ExecCameraToWinner, 0, 0);
        m254_ResetFunc(obj->work[0] + 4, ctx);
    }
    if (++ctx->work.s8[1] > 10) {
        ctx->work.s8[1] = 10;
    }
    if (ctx->work.s8[0] > 20) {
        if (ctx->work.s8[2] == 0) {
            ctx->work.s8[2] = 1;
            m254_SetPlayerMotion(player, 0x15, 1);
            CharFXPlay(0x31, GwPlayer[m254_playerId[obj->work[0]]].chr);
        } else if (ctx->work.s8[2] == 1) {
            ctx->work.s8[2] = 2;
            m254_SetPlayerMotion(player, 0, 0);
        }
    }
}

// Loser, or both on time up: spin and slow to a stop.
void m254_ExecSpinOut(FuncContext *ctx) {
    m254_Player *player = ctx->data;
    omObjData *object = player->object;
    s16 i;
    f32 t;

    if (player->flags & 0xC) {
        return;
    }
    switch (ctx->state) {
        case 0:
            ctx->work.s8[2] = 0;
            ctx->work.s16[0] = 1;
            ctx->work.f32[3] = object->rot.y;
            ctx->work.f32[2] = player->angle;
            if (player->angle > 180.0f) {
                ctx->work.f32[1] = 360.0f;
            } else {
                ctx->work.f32[1] = 0.0f;
            }
            ctx->work.f32[0] = player->speed / 60.0f;
            ctx->state = 1;
            player->flags |= 1;
            break;
        case 1:
            t = ctx->work.s8[2] / 15.0f;
            player->angle = (ctx->work.f32[1] - ctx->work.f32[2]) * t + ctx->work.f32[2];
            ctx->work.s8[2]++;
            if (ctx->work.s8[2] > 15) {
                player->spinRotY = object->rot.y;
                player->flags |= 0x400;
                ctx->state = 2;
                player->effectFlags |= 4;
                for (i = 0; i < 4; i++) {
                    m254_minigame->work.count[object->work[0] * 4 + i] = 0;
                }
            }
            break;
        case 2:
            player->spinRotY = (ctx->work.f32[3] + 1080.0f - ctx->work.f32[3]) * sindf(ctx->work.s16[0]) + ctx->work.f32[3];
            if (player->spinRotY > 360.0f) {
                player->spinRotY -= 360.0f;
            }
            ctx->work.s16[0] = ctx->work.s16[0] + 1.0f;
            if (ctx->work.s16[0] > 90) {
                ctx->work.s16[0] = 90;
            }
            player->speed -= ctx->work.f32[0];
            if (++ctx->work.s16[5] > 10) {
                ctx->work.s16[5] = 0;
                if (player->boostLevel - 1 >= 0) {
                    player->boostLevel--;
                    player->gaugeFade[player->boostLevel] = 2;
                }
            }
            if (player->speed < 0.0f) {
                player->speed = 0.0f;
                m254_SetPlayerMotion(player, 0, 1);
                m254_ResetFunc(object->work[0] + 4, ctx);
            }
            break;
    }
}

// Put an effect billboard at the player's place in the course.
void m254_PlaceEffect(omObjData *object, s16 type, s16 no) {
    f32 rotX[16];
    f32 rotY[16];
    f32 mtx[16];
    Vec ofs;
    f32 pos[3];
    m254_Player *player = &m254_players[object->work[0]];
    f32 swing = 0.0f;
    s16 view = object->work[0];
    s16 modelId = object->model[no];
    HmfModel *model;
    f32 angle;

    if (type == 4) {
        swing = rand16() % 31 - 15;
    }
    model = &HmfModelData[modelId];
    angle = swing + player->angle;
    ofs.x = sindf(angle) * (80.0 * 0.7f);
    ofs.y = -cosdf(angle) * (80.0 * 0.7f);
    ofs.z = -100.0f;
    m254_MakeRotXMtx(rotX, CRotM[view].x);
    m254_MakeRotYMtx(rotY, CRotM[view].y);
    m254_MultiplyMtx(rotX, rotY, mtx);
    m254_RotateOffset(mtx, &ofs, pos);
    model->pos.x = CenterM[view].x + pos[0];
    model->pos.y = CenterM[view].y + pos[1];
    model->pos.z = CenterM[view].z + pos[2];
    model->rot.x = CRotM[view].x;
    model->rot.y = CRotM[view].y;
    m254_MakeIdentityMtx((f32 *)model->mtx);
    Hu3DMtxRotApply((f32 *)model->mtx, 0.0f, 0.0f, angle);
}

// Turn the course's points into a path with distances and angles.
void m254_BuildPath(Vec *path, s16 count) {
    f32 rot[3];
    MotorPathPoint *point;
    f32 lapDist;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 i;

    point = m254_path = HuMemAllocTag(count * sizeof(MotorPathPoint), 31000);
    lapDist = 0.0f;
    dist = 0.0f;
    for (i = 0; i < count - 1; i++, point++) {
        dx = path[i + 1].x - path[i].x;
        dy = path[i + 1].y - path[i].y;
        dz = path[i + 1].z - path[i].z;
        point->length = point->invLength = sqrtf(dx * dx + dy * dy + dz * dz);
        point->dist = dist;
        dist += point->length;
        if (i <= m254_finishIndex) {
            lapDist += point->length;
        }
        if (point->invLength != 0.0f) {
            point->invLength = 1.0f / point->invLength;
        } else {
            point->invLength = 0.0f;
        }
        point->center.x = path[i].x;
        point->center.y = path[i].y;
        point->center.z = path[i].z;
        m254_CalcPitchAndYaw(path[i], path[i + 1], rot);
        point->rot.x = rot[0] + 180.0f;
        point->rot.y = rot[1] - 180.0f;
        point->rot.z = 0.0f;
        while (point->rot.x >= 360.0f) {
            point->rot.x -= 360.0f;
        }
    }
    point->length = -1.0f;
    point->dist = dist;
    point->center.x = path[i].x;
    point->center.y = path[i].y;
    point->center.z = path[i].z;
    m254_minigame->pathLength = dist;
    m254_minigame->finishDist = lapDist;
    m254_minigame->pointCount = count;
    m254_minigame->viewRange = 60;
}

// Path point at or before a distance.
s16 m254_GetPathIndex(f32 dist) {
    MotorPathPoint *point = &m254_path[m254_minigame->pointCount - 1];
    s16 i;

    for (i = m254_minigame->pointCount; i > 0; i--, point--) {
        if (point->dist <= dist) {
            break;
        }
    }
    return i - 1;
}

// Position and angle at a distance along the path.
MotorPathPose m254_GetPathPose(s16 index, f32 dist) {
    MotorPathPoint *point = &m254_path[index];
    MotorPathPose pose;
    f32 t;

    dist -= point->dist;
    t = dist * point->invLength;
    pose.pos.x = (point[1].center.x - point->center.x) * t + point->center.x;
    pose.pos.y = (point[1].center.y - point->center.y) * t + point->center.y;
    pose.pos.z = (point[1].center.z - point->center.z) * t + point->center.z;
    pose.rot.x = (point[1].rot.x - point->rot.x) * t + point->rot.x;
    pose.rot.y = (point[1].rot.y - point->rot.y) * t + point->rot.y;
    pose.rot.z = 0.0f;
    return pose;
}

// Add a wall of a random type at a path point.
void m254_AddWall(s16 pathIndex, s32 lane) {
    u16 wallNo = m254_wallCount;
    s16 y;

    if (pathIndex >= m254_finishIndex) {
        return;
    }
    if ((s16)wallNo < 10) {
        m254_minigame->views[0].wallPos[(s16)wallNo] = m254_minigame->views[1].wallPos[(s16)wallNo] = pathIndex;
        y = lane + 4;
        while (y < 0) {
            y += 8;
        }
        while (y >= 8) {
            y -= 8;
        }
        m254_minigame->views[0].wallLane[(s16)wallNo] = m254_minigame->views[1].wallLane[(s16)wallNo] = y;
        m254_minigame->views[0].wallType[(s16)wallNo] = m254_minigame->views[1].wallType[(s16)wallNo] = ((rand8() << 8) | rand8()) % 3 + 1;
        m254_wallCount++;
    }
}

void m254_AddItem(s16 x, s16 lane);

// Lay out random patterns of items along the course, with walls between them.
void m254_GenerateCourse(s32 unusedArg) {
    s16 lanes[8];
    s16 sectionWalls[10];
    s16 step;
    s16 pathIndex;
    s16 lane;
    s16 wallLane;
    s16 pick;
    s16 count;
    s16 i;
    s16 j;
    s16 k;
    s16 idx;
    s32 wallChance;

    for (k = 0; k < 10; k++) {
        sectionWalls[k] = 0;
    }
    step = (m254_finishIndex - 10) / 10;
    lane = 0;
    pathIndex = 5;

    while (TRUE) {
        if (pathIndex >= m254_finishIndex || m254_itemCount >= 100) {
            return;
        }
        wallLane = -1;
        pick = rand16() % 14;
        switch (pick) {
            case 0:
            case 1:
                lane = rand16() % 8;
                count = rand16() % 2 + 2;
                for (i = 0; i < count; i++) {
                    m254_AddItem(pathIndex, lane);
                    pathIndex += 2;
                }
                wallLane = lane + 4;
                wallChance = 70;
                break;
            case 2:
            case 3:
            case 4:
                lane = rand16() % 8;
                count = rand16() % 2 + 3;
                for (i = 0; i < count; i++) {
                    m254_AddItem(pathIndex, lane);
                    lane += (rand16() % 2) ? -1 : 1;
                    pathIndex += 6;
                }
                wallChance = 25;
                break;
            case 5:
                count = rand16() % 2 + 2;
                for (i = 0; i < count; i++) {
                    lane = rand16() % 8;
                    for (j = 0; j < 2; j++) {
                        m254_AddItem(pathIndex, lane + j * 4);
                    }
                    pathIndex += 8;
                }
                wallLane = lane;
                wallChance = 25;
                break;
            case 6:
            case 7:
                lane = rand16() % 8;
                k = (rand16() % 2) ? -1 : 1;
                count = rand16() % 2 + 2;
                for (i = 0; i < count; i++) {
                    for (j = 0; j < 2; j++) {
                        m254_AddItem(pathIndex, lane + j * 4);
                    }
                    lane += k;
                    pathIndex += 7;
                }
                wallLane = lane;
                wallChance = 25;
                break;
            case 8:
                count = rand16() % 2 + 1;
                for (i = 0; i < count; i++) {
                    m254_MakeRandPermutation(lanes, 8);
                    for (j = 0; j < 3; j++) {
                        m254_AddItem(pathIndex, lanes[j]);
                    }
                    pathIndex += 9;
                }
                wallChance = 50;
                break;
            case 9:
                count = rand16() % 2 + 2;
                for (i = 0; i < count; i++) {
                    lane = rand16() % 8;
                    for (j = 0; j < 3; j++) {
                        m254_AddItem(pathIndex, lane);
                        lane += 3;
                    }
                    pathIndex += 7;
                }
                wallChance = 50;
                break;
            case 10:
                lane = rand16() % 8;
                count = rand16() % 2 + 1;
                m254_AddItem(pathIndex, lane);
                pathIndex += 2;
                for (i = 0; i < count; i++) {
                    for (j = 0; j < 2; j++) {
                        m254_AddItem(pathIndex, lane + j * 4);
                    }
                    pathIndex += 2;
                }
                wallLane = lane + 4;
                wallChance = 100;
                break;
            default:
                count = rand16() % 2 + 2;
                for (i = 0; i < count; i++) {
                    lane = rand16() % 8;
                    m254_AddItem(pathIndex, lane);
                    pathIndex += 9;
                }
                wallChance = 50;
                break;
        }

        sectionWalls[0] = 1;
        idx = (pathIndex - 10) / step;
        if (rand16() % 101 < wallChance && sectionWalls[idx] == 0) {
            if (wallLane == -1) {
                lane = rand16() % 8;
            } else {
                lane = wallLane;
            }
            sectionWalls[idx]++;
            k = 0;
            if ((s16)m254_wallCount > 0 && pathIndex - m254_minigame->views[0].wallPos[(s16)m254_wallCount - 1] < 5) {
                m254_AddWall(pathIndex, (s16)(m254_minigame->views[0].wallLane[(s16)m254_wallCount - 1] + 2));
            } else {
                m254_AddWall(pathIndex - k, lane);
            }
            for (i = 0; i < idx; i++) {
                if (sectionWalls[i] == 0) {
                    sectionWalls[idx] = 0;
                    sectionWalls[i]++;
                }
            }
            pathIndex += rand16() % 5 + 4;
        }
    }
}

extern s16 m254_itemCount;

// Add an item at a path point and lane, if there is room.
void m254_AddItem(s16 pathIndex, s16 lane) {
    if (pathIndex >= m254_finishIndex) {
        return;
    }
    if (m254_itemCount >= 100) {
        return;
    }
    if (m254_itemCount >= 16 && pathIndex - m254_minigame->itemPos[m254_itemCount - 15] < m254_minigame->viewRange) {
        return;
    }
    while (lane < 0) {
        lane += 8;
    }
    while (lane >= 8) {
        lane -= 8;
    }
    m254_minigame->itemPos[m254_itemCount] = pathIndex;
    m254_minigame->itemLane[m254_itemCount++] = lane;
}

extern char D_800D5218_main[];

extern s16 m254_controlType;

// Debug: change the control type with Z. Nothing in this overlay calls it.
void m254_DebugControlType(FuncContext *ctx) {
    if (++ctx->work.s8[0] >= 6) {
        ctx->work.s8[0] = 0;
        if (D_800CDA7C_main[0] & 0x2000) {
            m254_controlType = (m254_controlType + 1 < 3) ? m254_controlType + 1 : 0;
        }
    }
    sprintf(D_800D5218_main, "CONT TYPE %d", m254_controlType);
    print8(16, 80, D_800D5218_main);
}
