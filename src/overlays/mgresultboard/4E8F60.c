#include "common.h"
#include "../ovl_80_shared_board/105D50.h"
#include "mgResultBoard.h"

extern MgResultRank mgResultBoard_OldRanking[4];
extern MgResultRank mgResultBoard_Ranking[4];
extern s8 mgResultBoard_ExitF;

void espTPLvlSet(u16, u8);
void espAttrSet(u16, u16);
void espColorSet(u16, u8, u8, u8);
void mgResultBoard_DimDraw(Gfx **, s32, s32);
void mgResultBoard_CoinIconProc(void);
void mgResultBoard_FaceProc(void);
void mgResultBoard_DigitProc(void);
void mgResultBoard_PlaceProc(void);
void mgResultBoard_StarIconProc(void);
void mgResultBoard_SceneStart(void);
void mgResultBoard_ResultsUpdate(omObjData *);
void mgResultBoard_CameraInit(void);
void mgResultBoard_ExitCheck(omObjData *);
void mgResultBoard_BackInit(void);
void mgResultBoard_FrameSpriteCreate(void);
void mgResultBoard_RankingMake(void);
void MBBackDataInit(u32);
void MBBackCreate(s32, s32);
void mgResultBoard_DimCreate(void);
extern s32 mgResultBoard_BackList[];
void MBBackClose(void);
void MBBackKill(void);
s32 mgResultBoard_RowSpin(s8);
s32 mgResultBoard_RowShow(s8);
s32 mgResultBoard_PlaceShow(s32, s32);
s32 mgResultBoard_CoinGainShow(s32, s16);
s32 mgResultBoard_CoinTotalShow(s8, s16);
void mgResultBoard_RowDim(s8);
void mgResultBoard_RowLight(s32);
void mgResultBoard_CountSoundStart(s32);
void mgResultBoard_CountSoundStop(void);
s32 mgResultBoard_CoinGainTurn(s32, s8, s16);

typedef struct Unk {
    s32 unk_00;
} Unk;

extern Unk mgResultBoard_DigitObj; // unknown size
extern u32 mgResultBoard_State;
extern f32 mgResultBoard_Speed;
extern s32 mgResultBoard_StartF;
extern s32 mgResultBoard_Timer;
extern s8 mgResultBoard_Counter;
s32 mgResultBoard_PlaceTurn(omObjData *, s8, s8); /* extern */
extern omObjData *mgResultBoard_PlaceObj;

// updates mg star coins on results scene load

extern omObjData *mgResultBoard_CoinIconObj;
extern void (*mgResultBoard_CoinIconFunc)();
extern Vec mgResultBoard_CoinIconPos[];
s16 ModelRead2(s32, s32);
void mgResultBoard_CoinIconUpdate(void);
void mgResultBoard_CoinIconKill(void);

// Process: the coin symbol of each row.
void mgResultBoard_CoinIconProc(void) {
    omObjData *obj;
    s32 i;

    obj = omAddObj(0x14, 0xE, 0, -1, NULL);
    mgResultBoard_CoinIconObj = obj;
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            obj->model[1] = ModelRead2(0x180001, 0x2B9);
        } else {
            obj->model[i + 1] = Hu3DModelLink(obj->model[1]);
        }
        Hu3DMotionAttrChange(obj->model[i + 1], 2, 0);
        Hu3DModelPosSet(obj->model[i + 1], mgResultBoard_CoinIconPos[i].x, mgResultBoard_CoinIconPos[i].y, mgResultBoard_CoinIconPos[i].z);
        Hu3DMotionTimeSet(obj->model[i + 1], 0.0f);
        Hu3DModelCameraSet(obj->model[i + 1], 2);
        Hu3DModelAttrChange(obj->model[i + 1], 4, 0);
    }
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    omPrcSetDestructor(0, mgResultBoard_CoinIconKill);
    while (mgResultBoard_StartF == 0) {
        HuPrcVSleep();
    }
    mgResultBoard_CoinIconFunc = mgResultBoard_CoinIconUpdate;
    while (1) {
        mgResultBoard_CoinIconFunc(obj);
        HuPrcVSleep();
    }
}

// Nothing to do per frame.
void mgResultBoard_CoinIconUpdate(void) {
}

// Nothing to free.
void mgResultBoard_CoinIconKill(void) {
}
