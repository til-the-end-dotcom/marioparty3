#include "common.h"
#include "slotSynch.h"
#include "overlays/minigame.h"

extern s16 D_800CDD6A_main;
extern u8 D_800D1FF0_main;
extern Gfx slotSynch_SprGfxSetup[];

typedef struct SlotSynchMember {
    /* 0x00 */ s16 reelNo;
    /* 0x02 */ s16 teamNo;
    /* 0x04 */ s16 endPose;
    /* 0x06 */ char unk06[0x16];
    /* 0x1C */ s16 player;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s16 chr;
} SlotSynchMember;

typedef struct SlotSynchTeam {
    /* 0x00 */ omObjData *objA;
    /* 0x04 */ omObjData *objB;
    /* 0x08 */ SlotSynchMember *a;
    /* 0x0C */ SlotSynchMember *b;
    /* 0x10 */ s16 teamNo;
    /* 0x12 */ s16 state;
    /* 0x14 */ s16 timer;
    /* 0x16 */ u16 score;
    /* 0x18 */ s16 prizeNo;
    /* 0x1A */ s16 result;
    /* 0x1C */ s16 canJump;
    /* 0x1E */ s16 cpuTarget;
} SlotSynchTeam; // sizeof 0x20

typedef struct SlotSynchScore {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 offsets[2];
    /* 0x0A */ s16 value;
    /* 0x0C */ s16 target;
    /* 0x0E */ s16 timer;
} SlotSynchScore; // sizeof 0x10

extern SlotSynchTeam *slotSynch_Teams;
extern SlotSynchScore *slotSynch_Scores;

typedef struct SlotSynchReel {
    /* 0x00 */ s16 model;
    /* 0x02 */ u8 reelNo;
    /* 0x03 */ u8 type;
    /* 0x04 */ u8 side;
    /* 0x05 */ u8 face;
    /* 0x06 */ u8 symbol;
    /* 0x07 */ char unk_07[1];
    /* 0x08 */ s16 forcedSymbol;
    /* 0x0A */ s16 stateTimer;
    /* 0x0C */ s16 state;
    /* 0x0E */ char unk_0E[2];
    /* 0x10 */ f32 velY;
    /* 0x14 */ f32 spinSpeed;
    /* 0x18 */ f32 spinAccel;
    /* 0x1C */ f32 maxSpin;
    /* 0x20 */ s32 soundId;
    /* 0x24 */ Vec pos;
    /* 0x30 */ Vec rot;
} SlotSynchReel; // sizeof 0x3C

typedef struct SlotSynchVtxGroup {
    /* 0x00 */ u16 index[0x48];
    /* 0x90 */ s16 y;
    /* 0x92 */ s16 count;
} SlotSynchVtxGroup; // sizeof 0x94

typedef struct SlotSynchPipe {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 teamNo;
    /* 0x04 */ s16 bulging;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ f32 bulgeY;
    /* 0x0C */ f32 bulgeRange;
    /* 0x10 */ f32 bulgeAmount;
    /* 0x14 */ f32 bulgeSpeed;
    /* 0x18 */ s16 count;
    /* 0x1A */ char unk_1A[2];
    /* 0x1C */ SlotSynchVtxGroup *groups;
} SlotSynchPipe; // sizeof 0x20

void *HuMemAllocTag(s32 size, s16 tag);
extern SlotSynchReel *slotSynch_Reels;
extern SlotSynchPipe *slotSynch_Pipes;

typedef struct SlotSynchPrize {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 teamNo;
    /* 0x02 */ u8 scored;
    /* 0x03 */ u8 noBurst;
    /* 0x04 */ s16 model[4];
    /* 0x0C */ s16 anim[4][3];
    /* 0x24 */ s16 shadow;
    /* 0x26 */ s16 kind;
    /* 0x28 */ s16 state;
    /* 0x2A */ s16 timer;
    /* 0x2C */ f32 vy;
    /* 0x30 */ f32 speed;
    /* 0x34 */ Vec pos;
    /* 0x40 */ Vec rot;
    /* 0x4C */ Vec scale;
} SlotSynchPrize; // sizeof 0x58

extern SlotSynchPrize *slotSynch_Prizes;

typedef struct SlotSynchPrizeObj {
    char pad0[0x14];
    s32 unk14;
} SlotSynchPrizeObj;
extern SlotSynchPrizeObj *slotSynch_PrizeObj;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;
extern u8 D_800D2008_main;

f32 slotSynch_AngleApproach(f32, f32, f32);
f32 slotSynch_AngleLerp(f32 a, f32 b, f32 c);

typedef union SlotSynchColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} SlotSynchColor;

void slotSynch_MainUpdate(omObjData *);
void slotSynch_InitScores(void);
void slotSynch_InitPrizes(void);
void slotSynch_StageInit(void);
typedef struct SlotSynchSpark {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ RGBA color;
    /* 0x08 */ f32 frame;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
} SlotSynchSpark;

void slotSynch_InitFx(void);
void slotSynch_CreateTeams(void);
void slotSynch_InitCamera(void);
extern s32 slotSynch_Flag10Set;

typedef struct SlotSynchBuffer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 group;
    /* 0x06 */ u16 count;
    /* 0x08 */ void *data;
} SlotSynchBuffer; // sizeof 0xC
extern SlotSynchBuffer slotSynch_Icons;

extern omObjData *slotSynch_MainObj;
extern s32 slotSynch_FrameCount;
extern s32 slotSynch_StateTimer;
extern s32 slotSynch_TimeLeft;
extern s32 slotSynch_State;
extern s32 slotSynch_ResultTime;
extern s16 slotSynch_UnusedNo;
extern s16 *slotSynch_SprIds;
extern MgFlowData slotSynch_PlayerConfig;
void slotSynch_MainInit(omObjData *obj);

extern Vec slotSynch_PipePosTbl[];

typedef struct SlotSynchLamp {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ char prio[2];
    /* 0x04 */ u16 timer;
    /* 0x06 */ u8 symbol;
    /* 0x07 */ u8 team;
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 moved;
    /* 0x0A */ u8 frame;
    /* 0x0B */ u8 delay;
    /* 0x0C */ u16 duration;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ f32 height;
    /* 0x14 */ Vec2f basePos;
    /* 0x1C */ Vec2f prevPos;
    /* 0x24 */ Vec2f pos;
} SlotSynchLamp; // sizeof 0x2C

void slotSynch_UpdateReels(omObjData *);
extern Vec slotSynch_PlayerPosTbl[];
extern s16 slotSynch_ReelTypeTbl[];

f32 fabsf(f32);

void slotSynch_SprPosSet(s16, s16, f32, f32);
void slotSynch_UpdateIcons(void);
void slotSynch_TeamVibrate(s32 teamNo, s32 kind);
extern f32 slotSynch_HeadHeightTbl[];
typedef struct SlotBodyData {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
} SlotBodyData;

typedef struct SlotSynchData {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} SlotSynchData; // sizeof 0xB4
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, s32, f32, f32, f32, f32);
void slotSynch_PanelsUpdate(void);
extern s16 slotSynch_PanelPrioTbl[];
s32 slotSynch_SprFileLoad(s32 file);

extern s32 slotSynch_PrizeModelTbl[];
extern s32 slotSynch_PrizeLandMotionTbl[];
extern s32 slotSynch_PrizeRunMotionTbl[];
s16 slotSynch_MotionLoad(s32 id);
void slotSynch_UpdatePrizes(void);

void slotSynch_CpuControl(omObjData *);
void CharVoicePlayPanPlayer(s32, s32, s16);
void MgPlayerMain(omObjData *);
s32 slotSynch_ReelIsStopped(s16);
extern s32 slotSynch_WinFaceTbl[];
extern s32 slotSynch_LoseFaceTbl[];

s16 slotSynch_FaceSymbolGet(s16, s16);

// Overlay entry point: set up the camera and lights, reset the game state and add the main object.
void slotSynch_OvlEntry(void) {
    s32 camIndex;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 30.0f, 80.0f, 4000.0f);
    D_800EC280_minigame = 0;
    D_800EBE28_minigame = 0;
    D_800EC1B8_minigame = 0;
    slotSynch_TimeLeft = 900;
    slotSynch_StateTimer = 0;
    slotSynch_FrameCount = 0;
    slotSynch_State = 0;
    slotSynch_ResultTime = 0;
    slotSynch_UnusedNo = -1;
    slotSynch_SprIds = HuMemAllocTag(0x40, 31000);
    slotSynch_MainObj = omAddObj(0x20, 0, 0, -1, slotSynch_MainInit);
    memset(&slotSynch_PlayerConfig, 0, 0x28);
    slotSynch_PlayerConfig.type = 4;
    MgFlowInit(&slotSynch_PlayerConfig);
}

// Create the prizes, the stage, the scores, the effects, the players and the camera, then fade in.
void slotSynch_MainInit(omObjData *obj) {
    obj->func = slotSynch_MainUpdate;
    slotSynch_InitScores();
    slotSynch_InitPrizes();
    slotSynch_StageInit();
    slotSynch_InitFx();
    slotSynch_CreateTeams();
    slotSynch_InitCamera();
    // slotSynch_Flag10Set is never read
    if (_CheckFlag(10)) {
        slotSynch_Flag10Set = 1;
    }
    WipeCreateIn(0xFF, 16);
}

void MgFlowStateSet(s32);
void GMesTimerValueSet(s16);
void GMesTimerEnd(void);
void HuAudFXStopAll(void);
s16 slotSynch_TeamStateGet(s16);
void slotSynch_ExitOverlay(void);
void slotSynch_CheckExitRequest(omObjData *);
void slotSynch_KillPrizes(void);

// The game's sequence: start message, 30 second game, waiting for the last prizes, result and fade out.
void slotSynch_MainUpdate(omObjData *obj) {
    SlotSynchTeam *team1 = &slotSynch_Teams[0];
    SlotSynchTeam *team2 = &slotSynch_Teams[1];

    switch (slotSynch_State) {
        case 0:
            if (WipeStatGet() == 0) {
                GMesCreate(5);
                HuAudFXPlay(0xE);
                slotSynch_State++;
                slotSynch_StateTimer = 0;
            }
            break;
        case 1:
            if (slotSynch_StateTimer == 30) {
                HuAudSeqPlay(0x2E);
            }
            if (GMesStatGet() == 0) {
                GMesCreate(0x1A, (slotSynch_TimeLeft + 29) / 30, 0x9C, 0x20);
                MgFlowStateSet(2);
                slotSynch_State++;
            }
            break;
        case 2:
            GMesTimerValueSet((slotSynch_TimeLeft-- + 28) / 30);
            if (slotSynch_TimeLeft <= 0) {
                HuAudFXStopAll();
                GMesTimerEnd();
                GMesCreate(0x10);
                MgFlowStateSet(3);
                HuAudSeqFadeOut(120);
                slotSynch_TimeLeft = 0;
                slotSynch_StateTimer = 0;
                slotSynch_State++;
            }
            break;
        case 3:
            if (GMesStatGet() == 0 && slotSynch_TeamStateGet(0) == 0 && slotSynch_TeamStateGet(1) == 0) {
                MgFlowStateSet(4);
                slotSynch_KillPrizes();
                slotSynch_StateTimer = 0;
                slotSynch_State++;
            }
            break;
        case 4:
            if (slotSynch_StateTimer >= 15) {
                if ((s16)team1->score > (s16)team2->score) {
                    GMesCreate(0x1E, team1->a->chr, team1->b->chr);
                    GwPlayer[team1->a->player].bonusCoin += 10;
                    GwPlayer[team1->b->player].bonusCoin += 10;
                    team1->a->endPose = team1->b->endPose = 0;
                    team2->a->endPose = team2->b->endPose = 1;
                    HuAudSeqPlay(0x66);
                    slotSynch_ResultTime = 140;
                } else if ((s16)team1->score < (s16)team2->score) {
                    GMesCreate(0x1E, team2->a->chr, team2->b->chr);
                    GwPlayer[team2->a->player].bonusCoin += 10;
                    GwPlayer[team2->b->player].bonusCoin += 10;
                    team1->a->endPose = team1->b->endPose = 1;
                    team2->a->endPose = team2->b->endPose = 0;
                    HuAudSeqPlay(0x66);
                    slotSynch_ResultTime = 140;
                } else {
                    GMesCreate(0x20);
                    team1->a->endPose = team1->b->endPose = 1;
                    team2->a->endPose = team2->b->endPose = 1;
                    HuAudSeqPlay(0x6C);
                    slotSynch_ResultTime = 144;
                }
                slotSynch_StateTimer = 0;
                slotSynch_State++;
            }
            break;
        case 5:
            if (GMesStatGet() == 0) {
                slotSynch_StateTimer = 0;
                slotSynch_State++;
            }
            break;
        case 6:
            if (slotSynch_StateTimer >= 15) {
                WipeCreateOut(0, 16);
                HuAudSeqFadeOut(16);
                HuAudFXFadeOutAll(16);
                slotSynch_StateTimer = 0;
                slotSynch_State++;
            }
            break;
        default:
            if (WipeStatGet() == 0) {
                obj->func = (omObjFunc)slotSynch_ExitOverlay;
            }
            break;
    }
    slotSynch_CheckExitRequest(obj);
    slotSynch_FrameCount++;
    slotSynch_StateTimer++;
}

