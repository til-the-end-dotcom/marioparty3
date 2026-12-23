// Title screen and opening demo (overlay opening).
//
// Event 0 is the title screen. Event 1 is the story told when Story Mode starts: the
// Millennium Star, the six characters, the stamp card and Baby Bowser, with message windows.
// Event 2 is a shorter version shown after the boot logos: its messages go on by themselves and
// most sound effects are left out. The things on screen are kept in numbered slots for sprites,
// models, windows and effect objects, with a small helper for each operation.

#include "common.h"
#include "../ovl_80_shared_board/FA250.h"

void opSystemsInit(void);
void opShakeInit(void);
void opCameraInit(void);
void opDemoObjSlotInit(void);
void opContErrorCreate(void);

extern Vec opShakeViewEye;
extern Vec opShakeViewTarget;
extern RectF opScissorRect;
typedef struct {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ f32 strength;
    /* 0x08 */ s32 frame;
    /* 0x0C */ s32 length;
    /* 0x10 */ s32 side;
} OpShake;

extern OpShake opShake;
extern s32 opDemoEndF;
typedef struct OpAnimSlot {
    /* 0x00 */ s16 id;
} OpAnimSlot;

extern OpAnimSlot opAnimSlot[];
extern s32 opRandSeed;
extern s16 opBackAnim;
extern u16 opBackSpr;
typedef struct {
    /* 0x00 */ s16 anim;
    /* 0x02 */ u16 esprite;
} OpContError;

extern OpContError opContErrorEsp;

typedef struct OpWinSlot {
    /* 0x00 */ s16 winId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 mesCopy;
    /* 0x08 */ s32 type;
} OpWinSlot; // sizeof 0xC

typedef struct OpEspSlot {
    /* 0x00 */ s16 espId;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 alpha;
    /* 0x19 */ char unk_19[3];
} OpEspSlot; // sizeof 0x1C

extern OpWinSlot opWinSlot[];
extern OpEspSlot opEspSlot[];

typedef struct OpModelSlot {
    /* 0x00 */ s16 modelId;
    /* 0x02 */ s16 motionId;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} OpModelSlot; // sizeof 0x2C

extern OpModelSlot opModelSlot[];

void opCameraApply(void);

void opModelKillAll(void);

void opSprKillAll(void);

void opSprDispOff(s32 slot);

void opSprDispOn(s32 slot);

void opDemoCreate(void);
void opObjectInit(void);

void opObjectInit(void);
void opTitleCreate(void);

void opSprSlotInit(void);
void opModelSlotInit(void);
void opWinTblInit(void);

void opWinKillAll(void);
void opShakeKill(void);
void opContErrorKill(void);
void opDemoObjKillAll(void);
void opWipeKill(s32 index);

void opEspKill(s32 index);
void opAnimKill(s32 index);

void espTPLvlSet(u16, s16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void espPriSet(u16, s32);

void Hu3DMotionAttrChange(s16, s16, s16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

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

void opWinCreate(s32 idx, u32 data, s16 x, s16 y, s16 w, s16 h, s16 type);

void opEspCreate(s32 index, s16 animSlot);

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
    /* 0x18 */ Vec up;
    /* 0x24 */ omObjData *obj;
} OpCamera;

extern OpCamera opCamera;

void opDemoObjKill(s32 index);

void opModelKill(s32 index);

void opSprKill(s32 slot);

extern Process *opMainProc;
void opEventInit(void);
void opDemoMain(void);

extern Process *opMainProc;
void opEventInit(void);
void opTitleMain(void);

void opTitleSprMain(void);

void opDemoEvent(void);

typedef struct OpMtxObj {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec unk1C;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec unk40;
    /* 0x4C */ char unk4C[0xC];
    /* 0x58 */ Mtx mtx;
} OpMtxObj;

typedef struct OpDemoObj {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 time;
    /* 0x08 */ s32 maxTime;
    /* 0x0C */ union {
        u8 color[4];
        s32 model;
        struct {
            /* 0x0C */ s32 model;
            /* 0x10 */ s16 fxModel;
            /* 0x12 */ char unk_12[2];
            /* 0x14 */ Vec pos;
            /* 0x20 */ f32 scale;
        } eff;
        struct {
            /* 0x0C */ s32 model;
            /* 0x10 */ Vec pos;
            /* 0x1C */ f32 amplitude;
            /* 0x20 */ f32 angle;
        } star;
        struct {
            /* 0x0C */ s32 model;
            /* 0x10 */ Vec start;
            /* 0x1C */ Vec end;
            /* 0x28 */ Vec waveAngle;
        } move;
        struct {
            /* 0x0C */ s32 model;
            /* 0x10 */ s32 onceMotion;
            /* 0x14 */ s32 loopMotion;
        } mot;
        struct {
            /* 0x0C */ s32 model;
            /* 0x10 */ char unk10[4];
            /* 0x14 */ f32 angle;
            /* 0x18 */ f32 amplitude;
            /* 0x1C */ Vec from;
            /* 0x28 */ Vec pos;
            /* 0x34 */ struct OpMtxObj *starNode;
            /* 0x38 */ struct OpMtxObj *shadowNode;
        } pair;
        char unk_0C[0x30];
    } u;
} OpDemoObj; // sizeof 0x3C

extern OpDemoObj opDemoObj[];

typedef struct OpSwirlParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 life;
    /* 0x08 */ f32 size;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 dirY;
    /* 0x2C */ f32 dirXZ;
} OpSwirlParticle; // size 0x30

typedef struct OpSwirlWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 lifeStep;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ OpSwirlParticle *particles;
} OpSwirlWork;

void opWinKill(s32 index);

s32 GMesStrConvertCall(void *, void *);

typedef struct OpeningSprSlot {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 id;
} OpeningSprSlot;
extern OpeningSprSlot HuTexAnimCharSlot[];
extern OpeningSprSlot HuCharTexAnimTbl[];

void opCameraStop(void);
void opCameraMain(void);

typedef struct {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ s32 time;
    /* 0x0C */ s32 color;
} OpDemoSprPos;

extern Vec opViewScene1[];
extern Vec opViewScene2[];
extern Vec opDemoBasePos;
extern Vec opDemoCameraTarget;
OpMtxObj *Hu3DModelObjGroupGet(s16 model, s32 arg1);
void opShakeStart(s32 frames, f32 strength);
void opCameraStart(Vec *pos, Vec *target);
void opCameraGet(f32 *posX, f32 *posY, f32 *posZ, f32 *targetX, f32 *targetY, f32 *targetZ);
void opCameraSet(f32 posX, f32 posY, f32 posZ, f32 targetX, f32 targetY, f32 targetZ);
f32 opAngleGet(f32 fromX, f32 fromZ, f32 toX, f32 toZ);
f32 opAngleStep(f32 current, f32 target, f32 step);
f32 opAngleBlend(f32 current, f32 dirX, f32 dirZ, f32 rate);
void opDemoLightShow(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void opRandUpdate(void);
u32 opRandMod(u32 max);
void opDemoMotionCycleCreate(s32 index, s32 model, s32 onceMotion, s32 loopMotion, s32 time, s32 maxTime);
void opDemoMotionReplayCreate(s32 index, s32 model, s32 time, s32 maxTime);
void opDemoFlyInCreate(s32 index, s32 model, Vec *from, Vec *pos, s32 starName, s32 shadowName);
void opDemoFlyOutStart(s32 index, f32 x, f32 y, f32 z, s32 maxTime);
void opDemoWanderCreate(s32 index, s32 model, f32 x, f32 y, f32 z);
void opContErrorDispOn(void);
void opDemoCharCreate(s32 index, s32 dataNum, f32 x, f32 y, f32 z);
void opDemoEndSet(s32 value);
void opDemoGuideInEffCreate(s32 index, s32 model);
void opDemoOutEffCreate(s32 index, s32 model);
void opDemoShadowCreate(s32 index, f32 x, f32 y, f32 z);
void opDemoStarWaitCreate(s32 index, s32 model, f32 x, f32 y, f32 z, f32 amplitude, s32 maxTime);
void opSleep(s32 frames);
void opWipeInCreate(s32 index, s32 maxTime);
void opWipeOutCreate(s32 index, s32 maxTime);
void opWipeWhiteInCreate(s32 slot, s32 maxTime);
void opWipeWhiteOutCreate(s32 slot, s32 maxTime);
f32 sindf(f32 angle);
f32 cosdf(f32 angle);
f32 opAngleDirBlend(f32 fromX, f32 fromZ, f32 toX, f32 toZ, f32 rate);
void Hu3DMtxCopy(Mtx *, Mtx *);
void espColorSet(u16, s32, s32, s32);
void opSprPosSet(s32 slot, s32 x, s32 y);
void HuMtxScaleF(Mtx *, f32, f32, f32);
void HuMtxTransF(Mtx *, f32, f32, f32);

typedef s16 (*OptionDraw6)(u32, s16, s16, s16, s16, s16);
typedef s16 (*OptionDraw4)(u32, s16, s16, s16);
s16 opWinType0Create(s32, s16, s16, s16, s16);
s16 opWinType1Create(s32, s16, s16, s16, s16);
s16 opWinType2Create(s32, s16, s16, s16, s16);
s16 opWinHelpCreate(s32, s16, s16);
s16 opWinHelpCreateB(s32, s16, s16);
s16 opWinChoiceCreate(s32, s16, s16);

// Clear the sprite, model and window tables.
void opSystemsInit(void) {
    opSprSlotInit();
    opModelSlotInit();
    opWinTblInit();
}

// Clear the sprite and animation tables.
void opSprSlotInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        opAnimSlot[i].id = -1;
        opEspSlot[i].espId = -1;
        opEspSlot[i].x = opEspSlot[i].y = 0;
        opEspSlot[i].scaleX = opEspSlot[i].scaleY = 0.0f;
        opEspSlot[i].unk_14 = 0.0f;
        opEspSlot[i].alpha = 255;
    }
}

// Get the animation number held in a slot.
s16 opAnimIdGet(s32 slot) {
    return opAnimSlot[slot].id;
}

// Get the sprite number held in a slot.
s16 opEspIdGet(s32 slot) {
    return opEspSlot[slot].espId;
}

// Load an animation into a slot.
void opAnimCreate(s32 slot, s32 dataNum) {
    opAnimSlot[slot].id = espFileLoad(dataNum);
}

// Free an animation slot.
void opAnimKill(s32 index) {
    if (opAnimSlot[index].id != -1) {
        HuSprKill(opAnimSlot[index].id);
    }
    opAnimSlot[index].id = -1;
}

// Create a sprite in a slot.
void opEspCreate(s32 index, s16 animSlot) {
    opEspSlot[index].espId = InitEspriteSlot(opAnimSlot[animSlot].id, 0, 0);
    opSprPosSet(index, 160, 120);
}

// Free a sprite slot.
void opEspKill(s32 index) {
    if (opEspSlot[index].espId != -1) {
        espKill(opEspSlot[index].espId);
    }
    opEspSlot[index].espId = -1;
}

// Load a picture and create its sprite.
void opSprCreate(s32 slot, s32 dataNum) {
    opAnimCreate(slot, dataNum);
    opEspCreate(slot, slot);
}

// Create a background sprite.
void opSprBGCreate(s32 index, s32 dataNum) {
    opSprCreate(index, dataNum);
    espAttrSet(opEspSlot[index].espId, 0x4000);
}

// Free a sprite and its picture.
void opSprKill(s32 slot) {
    opEspKill(slot);
    opAnimKill(slot);
}

// Free every sprite.
void opSprKillAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        opSprKill(i);
    }
}

// Show a sprite.
void opSprDispOn(s32 slot) {
    espDispOn(opEspSlot[slot].espId);
}

// Hide a sprite.
void opSprDispOff(s32 slot) {
    espDispOff(opEspSlot[slot].espId);
}

// Show a background sprite.
void opSprBGDispOn(s32 slot) {
    opSprDispOn(slot);
}

// Hide a background sprite.
void opSprBGDispOff(s32 slot) {
    opSprDispOff(slot);
}

// Move a sprite.
void opSprPosSet(s32 slot, s32 x, s32 y) {
    opEspSlot[slot].x = x;
    opEspSlot[slot].y = y;
    espPosSet(opEspSlot[slot].espId, x, y);
}

// Get a sprite's position.
void opSprPosGet(s32 slot, s32 *x, s32 *y) {
    *x = opEspSlot[slot].x;
    *y = opEspSlot[slot].y;
}

// Scale a sprite.
void opSprScaleSet(s32 slot, f32 x, f32 y) {
    opEspSlot[slot].scaleX = x;
    opEspSlot[slot].scaleY = y;
    espScaleSet(opEspSlot[slot].espId, x, y);
}

// Set a sprite's transparency.
void opSprAlphaSet(s32 slot, u16 level) {
    espTPLvlSet(opEspSlot[slot].espId, level);
}

// Set sprite flags.
void opSprAttrSet(s32 slot, u16 attr) {
    espAttrSet(opEspSlot[slot].espId, attr);
}

// Clear sprite flags.
void opSprAttrReset(s32 slot, u16 attr) {
    espAttrReset(opEspSlot[slot].espId, attr);
}

// Set the drawing priority of a sprite.
void opEspPrioSet(s32 slot, u16 prio) {
    espPriSet(opEspSlot[slot].espId, prio);
}

// Set the animation and frame of a sprite.
void opEspBankSet(s32 slot, u16 anim, u16 frame) {
    espAnimTypeSet(opEspSlot[slot].espId, 1);
    espAnimFrameSet(opEspSlot[slot].espId, anim, frame);
}

// Clear the model table.
void opModelSlotInit(void) {
    s32 i;

    for (i = 0; i < 160; i++) {
        opModelSlot[i].modelId = -1;
        opModelSlot[i].motionId = -1;
    }
}

// Load a model into a slot.
void opModelCreate(s32 slot, s32 dataNum, s32 attr) {
    s16 model = ModelRead3(dataNum, attr);

    opModelSlot[slot].modelId = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
}

// Load a motion into a slot.
void opMotionCreate(s32 index, s32 dataNum, s32 motion) {
    void *data;

    if (motion == -1) {
        motion = 0x6AD;
    }
    data = DataRead(dataNum);
    opModelSlot[index].motionId = Hu3DMotionCreate(data, (s16)motion);
    DataClose(data);
}

// Free a model slot.
void opModelKill(s32 index) {
    if (opModelSlot[index].modelId != -1) {
        Hu3DModelKill(opModelSlot[index].modelId);
        opModelSlot[index].modelId = -1;
    }
    if (opModelSlot[index].motionId != -1) {
        Hu3DMotionKill(opModelSlot[index].motionId);
        opModelSlot[index].motionId = -1;
    }
}

// Free every model.
void opModelKillAll(void) {
    s32 i;

    for (i = 0; i < 160; i++) {
        opModelKill(i);
    }
}

// Get the model number held in a slot.
s16 opModelIdGet(s32 slot) {
    return opModelSlot[slot].modelId;
}

// Get the motion number held in a slot.
s16 opMotionIdGet(s32 slot) {
    return opModelSlot[slot].motionId;
}

// Turn a model.
void opModelRotSet(s32 slot, f32 x, f32 y, f32 z) {
    opModelSlot[slot].rot.x = x;
    opModelSlot[slot].rot.y = y;
    opModelSlot[slot].rot.z = z;
    Hu3DModelRotSet(opModelSlot[slot].modelId, x, y, z);
}

// Move a model.
void opModelPosSet(s32 slot, f32 x, f32 y, f32 z) {
    opModelSlot[slot].pos[0] = x;
    opModelSlot[slot].pos[1] = y;
    opModelSlot[slot].pos[2] = z;
    Hu3DModelPosSet(opModelSlot[slot].modelId, x, y, z);
}

// Scale a model.
void opModelScaleSet(s32 slot, f32 x, f32 y, f32 z) {
    opModelSlot[slot].scale.x = x;
    opModelSlot[slot].scale.y = y;
    opModelSlot[slot].scale.z = z;
    Hu3DModelScaleSet(opModelSlot[slot].modelId, x, y, z);
}

// Get a model's position.
void opModelPosGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = opModelSlot[slot].pos[0];
    *y = opModelSlot[slot].pos[1];
    *z = opModelSlot[slot].pos[2];
}

// Get a model's angles.
void opModelRotGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = opModelSlot[slot].rot.x;
    *y = opModelSlot[slot].rot.y;
    *z = opModelSlot[slot].rot.z;
}

// Get a model's scale.
void opModelScaleGet(s32 slot, f32 *x, f32 *y, f32 *z) {
    *x = opModelSlot[slot].scale.x;
    *y = opModelSlot[slot].scale.y;
    *z = opModelSlot[slot].scale.z;
}

// Hide a model.
void opModelDispOff(s32 slot) {
    Hu3DModelAttrChange(opModelSlot[slot].modelId, 4, 4);
}

// Show a model.
void opModelDispOn(s32 slot) {
    Hu3DModelAttrChange(opModelSlot[slot].modelId, 4, 0);
}

// Replace the animation flags of a model.
void opMotionFlagSet(s32 slot, s16 attr) {
    Hu3DMotionAttrChange(opModelSlot[slot].modelId, -1, attr);
}

// Blend a model into another motion.
void opMotionShiftSet(s32 slot, s32 motion, s16 start, s16 end, s16 attr) {
    Hu3DMotionShiftSet(opModelSlot[slot].modelId, opModelSlot[motion].motionId, start, end, attr);
}

// Clear some animation flags of a model.
void opMotionFlagReset(s32 slot, s16 attr) {
    Hu3DMotionAttrChange(opModelSlot[slot].modelId, attr, 0);
}

// Set a model's animation speed.
void opMotionSpeedSet(s32 slot, f32 speed) {
    Hu3DMotionSpeedSet(opModelSlot[slot].modelId, speed);
}

// Set a model's animation frame.
void opMotionTimeSet(s32 index, u32 frame) {
    Hu3DMotionTimeSet(opModelSlot[index].modelId, frame);
}

// Wait until a model's motion has finished.
void opMotionEndWait(s32 index) {
    while (HmfModelData[opModelSlot[index].modelId].motionTime != Hu3DMotionData[HmfModelData[opModelSlot[index].modelId].motionNo].unk02) {
        HuPrcVSleep();
    }
}

// Check whether a model's motion has finished.
s32 opMotionEndCheck(s32 index) {
    s16 model = opModelSlot[index].modelId;

    if (HmfModelData[model].motionTime == Hu3DMotionData[HmfModelData[model].motionNo].unk02) {
        return 1;
    }
    return 0;
}

// Give a model a motion.
void opMotionSet(s32 index, s32 motion, s16 attr) {
    s16 model = opModelIdGet(index);
    s16 motionId = opMotionIdGet(motion);

    Hu3DMotionSet(model, motionId);
    Hu3DMotionAttrChange(model, -1, attr);
}

// Show a full screen background picture.
void opBackCreate(s32 fileId) {
    opBackAnim = espFileLoad(fileId);
    opBackSpr = InitEspriteSlot(opBackAnim, 0, 0);
    espAttrSet(opBackSpr, 0x4000);
    espPosSet(opBackSpr, 160, 120);
}

// Remove the background picture.
void opBackKill(void) {
    espKill(opBackSpr);
    HuSprKill(opBackAnim);
}

