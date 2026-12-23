#include "common.h"
#include "babyBowserBonkers.h"

typedef struct BonkersScore {
    /* 0x00 */ s16 faceSprite;
    /* 0x02 */ s16 group;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 digitX[2];
    /* 0x0C */ s16 shown;
    /* 0x0E */ s16 score;
    /* 0x10 */ s16 bounceTimer;
} BonkersScore; // sizeof 0x12

extern BonkersScore *babyBowserBonkers_Scores;

f32 babyBowserBonkers_AngleStep(f32, f32, f32);
f32 babyBowserBonkers_AngleLerp(f32 a, f32 b, f32 c);

// A Baby Bowser doll. Several functions view the same record through their own struct.
typedef struct BonkersDoll {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 solid;
    /* 0x06 */ s16 state;
    /* 0x08 */ s16 bonkedBy;
    /* 0x0A */ s16 timer;
    /* 0x0C */ s16 riseFrames;
    /* 0x0E */ s16 upFrames;
    /* 0x10 */ s16 animDelay;
    /* 0x12 */ s16 twist;
    /* 0x14 */ f32 twistAngle;
    /* 0x18 */ f32 riseY;
    /* 0x1C */     f32 baseY;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 height;
    /* 0x28 */ void (*prev)();
    /* 0x2C */ void (*func)();
} BonkersDoll;
extern BonkersDoll *babyBowserBonkers_Dolls;

typedef union BonkersColor {
    struct {
        u32 r : 8;
        u32 g : 8;
        u32 b : 8;
        u32 a : 8;
    } c;
    u32 rgba;
} BonkersColor;

void babyBowserBonkers_GameMain(omObjData *);
void babyBowserBonkers_FloorCreate(void);
void babyBowserBonkers_DollsCreate(void);
void babyBowserBonkers_CharsCreate(void);
void babyBowserBonkers_ScoresCreate(void);
void babyBowserBonkers_CameraCreate(void);
extern s32 babyBowserBonkers_DebugF;

void babyBowserBonkers_FloorInit(omObjData *);
void MgStageObjSet(u8);
extern u16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];

void babyBowserBonkers_DollsInit(omObjData *);
void babyBowserBonkers_WavesShuffle(void);

// MgFlowData, the start and finish message control.
typedef struct BonkersMgHeader {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 messageType; // of the start and finish messages
    /* 0x02 */ char unk02[0x26];
} BonkersMgHeader; // size 0x28
extern u16 D_800EC280_minigame;
extern s16 D_800EC1B8_minigame;
void MgFlowInit(BonkersMgHeader *);
extern omObjData *babyBowserBonkers_GameObj;
extern s32 babyBowserBonkers_FrameCount;
extern s32 babyBowserBonkers_StateTimer;
extern s32 babyBowserBonkers_TimeLeft;
extern s32 babyBowserBonkers_State;
extern s32 babyBowserBonkers_WaveNo;
extern s32 babyBowserBonkers_LoopSound;
extern s16 babyBowserBonkers_Winner;
extern BonkersMgHeader babyBowserBonkers_FlowData;
extern const s16 babyBowserBonkers_PreloadChars[];
extern const s16 babyBowserBonkers_PreloadChars2[];
void babyBowserBonkers_GameInit(omObjData *obj);

typedef struct BonkersCharWork {
    /* 0x00 */ char unk00[0x34];
    /* 0x34 */ f32 height;
    /* 0x38 */ f32 speedY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[4];
    /* 0x48 */ f32 radius;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[0xE];
    /* 0x60 */ f32 camAngle;
    /* 0x64 */ char unk64[0x88];
    /* 0xEC */ s32 unusedEC;
} BonkersCharWork;

extern u8 D_800D6A90_main;
extern s32 babyBowserBonkers_WinVoices[];
extern s32 babyBowserBonkers_LoseVoices[];
extern f32 babyBowserBonkers_LavaSwayAngle;
extern f32 babyBowserBonkers_LavaScroll;
extern f32 babyBowserBonkers_LavaGlowAngle;
extern s32 babyBowserBonkers_FaceFiles[];
void Hu3DModelTexScrollSet(s16, f32, f32, s32, s32);
void Hu3DModelPrimColorSet(s16, u8, u8, u8, u8);
void Hu3DModelEnvColorSet(s16, u8, u8, u8, u8);
void HuMtxRotXYZF(f32 *, f32, f32, f32);
void MgPlayerMain(omObjData *);
s32 MgPlayerMotionSet(omObjData *, u16);
u8 MgFlowStateGet(void);
void babyBowserBonkers_CpuInput(omObjData *);
void babyBowserBonkers_DollSink();
u32 babyBowserBonkers_ObjGetData(omObjData *obj);

typedef struct BonkersSpawn {
    /* 0x00 */ s16 time;
    /* 0x02 */ s16 doll;
} BonkersSpawn;

typedef struct BonkersWave {
    /* 0x00 */ s16 length;
    /* 0x02 */ s16 stay;
    /* 0x04 */ s16 waitClear;
    /* 0x06 */ s16 count;
    /* 0x08 */ BonkersSpawn *spawn;
} BonkersWave;

extern BonkersWave *babyBowserBonkers_CurWave;
extern s16 babyBowserBonkers_PushFirst;
extern s32 babyBowserBonkers_WaveOrder[4][4];
extern omObjData *D_800EC598_minigame[];
void MgFlowStateSet(s8);
void babyBowserBonkers_OvlExit(void);
void babyBowserBonkers_QuitCheck(omObjData *);
void babyBowserBonkers_ModelSwap(omObjData *, s16, s16);
void babyBowserBonkers_CharsPush(omObjData *, omObjData *, Vec *, Vec *, s16);
s32 babyBowserBonkers_DollPopUp(s32, s16, s16);
s32 babyBowserBonkers_DollsAllHidden(void);
void babyBowserBonkers_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);

extern s32 D_800A178C_main[][6];
extern s32 babyBowserBonkers_ChrVoiceBase[];
extern s32 babyBowserBonkers_WinAnims[];
extern s32 babyBowserBonkers_LoseAnims[];
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionRegister(omObjData *, u16, s32, s16, u16);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void MgPlayerHitFlagSet(omObjData *, u8, s8);
s32 HuCharDataIdGet(s16, s16);
u16 ModelRead3(s32, s32);
void babyBowserBonkers_CharMain(omObjData *);

s32 MgPlayerMotionForce(omObjData *, u16);
void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, f32, f32);
extern f32 D_800EB760_minigame;

extern BonkersDoll *babyBowserBonkers_SortedDolls[];
BonkersDoll *babyBowserBonkers_DollGet(s32);
void babyBowserBonkers_DollsSortByDist(f32, f32, BonkersDoll **);
s32 babyBowserBonkers_DollTimeLeft(s32);
s32 babyBowserBonkers_DollPickUp(BonkersDoll **, s32, s32);
s32 babyBowserBonkers_DollPickSolid(BonkersDoll **, s32, s32);
s32 babyBowserBonkers_CharIsHigh(omObjData *);

// Set up the managers, view, lights and variables.
void babyBowserBonkers_OvlEntry(void) {
    s32 camIndex;

    Hu3DAnimInit(50);
    omInitObjMan(50, 0);
    omSysObjInit();
    HmfSprInit(0x10);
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
    babyBowserBonkers_TimeLeft = 900;
    babyBowserBonkers_StateTimer = 0;
    babyBowserBonkers_FrameCount = 0;
    babyBowserBonkers_State = -1;
    babyBowserBonkers_WaveNo = 0;
    babyBowserBonkers_LoopSound = -1;
    babyBowserBonkers_Winner = -1;
    babyBowserBonkers_GameObj = omAddObj(0x20, 0, 0, -1, babyBowserBonkers_GameInit);
    memset(&babyBowserBonkers_FlowData, 0, 0x28);
    babyBowserBonkers_FlowData.messageType = 4;
    MgFlowInit(&babyBowserBonkers_FlowData);
    GMesPreload(babyBowserBonkers_PreloadChars, 1);
    GMesPreload(babyBowserBonkers_PreloadChars2, 1);
}

// Create the floor, characters, dolls and score display.
void babyBowserBonkers_GameInit(omObjData *obj) {
    obj->func = babyBowserBonkers_GameMain;
    babyBowserBonkers_FloorCreate();
    babyBowserBonkers_DollsCreate();
    babyBowserBonkers_CharsCreate();
    babyBowserBonkers_ScoresCreate();
    babyBowserBonkers_CameraCreate();
    if (_CheckFlag(10)) {
        babyBowserBonkers_DebugF = 1;
    }
}

const s16 babyBowserBonkers_PreloadChars[] = { -32142, -32141, -32160, -32143, -32141, 0 };

const s16 babyBowserBonkers_PreloadChars2[] = { -32155, -32152, -32147, -32152, -32142, -32153, 0, 0, 0, 0 };

typedef struct BonkersChar {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 score;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk06[2];
    /* 0x08 */ f32 unused08;
    /* 0x0C */ s32 voice;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec delta;
    /* 0x28 */ s16 player;
    /* 0x2A */ s16 pad;
    /* 0x2C */ s16 chr;
    /* 0x2E */ s16 cpuF;
    /* 0x30 */ s16 level;
    /* 0x32 */ s16 target;
    /* 0x34 */ s16 targetTimer;
    /* 0x36 */ s16 retargetTime;
    /* 0x38 */ f32 jumpDist;
    /* 0x3C */ s16 restScore;
    /* 0x3E */ s16 restTimer;
    /* 0x40 */ s16 playTimer;
    /* 0x42 */ s16 jumpScore;
    /* 0x44 */ f32 landX;
    /* 0x48 */ f32 landZ;
    /* 0x4C */ s16 effectNo;
    /* 0x4E */ char unk4E[2];
} BonkersChar; // sizeof 0x50

