#include "common.h"
#include "game/vibrator.h"
#include "filesel.h"
void filesel_AnimWobbleUpdate(omObjData *);
void filesel_AnimPulseUpdate(omObjData *);
s32 filesel_KeyPosGet(s32, s32, s32, s16 *, s16 *);

typedef struct FileselMove {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 cnt;
    /* 0x08 */ s32 dur;
    /* 0x0C */ Vec from;
    /* 0x18 */ Vec to;
} FileselMove; // sizeof 0x24
extern FileselMove filesel_ModelMove[];

void SLInitData(void);

void espColorSet(u16, s32, s32, s32);

#define SAVE_VALID 0x91

typedef struct FileselWin {
    s16 win;
    u32 mesCopy; // can be messageID or message pointer
    void *type;
} FileselWin;

typedef struct FileSelSummary {
    /* 0x00 */ s16 order[4];
    /* 0x08 */ s32 mode;
    /* 0x0C */ s32 board;
    /* 0x10 */ s32 length;
    /* 0x14 */ s32 turn;
    /* 0x18 */ s32 total;
} FileSelSummary; // sizeof 0x1C

typedef struct FileSelStory {
    /* 0x00 */ u8 chr;
    /* 0x04 */ s32 boardFlags;
    /* 0x08 */ s32 boardNo;
    /* 0x0C */ s32 length;
    /* 0x10 */ s32 turn;
    /* 0x14 */ s32 total;
    /* 0x18 */ s32 difficulty;
    /* 0x1C */ s32 stage;
} FileSelStory; // sizeof 0x20

typedef struct FileselFile {
    u8 valid;
    u8 name[0xB];
    char unk_0C[0x1C];
    /* 0x28 */ FileSelStory story;
    /* 0x48 */ FileSelSummary summary[2];
    char lastFileNo[4];
} FileselFile; // sizeof 0x84

extern FileselFile filesel_FileErrorF[];
extern FileselFile filesel_Files[3];


typedef struct FileselSprState {
    /* 0x00 */ s16 sprId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ char unk_19[3];
} FileselSprState; // sizeof 0x1C

typedef struct FileselModel {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 motion;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} FileselModel; // sizeof 0x2C

void filesel_WinMesSet(s32, u32);
void HuMemDelayedFree(s32);

extern u16 D_800D1244_main;
extern FileselWin filesel_WinTbl[];
typedef struct FileselSprite {
    /* 0x00 */ s16 id;
} FileselSprite; // sizeof 0x02

extern FileselSprite filesel_SprResTbl[];
extern s16 filesel_BackSprRes;
extern u16 filesel_BackSpr;
extern FileselSprState filesel_SprTbl[];
extern FileselModel filesel_ModelTbl[];

void filesel_SprFree(s32);
void filesel_SprDispOnExec(s32);
void filesel_SprDispOffExec(s32);

void filesel_SprTblInit(void);
void filesel_ModelTblInit(void);
void filesel_WinTblInit(void);

void filesel_SprCreate(s32, s32);

void filesel_SprKill(s32);
void filesel_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espTPLvlSet(u16, s16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void espPriSet(u16, s32);

void Hu3DMotionAttrChange(s16, s16, s16);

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

void filesel_ModelKill(s32);





s32 GMesStrConvertCall(void *, void *);

void filesel_SprBankSet(s32, u16, u16);
void filesel_SprAttrSet(s32, u16);


extern s8 D_800D09A9_main;
extern u8 D_800CE20A_main;
extern u16 D_800D5558_main[];
void func_800465DC_main(s32);
void func_800465F4_main(s32);
void SLWriteCommonBlock(void);
void filesel_BackCreate(s32 fileId);

// Clear the sprite, model and window tables.
void filesel_LibInit(void) {
    filesel_SprTblInit();
    filesel_ModelTblInit();
    filesel_WinTblInit();
}

// Clear the sprite table.
void filesel_SprTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        filesel_SprResTbl[i].id = -1;
        filesel_SprTbl[i].sprId = -1;
        filesel_SprTbl[i].x = filesel_SprTbl[i].y = 0;
        filesel_SprTbl[i].scaleX = filesel_SprTbl[i].scaleY = 0.0f;
        filesel_SprTbl[i].unk_14 = 0.0f;
        filesel_SprTbl[i].unk_18 = 0xFF;
    }
}

// Get the loaded sprite resource of a slot.
s16 filesel_SprResIdGet(s32 slot) {
    return filesel_SprResTbl[slot].id;
}

// Get the sprite of a slot.
s16 filesel_SprIdGet(s32 slot) {
    return filesel_SprTbl[slot].sprId;
}

// Load a sprite file into a resource slot.
void filesel_SprResLoad(s32 slot, s32 dataNum) {
    filesel_SprResTbl[slot].id = espFileLoad(dataNum);
}

// Free a sprite resource slot.
void filesel_SprResKill(s32 index) {
    if (filesel_SprResTbl[index].id != -1) {
        HuSprKill(filesel_SprResTbl[index].id);
    }
    filesel_SprResTbl[index].id = -1;
}

// Create a sprite from a resource slot, at the screen center.
void filesel_SprCreate(s32 index, s32 sprite) {
    filesel_SprTbl[index].sprId = InitEspriteSlot(filesel_SprResTbl[(s16)sprite].id, 0, 0);
    filesel_SprPosSet(index, 160, 120);
}

// Delete the sprite of a slot.
void filesel_SprKill(s32 index) {
    if (filesel_SprTbl[index].sprId != -1) {
        espKill(filesel_SprTbl[index].sprId);
    }
    filesel_SprTbl[index].sprId = -1;
}

// Load a sprite file and create its sprite.
void filesel_SprLoadCreate(s32 slot, s32 dataNum) {
    filesel_SprResLoad(slot, dataNum);
    filesel_SprCreate(slot, (s16)slot);
}

// Load and create a sprite and set attribute 0x4000.
void filesel_SprLoadCreateAttr(s32 index, s32 dataNum) {
    filesel_SprLoadCreate(index, dataNum);
    espAttrSet(filesel_SprTbl[index].sprId, 0x4000);
}

// Delete a sprite and free its file.
void filesel_SprFree(s32 slot) {
    filesel_SprKill(slot);
    filesel_SprResKill(slot);
}

// Delete every sprite and free its file.
void filesel_SprFreeAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        filesel_SprFree(i);
    }
}

// Show the sprite of a slot.
void filesel_SprDispOnExec(s32 slot) {
    espDispOn(filesel_SprTbl[slot].sprId);
}

// Hide the sprite of a slot.
void filesel_SprDispOffExec(s32 slot) {
    espDispOff(filesel_SprTbl[slot].sprId);
}

// Show a sprite.
void filesel_SprDispOn(s32 slot) {
    filesel_SprDispOnExec(slot);
}

// Hide the sprite of a slot
void filesel_SprDispOffExecB(s32 slot) {
    filesel_SprDispOffExec(slot);
}

// Move a sprite.
void filesel_SprPosSet(s32 slot, s32 x, s32 y) {
    filesel_SprTbl[slot].x = x;
    filesel_SprTbl[slot].y = y;
    espPosSet(filesel_SprTbl[slot].sprId, x, y);
}

// Get the position of a sprite.
void filesel_SprPosGet(s32 slot, s32 *x, s32 *y) {
    *x = filesel_SprTbl[slot].x;
    *y = filesel_SprTbl[slot].y;
}

// Set the size of a sprite.
void filesel_SprScaleSet(s32 slot, f32 x, f32 y) {
    filesel_SprTbl[slot].scaleX = x;
    filesel_SprTbl[slot].scaleY = y;
    espScaleSet(filesel_SprTbl[slot].sprId, x, y);
}

// Set how solid a sprite is.
void filesel_SprTPLvlSet(s32 slot, s16 level) {
    espTPLvlSet(filesel_SprTbl[slot].sprId, level);
}

// Set attribute bits of a sprite.
void filesel_SprAttrSet(s32 slot, u16 attr) {
    espAttrSet(filesel_SprTbl[slot].sprId, attr);
}

// Clear attribute bits of a sprite.
void filesel_SprAttrReset(s32 slot, u16 attr) {
    espAttrReset(filesel_SprTbl[slot].sprId, attr);
}

// Set the draw priority of a sprite.
void filesel_SprPriSet(s32 slot, u16 prio) {
    espPriSet(filesel_SprTbl[slot].sprId, prio);
}

// Set the animation and frame of a sprite.
void filesel_SprBankSet(s32 slot, u16 anim, u16 frame) {
    espAnimTypeSet(filesel_SprTbl[slot].sprId, 1);
    espAnimFrameSet(filesel_SprTbl[slot].sprId, anim, frame);
}

// Clear the model table.
void filesel_ModelTblInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        filesel_ModelTbl[i].model = -1;
        filesel_ModelTbl[i].motion = -1;
    }
}

// Load a model into a slot and reset its position.
void filesel_ModelCreate(s32 slot, s32 dataNum, s32 attr) {
    s16 model = ModelRead3(dataNum, attr);

    filesel_ModelTbl[slot].model = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// Load a motion into a slot.
void filesel_MotionCreate(s32 index, s32 dataNum, s32 motion) {
    void *data;

    if (motion == -1) {
        motion = 0x6AD;
    }
    data = DataRead(dataNum);
    filesel_ModelTbl[index].motion = Hu3DMotionCreate(data, (s16)motion);
    DataClose(data);
}

// Free the model and motion of a slot.
void filesel_ModelKill(s32 i) {
    if (filesel_ModelTbl[i].model != -1) {
        Hu3DModelKill(filesel_ModelTbl[i].model);
        filesel_ModelTbl[i].model = -1;
    }
    if (filesel_ModelTbl[i].motion != -1) {
        Hu3DMotionKill(filesel_ModelTbl[i].motion);
        filesel_ModelTbl[i].motion = -1;
    }
}

// Free every model and motion
void filesel_ModelKillAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        filesel_ModelKill(i);
    }
}

// Get the model of a slot
s16 filesel_ModelIdGet(s32 slot) {
    return filesel_ModelTbl[slot].model;
}

// Get the motion of a slot
s16 filesel_MotionIdGet(s32 slot) {
    return filesel_ModelTbl[slot].motion;
}

// Turn a model.
void filesel_ModelRotSet(s32 slot, f32 x, f32 y, f32 z) {
    filesel_ModelTbl[slot].rot.x = x;
    filesel_ModelTbl[slot].rot.y = y;
    filesel_ModelTbl[slot].rot.z = z;
    Hu3DModelRotSet(filesel_ModelTbl[slot].model, x, y, z);
}

// Move a model.
void filesel_ModelPosSet(s32 slot, f32 x, f32 y, f32 z) {
    filesel_ModelTbl[slot].pos[0] = x;
    filesel_ModelTbl[slot].pos[1] = y;
    filesel_ModelTbl[slot].pos[2] = z;
    Hu3DModelPosSet(filesel_ModelTbl[slot].model, x, y, z);
}

// Set the size of a model.
void filesel_ModelScaleSet(s32 slot, f32 x, f32 y, f32 z) {
    filesel_ModelTbl[slot].scale.x = x;
    filesel_ModelTbl[slot].scale.y = y;
    filesel_ModelTbl[slot].scale.z = z;
    Hu3DModelScaleSet(filesel_ModelTbl[slot].model, x, y, z);
}

// Get the position of a model.
void filesel_ModelPosGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = filesel_ModelTbl[slot].pos[0];
    *y = filesel_ModelTbl[slot].pos[1];
    *z = filesel_ModelTbl[slot].pos[2];
}

// Get the rotation of a model.
void filesel_ModelRotGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = filesel_ModelTbl[slot].rot.x;
    *y = filesel_ModelTbl[slot].rot.y;
    *z = filesel_ModelTbl[slot].rot.z;
}

// Get the size of a model.
void filesel_ModelScaleGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = filesel_ModelTbl[slot].scale.x;
    *y = filesel_ModelTbl[slot].scale.y;
    *z = filesel_ModelTbl[slot].scale.z;
}

// Show a model.
void filesel_ModelDispOn(s32 slot) {
    Hu3DModelAttrChange(filesel_ModelTbl[slot].model, 4, 4);
}

// Hide a model.
void filesel_ModelDispOff(s32 slot) {
    Hu3DModelAttrChange(filesel_ModelTbl[slot].model, 4, 0);
}

// Set the playback attribute of a model's motion.
void filesel_ModelAttrSet(s32 slot, s16 attr) {
    Hu3DMotionAttrChange(filesel_ModelTbl[slot].model, -1, attr);
}

// Blend a model into another motion.
void filesel_ModelMotionShift(s32 slot, s32 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(filesel_ModelTbl[slot].model, filesel_ModelTbl[motion].motion, start, end, attr);
}

// Start a motion on a model.
void filesel_ModelMotionSet(s32 slot, s16 motionSlot) {
    Hu3DMotionAttrChange(filesel_ModelTbl[slot].model, motionSlot, 0);
}

// Set the motion speed of a model.
void filesel_ModelMotionSpeedSet(s32 slot, f32 speed) {
    Hu3DMotionSpeedSet(filesel_ModelTbl[slot].model, speed);
}

// Jump to a frame of a model's motion.
void filesel_ModelMotionTimeSet(s32 index, u32 frame) {
    Hu3DMotionTimeSet(filesel_ModelTbl[index].model, frame);
}

// Wait for a model's motion to end.
void filesel_ModelMotionWait(s32 index) {
    while (HmfModelData[filesel_ModelTbl[index].model].unk40 != D_800CCF58_main[HmfModelData[filesel_ModelTbl[index].model].unk02].unk02) {
        HuPrcVSleep();
    }
}

// Return whether a model's motion has ended.
s32 filesel_ModelMotionEndCheck(s32 index) {
    s16 model = filesel_ModelTbl[index].model;

    if (HmfModelData[model].unk40 == D_800CCF58_main[HmfModelData[model].unk02].unk02) {
        return 1;
    }
    return 0;
}

// Change the motion of a model.
void filesel_ModelMotionChange(s32 index, s32 motion, s16 attr) {
    s16 model = filesel_ModelIdGet(index);
    s16 motionId = filesel_MotionIdGet(motion);

    Hu3DMotionSet(model, motionId);
    Hu3DMotionAttrChange(model, -1, attr);
}

// Show a full screen background picture.
void filesel_BackCreate(s32 fileId) {
    filesel_BackSprRes = espFileLoad(fileId);
    filesel_BackSpr = InitEspriteSlot(filesel_BackSprRes, 0, 0);
    espAttrSet(filesel_BackSpr, 0x4000);
    espPosSet(filesel_BackSpr, 160, 120);
}

// Remove the background picture.
void filesel_BackKill(void) {
    espKill(filesel_BackSpr);
    HuSprKill(filesel_BackSprRes);
}

// Copy a message out of the message data if it is a message number
u32 filesel_MesDup(u32 data) {
    u8 buf[0x100];
    s32 size;
    void *copy;

    if (data > 0x80000000) {
        size = GMesStrConvertCall(buf, (void *)data);
        copy = HuMemAlloc(size);
        bcopy(buf, copy, size);
        return (u32)copy;
    }
    return data;
}

s16 filesel_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 filesel_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 filesel_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height);
s16 filesel_WinHelpCreate(s32 mesNum, s16 x, s16 y);
s16 filesel_WinHelpCreateB(s32 mesNum, s16 x, s16 y);
s16 filesel_WinChoiceCreate(s32 mesNum, s16 x, s16 y);
typedef s16 (*FileselDraw6)(u32, s16, s16, s16, s16, s16);
typedef s16 (*FileselDraw4)(u32, s16, s16, s16);

// Create a window of one of several types with its text
void filesel_WinCreate(s32 idx, u32 data, s16 x, s16 y, s16 w, s16 h, s16 type) {
    u32 ptr;
    s16 id;

    switch (type) {
        case 1:
            ptr = filesel_MesDup(data);
            id = ((FileselDraw6)filesel_WinType1Create)(ptr, x, y, w, h, type);
            break;
        case 2:
            ptr = filesel_MesDup(data);
            id = ((FileselDraw6)filesel_WinType2Create)(ptr, x, y, w, h, type);
            break;
        case 3:
            ptr = filesel_MesDup(data);
            id = ((FileselDraw4)filesel_WinHelpCreate)(ptr, x, y, type);
            break;
        case 4:
            do {
                ptr = filesel_MesDup(data);
                id = ((FileselDraw4)filesel_WinHelpCreateB)(ptr, x, y, type);
            } while (0);
            break;
        case 5:
            ptr = filesel_MesDup(data);
            id = ((FileselDraw4)filesel_WinChoiceCreate)(ptr, x, y, type);
            break;
        case 0:
        default:
            ptr = filesel_MesDup(data);
            id = ((FileselDraw6)filesel_WinType0Create)(ptr, x, y, w, h, type);
            break;
    }
    if (ptr > 0x80000000) {
        filesel_WinTbl[idx].mesCopy = ptr;
    }
    filesel_WinTbl[idx].win = id;
}

// Create a message window.
s16 filesel_WinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 filesel_WinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 filesel_WinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 filesel_WinHelpCreate(s32 mesNum, s16 x, s16 y) {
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
s16 filesel_WinHelpCreateB(s32 mesNum, s16 x, s16 y) {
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
s16 filesel_WinChoiceCreate(s32 mesNum, s16 x, s16 y) {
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
void filesel_WinTblInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        filesel_WinTbl[i].win = -1;
        filesel_WinTbl[i].mesCopy = 0;
    }
}

// Delete one window
void filesel_WinKill(s32 i) {
    if ((s32)filesel_WinTbl[i].type == 3) {
        HuWinStyledClose(filesel_WinTbl[i].win, 1);
        HuWinStyledKill(filesel_WinTbl[i].win);
    } else {
        HuWinDispOff(filesel_WinTbl[i].win);
        HuWinKill(filesel_WinTbl[i].win);
        filesel_WinTbl[i].win = -1;
    }
    if (filesel_WinTbl[i].mesCopy != 0) {
        HuMemDelayedFree(filesel_WinTbl[i].mesCopy);
        filesel_WinTbl[i].mesCopy = 0;
    }
}

// Delete every window.
void filesel_WinKillAll(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (filesel_WinTbl[i].win != -1) {
            filesel_WinKill(i);
        }
    }
}

// Set the size of a window.
void filesel_WinScaleSet(s32 slot, f32 scaleX, f32 scaleY) {
    HuWinScaleSet(filesel_WinTbl[slot].win, scaleX, scaleY);
}

// Move a window.
void filesel_WinPosSet(s32 slot, f32 x, f32 y) {
    HuWinPosSet(filesel_WinTbl[slot].win, (s16)(s32)x, (s16)(s32)y);
}

// Show a window.
void filesel_WinDispOn(s32 slot) {
    HuWinDispOn(filesel_WinTbl[slot].win);
}

// Hide a window.
void filesel_WinDispOff(s32 slot) {
    HuWinDispOff(filesel_WinTbl[slot].win);
}

// Replace the text of a window.
void filesel_WinMesSet(s32 slot, u32 mesNum) {
    u32 mes;

    HuWinMesClear(filesel_WinTbl[slot].win);
    if (filesel_WinTbl[slot].mesCopy != 0) {
        HuMemDelayedFree(filesel_WinTbl[slot].mesCopy);
        filesel_WinTbl[slot].mesCopy = 0;
    }

    mes = filesel_MesDup(mesNum);
    // pointer check
    if (mes > 0x80000000U) {
        filesel_WinTbl[slot].mesCopy = mes;
    }
    HuWinMesSet(filesel_WinTbl[slot].win, mes, -1, -1);
}

// Set text that is inserted into a window's message.
void filesel_WinMesInsert(s32 slot, s8 insertNo, s32 mesNum) {
    HuWinInsertMesSetStrip(filesel_WinTbl[slot].win, mesNum, insertNo);
}

// Wait for the choice made in a window
void filesel_WinChoiceGet(s32 slot, s16 defaultChoice, s32 flags) {
    HuWinChoiceWait(filesel_WinTbl[slot].win, defaultChoice, flags);
}

// Get the window of a slot
s16 filesel_WinIdGet(s32 slot) {
    return filesel_WinTbl[slot].win;
}

// Wait until a window has printed its text.
void filesel_WinMesWait(s32 index) {
    while (HuWinStatGet(filesel_WinTbl[index].win) != 0) {
        HuPrcVSleep();
    }
}

// Wait until one of the given buttons is pressed.
void filesel_PadWait(s32 buttons) {
    do {
        HuPrcVSleep();
    } while (!(buttons & *D_800D5558_main));
}

// Set the attribute of a window
void filesel_WinAttrSet(s32 slot, s16 attr) {
    HuWinPriSet(filesel_WinTbl[slot].win, (s32)attr);
}

typedef struct FileselDebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} FileselDebugCam;