// If data is a pointer to message text rather than a message number, copy the text to its own heap
// block and return the copy; otherwise return data as it is.
void *opMesDup(void *data) {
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

// Create a window of one of several types with its text.
void opWinCreate(s32 idx, u32 data, s16 x, s16 y, s16 w, s16 h, s16 type) {
    u32 ptr;
    s16 id;

    switch (type) {
        case 1:
            ptr = opMesDup(data);
            id = ((OptionDraw6)opWinType1Create)(ptr, x, y, w, h, type);
            break;
        case 2:
            ptr = opMesDup(data);
            id = ((OptionDraw6)opWinType2Create)(ptr, x, y, w, h, type);
            break;
        case 3:
            ptr = opMesDup(data);
            id = ((OptionDraw4)opWinHelpCreate)(ptr, x, y, type);
            break;
        case 4:
            /* This single-pass loop has no effect of its own; it is needed to match. */
            do {
                ptr = opMesDup(data);
                id = ((OptionDraw4)opWinHelpCreateB)(ptr, x, y, type);
            } while (0);
            break;
        case 5:
            ptr = opMesDup(data);
            id = ((OptionDraw4)opWinChoiceCreate)(ptr, x, y, type);
            break;
        case 0:
        default:
            ptr = opMesDup(data);
            id = ((OptionDraw6)opWinType0Create)(ptr, x, y, w, h, type);
            break;
    }
    if (ptr > 0x80000000) {
        opWinSlot[idx].mesCopy = ptr;
    }
    opWinSlot[idx].winId = id;
}

// Create a message window.
s16 opWinType0Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 opWinType1Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 opWinType2Create(s32 mesNum, s16 x, s16 y, s16 width, s16 height) {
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
s16 opWinHelpCreate(s32 mesNum, s16 x, s16 y) {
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
s16 opWinHelpCreateB(s32 mesNum, s16 x, s16 y) {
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
s16 opWinChoiceCreate(s32 mesNum, s16 x, s16 y) {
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
void opWinTblInit(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        opWinSlot[i].winId = -1;
        opWinSlot[i].mesCopy = 0;
    }
}

// Delete one window and free its copy of the text. The branch for type 3 is never taken, since
// nothing in this overlay sets the type.
void opWinKill(s32 index) {
    if (opWinSlot[index].type == 3) {
        HuWinStyledClose(opWinSlot[index].winId, 1);
        HuWinStyledKill(opWinSlot[index].winId);
    } else {
        HuWinDispOff(opWinSlot[index].winId);
        HuWinKill(opWinSlot[index].winId);
        opWinSlot[index].winId = -1;
    }
    if (opWinSlot[index].mesCopy != 0) {
        HuMemDelayedFree((void *)opWinSlot[index].mesCopy);
        opWinSlot[index].mesCopy = 0;
    }
}

// Delete every window.
void opWinKillAll(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (opWinSlot[i].winId != -1) {
            opWinKill(i);
        }
    }
}

// Set the size scale of a window.
void opWinScaleSet(s32 slot, f32 scaleX, f32 scaleY) {
    HuWinScaleSet(opWinSlot[slot].winId, scaleX, scaleY);
}

// Move a window.
void opWinPosSet(s32 slot, f32 x, f32 y) {
    HuWinPosSet(opWinSlot[slot].winId, (s16)(s32)x, (s16)(s32)y);
}

// Show a window.
void opWinDispOn(s32 slot) {
    HuWinDispOn(opWinSlot[slot].winId);
}

// Hide a window.
void opWinDispOff(s32 slot) {
    HuWinDispOff(opWinSlot[slot].winId);
}

// Replace the text of a window.
void opWinMesSet(s32 slot, u32 mesNum) {
    u32 win;

    HuWinMesClear(opWinSlot[slot].winId);
    if (opWinSlot[slot].mesCopy != 0) {
        HuMemDelayedFree(opWinSlot[slot].mesCopy);
        opWinSlot[slot].mesCopy = 0;
    }

    win = opMesDup(mesNum);
    // pointer check
    if (win > 0x80000000U) {
        opWinSlot[slot].mesCopy = win;
    }
    HuWinMesSet(opWinSlot[slot].winId, win, -1, -1);
}

// Set a string to be inserted into a window's text.
void opWinInsertMesSet(s32 slot, s8 insertNo, s32 mesNum) {
    HuWinInsertMesSetStrip(opWinSlot[slot].winId, mesNum, insertNo);
}

// Wait for a choice to be made in a window.
void opWinChoiceWait(s32 slot, s16 defaultChoice, s32 flags) {
    HuWinChoiceWait(opWinSlot[slot].winId, defaultChoice, flags);
}

// Get the game window number of a table entry.
s16 opWinIdGet(s32 slot) {
    return opWinSlot[slot].winId;
}

// Wait until a window has printed its text.
void opWinMesWait(s32 index) {
    while (HuWinStatGet(opWinSlot[index].winId) != 0) {
        HuPrcVSleep();
    }
}

// Wait until one of the given buttons is pressed.
void opPadWait(s32 buttons) {
    do {
        HuPrcVSleep();
    } while (!(buttons & *HuPadBtnDown));
}

// Set the drawing priority of a window.
void opWinPriSet(s32 slot, s16 prio) {
    HuWinPriSet(opWinSlot[slot].winId, prio);
}

typedef struct OpeningDebugCam {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec at;
    /* 0x20 */ Vec up;
} OpeningDebugCam;

// Developer aid: print a number on screen until A, B, Start or R is pressed. While Z is held, show
// the camera position, target and up direction instead.
u16 opDebugWait(s32 value) {
    char buf[256];
    OpeningDebugCam *cam;

    HuPrcSleep(3);
    while (TRUE) {
        if (HuPadBtnDown[0] & 0xD010) {
            sprintf(buf, "\n%d\n", value);
            break;
        }
        if (HuPadBtnDown[0] & 0x2000) {
            cam = *(OpeningDebugCam **)((u8 *)HmfModelData[gCameraList->modelNo].hmf + 0xBC);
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

// Set up the tables, camera and background for the demo.
void opDemoEventSetup(void) {
    opSystemsInit();
    opCameraInit();
    CameraViewportSet(0, &opShakeViewEye, &opShakeViewTarget);
    CameraScissorSet(0, &opScissorRect);
    MBBackDataInit((u32)hvq_data_ROM_START);
    opDemoObjSlotInit();
    opShakeInit();
    opContErrorCreate();
}

// Create the message window at the bottom of the screen.
void opWinMesCreate(s32 slot, s32 mesNum) {
    opWinCreate(slot, mesNum, 0xA0, 0xC2, 0, 0, 4);
}

// Create the sprites used by the demo.
static inline void opDemoSprInit(void) {
    OpDemoSprPos pos[10] = {
        { 20, 20, 3, 0xFFFFFF00 },
        { 50, 180, 8, 0xFFFFFF00 },
        { 30, 120, 20, 0xFFFFFF00 },
        { 75, 80, 75, 0xC0F08000 },
        { 90, 200, 120, 0xFFFFFF00 },
        { 120, 45, 45, 0xC0C00000 },
        { 160, 80, 24, 0xFFFFFF00 },
        { 200, 160, 62, 0xC0C0FF00 },
        { 220, 120, 0, 0x8040FF00 },
        { 240, 50, 80, 0xFFFFFF00 },
    };
    s32 i;

    opRandUpdate();
    for (i = 0; i < 10; i++) {
        if (i == 0) {
            opSprBGCreate(0, 0xF0009);
        } else if (i == 1) {
            opSprBGCreate(1, 0xF000A);
        } else {
            if (i & 1) {
                opEspCreate(i, 0);
                opSprAttrSet(i, 0x4000);
                opEspBankSet(i, 0, opRandMod(6));
            } else {
                opEspCreate(i, 1);
                opSprAttrSet(i, 0x4000);
                opEspBankSet(i, 0, opRandMod(6));
            }
        }
        opSprPosSet(i, pos[i].x, pos[i].y);
        espColorSet(opEspIdGet(i), 0xFF, 0xFF, 0xFF);
    }
}

// The opening demo, scene by scene. For the Story Mode intro (interactive) it plays every sound
// and waits for the player at the messages. After the boot logos the messages stay up for a fixed
// time, most sound effects are left out and it stops before the last scene. Model slots 0 to 5 are
// Mario, Luigi, Peach, Yoshi, Wario and DK.
void opDemoEvent(void) {
    s32 interactive;
    s32 i;
    f32 r;

    Hu3DBGColorF = 1;
    if (omovlevtno == 0) {
        interactive = 1;
    } else {
        interactive = omovlevtno == 1;
    }

    opContErrorDispOn();
    if (interactive != 0) {
        HuAudSeqPlay(0x39);
    }
    HuAudFXPlay(0x234);
    // Scene 1, background 0x1F: the model 0xF0007 plays its burst of light and the screen
    // goes white.
    MBBackLoad(0x1F);
    MBCameraNearFarSet(10.0f, 10000.0f);
    opModelCreate(0xB, 0xF0007, 0x2A9);
    opModelPosSet(0xB, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0xB, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0xB, 0);
    opMotionFlagSet(0xB, 1);
    opModelDispOff(0xB);
    opDemoSprInit();
    while (WipeStatGet() != 0) {
        HuPrcVSleep();
    }
    {
        Vec camPos = { 600.0f, 80.0f, 800.0f };
        Vec camTarget = { 0.0f, 0.0f, -100.0f };
        MBCameraProcKill();
        opCameraStart(&camPos, &camTarget);
    }
    if (interactive != 0) {
        opWinMesCreate(0, 0x5A00);
        opWinMesSet(0, 0x4D01);
        opWinMesWait(0);
    } else {
        opWinMesCreate(0, 0x5A00);
        opWinMesSet(0, 0x4D00);
        opSleep(0x3C);
    }
    if (interactive != 0) {
        HuAudFXPlay(0x235);
    }
    opDemoLightShow(0.0f, 0.0f, 0.0f, 0.0f);
    {
        Vec camPos = { 0.0f, 0.0f, 2000.0f };
        Vec camTarget = { 0.0f, 0.0f, 0.0f };
        opCameraStart(&camPos, &camTarget);
    }
    opModelDispOn(0xB);
    if (interactive != 0) {
        HuAudFXPlay(0x236);
    }
    opMotionFlagReset(0xB, 3);
    opMotionEndWait(0xB);
    if (interactive != 0) {
        HuAudFXPlay(0x237);
    }
    opWipeWhiteOutCreate(0xF, 0x14);
    HuPrcSleep(0x32);
    opModelKill(0xB);
    // The Millennium Star (model 0xA0122) appears, floats and speaks.
    opModelCreate(0xB, 0xA0122, 0x2A9);
    opModelPosSet(0xB, 0.0f, 0.0f, 0.0f);
    opModelRotSet(0xB, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0xB, 1.0f, 1.0f, 1.0f);
    opMotionCreate(0x6C, 0xA0123, 0);
    opMotionCreate(0x6D, 0xA0124, 0);
    opMotionCreate(0x6E, 0xA012B, 0);
    opMotionSet(0xB, 0x6D, 1);
    opMotionFlagSet(0xB, 1);
    opMotionTimeSet(0xB, 1);
    HuAuraCreate(opModelIdGet(0xB), -5);
    opDemoStarWaitCreate(0, 0xB, 0.0f, 0.0f, 0.0f, 50.0f, 0x2D);
    opWipeWhiteInCreate(0xF, 0x10);
    HuPrcSleep(0x10);
    HuPrcSleep(0x14);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D03);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D02);
        opSleep(0x78);
    }
    if (interactive != 0) {
        opWinMesSet(0, 0x4D05);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D04);
        opSleep(0x78);
    }
    opWinMesSet(0, 0x4D06);
    opDemoObjKill(0);
    // The Star changes motion, then falls away off screen, spinning.
    {
        Vec from, to, pos;
        Mtx mtx;
        HmfModel *hmf;
        f32 ang;
        f32 t;
        s32 i;
        hmf = &HmfModelData[opModelIdGet(0xB)];
        Hu3DMtxCopy(&mtx, (Mtx *)&hmf->mtx);
        ang = 0.0f;
        opMotionShiftSet(0xB, 0x6E, 4, 4, 2);
        if (interactive != 0) {
            opWinMesSet(0, 0x4D07);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D06);
            opSleep(0x78);
        }
        opWinDispOff(0);
        opMotionFlagSet(0xB, 1);
        if (interactive != 0) {
            HuAudFXPlay(0x238);
        }
        opModelPosGet(0xB, &from.x, &from.y, &from.z);
        HuVecCopyXYZ(&to, -1000.0f, -2000.0f, 0.0f);
        for (i = 0; i < 0x1E; i++) {
            t = (f32)i * 0.033333335f;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            ang += 17.23f;
            if (ang > 360.0f) {
                ang -= 360.0f;
            }
            hmf->rot.z = ang;
            HuPrcVSleep();
        }
        hmf = &HmfModelData[opModelIdGet(0xB)];
        Hu3DMtxCopy((Mtx *)&hmf->mtx, &mtx);
    }
    HuPrcSleep(0x10);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D09);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D08);
        opSleep(0x3C);
    }
    opWipeOutCreate(0xF, 0x14);
    if (interactive != 0) {
        HuAudSeqFadeOut(0x17);
    }
    HuAudFXFadeOutAll(0x17);
    HuPrcSleep(0x17);
    opWinDispOff(0);
    for (i = 0; i < 0xA; i++) {
        opSprKill(i);
    }
    opModelKill(0x6E);
    // Scene 2, background 0x20: set up the six playable characters, their shadows and the
    // other models.
    MBBackKill();
    MBBackLoad(0x20);
    MBCameraProcKill();
    Hu3DCamSetPerspective(0, 40.0f, 500.0f, 8000.0f);
    opCameraStart(&opViewScene1[0], &opViewScene1[1]);
    opModelDispOff(0xB);
    {
        s16 model;
        opDemoCharCreate(0, 0x200A0, 19.0f, 0.0f, 2700.0f);
        opModelRotSet(0, 0.0f, -30.0f, 0.0f);
        model = opModelIdGet(0);
        HuCharTexAnimLoad(model, 2, 0, 0x200A4);
        HuCharTexAnimTimeSet(model, 2, 0, 1, 0);
        opDemoShadowCreate(0x20, 19.0f, 0.0f, 2700.0f);
        opDemoCharCreate(1, 0x300A0, -250.0f, 0.0f, 2920.5f);
        model = opModelIdGet(1);
        HuCharTexAnimLoad(model, 2, 1, 0x300A4);
        HuCharTexAnimTimeSet(model, 2, 1, 7, 0);
        opDemoShadowCreate(0x21, -250.0f, 0.0f, 2920.5f);
        opModelDispOff(1);
        opDemoCharCreate(2, 0x700A0, 140.0f, 0.0f, 2680.0f);
        model = opModelIdGet(2);
        HuCharTexAnimLoad(model, 2, 2, 0x700A4);
        HuCharTexAnimTimeSet(model, 2, 2, 3, 0);
        opDemoShadowCreate(0x22, 140.0f, 0.0f, 2680.0f);
        opModelScaleSet(0x22, 1.5f, 1.0f, 1.5f);
        opModelDispOff(2);
        opDemoCharCreate(3, 0x400A0, 240.0f, 0.0f, 2680.0f);
        model = opModelIdGet(3);
        HuCharTexAnimLoad(model, 2, 3, 0x400A4);
        HuCharTexAnimTimeSet(model, 2, 3, 6, 0);
        opDemoShadowCreate(0x23, 240.0f, 0.0f, 2680.0f);
        opModelDispOff(3);
        opModelDispOff(0x23);
        opDemoCharCreate(4, 0x500A0, -240.0f, 0.0f, 2760.0f);
        model = opModelIdGet(4);
        HuCharTexAnimLoad(model, 2, 4, 0x500A4);
        HuCharTexAnimTimeSet(model, 2, 4, 9, 0);
        opDemoShadowCreate(0x24, 240.0f, 0.0f, 2680.0f);
        opModelDispOff(4);
        opModelDispOff(0x24);
        opDemoCharCreate(5, 0x600A0, -140.0f, 0.0f, 2710.0f);
        model = opModelIdGet(5);
        HuCharTexAnimLoad(model, 2, 5, 0x600A4);
        HuCharTexAnimTimeSet(model, 2, 5, 7, 0);
        opDemoShadowCreate(0x25, -140.0f, 0.0f, 2710.0f);
        opModelScaleSet(0x25, 1.5f, 1.0f, 1.5f);
        opModelDispOff(5);
        opModelDispOff(0x25);
    }
    opModelCreate(6, 0xF0004, 0x6A9);
    opModelPosSet(6, -77.25f, 40.0f, 2632.5f);
    opModelScaleSet(6, 1.0f, 1.0f, 1.0f);
    opModelPosSet(0x21, -77.25f, 0.0f, 2632.5f);
    opModelCreate(7, 0xF0003, 0x6A9);
    opModelPosSet(7, 19.0f, 15.0f, 2700.0f);
    opModelRotSet(7, 0.0f, -30.0f, 0.0f);
    opModelScaleSet(7, 1.0f, 1.0f, 1.0f);
    opModelPosSet(0x22, 19.0f, 15.0f, 2700.0f);
    opModelCreate(8, 0xF0005, 0x6A9);
    opModelPosSet(8, -51.0f, 92.5f, 2651.25f);
    opModelScaleSet(8, 1.0f, 1.0f, 1.0f);
    opModelCreate(9, 0xF0002, 0x2A9);
    opModelPosSet(9, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(9, 1.0f, 1.0f, 1.0f);
    opModelCreate(0xA, 0xA015E, 0xAA9);
    opModelPosSet(0xA, -430.0f, 60.0f, 2605.0f);
    opModelScaleSet(0xA, 0.3f, 0.3f, 0.3f);
    opMotionFlagSet(0xA, 2);
    opDemoWanderCreate(0xC, 0xA, -340.0f, 60.0f, 2555.0f);
    opModelCreate(0x1A, 0xB0001, 0x6A9);
    opModelPosSet(0x1A, -400.0f, 25.0f, 2650.0f);
    opModelScaleSet(0x1A, 1.8f, 1.0f, 1.8f);
    opMotionTimeSet(0x1A, 0);
    opMotionFlagSet(0x1A, 1);
    opModelDispOff(0x1A);
    opModelCreate(0x1B, 0xA015E, 0xAA9);
    opModelPosSet(0x1B, 0.0f, 100.0f, 100.0f);
    opModelScaleSet(0x1B, 0.3f, 0.3f, 0.3f);
    opMotionFlagSet(0x1B, 2);
    opDemoWanderCreate(0xB, 0x1B, -340.0f, 80.0f, 3100.0f);
    opMotionCreate(0x28, 0x20000, 0);
    opMotionCreate(0x29, 0x20001, 0);
    opMotionCreate(0x2A, 0xF000B, 0);
    opMotionCreate(0x2B, 0xF000C, 0);
    opMotionCreate(0x2C, 0x2001B, 0);
    opMotionCreate(0x2D, 0x1D003B, 0);
    opMotionCreate(0x2E, 0xF000D, 0);
    opMotionCreate(0x2F, 0xF000E, 0);
    opMotionCreate(0x32, 0xF0010, 0);
    opMotionCreate(0x33, 0x2009C, 0);
    opMotionCreate(0x34, 0xF0011, 0);
    opMotionCreate(0x35, 0x2009B, 0);
    opMotionCreate(0x38, 0x30000, 0);
    opMotionCreate(0x39, 0x30001, 0);
    opMotionCreate(0x3A, 0xF0012, 0);
    opMotionCreate(0x3C, 0x3007A, 0);
    opMotionCreate(0x3D, 0x3009C, 0);
    opMotionCreate(0x3E, 0x3009B, 0);
    opMotionCreate(0x40, 0x70000, 0);
    opMotionCreate(0x41, 0x70001, 0);
    opMotionCreate(0x42, 0x1D0053, 0);
    opMotionCreate(0x43, 0xF0014, 0);
    opMotionCreate(0x46, 0x7009C, 0);
    opMotionCreate(0x47, 0x7009B, 0);
    opMotionCreate(0x48, 0x40000, 0);
    opMotionCreate(0x49, 0x40001, 0);
    opMotionCreate(0x4A, 0xF0015, 0);
    opMotionCreate(0x4D, 0x4009C, 0);
    opMotionCreate(0x4E, 0x40032, 0);
    opMotionCreate(0x4F, 0x4009B, 0);
    opMotionCreate(0x50, 0x50000, 0);
    opMotionCreate(0x51, 0x50001, 0);
    opMotionCreate(0x52, 0xF0016, 0);
    opMotionCreate(0x55, 0x5009C, 0);
    opMotionCreate(0x56, 0x50033, 0);
    opMotionCreate(0x57, 0x5009B, 0);
    opMotionCreate(0x58, 0x60000, 0);
    opMotionCreate(0x59, 0x60001, 0);
    opMotionCreate(0x5A, 0xF0018, 0);
    opMotionCreate(0x5B, 0xF0019, 0);
    opMotionCreate(0x5E, 0x6009C, 0);
    opMotionCreate(0x5F, 0xF001B, 0);
    opMotionCreate(0x60, 0x6009B, 0);
    opModelDispOn(0xB);
    opModelPosSet(0xB, 920.0f, 2060.0f, 2580.0f);
    opModelRotSet(0xB, 0.0f, 45.0f, 0.0f);
    opModelScaleSet(0xB, 2.5f, 2.5f, 2.5f);
    opMotionFlagSet(0xB, 1);
    opMotionSet(0xB, 0x6D, 1);
    opMotionFlagSet(0xB, 1);
    opMotionTimeSet(0xB, 1);
    opMotionSet(0, 0x2A, 2);
    // Fade in. Mario speaks.
    opWipeInCreate(0xF, 0x10);
    HuPrcSleep(8);
    if (interactive == 0) {
        HuAudSeqPlay(1);
    }
    HuPrcSleep(8);
    if (interactive != 0) {
        HuAudSeqPlay(0x3A);
    }
    HuPrcSleep(0x1E);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D0B);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D0A);
        opSleep(0x3C);
    }
    opMotionShiftSet(0, 0x2B, 4, 4, 0);
    opMotionEndWait(0);
    opMotionShiftSet(0, 0x32, 4, 4, 2);
    HuPrcSleep(0x14);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D0D);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D0C);
        opSleep(0x1C);
    }
    // The Star flies in along a curve, the view shakes, and Mario and the objects beside him
    // are thrown off tumbling.
    opWinDispOff(0);
    {
        Vec from, to, pos;
        s32 i;
        s32 time;
        f32 t;
        opModelPosGet(0xB, &from.x, &from.y, &from.z);
        HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
        for (i = 0; i < 0x11; i++) {
            t = (f32)i * 0.0625f;
            t = t * t;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            HuPrcVSleep();
            if (i == 0xE) {
                opModelDispOn(0x1A);
                opMotionTimeSet(0x1A, 0);
                opMotionFlagReset(0x1A, 1);
            }
        }
        if (interactive != 0) {
            HuAudFXPlay(0x239);
        }
        time = 0x28;
        opDemoFlyOutStart(0xB, -1580.0f, 600.0f, 3430.0f, time);
        opDemoFlyOutStart(0xC, -780.0f, 590.0f, 3430.0f, time);
        opShakeStart(0xC, 4.0f);
        opMotionShiftSet(0, 0x2C, 4, 4, 2);
        if (interactive != 0) {
            HuAudFXPlay(0x287);
        }
        /* A statement expression, because the original frees the stack space of ang after this
         * loop (later locals reuse it). A plain block keeps the space and changes the frame. */
        ({
            Vec ang[4];
            f32 s;
            f32 r;
            HmfModel *hmf;
            for (i = 0; i < 4; i++) {
                ang[i].x = ang[i].y = ang[i].z = 0.0f;
            }
            for (i = 0; i < 0x15; i++) {
                t = (f32)i * 0.05f;
                HuVecCopyXYZ(&from, 19.0f, 0.0f, 2700.0f);
                HuVecCopyXYZ(&to, 1519.0f, 1500.0f, 2700.0f);
                HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
                opModelPosSet(0, pos.x, pos.y, pos.z);
                opModelPosSet(32, pos.x, 0.0f, pos.z);
                s = 1.0f - (t * 0.9f);
                opModelScaleSet(0x20, s, s, s);
                hmf = &HmfModelData[opModelIdGet(0)];
                opModelRotSet(0, ang[0].x, ang[0].y, ang[0].z);
                ang[0].x = (ang[0].x + 33.0f < 360.0f) ? ang[0].x + 33.0f : ang[0].x + 33.0f - 360.0f;
                HuVecCopyXYZ(&from, -77.25f, 40.0f, 2632.5f);
                HuVecCopyXYZ(&to, 922.75f, 1540.0f, 2632.5f);
                HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
                opModelPosSet(6, pos.x, pos.y, pos.z);
                opModelPosSet(33, pos.x, 0.0f, pos.z);
                s = 1.0f - (t * 0.9f);
                opModelScaleSet(0x21, s, s, s);
                hmf = &HmfModelData[opModelIdGet(6)];
                opModelRotSet(6, ang[1].x, ang[1].y, ang[1].z);
                ang[1].x = (ang[1].x + 66.0f < 360.0f) ? ang[1].x + 66.0f : ang[1].x + 66.0f - 360.0f;
                ang[1].y = (ang[1].y + 12.0f < 360.0f) ? ang[1].y + 12.0f : ang[1].y + 12.0f - 360.0f;
                HuVecCopyXYZ(&from, 19.0f, 15.0f, 2700.0f);
                HuVecCopyXYZ(&to, 1419.0f, 1515.0f, 2700.0f);
                HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
                opModelPosSet(7, pos.x, pos.y, pos.z);
                opModelPosSet(34, pos.x, 0.0f, pos.z);
                s = 1.0f - (t * 0.9f);
                opModelScaleSet(0x22, s, s, s);
                hmf = &HmfModelData[opModelIdGet(7)];
                opModelRotSet(7, ang[2].x, ang[2].y, ang[2].z);
                ang[2].x = (ang[2].x + 13.0f < 360.0f) ? ang[2].x + 13.0f : ang[2].x + 13.0f - 360.0f;
                ang[2].y = (ang[2].y + 42.0f < 360.0f) ? ang[2].y + 42.0f : ang[2].y + 42.0f - 360.0f;
                HuVecCopyXYZ(&from, -51.0f, 92.5f, 2651.25f);
                HuVecCopyXYZ(&to, 1549.0f, 1592.5f, 2651.25f);
                HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
                opModelPosSet(8, pos.x, pos.y, pos.z);
                hmf = &HmfModelData[opModelIdGet(8)];
                opModelRotSet(8, ang[3].x, ang[3].y, ang[3].z);
                ang[3].x = (ang[3].x + 123.0f < 360.0f) ? ang[3].x + 123.0f : ang[3].x + 123.0f - 360.0f;
                ang[3].y = (ang[3].y + 45.0f < 360.0f) ? ang[3].y + 45.0f : ang[3].y + 45.0f - 360.0f;
                HuPrcVSleep();
            }
        });
    }
    HuPrcSleep(0x14);
    // Mario and the other five characters move to new places while the talk goes on.
    opModelKill(0x1A);
    HuPrcSleep(3);
    opMotionShiftSet(0, 0x34, 4, 4, 2);
    opMotionShiftSet(1, 0x39, 4, 4, 2);
    opMotionShiftSet(2, 0x41, 4, 4, 2);
    opMotionShiftSet(3, 0x49, 4, 4, 2);
    opMotionShiftSet(4, 0x51, 4, 4, 2);
    opMotionShiftSet(5, 0x59, 4, 4, 2);
    opMotionSpeedSet(1, 1.6f);
    opMotionSpeedSet(2, 1.6f);
    opMotionSpeedSet(3, 1.6f);
    opMotionSpeedSet(4, 1.6f);
    opMotionSpeedSet(5, 1.6f);
    opModelDispOn(1);
    opModelDispOn(2);
    opModelDispOn(3);
    opModelDispOn(4);
    opModelDispOn(5);
    opModelDispOn(0x20);
    opModelScaleSet(0x20, 1.0f, 1.0f, 1.0f);
    opModelDispOn(0x21);
    opModelScaleSet(0x21, 1.0f, 1.0f, 1.0f);
    opModelDispOn(0x22);
    opModelScaleSet(0x22, 1.0f, 1.0f, 1.0f);
    opModelDispOn(0x23);
    opModelDispOn(0x24);
    opModelDispOn(0x25);
    {
        Vec from, to, guidePos, pos;
        s32 i;
        s32 j;
        f32 t;
        for (i = 0x37; i < 0x79; i++) {
            t = (f32)i * 0.008333334f;
            if (i == 100) {
                opWinDispOn(0);
                opWinMesSet(0, 0x4D0E);
            }
            HuVecCopyXYZ(&from, 1519.0f, 0.0f, 2700.0f);
            HuVecCopyXYZ(&to, 62.5f, 0.0f, 2775.0f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0, pos.x, pos.y, pos.z);
            opModelPosSet(0x20, pos.x, 0.0f, pos.z);
            HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
            opModelRotSet(0, 0.0f, opAngleGet(pos.x, pos.z, to.x, to.z), 0.0f);
            HuVecCopyXYZ(&from, -850.0f, 0.0f, 3920.5f);
            HuVecCopyXYZ(&to, -300.0f, 0.0f, 2920.5f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(1, pos.x, pos.y, pos.z);
            opModelPosSet(0x21, pos.x, 0.0f, pos.z);
            opModelRotSet(1, 0.0f, opAngleGet(pos.x, pos.z, (to.x - from.x) + pos.x, (to.z - from.z) + pos.z), 0.0f);
            HuVecCopyXYZ(&from, 1640.0f, 0.0f, 2680.0f);
            HuVecCopyXYZ(&to, 120.0f, 0.0f, 2505.0f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(2, pos.x, pos.y, pos.z);
            opModelPosSet(0x22, pos.x, 0.0f, pos.z);
            HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
            opModelRotSet(2, 0.0f, opAngleGet(pos.x, pos.z, to.x, to.z), 0.0f);
            HuVecCopyXYZ(&from, 1740.0f, 0.0f, 2680.0f);
            HuVecCopyXYZ(&to, 240.0f, 0.0f, 2680.0f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(3, pos.x, pos.y, pos.z);
            opModelPosSet(0x23, pos.x, 0.0f, pos.z);
            HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
            opModelRotSet(3, 0.0f, opAngleGet(pos.x, pos.z, to.x, to.z), 0.0f);
            HuVecCopyXYZ(&from, 960.0f, 0.0f, 3360.0f);
            HuVecCopyXYZ(&to, -190.0f, 0.0f, 2775.0f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(4, pos.x, pos.y, pos.z);
            opModelPosSet(0x24, pos.x, 0.0f, pos.z);
            HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
            opModelRotSet(4, 0.0f, opAngleGet(pos.x, pos.z, to.x, to.z), 0.0f);
            HuVecCopyXYZ(&from, 1160.0f, 0.0f, 3310.0f);
            HuVecCopyXYZ(&to, -140.0f, 0.0f, 2575.0f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(5, pos.x, pos.y, pos.z);
            opModelPosSet(0x25, pos.x, pos.y, pos.z);
            HuVecCopyXYZ(&to, -580.0f, 60.0f, 2580.0f);
            opModelRotSet(5, 0.0f, opAngleGet(pos.x, pos.z, to.x, to.z), 0.0f);
            HuPrcVSleep();
        }
        opMotionSpeedSet(0, 1.0f);
        opMotionSpeedSet(1, 1.0f);
        opMotionSpeedSet(2, 1.0f);
        opMotionSpeedSet(3, 1.0f);
        opMotionSpeedSet(4, 1.0f);
        opMotionSpeedSet(5, 1.0f);
        opMotionShiftSet(0, 0x28, 4, 4, 2);
        opMotionShiftSet(2, 0x40, 4, 4, 2);
        opMotionShiftSet(3, 0x48, 4, 4, 2);
        opMotionShiftSet(4, 0x50, 4, 4, 2);
        opMotionShiftSet(5, 0x58, 4, 4, 2);
        HuVecCopyXYZ(&from, -850.0f, 0.0f, 3920.5f);
        HuVecCopyXYZ(&to, -300.0f, 0.0f, 2920.5f);
        opModelPosGet(1, &pos.x, &pos.y, &pos.z);
        HuVecCopyXYZ(&to, (to.x - from.x) + pos.x, 0.0f, (to.z - from.z) + pos.z);
        opModelPosGet(1, &from.x, &from.y, &from.z);
        opModelPosGet(0xB, &guidePos.x, &guidePos.y, &guidePos.z);
        opMotionShiftSet(1, 0x3D, 4, 4, 2);
        for (j = 0; j < 9; j++) {
            f32 rate = (f32)j * 0.125f;

            opModelRotSet(1, 0.0f, opAngleDirBlend(to.x - from.x, to.z - from.z, guidePos.x - from.x, guidePos.z - from.z, rate), 0.0f);
            HuPrcVSleep();
        }
        opMotionShiftSet(1, 0x3A, 4, 4, 2);
        if (interactive != 0) {
            opWinMesSet(0, 0x4D0F);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D0E);
            opSleep(0x5A);
        }
        opWinDispOff(0);
        HuPrcSleep(0x14);
        opMotionShiftSet(0, 0x33, 4, 4, 2);
        opMotionShiftSet(2, 0x46, 4, 4, 2);
        opMotionShiftSet(3, 0x4D, 4, 4, 2);
        opMotionShiftSet(4, 0x55, 4, 4, 2);
        opMotionShiftSet(5, 0x5E, 4, 4, 2);
        for (i = 0; i < 0x11; i++) {
            t = (f32)i * 0.0625f;
            opModelPosGet(4, &to.x, &to.y, &to.z);
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotGet(0, &pos.x, &pos.y, &pos.z);
            opModelRotSet(0, 0.0f, opAngleBlend(pos.y, to.x - from.x, to.z - from.z, t), 0.0f);
            opModelPosGet(3, &to.x, &to.y, &to.z);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotGet(2, &pos.x, &pos.y, &pos.z);
            opModelRotSet(2, 0.0f, opAngleBlend(pos.y, to.x - from.x, to.z - from.z, t), 0.0f);
            opModelPosGet(2, &to.x, &to.y, &to.z);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotGet(3, &pos.x, &pos.y, &pos.z);
            opModelRotSet(3, 0.0f, opAngleBlend(pos.y, to.x - from.x, to.z - from.z, t), 0.0f);
            opModelPosGet(0, &to.x, &to.y, &to.z);
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotGet(4, &pos.x, &pos.y, &pos.z);
            opModelRotSet(4, 0.0f, opAngleBlend(pos.y, to.x - from.x, to.z - from.z, t), 0.0f);
            HuVecCopyXYZ(&to, -60.0f, 0.0f, 2775.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotGet(5, &pos.x, &pos.y, &pos.z);
            opModelRotSet(5, 0.0f, opAngleBlend(pos.y, to.x - from.x, to.z - from.z, t), 0.0f);
            HuPrcVSleep();
        }
    }
    opMotionShiftSet(0, 0x28, 4, 4, 2);
    opMotionShiftSet(2, 0x40, 4, 4, 2);
    opMotionShiftSet(3, 0x48, 4, 4, 2);
    opMotionShiftSet(4, 0x50, 4, 4, 2);
    opMotionShiftSet(5, 0x58, 4, 4, 2);
    HuPrcSleep(4);
    opMotionShiftSet(0, 0x2D, 8, 8, 2);
    HuPrcSleep(4);
    opMotionShiftSet(1, 0x3A, 8, 8, 2);
    HuPrcSleep(4);
    opMotionShiftSet(2, 0x42, 8, 8, 2);
    HuPrcSleep(4);
    opMotionShiftSet(3, 0x4A, 8, 8, 2);
    HuPrcSleep(4);
    opMotionShiftSet(4, 0x52, 8, 8, 2);
    HuPrcSleep(4);
    opMotionShiftSet(5, 0x5A, 8, 8, 2);
    HuPrcSleep(0x14);
    opWinDispOff(0);
    HuPrcSleep(0x1E);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D11);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D10);
        opSleep(0x64);
    }
    HuPrcSleep(0xA);
    opDemoObjKill(0xB);
    opDemoObjKill(0xC);
    opModelKill(0xA);
    opModelKill(0x1B);
    opModelKill(6);
    opModelKill(7);
    opModelKill(8);
    opModelKill(0x2A);
    opModelKill(0x2B);
    opModelKill(0x2C);
    opModelKill(0x32);
    opModelKill(0x34);
    HuPrcSleep(3);
    opWinDispOff(0);
    // Scene 3, background 0x21: a new set of models (0xA0089 is Lakitu) and two messages.
    MBBackKill();
    MBBackLoad(0x21);
    MBCameraProcKill();
    Hu3DCamSetPerspective(0, 40.0f, 500.0f, 8000.0f);
    opCameraStart(&opViewScene2[0], &opViewScene2[1]);
    opModelCreate(0xC, 0xA0089, 0x6A9);
    opModelPosSet(0xC, 4340.0f, 4720.0f, 5925.0f);
    opModelScaleSet(0xC, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0xC, 2);
    opModelCreate(0xD, 0xF0001, 0x6A9);
    opModelPosSet(0xD, 4340.0f, 4720.0f, 5925.0f);
    opModelScaleSet(0xD, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0xD, 2);
    opModelCreate(0xE, 0xF0000, 0x6A9);
    opModelPosSet(0xE, 4340.0f, 4720.0f, 5925.0f);
    opModelScaleSet(0xE, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0xE, 1);
    {
        s16 model;
        s16 hook;
        hook = opModelIdGet(0xD);
        model = opModelIdGet(0xE);
        Hu3DModelAttrChange(model, 0x4000, 0x4000);
        Hu3DModelHookSet(model, hook, "hook");
    }
    {
        Vec from, to, pos;
        s32 i;
        f32 t;
        f32 r;
        f32 s;
        if (interactive != 0) {
            HuAudFXPlay(0x23A);
        }
        for (i = 1; i < 0x74; i++) {
            t = (f32)i * 0.008333334f;
            t = sindf(t * 90.0f);
            if (i == 0x21) {
                opWinDispOn(0);
                opWinMesSet(0, 0x4D12);
            }
            HuVecCopyXYZ(&from, 4340.0f, 4420.0f, 5925.0f);
            HuVecCopyXYZ(&to, opViewScene2[0].x - 10.0f, opViewScene2[0].y + 40.0f, opViewScene2[0].z - 20.0f);
            to.y += (t - 0.5f) * 1600.0f * (t - 0.5f);
            r = opAngleGet(opViewScene2[0].x, opViewScene2[0].z, opViewScene2[1].x, opViewScene2[1].z);
            /* No effect (r is recalculated below), but the leftover compares are needed to match. */
            if (r < 0.0f) {
                r += 360.0f;
            }
            if (i > 0x3C) {
                r *= (t < 0.5f) ? 0.0f : t;
            }
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            r = opAngleGet(opViewScene2[0].x, opViewScene2[0].z, to.x, to.z);
            opModelRotSet(0xC, 0.0f, r, 0.0f);
            opModelRotSet(0xD, 0.0f, r, 0.0f);
            opModelPosSet(0xC, pos.x, pos.y, pos.z);
            opModelPosSet(0xD, pos.x, pos.y, pos.z);
            HuPrcVSleep();
        }
    }
    if (interactive != 0) {
        opWinMesSet(0, 0x4D13);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D12);
        opSleep(0x28);
    }
    opWinDispOff(0);
    opModelDispOff(0xC);
    opModelDispOff(0xD);
    opModelDispOff(0xE);
    // Scene 4, background 0x20 again: Lakitu delivers a golden picture frame (0xF0000), Mario
    // takes out the Mario Party box (0xF0006) and DK is given Tumble (0xA0075).
    MBBackKill();
    MBBackLoad(0x20);
    MBCameraProcKill();
    Hu3DCamSetPerspective(0, 40.0f, 500.0f, 8000.0f);
    opCameraStart(&opViewScene1[0], &opViewScene1[1]);
    opModelCreate(6, 0xF0006, 0x6A9);
    {
        Vec pos;
        opModelPosGet(0xE, &pos.x, &pos.y, &pos.z);
        opModelPosSet(6, pos.x, pos.y, pos.z);
        opModelScaleSet(6, 1.0f, 1.0f, 1.0f);
        opMotionFlagSet(6, 1);
        opMotionTimeSet(6, 0);
        opModelDispOn(6);
        opModelCreate(0x2B, 0xF0006, 0x6A9);
        opModelPosGet(0xE, &pos.x, &pos.y, &pos.z);
        opModelPosSet(6, pos.x, 150.0f, pos.z);
        opModelScaleSet(0x2B, 1.0f, 1.0f, 1.0f);
        opMotionFlagSet(0x2B, 1);
        opMotionTimeSet(0x2B, 0);
        opModelDispOff(0x2B);
        opModelCreate(0xF, 0xA0075, 0x6A9);
        opModelPosGet(0xE, &pos.x, &pos.y, &pos.z);
        opModelPosSet(0xF, pos.x, pos.y, pos.z);
        opModelScaleSet(0xF, 1.0f, 1.0f, 1.0f);
        opMotionFlagSet(0xF, 1);
        opModelDispOff(0xF);
        opMotionCreate(0x68, 0xA0076, 0);
        opMotionCreate(0x69, 0xA0077, 0);
        opMotionCreate(0x6A, 0xA0078, 0);
        opMotionSet(0xF, 0x69, 1);
        opMotionTimeSet(0xF, 0);
        opModelPosGet(4, &pos.x, &pos.y, &pos.z);
        pos.x -= 50.0f;
        pos.z += 25.0f;
        opModelPosSet(4, pos.x, pos.y, pos.z);
        opModelPosSet(0x24, pos.x, pos.y, pos.z);
        opModelDispOn(0xC);
        opModelDispOn(0xD);
        opModelDispOn(0xE);
        opMotionTimeSet(0xD, 0);
        opMotionSet(0, 0x33, 2);
        opMotionSet(2, 0x46, 2);
        opMotionSet(3, 0x4D, 2);
        opMotionSet(4, 0x55, 2);
        opMotionSet(5, 0x5E, 2);
    }
    {
        Vec from, to, pos, itemPos;
        f32 rotY;
        f32 rotX2;
        f32 rotY2;
        f32 rotZ2;
        f32 rot;
        s32 i;
        s32 j;
        f32 t;
        f32 r;
        f32 s;
        pos.x = pos.y = pos.z = 0.0f;
        opDemoShadowCreate(0x1D, pos.x, pos.y, pos.z);
        opDemoShadowCreate(0x1E, pos.x, pos.y, pos.z);
        opModelDispOff(0x1E);
        HuVecCopyXYZ(&from, 800.0f, 400.0f, 2320.0f);
        HuVecCopyXYZ(&to, -880.0f, 400.0f, 3231.5f);
        rot = opAngleGet(from.x, from.z, to.x, to.z);
        opModelRotSet(0xC, 0.0f, rot, 0.0f);
        opModelRotSet(0xD, 0.0f, rot, 0.0f);
        for (i = 0; i < 0x68; i += 2) {
            t = (f32)i * 0.004166667f;
            HuVecCopyXYZ(&from, 800.0f, 400.0f, 2320.0f);
            HuVecCopyXYZ(&to, -880.0f, 400.0f, 3231.5f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0xC, pos.x, pos.y, pos.z);
            opModelPosSet(0xD, pos.x, pos.y, pos.z);
            opModelPosSet(0x1D, pos.x, 0.0f, pos.z);
            opModelScaleSet(0x1D, 0.5f, 0.5f, 0.5f);
            opModelPosSet(0x1E, pos.x, 0.0f, pos.z);
            opModelScaleSet(0x1E, 0.5f, 0.5f, 0.5f);
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotGet(0, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            opModelRotSet(0, 0.0f, rot, 0.0f);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotGet(2, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(2, 0.0f, rot, 0.0f);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotGet(3, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(3, 0.0f, rot, 0.0f);
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotGet(4, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(4, 0.0f, rot, 0.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotGet(5, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(5, 0.0f, rot, 0.0f);
            HuPrcVSleep();
            if (i == 0x2C) {
                opMotionShiftSet(0, 0x35, 8, 0x10, 2);
                opMotionShiftSet(2, 0x47, 8, 0x10, 2);
                opMotionShiftSet(3, 0x4F, 8, 0x10, 2);
                opMotionShiftSet(4, 0x57, 8, 0x10, 2);
                opMotionShiftSet(5, 0x60, 8, 0x10, 2);
            }
        }
        Hu3DModelAttrChange(opModelIdGet(0xE), 0x4000, 0);
        opModelRotGet(0xD, &itemPos.x, &itemPos.y, &itemPos.z);
        opModelRotSet(0xE, itemPos.x, itemPos.y, itemPos.z);
        s = itemPos.y;
        opModelPosGet(0xD, &itemPos.x, &itemPos.y, &itemPos.z);
        itemPos.x += sindf(s) * 142.0;
        itemPos.y += -108.0f;
        itemPos.z += cosdf(s) * 142.0;
        opModelPosSet(0xE, itemPos.x, itemPos.y, itemPos.z);
        opModelDispOff(0xD);
        opMotionShiftSet(0, 0x33, 8, 8, 2);
        opMotionShiftSet(2, 0x46, 8, 8, 2);
        opMotionShiftSet(3, 0x4D, 8, 8, 2);
        opMotionShiftSet(4, 0x55, 8, 8, 2);
        opMotionShiftSet(5, 0x5E, 8, 8, 2);
        opMotionSpeedSet(0, 0.3f);
        opMotionSpeedSet(2, 0.3f);
        opMotionSpeedSet(3, 0.3f);
        opMotionSpeedSet(4, 0.3f);
        opMotionSpeedSet(5, 0.3f);
        opModelDispOn(0x1E);
        opModelRotGet(0xE, &rotX2, &rotY2, &rotZ2);
        for (i = 0x68, j = 0; i < 0xA0; i += 2, j++) {
            if (j == 0x14) {
                opMotionFlagReset(0xE, 1);
                if (interactive != 0) {
                    HuAudFXPlay(0x23B);
                }
            }
            t = (f32)j * 0.05f;
            t = (t > 1.0f) ? 1.0f : t;
            HuVecCopyXYZ(&pos, itemPos.x, (t * t * (97.5f - itemPos.y)) + itemPos.y, itemPos.z);
            opModelPosSet(0xE, pos.x, pos.y, pos.z);
            rotY2 = opAngleBlend(rotY2, -(opViewScene1[0].x - pos.x), -(opViewScene1[0].z - pos.z), t);
            opModelRotSet(0xE, 0.0f, rotY2, 0.0f);
            opModelPosSet(0x1E, pos.x, 0.0f, pos.z);
            {
                f32 scale = t * 0.5f + 0.5f;

                opModelScaleSet(0x1E, scale, scale, scale);
            }
            t = (f32)i * 0.004166667f;
            r = (f32)(i - 0x68) * 0.007352941f;
            HuVecCopyXYZ(&from, 800.0f, 400.0f, 2320.0f);
            HuVecCopyXYZ(&to, -880.0f, 400.0f, 3231.5f);
            to.y += r * 800.0f * r;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0xC, pos.x, pos.y, pos.z);
            opModelPosSet(0xD, pos.x, pos.y, pos.z);
            opModelPosSet(0x1D, pos.x, 0.0f, pos.z);
            opModelScaleSet(0x1D, 0.5f, 0.5f, 0.5f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * 0.5f) + from.x, ((to.y - from.y) * 0.5f) + from.y, ((to.z - from.z) * 0.5f) + from.z);
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotGet(0, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(0, 0.0f, rot, 0.0f);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotGet(2, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(2, 0.0f, rot, 0.0f);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotGet(3, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(3, 0.0f, rot, 0.0f);
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotGet(4, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(4, 0.0f, rot, 0.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotGet(5, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(5, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
        for (i = 0xA0; i < 0xF1; i += 2, j++) {
            t = (f32)j * 0.05f;
            if (j == 0x14) {
                opMotionFlagReset(0xE, 1);
                if (interactive != 0) {
                    HuAudFXPlay(0x23B);
                }
            }
            if (t > 1.0f) {
                t = 1.0f;
            }
            HuVecCopyXYZ(&pos, itemPos.x, (t * t * (97.5f - itemPos.y)) + itemPos.y, itemPos.z);
            opModelPosSet(0xE, pos.x, pos.y, pos.z);
            rotY2 = opAngleBlend(rotY2, -(opViewScene1[0].x - pos.x), -(opViewScene1[0].z - pos.z), t);
            opModelRotSet(0xE, 0.0f, rotY2, 0.0f);
            opModelPosSet(0x1E, pos.x, 0.0f, pos.z);
            {
                f32 scale;

                scale = t * 0.5f + 0.5f;

                opModelScaleSet(0x1E, scale, scale, scale);
            }
            t = (f32)i * 0.004166667f;
            r = (f32)(i - 0x68) * 0.007352941f;
            HuVecCopyXYZ(&from, 800.0f, 400.0f, 2320.0f);
            HuVecCopyXYZ(&to, -880.0f, 400.0f, 3231.5f);
            to.y += r * 800.0f * r;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0xC, pos.x, pos.y, pos.z);
            opModelPosSet(0xD, pos.x, pos.y, pos.z);
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotGet(0, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(0, 0.0f, rot, 0.0f);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotGet(2, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(2, 0.0f, rot, 0.0f);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotGet(3, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 5.0f);
            opModelRotSet(3, 0.0f, rot, 0.0f);
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotGet(4, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 9.0f);
            opModelRotSet(4, 0.0f, rot, 0.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotGet(5, &to.x, &rotY, &to.z);
            r = opAngleGet(from.x, from.z, pos.x, pos.z);
            rot = r;
            if (r < 0.0f) {
                rot = r + 360.0f;
            }
            rot = opAngleStep(rotY, rot, 9.0f);
            opModelRotSet(5, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
        opMotionShiftSet(0, 0x33, 4, 4, 2);
        opMotionSpeedSet(0, 1.0f);
        opMotionShiftSet(2, 0x46, 4, 4, 2);
        opMotionSpeedSet(2, 1.0f);
        opMotionShiftSet(3, 0x4D, 4, 4, 2);
        opMotionSpeedSet(3, 1.0f);
        opMotionShiftSet(4, 0x55, 4, 4, 2);
        opMotionSpeedSet(4, 1.0f);
        opMotionShiftSet(5, 0x5E, 4, 4, 2);
        opMotionSpeedSet(5, 1.0f);
        for (i = 0; i < 0x11; i++) {
            t = (f32)i * 0.0625f;
            HuVecCopyXYZ(&from, 800.0f, 400.0f, 2320.0f);
            HuVecCopyXYZ(&to, -880.0f, 400.0f, 3231.5f);
            HuVecCopyXYZ(&pos, ((to.x - from.x) * 0.5f) + from.x, ((to.y - from.y) * 0.5f) + from.y, ((to.z - from.z) * 0.5f) + from.z);
            opModelPosSet(0x1E, pos.x, 0.0f, pos.z);
            opModelScaleSet(0x1E, 1.0f, 1.0f, 1.0f);
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotGet(0, &to.x, &rot, &to.z);
            rot = opAngleBlend(rot, pos.x - from.x, pos.z - from.z, t);
            opModelRotSet(0, 0.0f, rot, 0.0f);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotGet(2, &to.x, &rot, &to.z);
            rot = opAngleBlend(rot, pos.x - from.x, pos.z - from.z, t);
            opModelRotSet(2, 0.0f, rot, 0.0f);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotGet(3, &to.x, &rot, &to.z);
            rot = opAngleBlend(rot, pos.x - from.x, pos.z - from.z, t);
            opModelRotSet(3, 0.0f, rot, 0.0f);
            t = (t + t > 1.0f) ? 1.0f : t + t;
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotGet(4, &to.x, &rot, &to.z);
            rot = opAngleBlend(rot, pos.x - from.x, pos.z - from.z, t);
            opModelRotSet(4, 0.0f, rot, 0.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotGet(5, &to.x, &rot, &to.z);
            rot = opAngleBlend(rot, pos.x - from.x, pos.z - from.z, t);
            opModelRotSet(5, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
    }
    opMotionShiftSet(2, 0x40, 4, 4, 2);
    opMotionShiftSet(3, 0x48, 4, 4, 2);
    opMotionShiftSet(4, 0x50, 4, 4, 2);
    opMotionShiftSet(5, 0x58, 4, 4, 2);
    opMotionShiftSet(0, 0x2E, 4, 4, 0);
    HuPrcSleep(0x10);
    opModelDispOn(6);
    {
        Vec from, to, pos, charRot;
        s32 i;
        f32 t;
        f32 r;
        {
            s16 hook;
            s16 model;
            hook = opModelIdGet(0);
            model = opModelIdGet(6);
            Hu3DModelAttrChange(model, 0x4000, 0x4000);
            Hu3DModelHookSet(model, hook, "item_hook");
        }
        opModelRotGet(0, &charRot.x, &charRot.y, &charRot.z);
        opModelPosGet(0, &pos.x, &pos.y, &pos.z);
        for (i = 1; i < 9; i++) {
            t = (f32)i * 0.125f;
            charRot.y = opAngleBlend(charRot.y, opViewScene1[0].x - pos.x, opViewScene1[0].z - pos.z, t);
            HuPrcVSleep();
        }
        if (interactive != 0) {
            HuAudFXPlay(0x275);
        }
        opMotionShiftSet(2, 0x43, 8, 8, 2);
        opMotionShiftSet(3, 0x4E, 8, 8, 2);
        opMotionShiftSet(4, 0x56, 8, 8, 0);
        opMotionEndWait(4);
        opMotionShiftSet(4, 0x50, 8, 8, 2);
        opWinDispOn(0);
        opWinMesSet(0, 0x4D14);
        opMotionEndWait(0);
        opMotionShiftSet(0, 0x2F, 4, 4, 2);
        opMotionShiftSet(5, 0x59, 8, 8, 2);
        opModelPosGet(5, &from.x, &from.y, &from.z);
        opModelPosGet(0xE, &to.x, &to.y, &to.z);
        r = opAngleGet(opViewScene1[0].x, opViewScene1[0].z, to.x, to.z);
        to.x = ((cosdf(r) * 60.0f) + to.x + (sindf(r) * 60.0f)) - 30.0f;
        to.z = (to.z - (sindf(r) * 60.0f)) + (cosdf(r) * 60.0f);
        to.y = from.y;
        opModelRotGet(5, &charRot.x, &charRot.y, &charRot.z);
        for (i = 0; i < 9; i++) {
            f32 rate;

            t = (f32)i;
            rate = t * 0.125f;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * rate) + from.x, ((to.y - from.y) * rate) + from.y, ((to.z - from.z) * rate) + from.z);
            opModelPosSet(5, pos.x, pos.y, pos.z);
            opModelPosSet(0x25, pos.x, pos.y, pos.z);
            if (i < 5) {
                rate = t * 0.25f;
                opModelRotSet(5, 0.0f, opAngleBlend(charRot.y, to.x - pos.x, (to.z + 10.0f) - pos.z, rate), 0.0f);
            }
            HuPrcVSleep();
        }
        opModelPosGet(5, &from.x, &from.y, &from.z);
        opModelPosGet(0xE, &to.x, &to.y, &to.z);
        opModelRotGet(5, &charRot.x, &charRot.y, &charRot.z);
        for (i = 0; i < 8; i++) {
            t = (f32)i * 0.125f;
            opModelRotSet(5, 0.0f, opAngleBlend(charRot.y, to.x - pos.x, (to.z + 10.0f) - pos.z, t), 0.0f);
            HuPrcVSleep();
        }
        opMotionShiftSet(5, 0x58, 4, 4, 2);
        HuPrcSleep(8);
        opMotionShiftSet(5, 0x5B, 4, 4, 0);
        HuPrcSleep(8);
        opModelDispOn(0xF);
        {
            s16 hook;
            s16 model;
            hook = opModelIdGet(5);
            model = opModelIdGet(0xF);
            Hu3DModelAttrChange(model, 0x4000, 0x4000);
            Hu3DModelHookSet(model, hook, "item_hook");
        }
        for (i = 1; i < 9; i++) {
            HuPrcVSleep();
        }
    }
    opMotionEndWait(5);
    if (interactive != 0) {
        HuAudFXPlay(0x27A);
    }
    opMotionShiftSet(5, 0x5F, 4, 4, 2);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D15);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D14);
        opSleep(0x50);
    }
    opWinDispOff(0);
    HuPrcSleep(0x32);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D17);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D16);
        opSleep(0x3C);
    }
    {
        Vec pos, target, charPos;
        f32 rot[8];
        s32 i;
        f32 t;
        MBCameraNearFarSet(10.0f, 10000.0f);
        opModelCreate(0x1C, 0xF0007, 0x2A9);
        opModelPosSet(0x1C, -580.0f, 60.0f, 2580.0f);
        opModelPosGet(0, &charPos.x, &charPos.y, &charPos.z);
        opModelRotSet(0x1C, 0.0f, opAngleGet(charPos.x, charPos.z, opViewScene1[0].x, opViewScene1[0].z), 0.0f);
        opModelScaleSet(0x1C, 1.0f, 1.0f, 1.0f);
        opModelDispOff(0x1C);
        opMotionShiftSet(1, 0x3C, 4, 4, 0);
        HuPrcSleep(4);
        opModelDispOn(0x1C);
        opMotionFlagReset(0x1C, 1);
        opMotionTimeSet(0x1C, 0);
        if (interactive != 0) {
            HuAudFXPlay(0x236);
        }
        opMotionEndWait(1);
        opMotionShiftSet(1, 0x38, 4, 4, 2);
        opModelRotGet(0, &target.x, &rot[0], &target.z);
        opModelRotGet(1, &target.x, &rot[1], &target.z);
        opModelRotGet(2, &target.x, &rot[2], &target.z);
        opModelRotGet(3, &target.x, &rot[3], &target.z);
        opModelRotGet(4, &target.x, &rot[4], &target.z);
        opModelRotGet(5, &target.x, &rot[5], &target.z);
        opModelPosGet(0xB, &target.x, &target.y, &target.z);
        opMotionShiftSet(2, 0x46, 4, 4, 2);
        opMotionShiftSet(3, 0x4D, 4, 4, 2);
        opMotionShiftSet(4, 0x55, 4, 4, 2);
        for (i = 0; i < 9; i++) {
            t = (f32)i * 0.125f;
            opModelPosGet(0, &pos.x, &pos.y, &pos.z);
            opModelRotSet(0, 0.0f, opAngleBlend(rot[0], target.x - pos.x, target.z - pos.z, t), 0.0f);
            opModelPosGet(2, &pos.x, &pos.y, &pos.z);
            opModelRotSet(2, 0.0f, opAngleBlend(rot[2], target.x - pos.x, target.z - pos.z, t), 0.0f);
            opModelPosGet(3, &pos.x, &pos.y, &pos.z);
            opModelRotSet(3, 0.0f, opAngleBlend(rot[3], target.x - pos.x, target.z - pos.z, t), 0.0f);
            opModelPosGet(4, &pos.x, &pos.y, &pos.z);
            opModelRotSet(4, 0.0f, opAngleBlend(rot[4], target.x - pos.x, target.z - pos.z, t), 0.0f);
            opModelPosGet(5, &pos.x, &pos.y, &pos.z);
            opModelRotSet(5, 0.0f, opAngleBlend(rot[5], target.x - pos.x, target.z - pos.z, t), 0.0f);
            opModelPosSet(5, pos.x - (t * 7.5f), pos.y, pos.z);
            HuPrcVSleep();
        }
    }
    opMotionShiftSet(2, 0x40, 4, 4, 2);
    opMotionShiftSet(3, 0x48, 4, 4, 2);
    opMotionShiftSet(4, 0x50, 4, 4, 2);
    opMotionEndWait(0x1C);
    opModelKill(0x2D);
    opModelKill(0x39);
    opModelKill(0x41);
    opModelKill(0x42);
    opModelKill(0x43);
    opModelKill(0x49);
    opModelKill(0x4A);
    opModelKill(0x4E);
    opModelKill(0x52);
    opModelKill(0x56);
    opModelKill(0x5A);
    opModelKill(0x35);
    opModelKill(0x3D);
    opModelKill(0x46);
    opModelKill(0x4D);
    opModelKill(0x55);
    opModelKill(0x5E);
    HuPrcSleep(3);
    if (interactive != 0) {
        HuAudFXPlay(0x23C);
    }
    opWipeWhiteOutCreate(0xF, 0x14);
    if (interactive != 0) {
        HuAudSeqFadeOut(0x2E);
    }
    HuPrcSleep(0x14);
    HuPrcSleep(0x14);
    {
        Vec pos;
        opModelPosGet(5, &pos.x, &pos.y, &pos.z);
        opModelPosSet(5, pos.x + 60.0f, pos.y, pos.z);
        opModelPosSet(0x25, pos.x + 60.0f, pos.y, pos.z);
    }
    opMotionCreate(0x30, 0xF000F, 0);
    opMotionCreate(0x44, 0x70025, 0);
    HuPrcSleep(3);
    opMotionCreate(0x53, 0xF0017, 0);
    opMotionCreate(0x5C, 0xF001A, 0);
    HuPrcSleep(3);
    opModelKill(0x1C);
    opModelKill(0x1D);
    opModelKill(0x1E);
    // Scene 5, background 0x22: Tumble (model 0xA0075) appears in a swirl of particles, then
    // the six characters vanish one by one.
    MBBackKill();
    MBBackLoad(0x22);
    MBCameraProcKill();
    Hu3DCamSetPerspective(0, 40.0f, 500.0f, 8000.0f);
    opCameraStart(&opViewScene1[0], &opViewScene1[1]);
    opModelKill(0xC);
    opModelKill(0xD);
    opModelKill(0xE);
    opModelKill(9);
    opModelDispOff(0xB);
    HuPrcSleep(3);
    opMotionCreate(0x31, 0x2007A, 0);
    opMotionCreate(0x3B, 0xF0013, 0);
    opMotionCreate(0x45, 0x7007A, 0);
    opMotionCreate(0x4B, 0x40003, 0);
    opMotionCreate(0x4C, 0x4007A, 0);
    opMotionCreate(0x54, 0x5007A, 0);
    opMotionCreate(0x5D, 0x6007A, 0);
    opModelCreate(0x12, 0xF0008, 0x6A9);
    opModelPosSet(0x12, -130.99998f, 0.0f, 3250.0f);
    opModelRotSet(0x12, 0.0f, 25.0f, 0.0f);
    opModelScaleSet(0x12, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x12, 1);
    {
        OpMtxObj *obj;
        Vec charPos, target, objPos, charRot;
        f32 r;
        obj = Hu3DModelObjGroupGet(opModelIdGet(0x12), "tree_kage");
        HuMtxScaleF(&obj->mtx, 0.0f, 0.0f, 0.0f);
        obj->unk1C.x = obj->unk1C.y = obj->unk1C.z = obj->unk40.x = obj->unk40.y = obj->unk40.z = 0.0f;
        opModelPosGet(3, &charPos.x, &charPos.y, &charPos.z);
        opModelRotGet(3, &charRot.x, &charRot.y, &charRot.z);
        r = opAngleGet(opViewScene1[0].x, opViewScene1[0].z, charPos.x, charPos.z);
        objPos.x = (sindf(r) * 100.0f) + (cosdf(r) * -160.0f) + charPos.x;
        objPos.y = 0.0f;
        objPos.z = (cosdf(r) * -100.0f) + (sindf(r) * -160.0f) + charPos.z;
        opModelPosSet(0x12, objPos.x, objPos.y, objPos.z);
        opModelPosGet(3, &charPos.x, &charPos.y, &charPos.z);
        opModelPosGet(0x12, &target.x, &target.y, &target.z);
        opModelRotSet(3, 0.0f, opAngleGet(charPos.x, charPos.z, target.x, target.z), 0.0f);
        opDemoMotionCycleCreate(0, 3, 0x4B, 0x48, 0, 0x26);
        opDemoMotionReplayCreate(1, 0x12, 8, 0x33);
    }
    opModelCreate(0x13, 0xF0008, 0x6A9);
    opModelPosSet(0x13, 344.0f, 0.0f, 2900.0f);
    opModelRotSet(0x13, 0.0f, 25.0f, 0.0f);
    opModelScaleSet(0x13, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x13, 1);
    {
        Vec charPos, target, objPos, charRot;
        f32 r;
        opModelPosGet(1, &charPos.x, &charPos.y, &charPos.z);
        opModelRotGet(1, &charRot.x, &charRot.y, &charRot.z);
        r = opAngleGet(opViewScene1[0].x, opViewScene1[0].z, charPos.x, charPos.z);
        objPos.x = (sindf(r) * 125.0f) + (cosdf(r) * -100.0f) + charPos.x;
        objPos.y = 0.0f;
        objPos.z = (cosdf(r) * -125.0f) + (sindf(r) * -100.0f) + charPos.z;
        opModelPosSet(0x13, objPos.x, objPos.y, objPos.z);
        opModelPosGet(1, &charPos.x, &charPos.y, &charPos.z);
        opModelPosGet(0x13, &target.x, &target.y, &target.z);
        opModelRotSet(1, 0.0f, opAngleGet(charPos.x, charPos.z, target.x, target.z), 0.0f);
        opDemoMotionCycleCreate(2, 1, 0x3B, 0x38, 0x2C, 0x28);
        opDemoMotionReplayCreate(3, 0x13, 0, 0x58);
    }
    Hu3DModelAttrChange(opModelIdGet(0xF), 0x4000, 0);
    opModelDispOff(0xF);
    Hu3DModelAttrChange(opModelIdGet(6), 0x4000, 0);
    opModelKill(6);
    {
        Vec pos;
        f32 s;
        opModelPosGet(0xF, &pos.x, &pos.y, &pos.z);
        opDemoShadowCreate(0x27, pos.x, pos.y, pos.z);
        s = (1200.0f - pos.y) * 0.00083333335f;
        opModelScaleSet(0x27, s, 1.0f, s);
    }
    opModelDispOff(0x27);
    opMotionCreate(0x6B, 0xF001C, 0);
    opWinDispOff(0);
    opMotionSet(0, 0x30, 2);
    opMotionSet(2, 0x44, 2);
    opMotionSet(3, 0x48, 2);
    opMotionSet(4, 0x53, 2);
    opMotionSet(5, 0x5C, 2);
    opWipeWhiteInCreate(0xF, 0x14);
    HuPrcSleep(0x14);
    if (interactive != 0) {
        HuAudSeqPlay(0x3B);
    }
    opWinMesSet(0, 0x4D18);
    HuPrcSleep(0x28);
    opWinDispOn(0);
    if (interactive != 0) {
        opWinMesSet(0, 0x4D19);
        opWinMesWait(0);
    } else {
        opWinMesSet(0, 0x4D18);
        opSleep(0x78);
    }
    opWinDispOff(0);
    opModelDispOn(0xF);
    opModelDispOn(0x27);
    opMotionShiftSet(0xF, 0x69, 4, 4, 2);
    {
        Vec camPos, camTarget, from, to, guidePos, pos;
        f32 rot[8];
        f32 r;
        f32 t;
        f32 s;
        f32 d;
        f32 ofs;
        s32 i;
        opCameraGet(&camPos.x, &camPos.y, &camPos.z, &camTarget.x, &camTarget.y, &camTarget.z);
        r = opAngleGet(camTarget.x, camTarget.z, camPos.x, camPos.z);
        from.y = 150.0f;
        from.x = (sindf(r) * -600.0f) + camPos.x;
        from.z = (cosdf(r) * -600.0f) + camPos.z;
        HuVecCopy3F(&to, &from);
        from.y += 900.0f;
        opModelScaleSet(0xF, 1.0f, 1.0f, 1.0f);
        if (interactive != 0) {
            HuAudFXPlay(0x23D);
        }
        for (i = 0; i < 0x15; i++) {
            t = (f32)i * 0.05f;
            t = sindf(t * 90.0f);
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t * (to.z - from.z)) + from.z);
            opModelPosSet(0xF, pos.x, pos.y, pos.z);
            opModelPosSet(0x27, pos.x, 0.0f, pos.z);
            {
                f32 scale = (1200.0f - pos.y) * 0.00083333335f;

                opModelScaleSet(0x27, scale, 1.0f, scale);
            }
            opModelRotSet(0xF, 0.0f, opAngleGet(pos.x, pos.z, opViewScene1[0].x, opViewScene1[0].z), 0.0f);
            HuPrcVSleep();
        }
        HuPrcSleep(8);
        opDemoGuideInEffCreate(4, 0xF);
        opDemoObjKill(0);
        opDemoObjKill(1);
        opDemoObjKill(2);
        opDemoObjKill(3);
        opModelPosGet(0xF, &pos.x, &pos.y, &pos.z);
        opModelRotGet(0, &to.x, &rot[0], &to.z);
        opModelRotGet(1, &to.x, &rot[1], &to.z);
        opModelRotGet(2, &to.x, &rot[2], &to.z);
        opModelRotGet(3, &to.x, &rot[3], &to.z);
        opModelRotGet(4, &to.x, &rot[4], &to.z);
        opModelRotGet(5, &to.x, &rot[5], &to.z);
        opMotionShiftSet(0, 0x33, 4, 4, 2);
        opMotionShiftSet(1, 0x3D, 4, 4, 2);
        opMotionShiftSet(2, 0x46, 4, 4, 2);
        opMotionShiftSet(3, 0x4D, 4, 4, 2);
        opMotionShiftSet(4, 0x55, 4, 4, 2);
        opMotionShiftSet(5, 0x5E, 4, 4, 2);
        for (i = 0; i < 9; i++) {
            t = (f32)i * 0.125f;
            opModelPosGet(0, &from.x, &from.y, &from.z);
            opModelRotSet(0, 0.0f, opAngleBlend(rot[0], pos.x - from.x, pos.z - from.z, t), 0.0f);
            opModelPosGet(1, &from.x, &from.y, &from.z);
            opModelRotSet(1, 0.0f, opAngleBlend(rot[1], pos.x - from.x, pos.z - from.z, t), 0.0f);
            opModelPosGet(2, &from.x, &from.y, &from.z);
            opModelRotSet(2, 0.0f, opAngleBlend(rot[2], pos.x - from.x, pos.z - from.z, t), 0.0f);
            opModelPosGet(3, &from.x, &from.y, &from.z);
            opModelRotSet(3, 0.0f, opAngleBlend(rot[3], pos.x - from.x, pos.z - from.z, t), 0.0f);
            opModelPosGet(4, &from.x, &from.y, &from.z);
            opModelRotSet(4, 0.0f, opAngleBlend(rot[4], pos.x - from.x, pos.z - from.z, t), 0.0f);
            opModelPosGet(5, &from.x, &from.y, &from.z);
            opModelRotSet(5, 0.0f, opAngleBlend(rot[5], pos.x - from.x, pos.z - from.z, t), 0.0f);
            HuPrcVSleep();
        }
        opMotionShiftSet(0, 0x28, 4, 4, 2);
        opMotionShiftSet(1, 0x38, 4, 4, 2);
        opMotionShiftSet(2, 0x40, 4, 4, 2);
        opMotionShiftSet(3, 0x48, 4, 4, 2);
        opMotionShiftSet(4, 0x50, 4, 4, 2);
        opMotionShiftSet(5, 0x58, 4, 4, 2);
        HuPrcSleep(0x10);
        opMotionShiftSet(0xF, 0x6A, 4, 4, 0);
        HuPrcSleep(0x11);
        if (interactive != 0) {
            HuAudFXPlay(0x2A8);
        }
        HuPrcSleep(0x12);
        if (interactive != 0) {
            HuAudFXPlayPlayer(0x286, 0);
            HuAudFXPlayPlayer(0x286, 1);
            HuAudFXPlayPlayer(0x286, 2);
        }
        opMotionShiftSet(0, 0x31, 4, 4, 0);
        opMotionShiftSet(1, 0x3C, 4, 4, 0);
        opMotionShiftSet(2, 0x45, 4, 4, 0);
        HuPrcSleep(3);
        if (interactive != 0) {
            HuAudFXPlayPlayer(0x286, 3);
            HuAudFXPlayPlayer(0x286, 4);
        }
        opMotionShiftSet(3, 0x4C, 4, 4, 0);
        opMotionShiftSet(4, 0x54, 4, 4, 0);
        HuPrcSleep(1);
        if (interactive != 0) {
            HuAudFXPlayPlayer(0x286, 5);
        }
        opMotionShiftSet(5, 0x5D, 4, 4, 0);
        opMotionEndWait(0xF);
        opMotionShiftSet(0xF, 0x68, 4, 4, 2);
        opMotionEndWait(0);
        opMotionShiftSet(0, 0x28, 4, 4, 2);
        opMotionShiftSet(1, 0x38, 4, 4, 2);
        opMotionShiftSet(2, 0x40, 4, 4, 2);
        opMotionEndWait(3);
        opMotionShiftSet(3, 0x48, 4, 4, 2);
        opMotionShiftSet(4, 0x50, 4, 4, 2);
        opMotionEndWait(5);
        opMotionShiftSet(5, 0x58, 4, 4, 2);
        HuPrcSleep(0x14);
        opDemoObjKill(4);
        opMotionShiftSet(0, 0x33, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        opMotionShiftSet(1, 0x3D, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        opMotionShiftSet(2, 0x46, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        opMotionShiftSet(3, 0x4D, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        opMotionShiftSet(4, 0x55, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        opMotionShiftSet(5, 0x5E, 4, 4, 2);
        opMotionSpeedSet(0, 0.6f);
        HuVecCopyXYZ(&to, -325.0f, 160.0f, 2600.0f);
        opModelPosGet(0xF, &from.x, &from.y, &from.z);
        opModelPosGet(3, &to.x, &to.y, &to.z);
        to.y = 160.0f;
        opMotionShiftSet(0xF, 0x6B, 8, 8, 2);
        HuCharTexAnimLoad(opModelIdGet(0xF), 2, 0xF, 0xA0081);
        for (i = 0; i < 0x3D; i++) {
            t = (f32)i * 0.016666668f;
            if (i != 0x3C) {
                if (i == 0x36) {
                    opDemoOutEffCreate(3, 3);
                } else if (i == 0x2D) {
                    opDemoOutEffCreate(2, 2);
                } else if (i == 0x24) {
                    opDemoOutEffCreate(0, 0);
                } else if (i == 0x1B) {
                    opDemoOutEffCreate(5, 5);
                } else if (i == 0x12) {
                    opDemoOutEffCreate(4, 4);
                } else if (i == 9) {
                    if (interactive != 0) {
                        HuAudFXPlay(0x23E);
                    }
                    opDemoOutEffCreate(1, 1);
                }
            }
            t = sindf(t * 90.0f);
            HuVecCopyXYZ(&guidePos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t * (to.z - from.z)) + from.z);
            r = opAngleGet(opViewScene1[0].x, opViewScene1[0].z, from.x, from.z);
            d = sindf(t * 90.0f) - 0.5f;
            ofs = ((-d * d) + 0.25f) * 4.0f;
            guidePos.x = (ofs * ((ofs * 20.0f * 5.0f * sindf(r)) + (cosdf(r) * 300.0f))) + guidePos.x;
            guidePos.y = 150.0f;
            guidePos.z = (ofs * ((-(ofs * 20.0f * 5.0f) * cosdf(r)) + (sindf(r) * 300.0f))) + guidePos.z;
            opModelPosSet(0xF, guidePos.x, guidePos.y, guidePos.z);
            opModelPosSet(0x27, guidePos.x, 0.0f, guidePos.z);
            s = (1200.0f - guidePos.y) * 0.00083333335f;
            opModelScaleSet(0x27, s, 1.0f, s);
            opModelRotSet(0xF, 0.0f, opAngleGet(guidePos.x, guidePos.z, opViewScene1[0].x, opViewScene1[0].z), 0.0f);
            opModelPosGet(0, &pos.x, &pos.y, &pos.z);
            opModelRotSet(0, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            opModelPosGet(1, &pos.x, &pos.y, &pos.z);
            opModelRotSet(1, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            opModelPosGet(2, &pos.x, &pos.y, &pos.z);
            opModelRotSet(2, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            opModelPosGet(3, &pos.x, &pos.y, &pos.z);
            opModelRotSet(3, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            opModelPosGet(4, &pos.x, &pos.y, &pos.z);
            opModelRotSet(4, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            opModelPosGet(5, &pos.x, &pos.y, &pos.z);
            opModelRotSet(5, 0.0f, opAngleGet(pos.x, pos.z, guidePos.x, guidePos.z), 0.0f);
            HuPrcVSleep();
        }
    }
    opMotionShiftSet(0xF, 0x68, 8, 8, 2);
    HuPrcSleep(0x28);
    opDemoObjKill(0);
    opDemoObjKill(1);
    opDemoObjKill(2);
    opDemoObjKill(3);
    opDemoObjKill(4);
    opDemoObjKill(5);
    opModelKill(0);
    opModelKill(1);
    opModelKill(2);
    opModelKill(3);
    opModelKill(4);
    opModelKill(5);
    opModelKill(0x28);
    opModelKill(0x29);
    opModelKill(0x2E);
    opModelKill(0x2F);
    opModelKill(0x30);
    opModelKill(0x31);
    opModelKill(0x33);
    opModelKill(0x38);
    opModelKill(0x3A);
    opModelKill(0x3B);
    opModelKill(0x3C);
    opModelKill(0x3D);
    opModelKill(0x40);
    opModelKill(0x44);
    opModelKill(0x46);
    opModelKill(0x48);
    opModelKill(0x4B);
    opModelKill(0x4C);
    opModelKill(0x4D);
    opModelKill(0x50);
    opModelKill(0x51);
    opModelKill(0x53);
    opModelKill(0x54);
    opModelKill(0x55);
    opModelKill(0x58);
    opModelKill(0x59);
    opModelKill(0x5B);
    opModelKill(0x5C);
    opModelKill(0x5D);
    opModelKill(0x5F);
    opModelKill(0x5E);
    opModelKill(0x69);
    opModelKill(0x6A);
    opModelKill(0xC);
    opModelKill(0xD);
    opModelKill(0x21);
    opModelKill(0x22);
    opModelKill(0x23);
    opModelKill(0x24);
    opModelKill(0x25);
    HuPrcSleep(8);
    Hu3DBGColorF = 1;
    opWipeWhiteOutCreate(0xF, 0x14);
    HuPrcSleep(0x14);
    // Scene 6: the castle grounds (directory 0xD) with red, blue and yellow stars, and the
    // stamp card (0x1D000A). The Millennium Star returns and speaks.
    MBBackKill();
    {
        Vec camPos, camOfs, basePos, camTarget;
        HuVecCopy3F(&basePos, &opDemoBasePos);
        HuVecCopy3F(&camTarget, &opDemoCameraTarget);
        HuVecCopyXYZ(&camOfs, basePos.x - camTarget.x, basePos.y - camTarget.y, basePos.z - camTarget.z);
        camPos.x = (cosdf(315.0f) * camOfs.x) + camTarget.x + (sindf(315.0f) * camOfs.z);
        camPos.y = camTarget.y + camOfs.y;
        camPos.z = (camTarget.z - (sindf(315.0f) * camOfs.x)) + (cosdf(315.0f) * camOfs.z);
        opCameraSet(camPos.x, camPos.y, camPos.z, camTarget.x, camTarget.y, camTarget.z);
        opCameraStart(&camPos, &opDemoCameraTarget);
    }
    Hu3DCamSetPerspective(0, 40.0f, 80.0f, 8000.0f);
    opModelKill(0xF);
    opModelDispOff(0x27);
    opModelKill(0x68);
    HuPrcSleep(3);
    opSprCreate(0, 0xF001D);
    opSprPosSet(0, 0x78, 0x5C);
    opSprDispOff(0);
    HuPrcSleep(3);
    opModelCreate(0x10, 0x1D000A, 0x6A9);
    opModelPosSet(0x10, 0.0f, 0.0f, 0.0f);
    opModelRotSet(0x10, 270.0f, 180.0f, 0.0f);
    opModelScaleSet(0x10, 3.0f, 3.0f, 3.0f);
    opMotionTimeSet(0x10, 0);
    opMotionFlagSet(0x10, 1);
    opModelDispOff(0x10);
    opModelCreate(0x14, 0xD000A, 0x2002A9);
    opModelPosSet(0x14, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x14, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x14, 0);
    opMotionFlagSet(0x14, 1);
    opModelCreate(9, 0xD0000, 0x2002A9);
    opModelPosSet(9, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(9, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(9, 0);
    opMotionFlagSet(9, 1);
    opModelDispOff(9);
    opModelCreate(0x15, 0xD0001, 0x2A9);
    opModelPosSet(0x15, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x15, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x15, 0);
    opMotionFlagSet(0x15, 1);
    opModelCreate(0x16, 0xD0002, 0x2A9);
    opModelPosSet(0x16, 0.0f, 0.0f, -585.0f);
    opModelScaleSet(0x16, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x16, 0);
    opMotionFlagSet(0x16, 1);
    {
        s16 model;
        model = opModelIdGet(0x16);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "mario")->mtx, 0.0f, -4000.0f, 0.0f);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "luigi")->mtx, 0.0f, -4000.0f, 0.0f);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "peach")->mtx, 0.0f, -4000.0f, 0.0f);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "yoshi")->mtx, 0.0f, -4000.0f, 0.0f);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "wario")->mtx, 0.0f, -4000.0f, 0.0f);
        HuMtxTransF(&Hu3DModelObjGroupGet(model, "donkey")->mtx, 0.0f, -4000.0f, 0.0f);
    }
    {
        Vec pos;
        HuVecCopyXYZ(&pos, 0.0f, 0.0f, -200.0f);
        pos.z -= 8.0f;
        opModelCreate(0x17, 0xD0003, 0x2A9);
        opModelPosSet(0x17, pos.x, pos.y, pos.z);
    }
    opModelScaleSet(0x17, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x17, 0);
    opMotionFlagSet(0x17, 1);
    opModelCreate(0x18, 0xD0004, 0x2A9);
    opModelPosSet(0x18, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x18, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x18, 0);
    opMotionFlagSet(0x18, 1);
    opModelCreate(0x19, 0xD0005, 0x2A9);
    opModelPosSet(0x19, 325.0f, 9.5f, 45.0f);
    opModelScaleSet(0x19, 1.0f, 1.0f, 1.0f);
    opMotionTimeSet(0x19, 0);
    opMotionFlagSet(0x19, 1);
    opModelCreate(0x1D, 0xD0007, 0x6A9);
    opModelPosSet(0x1D, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x1D, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x1D, 1);
    opModelIdGet(0x1D);
    opModelDispOff(0x1D);
    opModelCreate(0x1E, 0xD0008, 0x6A9);
    opModelPosSet(0x1E, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x1E, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x1E, 1);
    opModelIdGet(0x1E);
    opModelDispOff(0x1E);
    opModelCreate(0x1F, 0xD0009, 0x6A9);
    opModelPosSet(0x1F, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(0x1F, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x1F, 1);
    opModelIdGet(0x1F);
    opModelDispOff(0x1F);
    opModelCreate(0x1B, 0xB0001, 0x6A9);
    opModelPosSet(0x1B, 0.0f, -120.0f, 300.0f);
    opModelScaleSet(0x1B, 1.8f, 1.0f, 1.8f);
    opMotionTimeSet(0x1B, 0);
    opMotionFlagSet(0x1B, 1);
    opModelDispOff(0x1B);
    opMotionCreate(0x6E, 0xA0125, 0);
    opMotionCreate(0x6F, 0xA0129, 0);
    opWipeWhiteInCreate(0xF, 0x10);
    {
        Vec camPos, camTarget, camOfs;
        Vec from, to, pos;
        f32 t, r, s;
        s32 i;
        opCameraGet(&camPos.x, &camPos.y, &camPos.z, &camTarget.x, &camTarget.y, &camTarget.z);
        HuVecCopyXYZ(&camOfs, camPos.x - camTarget.x, camPos.y - camTarget.y, camPos.z - camTarget.z);
        for (i = 0; i < 0x1F; i++) {
            t = (f32)i * 0.016393442f;
            t = sindf(t * 90.0f);
            camPos.x = ((t * 0.4f + 0.6f) * ((cosdf(t * 45.0f) * camOfs.x) + (sindf(t * 45.0f) * camOfs.z))) + camTarget.x;
            camPos.y = ((t * 0.4f + 0.6f) * -150.0f) + camTarget.y + camOfs.y;
            camPos.z = ((t * 0.4f + 0.6f) * ((-camOfs.x * sindf(t * 45.0f)) + (cosdf(t * 45.0f) * camOfs.z))) + camTarget.z;
            opCameraSet(camPos.x, camPos.y, camPos.z, camTarget.x, camTarget.y, camTarget.z);
            HuPrcVSleep();
        }
        opModelDispOn(0xB);
        opMotionSet(0xB, 0x6D, 2);
        opMotionFlagSet(0xB, 1);
        opMotionTimeSet(0xB, 0);
        HuVecCopyXYZ(&to, 0.0f, 325.0f, 300.0f);
        HuVecCopy3F(&from, &to);
        from.y += 400.0f;
        opModelPosSet(0xB, from.x, from.y, from.z);
        opModelRotSet(0xB, 0.0f, 0.0f, 0.0f);
        for (i = 0; i < 0x33; i++) {
            t = (f32)i * 0.02f;
            t = sindf(t * 90.0f);
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t * (to.z - from.z)) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            if (i < 0x1E) {
                t = (f32)(i + 0x1F) * 0.016393442f;
                t = sindf(t * 90.0f);
                camPos.x = ((t * 0.4f + 0.6f) * ((cosdf(t * 45.0f) * camOfs.x) + (sindf(t * 45.0f) * camOfs.z))) + camTarget.x;
                camPos.y = ((t * 0.4f + 0.6f) * -150.0f) + camTarget.y + camOfs.y;
                camPos.z = ((t * 0.4f + 0.6f) * ((-camOfs.x * sindf(t * 45.0f)) + (cosdf(t * 45.0f) * camOfs.z))) + camTarget.z;

                opCameraSet(camPos.x, camPos.y, camPos.z, camTarget.x, camTarget.y, camTarget.z);
            }
            HuPrcVSleep();
        }
        HuPrcSleep(0x14);
        opMotionFlagReset(0xB, 3);
        opMotionEndWait(0xB);
        if (interactive != 0) {
            HuAudFXPlay(0x159);
        }
        opMotionSet(0xB, 0x6E, 2);
        opDemoStarWaitCreate(0, 0xB, pos.x, pos.y, pos.z, 50.0f, 0x1E);
        HuPrcSleep(0x14);
        opWinDispOn(0);
        if (interactive != 0) {
            opWinMesSet(0, 0x4D1B);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D1A);
            opSleep(0x3C);
        }
        if (interactive != 0) {
            opWinMesSet(0, 0x4D1D);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D1C);
            opSleep(0x78);
        }
        opWinDispOff(0);
    }
    {
        Vec from, to, pos;
        s32 i;
        f32 t;
        f32 s;
        if (interactive != 0) {
            opDemoObjKill(0);
            opModelPosGet(0xB, &pos.x, &pos.y, &pos.z);
            HuVecCopyXYZ(&from, pos.x, pos.y, pos.z);
            HuVecCopyXYZ(&to, from.x + 240.0f, from.y + 25.0f, from.z - 150.0f);
            for (i = 0; i < 0x1F; i++) {
                t = (f32)i * 0.033333335f;
                HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t * (to.z - from.z)) + from.z);
                opModelPosSet(0xB, pos.x, pos.y, pos.z);
                HuPrcVSleep();
            }
            opDemoStarWaitCreate(0, 0xB, pos.x, pos.y, pos.z, 50.0f, 0x1E);
            opModelDispOn(0x1B);
            opModelPosSet(0x1B, -215.0f, 168.0f, pos.z + 20.0f);
            opModelScaleSet(0x1B, 1.0f, 1.0f, 1.0f);
            opMotionTimeSet(0x1B, 0);
            opMotionFlagReset(0x1B, 1);
            if (interactive != 0) {
                HuAudFXPlay(0x241);
            }
            {
                Vec starPos;
                Vec2f screenPos;
                HuPrcSleep(8);
                opModelDispOn(0x10);
                opModelScaleSet(0x10, 3.0f, 3.0f, 3.0f);
                opModelPosSet(0x10, -190.0f, 268.0f, pos.z);
                opDemoStarWaitCreate(6, 0x10, -190.0f, 268.0f, pos.z, 25.0f, 0x32);
                opMotionEndWait(0x1B);
                opModelDispOff(0x1B);
                opWinDispOn(0);
                if (interactive != 0) {
                    opWinMesSet(0, 0x4D1E);
                    opWinMesWait(0);
                }
                opWinDispOff(0);
                opDemoObjKill(6);
                HuPrcSleep(1);
                opModelPosGet(0x10, &starPos.x, &starPos.y, &starPos.z);
                Hu3DCam3DToScreen(0, &starPos, &screenPos);
                screenPos.y -= 8.0f;
                opSprDispOn(0);
                opModelDispOff(0x10);
                for (i = 0; i < 0x11; i++) {
                    t = (f32)i * 0.0625f;
                    opSprPosSet(0, (t * (160.0f - screenPos.x)) + screenPos.x, (t * (120.0f - screenPos.y)) + screenPos.y);
                    s = t * 0.85f + 0.15f;
                    opSprScaleSet(0, s, s);
                    HuPrcVSleep();
                }
                opSprScaleSet(0, 1.0f, 1.0f);
                HuPrcSleep(0x3C);
                for (i = 0; i < 0x11; i++) {
                    t = (f32)(0x10 - i) * 0.0625f;
                    opSprPosSet(0, (t * (160.0f - screenPos.x)) + screenPos.x, (t * (120.0f - screenPos.y)) + screenPos.y);
                    s = t * 0.85f + 0.15f;
                    opSprScaleSet(0, s, s);
                    HuPrcVSleep();
                }
                opSprDispOff(0);
                opModelDispOn(0x10);
                HuPrcSleep(1);
                opDemoStarWaitCreate(6, 0x10, starPos.x, starPos.y, starPos.z, 25.0f, 0x32);
                opWinDispOn(0);
                if (interactive != 0) {
                    opWinMesSet(0, 0x4D1F);
                    opWinMesWait(0);
                }
                opWinDispOff(0);
                opDemoObjKill(6);
                HuPrcSleep(1);
                opModelPosGet(0x10, &starPos.x, &starPos.y, &starPos.z);
                opModelPosSet(0x1B, starPos.x, starPos.y - 100.0f, starPos.z);
                opModelDispOn(0x1B);
                opModelScaleSet(0x1B, 1.0f, 1.0f, 1.0f);
                opMotionTimeSet(0x1B, 4);
                opMotionFlagReset(0x1B, 1);
                if (interactive != 0) {
                    HuAudFXPlay(0x242);
                }
                opModelDispOff(0x10);
                opModelKill(0x10);
                opMotionEndWait(0x1B);
                opModelDispOff(0x1B);
                opModelPosSet(0x1B, 0.0f, -120.0f, 300.0f);
                opModelScaleSet(0x1B, 8.0f, 1.0f, 8.0f);
                opMotionFlagSet(0x1B, 1);
            }
        }
        HuPrcSleep(0x24);
        opWinDispOn(0);
        if (interactive != 0) {
            opWinMesSet(0, 0x4D22);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D21);
            opSleep(0x3C);
        }
        opMotionShiftSet(0xB, 0x6F, 4, 4, 2);
        opWinDispOff(0);
        opDemoObjKill(0);
        HuPrcSleep(1);
        opModelPosGet(0xB, &from.x, &from.y, &from.z);
        HuVecCopyXYZ(&to, 0.0f, from.y - 20.0f, from.z - 100.0f);
        for (i = 0; i < 0x3D; i++) {
            t = (f32)i * 0.016666668f;
            t = sindf(t * 90.0f);
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t * (to.z - from.z)) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            {
                f32 scale = (((1.0f - t) * 0.1f) + 0.9f) * 2.5f;

                opModelScaleSet(0xB, scale, scale, scale);
            }
            HuPrcVSleep();
        }
        HuPrcSleep(0xA);
        opModelPosGet(0xB, &from.x, &from.y, &from.z);
        HuVecCopyXYZ(&to, 0.0f, 1250.0f, from.z);
        for (i = 0; i < 0x1F; i++) {
            t = (f32)i * 0.033333335f;
            t = t * t;
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t + (to.z - from.z)) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            HuPrcVSleep();
        }
        opModelDispOn(0x27);
        opModelPosSet(0x27, 0.0f, 0.0f, 300.0f);
        opModelScaleSet(0x27, 0.01f, 1.0f, 0.01f);
        opModelScaleSet(0xB, 1.0f, 1.0f, 1.0f);
        HuVecCopyXYZ(&from, 0.0f, pos.y, 300.0f);
        HuVecCopyXYZ(&to, 0.0f, -90.0f, 300.0f);
        HuPrcSleep(0x1E);
        for (i = 0; i < 0x21; i++) {
            t = (f32)i * 0.028571429f;
            t = t * t;
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t + (to.z - from.z)) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            s = (1250.0f - pos.y) * 0.0008f;
            opModelScaleSet(0x27, s, 1.0f, s);
            HuPrcVSleep();
        }
        if (interactive != 0) {
            HuAudFXPlay(0x23F);
        }
        opModelPosSet(0x1B, 0.0f, -120.0f, 300.0f);
        opModelScaleSet(0x1B, 1.8f, 1.0f, 1.8f);
        opModelDispOn(0x1B);
        opMotionTimeSet(0x1B, 0);
        opMotionFlagReset(0x1B, 1);
        opModelDispOn(0x1D);
        opModelDispOn(0x1E);
        opModelDispOn(0x1F);
        {
            Vec basePos, starPos;
            HuVecCopyXYZ(&basePos, 0.0f, 0.0f, 300.0f);
            HuVecCopyXYZ(&starPos, 250.0f, 25.0f, 355.0f);
            opDemoFlyInCreate(8, 0x1D, &basePos, &starPos, "star_red", "red_kage");
            HuVecCopyXYZ(&starPos, -250.0f, 25.0f, 355.0f);
            opDemoFlyInCreate(9, 0x1E, &basePos, &starPos, "star_blue", "blue_kage");
            HuVecCopyXYZ(&starPos, 0.0f, 25.0f, 70.0f);
            opDemoFlyInCreate(0xA, 0x1F, &basePos, &starPos, "star_yellow", "yellow_kage");
        }
        opModelDispOn(9);
        opModelDispOff(0x14);
        for (i = 0x21; i < 0x24; i++) {
            t = (f32)i * 0.028571429f;
            t = t * t;
            HuVecCopyXYZ(&pos, (t * (to.x - from.x)) + from.x, (t * (to.y - from.y)) + from.y, (t + (to.z - from.z)) + from.z);
            opModelPosSet(0xB, pos.x, pos.y, pos.z);
            s = (1250.0f - pos.y) * 0.0008f;
            opModelScaleSet(0x27, s, 1.0f, s);
            HuPrcVSleep();
        }
    }
    opModelDispOff(0xB);
    HuPrcSleep(0x2D);
    opMotionEndWait(0x1B);
    opModelDispOff(0x1B);
    opModelKill(0x1B);
    opModelDispOff(0x27);
    opModelKill(0x27);
    HuPrcSleep(0x3C);
    if (interactive == 0) {
        omDelPrcObj(NULL);
        while (TRUE) {
            HuPrcVSleep();
        }
    }
    Hu3DBGColorF = 1;
    // Last scene, background 0x22: Baby Bowser (model 0xA00EE) appears and speaks, then the
    // demo is marked finished.
    MBBackKill();
    MBBackLoad(0x22);
    MBCameraProcKill();
    Hu3DCamSetPerspective(0, 40.0f, 500.0f, 8000.0f);
    opCameraStart(&opViewScene1[0], &opViewScene1[1]);
    HuAuraKill(opModelIdGet(0xB));
    opDemoObjKill(8);
    opDemoObjKill(9);
    opDemoObjKill(0xA);
    opModelDispOff(0xB);
    opModelKill(0xB);
    opModelKill(0x6C);
    opModelKill(0x6D);
    opModelKill(0x6E);
    opModelKill(0x6F);
    opModelKill(0x14);
    opModelKill(0x15);
    opModelKill(0x16);
    opModelKill(0x17);
    opModelKill(0x18);
    opModelKill(0x19);
    opModelKill(0x1D);
    opModelKill(0x1E);
    opModelKill(0x1F);
    opModelKill(9);
    opMotionTimeSet(0x12, 0);
    opMotionFlagSet(0x12, 1);
    opMotionTimeSet(0x13, 0);
    opMotionFlagSet(0x13, 1);
    opModelDispOff(0x20);
    opModelCreate(0x11, 0xA00EE, 0x6A9);
    opModelPosSet(0x11, -40.0f, 0.0f, 2775.0f);
    opModelScaleSet(0x11, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(0x11, 2);
    opModelDispOn(0x20);
    opModelScaleSet(0x20, 1.0f, 1.0f, 1.0f);
    opModelPosSet(0x20, -40.0f, 0.0f, 2775.0f);
    {
        Vec from, to, pos;
        f32 rot;
        f32 rotY;
        s32 i;
        f32 t;
        HuVecCopyXYZ(&from, -880.0f, 0.0f, 2820.0f);
        HuVecCopyXYZ(&to, -53.0f, 0.0f, 2807.0f);
        opMotionCreate(0x71, 0xA00F1, 0);
        t = 0.6166667f;
        HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
        opModelPosSet(0x11, pos.x, pos.y, pos.z);
        opModelPosSet(0x20, pos.x, pos.y, pos.z);
        rotY = opAngleGet(pos.x, pos.z, opViewScene1[0].x, opViewScene1[0].z);
        opModelRotSet(0x11, 0.0f, rotY, 0.0f);
        opMotionShiftSet(0x11, 0x71, 8, 8, 2);
        HuPrcSleep(0xA);
        if (interactive != 0) {
            HuAudFXPlay(0x2A0);
        }
        opWinDispOn(0);
        opWinMesSet(0, 0x4D25);
        HuPrcSleep(0x12);
        opMotionSpeedSet(0x11, 1.4f);
        for (i = 0; i < 8; i++) {
            t = (f32)i * 0.125f;
            opModelPosGet(0x11, &pos.x, &pos.y, &pos.z);
            rot = opAngleBlend(rotY, to.x - pos.x, to.z - pos.z, t);
            opModelRotSet(0x11, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
        rotY = opAngleGet(from.x, from.z, to.x, to.z);
        rot = rotY;
        opModelRotSet(0x11, 0.0f, rot, 0.0f);
        for (i = 0x25; i < 0x3D; i++) {
            t = (f32)i * 0.016666668f;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0x11, pos.x, pos.y, pos.z);
            opModelPosSet(0x20, pos.x, pos.y, pos.z);
            HuPrcVSleep();
        }
        opMotionSpeedSet(0x11, 1.0f);
        opModelRotGet(0x11, &rot, &rotY, &rot);
        for (i = 0; i < 0x10; i++) {
            t = (f32)i * 0.0625f;
            opModelPosGet(0x11, &pos.x, &pos.y, &pos.z);
            rot = opAngleBlend(rotY, opViewScene1[0].x - pos.x, opViewScene1[0].z - pos.z, t);
            opModelRotSet(0x11, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
        opModelPosGet(0x11, &pos.x, &pos.y, &pos.z);
        if (interactive != 0) {
            opWinMesSet(0, 0x4D26);
            opWinMesWait(0);
        } else {
            opWinMesSet(0, 0x4D25);
            HuPrcSleep(0x46);
        }
        opWinDispOff(0);
        opModelPosGet(0x11, &from.x, &from.y, &from.z);
        HuVecCopyXYZ(&to, 800.0f, 0.0f, 3030.0f);
        opModelRotGet(0x11, &rot, &rotY, &rot);
        for (i = 0; i < 0x10; i++) {
            t = (f32)i * 0.0625f;
            opModelPosGet(0x11, &pos.x, &pos.y, &pos.z);
            rot = opAngleBlend(rotY, to.x - pos.x, to.z - pos.z, t);
            opModelRotSet(0x11, 0.0f, rot, 0.0f);
            HuPrcVSleep();
        }
        opMotionSpeedSet(0x11, 1.4f);
        for (i = 0; i < 0x3D; i++) {
            t = (f32)i * 0.016666668f;
            HuVecCopyXYZ(&pos, ((to.x - from.x) * t) + from.x, ((to.y - from.y) * t) + from.y, ((to.z - from.z) * t) + from.z);
            opModelPosSet(0x11, pos.x, pos.y, pos.z);
            opModelPosSet(0x20, pos.x, pos.y, pos.z);
            HuPrcVSleep();
            if (i == 0xA) {
                opDemoEndSet(1);
            }
        }
    }
    {
        s32 i;
        for (i = 0; i < 0x1E; i++) {
            HuPrcVSleep();
        }
    }
    omDelPrcObj(NULL);
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Free the windows, effects, models and sprites of the demo.
void opDemoEventKill(void) {
    opWinKillAll();
    opContErrorKill();
    opShakeKill();
    opWipeKill(0xF);
    opDemoObjKillAll();
    opDemoModelKill();
    opDemoSprKill();
    MBBackKill();
}

// Mark that no camera shake is running.
void opShakeInit(void) {
    opShake.obj = NULL;
}

// Stop the camera shake and restore the view.
void opShakeKill(void) {
    OpShake *task = &opShake;

    if (task->obj != NULL) {
        CameraViewportSet(0, &opShakeViewEye, &opShakeViewTarget);
        MBCameraOffsetSet(0, 0);
        omDelObj(task->obj);
    }
    opShake.obj = NULL;
}

void MBCameraOffsetSet(s16 x, s16 y);

// Shake the view a little less each frame.
void opShakeMain(omObjData *obj) {
    f32 shake;
    f32 offset;
    Vec at;

    opShake.side = ~opShake.side;
    if (opShake.side != 0) {
        shake = rand8();
    } else {
        shake = -(f32)rand8();
    }
    shake *= 0.003921569f;
    shake *= (1.0f - opShake.frame * 0.125f) * 0.8f + 0.2f;
    offset = shake * opShake.strength;
    HuVecCopy3F(&at, &opShakeViewTarget);
    at.y = offset + offset + at.y;
    CameraViewportSet(0, &opShakeViewEye, &at);
    MBCameraOffsetSet(0, -offset);
    if (++opShake.frame > opShake.length) {
        CameraViewportSet(0, &opShakeViewEye, &opShakeViewTarget);
        MBCameraOffsetSet(0, 0);
        opShakeKill();
    }
}

void opShakeMain(omObjData *obj);

// Start a camera shake of a given length and strength.
void opShakeStart(s32 frames, f32 strength) {
    opShake.frame = 0;
    opShake.length = frames;
    opShake.strength = strength;
    opShake.side = 1;
    opShake.obj = omAddObj(6, 0, 0, -1, opShakeMain);
}

// Create a character model at a position.
void opDemoCharCreate(s32 index, s32 dataNum, f32 x, f32 y, f32 z) {
    opModelCreate(index, dataNum, 0x6A9);
    opModelPosSet(index, x, y, z);
    opModelRotSet(index, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(index, 1.0f, 1.0f, 1.0f);
    opMotionFlagSet(index, 2);
}

// Create a shadow model.
void opDemoShadowCreate(s32 index, f32 x, f32 y, f32 z) {
    opModelCreate(index, 9, 0x229);
    opModelPosSet(index, x, y, z);
    opModelRotSet(index, 0.0f, 0.0f, 0.0f);
    opModelScaleSet(index, 1.0f, 1.0f, 1.0f);
}

// Free the demo's models.
void opDemoModelKill(void) {
    opModelKillAll();
}

// Free the demo's sprites.
void opDemoSprKill(void) {
    opSprKillAll();
}

// Set the default camera position, target and up direction.
void opCameraInit(void) {
    opCamera.obj = NULL;
    HuVecCopyXYZ(&opCamera.pos, 350.0f, 190.0f, 3770.0f);
    HuVecCopyXYZ(&opCamera.target, -1000.0f, 130.0f, 450.0f);
    HuVecCopyXYZ(&opCamera.up, 0.0f, 1.0f, 0.0f);
}

// Set the camera and start applying it every frame.
void opCameraStart(Vec *pos, Vec *target) {
    opCameraStop();
    HuVecCopy3F(&opCamera.pos, pos);
    HuVecCopy3F(&opCamera.target, target);
    opCamera.obj = omAddObj(6, 0, 0, -1, opCameraMain);
}

// Stop applying the camera.
void opCameraStop(void) {
    if (opCamera.obj != NULL) {
        omDelObj(opCamera.obj);
    }
    opCamera.obj = NULL;
}

// Point the game camera from the stored values.
void opCameraApply(void) {
    Hu3DCamSetPositionOrientation(0, &opCamera.pos, &opCamera.target, &opCamera.up);
    Hu3DCamUpdateMtx(0);
}

// Apply the camera each frame.
void opCameraMain(void) {
    opCameraApply();
}

// Read the camera position and target.
void opCameraGet(f32 *posX, f32 *posY, f32 *posZ, f32 *targetX, f32 *targetY, f32 *targetZ) {
    *posX = opCamera.pos.x;
    *posY = opCamera.pos.y;
    *posZ = opCamera.pos.z;
    *targetX = opCamera.target.x;
    *targetY = opCamera.target.y;
    *targetZ = opCamera.target.z;
}

// Set the camera position and target.
void opCameraSet(f32 posX, f32 posY, f32 posZ, f32 targetX, f32 targetY, f32 targetZ) {
    HuVecCopyXYZ(&opCamera.pos, posX, posY, posZ);
    HuVecCopyXYZ(&opCamera.target, targetX, targetY, targetZ);
}

// Angle from one point to another, in degrees.
f32 opAngleGet(f32 fromX, f32 fromZ, f32 toX, f32 toZ) {
    return -(atan2df(toZ - fromZ, toX - fromX) - 90.0f);
}

// Turn an angle toward a target angle by at most a step.
f32 opAngleStep(f32 current, f32 target, f32 step) {
    f32 diff = target - current;

    diff = (diff < 0.0f) ? diff + 360.0f : diff;
    if (diff > 180.0f) {
        if (diff > 360.0f - step) {
            return target;
        }
        return current - step;
    }
    if (diff < step) {
        return target;
    }
    return current + step;
}

// Angle part of the way (rate) from one direction to another, both given as x and z. The cross
// product picks which way round to turn. Returns the target angle if they are within 5 degrees.
f32 opAngleDirBlend(f32 fromX, f32 fromZ, f32 toX, f32 toZ, f32 rate) {
    f32 from;
    f32 to;
    f32 angle;

    from = opAngleGet(0.0f, 0.0f, fromX, fromZ);
    if (from < 0.0f) {
        from += 360.0f;
    }
    to = opAngleGet(0.0f, 0.0f, toX, toZ);
    if (to < 0.0f) {
        to += 360.0f;
    }
    if (((to - from < 0.0f) ? -(to - from) : (to - from)) < 5.0f) {
        return to;
    }

    if (-fromZ * toX + fromX * toZ > 0.0f) {
        f32 end = (to - from < 0.0f) ? to : to - 360.0f;

        angle = (end - from) * rate + from;
        if (angle < 0.0f) {
            angle += 360.0f;
        }
    } else {
        f32 end = (to - from > 0.0f) ? to : to + 360.0f;

        angle = (end - from) * rate + from;
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        // to is not used after this, but gcc needs the check to pick the right float registers
        if (to > 360.0f) {
            to -= 360.0f;
        }
    }
    return angle;
}

// Turn an angle part of the way toward a direction.
f32 opAngleBlend(f32 current, f32 dirX, f32 dirZ, f32 rate) {
    f32 diff = opAngleGet(0.0f, 0.0f, dirX, dirZ);

    if (diff < 0.0f) {
        diff += 360.0f;
    }
    diff -= current;
    diff = (diff < 0.0f) ? diff + 360.0f : diff;
    if (diff > 180.0f) {
        return -(360.0f - diff) * rate + current;
    }
    return diff * rate + current;
}

s16 opSwirlFadeCreate(s32 dataNum, s32 attr);
s32 opSwirlFadeSpawn(s16 model, f32 x, f32 y, f32 z, f32 height);

// Effect: a trail of particles that spirals inward for 120 frames; the message window is closed at
// frame 90. The arguments are not used.
void opDemoLightShow(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    s16 model1 = opSwirlFadeCreate(0x110012, 0x689);
    s16 model2 = opSwirlFadeCreate(0x110012, 0x689);
    Vec pos;
    f32 t;
    f32 angle;
    f32 size;
    s32 i;

    HuVecCopyXYZ(&pos, 0, 0, 0);
    for (i = 0; i < 120; i++) {
        if (i == 90) {
            opWinDispOff(0);
        }
        // Going through t is needed to match (keeps 1.0f in a register).
        t = 120.0f;
        t = i * (1.0f / t);
        HuSqrtf(t);
        angle = t * 360.0f;
        t = 1.0f - t;
        size = t * 8.0f;
        pos.x = t * 100.0f * sindf(angle);
        pos.y = 40.0f - pos.x * 0.2f - t * 120.0f * cosdf(angle);
        pos.z = t * 800.0f * cosdf(angle) + -200.0f;
        opSwirlFadeSpawn(model1, pos.x, pos.y, pos.z, size);
        opSwirlFadeSpawn(model1, pos.x, pos.y, pos.z, size);
        opSwirlFadeSpawn(model2, pos.x, pos.y, pos.z, size);
        opSwirlFadeSpawn(model2, pos.x, pos.y, pos.z, size);
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    Hu3DModelKill(model1);
    Hu3DModelKill(model2);
}

extern Vec opSwirlSize;
extern s32 opSwirlNum;
void opSwirlHook(s16 model);

// Load a model as a swirl: particles that circle around a point (see opSwirlHook).
s16 opSwirlCreate(s32 dataNum, s32 attr) {
    s16 model;
    HmfData *hmf;
    OpSwirlWork *work;
    OpSwirlParticle *particle;
    f32 radius;
    f32 radiusSpeed;
    f32 angleSpeed;
    s16 i;

    HuVecCopyXYZ(&opSwirlSize, 0.0f, 0.0f, 0.0f);
    opSwirlNum = 0;
    model = ModelRead3(dataNum, attr);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, opSwirlHook);
    hmf = HmfModelData[model].hmf;
    work = (OpSwirlWork *)HmfModelData[model].unkBC;
    particle = work->particles;
    work->duration = 30.0f;
    work->totalAngle = 720.0f;
    work->maxRadius = 80.0f;
    work->lifeStep = 5.0f;
    radius = work->maxRadius / 10.0f;
    radiusSpeed = (work->maxRadius - radius) / work->duration;
    angleSpeed = work->totalAngle / work->duration;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        particle->angle = particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->radius = radius;
        particle->radiusSpeed = radiusSpeed;
        particle->angleSpeed = angleSpeed;
        particle->size = particle->dirXZ = particle->dirY = 0.0f;
        particle->life = 180.0f;
    }
    return model;
}

void opSwirlFadeHook(s16 model);

// Load a model as a cloud: particles that drift and fade (see opSwirlFadeHook).
s16 opSwirlFadeCreate(s32 dataNum, s32 attr) {
    s16 model;
    HmfData *hmf;
    OpSwirlWork *work;
    OpSwirlParticle *particle;
    f32 radius;
    f32 radiusSpeed;
    f32 angleSpeed;
    s16 i;

    HuVecCopyXYZ(&opSwirlSize, 0.0f, 0.0f, 0.0f);
    opSwirlNum = 0;
    model = ModelRead3(dataNum, attr);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, opSwirlFadeHook);
    hmf = HmfModelData[model].hmf;
    work = (OpSwirlWork *)HmfModelData[model].unkBC;
    particle = work->particles;
    work->duration = 30.0f;
    work->totalAngle = 720.0f;
    work->maxRadius = 80.0f;
    work->lifeStep = 5.0f;
    radius = work->maxRadius / 10.0f;
    radiusSpeed = (work->maxRadius - radius) / work->duration;
    angleSpeed = work->totalAngle / work->duration;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        particle->angle = particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->radius = radius;
        particle->radiusSpeed = radiusSpeed;
        particle->angleSpeed = angleSpeed;
        particle->size = particle->dirXZ = particle->dirY = 0.0f;
        particle->life = 180.0f;
    }
    return model;
}

// Step of the overlay's own random number generator (the Park-Miller constants). A seed of 0 is
// replaced with a new one.
s32 opRandStep(u32 seed) {
    u32 hi;
    u32 lo;

    if (seed == 0) {
        seed = rand8();
        seed ^= osGetCount();
        seed ^= 0xD826BC89;
    }
    hi = seed / 127773;
    lo = seed % 127773;
    seed = hi * 2836;
    return seed - lo * 16807;
}

// Step the random number generator once.
void opRandUpdate(void) {
    opRandSeed = opRandStep(opRandSeed);
}

// Random number from 0 to max - 1.
u32 opRandMod(u32 max) {
    s32 next;

    next = opRandStep(opRandSeed);
    opRandSeed = next;
    return (u32)(next & 0x7FFFFFFF) % max;
}

// Start one free particle of a swirl at a point, with a random angle and tilt.
s32 opSwirlSpawn(s16 model, f32 x, f32 y, f32 z) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work = (OpSwirlWork *)HmfModelData[model].unkBC;
    OpSwirlParticle *particle = work->particles;
    f32 angle;
    s16 i;

    work->center.x = x;
    work->center.y = y;
    work->center.z = z;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->life >= 180.0f) {
            particle->angle = opRandMod(360);
            particle->radius = work->maxRadius / 10.0f;
            angle = (f32)opRandMod(150) - 75.0f;
            particle->dirY = sindf(angle);
            particle->dirXZ = cosdf(angle);
            particle->size = 0.0f;
            particle->life = 0.0f;
            return 1;
        }
    }
    return 0;
}

extern Vec opSwirlSize;

// Start one free particle of a cloud at a point, with the given size and a random velocity (kept in
// angleSpeed, dirY and dirXZ as x, y and z).
s32 opSwirlFadeSpawn(s16 model, f32 x, f32 y, f32 z, f32 height) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work;
    OpSwirlParticle *particle;
    s16 i;

    opSwirlSize.x = x;
    opSwirlSize.y = x;
    opSwirlSize.z = x;
    work = (OpSwirlWork *)HmfModelData[model].unkBC;
    particle = work->particles;
    work->center.x = x;
    work->center.y = y;
    work->center.z = z;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        if (particle->life >= 180.0f) {
            particle->life = 0.0f;
            particle->angleSpeed = sindf(opRandMod(360));
            particle->dirY = sindf(opRandMod(360));
            particle->dirXZ = sindf(opRandMod(360));
            particle->pos.x = work->center.x;
            particle->pos.z = work->center.z;
            particle->pos.y = work->center.y;
            particle->size = height;
            return 1;
        }
    }
    return 0;
}

