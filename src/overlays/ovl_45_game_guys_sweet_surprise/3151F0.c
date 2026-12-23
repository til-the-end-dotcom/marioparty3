#include "common.h"
#include "gameGuysSweetSurprise.h"

// Sets up the three spotlights and the images.
void sweetSurprise_InitSpotlights(s16 endX, s16 endY) {
    SweetSurpriseSpotSpeeds freqs = sweetSurprise_SpotSpeeds;
    s16 i;
    s32 pattern;

    sweetSurprise_SpotCenterX = 160;
    sweetSurprise_SpotCenterY = 120;
    sweetSurprise_SpotOrbit = 95;
    sweetSurprise_SpotEndX = endX;
    sweetSurprise_SpotEndY = endY;
    i = 0;
    pattern = (u8)(rand8() % 3);
    for (; i < 3; i++) {
        sweetSurprise_Spots[i].activeF = 0;
        sweetSurprise_Spots[i].freqX = freqs.v[pattern][0];
        sweetSurprise_Spots[i].freqY = freqs.v[pattern][1];
        sweetSurprise_Spots[i].angleStep = 1.5f;
        if (pattern == 0) {
            sweetSurprise_Spots[i].angleStep = 1.75f;
        }
        sweetSurprise_Spots[i].angle = i * 120;
        sweetSurprise_Spots[i].x = sweetSurprise_SpotCenterX + cosdf(sweetSurprise_Spots[i].freqX * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
        sweetSurprise_Spots[i].y = sweetSurprise_SpotCenterY + sindf(sweetSurprise_Spots[i].freqY * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
        sweetSurprise_Spots[i].radius = 0;
    }
    sweetSurprise_Spots[0].color = 1;
    sweetSurprise_Spots[1].color = 2;
    sweetSurprise_Spots[2].color = 4;
    sweetSurprise_ColorCanvas.alpha = 0x80;
    sweetSurprise_MaskCanvas.alpha = 0x100;
    sweetSurprise_InitCanvases();
    sweetSurprise_ClearCanvases();
    sweetSurprise_CanvasNo = 0;
}

// Clears the images and shows the first buffer.
void sweetSurprise_ResetSpotlights(void) {
    sweetSurprise_ClearCanvases();
    sweetSurprise_CanvasNo = 0;
    sweetSurprise_ColorCanvas.alpha = 0;
    HuSprAlphaSet(sweetSurprise_ColorCanvas.sprite, 0, 0);
    HuSprAttrReset(sweetSurprise_ColorCanvas.sprite, 0, 0xFFFF);
    HuSprAttrSet(sweetSurprise_ColorCanvas.sprite, 0, 0x1000);
    *sweetSurprise_ColorCanvas.sprData->unk_84[0] = sweetSurprise_ColorCanvas.buffers[sweetSurprise_CanvasNo];
}

// Runs the spotlight intro. Returns 1 when done.
s32 sweetSurprise_UpdateSpotlights(void) {
    s16 i;
    s16 bufNo;

    if (WipeStatGet() == 1) {
        return 0;
    }
    if (sweetSurprise_SpotTimer >= 5) {
        if (sweetSurprise_SpotTimer < 15) {
            for (i = 0; i < 3; i++) {
                sweetSurprise_Spots[i].activeF = 1;
                sweetSurprise_Spots[i].radius = sindf((sweetSurprise_SpotTimer - 5) * 9.0f) * 45.0f;
            }
        } else if (sweetSurprise_SpotTimer < 20) {
            for (i = 0; i < 3; i++) {
                sweetSurprise_Spots[i].radius = 45;
            }
        } else if (sweetSurprise_SpotTimer < 47) {
            for (i = 0; i < 3; i++) {
                sweetSurprise_Spots[i].angle += sweetSurprise_Spots[i].angleStep;
                if (sweetSurprise_Spots[i].angle >= 360.0f) {
                    sweetSurprise_Spots[i].angle -= 360.0f;
                }
                if (sweetSurprise_Spots[i].angle < 0.0f) {
                    sweetSurprise_Spots[i].angle += 360.0f;
                }
                sweetSurprise_Spots[i].x = sweetSurprise_SpotCenterX + cosdf(sweetSurprise_Spots[i].freqX * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
                sweetSurprise_Spots[i].y = sweetSurprise_SpotCenterY + sindf(sweetSurprise_Spots[i].freqY * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
            }
        } else if (sweetSurprise_SpotTimer < 80) {
            if (sweetSurprise_SpotOrbit > 0) {
                sweetSurprise_SpotOrbit -= 3;
                if (sweetSurprise_SpotOrbit <= 0) {
                    sweetSurprise_SpotOrbit = 0;
                }
            }
            sweetSurprise_SpotCenterY = sweetSurprise_SpotStartY - sindf((sweetSurprise_SpotTimer - 47) * 2.7272727f) * (sweetSurprise_SpotStartY - sweetSurprise_SpotEndY);
            if (sweetSurprise_SpotTimer == 79) {
                sweetSurprise_SpotCenterY = sweetSurprise_SpotEndY;
            }
            for (i = 0; i < 3; i++) {
                sweetSurprise_Spots[i].angle += sweetSurprise_Spots[i].angleStep;
                if (sweetSurprise_Spots[i].angle >= 360.0f) {
                    sweetSurprise_Spots[i].angle -= 360.0f;
                }
                if (sweetSurprise_Spots[i].angle < 0.0f) {
                    sweetSurprise_Spots[i].angle += 360.0f;
                }
                sweetSurprise_Spots[i].x = sweetSurprise_SpotCenterX + cosdf(sweetSurprise_Spots[i].freqX * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
                sweetSurprise_Spots[i].y = sweetSurprise_SpotCenterY + sindf(sweetSurprise_Spots[i].freqY * sweetSurprise_Spots[i].angle) * sweetSurprise_SpotOrbit;
            }
        } else if (sweetSurprise_SpotTimer < 90) {
            for (i = 1; i < 3; i++) {
                sweetSurprise_Spots[i].activeF = 0;
            }
            sweetSurprise_Spots[0].color = 7;
        } else if (sweetSurprise_SpotTimer >= 120) {
            sweetSurprise_HideSpotlights();
            return 1;
        } else {
            sweetSurprise_Spots[0].radius = sindf((sweetSurprise_SpotTimer - 90) * 3.0f) * 50.0f + 45.0f;
            sweetSurprise_ColorCanvas.alpha = 128.0f - sindf((sweetSurprise_SpotTimer - 90) * 3.0f) * 128.0f;
            sweetSurprise_MaskCanvas.alpha = 256.0f - sindf((sweetSurprise_SpotTimer - 90) * 3.0f) * 256.0f;
        }
    }
    if (sweetSurprise_SpotTimer == 15) {
        HuAudFXPlay(0x537);
    }
    if (sweetSurprise_SpotTimer == 90) {
        HuAudFXFadeOutAll(30);
        HuAudSeqPlay(0x43);
    }
    if (sweetSurprise_SpotTimer == 115) {
        HuAudFXPlay(0x2A1);
    }
    if (sweetSurprise_ColorCanvas.alpha <= 0) {
        sweetSurprise_ColorCanvas.alpha = 0;
    }
    HuSprAlphaSet(sweetSurprise_ColorCanvas.sprite, 0, sweetSurprise_ColorCanvas.alpha);
    if (sweetSurprise_MaskCanvas.alpha <= 0) {
        sweetSurprise_MaskCanvas.alpha = 0;
    }
    HuSprAlphaSet(sweetSurprise_MaskCanvas.sprite, 0, sweetSurprise_MaskCanvas.alpha);
    if (sweetSurprise_SpotTimer < 90) {
        for (i = 0; i < 3; i++) {
            sweetSurprise_EraseSquare(sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].activeF[i],
                                                   sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].x[i],
                                                   sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].y[i],
                                                   sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].radius[i]);
            sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].activeF[i] = sweetSurprise_Spots[i].activeF;
            sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].x[i] = sweetSurprise_Spots[i].x;
            sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].y[i] = sweetSurprise_Spots[i].y;
            sweetSurprise_SpotHistory[sweetSurprise_CanvasNo].radius[i] = sweetSurprise_Spots[i].radius;
        }
    }
    if (sweetSurprise_SpotTimer < 20) {
        for (i = 0; i < 3; i++) {
            sweetSurprise_DrawCircle(sweetSurprise_Spots[i].activeF, sweetSurprise_Spots[i].x,
                                                   sweetSurprise_Spots[i].y, sweetSurprise_Spots[i].radius,
                                                   sweetSurprise_Spots[i].color);
        }
    } else if (sweetSurprise_SpotTimer < 81) {
        for (i = 0; i < 3; i++) {
            sweetSurprise_DrawSpot(sweetSurprise_Spots[i].activeF, sweetSurprise_Spots[i].x,
                                                   sweetSurprise_Spots[i].y, sweetSurprise_Spots[i].color);
        }
    } else {
        sweetSurprise_DrawCircle(sweetSurprise_Spots[0].activeF, sweetSurprise_Spots[0].x,
                                               sweetSurprise_Spots[0].y, sweetSurprise_Spots[0].radius,
                                               sweetSurprise_Spots[0].color);
    }
    bufNo = sweetSurprise_CanvasNo;
    *sweetSurprise_ColorCanvas.sprData->unk_84[0] = sweetSurprise_ColorCanvas.buffers[bufNo];
    *sweetSurprise_MaskCanvas.sprData->unk_84[0] = sweetSurprise_MaskCanvas.buffers[bufNo];
    bufNo++;
    sweetSurprise_CanvasNo = bufNo % 3;
    sweetSurprise_SpotTimer++;
    return 0;
}

