#ifndef LAST5_H
#define LAST5_H

// last5: the scene at the start of the last five turns. The standings are read out, then one of two
// events takes 10 coins from a player or gives 10 coins to one.

#include "common.h"
#include "../ovl_80_shared_board/FA250.h"
#include "game/window.h"
#include "../ovl_80_shared_board/1006F0.h"
#include "../ovl_80_shared_board/106A50.h"
#include "../ovl_80_shared_board/113520.h"
#include "../ovl_80_shared_board/ECA50.h"

typedef struct L5Spr {
    char pad0[0xA];
    s16 group;
    s16 *sprites;
} L5Spr;

// Data
extern L5Spr *last5_TitleSprites;
extern Vec last5_GuidePos;
extern Vec last5_HostPos;
extern Vec last5_HostStartPos;
extern Vec last5_MillenniumStarStartPos;
extern omObjData *last5_MillenniumStar;
extern s32 last5_GuideFace1;
extern s32 last5_GuideFace2;
extern s32 last5_PlayerRank[];
extern s32 last5_RankPlayer[];
extern s32 last5_StatusPosY[];
extern u32 last5_GiftHostMotionTbl[];
extern u32 last5_GuideMotionTbl[];
extern u32 last5_MillenniumStarMotionTbl[];
extern u32 last5_LossGuideMotionTbl[];
extern u32 last5_LossHostMotionTbl[];
extern u8 last5_BoardIndex;
extern u8 last5_GiftOddsTbl[];
extern u8 last5_LossOddsTbl[];

// Functions
void Last5_StatusSlideProc(void);
void Last5_ExitCheck(omObjData *);
void Last5_MainProc(void);
void Last5_CoinLossEvent(void);
void Last5_CoinGiftEvent(void);

#endif
