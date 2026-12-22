#include "common.h"
extern s16 D_80109C8E_hey_batter_batter;
extern f32 D_80109C90_hey_batter_batter;
extern s16 D_80109C94_hey_batter_batter;
extern s16 D_80109C96_hey_batter_batter;
extern f32 D_80109C98_hey_batter_batter;
extern f32 D_80109C9C_hey_batter_batter;
extern f32 D_80109CA0_hey_batter_batter;
extern s16 D_80109CA4_hey_batter_batter;
extern Vec D_80109CA8_hey_batter_batter[];
extern s16 D_80109CFC_hey_batter_batter;
extern f32 D_80109D00_hey_batter_batter;
extern s16 D_80109EA0_hey_batter_batter;
extern s16 D_80109EA2_hey_batter_batter;
extern s16 D_80109EA4_hey_batter_batter;
extern s16 D_80109EA6_hey_batter_batter;
extern s16 D_80109EA8_hey_batter_batter;
extern s16 D_80109EAA_hey_batter_batter;
extern s16 D_80109EAC_hey_batter_batter;
extern s16 D_80109EAE_hey_batter_batter;
extern s16 D_80109ED0_hey_batter_batter;
extern s16 D_80109ED2_hey_batter_batter;
extern s16 D_80109ED4_hey_batter_batter;
extern s16 D_80109ED6_hey_batter_batter;
extern s16 D_80109ED8_hey_batter_batter;
extern s16 D_80109EDA_hey_batter_batter;
extern s16 D_80109EDE_hey_batter_batter;
extern s16 D_80109EEE_hey_batter_batter;
extern s16 D_80109EF0_hey_batter_batter;

void func_801059BC_hey_batter_batter(void);

extern u16 D_800D530C_main;

void func_80106C24_hey_batter_batter(omObjData *obj);

s32 MotionModelRead(s32);

void HuSprResKillAll(void);

void func_80106C6C_hey_batter_batter(void);

void func_80105A4C_hey_batter_batter(void);
void func_80105AB8_hey_batter_batter(void);
void func_80105C44_hey_batter_batter(void);
void func_80105CE8_hey_batter_batter(omObjData *obj);
void func_80106CBC_hey_batter_batter(omObjData *arg0);

void func_80105DE0_hey_batter_batter(void);
void func_80106048_hey_batter_batter(omObjData *obj);
void func_80106CE4_hey_batter_batter(omObjData *obj);
void func_80107144_hey_batter_batter(omObjData *obj);
void func_801079D0_hey_batter_batter(omObjData *obj);
void func_80108B48_hey_batter_batter(omObjData *obj);
void func_8010951C_hey_batter_batter(omObjData *obj);
void func_801070D8_hey_batter_batter(omObjData *obj);
extern omObjData *D_80109EF4_hey_batter_batter;

extern s16 D_80109F00_hey_batter_batter[];
extern s16 D_80109F0C_hey_batter_batter[];

void func_80109630_hey_batter_batter(omObjData *obj);
s16 func_80109B24_hey_batter_batter(s32 file);
extern s16 D_80109EE6_hey_batter_batter[2];
extern s16 D_80109EEA_hey_batter_batter[2];

extern s32 D_800A178C_main[][6];
extern s16 D_80109EF8_hey_batter_batter[4];
s16 HuSprAnimDataLoad(s32);
void func_80107464_hey_batter_batter(omObjData *);

void func_801059A0_hey_batter_batter(void) {
    func_801059BC_hey_batter_batter();
}

void func_801059BC_hey_batter_batter(void) {
    Hu3DAnimInit(32);
    HmfSprInit(32);
    omInitObjMan(32, 32);
    omSysObjInit();
    func_80105A4C_hey_batter_batter();
    func_80105AB8_hey_batter_batter();
    func_80105C44_hey_batter_batter();
    omAddObj(1000, 0, 0, -1, func_80105CE8_hey_batter_batter);
    omAddObj(2000, 0, 0, -1, func_80106CBC_hey_batter_batter);
}

void func_80105A4C_hey_batter_batter(void) {
    HmfLightMaxSet(3);
    HmfLightDirSet(1, -10.0f, -10.0f, 150.0f);
    HmfLightColorSet(1, 0xFFU, 0xFFU, 0xFFU);
    HmfLightDirSet(2, -82.0f, 255.0f, -60.0f);
    HmfLightColorSet(2, 0xFFU, 0xFFU, 0xFFU);
}

typedef struct HeyBatterCam {
    /* 0x00 */ f32 zoom;
    /* 0x04 */ Vec rot;
    /* 0x10 */ Vec center;
} HeyBatterCam;
extern HeyBatterCam D_80109EB4_hey_batter_batter;

void func_80105AB8_hey_batter_batter(void) {
    s16 camIndex;

    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, omOutView), 0xA0);
    omCameraInit(1);
    camIndex = omCameraViewAdd();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(camIndex, 45.0f, 80.0f, 8000.0f);
    D_80109EB4_hey_batter_batter.zoom = CZoom = 1065.0f;
    CRot.x = -15.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    D_80109EB4_hey_batter_batter.rot = CRot;
    Center.x = 0.0f;
    Center.y = 175.0f;
    Center.z = -200.0f;
    D_80109EB4_hey_batter_batter.center = Center;
}

void func_80105C44_hey_batter_batter(void) {
    s16 i = 0;
    u16 order[4] = { 0, 1, 2, 3 };

    for (; i < 4; i++) {
        if (GwPlayer[i].group == 0) {
            break;
        }
    }
    if (i < 4) {
        D_80109ED0_hey_batter_batter = order[i];
    } else {
        D_80109ED0_hey_batter_batter = order[0];
    }
}

void func_80105CE8_hey_batter_batter(omObjData *obj) {
    func_80105DE0_hey_batter_batter();
    omAddObj(10, 10, 0, -1, func_80106CE4_hey_batter_batter);
    omAddObj(20, 10, 0, -1, func_801070D8_hey_batter_batter);
    D_80109EF4_hey_batter_batter = omAddObj(30, 10, 10, -1, func_80107144_hey_batter_batter);
    omAddObj(40, 10, 10, -1, func_801079D0_hey_batter_batter);
    omAddObj(50, 20, 5, -1, func_80108B48_hey_batter_batter);
    omAddObj(60, 10, 10, -1, func_8010951C_hey_batter_batter);
    obj->func = func_80106048_hey_batter_batter;
}

extern u16 D_800A11DC_main[5];
extern s16 D_80109EE0_hey_batter_batter;
extern s16 D_80109EE2_hey_batter_batter;
extern s16 D_80109EE4_hey_batter_batter;

