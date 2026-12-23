#include "common.h"
#include "modesel.h"
void modesel_StarPosSet(s32, f32, f32, f32, f32);
void modesel_MillenniumStarFaceCamera(void);
extern Vec modesel_MillenniumStarHopPos[2];
extern f32 modesel_MillenniumStarRot;
extern ModeselCam modesel_CameraShake;
extern ModeselCamMove modesel_CameraMove;

typedef struct ModeselStarRot {
    /* 0x00 */ union {
        s32 i;
        f32 f;
    } angle; // s32 flag or f32 rotation
    /* 0x04 */ char unk_04[0x18];
} ModeselStarRot; // sizeof 0x1C
extern ModeselStarRot modesel_StarRot[];

ModeselMotion *Hu3DModelObjGroupGet(s16, char *);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
typedef struct ModeselSprite {
    /* 0x00 */ s16 id;
} ModeselSprite; // sizeof 0x02

extern ModeselSprite modesel_SprResTbl[];
extern s16 modesel_BackSprRes;
extern u16 modesel_BackSpr;
typedef struct ModeselSprState {
    /* 0x00 */ s16 sprId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ char unk_19[3];
} ModeselSprState; // sizeof 0x1C
typedef struct ModeselWin {
    /* 0x00 */ s16 win;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ char type[4];
} ModeselWin; // sizeof 0xC
typedef struct ModeselModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} ModeselModel; // sizeof 0x2C
extern ModeselSprState modesel_SprTbl[];
extern ModeselWin modesel_WinTbl[];
extern ModeselModel modesel_ModelTbl[];
void modesel_SprDispOnExec(s32);
void modesel_SprDispOffExec(s32);
void modesel_SprFree(s32);
void Hu3DCamDetach(s32);
void modesel_SprTblInit(void);
void modesel_ModelTblInit(void);
void modesel_WinTblInit(void);
void modesel_SprCreate(s32, s32);
void modesel_SprPosSet(s32, s32, s32);
void modesel_SprPriSet(s32, u16);
void modesel_SprKill(s32);
void modesel_SprResKill(s32);
void espDispOn(u16);
void espDispOff(u16);
void espTPLvlSet(u16, s16);
void espAttrSet(u16, u16);
void espAttrReset(u16, u16);
void Hu3DMotionAttrChange(s16, s16, s16);
void HuWinDispOn(s16);
void HuWinDispOff(s16);
void espPriSet(u16, s32);
void espPosSet(u16, s16, s16);
void espScaleSet(u16, f32, f32);
u16 ModelRead3(s32, s32);
void Hu3DModelPosSet(s16, f32, f32, f32);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);
void Hu3DModelAttrChange(s16, s32, s32);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void Hu3DMotionSpeedSet(s16, f32);
void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);
void modesel_ModelKill(s32);
extern Vec modesel_CameraVecs[3];
s32 func_800465D0_main(void);
void modesel_CameraUpdate(s32);
s32 modesel_CameraModelGet(Vec *, Vec *, Vec *);
void modesel_WinKill(s32);
s32 GMesStrConvertCall(void *, void *);
typedef struct ModeselModelSlot {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ char unk_04[0x28];
} ModeselModelSlot; // sizeof 0x2C
extern s8 pauseInfoDispF;
void Hu3DFrameStepSet(f32);

// Clear the sprite, model and window tables.
void modesel_LibInit(void) {
    modesel_SprTblInit();
    modesel_ModelTblInit();
    modesel_WinTblInit();
}

// Clear the sprite table.
void modesel_SprTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        modesel_SprResTbl[i].id = -1;
        modesel_SprTbl[i].sprId = -1;
        modesel_SprTbl[i].x = modesel_SprTbl[i].y = 0;
        modesel_SprTbl[i].scaleX = modesel_SprTbl[i].scaleY = 0.0f;
        modesel_SprTbl[i].unk_14 = 0.0f;
        modesel_SprTbl[i].unk_18 = 0xFF;
    }
}

// Get the loaded sprite resource of a slot.
s16 modesel_SprResIdGet(s32 slot) {
    return modesel_SprResTbl[slot].id;
}

// Get the sprite of a slot.
s16 modesel_SprIdGet(s32 slot) {
    return modesel_SprTbl[slot].sprId;
}

// Load a sprite file into a resource slot.
void modesel_SprResLoad(s32 slot, s32 dataNum) {
    modesel_SprResTbl[slot].id = espFileLoad(dataNum);
}

// Free a sprite resource slot.
void modesel_SprResKill(s32 index) {
    if (modesel_SprResTbl[index].id != -1) {
        HuSprKill(modesel_SprResTbl[index].id);
    }
    modesel_SprResTbl[index].id = -1;
}

// Create a sprite from a resource slot, at the screen center.
void modesel_SprCreate(s32 index, s32 sprite) {
    modesel_SprTbl[index].sprId = InitEspriteSlot(modesel_SprResTbl[(s16)sprite].id, 0, 0);
    modesel_SprPosSet(index, 160, 120);
}

// Delete the sprite of a slot.
void modesel_SprKill(s32 index) {
    if (modesel_SprTbl[index].sprId != -1) {
        espKill(modesel_SprTbl[index].sprId);
    }
    modesel_SprTbl[index].sprId = -1;
}

// Load a sprite file and create its sprite.
void modesel_SprLoadCreate(s32 slot, s32 dataNum) {
    modesel_SprResLoad(slot, dataNum);
    modesel_SprCreate(slot, (s16)slot);
}

// Load and create a sprite and set attribute 0x4000.
void modesel_SprLoadCreateAttr(s32 index, s32 dataNum) {
    modesel_SprLoadCreate(index, dataNum);
    espAttrSet(modesel_SprTbl[index].sprId, 0x4000);
}

// Delete a sprite and free its file.
void modesel_SprFree(s32 slot) {
    modesel_SprKill(slot);
    modesel_SprResKill(slot);
}

// Delete every sprite and free its file.
void modesel_SprFreeAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        modesel_SprFree(i);
    }
}

// Show the sprite of a slot.
void modesel_SprDispOnExec(s32 slot) {
    espDispOn(modesel_SprTbl[slot].sprId);
}

// Hide the sprite of a slot.
void modesel_SprDispOffExec(s32 slot) {
    espDispOff(modesel_SprTbl[slot].sprId);
}

// Show a sprite.
void modesel_SprDispOn(s32 slot) {
    modesel_SprDispOnExec(slot);
}

// Hide a sprite.
void modesel_SprDispOff(s32 slot) {
    modesel_SprDispOffExec(slot);
}

// Move a sprite.
void modesel_SprPosSet(s32 slot, s32 x, s32 y) {
    modesel_SprTbl[slot].x = x;
    modesel_SprTbl[slot].y = y;
    espPosSet(modesel_SprTbl[slot].sprId, x, y);
}

// Get the position of a sprite.
void modesel_SprPosGet(s32 slot, s32 *x, s32 *y) {
    *x = modesel_SprTbl[slot].x;
    *y = modesel_SprTbl[slot].y;
}

// Set the size of a sprite.
void modesel_SprScaleSet(s32 slot, f32 x, f32 y) {
    modesel_SprTbl[slot].scaleX = x;
    modesel_SprTbl[slot].scaleY = y;
    espScaleSet(modesel_SprTbl[slot].sprId, x, y);
}

// Set how solid a sprite is.
void modesel_SprTPLvlSet(s32 slot, u16 level) {
    espTPLvlSet(modesel_SprTbl[slot].sprId, level);
}

// Set attribute bits of a sprite.
void modesel_SprAttrSet(s32 slot, u16 attr) {
    espAttrSet(modesel_SprTbl[slot].sprId, attr);
}

// Clear attribute bits of a sprite.
void modesel_SprAttrReset(s32 slot, u16 attr) {
    espAttrReset(modesel_SprTbl[slot].sprId, attr);
}

// Set the draw priority of a sprite.
void modesel_SprPriSet(s32 slot, u16 prio) {
    espPriSet(modesel_SprTbl[slot].sprId, prio);
}

// Set the animation and frame of a sprite.
void modesel_SprBankSet(s32 slot, u16 anim, u16 frame) {
    espAnimTypeSet(modesel_SprTbl[slot].sprId, 1);
    espAnimFrameSet(modesel_SprTbl[slot].sprId, anim, frame);
}

// Clear the model table.
void modesel_ModelTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        modesel_ModelTbl[i].model = -1;
        modesel_ModelTbl[i].motion = -1;
    }
}

// Load a model into a slot and reset its position.
void modesel_ModelCreate(s32 slot, s32 dataNum, s32 attr) {
    s16 model = ModelRead3(dataNum, attr);

    modesel_ModelTbl[slot].model = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// Load a motion into a slot.
void modesel_MotionCreate(s32 index, s32 dataNum, s32 motion) {
    void *data;

    if (motion == -1) {
        motion = 0x6AD;
    }
    data = DataRead(dataNum);
    modesel_ModelTbl[index].motion = Hu3DMotionCreate(data, (s16)motion);
    DataClose(data);
}

// Free the model and motion of a slot.
void modesel_ModelKill(s32 i) {
    if (modesel_ModelTbl[i].model != -1) {
        Hu3DModelKill(modesel_ModelTbl[i].model);
        modesel_ModelTbl[i].model = -1;
    }
    if (modesel_ModelTbl[i].motion != -1) {
        Hu3DMotionKill(modesel_ModelTbl[i].motion);
        modesel_ModelTbl[i].motion = -1;
    }
}

// Free every model and motion.
void modesel_ModelKillAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        modesel_ModelKill(i);
    }
}

// Get the model of a slot.
s16 modesel_ModelIdGet(s32 slot) {
    return modesel_ModelTbl[slot].model;
}

// Get the motion of a slot.
s16 modesel_MotionIdGet(s32 slot) {
    return modesel_ModelTbl[slot].motion;
}

// Turn a model.
void modesel_ModelRotSet(s32 slot, f32 x, f32 y, f32 z) {
    modesel_ModelTbl[slot].rot.x = x;
    modesel_ModelTbl[slot].rot.y = y;
    modesel_ModelTbl[slot].rot.z = z;
    Hu3DModelRotSet(modesel_ModelTbl[slot].model, x, y, z);
}

// Move a model.
void modesel_ModelPosSet(s32 slot, f32 x, f32 y, f32 z) {
    modesel_ModelTbl[slot].pos[0] = x;
    modesel_ModelTbl[slot].pos[1] = y;
    modesel_ModelTbl[slot].pos[2] = z;
    Hu3DModelPosSet(modesel_ModelTbl[slot].model, x, y, z);
}

// Set the size of a model.
void modesel_ModelScaleSet(s32 slot, f32 x, f32 y, f32 z) {
    modesel_ModelTbl[slot].scale.x = x;
    modesel_ModelTbl[slot].scale.y = y;
    modesel_ModelTbl[slot].scale.z = z;
    Hu3DModelScaleSet(modesel_ModelTbl[slot].model, x, y, z);
}

// Get the position of a model.
void modesel_ModelPosGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = modesel_ModelTbl[slot].pos[0];
    *y = modesel_ModelTbl[slot].pos[1];
    *z = modesel_ModelTbl[slot].pos[2];
}

// Get the rotation of a model.
void modesel_ModelRotGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = modesel_ModelTbl[slot].rot.x;
    *y = modesel_ModelTbl[slot].rot.y;
    *z = modesel_ModelTbl[slot].rot.z;
}

// Get the size of a model.
void modesel_ModelScaleGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = modesel_ModelTbl[slot].scale.x;
    *y = modesel_ModelTbl[slot].scale.y;
    *z = modesel_ModelTbl[slot].scale.z;
}

// Hide a model.
void modesel_ModelDispOff(s32 slot) {
    Hu3DModelAttrChange(modesel_ModelTbl[slot].model, 4, 4);
}

// Show a model.
void modesel_ModelDispOn(s32 slot) {
    Hu3DModelAttrChange(modesel_ModelTbl[slot].model, 4, 0);
}

// Set the playback attribute of a model's motion.
void modesel_ModelAttrSet(s32 slot, s16 attr) {
    Hu3DMotionAttrChange(modesel_ModelTbl[slot].model, -1, attr);
}

// Blend a model into another motion.
void modesel_ModelMotionShift(s32 slot, s32 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(modesel_ModelTbl[slot].model, modesel_ModelTbl[motion].motion, start, end, attr);
}

// Clear attribute bits of a model's motion.
void modesel_ModelMotionAttrReset(s32 slot, s16 attr) {
    Hu3DMotionAttrChange(modesel_ModelTbl[slot].model, attr, 0);
}

// Set the motion speed of a model.
void modesel_ModelMotionSpeedSet(s32 slot, f32 speed) {
    Hu3DMotionSpeedSet(modesel_ModelTbl[slot].model, speed);
}

// Jump to a frame of a model's motion.
void modesel_ModelMotionTimeSet(s32 index, u32 frame) {
    Hu3DMotionTimeSet(modesel_ModelTbl[index].model, frame);
}

// Wait for a model's motion to end.
void modesel_ModelMotionWait(s32 index) {
    while (HmfModelData[modesel_ModelTbl[index].model].motionTime != Hu3DMotionData[HmfModelData[modesel_ModelTbl[index].model].motionNo].unk02) {
        HuPrcVSleep();
    }
}

// Return whether a model's motion has ended.
s32 modesel_ModelMotionEndCheck(s32 index) {
    s16 model = modesel_ModelTbl[index].model;

    if (HmfModelData[model].motionTime == Hu3DMotionData[HmfModelData[model].motionNo].unk02) {
        return 1;
    }
    return 0;
}

// Change the motion of a model.
void modesel_ModelMotionChange(s32 index, s32 motion, s16 attr) {
    s16 model = modesel_ModelIdGet(index);
    s16 motionId = modesel_MotionIdGet(motion);

    Hu3DMotionSet(model, motionId);
    Hu3DMotionAttrChange(model, -1, attr);
}

// Show a full screen background picture.
void modesel_BackCreate(s32 fileId) {
    modesel_BackSprRes = espFileLoad(fileId);
    modesel_BackSpr = InitEspriteSlot(modesel_BackSprRes, 0, 0);
    espAttrSet(modesel_BackSpr, 0x4000);
    espPosSet(modesel_BackSpr, 160, 120);
}

// Remove the background picture.
void modesel_BackKill(void) {
    espKill(modesel_BackSpr);
    HuSprKill(modesel_BackSprRes);
}

// Copy a message out of the message data if it is a message number.
void *modesel_MesDup(void *data) {
    u8 buf[0x100];
    s32 size;
    void *copy;

    if ((u32)data > 0x80000000) {
        size = GMesStrConvertCall(buf, data);
        copy = HuMemAlloc(size);
        bcopy(buf, copy, size);
        return copy;
    }
    return data;
}

s16 modesel_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 modesel_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 modesel_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 modesel_WinHelpCreate(s32 mesNum, s16 x, s16 y);
s16 modesel_WinHelpCreateB(s32 mesNum, s16 x, s16 y);
s16 modesel_WinChoiceCreate(s32 mesNum, s16 x, s16 y);
typedef s16 (*ModeselDraw6)(u32, s16, s16, s16, s16, s16);
typedef s16 (*ModeselDraw4)(u32, s16, s16, s16);
// Create a window of one of several types with its text.
void modesel_WinCreate(s32 idx, u32 data, s16 x, s16 y, s16 w, s16 h, s16 type) {
    u32 ptr;
    s16 id;

    switch (type) {
        case 1:
            ptr = modesel_MesDup(data);
            id = ((ModeselDraw6)modesel_WinType1Create)(ptr, x, y, w, h, type);
            break;
        case 2:
            ptr = modesel_MesDup(data);
            id = ((ModeselDraw6)modesel_WinType2Create)(ptr, x, y, w, h, type);
            break;
        case 3:
            ptr = modesel_MesDup(data);
            id = ((ModeselDraw4)modesel_WinHelpCreate)(ptr, x, y, type);
            break;
        case 4:
            do {
                ptr = modesel_MesDup(data);
                id = ((ModeselDraw4)modesel_WinHelpCreateB)(ptr, x, y, type);
            } while (0);
            break;
        case 5:
            ptr = modesel_MesDup(data);
            id = ((ModeselDraw4)modesel_WinChoiceCreate)(ptr, x, y, type);
            break;
        case 0:
        default:
            ptr = modesel_MesDup(data);
            id = ((ModeselDraw6)modesel_WinType0Create)(ptr, x, y, w, h, type);
            break;
    }
    if (ptr > 0x80000000) {
        modesel_WinTbl[idx].mesCopy = ptr;
    }
    modesel_WinTbl[idx].win = id;
}