// Debug: move a value or the camera with the controller and print it.
u16 filesel_DebugAdjust(s32 value) {
    char buf[256];
    FileselDebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (D_800D5558_main[0] & 0xD010) {
            sprintf(buf, "\n%d\n", value);
            break;
        }
        if (D_800D5558_main[0] & 0x2000) {
            cam = *(FileselDebugCam **)((u8 *)HmfModelData[gCameraList->unk4].hmf + 0xBC);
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
    return D_800D5558_main[0];
}

// Give the connected controllers to the players.
void filesel_PadAssign(void) {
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

// Stop the sound when B is pressed
void filesel_MusicStopCheck(void) {
    if (*D_800D5558_main & 0x4000) {
        Hu3DBGColorSet(0xFF, 0, 0);
    }
}

// Clear the tables and start the main process
void filesel_Start(void) {
    filesel_LibInit();
    filesel_StickClear();
    filesel_FilesRead();
    filesel_MainProcess = omAddPrcObj(filesel_MainProc, 0x5000, 0x2000, 0);
    filesel_StopCheckObj = omAddObj(6, 0, 0, -1, filesel_MusicStopCheck);
}

// Run the file select screen
void filesel_MainProc(void) {
    Vec pos;
    Vec2f screen;
    f32 x;
    f32 y;
    f32 z;
    omOvlHisData *his;
    omOvlHisData *his2;
    s8 *slot;
    s32 chapter;
    f32 oldY;
    f32 cx;
    f32 cy;
    f32 ofs;
    s32 result;
    s32 sel;
    s32 file;

    Hu3DBGColorSet(0, 0x40, 0x40);
    filesel_CameraStart();
    filesel_BackCreate(0x1F0000);
    HuPrcSleep(1);
    filesel_SceneCreate();
    HuAudSeqPlay(3);
    WipeCreateIn(0xB, 0x10);
    HuPrcSleep(0x10);
    cy = 120.0f;
    cx = 0.0f;
    ofs = 31.0f;
    while (TRUE) {
        filesel_TitleSprKill();
        filesel_TitleSprCreate(0);
        filesel_ButtonsCreate();
        filesel_AnimClear();
        filesel_ModelEnterStart(0, 0x18);
        filesel_ModelEnterStart(1, 0x18);
        filesel_ModelEnterStart(2, 0x18);
        HuAudFXPlay(0x2F3);
        HuPrcSleep(0x18);
        filesel_WinMesSet(4, (u32)filesel_EmptyMes);
        filesel_HelpSlideIn();
        filesel_ButtonsSlideIn();
        filesel_WinMesSet(4, 0x2A00);
        do {
            sel = filesel_FileSelect();
            HuPrcVSleep();
        } while (sel < 0);
        file = sel;
        filesel_ButtonsKill();
        filesel_TitleSprKill();
        filesel_TitleSprCreate(1);
        filesel_StoryRecordSprCreate(file);
        filesel_PartyRecordSprCreate(file);
        HuPrcSleep(3);
        filesel_ModelPosGet(file, &x, &y, &z);
        oldY = y;
        z = cx;
        if (oldY < cy) {
            x = cx;
            y = cy;
            filesel_FileLabelDispOff(file);
            filesel_ModelPathStart(file, x, y, z, 0x10);
            HuAudFXPlay(0x2F0);
            HuPrcSleep(0x10);
        } else {
            x = cx;
            y = cy;
            filesel_FileLabelDispOff(file);
            filesel_ModelPathStart(file, x, y, z, 0x20);
            HuAudFXPlay(0x2F0);
            HuPrcSleep(0x20);
        }
        filesel_ModelPosSet(file, x, y, z);
        filesel_ModelPosSet(file + 3, x, y, z);
        filesel_FileLabelDispOn(file);
        HuVecCopyXYZ(&pos, x, y, z);
        Hu3DCam3DToScreen(0, &pos, &screen);
        HuWinPosSet(filesel_WinIdGet(file + 1), screen.x - ofs, screen.y);
        filesel_SprPosSet(file + 0xD, screen.x, screen.y + 9.0f);
        filesel_ModelDispOff(file);
        filesel_ModelDispOff(file + 3);
        filesel_FileLabelDispOn(file);
        filesel_WinMesSet(4, (u32)filesel_EmptyMes);
        filesel_HelpSlideIn();
        filesel_WinMesSet(4, 0x2A0C);
        filesel_StoryRecordDispOn(file);
        filesel_PartyRecordDispOn(file);
        while (TRUE) {
            if (D_800D5558_main[0] & 0x8000) {
                break;
            }
            if (D_800D5558_main[0] & 0x4000) {
                break;
            }
            HuPrcVSleep();
        }
        HuWinMesClear(filesel_NameWin);
        HuAudFXPlay(0x138);
        result = filesel_StartModeSelect(sel);
        if (result != -1) {
            break;
        }
        filesel_StoryRecordDispOff();
        filesel_PartyRecordDispOff();
        filesel_FileLabelDispOff(file);
        filesel_ModelPathStart(file, -1000.0f, 1000.0f, 0.0f, 0x1E);
        HuAudFXPlay(0x2F0);
        HuPrcSleep(0x1E);
        filesel_ModelDispOn(0);
        filesel_ModelDispOn(3);
        filesel_ModelDispOn(1);
        filesel_ModelDispOn(4);
        filesel_ModelDispOn(2);
        filesel_ModelDispOn(5);
        filesel_FileLabelDispOff(0);
        filesel_FileLabelDispOff(1);
        filesel_FileLabelDispOff(2);
        filesel_StoryRecordSprKill();
        filesel_PartyRecordSprKill();
        HuPrcVSleep();
    }
    slot = &D_800D09A9_main;
    *slot = sel;
    func_800465F4_main(0);
    *slot = sel;
    SLWriteCommonBlock();
    HuAudFXPlay(0x155);
    filesel_CameraStop();
    filesel_FileLabelDispOff(sel);
    filesel_CameraBlendStart(0x28);
    filesel_SprDispOffExec(0xC);
    filesel_ModelMotionTimeSet(sel, 0);
    filesel_ModelMotionSet(sel, 7);
    HuPrcSleep(0x14);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    filesel_RumbleStart();
    WipeCreateOut(0xB, 0x14);
    HuAudSeqFadeOut(0x14);
    HuPrcSleep(0x14);
    filesel_SceneKill();
    filesel_BackKill();
    filesel_WinKillAll();
    HuWinAllKill();
    omOvlKill();
    switch (result) {
        case 0:
            func_800465DC_main(1);
            omOvlCallEx(0x77, 1, 0x91);
            filesel_StoryFlagCheck();
            break;
        case 1:
            func_800465DC_main(0);
            filesel_StoryFlagCheck();
            if (_CheckFlag(0x28) != 0) {
                omOvlCallEx(0x77, 0, 0x81);
                omOvlHisChg(1, 0x7A, 0, 0x81);
                break;
            }
            chapter = GwStory.unk0;
            if (filesel_StorySceneTbl[chapter] != 0xFF) {
                his = &omovlhis[++omovlhisidx];
                his->overlayID = 0x7A;
                his->event = 0;
                his->stat = 0x82;
                D_800CE20A_main = filesel_StorySceneTbl[chapter];
                omOvlCallEx(0x75, 0, 0x81);
                omOvlHisChg(1, 0x77, 0, 0x81);
            } else {
                omOvlCallEx(0x77, 0, 0x81);
                omOvlHisChg(1, 0x77, 0, 0x81);
            }
            break;
        case 2:
            filesel_StoryFlagCheck();
            func_800465DC_main(0);
            his2 = &omovlhis[++omovlhisidx];
            his2->overlayID = 0x7A;
            his2->event = 0;
            his2->stat = 0x82;
            omOvlCallEx(0x78, 4, 0x81);
            omOvlHisChg(1, 0x77, 0, 0x81);
            break;
        default:
            while (TRUE) {
                HuPrcVSleep();
            }
    }
    omDelPrcObj(filesel_MainProcess);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Create the sprites of the copy and erase buttons.
void filesel_ButtonsCreate(void) {
    filesel_SprLoadCreate(1, 0x1F000D);
    filesel_SprDispOffExec(1);
    filesel_SprLoadCreate(2, 0x1F000E);
    filesel_SprBankSet(2, 0, 0);
    filesel_SprAttrSet(2, 0x800);
    filesel_SprDispOffExec(2);
    filesel_SprLoadCreate(3, 0x1F000F);
    filesel_SprBankSet(3, 0, 0);
    filesel_SprAttrSet(3, 0x800);
    filesel_SprDispOffExec(3);
}

// Delete the copy and erase button sprites.
void filesel_ButtonsKill(void) {
    filesel_SprFree(1);
    filesel_SprFree(2);
    filesel_SprFree(3);
}

const char filesel_EmptyMes[] = { 0, 0, 0, 0 };

const u8 filesel_StorySceneTbl[] = { 2, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0 };

// Put the cursor on the last used file and let the player move around the screen. Copy, erase
// and renaming happen here; returns once a file (0 to 2) is picked.
u32 filesel_FileChoose(void) {
    s32 cur;
    s32 i;
    s32 file;

    cur = *(s32 *)filesel_Files[2].lastFileNo;
    if (cur >= 3) {
        cur = 2;
    }
    if (filesel_Files[*(s32 *)filesel_Files[2].lastFileNo].valid != 0x91) {
        for (i = 0; i < 3; i++) {
            if (filesel_Files[i].valid == 0x91) {
                cur = i;
                break;
            }
        }
    }
    filesel_SprDispOnExec(0x12);
    filesel_CursorPosSet(0x12, cur);
    for (i = 0; i < 8; i++) {
        filesel_SprScaleSet(0x12, 1.0f, i * 0.125f);
        HuPrcVSleep();
    }
    filesel_SprScaleSet(0x12, 1.0f, 1.0f);
    filesel_AnimPulseStart(cur);
    while (TRUE) {
        while ((cur = filesel_FileSelectLoop(cur)) == -1) {
            HuPrcVSleep();
        }
        switch (cur) {
            case 0:
            case 1:
            case 2:
                HuAudFXPlay(2);
                filesel_SprDispOffExec(0x12);
                return cur;
            case 3:
                HuAudFXPlay(2);
                filesel_CopyRun();
                break;
            case 4:
                HuAudFXPlay(2);
                filesel_EraseRun();
                break;
            case 5:
            case 6:
            case 7:
                HuAudFXPlay(2);
                file = cur - 5;
                filesel_SprDispOffExecB(0x12);
                filesel_HelpSlideOut();
                filesel_ButtonsSlideOut();
                filesel_SprDispOffExecB(0xC);
                filesel_FileLabelDispOff(0);
                filesel_FileLabelDispOff(1);
                filesel_FileLabelDispOff(2);
                for (i = 0; i < 3; i++) {
                    if (file != i) {
                        filesel_FileLabelDispOff(i);
                        filesel_ModelLeaveStart(i, 0x10);
                    }
                }
                HuAudFXPlay(0x2F2);
                filesel_ModelFlyStart(file, 0x20);
                HuAudFXPlay(0x2F0);
                HuPrcSleep(0x10);
                for (i = 0; i < 3; i++) {
                    if (file != i) {
                        filesel_ModelDispOn(i);
                        filesel_ModelDispOn(i + 3);
                    }
                }
                HuPrcSleep(0x10);
                filesel_WinDispOn(0);
                filesel_TitleSprKill();
                filesel_TitleSprCreate(4);
                if (filesel_NameChange(file) != 0) {
                    filesel_WinDispOn(4);
                    filesel_WinPosSet(4, 160.0f, 208.0f);
                    filesel_WinMesSet(4, 0x2A15);
                    HuPrcSleep(3);
                    SLCurBoxNoSet(file);
                    filesel_FileNameSave(file);
                    filesel_FileInfoRead(file);
                    filesel_WinDispOff(4);
                    HuPrcSleep(3);
                }
                filesel_WinDispOff(0);
                filesel_TitleSprKill();
                filesel_ModelFlyBackStart(file, 0x20);
                HuAudFXPlay(0x2F1);
                HuPrcSleep(0x10);
                for (i = 0; i < 3; i++) {
                    if (file != i) {
                        filesel_ModelEnterStart(i, 0x10);
                    }
                }
                for (i = 0; i < 3; i++) {
                    if (file != i) {
                        filesel_ModelDispOff(i);
                        filesel_ModelDispOff(i + 3);
                    }
                }
                HuPrcSleep(0x10);
                for (i = 0; i < 3; i++) {
                    filesel_FileLabelDispOn(i);
                }
                filesel_TitleSprCreate(0);
                filesel_ButtonsSlideIn();
                filesel_HelpSlideIn();
                filesel_SprDispOn(0x12);
                break;
        }
        filesel_CursorPosSet(0x12, cur);
        HuPrcVSleep();
    }
}

// Count the files that hold a save.
s32 filesel_UsedFileCount(void) {
    s32 i;
    s32 total;

    for (i = 0, total = 0; i < ARRAY_COUNT(filesel_Files); i++) {
        if (filesel_Files[i].valid == SAVE_VALID) {
            total++;
        }
    }

    return total;
}

// Gray out the copy and erase buttons when there is nothing they can do.
void filesel_ButtonsBankSet(void) {
    s32 result = filesel_UsedFileCount();

    if (result == 1 || result == 2) {
        filesel_SprBankSet(2, 1, 0);
    } else {
        filesel_SprBankSet(2, 0, 0);
    }
    if (result != 0) {
        filesel_SprBankSet(3, 1, 0);
    } else {
        filesel_SprBankSet(3, 0, 0);
    }
}

// Slide the copy and erase buttons in from the right.
void filesel_ButtonsSlideIn(void) {
    Vec from;
    Vec to;
    Vec pos;
    f32 t;
    s32 i;

    for (i = 0; i < 3; i++) {
    }
    filesel_SprDispOnExec(1);
    filesel_SprDispOnExec(2);
    filesel_SprDispOnExec(3);
    filesel_ButtonsBankSet();
    for (i = 0; i < 11; i++) {
        t = i * 0.1f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        HuVecCopyXYZ(&from, 352.0f, 40.0f, 0.0f);
        HuVecCopyXYZ(&to, 224.0f, 40.0f, 0.0f);
        pos.x = (to.x - from.x) * t + from.x;
        pos.y = (to.y - from.y) * t + from.y;
        filesel_SprPosSet(1, pos.x, pos.y);
        filesel_SprPosSet(2, pos.x - 22.0f, pos.y);
        filesel_SprPosSet(3, pos.x + 26.0f, pos.y);
        HuPrcVSleep();
    }
}

// Slide the copy and erase buttons off to the right.
void filesel_ButtonsSlideOut(void) {
    Vec from;
    Vec to;
    Vec pos;
    f32 t;
    s32 i;

    for (i = 0; i < 11; i++) {
        t = 1.0f - i * 0.1f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        HuVecCopyXYZ(&from, 352.0f, 40.0f, 0.0f);
        HuVecCopyXYZ(&to, 224.0f, 40.0f, 0.0f);
        pos.x = (to.x - from.x) * t + from.x;
        pos.y = (to.y - from.y) * t + from.y;
        filesel_SprPosSet(1, pos.x, pos.y);
        filesel_SprPosSet(2, pos.x - 22.0f, pos.y);
        filesel_SprPosSet(3, pos.x + 26.0f, pos.y);
        HuPrcVSleep();
    }
    filesel_SprDispOffExec(1);
    filesel_SprDispOffExec(2);
    filesel_SprDispOffExec(3);
}

// Slide the help window in
void filesel_HelpSlideIn(void) {
    Vec from;
    Vec to;
    Vec pos;
    f32 t;
    s32 i;

    filesel_WinDispOn(4);
    for (i = 0; i < 11; i++) {
        t = i * 0.1f;
        if (t > 1.0f) {
            t = 1.0f;
        }
        HuVecCopyXYZ(&from, 160.0f, 288.0f, 0.0f);
        HuVecCopyXYZ(&to, 160.0f, 192.0f, 0.0f);
        pos.x = (to.x - from.x) * t + from.x;
        pos.y = (to.y - from.y) * t + from.y;
        filesel_WinPosSet(4, 160.0f, (96.0f - t * 96.0f) + 208.0f);
        HuPrcVSleep();
    }
}

// Slide the help window out
void filesel_HelpSlideOut(void) {
    Vec from;
    Vec to;
    Vec pos;
    f32 t;
    s32 i;

    for (i = 0; i < 11; i++) {
        t = 1.0f - i * 0.1f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        HuVecCopyXYZ(&from, 160.0f, 288.0f, 0.0f);
        HuVecCopyXYZ(&to, 160.0f, 192.0f, 0.0f);
        pos.x = (to.x - from.x) * t + from.x;
        pos.y = (to.y - from.y) * t + from.y;
        filesel_WinPosSet(4, 160.0f, (96.0f - t * 96.0f) + 208.0f);
        HuPrcVSleep();
    }
    filesel_WinDispOff(4);
}

// Show the three files and let the player pick one. An empty file gets a name first. Returns the
// file, or -1 if the player backed out of naming it.
s32 filesel_FileSelect(void) {
    Vec pos;
    Vec2f screen;
    Vec p;
    s16 spr[2];
    u32 file;
    s32 idx;
    s32 k;
    s32 sx;
    s32 i;
    u8 alpha;

    HuVecCopyXYZ(&pos, -400.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    sx = screen.x - 31.0f;
    HuWinPosSet(filesel_WinIdGet(1), sx, 0xA8);
    filesel_SprPosSet(0xD, sx + 31, 0xB1);
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    sx = screen.x - 31.0f;
    HuWinPosSet(filesel_WinIdGet(2), sx, 0xA8);
    filesel_SprPosSet(0xE, sx + 31, 0xB1);
    HuVecCopyXYZ(&pos, 400.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    sx = screen.x - 31.0f;
    HuWinPosSet(filesel_WinIdGet(3), sx, 0xA8);
    filesel_SprPosSet(0xF, sx + 31, 0xB1);
    filesel_FileLabelDispOn(0);
    filesel_FileLabelDispOn(1);
    filesel_FileLabelDispOn(2);
    filesel_WinScaleSet(1, 1.0f, 1.0f);
    filesel_WinScaleSet(2, 1.0f, 1.0f);
    filesel_WinScaleSet(3, 1.0f, 1.0f);
    filesel_WinDispOn(4);
    file = filesel_FileChoose();
    HuPrcVSleep();
    idx = file;
    k = file;
    if (filesel_Files[file].valid != 0x91 || (filesel_Files[file].name[0] | filesel_Files[file].name[1]) == 0) {
        filesel_HelpSlideOut();
        filesel_ButtonsSlideOut();
        filesel_SprDispOffExecB(0xC);
        filesel_FileLabelDispOff(0);
        filesel_FileLabelDispOff(1);
        filesel_FileLabelDispOff(2);
        for (i = 0; i < 3; i++) {
            if (idx != i) {
                filesel_FileLabelDispOff(i);
                filesel_ModelLeaveStart(i, 0x10);
            }
        }
        HuAudFXPlay(0x2F2);
        filesel_ModelFlyStart(idx, 0x20);
        HuAudFXPlay(0x2F0);
        HuPrcSleep(0x10);
        for (i = 0; i < 3; i++) {
            if (idx != i) {
                filesel_ModelDispOn(i);
                filesel_ModelDispOn(i + 3);
            }
        }
        HuPrcSleep(0x10);
        filesel_WinDispOn(0);
        filesel_TitleSprKill();
        filesel_TitleSprCreate(4);
        if (filesel_NameAsk(idx) != 0) {
            filesel_WinDispOff(0);
            filesel_TitleSprKill();
            filesel_WinDispOn(4);
            filesel_WinPosSet(4, 160.0f, 208.0f);
            filesel_WinMesSet(4, 0x2A14);
            HuPrcSleep(3);
            SLCurBoxNoSet(idx);
            SLInitData();
            filesel_FileNameSave(idx);
            filesel_FileInfoRead(idx);
            filesel_WinDispOff(4);
            HuPrcSleep(3);
            filesel_ModelPosGet(idx, &p.x, &p.y, &p.z);
            filesel_ModelCreate(6, 0x1F002B, 0x6A9);
            filesel_ModelCreate(7, 0x1F002C, 0x6A9);
            filesel_ModelPosSet(6, p.x, p.y, p.z);
            filesel_ModelScaleSet(6, 0.48f, 0.48f, 0.48f);
            filesel_ModelPosSet(7, p.x, p.y, p.z);
            filesel_ModelScaleSet(7, 0.48f, 0.48f, 0.48f);
            filesel_ModelDispOn(idx);
            filesel_ModelDispOn(idx + 3);
            filesel_ModelKill(idx);
            filesel_ModelCreate(k, 0x1F002A, 0x6A9);
            filesel_ModelPosSet(idx, p.x, p.y, p.z);
            filesel_ModelScaleSet(idx, 0.48f, 0.48f, 0.48f);
            filesel_ModelMotionTimeSet(idx, 0);
            filesel_ModelAttrSet(idx, 1);
            filesel_ModelDispOn(idx);
            spr[0] = filesel_ModelIdGet(6);
            spr[1] = filesel_ModelIdGet(7);
            Hu3DModelColorChangeInit(spr[0]);
            Hu3DModelColorChangeInit(spr[1]);
            filesel_ModelDispOff(6);
            filesel_ModelDispOn(7);
            for (i = 0, alpha = 0xFF; i < 16; i++) {
                Hu3DModelTPLvlSet(spr[0], alpha);
                alpha -= 16;
                HuPrcVSleep();
            }
            filesel_ModelDispOn(6);
            filesel_ModelDispOff(7);
            for (i = 0, alpha = 0xFF; i < 16; i++) {
                Hu3DModelTPLvlSet(spr[1], 0xFF - alpha);
                alpha -= 16;
                HuPrcVSleep();
            }
            Hu3DModelTPLvlSet(spr[1], 0xFF);
            filesel_ModelDispOff(idx);
            filesel_ModelDispOff(idx + 3);
            filesel_ModelKill(6);
            filesel_ModelKill(7);
            filesel_SprFree(idx + 13);
            filesel_FileMarkPosSet(idx, 1);
            filesel_SprDispOffExecB(idx + 13);
            return file;
        } else {
            filesel_WinDispOff(0);
            filesel_TitleSprKill();
            filesel_ModelFlyBackStart(idx, 0x20);
            HuAudFXPlay(0x2F1);
            HuPrcSleep(0x10);
            for (i = 0; i < 3; i++) {
                if (idx != i) {
                    filesel_ModelEnterStart(i, 0x10);
                }
            }
            for (i = 0; i < 3; i++) {
                if (idx != i) {
                    filesel_ModelDispOff(i);
                    filesel_ModelDispOff(i + 3);
                }
            }
            HuPrcSleep(0x10);
            for (i = 0; i < 3; i++) {
                filesel_FileLabelDispOn(i);
            }
            filesel_TitleSprCreate(0);
            filesel_WinMesSet(4, 0x2A00);
            filesel_ButtonsSlideIn();
            filesel_HelpSlideIn();
            return -1;
        }
    } else {
        SLCurBoxNoSet(idx);
        SLLoadCommon();
        filesel_FileInfoRead(idx);
        filesel_HelpSlideOut();
        filesel_ButtonsSlideOut();
        for (i = 0; i < 3; i++) {
            if (idx != i) {
                filesel_FileLabelDispOff(i);
                filesel_ModelLeaveStart(i, 0x10);
            }
        }
        HuAudFXPlay(0x2F2);
        HuPrcSleep(0x10);
        return file;
    }
}

#define CLAMP_BELOW(val, limit) ((val) < (limit) ? (val) : 0)

enum OptionsFileSelect {
    OPTION_FILE0 = 0,
    OPTION_FILE1 = 1,
    OPTION_FILE2 = 2,
    OPTION_FILES_END,
    OPTION_COPY = 3,
    OPTION_ERASE = 4,
    OPTION_FILES_NAME_BEGIN,
    OPTION_FILE0_NAME = 5,
    OPTION_FILE1_NAME = 6,
    OPTION_FILE2_NAME = 7,
    OPTION_MAX = 7,
};

// TODO: can the gotos be removed?
// main function for handling input when an option hasn't been select yet
// Let the player move between the files and return the choice
u32 filesel_FileSelectLoop(s32 option) {
    s32 stickButtons;
    u32 emptyCount;
    s32 animTimerAdjusted;
    s32 animTimer;
    u16 pressedInput;
    s32 cursorIndex;
    u32 selectedOption;
    s32 unkValue;

    animTimer = 0;

    if (option < 0) {
        option = 0;
    }

    selectedOption = option;
    cursorIndex = selectedOption;
    unkValue = SAVE_VALID;

    while (1) {
        pressedInput = D_800D1244_main;
        stickButtons = filesel_StickButtonsGet(0);
        if (stickButtons != -1) {
            pressedInput |= stickButtons;
        }
        if (D_800D5558_main[0] & A_BUTTON) {
            switch (selectedOption) {
                case OPTION_FILE0:
                    RepeatVibrator(0, 5, 0, 5);
                    filesel_AnimReset(selectedOption);
                    break;
                case OPTION_FILE1:
                    RepeatVibrator(0, 5, 0, 5);
                    filesel_AnimReset(selectedOption);
                    break;
                case OPTION_FILE2:
                    RepeatVibrator(0, 5, 0, 5);
                    filesel_AnimReset(selectedOption);
                    break;
                case OPTION_COPY:
                case OPTION_ERASE:
                case OPTION_FILE0_NAME:
                case OPTION_FILE1_NAME:
                case OPTION_FILE2_NAME:
                    break;
                default:
                    goto checkIfCursorIndexChanged;
            }
            return selectedOption;
        }
        if ((D_800D5558_main[0] & B_BUTTON)) {
            if (selectedOption > OPTION_MAX) {
                goto checkIfCursorIndexChanged;
            }
        }
        switch (selectedOption) {
            case OPTION_FILE0:
            case OPTION_FILE1:
            case OPTION_FILE2:
                emptyCount = filesel_UsedFileCount();
                if (pressedInput & (L_JPAD | R_JPAD)) {
                    filesel_WinMesSet(4, 0x2A00);
                    filesel_AnimReset(selectedOption);
                    cursorIndex = selectedOption + 1;
                    if (pressedInput & L_JPAD) {
                        cursorIndex = selectedOption - 1;
                        // if less than 0, wrap index back around to file index 2
                        if (cursorIndex < 0) {
                            cursorIndex = OPTION_FILE2;
                        }
                    } else {
                        cursorIndex = CLAMP_BELOW(cursorIndex, OPTION_FILES_END);
                    }
                } else if (pressedInput & (U_JPAD | D_JPAD)) {
                    if (pressedInput & U_JPAD) {
                        cursorIndex = OPTION_COPY;
                        if ((emptyCount - 1) < (OPTION_FILES_END - 1)) {
                            filesel_WinMesSet(4, 0x2A01);
                        } else {
                            filesel_WinMesSet(4, 0x2A03);
                        }
                        filesel_AnimReset(selectedOption);
                    } else {
                        if (filesel_Files[cursorIndex].valid == unkValue) {
                            cursorIndex = selectedOption + OPTION_FILES_NAME_BEGIN;
                            filesel_AnimReset(selectedOption);
                        }
                    }
                }
                break;
            case OPTION_COPY:
                emptyCount = filesel_UsedFileCount();
                if (pressedInput & (L_JPAD | R_JPAD)) {
                    if (emptyCount == 0) {
                        filesel_WinMesSet(4, 0x2A13);
                    } else {
                        filesel_WinMesSet(4, 0x2A07);
                    }
                    cursorIndex = OPTION_ERASE;
                }
                if (pressedInput & D_JPAD) {
                    cursorIndex = OPTION_FILE1;
                    filesel_WinMesSet(4, 0x2A00);
                }
                break;
            case OPTION_ERASE:
                emptyCount = filesel_UsedFileCount();
                if (pressedInput & (L_JPAD | R_JPAD)) {
                    cursorIndex = OPTION_FILES_END;
                    if ((emptyCount - 1) < 2) {
                        filesel_WinMesSet(4, 0x2A01);
                    } else {
                        filesel_WinMesSet(4, 0x2A03);
                    }
                }
                if (pressedInput & D_JPAD) {
                    cursorIndex = 2;
                    filesel_WinMesSet(4, 0x2A00);
                }
                break;
            case OPTION_FILE0_NAME:
            case OPTION_FILE1_NAME:
            case OPTION_FILE2_NAME:
                filesel_WinMesSet(4, 0x2A11);
                if (pressedInput & L_JPAD) {
                    cursorIndex = selectedOption;
                    do {
                        cursorIndex -= 1;
                        if (cursorIndex < OPTION_FILES_NAME_BEGIN) {
                            cursorIndex = 7;
                        }
                    } while (filesel_Files[cursorIndex - OPTION_FILES_NAME_BEGIN].valid != unkValue);
                } else {
                    if (pressedInput & R_JPAD) {
                        cursorIndex = selectedOption;
                        do {
                            // if cursor goes over max, wrap around back to file 0 name
                            if (++cursorIndex > OPTION_MAX) {
                                cursorIndex = OPTION_FILE0_NAME;
                            }
                        } while (filesel_Files[cursorIndex - OPTION_FILES_NAME_BEGIN].valid != unkValue);
                    }
                }
                if (pressedInput & U_JPAD) {
                    cursorIndex = selectedOption - OPTION_FILES_NAME_BEGIN;
                    filesel_WinMesSet(4, 0x2A00);
                }
                break;
        }

    checkIfCursorIndexChanged:
        if (selectedOption != cursorIndex) {
            // animate cursor to new position
            filesel_CursorMove(18, cursorIndex);
            selectedOption = cursorIndex;

            if (selectedOption < OPTION_FILES_END) {
                filesel_AnimPulseStart(selectedOption);
            }
        }
        filesel_CursorPosSet(18, selectedOption);

        animTimerAdjusted = (animTimer < 0) ? animTimer + 7 : animTimer;
        animTimerAdjusted = (animTimerAdjusted >> 3);
        filesel_CursorStub(18, -animTimerAdjusted);

        animTimer = (animTimer < 20) ? animTimer + 1 : 0;

        HuPrcVSleep();
    }
    return selectedOption;
}

// Ask for and store the name of a new file
s32 filesel_NameAsk(s32 fileNo) {
    u8 buf[32]; // TODO: figure out correct type of this
    s32 result;

    bzero(&buf, sizeof(buf));
    filesel_FileNameSet(fileNo, buf);
    HuPrcSleep(3);
    filesel_WinMesSet(4, 0x2A11);
    result = filesel_NameEntryRun(fileNo);
    HuPrcSleep(3);
    return result;
}

// Run the name entry for a file that already has a name.
s32 filesel_NameChange(s32 fileNo) {
    s32 result;

    HuPrcSleep(3);
    result = filesel_NameEntryRun(fileNo);
    HuPrcSleep(3);
    return result;
}

// Let the player pick one of the three files among the ones enabled (f0 to f2). Returns it, or
// -1 on B.
s32 filesel_ChoiceMenu(s32 cur, s32 f0, s32 f1, s32 f2) {
    s32 flags[3];
    s32 btn;
    s32 pad;
    s32 timer;

    timer = 0;
    flags[0] = f0;
    flags[1] = f1;
    flags[2] = f2;
    filesel_CursorMove(0x12, cur);
    while (TRUE) {
        HuPrcVSleep();
        filesel_CursorPosSet(0x12, cur);
        filesel_CursorStub(0x12, -(timer / 8));
        timer = (timer < 20) ? timer + 1 : 0;
        btn = D_800D1244_main;
        pad = filesel_StickButtonsGet(0);
        if (pad != -1) {
            btn |= pad;
        }
        if (D_800D5558_main[0] & 0x4000) {
            return -1;
        }
        if (D_800D5558_main[0] & 0x8000) {
            HuAudFXPlay(3);
            if (flags[cur] == 1) {
                break;
            }
        } else if (btn & 0x200) {
            do {
                if (--cur < 0) {
                    cur = 2;
                }
            } while (flags[cur] != 1);
            filesel_CursorMove(0x12, cur);
        } else if (btn & 0x100) {
            do {
                if (++cur >= 3) {
                    cur = 0;
                }
            } while (flags[cur] != 1);
            filesel_CursorMove(0x12, cur);
        }
    }
    return cur;
}

void SLBoxCopy(s16, s16);

// Copy a used file onto another, empty one.
void filesel_CopyRun(void) {
    f32 srcPos[3];
    f32 dstPos[3];
    u8 name[32];
    s32 i;
    s32 src;
    s32 dst;
    s32 alpha;
    s16 model;
    s32 n;
    s32 err;

    err = 0;
    n = filesel_UsedFileCount();
    if (n <= 0) {
        filesel_WinMesSet(4, 0x2A03);
        err = 1;
    } else if (n >= 3) {
        filesel_WinMesSet(4, 0x2A04);
        err = 1;
    }
    if (err) {
        filesel_ButtonsBankSet();
        filesel_TitleSprKill();
        filesel_TitleSprCreate(0);
        return;
    }
    filesel_SprBankSet(2, 2, 0);
    filesel_TitleSprKill();
    filesel_TitleSprCreate(2);
    for (i = 0; i < 3; i++) {
        if (filesel_Files[i].valid == 0x91) {
            break;
        }
    }
    src = i;
    filesel_WinMesSet(4, 0x2A02);
    src = filesel_ChoiceMenu(src, filesel_Files[0].valid == 0x91, filesel_Files[1].valid == 0x91, filesel_Files[2].valid == 0x91);
    if (src >= 0) {
        switch (src) {
            case 0:
                filesel_WinMesInsert(4, 0, (s32)filesel_NumStr1);
                break;
            case 1:
                filesel_WinMesInsert(4, 0, (s32)filesel_NumStr2);
                break;
            case 2:
                filesel_WinMesInsert(4, 0, (s32)filesel_NumStr3);
                break;
        }
        for (i = 0; i < 3; i++) {
            if (filesel_Files[i].valid != 0x91) {
                break;
            }
        }
        filesel_WinMesSet(4, 0x2A05);
        dst = filesel_ChoiceMenu(i, src != 0 && filesel_Files[0].valid != 0x91, src != 1 && filesel_Files[1].valid != 0x91, src != 2 && filesel_Files[2].valid != 0x91);
        if (dst >= 0) {
            filesel_WinDispOn(4);
            filesel_WinPosSet(4, 160.0f, 208.0f);
            filesel_WinMesSet(4, 0x2A16);
            HuPrcSleep(3);
            SLBoxCopy(src, dst);
            SLCurBoxNoSet(dst);
            SLLoadCommon();
            filesel_FileInfoRead(dst);
            HuPrcSleep(3);
            filesel_FileLabelDispOff(dst);
            HuPrcSleep(3);
            filesel_ModelAttrSet(src, 0);
            filesel_ModelMotionTimeSet(src, 0);
            HuAudFXPlay(0x2F6);
            filesel_ModelMotionWait(src);
            filesel_ModelPosGet(src, &srcPos[0], &srcPos[1], &srcPos[2]);
            filesel_ModelPosGet(dst, &dstPos[0], &dstPos[1], &dstPos[2]);
            filesel_ModelCreate(6, 0x1F002B, 0x6A9);
            filesel_ModelPosSet(6, dstPos[0], dstPos[1], dstPos[2]);
            filesel_ModelScaleSet(6, 0.8f, 0.8f, 0.8f);
            filesel_ModelDispOff(6);
            filesel_ModelKill(dst);
            filesel_ModelDispOn(dst + 3);
            filesel_ModelCreate(dst, 0x1F002A, 0x6A9);
            filesel_ModelPosSet(dst, srcPos[0], srcPos[1], srcPos[2]);
            filesel_ModelScaleSet(dst, 0.8f, 0.8f, 0.8f);
            filesel_ModelMotionTimeSet(dst, 0);
            filesel_ModelAttrSet(dst, 1);
            filesel_ModelDispOn(dst);
            model = filesel_ModelIdGet(6);
            Hu3DModelColorChangeInit(model);
            for (i = 0, alpha = 0xFF; i < 16; i++) {
                Hu3DModelTPLvlSet(model, alpha);
                alpha -= 16;
                HuPrcVSleep();
            }
            filesel_ModelDispOn(6);
            filesel_ModelKill(6);
            filesel_ModelDispOff(dst);
            filesel_ModelDispOff(dst + 3);
            filesel_AnimHopStart(src, dst, 16);
            HuPrcSleep(16);
            filesel_ModelAttrSet(src, 4);
            HuAudFXPlay(0x2F7);
            filesel_ModelMotionWait(src);
            HuPrcSleep(3);
            filesel_FileNameGet(dst, name);
            filesel_SprFree(dst + 13);
            filesel_FileMarkPosSet(dst, 1);
            filesel_WinMesSet(dst + 1, (u32)name);
            filesel_FileLabelDispOn(dst);
            filesel_ButtonsBankSet();
            filesel_WinMesSet(4, 0x2A06);
            filesel_TitleSprKill();
            filesel_TitleSprCreate(0);
            return;
        }
    }
    filesel_CursorMove(0x12, 3);
    filesel_ButtonsBankSet();
    filesel_TitleSprKill();
    filesel_TitleSprCreate(0);
    n = filesel_UsedFileCount();
    if (n - 1U < 3) {
        filesel_WinMesSet(4, 0x2A01);
    } else {
        filesel_WinMesSet(4, 0x2A03);
    }
}

const char filesel_NumStr1[] = "1";

const char filesel_NumStr2[] = "2";

const char filesel_NumStr3[] = "3";

// Let the player pick a used file and erase it, after asking twice.
void filesel_EraseRun(void) {
    s32 cur;
    s32 new;
    s32 btn;
    s32 timer;
    s32 i;
    s32 pad;
    s16 box;
    s16 *win;

    timer = 0;
    filesel_SprBankSet(3, 2, 0);
    filesel_TitleSprKill();
    filesel_TitleSprCreate(3);
    for (i = 0; i < 3; i++) {
        cur = i;
        if (filesel_Files[cur].valid == 0x91) {
            break;
        }
    }
    if (i == 3) {
        filesel_ButtonsBankSet();
        filesel_TitleSprKill();
        filesel_TitleSprCreate(0);
        filesel_WinMesSet(4, 0x2A13);
        return;
    }
    filesel_WinMesSet(4, 0x2A08);
    new = cur;
    filesel_CursorMove(0x12, cur);
    while (TRUE) {
        HuPrcVSleep();
        filesel_CursorPosSet(0x12, cur);
        filesel_CursorStub(0x12, -(timer / 8));
        timer = (timer < 20) ? timer + 1 : 0;
        btn = D_800D1244_main;
        pad = filesel_StickButtonsGet(0);
        if (pad != -1) {
            btn |= pad;
        }
        if (D_800D5558_main[0] & 0x8000) {
            if (filesel_Files[cur].valid == 0x91) {
                HuAudFXPlay(3);
                filesel_SprDispOffExec(0x12);
                HuPrcSleep(3);
                if (cur == 0) {
                    filesel_WinMesInsert(4, 0, filesel_NumStr1);
                } else if (cur == 1) {
                    filesel_WinMesInsert(4, 0, filesel_NumStr2);
                } else if (cur == 2) {
                    filesel_WinMesInsert(4, 0, filesel_NumStr3);
                }
                filesel_WinMesInsert(4, 1, "0");
                filesel_WinMesInsert(4, 2, "0");
                filesel_WinMesInsert(4, 3, "0");
                win = &filesel_NameWin;
                HuWinAttrChange(*win, 0x11, 0);
                HuWinPadMaskSet(*win, 1);
                filesel_WinMesSet(4, 0x2A09);
                while (HuWinStatGet(filesel_NameWin)) {
                    HuPrcVSleep();
                }
                if (((s32(*)(s32, s16, s32))filesel_WinChoiceGet)(4, 1, 0) == 0) {
                    filesel_WinMesSet(4, 0x2A0A);
                    while (HuWinStatGet(filesel_NameWin)) {
                        HuPrcVSleep();
                    }
                    if (((s32(*)(s32, s16, s32))filesel_WinChoiceGet)(4, 1, 0) == 0) {
                        filesel_WinMesSet(4, 0x2A17);
                        HuPrcSleep(3);
                        SLCurBoxNoSet(cur);
                        filesel_Files[cur].valid = 0;
                        GwCommon.unk_00 = 0;
                        SLSaveCommon(1);
                        filesel_SprDispOffExec(0x12);
                        box = filesel_ModelIdGet(cur);
                        filesel_WinDispOff(4);
                        filesel_FileLabelDispOff(cur);
                        filesel_ModelDispOn(cur + 3);
                        filesel_ModelCreate(cur, 0x1F0029, 0x6A9);
                        switch (cur) {
                            case 0:
                                filesel_ModelPosSet(0, -400.0f, 0.0f, 0.0f);
                                break;
                            case 1:
                                filesel_ModelPosSet(1, 0.0f, 0.0f, 0.0f);
                                break;
                            case 2:
                                filesel_ModelPosSet(2, 400.0f, 0.0f, 0.0f);
                                break;
                        }
                        filesel_ModelScaleSet(cur, 0.6f, 0.6f, 0.6f);
                        filesel_ModelScaleSet(cur + 3, 0.6f, 0.6f, 0.6f);
                        filesel_ModelMotionTimeSet(cur, 0);
                        filesel_ModelAttrSet(cur, 1);
                        filesel_ModelDispOff(cur);
                        filesel_ModelDispOff(cur + 3);
                        RepeatVibrator(0, 30, 0, 30);
                        filesel_AnimWobbleStart(cur);
                        HuAudFXPlay(0x2F8);
                        filesel_FileEraseAnim(box);
                        filesel_SprFree(cur + 13);
                        filesel_FileMarkPosSet(cur, 0);
                        filesel_FileNameSet(cur, filesel_EmptyName);
                        filesel_WinMesSet(cur + 1, filesel_EmptyName);
                        HuPrcSleep(3);
                        filesel_ModelDispOff(cur);
                        filesel_ModelDispOff(cur + 3);
                        filesel_ModelScaleSet(cur, 0.8f, 0.8f, 0.8f);
                        filesel_ModelScaleSet(cur + 3, 0.8f, 0.8f, 0.8f);
                        HuPrcSleep(16);
                        filesel_FileLabelDispOn(cur);
                        HuWinAttrChange(filesel_NameWin, -1, 0x11);
                        filesel_WinMesSet(4, 0x2A0B);
                        filesel_WinDispOn(4);
                        filesel_SprDispOnExec(0x12);
                        break;
                    }
                }
                HuWinAttrChange(filesel_NameWin, -1, 0x11);
                filesel_WinMesSet(4, 0x2A08);
                break;
            }
        } else if (D_800D5558_main[0] & 0x4000) {
            if (filesel_UsedFileCount() == 0) {
                filesel_WinMesSet(4, 0x2A04);
            } else {
                filesel_WinMesSet(4, 0x2A07);
            }
            break;
        }
        if (cur < 3)
            if (cur >= 0) {
                if (btn & 0x200) {
                    new = cur;
                    do {
                        if (--new < 0) {
                            new = 2;
                        }
                    } while (filesel_Files[new].valid != 0x91);
                } else if (btn & 0x100) {
                    new = cur;
                    do {
                        if (++new >= 3) {
                            new = 0;
                        }
                    } while (filesel_Files[new].valid != 0x91);
                }
            }
        if (cur != new) {
            filesel_CursorMove(0x12, new);
            cur = new;
        }
    }
    filesel_SprDispOnExec(0x12);
    filesel_CursorMove(0x12, 4);
    filesel_ButtonsBankSet();
    filesel_TitleSprKill();
    filesel_TitleSprCreate(0);
}

// Create the model and name of one file slot
void filesel_FileModelCreate(s32 index, f32 x, f32 y, f32 z) {
    s32 obj = index;
    s32 name = index + 3;

    if (filesel_Files[index].valid != 0x91) {
        filesel_ModelCreate(obj, 0x1F0029, 0x6A9);
    } else {
        filesel_ModelCreate(obj, 0x1F002A, 0x6A9);
    }
    filesel_ModelPosSet(obj, x, y, z);
    filesel_ModelScaleSet(obj, 0.8f, 0.8f, 0.8f);
    filesel_ModelMotionTimeSet(obj, 0);
    filesel_ModelAttrSet(obj, 1);
    filesel_ModelDispOn(obj);
    filesel_ModelCreate(name, filesel_FileModelFiles[index], 0x6A9);
    filesel_ModelPosSet(name, x, y, z);
    filesel_ModelScaleSet(name, 0.8f, 0.8f, 0.8f);
    filesel_ModelMotionTimeSet(name, 0);
    filesel_ModelAttrSet(name, 1);
    filesel_ModelDispOn(name);
}

extern f32 D_800A0A7C_main;

// Animation of a file model going away
void filesel_FileEraseAnim(s16 model) {
    f32 t;
    f32 rot;
    f32 scale;

    Hu3DModelObjAllAttrChange(model, 0x22000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    HuPrcVSleep();
    t = 0.0f;
    rot = 0.0f;
    scale = 1.0f;
    while (TRUE) {
        if (t > 1.0f) {
            break;
        }
        D_800A0A7C_main = rot;
        Hu3DModelExplodeSet(model, t, scale, 2);
        rot += 46.0f;
        if (rot > 360.0f) {
            rot -= 360.0f;
        }
        t += 0.1f;
        scale += ((10.0f - scale) / 67.0f) * 4.0f;
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelKill(model);
    HuPrcSleep(3);
}

// Move the marker along the name entry
void filesel_LengthMarkPosSet(s32 index) {
    if (index >= 6) {
        index = 5;
    }
    filesel_SprPosSet(0x13, index * 10 + 0x68, 0x3D);
}

const char filesel_EmptyName[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

// Get the screen position of a cursor for a menu entry
void filesel_CursorPosGet(s32 unused, u32 idx, s32 *outX, s32 *outY) {
    Vec pos;
    Vec2f screen;
    s32 x;
    s32 y;

    x = filesel_CursorPosTbl[idx][0];
    y = filesel_CursorPosTbl[idx][1];
    switch (idx) {
        case 0:
        case 1:
        case 2:
            filesel_ModelPosGet(idx, &pos.x, &pos.y, &pos.z);
            pos.x += 30.0f;
            pos.y += 300.0f;
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x;
            y = screen.y;
            break;
        case 3:
        case 4:
            x = filesel_CursorPosTbl[idx][0];
            y = filesel_CursorPosTbl[idx][1];
            break;
        case 5:
            HuVecCopyXYZ(&pos, -400.0f, 0.0f, 0.0f);
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x + 31.0f;
            y = 0xA8;
            break;
        case 6:
            HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x + 31.0f;
            y = 0xA8;
            break;
        case 7:
            HuVecCopyXYZ(&pos, 400.0f, 0.0f, 0.0f);
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x + 31.0f;
            y = 0xA8;
            break;
    }
    *outX = x;
    *outY = y;
}

// Put a cursor on a menu entry
void filesel_CursorPosSet(s32 slot, u32 item) {
    s32 x;
    s32 y;

    filesel_CursorPosGet(slot, item, &x, &y);
    filesel_SprPosSet(slot, x, y);
}

// Does nothing
void filesel_CursorStub(s32 slot, u32 item) {
}

// Slide a cursor to a menu entry
void filesel_CursorMove(s32 obj, u32 idx) {
    s32 tx;
    s32 ty;
    s32 sx;
    s32 sy;
    f32 t;
    s32 i;

    filesel_CursorPosGet(obj, idx, &tx, &ty);
    filesel_SprPosGet(obj, &sx, &sy);
    for (i = 0; i < 5; i++) {
        t = i * 0.25f;
        filesel_SprPosSet(obj, sx + t * (tx - sx), sy + t * (ty - sy));
        HuPrcVSleep();
    }
    filesel_SprPosSet(obj, tx, ty);
}

// Run the name entry screen
s32 filesel_NameEntryRun(s32 fileNo) {
    Vec2f pos = { 39.0f, 95.0f };
    u8 buf[0x20];
    s16 win;
    s32 ret;

    filesel_SprLoadCreate(4, 0x1F0015);
    filesel_SprPriSet(4, 5);
    filesel_SprPosSet(4, 0xA0, 0x98);
    filesel_SprDispOnExec(4);
    filesel_SprLoadCreate(5, 0x1F0016);
    filesel_SprPriSet(5, 5);
    filesel_SprPosSet(5, 0xA0, 0x98);
    filesel_SprDispOffExec(5);
    filesel_SprLoadCreate(6, 0x1F0017);
    filesel_SprPriSet(6, 5);
    filesel_SprPosSet(6, 0xA0, 0x98);
    filesel_SprDispOffExec(6);
    filesel_SprLoadCreate(7, 0x1F0010);
    filesel_SprPriSet(7, 4);
    filesel_SprPosSet(7, pos.x + 14.0f + 16.0f, pos.y + 89.0f + 7.0f);
    filesel_SprDispOffExec(7);
    filesel_SprLoadCreate(8, 0x1F0011);
    filesel_SprPriSet(8, 4);
    filesel_SprPosSet(8, pos.x + 56.0f + 16.0f, pos.y + 89.0f + 7.0f);
    filesel_SprDispOffExec(8);
    filesel_SprLoadCreate(9, 0x1F0012);
    filesel_SprPriSet(9, 4);
    filesel_SprPosSet(9, pos.x + 98.0f + 25.0f, pos.y + 89.0f + 7.0f);
    filesel_SprDispOffExec(9);
    filesel_SprLoadCreate(10, 0x1F0013);
    filesel_SprPriSet(10, 4);
    filesel_SprPosSet(10, pos.x + 168.0f + 7.0f, pos.y + 89.0f + 7.0f);
    filesel_SprDispOffExec(10);
    filesel_SprLoadCreate(11, 0x1F0014);
    filesel_SprPriSet(11, 4);
    filesel_SprPosSet(11, pos.x + 202.0f + 13.0f, pos.y + 89.0f + 7.0f);
    filesel_SprDispOffExec(11);
    filesel_SprLoadCreate(0x11, 0x1F001A);
    filesel_SprPriSet(0x11, 5);
    filesel_SprPosSet(0x11, 0xA0, 0x71);
    filesel_SprDispOffExec(0x11);
    filesel_SprLoadCreate(0x13, 0x1F001B);
    filesel_SprPriSet(0x13, 0);
    filesel_SprScaleSet(0x13, 1.0f, 1.0f);
    filesel_SprPosSet(0x13, 0xA0, 0x71);
    filesel_SprDispOffExec(0x13);
    filesel_SprLoadCreate(0x30, 0x1F0023);
    filesel_SprPriSet(0x30, 4);
    filesel_SprPosSet(0x30, pos.x + 14.0f + 20.0f - 4.0f, pos.y + 89.0f + 10.0f - 3.0f);
    filesel_SprDispOffExec(0x30);
    filesel_SprLoadCreate(0x31, 0x1F0023);
    filesel_SprPriSet(0x31, 4);
    filesel_SprPosSet(0x31, pos.x + 56.0f + 20.0f - 4.0f, pos.y + 89.0f + 10.0f - 3.0f);
    filesel_SprDispOffExec(0x31);
    filesel_SprLoadCreate(0x32, 0x1F0024);
    filesel_SprPriSet(0x32, 4);
    filesel_SprPosSet(0x32, pos.x + 98.0f + 28.0f - 3.0f, pos.y + 89.0f + 10.0f - 3.0f);
    filesel_SprDispOffExec(0x32);
    filesel_SprLoadCreate(0x33, 0x1F0025);
    filesel_SprPriSet(0x33, 4);
    filesel_SprPosSet(0x33, pos.x + 168.0f + 10.0f - 3.0f, pos.y + 89.0f + 10.0f - 3.0f);
    filesel_SprDispOffExec(0x33);
    filesel_SprLoadCreate(0x34, 0x1F0026);
    filesel_SprPriSet(0x34, 4);
    filesel_SprPosSet(0x34, pos.x + 202.0f + 16.0f - 3.0f, pos.y + 89.0f + 10.0f - 3.0f);
    filesel_SprDispOffExec(0x34);
    filesel_NameChangedF = 0;
    bzero(buf, 0x20);
    filesel_FileNameGet(fileNo, buf);
    filesel_WinCreate(10, (u32)buf, 0x68, 0x2E, 0x3E, 0x14, 2);
    win = filesel_WinIdGet(10);
    HuWinAttrChange(win, 0x80000, 0x80000);
    HuWinBGColSet(win, 0x80, 0x80, 0x80);
    HuWinMesColSet(win, 7);
    filesel_SprLoadCreate(0x10, 0x1F0020);
    filesel_SprScaleSet(0x10, 1.0f, 1.0f);
    filesel_SprTPLvlSet(0x10, 0x100);
    filesel_SprPosSet(0x10, 0x87, 0x38);
    filesel_WinMesSet(10, (u32)buf);
    filesel_WinScaleSet(10, 1.0f, 1.0f);
    filesel_NameSave(buf);
    ret = filesel_NameEntryLoop(fileNo);
    if (ret != 0) {
        filesel_NameRestore(buf);
        if (buf[0] == 0 && buf[1] == 0) {
            ret = 0;
        } else {
            filesel_FileNameSet(fileNo, buf);
            filesel_WinMesSet(fileNo + 1, (u32)buf);
        }
    }
    filesel_SprDispOffExecB(0x13);
    filesel_WinDispOff(10);
    filesel_SprDispOffExecB(4);
    filesel_SprDispOffExecB(5);
    filesel_SprDispOffExecB(6);
    filesel_SprDispOffExecB(7);
    filesel_SprDispOffExecB(0x30);
    filesel_SprDispOffExecB(8);
    filesel_SprDispOffExecB(9);
    filesel_SprDispOffExecB(10);
    filesel_SprDispOffExecB(11);
    filesel_SprDispOffExecB(0x11);
    filesel_SprDispOffExecB(0x13);
    filesel_SprDispOffExecB(0x30);
    filesel_SprDispOffExecB(0x31);
    filesel_SprDispOffExecB(0x32);
    filesel_SprDispOffExecB(0x33);
    filesel_SprDispOffExecB(0x34);
    filesel_WinKill(10);
    filesel_SprFree(0x10);
    HuPrcSleep(3);
    filesel_SprFree(4);
    filesel_SprFree(5);
    filesel_SprFree(6);
    filesel_SprFree(7);
    filesel_SprFree(8);
    filesel_SprFree(9);
    filesel_SprFree(10);
    filesel_SprFree(11);
    filesel_SprFree(0x11);
    filesel_SprFree(0x13);
    filesel_SprFree(0x30);
    filesel_SprFree(0x31);
    filesel_SprFree(0x32);
    filesel_SprFree(0x33);
    filesel_SprFree(0x34);
    return ret;
}

// Get a character code from the first character table
s32 filesel_CharGet(s32 table, s32 index) {
    s32 high = filesel_CharTblA[table][index][0] << 8;

    return filesel_CharTblA[table][index][1] | high;
}

// Get a character code from the second character table
s32 filesel_CharGetB(s32 table, s32 index) {
    s32 high = filesel_CharTblB[table][index][0] << 8;

    return filesel_CharTblB[table][index][1] | high;
}

// Get a character code from the third character table
s32 filesel_CharGetC(s32 index, s32 table) {
    s32 high = filesel_CharTblC[table][index][0] << 8;

    return filesel_CharTblC[table][index][1] | high;
}

// Keep a copy of the name being typed
void filesel_NameSave(u8 *src) {
    bzero(filesel_NameBackup, 0x20);
    bcopy(src, filesel_NameBackup, 0x20);
}

// Get back the kept copy of the name
void filesel_NameRestore(void *dst) {
    bzero(dst, 0x20);
    bcopy(filesel_NameBackup, dst, 0x20);
}

// Get the screen position of a key on the keyboard
s32 filesel_KeyPosGet(s32 kind, s32 col, s32 row, s16 *outX, s16 *outY) {
    s32 x;
    s32 y;

    x = 47;
    y = 103;
    switch (kind) {
        case 4:
        case 5:
            x += 5;
            y += 12;
            if (col >= 10) {
                x += 5;
            }
            if (col >= 11) {
                if (col < 15) {
                    x += (col - 10) * 2;
                } else {
                    x += 10;
                }
            }
            x += col * 12;
            y += row * 13;
            break;
        case 6:
            x += 42;
            y += 12;
            x += col * 12;
            y += row * 13;
            break;
        default:
            x = 0;
            y = 0;
            break;
    }
    *outX = x;
    *outY = y;
    return 0;
}

// Show the picture of one keyboard layout (sprite 4, 5 or 6) and hide the others. Only 6 is
// reached from the name entry here.
void filesel_KeyMarkShow(s32 selected) {
    if (selected != -1) {
        filesel_SprDispOnExec(selected);
    }
    if (selected != 4) {
        filesel_SprDispOffExec(4);
    }
    if (selected != 5) {
        filesel_SprDispOffExec(5);
    }
    if (selected != 6) {
        filesel_SprDispOffExec(6);
    }
}

// Highlight one of the buttons beside the keyboard (7 to 11) and no other.
void filesel_KeyMarkShowB(s32 sel) {
    if (sel != -1) {
        filesel_SprDispOnExec(sel);
    }
    if (sel != 7) {
        filesel_SprDispOffExec(7);
        filesel_SprDispOffExec(0x30);
    } else {
        filesel_SprDispOnExec(0x30);
    }
    if (sel != 8) {
        filesel_SprDispOffExec(8);
        filesel_SprDispOffExec(0x31);
    } else {
        filesel_SprDispOnExec(0x31);
    }
    if (sel != 9) {
        filesel_SprDispOffExec(9);
        filesel_SprDispOffExec(0x32);
    } else {
        filesel_SprDispOnExec(0x32);
    }
    if (sel != 10) {
        filesel_SprDispOffExec(10);
        filesel_SprDispOffExec(0x33);
    } else {
        filesel_SprDispOnExec(0x33);
    }
    if (sel != 11) {
        filesel_SprDispOffExec(11);
        filesel_SprDispOffExec(0x34);
    } else {
        filesel_SprDispOnExec(0x34);
    }
    filesel_KeyFrame = 0;
}


// Set the see-through level of the buttons. As written it always makes them solid.
void filesel_KeyboardFade(s32 sel) {
    s32 count = (filesel_Keyboard.fadeCnt < 0) ? -filesel_Keyboard.fadeCnt : filesel_Keyboard.fadeCnt;
    s32 fadeIn = filesel_Keyboard.fadeCnt >= 0;
    f32 rate;
    u8 alpha;

    count++;
    do {
        rate = 1.0f; // the do-while (probably a macro) stops gcc from folding the 1.0f into the code below
    } while (0);
    if (fadeIn) {
        alpha = rate * 255.0f;
    } else {
        alpha = (1.0f - rate) * 255.0f;
    }
    filesel_Keyboard.fadeCnt = count;
    if (fadeIn < 0) {
        filesel_Keyboard.fadeCnt = -count;
    }
    if (sel != -1) {
        filesel_SprTPLvlSet(sel, alpha);
    }
    if (sel != 7) {
        filesel_SprTPLvlSet(7, alpha);
    }
    if (sel != 8) {
        filesel_SprTPLvlSet(8, alpha);
    }
    if (sel != 9) {
        filesel_SprTPLvlSet(9, alpha);
    }
    if (sel != 10) {
        filesel_SprTPLvlSet(10, alpha);
    }
    if (sel != 11) {
        filesel_SprTPLvlSet(11, alpha);
    }
}

const u32 filesel_KeyRow00[] = { 0x82C18140, 0x817C8140, 0x81400000 };

const u32 filesel_KeyRow01[] = { 0x82E18140, 0x82E38140, 0x82E50000 };

const u32 filesel_KeyRow02[] = { 0x829F82A1, 0x82A382A5, 0x82A70000 };

const u32 filesel_KeyRow03[] = { 0x82CF82D2, 0x82D582D8, 0x82DB0000 };

const u32 filesel_KeyRow04[] = { 0x82CE82D1, 0x82D482D7, 0x82DA0000 };

const u32 filesel_KeyRow05[] = { 0x82BE82C0, 0x82C382C5, 0x82C70000 };

const u32 filesel_KeyRow06[] = { 0x82B482B6, 0x82B882BA, 0x82BC0000 };

const u32 filesel_KeyRow07[] = { 0x82AA82AC, 0x82AE82B0, 0x82B20000 };

const u32 filesel_KeyRow08[] = { 0x82ED8140, 0x82F08140, 0x82F10000 };

const u32 filesel_KeyRow09[] = { 0x82E782E8, 0x82E982EA, 0x82EB0000 };

const u32 filesel_KeyRow10[] = { 0x82E28140, 0x82E48140, 0x82E60000 };

const u32 filesel_KeyRow11[] = { 0x82DC82DD, 0x82DE82DF, 0x82E00000 };

const u32 filesel_KeyRow12[] = { 0x82CD82D0, 0x82D382D6, 0x82D90000 };

const u32 filesel_KeyRow13[] = { 0x82C882C9, 0x82CA82CB, 0x82CC0000 };

const u32 filesel_KeyRow14[] = { 0x82BD82BF, 0x82C282C4, 0x82C60000 };

const u32 filesel_KeyRow15[] = { 0x82B382B5, 0x82B782B9, 0x82BB0000 };

const u32 filesel_KeyRow16[] = { 0x82A982AB, 0x82AD82AF, 0x82B10000 };

const u32 filesel_KeyRow17[] = { 0x82A082A2, 0x82A482A6, 0x82A80000 };

const u32 filesel_KeyRow18[] = { 0x83628140, 0x817C8140, 0x81400000 };

const u32 filesel_KeyRow19[] = { 0x83838140, 0x83858140, 0x83870000 };

const u32 filesel_KeyRow20[] = { 0x83408342, 0x83448346, 0x83480000 };

const u32 filesel_KeyRow21[] = { 0x83708373, 0x83768379, 0x837C0000 };

const u32 filesel_KeyRow22[] = { 0x836F8372, 0x83758378, 0x837B0000 };

const u32 filesel_KeyRow23[] = { 0x835F8361, 0x83648366, 0x83680000 };

const u32 filesel_KeyRow24[] = { 0x83558357, 0x8359835B, 0x835D0000 };

const u32 filesel_KeyRow25[] = { 0x834B834D, 0x834F8351, 0x83530000 };

const u32 filesel_KeyRow26[] = { 0x838F8140, 0x83928140, 0x83930000 };

const u32 filesel_KeyRow27[] = { 0x8389838A, 0x838B838C, 0x838D0000 };

const u32 filesel_KeyRow28[] = { 0x83848140, 0x83868140, 0x83880000 };

const u32 filesel_KeyRow29[] = { 0x837D837E, 0x83808381, 0x83820000 };

const u32 filesel_KeyRow30[] = { 0x836E8371, 0x83748377, 0x837A0000 };

const u32 filesel_KeyRow31[] = { 0x8369836A, 0x836B836C, 0x836D0000 };

const u32 filesel_KeyRow32[] = { 0x835E8360, 0x83638365, 0x83670000 };

const u32 filesel_KeyRow33[] = { 0x83548356, 0x8358835A, 0x835C0000 };

const u32 filesel_KeyRow34[] = { 0x834A834C, 0x834E8350, 0x83520000 };

const u32 filesel_KeyRow35[] = { 0x83418343, 0x83458347, 0x83490000 };

const u32 filesel_KeyRow36[] = { 0x82508251, 0x82528253, 0x82548255, 0x82568257, 0x8258824F, 0x8144817C, 0x81400000 };

const u32 filesel_KeyRow37[] = { 0x828E828F, 0x82908291, 0x82928293, 0x82948295, 0x82968297, 0x82988299, 0x829A0000 };

const u32 filesel_KeyRow38[] = { 0x82818282, 0x82838284, 0x82858286, 0x82878288, 0x8289828A, 0x828B828C, 0x828D0000 };

const u32 filesel_KeyRow39[] = { 0x826D826E, 0x826F8270, 0x82718272, 0x82738274, 0x82758276, 0x82778278, 0x82790000 };

const u32 filesel_KeyRow40[] = { 0x82608261, 0x82628263, 0x82648265, 0x82668267, 0x82688269, 0x826A826B, 0x826C0000, 0 };

// Handle input on the buttons beside the keyboard. Button 10 deletes a character and 11 accepts
// the name; returns 11 on accept and -1 to back out.
s32 filesel_KeyModeUpdate(s32 btn) {
    s32 n;

    if (btn & 0x1000) {
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyCursorHide();
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        return 0;
    }
    if (D_800D5558_main[0] & 0x8000) {
        switch (filesel_Keyboard.next) {
            case 7:
            case 8:
                HuAudFXPlay(1);
                filesel_Keyboard.mode = 6;
                break;
            case 9:
                HuAudFXPlay(1);
                filesel_Keyboard.mode = 6;
                if (filesel_Keyboard.col >= 13) {
                    filesel_Keyboard.col = 12;
                }
                break;
            case 10:
                filesel_Keyboard.name[filesel_Keyboard.len] = 0;
                if (filesel_Keyboard.len > 0) {
                    HuAudFXPlay(0x2EF);
                    filesel_Keyboard.len--;
                } else {
                    HuAudFXPlay(5);
                }
                filesel_Keyboard.name[filesel_Keyboard.len] = 0;
                filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
                filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
                break;
            case 11:
                HuAudFXPlay(2);
                if ((((u16)filesel_Keyboard.name[0] << 8) | (u16)filesel_Keyboard.name[1]) & 0xFFFF) {
                    return 11;
                }
                bcopy(&filesel_Keyboard.name[16], filesel_Keyboard.name, 0x20);
                filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
                n = filesel_NameLengthGet((u8 *)filesel_Keyboard.name);
                filesel_Keyboard.name[n] = 0;
                filesel_Keyboard.len = n;
                filesel_LengthMarkPosSet(n + 1);
                break;
        }
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        filesel_KeyMarkShow(filesel_Keyboard.mode);
        return 0;
    }
    if (D_800D5558_main[0] & 0x4000) {
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        if (filesel_Keyboard.len > 0) {
            HuAudFXPlay(0x2EF);
            filesel_Keyboard.len--;
            filesel_Keyboard.name[filesel_Keyboard.len] = 0;
            filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
            filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
        } else {
            if (filesel_Keyboard.next == 11) {
                return -1;
            }
            HuAudFXPlay(1);
            filesel_Keyboard.next = 11;
            filesel_KeyCursorHide();
            filesel_KeyMarkShowB(filesel_Keyboard.next);
        }
        filesel_KeyMarkShow(filesel_Keyboard.mode);
        return 0;
    }
    if (btn & 0x800) {
        filesel_Keyboard.active = 0;
        filesel_KeyMarkShowB(-1);
        filesel_Keyboard.row = 4;
        filesel_KeyCursorShow();
        return 0;
    }
    if (btn & 0x400) {
        filesel_Keyboard.active = 0;
        filesel_KeyMarkShowB(-1);
        filesel_Keyboard.row = 0;
        filesel_KeyCursorShow();
        return 0;
    }
    if (btn & 0x200) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.next) {
            case 10:
                filesel_Keyboard.next = 11;
                break;
            case 11:
                filesel_Keyboard.next = 10;
                break;
        }
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        return 0;
    }
    if (btn & 0x100) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.next) {
            case 10:
                filesel_Keyboard.next = 11;
                break;
            case 11:
                filesel_Keyboard.next = 10;
                break;
        }
        filesel_KeyMarkShowB(filesel_Keyboard.next);
    } else if (btn & 0x2000) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 5:
                filesel_Keyboard.mode = 6;
                break;
            case 4:
                filesel_Keyboard.mode = 6;
                break;
            case 6:
                filesel_Keyboard.mode = 6;
                break;
        }
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    } else if (btn & 0x10) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 5:
                filesel_Keyboard.mode = 6;
                break;
            case 4:
                filesel_Keyboard.mode = 6;
                break;
            case 6:
                filesel_Keyboard.mode = 6;
                break;
        }
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    }
    return 0;
}

