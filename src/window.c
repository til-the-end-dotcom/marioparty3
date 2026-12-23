// Text windows (message boxes).
// HuWinData holds 16 TextWindow slots. Slots 0 and 1 are the head and tail of a linked
// list (prev, next), so callers get ids 2 to 15. listPri == -1 means free.
// HuWinProc is the process that prints and updates every window each frame.
//
// State (stat): 0 done, 1 printing, 2 waiting for a button at a 0xFF code, 5 choosing,
// 6 page full, waiting for a button (the page is cleared when it is pressed).
//
// Text control codes read by HuWinMesProc:
//   0 end, 1-8 color, 10 new line, 11 new page, 12/13 start and end of a choice, 14 tab,
//   15/0x16 outline on and off, 0x10/0x1A/0x20 spaces, 0x11-0x15 insert string 0 to 4,
//   0x17 short line, 0x18 skip the next byte, 0x19 default color, 0x21-0x2F icons, 0xFF wait for a
//        button.
//
// Flag bits (attr): 1 choice cannot be canceled, 2 input comes from the scripted queue,
// 4 a new page is printed over the old text instead of clearing it, 8 hidden, 0x10 ignore the
// button while in state 2 (not when the page is full), 0x20 quiet, 0x40 keep updating while paused,
// 0x80 bold, 0x100 text buffer already flipped this frame, 0x200 a button was accepted,
// 0x400 frozen, 0x4000 window is shown, 0x20000 outlined text, 0x40000 do not wait when a line
// break fills the page, 0x80000 fixed width.
//
// Sprite group members (sprSlots): 0 background, 1 text, 2 choice cursor, 3 "next" arrow,
// 4-11 added images, 12-21 icons in the text. Entries 22 to 27 of the array are cursor
// animation state, not sprites.

#include "game/window.h"
#include "game/sprite.h"
#include "common.h"
#include "malloc.h"
#include "stdarg.h"

extern TextWindow *HuWinData;
extern u8 HuWinInitF;
extern u8 gLanguageIndex;
extern u8 HuWinCharMarkTbl[];
extern u8 *HuWinCharTbls[];
extern s16 HuWinIconSprTbl[12];
extern s8 HuWinMesMaxWidthLo;
extern s16 HuWinNextArrowSprRes;
extern u8 HuWinSizeBreakIgnoreF;
extern void *HuWinTextSprData;
extern Process *HuWinUpdateProc;
extern u8 HuWinComKeyWriteIdx;
extern void *HuWinFontData;
extern void *HuWinBGSprData;
extern u8 HuWinInsertMesSizeTbl[5];
extern u8 HuWinTabWidth;
extern u8 HuWinComKeyReadIdx;
extern s16 HuWinPri;
extern s32 HuWinPortraitTbl[];
extern u8 HuWinMesMeasureF;
extern u16 HuWinMesMaxWidth;
extern u16 HuWinMesMaxHeight;
extern u8 HuWinInsertMesSizeTbl[5];
extern u8 HuWinTabWidth;
s32 HuWinCursorMove(TextWindow *, s32);
extern s32 HuWinCursorAdvanceLast;
extern u8 HuWinCharWidthTbl[];
s32 HuWinNewLine(TextWindow *window);
void *HuWinBufferGet(s16);
void HuWinCursorReset(TextWindow *);
void HuWinStrStripBreaks(u8 *src, u8 *dst);
void HuWinComKeyAdd(s16, s16, s16, s16, s16);
void HuWinBufferCopy(TextWindow *);
void HuWinPageClear(TextWindow *);
s32 HuWinCursorAdvance(TextWindow *);
s32 HuWinNewLineHalf(TextWindow *);
void HuWinArrowDispOn(s16);
s32 HuWinIconAdd(s16, s16);
void HuWinCharDraw(s16, u8, u8, s16, s16);

s16 HuWinSprIdGet(s16, s16);
void HuWinScaleSet(s16, f32, f32);
void HuWinPortraitWipe(s16, s32);

// Start the window system: slot table, language strings, fonts and the update process.
void HuWinInit(void) {
    Process *process;
    void *data;
    s16 i;

    if (HuWinInitF == 0) {
        HuWinData = HuMemMemoryAllocTemp(sizeof(TextWindow) * WINDOWS_MAX);

        for (i = 0; i < WINDOWS_MAX; i++) {
            HuWinData[i].listPri = -1;
        }

        HuWinData[0].prev = -1;
        HuWinData[0].next = 1;
        HuWinData[0].listPri = 0;
        HuWinData[1].prev = 0;
        HuWinData[1].next = -1;
        HuWinData[1].listPri = -0x218;
        HuWinComKeyReadIdx = 0;
        HuWinComKeyWriteIdx = 0;
        HuWinPri = 0x2710;
        gLanguageIndex = GwCommon.languageIndex;

        if (gLanguageIndex >= LANGUAGE_MAX || gLanguageIndex == LANGUAGE_NONE) {
            gLanguageIndex = LANGUAGE_ENGLISH;
        }
        if (gLanguageIndex == LANGUAGE_JAPANESE) {
            HuWinFontData = DataReadTemp(0x0000002B);
            HuStrReload((u32)strings_japanese_ROM_START);
        } else {
            HuWinFontData = DataReadTemp(0x0000002C);
            switch (gLanguageIndex) {
                case LANGUAGE_ENGLISH:
                    HuStrReload((u32)strings_english_ROM_START);
                    break;
                case LANGUAGE_FRENCH:
                    HuStrReload((u32)strings_french_ROM_START);
                    break;
                case LANGUAGE_GERMAN:
                    HuStrReload((u32)strings_german_ROM_START);
                    break;
                case LANGUAGE_SPANISH:
                    HuStrReload((u32)strings_spanish_ROM_START);
                    break;
                case LANGUAGE_ITALIAN:
                    HuStrReload((u32)strings_italian_ROM_START);
                    break;
            }
        }

        process = omAddPrcObj(HuWinProc, 0x1001, 0x800, 0);
        HuWinUpdateProc = process;
        omPrcSetStatBit(process, 0xA0);

        HuWinInitF = 1;
        HuWinPauseF = 0;
        HuWinBGSprData = DataReadTemp(0x00000029);
        HuWinTextSprData = DataReadTemp(0x0000002A);

        for (i = 0; i < ARRAY_COUNT(HuWinIconSprTbl); i++) {
            HuWinIconSprTbl[i] = -1;
        }

        data = DataRead(0x00000033);
        HuWinNextArrowSprRes = HuSprResRead(data);
        DataClose(data);

        for (i = 0; i < ARRAY_COUNT(HuWinInsertMesSizeTbl); i++) {
            HuWinInsertMesSizeTbl[i] = 0;
        }

        HuWinTabWidth = 0xC;
        HuWinSizeBreakIgnoreF = 0;
    }
}

extern u8 HuWinBGColDefault[];
extern u8 HuWinDefaultData[];
void HuWinFrameRound(u8 *buf, s32 w, s32 h);
void HuWinFrameDraw(u8 *buf, s16 w, s16 h);

// Open a window and return its id, or -1 if all slots are in use.
// flags: 1 no border, 2 center on screen, 4 do not clamp to the screen, 8 no background,
// 0x10 rounded corners.
s16 HuWinCreate(s16 x, s16 y, s16 w, s16 h, s32 unused, s16 flags) {
    TextWindow *window;
    HuSprite *sprite;
    s16 winId;
    s16 i;
    s16 grp;
    s32 size;
    s32 ww;
    s32 hh;

    for (winId = 2; winId < 16; winId++) {
        if (HuWinData[winId].listPri == -1) {
            break;
        }
    }
    if (winId == 16) {
        return -1;
    }
    if (w & 1) {
        w++;
    }
    window = &HuWinData[winId];
    window->next = 1;
    window->prev = HuWinData[1].prev;
    window->listPri = 0x7D00;
    HuWinData[HuWinData[1].prev].next = winId;
    HuWinData[1].prev = winId;
    window->w = w;
    window->h = h;
    if (flags & 2) {
        window->x = (320 - w) / 2;
        window->y = (240 - h) / 2;
    } else if (!(flags & 4)) {
        if (x + w > 0x128) {
            window->x = 0x128 - w;
        } else {
            window->x = x;
        }
        if (y + h > 0xE0) {
            window->y = 0xE0 - h;
        } else {
            window->y = y;
        }
    } else {
        window->x = x;
        window->y = y;
    }
    window->bufW = (w + 15) & 0xFFF0;
    window->bufH = h + 16;
    window->scaleX = window->scaleY = 1.0f;
    window->textX = window->textY = window->cursorX = window->cursorY = 4;
    window->textW = w - 8;
    window->textH = h - 8;
    window->stat = 0;
    window->color = 7;
    window->defaultColor = 7;
    window->outlineColor = 0;
    window->speed = window->charTime = 1;
    window->charW = 10;
    window->charH = 12;
    window->spaceX = 0;
    window->spaceY = 2;
    window->arrowX = window->w - window->charW - 4;
    window->arrowY = window->h - window->charH;
    window->centerX = window->centerY = 0;
    window->bgR = HuWinBGColDefault[0];
    window->bgG = HuWinBGColDefault[1];
    window->bgB = HuWinBGColDefault[2];
    window->padMask = 15;
    window->choiceNo = window->choiceStart = 0;
    window->attr = 0;
    window->mesBuf = NULL;
    window->advanceBtn = 0;
    window->insertNo = -1;
    window->tabWidth = 12;
    for (i = 0; i < 5; i++) {
        window->insertMes[i] = NULL;
        window->insertColors[i] = -1;
    }
    window->textPixels[0] = NULL;
    window->cursorSprRes = -1;
    window->bufNo = 0;
    for (i = 0; i < 0x16; i++) {
        window->sprSlots[i] = (i < 3) ? 0 : -1;
    }
    window->sprSlots[0x16] = 0;
    window->bgSprRes = HuSprResRead(HuWinBGSprData);
    window->textSprRes = HuSprResRead(HuWinTextSprData);
    window->sprGrp = grp = HuSprGrpCreate(0x16, 5);
    HuSprAlphaSet(grp, 0, 0x100);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1009000);
    HuSprResSet(grp, 0, window->bgSprRes, 0);
    HuSprAnmModeSet(grp, 0, 0);
    HuSprParentSet(grp, 0, -1);
    HuSprPosSet(grp, 0, window->x, window->y);
    HuSprColorSet(window->sprGrp, 0, 0x40, 0x20, 0xB0);
    sprite = HuSprGet(grp, 0);
    if (!(flags & 8)) {
        sprite->res->images[0].width = w;
        sprite->res->images[0].height = h;
        HuMemFree(sprite->res->images[0].pixels);
        ww = w;
        hh = h;
        size = ww * hh / 2;
        sprite->res->images[0].pixels = window->bgPixels = HuMemAlloc(size);
        memset(window->bgPixels, 0xFF, size);
        if (!(flags & 1)) {
            if (flags & 0x10) {
                HuWinFrameRound(window->bgPixels, ww, hh);
            } else {
                HuWinFrameDraw(window->bgPixels, w, h);
            }
        }
        HuSprAlphaSet(grp, 0, 100);
        HuSprAttrReset(grp, 0, 0x8000);
        HuSprAnmModeSet(grp, 0, 0);
    } else {
        HuSprAlphaSet(grp, 0, 0);
        HuSprAttrSet(grp, 0, 0x8000);
        HuSprAnmModeSet(grp, 0, 0);
    }
    HuSprAlphaSet(grp, 1, 0x100);
    HuSprAttrReset(grp, 1, 0xFFFF);
    HuSprAttrSet(grp, 1, 0x1009000);
    HuSprResSet(grp, 1, window->textSprRes, 0);
    HuSprAnmModeSet(grp, 1, 0);
    HuSprPosSet(grp, 1, 0, 0);
    HuSprParentSet(grp, 1, 0);
    bcopy(HuWinDefaultData, window, 0x20);
    for (i = 0; i < 0x16; i++) {
        HuSprPriSet(grp, i, HuWinPri);
    }
    HuSprPriSet(grp, 2, HuWinPri - 1);
    window->prio = HuWinPri;
    HuWinPri -= 0x20;
    window->sfxId = 0x138;
    return winId;
}