// Create a message window.
s16 modesel_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)8);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0xFF);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(win, 0, 0x40, 0x40);
    HuWinMesColSet(win, 7);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a message window of the second style.
s16 modesel_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)4);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinBGTPLvlSet(win, 0xFF);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0xC0);
    HuWinBGColSet(win, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(win, 1);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a message window of the third style.
s16 modesel_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
    s16 win;

    win = HuWinCreate(x, y, width, height, 0, (s16)8);
    HuWinAttrChange(win, -1, 0x11);
    HuWinMesSpeedSet(win, 0);
    HuWinStub(win);
    HuWinPriSet(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesPalSet(win, 5, 0, 0xB0, 0xC0);
    HuWinMesPalSet(win, 7, 0xFF, 0xFF, 0xFF);
    HuWinMesPalSet(win, 0, 0, 0, 0);
    HuWinMesPalSet(win, 3, 0, 0, 0);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinMesPalFirstSet(win, 0xC0, 0xC0, 0);
    HuWinBGColSet(win, 0xFF, 0xFF, 0xFF);
    HuWinMesColSet(win, 6);
    HuWinMesClear(win);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a help window with colored button icons.
s16 modesel_WinHelpCreate(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x13);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(win, 1);
    HuWinPadMaskSet(win, 1);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a second style of help window.
s16 modesel_WinHelpCreateB(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x14);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinStyledOpen(win, 0);
    HuWinPadMaskSet(win, 1);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Create a window with choices.
s16 modesel_WinChoiceCreate(s32 mesNum, s16 x, s16 y) {
    s16 win;

    win = HuWinStyledCreate((s32)x, (s32)y, 0x13);
    HuWinMesPalSet(win, 2, 0xFF, 0x40, 0x40);
    HuWinMesPalSet(win, 4, 0x60, 0xFF, 0x40);
    HuWinMesPalSet(win, 6, 0xFF, 0xFF, 0x40);
    HuWinPadMaskSet(win, 1);
    HuWinStyledOpen(win, 0);
    HuWinMesSet(win, mesNum, -1, -1);
    return win;
}

// Clear the window table.
void modesel_WinTblInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        modesel_WinTbl[i].win = -1;
        modesel_WinTbl[i].mesCopy = 0;
    }
}

// Delete one window.
void modesel_WinKill(s32 i) {
    if (*(s32 *)modesel_WinTbl[i].type == 3) {
        HuWinStyledClose(modesel_WinTbl[i].win, 1);
        HuWinStyledKill(modesel_WinTbl[i].win);
    } else {
        HuWinDispOff(modesel_WinTbl[i].win);
        HuWinKill(modesel_WinTbl[i].win);
        modesel_WinTbl[i].win = -1;
    }
    if (modesel_WinTbl[i].mesCopy != 0) {
        HuMemDelayedFree(modesel_WinTbl[i].mesCopy);
        modesel_WinTbl[i].mesCopy = 0;
    }
}

// Delete every window.
void modesel_WinKillAll(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (modesel_WinTbl[i].win != -1) {
            modesel_WinKill(i);
        }
    }
}

// Set the size of a window.
void modesel_WinScaleSet(s32 slot, f32 scaleX, f32 scaleY) {
    HuWinScaleSet(modesel_WinTbl[slot].win, scaleX, scaleY);
}

// Move a window.
void modesel_WinPosSet(s32 slot, f32 x, f32 y) {
    HuWinPosSet(modesel_WinTbl[slot].win, (s16)(s32)x, (s16)(s32)y);
}

// Show a window.
void modesel_WinDispOn(s32 slot) {
    HuWinDispOn(modesel_WinTbl[slot].win);
}

// Hide a window.
void modesel_WinDispOff(s32 slot) {
    HuWinDispOff(modesel_WinTbl[slot].win);
}

// Replace the text of a window.
void modesel_WinMesSet(s32 slot, u32 mesNum) {
    u32 mes;

    HuWinMesClear(modesel_WinTbl[slot].win);
    if (modesel_WinTbl[slot].mesCopy != 0) {
        HuMemDelayedFree(modesel_WinTbl[slot].mesCopy);
        modesel_WinTbl[slot].mesCopy = 0;
    }

    mes = modesel_MesDup(mesNum);
    // pointer check
    if (mes > 0x80000000U) {
        modesel_WinTbl[slot].mesCopy = mes;
    }
    HuWinMesSet(modesel_WinTbl[slot].win, mes, -1, -1);
}

// Set text that is inserted into a window's message.
void modesel_WinMesInsert(s32 slot, s8 insertNo, s32 mesNum) {
    HuWinInsertMesSetStrip(modesel_WinTbl[slot].win, mesNum, insertNo);
}

// Wait for and return the choice made in a window.
s32 modesel_WinChoiceGet(s32 slot, s16 defaultChoice, s32 flags) {
    return HuWinChoiceWait(modesel_WinTbl[slot].win, defaultChoice, flags);
}

// Get the window of a slot.
s16 modesel_WinIdGet(s32 slot) {
    return modesel_WinTbl[slot].win;
}

// Wait until a window has printed its text.
void modesel_WinMesWait(s32 index) {
    while (HuWinStatGet(modesel_WinTbl[index].win) != 0) {
        HuPrcVSleep();
    }
}

// Wait until one of the given buttons is pressed.
void modesel_PadWait(s32 buttons) {
    do {
        HuPrcVSleep();
    } while (!(buttons & *HuPadBtnDown));
}

// Set the draw priority of a window.
void modesel_WinPriSet(s32 slot, s16 prio) {
    HuWinPriSet(modesel_WinTbl[slot].win, prio);
}

typedef struct ModeselDebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} ModeselDebugCam;

// Debug: move a value or the camera with the controller and print it.
u16 modesel_DebugAdjust(s32 value) {
    char buf[256];
    ModeselDebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (HuPadBtnDown[0] & 0xD010) {
            sprintf(buf, "\n%d\n", value);
            break;
        }
        if (HuPadBtnDown[0] & 0x2000) {
            cam = *(ModeselDebugCam **)((u8 *)HmfModelData[gCameraList->modelNo].hmf + 0xBC);
            sprintf(buf, "POS:%4.2f,%4.2f,%4.2f", cam->pos.x, cam->pos.y, cam->pos.z);
            print8(16, 180, buf);
            sprintf(buf, "A T:%4.2f,%4.2f,%4.2f", cam->at.x, cam->at.y, cam->at.z);
            print8(16, 190, buf);
            sprintf(buf, "U P:%4.2f,%4.2f,%4.2f", cam->up.x, cam->up.y, cam->up.z);
            print8(16, 200, buf);
        } else {
            sprintf(buf, "%d", value);
            print8(16, 220, buf);
        }
        HuPrcVSleep();
    }
    return HuPadBtnDown[0];
}

// Give the connected controllers to the players.
void modesel_PadAssign(void) {
    s16 i;
    s16 n;
    s16 c;
    s16 j;

    for (i = 0; i < 4; i++) {
        GwPlayer[i].pad = 0xFF;
    }
    for (i = 0, n = 0; i < 4; i++) {
        if (CheckControllerRead(i) != 0) {
            GwPlayer[n].pad = i;
            n++;
        }
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayer[i].pad == 0xFF) {
            for (c = 0; c < 4; c++) {
                for (j = 0; j < 4; j++) {
                    if (GwPlayer[j].pad == c) {
                        break;
                    }
                }
                if (j == 4) {
                    break;
                }
            }
            GwPlayer[i].pad = c;
        }
    }
}

// Clear the menu tables and start the main process
void modesel_Start(void) {
    modesel_LibInit();
    modesel_MainProcess = omAddPrcObj(modesel_MainProc, 0x5000, 0x2000, 0);
}

const u8 modesel_EmptyMes[] = { 0, 0, 0, 0 };

s16 MgStoryRankTotalGet(s16);
void MgStoryNextGoto(void);
s32 func_800465E8_main(void);
void func_800465F4_main(s32);
void SLLoadBoard(void);
void Hu3DCamAttach(s16, s32);
void modesel_WinCreate(s32, u32, s16, s16, s16, s16, s16);
void modesel_WinMesWait(s32);
void modesel_WinMesInsert(s32, s8, s32);
void modesel_WinMesSet(s32, u32);
void modesel_PadAssign(void);
Process *modesel_CameraHoldStart(void);
void modesel_ModelMotionWait(s32);

