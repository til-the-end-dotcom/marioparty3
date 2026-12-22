#include "common.h"
#include "ovl_81.h"

extern s16 mbdMapIconStrNo;
extern s16 mbdTelopSpr1;
extern s16 mbdTelopSpr2[2];
extern omObjData *mbdTelopObj1;
extern omObjData *mbdTelopObj2;

extern f32 mbdBackViewHeight;

typedef struct SomeStruct2 {
    u16 unk_00[8];
} SomeStruct2;

void MBDTelopPlayerMain(omObjData *);

extern u8 mbdTelopHideF;
extern u8 mbdTelopFlags;

static void MBDGuideCameraCreate(void);

void MBDModelKill(Object *arg0);

typedef struct TelopData {
    s32 unk_00;
    s32 playerNo;
    char unk_08[8];
} TelopData;
static void MBDTelopMain(void);

void sMBDSideBannerProc(void);
typedef struct Name81EffectArgs {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ Vec *pos;
    /* 0x0C */ Vec *target;
    /* 0x10 */ s32 mode;
    /* 0x14 */ char unk14[0xC];
} Name81EffectArgs; /* size 0x20 */

void sMBDDicePanelProc(void);

extern Vec mbdBackCamPos;
extern Vec mbdBackCamTarget;
extern Vec mbdBackCamUp;
extern Vec mbdBackViewScale;
extern Vec mbdBackViewTrans;

void sMBDTurnStartLogoMain(void);

extern omObjData *mbdTelopObj1;
extern char mbdMapIconStrBuf[];

extern s16 mbdTelopSpr1;
extern s16 mbdTelopSpr2[2];

extern UnkBoard4 *mbdTurnStartSprSet1;
extern UnkBoard4 *mbdTurnStartSprSet2;
extern s16 mbdTurnStartSprXTbl[];

typedef struct Name81Table {
    /* 0x00 */ u8 values[10];
} Name81Table;
extern omObjData *mbdTelopObj2;
extern s16 mbdTelopScaleSpr[2];
extern s16 mbdTelopSpr3[2];
extern s32 mbdTelopTimer;
void MBDTelopLast5Main(omObjData *);

extern char *mbdMapIconFileTbl[];
extern s8 mbdMapIconSprNumTbl[];
extern u8 mbdMapIconOfsXTbl[];
extern s16 mbdMapIconSpr[];
extern s32 mbdMapIconY;
void MBDShopListOpen(s32);
void MBDTelopMgTypeMain(omObjData *);
void MBDCamera3Dto2D(Vec *, Vec2f *);
f32 MBDCameraZoomGet(void);

void MBDVecDirGet(Vec *, Vec *, Vec *);
f32 MBDVecAngleGet(Vec *);

const u32 mbdHelpWinNumFmt[] = { 0x03253264, 0x08000000 };

const char mbdHappeningStr[] = "  HAPPENING!  ";

const char mbdGame1vs1Str[] = "  1 VS 1 GAME ";

// Reset the on-screen banners.
void MBDTelopInit(void) {
    mbdMapIconStrNo = -1;
    mbdTelopFlags = 0;
    mbdTelopSpr1 = -1;
    mbdTelopSpr2[0] = mbdTelopSpr2[1] = -1;
    mbdTelopObj1 = NULL;
    mbdTelopObj2 = NULL;
}

// Remove the on-screen banners.
void MBDTelopClose(void) {
    if (mbdTelopFlags & 0x20) {
        GMesKillAllSpr(mbdMapIconStrBuf);
    }
    if (mbdTelopFlags & 0x10) {
        HuSprGrpKill(mbdTelopSpr1);
        HuSprKill(mbdTelopSpr2[0]);
        HuSprKill(mbdTelopSpr2[1]);
    }
    if (mbdTelopObj1 != NULL) {
        omDelObj(mbdTelopObj1);
        mbdTelopObj1 = NULL;
    }
    if (mbdTelopObj2 != NULL) {
        omDelObj(mbdTelopObj2);
        mbdTelopObj2 = NULL;
    }
    mbdTelopFlags &= ~(0x20 | 0x10);
}

