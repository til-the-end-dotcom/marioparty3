#include "common.h"
#include "puddlePaddle.h"

typedef struct PuddlePaddleMotion {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s8 changeMotion;
    /* 0x09 */ char pad09[1];
    /* 0x0A */ u16 motionNo;
    /* 0x0C */ s16 startMotion;
    /* 0x0E */ s16 nextMotion;
    /* 0x10 */ char pad10[0x48];
    /* 0x58 */ s16 finalPose;
} PuddlePaddleMotion; // size >= 0x5A

void puddlePaddle_Setup(void);

void puddlePaddle_UpdateFuncGroup(s8 groupId);
void puddlePaddle_SyncWithModel(s32);

extern u8 D_800D2008_main;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

void puddlePaddle_ExitOverlay(void);

void puddlePaddle_WaitExitWipeOut(omObjData *obj);

typedef struct PuddlePaddleSprite {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 sprite;
    /* 0x02 */ u8 sprFile;
    /* 0x04 */ u16 frameCount;
    /* 0x06 */ s16 unk06;
} PuddlePaddleSprite; // sizeof 0x8

extern PuddlePaddleSprite *puddlePaddle_Sprites;

typedef struct PuddleSortNode {
    /* 0x00 */ u32 key;
    /* 0x04 */ s16 next;
    /* 0x06 */ s16 prev;
    /* 0x08 */ s16 index;
} PuddleSortNode; // sizeof 0xC

typedef struct PuddlePaddleBuf {
    /* 0x00 */ char unk_00[4];
    /* 0x04 */ void *buf;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk_0A[2];
    /* 0x0C */ PuddleSortNode *nodes;
    /* 0x10 */ u8 dirty;
    /* 0x11 */ char unk_11[3];
} PuddlePaddleBuf; // sizeof 0x14

extern PuddlePaddleBuf *puddlePaddle_FuncGroups;

typedef struct PuddlePaddleBill {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s32 flags;
    /* 0x08 */ s16 id;
    /* 0x0A */ u8 sprite;
    /* 0x0B */ char unk0B;
    /* 0x0C */ s16 model;
    /* 0x0E */ s16 frames;
    /* 0x10 */ s16 frame;
    /* 0x12 */ s16 timer;
    /* 0x14 */ s16 delay;
    /* 0x16 */ char unk16[2];
    /* 0x18 */ f32 *px;
    /* 0x1C */ f32 *py;
    /* 0x20 */ f32 *pz;
} PuddlePaddleBill;
extern PuddlePaddleBill *puddlePaddle_BillModels;

void puddlePaddle_UpdateCameraAngles(void);
void puddlePaddle_UpdateSprites(void);
void puddlePaddle_UpdateAnimModels(void);
void puddlePaddle_UpdateBillModels(void);

void puddlePaddle_MakeIdentityMtx(HuMtx4F);

typedef struct PuddlePaddleFuncRef {
    /* 0x00 */ char unk00[5];
    /* 0x05 */ s8 index;
} PuddlePaddleFuncRef;
void puddlePaddle_ResetFunc(s8 id, void *entry);

typedef struct PuddleExitWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 state;
} PuddleExitWork;

typedef struct PuddlePaddleAnimModel {
    /* 0x00 */ s8 active;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s32 flags;
    /* 0x08 */ s8 playState;
    /* 0x09 */ char unk09;
    /* 0x0A */ s16 id;
    /* 0x0C */ s16 model;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ f32 animSpeed;
    /* 0x14 */ f32 delayTimer;
    /* 0x18 */ f32 startDelay;
    /* 0x1C */ Vec rot;
} PuddlePaddleAnimModel; // sizeof 0x28

extern PuddlePaddleAnimModel *puddlePaddle_AnimModels;

typedef struct PuddleTrail {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 *buf;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ s16 unk28;
} PuddleTrail;

s16 puddlePaddle_BillModelVtxSet(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);
extern Gfx puddlePaddle_BillModelInitGfx[];

extern s16 D_800CDD6A_main;
extern u8 D_800D1FF0_main;
extern HmfModel *HmfModelData;
extern void *HuMemAllocTag(s32 size, s16 tag);

extern u8 D_800D1FF0_main;
extern void *HuMemAllocTag(s32 size, s16 tag);

// Overlay entry point.
void puddlePaddle_OvlEntry(void) {
    puddlePaddle_Setup();
}

extern s16 puddlePaddle_StartPreloadChars[];
extern s16 puddlePaddle_FinishPreloadChars[];
extern s16 puddlePaddle_DrawPreloadChars[];
extern s16 D_800EC1B8_minigame;
extern u16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
void puddlePaddle_CreateSystem(void);
void puddlePaddle_CreateWork(void);
void puddlePaddle_MainInit(omObjData *obj);
void puddlePaddle_CheckExitRequest(omObjData *obj);
void HmfSprInit(s32);

// Set up the object manager, lights and camera, load the message characters and add the main objects.
void puddlePaddle_Setup(void) {
    u8 camIndex;

    Hu3DAnimInit(50);
    HmfSprInit(0x30);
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
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 5000.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    puddlePaddle_CreateSystem();
    puddlePaddle_CreateWork();
    omAddObj(1000, 0, 0, -1, puddlePaddle_MainInit);
    omAddObj(2000, 0, 0, -1, puddlePaddle_CheckExitRequest);
    GMesPreload(puddlePaddle_StartPreloadChars, 1);
    GMesPreload(puddlePaddle_FinishPreloadChars, 1);
    GMesPreload(puddlePaddle_DrawPreloadChars, 1);
}

typedef struct PuddlePaddleWork {
    /* 0x00 */ s32 state;
    /* 0x04 */ f32 timer;
    /* 0x08 */ char unk08[0x30];
    /* 0x38 */ void *items;
    /* 0x3C */ s16 sparkle;
    /* 0x3E */ char unk3E[2];
    /* 0x40 */ s16 throwing;
    /* 0x42 */ char unk42[2];
} PuddlePaddleWork; // sizeof 0x44

extern PuddlePaddleWork *puddlePaddle_Work;
extern void *puddlePaddle_Players;
extern void *puddlePaddle_Teams;

// Allocate the game work, the items, the players and the teams.
void puddlePaddle_CreateWork(void) {
    puddlePaddle_Work = HuMemAllocTag(sizeof(PuddlePaddleWork), 0x7918);
    memset(puddlePaddle_Work, 0, sizeof(PuddlePaddleWork));
    puddlePaddle_Work->items = HuMemAllocTag(0x340, 0x7918);
    memset(puddlePaddle_Work->items, 0, 0x340);
    puddlePaddle_Players = HuMemAllocTag(0x170, 0x7918);
    memset(puddlePaddle_Players, 0, 0x170);
    puddlePaddle_Teams = HuMemAllocTag(0xC8, 0x7918);
    memset(puddlePaddle_Teams, 0, 0xC8);
}

// Fade out when D_800D530C_main is 1.
void puddlePaddle_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = puddlePaddle_WaitExitWipeOut;
    }
}

// Wait for the wipe to finish.
void puddlePaddle_WaitExitWipeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = (void *)puddlePaddle_ExitOverlay;
    }
}

