#ifndef _GAME_HMFMAN_H
#define _GAME_HMFMAN_H

#include "ultra64.h"
#include "math.h"

#define HU3D_MODEL_MAX 128

typedef struct {
    Gfx* unk00[4];
    void* unk10;
    void* unk14;
    void* unk18;
} HmfModelData_Unk64_Unk3C_Struct;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u16 unk04[4];
    /* 0x0C */ f32 unk0C[4];
    /* 0x1C */ f32 unk1C[4];
    /* 0x2C */ u8 unk2C[4];
    /* 0x30 */ s16 unk30;
    /* 0x32 */ s16 unk32;
} HmfModelData_Unk64_Unk60_Unk54_Struct; // size: 0x34

typedef struct {
    char unk00[0x1C];
    u8 unk1C;
    u8 unk1D;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u16 unk2C;
    u16 unk2E;
    char unk30[0x12];
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    char unk4E[2];
    s32 unk50;
    HmfModelData_Unk64_Unk60_Unk54_Struct* unk54;
    void *unk58;
    s32 unk5C;
    s32 unk60;
    char unk64[4];
} HmfModelData_Unk64_Unk60_Struct;

typedef struct {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ s16 length;
    /* 0x04 */ char unk04[0x14];
} HmfModelData_Unk64_Unk8C_Struct;

typedef struct {
    char unk00[2];
    s16 unk02;
    s16 unk04;
    char unk06[2];
    f32 unk08;
} HmfModelData_Unk64_Unk98_Struct;

typedef struct {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u8 unk_1C;
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
    /* 0x1F */ u8 unk_1F;
    /* 0x20 */ char unk_20[2];
    /* 0x22 */ u16 unk_22;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u16 unk_26;
    /* 0x28 */ void *unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
} HmfData_Unk84_Entry2; // size: 0x34

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x26];
    /* 0x28 */ Vec unk28;
    /* 0x34 */ Vec unk34;
    /* 0x40 */ Vec unk40;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s16 *unk50;
    /* 0x54 */ void *unk54;
    /* 0x58 */ f32 unk58[4][4];
} HmfData_Unk80_Entry; // size: 0x98

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ char unk02[0x46];
    /* 0x48 */ void *unk48;
    /* 0x4C */ char unk4C[0x40];
} HmfData_Unk68_Entry; // size: 0x8C

// New struct for the array at unk84 (0x10 bytes per entry)
typedef struct {
    u8 unk0[3];
    u8 unk3;
    u8 unk4;
    u8 unk5[4];
    u8 unk9;
    u8 unkA[2];
    HmfData_Unk84_Entry2* unkC;  // Pointer to something with unk30 field
} HmfData_Unk84_Entry;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 unk03;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 unk0A;
} HmfData_Unk88_Entry; // size: 0xB

typedef struct {
    /* 0x00 */ s8 r; // UnkLightData_unk02?
    /* 0x01 */ s8 g;
    /* 0x02 */ s8 b;
    /* 0x03 */ s8 stat;
    /* 0x04 */ s8 dirX;
    /* 0x05 */ s8 dirY;
    /* 0x06 */ s8 dirZ;
    /* 0x07 */ char unk07[1];
    /* 0x08 */ Light light[1]; // length unknown
} HmfData_UnkD0; // Size unknown

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ s8 unk01;
    /* 0x02 */ char unk02[8];
    /* 0x0A */ u8 unk0A;
    /* 0x0B */ u8 unk0B;
    /* 0x0C */ s8 unk0C;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;  // Changed from char[2] since it's used as s16
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s16 lightNum;
    /* 0x22 */ char unk22[6];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ char unk2C[0xC];
    /* 0x38 */ s32 unk38;
    /* 0x3C */ HmfModelData_Unk64_Unk3C_Struct* unk3C;
    /* 0x40 */ void* unk40;
    /* 0x44 */ Vtx* unk44[3];
    /* 0x50 */ void* unk50;
    /* 0x54 */ void *unk54;
    /* 0x58 */ char unk58[4];
    /* 0x5C */ u16 *unk5C;
    /* 0x60 */ HmfModelData_Unk64_Unk60_Struct* unk60;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ char unk66[2];
    /* 0x68 */ HmfData_Unk68_Entry* unk68;
    /* 0x6C */ char unk6C[0x14];
    /* 0x80 */ HmfData_Unk80_Entry* unk80;
    /* 0x84 */ HmfData_Unk84_Entry* unk84;  // Array of entries
    /* 0x88 */ HmfData_Unk88_Entry* unk88;
    /* 0x8C */ HmfModelData_Unk64_Unk8C_Struct* unk8C;
    /* 0x90 */ HmfModelData_Unk64_Unk8C_Struct* unk90;
    /* 0x94 */ HmfModelData_Unk64_Unk8C_Struct* unk94;
    /* 0x98 */ HmfModelData_Unk64_Unk98_Struct* unk98;
    /* 0x9C */ void *unk9C;
    /* 0xA0 */ f32 unkA0;
    /* 0xA4 */ f32 unkA4;
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ f32 unkAC;
    /* 0xB0 */ void *unkB0;
    /* 0xB4 */ s32 unkB4;
    /* 0xB8 */ char unkB8[4];
    /* 0xBC */ void *unkBC;
    /* 0xC0 */ void* lights; // light data only?
    /* 0xC4 */ void *unkC4;
    /* 0xC8 */ u8 *unkC8;
    /* 0xCC */ Gfx ***unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ void (*unkD4)(f32 (*)[4], f32, f32, f32);
    /* 0xD8 */ void (*unkD8)(f32 (*)[4], f32, f32, f32);
} HmfData;

