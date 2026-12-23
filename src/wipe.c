// Screen transitions (wipes) and the saved screen pictures they use. Overlays call WipeCreateOut to
// cover the screen and WipeCreateIn to uncover it, then wait on WipeStatGet. WipeExecAlways draws
// the current type each frame; each type has its own "in" and "out" function below.

#include "game/wipe.h"
#include "include_asm.h"

extern u8 D_800CCF84_main;
extern u8 D_800CDA74_main;
extern u8 D_800D0598_main;
extern u8 D_800D212E_main;
extern s32 D_800A26D4_main;
extern s32 D_800BDA70_main;
extern s32 D_800BDA74_main;
extern u8 D_800D5304_main;
extern s32 D_800D5550_main;
extern Gfx D_800A26D8_main[];
extern s16 D_800D1F5C_main[];
extern u32 D_800D1F60_main;
extern void *D_800BDA7C_main;
extern s16 D_800BDA82_main;
extern u8 D_800BDA78_main;
extern s16 D_800BDA80_main;
extern u8 D_800CC0BA_main;
extern u8 D_800A26D0_main;
extern f32 D_800D0A3C_main;
extern f32 D_800D51F4_main;
extern void *D_800D1F80_main[8];
extern Gfx D_800A2728_main[];
void WipeBlocksDraw(Gfx **dl, f32 progress);
void WipeScreenCapture(Gfx **dl, s32 img);
void *WipeMaskRead(s32 fileNo);
void WipeMaskDraw(s32 dlPtr, f32 progress, f32 alpha);
void WipeBandsDraw(Gfx **dl, f32 progress);
void GMesInit(void);
void WipeImageDraw(Gfx **, s32);

// Resets the screen transition state and buffers.
void WipeInit(void) {
    s16 i;

    D_800CCF84_main = 0;
    D_800CC0BA_main = 0;
    D_800D212E_main = 0;
    D_800D0598_main = 0;
    D_800CDA74_main = 0;
    D_800D5304_main = 0;
    for (i = 0; i < 8; i++) {
        D_800D1F80_main[i] = NULL;
    }
    GMesInit();
}

void GMesExec(Gfx **dl);
void WipeCaptureDraw(Gfx **dl);
void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);
s32 WipeFadeIn(Gfx **dl);
s32 WipeCrossFadeIn(Gfx **dl);
s32 WipeIrisIn(s32 dl);
s32 WipeBlocksIn(s32 dl);
s32 WipeShapeIn(s32 dl);
s32 WipeBandsIn(Gfx **dl);
s32 WipeFadeOut(Gfx **dl);
s32 WipeCrossFadeOut(Gfx **dl);
s32 WipeIrisOut(s32 dl);
s32 WipeBlocksOut(s32 dl);
s32 WipeShapeOut(s32 dl);
s32 WipeBandsOut(Gfx **dl, s32 fileNo);