extern s32 slotSynch_ExitTimer;
extern u16 D_800D530C_main;

// Leave the overlay.
void slotSynch_ExitOverlay(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

// Fade out and switch to the exit function when D_800D530C_main is 1.
void slotSynch_CheckExitRequest(omObjData *obj) {
    if (slotSynch_ExitTimer != 0) {
        if (slotSynch_ExitTimer == 1) {
            obj->func = slotSynch_ExitOverlay;
        }
        slotSynch_ExitTimer--;
    } else if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        slotSynch_ExitTimer = 16;
        WipeCreateOut(0, slotSynch_ExitTimer);
        HuAudSeqFadeOut(slotSynch_ExitTimer);
        HuAudFXFadeOutAll(slotSynch_ExitTimer);
    }
}

typedef struct SlotPlayerWork {
    /* 0x00 */ s16 reelNo;
    /* 0x02 */ s16 teamNo;
    /* 0x04 */ s16 endPose;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 cpuTimer;
    /* 0x0C */ f32 prevX;
    /* 0x10 */ f32 prevY;
    /* 0x14 */ f32 prevZ;
    /* 0x18 */ s32 winVoice;
    /* 0x1C */ s16 player;
    /* 0x1E */ s16 pad;
    /* 0x20 */ s16 chr;
    /* 0x22 */ s16 com;
    /* 0x24 */ s16 dif;
    /* 0x26 */ s16 lastSymbol;
    /* 0x28 */ s16 cpuMiss;
    /* 0x2A */ s16 cpuDelay;
    /* 0x2C */ s16 cpuTarget;
} SlotPlayerWork;
u32 slotSynch_PtrGet(omObjData *);

extern SlotPlayerWork *slotSynch_Players;
extern s32 slotSynch_PlayerOrderTbl[];
extern s16 slotSynch_RandomTeamTbl[][2][2];
extern s16 slotSynch_PlayerPrioTbl[];
void slotSynch_PlayerInit(omObjData *);
void slotSynch_TeamUpdate(omObjData *);
void slotSynch_CreateScore(s16 id, s16 chrA, s16 chrB, s16 score);
void slotSynch_PtrSet(omObjData *obj, u32 value);
void MgPhysicsInit(void);

// Split the players into two pairs (at random if the groups are not two and two), and create their objects and score displays.
void slotSynch_CreateTeams(void) {
    s32 order[2][2];
    SlotSynchTeam *team;
    SlotPlayerWork *work;
    omObjData *obj;
    s32 bad;
    s32 count1;
    s32 count0;
    s32 j;
    s32 tmp;
    s32 i;
    s32 group;
    s32 idx;

    team = slotSynch_Teams = HuMemAllocTag(sizeof(SlotSynchTeam) * 2, 31000);
    slotSynch_Players = HuMemAllocTag(sizeof(SlotPlayerWork) * 4, 31000);
    memset(slotSynch_Players, 0, sizeof(SlotPlayerWork) * 4);
    bad = 0;
    count1 = 0;
    count0 = 0;
    for (i = 0; i < 4; i++) {
        group = GwPlayer[slotSynch_PlayerOrderTbl[i]].group;
        switch (group) {
            case 0:
                if (count0 < 2) {
                    order[group][count0] = slotSynch_PlayerOrderTbl[i];
                    count0++;
                } else {
                    bad = 1;
                }
                break;
            case 1:
                if (count1 < 2) {
                    order[group][count1] = slotSynch_PlayerOrderTbl[i];
                    count1++;
                } else {
                    bad = 1;
                }
                break;
            default:
                bad = 1;
                break;
        }
        if (bad) {
            break;
        }
    }
    if (bad) {
        group = rand8() & 3;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                order[i][j] = slotSynch_RandomTeamTbl[group][i][j];
            }
        }
    } else {
        if (rand8() & 1) {
            tmp = order[0][0];
            order[0][0] = order[0][1];
            order[0][1] = tmp;
        }
        if (rand8() & 1) {
            tmp = order[1][0];
            order[1][0] = order[1][1];
            order[1][1] = tmp;
        }
    }
    MgShadowTypeSet(1);
    MgPhysicsInit();
    for (i = 0; i < 2; i++, team++) {
        slotSynch_PtrSet(omAddObj(i + 0x10, 0, 0, -1, slotSynch_TeamUpdate), (u32)team);
        team->teamNo = i;
        team->state = 0;
        team->timer = 0;
        team->score = 0;
        team->prizeNo = -1;
        team->result = -1;
        team->canJump = 0;
        team->cpuTarget = -1;
        for (j = 0; j < 2; j++) {
            idx = i * 2 + j;
            work = &slotSynch_Players[idx];
            work->reelNo = idx;
            work->teamNo = i;
            work->player = order[i][j];
            obj = D_800EC598_minigame[D_800EC280_minigame] = omAddObj(slotSynch_PlayerPrioTbl[work->reelNo], 9, 60, -1, slotSynch_PlayerInit);
            D_800EC280_minigame++;
            obj->trans.x = slotSynch_PlayerPosTbl[work->reelNo].x;
            obj->trans.z = slotSynch_PlayerPosTbl[work->reelNo].z;
            if (j == 0) {
                team->objA = obj;
                team->a = (SlotSynchMember *)work;
            } else {
                team->objB = obj;
                team->b = (SlotSynchMember *)work;
            }
            slotSynch_PtrSet(obj, (u32)work);
        }
        slotSynch_CreateScore(i, GwPlayer[team->a->player].chr, GwPlayer[team->b->player].chr, 0);
    }
}

void MgPlayerHitFlagSet(omObjData *, s32, s32);
void slotSynch_PlayerUpdate(omObjData *);
extern s32 D_800A178C_main[][6];
extern s32 slotSynch_WinVoiceBaseTbl[];
extern s32 slotSynch_WinMotionTbl[];

// Create a player's model, motions and work.
void slotSynch_PlayerInit(omObjData *obj) {
    SlotPlayerWork *work;
    func_800E1BA8_minigame_ObjData *data;
    s32 *p;
    s32 *q;
    s32 r;
    s16 chr;
    s16 player;
    s32 m0;
    s32 m2;

    work = (SlotPlayerWork *)slotSynch_PtrGet(obj);
    player = work->player;
    chr = GwPlayer[player].chr;
    work->chr = chr;
    work->pad = GwPlayer[player].pad;
    work->com = GwPlayer[player].stat & 1;
    work->dif = GwPlayer[player].cpu_difficulty;
    work->lastSymbol = 0;
    work->cpuMiss = 0;
    work->cpuDelay = 0;
    work->cpuTarget = -1;
    m0 = D_800A178C_main[chr][0];
    m2 = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, m0, m2, player, 0x2A9, 0x299);
    data = obj->data;
    data->unk50 &= ~1;
    *(s32 *)data->unkEC = 0;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0x33), 1, 0x3C);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x3A), 1, 0x3C);
    if (chr != 5) {
        r = rand8() & 1;
        q = slotSynch_WinMotionTbl;
        p = &q[r];
        MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, (s16)*p), 1, 0x78);
        work->winVoice = slotSynch_WinVoiceBaseTbl[chr] | *p;
    } else {
        MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, (s16)slotSynch_WinMotionTbl[1]), 1, 0x78);
        work->winVoice = slotSynch_WinVoiceBaseTbl[chr] | slotSynch_WinMotionTbl[1];
    }
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, (s16)slotSynch_WinMotionTbl[2]), 1, 0x78);
    MgPlayerMotionSet(obj, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    work->endPose = -1;
    work->cpuTimer = 0;
    work->unk08 = 0;
    work->prevX = work->prevY = work->prevZ = 0.0f;
    obj->func = slotSynch_PlayerUpdate;
}

s16 slotSynch_ReelSymbolGet(s16);
void slotSynch_StartReel(s16);
void slotSynch_HideReel(s16);
void slotSynch_BounceIcons(u8 symbol, u8 team);
s16 slotSynch_CreatePrize(s16 teamNo, s16 kind);
s32 slotSynch_PrizeIsDone(s16);
void slotSynch_ScoreSet(s16 teamNo, s16 score);

// One team's turn: spin both reels, wait for both to stop, compare them and send out a prize.
void slotSynch_TeamUpdate(omObjData *obj) {
    SlotSynchTeam *team = (SlotSynchTeam *)slotSynch_PtrGet(obj);
    SlotSynchReel *reel;
    SlotBodyData *bodyA;
    SlotBodyData *bodyB;
    s16 faceA;
    s16 faceB;

    switch (team->state) {
        case 0:
            if (MgFlowStateGet() == 2) {
                slotSynch_StartReel(team->a->reelNo);
                slotSynch_StartReel(team->b->reelNo);
                reel = &slotSynch_Reels[team->a->reelNo];
                if (reel->soundId != -1) {
                    HuAudFXStop((s16)reel->soundId);
                    reel->soundId = -1;
                }
                reel->soundId = HuAudFXPlay(team->teamNo == 0 ? 0x38F : 0x395);
                team->timer = 0;
                team->state = 1;
            } else if (MgFlowStateGet() == 3 || MgFlowStateGet() == 4) {
                slotSynch_HideReel(team->a->reelNo);
                slotSynch_HideReel(team->b->reelNo);
            }
            break;
        case 1:
            if (MgFlowStateGet() != 2) {
                team->canJump = 0;
                team->timer = 0;
                team->state = 0;
            }
            if (team->timer >= 30) {
                team->canJump = 1;
                team->timer = 0;
                team->state = 2;
            }
            break;
        case 2:
            if ((s16)slotSynch_ReelIsStopped(team->a->reelNo) != 0 && (s16)slotSynch_ReelIsStopped(team->b->reelNo) != 0) {
                if (MgFlowStateGet() == 2) {
                    reel = &slotSynch_Reels[team->a->reelNo];
                    if (reel->soundId != -1) {
                        HuAudFXStop((s16)reel->soundId);
                        reel->soundId = -1;
                    }
                }
                team->canJump = 0;
                faceA = slotSynch_ReelSymbolGet(team->a->reelNo);
                faceB = slotSynch_ReelSymbolGet(team->b->reelNo);
                if (MgFlowStateGet() == 3) {
                    slotSynch_HideReel(team->a->reelNo);
                    slotSynch_HideReel(team->b->reelNo);
                }
                if (faceA == faceB) {
                    team->result = faceA;
                } else {
                    team->result = 4;
                }
                team->prizeNo = slotSynch_CreatePrize(team->teamNo, team->result);
                team->timer = 0;
                team->state = 3;
            } else if (MgFlowStateGet() != 2) {
                team->canJump = 0;
                bodyA = team->objA->data;
                bodyB = team->objB->data;
                if (bodyA->velY == 1000.0f && bodyB->velY == 1000.0f) {
                    if (MgFlowStateGet() == 3) {
                        slotSynch_HideReel(team->a->reelNo);
                        slotSynch_HideReel(team->b->reelNo);
                    }
                    team->timer = 0;
                    team->state = 0;
                }
            }
            break;
        case 3:
            if ((s16)slotSynch_PrizeIsDone(team->prizeNo) != 0) {
                if (team->result != 4) {
                    slotSynch_BounceIcons(team->result, team->teamNo);
                }
                if (team->result != 3 && team->result != 4) {
                    MgPlayerMotionSet(team->objA, 0x26);
                    MgPlayerMotionSet(team->objB, 0x26);
                } else {
                    MgPlayerMotionSet(team->objA, 0x27);
                    MgPlayerMotionSet(team->objB, 0x27);
                }
                team->timer = 0;
                team->state = 4;
            }
            break;
        case 4:
            if (team->timer >= 30.0f) {
                MgPlayerMotionSet(team->objA, 0);
                MgPlayerMotionSet(team->objB, 0);
                team->timer = 0;
                team->state = 0;
            }
            break;
    }
    team->timer++;
    if ((s16)team->score >= 100) {
        team->score = 99;
    } else if ((s16)team->score < 0) {
        team->score = 0;
    }
    slotSynch_ScoreSet(team->teamNo, team->score);
}

// Add to a team's score.
void slotSynch_ScoreAdd(s16 teamNo, s32 points) {
    SlotSynchTeam *team = &slotSynch_Teams[teamNo];

    team->score += points;
}

