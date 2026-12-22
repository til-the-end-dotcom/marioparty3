#include "game/window.h"
#include "game/sprite.h"
#include "common.h"
#include "malloc.h"
#include "stdarg.h"

// Text windows (message boxes).
// D_800CC69C_main holds 16 TextWindow slots. Slots 0 and 1 are the head and tail of a linked
// list (unk62 previous, unk64 next), so callers get ids 2 to 15. unk5E == -1 means free.
// func_8005DDDC_main is the process that prints and updates every window each frame.
//
// State (unk20): 0 done, 1 printing, 2 waiting for a button at a 0xFF code, 5 choosing,
// 6 page full, waiting for a button (the page is cleared when it is pressed).
//
// Text control codes read by func_8005C190_main:
//   0 end, 1-8 color, 10 new line, 11 new page, 12/13 start and end of a choice, 14 tab,
//   15/0x16 outline on and off, 0x10/0x1A/0x20 spaces, 0x11-0x15 insert string 0 to 4,
//   0x17 short line, 0x18 skip the next byte, 0x19 default color, 0x21-0x2F icons, 0xFF wait for a button.
//
// Flag bits (unk_38): 1 choice cannot be cancelled, 2 input comes from the scripted queue,
// 4 a new page is printed over the old text instead of clearing it, 8 hidden, 0x10 ignore the
// button while in state 2 (not when the page is full), 0x20 quiet, 0x40 keep updating while paused,
// 0x80 bold, 0x100 text buffer already flipped this frame, 0x200 a button was accepted,
// 0x400 frozen, 0x4000 window is shown, 0x20000 outlined text, 0x40000 do not wait when a line
// break fills the page, 0x80000 fixed width.
//
// Sprite group members (unk_6E): 0 background, 1 text, 2 choice cursor, 3 "next" arrow,
// 4-11 added images, 12-21 icons in the text. Entries 22 to 27 of the array are cursor
// animation state, not sprites.

extern TextWindow *D_800CC69C_main;
extern u8 D_800A2150_main;
extern u8 gLanguageIndex;
extern u8 D_800A232C_main[];
extern u8 *D_800A2344_main[];
extern s16 D_800BDA50_main[12];
extern s8 D_800BDA6D_main;
extern s16 D_800BDA68_main;
extern u8 D_800CD2A4_main;
extern void *D_800CE2C4_main;
extern Process *D_800D040C_main;
extern u8 D_800D1F34_main;
extern void *D_800D1FE4_main;
extern void *D_800D4084_main;
extern u8 D_800D5206_main[5];
extern u8 D_800D5540_main;
extern u8 D_800D6A26_main;
extern s16 D_800D6B62_main;
extern s32 D_800A25D0_main[];
extern u8 D_800BDA6A_main;
extern u16 D_800BDA6C_main;
extern u16 D_800BDA6E_main;
extern u8 D_800D5206_main[5];
extern u8 D_800D5540_main;
s32 func_8005CC3C_main(TextWindow *, s32);
extern s32 D_800D209C_main;
extern u8 D_800A2194_main[];
s32 func_8005CCF0_main(TextWindow *window);
void *func_8005DAA4_main(s16);
void func_8005CE10_main(TextWindow *);
void func_80060174_main(u8 *src, u8 *dst);
void func_8005F784_main(s16, s16, s16, s16, s16);
void func_8005DD54_main(TextWindow *);
void func_8005CD84_main(TextWindow *);
s32 func_8005CC18_main(TextWindow *);
s32 func_8005CD38_main(TextWindow *);
void func_8005CEB0_main(s16);
s32 func_8005CFE0_main(s16, s16);
void func_8005D30C_main(s16, u8, u8, s16, s16);

s16 func_8005BA54_main(s16, s16);
void func_8005BB18_main(s16, f32, f32);
void func_800615B8_main(s16, s32);

// Start the window system: slot table, language strings, fonts and the update process.
void func_8005A6B0_main(void) {
    Process *process;
    void *data;
    s16 i;

    if (D_800A2150_main == 0) {
        D_800CC69C_main = HuMemMemoryAllocTemp(sizeof(TextWindow) * WINDOWS_MAX);

        for (i = 0; i < WINDOWS_MAX; i++) {
            D_800CC69C_main[i].unk5E = -1;
        }

        D_800CC69C_main[0].unk62 = -1;
        D_800CC69C_main[0].unk64 = 1;
        D_800CC69C_main[0].unk5E = 0;
        D_800CC69C_main[1].unk62 = 0;
        D_800CC69C_main[1].unk64 = -1;
        D_800CC69C_main[1].unk5E = -0x218;
        D_800D6A26_main = 0;
        D_800D1F34_main = 0;
        D_800D6B62_main = 0x2710;
        gLanguageIndex = GwCommon.languageIndex;

        if (gLanguageIndex >= LANGUAGE_MAX || gLanguageIndex == LANGUAGE_NONE) {
            gLanguageIndex = LANGUAGE_ENGLISH;
        }
        if (gLanguageIndex == LANGUAGE_JAPANESE) {
            D_800D1FE4_main = DataReadTemp(0x0000002B);
            func_80036414_main((u32)strings_japanese_ROM_START);
        } else {
            D_800D1FE4_main = DataReadTemp(0x0000002C);
            switch (gLanguageIndex) {
                case LANGUAGE_ENGLISH:
                    func_80036414_main((u32)strings_english_ROM_START);
                    break;
                case LANGUAGE_FRENCH:
                    func_80036414_main((u32)strings_french_ROM_START);
                    break;
                case LANGUAGE_GERMAN:
                    func_80036414_main((u32)strings_german_ROM_START);
                    break;
                case LANGUAGE_SPANISH:
                    func_80036414_main((u32)strings_spanish_ROM_START);
                    break;
                case LANGUAGE_ITALIAN:
                    func_80036414_main((u32)strings_italian_ROM_START);
                    break;
            }
        }

        process = omAddPrcObj(func_8005DDDC_main, 0x1001, 0x800, 0);
        D_800D040C_main = process;
        omPrcSetStatBit(process, 0xA0);

        D_800A2150_main = 1;
        D_800CB99C_main = 0;
        D_800D4084_main = DataReadTemp(0x00000029);
        D_800CE2C4_main = DataReadTemp(0x0000002A);

        for (i = 0; i < ARRAY_COUNT(D_800BDA50_main); i++) {
            D_800BDA50_main[i] = -1;
        }

        data = DataRead(0x00000033);
        D_800BDA68_main = func_80055810_main(data);
        DataClose(data);

        for (i = 0; i < ARRAY_COUNT(D_800D5206_main); i++) {
            D_800D5206_main[i] = 0;
        }

        D_800D5540_main = 0xC;
        D_800CD2A4_main = 0;
    }
}

extern u8 D_800A2154_main[];
extern u8 D_800A2174_main[];
void func_8005B238_main(u8 *buf, s32 w, s32 h);
void func_8005B040_main(u8 *buf, s16 w, s16 h);

// Open a window and return its id, or -1 if all slots are in use.
// flags: 1 no border, 2 center on screen, 4 do not clamp to the screen, 8 no background,
// 0x10 rounded corners.
s16 func_8005A968_main(s16 x, s16 y, s16 w, s16 h, s32 arg4, s16 flags) {
    TextWindow *window;
    HuSprite *sprite;
    s16 winId;
    s16 i;
    s16 grp;
    s32 size;
    s32 ww;
    s32 hh;

    for (winId = 2; winId < 16; winId++) {
        if (D_800CC69C_main[winId].unk5E == -1) {
            break;
        }
    }
    if (winId == 16) {
        return -1;
    }
    if (w & 1) {
        w++;
    }
    window = &D_800CC69C_main[winId];
    window->unk64 = 1;
    window->unk62 = D_800CC69C_main[1].unk62;
    window->unk5E = 0x7D00;
    D_800CC69C_main[D_800CC69C_main[1].unk62].unk64 = winId;
    D_800CC69C_main[1].unk62 = winId;
    window->unk40 = w;
    window->unk42 = h;
    if (flags & 2) {
        window->unk3C = (320 - w) / 2;
        window->unk3E = (240 - h) / 2;
    } else if (!(flags & 4)) {
        if (x + w > 0x128) {
            window->unk3C = 0x128 - w;
        } else {
            window->unk3C = x;
        }
        if (y + h > 0xE0) {
            window->unk3E = 0xE0 - h;
        } else {
            window->unk3E = y;
        }
    } else {
        window->unk3C = x;
        window->unk3E = y;
    }
    window->unk44 = (w + 15) & 0xFFF0;
    window->unk46 = h + 16;
    window->unkEC = window->unkF0 = 1.0f;
    window->unk4C = window->unk4E = window->unk54 = window->unk56 = 4;
    window->unk50 = w - 8;
    window->unk52 = h - 8;
    window->unk20 = 0;
    window->unk22 = 7;
    window->unk23 = 7;
    window->unk_33 = 0;
    window->unk25 = window->unk26 = 1;
    window->unk27 = 10;
    window->unk28 = 12;
    window->unk_29 = 0;
    window->unk_2A = 2;
    window->unk58 = window->unk40 - window->unk27 - 4;
    window->unk5A = window->unk42 - window->unk28;
    window->unk48 = window->unk4A = 0;
    window->unk2D = D_800A2154_main[0];
    window->unk2E = D_800A2154_main[1];
    window->unk2F = D_800A2154_main[2];
    window->unk21 = 15;
    window->unk_31 = window->unk_32 = 0;
    window->unk_38 = 0;
    window->unkD0 = NULL;
    window->unkA6 = 0;
    window->unkAC = -1;
    window->unk_35 = 12;
    for (i = 0; i < 5; i++) {
        window->unk_B8[i] = NULL;
        window->unk_B2[i] = -1;
    }
    window->unkE0[0] = NULL;
    window->unk6A = -1;
    window->unk24 = 0;
    for (i = 0; i < 0x16; i++) {
        window->unk_6E[i] = (i < 3) ? 0 : -1;
    }
    window->unk_6E[0x16] = 0;
    window->unk66 = func_80055810_main(D_800D4084_main);
    window->unk68 = func_80055810_main(D_800CE2C4_main);
    window->unk_6C = grp = HuSprGrpCreate(0x16, 5);
    func_80055458_main(grp, 0, 0x100);
    HuSprAttrReset(grp, 0, 0xFFFF);
    HuSprAttrSet(grp, 0, 0x1009000);
    func_80055024_main(grp, 0, window->unk66, 0);
    func_800550F4_main(grp, 0, 0);
    func_800554C4_main(grp, 0, -1);
    func_80054904_main(grp, 0, window->unk3C, window->unk3E);
    func_80055420_main(window->unk_6C, 0, 0x40, 0x20, 0xB0);
    sprite = HuSprGet(grp, 0);
    if (!(flags & 8)) {
        sprite->unk_84->unk00[0].unk04 = w;
        sprite->unk_84->unk00[0].unk06 = h;
        HuMemFree(sprite->unk_84->unk00[0].unk00);
        ww = w;
        hh = h;
        size = ww * hh / 2;
        sprite->unk_84->unk00[0].unk00 = window->unkDC = HuMemAlloc(size);
        memset(window->unkDC, 0xFF, size);
        if (!(flags & 1)) {
            if (flags & 0x10) {
                func_8005B238_main(window->unkDC, ww, hh);
            } else {
                func_8005B040_main(window->unkDC, w, h);
            }
        }
        func_80055458_main(grp, 0, 100);
        HuSprAttrReset(grp, 0, 0x8000);
        func_800550F4_main(grp, 0, 0);
    } else {
        func_80055458_main(grp, 0, 0);
        HuSprAttrSet(grp, 0, 0x8000);
        func_800550F4_main(grp, 0, 0);
    }
    func_80055458_main(grp, 1, 0x100);
    HuSprAttrReset(grp, 1, 0xFFFF);
    HuSprAttrSet(grp, 1, 0x1009000);
    func_80055024_main(grp, 1, window->unk68, 0);
    func_800550F4_main(grp, 1, 0);
    func_80054904_main(grp, 1, 0, 0);
    func_800554C4_main(grp, 1, 0);
    bcopy(D_800A2174_main, window, 0x20);
    for (i = 0; i < 0x16; i++) {
        HuSprPriSet(grp, i, D_800D6B62_main);
    }
    HuSprPriSet(grp, 2, D_800D6B62_main - 1);
    window->unk60 = D_800D6B62_main;
    D_800D6B62_main -= 0x20;
    window->unkAA = 0x138;
    return winId;
}