// Show the cursor on the current key
void filesel_KeyCursorShow(void) {
    s16 x;
    s16 y;

    filesel_KeyPosGet(filesel_KeyCursor.mode, filesel_KeyCursor.col, filesel_KeyCursor.row, &x, &y);
    filesel_SprPosSet(0x11, x, y);
    filesel_SprDispOnExec(0x11);
}

// Hide the key cursor
void filesel_KeyCursorHide(void) {
    filesel_SprDispOffExec(0x11);
}

/* FileselNameState moved above filesel_KeyModeUpdate */

// Handle input on the first keyboard layout. Nothing calls it here.
s32 filesel_KeyInputA(s32 btn) {
    s32 m;

    if (btn & 0x1000) {
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyCursorHide();
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        return 0;
    }
    if (btn & 0xF00) {
        filesel_KeyCursorShow();
        if (btn & 0x800) {
            if (--filesel_Keyboard.row < 0) {
                filesel_Keyboard.row = 0;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 7;
                filesel_KeyMarkShowB(7);
                filesel_KeyCursorHide();
                return 0;
            }
        } else if (btn & 0x400) {
            if (++filesel_Keyboard.row >= 5) {
                filesel_Keyboard.row = 4;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 7;
                filesel_KeyMarkShowB(7);
                filesel_KeyCursorHide();
                goto end;
            }
        } else if (btn & 0x200) {
            if (--filesel_Keyboard.col < 0) {
                filesel_Keyboard.col = 17;
            }
        } else if (btn & 0x100) {
            if (++filesel_Keyboard.col >= 18) {
                filesel_Keyboard.col = 0;
            }
        } else {
            return 0;
        }
        filesel_KeyCursorShow();
        return 0;
    }
    if (D_800D5558_main[0] & 0x8000) {
        if (filesel_Keyboard.len < 5) {
            HuAudFXPlay(0x2EE);
            filesel_Keyboard.name[filesel_Keyboard.len] = filesel_CharGet(filesel_Keyboard.col, filesel_Keyboard.row);
            filesel_Keyboard.len++;
            filesel_NameChangedF = 1;
        }
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
        filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
        if (filesel_Keyboard.len >= 5) {
            filesel_Keyboard.active = 1;
            filesel_Keyboard.next = 11;
            filesel_KeyMarkShowB(11);
            m = filesel_Keyboard.mode;
            goto done;
        }
        return 0;
    }
    if (D_800D5558_main[0] & 0x4000) {
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        if (filesel_Keyboard.len > 0) {
            HuAudFXPlay(0x2EF);
            filesel_Keyboard.len--;
            filesel_Keyboard.name[filesel_Keyboard.len] = 0;
            filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
            filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
            filesel_NameChangedF = 1;
            return 0;
        }
        HuAudFXPlay(1);
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyMarkShowB(11);
        m = filesel_Keyboard.mode;
    done:
        filesel_KeyMarkShow(m);
        filesel_KeyCursorHide();
        return 0;
    }
    if (btn & 0x2000) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 4:
                filesel_Keyboard.mode = 6;
                if (filesel_Keyboard.col >= 13) {
                    filesel_Keyboard.col = 12;
                }
                filesel_KeyCursorShow();
                break;
            case 5:
                filesel_Keyboard.mode = 4;
                break;
            case 6:
                filesel_Keyboard.mode = 5;
                break;
        }
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    } else if (btn & 0x10) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 5:
                filesel_Keyboard.mode = 6;
                if (filesel_Keyboard.col >= 13) {
                    filesel_Keyboard.col = 12;
                }
                filesel_KeyCursorShow();
                break;
            case 4:
                filesel_Keyboard.mode = 5;
                break;
            case 6:
                filesel_Keyboard.mode = 4;
                break;
        }
        filesel_KeyCursorShow();
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    }
end:
    return 0;
}