// Run the states: intro, 30 seconds of dolls, result, leave.
void babyBowserBonkers_GameMain(omObjData *obj) {
    BonkersChar *char1;
    BonkersChar *char2;
    BonkersChar *pusher1;
    BonkersChar *pusher2;
    s32 i;
    s32 row;
    s32 done = 0;
    s32 over;

    switch (babyBowserBonkers_State) {
        case BONKERS_WAIT:
            if (babyBowserBonkers_StateTimer > 0) {
                babyBowserBonkers_LoopSound = HuAudFXPlay(0x4AE);
                WipeCreateIn(0xFF, 16);
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_WIPE_IN:
            if (WipeStatGet() == 0) {
                GMesCreate(6);
                HuAudFXPlay(14);
                HuAudSeqPlay(0x36);
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_START:
            if (GMesStatGet() == 0) {
                GMesCreate(0x1A, (babyBowserBonkers_TimeLeft + 29) / 30, 0x9C, 0x20);
                MgFlowStateSet(2);
                if (babyBowserBonkers_CurWave == NULL) {
                    babyBowserBonkers_StateTimer = 3;
                    babyBowserBonkers_CurWave = (BonkersWave *)babyBowserBonkers_WaveOrder[0][0];
                }
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_PLAY:
            babyBowserBonkers_TimeLeft--;
            GMesTimerValueSet((babyBowserBonkers_TimeLeft + 29) / 30);
            if (babyBowserBonkers_TimeLeft <= 0) {
                babyBowserBonkers_TimeLeft = 0;
            }
            if (babyBowserBonkers_TimeLeft >= 60) {
                for (i = 0; i < babyBowserBonkers_CurWave->count; i++) {
                    if (babyBowserBonkers_StateTimer == babyBowserBonkers_CurWave->spawn[i].time) {
                        babyBowserBonkers_DollPopUp(babyBowserBonkers_CurWave->spawn[i].doll, 12, babyBowserBonkers_CurWave->stay);
                    }
                }
            }
            if (babyBowserBonkers_CurWave->waitClear == 0 || babyBowserBonkers_DollsAllHidden() != 0) {
                done = 1;
            }
            over = babyBowserBonkers_StateTimer >= babyBowserBonkers_CurWave->length;
            if (over & done) {
                if (babyBowserBonkers_TimeLeft >= 600) {
                    row = 0;
                } else if (babyBowserBonkers_TimeLeft >= 450) {
                    row = 1;
                } else {
                    row = babyBowserBonkers_TimeLeft < 300 ? 3 : 2;
                }
                babyBowserBonkers_WaveNo++;
                if (babyBowserBonkers_WaveNo >= 4) {
                    babyBowserBonkers_WaveNo = 0;
                }
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_CurWave = (BonkersWave *)babyBowserBonkers_WaveOrder[row][babyBowserBonkers_WaveNo];
            }
            if (babyBowserBonkers_TimeLeft <= 0) {
                GMesTimerEnd();
                GMesCreate(0x11);
                MgFlowStateSet(3);
                babyBowserBonkers_ModelSwap(D_800EC598_minigame[0], 0, 13);
                babyBowserBonkers_ModelSwap(D_800EC598_minigame[1], 0, 13);
                HuAudSeqFadeOut(120);
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_FINISH:
            if (babyBowserBonkers_StateTimer == 15) {
                if (babyBowserBonkers_LoopSound != -1) {
                    HuAudFXFadeOut(babyBowserBonkers_LoopSound, 15);
                }
                babyBowserBonkers_LoopSound = -1;
            }
            if (GMesStatGet() == 0) {
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_RESULT:
            if (babyBowserBonkers_StateTimer >= 15) {
                char1 = (BonkersChar *)babyBowserBonkers_ObjGetData(D_800EC598_minigame[0]);
                char2 = (BonkersChar *)babyBowserBonkers_ObjGetData(D_800EC598_minigame[1]);
                if (char1->score > char2->score) {
                    GMesCreate(0x16, char1->chr);
                    GwPlayer[char1->player].bonusCoin += 10;
                    babyBowserBonkers_Winner = char1->chr;
                    babyBowserBonkers_WaveNo = 0x8C;
                    char1->state = PLAYER_WON;
                    char2->state = PLAYER_LOST;
                    HuAudSeqPlay(0x67);
                    babyBowserBonkers_CameraMoveTo(D_800EC598_minigame[0]->trans.x, D_800EC598_minigame[0]->trans.y + 50.0, D_800EC598_minigame[0]->trans.z, 65535.0f, 65535.0f, 65535.0f, 600.0f, 30);
                } else if (char1->score < char2->score) {
                    GMesCreate(0x16, char2->chr);
                    GwPlayer[char2->player].bonusCoin += 10;
                    babyBowserBonkers_Winner = char2->chr;
                    babyBowserBonkers_WaveNo = 0x8C;
                    char1->state = PLAYER_LOST;
                    char2->state = PLAYER_WON;
                    HuAudSeqPlay(0x67);
                    babyBowserBonkers_CameraMoveTo(D_800EC598_minigame[1]->trans.x, D_800EC598_minigame[1]->trans.y + 50.0, D_800EC598_minigame[1]->trans.z, 65535.0f, 65535.0f, 65535.0f, 600.0f, 30);
                } else {
                    GMesCreate(0x20);
                    babyBowserBonkers_WaveNo = 0x90;
                    HuAudSeqPlay(0x6C);
                    char1->state = char2->state = PLAYER_LOST;
                }
                MgFlowStateSet(4);
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_RESULT_WAIT:
            if (GMesStatGet() == 0) {
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        case BONKERS_LEAVE:
            if (babyBowserBonkers_StateTimer >= 15) {
                WipeCreateOut(0, 16);
                HuAudSeqFadeOut(16);
                HuAudFXFadeOutAll(16);
                babyBowserBonkers_StateTimer = 0;
                babyBowserBonkers_State++;
            }
            break;
        default:
            if (WipeStatGet() == 0) {
                obj->func = babyBowserBonkers_OvlExit;
            }
            break;
    }
    pusher1 = (BonkersChar *)babyBowserBonkers_ObjGetData(D_800EC598_minigame[babyBowserBonkers_PushFirst]);
    pusher2 = (BonkersChar *)babyBowserBonkers_ObjGetData(D_800EC598_minigame[(s16)(babyBowserBonkers_PushFirst ^ 1)]);
    babyBowserBonkers_CharsPush(D_800EC598_minigame[babyBowserBonkers_PushFirst], D_800EC598_minigame[babyBowserBonkers_PushFirst ^ 1],
                                      &pusher1->delta, &pusher2->delta, 0);
    babyBowserBonkers_PushFirst ^= 1;
    babyBowserBonkers_QuitCheck(obj);
    babyBowserBonkers_FrameCount++;
    babyBowserBonkers_StateTimer++;
}

// Leave the minigame.
void babyBowserBonkers_OvlExit(void) {
    HuAudSeqStop();
    omOvlReturnEx(1);
}

extern s32 babyBowserBonkers_QuitTimer;

// Fade out when the minigame is quit.
void babyBowserBonkers_QuitCheck(omObjData *obj) {
    if (babyBowserBonkers_QuitTimer != 0) {
        if (babyBowserBonkers_QuitTimer == 1) {
            obj->func = babyBowserBonkers_OvlExit;
        }
        babyBowserBonkers_QuitTimer--;
    } else if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        babyBowserBonkers_QuitTimer = 16;
        WipeCreateOut(0, babyBowserBonkers_QuitTimer);
        HuAudSeqFadeOut(babyBowserBonkers_QuitTimer);
        HuAudFXFadeOutAll(babyBowserBonkers_QuitTimer);
    }
}

extern BonkersChar *babyBowserBonkers_Players;
extern s32 babyBowserBonkers_PlayerNos[4];
extern Vec babyBowserBonkers_StartPos[];
extern omObjData *D_800EC598_minigame[];
extern f32 D_800EB744_minigame;
extern f32 D_800EB748_minigame;
extern f32 D_800EB774_minigame;
void MgShadowTypeSet(s8);
void MgPhysicsInit(void);
void babyBowserBonkers_CharInit(omObjData *);
void babyBowserBonkers_ObjSetData(omObjData *, u32);

// Create the two players' characters.
void babyBowserBonkers_CharsCreate(void) {
    s32 chosen[2];
    BonkersChar *entry;
    s32 i;
    s32 j;
    s32 k;
    s32 used;
    s32 min;

    chosen[0] = -1;
    chosen[1] = -1;
    entry = babyBowserBonkers_Players = HuMemAllocTag(0xA0, 31000);
    memset(entry, 0, 0xA0);
    for (i = 0; i < 2; i++) {
        for (j = 0, min = 99; j < 4; j++) {
            used = 0;
            for (k = 0; k < i; k++) {
                if (chosen[k] == babyBowserBonkers_PlayerNos[j]) {
                    used = 1;
                }
            }
            if (used == 0 && GwPlayer[babyBowserBonkers_PlayerNos[j]].group < min) {
                min = GwPlayer[babyBowserBonkers_PlayerNos[j]].group;
                babyBowserBonkers_Players[i].player = babyBowserBonkers_PlayerNos[j];
            }
        }
        chosen[i] = babyBowserBonkers_Players[i].player;
    }
    MgShadowTypeSet(1);
    MgPhysicsInit();
    D_800EB744_minigame = 1.4f;
    D_800EB748_minigame = 0.14f;
    D_800EB774_minigame = 1.46f;
    for (i = 0; i < 2; i++, entry++) {
        entry->index = i;
        D_800EC598_minigame[D_800EC280_minigame] = omAddObj(16, 14, 60, -1, babyBowserBonkers_CharInit);
        D_800EC598_minigame[D_800EC280_minigame]->trans.x = babyBowserBonkers_StartPos[i].x;
        D_800EC598_minigame[D_800EC280_minigame]->trans.z = babyBowserBonkers_StartPos[i].z;
        D_800EC598_minigame[D_800EC280_minigame]->trans.y = 39.100002f;
        babyBowserBonkers_ObjSetData(D_800EC598_minigame[D_800EC280_minigame], (u32)entry);
        D_800EC280_minigame++;
    }
}

// Load one character's models and animations.
void babyBowserBonkers_CharInit(omObjData *obj) {
    BonkersChar *entry = (BonkersChar *)babyBowserBonkers_ObjGetData(obj);
    BonkersCharWork *work;
    s32 winAnim;
    s16 player = entry->player;
    s16 chr;
    s32 charDir;
    s32 modelFile;
    s32 extraModelFile;
    s16 i;

    entry->chr = (chr = GwPlayer[player].chr);
    entry->pad = GwPlayer[player].pad;
    entry->cpuF = GwPlayer[player].stat & 1;
    entry->level = GwPlayer[player].cpu_difficulty;
    charDir = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][1];
    extraModelFile = D_800A178C_main[chr][2];
    MgPlayerCreate(obj, charDir, modelFile, player, 0x289, 0x299);
    work = obj->data;
    work->flags &= ~1;
    work->unusedEC = 0;
    obj->model[3] = ModelRead3(3, 0x68D);
    obj->model[4] = ModelRead3(4, 0x68D);
    for (i = 0; i < 3; i++) {
        obj->model[i + 7] = ModelRead3(8, 0x68D);
    }
    obj->model[13] = ModelRead3(charDir | extraModelFile, 0x28D);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 19);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x14, HuCharDataIdGet(chr, 0x1D), 0, 0);
    MgPlayerMotionRegisterData(obj, 4, HuCharDataIdGet(chr, 0x1E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegister(obj, 0x21, HuCharDataIdGet(chr, 0x23), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x22, HuCharDataIdGet(chr, 0x24), 2, 0);
    winAnim = rand8() & 1;
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, babyBowserBonkers_WinAnims[winAnim]), 1, 120);
    entry->voice = babyBowserBonkers_ChrVoiceBase[chr] | babyBowserBonkers_WinAnims[winAnim];
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, babyBowserBonkers_LoseAnims[rand8() & 1]), 1, 120);
    MgPlayerMotionSet(obj, 0);
    MgPlayerHitFlagSet(obj, 0, 2);
    entry->pos.x = entry->delta.x = 0.0f;
    entry->score = 0;
    entry->state = PLAYER_NONE;
    entry->target = -1;
    entry->targetTimer = 0;
    entry->retargetTime = 0;
    entry->jumpDist = 1000.0 - entry->level * 225.0;
    entry->unused08 = 0.0f;
    entry->restScore = entry->level * 6 + (rand8() % 4 + 4);
    entry->restTimer = 0;
    entry->playTimer = 0;
    entry->jumpScore = 0;
    entry->landX = entry->landZ = 0.0f;
    obj->func = babyBowserBonkers_CharMain;
}

// Move and animate one character.
void babyBowserBonkers_CharMain(omObjData *obj) {
    BonkersChar *entry = (BonkersChar *)babyBowserBonkers_ObjGetData(obj);
    BonkersCharWork *work = obj->data;
    f32 rotY;

    entry->pos.x = obj->trans.x;
    entry->pos.y = obj->trans.y;
    entry->pos.z = obj->trans.z;
    work->flags |= 0x8000;
    switch (MgFlowStateGet()) {
        case 2:
            if (work->speedY != 1000.0f) {
                obj->trans.y -= 1.5000000596046448;
            }
            if (entry->cpuF != 0) {
                babyBowserBonkers_CpuInput(obj);
            }
            break;
        case 3:
            work->rotY = babyBowserBonkers_AngleStep(0.0f, work->rotY, 15.0f);
            break;
        case 4:
            switch (entry->state) {
                case 0:
                    if (MgPlayerMotionSet(obj, 0xD) != 0) {
                        HuCharTexAnimLoad(obj->model[0], 2, entry->chr, babyBowserBonkers_WinVoices[entry->chr]);
                        CharVoicePlayPanPlayer(entry->voice, -1, entry->index);
                        entry->state = PLAYER_NONE;
                    }
                    break;
                case 1:
                    if (MgPlayerMotionSet(obj, 0xE) != 0) {
                        HuCharTexAnimLoad(obj->model[0], 2, entry->chr, babyBowserBonkers_LoseVoices[entry->chr]);
                        entry->state = PLAYER_NONE;
                    }
                    break;
            }
            break;
    }
    rotY = work->rotY;
    MgPlayerMain(obj);
    entry->delta.x = obj->trans.x - entry->pos.x;
    entry->delta.y = obj->trans.y - entry->pos.y;
    entry->delta.z = obj->trans.z - entry->pos.z;
    work->rotY = babyBowserBonkers_AngleStep(work->rotY, rotY, 30.0f);
    HuMtxRotXYZF(HmfModelData[obj->model[0]].mtx, 0.0f, work->rotY, 0.0f);
}

// Set the stick and A button for a CPU player.
void babyBowserBonkers_CpuInput(omObjData *obj) {
    BonkersChar *entry = (BonkersChar *)babyBowserBonkers_ObjGetData(obj);
    BonkersCharWork *work = obj->data;
    BonkersDoll *doll;
    HmfModel *model;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 speed;
    s32 restsNow;
    s32 pickFrom;
    s32 i;

    D_800CDA7C_main[entry->pad] = D_800D5558_main[entry->pad] = 0;
    D_800CBB6E_main[entry->pad] = 0;
    D_800D20A1_main[entry->pad] = 0;
    if (babyBowserBonkers_TimeLeft >= 450) {
        restsNow = entry->restScore / 2 <= entry->score;
    } else {
        restsNow = entry->restScore <= entry->score;
    }
    if (work->speedY != 1000.0f) {
        entry->jumpScore = entry->score;
    }
    if (entry->jumpScore < entry->score && (restsNow || entry->level == 0)) {
        dx = entry->landX - obj->trans.x;
        dz = entry->landX - obj->trans.z; // the game uses landX here too
        dist = sqrtf(dx * dx + dz * dz);
        if (dist != 0.0f) {
            dx /= dist;
            dz /= dist;
        } else {
            dx = dz = 0.0f;
        }
        speed = dist / 100.0;
        if (speed >= 1.0f) {
            speed = 1.0f;
        }
        D_800CBB6E_main[entry->pad] = dx * 64.0f * speed;
        D_800D20A1_main[entry->pad] = -(dz * 64.0f * speed);
        D_800CDA7C_main[entry->pad] |= 0x8000;
        D_800D5558_main[entry->pad] = 0;
        return;
    }
    if (restsNow) {
        if (entry->restTimer != 0) {
            D_800CBB6E_main[entry->pad] = 0;
            D_800D20A1_main[entry->pad] = 0;
            if (!(entry->restTimer & 7) && entry->target != -1) {
                D_800D5558_main[entry->pad] |= 0x8000;
                D_800CDA7C_main[entry->pad] |= 0x8000;
            }
            entry->restTimer--;
            if (entry->restTimer <= 0) {
                entry->playTimer = rand8() % 15 + 15.0f + entry->level * 5;
                entry->restTimer = 0;
            }
            return;
        }
        entry->playTimer--;
        if (entry->playTimer <= 0) {
            entry->restTimer = rand8() % 15 + 15.0f - entry->level * 5;
            entry->playTimer = 0;
        }
    }
    if (entry->target != -1) {
        doll = babyBowserBonkers_DollGet(entry->target);
        if (doll == NULL) {
            entry->target = -1;
            return;
        }
        model = &HmfModelData[doll->model];
        dx = model->pos.x - obj->trans.x;
        dz = model->pos.z - obj->trans.z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < 150.0 && dist > 50.0 && entry->targetTimer >= 12 - entry->level * 2 && babyBowserBonkers_CharIsHigh(obj) == 0 && doll->solid != 0) {
            D_800D5558_main[entry->pad] |= 0x8000;
        }
        if (work->speedY != 1000.0f) {
            D_800CDA7C_main[entry->pad] |= 0x8000;
        } else if ((babyBowserBonkers_DollTimeLeft(doll->id) < 15.0f && entry->targetTimer >= entry->retargetTime && entry->jumpDist <= dist) || (restsNow && !(rand8() & 15))) {
            babyBowserBonkers_DollsSortByDist(obj->trans.x, obj->trans.z, babyBowserBonkers_SortedDolls);
            for (i = 0; i < 14; i++) {
                if (babyBowserBonkers_DollTimeLeft(babyBowserBonkers_SortedDolls[i]->id) >= 225) {
                    f32 dx2;
                    f32 dz2;

                    model = &HmfModelData[babyBowserBonkers_SortedDolls[i]->model];
                    dx2 = model->pos.x - obj->trans.x;
                    dz2 = model->pos.z - obj->trans.z;
                    if (sqrtf(dx2 * dx2 + dz2 * dz2) <= entry->jumpDist) {
                        entry->target = i; // the place in the sorted list, not the doll's number
                        return;
                    }
                }
            }
        }
        if (doll->state != DOLL_SQUASHED && doll->state != DOLL_VANISHING && (doll->solid != 0 || babyBowserBonkers_CharIsHigh(obj) != 0)) {
            if (dist != 0.0f) {
                dx /= dist;
                dz /= dist;
            } else {
                dx = dz = 0.0f;
            }
            speed = dist / 100.0;
            if (speed >= 1.0f) {
                speed = 1.0f;
            }
            D_800CBB6E_main[entry->pad] = dx * 64.0f * speed;
            D_800D20A1_main[entry->pad] = -(dz * 64.0f * speed);
        } else {
            if (entry->targetTimer >= entry->retargetTime) {
                entry->target = -1;
            } else {
                if (dist != 0.0f) {
                    dx /= dist;
                    dz /= dist;
                } else {
                    dx = dz = 0.0f;
                }
                speed = dist / 100.0;
                if (speed >= 1.0f) {
                    speed = 1.0f;
                }
                D_800CBB6E_main[entry->pad] = dx * 64.0f * speed;
                D_800D20A1_main[entry->pad] = -(dz * 64.0f * speed);
            }
        }
    } else {
        babyBowserBonkers_DollsSortByDist(obj->trans.x, obj->trans.z, babyBowserBonkers_SortedDolls);
        pickFrom = 7 - (s32)(entry->level * 1.5f);
        if (pickFrom <= 0) {
            pickFrom = 1;
        }
        entry->target = babyBowserBonkers_DollPickUp(babyBowserBonkers_SortedDolls, pickFrom, (s16)(entry->index ^ 1));
        if (entry->target == -1) {
            entry->target = babyBowserBonkers_DollPickSolid(babyBowserBonkers_SortedDolls, pickFrom, (s16)(entry->index ^ 1));
        }
        entry->retargetTime = 39.0f - entry->level * 7.5f;
        entry->targetTimer = 0;
    }
    entry->targetTimer++;
}

