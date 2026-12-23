#ifndef _GAME_SPRITE_H
#define _GAME_SPRITE_H

#include "ultra64.h"

#define HUSPR_GRP_MAX 256

#define HUSPR_NONE -1

typedef struct {
    /* 0x00 */ void *pixels;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ u16 centerX;
    /* 0x0A */ u16 centerY;
} HuSprite_Unk84_Unk00_Struct; // Size 0xC

// One frame of a cel animation (built by the cel-anm loader).
typedef struct HuSprCelFrame {
    /* 0x00 */ u16 imageNo;
    /* 0x02 */ u16 time;
    /* 0x04 */ u8 ofsX;
    /* 0x05 */ u8 ofsY;
    /* 0x06 */ u8 flip;
    /* 0x07 */ u8 unk07;
} HuSprCelFrame; // Size 0x8

// A cel within a cel animation: a count plus its frame table.
typedef struct HuSprCelAnm {
    /* 0x00 */ u16 frameNum;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ HuSprCelFrame *frames;
} HuSprCelAnm; // Size 0x8

typedef struct {
    /* 0x00 */ HuSprite_Unk84_Unk00_Struct *images;
    /* 0x04 */ HuSprCelAnm **anims;
    /* 0x08 */ void *firstPixels;
    /* 0x0C */ void *palette; // pal data?
    /* 0x10 */ u16 imageNum;
    /* 0x12 */ u16 animNum;
    /* 0x14 */ s16 width;
    /* 0x16 */ s16 height;
    /* 0x18 */ u16 pixelBits;
    /* 0x1A */ u16 palColorNum;
} HuSprite_Unk84_Struct; // Size 0x1C

// Cel-animation playback state. Embedded in HuSprite at offset 0x68 (unk_68);
// the animation functions receive a pointer to this region.
typedef struct HuSprAnm {
    /* 0x00 */ HuSprite_Unk84_Struct *res; // texture descriptor
    /* 0x04 */ u8 flags;                     // flags
    /* 0x06 */ s16 mode;                    // playback mode
    /* 0x08 */ s16 animNo;                    // cel index
    /* 0x0A */ s16 frame;                    // frame counter
    /* 0x0C */ f32 time;                    // time accumulator
    /* 0x10 */ f32 speed;                    // frame step
    /* 0x14 */ s16 imageNo;                    // current cel output
    /* 0x16 */ u8 flip;
    /* 0x17 */ u8 ofsX;
    /* 0x18 */ u8 ofsY;
} HuSprAnm; // Size 0x1C

// Loaded palette animation: tracks of timed color changes, and the starting palette (built by
// HuSprPalAnmRead, stored in the HuSprPalAnmTbl table).
typedef struct HuSprAnmEntry {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ struct HuSprAnmEntry **unk04;
} HuSprAnmEntry; // Size 0x8

typedef struct HuSprAnmDesc {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 trackNum;             // track count
    /* 0x04 */ HuSprAnmEntry **tracks; // tracks
    /* 0x08 */ u16 palNum;
    /* 0x0C */ void *pal;
} HuSprAnmDesc; // Size 0x10