// Blank the screen and leave the overlay.
void puddlePaddle_ExitOverlay(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Keep the camera angles within 0 to 360 and run the camera functions.
void puddlePaddle_UpdateCameraAngles(void) {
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
    puddlePaddle_UpdateFuncGroup(0);
}

typedef struct PuddlePaddleTeam {
    /* 0x00 */ Vec vel;
    /* 0x0C */ Vec drag;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 speed;
    /* 0x20 */ s8 count;
    /* 0x21 */ char unk21;
    /* 0x22 */ s16 player[2];
    /* 0x26 */ s16 tensSprite;
    /* 0x28 */ s16 onesSprite;
    /* 0x2A */ s16 score;
    /* 0x2C */ s16 leader;
    /* 0x2E */ char unk2E[0x22];
    /* 0x50 */ f32 baseX;
    /* 0x54 */ f32 baseZ;
    /* 0x58 */ char unk58[8];
    /* 0x60 */ s16 reactTimer;
    /* 0x62 */ s16 reactDelay;
} PuddlePaddleTeam; // sizeof 0x64

typedef struct PuddlePaddlePlayer {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 chr;
    /* 0x04 */ s32 flags;
    /* 0x08 */ char unk08[6];
    /* 0x0E */ s16 nextMotion;
    /* 0x10 */ s8 blink;
    /* 0x11 */ s8 stunTimer;
    /* 0x12 */ char unk12[0x36];
    /* 0x48 */ f32 seatAngle;
    /* 0x4C */ f32 power;
    /* 0x50 */ s16 team;
    /* 0x52 */ s16 cpuLapseOdds;
    /* 0x54 */ s16 cpuReactMax;
    /* 0x56 */ s16 coins;
    /* 0x58 */ s16 finalPose;
    /* 0x5A */ char unk5A[2];
} PuddlePaddlePlayer; // sizeof 0x5C

extern omObjData *D_800EC598_minigame[];
extern omObjData *D_800EC1C0_minigame[];
void puddlePaddle_UpdateSystem(omObjData *obj);
void puddlePaddle_StageInit(omObjData *obj);
void puddlePaddle_WaterInit(omObjData *obj);
void puddlePaddle_PlayerInit(omObjData *obj);
void puddlePaddle_RaftInit(omObjData *obj);
void puddlePaddle_SetCamera(void *group, void *entry);
void puddlePaddle_StartSequence();
void puddlePaddle_UpdateScoreDisplay(void);
void *puddlePaddle_InitFuncGroup(omObjData *object, s8 groupId, s16 maxModels, s16 maxFuncs);
s16 puddlePaddle_SetFunc(s8 groupId, s32 prio, s32 data, s32 func, s8 tag);

// Sort the players into their two teams, create the stage, players and rafts and start the fade in.
void puddlePaddle_MainInit(omObjData *obj) {
    PuddlePaddleTeam *team;
    s16 i;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    puddlePaddle_InitFuncGroup(NULL, 0, 0, 4);
    puddlePaddle_SetFunc(0, 0, 0, (s32)puddlePaddle_SetCamera, 0);
    obj->work[1] = 1;
    puddlePaddle_InitFuncGroup(obj, obj->work[1], 0, 4);
    D_800EC1C0_minigame[0] = omAddObj(10, 1, 2, -1, puddlePaddle_StageInit);
    D_800EC1C0_minigame[1] = omAddObj(10, 1, 0, -1, puddlePaddle_WaterInit);
    omSetStatBit(D_800EC1C0_minigame[1], 0xA0);
    for (i = 0; i < 4; i++) {
        ((PuddlePaddlePlayer *)puddlePaddle_Players)[i].team = GwPlayer[i].group;
        team = &((PuddlePaddleTeam *)puddlePaddle_Teams)[((PuddlePaddlePlayer *)puddlePaddle_Players)[i].team];
        // blink holds the player's seat on the raft (0 or 1) until it is used for blinking
        ((PuddlePaddlePlayer *)puddlePaddle_Players)[i].blink = team->count;
        team->player[team->count++] = i;
    }
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[i] = omAddObj(300, 11, 42, -1, puddlePaddle_PlayerInit);
    }
    omAddObj(500, 2, 0, -1, puddlePaddle_RaftInit);
    puddlePaddle_Work->state = 1;
    puddlePaddle_SetFunc(obj->work[1], 0xF, 0, (s32)puddlePaddle_StartSequence, 0);
    puddlePaddle_SetFunc(obj->work[1], 0x1F, 0, (s32)puddlePaddle_UpdateScoreDisplay, 0);
    WipeCreateIn(255, 20);
    obj->func = puddlePaddle_UpdateSystem;
}

// Every frame: run the game functions, sprites, models and billboards.
void puddlePaddle_UpdateSystem(omObjData *obj) {
    puddlePaddle_UpdateFuncGroup((s8)obj->work[1]);
    puddlePaddle_UpdateCameraAngles();
    puddlePaddle_UpdateSprites();
    puddlePaddle_UpdateAnimModels();
    puddlePaddle_UpdateBillModels();
}

typedef struct PuddlePaddleItem {
    /* 0x00 */ s16 type;
    /* 0x02 */ s16 model;
    /* 0x04 */ u8 state;
    /* 0x05 */ char unk05[3];
    /* 0x08 */ Vec vel;
    /* 0x14 */ f32 startVelY;
    /* 0x18 */ s16 timer;
    /* 0x1A */ s16 floatTime;
    /* 0x1C */ s16 age;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angle;
    /* 0x28 */ f32 spin;
    /* 0x2C */ char unk2C[8];
} PuddlePaddleItem; // sizeof 0x34

typedef struct PuddleModelList {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 *models;
} PuddleModelList;

typedef struct PuddleChrFiles {
    s32 file[8];
} PuddleChrFiles;

typedef struct PuddleDataFiles {
    s32 file[3];
} PuddleDataFiles;

typedef struct PuddlePaddleItemTable {
    s16 v[3];
} PuddlePaddleItemTable;

typedef struct PuddleSprModel24 {
    /* 0x00 */ u16 model;
    /* 0x02 */ char unk02[0x22];
} PuddleSprModel24;

extern PuddleChrFiles puddlePaddle_FaceSprFiles;
extern PuddleDataFiles puddlePaddle_ItemSprFiles;
extern PuddlePaddleItemTable puddlePaddle_ItemCounts;
extern PuddlePaddleItemTable puddlePaddle_ItemTypes;
extern PuddleSprModel24 *D_800CBB60_main;
u16 HmfSprModelLink(s16 arg0, u16 arg1);
s16 HuParticleBurstCreate(s32 arg0, s16 arg1);
s16 puddlePaddle_SetSprite(u16 prio, s32 dir, s32 file, u16 animFlag, s32 attr);
void puddlePaddle_SetSpriteDispOn(s16 id, s32 x, s32 y);
s16 puddlePaddle_SetAnimModel(s16 dir, s32 file, f32 animSpeed, s16 id, s32 flags, s32 modelAttr);
s16 puddlePaddle_SetBillModel(s32 dir, s32 file, s16 delay, s16 id, s32 flags);
void puddlePaddle_TurnThrower();
void puddlePaddle_ThrowWait();
void puddlePaddle_ThrowItems();
void puddlePaddle_UpdateItems();
void puddlePaddle_StageUpdate(s32 objPtr);

// Create the thrower, the items and the score display.
void puddlePaddle_StageInit(omObjData *obj) {
    PuddleChrFiles faceFiles = puddlePaddle_FaceSprFiles;
    PuddleDataFiles itemFiles = puddlePaddle_ItemSprFiles;
    PuddlePaddleItemTable counts = puddlePaddle_ItemCounts;
    PuddlePaddleItemTable types = puddlePaddle_ItemTypes;
    PuddleModelList *list;
    PuddlePaddleItem *unusedSlot;
    void *data;
    s16 sprModel;
    s16 model;
    s16 first;
    s16 i;
    s16 j;
    s16 id;

    obj->work[1] = 2;
    list = *(PuddleModelList **)puddlePaddle_InitFuncGroup(obj, obj->work[1], 6, 6);
    // 0xA0117 is the thrower, a Hammer Bro by its textures
    list->models[0] = ModelRead3(0xA0117, 0x2D9);
    list->models[1] = ModelRead3(0x320000, 0x2D9);
    list->models[2] = ModelRead3(9, 0x2D9);
    MotionRead(obj, 0, 0xA0118);
    MotionRead(obj, 1, 0xA0119);
    Hu3DMotionCopy(list->models[0], obj->motion[0]);
    Hu3DMotionAttrChange(list->models[0], 2, 2);
    Hu3DModelScaleSet(list->models[1], 0.8f, 0.8f, 0.8f);
    Hu3DModelScaleSet(list->models[0], 1.2f, 1.2f, 1.2f);
    Hu3DModelPosSet(list->models[0], 0.0f, 325.0f, 0.0f);
    Hu3DModelScaleSet(list->models[2], 1.2f, 1.2f, 1.2f);
    Hu3DModelPosSet(list->models[2], 0.0f, 320.0f, 0.0f);
    puddlePaddle_Work->sparkle = HuParticleBurstCreate(0x6A9, 4);

    sprModel = 0;
    first = 0;
    for (i = 0; i < 3; i++) {
        for (j = first; j < first + counts.v[i]; j++) {
            ((PuddlePaddleItem *)puddlePaddle_Work->items)[j].type = types.v[i];
            ((PuddlePaddleItem *)puddlePaddle_Work->items)[j].radius = 50.0f;
            if (j == first) {
                data = DataRead(itemFiles.file[i]);
                model = sprModel = HmfSprModelCreate(data, 0x9D, 0);
                DataClose(data);
            } else {
                model = HmfSprModelLink(sprModel, 0);
            }
            ((PuddlePaddleItem *)puddlePaddle_Work->items)[j].model = D_800CBB60_main[model].model;
            Hu3DModelScaleSet(D_800CBB60_main[model].model, 3.0f, 3.0f, 1.0f);
        }
        first += counts.v[i];
    }
    for (i = 0; i < 14; i++) {
        puddlePaddle_SetAnimModel(50, 3, 1.0f, 0, 0, 0x499);
    }
    for (i = 0; i < 2; i++) {
        puddlePaddle_SetAnimModel(0, 8, 1.0f, 1, 0, 0x499);
    }
    for (i = 0; i < 16; i++) {
        id = puddlePaddle_SetBillModel(50, 22, 0, 0, 11);
        Hu3DModelScaleSet(puddlePaddle_BillModels[id].model, 1.5f, 1.5f, 1.5f);
    }
    id = puddlePaddle_SetSprite(0xFFF, 50, 21, 0, 0x1000);
    HuSprAlphaSet(puddlePaddle_Sprites[id].sprite, 0, 200);
    puddlePaddle_SetSpriteDispOn(id, 76, 32);
    id = puddlePaddle_SetSprite(0xFFF, 50, 21, 0, 0x1000);
    HuSprAlphaSet(puddlePaddle_Sprites[id].sprite, 0, 200);
    puddlePaddle_SetSpriteDispOn(id, 236, 32);
    puddlePaddle_SetSpriteDispOn(puddlePaddle_SetSprite(0xFF, 33, 26, 0, 0), 76, 32);
    puddlePaddle_SetSpriteDispOn(puddlePaddle_SetSprite(0xFF, 33, 26, 0, 0), 236, 32);
    puddlePaddle_SetSpriteDispOn(puddlePaddle_SetSprite(0xFF, 33, 27, 0, 0), 92, 32);
    puddlePaddle_SetSpriteDispOn(puddlePaddle_SetSprite(0xFF, 33, 27, 0, 0), 252, 32);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            puddlePaddle_SetSpriteDispOn(
                puddlePaddle_SetSprite(0xEF, 33, faceFiles.file[GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].chr], 0, 0),
                (s16)(i * 160 + 40 + j * 18), 32);
        }
    }
    for (i = 0; i < 2; i++) {
        ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].tensSprite = model = puddlePaddle_SetSprite(0xEF, 0, 49, 0, 0);
        puddlePaddle_SetSpriteDispOn(model, (s16)(i * 160 + 104), 32);
        ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].onesSprite = model = puddlePaddle_SetSprite(0xEF, 0, 49, 0, 0);
        puddlePaddle_SetSpriteDispOn(model, (s16)(i * 160 + 116), 32);
    }
    puddlePaddle_SetFunc(obj->work[1], 0xF, 0, (s32)puddlePaddle_TurnThrower, 0);
    puddlePaddle_SetFunc(obj->work[1], 0xFF, 0, (s32)puddlePaddle_ThrowWait, 0);
    puddlePaddle_SetFunc(obj->work[1], 0x1FF, 0, (s32)puddlePaddle_ThrowItems, 0);
    puddlePaddle_SetFunc(obj->work[1], 0xFFF, 0, (s32)puddlePaddle_UpdateItems, 0);
    obj->model[0] = list->models[0];
    puddlePaddle_SyncWithModel((s32)obj);
    obj->func = (omObjFunc)puddlePaddle_StageUpdate;
}