void func_80105DE0_hey_batter_batter(void) {
    s16 odds[5];
    s16 i;
    s16 roll;

    D_80109EE0_hey_batter_batter = 1;
    D_80109EE2_hey_batter_batter = 0;
    D_80109EE4_hey_batter_batter = 0;
    if (!(GwPlayer[(s16)D_80109ED0_hey_batter_batter].stat & 1)) {
        return;
    }
    odds[0] = D_800A11DC_main[0];
    for (i = 1; i < 5; i++) {
        odds[i] = odds[i - 1] + D_800A11DC_main[i];
    }
    roll = (u8)(rand8() % 100);
    for (i = 0; i < 5; i++) {
        if (roll < odds[i]) {
            break;
        }
    }
    D_80109ED6_hey_batter_batter = i + 20;
    if (GwPlayer[(s16)D_80109ED0_hey_batter_batter].cpu_difficulty == 0) {
        if ((rand8() & 3) == 0) {
            if ((rand8() & 1) == 0) {
                D_80109ED6_hey_batter_batter = 19 - (u8)(rand8() % 3);
            } else {
                D_80109ED6_hey_batter_batter = (u8)(rand8() % 3) + 25;
            }
        }
    } else if (GwPlayer[(s16)D_80109ED0_hey_batter_batter].cpu_difficulty == 1) {
        if ((rand8() & 0xF) == 0) {
            if ((rand8() & 1) == 0) {
                D_80109ED6_hey_batter_batter = 19 - (rand8() & 1);
            } else {
                D_80109ED6_hey_batter_batter = (rand8() & 1) + 25;
            }
        }
    }
}

extern s16 D_80109B60_hey_batter_batter;
extern s16 D_80109C30_hey_batter_batter;
extern s16 D_80109C32_hey_batter_batter;
extern s16 D_80109C34_hey_batter_batter;
extern s16 D_80109EFA_hey_batter_batter;
extern u16 D_800A11D0_main[];
void GMesDurationSet(s16, s32);
void func_801062E0_hey_batter_batter(omObjData *obj);
void func_80106928_hey_batter_batter(omObjData *obj);
void func_80106744_hey_batter_batter(omObjData *obj);

void func_80106048_hey_batter_batter(omObjData *obj) {
    switch (D_80109C30_hey_batter_batter) {
        case 0:
            WipeCreateIn(0xFF, 16);
            D_80109C30_hey_batter_batter++;
            break;
        case 1:
            obj->func = func_801062E0_hey_batter_batter;
            D_80109C30_hey_batter_batter++;
            break;
        case 2:
            if (++D_80109C34_hey_batter_batter == 1) {
                GMesCreate(8);
            } else if (GMesStatGet() == 0) {
                D_80109C34_hey_batter_batter = 0;
                D_80109C30_hey_batter_batter++;
            }
            break;
        case 3:
            obj->func = func_80106744_hey_batter_batter;
            D_80109C30_hey_batter_batter++;
            break;
        case 4:
            if (++D_80109C34_hey_batter_batter == 1) {
                HuCharTexAnimStart(D_80109EF4_hey_batter_batter->model[0], 1, GwPlayer[(s16)D_80109ED0_hey_batter_batter].chr, D_80109EFA_hey_batter_batter);
                D_80109B60_hey_batter_batter = 1;
                GMesCreate(0x13);
                HuAudSeqFadeOut(120);
            } else if (GMesStatGet() == 0) {
                D_80109C34_hey_batter_batter = 0;
                D_80109C30_hey_batter_batter++;
            }
            break;
        case 5:
            obj->func = func_80106928_hey_batter_batter;
            D_80109C30_hey_batter_batter++;
            break;
        case 6:
            if (++D_80109C34_hey_batter_batter == 1) {
                switch (D_80109EE0_hey_batter_batter) {
                    case 0:
                        HuAudSeqPlay(0x68);
                        D_80109C32_hey_batter_batter = GMesCreate(0x24);
                        GwPlayer[(s16)D_80109ED0_hey_batter_batter].bonusCoin = D_800A11D0_main[D_80109EF0_hey_batter_batter];
                        break;
                    case 1:
                        HuAudSeqPlay(0x6B);
                        D_80109C32_hey_batter_batter = GMesCreate(0x1D);
                        GwPlayer[(s16)D_80109ED0_hey_batter_batter].bonusCoin = -1;
                        break;
                }
                GMesDurationSet(D_80109C32_hey_batter_batter, 120);
            } else if (D_80109C34_hey_batter_batter >= 135) {
                D_80109C34_hey_batter_batter = 0;
                D_80109C30_hey_batter_batter++;
            }
            break;
        case 7:
            obj->func = func_80106C24_hey_batter_batter;
            break;
        case 8:
            break;
    }
}

extern s16 D_80109C36_hey_batter_batter;
extern s16 D_80109C38_hey_batter_batter;
extern f32 D_80109C3C_hey_batter_batter;
extern Vec D_80109B64_hey_batter_batter[];
extern Vec D_80109B94_hey_batter_batter[];
void func_801098DC_hey_batter_batter(f32 zoom0, Vec rot0, Vec center0, f32 zoom1, Vec rot1, Vec center1, f32 duration, f32 time);

void func_801062E0_hey_batter_batter(omObjData *obj) {
    switch (D_80109C36_hey_batter_batter) {
        case 0:
            if (WipeStatGet() != 1) {
                HuAudSeqPlay(0x44);
                HuAudFXPlay(0x4D5);
                D_80109C3C_hey_batter_batter = 0.0f;
                D_80109C38_hey_batter_batter = 0;
                D_80109C36_hey_batter_batter = 1;
            }
            break;
        case 1:
            if (D_80109C38_hey_batter_batter++ >= 5) {
                D_80109C36_hey_batter_batter++;
                D_80109C38_hey_batter_batter = 0;
            }
            break;
        case 2:
            func_801098DC_hey_batter_batter(D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[0], D_80109B94_hey_batter_batter[0], D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[1], D_80109B94_hey_batter_batter[1], 20.0f, D_80109C3C_hey_batter_batter);
            if (sindf(D_80109C3C_hey_batter_batter * 4.5f) >= 1.0f) {
                D_80109C36_hey_batter_batter++;
                D_80109C3C_hey_batter_batter = 0.0f;
                D_80109B60_hey_batter_batter = 2;
            } else {
                D_80109C3C_hey_batter_batter += 1.0f;
            }
            break;
        case 3:
            if (D_80109C38_hey_batter_batter++ >= 30) {
                D_80109C36_hey_batter_batter++;
                D_80109C38_hey_batter_batter = 0;
            }
            break;
        case 4:
            func_801098DC_hey_batter_batter(D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[1], D_80109B94_hey_batter_batter[1], D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[3], D_80109B94_hey_batter_batter[3], 20.0f, D_80109C3C_hey_batter_batter);
            if (sindf(D_80109C3C_hey_batter_batter * 4.5f) >= 1.0f) {
                D_80109C36_hey_batter_batter++;
                D_80109C3C_hey_batter_batter = 0.0f;
            } else {
                D_80109C3C_hey_batter_batter += 1.0f;
            }
            break;
        case 5:
            if (D_80109C38_hey_batter_batter++ >= 20) {
                D_80109C36_hey_batter_batter++;
                D_80109C38_hey_batter_batter = 0;
                D_80109ED2_hey_batter_batter = 6;
            }
            break;
        case 6:
            func_801098DC_hey_batter_batter(D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[3], D_80109B94_hey_batter_batter[3], D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[0], D_80109B94_hey_batter_batter[0], 30.0f, D_80109C3C_hey_batter_batter);
            if (sindf(D_80109C3C_hey_batter_batter * 3.0f) == 1.0f) {
                D_80109C36_hey_batter_batter++;
                D_80109C3C_hey_batter_batter = 0.0f;
            } else {
                D_80109C3C_hey_batter_batter += 1.0f;
            }
            break;
        case 7:
            D_80109C3C_hey_batter_batter = 0.0f;
            D_80109C38_hey_batter_batter = 0;
            D_80109C36_hey_batter_batter = 0;
            obj->func = func_80106048_hey_batter_batter;
            break;
        case 8:
            break;
    }
}