extern u8 HuWinFrameEdgePixTbl[];

// Draw the border and corners into a 4-bit background image.
void HuWinFrameDraw(u8 *buf, s16 w, s16 h) {
    s16 stride = w / 2;
    s16 i;
    s16 j;
    s16 x;
    u8 a;
    u8 b;

    for (x = 0; x < stride; x++) {
        *(buf + x) = 0x44;
        *(buf + stride + x) = 0x77;
        *(buf + (h - 2) * stride + x) = 0x77;
        *(buf + (h - 1) * stride + x) = 0x44;
    }
    for (i = 0; i < h; i++) {
        *(buf + stride * i) = 0x47;
        *(buf + stride * i + stride - 1) = 0x74;
    }
    for (i = 0; i < 4; i++) {
        j = i * 2;
        buf[i * stride] = HuWinFrameEdgePixTbl[j];
        buf[i * stride + 1] = HuWinFrameEdgePixTbl[j + 1];
        buf[(h - i - 1) * stride] = HuWinFrameEdgePixTbl[j];
        buf[(h - i - 1) * stride + 1] = HuWinFrameEdgePixTbl[j + 1];
        a = (HuWinFrameEdgePixTbl[j] >> 4) | (HuWinFrameEdgePixTbl[j] << 4);
        b = (HuWinFrameEdgePixTbl[j + 1] >> 4) | (HuWinFrameEdgePixTbl[j + 1] << 4);
        buf[i * stride + stride - 2] = b;
        buf[i * stride + stride - 1] = a;
        buf[(h - i - 1) * stride + stride - 2] = b;
        buf[(h - i - 1) * stride + stride - 1] = a;
    }
}

// Round the corners of a 4-bit background image.
void HuWinFrameRound(u8 *buf, s32 width, s32 height) {
    s16 w = width;
    s16 h = height;
    s16 radius;
    s16 stride;
    s16 i;
    s16 j;
    s16 x;
    u8 *botLeft;
    u8 *topRight;
    u8 *botRight;
    u8 pix0;
    u8 pix1;
    u8 pix2;
    u8 pix3;

    radius = (w > h) ? h / 2 : w / 2;
    stride = w / 2;
    for (i = 0; i < radius; i++) {
        for (j = 0; j < radius - i; j++) {
            pix0 = *(buf + i * stride + j / 2);
            *(buf + i * stride + j / 2) = (j & 1) ? (pix0 & 0xF0) : (pix0 & 0xF);
            botLeft = buf + (h - i - 1) * stride + j / 2;
            pix1 = *botLeft;
            *botLeft = (j & 1) ? (pix1 & 0xF0) : (pix1 & 0xF);
            x = stride * 2 - j - 1;
            topRight = buf + i * stride + x / 2;
            pix2 = *topRight;
            *topRight = (x & 1) ? (pix2 & 0xF0) : (pix2 & 0xF);
            botRight = buf + (h - i - 1) * stride + x / 2;
            pix3 = *botRight;
            *botRight = (x & 1) ? (pix3 & 0xF0) : (pix3 & 0xF);
        }
    }
}

s16 HuWinMesWidthGet(s32 mess);
void HuWinArrowDispOff(s16 win);

// Start printing a message (an id or a pointer) in a window.
// x or y of -2 centers the text on that axis, other negative values keep the current start.
void HuWinMesSet(s16 win, s32 mess, s16 x, s16 y) {
    TextWindow *window = &HuWinData[win];
    s16 width;

    if (window->mesBuf != NULL && window->mesFreeF != 0) {
        HuStrFree(window->mesBuf);
    }
    if (window->stat == 2) {
        HuWinArrowDispOff(win);
    }
    window->timer = 1;
    if ((u32)mess > 0x80000000) {
        window->mesFreeF = 0;
        window->mesPtr = (u8 *)mess;
    } else {
        window->mesFreeF = 1;
        window->mesPtr = window->mesBuf = HuStrRead(mess);
    }
    if (x >= 0) {
        window->cursorX = x;
    } else if (x == -2) {
        if (window->attr & 0x40000) {
            HuWinSizeIgnoreBreaks2();
        }
        width = HuWinMesWidthGet((s32)window->mesPtr);
        HuWinSizeBreakIgnoreF = 0;
        window->cursorX = (window->w - width) / 2;
        window->attr |= 0x800;
    }
    if (y >= 0) {
        window->cursorY = y;
    } else if (y == -2) {
        window->cursorY = (window->h - 0xC) / 2;
        window->attr |= 0x1000;
    }
    window->stat = 1;
    window->choiceNum = 0;
}

// Length of a string.
s16 HuWinStrLen(u8 *str) {
    s32 len;

    for (len = 0; *str != 0; len++) {
        str++;
    }
    return len;
}

// Pixel width of a message.
s16 HuWinMesWidthGet(s32 mess) {
    s16 size[4];

    HuWinMesMaxSizeGet(1, size, mess);
    return size[0];
}

// Clear then set window flags. Setting 0x20 also sets the advance sound to 0.
void HuWinAttrChange(s16 winId, s32 clearBits, s32 setBits) {
    TextWindow *window = &HuWinData[winId];

    window->attr = setBits | (window->attr & ~clearBits);
    if (setBits & 0x20) {
        window->sfxId = 0;
    }
}

// Read the window flags.
s32 HuWinAttrGet(s16 winId) {
    return (s32)HuWinData[winId].attr;
}

// Set one of the five strings that codes 0x11 to 0x15 insert.
void HuWinInsertMesSet(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &HuWinData[winId];

    if (window->insertMes[slot] != 0) {
        if (window->insertFreeF[slot] != 0) {
            HuStrFree(window->insertMes[slot]);
        }
    }
    // pointer check
    if (0x80000000 < mess) {
        window->insertFreeF[slot] = 0;
        window->insertMes[slot] = (char *)mess;
    } else {
        window->insertFreeF[slot] = 1;
        window->insertMes[slot] = HuStrRead(mess);
    }
    window->insertColors[slot] = -1;
}

// Add an image to a window at x, y. Returns its sprite slot (4 to 11), or -1.
s16 HuWinSprAdd(s16 winId, u32 dataId, s16 x, s16 y, s16 bank) {
    TextWindow *window = &HuWinData[winId];
    s16 fileId;
    void *data;
    s16 i;

    for (i = 4; i < 0xC; i++) {
        if (window->sprSlots[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0xC) {
        return -1;
    }

    data = DataRead(dataId);
    fileId = HuSprResRead(data);
    window->sprSlots[i] = fileId;
    HuMemMemoryFreePerm(data);
    HuSprResSet(window->sprGrp, i, fileId, bank);
    HuSprPosSet(window->sprGrp, i, x, y);
    HuSprParentSet(window->sprGrp, i, 0);
    return i;
}

// Remove an added image.
void HuWinSprKill(s16 winId, s16 slot) {
    HuSprKill(HuWinSprIdGet(winId, slot));
    HuWinData[winId].sprSlots[slot] = -1;
}

// Add an image that is also a choice.
s16 HuWinChoiceSprAdd(s16 winId, u32 dataId, s16 x, s16 y, s16 bank) {
    TextWindow *window = &HuWinData[winId];
    s16 slot = HuWinSprAdd(winId, dataId, x, y, bank);
    HuWinChoice *choice = &window->choices[window->choiceNum];

    choice->x = x;
    choice->y = y;
    choice->w = 0;
    choice->h = 0;
    choice->stat = 1;
    window->choiceNum++;
    return slot;
}

// Get the window structure for an id.
TextWindow *HuWinGet(s16 winId) {
    return &HuWinData[winId];
}

// Sprite file id held in a slot of the window.
s16 HuWinSprIdGet(s16 winId, s16 slot) {
    TextWindow *window = &HuWinData[winId];

    return window->sprSlots[slot];
}

// Move a window.
void HuWinPosSet(s16 winId, s16 x, s16 y) {
    TextWindow *window;

    window = &HuWinData[winId];

    HuSprPosSet(window->sprGrp, 0, x, y);
    window->x = x;
    window->y = y;
}

// Scale the whole window.
void HuWinScaleSet(s16 winId, f32 x, f32 y) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    window->scaleX = x;
    window->scaleY = y;
    for (i = 0; i < 22; i++) {
        HuSprScaleSet(window->sprGrp, i, x, y);
    }
}

// Scale the window but not the added images (slots 4 to 11).
void HuWinFrameScaleSet(s16 winId, f32 x, f32 y) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    window->scaleX = x;
    window->scaleY = y;
    for (i = 0; i < 4; i++) {
        HuSprScaleSet(window->sprGrp, i, x, y);
    }
    for (i = 12; i < 22; i++) {
        HuSprScaleSet(window->sprGrp, i, x, y);
    }
}

// Set the center point that the window scales and turns around.
void HuWinCenterPointSet(s16 winId, s16 x, s16 y) {
    TextWindow *window = &HuWinData[winId];
    HuSprite *sprite;
    s16 i;

    window->centerX = x;
    window->centerY = y;
    sprite = HuSprGet(window->sprGrp, 0);
    sprite->res->images->centerX = x;
    sprite->res->images->centerY = y;
    sprite = HuSprGet(window->sprGrp, 1);
    for (i = 0; i < sprite->res->animNum; i++) {
        sprite->res->images[i].centerX = x;
        sprite->res->images[i].centerY = y;
    }
}

// Rotate the window background.
void HuWinZRotSet(s16 winId, f32 degrees) {
    TextWindow *window;

    window = &HuWinData[winId];
    HuSprZRotSet(window->sprGrp, 0, degrees);
}

