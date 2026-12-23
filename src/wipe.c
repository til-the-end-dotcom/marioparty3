// Screen transitions (wipes) and the saved screen pictures they use. Overlays call WipeCreateOut to
// cover the screen and WipeCreateIn to uncover it, then wait on WipeStatGet. WipeExecAlways draws
// the current type each frame; each type has its own "in" and "out" function below.

#include "game/wipe.h"
#include "include_asm.h"

extern u8 WipeActiveF;
extern u8 WipeColorR;
extern u8 WipeColorG;
extern u8 WipeColorB;
extern s32 WipeCaptureBuf;
extern s32 ScreenCaptureBuf;
extern s32 ScreenCaptureImg;
extern u8 WipeCaptureKeepF;
extern s32 WipeCaptureImg;
extern Gfx HuWipeFillDL[];
extern s16 WipeMask[];
extern u32 D_800D1F60_main;
extern void *ScreenCaptureDl;
extern s16 ScreenCaptureDrawHookNo;
extern u8 ScreenCaptureFrames;
extern s16 ScreenCaptureHookNo;
extern u8 WipeState;
extern u8 WipeType;
extern f32 WipeDuration;
extern f32 WipeTime;
extern void *WipeBufs[8];
extern Gfx wipeFillGfx[];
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

    WipeActiveF = 0;
    WipeState = 0;
    WipeColorB = 0;
    WipeColorG = 0;
    WipeColorR = 0;
    WipeCaptureKeepF = 0;
    for (i = 0; i < 8; i++) {
        WipeBufs[i] = NULL;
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

// Draws the current transition each frame. State 1 is wiping in, 2 wiping out, 3 screen fully
// covered.
// Types: 0 and 3-10 bands (3-10 with a picture), 1 iris, 2 spreading blocks, 11 color fade,
// 12 shape that grows in and shrinks out while fading, 0xFE frozen picture of the screen.
void WipeExecAlways(Gfx **dl) {
    s16 i;

    if (WipeState == 3) {
        switch (WipeType) {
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
                WipeFillDraw(dl, 0xFF, wipeFillGfx);
                break;
        }
        return;
    }
    GMesExec(dl);
    if (WipeState == 0) {
        return;
    }
    switch (WipeState) {
        case 1:
            switch (WipeType) {
                case 11:
                    WipeActiveF = WipeFadeIn(dl);
                    break;
                case 0xFE:
                    WipeActiveF = WipeCrossFadeIn(dl);
                    break;
                case 1:
                    WipeActiveF = WipeIrisIn((s32)dl);
                    break;
                case 2:
                    WipeActiveF = WipeBlocksIn((s32)dl);
                    break;
                case 12:
                    WipeActiveF = WipeShapeIn((s32)dl);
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
                    WipeActiveF = WipeBandsIn(dl);
                    break;
            }
            WipeTime += 1.0f;
            if (WipeActiveF == 0) {
                WipeColorSet(0, 0, 0);
                if (WipeCaptureBuf != 0) {
                    if (WipeCaptureKeepF == 0) {
                        HuMemMemoryFreePerm((void *)WipeCaptureBuf);
                    }
                    WipeCaptureBuf = 0;
                }
                for (i = 0; i < 8; i++) {
                    if (WipeBufs[i] != NULL) {
                        HuMemMemoryFreePerm(WipeBufs[i]);
                    }
                    WipeBufs[i] = NULL;
                }
                D_800D1F60_main = 0;
                HuMemDelayedFreeAllWithTag(0x6D60);
            }
            break;
        case 2:
            switch (WipeType) {
                case 0:
                    WipeActiveF = WipeBandsOut(dl, 0);
                    break;
                case 11:
                    WipeActiveF = WipeFadeOut(dl);
                    break;
                case 0xFE:
                    WipeActiveF = WipeCrossFadeOut(dl);
                    break;
                case 1:
                    WipeActiveF = WipeIrisOut((s32)dl);
                    break;
                case 2:
                    WipeActiveF = WipeBlocksOut((s32)dl);
                    break;
                case 12:
                    WipeActiveF = WipeShapeOut((s32)dl);
                    break;
                case 3:
                    WipeActiveF = WipeBandsOut(dl, 0x12);
                    break;
                case 4:
                    WipeActiveF = WipeBandsOut(dl, 0x13);
                    break;
                case 5:
                    WipeActiveF = WipeBandsOut(dl, 0x14);
                    break;
                case 6:
                    WipeActiveF = WipeBandsOut(dl, 0x15);
                    break;
                case 7:
                    WipeActiveF = WipeBandsOut(dl, 0x16);
                    break;
                case 8:
                    WipeActiveF = WipeBandsOut(dl, 0x11);
                    break;
                case 9:
                    WipeActiveF = WipeBandsOut(dl, 0x10);
                    break;
                case 10:
                    WipeActiveF = WipeBandsOut(dl, 0xF);
                    break;
            }
            WipeTime += 1.0f;
            break;
    }
    if (WipeActiveF == 0) {
        if (WipeState == 2) {
            WipeState = 3;
        } else {
            WipeState = 0;
        }
        WipeTime = 0;
    }
}

// Starts uncovering the screen over `duration` frames. Type 0xFF reuses the last type.
void WipeCreateIn(s16 type, s16 duration) {
    if (WipeActiveF == 0) {
        WipeState = 1;
        WipeActiveF = 1;
        if (type != 0xFF) {
            WipeType = type;
        }
        WipeDuration = duration;
        WipeTime = 0;
    }
}

// Starts covering the screen over `duration` frames. Type 0xFF reuses the last type.
void WipeCreateOut(s16 type, s16 duration) {
    if (WipeActiveF == 0) {
        WipeState = 2;
        WipeActiveF = 1;
        if (type != 0xFF) {
            WipeType = type;
        }
        WipeDuration = duration;
        WipeTime = 0;
    }
}

// Non-zero while a transition is running.
s32 WipeStatGet(void) {
    return WipeActiveF;
}

// Sets the transition color. It goes back to black after a wipe in.
void WipeColorSet(u8 r, u8 g, u8 b) {
    WipeColorR = r;
    WipeColorG = g;
    WipeColorB = b;
}

// Allocates a buffer that is freed when the wipe in finishes (8 at most).
void *WipeMalloc(u32 size) {
    s16 i;

    for (i = 0; i < 8; i++) {
        if (WipeBufs[i] == NULL) {
            break;
        }
    }
    if (i == 8) {
        return NULL;
    }
    return WipeBufs[i] = HuMemMemoryAllocPerm(size);
}

void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);