// Run the thrower's functions.
void puddlePaddle_StageUpdate(s32 objPtr) {
    puddlePaddle_UpdateFuncGroup(2);
    puddlePaddle_SyncWithModel(objPtr);
}

void puddlePaddle_WaterUpdate(omObjData *obj);

// Create the water.
void puddlePaddle_WaterInit(omObjData *obj) {
    obj->model[0] = ModelRead3(0x320001, 0x20099);
    Hu3DModelPosSet(obj->model[0], 0.0f, 200.0f, 0.0f);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    puddlePaddle_SyncWithModel((s32)obj);
    obj->func = puddlePaddle_WaterUpdate;
}

extern f32 puddlePaddle_WaterSwayAngle;
extern f32 puddlePaddle_WaterScroll;
extern f32 puddlePaddle_WaterPhase;
extern u8 D_800D6A90_main;
void Hu3DModelTexScrollSet(s16 model, f32 x, f32 y, s32 w, s32 h);

// Scroll and sway the water texture unless the game is paused.
void puddlePaddle_WaterUpdate(omObjData *obj) {
    Hu3DModelTexScrollSet(obj->model[0], sindf(puddlePaddle_WaterSwayAngle) * 15.0f, -puddlePaddle_WaterScroll, 0x40, 0x40);
    if (omPauseChk() + D_800D6A90_main == 0) {
        puddlePaddle_WaterSwayAngle += 0.5f;
        if (puddlePaddle_WaterSwayAngle >= 360.0f) {
            puddlePaddle_WaterSwayAngle -= 360.0f;
        }
        puddlePaddle_WaterScroll += 0.2f;
        if (puddlePaddle_WaterScroll >= 64.0f) {
            puddlePaddle_WaterScroll -= 64.0f;
        }
        puddlePaddle_WaterPhase += 2.4f;
        if (puddlePaddle_WaterPhase >= 360.0f) {
            puddlePaddle_WaterPhase -= 360.0f;
        }
    }
    puddlePaddle_SyncWithModel((s32)obj);
}

// Draw one model in place of the named part of another.
void puddlePaddle_AttachHandModel(s16 src, s16 dst, u16 id) {
    HmfData *hmf = HmfModelData[dst].hmf;
    HmfData *srcHmf = HmfModelData[src].hmf;
    HmfData_Unk68_Entry *entry68;
    HmfData_Unk80_Entry *entry;
    s16 none = 0;
    s16 i;
    s16 j;

    if (hmf->unk80 == (HmfData_Unk80_Entry *)-1) {
        for (i = 0; i < hmf->unk64; i++) {
            entry68 = &hmf->unk68[i];
            if (entry68->unk00 == id) {
                entry68->unk48 = srcHmf;
                entry68->unk00 = none;
            }
        }
    } else {
        for (i = 0; i < hmf->unk16; i++) {
            entry = &hmf->unk80[i];
            for (j = 0; j < entry->unk00; j++) {
                if (entry->unk50[j] == id) {
                    entry->unk54 = srcHmf;
                    entry->unk50[j] = none;
                    break;
                }
            }
        }
    }
}

typedef struct PuddleVec2 {
    Vec v[2];
} PuddleVec2;

extern PuddleVec2 puddlePaddle_RaftStartPos;

typedef struct PuddleFileList {
    s32 file[8];
} PuddleFileList;

typedef struct PuddleNameTable {
    char name[8][2][32];
} PuddleNameTable;

typedef struct PuddleMgSetup {
    /* 0x00 */ char unk00[0x57];
    /* 0x57 */ s8 player;
} PuddleMgSetup;

extern PuddleFileList puddlePaddle_HandModelFiles1;
extern PuddleFileList puddlePaddle_HandModelFiles2;
extern PuddleNameTable puddlePaddle_HandNodeNames;
extern u16 puddlePaddle_HandNodeNo;
extern u16 D_800EC280_minigame;
extern s32 D_800A178C_main[][6];
s16 Hu3DObjIndexGet(HmfData *, char *);
void puddlePaddle_AttachHandModel(s16 src, s16 dst, u16 id);
void puddlePaddle_SetPlayerMotion(PuddlePaddleMotion *player, s16 motion, u8 change);
void puddlePaddle_PlayerPaddle();
void puddlePaddle_UpdatePlayerMotion();
void puddlePaddle_PlayerUpdate(omObjData *obj);

// Create a player's model and hand models and place the player on the team's raft.
void puddlePaddle_PlayerInit(omObjData *obj) {
    PuddleFileList oarHandFiles = puddlePaddle_HandModelFiles1;
    PuddleFileList oarHandFiles2 = puddlePaddle_HandModelFiles2;
    s32 modelAttr = 0x2B9;
    PuddleNameTable handNodes = puddlePaddle_HandNodeNames;
    f32 seatAngles[2] = { 0.0f, 180.0f };
    PuddleVec2 raftPos = puddlePaddle_RaftStartPos;
    f32 x;
    PuddlePaddlePlayer *pl;
    s16 id;
    f32 angle;
    s32 model;
    s32 motion;

    obj->work[0] = D_800EC280_minigame;
    obj->work[1] = D_800EC280_minigame + 3;
    pl = &((PuddlePaddlePlayer *)puddlePaddle_Players)[obj->work[0]];
    pl->chr = GwPlayer[obj->work[0]].chr;
    model = D_800A178C_main[pl->chr][0];
    motion = D_800A178C_main[pl->chr][1];
    MgPlayerCreate(obj, model, motion, (u16)obj->work[0], modelAttr, modelAttr);
    // Hands holding an oar replace the character's own hands (their texture is named "owl",
    // probably the Japanese for oar).
    obj->model[9] = id = ModelRead3(oarHandFiles.file[pl->chr] | 0x320000, modelAttr);
    puddlePaddle_HandNodeNo = Hu3DObjIndexGet(HmfModelData[obj->model[0]].hmf, handNodes.name[pl->chr][0]);
    puddlePaddle_AttachHandModel(id, obj->model[0], puddlePaddle_HandNodeNo);
    obj->model[10] = id = ModelRead3(oarHandFiles2.file[pl->chr] | 0x320000, modelAttr);
    puddlePaddle_HandNodeNo = Hu3DObjIndexGet(HmfModelData[obj->model[0]].hmf, handNodes.name[pl->chr][1]);
    puddlePaddle_AttachHandModel(id, obj->model[0], puddlePaddle_HandNodeNo);
    obj->trans.z = 200.0f;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(pl->chr, 0x98), 0, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(pl->chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(pl->chr, 0x9E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(pl->chr, 0x37), 1, 999);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(pl->chr, 0x92), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x28, HuCharDataIdGet(pl->chr, 0x93), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(pl->chr, 0x94), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x29, HuCharDataIdGet(pl->chr, 0x95), 0, 0);
    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)pl, 0, 1);
    MgPlayerMotionSet(obj, 0);
    pl->nextMotion = -1;
    pl->seatAngle = seatAngles[pl->blink];
    angle = pl->seatAngle + ((PuddlePaddleTeam *)puddlePaddle_Teams)[pl->team].angle;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    x = raftPos.v[pl->team].x + sindf(angle) * 20.0f * 5.0f * 0.7f;
    Hu3DModelPosSet(obj->model[0], x,
                    raftPos.v[pl->team].y + 37.0f,
                    raftPos.v[pl->team].z + cosdf(angle) * 20.0f * 5.0f * 0.7f);
    pl->player = ((PuddleMgSetup *)obj->data)->player;
    pl->flags = 1;
    pl->coins = 0;
    pl->finalPose = 0;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    D_800EC280_minigame++;
    puddlePaddle_InitFuncGroup(obj, obj->work[1], 0, 4);
    puddlePaddle_SetFunc(obj->work[1], 0xF, (s32)pl, (s32)puddlePaddle_PlayerPaddle, 0);
    puddlePaddle_SetFunc(obj->work[1], 0xFFFF, (s32)pl, (s32)puddlePaddle_UpdatePlayerMotion, 0);
    obj->func = puddlePaddle_PlayerUpdate;
}

