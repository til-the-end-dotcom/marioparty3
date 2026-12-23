#include "common.h"
#include "magicBoxes.h"

extern u8 magicBoxes_StartMesState;
extern s8 D_8010C1FB_game_guys_magic_boxes;
extern u8 magicBoxes_State;
extern s16 magicBoxes_StartMesNo;

void magicBoxes_Setup(void);

extern u16 D_800D530C_main;

void magicBoxes_ExitStart(omObjData *);

void HuSprResKillAll(void);
void magicBoxes_HideMasks(void);
void magicBoxes_SpotSpriteRestore(void);

typedef struct MagicBoxesCamera {
    /* 0x00 */ f32 fov;
    /* 0x04 */ f32 zoom;
    /* 0x08 */ f32 rotX;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ f32 rotZ;
    /* 0x14 */ f32 centerX;
    /* 0x18 */ f32 centerY;
    /* 0x1C */ f32 centerZ;
} MagicBoxesCamera;

typedef struct MagicBoxesSprParam {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 priority;
    /* 0x04 */ s16 alpha;
    /* 0x06 */ s16 x;
    /* 0x08 */ u16 y;
    /* 0x0A */ u16 w;
    /* 0x0C */ u16 h;
    /* 0x0E */ char unk0E[2];
    /* 0x10 */ f32 rot;
    /* 0x14 */ f32 sx;
    /* 0x18 */ f32 sy;
} MagicBoxesSprParam;

extern Vec magicBoxes_ChrPos[];

extern Vec magicBoxes_BowserPos;

void espAttrSet(u16, u16);

void magicBoxes_Nothing(void);
void magicBoxes_CameraCreate(void);
void magicBoxes_PlayerInfoInit(void);
void magicBoxes_WindowInit(void);
void magicBoxes_MainCreate(omObjData *);
void magicBoxes_ExitWatch(omObjData *);

typedef struct MagicBoxesSprData {
    /* 0x00 */ char unk00[0x84];
    /* 0x84 */ s32 **unk84;
} MagicBoxesSprData;
extern MagicBoxesSprData *magicBoxes_SpotSprData;
extern s32 magicBoxes_SpotBufTbl[];

extern u8 magicBoxes_GameGuyShownMotion;
extern u8 magicBoxes_GameGuyMotion;
extern s16 D_8010C9CC_game_guys_magic_boxes;

typedef struct MagicBoxesSpr {
    u16 id;
    u16 priority;
    s16 alpha;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    char padE[2];
    s32 rot;
    f32 sx;
    f32 sy;
} MagicBoxesSpr;
void espZRotSet(u16, s32);
void espScaleSet(u16, f32, f32);
void espTPLvlSet(u16, s16);

void magicBoxes_ExitWait(void);
typedef struct MagicBoxesMultipliers {
    s16 v[3];
} MagicBoxesMultipliers;
extern MagicBoxesMultipliers magicBoxes_MultiplierTbl;
extern u8 magicBoxes_PlayerInfo[];
extern u8 magicBoxes_Won;
extern u8 magicBoxes_Round;
extern u16 magicBoxes_StartCoinsLow;

void magicBoxes_BowserChestUpdate(omObjData *obj);
extern s16 magicBoxes_ChestModel;
extern s16 magicBoxes_StandModel;

void magicBoxes_ToadChestUpdate(omObjData *);

void magicBoxes_GameGuyUpdate(omObjData *);

extern u8 magicBoxes_NextRoundState;
extern u16 magicBoxes_NextRoundDim;
extern s16 magicBoxes_Coins[];
extern u8 magicBoxes_LightsHold;
extern u8 magicBoxes_Choice;
extern s16 magicBoxes_SpotSprGrp;

extern s16 magicBoxes_TextSpeeds[];
extern s16 magicBoxes_ComTextSpeed;

extern u8 magicBoxes_SpotBufNo;

void magicBoxes_BabyBowserUpdate(omObjData *);
extern u8 magicBoxes_BowserMotion;

extern u8 magicBoxes_ToadShownMotion;
extern u8 magicBoxes_ToadShadowScale;
extern u8 magicBoxes_ToadMotion;
extern u8 magicBoxes_ShadowGrow;

extern u8 magicBoxes_BowserShownMotion;
extern u8 magicBoxes_BowserShadowScale;

extern u8 magicBoxes_ComInfo[];
extern s32 magicBoxes_StartCoins;

typedef struct MagicBoxesKeys {
    s16 v[4];
} MagicBoxesKeys;
extern MagicBoxesKeys magicBoxes_ChoiceInputTbl;
extern MagicBoxesKeys magicBoxes_ChoicePadBitTbl;

s16 magicBoxes_WindowOpen(s16, s16, s16);
void magicBoxes_WindowWait(s16, s16, s16);
s16 magicBoxes_WindowChoice(s16, s16, s16, s16, u16);
void magicBoxes_WindowClose(s16);
extern u8 magicBoxes_PlayerPad[];
extern u8 magicBoxes_ComStops;
extern s16 magicBoxes_ComStopRound;
extern s16 magicBoxes_MesResult;

extern f32 magicBoxes_CurtainScale;
extern f32 magicBoxes_CurtainLeftX;
extern f32 magicBoxes_CurtainRightX;
extern u8 magicBoxes_CurtainMove;

void magicBoxes_IntroMesProc(void);
void magicBoxes_ChestsDrop(void);
void magicBoxes_ChestsShuffle(void);
void magicBoxes_ChooseMesProc(void);
void magicBoxes_StartMessage(void);
void magicBoxes_ChooseUpdate(void);
void magicBoxes_ChooseFinish(void);
void magicBoxes_SpotOnChoice(void);
void magicBoxes_ChestsOpen(void);
void magicBoxes_AgainMesProc(void);
void magicBoxes_NextRound(void);
void magicBoxes_ResultShow(void);
u8 magicBoxes_UpdateSpots(void);
extern u8 magicBoxes_IntroDone;
extern Process *magicBoxes_IntroMesProcId;
extern Process *magicBoxes_ChooseMesProcId;
extern Process *magicBoxes_AgainMesProcId;

s16 HmfAnimFlagSet(s16, s16, u16);

void magicBoxes_ToadUpdate(omObjData *);

void magicBoxes_SpriteApply(MagicBoxesSpr *, u8);
extern f32 magicBoxes_ToadChestScale;
extern f32 magicBoxes_BowserChestScale;
extern u8 magicBoxes_FinishState;
extern f32 magicBoxes_CursorShrink;
extern omObjData *magicBoxes_ToadChestObj;
extern omObjData *magicBoxes_BowserChestObj;
extern MagicBoxesSpr magicBoxes_LightASpr;
extern MagicBoxesSpr magicBoxes_LightBSpr;
extern MagicBoxesSpr magicBoxes_RoundMarkSpr[][2];
extern MagicBoxesSpr magicBoxes_CoinOnesSpr[];
extern MagicBoxesSpr magicBoxes_CursorSpr;
extern s16 magicBoxes_CursorX;
extern f32 magicBoxes_CursorScale[];

extern u8 magicBoxes_OpenState;
extern u16 magicBoxes_OpenTimer;
extern omObjData *magicBoxes_ToadObj;
extern omObjData *magicBoxes_BowserObj;

extern u8 magicBoxes_ComPickRightTbl[];
extern u8 magicBoxes_ToadSideTbl[][2];
extern u8 magicBoxes_ToadSideRightTbl[][2];
extern u8 magicBoxes_ComPickTbl[];
extern u8 magicBoxes_ComAllRight;
extern s16 magicBoxes_ComExpectedCoins;

extern u8 magicBoxes_DropState;
extern u16 magicBoxes_LandTimer;
extern f32 magicBoxes_DropSpeed;
extern s16 D_8010C5D4_game_guys_magic_boxes;
extern u16 magicBoxes_DropDim;
extern Vec magicBoxes_ChestLightPos[2];
extern Vec2f magicBoxes_ChestScreenPos[2];
extern Vec2f magicBoxes_SpotTrail[][2];
void magicBoxes_SpotDraw(s16, s16, s16);
void magicBoxes_SpotErase(s16, s16, s16);

extern u8 magicBoxes_ChooseState;
extern s16 magicBoxes_ChooseFrame;
extern s16 magicBoxes_TimeLeft; // seconds left
extern s16 magicBoxes_ComWaitTimer; // CPU wait
extern f32 magicBoxes_CursorGrow;
extern u16 magicBoxes_PrevChoice;

typedef struct MagicBoxesFaceTbl {
    s32 v[8];
} MagicBoxesFaceTbl;
extern MagicBoxesFaceTbl magicBoxes_FaceFileTbl;
extern MagicBoxesSpr magicBoxes_BgSpr;
extern MagicBoxesSpr magicBoxes_StageSpr;
extern MagicBoxesSpr magicBoxes_KeySpr;
extern MagicBoxesSpr magicBoxes_CoinIconSpr;
extern MagicBoxesSpr magicBoxes_TimesSpr;
void magicBoxes_HudUpdate(omObjData *);
void magicBoxes_SpriteLoad(u16 *, s32, u16, u16);
void magicBoxes_SpriteParamSet(MagicBoxesSprParam *, s16, s16, s16, u16, u16, u16, f32, f32, f32);