// Update hook of a swirl: move each live particle around its widening circle; its size follows
// sin(life) until life reaches 180.
void opSwirlHook(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    OpSwirlWork *work = (OpSwirlWork *)HmfModelData[model].unkBC;
    OpSwirlParticle *particle = work->particles;
    s16 i = 0;
    s16 count = hmf->unk1A;
    f32 r;

    for (; i < count; i++, particle++) {
        if (particle->life < 180.0f) {
            particle->angle += particle->angleSpeed;
            if (particle->angle < 0.0f) {
                particle->angle += 360.0f;
            } else if (particle->angle >= 360.0f) {
                particle->angle -= 360.0f;
            }
            particle->radius += particle->radiusSpeed;
            r = particle->radius * particle->dirXZ;
            particle->pos.x = r * sindf(particle->angle) + work->center.x;
            particle->pos.z = r * cosdf(particle->angle) + work->center.z;
            particle->pos.y = particle->radius * particle->dirY + work->center.y;
            particle->life += work->lifeStep;
            if (particle->life > 180.0f) {
                particle->life = 180.0f;
            }
            particle->size = sindf(particle->life) * work->lifeStep;
        }
    }
    work->frame++;
}

// Update hook of a cloud: move each live particle, shrink it and drop it at size 0.
void opSwirlFadeHook(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    HmfModelData_UnkBC_Struct *bc = HmfModelData[model].unkBC;
    HmfModelData_UnkBC_Unk58_Struct *particle = bc->unk58;
    s16 count = hmf->unk1A;
    f32 alpha;
    s16 i;

    for (i = 0; i < count; i++, particle++) {
        if (particle->unk04 < 180.0f) {
            particle->unk0C += particle->unk24 * 3.0f;
            particle->unk10 = particle->unk10 + particle->unk28 * 3.0f - 1.0f;
            particle->unk14 += particle->unk2C * 3.0f;
            alpha = (particle->unk08 - 0.2f > 0.0f) ? particle->unk08 - 0.4f : 0.0f;
            particle->unk08 = alpha;
            if (alpha <= 0.0f) {
                particle->unk08 = 0.0f;
                particle->unk04 = 180.0f;
            }
        }
    }
    bc->unk02++;
}