// Run the player's functions.
void puddlePaddle_PlayerUpdate(omObjData *obj) {
    puddlePaddle_UpdateFuncGroup((s8)obj->work[1]);
    MgPlayerMotionUpdate(obj);
    puddlePaddle_SyncWithModel((s32)obj);
}

void *puddlePaddle_InitFuncGroup(omObjData *object, s8 groupId, s16 maxModels, s16 maxFuncs);
s16 puddlePaddle_SetFunc(s8 groupId, s32 prio, s32 data, s32 func, s8 tag);
void puddlePaddle_MoveRafts();
void puddlePaddle_UpdateRiders();
void puddlePaddle_CollideRafts();
void puddlePaddle_UpdateStunBlink(void);
void puddlePaddle_RaftUpdate(omObjData *obj);

// Create the two rafts.
void puddlePaddle_RaftInit(omObjData *obj) {
    s32 modelAttr = 0x99;
    PuddleVec2 raftPos = puddlePaddle_RaftStartPos;
    PuddleModelList *list;
    s16 i;

    obj->work[1] = 7;
    list = *(PuddleModelList **)puddlePaddle_InitFuncGroup(obj, obj->work[1], 2, 6);
    for (i = 0; i < 2; i++) {
        list->models[i] = ModelRead3(0x320002, modelAttr);
        Hu3DModelPosSet(list->models[i], raftPos.v[i].x, raftPos.v[i].y, raftPos.v[i].z);
    }
    puddlePaddle_SetFunc(obj->work[1], 0xFF, 0, (s32)puddlePaddle_MoveRafts, 0);
    puddlePaddle_SetFunc(obj->work[1], 0xFFF, 0, (s32)puddlePaddle_UpdateRiders, 0);
    puddlePaddle_SetFunc(obj->work[1], 0x1FFF, 0, (s32)puddlePaddle_UpdateStunBlink, 0);
    puddlePaddle_SetFunc(obj->work[1], 0xFFFF, 0, (s32)puddlePaddle_CollideRafts, 0);
    obj->model[0] = list->models[0];
    puddlePaddle_SyncWithModel((s32)obj);
    obj->func = puddlePaddle_RaftUpdate;
}

// Run the raft functions.
void puddlePaddle_RaftUpdate(omObjData *obj) {
    puddlePaddle_UpdateFuncGroup((s8)obj->work[1]);
    puddlePaddle_SyncWithModel((s32)obj);
}

// Set the camera once.
void puddlePaddle_SetCamera(void *group, void *entry) {
    Center.x = 0.0f;
    Center.y = 280.0f;
    Center.z = 102.0f;
    CRot.x = 321.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2970.0f;
    puddlePaddle_ResetFunc(0, entry);
}

// Show both teams' coins, up to 99.
void puddlePaddle_UpdateScoreDisplay(void) {
    s16 i;
    s16 score;
    s16 ones;
    s16 tens;

    for (i = 0; i < 2; i++) {
        score = ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].score;
        if (score < 100) {
            ones = score % 10;
            tens = score * 0.1f;
            if (tens != 0) {
                puddlePaddle_SetSpriteDispOn(((PuddlePaddleTeam *)puddlePaddle_Teams)[i].tensSprite, (s16)(i * 160 + 104), 32);
            } else {
                puddlePaddle_SetSpriteDispOff(((PuddlePaddleTeam *)puddlePaddle_Teams)[i].tensSprite);
            }
            HuSprImageSet(puddlePaddle_Sprites[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].tensSprite].sprite, 0, tens);
            HuSprImageSet(puddlePaddle_Sprites[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].onesSprite].sprite, 0, ones);
        } else {
            HuSprImageSet(puddlePaddle_Sprites[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].tensSprite].sprite, 0, 9);
            HuSprImageSet(puddlePaddle_Sprites[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].onesSprite].sprite, 0, 9);
        }
    }
}

typedef struct PuddleObjRef {
    /* 0x00 */ omObjData *obj;
} PuddleObjRef;

s16 puddlePaddle_SetFunc(s8 groupId, s32 prio, s32 data, s32 func, s8 tag);

typedef struct PuddleStartWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 started;
} PuddleStartWork;
void puddlePaddle_ShowResult();

// Count down 30 seconds, then finish the game.
void puddlePaddle_UpdateTimer(PuddleObjRef *ref, PuddleStartWork *work) {
    if (work->started == 0) {
        puddlePaddle_Work->timer = 900.0f;
        GMesCreate(0x1A, 30.0, 160, 28);
        work->started = 1;
    }
    puddlePaddle_Work->timer -= 1.0f;
    GMesTimerValueSet((puddlePaddle_Work->timer + 29.0f) * (1.0f / 30.0f));
    if (puddlePaddle_Work->timer < 0.0f) {
        puddlePaddle_Work->state = 4;
        HuAudSeqFadeOut(120);
        GMesCreate(0x10);
        GMesTimerEnd();
        puddlePaddle_SetFunc((s8)ref->obj->work[1], 0, 0, (s32)puddlePaddle_ShowResult, 0);
        puddlePaddle_ResetFunc((s8)ref->obj->work[1], work);
    }
}

typedef struct PuddleTimerWork {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ u16 timer;
} PuddleTimerWork;

extern s16 puddlePaddle_GoShown;
extern s16 puddlePaddle_MusicStarted;
void puddlePaddle_UpdateTimer();
void puddlePaddle_SetCpuControl(void);
s16 puddlePaddle_SetFunc(s8 groupId, s32 prio, s32 data, s32 func, s8 tag);

// Show the start message, then start the game and the computer players.
void puddlePaddle_StartSequence(PuddleObjRef *ref, PuddleTimerWork *work) {
    s32 stat;

    switch ((s16)++work->timer) {
        case 5:
            HuAudFXPlay(0x374);
            break;
        case 30:
            GMesCreate(5);
            HuAudFXPlay(0xE);
            break;
        case 50:
            puddlePaddle_GoShown = 1;
            break;
        default:
            if (puddlePaddle_GoShown == 1) {
                stat = GMesStatGet();
                if (stat == 2) {
                    puddlePaddle_SetCpuControl();
                    puddlePaddle_SetFunc((s8)ref->obj->work[1], 0xF, 0, (s32)puddlePaddle_UpdateTimer, 0);
                    puddlePaddle_Work->state = stat;
                    puddlePaddle_ResetFunc((s8)ref->obj->work[1], work);
                }
            }
            break;
    }
    if (puddlePaddle_MusicStarted == 0 && GMesStatGet() != 0) {
        HuAudSeqPlay(0x30);
        puddlePaddle_MusicStarted = 1;
    }
}

extern s16 puddlePaddle_FinishShown;
void puddlePaddle_ExitOnWipeOut(omObjData *obj, PuddleExitWork *work);
void puddlePaddle_SetPlayerMotion(PuddlePaddleMotion *player, s16 motion, u8 change);

// Winning poses for the players who got coins, and the music to match.
void puddlePaddle_ShowResult(PuddleObjRef *ref, PuddleTimerWork *work) {
    s16 won[2];
    s16 i;
    s16 j;

    if (GMesStatGet() == 0) {
        puddlePaddle_FinishShown = 1;
    }
    if (puddlePaddle_FinishShown == 0) {
        return;
    }
    switch ((s16)++work->timer) {
        case 15:
            won[1] = 0;
            won[0] = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].coins != 0) {
                        puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)&((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]], 0xD, 1);
                        HuAudFXPlayPlayerChecked(GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].chr + 0x290, ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]);
                        ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].finalPose = -1;
                        ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].nextMotion = -1;
                        won[i] = 1;
                    }
                }
            }
            if (won[0] && won[1]) {
                HuAudSeqPlay(0x66);
            } else if (won[0] || won[1]) {
                HuAudSeqPlay(0x65);
            } else {
                HuAudSeqPlay(0x6C);
            }
            break;
        case 140:
            puddlePaddle_SetFunc((s8)ref->obj->work[1], 0, 0, (s32)puddlePaddle_ExitOnWipeOut, 0);
            puddlePaddle_ResetFunc((s8)ref->obj->work[1], work);
            break;
    }
}

