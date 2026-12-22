#include "common.h"
#include "game/vibrator.h"
#include "filesel.h"
void filesel_AnimFadeUpdate(void);
void filesel_AnimPulseUpdate(void);
void filesel_KeyPosGet(s32, s32, s32, s16 *, s16 *);

typedef struct FileselObjEntry {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ char unk_0C[0x18];
} FileselObjEntry; // sizeof 0x24

typedef struct UnkFileSelect {
    u8 unk_00;
    u8 unk_01[0xB];
    char unk_0C[0x78];
} UnkFileSelect; // sizeof 0x84


#define UNK_VALUE 0x91

typedef struct UnkFileSelect2 {
    s16 unk_00;
    u32 unk_04; // can be messageID or message pointer
    void *unk_08;
} UnkFileSelect2;


typedef struct UnkFileSelect3 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} UnkFileSelect3; // sizeof 0x1C

typedef struct UnkFileSelect4 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} UnkFileSelect4; // sizeof 0x2C

void filesel_WinMesSet(s32, u32);
void HuMemDelayedFree(s32);

extern u16 D_800D1244_main;
extern UnkFileSelect2 filesel_WinTbl[];
extern s16 filesel_SprResTbl[];
extern s16 filesel_BackSprRes;
extern u16 filesel_BackSpr;
extern UnkFileSelect3 filesel_SprTbl[];
extern UnkFileSelect4 filesel_ModelTbl[];

void filesel_SprFree(s32);
void filesel_SprDispOnExec(s32);
void filesel_SprDispOffExec(s32);

void filesel_SprTblInit(void);
void filesel_ModelTblInit(void);
void filesel_WinTblInit(void);

void filesel_SprCreate(s32, s32);

void filesel_SprKill(void);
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


// File select entry point
void filesel_OvlEntry(void) {
    ovlEventCall(&filesel_OvlEvtTbl, omovlevtno);
}