u32 babyBowserBonkers_ObjGetData(omObjData *obj);
typedef struct BonkersStompView {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 score;
    /* 0x04 */ char unk04[0x40];
    /* 0x44 */ f32 landX;
    /* 0x48 */ f32 landZ;
} BonkersStompView;

// Count a stomp and remember where it happened.
void babyBowserBonkers_CharScore(omObjData *obj, f32 landX, f32 landZ) {
    BonkersStompView *work = (BonkersStompView *)babyBowserBonkers_ObjGetData(obj);

    work->score++;
    work->landX = landX;
    work->landZ = landZ;
    babyBowserBonkers_ScoreSet(work->index, work->score);
}

// Test if a character is high enough to stomp.
s32 babyBowserBonkers_CharIsHigh(omObjData *obj) {
    if (obj->trans.y >= 44.1000009328126907) {
        return TRUE;
    }
    return FALSE;
}

// Swap the shape data of two of a character's models.
void babyBowserBonkers_ModelSwap(omObjData *obj, s16 a, s16 b) {
    HmfModel *first = &HmfModelData[obj->model[a]];
    HmfModel *second = &HmfModelData[obj->model[b]];
    HmfData *hmf = first->hmf;

    first->hmf = second->hmf;
    second->hmf = hmf;
}

// Keep two characters apart and inside the walls.
void babyBowserBonkers_CharsPush(omObjData *a, omObjData *b, Vec *deltaA, Vec *deltaB, s16 swapped) {
    omObjData *first;
    omObjData *second;
    BonkersCharWork *work1;
    BonkersCharWork *work2;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 reach;
    f32 limit;
    f32 pushX;
    f32 pushZ;
    u16 hit = 0;
    s32 still;

    if (swapped == 0) {
        if ((deltaA->x != 0.0f || deltaA->z != 0.0f) && deltaB->x == 0.0f && deltaB->z == 0.0f) {
            first = a;
            second = b;
        } else if ((deltaB->x != 0.0f || deltaB->z != 0.0f) && deltaA->x == 0.0f && deltaA->z == 0.0f) {
            first = b;
            second = a;
        } else if (a->trans.y > b->trans.y) {
            first = a;
            second = b;
        } else if (b->trans.y > a->trans.y) {
            first = b;
            second = a;
        } else {
            first = a;
            second = b;
        }
    } else {
        first = a;
        second = b;
    }
    work1 = first->data;
    work2 = second->data;
    dx = first->trans.x - second->trans.x;
    dz = first->trans.z - second->trans.z;
    dist = sqrtf(dx * dx + dz * dz);
    reach = (work1->radius + work2->radius) * 0.75f;
    if (dist < reach && first->trans.y >= second->trans.y && first->trans.y <= second->trans.y + work2->height) {
        if (dist != 0.0f) {
            dist = reach / dist;
        } else {
            if (reach == 0.0f) {
                dx = dz = 0.0f;
            } else {
                if (second->trans.x >= 0.0f) {
                    dx = reach / 1.4142f;
                } else {
                    dx = -reach / 1.4142f;
                }
                if (second->trans.z >= 0.0f) {
                    dz = reach / 1.4142f;
                } else {
                    dz = -reach / 1.4142f;
                }
            }
            dist = 1.0f;
        }
        first->trans.x = dx * dist + second->trans.x;
        first->trans.z = dz * dist + second->trans.z;
        hit = 1;
    }
    pushX = pushZ = 0.0f;
    limit = 469.9999809265137 - work1->radius;
    if (first->trans.x > limit) {
        pushX = limit - first->trans.x;
        first->trans.x = limit;
    } else if (first->trans.x < -limit) {
        pushX = -limit - first->trans.x;
        first->trans.x = -limit;
    }
    if (first->trans.z > limit) {
        pushZ = limit - first->trans.x; // the game uses x here
        first->trans.z = limit;
    } else if (first->trans.z < -limit) {
        pushZ = -limit - first->trans.x;
        first->trans.z = -limit;
    }
    limit = 469.9999809265137 - work2->radius;
    if (second->trans.x > limit) {
        second->trans.x = limit;
    } else if (second->trans.x < -limit) {
        second->trans.x = -limit;
    }
    if (second->trans.z > limit) {
        second->trans.z = limit;
    } else if (second->trans.z < -limit) {
        second->trans.z = -limit;
    }
    still = (pushX == 0.0f) & (pushZ == 0.0f);
    if (!still) {
        if (hit) {
            dx = first->trans.x - second->trans.x;
            dz = first->trans.z - second->trans.z;
            if (sqrtf(dx * dx + dz * dz) < reach && first->trans.y >= second->trans.y && first->trans.y <= work2->height * 0.5f + second->trans.y) {
                second->trans.x += pushX;
                second->trans.z += pushZ;
                if (second->trans.x > limit) {
                    second->trans.x = limit;
                } else if (second->trans.x < -limit) {
                    second->trans.x = -limit;
                }
                if (second->trans.z > limit) {
                    second->trans.z = limit;
                } else if (second->trans.z < -limit) {
                    second->trans.z = -limit;
                }
            }
            if (swapped == 0) {
                babyBowserBonkers_CharsPush(second, first, NULL, NULL, 1);
            }
        }
    }
}