// Wipe out and leave the minigame.
void puddlePaddle_ExitOnWipeOut(omObjData *obj, PuddleExitWork *work) {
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

typedef struct PuddleObjModelRef {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 *model;
} PuddleObjModelRef;

typedef struct PuddleTurnWork {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ s8 turning;
    /* 0x0D */ char unk0D[0xF];
    /* 0x1C */ s16 done;
    /* 0x1E */ char unk1E[0xE];
    /* 0x2C */ f32 target;
} PuddleTurnWork;

void puddlePaddle_AlignAngles(f32 *a, f32 *b);

// Turn the thrower to random headings, and back to the front when the game is over.
void puddlePaddle_TurnThrower(PuddleObjModelRef *ref, PuddleTurnWork *work) {
    HmfModel *model = &HmfModelData[ref->model[0]];
    f32 cur;
    f32 target;

    if (puddlePaddle_Work->state & 1) {
        return;
    }
    if (puddlePaddle_Work->throwing != 0) {
        return;
    }
    if (puddlePaddle_Work->state & 4) {
        if (work->done != 0) {
            return;
        }
        cur = model->rot.y;
        target = 0.0f;
        puddlePaddle_AlignAngles(&cur, &target);
        if (model->rot.y >= 360.0f) {
            model->rot.y -= 360.0f;
        } else if (model->rot.y < 0.0f) {
            model->rot.y += 360.0f;
        }
        if ((model->rot.y > 0.0f) ? (model->rot.y <= 2.0f) : (-model->rot.y <= 2.0f)) {
            work->done = 1;
        }
        if (cur - target > 0.0f) {
            model->rot.y -= 2.0f;
        } else if (cur - target < 0.0f) {
            model->rot.y += 2.0f;
        }
    } else {
        if (work->turning == 0) {
            work->turning = 1;
            work->target = rand16() % 361;
        }
        cur = model->rot.y;
        target = work->target;
        puddlePaddle_AlignAngles(&cur, &target);
        if ((model->rot.y - work->target > 0.0f) ? (model->rot.y - work->target < 5.0f) : (-(model->rot.y - work->target) < 5.0f)) {
            work->turning = 0;
        }
        if (cur - target > 0.0f) {
            model->rot.y -= 1.0f;
        } else if (cur - target < 0.0f) {
            model->rot.y += 1.0f;
        }
    }
}

typedef struct PuddleIdleWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 init;
    /* 0x05 */ char unk05[0x17];
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 wait;
} PuddleIdleWork;

// Start the throwing motion after a random wait.
void puddlePaddle_ThrowWait(PuddleObjModelRef *ref, PuddleIdleWork *work) {
    omObjData *obj = ref->obj;
    f32 frame;

    if (!(puddlePaddle_Work->state & 2)) {
        work->timer = 0;
    }
    if (work->init == 0) {
        work->timer = 0;
        work->wait = 10;
        puddlePaddle_Work->throwing = 0;
        work->init = 1;
    }
    if (puddlePaddle_Work->throwing != 0) {
        return;
    }
    if (++work->timer > work->wait) {
        Hu3DMotionCopy(*ref->model, obj->motion[1]);
        Hu3DMotionSpeedSet(*ref->model, 2.0f);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        puddlePaddle_Work->throwing = 1;
        work->timer = 0;
        /* the target converts the random wait through a float */
        work->wait = (f32)(((rand8() << 8) | rand8()) % 61 + 40);
    }
    frame = HmfModelData[obj->model[0]].unk40;
    if (frame >= D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02) {
        Hu3DMotionCopy(*ref->model, obj->motion[0]);
        Hu3DMotionSpeedSet(*ref->model, 1.0f);
    }
}

extern s16 puddlePaddle_CoinsInARow;
void puddlePaddle_LaunchItem(s16 index, s16 type, f32 angle, f32 pitch, s16 model);
s16 puddlePaddle_FindFreeItem(s16 kind);

// When the throwing motion reaches the release frames, throw two to four items in different directions.
void puddlePaddle_ThrowItems(PuddleObjModelRef *ref) {
    omObjData *obj = ref->obj;
    f32 angles[6];
    s16 count;
    s16 i;
    s16 j;
    s16 kind;
    s16 type;
    s16 retry;
    f32 angle;
    f32 pitch;
    f32 frame;

    if (puddlePaddle_Work->throwing == 0) {
        return;
    }
    frame = HmfModelData[obj->model[0]].unk40;
    if ((frame >= 30.0f) & (frame <= 35.0f)) {
        puddlePaddle_Work->throwing = 0;
        count = rand16() % 3 + 2;
        for (i = 0; i < count; i++) {
            if (puddlePaddle_CoinsInARow < 11) {
                kind = rand16() % 101;
            } else {
                kind = 65;
            }
            pitch = rand16() % 41 + 30;
            do {
                if (i == 0) {
                    angle = angles[i] = HmfModelData[ref->model[0]].rot.y;
                } else {
                    angle = angles[i] = rand16() % 360;
                }
                retry = FALSE;
                for (j = 0; j < i; j++) {
                    if (i != j) {
                        if (((angles[i] - angles[j] > 0.0f) ? (angles[i] - angles[j]) : -(angles[i] - angles[j])) < 45.0f) {
                            retry = TRUE;
                        }
                    }
                }
            } while (retry);
            type = 0;
            if (kind < 61) {
                puddlePaddle_CoinsInARow++;
            } else if (kind < 71) {
                puddlePaddle_CoinsInARow = 0;
                type = 1;
            } else if (kind < 101) {
                type = 2;
            }
            puddlePaddle_LaunchItem(puddlePaddle_FindFreeItem(type), type, angle, pitch, ref->model[0]);
        }
    }
}

void puddlePaddle_ClearItems(void);
s16 puddlePaddle_FindAnimModel(s16 id);
s32 puddlePaddle_SetAnimModelDispOn(s16 index, f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 scale, f32 speed);
void HuMtxRotXYZF(f32 *, f32, f32, f32);

// Move the items: flight, splash, floating and sinking.
void puddlePaddle_UpdateItems(PuddleObjRef *ref, PuddleTimerWork *work) {
    PuddlePaddleItem *slot = puddlePaddle_Work->items;
    HmfModel *model;
    s16 index;
    s16 i;
    f32 t;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->state == 0) {
            continue;
        }
        model = &HmfModelData[slot->model];
        model->rot.x = CRot.x;
        model->rot.y = CRot.y;
        if (slot->type == 2) {
            slot->angle += slot->spin;
            if (slot->angle > 360.0f) {
                slot->angle -= 360.0f;
            }
            if (slot->angle < 0.0f) {
                slot->angle += 360.0f;
            }
            HuMtxRotXYZF(HmfModelData[slot->model].mtx, 0.0f, 0.0f, slot->angle);
        }
        if (puddlePaddle_Work->state & 4) {
            puddlePaddle_SetFunc((s8)ref->obj->work[1], 0xFFF, 0, (s32)puddlePaddle_ClearItems, 0);
            puddlePaddle_ResetFunc((s8)ref->obj->work[1], work);
            return;
        }
        switch (slot->state) {
            case 1:
                model->pos.x += slot->vel.x;
                model->pos.y += slot->vel.y;
                model->pos.z += slot->vel.z;
                slot->vel.y = slot->startVelY - ++slot->timer * 2.45f;
                if (model->pos.y < 170.0f) {
                    index = puddlePaddle_FindAnimModel(0);
                    if (index != -1) {
                        puddlePaddle_SetAnimModelDispOn(index, model->pos.x, 170.0f, model->pos.z, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
                    }
                    if (slot->type != 2) {
                        slot->state = 2;
                        slot->timer = 0;
                        slot->vel.y *= 0.25f;
                    } else {
                        slot->timer = 0;
                        slot->age = 3;
                        slot->state = 4;
                        slot->vel.y = 2.45f;
                    }
                    switch (slot->type) {
                        case 0:
                            HuAudFXPlay(0x376);
                            break;
                        case 1:
                            HuAudFXPlay(0x377);
                            break;
                        case 2:
                            HuAudFXPlay(0x37A);
                            break;
                    }
                }
                break;
            case 2:
                model->pos.y += slot->vel.y;
                slot->vel.y += 2.45f;
                if (model->pos.y >= 170.0f) {
                    slot->state = 3;
                    slot->vel.y = model->pos.y;
                }
                break;
            case 3:
                t = slot->timer / 50.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                model->pos.y = sindf(t * 180.0f) * 20.0f * 5.0f * 0.4f + slot->vel.y;
                if (++slot->timer > 50) {
                    slot->timer = 0;
                }
                if (++slot->age > slot->floatTime) {
                    slot->timer = 0;
                    slot->age = 3;
                    slot->state = 4;
                    slot->vel.y = 2.45f * 1.5f;
                }
                break;
            case 4:
                if (++slot->timer < slot->age) {
                    Hu3DModelAttrChange(slot->model, 4, 4);
                } else {
                    slot->timer = 0;
                    Hu3DModelAttrChange(slot->model, 4, 0);
                }
                model->pos.y -= slot->vel.y;
                if (model->pos.y < 0.0f) {
                    slot->state = 0;
                    Hu3DModelAttrChange(slot->model, 4, 4);
                }
                break;
        }
    }
}

s16 puddlePaddle_FindBillModel(s16 id);
void puddlePaddle_SetBillModelDispOn(s16 index, f32 x, f32 y, f32 z);

// At the end of the game, burst the remaining items.
void puddlePaddle_ClearItems(void) {
    PuddlePaddleItem *slot = puddlePaddle_Work->items;
    HmfModel *model;
    s16 index;
    s16 i;

    for (i = 0; i < 16; i++, slot++) {
        if (slot->state != 0) {
            model = &HmfModelData[slot->model];
            if (slot->state == 5) {
                if (++slot->timer >= 6) {
                    Hu3DModelAttrChange(slot->model, 4, 4);
                    slot->state = 0;
                }
            } else {
                slot->state = 5;
                slot->timer = 0;
                index = puddlePaddle_FindBillModel(0);
                if (index != -1) {
                    puddlePaddle_SetBillModelDispOn(index, model->pos.x, model->pos.y - 20.0f, model->pos.z);
                }
            }
        }
    }
}