// Color fade from covered to clear.
s32 WipeFadeIn(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, 255.0f - WipeTime / WipeDuration * 255.0f, wipeFillGfx);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused);

// Color fade from clear to covered.
s32 WipeFadeOut(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    WipeFillDraw(dl, WipeTime / WipeDuration * 255.0f, wipeFillGfx);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Fills the screen with the transition color at the given alpha.
void WipeFillDraw(Gfx **dl, u8 alpha, Gfx *unused) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode((*dl)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha);
    gDPFillRectangle((*dl)++, 0, 0, 320, 240);
}

// Fades out the saved picture of the old screen over the new one, then frees it.
s32 WipeCrossFadeIn(Gfx **dl) {
    u8 alpha;

    if (WipeCaptureBuf == 0) {
        return 0;
    }
    if (WipeDuration == 0.0f) {
        goto end;
    }
    alpha = 255.0f - WipeTime / WipeDuration * 255.0f;
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetCombineMode((*dl)++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor((*dl)++, 0, 0, 255, 255, 255, alpha);
    WipeImageDraw(dl, WipeCaptureImg);
    if (WipeTime >= WipeDuration) {
    end:
        if (WipeCaptureKeepF == 0) {
            HuMemMemoryFreePerm((void *)WipeCaptureBuf);
        }
        WipeCaptureBuf = 0;
        return 0;
    }
    return 1;
}

// Saves a picture of the current screen (first frame) and keeps showing it.
s32 WipeCrossFadeOut(Gfx **dl) {
    gSPDisplayList((*dl)++, HuWipeFillDL);
    if (WipeTime == 0.0f) {
        WipeCaptureBuf = (s32)HuMemMemoryAllocPerm(0x25840);
        WipeCaptureImg = (WipeCaptureBuf + 0x3F) & ~0x3F;
        WipeScreenCapture(dl, WipeCaptureImg);
        return 1;
    }
    WipeImageDraw(dl, WipeCaptureImg);
    if (WipeTime > 1.0f) {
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
    gSPDisplayList((*dl)++, HuWipeFillDL);
    WipeImageDraw(dl, WipeCaptureImg);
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

    if (WipeDuration - 1.0f <= WipeTime) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return 0;
    }
    scale = 1.0f - WipeTime / WipeDuration;
    inv = 1.0f / scale;
    gSPDisplayList((*dl)++, HuWipeFillDL);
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
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(13);
    }
    WipeMaskDraw(dl, WipeTime / WipeDuration, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Iris transition closing.
s32 WipeIrisOut(s32 dl) {
    f32 t;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(13);
    }
    t = (1.0f - WipeTime / WipeDuration) * 1.1f;
    WipeMaskDraw(dl, t, 1.0f);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Loads a mask picture from data file fileNo and records its size.
void *WipeMaskRead(s32 fileNo) {
    u8 *data = DataRead(fileNo);
    u8 *p = data + (data[2] << 8) + data[3];

    WipeMask[0] = (p[4] << 8) + p[5];
    WipeMask[1] = (p[6] << 8) + p[7];
    p = data + (p[2] << 8) + p[3];
    ((void **)WipeMask)[1] = WipeMalloc(WipeMask[0] * WipeMask[1]);
    bcopy(p, ((void **)WipeMask)[1], WipeMask[0] * WipeMask[1]);
    DataClose(data);
    return data;
}

// Draws the mask centered at the size given by progress (1.0 = 320 wide) and fills the area outside
// it.
void WipeMaskDraw(s32 dlPtr, f32 progress, f32 alpha) {
    Gfx **dl = (Gfx **)dlPtr;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    f32 size;
    f32 scale;

    if (progress == 0.0f) {
        WipeFillDraw(dl, 255, wipeFillGfx);
        return;
    }
    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPSetScissor((*dl)++, G_SC_NON_INTERLACE, 0, 0, 320, 240);
    gDPSetTextureFilter((*dl)++, G_TF_BILERP);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFB3FF, 0xFF65FEFF);
    gDPLoadTextureBlock((*dl)++, ((void **)WipeMask)[1], G_IM_FMT_I, G_IM_SIZ_8b, WipeMask[0],
                        WipeMask[1], 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK,
                        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);
    size = progress * 160.0f;
    x0 = 160.0f - size;
    y0 = 120.0f - size;
    x1 = size + 160.0f;
    y1 = size + 120.0f;
    scale = ((f32)x1 - (f32)x0) / WipeMask[0];
    gSPScisTextureRectangle((*dl)++, x0 * 4, y0 * 4, x1 * 4, y1 * 4, G_TX_RENDERTILE, 0, 0, 1.0f / scale * 1024.0f,
                            1.0f / scale * 1024.0f);
    gDPSetRenderMode((*dl)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombine((*dl)++, 0xFFFFFF, 0xFFFDF6FB);
    gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, alpha * 255.0f);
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
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f && D_800D1F60_main == 0) {
        WipeMaskRead(23);
    }
    WipeBlocksDraw((Gfx **)dl, 1.0f - 1.0f / WipeDuration * WipeTime);
    if (WipeTime >= WipeDuration) {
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

    gSPDisplayList((*dl)++, HuWipeFillDL);
    gDPSetAlphaCompare((*dl)++, G_AC_THRESHOLD);
    gDPSetBlendColor((*dl)++, 0, 0, 0, 1);
    gDPLoadTextureTile_4b((*dl)++, ((void **)WipeMask)[1], G_IM_FMT_I, WipeMask[0], WipeMask[1], 0, 0,
                          WipeMask[0], WipeMask[1], 0, G_TX_WRAP, G_TX_WRAP,
                          WIPE_TEX_MASK(WipeMask[0]), WIPE_TEX_MASK(WipeMask[1]), G_TX_NOLOD, G_TX_NOLOD);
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
        gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, primAlpha);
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
        gDPSetPrimColor((*dl)++, 0, 0, WipeColorR, WipeColorG, WipeColorB, primAlpha);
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
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(23);
    }
    WipeBlocksDraw((Gfx **)dl, 1.0f / WipeDuration * WipeTime);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Bands transition, uncovering.