extern s16 D_80109C40_hey_batter_batter;
extern s16 D_80109C42_hey_batter_batter;
extern s16 D_80109C44_hey_batter_batter;
extern s16 D_80109C46_hey_batter_batter;
void GMesPosSet(s16, f32, f32);

void func_80106744_hey_batter_batter(omObjData *obj) {
    switch (D_80109C40_hey_batter_batter) {
        case 0:
            D_80109C42_hey_batter_batter = 0;
            D_80109C40_hey_batter_batter = 0;
            D_80109C44_hey_batter_batter = 0;
            D_80109C46_hey_batter_batter = 91;
            D_80109C40_hey_batter_batter = 1;
            break;
        case 1:
            if (D_80109C42_hey_batter_batter++ >= 30) {
                D_80109EDA_hey_batter_batter = 3;
                D_80109C40_hey_batter_batter++;
            }
            break;
        case 2:
            HuAudFXPlay(8);
            D_80109C44_hey_batter_batter = GMesCreate(0x1A, 3, 150, 160);
            GMesPosSet(D_80109C44_hey_batter_batter, 150.0f, 160.0f);
            D_80109C40_hey_batter_batter++;
            break;
        case 3:
            if (D_80109C46_hey_batter_batter-- >= 0) {
                GMesTimerValueSet((D_80109C46_hey_batter_batter + 29) / 30);
            } else {
                GMesTimerEnd();
                D_80109EDA_hey_batter_batter = 4;
                D_80109C40_hey_batter_batter++;
            }
            break;
        case 4:
            D_80109ED8_hey_batter_batter = 1;
            D_80109C40_hey_batter_batter++;
            break;
        case 5:
            if (D_80109EDE_hey_batter_batter == 2) {
                if ((D_80109ED4_hey_batter_batter == 1 && D_80109C42_hey_batter_batter++ >= 30) || D_80109ED4_hey_batter_batter == 2) {
                    obj->func = func_80106048_hey_batter_batter;
                }
            }
            break;
        case 6:
            break;
    }
}

extern s16 D_80109C48_hey_batter_batter;
extern s16 D_80109C4A_hey_batter_batter;
extern Vec D_80109BC4_hey_batter_batter;
extern Vec D_80109BDC_hey_batter_batter;
extern s16 D_80109EFC_hey_batter_batter;
extern s16 D_80109EFE_hey_batter_batter;

void func_80106928_hey_batter_batter(omObjData *obj) {
    switch (D_80109C48_hey_batter_batter) {
        case 0:
            switch (D_80109ED4_hey_batter_batter) {
                case 1:
                    D_80109EE0_hey_batter_batter = 0;
                    break;
                case 2:
                    D_80109EE0_hey_batter_batter = 1;
                    break;
            }
            D_80109C48_hey_batter_batter++;
            break;
        case 1:
            if (D_80109EE0_hey_batter_batter == 0) {
                D_80109EEE_hey_batter_batter = 3;
                func_801098DC_hey_batter_batter(D_80109EB4_hey_batter_batter.zoom, D_80109B64_hey_batter_batter[0], D_80109B94_hey_batter_batter[0], D_80109EB4_hey_batter_batter.zoom, D_80109BC4_hey_batter_batter, D_80109BDC_hey_batter_batter, 30.0f, D_80109C4A_hey_batter_batter);
                if (sindf(D_80109C4A_hey_batter_batter * 3.0f) >= 1.0f) {
                    D_80109C48_hey_batter_batter++;
                    D_80109C4A_hey_batter_batter = 0;
                } else {
                    D_80109C4A_hey_batter_batter++;
                }
            } else if (D_80109EE0_hey_batter_batter == 1) {
                D_80109C48_hey_batter_batter++;
            }
            break;
        case 2:
            if (D_80109EE0_hey_batter_batter == 1) {
                HuCharTexAnimStart(D_80109EF4_hey_batter_batter->model[0], 1, GwPlayer[(s16)D_80109ED0_hey_batter_batter].chr, D_80109EFE_hey_batter_batter);
                D_80109ED2_hey_batter_batter = 3;
                D_80109EDA_hey_batter_batter = 1;
                HuAudFXPlay(0x4D8);
            } else if (D_80109EE0_hey_batter_batter == 0) {
                HuCharTexAnimStart(D_80109EF4_hey_batter_batter->model[0], 1, GwPlayer[(s16)D_80109ED0_hey_batter_batter].chr, D_80109EFC_hey_batter_batter);
                D_80109ED2_hey_batter_batter = 2;
                D_80109EDA_hey_batter_batter = 2;
            }
            D_80109C48_hey_batter_batter++;
            break;
        case 3:
            obj->func = func_80106048_hey_batter_batter;
            break;
    }
}

void func_80106C24_hey_batter_batter(omObjData *obj) {
    WipeCreateOut(0, 20);
    HuAudSeqFadeOut(30);
    HuAudFXFadeOutAll(30);
    obj->func = (void *)func_80106C6C_hey_batter_batter;
}

void func_80106C6C_hey_batter_batter(void) {
    if (WipeStatGet() != 1) {
        osViBlack(0);
        GMesClose();
        HuWinAllKill();
        HuSprResKillAll();
        omOvlReturnEx(1);
    }
}

void func_80106CBC_hey_batter_batter(omObjData *arg0) {
    if (D_800D530C_main == 1) {
        arg0->func = func_80106C24_hey_batter_batter;
    }
}