// Animate the last five turns banner.
void MBDTelopLast5Main(omObjData *obj) {
    s32 i;
    f32 scale;

    switch (obj->work[0]) {
        case 0:
            obj->rot.x += 30.0f;
            scale = sindf(obj->rot.x) * 0.5f + 1.0f;
            obj->scale.x = scale;
            HuSprScaleSet(mbdTelopScaleSpr[0], 0, scale, scale);
            if (obj->rot.x >= 360.0f) {
                obj->rot.x -= 360.0f;
            }
            break;
        case 1:
            break;

        case 2:
            for (i = 0; i < 2; i++) {
                if (mbdTelopSpr3[i] != -1) {
                    HuSprKill(mbdTelopSpr3[i]);
                }
                if (mbdTelopScaleSpr[i] != -1) {
                    HuSprGrpKill(mbdTelopScaleSpr[i]);
                }
            }
            mbdTelopObj2 = 0;
            omDelObj(obj);
            break;
    }
}

// Grow the "player's turn" banner, hold it until a button (or a time limit), then fade it.
void MBDTelopPlayerMain(omObjData *arg0) {
    s32 i;

    if (arg0->rot.y > 0.0f) {
        arg0->rot.y = arg0->rot.y - 1.0f;
    }

    switch (arg0->work[0]) {
        case 0:
            arg0->scale.x += 0.2f;
            HuSprScaleSet(mbdTelopSpr1, 0, arg0->scale.x, arg0->scale.x);
            if (arg0->scale.x >= 1.0f) {
                arg0->work[0] = 1;
                arg0->work[1] = 0xC;
                return;
            }
            break;

        case 1:
            if (arg0->work[3] == 6) {
                arg0->work[1]--;
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].stat & 1)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if (!(GwPlayer[i].stat & 1) && (D_800D5558_main[GwPlayer[i].pad] & (A_BUTTON | B_BUTTON))) {
                            arg0->work[0] = 2;
                        }
                    }
                } else if (arg0->work[1] == 0) {
                    arg0->work[0] = 2;
                }
                if (arg0->work[2] == 0) {
                    HuSprPosSet(mbdTelopSpr1, 0, 160, (s32)(sindf(arg0->rot.x) * 5.0f + 0.5f) + 120);
                    arg0->rot.x += 10.0f;
                    if (arg0->rot.x >= 360.0f) {
                        arg0->rot.x -= 360.0f;
                    }
                } else {
                    arg0->work[2]--;
                }
                return;
            }

            if (arg0->work[1] != 0) {
                arg0->work[1]--;
                return;
            }

            if (!(GwPlayer[arg0->work[3]].stat & 1)) {
                if (!(arg0->rot.y <= 0.0f)) {
                    if (!(D_800D5558_main[GwPlayer[arg0->work[3]].pad] & (A_BUTTON | B_BUTTON))) {
                        return;
                    }
                }
            }
            arg0->work[0] = 2;
            return;

        case 2:
            arg0->scale.x += 0.2f;
            HuSprScaleSet(mbdTelopSpr1, 0, arg0->scale.x, arg0->scale.x);
            HuSprAlphaSet(mbdTelopSpr1, 0, (2.0f - arg0->scale.x) * 256.0f);
            if (arg0->scale.x >= 2.0f) {
                arg0->work[0] = 3;
                return;
            }
            break;
        case 3:
            HuSprGrpKill(mbdTelopSpr1);
            HuSprKill(mbdTelopSpr2[0]);
            mbdTelopSpr1 = -1;
            mbdTelopSpr2[0] = -1;
            if (mbdTelopObj2 != NULL) {
                for (i = 0; i < 2; i++) {
                    if (mbdTelopSpr3[i] != -1) {
                        HuSprKill(mbdTelopSpr3[i]);
                    }
                    if (mbdTelopScaleSpr[i] != -1) {
                        HuSprGrpKill(mbdTelopScaleSpr[i]);
                    }
                }
                omDelObj(mbdTelopObj2);
                mbdTelopObj2 = NULL;
            }
            mbdTelopObj1 = NULL;
            omDelObj(arg0);
            break;
    }
}

// Ask the banner to leave.
void MBDTelopHideReq(void) {
    mbdTelopHideF = 1;
}

// Animate the minigame type banner.
void MBDTelopMgTypeMain(omObjData *obj) {
    s32 i;

    if (obj->work[2] != 0) {
        obj->work[2]--;
        return;
    }

    obj->scale.x += 0.05f;
    if (obj->scale.x >= 1.0f) {
        obj->scale.x = 1.0f;
        obj->rot.z += 20.0f;
        if (obj->rot.z >= 360.0f) {
            obj->rot.z -= 360.0f;
        }
    }

    HuSprPosSet(mbdMapIconSpr[mbdMapIconStrNo], 0, (obj->rot.x + 80.0f), (mbdMapIconY + 2.0f * sindf(obj->rot.z)));

    for (i = 1; mbdMapIconSprNumTbl[obj->work[0]] >= i; i++) {
        HuSprAlphaSet(mbdMapIconSpr[mbdMapIconStrNo], i, (obj->scale.x * 256.0f));
    }
}