// Set the text speed: frames per character. 0 prints at once.
void HuWinMesSpeedSet(s16 winId, s32 speed) {
    TextWindow *window = &HuWinData[winId];

    window->speed = speed;
    window->charTime = speed;
}

// Set the draw priority of the window.
void HuWinPriSet(s16 winId, s32 priority) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    window->prio = priority;
    for (i = 0; i < 22; i++) {
        HuSprPriSet(window->sprGrp, i, priority);
    }
    if (window->cursorSprRes != -1) {
        HuSprPriSet(window->sprGrp, 2, priority - 1);
    }
}

// Set the background opacity. 0 hides it.
void HuWinBGTPLvlSet(s16 winId, s16 alpha) {
    TextWindow *window;

    window = &HuWinData[winId];

    if (alpha == 0) {
        HuSprAttrSet(window->sprGrp, 0, 0x8000);
    } else {
        HuSprAttrReset(window->sprGrp, 0, 0x8000);
    }
    HuSprAlphaSet(window->sprGrp, 0, alpha & 0xFFFF);
}

// Set the opacity of the text and its icons.
void HuWinMesTPLvlSet(s16 winId, s32 alpha) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    HuSprAlphaSet(window->sprGrp, 1, alpha);
    for (i = 12; i < 22; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprAlphaSet(window->sprGrp, i, alpha);
        }
    }
}

// Set the text color, current and default.
void HuWinMesColSet(s16 winId, s32 color) {
    TextWindow *window = &HuWinData[winId];

    window->color = color;
    window->defaultColor = color;
}

// Change one text palette color (palette entry color + 1).
void HuWinMesPalSet(s16 winId, u8 color, u8 r, u8 g, u8 b) {
    TextWindow *window = &HuWinData[winId];
    HuSprite *sprite = HuSprGet(window->sprGrp, 1);
    void *buf;

    window->palette[color + 1] = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    buf = HuMemAlloc(0x20);
    bcopy(window->palette, buf, 0x20);
    HuMemDelayedFree(sprite->res->palette);
    sprite->res->palette = buf;
}

// Change the first text palette color.
void HuWinMesPalFirstSet(s16 winId, s32 r, s32 g, s32 b) {
    HuWinMesPalSet(winId, 0, r & 0xFF, g & 0xFF, b & 0xFF);
}

// Print as much of the message as the text speed allows this frame.
// Returns 0 once the message has ended.
s32 HuWinMesProc(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    HuWinChoice *choice;
    u8 *p;
    s16 skipColor = 0;
    s16 x;
    s16 w;
    u8 c;

    if ((u8)window->speed == 0xFF) {
        return 1;
    }
    while (window->timer >= (u8)window->charTime) {
        while (*window->mesPtr < 0x21) {
            if (*window->mesPtr == 0) {
                if (window->insertNo >= 0) {
                    if (window->insertColors[window->insertNo] != -1) {
                        window->color = window->insertColors[5];
                    }
                    window->insertNo = -1;
                    window->mesPtr = window->mesReturnPtr;
                    continue;
                }
                if (window->mesFreeF != 0) {
                    HuStrFree(window->mesBuf);
                }
                window->mesBuf = NULL;
                window->stat = 0;
                return 0;
            }
            if (*window->mesPtr < 9) {
                if (window->insertNo == -1 && skipColor != 0) {
                    skipColor--;
                } else {
                    window->color = *window->mesPtr - 1;
                    skipColor = 0;
                    if (window->insertNo != -1) {
                        skipColor = (window->mesPtr[1] == 0) * 2;
                    }
                }
            }
            if (*window->mesPtr >= 0x11 && *window->mesPtr <= 0x15) {
                window->insertNo = *window->mesPtr - 0x11;
                if (window->insertMes[window->insertNo] != NULL) {
                    window->mesPtr++;
                    window->mesReturnPtr = window->mesPtr;
                    window->mesPtr = window->insertMes[window->insertNo];
                    if (window->insertColors[window->insertNo] != -1) {
                        window->insertColors[5] = window->color;
                        window->color = window->insertColors[window->insertNo];
                    }
                    continue;
                }
                window->insertNo = -1;
            }
            if (window->attr & 4) {
                p = window->mesPtr;
                if (*p == 0x10 || *p == 0x20 || *p == 0x1A) {
                    if (*window->mesPtr == 0x1A) {
                        *window->mesPtr = 0x60;
                    } else {
                        *window->mesPtr = 0x40;
                    }
                    break;
                }
            }
            switch (*window->mesPtr) {
            case 0x10:
            case 0x1A:
            case 0x20:
                if (gLanguageIndex == 1 || *window->mesPtr == 0x1A || (window->attr & 0x80000)) {
                    window->lastCharW = 10;
                } else {
                    window->lastCharW = 4;
                }
                window->mesPtr++;
                if (HuWinCursorAdvance(window) == 0) {
                    window->stat = 6;
                    HuWinArrowDispOn(winId);
                    return 1;
                }
                continue;
            case 10:
                if (!(window->attr & 0x40000) && HuWinNewLine(window) == 0 && window->mesPtr[1] != 0) {
                    window->stat = 6;
                    HuWinArrowDispOn(winId);
                    window->mesPtr++;
                    return 1;
                }
                break;
            case 0x17:
                if (!(window->attr & 0x40000) && HuWinNewLineHalf(window) == 0) {
                    window->mesPtr++;
                    return 1;
                }
                break;
            case 11:
                if (window->attr & 4) {
                    HuWinCursorReset(window);
                } else if (window->insertNo < 0 && !(window->attr & 0x1800)) {
                    HuWinPageClear(window);
                }
                break;
            case 12:
                choice = &window->choices[window->choiceNum];
                choice->x = window->cursorX - window->centerX;
                choice->y = window->cursorY - window->centerY;
                window->charTime = 0;
                window->timer = 0;
                break;
            case 13:
                choice = &window->choices[window->choiceNum];
                choice->w = window->cursorX - choice->x;
                choice->h = window->cursorY - choice->y + window->charH;
                choice->stat = 0;
                window->charTime = window->speed;
                window->choiceNum++;
                if (window->choiceNum >= 0x18) {
                    osSyncPrintf("Select Max Over!\n");
                    window->choiceNum--;
                }
                break;
            case 14:
                x = window->cursorX - window->textX;
                w = (x + window->tabWidth) / window->tabWidth * window->tabWidth;
                if (w < window->textW) {
                    window->cursorX = w + window->textX;
                }
                break;
            case 15:
                window->attr |= 0x20000;
                break;
            case 0x16:
                window->attr &= ~0x20000;
                break;
            case 0x18:
                window->mesPtr++;
                break;
            case 0x19:
                if (window->insertNo == -1 && skipColor != 0) {
                    skipColor--;
                } else {
                    window->color = window->defaultColor;
                }
                break;
            }
            window->mesPtr++;
        }
        if (*window->mesPtr >= 0x21 && *window->mesPtr < 0x30) {
            x = window->spaceX + HuWinIconAdd(winId, *window->mesPtr - 0x21);
            window->mesPtr++;
            if (HuWinCursorMove(window, x) == 0) {
                window->stat = 6;
                HuWinArrowDispOn(winId);
                return 1;
            }
            continue;
        }
        if (*window->mesPtr == 0xFF) {
            window->stat = 2;
            HuWinArrowDispOn(winId);
            window->mesPtr++;
            return 1;
        }
        window->timer -= (u8)window->charTime;
        if (window->cursorY + window->charH > window->textY + window->textH) {
            window->stat = 6;
            HuWinArrowDispOn(winId);
            return 1;
        }
        if (*window->mesPtr >= 0x30) {
            if ((window->attr & 0x10000) && *window->mesPtr >= 0x30 && *window->mesPtr <= 0x39) {
                *window->mesPtr += 0x70;
            }
            if (window->attr & 0x80) {
                if ((u8)window->color != 0) {
                    HuWinCharDraw(winId, *window->mesPtr, 0, window->cursorX + 2, window->cursorY + 1);
                }
                HuWinCharDraw(winId, *window->mesPtr, window->color, window->cursorX, window->cursorY);
                HuWinCharDraw(winId, *window->mesPtr, window->color, window->cursorX + 1, window->cursorY);
            } else if (window->attr & 0x20000) {
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->cursorX, window->cursorY - 1);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->cursorX, window->cursorY + 1);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->cursorX + 1, window->cursorY);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->cursorX - 1, window->cursorY);
                HuWinCharDraw(winId, *window->mesPtr, window->color, window->cursorX, window->cursorY);
            } else {
                if ((u8)window->color != 0) {
                    HuWinCharDraw(winId, *window->mesPtr, 0, window->cursorX + 1, window->cursorY + 1);
                }
                HuWinCharDraw(winId, *window->mesPtr, window->color, window->cursorX, window->cursorY);
            }
        }
        window->mesPtr++;
        if (*window->mesPtr >= 0x80 && *window->mesPtr <= 0x81) {
            if (window->attr & 0x20000) {
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->charW + window->cursorX - 3, window->cursorY - 2);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->charW + window->cursorX - 3, window->cursorY);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->charW + window->cursorX - 4, window->cursorY - 1);
                HuWinCharDraw(winId, *window->mesPtr, window->outlineColor, window->charW + window->cursorX - 2, window->cursorY - 1);
            } else if ((u8)window->color != 0) {
                HuWinCharDraw(winId, *window->mesPtr, 0, window->charW + window->cursorX - 2, window->cursorY);
            }
            HuWinCharDraw(winId, *window->mesPtr, window->color, window->charW + window->cursorX - 3, window->cursorY - 1);
            window->mesPtr++;
        }
        if (HuWinCursorAdvance(window) == 0) {
            return 1;
        }
    }
    window->timer++;
    return 1;
}

// Move the cursor past the last character, wrapping if needed.
s32 HuWinCursorAdvance(TextWindow *window) {
    return HuWinCursorMove(window, window->lastCharW + window->spaceX);
}

// Move the cursor right, then start a new line if the next character does not fit.
s32 HuWinCursorMove(TextWindow *window, s32 advance) {
    s32 nextWidth;

    HuWinCursorAdvanceLast = (s16)advance;
    window->cursorX = advance + window->cursorX;
    if (gLanguageIndex == LANGUAGE_JAPANESE) {
        nextWidth = window->charW;
    } else if (window->attr & 0x80000) {
        nextWidth = 10;
    } else {
        nextWidth = HuWinCharWidthTbl[*window->mesPtr];
    }
    if (nextWidth + window->cursorX > window->textX + window->textW && *window->mesPtr >= 0x20) {
        return HuWinNewLine(window);
    }
    return 1;
}

// Start a new line. Returns false if the page is full.
s32 HuWinNewLine(TextWindow *window) {
    window->cursorX = window->textX;
    window->cursorY += window->charH + window->spaceY;
    return window->cursorY + window->charH <= window->textY + window->textH;
}