extern u8 magicBoxes_SpotState;
extern u16 magicBoxes_SpotDim;
extern s16 magicBoxes_SpotX;
extern s16 magicBoxes_SpotY;
void magicBoxes_SpotDraw(s16, s16, s16);

extern u8 magicBoxes_ResultTimer;
extern s16 magicBoxes_ResultState;
extern s16 magicBoxes_ResultMesNo;
extern char *magicBoxes_ChrNameTbl[];
extern u8 magicBoxes_PlayerChr;
extern const char magicBoxes_LoseMesFormat[];
extern char magicBoxes_MesText[];

// Overlay entry point.
void magicBoxes_OvlEntry(void) {
    magicBoxes_Setup();
}

// Random number from 0 up to, but not including, the given value.
s32 magicBoxes_RandRange(f32 range) {
    // rand8 returns an unsigned byte
    u8 randomByte1 = rand8();
    u8 randomByte2 = rand8();
    s32 shiftedByte1 = (randomByte1 << 8);

    // Normalize the 16-bit number to the range [0, 1), then multiply by range
    s32 scaledRandom = ((randomByte2 | shiftedByte1) / 65536.0f) * range;

    return scaledRandom;
}

// Set up the object manager and camera and add the main objects.
void magicBoxes_Setup(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(32, 32);
    omSysObjInit();
    magicBoxes_Nothing();
    magicBoxes_CameraCreate();
    magicBoxes_PlayerInfoInit();
    magicBoxes_WindowInit();
    omAddObj(1000, 0, 0, -1, magicBoxes_MainCreate);
    omAddObj(10000, 0, 0, -1, magicBoxes_ExitWatch);
}

// Does nothing.
void magicBoxes_Nothing(void) {
}

extern MagicBoxesCamera magicBoxes_Camera;
void magicBoxes_ViewCreate(void);
void magicBoxes_CameraParamSet(MagicBoxesCamera *, f32, f32, f32, f32, f32, f32, f32, f32);
void magicBoxes_CameraApply(MagicBoxesCamera *);
void magicBoxes_CurtainUpdate(omObjData *obj);

// Create the view and set the camera.
void magicBoxes_CameraCreate(void) {
    magicBoxes_ViewCreate();
    magicBoxes_CameraParamSet(&magicBoxes_Camera, 19.03f, 1498.69f, 334.75f, 0.0f, 0.0f, 0.0f, 10.82f, -505.55f);
    magicBoxes_CameraApply(&magicBoxes_Camera);
}

// Set up text windows.
void magicBoxes_WindowInit(void) {
    HuWinInit();
}

extern omObjData *magicBoxes_SpritesObj;
extern omObjData *magicBoxes_CurtainObj;
extern omObjData *magicBoxes_GameGuyObj;
extern omObjData *magicBoxes_ToadObj;
extern omObjData *magicBoxes_ToadChestObj;
extern omObjData *magicBoxes_BowserObj;
extern omObjData *magicBoxes_BowserChestObj;
void magicBoxes_RoundsInit(void);
void magicBoxes_SpritesCreate(omObjData *);
void magicBoxes_CurtainCreate(omObjData *);
void magicBoxes_GameGuyCreate(omObjData *);
void magicBoxes_ToadCreate(omObjData *);
void magicBoxes_ToadChestCreate(omObjData *);
void magicBoxes_BabyBowserCreate(omObjData *);
void magicBoxes_BowserChestCreate(omObjData *);
void magicBoxes_MainUpdate(omObjData *);
void magicBoxes_SpotSpriteCreate(void);
void magicBoxes_InitSpots(s16, s16);

// Set up the round, add every object and fade in.
void magicBoxes_MainCreate(omObjData *obj) {
    magicBoxes_InitSpots(160, 190);
    magicBoxes_RoundsInit();
    magicBoxes_SpotSpriteCreate();
    magicBoxes_SpritesObj = omAddObj(1, 10, 10, -1, magicBoxes_SpritesCreate);
    magicBoxes_CurtainObj = omAddObj(2, 10, 10, -1, magicBoxes_CurtainCreate);
    magicBoxes_GameGuyObj = omAddObj(3, 10, 10, -1, magicBoxes_GameGuyCreate);
    magicBoxes_ToadObj = omAddObj(4, 10, 10, -1, magicBoxes_ToadCreate);
    magicBoxes_ToadChestObj = omAddObj(5, 10, 10, -1, magicBoxes_ToadChestCreate);
    magicBoxes_BowserObj = omAddObj(6, 10, 10, -1, magicBoxes_BabyBowserCreate);
    magicBoxes_BowserChestObj = omAddObj(7, 10, 10, -1, magicBoxes_BowserChestCreate);
    WipeCreateIn(0xFF, 16);
    obj->func = magicBoxes_MainUpdate;
}

// Place the chests and draw at random which side Toad is on in each round. The computer also
// gets the round it will stop after and a random pick for each round: it knows nothing.
void magicBoxes_RoundsInit(void) {
    u8 i;

    magicBoxes_ChrPos[0].x = -150.0f;
    magicBoxes_ChrPos[0].y = 0.0f;
    magicBoxes_ChrPos[0].z = -1500.0f;
    magicBoxes_ChrPos[1].x = 150.0f;
    magicBoxes_ChrPos[1].y = 0.0f;
    magicBoxes_ChrPos[1].z = -1500.0f;
    magicBoxes_ShadowGrow = 0;
    magicBoxes_CurtainLeftX = -260.0f;
    magicBoxes_CurtainRightX = 260.0f;
    magicBoxes_CurtainMove = 0;
    magicBoxes_LightsHold = 0;
    magicBoxes_ToadChestScale = 1.0f;
    magicBoxes_BowserChestScale = 1.0f;
    for (i = 0; i < 3; i++) {
        magicBoxes_ToadSideTbl[i][0] = magicBoxes_RandRange(2.0f);
        if (magicBoxes_ToadSideTbl[i][0] == 0) {
            magicBoxes_ToadSideRightTbl[i][0] = 1;
        } else {
            magicBoxes_ToadSideRightTbl[i][0] = 0;
        }
    }
    if (magicBoxes_ComInfo[0] == 0) {
        magicBoxes_Choice = 0;
    } else if (magicBoxes_ComInfo[0] == 1) {
        magicBoxes_ComStopRound = magicBoxes_RandRange(3.0f);
        if (magicBoxes_ComInfo[1] != 0) {
            magicBoxes_ComStopRound = magicBoxes_RandRange(magicBoxes_ComInfo[1]);
            if (magicBoxes_ComStopRound <= 0) {
                magicBoxes_ComStopRound = 0;
            }
        }
        for (i = 0; i <= magicBoxes_ComStopRound; i++) {
            magicBoxes_ComPickTbl[i] = magicBoxes_RandRange(2.0f);
        }
        magicBoxes_ComAllRight = 1;
        for (i = 0; i <= magicBoxes_ComStopRound; i++) {
            if (magicBoxes_ToadSideTbl[i][magicBoxes_ComPickTbl[i]] == 0) {
                magicBoxes_ComPickRightTbl[i] = 0;
                magicBoxes_ComAllRight = 0;
            } else {
                magicBoxes_ComPickRightTbl[i] = 1;
            }
        }
        if (magicBoxes_ComAllRight == 0) {
            magicBoxes_ComExpectedCoins = 0;
        } else {
            magicBoxes_ComExpectedCoins = magicBoxes_Coins[0] * (magicBoxes_ComStopRound + 1 << 1);
        }
    }
    magicBoxes_Round = 0;
    magicBoxes_State = 0;
}

// Load the background, lights, round marks, coin count and cursor sprites, and the key in the
// corner: Toad x2, Baby Bowser x0.
void magicBoxes_SpritesCreate(omObjData *obj) {
    u8 chr = GwPlayer[magicBoxes_PlayerInfo[0]].chr;
    MagicBoxesFaceTbl faces = magicBoxes_FaceFileTbl;
    u8 i;

#define SPR_INIT(spr, file, prio, attr, a, x, y, w, h, show)                                               \
    magicBoxes_SpriteLoad(&(spr)->id, file, prio, attr);                                     \
    magicBoxes_SpriteParamSet((MagicBoxesSprParam *)(spr), a, 0x100, x, y, w, h, 0.0f, 1.0f, 1.0f); \
    magicBoxes_SpriteApply(spr, show)

    SPR_INIT(&magicBoxes_BgSpr, 0x650000, 0, 0x4000, 1000, 0, 0, 320, 240, 1);
    SPR_INIT(&magicBoxes_StageSpr, 0x650001, 0, 0, 800, 0, 0, 320, 186, 1);
    SPR_INIT(&magicBoxes_LightASpr, 0x650002, 0, 0, 800, 0, 0, 320, 186, 0);
    SPR_INIT(&magicBoxes_LightBSpr, 0x650003, 0, 0, 800, 0, 0, 320, 186, 0);
    SPR_INIT(&magicBoxes_KeySpr, 0x650004, 0, 0, 800, 242, 16, 54, 54, 1);
    for (i = 0; i < 3; i++) {
        SPR_INIT(&magicBoxes_RoundMarkSpr[i][0], 0x21002A, 0, 0, 99, i * 16 + 24, 32, 16, 16, 0);
        SPR_INIT(&magicBoxes_RoundMarkSpr[i][1], 0x21002B, 0, 0, 100, i * 16 + 24, 32, 16, 16, 1);
    }
    magicBoxes_SpriteApply(magicBoxes_RoundMarkSpr[0], 1);
    SPR_INIT(&magicBoxes_CoinIconSpr, 0x21001A, 0, 0, 100, 24, 16, 12, 12, 1);
    SPR_INIT(&magicBoxes_TimesSpr, 0x21001B, 0, 0, 100, 36, 16, 12, 12, 1);
    for (i = 0; i < 3; i++) {
        SPR_INIT(&magicBoxes_CoinOnesSpr[i], 0x31, 1, 0, 100, i * 12 + 48, 16, 12, 12, 1);
    }
    SPR_INIT(&magicBoxes_CursorSpr, faces.v[chr] | 0x210000, 0, 0, 100, 55, 70, 46, 46, 0);
    obj->func = magicBoxes_HudUpdate;
}
#undef SPR_INIT

