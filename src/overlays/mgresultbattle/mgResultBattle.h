#ifndef MGRESULTBATTLE_H
#define MGRESULTBATTLE_H

// Battle minigame results (overlay mgresultbattle).
//
// The players stand in finishing order. A Goomba with a sack flies over and drops each one's share
// of the pot (D_800CC698_main) as coins. Alone in each place, first gets 70% and second 30%; tied
// players change the shares (see mgResultBattle_ShareTbl). Any coins left over by rounding then go
// to one player picked at random, weighted 10, 20, 30, 40 from first to last place. The coins are
// added (at most 999) and the overlay returns.
//
// GwPlayer[].bonusCoin holds the finishing rank on entry. mgResultBattle_CalcPayout turns
// equal ranks into shared places.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8000Bxxx_main  sprite loading and sprite slot settings
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   MBBackDataInit  background setup

#include "common.h"

typedef struct MRBHookObj {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void); // same storage as mgResultBattle_CarrierState
} MRBHookObj;

typedef struct MRBPlayerObj {
    omObjData *obj;
    void (*func)();
} MRBPlayerObj;

typedef struct MrbSpark {
    /* 0x00 */ u8 state;
    /* 0x02 */ u16 coinSpr;
    /* 0x04 */ u16 sparkSpr;
    /* 0x08 */ s32 delay;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 velY;
    /* 0x1C */ f32 floorY;
} MrbSpark;

typedef struct MrbSprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} MrbSprModelEntry;

extern u8 mgResultBattle_PlaceOrder[4];
extern void (*mgResultBattle_CarrierState)(void);
extern void (*mgResultBattle_HudState)(void);
extern s8 mgResultBattle_ExitFadeF;
extern s32 mgResultBattle_VibratedF[4];
extern u16 mgResultBattle_NumBackSlot[];
extern u16 mgResultBattle_DigitSlot[][3];
extern omObjData *mgResultBattle_StandObj;
extern s8 mgResultBattle_State;
extern s32 mgResultBattle_Timer;
extern u16 D_800CC698_main;
extern const f32 mgResultBattle_ShareTbl[][4];
extern const s8 mgResultBattle_ShareDivF[];
extern s32 mgResultBattle_Leftover;
extern MRBPlayerObj mgResultBattle_PlayerObj[4];
extern s32 D_800A178C_main[][6];
extern void (*mgResultBattle_PlayerState)();
extern const char mgResultBattle_HookName[];
extern MrbSpark mgResultBattle_Coins[40];
extern MrbSprModelEntry *D_800CBB60_main;
extern omObjData *mgResultBattle_CoinObj;
extern void (*mgResultBattle_CoinState)(omObjData *);
extern const s32 mgResultBattle_StandModelFiles[];
extern const f32 mgResultBattle_StandRotY[];
extern void (*mgResultBattle_StandState)(omObjData *);
extern omObjData *mgResultBattle_HudObj;

void mgResultBattle_InitCamera(void);
void mgResultBattle_DrawBackShade(Gfx **dl, s32 arg1, s32 arg2);
void mgResultBattle_InitBack(void);
void mgResultBattle_CalcPayout(void);
void mgResultBattle_PlayerProc(void);
void mgResultBattle_CoinProc(void);
void mgResultBattle_CarrierProc(void);
void mgResultBattle_StandProc(void);
void mgResultBattle_HudProc(void);
void MBBackCreate(s32, s32);
void mgResultBattle_UpdateSystem(omObjData *obj);
void mgResultBattle_CheckExit(omObjData *obj);
void mgResultBattle_InitBackShade(void);
void mgResultBattle_UpdateCarrierDrop(void);
void mgResultBattle_ShowPayout(void);
void mgResultBattle_StartCarrier(void);
void MBPlayerCoinAdd(s32, s32);
void mgResultBattle_PlayerDestroy(void);
void mgResultBattle_PlayerIdle(void);
void mgResultBattle_UpdatePlayerWaitEnd(omObjData *obj);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
s16 HmfSprModelLink(s16, s32);
void Hu3DModelObjAllAttrChange(s16, s32, s32);
void mgResultBattle_CoinDestroy(void);
void mgResultBattle_UpdateCoins(omObjData *obj);
void HmfSprFrameSet(s16, s32);
void mgResultBattle_CarrierDestroy(void);
void mgResultBattle_CarrierIdle(void);
void mgResultBattle_HideCarrier(void);
void mgResultBattle_SetCarrierPos(f32 x, f32 y, f32 z);
void mgResultBattle_SetCarrierRotZ(f32 rotZ);
void mgResultBattle_ShowCarrier(void);
void mgResultBattle_StartPayoutDisplay(void);
void mgResultBattle_StandDestroy(void);
void mgResultBattle_UpdateStands(omObjData *obj);
void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void mgResultBattle_HudIdle(void);
void mgResultBattle_HudDestroy(void);
void espScaleSet(u16, f32, f32);
void mgResultBattle_ShowCoinNum(s16 place, s16 x, s16 y);
void mgResultBattle_StartPlayerReactions(void);
void espImageSet(u16, s16);
void mgResultBattle_OverlayMain(void);
void mgResultBattle_ClearVibrateF(void);
void mgResultBattle_DropCoins(f32 x, f32 y, f32 z, s32 n, f32 floorY);
void mgResultBattle_RestartStandMotion(void);
void mgResultBattle_HideCoinNum(s16 index);

#endif
