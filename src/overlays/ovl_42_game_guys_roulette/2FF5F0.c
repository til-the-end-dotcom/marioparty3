#include "common.h"
#include "gameGuysRoulette.h"

// Sets up the three spots of the opening effect, ending at x, y.
void gameGuysRoulette_InitSpots(s16 endX, s16 endY) {
    GameGuysSpeeds freqs = gameGuysRoulette_SpotFreqs;
    s16 i;
    s32 sel;

    gameGuysRoulette_SpotCenterX = 160;
    gameGuysRoulette_SpotCenterY = 120;
    gameGuysRoulette_SpotRadius = 95;
    gameGuysRoulette_SpotEndX = endX;
    gameGuysRoulette_SpotEndY = endY;
    i = 0;
    sel = (u8)(rand8() % 3);
    for (; i < 3; i++) {
        gameGuysRoulette_Spots[i].active = 0;
        gameGuysRoulette_Spots[i].freqX = freqs.v[sel][0];
        gameGuysRoulette_Spots[i].freqY = freqs.v[sel][1];
        gameGuysRoulette_Spots[i].angleStep = 1.5f;
        if (sel == 0) {
            gameGuysRoulette_Spots[i].angleStep = 1.75f;
        }
        gameGuysRoulette_Spots[i].angle = i * 120;
        gameGuysRoulette_Spots[i].x = gameGuysRoulette_SpotCenterX + cosdf(gameGuysRoulette_Spots[i].freqX * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
        gameGuysRoulette_Spots[i].y = gameGuysRoulette_SpotCenterY + sindf(gameGuysRoulette_Spots[i].freqY * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
        gameGuysRoulette_Spots[i].radius = 0;
    }
    gameGuysRoulette_Spots[0].color = 1;
    gameGuysRoulette_Spots[1].color = 2;
    gameGuysRoulette_Spots[2].color = 4;
    gameGuysRoulette_ColorMask.alpha = 0x80;
    gameGuysRoulette_CoverMask.alpha = 0x100;
    gameGuysRoulette_InitMasks();
    gameGuysRoulette_ClearMasks();
    gameGuysRoulette_MaskBufNo = 0;
}

// Clears the masks. Nothing in this overlay calls it.
void gameGuysRoulette_ResetSpots(void) {
    gameGuysRoulette_ClearMasks();
    gameGuysRoulette_MaskBufNo = 0;
    gameGuysRoulette_ColorMask.alpha = 0;
    HuSprAlphaSet(gameGuysRoulette_ColorMask.sprite, 0, 0);
    HuSprAttrReset(gameGuysRoulette_ColorMask.sprite, 0, 0xFFFF);
    HuSprAttrSet(gameGuysRoulette_ColorMask.sprite, 0, 0x1000);
    *gameGuysRoulette_ColorMask.win->unk_84[0] = gameGuysRoulette_ColorMask.buffers[gameGuysRoulette_MaskBufNo];
}

// One frame of the opening effect. Returns 1 when done.
s32 gameGuysRoulette_UpdateSpots(void) {
    s16 i;
    s16 idx;

    if (WipeStatGet() == 1) {
        return 0;
    }
    if (gameGuysRoulette_SpotFrame >= 5) {
        if (gameGuysRoulette_SpotFrame < 15) {
            for (i = 0; i < 3; i++) {
                gameGuysRoulette_Spots[i].active = 1;
                gameGuysRoulette_Spots[i].radius = sindf((gameGuysRoulette_SpotFrame - 5) * 9.0f) * 45.0f;
            }
        } else if (gameGuysRoulette_SpotFrame < 20) {
            for (i = 0; i < 3; i++) {
                gameGuysRoulette_Spots[i].radius = 45;
            }
        } else if (gameGuysRoulette_SpotFrame < 47) {
            for (i = 0; i < 3; i++) {
                gameGuysRoulette_Spots[i].angle += gameGuysRoulette_Spots[i].angleStep;
                if (gameGuysRoulette_Spots[i].angle >= 360.0f) {
                    gameGuysRoulette_Spots[i].angle -= 360.0f;
                }
                if (gameGuysRoulette_Spots[i].angle < 0.0f) {
                    gameGuysRoulette_Spots[i].angle += 360.0f;
                }
                gameGuysRoulette_Spots[i].x = gameGuysRoulette_SpotCenterX + cosdf(gameGuysRoulette_Spots[i].freqX * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
                gameGuysRoulette_Spots[i].y = gameGuysRoulette_SpotCenterY + sindf(gameGuysRoulette_Spots[i].freqY * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
            }
        } else if (gameGuysRoulette_SpotFrame < 80) {
            if (gameGuysRoulette_SpotRadius > 0) {
                gameGuysRoulette_SpotRadius -= 3;
                if (gameGuysRoulette_SpotRadius <= 0) {
                    gameGuysRoulette_SpotRadius = 0;
                }
            }
            gameGuysRoulette_SpotCenterY = gameGuysRoulette_SpotStartY - sindf((gameGuysRoulette_SpotFrame - 47) * 2.7272727f) * (gameGuysRoulette_SpotStartY - gameGuysRoulette_SpotEndY);
            if (gameGuysRoulette_SpotFrame == 79) {
                gameGuysRoulette_SpotCenterY = gameGuysRoulette_SpotEndY;
            }
            for (i = 0; i < 3; i++) {
                gameGuysRoulette_Spots[i].angle += gameGuysRoulette_Spots[i].angleStep;
                if (gameGuysRoulette_Spots[i].angle >= 360.0f) {
                    gameGuysRoulette_Spots[i].angle -= 360.0f;
                }
                if (gameGuysRoulette_Spots[i].angle < 0.0f) {
                    gameGuysRoulette_Spots[i].angle += 360.0f;
                }
                gameGuysRoulette_Spots[i].x = gameGuysRoulette_SpotCenterX + cosdf(gameGuysRoulette_Spots[i].freqX * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
                gameGuysRoulette_Spots[i].y = gameGuysRoulette_SpotCenterY + sindf(gameGuysRoulette_Spots[i].freqY * gameGuysRoulette_Spots[i].angle) * gameGuysRoulette_SpotRadius;
            }
        } else if (gameGuysRoulette_SpotFrame < 90) {
            for (i = 1; i < 3; i++) {
                gameGuysRoulette_Spots[i].active = 0;
            }
            gameGuysRoulette_Spots[0].color = 7;
        } else if (gameGuysRoulette_SpotFrame >= 120) {
            gameGuysRoulette_HideMasks();
            return 1;
        } else {
            gameGuysRoulette_Spots[0].radius = sindf((gameGuysRoulette_SpotFrame - 90) * 3.0f) * 50.0f + 45.0f;
            gameGuysRoulette_ColorMask.alpha = 128.0f - sindf((gameGuysRoulette_SpotFrame - 90) * 3.0f) * 128.0f;
            gameGuysRoulette_CoverMask.alpha = 256.0f - sindf((gameGuysRoulette_SpotFrame - 90) * 3.0f) * 256.0f;
        }
    }
    if (gameGuysRoulette_SpotFrame == 15) {
        HuAudFXPlay(0x514);
    }
    if (gameGuysRoulette_SpotFrame == 90) {
        HuAudFXFadeOutAll(30);
        HuAudSeqPlay(0x43);
    }
    if (gameGuysRoulette_SpotFrame == 115) {
        HuAudFXPlay(0x2A1);
    }
    if (gameGuysRoulette_ColorMask.alpha <= 0) {
        gameGuysRoulette_ColorMask.alpha = 0;
    }
    HuSprAlphaSet(gameGuysRoulette_ColorMask.sprite, 0, gameGuysRoulette_ColorMask.alpha);
    if (gameGuysRoulette_CoverMask.alpha <= 0) {
        gameGuysRoulette_CoverMask.alpha = 0;
    }
    HuSprAlphaSet(gameGuysRoulette_CoverMask.sprite, 0, gameGuysRoulette_CoverMask.alpha);
    if (gameGuysRoulette_SpotFrame < 90) {
        for (i = 0; i < 3; i++) {
            gameGuysRoulette_EraseSquare(gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].active[i],
                                             gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].x[i],
                                             gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].y[i],
                                             gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].radius[i]);
            gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].active[i] = gameGuysRoulette_Spots[i].active;
            gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].x[i] = gameGuysRoulette_Spots[i].x;
            gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].y[i] = gameGuysRoulette_Spots[i].y;
            gameGuysRoulette_SpotHistory[gameGuysRoulette_MaskBufNo].radius[i] = gameGuysRoulette_Spots[i].radius;
        }
    }
    if (gameGuysRoulette_SpotFrame < 20) {
        for (i = 0; i < 3; i++) {
            gameGuysRoulette_DrawSpot(gameGuysRoulette_Spots[i].active, gameGuysRoulette_Spots[i].x,
                                             gameGuysRoulette_Spots[i].y, gameGuysRoulette_Spots[i].radius,
                                             gameGuysRoulette_Spots[i].color);
        }
    } else if (gameGuysRoulette_SpotFrame < 81) {
        for (i = 0; i < 3; i++) {
            gameGuysRoulette_DrawSpotFixed(gameGuysRoulette_Spots[i].active, gameGuysRoulette_Spots[i].x,
                                             gameGuysRoulette_Spots[i].y, gameGuysRoulette_Spots[i].color);
        }
    } else {
        gameGuysRoulette_DrawSpot(gameGuysRoulette_Spots[0].active, gameGuysRoulette_Spots[0].x,
                                         gameGuysRoulette_Spots[0].y, gameGuysRoulette_Spots[0].radius,
                                         gameGuysRoulette_Spots[0].color);
    }
    idx = gameGuysRoulette_MaskBufNo;
    *gameGuysRoulette_ColorMask.win->unk_84[0] = gameGuysRoulette_ColorMask.buffers[idx];
    *gameGuysRoulette_CoverMask.win->unk_84[0] = gameGuysRoulette_CoverMask.buffers[idx];
    idx++;
    gameGuysRoulette_MaskBufNo = idx % 3;
    gameGuysRoulette_SpotFrame++;
    return 0;
}