extern u8 D_800A2324_main[];

// Draw the border and corners into a 4-bit background image.
void func_8005B040_main(u8 *buf, s16 w, s16 h) {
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
        buf[i * stride] = D_800A2324_main[j];
        buf[i * stride + 1] = D_800A2324_main[j + 1];
        buf[(h - i - 1) * stride] = D_800A2324_main[j];
        buf[(h - i - 1) * stride + 1] = D_800A2324_main[j + 1];
        a = (D_800A2324_main[j] >> 4) | (D_800A2324_main[j] << 4);
        b = (D_800A2324_main[j + 1] >> 4) | (D_800A2324_main[j + 1] << 4);
        buf[i * stride + stride - 2] = b;
        buf[i * stride + stride - 1] = a;
        buf[(h - i - 1) * stride + stride - 2] = b;
        buf[(h - i - 1) * stride + stride - 1] = a;
    }
}

// Round the corners of a 4-bit background image.
void func_8005B238_main(u8 *buf, s32 width, s32 height) {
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

s16 func_8005B614_main(s32 arg0);
void func_8005CF94_main(s16 win);

// Start printing a message (an id or a pointer) in a window.
// x or y of -2 centers the text on that axis, other negative values keep the current start.
void func_8005B43C_main(s16 win, s32 mess, s16 x, s16 y) {
    TextWindow *window = &D_800CC69C_main[win];
    s16 width;

    if (window->unkD0 != NULL && window->unkD4 != 0) {
        func_800365E8_main(window->unkD0);
    }
    if (window->unk20 == 2) {
        func_8005CF94_main(win);
    }
    window->unk5C = 1;
    if ((u32)mess > 0x80000000) {
        window->unkD4 = 0;
        window->unkCC = (u8 *)mess;
    } else {
        window->unkD4 = 1;
        window->unkCC = window->unkD0 = func_800364DC_main(mess);
    }
    if (x >= 0) {
        window->unk54 = x;
    } else if (x == -2) {
        if (window->unk_38 & 0x40000) {
            func_80060848_main();
        }
        width = func_8005B614_main((s32)window->unkCC);
        D_800CD2A4_main = 0;
        window->unk54 = (window->unk40 - width) / 2;
        window->unk_38 |= 0x800;
    }
    if (y >= 0) {
        window->unk56 = y;
    } else if (y == -2) {
        window->unk56 = (window->unk42 - 0xC) / 2;
        window->unk_38 |= 0x1000;
    }
    window->unk20 = 1;
    window->unk_30 = 0;
}

// Length of a string.
s16 func_8005B5EC_main(u8 *str) {
    s32 len;

    for (len = 0; *str != 0; len++) {
        str++;
    }
    return len;
}

// Pixel width of a message.
s16 func_8005B614_main(s32 mess) {
    s16 size[4];

    func_80060394_main(1, size, mess);
    return size[0];
}

// Clear then set window flags. Setting 0x20 also sets the advance sound to 0.
void func_8005B63C_main(s16 winId, s32 clearBits, s32 setBits) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unk_38 = setBits | (window->unk_38 & ~clearBits);
    if (setBits & 0x20) {
        window->unkAA = 0;
    }
}

// Read the window flags.
s32 func_8005B68C_main(s16 winId) {
    return (s32)D_800CC69C_main[winId].unk_38;
}

// Set one of the five strings that codes 0x11 to 0x15 insert.
void func_8005B6BC_main(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &D_800CC69C_main[winId];

    if (window->unk_B8[slot] != 0) {
        if (window->usingStringIDBool[slot] != 0) {
            func_800365E8_main(window->unk_B8[slot]);
        }
    }
    // pointer check
    if (0x80000000 < mess) {
        window->usingStringIDBool[slot] = 0;
        window->unk_B8[slot] = (char *)mess;
    } else {
        window->usingStringIDBool[slot] = 1;
        window->unk_B8[slot] = func_800364DC_main(mess);
    }
    window->unk_B2[slot] = -1;
}

// Add an image to a window at x, y. Returns its sprite slot (4 to 11), or -1.
s16 func_8005B7B8_main(s16 winId, u32 dataId, s16 x, s16 y, s16 bank) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 fileId;
    void *data;
    s16 i;

    for (i = 4; i < 0xC; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0xC) {
        return -1;
    }

    data = DataRead(dataId);
    fileId = func_80055810_main(data);
    window->unk_6E[i] = fileId;
    HuMemMemoryFreePerm(data);
    func_80055024_main(window->unk_6C, i, fileId, bank);
    func_80054904_main(window->unk_6C, i, x, y);
    func_800554C4_main(window->unk_6C, i, 0);
    return i;
}

// Remove an added image.
void func_8005B8F8_main(s16 winId, s16 slot) {
    HuSprKill(func_8005BA54_main(winId, slot));
    D_800CC69C_main[winId].unk_6E[slot] = -1;
}

// Add an image that is also a choice.
s16 func_8005B974_main(s16 winId, u32 dataId, s16 x, s16 y, s16 bank) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 slot = func_8005B7B8_main(winId, dataId, x, y, bank);
    TextWindowUnkF4 *choice = &window->unkF4[window->unk_30];

    choice->unk02 = x;
    choice->unk04 = y;
    choice->unk06 = 0;
    choice->unk08 = 0;
    choice->unk00 = 1;
    window->unk_30++;
    return slot;
}

// Get the window structure for an id.
TextWindow *func_8005BA28_main(s16 winId) {
    return &D_800CC69C_main[winId];
}

// Sprite file id held in a slot of the window.
s16 func_8005BA54_main(s16 winId, s16 slot) {
    TextWindow *window = &D_800CC69C_main[winId];

    return window->unk_6E[slot];
}

// Move a window.
void func_8005BA90_main(s16 winId, s16 x, s16 y) {
    TextWindow *window;

    window = &D_800CC69C_main[winId];

    func_80054904_main(window->unk_6C, 0, x, y);
    window->unk3C = x;
    window->unk3E = y;
}

// Scale the whole window.
void func_8005BB18_main(s16 winId, f32 x, f32 y) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 22; i++) {
        HuSprScaleSet(window->unk_6C, i, x, y);
    }
}

// Scale the window but not the added images (slots 4 to 11).
void func_8005BBC0_main(s16 winId, f32 x, f32 y) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    window->unkEC = x;
    window->unkF0 = y;
    for (i = 0; i < 4; i++) {
        HuSprScaleSet(window->unk_6C, i, x, y);
    }
    for (i = 12; i < 22; i++) {
        HuSprScaleSet(window->unk_6C, i, x, y);
    }
}

// Set the center point that the window scales and turns around.
void func_8005BCA4_main(s16 winId, s16 x, s16 y) {
    TextWindow *window = &D_800CC69C_main[winId];
    HuSprite *sprite;
    s16 i;

    window->unk48 = x;
    window->unk4A = y;
    sprite = HuSprGet(window->unk_6C, 0);
    sprite->unk_84->unk00->unk08 = x;
    sprite->unk_84->unk00->unk0A = y;
    sprite = HuSprGet(window->unk_6C, 1);
    for (i = 0; i < sprite->unk_84->unk12; i++) {
        sprite->unk_84->unk00[i].unk08 = x;
        sprite->unk_84->unk00[i].unk0A = y;
    }
}

// Rotate the window background.
void func_8005BDA8_main(s16 winId, f32 degrees) {
    TextWindow *window;

    window = &D_800CC69C_main[winId];
    func_800552DC_main(window->unk_6C, 0, degrees);
}

// Set the text speed: frames per character. 0 prints at once.
void func_8005BDFC_main(s16 winId, s32 speed) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unk25 = speed;
    window->unk26 = speed;
}

