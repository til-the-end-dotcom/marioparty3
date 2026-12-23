#include "overlays/minigame.h"
#include "gcc/memory.h"
#include "game/gamework_data.h"
#include "game/util.h"
#include "game/hmfman.h"
#include "mallocblock.h"
#include "include_asm.h"
#include "macros.h"

// Shared minigame code: player object setup, small setters, areas, holding and facing helpers.

// EXTERN

s16 ModelRead2(s32, s32);
void MgPlayerMain(omObjData *);

// LOCAL

void MgModelVtxBufCopy(s16);

extern s8 D_800EB735_minigame;
extern u8 D_800EB739_minigame;
extern u8 D_800EB73A_minigame;
extern f32 D_800EB73C_minigame;
extern f32 D_800EB740_minigame;
extern f32 D_800EB744_minigame;
extern f32 D_800EB748_minigame;
extern f32 D_800EB74C_minigame;
extern f32 D_800EB750_minigame;
extern f32 D_800EB75C_minigame;
extern f32 D_800EB760_minigame;
extern f32 D_800EB764_minigame;
extern f32 D_800EB768_minigame;
extern f32 D_800EB76C_minigame;
extern s32 D_800EB770_minigame;
extern f32 D_800EB774_minigame;
extern f32 D_800EB778_minigame;
extern f32 D_800EB77C_minigame;
extern s16 D_800EB784_minigame[][14];
extern u8 D_800EB734_minigame;
extern s32 D_800EB730_minigame;
extern s32 D_800EBE24_minigame;

void MgPlayerModelCreate(omObjData *, u16, u16, s32, s32, f32);
typedef struct MinigameE1370Work {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ f32 floorY;
} MinigameE1370Work;

typedef struct MinigameE12B0Work {
    /* 0x00 */ char unk00[0x3C];
    /* 0x3C */ f32 angle;
} MinigameE12B0Work;
f32 HuAngleWrap(f32);

typedef struct MinigameE13CCWork {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ s32 top;
    /* 0x18 */ char unk18[0x80];
    /* 0x98 */ s32 height;
    /* 0x9C */ char unk9C[4];
    /* 0xA0 */ s32 x0;
    /* 0xA4 */ Vec rest;
} MinigameE13CCWork;

typedef struct MinigameE2E98Work {
    /* 0x000 */ char unk00[0x50];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk52[0x22];
    /* 0x074 */ f32 carrySpeedScale;
    /* 0x078 */ char unk78[8];
    /* 0x080 */ omObjData *holder;
    /* 0x084 */ char unk84[0x30];
    /* 0x0B4 */ f32 speedScale;
    /* 0x0B8 */ char unkB8[0x10];
    /* 0x0C8 */ omObjData *held;
    /* 0x0CC */ char unkCC[0x84];
    /* 0x150 */ s32 (*releaseFunc)(omObjData *, omObjData *);
} MinigameE2E98Work;

typedef struct MinigameE1B3CWork {
    /* 0x00 */ char unk00[0xC5];
    /* 0xC5 */ s8 seNo;
} MinigameE1B3CWork;
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];

void HuVecNormalizeCheck(Vec *);
f32 HuVecDot3F(Vec *, Vec *);

typedef struct MinigameE23E0Work {
    /* 0x00 */ char unk00[0x58];
    /* 0x58 */ u8 historyNo;
    /* 0x59 */ char unk59[0x1B];
    /* 0x74 */ s32 history[6];
} MinigameE23E0Work;

void Hu3DModelLodSet(s16, s16, f32);

typedef struct MinigameArea {
    /* 0x00 */ char unk00[0x42];
    /* 0x42 */ s16 minX;
    /* 0x44 */ char unk44[2];
    /* 0x46 */ s16 minZ;
    /* 0x48 */ s16 maxX;
    /* 0x4A */ char unk4A[2];
    /* 0x4C */ s16 maxZ;
} MinigameArea;

typedef struct MinigameSeWork {
    /* 0x00 */ char unk00[0x38];
    /* 0x38 */ f32 velY;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 speed;
    /* 0x44 */ char unk44[8];
    /* 0x4C */ f32 airSpeedScale;
    /* 0x50 */ u16 flags;
    /* 0x52 */ char unk52[5];
    /* 0x57 */ s8 padNo;
    /* 0x58 */ char unk58;
    /* 0x59 */ s8 playerNo;
    /* 0x5A */ char unk5A[2];
    /* 0x5C */ s32 stateBits;
    /* 0x60 */ f32 cameraYaw;
    /* 0x64 */ char unk64[0x60];
    /* 0xC4 */ s8 soundState;
    /* 0xC5 */ s8 soundNo;
} MinigameSeWork;
extern s16 D_800EBE10_minigame[];
void MgPlayerKnockback(MinigameSeWork *, f32, f32);

