#include "common.h"
u8 HuSprAnimDataLoad(s32);
extern s32 D_80115244_mstory5;
extern s16 D_8011524E_mstory5;
void HuAudFXVolSet(s16, s8);

void func_8010F41C_mstory5();

extern Vec D_801147F0_mstory5;

extern const Vec D_80114C90_mstory5;

extern Vec D_80114F78_mstory5;
extern Vec D_80114F84_mstory5;
extern Vec D_80114F90_mstory5;
extern Vec D_80114F9C_mstory5;

extern Vec D_80114FC0_mstory5;
extern Vec D_80114FD8_mstory5;
extern Vec D_80114FE4_mstory5;
extern Vec D_80114FF0_mstory5;
extern Vec D_80115014_mstory5;
extern Vec D_80115020_mstory5;
extern Vec D_8011502C_mstory5;
void func_80112514_mstory5(void);
void func_80113138_mstory5(omObjData *obj);
void func_80113618_mstory5(omObjData *obj);
extern void (*D_80115464_mstory5)(void);

typedef struct MsObjSlot5 {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} MsObjSlot5;
extern MsObjSlot5 D_80115298_mstory5[];

extern s16 D_801154D8_mstory5;
void func_80110208_mstory5(void);
void func_801114E8_mstory5(void);
void func_80111DB8_mstory5(void);
void func_80112104_mstory5(void);
void func_8011275C_mstory5(void);
void func_80112F38_mstory5(void);
void func_80113470_mstory5(void);
void func_80113974_mstory5(void);
void func_80113D2C_mstory5(void);
void func_80113E58_mstory5(void);
void func_801145DC_mstory5(void);
void func_801069B8_mstory5(void);

typedef struct MStory5Motion {
    /* 0x00 */ char unk00[0x1C];
    /* 0x1C */ Vec scale;
    /* 0x28 */ char unk28[0x18];
    /* 0x40 */ Vec scale2;
} MStory5Motion;

typedef struct MStory5Cast {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 flags;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} MStory5Cast; // sizeof 0x18

f32 HuCurveInterp(f32 *, f32 *, f32);

typedef struct SplinePath {
    s16 n;
    s16 flags;
    s32 unk4;
    Vec *pos;
    f32 (*time)[2];
} SplinePath;

typedef struct MotionLinkWork {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ char unk_08[2];
    /* 0x0A */ u8 unk_0A;
    /* 0x0B */ char unk_0B;
} MotionLinkWork; // sizeof 0xC
extern MotionLinkWork *HmfAnimTbl;

extern s32 D_80114760_mstory5;
extern s32 D_80114730_mstory5;
extern s16 D_801151B0_mstory5;
extern s16 D_801151B2_mstory5;
extern u16 D_801151B8_mstory5;

void func_80106B64_mstory5(omObjData *, Vec *, s32, s32);

void func_80106DB4_mstory5(omObjData *, Vec *, s32, s32);

void func_8010CFE4_mstory5(void);

void func_8010D230_mstory5(void);

extern MStory5Cast D_801151F0_mstory5[];
typedef struct MStory5ObjSlot {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(void);
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
} MStory5ObjSlot;
extern MStory5ObjSlot D_80115238_mstory5;

void func_8010E3F0_mstory5(omObjData *arg0, omObjData *arg1);

void func_80107080_mstory5(omObjData *, Vec *, s32);

extern s32 D_801151E4_mstory5;
void func_80106028_mstory5(void);

typedef struct UnkBufferHeader {
    /* 0x00 */ char unk_00[0xC];
    /* 0x0C */ void *unk_0C;
} UnkBufferHeader;

extern const Vec D_80114A88_mstory5;
extern void (*D_801151F4_mstory5)(void);
void func_801085D8_mstory5(void);

extern const Vec D_80114C44_mstory5;
extern void (*D_8011529C_mstory5)(void);

extern const Vec D_80114C84_mstory5;
extern void (*D_8011529C_mstory5)(void);

extern Vec D_80114EB8_mstory5;
extern void (*D_801153A4_mstory5)(void);
void func_80110200_mstory5(void);

extern Vec D_80114EC4_mstory5;
extern void (*D_801153A4_mstory5)(void);

extern Vec D_80115134_mstory5;
extern void (*D_80115434_mstory5)(void);

extern void (*D_8011520C_mstory5)();

s32 func_801072A0_mstory5(s16 model);

extern s16 D_801154F0_mstory5;
extern s16 D_801154EE_mstory5;
extern void (*D_801153BC_mstory5)(void);

void Hu3DMotionShiftSet(s16, s16, s16, s16, s16);

void espAttrSet(u16, u16);

extern s32 D_80114824_mstory5;
extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_80115430_mstory5;

extern f32 D_800CE17C_main[];
extern f32 D_800D5210_main;
extern f32 D_800CB890_main;
extern Vec D_8011473C_mstory5;
extern Vec D_80114748_mstory5;
extern Vec D_80114754_mstory5;

extern HmfModel *HmfModelData;

extern s32 D_801151B4_mstory5;

typedef struct MStory5Actor {
    /* 0x00 */ omObjData *obj;
    /* 0x04 */ void (*func)(omObjData *);
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
} MStory5Actor;
extern MStory5Actor D_801152C8_mstory5;

extern MStory5Actor D_801152E0_mstory5;

extern s32 D_80115258_mstory5[];
extern void (*D_801152CC_mstory5)(void);

extern s8 D_80114738_mstory5;
void SLSaveCommon(s32);

extern void (*D_8011523C_mstory5)(void);

extern void (*D_801152E4_mstory5)(void);

extern s32 D_80114734_mstory5;
void func_80105BDC_mstory5(omObjData *obj);
void func_80105CCC_mstory5(omObjData *obj);
void func_80105E34_mstory5(void);
void func_80105F5C_mstory5();
void func_801100AC_mstory5(void);
void func_8010842C_mstory5(void);

void func_801059A0_mstory5(void) {
    static void (*const funcs[])(void) = { func_801100AC_mstory5, func_8010842C_mstory5 };
    static const s32 flags[] = { 0x3A, 0x3C };
    omObjData *obj;
    s16 n;

    HmfSprInit(0x3C);
    omInitObjMan(0x1E, 0x1E);
    HuWinInit();
    omCameraInit(1);
    ScissorSet(0, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 35.0f, 80.0f, 8000.0f);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    obj = omAddObj(0x7FDA, 0, 0, -1, (void (*)(omObjData *))func_80105F5C_mstory5);
    omSetStatBit(obj, 0xA0);
    func_80105F5C_mstory5(obj);
    omAddObj(0, 0, 0, -1, func_80105BDC_mstory5);
    omAddObj(0, 0, 0, -1, func_80105CCC_mstory5);
    func_80105E34_mstory5();
    for (D_801151B4_mstory5 = 0; D_801151B4_mstory5 < 4; D_801151B4_mstory5++) {
        if (CheckControllerRead((s16)D_801151B4_mstory5) != 0) {
            break;
        }
    }
    if (D_801151B4_mstory5 >= 4) {
        D_801151B4_mstory5 = 0;
    }
    n = GwPlayer[0].coin;
    if (GwPlayer[0].coin >= 2) {
        n = 1;
    }
    funcs[n]();
    if (_CheckFlag(flags[n]) != 0) {
        D_80114734_mstory5 = 1;
    } else {
        _SetFlag(flags[n]);
    }
    WipeCreateIn(2, 0x10);
}

void func_80105BDC_mstory5(omObjData *obj) {
    s32 next = D_80114730_mstory5;

    switch (next) {
        case 0:
            HuAudSeqPlay(0x26);
            next++;
            break;
        case 1:
            next += WipeStatGet() == 0;
            break;
        case 2:
            if (D_80114734_mstory5 == 1) {
                if (D_800D5558_main[D_801151B4_mstory5] & 0x1000) {
                    next++;
                }
            }
            break;
        case 3:
            WipeCreateOut(2, 0x14);
            HuAudSeqFadeOut(0x1E);
            next++;
            break;
        case 4:
            if (WipeStatGet() == 0) {
                HuWinAllKill();
                SLSaveCommon(1);
                omOvlReturnEx(1);
            }
            break;
    }
    D_80114730_mstory5 = next;
}

void func_80105CCC_mstory5(omObjData *obj) {
    if (D_800D530C_main == 1) {
        if (D_80114738_mstory5 == 0) {
            WipeCreateOut(2, 20);
            HuAudSeqFadeOut(30);
            D_80114738_mstory5 = 1;
        } else if (WipeStatGet() == 0) {
            HuWinAllKill();
            SLSaveCommon(1);
            omOvlReturnEx(1);
        }
    }
}

void func_80105D4C_mstory5(void) {
    Hu3DMotionAttrChange(D_801151B2_mstory5, 4, 0);
    Hu3DMotionAttrChange(D_801151B2_mstory5, 1, 0);
    Hu3DMotionTimeSet((s32)D_801151B2_mstory5, 0.0f);
    HuAudFXPlay(0x216);
}

void func_80105DA0_mstory5(void) {
    Hu3DMotionAttrChange(D_801151B2_mstory5, 4, 4);
    Hu3DMotionAttrChange(D_801151B2_mstory5, 1, 0);
    Hu3DMotionTimeSet((s32)D_801151B2_mstory5, (f32)D_800CCF58_main[HmfModelData[D_801151B2_mstory5].unk02].unk02);
}

void func_80105E34_mstory5(void) {
    D_801151B8_mstory5 = InitEspriteSlot(espFileLoad(0x1D0012), 0, 0);
    espPosSet(D_801151B8_mstory5, 160, 120);
    espAttrSet(D_801151B8_mstory5, 0x4000);
    D_801151B2_mstory5 = ModelRead3(0x1D0014, 0x2B9);
    Hu3DModelPosSet(D_801151B2_mstory5, 591.7f, -81.0f, -1305.7f);
    Hu3DMotionAttrChange(D_801151B2_mstory5, 2, 0);
    Hu3DMotionAttrChange(D_801151B2_mstory5, 1, 1);
}

void func_80105EF4_mstory5(void) {
    Hu3DModelAttrChange(D_801151B2_mstory5, 4, 4);
    espDispOff(D_801151B8_mstory5);
}

void func_80105F28_mstory5(void) {
    Hu3DModelAttrChange(D_801151B2_mstory5, 4, 0);
    espDispOn(D_801151B8_mstory5);
}

void func_80105F5C_mstory5(void) {
    D_800CE17C_main[0] = D_8011473C_mstory5.x;
    D_800CE17C_main[1] = D_8011473C_mstory5.z;
    D_800CE17C_main[-1] = 0.0f;
    D_800CE17C_main[2] = 35.0f;
    D_800CE17C_main[3] = D_800D5210_main;
    D_800CE17C_main[4] = D_800CB890_main;
    Hu3DCamSetPositionOrientation(0, &D_8011473C_mstory5, &D_80114748_mstory5, &D_80114754_mstory5);
    Hu3DCamUpdateMtx(0);
}

void func_80105FDC_mstory5(void) {
    D_80114730_mstory5 = 3;
}

void func_80105FEC_mstory5(s32 arg0) {
    D_801151E4_mstory5 = arg0;
    D_80114760_mstory5 = 0;
    omAddPrcObj(func_80106028_mstory5, 0x1000, 0x800, 0);
}

const s32 D_801148C4_mstory5[] = { 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011 };
const s16 D_801148E0_mstory5[][2] = {
    { 57, 20 },
    { 129, 36 },
    { 200, 22 },
    { 215, 91 },
    { 150, 124 },
    { 81, 105 },
    { 12, 122 },
    { 0, 0 },
};
extern s16 D_801151C0_mstory5[];
extern s16 D_801151D0_mstory5[];
extern s16 D_801151E0_mstory5;
void func_801068D4_mstory5(void);
void espTPLvlSet(u16, s16);
void espScaleSet(u16, f32, f32);
void espColorSet(u16, s32, s32, s32);
void espAnimFrameSet(u16, s32, s32);
void espAnimTypeSet(u16, s32);

