#include "common.h"
#include "cheepCheepChase.h"

#define ANIMMDL_MAX 40

#define ANIMMDL_STATE_INVISIBLE -1
#define ANIMMDL_STATE_WAIT 0
#define ANIMMDL_STATE_ANIM 1

typedef struct {
    /* 0x00 */ s8 set;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s8 state;
    /* 0x0A */ s16 modelId;
    /* 0x0C */ f32 freq;
    /* 0x10 */ f32 animTimer;
    /* 0x14 */ f32 animStart;
} AnimModelData; // Size 0x18

extern AnimModelData *cheepCheepChase_AnimModels;

typedef struct CheepMotionView {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ u8 motionNow;
    /* 0x11 */ char unk_11[1];
    /* 0x12 */ s16 motion;
} CheepMotionView;

typedef struct CheepChrFloatTbl {
    f32 v[8];
} CheepChrFloatTbl;

void cheepCheepChase_Setup(void);
void cheepCheepChase_ProcListRun(s8 groupId);

void cheepCheepChase_CameraAnglesWrap(void);
void cheepCheepChase_AnimModelsUpdate(void);

void cheepCheepChase_ExitOverlay(void);

void cheepCheepChase_WaitExitWipeOut(omObjData *obj);

typedef struct CheepCheepChaseSprite {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 sprite;
    /* 0x02 */ char unk_02[4];
} CheepCheepChaseSprite; // sizeof 0x6

extern CheepCheepChaseSprite *cheepCheepChase_Sprites;

typedef struct CheepProc {
    /* 0x00 */ s8 used;
    /* 0x01 */ s8 step;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 arg;
    /* 0x08 */ s16 model;
    /* 0x0A */ s8 priority;
    /* 0x0B */ s8 next;
    /* 0x0C */ s8 counters[4];
    /* 0x10 */ s8 flags[4];
    /* 0x14 */ s8 unk14;
    /* 0x15 */ char unk15[7];
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 morphModel;
    /* 0x20 */ char unk20[4];
    /* 0x24 */ s16 vibrated;
    /* 0x26 */ char unk26[6];
    /* 0x2C */ f32 params[4];
    /* 0x3C */ void (*func)(struct CheepProc *);
} CheepProc; // sizeof 0x40
typedef struct CheepChaseSlot10 {
    /* 0x00 */ char unk00[5];
    /* 0x05 */ u8 active;
    /* 0x06 */ char unk06[0xA];
} CheepChaseSlot10; // sizeof 0x10
extern CheepChaseSlot10 *cheepCheepChase_ProcLists;

extern s16 cheepCheepChase_FishSfxNo;
void cheepCheepChase_ProcKill(s8 index, CheepProc *work);

typedef struct CheepProcList {
    /* 0x00 */ CheepProc *nodes;
    /* 0x04 */ s8 count;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ s8 heads[10];
} CheepProcList;

void Hu3DObjVtxBlend(HmfData *, HmfData *, f32, s16, s16, s32);

void cheepCheepChase_CameraFollow(CheepProc *);
extern omObjData *D_800EC598_minigame[];
s16 cheepCheepChase_ProcAdd(s8 index, s8 bucket, s16 model, s8 unk01, s32 unk04, void (*func)(CheepProc *), u8 keep, u8 call);

typedef struct CheepCoursePiece {
    /* 0x00 */ s16 model;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 length;
} CheepCoursePiece; // sizeof 0x10
typedef struct CheepObstacle {
    /* 0x00 */ s16 model;
    /* 0x02 */ u8 hit;
    /* 0x03 */ u8 swept;
    /* 0x04 */ u8 row;
    /* 0x05 */ u8 cpuSeen;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 sway;
    /* 0x0C */ f32 swayAngle;
} CheepObstacle; // sizeof 0x10

typedef struct CheepWork {
    /* 0x00 */ CheepCoursePiece *pieces;
    /* 0x04 */ CheepObstacle *obstacles;
    /* 0x08 */ u8 *courseOrder;
    /* 0x0C */ u8 *obstacleRows;
    /* 0x10 */ omObjData *obstacleObj;
    /* 0x14 */ s16 waterTileNo;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ f32 waterScrollSpeed;
    /* 0x1C */ s16 nextRow;
    /* 0x1E */ s16 sidePieceNo;
    /* 0x20 */ f32 sideMotionEnd;
    /* 0x24 */ s16 bowserModel;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ f32 goalZ;
    /* 0x2C */ s16 winnerNo;
    /* 0x2E */ s16 eatenNum;
    /* 0x30 */ s16 caughtNum;
} CheepWork;
extern CheepWork *cheepCheepChase_Work;

typedef struct CheepPlayer {
    /* 0x00 */ u8 padNo;
    /* 0x01 */ u8 mode;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ f32 baseY;
    /* 0x08 */ s8 diving[8];
    /* 0x10 */ s8 motionPending;
    /* 0x11 */ char unk11;
    /* 0x12 */ s16 motion;
    /* 0x14 */ f32 strokeAngle;
    /* 0x18 */ f32 strokeBoost;
    /* 0x1C */ s16 strokeNum;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ f32 surpriseMotionEnd;
    /* 0x24 */ char unk24[4];
} CheepPlayer; // sizeof 0x28
extern CheepPlayer *cheepCheepChase_Players;
extern f32 cheepCheepChase_LaneTbl[];
extern omObjData *D_800EC598_minigame[];
void MgPlayerMotionSet(omObjData *, u16);
void cheepCheepChase_WaterPlace(s16 model);
void cheepCheepChase_SidePlace(s16 model);
void cheepCheepChase_MotionRequest(CheepMotionView *anim, s16 motion, u8 now);
u8 cheepCheepChase_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration);

void *HuMemAllocTag(s32 size, s16 tag);
typedef struct CheepBigFish {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 gulp;
    /* 0x04 */ f32 gulpAngle;
} CheepBigFish; // sizeof 0x8
extern CheepBigFish *cheepCheepChase_BigFish;

void Hu3DModelTexScrollSet(s16, f32, f32, s32, s32);
extern u8 D_800D6A90_main;
extern f32 cheepCheepChase_WaterScroll;

s16 HuAudFXPlayPlayerChecked(s16, s16);

void cheepCheepChase_BigFishUpdate(void);
void cheepCheepChase_BigFishMorphUpdate(CheepProc *);
void cheepCheepChase_BigFishMotionLoop(CheepProc *);
void cheepCheepChase_BigFishSplash(CheepProc *);
void cheepCheepChase_BigFishRowCheck(CheepProc *);

void cheepCheepChase_CoursePiecePlace(u8);

s32 cheepCheepChase_AnimModelStart(s16, f32, f32, f32, f32, f32, f32, f32, f32);
void cheepCheepChase_PlayerStunned(CheepProc *);

void MgPhysicsInit(void);
void MgShadowTypeSet(s32);
void cheepCheepChase_CourseCreate(omObjData *);
void cheepCheepChase_WaterCreate(omObjData *);
void cheepCheepChase_SideCreate(omObjData *);
void cheepCheepChase_ObstaclesCreate(omObjData *);
void cheepCheepChase_PlayerCreate(omObjData *);
void cheepCheepChase_BigFishCreate(omObjData *);
void cheepCheepChase_GameStart(CheepProc *);
void cheepCheepChase_MainUpdate(void);
s32 cheepCheepChase_AnimModelCreate(s32 dir, s32 file, f32 freq, s32 attr);

void cheepCheepChase_DrawResult(CheepProc *);
void cheepCheepChase_FishSfxFade(CheepProc *);
void cheepCheepChase_PlayerGoal(CheepProc *);
void cheepCheepChase_ProcListClear(s8 groupId);

extern s16 cheepCheepChase_WinnerState;

extern s16 cheepCheepChase_DrawState;

void cheepCheepChase_CourseUpdate(void);
void cheepCheepChase_CourseInit(CheepProc *);
void cheepCheepChase_CourseExtend(CheepProc *);
void cheepCheepChase_BowserHide(CheepProc *);

extern f32 cheepCheepChase_BobAngle;
void cheepCheepChase_ObstacleRowPlace(omObjData *, s16);

extern s16 D_800CDA7C_main[];
extern u16 D_800D5558_main[];

// No code here writes this; how it gets its value is unknown.
extern u8 cheepCheepChase_ControlType;
extern s16 cheepCheepChase_SurprisedNum;
extern s16 cheepCheepChase_StartState;
extern s16 cheepCheepChase_ReleaseTime;
extern s16 cheepCheepChase_StartWait;
void cheepCheepChase_CameraOpeningTurn(CheepProc *);
void cheepCheepChase_GoalCheck(CheepProc *);
void cheepCheepChase_BowserAnim(CheepProc *);
void cheepCheepChase_PlayerDropIn(CheepProc *);
void cheepCheepChase_PlayerSurprised(CheepProc *);
void cheepCheepChase_CpuInput(CheepProc *);
void cheepCheepChase_CpuInputAlt(CheepProc *);
void cheepCheepChase_PlayerInput(CheepProc *);
void cheepCheepChase_PlayerInputAlt(CheepProc *);
void cheepCheepChase_PlayerSwim(CheepProc *);
void cheepCheepChase_PlayerDive(CheepProc *);
void cheepCheepChase_BigFishMove(CheepProc *);

void cheepCheepChase_PlayerEffects(CheepProc *);

extern s32 cheepCheepChase_WinMotionTbl[];
s16 HuCharTexAnimLoad(s16 model, s16 arg1, s16 arg2, s32 arg3);
void cheepCheepChase_CameraToWinner(CheepProc *);
void cheepCheepChase_WinnerResult(CheepProc *);

void cheepCheepChase_ComPadClear(s32 port);

void cheepCheepChase_ComPadClear(s32 port);

extern const CheepChrFloatTbl cheepCheepChase_WakeOffsetTbl;

extern s16 cheepCheepChase_SwallowedFlag;
void cheepCheepChase_ProcListClear(s8 index);

void cheepCheepChase_PlayerEaten(CheepProc *);

// Overlay entry point.
void cheepCheepChase_OvlEntry(void) {
    cheepCheepChase_Setup();
}

void cheepCheepChase_ProcInit(void);
void cheepCheepChase_WorkInit(void);
void cheepCheepChase_CameraStart(CheepProc *);
void cheepCheepChase_MainCreate(omObjData *);
void cheepCheepChase_CheckExitRequest(omObjData *obj);
extern const s16 cheepCheepChase_StartText[];
extern const s16 cheepCheepChase_FinishText[];
extern const s16 cheepCheepChase_DrawText[];
extern s16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;

// Set up the object manager, camera and lights and add the main objects.
void cheepCheepChase_Setup(void) {
    s32 camIndex;

    Hu3DAnimInit(50);
    HmfSprInit(0x20);
    omInitObjMan(50, 0);
    omSysObjInit();
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    cheepCheepChase_ProcInit();
    cheepCheepChase_WorkInit();
    cheepCheepChase_ProcAdd(0, 0, -1, 0, 0, cheepCheepChase_CameraStart, 0, 0);
    omAddObj(100, 0, 0, -1, cheepCheepChase_MainCreate);
    omAddObj(1000, 0, 0, -1, cheepCheepChase_CheckExitRequest);
    GMesPreload(cheepCheepChase_StartText, 1);
    GMesPreload(cheepCheepChase_FinishText, 1);
    GMesPreload(cheepCheepChase_DrawText, 1);
}

// Allocate the game's work areas and give each player a random lane.
void cheepCheepChase_WorkInit(void) {
    void *mem;
    s16 i;
    s16 j;

    cheepCheepChase_Work = mem = HuMemAllocTag(sizeof(CheepWork), 0x7918);
    memset(mem, 0, sizeof(CheepWork));
    cheepCheepChase_Work->pieces = mem = HuMemAllocTag(6 * sizeof(CheepObstacle), 0x7918);
    memset(mem, 0, 6 * sizeof(CheepObstacle));
    cheepCheepChase_Work->obstacles = mem = HuMemAllocTag(8 * sizeof(CheepObstacle), 0x7918);
    memset(mem, 0, 8 * sizeof(CheepObstacle));
    cheepCheepChase_Work->courseOrder = mem = HuMemAllocTag(7, 0x7918);
    memset(mem, 0, 7);
    cheepCheepChase_Work->obstacleRows = mem = HuMemAllocTag(7, 0x7918);
    memset(mem, 0, 7);
    cheepCheepChase_Players = mem = HuMemAllocTag(4 * sizeof(CheepPlayer), 0x7918);
    memset(mem, 0, 4 * sizeof(CheepPlayer));
    cheepCheepChase_BigFish = mem = HuMemAllocTag(8, 0x7918);
    memset(mem, 0, 8);
    for (i = 0; i < 4; i++) {
        cheepCheepChase_LaneTbl[i] = ((rand8() << 8) | rand8()) % 4;
        for (j = 0; j < i; j++) {
            if (cheepCheepChase_LaneTbl[j] == cheepCheepChase_LaneTbl[i]) {
                i--;
                break;
            }
        }
    }
}