// Add the floor object.
void babyBowserBonkers_FloorCreate(void) {
    omObjData *obj = omAddObj(1, 16, 0, -1, babyBowserBonkers_FloorInit);

    D_800EC1C0_minigame[D_800EBE28_minigame++] = obj;
    MgStageObjSet(0);
}

typedef struct BonkersPlayerWork {
    /* 0x00 */ char unk00[3];
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ char unk05[0xAF];
} BonkersPlayerWork; // sizeof 0xB4
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjBoxSet(omObjData *, f32, f32, f32, f32, f32);
void babyBowserBonkers_FloorMain(omObjData *);

// Set up the floor's collision and its lava, grid and net models.
void babyBowserBonkers_FloorInit(omObjData *obj) {
    BonkersPlayerWork *work;

    obj->data = work = HuMemAllocTag(sizeof(BonkersPlayerWork), 31000);
    memset(work, 0, sizeof(BonkersPlayerWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 1.0f);
    MgFloorGripSet(obj, 10.0f);
    MgObjBoxSet(obj, 39.100002f, -939.99994f, -939.99994f, 939.99994f, 939.99994f);
    obj->model[0] = ModelRead(0x560000, 0x10099);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    omSetStatBit(obj, 0xA0);
    obj->model[1] = ModelRead(0x560001, 0x99);
    obj->model[2] = ModelRead(0x560002, 0x99);
    obj->func = babyBowserBonkers_FloorMain;
}

// Scroll and pulse the lava.
void babyBowserBonkers_FloorMain(omObjData *obj) {
    Hu3DModelTexScrollSet(obj->model[0], sindf(babyBowserBonkers_LavaSwayAngle) * 15.0f, -babyBowserBonkers_LavaScroll, 0x40, 0x40);
    Hu3DModelPrimColorSet(obj->model[0], (u32)(cosdf(babyBowserBonkers_LavaGlowAngle) * 32.0f + 32.0f), 0, 0,
                       (u32)(cosdf(babyBowserBonkers_LavaGlowAngle) * 32.0f + 32.0f));
    Hu3DModelEnvColorSet(obj->model[0], 0x40, 0x20, 0x20, 0);
    if (omPauseChk() + D_800D6A90_main == 0) {
        babyBowserBonkers_LavaSwayAngle += 0.5f;
        if (babyBowserBonkers_LavaSwayAngle >= 360.0f) {
            babyBowserBonkers_LavaSwayAngle -= 360.0f;
        }
        babyBowserBonkers_LavaScroll += 0.2f;
        if (babyBowserBonkers_LavaScroll >= 64.0f) {
            babyBowserBonkers_LavaScroll -= 64.0f;
        }
        babyBowserBonkers_LavaGlowAngle += 2.4f;
        if (babyBowserBonkers_LavaGlowAngle >= 360.0f) {
            babyBowserBonkers_LavaGlowAngle -= 360.0f;
        }
    }
}

// 0 for the middle of the floor, else the corner quarter 1 to 4.
s32 babyBowserBonkers_ZoneGet(f32 x, f32 z) {
    if (__builtin_fabs(x) < 200.0 && __builtin_fabs(z) < 200.0) {
        return 0;
    }
    if (x > 0.0f) {
        if (z > 0.0f) {
            return 1;
        }
        return 2;
    }
    if (z > 0.0f) {
        return 3;
    }
    return 4;
}

// Allocate the dolls and add their objects.
void babyBowserBonkers_DollsCreate(void) {
    BonkersDoll *entries = HuMemAllocTag(0x2A0, 31000);

    babyBowserBonkers_Dolls = entries;
    memset(entries, 0, 0x2A0);
    omAddObj(2, 8, 0, -1, babyBowserBonkers_DollsInit);
    babyBowserBonkers_WavesShuffle();
}

extern Vec babyBowserBonkers_DollPos[];
void babyBowserBonkers_DollsMain(void);
void babyBowserBonkers_DollHidden(BonkersDoll *entry);

// Load the doll model and place all 14.
void babyBowserBonkers_DollsInit(omObjData *obj) {
    BonkersDoll *entry;
    s32 i;

    obj->func = babyBowserBonkers_DollsMain;
    entry = babyBowserBonkers_Dolls;
    for (i = 0; i < 14; i++, entry++) {
        if (i == 0) {
            entry->model = ModelRead(0x560003, 0x299);
        } else {
            entry->model = Hu3DModelLink(babyBowserBonkers_Dolls->model);
        }
        entry->id = i;
        entry->solid = -1;
        entry->bonkedBy = 0;
        entry->upFrames = 0;
        entry->riseFrames = 0;
        entry->timer = 0;
        entry->state = 0;
        entry->animDelay = 0;
        entry->twist = 0;
        entry->twistAngle = 0;
        entry->riseY = 0;
        entry->baseY = babyBowserBonkers_DollPos[i].y - 110.000002384185791;
        entry->radius = 65.0f;
        entry->height = 70.0f;
        entry->prev = babyBowserBonkers_DollHidden;
        entry->func = babyBowserBonkers_DollHidden;
        Hu3DModelPosSet(entry->model, babyBowserBonkers_DollPos[i].x, babyBowserBonkers_DollPos[i].y, babyBowserBonkers_DollPos[i].z - 20.0000002980232239);
    }
}

s16 babyBowserBonkers_DollStompCheck();
void babyBowserBonkers_DollSquash();
typedef struct BonkersDollUpdateView {
    /* 0x00 */ char pad0[2];
    /* 0x02 */ s16 model;
    /* 0x04 */ s16 solid;
    /* 0x06 */ char pad6[2];
    /* 0x08 */ s16 bonkedBy;
    /* 0x0A */ u16 timer;
    /* 0x0C */ char padC[0xC];
    /* 0x18 */ f32 riseY;
    /* 0x1C */ f32 baseY;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 height;
    /* 0x28 */ void (*prev)();
    /* 0x2C */ void (*func)();
} BonkersDollUpdateView;

// Run each doll's state and check for stomps.
void babyBowserBonkers_DollsMain(void) {
    BonkersDollUpdateView *e = (BonkersDollUpdateView *)babyBowserBonkers_Dolls;
    HmfModel *m;
    s32 i;

    for (i = 0; i < 14; i++, e++) {
        m = &HmfModelData[e->model];
        if (e->func != NULL) {
            e->func(e);
        }
        m->pos.y = e->baseY + e->riseY;
        if (e->solid != 0) {
            e->bonkedBy = babyBowserBonkers_DollStompCheck(e);
            if (e->bonkedBy != -1) {
                HuAudFXPlay(0x4AD);
                e->func = babyBowserBonkers_DollSquash;
            }
        }
        if (m->unk44 < 0.0f && m->unk40 + m->unk44 <= 0.0f) {
            m->unk44 = 0.0f;
        }
        if (e->prev == e->func) {
            e->timer++;
        } else {
            e->prev = e->func;
            e->timer = 0;
        }
    }
}

// Bounce a character off a doll; returns who landed on it or -1.
s16 babyBowserBonkers_DollStompCheck(BonkersDollUpdateView *doll) {
    s16 order[12];
    HmfModel *model;
    omObjData *obj;
    BonkersCharWork *work;
    BonkersChar *entry;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 reach;
    s16 stickX;
    s16 stickY;
    s16 i;
    s8 rawX;
    s8 rawY;
    s16 pad;

    if (babyBowserBonkers_FrameCount & 1) {
        for (i = 0; i < D_800EC280_minigame; i++) {
            order[i] = i;
        }
    } else {
        for (i = 0; i < D_800EC280_minigame; i++) {
            order[i] = D_800EC280_minigame - i - 1;
        }
    }
    model = &HmfModelData[doll->model];
    for (i = 0; i < D_800EC280_minigame; i++) {
        obj = D_800EC598_minigame[order[i]];
        work = obj->data;
        entry = (BonkersChar *)babyBowserBonkers_ObjGetData(obj);
        dx = obj->trans.x - model->pos.x;
        dz = obj->trans.z - model->pos.z;
        dist = sqrtf(dx * dx + dz * dz);
        reach = work->radius + doll->radius;
        if (obj->trans.y + work->height < model->pos.y) {
            continue;
        }
        if (doll->height * model->scale.y + model->pos.y < obj->trans.y) {
            continue;
        }
        if (dist < reach) {
            if (work->speedY == 1000.0f) {
                obj->trans.y = doll->height * 1.2f + model->pos.y;
                MgPlayerMotionForce(obj, 6);
                work->speedY = -D_800EB744_minigame;
                work->flags &= ~0x80;
                work->speed = 0.0f;
                MgPlayerEffectPlay(obj, entry->effectNo + 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                omVibrate(entry->player, 10, 0, 10);
                entry->effectNo++;
                if (entry->effectNo >= 3) {
                    entry->effectNo = 0;
                }
                babyBowserBonkers_CharScore(obj, model->pos.x, model->pos.z);
                return order[i];
            } else {
                obj->trans.y = doll->height * 1.2f + model->pos.y;
                pad = GwPlayer[order[i]].pad;
                rawX = D_800CBB6E_main[pad];
                stickX = rawX;
                stickX = abs(rawX) < 9 ? 0 : stickX;
                rawY = D_800D20A1_main[pad];
                stickY = rawY;
                stickY = abs(rawY) < 9 ? 0 : stickY;
                if (stickX != 0 || stickY != 0) {
                    if (stickX > 60) {
                        stickX = 60;
                    } else if (stickX < -60) {
                        stickX = -60;
                    }
                    if (stickY > 60) {
                        stickY = 60;
                    } else if (stickY < -60) {
                        stickY = -60;
                    }
                    work->rotY = atan2df(stickX, -stickY) + work->camAngle;
                    work->speed = D_800EB760_minigame * 0.5f * (sqrtf(stickX * stickX + stickY * stickY) / 60.0f);
                }
                MgPlayerMotionForce(obj, 6);
                work->flags &= ~0x80;
                if ((u16)D_800CDA7C_main[pad] & 0x8000) {
                    work->speedY = -D_800EB744_minigame;
                } else {
                    work->speedY = -D_800EB744_minigame * 0.75f;
                }
                MgPlayerEffectPlay(obj, entry->effectNo + 7, obj->trans.x, obj->trans.y, obj->trans.z, 0.0f, 0.0f);
                omVibrate(entry->player, 10, 0, 10);
                entry->effectNo++;
                if (entry->effectNo >= 3) {
                    entry->effectNo = 0;
                }
                babyBowserBonkers_CharScore(obj, model->pos.x, model->pos.z);
                return order[i];
            }
        }
    }
    return -1;
}

// Keep the doll under the floor.
void babyBowserBonkers_DollHidden(BonkersDoll *entry) {
    HmfModel *model = &HmfModelData[entry->model];

    entry->state = DOLL_HIDDEN;
    entry->solid = 0;
    entry->bonkedBy = -1;
    entry->riseY = 0.0f;
    model->unk18 |= 4;
}

void babyBowserBonkers_DollUp(BonkersDoll *entry);

// The doll comes up.
void babyBowserBonkers_DollRise(BonkersDoll *entry) {
    HmfModel *model = &HmfModelData[entry->model];
    f32 t;
    f32 scale;

    entry->state = DOLL_RISING;
    if (entry->riseFrames != 0) {
        t = (f32)entry->timer / (f32)entry->riseFrames;
    } else {
        t = 1.0f;
    }
    entry->riseY = t * 110.0f;
    scale = t * 0.8f + 0.2f;
    model->scale.x = scale;
    model->scale.y = scale;
    model->scale.z = scale;
    if (t > 0.3f) {
        entry->solid = 0;
    } else {
        entry->solid = 1;
    }
    if (entry->animDelay != 0 && entry->timer >= 7 && model->unk44 == 0.0f) {
        entry->animDelay--;
        if (entry->animDelay <= 0) {
            model->unk44 = 1.0f;
            model->unk40 = 0.0f;
        } else {
            entry->timer--;
        }
    }
    if (t >= 1.0f) {
        entry->timer = 0;
        entry->func = babyBowserBonkers_DollUp;
    }
}

// The doll waits, sometimes twisting.
void babyBowserBonkers_DollUp(BonkersDoll *entry) {
    HmfModel *model = &HmfModelData[entry->model];

    entry->state = DOLL_UP;
    entry->solid = 1;
    switch (entry->twist) {
        case 1:
            if (entry->twistAngle < 20.0f) {
                entry->twistAngle += 2.5f;
            }
            model->rot.y = sindf((f32)entry->timer / (f32)entry->upFrames * 720.0f) * entry->twistAngle;
            break;
        case 2:
        case 3:
            if (entry->twistAngle < 20.0f) {
                entry->twistAngle += 2.5f;
            }
            model->rot.y = -(sindf((f32)entry->timer / (f32)entry->upFrames * 720.0f) * entry->twistAngle);
            break;
    }
    if (entry->timer >= entry->upFrames - 7 && model->unk44 >= 0.0f) {
        model->unk44 = -1.5f;
        model->unk40 = 30.0f;
    }
    if (entry->timer >= entry->upFrames) {
        entry->timer = 0;
        entry->func = babyBowserBonkers_DollSink;
    }
}

typedef struct BonkersDollSinkView {
    char pad0[2];
    s16 model;
    s16 solid;
    s16 state;
    s16 bonkedBy;
    s16 timer;
    s16 riseFrames;
    char pad0E[0xA];
    f32 riseY;
    char pad1C[0x10];
    void (*func)();
} BonkersDollSinkView;

// The doll goes back down.
void babyBowserBonkers_DollSink(BonkersDollSinkView *entry) {
    HmfModel *model = &HmfModelData[entry->model];
    f32 t;
    f32 scale;

    entry->state = DOLL_SINKING;
    if (entry->riseFrames != 0) {
        t = (f32)entry->timer / (f32)entry->riseFrames;
    } else {
        t = 1.0f;
    }
    entry->riseY = (1.0f - t) * 110.0f;
    scale = (1.0f - t) * 0.8f + 0.2f;
    model->scale.x = scale;
    model->scale.y = scale;
    model->scale.z = scale;
    if (t < 0.3f) {
        entry->solid = 0;
    } else {
        entry->solid = 1;
    }
    if (t >= 1.0f) {
        model->unk18 |= 4;
        entry->timer = 0;
        entry->func = babyBowserBonkers_DollHidden;
    }
}

typedef struct BonkersDollSquashView {
    char pad0[2];
    s16 model;
    s16 solid;
    s16 state;
    char pad8[2];
    s16 timer;
    char padC[0xC];
    f32 riseY;
    char pad1C[0x10];
    void (*func)();
} BonkersDollSquashView;
void babyBowserBonkers_DollVanish(BonkersDollSquashView *block);

// A stomped doll is squashed flat.
void babyBowserBonkers_DollSquash(BonkersDollSquashView *doll) {
    HmfModel *model = &HmfModelData[doll->model];
    f32 t;

    doll->state = DOLL_SQUASHED;
    doll->solid = 0;
    doll->riseY = 110.0f;
    t = 1.0f - doll->timer / 5.0f;
    if (t <= 0.0f) {
        t = 0.0f;
    }
    model->scale.x = 1.0f;
    model->scale.z = 1.0f;
    model->scale.y = 0.4f - t * 0.35f;
    model->unk44 = 0.0f;
    if (doll->timer >= 15.0f) {
        doll->timer = 0;
        doll->func = babyBowserBonkers_DollVanish;
    }
}

// A squashed doll shrinks away.
void babyBowserBonkers_DollVanish(BonkersDollSquashView *doll) {
    HmfModel *model = &HmfModelData[doll->model];

    doll->state = DOLL_VANISHING;
    doll->solid = 0;
    doll->riseY -= 110.0f / 12.0f;
    model->scale.x = model->scale.z -= 0.2f;
    if (model->scale.x <= 0.1f) {
        model->scale.x = model->scale.z = 0.0f;
    }
    if (doll->riseY <= 0.0f) {
        model->unk18 |= 4;
        model->scale.y = 1.0f;
        doll->timer = 0;
        doll->func = babyBowserBonkers_DollHidden;
    }
}

typedef struct BonkersDollPopUpView {
    /* 0x00 */ char pad0[2];
    /* 0x02 */ s16 model;
    /* 0x04 */ char pad4[2];
    /* 0x06 */ s16 state;
    /* 0x08 */ char pad8[2];
    /* 0x0A */ s16 timer;
    /* 0x0C */ s16 riseFrames;
    /* 0x0E */ s16 upFrames;
    /* 0x10 */ s16 animDelay;
    /* 0x12 */ s16 twist;
    /* 0x14 */ s32 twistAngle;
    /* 0x18 */ char pad18[0x14];
    /* 0x2C */ void (*func)();
} BonkersDollPopUpView; // sizeof 0x30
void babyBowserBonkers_DollRise();

// Raise a hidden doll; returns -1 if it cannot.
s32 babyBowserBonkers_DollPopUp(s32 index, s16 riseFrames, s16 upFrames) {
    BonkersDollPopUpView *e;
    HmfModel *model;

    if (index >= 14) {
        return -1;
    }
    if (index < 0) {
        return -1;
    }
    e = (BonkersDollPopUpView *)&babyBowserBonkers_Dolls[index];
    model = &HmfModelData[e->model];
    if (e->state != DOLL_HIDDEN) {
        return -1;
    }
    e->riseFrames = riseFrames;
    e->upFrames = upFrames;
    e->timer = 0;
    e->animDelay = 15;
    e->twistAngle = 0;
    if (!(rand8() & 3)) {
        e->twist = rand8() % 3 + 1;
    } else {
        e->twist = 0;
    }
    e->func = babyBowserBonkers_DollRise;
    model->unk18 &= ~4;
    model->unk40 = model->unk44 = model->rot.x = model->rot.y = model->rot.z = 0.0f;
    return index;
}

// Get a doll by number.
BonkersDoll *babyBowserBonkers_DollGet(s32 index) {
    if (index >= 14) {
        return NULL;
    }
    if (index < 0) {
        return NULL;
    }
    return &babyBowserBonkers_Dolls[index];
}

// List the dolls from nearest to farthest.
void babyBowserBonkers_DollsSortByDist(f32 x, f32 z, BonkersDoll **list) {
    s32 i;
    s32 j;
    HmfModel *a;
    HmfModel *b;
    BonkersDoll *tmp;
    f32 dist;
    f32 dx;
    f32 dz;

    for (i = 0; i < 14; i++) {
        list[i] = &babyBowserBonkers_Dolls[i];
    }
    for (i = 0; i < 13; i++) {
        for (j = i + 1; j < 14; j++) {
            a = &HmfModelData[list[i]->model];
            b = &HmfModelData[list[j]->model];
            dx = a->pos.x - x;
            dz = a->pos.z - z;
            dist = sqrtf(dx * dx + dz * dz);
            dx = b->pos.x - x;
            dz = b->pos.z - z;
            if (sqrtf(dx * dx + dz * dz) < dist) {
                tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }
}

// Test if a doll will stay up for some frames.
s32 babyBowserBonkers_DollIsUpFor(BonkersDoll *entry, s32 time) {
    if (entry->bonkedBy != 0) {
        switch (entry->state) {
            case DOLL_RISING:
                return 1;
            case DOLL_UP:
                if (entry->timer > entry->upFrames - time) {
                    return 1;
                }
                break;
        }
    }
    return 0;
}

// Frames a doll has left.
s32 babyBowserBonkers_DollTimeLeft(s32 index) {
    BonkersDoll *entry = &babyBowserBonkers_Dolls[index];

    if (entry->bonkedBy != 0) {
        switch (entry->state) {
            case 1:
                return entry->upFrames;
            case 2:
                return entry->upFrames - entry->timer;
        }
        return 0;
    }
    return 0;
}

// Pick a random near doll that stays up, away from the other player.
s32 babyBowserBonkers_DollPickUp(BonkersDoll **entries, s32 max, s32 otherIndex) {
    s32 ids[16];
    s32 zone;
    s32 i;
    s32 count;
    HmfModel *model;

    zone = babyBowserBonkers_ZoneGet(D_800EC598_minigame[otherIndex]->trans.x, D_800EC598_minigame[otherIndex]->trans.z);
    for (i = 0, count = 0; i < 14; i++) {
        model = &HmfModelData[entries[i]->model];
        if (babyBowserBonkers_DollIsUpFor(entries[i], 9) == 0) {
            continue;
        }
        if (babyBowserBonkers_ZoneGet(model->pos.x, model->pos.z) == zone) {
            continue;
        }
        ids[count++] = entries[i]->id;
        if (count >= max) {
            break;
        }
    }
    if (count == 0) {
        return -1;
    }
    return ids[rand8() % count];
}

// Pick a random near solid doll, away from the other player.
s32 babyBowserBonkers_DollPickSolid(BonkersDoll **entries, s32 max, s32 otherIndex) {
    s32 ids[16];
    s32 zone;
    s32 i;
    s32 count;
    HmfModel *model;

    zone = babyBowserBonkers_ZoneGet(D_800EC598_minigame[otherIndex]->trans.x, D_800EC598_minigame[otherIndex]->trans.z);
    for (i = 0, count = 0; i < 14; i++) {
        model = &HmfModelData[entries[i]->model];
        if (entries[i]->solid == 0) {
            continue;
        }
        if (babyBowserBonkers_ZoneGet(model->pos.x, model->pos.z) == zone) {
            continue;
        }
        ids[count++] = entries[i]->id;
        if (count >= max) {
            break;
        }
    }
    if (count == 0) {
        return -1;
    }
    return ids[rand8() % count];
}

// Test if every doll is hidden.
s32 babyBowserBonkers_DollsAllHidden(void) {
    s32 i;
    BonkersDoll *entry;

    for (i = 0, entry = babyBowserBonkers_Dolls; i < 14; i++, entry++) {
        if (entry->state != DOLL_HIDDEN) {
            return 0;
        }
    }
    return 1;
}

extern s32 *babyBowserBonkers_WaveLists[];
extern s32 babyBowserBonkers_WaveCounts[];
extern s32 babyBowserBonkers_WaveOrder[4][4];

// Fill and shuffle the order of the waves.
void babyBowserBonkers_WavesShuffle(void) {
    s32 i, j;
    s32 a, b;
    s32 swap;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            babyBowserBonkers_WaveOrder[i][j] = babyBowserBonkers_WaveLists[i][j % babyBowserBonkers_WaveCounts[i]];
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 255; j++) {
            a = rand8() & 3;
            b = rand8() & 3;
            if (a != b) {
                swap = babyBowserBonkers_WaveOrder[i][a];
                babyBowserBonkers_WaveOrder[i][a] = babyBowserBonkers_WaveOrder[i][b];
                babyBowserBonkers_WaveOrder[i][b] = swap;
            }
        }
    }
}

// Load a sprite file.
s32 babyBowserBonkers_SpriteLoad(s32 dataNum) {
    s16 sprite;
    void *data;

    data = DataRead(dataNum);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite & 0xFFFF;
}

extern s16 *babyBowserBonkers_ScoreSprites;
void babyBowserBonkers_ScoresMain(omObjData *obj);
void babyBowserBonkers_ScoreInit(s32 index, s32 chr);

// Create the two score displays.
void babyBowserBonkers_ScoresCreate(void) {
    BonkersScore *entry;
    s32 i;

    babyBowserBonkers_ScoreSprites = HuMemAllocTag(0x20, 0x7918);
    babyBowserBonkers_Scores = HuMemAllocTag(0x24, 0x7918);
    babyBowserBonkers_ScoreSprites[0] = babyBowserBonkers_SpriteLoad(0x31);
    babyBowserBonkers_ScoreSprites[1] = babyBowserBonkers_SpriteLoad(0x560004);
    for (i = 0, entry = babyBowserBonkers_Scores; i < 2; i++, entry++) {
        memset(entry, 0, sizeof(BonkersScore));
        babyBowserBonkers_ScoreInit(i, GwPlayer[babyBowserBonkers_Players[i].player].chr);
    }
    omAddObj(30, 0, 0, -1, babyBowserBonkers_ScoresMain);
}

// Count up and bounce the score digits.
void babyBowserBonkers_ScoresMain(omObjData *obj) {
    u16 digit[2];
    BonkersScore *entry;
    s16 i;
    f32 scale;

    for (i = 0, entry = babyBowserBonkers_Scores; i < 2; i++, entry++) {
        digit[0] = entry->shown / 10;
        digit[1] = entry->shown - digit[0] * 10;
        if (digit[0] > 9) {
            digit[0] = 9;
        }
        if (digit[1] > 9) {
            digit[1] = 9;
        }
        HuSprImageSet(entry->group, 0, (s16)digit[0]);
        HuSprImageSet(entry->group, 1, (s16)digit[1]);
        if (entry->shown < entry->score && entry->bounceTimer == 0) {
            entry->bounceTimer = 12;
            entry->shown++;
            if (entry->shown == 10) {
                HuSprAttrReset(entry->group, 0, 0x8000);
            }
        }
        scale = sindf(entry->bounceTimer / 12.0f * 180.0f) * 0.5f + 1.0f;
        HuSprPosSet(entry->group, 0, entry->x + entry->digitX[0] * scale, entry->y);
        HuSprPosSet(entry->group, 1, entry->x + entry->digitX[1] * scale, entry->y);
        HuSprScaleSet(entry->group, 0, scale, scale);
        HuSprScaleSet(entry->group, 1, scale, scale);
        if (entry->bounceTimer != 0) {
            entry->bounceTimer--;
        }
    }
}

// Create one player's face, box and digits.
void babyBowserBonkers_ScoreInit(s32 index, s32 chr) {
    BonkersScore *entry = &babyBowserBonkers_Scores[index];
    s32 group;
    s16 x;
    s32 y;
    s32 i;

    entry->faceSprite = babyBowserBonkers_SpriteLoad(babyBowserBonkers_FaceFiles[chr]);
    entry->group = group = HuSprGrpCreate(4, 0);
    x = 0x10A;
    if (index == 0) {
        x = 0x38;
    }
    y = 30;
    entry->x = x + 8;
    entry->y = y;
    entry->digitX[0] = -6;
    entry->digitX[1] = 6;
    entry->shown = entry->score = entry->bounceTimer = 0;
    for (i = 0; i < 4; i++) {
        switch (i) {
            case 0:
                HuSprAttrSet(group, i, 0x8000);
            case 1:
                HuSprResSet(group, i, babyBowserBonkers_ScoreSprites[0], 0);
                HuSprPosSet(group, i, entry->x + entry->digitX[i], y);
                break;
            case 2:
                HuSprResSet(group, i, entry->faceSprite, 0);
                HuSprPosSet(group, i, x - 18, y);
                break;
            case 3:
                HuSprResSet(group, i, babyBowserBonkers_ScoreSprites[1], 0);
                HuSprPosSet(group, i, x, y);
                HuSprScaleSet(group, i, 1.0f, 1.0f);
                HuSprColorAlphaSet(group, i, 0, 0, 0xFF, 0xA0);
                break;
        }
        HuSprAnmModeSet(group, i, 0);
        HuSprImageSet(group, i, 0);
        HuSprAttrSet(group, i, 0x1000);
        HuSprPriSet(group, i, i - 0x10);
    }
}

// Set the score a display counts up to.
void babyBowserBonkers_ScoreSet(s32 player, s16 score) {
    BonkersScore *hud = &babyBowserBonkers_Scores[player];

    hud->score = score;
}

extern u8 D_800D1FF0_main;
extern s32 babyBowserBonkers_CamMoveTimer;
extern s32 babyBowserBonkers_CamMoveFrames;
extern s32 babyBowserBonkers_CamMovingF;
void babyBowserBonkers_CameraSave(s32);
void babyBowserBonkers_CameraMain(void);

// Set the camera and add its object.
void babyBowserBonkers_CameraCreate(void) {
    HuCamera *cam;
    s32 i;

    Center.x = 0.0f;
    Center.y = -708.8f;
    Center.z = -781.8f;
    CRot.x = 318.38f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2938.0f;
    babyBowserBonkers_CameraSave(0);
    babyBowserBonkers_CameraSave(1);
    babyBowserBonkers_CamMovingF = 0;
    babyBowserBonkers_CamMoveFrames = 0;
    babyBowserBonkers_CamMoveTimer = 0;
    omAddObj(0x1F, 0, 0, -1, babyBowserBonkers_CameraMain);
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

extern s32 babyBowserBonkers_CamTestMode;
extern s32 babyBowserBonkers_CamTestX;
extern s32 babyBowserBonkers_CamTestY;
extern s32 fontcolor;
void babyBowserBonkers_CameraMoveTo(f32, f32, f32, f32, f32, f32, f32, s32);

// Unused: developer camera controls.
void babyBowserBonkers_CameraTest(void) {
    f32 v[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    f32 spd;

    spd = 1.0f;
    switch (babyBowserBonkers_CamTestMode) {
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
                babyBowserBonkers_CameraMoveTo(v[0], v[1], v[2], v[3], v[4], v[5], v[6], 1);
            }
            sprintf(D_800D5218_main, "CAMERA TEST_MODE");
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 104, D_800D5218_main);
            break;
        case 2:
            if ((D_800CDA7C_main[0] & 0x100) || (D_800CDA7C_main[0] & 1)) {
                babyBowserBonkers_CamTestX++;
            }
            if (D_800CDA7C_main[0] & 0x202) {
                babyBowserBonkers_CamTestX--;
            }
            if (D_800CDA7C_main[0] & 0x404) {
                babyBowserBonkers_CamTestY++;
            }
            if (D_800CDA7C_main[0] & 0x808) {
                babyBowserBonkers_CamTestY--;
            }
            fontcolor = 8;
            sprintf(D_800D5218_main, "CAMERA TEST_MODE ");
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 80, D_800D5218_main);
            sprintf(D_800D5218_main, " CENTER X>%3.3f Y>%3.3f Z>%3.3f ", Center.x, Center.y, Center.z);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 88, D_800D5218_main);
            sprintf(D_800D5218_main, " ROT    X>%3.3f Y>%3.3f Z>%3.3f ", CRot.x, CRot.y, CRot.z);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 96, D_800D5218_main);
            sprintf(D_800D5218_main, " ZOOM   %3.3f ", CZoom);
            print8(babyBowserBonkers_CamTestX + 20, babyBowserBonkers_CamTestY + 104, D_800D5218_main);
            break;
        case 3:
            babyBowserBonkers_CamTestMode = 0;
            break;
    }
    if (D_800D5558_main[0] & 0x10) {
        if (babyBowserBonkers_CamTestMode == 1) {
            osSyncPrintf("CAMERA TEST_MODE \n");
            osSyncPrintf(" CENTER X>%3.3f Y>%3.3f Z>%3.3f \n", Center.x, Center.y, Center.z);
            osSyncPrintf(" ROT    X>%3.3f Y>%3.3f Z>%3.3f \n", CRot.x, CRot.y, CRot.z);
            osSyncPrintf(" ZOOM   %3.3f \n\n", CZoom);
        }
        if (babyBowserBonkers_CamTestMode++ >= 4) {
            babyBowserBonkers_CamTestMode = 0;
        }
    }
}

