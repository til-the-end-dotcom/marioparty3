#ifndef BOWSERTOSS_H
#define BOWSERTOSS_H

#include "ultra64.h"
#include "game/object.h"

// Bowser Toss (overlay bowser_toss).
//
// Two players, each in their own half of the screen (the two lowest group numbers). For 10
// seconds each player spins Bowser: A starts the spin, pressing A again and again speeds it up,
// and the control stick sets the aim. When the time is up both let go. Whoever throws farther
// wins and gets 10 coins (bonusCoin). If both distances are 0 nobody wins; other ties are
// decided at random. The best distance is kept as a record.
//
// Thrower state: 0 wait, 1 ready to spin, 2 spinning, 3 winding up to let go, 4 slowing down,
// 5 thrown, 6 winner's cheer, 7 short hop, 8 big jump, 9 turning back, 10 done.
// Bowser state: 0 held, 1 being let go, 2 flying, 3 and 4 dropped, 6 to 8 landing, 9 done.

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} RGBA;

typedef struct BowserTossMeter {
    /* 0x00 */ s16 group;
    /* 0x02 */ s16 time;
    /* 0x04 */ s16 state;
    /* 0x06 */ char unk_06[2];
    /* 0x08 */ s32 target;
    /* 0x0C */ s32 shown;
} BowserTossMeter; // sizeof 0x10

typedef struct BowserTossEntry {
    /* 0x00 */ s16 index;
    /* 0x02 */ char unk02[0xA];
    /* 0x0C */ s16 state;
    /* 0x0E */ char unk0E[0xA];
    /* 0x18 */ s16 player;
    /* 0x1A */ char unk1A[0x42];
} BowserTossEntry;

typedef struct BowserTossThrower {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 lost;
    /* 0x04 */ f32 score;
    /* 0x08 */ s32 time; // frames in the current wait
    /* 0x0C */ s16 state;
    /* 0x0E */ s16 pressCount;
    /* 0x10 */ s16 spinSound;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ s32 voice;
    /* 0x18 */ s16 player;
    /* 0x1A */ s16 pad;
    /* 0x1C */ s16 chr;
    /* 0x1E */ s16 isCpu;
    /* 0x20 */ s16 level;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ f32 aimMin;
    /* 0x28 */ f32 aimMax;
    /* 0x2C */ f32 aimRange;
    /* 0x30 */ s16 blendTime;
    /* 0x32 */ s16 motionReset;
    /* 0x34 */ f32 jumpSpeedY;
    /* 0x38 */ f32 jumpSpeedX;
    /* 0x3C */ s16 holding;
    /* 0x3E */ char unk3E[2];
    /* 0x40 */ s32 unused40;
    /* 0x44 */ f32 spinSpeed;
    /* 0x48 */ f32 aimFrame;
    /* 0x4C */ s16 spinning;
    /* 0x4E */ char unk4E[2];
    /* 0x50 */ s32 unused50;
    /* 0x54 */ f32 comStickTilt;
    /* 0x58 */ f32 comSpinRatio;
} BowserTossThrower;

typedef struct BowserTossBuffers {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
} BowserTossBuffers;

typedef struct BowserTossAnimBuf {
    /* 0x00 */ s16 frames;
    /* 0x02 */ s16 step;
    /* 0x04 */ void *keys;
    /* 0x08 */ void *frameData;
} BowserTossAnimBuf;

typedef struct BowserTossBowser {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s16 model;
    /* 0x06 */ s16 flyModel;
    /* 0x08 */ s16 shadow;
    /* 0x0A */ s16 state;
    /* 0x0C */ s16 time;
    /* 0x0E */ s16 unused0E;
    /* 0x10 */ f32 bobAngle;
    /* 0x14 */ f32 bobSpeed;
    /* 0x18 */ f32 bobHeight;
    /* 0x1C */ f32 bobBaseY;
    /* 0x20 */ s16 flySound;
    /* 0x22 */ s16 flyPitch;
    /* 0x24 */ s16 fallTime;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ f32 power;
    /* 0x2C */ f32 aim;
    /* 0x30 */ Vec pos;
    /* 0x3C */ Vec rot;
    /* 0x48 */ Vec vel;
    /* 0x54 */ char unk54[8];
    /* 0x5C */ BowserTossAnimBuf *anim;
    /* 0x60 */ f32 (*frames)[16];
} BowserTossBowser; // sizeof 0x64

typedef struct BowserTossCamKey {
    /* 0x00 */ Vec center;
    /* 0x0C */ Vec rot;
    /* 0x18 */ f32 zoom;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
} BowserTossCamKey; // sizeof 0x24

typedef struct BowserTossCamTrack {
    /* 0x00 */ BowserTossCamKey keys[2];
    /* 0x48 */ s32 time;
    /* 0x4C */ s32 duration;
    /* 0x50 */ s32 moving;
} BowserTossCamTrack; // sizeof 0x54

typedef struct BowserTossInit {
    /* 0x00 */ s32 obj;
    /* 0x04 */ char pad04[0xC];
    /* 0x10 */ s32 bobAngle;
    /* 0x14 */ f32 bobSpeed;
    /* 0x18 */ s32 bobHeight;
    /* 0x1C */ s32 bobBaseY;
    /* 0x20 */ s16 flySound;
    /* 0x22 */ s16 flyPitch;
    /* 0x24 */ s16 fallTime;
    /* 0x26 */ char pad26[0x36];
    /* 0x5C */ s32 anim;
    /* 0x60 */ char pad60[4];
} BowserTossInit;

typedef struct BowserTossDust {
    /* 0x00 */ u16 active;
    /* 0x02 */ s16 model;
    /* 0x04 */ f32 frame;
    /* 0x08 */ f32 speed;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec vel;
    /* 0x24 */ Vec scale;
} BowserTossDust;

typedef struct BowserTossSprites {
    /* 0x00 */ s16 signSprite[1]; // the sky sprites are indexed from here
    /* 0x02 */ s16 sky[3];
    /* 0x08 */ s16 borderSprite;
    /* 0x0A */ s16 dustSprite;
    /* 0x0C */ s16 digitSprite;
    /* 0x0E */ s16 missSprite;
    /* 0x10 */ s16 unitSprite;
    /* 0x12 */ s16 recordDigitSprite;
    /* 0x14 */ s16 recordUnitSprite;
} BowserTossSprites;

typedef struct BowserTossSkyTile {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 frame;
} BowserTossSkyTile;

#endif