// Start a new short line. Returns false if the page is full.
s32 HuWinNewLineHalf(TextWindow *window) {
    window->cursorX = window->textX;
    window->cursorY += (window->charH >> 2) + window->spaceY;
    return window->cursorY + window->charH <= window->textY + window->textH;
}

// Clear the text of the current page.
void HuWinPageClear(TextWindow *window) {
    void *buf;

    HuWinBufferCopy(window);
    buf = HuWinBufferGet(((u32)window - (u32)HuWinData) / sizeof(TextWindow));
    if (window->textPixels[0] != NULL) {
        memset(buf, 0, window->bufW * window->bufH / 2);
    }
    HuWinCursorReset(window);
}

// Put the cursor back at the top and remove choices and icons.
void HuWinCursorReset(TextWindow *window) {
    s16 i;

    window->cursorX = window->textX;
    window->cursorY = window->textY;
    window->choiceNum = 0;
    window->sprSlots[22] = 0;
    for (i = 12; i < 22; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprAttrSet(window->sprGrp, i, 0x8000);
            window->sprSlots[i] = -1;
        }
    }
}

// Show the "next" arrow.
void HuWinArrowDispOn(s16 winId) {
    TextWindow *window = &HuWinData[winId];

    HuSprResSet(window->sprGrp, 3, HuWinNextArrowSprRes, 0);
    HuSprAttrReset(window->sprGrp, 3, 0xFFFF);
    HuSprAttrSet(window->sprGrp, 3, 0x1000000);
    HuSprPriSet(window->sprGrp, 3, window->prio - 1);
    HuSprPosSet(window->sprGrp, 3, window->arrowX - window->centerX, window->arrowY - window->centerY);
    if (window->attr & 8) {
        HuSprAttrSet(window->sprGrp, 3, 0x8000);
    }
}

// Hide the "next" arrow.
void HuWinArrowDispOff(s16 winId) {
    TextWindow *window = &HuWinData[winId];

    HuSprAttrSet(window->sprGrp, 3, 0x8000);
}

typedef struct HuWinIcon {
    /* 0x00 */ u32 file;
    /* 0x04 */ u32 fileAlt;
    /* 0x08 */ u8 bank;
    /* 0x09 */ u8 width;
    /* 0x0A */ char unkA[2];
} HuWinIcon;

extern HuWinIcon HuWinIconTbl[];

// Place an icon in the text at the cursor. Returns its width.
s32 HuWinIconAdd(s16 winId, s16 icon) {
    TextWindow *window = &HuWinData[winId];
    s16 fileId;
    void *data;
    s16 i;
    u8 r, g, b;

    fileId = HuWinIconSprTbl[icon];
    if (fileId == -1) {
        if (window->attr & 0x2000) {
            data = DataRead(HuWinIconTbl[icon].file);
        } else {
            data = DataRead(HuWinIconTbl[icon].fileAlt);
        }
        HuWinIconSprTbl[icon] = fileId = HuSprResRead(data);
        HuMemMemoryFreePerm(data);
    }
    for (i = 0xC; i < 0x16; i++) {
        if (window->sprSlots[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0x16) {
        return 0;
    }
    window->sprSlots[i] = fileId;
    HuSprAttrSet(window->sprGrp, i, 0x1000);
    HuSprResSet(window->sprGrp, i, fileId, HuWinIconTbl[icon].bank);
    HuSprPosSet(window->sprGrp, i, window->cursorX - window->centerX, window->cursorY - window->centerY);
    HuSprParentSet(window->sprGrp, i, 0);
    if ((u8)window->color == 0) {
        HuSprColorSet(window->sprGrp, i, 0, 0, 0);
    } else if (window->attr & 0x2000) {
        HuSprColorSet(window->sprGrp, i, 0x61, 0x61, 0xF8);
    } else {
        HuSprColorSet(window->sprGrp, i, 0x38, 0xF8, 0x25);
    }
    if (window->attr & 8) {
        HuSprAttrSet(window->sprGrp, i, 0x8000);
    } else {
        HuSprAttrReset(window->sprGrp, i, 0x8000);
    }
    return HuWinIconTbl[icon].width;
}

// Clear the text of a window.
void HuWinMesClear(s16 winId) {
    HuWinPageClear(&HuWinData[winId]);
}

// Do not wait when a line break fills the page.
void HuWinNoWaitSet(s16 winId) {
    HuWinAttrChange(winId, 0x40000, 0x40000);
}

// Ignore line breaks in the next message measurement.
void HuWinSizeIgnoreBreaks(void) {
    HuWinSizeBreakIgnoreF = 1;
}

void HuWinCharErase(s16 id, s16 x, s16 y, s16 w, s16 h);

#define PIXELS(addr) (*(u8 *)(addr))

// Draw one character into the text buffer at x, y.
void HuWinCharDraw(s16 winId, u8 ch, u8 color, s16 x, s16 y) {
    TextWindow *window = &HuWinData[winId];
    u8 *buf;
    u8 *src;
    s32 temp; /* character code, then address of the current pixel pair */
    s16 width;
    s16 stride;
    s16 glyph;
    u8 bg;
    u8 bgHi;
    s16 i;
    s16 j;
    s32 rows;
    s32 rowBytes;

    HuWinBufferSync(winId);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    buf = HuWinBufferGet(winId);
    src = (u8 *)HuWinFontData + ((s32 *)HuWinFontData)[2];
    temp = ch;
    glyph = temp - 0x30;
    src += glyph * 60;
    rows = 12;
    rowBytes = 5;
    width = 10;
    if (gLanguageIndex != LANGUAGE_JAPANESE && !(window->attr & 0x80000)) {
        width = HuWinCharWidthTbl[temp];
    }
    window->lastCharW = width;
    if (((window->attr >> 2) & 1) && ch != 0x80 && ch != 0x81 && color == 0) {
        HuWinCharErase(winId, x - 1, y - 2, width + (window->spaceX + 3), 14);
    }
    temp = (s32)buf + (x + y * window->bufW) / 2;
    stride = window->bufW / 2;
    bg = window->outlineColor + 1;
    bgHi = (bg << 4) & 0xF0;
    color++;
    if (x & 1) {
        for (i = 0; i < rows; i++) {
            for (j = 0; j < width / 2; j++, src++) {
                if ((*src & 0xF0) == 0xF0) {
                    PIXELS(temp + j) = (PIXELS(temp + j) & 0xF0) | color;
                } else if ((PIXELS(temp + j) & 0xF) != 1 && (PIXELS(temp + j) & 0xF) != bg && (*src & 0xF0) && color != 1) {
                    PIXELS(temp + j) = (PIXELS(temp + j) & 0xF0) | (color + 7);
                }
                if ((*src & 0xF) == 0xF) {
                    PIXELS(temp + j + 1) = (PIXELS(temp + j + 1) & 0xF) | (color << 4);
                } else if ((PIXELS(temp + j + 1) & 0xF0) != 0x10 && (PIXELS(temp + j + 1) & 0xF0) != bgHi && (*src & 0xF) &&
                           color != 1) {
                    PIXELS(temp + j + 1) = (PIXELS(temp + j + 1) & 0xF) | ((color + 7) << 4);
                }
            }
            src += rowBytes - j;
            temp += stride;
        }
    } else {
        width >>= 1;
        for (i = 0; i < rows; i++) {
            for (j = 0; j < width; src++, j++, temp++) {
                if ((*src & 0xF0) == 0xF0) {
                    PIXELS(temp) = (PIXELS(temp) & 0xF) | (color << 4);
                } else if ((PIXELS(temp) & 0xF0) != 0x10 && (PIXELS(temp) & 0xF0) != bgHi && (*src & 0xF0) && color != 1) {
                    PIXELS(temp) = (PIXELS(temp) & 0xF) | ((color + 7) << 4);
                }
                if ((*src & 0xF) == 0xF) {
                    PIXELS(temp) = (PIXELS(temp) & 0xF0) | color;
                } else if ((PIXELS(temp) & 0xF) != 1 && (PIXELS(temp) & 0xF) != bg && (*src & 0xF) && color != 1) {
                    PIXELS(temp) = (PIXELS(temp) & 0xF0) | (color + 7);
                }
            }
            src += rowBytes - j;
            temp += stride - j;
        }
    }
}

// Erase a rectangle of the text buffer.
void HuWinCharErase(s16 winId, s16 x, s16 y, s16 w, s16 h) {
    TextWindow *window = &HuWinData[winId];
    u8 *p;
    s16 i, j;

    HuWinBufferSync(winId);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    if (window->textPixels[0] != NULL) {
        p = (u8 *)HuWinBufferGet(winId) + (x + y * window->bufW) / 2;
        if (x & 1) {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] &= 0xF0;
                    p[j + 1] &= 0xF;
                }
                p += window->bufW / 2;
            }
        } else {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] = 0;
                }
                p += window->bufW / 2;
            }
        }
    }
}

// Get the text buffer being drawn. The three buffers are allocated on first use.
void *HuWinBufferGet(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 sprId = window->sprGrp;
    HuSprite *sprite;
    s16 w;
    s16 h;
    s16 i;

    if (window->textPixels[0] != NULL) {
        return HuSprGet(sprId, 1)->res->images[window->bufNo].pixels;
    } else {
        w = window->bufW;
        h = window->bufH;
        sprite = HuSprGet(sprId, 1);
        for (i = 0; i < 3; i++) {
            HuMemFree(sprite->res->images[i].pixels);
            sprite->res->images[i].width = w;
            sprite->res->images[i].height = window->h;
            sprite->res->images[i].pixels = window->textPixels[i] = HuMemAlloc(w * h / 2);
            memset(window->textPixels[i], 0, w * h / 2);
        }
        HuMemFree(sprite->res->palette);
        sprite->res->palette = HuMemAlloc(0x20);
        bcopy(window, sprite->res->palette, 0x20);
        if (!(window->attr & 8)) {
            HuSprAttrReset(sprId, 1, 0x8000);
        }
    }
    return sprite->res->images[window->bufNo].pixels;
}

// Show the buffer just drawn and move on to the next one.
void HuWinBufferFlip(s16 winId) {
    TextWindow *window = &HuWinData[winId];

    HuSprImageSet(window->sprGrp, 1, window->bufNo);
    window->bufNo++;
    if (window->bufNo >= 3) {
        window->bufNo = 0;
    }
    window->attr &= ~0x100;
}

// Carry the previous text into the current buffer before drawing.
void HuWinBufferSync(s16 winId) {
    HuWinBufferCopy(&HuWinData[winId]);
}