typedef struct MinigameMtxWork {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0x10];
    /* 0x18 */ f32 mtx[4][4];
    /* 0x58 */ f32 invMtx[4][4];
} MinigameMtxWork;
extern u8 D_800D2008_main;
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
void Hu3DMtxCopy(f32 (*)[4], f32 (*)[4]);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void HuMtxIdentF(f32 (*)[4]);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void func_8007DE20_main(void *, f32 (*)[4], f32 (*)[4]);
void Hu3DMtxInverse(f32 (*)[4], f32 (*)[4]);
s32 MgStickSmooth(omObjData *, s16, s16);
void MgStickClamp(s16 *, s16 *);
f32 MgDirDot(f32, f32, f32, f32);

extern s32 D_800EB800_minigame[];
s16 HuCharTexAnimLoad(s16 model, s16 arg1, s16 arg2, s32 arg3);
void HuCharTexAnimStart(s16, s16, s16, s16);

typedef struct MinigameE1510Work {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ u8 attr;
    /* 0x05 */ char unk05[1];
    /* 0x06 */ u16 flags;
} MinigameE1510Work;

// Loads a character model with its first motion.
void MgPlayerModelCreate(omObjData *obj, u16 index, u16 playerNo, s32 dataNum, s32 attr, f32 speed) {
    s32 base = D_800EB800_minigame[GwPlayer[playerNo].chr];
    s16 motion;

    obj->model[index] = ModelRead3(dataNum, attr & ~0x11);
    motion = HuCharTexAnimLoad(obj->model[index], 0, GwPlayer[playerNo].chr, base);
    HuCharTexAnimStart(obj->model[index], 0, GwPlayer[playerNo].chr, motion);
}

// Loads an extra model and attaches it to the first one.
void MgPlayerSubModelCreate(omObjData *obj, u16 index, s32 dataNum, s32 attr, f32 speed) {
    s16 model = ModelRead3(dataNum, attr);

    obj->model[index] = model;
    Hu3DModelLodSet(obj->model[0], model, speed);
}

// Sets the direction the player faces.
void MgPlayerAngleSet(omObjData *obj, f32 angle) {
    MinigameE12B0Work *work = obj->data;

    work->angle = HuAngleWrap(angle);
}

// Sets the player's speed.
void MgPlayerSpeedSet(omObjData *obj, s32 speed) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk40 = speed;
}

// Setter for the vertical speed.
void MgPlayerFallSpeedSet(omObjData *obj, f32 velY) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk38 = velY;
}

// Sets work offset 0x44. Its use is unknown.
void func_800E12F8_minigame(omObjData *obj, f32 value) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk44 = value;
}

// Sets how much this floor slows a player down.
void MgFloorSlowdownSet(omObjData *obj, s32 slowdown) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk08 = slowdown;
}

// Sets this floor's grip.
void MgFloorGripSet(omObjData *obj, s32 grip) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk0C = grip;
}

// Sets how strongly this object tilts what stands on it.
void MgFloorTiltScaleSet(omObjData *obj, s32 tiltScale) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk10 = tiltScale;
}

// Sets the player's collision radius.
void MgPlayerRadiusSet(omObjData *obj, f32 radius) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk48 = radius;
}

// Sets the player's collision height.
void MgPlayerHeightSet(omObjData *obj, f32 height) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk34 = height;
}

// Sets how far in front of the player a punch reaches.
void MgPlayerPunchReachSet(omObjData *obj, f32 reach) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk64 = reach;
}

// Sets work offset 0x68. Its use is unknown.
void func_800E134C_minigame(omObjData *obj, f32 value) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk68 = value;
}

// Sets how far the other attack reaches (probably the attack in the air).
void MgPlayerHitReachSet(omObjData *obj, f32 reach) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk6C = reach;
}

// Sets the radius of that attack.
void MgPlayerHitRadiusSet(omObjData *obj, f32 radius) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk70 = radius;
}

// Sets collision flags on a floor or wall object. With flag 2 the object is a flat floor at the
// height floorY.
void MgObjFlagSet(omObjData *obj, u8 flags, f32 floorY) {
    MinigameE1370Work *work = obj->data;

    work->flags |= flags;
    if (flags & 2) {
        work->floorY = floorY;
    }
}

// Gives an object a box shape for collision (MgBoxCollide).
void MgObjBoxSet(omObjData *obj, s32 top, s32 x0, f32 z0, f32 x1, f32 z1) {
    MinigameE13CCWork *work = obj->data;

    work->flags |= 8;
    work->top = top;
    work->x0 = x0;
    work->rest.x = z0;
    work->rest.y = x1;
    work->rest.z = z1;
}

// Gives an object box walls for collision (MgBoxWallCollide).
void MgObjBoxWallSet(omObjData *obj, s32 top, s32 height, s32 x0, f32 z0, f32 x1, f32 z1) {
    MinigameE13CCWork *work = obj->data;

    work->flags |= 0x10;
    work->top = top;
    work->height = height;
    work->x0 = x0;
    work->rest.x = z0;
    work->rest.y = x1;
    work->rest.z = z1;
}

