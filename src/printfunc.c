// On-screen debug text. Start with print8.

#include "common.h"

#define MAX_STRINGS 512

#define RGBA32_R(color) ((color) >> 24)
#define RGBA32_G(color) (((color) >> 16) & 0xFF)
#define RGBA32_B(color) (((color) >> 8) & 0xFF)
#define RGBA32_A(color) ((color) & 0xFF)
#define FILL_COLOR_RGBA5551(r, g, b, a) ((GPACK_RGBA5551(r, g, b, a) << 16) | GPACK_RGBA5551(r, g, b, a))

typedef struct strline_data {
    /* 0x00 */ u16 color;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 empstrline_next;
    /* 0x08 */ u8 str[64];
} strline_data;

// filled rect behind debug text
typedef struct HuDebugBox {
    u16 active; // active
    s32 left; // left
    s32 top; // top
    s32 right; // right
    s32 bottom; // bottom
    u32 color; // color
} HuDebugBox;

typedef struct HuDebugBorder {
    u8 red; // red
    u8 green; // green
    u8 blue; // blue
    s8 redSpeed; // red speed
    s8 greenSpeed; // green speed
    s8 blueSpeed; // blue speed
    u8 redMax; // red max
    u8 greenMax; // green max
    u8 blueMax; // blue max
    u8 redMin; // red min
    u8 greenMin; // green min
    u8 blueMin; // blue min
} HuDebugBorder;

extern strline_data strline[MAX_STRINGS];
extern u16 strlinecnt;
extern u16 empstrline;
extern s32 fontcolor;
extern u16 pfWinNum;
extern HuDebugBox pfWinData[4];
extern u16 pfBorderF; // screen border enabled
extern HuDebugBorder pfBorderColor;
extern u16 pfFontColorCur;         // palette currently loaded for the font texture
extern u8 D_8009F730_main[];        // 64x64 CI4 font texture, 8x8 glyphs starting at ' '
extern u16 D_800A0330_main[16][16]; // font palettes

// Reset the debug text: clear all strings, window rectangles and settings.
void pfInit(void) {
    s32 i;

    fontcolor = 15;
    empstrline = 0;

    // null every string by setting the first byte to 0
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].str[0] = '\0';
    }

    pfClsScr();

    pfWinNum = 0;
    for (i = 0; i < 4; i++) {
        pfWinData[i].active = 0;
    }
    pfBorderF = 0;
}

// Remove all queued debug strings.
void pfClsScr(void) {
    s32 i;

    empstrline = 0;
    strlinecnt = 0;
    for (i = 0; i < MAX_STRINGS; i++) {
        strline[i].empstrline_next = i + 1;
        if (strline[i].str[0] != 0) {
            strline[i].str[0] = 0;
        }
    }
}

// Remove one string that print8 returned the number of.
void pfKill(s16 strNum) {
    strline_data *line;

    if ((strline[strNum].str[0] != '\0') && (strlinecnt != 0)) {
        strlinecnt -= 1;
        strline[strNum].str[0] = '\0';
        strline[strNum].empstrline_next = empstrline;
        empstrline = strNum;
    }
}

// unsure if this should be char* src or u8* src
s32 print8(u16 x, u16 y, char *src) {
    u8 *dst;
    strline_data *strLine;
    s16 prevStrIndex;

    strLine = &strline[empstrline];
    if (strlinecnt < MAX_STRINGS) {
        strlinecnt += 1;
        prevStrIndex = empstrline;
        empstrline = strLine->empstrline_next;
        strLine->color = fontcolor;
        strLine->x = x;
        strLine->y = y;
        dst = strLine->str;
        while (*(u8 *)src != '\0') {
            *dst++ = *(u8 *)src++;
        }
        *dst = '\0';
        return prevStrIndex;
    } else {
        return -1;
    }
}

// printWin?
// Open one of the 4 debug boxes (filled rectangle with an RGBA32 color). Returns its number, or -1.
s16 pfWinOpen(s32 left, s32 top, s32 right, s32 bottom, s32 color) {
    HuDebugBox *win;
    s32 i;

    if (pfWinNum >= 4) {
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (pfWinData[i].active == 0) {
            break;
        }
    }
    win = &pfWinData[i];
    win->active = 1;
    win->left = left;
    win->top = top;
    win->right = right;
    win->bottom = bottom;
    win->color = color;
    pfWinNum++;
    return i;
}