// Extra banner for the last turns.
void MBDTelopLast5Create(void) {
    Name81Table table = { { 0, 0, 1, 2, 3, 3, 3, 3, 3, 4 } };
    omObjData *obj;
    void *file;

    obj = omAddObj(-0x8000, 0, 0, -1, MBDTelopLast5Main);
    mbdTelopObj2 = obj;
    obj->rot.x = 0.0f;
    if (mbdTelopTimer == 0) {
        mbdTelopScaleSpr[0] = HuSprGrpCreate(1, 0);
        file = DataRead(0x1301E0);
        mbdTelopSpr3[0] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(mbdTelopScaleSpr[0], 0, mbdTelopSpr3[0], 0);
        HuSprPriSet(mbdTelopScaleSpr[0], 0, 0x10);
        HuSprAttrSet(mbdTelopScaleSpr[0], 0, 0x1000);
        HuSprPosSet(mbdTelopScaleSpr[0], 0, 0xA0, 0x32);
        mbdTelopScaleSpr[1] = mbdTelopSpr3[1] = -1;
        obj->work[0] = 1;
    } else {
        mbdTelopScaleSpr[0] = HuSprGrpCreate(1, 0);
        file = DataRead(0x1301DF);
        mbdTelopSpr3[0] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(mbdTelopScaleSpr[0], 0, mbdTelopSpr3[0], table.values[mbdTelopTimer]);
        HuSprPriSet(mbdTelopScaleSpr[0], 0, 0x10);
        HuSprAttrSet(mbdTelopScaleSpr[0], 0, 0x1000);
        HuSprPosSet(mbdTelopScaleSpr[0], 0, 0xA0, 0x32);
        mbdTelopScaleSpr[1] = HuSprGrpCreate(1, 0);
        file = DataRead(0x1301DE);
        mbdTelopSpr3[1] = HuSprResRead(file);
        DataClose(file);
        HuSprResSet(mbdTelopScaleSpr[1], 0, mbdTelopSpr3[1], 0);
        HuSprPriSet(mbdTelopScaleSpr[1], 0, 0x11);
        HuSprAttrSet(mbdTelopScaleSpr[1], 0, 0x1000);
        HuSprPosSet(mbdTelopScaleSpr[1], 0, 0xA0, 0x32);
        obj->work[0] = 0;
    }
}

// Show a player's name banner.
void MBDTelopPlayerCreate(s32 arg0) {
    omObjData *temp_v0_2;
    void *temp_v0;
    SomeStruct2 sp18 = { { 238, 239, 240, 241, 242, 243, 244, 245 } };

    mbdTelopSpr1 = HuSprGrpCreate(1U, 0);
    temp_v0 = DataRead(sp18.unk_00[GwPlayer[arg0].chr] | 0x130000);
    mbdTelopSpr2[0] = HuSprResRead(temp_v0);
    DataClose(temp_v0);
    HuSprResSet(mbdTelopSpr1, 0, mbdTelopSpr2[0], 0);
    HuSprPriSet(mbdTelopSpr1, 0, 0x10);
    HuSprAttrSet(mbdTelopSpr1, 0, 0x1000);
    HuSprPosSet(mbdTelopSpr1, 0, 0xA0, 0x78);
    temp_v0_2 = omAddObj(-0x8000, 0U, 0U, -1, MBDTelopPlayerMain);
    mbdTelopObj1 = temp_v0_2;

    temp_v0_2->scale.x = 0;
    temp_v0_2->rot.x = 180.0f;
    temp_v0_2->rot.y = 150.0f;
    temp_v0_2->work[2] = 30;
    temp_v0_2->work[0] = 0;
    temp_v0_2->work[1] = 12;

    if (mbdTelopObj2 != 0) {
        temp_v0_2->work[1] = 24;
    }
    temp_v0_2->work[3] = arg0;
    if (arg0 >= 2) {
        temp_v0_2->work[3] = 4;
    }
}

// Check whether the player banner is showing.
s32 MBDTelopPlayerCheck(void) {
    return mbdTelopFlags & 4;
}