// Line wipe effect around column x. Nothing in this overlay calls it.
s32 gameGuysRoulette_UpdateLineWipe(s16 x) {
    s16 i;

    *gameGuysRoulette_ColorMask.win->unk_84[0] = gameGuysRoulette_ColorMask.buffers[0];
    if (gameGuysRoulette_LineWipeFrame++ < 10) {
        gameGuysRoulette_ColorMask.alpha = 0;
    } else if (gameGuysRoulette_LineWipeFrame < 30) {
        gameGuysRoulette_ColorMask.alpha = sindf((gameGuysRoulette_LineWipeFrame - 10) * 4.5f) * 128.0f;
        HuSprAlphaSet(gameGuysRoulette_ColorMask.sprite, 0, gameGuysRoulette_ColorMask.alpha);
    } else if (gameGuysRoulette_LineWipeFrame >= 40) {
        if (gameGuysRoulette_LineWipeFrame < 90) {
            for (i = 0; i < 5; i++) {
                gameGuysRoulette_DrawLine(x, -100, x + (-40 + gameGuysRoulette_LineWipeFrame) + i, 240);
                gameGuysRoulette_DrawLine(x, -100, x + (40 - gameGuysRoulette_LineWipeFrame) - i, 240);
            }
            gameGuysRoulette_LineWipeFrame += 4;
        } else {
            return 1;
        }
    }
    return 0;
}