// Makes an object a round area that players stay inside (MgCircleInCollide).
void MgObjCircleInSet(omObjData *obj, s32 top, f32 radius) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x20;
    work->unk14 = top;
    work->unk9C = radius;
}

// Gives an object a cylinder shape for collision (MgCylinderCollide).
void MgObjCylinderSet(omObjData *obj, s32 top, f32 height, f32 radius) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x40;
    work->unk14 = top;
    work->unk98 = height;
    work->unk9C = radius;
}

// The object's matrices are built once by MgObjMtxUpdate and reused (flag 0x80).
void func_800E1440_minigame(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x80;
}

// Also applies the model's own matrix to the object's collision (flag 0x100).
void func_800E1454_minigame(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x100;
}

// Players hitting this object are not bounced back (flag 0x200).
void func_800E1468_minigame(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x200;
}

// Players and items on this object tilt to match its slope (flag 0x400).
void func_800E147C_minigame(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk06 |= 0x400;
}

// Sets which object is the stage. It is tested first for floors and walls.
void MgStageObjSet(u8 objNo) {
    D_800EB734_minigame = objNo;
}

// Sets the player's collision flags for one object. Bit 0 turns collision off.
void MgPlayerHitFlagSet(omObjData *obj, u8 objNo, s8 flags) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk00[objNo] = flags;
}

// Restarts a model's motion, once or looping.
void MgPlayerMotionLoopSet(omObjData *obj, u8 index, u8 loop) {
    if (loop == 0) {
        Hu3DModelAttrChange(obj->model[index], 4, 4);
    } else {
        Hu3DModelAttrChange(obj->model[index], 4, 0);
    }
}

// False if the object with this attribute has flag 0x200, so hitting it does not bounce a player.
s32 MgWallBumpCheck(s8 attr) {
    MinigameE1510Work *work;
    s32 i;

    if (attr < 0) {
        return FALSE;
    }
    for (i = 0; i < (u16)D_800EBE28_minigame; i++) {
        work = D_800EC1C0_minigame[i]->data;
        if (work->attr == attr) {
            if (work->flags & 0x200) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}

typedef struct MinigameSprModel {
    /* 0x00 */ u16 model;
    /* 0x02 */ u8 pad[0x22];
} MinigameSprModel;
extern MinigameSprModel *D_800CBB60_main;
s16 SprModelRead(s32, s32, s32);

// Makes the object's model from a sprite file.
void MgObjSpriteModelSet(omObjData *obj, s32 dataNum, s32 sprArg, s32 sprAttr) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unk55 = SprModelRead(dataNum, sprArg, sprAttr);
    obj->model[0] = D_800CBB60_main[work->unk55].model;
    Hu3DModelObjAllAttrChange(obj->model[0], 0x70000000, 0x70000000);
}

s16 HmfAnimRead(HmfData *, s32, char *);
void HmfAnimFlagSet(s16, s32, s32);

// Loads a model and replaces one of its textures with an animation.
void MgObjAnimModelSet(omObjData *obj, u8 index, s32 dataNum, s32 animFile, char *animName, s32 attr) {
    func_800E1BA8_minigame_ObjData *work = obj->data;
    HmfModel *model;
    u8 anim;

    obj->model[index] = ModelRead2(dataNum, attr);
    model = &HmfModelData[obj->model[index]];
    anim = HmfAnimRead(model->hmf, animFile, animName);
    work->unk21[index] = anim;
    Hu3DModelRemakeStatic(obj->model[index]);
    HmfAnimFlagSet(anim, 1, 1);
    HmfAnimFlagSet(anim, 2, 2);
    Hu3DModelScaleSet(obj->model[index], 2.0f, 2.0f, 2.0f);
}

void HmfSprAttrChange(s16, s32, s32);

// Adds a sprite model in one model slot.
void MgObjSpriteModelAdd(omObjData *obj, u8 index, s32 dataNum, s32 sprArg, s32 sprAttr) {
    func_800E1BA8_minigame_ObjData *work = obj->data;
    u8 spr = SprModelRead(dataNum, sprArg, sprAttr);

    obj->model[index] = D_800CBB60_main[spr].model;
    work->unk21[index] = spr;
    Hu3DModelObjAllAttrChange(D_800CBB60_main[spr].model, 0x70000000, 0x70000000);
    HmfSprAttrChange(spr, 4, 4);
}

// Sets an object's position.
void MgObjTransSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->trans.x = x;
    obj->trans.y = y;
    obj->trans.z = z;
}

// Sets an object's rotation.
void MgObjRotSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->rot.x = x;
    obj->rot.y = y;
    obj->rot.z = z;
}

// Sets an object's scale.
void MgObjScaleSet(omObjData *obj, f32 x, f32 y, f32 z) {
    obj->scale.x = x;
    obj->scale.y = y;
    obj->scale.z = z;
}

// Sets a mode word to 0. It is copied to D_800EBE24, never tested here.
void func_800E1804_minigame(void) {
    D_800EB730_minigame = 0;
}