// Remove the player banner.
void MBDTelopPlayerKill(void) {
    HuSprGrpKill(mbdTelopSpr1);
    HuSprKill(mbdTelopSpr2[0]);
    HuSprKill(mbdTelopSpr2[1]);
    omDelObj(mbdTelopObj1);
    mbdTelopObj1 = NULL;
    mbdTelopFlags &= 0xC3;
}

// Show an icon with a name at a map position.
void MBDMapIconCreate(s32 type, Vec *pos) {
    Vec2f screen;
    omObjData *obj;
    s32 i;

    if (!(mbdTelopFlags & 4)) {
        s32 index = type;

        mbdMapIconStrNo = GMesStrCreateFirst(mbdMapIconStrBuf, mbdMapIconFileTbl[type], 0, 0, 0);
        MBDCamera3Dto2D(pos, &screen);
        mbdMapIconY = screen.y - 24.0f;
        if (MBDCameraZoomGet() == 2.0f) {
            mbdMapIconY -= 10;
        }
        HuSprPosSet(mbdMapIconSpr[mbdMapIconStrNo], 0, (s8)mbdMapIconOfsXTbl[index] + 80, mbdMapIconY);
        for (i = 1; i <= mbdMapIconSprNumTbl[index]; i++) {
            HuSprAlphaSet(mbdMapIconSpr[mbdMapIconStrNo], i, 0);
        }
        mbdTelopObj1 = obj = omAddObj(-0x8000, 0, 0, -1, MBDTelopMgTypeMain);
        obj->scale.x = 0.0f;
        obj->trans.x = 400.0f;
        obj->trans.z = 0.0f;
        obj->rot.x = (s8)mbdMapIconOfsXTbl[index];
        obj->rot.y = 0.0f;
        obj->rot.z = 0.0f;
        obj->work[0] = index;
        obj->work[1] = mbdMapIconStrNo;
        obj->work[2] = 30;
        obj->work[3] = 7;
        mbdTelopFlags = 0x26;
        MBDShopListOpen(type);
    }
}

// Get the state of the minigame type banner.
s32 MBDTelopMgTypeStatGet(void) {
    return mbdTelopFlags & 0xC;
}

// Remove the minigame type banner.
void MBDTelopMgTypeKill(void) {
    omDelObj(mbdTelopObj1);
    mbdTelopObj1 = NULL;
    GMesKillAllSpr(mbdMapIconStrBuf);
    mbdTelopFlags &= 0xC3;
}

// Per-frame update of a banner.
void MBDTelopMain(void) {
    s32 temp_v0;
    s32 temp_v1;
    TelopData *temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;
    while (1) {
        temp_v0 = temp_s0->unk_00;
        switch (temp_v0) {
            case 0:
                HuAudFXPlay(0x10C);
                if (temp_s0->playerNo == 0) {
                    s32 turnsRemaining = GwSystem.total_turns - GwSystem.current_turn;
                    mbdTelopTimer = turnsRemaining;
                    if (turnsRemaining >= 0) {
                        if (turnsRemaining < 5) {
                            MBDTelopLast5Create();
                        } else if (turnsRemaining == 9) {
                            MBDTelopLast5Create();
                        }
                    }
                }
                MBDTelopPlayerCreate(temp_s0->playerNo);
                temp_s0->unk_00++;
                break;
            case 1:
                if (mbdTelopSpr1 == -1) {
                    omDelPrcObj(NULL);
                }
                break;
        }
        HuPrcVSleep();
    }
}

// Show a banner.
Process *MBDTelopCreate(s32 playerNo) {
    Process *proc;
    TelopData *telopData;

    proc = omAddPrcObj(MBDTelopMain, 0, 0, 0x40);
    telopData = HuMemMemoryAlloc(proc->heap, sizeof(TelopData));
    proc->user_data = telopData;
    telopData->unk_00 = 0;
    telopData->playerNo = playerNo;
    return proc;
}

