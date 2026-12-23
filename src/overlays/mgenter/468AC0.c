#include "common.h"
#include "mgEnter.h"

extern s16 mgEnter_ArrowsMoveF;
extern s16 mgEnter_ArrowLeftX;
extern s16 mgEnter_ArrowRightX;
extern s16 mgEnter_ArrowLeftY;
extern s16 mgEnter_ArrowRightY;

extern u16 mgEnter_ExitF;
extern s16 mgEnter_KeepMusic;
extern u16 D_800D530C_main;
void mgEnter_ExitWait(omObjData *obj);

void mgEnter_PictureKill(void);
extern s16 mgEnter_MgOverlay;
extern s16 mgEnter_ExitKind;
extern s16 mgEnter_MgEvent;

extern s16 D_800D1FE0_main;
extern s16 mgEnter_PadNo;
extern s16 mgEnter_MgNo;
extern u16 D_800A6D46_main[][10];
extern s16 mgEnter_PictureCount;
s16 MgOverlayNumGet(s32);
void mgEnter_DinghySequence(void);
void mgEnter_Sequence(void);
void mgEnter_TargetSequence(void);
void mgEnter_ExitCheck(omObjData *obj);
void mgEnter_CameraUpdate(void);
extern u16 D_800D1F36_main;
extern f32 mgEnter_Fov;
extern f32 mgEnter_Near;
extern f32 mgEnter_Far;

// Set up the screen and start the sequence for the chosen mini-game.
void mgEnter_ScreenInit(void) {
    u32 pictures;

    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(25);
    omInitObjMan(51, 25);
    HuWinInit();
    omSysObjInit();
    omAddObj(10000, 0, 0, -1, mgEnter_ExitCheck);
    HmfLightMaxSet(1);
    mgEnter_Far = 8000.0f;
    mgEnter_Fov = 45.0f;
    mgEnter_Near = 80.0f;
    CRot.x = 354.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 2240.0f;
    Center.x = 0.0f;
    Center.y = 260.0f;
    Center.z = 13.0f;
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    omPrcSetStatBit(omAddPrcObj(mgEnter_CameraUpdate, 0x1100, 0x800, 0), 0xA0);
    WipeCreateIn(0xFF, 16);
    D_800CD280_main = 1;
    Hu3DBGColorSet(0xFF, 0xFF, 0xFF);
    mgEnter_PadNo = D_800D1F36_main;
    mgEnter_ExitKind = 1;
    mgEnter_MgOverlay = MgOverlayNumGet(GwSystem.minigame_index);
    mgEnter_MgEvent = 0;
    mgEnter_MgNo = GwSystem.minigame_index - 1;
    pictures = (D_800A6D46_main[mgEnter_MgNo][0] & 0x3800) >> 11;
    mgEnter_PictureCount = pictures + 1;
    if (mgEnter_PictureCount >= 2) {
        mgEnter_PictureCount = pictures;
    }
    if (mgEnter_MgNo == 70) {
        omAddPrcObj(mgEnter_DinghySequence, 0x3F00, 0x2000, 0);
    } else if (mgEnter_MgNo == 30) {
        omAddPrcObj(mgEnter_TargetSequence, 0x3F00, 0x2000, 0);
    } else {
        omAddPrcObj(mgEnter_Sequence, 0x3F00, 0x2000, 0);
    }
    if (D_800D1FE0_main != 0) {
        GwSystem.show_minigame_explanations = 1;
    } else {
        D_800D1FE0_main++;
    }
    _SetFlag(13);
    HuAudSeqPlay(8);
}

// Go straight on through the overlay call, without showing the screen.
void mgEnter_ScreenSkip(void) {
    Hu3DCamInit(1);
    Hu3DAnimInit(1);
    HmfSprInit(0x19);
    omInitObjMan(0x33, 0x19);
    omOvlHisChg(0, 0x68, 0, 4);
    omOvlCallEx(0x70, 0, 2);
    _SetFlag(0xD);
    D_800D1FE0_main++;
}