// A team's current state.
s16 slotSynch_TeamStateGet(s16 teamNo) {
    SlotSynchTeam *team = &slotSynch_Teams[teamNo];

    return team->state;
}

// Rumble both partners' controllers with one of six patterns.
void slotSynch_TeamVibrate(s32 teamNo, s32 kind) {
    SlotSynchTeam *team = &slotSynch_Teams[(s16)teamNo];

    switch ((s16)kind) {
        case 1:
            omVibrate(team->a->player, 5, 0, 5);
            omVibrate(team->b->player, 5, 0, 5);
            break;
        case 2:
            omVibrate(team->a->player, 2, 3, 10);
            omVibrate(team->b->player, 2, 3, 10);
            break;
        case 3:
            omVibrate(team->a->player, 10, 0, 10);
            omVibrate(team->b->player, 10, 0, 10);
            break;
        case 4:
            omVibrate(team->a->player, 2, 2, 20);
            omVibrate(team->b->player, 2, 2, 20);
            break;
        case 5:
            omVibrate(team->a->player, 20, 0, 20);
            omVibrate(team->b->player, 20, 0, 20);
            break;
        default:
            omVibrate(team->a->player, 30, 0, 30);
            omVibrate(team->b->player, 30, 0, 30);
            break;
    }
}

// Move a player. Only jumping is read, and only while the player's own reel is spinning.
void slotSynch_PlayerUpdate(omObjData *obj) {
    s16 spinning = 1;
    SlotPlayerWork *work = (SlotPlayerWork *)slotSynch_PtrGet(obj);
    SlotSynchTeam *team = &slotSynch_Teams[work->teamNo];
    u16 held;
    u16 pressed;
    s16 stickX;
    s16 stickY;

    if (work->com != 0) {
        slotSynch_CpuControl(obj);
    }
    if (work->endPose != -1) {
        switch (work->endPose) {
            case 0:
                MgPlayerMotionSet(obj, 0xD);
                HuCharTexAnimLoad(obj->model[0], 2, work->chr, slotSynch_WinFaceTbl[work->chr]);
                CharVoicePlayPanPlayer(work->winVoice, -1, work->player);
                break;
            case 1:
                MgPlayerMotionSet(obj, 0xE);
                HuCharTexAnimLoad(obj->model[0], 2, work->chr, slotSynch_LoseFaceTbl[work->chr]);
                break;
        }
        work->endPose = -1;
    }
    work->prevX = obj->trans.x;
    work->prevY = obj->trans.y;
    work->prevZ = obj->trans.z;
    if ((s16)slotSynch_ReelIsStopped(work->reelNo) != 0) {
        spinning = 0;
    }
    if (team->canJump == 0 || spinning == 0) {
        held = D_800CDA7C_main[work->pad];
        pressed = D_800D5558_main[work->pad];
        D_800CDA7C_main[work->pad] = 0;
        D_800D5558_main[work->pad] = 0;
    } else {
        pressed = 0;
        held = 0;
    }
    stickX = D_800CBB6E_main[work->pad];
    stickY = D_800D20A1_main[work->pad];
    D_800CBB6E_main[work->pad] = 0;
    D_800D20A1_main[work->pad] = 0;
    MgPlayerMain(obj);
    D_800CBB6E_main[work->pad] = stickX;
    D_800D20A1_main[work->pad] = stickY;
    if (team->canJump == 0) {
        D_800CDA7C_main[work->pad] = held;
        D_800D5558_main[work->pad] = pressed;
    }
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 0.0f, obj->trans.z);
    work->cpuTimer++;
}

extern s16 slotSynch_CpuSymbolTbl[];
extern s16 slotSynch_CpuLookAheadTbl[];
s16 slotSynch_ReelSymbolPredict(s16, s16);
void slotSynch_ReelForceSymbol(s16, s16);

// Computer player: pick a symbol to aim for and jump when the reel is about to show it.
void slotSynch_CpuControl(omObjData *obj) {
    SlotPlayerWork *work = (SlotPlayerWork *)slotSynch_PtrGet(obj);
    SlotSynchTeam *team = &slotSynch_Teams[work->teamNo];
    SlotPlayerWork *partner;
    s16 step;
    s16 face;
    s16 mine;
    s16 other;

    if ((SlotPlayerWork *)team->a == work) {
        partner = (SlotPlayerWork *)team->b;
    } else {
        partner = (SlotPlayerWork *)team->a;
    }
    D_800CDA7C_main[work->pad] = 0;
    D_800D5558_main[work->pad] = 0;
    step = slotSynch_CpuLookAheadTbl[work->chr];
    switch (team->state) {
        case 0:
            if (work->cpuTarget == -1) {
                if (partner->com == 0) {
                    work->cpuDelay = 150;
                    work->cpuTarget = slotSynch_CpuSymbolTbl[rand8() % 3];
                } else {
                    if (rand8() % 100 < work->dif * 15 + 60) {
                        work->cpuMiss = 0;
                    } else {
                        work->cpuMiss = 1;
                    }
                    work->cpuDelay = rand8() % 30 + 75 - work->dif * 12;
                    if (team->cpuTarget == -1) {
                        face = rand8() % 100 * (1.0f - work->dif * 0.075f);
                        team->cpuTarget = work->cpuTarget = slotSynch_CpuSymbolTbl[(s16)(face / 25)];
                    } else {
                        work->cpuTarget = team->cpuTarget;
                        if (abs(work->cpuDelay - partner->cpuDelay) < 9.0f) {
                            if (work->cpuDelay > partner->cpuDelay) {
                                work->cpuDelay = work->cpuDelay + 9.0f;
                            } else {
                                work->cpuDelay = work->cpuDelay - 9.0f;
                            }
                        }
                    }
                }
            }
            break;
        case 1:
            work->cpuTimer = 0;
            break;
        case 2:
            if ((s16)slotSynch_ReelIsStopped(work->reelNo) == 0) {
                slotSynch_ReelSymbolGet(work->reelNo);
                if (work->cpuTimer > work->cpuDelay) {
                    if (work->cpuMiss == 0) {
                        face = slotSynch_ReelSymbolPredict(work->reelNo, step);
                        if (face == work->cpuTarget) {
                            slotSynch_ReelForceSymbol(work->reelNo, face);
                            D_800D5558_main[work->pad] |= 0x8000;
                        }
                    } else {
                        face = slotSynch_ReelSymbolPredict(work->reelNo, step);
                        if (face != work->cpuTarget) {
                            D_800D5558_main[work->pad] |= 0x8000;
                        }
                    }
                } else if (partner->com == 0 && (s16)slotSynch_ReelIsStopped(partner->reelNo) != 0) {
                    work->cpuTimer = 0;
                    mine = slotSynch_ReelSymbolPredict(work->reelNo, step);
                    other = slotSynch_ReelSymbolGet(partner->reelNo);
                    if (mine == other) {
                        slotSynch_ReelForceSymbol(work->reelNo, slotSynch_ReelSymbolGet(partner->reelNo));
                        D_800D5558_main[work->pad] |= 0x8000;
                    }
                }
            }
            work->lastSymbol = slotSynch_ReelSymbolGet(work->reelNo);
            break;
        case 3:
            if (work->cpuTarget != -1) {
                work->cpuMiss = 0;
                work->cpuDelay = 0;
                team->cpuTarget = work->cpuTarget = -1;
            }
            break;
    }
}

typedef struct SlotSynchPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 symbol;
} SlotSynchPoint; // sizeof 0x06

extern SlotSynchPoint slotSynch_LeftIconTbl[];
extern SlotSynchPoint slotSynch_RightIconTbl[];
void slotSynch_InitPipes(void);
s16 slotSynch_AddIcon(f32 x, f32 y, u8 symbol, u8 team, u16 prio);
void slotSynch_PanelsInit(omObjData *obj);

// Create the icons, the reels, the pipes, the panels and the camera object.
void slotSynch_StageInit(void) {
    s16 i;
    s16 count;
    u16 id = 0xFFFF;

    slotSynch_InitIcons();
    slotSynch_InitReels();
    slotSynch_InitPipes();
    slotSynch_PanelPrioTbl[0] = id;
    id--;
    slotSynch_PanelPrioTbl[1] = id;
    id--;
    count = 12;
    for (i = 0; i < count; i++) {
        slotSynch_AddIcon(slotSynch_LeftIconTbl[i].x, slotSynch_LeftIconTbl[i].y, slotSynch_LeftIconTbl[i].symbol, 0, id);
        id--;
    }
    count = 12;
    for (i = 0; i < count; i++) {
        slotSynch_AddIcon(slotSynch_RightIconTbl[i].x, slotSynch_RightIconTbl[i].y, slotSynch_RightIconTbl[i].symbol, 1, id);
        id--;
    }
    slotSynch_PanelPrioTbl[2] = id;
    id--;
    slotSynch_PanelPrioTbl[3] = id;
    slotSynch_CreateIconSprites();
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(29, 16, 0, -1, slotSynch_PanelsInit);
    MgStageObjSet(0);
}

// Create the four panel sprites.
void slotSynch_PanelsInit(omObjData *obj) {
    SlotSynchData *data;
    s16 group;

    obj->data = data = HuMemAllocTag(sizeof(SlotSynchData), 31000);
    memset(data, 0, sizeof(SlotSynchData));
    data->unk03 = 1;
    data->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 10.0f);
    MgObjBoxSet(obj, 0, -2000.0f, -2000.0f, 2000.0f, 2000.0f);
    group = HuSprGrpCreate(4, 0);
    slotSynch_SprIds[3] = slotSynch_SprFileLoad(0x350007);
    HuSprResSet(group, 0, slotSynch_SprIds[3], 0);
    HuSprPosSet(group, 0, 0, 0);
    HuSprAnmModeSet(group, 0, 0);
    HuSprImageSet(group, 0, 0);
    HuSprAttrSet(group, 0, 0x580C);
    HuSprPriSet(group, 0, slotSynch_PanelPrioTbl[0]);
    slotSynch_SprIds[8] = slotSynch_SprFileLoad(0x350008);
    HuSprResSet(group, 1, slotSynch_SprIds[8], 0);
    HuSprPosSet(group, 1, 0, 0x54);
    HuSprAnmModeSet(group, 1, 0);
    HuSprImageSet(group, 1, 0);
    HuSprAttrSet(group, 1, 0x580C);
    HuSprPriSet(group, 1, slotSynch_PanelPrioTbl[1]);
    slotSynch_SprIds[9] = slotSynch_SprFileLoad(0x350009);
    HuSprResSet(group, 2, slotSynch_SprIds[9], 0);
    HuSprPosSet(group, 2, 0xA0, 0);
    HuSprAnmModeSet(group, 2, 0);
    HuSprImageSet(group, 2, 0);
    HuSprAttrSet(group, 2, 0x580C);
    HuSprPriSet(group, 2, slotSynch_PanelPrioTbl[2]);
    slotSynch_SprIds[0] = slotSynch_SprFileLoad(0x35000A);
    HuSprResSet(group, 3, slotSynch_SprIds[0], 0);
    HuSprPosSet(group, 3, 0, 0x8A);
    HuSprAnmModeSet(group, 3, 0);
    HuSprImageSet(group, 3, 0);
    HuSprAttrSet(group, 3, 0x580C);
    HuSprPriSet(group, 3, slotSynch_PanelPrioTbl[3]);
    obj->func = (void (*)(omObjData *))slotSynch_PanelsUpdate;
}

// Does nothing.
void slotSynch_PanelsUpdate(void) {
}

// Allocate the icon list. The icons are small symbols on the panels, three rows of four in mixed order
// for each team. They bounce when the team matches that symbol.
void slotSynch_InitIcons(void) {
    memset(&slotSynch_Icons, 0, sizeof(SlotSynchBuffer));
    slotSynch_Icons.count = 0;
    slotSynch_Icons.data = HuMemAllocTag(0x420, 31000);
    memset(slotSynch_Icons.data, 0, 0x420);
    slotSynch_Icons.obj = omAddObj(0x1C, 0, 0, -1, NULL);
}

typedef struct SlotSynchEntry {
    /* 0x00 */ s16 index;
    /* 0x02 */ u16 prio;
    /* 0x04 */ char timer[2];
    /* 0x06 */ u8 symbol;
    /* 0x07 */ u8 team;
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 moved;
    /* 0x0A */ u8 frame;
    /* 0x0B */ u8 delay;
    /* 0x0C */ s16 duration;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ s32 height;
    /* 0x14 */ f32 x;
    /* 0x18 */ f32 y;
    /* 0x1C */ f32 startX;
    /* 0x20 */ f32 startY;
    /* 0x24 */ f32 targetX;
    /* 0x28 */ f32 targetY;
} SlotSynchEntry; // sizeof 0x2C

