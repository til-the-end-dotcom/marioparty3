#ifndef GAMEGUYSROULETTE_H
#define GAMEGUYSROULETTE_H

// Game Guy's Roulette (overlay game_guys_roulette).
//
// One player bets on one of six areas of the wheel, then Game Guy rolls the ball. Area k
// (0 to 5) covers 6 - k of the 21 slots. A win puts gameGuysRoulette_Payouts[k] in bonusCoin
// and a loss puts 0. The game ends after that one roll. Betting is timed: when the time runs
// out, the area under the cursor is taken. gameCoin is only read for the coin counter and written back unchanged.
//
// The winning slot is picked before the player bets. The ball's starting speed and slowing
// are worked out so that it stops there.
//
// A COM player picks a random area (higher difficulties lean to areas with more slots),
// moves the cursor to it and confirms.
//
// gameGuysRoulette_State: 0 intro, 1-2 explanation, 5 betting, 6-7 bet message,
// 8 start message, 9 spin, 10 finish message, 11 result, 12 leave.
//
// The second source file draws the opening effect: three spots sweep the screen and wipe
// away a mask sprite.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8000Bxxx_main  sprite slots and motions
//   func_8005xxxx / func_8006xxxx_main  message windows
//   func_8001Cxxx_main  model flags and motions

typedef struct RouletteSprite {
    /* 0x00 */ u8 sprite;
    /* 0x01 */ char unk_01[3];
    /* 0x04 */ s32 priority;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ u32 w;
    /* 0x14 */ u32 h;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
} RouletteSprite;

typedef struct RoulettePlayerInfo {
    /* 0x00 */ u8 player;
    /* 0x01 */ u8 pad;
    /* 0x02 */ u8 chr;
    /* 0x03 */ u8 isCom;
    /* 0x04 */ u8 difficulty;
    /* 0x05 */ char unk05;
    /* 0x06 */ u16 coins;
} RoulettePlayerInfo;

typedef struct RouletteComInfo {
    /* 0x00 */ u8 isCom;
    /* 0x01 */ u8 difficulty;
} RouletteComInfo;

typedef struct RouletteFiles6 {
    s32 v[6];
} RouletteFiles6;

typedef struct RouletteFiles8 {
    s32 v[8];
} RouletteFiles8;

typedef struct RouletteModelTable {
    /* 0x00 */ s32 file[8];
} RouletteModelTable;

typedef struct RouletteResultState {
    u16 timer;
    u8 wait;
    u8 state;
} RouletteResultState;

typedef struct GameGuysRouletteSpot {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 color;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 radius;
    /* 0x0A */ s16 unused0A;
    /* 0x0C */ f32 angle;
    /* 0x10 */ f32 angleStep;
    /* 0x14 */ s16 freqX;
    /* 0x16 */ s16 freqY;
} GameGuysRouletteSpot;

typedef struct GameGuysRouletteSprite2 {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 unk_02;
} GameGuysRouletteSprite2;

typedef struct GameGuysRouletteHist {
    /* 0x00 */ s16 active[4];
    /* 0x08 */ s16 x[4];
    /* 0x10 */ s16 y[4];
    /* 0x18 */ s16 radius[4];
} GameGuysRouletteHist;

typedef struct GameGuysRouletteSprite {
    /* 0x00 */ u8 *buffers[3];
    /* 0x0C */ s16 sprite;
    /* 0x0E */ s16 unk_0E;
} GameGuysRouletteSprite;

typedef struct GameGuysRouletteWindow {
    /* 0x00 */ char unk_00[0x84];
    /* 0x84 */ u8 ***unk_84;
} GameGuysRouletteWindow;

typedef struct GameGuysRouletteCanvas {
    /* 0x00 */ GameGuysRouletteWindow *win;
    /* 0x04 */ u8 *buffers[3];
    /* 0x10 */ s16 sprite;
    /* 0x12 */ s16 alpha;
} GameGuysRouletteCanvas; // sizeof 0x14

typedef struct GameGuysSpeeds {
    /* 0x00 */ s16 v[3][2];
} GameGuysSpeeds;

