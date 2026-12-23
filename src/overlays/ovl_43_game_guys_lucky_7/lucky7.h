#ifndef LUCKY7_H
#define LUCKY7_H

#include "ultra64.h"
#include "game/object.h"

// Game Guy's Lucky 7 (overlay game_guys_lucky_7).
//
// One player against Game Guy. The player's coins are the stake. Each roll of the die (1 to 6)
// moves the roller up that many of the seven steps; going past seven is a bust. Both roll once,
// then Game Guy decides whether to roll again and the player is asked the same. A player who has
// not bust wins with at least as many steps as Game Guy, or if Game Guy busts.
// bonusCoin is set to 2 for a win, 10 for a win on exactly seven and 0 for a loss. Turning that
// into coins is done outside this overlay. The die is hit with A, or by itself after 10 seconds.
// The game ends when the player busts or stops rolling.
//
// 3010E0.c is the game. 306F70.c draws the spotlights of the opening and the last lights for a
// win on seven, into two images that darken the screen.

typedef struct FallParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 scale;
    /* 0x08 */ f32 life;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec rot;
} FallParticle; // sizeof 0x30

typedef struct FallParticleOwner {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 init;
    /* 0x04 */ u16 flags;
    /* 0x06 */ char unk06[0x52];
    /* 0x58 */ FallParticle *list;
} FallParticleOwner;

typedef struct Lucky7Game {
    /* 0x00 */ u16 player;
    /* 0x02 */ u16 pad;
    /* 0x04 */ u16 chr;
    /* 0x06 */ u16 com;
    /* 0x08 */ u16 level;
    /* 0x0A */ u16 startCoins;
    /* 0x0C */ u16 coins;
} Lucky7Game;

typedef struct Lucky7SpriteDef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 x;
    /* 0x8 */ s32 y;
} Lucky7SpriteDef;

typedef struct Lucky7SpriteTable {
    Lucky7SpriteDef entries[5];
} Lucky7SpriteTable;

typedef struct Lucky7BannerDef {
    /* 0x0 */ s32 file;
    /* 0x4 */ s32 attr;
    /* 0x8 */ s32 x;
    /* 0xC */ s32 y;
} Lucky7BannerDef;

typedef struct Lucky7BannerTable {
    Lucky7BannerDef entries[3];
} Lucky7BannerTable;

typedef struct Lucky7Win4 {
    s16 v[4];
} Lucky7Win4;

typedef struct Lucky7Files {
    s32 v[6];
} Lucky7Files;

typedef struct Lucky7WindowPos {
    s16 x;
    s16 y;
    s16 w;
} Lucky7WindowPos;

typedef struct Lucky7Spotlight {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 color;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 radius;
    /* 0x0A */ s16 xRate;
    /* 0x0C */ s16 yRate;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 speed;
} Lucky7Spotlight;

typedef struct Lucky7SpriteUnused {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 unk_02;
} Lucky7SpriteUnused;

typedef struct Lucky7SpotlightHistory {
    /* 0x00 */ s16 active[4];
    /* 0x08 */ s16 x[4];
    /* 0x10 */ s16 y[4];
    /* 0x18 */ s16 radius[4];
} Lucky7SpotlightHistory;

typedef struct Lucky7ShadeUnused {
    /* 0x00 */ u8 *values[3];
    /* 0x0C */ s16 sprite;
    /* 0x0E */ s16 unk_0E;
} Lucky7ShadeUnused;

typedef struct Lucky7ShadeImage {
    /* 0x00 */ char unk_00[0x84];
    /* 0x84 */ u8 ***frames;
} Lucky7ShadeImage;

typedef struct Lucky7Shade {
    /* 0x00 */ Lucky7ShadeImage *win;
    /* 0x04 */ u8 *pixels[3];
    /* 0x10 */ s16 sprite;
    /* 0x12 */ s16 alpha;
} Lucky7Shade; // sizeof 0x14

typedef struct Lucky7SpotlightSpeeds {
    /* 0x00 */ s16 v[3][2];
} Lucky7SpotlightSpeeds;

#endif