// Add a symbol icon at a position. Returns its index, or -1.
s16 slotSynch_AddIcon(f32 x, f32 y, u8 symbol, u8 team, u16 prio) {
    SlotSynchEntry *entry;
    s16 index;

    if (slotSynch_Icons.obj->func != NULL || (u16)slotSynch_Icons.count >= 24) {
        return -1;
    }
    index = slotSynch_Icons.count;
    entry = &((SlotSynchEntry *)slotSynch_Icons.data)[index];
    entry->index = index;
    entry->symbol = symbol;
    entry->team = team;
    entry->prio = prio;
    entry->startX = entry->x = entry->targetX = x;
    entry->startY = entry->y = entry->targetY = y;
    entry->state = 0;
    entry->frame = 0;
    entry->moved = 0;
    entry->delay = 0;
    entry->duration = 0;
    entry->height = 0;
    slotSynch_Icons.count++;
    return index;
}

// Create the sprites of the listed icons.
void slotSynch_CreateIconSprites(void) {
    s16 sprites[4];
    SlotSynchEntry *entry;
    s16 group;
    s16 i;

    sprites[0] = slotSynch_SprIds[4] = slotSynch_SprFileLoad(0x350003);
    sprites[1] = slotSynch_SprIds[5] = slotSynch_SprFileLoad(0x350005);
    sprites[2] = slotSynch_SprIds[6] = slotSynch_SprFileLoad(0x350004);
    sprites[3] = slotSynch_SprIds[7] = slotSynch_SprFileLoad(0x350006);
    group = slotSynch_Icons.group = HuSprGrpCreate(slotSynch_Icons.count, 0);
    entry = slotSynch_Icons.data;
    for (i = 0; i < slotSynch_Icons.count; i++, entry++) {
        HuSprScaleSet(group, entry->index, 0.75f, 0.75f);
        HuSprResSet(group, entry->index, sprites[entry->symbol], 0);
        slotSynch_SprPosSet(group, entry->index, entry->targetX, entry->targetY);
        HuSprAnmModeSet(group, entry->index, 0);
        HuSprImageSet(group, entry->index, 0);
        HuSprAttrSet(group, entry->index, 0x4000580C);
        HuSprPriSet(group, entry->index, entry->prio);
    }
    slotSynch_Icons.obj->func = (void *)slotSynch_UpdateIcons;
}

// Make the bouncing icons hop and flip, then settle back.
void slotSynch_UpdateIcons(void) {
    SlotSynchLamp *icon = slotSynch_Icons.data;
    s16 i;
    f32 wave;

    for (i = 0; i < slotSynch_Icons.count; i++, icon++) {
        icon->prevPos.x = icon->pos.x;
        icon->prevPos.y = icon->pos.y;
        switch (icon->state) {

            case 1:
                if (icon->delay != 0) {
                    icon->delay--;
                    icon->timer = 0;
                } else {
                    if (icon->frame & 0x80) {
                        icon->frame++;
                        if ((icon->frame & 0x7F) >= 2) {
                            icon->frame = 2;
                        }
                    } else {
                        icon->frame--;
                        if ((icon->frame & 0x7F) == 0) {
                            icon->frame = 0x80;
                        }
                    }
                    HuSprImageSet(slotSynch_Icons.group, icon->sprite, (s16)(icon->frame & 2));
                    wave = sindf(icon->timer * 25);
                    icon->pos.x = icon->basePos.x;
                    icon->pos.y = icon->basePos.y - fabs(wave) * icon->height;
                    icon->moved = 1;
                    if (icon->timer >= icon->duration) {
                        icon->timer = 0;
                        icon->state++;
                    }
                }
                break;
            case 2:
                if (icon->pos.y < icon->basePos.y - 1.0f) {
                    if (icon->frame & 0x80) {
                        icon->frame++;
                        if ((icon->frame & 0x7F) >= 2) {
                            icon->frame = 2;
                        }
                    } else {
                        icon->frame--;
                        if ((icon->frame & 0x7F) == 0) {
                            icon->frame = 0x80;
                        }
                    }
                    HuSprImageSet(slotSynch_Icons.group, icon->sprite, (s16)(icon->frame & 2));
                    icon->pos.y += 1.0f;
                } else {
                    HuSprImageSet(slotSynch_Icons.group, icon->sprite, 0);
                    icon->pos.y = icon->basePos.y;
                    icon->timer = 0;
                    icon->state = 0;
                }
                icon->moved = 1;
                break;
        }
        if (icon->moved != 0) {
            slotSynch_SprPosSet(slotSynch_Icons.group, icon->sprite, icon->pos.x, icon->pos.y);
            icon->moved = 0;
        }
        icon->timer++;
    }
}

// Start a team's icons of one symbol bouncing.
void slotSynch_BounceIcons(u8 symbol, u8 team) {
    SlotSynchLamp *icon = slotSynch_Icons.data;
    s16 i;

    for (i = 0; i < slotSynch_Icons.count; i++, icon++) {
        if (icon->symbol == symbol && icon->team == team && icon->state == 0) {
            icon->state = 1;
            icon->timer = 0;
            icon->frame = 0x80;
            icon->duration = (f32)(u8)(rand8() % 100) * 0.01 * 30.0 + 30.0;
            icon->delay = rand8() % 22;
            icon->height = (f32)(u8)(rand8() % 100) * 0.01 * 5.0 + 5.0;
        }
    }
}

// Create the four reel blocks.
void slotSynch_InitReels(void) {
    s16 modelB = -1;
    s16 modelA = -1;
    SlotSynchReel *reel;
    s16 i;

    reel = slotSynch_Reels = HuMemAllocTag(sizeof(SlotSynchReel) * 4, 31000);
    memset(reel, 0, sizeof(SlotSynchReel) * 4);
    for (i = 0; i < 4; i++, reel++) {
        reel->type = slotSynch_ReelTypeTbl[i];
        if (reel->type == 0) {
            if (modelA != -1) {
                reel->model = Hu3DModelLink(modelA);
            } else {
                modelA = reel->model = ModelRead3(0x350000, 0xB9);
            }
        } else {
            if (modelB != -1) {
                reel->model = Hu3DModelLink(modelB);
            } else {
                modelB = reel->model = ModelRead3(0x350001, 0xB9);
            }
        }
        reel->reelNo = i;
        reel->side = i % 2;
        reel->stateTimer = 0;
        reel->face = 0;
        reel->symbol = 0;
        reel->state = 0;
        reel->velY = 0;
        reel->forcedSymbol = -1;
        reel->spinSpeed = 0.0f;
        reel->spinAccel = 0.5f;
        reel->maxSpin = 14.0f;
        reel->soundId = -1;
        reel->pos.x = slotSynch_PlayerPosTbl[i].x;
        reel->pos.z = slotSynch_PlayerPosTbl[i].z;
        reel->pos.y = 280.0f;
        reel->rot.x = 0.0f;
        reel->rot.y = reel->rot.z = 0.0f;
    }
    omAddObj(26, 0, 0, -1, slotSynch_UpdateReels);
}

extern f32 slotSynch_FaceAngleTbl[];
extern u8 slotSynch_WhiteFxColor[];
s16 slotSynch_CheckReelHit(s16);
s16 slotSynch_FaceSymbolGet(s16, s16);
s32 slotSynch_CreateFx(Vec *, Vec *, Vec *, f32, RGBA *);

// Spin the reel blocks, let a hit block fall back and remove the blocks at the end.
void slotSynch_UpdateReels(omObjData *obj) {
    Vec pos;
    SlotSynchReel *reel = slotSynch_Reels;
    f32 angle;
    s32 i;
    s32 j;
    s32 forced;

    for (i = 0; i < 4; i++, reel++) {
        switch (reel->state) {
            case 0:
                break;
            case 1:
                reel->spinSpeed += reel->spinAccel;
                if (reel->spinSpeed >= reel->maxSpin) {
                    reel->spinSpeed = reel->maxSpin;
                    reel->state = 2;
                    reel->stateTimer = 0;
                }
                break;
            case 2:
                break;
            case 3:
                reel->pos.y += reel->velY;
                reel->velY -= 6.0;
                if (reel->pos.y <= 280.0) {
                    reel->pos.y = 280.0f;
                    reel->stateTimer = 0;
                    reel->state = 0;
                }
                break;
            case 4:
                Hu3DModelAttrChange(reel->model, 4, 4);
                pos.x = reel->pos.x;
                pos.y = reel->pos.y;
                pos.z = reel->pos.z;
                slotSynch_CreateFx(&pos, NULL, NULL, 1.0f, (RGBA *)slotSynch_WhiteFxColor);
                reel->state = 5;
                break;
            case 5:
                break;
        }
        angle = reel->rot.x + 45.0f;
        if (angle > 360.0f) {
            angle -= 360.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        }
        reel->face = angle / 90.0f;
        if (reel->face >= 4) {
            reel->face -= 4;
        }
        reel->symbol = slotSynch_FaceSymbolGet(reel->reelNo, reel->face);
        reel->rot.x += reel->spinSpeed;
        if (reel->rot.x >= 360.0f) {
            reel->rot.x -= 360.0f;
        }
        if (slotSynch_CheckReelHit(reel->reelNo) != -1 && (reel->state == 1 || reel->state == 2)) {
            HuAudFXPlayPlayerChecked(0x38E, i);
            forced = reel->forcedSymbol;
            reel->spinSpeed = 0.0f;
            if (forced == -1) {
                reel->rot.x = slotSynch_FaceAngleTbl[reel->face];
            } else {
                for (j = 0; j < 4; j++) {
                    reel->rot.x = j * 90;
                    angle = reel->rot.x + 45.0f;
                    if (angle > 360.0f) {
                        angle -= 360.0f;
                    } else if (angle < 0.0f) {
                        angle += 360.0f;
                    }
                    reel->face = angle / 90.0f;
                    if (reel->face >= 4) {
                        reel->face -= 4;
                    }
                    reel->symbol = slotSynch_FaceSymbolGet(reel->reelNo, reel->face);
                    if (reel->symbol == reel->forcedSymbol) {
                        break;
                    }
                }
            }
            reel->pos.y = 340.0f;
            reel->velY = 0.0f;
            reel->forcedSymbol = -1;
            reel->stateTimer = 0;
            reel->state = 3;
        }
        Hu3DModelPosSet(reel->model, reel->pos.x, reel->pos.y, reel->pos.z);
        Hu3DModelRotSet(reel->model, reel->rot.x, reel->rot.y, reel->rot.z);
        reel->stateTimer++;
    }
}

// Whether a player's head hit a spinning reel. If so, stop it. Returns the player or -1.
s16 slotSynch_CheckReelHit(s16 index) {
    SlotSynchReel *reel = &slotSynch_Reels[index];
    omObjData *obj;
    SlotBodyData *body;
    SlotPlayerWork *work;
    f32 height;
    s32 i;

    for (i = 0; i < 4; i++) {
        obj = D_800EC598_minigame[i];
        body = obj->data;
        work = (SlotPlayerWork *)slotSynch_PtrGet(obj);
        if (fabs(obj->trans.x - reel->pos.x) > 50.0) {
            continue;
        }
        if (fabs(obj->trans.x - reel->pos.x) > 50.0) {
            continue;
        }
        if (reel->state == 1 || reel->state == 2) {
            height = slotSynch_HeadHeightTbl[work->chr];
        } else {
            height = slotSynch_HeadHeightTbl[work->chr] + 50.0;
        }
        if (height + obj->trans.y >= reel->pos.y && height + work->prevY <= reel->pos.y) {
            obj->trans.y = reel->pos.y - slotSynch_HeadHeightTbl[work->chr] * 1.1;
            body->velY = 0.0f;
            return i;
        }
    }
    return -1;
}

typedef struct SlotSynchReelStart {
    /* 0x00 */ char unk_00[0xA];
    /* 0x0A */ s16 stateTimer;
    /* 0x0C */ s16 state;
    /* 0x0E */ char unk_0E[0xE];
    /* 0x1C */ f32 maxSpin;
} SlotSynchReelStart;
f32 slotSynch_Lerp(f32 t, f32 from, f32 to);
s32 slotSynch_ReelIsStopped(s16);

// Start a stopped reel spinning. The top speed rises as time runs out.
void slotSynch_StartReel(s16 index) {
    float timeFraction;
    SlotSynchReelStart *reel = (SlotSynchReelStart *)(&slotSynch_Reels[index]);
    if (((s16)slotSynch_ReelIsStopped(index)) != 0) {
        timeFraction = ((f32)slotSynch_TimeLeft) / 900;
        reel->maxSpin = slotSynch_Lerp(timeFraction, 30.0f, 14.0f);
        reel->state = 1;
        reel->stateTimer = 0;
    }
}

