#include "common.h"
#include "m212.h"

typedef struct BroadsidePlayer {
    /* 0x00 */ s16 pad;
    /* 0x02 */ s16 chr;
    /* 0x04 */ s32 flags;
    /* 0x08 */ u8 updateAnimation;
    /* 0x09 */ char unk_09[1];
    /* 0x0A */ s16 motion;
    /* 0x0C */ s16 nextMotion;
    /* 0x0E */ char unk_0E[2];
    /* 0x10 */ s8 aHeld; // holds the place in the team until play starts
    /* 0x11 */ char unk_11[0xF];
    /* 0x20 */ s16 sfxOn;
    /* 0x22 */ s16 sfx;
    /* 0x24 */ char unk_24[0x24];
    /* 0x48 */ s16 model;
    /* 0x4A */ char unk_4A[2];
    /* 0x4C */ f32 aimRot;
    /* 0x50 */ f32 orbitRot;
    /* 0x54 */ struct BroadsideShotSlot *slots;
    /* 0x58 */ s16 cooldown;
    /* 0x5A */ s16 team;
    /* 0x5C */ struct BroadsideBall *ball;
} BroadsidePlayer; // sizeof 0x60

void m212_InitEnvironment(void);

void func_80107140_opening(s32, s32, s32, s32, s32);

void func_801110C0_option(s32, s32, s32, s32, s32);

void m212_UpdateFuncGroup(s32);
void m212_SyncWithModel(s32);

void m212_ExitOverlay(void);

void m212_WaitExitWipeOut(omObjData *obj);

void m212_UpdateLava(omObjData *);

void m212_UpdateCameraAngles(void);
void m212_UpdateSprites(void);
void m212_UpdateAnimModels(void);
void m212_UpdateBillModels(void);

typedef struct BroadsideTeam {
    /* 0x00 */ s8 count;
    /* 0x02 */ s16 members[3];
    /* 0x08 */ f32 rot[2];
    /* 0x10 */ s16 hits;
    /* 0x12 */ s16 tensSprite;
    /* 0x14 */ s16 onesSprite;
    /* 0x16 */ char unk16[2];
} BroadsideTeam; // sizeof 0x18
extern BroadsideTeam *m212_teams;
extern BroadsidePlayer *m212_players;

typedef struct BroadsideStage {
    /* 0x00 */ s32 flags; // 1 before start, 2 playing, 4 over
    /* 0x04 */ f32 timer;
    /* 0x08 */ char unk08[0x10];
    /* 0x18 */ s16 wobbleCount;
    /* 0x1A */ char unk1A[0xE];
    /* 0x28 */ f32 wobbleAngle;
    /* 0x2C */ char unk2C[0xC];
    /* 0x38 */ f32 turnSpeed;
    /* 0x3C */ s16 arenaCollider;
    /* 0x3E */ s16 wallColliders[4];
    /* 0x46 */ s16 targetCollider;
    /* 0x48 */ s16 aimColliders[4];
    /* 0x50 */ s16 model;
    /* 0x52 */ s8 wobbling;
    /* 0x53 */ char unk53[5];
    /* 0x58 */ f32 dirX;
    /* 0x5C */ f32 dirZ;
    /* 0x60 */ s8 spot;
    /* 0x61 */ s8 nextSpot;
} BroadsideStage; // sizeof 0x64
extern BroadsideStage *m212_stage;

typedef struct BroadsideBall {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s16 *shapes;
    /* 0x08 */ char unk08[4];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ char unk24[6];
    /* 0x2A */ s16 hitWall;
    /* 0x2C */ char unk2C[4];
    /* 0x30 */ s16 hitTarget;
} BroadsideBall;

typedef struct BroadsideShotSlot {
    /* 0x00 */ s16 used;
    /* 0x02 */ s16 model;
    /* 0x04 */ f32 launchVelX; // set on firing and not read
    /* 0x08 */ f32 launchVelY;
    /* 0x0C */ f32 launchVelZ; // set on firing and not read
    /* 0x10 */ Vec vel;
    /* 0x1C */ f32 startVelY;
    /* 0x20 */ f32 time;
    /* 0x24 */ f32 angle;
    /* 0x28 */ s16 team;
    /* 0x2A */ char unk2A[2];
    /* 0x2C */ BroadsideBall *mover;
} BroadsideShotSlot;
s32 m212_FindAnimModel(s16 model);
void m212_SetAnimModelDispOn(s16, f32, f32, f32, s32, s32, s32, f32, f32);

typedef struct BroadsideExitWork {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 state;
} BroadsideExitWork;

void m212_ResetFunc();

extern const s16 m212_PreloadCharsA[];
extern const s16 m212_PreloadCharsB[];
extern const s16 m212_PreloadCharsC[];
extern s16 D_800EC1B8_minigame;
extern s16 D_800EC280_minigame;
extern s16 D_800EBE28_minigame;
void m212_InitState(void);
void m212_CreateMinigame(omObjData *obj);
void m212_CheckExitRequest(omObjData *obj);
void omCameraInit(u8 arg0);
s32 omCameraViewAdd(void);
void HmfSprInit(s32);

typedef struct BroadsideAnimData {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s8 updateAnimation;
    /* 0x09 */ char unk09;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 nextState;
} BroadsideAnimData;
typedef struct BroadsideFuncGroup {
    /* 0x00 */ omObjData *object;
} BroadsideFuncGroup;
typedef struct BroadsideFuncCtx {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ BroadsideAnimData *data;
    /* 0x40 */ void (*func)(BroadsideFuncGroup *, struct BroadsideFuncCtx *);
} BroadsideFuncCtx;
extern s32 D_800A178C_main[][6];
omObjData *CharVoicePlay(u32);
void MgPlayerMotionSet(omObjData *, u16);

typedef struct BroadsideModelGroup {
    /* 0x00 */ omObjData *object;
    /* 0x04 */ s16 *modelIds;
} BroadsideModelGroup;

typedef struct BroadsideGroup {
    /* 0x00 */ BroadsideModelGroup *models;
    /* 0x04 */ BroadsideFuncCtx *funcs;
    /* 0x08 */ char unk08[0xC];
} BroadsideGroup; // sizeof 0x14
extern BroadsideGroup *m212_funcGroups;

typedef struct BroadsideBillModel {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ s16 model;
    /* 0x0E */ char unk0E[0x16];
} BroadsideBillModel; // sizeof 0x24
extern BroadsideBillModel *m212_billModels;