// Load the two halves of the curtain.
void magicBoxes_CurtainCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0x650006, 0x2B9);
    omSetTra(obj, 330.0f, -400.0f, -1000.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    obj->model[1] = Hu3DModelLink(obj->model[0]);
    Hu3DModelPosSet(obj->model[1], 460.0f, -400.0f, -1000.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->model[2] = ModelRead3(0x650007, 0x2B9);
    obj->model[3] = Hu3DModelLink(obj->model[2]);
    Hu3DModelPosSet(obj->model[2], 460.0f, -400.0f, -999.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[3], 460.0f, -400.0f, -999.0f);
    Hu3DModelRotSet(obj->model[3], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[3], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_CurtainUpdate;
}

// Load Game Guy.
void magicBoxes_GameGuyCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0xA0063, 0x2B9);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    omSetTra(obj, 0.0f, 0.0f, -150.0f);
    omSetRot(obj, -10.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0xA0063);
    MotionRead(obj, 1, 0xA0068);
    MotionRead(obj, 2, 0xA006C);
    magicBoxes_GameGuyMotion = 0;
    obj->model[1] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, -150.0f);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_GameGuyUpdate;
}

// Load Toad.
void magicBoxes_ToadCreate(omObjData *obj) {
    void *data;
    s16 anim;

    obj->model[0] = ModelRead3(0xA0000, 0x2A9);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    omSetTra(obj, magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0xA0001);
    MotionRead(obj, 1, 0xA000A);
    MotionRead(obj, 2, 0xA000B);
    MotionRead(obj, 3, 0xA001F);
    MotionRead(obj, 4, 0xA0020);
    data = DataRead(0xA002B);
    anim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c160n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    Hu3DModelDynamicFree(obj->model[0]);
    HmfAnimFlagSet(anim, 1, 0);
    HmfAnimBankSet(anim, 0);
    magicBoxes_ToadMotion = 1;
    obj->model[1] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[1], -150.0f, -700.0f, -1500.0f);
    Hu3DModelRotSet(obj->model[1], -15.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_ToadUpdate;
}