// Sets a mode word to 2. It is copied to D_800EBE24, never tested here.
void func_800E1810_minigame(void) {
    D_800EB730_minigame = 2;
}

// Sets a mode word to 3. It is copied to D_800EBE24, never tested here.
void func_800E1820_minigame(void) {
    D_800EB730_minigame = 3;
}

// Sets a mode word to 1. It is copied to D_800EBE24, never tested here.
void func_800E1830_minigame(void) {
    D_800EB730_minigame = 1;
}

// Copies the mode word to D_800EBE24.
void func_800E1840_minigame(void) {
    D_800EBE24_minigame = D_800EB730_minigame;
}

// Returns the number of the floor object whose work pointer's low byte equals value, else the stage
// object's number. The comparison looks like a mistake in the game.
s32 MgPlayerIndexGet(s32 value) {
    s32 i;

    for (i = 0; i < (u16)D_800EBE28_minigame; i++) {
        if ((u8)(u32)D_800EC1C0_minigame[i]->data == value) {
            return i;
        }
    }
    return D_800EB734_minigame;
}

// Clears a local and does nothing else.
void MgDummy(void) {
    u8 sp10;

    memset(&sp10, 0, sizeof(sp10));
}

// Sets the default gravity, speeds and limits.
void MgPhysicsInit(void) {
    D_800EB73C_minigame = 15.0f;
    D_800EB740_minigame = 0.5f;
    D_800EB744_minigame = 1.45f;
    D_800EB748_minigame = 0.15f;
    D_800EB74C_minigame = 7.0f;
    D_800EB750_minigame = 30.0f;
    D_800EB778_minigame = 0.5f;
    D_800EB75C_minigame = 3.3333333f;
    D_800EB760_minigame = 18.0f;
    D_800EB764_minigame = 13.5f;
    D_800EB768_minigame = 9.0f;
    D_800EB76C_minigame = 4.5f;
    D_800EB770_minigame = 0;
    D_800EB774_minigame = 1.6f;
    D_800EB77C_minigame = 0.14500001f;
    D_800EB735_minigame = 1;
    D_800EB73A_minigame = 0;
}

// Chooses how MgPlayerCreate loads the model. 1 uses MgPlayerModelCreate.
void MgPlayerModelTypeSet(u8 type) {
    D_800EB73A_minigame = type;
}

// Chooses the shadow type used by new players.
void MgShadowTypeSet(s8 type) {
    D_800EB739_minigame = type;
}

// Plays a character sound once until it changes.
void MgPlayerSePlay(MinigameSeWork *work, s32 se) {
    s8 player = work->playerNo;
    s16 id = D_800EB784_minigame[player][se];

    if (id >= 0) {
        if (work->soundState != se) {
            work->soundNo = HuAudFXPlayPlayerChecked(id, player);
            work->soundState = se;
            D_800EBE10_minigame[work->playerNo] = id;
        }
    } else {
        work->soundState = -1;
    }
}

// Identical copy of MgPlayerSePlay.
void MgPlayerSePlay2(MinigameSeWork *work, s32 se) {
    s8 player = work->playerNo;
    s16 id = D_800EB784_minigame[player][se];

    if (id >= 0) {
        if (work->soundState != se) {
            work->soundNo = HuAudFXPlayPlayerChecked(id, player);
            work->soundState = se;
            D_800EBE10_minigame[work->playerNo] = id;
        }
    } else {
        work->soundState = -1;
    }
}

// Stops every object's sound.
void MgSeStopAll(void) {
    s32 i;

    for (i = 0; i < D_800EC280_minigame; i++) {
        MinigameE1B3CWork *work = D_800EC598_minigame[i]->data;

        HuAudFXStop(work->seNo);
    }
}