// Draws two fans of lines from above. Returns 1 when done.
s32 sweetSurprise_UpdateBeamWipe(s16 x) {
    s16 i;

    *sweetSurprise_ColorCanvas.sprData->unk_84[0] = sweetSurprise_ColorCanvas.buffers[0];
    if (sweetSurprise_BeamTimer++ < 10) {
        sweetSurprise_ColorCanvas.alpha = 0;
    } else if (sweetSurprise_BeamTimer < 30) {
        sweetSurprise_ColorCanvas.alpha = sindf((sweetSurprise_BeamTimer - 10) * 4.5f) * 128.0f;
        HuSprAlphaSet(sweetSurprise_ColorCanvas.sprite, 0, sweetSurprise_ColorCanvas.alpha);
    } else if (sweetSurprise_BeamTimer >= 40) {
        if (sweetSurprise_BeamTimer < 90) {
            for (i = 0; i < 5; i++) {
                sweetSurprise_DrawLine(x, -100, x + (-40 + sweetSurprise_BeamTimer) + i, 240);
                sweetSurprise_DrawLine(x, -100, x + (40 - sweetSurprise_BeamTimer) - i, 240);
            }
            sweetSurprise_BeamTimer += 4;
        } else {
            return 1;
        }
    }
    return 0;
}

