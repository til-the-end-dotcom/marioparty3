#ifndef GAMEGUYSSWEETSURPRISE_H
#define GAMEGUYSSWEETSURPRISE_H

// Game Guy's Sweet Surprise (overlay game_guys_sweet_surprise). One player.
//
// The player bets on one of two Chain Chomps in an eating contest. The left one pays 2
// times, the right one 4 to 64 times, and the bigger the payout the more likely the left
// one is to get each turn. Turns give one side 1 or 2 bites, and 6 bites finish a cake
// and win. A winning player's bonus coin value is the multiplier, a losing player's is 0.
//
// Before the game three colored spotlights circle over a dark screen and merge. They are
// drawn by the second file into two paletted images, one for the color and one for the
// darkness, each with three buffers that are shown in turn.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8005xxxx_main, func_8006xxxx_main  message windows
//   func_8001Cxxx_main                      model flags and motions
//   func_8000Bxxx_main                      models and sprites (8000BB54 shows a sprite,
//                                           8000BB94 hides it)

typedef struct SweetSurpriseGame {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 port;
    /* 0x04 */ s16 chr;
    /* 0x06 */ s16 comF;
    /* 0x08 */ s16 level;
    /* 0x0A */ s16 startCoins;
    /* 0x0C */ s16 coins;
} SweetSurpriseGame;

typedef struct SweetSurpriseShorts4 {
    s16 v[4];
} SweetSurpriseShorts4;

typedef struct SweetSurpriseShorts6 {
    s16 v[6];
} SweetSurpriseShorts6;

typedef struct SweetSurpriseFiles4 {
    s32 v[4];
} SweetSurpriseFiles4;

typedef struct SweetSurpriseSpot {
    /* 0x00 */ s16 activeF;
    /* 0x02 */ s16 color;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 radius;
    /* 0x0A */ s16 freqX;
    /* 0x0C */ s16 freqY;
    /* 0x0E */ s16 unused0E;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 angleStep;
} SweetSurpriseSpot;

typedef struct SweetSurpriseSpotHistory {
    /* 0x00 */ s16 activeF[4];
    /* 0x08 */ s16 x[4];
    /* 0x10 */ s16 y[4];
    /* 0x18 */ s16 radius[4];
} SweetSurpriseSpotHistory;

typedef struct SweetSurpriseCanvasSprite {
    /* 0x00 */ char unk_00[0x84];
    /* 0x84 */ u8 ***unk_84;
} SweetSurpriseCanvasSprite;

typedef struct SweetSurpriseCanvas {
    /* 0x00 */ SweetSurpriseCanvasSprite *sprData;
    /* 0x04 */ u8 *buffers[3];
    /* 0x10 */ s16 sprite;
    /* 0x12 */ s16 alpha;
} SweetSurpriseCanvas; // sizeof 0x14

typedef struct SweetSurpriseSpotSpeeds {
    /* 0x00 */ s16 v[3][2];
} SweetSurpriseSpotSpeeds;