// Whether a reel is stopped.
s32 slotSynch_ReelIsStopped(s16 index) {
    SlotSynchReel *reel = &slotSynch_Reels[index];

    return reel->state == 0;
}

// Symbol on the reel's current face.
s16 slotSynch_ReelSymbolGet(s16 index) {
    SlotSynchReel *reel = &slotSynch_Reels[index];
    f32 angle = reel->rot.x;
    s16 face;

    angle += 45.0f;
    if (angle > 360.0f) {
        angle -= 360.0f;
    } else if (angle < 0.0f) {
        angle += 360.0f;
    }
    face = angle / 90.0f;
    return slotSynch_FaceSymbolGet(index, face);
}

typedef struct SlotSynchReelAngle {
    char pad0[0x14];
    f32 spinSpeed;
    char pad18[0x18];
    f32 angle;
} SlotSynchReelAngle;
s16 slotSynch_FaceSymbolGet(s16 index, s16 face);

// Symbol the reel will show after a number of frames.
s16 slotSynch_ReelSymbolPredict(s16 index, s16 step) {
    SlotSynchReelAngle *reel = (SlotSynchReelAngle *)&slotSynch_Reels[index];
    f32 scaled;
    s16 face;
    f32 angle;

    scaled = step * reel->spinSpeed;
    angle = scaled + reel->angle;
    angle += 45.0f;

    while (angle > 360.0f) {
        angle -= 360.0f;
    }
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    face = angle / 90.0f;
    return slotSynch_FaceSymbolGet(index, face);
}

extern u8 slotSynch_ReelSymbolTbl[][4];

// Symbol on one face of a reel.
s16 slotSynch_FaceSymbolGet(s16 index, s16 face) {
    SlotSynchReel *reel = &slotSynch_Reels[index];

    return slotSynch_ReelSymbolTbl[reel->type][face];
}

// Make a reel disappear.
void slotSynch_HideReel(s16 index) {
    SlotSynchReel *reel = &slotSynch_Reels[index];

    if (reel->state != 4 && reel->state != 5) {
        reel->state = 4;
        reel->stateTimer = 0;
    }
}

// Make the next hit on a reel stop it on a given symbol.
void slotSynch_ReelForceSymbol(s16 index, s16 symbol) {
    SlotSynchReel *reel = &slotSynch_Reels[index];

    reel->forcedSymbol = symbol;
}

typedef struct SlotSynchVtx {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ char unk04[0xC];
} SlotSynchVtx; // sizeof 0x10

void slotSynch_UpdatePipes(void);
void osSyncPrintf(const char *, ...);

// Create the two pipes and group their vertices into rings by height.
void slotSynch_InitPipes(void) {
    s16 ys[256];
    SlotSynchPipe *work;
    SlotSynchVtxGroup *group;
    HmfData *hmf;
    SlotSynchVtx *vtx;
    s16 tmp;
    s16 i;
    s16 j;
    s16 k;
    s16 num;

    work = slotSynch_Pipes = HuMemAllocTag(sizeof(SlotSynchPipe) * 2, 31000);
    memset(work, 0, sizeof(SlotSynchPipe) * 2);
    for (i = 0; i < 2; i++, work++) {
        work->model = ModelRead3(0x350002, 0xB9);
        Hu3DModelPosSet(work->model, slotSynch_PipePosTbl[i].x, slotSynch_PipePosTbl[i].y, slotSynch_PipePosTbl[i].z);
        Hu3DModelScaleSet(work->model, 1.0f, 0.85f, 1.0f);
        Hu3DModelVtxBufferCopy(work->model);
        hmf = HmfModelData[work->model].hmf;
        work->teamNo = i;
        work->bulging = 0;
        work->bulgeY = -75.0f;
        work->bulgeRange = 75.0f;
        work->bulgeAmount = 0.75f;
        work->bulgeSpeed = 0.0f;
        if (i == 0) {
            vtx = (SlotSynchVtx *)hmf->unk40;
            num = 0;
            for (j = 0; j < hmf->unk18; j++, vtx++) {
                for (k = 0; k < num; k++) {
                    if (ys[k] == vtx->y) {
                        break;
                    }
                }
                if (k >= num) {
                    ys[k] = vtx->y;
                    num++;
                }
                if (num >= 256) {
                    osSyncPrintf("VTX OVER!! \n");
                }
            }
            for (j = 0; j < num - 1; j++) {
                for (k = j + 1; k < num; k++) {
                    if (ys[j] < ys[k]) {
                        tmp = ys[j];
                        ys[j] = ys[k];
                        ys[k] = tmp;
                    }
                }
            }
            work->count = num;
            group = work->groups = HuMemAllocTag(num * sizeof(SlotSynchVtxGroup), 31000);
            for (j = 0; j < work->count; j++, group++) {
                group->y = ys[j];
                group->count = 0;
            }
            vtx = (SlotSynchVtx *)hmf->unk40;
            for (j = 0; j < hmf->unk18; j++, vtx++) {
                for (k = 0; k < work->count; k++) {
                    group = &work->groups[k];
                    if (vtx->y == group->y) {
                        group->index[group->count] = j;
                        group->count++;
                        break;
                    }
                    if (group->count >= 72) {
                        osSyncPrintf("VTX H OVER!! \n");
                    }
                }
            }
        } else {
            work->count = slotSynch_Pipes->count;
            work->groups = slotSynch_Pipes->groups;
        }
    }
    omSetStatBit(omAddObj(0x1B, 0, 0, -1, (void (*)(omObjData *))slotSynch_UpdatePipes), 0xA0);
}

extern u8 D_800D6A90_main;

// Move each pipe's bulge.
void slotSynch_UpdatePipes(void) {
    SlotSynchPipe *work = slotSynch_Pipes;
    s32 i;

    for (i = 0; i < 2; i++, work++) {
        if (omPauseChk() + D_800D6A90_main == 0 && work->bulging == 1) {
            work->bulgeY += work->bulgeSpeed;
            if (work->bulgeY >= 359.999990463256836 || work->bulgeY <= -120.000004768371582) {
                work->bulgeSpeed = 0.0f;
                work->bulging = 0;
            }
        }
        slotSynch_PipeVtxBulge(work);
    }
}

// Widen the rings of a pipe near the bulge.
void slotSynch_PipeVtxBulge(SlotSynchPipe *work) {
    SlotSynchVtxGroup *group = work->groups;
    HmfData *hmf = HmfModelData[work->model].hmf;
    Vtx *src = hmf->unk40;
    Vtx *dst = hmf->unk44[D_800D2008_main];
    s32 i;
    s32 j;
    f32 dist;
    f32 rate;

    for (i = 0; i < work->count; i++, group++) {
        dist = fabsf(work->bulgeY - group->y * 0.85f);
        if (work->bulgeRange < dist) {
            rate = 0.0f;
        } else {
            rate = 1.0f - dist / work->bulgeRange;
        }
        if (rate >= 1.0f) {
            rate = 1.0f;
        } else if (rate <= 0.0f) {
            rate = 0.0f;
        }
        if (rate != 0.0f) {
            rate = rate * work->bulgeAmount + 1.0f;
            for (j = 0; j < group->count; j++) {
                dst[group->index[j]].v.ob[0] = src[group->index[j]].v.ob[0] * rate;
                dst[group->index[j]].v.ob[2] = src[group->index[j]].v.ob[2] * rate;
            }
        } else {
            for (j = 0; j < group->count; j++) {
                dst[group->index[j]].v = src[group->index[j]].v;
            }
        }
    }
}

// Send a bulge along a team's pipe.
void slotSynch_PipeBulgeStart(s16 teamNo, f32 y, f32 speed) {
    SlotSynchPipe *pipe = &slotSynch_Pipes[teamNo];

    pipe->bulging = 1;
    pipe->bulgeY = y;
    pipe->bulgeSpeed = speed;
}

// Allocate the prizes and load their models.
void slotSynch_InitPrizes(void) {
    SlotSynchPrize *prize;
    s32 i;
    s32 j;

    prize = slotSynch_Prizes = HuMemAllocTag(sizeof(SlotSynchPrize) * 5, 31000);
    memset(prize, 0, sizeof(SlotSynchPrize) * 5);
    for (i = 0; i < 5; i++, prize++) {
        prize->active = 0;
        prize->teamNo = 0;
        prize->scored = 0;
        prize->noBurst = 0;
        prize->kind = 0;
        prize->timer = 0;
        prize->state = 0;
        prize->vy = 0.0f;
        prize->speed = 0.0f;
        if (i == 0) {
            for (j = 0; j < 4; j++) {
                prize->model[j] = ModelRead3(slotSynch_PrizeModelTbl[j], 0x299);
                Hu3DModelAttrChange(prize->model[j], 4, 4);
                prize->anim[j][0] = HmfModelData[prize->model[j]].unk02;
                prize->anim[j][1] = slotSynch_MotionLoad(slotSynch_PrizeLandMotionTbl[j]);
                prize->anim[j][2] = slotSynch_MotionLoad(slotSynch_PrizeRunMotionTbl[j]);
            }
            prize->shadow = ModelRead3(9, 0x99);
            Hu3DModelAttrChange(prize->shadow, 4, 4);
        } else {
            for (j = 0; j < 4; j++) {
                prize->model[j] = Hu3DModelLink(slotSynch_Prizes->model[j]);
                Hu3DModelAttrChange(prize->model[j], 4, 4);
                prize->anim[j][0] = slotSynch_Prizes->anim[j][0];
                prize->anim[j][1] = slotSynch_Prizes->anim[j][1];
                prize->anim[j][2] = slotSynch_Prizes->anim[j][2];
            }
            prize->shadow = Hu3DModelLink(slotSynch_Prizes->shadow);
            Hu3DModelAttrChange(prize->shadow, 4, 4);
        }
    }
    slotSynch_PrizeObj = (SlotSynchPrizeObj *)omAddObj(25, 0, 6, -1, (void (*)(omObjData *))slotSynch_UpdatePrizes);
}

extern s16 slotSynch_PrizePointTbl[];
extern u8 slotSynch_LandFxColor[];
extern u8 slotSynch_FxColor[];
extern u8 slotSynch_WhiteFxColor[];
extern f32 slotSynch_PrizeRunAnimSpeedTbl[];
extern s16 slotSynch_PrizeVoiceTbl[][2];
s32 slotSynch_CreateFx(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color);