// Handle input on the second keyboard layout. Nothing calls it here.
s32 filesel_KeyInputB(s32 btn) {
    s32 m;

    if (btn & 0x1000) {
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyCursorHide();
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        return 0;
    }
    if (btn & 0xF00) {
        filesel_KeyCursorShow();
        if (btn & 0x800) {
            if (--filesel_Keyboard.row < 0) {
                filesel_Keyboard.row = 0;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 8;
                filesel_KeyMarkShowB(8);
                filesel_KeyCursorHide();
                return 0;
            }
        } else if (btn & 0x400) {
            if (++filesel_Keyboard.row >= 5) {
                filesel_Keyboard.row = 4;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 8;
                filesel_KeyMarkShowB(8);
                filesel_KeyCursorHide();
                goto end2;
            }
        } else if (btn & 0x200) {
            if (--filesel_Keyboard.col < 0) {
                filesel_Keyboard.col = 17;
            }
        } else if (btn & 0x100) {
            if (++filesel_Keyboard.col >= 18) {
                filesel_Keyboard.col = 0;
            }
        } else {
            return 0;
        }
        filesel_KeyCursorShow();
        return 0;
    }
    if (D_800D5558_main[0] & 0x8000) {
        if (filesel_Keyboard.len < 5) {
            HuAudFXPlay(0x2EE);
            filesel_Keyboard.name[filesel_Keyboard.len] = filesel_CharGetB(filesel_Keyboard.col, filesel_Keyboard.row);
            filesel_Keyboard.len++;
            filesel_NameChangedF = 1;
        }
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
        filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
        if (filesel_Keyboard.len >= 5) {
            filesel_Keyboard.active = 1;
            filesel_Keyboard.next = 11;
            filesel_KeyMarkShowB(11);
            m = filesel_Keyboard.mode;
            goto done;
        }
        return 0;
    }
    if (D_800D5558_main[0] & 0x4000) {
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        if (filesel_Keyboard.len > 0) {
            HuAudFXPlay(0x2EF);
            filesel_Keyboard.len--;
            filesel_Keyboard.name[filesel_Keyboard.len] = 0;
            filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
            filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
            filesel_NameChangedF = 1;
            return 0;
        }
        HuAudFXPlay(1);
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyMarkShowB(11);
        m = filesel_Keyboard.mode;
    done:
        filesel_KeyMarkShow(m);
        filesel_KeyCursorHide();
        return 0;
    }
    if (btn & 0x2000) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 4:
                filesel_Keyboard.mode = 6;
                if (filesel_Keyboard.col >= 13) {
                    filesel_Keyboard.col = 12;
                }
                filesel_KeyCursorShow();
                break;
            case 5:
                filesel_Keyboard.mode = 4;
                break;
            case 6:
                filesel_Keyboard.mode = 5;
                break;
        }
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    } else if (btn & 0x10) {
        HuAudFXPlay(1);
        switch (filesel_Keyboard.mode) {
            case 5:
                filesel_Keyboard.mode = 6;
                if (filesel_Keyboard.col >= 13) {
                    filesel_Keyboard.col = 12;
                }
                filesel_KeyCursorShow();
                break;
            case 4:
                filesel_Keyboard.mode = 5;
                break;
            case 6:
                filesel_Keyboard.mode = 4;
                break;
        }
        filesel_KeyCursorShow();
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    }
end2:
    return 0;
}