// Fade out and leave when D_800D530C_main is 1.
void cheepCheepChase_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = cheepCheepChase_WaitExitWipeOut;
    }
}

// Wait for the fade out.
void cheepCheepChase_WaitExitWipeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = (void *)cheepCheepChase_ExitOverlay;
    }
}

// Blank the screen and leave the overlay.
void cheepCheepChase_ExitOverlay(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Keep the camera angles within 0 to 360.
void cheepCheepChase_CameraAnglesWrap(void) {
    if (CRot.x > 360.0f) {
        CRot.x -= 360.0f;
    } else if (CRot.x < 0.0f) {
        CRot.x += 360.0f;
    }
    if (CRot.y > 360.0f) {
        CRot.y -= 360.0f;
    } else if (CRot.y < 0.0f) {
        CRot.y += 360.0f;
    }
    cheepCheepChase_ProcListRun(0);
}

// Add every object and fade in.
void cheepCheepChase_MainCreate(omObjData *obj) {
    u8 i;
    s32 attr = 0x499;

    omAddObj(10, 7, 0, -1, cheepCheepChase_CourseCreate);
    omSetStatBit(omAddObj(10, 4, 0, -1, cheepCheepChase_WaterCreate), 0xA0);
    omAddObj(10, 3, 0, -1, cheepCheepChase_SideCreate);
    omAddObj(10, 8, 0, -1, cheepCheepChase_ObstaclesCreate);
    MgPhysicsInit();
    MgShadowTypeSet(1);
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[i] = omAddObj(200, 10, 44, -1, cheepCheepChase_PlayerCreate);
    }
    omSetStatBit(omAddObj(300, 2, 2, -1, cheepCheepChase_BigFishCreate), 0xA0);
    for (i = 0; i < 18; i++) {
        cheepCheepChase_AnimModelCreate(0x47, 5, 1.0f, attr);
    }
    for (i = 0; i < 4; i++) {
        cheepCheepChase_AnimModelCreate(1, 0x13, 2.0f, attr);
    }
    for (i = 0; i < 8; i++) {
        cheepCheepChase_AnimModelCreate(0x47, 7, 1.0f, attr);
    }
    for (i = 0; i < 8; i++) {
        cheepCheepChase_AnimModelCreate(0x47, 6, 1.0f, attr);
    }
    cheepCheepChase_ProcAdd(1, 0, -1, 0, 0, cheepCheepChase_GameStart, 1, 0);
    WipeCreateIn(0xFF, 0x10);
    obj->func = (omObjFunc)cheepCheepChase_MainUpdate;
}

// Run the camera functions and update the animated models.
void cheepCheepChase_MainUpdate(void) {
    cheepCheepChase_ProcListRun(1);
    cheepCheepChase_AnimModelsUpdate();
    cheepCheepChase_CameraAnglesWrap();
}

// Load the river pieces.
void cheepCheepChase_CourseCreate(omObjData *obj) {
    s16 i;

    obj->model[0] = cheepCheepChase_Work->pieces[0].model = ModelRead3(0x470000, 0x9D);
    obj->model[1] = cheepCheepChase_Work->pieces[1].model = ModelRead3(0x470002, 0x9D);
    obj->model[2] = cheepCheepChase_Work->pieces[2].model = ModelRead3(0x470001, 0x9D);
    for (i = 0; i < 3; i++) {
        obj->model[i + 3] = cheepCheepChase_Work->pieces[i + 3].model = Hu3DModelLink(obj->model[2]);
    }
    obj->model[6] = ModelRead3(0x470008, 0x9D);
    cheepCheepChase_ProcAdd(2, 0, obj->model[6], 0, 0, cheepCheepChase_CourseInit, 0, 1);
    cheepCheepChase_ProcAdd(2, 1, -1, 0, 0, cheepCheepChase_CourseExtend, 0, 1);
    cheepCheepChase_ProcAdd(2, 0, -1, 1, 0, cheepCheepChase_BowserHide, 1, 0);
    obj->func = (void (*)(omObjData *))cheepCheepChase_CourseUpdate;
}

// Run the course functions.
void cheepCheepChase_CourseUpdate(void) {
    cheepCheepChase_ProcListRun(2);
}

void cheepCheepChase_WaterUpdate(omObjData *obj);

// Load the four water tiles.
void cheepCheepChase_WaterCreate(omObjData *obj) {
    u16 i;

    obj->model[0] = ModelRead3(0x470003, 0x2009D);
    for (i = 1; i < 4; i++) {
        obj->model[i] = Hu3DModelLink(obj->model[0]);
    }
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->trans.x = 0.0f;
    obj->trans.z = -250.0f;
    obj->trans.y = 110.0f;
    cheepCheepChase_Work->waterTileNo++;
    for (i = 1; i < 4; i++) {
        cheepCheepChase_WaterPlace(obj->model[i]);
    }
    obj->func = cheepCheepChase_WaterUpdate;
}

const s16 cheepCheepChase_StartText[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 cheepCheepChase_FinishText[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0 };

const s16 cheepCheepChase_DrawText[] = { -32157, -32143, -32160, -32138, 0, 0 };

// Scroll the water and move tiles that fall behind to the front.
void cheepCheepChase_WaterUpdate(omObjData *obj) {
    HmfModel *model;
    s16 i;

    Hu3DModelTexScrollSet(obj->model[0], 0.0f, cheepCheepChase_WaterScroll, 0x40, 0x40);
    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        cheepCheepChase_WaterScroll += cheepCheepChase_Work->waterScrollSpeed;
    }
    for (i = 0; i < 4; i++) {
        model = &HmfModelData[obj->model[i]];
        if (Center.z - 900.0f <= model->pos.z) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
        }
        if (Center.z + 1000.0f <= model->pos.z) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
            if (i != 0) {
                cheepCheepChase_WaterPlace(obj->model[i]);
            } else {
                obj->trans.z = -250.0 - cheepCheepChase_Work->waterTileNo * 500.0;
                cheepCheepChase_Work->waterTileNo++;
            }
        }
    }
}

void cheepCheepChase_SideUpdate(omObjData *obj);

// Load the three side scenery pieces (plants and flames, by their model names).
void cheepCheepChase_SideCreate(omObjData *obj) {
    u16 i;

    obj->model[0] = ModelRead3(0x470009, 0x9D);
    for (i = 1; i < 3; i++) {
        obj->model[i] = Hu3DModelLink(obj->model[0]);
    }
    obj->trans.x = -325.0f;
    obj->trans.y = 200.0f;
    obj->trans.z = -800.0f;
    cheepCheepChase_Work->sidePieceNo++;
    for (i = 1; i < 3; i++) {
        cheepCheepChase_SidePlace(obj->model[i]);
    }
    cheepCheepChase_Work->sideMotionEnd = D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02;
    obj->func = cheepCheepChase_SideUpdate;
}

// Move side pieces that fall behind to the front and loop their motion.
void cheepCheepChase_SideUpdate(omObjData *obj) {
    HmfModel *model;
    s16 i;

    for (i = 0; i < 3; i++) {
        model = &HmfModelData[obj->model[i]];
        if (model->pos.z >= Center.z - 800.0) {
            Hu3DModelAttrChange(obj->model[i], 4, 0);
        }
        if (model->pos.z >= Center.z + 700.0) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
            if (i != 0) {
                cheepCheepChase_SidePlace(obj->model[i]);
            } else {
                obj->trans.z = 200.0 - cheepCheepChase_Work->sidePieceNo * 1000.0;
                cheepCheepChase_Work->sidePieceNo++;
            }
        }
        if (HmfModelData[obj->model[i]].unk40 >= cheepCheepChase_Work->sideMotionEnd) {
            HmfModelData[obj->model[i]].unk40 = 0.0f;
        }
    }
}

void cheepCheepChase_ObstacleRowPlace(omObjData *, s16);
void cheepCheepChase_ObstaclesUpdate(omObjData *);

// Load the eight obstacles (spiked bombs, by their model names) and place two rows.
void cheepCheepChase_ObstaclesCreate(omObjData *obj) {
    u16 i;

    obj->model[0] = cheepCheepChase_Work->obstacles[0].model = ModelRead3(0x470004, 0x2008D);
    for (i = 1; i < 8; i++) {
        obj->model[i] = cheepCheepChase_Work->obstacles[i].model = Hu3DModelLink(obj->model[0]);
    }
    for (i = 0; i < 8; i++) {
        Hu3DModelScaleSet(obj->model[i], 0.9f, 0.9f, 0.9f);
    }
    cheepCheepChase_ObstacleRowPlace(obj, 0);
    cheepCheepChase_ObstacleRowPlace(obj, 4);
    cheepCheepChase_Work->obstacleObj = obj;
    obj->func = cheepCheepChase_ObstaclesUpdate;
}

// Bob and sway the obstacles, and place passed rows further ahead.
void cheepCheepChase_ObstaclesUpdate(omObjData *obj) {
    HmfModel *hmf;
    s16 i;

    for (i = 0; i < 8; i++) {
        hmf = &HmfModelData[obj->model[i]];
        if (cheepCheepChase_Work->obstacles[i].swept == 0) {
            if (cheepCheepChase_Work->obstacles[i].hit == 0) {
                cheepCheepChase_BobAngle += 0.25f;
                if (cheepCheepChase_BobAngle > 180.0f) {
                    cheepCheepChase_BobAngle = 0.0f;
                }
                if (i == 0) {
                    obj->trans.y = 105.0 - sindf(cheepCheepChase_BobAngle) * 20.0f * 5.0f * 0.1;
                } else {
                    hmf->pos.y = 105.0 - sindf(cheepCheepChase_BobAngle) * 20.0f * 5.0f * 0.1;
                }
                cheepCheepChase_Work->obstacles[i].swayAngle += 0.75f;
                if (cheepCheepChase_Work->obstacles[i].swayAngle >= 360.0f) {
                    cheepCheepChase_Work->obstacles[i].swayAngle -= 360.0f;
                }
                cheepCheepChase_Work->obstacles[i].sway = sindf(cheepCheepChase_Work->obstacles[i].swayAngle) * (cheepCheepChase_Work->obstacles[i].row * 15.0);
                if (i == 0) {
                    obj->trans.z = -(cheepCheepChase_Work->obstacleRows[cheepCheepChase_Work->obstacles[i].row] * 100) + cheepCheepChase_Work->obstacles[i].sway;
                } else {
                    hmf->pos.z = -(cheepCheepChase_Work->obstacleRows[cheepCheepChase_Work->obstacles[i].row] * 100) + cheepCheepChase_Work->obstacles[i].sway;
                }
                if (hmf->pos.z >= Center.z - 1000.0f) {
                    Hu3DModelAttrChange(obj->model[i], 4, 0);
                }
            } else {
                Hu3DModelAttrChange(obj->model[i], 4, 4);
            }
        }
        if (hmf->pos.z >= Center.z + 700.0f) {
            Hu3DModelAttrChange(obj->model[i], 4, 4);
            if ((i == 0) | (i == 4)) {
                cheepCheepChase_ObstacleRowPlace(obj, i);
            }
        }
    }
}

const CheepChrFloatTbl cheepCheepChase_FloatHeightTbl = { { -0.2f, 0.1f, 0.0f, 0.0f, 0.0f, 0.1f, 0.0f, 0.0f } };

typedef struct CheepSetupData {
    /* 0x00 */ char unk00[0x57];
    /* 0x57 */ u8 pad;
} CheepSetupData;
s16 cheepCheepChase_ProcAdd(s8 index, s8 bucket, s16 model, s8 unk01, s32 unk04, void (*func)(CheepProc *), u8 keep, u8 call);
extern s32 D_800A178C_main[][6];
extern const CheepChrFloatTbl cheepCheepChase_FloatHeightTbl;
void cheepCheepChase_PlayerMotionApply(CheepProc *work);
void cheepCheepChase_ObstacleHitCheck(CheepProc *);
void cheepCheepChase_PlayerUpdate(omObjData *obj);

