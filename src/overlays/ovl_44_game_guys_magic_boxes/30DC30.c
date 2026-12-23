#include "common.h"
#include "magicBoxes.h"

typedef struct MagicBoxesSpot {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 color;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 radius;
    /* 0x0A */ s16 freqX;
    /* 0x0C */ s16 freqY;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ f32 angle;
    /* 0x14 */ f32 speed;
} MagicBoxesSpot;
typedef struct GameGuysMagicBoxesSprite2 {
    /* 0x00 */ s16 sprite;
    /* 0x02 */ s16 unk_02;
} GameGuysMagicBoxesSprite2;
extern s16 magicBoxes_SpotTimer;
extern s16 magicBoxes_SpotStartY;
extern MagicBoxesSpot magicBoxes_Spots[3];
extern s16 magicBoxes_SpotCenterX;
extern s16 magicBoxes_SpotCenterY;
extern s16 magicBoxes_SpotRadius;
extern s16 magicBoxes_SpotEndY;
typedef struct MagicBoxesSpotHistory {
    /* 0x00 */ s16 active[4];
    /* 0x08 */ s16 x[4];
    /* 0x10 */ s16 y[4];
    /* 0x18 */ s16 radius[4];
} MagicBoxesSpotHistory;
extern MagicBoxesSpotHistory magicBoxes_SpotHistory[3];
void magicBoxes_HideMasks(void);
void magicBoxes_EraseSquare(s16, s16, s16, s16);

void magicBoxes_DrawSpot(s16, s16, s16, s16, s16);

typedef struct GameGuysMagicBoxesSprite {
    /* 0x00 */ u8 *values[3];
    /* 0x0C */ s16 sprite;
    /* 0x0E */ s16 unk_0E;
} GameGuysMagicBoxesSprite;
typedef struct GameGuysMagicBoxesWindow {
    /* 0x00 */ char unk_00[0x84];
    /* 0x84 */ u8 ***unk_84;
} GameGuysMagicBoxesWindow;
typedef struct MagicBoxesMask {
    /* 0x00 */ GameGuysMagicBoxesWindow *win;
    /* 0x04 */ u8 *bufs[3];
    /* 0x10 */ s16 sprite;
    /* 0x12 */ s16 alpha;
} MagicBoxesMask; // sizeof 0x14
extern MagicBoxesMask magicBoxes_ColorMask;
extern MagicBoxesMask magicBoxes_CoverMask;
extern s16 magicBoxes_MaskBufNo;
void magicBoxes_ClearMasks(void);