// Run the mode select menu
void modesel_MainProc(void) {
    s32 i;
    s32 allTop;
    s32 sel;
    s32 j;
    s32 clearFlag;
    s16 seq;
    s16 model;
    u32 mode;
    u8 *p;
    s32 n;
    omOvlHisData *his;

    modesel_RecordChr = 0;
    for (i = 0; i < 6; i++) {
        if (MgStoryRankTotalGet(i) >= 0) {
            modesel_RecordChr = i;
            break;
        }
    }
    if (_CheckFlag(0x21) != 0) {
        modesel_RecordChr = 0;
    } else if (_CheckFlag(0x22) != 0) {
        modesel_RecordChr = 1;
    } else if (_CheckFlag(0x23) != 0) {
        modesel_RecordChr = 2;
    } else if (_CheckFlag(0x24) != 0) {
        modesel_RecordChr = 3;
    } else if (_CheckFlag(0x25) != 0) {
        modesel_RecordChr = 4;
    } else if (_CheckFlag(0x26) != 0) {
        modesel_RecordChr = 5;
    }
    Hu3DBGColorSet(0, 0x40, 0x40);
    Hu3DBGColorF = 0;
    modesel_StarStateClear();
    modesel_RecordRead();
    modesel_ModelsCreate();
    modesel_PulseStateClear();
    modesel_CameraTurnClear();
    modesel_PanelSprCreate();
    modesel_PanelSprDispOn();
    if (GwStory.stage == 12 && func_800465D0_main() == 0) {
        HuAudSeqPlay(0x29);
    } else {
        HuAudSeqPlay(4);
    }
    modesel_CameraModelProc = modesel_CameraModelStart();
    if (omovlevtno != 1) {
        if (omovlevtno == 2) {
            WipeColorSet(0xFF, 0xFF, 0xFF);
        }
        WipeCreateIn(11, 16);
        model = modesel_ModelIdGet(11);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DCamAttach(model, 0);
        HuPrcSleep(16);
    } else {
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreateIn(11, 16);
        modesel_PanelSprDispOff();
        HuPrcSleep(1);
        modesel_ModelMotionTimeSet(13, 0);
        modesel_ModelMotionAttrReset(13, 1);
        HuPrcSleep(15);
        modesel_ModelMotionWait(13);
        model = modesel_ModelIdGet(11);
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DCamAttach(model, 0);
        modesel_PanelSprDispOn();
    }
    if (func_800465D0_main() == 1) {
        if (_CheckFlag(0x16) != 0) {
            goto show;
        }
        clearFlag = 0x17;
    } else {
        clearFlag = 0x28;
    }
    if (_CheckFlag(clearFlag) != 0) {
    show:
        modesel_ModelMotionTimeSet(5, 0);
        modesel_ModelMotionAttrReset(5, 1);
        modesel_ModelMotionWait(5);
    }
    if (GwStory.stage == 12 && func_800465D0_main() == 0) {
        omDelPrcObj(modesel_CameraModelProc);
        modesel_CameraModelProc = modesel_CameraHoldStart();
        modesel_MillenniumStarObj = modesel_MillenniumStarHoverStart(10);
    } else {
        modesel_MillenniumStarObj = modesel_MillenniumStarArriveStart(10);
    }
    modesel_ModelDispOn(10);
    HuPrcSleep(40);
    modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
    HuAudFXPlay(0x159);
    if (func_800465D0_main() == 1) {
        if (func_800465E8_main() == 0) {
            modesel_WinCreate(0, 0x3100, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
            HuPrcSleep(30);
            modesel_WinMesWait(0);
            sel = -1;
            if (_CheckFlag(0x21) != 0) {
                sel = 0;
            } else if (_CheckFlag(0x22) != 0) {
                sel = 1;
            } else if (_CheckFlag(0x23) != 0) {
                sel = 2;
            } else if (_CheckFlag(0x24) != 0) {
                sel = 3;
            } else if (_CheckFlag(0x25) != 0) {
                sel = 4;
            } else if (_CheckFlag(0x26) != 0) {
                sel = 5;
            }
            _ClearFlag(0x21);
            _ClearFlag(0x22);
            _ClearFlag(0x23);
            _ClearFlag(0x24);
            _ClearFlag(0x25);
            _ClearFlag(0x26);
            if (sel != -1) {
                modesel_WinMesSet(0, 0x311A);
                modesel_WinMesInsert(0, 0, sel + 0x1C00);
                modesel_WinMesWait(0);
                allTop = 1;
                for (j = 0; j < 12; j++) {
                    allTop &= -(GwStory.recordGrades[sel][j] >= 4);
                }
                allTop &= -(GwStory.recordLastGrade[sel] >= 4);
                if (allTop) {
                    modesel_WinMesSet(0, 0x313B);
                    modesel_WinMesWait(0);
                    modesel_WinKill(0);
                    modesel_WinCreate(0, (s32)modesel_EmptyMes, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
                }
            }
            func_800465F4_main(1);
            modesel_WinMesSet(0, 0x3101);
        } else {
            modesel_WinCreate(0, 0x3101, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
        }
        modesel_WinMesWait(0);
        HuPrcVSleep();
    } else {
        sel = -1;
        if (GwStory.stage == 12) {
            modesel_WinCreate(0, 0x3136, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
            modesel_WinMesWait(0);
            modesel_WinMesSet(0, 0x3119);
        } else {
            if (_CheckFlag(0x21) != 0) {
                sel = 0;
            } else if (_CheckFlag(0x22) != 0) {
                sel = 1;
            } else if (_CheckFlag(0x23) != 0) {
                sel = 2;
            } else if (_CheckFlag(0x24) != 0) {
                sel = 3;
            } else if (_CheckFlag(0x25) != 0) {
                sel = 4;
            } else if (_CheckFlag(0x26) != 0) {
                sel = 5;
            }
            _ClearFlag(0x21);
            _ClearFlag(0x22);
            _ClearFlag(0x23);
            _ClearFlag(0x24);
            _ClearFlag(0x25);
            _ClearFlag(0x26);
            if (sel != -1) {
                modesel_WinCreate(0, (s32)modesel_EmptyMes, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
                modesel_WinMesSet(0, 0x311A);
                modesel_WinMesInsert(0, 0, sel + 0x1C00);
                modesel_WinMesWait(0);
                allTop = 1;
                for (j = 0; j < 12; j++) {
                    allTop &= -(GwStory.recordGrades[sel][j] >= 4);
                }
                allTop &= -(GwStory.recordLastGrade[sel] >= 4);
                if (allTop) {
                    modesel_WinMesSet(0, 0x313B);
                    modesel_WinMesWait(0);
                }
                modesel_WinKill(0);
            }
            n = modesel_StageBoardGet(GwStory.stage);
            modesel_WinCreate(0, (s32)modesel_EmptyMes, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
            modesel_WinMesInsert(0, 0, n + 0x3127);
            modesel_WinMesSet(0, 0x3134);
        }
        modesel_WinMesWait(0);
    }
    modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
    mode = modesel_ChoiceRun();
    Hu3DBGColorF = 1;
    if (mode == 16) {
        WipeColorSet(0xFF, 0xFF, 0xFF);
    }
    WipeCreateOut(11, 20);
    HuAudSeqFadeOut(20);
    HuPrcSleep(20);
    modesel_WinKill(0);
    modesel_CameraMoveStop();
    modesel_CameraModelStop(modesel_CameraModelProc);
    modesel_PanelSprKill();
    modesel_PulseStopAll();
    modesel_ModelsKill();
    omDelPrcObj(modesel_MainProcess);
    HuWinAllKill();
    omOvlKill();
    switch (mode) {
        case 0:
            omOvlCallEx(0x7C, modesel_RecordChrLo, 0x4000);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 1:
            omOvlCallEx(0x7B, 0, 0x91);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 2:
            while (1) {
                HuPrcVSleep();
            }
        case 4:
            GwSystem.playMode = (GwSystem.playMode & 4) | 2;
            omOvlCallEx(0x78, 1, 0x4090);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 5:
            SLLoadDuel();
            _SetFlag(0);
            GwSystem.playMode = 2;
            omOvlCallEx(0x5A, 0, 0x4090);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 6:
            GwSystem.playMode = 2;
            omOvlCallEx(0x78, 8, 0x91);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 7:
            GwSystem.playMode = 1;
            omOvlCallEx(0x78, 0, 0x91);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 8:
            SLLoadBoard();
            GwSystem.playMode = 1;
            _SetFlag(0);
            omOvlCallEx(0x47, 0, 0x92);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 9:
            GwSystem.playMode = (GwSystem.playMode & 4) | 1;
            omOvlCallEx(0x78, 7, 0x91);
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 10:
            if (GwStory.stage == 12) {
                omOvlCallEx(0x41, 0, 0x94);
                omOvlHisChg(1, 0x77, 0, 0x91);
                MgStoryNextGoto();
                modesel_PadAssign();
            } else {
                if (GwSystem.playMode & 1) {
                    omOvlCallEx(0x78, 2, 0x91);
                } else {
                    omOvlCallEx(0x78, 3, 0x91);
                }
                omOvlHisChg(1, 0x77, 0, 0x91);
            }
            break;
        case 11:
            SLLoadStory();
            _SetFlag(0);
            if (GwStory.stage == 12) {
                while (1) {
                    HuPrcVSleep();
                }
            }
            if (GwSystem.playMode & 1) {
                omOvlCallEx(0x47, 0, 0x92);
            } else {
                omOvlCallEx(0x5A, 0, 0x4090);
            }
            omOvlHisChg(1, 0x77, 0, 0x91);
            his = &omovlhis[omovlhisidx];
            his->overlayID = 0x7D;
            his->event = 0;
            his->stat = 0x4090;
            omovlhisidx++;
            break;
        case 13:
            if (func_800465D0_main() == 1) {
                omOvlCallEx(0x78, 5, 0x91);
            } else {
                omOvlCallEx(0x78, 6, 0x91);
            }
            omOvlHisChg(1, 0x77, 0, 0x91);
            break;
        case 14:
            omOvlCallEx(0x41, 0, 0x94);
            omOvlHisChg(1, 0x77, 0, 0x91);
            MgStoryNextGoto();
            modesel_PadAssign();
            break;
        case 12:
            break;
        case 15:
        case 16:
        default:
            omOvlHisChg(1, 0x7A, 0, 0x92);
            if (!(omOvlReturnEx(1) & 0xFFFF)) {
                osSyncPrintf("\n%d:omMapReturn ERROR!\n", 944);
            }
            break;
    }
    while (1) {
        HuPrcVSleep();
    }
}

// Keep the camera following the camera model.
void modesel_CameraProc(void) {
    Hu3DCamSetPerspective(0, modesel_CameraFov, modesel_CameraNear, modesel_CameraFar);
    while (TRUE) {
        modesel_CameraUpdate(0);
        HuPrcVSleep();
    }
}

// Keep the camera at the stored position.
void modesel_CameraHoldProc(void) {
    while (TRUE) {
        modesel_CameraApply(&modesel_CameraVecs[0], &modesel_CameraVecs[1], &modesel_CameraVecs[2]);
        HuPrcVSleep();
    }
}

// Copy the camera from the model once.
void modesel_CameraSetOnce(Process *process) {
    Vec pos;
    Vec target;
    Vec up;

    modesel_CameraModelGet(&pos, &target, &up);
    modesel_CameraApply(&pos, &target, &up);
    omDelPrcObj(process);
}

// Store the camera and start holding it there.
Process *modesel_CameraHoldStart(void) {
    modesel_CameraModelGet(&modesel_CameraVecs[0], &modesel_CameraVecs[1], &modesel_CameraVecs[2]);
    return omAddPrcObj(modesel_CameraHoldProc, 0x5000, 0x1800, 0);
}

// Set the stored camera position.
void modesel_CameraPosSet(Vec *pos, Vec *target, Vec *up) {
    HuVecCopy3F(pos, &modesel_CameraVecs[0]);
    HuVecCopy3F(target, &modesel_CameraVecs[1]);
    HuVecCopy3F(up, &modesel_CameraVecs[2]);
}

// Get the stored camera position.
void modesel_CameraPosGet(Vec *pos, Vec *target, Vec *up) {
    HuVecCopy3F(&modesel_CameraVecs[0], pos);
    HuVecCopy3F(&modesel_CameraVecs[1], target);
    HuVecCopy3F(&modesel_CameraVecs[2], up);
}

// Copy the camera from the model to the game camera.
void modesel_CameraUpdate(s32 unused) {
    Vec pos;
    Vec target;
    Vec up;

    modesel_CameraModelGet(&pos, &target, &up);
    modesel_CameraApply(&pos, &target, &up);
}

typedef struct ModeselUpCam {
    char unk00[8];
    Vec pos;
    Vec at;
} ModeselUpCam;

#define MS_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define MS_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define MS_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Read position, target and up direction from the camera model.
s32 modesel_CameraModelGet(Vec *pos, Vec *at, Vec *up) {
    ModeselUpCam *cam;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 a;

    cam = *(ModeselUpCam **)((u8 *)HmfModelData[gCameraList->modelNo].hmf + 0xBC);
    pos->x = cam->pos.x;
    pos->y = cam->pos.y;
    pos->z = cam->pos.z;
    at->x = cam->at.x;
    at->y = cam->at.y;
    at->z = cam->at.z;
    a = -90.0f;
    dx = at->x - pos->x;
    dy = at->y - pos->y;
    dz = at->z - pos->z;
    len = dx * dx + dy * dy;
    len = HuSqrtf(len + dz * dz);
    dx /= len;
    dy /= len;
    dz /= len;
    cx = dy * dz - dz * (dy + 1.0f);
    cy = dz * dx - dx * dz;
    cz = dx * (dy + 1.0f) - dy * dx;
    up->x = MS_ROT_X(dx, dy, dz, a, cx, cy, cz);
    up->y = MS_ROT_Y(dx, dy, dz, a, cx, cy, cz);
    up->z = MS_ROT_Z(dx, dy, dz, a, cx, cy, cz);
    return 1;
}

// Apply a position, target and up direction to the game camera.
void modesel_CameraApply(Vec *pos, Vec *target, Vec *up) {
    Hu3DCamSetPositionOrientation(0, pos, target, up);
    Hu3DCamUpdateMtx(0);
}

// Forget the camera turn object
void modesel_CameraTurnClear(void) {
    modesel_CameraMove.obj = NULL;
}

// Ease the camera target toward a new point
void modesel_CameraMoveUpdate(omObjData *obj) {
    Vec pos;
    Vec target;
    Vec up;
    Vec from;
    Vec to;
    Vec cur;
    f32 t;
    f32 s;

    HuVecCopy3F(&from, &modesel_CameraMove.from);
    HuVecCopy3F(&to, &modesel_CameraMoveTarget);
    t = (f32)modesel_CameraMove.cnt / (f32)modesel_CameraMove.dur;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        s = 1.0f;
    } else {
        s = sindf(t * 90.0f);
    }
    HuVecCopyXYZ(&cur, (to.x - from.x) * s + from.x, (to.y - from.y) * s + from.y, (to.z - from.z) * s + from.z);
    modesel_CameraPosSet(&pos, &target, &up);
    if (modesel_CameraMove.cnt > modesel_CameraMove.dur) {
        omDelObj(obj);
        modesel_CameraPosGet(&pos, &to, &up);
        modesel_CameraMove.obj = NULL;
    } else {
        modesel_CameraMove.cnt++;
        modesel_CameraPosGet(&pos, &cur, &up);
    }
}

// Stop the camera movement
void modesel_CameraMoveStop(void) {
    if (modesel_CameraMove.obj != NULL) {
        omDelObj(modesel_CameraMove.obj);
    }
    modesel_CameraMove.obj = NULL;
}

// Start moving the camera to look at a menu choice
omObjData *modesel_CameraMoveStart(s32 choice, s32 frames) {
    Vec pos;
    Vec target;
    Vec up;
    Vec dest;
    omObjData *obj;

    if (modesel_CameraMove.obj != NULL) {
        omDelObj(modesel_CameraMove.obj);
    }
    obj = omAddObj(6, 0, 0, -1, modesel_CameraMoveUpdate);
    obj->work[0] = 0;
    obj->work[1] = 0;
    modesel_CameraMove.obj = obj;
    modesel_CameraMove.cnt = 0;
    modesel_CameraMove.dur = frames;
    modesel_CameraMove.choice = choice;
    modesel_CameraPosSet(&pos, &target, &up);
    HuVecCopyXYZ(&modesel_CameraMove.from, target.x, target.y, target.z);
    if (choice < 0) {
        dest.x = 0.0f;
    } else {
        modesel_ChoiceModelPosGet(choice, &dest.x, &dest.y, &dest.z);
    }
    dest.y = target.y;
    dest.z = target.z;
    HuVecCopyXYZ(&modesel_CameraMoveTarget, dest.x, dest.y, dest.z);
    return obj;
}

// Shake the camera up and down, less and less
void modesel_CameraShakeUpdate(omObjData *obj) {
    Vec pos;
    Vec target;
    s32 cnt;
    f32 r;
    f32 d;

    cnt = modesel_CameraShake.cnt;
    HuVecCopy3F(&pos, &modesel_CameraShake.pos);
    HuVecCopy3F(&target, &modesel_CameraShake.target);
    if (cnt > 32) {
        omDelObj(obj);
        modesel_CameraShake.obj = NULL;
        cnt = 0;
    } else {
        modesel_CameraShake.flip = ~modesel_CameraShake.flip;
        if (modesel_CameraShake.flip != 0) {
            r = rand8() & 0xFF;
        } else {
            r = -(f32)(rand8() & 0xFF);
        }
        r = r * (1.0f / 255.0f) * ((1.0f - cnt * (1.0f / 32.0f)) * 0.8f + 0.2f);
        d = r * 40.0f;
        pos.y += d;
        target.y += d;
    }
    modesel_CameraPosGet(&pos, &target, &modesel_CameraShake.up);
    modesel_CameraShake.cnt = cnt + 1;
}

// Stop the camera shake
void modesel_CameraShakeStop(void) {
    omObjData **slot = &modesel_CameraShake.obj;

    if (*slot != NULL) {
        omDelObj(*slot);
        *slot = NULL;
    }
}

// Start the camera shake
void modesel_CameraShakeStart(void) {
    modesel_CameraShake.obj = omAddObj(6, 0, 0, -1, modesel_CameraShakeUpdate);
    modesel_CameraShake.cnt = 0;
    modesel_CameraPosSet(&modesel_CameraShake.pos, &modesel_CameraShake.target, &modesel_CameraShake.up);
    modesel_CameraShake.flip = 1;
}

// Get the angle of the line between two points
f32 modesel_AngleGet(f32 fromX, f32 fromZ, f32 toX, f32 toZ) {
    return -(atan2df(toZ - fromZ, toX - fromX) - 90.0f);
}

// Blend between the angles of two directions, the short way round
void modesel_AngleBlend(Vec *from, Vec *to, f32 t, Vec *out) {
    f32 a0;
    f32 a1;
    f32 b;
    f32 a;

    a0 = modesel_AngleGet(0.0f, 0.0f, from->x, from->z);
    if (a0 < 0.0f) {
        a0 += 360.0f;
    }
    a1 = modesel_AngleGet(0.0f, 0.0f, to->x, to->z);
    if (a1 < 0.0f) {
        a1 += 360.0f;
    }
    if (-from->z * to->x + from->x * to->z > 0.0f) {
        if (a1 - a0 < 0.0f) {
            b = a1;
        } else {
            b = a1 - 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a < 0.0f) {
            a += 360.0f;
        }
    } else {
        if (a1 - a0 > 0.0f) {
            b = a1;
        } else {
            b = a1 + 360.0f;
        }
        a = (b - a0) * t + a0;
        if (a > 360.0f) {
            a -= 360.0f;
        }
        // a1 is not used after this, but gcc needs the check to pick the right float registers
        if (a1 > 360.0f) {
            a1 -= 360.0f;
        }
    }
    out->x = sindf(a);
    out->y = 0.0f;
    out->z = cosdf(a);
}

// Turn the camera toward a new point
void modesel_CameraTurnUpdate(omObjData *obj) {
    Vec pos;
    Vec target;
    Vec up;
    Vec dir;
    Vec from;
    Vec to;
    Vec va;
    Vec vb;
    f32 t;
    f32 r;
    f32 s;
    f32 len;
    f32 la;

    t = (f32)modesel_CameraMove.cnt / (f32)modesel_CameraMove.dur;
    if (t < 0.0f) {
        t = 0.0f;
    }
    r = (t > 1.0f) ? 1.0f : t;
    modesel_CameraPosSet(&pos, &target, &up);
    HuVecCopy3F(&from, &modesel_CameraMove.from);
    HuVecCopy3F(&to, &modesel_CameraMoveTarget);
    HuVecCopyXYZ(&target, (to.x - from.x) * r + from.x, (to.y - from.y) * r + from.y, (to.z - from.z) * r + from.z);
    HuVecCopyXYZ(&va, from.x - pos.x, 0.0f, from.z - pos.z);
    HuVecCopyXYZ(&vb, to.x - pos.x, 0.0f, to.z - pos.z);
    s = sindf(r * 90.0f);
    modesel_AngleBlend(&va, &vb, s, &dir);
    la = HuVecGetLength3F(&va);
    t = (HuVecGetLength3F(&vb) - la) * s + la;
    HuVecCopyXYZ(&target, t * dir.x + pos.x, (to.y - from.y) + from.y, t * dir.z + pos.z);
    if (modesel_CameraMove.cnt > modesel_CameraMove.dur) {
        omDelObj(obj);
        modesel_CameraPosGet(&pos, (Vec *)(&modesel_CameraMove + 1), &up);
        modesel_CameraMove.obj = NULL;
    } else {
        modesel_CameraMove.cnt++;
        modesel_CameraPosGet(&pos, &target, &up);
    }
}

// Start turning the camera to look at a menu choice
omObjData *modesel_CameraTurnStart(s32 choice, s32 frames) {
    Vec pos;
    Vec target;
    Vec up;
    omObjData *obj;

    if (modesel_CameraMove.obj != NULL) {
        omDelObj(modesel_CameraMove.obj);
    }
    obj = omAddObj(6, 0, 0, -1, modesel_CameraTurnUpdate);
    obj->work[0] = 0;
    obj->work[1] = 0;
    modesel_CameraMove.obj = obj;
    modesel_CameraMove.cnt = 0;
    modesel_CameraMove.dur = frames;
    modesel_CameraMove.choice = choice;
    modesel_CameraPosSet(&pos, &target, &up);
    HuVecCopy3F(&modesel_CameraMove.from, &target);
    if (choice < 0) {
        target.x = 0.0f;
    } else {
        modesel_ChoiceModelPosGet(choice, &target.x, &target.y, &target.z);
    }
    HuVecCopyXYZ(&modesel_CameraMoveTarget, target.x, target.y, target.z);
    return obj;
}

// Turn a tilt of the stick into a button press, once per tilt
s32 modesel_StickButtonsGet(s32 pad) {
    int sx = HuPadStkX[pad];
    int sy = HuPadStkY[pad];
    s32 ax;
    s32 ay;
    s32 dir;

    if (modesel_StickHeld != 0) {
        if ((sx == 0) & (sy == 0)) {
            modesel_StickHeld = 0;
        }
        return 0;
    }
    if ((sx != 0) | (sy != 0)) {
        ax = (sx < 0) ? -sx : sx;
        ay = (sy < 0) ? -sy : sy;
        modesel_StickHeld = (ay < ax)
                                 ? ((ay * 2 < ax) ? ((sx < 0) ? 0x200 : 0x100)
                                                  : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)))
                                 : ((ax * 2 < ay) ? ((sy < 0) ? 0x400 : 0x800)
                                                  : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)));
    }
    return modesel_StickHeld;
}

// Clear the state of the three stars
void modesel_StarStateClear(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        modesel_StarState[i].unk08 = 0;
        modesel_StarState[i].dur = 0;
        modesel_StarState[i].cnt = 0;
    }
}