// Create a player on the start platform.
void cheepCheepChase_PlayerCreate(omObjData *obj) {
    CheepChrFloatTbl tbl;
    s32 k;
    s32 chr;
    s32 m0;
    s32 m2;
    CheepSetupData *data;

    k = 0x2A9;
    tbl = cheepCheepChase_FloatHeightTbl;
    obj->work[0] = D_800EC280_minigame;
    chr = GwPlayer[D_800EC280_minigame].chr;
    m0 = D_800A178C_main[chr][0];
    m2 = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, m0, m2, D_800EC280_minigame, k, 0x2BD);
    obj->model[9] = ModelRead3(0x47000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[9], 4, 4);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0xD), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x3B), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x28, HuCharDataIdGet(chr, 0x3C), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x2A, HuCharDataIdGet(chr, 0x59), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x2B, HuCharDataIdGet(chr, 0x5D), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x3E7);
    Hu3DModelScaleSet(obj->model[0], 0.7f, 0.7f, 0.7f);
    obj->trans.x = 300.0 - (cheepCheepChase_LaneTbl[D_800EC280_minigame] + 1.0f) * 120.0;
    obj->trans.y = 1060.0f;
    obj->trans.z = -600.0f;
    obj->rot.y = 180.0f;
    MgPlayerMotionSet(obj, 0x2A);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    D_800EC280_minigame++;
    data = obj->data;
    cheepCheepChase_Players[obj->work[0]].padNo = data->pad;
    cheepCheepChase_Players[obj->work[0]].mode = 0;
    cheepCheepChase_Players[obj->work[0]].baseY = tbl.v[GwPlayer[obj->work[0]].chr] * 20.0f * 5.0f;
    cheepCheepChase_Players[obj->work[0]].surpriseMotionEnd = D_800CCF58_main[HmfModelData[obj->model[9]].unk02].unk02;
    cheepCheepChase_ProcAdd(obj->work[0] + 4, 9, obj->model[0], 0, 0, cheepCheepChase_PlayerMotionApply, 0, 0);
    cheepCheepChase_ProcAdd(obj->work[0] + 4, 8, obj->model[0], 1, 0, cheepCheepChase_ObstacleHitCheck, 1, 0);
    obj->func = cheepCheepChase_PlayerUpdate;
}

void cheepCheepChase_ProcListSort(CheepProcList *list);

// Run the player's functions.
void cheepCheepChase_PlayerUpdate(omObjData *obj) {
    CheepProcList *list = (CheepProcList *)cheepCheepChase_ProcLists + (obj->work[0] + 4);
    CheepProc *nodes = list->nodes;
    s8 i;
    s8 j;

    if (list->unk05) {
        cheepCheepChase_ProcListSort(list);
    }
    for (i = 0; i < 10; i++) {
        for (j = list->heads[i]; j != -1; j = list->nodes[j].next) {
            list->nodes[j].timer = obj->work[0];
            list->nodes[j].func(&nodes[j]);
        }
    }
    MgPlayerMotionUpdate(obj);
}

// Create the big fish that chases the players.
void cheepCheepChase_BigFishCreate(omObjData *obj) {
    s16 node;

    obj->model[1] = cheepCheepChase_BigFish->model = ModelRead3(0xA0086, 0x289);
    obj->model[0] = ModelRead3(0xA0087, 0x28D);
    obj->motion[0] = ModelRead3(0xA0088, 0x28D);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->motion[0], 2, 2);
    Hu3DModelVtxBufferCopy(obj->model[1]);
    Hu3DModelObjAllAttrChange(obj->model[1], 0x20000, 0x20000);
    Hu3DModelObjAllAttrChange(obj->model[0], 0x20000, 0x20000);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[0]);
    Hu3DModelScaleSet(obj->model[1], 1.4f, 1.4f, 1.4f);
    Hu3DModelPosSet(obj->model[1], 0.0f, 40.0f, 0.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 180.0f, 0.0f);
    node = cheepCheepChase_ProcAdd(3, 7, -1, 0, 0, cheepCheepChase_BigFishMorphUpdate, 0, 0);
    ((CheepProcList *)cheepCheepChase_ProcLists)[3].nodes[node].timer = obj->model[1];
    ((CheepProcList *)cheepCheepChase_ProcLists)[3].nodes[node].morphModel = obj->model[0];
    cheepCheepChase_ProcAdd(3, 8, obj->model[1], 0, 0, cheepCheepChase_BigFishMotionLoop, 0, 1);
    cheepCheepChase_ProcAdd(3, 9, obj->model[1], 1, 0, cheepCheepChase_BigFishSplash, 0, 0);
    cheepCheepChase_ProcAdd(3, 1, obj->model[1], 1, 0, cheepCheepChase_BigFishRowCheck, 1, 0);
    obj->func = (omObjFunc)cheepCheepChase_BigFishUpdate;
}

// Run the big fish's functions.
void cheepCheepChase_BigFishUpdate(void) {
    cheepCheepChase_ProcListRun(3);
}

// Set the opening camera view.
void cheepCheepChase_CameraStart(CheepProc *work) {
    if (work->step == 0) {
        Center.x = -26.0f;
        Center.y = 327.0f;
        Center.z = -485.0f;
        CRot.x = 320.0f;
        CRot.y = 180.0f;
        CRot.z = 0.0f;
        CZoom = 1670.0f;
        cheepCheepChase_ProcKill(0, work);
    }
}

// Move the camera with the first controller and print its values. Not used by the game.
void cheepCheepChase_CameraDebug(CheepProc *work) {
    u16 held;

    switch (work->step) {
        case 0:
            work->counters[0] = 1;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->step = 1;
            break;
        case 1:
            if (work->counters[1] != 0) {
                if (work->counters[1] == 1) {
                    sprintf(D_800D5218_main, "C: TRANSLATE ADD: %d", work->counters[0]);
                } else {
                    sprintf(D_800D5218_main, "C: ROTATE");
                }
                print8(16, 56, D_800D5218_main);
                sprintf(D_800D5218_main, "CZOOMM %.2f", CZoom);
                print8(16, 64, D_800D5218_main);
                sprintf(D_800D5218_main, "CCENTER_X %.2f Y %.2f Z %.2f", Center.x, Center.y, Center.z);
                print8(16, 72, D_800D5218_main);
                sprintf(D_800D5218_main, "CROTATE_X %.2f Y %.2f Z %.2f", CRot.x, CRot.y, CRot.z);
                print8(16, 80, D_800D5218_main);
            }
            held = D_800CDA7C_main[0];
            if (D_800D5558_main[0] & 0x2000) {
                work->counters[1]++;
            }
            if (work->counters[1] >= 3) {
                work->counters[1] = 0;
            }
            if (work->counters[1] == 1) {
                if (held & 0x400) {
                    Center.z += work->counters[0];
                }
                if (held & 0x200) {
                    Center.x += work->counters[0];
                }
                if (held & 0x800) {
                    Center.z -= work->counters[0];
                }
                if (held & 0x100) {
                    Center.x -= work->counters[0];
                }
                if (held & 8) {
                    Center.y += work->counters[0];
                }
                if (held & 4) {
                    Center.y -= work->counters[0];
                }
                if (work->counters[2] == 15) {
                    work->counters[2] = 0;
                    if (held & 0x8000) {
                        work->counters[0]++;
                    }
                    if (held & 0x4000) {
                        work->counters[0]--;
                    }
                    if (work->counters[0] >= 125) {
                        work->counters[0] = 0;
                    }
                } else {
                    work->counters[2]++;
                }
            } else if (work->counters[1] == 2) {
                if (held & 0x400) {
                    CRot.x += 1.0f;
                }
                if (held & 0x800) {
                    CRot.x -= 1.0f;
                }
                if (held & 0x200) {
                    CRot.y -= 1.0f;
                }
                if (held & 0x100) {
                    CRot.y += 1.0f;
                }
                if (held & 8) {
                    CZoom += 10.0f;
                }
                if (held & 4) {
                    CZoom -= 10.0f;
                }
            }
            break;
    }
}

// Swing the camera round for the opening, then start following.
void cheepCheepChase_CameraOpeningTurn(CheepProc *work) {
    f32 t;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->step = 1;
            break;
        case 1:
            t = work->counters[0] * 0.025f * 90.0f;
            t = sindf(t);
            CZoom = t * 230.0f + 1670.0f;
            Center.x = t * -244.0f + -26.0f;
            Center.y = t * -343.0f + 327.0f;
            Center.z = t * 30.0f + -485.0f;
            CRot.x = t * -5.0f + 320.0f;
            CRot.y = t * -90.0f + 180.0f;
            if (++work->counters[0] > 40.0f) {
                CZoom = 1900.0f;
                Center.x = -270.0f;
                Center.y = -16.0f;
                Center.z = -455.0f;
                CRot.x = 315.0f;
                CRot.y = 90.0f;
                cheepCheepChase_ProcKill(0, work);
                cheepCheepChase_ProcAdd(0, 2, -1, 0, 0, cheepCheepChase_CameraFollow, 0, 0);
            }
            break;
    }
}

// Move the camera to the winner.
void cheepCheepChase_CameraToWinner(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[0];
    CheepPlayer *anim = cheepCheepChase_Players;
    f32 t;
    s16 i;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            for (i = 0; i < 4; i++, obj++, anim++) {
                if (anim->mode == 6) {
                    work->params[0] = obj->trans.x - 450.0;
                    work->params[1] = obj->trans.z - 80.0;
                }
            }
            work->step = 1;
            break;
        case 1:
            t = work->counters[0] * 0.025f * 90.0f;
            t = sindf(t);
            CZoom = t * -770.0f + 1900.0f;
            Center.x = (work->params[0] - -270.0f) * t + -270.0f;
            Center.y = t * 101.0f + -16.0f;
            Center.z = (work->params[1] - -455.0f) * t + -455.0f;
            CRot.x = t * 25.0f + 315.0f;
            CRot.y = t * 31.0f + 90.0f;
            if (++work->counters[0] > 40.0f) {
                CZoom = 1130.0f;
                Center.x = work->params[0];
                Center.y = 85.0f;
                Center.z = work->params[1];
                CRot.x = 340.0f;
                CRot.y = 121.0f;
                cheepCheepChase_ProcKill(0, work);
            }
            break;
    }
}

// Move the camera along with the player furthest ahead.
void cheepCheepChase_CameraFollow(CheepProc *work) {
    s16 i;
    f32 z;

    switch (work->step) {
        case 0:
            work->params[0] = Center.z;
            work->step = 1;
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                z = D_800EC598_minigame[i]->trans.z + 255.0f;
                if (z < work->params[0]) {
                    work->params[0] = z;
                }
            }
            Center.z = work->params[0];
            break;
        case 2: // empty case needed to match
            break;
    }
}

