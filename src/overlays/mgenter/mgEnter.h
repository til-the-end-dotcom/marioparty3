#ifndef MGENTER_H
#define MGENTER_H

#include "ultra64.h"
#include "game/object.h"

// Mini-game entry screen (overlay mgenter).
//
// Shown before a mini-game starts: its picture and description, with A to play and B to go
// back. Some mini-games have more than one picture, chosen with left and right. Two have their
// own screen: Dizzy Dinghies (index 70) has a choice of three, shown as three models going round,
// and Mario's Puzzle Party (index 30) asks for the target score, from 100 to 1000.
//
// The second controller can move the camera (a developer aid).

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 unk04; // gid?
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA; // x center
    /* 0x0C */ s16 unkC; // y center
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ char unk22[2];
} D_800CD1DC_main_Struct; // Size 0x24

#endif