// Make a star float up and down
void modesel_StarHoverUpdate(omObjData *obj) {
    s32 idx;
    s32 cnt;
    f32 s;
    f32 a;

    idx = obj->work[0];
    cnt = obj->work[1];
    a = cnt * 1.4117647f;
    s = sindf(a);
    modesel_ModelIdGet(idx);
    modesel_StarPosApply(idx, 0.0f, s * 8.0f + 8.0f + 8.0f, 0.0f, s * 16.0f + 20.0f);
    obj->work[1] = cnt + 4;
}

// Stop the movement of a star
void modesel_StarMoveStop(s32 index) {
    ModeselObj18 *slot;

    index -= 7;
    if (modesel_StarObj[index].obj != NULL) {
        omDelObj(modesel_StarObj[index].obj);
    }
    modesel_StarObj[index].obj = NULL;
}

// Start a star floating
omObjData *modesel_StarHoverStart(s32 idx) {
    omObjData *obj;
    s32 i;

    i = idx - 7;
    if (modesel_StarObj[i].obj != NULL) {
        modesel_StarMoveStop(idx);
    }
    obj = omAddObj(6, 0, 0, -1, modesel_StarHoverUpdate);
    modesel_StarObj[i].obj = obj;
    obj->work[0] = idx;
    obj->work[1] = rand8() & 0xFF;
    modesel_StarState[i].cnt = 0;
    modesel_StarState[i].dur = 0;
    return obj;
}

// Bring a star down to its resting height
void modesel_StarSettleUpdate(omObjData *obj) {
    s32 idx;
    s32 cnt;
    s32 i;
    f32 s;
    f32 t;

    idx = obj->work[0];
    i = idx - 7;
    cnt = obj->work[1];
    t = cnt * 0.1f;
    t = 1.0f - t;
    s = (t < 0.0f) ? 0.0f : t;
    modesel_StarPosApply(idx, 0.0f, (((Vec *)modesel_StarObj[i].unk_04)->y - 10.0f) * s + 10.0f, 0.0f, 0.0f);
    if (cnt < 10) {
        cnt++;
    }
    obj->work[1] = cnt;
}

// Start bringing a star down
omObjData *modesel_StarSettleStart(s32 idx) {
    omObjData *obj;
    s32 i;
    f32 s;

    i = idx - 7;
    obj = modesel_StarObj[i].obj;
    if (obj != NULL) {
        s = (s32)obj->work[1] * 1.4117647f;
        s = sindf(s);
        HuVecCopyXYZ((Vec *)modesel_StarObj[i].unk_04, 0.0f, s * 8.0f + 8.0f + 8.0f, 0.0f);
        omDelObj(modesel_StarObj[i].obj);
    } else {
        HuVecCopyXYZ((Vec *)modesel_StarObj[i].unk_04, 0.0f, 0.0f, 0.0f);
    }
    modesel_StarObj[i].obj = omAddObj(6, 0, 0, -1, modesel_StarSettleUpdate);
    ((s32 *)&modesel_StarObj[i])[-1] = 0;
    obj->work[0] = idx;
    return obj;
}

// Set motion attribute 1 of a model, and clear it 50 frames later.
void modesel_ModelMotionAttrPulseUpdate(omObjData *obj) {
    s32 index = obj->work[0];
    s32 time = obj->work[1];

    if (time == 200) {
        modesel_ModelAttrSet(index, 0);
    } else if (time == 0) {
        modesel_ModelAttrSet(index, 1);
    }
    time += 4;
    obj->work[1] = time;
}

// Start setting a model's motion attribute 1 for 50 frames.
void modesel_ModelMotionAttrPulseStart(s32 slot) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_ModelMotionAttrPulseUpdate);

    obj->work[0] = slot;
    obj->work[1] = 0;
}

// Drop a star from its place without any spin, then hide it.
void modesel_StarFallUpdate(omObjData *obj) {
    Vec pos;
    s32 idx;
    s32 cnt;
    f32 h;
    f32 b;

    idx = obj->work[0];
    cnt = obj->work[1];
    h = cnt * (1.0f / 255.0f);
    pos.x = modesel_StarPos[idx - 7].x;
    pos.y = modesel_StarPos[idx - 7].y;
    pos.z = modesel_StarPos[idx - 7].z;
    h *= 400.0f;
    pos.y -= h;
    modesel_ModelPosSet(idx, 0.0f, 0.0f, 0.0f);
    b = (pos.y + 20.0f) - 12.0f;
    if (b < 0.0f) {
        b = 0.0f;
    }
    modesel_StarPosSet(idx, pos.x, pos.y, pos.z, b);
    modesel_StarRotSet(idx, 0);
    modesel_StarMtxUpdate(idx);
    cnt += 20;
    if (cnt != 100) {
        if (cnt >= 256) {
            omDelObj(obj);
            modesel_ModelDispOff(idx);
        }
    }
    obj->work[1] = cnt;
}

// Short wait, then start the star falling
void modesel_StarFallWait(omObjData *obj) {
    Vec pos;
    s32 idx;
    s32 cnt;
    f32 h;

    idx = obj->work[0];
    cnt = obj->work[1];
    pos.x = modesel_StarPos[idx - 7].x;
    pos.y = modesel_StarPos[idx - 7].y;
    pos.z = modesel_StarPos[idx - 7].z;
    modesel_ModelPosSet(idx, 0.0f, 0.0f, 0.0f);
    h = (pos.y + 20.0f) - 12.0f;
    if (h < 0.0f) {
        h = 0.0f;
    }
    modesel_StarPosSet(idx, pos.x, pos.y, pos.z, h);
    modesel_StarRotSet(idx, 0);
    modesel_StarMtxUpdate(idx);
    cnt++;
    if (cnt > 20) {
        HuAudFXPlay(0x2E2);
        obj->func = modesel_StarFallUpdate;
        obj->work[1] = 0;
    }
    obj->work[1] = cnt;
}

// Keep a star spinning where its flight ended, for a moment, before it drops back in.
void modesel_StarRiseUpdate(omObjData *obj) {
    Vec pos;
    s32 idx;
    s32 cnt;

    idx = obj->work[0];
    cnt = obj->work[1];
    pos.x = modesel_StarPos[idx - 7].x;
    pos.y = modesel_StarPos[idx - 7].y;
    pos.z = modesel_StarPos[idx - 7].z;
    modesel_ModelPosSet(idx, 0.0f, 0.0f, 0.0f);
    modesel_StarPosSet(idx, pos.x, pos.y, pos.z, (pos.y + 20.0f) - 12.0f);
    modesel_StarSpin(idx, 35.5f);
    modesel_StarMtxUpdate(idx);
    cnt += 20;
    if (cnt >= 256) {
        cnt = 0;
        modesel_StarPos[idx - 7].x = pos.x;
        modesel_StarPos[idx - 7].y = pos.y;
        modesel_StarPos[idx - 7].z = pos.z;
        obj->func = modesel_StarFallWait;
    }
    obj->work[1] = cnt;
}

// Fly a star toward the front of the screen
void modesel_StarFlyUpdate(omObjData *obj) {
    Vec pos;
    Vec dst;
    Vec cur;
    s32 idx;
    s32 cnt;
    f32 t;
    f32 c;
    f32 k;

    idx = obj->work[0];
    cnt = obj->work[1];
    t = cnt * (1.0f / 255.0f);
    c = (t < 1.0) ? t : 1.0f;
    k = c * -5.0f * (c - 1.2f);
    pos.x = modesel_StarPos[idx - 7].x;
    pos.y = modesel_StarPos[idx - 7].y;
    pos.z = modesel_StarPos[idx - 7].z;
    HuVecCopyXYZ(&dst, 0.0f, 200.0f, 300.0f);
    cur.x = (dst.x - pos.x) * t + pos.x;
    cur.y = (dst.y - pos.y) * k + pos.y;
    cur.z = (dst.z - pos.z) * t + pos.z;
    modesel_ModelPosSet(idx, 0.0f, 0.0f, 0.0f);
    modesel_StarPosSet(idx, cur.x, cur.y, cur.z, (cur.y + 20.0f) - 12.0f);
    modesel_StarSpin(idx, 35.5f);
    modesel_StarMtxUpdate(idx);
    cnt += 12;
    if (cnt >= 256) {
        obj->work[1] = 0;
        modesel_StarPos[idx - 7].x = cur.x;
        modesel_StarPos[idx - 7].y = cur.y;
        modesel_StarPos[idx - 7].z = cur.z;
        obj->func = modesel_StarRiseUpdate;
    } else {
        obj->work[1] = cnt;
    }
}

// Start flying a star to the front
void modesel_StarFlyStart(s32 star) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_StarFlyUpdate);

    obj->work[0] = star;
    obj->work[1] = 0;
}

// Float the Millennium Star in place, turning to face the camera
void modesel_MillenniumStarHoverUpdate(omObjData *obj) {
    Vec cur;
    Vec base;
    Vec pos;
    Vec target;
    Vec up;
    f32 px;
    f32 py;
    f32 pz;
    s32 idx;
    s32 t;
    f32 s;
    f32 d;
    f32 rot;

    idx = obj->work[0];
    t = obj->work[1];
    d = t;
    s = sindf(d * 1.4117647f);
    HuVecCopy3F(&base, &modesel_MillenniumStarFrom);
    HuVecCopyXYZ(&cur, base.x, s * 5.0f * 5.0f + base.y, base.z);
    modesel_ModelPosSet(idx, cur.x, cur.y, cur.z);
    t++;
    modesel_CameraPosSet(&pos, &target, &up);
    modesel_ModelPosGet(10, &px, &py, &pz);
    rot = modesel_MillenniumStarRot;
    d = modesel_AngleOfVec(pos.x - px, pos.z - pz);
    d -= rot;
    if (d < -2.0f) {
        rot -= 2.0f;
    }
    rot = (rot < 0.0f) ? rot + 360.0f : rot;
    if (d > 2.0f) {
        rot += 2.0f;
    }
    rot = (rot > 360.0f) ? rot - 360.0f : rot;
    modesel_MillenniumStarRot = rot;
    modesel_ModelRotSet(10, 0.0f, rot, 0.0f);
    obj->work[1] = t;
}

// Fly the Millennium Star in, then let it float
void modesel_MillenniumStarArriveUpdate(omObjData *obj) {
    Vec cur;
    Vec from;
    Vec to;
    s32 idx;
    s32 cnt;
    f32 t;
    f32 s;

    idx = obj->work[0];
    cnt = obj->work[1];
    t = cnt * 0.05f;
    s = (t > 1.0f) ? 1.0f : t * t;
    t = -3.0f;
    t = s * t * (s - 4.0f / 3.0f);
    HuVecCopy3F(&from, &modesel_MillenniumStarFrom);
    HuVecCopy3F(&to, &modesel_MillenniumStarTo);
    HuVecCopyXYZ(&cur, (to.x - from.x) * s + from.x, (to.y - from.y) * t + from.y, (to.z - from.z) * s + from.z);
    modesel_ModelPosSet(idx, cur.x, cur.y, cur.z);
    if (cnt > 20) {
        obj->func = modesel_MillenniumStarHoverUpdate;
        HuVecCopy3F(&modesel_MillenniumStarFrom, &cur);
        cnt = 0;
    } else {
        cnt++;
    }
    obj->work[1] = cnt;
}

// Start the Millennium Star flying in
omObjData *modesel_MillenniumStarArriveStart(s32 index) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_MillenniumStarArriveUpdate);

    obj->work[0] = index;
    obj->work[1] = 0;
    modesel_ModelPosGet(index, &modesel_MillenniumStarFrom.x, &modesel_MillenniumStarFrom.y, &modesel_MillenniumStarFrom.z);
    HuVecCopyXYZ(&modesel_MillenniumStarTo, 0.0f, 25.0f, 300.0f);
    modesel_MillenniumStarRot = 0;
    return obj;
}

// Start the Millennium Star floating
omObjData *modesel_MillenniumStarHoverStart(s32 index) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_MillenniumStarHoverUpdate);

    obj->work[0] = index;
    obj->work[1] = 0;
    modesel_ModelPosGet(index, &modesel_MillenniumStarFrom.x, &modesel_MillenniumStarFrom.y, &modesel_MillenniumStarFrom.z);
    modesel_MillenniumStarRot = 0;
    return obj;
}

// Fly the Millennium Star out
void modesel_MillenniumStarLeaveUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    s32 idx;
    s32 t;
    f32 f;

    idx = obj->work[0];
    t = obj->work[1];
    f = t * 0.05f;
    HuVecCopy3F(&from, &modesel_MillenniumStarFrom);
    HuVecCopy3F(&to, &modesel_MillenniumStarTo);
    HuVecCopyXYZ(&pos, (to.x - from.x) * f + from.x, (to.y - from.y) * f + from.y, (to.z - from.z) * f + from.z);
    modesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    if (t < 21) {
        t++;
    }
    obj->work[1] = t;
}

// Start the Millennium Star flying out
omObjData *modesel_MillenniumStarLeaveStart(s32 index) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_MillenniumStarLeaveUpdate);

    obj->work[0] = index;
    obj->work[1] = 0;
    modesel_ModelPosGet(index, &modesel_MillenniumStarFrom.x, &modesel_MillenniumStarFrom.y, &modesel_MillenniumStarFrom.z);
    HuVecCopyXYZ(&modesel_MillenniumStarTo, 0.0f, -400.0f, 300.0f);
    return obj;
}

// Turn the Millennium Star toward the camera
void modesel_MillenniumStarFaceCamera(void) {
    Vec p;
    Vec pos;
    Vec target;
    Vec up;

    modesel_ModelPosGet(10, &p.x, &p.y, &p.z);
    modesel_CameraPosSet(&pos, &target, &up);
    modesel_ModelRotSet(10, 0.0f, modesel_AngleOfVec(pos.x - p.x, pos.z - p.z), 0.0f);
}

// Lower the Millennium Star out of view, then hide it.
void modesel_MillenniumStarDropUpdate(omObjData *obj) {
    Vec pos;
    s32 idx = 10;
    s32 cnt = obj->work[0];
    f32 h = cnt * (1.0f / 255.0f);
    f32 ty;

    // ty is never used here (func_8010ADC8 has the same clamp), but the check is needed to match
    if (h < 1.0) {
        ty = h;
    } else {
        ty = 1.0f;
    }
    pos.x = modesel_MillenniumStarHopEnd.x;
    pos.y = modesel_MillenniumStarHopEnd.y - (h * 400.0f);
    pos.z = modesel_MillenniumStarHopEnd.z;
    modesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    cnt += 20;
    modesel_MillenniumStarFaceCamera();
    if (cnt >= 256) {
        omDelObj(obj);
        modesel_ModelDispOff(idx);
    }
    obj->work[0] = cnt;
}

// Wait 30 frames before the drop
void modesel_MillenniumStarDropWait(omObjData *obj) {
    s32 frame = obj->work[0];

    modesel_MillenniumStarFaceCamera();
    frame++;
    if (frame >= 31) {
        obj->func = modesel_MillenniumStarDropUpdate;
        frame = 0;
    }
    obj->work[0] = frame;
}

// Move the Millennium Star along an arc to a new spot
void modesel_MillenniumStarHopUpdate(omObjData *obj) {
    s32 frame = obj->work[0];
    Vec pos;
    f32 t;
    f32 ty;

    t = frame * (1.0f / 255.0f);
    if (t < 1.0) {
        ty = t;
    } else {
        ty = 1.0f;
    }
    pos.x = (modesel_MillenniumStarHopPos[1].x - modesel_MillenniumStarHopPos[0].x) * t + modesel_MillenniumStarHopPos[0].x;
    pos.y = (modesel_MillenniumStarHopPos[1].y - modesel_MillenniumStarHopPos[0].y) * ty + (1.0f - (ty - 0.5f) * 4.0f * (ty - 0.5f)) * 80.0f + modesel_MillenniumStarHopPos[0].y;
    pos.z = (modesel_MillenniumStarHopPos[1].z - modesel_MillenniumStarHopPos[0].z) * t + modesel_MillenniumStarHopPos[0].z;
    modesel_ModelPosSet(10, pos.x, pos.y, pos.z);
    modesel_MillenniumStarFaceCamera();
    frame += 12;
    if (frame >= 256) {
        obj->func = modesel_MillenniumStarDropWait;
        frame = 0;
    }
    obj->work[0] = frame;
}

