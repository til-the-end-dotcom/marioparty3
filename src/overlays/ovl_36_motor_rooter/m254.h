#ifndef MOTOR_ROOTER_M254_H
#define MOTOR_ROOTER_M254_H

#include "overlays/ovl_36.h"

// Motor Rooter (m254): two players race in hover cars through a winding pipe, each on their own
// half of the screen. The pipe has eight lanes around its inside and the stick turns from lane to
// lane. Items (arrows) raise the boost level (up to 5), which wears off over time, and hitting a
// wall away from its opening takes up to three levels. The first to the finish wins 10 coins. After
// 60 seconds with no winner it is a draw.
//
// Player flags: 0x01 control locked, 0x02 hit wobble, 0x04 turning right, 0x08 turning left,
// 0x10 winner, 0x20 pickup hop, 0x40 race over, 0x80 stopped, 0x100 starting up,
// 0x200 riding in, 0x400 spinning out.
// Effect flags: 1 pickup, 2 wall hit, 4 end of race.
// Control type: 0 one lane per push of the stick, 1 keeps turning while held, 2 A and B.

// One side's walls, items and effects. There are 10 walls at most, shown three at a time in
// "slots".
typedef struct {
    /* 0x00 */ omObjData *wallObj;
    /* 0x04 */ s16 wallSprites[21];
    /* 0x2E */ s16 slotWall[3];
    /* 0x34 */ s16 slotGapLanes[3][3];
    /* 0x46 */ s16 slotFrame[3];
    /* 0x4C */ s16 wallPos[10];
    /* 0x60 */ s16 wallLane[10];
    /* 0x74 */ s16 wallType[10];
    /* 0x88 */ s16 nextWall;
    /* 0x8A */ s16 camPathIndex;
    /* 0x8C */ omObjData *itemObj;
    /* 0x90 */ s16 modelItem[15];
    /* 0xAE */ s16 nextItem;
    /* 0xB0 */ s16 effectSprites[5];
    /* 0xBA */ s16 effectFrames[5];
    /* 0xC4 */ s8 burstDelay[4];
    /* 0xC8 */ s8 burstRepeat[4];
    /* 0xCC */ char unkCC[8];
    /* 0xD4 */ s16 burstDoneCount;
    /* 0xD6 */ char unkD6[0x1E];
} PlayerView; // Size 0xF4

typedef struct {
    // 0 to 6: how many of each object exist; later the burst timers, 4 a side
    /* 0x00 */ s8 count[0x10];
    /* 0x10 */ s16 effectTimer[8];
    /* 0x20 */ f32 timerStop;
    /* 0x24 */ char unk24[0xC];
} MinigameWork; // Size 0x30

typedef struct {
    /* 0x000 */ PlayerView *views;
    /* 0x004 */ f32 pathLength;
    /* 0x008 */ f32 finishDist;
    /* 0x00C */ s16 pointCount;
    /* 0x00E */ s16 viewRange;
    /* 0x010 */ f32 timeLeft;
    /* 0x014 */ s16 itemPos[100];
    /* 0x0DC */ s16 itemLane[100];
    /* 0x1A4 */ MinigameWork work;
} MinigameData; // Size 0x1D4

// One racer.
typedef struct {
    /* 0x00 */ omObjData *object;
    /* 0x04 */ s16 padId;
    /* 0x06 */ s16 isCpu;
    /* 0x08 */ s32 flags;
    /* 0x0C */ f32 dist;
    /* 0x10 */ f32 speed;
    /* 0x14 */ s8 boostLevel;
    /* 0x16 */ s16 lane;
    /* 0x18 */ f32 angle;
    /* 0x1C */ s16 pathIndex;
    /* 0x1E */ s16 gaugeSprites[5];
    /* 0x28 */ s16 gaugeFade[5];
    /* 0x32 */ u8 updateAnimation;
    /* 0x34 */ s16 motion;
    /* 0x36 */ char unk36[0x12];
    /* 0x48 */ s16 hopAngle;
    /* 0x4A */ s16 mapIconSprite;
    /* 0x4C */ s16 boostTimer;
    /* 0x4E */ char unk4E[0xA];
    /* 0x58 */ Vec startPos;
    /* 0x64 */ f32 targetRotY;
    /* 0x68 */ f32 drawBob;
    /* 0x6C */ f32 drawAngle;
    /* 0x70 */ f32 drawHop;
    /* 0x74 */ f32 spinRotY;
    /* 0x78 */ u16 effectFlags;
    /* 0x7A */ char unk7A[2];
    /* 0x7C */ f32 vehicleBob;
    /* 0x80 */ f32 vehicleAngle;
    /* 0x84 */ f32 vehicleHop;
    /* 0x88 */ s16 wallSeStarted;
    /* 0x8A */ s16 wallSeId;
} m254_Player; // Size 0x8C

#endif