extern s16 mgEnter_MessageState;
extern s16 D_800A11E6_main;
extern s16 mgEnter_PictureNo;
extern s16 mgEnter_PictureDir;
extern s16 mgEnter_BoatState;
extern s16 mgEnter_PictureState;
extern s16 mgEnter_ArrowsShow;
extern u16 mgEnter_BoatNo;
extern s16 D_800CB890_main[];
extern u8 D_800CE20A_main;
void mgEnter_ArrowsUpdate(void);
void mgEnter_MessageShow(void);
void mgEnter_CourseNamesShow(void);
void mgEnter_PictureShow(void);
void mgEnter_BoatModelsShow(void);
void mgEnter_ArrowsPosSet(s16 arg0, s16 arg1, s16 arg2, s16 arg3);
void mgEnter_DpadToStick(void);

// Process: the Dizzy Dinghies screen, which picks a course and then a boat.
void mgEnter_DinghySequence(void) {
    s16 size[2];
    s16 win;
    s32 ok;

    mgEnter_PictureNo = D_800A11E6_main;
    if (mgEnter_PictureNo < 0) {
        mgEnter_PictureNo = 0;
    }
    mgEnter_PictureDir = 0;
    mgEnter_BoatState = -1;
    omAddPrcObj(mgEnter_ArrowsUpdate, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_MessageShow, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_CourseNamesShow, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_PictureShow, 0x3F00, 0x800, 0);
    omAddPrcObj(mgEnter_BoatModelsShow, 0x3F00, 0x800, 0);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    mgEnter_MessageState = 0;
    mgEnter_PictureState = 0;
    HuPrcSleep(10);
    HuWinMesMaxSizeGet(3, size, 0x4600, 0x4601, 0x4603);
    win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    HuWinMesSpeedSet(win, 0);
    HuWinPortraitOpen(win);
    mgEnter_BoatNo = 0;
    while (1) {
        HuWinMesSet(win, 0x4600, -1, -1);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        mgEnter_ArrowsPosSet(0x3C, 0x6E, 0x104, 0x6E);
        mgEnter_ArrowsShow = 1;
        while (1) {
            mgEnter_DpadToStick();
            if (D_800CBB6E_main[mgEnter_PadNo] >= 31 || (D_800D5558_main[mgEnter_PadNo] & 1)) {
                HuAudFXPlay(1);
                mgEnter_PictureDir = 1;
                mgEnter_ArrowsShow = 0;
                HuPrcSleep(10);
                mgEnter_ArrowsShow = 1;
            } else if (D_800CBB6E_main[mgEnter_PadNo] < -30 || (D_800D5558_main[mgEnter_PadNo] & 2)) {
                HuAudFXPlay(1);
                mgEnter_PictureDir = -1;
                mgEnter_ArrowsShow = 0;
                HuPrcSleep(10);
                mgEnter_ArrowsShow = 1;
            }
            if (D_800D5558_main[mgEnter_PadNo] & 0x8000) {
                HuAudFXPlay(2);
                D_800A11E6_main = mgEnter_PictureNo;
                D_800CE20A_main = mgEnter_PictureNo;
                break;
            }
            if (D_800D5558_main[mgEnter_PadNo] & 0x4000) {
                HuAudFXPlay(4);
                D_800A11E6_main = -1;
                mgEnter_ExitKind = 0;
                mgEnter_ExitF = 1;
                mgEnter_KeepMusic = 1;
                while (1) {
                    HuPrcVSleep();
                }
            }
            HuPrcVSleep();
        }
        mgEnter_ArrowsShow = 0;
        mgEnter_PictureState = 1;
        mgEnter_BoatState = 0;
        HuPrcSleep(10);
        mgEnter_ArrowsPosSet(0x50, 0x9B, 0xF0, 0x9B);
        mgEnter_ArrowsShow = 1;
        HuWinMesSet(win, 0x4603, -1, -1);
        while (HuWinStatGet(win) != 0) {
            HuPrcVSleep();
        }
        while (1) {
            mgEnter_DpadToStick();
            if (D_800CBB6E_main[mgEnter_PadNo] >= 31 || (D_800D5558_main[mgEnter_PadNo] & 1)) {
                HuAudFXPlay(1);
                if ((s16)++mgEnter_BoatNo >= 3) {
                    mgEnter_BoatNo = 0;
                }
                mgEnter_ArrowsShow = 0;
                HuPrcSleep(10);
                mgEnter_ArrowsShow = 1;
            } else if (D_800CBB6E_main[mgEnter_PadNo] < -30 || (D_800D5558_main[mgEnter_PadNo] & 2)) {
                HuAudFXPlay(1);
                if ((s16)--mgEnter_BoatNo < 0) {
                    mgEnter_BoatNo = 2;
                }
                mgEnter_ArrowsShow = 0;
                HuPrcSleep(10);
                mgEnter_ArrowsShow = 1;
            }
            if (D_800D5558_main[mgEnter_PadNo] & 0x8000) {
                HuAudFXPlay(2);
                ok = 1;
                break;
            }
            if (D_800D5558_main[mgEnter_PadNo] & 0x4000) {
                HuAudFXPlay(4);
                ok = 0;
                break;
            }
            HuPrcVSleep();
        }
        if (ok) {
            break;
        }
        mgEnter_ArrowsShow = 0;
        mgEnter_PictureState = 2;
        mgEnter_BoatState = 1;
        HuPrcSleep(10);
    }
    GwPlayer[0].group = 0;
    D_800CB890_main[2] = mgEnter_BoatNo;
    HuWinKill(win);
    mgEnter_ExitKind = 2;
    mgEnter_MgOverlay = MgOverlayNumGet(GwSystem.minigame_index);
    mgEnter_MgEvent = 0;
    mgEnter_ExitF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

u16 mgEnter_PictureCreate(void);
void mgEnter_PictureLoad(s32);
void mgEnter_GroupsNumber(void);

// Process: the ordinary screen.
void mgEnter_Sequence(void) {
    s16 size[2];
    u16 spr;
    s16 win;
    s16 i;
    s16 btn;

    D_800A11E6_main = -1;
    omAddPrcObj(mgEnter_MessageShow, 0x3F00, 0x800, 0);
    spr = mgEnter_PictureCreate();
    mgEnter_PictureLoad(D_800A6D46_main[mgEnter_MgNo][0] & 0x7FF);
    espPosSet(spr, 0, -100);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    mgEnter_MessageState = 0;
    for (i = 0; i < 11; i++) {
        espPosSet(spr, sindf(i * 9.0f) * 240.0f - 80.0f, 115);
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, size, 0x4607);
    win = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    HuWinMesSpeedSet(win, 0);
    HuWinPortraitOpen(win);
    HuWinMesSet(win, 0x4607, -1, -1);
    while (HuWinStatGet(win) != 0) {
        HuPrcVSleep();
    }
    while (1) {
        btn = D_800D5558_main[mgEnter_PadNo];
        if (btn & 0x8000) {
            HuAudFXPlay(2);
            break;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            mgEnter_ExitKind = 0;
            mgEnter_ExitF = 1;
            mgEnter_KeepMusic = 1;
            while (1) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    mgEnter_GroupsNumber();
    HuWinKill(win);
    mgEnter_ExitKind = 2;
    mgEnter_MgOverlay = MgOverlayNumGet(GwSystem.minigame_index);
    mgEnter_MgEvent = 0;
    mgEnter_ExitF = 1;
    while (1) {
        HuPrcVSleep();
    }
}

typedef struct MgEnterMes {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ s16 len;
    /* 0x0A */ char unk0A[0x16];
    /* 0x20 */ s16 group[0x2A];
} MgEnterMes; // sizeof 0x74

void mgEnter_ControlCodesStrip(u8 *str);

// Process: show the mini-game's text and slide it in.
void mgEnter_MessageShow(void) {
    MgEnterMes mes;
    u8 *text;
    s16 sel;
    s16 i;
    f32 y;

    text = HuStrRead(mgEnter_MgNo + 0x4700);
    mgEnter_ControlCodesStrip(text);
    sel = GMesStrCreateFirst((char *)&mes, (char *)text, 0, -1, -1);
    HuSprPosSet(mes.group[sel], 0, 0, -100);
    HuStrFree(text);
    mgEnter_MessageState = -1;
    y = (mgEnter_PictureCount != 1) ? 28.0f : 44.0f;
    while (TRUE) {
        if (mgEnter_MessageState == 0) {
            for (i = 0; i < 11; i++) {
                HuSprPosSet(mes.group[sel], 0, sindf(i * 9.0f) * 160.0f, y);
                HuPrcVSleep();
            }
            mgEnter_MessageState = -1;
        }
        HuPrcVSleep();
    }
}

// Remove control codes from a message.
void mgEnter_ControlCodesStrip(u8 *str) {
    u8 *src = str;

    while (*src != 0) {
        *str = *src;
        if (*src >= 0x20 || *src == 0x10 || *src == 0x20 || *src == 0x11) {
            str++;
        }
        src++;
    }
    *str = 0;
}

s32 strlen(char *);

// Process: show and scroll the names of the three courses.
void mgEnter_CourseNamesShow(void) {
    MgEnterMes mes[3];
    u8 buf[32];
    u8 *str;
    u8 c;
    s16 cur;
    s16 len;
    s16 n;
    s16 sel;
    s16 i;
    s16 j;
    f32 x;

    cur = mgEnter_PictureNo;
    for (i = 0; i < 3; i++) {
        str = HuStrRead(i + 0x4608);
        len = strlen((char *)str);
        n = 0;
        for (j = 0; j <= len; j++) {
            c = str[j];
            if (c < 0x30 && c != 0x20) {
                continue;
            }
            buf[n++] = c;
        }
        buf[n] = 0;
        sel = GMesStrCreateFirst((char *)&mes[i], (char *)buf, 0, -1, -1);
        HuSprPosSet(mes[i].group[sel], 0, -340, 52);
        mes[i].len = n;
        HuStrFree(str);
    }
    while (TRUE) {
        if (mgEnter_MessageState == 0) {
            for (i = 0; i < 11; i++) {
                x = sindf(i * 9.0f) * 160.0f;
                HuSprPosSet(mes[cur].group[sel], 0, x, 52);
                HuPrcVSleep();
            }
        }
        if (mgEnter_PictureDir != 0) {
            for (i = 1; i < 6; i++) {
                x = (1.0f - cosdf(i * 18.0f)) * 240.0f * mgEnter_PictureDir + 160.0f;
                HuSprPosSet(mes[cur].group[sel], 0, x, 52);
                HuPrcVSleep();
            }
            cur += mgEnter_PictureDir;
            if (cur >= 3) {
                cur = 0;
            }
            if (cur < 0) {
                cur = 2;
            }
            for (i = 1; i < 6; i++) {
                x = -(1.0f - sindf(i * 18.0f)) * 240.0f * mgEnter_PictureDir + 160.0f;
                HuSprPosSet(mes[cur].group[sel], 0, x, 52);
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

typedef struct MgEnterHmfPart {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ char unk26[0x42];
} MgEnterHmfPart; // sizeof 0x68
typedef struct MgEnterIds {
    u8 v[3];
} MgEnterIds;
const MgEnterIds mgEnter_BoatNameOrder = { { 1, 0, 2 } };
const MgEnterIds mgEnter_BoatModelOrder = { { 0, 2, 1 } };
s16 Hu3DObjIndexGet(HmfData *, char *);
s32 HuSign(f32);

// Process: turn the ring of three boats and show the chosen boat's name.
void mgEnter_BoatModelsShow(void) {
    s16 models[3];
    MgEnterMes mes[3];
    char buf[0x20];
    MgEnterIds mesIds;
    MgEnterIds modelIds;
    HmfData *hmf;
    char *str;
    s16 model;
    s16 len;
    s16 n;
    s16 i;
    s16 j;
    s16 c;
    u16 prev;
    f32 angle;
    f32 base;
    f32 dir;
    f32 rot;
    f32 alpha;
    f32 x;

    mesIds = mgEnter_BoatNameOrder;
    modelIds = mgEnter_BoatModelOrder;
    Hu3DFogSet(0x1F4, 0x226, 0xFF, 0xFF, 0xFF);
    for (i = 0; i < 3; i++) {
        model = models[i] = ModelRead3(modelIds.v[i] | 0x670000, 0x2BD);
        Hu3DModelAttrChange(model, 4, 4);
        Hu3DMotionAttrChange(model, 1, 1);
        Hu3DMotionTimeSet(model, (s16)D_800CCF58_main[HmfModelData[model].unk02].unk02 / 2);
        angle = i * 120;
        x = sindf(angle) * 500.0f;
        Hu3DModelPosSet(model, x, 0.0f, cosdf(angle) * 500.0f);
        hmf = HmfModelData[model].hmf;
        ((MgEnterHmfPart *)hmf->unk60)[Hu3DObjIndexGet(hmf, "atama_2")].unk24 = 1;
        HmfModelData[model].rot.x = 20.0f;
    }
    for (i = 0; i < 3; i++) {
        str = HuStrRead((void *)(mesIds.v[i] + 0x4604));
        len = strlen(str);
        n = 0;
        for (c = 0; c <= len; c++) {
            if ((u8)str[c] >= 0x30) {
                buf[n++] = str[c];
            }
        }
        buf[n] = 0;
        HuSprPosSet(mes[i].group[GMesStrCreateFirst((char *)&mes[i], buf, 0, -1, -1)], 0, 0xA0, 0x82);
        len = n;
        mes[i].len = n;
        for (n = 0; len > n; n++) {
            HuSprAlphaSet(mes[i].group[0], n + 1, 0);
        }
        HuStrFree(str);
    }
    base = 0.0f;
    prev = mgEnter_BoatNo;
    rot = 0.0f;
    while (TRUE) {
        switch (mgEnter_BoatState) {
            case 0:
                base = (s16)mgEnter_BoatNo * 120;
                prev = (s16)mgEnter_BoatNo;
                for (j = 0; j < 3; j++) {
                    angle = j * 120;
                    angle += base;
                    x = sindf(angle) * 500.0f;
                    Hu3DModelPosSet(models[j], x, 0.0f, cosdf(angle) * 500.0f);
                }
                for (i = 0; i < 3; i++) {
                    if (HmfModelData[models[i]].pos.z > 0.0f) {
                        Hu3DModelAttrChange(models[i], 4, 0);
                    } else {
                        Hu3DModelAttrChange(models[i], 4, 4);
                    }
                }
                for (i = 0; i < 6; i++) {
                    alpha = i * 51.0f;
                    for (j = 0; j < mes[(s16)mgEnter_BoatNo].len; j++) {
                        HuSprAlphaSet(mes[(s16)mgEnter_BoatNo].group[0], j + 1, alpha);
                    }
                    HuPrcVSleep();
                }
                break;
            case 1:
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrChange(models[i], 4, 4);
                }
                Hu3DModelAttrChange(models[(s16)mgEnter_BoatNo], 4, 0);
                for (i = 0; i < 6; i++) {
                    alpha = i * 51.0f;
                    for (j = 0; j < mes[(s16)mgEnter_BoatNo].len; j++) {
                        HuSprAlphaSet(mes[(s16)mgEnter_BoatNo].group[0], j + 1, 255.0f - alpha);
                    }
                    HuPrcVSleep();
                }
                HuPrcSleep(5);
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrChange(models[i], 4, 4);
                }
                break;
        }
        mgEnter_BoatState = -1;
        if ((s16)prev != (s16)mgEnter_BoatNo) {
            dir = -HuSign((s16)prev - (s16)mgEnter_BoatNo);
            if (((s16)mgEnter_BoatNo == 2 && (s16)prev == 0) || ((s16)mgEnter_BoatNo == 0 && (s16)prev == 2)) {
                dir = -dir;
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrChange(models[i], 4, 0);
            }
            for (i = 1; i < 11; i++) {
                for (j = 0; j < 3; j++) {
                    angle = j * 120;
                    angle += base;
                    angle += i * 12 * dir;
                    x = sindf(angle) * 500.0f;
                    Hu3DModelPosSet(models[j], x, 0.0f, cosdf(angle) * 500.0f);
                    HuMtxRotYF(HmfModelData[models[j]].mtx, rot);
                }
                alpha = i * 25;
                for (j = 0; j < mes[(s16)prev].len; j++) {
                    HuSprAlphaSet(mes[(s16)prev].group[0], j + 1, 255.0f - alpha);
                }
                for (j = 0; j < mes[(s16)mgEnter_BoatNo].len; j++) {
                    HuSprAlphaSet(mes[(s16)mgEnter_BoatNo].group[0], j + 1, alpha);
                }
                rot += 3.0f;
                HuPrcVSleep();
            }
            prev = mgEnter_BoatNo;
            for (i = 0; i < 3; i++) {
                if (HmfModelData[models[i]].pos.z > 0.0f) {
                    Hu3DModelAttrChange(models[i], 4, 0);
                } else {
                    Hu3DModelAttrChange(models[i], 4, 4);
                }
            }
            base = (s16)mgEnter_BoatNo * 120;
        }
        for (j = 0; j < 3; j++) {
            HuMtxRotYF(HmfModelData[models[j]].mtx, rot);
        }
        rot += 3.0f;
        HuPrcVSleep();
    }
}

// Process: the screen that asks for the target score of Mario's Puzzle Party.
void mgEnter_TargetSequence(void) {
    s16 size[2];
    u8 buf[16];
    u16 spr;
    s16 promptWin;
    s16 numberWin;
    s16 target;
    s16 step;
    s16 i;
    u16 btn;
    s32 wrap;

    D_800A11E6_main = -1;
    omAddPrcObj(mgEnter_MessageShow, 0x3F00, 0x800, 0);
    spr = mgEnter_PictureCreate();
    mgEnter_PictureLoad(D_800A6D46_main[mgEnter_MgNo][0] & 0x7FF);
    espPosSet(spr, 0, -100);
    while (WipeStatGet()) {
        HuPrcVSleep();
    }
    mgEnter_MessageState = 0;
    for (i = 0; i < 11; i++) {
        espPosSet(spr, sindf(i * 9.0f) * 240.0f - 80.0f, 100);
        HuPrcVSleep();
    }
    HuWinMesMaxSizeGet(1, size, 0x4601);
    promptWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 180, size[0], size[1], 0);
    for (i = 0; i < 4; i++) {
        buf[i] = 0xA0;
    }
    buf[i] = 0;
    HuWinInsertMesSizeSet((u32)buf, 0);
    HuWinMesMaxSizeGet(1, size, 0x4602);
    numberWin = HuWinPortraitCreate(-1, (320 - size[0]) / 2, 155, size[0], size[1], 0);
    HuWinMesSpeedSet(promptWin, 0);
    HuWinPortraitOpen(promptWin);
    HuWinMesSet(promptWin, 0x4601, -1, -1);
    target = 100;
    mgEnter_TargetNumberShow(numberWin, 100, buf);
    HuWinMesSet(numberWin, 0x4602, -1, -1);
    while (HuWinStatGet(numberWin)) {
        HuPrcVSleep();
    }
    HuWinPortraitOpen(numberWin);
    while (TRUE) {
        btn = D_800D0590_main[mgEnter_PadNo];
        if (btn & 0x800) {
            step = 100;
        } else {
            step = (btn & 0x400) ? -100 : 0;
        }
        wrap = target == 1000;
        if (wrap && step > 0) {
            target = 100;
        } else if (target + step >= 1000) {
            target = 1000;
        } else if (target + step < 100) {
            target = 1000;
        } else {
            target += step;
        }
        if (step != 0) {
            mgEnter_TargetNumberShow(numberWin, target, buf);
            HuWinMesSet(numberWin, 0x4602, -1, -1);
        }
        btn = D_800D5558_main[mgEnter_PadNo];
        if ((s16)D_800D5558_main[mgEnter_PadNo] & 0x8000) {
            HuAudFXPlay(2);
            D_800CB890_main[2] = target;
            break;
        }
        if (btn & 0x4000) {
            HuAudFXPlay(4);
            mgEnter_ExitKind = 0;
            mgEnter_ExitF = 1;
            mgEnter_KeepMusic = 1;
            while (TRUE) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
    mgEnter_GroupsNumber();
    HuWinKill(promptWin);
    HuWinKill(numberWin);
    mgEnter_ExitKind = 2;
    mgEnter_MgOverlay = MgOverlayNumGet(GwSystem.minigame_index);
    mgEnter_MgEvent = 0;
    mgEnter_ExitF = 1;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Put the number into a window.
void mgEnter_TargetNumberShow(s16 win, s16 num, u8 *buf) {
    s16 i;

    sprintf((char *)buf, "%04d", num);
    if (buf[0] == '0') {
        buf[0] = 0x1A;
    }
    for (i = 0; i < 4; i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            buf[i] += 0x70;
        }
    }
    HuWinInsertMesSet(win, (u32)buf, 0);
}

extern f32 mgEnter_PictureY;
void espScaleSet(u16, f32, f32);

// Process: slide, shrink and change the picture.
void mgEnter_PictureShow(void) {
    u16 spr;
    s16 i;
    f32 s;
    f32 x;

    mgEnter_MessageState = -1;
    spr = mgEnter_PictureCreate();
    mgEnter_PictureLoad((s16)((D_800A6D46_main[mgEnter_MgNo][0] & 0x7FF) + mgEnter_PictureNo * 2));
    espDispOff(spr);
    mgEnter_PictureState = -1;
    while (1) {
        switch (mgEnter_PictureState) {
            case 0:
                espDispOn(spr);
                for (i = 0; i < 11; i++) {
                    x = sindf(i * 9.0f) * 240.0f - 80.0f;
                    espPosSet(spr, x, mgEnter_PictureY);
                    HuPrcVSleep();
                }
                mgEnter_PictureState = -1;
                break;
            case 1:
                for (i = 1; i < 11; i++) {
                    s = sindf(i * 9.0f);
                    mgEnter_PictureY = 115.0f - s * 35.0f;
                    espPosSet(spr, 160, mgEnter_PictureY);
                    espScaleSet(spr, 1.0f - s * 0.2f, 1.0f - s * 0.2f);
                    s = 1.0f - s;
                    Hu3DFogSet((s16)(970.0f - s * 100.0f), (s16)(975.0f - s * 100.0f), 0xFF, 0xFF, 0xFF);
                    HuPrcVSleep();
                }
                mgEnter_PictureState = -1;
                break;
            case 2:
                for (i = 1; i < 11; i++) {
                    s = 1.0f - sindf(i * 9.0f);
                    mgEnter_PictureY = 115.0f - s * 35.0f;
                    espPosSet(spr, 160, mgEnter_PictureY);
                    espScaleSet(spr, 1.0f - s * 0.2f, 1.0f - s * 0.2f);
                    s = 1.0f - s;
                    Hu3DFogSet((s16)(970.0f - s * 100.0f), (s16)(975.0f - s * 100.0f), 0xFF, 0xFF, 0xFF);
                    HuPrcVSleep();
                }
                mgEnter_PictureState = -1;
                break;
        }
        if (mgEnter_PictureDir != 0) {
            for (i = 1; i < 6; i++) {
                x = (1.0f - cosdf(i * 18.0f)) * 240.0f * mgEnter_PictureDir + 160.0f;
                espPosSet(spr, x, mgEnter_PictureY);
                HuPrcVSleep();
            }
            mgEnter_PictureNo += mgEnter_PictureDir;
            if (mgEnter_PictureNo >= mgEnter_PictureCount) {
                mgEnter_PictureNo = 0;
            }
            if (mgEnter_PictureNo < 0) {
                mgEnter_PictureNo = mgEnter_PictureCount - 1;
            }
            mgEnter_PictureLoad((s16)((D_800A6D46_main[mgEnter_MgNo][0] & 0x7FF) + mgEnter_PictureNo * 2));
            for (i = 1; i < 6; i++) {
                x = -(1.0f - sindf(i * 18.0f)) * 240.0f * mgEnter_PictureDir + 160.0f;
                espPosSet(spr, x, mgEnter_PictureY);
                HuPrcVSleep();
            }
            mgEnter_PictureDir = 0;
        }
        HuPrcVSleep();
    }
}

// Ask for the arrows to move.
void mgEnter_ArrowsPosSet(s16 leftX, s16 leftY, s16 rightX, s16 rightY) {
    mgEnter_ArrowLeftX = leftX;
    mgEnter_ArrowRightX = rightX;
    mgEnter_ArrowLeftY = leftY;
    mgEnter_ArrowRightY = rightY;
    mgEnter_ArrowsMoveF = 1;
}

// Process: fade the two arrows in and out.
void mgEnter_ArrowsUpdate(void) {
    s8 cur = 0;
    s16 active = 0;
    u16 spr1;
    u16 spr2;
    s16 alpha;
    s16 prev;
    s16 delta;
    s16 id1;
    s16 id2;

    mgEnter_ArrowsShow = 0;
    mgEnter_ArrowsMoveF = 0;
    id1 = espFileLoad(0x140012);
    id2 = espFileLoad(0x140013);
    spr1 = InitEspriteSlot(id1, 0, 1);
    spr2 = InitEspriteSlot(id2, 0, 1);
    espPriSet(spr1, 0x4800);
    espPriSet(spr2, 0x4800);
    espPosSet(spr1, 160, 120);
    espPosSet(spr2, 160, 120);
    espDispOff(spr1);
    espDispOff(spr2);
    alpha = 0;
    delta = 0;
    while (1) {
        HuPrcVSleep();
        if (cur != mgEnter_ArrowsShow) {
            cur = mgEnter_ArrowsShow;
            active = 1;
            delta = (mgEnter_ArrowsShow != 0) ? 63 : -63;
        }
        if (active) {
            prev = alpha;
            alpha += delta;
            if (alpha >= 255) {
                active = 0;
                alpha = 255;
            } else if (alpha <= 0) {
                active = 0;
                alpha = 0;
            }
            if (alpha != 0) {
                if (prev == 0) {
                    espDispOn(spr1);
                    espDispOn(spr2);
                }
                espTPLvlSet(spr1, alpha);
                espTPLvlSet(spr2, alpha);
            } else {
                espDispOff(spr1);
                espDispOff(spr2);
            }
        }
        if (mgEnter_ArrowsMoveF != 0) {
            espPosSet(spr1, mgEnter_ArrowLeftX, mgEnter_ArrowLeftY);
            espPosSet(spr2, mgEnter_ArrowRightX, mgEnter_ArrowRightY);
            mgEnter_ArrowsMoveF = 0;
        }
    }
}

// Number the team groups from 0 before the mini-game starts.
void mgEnter_GroupsNumber(void) {
    s16 type = D_800A6D44_main[mgEnter_MgNo].minigameType;
    s16 i;

    if (type == 1 || type == 2) {
        for (i = 0; i < 4; i++) {
            if (GwPlayer[i].group >= 2) {
                break;
            }
        }
        if (i == 4) {
            return;
        }
        if (type == 2) {
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group != 0) {
                    GwPlayer[i].group = 1;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (GwPlayer[i].group < 2) {
                    GwPlayer[i].group = 0;
                } else {
                    GwPlayer[i].group = 1;
                }
            }
        }
    }
}

// Start the fade out when the screen is done.
void mgEnter_ExitCheck(omObjData *obj) {
    if (mgEnter_ExitF != 0 || D_800D530C_main != 0) {
        WipeCreateOut(0, 8);
        if (mgEnter_KeepMusic == 0) {
            HuAudSeqFadeOut(60);
        }
        obj->func = mgEnter_ExitWait;
    }
}

// Return, or start the mini-game, after the fade.
void mgEnter_ExitWait(omObjData *obj) {
    if (WipeStatGet() == 0) {
        mgEnter_PictureKill();
        HuWinAllKill();
        switch (mgEnter_ExitKind) {
            case 0:
                omOvlReturnEx(1);
                break;
            case 2:
                omOvlCallEx(mgEnter_MgOverlay, mgEnter_MgEvent, 0x111);
                break;
            case 1:
                omOvlGotoEx(mgEnter_MgOverlay, mgEnter_MgEvent, 0x111);
                break;
        }
    }
}