// Drop one letter of the turn start logo into place.
void sMBDTurnStartSprDropProc(void) {
    s32 i = 0;
    s32 *args = HuPrcCurrentGet()->user_data;
    s32 index = args[0];
    UnkBoard4 *owner;
    f32 scale;

    HuSprAttrReset(mbdTurnStartSprSet1->unk_0A, index, 0x8000);
    HuSprAttrReset(mbdTurnStartSprSet2->unk_0A, index, 0x8000);
    for (; i < 0x5D; i += 0x17) {
        owner = mbdTurnStartSprSet1;
        scale = (120 - i) / 20.0f + 1.0f;
        HuSprScaleSet(owner->unk_0A, index, scale, scale);
        HuSprScaleSet(mbdTurnStartSprSet2->unk_0A, index, scale, scale);
        HuSprPosSet(mbdTurnStartSprSet1->unk_0A, index, mbdTurnStartSprXTbl[index], i);
        HuSprPosSet(mbdTurnStartSprSet2->unk_0A, index, mbdTurnStartSprXTbl[index], i);
        HuSprAlphaSet(mbdTurnStartSprSet1->unk_0A, index, i * 2);
        HuSprAlphaSet(mbdTurnStartSprSet2->unk_0A, index, i * 2);
        HuPrcVSleep();
    }
    HuSprScaleSet(mbdTurnStartSprSet1->unk_0A, index, 1.0f, 1.0f);
    HuSprScaleSet(mbdTurnStartSprSet2->unk_0A, index, 1.0f, 1.0f);
    HuSprPosSet(mbdTurnStartSprSet1->unk_0A, index, mbdTurnStartSprXTbl[index], 92);
    HuSprPosSet(mbdTurnStartSprSet2->unk_0A, index, mbdTurnStartSprXTbl[index], 92);
    HuSprAlphaSet(mbdTurnStartSprSet1->unk_0A, index, 0x100);
    HuSprAlphaSet(mbdTurnStartSprSet2->unk_0A, index, 0x100);
    omDelPrcObj(NULL);
}

// Run the turn start logo.
void sMBDTurnStartLogoMain(void) {
    u8 frames[11] = { 0, 1, 2, 2, 3, 4, 5, 2, 1, 6, 2 };
    Process *process;
    UnkBoard4 *window;
    void *data;
    s32 *work;
    s32 i;
    f32 scale;
    f32 angle;

    data = DataRead(0x130121);
    mbdTurnStartSprSet1 = MBDSprSetCreate(7, 0);
    *mbdTurnStartSprSet1->unk_0C = HuSprResRead(data);
    for (i = 0; i < 7; i++) {
        HuSprResSet(mbdTurnStartSprSet1->unk_0A, i, *mbdTurnStartSprSet1->unk_0C, frames[i]);
        HuSprPriSet(mbdTurnStartSprSet1->unk_0A, i, 1);
        HuSprAttrSet(mbdTurnStartSprSet1->unk_0A, i, 0x1000);
        HuSprPosSet(mbdTurnStartSprSet1->unk_0A, i, mbdTurnStartSprXTbl[i], 92);
        HuSprAttrSet(mbdTurnStartSprSet1->unk_0A, i, 0x8000);
    }
    DataClose(data);
    data = DataRead(0x130122);
    mbdTurnStartSprSet2 = MBDSprSetCreate(7, 0);
    *mbdTurnStartSprSet2->unk_0C = HuSprResRead(data);
    for (i = 0; i < 7; i++) {
        HuSprResSet(mbdTurnStartSprSet2->unk_0A, i, *mbdTurnStartSprSet2->unk_0C, frames[i]);
        HuSprPriSet(mbdTurnStartSprSet2->unk_0A, i, 2);
        HuSprAttrSet(mbdTurnStartSprSet2->unk_0A, i, 0x1000);
        HuSprPosSet(mbdTurnStartSprSet2->unk_0A, i, mbdTurnStartSprXTbl[i], 92);
        HuSprColorSet(mbdTurnStartSprSet2->unk_0A, i, 0, 0x15, 0xE9);
        HuSprAttrSet(mbdTurnStartSprSet2->unk_0A, i, 0x8000);
    }
    DataClose(data);
    for (i = 0; i < 7; i++) {
        HuPrcSleep(3);
        process = omAddPrcObj(sMBDTurnStartSprDropProc, 10, 0, 0x40);
        work = HuMemMemoryAlloc(process->heap, 0x10);
        process->user_data = work;
        *work = i;
    }
    HuAudFXPlay(0x1CF);
    data = DataRead(0x130133);
    window = MBDSprSetCreate(1, 0);
    *window->unk_0C = HuSprResRead(data);
    HuSprResSet(window->unk_0A, 0, *window->unk_0C, 0);
    HuSprPriSet(window->unk_0A, 0, 1);
    HuSprAttrSet(window->unk_0A, 0, 0x1000);
    HuSprPosSet(window->unk_0A, 0, 160, 92);
    HuSprScaleSet(window->unk_0A, 0, 0.0f, 0.0f);
    HuSprColorSet(window->unk_0A, 0, 0xFF, 0xFF, 0);
    HuSprAlphaSet(window->unk_0A, 0, 200);
    DataClose(data);
    angle = 0.0f;
    for (scale = 1.0f; scale <= 4.0f; scale += 1.0f) {
        HuSprScaleSet(window->unk_0A, 0, scale, scale);
        HuSprZRotSet(window->unk_0A, 0, angle);
        angle += 75.0f;
        HuPrcVSleep();
    }
    for (; scale >= 0.0f; scale -= 1.0f) {
        HuSprScaleSet(window->unk_0A, 0, scale, scale);
        HuSprZRotSet(window->unk_0A, 0, angle);
        angle += 75.0f;
        HuPrcVSleep();
    }
    HuSprAttrSet(window->unk_0A, 0, 0x8000);
    HuPrcSleep(15);
    MBDSprSetKill(mbdTurnStartSprSet1);
    MBDSprSetKill(mbdTurnStartSprSet2);
    MBDSprSetKill(window);
    omDelPrcObj(NULL);
}

