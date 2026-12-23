// Small helpers shared by the whole game: loading models, sprites and animations from the data
// archive, the random number generator (rand8), overlay loading (OvlLoad) and camera scissor and
// viewport setup.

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

extern u8 PadNumAllocCnt;
extern u32 rnd_seed;
extern RectF HuScissorTbl[];
extern Vec HuViewportScaleTbl[];
extern Vec HuViewportTransTbl[];

// Reads a file from the data archive and creates a 3D model from it with the given flags.
u16 ModelRead(s32 fileNo, s32 flags) {
    return Hu3DModelCreate(DataRead(fileNo), flags);
}

// Identical to ModelRead.
u16 ModelRead2(s32 fileNo, s32 flags) {
    return Hu3DModelCreate(DataRead(fileNo), flags);
}

// Identical to ModelRead.
u16 ModelRead3(s32 fileNo, s32 flags) {
    return Hu3DModelCreate(DataRead(fileNo), flags);
}

// Creates a model with flags 0x1D. Used for motion files (see MotionRead).
s16 MotionModelRead(s32 fileNo) {
    return Hu3DModelCreate(DataRead(fileNo), 0x1D);
}

// Linear congruential random number, 0-255.
u8 rand8(void) {
    rnd_seed = rnd_seed * 0x41C64E6D + 0x3039;
    return ((rnd_seed + 1) >> 16);
}

// Loads the chosen sections (text, data, bss) of an overlay from the mode overlay table.
void OvlSectionLoad(s32 overlayNo, u8 sectionFlags) {
    u8 *textVramEnd;
    u8 *textVramStart;
    u32 romStart;
    u8 *dataVramStart;
    u8 *dataVramEnd;
    u8 *bssEnd;
    u8 *bssStart;
    u8 *dst;
    u8 *textStart;
    u8 *p;

#ifdef MOD
    romStart = mod_modeovltbl[overlayNo].romStart;
    textVramStart = mod_modeovltbl[overlayNo].textVramStart;
    textVramEnd = mod_modeovltbl[overlayNo].textVramEnd;
    dataVramStart = mod_modeovltbl[overlayNo].dataVramStart;
    dataVramEnd = mod_modeovltbl[overlayNo].dataVramEnd;
    bssStart = mod_modeovltbl[overlayNo].bssVramStart;
    bssEnd = mod_modeovltbl[overlayNo].bssVramEnd;
    textStart = mod_modeovltbl[overlayNo].vramStart;
#else
    romStart = _modeovltbl[overlayNo].romStart;
    textVramStart = _modeovltbl[overlayNo].textVramStart;
    textVramEnd = _modeovltbl[overlayNo].textVramEnd;
    dataVramStart = _modeovltbl[overlayNo].dataVramStart;
    dataVramEnd = _modeovltbl[overlayNo].dataVramEnd;
    bssStart = _modeovltbl[overlayNo].bssVramStart;
    bssEnd = _modeovltbl[overlayNo].bssVramEnd;
    textStart = _modeovltbl[overlayNo].vramStart;
#endif

    if (sectionFlags & HAS_TEXT_SECTION) {
        dmaReadOvl(romStart, textStart, textVramEnd - textVramStart);
    }
    if (sectionFlags & HAS_DATA_SECTION) {
        dmaReadOvl(romStart + (textVramEnd - textVramStart), dataVramStart, dataVramEnd - dataVramStart);
    }
    if (sectionFlags & HAS_BSS_SECTION) {
        dst = p = bssStart;
        while (p < bssEnd) {
            *dst++ = 0;
            p++;
        }
    }
}

// Copies in an overlay and clears its bss region.
void OvlLoad(s32 overlayIndex) {
    u32 romStart;
    u32 romEnd;
    u8 *bssStart;
    u8 *bssEnd;
    u8 *dst;

#ifdef MOD
    romStart = mod_ovltbl[overlayIndex].romStart;
    romEnd = mod_ovltbl[overlayIndex].romEnd;
    bssStart = mod_ovltbl[overlayIndex].bssVramStart;
    bssEnd = mod_ovltbl[overlayIndex].bssVramEnd;
    dmaReadOvl(romStart, mod_ovltbl[overlayIndex].vramStart, romEnd - romStart);
#else
    romStart = _ovltbl[overlayIndex].romStart;
    romEnd = _ovltbl[overlayIndex].romEnd;
    bssStart = _ovltbl[overlayIndex].bssVramStart;
    bssEnd = _ovltbl[overlayIndex].bssVramEnd;
    dmaReadOvl(romStart, _ovltbl[overlayIndex].vramStart, romEnd - romStart);
#endif

    dst = bssStart;
    while (bssStart < bssEnd) {
        *dst++ = 0;
        bssStart++;
    }

    PadNumAllocCnt = 0;
}

// Stores and applies a camera's scissor rectangle.
void ScissorSet(u8 camIndex, f32 x1, f32 y1, f32 x2, f32 y2) {
    HuScissorTbl[camIndex].x1 = x1;
    HuScissorTbl[camIndex].y1 = y1;
    HuScissorTbl[camIndex].x2 = x2;
    HuScissorTbl[camIndex].y2 = y2;
    CameraScissorSet(camIndex, &HuScissorTbl[camIndex]);
}

// Stores and applies a camera's viewport scale and translation.
void ViewportSet(u8 camIndex, f32 scaleX, f32 scaleY, f32 scaleZ, f32 transX, f32 transY, f32 transZ) {
    HuViewportScaleTbl[camIndex].x = scaleX;
    HuViewportScaleTbl[camIndex].y = scaleY;
    HuViewportScaleTbl[camIndex].z = scaleZ;

    HuViewportTransTbl[camIndex].x = transX;
    HuViewportTransTbl[camIndex].y = transY;
    HuViewportTransTbl[camIndex].z = transZ;

    CameraViewportSet(camIndex, &HuViewportScaleTbl[camIndex], &HuViewportTransTbl[camIndex]);
}

// Loads a motion file into the given slot of an object's motion list.
void MotionRead(omObjData *obj, u16 motionNo, s32 fileNo) {
    s16 motion;

    motion = MotionModelRead(fileNo);
    if ((motion >= 0)) {
        obj->motion[motionNo] = motion;
    }
}

// Hands out controller numbers in order. Returns -1 when all connected controllers are taken.
// The count restarts when an overlay is loaded.
s8 PadNumAlloc(void) {
    s8 padNo;

    if (gNumOfControllers > PadNumAllocCnt) {
        padNo = PadNumAllocCnt++;
    } else {
        padNo = -1;
    }
    return padNo;
}

// Creates a sprite model from a data file, then frees the file.
u16 SprModelRead(s32 fileNo, s32 flags, u8 type) {
    s32 model;
    void *data;

    data = DataRead(fileNo);
    model = HmfSprModelCreate(data, flags, type);
    HuMemMemoryFreePerm(data);
    return model;
}

// Creates an animation from a data file, then frees the file.
s16 HmfAnimRead(HmfData* hmf, s32 fileNo, char* name) {
    s32 anim;
    void *data;

    data = DataRead(fileNo);
    anim = HmfAnimCreate(hmf, data, 0, name);
    HuMemMemoryFreePerm(data);
    return anim;
}

// Creates a model from a file read into memory with tag 0x7918.
s16 ModelReadTemp(s32 fileNo) {
    return Hu3DModelCreate(DataReadNum(fileNo, 0x7918), 0);
}
