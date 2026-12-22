#include "common.h"
#include "lucky7.h"

extern s16 lucky7_SpotlightTime;
extern s16 lucky7_SpotlightStartY;
extern Lucky7Spotlight lucky7_Spotlight[3];
extern s16 lucky7_SpotlightCenterX;
extern s16 lucky7_SpotlightCenterY;
extern s16 lucky7_SpotlightOrbit;
extern s16 lucky7_SpotlightEndY;
extern Lucky7SpotlightHistory lucky7_SpotlightHistory[3];
void lucky7_ShadeHide(void);
void lucky7_CircleErase(s16, s16, s16, s16);

void lucky7_CircleDrawColor(s16, s16, s16, s16, s16);

extern Lucky7Shade lucky7_ShadeFront;
extern Lucky7Shade lucky7_ShadeBack;
extern s16 lucky7_ShadeBuffer;
void lucky7_ShadeClear(void);

extern const Lucky7SpotlightSpeeds lucky7_SpotlightSpeeds;
extern s16 lucky7_SpotlightEndX;
void lucky7_ShadeInit(void);
// Set up the three spotlights and the dark images.
void lucky7_SpotlightInit(s16 arg0, s16 arg1) {
    Lucky7SpotlightSpeeds speeds = lucky7_SpotlightSpeeds;
    s16 i;
    s32 sel;

    lucky7_SpotlightCenterX = 160;
    lucky7_SpotlightCenterY = 120;
    lucky7_SpotlightOrbit = 95;
    lucky7_SpotlightEndX = arg0;
    lucky7_SpotlightEndY = arg1;
    i = 0;
    sel = (u8)(rand8() % 3);
    for (; i < 3; i++) {
        lucky7_Spotlight[i].active = 0;
        lucky7_Spotlight[i].xRate = speeds.v[sel][0];
        lucky7_Spotlight[i].yRate = speeds.v[sel][1];
        lucky7_Spotlight[i].speed = 1.5f;
        if (sel == 0) {
            lucky7_Spotlight[i].speed = 1.75f;
        }
        lucky7_Spotlight[i].angle = i * 120;
        lucky7_Spotlight[i].x = lucky7_SpotlightCenterX + cosdf(lucky7_Spotlight[i].xRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
        lucky7_Spotlight[i].y = lucky7_SpotlightCenterY + sindf(lucky7_Spotlight[i].yRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
        lucky7_Spotlight[i].radius = 0;
    }
    lucky7_Spotlight[0].color = 1;
    lucky7_Spotlight[1].color = 2;
    lucky7_Spotlight[2].color = 4;
    lucky7_ShadeFront.alpha = 0x80;
    lucky7_ShadeBack.alpha = 0x100;
    lucky7_ShadeInit();
    lucky7_ShadeClear();
    lucky7_ShadeBuffer = 0;
}

// Prepare the images again for the win on seven.
void lucky7_SpotlightReset(void) {
    lucky7_ShadeClear();
    lucky7_ShadeBuffer = 0;
    lucky7_ShadeFront.alpha = 0;
    HuSprAlphaSet(lucky7_ShadeFront.sprite, 0, 0);
    HuSprAttrReset(lucky7_ShadeFront.sprite, 0, 0xFFFF);
    HuSprAttrSet(lucky7_ShadeFront.sprite, 0, 0x1000);
    *lucky7_ShadeFront.win->frames[0] = lucky7_ShadeFront.pixels[lucky7_ShadeBuffer];
}

void lucky7_CircleDraw(s16, s16, s16, s16);
// Move the opening spotlights; true when done.
s32 lucky7_SpotlightIntroUpdate(void) {
    s16 i;
    s16 idx;

    if (WipeStatGet() == 1) {
        return 0;
    }
    if (lucky7_SpotlightTime >= 5) {
        if (lucky7_SpotlightTime < 15) {
            for (i = 0; i < 3; i++) {
                lucky7_Spotlight[i].active = 1;
                lucky7_Spotlight[i].radius = sindf((lucky7_SpotlightTime - 5) * 9.0f) * 45.0f;
            }
        } else if (lucky7_SpotlightTime < 20) {
            for (i = 0; i < 3; i++) {
                lucky7_Spotlight[i].radius = 45;
            }
        } else if (lucky7_SpotlightTime < 47) {
            for (i = 0; i < 3; i++) {
                lucky7_Spotlight[i].angle += lucky7_Spotlight[i].speed;
                if (lucky7_Spotlight[i].angle >= 360.0f) {
                    lucky7_Spotlight[i].angle -= 360.0f;
                }
                if (lucky7_Spotlight[i].angle < 0.0f) {
                    lucky7_Spotlight[i].angle += 360.0f;
                }
                lucky7_Spotlight[i].x = lucky7_SpotlightCenterX + cosdf(lucky7_Spotlight[i].xRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
                lucky7_Spotlight[i].y = lucky7_SpotlightCenterY + sindf(lucky7_Spotlight[i].yRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
            }
        } else if (lucky7_SpotlightTime < 80) {
            if (lucky7_SpotlightOrbit > 0) {
                lucky7_SpotlightOrbit -= 3;
                if (lucky7_SpotlightOrbit <= 0) {
                    lucky7_SpotlightOrbit = 0;
                }
            }
            lucky7_SpotlightCenterY = lucky7_SpotlightStartY - sindf((lucky7_SpotlightTime - 47) * 2.7272727f) * (lucky7_SpotlightStartY - lucky7_SpotlightEndY);
            if (lucky7_SpotlightTime == 79) {
                lucky7_SpotlightCenterY = lucky7_SpotlightEndY;
            }
            for (i = 0; i < 3; i++) {
                lucky7_Spotlight[i].angle += lucky7_Spotlight[i].speed;
                if (lucky7_Spotlight[i].angle >= 360.0f) {
                    lucky7_Spotlight[i].angle -= 360.0f;
                }
                if (lucky7_Spotlight[i].angle < 0.0f) {
                    lucky7_Spotlight[i].angle += 360.0f;
                }
                lucky7_Spotlight[i].x = lucky7_SpotlightCenterX + cosdf(lucky7_Spotlight[i].xRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
                lucky7_Spotlight[i].y = lucky7_SpotlightCenterY + sindf(lucky7_Spotlight[i].yRate * lucky7_Spotlight[i].angle) * lucky7_SpotlightOrbit;
            }
        } else if (lucky7_SpotlightTime < 90) {
            for (i = 1; i < 3; i++) {
                lucky7_Spotlight[i].active = 0;
            }
            lucky7_Spotlight[0].color = 7;
        } else if (lucky7_SpotlightTime >= 120) {
            lucky7_ShadeHide();
            return 1;
        } else {
            lucky7_Spotlight[0].radius = sindf((lucky7_SpotlightTime - 90) * 3.0f) * 50.0f + 45.0f;
            lucky7_ShadeFront.alpha = 128.0f - sindf((lucky7_SpotlightTime - 90) * 3.0f) * 128.0f;
            lucky7_ShadeBack.alpha = 256.0f - sindf((lucky7_SpotlightTime - 90) * 3.0f) * 256.0f;
        }
    }
    if (lucky7_SpotlightTime == 15) {
        HuAudFXPlay(0x51F);
    }
    if (lucky7_SpotlightTime == 90) {
        HuAudFXFadeOutAll(30);
        HuAudSeqPlay(0x43);
    }
    if (lucky7_SpotlightTime == 100) {
        HuAudFXPlay(0x2A1);
    }
    if (lucky7_ShadeFront.alpha <= 0) {
        lucky7_ShadeFront.alpha = 0;
    }
    HuSprAlphaSet(lucky7_ShadeFront.sprite, 0, lucky7_ShadeFront.alpha);
    if (lucky7_ShadeBack.alpha <= 0) {
        lucky7_ShadeBack.alpha = 0;
    }
    HuSprAlphaSet(lucky7_ShadeBack.sprite, 0, lucky7_ShadeBack.alpha);
    if (lucky7_SpotlightTime < 90) {
        for (i = 0; i < 3; i++) {
            lucky7_CircleErase(lucky7_SpotlightHistory[lucky7_ShadeBuffer].active[i],
                                            lucky7_SpotlightHistory[lucky7_ShadeBuffer].x[i],
                                            lucky7_SpotlightHistory[lucky7_ShadeBuffer].y[i],
                                            lucky7_SpotlightHistory[lucky7_ShadeBuffer].radius[i]);
            lucky7_SpotlightHistory[lucky7_ShadeBuffer].active[i] = lucky7_Spotlight[i].active;
            lucky7_SpotlightHistory[lucky7_ShadeBuffer].x[i] = lucky7_Spotlight[i].x;
            lucky7_SpotlightHistory[lucky7_ShadeBuffer].y[i] = lucky7_Spotlight[i].y;
            lucky7_SpotlightHistory[lucky7_ShadeBuffer].radius[i] = lucky7_Spotlight[i].radius;
        }
    }
    if (lucky7_SpotlightTime < 20) {
        for (i = 0; i < 3; i++) {
            lucky7_CircleDrawColor(lucky7_Spotlight[i].active, lucky7_Spotlight[i].x,
                                            lucky7_Spotlight[i].y, lucky7_Spotlight[i].radius,
                                            lucky7_Spotlight[i].color);
        }
    } else if (lucky7_SpotlightTime < 81) {
        for (i = 0; i < 3; i++) {
            lucky7_CircleDraw(lucky7_Spotlight[i].active, lucky7_Spotlight[i].x,
                                            lucky7_Spotlight[i].y, lucky7_Spotlight[i].color);
        }
    } else {
        lucky7_CircleDrawColor(lucky7_Spotlight[0].active, lucky7_Spotlight[0].x,
                                        lucky7_Spotlight[0].y, lucky7_Spotlight[0].radius,
                                        lucky7_Spotlight[0].color);
    }
    idx = lucky7_ShadeBuffer;
    *lucky7_ShadeFront.win->frames[0] = lucky7_ShadeFront.pixels[idx];
    *lucky7_ShadeBack.win->frames[0] = lucky7_ShadeBack.pixels[idx];
    idx++;
    lucky7_ShadeBuffer = idx % 3;
    lucky7_SpotlightTime++;
    return 0;
}

extern s16 lucky7_SevenTime;
void lucky7_LineDraw(s16 x0, s16 y0, s16 x1, s16 y1);
// Fade in the dark and draw rays for a win on seven; true when done.
s32 lucky7_SevenLightsUpdate(s16 x) {
    s16 i;

    *lucky7_ShadeFront.win->frames[0] = lucky7_ShadeFront.pixels[0];
    if (lucky7_SevenTime++ < 10) {
        lucky7_ShadeFront.alpha = 0;
    } else if (lucky7_SevenTime < 30) {
        lucky7_ShadeFront.alpha = sindf((lucky7_SevenTime - 10) * 4.5f) * 128.0f;
        HuSprAlphaSet(lucky7_ShadeFront.sprite, 0, lucky7_ShadeFront.alpha);
    } else if (lucky7_SevenTime >= 40) {
        if (lucky7_SevenTime < 90) {
            for (i = 0; i < 5; i++) {
                lucky7_LineDraw(x, -100, x + (-40 + lucky7_SevenTime) + i, 240);
                lucky7_LineDraw(x, -100, x + (40 - lucky7_SevenTime) - i, 240);
            }
            lucky7_SevenTime += 4;
        } else {
            return 1;
        }
    }
    return 0;
}

// Hide the two dark images.
void lucky7_ShadeHide(void) {
    HuSprAttrSet(lucky7_ShadeFront.sprite, 0, 0x8000);
    HuSprAttrSet(lucky7_ShadeBack.sprite, 0, 0x8000);
    *lucky7_ShadeFront.win->frames[0] = lucky7_ShadeFront.pixels[0];
    *lucky7_ShadeBack.win->frames[0] = lucky7_ShadeBack.pixels[0];
}

// Make the sprite for one dark image.
s16 lucky7_ShadeSpriteCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sprite;
    s16 group;

    sprite = espFileLoad(arg0);
    group = HuSprGrpCreate(1U, 0U);
    HuSprResSet(group, 0, sprite, 0U);
    HuSprAttrReset(group, 0, 0xFFFF);
    HuSprAttrSet(group, 0, arg1 | 0x1000);
    HuSprPriSet(group, 0, arg2 & 0xFFFF);
    HuSprPosSet(group, 0, 0xA0, 0x78);
    HuSprAlphaSet(group, 0, arg3 & 0xFFFF);
    return group;
}

// Create both dark images and their buffers.
void lucky7_ShadeInit(void) {
    s16 *pal;

    lucky7_ShadeFront.sprite = lucky7_ShadeSpriteCreate(0x64000A, 0, 10, 0x80);
    lucky7_ShadeFront.win = (Lucky7ShadeImage *)HuSprGet(lucky7_ShadeFront.sprite, 0);
    lucky7_ShadeFront.pixels[0] = *lucky7_ShadeFront.win->frames[0];
    pal = (s16 *)lucky7_ShadeFront.win->frames[3];
    lucky7_ShadeFront.pixels[1] = HuMemAllocTag(0x9600, 0x7918);
    lucky7_ShadeFront.pixels[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0x3F;
    pal[2] = 0x7C1;
    pal[3] = 0x7FF;
    pal[4] = -0x7FF;
    pal[5] = -0x7C1;
    pal[6] = -0x3F;
    pal[7] = -2;
    lucky7_ShadeBack.sprite = lucky7_ShadeSpriteCreate(0x64000A, 0, 10, 0x100);
    lucky7_ShadeBack.win = (Lucky7ShadeImage *)HuSprGet(lucky7_ShadeBack.sprite, 0);
    lucky7_ShadeBack.pixels[0] = *lucky7_ShadeBack.win->frames[0];
    pal = (s16 *)lucky7_ShadeBack.win->frames[3];
    lucky7_ShadeBack.pixels[1] = HuMemAllocTag(0x9600, 0x7918);
    lucky7_ShadeBack.pixels[2] = HuMemAllocTag(0x9600, 0x7918);
    pal[0] = 1;
    pal[1] = 0;
}

// Clear the image buffers.
void lucky7_ShadeClear(void) {
    s32 i;
    s32 j;
    u8 *buf;

    for (i = 0; i < 3; i++) {
        buf = lucky7_ShadeFront.pixels[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        buf = lucky7_ShadeBack.pixels[i];
        for (j = 0; j < 0x9600; j++) {
            *buf++ = 0;
        }
    }
}

// Erase a circle drawn earlier.
void lucky7_CircleErase(s16 active, s16 cx, s16 cy, s16 r) {
    s32 y;
    s32 x;
    u8 *p;
    u8 *q;

    if ((active == 0) | (r < 1)) {
        return;
    }
    p = &lucky7_ShadeFront.pixels[lucky7_ShadeBuffer][(cx + r) / 2] + (-1 - r + cy) * 160 + 1;
    q = &lucky7_ShadeBack.pixels[lucky7_ShadeBuffer][(cx + r) / 2] + (-1 - r + cy) * 160 + 1;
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

// Draw a circle in the default colour.
void lucky7_CircleDraw(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    lucky7_CircleDrawColor(arg0, arg1, arg2, 0x2D, (s32)arg3);
}

// Draw a circle in a colour.
void lucky7_CircleDrawColor(s16 active, s16 cx, s16 cy, s16 r, s16 color) {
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
        p = &lucky7_ShadeFront.pixels[lucky7_ShadeBuffer][(cx - r) / 2] + y * 160;
        q = &lucky7_ShadeBack.pixels[lucky7_ShadeBuffer][(cx - r) / 2] + y * 160;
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

// Draw a line.
void lucky7_LineDraw(s16 x0, s16 y0, s16 x1, s16 y1) {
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
                p = &lucky7_ShadeFront.pixels[lucky7_ShadeBuffer][x0 / 2] + y0 * 160;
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
                p = &lucky7_ShadeFront.pixels[lucky7_ShadeBuffer][x0 / 2] + y0 * 160;
                if (x0 & 1) {
                    *p |= 7;
                } else {
                    *p |= 0x70;
                }
            }
        }
    }
}

const Lucky7SpotlightSpeeds lucky7_SpotlightSpeeds = { { { 10, 7 }, { 10, 8 }, { 10, 10 } } };