// Hides both images.
void sweetSurprise_HideSpotlights(void) {
    HuSprAttrSet(sweetSurprise_ColorCanvas.sprite, 0, 0x8000);
    HuSprAttrSet(sweetSurprise_MaskCanvas.sprite, 0, 0x8000);
    *sweetSurprise_ColorCanvas.sprData->unk_84[0] = sweetSurprise_ColorCanvas.buffers[0];
    *sweetSurprise_MaskCanvas.sprData->unk_84[0] = sweetSurprise_MaskCanvas.buffers[0];
}

// Creates a full screen sprite group.
s16 sweetSurprise_CreateOverlayImage(s32 file, s32 attr, s32 priority, s32 alpha) {
    s16 anim;
    s16 group;

    anim = espFileLoad(file);
    group = HuSprGrpCreate(1U, 0U);
    HuSprResSet(group, 0, anim, 0U);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, attr | 0x1000);
    HuSprPriSet(group, 0, priority & 0xFFFF);
    HuSprPosSet(group, 0, 0xA0, 0x78);
    HuSprAlphaSet(group, 0, alpha & 0xFFFF);
    return group;
}

// Creates both images, their palettes and buffers.
void sweetSurprise_InitCanvases(void) {
    s16 *pal;

    sweetSurprise_ColorCanvas.sprite = sweetSurprise_CreateOverlayImage(0x66000C, 0, 10, 0x80);
    sweetSurprise_ColorCanvas.sprData = (SweetSurpriseCanvasSprite *)HuSprGet(sweetSurprise_ColorCanvas.sprite, 0);
    sweetSurprise_ColorCanvas.buffers[0] = *sweetSurprise_ColorCanvas.sprData->unk_84[0];
    pal = (s16 *)sweetSurprise_ColorCanvas.sprData->unk_84[3];
    sweetSurprise_ColorCanvas.buffers[1] = HuMemAllocTag(0x9600, 0x7918);
    sweetSurprise_ColorCanvas.buffers[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0x3F;
    pal[2] = 0x7C1;
    pal[3] = 0x7FF;
    pal[4] = -0x7FF;
    pal[5] = -0x7C1;
    pal[6] = -0x3F;
    pal[7] = -2;
    sweetSurprise_MaskCanvas.sprite = sweetSurprise_CreateOverlayImage(0x66000C, 0, 10, 0x100);
    sweetSurprise_MaskCanvas.sprData = (SweetSurpriseCanvasSprite *)HuSprGet(sweetSurprise_MaskCanvas.sprite, 0);
    sweetSurprise_MaskCanvas.buffers[0] = *sweetSurprise_MaskCanvas.sprData->unk_84[0];
    pal = (s16 *)sweetSurprise_MaskCanvas.sprData->unk_84[3];
    sweetSurprise_MaskCanvas.buffers[1] = HuMemAllocTag(0x9600, 0x7918);
    sweetSurprise_MaskCanvas.buffers[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0;
}

// Clears all six buffers.
void sweetSurprise_ClearCanvases(void) {
    s32 i;
    s32 j;
    u8 *buf;

    for (i = 0; i < 3; i++) {
        buf = sweetSurprise_ColorCanvas.buffers[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        buf = sweetSurprise_MaskCanvas.buffers[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
}

// Clears a square around a spotlight in both images.
void sweetSurprise_EraseSquare(s16 active, s16 cx, s16 cy, s16 radius) {
    s32 y;
    s32 x;
    u8 *front;
    u8 *back;

    if ((active == 0) | (radius < 1)) {
        return;
    }
    front = &sweetSurprise_ColorCanvas.buffers[sweetSurprise_CanvasNo][(cx + radius) / 2] + (-1 - radius + cy) * 160 + 1;
    back = &sweetSurprise_MaskCanvas.buffers[sweetSurprise_CanvasNo][(cx + radius) / 2] + (-1 - radius + cy) * 160 + 1;
    for (y = cy - radius; y < cy + radius; y++) {
        front += 159 - radius;
        back += 159 - radius;
        for (x = cx - radius; x < cx + (1 + radius); x += 2) {
            if (((u32)x < 320) & (y >= 0) && y < 240) {
                *front = 0;
                *back = 0;
            }
            front++;
            back++;
        }
    }
}

// Draws a spotlight of radius 45.
void sweetSurprise_DrawSpot(s16 active, s16 cx, s16 cy, s16 color) {
    sweetSurprise_DrawCircle(active, cx, cy, 0x2D, (s32)color);
}

// Draws a filled circle into both images.
void sweetSurprise_DrawCircle(s16 active, s16 cx, s16 cy, s16 radius, s16 color) {
    s32 radiusSq;
    s32 y;
    s32 x;
    s32 x0;
    s32 half;
    s32 dy;
    s32 dx;
    u8 *front;
    u8 *back;

    radiusSq = radius * radius;
    if ((active == 0) | (radius < 1)) {
        return;
    }
    for (y = cy - radius; y < cy + radius; y++) {
        front = &sweetSurprise_ColorCanvas.buffers[sweetSurprise_CanvasNo][(cx - radius) / 2] + y * 160;
        back = &sweetSurprise_MaskCanvas.buffers[sweetSurprise_CanvasNo][(cx - radius) / 2] + y * 160;
        dy = (y - cy) * (y - cy);
        for (x = cx - radius; x < cx + radius; x++) {
            dx = (x - cx) * (x - cx);
            if (((u32)x < 320) & (y >= 0) && y < 240 && dx + dy < radiusSq) {
                if (x & 1) {
                    *front |= color;
                    *back |= 1;
                } else {
                    *front |= color << 4;
                    *back |= 0x10;
                }
            }
            if (x & 1) {
                front++;
                back++;
            }
        }
    }
}

// Draws a steep line into the color image.
void sweetSurprise_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1) {
    s16 dx;
    s16 dy;
    s16 err;
    u8 *pixel;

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
                pixel = &sweetSurprise_ColorCanvas.buffers[sweetSurprise_CanvasNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *pixel |= 7;
                } else {
                    *pixel |= 0x70;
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
                pixel = &sweetSurprise_ColorCanvas.buffers[sweetSurprise_CanvasNo][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *pixel |= 7;
                } else {
                    *pixel |= 0x70;
                }
            }
        }
    }
}

const SweetSurpriseSpotSpeeds sweetSurprise_SpotSpeeds = { { { 10, 7 }, { 10, 8 }, { 10, 10 } } };