// Opening: the players drop in, the fish appears and, after the start message, controls are turned on.
void cheepCheepChase_GameStart(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[0];
    s16 i;

    if (cheepCheepChase_SurprisedNum >= 4) {
        HuAudSeqPlay(0x34);
    }
    switch (work->step) {
        case 0:
            cheepCheepChase_FishSfxNo = HuAudFXPlay(0x433);
            work->timer = 0;
            work->step = 1;
            break;
        case 1:
            switch (work->timer++) {
                case 10:
                    for (i = 0; i < 4; i++, obj++) {
                        cheepCheepChase_ProcAdd(i + 4, 0, obj->model[0], 0, 0, cheepCheepChase_PlayerDropIn, 0, 0);
                    }
                    break;
                case 80:
                    cheepCheepChase_ProcAdd(2, 0, cheepCheepChase_Work->bowserModel, 0, 0, cheepCheepChase_BowserAnim, 0, 0);
                    break;
                case 90:
                    for (obj = D_800EC598_minigame[0], i = 0; i < 4; i++, obj++) {
                        cheepCheepChase_ProcAdd(i + 4, 4, obj->model[0], 0, 0, cheepCheepChase_PlayerSurprised, 0, 0);
                    }
                    break;
                case 70:
                    cheepCheepChase_ProcAdd(0, 0, -1, 0, 0, cheepCheepChase_CameraOpeningTurn, 0, 0);
                    break;
                case 110:
                    GMesCreate(3);
                    HuAudFXPlay(0xE);
                    cheepCheepChase_StartState = 1;
                    break;
                default:
                    if (cheepCheepChase_StartState == 1) {
                        if (++cheepCheepChase_StartWait > 60) {
                            for (i = 0; i < 4; i++, obj++) {
                                if (GwPlayer[obj->work[0]].stat & 1) {
                                    if (cheepCheepChase_ControlType == 0) {
                                        cheepCheepChase_ProcAdd(i + 4, 0, obj->model[0], 0, 0, cheepCheepChase_CpuInput, 0, 0);
                                    } else {
                                        cheepCheepChase_ProcAdd(i + 4, 0, obj->model[0], 0, 0, cheepCheepChase_CpuInputAlt, 0, 0);
                                    }
                                }
                                if (cheepCheepChase_ControlType == 0) {
                                    cheepCheepChase_ProcAdd(i + 4, 1, obj->model[0], 0, 0, cheepCheepChase_PlayerInput, 0, 0);
                                } else {
                                    cheepCheepChase_ProcAdd(i + 4, 1, obj->model[0], 0, 0, cheepCheepChase_PlayerInputAlt, 0, 0);
                                }
                                cheepCheepChase_ProcAdd(i + 4, 2, obj->model[0], 0, 0, cheepCheepChase_PlayerSwim, 0, 0);
                                cheepCheepChase_ProcAdd(i + 4, 3, obj->model[0], 0, 0, cheepCheepChase_PlayerDive, 0, 0);
                            }
                            cheepCheepChase_ReleaseTime = work->timer + 10;
                            cheepCheepChase_StartState = 2;
                        }
                    } else if (cheepCheepChase_StartState == 2 && work->timer >= cheepCheepChase_ReleaseTime) {
                        cheepCheepChase_ProcAdd(3, 0, cheepCheepChase_BigFish->model, 0, 0, cheepCheepChase_BigFishMove, 0, 0);
                        cheepCheepChase_ProcKill(1, work);
                        cheepCheepChase_ProcAdd(1, 0, -1, 1, 0, cheepCheepChase_GoalCheck, 0, 0);
                    }
                    break;
            }
            break;
    }
}

// End the game when a player reaches the goal, picking one at random if several do at once.
void cheepCheepChase_GoalCheck(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[0];
    CheepPlayer *anim = cheepCheepChase_Players;
    s16 count = 0;
    s16 list[4] = { -1, -1, -1, -1 };
    s16 pick;
    s16 i;

    switch (work->step) {
        case 0:
            break;
        case 1:
            if (cheepCheepChase_Work->eatenNum == 4) {
                cheepCheepChase_ProcListClear(1);
                cheepCheepChase_ProcAdd(1, 0, -1, 0, 0, cheepCheepChase_DrawResult, 0, 1);
                break;
            }
            if (cheepCheepChase_Work->caughtNum == 4) {
                break;
            }
            if (cheepCheepChase_Work->goalZ != 0.0f) {
                for (i = 0; i < 4; i++, obj++) {
                    if (obj->trans.z < cheepCheepChase_Work->goalZ - 350.0) {
                        list[count++] = i;
                    }
                }
            }
            if (count != 0) {
                pick = ((rand8() << 8) | rand8()) % count;
                for (i = 0; i < 4; i++, anim++) {
                    if (anim->mode != 4) {
                        if (i == list[pick]) {
                            cheepCheepChase_Work->winnerNo = i;
                            anim->mode = 6;
                        } else {
                            anim->mode = 7;
                        }
                        cheepCheepChase_ProcListClear(i + 4);
                        cheepCheepChase_ProcAdd(i + 4, 0, obj->model[0], 0, 0, cheepCheepChase_PlayerGoal, 0, 0);
                    }
                }
                cheepCheepChase_ProcKill(1, work);
                HuAudSeqFadeOut(0x78);
                GMesCreate(0xE);
                cheepCheepChase_ProcAdd(1, 0, -1, 0, 0, cheepCheepChase_FishSfxFade, 0, 1);
                cheepCheepChase_Work->waterScrollSpeed = 0.4f;
            }
            break;
    }
}

// Fade out the fish's sound.
void cheepCheepChase_FishSfxFade(CheepProc *work) {
    if (work->step == 0) {
        work->timer = 0;
        work->step = 1;
    }
    if (++work->timer >= 16) {
        work->timer = 15;
        HuAudFXFadeOut(cheepCheepChase_FishSfxNo, 15);
        cheepCheepChase_ProcKill(1, work);
    }
}

// Show the winner's message, give 10 coins and leave.
void cheepCheepChase_WinnerResult(CheepProc *work) {
    switch (work->step) {
        case 0:
            work->timer = 0;
            work->step = 1;
            break;
        case 1:
            if (cheepCheepChase_WinnerState >= 2) {
                if (GMesStatGet() == 0) {
                    cheepCheepChase_WinnerState = 3;
                }
                if (cheepCheepChase_WinnerState == 3) {
                    if (++work->timer >= 15) {
                        WipeCreateOut(0, 20);
                        work->step = 2;
                    }
                }
            } else {
                if (work->timer++ == 0) {
                    GMesCreate(0x16, GwPlayer[cheepCheepChase_Work->winnerNo].chr);
                    HuAudSeqPlay(0x65);
                    GwPlayer[cheepCheepChase_Work->winnerNo].bonusCoin += 10;
                }
                if (GMesStatGet() != 0) {
                    work->timer = 0;
                    cheepCheepChase_WinnerState = 2;
                }
            }
            break;
        case 2:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
    }
}

// Show the draw message when nobody reaches the goal and leave.
void cheepCheepChase_DrawResult(CheepProc *work) {
    if (cheepCheepChase_DrawState == 1 && GMesStatGet() == 0) {
        work->step = 99;
        work->timer = 0;
        cheepCheepChase_DrawState = 2;
    }
    switch (work->step) {
        case 0:
            work->timer = 0;
            work->step = 1;
            break;
        case 1:
            switch (work->timer++) {
                case 0:
                    HuAudSeqFadeOut(120);
                    GMesCreate(0xE);
                    cheepCheepChase_ProcAdd(1, 0, -1, 0, 0, cheepCheepChase_FishSfxFade, 0, 1);
                    work->step = 3;
                    break;
                case 15:
                    GMesCreate(0x20);
                    HuAudSeqPlay(0x6C);
                    cheepCheepChase_DrawState = 1;
                    break;
            }
            break;
        case 2:
            if (WipeStatGet() == 0) {
                omOvlReturnEx(1);
            }
            break;
        case 3:
            if (GMesStatGet() == 0) {
                work->step = 1;
            }
            break;
        case 99:
            if (++work->timer == 15) {
                WipeCreateOut(0, 20);
                work->step = 2;
            }
            break;
    }
}

// Set the course order and obstacle rows and place the first pieces.
void cheepCheepChase_CourseInit(CheepProc *work) {
    s16 i;

    switch (work->step) {
        case 0:
            cheepCheepChase_Work->pieces[0].unk04 = 1200.0f;
            cheepCheepChase_Work->pieces[0].unk08 = 600.0f;
            cheepCheepChase_Work->pieces[0].length = 1000.0f;
            cheepCheepChase_Work->pieces[1].unk04 = 1200.0f;
            cheepCheepChase_Work->pieces[1].unk08 = 600.0f;
            cheepCheepChase_Work->pieces[1].length = 1000.0f;
            for (i = 0; i < 4; i++) {
                cheepCheepChase_Work->pieces[i + 2].unk04 = 1200.0f;
                cheepCheepChase_Work->pieces[i + 2].unk08 = 600.0f;
                cheepCheepChase_Work->pieces[i + 2].length = 1000.0f;
            }
            cheepCheepChase_Work->waterTileNo = 0;
            cheepCheepChase_Work->sidePieceNo = 0;
            cheepCheepChase_Work->nextRow = 0;
            cheepCheepChase_Work->goalZ = 0.0f;
            cheepCheepChase_Work->waterScrollSpeed = 0.4f;
            cheepCheepChase_Work->winnerNo = -1;
            cheepCheepChase_Work->eatenNum = 0;
            cheepCheepChase_Work->caughtNum = 0;
            cheepCheepChase_Work->courseOrder[0] = 0;
            cheepCheepChase_Work->courseOrder[1] = 2;
            cheepCheepChase_Work->courseOrder[2] = 3;
            cheepCheepChase_Work->courseOrder[3] = 4;
            cheepCheepChase_Work->courseOrder[4] = 5;
            cheepCheepChase_Work->courseOrder[5] = 2;
            cheepCheepChase_Work->courseOrder[6] = 1;
            for (i = 0; i < 5; i++) {
                cheepCheepChase_CoursePiecePlace(i);
            }
            cheepCheepChase_CoursePiecePlace(6);
            cheepCheepChase_Work->obstacleRows[0] = 10;
            cheepCheepChase_Work->obstacleRows[1] = 18;
            cheepCheepChase_Work->obstacleRows[2] = 28;
            cheepCheepChase_Work->obstacleRows[3] = 32;
            cheepCheepChase_Work->obstacleRows[4] = 40;
            cheepCheepChase_Work->obstacleRows[5] = 47;
            cheepCheepChase_Work->obstacleRows[6] = 56;
            cheepCheepChase_Work->bowserModel = work->model;
            Hu3DModelScaleSet(work->model, 1.4f, 1.4f, 1.4f);
            Hu3DModelPosSet(work->model, 0.0f, -100.0f, 0.0f);
            Hu3DModelAttrChange(work->model, 4, 0);
            HmfModelData[work->model].unk44 = 0.0f;
            HmfModelData[work->model].unk40 = 0.0f;
            cheepCheepChase_ProcKill(2, work);
            break;
    }
}

void cheepCheepChase_CoursePiecePlace(u8);

// Hide pieces behind the camera and place the next ones.
void cheepCheepChase_CourseExtend(CheepProc *work) {
    CheepCoursePiece *slot;
    HmfModel *model;
    s16 i;

    slot = cheepCheepChase_Work->pieces + 1;
    switch (work->step) {
        case 0:
            work->counters[0] = 5;
            work->step = 1;
            break;
        case 1:
            for (i = 1; i < 6; i++, slot++) {
                model = &HmfModelData[slot->model];
                if (Center.z - 700.0f <= model->pos.z) {
                    Hu3DModelAttrChange(slot->model, 4, 0);
                }
                if (Center.z + 1700.0f <= model->pos.z) {
                    Hu3DModelAttrChange(slot->model, 4, 4);
                    if (i >= 2 && work->counters[0] < 7) {
                        cheepCheepChase_CoursePiecePlace(work->counters[0]++);
                    }
                }
            }
            break;
        case 2:
            break;
    }
}

// Show the Bowser model at the start only while the camera is near it.
void cheepCheepChase_BowserHide(CheepProc *work) {
    CheepCoursePiece *slot = cheepCheepChase_Work->pieces;
    HmfModel *model = &HmfModelData[slot->model];

    switch (work->step) {
        case 0:
            break;
        case 1:
            if (model->pos.z >= Center.z - 700.0f) {
                Hu3DModelAttrChange(slot->model, 4, 0);
            }
            if (model->pos.z >= Center.z + 1700.0f + 400.0) {
                Hu3DModelAttrChange(slot->model, 4, 4);
                cheepCheepChase_ProcKill(2, work);
                Hu3DModelAttrChange(cheepCheepChase_Work->bowserModel, 4, 4);
            }
            break;
        case 2:
            break;
    }
}

// Put the piece for one step of the course after the ones before it.
void cheepCheepChase_CoursePiecePlace(u8 count) {
    CheepCoursePiece *slot;
    f32 z = 0.0f;
    s16 i;

    if (count != 0) {
        for (i = 0; i < count; i++) {
            slot = &cheepCheepChase_Work->pieces[cheepCheepChase_Work->courseOrder[i]];
            z -= slot->length;
        }
    }
    slot = &cheepCheepChase_Work->pieces[cheepCheepChase_Work->courseOrder[count]];
    if (cheepCheepChase_Work->courseOrder[count] == 1) {
        cheepCheepChase_Work->goalZ = z;
    }
    Hu3DModelPosSet(slot->model, 0.0f, 0.0f, z);
}

