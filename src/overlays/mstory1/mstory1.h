#ifndef MSTORY1_H
#define MSTORY1_H

#include "ultra64.h"
#include "game/object.h"

// Story Mode scenes with a rival character (overlay mstory1).
//
// One of three scenes, chosen by the story's progress: the Donkey Kong, Wario or Waluigi one
// (Yoshi stands in when the player is that character). Each has the player's character, the
// rival, Tumble, Bowser, Baby Bowser and the Millennium Star. Every actor has its own process
// that runs one step function at a time, and the steps hand over to each other.

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC

typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;

typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;

#endif