typedef struct BonkersCamKey {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unused1C;
    /* 0x20 */ f32 unused20;
} BonkersCamKey; // sizeof 0x24
extern BonkersCamKey babyBowserBonkers_CamViews[2];
extern s32 babyBowserBonkers_CamMoveTimer;
extern s32 babyBowserBonkers_CamMoveFrames;
extern s32 babyBowserBonkers_CamMovingF;
f32 babyBowserBonkers_Lerp(f32 t, f32 from, f32 to);
void babyBowserBonkers_CameraApply(s32 camIndex);

// Move the camera between its two saved views.
void babyBowserBonkers_CameraMain(void) {
    f32 t;

    if (babyBowserBonkers_CamMoveFrames <= 0) {
        babyBowserBonkers_CameraApply(0);
        babyBowserBonkers_CamMovingF = 0;
        return;
    }
    if (babyBowserBonkers_CamMoveTimer == 0) {
        Center.x = babyBowserBonkers_CamViews[0].center.x;
        Center.y = babyBowserBonkers_CamViews[0].center.y;
        Center.z = babyBowserBonkers_CamViews[0].center.z;
        CRot.x = babyBowserBonkers_CamViews[0].rot.x;
        CRot.y = babyBowserBonkers_CamViews[0].rot.y;
        CRot.z = babyBowserBonkers_CamViews[0].rot.z;
        CZoom = babyBowserBonkers_CamViews[0].zoom;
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
        babyBowserBonkers_CamMoveFrames = 0;
    } else {
        t = (f32)babyBowserBonkers_CamMoveTimer / (f32)babyBowserBonkers_CamMoveFrames;
        Center.x = babyBowserBonkers_Lerp(t, babyBowserBonkers_CamViews[0].center.x, babyBowserBonkers_CamViews[1].center.x);
        Center.y = babyBowserBonkers_Lerp(t, babyBowserBonkers_CamViews[0].center.y, babyBowserBonkers_CamViews[1].center.y);
        Center.z = babyBowserBonkers_Lerp(t, babyBowserBonkers_CamViews[0].center.z, babyBowserBonkers_CamViews[1].center.z);
        CRot.x = babyBowserBonkers_AngleLerp(t, babyBowserBonkers_CamViews[0].rot.x, babyBowserBonkers_CamViews[1].rot.x);
        CRot.y = babyBowserBonkers_AngleLerp(t, babyBowserBonkers_CamViews[0].rot.y, babyBowserBonkers_CamViews[1].rot.y);
        CRot.z = babyBowserBonkers_AngleLerp(t, babyBowserBonkers_CamViews[0].rot.z, babyBowserBonkers_CamViews[1].rot.z);
        CZoom = babyBowserBonkers_Lerp(t, babyBowserBonkers_CamViews[0].zoom, babyBowserBonkers_CamViews[1].zoom);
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
        if (babyBowserBonkers_CamMoveTimer > 0) {
            babyBowserBonkers_CamMoveTimer--;
        } else {
            babyBowserBonkers_CamMoveTimer++;
        }
    }
    babyBowserBonkers_CamMovingF = 1;
    babyBowserBonkers_CameraApply(0);
}

