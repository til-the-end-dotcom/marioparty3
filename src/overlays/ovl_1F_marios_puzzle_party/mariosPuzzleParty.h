#ifndef MARIOSPUZZLEPARTY_H
#define MARIOSPUZZLEPARTY_H

#include "ultra64.h"
#include "game/object.h"

// Mario's Puzzle Party (overlay marios_puzzle_party).
//
// A falling block puzzle. Each player has a well four columns wide. A piece is two blocks, one
// above the other; A swaps them. Touching blocks of the same colour break, which can start a
// chain. A chain of two or more sends blocks onto the other wells. After every 10 coloured
// blocks broken the next piece is a Thwomp, two columns wide, which flattens the blocks under it.
// A player is out when the pile reaches the top. In the four player game the first to reach the
// target score (100), or the last one left, wins and gets 10 coins (bonusCoin). With
// mariosPuzzleParty_Mode 2 one player plays for 90 seconds for a record score; with mode 1 the
// target comes from the story.
//
// Well cells are counted in half blocks from the bottom. Cell state: -1 wall, 0 empty,
// 1 lower half of a block, 2 upper half, 3 flattened block. Colour 6 is a hard block, broken
// by breaking blocks next to it. Piece state 7 is the Thwomp.

typedef struct MariosPuzzlePartyBreakCell {
    /* 0x00 */ s32 column;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 state;
} MariosPuzzlePartyBreakCell;

typedef struct MariosPuzzlePartyCell {
    /* 0x00 */ s32 sprite;
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0c */ s32 color;
    /* 0x10 */ s32 state;
} MariosPuzzlePartyCell; // sizeof 0x14

typedef struct MariosPuzzlePartyBreakEffect {
    /* 0x00 */ s32 sprite;
    /* 0x04 */ s32 used;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 velX;
    /* 0x14 */ f32 scale;
    /* 0x18 */ f32 velY;
} MariosPuzzlePartyBreakEffect; // sizeof 0x1C

typedef struct MariosPuzzlePartyPiece {
    /* 0x00 */ s32 sprite;
    /* 0x04 */ s32 board;
    /* 0x08 */ s32 spriteA;
    /* 0x0C */ s32 spriteB;
    /* 0x10 */ s32 columnX;
    /* 0x14 */ s32 column;
    /* 0x18 */ s32 height;
    /* 0x1C */ s32 colorA;
    /* 0x20 */ s32 colorB;
    /* 0x24 */ s32 moveDir;
    /* 0x28 */ s32 fastDrop;
    /* 0x2C */ f32 x;
    /* 0x30 */ f32 y;
} MariosPuzzlePartyPiece; // sizeof 0x34

typedef struct MariosPuzzlePartyCellView {
    s32 sprite;
    s32 x;
    s32 y;
    s32 color;
    s32 state;
} MariosPuzzlePartyCellView;

typedef struct MariosPuzzlePartyFallArgs {
    s32 board;
    s32 sprite;
    s32 x;
    s32 y;
    s32 color;
    s32 state;
    s32 playSound;
} MariosPuzzlePartyFallArgs;

// The same memory as MariosPuzzlePartyFallArgs, as used by the Thwomp squash.
typedef struct MariosPuzzlePartySquashArgs {
    s32 board;
    s32 column;
    s32 thwompGroup;
    s32 x;
    s32 piece;
    s32 state;
    s32 unk18;
} MariosPuzzlePartySquashArgs;

typedef struct MariosPuzzlePartyComInput {
    /* 0x00 */ u16 btn;
    /* 0x02 */ char unk02[0x42];
} MariosPuzzlePartyComInput; // sizeof 0x44

typedef struct MariosPuzzlePartySparkInit {
    /* 0x00 */ s32 spread;
    /* 0x04 */ s32 dir;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 y;
    /* 0x10 */ f32 velX;
    /* 0x14 */ f32 velY;
} MariosPuzzlePartySparkInit;

typedef struct MariosPuzzlePartySparkNew {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s32 spread;
    /* 0x08 */ s32 dir;
    /* 0x0C */ f32 x;
    /* 0x10 */ f32 y;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ f32 velX;
    /* 0x1C */ f32 velY;
    /* 0x20 */ char unk20[4];
} MariosPuzzlePartySparkNew;

typedef struct MariosPuzzlePartyBatchSprite {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 scaleX;
    /* 0x0C */ f32 scaleY;
    /* 0x10 */ s16 active;
    /* 0x12 */ char unk12[2];
} MariosPuzzlePartyBatchSprite; // sizeof 0x14

typedef struct MariosPuzzlePartyBatch {
    /* 0x00 */ MariosPuzzlePartyBatchSprite *entries;
    /* 0x04 */ s16 sprite;
    /* 0x06 */ s16 group;
    /* 0x08 */ s16 count;
    /* 0x0A */ char unk0A[2];
} MariosPuzzlePartyBatch; // sizeof 0xC

#endif