// Close one debug box.
void pfWinClose(s16 winNum) {
    if (pfWinNum != 0) {
        pfWinData[winNum].active = 0;
        pfWinNum -= 1;
    }
}

// Close all debug boxes.
void pfWinCloseAll(void) {
    s32 i;

    pfWinNum = 0;
    for (i = 0; i < 4; i++) {
        pfWinData[i].active = 0;
    }
}

// Show a border around the screen in a steady color.
void pfBorderOn(s8 r, s8 g, s8 b) {
    pfBorderColor.red = r;
    pfBorderColor.green = g;
    pfBorderColor.blue = b;
    pfBorderColor.redSpeed = pfBorderColor.greenSpeed = pfBorderColor.blueSpeed = 0;
    pfBorderF = 1;
}

// Make the border color pulse: speed, upper and lower limit for each of red, green and blue.
void pfBorderBlinkSet(s8 rSpeed, s8 gSpeed, s8 bSpeed, s8 rMax, u8 gMax, u8 bMax, u8 rMin, u8 gMin, u8 bMin) {
    pfBorderColor.redSpeed = rSpeed;
    pfBorderColor.greenSpeed = gSpeed;
    pfBorderColor.blueSpeed = bSpeed;
    pfBorderColor.redMax = rMax;
    pfBorderColor.greenMax = gMax;
    pfBorderColor.blueMax = bMax;
    pfBorderColor.redMin = rMin;
    pfBorderColor.greenMin = gMin;
    pfBorderColor.blueMin = bMin;
}

// Stop the border color pulsing.
void pfBorderBlinkOff(void) {
    pfBorderColor.redSpeed = pfBorderColor.greenSpeed = pfBorderColor.blueSpeed = 0;
}

// Hide the border.
void pfBorderOff(void) {
    pfBorderF = 0;
}

// Replace the text of an already printed string.
void pfStrReplace(s16 strNum, u8 *src) {
    u8 *dst;

    if ((u32)strline[strNum].str != 0) {
        dst = strline[strNum].str;
        while (*src != '\0') {
            *dst++ = *src++;
        }
        *dst = '\0';
    }
}