s32 WipeBandsIn(Gfx **dl) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    WipeBandsDraw(dl, 1.0f - 1.0f / WipeDuration * WipeTime);
    if (WipeTime >= WipeDuration) {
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

// Draws ten horizontal bands that thicken with progress, with the loaded picture showing inside
// them.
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

    gSPDisplayList((*dl)++, HuWipeFillDL);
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
            0xFD880000 | (((((s32)((u32)((u16 *)WipeMask)[0] << 16)) >> 17) - 1) & 0xFFF),
            ((u32 *)WipeMask)[1] + (((u32)((s16)row * (s16)WipeMask[0])) >> 1));

        {
            Gfx *firstTileCommand = (*dl)++;
            line = (((((WipeMask[0] + 1) >> 1) + 7) >> 3) & 0x1FF) << 9;
            firstTileCommand->words.w0 = 0xF5880000 | line;

            if (WipeMask[1] < 3)
                goto MP3_FIRST_HEIGHT_0;
            if (WipeMask[1] < 5)
                goto MP3_FIRST_HEIGHT_1;
            if (WipeMask[1] < 9)
                goto MP3_FIRST_HEIGHT_2;
            if (WipeMask[1] < 17)
                goto MP3_FIRST_HEIGHT_3;
            if (WipeMask[1] < 33)
                goto MP3_FIRST_HEIGHT_4;
            if (WipeMask[1] < 65)
                goto MP3_FIRST_HEIGHT_5;
            if (WipeMask[1] < 129)
                goto MP3_FIRST_HEIGHT_6;
            tile = WipeMask[1] < 257 ? 0x070A0200 : 0x070A4200;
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
            firstTileWidth = WipeMask[0];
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
            (((WipeMask[0] << 1) & 0xFFF) << 12) | 0x07000060);

        gDPPipeSync((*dl)++);
        {
            Gfx *secondTileCommand = (*dl)++;
            s32 width2;
            s32 height2;
            u32 tile2;
            u32 tileFinal2;
            u32 line2;
            line2 = (((((WipeMask[0] + 1) >> 1) + 7) >> 3) & 0x1FF) << 9;
            secondTileCommand->words.w0 = 0xF5800000 | line2;
            height2 = WipeMask[1];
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
            width2 = WipeMask[0];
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
            (((WipeMask[0] << 2) & 0xFFF) << 12) | 0x60);

        gSPScisTextureRectangle((*dl)++, (160 - WipeMask[0] / 2) << 2, ((f32)(s16)lineCenter - halfThickness) * 4.0f, (160 + WipeMask[0] / 2) << 2, ((f32)(s16)lineCenter + halfThickness) * 4.0f,
                                G_TX_RENDERTILE, 0, 0, 1 << 10, (1.0f / progress) * 1024.0f);
    }
}