// Hides the two mask sprites.
void gameGuysRoulette_HideMasks(void) {
    HuSprAttrSet(gameGuysRoulette_ColorMask.sprite, 0, 0x8000);
    HuSprAttrSet(gameGuysRoulette_CoverMask.sprite, 0, 0x8000);
    *gameGuysRoulette_ColorMask.win->unk_84[0] = gameGuysRoulette_ColorMask.buffers[0];
    *gameGuysRoulette_CoverMask.win->unk_84[0] = gameGuysRoulette_CoverMask.buffers[0];
}

// Creates a sprite in the middle of the screen.
s16 gameGuysRoulette_CreateScreenSprite(s32 fileId, s32 attr, s32 priority, s32 alpha) {
    s16 sprId;
    s16 group;

    sprId = espFileLoad(fileId);
    group = HuSprGrpCreate(1U, 0U);
    HuSprResSet(group, 0, sprId, 0U);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, attr | 0x1000);
    HuSprPriSet(group, 0, priority & 0xFFFF);
    HuSprPosSet(group, 0, 0xA0, 0x78);
    HuSprAlphaSet(group, 0, alpha & 0xFFFF);
    return group;
}

// Creates the two mask sprites with three buffers each.
void gameGuysRoulette_InitMasks(void) {
    s16 *pal;

    gameGuysRoulette_ColorMask.sprite = gameGuysRoulette_CreateScreenSprite(0x63000A, 0, 10, 0x80);
    gameGuysRoulette_ColorMask.win = (GameGuysRouletteWindow *)HuSprGet(gameGuysRoulette_ColorMask.sprite, 0);
    gameGuysRoulette_ColorMask.buffers[0] = *gameGuysRoulette_ColorMask.win->unk_84[0];
    pal = (s16 *)gameGuysRoulette_ColorMask.win->unk_84[3];
    gameGuysRoulette_ColorMask.buffers[1] = HuMemAllocTag(0x9600, 0x7918);
    gameGuysRoulette_ColorMask.buffers[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0x3F;
    pal[2] = 0x7C1;
    pal[3] = 0x7FF;
    pal[4] = -0x7FF;
    pal[5] = -0x7C1;
    pal[6] = -0x3F;
    pal[7] = -2;
    gameGuysRoulette_CoverMask.sprite = gameGuysRoulette_CreateScreenSprite(0x63000A, 0, 10, 0x100);
    gameGuysRoulette_CoverMask.win = (GameGuysRouletteWindow *)HuSprGet(gameGuysRoulette_CoverMask.sprite, 0);
    gameGuysRoulette_CoverMask.buffers[0] = *gameGuysRoulette_CoverMask.win->unk_84[0];
    pal = (s16 *)gameGuysRoulette_CoverMask.win->unk_84[3];
    gameGuysRoulette_CoverMask.buffers[1] = HuMemAllocTag(0x9600, 0x7918);
    gameGuysRoulette_CoverMask.buffers[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0;
}

// Zeroes all the mask buffers.
void gameGuysRoulette_ClearMasks(void) {
    s32 i;
    s32 j;
    u8 *buf;

    for (i = 0; i < 3; i++) {
        buf = gameGuysRoulette_ColorMask.buffers[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        buf = gameGuysRoulette_CoverMask.buffers[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
}

// Clears the area around a spot.
void gameGuysRoulette_EraseSquare(s16 active, s16 cx, s16 cy, s16 r) {
    s32 y;
    s32 x;
    u8 *p;
    u8 *q;

    if ((active == 0) | (r < 1)) {
        return;
    }
    p = &gameGuysRoulette_ColorMask.buffers[gameGuysRoulette_MaskBufNo][(cx + r) / 2] + (-1 - r + cy) * 160 + 1;
    q = &gameGuysRoulette_CoverMask.buffers[gameGuysRoulette_MaskBufNo][(cx + r) / 2] + (-1 - r + cy) * 160 + 1;
    for (y = cy - r; y < cy + r; y++) {
        p += 159 - r;
        q += 159 - r;
        for (x = cx - r; x < cx + (1 + r); x += 2) {
            if (((u32)x < 320) & (y >= 0) && y < 240) {
                *p = 0;
                *q = 0;
            }
            p++;
            q++;
        }
    }
}

// Draws a spot of radius 45.
void gameGuysRoulette_DrawSpotFixed(s16 active, s16 cx, s16 cy, s16 color) {
    gameGuysRoulette_DrawSpot(active, cx, cy, 0x2D, (s32)color);
}

// Draws a filled circle into the masks.
void gameGuysRoulette_DrawSpot(s16 active, s16 cx, s16 cy, s16 r, s16 color) {
    s32 r2;
    s32 y;
    s32 x;
    s32 x0;
    s32 half;
    s32 dy;
    s32 dx;
    u8 *p;
    u8 *q;

    r2 = r * r;
    if ((active == 0) | (r < 1)) {
        return;
    }
    for (y = cy - r; y < cy + r; y++) {
        p = &gameGuysRoulette_ColorMask.buffers[gameGuysRoulette_MaskBufNo][(cx - r) / 2] + y * 160;
        q = &gameGuysRoulette_CoverMask.buffers[gameGuysRoulette_MaskBufNo][(cx - r) / 2] + y * 160;
        dy = (y - cy) * (y - cy);
        for (x = cx - r; x < cx + r; x++) {
            dx = (x - cx) * (x - cx);
            if (((u32)x < 320) & (y >= 0) && y < 240 && dx + dy < r2) {
                if (x & 1) {
                    *p |= color;
                    *q |= 1;
                } else {
                    *p |= color << 4;
                    *q |= 0x10;
                }
            }
            if (x & 1) {
                p++;
                q++;
            }
        }
    }
}

// Draws a line into the first mask.
void gameGuysRoulette_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1) {
    s16 dx;
    s16 dy;
    s16 err;
    u8 *p;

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
                p = &gameGuysRoulette_ColorMask.buffers[gameGuysRoulette_MaskBufNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *p |= 7;
                } else {
                    *p |= 0x70;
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
                p = &gameGuysRoulette_ColorMask.buffers[gameGuysRoulette_MaskBufNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *p |= 7;
                } else {
                    *p |= 0x70;
                }
            }
        }
    }
}

const GameGuysSpeeds gameGuysRoulette_SpotFreqs = { { { 10, 7 }, { 10, 8 }, { 10, 10 } } };