// Allocates and sets up a player object.
void MgPlayerCreate(omObjData *obj, u32 dataDir, s32 fileNum, u16 playerNo, s32 modelAttr, s32 shadowAttr) {
    func_800E1BA8_minigame_ObjData *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(func_800E1BA8_minigame_ObjData), 31000);
    memset(obj->data, 0, sizeof(func_800E1BA8_minigame_ObjData));
    work = obj->data;
    work->unkE8 = HuMemAllocTag(obj->mtncnt * sizeof(func_800E1BA8_minigame_UnkE8_ObjData), 31000);
    if (D_800EB73A_minigame == 1) {
        MgPlayerModelCreate(obj, 0, playerNo, dataDir | fileNum, modelAttr, 750.0f);
    } else {
        obj->model[0] = ModelRead3(dataDir | fileNum, modelAttr);
    }
    obj->model[1] = ModelRead2((D_800EB739_minigame != 0) ? 9 : 0, shadowAttr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < 21; i++) {
        work->unk104[i] = 0;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->unkE8[i].unk00 = 0;
        work->unkE8[i].unk02 = 0;
        work->unkE8[i].unk04 = -1;
        work->unkE8[i].unk08 = -1;
    }
    work->unk57 = GwPlayer[playerNo].pad;
    obj->func = MgPlayerMain;
    work->unk52 = 0;
    work->unkB4 = 1.0f;
    work->unk8C = 65536.0f;
    work->unkD0 = 0xFFFF;
    work->unk4C = 0.5f;
    work->unkCC = 1.0f;
    work->unk60 = 0;
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    func_800E134C_minigame(obj, 30.0f);
    MgPlayerHitReachSet(obj, 50.0f);
    MgPlayerHitRadiusSet(obj, 40.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    work->unk9C = work->unkA0 = work->unkA4 = 0.0f;
    work->unk59 = (s8)playerNo;
    work->unkC3 = -1;
    work->unkC4 = -1;
    work->unkB0 = 1.0f;
    switch (dataDir >> 16) {
        case 6:
            work->unkAC = 0.7f;
            break;
        case 4:
            work->unkAC = 0.9f;
            break;
        case 5:
            work->unkAC = 0.8f;
            break;
        default:
            work->unkAC = 1.0f;
            break;
    }
    i = GwPlayer[playerNo].chr + 1;
    D_800EB784_minigame[work->unk59][0] = i + 0x1F;
    D_800EB784_minigame[work->unk59][1] = i + 0x28;
    D_800EB784_minigame[work->unk59][2] = i + 0x43;
    D_800EB784_minigame[work->unk59][3] = i + 0x3A;
    D_800EB784_minigame[work->unk59][4] = i + 0x31;
    D_800EB784_minigame[work->unk59][5] = i + 0x4C;
    D_800EB784_minigame[work->unk59][6] = i + 0x55;
    D_800EB784_minigame[work->unk59][7] = i + 0x9D;
    D_800EB784_minigame[work->unk59][8] = i + 0x94;
    D_800EB784_minigame[work->unk59][9] = i + 0xA6;
    D_800EB784_minigame[work->unk59][10] = i + 0x5E;
    D_800EB784_minigame[work->unk59][11] = i + 0x67;
    D_800EB784_minigame[work->unk59][12] = i + 0xAF;
    D_800EB784_minigame[work->unk59][13] = i + 0xB8;
}

extern s32 D_800A178C_main[][6];

s16 HuCharTexAnimLoad(s16 model, s16 arg1, s16 arg2, s32 arg3);
s32 HuCharDataIdTableGet(s16, s16, s16);

// Loads the character's voice for one motion.
void MgPlayerMotionLoad(omObjData *obj, s32 modelNo, s32 motionNo) {
    func_800E1BA8_minigame_ObjData *work = obj->data;
    s32 chr;
    s32 base;

    work->unk5A = modelNo;
    work->unk5B = motionNo;
    chr = GwPlayer[work->unk59].chr;
    base = D_800A178C_main[chr][0];
    HuCharTexAnimLoad(modelNo, motionNo, chr, base | HuCharDataIdTableGet(chr, motionNo, 0));
}

extern s32 D_800EB820_minigame[][7];
extern s32 D_800A178C_main[][6];
u8 HuSprAnimDataLoad(s32);

// Loads one of the character's per-character resources into a slot (kind unknown).
void MgPlayerFaceSet(omObjData *obj, s32 player, s32 index) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    work->unkF2[index] = HuSprAnimDataLoad(D_800EB820_minigame[GwPlayer[player].chr][index] | D_800A178C_main[GwPlayer[0].chr][0]);
}

// Averages the stick over the last 6 frames.
s32 MgStickSmooth(omObjData *obj, s16 x, s16 z) {
    MinigameE23E0Work *work = obj->data;
    s32 sumX;
    s16 sumZ;
    u8 i;

    sumX = (x << 16) | (z & 0xFFFF);
    work->history[work->historyNo++] = sumX;
    if (work->historyNo >= 6) {
        work->historyNo = 0;
    }
    sumZ = 0;
    sumX = 0;
    for (i = 0; i < 6; i++) {
        sumX += work->history[i] >> 16;
        sumZ += work->history[i];
    }
    sumX <<= 16;
    x = (sumX >> 16) / 6;
    sumZ /= 6;
    return (x << 16) | (sumZ & 0xFFFF);
}

// Limits the stick to a radius of 60.
void MgStickClamp(s16 *stickX, s16 *stickY) {
    f32 x = *stickX;
    f32 y = *stickY;
    Vec dir;

    if (HuSqrtf(x * x + y * y) > 60.0f) {
        dir.x = x;
        dir.y = 0.0f;
        dir.z = y;
        HuVecNormalizeCheck(&dir);
        *stickX = dir.x * 60.0f;
        *stickY = dir.z * 60.0f;
    }
}

// Clears the stick history.
void MgStickSmoothReset(omObjData *obj) {
    MinigameE23E0Work *work = obj->data;
    s32 i;

    for (i = 0; i < 6; i++) {
        work->history[i] = 0;
    }
}