extern u8 gameGuysRoulette_SpotsDoneF;
extern u8 gameGuysRoulette_CursorDir;
extern u8 gameGuysRoulette_State;
extern u16 gameGuysRoulette_ResultState;
extern u16 gameGuysRoulette_StartMesTimer;
extern u16 D_800D530C_main;
extern RoulettePlayerInfo gameGuysRoulette_PlayerInfo;
extern u8 gameGuysRoulette_PlayerChr;
extern omObjData *gameGuysRoulette_HudObj;
extern omObjData *gameGuysRoulette_WheelObj;
extern omObjData *gameGuysRoulette_DealerObj;
extern omObjData *gameGuysRoulette_ChipObj;
extern omObjData *gameGuysRoulette_BallObj;
extern u8 gameGuysRoulette_LightTimer;
extern u8 gameGuysRoulette_LightFrame;
extern u8 gameGuysRoulette_CursorStep;
extern f32 gameGuysRoulette_PulseScale;
extern f32 gameGuysRoulette_PulseDelta;
extern u8 gameGuysRoulette_CursorFrames;
extern u8 gameGuysRoulette_ComWait;
extern u8 gameGuysRoulette_SecondTimer;
extern u8 gameGuysRoulette_TimeLeft;
extern f32 gameGuysRoulette_CursorScale;
extern s8 D_800D20A1_main[];
extern u16 gameGuysRoulette_Window;
extern s16 gameGuysRoulette_TextSpeed;
extern RouletteComInfo gameGuysRoulette_PlayerCom;
extern f32 gameGuysRoulette_StartSpeed;
extern f32 gameGuysRoulette_Slowing;
extern f32 gameGuysRoulette_SpeedCorrection;
extern u16 gameGuysRoulette_SlotAngles[21];
extern f32 gameGuysRoulette_AreaStarts[6];
extern f32 gameGuysRoulette_ChipAngles[6];
extern u8 gameGuysRoulette_Choice;
extern s16 gameGuysRoulette_ComChoice;
extern u8 gameGuysRoulette_WinSlot;
extern u8 gameGuysRoulette_WinArea;
extern u8 gameGuysRoulette_WinF;
extern RouletteFiles6 gameGuysRoulette_ButtonFiles;
extern RouletteFiles6 gameGuysRoulette_AreaFiles;
extern RouletteFiles8 gameGuysRoulette_FaceFiles;
extern RouletteSprite gameGuysRoulette_BackSpr;
extern RouletteSprite gameGuysRoulette_LightSpr1;
extern RouletteSprite gameGuysRoulette_LightSpr2;
extern RouletteSprite gameGuysRoulette_PanelSpr;
extern RouletteSprite gameGuysRoulette_ButtonSprs[7];
extern RouletteSprite gameGuysRoulette_FaceSpr;
extern RouletteSprite gameGuysRoulette_CoinSpr;
extern RouletteSprite gameGuysRoulette_TimesSpr;
extern s16 gameGuysRoulette_DigitSlots[3];
extern RouletteModelTable gameGuysRoulette_ChipFiles;
extern Process *gameGuysRoulette_ExplainProcPtr;
extern Process *gameGuysRoulette_BetProcPtr;
extern u16 gameGuysRoulette_ExplainDoneF;
extern u16 gameGuysRoulette_BetMesDoneF;
extern s16 gameGuysRoulette_BetStartMes;
extern u8 gameGuysRoulette_PlayerPad;
extern s16 gameGuysRoulette_TextSpeeds[];
extern u8 gameGuysRoulette_ThrowTimer;
extern u8 gameGuysRoulette_ThrowStep;
extern u8 gameGuysRoulette_BallThrownF;
extern u8 gameGuysRoulette_BallStep;
extern f32 gameGuysRoulette_BallSpeed;
extern f32 gameGuysRoulette_BallAngle;
extern f32 gameGuysRoulette_BallSpin;
extern s16 gameGuysRoulette_RollSound;
extern u8 gameGuysRoulette_BallArea;
extern u16 gameGuysRoulette_RollPitch;
extern u8 gameGuysRoulette_PrevBallArea;
extern s16 gameGuysRoulette_ResultMes;
extern char gameGuysRoulette_MesBuf[];
extern const char gameGuysRoulette_LostFormat[];
extern char *gameGuysRoulette_ChrNames[];
extern u8 gameGuysRoulette_Payouts[];
extern s16 gameGuysRoulette_SpotFrame;
extern s16 gameGuysRoulette_SpotStartY;
extern GameGuysRouletteSpot gameGuysRoulette_Spots[3];
extern s16 gameGuysRoulette_SpotCenterX;
extern s16 gameGuysRoulette_SpotCenterY;
extern s16 gameGuysRoulette_SpotRadius;
extern s16 gameGuysRoulette_SpotEndY;
extern GameGuysRouletteHist gameGuysRoulette_SpotHistory[3];
extern GameGuysRouletteCanvas gameGuysRoulette_ColorMask;
extern GameGuysRouletteCanvas gameGuysRoulette_CoverMask;
extern s16 gameGuysRoulette_MaskBufNo;
extern const GameGuysSpeeds gameGuysRoulette_SpotFreqs;
extern s16 gameGuysRoulette_SpotEndX;
extern s16 gameGuysRoulette_LineWipeFrame;