extern Vec D_80109C4C_hey_batter_batter[];
s16 func_80109A78_hey_batter_batter(s32 file, u16 attr, u16 prio, s16 x, s16 y);
void func_80106FA8_hey_batter_batter(void);

void func_80106CE4_hey_batter_batter(omObjData *obj) {
    s16 i;
    s16 model;

    func_80109A78_hey_batter_batter(0x5D0000, 0x4000, 1000, 160, 120);
    for (i = 0; i < 2; i++) {
        model = ModelRead3(0x5D0003, 0x2A9);
        D_80109F00_hey_batter_batter[i] = model;
        Hu3DModelPosSet(model, D_80109C4C_hey_batter_batter[i].x, D_80109C4C_hey_batter_batter[i].y, D_80109C4C_hey_batter_batter[i].z);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        HmfModelData[model].rot.x = 20.0f;
        D_80109F0C_hey_batter_batter[i] = (u8)(rand8() % 90);
    }
    for (; i < 5; i++) {
        model = ModelRead3(0x5D0003, 0x2A9);
        D_80109F00_hey_batter_batter[i] = model;
        Hu3DModelPosSet(model, D_80109C4C_hey_batter_batter[i].x, D_80109C4C_hey_batter_batter[i].y, D_80109C4C_hey_batter_batter[i].z);
        Hu3DModelScaleSet(model, 2.0f, 2.0f, 2.0f);
        HmfModelData[model].rot.x = 20.0f;
        HmfModelData[model].rot.y = 90.0f;
        D_80109F0C_hey_batter_batter[i] = (u8)(rand8() % 90);
    }
    obj->func = (void *)func_80106FA8_hey_batter_batter;
}

void func_80106FA8_hey_batter_batter(void) {
    s16 i;
    u16 index;
    s16 *timer;
    f32 scale;

    for (i = 0; i < 5; i++) {
        index = D_80109F00_hey_batter_batter[i];
        timer = &D_80109F0C_hey_batter_batter[i];
        scale = sindf(2.0f * *timer);
        HmfModelData[(s16)index].scale.x = HmfModelData[(s16)index].scale.y = HmfModelData[(s16)index].scale.z = scale * 0.5f + 2.0f;
        if ((*timer)++ >= 180.0f) {
            *timer = 0;
        }
    }
}

void func_801070D8_hey_batter_batter(omObjData *obj) {
    obj->model[0] = ModelRead3(0x5D0001, 0x2A9);
    obj->model[1] = ModelRead3(0x5D0002, 0x2A9);
    Hu3DModelPosSet(obj->model[1], 0.0f, 0.0f, -1000.0f);
    obj->func = NULL;
}

void func_80107144_hey_batter_batter(omObjData *obj) {
    s32 chr = GwPlayer[(s16)D_80109ED0_hey_batter_batter].chr;

    obj->model[0] = ModelRead3(D_800A178C_main[chr][0] | D_800A178C_main[chr][2], 0x6A8);
    obj->model[1] = ModelRead3(0x5D0005, 0x6A9);
    obj->model[2] = ModelRead3(9, 0x2A9);
    MotionRead(obj, 0, HuCharDataIdGet(chr, 0));
    MotionRead(obj, 1, HuCharDataIdGet(chr, 0x82));
    MotionRead(obj, 2, HuCharDataIdGet(chr, 0x35));
    MotionRead(obj, 3, HuCharDataIdGet(chr, 0x38));
    MotionRead(obj, 4, HuCharDataIdGet(chr, 0x83));
    MotionRead(obj, 5, HuCharDataIdGet(chr, 1));
    if (chr == 5) {
        MotionRead(obj, 6, 0x5D000A);
    }
    Hu3DModelAttrChange(obj->model[1], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[1], obj->model[0], "item_hook");
    omSetTra(obj, -150.0f, 15.0f, 0.0f);
    omSetRot(obj, 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(obj->model[2], -150.0f, 15.0f, 0.0f);
    GwPlayer[(s16)D_80109ED0_hey_batter_batter].bonusCoin = -1;
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[1]].unk02, 0, 2, 2);
    D_80109ED2_hey_batter_batter = 1;
    D_80109EF8_hey_batter_batter[0] = HuCharTexAnimLoad(obj->model[0], 1, chr, HuCharDataIdGet(chr, 0xAA));
    D_80109EF8_hey_batter_batter[1] = HuSprAnimDataLoad(HuCharDataIdGet(chr, 0xA4));
    D_80109EF8_hey_batter_batter[2] = HuSprAnimDataLoad(HuCharDataIdGet(chr, 0xA5));
    D_80109EF8_hey_batter_batter[3] = HuSprAnimDataLoad(HuCharDataIdGet(chr, 0xA6));
    Hu3DModelDynamicFree(obj->model[0]);
    HuCharTexAnimStart(obj->model[0], 1, GwPlayer[(s16)D_80109ED0_hey_batter_batter].chr, D_80109EF8_hey_batter_batter[0]);
    obj->func = func_80107464_hey_batter_batter;
}

extern s16 D_80109C88_hey_batter_batter;
extern s16 D_80109C8A_hey_batter_batter;
extern s16 D_80109C8C_hey_batter_batter;
extern s16 D_80109EEC_hey_batter_batter;