// Move the prizes: out of the pipe, into the air, landing, scoring and running off.
void slotSynch_UpdatePrizes(void) {
    Vec pos;
    Vec vel;
    Vec fxScale;
    SlotSynchPrize *p;
    f32 sy;
    HmfModel *hmf;
    s32 model;
    f32 angle;
    s32 i;
    s32 j;
    f32 startAngle;
    f32 t;

    if (slotSynch_Prizes == NULL) {
        return;
    }
    p = slotSynch_Prizes;

    for (i = 0; i < 5; i++, p++) {
        if (p->active == 0) {
            continue;
        }
        if (p->kind != 4) {
            model = p->model[p->kind];
        } else {
            model = p->model[0];
        }
        hmf = &HmfModelData[model];
        switch (p->state) {
            case 0:
                p->pos.y += 20.000000298023224;
                p->scale.x = p->scale.y = p->scale.z = p->pos.y / 255.00000715255737;
                if (p->pos.y >= 0.0f) {
                    Hu3DModelAttrChange(model, 4, 0);
                    Hu3DModelAttrChange(p->shadow, 4, 0);
                }
                if (p->noBurst == 0 && p->pos.y > 204.00000876188287) {
                    j = 0;
                    startAngle = (f32)(u8)(rand8() % 100) * 0.01 * 360.0;
                    for (; j < 4; j++) {
                        pos.x = p->pos.x;
                        pos.y = p->pos.y;
                        pos.z = p->pos.z;
                        t = j;
                        t = startAngle + (t = t * 90.0f);
                        vel.x = sindf(t) * 100.0 * 0.10000000149011612;
                        vel.z = cosdf(t) * 100.0 * 0.10000000149011612;
                        vel.y = 10.0f;
                        fxScale.x = fxScale.y = fxScale.z = 0.5f;
                        slotSynch_CreateFx(&pos, &vel, &fxScale, 1.0f, slotSynch_FxColor);
                    }
                    HuAudFXPlay(0x390);
                }
                if (p->pos.y >= 255.00000715255737) {
                    HuAudFXPlayPlayerChecked(slotSynch_PrizeVoiceTbl[p->kind][0], p->teamNo);
                    if (p->kind == 3) {
                        slotSynch_TeamVibrate(p->teamNo, 4);
                    } else {
                        slotSynch_TeamVibrate(p->teamNo, 3);
                    }
                    p->pos.y = 255.0f;
                    p->vy = 20.0f;
                    p->timer = 0;
                    p->state++;
                }
                break;
            case 1:
                if (hmf->unk44 == 0.0f && p->vy < 0.0f) {
                    hmf->unk44 = 1.0f;
                }
                if (p->teamNo == 0) {
                    p->pos.x += 1.4999999664723873;
                } else {
                    p->pos.x -= 1.4999999664723873;
                }
                p->pos.z += 10.000000149011612;
                p->pos.y += p->vy;
                p->vy -= 1.6333001f;
                if (p->pos.y <= 0.0f) {
                    pos.x = p->pos.x;
                    pos.y = p->pos.y;
                    pos.z = p->pos.z;
                    slotSynch_CreateFx(&pos, NULL, NULL, 1.0f, slotSynch_LandFxColor);
                    Hu3DMotionShiftSet(model, p->anim[p->kind][0], 0, 5, 2);
                    slotSynch_ScoreAdd(p->teamNo, slotSynch_PrizePointTbl[p->kind]);
                    p->scored = 1;
                    p->pos.y = 0.0f;
                    p->timer = 0;
                    p->state++;
                }
                break;
            case 2:
                if (p->timer >= 7.5f) {
                    Hu3DMotionShiftSet(model, p->anim[p->kind][2], 0, 5, 2);
                    hmf->unk44 = slotSynch_PrizeRunAnimSpeedTbl[p->kind];
                    p->speed = 0.0f;
                    p->timer = 0;
                    p->state++;
                }
                break;
            case 3:
                p->speed += 3.5000000000000004;
                if (p->speed > 15.000000596046448) {
                    p->speed = 15.000001f;
                }
                if (!(p->teamNo & 1)) {
                    p->pos.x -= p->speed;
                    angle = -90.0f;
                } else {
                    p->pos.x += p->speed;
                    angle = 90.0f;
                }
                p->rot.y = slotSynch_AngleApproach(angle, p->rot.y, 15.0f);
                if (fabs(p->pos.x) >= 600.0) {
                    p->timer = 0;
                    goto set40;
                }
                break;
            case 0x10:
                p->pos.y += 20.000000298023224;
                if (p->pos.y >= 205.00000715255737) {
                    pos.x = p->pos.x;
                    pos.y = p->pos.y;
                    pos.z = p->pos.z;
                    vel.x = vel.z = 0.0f;
                    vel.y = 10.0f;
                    slotSynch_CreateFx(&pos, &vel, NULL, 1.0f, slotSynch_WhiteFxColor);
                    p->pos.y = 255.0f;
                    p->vy = 20.0f;
                    slotSynch_TeamVibrate(p->teamNo, 2);
                    slotSynch_ScoreAdd(p->teamNo, 0);
                    p->scored = 1;
                    p->timer = 0;
                set40:
                    p->state = 0x40;
                }
                break;
            case 0x40:
                p->active = 0;
                p->state = 0;
                p->timer = 0;
                Hu3DModelAttrChange(model, 4, 4);
                break;
        }
        Hu3DModelPosSet(model, p->pos.x, p->pos.y, p->pos.z);
        Hu3DModelRotSet(model, p->rot.x, p->rot.y, p->rot.z);
        sy = p->scale.y;
        Hu3DModelScaleSet(model, p->scale.x, sy, p->scale.z);
        t = 1.0 - p->pos.y / 765.0000214576721;
        if (t < 0.5f) {
            t = 0.5f;
        }
        Hu3DModelPosSet(p->shadow, p->pos.x, 0.0f, p->pos.z);
        Hu3DModelScaleSet(p->shadow, t, 1.0f, t);
        p->timer++;
    }
}

// Send out a team's prize. Returns its index, or -1.
s16 slotSynch_CreatePrize(s16 teamNo, s16 kind) {
    SlotSynchPrize *prize;
    HmfModel *hmf;
    s16 model;
    s32 i;

    if (slotSynch_Prizes == NULL) {
        return -1;
    }
    for (prize = slotSynch_Prizes, i = 0; i < 5; i++, prize++) {
        if (prize->active == 0) {
            prize->active = 1;
            prize->teamNo = teamNo;
            prize->scored = 0;
            prize->noBurst = 0;
            prize->kind = kind;
            prize->timer = 0;
            prize->vy = 0.0f;
            prize->pos.x = slotSynch_PipePosTbl[prize->teamNo].x;
            prize->pos.z = slotSynch_PipePosTbl[prize->teamNo].z;
            prize->pos.y = slotSynch_PipePosTbl[prize->teamNo].y - 200.0 * 0.1f;
            prize->rot.x = prize->rot.y = prize->rot.z = 0.0f;
            prize->scale.x = prize->scale.y = prize->scale.z = 0.1f;
            if (prize->kind != 4) {
                prize->state = 0;
                model = prize->model[prize->kind];
                Hu3DModelAttrChange(model, 4, 4);
                HmfModelData[model].unk02 = prize->anim[prize->kind][1];
                hmf = &HmfModelData[model];
                hmf->unk40 = 0.0f;
                hmf->unk44 = 0.0f;
                hmf->unk03 &= ~2;
            } else {
                prize->state = 16;
            }
            slotSynch_PipeBulgeStart(prize->teamNo, prize->pos.y, 20.0f);
            return i;
        }
    }
    return -1;
}

typedef struct SlotSynchPrizeView {
    u8 active;
    u8 teamNo;
    u8 scored;
    char pad3;
    s16 model[4];
    struct {
        s16 a;
        s16 b;
        s16 c;
    } anim[4];
    s16 shadow;
    char pad26[0x32];
} SlotSynchPrizeView;

// Whether a prize is finished with, as far as its team is concerned.
s32 slotSynch_PrizeIsDone(s16 id) {
    SlotSynchPrizeView *prize;

    if (slotSynch_Prizes == NULL) {
        return 1;
    }
    prize = &slotSynch_Prizes[id];
    if (prize->active == 0 || prize->scored != 0) {
        return 1;
    }
    return 0;
}

extern HmfModel *HmfModelData;
void HuMemFree(void *);

// Delete the prize models and free the list.
void slotSynch_KillPrizes(void) {
    SlotSynchPrizeView *prize = slotSynch_Prizes;
    s32 i;
    s32 j;

    if (prize != NULL) {
        for (i = 0; i < 5; i++, prize++) {
            for (j = 0; j < 4; j++) {
                HmfModelData[prize->model[j]].unk02 = 0xFF;
                Hu3DModelKill(prize->model[j]);
                Hu3DMotionKill(prize->anim[j].a);
                Hu3DMotionKill(prize->anim[j].b);
                Hu3DMotionKill(prize->anim[j].c);
            }
            Hu3DModelKill(prize->shadow);
        }
        HuMemFree(slotSynch_Prizes);
        slotSynch_Prizes = NULL;
        slotSynch_PrizeObj->unk14 = 0;
    }
}

// Load a sprite image from the data.
s32 slotSynch_SprFileLoad(s32 file) {
    s16 sprData;
    void *data;

    data = DataRead(file);
    sprData = HuSprResRead(data);
    DataClose(data);
    return sprData & 0xFFFF;
}

// Move a sprite if its position changed.
void slotSynch_SprPosSet(s16 groupId, s16 spriteId, f32 x, f32 y) {
    HuSprGrp *group;
    HuSprite *sprite;

    group = HuSprGrpData[groupId];
    sprite = HuSprGet(groupId, spriteId);
    if ((sprite->unk_48 != x) || (sprite->unk_4C != y)) {
        group->unk_0C = 1;
        sprite->unk_48 = x;
        sprite->unk_4C = y;
    }
}

extern s16 slotSynch_ScorePosTbl[][2];
void slotSynch_UpdateScores(void);

// Load the score images and set up both score displays.
void slotSynch_InitScores(void) {
    SlotSynchScore *display;
    s32 i;

    slotSynch_SprIds[10] = slotSynch_SprFileLoad(0x35000C);
    slotSynch_SprIds[11] = slotSynch_SprFileLoad(0x35000B);
    slotSynch_SprIds[12] = slotSynch_SprFileLoad(0x2D);
    display = slotSynch_Scores = HuMemAllocTag(2 * sizeof(SlotSynchScore), 31000);
    for (i = 0; i < 2; i++, display++) {
        display->group = -1;
        display->x = slotSynch_ScorePosTbl[i][0];
        display->y = slotSynch_ScorePosTbl[i][1];
        display->offsets[0] = 0;
        display->offsets[1] = 0;
        display->value = 0;
        display->target = 0;
        display->timer = 0;
    }
    omAddObj(30, 0, 0, -1, slotSynch_UpdateScores);
}

extern s32 slotSynch_FaceSprFileTbl[];
void slotSynch_ScoreSet(s16 teamNo, s16 score);
void HuSprPosSet(s16 group, s16 member, s16 arg2, s16 arg3);
void HuSprImageSet(s16 group, s16 member, s32 arg2);
void HuSprResSet(s16 group, s16 member, s16 arg2, u16 arg3);
void HuSprAnmModeSet(s16, s16, s32);
void HuSprColorAlphaSet(s16 group, s16 member, u8 arg2, u8 arg3, u8 arg4, u16 arg5);

// Create a team's score display with the partners' faces.
void slotSynch_CreateScore(s16 id, s16 chrA, s16 chrB, s16 score) {
    SlotSynchScore *display = &slotSynch_Scores[id];
    s32 group;
    s32 i;

    slotSynch_SprIds[id * 2 + 13] = slotSynch_SprFileLoad(slotSynch_FaceSprFileTbl[chrA]);
    slotSynch_SprIds[id * 2 + 14] = slotSynch_SprFileLoad(slotSynch_FaceSprFileTbl[chrB]);
    display->group = group = HuSprGrpCreate(6, 0);
    display->offsets[0] = -8;
    display->offsets[1] = 8;
    display->value = display->target = display->timer = 0;
    slotSynch_ScoreSet(id, score);
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                HuSprAttrSet(group, i, 0x8000);
            case 1:
                HuSprResSet(group, i, slotSynch_SprIds[12], 0);
                HuSprPosSet(group, i, display->x + display->offsets[i], display->y);
                break;
            case 2:
                HuSprPosSet(group, i, display->x - 26, display->y - 9);
                HuSprResSet(group, i, slotSynch_SprIds[id * 2 + 13], 0);
                break;
            case 3:
                HuSprPosSet(group, i, display->x - 26, display->y + 8);
                HuSprResSet(group, i, slotSynch_SprIds[id * 2 + 14], 0);
                break;
            case 4:
                HuSprPosSet(group, i, display->x + 27, display->y);
                HuSprResSet(group, i, slotSynch_SprIds[11], 0);
                break;
            case 5:
                HuSprPosSet(group, i, display->x, display->y);
                HuSprScaleSet(group, i, 1.0f, 1.0f);
                HuSprColorAlphaSet(group, i, 0, 0, 0xFF, 0xA0);
                HuSprResSet(group, i, slotSynch_SprIds[10], 0);
                break;
        }
        HuSprAnmModeSet(group, i, 0);
        HuSprImageSet(group, i, 0);
        HuSprAttrSet(group, i, 0x1000);
        HuSprPriSet(group, i, i - 16);
    }
}

// Count the shown scores toward the real ones, one point at a time.
void slotSynch_UpdateScores(void) {
    u16 digits[2];
    SlotSynchScore *display = slotSynch_Scores;
    s32 i;
    f32 scale;

    for (i = 0; i < 2; i++, display++) {
        digits[0] = display->value / 10;
        digits[1] = display->value - digits[0] * 10;
        if (digits[0] >= 10) {
            digits[0] = 9;
        }
        if (digits[1] >= 10) {
            digits[1] = 9;
        }
        HuSprImageSet(display->group, 0, (s16)digits[0]);
        HuSprImageSet(display->group, 1, (s16)digits[1]);
        if (display->value != display->target && display->timer == 0) {
            display->timer = 15;
            display->value = (display->value < display->target) ? display->value + 1 : display->value - 1;
            HuSprAttrSet(display->group, 0, 0x838);
            HuSprAttrSet(display->group, 1, 0x838);
            if (display->value >= 10) {
                HuSprAttrReset(display->group, 0, 0x8000);
            } else {
                HuSprAttrSet(display->group, 0, 0x8000);
            }
        }
        scale = sindf(display->timer / 15.0f * 180.0f) * 0.5f + 1.0f;
        HuSprPosSet(display->group, 0, display->x + display->offsets[0] * scale, display->y);
        HuSprPosSet(display->group, 1, display->x + display->offsets[1] * scale, display->y);
        HuSprScaleSet(display->group, 0, scale, scale);
        HuSprScaleSet(display->group, 1, scale, scale);
        if (display->timer != 0) {
            display->timer--;
            if (display->timer == 0) {
                HuSprAttrReset(display->group, 0, 0x838);
                HuSprAttrReset(display->group, 1, 0x838);
            }
        }
    }
}