void gameGuysRoulette_Init(void);
void gameGuysRoulette_StartExit(omObjData *obj);
void gameGuysRoulette_HideMasks(void);
void espAttrSet(u16, u16);
void gameGuysRoulette_InitLights(void);
void gameGuysRoulette_InitCamera(void);
void gameGuysRoulette_InitWindow(void);
void gameGuysRoulette_CreateScene(omObjData *obj);
void gameGuysRoulette_CheckExit(omObjData *obj);
void gameGuysRoulette_InitWheel(void);
void gameGuysRoulette_InitPlayerInfo(RoulettePlayerInfo *info);
void gameGuysRoulette_InitHud(omObjData *obj);
void gameGuysRoulette_InitDealer(omObjData *obj);
void gameGuysRoulette_InitWheelModel(omObjData *obj);
void gameGuysRoulette_InitChip(omObjData *obj);
void gameGuysRoulette_InitBall(omObjData *obj);
void gameGuysRoulette_InitBackground(omObjData *obj);
void gameGuysRoulette_UpdateMain(omObjData *obj);
void espImageSet(u16, s16);
void gameGuysRoulette_LoadSprite(u8 *sprite, s32 fileId, u16 attr);
void gameGuysRoulette_SetSpriteParams(RouletteSprite *params, s32 priority, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY);
void gameGuysRoulette_DrawSprite(RouletteSprite *params, u8 show);
void gameGuysRoulette_UpdateHud(omObjData *obj);
void gameGuysRoulette_UpdateIntro(void);
void gameGuysRoulette_ExplainProc(void);
void gameGuysRoulette_UpdateBet(void);
void gameGuysRoulette_BetProc(void);
void gameGuysRoulette_UpdateStartMes(void);
void gameGuysRoulette_UpdateSpin(void);
void gameGuysRoulette_UpdateFinishMes(void);
void gameGuysRoulette_UpdateResult(void);
s16 gameGuysRoulette_AskChoice(s16 win, s16 pad, s16 isCom, s16 presses);
void GMesDurationSet(s16, s32);
void gameGuysRoulette_ExitAfterFade(void);
void espScaleSet(u16, f32, f32);
void gameGuysRoulette_EraseSquare(s16 active, s16 cx, s16 cy, s16 r);
void gameGuysRoulette_DrawSpot(s16 active, s16 cx, s16 cy, s16 r, s16 color);
void gameGuysRoulette_ClearMasks(void);
void gameGuysRoulette_InitMasks(void);
void gameGuysRoulette_DrawSpotFixed(s16 active, s16 cx, s16 cy, s16 color);
void gameGuysRoulette_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1);
void gameGuysRoulette_OverlayMain(void);
s32 gameGuysRoulette_RandomBelow(f32 range);
void gameGuysRoulette_WaitMessage(s16 win);
void gameGuysRoulette_ResetSpots(void);
s32 gameGuysRoulette_UpdateSpots(void);
s32 gameGuysRoulette_UpdateLineWipe(s16 x);
s16 gameGuysRoulette_CreateScreenSprite(s32 fileId, s32 attr, s32 priority, s32 alpha);

#endif