void espColorSet(u16, s32, s32, s32);

// Set up the title screen: the camera, two background pictures, the logo and PRESS START (with a
// dark blue copy behind it as a shadow). Sprite 3 is created but never shown.
void opTitleSetup(void) {
    u16 id;

    opSystemsInit();
    opCameraInit();
    opContErrorCreate();
    opDemoObjSlotInit();
    {
        Vec pos = { 600.0f, 80.0f, 800.0f };
        Vec target = { 0.0f, 0.0f, -100.0f };

        opCameraStart(&pos, &target);
    }
    opSprBGCreate(0, 0x100000);
    opSprPosSet(0, 160, 120);
    espPriSet(opEspIdGet(0), 9);
    opSprBGDispOn(0);
    opSprBGCreate(1, 0x100001);
    opSprPosSet(1, 160, 120);
    espPriSet(opEspIdGet(1), 11);
    opSprBGDispOn(1);
    opSprBGCreate(2, 0x100002);
    opSprPosSet(2, 160, 71);
    opSprAttrSet(2, 8);
    opSprAlphaSet(2, 255);
    espPriSet(opEspIdGet(2), 8);
    opSprBGCreate(3, 0x100005);
    opSprPosSet(3, 160, 71);
    opSprAttrSet(3, 8);
    opSprAlphaSet(3, 255);
    id = opEspIdGet(3);
    espColorSet(id, 255, 255, 255);
    espPriSet(id, 9);
    opSprBGCreate(4, 0x100003);
    opSprPosSet(4, 158, 197);
    opSprAttrSet(4, 8);
    opSprAlphaSet(4, 255);
    espPriSet(opEspIdGet(4), 8);
    opSprBGCreate(5, 0x100004);
    opSprPosSet(5, 158, 197);
    opSprAttrSet(5, 0x1008);
    opSprAlphaSet(5, 255);
    id = opEspIdGet(5);
    espColorSet(id, 0, 6, 115);
    espPriSet(id, 9);
}