// Play the Bowser model's animation.
void cheepCheepChase_BowserAnim(CheepProc *work) {
    HmfModel *m = &HmfModelData[work->model];

    switch (work->step) {
        case 0:
            HuAudFXPlay(0x435);
            work->params[0] = D_800CCF58_main[HmfModelData[work->model].unk02].unk02 - 1.0f;
            m->unk44 = 1.0f;
            work->step = 1;
            break;
        case 1:
            if (HmfModelData[work->model].unk40 >= work->params[0]) {
                cheepCheepChase_ProcKill(2, work);
            }
            break;
    }
}

// Put a water tile at the front.
void cheepCheepChase_WaterPlace(s16 model) {
    Hu3DModelPosSet(model, 0.0f, 110.0f, -250.0 - cheepCheepChase_Work->waterTileNo * 500.0);
    cheepCheepChase_Work->waterTileNo++;
}

// Put a side scenery piece at the front.
void cheepCheepChase_SidePlace(s16 model) {
    Hu3DModelPosSet(model, -325.0f, 200.0f, 200.0 - cheepCheepChase_Work->sidePieceNo * 1000.0);
    cheepCheepChase_Work->sidePieceNo++;
}

// Put four obstacles, one in each lane, at the next row.
void cheepCheepChase_ObstacleRowPlace(omObjData *obj, s16 base) {
    s16 i;

    if (cheepCheepChase_Work->nextRow >= 7) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (base + i == 0) {
            obj->trans.x = 300.0 - (i + 1) * 120.0;
            obj->trans.y = 110.0f;
            obj->trans.z = -(cheepCheepChase_Work->obstacleRows[cheepCheepChase_Work->nextRow] * 100);
        } else {
            Hu3DModelPosSet(obj->model[base + i], 300.0 - (i + 1) * 120.0, 110.0f, -(cheepCheepChase_Work->obstacleRows[cheepCheepChase_Work->nextRow] * 100));
        }
        cheepCheepChase_Work->obstacles[base + i].row = cheepCheepChase_Work->nextRow;
        cheepCheepChase_Work->obstacles[base + i].hit = 0;
        cheepCheepChase_Work->obstacles[base + i].swept = 0;
        cheepCheepChase_Work->obstacles[base + i].cpuSeen = 0;
        cheepCheepChase_Work->obstacles[base + i].swayAngle = ((rand8() << 8) | rand8()) % 361;
    }
    cheepCheepChase_Work->nextRow++;
}

// Opening: a player falls into the water and comes back up.
void cheepCheepChase_PlayerDropIn(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepChrFloatTbl tbl = { { 65.0f, 58.0f, 45.0f, 60.0f, 84.0f, 102.0f, 44.0f, 45.0f } };
    f32 dx;
    f32 dz;
    f32 speed;
    s16 start;
    s16 i;
    s16 j;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->params[1] = obj->trans.y = 1060.0f;
            work->params[2] = 0.0f;
            MgPlayerMotionSet(obj, 0x2A);
            CharFXPlay(0xB8, GwPlayer[obj->work[0]].chr);
            work->step = 1;
            break;
        case 1:
            switch (work->counters[0]) {
                case 0:
                    work->params[2] += 0.1;
                    speed = tbl.v[GwPlayer[obj->work[0]].chr] * -9.8f;
                    obj->trans.y = speed * 0.5 * work->params[2] * work->params[2] + work->params[1];
                    if (obj->trans.y <= 60.0) {
                        CharFXPlay(0x70, GwPlayer[obj->work[0]].chr);
                        work->counters[0] = 1;
                        work->params[2] = 0.0f;
                        for (i = 0; i < 2; i++) {
                            dx = (((rand8() << 8) | rand8()) % 9 - 4) * 0.1;
                            dz = (((rand8() << 8) | rand8()) % 9 - 4) * 0.1;
                            start = 30;
                            for (j = start; j < start + 18; j++) {
                                if ((s16)cheepCheepChase_AnimModelStart(j, dx * 100.0f + obj->trans.x, 160.0f, dz * 100.0f + obj->trans.z, 0.0f, 90.0f, 0.0f, 1.0f, i)) {
                                    break;
                                }
                            }
                        }
                    }
                    break;
                case 1:
                    if (work->params[2] >= 90.0f) {
                        work->params[2] += 5.0f;
                    } else {
                        work->params[2] += 10.0f;
                    }
                    speed = tbl.v[GwPlayer[obj->work[0]].chr] * -9.8f;
                    obj->trans.y = sindf(work->params[2]) * speed * 0.15f;
                    if (obj->trans.y >= cheepCheepChase_Players[obj->work[0]].baseY + 60.0) {
                        work->counters[0] = 2;
                        work->params[2] = 0.0f;
                        CharFXPlay(0x82, GwPlayer[obj->work[0]].chr);
                        obj->trans.y = cheepCheepChase_Players[obj->work[0]].baseY + 60.0;
                    }
                    break;
            }
            if (work->counters[0] == 2) {
                MgPlayerMotionSet(obj, 0x26);
                cheepCheepChase_ProcKill(work->timer + 4, work);
            }
            break;
    }
}

// Opening: show a surprise mark over a player as the fish appears.
void cheepCheepChase_PlayerSurprised(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    f32 scale = 0.0f;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 0;
            work->step = 1;
            break;
        case 1:
            switch (work->counters[0]) {
                case 0:
                    MgPlayerMotionSet(obj, 0x2B);
                    work->counters[0] = 1;
                    break;
                case 1:
                    if (++work->counters[1] > 7.0f) {
                        if (work->vibrated == 0) {
                            omVibrate(work->timer, 10, 0, 10);
                            work->vibrated = 1;
                        }
                        switch (work->counters[3]) {
                            case 0:
                                if (cheepCheepChase_CalcLerp(&scale, (u8 *)&work->counters[2], 1.2f, 2.5f, 3.0f)) {
                                    work->counters[2] = 0;
                                    work->counters[3] = 1;
                                }
                                Hu3DModelAttrChange(obj->model[9], 4, 0);
                                break;
                            case 1:
                                if (cheepCheepChase_CalcLerp(&scale, (u8 *)&work->counters[2], 2.5f, 0.8f, 3.0f)) {
                                    HmfModelData[obj->model[0]].unk44 = 0.75f;
                                    work->counters[2] = 0;
                                    work->counters[3] = 2;
                                    Hu3DModelAttrChange(obj->model[9], 4, 4);
                                    cheepCheepChase_SurprisedNum++;
                                }
                                break;
                        }
                        Hu3DModelPosSet(obj->model[9], obj->trans.x - 10.0, obj->trans.y + 200.0, obj->trans.z - 30.0);
                        Hu3DModelScaleSet(obj->model[9], scale, scale, scale);
                        HmfModelData[obj->model[9]].rot.y = CRot.y - 90.0f;
                    }
                    break;
            }
            if (work->counters[1]++ > 40.0f) {
                work->counters[0] = 2;
            }
            if (work->counters[0] == 2) {
                cheepCheepChase_MotionRequest((CheepMotionView *)&cheepCheepChase_Players[obj->work[0]], 0x26, 1);
                HmfModelData[obj->model[0]].unk44 = 1.0f;
                HmfModelData[obj->model[9]].rot.y = 0.0f;
                cheepCheepChase_ProcKill(work->timer + 4, work);
                cheepCheepChase_ProcAdd(obj->work[0] + 4, 4, obj->model[0], 0, 0, cheepCheepChase_PlayerEffects, 0, 0);
            }
            break;
    }
}

// Ending: the winner swims on and poses; the others keep drifting.
void cheepCheepChase_PlayerGoal(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    s32 player;
    s32 motion;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 0;
            work->flags[0] = 0;
            work->params[0] = obj->trans.z;
            work->params[1] = obj->trans.x;
            Hu3DModelAttrChange(obj->model[9], 4, 4);
            work->step = 1;
            break;
        case 1:
            switch (anim->mode) {
                case 7:
                    MgPlayerMotionSet(obj, 0x2A);
                    obj->trans.z += 5.0;
                    work->counters[0] += 0.5;
                    if (work->counters[0] >= 180.0f) {
                        work->counters[0] -= 180.0f;
                    }
                    obj->trans.y = sindf(work->counters[0]) * 20.0f * 5.0f * 0.05f + 80.0;
                    break;
                case 6:
                    if (++work->counters[3] >= 5) {
                        MgPlayerMotionSet(obj, 1);
                        if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                            CharFXPlay(0x1F, GwPlayer[obj->work[0]].chr);
                        }
                        if (work->counters[2] == 0 && cheepCheepChase_CalcLerp(&obj->trans.y, (u8 *)&work->counters[0], anim->baseY + 60.0, 210.0f, 20.0f)) {
                            work->counters[2] = 1;
                        }
                        if (cheepCheepChase_CalcLerp(&obj->trans.z, (u8 *)&work->counters[1], work->params[0], cheepCheepChase_Work->goalZ - 700.0, 70.0f)) {
                            work->counters[1] = 70;
                        }
                        if (cheepCheepChase_CalcLerp(&obj->trans.x, (u8 *)&work->flags[0], work->params[1], 0.0f, 70.0f)) {
                            MgPlayerMotionSet(obj, 0);
                            work->step = 2;
                            cheepCheepChase_ProcAdd(0, 0, -1, 0, 0, cheepCheepChase_CameraToWinner, 0, 0);
                            work->counters[1] = 0;
                        }
                    }
                    Hu3DModelAttrChange(obj->model[1], 4, 0);
                    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 5.0f, obj->trans.z);
                    break;
            }
            break;
        case 2:
            if (cheepCheepChase_CalcLerp(&obj->rot.y, (u8 *)&work->counters[1], 180.0f, 121.0f, 40.0f)) {
                work->step = 3;
                work->counters[1] = 0;
            }
            break;
        case 3:
            if (++work->counters[1] >= 6) {
                player = work->timer;
                motion = cheepCheepChase_WinMotionTbl[GwPlayer[player].chr];
                HuCharTexAnimLoad(obj->model[0], 2, GwPlayer[player].chr, motion);
                cheepCheepChase_ProcKill(work->timer + 4, work);
                MgPlayerMotionSet(obj, 0xD);
                CharVoicePlay(D_800A178C_main[GwPlayer[player].chr][0] | 0x2F);
                cheepCheepChase_ProcAdd(1, 0, -1, 0, 0, cheepCheepChase_WinnerResult, 0, 0);
            }
            break;
    }
}