extern s16 D_800EBE18_minigame[];
extern u8 D_800EBE20_minigame[];
extern s8 D_800EC1BA_minigame[];
extern s8 D_800EC282_minigame[];
extern s16 D_800EC28A_minigame[];
extern u8 D_800EC5DC_minigame[];

// Turns a held direction into repeated direction codes.
s16 MgStickRepeatGet(s16 index, s16 limit, s8 x, s8 y) {
    s16 scale = 1;
    s16 dir;
    s16 diff;
    s8 sign;

    if (x == 0 && y == 0) {
        return 0;
    }
    dir = atan2df(y, x);
    if (dir < 0) {
        dir += 360;
    }
    dir /= 90;
    if (dir == D_800EBE20_minigame[index]) {
        if (++D_800EC282_minigame[index] > limit) {
            D_800EC282_minigame[index] = limit;
            D_800EC1BA_minigame[index] = 0;
            D_800EC5DC_minigame[index] = dir;
            D_800EBE18_minigame[index] = 0;
            return 0;
        }
        D_800EBE18_minigame[index]++;
        return D_800EC1BA_minigame[index];
    }
    D_800EBE18_minigame[index]++;
    D_800EC282_minigame[index] = 0;
    if (D_800EC5DC_minigame[index] == dir) {
        scale = 2;
        D_800EC28A_minigame[index] = D_800EBE18_minigame[index];
        D_800EBE18_minigame[index] = 0;
    }
    diff = dir - D_800EBE20_minigame[index];
    if ((diff < 0 ? -diff : diff) == 3) {
        diff = -diff;
    }
    sign = diff < 0 ? -1 : 1;
    if (sign != 0 && sign != D_800EC1BA_minigame[index]) {
        D_800EC1BA_minigame[index] = sign;
        D_800EBE20_minigame[index] = dir;
        D_800EC282_minigame[index] = 0;
        D_800EC5DC_minigame[index] = dir;
        D_800EBE18_minigame[index] = 0;
        return 0;
    }
    D_800EBE18_minigame[index]++;
    if (((D_800EBE20_minigame[index] + D_800EC1BA_minigame[index]) & 3) == dir) {
        D_800EBE20_minigame[index] = dir;
        return D_800EC1BA_minigame[index] * scale;
    }
    D_800EC1BA_minigame[index] = sign;
    D_800EBE20_minigame[index] = dir;
    D_800EC282_minigame[index] = 0;
    D_800EBE18_minigame[index] = 0;
    return 0;
}

// Builds the object's matrix from its position and rotation, and the inverse of it.
void MgObjMtxUpdate(omObjData *obj) {
    s32 model = obj->model[0];
    MinigameMtxWork *data = obj->data;

    if (obj->trans.x != 0.0f || obj->trans.y != 0.0f || obj->trans.z != 0.0f) {
        HuMtxTransF(data->mtx, obj->trans.x, obj->trans.y, obj->trans.z);
    } else {
        HuMtxIdentF(data->mtx);
    }
    if (obj->rot.x != 0.0f || obj->rot.y != 0.0f || obj->rot.z != 0.0f) {
        Hu3DMtxRotApply(data->mtx, obj->rot.x, obj->rot.y, obj->rot.z);
    }
    if (data->flags & 0x100) {
        func_8007DE20_main(HmfModelData[model].mtx, data->mtx, data->mtx);
    }
    Hu3DMtxInverse(data->mtx, data->invMtx);
}

// Gets the object's matrix and inverse, and moves pos into the object's own space.
void MgObjMtxInvGet(f32 (*outMtx)[4], f32 (*outInvMtx)[4], Vec *pos, omObjData *obj) {
    MinigameMtxWork *data = obj->data;
    s32 model = obj->model[0];
    f32 rotX = obj->rot.x;
    f32 rotY = obj->rot.y;
    f32 rotZ = obj->rot.z;
    f32 transX = obj->trans.x;
    f32 transY = obj->trans.y;
    f32 transZ = obj->trans.z;
    f32 x = pos->x;
    f32 y = pos->y;
    f32 z = pos->z;

    if (data->flags & 0x80) {
        Hu3DMtxCopy(outMtx, data->mtx);
        Hu3DMtxCopy(outInvMtx, data->invMtx);
    } else {
        if (transX != 0.0f || transY != 0.0f || transZ != 0.0f) {
            HuMtxTransF(outMtx, transX, transY, transZ);
        } else {
            HuMtxIdentF(outMtx);
        }
        if (rotX != 0.0f || rotY != 0.0f || rotZ != 0.0f) {
            Hu3DMtxRotApply(outMtx, rotX, rotY, rotZ);
        }
        if (data->flags & 0x100) {
            func_8007DE20_main(HmfModelData[model].mtx, outMtx, outMtx);
        }
        Hu3DMtxInverse(outMtx, outInvMtx);
    }
    pos->x = x * outInvMtx[0][0] + y * outInvMtx[1][0] + z * outInvMtx[2][0] + outInvMtx[3][0];
    pos->y = x * outInvMtx[0][1] + y * outInvMtx[1][1] + z * outInvMtx[2][1] + outInvMtx[3][1];
    pos->z = x * outInvMtx[0][2] + y * outInvMtx[1][2] + z * outInvMtx[2][2] + outInvMtx[3][2];
}