// Set the draw priority of the window.
void func_8005BE30_main(s16 winId, s32 priority) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    window->unk60 = priority;
    for (i = 0; i < 22; i++) {
        HuSprPriSet(window->unk_6C, i, priority);
    }
    if (window->unk6A != -1) {
        HuSprPriSet(window->unk_6C, 2, priority - 1);
    }
}

// Set the background opacity. 0 hides it.
void func_8005BEE0_main(s16 winId, s16 alpha) {
    TextWindow *window;

    window = &D_800CC69C_main[winId];

    if (alpha == 0) {
        HuSprAttrSet(window->unk_6C, 0, 0x8000);
    } else {
        HuSprAttrReset(window->unk_6C, 0, 0x8000);
    }
    func_80055458_main(window->unk_6C, 0, alpha & 0xFFFF);
}

// Set the opacity of the text and its icons.
void func_8005BF70_main(s16 winId, s32 alpha) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    func_80055458_main(window->unk_6C, 1, alpha);
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            func_80055458_main(window->unk_6C, i, alpha);
        }
    }
}

// Set the text color, current and default.
void func_8005C02C_main(s16 winId, s32 color) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unk22 = color;
    window->unk23 = color;
}

// Change one text palette color (palette entry color + 1).
void func_8005C060_main(s16 winId, u8 color, u8 r, u8 g, u8 b) {
    TextWindow *window = &D_800CC69C_main[winId];
    HuSprite *sprite = HuSprGet(window->unk_6C, 1);
    void *buf;

    window->unk_00[color + 1] = ((r << 8) & 0xF800) | ((g << 3) & 0x7C0) | ((b >> 2) & 0x3E) | 1;
    buf = HuMemAlloc(0x20);
    bcopy(window->unk_00, buf, 0x20);
    func_80019C00_main(sprite->unk_84->unk0C);
    sprite->unk_84->unk0C = buf;
}

// Change the first text palette color.
void func_8005C154_main(s16 winId, s32 r, s32 g, s32 b) {
    func_8005C060_main(winId, 0, r & 0xFF, g & 0xFF, b & 0xFF);
}

// Print as much of the message as the text speed allows this frame.
// Returns 0 once the message has ended.
s32 func_8005C190_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    TextWindowUnkF4 *choice;
    u8 *p;
    s16 skipColor = 0;
    s16 x;
    s16 w;
    u8 c;

    if ((u8)window->unk25 == 0xFF) {
        return 1;
    }
    while (window->unk5C >= (u8)window->unk26) {
        while (*window->unkCC < 0x21) {
            if (*window->unkCC == 0) {
                if (window->unkAC >= 0) {
                    if (window->unk_B2[window->unkAC] != -1) {
                        window->unk22 = window->unk_B2[5];
                    }
                    window->unkAC = -1;
                    window->unkCC = window->unkD8;
                    continue;
                }
                if (window->unkD4 != 0) {
                    func_800365E8_main(window->unkD0);
                }
                window->unkD0 = NULL;
                window->unk20 = 0;
                return 0;
            }
            if (*window->unkCC < 9) {
                if (window->unkAC == -1 && skipColor != 0) {
                    skipColor--;
                } else {
                    window->unk22 = *window->unkCC - 1;
                    skipColor = 0;
                    if (window->unkAC != -1) {
                        skipColor = (window->unkCC[1] == 0) * 2;
                    }
                }
            }
            if (*window->unkCC >= 0x11 && *window->unkCC <= 0x15) {
                window->unkAC = *window->unkCC - 0x11;
                if (window->unk_B8[window->unkAC] != NULL) {
                    window->unkCC++;
                    window->unkD8 = window->unkCC;
                    window->unkCC = window->unk_B8[window->unkAC];
                    if (window->unk_B2[window->unkAC] != -1) {
                        window->unk_B2[5] = window->unk22;
                        window->unk22 = window->unk_B2[window->unkAC];
                    }
                    continue;
                }
                window->unkAC = -1;
            }
            if (window->unk_38 & 4) {
                p = window->unkCC;
                if (*p == 0x10 || *p == 0x20 || *p == 0x1A) {
                    if (*window->unkCC == 0x1A) {
                        *window->unkCC = 0x60;
                    } else {
                        *window->unkCC = 0x40;
                    }
                    break;
                }
            }
            switch (*window->unkCC) {
            case 0x10:
            case 0x1A:
            case 0x20:
                if (gLanguageIndex == 1 || *window->unkCC == 0x1A || (window->unk_38 & 0x80000)) {
                    window->unk_34 = 10;
                } else {
                    window->unk_34 = 4;
                }
                window->unkCC++;
                if (func_8005CC18_main(window) == 0) {
                    window->unk20 = 6;
                    func_8005CEB0_main(winId);
                    return 1;
                }
                continue;
            case 10:
                if (!(window->unk_38 & 0x40000) && func_8005CCF0_main(window) == 0 && window->unkCC[1] != 0) {
                    window->unk20 = 6;
                    func_8005CEB0_main(winId);
                    window->unkCC++;
                    return 1;
                }
                break;
            case 0x17:
                if (!(window->unk_38 & 0x40000) && func_8005CD38_main(window) == 0) {
                    window->unkCC++;
                    return 1;
                }
                break;
            case 11:
                if (window->unk_38 & 4) {
                    func_8005CE10_main(window);
                } else if (window->unkAC < 0 && !(window->unk_38 & 0x1800)) {
                    func_8005CD84_main(window);
                }
                break;
            case 12:
                choice = &window->unkF4[window->unk_30];
                choice->unk02 = window->unk54 - window->unk48;
                choice->unk04 = window->unk56 - window->unk4A;
                window->unk26 = 0;
                window->unk5C = 0;
                break;
            case 13:
                choice = &window->unkF4[window->unk_30];
                choice->unk06 = window->unk54 - choice->unk02;
                choice->unk08 = window->unk56 - choice->unk04 + window->unk28;
                choice->unk00 = 0;
                window->unk26 = window->unk25;
                window->unk_30++;
                if (window->unk_30 >= 0x18) {
                    osSyncPrintf("Select Max Over!\n");
                    window->unk_30--;
                }
                break;
            case 14:
                x = window->unk54 - window->unk4C;
                w = (x + window->unk_35) / window->unk_35 * window->unk_35;
                if (w < window->unk50) {
                    window->unk54 = w + window->unk4C;
                }
                break;
            case 15:
                window->unk_38 |= 0x20000;
                break;
            case 0x16:
                window->unk_38 &= ~0x20000;
                break;
            case 0x18:
                window->unkCC++;
                break;
            case 0x19:
                if (window->unkAC == -1 && skipColor != 0) {
                    skipColor--;
                } else {
                    window->unk22 = window->unk23;
                }
                break;
            }
            window->unkCC++;
        }
        if (*window->unkCC >= 0x21 && *window->unkCC < 0x30) {
            x = window->unk_29 + func_8005CFE0_main(winId, *window->unkCC - 0x21);
            window->unkCC++;
            if (func_8005CC3C_main(window, x) == 0) {
                window->unk20 = 6;
                func_8005CEB0_main(winId);
                return 1;
            }
            continue;
        }
        if (*window->unkCC == 0xFF) {
            window->unk20 = 2;
            func_8005CEB0_main(winId);
            window->unkCC++;
            return 1;
        }
        window->unk5C -= (u8)window->unk26;
        if (window->unk56 + window->unk28 > window->unk4E + window->unk52) {
            window->unk20 = 6;
            func_8005CEB0_main(winId);
            return 1;
        }
        if (*window->unkCC >= 0x30) {
            if ((window->unk_38 & 0x10000) && *window->unkCC >= 0x30 && *window->unkCC <= 0x39) {
                *window->unkCC += 0x70;
            }
            if (window->unk_38 & 0x80) {
                if ((u8)window->unk22 != 0) {
                    func_8005D30C_main(winId, *window->unkCC, 0, window->unk54 + 2, window->unk56 + 1);
                }
                func_8005D30C_main(winId, *window->unkCC, window->unk22, window->unk54, window->unk56);
                func_8005D30C_main(winId, *window->unkCC, window->unk22, window->unk54 + 1, window->unk56);
            } else if (window->unk_38 & 0x20000) {
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk54, window->unk56 - 1);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk54, window->unk56 + 1);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk54 + 1, window->unk56);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk54 - 1, window->unk56);
                func_8005D30C_main(winId, *window->unkCC, window->unk22, window->unk54, window->unk56);
            } else {
                if ((u8)window->unk22 != 0) {
                    func_8005D30C_main(winId, *window->unkCC, 0, window->unk54 + 1, window->unk56 + 1);
                }
                func_8005D30C_main(winId, *window->unkCC, window->unk22, window->unk54, window->unk56);
            }
        }
        window->unkCC++;
        if (*window->unkCC >= 0x80 && *window->unkCC <= 0x81) {
            if (window->unk_38 & 0x20000) {
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk27 + window->unk54 - 3, window->unk56 - 2);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk27 + window->unk54 - 3, window->unk56);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk27 + window->unk54 - 4, window->unk56 - 1);
                func_8005D30C_main(winId, *window->unkCC, window->unk_33, window->unk27 + window->unk54 - 2, window->unk56 - 1);
            } else if ((u8)window->unk22 != 0) {
                func_8005D30C_main(winId, *window->unkCC, 0, window->unk27 + window->unk54 - 2, window->unk56);
            }
            func_8005D30C_main(winId, *window->unkCC, window->unk22, window->unk27 + window->unk54 - 3, window->unk56 - 1);
            window->unkCC++;
        }
        if (func_8005CC18_main(window) == 0) {
            return 1;
        }
    }
    window->unk5C++;
    return 1;
}

// Move the cursor past the last character, wrapping if needed.
s32 func_8005CC18_main(TextWindow *window) {
    return func_8005CC3C_main(window, window->unk_34 + window->unk_29);
}