void opContErrorDispOn(void);
void opContErrorDispOff(void);

// Process: fade out the front background picture, bounce the logo in and fade in PRESS START. The
// no-controller picture, if there is one, is shown for 780 frames.
void opTitleSprMain(void) {
    s32 i;
    f32 alpha;
    f32 fade;
    f32 pos;
    f32 vel;
    f32 scale;

    opSprBGDispOff(2);
    opSprBGDispOff(3);
    opSprBGDispOff(4);
    opSprBGDispOff(5);
    HuAudFXPlay(0x240);
    HuPrcSleep(16);
    for (i = 0; i < 40; i++) {
        HuPrcVSleep();
        alpha = 1.0f - (i * (1.0f / 60.0f));
        alpha = (alpha < 0.0f) ? 0.0f : alpha;
        opSprAlphaSet(0, (u8)(alpha * 255.0f));
    }
    opSprBGDispOn(2);
    opSprScaleSet(2, 0.0f, 0.0f);
    opSprScaleSet(3, 0.0f, 0.0f);
    pos = -2.0f;
    vel = 0.0f;
    HuAudSeqPlay(2);
    for (i = 40; i < 61; i++) {
        HuPrcVSleep();
        alpha = 1.0f - (i * (1.0f / 60.0f));
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
        opSprAlphaSet(0, (u8)(alpha * 255.0f));
        fade = 1.0f - ((i - 40) * 0.05f);
        if (fade < 0.0f) {
            fade = 0.0f;
        }
        vel += pos * -0.8f;
        pos += vel;
        pos *= 0.7f;
        scale = fade;
        scale = pos * scale + 1.0f;
        if (scale < 0.0f) {
            scale = 0.0f;
        }
        opSprScaleSet(2, scale, scale);
        opSprScaleSet(3, scale, scale);
    }
    HuPrcVSleep();
    opSprScaleSet(2, 1.0f, 1.0f);
    opSprScaleSet(3, 1.0f, 1.0f);
    opSprAlphaSet(0, 0);
    opSprBGDispOn(4);
    opSprBGDispOn(5);
    opEspBankSet(4, 0, 0);
    opEspBankSet(5, 0, 0);
    opSprAlphaSet(4, 0);
    opSprAlphaSet(5, 0);
    espAnimTypeSet(opEspSlot[4].espId, 0);
    espAnimTypeSet(opEspSlot[5].espId, 0);
    for (i = 0; i < 9; i++) {
        HuPrcVSleep();
        opSprAlphaSet(4, i * 32);
        opSprAlphaSet(5, i * 32);
    }
    opSprAlphaSet(4, 0x100);
    opSprAlphaSet(5, 0x100);
    espAnimTypeSet(opEspSlot[4].espId, 1);
    espAnimTypeSet(opEspSlot[5].espId, 1);
    opContErrorDispOn();
    HuPrcSleep(780);
    opContErrorDispOff();
    omDelPrcObj(0);
    while (1) {
        HuPrcVSleep();
    }
}