void func_80107464_hey_batter_batter(omObjData *obj) {
    if (D_80109C88_hey_batter_batter != D_80109ED2_hey_batter_batter) {
        switch (D_80109ED2_hey_batter_batter) {
            case 0:
            case 1:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[D_80109ED2_hey_batter_batter]].unk02, 0, 30, 2);
                break;
            case 2:
                Hu3DMotionCopy(obj->model[0], obj->motion[2]);
                CharVoicePlay(D_800A178C_main[GwPlayer[D_80109ED0_hey_batter_batter].chr][0] | 0x35);
                break;
            case 3:
                Hu3DMotionCopy(obj->model[0], obj->motion[3]);
                CharVoicePlay(D_800A178C_main[GwPlayer[D_80109ED0_hey_batter_batter].chr][0] | 0x38);
                break;
            case 4:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[D_80109ED2_hey_batter_batter]].unk02, 0, 15, 0);
                break;
            case 5:
                Hu3DMotionCopy(obj->model[0], obj->motion[4]);
                Hu3DMotionTimeSet(obj->model[0], D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02);
                Hu3DMotionSpeedSet(obj->model[0], -0.9f);
                break;
            case 6:
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                break;
            case 7:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[5]].unk02, 0, 10, 2);
                break;
            case 8:
                Hu3DMotionCopy(obj->model[0], obj->motion[6]);
                break;
        }
        D_80109C88_hey_batter_batter = D_80109ED2_hey_batter_batter;
    }
    if (D_80109B60_hey_batter_batter == 1) {
        switch (D_80109C8A_hey_batter_batter) {
            case 0:
                D_80109EEC_hey_batter_batter = 1;
                if (GwPlayer[D_80109ED0_hey_batter_batter].chr == 5 && D_80109ED2_hey_batter_batter == 4) {
                    D_80109ED2_hey_batter_batter = 8;
                } else {
                    D_80109ED2_hey_batter_batter = 0;
                }
                Hu3DModelCameraSet(obj->model[1], 0);
                D_80109C8A_hey_batter_batter++;
                break;
            case 1:
                if (D_80109C8C_hey_batter_batter++ >= 45) {
                    D_80109C8A_hey_batter_batter++;
                }
                break;
            case 2:
                if (obj->rot.y > 0.0f) {
                    D_80109ED2_hey_batter_batter = 7;
                    obj->rot.y -= 10.0f;
                } else {
                    D_80109ED2_hey_batter_batter = 0;
                    D_80109C8A_hey_batter_batter++;
                }
                break;
        }
    }
    if (D_80109B60_hey_batter_batter == 2) {
        switch (D_80109C8A_hey_batter_batter) {
            case 0:
                HuAudFXPlay(0x4D0);
                D_80109ED2_hey_batter_batter = 4;
                D_80109C8A_hey_batter_batter++;
                break;
            case 1:
                if (D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 == HmfModelData[obj->model[0]].unk40) {
                    D_80109ED2_hey_batter_batter = 5;
                    D_80109C8A_hey_batter_batter++;
                }
                break;
            case 2:
                if (HmfModelData[obj->model[0]].unk40 <= 3.0f) {
                    D_80109ED2_hey_batter_batter = 1;
                    Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                    Hu3DMotionTimeSet(obj->model[0], 0.0f);
                    D_80109C8A_hey_batter_batter = 0;
                    D_80109B60_hey_batter_batter = 0;
                }
                break;
        }
    }
}

void Hu3DModelHookSet(s16, s16, char *);
void HmfAnimFlagSet(s16, s32, s32);
void func_80107C48_hey_batter_batter(omObjData *obj);

void func_801079D0_hey_batter_batter(omObjData *obj) {
    void *data;
    s16 anim;

    obj->model[0] = ModelRead3(0xA00EE, 0x2A9);
    obj->model[1] = ModelRead3(0x5D0009, 0x2A9);
    obj->model[2] = ModelRead3(9, 0x6A9);
    obj->model[3] = ModelRead3(0x5D0004, 0x2A9);
    obj->model[4] = ModelRead3(9, 0x6A9);
    data = DataRead(0xA0100);
    anim = HmfAnimCreate(HmfModelData[obj->model[0]].hmf, data, 0, "c162n_0_DEF");
    DataClose(data);
    Hu3DModelRemakeStatic(obj->model[0]);
    HmfAnimBankSet(anim, 0);
    HmfAnimFlagSet(anim, 1, 0);
    MotionRead(obj, 0, 0xA00F7);
    MotionRead(obj, 1, 0xA00F6);
    MotionRead(obj, 2, 0xA00F2);
    MotionRead(obj, 3, 0xA00F8);
    MotionRead(obj, 4, 0xA00F9);
    MotionRead(obj, 5, 0xA00FA);
    Hu3DModelAttrChange(obj->model[1], 0x4000, 0x4000);
    Hu3DModelHookSet(obj->model[1], obj->model[0], "c162_000-te2");
    Hu3DModelCameraSet(obj->model[1], 1);
    omSetTra(obj, 0.0f, 5.5f, -1000.0f);
    Hu3DModelPosSet(obj->model[2], 0.0f, 4.0f, -1000.0f);
    Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[0]].unk02, 0, 2, 2);
    D_80109EDA_hey_batter_batter = 0;
    Hu3DModelCameraSet(obj->model[3], 0);
    Hu3DModelCameraSet(obj->model[4], 0);
    obj->func = func_80107C48_hey_batter_batter;
}

