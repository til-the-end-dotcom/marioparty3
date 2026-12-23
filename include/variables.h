#ifndef _VARIABLES_H_
#define _VARIABLES_H_

#include "common.h"
#include "common_structs.h"

extern s16 omovlevtno;
extern s16 HuAudSeqId;
extern UnkDiceRelated MBDiceData[5];
extern s16 mbItemUseBtnF;
extern u8 mbDiceRolledF;
extern s32 D_800A12D4_main;
extern s32 mbPlayerVoiceDisableF;
extern s8 mbMajinLampStarF;
extern s16 mbBranchHelpF;
extern UnkOvl81 D_800D1360;
extern u8 Hu3DBGColorF;
extern s16 D_800C9930_main;
extern char omDbgStrBuf[];
extern u16 HuPadBtnDown[4];
extern u16 omSysExitReq;
extern u8 omPauseDisableF;
extern MinigameTable D_800A6D44_main[];
extern s16 omovlhisidx;
extern omOvlHisData omovlhis[12];

// extern Unk800D6B48 D_800D6B48_main[2];

extern s16 mbBoardMusicNo;
extern s16 mbOvlExitF;

//pause
extern u8 HuWinPauseF;

//esprite
extern D_800CCF58_main_Struct* Hu3DMotionData;

#endif //_VARIABLES_H_