extern u16 D_800D530C_main;
extern s16 sweetSurprise_PanelSprite;
extern s16 sweetSurprise_PopupEffectF;
extern s16 sweetSurprise_LeftBiteF;
extern s16 sweetSurprise_RightBiteF;
extern u16 sweetSurprise_Sprites[];
extern s16 sweetSurprise_JudgeWaitF;
extern s16 sweetSurprise_WonF;
extern s16 sweetSurprise_Choice;
extern s16 sweetSurprise_WinningSide;
extern s16 sweetSurprise_LeftMotion;
extern s16 sweetSurprise_LeftMove;
extern s16 sweetSurprise_RightMotion;
extern s16 sweetSurprise_RightMove;
extern s16 sweetSurprise_ComPressDelays[];
extern s16 sweetSurprise_ComSpeed;
extern s16 sweetSurprise_IntroStep;
extern Process *sweetSurprise_WindowProc;
extern Process *sweetSurprise_NameProc;
extern s16 sweetSurprise_ProcDoneF;
extern s16 sweetSurprise_ChompNames[];
extern s16 sweetSurprise_CursorShownF;
extern s16 sweetSurprise_ChoosingF;
extern s16 sweetSurprise_GameGuyMotion;
extern s16 sweetSurprise_GameGuyJumpF;
extern SweetSurpriseGame sweetSurprise_Game;
extern const SweetSurpriseShorts6 sweetSurprise_Payouts;
extern const SweetSurpriseShorts6 sweetSurprise_LeftChances;
extern s16 sweetSurprise_ComChoice;
extern s16 sweetSurprise_ChanceTotal;
extern s16 sweetSurprise_LeftChance;
extern s16 sweetSurprise_Odds[];
extern s16 sweetSurprise_BiteCounts[];
extern s16 sweetSurprise_PopupStep;
extern u16 sweetSurprise_PopupFlickerCount;
extern f32 sweetSurprise_PopupScale;
extern s16 sweetSurprise_PopupPulseF;
extern s16 sweetSurprise_CursorX[][4];
extern s16 sweetSurprise_CursorY[][4];
extern f32 sweetSurprise_CursorScale;
extern s16 sweetSurprise_CursorStep;
extern f32 sweetSurprise_MarkScale;
extern s16 sweetSurprise_MarkStep;
extern s16 sweetSurprise_UnusedMarkValue;
extern s16 sweetSurprise_MarkedChoice;
extern s16 sweetSurprise_FlowStep;
extern s16 sweetSurprise_FlowTimer;
extern s16 sweetSurprise_ResultWindow;
extern char *sweetSurprise_CharNames[];
extern const char sweetSurprise_LostFormat[];
extern char sweetSurprise_MessageText[];
extern u16 sweetSurprise_PlayerChr;
extern s16 sweetSurprise_FaceDropStep;
extern f32 sweetSurprise_FaceDropTime;
extern Vec sweetSurprise_FaceSpots[];
extern s16 sweetSurprise_FaceDropF;
extern s16 sweetSurprise_ChompModel;
extern const SweetSurpriseFiles4 sweetSurprise_ChompMotions;
extern const SweetSurpriseFiles4 sweetSurprise_RightChompFiles;
extern const char sweetSurprise_ChompTextureName[];
extern s16 sweetSurprise_GameGuyShownMotion;
extern s16 sweetSurprise_GameGuyJumpStep;
extern s16 sweetSurprise_GameGuyJumpTimer;
extern f32 sweetSurprise_GameGuyJumpTime;
extern f32 sweetSurprise_GameGuyShadowScale;
extern s16 sweetSurprise_BiteTimer;
extern s16 sweetSurprise_EatingStep;
extern s16 sweetSurprise_ChoiceStep;
extern s16 sweetSurprise_ChoiceRepeatTimer;
extern s16 sweetSurprise_Countdown;
extern s16 sweetSurprise_CountdownFrames;
extern s16 sweetSurprise_RevealStep;
extern s16 sweetSurprise_CakeDropStep;
extern f32 sweetSurprise_CakeDropTime;
extern f32 sweetSurprise_CakeHeight;
extern s16 sweetSurprise_CakeDropF;
extern const SweetSurpriseShorts4 sweetSurprise_ChoiceKeys;
extern const SweetSurpriseShorts4 sweetSurprise_ChoiceButtons;
extern const SweetSurpriseShorts4 sweetSurprise_PlayerOrder;
extern s16 sweetSurprise_ContestStep;
extern s16 sweetSurprise_ContestEndTimer;
extern s16 sweetSurprise_PopupPulseCount;
extern omObjData *sweetSurprise_GameGuyObj;
extern omObjData *sweetSurprise_SpriteObj;
extern omObjData *sweetSurprise_FaceMarkerObj;
extern omObjData *sweetSurprise_LeftChompObj;
extern omObjData *sweetSurprise_RightChompObj;
extern omObjData *sweetSurprise_PopupObj;
extern omObjData *sweetSurprise_BiteEffectObj;
extern s16 sweetSurprise_BackFrame;
extern s16 sweetSurprise_BackTimer;
extern s16 sweetSurprise_LeftChainBobStep;
extern s16 sweetSurprise_LeftChainBob;
extern s16 sweetSurprise_LeftShownMotion;
extern f32 sweetSurprise_LeftShadowScale;
extern s16 sweetSurprise_LeftLungeStep;
extern s16 sweetSurprise_LeftLungeTimer;
extern f32 sweetSurprise_LeftSwayStep;
extern f32 sweetSurprise_LeftSway;
extern f32 sweetSurprise_LeftLungeX;
extern s16 sweetSurprise_RightChainBobStep;
extern s16 sweetSurprise_RightChainBob;
extern f32 sweetSurprise_RightChainSpacing;
extern f32 sweetSurprise_RightChainWave;
extern s16 sweetSurprise_RightShownMotion;
extern f32 sweetSurprise_RightShadowScale;
extern s16 sweetSurprise_RightLungeStep;
extern s16 sweetSurprise_RightLungeTimer;
extern f32 sweetSurprise_RightSwayStep;
extern f32 sweetSurprise_RightSway;
extern f32 sweetSurprise_RightLungeX;
extern s16 sweetSurprise_SpotTimer;
extern s16 sweetSurprise_SpotStartY;
extern SweetSurpriseSpot sweetSurprise_Spots[3];
extern s16 sweetSurprise_SpotCenterX;
extern s16 sweetSurprise_SpotCenterY;
extern s16 sweetSurprise_SpotOrbit;
extern s16 sweetSurprise_SpotEndY;
extern SweetSurpriseSpotHistory sweetSurprise_SpotHistory[3];
extern SweetSurpriseCanvas sweetSurprise_ColorCanvas;
extern SweetSurpriseCanvas sweetSurprise_MaskCanvas;
extern s16 sweetSurprise_CanvasNo;
extern const SweetSurpriseSpotSpeeds sweetSurprise_SpotSpeeds;
extern s16 sweetSurprise_SpotEndX;
extern s16 sweetSurprise_BeamTimer;