void func_80106028_mstory5(void) {
    void *data;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 angle;
    f32 alpha;

    D_801151C0_mstory5[0] = InitEspriteSlot(espFileLoad(0x1D0001), 0, 0);
    espPosSet(D_801151C0_mstory5[0], 0xA0, 0x78);
    espDispOff(D_801151C0_mstory5[0]);
    for (j = 0; j < 7; j++) {
        D_801151C0_mstory5[j + 1] = InitEspriteSlot(espFileLoad(D_801148C4_mstory5[j]), 0, 0);
        espPosSet(D_801151C0_mstory5[j + 1], D_801148E0_mstory5[j][0] + 0x30, D_801148E0_mstory5[j][1] + 0x30);
        espAttrSet(D_801151C0_mstory5[j + 1], 8);
        espDispOff(D_801151C0_mstory5[j + 1]);
    }
    data = DataRead(0x1D0002);
    for (j = 0; j < 8; j++) {
        D_801151D0_mstory5[j] = InitEspriteSlot(HuSprResRead(data), 0, 1);
        x = D_801148E0_mstory5[D_801151E4_mstory5][0] + 0x30;
        y = D_801148E0_mstory5[D_801151E4_mstory5][1] + 0x30;
        angle = j * 45.0f;
        x = x + cosdf(angle) * 32.0f;
        y = y - sindf(angle) * 32.0f;
        espPosSet(D_801151D0_mstory5[j], x, y);
        espAttrSet(D_801151D0_mstory5[j], 0x1000);
        espColorSet(D_801151D0_mstory5[j], 0xFF, 0xFF, 0xC0);
        espAttrSet(D_801151D0_mstory5[j], 8);
        espScaleSet(D_801151D0_mstory5[j], 1.5f, 1.5f);
        espTPLvlSet(D_801151D0_mstory5[j], 0xFF);
        espDispOff(D_801151D0_mstory5[j]);
    }
    HuMemMemoryFreePerm(data);
    D_801151E0_mstory5 = InitEspriteSlot(espFileLoad(0x1D0000), 0, 0);
    espPosSet(D_801151E0_mstory5, 0xA0, 0x78);
    espScaleSet(D_801151E0_mstory5, 40.0f, 30.0f);
    espAttrSet(D_801151E0_mstory5, 0);
    espDispOff(D_801151E0_mstory5);
    omPrcSetDestructor(0, func_801068D4_mstory5);
    espDispOn(D_801151E0_mstory5);
    espTPLvlSet(D_801151E0_mstory5, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(D_801151E0_mstory5, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(D_801151E0_mstory5, 0x100);
    for (j = 0; j < D_801151E4_mstory5; j++) {
        espDispOn(D_801151C0_mstory5[j + 1]);
    }
    func_80105EF4_mstory5();
    espDispOn(D_801151C0_mstory5[0]);
    HuPrcSleep(30);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(D_801151E0_mstory5, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(D_801151E0_mstory5);
    espTPLvlSet(D_801151C0_mstory5[D_801151E4_mstory5 + 1], 0);
    espDispOn(D_801151C0_mstory5[D_801151E4_mstory5 + 1]);
    for (k = 0, alpha = 0.0f; k < 20; k++) {
        alpha += 12.75f;
        espTPLvlSet(D_801151C0_mstory5[D_801151E4_mstory5 + 1], alpha);
        HuPrcVSleep();
    }
    espTPLvlSet(D_801151C0_mstory5[D_801151E4_mstory5 + 1], 0xFF);
    espScaleSet(D_801151C0_mstory5[D_801151E4_mstory5 + 1], 1.0f, 1.0f);
    HuAudFXPlay(0x131);
    for (j = 0; j < 8; j++) {
        espAnimFrameSet(D_801151D0_mstory5[j], 0, 0);
        espAnimTypeSet(D_801151D0_mstory5[j], 1);
        espDispOn(D_801151D0_mstory5[j]);
    }
    HuPrcSleep(20);
    for (j = 0; j < 8; j++) {
        espDispOff(D_801151D0_mstory5[j]);
    }
    if (D_801151E4_mstory5 != 6) {
        HuPrcSleep(60);
    } else {
        HuPrcSleep(40);
        espDispOn(D_801151E0_mstory5);
        espTPLvlSet(D_801151E0_mstory5, 0);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(D_801151E0_mstory5, j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espTPLvlSet(D_801151E0_mstory5, 0x100);
        HuPrcSleep(3);
        for (j = 0; j < 5; j++) {
            espTPLvlSet(D_801151E0_mstory5, 255.0f - j * 0.125f * 255.0f);
            HuPrcVSleep();
        }
        espDispOff(D_801151E0_mstory5);
        HuPrcSleep(80);
    }
    espDispOn(D_801151E0_mstory5);
    espTPLvlSet(D_801151E0_mstory5, 0);
    for (j = 0; j < 20; j++) {
        espTPLvlSet(D_801151E0_mstory5, j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espTPLvlSet(D_801151E0_mstory5, 0x100);
    espDispOff(D_801151C0_mstory5[D_801151E4_mstory5 + 1]);
    espDispOff(D_801151C0_mstory5[0]);
    func_80105F28_mstory5();
    HuPrcSleep(30);
    for (j = 0; j < D_801151E4_mstory5; j++) {
        espDispOff(D_801151C0_mstory5[j + 1]);
    }
    for (j = 0; j < 20; j++) {
        espTPLvlSet(D_801151E0_mstory5, 255.0f - j * 0.05f * 255.0f);
        HuPrcVSleep();
    }
    espDispOff(D_801151E0_mstory5);
    D_80114760_mstory5 = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

s32 func_801068C8_mstory5(void) {
    return D_80114760_mstory5;
}

void func_801068D4_mstory5(void) {
}

void func_801068DC_mstory5(void) {
}

void func_801068E4_mstory5(s16 model, s16 index, s16 motion) {
    MotionLinkWork *work;

    if (index >= 0) {
        if (motion == -1) {
            HmfAnimHide(HmfModelData[model].hmf);
        } else {
            HmfAnimShow(HmfModelData[model].hmf);
            work = &HmfAnimTbl[index];
            work->unk_00 = motion;
            work->unk_04 = 0;
            work->unk_0A = 0;
            work->unk_06 = 0;
            work->unk_02 = 0;
        }
    }
}

void func_801069B8_mstory5(void) {
    D_801151B0_mstory5 = HuWinStyledCreate(160, 194, 20);
    HuWinPadMaskSet(D_801151B0_mstory5, 1 << D_801151B4_mstory5);
    HuWinInsertMesSet(D_801151B0_mstory5, GwStory.unk1 + 0x1C00, 0);
}

void func_80106A20_mstory5(void) {
    HuWinMesClear(D_801151B0_mstory5);
    HuWinStyledOpen(D_801151B0_mstory5, 1);
}

void func_80106A50_mstory5(void) {
    HuWinStyledClose(D_801151B0_mstory5, 1);
}

void func_80106A74_mstory5(s32 mesNo) {
    HuWinMesSet(D_801151B0_mstory5, mesNo, -1, -1);
    while (HuWinStatGet(D_801151B0_mstory5) != 0) {
        HuPrcVSleep();
    }
}

void func_80106AC8_mstory5(s32 arg0) {
    HuWinMesSet(D_801151B0_mstory5, arg0, -1, -1);
}

void func_80106AF4_mstory5(void) {
    while ((s16)HuWinStatGet(D_801151B0_mstory5) != 0) {
        HuPrcVSleep();
    }
}

s32 func_80106B30_mstory5(s32 arg0) {
    return -(arg0 == GwStory.unk1);
}

void func_80106B48_mstory5(omObjData *arg0, Vec *arg1, s32 arg2) {
    func_80106B64_mstory5(arg0, arg1, arg2, 1);
}

void func_80106B64_mstory5(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;

    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest->x - start.x;
    diff.y = dest->y - start.y;
    diff.z = dest->z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        cur.y = t * step.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        if (obj->model[2] >= 0) {
            Hu3DModelPosSet(obj->model[2], cur.x, -5.0f, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest->x, -5.0f, dest->z);
    }
    HuPrcVSleep();
}

void func_80106D98_mstory5(omObjData *arg0, Vec *arg1, s32 arg2) {
    func_80106DB4_mstory5(arg0, arg1, arg2, 1);
}

void func_80106DB4_mstory5(omObjData *obj, Vec *dest, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    s16 model;
    f32 t;

    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest->x - start.x;
    diff.y = dest->y - start.y;
    diff.z = dest->z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    step.x = diff.x / t;
    step.y = diff.y / t;
    step.z = diff.z / t;
    for (t = 0.0f; t < frames; t += 1.0f) {
        cur.x = t * step.x + start.x;
        cur.y = t * step.y + start.y;
        cur.z = t * step.z + start.z;
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        if (obj->model[2] >= 0) {
            Hu3DModelPosSet(obj->model[2], cur.x, cur.y, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest->x, dest->y, dest->z);
    HuPrcVSleep();
}

void func_80106FC8_mstory5(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    func_80106B48_mstory5(arg0, &pos, arg4);
}

void func_80106FF4_mstory5(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    func_80106B64_mstory5(obj, &pos, arg4, arg5);
}

void func_80107024_mstory5(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    func_80106D98_mstory5(arg0, &pos, arg4);
}

void func_80107050_mstory5(omObjData *obj, f32 x, f32 y, f32 z, s32 arg4, s32 arg5) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    func_80106DB4_mstory5(obj, &pos, arg4, arg5);
}

void func_80107080_mstory5(omObjData *obj, Vec *rot, s32 frames) {
    s16 model = obj->model[1];
    Vec start;
    Vec diff;
    Vec cur;
    f32 t;
    f32 angle;

    start.x = HmfModelData[model].rot.x;
    start.y = HmfModelData[model].rot.y;
    start.z = HmfModelData[model].rot.z;
    diff.x = rot->x - start.x;
    diff.y = rot->y - start.y;
    diff.z = rot->z - start.z;
    for (t = 0.0f; t < frames; t += 1.0f) {
        angle = 90.0f / frames * t;
        cur.x = sindf(angle) * diff.x + start.x;
        cur.y = sindf(angle) * diff.y + start.y;
        cur.z = sindf(angle) * diff.z + start.z;
        Hu3DModelRotSet(model, cur.x, cur.y, cur.z);
        HuPrcVSleep();
    }
    Hu3DModelRotSet(model, rot->x, rot->y, rot->z);
    HuPrcVSleep();
}

void func_80107228_mstory5(omObjData *arg0, f32 x, f32 y, f32 z, s32 arg4) {
    Vec pos;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    func_80107080_mstory5(arg0, &pos, arg4);
}

void func_80107254_mstory5(s16 model) {
    HuPrcSleep(10);
    while (func_801072A0_mstory5(model) == 0) {
        HuPrcVSleep();
    }
}

s32 func_801072A0_mstory5(s16 model) {
    f32 frame = Hu3DMotionShiftTimeGet(model);
    s32 ret = 0;

    if (frame == -1.0f) {
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            ret = -1;
        }
    }
    return ret;
}

void func_8010734C_mstory5(omObjData *obj, f32 height, s32 time) {
    f32 dx;
    f32 dz;
    f32 t;
    s16 n;

    n = time;
    dx = height * sindf(HmfModelData[obj->model[1]].rot.y);
    dz = height * cosdf(HmfModelData[obj->model[1]].rot.y);
    for (t = 0.0f; t < n; t += 1.0f) {
        HmfModelData[obj->model[2]].pos.x = HmfModelData[obj->model[1]].pos.x += dx;
        HmfModelData[obj->model[2]].pos.z = HmfModelData[obj->model[1]].pos.z += dz;
        HuPrcVSleep();
    }
}

void func_801074E8_mstory5(omObjData *obj, f32 dx, f32 dy, f32 dz, s32 frames, s32 turn) {
    Vec start;
    Vec diff;
    Vec step;
    Vec cur;
    Vec accel;
    Vec dest;
    s16 model;
    f32 t;
    f32 sx;
    f32 sy;
    f32 sz;

    dest.x = dx;
    dest.y = dy;
    dest.z = dz;
    model = obj->model[1];
    start.x = HmfModelData[model].pos.x;
    start.y = HmfModelData[model].pos.y;
    start.z = HmfModelData[model].pos.z;
    diff.x = dest.x - start.x;
    diff.y = dest.y - start.y;
    diff.z = dest.z - start.z;
    if (turn != 0) {
        Hu3DModelRotSet(model, 0.0f, -(atan2df(diff.z, diff.x) - 90.0f), 0.0f);
    }
    t = frames;
    sx = diff.x / t;
    accel.x = sx / 90.0f;
    sy = diff.y / t;
    accel.y = sy / 90.0f;
    sz = diff.z / t;
    accel.z = sz / 90.0f;
    step.x = sx;
    step.y = sy;
    step.z = sz;
    cur.x = start.x;
    cur.y = start.y;
    cur.z = start.z;
    for (t = 0.0f; t < frames; t += 1.0f) {
        if (t < 50.0f) {
            cur.x += step.x;
            cur.y += step.y;
            cur.z += step.z;
        } else {
            step.x += accel.x;
            cur.x = step.x + cur.x;
            step.y += accel.y;
            cur.y = step.y + cur.y;
            step.z += accel.z;
            cur.z = step.z + cur.z;
        }
        if (cur.x <= dest.x) {
            cur.x = dest.x;
            cur.y = dest.y;
            cur.z = dest.z;
            Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
            if (obj->model[2] >= 0) {
                Hu3DModelPosSet(obj->model[2], cur.x, cur.y - 5.0f, cur.z);
            }
            break;
        }
        Hu3DModelPosSet(model, cur.x, cur.y, cur.z);
        if (obj->model[2] >= 0) {
            Hu3DModelPosSet(obj->model[2], cur.x, cur.y - 5.0f, cur.z);
        }
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, dest.x, dest.y, dest.z);
    if (obj->model[2] >= 0) {
        Hu3DModelPosSet(obj->model[2], dest.x, dest.y - 5.0f, dest.z);
    }
    HuPrcVSleep();
}

typedef struct PathSeg {
    f32 start;
    f32 end;
} PathSeg;
typedef struct PathInfo {
    s16 count;
    s16 flags;
    s32 unk4;
    Vec *pts;
    PathSeg *segs;
} PathInfo;
PathInfo *func_80107850_mstory5(Vec *pts, s16 flags) {
    PathInfo *info;
    Vec *a;
    Vec *b;
    PathSeg *seg;
    f32 total;
    f32 dist;
    f32 len;
    f32 end;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 count;
    s16 i;

    info = HuMemAllocTag(sizeof(PathInfo), 0x7918);
    info->flags = flags;
    info->pts = pts;
    a = pts;
    b = pts + 1;
    total = 0.0f;
    count = 0;
    while (b->x != 9999.0f || b->y != 9999.0f || b->z != 9999.0f) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
        count++;
        b++;
        a++;
    }
    if (flags & 1) {
        dx = pts->x - a->x;
        dy = pts->y - a->y;
        dz = pts->z - a->z;
        total += HuSqrtf(dx * dx + dy * dy + dz * dz);
    }
    count = count + 1;
    info->count = count;
    seg = HuMemAllocTag(count * sizeof(PathSeg), 0x7918);
    info->segs = seg;
    a = pts;
    b = pts + 1;
    dist = 0.0f;
    i = 0;
    while (i < count) {
        dx = b->x - a->x;
        dy = b->y - a->y;
        dz = b->z - a->z;
        if ((flags & 1) && i == count - 1) {
            dx = pts->x - a->x;
            dy = pts->y - a->y;
            dz = pts->z - a->z;
        }
        len = HuSqrtf(dx * dx + dy * dy + dz * dz);
        seg->start = dist / total;
        seg->end = end = (dist + len) / total;
        if (end > 1.0f) {
            seg->end = 1.0001f;
        }
        dist += len;
        i++;
        a++;
        b++;
        seg++;
    }
    return info;
}

void func_80107B54_mstory5(SplinePath *sp, f32 t, Vec *out) {
    f32 p[4];
    f32 k[4];
    f32(*tm)[2];
    Vec *pos;
    f32 *tp;
    s16 i;

    if (t >= 1.0f) {
        out->x = sp->pos[sp->n - 1].x;
        out->y = sp->pos[sp->n - 1].y;
        out->z = sp->pos[sp->n - 1].z;
        return;
    }
    tm = sp->time;
    for (i = 0; i < sp->n; i++, tm++) {
        if (t <= tm[0][0]) {
            break;
        }
    }
    i--;
    if (i < 0) {
        i = 0;
    }
    if (i >= sp->n - 1) {
        i--;
    }
    tm = sp->time;
    if (sp->flags & 1) {
        if (i == 0) {
            k[0] = -(1.0f - tm[sp->n - 1][0]);
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[sp->n - 1].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[0].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[0].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[sp->n - 1].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[0].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[0].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    } else {
        if (i == 0) {
            k[0] = -1.0f;
        } else {
            k[0] = tm[i - 1][0];
        }
        k[1] = tm[i][0];
        if (i >= sp->n - 1) {
            k[2] = tm[sp->n - 1][1];
        } else {
            k[2] = tm[i + 1][0];
        }
        if (i + 1 >= sp->n - 1) {
            k[3] = tm[sp->n - 1][1];
        } else {
            k[3] = tm[i + 2][0];
        }
        pos = sp->pos;
        if (i == 0) {
            p[0] = pos[0].x;
        } else {
            p[0] = pos[i - 1].x;
        }
        p[1] = pos[i].x;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].x;
        } else {
            p[2] = pos[i + 1].x;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].x;
        } else {
            p[3] = pos[i + 2].x;
        }
        out->x = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].y;
        } else {
            p[0] = pos[i - 1].y;
        }
        p[1] = pos[i].y;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].y;
        } else {
            p[2] = pos[i + 1].y;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].y;
        } else {
            p[3] = pos[i + 2].y;
        }
        out->y = HuCurveInterp(p, k, t);
        if (i == 0) {
            p[0] = pos[0].z;
        } else {
            p[0] = pos[i - 1].z;
        }
        p[1] = pos[i].z;
        if (i >= sp->n - 1) {
            p[2] = pos[sp->n - 1].z;
        } else {
            p[2] = pos[i + 1].z;
        }
        if (i + 1 >= sp->n - 1) {
            p[3] = pos[sp->n - 1].z;
        } else {
            p[3] = pos[i + 2].z;
        }
    }
    out->z = HuCurveInterp(p, k, t);
}