#undef WIPE_EMIT

// Bands transition, covering. fileNo is the picture's data file (0 = none).
s32 WipeBandsOut(Gfx **dl, s32 fileNo) {
    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        if (fileNo != 0) {
            WipeMaskRead(fileNo);
        } else {
            D_800D1F60_main = 0;
        }
    }
    WipeBandsDraw(dl, 1.0f / WipeDuration * WipeTime);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Uncovers the screen: grows a mask shape to twice the screen size and fades it out over the second
// half.
s32 WipeShapeIn(s32 dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(0x18);
    }
    scale = WipeTime / WipeDuration * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime > half) {
        alpha = 1.0f - (WipeTime - half) / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

// Covers the screen: shrinks a mask shape from twice the screen size, fading it in over the first
// half.
s32 WipeShapeOut(s32 dl) {
    f32 half;
    f32 scale;
    f32 alpha;

    if (WipeDuration == 0.0f) {
        return 0;
    }
    if (WipeTime == 0.0f) {
        WipeMaskRead(0x18);
    }
    scale = (1.0f - WipeTime / WipeDuration) * 2;
    half = WipeDuration * 0.5f;
    if (WipeTime < half) {
        alpha = WipeTime / half;
    } else {
        alpha = 1.0f;
    }
    WipeMaskDraw(dl, scale, alpha);
    if (WipeTime >= WipeDuration) {
        return 0;
    }
    return 1;
}

void ScreenCaptureDrawOnce(Gfx **gfx);

// Allocates a picture buffer and adds a draw callback that copies the screen into it.
void ScreenCaptureStart(void) {
    Gfx *gfx;

    ScreenCaptureBuf = (s32)HuMemAlloc(0x25840);
    gfx = ScreenCaptureDl = HuMemAlloc(0x1900);
    ScreenCaptureImg = (ScreenCaptureBuf + 0x3F) & ~0x3F;
    ScreenCaptureHookNo = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))ScreenCaptureDrawOnce, 6);
    gSPDisplayList(gfx++, HuWipeFillDL);
    WipeScreenCapture(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);
    ScreenCaptureFrames = 0;
}