// Free the title screen's sprites.
void opTitleKill(void) {
    opSprKill(5);
    opSprKill(4);
    opSprKill(3);
    opSprKill(2);
    opSprKill(1);
    opSprKill(0);
    opContErrorKill();
    opDemoObjKillAll();
    opDemoModelKill();
    opDemoSprKill();
}

// Clear the table of demo effect objects.
void opDemoObjSlotInit(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        opDemoObj[i].obj = NULL;
    }
}

// Delete every demo effect object.
void opDemoObjKillAll(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        opDemoObjKill(i);
    }
}

// Delete one demo effect object.
void opDemoObjKill(s32 index) {
    if (opDemoObj[index].obj != NULL) {
        omDelObj(opDemoObj[index].obj);
    }
    opDemoObj[index].obj = NULL;
}

// Create a demo effect object that runs a function each frame.
void opDemoObjCreate(s32 index, void (*func)(omObjData *)) {
    omObjData *obj;

    opDemoObjKill(index);
    obj = omAddObj(6, 0, 0, -1, func);
    opDemoObj[index].obj = obj;
    obj->work[0] = index;
}

// Effect: loop one motion on a model, and every maxTime frames play another one once.
void opDemoMotionCycleMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.mot.model;

    if (opDemoObj[index].time < 0) {
        if (opMotionEndCheck(model)) {
            opMotionShiftSet(model, opDemoObj[index].u.mot.loopMotion, 4, 4, 2);
            opDemoObj[index].time = 0;
        }
    } else if (opDemoObj[index].time >= opDemoObj[index].maxTime) {
        opMotionShiftSet(model, opDemoObj[index].u.mot.onceMotion, 4, 4, 0);
        opDemoObj[index].time = -1;
    } else {
        opDemoObj[index].time++;
    }
}