// Rotates a vector by a matrix.
void MgMtxRotVec(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    vec->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Transforms a point by a matrix.
void MgMtxMultVec(f32 mtx[4][4], Vec *v) {
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    v->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0] + mtx[3][0];
    v->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
    v->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2] + mtx[3][2];
}

// Computes only the Y of the transformed point.
void MgMtxMultVecY(f32 mtx[4][4], Vec *vec) {
    f32 x = vec->x;
    f32 y = vec->y;
    f32 z = vec->z;

    vec->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1] + mtx[3][1];
}

// Throws what the player is holding.
void MgPlayerThrow(omObjData *obj, f32 unused) {
    MinigameE2E98Work *work = obj->data;
    omObjData *held;
    MinigameE2E98Work *heldWork;

    if (work->flags & 0x10) {
        held = work->held;
        heldWork = held->data;
        if (work->releaseFunc == NULL || work->releaseFunc(obj, held) != 1) {
            work->flags &= ~0x150;
            heldWork->flags &= ~0x10;
            Hu3DModelAttrChange(held->model[0], 0x4000, 0);
            HmfModelData[obj->model[0]].unk06 = 0xFF;
            if (held->model[1] != 0) {
                Hu3DModelAttrChange(held->model[1], 4, 0);
            }
            MgItemThrow(obj, held);
            work->held = NULL;
            work->speedScale = 1.0f;
        }
    }
}

void Hu3DModelHookSet(s16, s16, char *);

// Picks up another player if allowed.
s32 MgPlayerGrab(omObjData *obj, omObjData *other) {
    MinigameE2E98Work *work = obj->data;
    MinigameE2E98Work *otherWork = other->data;

    if (!(otherWork->flags & 0x20)) {
        return FALSE;
    }
    if (otherWork->flags & 0x10) {
        return FALSE;
    }
    if (work->flags & 0x10) {
        return FALSE;
    }
    work->flags |= 0x110;
    otherWork->flags |= 0x10;
    if (otherWork->flags & 0x40) {
        work->flags |= 0x40;
    }
    work->held = other;
    otherWork->holder = obj;
    Hu3DModelHookSet(other->model[0], obj->model[0], "item_hook");
    Hu3DModelAttrChange(other->model[0], 0x4000, 0x4000);
    work->speedScale = otherWork->carrySpeedScale;
    if (other->model[1] != 0) {
        Hu3DModelAttrChange(other->model[1], 4, 4);
    }
    return TRUE;
}

// Ends the grabbing: clears flag 0x100 and the second motion.
void MgPlayerGrabEnd(omObjData *obj) {
    MinigameE2E98Work *work = obj->data;

    HmfModelData[obj->model[0]].unk06 = 0xFF;
    work->flags &= ~0x100;
}

// Dot product of two flat directions.
f32 MgDirDot(f32 ax, f32 az, f32 bx, f32 bz) {
    Vec a;
    Vec b;

    a.x = ax;
    a.y = 0.0f;
    a.z = az;
    HuVecNormalizeCheck(&a);
    b.x = bx;
    b.y = 0.0f;
    b.z = bz;
    HuVecNormalizeCheck(&b);
    return HuVecDot3F(&b, &a);
}

// Tests whether a point is inside a rectangle.
s32 MgAreaCheck(MinigameArea *area, Vec *pos) {
    f32 minX = area->minX;
    f32 minZ = area->minZ;
    f32 maxX = area->maxX;
    f32 maxZ = area->maxZ;

    if (minX <= pos->x && minZ <= pos->z && pos->x <= maxX && pos->z <= maxZ) {
        return 1;
    }
    return 0;
}

// Same with a margin.
s32 MgAreaCheckMargin(MinigameArea *area, Vec *pos, f32 margin) {
    f32 maxX, minX;
    f32 maxZ, minZ;
    f32 x = pos->x;
    f32 z = pos->z;

    minX = area->minX - margin;
    minZ = area->minZ - margin;
    maxX = area->maxX + margin;
    maxZ = area->maxZ + margin;

    if ((minX <= x) & (minZ <= z)) {
        if ((x <= maxX) & (z <= maxZ)) {
            return 1;
        }
    }
    return 0;
}

typedef struct MinigameE30B8Work {
    /* 0x00 */ char unk00[6];
    /* 0x06 */ u16 flags;
    /* 0x08 */ char unk08[0x94];
    /* 0x9C */ f32 radius;
    /* 0xA0 */ f32 minX;
    /* 0xA4 */ f32 minZ;
    /* 0xA8 */ f32 maxX;
    /* 0xAC */ f32 maxZ;
} MinigameE30B8Work;