// Computer player: press A to swim and B to dive under an obstacle.
void cheepCheepChase_CpuInput(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    CheepObstacle *slot;
    s32 found = 0;
    s16 i;

    switch (work->step) {
        case 0:
            switch (GwPlayer[obj->work[0]].cpu_difficulty) {
                case 0:
                    work->counters[0] = 2;
                    work->counters[2] = 3;
                    break;
                case 1:
                    work->counters[0] = 1;
                    work->counters[2] = 3;
                    break;
                case 2:
                    work->counters[0] = 0;
                    work->counters[2] = 3;
                    break;
                case 3:
                    work->counters[0] = 0;
                    work->counters[2] = 2;
                    break;
            }
            work->counters[1] = 0;
            work->counters[3] = ((rand8() << 8) | rand8()) % (work->counters[2] + 1);
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 3) {
                break;
            }
            cheepCheepChase_ComPadClear(anim->padNo);
            for (i = 0; i < 2; i++) {
                slot = &cheepCheepChase_Work->obstacles[i * 4 + (s16)cheepCheepChase_LaneTbl[work->timer]];
                if (slot->cpuSeen == 0 && !(HmfModelData[slot->model].unk18 & 4)) {
                    if (work->counters[0] == 0) {
                        if (-(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + slot->sway + 140.0 > obj->trans.z) {
                            found = 1;
                            slot->cpuSeen = 1;
                        }
                    } else {
                        if (-(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + 140.0 > obj->trans.z) {
                            found = 1;
                            slot->cpuSeen = 1;
                        }
                    }
                }
            }
            if ((s8)found) {
                D_800CDA7C_main[anim->padNo] = 0x4000;
            } else if (work->counters[1]++ > work->counters[0] + work->counters[3]) {
                work->counters[1] = 0;
                work->counters[3] = ((rand8() << 8) | rand8()) % (work->counters[2] + 1);
                ((u16 *)D_800CDA7C_main)[anim->padNo] = 0x8000;
            } else {
                D_800CDA7C_main[anim->padNo] = 0;
            }
            break;
        case 2:
            break;
    }
}

// Computer player for the second control type, which is never used.
void cheepCheepChase_CpuInputAlt(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    CheepObstacle *slot;
    s32 found = 0;
    s16 i;

    switch (work->step) {
        case 0:
            switch (GwPlayer[obj->work[0]].cpu_difficulty) {
                case 0:
                    work->counters[0] = 3;
                    work->counters[2] = 3;
                    break;
                case 1:
                    work->counters[0] = 2;
                    work->counters[2] = 3;
                    break;
                case 2:
                    work->counters[0] = 1;
                    work->counters[2] = 3;
                    break;
                case 3:
                    work->counters[0] = 0;
                    work->counters[2] = 3;
                    break;
            }
            work->counters[1] = 0;
            work->counters[3] = ((rand8() << 8) | rand8()) % (work->counters[2] + 1);
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 3) {
                break;
            }
            cheepCheepChase_ComPadClear(anim->padNo);
            for (i = 0; i < 2; i++) {
                slot = &cheepCheepChase_Work->obstacles[i * 4 + (s16)cheepCheepChase_LaneTbl[work->timer]];
                if (slot->cpuSeen == 0 && !(HmfModelData[slot->model].unk18 & 4)) {
                    if (work->counters[0] == 0) {
                        if (-(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + slot->sway + 100.0f > obj->trans.z) {
                            found = 1;
                            slot->cpuSeen = 1;
                        }
                    } else {
                        if (-(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + 100 > obj->trans.z) {
                            found = 1;
                            slot->cpuSeen = 1;
                        }
                    }
                }
            }
            if ((s8)found) {
                D_800D5558_main[anim->padNo] = 0x2000;
            } else if (work->counters[1]++ > work->counters[0] + work->counters[3]) {
                work->counters[1] = 0;
                work->counters[3] = ((rand8() << 8) | rand8()) % (work->counters[2] + 1);
                ((u16 *)D_800CDA7C_main)[anim->padNo] = 0x8000;
            } else {
                D_800CDA7C_main[anim->padNo] = 0x4000;
            }
            break;
        case 2:
            break;
    }
}

// Clear a controller's input.
void cheepCheepChase_ComPadClear(s32 port) {
    s32 padNo;

    padNo = port & 0xFF;
    D_800CBB6E_main[padNo] = 0;
    D_800D20A1_main[padNo] = 0;
    D_800CDA7C_main[padNo] = 0;
    D_800D5558_main[padNo] = 0;
}

// A swims a stroke; B or Z dives.
void cheepCheepChase_PlayerInput(CheepProc *work) {
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    omObjData *obj = D_800EC598_minigame[work->timer];
    s32 presses;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 0;
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 3) {
                break;
            }
            if (work->counters[0] == 0) {
                if ((u16)D_800CDA7C_main[anim->padNo] & 0x8000) {
                    if (anim->mode == 0) {
                        anim->strokeAngle = 7.0f;
                        anim->mode = 1;
                    } else if (anim->strokeAngle < 90.0f) {
                        anim->strokeAngle += 4.0f;
                    } else {
                        anim->strokeNum++;
                        anim->strokeAngle = 90.0f;
                        presses = anim->strokeNum - 4;
                        if (presses > 0) {
                            anim->strokeBoost = presses * 0.5f;
                            if (anim->strokeBoost >= 4.0f) {
                                anim->strokeBoost = 4.0f;
                            }
                        }
                    }
                    work->counters[0] = 1;
                }
            } else if (!((u16)D_800CDA7C_main[anim->padNo] & 0x8000)) {
                work->counters[0] = 0;
            }
            if (anim->mode == 1 && -(cheepCheepChase_Work->obstacleRows[6] + 2) * 100 < obj->trans.z) {
                if (D_800CDA7C_main[anim->padNo] & 0x4000) {
                    anim->diving[0] = 1;
                }
                if (D_800CDA7C_main[anim->padNo] & 0x2000) {
                    anim->diving[0] = 1;
                }
            }
            if (++work->counters[1] >= 30) {
                work->counters[1] = 0;
                anim->strokeNum = 0;
            }
            break;
        case 2:
            break;
    }
}

// Input for the second control type: A swims, Z dives. Never used.
void cheepCheepChase_PlayerInputAlt(CheepProc *work) {
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    s32 presses;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 0;
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 3) {
                break;
            }
            if (work->counters[0] == 0) {
                if ((u16)D_800CDA7C_main[anim->padNo] & 0x8000) {
                    if (anim->mode == 0) {
                        anim->strokeAngle = 7.0f;
                        anim->mode = 1;
                    } else if (anim->strokeAngle < 90.0f) {
                        anim->strokeAngle += 4.0f;
                    } else {
                        anim->strokeNum++;
                        anim->strokeAngle = 90.0f;
                        presses = anim->strokeNum - 1;
                        if (presses > 0) {
                            anim->strokeBoost = presses * 0.5f;
                            if (anim->strokeBoost >= 4.0f) {
                                anim->strokeBoost = 4.0f;
                            }
                        }
                    }
                    work->counters[0] = 1;
                }
            } else if (D_800CDA7C_main[anim->padNo] & 0x4000) {
                work->counters[0] = 0;
            }
            if (anim->mode == 1 && (D_800D5558_main[anim->padNo] & 0x2000)) {
                anim->diving[0] = 1;
            }
            if (++work->counters[1] >= 30) {
                work->counters[1] = 0;
                anim->strokeNum = 0;
            }
            break;
        case 2:
            break;
    }
}

// Move a player forward during a stroke.
void cheepCheepChase_PlayerSwim(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];

    if (anim->mode == 4) {
        return;
    }
    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 1) {
                if (anim->diving[0] == 0) {
                    work->counters[2] = 0;
                    obj->trans.z -= sindf(anim->strokeAngle) * (anim->strokeBoost + 6.0f);
                    if (HmfModelData[obj->model[0]].unk40 == 0.0f) {
                        HuAudFXPlayPlayerChecked(GwPlayer[obj->work[0]].chr + 0x7A, obj->work[0] + 4);
                    }
                } else {
                    obj->trans.z -= sindf(anim->strokeAngle) * (anim->strokeBoost + 6.0f) - 1.0f;
                }
                anim->strokeAngle += 4.0f;
                if (anim->strokeAngle >= 180.0f) {
                    anim->strokeAngle = 0.0f;
                    anim->mode = 0;
                    cheepCheepChase_MotionRequest((CheepMotionView *)anim, 0x26, 0);
                } else {
                    anim->mode = 1;
                    cheepCheepChase_MotionRequest((CheepMotionView *)anim, 0x27, 1);
                }
            }
            break;
        case 2:
            break;
    }
}

// Take a player under the water and back.
void cheepCheepChase_PlayerDive(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->params[0] = 0.0f;
            work->step = 1;
            break;
        case 1:
            if (anim->diving[0] != 0) {
                work->params[0] += 3.6f;
                if (work->params[0] >= 180.0f) {
                    work->counters[0] = 0;
                    work->counters[1] = 0;
                    work->params[0] = 0.0f;
                    anim->diving[0] = 0;
                }
                obj->trans.y = anim->baseY + 60.0 - sindf(work->params[0]) * 150.0;
                switch (work->counters[1]) {
                    case 0:
                        if (cheepCheepChase_CalcLerp(&obj->rot.x, (u8 *)&work->counters[0], 0.0f, 45.0f, 8.0f)) {
                            work->counters[1] = 1;
                        }
                        break;
                    case 1:
                        if (cheepCheepChase_CalcLerp(&obj->rot.x, (u8 *)&work->counters[0], 45.0f, -45.0f, 24.0f)) {
                            work->counters[1] = 2;
                        }
                        break;
                    case 2:
                        if (cheepCheepChase_CalcLerp(&obj->rot.x, (u8 *)&work->counters[0], -45.0f, 0.0f, 17.0f)) {
                            work->counters[1] = 3;
                        }
                        break;
                }
            }
            break;
        case 2:
            break;
    }
}

// Start the requested motion, at once or when the current one ends.
void cheepCheepChase_PlayerMotionApply(CheepProc *work) {
    HmfModel *model = &HmfModelData[work->model];
    omObjData *object = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];

    switch (work->step) {
        case 0:
            anim->motionPending = FALSE;
            work->step = 1;
            break;
        case 1:
            if (D_800CCF58_main[HmfModelData[work->model].unk02].unk02 - 1 <= model->unk40) {
                anim->motionPending = TRUE;
            }
            if (anim->motionPending) {
                MgPlayerMotionSet(object, anim->motion);
                anim->motionPending = FALSE;
            }
            break;
        case 2:
            break;
    }
}

// Ask for a player motion.
void cheepCheepChase_MotionRequest(CheepMotionView *anim, s16 motion, u8 now) {
    anim->motionNow = now;
    anim->motion = motion;
}

const CheepChrFloatTbl cheepCheepChase_WakeOffsetTbl = { { 0.3f, 0.2f, 0.2f, 0.2f, 0.2f, 0.0f, 0.2f, 0.2f } };

// Show splashes behind a swimmer and a surprise mark when the fish is close.
void cheepCheepChase_PlayerEffects(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    CheepChrFloatTbl tbl;
    f32 scale = 0.0f;
    f32 ofs;
    s16 i;

    tbl = cheepCheepChase_WakeOffsetTbl;
    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->step = 1;
            break;
        case 1:
            if (anim->mode == 1) {
                ofs = tbl.v[GwPlayer[obj->work[0]].chr];
                if (anim->diving[0] == 0 && work->counters[0]++ > 10) {
                    work->counters[0] = 0;
                    for (i = 0; i < 18; i++) {
                        if ((s16)cheepCheepChase_AnimModelStart(i, obj->trans.x - 0.0, 160.0f, obj->trans.z + (0.7 - ofs) * 100.0, 0.0f, 90.0f, 0.0f, 1.0f, 0.0f)) {
                            break;
                        }
                    }
                    for (i = 0; i < 18; i++) {
                        if ((s16)cheepCheepChase_AnimModelStart(i, obj->trans.x + 40.0, 160.0f, obj->trans.z + (0.4 - ofs) * 100.0, 0.0f, 90.0f, 0.0f, 1.0f, 5.0f)) {
                            break;
                        }
                    }
                }
            }
            if (anim->mode != 4) {
                if (HmfModelData[cheepCheepChase_BigFish->model].pos.z - obj->trans.z <= 350.0f) {
                    switch (work->counters[1]) {
                        case 0:
                            if (cheepCheepChase_CalcLerp(&scale, (u8 *)&work->counters[2], 1.2f, 3.0f, 3.0f)) {
                                work->counters[2] = 1;
                                work->counters[1] = 1;
                            }
                            Hu3DModelAttrChange(obj->model[9], 4, 0);
                            break;
                        case 1:
                            if (cheepCheepChase_CalcLerp(&scale, (u8 *)&work->counters[2], 3.0f, 0.8f, 3.0f)) {
                                work->counters[2] = 0;
                                work->counters[1] = 2;
                                HmfModelData[obj->model[9]].unk44 = 1.0f;
                            }
                            break;
                        case 2:
                            scale = 1.2f;
                            if (HmfModelData[obj->model[9]].unk40 >= anim->surpriseMotionEnd) {
                                HmfModelData[obj->model[9]].unk40 = 0.0f;
                            }
                            break;
                    }
                    Hu3DModelPosSet(obj->model[9], obj->trans.x - 10.0, obj->trans.y + 130.0, obj->trans.z - 60.0);
                    Hu3DModelScaleSet(obj->model[9], scale, scale, scale);
                } else {
                    work->counters[1] = 0;
                    Hu3DModelAttrChange(obj->model[9], 4, 4);
                    HmfModelData[obj->model[9]].unk44 = 0.0f;
                    HmfModelData[obj->model[9]].unk40 = 0.0f;
                }
            }
            break;
    }
}