// Handle input on the third keyboard layout, the one the name entry uses.
s32 filesel_KeyInputC(s32 btn) {
    s32 m;

    if (btn & 0x1000) {
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyCursorHide();
        filesel_KeyMarkShowB(filesel_Keyboard.next);
        return 0;
    }
    if (btn & 0xF00) {
        filesel_KeyCursorShow();
        if (btn & 0x800) {
            if (--filesel_Keyboard.row < 0) {
                filesel_Keyboard.row = 0;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 10;
                filesel_KeyMarkShowB(10);
                filesel_KeyCursorHide();
                return 0;
            }
        } else if (btn & 0x400) {
            if (++filesel_Keyboard.row >= 5) {
                filesel_Keyboard.row = 4;
                filesel_Keyboard.active = 1;
                filesel_Keyboard.next = 10;
                filesel_KeyMarkShowB(10);
                filesel_KeyCursorHide();
                goto end3;
            }
        } else if (btn & 0x200) {
            if (--filesel_Keyboard.col < 0) {
                filesel_Keyboard.col = 12;
            }
        } else if (btn & 0x100) {
            if (++filesel_Keyboard.col >= 13) {
                filesel_Keyboard.col = 0;
            }
        } else {
            return 0;
        }
        filesel_KeyCursorShow();
        return 0;
    }
    if (D_800D5558_main[0] & 0x8000) {
        if (filesel_Keyboard.len < 5) {
            HuAudFXPlay(0x2EE);
            filesel_Keyboard.name[filesel_Keyboard.len] = filesel_CharGetC(filesel_Keyboard.col, filesel_Keyboard.row);
            filesel_Keyboard.len++;
            filesel_NameChangedF = 1;
        }
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
        filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
        if (filesel_Keyboard.len >= 5) {
            filesel_Keyboard.active = 1;
            filesel_Keyboard.next = 11;
            filesel_KeyMarkShowB(11);
            m = filesel_Keyboard.mode;
            goto done;
        }
        return 0;
    }
    if (D_800D5558_main[0] & 0x4000) {
        filesel_Keyboard.name[filesel_Keyboard.len] = 0;
        if (filesel_Keyboard.len > 0) {
            HuAudFXPlay(0x2EF);
            filesel_Keyboard.len--;
            filesel_Keyboard.name[filesel_Keyboard.len] = 0;
            filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
            filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
            filesel_NameChangedF = 1;
            return 0;
        }
        HuAudFXPlay(1);
        filesel_Keyboard.active = 1;
        filesel_Keyboard.next = 11;
        filesel_KeyMarkShowB(11);
        m = filesel_Keyboard.mode;
    done:
        filesel_KeyMarkShow(m);
        filesel_KeyCursorHide();
        return 0;
    }
    if (btn & 0x2000) {
        filesel_KeyCursorShow();
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    } else if (btn & 0x10) {
        filesel_KeyCursorShow();
        filesel_KeyMarkShow(filesel_Keyboard.mode);
    }
end3:
    return 0;
}

const u8 filesel_NameMario[] = "\x82\x6C\x82\x81\x82\x92\x82\x89\x82\x8F\0\0";
const u8 filesel_NameLuigi[] = "\x82\x6B\x82\x95\x82\x89\x82\x87\x82\x89\0\0";
const u8 filesel_NamePeach[] = "\x82\x6F\x82\x85\x82\x81\x82\x83\x82\x88\0\0";
const u8 filesel_NameYoshi[] = "\x82\x78\x82\x8F\x82\x93\x82\x88\x82\x89\0\0";
const u8 filesel_NameWario[] = "\x82\x76\x82\x81\x82\x92\x82\x89\x82\x8F\0\0";
const u8 filesel_NameDK[] = "\x82\x63\x81\x40\x82\x6A\0\0";

