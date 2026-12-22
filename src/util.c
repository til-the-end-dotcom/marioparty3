#include "common.h"
#include "game/util.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "overlay.h"
#include "rom.h"
#include "pad.h"

#define HAS_TEXT_SECTION 1
#define HAS_DATA_SECTION 2
#define HAS_BSS_SECTION 4

#ifdef MOD
extern OverlayTable mod_ovltbl[];
extern OverlayTable mod_modeovltbl[];
#else
extern OverlayTable _ovltbl[];
extern OverlayTable _modeovltbl[];
#endif

extern u8 D_800962F0_main;
extern u32 rnd_seed;
extern RectF D_800975F0_main[];
extern Vec D_80097560_main[];
extern Vec D_800975A8_main[];

// Reads a file from the data archive and creates a 3D model from it with flags arg1.
u16 func_8000B0A0_main(s32 arg0, s32 arg1) {
    return Hu3DModelCreate(DataRead(arg0), arg1);
}

// Identical to func_8000B0A0_main.
u16 func_8000B0D4_main(s32 arg0, s32 arg1) {
    return Hu3DModelCreate(DataRead(arg0), arg1);
}

// Identical to func_8000B0A0_main.
u16 func_8000B108_main(s32 arg0, s32 arg1) {
    return Hu3DModelCreate(DataRead(arg0), arg1);
}

// Creates a model with flags 0x1D. Used for motion files (see func_8000B460_main).
s16 func_8000B13C_main(s32 arg0) {
    return Hu3DModelCreate(DataRead(arg0), 0x1D);
}

// Linear congruential random number, 0-255.
u8 rand8(void) {
    rnd_seed = rnd_seed * 0x41C64E6D + 0x3039;
    return ((rnd_seed + 1) >> 16);
}

// Loads the chosen sections (text, data, bss) of an overlay from the mode overlay table.
void func_8000B1A0_main(s32 arg0, u8 sectionFlags) {
    u8 *textVramEnd;
    u8 *textVramStart;
    u32 romStart;
    u8 *dataVramStart;
    u8 *dataVramEnd;
    u8 *bss_end;
    u8 *bss_start;
    u8 *curBssAddr;
    u8 *textStart;
    u8 *tmp;

#ifdef MOD
    romStart = mod_modeovltbl[arg0].romStart;
    textVramStart = mod_modeovltbl[arg0].textVramStart;
    textVramEnd = mod_modeovltbl[arg0].textVramEnd;
    dataVramStart = mod_modeovltbl[arg0].dataVramStart;
    dataVramEnd = mod_modeovltbl[arg0].dataVramEnd;
    bss_start = mod_modeovltbl[arg0].bssVramStart;
    bss_end = mod_modeovltbl[arg0].bssVramEnd;
    textStart = mod_modeovltbl[arg0].vramStart;
#else
    romStart = _modeovltbl[arg0].romStart;
    textVramStart = _modeovltbl[arg0].textVramStart;
    textVramEnd = _modeovltbl[arg0].textVramEnd;
    dataVramStart = _modeovltbl[arg0].dataVramStart;
    dataVramEnd = _modeovltbl[arg0].dataVramEnd;
    bss_start = _modeovltbl[arg0].bssVramStart;
    bss_end = _modeovltbl[arg0].bssVramEnd;
    textStart = _modeovltbl[arg0].vramStart;
#endif

    if (sectionFlags & HAS_TEXT_SECTION) {
        dmaReadOvl(romStart, textStart, textVramEnd - textVramStart);
    }
    if (sectionFlags & HAS_DATA_SECTION) {
        dmaReadOvl(romStart + (textVramEnd - textVramStart), dataVramStart, dataVramEnd - dataVramStart);
    }
    if (sectionFlags & HAS_BSS_SECTION) {
        curBssAddr = tmp = bss_start;
        while (tmp < bss_end) {
            *curBssAddr++ = 0;
            tmp++;
        }
    }
}