// Copy the previous buffer to the current one, once per frame.
void HuWinBufferCopy(TextWindow *window) {
    u8 prevBuf;

    if (window->bufNo != 0) {
        prevBuf = window->bufNo - 1;
    } else {
        prevBuf = 2;
    }
    if (!(window->attr & 0x100)) {
        window->attr |= 0x100;
        if (window->textPixels[0] != NULL) {
            bcopy(window->textPixels[prevBuf], window->textPixels[window->bufNo], window->bufW * window->bufH / 2);
        }
    }
}

extern u8 omAllPauseF;
s32 HuWinMesProc(s16);
s32 HuWinChoiceProc(s16);
void HuWinCursorProc(TextWindow *, HuWinChoice *);
s16 HuWinPadButtonGet(TextWindow *);

// Window process: every frame, print, take input and animate each open window.
void HuWinProc(void) {
    TextWindow *window;
    s16 winId;
    s16 btn;

    while (TRUE) {
        HuPrcVSleep();
        winId = HuWinData[0].next;
        while (HuWinData[winId].next != -1) {
            window = &HuWinData[winId];
            if ((window->attr & 0x400) || ((HuWinPauseF == 0 || (window->attr & 0x40)) && omPauseChk() + omAllPauseF != 0)) {
                if (window->attr & 0x100) {
                    HuWinBufferFlip(winId);
                }
                winId = HuWinData[winId].next;
                continue;
            }
            window->attr &= ~0x200;
            switch (window->stat) {
                case 1:
                    HuWinMesProc(winId);
                    break;
                case 2:
                case 6:
                    if (!(window->attr & 0x10) || window->stat == 6) {
                        btn = HuWinPadButtonGet(window);
                        if ((btn & 0xC000) || (btn & window->advanceBtn)) {
                            if (window->sfxId != -1) {
                                HuAudFXPlay(window->sfxId);
                            }
                            if (window->stat == 6) {
                                HuWinMesClear(winId);
                            }
                            window->stat = 1;
                            window->attr |= 0x200;
                            window->btn = btn;
                            HuWinArrowDispOff(winId);
                        }
                    }
                    break;
                case 5:
                    if (HuWinChoiceProc(winId) == 0) {
                        window->stat = 0;
                    }
                    break;
            }
            if (window->attr & 0x100) {
                HuWinBufferFlip(winId);
            }
            HuWinCursorProc(window, &window->choices[window->choiceNo]);
            winId = HuWinData[winId].next;
        }
    }
}

// State of one window, or all states combined when winId is -1.
s16 HuWinStatGet(s16 winId) {
    s16 other;
    s16 flags = 0;

    if (winId != -1) {
        return HuWinData[winId].stat;
    }
    other = HuWinData[0].next;
    while (HuWinData[other].next != -1) {
        flags |= HuWinData[other].stat;
        other = HuWinData[other].next;
    }
    return flags;
}

// Set the tab width of a window.
void HuWinTabSet(s16 winId, s16 width) {
    HuWinData[winId].tabWidth = width;
}

// Let the player pick a choice and wait. Returns its number, -1 if canceled or if
// there are none. noCancel stops B from canceling.
s32 HuWinChoiceWait(s16 winId, s16 initial, s32 noCancel) {
    TextWindow *window = &HuWinData[winId];
    void *data;

    if (window->choiceNum == 0) {
        return -1;
    }
    if (window->cursorSprRes == -1) {
        data = DataRead(0x30);
        window->cursorSprRes = HuSprResRead(data);
        HuMemMemoryFreePerm(data);
        HuSprResSet(window->sprGrp, 2, window->cursorSprRes, 0);
        HuSprAlphaSet(window->sprGrp, 2, 0x100);
        HuSprAttrReset(window->sprGrp, 2, 0xFFFF);
        HuSprAttrSet(window->sprGrp, 2, 0x1009000);
        HuSprPriSet(window->sprGrp, 2, window->prio - 1);
    }
    if (noCancel != 0) {
        window->attr |= 1;
    }
    window->choiceNo = initial;
    window->stat = 5;
    window->sprSlots[22] = 1;
    window->sprSlots[27] = 0;
    while (HuWinStatGet(winId) == 5) {
        HuPrcVSleep();
    }
    return window->choiceNo;
}

#define SET_CHOICE(window, no)                            \
    do {                                                  \
        (window)->choiceNo = (window)->choiceStart = (no);       \
    } while (0)

// Handle input while choosing: move to the nearest choice in the pressed direction,
// confirm or cancel. Returns 0 when finished.
s32 HuWinChoiceProc(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 cur;
    s16 sel;
    s16 dir;
    s16 btn;
    s16 cx;
    s16 cy;
    s16 count;
    s16 i;
    s16 best;
    s16 d;
    s16 d2;
    f32 dist;
    f32 dist2;
    f32 f;
    s32 temp; // entry address, then flags

    cur = window->choiceNo;
    sel = cur;
    dir = -1;
    if (window->sprSlots[22] != 3) {
        btn = HuWinPadButtonGet(window);
    } else {
        btn = 0;
    }
    if (btn & 0x200) {
        dir = 0;
    }
    if (btn & 0x100) {
        dir = 2;
    }
    if (btn & 0x800) {
        dir = 1;
    }
    if (btn & 0x400) {
        dir = 3;
    }
    cx = window->choices[cur].x;
    cy = window->choices[cur].y;
    dist2 = dist = 100000.0f;
    count = window->choiceNum;
    switch (dir) {
    case 0:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < cx) {
                    f = cx - window->choices[i].x;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x > best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y < cy) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < cy) {
                    d = cy - window->choices[i].y;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y > best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < count; i++) {
            if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && cx < window->choices[i].x) {
                    f = window->choices[i].x - cx;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == cy && window->choices[i].x < best) {
                    best = window->choices[i].x;
                    sel = i;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            if (i != cur && cy < window->choices[i].y) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && cy < window->choices[i].y) {
                    d = window->choices[i].y - cy;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->choices[i].x;
                        f = (s16)(d2 * d2);
                        if (f < dist2) {
                            dist = d;
                            dist2 = f;
                            sel = i;
                        }
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y < best) {
                    best = window->choices[i].y;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->choices[i].y == best) {
                    d2 = cx - window->choices[i].x;
                    f = (s16)(d2 * d2);
                    if (f < dist2) {
                        dist2 = f;
                        sel = i;
                    }
                }
            }
        }
        break;
    }
    if (window->choiceNo != sel) {
        temp = (s32)&window->choices[window->choiceNo];
        SET_CHOICE(window, sel);
        window->sprSlots[22] = 3;
        window->sprSlots[23] = ((HuWinChoice *)temp)->x - 12;
        window->sprSlots[24] = ((HuWinChoice *)temp)->y + 8;
        temp = (s32)&window->choices[sel];
        window->sprSlots[25] = ((HuWinChoice *)temp)->x - 12;
        window->sprSlots[26] = ((HuWinChoice *)temp)->y + 8;
        window->sprSlots[27] = 0;
        if (window->attr & 0x20) {
            HuAudFXPlay(0);
        } else {
            HuAudFXPlay(1);
        }
    }
    temp = window->attr;
    i = !(temp & 1) << 14;
    if (btn & 0x8000) {
        if (window->choices[window->choiceNo].stat == 2) {
            if (window->sfxId != -1) {
                if (window->attr & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(5);
                }
            }
            return 1;
        } else {
            window->sprSlots[22] = 4;
            window->sprSlots[27] = 0;
            if (window->sfxId != -1) {
                if (window->attr & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(3);
                }
            }
            window->attr |= 0x200;
            window->btn = btn;
            return 0;
        }
    } else if ((btn & i) || (btn & window->advanceBtn)) {
        window->sprSlots[22] = 0;
        window->sprSlots[27] = 0;
        window->choiceNo = -1;
        if (btn & i) {
            if (window->sfxId != -1) {
                if (window->attr & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(4);
                }
            }
        }
        window->attr |= 0x200;
        window->btn = btn;
        return 0;
    }
    return 1;
}

// Animate the choice cursor.
void HuWinCursorProc(TextWindow *window, HuWinChoice *choice) {
    f32 dx;
    f32 dy;
    f32 len;
    f32 ox;
    f32 oy;
    f32 sx;
    f32 sy;
    f32 x;
    f32 y;

    sy = 1.0f;
    x = choice->x - 12;
    y = choice->y + 8;
    sx = sy;
    switch (window->sprSlots[22]) {
        case 0:
            if (window->cursorSprRes == -1) {
                return;
            }
            HuSprAttrSet(window->sprGrp, 2, 0x8000);
            return;
        case 1:
            if (window->attr & 0x8000) {
                window->sprSlots[27] = 0;
                window->sprSlots[22] = 2;
            } else {
                sy = window->sprSlots[27] / 8.0f;
                window->sprSlots[27]++;
                sx = sy;
                if (window->sprSlots[27] >= 8) {
                    window->sprSlots[27] = 0;
                    window->sprSlots[22] = 2;
                }
            }
            break;
        case 3:
            window->sprSlots[27]++;
            dx = window->sprSlots[25] - window->sprSlots[23];
            dy = window->sprSlots[26] - window->sprSlots[24];
            len = HuSqrtf(dx * dx + dy * dy);
            ox = dx / len * 10.0f * window->sprSlots[27];
            oy = dy / len * 10.0f * window->sprSlots[27];
            dx = window->sprSlots[23] + ox - window->sprSlots[25];
            dy = window->sprSlots[24] + oy - window->sprSlots[26];
            if (dx * dx + dy * dy < 100.0f) {
                x = window->sprSlots[25];
                y = window->sprSlots[26];
                window->sprSlots[27] = 0;
                window->sprSlots[22] = 2;
            } else {
                x = window->sprSlots[23] + ox;
                y = window->sprSlots[24] + oy;
            }
            break;
        case 2:
            window->sprSlots[27] = window->sprSlots[27] + 10.0f;
            if (window->sprSlots[27] >= 181) {
                window->sprSlots[27] = 0;
            }
            x += sindf(window->sprSlots[27]) * 4.0f;
            break;
        case 4:
            if (window->attr & 0x8000) {
                sy = 0.0f;
            } else if (window->sprSlots[27] >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->sprSlots[27] / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case 5:
            if (--window->sprSlots[27] == 0) {
                window->sprSlots[27] = 0;
                window->sprSlots[22] = 2;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        HuSprAttrSet(window->sprGrp, 2, 0x8000);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    HuSprScaleSet(window->sprGrp, 2, dx * window->scaleX, (dy = sy * dy) * window->scaleY);
    HuSprPosSet(window->sprGrp, 2, dx = x / dx * window->scaleX, dy = y / dy * window->scaleY);
    if (!(window->attr & 8)) {
        HuSprAttrReset(window->sprGrp, 2, 0x8000);
    }
}

// Close a window and free everything it holds.
void HuWinKill(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    if (window->mesBuf != NULL && window->mesFreeF != 0) {
        HuStrFree(window->mesBuf);
    }
    for (i = 0; i < 5; i++) {
        if (window->insertMes[i] != NULL && window->insertFreeF[i] != 0) {
            HuStrFree(window->insertMes[i]);
        }
    }
    HuSprGrpKill(window->sprGrp);
    HuSprKill(window->bgSprRes);
    HuSprKill(window->textSprRes);
    for (i = 4; i < 12; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprKill(HuWinSprIdGet(winId, i));
        }
    }
    if (window->cursorSprRes != -1) {
        HuSprKill(window->cursorSprRes);
    }
    window->listPri = -1;
    HuWinData[window->next].prev = window->prev;
    HuWinData[window->prev].next = window->next;
    HuWinPri += 0x20;
}

// Close all windows and shut the window system down.
void HuWinAllKill(void) {
    s16 i;

    if (HuWinInitF != 0) {
        for (i = HuWinData[0].next; HuWinData[i].next != -1; i = HuWinData[i].next) {
            HuWinKill(i);
        }
        DataCloseTemp(HuWinFontData);
        DataCloseTemp(HuWinBGSprData);
        DataCloseTemp(HuWinTextSprData);
        HuMemMemoryFreeTemp(HuWinData);
        omDelPrcObj(HuWinUpdateProc);
        HuWinInitF = 0;
        for (i = 0; i < 12; i++) {
            if (HuWinIconSprTbl[i] != -1) {
                HuSprKill(HuWinIconSprTbl[i]);
            }
        }
        HuSprKill(HuWinNextArrowSprRes);
    }
}

// Queue scripted input: nothing for delay frames, then the buttons for one frame.
// A value of -1 means that controller is read normally.
void HuWinComKeyWait(s16 pad0, s16 pad1, s16 pad2, s16 pad3, u8 delay) {
    HuWinComKeyAdd(-(pad0 == -1), -(pad1 == -1), -(pad2 == -1), -(pad3 == -1), delay);
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

// Queue scripted input for one frame.
void HuWinComKeyGet(s16 pad0, s16 pad1, s16 pad2, s16 pad3) {
    HuWinComKeyAdd(pad0, pad1, pad2, pad3, 1);
}

typedef struct HuWinScriptInput {
    /* 0x00 */ s16 unk0[4];
    /* 0x08 */ s16 unk8;
} HuWinScriptInput; // size: 0xA

extern HuWinScriptInput HuWinComKeyQueue[];

// Add one entry to the scripted input queue.
void HuWinComKeyAdd(s16 pad0, s16 pad1, s16 pad2, s16 pad3, s16 frames) {
    HuWinComKeyQueue[HuWinComKeyWriteIdx].unk0[0] = pad0;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].unk0[1] = pad1;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].unk0[2] = pad2;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].unk0[3] = pad3;
    HuWinComKeyQueue[HuWinComKeyWriteIdx].unk8 = frames;
    HuWinComKeyWriteIdx = (HuWinComKeyWriteIdx + 1) & 0x1F;
}