typedef struct {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
} HmfModelData_UnkBC_Unk58_Struct; // size: 0x30

typedef struct {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ u16 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ void (*unk18)(s16);
    /* 0x1C */ Vec unk1C;
    /* 0x28 */ Vec unk28[4];
    /* 0x58 */ HmfModelData_UnkBC_Unk58_Struct *unk58;
} HmfModelData_UnkBC_Struct; // size: 0x5C

typedef struct HmfModel {
    /* 0x00 */ s8 layer;
    /* 0x01 */ u8 cameraMask;
    /* 0x02 */ u8 motionNo;
    /* 0x03 */ u8 motionAttr;
    /* 0x04 */ u8 nextMotionNo;
    /* 0x05 */ u8 nextMotionAttr;
    /* 0x06 */ u8 layerMotionNo;
    /* 0x07 */ s8 layerMotionAttr;
    /* 0x08 */ u8 vtxAnmNo;
    /* 0x09 */ u8 lodModelNo;
    /* 0x0A */ u8 hookObjNo;
    /* 0x0C */ s16 blendLength;
    /* 0x0E */ s16 blendTime;
    /* 0x10 */ s16 gridNo;
    /* 0x12 */ char unk12[2];
    /* 0x14 */ f32 lodDistance;
    /* 0x18 */ s32 attr;
    /* 0x1C */ Vec pos;
    /* 0x28 */ Vec rot;
    /* 0x34 */ Vec scale;
    /* 0x40 */ f32 motionTime;
    /* 0x44 */ f32 motionSpeed;
    /* 0x48 */ f32 motionStart;
    /* 0x4C */ f32 nextMotionTime;
    /* 0x50 */ f32 nextMotionSpeed;
    /* 0x54 */ f32 nextMotionStart;
    /* 0x58 */ f32 layerMotionTime;
    /* 0x5C */ f32 layerMotionSpeed;
    /* 0x60 */ f32 layerMotionStart;
    /* 0x64 */ HmfData* hmf;
    /* 0x68 */ HmfData* hookHmf;
    /* 0x6C */ HmfData* lodHmf;
    /* 0x70 */ void (*drawHook)(Gfx**, s32, s32);
    /* 0x74 */ f32 mtx[16];
    /* 0xB4 */ struct HmfModel* light;
    /* 0xB8 */ char unkB8[4];
    /* 0xBC */ HmfModelData_UnkBC_Struct* unkBC;
} HmfModel; // Size 0xC0

void Hu3DInit(void* arg0, void* arg1, u16 arg2, u16 arg3, u16 arg4, u8 arg5);
s16 Hu3DModelCreate(u8*, u32);
s32 Hu3DModelLink(s16 linkMdlId);
s32 Hu3DDisplayListModelCreate(s32, void*, s32); // unsure about second arg. Gfx*?
s16 Hu3DHookFuncCreate(s32 arg0, void (*arg1)(Gfx**, s32, s32), u8 arg2);
void Hu3DModelKill(s16);
void Hu3DExec(void** arg0, u16 arg1);
void Hu3DFrameBufferClear(u32 arg0, u32 arg1);
void Hu3DModelPosSet(s16 arg0, f32 x, f32 y, f32 z);
void Hu3DModelRotSet(s16 arg0, f32 x, f32 y, f32 z);
void Hu3DModelScaleSet(s16 arg0, f32 x, f32 y, f32 z);
void Hu3DModelAttrChange(s16 arg0, s32 arg1, s32 arg2);
void Hu3DModelObjAllAttrChange(s16 arg0, s32 arg1, s32 arg2);
void Hu3DModelRemakeStatic(s16);
s32 Hu3DModelDynamicFree(s16);
void Hu3DMotionCopy(s16, s16);
void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);
void Hu3DMotionTimeSet(s16, f32);
f32 Hu3DMotionShiftTimeGet(s16 arg0);
void Hu3DMotionAttrChange(s16, s16, s16);
void Hu3DModelCameraSet(s16, s16);
void Hu3DModelTaskModeSet(s16, u32);
void Hu3DMotionSpeedSet(s16, f32);
void Hu3DModelVtxBufferCopy(s16);
void Hu3DFogSet(s32, s32, s32, s32, u8);
s32 Hu3DMotionCreate(void*, s32);
void Hu3DMotionSet(s16, s16);
void Hu3DBGColorSet(s32, s32, s32);
void Hu3DMotionClear(s16);

extern HmfModel* HmfModelData;

#endif