void func_801083FC_mstory5(UnkBufferHeader *arg0) {
    HuMemFree(arg0->unk_0C);
    HuMemFree(arg0);
}

extern s16 D_80115364_mstory5;
extern s16 D_80115368_mstory5;
void func_801085E0_mstory5();
void func_801097B8_mstory5();
void func_8010ABE4_mstory5();
void func_8010AF44_mstory5();
void func_8010B77C_mstory5();
void func_8010C4B8_mstory5();
void func_8010C85C_mstory5();
void func_8010CBE8_mstory5();
void func_8010E558_mstory5();
void func_8010E5D0_mstory5();
void func_8010DC78_mstory5();
void func_8010DB30_mstory5();
void func_8010F2BC_mstory5();

void func_8010842C_mstory5(void) {
    func_801069B8_mstory5();
    D_80115364_mstory5 = ModelRead3(9, 0x2B9);
    D_80115368_mstory5 = ModelRead3(0x83, 0x2B9);
    omAddPrcObj(func_801085E0_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_801097B8_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010ABE4_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010AF44_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010B77C_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010C4B8_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010C85C_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010CBE8_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010E558_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010E5D0_mstory5, 0x1002, 0x800, 0);
    omAddPrcObj(func_8010DC78_mstory5, 0x384, 0x800, 0);
    omAddPrcObj(func_8010DB30_mstory5, 0x1001, 0x800, 0);
    omAddPrcObj(func_8010F2BC_mstory5, 0x1001, 0x800, 0);
    HuPrcVSleep();
    Hu3DModelAttrChange(D_80115364_mstory5, 4, 4);
    Hu3DModelAttrChange(D_80115368_mstory5, 4, 4);
}

void func_801085D8_mstory5(void) {
}

extern s32 D_800A178C_main[][6];
extern const s32 D_8011496C_mstory5[];
extern const s32 D_8011498C_mstory5[];
extern const s32 D_801149AC_mstory5[];
extern const s32 D_801149CC_mstory5[];
extern const s32 D_801149EC_mstory5[];
extern s16 D_80115382_mstory5[4];
extern Vec D_801152F8_mstory5;
const Vec D_80114900_mstory5 = { -120.0f, 0.0f, 480.0f };
void func_80108A20_mstory5(void);

void func_801085E0_mstory5(void) {
    omObjData *obj;
    s16 chr;

    obj = omAddObj(0x14, 6, 0x10, -1, NULL);
    D_801151F0_mstory5[0].obj = obj;
    D_801151F0_mstory5[0].flags = 0;
    D_801151F0_mstory5[0].unk0C = 0;
    chr = GwStory.unk1;
    obj->model[1] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x2A9);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    if (GwStory.unk1 == 5) {
        Hu3DModelScaleSet(obj->model[2], 1.5f, 1.0f, 1.5f);
    }
    obj->model[3] = ModelRead3(0x1D000A, 0x2B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->model[4] = Hu3DModelLink(D_80115368_mstory5);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x9C));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x2F));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 1));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x21));
    MotionRead(obj, 5, D_8011496C_mstory5[chr]);
    MotionRead(obj, 6, D_8011498C_mstory5[chr]);
    MotionRead(obj, 7, D_801149AC_mstory5[chr]);
    MotionRead(obj, 8, HuCharDataIdGet(chr, 0x33));
    MotionRead(obj, 9, D_801149CC_mstory5[chr]);
    MotionRead(obj, 10, D_801149EC_mstory5[chr]);
    MotionRead(obj, 11, HuCharDataIdGet(chr, 0x72));
    MotionRead(obj, 12, HuCharDataIdGet(chr, 0x9B));
    D_80115382_mstory5[0] = HuCharTexAnimLoad(obj->model[1], 2, chr, HuCharDataIdGet(chr, 0xA4));
    D_80115382_mstory5[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xAA));
    D_80115382_mstory5[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA5));
    D_80115382_mstory5[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(chr, 0xA9));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115382_mstory5[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 120.0f, 0.0f);
    D_801152F8_mstory5 = D_80114900_mstory5;
    Hu3DModelPosSet(obj->model[1], D_801152F8_mstory5.x, D_801152F8_mstory5.y, D_801152F8_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_801152F8_mstory5.x, -5.0f, D_801152F8_mstory5.z);
    Hu3DModelPosSet(obj->model[4], D_801152F8_mstory5.x, D_801152F8_mstory5.y, D_801152F8_mstory5.z);
    omPrcSetDestructor(0, func_80108A20_mstory5);
    D_801151F4_mstory5 = func_801085D8_mstory5;
    while (TRUE) {
        ((void (*)(omObjData *))D_801151F4_mstory5)(obj);
        HuPrcVSleep();
    }
}

void func_80108A20_mstory5(void) {
}

const Vec D_8011490C_mstory5 = { 38.0f, 100.0f, 214.0f };

const Vec D_80114918_mstory5 = { 150.0f, 0.0f, 384.0f };

const Vec D_80114924_mstory5 = { 608.1f, -85.8f, -1390.3f };

const Vec D_80114930_mstory5 = { 800.0f, 0.0f, 380.0f };

const Vec D_8011493C_mstory5 = { -700.0f, 0.0f, 300.0f };

const Vec D_80114948_mstory5 = { -900.0f, 0.0f, 300.0f };

const Vec D_80114954_mstory5 = { 0.0f, 200.0f, 150.0f };

const Vec D_80114960_mstory5 = { 0.0f, 200.0f, 100.0f };

const s32 D_8011496C_mstory5[] = { 0x1D003E, 0x1D0048, 0x1D0052, 0x1D005B, 0x1D0065, 0x1D006E, 0x1D003E, 0x1D003E };

const s32 D_8011498C_mstory5[] = { 0x1D0040, 0x1D004B, 0x1D0054, 0x1D005D, 0x1D0067, 0x1D0070, 0x1D0040, 0x1D0040 };

const s32 D_801149AC_mstory5[] = { 0x1D0041, 0x1D004C, 0x1D0055, 0x1D005E, 0x1D0068, 0x1D0071, 0x1D0041, 0x1D0041 };

const s32 D_801149CC_mstory5[] = { 0x1D0043, 0x1D004E, 0x1D0057, 0x1D0060, 0x1D006A, 0x1D0073, 0x1D0043, 0x1D0043 };

const s32 D_801149EC_mstory5[] = { 0x1D003B, 0x1D0044, 0x1D004F, 0x1D0058, 0x1D0061, 0x1D006B, 0x1D003B, 0x1D003B };

MStory5Motion *Hu3DModelObjGroupGet(s16, char *);
void Hu3DModelHookSet(s16, s16, char *);
void Hu3DMotionTrackOff(s16, s32, char *, s32, s32);
void Hu3DMotionTrackOn(s16, s32, char *, s32, s32);
void func_80109790_mstory5(omObjData *obj);
void func_80109E70_mstory5(omObjData *obj);
void func_80109F48_mstory5(omObjData *obj);
void func_8010A0A8_mstory5(omObjData *obj);
void func_8010B320_mstory5(omObjData *obj);
void func_8010D484_mstory5(omObjData *obj);
void func_8010B5DC_mstory5(omObjData *obj);
void func_8010B9D4_mstory5(omObjData *obj);
void func_8010C6A4_mstory5(omObjData *obj);
void func_8010CA04_mstory5(omObjData *obj);
void func_8010EA34_mstory5(omObjData *obj);
void func_8010F14C_mstory5(s32, s32);
void func_8010F240_mstory5(s32);
void func_8010E538_mstory5(s32 arg0);
extern s16 D_80115386_mstory5[];

void func_80108A28_mstory5(omObjData *obj) {
    static const Vec D_80114A0C_mstory5 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80114A18_mstory5 = { 0.0f, 180.0f, 0.0f };
    static const Vec D_80114A24_mstory5 = { -100.0f, 0.0f, 350.0f };
    static const Vec D_80114A30_mstory5 = { -100.0f, 0.0f, 150.0f };
    static const Vec D_80114A3C_mstory5 = { 0.0f, 20.0f, 0.0f };
    static const Vec D_80114A48_mstory5 = { 0.0f, 0.0f, 0.0f };
    static const Vec D_80114A54_mstory5 = { 0.0f, -26.565f, 0.0f };
    static const Vec D_80114A60_mstory5 = { 0.0f, 45.0f, 0.0f };
    omObjData *obj0;
    omObjData *obj1;
    s16 model;
    s32 se;
    MStory5Motion *motion;
    s32 i;
    f32 scale;
    f32 frame;
    Vec pos;

    HuPrcSleep(20);
    obj0 = D_801151F0_mstory5[0].obj;
    obj0 = D_801151F0_mstory5[7].obj;
    obj1 = D_801151F0_mstory5[1].obj;
    model = obj->model[1];
    HuPrcSleep(50);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    func_80107228_mstory5(obj, 0.0f, 110.0f, 0.0f, 10);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[6]].unk02, 0, 10, 0);
    HuPrcSleep(10);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[3], model, "item_hook");
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    func_80107254_mstory5(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[5]].unk02, 0, 10, 0);
    func_80107254_mstory5(model);
    while (!(D_801151F0_mstory5[8].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(D_801151F0_mstory5[8].obj->model[1], 4, 4);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x45);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOff(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x47);
    motion = Hu3DModelObjGroupGet(model, "item_hook");
    for (i = 0; i < 10; i++) {
        scale = sindf(i * 18.0f) * 0.8 + 1.0;
        motion->scale.x = scale;
        motion->scale.y = scale;
        motion->scale.z = scale;
        motion->scale2.x = scale;
        motion->scale2.y = scale;
        motion->scale2.z = scale;
        HuPrcVSleep();
    }
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x47);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x46);
    Hu3DMotionTrackOn(model, HmfModelData[model].unk02, "item_hook", 0x1B, 0x45);
    func_80105FEC_mstory5(4);
    while (func_801068C8_mstory5() == 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4B : 0x5B3F);
    func_80106A50_mstory5();
    Hu3DMotionCopy(model, obj->motion[5]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionSpeedSet(model, 2.0f);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionCopy(model, obj->motion[6]);
    Hu3DMotionAttrChange(model, 4, 4);
    Hu3DMotionTimeSet(model, D_800CCF58_main[HmfModelData[model].unk02].unk02);
    do {
        frame = HmfModelData[model].unk40;
        HuPrcVSleep();
    } while (frame > 0.0f);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DModelAttrChange(obj->model[3], 0x4000, 0);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    HuAudSeqFadeOut(20);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    func_80107080_mstory5(obj, (Vec *)&D_80114A0C_mstory5, 10);
    HuAudSeqPlay(0x72);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    HuCharTexAnimStart(model, 2, GwStory.unk1, D_80115386_mstory5[0]);
    func_80107254_mstory5(model);
    se = CharFXPlay(0x262, GwStory.unk1);
    HuPrcSleep(30);
    func_80107080_mstory5(obj0, (Vec *)&D_80114A54_mstory5, 3);
    func_80106B48_mstory5(obj0, (Vec *)&D_80114A24_mstory5, 5);
    func_80107080_mstory5(obj0, (Vec *)&D_80114A3C_mstory5, 3);
    D_801151F0_mstory5[1].func = (void (*)(void))func_80109F48_mstory5;
    HuAudFXPlay(0x219);
    HuAudFXStop(se);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[4]].unk02, 0, 10, 0);
    HuCharTexAnimStart(model, 2, GwStory.unk1, D_80115386_mstory5[1]);
    func_80107080_mstory5(obj0, (Vec *)&D_80114A48_mstory5, 3);
    func_80106B64_mstory5(obj0, (Vec *)&D_80114A30_mstory5, 10, 0);
    func_80107254_mstory5(model);
    func_80107080_mstory5(obj, (Vec *)&D_80114A18_mstory5, 10);
    HuAudSeqPlay(0x26);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    HuCharTexAnimStart(model, 2, GwStory.unk1, D_80115386_mstory5[-2]);
    HuAudFXPlay(0x159);
    Hu3DMotionShiftSet(D_801151F0_mstory5[7].obj->model[1], HmfModelData[D_801151F0_mstory5[7].obj->motion[1]].unk02, 0, 10, 2);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4C : 0x5B40);
    func_80106A50_mstory5();
    Hu3DMotionShiftSet(D_801151F0_mstory5[7].obj->model[1], HmfModelData[D_801151F0_mstory5[7].obj->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    func_80107254_mstory5(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    D_801151F0_mstory5[3].func = (void (*)(void))func_8010B320_mstory5;
    func_80107228_mstory5(D_801151F0_mstory5[7].obj, 0.0f, 158.46f, 0.0f, 5);
    D_801151F0_mstory5[1].func = (void (*)(void))func_8010EA34_mstory5;
    D_801151F0_mstory5[7].func = (void (*)(void))func_8010E538_mstory5;
    D_801152E0_mstory5.func = (void (*)(void))func_80109790_mstory5;
    func_80106FF4_mstory5(obj1, 238.0f, 100.0f, 214.0f, 10, 0);
    while (!(D_801151F0_mstory5[3].flags & 8)) {
        HuPrcVSleep();
    }
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4D : 0x5B41);
    func_80106A50_mstory5();
    D_801151F0_mstory5[3].flags |= 1;
    while (!(D_801151F0_mstory5[3].flags & 4)) {
        HuPrcVSleep();
    }
    D_801152C8_mstory5.func = (void (*)(void))func_8010A0A8_mstory5;
    while (!(D_801151F0_mstory5[1].flags & 1)) {
        HuPrcVSleep();
    }
    D_801151F0_mstory5[4].func = (void (*)(void))func_8010B9D4_mstory5;
    while (!(D_801151F0_mstory5[4].flags & 2)) {
        HuPrcVSleep();
    }
    D_801152E0_mstory5.func = (void (*)(void))func_8010D484_mstory5;
    D_801151F0_mstory5[1].func = (void (*)(void))func_80109E70_mstory5;
    D_801151F0_mstory5[3].func = (void (*)(void))func_8010B5DC_mstory5;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 2);
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    func_8010F14C_mstory5(0, 0x1F);
    func_80107228_mstory5(obj, 0.0f, 90.0f, 0.0f, 20);
    func_80106FC8_mstory5(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    func_8010F240_mstory5(0);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    D_801151F0_mstory5[5].func = (void (*)(void))func_8010C6A4_mstory5;
    D_801151F0_mstory5[6].func = (void (*)(void))func_8010CA04_mstory5;
    HuPrcSleep(30);
    HuPrcSleep(40);
    HuAudFXPlay(0x2A0);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A57 : 0x5B4B);
    func_80106A50_mstory5();
    HuPrcSleep(30);
    D_801151F0_mstory5[0].flags |= 1;
    HuPrcSleep(50);
    func_80105FDC_mstory5();
    D_801151F0_mstory5[0].func = func_801085D8_mstory5;
}