// Throw an item from the thrower at a heading and elevation.
void puddlePaddle_LaunchItem(s16 index, s16 type, f32 angle, f32 pitch, s16 model) {
    PuddlePaddleItem *slot;
    f32 speed;
    f32 dx;
    f32 dz;

    if (index == -1) {
        return;
    }
    slot = &((PuddlePaddleItem *)puddlePaddle_Work->items)[index];
    speed = ((((rand8() << 8) | rand8()) % 6) + 20) * 0.01f;
    slot->vel.x = sindf(angle) * 20.0f * 5.0f * speed;
    slot->vel.z = cosdf(angle) * 20.0f * 5.0f * speed;
    slot->startVelY = slot->vel.y = sindf(pitch) * 20.0f * 5.0f * 0.3f;
    slot->type = type;
    slot->state = 1;
    slot->timer = 0;
    slot->age = 0;
    switch (type) {
        case 0:
            slot->floatTime = 250;
            break;
        case 1:
            slot->floatTime = 150;
            break;
        case 2:
            if (angle < 180.0f) {
                slot->spin = -20.0f;
            } else {
                slot->spin = 20.0f;
            }
            break;
    }
    dx = sindf(HmfModelData[model].rot.y) * 75.0f;
    dz = cosdf(HmfModelData[model].rot.y) * 75.0f;
    Hu3DModelAttrChange(slot->model, 4, 0);
    Hu3DModelPosSet(slot->model, dx + HmfModelData[model].pos.x, HmfModelData[model].pos.y + 50.0f, dz + HmfModelData[model].pos.z);
}

// Index of a free item of a type, or -1.
s16 puddlePaddle_FindFreeItem(s16 kind) {
    s16 end = 0;
    s16 start = 0;
    s16 i;

    switch (kind) {
        case 2:
            start += 4;
            end += 4;
        case 1:
            start += 8;
            end += 4;
        case 0:
            end += 8;
            break;
    }
    for (i = start; i < end; i++) {
        if (((PuddlePaddleItem *)puddlePaddle_Work->items)[i].state == 0) {
            break;
        }
    }
    if (i == end) {
        return -1;
    }
    return i;
}

typedef struct PuddleCpuCtrl {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 init;
    /* 0x05 */ char unk05[7];
    /* 0x0C */ s8 min;
    /* 0x0D */ s8 max;
    /* 0x0E */ char unk0E[0xE];
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 wait;
    /* 0x20 */ char unk20[0x1C];
    /* 0x3C */ PuddlePaddlePlayer *player;
} PuddleCpuCtrl;

// Computer player: press A at random intervals set by the skill level.
void puddlePaddle_CpuPaddle(PuddleObjRef *ref, PuddleCpuCtrl *ctrl) {
    omObjData *obj = ref->obj;
    PuddlePaddlePlayer *p[2];
    s32 r;

    if (!(puddlePaddle_Work->state & 2)) {
        return;
    }
    p[0] = ctrl->player;
    p[1] = &((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[p[0]->team].leader];
    if (ctrl->init == 0) {
        switch (GwPlayer[obj->work[0]].cpu_difficulty) {
            case 0:
                ctrl->min = 4;
                ctrl->max = 8;
                p[0]->cpuLapseOdds = 20;
                p[0]->cpuReactMax = 15;
                break;
            case 1:
                ctrl->min = 4;
                ctrl->max = 7;
                p[0]->cpuLapseOdds = 30;
                p[0]->cpuReactMax = 13;
                break;
            case 2:
                ctrl->min = 3;
                ctrl->max = 6;
                p[0]->cpuLapseOdds = 40;
                p[0]->cpuReactMax = 11;
                break;
            case 3:
                ctrl->min = 3;
                ctrl->max = 5;
                p[0]->cpuLapseOdds = 99;
                p[0]->cpuReactMax = 9;
                break;
        }
        ctrl->init = 1;
    }
    D_800CBB6E_main[p[0]->player] = 0;
    D_800D20A1_main[p[0]->player] = 0;
    D_800CDA7C_main[p[0]->player] = 0;
    if (obj->work[0] == ((PuddlePaddleTeam *)puddlePaddle_Teams)[p[0]->team].leader || (p[1]->flags & 8)) {
        if (++ctrl->timer > ctrl->wait) {
            ctrl->timer = 0;
            r = (rand8() << 8) | rand8();
            ctrl->wait = r % (ctrl->max - ctrl->min + 1) + ctrl->min;
            ((u16 *)D_800CDA7C_main)[p[0]->player] = 0x8000;
        }
    }
}

typedef struct PuddleRowPlayer {
    /* 0x00 */ s16 player;
    /* 0x02 */ char unk02[2];
    /* 0x04 */ s32 flags;
    /* 0x08 */ char unk08[0x44];
    /* 0x4C */ f32 power;
} PuddleRowPlayer;

typedef struct PuddleRowCtrl {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ s8 pressed;
    /* 0x0D */ s8 tick;
    /* 0x0E */ s8 count;
    /* 0x0F */ char unk0F[0x2D];
    /* 0x3C */ PuddleRowPlayer *player;
} PuddleRowCtrl;

// Turn A presses into paddle power and the stick into a steering direction.
void puddlePaddle_PlayerPaddle(void *group, PuddleRowCtrl *ctrl) {
    PuddleRowPlayer *p = ctrl->player;
    s16 stick;
    char pad[8]; // unused; needed for the 0x20 stack frame

    p->flags &= ~6;
    if (p->flags & 0x10) {
        return;
    }
    if (puddlePaddle_Work->state & 2) {
        if (++ctrl->count >= 7) {
            ctrl->count = 6;
            p->flags &= ~8;
        }
        if ((u16)D_800CDA7C_main[p->player] & 0x8000) {
            if (ctrl->pressed == 0) {
                ctrl->pressed = 1;
                ctrl->count = 0;
                p->power += 0.05f;
                p->flags |= 8;
                if (p->power > 1.0f) {
                    p->power = 1.0f;
                }
            }
        } else {
            ctrl->pressed = 0;
        }
        if (ctrl->tick == 0) {
            ctrl->tick = 1;
            p->power -= sindf(p->power * 90.0f) * 0.025f;
            if (p->power < 0.0f) {
                p->power = 0.0f;
            }
        } else {
            ctrl->tick = 0;
        }
        stick = D_800CBB6E_main[p->player];
        if ((D_800CBB6E_main[p->player] == 0) & (D_800D20A1_main[p->player] == 0)) {
            return;
        }
        if (D_800CBB6E_main[p->player] < -7) {
            p->flags |= 4;
        } else if (stick >= 8) {
            p->flags |= 2;
        }
    } else {
        p->flags &= ~8;
        if (ctrl->tick == 0) {
            ctrl->tick = 1;
            p->power -= sindf(p->power * 90.0f) * 0.1f;
            if (p->power < 0.0f) {
                p->power = 0.0f;
            }
        } else {
            ctrl->tick = 0;
        }
    }
}

typedef struct PuddleWorkRef {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ PuddlePaddleMotion *work;
} PuddleWorkRef;

// Change the player's motion when asked or when the last one ends.
void puddlePaddle_UpdatePlayerMotion(PuddleObjRef *ref, PuddleWorkRef *ctrl) {
    PuddlePaddleMotion *player = ctrl->work;
    omObjData *obj = ref->obj;
    HmfModel *model = &HmfModelData[obj->model[0]];

    if (player->finalPose != 1) {
        if (D_800CCF58_main[model->unk02].unk02 - 1 <= model->unk40) {
            player->changeMotion = 1;
        }
        if (player->changeMotion != 0) {
            MgPlayerMotionSet(obj, player->motionNo);
            player->changeMotion = 0;
            if (player->finalPose == -1) {
                player->finalPose = 1;
            }
            if (player->nextMotion != -1) {
                player->motionNo = player->nextMotion;
                player->nextMotion = -1;
            }
        }
    }
}

// Change the player's motion now.
void puddlePaddle_SetPlayerMotion(PuddlePaddleMotion *player, s16 motion, u8 change) {
    player->changeMotion = change;
    player->startMotion = motion;
    player->motionNo = motion;
}

// Set the motion to use after the current one.
void puddlePaddle_SetNextMotion(PuddlePaddleMotion *player, s16 motion) {
    player->nextMotion = motion;
}

typedef struct PuddleTeamCtrl {
    /* 0x00 */ char unk00[5];
    /* 0x05 */ s8 index;
    /* 0x06 */ char unk06[0x36];
    /* 0x3C */ PuddlePaddleTeam *team;
} PuddleTeamCtrl;

// All-computer team: steer toward the nearest floating coin item.
void puddlePaddle_CpuSteer(PuddleObjModelRef *ref, PuddleTeamCtrl *ctrl) {
    PuddlePaddleTeam *team = ctrl->team;
    PuddlePaddleItem *slot = puddlePaddle_Work->items;
    PuddlePaddlePlayer *leader = &((PuddlePaddlePlayer *)puddlePaddle_Players)[team->leader];
    HmfModel *model[2];
    Vec pos;
    Vec otherPos;
    Vec diff;
    s16 nearest[2];
    s16 i;
    f32 best;
    f32 angle;
    leader->flags &= ~6;
    if (leader->flags & 0x10) {
        return;
    }
    if (!(puddlePaddle_Work->state & 2)) {
        return;
    }
    model[0] = &HmfModelData[ref->model[ctrl->index]];
    pos.x = model[0]->pos.x;
    pos.y = model[0]->pos.y;
    pos.z = model[0]->pos.z;
    best = 9999.0f;
    nearest[0] = -1;
    for (i = 0; i < 16; i++, slot++) {
        if ((slot->state == 3) && (slot->type != 2)) {
            model[1] = &HmfModelData[slot->model];
            otherPos.x = model[1]->pos.x;
            otherPos.y = model[1]->pos.y;
            otherPos.z = model[1]->pos.z;
            diff.x = otherPos.x - pos.x;
            diff.y = otherPos.y - pos.y;
            diff.z = otherPos.z - pos.z;
            angle = (diff.x * diff.x) + (diff.z * diff.z);
            if (angle != 0.0f) {
                angle = HuSqrtf(angle);
            } else {
                angle = 0.0f;
            }
            if (angle < best) {
                best = angle;
                nearest[0] = i;
            }
        }
    }

    if (nearest[0] == (-1)) {
        return;
    }
    model[1] = &HmfModelData[((PuddlePaddleItem *)puddlePaddle_Work->items)[nearest[0]].model];
    otherPos.x = model[1]->pos.x;
    otherPos.y = model[1]->pos.y;
    otherPos.z = model[1]->pos.z;
    diff.x = otherPos.x - pos.x;
    diff.z = otherPos.z - pos.z;
    angle = atan2df(-diff.z, diff.x) + 90.0f;
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    // diff is reused for the raft's heading and the heading to the item
    diff.x = model[0]->rot.y;
    diff.y = angle;
    puddlePaddle_AlignAngles(&diff.x, &diff.y);
    if (((diff.x - diff.y) > 0.0f) ? ((diff.x - diff.y) < 6.0f) : ((-(diff.x - diff.y)) < 6.0f)) {
        return;
    }
    if ((diff.x - diff.y) > 0.0f) {
        leader->flags |= 2;
    } else if ((diff.x - diff.y) < 0.0f) {
        leader->flags |= 4;
    }
}

typedef struct PuddleMotionWork {
    /* 0x00 */ char unk00[0xDA];
    /* 0xDA */ u16 motionNo;
} PuddleMotionWork;

s16 puddlePaddle_FindAnimModel(s16);
s32 puddlePaddle_SetAnimModelDispOn(s16, f32, f32, f32, f32, f32, f32, f32, f32);

// Seat the players on the rafts, choose their paddling motions and splash at each stroke.
void puddlePaddle_UpdateRiders(PuddleObjModelRef *ref) {
    PuddlePaddleTeam *team = puddlePaddle_Teams;
    PuddlePaddlePlayer *player;
    HmfModel *boat;
    HmfModel *other;
    HmfModel *model;
    PuddleMotionWork *data;
    f32 x;
    f32 z;
    Vec d;
    s8 left;
    s8 right;
    s16 angle;
    s16 id;
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++, team++) {
        boat = &HmfModelData[ref->model[i]];
        for (j = 0; j < 2; j++) {
            player = &((PuddlePaddlePlayer *)puddlePaddle_Players)[team->player[j]];
            model = &HmfModelData[D_800EC598_minigame[team->player[j]]->model[0]];
            angle = player->seatAngle + team->angle;
            if (angle > 360.0f) {
                angle -= 360.0f;
            }
            x = sindf(angle) * 20.0f * 5.0f * 0.7f + boat->pos.x;
            z = cosdf(angle) * 20.0f * 5.0f * 0.7f + boat->pos.z;
            Hu3DModelPosSet(D_800EC598_minigame[team->player[j]]->model[0], x, boat->pos.y + 37.0f, z);
            Hu3DModelRotSet(D_800EC598_minigame[team->player[j]]->model[0], 0.0f, boat->rot.y, 0.0f);
            Hu3DModelPosSet(D_800EC598_minigame[team->player[j]]->model[1], x, boat->pos.y + 34.0f, z);
            if (player->flags & 8) {
                if (player->flags & 2) {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0x27, 0);
                } else if (player->flags & 4) {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0x28, 0);
                } else {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0x26, 0);
                }
            } else {
                if (player->flags & 2) {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0x27, 0);
                } else if (player->flags & 4) {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0x28, 0);
                } else {
                    puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)player, 0, 0);
                }
            }
            data = D_800EC598_minigame[team->player[j]]->data;
            left = 0;
            right = 0;
            if (model->unk40 == 20.0f) {
                if (data->motionNo == 0x26) {
                    left = 1;
                    right = 1;
                } else if (data->motionNo == 0x27) {
                    left = 1;
                } else if (data->motionNo == 0x28) {
                    right = 1;
                }
            }
            if (i == 0) {
                other = &HmfModelData[ref->model[1]];
            } else {
                other = &HmfModelData[ref->model[0]];
            }
            if (left) {
                id = puddlePaddle_FindAnimModel(0);
                if (id != -1) {
                    x = model->pos.x + sindf(team->angle + 70.0f) * 20.0f * 5.0f * 2.0f;
                    z = model->pos.z + cosdf(team->angle + 70.0f) * 20.0f * 5.0f * 2.0f;
                    d.x = x - other->pos.x;
                    d.z = z - other->pos.z;
                    d.y = HuSqrtf(d.x * d.x + d.z * d.z);
                    if (d.y > 200.0f) {
                        puddlePaddle_SetAnimModelDispOn(id, x, model->pos.y, z, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
                    }
                }
            }
            if (right) {
                id = puddlePaddle_FindAnimModel(0);
                if (id != -1) {
                    x = model->pos.x + sindf(team->angle + 290.0f) * 20.0f * 5.0f * 2.0f;
                    z = model->pos.z + cosdf(team->angle + 290.0f) * 20.0f * 5.0f * 2.0f;
                    d.x = x - other->pos.x;
                    d.z = z - other->pos.z;
                    d.y = HuSqrtf(d.x * d.x + d.z * d.z);
                    if (d.y > 200.0f) {
                        puddlePaddle_SetAnimModelDispOn(id, x, model->pos.y, z, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
                    }
                }
            }
            if (left | right) {
                HuAudFXPlayPlayer(0x379, team->player[j]);
            }
        }
    }
}