// Returns 1 once the capture has run for 3 frames, and removes the capture callback.
s32 ScreenCaptureCheck(void) {
    if (ScreenCaptureFrames < 3) {
        return 0;
    }
    HuMemDelayedFree(ScreenCaptureDl);
    Hu3DModelKill(ScreenCaptureHookNo);
    return 1;
}

void ScreenCaptureDraw(Gfx **gfx);

// Draws the saved picture half transparent over the scene every frame.
void ScreenCaptureShow(void) {
    Gfx *gfx;

    gfx = ScreenCaptureDl = HuMemAlloc(0x1900);
    ScreenCaptureDrawHookNo = Hu3DHookFuncCreate(0, (void (*)(Gfx **, s32, s32))ScreenCaptureDraw, 0);
    gSPDisplayList(gfx++, HuWipeFillDL);
    gDPSetCombineMode(gfx++, G_CC_MODULATEI_PRIM, G_CC_MODULATEI_PRIM);
    gDPSetRenderMode(gfx++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetPrimColor(gfx++, 0, 0, 255, 255, 255, 128);
    WipeImageDraw(&gfx, ScreenCaptureImg);
    gSPEndDisplayList(gfx);
}

// Frees the saved picture and its callback.
void ScreenCaptureKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemDelayedFree(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
}

// Capture callback. Counts the frames it has run.
void ScreenCaptureDrawOnce(Gfx **gfx) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
    ScreenCaptureFrames++;
}

// Draw callback for the saved picture.
void ScreenCaptureDraw(Gfx **gfx) {
    gSPDisplayList((*gfx)++, ScreenCaptureDl);
}

// Takes over the cross fade's saved picture, and stops the wipe from freeing it.
void ScreenCaptureFromWipe(void) {
    ScreenCaptureBuf = WipeCaptureBuf;
    ScreenCaptureImg = WipeCaptureImg;
    WipeCaptureKeepF = 1;
}

// Frees a picture taken over by ScreenCaptureFromWipe.
void ScreenCaptureFromWipeKill(void) {
    HuMemDelayedFree(ScreenCaptureDl);
    HuMemMemoryFreePerm(ScreenCaptureBuf);
    Hu3DModelKill(ScreenCaptureDrawHookNo);
    WipeCaptureKeepF = 0;
}