// Start that effect. A time of 0 or more starts in the one-time motion at that frame; a negative
// time starts in the looping one.
void opDemoMotionCycleCreate(s32 index, s32 model, s32 onceMotion, s32 loopMotion, s32 time, s32 maxTime) {
    opDemoObjCreate(index, opDemoMotionCycleMain);
    opDemoObj[index].u.mot.model = model;
    opDemoObj[index].u.mot.onceMotion = onceMotion;
    opDemoObj[index].u.mot.loopMotion = loopMotion;
    opDemoObj[index].maxTime = maxTime;
    opDemoObj[index].time = time;
    if (time >= 0) {
        opMotionSet(model, onceMotion, 0);
        opMotionTimeSet(model, time);
    } else {
        opMotionSet(model, loopMotion, 2);
        opMotionTimeSet(model, 0);
    }
}

// Restart a model's motion every so many frames.
void opDemoMotionReplayMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.model;

    if (opDemoObj[index].time >= opDemoObj[index].maxTime) {
        opMotionTimeSet(model, 0);
        opDemoObj[index].time = 0;
    } else {
        opDemoObj[index].time++;
    }
}

// Start replaying a model's motion.
void opDemoMotionReplayCreate(s32 index, s32 model, s32 time, s32 maxTime) {
    opDemoObjCreate(index, opDemoMotionReplayMain);
    opDemoObj[index].u.model = model;
    opDemoObj[index].time = time;
    opDemoObj[index].maxTime = maxTime;
    opMotionFlagReset(model, 3);
    if (time > 0) {
        opMotionTimeSet(model, time);
    } else {
        opMotionTimeSet(model, 0);
    }
}