// Move the cursor right, then start a new line if the next character does not fit.
s32 func_8005CC3C_main(TextWindow *window, s32 advance) {
    s32 nextWidth;

    D_800D209C_main = (s16)advance;
    window->unk54 = advance + window->unk54;
    if (gLanguageIndex == LANGUAGE_JAPANESE) {
        nextWidth = window->unk27;
    } else if (window->unk_38 & 0x80000) {
        nextWidth = 10;
    } else {
        nextWidth = D_800A2194_main[*window->unkCC];
    }
    if (nextWidth + window->unk54 > window->unk4C + window->unk50 && *window->unkCC >= 0x20) {
        return func_8005CCF0_main(window);
    }
    return 1;
}

// Start a new line. Returns false if the page is full.
s32 func_8005CCF0_main(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += window->unk28 + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

// Start a new short line. Returns false if the page is full.
s32 func_8005CD38_main(TextWindow *window) {
    window->unk54 = window->unk4C;
    window->unk56 += (window->unk28 >> 2) + window->unk_2A;
    return window->unk56 + window->unk28 <= window->unk4E + window->unk52;
}

// Clear the text of the current page.
void func_8005CD84_main(TextWindow *window) {
    void *buf;

    func_8005DD54_main(window);
    buf = func_8005DAA4_main(((u32)window - (u32)D_800CC69C_main) / sizeof(TextWindow));
    if (window->unkE0[0] != NULL) {
        memset(buf, 0, window->unk44 * window->unk46 / 2);
    }
    func_8005CE10_main(window);
}

// Put the cursor back at the top and remove choices and icons.
void func_8005CE10_main(TextWindow *window) {
    s16 i;

    window->unk54 = window->unk4C;
    window->unk56 = window->unk4E;
    window->unk_30 = 0;
    window->unk_6E[22] = 0;
    for (i = 12; i < 22; i++) {
        if (window->unk_6E[i] != -1) {
            HuSprAttrSet(window->unk_6C, i, 0x8000);
            window->unk_6E[i] = -1;
        }
    }
}

// Show the "next" arrow.
void func_8005CEB0_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];

    func_80055024_main(window->unk_6C, 3, D_800BDA68_main, 0);
    HuSprAttrReset(window->unk_6C, 3, 0xFFFF);
    HuSprAttrSet(window->unk_6C, 3, 0x1000000);
    HuSprPriSet(window->unk_6C, 3, window->unk60 - 1);
    func_80054904_main(window->unk_6C, 3, window->unk58 - window->unk48, window->unk5A - window->unk4A);
    if (window->unk_38 & 8) {
        HuSprAttrSet(window->unk_6C, 3, 0x8000);
    }
}

// Hide the "next" arrow.
void func_8005CF94_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];

    HuSprAttrSet(window->unk_6C, 3, 0x8000);
}

typedef struct UnkWinIconTbl {
    /* 0x00 */ u32 file;
    /* 0x04 */ u32 fileAlt;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ char unkA[2];
} UnkWinIconTbl;

extern UnkWinIconTbl D_800A2294_main[];

// Place an icon in the text at the cursor. Returns its width.
s32 func_8005CFE0_main(s16 winId, s16 icon) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 fileId;
    void *data;
    s16 i;
    u8 r, g, b;

    fileId = D_800BDA50_main[icon];
    if (fileId == -1) {
        if (window->unk_38 & 0x2000) {
            data = DataRead(D_800A2294_main[icon].file);
        } else {
            data = DataRead(D_800A2294_main[icon].fileAlt);
        }
        D_800BDA50_main[icon] = fileId = func_80055810_main(data);
        HuMemMemoryFreePerm(data);
    }
    for (i = 0xC; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            continue;
        }
        break;
    }
    if (i >= 0x16) {
        return 0;
    }
    window->unk_6E[i] = fileId;
    HuSprAttrSet(window->unk_6C, i, 0x1000);
    func_80055024_main(window->unk_6C, i, fileId, D_800A2294_main[icon].unk8);
    func_80054904_main(window->unk_6C, i, window->unk54 - window->unk48, window->unk56 - window->unk4A);
    func_800554C4_main(window->unk_6C, i, 0);
    if ((u8)window->unk22 == 0) {
        func_80055420_main(window->unk_6C, i, 0, 0, 0);
    } else if (window->unk_38 & 0x2000) {
        func_80055420_main(window->unk_6C, i, 0x61, 0x61, 0xF8);
    } else {
        func_80055420_main(window->unk_6C, i, 0x38, 0xF8, 0x25);
    }
    if (window->unk_38 & 8) {
        HuSprAttrSet(window->unk_6C, i, 0x8000);
    } else {
        HuSprAttrReset(window->unk_6C, i, 0x8000);
    }
    return D_800A2294_main[icon].unk9;
}

// Clear the text of a window.
void func_8005D294_main(s16 winId) {
    func_8005CD84_main(&D_800CC69C_main[winId]);
}

// Do not wait when a line break fills the page.
void func_8005D2D4_main(s16 winId) {
    func_8005B63C_main(winId, 0x40000, 0x40000);
}

// Ignore line breaks in the next message measurement.
void func_8005D2FC_main(void) {
    D_800CD2A4_main = 1;
}

void func_8005D83C_main(s16 id, s16 x, s16 y, s16 w, s16 h);

#define PIXELS(addr) (*(u8 *)(addr))

// Draw one character into the text buffer at x, y.
void func_8005D30C_main(s16 winId, u8 ch, u8 color, s16 x, s16 y) {
    TextWindow *window = &D_800CC69C_main[winId];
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

    func_8005DD14_main(winId);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    buf = func_8005DAA4_main(winId);
    src = (u8 *)D_800D1FE4_main + ((s32 *)D_800D1FE4_main)[2];
    temp = ch;
    glyph = temp - 0x30;
    src += glyph * 60;
    rows = 12;
    rowBytes = 5;
    width = 10;
    if (gLanguageIndex != LANGUAGE_JAPANESE && !(window->unk_38 & 0x80000)) {
        width = D_800A2194_main[temp];
    }
    window->unk_34 = width;
    if (((window->unk_38 >> 2) & 1) && ch != 0x80 && ch != 0x81 && color == 0) {
        func_8005D83C_main(winId, x - 1, y - 2, width + (window->unk_29 + 3), 14);
    }
    temp = (s32)buf + (x + y * window->unk44) / 2;
    stride = window->unk44 / 2;
    bg = window->unk_33 + 1;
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
void func_8005D83C_main(s16 winId, s16 x, s16 y, s16 w, s16 h) {
    TextWindow *window = &D_800CC69C_main[winId];
    u8 *p;
    s16 i, j;

    func_8005DD14_main(winId);
    if (y < 0) {
        y = 0;
    }
    if (x < 0) {
        x = 0;
    }
    if (window->unkE0[0] != NULL) {
        p = (u8 *)func_8005DAA4_main(winId) + (x + y * window->unk44) / 2;
        if (x & 1) {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] &= 0xF0;
                    p[j + 1] &= 0xF;
                }
                p += window->unk44 / 2;
            }
        } else {
            for (i = 0; i < h; i++) {
                for (j = 0; j < w / 2; j++) {
                    p[j] = 0;
                }
                p += window->unk44 / 2;
            }
        }
    }
}

// Get the text buffer being drawn. The three buffers are allocated on first use.
void *func_8005DAA4_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 sprId = window->unk_6C;
    HuSprite *sprite;
    s16 w;
    s16 h;
    s16 i;

    if (window->unkE0[0] != NULL) {
        return HuSprGet(sprId, 1)->unk_84->unk00[window->unk24].unk00;
    } else {
        w = window->unk44;
        h = window->unk46;
        sprite = HuSprGet(sprId, 1);
        for (i = 0; i < 3; i++) {
            HuMemFree(sprite->unk_84->unk00[i].unk00);
            sprite->unk_84->unk00[i].unk04 = w;
            sprite->unk_84->unk00[i].unk06 = window->unk42;
            sprite->unk_84->unk00[i].unk00 = window->unkE0[i] = HuMemAlloc(w * h / 2);
            memset(window->unkE0[i], 0, w * h / 2);
        }
        HuMemFree(sprite->unk_84->unk0C);
        sprite->unk_84->unk0C = HuMemAlloc(0x20);
        bcopy(window, sprite->unk_84->unk0C, 0x20);
        if (!(window->unk_38 & 8)) {
            HuSprAttrReset(sprId, 1, 0x8000);
        }
    }
    return sprite->unk_84->unk00[window->unk24].unk00;
}

// Show the buffer just drawn and move on to the next one.
void func_8005DC94_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];

    func_80054FF8_main(window->unk_6C, 1, window->unk24);
    window->unk24++;
    if (window->unk24 >= 3) {
        window->unk24 = 0;
    }
    window->unk_38 &= ~0x100;
}

// Carry the previous text into the current buffer before drawing.
void func_8005DD14_main(s16 winId) {
    func_8005DD54_main(&D_800CC69C_main[winId]);
}

// Copy the previous buffer to the current one, once per frame.
void func_8005DD54_main(TextWindow *window) {
    u8 prevBuf;

    if (window->unk24 != 0) {
        prevBuf = window->unk24 - 1;
    } else {
        prevBuf = 2;
    }
    if (!(window->unk_38 & 0x100)) {
        window->unk_38 |= 0x100;
        if (window->unkE0[0] != NULL) {
            bcopy(window->unkE0[prevBuf], window->unkE0[window->unk24], window->unk44 * window->unk46 / 2);
        }
    }
}

extern u8 D_800D6A90_main;
s32 func_8005C190_main(s16);
s32 func_8005E348_main(s16);
void func_8005EEE4_main(TextWindow *, TextWindowUnkF4 *);
s16 func_8005F918_main(TextWindow *);