// Save the camera into a view slot.
void babyBowserBonkers_CameraSave(s32 i) {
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
    babyBowserBonkers_CamViews[i].center.x = Center.x;
    babyBowserBonkers_CamViews[i].center.y = Center.y;
    babyBowserBonkers_CamViews[i].center.z = Center.z;
    babyBowserBonkers_CamViews[i].rot.x = CRot.x;
    babyBowserBonkers_CamViews[i].rot.y = CRot.y;
    babyBowserBonkers_CamViews[i].rot.z = CRot.z;
    babyBowserBonkers_CamViews[i].zoom = CZoom;
    babyBowserBonkers_CamViews[i].unused1C = babyBowserBonkers_CamViews[i].unused20 = 0.0f;
}

// Move the camera over some frames; 65535 keeps a value.
void babyBowserBonkers_CameraMoveTo(f32 x, f32 y, f32 z, f32 rx, f32 ry, f32 rz, f32 zoom, s32 time) {
    if (time > 0) {
        babyBowserBonkers_CamMoveTimer = time - 1;
        babyBowserBonkers_CamMoveFrames = time;
        if (x != 65535.0f) {
            babyBowserBonkers_CamViews[0].center.x = x;
        } else {
            babyBowserBonkers_CamViews[0].center.x = Center.x;
        }
        if (y != 65535.0f) {
            babyBowserBonkers_CamViews[0].center.y = y;
        } else {
            babyBowserBonkers_CamViews[0].center.y = Center.y;
        }
        if (z != 65535.0f) {
            babyBowserBonkers_CamViews[0].center.z = z;
        } else {
            babyBowserBonkers_CamViews[0].center.z = Center.z;
        }
        if (rx != 65535.0f) {
            babyBowserBonkers_CamViews[0].rot.x = rx;
        } else {
            babyBowserBonkers_CamViews[0].rot.x = CRot.x;
        }
        if (ry != 65535.0f) {
            babyBowserBonkers_CamViews[0].rot.y = ry;
        } else {
            babyBowserBonkers_CamViews[0].rot.y = CRot.y;
        }
        if (rz != 65535.0f) {
            babyBowserBonkers_CamViews[0].rot.z = rz;
        } else {
            babyBowserBonkers_CamViews[0].rot.z = CRot.z;
        }
        if (zoom != 65535.0f) {
            babyBowserBonkers_CamViews[0].zoom = zoom;
        } else {
            babyBowserBonkers_CamViews[0].zoom = CZoom;
        }
        babyBowserBonkers_CameraSave(1);
    }
}