void func_80109698_mstory5(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[9]].unk02, 0, 10, 0);
    func_80107254_mstory5(model);
    HuPrcSleep(80);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    D_801151F4_mstory5 = func_801085D8_mstory5;
}

void func_8010975C_mstory5(omObjData *arg0) {
    func_80107080_mstory5(arg0, &D_80114A88_mstory5, 10);
    D_801151F4_mstory5 = func_801085D8_mstory5;
}

void func_80109790_mstory5(omObjData *obj) {
    func_8010E3F0_mstory5(D_801151F0_mstory5[0].obj, D_801151F0_mstory5[3].obj);
}

const Vec D_80114A88_mstory5 = { 0.0f, 150.0f, 0.0f };

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_80115208_mstory5;
extern Vec D_80115304_mstory5;
extern const Vec D_8011490C_mstory5;
extern s32 D_80115370_mstory5[4];
extern s16 D_80115372_mstory5;
extern s16 D_80115380_mstory5;
s16 HuAnimDataRead(void *);
void HmfAnimFlagSet(s16, s32, s32);
void func_80109B28_mstory5(void);

const char D_80114A94_mstory5[] = "c204n_0_DEF";

void func_801097B8_mstory5(void) {
    omObjData *obj;
    void *data;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    D_80115208_mstory5.obj = obj;
    D_80115208_mstory5.unk8 = 0;
    D_80115208_mstory5.unkC = 0;
    obj->model[1] = ModelRead3(0xA0075, 0x2A9);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    MotionRead(obj, 0, 0xA0076);
    MotionRead(obj, 1, 0x1D0029);
    MotionRead(obj, 2, 0x1D002A);
    Hu3DMotionCopy(obj->model[1], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 30.0f, 390.0f, 0.0f);
    D_80115304_mstory5 = D_8011490C_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115304_mstory5.x, D_80115304_mstory5.y, D_80115304_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_80115304_mstory5.x, -5.0f, D_80115304_mstory5.z);
    data = DataRead(0xA007E);
    D_80115370_mstory5[0] = (s16)HmfAnimCreate(HmfModelData[obj->model[1]].hmf, data, 0, D_80114A94_mstory5);
    HuMemMemoryFreePerm(data);
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
    HmfAnimFlagSet(D_80115372_mstory5, 1, 0);
    HmfAnimBankSet(D_80115372_mstory5, 0);
    D_80115380_mstory5 = HmfAnimLink(HmfModelData[obj->model[1]].hmf, D_80115372_mstory5, 0, D_80114A94_mstory5);
    D_80115370_mstory5[0] = HmfAnimTbl[D_80115370_mstory5[0]].unk_00;
    data = DataRead(0xA0080);
    D_80115370_mstory5[1] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0083);
    D_80115370_mstory5[2] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    data = DataRead(0xA0085);
    D_80115370_mstory5[3] = HuAnimDataRead(data);
    HuMemMemoryFreePerm(data);
    func_801068E4_mstory5(obj->model[1], D_80115380_mstory5, D_80115372_mstory5);
    omPrcSetDestructor(0, func_80109B28_mstory5);
    D_80115208_mstory5.func = func_801085D8_mstory5;
    while (TRUE) {
        D_8011520C_mstory5(obj);
        HuPrcVSleep();
    }
}

void func_80109B28_mstory5(void) {
}

const Vec D_80114AA0_mstory5 = { -5.0f, 300.0f, 0.0f };

extern s16 D_80115376_mstory5;
void func_8010DE84_mstory5(omObjData *);
extern const Vec D_80114B0C_mstory5;
extern const Vec D_80114ADC_mstory5;
extern const Vec D_80114B00_mstory5;
extern const Vec D_80114AB8_mstory5;
extern const Vec D_80114B18_mstory5;
extern const Vec D_80114AD0_mstory5;
extern const Vec D_80114B24_mstory5;
extern const Vec D_80114AA0_mstory5;
extern const Vec D_80114AF4_mstory5;
extern const Vec D_80114AE8_mstory5;
void func_80109698_mstory5();
void func_8010D560_mstory5();
void func_8010975C_mstory5();
void func_80108A28_mstory5();
void func_801085D8_mstory5();
const Vec D_80114AAC_mstory5 = { 10.0f, 378.9f, 0.0f };

void func_80109B30_mstory5(omObjData *obj) {
    HuPrcSleep(40);
    HuPrcSleep(20);
    D_801151F0_mstory5[0].func = (void (*)(void))func_80109698_mstory5;
    D_801151F0_mstory5[7].func = (void (*)(void))func_8010D560_mstory5;
    func_80107080_mstory5(obj, &D_80114AAC_mstory5, 30);
    func_80106B48_mstory5(obj, &D_80114B0C_mstory5, 20);
    HuPrcSleep(30);
    func_80107080_mstory5(obj, &D_80114ADC_mstory5, 10);
    func_80106B48_mstory5(obj, &D_80114B00_mstory5, 15);
    D_801151F0_mstory5[0].func = (void (*)(void))func_8010975C_mstory5;
    func_80107080_mstory5(obj, &D_80114AB8_mstory5, 10);
    func_801068E4_mstory5(obj->model[1], D_80115380_mstory5, D_80115376_mstory5);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A49 : 0x5B3D);
    func_80106A50_mstory5();
    func_801068E4_mstory5(obj->model[1], D_80115380_mstory5, D_80115372_mstory5);
    func_80107228_mstory5(D_801151F0_mstory5[0].obj, 0.0f, 162.4744f, 0.0f, 10);
    func_80107080_mstory5(D_801151F0_mstory5[7].obj, &D_80114B18_mstory5, 10);
    func_80107080_mstory5(obj, &D_80114AD0_mstory5, 20);
    Hu3DMotionShiftSet(D_801151F0_mstory5[7].obj->model[1], HmfModelData[D_801151F0_mstory5[7].obj->motion[1]].unk02, 0, 10, 2);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4A : 0x5B3E);
    func_80106A50_mstory5();
    Hu3DMotionShiftSet(D_801151F0_mstory5[7].obj->model[1], HmfModelData[D_801151F0_mstory5[7].obj->motion[0]].unk02, 0, 10, 2);
    func_80107080_mstory5(D_801151F0_mstory5[7].obj, &D_80114B24_mstory5, 10);
    D_801151F0_mstory5[8].func = (void (*)(void))func_8010DE84_mstory5;
    func_80107080_mstory5(obj, &D_80114AA0_mstory5, 20);
    Hu3DMotionShiftSet(D_801151F0_mstory5[0].obj->model[1], HmfModelData[D_801151F0_mstory5[0].obj->motion[12]].unk02, 0, 10, 2);
    while (!(D_801151F0_mstory5[8].flags & 2)) {
        HuPrcVSleep();
    }
    D_801151F0_mstory5[0].func = (void (*)(void))func_80108A28_mstory5;
    HuPrcSleep(40);
    func_80107080_mstory5(obj, &D_80114AF4_mstory5, 50);
    func_80107080_mstory5(obj, &D_80114AE8_mstory5, 40);
    D_801151F0_mstory5[1].func = (void (*)(void))func_801085D8_mstory5;
}

void func_80109E70_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    func_80107228_mstory5(obj, 0.0f, 90.0f, 0.0f, 20);
    func_80106FC8_mstory5(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    D_8011520C_mstory5 = func_801085D8_mstory5;
}

extern s16 D_8011537A_mstory5;