// Copies in an overlay and clears its bss region.
void OvlLoad(s32 overlayIndex) {
    u32 rom_start;
    u32 rom_end;
    u8 *bss_start;
    u8 *bss_end;
    u8 *curBssAddr;

#ifdef MOD
    rom_start = mod_ovltbl[overlayIndex].romStart;
    rom_end = mod_ovltbl[overlayIndex].romEnd;
    bss_start = mod_ovltbl[overlayIndex].bssVramStart;
    bss_end = mod_ovltbl[overlayIndex].bssVramEnd;
    dmaReadOvl(rom_start, mod_ovltbl[overlayIndex].vramStart, rom_end - rom_start);
#else
    rom_start = _ovltbl[overlayIndex].romStart;
    rom_end = _ovltbl[overlayIndex].romEnd;
    bss_start = _ovltbl[overlayIndex].bssVramStart;
    bss_end = _ovltbl[overlayIndex].bssVramEnd;
    dmaReadOvl(rom_start, _ovltbl[overlayIndex].vramStart, rom_end - rom_start);
#endif

    curBssAddr = bss_start;
    while (bss_start < bss_end) {
        *curBssAddr++ = 0;
        bss_start++;
    }

    D_800962F0_main = 0;
}

// Stores and applies a camera's scissor rectangle.
void ScissorSet(u8 camIndex, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    D_800975F0_main[camIndex].x1 = arg1;
    D_800975F0_main[camIndex].y1 = arg2;
    D_800975F0_main[camIndex].x2 = arg3;
    D_800975F0_main[camIndex].y2 = arg4;
    CameraScissorSet(camIndex, &D_800975F0_main[camIndex]);
}

// Stores and applies a camera's viewport scale and translation.
void ViewportSet(u8 camIndex, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    D_80097560_main[camIndex].x = arg1;
    D_80097560_main[camIndex].y = arg2;
    D_80097560_main[camIndex].z = arg3;

    D_800975A8_main[camIndex].x = arg4;
    D_800975A8_main[camIndex].y = arg5;
    D_800975A8_main[camIndex].z = arg6;

    CameraViewportSet(camIndex, &D_80097560_main[camIndex], &D_800975A8_main[camIndex]);
}

// Loads a motion file into slot arg1 of an object's motion list.
void func_8000B460_main(omObjData *arg0, u16 arg1, s32 arg2) {
    s16 temp_v0;

    temp_v0 = func_8000B13C_main(arg2);
    if ((temp_v0 >= 0)) {
        arg0->motion[arg1] = temp_v0;
    }
}

// Hands out controller numbers in order. Returns -1 when all connected controllers are taken.
// The count restarts when an overlay is loaded.
s8 func_8000B4B4_main(void) {
    s8 temp_v1;

    if (gNumOfControllers > D_800962F0_main) {
        temp_v1 = D_800962F0_main++;
    } else {
        temp_v1 = -1;
    }
    return temp_v1;
}

// Creates a sprite model from a data file, then frees the file.
u16 SprModelRead(s32 arg0, s32 arg1, u8 arg2) {
    s32 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s0 = HmfSprModelCreate(temp_v0, arg1, arg2);
    HuMemMemoryFreePerm(temp_v0);
    return temp_s0;
}

// Creates an animation from a data file, then frees the file.
s16 HmfAnimRead(HmfData* arg0, s32 arg1, char* arg2) {
    s32 temp_s0;
    void *temp_v0;

    temp_v0 = DataRead(arg1);
    temp_s0 = HmfAnimCreate(arg0, temp_v0, 0, arg2);
    HuMemMemoryFreePerm(temp_v0);
    return temp_s0;
}

// Creates a model from a file read into memory with tag 0x7918.
s16 func_8000B5BC_main(s32 arg0) {
    return Hu3DModelCreate(DataReadNum(arg0, 0x7918), 0);
}