// Run the keyboard until the name is accepted (returns 1) or the player backs out (returns -1).
// Accepting an empty name fills in one of a few character names.
s32 filesel_NameEntryLoop(s32 slot) {
    s32 rnd;
    s32 prev;
    s32 prevMode;
    s32 btn;
    s32 len;
    s32 first;

    len = filesel_NameLengthGet((u8 *)filesel_Keyboard.name);
    first = filesel_Keyboard.name[0]; // never used, but the read is needed to match
    filesel_Keyboard.mode = 6;
    filesel_Keyboard.active = 1;
    filesel_Keyboard.next = 11;
    filesel_Keyboard.col = 0;
    filesel_Keyboard.row = 0;
    filesel_Keyboard.fadeCnt = 0;
    filesel_Keyboard.len = len;
    rnd = (rand8() << 8) | rand8();
    switch (rnd % 6) {
        case 1:
            bcopy(filesel_NameLuigi, &filesel_Keyboard.name[16], 0x12);
            break;
        case 2:
            bcopy(filesel_NamePeach, &filesel_Keyboard.name[16], 0x12);
            break;
        case 3:
            bcopy(filesel_NameYoshi, &filesel_Keyboard.name[16], 0x12);
            break;
        case 4:
            bcopy(filesel_NameWario, &filesel_Keyboard.name[16], 0x12);
            break;
        case 5:
            bcopy(filesel_NameDK, &filesel_Keyboard.name[16], 0x12);
            break;
        case 0:
        default:
            bcopy(filesel_NameMario, &filesel_Keyboard.name[16], 0x12);
            break;
    }
    filesel_KeyMarkShow(filesel_Keyboard.mode);
    filesel_KeyMarkShowB(filesel_Keyboard.next);
    HuPrcVSleep();
    filesel_SprDispOnExec(0x13);
    filesel_SprPriSet(0x13, 0);
    filesel_LengthMarkPosSet(filesel_Keyboard.len + 1);
    while (TRUE) {
        prevMode = filesel_Keyboard.mode; // never used, but the read is needed to match
        prev = filesel_Keyboard.next;
        btn = D_800D1244_main;
        btn |= filesel_StickDirGet(0);
        if (filesel_Keyboard.active != 0) {
            btn = filesel_KeyModeUpdate(btn);
            filesel_KeyboardFade(prev);
        } else {
            btn = filesel_KeyInputC(btn);
        }
        if (btn == 11) {
            if (((((u16)filesel_Keyboard.name[0] << 8) | (u16)filesel_Keyboard.name[1]) & 0xFFFF) == 0) {
                switch (slot) {
                    case 0:
                        bcopy(filesel_NameMario, filesel_Keyboard.name, 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    case 1:
                        bcopy(filesel_NameLuigi, filesel_Keyboard.name, 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    case 2:
                        bcopy(filesel_NamePeach, filesel_Keyboard.name, 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    case 3:
                        bcopy(filesel_NameYoshi, &filesel_Keyboard.name[16], 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    case 4:
                        bcopy(filesel_NameWario, &filesel_Keyboard.name[16], 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    case 5:
                        bcopy(filesel_NameDK, &filesel_Keyboard.name[16], 0x12);
                        filesel_NameChangedF = 1;
                        break;
                    default:
                        bcopy(filesel_NameMario, &filesel_Keyboard.name[16], 0x12);
                        filesel_NameChangedF = 1;
                        break;
                }
            }
            filesel_WinMesSet(10, (u32)filesel_Keyboard.name);
            HuPrcSleep(3);
            filesel_NameChangedF = 1;
            return 1;
        }
        if (btn == -1) {
            return -1;
        }
        HuPrcVSleep();
    }
}


// With a file chosen, let the player pick the story (left) or the other modes (right). Returns
// -1 to go back, 0 for the mode select, 1 to continue the saved story, 2 to start a new one.
s32 filesel_StartModeSelect(s32 file) {
    FileSelPts pts;
    s32 x;
    s32 y;
    s32 tx;
    s32 ty;
    s32 ret;
    s32 btn;
    s32 sel;
    s32 timer;
    s32 i;
    s32 pad;
    s32 res;
    f32 t;
    s16 *win;

    timer = 0;
    pts = filesel_StartModeCursorPos;
    sel = 1;
    filesel_SprPosSet(0x12, pts.x1, pts.y1);
    filesel_SprDispOnExec(0x12);
    filesel_WinMesSet(4, 0x2A0E);
    while (TRUE) {
        HuPrcVSleep();
        btn = D_800D1244_main;
        pad = filesel_StickButtonsGet(0);
        if (pad != -1) {
            btn |= pad;
        }
        if (D_800D5558_main[0] & 0x4000) {
            ret = -1;
            break;
        }
        if (D_800D5558_main[0] & 0x8000) {
            filesel_SprDispOffExecB(0x12);
            if (sel == 0) {
                HuAudFXPlay(3);
                if (_CheckFlag(0x18)) {
                    filesel_WinMesSet(4, 0x2A0F);
                    filesel_WinMesWait(4);
                    res = ((s32(*)(s32, s16, s32))filesel_WinChoiceGet)(4, 0, 0);
                    if (res == 0) {
                        ret = 1;
                        break;
                    }
                    if (res == 1) {
                        filesel_WinMesSet(4, 0x2A10);
                        filesel_WinMesWait(4);
                        if (((s32(*)(s32, s16, s32))filesel_WinChoiceGet)(4, 0, 0) == 0) {
                            win = &filesel_NameWin;
                            filesel_WinMesSet(4, (u32)filesel_EmptyMes);
                            HuPrcVSleep();
                            HuWinAttrChange(*win, 0x11, 0);
                            filesel_WinMesSet(4, 0x2A18);
                            filesel_WinMesWait(4);
                            filesel_WinMesSet(4, 0x2A19);
                            filesel_WinMesWait(4);
                            ret = (((s32(*)(s32, s16, s32))filesel_WinChoiceGet)(4, 1, 0) != 0) ? -1 : 2;
                            HuWinAttrChange(*win, -1, 0x11);
                            break;
                        }
                    }
                } else {
                    ret = 2;
                    break;
                }
                filesel_WinMesSet(4, 0x2A0D);
                filesel_SprDispOn(0x12);
            } else {
                HuAudFXPlay(3);
                ret = 0;
                break;
            }
        } else if (btn & 0x300) {
            sel = !(btn & 0x200);
            if (sel == 0) {
                filesel_SprPosGet(0x12, &x, &y);
                tx = pts.x0;
                ty = pts.y0;
                for (i = 0; i < 5; i++) {
                    t = i * 0.25f;
                    filesel_SprPosSet(0x12, x + t * (tx - x), y + t * (ty - y));
                    HuPrcVSleep();
                }
                filesel_SprPosSet(0x12, pts.x0, pts.y0);
                filesel_WinMesSet(4, 0x2A0D);
            } else {
                filesel_SprPosGet(0x12, &x, &y);
                tx = pts.x1;
                ty = pts.y1;
                for (i = 0; i < 5; i++) {
                    t = i * 0.25f;
                    filesel_SprPosSet(0x12, x + t * (tx - x), y + t * (ty - y));
                    HuPrcVSleep();
                }
                filesel_SprPosSet(0x12, pts.x1, pts.y1);
                filesel_WinMesSet(4, 0x2A0E);
            }
        }
        filesel_CursorStub(0x12, -(timer / 8));
        timer = (timer < 20) ? timer + 1 : 0;
    }
    filesel_SprDispOffExec(0x12);
    filesel_HelpSlideOut();
    filesel_StoryRecordDispOff();
    filesel_PartyRecordDispOff();
    return ret;
}


// Create the sprites of the story progress panel
void filesel_StoryRecordSprCreate(s32 fileNo) {
    u8 board[2];
    FileselBytes6 tbl;
    s32 x;
    s32 y;
    s32 v;
    s16 m;

    filesel_StoryProgressGet(filesel_Files[fileNo].story.stage, &board[0], &board[1]);
    x = 0x50;
    y = 0x68;
    filesel_SprLoadCreate(0x14, 0x1F0001);
    filesel_SprPosSet(0x14, x, y);
    filesel_SprPriSet(0x14, 6);
    filesel_SprDispOffExec(0x14);
    filesel_SprLoadCreate(0x15, 0x1F0004);
    filesel_SprPriSet(0x15, 5);
    filesel_SprPosSet(0x15, x, y - 16);
    filesel_SprBankSet(0x15, filesel_Files[fileNo].story.chr, 0);
    filesel_SprDispOffExec(0x15);
    tbl = filesel_NumberOrder;
    filesel_SprLoadCreate(0x16, 0x1F0003);
    filesel_SprPosSet(0x16, x, y + 3);
    filesel_SprPriSet(0x16, 6);
    filesel_SprBankSet(0x16, tbl.v[filesel_Files[fileNo].story.difficulty], 0);
    filesel_SprDispOffExec(0x16);
    filesel_SprLoadCreate(0x17, 0x1F000C);
    filesel_SprPriSet(0x17, 5);
    filesel_SprPosSet(0x17, x, y + 17);
    filesel_SprBankSet(0x17, (board[1] >> 1) & 1, 0);
    filesel_SprDispOffExec(0x17);
    m = filesel_SprIdGet(0x17);
    if (board[1] & 2) {
        espColorSet(m, 0xFF, 0x40, 0x40);
    } else {
        espColorSet(m, 0, 0xFF, 0xFF);
    }
    if (board[1] & 2) {
        filesel_SprLoadCreate(0x18, 0x1F000A);
    } else {
        filesel_SprLoadCreate(0x18, 0x1F000B);
    }
    filesel_SprPriSet(0x18, 5);
    filesel_SprPosSet(0x18, x, y + 28);
    filesel_SprBankSet(0x18, board[0], 0);
    filesel_SprDispOffExec(0x18);
    if (_CheckFlag(0x18) == 0) {
        filesel_SprLoadCreate(0x19, 0x1F0009);
        filesel_SprPriSet(0x19, 5);
        filesel_SprPosSet(0x19, x, y - 4);
    } else if (_CheckFlag(0x28) == 0) {
        filesel_SprLoadCreate(0x19, 0x1F0005);
        filesel_SprPriSet(0x19, 5);
        filesel_SprPosSet(0x19, x - 2, y + 28);
        filesel_SprPosSet(0x18, x, y + 44);
    } else {
        filesel_SprLoadCreate(0x19, 0x1F0006);
        filesel_SprPriSet(0x19, 5);
        filesel_SprPosSet(0x19, x - 16, y + 44);
    }
    filesel_SprDispOffExec(0x19);
    filesel_SprLoadCreate(0x1A, 0x1F0007);
    filesel_SprPriSet(0x1A, 5);
    filesel_SprPosSet(0x1A, x + 8, y + 44);
    filesel_SprBankSet(0x1A, 1, 0);
    v = filesel_Files[fileNo].story.turn % 10;
    filesel_SprBankSet(0x1A, v, 0);
    filesel_SprDispOffExec(0x1A);
    filesel_SprCreate(0x1B, 0x1A);
    filesel_SprPriSet(0x1B, 5);
    filesel_SprPosSet(0x1B, x, y + 44);
    v = filesel_Files[fileNo].story.turn / 10;
    filesel_SprBankSet(0x1B, v, 0);
    filesel_SprDispOffExec(0x1B);
    filesel_SprCreate(0x1C, 0x1A);
    filesel_SprPriSet(0x1C, 5);
    filesel_SprPosSet(0x1C, x + 32, y + 44);
    v = filesel_Files[fileNo].story.total % 10;
    filesel_SprBankSet(0x1C, v, 0);
    filesel_SprDispOffExec(0x1C);
    filesel_SprCreate(0x1D, 0x1A);
    filesel_SprPriSet(0x1D, 5);
    filesel_SprPosSet(0x1D, x + 24, y + 44);
    v = filesel_Files[fileNo].story.total / 10;
    filesel_SprBankSet(0x1D, v, 0);
    filesel_SprDispOffExec(0x1D);
    filesel_SprLoadCreate(0x1E, 0x1F0028);
    filesel_SprPosSet(0x1E, x + 16, y + 44);
    espColorSet(filesel_SprIdGet(0x1E), 0, 0xFF, 0);
    filesel_SprPriSet(0x1E, 5);
    filesel_SprDispOffExec(0x1E);
}

// Create the sprites of the party progress panel
void filesel_PartyRecordSprCreate(s32 fileNo) {
    s32 x;
    s32 y;
    s32 v;

    x = 0xF0;
    y = 0x68;
    filesel_SprLoadCreate(0x1F, 0x1F0002);
    filesel_SprPosSet(0x1F, x, y);
    filesel_SprDispOffExec(0x1F);
    filesel_SprLoadCreate(0x20, 0x1F000C);
    filesel_SprPriSet(0x20, 5);
    filesel_SprPosSet(0x20, x, y - 21);
    filesel_SprBankSet(0x20, 0, 0);
    filesel_SprDispOffExec(0x20);
    espColorSet(filesel_SprIdGet(0x20), 0, 0xFF, 0xFF);
    filesel_SprCreate(0x28, 0x20);
    filesel_SprPriSet(0x28, 5);
    filesel_SprPosSet(0x28, x, y + 22);
    filesel_SprBankSet(0x28, 1, 0);
    filesel_SprDispOffExec(0x28);
    espColorSet(filesel_SprIdGet(0x28), 0xFF, 0x40, 0x40);
    filesel_SprLoadCreate(0x21, 0x1F000B);
    filesel_SprPriSet(0x21, 5);
    filesel_SprPosSet(0x21, x, y - 11);
    filesel_SprBankSet(0x21, filesel_Files[fileNo].summary[1].board, 0);
    filesel_SprDispOffExec(0x21);
    filesel_SprLoadCreate(0x29, 0x1F000A);
    filesel_SprPriSet(0x29, 5);
    filesel_SprPosSet(0x29, x, y + 32);
    filesel_SprBankSet(0x29, filesel_Files[fileNo].summary[0].board, 0);
    filesel_SprDispOffExec(0x29);
    if (_CheckFlag(0x16) == 0) {
        filesel_SprLoadCreate(0x22, 0x1F0009);
        filesel_SprPriSet(0x22, 5);
        filesel_SprPosSet(0x22, x, y - 1);
    } else {
        filesel_SprLoadCreate(0x22, 0x1F0006);
        filesel_SprPriSet(0x22, 5);
        filesel_SprPosSet(0x22, x - 20, y + 5);
    }
    filesel_SprDispOffExec(0x22);
    filesel_SprLoadCreate(0x23, 0x1F0007);
    filesel_SprPriSet(0x23, 5);
    filesel_SprPosSet(0x23, x + 8, y + 5);
    v = filesel_Files[fileNo].summary[1].turn % 10;
    filesel_SprBankSet(0x23, v, 0);
    filesel_SprDispOffExec(0x23);
    filesel_SprCreate(0x24, 0x23);
    filesel_SprPriSet(0x24, 5);
    filesel_SprPosSet(0x24, x, y + 5);
    v = filesel_Files[fileNo].summary[1].turn / 10;
    filesel_SprBankSet(0x24, v, 0);
    filesel_SprDispOffExec(0x24);
    filesel_SprCreate(0x25, 0x23);
    filesel_SprPriSet(0x25, 5);
    filesel_SprPosSet(0x25, x + 32, y + 5);
    v = filesel_Files[fileNo].summary[1].total % 10;
    filesel_SprBankSet(0x25, v, 0);
    filesel_SprDispOffExec(0x25);
    filesel_SprCreate(0x26, 0x23);
    filesel_SprPriSet(0x26, 5);
    filesel_SprPosSet(0x26, x + 24, y + 5);
    v = filesel_Files[fileNo].summary[1].total / 10;
    filesel_SprBankSet(0x26, v, 0);
    filesel_SprDispOffExec(0x26);
    filesel_SprLoadCreate(0x27, 0x1F0028);
    filesel_SprPosSet(0x27, x + 16, y + 5);
    espColorSet(filesel_SprIdGet(0x27), 0, 0xFF, 0);
    filesel_SprPriSet(0x27, 5);
    filesel_SprDispOffExec(0x27);
    if (_CheckFlag(0x17) == 0) {
        filesel_SprLoadCreate(0x2A, 0x1F0009);
        filesel_SprPriSet(0x2A, 5);
        filesel_SprPosSet(0x2A, x, y + 42);
    } else {
        filesel_SprLoadCreate(0x2A, 0x1F0006);
        filesel_SprPriSet(0x2A, 5);
        filesel_SprPosSet(0x2A, x - 16, y + 48);
    }
    filesel_SprDispOffExec(0x2A);
    filesel_SprLoadCreate(0x2B, 0x1F0007);
    filesel_SprPriSet(0x2B, 5);
    filesel_SprPosSet(0x2B, x + 8, y + 48);
    v = filesel_Files[fileNo].summary[0].turn % 10;
    filesel_SprBankSet(0x2B, v, 0);
    filesel_SprDispOffExec(0x2B);
    filesel_SprCreate(0x2C, 0x2B);
    filesel_SprPriSet(0x2C, 5);
    filesel_SprPosSet(0x2C, x, y + 48);
    v = filesel_Files[fileNo].summary[0].turn / 10;
    filesel_SprBankSet(0x2C, v, 0);
    filesel_SprDispOffExec(0x2C);
    filesel_SprCreate(0x2D, 0x2B);
    filesel_SprPriSet(0x2D, 5);
    filesel_SprPosSet(0x2D, x + 32, y + 48);
    v = filesel_Files[fileNo].summary[0].total % 10;
    filesel_SprBankSet(0x2D, v, 0);
    filesel_SprDispOffExec(0x2D);
    filesel_SprCreate(0x2E, 0x2B);
    filesel_SprPriSet(0x2E, 5);
    filesel_SprPosSet(0x2E, x + 24, y + 48);
    v = filesel_Files[fileNo].summary[0].total / 10;
    filesel_SprBankSet(0x2E, v, 0);
    filesel_SprDispOffExec(0x2E);
    if (filesel_Files[fileNo].summary[0].total != 20) {
        filesel_SprLoadCreate(0x2F, 0x1F0027);
        filesel_SprPosSet(0x2F, x, y + 44);
    } else {
        filesel_SprLoadCreate(0x2F, 0x1F0028);
        filesel_SprPosSet(0x2F, x + 16, y + 48);
    }
    espColorSet(filesel_SprIdGet(0x2F), 0, 0xFF, 0);
    filesel_SprPriSet(0x2F, 5);
    filesel_SprDispOffExec(0x2F);
}

// Delete the story progress panel sprites
void filesel_StoryRecordSprKill(void) {
    filesel_SprFree(0x14);
    filesel_SprFree(0x15);
    filesel_SprFree(0x16);
    filesel_SprFree(0x17);
    filesel_SprFree(0x18);
    filesel_SprFree(0x19);
    filesel_SprFree(0x1E);
    filesel_SprFree(0x1D);
    filesel_SprFree(0x1C);
    filesel_SprFree(0x1B);
    filesel_SprFree(0x1A);
}

// Show the story progress panel
void filesel_StoryRecordDispOn(s32 file) {
    filesel_SprDispOn(0x14);
    if (_CheckFlag(0x18) == 0) {
        filesel_SprDispOffExecB(0x15);
        filesel_SprDispOffExecB(0x16);
        filesel_SprDispOffExecB(0x17);
        filesel_SprDispOffExecB(0x18);
        filesel_SprDispOn(0x19);
        filesel_SprDispOffExecB(0x1A);
        filesel_SprDispOffExecB(0x1B);
        filesel_SprDispOffExecB(0x1C);
        filesel_SprDispOffExecB(0x1D);
        filesel_SprDispOffExecB(0x1E);
    } else {
        filesel_SprDispOn(0x15);
        filesel_SprDispOn(0x16);
        filesel_SprDispOn(0x17);
        filesel_SprDispOn(0x18);
        filesel_SprDispOn(0x19);
        if (_CheckFlag(0x28) != 0) {
            filesel_SprDispOn(0x1E);
            filesel_SprDispOn(0x1C);
            filesel_SprDispOn(0x1D);
            filesel_SprDispOn(0x1A);
            if (filesel_Files[file].story.turn / 10 != 0) {
                filesel_SprDispOn(0x1B);
            }
        }
    }
}

// Hide the story progress panel
void filesel_StoryRecordDispOff(void) {
    filesel_SprDispOffExecB(0x14);
    filesel_SprDispOffExecB(0x15);
    filesel_SprDispOffExecB(0x16);
    filesel_SprDispOffExecB(0x17);
    filesel_SprDispOffExecB(0x18);
    filesel_SprDispOffExecB(0x19);
    filesel_SprDispOffExecB(0x1A);
    filesel_SprDispOffExecB(0x1B);
    filesel_SprDispOffExecB(0x1C);
    filesel_SprDispOffExecB(0x1D);
    filesel_SprDispOffExecB(0x1E);
}

// Delete the party progress panel sprites
void filesel_PartyRecordSprKill(void) {
    filesel_SprFree(31);
    filesel_SprFree(40);
    filesel_SprFree(32);
    filesel_SprFree(33);
    filesel_SprFree(34);
    filesel_SprFree(39);
    filesel_SprFree(38);
    filesel_SprFree(37);
    filesel_SprFree(36);
    filesel_SprFree(35);
    filesel_SprFree(41);
    filesel_SprFree(42);
    filesel_SprFree(47);
    filesel_SprFree(46);
    filesel_SprFree(45);
    filesel_SprFree(44);
    filesel_SprFree(43);
}

// Show the party progress panel
void filesel_PartyRecordDispOn(s32 file) {
    filesel_SprDispOn(0x1F);
    filesel_SprDispOn(0x28);
    filesel_SprDispOn(0x20);
    if (_CheckFlag(0x16) == 0) {
        filesel_SprDispOffExecB(0x21);
        filesel_SprDispOn(0x22);
        filesel_SprDispOffExecB(0x27);
        filesel_SprDispOffExecB(0x26);
        filesel_SprDispOffExecB(0x25);
        filesel_SprDispOffExecB(0x24);
        filesel_SprDispOffExecB(0x23);
    } else {
        filesel_SprDispOn(0x21);
        filesel_SprDispOn(0x22);
        filesel_SprDispOn(0x27);
        filesel_SprDispOn(0x25);
        filesel_SprDispOn(0x26);
        filesel_SprDispOn(0x23);
        if (filesel_Files[file].summary[1].turn / 10 != 0) {
            filesel_SprDispOn(0x24);
        }
    }
    if (_CheckFlag(0x17) == 0) {
        filesel_SprDispOffExecB(0x29);
        filesel_SprDispOn(0x2A);
        filesel_SprDispOffExecB(0x2C);
        filesel_SprDispOffExecB(0x2B);
    } else {
        filesel_SprDispOn(0x29);
        filesel_SprDispOn(0x2F);
        if (filesel_Files[file].summary[0].total == 20) {
            filesel_SprDispOn(0x2D);
            filesel_SprDispOn(0x2E);
            filesel_SprDispOn(0x2B);
            filesel_SprDispOn(0x2A);
            if (filesel_Files[file].summary[0].turn / 10 != 0) {
                filesel_SprDispOn(0x2C);
            }
        }
    }
}

// Hide the party progress panel
void filesel_PartyRecordDispOff(void) {
    filesel_SprDispOffExecB(31);
    filesel_SprDispOffExecB(40);
    filesel_SprDispOffExecB(32);
    filesel_SprDispOffExecB(33);
    filesel_SprDispOffExecB(34);
    filesel_SprDispOffExecB(39);
    filesel_SprDispOffExecB(38);
    filesel_SprDispOffExecB(37);
    filesel_SprDispOffExecB(36);
    filesel_SprDispOffExecB(35);
    filesel_SprDispOffExecB(41);
    filesel_SprDispOffExecB(42);
    filesel_SprDispOffExecB(47);
    filesel_SprDispOffExecB(46);
    filesel_SprDispOffExecB(45);
    filesel_SprDispOffExecB(44);
    filesel_SprDispOffExecB(43);
}

#define FS_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define FS_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define FS_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Get a camera position from angles and a distance
void filesel_OrbitPosGet(Vec *center, Vec *rot, f32 zoom, Vec *pos, Vec *at, Vec *up) {
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    rx = rot->x;
    ry = rot->y;
    rz = rot->z;
    pos->x = sindf(ry) * cosdf(rx) * zoom + center->x;
    pos->y = -sindf(rx) * zoom + center->y;
    pos->z = cosdf(ry) * cosdf(rx) * zoom + center->z;
    at->x = center->x;
    at->y = center->y;
    at->z = center->z;
    ux = sindf(ry) * sindf(rx);
    uy = cosdf(rx);
    uz = cosdf(ry) * sindf(rx);
    dx = at->x - pos->x;
    dy = at->y - pos->y;
    dz = at->z - pos->z;
    len = dx * dx + dy * dy;
    len = HuSqrtf(len + dz * dz);
    dx /= len;
    dy /= len;
    dz /= len;
    up->x = FS_ROT_X(dx, dy, dz, rz, ux, uy, uz);
    up->y = FS_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
    up->z = FS_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
}

// Set the camera mode and its starting values
void filesel_CameraModeSet(s32 mode) {
    filesel_CameraMode = mode;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = 0.0f;
    CZoom = 3000.0f;
    filesel_CameraNear = 80.0f;
    filesel_CameraFar = 8000.0f;
    filesel_CameraFov = 20.0f;
    HuVecCopyXYZ(&filesel_ViewPos, 10.0f, CRot.x, CRot.x);
    HuVecCopyXYZ(&filesel_ViewTarget, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&filesel_ViewUp, 0.0f, 1.0f, 0.0f);
    Hu3DCamSetPerspective(0, filesel_CameraFov, filesel_CameraNear, filesel_CameraFar);
    Hu3DCamSetPositionOrientation(0, &filesel_ViewPos, &filesel_ViewTarget, &filesel_ViewUp);
    Hu3DCamUpdateMtx(0);
}

#define FC_ROT_X(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (x) + (1.0f - (x) * (x)) * cosdf(a)) + (vy) * ((x) * (y) * (1.0f - cosdf(a)) - (z) * sindf(a)) + (vz) * ((x) * (z) * (1.0f - cosdf(a)) + (y) * sindf(a)))
#define FC_ROT_Y(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (y) * (1.0f - cosdf(a)) + (z) * sindf(a)) + (vy) * ((y) * (y) + (1.0f - (y) * (y)) * cosdf(a)) + (vz) * ((y) * (z) * (1.0f - cosdf(a)) - (x) * sindf(a)))
#define FC_ROT_Z(x, y, z, a, vx, vy, vz) \
    ((vx) * ((x) * (z) * (1.0f - cosdf(a)) - (y) * sindf(a)) + (vy) * ((y) * (z) * (1.0f - cosdf(a)) + (x) * sindf(a)) + (vz) * ((z) * (z) + (1.0f - (z) * (z)) * cosdf(a)))

// Move the camera according to the camera mode
void filesel_CameraProc(void) {
    f32 rx;
    f32 ry;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len;

    while (TRUE) {
        if (filesel_CameraMode == -1 || filesel_CameraMode == 0) {
            if (filesel_CameraMode == 0) {
                if ((u16)D_800CDA7C_main[0] & 0x2000) {
                    CZoom += D_800D20A1_main[0];
                    if (CZoom < 100.0f) {
                        CZoom = 100.0f;
                    } else if (CZoom > 8000.0f) {
                        CZoom = 8000.0f;
                    }
                } else {
                    CRot.x += D_800D20A1_main[0] * 0.1f;
                    if (CRot.x < 0.0f) {
                        CRot.x += 360.0f;
                    } else if (CRot.x >= 360.0f) {
                        CRot.x -= 360.0f;
                    }
                    CRot.y += D_800CBB6E_main[0] * 0.1f;
                    if (CRot.y < 0.0f) {
                        CRot.y += 360.0f;
                    } else if (CRot.y >= 360.0f) {
                        CRot.y -= 360.0f;
                    }
                }
            }
            rx = CRot.x;
            ry = CRot.y;
            rz = CRot.z;
            filesel_CameraPos.x = sindf(ry) * cosdf(rx) * CZoom + Center.x;
            filesel_CameraPos.y = -sindf(rx) * CZoom + Center.y;
            filesel_CameraPos.z = cosdf(ry) * cosdf(rx) * CZoom + Center.z;
            filesel_CameraTarget.x = Center.x;
            filesel_CameraTarget.y = Center.y;
            filesel_CameraTarget.z = Center.z;
            ux = sindf(ry) * sindf(rx);
            uy = cosdf(rx);
            uz = cosdf(ry) * sindf(rx);
            dx = filesel_CameraTarget.x - filesel_CameraPos.x;
            dy = filesel_CameraTarget.y - filesel_CameraPos.y;
            dz = filesel_CameraTarget.z - filesel_CameraPos.z;
            len = dx * dx + dy * dy;
            len = HuSqrtf(len + dz * dz);
            dx /= len;
            dy /= len;
            dz /= len;
            filesel_CameraUp.x = FC_ROT_X(dx, dy, dz, rz, ux, uy, uz);
            filesel_CameraUp.y = FC_ROT_Y(dx, dy, dz, rz, ux, uy, uz);
            filesel_CameraUp.z = FC_ROT_Z(dx, dy, dz, rz, ux, uy, uz);
        } else {
            if (filesel_CameraMode != 1) {
                filesel_ViewPos.y += D_800D20A1_main[0];
                if (filesel_ViewPos.z < -2000.0f) {
                    filesel_ViewPos.z = -2000.0f;
                } else if (filesel_ViewPos.z > 2000.0f) {
                    filesel_ViewPos.z = 2000.0f;
                }
                filesel_ViewPos.x += D_800CBB6E_main[0];
                if (filesel_ViewPos.x < -2000.0f) {
                    filesel_ViewPos.x = -2000.0f;
                } else if (filesel_ViewPos.x > 2000.0f) {
                    filesel_ViewPos.x = 2000.0f;
                }
            }
            HuVecCopy3F(&filesel_CameraPos, &filesel_ViewPos);
            HuVecCopy3F(&filesel_CameraTarget, &filesel_ViewTarget);
            HuVecCopy3F(&filesel_CameraUp, &filesel_ViewUp);
        }
        Hu3DCamSetPositionOrientation(0, &filesel_CameraPos, &filesel_CameraTarget, &filesel_CameraUp);
        Hu3DCamUpdateMtx(0);
        HuPrcVSleep();
    }
}

// Stop the camera process
void filesel_CameraStop(void) {
    omDelPrcObj(filesel_CameraProcess);
}

// Start the camera process
void filesel_CameraStart(void) {
    filesel_CameraModeSet(-1);
    filesel_CameraProcess = omAddPrcObj(filesel_CameraProc, 1, 0x2000, 0);
}

// Create the windows and models of the file screen
void filesel_SceneCreate(void) {
    Vec pos;
    Vec2f screen;
    s16 win;
    s32 w;
    f32 y;
    f32 fx;

    filesel_WinCreate(0, 0x2A11, 0x18, 0x14, 0xC8, 0x18, 2);
    win = filesel_WinIdGet(0);
    HuWinBGColSet(win, 0x80, 0x80, 0x80);
    HuWinMesColSet(win, 7);
    filesel_WinAttrSet(0, 0x78);
    filesel_WinDispOff(0);
    filesel_TitleSprCreate(0);
    filesel_WinCreate(4, 0x2A00, 0xA0, 0xAF, 0, 0, 5);
    filesel_WinDispOff(4);
    filesel_SprLoadCreate(0x12, 0x88);
    filesel_SprPriSet(0x12, 5);
    filesel_SprDispOffExec(0x12);
    w = 62;
    HuVecCopyXYZ(&pos, -400.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    fx = screen.x - w / 2;
    y = 168.0f;
    filesel_WinCreate(1, (u32)filesel_Files[0].name, fx, y, w, 0x14, 2);
    win = filesel_WinIdGet(1);
    HuWinAttrChange(win, 0x80000, 0x80000);
    HuWinBGColSet(win, 0xC0, 0xC0, 0xC0);
    HuWinMesColSet(win, 7);
    if ((filesel_Files[0].name[0] | filesel_Files[0].name[1]) == 0) {
        filesel_WinMesSet(1, (u32)filesel_EmptyName);
        filesel_FileMarkPosSet(0, 0);
    } else {
        filesel_FileMarkPosSet(0, 1);
    }
    filesel_FileLabelDispOff(0);
    HuVecCopyXYZ(&pos, 0.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    fx = screen.x - w / 2;
    filesel_WinCreate(2, (u32)filesel_Files[1].name, fx, y, w, 0x14, 2);
    win = filesel_WinIdGet(2);
    HuWinAttrChange(win, 0x80000, 0x80000);
    HuWinBGColSet(win, 0xC0, 0xC0, 0xC0);
    HuWinMesColSet(win, 7);
    if ((filesel_Files[1].name[0] | filesel_Files[1].name[1]) == 0) {
        filesel_WinMesSet(2, (u32)filesel_EmptyName);
        filesel_FileMarkPosSet(1, 0);
    } else {
        filesel_FileMarkPosSet(1, 1);
    }
    filesel_FileLabelDispOff(1);
    HuVecCopyXYZ(&pos, 400.0f, 0.0f, 0.0f);
    Hu3DCam3DToScreen(0, &pos, &screen);
    fx = screen.x - w / 2;
    filesel_WinCreate(3, (u32)filesel_Files[2].name, fx, y, w, 0x14, 2);
    win = filesel_WinIdGet(3);
    HuWinAttrChange(win, 0x80000, 0x80000);
    HuWinBGColSet(win, 0x80, 0x80, 0x80);
    HuWinMesColSet(win, 7);
    if ((filesel_Files[2].name[0] | filesel_Files[2].name[1]) == 0) {
        filesel_WinMesSet(3, (u32)filesel_EmptyName);
        filesel_FileMarkPosSet(2, 0);
    } else {
        filesel_FileMarkPosSet(2, 1);
    }
    filesel_FileLabelDispOff(2);
    filesel_FileModelCreate(0, -400.0f, 0.0f, 0.0f);
    filesel_FileModelCreate(1, -400.0f, 0.0f, 0.0f);
    filesel_FileModelCreate(2, -400.0f, 0.0f, 0.0f);
}

// Delete the models and windows of the file screen
void filesel_SceneKill(void) {
    filesel_ModelKill(0);
    filesel_ModelKill(1);
    filesel_ModelKill(2);
    filesel_ModelKill(3);
    filesel_ModelKill(4);
    filesel_ModelKill(5);
    filesel_WinKill(1);
    filesel_WinKill(2);
    filesel_WinKill(3);
    filesel_SprFree(13);
    filesel_SprFree(14);
    filesel_SprFree(15);
    filesel_SprFree(18);
    filesel_WinKill(0);
    filesel_TitleSprKill();
    filesel_WinKill(4);
}

// Delete the title sprite
void filesel_TitleSprKill(void) {
    filesel_SprFree(0xC);
}

const FileSelPts filesel_StartModeCursorPos = { 80.0f, 48.0f, 240.0f, 48.0f };

const FileselBytes6 filesel_NumberOrder = { { 0, 1, 2, 3, 4, 5 } };

// Show the title picture for an action
void filesel_TitleSprCreate(s32 kind) {
    s32 file;
    s32 x;
    s32 y;

    switch (kind) {
        case 0:
            file = 0x1F001C;
            x = 0x5B;
            y = 0x21;
            break;
        case 1:
            file = 0x1F001D;
            x = 0x5E;
            y = 0x21;
            break;
        case 2:
            file = 0x1F001E;
            x = 0x36;
            y = 0x21;
            break;
        case 3:
            file = 0x1F001F;
            x = 0x3F;
            y = 0x21;
            break;
        case 4:
            file = 0x1F0022;
            x = 0x79;
            y = 0x1E;
            break;
        default:
            file = 0;
            y = 0;
            x = 0;
            break;
    }
    filesel_SprLoadCreateAttr(0xC, file);
    filesel_SprScaleSet(0xC, 1.0f, 1.0f);
    filesel_SprTPLvlSet(0xC, 0x100);
    filesel_SprPosSet(0xC, x, y);
}

// Put a mark on a file model
void filesel_FileMarkPosSet(u32 idx, s32 on) {
    Vec pos;
    Vec2f screen;
    s32 file;
    s32 x;

    file = on ? 0x1F0020 : 0x1F0021;
    pos.x = filesel_FileMarkPos[idx].x;
    pos.y = filesel_FileMarkPos[idx].y;
    pos.z = filesel_FileMarkPos[idx].z;
    Hu3DCam3DToScreen(0, &pos, &screen);
    x = screen.x;
    filesel_SprLoadCreate(idx + 0xD, file);
    filesel_SprScaleSet(idx + 0xD, 1.0f, 1.0f);
    filesel_SprTPLvlSet(idx + 0xD, 0x100);
    filesel_SprPosSet(idx + 0xD, x, 0xB1);
}

// Show the label of a file
void filesel_FileLabelDispOn(s32 fileNo) {
    filesel_SprDispOn(fileNo + 0xD);
    filesel_WinDispOn(fileNo + 1);
}

// Hide the label of a file
void filesel_FileLabelDispOff(s32 fileNo) {
    filesel_SprDispOffExecB(fileNo + 0xD);
    filesel_WinDispOff(fileNo + 1);
}

// Bring a model into view along a path
void filesel_ModelEnterUpdate(omObjData *obj) {
    Vec pos;
    Vec rot;
    Vec *from;
    Vec *to;
    f32 max;
    f32 cur;
    f32 t;
    f32 s;
    f32 scale;
    f32 spin;
    f32 hi;
    u32 idx;
    u32 tmp;
    s32 idx2;

    tmp = obj->work[0];
    max = obj->work[1];
    cur = obj->work[2];
    idx = tmp;
    from = &filesel_EnterPath[idx][0];
    to = &filesel_EnterPath[idx][1];
    t = cur / max;
    if (t > 1.0f) {
        t = 1.0f;
    }
    s = t * 0.9f + 0.1f;
    hi = 0.8f;
    scale = s * hi;
    filesel_ModelScaleSet(idx, scale, scale, scale);
    idx2 = idx + 3;
    filesel_ModelScaleSet(idx2, scale, scale, scale);
    pos.x = (to->x - from->x) * s + from->x;
    pos.y = (to->y - from->y) * s + from->y;
    pos.z = (to->z - from->z) * s + from->z;
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    filesel_ModelPosSet(idx2, pos.x, pos.y, pos.z);
    rot.x = rot.y = rot.z = 0.0f;
    spin = t * 3.0f;
    rot.y = (spin - (s32)spin) * 360.0f;
    filesel_ModelRotSet(idx, rot.x, rot.y, rot.z);
    filesel_ModelRotSet(idx2, rot.x, rot.y, rot.z);
    if (max <= cur) {
        filesel_ModelPosSet(idx, to->x, to->y, to->z);
        filesel_ModelPosSet(idx2, to->x, to->y, to->z);
        filesel_ModelScaleSet(idx, hi, hi, hi);
        filesel_ModelScaleSet(idx2, hi, hi, hi);
        omDelObj(obj);
        return;
    }
    cur += 1.0f;
    obj->work[2] = cur;
}

// Start bringing a model into view
omObjData *filesel_ModelEnterStart(s32 index, s32 modelNo) {
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_ModelEnterUpdate);

    obj->work[0] = index;
    obj->work[1] = modelNo;
    obj->work[2] = 0;
    filesel_ModelDispOff(index);
    filesel_ModelDispOff(index + 3);
    return obj;
}

// Take a model out of view along a path
void filesel_ModelLeaveUpdate(omObjData *obj) {
    Vec pos;
    Vec rot;
    Vec *from;
    Vec *to;
    f32 max;
    f32 cur;
    f32 t;
    f32 s;
    f32 scale;
    f32 spin;
    u32 idx;
    u32 tmp;
    s32 idx2;

    tmp = obj->work[0];
    idx = tmp;
    from = &filesel_LeavePath[idx][0];
    to = &filesel_LeavePath[idx][1];
    max = obj->work[1];
    cur = obj->work[2];
    t = cur / max;
    t = 1.0f - t;
    if (t < 0.0f) {
        t = 0.0f;
    }
    s = t * 0.9f + 0.1f;
    scale = s * 0.8f;
    filesel_ModelScaleSet(idx, scale, scale, scale);
    idx2 = idx + 3;
    filesel_ModelScaleSet(idx2, scale, scale, scale);
    s = t * 0.9f + 0.1f;
    pos.x = (to->x - from->x) * s + from->x;
    pos.y = (to->y - from->y) * s + from->y;
    pos.z = (to->z - from->z) * s + from->z;
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    filesel_ModelPosSet(idx2, pos.x, pos.y, pos.z);
    rot.x = rot.y = rot.z = 0.0f;
    spin = t * 3.0f;
    rot.y = (spin - (s32)spin) * 360.0f;
    filesel_ModelRotSet(idx, rot.x, rot.y, rot.z);
    if (cur == max) {
        omDelObj(obj);
        filesel_ModelDispOn(idx);
        filesel_ModelDispOn(idx2);
        return;
    }
    cur += 1.0f;
    obj->work[2] = cur;
}

// Start taking a model out of view
void filesel_ModelLeaveStart(s32 index, s32 modelNo) {
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_ModelLeaveUpdate);

    obj->work[0] = index;
    obj->work[1] = modelNo;
    obj->work[2] = 0;
}

// Fly a model toward the corner of the screen
void filesel_ModelFlyUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec rot;
    f32 max;
    f32 cur;
    f32 t;
    f32 scale;
    f32 d;
    f32 k;
    f32 spin;
    f32 lo;
    f32 hi;
    u32 idx;
    s32 idx2;

    lo = 0.48f;
    idx = obj->work[0];
    max = filesel_ModelMove[idx].dur;
    cur = filesel_ModelMove[idx].cnt;
    HuVecCopy3F(&from, &filesel_FlyFrom[idx]);
    HuVecCopyXYZ(&to, -400.0f, 340.0f, 0.0f);
    t = cur / max;
    if (t > 1.0f) {
        t = 1.0f;
    }
    hi = 0.8f;
    scale = lo + (hi - lo) * (1.0f - t);
    filesel_ModelScaleSet(idx, scale, scale, scale);
    idx2 = idx + 3;
    filesel_ModelScaleSet(idx2, scale, scale, scale);
    d = t - hi;
    k = d * -1.6666666f * d + 1.0666666242811431;
    pos.x = (to.x - from.x) * t + from.x;
    pos.y = (to.y - from.y) * k + from.y;
    pos.z = (to.z - from.z) * t + from.z;
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    filesel_ModelPosSet(idx2, pos.x, pos.y, pos.z);
    rot.x = rot.y = rot.z = 0.0f;
    spin = t * 3.0f;
    rot.y = (spin - (s32)spin) * 360.0f;
    filesel_ModelRotSet(idx, rot.x, rot.y, rot.z);
    filesel_ModelRotSet(idx2, rot.x, rot.y, rot.z);
    if (max <= cur) {
        filesel_ModelPosSet(idx, to.x, to.y, to.z);
        filesel_ModelPosSet(idx2, to.x, to.y, to.z);
        filesel_ModelScaleSet(idx, lo, lo, lo);
        filesel_ModelScaleSet(idx2, lo, lo, lo);
        filesel_ModelRotSet(idx, 0.0f, 0.0f, 0.0f);
        filesel_ModelRotSet(idx2, 0.0f, 0.0f, 0.0f);
        omDelObj(obj);
        return;
    }
    cur += 1.0f;
    filesel_ModelMove[idx].cnt = cur;
}

// Stop the flying model
void filesel_ModelFlyStop(s32 index) {
    omDelObj(filesel_ModelMove[index].obj);
}

// Start flying a model toward the corner
void filesel_ModelFlyStart(s32 index, s32 modelNo) {
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_ModelFlyUpdate);

    obj->work[0] = index;
    filesel_ModelMove[index].obj = obj;
    filesel_ModelMove[index].dur = modelNo;
    filesel_ModelMove[index].cnt = 0;
}

// Fly a model back from the corner to its place.
void filesel_ModelFlyBackUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec rot;
    f32 max;
    f32 cur;
    f32 t;
    f32 scale;
    f32 d;
    f32 k;
    f32 spin;
    f32 lo;
    f32 hi;
    u32 idx;
    s32 idx2;

    lo = 0.48f;
    idx = obj->work[0];
    max = filesel_ModelMove[idx].dur;
    cur = filesel_ModelMove[idx].cnt;
    HuVecCopy3F(&from, &filesel_FlyBackFrom[idx]);
    HuVecCopyXYZ(&to, -400.0f, 340.0f, 0.0f);
    t = 1.0f - cur / max;
    if (t < 0.0f) {
        t = 0.0f;
    }
    hi = 0.8f;
    scale = lo + (hi - lo) * (1.0f - t);
    filesel_ModelScaleSet(idx, scale, scale, scale);
    idx2 = idx + 3;
    filesel_ModelScaleSet(idx2, scale, scale, scale);
    d = t - hi;
    k = d * -1.6666666f * d + 1.0666666242811431;
    pos.x = (to.x - from.x) * t + from.x;
    pos.y = (to.y - from.y) * k + from.y;
    pos.z = (to.z - from.z) * t + from.z;
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    filesel_ModelPosSet(idx2, pos.x, pos.y, pos.z);
    rot.x = rot.y = rot.z = 0.0f;
    spin = t * 3.0f;
    rot.y = (spin - (s32)spin) * 360.0f;
    filesel_ModelRotSet(idx, rot.x, rot.y, rot.z);
    filesel_ModelRotSet(idx2, rot.x, rot.y, rot.z);
    if (max <= cur) {
        filesel_ModelPosSet(idx, from.x, from.y, from.z);
        filesel_ModelPosSet(idx2, from.x, from.y, from.z);
        filesel_ModelScaleSet(idx, hi, hi, hi);
        filesel_ModelScaleSet(idx2, hi, hi, hi);
        filesel_ModelRotSet(idx, 0.0f, 0.0f, 0.0f);
        filesel_ModelRotSet(idx2, 0.0f, 0.0f, 0.0f);
        omDelObj(obj);
        return;
    }
    cur += 1.0f;
    filesel_ModelMove[idx].cnt = cur;
}

// Stop that flight
void filesel_ModelFlyBackStop(s32 index) {
    omDelObj(filesel_ModelMove[index].obj);
}

// Start that flight
void filesel_ModelFlyBackStart(s32 index, s32 modelNo) {
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_ModelFlyBackUpdate);

    obj->work[0] = index;
    filesel_ModelMove[index].obj = obj;
    filesel_ModelMove[index].cnt = 0;
    filesel_ModelMove[index].dur = modelNo;
}

// Move a model between two points
void filesel_ModelPathUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    Vec rot;
    f32 max;
    f32 cur;
    f32 t;
    f32 scale;
    f32 k;
    f32 spin;
    u32 idx;
    s32 idx2;

    idx = obj->work[0];
    max = filesel_ModelMove[idx].dur;
    cur = filesel_ModelMove[idx].cnt;
    HuVecCopy3F(&from, &filesel_ModelMove[idx].from);
    HuVecCopy3F(&to, &filesel_ModelMove[idx].to);
    t = cur / max;
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (to.y - from.y < 0.0f) {
        scale = t * (0.8f - 0.48) + 0.48;
        filesel_ModelScaleSet(idx, scale, scale, scale);
        filesel_ModelScaleSet(idx + 3, scale, scale, scale);
    }
    if (to.y - from.y < 0.0f) {
        k = -((0.2f - t) * -1.6666666f * (0.2f - t) + 1.0666666f) + 1.0f;
    } else {
        k = (t - 0.8f) * -1.6666666f * (t - 0.8f) + 1.0666666f;
    }
    pos.x = (to.x - from.x) * t + from.x;
    pos.y = (to.y - from.y) * k + from.y;
    pos.z = (to.z - from.z) * t + from.z;
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    idx2 = idx + 3;
    filesel_ModelPosSet(idx2, pos.x, pos.y, pos.z);
    rot.x = rot.y = rot.z = 0.0f;
    spin = t * 3.0f;
    rot.y = (spin - (s32)spin) * 360.0f;
    filesel_ModelRotSet(idx, rot.x, rot.y, rot.z);
    filesel_ModelRotSet(idx2, rot.x, rot.y, rot.z);
    if (max <= cur) {
        filesel_ModelPosSet(idx, to.x, to.y, to.z);
        filesel_ModelPosSet(idx2, to.x, to.y, to.z);
        filesel_ModelRotSet(idx, 0.0f, 0.0f, 0.0f);
        filesel_ModelRotSet(idx2, 0.0f, 0.0f, 0.0f);
        omDelObj(obj);
        return;
    }
    cur += 1.0f;
    filesel_ModelMove[idx].cnt = cur;
}