// Window process: every frame, print, take input and animate each open window.
void func_8005DDDC_main(void) {
    TextWindow *window;
    s16 winId;
    s16 btn;

    while (TRUE) {
        HuPrcVSleep();
        winId = D_800CC69C_main[0].unk64;
        while (D_800CC69C_main[winId].unk64 != -1) {
            window = &D_800CC69C_main[winId];
            if ((window->unk_38 & 0x400) || ((D_800CB99C_main == 0 || (window->unk_38 & 0x40)) && func_80049F98_main() + D_800D6A90_main != 0)) {
                if (window->unk_38 & 0x100) {
                    func_8005DC94_main(winId);
                }
                winId = D_800CC69C_main[winId].unk64;
                continue;
            }
            window->unk_38 &= ~0x200;
            switch (window->unk20) {
                case 1:
                    func_8005C190_main(winId);
                    break;
                case 2:
                case 6:
                    if (!(window->unk_38 & 0x10) || window->unk20 == 6) {
                        btn = func_8005F918_main(window);
                        if ((btn & 0xC000) || (btn & window->unkA6)) {
                            if (window->unkAA != -1) {
                                HuAudFXPlay(window->unkAA);
                            }
                            if (window->unk20 == 6) {
                                func_8005D294_main(winId);
                            }
                            window->unk20 = 1;
                            window->unk_38 |= 0x200;
                            window->unkA8 = btn;
                            func_8005CF94_main(winId);
                        }
                    }
                    break;
                case 5:
                    if (func_8005E348_main(winId) == 0) {
                        window->unk20 = 0;
                    }
                    break;
            }
            if (window->unk_38 & 0x100) {
                func_8005DC94_main(winId);
            }
            func_8005EEE4_main(window, &window->unkF4[window->unk_31]);
            winId = D_800CC69C_main[winId].unk64;
        }
    }
}

// State of one window, or all states combined when winId is -1.
s16 func_8005E0C0_main(s16 winId) {
    s16 other;
    s16 flags = 0;

    if (winId != -1) {
        return D_800CC69C_main[winId].unk20;
    }
    other = D_800CC69C_main[0].unk64;
    while (D_800CC69C_main[other].unk64 != -1) {
        flags |= D_800CC69C_main[other].unk20;
        other = D_800CC69C_main[other].unk64;
    }
    return flags;
}

// Set the tab width of a window.
void func_8005E1A8_main(s16 winId, s16 width) {
    D_800CC69C_main[winId].unk_35 = width;
}

// Let the player pick a choice and wait. Returns its number, -1 if cancelled or if
// there are none. noCancel stops B from cancelling.
s32 func_8005E1D8_main(s16 winId, s16 initial, s32 noCancel) {
    TextWindow *window = &D_800CC69C_main[winId];
    void *data;

    if (window->unk_30 == 0) {
        return -1;
    }
    if (window->unk6A == -1) {
        data = DataRead(0x30);
        window->unk6A = func_80055810_main(data);
        HuMemMemoryFreePerm(data);
        func_80055024_main(window->unk_6C, 2, window->unk6A, 0);
        func_80055458_main(window->unk_6C, 2, 0x100);
        HuSprAttrReset(window->unk_6C, 2, 0xFFFF);
        HuSprAttrSet(window->unk_6C, 2, 0x1009000);
        HuSprPriSet(window->unk_6C, 2, window->unk60 - 1);
    }
    if (noCancel != 0) {
        window->unk_38 |= 1;
    }
    window->unk_31 = initial;
    window->unk20 = 5;
    window->unk_6E[22] = 1;
    window->unk_6E[27] = 0;
    while (func_8005E0C0_main(winId) == 5) {
        HuPrcVSleep();
    }
    return window->unk_31;
}

#define SET_CHOICE(window, no)                            \
    do {                                                  \
        (window)->unk_31 = (window)->unk_32 = (no);       \
    } while (0)