// Read the buttons at the front of the scripted input queue.
void HuWinComKeyRead(u16 *buf) {
    HuWinScriptInput *queue;
    HuWinScriptInput *entry;
    s32 head;
    s16 i;

    if (HuWinComKeyReadIdx == HuWinComKeyWriteIdx) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        head = HuWinComKeyReadIdx;
        queue = HuWinComKeyQueue;
        entry = &queue[head];
        for (; i < 4; i++) {
            buf[i] = entry->unk0[i];
            if ((s16)buf[i] == -1) {
                buf[i] = ContBtnRep[i];
            }
        }
        HuWinComKeyQueue[HuWinComKeyReadIdx].unk8--;
        if (HuWinComKeyQueue[HuWinComKeyReadIdx].unk8 == 0) {
            HuWinComKeyReadIdx = (HuWinComKeyReadIdx + 1) & 0x1F;
        }
    }
}

// Empty the scripted input queue.
void HuWinComKeyReset(void) {
    HuWinComKeyWriteIdx = 0;
    HuWinComKeyReadIdx = 0;
}

void HuWinComKeyRead(u16 *buf);

// Buttons pressed by the controllers that this window listens to.
s16 HuWinPadButtonGet(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->attr & 2) {
        HuWinComKeyRead(buf);
    }
    if (window->padMask & 1) {
        if (window->attr & 2) {
            btns |= buf[0];
        } else {
            btns |= (ContBtnRep[0] & 0x3FFF) | (ContBtnDown[0] & 0xC000);
        }
    }
    if (window->padMask & 2) {
        if (window->attr & 2) {
            btns |= buf[1];
        } else {
            btns |= (ContBtnRep[1] & 0x3FFF) | (ContBtnDown[1] & 0xC000);
        }
    }
    if (window->padMask & 4) {
        if (window->attr & 2) {
            btns |= buf[2];
        } else {
            btns |= (ContBtnRep[2] & 0x3FFF) | (ContBtnDown[2] & 0xC000);
        }
    }
    if (window->padMask & 8) {
        if (window->attr & 2) {
            btns |= buf[3];
        } else {
            btns |= (ContBtnRep[3] & 0x3FFF) | (ContBtnDown[3] & 0xC000);
        }
    }
    return btns;
}

// Turn a two-byte character into its index in the character tables, or 16 if unknown.
u8 HuWinCharIndexGet(u8 *ch) {
    s16 i, j;

    for (i = 0; i < 10; i += 2) {
        if (HuWinCharMarkTbl[i] == ch[0] && HuWinCharMarkTbl[i + 1] == ch[1]) {
            return i / 2;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 32; j += 2) {
            if (HuWinCharTbls[i][j] == ch[0] && HuWinCharTbls[i][j + 1] == ch[1]) {
                return i * 16 + j / 2;
            }
        }
    }
    return 16;
}

// Convert a two-byte string into character indices.
void HuWinStrConvert(u8 *dst, s32 srcAddr) {
    u8 *src = (u8 *)srcAddr;

    while (*src != 0) {
        *dst = HuWinCharIndexGet(src);
        src += 2;
        dst++;
    }
    *dst = 0;
}

extern u16 HuWinShadeColTbl[];

// Set the background color and derive the text shading colors from it.
void HuWinBGColSet(s16 winId, u8 r, u8 g, u8 b) {
    TextWindow *window = &HuWinData[winId];
    HuSprite *sprite;
    void *buf;
    s16 i;
    s16 cr;
    s16 cg;
    s16 cb;
    u16 c;

    window->bgR = r;
    window->bgG = g;
    window->bgB = b;
    HuSprColorSet(window->sprGrp, 0, r, g, b);
    sprite = HuSprGet(window->sprGrp, 1);
    for (i = 0; i < 7; i++) {
        c = HuWinShadeColTbl[i];
        cr = ((c >> 8) & 0xF8) * 0.3f + r * 0.7f;
        if (cr >= 256) {
            cr = 255;
        }
        cg = ((c >> 3) & 0xF8) * 0.3f + g * 0.7f;
        if (cg >= 256) {
            cg = 255;
        }
        cb = ((c << 2) & 0xF8) * 0.3f + b * 0.7f;
        if (cb >= 256) {
            cb = 255;
        }
        window->palette[i + 9] = ((cr << 8) & ~0x7FF) | ((cg << 3) & 0x7C0) | ((cb >> 2) & 0x3E) | 1;
    }
    buf = HuMemAlloc(0x20);
    bcopy(window->palette, buf, 0x20);
    HuMemDelayedFree(sprite->res->palette);
    sprite->res->palette = buf;
}

// Choose which controllers can answer a window (bit per port).
void HuWinPadMaskSet(s16 winId, s16 padMask) {
    TextWindow *window = &HuWinData[winId];

    window->padMask = (window->padMask & 0xF0) | padMask;
}

// Hide a window.
void HuWinDispOff(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    HuSprAttrSet(window->sprGrp, 0, 0x8000);
    HuSprAttrSet(window->sprGrp, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprAttrSet(window->sprGrp, i, 0x8000);
        }
    }
    if (window->cursorSprRes != -1) {
        HuSprAttrSet(window->sprGrp, 2, 0x8000);
    }
    if (window->stat & 2) {
        HuSprAttrSet(window->sprGrp, 3, 0x8000);
    }
    HuWinAttrChange(winId, 0x4008, 8);
}

// Show a hidden window.
void HuWinDispOn(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    HuSprAttrReset(window->sprGrp, 0, 0x8000);
    HuSprAttrReset(window->sprGrp, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->sprSlots[i] != -1) {
            HuSprAttrReset(window->sprGrp, i, 0x8000);
        }
    }
    if (window->cursorSprRes != -1) {
        HuSprAttrReset(window->sprGrp, 2, 0x8000);
    }
    if (window->stat & 2) {
        HuSprAttrReset(window->sprGrp, 3, 0x8000);
    }
    HuWinAttrChange(winId, 0x4008, 0x4000);
}

// Stop or allow the window taking a button in state 2 (a 0xFF code). Full pages and choices
// still read buttons.
void HuWinInputLockSet(s16 winId, s32 lock) {
    TextWindow *window;

    window = &HuWinData[winId];
    if (lock != 0) {
        window->attr |= 0x10;
    } else {
        window->attr &= ~0x10;
    }
}

// Disable a choice.
void HuWinChoiceDisable(s32 winId, s16 choice) {
    TextWindow *window = &HuWinData[winId];

    window->choices[choice].stat = 2;
}

// Does nothing.
void HuWinStub(s16 obj) {
#ifdef DEBUG

#endif
}

// Number of the selected choice.
s16 HuWinChoiceNoGet(s32 winId) {
    return HuWinData[winId].choiceNo;
}

