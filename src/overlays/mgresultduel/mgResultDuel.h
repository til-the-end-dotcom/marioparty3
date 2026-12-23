#ifndef MGRESULTDUEL_H
#define MGRESULTDUEL_H

// Duel minigame results (overlay mgresultduel).
//
// The two players walk in from the sides. The host flies in and hits the bank, which throws
// the prize coins to the winner, and the winner's status display counts them up. A draw
// skips the coins.
//
// The prize is meant to be the winner's game and bonus coins (see the note in 4F01F0.c about
// the game coins). When GwSystem.bank_coins is 0
// it is multiplied by 2, 3 or 4 depending on the turn, and the bank's counter rolls to 5.
//
// mgResultDuel_WinSide: -1 left player won, 1 right player won, 2 draw.
//
// Each actor is a process that calls its current state function every frame. The Start...
// functions change that state.
//
// Unnamed shared functions used (meanings inferred from use):
//   func_8001Cxxx_main  model flags and motions (flag 4 hides a model)
//   MBDCoinChangeInit to func_800F7xxx_name_81  the duel status display

typedef struct MgResultDuelMotion {
    char unk_00[0x14];
    f32 unk_14;
} MgResultDuelMotion;

typedef struct MgResultDuelActor {
    omObjData *obj;
    void (*objFunc)(omObjData *); // func pointer
} MgResultDuelActor;

typedef struct MgPathView {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *points;
} MgPathView;

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct MrdAnimEntry {
    /* 0x00 */ s16 count;
    /* 0x02 */ char unk02[6];
} MrdAnimEntry; // sizeof 0x8

typedef struct MrdAnimBank {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ MrdAnimEntry *anims;
    /* 0x14 */ char unk14[4];
} MrdAnimBank; // sizeof 0x18

typedef struct MrdCoin {
    /* 0x00 */ u8 active;
    /* 0x02 */ u16 spr;
    /* 0x04 */ s32 timer;
    /* 0x08 */ f32 offsetX;
    /* 0x0C */ f32 offsetY;
    /* 0x10 */ f32 offsetZ;
    /* 0x14 */ f32 vel;
} MrdCoin;

typedef struct MrdSprModelEntry {
    /* 0x00 */ u16 model;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 pad[0x1A];
} MrdSprModelEntry;

extern MgResultDuelActor mgResultDuel_Bank;
extern s8 mgResultDuel_ExitFadeF;
extern void (*mgResultDuel_BankState)(void);
extern void (*mgResultDuel_CoinState)(void);
extern void (*mgResultDuel_HostState)(void);
extern void (*mgResultDuel_LeftState)();
extern void (*mgResultDuel_RightState)();
extern MotionLinkWork *HmfAnimTbl;
extern u8 mgResultDuel_CoinSide;
extern s8 mgResultDuel_PlayerNo[];
extern const s16 mgResultDuel_StatusPos[];
extern s32 mgResultDuel_PrizeCoins;
extern s8 mgResultDuel_WinSide;
extern u8 D_128CC60[];
extern s8 mgResultDuel_State;
extern s32 mgResultDuel_Timer;
extern s32 CharModelFileTbl[][6];
extern MgResultDuelActor mgResultDuel_Left;
extern MrdAnimBank *HuAnimDataTbl;
extern s32 mgResultDuel_VibratedF;
extern s8 mgResultDuel_BankSettleF;
extern s8 mgResultDuel_RightPlayerNo;
extern MgResultDuelActor mgResultDuel_Right;
extern MrdSprModelEntry *HmfSprData;
extern u16 mgResultDuel_CoinSprModel;
extern u16 mgResultDuel_SparkSprModel;
extern MrdCoin mgResultDuel_Coins[];
extern MrdCoin mgResultDuel_Sparks[];
extern omObjData *mgResultDuel_CoinObj;
extern s32 mgResultDuel_CoinFrame;
extern s32 mgResultDuel_CoinTotal;
extern s32 mgResultDuel_CoinsLaunched;
extern s32 mgResultDuel_CoinsLanded;
extern s32 mgResultDuel_CoinLaunchNum;
extern s32 mgResultDuel_CoinInterval;
extern MgResultDuelActor mgResultDuel_Host;
extern s32 mgResultDuel_HostMotions[3];
extern s16 mgResultDuel_HostAnimSlot;
extern s16 mgResultDuel_HostMotion0Low;
extern const f32 mgResultDuel_HostPath[5][3];
extern const f32 mgResultDuel_HostPathKeys[];
extern const f32 mgResultDuel_HostPathEnds[];
extern s16 mgResultDuel_HostMotion1Low;
extern s16 mgResultDuel_HostMotion2Low;

#endif