void func_80109F48_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;
    Vec base;
    f32 y;
    s32 i;

    base.x = HmfModelData[model].pos.x;
    base.y = HmfModelData[model].pos.y;
    base.z = HmfModelData[model].pos.z;
    pos.y = HmfModelData[model].pos.y;
    for (i = 0; i < 12; i++) {
        pos.x = HmfModelData[model].pos.x;
        pos.z = HmfModelData[model].pos.z;
        y = sindf(i * 15.0f) * 80.0f;
        Hu3DModelPosSet(model, pos.x, y + pos.y, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(model, base.x, base.y, base.z);
    func_801068E4_mstory5(obj->model[1], D_80115380_mstory5, D_8011537A_mstory5);
    D_8011520C_mstory5 = func_801085D8_mstory5;
}

extern s16 D_80114770_mstory5;
extern const Vec D_80114B54_mstory5;
extern const Vec D_80114B60_mstory5;
extern const Vec D_80114B9C_mstory5;
extern const Vec D_80114BA8_mstory5;
extern const Vec D_80114BB4_mstory5;
extern const Vec D_80114BCC_mstory5;
extern const Vec D_80114BD8_mstory5;
extern const Vec D_80114BE4_mstory5;
extern const Vec D_80114BF0_mstory5;
extern s16 D_8011537E_mstory5;
void func_8010E1A0_mstory5();
void func_8010E6B4_mstory5();
void func_8010EBCC_mstory5(void);
void func_8010EDFC_mstory5();
void func_8010ABC4_mstory5(s32 arg0);
void func_8010E870_mstory5(omObjData *arg0);
void func_8010F02C_mstory5(void);
void func_8010F0B8_mstory5(void);
void func_8010D214_mstory5(void);
extern void (*D_801152E4_mstory5)(void);
extern void (*D_801152CC_mstory5)(void);

void func_8010A0A8_mstory5(omObjData *obj) {
    omObjData *obj1 = D_801151F0_mstory5[1].obj;
    omObjData *obj3 = D_801151F0_mstory5[3].obj;
    omObjData *obj7 = D_801151F0_mstory5[7].obj;
    omObjData *obj0 = D_801151F0_mstory5[0].obj;

    while (!(D_801151F0_mstory5[3].flags & 2)) {
        HuPrcVSleep();
    }
    func_80106B64_mstory5(D_801151F0_mstory5[1].obj, &D_80114BE4_mstory5, 15, 0);
    D_801151F0_mstory5[3].func = func_801085D8_mstory5;
    func_80107080_mstory5(D_801151F0_mstory5[3].obj, &D_80114B9C_mstory5, 10);
    func_80106FF4_mstory5(obj7, 0.0f, 200.0f, 150.0f, 15, 0);
    Hu3DMotionShiftSet(D_801151F0_mstory5[0].obj->model[1], HmfModelData[D_801151F0_mstory5[0].obj->motion[0]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(D_801151F0_mstory5[3].obj->model[1], HmfModelData[D_801151F0_mstory5[3].obj->motion[9]].unk02, 0, 30, 0);
    HuPrcSleep(10);
    Hu3DMotionShiftSet(D_801151F0_mstory5[1].obj->model[1], HmfModelData[D_801151F0_mstory5[1].obj->motion[2]].unk02, 0, 30, 2);
    func_80107254_mstory5(D_801151F0_mstory5[3].obj->model[1]);
    Hu3DMotionShiftSet(D_801151F0_mstory5[3].obj->model[1], HmfModelData[D_801151F0_mstory5[3].obj->motion[9]].unk02, 0, 30, 0);
    func_80107254_mstory5(D_801151F0_mstory5[3].obj->model[1]);
    Hu3DMotionShiftSet(D_801151F0_mstory5[3].obj->model[1], HmfModelData[D_801151F0_mstory5[3].obj->motion[0]].unk02, 0, 30, 2);
    Hu3DMotionShiftSet(D_801151F0_mstory5[1].obj->model[1], HmfModelData[D_801151F0_mstory5[1].obj->motion[0]].unk02, 0, 30, 2);
    D_801151F0_mstory5[1].func = func_801085D8_mstory5;
    func_80106B48_mstory5(D_801151F0_mstory5[1].obj, &D_80114BF0_mstory5, 8);
    func_80107080_mstory5(D_801151F0_mstory5[1].obj, &D_80114B60_mstory5, 10);
    func_80107080_mstory5(D_801151F0_mstory5[3].obj, &D_80114B54_mstory5, 5);
    D_801151F0_mstory5[7].func = func_801085D8_mstory5;
    D_801151F0_mstory5[0].func = func_801085D8_mstory5;
    func_80107080_mstory5(D_801151F0_mstory5[7].obj, &D_80114BA8_mstory5, 5);
    func_80107080_mstory5(D_801151F0_mstory5[0].obj, &D_80114BB4_mstory5, 5);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4E : 0x5B42);
    func_80106A50_mstory5();
    func_80106B48_mstory5(D_801151F0_mstory5[1].obj, &D_80114BE4_mstory5, 10);
    func_80107228_mstory5(D_801151F0_mstory5[7].obj, 15.0f, 20.0f, 0.0f, 5);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[1]].unk02, 0, 10, 2);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A4F : 0x5B43);
    func_80106A50_mstory5();
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[0]].unk02, 0, 10, 2);
    HuAudFXPlay(0x27C);
    func_80107228_mstory5(obj3, 0.0f, -110.0f, 0.0f, 5);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[4]].unk02, 0, 10, 0);
    func_80107254_mstory5(obj3->model[1]);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[5]].unk02, 0, 10, 2);
    func_801068E4_mstory5(obj1->model[1], D_80115380_mstory5, D_8011537E_mstory5);
    func_8010CFE4_mstory5();
    HuAudFXPlay(0x21C);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[4]].unk02, 0, 10, 2);
    HuPrcSleep(20);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A50 : 0x5B44);
    func_80106A50_mstory5();
    func_80107228_mstory5(obj7, 0.0f, 0.0f, 0.0f, 5);
    D_801151F0_mstory5[8].func = func_8010E1A0_mstory5;
    HuPrcSleep(50);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[12]].unk02, 0, 10, 0);
    func_80107254_mstory5(obj3->model[1]);
    Hu3DMotionShiftSet(obj3->model[1], HmfModelData[obj3->motion[0]].unk02, 0, 10, 2);
    D_801152E4_mstory5 = func_801085D8_mstory5;
    func_80107228_mstory5(obj0, 0.0f, 150.0f, 0.0f, 10);
    func_801068E4_mstory5(obj1->model[1], D_80115380_mstory5, D_80115372_mstory5);
    Hu3DMotionShiftSet(obj0->model[1], HmfModelData[obj0->motion[10]].unk02, 0, 10, 2);
    HuPrcSleep(100);
    func_80106B48_mstory5(D_801151F0_mstory5[1].obj, &D_80114BF0_mstory5, 8);
    func_80107080_mstory5(D_801151F0_mstory5[1].obj, &D_80114B60_mstory5, 10);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A51 : 0x5B45);
    func_80106A50_mstory5();
    Hu3DMotionShiftSet(obj0->model[1], HmfModelData[obj0->motion[0]].unk02, 0, 10, 2);
    Hu3DMotionShiftSet(D_801151F0_mstory5[3].obj->model[1], HmfModelData[D_801151F0_mstory5[3].obj->motion[1]].unk02, 0, 30, 2);
    D_801151F0_mstory5[3].func = func_8010E6B4_mstory5;
    D_801151F0_mstory5[7].func = (void (*)(void))func_8010E870_mstory5;
    HuPrcSleep(70);
    func_801068E4_mstory5(obj1->model[1], D_80115380_mstory5, D_80115376_mstory5);
    Hu3DMotionShiftSet(obj1->model[1], HmfModelData[obj1->motion[1]].unk02, 0, 10, 2);
    D_801151F0_mstory5[1].func = (void (*)(void))func_8010ABC4_mstory5;
    func_80106FF4_mstory5(obj1, 238.0f, 100.0f, 214.0f, 60, 0);
    D_801151F0_mstory5[1].func = func_801085D8_mstory5;
    D_801151F0_mstory5[8].flags |= 0x10;
    while (!(D_801151F0_mstory5[8].flags & 8)) {
        HuPrcVSleep();
    }
    func_80107228_mstory5(obj1, 0.0f, -140.0f, 0.0f, 10);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A52 : 0x5B46);
    func_80106A50_mstory5();
    func_80107080_mstory5(D_801151F0_mstory5[1].obj, &D_80114B60_mstory5, 10);
    HuPrcSleep(20);
    func_8010D214_mstory5();
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[0]].unk02, 0, 10, 2);
    D_80114770_mstory5 = 1;
    func_80106B48_mstory5(D_801151F0_mstory5[7].obj, &D_80114BCC_mstory5, 3);
    HuAudFXPlay(0x219);
    CharFXPlay(0x2AB, GwStory.unk1);
    HuAudFXPlayPlayer(0x2B3, 1);
    D_801152E4_mstory5 = func_8010EBCC_mstory5;
    D_801151F0_mstory5[3].func = func_8010EDFC_mstory5;
    D_80114770_mstory5 = 0;
    func_80106B64_mstory5(D_801151F0_mstory5[7].obj, &D_80114BD8_mstory5, 5, 0);
    D_801151F0_mstory5[1].func = (void (*)(void))func_80109F48_mstory5;
    HuPrcSleep(12);
    func_80107228_mstory5(D_801151F0_mstory5[1].obj, 0.0f, -135.0f, 0.0f, 10);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A53 : 0x5B47);
    func_80107080_mstory5(D_801151F0_mstory5[1].obj, &D_80114B60_mstory5, 10);
    func_8010CFE4_mstory5();
    HuAudFXPlay(0x21C);
    func_80107228_mstory5(obj7, 20.0f, 10.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj7->model[1], HmfModelData[obj7->motion[4]].unk02, 0, 10, 2);
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A54 : 0x5B48);
    func_80106A50_mstory5();
    CharFXPlay(0x274, GwStory.unk1);
    HuAudFXPlayPlayer(0x27C, 1);
    D_801152E4_mstory5 = func_8010F02C_mstory5;
    D_801151F0_mstory5[3].func = func_8010F0B8_mstory5;
    HuPrcSleep(10);
    HuPrcSleep(40);
    D_801151F0_mstory5[1].flags |= 1;
    D_801152CC_mstory5 = func_801085D8_mstory5;
}

void func_8010ABC4_mstory5(s32 arg0) {
    func_8010E3F0_mstory5(arg0, D_801151F0_mstory5[0].obj);
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_80115220_mstory5;
extern Vec D_80115310_mstory5;
extern const Vec D_80114918_mstory5;
void func_8010AE0C_mstory5();
void func_8010AE14_mstory5();

void func_8010ABE4_mstory5(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    D_80115220_mstory5.obj = obj;
    D_80115220_mstory5.unk8 = 0;
    D_80115220_mstory5.unkC = 0;
    if (func_80106B30_mstory5(0) == 0) {
        obj->model[1] = ModelRead3(0x200A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
        MotionRead(obj, 0, 0x20000);
        MotionRead(obj, 1, 0x1D003C);
        MotionRead(obj, 2, 0x1D003D);
    } else {
        obj->model[1] = ModelRead3(0x300A0, 0x2B9);
        obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
        MotionRead(obj, 0, 0x30000);
        MotionRead(obj, 1, 0x1D0046);
        MotionRead(obj, 2, 0x1D0047);
    }
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 340.0f, 0.0f);
    D_80115310_mstory5 = D_80114918_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115310_mstory5.x, D_80115310_mstory5.y, D_80115310_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_80115310_mstory5.x, -5.0f, D_80115310_mstory5.z);
    omPrcSetDestructor(0, func_8010AE0C_mstory5);
    D_80115220_mstory5.func = func_8010AE14_mstory5;
    while (1) {
        D_80115220_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010AE0C_mstory5(void) {
}

const Vec D_80114AB8_mstory5 = { 20.0f, 320.0f, 0.0f };
const Vec D_80114AC4_mstory5 = { 0.0f, 450.0f, 0.0f };

const Vec D_80114AD0_mstory5 = { 0.0f, 225.0f, 0.0f };

const Vec D_80114ADC_mstory5 = { 0.0f, 134.2f, 0.0f };

const Vec D_80114AE8_mstory5 = { 0.0f, 320.0f, 0.0f };

const Vec D_80114AF4_mstory5 = { -30.0f, 260.0f, 0.0f };

const Vec D_80114B00_mstory5 = { 238.0f, 100.0f, 214.0f };

const Vec D_80114B0C_mstory5 = { 88.0f, 100.0f, 360.0f };

const Vec D_80114B18_mstory5 = { 30.0f, -20.0f, 0.0f };

const Vec D_80114B24_mstory5 = { 0.0f, 0.0f, 0.0f };
const Vec D_80114B30_mstory5 = { 0.0f, 158.73f, 0.0f };
const Vec D_80114B3C_mstory5 = { 0.0f, 167.01f, 0.0f };
const Vec D_80114B48_mstory5 = { 0.0f, 158.46f, 0.0f };

const Vec D_80114B54_mstory5 = { 0.0f, -70.43f, 0.0f };

const Vec D_80114B60_mstory5 = { 0.0f, -77.13f, 0.0f };
const Vec D_80114B6C_mstory5 = { 0.0f, -135.0f, 0.0f };
const Vec D_80114B78_mstory5 = { 0.0f, 162.4f, 0.0f };
const Vec D_80114B84_mstory5 = { 0.0f, -147.34f, 0.0f };
const Vec D_80114B90_mstory5 = { 0.0f, 306.61f, 0.0f };

const Vec D_80114B9C_mstory5 = { 0.0f, 90.0f, 0.0f };

const Vec D_80114BA8_mstory5 = { 0.0f, 50.19f, 0.0f };

const Vec D_80114BB4_mstory5 = { 0.0f, 100.78f, 0.0f };
const Vec D_80114BC0_mstory5 = { 150.0f, 0.0f, 384.0f };

const Vec D_80114BCC_mstory5 = { 0.0f, 200.0f, 300.0f };

const Vec D_80114BD8_mstory5 = { 0.0f, 200.0f, 150.0f };

const Vec D_80114BE4_mstory5 = { 300.0f, 25.0f, 400.0f };

const Vec D_80114BF0_mstory5 = { 300.0f, 125.0f, 400.0f };
const Vec D_80114BFC_mstory5 = { 238.0f, 100.0f, 214.0f };

const Vec D_80114C08_mstory5 = { 200.0f, 0.0f, 1200.0f };
void func_80109B30_mstory5();

void func_8010AE14_mstory5(omObjData *obj) {
    HuPrcSleep(10);
    if (func_80106B30_mstory5(0) == 0) {
        CharFXPlay(0x26B, 0);
    } else {
        CharFXPlay(0x26B, 1);
    }
    HuPrcSleep(20);
    D_8011520C_mstory5 = func_80109B30_mstory5;
    HuPrcSleep(70);
    if (func_80106B30_mstory5(0) == 0) {
        CharFXPlay(0x286, 0);
    } else {
        CharFXPlay(0x286, 1);
    }
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    func_8010F14C_mstory5(2, 40);
    func_80106B48_mstory5(obj, (Vec *)&D_80114C08_mstory5, 40);
    func_8010F240_mstory5(2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    D_801151F0_mstory5[2].func = func_801085D8_mstory5;
}

extern Vec D_8011531C_mstory5;
extern const Vec D_80114924_mstory5;
extern s16 D_8011538A_mstory5[4];
void func_8010B318_mstory5();

void func_8010AF44_mstory5(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 0x10, -1, NULL);
    D_80115238_mstory5.obj = obj;
    D_80115238_mstory5.unk8 = 0;
    D_80115238_mstory5.unkC = 0;
    obj->model[1] = ModelRead3(0x90000, 0x2A9);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    obj->model[3] = Hu3DModelLink(D_80115368_mstory5);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    MotionRead(obj, 0, 0x90004);
    MotionRead(obj, 1, HuCharDataIdGet(7, 1));
    MotionRead(obj, 2, HuCharDataIdGet(7, 2));
    MotionRead(obj, 3, 0x9000C);
    MotionRead(obj, 4, 0x1D0079);
    MotionRead(obj, 5, 0x1D007B);
    MotionRead(obj, 6, 0x1D007C);
    MotionRead(obj, 7, HuCharDataIdGet(7, 0x7A));
    MotionRead(obj, 8, 0x70003);
    MotionRead(obj, 9, 0x1D0078);
    MotionRead(obj, 10, HuCharDataIdGet(7, 0x13));
    MotionRead(obj, 11, HuCharDataIdGet(7, 0x72));
    MotionRead(obj, 12, HuCharDataIdGet(7, 0x32));
    MotionRead(obj, 13, HuCharDataIdGet(7, 0x33));
    MotionRead(obj, 14, HuCharDataIdGet(7, 0x21));
    D_8011538A_mstory5[0] = HuCharTexAnimLoad(obj->model[1], 2, 7, HuCharDataIdGet(7, 0xA4));
    D_8011538A_mstory5[1] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xAA));
    D_8011538A_mstory5[2] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xA5));
    D_8011538A_mstory5[3] = ((s16(*)(s32))HuSprAnimDataLoad)(HuCharDataIdGet(7, 0xA6));
    Hu3DModelDynamicFree(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, 7, D_8011538A_mstory5[0]);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    D_8011531C_mstory5 = D_80114924_mstory5;
    Hu3DModelPosSet(obj->model[1], D_8011531C_mstory5.x, D_8011531C_mstory5.y, D_8011531C_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_8011531C_mstory5.x, -5.0f, D_8011531C_mstory5.z);
    omPrcSetDestructor(0, func_8010B318_mstory5);
    D_80115238_mstory5.func = func_801085D8_mstory5;
    while (TRUE) {
        ((void (*)(omObjData *))D_80115238_mstory5.func)(obj);
        HuPrcVSleep();
    }
}

