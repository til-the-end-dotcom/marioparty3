#ifndef FOWLPLAY_H
#define FOWLPLAY_H

#include "ultra64.h"
#include "overlays/minigame.h"
#include "game/object.h"

// Fowl Play (overlay fowl_play).
//
// Two players in a round arena with walls, each with their own half of the screen. They chase a
// running chicken and press B to grab it when it is right in front of them. The first to catch
// it wins and gets 10 coins (bonusCoin). After 30 seconds without a catch it is a draw.
//
// fowlPlay_Step: 0 and 1 start, 2 chase, 3 time up or caught, 6 finish message, 7 result,
// 8 fade out, 9 leave.
// Chicken state: 0 and 2 change between waiting, walking and running, 3 caught, 4 tossed away.
//
// The "Billboard" functions are a small system for flat sprites in the 3D view. The same code
// is also in the popgun_pickoff and crowd_cover overlays.

typedef struct FowlPlayComView {
    /* 0x00 */ char pad00[0x23];
    /* 0x23 */ u8 level;
    /* 0x24 */ u8 result;
    /* 0x25 */ char pad25[7];
    /* 0x2C */ s16 comState;
    /* 0x2E */ s16 wobbleWait;
    /* 0x30 */ s16 wobble;
    /* 0x32 */ s16 corner;
    /* 0x34 */ s16 grabDelay;
    /* 0x36 */ s16 comTime;
} FowlPlayComView;

typedef struct FowlPlayImage {
    /* 0x00 */ void *data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s32 unk08;
} FowlPlayImage;

typedef struct FowlPlaySprite {
    /* 0x00 */ FowlPlayImage *image;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 bits;
    /* 0x1A */ u16 type;
} FowlPlaySprite;

typedef struct FowlPlayFootprint {
    /* 0x00 */ s8 id;
    /* 0x01 */ u8 timer;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ f32 z;
    /* 0x10 */ f32 rot;
} FowlPlayFootprint; // sizeof 0x14

typedef struct FowlPlayChicken {
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 pushed;
    /* 0x02 */ u8 turnWait;
    /* 0x03 */ u8 modeTime;
    /* 0x04 */ s16 footprintWait;
    /* 0x06 */ s16 featherWait;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 radius;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 target;
    /* 0x18 */ Vec prev;
    /* 0x24 */ f32 vx;
    /* 0x28 */ f32 vy;
    /* 0x2C */ f32 vz;
    /* 0x30 */ omObjData *holder;
    /* 0x34 */ u8 feather[4];
    /* 0x38 */ FowlPlayFootprint trail[32];
} FowlPlayChicken; // sizeof 0x2B8

typedef struct FowlPlayBillboard {
    /* 0x00 */ void *dl;
    /* 0x04 */ Vtx *vtx;
    /* 0x08 */ void *sprite;
    /* 0x0C */ char unk_0C[8];
    /* 0x14 */ s32 func;
    /* 0x18 */ u8 vtxRows;
    /* 0x19 */ char stripLines;
    /* 0x1A */ u8 mode;
    /* 0x1B */ u8 maskS;
    /* 0x1C */ u8 maskT;
    /* 0x1D */ u8 r;
    /* 0x1E */ u8 g;
    /* 0x1F */ u8 b;
    /* 0x20 */ s16 alpha;
    /* 0x22 */ u16 gfxCount;
    /* 0x24 */ s16 frame;
    /* 0x26 */ char unk_26[2];
    /* 0x28 */ s32 attr;
    /* 0x2C */ s32 time;
    /* 0x30 */ f32 speed;
    /* 0x34 */ f32 centerX;
    /* 0x38 */ f32 centerY;
    /* 0x3C */ f32 centerZ;
    /* 0x40 */ Vec pos;
    /* 0x4C */ Vec scale;
    /* 0x58 */ Vec rot;
    /* 0x64 */ char unk_64[4];
} FowlPlayBillboard; // sizeof 0x68

#endif