// Draws the current transition each frame. State 1 is wiping in, 2 wiping out, 3 screen fully covered.
// Types: 0 and 3-10 bands (3-10 with a picture), 1 iris, 2 spreading blocks, 11 color fade,
// 12 shape that grows in and shrinks out while fading, 0xFE frozen picture of the screen.
void WipeExecAlways(Gfx **dl) {
    s16 i;

    if (D_800CC0BA_main == 3) {
        switch (D_800A26D0_main) {
            case 0xFE:
                WipeCaptureDraw(dl);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                WipeBandsDraw(dl, 1.0f);
                break;
            default:
                WipeFillDraw(dl, 0xFF, D_800A2728_main);
                break;
        }
        return;
    }
    GMesExec(dl);
    if (D_800CC0BA_main == 0) {
        return;
    }
    switch (D_800CC0BA_main) {
        case 1:
            switch (D_800A26D0_main) {
                case 11:
                    D_800CCF84_main = WipeFadeIn(dl);
                    break;
                case 0xFE:
                    D_800CCF84_main = WipeCrossFadeIn(dl);
                    break;
                case 1:
                    D_800CCF84_main = WipeIrisIn((s32)dl);
                    break;
                case 2:
                    D_800CCF84_main = WipeBlocksIn((s32)dl);
                    break;
                case 12:
                    D_800CCF84_main = WipeShapeIn((s32)dl);
                    break;
                case 0:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                    D_800CCF84_main = WipeBandsIn(dl);
                    break;
            }
            D_800D51F4_main += 1.0f;
            if (D_800CCF84_main == 0) {
                WipeColorSet(0, 0, 0);
                if (D_800A26D4_main != 0) {
                    if (D_800D5304_main == 0) {
                        HuMemMemoryFreePerm((void *)D_800A26D4_main);
                    }
                    D_800A26D4_main = 0;
                }
                for (i = 0; i < 8; i++) {
                    if (D_800D1F80_main[i] != NULL) {
                        HuMemMemoryFreePerm(D_800D1F80_main[i]);
                    }
                    D_800D1F80_main[i] = NULL;
                }
                D_800D1F60_main = 0;
                HuMemDelayedFreeAllWithTag(0x6D60);
            }
            break;
        case 2:
            switch (D_800A26D0_main) {
                case 0:
                    D_800CCF84_main = WipeBandsOut(dl, 0);
                    break;
                case 11:
                    D_800CCF84_main = WipeFadeOut(dl);
                    break;
                case 0xFE:
                    D_800CCF84_main = WipeCrossFadeOut(dl);
                    break;
                case 1:
                    D_800CCF84_main = WipeIrisOut((s32)dl);
                    break;
                case 2:
                    D_800CCF84_main = WipeBlocksOut((s32)dl);
                    break;
                case 12:
                    D_800CCF84_main = WipeShapeOut((s32)dl);
                    break;
                case 3:
                    D_800CCF84_main = WipeBandsOut(dl, 0x12);
                    break;
                case 4:
                    D_800CCF84_main = WipeBandsOut(dl, 0x13);
                    break;
                case 5:
                    D_800CCF84_main = WipeBandsOut(dl, 0x14);
                    break;
                case 6:
                    D_800CCF84_main = WipeBandsOut(dl, 0x15);
                    break;
                case 7:
                    D_800CCF84_main = WipeBandsOut(dl, 0x16);
                    break;
                case 8:
                    D_800CCF84_main = WipeBandsOut(dl, 0x11);
                    break;
                case 9:
                    D_800CCF84_main = WipeBandsOut(dl, 0x10);
                    break;
                case 10:
                    D_800CCF84_main = WipeBandsOut(dl, 0xF);
                    break;
            }
            D_800D51F4_main += 1.0f;
            break;
    }
    if (D_800CCF84_main == 0) {
        if (D_800CC0BA_main == 2) {
            D_800CC0BA_main = 3;
        } else {
            D_800CC0BA_main = 0;
        }
        D_800D51F4_main = 0;
    }
}

// Starts uncovering the screen over `duration` frames. Type 0xFF reuses the last type.
void WipeCreateIn(s16 type, s16 duration) {
    if (D_800CCF84_main == 0) {
        D_800CC0BA_main = 1;
        D_800CCF84_main = 1;
        if (type != 0xFF) {
            D_800A26D0_main = type;
        }
        D_800D0A3C_main = duration;
        D_800D51F4_main = 0;
    }
}

// Starts covering the screen over `duration` frames. Type 0xFF reuses the last type.
void WipeCreateOut(s16 type, s16 duration) {
    if (D_800CCF84_main == 0) {
        D_800CC0BA_main = 2;
        D_800CCF84_main = 1;
        if (type != 0xFF) {
            D_800A26D0_main = type;
        }
        D_800D0A3C_main = duration;
        D_800D51F4_main = 0;
    }
}

// Non-zero while a transition is running.
s32 WipeStatGet(void) {
    return D_800CCF84_main;
}

// Sets the transition color. It goes back to black after a wipe in.
void WipeColorSet(u8 r, u8 g, u8 b) {
    D_800CDA74_main = r;
    D_800D0598_main = g;
    D_800D212E_main = b;
}

// Allocates a buffer that is freed when the wipe in finishes (8 at most).
void *WipeMalloc(u32 size) {
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_800D1F80_main[i] == NULL) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }
    return D_800D1F80_main[i] = HuMemMemoryAllocPerm(size);
}

void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);

// Color fade from covered to clear.
s32 WipeFadeIn(Gfx **dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, 255.0f - D_800D51F4_main / D_800D0A3C_main * 255.0f, D_800A2728_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);

// Color fade from clear to covered.
s32 WipeFadeOut(Gfx **dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, D_800D51F4_main / D_800D0A3C_main * 255.0f, D_800A2728_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Fills the screen with the transition color at the given alpha.
void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused) {
    gSPDisplayList((*dl)++, D_800A26D8_main);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, D_800CDA74_main, D_800D0598_main, D_800D212E_main, alpha);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

