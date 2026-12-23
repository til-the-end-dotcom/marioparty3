#ifndef PARASOLPLUMMET_H
#define PARASOLPLUMMET_H

#include "ultra64.h"
#include "game/object.h"

// Parasol Plummet (overlay parasol_plummet).
//
// All four players fall through the sky holding parasols. The stick moves left and right. A opens
// or closes the parasol: with it open a player drifts up the screen, with it closed the player
// drops down the screen. Hammer Bros at the sides (the code calls them throwers) toss out coins,
// coin bags (5 coins) and hazards. A hazard spins the player helplessly for a moment, followed by a
// short blinking time. Players can also bump each other. Coins go straight to each player's game
// coins.
//
// The game lasts 30 seconds, then the players land on the vehicle. Nobody wins or loses: each
// player keeps the coins they caught.
//
// parasolPlummet_State: 0 intro (players jump from the vehicle), 1 "start" message, 2 play,
// 3 finish (players land on the vehicle), 4 result, 5 fade out.
//
// Player flags: 0x1 can be controlled, 0x2 hurt, 0x4 parasol closed, 0x10 jumping off the
// vehicle, 0x20 riding the vehicle, 0x40 landed, 0x80 bumped, 0x100 blinking, 0x200 stunned
// after touching the top of the screen.
//
// Computer players have their own functions for the stick (parasolPlummet_ComStickGet) and for
// the A button (parasolPlummet_ComButtonGet).

typedef struct {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ s32 flags;
    /* 0x18 */ char unk18[0x24];
    /* 0x3C */ s32 blinkTimer;
    /* 0x40 */ char unk40[4];
    /* 0x44 */ s32 stunTimer;
} ParasolStunWork;

typedef struct UnkSlotSynch20 {
    /* 0x00 */ char unk_00[0x12];
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ char unk_14[0xC];
} UnkSlotSynch20; // sizeof 0x20

typedef struct UnkSlotSynch10 {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ char unk_0E[2];
} UnkSlotSynch10; // sizeof 0x10

typedef struct ParasolVehicleWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s32 flags;
} ParasolVehicleWork; // size 0x14

typedef struct ParasolPlummetSpeed {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ f32 speed;
    /* 0x10 */ char unk10[0x38];
    /* 0x48 */ f32 target;
} ParasolPlummetSpeed;

typedef struct ParasolPlummetFlags {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ u32 flags;
} ParasolPlummetFlags;

typedef struct ParasolPlummetState {
    /* 0x00 */ char unk00[0x14];
    /* 0x14 */ u32 flags;
    /* 0x18 */ char unk18[0x2C];
    /* 0x44 */ s32 timer;
} ParasolPlummetState;

typedef struct ParasolBlink {
    char pad[0x14];
    u32 flags;
    char pad18[0x24];
    s32 timer;
} ParasolBlink;

typedef struct ParasolBlinkS {
    char pad[0x14];
    s32 flags;
    char pad18[0x24];
    s32 timer;
} ParasolBlinkS;

typedef struct ParasolWork5C {
    char pad0[0x10];
    s8 openF;
    char pad11[3];
    s32 flags;
    char pad18[0xE];
    s16 player;
    char pad28[0x18];
    s32 hurtTimer;
    char pad44[4];
    s32 tilt;
} ParasolWork5C;

typedef struct ParasolSpin5C {
    char pad0[0xC];
    f32 spin;
    char pad10[4];
    s32 flags;
    char pad18[0x28];
    s32 timer;
} ParasolSpin5C;

typedef struct ParasolInput5C {
    char pad0[0x14];
    s32 flags;
    char pad18[0xC];
    s32 player;
} ParasolInput5C;

typedef struct ParasolChute28 {
    char pad0[0x10];
    u8 openF;
    char pad11[3];
    s32 flags;
    char pad18[0xE];
    s16 playerNo;
} ParasolChute28;

typedef struct ParasolThrowerWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char pad08[0x10];
    /* 0x18 */ s32 index;
    /* 0x1C */ f32 rotY;
    /* 0x20 */ u16 flags;
    /* 0x22 */ s16 timer;
} ParasolThrowerWork;

typedef struct ParasolBgWork {
    /* 0x00 */ f32 x[2];
    /* 0x08 */ s16 file;
    /* 0x0A */ s16 sprite[2];
    /* 0x0E */ char pad0E[6];
} ParasolBgWork; // size 0x14

typedef struct ParasolPlayerWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s8 openF;
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 timer;
    /* 0x1C */ char pad1C[8];
    /* 0x24 */ s32 player;
    /* 0x28 */ f32 speedY;
    /* 0x2C */ f32 jumpSpeed;
    /* 0x30 */ f32 finishFallSpeed;
    /* 0x34 */ f32 push;
    /* 0x38 */ s32 cpuWait;
    /* 0x3C */ s32 blinkTimer;
    /* 0x40 */ s32 hurtTimer;
    /* 0x44 */ s32 stunTimer;
    /* 0x48 */ f32 tilt;
    /* 0x4C */ s32 rank;
} ParasolPlayerWork;

typedef struct ParasolCloudWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 vy;
    /* 0x0C */ f32 baseScale;
    /* 0x10 */ f32 scaleAmp;
    /* 0x14 */ f32 angle;
    /* 0x18 */ s32 slot;
} ParasolCloudWork;

typedef struct ParasolItemWork {
    /* 0x00 */ f32 spin;
    /* 0x04 */ s32 slot;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 vx;
    /* 0x14 */ f32 vy;
    /* 0x18 */ f32 rot;
    /* 0x1C */ u16 flags;
    /* 0x20 */ f32 scale;
    /* 0x24 */ u8 kind;
} ParasolItemWork;

typedef struct ParasolSideWork {
    /* 0x00 */ f32 x[6];
    /* 0x18 */ f32 y[6];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 sprite[6];
} ParasolSideWork; // size 0x40

typedef struct SprModelEntry {
    /* 0x00 */ u16 modelNo;
    /* 0x02 */ char unk02[0x22];
} SprModelEntry; // sizeof 0x24

typedef struct ParasolIntTbl8 {
    s32 v[8];
} ParasolIntTbl8;

#endif