// Set the camera from the target, angles and distance.
void babyBowserBonkers_CameraApply(s32 camIndex) {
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

// Signed difference of two angles.
f32 babyBowserBonkers_AngleDiff(f32 target, f32 current) {
    f32 diff;

    if (target >= 360.0f) {
        target -= 360.0f;
    } else if (target < 0.0f) {
        target += 360.0f;
    }
    if (current >= 360.0f) {
        current -= 360.0f;
    } else if (current < 0.0f) {
        current += 360.0f;
    }
    diff = target - current;
    if (diff <= -180.0f) {
        diff += 360.0f;
    } else if (diff >= 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

f64 fmod(f64, f64);

// Turn one angle toward another by at most a step.
f32 babyBowserBonkers_AngleStep(f32 target, f32 current, f32 step) {
    f32 d;
    f32 r;
    f64 t;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (current >= 360.0) {
        current -= 360.0;
    } else if (current < 0.0) {
        current += 360.0;
    }
    d = fmod(target - current + 360.0, 360.0);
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
    r += current;
    if (r >= 360.0) {
        r -= 360.0;
    } else if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

// Linear blend.
f32 babyBowserBonkers_Lerp(f32 t, f32 from, f32 to) {
    return from + (t * (to - from));
}

// Blend between two angles.
f32 babyBowserBonkers_AngleLerp(f32 t, f32 from, f32 to) {
    return babyBowserBonkers_AngleStep(to, from, __builtin_fabsf(babyBowserBonkers_AngleDiff(to, from) * t));
}

// Store a pointer in an object's work bytes.
void babyBowserBonkers_ObjSetData(omObjData *obj, u32 value) {
    obj->work[0] = value >> 24;
    obj->work[1] = (value >> 16) & 0xFF;
    obj->work[2] = (value >> 8) & 0xFF;
    obj->work[3] = value & 0xFF;
}

// Read that pointer back.
u32 babyBowserBonkers_ObjGetData(omObjData *obj) {
    BonkersColor color;

    color.c.r = obj->work[0];
    color.c.g = obj->work[1];
    color.c.b = obj->work[2];
    color.c.a = obj->work[3];
    return color.rgba;
}