typedef struct MagicBoxesSpotFreqs {
    /* 0x00 */ s16 v[3][2];
} MagicBoxesSpotFreqs;
extern const MagicBoxesSpotFreqs magicBoxes_SpotFreqTbl;
extern s16 magicBoxes_SpotEndX;
void magicBoxes_InitMasks(void);
// Set up the three spots of the opening effect, ending at x, y.
void magicBoxes_InitSpots(s16 endX, s16 endY) {
    MagicBoxesSpotFreqs freqs = magicBoxes_SpotFreqTbl;
    s16 i;
    s32 pattern;

    magicBoxes_SpotCenterX = 160;
    magicBoxes_SpotCenterY = 120;
    magicBoxes_SpotRadius = 95;
    magicBoxes_SpotEndX = endX;
    magicBoxes_SpotEndY = endY;
    i = 0;
    pattern = (u8)(rand8() % 3);
    for (; i < 3; i++) {
        magicBoxes_Spots[i].active = 0;
        magicBoxes_Spots[i].freqX = freqs.v[pattern][0];
        magicBoxes_Spots[i].freqY = freqs.v[pattern][1];
        magicBoxes_Spots[i].speed = 1.5f;
        if (pattern == 0) {
            magicBoxes_Spots[i].speed = 1.75f;
        }
        magicBoxes_Spots[i].angle = i * 120;
        magicBoxes_Spots[i].x = magicBoxes_SpotCenterX + cosdf(magicBoxes_Spots[i].freqX * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
        magicBoxes_Spots[i].y = magicBoxes_SpotCenterY + sindf(magicBoxes_Spots[i].freqY * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
        magicBoxes_Spots[i].radius = 0;
    }
    magicBoxes_Spots[0].color = 1;
    magicBoxes_Spots[1].color = 2;
    magicBoxes_Spots[2].color = 4;
    magicBoxes_ColorMask.alpha = 0x80;
    magicBoxes_CoverMask.alpha = 0x100;
    magicBoxes_InitMasks();
    magicBoxes_ClearMasks();
    magicBoxes_MaskBufNo = 0;
}

// Clear the masks. Nothing in this overlay calls it.
void magicBoxes_ResetSpots(void) {
    magicBoxes_ClearMasks();
    magicBoxes_MaskBufNo = 0;
    magicBoxes_ColorMask.alpha = 0;
    HuSprAlphaSet(magicBoxes_ColorMask.sprite, 0, 0);
    HuSprAttrReset(magicBoxes_ColorMask.sprite, 0, 0xFFFF);
    HuSprAttrSet(magicBoxes_ColorMask.sprite, 0, 0x1000);
    *magicBoxes_ColorMask.win->unk_84[0] = magicBoxes_ColorMask.bufs[magicBoxes_MaskBufNo];
}

void magicBoxes_DrawSpotFixed(s16, s16, s16, s16);
// Run the opening spotlight effect; returns 1 when it is over.
s32 magicBoxes_UpdateSpots(void) {
    s16 i;
    s16 bufNo;

    if (WipeStatGet() == 1) {
        return 0;
    }
    if (magicBoxes_SpotTimer >= 5) {
        if (magicBoxes_SpotTimer < 15) {
            for (i = 0; i < 3; i++) {
                magicBoxes_Spots[i].active = 1;
                magicBoxes_Spots[i].radius = sindf((magicBoxes_SpotTimer - 5) * 9.0f) * 45.0f;
            }
        } else if (magicBoxes_SpotTimer < 20) {
            for (i = 0; i < 3; i++) {
                magicBoxes_Spots[i].radius = 45;
            }
        } else if (magicBoxes_SpotTimer < 47) {
            for (i = 0; i < 3; i++) {
                magicBoxes_Spots[i].angle += magicBoxes_Spots[i].speed;
                if (magicBoxes_Spots[i].angle >= 360.0f) {
                    magicBoxes_Spots[i].angle -= 360.0f;
                }
                if (magicBoxes_Spots[i].angle < 0.0f) {
                    magicBoxes_Spots[i].angle += 360.0f;
                }
                magicBoxes_Spots[i].x = magicBoxes_SpotCenterX + cosdf(magicBoxes_Spots[i].freqX * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
                magicBoxes_Spots[i].y = magicBoxes_SpotCenterY + sindf(magicBoxes_Spots[i].freqY * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
            }
        } else if (magicBoxes_SpotTimer < 80) {
            if (magicBoxes_SpotRadius > 0) {
                magicBoxes_SpotRadius -= 3;
                if (magicBoxes_SpotRadius <= 0) {
                    magicBoxes_SpotRadius = 0;
                }
            }
            magicBoxes_SpotCenterY = magicBoxes_SpotStartY - sindf((magicBoxes_SpotTimer - 47) * 2.7272727f) * (magicBoxes_SpotStartY - magicBoxes_SpotEndY);
            if (magicBoxes_SpotTimer == 79) {
                magicBoxes_SpotCenterY = magicBoxes_SpotEndY;
            }
            for (i = 0; i < 3; i++) {
                magicBoxes_Spots[i].angle += magicBoxes_Spots[i].speed;
                if (magicBoxes_Spots[i].angle >= 360.0f) {
                    magicBoxes_Spots[i].angle -= 360.0f;
                }
                if (magicBoxes_Spots[i].angle < 0.0f) {
                    magicBoxes_Spots[i].angle += 360.0f;
                }
                magicBoxes_Spots[i].x = magicBoxes_SpotCenterX + cosdf(magicBoxes_Spots[i].freqX * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
                magicBoxes_Spots[i].y = magicBoxes_SpotCenterY + sindf(magicBoxes_Spots[i].freqY * magicBoxes_Spots[i].angle) * magicBoxes_SpotRadius;
            }
        } else if (magicBoxes_SpotTimer < 90) {
            for (i = 1; i < 3; i++) {
                magicBoxes_Spots[i].active = 0;
            }
            magicBoxes_Spots[0].color = 7;
        } else if (magicBoxes_SpotTimer >= 120) {
            magicBoxes_HideMasks();
            return 1;
        } else {
            magicBoxes_Spots[0].radius = sindf((magicBoxes_SpotTimer - 90) * 3.0f) * 50.0f + 45.0f;
            magicBoxes_ColorMask.alpha = 128.0f - sindf((magicBoxes_SpotTimer - 90) * 3.0f) * 128.0f;
            magicBoxes_CoverMask.alpha = 256.0f - sindf((magicBoxes_SpotTimer - 90) * 3.0f) * 256.0f;
        }
    }
    if (magicBoxes_SpotTimer == 15) {
        HuAudFXPlay(0x52B);
    }
    if (magicBoxes_SpotTimer == 90) {
        HuAudFXFadeOutAll(30);
        HuAudSeqPlay(0x43);
    }
    if (magicBoxes_SpotTimer == 115) {
        HuAudFXPlay(0x2A1);
    }
    if (magicBoxes_ColorMask.alpha <= 0) {
        magicBoxes_ColorMask.alpha = 0;
    }
    HuSprAlphaSet(magicBoxes_ColorMask.sprite, 0, magicBoxes_ColorMask.alpha);
    if (magicBoxes_CoverMask.alpha <= 0) {
        magicBoxes_CoverMask.alpha = 0;
    }
    HuSprAlphaSet(magicBoxes_CoverMask.sprite, 0, magicBoxes_CoverMask.alpha);
    if (magicBoxes_SpotTimer < 90) {
        for (i = 0; i < 3; i++) {
            magicBoxes_EraseSquare(magicBoxes_SpotHistory[magicBoxes_MaskBufNo].active[i],
                                                magicBoxes_SpotHistory[magicBoxes_MaskBufNo].x[i],
                                                magicBoxes_SpotHistory[magicBoxes_MaskBufNo].y[i],
                                                magicBoxes_SpotHistory[magicBoxes_MaskBufNo].radius[i]);
            magicBoxes_SpotHistory[magicBoxes_MaskBufNo].active[i] = magicBoxes_Spots[i].active;
            magicBoxes_SpotHistory[magicBoxes_MaskBufNo].x[i] = magicBoxes_Spots[i].x;
            magicBoxes_SpotHistory[magicBoxes_MaskBufNo].y[i] = magicBoxes_Spots[i].y;
            magicBoxes_SpotHistory[magicBoxes_MaskBufNo].radius[i] = magicBoxes_Spots[i].radius;
        }
    }
    if (magicBoxes_SpotTimer < 20) {
        for (i = 0; i < 3; i++) {
            magicBoxes_DrawSpot(magicBoxes_Spots[i].active, magicBoxes_Spots[i].x,
                                                magicBoxes_Spots[i].y, magicBoxes_Spots[i].radius,
                                                magicBoxes_Spots[i].color);
        }
    } else if (magicBoxes_SpotTimer < 81) {
        for (i = 0; i < 3; i++) {
            magicBoxes_DrawSpotFixed(magicBoxes_Spots[i].active, magicBoxes_Spots[i].x,
                                                magicBoxes_Spots[i].y, magicBoxes_Spots[i].color);
        }
    } else {
        magicBoxes_DrawSpot(magicBoxes_Spots[0].active, magicBoxes_Spots[0].x,
                                            magicBoxes_Spots[0].y, magicBoxes_Spots[0].radius,
                                            magicBoxes_Spots[0].color);
    }
    bufNo = magicBoxes_MaskBufNo;
    *magicBoxes_ColorMask.win->unk_84[0] = magicBoxes_ColorMask.bufs[bufNo];
    *magicBoxes_CoverMask.win->unk_84[0] = magicBoxes_CoverMask.bufs[bufNo];
    bufNo++;
    magicBoxes_MaskBufNo = bufNo % 3;
    magicBoxes_SpotTimer++;
    return 0;
}

extern s16 magicBoxes_LineWipeFrame;
void magicBoxes_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1);
// Line wipe effect around column x. Nothing in this overlay calls it.
s32 magicBoxes_UpdateLineWipe(s16 x) {
    s16 i;

    *magicBoxes_ColorMask.win->unk_84[0] = magicBoxes_ColorMask.bufs[0];
    if (magicBoxes_LineWipeFrame++ < 10) {
        magicBoxes_ColorMask.alpha = 0;
    } else if (magicBoxes_LineWipeFrame < 30) {
        magicBoxes_ColorMask.alpha = sindf((magicBoxes_LineWipeFrame - 10) * 4.5f) * 128.0f;
        HuSprAlphaSet(magicBoxes_ColorMask.sprite, 0, magicBoxes_ColorMask.alpha);
    } else if (magicBoxes_LineWipeFrame >= 40) {
        if (magicBoxes_LineWipeFrame < 90) {
            for (i = 0; i < 5; i++) {
                magicBoxes_DrawLine(x, -100, x + (-40 + magicBoxes_LineWipeFrame) + i, 240);
                magicBoxes_DrawLine(x, -100, x + (40 - magicBoxes_LineWipeFrame) - i, 240);
            }
            magicBoxes_LineWipeFrame += 4;
        } else {
            return 1;
        }
    }
    return 0;
}

// Hide the two mask sprites.
void magicBoxes_HideMasks(void) {
    HuSprAttrSet(magicBoxes_ColorMask.sprite, 0, 0x8000);
    HuSprAttrSet(magicBoxes_CoverMask.sprite, 0, 0x8000);
    *magicBoxes_ColorMask.win->unk_84[0] = magicBoxes_ColorMask.bufs[0];
    *magicBoxes_CoverMask.win->unk_84[0] = magicBoxes_CoverMask.bufs[0];
}

// Create a sprite in the middle of the screen.
s16 magicBoxes_CreateScreenSprite(s32 file, s32 attr, s32 priority, s32 alpha) {
    s16 sprId;
    s16 group;

    sprId = espFileLoad(file);
    group = HuSprGrpCreate(1U, 0U);
    HuSprResSet(group, 0, sprId, 0U);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, attr | 0x1000);
    HuSprPriSet(group, 0, priority & 0xFFFF);
    HuSprPosSet(group, 0, 0xA0, 0x78);
    HuSprAlphaSet(group, 0, alpha & 0xFFFF);
    return group;
}

// Create the two mask sprites and their image buffers.
void magicBoxes_InitMasks(void) {
    s16 *pal;

    magicBoxes_ColorMask.sprite = magicBoxes_CreateScreenSprite(0x650005, 0, 10, 0x80);
    magicBoxes_ColorMask.win = (GameGuysMagicBoxesWindow *)HuSprGet(magicBoxes_ColorMask.sprite, 0);
    magicBoxes_ColorMask.bufs[0] = *magicBoxes_ColorMask.win->unk_84[0];
    pal = (s16 *)magicBoxes_ColorMask.win->unk_84[3];
    magicBoxes_ColorMask.bufs[1] = HuMemAllocTag(0x9600, 0x7918);
    magicBoxes_ColorMask.bufs[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0x3F;
    pal[2] = 0x7C1;
    pal[3] = 0x7FF;
    pal[4] = -0x7FF;
    pal[5] = -0x7C1;
    pal[6] = -0x3F;
    pal[7] = -2;
    magicBoxes_CoverMask.sprite = magicBoxes_CreateScreenSprite(0x650005, 0, 10, 0x100);
    magicBoxes_CoverMask.win = (GameGuysMagicBoxesWindow *)HuSprGet(magicBoxes_CoverMask.sprite, 0);
    magicBoxes_CoverMask.bufs[0] = *magicBoxes_CoverMask.win->unk_84[0];
    pal = (s16 *)magicBoxes_CoverMask.win->unk_84[3];
    magicBoxes_CoverMask.bufs[1] = HuMemAllocTag(0x9600, 0x7918);
    magicBoxes_CoverMask.bufs[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0;
}

// Zero all the mask buffers.
void magicBoxes_ClearMasks(void) {
    s32 i;
    s32 j;
    u8 *buf;

    for (i = 0; i < 3; i++) {
        buf = magicBoxes_ColorMask.bufs[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        buf = magicBoxes_CoverMask.bufs[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
}

// Clear the area around a spot.
void magicBoxes_EraseSquare(s16 active, s16 cx, s16 cy, s16 radius) {
    s32 y;
    s32 x;
    u8 *front;
    u8 *cover;

    if ((active == 0) | (radius < 1)) {
        return;
    }
    front = &magicBoxes_ColorMask.bufs[magicBoxes_MaskBufNo][(cx + radius) / 2] + (-1 - radius + cy) * 160 + 1;
    cover = &magicBoxes_CoverMask.bufs[magicBoxes_MaskBufNo][(cx + radius) / 2] + (-1 - radius + cy) * 160 + 1;
    for (y = cy - radius; y < cy + radius; y++) {
        front += 159 - radius;
        cover += 159 - radius;
        for (x = cx - radius; x < cx + (1 + radius); x += 2) {
            if (((u32)x < 320) & (y >= 0) && y < 240) {
                *front = 0;
                *cover = 0;
            }
            front++;
            cover++;
        }
    }
}

// Draw a spot of radius 45.
void magicBoxes_DrawSpotFixed(s16 active, s16 cx, s16 cy, s16 color) {
    magicBoxes_DrawSpot(active, cx, cy, 0x2D, (s32)color);
}

// Draw a filled circle into the masks.
void magicBoxes_DrawSpot(s16 active, s16 cx, s16 cy, s16 radius, s16 color) {
    s32 radiusSq;
    s32 y;
    s32 x;
    s32 x0;
    s32 half;
    s32 dy;
    s32 dx;
    u8 *front;
    u8 *cover;

    radiusSq = radius * radius;
    if ((active == 0) | (radius < 1)) {
        return;
    }
    for (y = cy - radius; y < cy + radius; y++) {
        front = &magicBoxes_ColorMask.bufs[magicBoxes_MaskBufNo][(cx - radius) / 2] + y * 160;
        cover = &magicBoxes_CoverMask.bufs[magicBoxes_MaskBufNo][(cx - radius) / 2] + y * 160;
        dy = (y - cy) * (y - cy);
        for (x = cx - radius; x < cx + radius; x++) {
            dx = (x - cx) * (x - cx);
            if (((u32)x < 320) & (y >= 0) && y < 240 && dx + dy < radiusSq) {
                if (x & 1) {
                    *front |= color;
                    *cover |= 1;
                } else {
                    *front |= color << 4;
                    *cover |= 0x10;
                }
            }
            if (x & 1) {
                front++;
                cover++;
            }
        }
    }
}

// Draw a line into the first mask.
void magicBoxes_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1) {
    s16 dx;
    s16 dy;
    s16 err;
    u8 *front;

    if (x0 > x1) {
        dx = x0 - x1;
    } else {
        dx = x1 - x0;
    }
    if (y0 > y1) {
        dy = y0 - y1;
    } else {
        dy = y1 - y0;
    }
    err = dy / 2;
    if (x0 <= x1) {
        for (; y0 <= y1; y0++) {
            err -= dx;
            if (err < 0) {
                err += dy;
                x0++;
            }
            if (((u16)x0 < 320) & (y0 >= 0) && y0 < 240) {
                front = &magicBoxes_ColorMask.bufs[magicBoxes_MaskBufNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *front |= 7;
                } else {
                    *front |= 0x70;
                }
            }
        }
    } else {
        for (; y0 <= y1; y0++) {
            err -= dx;
            if (err < 0) {
                err += dy;
                x0--;
            }
            if (((u16)x0 < 320) & (y0 >= 0) && y0 < 240) {
                front = &magicBoxes_ColorMask.bufs[magicBoxes_MaskBufNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *front |= 7;
                } else {
                    *front |= 0x70;
                }
            }
        }
    }
}

const u32 magicBoxes_MultiplierTbl[] = { 0x00020004, 0x00080000 };

const u32 magicBoxes_ChoiceInputTbl[] = { 0, 0 };

const u32 magicBoxes_ChoicePadBitTbl[] = { 0x00010002, 0x00040008, 0, 0 };

const MagicBoxesSpotFreqs magicBoxes_SpotFreqTbl = { { { 10, 7 }, { 10, 8 }, { 10, 10 } } };