void func_8010B318_mstory5(void) {
}

void func_8010B320_mstory5(omObjData *obj) {
    s16 model = obj->model[1];

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    func_80105D4C_mstory5();
    HuPrcSleep(15);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[3]].unk02, 0, 10, 0);
    while (!(D_801151F0_mstory5[1].flags & 2)) {
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    HuAudFXVolSet(HuAudFXPlay(0x297), 0x5A);
    func_80107254_mstory5(model);
    D_801151F0_mstory5[3].flags |= 8;
    while (!(D_801151F0_mstory5[3].flags & 1)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
    func_8010F14C_mstory5(3, 40);
    HuAudFXVolSet(D_801151F0_mstory5[3].unk14, 0x40);
    D_801152E4_mstory5 = func_8010F41C_mstory5;
    func_801074E8_mstory5(obj, 150.0f, 0.0f, 384.0f, 180, 1);
    func_8010F240_mstory5(3);
    func_801068E4_mstory5(D_801151F0_mstory5[1].obj->model[1], D_80115380_mstory5, D_80115372_mstory5);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[10]].unk02, 0, 30, 2);
    D_801151F0_mstory5[3].flags |= 4;
    HuPrcSleep(60);
    func_801068E4_mstory5(D_801151F0_mstory5[1].obj->model[1], D_80115380_mstory5, D_80115372_mstory5);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    D_801151F0_mstory5[3].flags |= 2;
    D_801151F0_mstory5[3].func = func_801085D8_mstory5;
}

void func_8010B5DC_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    func_8010F14C_mstory5(3, 31);
    func_80107228_mstory5(obj, 0.0f, 90.0f, 0.0f, 20);
    func_80106FC8_mstory5(obj, pos.x + 1000.0f, pos.y, pos.z, 30);
    func_8010F240_mstory5(3);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    D_8011523C_mstory5 = func_801085D8_mstory5;
}

void func_8010B6F8_mstory5(omObjData *obj) {
    s16 model = obj->model[1];

    func_80107254_mstory5(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    D_8011523C_mstory5 = func_801085D8_mstory5;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_80115250_mstory5;
extern Vec D_80115328_mstory5;
extern const Vec D_80114930_mstory5;
void func_8010B9CC_mstory5();

void func_8010B77C_mstory5(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 0x10, 8, -1, NULL);
    D_80115250_mstory5.obj = obj;
    D_80115250_mstory5.unk8 = 0;
    D_80115250_mstory5.unkC = 0;
    obj->model[1] = ModelRead3(0xA002F, 0x2B9);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    Hu3DModelScaleSet(obj->model[2], 3.0f, 1.0f, 3.0f);
    obj->model[3] = ModelRead3(0x1D0027, 0x2B9);
    MotionRead(obj, 0, 0xA0030);
    MotionRead(obj, 1, 0xA0035);
    MotionRead(obj, 2, 0xA0032);
    MotionRead(obj, 3, 0x1D0031);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[3], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    D_80115328_mstory5 = D_80114930_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115328_mstory5.x, D_80115328_mstory5.y, D_80115328_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_80115328_mstory5.x, -5.0f, D_80115328_mstory5.z);
    omPrcSetDestructor(0, func_8010B9CC_mstory5);
    D_80115250_mstory5.func = func_801085D8_mstory5;
    while (1) {
        D_80115250_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010B9CC_mstory5(void) {
}

void func_8010D594_mstory5();
void func_8010D7D8_mstory5();
void func_8010E648_mstory5();
void func_8010B6F8_mstory5();

#define M5MOT(o, m, t, l) Hu3DMotionShiftSet((o)->model[1], HmfModelData[(o)->motion[m]].unk02, 0, t, l)

void func_8010B9D4_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    omObjData *obj3 = D_801151F0_mstory5[3].obj;
    omObjData *obj7 = D_801151F0_mstory5[7].obj;
    omObjData *obj0 = D_801151F0_mstory5[0].obj;
    omObjData *obj1 = D_801151F0_mstory5[1].obj;
    Vec rot;
    Vec pos;
    Vec vel;
    f32 scale;
    f32 scale2;
    f32 t;

    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    func_8010D214_mstory5();
    HuAudSeqPlay(0x21);
    HuAudFXPlay(0x29D);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A55 : 0x5B49);
    func_80106A50_mstory5();
    D_801151F0_mstory5[7].func = func_8010D594_mstory5;
    M5MOT(obj3, 0, 10, 2);
    HuPrcSleep(40);
    func_80107228_mstory5(obj3, 0.0f, -90.0f, 0.0f, 10);
    M5MOT(obj3, 1, 10, 2);
    func_8010F14C_mstory5(3, 0x1F);
    func_80106FC8_mstory5(obj3, HmfModelData[obj3->model[1]].pos.x - 50.0f, HmfModelData[obj3->model[1]].pos.y, HmfModelData[obj3->model[1]].pos.z, 10);
    func_8010F240_mstory5(3);
    M5MOT(obj3, 0, 10, 2);
    while (!(D_801151F0_mstory5[7].flags & 1)) {
        HuPrcVSleep();
    }
    func_80106FC8_mstory5(obj, 300.0f, 0.0f, 380.0f, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 0);
    func_80107254_mstory5(model);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    func_801068E4_mstory5(obj->model[1], D_80115380_mstory5, D_8011537A_mstory5);
    func_80107228_mstory5(obj3, 0.0f, 90.0f, 0.0f, 10);
    M5MOT(obj3, 7, 10, 0);
    HuAudFXPlay(0x2B3);
    func_80107254_mstory5(obj3->model[1]);
    M5MOT(obj3, 0, 10, 2);
    M5MOT(obj3, 8, 10, 0);
    HuPrcSleep(3);
    Hu3DMotionAttrChange(obj3->model[1], 1, 1);
    HuPrcSleep(10);
    Hu3DMotionAttrChange(obj3->model[1], 1, 0);
    HuPrcSleep(6);
    HuAudFXPlay(0x21D);
    D_801152CC_mstory5 = func_8010E648_mstory5;
    D_801151F0_mstory5[3].func = func_8010B6F8_mstory5;
    Hu3DMotionTimeSet(obj0->model[4], 0.0f);
    Hu3DModelPosSet(obj0->model[4], 180.0f, 0.0f, 480.0f);
    Hu3DModelAttrChange(obj0->model[4], 4, 0);
    D_801151F0_mstory5[1].func = (void (*)(void))func_80109F48_mstory5;
    M5MOT(obj7, 5, 10, 2);
    D_801151F0_mstory5[7].func = func_8010D7D8_mstory5;
    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    rot.x = HmfModelData[model].rot.x;
    rot.y = HmfModelData[model].rot.y;
    rot.z = HmfModelData[model].rot.z;
    scale = 1.0f;
    scale2 = 3.0f;
    vel.x = -111.666664f;
    vel.y = 66.666664f;
    vel.z = -100.0f;
    t = 0.0f;
    while (TRUE) {
        pos.x += vel.x;
        pos.y += vel.y;
        pos.z += vel.z;
        vel.x *= 0.85f;
        vel.y *= 0.85f;
        vel.z *= 0.85f;
        Hu3DModelPosSet(model, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(obj->model[2], pos.x, 0.0f, pos.z);
        rot.z += 2.25f;
        Hu3DModelRotSet(model, rot.x, rot.y, rot.z);
        Hu3DModelScaleSet(model, scale, scale, scale);
        scale = vel.z / -100.0f;
        Hu3DModelScaleSet(obj->model[2], scale2, 1.0f, scale2);
        scale2 -= 0.5f;
        if (scale2 < 0.0f) {
            scale2 = 0.0f;
        }
        if (t >= 20.0f) {
            break;
        }
        t += 1.0f;
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(model, 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    Hu3DModelPosSet(obj->model[3], HmfModelData[model].pos.x, HmfModelData[model].pos.y, HmfModelData[model].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    HuAudFXPlay(0x21E);
    while (!(D_801151F0_mstory5[4].flags & 0x10)) {
        HuPrcVSleep();
    }
    HuPrcSleep(35);
    D_801151F0_mstory5[7].flags |= 2;
    HuPrcSleep(50);
    func_80107228_mstory5(obj3, 0.0f, 0.0f, 0.0f, 10);
    HuCharTexAnimStart(obj3->model[1], 2, 7, D_80115386_mstory5[4]);
    M5MOT(obj3, 4, 10, 0);
    func_80107254_mstory5(obj3->model[1]);
    HuAudFXPlay(0x27C);
    M5MOT(obj3, 5, 10, 2);
    HuPrcSleep(20);
    func_80107228_mstory5(obj3, 0.0f, -90.0f, 0.0f, 20);
    HuPrcSleep(10);
    func_80107228_mstory5(obj1, 0.0f, -30.0f, 0.0f, 10);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A58 : 0x5B4C);
    func_80106A50_mstory5();
    func_80107228_mstory5(obj1, 0.0f, 0.0f, 0.0f, 10);
    HuPrcSleep(60);
    func_80107228_mstory5(obj7, 0.0f, 20.0f, 0.0f, 10);
    M5MOT(D_801151F0_mstory5[7].obj, 2, 10, 2);
    func_80106A20_mstory5();
    func_80106A74_mstory5(func_80106B30_mstory5(0) == 0 ? 0x5A59 : 0x5B4D);
    func_80106A50_mstory5();
    M5MOT(obj7, 5, 10, 2);
    HuCharTexAnimStart(obj3->model[1], 2, 7, D_80115386_mstory5[2]);
    func_80107228_mstory5(obj3, 0.0f, 0.0f, 0.0f, 10);
    M5MOT(obj3, 13, 10, 0);
    func_80107254_mstory5(obj3->model[1]);
    M5MOT(obj3, 0, 10, 2);
    func_80107228_mstory5(obj3, 0.0f, 90.0f, 0.0f, 10);
    D_801151F0_mstory5[4].flags |= 2;
    D_801151F0_mstory5[4].func = func_801085D8_mstory5;
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_80115268_mstory5;
extern Vec D_80115334_mstory5;
extern const Vec D_8011493C_mstory5;
void func_8010C69C_mstory5();

void func_8010C4B8_mstory5(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    D_80115268_mstory5.obj = obj;
    D_80115268_mstory5.unk8 = 0;
    D_80115268_mstory5.unkC = 0;
    obj->model[1] = ModelRead3(0xA00EE, 0x2B9);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    MotionRead(obj, 0, 0xA00EF);
    MotionRead(obj, 1, 0xA00F1);
    MotionRead(obj, 2, 0xA00F0);
    Hu3DMotionCopy(obj->model[1], obj->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    D_80115334_mstory5 = D_8011493C_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115334_mstory5.x, D_80115334_mstory5.y, D_80115334_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_80115334_mstory5.x, -5.0f, D_80115334_mstory5.z);
    omPrcSetDestructor(0, func_8010C69C_mstory5);
    D_80115268_mstory5.func = func_801085D8_mstory5;
    while (1) {
        D_80115268_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010C69C_mstory5(void) {
}

void func_8010C6A4_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[1]].unk02, 0, 10, 2);
    func_80106FC8_mstory5(obj, 100.0f, pos.y, pos.z, 30);
    Hu3DMotionShiftSet(model, HmfModelData[obj->motion[0]].unk02, 0, 10, 2);
    func_80107228_mstory5(obj, 0.0f, 210.0f, 0.0f, 10);
    while (!(D_801151F0_mstory5[0].flags & 1)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[obj->motion[2]].unk02, 0, 10, 2);
        func_80107254_mstory5(model);
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} D_80115280_mstory5;
extern Vec D_80115340_mstory5;
extern const Vec D_80114948_mstory5;
void func_8010CBE0_mstory5();

void func_8010C85C_mstory5(void) {
    omObjData *obj;
    omObjData *temp_s0;

    obj = omAddObj(0x14, 4, 8, -1, NULL);
    D_80115280_mstory5.obj = obj;
    D_80115280_mstory5.unk8 = 0;
    D_80115280_mstory5.unkC = 0;
    temp_s0 = (&D_80115280_mstory5)[-1].obj;
    obj->model[1] = Hu3DModelLink(temp_s0->model[1]);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    Hu3DMotionCopy(obj->model[1], temp_s0->motion[1]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 90.0f, 0.0f);
    D_80115340_mstory5 = D_80114948_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115340_mstory5.x, D_80115340_mstory5.y, D_80115340_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_80115340_mstory5.x, -5.0f, D_80115340_mstory5.z);
    omPrcSetDestructor(0, func_8010CBE0_mstory5);
    D_80115280_mstory5.func = func_801085D8_mstory5;
    while (1) {
        D_80115280_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010CA04_mstory5(omObjData *obj) {
    s16 model = obj->model[1];
    omObjData *other = D_801151F0_mstory5[5].obj;
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    Hu3DModelAttrChange(model, 4, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[1]].unk02, 0, 10, 2);
    func_80106FC8_mstory5(obj, -100.0f, pos.y, pos.z, 30);
    Hu3DMotionShiftSet(model, HmfModelData[other->motion[0]].unk02, 0, 10, 2);
    func_80107228_mstory5(obj, 0.0f, 200.0f, 0.0f, 10);
    while (!(D_801151F0_mstory5[0].flags & 1)) {
        HuPrcVSleep();
    }
    while (TRUE) {
        Hu3DMotionShiftSet(model, HmfModelData[other->motion[2]].unk02, 0, 10, 2);
        func_80107254_mstory5(model);
    }
}

void func_8010CBE0_mstory5(void) {
}

extern Vec D_8011534C_mstory5;
extern const Vec D_80114954_mstory5;
extern s32 D_80114774_mstory5;
void func_8010D47C_mstory5();
void Hu3DModelObjReplace(s16, char *, s16, char *);

void func_8010CBE8_mstory5(void) {
    omObjData *obj;

    obj = omAddObj(0x14, 10, 8, -1, NULL);
    D_80115298_mstory5[0].obj = obj;
    D_80115298_mstory5[0].unk8 = 0;
    D_80115298_mstory5[0].unkC = 0;
    obj->model[1] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelScaleSet(obj->model[1], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[1]);
    MotionRead(obj, 0, 0xA0123);
    MotionRead(obj, 1, 0xA0125);
    MotionRead(obj, 2, 0xA012E);
    MotionRead(obj, 3, 0xA0127);
    MotionRead(obj, 4, 0xA0126);
    MotionRead(obj, 5, 0xA012A);
    obj->model[2] = Hu3DModelLink(D_80115364_mstory5);
    Hu3DModelScaleSet(obj->model[2], 2.0f, 1.0f, 2.0f);
    obj->model[3] = ModelRead3(0x1D002E, 0x6B9);
    obj->model[4] = ModelRead3(0x1D002E, 0x6B9);
    Hu3DModelAttrChange(obj->model[3], 4, 4);
    Hu3DModelAttrChange(obj->model[4], 4, 4);
    obj->model[5] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelAttrChange(obj->model[5], 4, 4);
    Hu3DModelScaleSet(obj->model[5], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[5]);
    Hu3DModelObjReplace(obj->model[3], "c208nk0-r_eye", obj->model[5], "r_eye");
    Hu3DModelObjReplace(obj->model[4], "c208nk0-r_eye", obj->model[5], "l_eye");
    obj->model[6] = ModelRead3(0x1D002F, 0x6B9);
    obj->model[7] = ModelRead3(0x1D002F, 0x6B9);
    Hu3DModelAttrChange(obj->model[6], 4, 4);
    Hu3DModelAttrChange(obj->model[7], 4, 4);
    obj->model[8] = ModelRead3(0xA0122, 0x2A9);
    Hu3DModelAttrChange(obj->model[8], 4, 4);
    Hu3DModelScaleSet(obj->model[8], 2.0f, 2.0f, 2.0f);
    HuAuraCreateDefault(obj->model[8]);
    Hu3DModelObjReplace(obj->model[6], "c208nk1-r_eye", obj->model[8], "r_eye");
    Hu3DModelObjReplace(obj->model[7], "c208nk1-r_eye", obj->model[8], "l_eye");
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 30.0f, 0.0f);
    D_8011534C_mstory5 = D_80114954_mstory5;
    Hu3DModelPosSet(obj->model[1], D_8011534C_mstory5.x, D_8011534C_mstory5.y, D_8011534C_mstory5.z);
    Hu3DModelPosSet(obj->model[2], D_8011534C_mstory5.x, -5.0f, D_8011534C_mstory5.z);
    omPrcSetDestructor(0, func_8010D47C_mstory5);
    D_80115298_mstory5[0].func = func_801085D8_mstory5;
    D_80114774_mstory5 = 1;
    while (TRUE) {
        D_80115298_mstory5[0].func(obj);
        HuPrcVSleep();
    }
}

void func_8010CFE4_mstory5(void) {
    omObjData *obj = D_80115298_mstory5[0].obj;
    s16 m[2];

    m[0] = obj->model[1];
    m[1] = obj->model[5];
    Hu3DModelAttrChange(m[0], 4, 4);
    Hu3DModelAttrChange(m[1], 4, 0);
    HmfModelData[m[1]].pos.x = HmfModelData[m[0]].pos.x;
    HmfModelData[m[1]].pos.y = HmfModelData[m[0]].pos.y;
    HmfModelData[m[1]].pos.z = HmfModelData[m[0]].pos.z;
    HmfModelData[m[1]].rot.x = HmfModelData[m[0]].rot.x;
    HmfModelData[m[1]].rot.y = HmfModelData[m[0]].rot.y;
    HmfModelData[m[1]].rot.z = HmfModelData[m[0]].rot.z;
    HmfModelData[m[1]].scale.x = HmfModelData[m[0]].scale.x;
    HmfModelData[m[1]].scale.y = HmfModelData[m[0]].scale.y;
    HmfModelData[m[1]].scale.z = HmfModelData[m[0]].scale.z;
    obj->model[1] = m[1];
    obj->model[5] = m[0];
}

void func_8010D214_mstory5(void) {
    func_8010CFE4_mstory5();
}

void func_8010D230_mstory5(void) {
    omObjData *obj = D_80115298_mstory5[0].obj;
    s16 m[2];

    m[0] = obj->model[1];
    m[1] = obj->model[8];
    Hu3DModelAttrChange(m[0], 4, 4);
    Hu3DModelAttrChange(m[1], 4, 0);
    HmfModelData[m[1]].pos.x = HmfModelData[m[0]].pos.x;
    HmfModelData[m[1]].pos.y = HmfModelData[m[0]].pos.y;
    HmfModelData[m[1]].pos.z = HmfModelData[m[0]].pos.z;
    HmfModelData[m[1]].rot.x = HmfModelData[m[0]].rot.x;
    HmfModelData[m[1]].rot.y = HmfModelData[m[0]].rot.y;
    HmfModelData[m[1]].rot.z = HmfModelData[m[0]].rot.z;
    HmfModelData[m[1]].scale.x = HmfModelData[m[0]].scale.x;
    HmfModelData[m[1]].scale.y = HmfModelData[m[0]].scale.y;
    HmfModelData[m[1]].scale.z = HmfModelData[m[0]].scale.z;
    obj->model[1] = m[1];
    obj->model[8] = m[0];
}

void func_8010D460_mstory5(void) {
    func_8010D230_mstory5();
}

void func_8010D47C_mstory5(void) {
}

void func_8010D484_mstory5(omObjData *obj) {
    omObjData *o = D_80115298_mstory5[0].obj;
    s16 model = o->model[1];
    Vec pos;

    pos.x = HmfModelData[model].pos.x;
    pos.y = HmfModelData[model].pos.y;
    pos.z = HmfModelData[model].pos.z;
    func_80107228_mstory5(o, 0.0f, 90.0f, 0.0f, 20);
    func_80106FC8_mstory5(o, pos.x + 1000.0f, pos.y, pos.z, 30);
    Hu3DModelAttrChange(o->model[1], 4, 4);
    Hu3DModelAttrChange(o->model[2], 4, 4);
    D_801152E4_mstory5 = func_801085D8_mstory5;
}

void func_8010D560_mstory5(omObjData *arg0) {
    func_80107080_mstory5(arg0, &D_80114C44_mstory5, 20);
    D_8011529C_mstory5 = func_801085D8_mstory5;
}

void func_8010D594_mstory5(void) {
    omObjData *objs[4];
    f32 dist[3];
    f32 spd[3];
    s32 time = 20;
    s32 i;
    s32 j;

    dist[0] = 150.0f;
    dist[1] = 350.0f;
    dist[2] = 400.0f;
    spd[0] = 150.0f / time;
    spd[1] = 350.0f / time;
    spd[2] = 400.0f / time;
    objs[0] = D_801151F0_mstory5[0].obj;
    objs[1] = D_801151F0_mstory5[1].obj;
    objs[2] = D_801151F0_mstory5[7].obj;
    objs[3] = D_801151F0_mstory5[3].obj;
    func_80107228_mstory5(objs[0], 0.0f, 90.0f, 0.0f, 10);
    func_80107228_mstory5(objs[1], 0.0f, 90.0f, 0.0f, 10);
    func_80107228_mstory5(objs[2], 0.0f, 90.0f, 0.0f, 10);
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].pos.x -= spd[i];
            HmfModelData[objs[i]->model[2]].pos.x -= spd[i];
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    D_801151F0_mstory5[7].flags |= 1;
    D_801151F0_mstory5[7].func = func_801085D8_mstory5;
}

typedef struct MStory5F3 {
    f32 v[3];
} MStory5F3;
extern const MStory5F3 D_80114C50_mstory5;
extern const MStory5F3 D_80114C5C_mstory5;

void func_8010D7D8_mstory5(void) {
    omObjData *objs[3];
    MStory5F3 turn = D_80114C50_mstory5;
    MStory5F3 tilt = D_80114C5C_mstory5;
    s32 time = 20;
    s32 i;
    s32 j;

    objs[0] = D_801151F0_mstory5[0].obj;
    objs[1] = D_801151F0_mstory5[7].obj;
    objs[2] = D_801151F0_mstory5[1].obj;
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].rot.y += 90.0f / time;
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    while (!(D_801151F0_mstory5[7].flags & 2)) {
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[3]].unk02, 0, 10, 2);
    time = 20;
    for (j = 0; j < time; j++) {
        for (i = 0; i < 3; i++) {
            HmfModelData[objs[i]->model[1]].rot.y -= turn.v[i] / time;
            HmfModelData[objs[i]->model[1]].rot.x += tilt.v[i] / time;
        }
        HuPrcVSleep();
    }
    Hu3DMotionShiftSet(objs[0]->model[1], HmfModelData[objs[0]->motion[0]].unk02, 0, 10, 2);
    D_801151F0_mstory5[7].func = func_801085D8_mstory5;
}

