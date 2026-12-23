#ifndef SLAPDOWN_H
#define SLAPDOWN_H

#include "ultra64.h"
#include "game/object.h"

// Slapdown (overlay slapdown).
//
// Four players stand in the corners. A screen picks one of five pictures; nine spinning cards
// then stop one at a time and show a picture. A player presses A to slap. Pressing while a card
// with the picked picture is shown counts, and the earlier the press the better the place (the
// timer counts down, so a larger pressTime is earlier).
// Pressing at the wrong time throws the player off. The game goes on to another card until the
// picked picture has been shown or three players have pressed wrongly. If nobody was right and
// exactly one player never pressed, that player takes first place; in any other case without a
// right press all four get fourth place. The place is kept in bonusCoin, 0 for first.
//
// slapdown_State: 0 intro, 1 the screen picks the picture, 2 "start" message, 3 cards spinning,
// 4 one card slowing down, 5 card shown, 6 "finish" message, 7 and 8 places shown, 9 leave.
// The card and screen objects set slapdown_Signal to move the state on.

typedef struct SlapdownPlayer {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 motion;
    /* 0x06 */ s16 press;
    /* 0x08 */ s16 slapOrder;
    /* 0x0A */ s16 pressTime;
    /* 0x0C */ s16 turnStep;
    /* 0x0E */ s16 slapStep;
    /* 0x10 */ char pad10[0x6];
    /* 0x16 */ s16 place;
    /* 0x18 */ f32 slapperAngle;
    /* 0x1C */ char pad1C[0x68];
} SlapdownPlayer; // sizeof 0x84

typedef struct SlapdownCard {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 picture;
    /* 0x08 */ s16 stopStep;
    /* 0x0A */ char pad0A[0x7A];
} SlapdownCard; // sizeof 0x84

typedef struct SlapdownPlaceBoard {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 placeSprite0;
    /* 0x08 */ s16 placeSprite1;
    /* 0x0A */ s16 placeSprite2;
    /* 0x0C */ s16 placeSprite3;
    /* 0x0E */ char pad0E[0xA];
    /* 0x18 */ f32 scale;
    /* 0x1C */ char pad1C[0x24];
    /* 0x40 */ s16 file;
    /* 0x42 */ s16 boardSprite;
    /* 0x44 */ char pad44[0x40];
} SlapdownPlaceBoard; // sizeof 0x84

typedef struct SlapdownStep {
    f32 x;
    f32 z;
} SlapdownStep;

typedef struct SlapdownEntry {
    /* 0x00 */ omObjData *obj;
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
} SlapdownEntry; // sizeof 0x84

typedef struct MgCamDef {
    /* 0x00 */ f32 scissor[4];
    /* 0x10 */ f32 viewport[6];
    /* 0x28 */ f32 fov;
} MgCamDef; // sizeof 0x2C

#endif
