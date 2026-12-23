#ifndef MGRESULTDEALER_H
#define MGRESULTDEALER_H

// The results scene after a Game Guy minigame. It shows the player who played: the first one in
// the lowest numbered group. The coins times the multiplier are counted up into the total.
// If the total is above 0, that many coins rain down (at most 50 are shown) and the player
// celebrates under spotlights: one for under 50 coins, two for 50 or more, three for 100 or more.
// If it is 0, the screen darkens, a hammer falls on the player and bounces off, and the player
// does the losing motion.

#include "common.h"

typedef struct MgResultDealerHost {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)();
} MgResultDealerHost;

typedef struct MrdlCoinFall {
    /* 0x00 */ u8 active;
    /* 0x02 */ u16 spr;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec pos;
    /* 0x14 */ f32 speed;
} MrdlCoinFall; // sizeof 0x18

typedef struct MrdlObjProc {
    omObjData *obj;
    void (*func)(omObjData *);
} MrdlObjProc;

// Data
extern HuSprite *mgresultdealer_PictureSpr;
extern MrdlCoinFall mgresultdealer_Coins2[40];
extern MrdlCoinFall mgresultdealer_Coins[40];
extern MrdlObjProc mgresultdealer_FadeProc;
extern Vec mgresultdealer_DropPos;
extern Vec mgresultdealer_DropRot;
extern f32 mgresultdealer_DropSpeed;
extern omObjData *mgresultdealer_CoinObj;
extern omObjData *mgresultdealer_ScoreObj;
extern s16 mgresultdealer_FadeAlpha;
extern s16 mgresultdealer_FadeModel;
extern s16 mgresultdealer_WinMotionNo;
extern s16 mgresultdealer_LoseMotionNo;
extern s16 mgresultdealer_SparkModels[];
extern s16 mgresultdealer_SparkTimer;
extern s16 mgresultdealer_PlayerMotions[4];
extern s32 mgresultdealer_CoinCount;
extern s32 mgresultdealer_CoinInterval;
extern s32 mgresultdealer_CoinVibrateF;
extern s32 mgresultdealer_CoinEndSeF;
extern s32 mgresultdealer_CoinShownMax;
extern s32 mgresultdealer_CoinTimer;
extern s32 mgresultdealer_CoinTotal;
extern s32 mgresultdealer_FadeTimer;
extern s32 mgresultdealer_PictureSprId;
extern s32 mgresultdealer_ScoreWaitTimer;
extern s32 mgresultdealer_ScoreCountStep;
extern s32 mgresultdealer_ScoreCountedF;
extern s32 mgresultdealer_ScoreEndTimer;
extern s32 mgresultdealer_ScoreShown;
extern s32 mgresultdealer_ScoreShownF;
extern s32 mgresultdealer_SparkModelFiles[];
extern s32 mgresultdealer_StepTimer;
extern s8 mgresultdealer_CoinsDoneF;
extern s8 mgresultdealer_CoinsOnF;
extern s8 mgresultdealer_DropLandedF;
extern s8 mgresultdealer_DropReq;
extern s8 mgresultdealer_DropUnused;
extern s8 mgresultdealer_ExitState;
extern s8 mgresultdealer_FadeDoneF;
extern s8 mgresultdealer_FadeReq;
extern s8 mgresultdealer_ScoreDoneF;
extern s8 mgresultdealer_ScoreOnF;
extern s8 mgresultdealer_MainStep;
extern u16 mgresultdealer_CoinModel2;
extern u16 mgresultdealer_CoinModel;
extern u16 mgresultdealer_ScoreSprs[];
extern void *mgresultdealer_PictureData;

// Functions
void mgresultdealer_SparkStartExec(void);
void mgresultdealer_SparkCreate(void);
void mgresultdealer_DropFall();
void mgresultdealer_ScoreDispOn(void);
void mgresultdealer_ScorePopOut(void);
extern void (*mgresultdealer_ScoreFunc)(void);
void mgresultdealer_CameraSetFromModel(s16);
void mgresultdealer_SparkEmit(s16);
void mgresultdealer_MainUpdate(omObjData *object);
void mgresultdealer_ActorsCreate(void);
void mgresultdealer_CoinsCreate(void);
void mgresultdealer_FadeCreate(void);
void mgresultdealer_ScoreCreate(void);
void mgresultdealer_BackCreate(void);
void mgresultdealer_ExitCheck(void);
void mgresultdealer_BackSprCreate(void);
void mgresultdealer_DropStart(void);
s8 mgresultdealer_DropLandedCheck(void);
void mgresultdealer_SparkStart(void);
void mgresultdealer_WinMotionSet(void);
void mgresultdealer_LoseMotionSet(void);
void mgresultdealer_CoinsStart(s32 coins);
s8 mgresultdealer_CoinsDoneCheck(void);
void mgresultdealer_FadeStart(void);
s8 mgresultdealer_FadeDoneCheck(void);
void mgresultdealer_ScoreStart(void);
s32 mgresultdealer_ScoreShownCheck(void);
s32 mgresultdealer_ScoreCountedCheck(void);
s8 mgresultdealer_ScoreDoneCheck(void);
void mgresultdealer_DropStub(void);
void mgresultdealer_DropBounce();
void mgresultdealer_DropSettle();
void mgresultdealer_SparkHook(s16);
void mgresultdealer_SparkRestart(void);
extern void (*mgresultdealer_CoinFunc)(omObjData *);
void mgresultdealer_CoinsUpdate(omObjData *obj);
void mgresultdealer_CoinsStub(void);
void mgresultdealer_FadeDraw(Gfx **, s32, s32);
void mgresultdealer_FadeUpdate();
void mgresultdealer_FadeStub(void);
void mgresultdealer_FadeAlphaSet(u8);
void mgresultdealer_ScoreCountWait(void);
void mgresultdealer_ScoreStub(void);
void mgresultdealer_ScoreCountUp(void);
void mgresultdealer_ScoreEndWait(void);
void mgresultdealer_ScorePopIn(void);

#endif