// Stun a player who swims into an obstacle.
void cheepCheepChase_ObstacleHitCheck(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];
    CheepObstacle *slot;
    s16 i;
    s16 j;

    if (work->step != 1) {
        return;
    }
    if (anim->diving[0] != 0) {
        return;
    }
    if (anim->mode == 4) {
        return;
    }
    for (i = 0; i < 2; i++) {
        slot = &cheepCheepChase_Work->obstacles[i * 4 + (s16)cheepCheepChase_LaneTbl[work->timer]];
        if (slot->swept == 0 && !(HmfModelData[slot->model].unk18 & 4)) {
            if (abs((s32)(obj->trans.z - (-(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + slot->sway))) < 90.0) {
                CharFXPlay(0x9D, GwPlayer[obj->work[0]].chr);
                anim->mode = 3;
                for (j = 18; j < 22; j++) {
                    if ((s16)cheepCheepChase_AnimModelStart(j, obj->trans.x, 110.0f, -(cheepCheepChase_Work->obstacleRows[slot->row] * 100) + slot->sway, 0.0f, 90.0f, 0.0f, 1.0f, 0.0f) != 0) {
                        break;
                    }
                }
                slot->hit = 1;
                omVibrate(work->timer, 2, 2, 20);
                CharFXPlayPlayer(0x286, work->timer);
                HuAudFXPlayPlayer(0x434, work->timer);
                cheepCheepChase_ProcAdd(work->timer + 4, 0, -1, 0, 0, cheepCheepChase_PlayerStunned, 0, 0);
            }
        }
    }
}

// Shake a stunned player for 30 frames.
void cheepCheepChase_PlayerStunned(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    CheepPlayer *anim = &cheepCheepChase_Players[work->timer];

    switch (work->step) {
        case 0:
            work->counters[0] = 30;
            work->counters[1] = 0;
            cheepCheepChase_MotionRequest((CheepMotionView *)anim, 0x28, 1);
            work->step = 1;
            break;
        case 1:
            if (!(work->counters[0] & 1)) {
                obj->trans.y = anim->baseY + 60.0 - 10.0;
            } else {
                obj->trans.y = anim->baseY + 60.0 + 10.0;
            }
            if (--work->counters[0] == 0) {
                if (anim->mode != 4) {
                    anim->mode = 0;
                    cheepCheepChase_MotionRequest((CheepMotionView *)anim, 0x26, 1);
                    obj->trans.y = anim->baseY + 60.0;
                }
                cheepCheepChase_ProcKill(obj->work[0] + 4, work);
            }
            break;
    }
}

// Pull a caught player into the fish's mouth.
void cheepCheepChase_PlayerEaten(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[work->timer];
    f32 dx;
    f32 dz;
    s16 i;

    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 4;
            work->flags[0] = 0;
            work->params[0] = obj->trans.x;
            work->params[1] = 0.0f;
            work->params[2] = obj->trans.y;
            HuAudFXPlay(0x432);
            CharFXPlayPlayer(0x286, work->timer);
            work->step = 1;
            break;
        case 1:
            if (work->counters[1] == 0) {
                if (cheepCheepChase_CalcLerp(&obj->trans.x, (u8 *)&work->counters[0], work->params[0], work->params[1], 15.0f)) {
                    work->counters[1] = 1;
                }
                cheepCheepChase_CalcLerp(&obj->trans.y, (u8 *)&work->flags[0], work->params[2], 40.0f, 15.0f);
            }
            if (work->counters[0] <= 10) {
                obj->trans.z += 10.0;
            } else {
                if (cheepCheepChase_SwallowedFlag == 0) {
                    cheepCheepChase_SwallowedFlag = 1;
                }
                obj->trans.z += 50.0;
            }
            if (work->counters[0] >= 5) {
                obj->scale.x = obj->scale.y = obj->scale.z = 1.0f - (work->counters[0] - 5) * 0.035f;
            }
            if (++work->counters[3] >= 2) {
                work->counters[3] = 0;
                dx = (((rand8() << 8) | rand8()) % 5) * 0.1;
                dz = (((rand8() << 8) | rand8()) % 15 - 10) * 0.1;
                for (i = 0; i < 18; i++) {
                    if ((s16)cheepCheepChase_AnimModelStart(i, obj->trans.x - dx * 100.0f, 160.0f, dz * 100.0f + obj->trans.z, 0.0f, 90.0f, 0.0f, 1.0f, 0.0f)) {
                        break;
                    }
                }
            }
            if (work->counters[2] == 0) {
                if (HmfModelData[cheepCheepChase_BigFish->model].pos.z - 40.0 <= obj->trans.z) {
                    work->counters[2] = 1;
                    cheepCheepChase_BigFish->gulp = 1;
                }
            } else if (HmfModelData[cheepCheepChase_BigFish->model].pos.z <= obj->trans.z) {
                Hu3DModelAttrChange(obj->model[0], 4, 4);
                cheepCheepChase_SwallowedFlag = 0;
                cheepCheepChase_ProcListClear(work->timer + 4);
                cheepCheepChase_Work->eatenNum++;
            }
            break;
    }
}

// Swim the fish after the players and catch those it reaches.
void cheepCheepChase_BigFishMove(CheepProc *work) {
    omObjData *obj = D_800EC598_minigame[0];
    CheepPlayer *anim = cheepCheepChase_Players;
    HmfModel *model = &HmfModelData[work->model];
    f32 speed = 0.0f;
    f32 scale = 1.4f;
    f32 amp[2] = { 0.4f, 0.1f };
    s16 count = 0;
    s16 i;

    if ((u16)omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->step = 1;
            break;
        case 1:
            for (i = 0; i < 4; i++, obj++, anim++) {
                switch (anim->mode) {
                    case 4:
                    case 6:
                        break;
                    default:
                        if (model->pos.z - obj->trans.z <= 300.0f) {
                            omVibrate(i, 20, 0, 20);
                            cheepCheepChase_Work->caughtNum++;
                            anim->mode = 4;
                            cheepCheepChase_MotionRequest((CheepMotionView *)anim, 0x2A, 1);
                            cheepCheepChase_ProcAdd(i + 4, 0, -1, 0, 0, cheepCheepChase_PlayerEaten, 0, 0);
                            Hu3DModelAttrChange(obj->model[9], 4, 4);
                        }
                        speed += anim->strokeBoost + 6.0f;
                        count++;
                        break;
                }
            }
            if (count > 1) {
                speed = speed / count * 0.7f;
            } else if (count != 0) {
                speed = (f32)(((rand8() << 8) | rand8()) % 26) * 0.1 + 6.0;
            }
            model->pos.x = 0.0f;
            model->pos.y = 40.0f;
            if (work->unk14 != 0) {
                model->pos.z -= speed;
                if (model->pos.z > Center.z + 300.0) {
                    model->pos.z = Center.z + 300.0;
                }
            } else {
                model->pos.z -= 10.0f;
                if (model->pos.z < Center.z + 300.0) {
                    work->unk14 = 1;
                }
            }
            if (cheepCheepChase_Work->goalZ != 0.0f) {
                if (model->pos.z < cheepCheepChase_Work->goalZ - 100.0f) {
                    model->pos.z = cheepCheepChase_Work->goalZ - 100.0f;
                }
            }
            if (cheepCheepChase_BigFish->gulp != 0) {
                scale += sindf(cheepCheepChase_BigFish->gulpAngle) * amp[work->counters[1]];
                cheepCheepChase_BigFish->gulpAngle += 15.0f;
                if (cheepCheepChase_BigFish->gulpAngle >= 180.0f) {
                    cheepCheepChase_BigFish->gulpAngle = 0.0f;
                    scale = 1.4f;
                    if (++work->counters[1] >= 2) {
                        cheepCheepChase_BigFish->gulp = 0;
                        work->counters[1] = 0;
                    }
                }
                Hu3DModelScaleSet(cheepCheepChase_BigFish->model, scale, scale, scale);
            }
            break;
    }
}

// Blend one model's shape toward another's.
void cheepCheepChase_ModelMorph(s16 dst, s16 src, f32 rate, s32 start, s32 end, s32 flags) {
    HmfData *dstHmf = HmfModelData[dst].hmf;
    HmfData *srcHmf = HmfModelData[src].hmf;

    if (start == -1 || end == -1) {
        return;
    }
    Hu3DObjVtxBlend(dstHmf, srcHmf, rate, start, end, flags);
}

extern u8 D_800D6A90_main;

// Keep blending the fish between its two shapes.
void cheepCheepChase_BigFishMorphUpdate(CheepProc *work) {
    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->params[0] = 0.0f;
            work->step = 1;
            break;
        case 1:
            switch (work->counters[0]) {
                case 0:
                    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
                        work->params[0] += 0.1f;
                    }
                    if (work->params[0] >= 1.0f) {
                        work->counters[0] = 1;
                    }
                    break;
                case 1:
                    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
                        work->params[0] -= 0.1f;
                    }
                    if (work->params[0] <= 0.0f) {
                        work->counters[0] = 0;
                    }
                    break;
            }
            break;
        case 2:
            break;
    }
    cheepCheepChase_ModelMorph(work->timer, work->morphModel, work->params[0], 0, 0, 0);
}

// Loop the fish's motion.
void cheepCheepChase_BigFishMotionLoop(CheepProc *work) {
    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        switch (work->step) {
            case 0:
                work->params[0] = D_800CCF58_main[HmfModelData[work->model].unk02].unk02;
                work->step = 1;
                break;
            case 1:
                if (HmfModelData[work->model].unk40 >= work->params[0]) {
                    HmfModelData[work->model].unk40 = 0.0f;
                }
                break;
            case 2: // done; the empty case is needed to match
                break;
        }
    }
}

// Splash water around the fish.
void cheepCheepChase_BigFishSplash(CheepProc *work) {
    HmfModel *model = &HmfModelData[work->model];
    f32 dx;
    f32 dz;
    f32 frame;
    s16 start;
    s16 i;
    s16 j;

    if ((u16)omPauseChk() + D_800D6A90_main == 0) {
        switch (work->step) {
            case 0:
                work->counters[0] = 0;
                work->step = 1;
                break;
            case 1:
                start = 22;
                if (work->counters[0]++ > 5) {
                    work->counters[0] = 0;
                    for (i = 0; i < 2; i++) {
                        for (j = start; j < start + 8; j++) {
                            dx = (((rand8() << 8) | rand8()) % 5 + 4) * 0.1;
                            dz = (((rand8() << 8) | rand8()) % 7 - 5) * 0.1f;
                            frame = ((rand8() << 8) | rand8()) % 6;
                            if ((s16)cheepCheepChase_AnimModelStart(j, dx * 100.0f + model->pos.x, -10.0f, model->pos.z + 100.0f + dz, 0.0f, 90.0f, 0.0f, 1.0f, frame)) {
                                break;
                            }
                        }
                        for (j = start; j < start + 8; j++) {
                            dx = (((rand8() << 8) | rand8()) % 5 - 2) * 0.1f;
                            dz = (((rand8() << 8) | rand8()) % 16 + 15) * 0.1;
                            frame = ((rand8() << 8) | rand8()) % 6;
                            if ((s16)cheepCheepChase_AnimModelStart(j, dx * 100.0f + model->pos.x, 20.0f, dz * 100.0f + model->pos.z, 0.0f, 90.0f, 0.0f, 1.0f, frame)) {
                                break;
                            }
                        }
                    }
                }
                break;
        }
    }
}

void cheepCheepChase_ObstaclesSwallowed(CheepProc *);