// Copy a string without its line breaks.
void HuWinStrStripBreaks(u8 *src, u8 *dst) {
    while (*src != 0) {
        if (*src == '\n') {
            src++;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = *src;
}

// Set an insert string and remove its line breaks.
void HuWinInsertMesSetStrip(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &HuWinData[winId];

    HuWinInsertMesSet(winId, mess, slot);
    HuWinStrStripBreaks(window->insertMes[slot], window->insertMes[slot]);
}

// Record the width of an insert string for later measuring.
void HuWinInsertMesSizeSet(u32 mess, s16 slot) {
    HuWinMesMeasureF = 1;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    HuWinMesSizeCalc(mess);
    HuWinSizeBreakIgnoreF = 0;
    HuWinInsertMesSizeTbl[slot] = HuWinMesMaxWidthLo;
}

// As HuWinInsertMesSizeSet, with line breaks removed first.
void HuWinInsertMesSizeSetStrip(u8 *mess, s16 slot) {
    u8 *str;
    u8 allocated;

    HuWinMesMeasureF = 1;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    if ((u32)mess > 0x80000000) {
        allocated = FALSE;
        str = mess;
    } else {
        allocated = TRUE;
        str = HuStrRead((s32)mess);
    }
    HuWinStrStripBreaks(str, str);
    HuWinMesSizeCalc((u32)str);
    HuWinSizeBreakIgnoreF = 0;
    if (allocated) {
        HuStrFree(str);
    }
    HuWinInsertMesSizeTbl[slot] = HuWinMesMaxWidthLo;
}

// Give an insert string its own text color.
void HuWinInsertMesColSet(s16 winId, s16 slot, s8 color) {
    HuWinData[winId].insertColors[slot] = color;
}

// Set the tab width used when measuring.
void HuWinSizeTabSet(s8 width) {
    HuWinTabWidth = width;
}

// Size of a window that fits the given messages. out[0] is width, out[1] height.
void HuWinMesMaxSizeGet(s16 count, s16 *out, ...) {
    va_list ap;
    s16 i;

    HuWinMesMeasureF = 0;
    va_start(ap, out);
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;
    for (i = 0; i < count; i++) {
        HuWinMesSizeCalc(va_arg(ap, u32));
    }
    for (i = 0; i < 5; i++) {
        HuWinInsertMesSizeTbl[i] = 0;
    }
    HuWinTabWidth = 0xC;
    out[0] = HuWinMesMaxWidth + 10;
    out[1] = HuWinMesMaxHeight + 6;
    va_end(ap);
}

// Window size that fits every message id from first to last.
void HuWinMesRangeSizeGet(s16 *out, s16 first, s16 last) {
    u32 i;

    if (last < first) {
        out[1] = 0x64;
        out[0] = 0x64;
        return;
    }

    HuWinMesMeasureF = 0;
    HuWinMesMaxHeight = 0;
    HuWinMesMaxWidth = 0;

    for (i = first; last >= i; i++) {
        HuWinMesSizeCalc(i);
    }

    for (i = 0; i < ARRAY_COUNT(HuWinInsertMesSizeTbl); i++) {
        HuWinInsertMesSizeTbl[i] = 0;
    }

    HuWinTabWidth = 0xC;
    out[0] = HuWinMesMaxWidth + 10;
    out[1] = HuWinMesMaxHeight + 6;
}

const u32 HuWinSjisRowKataMa[] = {
    0x837E8380, 0x83818382, 0x83848386, 0x83888389, 0x838A838B, 0x838C838D, 0x838F8393, 0x816381A5, 0,
};

const u32 HuWinSjisRowKataTa[] = {
    0x835E8360, 0x83638365, 0x83678369, 0x836A836B, 0x836C836D, 0x836E8371, 0x83748377, 0x837A837D, 0,
};

const u32 HuWinSjisRowKataA[] = {
    0x81A68341, 0x83438345, 0x83478349, 0x834A834C, 0x834E8350, 0x83528354, 0x83568358, 0x835A835C, 0,
};

const u32 HuWinSjisRowKataSmall[] = {
    0x81758176, 0x81498148, 0x81F281F3, 0x83928340, 0x83428344, 0x83468348, 0x83838385, 0x83878362, 0,
};

const u32 HuWinSjisRowHiraMa[] = {
    0x82DD82DE, 0x82DF82E0, 0x82E282E4, 0x82E682E7, 0x82E882E9, 0x82EA82EB, 0x82ED82F1, 0x81A681A6, 0,
};

const u32 HuWinSjisRowHiraTa[] = {
    0x82BD82BF, 0x82C282C4, 0x82C682C8, 0x82C982CA, 0x82CB82CC, 0x82CD82D0, 0x82D382D6, 0x82D982DC, 0,
};

const u32 HuWinSjisRowHiraA[] = {
    0x81A682A0, 0x82A282A4, 0x82A682A8, 0x82A982AB, 0x82AD82AF, 0x82B182B3, 0x82B582B7, 0x82B982BB, 0,
};

const u32 HuWinSjisRowHiraSmall[] = {
    0x814A814B, 0x81418142, 0x815B8144, 0x82F0829F, 0x82A182A3, 0x82A582A7, 0x82E182E3, 0x82E582C1, 0,
};

const u32 HuWinSjisRowLowerP[] = {
    0x82908291, 0x82928293, 0x82948295, 0x82968297, 0x82988299, 0x829A8146, 0x81938145, 0x81A681A6, 0,
};

const u32 HuWinSjisRowLowerA[] = {
    0x81A68281, 0x82828283, 0x82848285, 0x82868287, 0x82888289, 0x828A828B, 0x828C828D, 0x828E828F, 0,
};

const u32 HuWinSjisRowUpperP[] = {
    0x826F8270, 0x82718272, 0x82738274, 0x82758276, 0x82778278, 0x82798168, 0x81668169, 0x816A815E, 0,
};

const u32 HuWinSjisRowUpperA[] = {
    0x81A68260, 0x82618262, 0x82638264, 0x82658266, 0x82678268, 0x8269826A, 0x826B826C, 0x826D826E, 0,
};

const u32 HuWinSjisRowDigit[] = {
    0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x819B8199, 0x817B817C, 0x817E81A8, 0,
};

const u32 HuWinSjisRowSymbol[] = {
    0x81A683BF, 0x83C08785, 0x87898788, 0x878783A4, 0x81A7819C, 0x819A8E6E, 0x894581A6, 0x81A681A6, 0,
};

const u32 HuWinSjisRowInsert[] = {
    0x81408740, 0x87418742, 0x87438744, 0x816E94BC, 0x93C18AEE, 0x81A681A6, 0x81A681A6, 0x81A681A6, 0,
};

const u32 HuWinSjisRowCtrl[] = {
    0x8F498D95, 0x90C290D4, 0x8E8797CE, 0x908589A9, 0x949281A6, 0x8D7395C5, 0x81838184, 0x8AD4816D, 0,
};

extern u8 D_800D51F5_main[];

// Measure one message, keeping the widest width and tallest height seen.
void HuWinMesSizeCalc(u32 mess) {
    void *buf = NULL;
    u8 alloc;
    u8 *str;
    s16 height;
    s16 width;
    s16 cw;
    s16 lh;
    u8 tab;

    if (mess > 0x80000000) {
        alloc = FALSE;
    } else {
        alloc = TRUE;
        buf = HuStrRead(mess);
        mess = (u32)buf;
    }
    str = (u8 *)mess;
    height = 14;
    width = 0;
    if (*str != 0) {
        tab = HuWinTabWidth;
        do {
            lh = 0;
            if (gLanguageIndex == 1) {
                cw = ((u8)(*str + 0x80) < 2) ? 0 : 10;
            } else {
                cw = HuWinCharWidthTbl[*str];
            }
            if (*str != 0 && *str < 9) {
                cw = 0;
            }
            switch (*str) {
                case 16:
                case 26:
                case 32:
                    if (gLanguageIndex == 1 || *str == 26) {
                        cw = 10;
                    } else {
                        cw = 4;
                    }
                    break;
                case 10:
                    if (HuWinSizeBreakIgnoreF != 0) {
                        cw = 0;
                        break;
                    }
                    if ((s16)HuWinMesMaxWidth < width) {
                        HuWinMesMaxWidth = width;
                    }
                    cw = 0;
                    width = 0;
                    if (str[1] != 0) {
                        lh = 14;
                    }
                    break;
                case 23:
                    lh = 5;
                case 12:
                case 13:
                case 15:
                case 22:
                case 25:
                    cw = 0;
                    break;
                case 11:
                    if (HuWinMesMeasureF != 0) {
                        width += cw;
                        goto next;
                    }
                    if ((s16)HuWinMesMaxWidth < width) {
                        HuWinMesMaxWidth = width;
                    }
                    if ((s16)HuWinMesMaxHeight < height) {
                        HuWinMesMaxHeight = height;
                    }
                    height = 14;
                    lh = 0;
                    cw = 0;
                    width = 0;
                    break;
                case 14:
                    cw = (width + tab) / tab * tab - width;
                    break;
                case 24:
                    str++;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                    cw = D_800D51F5_main[*str];
                    break;
            }
            width += cw;
        next:
            str++;
            height += lh;
        } while (*str != 0);
    }
    if ((s16)HuWinMesMaxWidth < width) {
        HuWinMesMaxWidth = width;
    }
    if ((s16)HuWinMesMaxHeight < height) {
        HuWinMesMaxHeight = height;
    }
    if (alloc) {
        HuStrFree(buf);
    }
}

// Ignore line breaks in the next measurement.
void HuWinSizeIgnoreBreaks2() {
    HuWinSizeBreakIgnoreF = 1;
}

// Set extra buttons that advance the window.
void HuWinAdvanceButtonSet(s32 winId, s16 buttons) {
    TextWindow *window = &HuWinData[winId];

    window->advanceBtn = buttons;
}

typedef struct HuWinStyle {
    /* 0x00 */ u32 img0;
    /* 0x04 */ u32 img1;
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ s16 textX;
    /* 0x0E */ s16 textY;
    /* 0x10 */ s16 textW;
    /* 0x12 */ s16 textH;
    /* 0x14 */ s16 centerX;
    /* 0x16 */ s16 centerY;
    /* 0x18 */ u8 color;
    /* 0x19 */ u8 sprAttr;
} HuWinStyle; // size: 0x1C

extern HuWinStyle HuWinStyleTbl[];

// Create a hidden window in one of the preset styles (background image and layout).
s32 HuWinStyledCreate(s32 x, s32 y, s32 type) {
    HuWinStyle *style;
    TextWindow *window;
    HuSprite *sprite;
    s32 winId;
    s32 slot;

    style = &HuWinStyleTbl[type];
    winId = HuWinCreate(x, y, style->w, style->h, 0, 12);
    HuWinMesSpeedSet(winId, 0);
    HuWinMesPalSet(winId, 2, 0xFF, 0, 0);
    HuWinMesPalSet(winId, 4, 0x46, 0xE0, 0x46);
    HuWinMesPalSet(winId, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(winId, 6, 0xFF, 0xAD, 0);
    window = &HuWinData[winId];
    window->cursorX = window->textX = style->textX;
    window->cursorY = window->textY = style->textY;
    window->textW = style->textW;
    window->textH = style->textH;
    HuWinCenterPointSet(winId, style->centerX, style->centerY);
    window->arrowX = window->cursorX + style->textW - window->charW;
    window->arrowY = window->cursorY + style->textH - window->charH;
    window->outlineColor = 7;
    HuWinMesPalSet(winId, 7, 0x40, 0x40, 0x40);
    if (type == 5) {
        window->spaceX = 0;
    }
    slot = HuWinSprAdd(winId, style->img0, 0, 0, 0);
    window->imageSlot = slot;
    HuSprPriSet(window->sprGrp, slot, 15000);
    HuSprPosSet(window->sprGrp, slot, 0, 0);
    HuSprScaleSet(window->sprGrp, slot, 0.0f, 0.0f);
    HuSprAttrSet(window->sprGrp, slot, style->sprAttr);
    sprite = HuSprGet(window->sprGrp, slot);
    sprite->res->images->centerX = style->centerX;
    sprite->res->images->centerY = style->centerY;
    if (style->img1 != 0) {
        slot = HuWinSprAdd(winId, style->img1, 0, 0, 0);
        window->imageSlot2 = slot;
        HuSprAlphaSet(window->sprGrp, slot, 0xFF);
        HuSprPriSet(window->sprGrp, slot, 15001);
        HuSprPosSet(window->sprGrp, slot, 0, 0);
        HuSprScaleSet(window->sprGrp, slot, 0.0f, 0.0f);
        HuSprColorSet(window->sprGrp, slot, 0x1B, 0x1B, 0xFF);
        HuSprAttrSet(window->sprGrp, slot, style->sprAttr | 0x1000);
        sprite = HuSprGet(window->sprGrp, slot);
        sprite->res->images->centerX = style->centerX;
        sprite->res->images->centerY = style->centerY;
    } else {
        window->imageSlot2 = 0;
    }
    window->attr |= 0x2000;
    HuWinBGTPLvlSet(winId, 0);
    HuWinMesPalFirstSet(winId, 0xC0, 0xC0, 0xC0);
    HuWinMesColSet(winId, style->color);
    HuWinBGColSet(winId, 0xFF, 0xFF, 0xFF);
    HuWinScaleSet(winId, 0.0f, 0.0f);
    return winId;
}

f32 sindf(f32 angle);

// Open a styled window by growing it from nothing. Does nothing if it is already shown.
void HuWinStyledOpen(s32 winId, s32 playSe) {
    TextWindow *window = &HuWinData[winId];
    s16 i;
    f32 scale;

    if (!(window->attr & 0x4000)) {
        HuWinInputLockSet(winId, 1);
        if (playSe) {
            if (window->attr & 0x20) {
                HuAudFXPlay(0);
            } else {
                HuAudFXPlay(0x11D);
            }
        }
        for (i = 0; i < 10; i++) {
            scale = sindf(i * 10.0f) * ((f32)(window->w + 4) / window->w);
            HuSprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
            HuWinScaleSet(winId, scale, scale);
            if (window->imageSlot2 != 0) {
                HuSprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
            }
            HuPrcVSleep();
        }
        HuSprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
        if (window->imageSlot2 != 0) {
            HuSprScaleSet(window->sprGrp, window->imageSlot2, 1.0f, 1.0f);
        }
        HuWinScaleSet(winId, 1.0f, 1.0f);
        HuWinInputLockSet(winId, 0);
        HuWinAttrChange(winId, 0x4000, 0x4000);
        HuPrcVSleep();
    }
}

// Open a styled window at once.
void HuWinStyledDispOn(s32 winId) {
    TextWindow *window = &HuWinData[winId];

    HuWinInputLockSet(winId, 1);
    HuSprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    if (window->imageSlot2 != 0) {
        HuSprScaleSet(window->sprGrp, window->imageSlot2, 1.0f, 1.0f);
    }
    HuWinScaleSet(winId, 1.0f, 1.0f);
    HuWinInputLockSet(winId, 0);
    HuWinAttrChange(winId, 0x4000, 0x4000);
}

// Close a styled window by shrinking it. Does nothing unless it is shown.
void HuWinStyledClose(s32 winId, s32 playSe) {
    TextWindow *window = &HuWinData[winId];
    f32 scale = 1.0f;

    if (window->attr & 0x4000) {
        HuWinInputLockSet(winId, 1);
        if (playSe) {
            if (window->attr & 0x20) {
                HuAudFXPlay(0);
            } else {
                HuAudFXPlay(0x137);
            }
        }
        while (scale > 0.0f) {
            HuSprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
            if (window->imageSlot2 != 0) {
                HuSprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
            }
            HuWinScaleSet(winId, scale, scale);
            scale -= 0.1f;
            HuPrcVSleep();
        }
        HuSprScaleSet(window->sprGrp, window->imageSlot, scale, scale);
        if (window->imageSlot2 != 0) {
            HuSprScaleSet(window->sprGrp, window->imageSlot2, scale, scale);
        }
        HuWinScaleSet(winId, scale, scale);
        HuWinInputLockSet(winId, 0);
        HuWinAttrChange(winId, 0x4000, 0);
    }
}

// Set the opacity of a styled window's background images.
void HuWinStyledTPLvlSet(s32 winId, u8 alpha) {
    TextWindow *window = &HuWinData[winId];

    HuSprAttrSet(window->sprGrp, window->imageSlot, 0x1000);
    HuSprAlphaSet(window->sprGrp, window->imageSlot, alpha);
    if (window->imageSlot2 != 0) {
        HuSprAlphaSet(window->sprGrp, window->imageSlot2, alpha);
    }
}

// Delete a styled window.
void HuWinStyledKill(s16 winId) {
    HuWinKill(winId);
}

// Set the draw priority of a styled window.
void HuWinStyledPriSet(s16 winId, s32 priority) {
    TextWindow *window = &HuWinData[winId];

    HuWinPriSet(winId, (s16)priority);
    HuSprPriSet(window->sprGrp, window->imageSlot, priority + 1);
    if (window->imageSlot2 != 0) {
        HuSprPriSet(window->sprGrp, window->imageSlot2, priority + 2);
    }
}

// Create a hidden message window with an optional portrait (-1 for none).
s32 HuWinPortraitCreate(s16 portrait, s32 x, s32 y, s32 width, s32 height, u16 flags) {
    TextWindow *window;
    s32 winId;
    s32 fullWidth = width + 2;

    if ((portrait != -1) & (height < 0x30)) {
        height = 0x30;
    }

    winId = HuWinCreate(x, y, fullWidth, height, 0, flags);
    HuWinMesSpeedSet(winId, 0);
    window = &HuWinData[winId];
    HuWinCenterPointSet(winId, fullWidth / 2, height / 2);
    HuWinPosSet(winId, (window->x + fullWidth / 2), (window->y + height / 2));
    window->imageSlot2 = portrait;

    if (portrait != -1) {
        window->imageSlot = HuWinSprAdd(winId, HuWinPortraitTbl[portrait], (0x18 - window->centerX), (0x18 - window->centerY), 0);
    }

    window->cursorX = 6;
    window->textX = 6;
    HuWinBGTPLvlSet(winId, 0xD0);
    HuWinMesPalSet(winId, 1, 0x40, 0xF0, 0xFF);
    HuWinBGColSet(winId, 0x40, 0x20, 0xB0);
    HuWinMesClear(winId);
    HuWinDispOff(winId);
    HuWinComKeyReset();
    return winId;
}

// Open a message window: widen it, then stretch it, then reveal the portrait if it has one.
void HuWinPortraitOpen(s16 winId) {
    TextWindow *window = &HuWinData[winId];
    s16 i;

    HuWinInputLockSet(winId, 1);
    if (window->imageSlot2 != -1) {
        HuSprScaleSet(window->sprGrp, window->imageSlot, 0.0f, 0.0f);
    }
    HuWinDispOn(winId);
    for (i = 1; i < 6; i++) {
        HuWinFrameScaleSet(winId, 1.0f - cosdf(i * 18.0f), 2.0f / window->h);
        HuPrcVSleep();
    }
    for (i = 1; i < 4; i++) {
        HuWinFrameScaleSet(winId, 1.0f, sindf(i * 30.0f) * 1.05f);
        HuPrcVSleep();
    }
    HuWinFrameScaleSet(winId, 1.0f, 1.0f);
    if (window->imageSlot2 != -1) {
        HuSprPosSet(window->sprGrp, window->imageSlot, 0x18 - window->centerX, 0x18 - window->centerY);
        HuSprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
        HuWinPortraitWipe(winId, 1);
    }
    HuWinInputLockSet(winId, 0);
}

extern u8 Hu3DBufNo;

// Reveal or wipe away the portrait with a growing circle.
void HuWinPortraitWipe(s16 winId, s32 open) {
    u8 *bufs[3];
    HuSprite *sprite;
    TextWindow *window;
    u8 *src;
    u8 *pal;
    u8 *dst;
    u8 clear;
    s16 i;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    s16 steps;
    f32 radius;

    window = &HuWinData[winId];
    i = 0;
    sprite = HuSprGet(window->sprGrp, window->imageSlot);
    src = sprite->res->images->pixels;
    for (i = 0; i < 3; i++) {
        bufs[i] = HuMemAllocTag(0x640, 0x7918);
        memset(bufs[i], 0, 0x640);
    }
    pal = sprite->res->palette;
    pal++;
    for (clear = 0; clear < sprite->res->palColorNum; clear++, pal += 2) {
        if (!(*pal & 1)) {
            break;
        }
    }
    if (open) {
        steps = 6;
    } else {
        steps = 3;
    }
    for (i = 1; i <= steps; i++) {
        pal = src;
        dst = bufs[Hu3DBufNo];
        radius = HuSqrtf(1800.0f) * (1.0f - cosdf(90.0f / steps * i));
        for (y = 0; y < 40; y++) {
            for (x = 0; x < 40; x++) {
                if (open) {
                    dx = x - 10;
                    dy = y - 10;
                    if (dx * dx + dy * dy < radius * radius) {
                        *dst = (pal + y * 40)[x];
                    } else {
                        *dst = clear;
                    }
                } else {
                    dx = x - 30;
                    dy = y - 30;
                    if (dx * dx + dy * dy < radius * radius) {
                        *dst = clear;
                    } else {
                        *dst = (pal + y * 40)[x];
                    }
                }
                dst++;
            }
        }
        sprite->res->images->pixels = bufs[Hu3DBufNo];
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuMemDelayedFree(bufs[i]);
    }
    sprite->res->images->pixels = src;
}

// Change the portrait, wiping the old one out and the new one in.
void HuWinPortraitChange(s16 winId, s16 portrait) {
    s16 slot;
    TextWindow *window;

    window = &HuWinData[winId];
    HuWinInputLockSet(winId, 1);
    HuWinPortraitWipe(winId, 0);
    HuWinSprKill(winId, window->imageSlot);
    slot = HuWinSprAdd(winId, HuWinPortraitTbl[portrait], 0x18 - window->centerX, 0x18 - window->centerY, 0);
    window->imageSlot = slot;
    HuSprPosSet(window->sprGrp, slot, 0x18 - window->centerX, 0x18 - window->centerY);
    HuSprScaleSet(window->sprGrp, window->imageSlot, 1.0f, 1.0f);
    HuWinPortraitWipe(winId, 1);
    HuWinInputLockSet(winId, 0);
}

// Close a message window. A non-zero second argument hides it without animation.
void HuWinPortraitClose(s16 winId, s16 instant) {
    s16 i;

    if (instant == 0) {
        HuWinMesClear(winId);

        for (i = 0; i < 5; i++) {
            HuWinScaleSet(winId, 1.0f, 1.0f - sindf(i * 18.0f));
            HuPrcVSleep();
        }

        HuWinDispOff(winId);
        HuPrcVSleep();
        return;
    }
    HuWinDispOff(winId);
}