// Stop moving a model between points
void filesel_ModelPathStop(s32 index) {
    omDelObj(filesel_ModelMove[index].obj);
}

// Start moving a model between two points
omObjData *filesel_ModelPathStart(s32 index, f32 x, f32 y, f32 z, s32 dur) {
    f32 px;
    f32 py;
    f32 pz;
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_ModelPathUpdate);

    obj->work[0] = index;
    filesel_ModelMove[index].obj = obj;
    filesel_ModelMove[index].dur = dur;
    filesel_ModelMove[index].cnt = 0;
    filesel_ModelPosGet(index, &px, &py, &pz);
    HuVecCopyXYZ(&filesel_ModelMove[index].from, px, py, pz);
    HuVecCopyXYZ(&filesel_ModelMove[index].to, x, y, z);
    return obj;
}

// Clear the model animation slots
void filesel_AnimClear(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        filesel_AnimObj[i].obj = NULL;
    }
}

// Stop the animation of one model
void filesel_AnimStop(s32 index) {
    omDelObj(filesel_AnimObj[index].obj);
    filesel_AnimObj[index].obj = NULL;
}


// Move a chosen model forward
void filesel_AnimZoomUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    f32 rate;
    f32 t;
    s32 idx;

    idx = obj->work[0];
    obj = (omObjData *)idx;
    rate = (f32)filesel_AnimState[idx].unk00 / (f32)filesel_AnimState[idx].unk08;
    t = (rate > 1.0f) ? 1.0f : rate;
    HuVecCopy3F(&from, &filesel_AnimPath[idx].from);
    HuVecCopy3F(&to, &filesel_AnimPath[idx].to);
    HuVecCopyXYZ(&pos, (to.x - from.x) * t + from.x, (to.y - from.y) * t + from.y, (to.z - from.z) * t + from.z);
    filesel_ModelPosSet((s32)obj, pos.x, pos.y, pos.z);
    if (t > 1.0f) {
        filesel_AnimStop(idx);
    }
}

