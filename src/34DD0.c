// Builds display list commands that load textures for 2D drawing.

#include "common.h"

extern u32 HuSprSizBytesTbl[4]; // = { 0, 1, 2, 4 }; //sSizBytes
extern u32 HuGfxSizLineBytesTbl[4]; // = { 0, 1, 2, 2 }; //sSizLineBytes
extern u32 HuSprSizLoadBlockTbl[4]; // = { 2, 2, 2, 3 }; //sSizLoadBlock
extern u32 HuSprSizIncrTbl[4]; // = { 3, 1, 0, 0 }; //sSizIncr
extern u32 HuSprSizShiftTbl[4]; // = { 2, 1, 0, 0 }; //sSizShift

// Appends commands that load a rectangle of a texture and set up the render tile.
void HuGfxLoadTile(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

// Same, with a chosen render tile and texture memory address.
void HuGfxLoadTileEx(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;

    gDPSetTextureImage(gfx++, fmt, siz, width, timg);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               G_TX_LOADTILE, 0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadTile(gfx++, G_TX_LOADTILE, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, (((lrs - uls + 1) * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << G_TEXTURE_IMAGE_FRAC, ult << G_TEXTURE_IMAGE_FRAC,
                   lrs << G_TEXTURE_IMAGE_FRAC, lrt << G_TEXTURE_IMAGE_FRAC);
    *gdl = gfx;
}

// Loads rows of a texture with a block load, starting at row ult.
void HuGfxLoadBlock(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1,
                       timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1,
                 CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);

    *gdl = gfx;
}

// Block load for 4-bit textures.
void HuGfxLoadBlock4b(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), 0,
               G_TX_RENDERTILE, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// Block load with a chosen render tile and texture memory address.
void HuGfxLoadBlockEx(Gfx **gdl, void *timg, s32 fmt, s32 siz,
                        s32 width, s32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg = (u8 *)timg + ((width * ult) << (siz - 1));

    gDPSetTextureImage(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 1, timg);
    gDPSetTile(gfx++, fmt, HuSprSizLoadBlockTbl[siz], 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0,
                 (((width * height) + HuSprSizIncrTbl[siz]) >> HuSprSizShiftTbl[siz]) - 1,
                 CALC_DXT(width, HuSprSizBytesTbl[siz]));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, siz, ((width * HuGfxSizLineBytesTbl[siz]) + 7) >> 3, tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);

    *gdl = gfx;
}

// 4-bit block load with a chosen render tile and texture memory address.
void HuGfxLoadBlock4bEx(Gfx **gdl, u8 *timg, s32 fmt, u32 width, u32 height,
                        s32 uls, s32 ult, s32 lrs, s32 lrt,
                        s32 pal, s32 cms, s32 cmt,
                        s32 masks, s32 maskt, s32 shifts, s32 shiftt,
                        s32 rtile, s32 tmem) {
    Gfx *gfx = *gdl;
    timg += (width * ult) >> 1;

    gDPSetTextureImage(gfx++, fmt, G_IM_SIZ_16b, 1, timg);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_16b, 0, tmem, G_TX_LOADTILE,
               0, cmt, maskt, shiftt, cms, masks, shifts);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, G_TX_LOADTILE, 0, 0, (((width * height) + 3) >> 2) - 1, CALC_DXT_4b(width));
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, fmt, G_IM_SIZ_4b, (((width >> 1) + 7) >> 3), tmem,
               rtile, pal, cmt, maskt, shiftt, cms, masks, shifts);
    gDPSetTileSize(gfx++, rtile, uls << 2, ult << 2, lrs << 2, lrt << 2);
    *gdl = gfx;
}

// Sets the rotation and translation parts of a matrix for 2D use (angle in degrees).
void HuMtx2DSet(f32 (*m)[4], f64 x, f64 y, f64 angle) {
    f32 rad;

    angle -= (s32)(angle / 360.0) * 360;
    rad = angle * 3.14159 / 180.0;
    m[0][0] = cosf(rad);
    m[0][1] = sinf(rad);
    m[1][0] = -sinf(rad);
    m[1][1] = cosf(rad);
    m[3][0] = x;
    m[3][1] = y;
}

typedef struct {
    f32 x;
    f32 y;
} UnkVec2_34DD0;

// Offsets the matrix by a point and writes the result as a fixed-point matrix.
void HuMtx2DApply(UnkVec2_34DD0 *v, f32 (*m)[4], s16 *out) {
    m[3][0] = v->x * m[0][0] + m[3][0] + v->y * m[1][0];
    m[3][1] = v->x * m[0][1] + m[3][1] + v->y * m[1][1];
    out[0] = (s32)(m[0][0] * 65536.0f) >> 16;
    out[1] = (s32)(m[0][1] * 65536.0f) >> 16;
    out[4] = (s32)(m[1][0] * 65536.0f) >> 16;
    out[5] = (s32)(m[1][1] * 65536.0f) >> 16;
    out[12] = (s32)(m[3][0] * 65536.0f) >> 16;
    out[13] = (s32)(m[3][1] * 65536.0f) >> 16;
    out[16] = (s32)(m[0][0] * 65536.0f);
    out[17] = (s32)(m[0][1] * 65536.0f);
    out[20] = (s32)(m[1][0] * 65536.0f);
    out[21] = (s32)(m[1][1] * 65536.0f);
    out[28] = (s32)(m[3][0] * 65536.0f);
    out[29] = (s32)(m[3][1] * 65536.0f);
}