// Start the turn start logo.
Process *MBDTurnStartLogoCreate(void) {
    return omAddPrcObj(sMBDTurnStartLogoMain, 0, 0, 0);
}

// Slide in a panel used when rolling for turn order.
void sMBDDicePanelProc(void) {
    Name81EffectArgs *args = HuPrcCurrentGet()->user_data;
    s32 player = args->player;
    s32 offset = args->unk04;
    Vec *pos = args->pos;
    Vec *target = args->target;
    s32 mode = args->mode;
    Vec dir;
    s32 files[2] = { 0x130124, 0x130125 };
    s32 ofsX[4][3] = { { 0, 0, -24 }, { 0, 0, 0 }, { 0, 0, 24 }, { 0, 0, 0 } };
    s32 ofsY[4][3] = { { 0, 0, 45 }, { 0, 0, 37 }, { 0, 0, 45 }, { 0, 0, 37 } };
    f32 startA[4][2] = { { 80.0f, -220.0f }, { -200.0f, 60.0f }, { 240.0f, 440.0f }, { 520.0f, 60.0f } };
    f32 startB[4][2] = { { 130.0f, -220.0f }, { -200.0f, 110.0f }, { 190.0f, 440.0f }, { 520.0f, 110.0f } };
    f32 speed[4][2] = { { 0.0f, 32.0f }, { 32.0f, 0.0f }, { 0.0f, -32.0f }, { -32.0f, 0.0f } };
    UnkBoard4 *window;
    void *data;
    f32 angle;
    s32 quad;
    s32 i;

    MBDVecDirGet(pos, target, &dir);
    angle = MBDVecAngleGet(&dir) + 45.0f;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    quad = angle / 90.0f;
    if (quad > 3) {
        quad = 3;
    }
    window = MBDSprSetCreate(3, 2);
    for (i = 0; i < 3; i++) {
        if ((mode == 1 || mode == 2) && i == 2) {
            continue;
        }
        if (mode == 3 && i != 2) {
            continue;
        }
        switch (i) {
            case 0:
                data = DataRead(files[player]);
                break;
            case 1:
                data = DataRead(offset + 0x130126);
                break;
            default:
                data = DataRead(0x130123);
                break;
        }
        window->unk_0C[i] = HuSprResRead(data);
        HuSprResSet(window->unk_0A, i, window->unk_0C[i], 0);
        HuSprPriSet(window->unk_0A, i, 1);
        HuSprAttrSet(window->unk_0A, i, 0);
        if (mode == 3) {
            HuSprPosSet(window->unk_0A, i, ofsX[quad][i], ofsY[quad][i]);
        } else {
            HuSprPosSet(window->unk_0A, i, 0, ofsY[quad][i]);
        }
        DataClose(data);
    }
    HuSprZRotSet(window->unk_0A, 0, (quad - 1) * 90);
    if (quad == 2 || quad == 3) {
        HuSprAttrSet(window->unk_0A, 1, 1);
    }
    if (quad == 3) {
        HuSprAttrSet(window->unk_0A, 0, 2);
    }
    if (!(mode & 1)) {
        HuSprPosSet(window->unk_0A, 0, startA[quad][0], startA[quad][1]);
        for (i = 0; i < 10; i++) {
            HuSprPosSet(window->unk_0A, 0, startA[quad][0] + i * speed[quad][0], startA[quad][1] + i * speed[quad][1]);
            HuPrcVSleep();
        }
    } else {
        HuSprPosSet(window->unk_0A, 0, startB[quad][0], startB[quad][1]);
        HuPrcSleep(mode + 2);
        for (i = 0; i < 10; i++) {
            HuSprPosSet(window->unk_0A, 0, startB[quad][0] + i * speed[quad][0], startB[quad][1] + i * speed[quad][1]);
            HuPrcVSleep();
        }
    }
    if (!(mode & 1)) {
        HuPrcSleep(15);
    } else {
        HuPrcSleep(12 - mode);
    }
    MBDSprSetKill(window);
    omDelPrcObj(NULL);
}