extern omObjData *D_800EC598_minigame[];

// Blink the players whose raft was hit.
void puddlePaddle_UpdateStunBlink(void) {
    PuddlePaddleTeam *team = puddlePaddle_Teams;
    PuddlePaddlePlayer *player;
    omObjData *obj;
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++, team++) {
        for (j = 0; j < 2; j++) {
            player = &((PuddlePaddlePlayer *)puddlePaddle_Players)[team->player[j]];
            obj = D_800EC598_minigame[team->player[j]];
            if (!(player->flags & 0x10)) {
                continue;
            }
            if (++player->blink < 3) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
            } else {
                player->blink = 0;
                Hu3DModelAttrChange(obj->model[0], 4, 4);
            }
            if (++player->stunTimer >= 21) {
                Hu3DModelAttrChange(obj->model[0], 4, 0);
                player->flags &= ~0x10;
                player->stunTimer = 0;
                player->blink = 0;
            }
        }
    }
}

typedef struct PuddleBobWork {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ s16 timer;
} PuddleBobWork;

// Steer and move the rafts from both players' paddling, with bobbing and shaking.
void puddlePaddle_MoveRafts(PuddleObjModelRef *ref, PuddleBobWork *work) {
    PuddlePaddleTeam *team = puddlePaddle_Teams;
    PuddlePaddlePlayer *pl;
    HmfModel *boat;
    f32 dx;
    f32 dz;
    f32 bob;
    f32 shake;
    s16 t;
    s16 k;
    for (t = 0; t < 2; t++, team++) {
        boat = &HmfModelData[ref->model[t]];
        team->speed = 0.0f;
        for (k = 0; k < 2; k++) {
            pl = &((PuddlePaddlePlayer *)puddlePaddle_Players)[team->player[k]];
            if ((GwPlayer[team->player[k]].stat & 1) && (team->player[k] != team->leader)) {
                if (((((rand8() << 8) | rand8()) % (pl->cpuLapseOdds + 1)) == 0) && (GwPlayer[team->leader].stat & 1)) {
                    team->reactTimer = 0;
                    team->reactDelay = (((rand8() << 8) | rand8()) % (pl->cpuReactMax - 4)) + 5;
                }
                pl->flags &= ~6;
                if ((++team->reactTimer) > team->reactDelay) {
                    team->reactTimer = team->reactDelay;
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[team->leader].flags & 4) {
                        pl->flags |= 4;
                    }
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[team->leader].flags & 2) {
                        pl->flags |= 2;
                    }
                } else {
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[team->leader].flags & 4) {
                        pl->flags |= 2;
                    }
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[team->leader].flags & 2) {
                        pl->flags |= 4;
                    }
                }
            }
            if (pl->flags & 2) {
                team->angle -= 2.0f;
            } else if (pl->flags & 4) {
                team->angle += 2.0f;
            }
            if (!(pl->power < 0.1f)) {
                team->speed += pl->power;
            }
        }

        if (team->angle < 0.0f) {
            team->angle += 360.0f;
        }
        if (team->angle >= 360.0f) {
            team->angle -= 360.0f;
        }
        boat->rot.y = team->angle;
        dx = team->drag.x;
        if (((team->vel.x > 0.0f) ? team->vel.x : -team->vel.x) > team->drag.x) {
            team->vel.x = (team->vel.x > 0.0f) ? team->vel.x - dx : dx + team->vel.x;
        } else {
            team->vel.x = 0.0f;
        }
        dz = team->drag.z;
        if (((team->vel.z > 0.0f) ? team->vel.z : -team->vel.z) > team->drag.z) {
            dz = team->drag.z;
            team->vel.z = (team->vel.z > 0.0f) ? team->vel.z - dz : dz + team->vel.z;
        } else {
            team->vel.z = 0.0f;
        }
        bob = work->timer / 120.0f;
        if (bob > 1.0f) {
            bob = 1.0f;
        }
        if ((++work->timer) > 120) {
            work->timer = 0;
        }
        if (pl->flags & 0x10) {
            shake = (((rand8() << 8) | rand8()) % 7 - 3) * 0.2f;
            dx = shake * 100.0f * 0.2f;
            shake = (((rand8() << 8) | rand8()) % 7 - 3) * 0.2f;
            dz = shake * 100.0f * 0.2f;
            boat->pos.x = dx + team->baseX;
            boat->pos.z = dz + team->baseZ;
        } else {
            dx = (((sindf(team->angle) * 20.0f) * 5.0f) * team->speed) * 0.08f;
            dz = (((cosdf(team->angle) * 20.0f) * 5.0f) * team->speed) * 0.08f;
            boat->pos.x = dx + boat->pos.x;
            boat->pos.z = dz + boat->pos.z;
        }
        boat->pos.y = (((sindf(bob * 180.0f) * 20.0f) * 5.0f) * 0.1f) + 170.0f;
        if ((dx != 0.0f) & (dz != 0.0f)) {
            team->vel.x += dx * 0.005f;
            team->vel.z += dz * 0.005f;
            team->drag.x = dx * 0.001f;
            team->drag.z = dz * 0.001f;
        }
    }
}