// Load Toad's chest and its stand.
void magicBoxes_ToadChestCreate(omObjData *obj) {
    magicBoxes_ChestModel = obj->model[0] = ModelRead3(0x650009, 0x2B9);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    omSetTra(obj, magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0x65000A);
    magicBoxes_StandModel = obj->model[1] = ModelRead3(0x650008, 0x2B9);
    Hu3DModelPosSet(obj->model[1], magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_ToadChestUpdate;
}

// Load Baby Bowser.
void magicBoxes_BabyBowserCreate(omObjData *obj) {
    obj->model[0] = ModelRead3(0xA00EE, 0x2B9);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    omSetTra(obj, magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0xA00EE);
    MotionRead(obj, 1, 0xA00F4);
    MotionRead(obj, 2, 0xA00F5);
    MotionRead(obj, 3, 0xA00FD);
    MotionRead(obj, 4, 0xA00FE);
    magicBoxes_BowserMotion = 1;
    obj->model[1] = ModelRead3(9, 0x2B9);
    Hu3DModelPosSet(obj->model[1], 150.0f, -700.0f, -1500.0f);
    Hu3DModelRotSet(obj->model[1], -15.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_BabyBowserUpdate;
}

// Make Baby Bowser's chest and stand from Toad's.
void magicBoxes_BowserChestCreate(omObjData *obj) {
    obj->model[0] = Hu3DModelLink(magicBoxes_ChestModel);
    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
    omSetTra(obj, magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    MotionRead(obj, 0, 0x65000A);
    obj->model[1] = Hu3DModelLink(magicBoxes_StandModel);
    Hu3DModelPosSet(obj->model[1], magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    obj->func = magicBoxes_BowserChestUpdate;
}

// The game's sequence, from the opening spots to leaving.
void magicBoxes_MainUpdate(omObjData *obj) {
    switch (magicBoxes_State) {
        case 0:
            magicBoxes_IntroDone = magicBoxes_UpdateSpots();
            if (magicBoxes_IntroDone == 1) {
                magicBoxes_State = 1;
            }
            break;
        case 1:
            magicBoxes_IntroMesProcId = omAddPrcObj(magicBoxes_IntroMesProc, 0x3F00, 0x800, 0);
            magicBoxes_State = 2;
            break;
        case 2:
            if (magicBoxes_MesResult == 1) {
                magicBoxes_State = 3;
                magicBoxes_MesResult = 0;
                omDelPrcObj(magicBoxes_IntroMesProcId);
            }
            break;
        case 3:
            magicBoxes_ChestsDrop();
            break;
        case 4:
            magicBoxes_ChestsShuffle();
            break;
        case 5:
            magicBoxes_ChooseMesProcId = omAddPrcObj(magicBoxes_ChooseMesProc, 0x3F00, 0x800, 0);
            magicBoxes_State = 6;
            break;
        case 6:
            if (magicBoxes_MesResult == 1) {
                magicBoxes_State = 7;
                magicBoxes_MesResult = 0;
                omDelPrcObj(magicBoxes_ChooseMesProcId);
            }
            break;
        case 7:
            magicBoxes_StartMessage();
            break;
        case 8:
            magicBoxes_ChooseUpdate();
            break;
        case 9:
            magicBoxes_ChooseFinish();
            break;
        case 10:
            magicBoxes_SpotOnChoice();
            break;
        case 11:
            magicBoxes_ChestsOpen();
            break;
        case 12:
            magicBoxes_AgainMesProcId = omAddPrcObj(magicBoxes_AgainMesProc, 0x3F00, 0x800, 0);
            magicBoxes_State = 13;
            break;
        case 13:
            if (magicBoxes_MesResult == 1) {
                magicBoxes_State = 14;
                magicBoxes_MesResult = 0;
                omDelPrcObj(magicBoxes_AgainMesProcId);
            } else if (magicBoxes_MesResult == 2) {
                HuAudSeqFadeOut(14);
                magicBoxes_State = 15;
                magicBoxes_MesResult = 0;
                omDelPrcObj(magicBoxes_AgainMesProcId);
            }
            break;
        case 14:
            magicBoxes_NextRound();
            break;
        case 15:
            magicBoxes_ResultShow();
            break;
        case 16:
            obj->func = magicBoxes_ExitStart;
            break;
    }
}

// Game Guy greets the player and offers to explain the rules.
void magicBoxes_IntroMesProc(void) {
    s16 done = 0;
    s16 win;

    magicBoxes_MesResult = 0;
    win = magicBoxes_WindowOpen(130, 160, 12);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(win, 1);
    HuWinMesSet(win, 0x2C00, -1, -1);
    magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
    HuWinMesSet(win, 0x2C01, -1, -1);
    while (done == 0) {
        switch (magicBoxes_WindowChoice(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2], 1, 0)) {
            case 0:
                HuWinMesSet(win, 0x2C02, -1, -1);
                magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
            case 1:
                done = 1;
                break;
        }
        HuPrcVSleep();
    }
    HuWinMesSet(win, 0x2C03, -1, -1);
    magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
    magicBoxes_WindowClose(win);
    magicBoxes_MesResult = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Drop the two chests in under spotlights, then close their lids.
void magicBoxes_ChestsDrop(void) {
    magicBoxes_ChrPos[0].y -= magicBoxes_DropSpeed;
    magicBoxes_ChrPos[1].y -= magicBoxes_DropSpeed;
    magicBoxes_ChestLightPos[0].x = magicBoxes_ChrPos[0].x;
    magicBoxes_ChestLightPos[0].y = magicBoxes_ChrPos[0].y + 100.0f;
    magicBoxes_ChestLightPos[0].z = magicBoxes_ChrPos[0].z;
    magicBoxes_ChestLightPos[1].x = magicBoxes_ChrPos[1].x;
    magicBoxes_ChestLightPos[1].y = magicBoxes_ChrPos[1].y + 100.0f;
    magicBoxes_ChestLightPos[1].z = magicBoxes_ChrPos[1].z;
    Hu3DCam3DToScreen(0, &magicBoxes_ChestLightPos[0], &magicBoxes_ChestScreenPos[0]);
    Hu3DCam3DToScreen(0, &magicBoxes_ChestLightPos[1], &magicBoxes_ChestScreenPos[1]);
    switch (magicBoxes_DropState) {
        case 0:
            D_8010C5D4_game_guys_magic_boxes = 0;
            magicBoxes_DropDim = 0;
            magicBoxes_LightsHold = 1;
            magicBoxes_DropState++;
            break;
        case 1:
            if (magicBoxes_DropDim >= 0x80) {
                magicBoxes_DropSpeed = 8.0f;
                magicBoxes_ShadowGrow = 0;
            } else {
                magicBoxes_DropDim += 8;
            }
            HuSprAlphaSet(magicBoxes_SpotSprGrp, 0, magicBoxes_DropDim);
            if (magicBoxes_ChrPos[0].y == -128.0f) {
                HuAudFXPlay(0x535);
            }
            if (magicBoxes_ChrPos[0].y <= -450.0f) {
                HuAudFXPlay(0x531);
                HuAudFXPlay(0x530);
                magicBoxes_DropState++;
            }
            break;
        case 2:
            magicBoxes_DropSpeed -= 0.4f;
            if (magicBoxes_DropSpeed < 0.0f) {
                omVibrate(magicBoxes_PlayerInfo[0], 2, 3, 10);
                magicBoxes_DropSpeed = 0.0f;
                magicBoxes_DropState++;
            }
            break;
        case 3:
            if (magicBoxes_DropDim == 0) {
                magicBoxes_DropState = 4;
            } else {
                magicBoxes_DropDim -= 8;
            }
            HuSprAlphaSet(magicBoxes_SpotSprGrp, 0, magicBoxes_DropDim);
            break;
        case 4:
            if (magicBoxes_Won != 0) {
                HuAudFXPlay(0x531);
                HuAudFXPlay(0x530);
            }
            HuAudFXPlay(0x52E);
            Hu3DMotionSpeedSet(magicBoxes_ToadChestObj->model[0], -1.2f);
            Hu3DMotionSpeedSet(magicBoxes_BowserChestObj->model[0], -1.2f);
            magicBoxes_DropState = 5;
            magicBoxes_LightsHold = 0;
            break;
        case 5:
            if (magicBoxes_LandTimer >= 13) {
                magicBoxes_ToadMotion = 0;
                if (magicBoxes_Round == 0) {
                    magicBoxes_BowserMotion = 0;
                }
            } else {
                magicBoxes_LandTimer++;
            }
            if (HmfModelData[magicBoxes_ToadChestObj->model[0]].unk40 < 0.0f) {
                Hu3DMotionSpeedSet(magicBoxes_ToadChestObj->model[0], 0.0f);
                magicBoxes_DropState = 6;
            }
            if (HmfModelData[magicBoxes_BowserChestObj->model[0]].unk40 < 0.0f) {
                Hu3DMotionSpeedSet(magicBoxes_BowserChestObj->model[0], 0.0f);
                magicBoxes_DropState = 6;
            }
            break;
        case 6:
            Hu3DModelCameraSet(magicBoxes_BowserObj->model[0], 0);
            Hu3DModelCameraSet(magicBoxes_ToadObj->model[0], 0);
            magicBoxes_LandTimer = 0;
            magicBoxes_DropState = 4;
            magicBoxes_DropSpeed = 0.0f;
            Hu3DMotionSpeedSet(magicBoxes_ToadChestObj->model[0], 0.0f);
            Hu3DMotionSpeedSet(magicBoxes_BowserChestObj->model[0], 0.0f);
            magicBoxes_GameGuyMotion = 1;
            magicBoxes_State = 4;
            break;
    }
    if (magicBoxes_DropState < 4) {
        magicBoxes_SpotErase(magicBoxes_SpotTrail[magicBoxes_SpotBufNo][0].x, magicBoxes_SpotTrail[magicBoxes_SpotBufNo][0].y, 50);
        magicBoxes_SpotErase(magicBoxes_SpotTrail[magicBoxes_SpotBufNo][1].x, magicBoxes_SpotTrail[magicBoxes_SpotBufNo][1].y, 50);
        magicBoxes_SpotTrail[magicBoxes_SpotBufNo][0].x = magicBoxes_ChestScreenPos[0].x;
        magicBoxes_SpotTrail[magicBoxes_SpotBufNo][1].x = magicBoxes_ChestScreenPos[1].x;
        magicBoxes_SpotTrail[magicBoxes_SpotBufNo][0].y = magicBoxes_ChestScreenPos[0].y;
        magicBoxes_SpotTrail[magicBoxes_SpotBufNo][1].y = magicBoxes_ChestScreenPos[1].y;
        magicBoxes_SpotDraw(magicBoxes_ChestScreenPos[0].x, magicBoxes_ChestScreenPos[0].y, 50);
        magicBoxes_SpotDraw(magicBoxes_ChestScreenPos[1].x, magicBoxes_ChestScreenPos[1].y, 50);
        **magicBoxes_SpotSprData->unk84 = magicBoxes_SpotBufTbl[magicBoxes_SpotBufNo];
        magicBoxes_SpotBufNo = (u8)(magicBoxes_SpotBufNo + 1) % 3;
    }
}

extern u16 magicBoxes_ShuffleTimer;
extern s16 D_8010C7FE_game_guys_magic_boxes;
extern s16 D_8010C81E_game_guys_magic_boxes;

// Close the curtain, set which side Toad is on and open the curtain again.
void magicBoxes_ChestsShuffle(void) {
    switch (magicBoxes_ShuffleTimer) {
        case 10:
            HuAudFXPlay(0x532);
            break;
        case 18:
            magicBoxes_CurtainMove = 1;
            break;
        case 30:
            if (magicBoxes_ToadSideTbl[magicBoxes_Round][0] == 1) {
                magicBoxes_ChrPos[0].x = -150.0f;
                magicBoxes_ChrPos[1].x = 150.0f;
            } else {
                magicBoxes_ChrPos[0].x = 150.0f;
                magicBoxes_ChrPos[1].x = -150.0f;
            }
            break;
        case 27:
            HuAudFXPlay(0x52D);
            break;
        case 43:
            magicBoxes_GameGuyMotion = 2;
            break;
        case 45:
            Hu3DMotionSpeedSet(magicBoxes_GameGuyObj->model[0], 0.0f);
            break;
        case 48:
            Hu3DMotionSpeedSet(magicBoxes_GameGuyObj->model[0], 1.0f);
            break;
        case 91:
            magicBoxes_GameGuyMotion = 1;
            break;
        case 94:
            HuAudFXPlay(0x52D);
            Hu3DMotionTimeSet(magicBoxes_GameGuyObj->model[0], 90.0f);
            Hu3DMotionSpeedSet(magicBoxes_GameGuyObj->model[0], -1.0f);
            break;
        case 100: // a 13th case must exist for gcc to build the jump table; the value is a guess
            break;
        case 122:
            HuAudFXPlay(0x533);
            magicBoxes_CurtainMove = 2;
            break;
        case 138:
            magicBoxes_GameGuyMotion = 0;
            break;
        case 140:
            Hu3DMotionSpeedSet(magicBoxes_GameGuyObj->model[0], 1.0f);
            D_8010C7FE_game_guys_magic_boxes = -58;
            D_8010C81E_game_guys_magic_boxes = 250;
            magicBoxes_ShuffleTimer = 0;
            magicBoxes_State = 5;
            break;
    }
    magicBoxes_ShuffleTimer++;
}

s16 magicBoxes_WindowOpen(s16 arg0, s16 arg1, s16 arg2);
void magicBoxes_WindowWait(s16 win, s16 pad, s16 mode);
void magicBoxes_WindowClose(s16 arg0);
extern s16 magicBoxes_MesResult;
extern u8 magicBoxes_PlayerPad[];

// Ask the player to choose a chest.
void magicBoxes_ChooseMesProc(void) {
    s16 win;

    magicBoxes_MesResult = 0;
    win = magicBoxes_WindowOpen(130, 160, 12);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(win, 1);
    HuWinMesSet(win, 0x2C04, -1, -1);
    magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
    magicBoxes_WindowClose(win);
    magicBoxes_MesResult = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Show the start message.
void magicBoxes_StartMessage(void) {
    if (magicBoxes_StartMesState == 0) {
        GMesClose();
        magicBoxes_StartMesNo = GMesCreate(9);
        magicBoxes_StartMesState = 1;
        return;
    }
    if ((magicBoxes_StartMesState == 1) && (GMesStatGet() == 0)) {
        magicBoxes_State = 8;
        magicBoxes_StartMesState = 0;
        D_8010C1FB_game_guys_magic_boxes = 0;
    }
}

// The player or computer picks a chest within 10 seconds. When the time runs out the chest
// under the cursor is taken.
void magicBoxes_ChooseUpdate(void) {
    u8 move = 0;
    s32 decided = 0;
    s32 timeUp;

    switch (magicBoxes_ChooseState) {
        case 0:
            GMesCreate(0x1A, 10, 0x9C, 0x38);
            magicBoxes_Choice = 0;
            magicBoxes_PrevChoice = 0;
            magicBoxes_ChooseState = 10;
            break;
        case 10:
            magicBoxes_CursorSpr.x = 0x37;
            magicBoxes_CursorSpr.sx = magicBoxes_CursorSpr.sy = magicBoxes_CursorGrow;
            if (magicBoxes_CursorGrow < 1.0f) {
                magicBoxes_CursorGrow += 0.25f;
            } else {
                magicBoxes_ChooseState = 1;
            }
            magicBoxes_SpriteApply(&magicBoxes_CursorSpr, 1);
            if (magicBoxes_ToadSideTbl[magicBoxes_Round][magicBoxes_Choice] == 0) {
                if (magicBoxes_ToadChestScale > 1.0f) {
                    magicBoxes_ToadChestScale -= 0.05f;
                }
                if (magicBoxes_BowserChestScale < 1.1f) {
                    magicBoxes_BowserChestScale += 0.05f;
                }
            } else {
                if (magicBoxes_ToadChestScale < 1.1f) {
                    magicBoxes_ToadChestScale += 0.05f;
                }
                if (magicBoxes_BowserChestScale > 1.0f) {
                    magicBoxes_BowserChestScale -= 0.05f;
                }
            }
            omSetSca(magicBoxes_ToadChestObj, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
            Hu3DModelScaleSet(magicBoxes_ToadChestObj->model[1], magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
            omSetSca(magicBoxes_BowserChestObj, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
            Hu3DModelScaleSet(magicBoxes_BowserChestObj->model[1], magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
            break;
        case 1:
            if (magicBoxes_PlayerInfo[3] == 0) {
                if (D_800CBB6E_main[magicBoxes_PlayerInfo[1]] > 64) {
                    move = 1;
                }
                if (D_800CBB6E_main[magicBoxes_PlayerPad[0]] < -64) {
                    move = 2;
                }
                if ((u16)D_800CDA7C_main[magicBoxes_PlayerPad[0]] & 0x8000) {
                    decided = 1;
                }
                if (move == 1) {
                    magicBoxes_Choice = 1;
                } else if (move == 2) {
                    magicBoxes_Choice = 0;
                }
            } else if (magicBoxes_ComInfo[0] == 1) {
                if (magicBoxes_ComWaitTimer >= 35) {
                    if (magicBoxes_ComPickTbl[magicBoxes_Round] != magicBoxes_Choice) {
                        magicBoxes_Choice = 1;
                        magicBoxes_ComWaitTimer = 0;
                    } else {
                        magicBoxes_ComWaitTimer = 0;
                        decided = 1;
                    }
                } else {
                    magicBoxes_ComWaitTimer++;
                }
            }
            if (magicBoxes_PrevChoice != magicBoxes_Choice) {
                if (magicBoxes_Choice == 1) {
                    HuAudFXPlay(1);
                    magicBoxes_CursorSpr.x = 0x8C;
                } else if (magicBoxes_Choice == 0) {
                    HuAudFXPlay(1);
                    magicBoxes_CursorSpr.x = 0x37;
                }
                magicBoxes_PrevChoice = magicBoxes_Choice;
            }
            if (magicBoxes_ToadSideTbl[magicBoxes_Round][magicBoxes_Choice] == 0) {
                if (magicBoxes_ToadChestScale > 1.0f) {
                    magicBoxes_ToadChestScale -= 0.05f;
                }
                if (magicBoxes_BowserChestScale < 1.1f) {
                    magicBoxes_BowserChestScale += 0.05f;
                }
            } else {
                if (magicBoxes_ToadChestScale < 1.1f) {
                    magicBoxes_ToadChestScale += 0.05f;
                }
                if (magicBoxes_BowserChestScale > 1.0f) {
                    magicBoxes_BowserChestScale -= 0.05f;
                }
            }
            omSetSca(magicBoxes_ToadChestObj, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
            Hu3DModelScaleSet(magicBoxes_ToadChestObj->model[1], magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
            omSetSca(magicBoxes_BowserChestObj, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
            Hu3DModelScaleSet(magicBoxes_BowserChestObj->model[1], magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
            magicBoxes_SpriteApply(&magicBoxes_CursorSpr, 1);
            if (magicBoxes_ChooseFrame >= 30) {
                magicBoxes_TimeLeft--;
                magicBoxes_ChooseFrame = 0;
                GMesTimerValueSet(magicBoxes_TimeLeft);
            } else {
                magicBoxes_ChooseFrame++;
            }
            timeUp = magicBoxes_TimeLeft <= 0;
            if (decided | timeUp) {
                magicBoxes_CursorGrow = 0.0f;
                magicBoxes_ChooseState = 2;
            }
            break;
        case 2:
            if (magicBoxes_ToadSideTbl[magicBoxes_Round][magicBoxes_Choice] == 1) {
                magicBoxes_Won = 1;
            } else {
                magicBoxes_Won = 0;
            }
            HuAudFXPlay(3);
            D_800D6A58_main = 1;
            GMesTimerEnd();
            magicBoxes_State = 9;
            magicBoxes_ChooseState = 0;
            magicBoxes_ChooseFrame = 0;
            magicBoxes_TimeLeft = 10;
            magicBoxes_CursorGrow = 0.0f;
            break;
    }
}

// Put the cursor away and show the finish message.
void magicBoxes_ChooseFinish(void) {

    if (magicBoxes_CursorShrink > 0.0f) {
        magicBoxes_CursorShrink -= 0.25f;
        magicBoxes_SpriteApply(&magicBoxes_CursorSpr, 1);
    } else {
        magicBoxes_SpriteApply(&magicBoxes_CursorSpr, 0);
    }
    magicBoxes_CursorScale[0] = magicBoxes_CursorScale[1] = magicBoxes_CursorShrink;
    if (magicBoxes_ToadChestScale > 1.0f) {
        magicBoxes_ToadChestScale -= 0.05f;
    }
    if (magicBoxes_BowserChestScale > 1.0f) {
        magicBoxes_BowserChestScale -= 0.05f;
    }
    omSetSca(magicBoxes_ToadChestObj, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
    Hu3DModelScaleSet(magicBoxes_ToadChestObj->model[1], magicBoxes_ToadChestScale, magicBoxes_ToadChestScale, magicBoxes_ToadChestScale);
    omSetSca(magicBoxes_BowserChestObj, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
    Hu3DModelScaleSet(magicBoxes_BowserChestObj->model[1], magicBoxes_BowserChestScale, magicBoxes_BowserChestScale, magicBoxes_BowserChestScale);
    if (magicBoxes_FinishState == 0) {
        HuAudSeqVolFadeOut(120);
        GMesCreate(0x14);
        magicBoxes_FinishState = 1;
        return;
    }
    if (magicBoxes_FinishState == 1 && GMesStatGet() == 0) {
        magicBoxes_State = 10;
        magicBoxes_CursorShrink = 1.0f;
        magicBoxes_FinishState = 0;
        magicBoxes_CursorX = 0x37;
    }
}

// Darken the screen except for a spot on the chosen chest.
void magicBoxes_SpotOnChoice(void) {
    u8 *pixel;
    s32 i;

    switch (magicBoxes_SpotState) {
        case 0:
            HuAudSubSeqPlay(0x49);
            GMesClose();
            magicBoxes_LightsHold = 1;
            magicBoxes_SpotDim = 0;
            if (magicBoxes_Choice == 1) {
                magicBoxes_SpotX = 203;
            } else {
                magicBoxes_SpotX = 117;
            }
            magicBoxes_SpotY = 120;
            pixel = (u8 *)magicBoxes_SpotBufTbl[0];
            for (i = 0; i < 0x9600; i++) {
                *pixel++ = 0;
            }
            magicBoxes_SpotBufNo = 0;
            magicBoxes_SpotDraw(magicBoxes_SpotX, magicBoxes_SpotY, 50);
            **magicBoxes_SpotSprData->unk84 = magicBoxes_SpotBufTbl[0];
            magicBoxes_SpotState = 1;
            break;
        case 1:
            if (magicBoxes_SpotDim >= 0x80) {
                magicBoxes_SpotState = 2;
            } else {
                magicBoxes_SpotDim += 8;
            }
            HuSprAlphaSet(magicBoxes_SpotSprGrp, 0, magicBoxes_SpotDim);
            break;
        case 2:
            magicBoxes_SpotState = 0;
            magicBoxes_SpotX = 0;
            magicBoxes_SpotY = 0;
            magicBoxes_State = 11;
            break;
    }
}

// Open both chests and play the winning or losing reactions.
void magicBoxes_ChestsOpen(void) {
    switch (magicBoxes_OpenState) {
        case 0:
            if (magicBoxes_OpenTimer >= 30) {
                HuAudSubSeqVolFadeOut(1);
                magicBoxes_OpenTimer = 0;
                magicBoxes_OpenState = 1;
            } else {
                magicBoxes_OpenTimer++;
            }
            break;
        case 1:
            HuAudFXPlay(0x52F);
            Hu3DModelCameraSet(magicBoxes_BowserObj->model[0], 1);
            Hu3DModelCameraSet(magicBoxes_ToadObj->model[0], 1);
            Hu3DMotionSpeedSet(magicBoxes_ToadChestObj->model[0], 1.0f);
            Hu3DMotionSpeedSet(magicBoxes_BowserChestObj->model[0], 1.0f);
            magicBoxes_ToadMotion = 2;
            magicBoxes_BowserMotion = 2;
            magicBoxes_OpenState = 2;
            if (magicBoxes_Won == 1) {
                if (magicBoxes_Round == 2) {
                    omVibrate(magicBoxes_PlayerInfo[0], 30, 0, 30);
                } else {
                    omVibrate(magicBoxes_PlayerInfo[0], 10, 0, 10);
                }
            } else {
                omVibrate(magicBoxes_PlayerInfo[0], 2, 2, 20);
            }
            break;
        case 2:
            if (magicBoxes_OpenTimer >= 45) {
                if (magicBoxes_Won == 0) {
                    HuAudFXPlay(0x534);
                } else {
                    HuAudFXPlay(0x535);
                }
                magicBoxes_OpenTimer = 0;
                magicBoxes_OpenState = 3;
            } else {
                magicBoxes_OpenTimer++;
            }
            if (magicBoxes_OpenTimer == 23) {
                if (magicBoxes_Won == 1) {
                    magicBoxes_ToadMotion = 4;
                    magicBoxes_BowserMotion = 4;
                } else {
                    magicBoxes_ToadMotion = 3;
                    magicBoxes_BowserMotion = 3;
                }
            }
            if (magicBoxes_OpenTimer == 25) {
                if (magicBoxes_Won == 1) {
                    HuAudFXPlay(0x531);
                } else {
                    HuAudFXPlay(0x530);
                }
            }
            break;
        case 3:
            if (magicBoxes_Won == 1 && magicBoxes_Round != 2) {
                HuAudSubSeqPlay(0x70);
                magicBoxes_State = 12;
                magicBoxes_OpenState = 0;
                magicBoxes_OpenTimer = 0;
            } else if (magicBoxes_Won == 0 || magicBoxes_Round == 2) {
                magicBoxes_State = 15;
            }
            break;
    }
}

// After a correct guess, ask whether to try to double the coins.
void magicBoxes_AgainMesProc(void) {
    s16 done = 0;
    s16 result = 0;
    s16 win;

    HuPrcSleep(50);
    HuAudSubSeqResumeSet(10);
    magicBoxes_MesResult = 0;
    win = magicBoxes_WindowOpen(130, 160, 12);
    HuAudFXPlay(0x11D);
    HuWinStyledOpen(win, 1);
    HuWinMesSet(win, 0x2C05, -1, -1);
    magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
    HuWinMesSet(win, 0x2C06, -1, -1);
    if (magicBoxes_ComStopRound != magicBoxes_Round) {
        magicBoxes_ComStops = 0;
    } else {
        magicBoxes_ComStops = 1;
    }
    while (done == 0) {
        result = magicBoxes_WindowChoice(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2], magicBoxes_ComStops, 1);
        switch (result) {
            case 0:
                HuWinMesSet(win, 0x2C07, -1, -1);
                magicBoxes_WindowWait(win, magicBoxes_PlayerPad[0], magicBoxes_PlayerPad[2]);
            case 1:
                done = 1;
                break;
        }
        HuPrcVSleep();
    }
    magicBoxes_WindowClose(win);
    if (result == 0) {
        magicBoxes_MesResult = 1;
    } else if (result == 1) {
        magicBoxes_MesResult = 2;
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Double the coin count shown and start the next round.
void magicBoxes_NextRound(void) {
    switch (magicBoxes_NextRoundState) {
        case 0:
            magicBoxes_Round++;
            magicBoxes_Coins[0] *= 2;
            magicBoxes_Choice = 0;
            magicBoxes_NextRoundState++;
            break;
        case 1:
            if (magicBoxes_NextRoundDim == 0) {
                magicBoxes_NextRoundState = 2;
            } else {
                magicBoxes_NextRoundDim -= 8;
            }
            HuSprAlphaSet(magicBoxes_SpotSprGrp, 0, magicBoxes_NextRoundDim);
            break;
        case 2:
            magicBoxes_LightsHold = 0;
            magicBoxes_State = 3;
            magicBoxes_NextRoundState = 0;
            magicBoxes_NextRoundDim = 0x80;
            break;
    }
}

const u32 magicBoxes_DaisyName[] = { 0x82638260, 0x82688272, 0x82780000 };

const u32 magicBoxes_WaluigiName[] = { 0x82768260, 0x826B8274, 0x82688266, 0x82680000 };

const u32 magicBoxes_DkName[] = { 0x8263826A, 0 };

const u32 magicBoxes_WarioName[] = { 0x82768260, 0x82718268, 0x826E0000 };

const u32 magicBoxes_YoshiName[] = { 0x8278826E, 0x82728267, 0x82680000 };

const u32 magicBoxes_PeachName[] = { 0x826F8264, 0x82608262, 0x82670000 };

const u32 magicBoxes_LuigiName[] = { 0x826B8274, 0x82688266, 0x82680000 };

const u32 magicBoxes_MarioName[] = { 0x826C8260, 0x82718268, 0x826E0000 };

const char magicBoxes_LoseMesFormat[] = { 37, 115, 129, 64, 130, 107, 130, 110, 130, 114, 130, 115, 129, 73, 0, 0, 0, 0, 0, 0 };

// Show the win or lose message.
void magicBoxes_ResultShow(void) {
    if (magicBoxes_ResultState == -1) {
        if (magicBoxes_ResultTimer++ >= 15) {
            magicBoxes_ResultTimer = 0;
            magicBoxes_ResultState = 0;
        }
        if (magicBoxes_Won == 0) {
            magicBoxes_ResultState = 0;
            magicBoxes_ResultTimer = 0;
        }
    } else if (magicBoxes_ResultState == 0) {
        if (magicBoxes_Won == 1) {
            HuAudSeqPlay(0x73);
            magicBoxes_ResultMesNo = GMesCreate(0x16, magicBoxes_PlayerChr);
            GMesDurationSet(magicBoxes_ResultMesNo, 120);
        } else {
            HuAudSeqPlay(0x71);
            sprintf(magicBoxes_MesText, magicBoxes_LoseMesFormat, magicBoxes_ChrNameTbl[magicBoxes_PlayerChr]);
            magicBoxes_ResultMesNo = GMesCreate(0x19, magicBoxes_MesText, 160, 120, 1.0, 1.0, 1);
            GMesDurationSet(magicBoxes_ResultMesNo, 120);
        }
        magicBoxes_ResultState = 1;
    } else if (magicBoxes_ResultState == 1) {
        if (magicBoxes_ResultTimer++ == 135) {
            magicBoxes_State = 16;
        }
    }
}

extern s16 magicBoxes_LightTimer;
extern u8 magicBoxes_LightFrame;
extern MagicBoxesSpr magicBoxes_CoinTensSpr;
extern MagicBoxesSpr magicBoxes_CoinHundredsSpr;
void espImageSet(u16, s16);
void magicBoxes_SpriteApply(MagicBoxesSpr *spr, u8 show);

// Flash the stage lights and draw the coin count and round marks.
void magicBoxes_HudUpdate(omObjData *obj) {
    s16 *coins;
    s32 x = 0;
    s16 digit;
    u8 i;

    if (magicBoxes_LightTimer >= 5) {
        magicBoxes_LightFrame++;
        if (magicBoxes_LightFrame >= 3) {
            magicBoxes_LightFrame = 0;
        }
        switch (magicBoxes_LightFrame) {
            case 0:
                magicBoxes_SpriteApply(&magicBoxes_LightASpr, 0);
                magicBoxes_SpriteApply(&magicBoxes_LightBSpr, 0);
                break;
            case 1:
                magicBoxes_SpriteApply(&magicBoxes_LightASpr, 1);
                magicBoxes_SpriteApply(&magicBoxes_LightBSpr, 0);
                break;
            case 2:
                magicBoxes_SpriteApply(&magicBoxes_LightASpr, 0);
                magicBoxes_SpriteApply(&magicBoxes_LightBSpr, 1);
                break;
        }
        magicBoxes_LightTimer = 0;
    }
    if (magicBoxes_LightsHold != 1 || magicBoxes_LightFrame != 0) {
        magicBoxes_LightTimer++;
    }
    coins = magicBoxes_Coins;
    if (*coins >= 999) {
        *coins = 999;
    } else if (*coins <= 0) {
        *coins = 0;
    }
    digit = magicBoxes_Coins[0] / 100;
    if (digit == 0) {
        magicBoxes_SpriteApply(&magicBoxes_CoinHundredsSpr, 0);
    } else {
        espImageSet(magicBoxes_CoinHundredsSpr.id, digit);
        magicBoxes_CoinHundredsSpr.x = x + 48;
        magicBoxes_SpriteApply(&magicBoxes_CoinHundredsSpr, 1);
        x += 12;
    }
    digit = (s16)(magicBoxes_Coins[0] % 100) / 10;
    if (digit == 0 && (s16)(magicBoxes_Coins[0] / 100) == 0) {
        magicBoxes_SpriteApply(&magicBoxes_CoinTensSpr, 0);
    } else {
        espImageSet(magicBoxes_CoinTensSpr.id, digit);
        magicBoxes_CoinTensSpr.x = x + 48;
        magicBoxes_SpriteApply(&magicBoxes_CoinTensSpr, 1);
        x += 12;
    }
    espImageSet(magicBoxes_CoinOnesSpr[0].id, magicBoxes_Coins[0] % 10);
    magicBoxes_CoinOnesSpr[0].x = x + 48;
    magicBoxes_SpriteApply(&magicBoxes_CoinOnesSpr[0], 1);
    i = 0;
    do {
        magicBoxes_SpriteApply(magicBoxes_RoundMarkSpr[i], 1);
        i++;
    } while (i <= magicBoxes_Round);
}

// Close or open the curtain.
void magicBoxes_CurtainUpdate(omObjData *obj) {
    if (magicBoxes_CurtainMove == 1) {
        if (magicBoxes_CurtainLeftX < -200.0f) {
            magicBoxes_CurtainRightX -= 12.0f;
            magicBoxes_CurtainLeftX += 12.0f;
            magicBoxes_CurtainScale += 0.2f;
        } else {
            magicBoxes_CurtainMove = 0;
            magicBoxes_CurtainLeftX = -200.0f;
            magicBoxes_CurtainRightX = 200.0f;
            magicBoxes_CurtainScale = 1.0f;
        }
    } else if (magicBoxes_CurtainMove == 2) {
        if (magicBoxes_CurtainScale > 0.0f) {
            magicBoxes_CurtainRightX += 9.0f;
            magicBoxes_CurtainLeftX -= 9.0f;
            magicBoxes_CurtainScale -= 0.03f;
        } else {
            magicBoxes_CurtainMove = 0;
            magicBoxes_CurtainLeftX = -260.0f;
            magicBoxes_CurtainRightX = 260.0f;
            magicBoxes_CurtainScale = 0.0f;
        }
    }
    omSetTra(obj, magicBoxes_CurtainLeftX, -440.0f, -1000.0f);
    omSetSca(obj, magicBoxes_CurtainScale, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[1], magicBoxes_CurtainRightX, -440.0f, -1000.0f);
    Hu3DModelScaleSet(obj->model[1], magicBoxes_CurtainScale, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[2], magicBoxes_CurtainLeftX, -440.0f, -999.0f);
    Hu3DModelScaleSet(obj->model[2], magicBoxes_CurtainScale, 1.0f, 1.0f);
    Hu3DModelPosSet(obj->model[3], magicBoxes_CurtainRightX, -440.0f, -999.0f);
    Hu3DModelScaleSet(obj->model[3], magicBoxes_CurtainScale, 1.0f, 1.0f);
}

// Change Game Guy's motion when asked.
void magicBoxes_GameGuyUpdate(omObjData *obj) {
    if (magicBoxes_GameGuyShownMotion != magicBoxes_GameGuyMotion) {
        Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[magicBoxes_GameGuyMotion]].unk02, 0, 4, 2);
        magicBoxes_GameGuyShownMotion = magicBoxes_GameGuyMotion;
    }
    D_8010C9CC_game_guys_magic_boxes = HmfModelData[obj->model[0]].unk40 / 2.0f;
}

// Change Toad's motion when asked and follow Toad's place.
void magicBoxes_ToadUpdate(omObjData *obj) {
    if (magicBoxes_ToadShownMotion != magicBoxes_ToadMotion) {
        if (magicBoxes_ToadMotion != 3) {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[magicBoxes_ToadMotion]].unk02, 0, 10, 2);
        } else {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[magicBoxes_ToadMotion]].unk02, 0, 10, 0);
        }
        magicBoxes_ToadShownMotion = magicBoxes_ToadMotion;
    }
    omSetTra(obj, magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
    if (magicBoxes_ShadowGrow == 1 && magicBoxes_ToadShadowScale < 2.0) {
        magicBoxes_ToadShadowScale = magicBoxes_ToadShadowScale + 0.01f;
    }
    Hu3DModelScaleSet(obj->model[1], magicBoxes_ToadShadowScale, 1.0f, magicBoxes_ToadShadowScale);
}

// Keep Toad's chest with Toad.
void magicBoxes_ToadChestUpdate(omObjData *obj) {
    omSetTra(obj, magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
    Hu3DModelPosSet(obj->model[1], magicBoxes_ChrPos[0].x, magicBoxes_ChrPos[0].y, magicBoxes_ChrPos[0].z);
}

// Change Baby Bowser's motion when asked and follow Baby Bowser's place.
void magicBoxes_BabyBowserUpdate(omObjData *obj) {
    if (magicBoxes_BowserShownMotion != magicBoxes_BowserMotion) {
        if (magicBoxes_BowserMotion != 4) {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[magicBoxes_BowserMotion]].unk02, 0, 10, 2);
        } else {
            Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[magicBoxes_BowserMotion]].unk02, 0, 10, 0);
        }
        magicBoxes_BowserShownMotion = magicBoxes_BowserMotion;
    }
    omSetTra(obj, magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
    if (magicBoxes_ShadowGrow == 1 && magicBoxes_BowserShadowScale < 2.0) {
        magicBoxes_BowserShadowScale = magicBoxes_BowserShadowScale + 0.01f;
    }
    Hu3DModelScaleSet(obj->model[1], magicBoxes_BowserShadowScale, 1.0f, magicBoxes_BowserShadowScale);
}

// Keep Baby Bowser's chest with Baby Bowser.
void magicBoxes_BowserChestUpdate(omObjData *obj) {
    omSetTra(obj, magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
    Hu3DModelPosSet(obj->model[1], magicBoxes_BowserPos.x, magicBoxes_BowserPos.y, magicBoxes_BowserPos.z);
}

// Store the player's coins and multiplier and fade out.
void magicBoxes_ExitStart(omObjData *obj) {
    MagicBoxesMultipliers multipliers = magicBoxes_MultiplierTbl;

    GwPlayer[magicBoxes_PlayerInfo[0]].gameCoin = magicBoxes_StartCoinsLow;
    if (magicBoxes_Won == 1) {
        GwPlayer[magicBoxes_PlayerInfo[0]].bonusCoin = multipliers.v[magicBoxes_Round];
    } else {
        GwPlayer[magicBoxes_PlayerInfo[0]].bonusCoin = 0;
    }
    WipeCreateOut(0, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = (void (*)(omObjData *))magicBoxes_ExitWait;
}

// After the fade out, clean up and leave the overlay.
void magicBoxes_ExitWait(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0);
        magicBoxes_HideMasks();
        magicBoxes_SpotSpriteRestore();
        GMesClose();
        HuWinAllKill();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

// Start the exit when D_800D530C_main is 1.
void magicBoxes_ExitWatch(omObjData *obj) {
    if (D_800D530C_main == 1) {
        obj->func = magicBoxes_ExitStart;
    }
}

// Add the camera object and set the viewport.
void magicBoxes_ViewCreate(void) {
    u8 camera;

    omSetStatBit(omAddObj(0x7FDA, 0U, 0U, -1, omOutView), 0xA0U);
    omCameraInit(1U);
    camera = omCameraViewAdd() & 0xFF;
    ScissorSet(camera, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camera, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
}

// Fill in a camera's settings.
void magicBoxes_CameraParamSet(MagicBoxesCamera *params, f32 fov, f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 centerX, f32 centerY, f32 centerZ) {
    params->fov = fov;
    params->zoom = zoom;
    params->rotX = rotX;
    params->rotY = rotY;
    params->rotZ = rotZ;
    params->centerX = centerX;
    params->centerY = centerY;
    params->centerZ = centerZ;
}

// Wrap the camera angles and apply the settings.
void magicBoxes_CameraApply(MagicBoxesCamera *params) {
    if (params->rotX >= 360.0f) {
        params->rotX -= 360.0f;
    } else if (params->rotX < 0.0f) {
        params->rotX += 360.0f;
    }
    if (params->rotY >= 360.0f) {
        params->rotY -= 360.0f;
    } else if (params->rotY < 0.0f) {
        params->rotY += 360.0f;
    }
    if (params->rotZ >= 360.0f) {
        params->rotZ -= 360.0f;
    } else if (params->rotZ < 0.0f) {
        params->rotZ += 360.0f;
    }
    Hu3DCamSetPerspective(0, params->fov, 80.0f, 8000.0f);
    CZoom = params->zoom;
    CRot.x = params->rotX;
    CRot.y = params->rotY;
    CRot.z = params->rotZ;
    Center.x = params->centerX;
    Center.y = params->centerY;
    Center.z = params->centerZ;
}

// Load a sprite.
void magicBoxes_SpriteLoad(u16 *sprite, s32 fileId, u16 prio, u16 attr) {
    *sprite = InitEspriteSlot(espFileLoad(fileId), 0, prio);
    espAttrSet(*sprite, attr);
}

// Fill in a sprite's settings.
void magicBoxes_SpriteParamSet(MagicBoxesSprParam *shape, s16 priority, s16 alpha, s16 x, u16 y, u16 w, u16 h, f32 rot, f32 sx, f32 sy) {
    shape->priority = priority;
    shape->alpha = alpha;
    shape->x = x;
    shape->y = y;
    shape->w = w;
    shape->h = h;
    shape->rot = rot;
    shape->sx = sx;
    shape->sy = sy;
}

// Apply a sprite's settings and show or hide it.
void magicBoxes_SpriteApply(MagicBoxesSpr *spr, u8 show) {
    espPriSet(spr->id, spr->priority);
    espTPLvlSet(spr->id, spr->alpha);
    espPosSet(spr->id, spr->x + spr->w / 2, spr->y + spr->h / 2);
    espZRotSet(spr->id, spr->rot);
    espScaleSet(spr->id, spr->sx, spr->sy);
    if (show == 1) {
        espDispOn(spr->id);
    } else {
        espDispOff(spr->id);
    }
}

// Find the player who is playing and read their coins and settings.
void magicBoxes_PlayerInfoInit(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    switch (i) {
        case 1:
            i = 1;
            break;
        case 2:
            i = 2;
            break;
        case 3:
            i = 3;
            break;
        case 0:
        default:
            i = 0;
            break;
    }
    magicBoxes_PlayerInfo[0] = i;
    magicBoxes_PlayerInfo[1] = GwPlayer[i].pad;
    magicBoxes_PlayerInfo[2] = GwPlayer[i].chr;
    if (GwPlayer[i].stat & 1) {
        magicBoxes_PlayerInfo[3] = 1;
        magicBoxes_PlayerInfo[4] = GwPlayer[i].cpu_difficulty;
        magicBoxes_ComTextSpeed = GwCommon.unkA0;
        if (magicBoxes_ComTextSpeed <= 0) {
            magicBoxes_ComTextSpeed = 0;
        } else if (magicBoxes_ComTextSpeed >= 2) {
            magicBoxes_ComTextSpeed = 2;
        }
    } else {
        magicBoxes_ComInfo[0] = 0;
        magicBoxes_ComInfo[1] = 0;
    }
    magicBoxes_StartCoins = magicBoxes_Coins[0] = GwPlayer[i].gameCoin;
    if (magicBoxes_Coins[0] >= 999) {
        magicBoxes_Coins[0] = 999;
    } else if (magicBoxes_Coins[0] <= 0) {
        magicBoxes_Coins[0] = 0;
    }
    if (magicBoxes_StartCoins >= 999) {
        magicBoxes_StartCoins = 999;
    } else if (magicBoxes_StartCoins <= 0) {
        magicBoxes_StartCoins = 0;
    }
}

// Make the dark sprite that the spots are drawn into.
void magicBoxes_SpotSpriteCreate(void) {
    u16 *palette;
    u8 *pixel;
    s16 sprite;
    s32 i;
    s32 j;

    sprite = espFileLoad(0x650005);
    magicBoxes_SpotSprGrp = HuSprGrpCreate(1, 0);
    HuSprResSet(magicBoxes_SpotSprGrp, 0, sprite, 0);
    HuSprAttrReset(magicBoxes_SpotSprGrp, 0, 0xFFFF);
    HuSprAttrSet(magicBoxes_SpotSprGrp, 0, 0x1000);
    HuSprPosSet(magicBoxes_SpotSprGrp, 0, 160, 120);
    HuSprAlphaSet(magicBoxes_SpotSprGrp, 0, 0);
    HuSprPriSet(magicBoxes_SpotSprGrp, 0, 10);
    magicBoxes_SpotSprData = (MagicBoxesSprData *)HuSprGet(magicBoxes_SpotSprGrp, 0);
    magicBoxes_SpotBufTbl[0] = *magicBoxes_SpotSprData->unk84[0];
    palette = (u16 *)magicBoxes_SpotSprData->unk84[3];
    magicBoxes_SpotBufTbl[1] = (s32)HuMemAllocTag(0x9600, 0x7918);
    magicBoxes_SpotBufTbl[2] = (s32)HuMemAllocTag(0x9600, 0x7918);
    palette[0] = 0x0001;
    palette[1] = 0x003F;
    palette[2] = 0x07C1;
    palette[3] = 0x07FF;
    palette[4] = 0xF801;
    palette[5] = 0xF83F;
    palette[6] = 0xFFC1;
    palette[7] = 0xFFFE;
    for (i = 0; i < 3; i++) {
        pixel = (u8 *)magicBoxes_SpotBufTbl[i];
        for (j = 0; j < 0x9600; j++) {
            *pixel++ = 0;
        }
    }
    magicBoxes_SpotBufNo = 0;
}

// Cut a round spot out of the dark sprite.
void magicBoxes_SpotDraw(s16 x, s16 y, s16 r) {
    s16 i;
    s16 j;
    s16 dy;
    u8 *p;
    s32 radiusSq = r * r;

    for (j = y - r; j < y + r; j++) {
        p = (x - r) / 2 + (u8 *)magicBoxes_SpotBufTbl[magicBoxes_SpotBufNo] + j * 160;
        dy = (j - y) * (j - y);
        for (i = x - r; i < x + r; i++) {
            if (i >= 0 && i < 320 && j >= 0 && j < 240) {
                if ((i - x) * (i - x) + dy < radiusSq) {
                    if (i & 1) {
                        *p |= 7;
                    } else {
                        *p |= 0x70;
                    }
                }
            }
            p += i & 1;
        }
    }
}

// Make the square around a spot dark again.
void magicBoxes_SpotErase(s16 x, s16 y, s16 r) {
    s16 i;
    s16 j;
    u8 *p;

    for (j = y - r; j < y + r; j++) {
        p = (x - r) / 2 + (u8 *)magicBoxes_SpotBufTbl[magicBoxes_SpotBufNo] + j * 160;
        for (i = x - r; i < x + r + 1; i += 2) {
            if (i >= 0 && i < 320 && j >= 0 && j < 240) {
                *p = 0;
            }
            p++;
        }
    }
}

// Point the dark sprite back at its own image.
void magicBoxes_SpotSpriteRestore(void) {
    **magicBoxes_SpotSprData->unk84 = magicBoxes_SpotBufTbl[0];
}

// Open a text window.
s16 magicBoxes_WindowOpen(s16 x, s16 y, s16 w) {
    s16 window;

    window = HuWinStyledCreate((s32)x, (s32)y, (s32)w);
    HuWinAttrChange(window, 2, 2);
    HuWinStyledPriSet(window, 1);
    HuWinMesSpeedSet(window, 0);
    HuWinMesClear(window);
    return window;
}

// Wait until the message is read.
void magicBoxes_WindowWait(s16 win, s16 pad, s16 com) {
    s16 i;

    HuWinComKeyReset();
    while (TRUE) {
        if (HuWinStatGet(win) == 0) {
            break;
        }
        switch (com) {
            case 0:
                if (D_800D5558_main[pad] & 0x8000) {
                    HuWinComKeyGet(-0x8000, -0x8000, -0x8000, -0x8000);
                }
                break;
            case 1:
                for (i = 0; i < 10; i++) {
                    HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, magicBoxes_TextSpeeds[magicBoxes_ComTextSpeed]);
                }
                while (TRUE) {
                    if (HuWinStatGet(win) == 0) {
                        break;
                    }
                    HuPrcVSleep();
                }
                break;
        }
        HuPrcVSleep();
    }
    HuWinComKeyReset();
}

// Let the player, or the computer, choose an answer.
s16 magicBoxes_WindowChoice(s16 win, s16 pad, s16 com, s16 presses, u16 arg) {
    MagicBoxesKeys inputs = magicBoxes_ChoiceInputTbl;
    MagicBoxesKeys padBits = magicBoxes_ChoicePadBitTbl;
    s16 i;

    switch (com) {
        case 0:
            inputs.v[pad] = -1;
            HuWinAttrChange(win, 2, 0);
            HuWinPadMaskSet(win, padBits.v[pad]);
            HuWinComKeyGet(inputs.v[0], inputs.v[1], inputs.v[2], inputs.v[3]);
            break;
        case 1:
            for (i = 0; i < presses; i++) {
                HuWinComKeyWait(0x400, 0x400, 0x400, 0x400, magicBoxes_TextSpeeds[magicBoxes_ComTextSpeed]);
            }
            HuWinComKeyWait(-0x8000, -0x8000, -0x8000, -0x8000, magicBoxes_TextSpeeds[magicBoxes_ComTextSpeed]);
            break;
    }
    if (arg == 0) {
        return HuWinChoiceWait(win, 0, 1);
    } else {
        return HuWinChoiceWait(win, 1, 1);
    }
}

// Close a text window.
void magicBoxes_WindowClose(s16 window) {
    HuWinMesClear(window);
    HuWinStyledClose(window, 1);
    HuWinStyledKill(window);
}