void func_8010DADC_mstory5(omObjData *obj) {
    HuPrcSleep(60);
    func_80107228_mstory5(obj, 0.0f, 30.0f, 0.0f, 50);
    D_8011529C_mstory5 = func_801085D8_mstory5;
}

void func_8010DB30_mstory5(void) {
    f32 angle = 0.0f;
    omObjData *obj;
    s32 model;
    Vec pos;
    f32 y;

    if (D_80114774_mstory5 != 0) {
        obj = D_80115298_mstory5[0].obj;
        pos.y = HmfModelData[obj->model[1]].pos.y;
        while (TRUE) {
            model = (u16)obj->model[1];
            pos.x = HmfModelData[(s16)model].pos.x;
            pos.z = HmfModelData[(s16)model].pos.z;
            y = sindf(angle) * 25.0f + 25.0f;
            angle += 2.0f;
            angle = (angle >= 360.0f) ? angle - 360.0f : angle;
            if (D_80114770_mstory5 != 1) {
                Hu3DModelPosSet((s16)model, pos.x, y + pos.y, pos.z);
            }
            HuPrcVSleep();
        }
    }
}

extern struct {
    omObjData *obj;
    void (*func)();
    s32 unk8;
    s32 unkC;
} D_801152B0_mstory5;
extern Vec D_80115358_mstory5;
extern const Vec D_80114960_mstory5;
extern const s32 D_80114C78_mstory5[];
extern s16 D_80115366_mstory5;
void func_8010DE7C_mstory5();

