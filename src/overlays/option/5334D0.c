#include "common.h"

extern Vec D_801136F4_option;
extern Vec D_80113700_option;
extern Vec D_8011370C_option;
extern Vec D_80113718_option;
extern Vec D_80113724_option;
extern Vec D_80113730_option;
extern Vec D_8011373C_option;
extern Vec D_80113748_option;
extern Vec D_80113A80_option;
extern Vec D_80113A8C_option;
extern Vec D_80113A98_option;
extern Vec D_80113AA4_option;
extern Vec D_80113AB0_option;
extern Vec D_80113ABC_option;
extern Vec D_80113AC8_option;
extern Vec D_80113AD4_option;
extern Vec D_80113AE0_option;
extern Vec D_80113AEC_option;
extern Vec D_80113AF8_option;
extern Vec D_80113B04_option;
extern Vec D_80113B10_option;
extern Vec D_80113B1C_option;
void func_80106508_option(Vec *, Vec *, Vec *);
void func_8010737C_option(Vec *, Vec *, s32);
u32 func_80109504_option(void);
void func_8010FB40_option(s32, s32);
void func_80112084_option(void);
void func_80113338_option(s32, s32, s32, s32, s32);

typedef struct OptRecKinds {
    u8 v[10];
} OptRecKinds;
typedef struct OptRecGames {
    s8 v[10];
} OptRecGames;
typedef struct OptRecMsgs {
    s32 v[10];
} OptRecMsgs;
extern OptRecKinds D_80113A08_option;
extern OptRecGames D_80113A14_option;
extern OptRecMsgs D_80113A20_option;
u16 GWMgRecordGet(s16);
void espScaleSet(u16, f32, f32);

extern Vec D_80114718_option;

typedef struct OptionObjCtl {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ s32 arg;
} OptionObjCtl;

extern OptionObjCtl D_801147E0_option;
extern s16 option_SprResTbl[];
extern s16 option_BackSprRes;
extern u16 option_BackSpr;
extern omObjData *D_80114728_option;

typedef struct UnkOption0C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ char unk_08[4];
} UnkOption0C; // sizeof 0xC

typedef struct UnkOption1C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[2];
    /* 0x04 */ s32 x;
    /* 0x08 */ s32 y;
    /* 0x0C */ f32 scaleX;
    /* 0x10 */ f32 scaleY;
    /* 0x14 */ char unk_14[8];
} UnkOption1C; // sizeof 0x1C

extern UnkOption0C option_WinTbl[];
extern UnkOption1C option_SprTbl[];

typedef struct UnkOption2C {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s32 pos[3];
    /* 0x10 */ Vec scale;
    /* 0x1C */ Vec rot;
    /* 0x28 */ char unk_28[4];
} UnkOption2C; // sizeof 0x2C

extern UnkOption2C option_ModelTbl[];

s16 func_801109AC_option(s32);
s16 func_801109D0_option(s32);

void option_SprDispOnExec(s32);

void option_SprDispOffExec(s32);

void option_SprPosSet(s32, s32, s32);

void func_80110614_option(s32, u16);

void option_MotionCreate(s32, s32, s32);

void option_SprFree(s32);

void option_ModelDispOff(s32);

void option_ModelDispOn(s32);

void option_ModelPosGet(s32, f32 *, f32 *, f32 *);

void option_ModelRotSet(s32, f32, f32, f32);

void option_ModelAttrSet(s32, s32);

void option_ModelMotionSet(s32, s32);

void func_80110DCC_option(s32, s32);

void option_ModelMotionWait(s32);

void option_ModelMotionChange(s32, s32, u16);

void option_SprPosGet(s32, s32 *, s32 *);

void option_WinKill(s32);

void func_80111C50_option(s32, u32);

void option_WinDispOn(s32);

void option_WinDispOff(s32);

void option_WinMesWait(s32);

void func_801059D0_option(void);
void func_80108A68_option(void);

void func_80108AAC_option(void);

void func_80108AF0_option(void);

void func_8010F94C_option(void);

void func_80105D10_option(void);
void option_LibInit(void);

void option_SprTblInit(void);
void option_ModelTblInit(void);
void option_WinTblInit(void);

void option_SprCreate(s32, s32);

void func_80111D58_option(s32, s32, s32);

void func_80105E40_option(void);
void option_SprFreeAll(void);
void func_80110974_option(void);
void option_WinKillAll(void);

void option_SprPriSet(s32, u16);

void option_SprKill(void);
void option_SprResKill(s32);

void espDispOn(u16);

void espDispOff(u16);

void espAttrSet(u16, u16);

void espAttrReset(u16, u16);

void HuWinDispOn(s16);

void HuWinDispOff(s16);

void espPriSet(u16, s32);

void espTPLvlSet(u16, s16);

void espPosSet(u16, s16, s16);


u16 ModelRead3(s32, s32);
void Hu3DModelPosSet(s16, f32, f32, f32);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);

void Hu3DModelAttrChange(s16, s32, s32);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void Hu3DMotionSpeedSet(s16, f32);

void espAnimTypeSet(u16, s32);
void espAnimFrameSet(u16, s32, s32);

void option_ModelKill(s32);

omObjData *func_80106F88_option(Vec *pos, Vec *target, s32 time);
void func_8010744C_option(omObjData *);
extern s32 D_80114764_option;

void func_801077BC_option(omObjData *);

void func_801110C0_option(s32, s32, s32, s32, s32, s32, s32);

extern s32 D_801147E8_option;
void func_8010FF88_option(omObjData *);

extern Process *D_80114770_option;
void func_80108B58_option(void);

void func_8010A66C_option(void);

void func_8010C224_option(void);

extern Vec D_801146F4_option[3];

typedef struct OptionObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ char unk_04[0x28];
} OptionObjSlot; // sizeof 0x2C

extern OptionObjSlot D_801147B0_option[2];

void Hu3DCamMotionApply(s32);

typedef struct OptionPair {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 counter;
} OptionPair;
extern OptionPair D_80114778_option;

void func_8010A8DC_option(s32, s32 *, s32 *);
void func_801096E4_option(s32);

typedef struct OptionCameraState {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ char unk04[0x24];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ char unk36[2];
    /* 0x38 */ s32 unk38;
} OptionCameraState;
extern OptionCameraState D_801146F0_option;

s32 GMesStrConvertCall(void *, void *);

void HuSndSeStateGet(s32);
void func_8010FE84_option(omObjData *);

extern OvlEntrypoint D_801134B0_option[];

void func_801059A0_option(void) {
    ovlEventCall(D_801134B0_option, omovlevtno);
}