// Fades out the saved picture of the old screen over the new one, then frees it.
s32 WipeCrossFadeIn(Gfx **dl) {
    u8 alpha;

    if (D_800A26D4_main == 0) {
        return 0;
    }
    if (D_800D0A3C_main == 0.0f) {
        goto end;
    }
    alpha = 255.0f - D_800D51F4_main / D_800D0A3C_main * 255.0f;
    gSPDisplayList((*dl)++, D_800A26D8_main);
    gDPSetCombineMode((*dl)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, alpha);
    WipeImageDraw(dl, D_800D5550_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
    end:
        if (D_800D5304_main == 0) {
            HuMemMemoryFreePerm((void *)D_800A26D4_main);
        }
        D_800A26D4_main = 0;
        return 0;
    }
    return 1;
}

// Saves a picture of the current screen (first frame) and keeps showing it.
s32 WipeCrossFadeOut(Gfx **dl) {
    gSPDisplayList((*dl)++, D_800A26D8_main);
    if (D_800D51F4_main == 0.0f) {
        D_800A26D4_main = (s32)HuMemMemoryAllocPerm(0x25840);
        D_800D5550_main = (D_800A26D4_main + 0x3F) & ~0x3F;
        WipeScreenCapture(dl, D_800D5550_main);
        return 1;
    }
    WipeImageDraw(dl, D_800D5550_main);
    if (D_800D51F4_main > 1.0f) {
        return 0;
    }
    return 1;
}

// Draws the current frame into the image at `img`, in 64x16 tiles.
void WipeScreenCapture(Gfx **dl, s32 img) {
    s16 y;
    s16 x;

    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, img);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, (x + y * 320) * 2 + 0x02000000, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x02000000);
}

// Draws the saved screen picture while the screen is held covered.
void WipeCaptureDraw(Gfx **dl) {
    gSPDisplayList((*dl)++, D_800A26D8_main);
    WipeImageDraw(dl, D_800D5550_main);
}

void HuGfxLoadTile(Gfx **dl, s32 img, s32 fmt, s32 siz, s32 width, s32 height, s32 uls, s32 ult,
                        s32 lrs, s32 lrt, s32 pal, s32 cms, s32 cmt, s32 masks, s32 maskt, s32 shifts, s32 shiftt);

// Draws a 320x240 16-bit image to the screen in 64x16 tiles.
void WipeImageDraw(Gfx **dl, s32 img) {
    s16 y;
    s16 x;

    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x << 2, y << 2, (x + 64) << 2, (y + 16) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
        }
    }
}

extern s32 currFrameBuffer;
extern Gfx D_800A2738_main[];

// Shrinks the frame into a spare buffer and stretches it back over the screen, so it loses
// detail as the wipe goes on, and darkens it a little.
s32 WipeShrinkScreen(Gfx **dl) {
    f32 scale;
    f32 inv;
    s32 img;
    s16 y;
    s16 x;

    if (D_800D0A3C_main - 1.0f <= D_800D51F4_main) {
        WipeFillDraw(dl, 255, D_800A2728_main);
        return 0;
    }
    scale = 1.0f - D_800D51F4_main / D_800D0A3C_main;
    inv = 1.0f / scale;
    gSPDisplayList((*dl)++, D_800A26D8_main);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 0);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    img = currFrameBuffer;
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x003D0800);
    gSPDisplayList((*dl)++, D_800A2738_main);
    gDPSetCombineMode((*dl)++, G_CC_DECALRGB, G_CC_DECALRGB);
    gDPSetRenderMode((*dl)++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    for (y = 0; y < 240; y += 16) {
        for (x = 0; x < 320; x += 64) {
            HuGfxLoadTile(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 64, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * scale * 4.0f, y * scale * 4.0f, (x * scale + scale * 64.0f) * 4.0f,
                                (y * scale + scale * 16.0f) * 4.0f, G_TX_RENDERTILE, 0, 0, inv * 1024.0f, inv * 1024.0f);
        }
    }
    gDPSetColorImage((*dl)++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 320, 0x02000000);
    img = 0x803D0800;
    for (y = 0; y < scale * 240.0f + 15.0f; y += 16) {
        for (x = 0; x < scale * 320.0f + 31.0f; x += 32) {
            HuGfxLoadTile(dl, img + (x + y * 320) * 2, 0, 2, 320, 240, 0, 0, 32, 16, 0, 2, 2, 0, 0, 0, 0);
            gSPTextureRectangle((*dl)++, x * inv * 4.0f, y * inv * 4.0f, (x + 32) * inv * 4.0f, (y + 16) * inv * 4.0f,
                                G_TX_RENDERTILE, 0, 0, scale * 1024.0f, scale * 1024.0f);
        }
    }
    gDPPipeSync((*dl)++);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetRenderMode((*dl)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 0, 0, 0, 8);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
    return 1;
}