s16 HuParticleBurstStart(s16, f32, f32, f32);
// Keep the rafts apart and inside the pool, and collect the items they touch.
void puddlePaddle_CollideRafts(PuddleObjModelRef *ref) {
    HmfModel *boats[3];
    Vec a;
    Vec b;
    Vec d;
    f32 range;
    PuddlePaddleItem *slot;
    PuddlePaddleTeam *team;
    f32 len;
    f32 dist;
    s16 i;
    s16 j;
    s16 k;
    s16 id;
    boats[0] = &HmfModelData[ref->model[0]];
    boats[1] = &HmfModelData[ref->model[1]];
    if (((PuddlePaddleTeam *)puddlePaddle_Teams)[0].speed > ((PuddlePaddleTeam *)puddlePaddle_Teams)[1].speed) {
        a.x = boats[1]->pos.x;
        b.x = boats[0]->pos.x;
        a.z = boats[1]->pos.z;
        b.z = boats[0]->pos.z;
    } else {
        a.x = boats[0]->pos.x;
        b.x = boats[1]->pos.x;
        a.z = boats[0]->pos.z;
        b.z = boats[1]->pos.z;
    }
    d.x = b.x - a.x;
    d.z = b.z - a.z;
    dist = HuSqrtf((d.x * d.x) + (d.z * d.z));
    if (dist <= 300.0f) {
        d.x = (d.x / dist) * 300.0f;
        a.x = b.x - d.x;
        d.z = (d.z / dist) * 300.0f;
        a.z = b.z - d.z;
    }
    if (((PuddlePaddleTeam *)puddlePaddle_Teams)[0].speed > ((PuddlePaddleTeam *)puddlePaddle_Teams)[1].speed) {
        boats[1]->pos.x = a.x;
        boats[0]->pos.x = b.x;
        boats[1]->pos.z = a.z;
        boats[0]->pos.z = b.z;
    } else {
        boats[0]->pos.x = a.x;
        boats[1]->pos.x = b.x;
        boats[0]->pos.z = a.z;
        boats[1]->pos.z = b.z;
    }
    for (i = 0; i < 2; i++) {
        d.x = boats[i]->pos.x;
        d.z = boats[i]->pos.z;
        range = 700.0f;
        len = 400.0f;
        dist = HuSqrtf((d.x * d.x) + (d.z * d.z));
        if (dist >= range) {
            d.x = (d.x / dist) * range;
            d.z = (d.z / dist) * range;
        } else if (dist < len) {
            d.x = len * (d.x / dist);
            d.z = len * (d.z / dist);
        }
        boats[i]->pos.x = d.x;
        boats[i]->pos.z = d.z;
    }

    for (i = 0; i < 2; i++) {
        a.x = boats[i]->pos.x;
        a.y = boats[i]->pos.y + 50.0f;
        a.z = boats[i]->pos.z;
        range = 120.00001f;
        slot = puddlePaddle_Work->items;
        for (k = 0; k < 16; k++, slot++) {
            if (slot->state == 0) {
                continue;
            }
            if ((slot->state == 4) && (HmfModelData[slot->model].pos.y < 100.0f)) {
                continue;
            }
            boats[2] = &HmfModelData[slot->model];
            b.x = boats[2]->pos.x;
            b.y = boats[2]->pos.y;
            b.z = boats[2]->pos.z;
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            if (slot->state < 3) {
                if (slot->radius < ((d.y > 0.0f) ? (d.y) : (-d.y))) {
                    continue;
                }
            }
            len = (d.x * d.x) + (d.z * d.z);
            dist = (len == 0.0f) ? (0.0f) : (HuSqrtf(len));
            if (!(dist < (range + slot->radius))) {
                continue;
            }
            slot->state = 0;
            Hu3DModelAttrChange(slot->model, 4, 4);
            switch (slot->type) {
                case 0:
                    Hu3DModelScaleSet(HuParticleBurstStart(puddlePaddle_Work->sparkle, b.x, b.y, b.z), 2.0f, 2.0f, 2.0f);
                    ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].score++;
                    GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].gameCoin += 1;
                    GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[1]].gameCoin += 1;
                    ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].coins++;
                    ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[1]].coins++;
                    HuAudFXPlay(9);
                    break;

                case 1:
                    Hu3DModelScaleSet(HuParticleBurstStart(puddlePaddle_Work->sparkle, b.x, b.y, b.z), 2.0f, 2.0f, 2.0f);
                    ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].score += 5;
                    GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].gameCoin += 5;
                    GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[1]].gameCoin += 5;
                    ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].coins += 5;
                    ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[1]].coins += 5;
                    HuAudFXPlay(0x15);
                    break;

                case 2:
                    if (((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].flags & 0x10) {
                        break;
                    }
                    for (j = 0; j < 2; j++) {
                        omVibrate(((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j], 20, 0, 20);
                        ((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].flags |= 0x10;
                        puddlePaddle_SetPlayerMotion((PuddlePaddleMotion *)(&((PuddlePaddlePlayer *)puddlePaddle_Players)[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]]), 0x29, 1);
                        HuAudFXPlayPlayer(GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]].chr + 0x95, ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[j]);
                        ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].baseX = boats[i]->pos.x;
                        ((PuddlePaddleTeam *)puddlePaddle_Teams)[i].baseZ = boats[i]->pos.z;
                    }

                    id = puddlePaddle_FindAnimModel(1);
                    if (id != (-1)) {
                        puddlePaddle_SetAnimModelDispOn(id, boats[i]->pos.x, boats[i]->pos.y + 20.0f, boats[i]->pos.z, 0.0f, 0.0f, 0.0f, 1.2f, 0.0f);
                    }
                    break;
            }
        }
    }
}

void puddlePaddle_CpuPaddle();
void puddlePaddle_CpuSteer();

// Choose each team's leader and add the computer players' functions.
void puddlePaddle_SetCpuControl(void) {
    PuddlePaddleTeam *team = puddlePaddle_Teams;
    s16 isCpu[2];
    s16 level[2];
    s16 i;
    s16 j;
    s16 player;

    for (i = 0; i < 2; i++, team++) {
        isCpu[0] = GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[0]].stat & 1;
        isCpu[1] = GwPlayer[((PuddlePaddleTeam *)puddlePaddle_Teams)[i].player[1]].stat & 1;
        if (isCpu[0] && isCpu[1]) {
            level[0] = GwPlayer[team->player[0]].cpu_difficulty;
            level[1] = GwPlayer[team->player[1]].cpu_difficulty;
            if (level[1] < level[0]) {
                team->leader = team->player[0];
            } else {
                team->leader = team->player[1];
            }
            for (j = 0; j < 2; j++) {
                player = team->player[j];
                puddlePaddle_SetFunc(player + 3, 0, (s32) & ((PuddlePaddlePlayer *)puddlePaddle_Players)[player], (s32)puddlePaddle_CpuPaddle, 0);
            }
            puddlePaddle_SetFunc(7, 0, (s32) & ((PuddlePaddleTeam *)puddlePaddle_Teams)[i], (s32)puddlePaddle_CpuSteer, i);
        } else if (isCpu[0] || isCpu[1]) {
            if (isCpu[0]) {
                team->leader = team->player[1];
            } else {
                team->leader = team->player[0];
            }
            for (j = 0; j < 2; j++) {
                player = team->player[j];
                if (player != team->leader) {
                    puddlePaddle_SetFunc(player + 3, 0, (s32) & ((PuddlePaddlePlayer *)puddlePaddle_Players)[player], (s32)puddlePaddle_CpuPaddle, 0);
                }
            }
        }
    }
}