// Start the Millennium Star hopping toward the front
omObjData *modesel_MillenniumStarHopStart(void) {
    omObjData *obj = omAddObj(6, 0, 0, -1, modesel_MillenniumStarHopUpdate);

    modesel_ModelPosGet(10, &modesel_MillenniumStarHopPos[0].x, &modesel_MillenniumStarHopPos[0].y, &modesel_MillenniumStarHopPos[0].z);
    HuVecCopyXYZ(&modesel_MillenniumStarHopEnd, 0.0f, 200.0f, 300.0f);
    obj->work[0] = 0;
    return obj;
}

// Create all the models of the menu scene
void modesel_ModelsCreate(void) {
    s16 model;
    s32 i;

    modesel_ModelCreate(0, 0xD0000, 0x2002A9);
    modesel_ModelPosSet(0, 0.0f, 0.0f, 0.0f);
    modesel_ModelScaleSet(0, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(0, 0);
    modesel_ModelAttrSet(0, 1);
    modesel_ModelCreate(1, 0xD0001, 0x229);
    modesel_ModelPosSet(1, 0.0f, 0.0f, 0.0f);
    modesel_ModelScaleSet(1, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(1, 0);
    modesel_ModelAttrSet(1, 1);
    modesel_ModelCreate(2, 0xD0002, 0x6A9);
    modesel_ModelPosSet(2, 0.0f, 0.0f, -585.0f);
    modesel_ModelScaleSet(2, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(2, 0);
    modesel_ModelAttrSet(2, 1);
    {
        char *names[] = { "mario", "luigi", "peach", "yoshi", "wario", "donkey" };

        model = modesel_ModelIdGet(2);
        for (i = 0; i < 6; i++) {
            if (MgStoryRankTotalGet(i) < 0) {
                HuMtxTransF(Hu3DModelObjGroupGet(model, names[i])->mtx, 0.0f, -4000.0f, 0.0f);
            }
        }
    }
    {
        Vec pos;

        HuVecCopyXYZ(&pos, 0.0f, 0.0f, -200.0f);
        pos.z = pos.z - 8.0f - 2.5f;
        modesel_ModelCreate(3, 0xD0003, 0x7A9);
        modesel_ModelPosSet(3, pos.x, pos.y, pos.z);
    }
    modesel_ModelScaleSet(3, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(3, 0);
    modesel_ModelAttrSet(3, 1);
    modesel_ModelCreate(4, 0xD0004, 0xAA9);
    modesel_ModelPosSet(4, 0.0f, 0.0f, 0.0f);
    modesel_ModelScaleSet(4, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(4, 0);
    modesel_ModelAttrSet(4, 1);
    modesel_ModelCreate(5, 0xD0005, 0x6A9);
    modesel_ModelPosSet(5, 325.0f, 9.5f, 45.0f);
    modesel_ModelScaleSet(5, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(5, 0);
    modesel_ModelAttrSet(5, 1);
    modesel_CannonMotion = Hu3DModelObjGroupGet(modesel_ModelIdGet(5), "taiho");
    modesel_MotionCreate(0x11, 0xD000B, -1);
    modesel_ModelCreate(0x12, 0xD000C, 0xAA9);
    modesel_ModelPosSet(0x12, 275.0f, 97.0f, 122.5f);
    modesel_ModelScaleSet(0x12, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(0x12, 0);
    modesel_ModelAttrSet(0x12, 2);
    modesel_ModelDispOff(0x12);
    modesel_ModelCreate(7, 0xD0007, 0xAA9);
    modesel_ModelPosSet(7, 250.0f, 25.0f, 355.0f);
    modesel_ModelScaleSet(7, 1.0f, 1.0f, 1.0f);
    modesel_ModelAttrSet(7, 1);
    modesel_StarHoverStart(7);
    model = modesel_ModelIdGet(7);
    modesel_Stars[0].star = Hu3DModelObjGroupGet(model, "star_red");
    modesel_Stars[0].kage = Hu3DModelObjGroupGet(model, "red_kage");
    modesel_StarRotSet(7, 0);
    modesel_StarPosApply(7, 0.0f, 16.0f, 0.0f, 20.0f);
    modesel_ModelCreate(8, 0xD0008, 0xAA9);
    modesel_ModelPosSet(8, -250.0f, 25.0f, 355.0f);
    modesel_ModelScaleSet(8, 1.0f, 1.0f, 1.0f);
    modesel_ModelAttrSet(8, 1);
    modesel_StarHoverStart(8);
    model = modesel_ModelIdGet(8);
    modesel_Stars[1].star = Hu3DModelObjGroupGet(model, "star_blue");
    modesel_Stars[1].kage = Hu3DModelObjGroupGet(model, "blue_kage");
    modesel_StarRotSet(8, 0);
    modesel_StarPosApply(8, 0.0f, 0.0f, 16.0f, 20.0f);
    modesel_ModelCreate(9, 0xD0009, 0x6A9);
    modesel_ModelPosSet(9, 0.0f, 25.0f, 70.0f);
    modesel_ModelScaleSet(9, 1.0f, 1.0f, 1.0f);
    modesel_ModelAttrSet(9, 1);
    modesel_StarHoverStart(9);
    model = modesel_ModelIdGet(9);
    modesel_Stars[2].star = Hu3DModelObjGroupGet(model, "star_yellow");
    modesel_Stars[2].kage = Hu3DModelObjGroupGet(model, "yellow_kage");
    modesel_StarPosApply(9, 0.0f, 0.0f, 16.0f, 20.0f);
    modesel_ModelCreate(0xA, 0xA0122, 0xAA9);
    if (GwStory.stage == 0xC && func_800465D0_main() == 0) {
        modesel_ModelPosSet(0xA, -300.0f, 225.0f, 300.0f);
        modesel_ModelDispOn(0xA);
    } else {
        modesel_ModelPosSet(0xA, 0.0f, -75.0f, 300.0f);
        modesel_ModelDispOff(0xA);
    }
    modesel_ModelScaleSet(0xA, 1.0f, 1.0f, 1.0f);
    modesel_ModelMotionTimeSet(0xA, 0);
    HuAuraCreateDefault(modesel_ModelIdGet(0xA));
    modesel_MotionCreate(0x13, 0xA0125, 0);
    modesel_MotionCreate(0x14, 0xA0123, 0);
    modesel_ModelCreate(0xB, 0xD000D, 0x200009);
    modesel_ModelMotionTimeSet(0xB, 0);
    modesel_ModelAttrSet(0xB, 1);
    modesel_ModelCreate(0xC, 0xD000E, 0x2002B9);
    modesel_ModelMotionTimeSet(0xC, 0);
    modesel_ModelAttrSet(0xC, 1);
    modesel_ModelCreate(0xD, 0xD000F, 0x2002B9);
    modesel_ModelMotionTimeSet(0xD, 0);
    modesel_ModelAttrSet(0xD, 1);
}

// Delete all the models of the menu scene
void modesel_ModelsKill(void) {
    modesel_ModelKill(0);
    modesel_ModelKill(1);
    modesel_ModelKill(2);
    modesel_ModelKill(3);
    modesel_ModelKill(4);
    modesel_ModelKill(17);
    modesel_ModelKill(18);
    modesel_ModelKill(5);
    modesel_ModelKill(7);
    modesel_ModelKill(8);
    modesel_ModelKill(9);
    HuAuraKill(modesel_ModelIdGet(10));
    modesel_ModelKill(10);
    omDelObj(modesel_MillenniumStarObj);
    modesel_CameraMoveStop();
    modesel_ModelKill(11);
    modesel_ModelKill(12);
}

// Store a star's position and move its models there
void modesel_StarPosApply(s32 star, f32 x, f32 y, f32 z, f32 h) {
    modesel_StarPosSet(star, x, y, z, h);
    modesel_StarMtxUpdate(star);
}

// Store a star's position and shadow height
void modesel_StarPosSet(s32 idx, f32 x, f32 y, f32 z, f32 h) {
    s32 i = idx - 7;

    modesel_Stars[i].x = x;
    modesel_Stars[i].y = y;
    modesel_Stars[i].z = z;
    modesel_Stars[i].h = (h < 0.0f) ? 0.0f : h;
}

// Set the spin angle of a star
void modesel_StarRotSet(s32 star, s32 value) {
    modesel_StarRot[star - 7].angle.i = value;
}

// Move the star and shadow models to the stored position
void modesel_StarMtxUpdate(s32 idx) {
    s32 i;
    f32 y;

    i = idx - 7;
    HuMtxTransF(modesel_Stars[i].star->mtx, modesel_Stars[i].x, modesel_Stars[i].y, modesel_Stars[i].z);
    Hu3DMtxRotYApply((Mtx *)modesel_Stars[i].star->mtx, modesel_StarRot[i].angle.f);
    y = (modesel_Stars[i].y > 8.0f) ? 4.0f : -200.0f;
    HuMtxTransF(modesel_Stars[i].kage->mtx, modesel_Stars[i].x, y, modesel_Stars[i].z);
    Hu3DMtxRotYApply((Mtx *)modesel_Stars[i].kage->mtx, modesel_StarRot[i].angle.f);
}

// Turn a star by some degrees
void modesel_StarSpin(s32 idx, f32 speed) {
    s32 i;
    f32 rot;

    i = idx - 7;
    if (speed > 360.0f) {
        speed = 360.0f;
    }
    rot = speed + modesel_StarRot[i].angle.f;
    modesel_StarRot[i].angle.f = rot;
    if (rot > 360.0f) {
        modesel_StarRot[i].angle.f = rot - 360.0f;
    }
}

// Play the camera animation and start following it
Process *modesel_CameraModelStart(void) {
    s16 model;

    model = modesel_ModelIdGet((omovlevtno != 1) ? 0xB : 0xD);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DCamAttach(model, 0);
    Hu3DMotionTimeSet(model, 0.0f);
    Hu3DMotionAttrChange(model, 1, 1);
    modesel_CameraModelGet(&modesel_CameraVecs[0], &modesel_CameraVecs[1], &modesel_CameraVecs[2]);
    return omAddPrcObj(modesel_CameraProc, 0x5000, 0x2000, 0);
}

// Show the message for the current game, then run the cursor until a choice is carried out
// (returns its result) or the player quits with B (returns 16).
u32 modesel_ChoiceRun(void) {
    s32 sel;
    s32 ret;
    s32 btn;
    s16 camModel;
    u32 mes;

    sel = 10;
    if (func_800465D0_main() == 1) {
        if (_CheckFlag(0x16) == 0 && _CheckFlag(0x17) == 0) {
            modesel_WinMesSet(0, 0x3124);
        } else {
            sel = 5;
            modesel_WinMesSet(0, 0x3106);
        }
    } else if (_CheckFlag(0x28) != 0) {
        sel = 5;
        modesel_WinMesSet(0, 0x3106);
    } else if (GwStory.stage != 12) {
        sel = 7;
        modesel_WinMesInsert(0, 0, modesel_StageBoardGet(GwStory.stage) + 0x3127);
        modesel_WinMesSet(0, 0x3135);
        if (GwSystem.playMode & 1) {
            sel = 8;
        }
    }
    modesel_CursorCreate();
    modesel_CursorPosSet(sel);
    omDelPrcObj(modesel_CameraModelProc);
    modesel_CameraModelProc = modesel_CameraHoldStart();
    Hu3DCamDetach(0);
    modesel_CameraMoveStart(sel, 7);
    while (TRUE) {
        btn = HuPadBtnDown[0];
        btn |= modesel_StickButtonsGet(0);
        if (btn & 0x8000) {
            ret = modesel_ChoiceExec(sel, btn);
            if (ret >= 0) {
                break;
            }
        } else if (btn & 0xF00) {
            ret = modesel_ChoiceNext(sel, btn);
            if (ret >= 0) {
                sel = ret;
            }
        } else if (btn & 0x4000) {
            modesel_SprDispOffExec(1);
            modesel_CameraMoveStart(10, 8);
            HuPrcSleep(8);
            modesel_WinKill(0);
            modesel_ModelMotionShift(10, 19, 8, 8, 2);
            modesel_WinCreate(0, 0x3115, 160, modesel_HelpWinY + 4, 0, 0, 3);
            modesel_WinMesWait(0);
            btn = modesel_WinChoiceGet(0, 1, 0);
            modesel_ModelMotionShift(10, 20, 8, 8, 2);
            if (btn == 0) {
                ret = 16;
                HuPrcVSleep();
                modesel_WinMesSet(0, 0x3116);
                modesel_WinMesWait(0);
                break;
            }
            if (func_800465D0_main() == 1) {
                HuWinComKeyWait(-0x8000, 0, 0, 0, 1);
                modesel_WinMesSet(0, 0x3101);
            } else if (GwStory.stage == 12) {
                modesel_WinMesSet(0, 0x3136);
            } else {
                modesel_WinMesInsert(0, 0, modesel_StageBoardGet(GwStory.stage) + 0x3127);
                modesel_WinMesSet(0, 0x3134);
            }
            modesel_WinMesWait(0);
            modesel_ChoiceMesShow(sel);
            modesel_CameraMoveStart(sel, 8);
            HuPrcSleep(8);
            modesel_SprDispOnExec(1);
        }
        modesel_CursorPosSet(sel);
        modesel_PulseStart(sel);
        HuPrcVSleep();
    }
    switch (ret) {
        case 0:
            modesel_SprDispOffExec(1);
        case 16:
            break;
        case 1:
            modesel_SprDispOffExec(1);
            modesel_WinDispOff(0);
            modesel_PanelSprDispOff();
            modesel_CameraMoveStart(-1, 20);
            modesel_StarSettleStart(9);
            if (GwStory.stage != 12 || func_800465D0_main() != 0) {
                modesel_MillenniumStarLeaveStart(10);
            }
            HuPrcSleep(20);
            camModel = modesel_ModelIdGet(12);
            Hu3DCamAttach(camModel, 0);
            Hu3DMotionTimeSet(camModel, 2.0f);
            Hu3DMotionSpeedSet(camModel, 0.7f);
            Hu3DMotionAttrChange(camModel, 3, 0);
            HuPrcSleep(20);
            HuAudFXPlay(0x2E1);
            modesel_ModelMotionAttrReset(3, 3);
            HuPrcSleep(30);
            break;
        case 4:
        case 6:
        case 7:
        case 9:
        case 10:
        case 13:
            modesel_SprDispOffExec(1);
            modesel_WinDispOff(0);
            modesel_PanelSprDispOff();
            modesel_PulseStop(sel);
            HuAudFXPlay(0x2E0);
            modesel_StarFlyStart(sel);
            modesel_CameraMoveStart(-1, 20);
            omDelObj(modesel_MillenniumStarObj);
            if (GwStory.stage != 12 || func_800465D0_main() != 0) {
                modesel_MillenniumStarObj = modesel_MillenniumStarLeaveStart(10);
            }
            HuPrcSleep(20);
            camModel = modesel_ModelIdGet(11);
            Hu3DCamAttach(camModel, 0);
            Hu3DMotionTimeSet(camModel, 0.0f);
            Hu3DMotionSpeedSet(camModel, 0.7f);
            Hu3DMotionAttrChange(camModel, 3, 0);
            HuPrcSleep(50);
            modesel_RumbleStart();
            break;
        case 5:
        case 8:
        case 11:
            modesel_PulseStop(5);
            modesel_CannonMotion->unk48 = modesel_CannonMotion->unk24 = 1.0f;
            modesel_CannonMotion->unk44 = modesel_CannonMotion->unk20 = 1.0f;
            modesel_CannonMotion->unk40 = modesel_CannonMotion->unk1C = 1.0f;
            HuPrcSleep(8);
            modesel_ModelMotionChange(5, 17, 0);
            modesel_ModelMotionTimeSet(18, 0);
            modesel_ModelAttrSet(18, 0);
            modesel_ModelDispOn(18);
            modesel_CameraMoveStop();
            HuPrcSleep(4);
            HuAudFXPlay(0x2FA);
            modesel_CameraShakeStart();
            modesel_ModelMotionWait(18);
            HuPrcSleep(24);
            modesel_CameraShakeStop();
            break;
        case 14:
            modesel_SprDispOffExec(1);
            modesel_WinDispOff(0);
            modesel_PanelSprDispOff();
            modesel_PulseStop(sel);
            omDelObj(modesel_MillenniumStarObj);
            modesel_MillenniumStarHopStart();
            modesel_CameraMoveStart(-1, 20);
            HuPrcSleep(20);
            camModel = modesel_ModelIdGet(11);
            Hu3DCamAttach(camModel, 0);
            Hu3DMotionTimeSet(camModel, 0.0f);
            Hu3DMotionSpeedSet(camModel, 0.7f);
            Hu3DMotionAttrChange(camModel, 3, 0);
            HuPrcSleep(50);
            modesel_RumbleStart();
            break;
        default:
            while (TRUE) {
                HuPrcVSleep();
            }
    }
    modesel_CursorKill();
    return ret;
}

// Create the sprites of the saved game panel
s32 modesel_RecordSprCreate(void) {
    s32 i;
    s32 x;
    s32 y;
    s32 v;
    s32 d;

    SLLoadBoard();
    x = 0x50;
    y = 0x68;
    modesel_SprLoadCreate(10, 0x1F0019);
    modesel_SprPosSet(10, x, y);
    modesel_SprDispOffExec(10);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            modesel_SprLoadCreate(i + 11, 0x1F0004);
        } else {
            modesel_SprCreate(i + 11, 11);
        }
        modesel_SprPriSet(i + 11, 5);
        modesel_SprPosSet(i + 11, x + (i - 2) * 16 + 8, y - 21);
        modesel_SprBankSet(i + 11, modesel_PlayerChrs[i], 0);
        modesel_SprDispOffExec(i + 11);
        if (i == 0) {
            modesel_SprLoadCreate(i + 15, 0x1F0008);
        } else {
            modesel_SprCreate(i + 15, 15);
        }
        modesel_SprPriSet(i + 15, 5);
        modesel_SprPosSet(i + 15, x + (i - 2) * 16 + 8, y - 9);
        modesel_SprDispOffExec(i + 15);
    }
    modesel_SprLoadCreate(0x13, 0x1F000C);
    modesel_SprPriSet(0x13, 5);
    modesel_SprPosSet(0x13, x, y - 36);
    modesel_SprBankSet(0x13, 0, 0);
    modesel_SprDispOffExec(0x13);
    modesel_SprLoadCreate(0x14, 0x1F000B);
    modesel_SprPriSet(0x14, 5);
    modesel_SprPosSet(0x14, x, y + 6);
    modesel_SprBankSet(0x14, (s8)GwSystem.current_board_index, 0);
    modesel_SprDispOffExec(0x14);
    modesel_SprLoadCreate(0x15, 0x1F0006);
    modesel_SprPriSet(0x15, 5);
    modesel_SprPosSet(0x15, x - 24, y + 30);
    modesel_SprDispOffExec(0x15);
    modesel_SprLoadCreate(0x16, 0x1F0007);
    modesel_SprPriSet(0x16, 5);
    modesel_SprPosSet(0x16, x + 8, y + 30);
    d = modesel_BoardTurns[0] % 10;
    modesel_SprBankSet(0x16, d, 0);
    modesel_SprDispOffExec(0x16);
    modesel_SprCreate(0x17, 0x16);
    modesel_SprPriSet(0x17, 5);
    modesel_SprPosSet(0x17, x, y + 30);
    d = modesel_BoardTurns[0] / 10;
    modesel_SprBankSet(0x17, d, 0);
    modesel_SprDispOffExec(0x17);
    modesel_SprLoadCreate(0x18, 0x1F0028);
    modesel_SprPosSet(0x18, x + 16, y + 30);
    modesel_SprPriSet(0x18, 5);
    modesel_SprDispOffExec(0x18);
    modesel_SprCreate(0x19, 0x16);
    modesel_SprPriSet(0x19, 5);
    modesel_SprPosSet(0x19, x + 32, y + 30);
    d = modesel_BoardTurns[1] % 10;
    modesel_SprBankSet(0x19, d, 0);
    modesel_SprDispOffExec(0x19);
    modesel_SprCreate(0x1A, 0x16);
    modesel_SprPriSet(0x1A, 5);
    modesel_SprPosSet(0x1A, x + 24, y + 30);
    d = modesel_BoardTurns[1] / 10;
    modesel_SprBankSet(0x1A, d, 0);
    modesel_SprDispOffExec(0x1A);
    SLLoadDuel();
    x = 0xF0;
    y = 0x68;
    modesel_SprCreate(0x1B, 10);
    modesel_SprPosSet(0x1B, x, y);
    modesel_SprDispOffExec(0x1B);
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            modesel_SprLoadCreate(i + 0x1C, 0x1F0004);
        } else {
            modesel_SprCreate(i + 0x1C, 0x1C);
        }
        v = modesel_DuelPlayerChrs[i];
        modesel_SprPriSet(i + 0x1C, 5);
        modesel_SprPosSet(i + 0x1C, x + i * 32 - 16, y - 21);
        modesel_SprBankSet(i + 0x1C, v, 0);
        modesel_SprDispOffExec(i + 0x1C);
        if (i == 0) {
            modesel_SprLoadCreate(i + 0x1E, 0x1F0008);
        } else {
            modesel_SprCreate(i + 0x1E, 0x1E);
        }
        modesel_SprPriSet(i + 0x1E, 5);
        modesel_SprPosSet(i + 0x1E, x + i * 32 - 16, y - 9);
        modesel_SprDispOffExec(i + 0x1E);
    }
    x = 0xF0;
    y = 0x68;
    modesel_SprCreate(0x20, 0x13);
    modesel_SprPriSet(0x20, 5);
    modesel_SprPosSet(0x20, x, y - 36);
    modesel_SprBankSet(0x20, 1, 0);
    modesel_SprDispOffExec(0x20);
    modesel_SprLoadCreate(0x21, 0x1F000A);
    modesel_SprPriSet(0x21, 5);
    modesel_SprPosSet(0x21, x, y + 6);
    modesel_SprBankSet(0x21, (s8)GwSystem.current_board_index, 0);
    modesel_SprDispOffExec(0x21);
    modesel_SprCreate(0x22, 0x15);
    modesel_SprPriSet(0x22, 5);
    modesel_SprPosSet(0x22, x - 24, y + 30);
    modesel_SprDispOffExec(0x22);
    modesel_SprCreate(0x23, 0x16);
    modesel_SprPriSet(0x23, 5);
    modesel_SprPosSet(0x23, x + 8, y + 30);
    d = modesel_DuelTurns[0] % 10;
    modesel_SprBankSet(0x23, d, 0);
    modesel_SprDispOffExec(0x23);
    modesel_SprCreate(0x24, 0x16);
    modesel_SprPriSet(0x24, 5);
    modesel_SprPosSet(0x24, x, y + 30);
    d = modesel_DuelTurns[0] / 10;
    modesel_SprBankSet(0x24, d, 0);
    modesel_SprDispOffExec(0x24);
    if (modesel_DuelTurns[1] != 20) {
        modesel_SprLoadCreate(0x25, 0x1F0027);
        modesel_SprPosSet(0x25, x, y + 30);
    } else {
        modesel_SprLoadCreate(0x25, 0x1F0028);
        modesel_SprPosSet(0x25, x + 16, y + 30);
    }
    v = y + 30;
    modesel_SprPriSet(0x25, 5);
    modesel_SprDispOffExec(0x25);
    modesel_SprCreate(0x26, 0x16);
    modesel_SprPriSet(0x26, 5);
    modesel_SprPosSet(0x26, x + 32, v);
    d = modesel_DuelTurns[1] % 10;
    modesel_SprBankSet(0x26, d, 0);
    modesel_SprDispOffExec(0x26);
    modesel_SprCreate(0x27, 0x16);
    modesel_SprPriSet(0x27, 5);
    modesel_SprPosSet(0x27, x + 24, v);
    d = modesel_DuelTurns[1] / 10;
    modesel_SprBankSet(0x27, d, 0);
    modesel_SprDispOffExec(0x27);
    return 0;
}

// Show the saved game panel
void modesel_RecordSprDispOn(void) {
    s32 i;

    modesel_SprDispOn(0xA);
    modesel_SprDispOn(0xB);
    modesel_SprDispOn(0xC);
    modesel_SprDispOn(0xD);
    modesel_SprDispOn(0xE);
    for (i = 0; i < 4; i++) {
        if (modesel_PlayerComF[i] != 0) {
            modesel_SprDispOn(i + 0xF);
        }
    }
    modesel_SprDispOn(0x13);
    modesel_SprDispOn(0x14);
    modesel_SprDispOn(0x15);
    modesel_SprDispOn(0x18);
    if (modesel_BoardTurns[0] / 10 != 0) {
        modesel_SprDispOn(0x17);
    }
    modesel_SprDispOn(0x16);
    modesel_SprDispOn(0x1A);
    modesel_SprDispOn(0x19);
    modesel_SprDispOn(0x1B);
    modesel_SprDispOn(0x1C);
    modesel_SprDispOn(0x1D);
    for (i = 0; i < 2; i++) {
        if (modesel_DuelPlayerComF[i] != 0) {
            modesel_SprDispOn(i + 0x1E);
        }
    }
    modesel_SprDispOn(0x20);
    modesel_SprDispOn(0x21);
    modesel_SprDispOn(0x22);
    modesel_SprDispOn(0x25);
    if (modesel_DuelTurns[1] == 20) {
        if (modesel_DuelTurns[0] / 10 != 0) {
            modesel_SprDispOn(0x24);
        }
        modesel_SprDispOn(0x23);
        modesel_SprDispOn(0x27);
        modesel_SprDispOn(0x26);
    }
}

// Hide the saved game panel
void modesel_RecordSprDispOff(void) {
    modesel_SprDispOff(10);
    modesel_SprDispOff(11);
    modesel_SprDispOff(12);
    modesel_SprDispOff(13);
    modesel_SprDispOff(14);
    modesel_SprDispOff(15);
    modesel_SprDispOff(16);
    modesel_SprDispOff(17);
    modesel_SprDispOff(18);
    modesel_SprDispOff(19);
    modesel_SprDispOff(20);
    modesel_SprDispOff(21);
    modesel_SprDispOff(22);
    modesel_SprDispOff(23);
    modesel_SprDispOff(24);
    modesel_SprDispOff(25);
    modesel_SprDispOff(26);
    modesel_SprDispOff(27);
    modesel_SprDispOff(28);
    modesel_SprDispOff(29);
    modesel_SprDispOff(30);
    modesel_SprDispOff(31);
    modesel_SprDispOff(32);
    modesel_SprDispOff(33);
    modesel_SprDispOff(34);
    modesel_SprDispOff(35);
    modesel_SprDispOff(36);
    modesel_SprDispOff(37);
    modesel_SprDispOff(38);
    modesel_SprDispOff(39);
}

// Delete the saved game panel sprites
void modesel_RecordSprKill(void) {
    modesel_SprFree(39);
    modesel_SprFree(38);
    modesel_SprFree(36);
    modesel_SprFree(35);
    modesel_SprFree(26);
    modesel_SprFree(25);
    modesel_SprFree(23);
    modesel_SprFree(22);
    modesel_SprFree(37);
    modesel_SprFree(24);
    modesel_SprFree(34);
    modesel_SprFree(21);
    modesel_SprFree(33);
    modesel_SprFree(20);
    modesel_SprFree(32);
    modesel_SprFree(19);
    modesel_SprFree(31);
    modesel_SprFree(30);
    modesel_SprFree(18);
    modesel_SprFree(17);
    modesel_SprFree(16);
    modesel_SprFree(15);
    modesel_SprFree(29);
    modesel_SprFree(28);
    modesel_SprFree(14);
    modesel_SprFree(13);
    modesel_SprFree(12);
    modesel_SprFree(11);
    modesel_SprFree(27);
    modesel_SprFree(10);
}

// Show both saved games and let the player pick the board game (left, returns 14) or the duel
// (right, returns 15). Returns -1 on B.
s32 modesel_ContinueChoice(void) {
    s32 x;
    s32 y;
    s32 sel;
    s32 btn;

    modesel_RecordSprCreate();
    sel = 0xE;
    modesel_RecordSprDispOn();
    modesel_CursorPosGet(0xE, &x, &y);
    while (TRUE) {
        modesel_SprPosSet(1, x, y);
        HuPrcVSleep();
        btn = HuPadBtnDown[0];
        btn |= modesel_StickButtonsGet(0);
        if (btn & 0x8000) {
            break;
        }
        if (btn & 0x4000) {
            sel = -1;
            break;
        }
        if (btn & 0xF00) {
            sel = (sel == 0xE) ? 0xF : 0xE;
            modesel_CursorMove(1, sel);
        }
        modesel_CursorPosGet(sel, &x, &y);
    }
    modesel_RecordSprDispOff();
    modesel_RecordSprKill();
    return sel;
}

void MgStoryNextAskProc(void);
extern s16 MgStoryPadNo;
void RepeatVibrator(s16 contId, s16 onTime, s16 offTime, s16 duration);

// Carry out the chosen menu entry
s32 modesel_ChoiceExec(s32 sel, s32 btn) {
    s16 chr;
    s32 ret;
    s32 answer;
    s32 i;
    s32 j;
    s32 stage;
    s32 board;
    s32 map;
    s32 topWins;
    s32 topChr;
    s32 boardMes;
    s32 picked;

    ret = -1;
    switch (sel) {
        case 2:
            modesel_WinDispOff(0);
            modesel_SprDispOff(1);
            modesel_PanelSprDispOff();
            MgStoryPadNo = 0;
            chr = modesel_RecordChrLo;
            HuPrcVSleep();
            if (MgStoryRankTotalGet(chr) < 0) {
                while (TRUE) {
                    HuPrcVSleep();
                }
            }
            omAddPrcObj(MgStoryNextAskProc, 0x4000, 0x800, 0)->user_data = &chr;
            while (TRUE) {
                if (chr == -3) {
                    break;
                }
                if (chr == -2) {
                    break;
                }
                if (chr == -1) {
                    ret = 0;
                    break;
                }
                HuPrcVSleep();
            }
            modesel_WinDispOn(0);
            modesel_SprDispOn(1);
            modesel_PanelSprDispOn();
            return ret;
        case 3:
            HuAudFXPlay(3);
            ret = 1;
            break;
        case 5:
            HuAudFXPlay(3);
            modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
            if (func_800465D0_main() == 1) {
                if (_CheckFlag(0x16) != 0 && _CheckFlag(0x17) != 0) {
                    modesel_WinMesSet(0, 0x3112);
                    picked = modesel_ContinueChoice();
                    if (picked != -1) {
                        ret = 5;
                        if (picked == 0xE) {
                            ret = 8;
                        }
                        modesel_WinDispOff(0);
                        modesel_SprDispOff(1);
                    } else {
                        modesel_WinMesSet(0, 0x3102);
                    }
                } else if (_CheckFlag(0x16) != 0 && _CheckFlag(0x17) == 0) {
                    ret = 8;
                    modesel_WinDispOff(0);
                    modesel_SprDispOff(1);
                } else if (_CheckFlag(0x16) == 0 && _CheckFlag(0x17) != 0) {
                    ret = 5;
                    modesel_WinDispOff(0);
                    modesel_SprDispOff(1);
                }
            } else {
                modesel_WinDispOff(0);
                modesel_SprDispOff(1);
                ret = 11;
            }
            if (ret != -1) {
                RepeatVibrator(0, 30, 0, 30);
            }
            modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
            break;
        case 7:
            HuAudFXPlay(3);
            modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
            modesel_SprDispOffExec(1);
            if ((func_800465D0_main() == 0 && GwStory.stage == 12) || (func_800465D0_main() == 0 && !(GwSystem.playMode & 2))) {
                modesel_WinMesSet(0, 0x3118);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, 0x3104);
            } else {
                modesel_WinMesSet(0, 0x310A);
                modesel_WinMesWait(0);
                switch (modesel_WinChoiceGet(0, 1, 0)) {
                    case 0:
                        ret = 6;
                        break;
                    case 1:
                        if (func_800465D0_main() == 1) {
                            if (_CheckFlag(0x17) != 0) {
                                modesel_WinMesSet(0, 0x310B);
                                modesel_WinMesWait(0);
                                HuPrcVSleep();
                                modesel_WinMesSet(0, 0x310D);
                                modesel_WinMesWait(0);
                                if (modesel_WinChoiceGet(0, 1, 1) == 0) {
                                    modesel_WinMesSet(0, 0x310E);
                                    modesel_WinMesWait(0);
                                    ret = 4;
                                } else {
                                    modesel_WinMesSet(0, 0x3110);
                                    modesel_WinMesWait(0);
                                    modesel_WinMesSet(0, 0x3104);
                                }
                            } else {
                                ret = 4;
                            }
                        } else if (GwSystem.playMode & 2) {
                            if (_CheckFlag(0x28) == 0 || (modesel_WinMesSet(0, 0x310B), HuPrcSleep(8), modesel_PadWait(0xC000), modesel_WinMesSet(0, 0x310C), modesel_WinMesWait(0), modesel_WinChoiceGet(0, 1, 1) == 0 && (modesel_WinMesSet(0, 0x310F), modesel_WinMesWait(0), modesel_WinChoiceGet(0, 1, 1) == 0))) {
                                ret = 10;
                            } else {
                                modesel_WinMesSet(0, 0x3110);
                                modesel_WinMesWait(0);
                                modesel_ChoiceMesShow(sel);
                            }
                        } else {
                            modesel_WinMesSet(0, 0x3118);
                            modesel_WinMesWait(0);
                            modesel_WinMesSet(0, 0x3104);
                        }
                        break;
                    default:
                        modesel_ChoiceMesShow(sel);
                        break;
                }
            }
            if (ret == -1) {
                modesel_SprDispOn(1);
            } else {
                modesel_WinMesSet(0, 0x3117);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, (s32)modesel_EmptyMes);
            }
            modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
            break;
        case 8:
            HuAudFXPlay(3);
            modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
            modesel_SprDispOffExec(1);
            if ((func_800465D0_main() == 0 && GwStory.stage == 12) || (func_800465D0_main() == 0 && (GwSystem.playMode & 2))) {
                modesel_WinMesSet(0, 0x3118);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, 0x3103);
            } else {
                modesel_WinMesSet(0, 0x3109);
                modesel_WinMesWait(0);
                switch (modesel_WinChoiceGet(0, 1, 0)) {
                    case 0:
                        ret = 9;
                        break;
                    case 1:
                        if (func_800465D0_main() == 1) {
                            if (_CheckFlag(0x16) != 0) {
                                modesel_WinMesSet(0, 0x310B);
                                modesel_WinMesWait(0);
                                HuPrcVSleep();
                                modesel_WinMesSet(0, 0x310D);
                                modesel_WinMesWait(0);
                                if (modesel_WinChoiceGet(0, 1, 1) == 0) {
                                    modesel_WinMesSet(0, 0x310E);
                                    modesel_WinMesWait(0);
                                    ret = 7;
                                } else {
                                    modesel_WinMesSet(0, 0x3110);
                                    modesel_WinMesWait(0);
                                    modesel_WinMesSet(0, 0x3103);
                                }
                            } else {
                                ret = 7;
                            }
                        } else if (GwSystem.playMode & 2) {
                            modesel_WinMesSet(0, 0x3118);
                            modesel_WinMesWait(0);
                            modesel_WinMesSet(0, 0x3103);
                        } else {
                            if (_CheckFlag(0x28) == 0 || (modesel_WinMesSet(0, 0x310B), modesel_WinMesWait(0), HuPrcVSleep(), modesel_WinMesSet(0, 0x310C), modesel_WinMesWait(0), modesel_WinChoiceGet(0, 1, 1) == 0 && (modesel_WinMesSet(0, 0x310F), modesel_WinMesWait(0), modesel_WinChoiceGet(0, 1, 1) == 0))) {
                                ret = 10;
                            } else {
                                modesel_WinMesSet(0, 0x3110);
                                modesel_WinMesWait(0);
                                modesel_ChoiceMesShow(sel);
                            }
                        }
                        break;
                    default:
                        modesel_ChoiceMesShow(sel);
                        break;
                }
            }
            if (ret != -1) {
                modesel_WinMesSet(0, 0x3117);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, (s32)modesel_EmptyMes);
            } else {
                modesel_SprDispOn(1);
            }
            modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
            break;
        case 9:
            HuAudFXPlay(3);
            modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
            modesel_SprDispOffExec(1);
            for (i = 0; i < 0x48; i++) {
                if (GWMgUnlockCheck(i) != 0) {
                    break;
                }
            }
            if (func_800465D0_main() == 0) {
                modesel_WinMesSet(0, 0x3118);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, 0x313E);
            } else if (i == 0x48) {
                modesel_WinMesSet(0, 0x3111);
                modesel_WinMesWait(0);
                modesel_WinMesSet(0, 0x3105);
            } else {
                modesel_WinMesSet(0, 0x3133);
                modesel_WinMesWait(0);
                if (modesel_WinChoiceGet(0, 1, 0) == 0) {
                    ret = 13;
                    modesel_WinMesSet(0, 0x3117);
                    modesel_WinMesWait(0);
                    modesel_WinMesSet(0, (s32)modesel_EmptyMes);
                    modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
                    break;
                }
                if (func_800465D0_main() == 0) {
                    modesel_WinMesSet(0, 0x313E);
                } else {
                    modesel_WinMesSet(0, 0x3105);
                }
            }
            modesel_SprDispOnExec(1);
            modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
            break;
        case 10:
            HuAudFXPlay(3);
            modesel_ModelMotionShift(10, 0x13, 8, 8, 2);
            if (func_800465D0_main() == 0 && GwStory.stage == 12) {
                modesel_SprDispOff(1);
                modesel_WinMesSet(0, 0x313C);
                modesel_WinMesWait(0);
                if (modesel_WinChoiceGet(0, 1, 1) == 0) {
                    modesel_WinMesSet(0, 0x313D);
                    modesel_WinMesWait(0);
                    modesel_WinMesSet(0, (s32)modesel_EmptyMes);
                    ret = 14;
                } else {
                    modesel_WinMesSet(0, 0x3119);
                    modesel_SprDispOn(1);
                }
            } else {
                modesel_SprDispOff(1);
                if (func_800465D0_main() == 0) {
                    modesel_WinMesSet(0, 0x3137);
                    modesel_WinMesWait(0);
                    answer = modesel_WinChoiceGet(0, 1, 0);
                    if (answer == 0) {
                        modesel_WinMesSet(0, 0x3138);
                        modesel_WinMesWait(0);
                        modesel_WinKill(0);
                        modesel_WinCreate(0, (s32)modesel_EmptyMes, 0xA0, modesel_HelpWinY + 4, 0, 0, 3);
                    }
                    if (answer == 1) {
                        modesel_WinMesSet(0, 0x3139);
                        modesel_WinMesWait(0);
                        answer = modesel_WinChoiceGet(0, 1, 0);
                        if (answer == 0) {
                            modesel_GuideRun();
                        }
                        if (answer == 1) {
                            modesel_WinMesSet(0, 0x313A);
                            modesel_WinMesWait(0);
                        }
                    }
                    modesel_WinMesSet(0, 0x3122);
                } else {
                    topChr = -1;
                    stage = rand8() * (10.0f / 255.0f);
                    board = modesel_StageBoardGet(stage);
                    map = modesel_StageMapGet(stage);
                    topWins = 0;
                    if (modesel_StageKindGet(stage) == 2) {
                        for (j = 0; j < 8; j++) {
                            if (topWins < GwCommon.unk55[map].count[j]) {
                                topWins = GwCommon.unk55[map].count[j];
                                topChr = j;
                            }
                        }
                        for (j = 0; j < 8; j++) {
                            if (GwCommon.unk55[map].count[j] == topWins) {
                                if (topChr != j) {
                                    topChr = -1;
                                    break;
                                }
                            }
                        }
                    } else {
                        for (j = 0; j < 8; j++) {
                            if (topWins < GwCommon.unk1F[map].count[j]) {
                                topWins = GwCommon.unk1F[map].count[j];
                                topChr = j;
                            }
                        }
                        for (j = 0; j < 8; j++) {
                            if (GwCommon.unk1F[map].count[j] == topWins) {
                                if (topChr != j) {
                                    topChr = -1;
                                    break;
                                }
                            }
                        }
                    }
                    boardMes = board + 0x3127;
                    modesel_WinMesInsert(0, 0, boardMes);
                    modesel_WinMesSet(0, 0x3125);
                    modesel_WinMesWait(0);
                    if (topChr != -1) {
                        modesel_WinMesInsert(0, 0, boardMes);
                        modesel_WinMesInsert(0, 1, topChr + 0x1C00);
                        modesel_WinMesSet(0, 0x3126);
                        modesel_WinMesWait(0);
                    }
                    modesel_WinMesSet(0, 0x3124);
                    HuPrcSleep(3);
                }
                modesel_SprDispOn(1);
            }
            modesel_ModelMotionShift(10, 0x14, 8, 8, 2);
            break;
        case 0:
        default:
            break;
    }
    return ret;
}