void func_8010DC78_mstory5(void) {
    omObjData *obj;
    s16 obj_2;

    obj = omAddObj(0x14, 8, 0, -1, NULL);
    D_801152B0_mstory5.obj = obj;
    D_801152B0_mstory5.unk8 = 0;
    D_801152B0_mstory5.unkC = 0;
    obj->model[1] = ModelRead3(D_80114C78_mstory5[0], 0x20299);
    obj->model[2] = ModelRead3(D_80114C78_mstory5[1], 0x20299);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    Hu3DMotionAttrChange(obj->model[2], 2, 2);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    obj->trans.x = 0.0f;
    obj->trans.y = 0.0f;
    obj->trans.z = 0.0f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    D_80115358_mstory5 = D_80114960_mstory5;
    Hu3DModelPosSet(obj->model[1], D_80115358_mstory5.x, D_80115358_mstory5.y, D_80115358_mstory5.z);
    obj_2 = HuParticleEmitterCreate(0xB0004, 0x6A9);
    D_80115366_mstory5 = obj_2;
    HuParticleEmitterParamSet(obj_2, 4.0f, 20.0f, 4.0f);
    HuParticleEmitterWidthSet(D_80115366_mstory5, 60.0f);
    HuParticleFlagSet(D_80115366_mstory5, 1, 0);
    Hu3DModelAttrChange(D_80115366_mstory5, 4, 4);
    omPrcSetDestructor(0, func_8010DE7C_mstory5);
    D_801152B0_mstory5.func = func_801085D8_mstory5;
    while (1) {
        D_801152B0_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010DE7C_mstory5(void) {
}

extern Vec D_80114778_mstory5[];
extern Vec D_801147A8_mstory5[];
void func_8010DE84_mstory5(omObjData *obj) {
    Vec pos;
    SplinePath *path[2];
    f32 t;
    f32 rot;
    omObjData *bank;
    s32 i;

    path[0] = (SplinePath *)func_80107850_mstory5(D_80114778_mstory5, 0);
    path[1] = (SplinePath *)func_80107850_mstory5(D_801147A8_mstory5, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    Hu3DModelAttrChange(D_80115366_mstory5, 4, 0);
    HuParticleFlagSet(D_80115366_mstory5, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        func_80107B54_mstory5(path[0], t * t, &pos);
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(D_80115366_mstory5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    HuPrcSleep(40);
    bank = D_80115298_mstory5[0].obj;
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[3]].unk02, 0, 10, 0);
    HuPrcSleep(20);
    D_80115298_mstory5[1].unk8 |= 2;
    HuAudFXPlay(0x218);
    Hu3DMotionShiftSet(bank->model[1], HmfModelData[bank->motion[0]].unk02, 0, 10, 2);
    rot = 0.0f;
    for (i = 0; i < 120; i++) {
        t = i * (1.0f / 120.0f);
        func_80107B54_mstory5(path[1], t * t, &pos);
        rot -= 24.0f;
        Hu3DModelPosSet(obj->model[1], pos.x, pos.y, pos.z);
        Hu3DModelRotSet(obj->model[1], 0.0f, rot, 0.0f);
        HuParticleEmitterPosSet(D_80115366_mstory5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    HuParticleFlagSet(D_80115366_mstory5, 1, 0);
    HuAudFXPlay(0x21A);
    func_801083FC_mstory5((UnkBufferHeader *)path[0]);
    func_801083FC_mstory5((UnkBufferHeader *)path[1]);
    D_801152B0_mstory5.unk8 = 1;
    D_801152B0_mstory5.func = func_801085D8_mstory5;
}

void func_8010E1A0_mstory5(omObjData *obj) {
    PathInfo *path;
    Vec pos;
    f32 t;
    s32 i;

    path = func_80107850_mstory5(&D_801147F0_mstory5, 0);
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    HuParticleFlagSet(D_80115366_mstory5, 1, 1);
    HuAudFXPlay(0x215);
    for (i = 0; i < 50; i++) {
        t = i * 0.02f;
        func_80107B54_mstory5((SplinePath *)path, t * t, &pos);
        pos.x += -100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(D_80115366_mstory5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    while (!(D_801151F0_mstory5[8].flags & 0x10)) {
        HuPrcVSleep();
    }
    for (i = 0; i < 50; i++) {
        t = 1.0f - i * 0.02f;
        func_80107B54_mstory5((SplinePath *)path, t * t, &pos);
        pos.x += -100.0f;
        Hu3DModelPosSet(obj->model[2], pos.x, pos.y, pos.z);
        HuParticleEmitterPosSet(D_80115366_mstory5, pos.x, pos.y - 40.0f, pos.z);
        HuPrcVSleep();
    }
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    HuParticleFlagSet(D_80115366_mstory5, 1, 0);
    func_801083FC_mstory5((UnkBufferHeader *)path);
    D_801151F0_mstory5[8].flags = 8;
    D_801151F0_mstory5[8].func = func_801085D8_mstory5;
}

void func_8010E3F0_mstory5(omObjData *arg0, omObjData *arg1) {
    s16 models[2];
    Vec pos[2];
    Vec rot;
    Vec diff;
    s32 i;

    models[0] = arg0->model[1];
    models[1] = arg1->model[1];
    for (i = 0; i < 2; i++) {
        pos[i].x = HmfModelData[models[i]].pos.x;
        pos[i].y = HmfModelData[models[i]].pos.y;
        pos[i].z = HmfModelData[models[i]].pos.z;
    }
    rot.x = HmfModelData[models[0]].rot.x;
    rot.y = HmfModelData[models[0]].rot.y;
    rot.z = HmfModelData[models[0]].rot.z;
    diff.x = pos[1].x - pos[0].x;
    diff.y = pos[1].y - pos[0].y;
    diff.z = pos[1].z - pos[0].z;
    rot.y = -(atan2df(diff.z, diff.x) - 90.0f);
    Hu3DModelRotSet(models[0], rot.x, rot.y, rot.z);
}

void func_8010E538_mstory5(s32 arg0) {
    func_8010E3F0_mstory5(arg0, D_80115238_mstory5.obj);
}

void func_8010E558_mstory5(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    D_801152C8_mstory5.obj = obj;
    D_801152C8_mstory5.unk08 = 0;
    D_801152C8_mstory5.unk0C = 0;
    D_801152C8_mstory5.func = (void *)func_801085D8_mstory5;
    for (;;) {
        D_801152C8_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010E5D0_mstory5(void) {
    omObjData *obj = omAddObj(20, 0, 0, -1, NULL);

    D_801152E0_mstory5.obj = obj;
    D_801152E0_mstory5.unk08 = 0;
    D_801152E0_mstory5.unk0C = 0;
    D_801152E0_mstory5.func = (void *)func_801085D8_mstory5;
    for (;;) {
        D_801152E0_mstory5.func(obj);
        HuPrcVSleep();
    }
}

void func_8010E648_mstory5(void) {
    func_80106A20_mstory5();
    if (func_80106B30_mstory5(0) == 0) {
        func_80106AC8_mstory5(0x5A56);
    } else {
        func_80106AC8_mstory5(0x5B4A);
    }
    func_80106AF4_mstory5();
    func_80106A50_mstory5();
    D_80115258_mstory5[0] |= 0x10;
    D_801152CC_mstory5 = func_801085D8_mstory5;
}

void func_8010734C_mstory5(omObjData *, f32, s32);
void func_8010E8C0_mstory5(void);

void func_8010E6B4_mstory5(omObjData *obj) {
    func_8010E3F0_mstory5(obj, D_801151F0_mstory5[0].obj);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[1]].unk02, 0, 30, 2);
    func_8010F14C_mstory5(3, 31);
    func_8010734C_mstory5(obj, 4.5f, 15);
    func_8010F240_mstory5(3);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    D_801151F0_mstory5[3].func = func_801085D8_mstory5;
    D_801152E4_mstory5 = func_8010E8C0_mstory5;
}

void func_8010E7B0_mstory5(omObjData *arg0) {
    while (TRUE) {
        s16 model = arg0->model[1];

        if (!(HmfModelData[model].pos.y > 100.0f)) {
            break;
        }
        HmfModelData[model].pos.y -= 2.0f;
        HuPrcVSleep();
    }
    HmfModelData[arg0->model[1]].pos.y = 100.0f;
    D_8011520C_mstory5 = func_801085D8_mstory5;
}

void func_8010E870_mstory5(omObjData *arg0) {
    Vec pos = D_80114C84_mstory5;

    func_80107080_mstory5(arg0, &pos, 10);
    D_8011529C_mstory5 = func_801085D8_mstory5;
}

extern s16 D_80115384_mstory5;
void HuCharTexAnimStart(s16, s16, s16, s16);

void func_8010E8C0_mstory5(void) {
    omObjData *obj = D_801151F0_mstory5[0].obj;

    func_8010E3F0_mstory5(obj, D_801151F0_mstory5[3].obj);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[3]].unk02, 0, 30, 2);
    func_8010F14C_mstory5(0, 31);
    func_8010734C_mstory5(obj, 3.5f, 15);
    func_8010F240_mstory5(0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115384_mstory5);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[11]].unk02, 0, 30, 2);
    HuCharTexAnimStart(D_801151F0_mstory5[3].obj->model[1], 2, 7, D_8011538A_mstory5[0]);
    Hu3DMotionShiftSet(D_801151F0_mstory5[3].obj->model[1], HmfModelData[D_801151F0_mstory5[3].obj->motion[11]].unk02, 0, 30, 2);
    D_801152E4_mstory5 = func_801085D8_mstory5;
}

void func_8010EA34_mstory5(omObjData *obj) {
    u16 model = obj->model[1];
    Vec pos;
    Vec rot;
    s16 i;
    f32 y;

    rot = D_80114C90_mstory5;
    pos.x = HmfModelData[(s16)model].pos.x;
    pos.y = HmfModelData[(s16)model].pos.y;
    pos.z = HmfModelData[(s16)model].pos.z;
    func_801068E4_mstory5(model, D_80115380_mstory5, D_8011537A_mstory5);
    for (i = 0; i < 13; i++) {
        y = sindf(i * 12.000001f) * 80.0f;
        HmfModelData[(s16)model].pos.y = y + pos.y;
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    func_80107080_mstory5(obj, &rot, 5);
    func_801068E4_mstory5(model, D_80115380_mstory5, D_80115372_mstory5);
    D_801151F0_mstory5[1].flags |= 2;
    D_801151F0_mstory5[1].func = (void (*)(void))func_8010E538_mstory5;
}

extern const Vec D_80114C9C_mstory5;

void func_8010EBCC_mstory5(void) {
    Vec end = D_80114C9C_mstory5;
    Vec pos;
    omObjData *obj = D_801151F0_mstory5[0].obj;

    pos.x = HmfModelData[obj->model[1]].pos.x - 5.0f;
    pos.y = HmfModelData[obj->model[1]].pos.y;
    pos.z = 500.0f;
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DMotionTimeSet(obj->model[4], 0.0f);
    Hu3DModelAttrChange(obj->model[4], 4, 0);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115386_mstory5[1]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[4]].unk02, 0, 30, 0);
    func_80106B48_mstory5(obj, &pos, 10);
    func_80107254_mstory5(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, GwStory.unk1, D_80115386_mstory5[-2]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    func_80107080_mstory5(obj, &end, 10);
    D_801152E4_mstory5 = func_801085D8_mstory5;
}

extern const Vec D_80114CA8_mstory5;

void func_8010EDFC_mstory5(omObjData *obj) {
    Vec end = D_80114CA8_mstory5;
    Vec pos = { HmfModelData[obj->model[1]].pos.x + 5.0f, HmfModelData[obj->model[1]].pos.y, 500.0f };

    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    Hu3DModelAttrChange(obj->model[3], 4, 0);
    HuCharTexAnimStart(obj->model[1], 2, 7, D_80115386_mstory5[5]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[14]].unk02, 0, 30, 0);
    func_80106B48_mstory5(obj, &pos, 10);
    func_80107254_mstory5(obj->model[1]);
    HuCharTexAnimStart(obj->model[1], 2, 7, D_80115386_mstory5[2]);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[0]].unk02, 0, 30, 2);
    func_80107080_mstory5(obj, &end, 10);
    D_8011523C_mstory5 = func_801085D8_mstory5;
}

void func_8010F02C_mstory5(void) {
    omObjData *obj = D_801151F0_mstory5[0].obj;

    func_80107228_mstory5(obj, 0.0f, 0.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[8]].unk02, 0, 10, 0);
    D_801152E4_mstory5 = func_801085D8_mstory5;
}

void func_8010F0B8_mstory5(void) {
    omObjData *obj = D_80115238_mstory5.obj;

    func_80107228_mstory5(obj, 0.0f, 0.0f, 0.0f, 10);
    Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[13]].unk02, 0, 10, 0);
    D_80115238_mstory5.func = func_801085D8_mstory5;
}

const Vec D_80114C44_mstory5 = { 0.0f, 10.0f, 0.0f };

const MStory5F3 D_80114C50_mstory5 = { { 90.0f, 135.0f, 135.0f } };

const MStory5F3 D_80114C5C_mstory5 = { { 0.0f, 10.0f, 20.0f } };
const u32 D_80114C68_mstory5[] = { 0x1d0003, 0x1d0004, 0x1d0005, 0x1d0006 };

const s32 D_80114C78_mstory5[] = { 0x1D0007, 0x1D0008, 0x1D0009 };

const Vec D_80114C84_mstory5 = { 0.0f, 0.0f, 0.0f };

const Vec D_80114C90_mstory5 = { 0.0f, 167.0f, 0.0f };

const Vec D_80114C9C_mstory5 = { 0.0f, 180.0f, 0.0f };

const Vec D_80114CA8_mstory5 = { 0.0f, -180.0f, 0.0f };

void func_8010F14C_mstory5(s32 idx, s32 se) {
    if (D_801151F0_mstory5[idx].unk0C == 0) {
        D_801151F0_mstory5[idx].unk0C = 1;
        D_801151F0_mstory5[idx].unk10 = se;
        switch (idx) {
            case 0:
                D_801151F0_mstory5[idx].unk14 = CharFXPlay(se, GwStory.unk1);
                break;
            case 2:
                if (func_80106B30_mstory5(0) == 0) {
                    D_801151F0_mstory5[idx].unk14 = CharFXPlay(se, 0);
                } else {
                    D_801151F0_mstory5[idx].unk14 = CharFXPlay(se, 1);
                }
                break;
            case 3:
                D_801151F0_mstory5[idx].unk14 = CharFXPlay(se, 7);
                break;
            case 1:
            case 4:
            case 5:
            case 6:
                break;
        }
    }
}

typedef struct StorySound {
    /* 0x00 */ s32 active;
    /* 0x04 */ char unk04[6];
    /* 0x0A */ s16 seNo;
    /* 0x0C */ char unk0C[0xC];
} StorySound; // sizeof 0x18
extern StorySound D_801151FC_mstory5[];

void func_8010F240_mstory5(s32 index) {
    if (D_801151FC_mstory5[index].active == 1) {
        D_801151FC_mstory5[index].active = 0;
        switch (index) {
            case 0:
            case 2:
            case 3:
                HuAudFXStop(D_801151FC_mstory5[index].seNo);
                break;
            case 1:
            case 4:
            case 5:
            case 6:
                break;
        }
    }
}

void func_8010F2BC_mstory5(void) {
    s32 i;
    s32 se;

    while (TRUE) {
        for (i = 0; i < 9; i++) {
            if (D_801151F0_mstory5[i].unk0C == 1 && HmfModelData[D_801151F0_mstory5[i].obj->model[1]].unk40 == 0.0f) {
                se = D_801151F0_mstory5[i].unk10;
                switch (i) {
                    case 0:
                        D_801151F0_mstory5[i].unk14 = CharFXPlay(se, GwStory.unk1);
                        break;
                    case 2:
                        if (func_80106B30_mstory5(0) == 0) {
                            D_801151F0_mstory5[i].unk14 = CharFXPlay(se, 0);
                        } else {
                            D_801151F0_mstory5[i].unk14 = CharFXPlay(se, 1);
                        }
                        break;
                    case 3:
                        D_801151F0_mstory5[i].unk14 = CharFXPlay(se, 7);
                        break;
                    case 1:
                    case 4:
                    case 5:
                    case 6:
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}

/* Unreferenced zero rodata that follows this function's jump table in the original. */
const s32 D_80114D14_mstory5[3] = { 0, 0, 0 };

void func_8010F41C_mstory5(void) {
    f32 vol;
    f32 step;
    s32 i;

    step = 0.35f;
    vol = 0.0f;
    if (D_80115244_mstory5 == 1) {
        for (i = 0; i < 180; i++) {
            HuAudFXVolSet(D_8011524E_mstory5, (s32)vol + 0x40);
            vol += step;
            HuPrcVSleep();
        }
        HuAudFXVolSet(D_8011524E_mstory5, 0x7F);
    }
    D_801152E4_mstory5 = func_801085D8_mstory5;
}