void func_80107C48_hey_batter_batter(omObjData *obj) {
    f32 scale;

    if (D_80109C8E_hey_batter_batter != D_80109EDA_hey_batter_batter) {
        switch (D_80109EDA_hey_batter_batter) {
            case 2:
            case 4:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[D_80109EDA_hey_batter_batter]].unk02, 0, 30, 0);
                break;
            case 0:
            case 1:
            case 3:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[D_80109EDA_hey_batter_batter]].unk02, 0, 30, 2);
                break;
            case 5:
                Hu3DMotionShiftSet(obj->model[0], HmfModelData[obj->motion[D_80109EDA_hey_batter_batter]].unk02, 0, 10, 0);
                Hu3DMotionSpeedSet(obj->model[0], 0.0f);
                Hu3DMotionTimeSet(obj->model[0], 0.0f);
                break;
        }
        D_80109C8E_hey_batter_batter = D_80109EDA_hey_batter_batter;
    }
    if (D_80109ED8_hey_batter_batter == 1 && HmfModelData[obj->model[0]].unk40 >= 26.0f) {
        HuAudFXPlay(0x4D1);
        Hu3DModelCameraSet(obj->model[1], 0);
        D_80109EDE_hey_batter_batter = 1;
        D_80109ED8_hey_batter_batter = 0;
        D_80109C98_hey_batter_batter = 30.0f;
        D_80109CA0_hey_batter_batter = (u8)(rand8() % 50) + 100.0f;
    }
    if (D_80109EDE_hey_batter_batter == 1) {
        switch (D_80109C94_hey_batter_batter) {
            case 0:
                Hu3DModelPosSet(obj->model[3], -30.0f, 70.0f, -1015.0f);
                Hu3DModelCameraSet(obj->model[3], 1);
                Hu3DModelCameraSet(obj->model[4], 1);
                D_80109C90_hey_batter_batter = 1.0f;
                D_80109C96_hey_batter_batter = 0;
                D_80109EAE_hey_batter_batter = 0;
                D_80109C94_hey_batter_batter++;
                break;
            case 1:
                HmfModelData[obj->model[3]].pos.z += D_80109C9C_hey_batter_batter / D_80109C98_hey_batter_batter;
                if (HmfModelData[obj->model[3]].pos.y > 50.0f) {
                    HmfModelData[obj->model[3]].pos.y = sindf(90.0f / (D_80109C98_hey_batter_batter / 2.0f) * D_80109C90_hey_batter_batter) * D_80109CA0_hey_batter_batter + 70.0f;
                } else {
                    HmfModelData[obj->model[3]].pos.y = 50.0f;
                }
                HmfModelData[obj->model[3]].rot.x += 30.0f;
                if (D_80109EAE_hey_batter_batter == 0) {
                    if (GwPlayer[D_80109ED0_hey_batter_batter].stat & 1) {
                        if (D_80109C90_hey_batter_batter == D_80109ED6_hey_batter_batter) {
                            D_80109EAE_hey_batter_batter = 1;
                            HuAudFXPlay(0x4D0);
                            D_80109ED2_hey_batter_batter = 4;
                            if (D_80109C98_hey_batter_batter - 11.0f <= D_80109C90_hey_batter_batter &&
                                D_80109C90_hey_batter_batter < D_80109C98_hey_batter_batter - 4.0f) {
                                D_80109CFC_hey_batter_batter = D_80109C98_hey_batter_batter - D_80109C90_hey_batter_batter - 5.0f;
                                D_80109CA4_hey_batter_batter = 1;
                            } else {
                                D_80109CA4_hey_batter_batter = 0;
                            }
                        }
                    } else if (D_800D5558_main[GwPlayer[D_80109ED0_hey_batter_batter].pad] & 0x8000) {
                        D_80109EAE_hey_batter_batter = 1;
                        HuAudFXPlay(0x4D0);
                        D_80109ED2_hey_batter_batter = 4;
                        if (D_80109C98_hey_batter_batter - 11.0f <= D_80109C90_hey_batter_batter &&
                            D_80109C90_hey_batter_batter < D_80109C98_hey_batter_batter - 4.0f) {
                            omVibrate(D_80109ED0_hey_batter_batter, 2, 2, 20);
                            D_80109CFC_hey_batter_batter = D_80109C98_hey_batter_batter - D_80109C90_hey_batter_batter - 5.0f;
                            D_80109CA4_hey_batter_batter = 1;
                        } else {
                            D_80109CA4_hey_batter_batter = 0;
                        }
                    }
                }
                if (D_80109CA4_hey_batter_batter == 1 && ++D_80109C96_hey_batter_batter == 8) {
                    D_80109C94_hey_batter_batter++;
                    break;
                }
                if (HmfModelData[obj->model[3]].pos.z >= 500.0f) {
                    Hu3DModelCameraSet(obj->model[3], 0);
                    D_80109C94_hey_batter_batter++;
                }
                D_80109C90_hey_batter_batter += 1.0f;
                break;
            case 2:
                if (D_80109CA4_hey_batter_batter == 1) {
                    HuAudFXPlay((D_80109CFC_hey_batter_batter == 0 || D_80109CFC_hey_batter_batter == 6) ? 0x4D9 : 0x4D2);
                    HuAudFXPlay(0x4D6);
                    D_80109C94_hey_batter_batter++;
                } else if (D_80109CA4_hey_batter_batter == 0) {
                    D_80109EDE_hey_batter_batter = 2;
                    D_80109ED4_hey_batter_batter = 2;
                    break;
                }
            case 3:
                D_80109EA0_hey_batter_batter = HmfModelData[obj->model[3]].pos.x;
                D_80109EA2_hey_batter_batter = HmfModelData[obj->model[3]].pos.y;
                D_80109EA4_hey_batter_batter = HmfModelData[obj->model[3]].pos.z;
                Hu3DModelPosSet(obj->model[3], D_80109EA0_hey_batter_batter, D_80109EA2_hey_batter_batter, D_80109EA4_hey_batter_batter);
                D_80109EA6_hey_batter_batter = (D_80109CA8_hey_batter_batter[D_80109CFC_hey_batter_batter].x + (u8)(rand8() % 50) - D_80109EA0_hey_batter_batter) / 10.0f;
                D_80109EA8_hey_batter_batter = (D_80109CA8_hey_batter_batter[D_80109CFC_hey_batter_batter].y + (u8)(rand8() % 50) - D_80109EA2_hey_batter_batter) / 10.0f;
                D_80109EAA_hey_batter_batter = (D_80109CA8_hey_batter_batter[D_80109CFC_hey_batter_batter].z - D_80109EA4_hey_batter_batter) / 10.0f;
                D_80109C98_hey_batter_batter = 10.0f;
                D_80109C90_hey_batter_batter = 0.0f;
                D_80109CA0_hey_batter_batter = (u8)(rand8() % 200);
                D_80109C94_hey_batter_batter++;
                D_80109D00_hey_batter_batter = -2.0f;
                D_80109EAC_hey_batter_batter = 0;
            case 4:
            case 6:
                if (D_80109CFC_hey_batter_batter >= 1 && D_80109CFC_hey_batter_batter < 6) {
                    HmfModelData[obj->model[3]].pos.x += D_80109EA6_hey_batter_batter;
                    HmfModelData[obj->model[3]].pos.y += D_80109EA8_hey_batter_batter;
                    HmfModelData[obj->model[3]].pos.z += D_80109EAA_hey_batter_batter;
                    HmfModelData[obj->model[3]].rot.x -= 50.0f;
                    if (D_80109C98_hey_batter_batter == D_80109C90_hey_batter_batter) {
                        HuAudFXPlay(0x4D3);
                        D_80109C94_hey_batter_batter++;
                    } else {
                        D_80109C90_hey_batter_batter += 1.0f;
                    }
                    break;
                }
                if (D_80109EAC_hey_batter_batter == 10) {
                    D_80109EDA_hey_batter_batter = 5;
                }
                if (D_80109CFC_hey_batter_batter == 0) {
                    HmfModelData[obj->model[3]].pos.z = D_80109EA4_hey_batter_batter + sindf(D_80109EAC_hey_batter_batter * 0.75f) * (D_80109EA4_hey_batter_batter + -1300.0f);
                } else {
                    HmfModelData[obj->model[3]].pos.z = D_80109EA4_hey_batter_batter + sindf(D_80109EAC_hey_batter_batter * 0.75f) * (D_80109EA4_hey_batter_batter + -860.0f);
                }
                if (HmfModelData[obj->model[3]].pos.y >= 0.0f) {
                    HmfModelData[obj->model[3]].pos.y += D_80109D00_hey_batter_batter * D_80109D00_hey_batter_batter * ((D_80109D00_hey_batter_batter >= 0.0f) ? -35.0f : 35.0f);
                    if (D_80109D00_hey_batter_batter >= 1.4f) {
                        D_80109D00_hey_batter_batter = 1.4f;
                    } else {
                        D_80109D00_hey_batter_batter += 0.055f;
                    }
                }
                if (D_80109EAC_hey_batter_batter == 75) {
                    Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                }
                if (D_80109EAC_hey_batter_batter == 80) {
                    HuAudFXPlay(0x4D4);
                    Hu3DModelCameraSet(obj->model[1], 1);
                    Hu3DModelCameraSet(obj->model[4], 0);
                    Hu3DModelCameraSet(obj->model[3], 0);
                }
                if (D_80109EAC_hey_batter_batter++ >= 85) {
                    D_80109C94_hey_batter_batter = 5;
                    Hu3DModelCameraSet(obj->model[1], 1);
                }
                break;
            case 5:
                if (D_80109CFC_hey_batter_batter >= 1 && D_80109CFC_hey_batter_batter < 6) {
                    Hu3DModelCameraSet(obj->model[3], 0);
                    Hu3DModelCameraSet(obj->model[4], 0);
                    D_80109ED4_hey_batter_batter = 1;
                    D_80109EF0_hey_batter_batter = D_80109CFC_hey_batter_batter - 1;
                    D_80109EEE_hey_batter_batter = 1;
                } else {
                    D_80109ED4_hey_batter_batter = 2;
                }
                D_80109EDE_hey_batter_batter = 2;
                D_80109C94_hey_batter_batter = 0;
                D_80109C90_hey_batter_batter = 0.0f;
                break;
        }
    }
    scale = 1.0f - HmfModelData[obj->model[3]].pos.y * 0.0005f;
    Hu3DModelPosSet(obj->model[4], HmfModelData[obj->model[3]].pos.x, 10.0f, HmfModelData[obj->model[3]].pos.z);
    Hu3DModelScaleSet(obj->model[4], scale, scale, scale);
}