// Get the choice the cursor moves to for a button press
s32 modesel_ChoiceNext(s32 cur, s32 btn) {
    s32 next;
    s32 canContinue;
    s32 i;
    s32 mode;

    next = cur;
    mode = func_800465D0_main();
    canContinue = 0;
    if (mode == 1) {
        if (_CheckFlag(0x16) || _CheckFlag(0x17)) {
            canContinue = 1;
        }
    } else {
        canContinue = _CheckFlag(0x28);
    }
    switch (cur) {
        case 0:
        case 1:
        case 2:
            if (btn & 0x200) {
                do {
                    modesel_RecordChr = (modesel_RecordChr - 1 < 0) ? 5 : modesel_RecordChr - 1;
                } while (MgStoryRankTotalGet(modesel_RecordChrLo) < 0);
            } else if (btn & 0x100) {
                do {
                    modesel_RecordChr = (modesel_RecordChr + 1 < 6) ? modesel_RecordChr + 1 : 0;
                } while (MgStoryRankTotalGet(modesel_RecordChrLo) < 0);
            } else if (btn & 0x400) {
                next = 3;
            }
            break;
        case 3:
            if (btn & 0x800) {
                for (i = 0; i < 6; i++) {
                    if (MgStoryRankTotalGet(i) >= 0) {
                        next = 2;
                    }
                }
            } else if (btn & 0x200) {
                next = 8;
                if (func_800465D0_main() == 0) {
                    next = (GwStory.stage == 12) ? 10 : 8;
                }
            } else if (btn & 0x100) {
                next = canContinue ? 5 : 7;
            } else if (btn & 0x400) {
                next = 9;
            }
            break;
        case 4:
        case 5:
            if (btn & 0x800) {
                next = 3;
            } else if (btn & 0x200) {
                next = 9;
            } else if (btn & 0x400) {
                next = 7;
            }
            break;
        case 6:
        case 7:
            if (btn & 0x800) {
                if (canContinue) {
                    next = 5;
                } else {
                    next = 9;
                }
            } else if (btn & 0x200) {
                next = 10;
                if (func_800465D0_main() == 0) {
                    next = (GwStory.stage != 12) ? 10 : 8;
                }
            }
            break;
        case 8:
            if (btn & 0x800) {
                next = 9;
                if (func_800465D0_main() == 0 && GwStory.stage == 12) {
                    next = 10;
                }
            } else if (btn & 0x100) {
                next = 10;
                if (func_800465D0_main() == 0 && GwStory.stage == 12) {
                    next = 7;
                }
            }
            break;
        case 9:
            if (btn & 0x800) {
                next = 3;
            } else if (btn & 0x200) {
                next = 8;
                if (func_800465D0_main() == 0) {
                    next = (GwStory.stage == 12) ? 10 : 8;
                }
            } else if (btn & 0x400) {
                next = 10;
                if (func_800465D0_main() == 0) {
                    next = (GwStory.stage != 12) ? 10 : 8;
                }
            } else if (btn & 0x100) {
                next = canContinue ? 5 : 7;
            }
            break;
        case 10:
            if (func_800465D0_main() == 0 && GwStory.stage == 12) {
                if (btn & 0x800) {
                    next = 9;
                } else if (btn & 0x200) {
                } else if (btn & 0x400) {
                    next = 8;
                } else if (btn & 0x100) {
                    next = 9;
                }
            } else {
                if (btn & 0x800) {
                    next = 9;
                } else if (btn & 0x200) {
                    next = 8;
                } else if (btn & 0x400) {
                } else if (btn & 0x100) {
                    next = 7;
                }
            }
            break;
    }
    modesel_ChoiceCameraStart(next);
    modesel_ChoiceMesShow(next);
    return next;
}