// Iris transition opening up.
s32 WipeIrisIn(s32 dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        WipeMaskRead(13);
    }
    WipeMaskDraw(dl, D_800D51F4_main / D_800D0A3C_main, 1.0f);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Iris transition closing.
s32 WipeIrisOut(s32 dl) {
    f32 t;

    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        WipeMaskRead(13);
    }
    t = (1.0f - D_800D51F4_main / D_800D0A3C_main) * 1.1f;
    WipeMaskDraw(dl, t, 1.0f);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Loads a mask picture from data file fileNo and records its size.
void *WipeMaskRead(s32 fileNo) {
    u8 *data = DataRead(fileNo);
    u8 *p = data + (data[2] << 8) + data[3];

    D_800D1F5C_main[0] = (p[4] << 8) + p[5];
    D_800D1F5C_main[1] = (p[6] << 8) + p[7];
    p = data + (p[2] << 8) + p[3];
    ((void **)D_800D1F5C_main)[1] = WipeMalloc(D_800D1F5C_main[0] * D_800D1F5C_main[1]);
    bcopy(p, ((void **)D_800D1F5C_main)[1], D_800D1F5C_main[0] * D_800D1F5C_main[1]);
    DataClose(data);
    return data;
}

// Draws the mask centered at the size given by progress (1.0 = 320 wide) and fills the area outside it.
void WipeMaskDraw(s32 dlPtr, f32 progress, f32 alpha) {
    Gfx **dl = (Gfx **)dlPtr;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    f32 size;
    f32 scale;

    if (progress == 0.0f) {
        WipeFillDraw(dl, 255, D_800A2728_main);
        return;
    }
    gSPDisplayList((*dl)++, D_800A26D8_main);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFB3FF, 0xFF65FEFF);
    gDPLoadTextureBlock((*dl)++, ((void **)D_800D1F5C_main)[1], G_IM_FMT_I, G_IM_SIZ_8b, D_800D1F5C_main[0],
                        D_800D1F5C_main[1], 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*dl)++, 0, 0, D_800CDA74_main, D_800D0598_main, D_800D212E_main, alpha * 255.0f);
    size = progress * 160.0f;
    x0 = 160.0f - size;
    y0 = 120.0f - size;
    x1 = size + 160.0f;
    y1 = size + 120.0f;
    scale = ((f32)x1 - (f32)x0) / D_800D1F5C_main[0];
    gSPScisTextureRectangle((*dl)++, x0 * 4, y0 * 4, x1 * 4, y1 * 4, G_TX_RENDERTILE, 0, 0, 1.0f / scale * 1024.0f,
                            1.0f / scale * 1024.0f);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFFFFF, 0xFFFDF6FB);
    gDPSetPrimColor((*dl)++, 0, 0, D_800CDA74_main, D_800D0598_main, D_800D212E_main, alpha * 255.0f);
    if (y0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, 0, 320, y0);
    } else {
        y0 = 0;
    }
    if (y1 < 240) {
        gDPScisFillRectangle((*dl)++, 0, y1, 320, 240);
    } else {
        y1 = 240;
    }
    if (x0 > 0) {
        gDPScisFillRectangle((*dl)++, 0, y0, x0, y1);
    }
    if (x1 < 320) {
        gDPScisFillRectangle((*dl)++, x1, y0, 320, y1);
    }
}