typedef struct BroadsideFuncState {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 started;
    /* 0x05 */ char unk05[7];
    /* 0x0C */ s8 unk0C; // winning team in m212_ExecWinner; which throwing motion is next in m212_UpdateCannonInput
    /* 0x0D */ s8 loser;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ s8 unk10;  // cleared by m212_ExecTimer, never read
    /* 0x11 */ char unk11[0xB];
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 unk1E;  // cleared by m212_ExecSfxFadeOut, never read
    /* 0x20 */ char unk20[0xC];
    /* 0x2C */ f32 startRot;
    /* 0x30 */ f32 endRot;
    /* 0x34 */ char unk34[8];
    /* 0x3C */ BroadsidePlayer *anim;
} BroadsideFuncState;
void m212_AlignAngles(f32 *, f32 *);
extern s16 m212_showResultPose;
extern u8 D_800CB8B1_main[];
extern u8 D_800D6A90_main;
extern s16 D_800CDA7C_main[];
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern omObjData *D_800EC1C0_minigame[];
extern omObjData *D_800EC598_minigame[];
extern f32 m212_lavaSwayAngle;
extern f32 m212_lavaScroll;
extern f32 m212_lavaPulseAngle;
extern s16 m212_startShown;
extern s16 m212_musicStarted;
extern s16 m212_drawStep;
extern s16 m212_targetSpotX[];
extern s16 m212_targetSpotZ[];
extern s16 m212_startSfx;
void Hu3DModelTexScrollSet(s16, f32, f32, s32, s32);
void Hu3DModelPrimColorSet(s16, u8, u8, u8, u8);
void Hu3DModelEnvColorSet(s16, u8, u8, u8, u8);
void MgPhysicsInit(void);
void MgShadowTypeSet(s8);
void m212_InitStage(omObjData *);
void m212_UpdateSystem(omObjData *);
void m212_InitLava(omObjData *);
void m212_InitPlayer(omObjData *);
void m212_InitCamera(void);
void m212_UpdateHitCounts(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_ExecTimer(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_ExecMinigameStart(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_ExitOnWipeOut(omObjData *, BroadsideExitWork *);
void m212_RestartModelAnim(s16);
void m212_StartTargetWobble(f32);
typedef struct BroadsideComCtx {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s8 started;
    /* 0x05 */ char unk05[7];
    /* 0x0C */ s8 state;
    /* 0x0D */ s8 waitMin;
    /* 0x0E */ s8 waitMax;
    /* 0x0F */ s8 turnTime;
    /* 0x10 */ s8 aimDelay;
    /* 0x11 */ s8 shootOdds;
    /* 0x12 */ s8 reverseOdds;
    /* 0x13 */ s8 idleOdds;
    /* 0x14 */ s8 unused14;
    /* 0x15 */ char unk15[7];
    /* 0x1C */ s16 timer;
    /* 0x1E */ s16 aimTimer;
    /* 0x20 */ char unk20[0xC];
    /* 0x2C */ f32 turnSpeed;
    /* 0x30 */ char unk30[0xC];
    /* 0x3C */ BroadsidePlayer *player;
} BroadsideComCtx;
void m212_UpdateComInput(BroadsideFuncGroup *, BroadsideComCtx *);
void m212_RemoveShot(BroadsideShotSlot *);
s16 m212_GetFreeShot(BroadsidePlayer *);
void m212_FireShot(omObjData *, BroadsideShotSlot *, f32, s16);
void m212_ExecLoserPose(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_SetPlayerMotion(BroadsidePlayer *, s16, u8);
void m212_SetPlayerNextMotion(BroadsidePlayer *, s16);
BroadsideGroup *m212_InitFuncGroup(omObjData *, s8, s32, s32);
s16 m212_SetFunc(s8, s32, void *, void *, s32);
s16 m212_FindBillModel(s32);
void m212_SetBillModelDispOn(s16, f32, f32, f32, u8 *);
void m212_MoveAndCollide(BroadsideBall *);

typedef struct BabyBowserBroadsideSprite {
    /* 0x00 */ s8 active;
    /* 0x01 */ u8 sprite;
    /* 0x02 */ u8 file;
    /* 0x04 */ u16 frameCount;
    /* 0x06 */ s16 alpha;
} BabyBowserBroadsideSprite; // sizeof 0x8
extern BabyBowserBroadsideSprite *m212_sprites;

void GMesTimerValueSet(s16);
void GMesTimerEnd(void);
void m212_ExecSfxFadeOut(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_ExecWinner(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_ExecDraw(BroadsideFuncGroup *, BroadsideFuncState *);

// Entry point of the overlay.
void m212_OverlayMain(void) {
    m212_InitEnvironment();
}

const s16 m212_PreloadCharsA[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 m212_PreloadCharsB[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0 };

const s16 m212_PreloadCharsC[] = { -32157, -32143, -32160, -32138, 0, 0 };

// Set up the view and lights, create the first objects and preload the message text.
void m212_InitEnvironment(void) {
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
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 6000.0f);
    D_800EC1B8_minigame = 0;
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    m212_CreateSystem();
    m212_InitState();
    omAddObj(1000, 0, 0, -1, m212_CreateMinigame);
    omAddObj(2000, 0, 0, -1, m212_CheckExitRequest);
    GMesPreload(m212_PreloadCharsA, 1);
    GMesPreload(m212_PreloadCharsB, 1);
    GMesPreload(m212_PreloadCharsC, 1);
}

// Allocate the stage, player and team state and pick the teams' starting angles.
void m212_InitState(void) {
    s8 i;
    s8 j;
    f32 base;

    m212_stage = HuMemAllocTag(sizeof(BroadsideStage), 0x7918);
    memset(m212_stage, 0, sizeof(BroadsideStage));
    m212_players = HuMemAllocTag(4 * sizeof(BroadsidePlayer), 0x7918);
    memset(m212_players, 0, 4 * sizeof(BroadsidePlayer));
    for (i = 0; i < 4; i++) {
        m212_players[i].slots = HuMemAllocTag(3 * sizeof(BroadsideShotSlot), 0x7918);
        memset(m212_players[i].slots, 0, 3 * sizeof(BroadsideShotSlot));
    }
    m212_teams = HuMemAllocTag(2 * sizeof(BroadsideTeam), 0x7918);
    memset(m212_teams, 0, 2 * sizeof(BroadsideTeam));
    i = rand16() % 4;
    m212_teams[0].rot[0] = base = i * 90.0f;
    m212_teams[0].rot[1] = base + 180.0f;
    m212_teams[1].rot[0] = base + 90.0f;
    m212_teams[1].rot[1] = base + 270.0f;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            while (m212_teams[i].rot[j] >= 360.0f) {
                m212_teams[i].rot[j] -= 360.0f;
            }
        }
    }
}

// When practice is quit, start the wipe out.
void m212_CheckExitRequest(omObjData *obj) {
    if (D_800D530C_main == 1) {
        WipeCreateOut(0, 20);
        obj->func = m212_WaitExitWipeOut;
    }
}

// Wait for the wipe to finish.
void m212_WaitExitWipeOut(omObjData *obj) {
    if (WipeStatGet() == 0) {
        obj->func = (void *)m212_ExitOverlay;
    }
}

// Leave the minigame.
void m212_ExitOverlay(void) {
    osViBlack(0U);
    omOvlReturnEx(1);
}

// Keep the camera angles within 0 to 360 and run the camera functions.
void m212_UpdateCameraAngles(void) {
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
    m212_UpdateFuncGroup(0);
}

// Create the stage, lava and players, sort out the two teams, then wipe in.
void m212_CreateMinigame(omObjData *obj) {
    s16 count[2];
    s16 i;
    s16 j;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    m212_InitFuncGroup(NULL, 0, 0, 4);
    m212_SetFunc(0, 0, NULL, m212_InitCamera, 0);
    obj->work[1] = 1;
    m212_InitFuncGroup(obj, obj->work[1], 0, 6);
    D_800EC1C0_minigame[0] = omAddObj(10, 1, 0, -1, m212_InitStage);
    D_800EC1C0_minigame[1] = omAddObj(10, 1, 0, -1, m212_InitLava);
    omSetStatBit(D_800EC1C0_minigame[1], 0xA0);
    count[0] = count[1] = 0;
    for (i = 0; i < 4; i++) {
        if (D_800CB8B1_main[i] >= 2 || count[0] >= 3 || count[1] >= 3) {
            for (j = 0; j < 4; j++) {
                D_800CB8B1_main[j] = GwPlayer[j].group;
            }
            break;
        }
        count[D_800CB8B1_main[i]]++;
    }
    for (i = 0; i < 4; i++) {
        BroadsideTeam *team;

        m212_players[i].team = D_800CB8B1_main[i];
        team = &m212_teams[m212_players[i].team];
        m212_players[i].aHeld = team->count;
        team->members[team->count++] = i;
    }
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[i] = omAddObj(300, 9, 41, -1, m212_InitPlayer);
    }
    m212_stage->flags = 1;
    m212_stage->timer = 900.0f;
    m212_SetFunc(obj->work[1], 0xFFFF, NULL, m212_UpdateHitCounts, 0);
    m212_SetFunc(obj->work[1], 15, NULL, m212_ExecMinigameStart, 0);
    WipeCreateIn(0xFF, 16);
    obj->func = m212_UpdateSystem;
}

// Every frame: run the game functions, sprites, models and billboards.
void m212_UpdateSystem(omObjData *obj) {
    m212_UpdateFuncGroup((s8)obj->work[1]);
    m212_UpdateCameraAngles();
    m212_UpdateSprites();
    m212_UpdateAnimModels();
    m212_UpdateBillModels();
}

void m212_RotateStage(BroadsideModelGroup *group);
void m212_MoveTarget(BroadsideModelGroup *group, BroadsideFuncState *ctx);
void m212_WobbleTarget(void);
void m212_UpdateStage(s32 obj);
s16 m212_SetSprite(u16 prio, s32 dir, s32 file, u16 animated, s32 attr);
void m212_SetSpriteDispOn(s16 id, s16 x, s16 y);
s16 m212_SetAnimModel(s32 dir, s32 file, f32 speed, s16 number, s32 flags, s32 attr);
s16 m212_SetBillModel(s32 dir, s32 file, s16 id, s32 attr);
void m212_InitColliders(void);
s16 m212_AddCollider(s16 model, Vec *points, s16 count, f32 radius, f32 height, u32 flags);
s16 m212_AddColliderCopy(s16 parent, u32 flags);

// Load the stage, cannons, cannonballs, effects, HUD and collision shapes.
void m212_InitStage(omObjData *obj) {
    s32 tag = 0x99;
    s32 attr = 0x1000;
    s16 y = 0x20;

    Vec origin = { 0.0f, 0.0f, 0.0f };
    Vec origin2 = { 0.0f, 0.0f, 0.0f };
    Vec walls[4][4] = {
        { { -50.0f, 100.0f, 170.0f }, { 50.0f, 100.0f, 170.0f }, { 50.0f, 200.0f, 170.0f }, { -50.0f, 200.0f, 170.0f } },
        { { 170.0f, 100.0f, 50.0f }, { 170.0f, 100.0f, -50.0f }, { 170.0f, 200.0f, -50.0f }, { 170.0f, 200.0f, 50.0f } },
        { { 50.0f, 100.0f, -170.0f }, { -50.0f, 100.0f, -170.0f }, { -50.0f, 200.0f, -170.0f }, { 50.0f, 200.0f, -170.0f } },
        { { -170.0f, 100.0f, -50.0f }, { -170.0f, 100.0f, 50.0f }, { -170.0f, 200.0f, 50.0f }, { -170.0f, 200.0f, -50.0f } },
    };
    s32 icons[8] = { 8, 9, 10, 11, 12, 13, 14, 15 };
    BroadsideModelGroup *group;
    BroadsideShotSlot *slot;
    BroadsideFuncCtx *ctx;
    s16 model;
    s16 id;

    s16 i;
    s16 j;

    obj->work[1] = 2;
    group = m212_InitFuncGroup(obj, (s8)obj->work[1], 6, 4)->models;
    group->modelIds[0] = ModelRead3(0x2D0002, tag);
    group->modelIds[1] = ModelRead3(0x2D0000, tag);
    group->modelIds[2] = ModelRead3(0x2D0001, tag);
    group->modelIds[3] = m212_stage->model = ModelRead3(0x2D0008, tag);
    group->modelIds[4] = ModelRead3(0x2D0009, tag);
    group->modelIds[5] = ModelRead3(9, tag);

    m212_players[m212_teams[0].members[0]].model = model = ModelRead3(0x2D0004, tag);
    m212_players[m212_teams[0].members[1]].model = Hu3DModelLink(model);
    m212_players[m212_teams[1].members[0]].model = model = ModelRead3(0x2D0005, tag);
    m212_players[m212_teams[1].members[1]].model = Hu3DModelLink(model);

    slot = m212_players[m212_teams[0].members[0]].slots;
    slot->model = model = ModelRead3(0x2D0006, tag);

    for (i = 0; i < 2; i++) {
        slot = m212_players[m212_teams[0].members[i]].slots;
        for (j = 0; j < 3; j++, slot++) {
            if (i == 0 && j == 0) {
                continue;
            }
            slot->model = Hu3DModelLink(model);
        }
    }
    slot = m212_players[m212_teams[1].members[0]].slots;
    slot->model = model = ModelRead3(0x2D0007, tag);

    for (i = 0; i < 2; i++) {
        slot = m212_players[m212_teams[1].members[i]].slots;
        for (j = 0; j < 3; j++, slot++) {
            if (i == 0 && j == 0) {
                continue;
            }
            slot->model = Hu3DModelLink(model);
        }
    }

    Hu3DModelScaleSet(group->modelIds[5], 2.0f, 2.0f, 2.0f);
    Hu3DModelPosSet(group->modelIds[2], 0.0f, 350.0f, 0.0f);
    Hu3DModelPosSet(group->modelIds[3], 0.0f, 455.00003f, 0.0f);
    Hu3DModelPosSet(group->modelIds[4], 0.0f, 455.00003f, 0.0f);
    Hu3DModelPosSet(group->modelIds[5], 0.0f, 450.0f, 0.0f);
    HmfModelData[group->modelIds[3]].unk44 = 0.0f;
    for (i = 0; i < 4; i++) {
        HmfModelData[m212_players[i].model].unk44 = 0.0f;
    }

    tag |= 0x400;
    for (i = 0; i < 4; i++) {
        m212_SetAnimModel(0x2D, 0xC, 2.0f, 0, 0, tag);
    }
    for (i = 0; i < 4; i++) {
        m212_SetAnimModel(0x2D, 0xD, 2.0f, 1, 0, tag);
    }
    for (i = 0; i < 4; i++) {
        m212_SetAnimModel(0x2D, 0xA, 1.0f, 2, 0, tag);
    }
    for (i = 0; i < 4; i++) {
        m212_SetAnimModel(0x2D, 0xB, 1.0f, 3, 0, tag);
    }
    for (i = 0; i < 8; i++) {
        id = m212_SetBillModel(0x2D, 0xF, 0, 0xB);
        Hu3DModelScaleSet(m212_billModels[id].model, 2.0f, 2.0f, 1.0f);
    }

    id = m212_SetSprite(0xFF, 0x2D, 0xE, 0, attr);
    HuSprAlphaSet(m212_sprites[id].sprite, 0, 0xBE);
    m212_SetSpriteDispOn(id, 0x46, 0x20);
    id = m212_SetSprite(0xFF, 0x2D, 0xE, 0, attr);
    HuSprAlphaSet(m212_sprites[id].sprite, 0, 0xBE);
    m212_SetSpriteDispOn(id, 0xFA, 0x20);

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            m212_SetSpriteDispOn(
                m212_SetSprite(0xEF, 0x21, icons[GwPlayer[m212_teams[i].members[j]].chr], 0, 0),
                i * 0xB4 + 0x28 + j * 0x12, y);
        }
    }

    for (i = 0; i < 2; i++) {
        m212_teams[i].tensSprite = id = m212_SetSprite(0xEF, 0, 0x2D, 0, 0);
        m212_SetSpriteDispOn(id, i * 0xB4 + 0x54, y);
        m212_teams[i].onesSprite = id = m212_SetSprite(0xEF, 0, 0x2D, 0, 0);
        m212_SetSpriteDispOn(id, i * 0xB4 + 0x64, y);
    }

    id = m212_SetFunc((s8)obj->work[1], 0xFFFF, NULL, m212_InitColliders, (s8)obj->work[1]);
    ctx = &m212_funcGroups[obj->work[1]].funcs[id];
    ctx->func(NULL, ctx);

    m212_stage->arenaCollider = m212_AddCollider(-1, &origin, 1, 400.0f, 1000.0f, 0x490);
    m212_stage->targetCollider = m212_AddCollider(group->modelIds[4], &origin2, 1, 10.0f, 150.0f, 0x40C);
    for (i = 0; i < 4; i++) {
        m212_stage->wallColliders[i] = m212_AddCollider(group->modelIds[2], walls[i], 4, 0.0f, 0.0f, 0x13E);
    }
    for (i = 0; i < 4; i++) {
        m212_stage->aimColliders[i] = m212_AddColliderCopy(m212_stage->wallColliders[i], 0x116);
    }
    m212_stage->spot = 0;
    m212_stage->nextSpot = rand16() % 4 + 1;

    m212_SetFunc((s8)obj->work[1], 0, NULL, m212_RotateStage, 0);
    m212_SetFunc((s8)obj->work[1], 0xE, NULL, m212_MoveTarget, 0);
    m212_SetFunc((s8)obj->work[1], 0xF, NULL, m212_WobbleTarget, 0);
    obj->model[0] = group->modelIds[0];
    m212_SyncWithModel((s32)obj);
    obj->func = m212_UpdateStage;
}

const s32 pad_8010FFD4_baby_bowser_broadside[3] = { 0, 0, 0 };

// Every frame: run the stage functions.
void m212_UpdateStage(s32 obj) {
    m212_UpdateFuncGroup(2);
    m212_SyncWithModel(obj);
}

// Load the lava model.
void m212_InitLava(omObjData *obj) {
    obj->model[0] = ModelRead3(0x2D0003, 0x10099);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->func = m212_UpdateLava;
}

// Scroll, sway and pulse the lava.
void m212_UpdateLava(omObjData *obj) {
    Hu3DModelTexScrollSet(obj->model[0], sindf(m212_lavaSwayAngle) * 15.0f, -m212_lavaScroll, 64, 64);
    Hu3DModelPrimColorSet(obj->model[0], cosdf(m212_lavaPulseAngle) * 32.0f + 32.0f, 0, 0, cosdf(m212_lavaPulseAngle) * 32.0f + 32.0f);
    Hu3DModelEnvColorSet(obj->model[0], 64, 32, 32, 0);
    if (omPauseChk() + D_800D6A90_main == 0) {
        m212_lavaSwayAngle += 0.5f;
        if (m212_lavaSwayAngle >= 360.0f) {
            m212_lavaSwayAngle -= 360.0f;
        }
        m212_lavaScroll += 0.2f;
        if (m212_lavaScroll >= 64.0f) {
            m212_lavaScroll -= 64.0f;
        }
        m212_lavaPulseAngle += 2.4f;
        if (m212_lavaPulseAngle >= 360.0f) {
            m212_lavaPulseAngle -= 360.0f;
        }
    }
}

typedef struct BroadsidePlayerWork {
    /* 0x00 */ char unk00[0x57];
    /* 0x57 */ s8 pad;
} BroadsidePlayerWork;
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void m212_InitMover(BroadsideBall *, s32, f32, s16);
void m212_UpdateCannonInput(BroadsideFuncGroup *, BroadsideFuncState *);
void m212_UpdateCannonPosition();
void m212_UpdateShots();
void m212_UpdatePlayerAnimation();
void m212_UpdatePlayer(omObjData *);

// Load a player's character and cannonballs and add the player's functions.
void m212_InitPlayer(omObjData *obj) {
    BroadsidePlayer *player;
    s32 model;
    s32 motion;
    s32 group = 0x2B9;
    s16 i;

    obj->work[0] = (u16)D_800EC280_minigame;
    obj->work[1] = (u16)D_800EC280_minigame + 3;
    player = &m212_players[obj->work[0]];
    player->chr = GwPlayer[obj->work[0]].chr;
    model = D_800A178C_main[player->chr][0];
    motion = D_800A178C_main[player->chr][1];
    MgPlayerCreate(obj, model, motion, obj->work[0], group, group);
    obj->trans.z = 200.0f;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(player->chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(player->chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 13, HuCharDataIdGet(player->chr, 0x2F), 1, 999);
    // Donkey Kong has its own version of this motion.
    if (player->chr == 5) {
        MgPlayerMotionRegisterData(obj, 14, HuCharDataIdGet(player->chr, 0x38), 1, 999);
    } else {
        MgPlayerMotionRegisterData(obj, 14, HuCharDataIdGet(player->chr, 0x37), 1, 999);
    }
    MgPlayerMotionRegisterData(obj, 38, HuCharDataIdGet(player->chr, 0x27), 1, 0);
    MgPlayerMotionRegisterData(obj, 39, HuCharDataIdGet(player->chr, 0x28), 1, 999);
    MgPlayerMotionRegisterData(obj, 40, HuCharDataIdGet(player->chr, 0x28), 1, 999);
    m212_SetPlayerMotion(player, 38, 1);
    player->nextMotion = -1;
    player->pad = ((BroadsidePlayerWork *)obj->data)->pad;
    player->flags = 0x10000;
    player->orbitRot = m212_teams[player->team].rot[player->aHeld];
    player->aimRot = player->orbitRot + 180.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    D_800EC280_minigame++;
    for (i = 0; i < 3; i++) {
        player->slots[i].mover = HuMemAllocTag(sizeof(BroadsideBall), 0x7918);
        m212_InitMover(player->slots[i].mover, 6, 40.0f, player->slots[i].model);
        player->slots[i].mover->shapes[1] = m212_stage->arenaCollider;
        player->slots[i].mover->shapes[2] = m212_stage->targetCollider;
        player->slots[i].mover->shapes[3] = m212_stage->wallColliders[0];
        player->slots[i].mover->shapes[4] = m212_stage->wallColliders[1];
        player->slots[i].mover->shapes[5] = m212_stage->wallColliders[2];
        player->slots[i].mover->shapes[6] = m212_stage->wallColliders[3];
        Hu3DModelAttrChange(player->slots[i].model, 4, 4);
    }
    player->ball = HuMemAllocTag(sizeof(BroadsideBall), 0x7918);
    m212_InitMover(player->ball, 4, 50.0f, -1);
    player->ball->shapes[1] = m212_stage->aimColliders[0];
    player->ball->shapes[2] = m212_stage->aimColliders[1];
    player->ball->shapes[3] = m212_stage->aimColliders[2];
    player->ball->shapes[4] = m212_stage->aimColliders[3];
    m212_InitFuncGroup(obj, obj->work[1], 0, 8);
    m212_SetFunc(obj->work[1], 0xF, player, m212_UpdateCannonInput, 0);
    m212_SetFunc(obj->work[1], 0xCFFF, player, m212_UpdateCannonPosition, 0);
    m212_SetFunc(obj->work[1], 0xEFFF, player, m212_UpdateShots, 0);
    m212_SetFunc(obj->work[1], 0xFFFF, player, m212_UpdatePlayerAnimation, 0);
    obj->func = m212_UpdatePlayer;
}

// Every frame: run a player's functions.
void m212_UpdatePlayer(omObjData *obj) {
    m212_UpdateFuncGroup((s8)obj->work[1]);
    MgPlayerMotionUpdate(obj);
}

// Set the camera.
void m212_InitCamera(void) {
    Center.x = 0.0f;
    Center.y = 215.0f;
    Center.z = -144.0f;
    CRot.x = 322.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2410.0f;
    m212_ResetFunc(0);
}

// Show each team's hit count, up to 99.
void m212_UpdateHitCounts(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    s16 i;
    s16 tens;
    s16 ones;

    for (i = 0; i < 2; i++) {
        if (m212_teams[i].hits < 100) {
            ones = m212_teams[i].hits % 10;
            tens = m212_teams[i].hits * 0.1f;
            HuSprImageSet(m212_sprites[m212_teams[i].tensSprite].sprite, 0, tens);
            HuSprImageSet(m212_sprites[m212_teams[i].onesSprite].sprite, 0, ones);
        } else {
            HuSprImageSet(m212_sprites[m212_teams[i].tensSprite].sprite, 0, 9);
            HuSprImageSet(m212_sprites[m212_teams[i].onesSprite].sprite, 0, 9);
        }
    }
}

// Count down 30 seconds, then finish and decide between win and draw.
void m212_ExecTimer(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    if (ctx->started == 0) {
        ctx->unk10 = 0;
        GMesCreate(0x1A, m212_stage->timer / 30.0f, 0xA0, 0x1C);
        ctx->started = 1;
    }
    m212_stage->timer -= 1.0f;
    GMesTimerValueSet((m212_stage->timer + 29.0f) * (1.0f / 30.0f));
    if (m212_stage->timer < 0.0f) {
        m212_stage->flags = 4;
        m212_stage->turnSpeed = 0.0f;
        HuAudSeqFadeOut(120);
        GMesCreate(0x10);
        m212_SetFunc(group->object->work[1], 15, NULL, m212_ExecSfxFadeOut, 0);
        GMesTimerEnd();
        if (m212_teams[0].hits == m212_teams[1].hits) {
            m212_SetFunc(group->object->work[1], 0, NULL, m212_ExecDraw, 0);
        } else {
            m212_SetFunc(group->object->work[1], 0, NULL, m212_ExecWinner, 0);
        }
        m212_ResetFunc((s8)group->object->work[1], ctx);
    }
}

// Wait 15 frames, then fade out all sound effects.
void m212_ExecSfxFadeOut(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    if (ctx->started == 0) {
        ctx->timer = 0;
        ctx->unk1E = 0;
        ctx->started = 1;
    }
    if (++ctx->timer >= 16) {
        ctx->timer = 15;
        HuAudFXFadeOutAll(15);
        m212_ResetFunc((s8)group->object->work[1], ctx);
    }
}

// Show START, hand the computer players their controls and start play.
void m212_ExecMinigameStart(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    s16 i;

    if (ctx->started == 0) {
        m212_startSfx = HuAudFXPlay(0x35C);
        HuAudFXVolSet(m212_startSfx, 0x40);
        ctx->timer = 0;
        ctx->started = 1;
    }
    switch (++ctx->timer) {
        case 20:
            GMesCreate(5);
            HuAudFXPlay(0xE);
            break;
        case 40:
            m212_startShown = 1;
            break;
        default:
            if (m212_startShown == 1 && GMesStatGet() == 2) {
                for (i = 0; i < 4; i++) {
                    if (GwPlayer[i].stat & 1) {
                        m212_SetFunc(i + 3, 0, &m212_players[i], m212_UpdateComInput, 0);
                    }
                }
                m212_SetFunc(group->object->work[1], 15, NULL, m212_ExecTimer, 0);
                m212_stage->turnSpeed = 0.5f;
                m212_stage->flags = 2;
                m212_ResetFunc((s8)group->object->work[1], ctx);
            }
            break;
    }
    if (m212_musicStarted == 0 && GMesStatGet() != 0) {
        HuAudSeqPlay(0x30);
        m212_musicStarted = 1;
    }
}

extern s16 m212_winnerStep;
void m212_ExecWinnerPose(BroadsideFuncGroup *, BroadsideFuncState *);

// Show the winning team and give both players 10 coins, then leave.
void m212_ExecWinner(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    s16 i;
    s16 id;
    s16 first;
    s16 second;

    if (ctx->started == 0) {
        if (++ctx->timer >= 41) {
            ctx->timer = 0;
            if (m212_teams[0].hits > m212_teams[1].hits) {
                ctx->unk0C = 0;
            } else {
                ctx->unk0C = 1;
            }
            ctx->loser = ctx->unk0C == 0;
            for (i = 0; i < 2; i++) {
                id = m212_teams[ctx->unk0C].members[i];
                m212_SetFunc(id + 3, 0xDFFF, &m212_players[id], m212_ExecWinnerPose, 0);
                id = m212_teams[ctx->loser].members[i];
                m212_SetFunc(id + 3, 0xDFFF, &m212_players[id], m212_ExecLoserPose, 0);
            }
            ctx->started = 1;
        }
    } else if (m212_winnerStep == 0) {
        if (GMesStatGet() == 0) {
            m212_winnerStep = 1;
        }
    } else if (m212_winnerStep >= 2) {
        if (GMesStatGet() == 0) {
            m212_winnerStep = 3;
        }
        if (m212_winnerStep == 3 && ++ctx->timer >= 15) {
            m212_SetFunc(group->object->work[1], 0, NULL, m212_ExitOnWipeOut, 0);
            m212_ResetFunc((s8)group->object->work[1], ctx);
        }
    } else {
        if (++ctx->timer == 15) {
            first = m212_players[m212_teams[ctx->unk0C].members[0]].chr;
            second = m212_players[m212_teams[ctx->unk0C].members[1]].chr;
            HuAudSeqPlay(0x66);
            GMesCreate(0x1E, first, second);
            GwPlayer[m212_teams[ctx->unk0C].members[0]].bonusCoin += 10;
            GwPlayer[m212_teams[ctx->unk0C].members[1]].bonusCoin += 10;
            m212_showResultPose = 1;
        }
        if (GMesStatGet() != 0) {
            ctx->timer = 0;
            m212_winnerStep = 2;
        }
    }
}

// Show the finish and draw messages, then leave.
void m212_ExecDraw(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    s16 i;

    if (ctx->started == 0) {
        if (++ctx->timer >= 41) {
            ctx->timer = 0;
            for (i = 0; i < 4; i++) {
                m212_SetFunc(i + 3, 0xDFFF, &m212_players[i], m212_ExecLoserPose, 0);
            }
            ctx->started = 1;
        }
    } else if (m212_drawStep == 0) {
        if (GMesStatGet() == 0) {
            m212_drawStep = 1;
        }
    } else if (m212_drawStep >= 2) {
        if (GMesStatGet() == 0) {
            m212_drawStep = 3;
        }
        if (m212_drawStep == 3 && ++ctx->timer >= 15) {
            m212_SetFunc(group->object->work[1], 0, NULL, m212_ExitOnWipeOut, 0);
            m212_ResetFunc((s8)group->object->work[1], ctx);
        }
    } else {
        if (++ctx->timer == 15) {
            GMesCreate(0x20);
            HuAudSeqPlay(0x6C);
            m212_showResultPose = 1;
        }
        if (GMesStatGet() != 0) {
            ctx->timer = 0;
            m212_drawStep = 2;
        }
    }
}

// Wipe out and leave the minigame.
void m212_ExitOnWipeOut(omObjData *obj, BroadsideExitWork *work) {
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

// Turn the part with the walls, and after 10 seconds turn the other part the opposite way.
void m212_RotateStage(BroadsideModelGroup *group) {
    HmfModel *model = &HmfModelData[group->modelIds[0]];

    if (m212_stage->timer < 600.0f) {
        model->rot.y -= m212_stage->turnSpeed;
        if (model->rot.y < 0.0f) {
            model->rot.y += 360.0f;
        } else if (model->rot.y >= 360.0f) {
            model->rot.y -= 360.0f;
        }
    }
    model = &HmfModelData[group->modelIds[2]];
    model->rot.y += m212_stage->turnSpeed;
    if (model->rot.y < 0.0f) {
        model->rot.y += 360.0f;
    } else if (model->rot.y >= 360.0f) {
        model->rot.y -= 360.0f;
    }
}

// Glide the target between five spots.
void m212_MoveTarget(BroadsideModelGroup *group, BroadsideFuncState *ctx) {
    HmfModel *model = &HmfModelData[m212_stage->model];
    f32 fromX;
    f32 fromZ;
    f32 toX;
    f32 toZ;
    f32 t;

    if (m212_stage->flags & 2) {
        fromX = m212_targetSpotX[m212_stage->spot];
        fromZ = m212_targetSpotZ[m212_stage->spot];
        toX = m212_targetSpotX[m212_stage->nextSpot];
        toZ = m212_targetSpotZ[m212_stage->nextSpot];
        t = ctx->timer / 50.0f;
        t = sindf(t * 90.0f);
        if (t > 1.0f) {
            t = 1.0f;
        }
        model->pos.x = fromX + (toX - fromX) * t;
        model->pos.z = fromZ + (toZ - fromZ) * t;
        if (++ctx->timer >= 51) {
            model->pos.x = toX;
            model->pos.z = toZ;
            m212_stage->spot = m212_stage->nextSpot;
            ctx->timer = 0;
            while (TRUE) {
                m212_stage->nextSpot = rand16() % 5;
                if (m212_stage->spot == m212_stage->nextSpot) {
                    continue;
                }
                if (m212_stage->spot == 0) {
                    break;
                }
                if (m212_stage->spot - m212_stage->nextSpot > 0) {
                    if (m212_stage->spot - m212_stage->nextSpot != 2) {
                        break;
                    }
                } else if (m212_stage->nextSpot - m212_stage->spot != 2) {
                    break;
                }
            }
        }
        HmfModelData[group->modelIds[4]].pos.x = model->pos.x;
        HmfModelData[group->modelIds[4]].pos.z = model->pos.z;
        Hu3DModelPosSet(group->modelIds[5], model->pos.x, 450.0f, model->pos.z);
    }
}

// Rock the target after a hit, less each time.
void m212_WobbleTarget(void) {
    f32 x;
    f32 z;
    f32 t;
    f32 angle;

    if (m212_stage->wobbling != 0) {
        m212_stage->wobbleAngle += 15.0f;
        x = sindf(m212_stage->wobbleAngle) * 30.0f * m212_stage->dirX;
        z = -(sindf(m212_stage->wobbleAngle) * 30.0f * m212_stage->dirZ);
        HmfModelData[m212_stage->model].rot.x = x;
        HmfModelData[m212_stage->model].rot.z = z;
        if (m212_stage->wobbleAngle >= 360.0f) {
            m212_stage->wobbleAngle -= 360.0f;
            t = m212_stage->wobbleCount / 6.0f;
            t = sindf(t * 90.0f);
            if (t > 1.0f) {
                t = 1.0f;
            }
            angle = t * 90.0f;
            m212_stage->dirX *= cosdf(angle);
            m212_stage->dirZ *= cosdf(angle);
            if (++m212_stage->wobbleCount >= 7) {
                m212_stage->wobbling = 0;
            }
        }
    }
}

// Play a model's animation from the start.
void m212_RestartModelAnim(s16 model) {
    HmfModelData[model].unk44 = 1.0f;
    HmfModelData[model].unk40 = 0.0f;
}

// Rock the target away from the direction of a shot.
void m212_StartTargetWobble(f32 angle) {
    m212_stage->dirX = cosdf(angle);
    m212_stage->dirZ = sindf(angle);
    m212_stage->wobbling = 1;
    m212_stage->wobbleCount = 0;
    m212_stage->wobbleAngle = 0;
}

s16 m212_CheckShotBlocked();

// Computer input: aim at the target and fire when the way is clear.
void m212_UpdateComInput(BroadsideFuncGroup *group, BroadsideComCtx *ctx) {
    BroadsidePlayer *player = ctx->player;
    omObjData *obj = group->object;
    HmfModel *model = &HmfModelData[m212_stage->model];
    f32 from;
    f32 to;
    f32 dx;
    f32 dz;
    f32 angle;
    f32 range;
    u16 button;

    if (ctx->started == 0) {
        switch (GwPlayer[obj->work[0]].cpu_difficulty) {
            case 0:
                ctx->waitMin = 3;
                ctx->waitMax = 10;
                ctx->turnTime = 4;
                ctx->aimDelay = 15;
                ctx->shootOdds = 5;
                ctx->reverseOdds = 3;
                ctx->idleOdds = 3;
                ctx->unused14 = 5;
                break;
            case 1:
                ctx->waitMin = 5;
                ctx->waitMax = 15;
                ctx->turnTime = 6;
                ctx->aimDelay = 10;
                ctx->shootOdds = 3;
                ctx->reverseOdds = 6;
                ctx->idleOdds = 6;
                ctx->unused14 = 8;
                break;
            case 2:
                ctx->waitMin = 10;
                ctx->waitMax = 20;
                ctx->turnTime = 8;
                ctx->aimDelay = 5;
                ctx->shootOdds = 1;
                ctx->reverseOdds = 9;
                ctx->idleOdds = 9;
                ctx->unused14 = 13;
                break;
            case 3:
                ctx->waitMin = 15;
                ctx->waitMax = 25;
                ctx->turnTime = 10;
                ctx->aimDelay = 3;
                ctx->shootOdds = 0;
                ctx->reverseOdds = 99;
                ctx->idleOdds = 99;
                ctx->unused14 = 99;
                break;
        }
        ctx->timer = 0;
        ctx->aimTimer = 30;
        ctx->started = 1;
    }
    D_800CBB6E_main[player->pad] = 0;
    D_800D20A1_main[player->pad] = 0;
    D_800CDA7C_main[player->pad] = 0;
    player->aHeld = 0;
    dx = model->pos.x - obj->trans.x;
    dz = model->pos.z - obj->trans.z;
    angle = atan2df(-dz, dx) + 90.0f;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    from = player->aimRot;
    to = angle;
    m212_AlignAngles(&from, &to);
    switch (ctx->state) {
        case 0:
            range = rand16() % 4 + 2;
            if ((from - to > 0.0f ? from - to : -(from - to)) < range) {
                if (m212_CheckShotBlocked(obj, player) != 0) {
                    ctx->timer = rand16() % 6 + ctx->turnTime;
                    ctx->state = 1;
                    ctx->turnSpeed = m212_stage->turnSpeed > 0.0f ? 2.0f : -2.0f;
                    if (rand16() % (ctx->reverseOdds + 1) == 0) {
                        ctx->turnSpeed = -ctx->turnSpeed;
                    }
                } else {
                    ctx->timer = rand16() % (ctx->waitMax - ctx->waitMin + 1) + ctx->waitMin;
                    ctx->state = 2;
                }
            } else if (rand16() % (ctx->idleOdds + 1) != 0) {
                if (from - to > 0.0f) {
                    player->aimRot -= 2.0f;
                } else if (from - to < 0.0f) {
                    player->aimRot += 2.0f;
                }
            }
            break;
        case 1:
            if (--ctx->timer > 0) {
                player->aimRot -= ctx->turnSpeed;
            } else {
                ctx->state = 0;
            }
            if (rand16() % (ctx->shootOdds + 1) == 0 && m212_CheckShotBlocked(obj, player) == 0) {
                button = 0x8000;
                D_800CDA7C_main[player->pad] = button;
            }
            break;
        case 2:
            if (--ctx->aimTimer < 0) {
                ctx->aimTimer = rand16() % (ctx->aimDelay + 1);
                if (from - to > 0.0f) {
                    player->aimRot -= 2.0f;
                } else if (from - to < 0.0f) {
                    player->aimRot += 2.0f;
                }
            }
            if (m212_CheckShotBlocked(obj, player) == 0) {
                if (--ctx->timer > 0) {
                    if (rand16() % (ctx->shootOdds + 1) == 0) {
                        button = 0x8000;
                        D_800CDA7C_main[player->pad] = button;
                    }
                } else {
                    ctx->state = 0;
                }
            }
            break;
        case 3:
            if (--ctx->timer < 0) {
                player->aimRot += ctx->turnSpeed;
            } else {
                ctx->state = 0;
            }
            break;
    }
}

typedef struct BroadsideAim {
    /* 0x00 */ char unk00[0x4C];
    /* 0x4C */ f32 angle;
    /* 0x50 */ char unk50[0xC];
    /* 0x5C */ BroadsideBall *ball;
} BroadsideAim;

// Returns TRUE if a shot along the current aim would hit a wall.
s16 m212_CheckShotBlocked(omObjData *obj, BroadsideAim *aim) {
    aim->ball->pos.x = obj->trans.x;
    aim->ball->pos.y = 500.0f;
    aim->ball->pos.z = obj->trans.z;
    aim->ball->vel.x = sindf(aim->angle) * 20.0f * 5.0f * 8.0f;
    aim->ball->vel.y = 0.0f;
    aim->ball->vel.z = cosdf(aim->angle) * 20.0f * 5.0f * 8.0f;
    m212_MoveAndCollide(aim->ball);
    return aim->ball->hitWall != 0;
}

// Fire with A and aim with the stick.
void m212_UpdateCannonInput(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    BroadsidePlayer *player = ctx->anim;
    f32 from;
    f32 to;
    f32 stickX;
    f32 stickY;
    f32 angle;
    s16 shot;

    if (m212_stage->flags & 2) {
        if (--player->cooldown < 0) {
            player->cooldown = 0;
        }
        if ((u16)D_800CDA7C_main[player->pad] & 0x8000) {
            if (player->cooldown == 0 && player->aHeld == 0) {
                player->aHeld = 1;
                shot = m212_GetFreeShot(player);
                if (shot != -1) {
                    if (ctx->unk0C != 0) {
                        ctx->unk0C = 0;
                        m212_SetPlayerMotion(player, 40, 1);
                    } else {
                        ctx->unk0C = 1;
                        m212_SetPlayerMotion(player, 39, 1);
                    }
                    m212_RestartModelAnim(player->model);
                    m212_SetPlayerNextMotion(player, 38);
                    player->cooldown = 10;
                    player->flags |= shot + 1;
                }
            }
        } else {
            player->aHeld = 0;
        }
        stickX = D_800CBB6E_main[player->pad];
        stickY = D_800D20A1_main[player->pad];
        if ((stickX == 0.0f) & (stickY == 0.0f)) {
            if (player->sfxOn != 0) {
                player->sfxOn = 0;
                HuAudFXStop(player->sfx);
            }
        } else {
            angle = atan2df(stickY, stickX) + 90.0f;
            if (angle >= 360.0f) {
                angle -= 360.0f;
            }
            from = player->aimRot;
            to = angle;
            m212_AlignAngles(&from, &to);
            if (!((from - to > 0.0f ? from - to : -(from - to)) < 5.0f)) {
                if (from - to > 0.0f) {
                    player->aimRot -= 2.0f;
                } else if (from - to < 0.0f) {
                    player->aimRot += 2.0f;
                }
            }
        }
    }
}

// Carry the cannon around the stage and limit its aim to 30 degrees either side.
void m212_UpdateCannonPosition(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    BroadsidePlayer *player = ctx->anim;
    omObjData *obj = group->object;
    f32 from;
    f32 to;
    f32 x;
    f32 z;

    if (!(m212_stage->flags & 4)) {
        if (m212_stage->timer < 600.0f) {
            player->orbitRot -= m212_stage->turnSpeed;
        }
        if (player->orbitRot >= 360.0f) {
            player->orbitRot -= 360.0f;
        } else if (player->orbitRot < 0.0f) {
            player->orbitRot += 360.0f;
        }
        x = sindf(player->orbitRot);
        z = cosdf(player->orbitRot);
        x *= 550.0f;
        z *= 550.0f;
        Hu3DModelPosSet(player->model, x, 400.0f, z);
        obj->trans.x = x;
        obj->trans.y = 455.0f;
        obj->trans.z = z;
        Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 2.5f, obj->trans.z);
        from = player->orbitRot + 180.0f;
        if (from > 360.0f) {
            from -= 360.0f;
        }
        if (player->aimRot >= 360.0f) {
            player->aimRot -= 360.0f;
        } else if (player->aimRot < 0.0f) {
            player->aimRot += 360.0f;
        }
        to = player->aimRot;
        m212_AlignAngles(&from, &to);
        if (from - to > 30.0f) {
            player->aimRot = from - 30.0f;
            if (player->sfxOn != 0) {
                player->sfxOn = 0;
                HuAudFXStop(player->sfx);
            }
        } else if (from - to < -30.0f) {
            player->aimRot = from + 30.0f;
            if (player->sfxOn != 0) {
                player->sfxOn = 0;
                HuAudFXStop(player->sfx);
            }
        }
        Hu3DModelRotSet(player->model, 0.0f, player->aimRot, 0.0f);
        obj->rot.y = player->aimRot;
    }
}

// Fire a requested shot, move the cannonballs and score hits on the target.
void m212_UpdateShots(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    BroadsidePlayer *player = ctx->anim;
    omObjData *obj = group->object;
    BroadsideShotSlot *slot = player->slots;
    s16 i;
    s16 id;

    if (player->flags & 0xFFFF) {
        i = player->flags & 0xFFFF;
        m212_FireShot(obj, &player->slots[(s16)(i - 1)], player->aimRot, player->team);
        player->flags &= 0xFFFF0000;
        HuAudFXPlay(0x35A);
    }
    for (i = 0; i < 3; i++, slot++) {
        if (slot->used != 0) {
            slot->mover->vel.x = slot->vel.x;
            slot->mover->vel.y = slot->vel.y;
            slot->mover->vel.z = slot->vel.z;
            m212_MoveAndCollide(slot->mover);
            slot->time += 1.0f;
            slot->vel.y = slot->startVelY - slot->time * 2.45f;
            if (slot->mover->hitWall != 0) {
                m212_RemoveShot(slot);
            } else if (slot->mover->hitTarget != 0) {
                HuAudFXPlay(0x35B);
                m212_RemoveShot(slot);
                id = m212_FindAnimModel(slot->team + 2);
                if (id != -1) {
                    m212_SetAnimModelDispOn(id, slot->mover->pos.x, slot->mover->pos.y, slot->mover->pos.z, 0, 0, 0, 1.0f, 0.0f);
                }
                if (m212_stage->flags & 2) {
                    m212_teams[player->team].hits++;
                }
                m212_StartTargetWobble(slot->angle);
            }
            if (!(slot->mover->flags & 1)) {
                m212_RemoveShot(slot);
            }
        }
    }
}

// Burst a cannonball and free its slot.
void m212_RemoveShot(BroadsideShotSlot *slot) {
    m212_SetAnimModelDispOn(m212_FindAnimModel(slot->team), slot->mover->pos.x,
                                        slot->mover->pos.y, slot->mover->pos.z, 0, 0, 0, 1.0f, 0.0f);
    Hu3DModelAttrChange(slot->model, 4, 4);
    slot->used = 0;
}

// Index of a free cannonball slot, or -1.
s16 m212_GetFreeShot(BroadsidePlayer *player) {
    s16 i;
    BroadsideShotSlot *slots;

    for (i = 0, slots = player->slots; i < 3; i++) {
        if (slots[i].used == 0) {
            break;
        }
    }
    if (i == 3) {
        return -1;
    }
    return i;
}

// Launch a cannonball from the cannon, with smoke and rumble.
void m212_FireShot(omObjData *obj, BroadsideShotSlot *slot, f32 angle, s16 team) {
    u8 color[4];
    f32 sinA;
    f32 cosA;
    f32 x;
    f32 z;
    s16 id;

    sinA = sindf(angle);
    cosA = cosdf(angle);
    x = sinA * 100.0f;
    z = cosA * 100.0f;
    Hu3DModelPosSet(slot->model, x + obj->trans.x, 500.0f, z + obj->trans.z);
    slot->vel.x = slot->launchVelX = sinA * 50.0f;
    slot->vel.y = sindf(22.5f) * 30.000002f;
    slot->vel.z = slot->launchVelZ = cosA * 50.0f;
    slot->startVelY = slot->vel.y;
    slot->time = 0.0f;
    slot->angle = angle;
    slot->used = 1;
    Hu3DModelAttrChange(slot->model, 4, 0);
    x = sinA * 180.0f;
    z = cosA * 180.0f;
    slot->team = team;
    id = m212_FindBillModel(0);
    if (id != -1) {
        if (team == 0) {
            color[0] = 255;
            color[1] = 191;
            color[2] = 191;
            color[3] = 255;
        } else {
            color[0] = 165;
            color[1] = 204;
            color[2] = 229;
            color[3] = 255;
        }
        m212_SetBillModelDispOn(id, x + obj->trans.x, 469.99997f, z + obj->trans.z, color);
    }
    omVibrate(obj->work[0], 10, 0, 10);
}

// Winner: turn to the front and celebrate.
void m212_ExecWinnerPose(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    BroadsidePlayer *anim = ctx->anim;
    omObjData *obj = group->object;
    f32 t;

    if (ctx->started == 0) {
        ctx->timer = 0;
        ctx->startRot = obj->rot.y;
        ctx->endRot = 0.0f;
        m212_AlignAngles(&ctx->startRot, &ctx->endRot);
        m212_SetPlayerMotion(anim, 2, 1);
        anim->nextMotion = -1;
        ctx->started = 1;
    }
    t = ctx->timer / 20.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    obj->rot.y = (ctx->endRot - ctx->startRot) * t + ctx->startRot;
    ctx->timer++;
    if (ctx->timer > 20.0f) {
        m212_SetPlayerMotion(anim, 0, 1);
        obj->rot.y = 0.0f;
        ctx->timer = 20;
        if (m212_showResultPose != 0) {
            m212_SetPlayerMotion(anim, 13, 1);
            m212_ResetFunc((s8)obj->work[1], ctx);
        }
    }
}

// Loser, or both teams on a draw: play the losing motion.
void m212_ExecLoserPose(BroadsideFuncGroup *group, BroadsideFuncState *ctx) {
    BroadsidePlayer *anim = ctx->anim;
    omObjData *obj = group->object;

    if (m212_showResultPose != 0) {
        m212_SetPlayerMotion(anim, 14, 1);
        anim->nextMotion = -1;
        m212_ResetFunc((s8)obj->work[1], ctx);
    }
}

// Start the player's requested motion.
void m212_UpdatePlayerAnimation(BroadsideFuncGroup *groupCtx, BroadsideFuncCtx *ctx) {
    BroadsideAnimData *data = ctx->data;
    omObjData *object = groupCtx->object;
    HmfModel *model = &HmfModelData[object->model[0]];

    if (D_800CCF58_main[model->unk02].unk02 - 1 <= model->unk40) {
        data->updateAnimation = TRUE;
    }
    if (data->updateAnimation) {
        MgPlayerMotionSet(object, data->state);
        if (data->state == 13) {
            CharVoicePlay(D_800A178C_main[GwPlayer[object->work[0]].chr][0] | 0x2F);
        }
        data->updateAnimation = FALSE;
        if (data->nextState != -1) {
            data->state = data->nextState;
            data->nextState = -1;
        }
    }
}

// Request a motion for the player.
void m212_SetPlayerMotion(BroadsidePlayer *player, s16 motion, u8 start) {
    player->updateAnimation = start;
    player->motion = motion;
}

// Set the motion to follow the requested one.
void m212_SetPlayerNextMotion(BroadsidePlayer *player, s16 motion) {
    player->nextMotion = motion;
}