// Show the description of the current choice
void modesel_ChoiceMesShow(s32 mode) {
    s32 n;
    s32 rank;

    switch (mode) {
        case 0:
        case 1:
        case 2:
            n = MgStoryRankTotalGet(modesel_RecordChrLo);
            if (n >= 0) {
                rank = 4;
                if (n < 5) {
                    rank = n;
                }
            } else {
                rank = 0;
            }
            n = rank;
            modesel_WinMesSet(0, 0x3114);
            modesel_WinMesInsert(0, 0, modesel_RankMesTbl[n]);
            modesel_WinMesInsert(0, 1, modesel_RecordChr + 0x1C00);
            break;
        case 3:
            modesel_WinMesSet(0, 0x3107);
            break;
        case 4:
        case 5:
            modesel_WinMesSet(0, 0x3106);
            break;
        case 7:
            if (func_800465D0_main() == 1) {
                modesel_WinMesSet(0, 0x3104);
            } else if ((GwSystem.playMode & 2) && GwStory.stage != 0xC) {
                modesel_WinMesInsert(0, 0, modesel_StageBoardGet(GwStory.stage) + 0x3127);
                modesel_WinMesSet(0, 0x3135);
            } else {
                modesel_WinMesSet(0, 0x3104);
            }
            break;
        case 8:
            if (func_800465D0_main() == 1) {
                modesel_WinMesSet(0, 0x3103);
            } else if ((GwSystem.playMode & 1) && GwStory.stage != 0xC) {
                modesel_WinMesInsert(0, 0, modesel_StageBoardGet(GwStory.stage) + 0x3127);
                modesel_WinMesSet(0, 0x3135);
            } else {
                modesel_WinMesSet(0, 0x3103);
            }
            break;
        case 9:
            if (func_800465D0_main() == 0) {
                modesel_WinMesSet(0, 0x313E);
            } else {
                modesel_WinMesSet(0, 0x3105);
            }
            break;
        case 10:
            if (func_800465D0_main() == 0 && GwStory.stage == 0xC) {
                modesel_WinMesSet(0, 0x3119);
            } else if (func_800465D0_main() == 0) {
                modesel_WinMesSet(0, 0x3122);
            } else {
                modesel_WinMesSet(0, 0x3124);
            }
            break;
    }
}

// Point the camera and cursor at the current choice
void modesel_ChoiceCameraStart(s32 sel) {
    switch (sel) {
        case 0:
        case 1:
        case 2:
            MgStoryRankTotalGet(modesel_RecordChrLo);
            modesel_CursorMove(1, 2);
            break;
        case 3:
            modesel_CameraMoveStart(3, 8);
            modesel_CursorMove(1, 3);
            break;
        case 4:
        case 5:
            modesel_CameraMoveStart(5, 8);
            modesel_CursorMove(1, 5);
            break;
        case 7:
            modesel_CameraMoveStart(7, 8);
            modesel_CursorMove(1, 7);
            break;
        case 8:
            modesel_CameraMoveStart(8, 8);
            modesel_CursorMove(1, 8);
            break;
        case 9:
            modesel_CameraMoveStart(9, 8);
            modesel_CursorMove(1, 9);
            break;
        case 10:
            func_800465D0_main();
            modesel_CameraMoveStart(10, 8);
            modesel_CursorMove(1, 10);
            break;
    }
}

// Create the cursor sprite
void modesel_CursorCreate(void) {
    modesel_SprLoadCreate(1, 0x88);
    modesel_SprPriSet(1, 5);
    modesel_SprPosSet(1, 0xA0, 0x71);
    modesel_SprDispOnExec(1);
}

// Delete the cursor sprite
void modesel_CursorKill(void) {
    modesel_SprFree(1);
}