typedef struct HuSprite {
    /* 0x00 */ s16 memberNo;
    /* 0x02 */ s16 memberNum;
    /* 0x04 */ f32 x;
    /* 0x08 */ f32 y;
    /* 0x0C */ s16 animNo;
    /* 0x0E */ s16 animMode;
    /* 0x10 */ f32 animSpeed;
    /* 0x14 */ u16 prio;
    /* 0x18 */ f32 scaleX;
    /* 0x1C */ f32 scaleY;
    /* 0x20 */ f32 rot;
    /* 0x24 */ s32 drawAttr;
    /* 0x28 */ u8 color[4];
    /* 0x2C */ u16 alpha;
    /* 0x2E */ s16 parent;
    /* 0x30 */ union {
        f32 f;
        s32 i;
    } texScaleX;
    /* 0x34 */ union {
        f32 f;
        s32 i;
    } texScaleY;
    /* 0x38 */ u16 maskS;
    /* 0x3A */ u16 maskT;
    /* 0x3C */ s16 rectX0;
    /* 0x3E */ s16 rectY0;
    /* 0x40 */ s16 rectX1;
    /* 0x42 */ s16 rectY1;
    /* 0x44 */ s32 depth;
    /* 0x48 */ f32 posX;
    /* 0x4C */ f32 posY;
    /* 0x50 */ f32 baseScaleX;
    /* 0x54 */ f32 baseScaleY;
    /* 0x58 */ f32 baseRot;
    /* 0x5C */ s32 attr;
    /* 0x60 */ f32 depthScaleX;
    /* 0x64 */ f32 depthScaleY;
    /* 0x68 */ HuSprAnm anm;
    /* 0x84 */ HuSprite_Unk84_Struct *res;
    /* 0x88 */ s8 animFlags;
    /* 0x8A */ s16 animFrame;
    /* 0x8C */ f32 animTime;
    /* 0x90 */ s16 imageNo;
    /* 0x92 */ s8 frameFlip;
    /* 0x93 */ u8 frameOfsX;
    /* 0x94 */ u8 frameOfsY;
    /* 0x95 */ char unk_95_pad[0x3];
    /* 0x98 */ HuSprAnmDesc *palAnm;
    /* 0x9C */ u16 palCel[0x10];
    /* 0xBC */ s32 palTime[0x10];
    /* 0xFC */ union {
        f32 f;
        s32 i;
    } palSpeed;
    /* 0x100 */ s16 palBufNo;
    /* 0x102 */ char unk_102_pad[0x2];
    /* 0x104 */ s32 palCur;
    /* 0x108 */ void *palBuf[3];
    /* 0x114 */ s16 nextSibling;
    /* 0x116 */ s16 firstChild;
    /* 0x118 */ struct HuSprite *drawNext; // next sprite in the priority-sorted draw list
    /* 0x11C */ struct HuSprite *drawPrev; // previous sprite in the priority-sorted draw list
    /* 0x120 */ s32 unk_120; // current buffer index
    /* 0x124 */ void *unk_124;
    /* 0x128 */ void *unk_128[3];
    /* 0x134 */ void *unk_134[3];
    /* 0x140 */ Mtx unk_140[3];
    /* 0x200 */ s32 prevDrawAttr; // previous attr
    /* 0x204 */ u16 scissorX0;
    /* 0x206 */ u16 scissorY0;
    /* 0x208 */ u16 scissorX1;
    /* 0x20A */ u16 scissorY1;
    /* 0x20C */ char unk_20C_pad[0x4];
} HuSprite; // Size 0x210

typedef struct HuSprGrp {
    struct HuSprGrp *next;
    struct HuSprGrp *prev;
    s16 type;
    u16 memberNum;
    s32 dirtyF;
    HuSprite *members[4]; // unknown size
} HuSprGrp;               // unknown size

extern HuSprGrp *HuSprGrpData[HUSPR_GRP_MAX];

void HuSprInit(void);
void HuSprGrpKill(s16);
s16 HuSprGrpCreate(u16 arg0, u16 arg1);
void HuSprPosSet(s16 group, s16 member, s16 arg2, s16 arg3);
void HuSprImageSet(s16 group, s16 member, s32 arg2);
void HuSprResSet(s16 group, s16 member, s16 arg2, u16 arg3);
void HuSprAnmSpeedSet(s16 group, s16 member, f32 arg2);
void HuSprAnmModeSet(s16, s16, s32);
void HuSprAnmSet(s16, s16, u16, s32);
u8 HuSprAnmFlagsGet(s16 group, s16 member);
HuSprite_Unk84_Struct *HuSprResGet(s16 arg0);
void HuSprScaleSet(s16 group, s16 member, f32 x, f32 y);
void HuSprPriSet(s16 group, s16 member, u16 prio);
void HuSprZRotSet(s16, s16, f32);
void HuSprAttrReset(s16 group, s16 member, s32 attr);
void HuSprAttrSet(s16 group, s16 member, s32 attr);
void HuSprColorSet(s16, s16, u8, u8, u8);
void HuSprAlphaSet(s16, s16, u16);
void HuSprParentSet(s16 group, s16 member, s16 arg2);
HuSprite *HuSprGet(s16 group, s16 member);
void HuSprKill(s16);
s16 HuSprResRead(void *);
void HuSprClose(void);

#endif