// Handle input while choosing: move to the nearest choice in the pressed direction,
// confirm or cancel. Returns 0 when finished.
s32 func_8005E348_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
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

    cur = window->unk_31;
    sel = cur;
    dir = -1;
    if (window->unk_6E[22] != 3) {
        btn = func_8005F918_main(window);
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
    cx = window->unkF4[cur].unk02;
    cy = window->unkF4[cur].unk04;
    dist2 = dist = 100000.0f;
    count = window->unk_30;
    switch (dir) {
    case 0:
        for (i = 0; i < count; i++) {
            if (i != cur && window->unkF4[i].unk04 == cy && window->unkF4[i].unk02 < cx) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == cy && window->unkF4[i].unk02 < cx) {
                    f = cx - window->unkF4[i].unk02;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = -1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == cy && window->unkF4[i].unk02 > best) {
                    best = window->unkF4[i].unk02;
                    sel = i;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            if (i != cur && window->unkF4[i].unk04 < cy) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 < cy) {
                    d = cy - window->unkF4[i].unk04;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->unkF4[i].unk02;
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
                if (i != cur && window->unkF4[i].unk04 > best) {
                    best = window->unkF4[i].unk04;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == best) {
                    d2 = cx - window->unkF4[i].unk02;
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
            if (i != cur && window->unkF4[i].unk04 == cy && cx < window->unkF4[i].unk02) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == cy && cx < window->unkF4[i].unk02) {
                    f = window->unkF4[i].unk02 - cx;
                    if (f < dist) {
                        dist = f;
                        sel = i;
                    }
                }
            }
        } else {
            best = 1000;
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == cy && window->unkF4[i].unk02 < best) {
                    best = window->unkF4[i].unk02;
                    sel = i;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            if (i != cur && cy < window->unkF4[i].unk04) {
                break;
            }
        }
        if (i != count) {
            for (i = 0; i < count; i++) {
                if (i != cur && cy < window->unkF4[i].unk04) {
                    d = window->unkF4[i].unk04 - cy;
                    f = d;
                    if (f <= dist) {
                        if (f < dist) {
                            dist2 = 100000.0f;
                        }
                        d2 = cx - window->unkF4[i].unk02;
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
                if (i != cur && window->unkF4[i].unk04 < best) {
                    best = window->unkF4[i].unk04;
                }
            }
            dist2 = 100000.0f;
            for (i = 0; i < count; i++) {
                if (i != cur && window->unkF4[i].unk04 == best) {
                    d2 = cx - window->unkF4[i].unk02;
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
    if (window->unk_31 != sel) {
        temp = (s32)&window->unkF4[window->unk_31];
        SET_CHOICE(window, sel);
        window->unk_6E[22] = 3;
        window->unk_6E[23] = ((TextWindowUnkF4 *)temp)->unk02 - 12;
        window->unk_6E[24] = ((TextWindowUnkF4 *)temp)->unk04 + 8;
        temp = (s32)&window->unkF4[sel];
        window->unk_6E[25] = ((TextWindowUnkF4 *)temp)->unk02 - 12;
        window->unk_6E[26] = ((TextWindowUnkF4 *)temp)->unk04 + 8;
        window->unk_6E[27] = 0;
        if (window->unk_38 & 0x20) {
            HuAudFXPlay(0);
        } else {
            HuAudFXPlay(1);
        }
    }
    temp = window->unk_38;
    i = !(temp & 1) << 14;
    if (btn & 0x8000) {
        if (window->unkF4[window->unk_31].unk00 == 2) {
            if (window->unkAA != -1) {
                if (window->unk_38 & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(5);
                }
            }
            return 1;
        } else {
            window->unk_6E[22] = 4;
            window->unk_6E[27] = 0;
            if (window->unkAA != -1) {
                if (window->unk_38 & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(3);
                }
            }
            window->unk_38 |= 0x200;
            window->unkA8 = btn;
            return 0;
        }
    } else if ((btn & i) || (btn & window->unkA6)) {
        window->unk_6E[22] = 0;
        window->unk_6E[27] = 0;
        window->unk_31 = -1;
        if (btn & i) {
            if (window->unkAA != -1) {
                if (window->unk_38 & 0x20) {
                    HuAudFXPlay(0);
                } else {
                    HuAudFXPlay(4);
                }
            }
        }
        window->unk_38 |= 0x200;
        window->unkA8 = btn;
        return 0;
    }
    return 1;
}

// Animate the choice cursor.
void func_8005EEE4_main(TextWindow *window, TextWindowUnkF4 *choice) {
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
    x = choice->unk02 - 12;
    y = choice->unk04 + 8;
    sx = sy;
    switch (window->unk_6E[22]) {
        case 0:
            if (window->unk6A == -1) {
                return;
            }
            HuSprAttrSet(window->unk_6C, 2, 0x8000);
            return;
        case 1:
            if (window->unk_38 & 0x8000) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                sy = window->unk_6E[27] / 8.0f;
                window->unk_6E[27]++;
                sx = sy;
                if (window->unk_6E[27] >= 8) {
                    window->unk_6E[27] = 0;
                    window->unk_6E[22] = 2;
                }
            }
            break;
        case 3:
            window->unk_6E[27]++;
            dx = window->unk_6E[25] - window->unk_6E[23];
            dy = window->unk_6E[26] - window->unk_6E[24];
            len = HuSqrtf(dx * dx + dy * dy);
            ox = dx / len * 10.0f * window->unk_6E[27];
            oy = dy / len * 10.0f * window->unk_6E[27];
            dx = window->unk_6E[23] + ox - window->unk_6E[25];
            dy = window->unk_6E[24] + oy - window->unk_6E[26];
            if (dx * dx + dy * dy < 100.0f) {
                x = window->unk_6E[25];
                y = window->unk_6E[26];
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            } else {
                x = window->unk_6E[23] + ox;
                y = window->unk_6E[24] + oy;
            }
            break;
        case 2:
            window->unk_6E[27] = window->unk_6E[27] + 10.0f;
            if (window->unk_6E[27] >= 181) {
                window->unk_6E[27] = 0;
            }
            x += sindf(window->unk_6E[27]) * 4.0f;
            break;
        case 4:
            if (window->unk_38 & 0x8000) {
                sy = 0.0f;
            } else if (window->unk_6E[27] >= 11) {
                sy = 1.3333334f;
            } else {
                sy = ++window->unk_6E[27] / 30.0f + 1.0f;
            }
            sx = sy;
            break;
        case 5:
            if (--window->unk_6E[27] == 0) {
                window->unk_6E[27] = 0;
                window->unk_6E[22] = 2;
            }
            break;
    }
    if (sx == 0.0f || sy == 0.0f) {
        HuSprAttrSet(window->unk_6C, 2, 0x8000);
        return;
    }
    dy = 0.8f;
    dx = sx * dy;
    HuSprScaleSet(window->unk_6C, 2, dx * window->unkEC, (dy = sy * dy) * window->unkF0);
    func_80054904_main(window->unk_6C, 2, dx = x / dx * window->unkEC, dy = y / dy * window->unkF0);
    if (!(window->unk_38 & 8)) {
        HuSprAttrReset(window->unk_6C, 2, 0x8000);
    }
}

// Close a window and free everything it holds.
void func_8005F364_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    if (window->unkD0 != NULL && window->unkD4 != 0) {
        func_800365E8_main(window->unkD0);
    }
    for (i = 0; i < 5; i++) {
        if (window->unk_B8[i] != NULL && window->usingStringIDBool[i] != 0) {
            func_800365E8_main(window->unk_B8[i]);
        }
    }
    HuSprGrpKill(window->unk_6C);
    HuSprKill(window->unk66);
    HuSprKill(window->unk68);
    for (i = 4; i < 12; i++) {
        if (window->unk_6E[i] != -1) {
            HuSprKill(func_8005BA54_main(winId, i));
        }
    }
    if (window->unk6A != -1) {
        HuSprKill(window->unk6A);
    }
    window->unk5E = -1;
    D_800CC69C_main[window->unk64].unk62 = window->unk62;
    D_800CC69C_main[window->unk62].unk64 = window->unk64;
    D_800D6B62_main += 0x20;
}

// Close all windows and shut the window system down.
void func_8005F524_main(void) {
    s16 i;

    if (D_800A2150_main != 0) {
        for (i = D_800CC69C_main[0].unk64; D_800CC69C_main[i].unk64 != -1; i = D_800CC69C_main[i].unk64) {
            func_8005F364_main(i);
        }
        DataCloseTemp(D_800D1FE4_main);
        DataCloseTemp(D_800D4084_main);
        DataCloseTemp(D_800CE2C4_main);
        HuMemMemoryFreeTemp(D_800CC69C_main);
        omDelPrcObj(D_800D040C_main);
        D_800A2150_main = 0;
        for (i = 0; i < 12; i++) {
            if (D_800BDA50_main[i] != -1) {
                HuSprKill(D_800BDA50_main[i]);
            }
        }
        HuSprKill(D_800BDA68_main);
    }
}

// Queue scripted input: nothing for delay frames, then the buttons for one frame.
// A value of -1 means that controller is read normally.
void func_8005F698_main(s16 pad0, s16 pad1, s16 pad2, s16 pad3, u8 delay) {
    func_8005F784_main(-(pad0 == -1), -(pad1 == -1), -(pad2 == -1), -(pad3 == -1), delay);
    func_8005F784_main(pad0, pad1, pad2, pad3, 1);
}

// Queue scripted input for one frame.
void func_8005F744_main(s16 pad0, s16 pad1, s16 pad2, s16 pad3) {
    func_8005F784_main(pad0, pad1, pad2, pad3, 1);
}

typedef struct UnkStruct_800CDA88 {
    /* 0x00 */ s16 unk0[4];
    /* 0x08 */ s16 unk8;
} UnkStruct_800CDA88; // size: 0xA

extern UnkStruct_800CDA88 D_800CDA88_main[];

// Add one entry to the scripted input queue.
void func_8005F784_main(s16 pad0, s16 pad1, s16 pad2, s16 pad3, s16 frames) {
    D_800CDA88_main[D_800D1F34_main].unk0[0] = pad0;
    D_800CDA88_main[D_800D1F34_main].unk0[1] = pad1;
    D_800CDA88_main[D_800D1F34_main].unk0[2] = pad2;
    D_800CDA88_main[D_800D1F34_main].unk0[3] = pad3;
    D_800CDA88_main[D_800D1F34_main].unk8 = frames;
    D_800D1F34_main = (D_800D1F34_main + 1) & 0x1F;
}

// Read the buttons at the front of the scripted input queue.
void func_8005F7F4_main(u16 *buf) {
    UnkStruct_800CDA88 *queue;
    UnkStruct_800CDA88 *entry;
    s32 head;
    s16 i;

    if (D_800D6A26_main == D_800D1F34_main) {
        buf[0] = buf[1] = buf[2] = buf[3] = 0;
    } else {
        i = 0;
        head = D_800D6A26_main;
        queue = D_800CDA88_main;
        entry = &queue[head];
        for (; i < 4; i++) {
            buf[i] = entry->unk0[i];
            if ((s16)buf[i] == -1) {
                buf[i] = D_800D0590_main[i];
            }
        }
        D_800CDA88_main[D_800D6A26_main].unk8--;
        if (D_800CDA88_main[D_800D6A26_main].unk8 == 0) {
            D_800D6A26_main = (D_800D6A26_main + 1) & 0x1F;
        }
    }
}

// Empty the scripted input queue.
void func_8005F904_main(void) {
    D_800D1F34_main = 0;
    D_800D6A26_main = 0;
}

void func_8005F7F4_main(u16 *buf);

// Buttons pressed by the controllers that this window listens to.
s16 func_8005F918_main(TextWindow *window) {
    u16 buf[4];
    s16 btns = 0;

    if (window->unk_38 & 2) {
        func_8005F7F4_main(buf);
    }
    if (window->unk21 & 1) {
        if (window->unk_38 & 2) {
            btns |= buf[0];
        } else {
            btns |= (D_800D0590_main[0] & 0x3FFF) | (D_800C9520_main[0] & 0xC000);
        }
    }
    if (window->unk21 & 2) {
        if (window->unk_38 & 2) {
            btns |= buf[1];
        } else {
            btns |= (D_800D0590_main[1] & 0x3FFF) | (D_800C9520_main[1] & 0xC000);
        }
    }
    if (window->unk21 & 4) {
        if (window->unk_38 & 2) {
            btns |= buf[2];
        } else {
            btns |= (D_800D0590_main[2] & 0x3FFF) | (D_800C9520_main[2] & 0xC000);
        }
    }
    if (window->unk21 & 8) {
        if (window->unk_38 & 2) {
            btns |= buf[3];
        } else {
            btns |= (D_800D0590_main[3] & 0x3FFF) | (D_800C9520_main[3] & 0xC000);
        }
    }
    return btns;
}

// Turn a two-byte character into its index in the character tables, or 16 if unknown.
u8 func_8005FA90_main(u8 *ch) {
    s16 i, j;

    for (i = 0; i < 10; i += 2) {
        if (D_800A232C_main[i] == ch[0] && D_800A232C_main[i + 1] == ch[1]) {
            return i / 2;
        }
    }
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 32; j += 2) {
            if (D_800A2344_main[i][j] == ch[0] && D_800A2344_main[i][j + 1] == ch[1]) {
                return i * 16 + j / 2;
            }
        }
    }
    return 16;
}

// Convert a two-byte string into character indices.
void func_8005FBA4_main(u8 *dst, s32 srcAddr) {
    u8 *src = (u8 *)srcAddr;

    while (*src != 0) {
        *dst = func_8005FA90_main(src);
        src += 2;
        dst++;
    }
    *dst = 0;
}

extern u16 D_800A2186_main[];

// Set the background color and derive the text shading colors from it.
void func_8005FBF8_main(s16 winId, u8 r, u8 g, u8 b) {
    TextWindow *window = &D_800CC69C_main[winId];
    HuSprite *sprite;
    void *buf;
    s16 i;
    s16 cr;
    s16 cg;
    s16 cb;
    u16 c;

    window->unk2D = r;
    window->unk2E = g;
    window->unk2F = b;
    func_80055420_main(window->unk_6C, 0, r, g, b);
    sprite = HuSprGet(window->unk_6C, 1);
    for (i = 0; i < 7; i++) {
        c = D_800A2186_main[i];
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
        window->unk_00[i + 9] = ((cr << 8) & ~0x7FF) | ((cg << 3) & 0x7C0) | ((cb >> 2) & 0x3E) | 1;
    }
    buf = HuMemAlloc(0x20);
    bcopy(window->unk_00, buf, 0x20);
    func_80019C00_main(sprite->unk_84->unk0C);
    sprite->unk_84->unk0C = buf;
}

// Choose which controllers can answer a window (bit per port).
void func_8005FE54_main(s16 winId, s16 padMask) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unk21 = (window->unk21 & 0xF0) | padMask;
}

// Hide a window.
void func_8005FE90_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    HuSprAttrSet(window->unk_6C, 0, 0x8000);
    HuSprAttrSet(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            HuSprAttrSet(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        HuSprAttrSet(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        HuSprAttrSet(window->unk_6C, 3, 0x8000);
    }
    func_8005B63C_main(winId, 0x4008, 8);
}

// Show a hidden window.
void func_8005FFA8_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    HuSprAttrReset(window->unk_6C, 0, 0x8000);
    HuSprAttrReset(window->unk_6C, 1, 0x8000);
    for (i = 4; i < 0x16; i++) {
        if (window->unk_6E[i] != -1) {
            HuSprAttrReset(window->unk_6C, i, 0x8000);
        }
    }
    if (window->unk6A != -1) {
        HuSprAttrReset(window->unk_6C, 2, 0x8000);
    }
    if (window->unk20 & 2) {
        HuSprAttrReset(window->unk_6C, 3, 0x8000);
    }
    func_8005B63C_main(winId, 0x4008, 0x4000);
}

// Stop or allow the window taking a button in state 2 (a 0xFF code). Full pages and choices
// still read buttons.
void func_800600C0_main(s16 winId, s32 lock) {
    TextWindow *window;

    window = &D_800CC69C_main[winId];
    if (lock != 0) {
        window->unk_38 |= 0x10;
    } else {
        window->unk_38 &= ~0x10;
    }
}

// Disable a choice.
void func_8006010C_main(s32 winId, s16 choice) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unkF4[choice].unk00 = 2;
}

// Does nothing.
void func_80060144_main(s16 obj) {
#ifdef DEBUG

#endif
}

// Number of the selected choice.
s16 func_8006014C_main(s32 winId) {
    return D_800CC69C_main[winId].unk_31;
}