// Spreading blocks transition, uncovering.
s32 WipeBlocksIn(s32 dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f && D_800D1F60_main == 0) {
        WipeMaskRead(23);
    }
    WipeBlocksDraw((Gfx **)dl, 1.0f - 1.0f / D_800D0A3C_main * D_800D51F4_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

#define WIPE_TEX_MASK(n) ((n) < 3 ? 1 : (n) < 5 ? 2 : (n) < 9 ? 3 : (n) < 17 ? 4 : (n) < 33 ? 5 : (n) < 65 ? 6 : (n) < 129 ? 7 : (n) < 257 ? 8 : 9)

// Draws squares spreading out from the center in a diamond, as far as progress (0 to 1) says.
void WipeBlocksDraw(Gfx **dl, f32 progress) {
    s16 i;
    f32 alpha;
    f32 primAlpha;

    gSPDisplayList((*dl)++, D_800A26D8_main);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPLoadTextureTile_4b((*dl)++, ((void **)D_800D1F5C_main)[1], G_IM_FMT_I, D_800D1F5C_main[0], D_800D1F5C_main[1], 0, 0,
                          D_800D1F5C_main[0], D_800D1F5C_main[1], 0, G_TX_WRAP, G_TX_WRAP,
                          WIPE_TEX_MASK(D_800D1F5C_main[0]), WIPE_TEX_MASK(D_800D1F5C_main[1]), G_TX_NOLOD, G_TX_NOLOD);
    gDPSetRenderMode((*dl)++, 0x005041C8, 0);
    gDPSetCombine((*dl)++, 0xFFB3FF, 0xFF65FEFF);
    alpha = progress * 1.2f * 255.0f - 51.0f;
    if (alpha > 255.0f) {
        alpha = 255.0f;
    }
    for (i = 0; i < 6; i++) {
        primAlpha = alpha;
        if (alpha < 0.0f) {
            primAlpha = 0.0f;
        }
        gDPSetPrimColor((*dl)++, 0, 0, D_800CDA74_main, D_800D0598_main, D_800D212E_main, primAlpha);
        alpha += 8.0f;
        if (alpha > 255.0f) {
            alpha = 255.0f;
        }
        if (!(alpha <= 0.0f)) {
            if (i == 0) {
                gSPScisTextureRectangle((*dl)++, 144 << 2, 104 << 2, 176 << 2, 136 << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            } else {
                if (i < 5) {
                    gSPScisTextureRectangle((*dl)++, (144 - i * 32) << 2, (104 - i * 32) << 2, (176 + i * 32) << 2,
                                            (136 - i * 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
                    gSPScisTextureRectangle((*dl)++, (144 - i * 32) << 2, (104 + i * 32) << 2, (176 + i * 32) << 2,
                                            (136 + i * 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
                }
                gSPScisTextureRectangle((*dl)++, (144 - i * 32) << 2, (136 - i * 32) << 2, (176 - i * 32) << 2,
                                        (104 + i * 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
                gSPScisTextureRectangle((*dl)++, (144 + i * 32) << 2, (136 - i * 32) << 2, (176 + i * 32) << 2,
                                        (104 + i * 32) << 2, G_TX_RENDERTILE, 0, 0, 1 << 10, 1 << 10);
            }
        }
    }
    gDPPipeSync((*dl)++);
    gDPSetCombine((*dl)++, 0xFFFFFF, 0xFFFDF6FB);
    alpha = progress * 1.4f * 255.0f - 102.0f;
    if (alpha > 255.0f) {
        alpha = 255.0f;
    }
    for (i = 0; i < 6; i++) {
        primAlpha = alpha;
        if (alpha < 0.0f) {
            primAlpha = 0.0f;
        }
        gDPSetPrimColor((*dl)++, 0, 0, D_800CDA74_main, D_800D0598_main, D_800D212E_main, primAlpha);
        alpha += 16.0f;
        if (alpha > 255.0f) {
            alpha = 255.0f;
        }
        if (!(alpha <= 0.0f)) {
            if (i == 0) {
                gDPScisFillRectangle((*dl)++, 144, 104, 176, 136);
            } else {
                if (i < 5) {
                    gDPScisFillRectangle((*dl)++, 144 - i * 32, 104 - i * 32, 176 + i * 32, 136 - i * 32);
                    gDPScisFillRectangle((*dl)++, 144 - i * 32, 104 + i * 32, 176 + i * 32, 136 + i * 32);
                }
                gDPScisFillRectangle((*dl)++, 144 - i * 32, 136 - i * 32, 176 - i * 32, 104 + i * 32);
                gDPScisFillRectangle((*dl)++, 144 + i * 32, 136 - i * 32, 176 + i * 32, 104 + i * 32);
            }
        }
    }
}


// Spreading blocks transition, covering.
s32 WipeBlocksOut(s32 dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        WipeMaskRead(23);
    }
    WipeBlocksDraw((Gfx **)dl, 1.0f / D_800D0A3C_main * D_800D51F4_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Bands transition, uncovering.
s32 WipeBandsIn(Gfx **dl) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    WipeBandsDraw(dl, 1.0f - 1.0f / D_800D0A3C_main * D_800D51F4_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

#define WIPE_EMIT(cmd0, cmd1)            \
    do {                                 \
        Gfx *wipeCmd = (*dl)++;          \
        wipeCmd->words.w0 = (u32)(cmd0); \
        wipeCmd->words.w1 = (u32)(cmd1); \
    } while (0)

// Draws ten horizontal bands that thicken with progress, with the loaded picture showing inside them.
void WipeBandsDraw(Gfx **dl, f32 progress) {
    s16 i;
    s32 center;
    s32 lineCenter;
    s32 firstTileWidth;
    s32 height;
    s32 row;
    u32 initialValue;
    u32 tile;
    u32 tileFinal1;
    u32 line;
    f32 fade;
    f32 halfThickness;
    f32 halfProduct;
    f32 centerY;
    f32 stripY;
    f32 stripHeight;

    if (progress == 0.0f) {
        return;
    }

    gSPDisplayList((*dl)++, D_800A26D8_main);
    {
        Gfx *setupCmd = *dl;
        *dl = setupCmd + 1;
        setupCmd->words.w0 = 0xE2001E01;
        initialValue = 1;
        setupCmd->words.w1 = initialValue;
    }
    WIPE_EMIT(0xF9000000, initialValue);

    fade = (progress + 0.2f) * 255.0f;
    if (fade > 255.0f) {
        fade = 255.0f;
    }

    i = 0;
    stripHeight = 24.0f;
    halfProduct = progress * stripHeight;
    halfThickness = halfProduct / 2.0f;

    for (; i < 10; i++) {
        lineCenter = (s32)((f32)(s16)i * stripHeight + 12.0f);

        gDPPipeSync((*dl)++);

        if (fade == 255.0f) {
            gDPSetRenderMode((*dl)++, 0x00552048, 0);
        } else {
            gDPSetRenderMode((*dl)++, 0x00504340, 0);
        }

        WIPE_EMIT(0xFCFFFFFF, 0xFFFDF6FB);
        gDPSetPrimColor((*dl)++, 0, 0, 0, 0, 0, fade);

        gDPFillRectangle((*dl)++, 0, (f32)(s16)lineCenter - halfThickness, 320, (f32)(s16)lineCenter + halfThickness);

        if (*(volatile u32 *)&D_800D1F60_main == 0) {
            continue;
        }
        height = ((s16 *)&D_800D1F60_main)[-1];

        center = (240 - height) / 2;
        centerY = (f32)center;
        {
            f32 stripIndex = (f32)(s16)i;
            stripY = stripIndex * stripHeight;
        }

        if (stripY < centerY) {
            continue;
        }

        if (stripY >= (f32)(height + center)) {
            continue;
        }

        row = (s32)(stripY - centerY);

        gDPPipeSync((*dl)++);
        gDPSetRenderMode((*dl)++, 0x005041C8, 0);
        WIPE_EMIT(0xFCFFB3FF, 0xFF65FEFF);
        gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, fade);

        WIPE_EMIT(
            0xFD880000 | (((((s32)((u32)((u16 *)D_800D1F5C_main)[0] << 16)) >> 17) - 1) & 0xFFF),
            ((u32 *)D_800D1F5C_main)[1] + (((u32)((s16)row * (s16)D_800D1F5C_main[0])) >> 1));

        {
            Gfx *firstTileCommand = (*dl)++;
            line = (((((D_800D1F5C_main[0] + 1) >> 1) + 7) >> 3) & 0x1FF) << 9;
            firstTileCommand->words.w0 = 0xF5880000 | line;

            if (D_800D1F5C_main[1] < 3)
                goto MP3_FIRST_HEIGHT_0;
            if (D_800D1F5C_main[1] < 5)
                goto MP3_FIRST_HEIGHT_1;
            if (D_800D1F5C_main[1] < 9)
                goto MP3_FIRST_HEIGHT_2;
            if (D_800D1F5C_main[1] < 17)
                goto MP3_FIRST_HEIGHT_3;
            if (D_800D1F5C_main[1] < 33)
                goto MP3_FIRST_HEIGHT_4;
            if (D_800D1F5C_main[1] < 65)
                goto MP3_FIRST_HEIGHT_5;
            if (D_800D1F5C_main[1] < 129)
                goto MP3_FIRST_HEIGHT_6;
            tile = D_800D1F5C_main[1] < 257 ? 0x070A0200 : 0x070A4200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_6:
            tile = 0x0709C200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_5:
            tile = 0x07098200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_4:
            tile = 0x07094200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_3:
            tile = 0x07090200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_2:
            tile = 0x0708C200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_1:
            tile = 0x07088200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_0:
            tile = 0x07084200;
            goto MP3_FIRST_HEIGHT_DONE;
        MP3_FIRST_HEIGHT_DONE:;
            firstTileWidth = D_800D1F5C_main[0];
            if (firstTileWidth < 3) {
                tileFinal1 = tile | 0x10;
            } else if (firstTileWidth < 5) {
                tileFinal1 = tile | 0x20;
            } else if (firstTileWidth < 9) {
                tileFinal1 = tile | 0x30;
            } else if (firstTileWidth < 17) {
                tileFinal1 = tile | 0x40;
            } else if (firstTileWidth < 33) {
                tileFinal1 = tile | 0x50;
            } else if (firstTileWidth < 65) {
                tileFinal1 = tile | 0x60;
            } else if (firstTileWidth < 129) {
                tileFinal1 = tile | 0x70;
            } else if (firstTileWidth < 257) {
                tileFinal1 = tile | 0x80;
            } else {
                tileFinal1 = tile | 0x90;
            }

            firstTileCommand->words.w1 = tileFinal1;
        }
        WIPE_EMIT(0xE6000000, 0);

        WIPE_EMIT(
            0xF4000000,
            (((D_800D1F5C_main[0] << 1) & 0xFFF) << 12) | 0x07000060);

        gDPPipeSync((*dl)++);
        {
            Gfx *secondTileCommand = (*dl)++;
            s32 width2;
            s32 height2;
            u32 tile2;
            u32 tileFinal2;
            u32 line2;
            line2 = (((((D_800D1F5C_main[0] + 1) >> 1) + 7) >> 3) & 0x1FF) << 9;
            secondTileCommand->words.w0 = 0xF5800000 | line2;
            height2 = D_800D1F5C_main[1];
            if (height2 < 3)
                goto MP3_WIPE_H2_C0;
            if (height2 < 5)
                goto MP3_WIPE_H2_C1;
            if (height2 < 9)
                goto MP3_WIPE_H2_C2;
            if (height2 < 17)
                goto MP3_WIPE_H2_C3;
            if (height2 < 33)
                goto MP3_WIPE_H2_C4;
            if (height2 < 65)
                goto MP3_WIPE_H2_C5;
            if (height2 < 129)
                goto MP3_WIPE_H2_C6;
            tile2 = height2 < 257 ? 0x000A0200 : 0x000A4200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C6:
            tile2 = 0x0009C200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C5:
            tile2 = 0x00098200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C4:
            tile2 = 0x00094200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C3:
            tile2 = 0x00090200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C2:
            tile2 = 0x0008C200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C1:
            tile2 = 0x00088200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_C0:
            tile2 = 0x00084200;
            goto MP3_WIPE_H2_DONE;
        MP3_WIPE_H2_DONE:;
            width2 = D_800D1F5C_main[0];
            if (width2 < 3) {
                tileFinal2 = tile2 | 0x10;
            } else if (width2 < 5) {
                tileFinal2 = tile2 | 0x20;
            } else if (width2 < 9) {
                tileFinal2 = tile2 | 0x30;
            } else if (width2 < 17) {
                tileFinal2 = tile2 | 0x40;
            } else if (width2 < 33) {
                tileFinal2 = tile2 | 0x50;
            } else if (width2 < 65) {
                tileFinal2 = tile2 | 0x60;
            } else if (width2 < 129) {
                tileFinal2 = tile2 | 0x70;
            } else if (width2 < 257) {
                tileFinal2 = tile2 | 0x80;
            } else {
                tileFinal2 = tile2 | 0x90;
            }

            secondTileCommand->words.w1 = tileFinal2;
        }

        WIPE_EMIT(
            0xF2000000,
            (((D_800D1F5C_main[0] << 2) & 0xFFF) << 12) | 0x60);

        gSPScisTextureRectangle((*dl)++, (160 - D_800D1F5C_main[0] / 2) << 2, ((f32)(s16)lineCenter - halfThickness) * 4.0f, (160 + D_800D1F5C_main[0] / 2) << 2, ((f32)(s16)lineCenter + halfThickness) * 4.0f,
                                G_TX_RENDERTILE, 0, 0, 1 << 10, (1.0f / progress) * 1024.0f);
    }
}

#undef WIPE_EMIT

// Bands transition, covering. fileNo is the picture's data file (0 = none).
s32 WipeBandsOut(Gfx **dl, s32 fileNo) {
    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        if (fileNo != 0) {
            WipeMaskRead(fileNo);
        } else {
            D_800D1F60_main = 0;
        }
    }
    WipeBandsDraw(dl, 1.0f / D_800D0A3C_main * D_800D51F4_main);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Uncovers the screen: grows a mask shape to twice the screen size and fades it out over the second half.
s32 WipeShapeIn(s32 dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        WipeMaskRead(0x18);
    }
    scale = D_800D51F4_main / D_800D0A3C_main * 2;
    half = D_800D0A3C_main * 0.5f;
    if (D_800D51F4_main > half) {
        alpha = 1.0f - (D_800D51F4_main - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

// Covers the screen: shrinks a mask shape from twice the screen size, fading it in over the first half.
s32 WipeShapeOut(s32 dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (D_800D0A3C_main == 0.0f) {
        return 0;
    }
    if (D_800D51F4_main == 0.0f) {
        WipeMaskRead(0x18);
    }
    scale = (1.0f - D_800D51F4_main / D_800D0A3C_main) * 2;
    half = D_800D0A3C_main * 0.5f;
    if (D_800D51F4_main < half) {
        alpha = D_800D51F4_main / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (D_800D51F4_main >= D_800D0A3C_main) {
        return 0;
    }
    return 1;
}

void ScreenCaptureDrawOnce(Gfx **gfx);

// Allocates a picture buffer and adds a draw callback that copies the screen into it.
void ScreenCaptureStart(void) {
    Gfx *gfx;

    D_800BDA70_main = (s32)HuMemAlloc(0x25840);
    gfx = D_800BDA7C_main = HuMemAlloc(0x1900);
    D_800BDA74_main = (D_800BDA70_main + 0x3F) & ~0x3F;
    D_800BDA80_main = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))ScreenCaptureDrawOnce, 6);
    gSPDisplayList(gfx++, D_800A26D8_main);
    WipeScreenCapture(&gfx, D_800BDA74_main);
    gSPEndDisplayList(gfx);
    D_800BDA78_main = 0;
}

// Returns 1 once the capture has run for 3 frames, and removes the capture callback.
s32 ScreenCaptureCheck(void) {
    if (D_800BDA78_main < 3) {
        return 0;
    }
    HuMemDelayedFree(D_800BDA7C_main);
    Hu3DModelKill(D_800BDA80_main);
    return 1;
}

void ScreenCaptureDraw(Gfx **gfx);

// Draws the saved picture half transparent over the scene every frame.
void ScreenCaptureShow(void) {
    Gfx *gfx;

    gfx = D_800BDA7C_main = HuMemAlloc(0x1900);
    D_800BDA82_main = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))ScreenCaptureDraw, 0);
    gSPDisplayList(gfx++, D_800A26D8_main);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 128);
    WipeImageDraw(&gfx, D_800BDA74_main);
    gSPEndDisplayList(gfx);
}

// Frees the saved picture and its callback.
void ScreenCaptureKill(void) {
    HuMemDelayedFree(D_800BDA7C_main);
    HuMemDelayedFree(D_800BDA70_main);
    Hu3DModelKill(D_800BDA82_main);
}

// Capture callback. Counts the frames it has run.
void ScreenCaptureDrawOnce(Gfx **gfx) {
    gSPDisplayList((*gfx)++, D_800BDA7C_main);
    D_800BDA78_main++;
}

// Draw callback for the saved picture.
void ScreenCaptureDraw(Gfx **gfx) {
    gSPDisplayList((*gfx)++, D_800BDA7C_main);
}

// Takes over the cross fade's saved picture, and stops the wipe from freeing it.
void ScreenCaptureFromWipe(void) {
    D_800BDA70_main = D_800A26D4_main;
    D_800BDA74_main = D_800D5550_main;
    D_800D5304_main = 1;
}

// Frees a picture taken over by ScreenCaptureFromWipe.
void ScreenCaptureFromWipeKill(void) {
    HuMemDelayedFree(D_800BDA7C_main);
    HuMemMemoryFreePerm(D_800BDA70_main);
    Hu3DModelKill(D_800BDA82_main);
    D_800D5304_main = 0;
}