// Sweep up a row of obstacles when the fish reaches it.
void cheepCheepChase_BigFishRowCheck(CheepProc *work) {
    HmfModel *self = &HmfModelData[work->model];
    CheepObstacle *slot;
    s16 i;

    if ((u16)omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    if (work->step != 1) {
        return;
    }
    for (i = 0; i < 2; i++) {
        slot = &cheepCheepChase_Work->obstacles[i * 4];
        if (slot->swept) {
            continue;
        }
        if (self->pos.z - (HmfModelData[slot->model].pos.z - slot->sway) <= 200.0f) {
            cheepCheepChase_ProcAdd(3, 2, work->model, 0, i * 4, cheepCheepChase_ObstaclesSwallowed, 0, 0);
            slot->swept = 1;
            slot++;
            slot->swept = 1;
            slot++;
            slot->swept = 1;
            slot++;
            slot->swept = 1;
        }
    }
}

// Pull a row of obstacles into the fish's mouth.
void cheepCheepChase_ObstaclesSwallowed(CheepProc *work) {
    CheepObstacle *slot = &cheepCheepChase_Work->obstacles[work->arg];
    HmfModel *model;
    s32 active = 0;
    s16 i;

    if ((u16)omPauseChk() + D_800D6A90_main != 0) {
        return;
    }
    switch (work->step) {
        case 0:
            work->counters[0] = 0;
            work->counters[1] = 0;
            work->counters[2] = 0;
            work->counters[3] = 0;
            work->flags[0] = 0;
            work->flags[1] = 0;
            work->flags[2] = 0;
            work->flags[3] = 0;
            work->unk14 = 0;
            work->params[0] = 180.0f;
            work->params[1] = 60.0f;
            work->params[2] = -60.0f;
            work->params[3] = -180.0f;
            work->step = 1;
            break;
        case 1:
            for (i = 0; i < 4; i++, slot++) {
                model = &HmfModelData[slot->model];
                if (!(model->unk18 & 4)) {
                    active = 1;
                    if (i + work->arg == 0) {
                        if (work->flags[i] == 0) {
                            if (cheepCheepChase_CalcLerp(&cheepCheepChase_Work->obstacleObj->trans.x, (u8 *)&work->counters[i], work->params[i], 0.0f, 10.0f)) {
                                work->flags[i] = 1;
                            }
                        }
                        if (work->counters[i] < 7) {
                            cheepCheepChase_Work->obstacleObj->trans.z += 10.0;
                        } else {
                            cheepCheepChase_Work->obstacleObj->trans.z += 50.0;
                        }
                    } else {
                        if (work->flags[i] == 0) {
                            if (cheepCheepChase_CalcLerp(&model->pos.x, (u8 *)&work->counters[i], work->params[i], 0.0f, 10.0f)) {
                                work->flags[i] = 1;
                            }
                        }
                        if (work->counters[i] < 7) {
                            model->pos.z += 10.0;
                        } else {
                            model->pos.z += 50.0;
                        }
                    }
                    if (work->unk14 == 0) {
                        if (HmfModelData[cheepCheepChase_BigFish->model].pos.z - 40.0 <= model->pos.z) {
                            work->unk14 = 1;
                            cheepCheepChase_BigFish->gulp = 1;
                            HuAudFXPlay(0x432);
                        }
                    } else if (HmfModelData[cheepCheepChase_BigFish->model].pos.z <= model->pos.z) {
                        Hu3DModelAttrChange(slot->model, 4, 4);
                        slot->hit = 1;
                        slot->swept = 1;
                    }
                }
            }
            if (!(s8)active) {
                cheepCheepChase_ProcKill(3, work);
            }
            break;
    }
}

typedef struct CheepByteTbl {
    s8 v[8];
} CheepByteTbl;
extern const CheepByteTbl cheepCheepChase_ProcListSizeTbl;
void cheepCheepChase_ProcListInit(CheepProcList *group, s16 maxFuncs);

// Allocate the animated model table and the eight function lists.
void cheepCheepChase_ProcInit(void) {
    CheepByteTbl sizes = cheepCheepChase_ProcListSizeTbl;
    CheepChaseSlot10 *slots;
    s16 i;

    slots = HuMemAllocTag(0x3C0, 0x7918);
    cheepCheepChase_AnimModels = slots;
    memset(slots, 0, 0x3C0);
    cheepCheepChase_ProcLists = HuMemAllocTag(0x80, 0x7918);
    for (i = 0; i < 8; i++) {
        cheepCheepChase_ProcListInit(&cheepCheepChase_ProcLists[i], sizes.v[i]);
    }
}

// Allocate one function list.
void cheepCheepChase_ProcListInit(CheepProcList *group, s16 maxFuncs) {
    s16 i;

    group->nodes = HuMemAllocTag(maxFuncs * sizeof(CheepProc), 31000);
    memset(group->nodes, 0, maxFuncs * sizeof(CheepProc));
    memset(group->heads, -1, sizeof(group->heads));
    for (i = 0; i < maxFuncs; i++) {
        group->nodes[i].next = -1;
    }
    group->unk05 = FALSE;
    group->count = maxFuncs;
}

// Add a function to a list.
s16 cheepCheepChase_ProcAdd(s8 index, s8 bucket, s16 model, s8 unk01, s32 unk04, void (*func)(CheepProc *), u8 keep, u8 call) {
    CheepProcList *list = (CheepProcList *)cheepCheepChase_ProcLists + index;
    CheepProc *node;
    s16 count;
    s16 i;

    node = list->nodes;
    i = 0;
    count = list->count;
    for (; i < count; i++, node++) {
        if (node->used == 0) {
            node->used = 1;
            if (bucket >= 10) {
                bucket = 9;
            }
            node->priority = bucket;
            node->model = model;
            node->step = unk01;
            node->arg = unk04;
            node->func = func;
            break;
        }
    }
    if (call) {
        node->func(node);
    }
    if (keep) {
        cheepCheepChase_ProcListSort(list);
        list->unk05 = 0;
    } else {
        list->unk05 = 1;
    }
    return i;
}

// Remove a function from its list.
void cheepCheepChase_ProcKill(s8 index, CheepProc *work) {
    u8 saved = work->next;

    memset(work, 0, sizeof(CheepProc));
    work->next = saved;
    cheepCheepChase_ProcLists[index].active = 1;
}

// Remove every function from a list.
void cheepCheepChase_ProcListClear(s8 groupId) {
    CheepProcList *group = (CheepProcList *)&cheepCheepChase_ProcLists[groupId];
    s8 i = 0;

    memset(group->nodes, 0, group->count * sizeof(CheepProc));
    memset(group->heads, -1, sizeof(group->heads));
    for (i = 0; i < group->count; i++) {
        group->nodes[i].next = -1;
    }
}

// Call a list's functions in priority order.
void cheepCheepChase_ProcListRun(s8 groupId) {
    CheepProcList *group = (CheepProcList *)&cheepCheepChase_ProcLists[groupId];
    CheepProc *ctx = group->nodes;
    s8 i;

    if (group->unk05) {
        cheepCheepChase_ProcListSort(group);
    }
    for (i = 0; i < 10; i++) {
        s8 funcId = group->heads[i];

        while (funcId != -1) {
            group->nodes[funcId].func(&ctx[funcId]);
            funcId = group->nodes[funcId].next;
        }
    }
}

// Rebuild a list's priority chains.
void cheepCheepChase_ProcListSort(CheepProcList *list) {
    CheepProc *node = list->nodes;
    s8 i;

    for (i = 0; i < 10; i++) {
        list->heads[i] = -1;
    }
    for (i = 0; i < list->count; i++, node++) {
        if (node->used != 0) {
            s32 bucket = node->priority;

            node->next = list->heads[bucket];
            list->heads[bucket] = i;
        }
    }
    list->unk05 = 0;
}

// Returns 0.
s32 cheepCheepChase_ReturnZero(void) {
    s32 sp0[6];

    return 0;
}

// Show a sprite at a screen position.
void cheepCheepChase_SpriteShow(s16 id, s32 posX, s32 posY) {
    CheepCheepChaseSprite *entry = &cheepCheepChase_Sprites[id];

    if (entry->active != 0) {
        HuSprImageSet(entry->sprite, 0, 0);
        HuSprAttrReset(entry->sprite, 0, 0x8000);
        HuSprPosSet(entry->sprite, 0, posX, posY);
        entry->active = 2;
    }
}

// Hide a sprite.
void cheepCheepChase_SpriteHide(s16 id) {
    CheepCheepChaseSprite *entry = &cheepCheepChase_Sprites[id];

    if (entry->active != 0) {
        HuSprAttrSet(entry->sprite, 0, 0x8000);
        entry->active = 1;
    }
}

// Does nothing.
void cheepCheepChase_Nothing(void) {
    s32 sp0[4];
}

// Load a model into a free animated model slot, hidden.
s32 cheepCheepChase_AnimModelCreate(s32 dir, s32 file, f32 freq, s32 attr) {
    AnimModelData *animModel;
    HmfModel *hmfModel;
    s16 i;

    animModel = cheepCheepChase_AnimModels;
    for (i = 0; i < ANIMMDL_MAX; i++, animModel++) {
        if (!animModel->set) {
            animModel->modelId = ModelRead3((dir << 16) | file, attr);
            Hu3DModelAttrChange(animModel->modelId, 4, 4);
            hmfModel = &HmfModelData[animModel->modelId];
            hmfModel->unk40 = 0.0f;
            hmfModel->unk44 = 0.0f;
            if (hmfModel->hmf->unk98 != NULL) {
                hmfModel->hmf->unk98->unk08 = 0;
            }
            animModel->freq = freq;
            animModel->state = ANIMMDL_STATE_INVISIBLE;
            animModel->set = TRUE;
            break;
        }
    }
    return i;
}

// Show an animated model at a position, now or after a delay.
s32 cheepCheepChase_AnimModelStart(s16 animModelId, f32 posX, f32 posY, f32 posZ, f32 rotX, f32 rotY, f32 rotZ, f32 scale, f32 animStart) {
    AnimModelData *animModel;
    HmfModel *hmfModel;

    if (animModelId >= ANIMMDL_MAX) {
        return FALSE;
    }
    if (!cheepCheepChase_AnimModels[animModelId].set) {
        return FALSE;
    }
    animModel = &cheepCheepChase_AnimModels[animModelId];
    hmfModel = &HmfModelData[animModel->modelId];
    if ((hmfModel->unk18 & 4) && animModel->state == ANIMMDL_STATE_INVISIBLE) {
        Hu3DModelPosSet(animModel->modelId, posX, posY, posZ);
        Hu3DModelRotSet(animModel->modelId, rotX, rotY, rotZ);
        Hu3DModelScaleSet(animModel->modelId, scale, scale, scale);
        if (animStart == 0.0f) {
            Hu3DModelAttrChange(animModel->modelId, 4, 0);
            animModel->state = ANIMMDL_STATE_ANIM;
            animModel->animStart = 0.0f;
            animModel->animTimer = 0.0f;
            hmfModel->unk44 = animModel->freq;
        } else {
            animModel->state = ANIMMDL_STATE_WAIT;
            animModel->animStart = animStart;
            animModel->animTimer = 0.0f;
        }
        return TRUE;
    }
    return FALSE;
}

typedef struct CheepFishAnim {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01[7];
    /* 0x08 */ s8 state;
    /* 0x09 */ char unk09;
    /* 0x0A */ s16 model;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 timer;
    /* 0x14 */ f32 delay;
} CheepFishAnim; // sizeof 0x18

// Start delayed animated models and hide finished ones.
void cheepCheepChase_AnimModelsUpdate(void) {
    CheepFishAnim *anim;
    HmfModel *model;
    HmfModelData_Unk64_Unk98_Struct *motion;
    f32 timer;
    s16 i;

    anim = (CheepFishAnim *)cheepCheepChase_AnimModels;
    for (i = 0; i < 40; i++, anim++) {
        if (anim->active == 0 || anim->state == -1) {
            continue;
        }
        model = &HmfModelData[anim->model];
        if (anim->state != 0) {
            if (D_800CCF58_main[model->unk02].unk02 <= model->unk40) {
                Hu3DModelAttrChange(anim->model, 4, 4);
                model->unk40 = 0.0f;
                model->unk44 = 0.0f;
                motion = model->hmf->unk98;
                if (motion != NULL) {
                    motion->unk08 = 0;
                }
                anim->state = -1;
            }
        } else {
            timer = anim->timer;
            anim->timer = timer + 1.0f;
            if (anim->delay <= timer) {
                Hu3DModelAttrChange(anim->model, 4, 0);
                anim->state = 1;
                model->unk44 = anim->speed;
            }
        }
    }
}

// Move a value from start to end over a number of frames; true when done.
u8 cheepCheepChase_CalcLerp(f32 *out, u8 *timer, f32 start, f32 end, f32 duration) {
    f32 t = *timer / duration;

    *out = start + (end - start) * t;
    if (++(*timer) > duration) {
        *timer = 0;
        *out = end;
        return TRUE;
    }
    return FALSE;
}

// Point on a quadratic curve.
f32 cheepCheepChase_CalcQuadraticBezier(f32 t, f32 p0, f32 p1, f32 p2) {
    f32 u = 1.0f - t;
    f32 ret;

    ret = u * u * p0;
    ret += 2.0f * u * t * p1;
    ret += u * u * p2; // Bug? Should be t * t * p2.
    return ret;
}

const CheepByteTbl cheepCheepChase_ProcListSizeTbl = { { 4, 5, 4, 6, 12, 12, 12, 12 } };
const CheepByteTbl cheepCheepChase_UnusedSizeTbl = { { 0, 0, 0, 0, 0, 0, 0, 0 } };
