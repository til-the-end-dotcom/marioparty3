#ifndef STORYRESULT_H
#define STORYRESULT_H

#include "ultra64.h"
#include "game/object.h"

// Story Mode results (overlay storyresult).
//
// Shown after each Story Mode stage. It checks that the player's character won, gives the stage
// a grade from 1 to 4 and shows the grade chart. The twelve stage grades and the grade of the last
// battle add up to an overall grade, and the chart can be saved as the character's record.

typedef struct StoryResultPos {
    s16 x;
    s16 y;
} StoryResultPos;

typedef struct StoryResultEnt {
    /* 0x00 */ StoryResultPos pos;
    /* 0x04 */ s16 spr;
    /* 0x06 */ s16 maxAlpha;
    /* 0x08 */ s16 state;
    /* 0x0A */ s16 unkA;
} StoryResultEnt; /* size = 0xC */

typedef struct StoryResultArg {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 player;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
} StoryResultArg;

typedef struct StoryResultWork {
    /* 0x000 */ StoryResultArg *arg;
    /* 0x004 */ StoryResultEnt ent[0x18];
    /* 0x124 */ s16 player;
    /* 0x126 */ s16 win[6];
    /* 0x132 */ s16 winFlag[6];
    /* 0x13E */ s16 grp;
    /* 0x140 */ s16 spr[4];
    /* 0x148 */ s16 grp2;
    /* 0x14A */ s16 spr2;
    /* 0x14C */ s16 fade2;
} StoryResultWork;

typedef struct StoryResultSprDef {
    s32 id;
    StoryResultPos pos;
} StoryResultSprDef;

typedef struct StoryResultWinDef {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} StoryResultWinDef;

typedef struct StoryResultPrcData {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ s16 state;
} StoryResultPrcData;

typedef struct StoryMdlDef {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 attr;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 motAttr;
    /* 0x0C */ u32 mode;
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec rot;
} StoryMdlDef; /* size = 0x28 */

typedef struct StoryMdl {
    /* 0x00 */ s16 mdl;
    /* 0x02 */ s16 mot;
} StoryMdl;

typedef struct StoryCamDef {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 fov;
} StoryCamDef;

typedef struct StoryResultCamKey {
    /* 0x00 */ Vec rot;
    /* 0x0C */ Vec center;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 fov;
    /* 0x20 */ f32 t;
} StoryResultCamKey; // sizeof 0x24

typedef struct StoryMgSetup {
    /* 0x00 */ u8 order[4];
    /* 0x04 */ s8 slot[4];
    /* 0x08 */ u8 team[4];
    /* 0x0C */ u8 flag[4];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 humans;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
} StoryMgSetup;

#endif