// Set the score a display counts toward.
void slotSynch_ScoreSet(s16 teamNo, s16 score) {
    SlotSynchScore *display = &slotSynch_Scores[teamNo];

    display->target = score;
}

extern SlotSynchSpark *slotSynch_Fx;
extern omObjData *slotSynch_FxObj;
s32 slotSynch_SprModelCreate(HuSprite_Unk84_Struct *image, RGBA *color);
s32 slotSynch_SprModelCopy(HuSprite_Unk84_Struct *image, u16 srcModel, RGBA *color);
void slotSynch_UpdateFx(omObjData *obj);

// Create the eight effect sprite models.
void slotSynch_InitFx(void) {
    HuSprite_Unk84_Struct *spr;
    HmfModel *hmf;
    SlotSynchSpark *spark;
    s16 sprite;
    s32 i;

    sprite = slotSynch_SprFileLoad(11);
    slotSynch_SprIds[1] = sprite;
    spr = HuSprResGet(sprite);
    slotSynch_FxObj = omAddObj(30, 0, 0, -1, slotSynch_UpdateFx);
    slotSynch_Fx = spark = HuMemAllocTag(0x1A0, 31000);
    for (i = 0; i < 8; i++, spark++) {
        if (i == 0) {
            spark->model = slotSynch_SprModelCreate(spr, &slotSynch_FxColor);
        } else {
            spark->model = slotSynch_SprModelCopy(spr, slotSynch_Fx->model, &slotSynch_FxColor);
        }
        spark->active = 0;
        *(u32 *)&spark->color = *(u32 *)&slotSynch_FxColor;
        spark->frame = spark->speed = 0.0f;
        spark->pos.x = spark->pos.y = spark->pos.z = 0.0f;
        spark->vel.x = spark->vel.y = spark->vel.z = 0.0f;
        spark->scale.x = spark->scale.y = spark->scale.z = 0.0f;
        Hu3DModelAttrChange(spark->model, 4, 4);
        hmf = &HmfModelData[spark->model];
        hmf->unk40 = 0.0f;
    }
}

void slotSynch_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color);

// Move and animate the effects.
void slotSynch_UpdateFx(omObjData *obj) {
    HuSprite_Unk84_Struct *spr;
    SlotSynchSpark *spark;
    HmfModel *hmf;
    s32 i;

    spr = HuSprResGet(slotSynch_SprIds[1]);
    spark = slotSynch_Fx;
    for (i = 0; i < 8; i++, spark++) {
        if (spark->active == 0) {
            continue;
        }
        hmf = &HmfModelData[spark->model];
        if (hmf->unk18 & 4) {
            continue;
        }
        spark->pos.x += spark->vel.x;
        spark->pos.y += spark->vel.y;
        spark->pos.z += spark->vel.z;
        hmf->pos.x = spark->pos.x;
        hmf->pos.y = spark->pos.y;
        hmf->pos.z = spark->pos.z;
        hmf->scale.x = spark->scale.x;
        hmf->scale.y = spark->scale.y;
        hmf->scale.z = spark->scale.z;
        slotSynch_SprModelFrameSet(spark->model, spr, (s32)spark->frame, &spark->color);
        spark->frame += spark->speed;
        if ((s32)spark->frame >= spr->unk10) {
            spark->active = 0;
            spark->frame = 0.0f;
            hmf->unk18 |= 4;
        }
    }
}

typedef union SlotSynchFxColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} SlotSynchFxColor;
typedef struct SlotSynchFx {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ SlotSynchFxColor color;
    /* 0x08 */ f32 frame;
    /* 0x0C */ f32 speed;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec vel;
    /* 0x28 */ Vec scale;
} SlotSynchFx; // sizeof 0x34

// Start an effect at a position. Returns its index, or -1.
s32 slotSynch_CreateFx(Vec *pos, Vec *vel, Vec *scale, f32 speed, RGBA *color) {
    HuSprite_Unk84_Struct *spr;
    SlotSynchFx *fx;
    HmfModel *model;
    s32 i;

    spr = HuSprResGet(slotSynch_SprIds[1]);
    for (i = 0, fx = slotSynch_Fx; i < 8; i++, fx++) {
        if (fx->active != 0) {
            continue;
        }
        fx->active = 1;
        model = &HmfModelData[fx->model];
        if (pos != NULL) {
            fx->pos.x = pos->x;
            fx->pos.y = pos->y;
            fx->pos.z = pos->z;
        } else {
            fx->pos.x = fx->pos.y = fx->pos.z = 0.0f;
        }
        if (vel != NULL) {
            fx->vel.x = vel->x;
            fx->vel.y = vel->y;
            fx->vel.z = vel->z;
        } else {
            fx->vel.x = fx->vel.y = fx->vel.z = 0.0f;
        }
        if (scale != NULL) {
            fx->scale.x = scale->x;
            fx->scale.y = scale->y;
            fx->scale.z = scale->z;
        } else {
            fx->scale.x = fx->scale.y = fx->scale.z = 1.0f;
        }
        *(RGBA *)&fx->color = *color;
        fx->speed = speed;
        fx->frame = 0.0f;
        slotSynch_SprModelFrameSet(fx->model, spr, 0, (RGBA *)&fx->color);
        Hu3DModelAttrChange(fx->model, 4, 0);
        model->unk40 = 0.0f;
        model->pos.x = fx->pos.x;
        model->pos.y = fx->pos.y;
        model->pos.z = fx->pos.z;
        model->scale.x = fx->scale.x;
        model->scale.y = fx->scale.y;
        model->scale.z = fx->scale.z;
        return i;
    }
    return -1;
}

extern s32 slotSynch_CameraTimeLeft;
extern s32 slotSynch_CameraTime;
extern s32 slotSynch_CameraMoving;
void slotSynch_CameraSave(s32);
void slotSynch_CameraUpdate(void);

// Set the camera view and add the camera object.
void slotSynch_InitCamera(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = 184.8f;
    Center.z = -708.8f;
    CRot.x = 354.505f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2000.0f;
    slotSynch_CameraSave(0);
    slotSynch_CameraSave(1);
    slotSynch_CameraMoving = 0;
    slotSynch_CameraTime = 0;
    slotSynch_CameraTimeLeft = 0;
    omAddObj(0x1F, 0, 0, -1, slotSynch_CameraUpdate);
    cam = gCameraList;
    for (i = 1; i < D_800D1FF0_main; i++) {
        cam->viewports[i].vp.vscale[0] = cam->viewports[0].vp.vscale[0];
        cam->viewports[i].vp.vscale[1] = cam->viewports[0].vp.vscale[1];
        cam->viewports[i].vp.vscale[2] = cam->viewports[0].vp.vscale[2];
        cam->viewports[i].vp.vtrans[0] = cam->viewports[0].vp.vtrans[0];
        cam->viewports[i].vp.vtrans[1] = cam->viewports[0].vp.vtrans[1];
        cam->viewports[i].vp.vtrans[2] = cam->viewports[0].vp.vtrans[2];
    }
}

extern s32 slotSynch_CameraDebugMode;
extern s32 slotSynch_CameraDebugX;
extern s32 slotSynch_CameraDebugY;
extern s32 fontcolor;
void slotSynch_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);

// Camera test mode on controller 1.
void slotSynch_CameraDebug(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (slotSynch_CameraDebugMode) {
        case 1:
            if ((u16)D_800CDA7C_main[0] & 0x8000) {
                spd = 8.0f;
            }
            if (D_800CDA7C_main[0] & 0x4000) {
                spd = 0.5f;
            }
            if (D_800D5558_main[0] & 0x1000) {
                Center.x = 0.0f;
                Center.y = 191.2f;
                Center.z = 0.2f;
                CRot.x = -14.5f;
                CRot.y = 0.0f;
                CRot.z = 0.0f;
                CZoom = 1069.0f;
            } else {
                v[3] = (f32)D_800D20A1_main[0] * 0.125 * spd;
                v[4] = (f32)D_800CBB6E_main[0] * 0.125 * spd;
                if (D_800CDA7C_main[0] & 0x200) {
                    v[0] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 0x100) {
                    v[0] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x800) {
                    v[2] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 0x400) {
                    v[2] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 8) {
                    v[1] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 4) {
                    v[1] = -(2.0 * spd);
                }
                if (D_800CDA7C_main[0] & 1) {
                    v[6] = 2.0 * spd;
                }
                if (D_800CDA7C_main[0] & 2) {
                    v[6] = -(2.0 * spd);
                }
                v[0] += Center.x;
                v[1] += Center.y;
                v[2] += Center.z;
                v[3] += CRot.x;
                v[4] += CRot.y;
                v[5] += CRot.z;
                v[6] += CZoom;
                slotSynch_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_800D5218_main, "CAMERA TEST_MODE");
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 104, D_800D5218_main);
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 1)) {
                slotSynch_CameraDebugX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                slotSynch_CameraDebugX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                slotSynch_CameraDebugY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                slotSynch_CameraDebugY--;
            }
            fontcolor = 8;
            sprintf(D_800D5218_main, "CAMERA TEST_MODE ");
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(slotSynch_CameraDebugX + 20, slotSynch_CameraDebugY + 104, D_800D5218_main);
            break;
        case 3:
            slotSynch_CameraDebugMode = 0;
            break;
    }
    if (D_800D5558_main[0] & 0x10) {
        if (slotSynch_CameraDebugMode == 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (slotSynch_CameraDebugMode++ >= 4) {
            slotSynch_CameraDebugMode = 0;
        }
    }
}

typedef struct SlotSynchCamKey {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} SlotSynchCamKey; // sizeof 0x24
extern SlotSynchCamKey slotSynch_CameraSaved[2];
extern s32 slotSynch_CameraTimeLeft;
extern s32 slotSynch_CameraTime;
extern s32 slotSynch_CameraMoving;
f32 slotSynch_Lerp(f32 t, f32 from, f32 to);
void slotSynch_CameraApply(s32 camIndex);

// Move the camera toward its target.
void slotSynch_CameraUpdate(void) {
    f32 t;

    if (slotSynch_CameraTime <= 0) {
        slotSynch_CameraApply(0);
        slotSynch_CameraMoving = 0;
        return;
    }
    if (slotSynch_CameraTimeLeft == 0) {
        Center.x = slotSynch_CameraSaved[0].center.x;
        Center.y = slotSynch_CameraSaved[0].center.y;
        Center.z = slotSynch_CameraSaved[0].center.z;
        CRot.x = slotSynch_CameraSaved[0].rot.x;
        CRot.y = slotSynch_CameraSaved[0].rot.y;
        CRot.z = slotSynch_CameraSaved[0].rot.z;
        CZoom = slotSynch_CameraSaved[0].zoom;
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        slotSynch_CameraTime = 0;
    } else {
        t = (f32)slotSynch_CameraTimeLeft / (f32)slotSynch_CameraTime;
        Center.x = slotSynch_Lerp(t, slotSynch_CameraSaved[0].center.x, slotSynch_CameraSaved[1].center.x);
        Center.y = slotSynch_Lerp(t, slotSynch_CameraSaved[0].center.y, slotSynch_CameraSaved[1].center.y);
        Center.z = slotSynch_Lerp(t, slotSynch_CameraSaved[0].center.z, slotSynch_CameraSaved[1].center.z);
        CRot.x = slotSynch_AngleLerp(t, slotSynch_CameraSaved[0].rot.x, slotSynch_CameraSaved[1].rot.x);
        CRot.y = slotSynch_AngleLerp(t, slotSynch_CameraSaved[0].rot.y, slotSynch_CameraSaved[1].rot.y);
        CRot.z = slotSynch_AngleLerp(t, slotSynch_CameraSaved[0].rot.z, slotSynch_CameraSaved[1].rot.z);
        CZoom = slotSynch_Lerp(t, slotSynch_CameraSaved[0].zoom, slotSynch_CameraSaved[1].zoom);
        if (CRot.x >= 360.0) {
            CRot.x -= 360.0;
        } else if (CRot.x < 0.0) {
            CRot.x += 360.0;
        }
        if (CRot.y >= 360.0) {
            CRot.y -= 360.0;
        } else if (CRot.y < 0.0) {
            CRot.y += 360.0;
        }
        if (CRot.z >= 360.0) {
            CRot.z -= 360.0;
        } else if (CRot.z < 0.0) {
            CRot.z += 360.0;
        }
        if (slotSynch_CameraTimeLeft > 0) {
            slotSynch_CameraTimeLeft--;
        } else {
            slotSynch_CameraTimeLeft++;
        }
    }
    slotSynch_CameraMoving = 1;
    slotSynch_CameraApply(0);
}