typedef struct HbbSpr24 {
    /* 0x00 */ u16 model;
    /* 0x02 */ char unk02[0x22];
} HbbSpr24;
typedef struct HbbBaseModels {
    /* 0x00 */ s16 base;
    /* 0x02 */ u16 pad;
} HbbBaseModels;
extern HbbSpr24 *D_800CBB60_main;
extern Vec D_80109D04_hey_batter_batter[];
extern HbbBaseModels D_80109F18_hey_batter_batter[];
extern s16 D_80109F2C_hey_batter_batter[];
s16 SprModelRead(s32 arg0, s32 arg1, s32 arg2);
void HmfSprAnimSet(s16, u16);
void HuParticleFlagSet(s16, s32, s32);
void func_80108D90_hey_batter_batter(omObjData *obj);

void func_80108B48_hey_batter_batter(omObjData *obj) {
    s16 i;
    s16 spr;
    u16 model;
    HbbBaseModels *models;

    for (i = 0; i < 5; i++) {
        (models = &D_80109F18_hey_batter_batter[i])->base = ModelRead3(0x5D0006, 0x6A9);
        Hu3DModelPosSet(models->base, D_80109D04_hey_batter_batter[i].x, D_80109D04_hey_batter_batter[i].y + 1.0f, D_80109D04_hey_batter_batter[i].z);
        models->pad = ModelRead3(0x5D0007, 0x2A9);
        Hu3DModelPosSet(models->pad, D_80109D04_hey_batter_batter[i].x, D_80109D04_hey_batter_batter[i].y, D_80109D04_hey_batter_batter[i].z);
        spr = SprModelRead(0x21002C, 0xA0, 0x10);
        D_80109F2C_hey_batter_batter[i] = model = D_800CBB60_main[spr].model;
        HmfSprAnimSet(spr, D_800A11D0_main[i]);
        Hu3DModelPosSet(model, D_80109D04_hey_batter_batter[i].x, D_80109D04_hey_batter_batter[i].y + 250.0f, D_80109D04_hey_batter_batter[i].z + 2.0f);
        Hu3DModelScaleSet(model, 6.0f, 6.0f, 6.0f);
    }
    obj->model[2] = ModelRead3(9, 0x6A9);
    Hu3DModelCameraSet(obj->model[2], 0);
    obj->model[3] = HuParticleEmitterCreate(0xB0004, 0x6A9);
    HuParticleFlagSet(obj->model[3], 1, 0);
    D_80109EEE_hey_batter_batter = 0;
    obj->func = func_80108D90_hey_batter_batter;
}

extern Vec D_80109BF4_hey_batter_batter[];
extern s32 D_80109D40_hey_batter_batter[];
extern s16 D_80109D90_hey_batter_batter;
extern s16 D_80109D92_hey_batter_batter;
extern s16 D_80109D94_hey_batter_batter;
extern s16 D_80109D96_hey_batter_batter;
extern s16 D_80109D98_hey_batter_batter;

void func_80108D90_hey_batter_batter(omObjData *obj) {
    s16 i = 0;
    f32 scale;

    if (D_80109EEE_hey_batter_batter == 1) {
        D_80109D90_hey_batter_batter = D_80109EF0_hey_batter_batter;
        D_80109D92_hey_batter_batter = D_80109F2C_hey_batter_batter[D_80109D90_hey_batter_batter];
        D_80109EEA_hey_batter_batter[0] = 1;
        for (; i < 5; i++) {
            if (i != D_80109D90_hey_batter_batter) {
                Hu3DModelCameraSet(D_80109F18_hey_batter_batter[i].base, 0);
            }
            Hu3DModelCameraSet(D_80109F2C_hey_batter_batter[i], 0);
        }
        D_80109D98_hey_batter_batter = SprModelRead(D_80109D40_hey_batter_batter[D_800A11D0_main[D_80109D90_hey_batter_batter]], 0xA0, 0x10);
        obj->model[1] = D_800CBB60_main[D_80109D98_hey_batter_batter].model;
        Hu3DModelPosSet(obj->model[1], HmfModelData[D_80109D92_hey_batter_batter].pos.x, HmfModelData[D_80109D92_hey_batter_batter].pos.y, HmfModelData[D_80109D92_hey_batter_batter].pos.z + 1.0f);
        Hu3DModelScaleSet(obj->model[1], 6.0f, 6.0f, 6.0f);
        Hu3DModelCameraSet(obj->model[2], 1);
        Hu3DModelPosSet(obj->model[2], HmfModelData[obj->model[1]].pos.x, 10.0f, HmfModelData[obj->model[1]].pos.z);
        HuParticleFlagSet(obj->model[3], 1, 1);
        HuParticleEmitterParamSet(obj->model[3], 5.0f, 20.0f, 10.0f);
        HuParticleEmitterWidthSet(obj->model[3], 100.0f);
        HuParticleEmitterPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
        omVibrate(D_80109ED0_hey_batter_batter, 2, 2, 20);
        D_80109EEE_hey_batter_batter = 2;
    }
    if (D_80109EEE_hey_batter_batter == 2) {
        HmfModelData[obj->model[1]].pos.y = sindf(D_80109D94_hey_batter_batter * 12.0f) * 10.0f + 250.0f;
        if (D_80109D94_hey_batter_batter++ >= 30) {
            D_80109D94_hey_batter_batter = 0;
        }
    }
    if (D_80109EEE_hey_batter_batter == 3) {
        switch (D_80109D96_hey_batter_batter) {
            case 0:
                HmfModelData[obj->model[1]].pos.y = sindf(D_80109D94_hey_batter_batter * 12.0f) * 10.0f + 250.0f;
                if (HmfModelData[obj->model[1]].pos.y == 250.0f) {
                    D_80109D94_hey_batter_batter = 0;
                    D_80109D96_hey_batter_batter++;
                    HuAudFXPlay(0x4D7);
                }
                if (D_80109D94_hey_batter_batter++ >= 30) {
                    D_80109D94_hey_batter_batter = 0;
                }
                break;
            case 1:
                HmfModelData[obj->model[1]].pos.x = D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].x - sindf(D_80109D94_hey_batter_batter * 3.0f) * (D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].x + 150.0f);
                HmfModelData[obj->model[1]].pos.y = D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].y - sindf(D_80109D94_hey_batter_batter * 3.0f) * (D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].y - 275.0f);
                HmfModelData[obj->model[1]].pos.z = D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].z - sindf(D_80109D94_hey_batter_batter * 3.0f) * (D_80109BF4_hey_batter_batter[D_80109D90_hey_batter_batter].z - 0.0f);
                scale = 6.0f - sindf(D_80109D94_hey_batter_batter * 3.0f) * 4.0f;
                Hu3DModelScaleSet(obj->model[1], scale, scale, scale);
                if (sindf(D_80109D94_hey_batter_batter * 3.0f) == 1.0f) {
                    D_80109D96_hey_batter_batter++;
                } else {
                    D_80109D94_hey_batter_batter++;
                }
                break;
            case 2:
                HmfModelData[obj->model[1]].pos.y = sindf(D_80109D94_hey_batter_batter * 12.0f) * 10.0f + 275.0f;
                if (D_80109D94_hey_batter_batter++ >= 30) {
                    D_80109D94_hey_batter_batter = 0;
                }
                break;
        }
        Hu3DModelPosSet(obj->model[2], HmfModelData[obj->model[1]].pos.x, 10.0f, HmfModelData[obj->model[1]].pos.z);
        HuParticleEmitterPosSet(obj->model[3], HmfModelData[obj->model[1]].pos.x, HmfModelData[obj->model[1]].pos.y, HmfModelData[obj->model[1]].pos.z);
    }
}