// Replace a model's animation with a new one
void filesel_AnimStart(s32 index, omObjFunc func) {
    omObjData *obj;

    if (filesel_AnimObj[index].obj != NULL) {
        omDelObj(filesel_AnimObj[index].obj);
    }
    obj = omAddObj(6, 0, 0, -1, func);
    obj->work[0] = index;
    filesel_AnimObj[index].obj = obj;
}

// Start bringing a model forward
void filesel_AnimZoomStart(s32 index, f32 x, f32 y, f32 z) {
    Vec from;
    Vec to;

    filesel_AnimStart(index, filesel_AnimZoomUpdate);
    filesel_ModelIdGet(index);
    filesel_ModelPosGet(index, &from.x, &from.y, &from.z);
    HuVecCopy3F(&from, &filesel_AnimPath[index].from);
    HuVecCopyXYZ(&to, x, y, z);
}

// Stop a model's animation and restore its size
void filesel_AnimReset(u32 index) {
    filesel_AnimStop(index);
    filesel_ModelScaleSet(index, 0.8f, 0.8f, 0.8f);
    filesel_ModelScaleSet(index + 3, 0.8f, 0.8f, 0.8f);
}

// Make a model grow and shrink
void filesel_AnimPulseUpdate(omObjData *obj) {
    f32 s;
    s32 idx;
    s32 ang;

    idx = obj->work[0];
    ang = filesel_AnimState[idx].unk00;
    ang += 27;
    if (ang > 360) {
        ang -= 360;
    }
    filesel_AnimState[idx].unk00 = ang;
    s = sindf(ang) * 0.1f;
    filesel_ModelScaleSet(idx, s + 0.8f, 0.8f - s, s + 0.8f);
    filesel_ModelScaleSet(idx + 3, s + 0.8f, 0.8f - s, s + 0.8f);
}

// Start the pulse on a model
void filesel_AnimPulseStart(u32 index) {
    filesel_AnimStart(index, filesel_AnimPulseUpdate);
    filesel_AnimState[index].unk00 = 0;
    filesel_ModelIdGet(index);
}

// Wobble a model, less and less, until its time is up.
void filesel_AnimWobbleUpdate(omObjData *obj) {
    f32 fade;
    f32 sx;
    f32 sy;
    f32 tmp;
    u32 idx;
    s32 cnt;
    s32 ang;
    s32 dur;

    idx = obj->work[0];
    obj = (omObjData *)idx;
    ang = filesel_AnimState[idx].unk04;
    cnt = filesel_AnimState[idx].unk00;
    dur = filesel_AnimState[idx].unk08;
    tmp = 1.0f - cnt * 0.022222223f;
    fade = (tmp < 0.0f) ? 0.0f : tmp;
    ang += 27;
    if (ang > 360.0f) {
        ang -= 360.0f;
    }
    sx = 0.0f;
    sy = 0.0f;
    if (cnt >= dur) {
        filesel_AnimReset((u32)obj);
    } else {
        sx = sindf(ang) * 0.3f * fade;
        sy = 1.0f / (sx + 1.0f) - 1.0f;
    }
    filesel_AnimState[idx].unk04 = ang;
    filesel_AnimState[idx].unk00 = cnt + 1;
    filesel_ModelScaleSet(idx, sx + 0.8f, sy + 0.8f, sx + 0.8f);
    filesel_ModelScaleSet(idx + 3, sx + 0.8f, sy + 0.8f, sx + 0.8f);
}

// Start the wobble of a file model whose file was erased.
void filesel_AnimWobbleStart(u32 index) {
    filesel_AnimStart(index, filesel_AnimWobbleUpdate);
    filesel_AnimState[index].unk08 = 45;
    filesel_AnimState[index].unk00 = 0;
    filesel_AnimState[index].unk04 = 0;
    filesel_ModelIdGet(index);
}

// Delete the animation object of a model
void filesel_AnimKill(s32 index) {
    omDelObj(filesel_AnimObj[index].obj);
    filesel_AnimObj[index].obj = NULL;
}

// Move a model along an arc to another place
void filesel_AnimHopUpdate(omObjData *obj) {
    Vec from;
    Vec to;
    Vec pos;
    f32 scale;
    f32 rate;
    f32 t;
    f32 h;
    s32 idx;
    s32 cnt;

    idx = obj->work[0];
    cnt = filesel_AnimState[idx].unk00;
    rate = (f32)cnt / (f32)filesel_AnimState[idx].unk08;
    t = rate;
    if (rate > 1.0f) {
        t = 1.0f;
    }
    h = (((t - 0.2f) * -1.6666666f * (t - 0.2f)) + 1.0666666f) - (-t + 1.0f);
    HuVecCopy3F(&from, &((FileselPath *)filesel_AnimObj[0].unk_04)[idx].from);
    HuVecCopy3F(&to, &((FileselPath *)filesel_AnimObj[0].unk_04)[idx].to);
    HuVecCopyXYZ(&pos, (to.x - from.x) * t + from.x,
                 (to.y - from.y) * t + h * 400.0f + from.y,
                 (to.z - from.z) * t + from.z);
    filesel_ModelPosSet(idx, pos.x, pos.y, pos.z);
    filesel_ModelPosSet(idx + 3, pos.x, pos.y, pos.z);
    scale = (t * 0.7f + 0.3f) * 0.8f;
    filesel_ModelScaleSet(idx, scale, scale, scale);
    filesel_ModelScaleSet(idx + 3, scale, scale, scale);
    cnt++;
    filesel_AnimState[idx].unk00 = cnt;
    if (rate > 1.0f) {
        filesel_AnimKill(idx);
    }
}

// Start moving a model to another file's place
void filesel_AnimHopStart(s32 from, s32 to, s32 dur) {
    Vec pts[3] = {
        { -400.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
        { 400.0f, 0.0f, 0.0f },
    };

    filesel_AnimStart(to, filesel_AnimHopUpdate);
    filesel_ModelIdGet(to);
    HuVecCopy3F(&filesel_AnimPath[to].from, &pts[from]);
    filesel_AnimPath[to].from.y += 100.0f;
    HuVecCopy3F(&filesel_AnimPath[to].to, &pts[to]);
    filesel_AnimState[to].unk00 = 0;
    filesel_AnimState[to].unk08 = dur;
}


// Ease the camera toward a new view
void filesel_CameraBlendUpdate(omObjData *obj) {
    Vec center;
    Vec rot;
    Vec pos;
    Vec at;
    Vec up;
    f32 dur;
    f32 cnt;
    f32 t;
    f32 zoom;

    dur = filesel_CameraBlend.dur;
    cnt = filesel_CameraBlend.cnt;
    HuVecCopy3F(&center, &filesel_CameraBlend.center);
    HuVecCopy3F(&rot, &filesel_CameraBlend.rot);
    t = cnt / dur;
    if (t > 1.0f) {
        t = 1.0f;
    }
    rot.x = t * -88.0f;
    zoom = ((1.0f - t) * 0.75f + 0.25f) * 3000.0f;
    HuVecCopy3F(&filesel_CameraBlend.center, &center);
    HuVecCopy3F(&filesel_CameraBlend.rot, &rot);
    filesel_CameraBlend.zoom = zoom;
    filesel_OrbitPosGet(&center, &rot, zoom, &pos, &at, &up);
    Hu3DCamSetPositionOrientation(0, &pos, &at, &up);
    Hu3DCamUpdateMtx(0);
    if (cnt == dur) {
        omDelObj(obj);
        return;
    }
    cnt += 1.0f;
    filesel_CameraBlend.cnt = cnt;
}

// Start easing the camera toward a new view
omObjData *filesel_CameraBlendStart(u32 dur) {
    omObjData *obj = omAddObj(6, 0, 0, -1, filesel_CameraBlendUpdate);

    obj->work[0] = 0;
    obj->work[1] = dur;
    obj->work[2] = 0;
    HuVecCopyXYZ(&filesel_CameraBlend.center, 0.0f, 200.0f, 0.0f);
    HuVecCopyXYZ(&filesel_CameraBlend.rot, 0.0f, 0.0f, 0.0f);
    filesel_CameraBlend.zoom = 3000.0f;
    filesel_CameraBlend.dur = dur;
    filesel_CameraBlend.cnt = 0;
    return obj;
}

// Clear the stick state
void filesel_StickClear(void) {
    filesel_StickHeld = 0;
    filesel_StickDir = 0;
}

// Get the direction the stick is held
s32 filesel_StickDirGet(s32 pad) {
    int sx = D_800CBB6E_main[pad];
    int sy = D_800D20A1_main[pad];
    s32 ax;
    s32 ay;
    s32 dir;

    if ((sx != 0) | (sy != 0)) {
        ax = (sx < 0) ? -sx : sx;
        ay = (sy < 0) ? -sy : sy;
        dir = (ay < ax)
                  ? ((ay * 2 < ax) ? ((sx < 0) ? 0x200 : 0x100)
                                   : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)))
                  : ((ax * 2 < ay) ? ((sy < 0) ? 0x400 : 0x800)
                                   : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)));
        if (filesel_StickHeld != dir || ++filesel_StickDir >= 9) {
            filesel_StickHeld = dir;
            filesel_StickDir = 0;
            return dir;
        }
    }
    return 0;
}

// Turn a tilt of the stick into a button press, once per tilt
s32 filesel_StickButtonsGet(s32 pad) {
    int sx = D_800CBB6E_main[pad];
    int sy = D_800D20A1_main[pad];
    s32 ax;
    s32 ay;
    s32 dir;

    if (filesel_StickHeld != 0) {
        if ((sx == 0) & (sy == 0)) {
            filesel_StickHeld = 0;
        }
        return 0;
    }
    if ((sx != 0) | (sy != 0)) {
        ax = (sx < 0) ? -sx : sx;
        ay = (sy < 0) ? -sy : sy;
        filesel_StickHeld = (ay < ax)
                                 ? ((ay * 2 < ax) ? ((sx < 0) ? 0x200 : 0x100)
                                                  : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)))
                                 : ((ax * 2 < ay) ? ((sy < 0) ? 0x400 : 0x800)
                                                  : ((sy > 0) ? ((sx < 0) ? 0xA00 : 0x900) : ((sx < 0) ? 0x600 : 0x500)));
    }
    return filesel_StickHeld;
}

extern s8 D_800D09A9_main;

// Read the three save files
void filesel_FilesRead(void) {
    u32 i;

    *(s32 *)filesel_Files[2].lastFileNo = 0;
    for (i = 0; (s32)i < 3; i++) {
        SLCurBoxNoSet(i);
        SLLoadCommon();
        if (GwCommon.unk_00 == 0x91 && (u8)D_800D09A9_main == i) {
            *(s32 *)filesel_Files[2].lastFileNo = i;
        }
        filesel_FileInfoClear(i);
        filesel_FileInfoRead(i);
    }
}

// Clear the story summary of a file, then fill it in if a story game is saved (flag 0x18).
void filesel_StorySummaryRead(s32 fileNo) {
    u8 boardNo;
    u8 boardFlags;
    s8 n;

    filesel_Files[fileNo].story.chr = 0;
    filesel_Files[fileNo].story.boardFlags = 0;
    filesel_Files[fileNo].story.boardNo = 0;
    filesel_Files[fileNo].story.length = 0;
    filesel_Files[fileNo].story.turn = 99;
    filesel_Files[fileNo].story.total = 99;
    filesel_Files[fileNo].story.difficulty = 0;
    filesel_Files[fileNo].story.stage = 0;
    if (_CheckFlag(0x18) != 0) {
        filesel_StoryFlagCheck();
        filesel_Files[fileNo].story.chr = GwStory.unk1;
        filesel_Files[fileNo].story.stage = GwStory.unk0;
        filesel_StoryProgressGet(GwStory.unk0, &boardNo, &boardFlags);
        filesel_Files[fileNo].story.boardFlags = boardFlags;
        filesel_Files[fileNo].story.boardNo = boardNo;
        filesel_Files[fileNo].story.length = (GwSystem.current_turn < 4) ? GwSystem.current_game_length : 3;
        filesel_Files[fileNo].story.turn = ((n = GwSystem.current_turn) < 100) ? n : 99;
        filesel_Files[fileNo].story.total = ((n = GwSystem.total_turns) < 100) ? n : 99;
        filesel_Files[fileNo].story.difficulty = GwStory.unk2;
    }
}

void SLLoadBoard(void);

// Clear the board game summary of a file, then fill it in if a board game is saved (flag 0x16).
void filesel_BoardSummaryRead(s32 fileNo) {
    s8 n;

    filesel_Files[fileNo].summary[1].mode = 0;
    filesel_Files[fileNo].summary[1].board = 0;
    filesel_Files[fileNo].summary[1].length = 0;
    filesel_Files[fileNo].summary[1].turn = 0;
    filesel_Files[fileNo].summary[1].total = 99;
    if (_CheckFlag(0x16) != 0) {
        SLLoadBoard();
        filesel_Files[fileNo].summary[1].order[0] = 0;
        filesel_Files[fileNo].summary[1].order[1] = 1;
        filesel_Files[fileNo].summary[1].order[2] = 2;
        filesel_Files[fileNo].summary[1].order[3] = 3;
        filesel_Files[fileNo].summary[1].mode = (GwSystem.playMode ^ 1) & 1;
        filesel_Files[fileNo].summary[1].board = GwSystem.current_board_index;
        filesel_Files[fileNo].summary[1].length = (GwSystem.current_turn < 4) ? GwSystem.current_game_length : 3;
        filesel_Files[fileNo].summary[1].turn = ((n = GwSystem.current_turn) < 100) ? n : 99;
        filesel_Files[fileNo].summary[1].total = ((n = GwSystem.total_turns) < 100) ? n : 99;
    }
}

// Clear the duel summary of a file, then fill it in if a duel is saved (flag 0x17).
void filesel_DuelSummaryRead(s32 fileNo) {
    s8 n;

    filesel_Files[fileNo].summary[0].mode = 0;
    filesel_Files[fileNo].summary[0].board = 0;
    filesel_Files[fileNo].summary[0].length = 0;
    filesel_Files[fileNo].summary[0].turn = 0;
    filesel_Files[fileNo].summary[0].total = 99;
    if (_CheckFlag(0x17) != 0) {
        SLLoadDuel();
        filesel_Files[fileNo].summary[0].order[0] = 0;
        filesel_Files[fileNo].summary[0].order[1] = 1;
        filesel_Files[fileNo].summary[0].order[2] = 2;
        filesel_Files[fileNo].summary[0].order[3] = 3;
        filesel_Files[fileNo].summary[0].mode = (((u8)GwSystem.playMode >> 1) ^ 1) & 1;
        filesel_Files[fileNo].summary[0].board = GwSystem.current_board_index;
        filesel_Files[fileNo].summary[0].length = (GwSystem.current_turn < 4) ? GwSystem.current_game_length : 3;
        filesel_Files[fileNo].summary[0].turn = ((n = GwSystem.current_turn) < 100) ? n : 99;
        filesel_Files[fileNo].summary[0].total = ((n = GwSystem.total_turns) < 100) ? n : 99;
    }
}

// Copy the loaded save into the file's information
void filesel_FileInfoRead(u32 file) {
    s32 i;

    filesel_Files[file].valid = GwCommon.unk_00;
    if (filesel_Files[file].valid == 0x91) {
        for (i = 0; i < 10; i += 2) {
            filesel_Files[file].name[i] = (&GwCommon.flag[9])[i];
            filesel_Files[file].name[i + 1] = (&GwCommon.flag[10])[i];
        }
        if ((filesel_Files[file].name[0] | filesel_Files[file].name[1]) == 0) {
            filesel_Files[file].valid = 0;
        }
    } else {
        filesel_Files[file].name[1] = 0;
        filesel_Files[file].name[0] = 0;
    }
    filesel_StorySummaryRead(file);
    filesel_BoardSummaryRead(file);
    filesel_DuelSummaryRead(file);
}

extern u8 D_800D20EC_main;

// Clear a file's name, then copy it from the loaded save unless that save is marked as bad.
void filesel_FileInfoClear(s32 file) {
    s32 i;
    s32 mask;

    for (i = 0; i < 0x10; i++) {
        filesel_Files[file].name[i] = 0;
    }
    switch (file) {
        case 0:
            mask = 1;
            break;
        case 1:
            mask = 2;
            break;
        case 2:
            mask = 4;
            break;
        default:
            mask = 7;
            break;
    }
    if ((*(s32 *)&filesel_FileErrorF[file] = (D_800D20EC_main & mask) != 0)) {
        for (i = 0; i < 10; i++) {
            filesel_Files[file].name[i] = 0;
        }
    } else {
        for (i = 0; i < 10; i += 2) {
            if ((u16)((&GwCommon.flag[9])[i] << 8 | (&GwCommon.flag[10])[i]) == 0) {
                break;
            }
            filesel_Files[file].name[i] = (&GwCommon.flag[9])[i];
            filesel_Files[file].name[i + 1] = (&GwCommon.flag[10])[i];
        }
        filesel_Files[file].name[i] = filesel_Files[file].name[i + 1] = 0;
    }
    if ((u16)(filesel_Files[file].name[0] << 8 | filesel_Files[file].name[1]) == 0) {
        bzero(filesel_Files[file].name, 0x20);
    }
}

// Set the name of a file
s32 filesel_FileNameSet(s32 fileNo, u8 *name) {
    s32 i;

    for (i = 0; i < 10; i++) {
        filesel_Files[fileNo].name[i] = name[i];
    }

    // terminate string
    filesel_Files[fileNo].name[i] = '\0';
    filesel_Files[fileNo].name[i + 1] = '\0';
    return i;
}

// Get the name of a file
s32 filesel_FileNameGet(s32 file, u8 *out) {
    s32 i;

    for (i = 0; i < 10; i += 2) {
        if ((u16)(filesel_Files[file].name[i] << 8 | filesel_Files[file].name[i + 1]) == 0) {
            break;
        }
        out[i] = filesel_Files[file].name[i];
        out[i + 1] = filesel_Files[file].name[i + 1];
    }
    out[i] = 0;
    out[i + 1] = 0;
    return i;
}

extern s8 D_800D09A9_main;

// Write a file's name to the save
void filesel_FileNameSave(u32 file) {
    SLCurBoxNoSet(file);
    SLLoadCommon();
    bcopy(filesel_Files[file].name, &GwCommon.flag[9], 10);
    D_800D09A9_main = file;
    SLSaveCommon(1);
}

// Count the two-byte characters of a name
s32 filesel_NameLengthGet(u8 *name) {
    s32 i;
    s32 count;
    u8 *c;

    for (i = 0, count = 0; i < 10; i += 2, count++) {
        s32 high;

        c = name + i;
        high = c[0] << 8;
        if ((c[1] | high) == 0) {
            break;
        }
    }
    c = name + i;
    c[1] = 0;
    c[0] = 0;
    return count;
}

// Rumble the first controller in short bursts
void filesel_RumbleUpdate(omObjData *obj) {
    s32 *counter;
    s32 next;

    if (filesel_RumbleTimer == 0) {
        RepeatVibrator(0, 5, 0, 5);
    }
    counter = &filesel_RumbleTimer;
    if (*counter < 11) {
        next = *counter + 1;
    } else {
        next = 0;
    }
    *counter = next;
}

// Start the rumbling
void filesel_RumbleStart(void) {
    filesel_RumbleTimer = 0;
    omAddObj(6, 0, 0, -1, filesel_RumbleUpdate);
}

// Get the board number and flags shown for a story stage; bit 1 of the flags means a duel
// map.
void filesel_StoryProgressGet(s32 index, u8 *outA, u8 *outB) {
    *outA = filesel_StoryProgressTbl[0].board;
    *outB = filesel_StoryProgressTbl[0].flags;
    if (_CheckFlag(0x18)) {
        if (_CheckFlag(0x28)) {
            *outA = filesel_StoryProgressTbl[index].board;
            *outB = filesel_StoryProgressTbl[index].flags;
        } else {
            *outA = filesel_StoryProgressTbl[index - 1].board;
            *outB = filesel_StoryProgressTbl[index - 1].flags;
        }
    }
}

// Set a story flag if the story is at its start
void filesel_StoryFlagCheck(void) {
    SLLoadStory();
    if ((GwStory.unk0 == 0) && (_CheckFlag(0x18) != 0)) {
        _SetFlag(0x28);
    }
}