// Put the cursor on a choice
void modesel_CursorPosSet(s32 choice) {
    s32 x;
    s32 y;

    modesel_CursorPosGet(choice, &x, &y);
    modesel_SprPosSet(1, x, y);
}

// Get the screen position of the cursor for a choice
void modesel_CursorPosGet(s32 sel, s32 *outX, s32 *outY) {
    Vec pos;
    Vec2f screen;
    s32 idx;

    idx = 0;
    switch (sel) {
        case 0:
        case 1:
        case 2:
            idx = modesel_RecordChr + 8;
            break;
        case 3:
            idx = 3;
            break;
        case 4:
        case 5:
        case 6:
            idx = 4;
            break;
        case 7:
            idx = 0;
            break;
        case 8:
            idx = 1;
            break;
        case 9:
            idx = 2;
            break;
        case 10:
            if (func_800465D0_main() == 0) {
                idx = (GwStory.stage == 0xC) ? 7 : 6;
            } else {
                idx = 6;
            }
            break;
        case 14:
            *outX = 0x70;
            *outY = 0x3C;
            return;
        case 15:
            *outX = 0x110;
            *outY = 0x3C;
            return;
    }
    pos.x = modesel_ModelPosTbl[idx].x;
    pos.y = modesel_ModelPosTbl[idx].y;
    pos.z = modesel_ModelPosTbl[idx].z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    *outX = screen.x;
    *outY = screen.y;
}

// Get the scene position of a choice
void modesel_ChoiceModelPosGet(s32 sel, f32 *x, f32 *y, f32 *z) {
    s32 idx;
    s32 ret;

    idx = 0;
    switch (sel) {
        case 0:
        case 1:
        case 2:
            idx = 5;
            break;
        case 3:
            idx = 3;
            break;
        case 4:
        case 5:
        case 6:
            idx = 4;
            break;
        case 7:
            idx = 0;
            break;
        case 8:
            idx = 1;
            break;
        case 9:
            idx = 2;
            break;
        case 10:
            ret = func_800465D0_main();
            idx = 2;
            if (ret == 0) {
                idx = (GwStory.stage == 0xC) ? 7 : 2;
            }
            break;
        default:
            break;
        case 15:
            break;
    }
    *x = modesel_ModelPosTbl[idx].x;
    *y = modesel_ModelPosTbl[idx].y;
    *z = modesel_ModelPosTbl[idx].z;
}

// Move a sprite up or down
void modesel_SprMoveY(s32 index, s32 offsetY) {
    s32 x;
    s32 y;

    modesel_SprPosGet(index, &x, &y);
    y += offsetY;
    modesel_SprPosSet(index, x, y);
}

// Slide the cursor to a choice over eight frames
void modesel_CursorMove(s32 spr, s32 sel) {
    s32 tx;
    s32 ty;
    s32 sx;
    s32 sy;
    s32 i;
    f32 t;

    modesel_CursorPosGet(sel, &tx, &ty);
    modesel_SprPosGet(spr, &sx, &sy);
    i = 0;
    do {
        t = i * (1.0f / 7.0f);
        modesel_CursorPosGet(sel, &tx, &ty);
        modesel_SprPosSet(spr, sx + t * (tx - sx), sy + t * (ty - sy));
        i++;
        HuPrcVSleep();
    } while (i < 8);
    modesel_SprPosSet(spr, tx, ty);
}

// Stretch a model once, in the way used for that choice
void modesel_ModelPulse(s32 idx, f32 t) {
    f32 ang;
    f32 s;
    f32 sc;
    s32 n;

    n = idx;

    if (t > 1.0f) {
        t = 1.0f;
    }
    if (t < 0.0f) {
        return;
    }
    ang = t * 360.0f;
    s = sindf(ang);
    cosdf(ang);
    sc = s * 0.1f + 1.0f;
    sc = s * 0.1f + 1.0f;
    switch (n) {
        case 2:
            modesel_ModelScaleSet(idx, 1.0f, 1.0f, 1.0f);
            break;
        case 3:
            modesel_ModelScaleSet(idx, sc, sc, 1.0f);
            break;
        case 5:
            sc = s * 0.3f + 1.0f;
            modesel_CannonMotion->unk24 = sc;
            modesel_CannonMotion->unk48 = sc;
            modesel_CannonMotion->unk20 = sc;
            modesel_CannonMotion->unk44 = sc;
            modesel_CannonMotion->unk1C = sc;
            modesel_CannonMotion->unk40 = sc;
            break;
        case 7:
        case 8:
        case 9:
            modesel_StarSpin(idx, 180.0f / 23.0f);
            modesel_StarMtxUpdate(idx);
            break;
    }
}

// Clear the pulse state of all models
void modesel_PulseStateClear(void) {
    s32 i;

    for (i = 0; i < 21; i++) {
        modesel_PulseState[i].unk08 = 0;
        modesel_PulseState[i].cnt = 0;
        modesel_PulseState[i].dur = 0;
    }
}

// Stop the pulse of one model
void modesel_PulseStop(s32 index) {
    if (modesel_PulseObj[index].obj != NULL) {
        omDelObj(modesel_PulseObj[index].obj);
    }
    modesel_PulseObj[index].obj = NULL;
}

// Stop every pulse
void modesel_PulseStopAll(void) {
    s32 i;

    for (i = 0; i < 21; i++) {
        modesel_PulseStop(i);
    }
}

// Advance one model's pulse
void modesel_PulseUpdate(omObjData *obj) {
    s32 idx;
    s32 i;
    f32 t;

    idx = obj->work[0];
    i = idx;
    t = (f32)modesel_PulseState[idx].cnt / modesel_PulseState[idx].dur;
    if (modesel_PulseState[idx].cnt <= modesel_PulseState[idx].dur - 1) {
        modesel_ModelPulse(idx, t);
        modesel_PulseState[idx].cnt++;
    } else {
        modesel_ModelPulse(idx, t);
        modesel_PulseStop(i);
        modesel_PulseState[idx].cnt = 0;
    }
}

// Start a pulse on a model
void modesel_PulseStart(s32 idx) {
    omObjData *obj;

    if (modesel_PulseObj[idx].obj == NULL) {
        obj = omAddObj(6, 0, 0, -1, modesel_PulseUpdate);
        obj->work[0] = idx;
        modesel_PulseObj[idx].obj = obj;
        if (idx < 10) {
            if (idx >= 7) {
                ((s32 *)&modesel_PulseObj[idx])[-1] = 45;
                return;
            }
        }
        ((s32 *)&modesel_PulseObj[idx])[-1] = 20;
    }
}

// Stop following the camera animation
void modesel_CameraModelStop(Process *process) {
    omDelPrcObj(process);
    Hu3DCamDetach(0);
}

// Read the players and settings of the saved game
void modesel_RecordRead(void) {
    s32 i;
    s8 n;

    modesel_PanelState[0] = modesel_PanelState[1] = modesel_PanelState[2] = modesel_PanelState[3] = modesel_PanelState[4] = modesel_PanelState[5] = 0;
    if (func_800465D0_main() == 1) {
        SLLoadBoard();
        for (i = 0; i < 4; i++) {
            modesel_PlayerChrs[i] = GwPlayer[i].chr;
            modesel_PlayerComF[i] = GwPlayer[i].stat & 1;
        }
        modesel_GameLength = ((n = GwSystem.current_game_length) < 3) ? n : 3;
        modesel_BoardTurns[0] = ((n = GwSystem.current_turn) < 99) ? n : 99;
        modesel_BoardTurns[1] = ((n = GwSystem.total_turns) < 99) ? n : 99;
        SLLoadDuel();
        for (i = 0; i < 2; i++) {
            modesel_DuelPlayerChrs[i] = GwPlayer[i].chr;
            modesel_DuelPlayerComF[i] = GwPlayer[i].stat & 1;
        }
        modesel_DuelGameLength = ((n = GwSystem.current_game_length) < 3) ? n : 3;
        modesel_DuelTurns[0] = ((n = GwSystem.current_turn) < 99) ? n : 99;
        modesel_DuelTotalTurns = ((n = GwSystem.total_turns) < 99) ? n : 99;
    }
}

// Create the sprites of the top panel
void modesel_PanelSprCreate(void) {
    s32 x;
    u16 y;
    s32 s;

    s = func_800465D0_main();
    x = 0x40;
    if (s == 1) {
        modesel_SprLoadCreate(6, 0xD0011);
        modesel_SprPosSet(6, x, 0x1C);
        modesel_SprDispOffExec(6);
        HuSprColorSet(modesel_SprIdGet(6), 0, 0xFF, 0xFF, 0);
        modesel_SprLoadCreate(7, 0xD0013);
        modesel_SprPosSet(7, x, 0x1C);
        modesel_SprDispOffExec(7);
        modesel_SprLoadCreate(8, 0xD0014);
        modesel_SprPosSet(8, x, 0x1C);
        modesel_SprDispOffExec(8);
        modesel_SprLoadCreate(9, 0x1F0004);
        modesel_SprPosSet(9, x - 0x1A, 0x24);
    } else {
        modesel_SprLoadCreate(6, 0xD0010);
        modesel_SprPosSet(6, 0x40, 0x26);
        modesel_SprDispOffExec(6);
        HuSprColorSet(modesel_SprIdGet(6), 0, 0xFF, 0xFF, 0);
        modesel_SprLoadCreate(7, 0xD0012);
        modesel_SprPosSet(7, 0x40, 0x1C);
        modesel_SprDispOffExec(7);
        y = 0x2E;
        switch (GwStory.difficulty) {
            case 0:
                modesel_SprLoadCreate(8, 0xD0014);
                break;
            case 1:
                modesel_SprLoadCreate(8, 0xD0015);
                break;
            case 2:
                modesel_SprLoadCreate(8, 0xD0016);
                break;
            case 3:
                modesel_SprLoadCreate(8, 0xD0017);
                break;
            default:
                modesel_SprLoadCreate(8, 0xD0015);
                break;
        }
        modesel_SprPosSet(8, x + 10, y);
        modesel_SprDispOffExec(8);
        modesel_SprLoadCreate(9, 0x1F0004);
        modesel_SprPosSet(9, x - 0x1A, y);
        modesel_SprBankSet(9, GwStory.chr, 0);
    }
    modesel_SprDispOffExec(9);
}

// Delete the top panel sprites
void modesel_PanelSprKill(void) {
    modesel_SprFree(6);
    modesel_SprFree(7);
    modesel_SprFree(8);
    modesel_SprFree(9);
}

// Show the top panel
void modesel_PanelSprDispOn(void) {
    modesel_SprDispOn(6);
    modesel_SprDispOn(7);
    if (func_800465D0_main() != 1) {
        modesel_SprDispOn(8);
        modesel_SprDispOn(9);
    }
}

// Hide the top panel
void modesel_PanelSprDispOff(void) {
    modesel_SprDispOff(6);
    modesel_SprDispOff(7);
    modesel_SprDispOff(8);
    modesel_SprDispOff(9);
}

// Get the angle of a flat direction
f32 modesel_AngleOfVec(f32 x, f32 z) {
    return -(atan2df(z, x) - 90.0f);
}

// Rumble the first controller in short bursts
void modesel_RumbleUpdate(omObjData *obj) {
    s32 *counter;
    s32 next;

    if (modesel_RumbleTimer == 0) {
        RepeatVibrator(0, 5, 0, 5);
    }
    counter = &modesel_RumbleTimer;
    if (*counter < 11) {
        next = *counter + 1;
    } else {
        next = 0;
    }
    *counter = next;
}

// Start the rumbling
void modesel_RumbleStart(void) {
    modesel_RumbleTimer = 0;
    omAddObj(6, 0, 0, -1, modesel_RumbleUpdate);
}

// Show a two-page explanation over a darkened screen. Left and right turn the page and B closes
// it.
void modesel_GuideRun(void) {
    u16 spr;
    s32 i;

    modesel_SprLoadCreate(3, 0x140064);
    modesel_SprPosSet(3, 0xA0, 0x78);
    modesel_SprScaleSet(3, 10.0f, 8.0f);
    modesel_SprTPLvlSet(3, 0);
    modesel_SprDispOffExec(3);
    spr = modesel_SprIdGet(3);
    espColorSet(spr, 0, 0, 0);
    espPriSet(spr, 0x4BA);
    modesel_SprLoadCreate(2, 0xD0018);
    modesel_SprPosSet(2, 0xA0, 0x78);
    modesel_SprScaleSet(2, 1.0f, 1.0f);
    modesel_SprDispOffExec(2);
    spr = modesel_SprIdGet(2);
    espColorSet(spr, 0, 0, 0);
    espPriSet(spr, 0xB);
    modesel_SprLoadCreate(4, 0x150003);
    modesel_SprPosSet(4, 0x1C, 0x78);
    modesel_SprDispOffExec(4);
    modesel_SprLoadCreate(5, 0x150003);
    modesel_SprPosSet(5, 0x124, 0x78);
    modesel_SprDispOffExec(5);
    espAttrSet(modesel_SprIdGet(5), 1);
    modesel_SprDispOff(1);
    modesel_WinDispOff(0);
    i = 0;
    modesel_PanelSprDispOff();
    modesel_SprDispOnExec(3);
    modesel_SprDispOnExec(2);
    modesel_SprDispOffExec(4);
    modesel_SprDispOnExec(5);
    do {
        modesel_SprTPLvlSet(2, (u16)(i * 36.57143f));
        if (i * 36.57143f < 128.0f) {
            modesel_SprTPLvlSet(3, i * 36.57143f);
        } else {
            modesel_SprTPLvlSet(3, 128);
        }
        i++;
        HuPrcVSleep();
    } while (i < 8);
    modesel_SprTPLvlSet(2, 0x100);
    modesel_SprTPLvlSet(3, 0x80);
    modesel_WinCreate(1, 0x5F01, 0, 0x10, 0x130, 0xD0, 0);
    HuWinMesPalFirstSet(modesel_ExtraWinIds[0], 0x40, 0x40, 0x40);
    HuWinMesPalSet(modesel_ExtraWinIds[0], 4, 0, 0xFF, 0);
    HuWinMesPalSet(modesel_ExtraWinIds[0], 6, 0xFF, 0xFF, 0x80);
    while (TRUE) {
        if (HuPadBtnDown[0] & 0x4000) {
            break;
        }
        if (ContBtnDown[0] & 0x200) {
            modesel_SprDispOffExec(4);
            modesel_SprDispOnExec(5);
            modesel_WinMesSet(1, 0x5F01);
        } else if (ContBtn[0] & 0x100) {
            modesel_SprDispOnExec(4);
            modesel_SprDispOffExec(5);
            modesel_WinMesSet(1, 0x5F02);
        }
        HuPrcVSleep();
    }
    modesel_WinKill(1);
    for (i = 0; i < 7; i++) {
        modesel_SprTPLvlSet(2, (u16)((7 - i) * 36.428574f));
        HuPrcVSleep();
    }
    modesel_SprDispOffExec(2);
    modesel_SprDispOffExec(3);
    modesel_SprDispOffExec(4);
    modesel_SprDispOffExec(5);
    modesel_SprFree(3);
    modesel_SprFree(2);
    modesel_SprFree(4);
    modesel_SprFree(5);
    modesel_SprDispOn(1);
    modesel_WinDispOn(0);
    modesel_PanelSprDispOn();
}

// Does nothing
void modesel_Stub(void) {
}

// Always returns 1
s32 modesel_TrueGet(void) {
    return 1;
}

// Get the board or duel map number of a story stage (6 and up are duel maps).
s32 modesel_StageBoardGet(s32 index) {
    return modesel_StageBoardTbl[index];
}

// Get the map number of a story stage within its kind (0 to 5).
s32 modesel_StageMapGet(s32 index) {
    s32 value = modesel_StageBoardTbl[index];

    if (value >= 6) {
        value -= 6;
    }
    return value;
}

// Return 1 if a story stage is played on a board, 2 if it is a duel.
s32 modesel_StageKindGet(s32 index) {
    s32 value = modesel_StageBoardTbl[index];
    s32 ret;

    if (value < 6) {
        ret = 1;
    } else {
        ret = 2;
    }
    return ret;
}

// Get a value from the second byte table
u8 modesel_DataTbl2Get(s32 index) {
    return modesel_ByteTbl2[index];
}
