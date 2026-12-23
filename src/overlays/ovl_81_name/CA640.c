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

void MBDModelKill(Object *object);

typedef struct TelopData {
    s32 state;
    s32 playerNo;
    char unk_08[8];
} TelopData;
static void MBDTelopMain(void);

void sMBDSideBannerProc(void);
typedef struct Name81EffectArgs {
    /* 0x00 */ s32 player;
    /* 0x04 */ s32 imageNo;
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
void MBDTelopPlayerMain(omObjData *obj) {
    s32 i;

    if (obj->rot.y > 0.0f) {
        obj->rot.y = obj->rot.y - 1.0f;
    }

    switch (obj->work[0]) {
        case 0:
            obj->scale.x += 0.2f;
            HuSprScaleSet(mbdTelopSpr1, 0, obj->scale.x, obj->scale.x);
            if (obj->scale.x >= 1.0f) {
                obj->work[0] = 1;
                obj->work[1] = 0xC;
                return;
            }
            break;

        case 1:
            if (obj->work[3] == 6) {
                obj->work[1]--;
                for (i = 0; i < 4; i++) {
                    if (!(GwPlayer[i].stat & 1)) {
                        break;
                    }
                }
                if (i != 4) {
                    for (i = 0; i < 4; i++) {
                        if (!(GwPlayer[i].stat & 1) && (D_800D5558_main[GwPlayer[i].pad] & (A_BUTTON | B_BUTTON))) {
                            obj->work[0] = 2;
                        }
                    }
                } else if (obj->work[1] == 0) {
                    obj->work[0] = 2;
                }
                if (obj->work[2] == 0) {
                    HuSprPosSet(mbdTelopSpr1, 0, 160, (s32)(sindf(obj->rot.x) * 5.0f + 0.5f) + 120);
                    obj->rot.x += 10.0f;
                    if (obj->rot.x >= 360.0f) {
                        obj->rot.x -= 360.0f;
                    }
                } else {
                    obj->work[2]--;
                }
                return;
            }

            if (obj->work[1] != 0) {
                obj->work[1]--;
                return;
            }

            if (!(GwPlayer[obj->work[3]].stat & 1)) {
                if (!(obj->rot.y <= 0.0f)) {
                    if (!(D_800D5558_main[GwPlayer[obj->work[3]].pad] & (A_BUTTON | B_BUTTON))) {
                        return;
                    }
                }
            }
            obj->work[0] = 2;
            return;

        case 2:
            obj->scale.x += 0.2f;
            HuSprScaleSet(mbdTelopSpr1, 0, obj->scale.x, obj->scale.x);
            HuSprAlphaSet(mbdTelopSpr1, 0, (2.0f - obj->scale.x) * 256.0f);
            if (obj->scale.x >= 2.0f) {
                obj->work[0] = 3;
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
            omDelObj(obj);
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
void MBDTelopPlayerCreate(s32 playerNo) {
    omObjData *obj;
    void *data;
    SomeStruct2 files = { { 238, 239, 240, 241, 242, 243, 244, 245 } };

    mbdTelopSpr1 = HuSprGrpCreate(1U, 0);
    data = DataRead(files.unk_00[GwPlayer[playerNo].chr] | 0x130000);
    mbdTelopSpr2[0] = HuSprResRead(data);
    DataClose(data);
    HuSprResSet(mbdTelopSpr1, 0, mbdTelopSpr2[0], 0);
    HuSprPriSet(mbdTelopSpr1, 0, 0x10);
    HuSprAttrSet(mbdTelopSpr1, 0, 0x1000);
    HuSprPosSet(mbdTelopSpr1, 0, 0xA0, 0x78);
    obj = omAddObj(-0x8000, 0U, 0U, -1, MBDTelopPlayerMain);
    mbdTelopObj1 = obj;

    obj->scale.x = 0;
    obj->rot.x = 180.0f;
    obj->rot.y = 150.0f;
    obj->work[2] = 30;
    obj->work[0] = 0;
    obj->work[1] = 12;

    if (mbdTelopObj2 != 0) {
        obj->work[1] = 24;
    }
    obj->work[3] = playerNo;
    if (playerNo >= 2) {
        obj->work[3] = 4;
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

// Show the minigame type banner beside a map position and start that type's list of minigames.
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
    s32 state;
    s32 unused;
    TelopData *work;

    work = HuPrcCurrentGet()->user_data;
    while (1) {
        state = work->state;
        switch (state) {
            case 0:
                HuAudFXPlay(0x10C);
                if (work->playerNo == 0) {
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
                MBDTelopPlayerCreate(work->playerNo);
                work->state++;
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
    telopData->state = 0;
    telopData->playerNo = playerNo;
    return proc;
}

// Drop one letter of the turn start logo into place.
void sMBDTurnStartSprDropProc(void) {
    s32 i = 0;
    s32 *args = HuPrcCurrentGet()->user_data;
    s32 index = args[0];
    UnkBoard4 *set;
    f32 scale;

    HuSprAttrReset(mbdTurnStartSprSet1->group, index, 0x8000);
    HuSprAttrReset(mbdTurnStartSprSet2->group, index, 0x8000);
    for (; i < 0x5D; i += 0x17) {
        set = mbdTurnStartSprSet1;
        scale = (120 - i) / 20.0f + 1.0f;
        HuSprScaleSet(set->group, index, scale, scale);
        HuSprScaleSet(mbdTurnStartSprSet2->group, index, scale, scale);
        HuSprPosSet(mbdTurnStartSprSet1->group, index, mbdTurnStartSprXTbl[index], i);
        HuSprPosSet(mbdTurnStartSprSet2->group, index, mbdTurnStartSprXTbl[index], i);
        HuSprAlphaSet(mbdTurnStartSprSet1->group, index, i * 2);
        HuSprAlphaSet(mbdTurnStartSprSet2->group, index, i * 2);
        HuPrcVSleep();
    }
    HuSprScaleSet(mbdTurnStartSprSet1->group, index, 1.0f, 1.0f);
    HuSprScaleSet(mbdTurnStartSprSet2->group, index, 1.0f, 1.0f);
    HuSprPosSet(mbdTurnStartSprSet1->group, index, mbdTurnStartSprXTbl[index], 92);
    HuSprPosSet(mbdTurnStartSprSet2->group, index, mbdTurnStartSprXTbl[index], 92);
    HuSprAlphaSet(mbdTurnStartSprSet1->group, index, 0x100);
    HuSprAlphaSet(mbdTurnStartSprSet2->group, index, 0x100);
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
    *mbdTurnStartSprSet1->sprites = HuSprResRead(data);
    for (i = 0; i < 7; i++) {
        HuSprResSet(mbdTurnStartSprSet1->group, i, *mbdTurnStartSprSet1->sprites, frames[i]);
        HuSprPriSet(mbdTurnStartSprSet1->group, i, 1);
        HuSprAttrSet(mbdTurnStartSprSet1->group, i, 0x1000);
        HuSprPosSet(mbdTurnStartSprSet1->group, i, mbdTurnStartSprXTbl[i], 92);
        HuSprAttrSet(mbdTurnStartSprSet1->group, i, 0x8000);
    }
    DataClose(data);
    data = DataRead(0x130122);
    mbdTurnStartSprSet2 = MBDSprSetCreate(7, 0);
    *mbdTurnStartSprSet2->sprites = HuSprResRead(data);
    for (i = 0; i < 7; i++) {
        HuSprResSet(mbdTurnStartSprSet2->group, i, *mbdTurnStartSprSet2->sprites, frames[i]);
        HuSprPriSet(mbdTurnStartSprSet2->group, i, 2);
        HuSprAttrSet(mbdTurnStartSprSet2->group, i, 0x1000);
        HuSprPosSet(mbdTurnStartSprSet2->group, i, mbdTurnStartSprXTbl[i], 92);
        HuSprColorSet(mbdTurnStartSprSet2->group, i, 0, 0x15, 0xE9);
        HuSprAttrSet(mbdTurnStartSprSet2->group, i, 0x8000);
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
    *window->sprites = HuSprResRead(data);
    HuSprResSet(window->group, 0, *window->sprites, 0);
    HuSprPriSet(window->group, 0, 1);
    HuSprAttrSet(window->group, 0, 0x1000);
    HuSprPosSet(window->group, 0, 160, 92);
    HuSprScaleSet(window->group, 0, 0.0f, 0.0f);
    HuSprColorSet(window->group, 0, 0xFF, 0xFF, 0);
    HuSprAlphaSet(window->group, 0, 200);
    DataClose(data);
    angle = 0.0f;
    for (scale = 1.0f; scale <= 4.0f; scale += 1.0f) {
        HuSprScaleSet(window->group, 0, scale, scale);
        HuSprZRotSet(window->group, 0, angle);
        angle += 75.0f;
        HuPrcVSleep();
    }
    for (; scale >= 0.0f; scale -= 1.0f) {
        HuSprScaleSet(window->group, 0, scale, scale);
        HuSprZRotSet(window->group, 0, angle);
        angle += 75.0f;
        HuPrcVSleep();
    }
    HuSprAttrSet(window->group, 0, 0x8000);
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
    s32 imageNo = args->imageNo;
    Vec *pos = args->pos;
    Vec *target = args->target;
    s32 mode = args->mode;
    Vec dir;
    s32 files[2] = { 0x130124, 0x130125 };
    s32 offsetX[4][3] = { { 0, 0, -24 }, { 0, 0, 0 }, { 0, 0, 24 }, { 0, 0, 0 } };
    s32 offsetY[4][3] = { { 0, 0, 45 }, { 0, 0, 37 }, { 0, 0, 45 }, { 0, 0, 37 } };
    f32 startEven[4][2] = { { 80.0f, -220.0f }, { -200.0f, 60.0f }, { 240.0f, 440.0f }, { 520.0f, 60.0f } };
    f32 startOdd[4][2] = { { 130.0f, -220.0f }, { -200.0f, 110.0f }, { 190.0f, 440.0f }, { 520.0f, 110.0f } };
    f32 speed[4][2] = { { 0.0f, 32.0f }, { 32.0f, 0.0f }, { 0.0f, -32.0f }, { -32.0f, 0.0f } };
    UnkBoard4 *set;
    void *data;
    f32 angle;
    s32 side;
    s32 i;

    MBDVecDirGet(pos, target, &dir);
    angle = MBDVecAngleGet(&dir) + 45.0f;
    if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    side = angle / 90.0f;
    if (side > 3) {
        side = 3;
    }
    set = MBDSprSetCreate(3, 2);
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
                data = DataRead(imageNo + 0x130126);
                break;
            default:
                data = DataRead(0x130123);
                break;
        }
        set->sprites[i] = HuSprResRead(data);
        HuSprResSet(set->group, i, set->sprites[i], 0);
        HuSprPriSet(set->group, i, 1);
        HuSprAttrSet(set->group, i, 0);
        if (mode == 3) {
            HuSprPosSet(set->group, i, offsetX[side][i], offsetY[side][i]);
        } else {
            HuSprPosSet(set->group, i, 0, offsetY[side][i]);
        }
        DataClose(data);
    }
    HuSprZRotSet(set->group, 0, (side - 1) * 90);
    if (side == 2 || side == 3) {
        HuSprAttrSet(set->group, 1, 1);
    }
    if (side == 3) {
        HuSprAttrSet(set->group, 0, 2);
    }
    if (!(mode & 1)) {
        HuSprPosSet(set->group, 0, startEven[side][0], startEven[side][1]);
        for (i = 0; i < 10; i++) {
            HuSprPosSet(set->group, 0, startEven[side][0] + i * speed[side][0], startEven[side][1] + i * speed[side][1]);
            HuPrcVSleep();
        }
    } else {
        HuSprPosSet(set->group, 0, startOdd[side][0], startOdd[side][1]);
        HuPrcSleep(mode + 2);
        for (i = 0; i < 10; i++) {
            HuSprPosSet(set->group, 0, startOdd[side][0] + i * speed[side][0], startOdd[side][1] + i * speed[side][1]);
            HuPrcVSleep();
        }
    }
    if (!(mode & 1)) {
        HuPrcSleep(15);
    } else {
        HuPrcSleep(12 - mode);
    }
    MBDSprSetKill(set);
    omDelPrcObj(NULL);
}

// Start that panel for a player.
Process *MBDDicePanelCreate(s32 player, s32 imageNo, Vec *pos, Vec *target, s32 checkFlag) {
    Process *process;
    Name81EffectArgs *args;
    s32 flag;

    process = omAddPrcObj(sMBDDicePanelProc, 0, 0x1000, 0x40);
    args = HuMemMemoryAlloc(process->heap, sizeof(Name81EffectArgs));
    process->user_data = args;
    args->player = player;
    args->imageNo = imageNo;
    args->pos = pos;
    args->target = target;
    args->mode = 0;
    if (checkFlag != 0) {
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
            args->imageNo = imageNo;
            args->pos = pos;
            args->target = target;
            args->mode = 1;
            process = omAddPrcObj(sMBDDicePanelProc, 0, 0x1000, 0x40);
            args = HuMemMemoryAlloc(process->heap, sizeof(Name81EffectArgs));
            process->user_data = args;
            args->player = player;
            args->imageNo = imageNo;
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
    s32 yPos[2];
    UnkBoard4 *window;
    void *data;
    s32 offset;
    s32 step;
    s32 i;

    files[0] = 0x130101;
    files[1] = 0x130102;
    yPos[0] = 120;
    yPos[1] = 90;
    window = MBDSprSetCreate(1, 2);
    data = DataRead(files[side]);
    *window->sprites = HuSprResRead(data);
    HuSprResSet(window->group, 0, *window->sprites, 0);
    HuSprPriSet(window->group, 0, 0x2010);
    HuSprAttrSet(window->group, 0, 0);
    DataClose(data);
    offset = 0;
    step = 0;
    for (i = 0; i < 7; i++) {
        HuSprPosSet(window->group, 0, 0xA0, yPos[side] + offset);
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
Process *MBDSideBannerCreate(s32 side) {
    Process *process;
    s32 *work;

    process = omAddPrcObj(sMBDSideBannerProc, 0, 0, 0x40);
    work = HuMemMemoryAlloc(process->heap, 0x10);
    process->user_data = work;
    *work = side;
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
UnkMBGuideData *MBDGuideCreate(u32 *unused0, s32 yOfs) {
    s32 unused1;
    s32 unused2;
    s32 y;
    f32 zero;
    f32 one;
    HmfModel *model;
    HmfModel *matModel;
    Object *obj;
    Process *proc;
    UnkMBGuideData *guide;
    s32 unused3;

    guide = HuMemMemoryAllocTemp(sizeof(UnkMBGuideData));
    if (guide != NULL) {
        obj = MBDModelCreate(0x3E, NULL);
        guide->obj = obj;
        HuVecCopyXYZ(&obj->scale, 1.43f, 1.43f, 1.43f);
        guide->obj->flags |= 1;

        Hu3DModelCameraSet(guide->obj->omObj1->model[0], 2);

        model = &HmfModelData[guide->obj->omObj1->model[0]];
        sincosdf(15.0f, &model->mtx[6], &model->mtx[5]);

        HmfModelData[guide->obj->omObj1->model[0]].mtx[9] = -HmfModelData[guide->obj->omObj1->model[0]].mtx[6];

        matModel = &HmfModelData[guide->obj->omObj1->model[0]];
        matModel->mtx[10] = matModel->mtx[5];

        matModel = &HmfModelData[guide->obj->omObj1->model[0]];
        zero = 0.0f;
        matModel->mtx[14] = zero;
        matModel->mtx[13] = zero;
        matModel->mtx[12] = zero;
        matModel->mtx[11] = zero;
        matModel->mtx[8] = zero;
        matModel->mtx[7] = zero;
        matModel->mtx[4] = zero;
        matModel->mtx[3] = zero;
        matModel->mtx[2] = zero;
        matModel->mtx[1] = zero;

        matModel = &HmfModelData[guide->obj->omObj1->model[0]];
        one = 1.0f;
        matModel->mtx[15] = one;
        matModel->mtx[0] = one;

        proc = omAddPrcObj(MBDGuideMain, 0x4000U, 0, 0);
        guide->unk_04 = proc;
        proc->user_data = guide;

        guide->spriteGroup = 0x69;

        mbdBackCamPos.x = zero;
        mbdBackCamPos.y = zero;
        mbdBackCamPos.z = 120.0f;

        mbdBackCamTarget.x = zero;
        mbdBackCamTarget.y = zero;
        mbdBackCamTarget.z = zero;

        mbdBackCamUp.x = zero;
        mbdBackCamUp.y = one;
        mbdBackCamUp.z = zero;

        mbdBackViewScale.x = 1280.0f;
        mbdBackViewScale.y = 960.0f;
        mbdBackViewScale.z = 511.0f;

        mbdBackViewTrans.x = 240.0f;
        mbdBackViewTrans.y =
            (f32)guide->spriteGroup * 4.0f + 480.0f;
        mbdBackViewTrans.z = 511.5f;

        MBDGuideCameraCreate();

        if (yOfs != 0) {
            y = guide->spriteGroup;
            y = y + 0x5a + yOfs;
            guide->amount = HuWinStyledCreate(0x5b, y, 0x11);
        } else {
            y = guide->spriteGroup;
            y = y + 0x5a + yOfs;
            guide->amount = HuWinStyledCreate(0x4b, y, 0x10);
        }
    }
    return guide;
}

// Remove the guide character.
void MBDGuideKill(UnkMBGuideData *guide) {
    if (guide != NULL) {
        MBDModelKill(guide->obj);
        omDelPrcObj(guide->unk_04);
        HuWinStyledKill(guide->amount);
        HuMemMemoryFreeTemp(guide);
    }
}

// Set the guide's position.
void MBDGuidePosSet(UnkMBGuideData *guide, s16 y, s16 yOfs) {
    s16 x;
    s16 base;

    guide->spriteGroup = y;
    mbdBackViewHeight = (y * 4.0f) + 480.0f;
    if ((yOfs) != 0) {
        x = 0x5B;
        base = 0x50;
        HuWinPosSet(guide->amount, x, guide->spriteGroup + (yOfs + base));
    } else {
        x = 0x4B;
        base = 0x5A;
        HuWinPosSet(guide->amount, x, guide->spriteGroup + (yOfs + base));
    }
}