void func_8010951C_hey_batter_batter(omObjData *obj) {
    s16 i;

    obj->model[0] = ModelRead3(0xB0006, 0x6A9);
    Hu3DModelCameraSet(obj->model[0], 0);
    for (i = 1; i < 6; i++) {
        obj->model[i] = ModelRead3(0x5D0008, 0x6A9);
        Hu3DModelCameraSet(obj->model[i], 0);
    }
    obj->model[6] = ModelRead3(0xB0006, 0x6A9);
    Hu3DModelCameraSet(obj->model[6], 0);
    D_80109EE6_hey_batter_batter[0] = func_80109B24_hey_batter_batter(0xB0006);
    D_80109EE6_hey_batter_batter[1] = func_80109B24_hey_batter_batter(0x5D0008);
    D_80109EEA_hey_batter_batter[0] = 0;
    D_80109EEA_hey_batter_batter[1] = 0;
    obj->func = func_80109630_hey_batter_batter;
}

extern s16 D_80109EDC_hey_batter_batter;

void func_80109630_hey_batter_batter(omObjData *obj) {
    s16 i;
    s16 index = D_80109EF0_hey_batter_batter;
    HmfModel *model;

    if (D_80109EEA_hey_batter_batter[0] == 1) {
        for (i = 0; i < 5; i++) {
            if (i == index) {
                omSetTra(obj, D_80109BF4_hey_batter_batter[i].x, D_80109BF4_hey_batter_batter[i].y, D_80109BF4_hey_batter_batter[i].z);
                omSetSca(obj, 3.0f, 3.0f, 3.0f);
                Hu3DMotionCopy(obj->model[0], D_80109EE6_hey_batter_batter[0]);
                Hu3DModelCameraSet(obj->model[0], 1);
            } else {
                Hu3DModelPosSet(obj->model[i + 1], D_80109BF4_hey_batter_batter[i].x, D_80109BF4_hey_batter_batter[i].y, D_80109BF4_hey_batter_batter[i].z);
                Hu3DModelScaleSet(obj->model[i + 1], 3.0f, 3.0f, 3.0f);
                Hu3DMotionCopy(obj->model[i + 1], D_80109EE6_hey_batter_batter[1]);
                Hu3DModelCameraSet(obj->model[i + 1], 1);
            }
        }
        D_80109EDC_hey_batter_batter = 1;
        D_80109EEA_hey_batter_batter[0] = 0;
    }
    for (i = 0; i < 7; i++) {
        if (D_800CCF58_main[HmfModelData[obj->model[i]].unk02].unk02 == HmfModelData[obj->model[i]].unk40) {
            Hu3DModelCameraSet(obj->model[i], 0);
        }
    }
    if (D_80109EEA_hey_batter_batter[1] == 1) {
        Hu3DModelPosSet(obj->model[6], -170.0f, 100.0f, 0.0f);
        Hu3DModelScaleSet(obj->model[6], 1.0f, 1.0f, 1.0f);
        Hu3DMotionCopy(obj->model[6], D_80109EE6_hey_batter_batter[0]);
        Hu3DModelCameraSet(obj->model[6], 1);
        D_80109EEA_hey_batter_batter[1] = 0;
    }
}

void func_801098DC_hey_batter_batter(f32 zoom0, Vec rot0, Vec center0, f32 zoom1, Vec rot1, Vec center1, f32 duration, f32 time) {
    f32 angle = 90.0f / duration * time;

    CZoom = zoom0 - sindf(angle) * (zoom0 - zoom1);
    CRot.x = rot0.x - sindf(angle) * (rot0.x - rot1.x);
    CRot.y = rot0.y - sindf(angle) * (rot0.y - rot1.y);
    CRot.z = rot0.z - sindf(angle) * (rot0.z - rot1.z);
    Center.x = center0.x - sindf(angle) * (center0.x - center1.x);
    Center.y = center0.y - sindf(angle) * (center0.y - center1.y);
    Center.z = center0.z - sindf(angle) * (center0.z - center1.z);
    D_80109EB4_hey_batter_batter.zoom = CZoom;
    D_80109EB4_hey_batter_batter.rot = CRot;
    D_80109EB4_hey_batter_batter.center = Center;
}

void espAttrSet(u16, u16);

s16 func_80109A78_hey_batter_batter(s32 file, u16 attr, u16 prio, s16 x, s16 y) {
    s16 id = InitEspriteSlot(espFileLoad(file), 0, 0);

    espAttrSet(id, attr);
    espPriSet(id, prio);
    espPosSet(id, x, y);
    return id;
}

s16 func_80109B24_hey_batter_batter(s32 file) {
    s32 ret = MotionModelRead(file);

    if ((s16)ret < 0) {
        ret = -1;
    }
    return ret;
}