// Effect: a character (and its shadow, 0x20 slots higher) shrinks away among sparkles.
void opDemoOutEffMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.model;
    s32 shadow = model + 0x20;
    u16 fxModel = opDemoObj[index].u.eff.fxModel;
    f32 scale = opDemoObj[index].u.eff.scale;
    Vec pos;

    HuVecCopy3F(&pos, &opDemoObj[index].u.eff.pos);
    if (opDemoObj[index].time >= 40) {
        Hu3DModelKill(fxModel);
        opDemoObj[index].time = 0;
        opDemoObjKill(index);
    } else if (opDemoObj[index].time >= 20) {
        opModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        opModelScaleSet(shadow, 3.0f, 1.0f, 3.0f);
        opModelDispOff(model);
        opModelDispOff(shadow);
        opDemoObj[index].time++;
    } else {
        scale -= 0.14285715f;
        if (scale <= 0.0f) {
            scale = 0.0f;
        }
        opSwirlSpawn(fxModel, pos.x, pos.y, pos.z);
        opModelScaleSet(model, scale, 1.0f, scale);
        opModelScaleSet(shadow, scale, 1.0f, scale);
        opDemoObj[index].u.eff.scale = scale;
        opDemoObj[index].time++;
    }
}

void opDemoOutEffMain(omObjData *obj);
s16 opSwirlCreate(s32 dataNum, s32 attr);

// Start the disappearing effect on a model.
void opDemoOutEffCreate(s32 index, s32 model) {
    Vec pos;
    s16 fxModel;

    opDemoObjCreate(index, opDemoOutEffMain);
    fxModel = opSwirlCreate(0x110012, 0x689);
    opDemoObj[index].u.model = model;
    opDemoObj[index].u.eff.fxModel = fxModel;
    opModelPosGet(model, &pos.x, &pos.y, &pos.z);
    pos.y += 60.0f;
    HuVecCopy3F(&opDemoObj[index].u.eff.pos, &pos);
    opDemoObj[index].u.eff.scale = 1.0f;
    opDemoObj[index].time = 0;
}

// Effect: sparkles around the guide as it appears.
void opDemoGuideInEffMain(omObjData *obj) {
    s8 index = obj->work[0];
    u16 fxModel = opDemoObj[index].u.eff.fxModel;
    f32 scale = opDemoObj[index].u.eff.scale;
    Vec pos;

    HuVecCopy3F(&pos, &opDemoObj[index].u.eff.pos);
    if (opDemoObj[index].time >= 80) {
        Hu3DModelKill(fxModel);
        opDemoObj[index].time = 0;
        opDemoObjKill(index);
    } else if (opDemoObj[index].time >= 50) {
        opDemoObj[index].time++;
    } else {
        scale -= 0.14285715f;
        if (scale <= 0.0f) {
            scale = 0.0f;
        }
        opSwirlSpawn(fxModel, pos.x, pos.y + 25.0f, pos.z);
        opDemoObj[index].u.eff.scale = scale;
        opDemoObj[index].time++;
    }
}

void opDemoGuideInEffMain(omObjData *obj);

// Start the guide's appearing effect.
void opDemoGuideInEffCreate(s32 index, s32 model) {
    Vec pos;
    s16 fxModel;

    opDemoObjCreate(index, opDemoGuideInEffMain);
    fxModel = opSwirlCreate(0x110012, 0x689);
    opDemoObj[index].u.model = model;
    opDemoObj[index].u.eff.fxModel = fxModel;
    opModelPosGet(model, &pos.x, &pos.y, &pos.z);
    pos.y += 60.0f;
    HuVecCopy3F(&opDemoObj[index].u.eff.pos, &pos);
    opDemoObj[index].u.eff.scale = 1.0f;
    opDemoObj[index].time = 0;
}

// Effect: a model bobs up and down around a point.
void opDemoStarWaitMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.model;
    f32 step;
    f32 angle;
    f32 offset;
    Vec pos;

    step = 1.0f / opDemoObj[index].maxTime;
    angle = step * 360.0f + opDemoObj[index].u.star.angle;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    opDemoObj[index].u.star.angle = angle;
    offset = sindf(angle) * opDemoObj[index].u.star.amplitude;
    HuVecCopy3F(&pos, &opDemoObj[index].u.star.pos);
    opModelPosSet(model, pos.x, offset + pos.y, pos.z);
}

// Start bobbing a model around (x, y, z): amplitude is the height and maxTime the frames of one
// cycle.
void opDemoStarWaitCreate(s32 index, s32 model, f32 x, f32 y, f32 z, f32 amplitude, s32 maxTime) {
    opDemoObjCreate(index, opDemoStarWaitMain);
    opDemoObj[index].u.model = model;
    HuVecCopyXYZ(&opDemoObj[index].u.star.pos, x, y, z);
    opDemoObj[index].u.star.amplitude = amplitude;
    opDemoObj[index].u.star.angle = 0;
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = maxTime;
}

void HuMtxTransF(Mtx *mtx, f32 x, f32 y, f32 z);
void Hu3DMtxScaleApply(Mtx *mtx, f32 x, f32 y, f32 z);

// Place, scale and turn the star and shadow parts of a model; the shadow is raised 4 units.
void opDemoStarNodeSet(s32 index, Vec *starPos, Vec *shadowPos, f32 scale, f32 angle) {
    HuMtxTransF(&opDemoObj[index].u.pair.starNode->mtx, starPos->x, starPos->y, starPos->z);
    Hu3DMtxScaleApply(&opDemoObj[index].u.pair.starNode->mtx, scale, 1.0f, scale);
    Hu3DMtxRotYApply(&opDemoObj[index].u.pair.starNode->mtx, angle);
    HuMtxTransF(&opDemoObj[index].u.pair.shadowNode->mtx, shadowPos->x, shadowPos->y + 4.0f, shadowPos->z);
    Hu3DMtxScaleApply(&opDemoObj[index].u.pair.shadowNode->mtx, scale, 1.0f, scale);
    Hu3DMtxRotYApply(&opDemoObj[index].u.pair.shadowNode->mtx, angle);
}

// Effect: a star floats up and down above its shadow.
void opDemoHoverMain(omObjData *obj) {
    s8 index = obj->work[0];
    f32 step;
    f32 angle;
    f32 offset;
    Vec starPos;
    Vec shadowPos;

    step = 1.0f / opDemoObj[index].maxTime;
    angle = step * 360.0f + opDemoObj[index].u.pair.angle;
    if (angle > 360.0f) {
        angle -= 360.0f;
    }
    opDemoObj[index].u.pair.angle = angle;
    offset = sindf(angle) * opDemoObj[index].u.pair.amplitude;
    HuVecCopy3F(&starPos, &opDemoObj[index].u.pair.pos);
    starPos.y += offset;
    HuVecCopy3F(&shadowPos, &opDemoObj[index].u.pair.pos);
    shadowPos.y = 0;
    opDemoStarNodeSet(index, &starPos, &shadowPos, 1.0f, 0);
}

// Effect: move a star along an arc to its place while it grows, then switch to floating.
void opDemoFlyInMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.pair.model;
    Vec start;
    Vec end;
    Vec pos;
    Vec starPos;
    Vec shadowPos;
    f32 t;

    HuVecCopy3F(&start, &opDemoObj[index].u.pair.from);
    HuVecCopy3F(&end, &opDemoObj[index].u.pair.pos);
    t = 1.0f / opDemoObj[index].maxTime * opDemoObj[index].time;
    HuVecCopyXYZ(&pos, t * (end.x - start.x) + start.x,
                 t * (end.y - start.y) + start.y + (0.25 - (t - 0.5f) * (t - 0.5f)) * 4.0 * 5.0 * 20.0,
                 t * (end.z - start.z) + start.z);
    HuVecCopy3F(&start, &opDemoObj[index].u.pair.from);
    opModelPosSet(model, 0.0f, 0.0f, 0.0f);
    HuVecCopyXYZ(&starPos, pos.x, pos.y, pos.z);
    HuVecCopyXYZ(&shadowPos, pos.x, 0.0f, pos.z);
    opDemoStarNodeSet(index, &starPos, &shadowPos, t * 0.8 + 0.2f, 0.0f);
    if (opDemoObj[index].time >= opDemoObj[index].maxTime) {
        opDemoObj[index].time = 0;
        obj->func = opDemoHoverMain;
    } else {
        opDemoObj[index].time++;
    }
}

void opDemoFlyInMain(omObjData *obj);
OpMtxObj *Hu3DModelObjGroupGet(s16 model, s32 arg1);

// Start a star flying from one point to another; starName and shadowName are the parts of the
// model to move.
void opDemoFlyInCreate(s32 index, s32 model, Vec *from, Vec *pos, s32 starName, s32 shadowName) {
    s16 modelId;

    opDemoObjCreate(index, opDemoFlyInMain);
    opDemoObj[index].u.pair.model = model;
    HuVecCopy3F(&opDemoObj[index].u.pair.from, from);
    HuVecCopy3F(&opDemoObj[index].u.pair.pos, pos);
    opDemoObj[index].u.pair.amplitude = 12.0f;
    opDemoObj[index].u.pair.angle = 0;
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = 20;
    modelId = opModelIdGet(model);
    opDemoObj[index].u.pair.starNode = Hu3DModelObjGroupGet(modelId, starName);
    opDemoObj[index].u.pair.shadowNode = Hu3DModelObjGroupGet(modelId, shadowName);
    opDemoFlyInMain(opDemoObj[index].obj);
}

// Let a model drift around its start point.
void opDemoWanderMain(omObjData *obj) {
    Vec cur;
    Vec next;
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.move.model;
    s32 time = opDemoObj[index].time;
    f32 angleX = opDemoObj[index].u.move.waveAngle.x;
    f32 angleY = opDemoObj[index].u.move.waveAngle.y;
    f32 angleZ = opDemoObj[index].u.move.waveAngle.z;

    cur.x = sindf(angleX) * 65.0f + opDemoObj[index].u.move.start.x;
    cur.y = (sindf(angleY) + 1.0f) * 20.0f + opDemoObj[index].u.move.start.y;
    cur.z = cosdf(angleZ) * 11.0f + opDemoObj[index].u.move.start.z;
    angleX = (angleX + 1.45f < 360.0f) ? angleX + 1.45f : angleX - 360.0f + 1.45f;
    angleY = (angleY + 13.99f < 360.0f) ? angleY + 13.99f : angleY - 360.0f + 13.99f;
    angleZ = (angleZ + 0.8f < 360.0f) ? angleZ + 0.8f : angleZ - 360.0f + 0.8f;
    next.x = opDemoObj[index].u.move.start.x + sindf(angleX) * 65.0f;
    next.y = (sindf(angleY) + 1.0f) * 20.0f + opDemoObj[index].u.move.start.y;
    next.z = cosdf(angleZ) * 11.0f + opDemoObj[index].u.move.start.z;
    opModelPosSet(model, next.x, next.y, next.z);
    opModelRotSet(model, 0.0f, opAngleGet(cur.x, cur.z, next.x, next.z), 0.0f);
    time++;
    if (time > 256) {
        time = 0;
    }
    opDemoObj[index].time = time;
    opDemoObj[index].u.move.waveAngle.x = angleX + (rand8() & 7) * 0.3f;
    opDemoObj[index].u.move.waveAngle.y = angleY + (rand8() & 3) * 0.3f;
    opDemoObj[index].u.move.waveAngle.z = angleZ;
}

// Move a drifting model to its end point.
void opDemoFlyOutMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 model = opDemoObj[index].u.move.model;
    s32 time = opDemoObj[index].time;
    f32 t = 1.0f / opDemoObj[index].maxTime * opDemoObj[index].time;
    Vec start;
    Vec end;
    Vec pos;
    f32 waveX;
    f32 waveY;
    f32 waveZ;

    time++;
    if (t < 1.0f) {
        HuVecCopyXYZ(&start, opDemoObj[index].u.move.start.x, opDemoObj[index].u.move.start.y, opDemoObj[index].u.move.start.z);
        HuVecCopyXYZ(&end, opDemoObj[index].u.move.end.x, opDemoObj[index].u.move.end.y, opDemoObj[index].u.move.end.z);
        waveX = opDemoObj[index].u.move.waveAngle.x;
        waveY = opDemoObj[index].u.move.waveAngle.y;
        waveZ = opDemoObj[index].u.move.waveAngle.z;
        pos.x = (end.x - start.x) * t + start.x;
        pos.y = (end.y - start.y) * t + start.y;
        pos.z = (end.z - start.z) * t + start.z;
        waveY = (waveY + 13.99f < 360.0f) ? waveY + 13.99f : waveY - 360.0f + 13.99f;
        pos.y += (sindf(waveY) + 1.0f) * 20.0f;
        opModelPosSet(model, pos.x, pos.y, pos.z);
        opModelRotSet(model, 0.0f, opAngleGet(pos.x, pos.z, end.x, end.z), 0.0f);
        opDemoObj[index].time = time;
        opDemoObj[index].u.move.waveAngle.x = waveX;
        opDemoObj[index].u.move.waveAngle.y = waveY;
        opDemoObj[index].u.move.waveAngle.z = waveZ;
    } else {
        opDemoObjKill(index);
    }
    opDemoObj[index].time = time;
}

void opDemoFlyOutMain(omObjData *obj);

// Send a drifting model toward a new point.
void opDemoFlyOutStart(s32 index, f32 x, f32 y, f32 z, s32 maxTime) {
    Vec pos;

    opModelPosGet(opDemoObj[index].u.model, &pos.x, &pos.y, &pos.z);
    HuVecCopy3F(&opDemoObj[index].u.move.start, &pos);
    HuVecCopyXYZ(&opDemoObj[index].u.move.end, x, y, z);
    opDemoObj[index].u.move.waveAngle.x = 0;
    opDemoObj[index].u.move.waveAngle.y = 0;
    opDemoObj[index].u.move.waveAngle.z = 0;
    opDemoObj[index].obj->func = opDemoFlyOutMain;
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = maxTime;
}

void opDemoWanderMain(omObjData *obj);

// Start a model drifting.
void opDemoWanderCreate(s32 index, s32 model, f32 x, f32 y, f32 z) {
    opDemoObjCreate(index, opDemoWanderMain);
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = 20;
    opDemoObj[index].u.move.model = model;
    opDemoObj[index].u.move.waveAngle.x = opDemoObj[index].u.move.waveAngle.y =
        opDemoObj[index].u.move.waveAngle.z = 0.0f;
    opDemoObj[index].u.move.waveAngle.x = rand8();
    opDemoObj[index].u.move.waveAngle.y = rand8();
    opDemoObj[index].u.move.start.x = x;
    opDemoObj[index].u.move.start.y = y;
    opDemoObj[index].u.move.start.z = z;
    opDemoWanderMain(opDemoObj[index].obj);
}

extern Gfx opWipeDL[];

// Draw the full screen fade rectangle (effect slot 15).
void opWipeDraw(Gfx **gfx, s32 arg1, s32 arg2) {
    if (opDemoObj[15].u.color[3] != 0) {
        gSPDisplayList((*gfx)++, opWipeDL);
        gDPSetRenderMode((*gfx)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode((*gfx)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor((*gfx)++, 0, 0, opDemoObj[15].u.color[0], opDemoObj[15].u.color[1],
                        opDemoObj[15].u.color[2], opDemoObj[15].u.color[3]);
        gDPFillRectangle((*gfx)++, 0, 0, 320, 240);
    }
}

// Set the color of the fade.
void opWipeColorSet(s32 index, u8 r, u8 g, u8 b, u8 a) {
    opDemoObj[index].u.color[0] = r;
    opDemoObj[index].u.color[2] = b;
    opDemoObj[index].u.color[1] = g;
    opDemoObj[index].u.color[3] = a;
}

void opWipeKill(s32 index);
// Effect: fade in from the set color, then remove the fade. Green and blue are passed back swapped,
// which makes no difference for the black and white used here.
void opWipeInMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 time = opDemoObj[index].time;
    s32 maxTime = opDemoObj[index].maxTime;
    u8 red = opDemoObj[index].u.color[0];
    u8 blue = opDemoObj[index].u.color[2];
    u8 green = opDemoObj[index].u.color[1];
    f32 t;

    if (time >= maxTime) {
        t = 0.0f;
        opWipeKill(index);
    } else {
        t = 1.0f / maxTime * (maxTime - time);
        opDemoObj[index].time++;
    }
    opWipeColorSet(index, red, blue, green, t * 255.0f);
}

// Effect: fade out to the set color and stay there.
void opWipeOutMain(omObjData *obj) {
    s8 index = obj->work[0];
    s32 time = opDemoObj[index].time;
    s32 maxTime = opDemoObj[index].maxTime;
    u8 red = opDemoObj[index].u.color[0];
    u8 blue = opDemoObj[index].u.color[2];
    u8 green = opDemoObj[index].u.color[1];
    f32 t;

    if (time >= maxTime) {
        t = 1.0f;
    } else {
        t = 1.0f / maxTime * time;
        opDemoObj[index].time++;
    }
    opWipeColorSet(index, red, blue, green, t * 255.0f);
}

// Remove the fade.
void opWipeKill(s32 index) {
    if (opDemoObj[index].obj != NULL) {
        Hu3DModelKill(opDemoObj[index].u.eff.fxModel);
        opDemoObjKill(index);
    }
}

void opWipeInMain(omObjData *obj);
void opDemoObjCreate(s32 index, void (*func)(omObjData *));
void opWipeDraw(Gfx **gfx, s32 arg1, s32 arg2);

// Start a fade in.
void opWipeInCreate(s32 index, s32 maxTime) {
    opWipeKill(index);
    opDemoObjCreate(index, opWipeInMain);
    opDemoObj[index].u.eff.fxModel = Hu3DHookFuncCreate(0, opWipeDraw, 6);
    opWipeColorSet(index, 0, 0, 0, 255);
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = maxTime;
}

void opWipeOutMain(omObjData *obj);
void opDemoObjCreate(s32 index, void (*func)(omObjData *));
void opWipeDraw(Gfx **gfx, s32 arg1, s32 arg2);

// Start a fade out.
void opWipeOutCreate(s32 index, s32 maxTime) {
    opWipeKill(index);
    opDemoObjCreate(index, opWipeOutMain);
    opDemoObj[index].u.eff.fxModel = Hu3DHookFuncCreate(0, opWipeDraw, 6);
    opWipeColorSet(index, 0, 0, 0, 255);
    opDemoObj[index].time = 0;
    opDemoObj[index].maxTime = maxTime;
}

// Start a fade in from white.
void opWipeWhiteInCreate(s32 slot, s32 maxTime) {
    opWipeInCreate(slot, maxTime);
    opWipeColorSet(slot, 255, 255, 255, 255);
}

// Start a fade out to white.
void opWipeWhiteOutCreate(s32 slot, s32 maxTime) {
    opWipeOutCreate(slot, maxTime);
    opWipeColorSet(slot, 255, 255, 255, 255);
}

// Free the two animations loaded in a slot.
void opAnimSlotKill(s32 index) {
    if (HuTexAnimCharSlot[index].id != 0xFF) {
        HmfAnimKill(HuTexAnimCharSlot[index].id);
        HmfAnimKill(HuCharTexAnimTbl[index].id);
        HuTexAnimCharSlot[index].id = 0xFF;
    }
}

// Wait a number of frames.
void opSleep(s32 frames) {
    HuPrcSleep(frames);
}

// Create the "No Controller" picture if there is no controller in port 1.
void opContErrorCreate(void) {
    if (GWContErrorGet() == 0) {
        opContErrorEsp.anim = espFileLoad(0x100005);
        opContErrorEsp.esprite = InitEspriteSlot(opContErrorEsp.anim, 0, 1);
        espPosSet(opContErrorEsp.esprite, 160, 168);
        espPriSet(opContErrorEsp.esprite, 0);
        espDispOff(opContErrorEsp.esprite);
    }
}

// Show the controller error picture.
void opContErrorDispOn(void) {
    if (GWContErrorGet() == 0) {
        espDispOn(opContErrorEsp.esprite);
    }
}

// Hide the controller error picture.
void opContErrorDispOff(void) {
    if (GWContErrorGet() == 0) {
        espDispOff(opContErrorEsp.esprite);
    }
}

extern u16 opContErrorEspId;

// Free the controller error picture.
void opContErrorKill(void) {
    u16 *id;
    s16 *spr;

    if (GWContErrorGet() == 0) {
        id = &opContErrorEspId;
        spr = (s16 *)id - 1;
        espKill(*id);
        HuSprKill(*spr);
    }
}