// Start that panel for a player.
Process *MBDDicePanelCreate(s32 player, s32 arg1, Vec *pos, Vec *target, s32 arg4) {
    Process *process;
    Name81EffectArgs *args;
    s32 flag;

    process = omAddPrcObj(sMBDDicePanelProc, 0, 0x1000, 0x40);
    args = HuMemMemoryAlloc(process->heap, sizeof(Name81EffectArgs));
    process->user_data = args;
    args->player = player;
    args->unk04 = arg1;
    args->pos = pos;
    args->target = target;
    args->mode = 0;
    if (arg4 != 0) {
        if (player == 0) {
            flag = GWBoardFlagCheck(0x12);
        } else {
            flag = GWBoardFlagCheck(0x13);
        }
        if (flag != 0) {
            args->mode = 2;
            process = omAddPrcObj(sMBDDicePanelProc, 0, 0x1000, 0x40);
            args = HuMemMemoryAlloc(process->heap, sizeof(Name81EffectArgs));
            process->user_data = args;
            args->player = player;
            args->unk04 = arg1;
            args->pos = pos;
            args->target = target;
            args->mode = 1;
            process = omAddPrcObj(sMBDDicePanelProc, 0, 0x1000, 0x40);
            args = HuMemMemoryAlloc(process->heap, sizeof(Name81EffectArgs));
            process->user_data = args;
            args->player = player;
            args->unk04 = arg1;
            args->pos = pos;
            args->target = target;
            args->mode = 3;
        }
    }
    return process;
}

// Animate one player's side banner.
void sMBDSideBannerProc(void) {
    s32 side = *(s32 *)HuPrcCurrentGet()->user_data;
    s32 files[2];
    s32 ys[2];
    UnkBoard4 *window;
    void *data;
    s32 offset;
    s32 step;
    s32 i;

    files[0] = 0x130101;
    files[1] = 0x130102;
    ys[0] = 120;
    ys[1] = 90;
    window = MBDSprSetCreate(1, 2);
    data = DataRead(files[side]);
    *window->unk_0C = HuSprResRead(data);
    HuSprResSet(window->unk_0A, 0, *window->unk_0C, 0);
    HuSprPriSet(window->unk_0A, 0, 0x2010);
    HuSprAttrSet(window->unk_0A, 0, 0);
    DataClose(data);
    offset = 0;
    step = 0;
    for (i = 0; i < 7; i++) {
        HuSprPosSet(window->unk_0A, 0, 0xA0, ys[side] + offset);
        if (side == 0) {
            offset -= step;
        } else {
            offset += step;
        }
        step += 2;
        HuPrcVSleep();
    }
    HuPrcSleep(20);
    MBDSprSetKill(window);
    omDelPrcObj(NULL);
}

// Start a side banner.
Process *MBDSideBannerCreate(s32 arg0) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(sMBDSideBannerProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = arg0;
    return process;
}

// Set up the camera used by the guide.
static void MBDGuideCameraCreate(void) {
    Hu3DCamSetPerspective(1, 40.0f, 80.0f, 8000.0f);
    Hu3DCamSetPositionOrientation(1, &mbdBackCamPos, &mbdBackCamTarget, &mbdBackCamUp);
    Hu3DCamUpdateMtx(1);
    CameraViewportSet(1, &mbdBackViewScale, &mbdBackViewTrans);
}

// Per-frame update of the guide character.
void MBDGuideMain(void) {
    while (1) {
        MBDGuideCameraCreate();
        HuPrcVSleep();
    }
}

