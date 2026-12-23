#ifndef _OVL_MINIGAME_H
#define _OVL_MINIGAME_H

#include "ultra64.h"
#include "game/object.h"

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04;
    /* 0x08 */ s32 unk08;
} func_800E1BA8_minigame_UnkE8_ObjData; // Size 0xC

typedef struct {
    /* 0x000 */ s8 unk00[6];
    /* 0x006 */ u16 flags;
    /* 0x008 */ s32 floorSlowdown;
    /* 0x00C */ s32 floorGrip;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ s32 shapeTop;
    /* 0x018 */ char unk18[9];
    /* 0x021 */ u8 spriteNos[0x13];
    /* 0x034 */ f32 height;
    /* 0x038 */ f32 velY;
    /* 0x03C */ f32 angle;
    /* 0x040 */ s32 speed;
    /* 0x044 */ f32 unk44;
    /* 0x048 */ f32 radius;
    /* 0x04C */ f32 airSpeedScale;
    /* 0x050 */ u16 unk50;
    /* 0x052 */ s8 unk52;
    /* 0x053 */ char floorBox[2];
    /* 0x055 */ u8 wallAttr;
    /* 0x056 */ char headBox[1];
    /* 0x057 */ s8 padNo;
    /* 0x058 */ char unk58[1];
    /* 0x059 */ s8 playerNo;
    /* 0x05A */ s8 voiceModelNo;
    /* 0x05B */ s8 voiceMotionNo;
    /* 0x05C */ char unk5C[4];
    /* 0x060 */ s32 cameraYaw;
    /* 0x064 */ f32 punchReach;
    /* 0x068 */ f32 unk68;
    /* 0x06C */ f32 hitReach;
    /* 0x070 */ f32 hitRadius;
    /* 0x074 */ char unk74[0x18];
    /* 0x08C */ f32 ceilingY;
    /* 0x090 */ char unk90[8];
    /* 0x098 */ f32 shapeHeight;
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ char unkAA[2];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ f32 unkB0;
    /* 0x0B4 */ f32 speedScale;
    /* 0x0B8 */ char unkB8[0xB];
    /* 0x0C3 */ s8 unkC3;
    /* 0x0C4 */ s8 soundState;
    /* 0x0C5 */ char soundNo[7];
    /* 0x0CC */ f32 throwScale;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ s16 unkD2;
    /* 0x0D4 */ char unkD4[2];
    /* 0x0D6 */ s16 unkD6;
    /* 0x0D8 */ u16 unkD8;
    /* 0x0DA */ u16 unkDA;
    /* 0x0DC */ char unkDC[0xC];
    /* 0x0E8 */ func_800E1BA8_minigame_UnkE8_ObjData *unkE8;
    /* 0x0EC */ char unkEC[6];
    /* 0x0F2 */ u8 unkF2[0x12];
    /* 0x104 */ s32 unk104[21];
    /* 0x158 */ s32 unk158;
} func_800E1BA8_minigame_ObjData; // Size 0x15C

// Settings and results of a minigame, passed to MgFlowInit. Times are in frames, and -1 turns one off.
// timerMode: 0 counts up to timeLimit, 1 counts down to 0, 2 stands still. timeDisplay: 0 nothing, 1 clock, 2 seconds.
// timerMode acts on timer, unless timer is -1. With timeDisplay 1 the clock counts up and play ends at timeLimit.
// If timeLimit is not -1, the last 30 seconds before it are also shown as a countdown.
typedef struct {
    /* 0x00 */ u8 state;
    /* 0x01 */ s8 type;
    /* 0x02 */ s8 timerMode;
    /* 0x03 */ s8 timeDisplay;
    /* 0x04 */ s8 newRecordF;
    /* 0x05 */ s8 gaugeType;
    /* 0x06 */ s8 resultType;
    /* 0x07 */ char unk07[1];
    /* 0x08 */ s32 gaugeValue0;
    /* 0x0C */ s32 gaugeValue1;
    /* 0x10 */ s32 gaugeValue2;
    /* 0x14 */ s32 gaugeValue3;
    /* 0x18 */ s8 winner;
    /* 0x19 */ char otherWinners[3];
    /* 0x1C */ s16 openDelay;
    /* 0x1E */ s16 timer;
    /* 0x20 */ s16 timeLimit;
    /* 0x22 */ s16 finishDelay;
    /* 0x24 */ s16 closeDelay;
} MgFlowData; // Size unknown (>= 0x26 and <= 0x28)

void MgPhysicsInit(void);
void MgShadowTypeSet(s8);
void MgPlayerCreate(omObjData *, u32, s32, u16, s32, s32);
void MgPlayerMotionUpdate(omObjData *);
s32 MgPlayerMotionSet(omObjData *, u16);
void MgPlayerMotionRegisterData(omObjData *, u16, s32, s32, u16);
void MgFlowInit(MgFlowData *);
u8 MgFlowStateGet(void);
void MgFlowStateNext(void);
void MgFlowResultDelaySet(s32);
u8 MgFlowUpdate(void);

extern s16 MgFloorObjNum;
extern s16 MgItemNum;
extern omObjData *MgFloorObjs[];
extern u16 MgPlayerNum;
extern omObjData *MgPlayerObjs[];

#endif