// Save the current camera in a slot.
void slotSynch_CameraSave(s32 i) {
    if (CRot.x >= 360.0) {
        CRot.x -= 360.0;
    } else if (CRot.x < 0.0) {
        CRot.x += 360.0;
    }
    if (CRot.y >= 360.0) {
        CRot.y -= 360.0;
    } else if (CRot.y < 0.0) {
        CRot.y += 360.0;
    }
    if (CRot.z >= 360.0) {
        CRot.z -= 360.0;
    } else if (CRot.z < 0.0) {
        CRot.z += 360.0;
    }
    slotSynch_CameraSaved[i].center.x = Center.x;
    slotSynch_CameraSaved[i].center.y = Center.y;
    slotSynch_CameraSaved[i].center.z = Center.z;
    slotSynch_CameraSaved[i].rot.x = CRot.x;
    slotSynch_CameraSaved[i].rot.y = CRot.y;
    slotSynch_CameraSaved[i].rot.z = CRot.z;
    slotSynch_CameraSaved[i].zoom = CZoom;
    slotSynch_CameraSaved[i].unk1C = slotSynch_CameraSaved[i].unk20 = 0.0f;
}

// Start moving the camera to a new view over a number of frames.
void slotSynch_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        slotSynch_CameraTimeLeft = time - 1;
        slotSynch_CameraTime = time;
        if (x != 65535.0f) {
            slotSynch_CameraSaved[0].center.x = x;
        } else {
            slotSynch_CameraSaved[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            slotSynch_CameraSaved[0].center.y = y;
        } else {
            slotSynch_CameraSaved[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            slotSynch_CameraSaved[0].center.z = z;
        } else {
            slotSynch_CameraSaved[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            slotSynch_CameraSaved[0].rot.x = rx;
        } else {
            slotSynch_CameraSaved[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            slotSynch_CameraSaved[0].rot.y = ry;
        } else {
            slotSynch_CameraSaved[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            slotSynch_CameraSaved[0].rot.z = rz;
        } else {
            slotSynch_CameraSaved[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            slotSynch_CameraSaved[0].zoom = zoom;
        } else {
            slotSynch_CameraSaved[0].zoom = CZoom;
        }
        slotSynch_CameraSave(1);
    }
}

// Set the camera from the center, angles and distance.
void slotSynch_CameraApply(s32 camIndex) {
    HuCamera *camera = &gCameraList[camIndex];
    f32 rx = CRot.x;
    f32 ry = CRot.y;

    camera->pos.x = Center.x + sindf(ry) * cosdf(rx) * CZoom;
    camera->pos.y = Center.y + -sindf(rx) * CZoom;
    camera->pos.z = Center.z + cosdf(ry) * cosdf(rx) * CZoom;
    camera->at.x = Center.x;
    camera->at.y = Center.y;
    camera->at.z = Center.z;
    camera->up.x = sindf(ry) * sindf(rx);
    camera->up.y = cosdf(rx);
    camera->up.z = cosdf(ry) * sindf(rx);
}

// Signed difference of two angles in degrees.
f32 slotSynch_AngleDiff(f32 a, f32 b) {
    f32 diff;

    if (a >= 360.0f) {
        a -= 360.0f;
    } else if (a < 0.0f) {
        a += 360.0f;
    }
    if (b >= 360.0f) {
        b -= 360.0f;
    } else if (b < 0.0f) {
        b += 360.0f;
    }
    diff = a - b;
    if (diff <= -180.0f) {
        diff += 360.0f;
    } else if (diff >= 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

f64 fmod(f64, f64);

// Turn an angle toward another by at most a step.
f32 slotSynch_AngleApproach(f32 a, f32 b, f32 step) {
    f32 d;
    f32 r;
    f64 t;

    if (a >= 360.0) {
        a -= 360.0;
    } else if (a < 0.0) {
        a += 360.0;
    }
    if (b >= 360.0) {
        b -= 360.0;
    } else if (b < 0.0) {
        b += 360.0;
    }
    d = fmod(a - b + 360.0, 360.0);
    if (d < 180.0) {
        if (d <= step) {
            r = d;
        } else {
            r = step;
        }
    } else {
        t = 360.0 - d;
        if (t <= step) {
            r = -t;
        } else {
            r = -step;
        }
    }
    r += b;
    if (r >= 360.0) {
        r -= 360.0;
    } else if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

// Interpolate between two values.
f32 slotSynch_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Interpolate between two angles.
f32 slotSynch_AngleLerp(f32 a, f32 b, f32 c) {
    return slotSynch_AngleApproach(c, b, __builtin_fabsf(slotSynch_AngleDiff(c, b) * a));
}

// Store a 32 bit value in an object's work bytes.
void slotSynch_PtrSet(omObjData *obj, u32 value) {
    obj->work[0] = value >> 24;
    obj->work[1] = (value >> 16) & 0xFF;
    obj->work[2] = (value >> 8) & 0xFF;
    obj->work[3] = value & 0xFF;
}

// Read the value stored by slotSynch_PtrSet.
u32 slotSynch_PtrGet(omObjData *obj) {
    SlotSynchColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}

// Load a motion from the data. Returns its number, or -1.
s16 slotSynch_MotionLoad(s32 id) {
    s16 result = Hu3DMotionCreate(DataRead(id), 0x18);

    if (result >= 0) {
        return result;
    }
    return -1;
}

s32 slotSynch_SprModelGfxBuild(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY);

// Make a model that shows a sprite animation.
s32 slotSynch_SprModelCreate(HuSprite_Unk84_Struct *image, RGBA *color) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    s32 size;
    s32 model;
    s32 fmt;
    s32 i;

    start = gfx = HuMemAlloc(0x10000);
    model = Hu3DDisplayListModelCreate(0x8C1, start, 4);
    hmf = HmfModelData[model].hmf;
    hmf->unk60->unk50 |= 0x01010000;
    HuMemFree(hmf->unk3C);
    hmf->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    slotSynch_SprModelGfxBuild(image, hmf, 1.0f, 0, 0);
    gSPDisplayList(gfx++, osVirtualToPhysical(slotSynch_SprGfxSetup));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_NONE);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF, G_RM_NOOP2);
    if (image->unk18 & 0x8000) {
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
    } else {
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0);
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk10 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk10, size);
    HuMemFree(start);
    start = gfx = HuMemAlloc(0x10000);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    if (image->unk1A >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        if (image->unk18 == 4) {
            gDPLoadTLUT_pal16(gfx++, 0, image->unk0C);
        } else {
            gDPLoadTLUT_pal256(gfx++, image->unk0C);
        }
        gDPPipeSync(gfx++);
        fmt = 2;
    } else {
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPPipeSync(gfx++);
        fmt = (image->unk18 & 0x8000) ? 4 : 0;
    }
    switch (image->unk18 & 0xFFF) {
        case 4:
            gDPLoadTextureBlock_4b(gfx++, 0x02000000, fmt,
                                   image->unk00->unk04, image->unk00->unk06, 0,
                                   G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                   G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 8:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_8b,
                                image->unk00->unk04, image->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
        case 16:
            gDPLoadTextureBlock(gfx++, 0x02000000, fmt, G_IM_SIZ_16b,
                                image->unk00->unk04, image->unk00->unk06, 0,
                                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            break;
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(hmf->unk44[0]));
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH | G_CLIPPING | 0x0040F9FA);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->unk3C->unk14 = HuMemAllocTag(size, hmf->unk0E);
    bcopy(start, hmf->unk3C->unk14, size);
    HuMemFree(start);
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = hmf->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, hmf->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(image->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(hmf->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    hmf->unk3C->unk00[0] = hmf->unk3C->unk00[D_800D2008_main + 1];
    return model;
}

// Make another sprite model that shares the first one's images.
s32 slotSynch_SprModelCopy(HuSprite_Unk84_Struct *image, u16 srcModel, RGBA *color) {
    HmfModel *model = &HmfModelData[srcModel];
    HmfData *src = model->hmf;
    HmfData *dst;
    Gfx *gfx;
    s32 id;
    s32 i;

    id = Hu3DDisplayListModelCreate(model->unk18, NULL, 4);
    dst = HmfModelData[id].hmf;
    dst->unk60->unk50 = src->unk60->unk50;
    HuMemFree(dst->unk3C);
    dst->unk3C = HuMemAllocTag(0x18, D_800CDD6A_main);
    dst->unk3C->unk10 = src->unk3C->unk10;
    dst->unk3C->unk14 = src->unk3C->unk14;
    for (i = 0; i < D_800D1FF0_main; i++) {
        gfx = dst->unk3C->unk00[i + 1] = HuMemAllocTag(0x100, dst->unk0E);
        gDPPipeSync(gfx++);
        gSPSegment(gfx++, 0x02, osVirtualToPhysical(image->unk00->unk00));
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk10));
        gDPSetPrimColor(gfx++, 0, 0, color->r, color->g, color->b, color->a);
        gDPPipeSync(gfx++);
        gSPDisplayList(gfx++, osVirtualToPhysical(dst->unk3C->unk14));
        gDPPipeSync(gfx++);
        gSPEndDisplayList(gfx++);
    }
    dst->unk3C->unk00[0] = dst->unk3C->unk00[D_800D2008_main + 1];
    return id;
}

// Show one frame of a sprite model in a color.
void slotSynch_SprModelFrameSet(u16 modelId, HuSprite_Unk84_Struct *image, u16 frame, RGBA *color) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    HmfModelData_Unk64_Unk3C_Struct *buf = hmf->unk3C;
    Gfx *gfx = buf->unk00[D_800D2008_main + 1];

    buf->unk00[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x02, osVirtualToPhysical(image->unk00[frame].unk00));
    gSPDisplayList(&gfx[2], osVirtualToPhysical(hmf->unk3C->unk10));
    gDPSetPrimColor(&gfx[3], 0, 0, color->r, color->g, color->b, color->a);
    gDPPipeSync(&gfx[4]);
    gSPDisplayList(&gfx[5], osVirtualToPhysical(hmf->unk3C->unk14));
    gDPPipeSync(&gfx[6]);
    gSPEndDisplayList(&gfx[7]);
}

// Build the vertices for a sprite model. Returns the number of strips the image needs.
s32 slotSynch_SprModelGfxBuild(HuSprite_Unk84_Struct *image, HmfData *hmf, f32 scale, u16 offsetX, u16 offsetY) {
    Vtx *vtxStart;
    Vtx *vtx;
    Vtx_t *dst;
    Vtx_t *src;
    s32 tmemSize;
    s32 width;
    s32 height;
    s32 sp24;
    s32 quadH;
    s32 bytes;
    s32 strips;
    s32 sp2C;
    s32 stripH;
    s32 vtxCount;
    s32 i;
    s32 j;

    if (image->unk1A >= 2) {
        tmemSize = 0x800;
    } else {
        tmemSize = 0x1000;
    }
    width = image->unk00->unk04;
    height = image->unk00->unk06;
    sp24 = width * 100.0 * scale / 32.0;
    quadH = height * 100.0 * scale / 32.0;
    if ((image->unk18 & 0xFFF) == 4) {
        bytes = ((width + 1) & 0xFFFE) * height * 4;
    } else {
        bytes = width * height * image->unk18;
    }
    bytes = (bytes < 0) ? (bytes + 7) : bytes;
    bytes >>= 3;
    strips = bytes / tmemSize;
    if (strips <= 0) {
        strips = 1;
    }
    sp2C = height / strips;
    stripH = quadH / strips;
    vtxCount = strips * 4;
    vtxStart = vtx = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
    memset(vtxStart, 0, vtxCount * sizeof(Vtx));
    for (i = 0; i < strips; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(sp24 * 0.5);
        vtx[0].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[0].v.tc[0] = (width - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(sp24 * 0.5);
        vtx[1].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[1].v.tc[0] = (width - 1) * 64;
        vtx[1].v.tc[1] = (sp2C - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (sp24 * 0.5);
        vtx[2].v.ob[1] = (s32)(quadH * 0.5 - stripH * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (sp24 * 0.5);
        vtx[3].v.ob[1] = (s32)(quadH * 0.5 - stripH * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (sp2C - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += offsetX;
            vtx[j].v.ob[1] += offsetY;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = vtxStart;
    for (i = 0; i < D_800D1FF0_main; i++) {
        hmf->unk44[i] = HuMemAllocTag(vtxCount * sizeof(Vtx), hmf->unk0E);
        dst = &hmf->unk44[i]->v;
        src = &vtx->v;
        for (j = 0; j < vtxCount; j++) {
            *(dst++) = *(src++);
        }
    }
    HuMemFree(vtxStart);
    return strips;
}