// Make the guide model on its own camera, with a message window beside it.
UnkMBGuideData *MBDGuideCreate(u32 *arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a2;
    s32 var_a1;
    f32 var_f0;
    f32 var_f1;
    HmfModel *temp_a2;
    HmfModel *temp_hmf;
    Object *temp_v0_2;
    Process *temp_v0_7;
    UnkMBGuideData *temp_v0;
    s32 temp;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(UnkMBGuideData));
    if (temp_v0 != NULL) {
        temp_v0_2 = MBDModelCreate(0x3E, NULL);
        temp_v0->obj = temp_v0_2;
        HuVecCopyXYZ(&temp_v0_2->scale, 1.43f, 1.43f, 1.43f);
        temp_v0->obj->flags |= 1;

        Hu3DModelCameraSet(temp_v0->obj->omObj1->model[0], 2);

        temp_a2 = &HmfModelData[temp_v0->obj->omObj1->model[0]];
        sincosdf(15.0f, &temp_a2->mtx[6], &temp_a2->mtx[5]);

        HmfModelData[temp_v0->obj->omObj1->model[0]].mtx[9] = -HmfModelData[temp_v0->obj->omObj1->model[0]].mtx[6];

        temp_hmf = &HmfModelData[temp_v0->obj->omObj1->model[0]];
        temp_hmf->mtx[10] = temp_hmf->mtx[5];

        temp_hmf = &HmfModelData[temp_v0->obj->omObj1->model[0]];
        var_f0 = 0.0f;
        temp_hmf->mtx[14] = var_f0;
        temp_hmf->mtx[13] = var_f0;
        temp_hmf->mtx[12] = var_f0;
        temp_hmf->mtx[11] = var_f0;
        temp_hmf->mtx[8] = var_f0;
        temp_hmf->mtx[7] = var_f0;
        temp_hmf->mtx[4] = var_f0;
        temp_hmf->mtx[3] = var_f0;
        temp_hmf->mtx[2] = var_f0;
        temp_hmf->mtx[1] = var_f0;

        temp_hmf = &HmfModelData[temp_v0->obj->omObj1->model[0]];
        var_f1 = 1.0f;
        temp_hmf->mtx[15] = var_f1;
        temp_hmf->mtx[0] = var_f1;

        temp_v0_7 = omAddPrcObj(MBDGuideMain, 0x4000U, 0, 0);
        temp_v0->unk_04 = temp_v0_7;
        temp_v0_7->user_data = temp_v0;

        temp_v0->spriteGroup = 0x69;

        mbdBackCamPos.x = var_f0;
        mbdBackCamPos.y = var_f0;
        mbdBackCamPos.z = 120.0f;

        mbdBackCamTarget.x = var_f0;
        mbdBackCamTarget.y = var_f0;
        mbdBackCamTarget.z = var_f0;

        mbdBackCamUp.x = var_f0;
        mbdBackCamUp.y = var_f1;
        mbdBackCamUp.z = var_f0;

        mbdBackViewScale.x = 1280.0f;
        mbdBackViewScale.y = 960.0f;
        mbdBackViewScale.z = 511.0f;

        mbdBackViewTrans.x = 240.0f;
        mbdBackViewTrans.y =
            (f32)temp_v0->spriteGroup * 4.0f + 480.0f;
        mbdBackViewTrans.z = 511.5f;

        MBDGuideCameraCreate();

        if (arg1 != 0) {
            var_a1 = temp_v0->spriteGroup;
            var_a1 = var_a1 + 0x5a + arg1;
            temp_v0->amount = HuWinStyledCreate(0x5b, var_a1, 0x11);
        } else {
            var_a1 = temp_v0->spriteGroup;
            var_a1 = var_a1 + 0x5a + arg1;
            temp_v0->amount = HuWinStyledCreate(0x4b, var_a1, 0x10);
        }
    }
    return temp_v0;
}

// Remove the guide character.
void MBDGuideKill(UnkMBGuideData *arg0) {
    if (arg0 != NULL) {
        MBDModelKill(arg0->obj);
        omDelPrcObj(arg0->unk_04);
        HuWinStyledKill(arg0->amount);
        HuMemMemoryFreeTemp(arg0);
    }
}

// Set the guide's position.
void MBDGuidePosSet(UnkMBGuideData *arg0, s16 arg1, s16 arg2) {
    s16 var1;
    s16 var2;

    arg0->spriteGroup = arg1;
    mbdBackViewHeight = (arg1 * 4.0f) + 480.0f;
    if ((arg2) != 0) {
        var1 = 0x5B;
        var2 = 0x50;
        HuWinPosSet(arg0->amount, var1, arg0->spriteGroup + (arg2 + var2));
    } else {
        var1 = 0x4B;
        var2 = 0x5A;
        HuWinPosSet(arg0->amount, var1, arg0->spriteGroup + (arg2 + var2));
    }
}
