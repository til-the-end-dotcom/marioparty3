#ifndef PUMPPUMPAWAY_H
#define PUMPPUMPAWAY_H

#include "ultra64.h"
#include "game/object.h"

// Pump, Pump and Away (overlay pump_pump_away).
//
// Two teams of two. For 10 seconds each player works a pump by pressing A and B (or Z) in turn;
// each stroke adds to the team's fuel, and a full stroke adds far more than a short one. When the
// two totals are equal and not zero, one team picked at random gets 40 more. When they differ by
// less than 40, the team ahead is raised to 40 more than the other. Then both rockets fly. The
// team whose rocket climbs higher wins and each of its players gets 10 coins; equal heights, as
// when neither team has any fuel, are a draw. The best height is kept as the minigame record.
//
// pumpPumpAway_State: 0 "start" message, 1 wait for it, 2 pumping, 3 count the fuel, 4 flight,
// 5 one rocket is coming down, 6 fade to the landing, 7 landing, 8 "finish" message, 9 record
// message, 10 result, 11 leave. The state is advanced by adding pumpPumpAway_StateStep.

typedef struct PumpPumpAwayParachute {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 side;
    /* 0x08 */ f32 angle;
    /* 0x0C */ omObjData *obj;
} PumpPumpAwayParachute; // sizeof 0x10

typedef struct PumpPumpAwayEntry {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ s16 unk_16;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s16 unk_40;
    /* 0x42 */ s16 unk_42;
    /* 0x44 */ Vec unk_44;
    /* 0x50 */ Vec unk_50;
    /* 0x5C */ Vec unk_5C;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ Vec unk_78;
} PumpPumpAwayEntry; // sizeof 0x84

typedef struct PumpPumpAwayPuff {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 alpha;
    /* 0x08 */ f32 speed;
    /* 0x0C */ omObjData *obj;
} PumpPumpAwayPuff; // sizeof 0x10

typedef struct PumpPumpAwayTank {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 step;
    /* 0x08 */ s32 level;
    /* 0x0C */ s32 fuel;
} PumpPumpAwayTank; // sizeof 0x10

// A Lakitu holding a height sign.
typedef struct PumpPumpAwayMarker {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 step;
    /* 0x08 */ f32 bobAngle;
    /* 0x0C */ s32 stopped;
} PumpPumpAwayMarker; // sizeof 0x10

typedef struct PumpPumpAwayTexture {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ void *pixels;
    /* 0x0C */ void *palette;
} PumpPumpAwayTexture; // sizeof 0x10

typedef struct PumpPumpAwayFastFlyer {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 stopped;
    /* 0x08 */ s32 dir;
    /* 0x0C */ f32 speed;
} PumpPumpAwayFastFlyer; // sizeof 0x10

typedef struct PumpPumpAwayPlayer {
    /* 0x00 */ s32 id;
    /* 0x04 */ omObjData *obj;
    /* 0x08 */ s32 motionStep;
    /* 0x0C */ s32 motionSet;
    /* 0x10 */ s32 fuel;
    /* 0x14 */ f32 strokeFuel;
    /* 0x18 */ s32 pushNext;
    /* 0x1C */ s32 unused1C;
    /* 0x20 */ s32 isCom;
    /* 0x24 */ s32 difficulty;
    /* 0x28 */ s32 stroked;
    /* 0x2C */ f32 strokeFrame;
    /* 0x30 */ s32 comInterval;
    /* 0x34 */ s32 comWait;
} PumpPumpAwayPlayer; // sizeof 0x38

typedef struct PumpPumpAwayPump {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 toggle;
    /* 0x0C */ s32 player;
} PumpPumpAwayPump; // sizeof 0x10

typedef struct PumpPumpAwayRocket {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 flyStep;
    /* 0x08 */ s32 landStep;
    /* 0x0C */ s32 engineStep;
    /* 0x10 */ s32 engineLevel;
    /* 0x14 */ s32 fuel;
    /* 0x18 */ f32 height;
    /* 0x1C */ f32 puffHeight;
    /* 0x20 */ f32 speed;
    /* 0x24 */ s32 landed;
    /* 0x28 */ omObjData *obj;
    /* 0x2C */ f32 wobbleAngle;
    /* 0x30 */ f32 centerStep;
} PumpPumpAwayRocket; // sizeof 0x34

typedef struct PumpPumpAwaySmoke {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 alpha;
} PumpPumpAwaySmoke; // sizeof 0x8

typedef struct PumpPumpAwayFlyer {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 stopped;
    /* 0x08 */ s32 dir;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 bobAngle;
} PumpPumpAwayFlyer; // sizeof 0x14

typedef struct PumpPumpAwayDecor {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 stopped;
    /* 0x08 */ f32 angle;
} PumpPumpAwayDecor; // sizeof 0xC

typedef struct PumpPumpAwayHeightDisp {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 file;
    /* 0x08 */ s32 model;
    /* 0x0C */ PumpPumpAwayTexture *texture;
    /* 0x10 */ s32 digitPos[8];
    /* 0x30 */ s32 alpha;
} PumpPumpAwayHeightDisp; // sizeof 0x34

typedef struct PumpFade {
    s32 state;
    s32 sprite;
    s32 model;
    PumpPumpAwayTexture *tex;
    s32 alpha;
    s32 wait;
} PumpFade;

typedef struct PumpPumpAwayPlayerView {
    s32 id;
    omObjData *obj;
    char pad08[0x18];
    s32 isCom;
    char pad24[0x14];
} PumpPumpAwayPlayerView;

typedef struct PumpPumpAwayRocketHead {
    s32 id;
    s32 unk4;
    s32 landStep;
} PumpPumpAwayRocketHead;

typedef struct PumpSkyScroll {
    /* 0x00 */ u16 width;
    /* 0x02 */ u16 height;
} PumpSkyScroll; // size of the sky texture

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

typedef struct PumpPumpAwayRecordDisp {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s16 digitSprite;
    /* 0x06 */ s16 iconSprite;
    /* 0x08 */ s16 group;
    /* 0x0A */ s16 icon;
    /* 0x0C */ s32 digit[3];
    /* 0x18 */ s32 shownSize;
    /* 0x1C */ u16 record;
    /* 0x1E */ char unk1E[2];
    /* 0x20 */ s32 size;
    /* 0x24 */ s32 shrink;
} PumpPumpAwayRecordDisp; // sizeof 0x28

typedef struct PumpPumpAwayRecordLine {
    /* 0x00 */ s32 state;
    /* 0x04 */ u16 height;
    /* 0x08 */ s32 hidden;
} PumpPumpAwayRecordLine;

#endif