// Copy a string without its line breaks.
void func_80060174_main(u8 *src, u8 *dst) {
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
void func_800601BC_main(s16 winId, u32 mess, s8 slot) {
    TextWindow *window = &D_800CC69C_main[winId];

    func_8005B6BC_main(winId, mess, slot);
    func_80060174_main(window->unk_B8[slot], window->unk_B8[slot]);
}

// Record the width of an insert string for later measuring.
void func_8006022C_main(u32 mess, s16 slot) {
    D_800BDA6A_main = 1;
    D_800BDA6E_main = 0;
    D_800BDA6C_main = 0;
    func_800605A4_main(mess);
    D_800CD2A4_main = 0;
    D_800D5206_main[slot] = D_800BDA6D_main;
}

// As func_8006022C_main, with line breaks removed first.
void func_80060290_main(u8 *mess, s16 slot) {
    u8 *str;
    u8 allocated;

    D_800BDA6A_main = 1;
    D_800BDA6E_main = 0;
    D_800BDA6C_main = 0;
    if ((u32)mess > 0x80000000) {
        allocated = FALSE;
        str = mess;
    } else {
        allocated = TRUE;
        str = func_800364DC_main((s32)mess);
    }
    func_80060174_main(str, str);
    func_800605A4_main((u32)str);
    D_800CD2A4_main = 0;
    if (allocated) {
        func_800365E8_main(str);
    }
    D_800D5206_main[slot] = D_800BDA6D_main;
}

// Give an insert string its own text color.
void func_8006034C_main(s16 winId, s16 slot, s8 color) {
    D_800CC69C_main[winId].unk_B2[slot] = color;
}

// Set the tab width used when measuring.
void func_80060388_main(s8 width) {
    D_800D5540_main = width;
}

// Size of a window that fits the given messages. out[0] is width, out[1] height.
void func_80060394_main(s16 count, s16 *out, ...) {
    va_list ap;
    s16 i;

    D_800BDA6A_main = 0;
    va_start(ap, out);
    D_800BDA6E_main = 0;
    D_800BDA6C_main = 0;
    for (i = 0; i < count; i++) {
        func_800605A4_main(va_arg(ap, u32));
    }
    for (i = 0; i < 5; i++) {
        D_800D5206_main[i] = 0;
    }
    D_800D5540_main = 0xC;
    out[0] = D_800BDA6C_main + 10;
    out[1] = D_800BDA6E_main + 6;
    va_end(ap);
}

// Window size that fits every message id from first to last.
void func_800604A8_main(s16 *out, s16 first, s16 last) {
    u32 i;

    if (last < first) {
        out[1] = 0x64;
        out[0] = 0x64;
        return;
    }

    D_800BDA6A_main = 0;
    D_800BDA6E_main = 0;
    D_800BDA6C_main = 0;

    for (i = first; last >= i; i++) {
        func_800605A4_main(i);
    }

    for (i = 0; i < ARRAY_COUNT(D_800D5206_main); i++) {
        D_800D5206_main[i] = 0;
    }

    D_800D5540_main = 0xC;
    out[0] = D_800BDA6C_main + 10;
    out[1] = D_800BDA6E_main + 6;
}

const u32 D_800A7CB0_main[] = {
    0x837E8380, 0x83818382, 0x83848386, 0x83888389, 0x838A838B, 0x838C838D, 0x838F8393, 0x816381A5, 0,
};

const u32 D_800A7CD4_main[] = {
    0x835E8360, 0x83638365, 0x83678369, 0x836A836B, 0x836C836D, 0x836E8371, 0x83748377, 0x837A837D, 0,
};

const u32 D_800A7CF8_main[] = {
    0x81A68341, 0x83438345, 0x83478349, 0x834A834C, 0x834E8350, 0x83528354, 0x83568358, 0x835A835C, 0,
};

const u32 D_800A7D1C_main[] = {
    0x81758176, 0x81498148, 0x81F281F3, 0x83928340, 0x83428344, 0x83468348, 0x83838385, 0x83878362, 0,
};

const u32 D_800A7D40_main[] = {
    0x82DD82DE, 0x82DF82E0, 0x82E282E4, 0x82E682E7, 0x82E882E9, 0x82EA82EB, 0x82ED82F1, 0x81A681A6, 0,
};

const u32 D_800A7D64_main[] = {
    0x82BD82BF, 0x82C282C4, 0x82C682C8, 0x82C982CA, 0x82CB82CC, 0x82CD82D0, 0x82D382D6, 0x82D982DC, 0,
};

const u32 D_800A7D88_main[] = {
    0x81A682A0, 0x82A282A4, 0x82A682A8, 0x82A982AB, 0x82AD82AF, 0x82B182B3, 0x82B582B7, 0x82B982BB, 0,
};

const u32 D_800A7DAC_main[] = {
    0x814A814B, 0x81418142, 0x815B8144, 0x82F0829F, 0x82A182A3, 0x82A582A7, 0x82E182E3, 0x82E582C1, 0,
};

const u32 D_800A7DD0_main[] = {
    0x82908291, 0x82928293, 0x82948295, 0x82968297, 0x82988299, 0x829A8146, 0x81938145, 0x81A681A6, 0,
};

const u32 D_800A7DF4_main[] = {
    0x81A68281, 0x82828283, 0x82848285, 0x82868287, 0x82888289, 0x828A828B, 0x828C828D, 0x828E828F, 0,
};

const u32 D_800A7E18_main[] = {
    0x826F8270, 0x82718272, 0x82738274, 0x82758276, 0x82778278, 0x82798168, 0x81668169, 0x816A815E, 0,
};

const u32 D_800A7E3C_main[] = {
    0x81A68260, 0x82618262, 0x82638264, 0x82658266, 0x82678268, 0x8269826A, 0x826B826C, 0x826D826E, 0,
};

const u32 D_800A7E60_main[] = {
    0x824F8250, 0x82518252, 0x82538254, 0x82558256, 0x82578258, 0x819B8199, 0x817B817C, 0x817E81A8, 0,
};

const u32 D_800A7E84_main[] = {
    0x81A683BF, 0x83C08785, 0x87898788, 0x878783A4, 0x81A7819C, 0x819A8E6E, 0x894581A6, 0x81A681A6, 0,
};

const u32 D_800A7EA8_main[] = {
    0x81408740, 0x87418742, 0x87438744, 0x816E94BC, 0x93C18AEE, 0x81A681A6, 0x81A681A6, 0x81A681A6, 0,
};

const u32 D_800A7ECC_main[] = {
    0x8F498D95, 0x90C290D4, 0x8E8797CE, 0x908589A9, 0x949281A6, 0x8D7395C5, 0x81838184, 0x8AD4816D, 0,
};

extern u8 D_800D51F5_main[];

// Measure one message, keeping the widest width and tallest height seen.
void func_800605A4_main(u32 mess) {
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
        buf = func_800364DC_main(mess);
        mess = (u32)buf;
    }
    str = (u8 *)mess;
    height = 14;
    width = 0;
    if (*str != 0) {
        tab = D_800D5540_main;
        do {
            lh = 0;
            if (gLanguageIndex == 1) {
                cw = ((u8)(*str + 0x80) < 2) ? 0 : 10;
            } else {
                cw = D_800A2194_main[*str];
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
                    if (D_800CD2A4_main != 0) {
                        cw = 0;
                        break;
                    }
                    if ((s16)D_800BDA6C_main < width) {
                        D_800BDA6C_main = width;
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
                    if (D_800BDA6A_main != 0) {
                        width += cw;
                        goto next;
                    }
                    if ((s16)D_800BDA6C_main < width) {
                        D_800BDA6C_main = width;
                    }
                    if ((s16)D_800BDA6E_main < height) {
                        D_800BDA6E_main = height;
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
    if ((s16)D_800BDA6C_main < width) {
        D_800BDA6C_main = width;
    }
    if ((s16)D_800BDA6E_main < height) {
        D_800BDA6E_main = height;
    }
    if (alloc) {
        func_800365E8_main(buf);
    }
}

// Ignore line breaks in the next measurement.
void func_80060848_main() {
    D_800CD2A4_main = 1;
}

// Set extra buttons that advance the window.
void func_80060858_main(s32 winId, s16 buttons) {
    TextWindow *window = &D_800CC69C_main[winId];

    window->unkA6 = buttons;
}

typedef struct UnkWinStyle {
    /* 0x00 */ u32 img0;
    /* 0x04 */ u32 img1;
    /* 0x08 */ s16 w;
    /* 0x0A */ s16 h;
    /* 0x0C */ s16 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 unk19;
} UnkWinStyle; // size: 0x1C

extern UnkWinStyle D_800A2384_main[];

// Create a hidden window in one of the preset styles (background image and layout).
s32 func_80060880_main(s32 x, s32 y, s32 type) {
    UnkWinStyle *style;
    TextWindow *window;
    HuSprite *sprite;
    s32 winId;
    s32 slot;

    style = &D_800A2384_main[type];
    winId = func_8005A968_main(x, y, style->w, style->h, 0, 12);
    func_8005BDFC_main(winId, 0);
    func_8005C060_main(winId, 2, 0xFF, 0, 0);
    func_8005C060_main(winId, 4, 0x46, 0xE0, 0x46);
    func_8005C060_main(winId, 5, 0, 0xB0, 0xC0);
    func_8005C060_main(winId, 6, 0xFF, 0xAD, 0);
    window = &D_800CC69C_main[winId];
    window->unk54 = window->unk4C = style->unk0C;
    window->unk56 = window->unk4E = style->unk0E;
    window->unk50 = style->unk10;
    window->unk52 = style->unk12;
    func_8005BCA4_main(winId, style->unk14, style->unk16);
    window->unk58 = window->unk54 + style->unk10 - window->unk27;
    window->unk5A = window->unk56 + style->unk12 - window->unk28;
    window->unk_33 = 7;
    func_8005C060_main(winId, 7, 0x40, 0x40, 0x40);
    if (type == 5) {
        window->unk_29 = 0;
    }
    slot = func_8005B7B8_main(winId, style->img0, 0, 0, 0);
    window->unk274 = slot;
    HuSprPriSet(window->unk_6C, slot, 15000);
    func_80054904_main(window->unk_6C, slot, 0, 0);
    HuSprScaleSet(window->unk_6C, slot, 0.0f, 0.0f);
    HuSprAttrSet(window->unk_6C, slot, style->unk19);
    sprite = HuSprGet(window->unk_6C, slot);
    sprite->unk_84->unk00->unk08 = style->unk14;
    sprite->unk_84->unk00->unk0A = style->unk16;
    if (style->img1 != 0) {
        slot = func_8005B7B8_main(winId, style->img1, 0, 0, 0);
        window->unk276 = slot;
        func_80055458_main(window->unk_6C, slot, 0xFF);
        HuSprPriSet(window->unk_6C, slot, 15001);
        func_80054904_main(window->unk_6C, slot, 0, 0);
        HuSprScaleSet(window->unk_6C, slot, 0.0f, 0.0f);
        func_80055420_main(window->unk_6C, slot, 0x1B, 0x1B, 0xFF);
        HuSprAttrSet(window->unk_6C, slot, style->unk19 | 0x1000);
        sprite = HuSprGet(window->unk_6C, slot);
        sprite->unk_84->unk00->unk08 = style->unk14;
        sprite->unk_84->unk00->unk0A = style->unk16;
    } else {
        window->unk276 = 0;
    }
    window->unk_38 |= 0x2000;
    func_8005BEE0_main(winId, 0);
    func_8005C154_main(winId, 0xC0, 0xC0, 0xC0);
    func_8005C02C_main(winId, style->unk18);
    func_8005FBF8_main(winId, 0xFF, 0xFF, 0xFF);
    func_8005BB18_main(winId, 0.0f, 0.0f);
    return winId;
}

f32 sindf(f32 angle);

// Open a styled window by growing it from nothing. Does nothing if it is already shown.
void func_80060C14_main(s32 winId, s32 playSe) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;
    f32 scale;

    if (!(window->unk_38 & 0x4000)) {
        func_800600C0_main(winId, 1);
        if (playSe) {
            if (window->unk_38 & 0x20) {
                HuAudFXPlay(0);
            } else {
                HuAudFXPlay(0x11D);
            }
        }
        for (i = 0; i < 10; i++) {
            scale = sindf(i * 10.0f) * ((f32)(window->unk40 + 4) / window->unk40);
            HuSprScaleSet(window->unk_6C, window->unk274, scale, scale);
            func_8005BB18_main(winId, scale, scale);
            if (window->unk276 != 0) {
                HuSprScaleSet(window->unk_6C, window->unk276, scale, scale);
            }
            HuPrcVSleep();
        }
        HuSprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
        if (window->unk276 != 0) {
            HuSprScaleSet(window->unk_6C, window->unk276, 1.0f, 1.0f);
        }
        func_8005BB18_main(winId, 1.0f, 1.0f);
        func_800600C0_main(winId, 0);
        func_8005B63C_main(winId, 0x4000, 0x4000);
        HuPrcVSleep();
    }
}

// Open a styled window at once.
void func_80060DEC_main(s32 winId) {
    TextWindow *window = &D_800CC69C_main[winId];

    func_800600C0_main(winId, 1);
    HuSprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
    if (window->unk276 != 0) {
        HuSprScaleSet(window->unk_6C, window->unk276, 1.0f, 1.0f);
    }
    func_8005BB18_main(winId, 1.0f, 1.0f);
    func_800600C0_main(winId, 0);
    func_8005B63C_main(winId, 0x4000, 0x4000);
}

// Close a styled window by shrinking it. Does nothing unless it is shown.
void func_80060EA8_main(s32 winId, s32 playSe) {
    TextWindow *window = &D_800CC69C_main[winId];
    f32 scale = 1.0f;

    if (window->unk_38 & 0x4000) {
        func_800600C0_main(winId, 1);
        if (playSe) {
            if (window->unk_38 & 0x20) {
                HuAudFXPlay(0);
            } else {
                HuAudFXPlay(0x137);
            }
        }
        while (scale > 0.0f) {
            HuSprScaleSet(window->unk_6C, window->unk274, scale, scale);
            if (window->unk276 != 0) {
                HuSprScaleSet(window->unk_6C, window->unk276, scale, scale);
            }
            func_8005BB18_main(winId, scale, scale);
            scale -= 0.1f;
            HuPrcVSleep();
        }
        HuSprScaleSet(window->unk_6C, window->unk274, scale, scale);
        if (window->unk276 != 0) {
            HuSprScaleSet(window->unk_6C, window->unk276, scale, scale);
        }
        func_8005BB18_main(winId, scale, scale);
        func_800600C0_main(winId, 0);
        func_8005B63C_main(winId, 0x4000, 0);
    }
}

// Set the opacity of a styled window's background images.
void func_8006105C_main(s32 winId, u8 alpha) {
    TextWindow *window = &D_800CC69C_main[winId];

    HuSprAttrSet(window->unk_6C, window->unk274, 0x1000);
    func_80055458_main(window->unk_6C, window->unk274, alpha);
    if (window->unk276 != 0) {
        func_80055458_main(window->unk_6C, window->unk276, alpha);
    }
}

// Delete a styled window.
void func_800610E0_main(s16 winId) {
    func_8005F364_main(winId);
}

// Set the draw priority of a styled window.
void func_80061100_main(s16 winId, s32 priority) {
    TextWindow *window = &D_800CC69C_main[winId];

    func_8005BE30_main(winId, (s16)priority);
    HuSprPriSet(window->unk_6C, window->unk274, priority + 1);
    if (window->unk276 != 0) {
        HuSprPriSet(window->unk_6C, window->unk276, priority + 2);
    }
}

// Create a hidden message window with an optional portrait (-1 for none).
s32 func_80061188_main(s16 portrait, s32 x, s32 y, s32 width, s32 height, u16 flags) {
    TextWindow *window;
    s32 winId;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 fullWidth = width + 2;

    if ((portrait != -1) & (height < 0x30)) {
        height = 0x30;
    }

    winId = func_8005A968_main(x, y, fullWidth, height, 0, flags);
    func_8005BDFC_main(winId, 0);
    window = &D_800CC69C_main[winId];
    func_8005BCA4_main(winId, fullWidth / 2, height / 2);
    func_8005BA90_main(winId, (window->unk3C + fullWidth / 2), (window->unk3E + height / 2));
    window->unk276 = portrait;

    if (portrait != -1) {
        window->unk274 = func_8005B7B8_main(winId, D_800A25D0_main[portrait], (0x18 - window->unk48), (0x18 - window->unk4A), 0);
    }

    window->unk54 = 6;
    window->unk4C = 6;
    func_8005BEE0_main(winId, 0xD0);
    func_8005C060_main(winId, 1, 0x40, 0xF0, 0xFF);
    func_8005FBF8_main(winId, 0x40, 0x20, 0xB0);
    func_8005D294_main(winId);
    func_8005FE90_main(winId);
    func_8005F904_main();
    return winId;
}

// Open a message window: widen it, then stretch it, then reveal the portrait if it has one.
void func_80061388_main(s16 winId) {
    TextWindow *window = &D_800CC69C_main[winId];
    s16 i;

    func_800600C0_main(winId, 1);
    if (window->unk276 != -1) {
        HuSprScaleSet(window->unk_6C, window->unk274, 0.0f, 0.0f);
    }
    func_8005FFA8_main(winId);
    for (i = 1; i < 6; i++) {
        func_8005BBC0_main(winId, 1.0f - cosdf(i * 18.0f), 2.0f / window->unk42);
        HuPrcVSleep();
    }
    for (i = 1; i < 4; i++) {
        func_8005BBC0_main(winId, 1.0f, sindf(i * 30.0f) * 1.05f);
        HuPrcVSleep();
    }
    func_8005BBC0_main(winId, 1.0f, 1.0f);
    if (window->unk276 != -1) {
        func_80054904_main(window->unk_6C, window->unk274, 0x18 - window->unk48, 0x18 - window->unk4A);
        HuSprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
        func_800615B8_main(winId, 1);
    }
    func_800600C0_main(winId, 0);
}

extern u8 D_800D2008_main;

// Reveal or wipe away the portrait with a growing circle.
void func_800615B8_main(s16 winId, s32 open) {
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

    window = &D_800CC69C_main[winId];
    i = 0;
    sprite = HuSprGet(window->unk_6C, window->unk274);
    src = sprite->unk_84->unk00->unk00;
    for (i = 0; i < 3; i++) {
        bufs[i] = HuMemAllocTag(0x640, 0x7918);
        memset(bufs[i], 0, 0x640);
    }
    pal = sprite->unk_84->unk0C;
    pal++;
    for (clear = 0; clear < sprite->unk_84->unk1A; clear++, pal += 2) {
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
        dst = bufs[D_800D2008_main];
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
        sprite->unk_84->unk00->unk00 = bufs[D_800D2008_main];
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        func_80019C00_main(bufs[i]);
    }
    sprite->unk_84->unk00->unk00 = src;
}

// Change the portrait, wiping the old one out and the new one in.
void func_80061934_main(s16 winId, s16 portrait) {
    s16 slot;
    TextWindow *window;

    window = &D_800CC69C_main[winId];
    func_800600C0_main(winId, 1);
    func_800615B8_main(winId, 0);
    func_8005B8F8_main(winId, window->unk274);
    slot = func_8005B7B8_main(winId, D_800A25D0_main[portrait], 0x18 - window->unk48, 0x18 - window->unk4A, 0);
    window->unk274 = slot;
    func_80054904_main(window->unk_6C, slot, 0x18 - window->unk48, 0x18 - window->unk4A);
    HuSprScaleSet(window->unk_6C, window->unk274, 1.0f, 1.0f);
    func_800615B8_main(winId, 1);
    func_800600C0_main(winId, 0);
}

// Close a message window. A non-zero second argument hides it without animation.
void func_80061A5C_main(s16 winId, s16 instant) {
    s16 i;

    if (instant == 0) {
        func_8005D294_main(winId);

        for (i = 0; i < 5; i++) {
            func_8005BB18_main(winId, 1.0f, 1.0f - sindf(i * 18.0f));
            HuPrcVSleep();
        }

        func_8005FE90_main(winId);
        HuPrcVSleep();
        return;
    }
    func_8005FE90_main(winId);
}