void sweetSurprise_Start(void);
void sweetSurprise_AnimateBackground(void);
void sweetSurprise_UpdateOddsMark(void);
void sweetSurprise_UpdateFaceCursor(void);
void sweetSurprise_UpdateCakes(void);
void sweetSurprise_UpdateCoinDisplay(void);
void sweetSurprise_PayAndLeave(omObjData *obj);
void HuSprResKillAll(void);
void sweetSurprise_HideSpotlights(void);
s16 sweetSurprise_CreateSprite(s32 file, s32 attr, u16 prio, s16 x, s16 y);
void sweetSurprise_InitLeftBiteEffect(omObjData *obj);
void sweetSurprise_InitRightBiteEffect(omObjData *obj);
void sweetSurprise_InitBackground(void);
void sweetSurprise_InitOddsPanel(void);
void sweetSurprise_InitOddsNumbers(void);
void sweetSurprise_InitOddsMarks(void);
void sweetSurprise_InitFaceCursor(void);
void sweetSurprise_InitCakes(void);
void sweetSurprise_InitCoinDisplay(void);
void sweetSurprise_UpdateSprites(void);
void sweetSurprise_CreateCamera(void);
void sweetSurprise_InitWindows(void);
void sweetSurprise_InitPlayerData(void);
void sweetSurprise_InitGame(omObjData *obj);
void sweetSurprise_WatchPracticeEnd(omObjData *obj);
void espDispOff(u16);
void sweetSurprise_UpdatePopupEffect(omObjData *obj);
void sweetSurprise_UpdateLeftBiteEffect(omObjData *obj);
void sweetSurprise_UpdateRightBiteEffect(omObjData *obj);
void sweetSurprise_UpdateFlow(omObjData *obj);
void sweetSurprise_RulesProc(void);
void sweetSurprise_NameWindowsProc(void);
void sweetSurprise_UpdateChoice(omObjData *obj);
void sweetSurprise_ConfirmProc(void);
void sweetSurprise_UpdateReveal(omObjData *obj);
s32 sweetSurprise_UpdateSpotlights(void);
void Hu3DModelObjReplace(s16, char *, s16, char *);
void sweetSurprise_UpdateGameGuy(omObjData *obj);
Vec2f sweetSurprise_GetScreenPos(f32 x, f32 y, f32 z);
void espImageSet(u16, s16);
void espScaleSet(u16, f32, f32);
void GMesDurationSet(s16, s16);
void sweetSurprise_RunContest(omObjData *obj);
void sweetSurprise_UpdateIntro(omObjData *obj);
void sweetSurprise_JudgeResult(omObjData *obj);
void HmfAnimFlagSet(s16, s32, s32);
void sweetSurprise_UpdateLeftChomp(omObjData *obj);
s16 sweetSurprise_OpenWindow(s16 x, s16 y, s16 rows);
void sweetSurprise_WaitWindow(s16 window, s16 port, s16 comF);
s16 sweetSurprise_AskChoice(s16 window, s16 port, s16 comF, s16 comCursor);
void sweetSurprise_CloseWindow(s16 window);
void sweetSurprise_UpdateEating(omObjData *obj);
void sweetSurprise_InitBet(void);
void sweetSurprise_InitSprites(omObjData *obj);
void sweetSurprise_InitFaceMarker(omObjData *obj);
void sweetSurprise_InitGameGuy(omObjData *obj);
void sweetSurprise_InitLeftChomp(omObjData *obj);
void sweetSurprise_InitRightChomp(omObjData *obj);
void sweetSurprise_InitPopup(omObjData *obj);
void sweetSurprise_CreateBiteEffects(omObjData *obj);
void sweetSurprise_Exit(void);
void sweetSurprise_UpdateFaceMarker(omObjData *obj);
void sweetSurprise_UpdateRightChomp(omObjData *obj);
void sweetSurprise_InitPopupEffect(omObjData *obj);
void sweetSurprise_UpdatePopup(omObjData *obj);
void espAttrSet(u16, u16);
void sweetSurprise_EraseSquare(s16 active, s16 cx, s16 cy, s16 r);
void sweetSurprise_DrawCircle(s16 active, s16 cx, s16 cy, s16 r, s16 color);
void sweetSurprise_ClearCanvases(void);
void sweetSurprise_InitCanvases(void);
void sweetSurprise_DrawSpot(s16 active, s16 cx, s16 cy, s16 color);
void sweetSurprise_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1);
void sweetSurprise_OverlayMain(void);
s32 sweetSurprise_Random(f32 range);
void sweetSurprise_ResetSpotlights(void);
s32 sweetSurprise_UpdateBeamWipe(s16 x);
s16 sweetSurprise_CreateOverlayImage(s32 file, s32 attr, s32 priority, s32 alpha);

#endif