// Tests the player's box or round movement limit.
s32 MgPlayerAreaCheck(Vec *pos, MinigameE30B8Work *work) {
    f32 x;
    f32 z;

    if (!(work->flags & 0x50)) {
        return TRUE;
    }
    x = pos->x;
    z = pos->z;
    if (work->flags & 0x10) {
        if (work->minX <= x && x <= work->maxX && work->minZ <= z && z <= work->maxZ) {
            return TRUE;
        }
    } else if (HuSqrtf(x * x + z * z) <= work->radius) {
        return TRUE;
    }
    return FALSE;
}

// Makes a player stumble: a small jump, moving the way the stick points, or else away from the
// hit at (x, z).
void MgPlayerStumble(omObjData *obj, f32 x, f32 z) {
    MinigameSeWork *work = obj->data;
    s16 stickX;
    s16 stickY;
    s32 stick;
    f32 dirX;

    if (work->stateBits & 0x200) {
        work->airSpeedScale = 0.7f;
    } else {
        work->airSpeedScale = 0.6f;
    }
    MgPlayerMotionSet(obj, 6);
    if (abs(D_800CBB6E_main[work->padNo]) > 8 || abs(D_800D20A1_main[work->padNo]) > 8) {
        stickX = D_800CBB6E_main[work->padNo];
        stickY = D_800D20A1_main[work->padNo];
        if (stickX > 60) {
            stickX = 60;
        }
        if (stickY > 60) {
            stickY = 60;
        }
        if (stickX < -60) {
            stickX = -60;
        }
        if (stickY < -60) {
            stickY = -60;
        }
        MgStickClamp(&stickX, &stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        MgStickSmooth(obj, stickX, stickY);
        stick = MgStickSmooth(obj, stickX, stickY);
        stickX = stick >> 16;
        stickY = stick;
        work->rotY = atan2df(stickX, -stickY) + work->cameraYaw;
        work->speed = D_800EB760_minigame;
    } else {
        dirX = sindf(work->rotY);
        if (MgDirDot(dirX, cosdf(work->rotY), x, z) < 0.0f) {
            work->speed = D_800EB760_minigame;
        } else {
            work->speed = -D_800EB760_minigame;
        }
    }
    work->velY = -D_800EB744_minigame * 0.9f;
    work->flags |= 8;
}

// Knocks a player forward or back from the hit side.
void MgPlayerKnockback(MinigameSeWork *work, f32 x, f32 z) {
    if (MgDirDot(sindf(work->rotY), cosdf(work->rotY), x, z) >= 0.0f) {
        work->speed = D_800EB764_minigame;
    } else {
        work->speed = -D_800EB764_minigame;
    }
    work->flags |= 8;
    MgPlayerSePlay(work, 7);
}

// Knocks two players away from each other.
void MgPlayerKnockbackPair(omObjData *a, omObjData *b) {
    void *bData = b->data;

    MgPlayerKnockback(a->data, a->trans.x - b->trans.x, a->trans.z - b->trans.z);
    MgPlayerKnockback(bData, b->trans.x - a->trans.x, b->trans.z - a->trans.z);
}

// Stores one value in the table at work offset 0x104 (use unknown).
void MgPlayerMotionParamSet(func_800E1BA8_minigame_ObjData *work, s32 index, s32 value) {
    if (index < ARRAY_COUNT(work->unk104)) {
        work->unk104[index] = value;
    }
}

// Copies the model's vertices into each frame buffer.
void MgModelVtxBufCopy(s16 model) {
    HmfData *hmf;
    s16 i;

    Hu3DModelVtxBufferCopy(model);
    hmf = HmfModelData[model].hmf;
    for (i = 0; i < D_800D1FF0_main; i++) {
        bcopy(hmf->unk40, hmf->unk44[i], hmf->unk18 * sizeof(Vtx));
    }
}

// Bends a shadow model onto a sloped floor.
void MgShadowConform(s16 modelNo, Vec *normal) {
    HmfModel *model = &HmfModelData[modelNo];
    Vtx *dst = model->hmf->unk44[D_800D2008_main];
    Vtx *src = model->hmf->unk40;
    f32 plane = normal->x * model->pos.x + normal->y * model->pos.y + normal->z * model->pos.z;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    Vec unused;
    s16 i;

    for (i = 0; i < model->hmf->unk18; i++) {
        x = dst->v.ob[0] + model->pos.x;
        z = dst->v.ob[2] + model->pos.z;
        y = plane - x * normal->x - z * normal->z;
        y /= normal->y;
        dst->v.ob[1] = y - model->pos.y + 0.5f;
        x = src->v.ob[0];
        y = dst->v.ob[1];
        z = src->v.ob[2];
        scale = (src->v.ob[0] * src->v.ob[0] + dst->v.ob[2] * dst->v.ob[2]) / (x * x + y * y + z * z);
        dst->v.ob[0] = x * scale;
        dst->v.ob[1] = dst->v.ob[1] * scale;
        dst->v.ob[2] = src->v.ob[2] * scale;
        dst++;
        src++;
    }
}