// Add the display list for the debug text layer: the window rectangles, the color-cycling frame
// and every queued string. Returns the new end of the list.
Gfx *pfDrawFonts(Gfx *gfx) {
    u16 count;
    s32 i;
    u16 pal;
    u16 color;
    u16 x;
    u16 y;
    u8 *str;
    u8 c;
    s8 speed;

    count = strlinecnt;

    if (pfWinNum != 0) {
        gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
        gDPPipeSync(gfx++);
        gDPSetTextureLOD(gfx++, G_TL_LOD);
        gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        for (i = 0; i < 4; i++) {
            if (pfWinData[i].active != 0) {
                if (RGBA32_A(pfWinData[i].color) == 0xFF) {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_FILL);
                    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
                    gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(RGBA32_R(pfWinData[i].color),
                                                               RGBA32_G(pfWinData[i].color),
                                                               RGBA32_B(pfWinData[i].color),
                                                               RGBA32_A(pfWinData[i].color)));
                } else {
                    gDPPipeSync(gfx++);
                    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
                    gDPSetCombineMode(gfx++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
                    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
                    gDPSetPrimColor(gfx++, 0, 0, RGBA32_R(pfWinData[i].color),
                                    RGBA32_G(pfWinData[i].color), RGBA32_B(pfWinData[i].color),
                                    RGBA32_A(pfWinData[i].color));
                }
                gDPFillRectangle(gfx++, pfWinData[i].left, pfWinData[i].top,
                                 pfWinData[i].right, pfWinData[i].bottom);
            }
        }
    }

    if (pfBorderF != 0) {
        if (pfBorderColor.redSpeed != 0) {
            speed = pfBorderColor.redSpeed;
            if (speed < 0) {
                if (pfBorderColor.red + speed >= pfBorderColor.redMin) {
                    pfBorderColor.red += speed;
                } else {
                    pfBorderColor.red = pfBorderColor.redMin;
                    pfBorderColor.redSpeed = -pfBorderColor.redSpeed;
                }
            } else {
                if (pfBorderColor.red + speed <= pfBorderColor.redMax) {
                    pfBorderColor.red += speed;
                } else {
                    pfBorderColor.red = pfBorderColor.redMax;
                    pfBorderColor.redSpeed = -pfBorderColor.redSpeed;
                }
            }
        }
        if (pfBorderColor.greenSpeed != 0) {
            speed = pfBorderColor.greenSpeed;
            if (speed < 0) {
                if (pfBorderColor.green + speed >= pfBorderColor.greenMin) {
                    pfBorderColor.green += speed;
                } else {
                    pfBorderColor.green = pfBorderColor.greenMin;
                    pfBorderColor.greenSpeed = -pfBorderColor.greenSpeed;
                }
            } else {
                if (pfBorderColor.green + speed <= pfBorderColor.greenMax) {
                    pfBorderColor.green += speed;
                } else {
                    pfBorderColor.green = pfBorderColor.greenMax;
                    pfBorderColor.greenSpeed = -pfBorderColor.greenSpeed;
                }
            }
        }
        if (pfBorderColor.blueSpeed != 0) {
            speed = pfBorderColor.blueSpeed;
            if (speed < 0) {
                if (pfBorderColor.blue + speed >= pfBorderColor.blueMin) {
                    pfBorderColor.blue += speed;
                } else {
                    pfBorderColor.blue = pfBorderColor.blueMin;
                    pfBorderColor.blueSpeed = -pfBorderColor.blueSpeed;
                }
            } else {
                if (pfBorderColor.blue + speed <= pfBorderColor.blueMax) {
                    pfBorderColor.blue += speed;
                } else {
                    pfBorderColor.blue = pfBorderColor.blueMax;
                    pfBorderColor.blueSpeed = -pfBorderColor.blueSpeed;
                }
            }
        }
        gDPPipeSync(gfx++);
        gDPSetCycleType(gfx++, G_CYC_FILL);
        gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetFillColor(gfx++, FILL_COLOR_RGBA5551(pfBorderColor.red, pfBorderColor.green,
                                                   pfBorderColor.blue, 1));
        gDPFillRectangle(gfx++, 24, 16, 296, 16);
        gDPFillRectangle(gfx++, 24, 224, 296, 224);
        gDPFillRectangle(gfx++, 24, 16, 24, 224);
        gDPFillRectangle(gfx++, 296, 16, 296, 224);
    }

    gDPSetScissor(gfx++, G_SC_NON_INTERLACE, 0, 0, 319, 339);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_COPY);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetTextureLOD(gfx++, G_TL_LOD);
    gDPSetRenderMode(gfx++, G_RM_NOOP, G_RM_NOOP2);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPSetBlendColor(gfx++, 0xFF, 0xFF, 0xFF, 0xFF);
    gDPLoadTextureBlock_4b(gfx++, D_8009F730_main, G_IM_FMT_CI, 64, 64, pfFontColorCur,
                           G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOMASK,
                           G_TX_NOLOD, G_TX_NOLOD);
    gDPSetBlendColor(gfx++, 0, 0, 0, 1);
    for (pal = 0; pal < 16; pal++) {
        gDPLoadTLUT_pal16(gfx++, pal, D_800A0330_main[pal]);
    }

    for (i = 0; i < MAX_STRINGS; i++) {
        if (strline[i].str[0] != '\0') {
            str = strline[i].str;
            color = strline[i].color;
            x = strline[i].x;
            y = strline[i].y;
            if (color != pfFontColorCur) {
                pfFontColorCur = color;
                gDPTileSync(gfx++);
                gDPSetTile(gfx++, G_IM_FMT_CI, G_IM_SIZ_4b, 4, 0, G_TX_RENDERTILE, color, 0, 0, 0, 0, 0, 0);
            }
            for (; *str != '\0'; str++) {
                if (*str >= ' ') {
                    c = *str - ' ';
                    gSPTextureRectangle(gfx++, x << 2, y << 2, (x + 7) << 2, (y + 7) << 2, G_TX_RENDERTILE,
                                        ((c % 8) * 8) << 5, ((c / 8) * 8) << 5, 4 << 10, 1 << 10);
                    x += 8;
                    if (x >= 320) {
                        x = 0;
                        y += 8;
                    }
                }
            }
            if (--count == 0) {
                break;
            }
        }
    }

    gDPPipeSync(gfx++);
    gSPTexture(gfx++, 0, 0, 0, G_TX_RENDERTILE, G_OFF);
    gDPSetCombineMode(gfx++, G_CC_SHADE, G_CC_SHADE);
    gDPSetRenderMode(gfx++, G_RM_ZB_OPA_SURF, G_RM_ZB_OPA_SURF2);
    gDPSetTextureLUT(gfx++, G_TT_NONE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    return gfx;
}
