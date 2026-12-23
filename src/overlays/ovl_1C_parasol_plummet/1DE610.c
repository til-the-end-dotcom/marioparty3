#include "common.h"
#include "parasolPlummet.h"

extern UnkSlotSynch20 *D_8010DF5C_slot_synch;
extern UnkSlotSynch10 *D_8010DF90_slot_synch;

extern omObjData *parasolPlummet_VehicleObj;
void parasolPlummet_VehicleUpdate(omObjData *);
void parasolPlummet_VehicleMove(void);

extern u8 parasolPlummet_ThrowerActive[];
extern f32 parasolPlummet_ThrowerStartY;
extern f32 parasolPlummet_ThrowerDelay;
extern s32 parasolPlummet_ThrowerSide;
void parasolPlummet_ThrowerCreate(s32);
void parasolPlummet_ThrowerSpawn(void);

s32 omCameraViewAdd(void);
extern s32 parasolPlummet_CameraNo;

void parasolPlummet_ParasolOpen(omObjData *);
u16 parasolPlummet_ComButtonGet(omObjData *);

s32 MgFlowStateGet();

void *HuMemAllocTag(s32 size, s16 tag);
void parasolPlummet_ThrowerUpdate(omObjData *);
extern omObjData *parasolPlummet_ThrowerObj[];

extern u8 parasolPlummet_State;

void espAttrSet(u16, u16);
void espScaleSet(u16, f32, f32);
extern f32 parasolPlummet_BgSpeed;
extern omObjData *parasolPlummet_BgObj;
void parasolPlummet_BgScroll(void);
void parasolPlummet_BgUpdate(omObjData *);

extern u16 parasolPlummet_CloudSprite[];
extern u8 parasolPlummet_CloudActive[];
void espDispOff(u16);

extern u8 D_800EBEB0_minigame[];
extern u8 parasolPlummet_FlowData[];
extern s8 parasolPlummet_ThrowFlag;
extern omObjData *parasolPlummet_PlayerObj[4];
extern u16 parasolPlummet_FinishFlag;
extern f32 parasolPlummet_StartSlotUsed[4];
extern s16 parasolPlummet_GetEffect;
s16 HuParticleBurstCreate(s32, s32);
void Hu3DGridHitListInit(void *, s32);
void MgFlowInit(void *);
void parasolPlummet_CameraInit(f32, f32, f32, f32, f32, f32, f32);
void parasolPlummet_Main(omObjData *);
void parasolPlummet_PlayerCreate(s32);
void parasolPlummet_VehicleCreate(void);
void parasolPlummet_BgCreate(omObjData *);
void parasolPlummet_CloudSpawn(void);
void parasolPlummet_SideCreate(omObjData *);
void parasolPlummet_ThrowerInit(void);
void parasolPlummet_ItemInit(void);
void parasolPlummet_CoinDispCreate(void);

extern SprModelEntry *D_800CBB60_main;

extern s32 parasolPlummet_CharDir[];
extern const ParasolIntTbl8 parasolPlummet_CharModelFile;
extern s16 parasolPlummet_CoinDigitSprite[12];
extern s16 parasolPlummet_CoinDigitFile;
extern s16 parasolPlummet_FaceFile[4];
extern s16 parasolPlummet_FaceSprite[4];
extern s16 parasolPlummet_CoinIconFile;
extern s16 parasolPlummet_CoinIconSprite[4];
extern s16 parasolPlummet_CrossFile;
extern s16 parasolPlummet_CrossSprite[4];
void espAnimFrameSet(u16, u16, u16);
void espAnimTypeSet(u16, u16);
omObjData *CharVoicePlay(u32);
void parasolPlummet_CoinDispUpdate(void);
extern f32 parasolPlummet_ThrowY;
extern omObjData *parasolPlummet_ItemObj[18];
extern s32 parasolPlummet_ThrowerNo;
extern f32 parasolPlummet_SideSpeed;
extern u8 parasolPlummet_SideUnused;
extern s16 parasolPlummet_ItemModel[];
s16 HmfSprModelLink(s16, s32);
void Hu3DCamScreenTo3D(s16, f32, Vec2f *, Vec2f *);
void espAttrReset(u16, u16);
s32 parasolPlummet_ComStickGet(omObjData *);
f32 parasolPlummet_ItemDistGet(omObjData *, s32);
void parasolPlummet_SideUpdate(omObjData *);
void parasolPlummet_SideScroll(void);
void parasolPlummet_ItemThrow(s32);
void parasolPlummet_ItemUpdate(omObjData *);

// Set up the screen, camera, models and processes.
void parasolPlummet_Init(void) {
    omObjData *obj;
    s32 i;

    omInitObjMan(40, 10);
    Hu3DAnimInit(16);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    HmfSprInit(0x40);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    parasolPlummet_CameraInit(2500.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    omOutView(obj);
    Hu3DBGColorSet(0, 0, 0);
    MgFlowInit(parasolPlummet_FlowData);
    WipeCreateIn(0xFF, 16);
    for (i = 0; i < 4; i++) {
        parasolPlummet_StartSlotUsed[i] = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        parasolPlummet_PlayerObj[i] = NULL;
        parasolPlummet_PlayerCreate(i);
    }
    parasolPlummet_VehicleCreate();
    omAddObj(80, 0, 0, -1, parasolPlummet_BgCreate);
    omAddObj(80, 0, 0, -1, parasolPlummet_SideCreate);
    omAddObj(80, 0, 0, -1, parasolPlummet_Main);
    omAddPrcObj(parasolPlummet_CloudSpawn, 80, 0x2000, 0);
    parasolPlummet_ThrowerInit();
    parasolPlummet_ItemInit();
    parasolPlummet_ThrowFlag = 0;
    parasolPlummet_FinishFlag = 0;
    parasolPlummet_CoinDispCreate();
    parasolPlummet_GetEffect = HuParticleBurstCreate(0x2A9, 4);
}

u8 MgFlowUpdate(omObjData *);
u16 MgFlowTimeGet(void);
void HuAudFXStopAll(void);
void parasolPlummet_Exit(void);
void parasolPlummet_ParasolClose(omObjData *);
void parasolPlummet_BlinkEnd(omObjData *);
void parasolPlummet_StunEnd(omObjData *);

// Follow the flow state: music, unlocking the players, ranking them at the finish, leaving.
void parasolPlummet_Main(omObjData *obj) {
    s32 index[4];
    f32 x[4];
    ParasolPlayerWork *work;
    f32 tmpX;
    s32 tmp;
    s32 i;
    s32 j;

    if (D_800D530C_main != 0) {
        HuAudFXStopAll();
        HuAudSeqFadeOut(30);
        WipeCreateOut(0, 20);
    }
    parasolPlummet_State = MgFlowUpdate(obj);
    switch (parasolPlummet_State) {
        case 0:
            if (MgFlowTimeGet() == 20) {
                HuAudFXPlay(0x3E5);
            }
            if (MgFlowTimeGet() == 150) {
                HuAudSeqPlay(0x33);
            }
            break;
        case 1:
            break;
        case 2:
            if (parasolPlummet_FinishFlag == 0) {
                for (i = 0; i < 4; i++) {
                    work = parasolPlummet_PlayerObj[i]->data;
                    if (!(work->flags & 1)) {
                        work->flags |= 1;
                    }
                }
                parasolPlummet_FinishFlag++;
            }
            break;
        case 3:
            work = parasolPlummet_PlayerObj[0]->data;
            if (!(work->flags & 0x40)) {
                for (i = 0; i < 4; i++) {
                    work = parasolPlummet_PlayerObj[i]->data;
                    x[i] = work->pos.x;
                    index[i] = i;
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        if (x[i] < x[j]) {
                            tmpX = x[i];
                            x[i] = x[j];
                            x[j] = tmpX;
                            tmp = index[i];
                            index[i] = index[j];
                            index[j] = tmp;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    work = parasolPlummet_PlayerObj[i]->data;
                    work->rank = index[i];
                }
            }
            for (i = 0; i < 4; i++) {
                work = parasolPlummet_PlayerObj[i]->data;
                if (!(work->flags & 0x40)) {
                    parasolPlummet_BlinkEnd(parasolPlummet_PlayerObj[i]);
                    parasolPlummet_StunEnd(parasolPlummet_PlayerObj[i]);
                    parasolPlummet_StunEnd(parasolPlummet_PlayerObj[i]);
                    work->flags = (work->flags | 0x40) & ~1;
                    parasolPlummet_ParasolClose(parasolPlummet_PlayerObj[i]);
                }
            }
            parasolPlummet_FlowData[6] = 9;
            if (MgFlowTimeGet() == 135) {
                HuAudSeqPlay(0x66);
            }
            break;
        case 4:
            break;
        case 5:
            WipeCreateOut(0, 20);
            obj->func = parasolPlummet_Exit;
            break;
    }
}

// Return to the previous overlay once the screen has faded out.
void parasolPlummet_Exit(void) {
    if (WipeStatGet() == 0) {
        omOvlReturnEx(1);
    }
}

const ParasolIntTbl8 parasolPlummet_CharUnusedFile = { { 162, 162, 162, 162, 162, 162, 162, 3 } }; // not used

const ParasolIntTbl8 parasolPlummet_CharModelFile = { { 161, 161, 161, 161, 161, 161, 161, 1 } }; // model file number of each character

typedef struct ParasolAnimTbl {
    s32 v[8][7];
} ParasolAnimTbl;

extern const ParasolIntTbl8 parasolPlummet_CharUnusedFile;
void parasolPlummet_PlayerUpdate(omObjData *);

// Create a player's object: character, motions and parasol, in a random start slot.
void parasolPlummet_PlayerCreate(s32 player) {
    ParasolIntTbl8 unused = parasolPlummet_CharUnusedFile;
    ParasolIntTbl8 files = parasolPlummet_CharModelFile;
    ParasolAnimTbl anims = {
        {
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
            { 0, 68, 69, 4, 70, 47, 54 },
        },
    };
    omObjData *obj;
    ParasolPlayerWork *work;
    s32 dir;
    s32 file;
    s32 slot;
    s32 i;
    s16 chr;

    obj = omAddObj(80, 5, 10, -1, parasolPlummet_PlayerUpdate);
    obj->data = HuMemAllocTag(sizeof(ParasolPlayerWork), 0x7918);
    parasolPlummet_PlayerObj[player] = obj;
    work = obj->data;
    work->pos.x = 0.0f;
    work->pos.y = 0.0f;
    work->pos.z = 0.0f;
    work->angle = 0.0f;
    work->speedY = 0.0f;
    work->finishFallSpeed = 0.0f;
    work->jumpSpeed = 0.0f;
    work->push = 0.0f;
    work->player = player;
    work->openF = 1;
    work->cpuWait = 0;
    work->blinkTimer = 0;
    work->hurtTimer = 0;
    work->timer = 0;
    work->stunTimer = 0;
    work->tilt = 0.0f;
    work->flags = 0x20;
    chr = GwPlayer[player].chr;
    dir = parasolPlummet_CharDir[chr] << 16;
    file = files.v[chr];
    while (TRUE) {
        slot = rand8() & 3;
        if (parasolPlummet_StartSlotUsed[slot] == 0.0f) {
            work->rank = slot;
            parasolPlummet_StartSlotUsed[slot] += 1.0f;
            break;
        }
    }
    obj->model[0] = ModelRead3(dir | file, 0x6D9);
    omSetTra(obj, work->pos.x, work->pos.y, work->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    for (i = 0; i < 7; i++) {
        MotionRead(obj, i, HuCharDataIdGet(chr, anims.v[chr][i]));
    }
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    obj->model[1] = ModelRead3(0x3D0006, 0x6C9);
    Hu3DModelPosSet(obj->model[1], work->pos.x, work->pos.y, work->pos.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[1], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    MotionRead(obj, 8, 0x3D0000);
    Hu3DMotionCopy(obj->model[1], obj->motion[8]);
    Hu3DMotionAttrChange(obj->model[1], 2, 2);
    MotionRead(obj, 9, 0x3D0001);
    obj->model[2] = ModelRead3(0x3D0007, 0x6D9);
    Hu3DModelPosSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(obj->model[2], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(obj->model[2], 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrChange(obj->model[2], 4, 4);
    switch (GwPlayer[player].chr) {
        case 1:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "ru_DEF");
            break;
        case 2:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "pi_DEF");
            break;
        case 3:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "yo_DEF");
            break;
        case 4:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "wa_DEF");
            break;
        case 5:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "do_DEF");
            break;
        case 6:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "waru_DEF");
            break;
        case 7:
            Hu3DModelTexReplace(obj->model[1], "ma01_DEF", "di_DEF");
            break;
    }
    Hu3DModelRemakeStatic(obj->model[1]);
    Hu3DModelDynamicFree(obj->model[1]);
}

typedef struct ParasolBodyWork {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ char unk10[4];
    /* 0x14 */ s32 flags;
    /* 0x18 */ s32 timer;
    /* 0x1C */ char unk1C[0xC];
    /* 0x28 */ f32 speedY;
    /* 0x2C */ f32 jumpSpeed;
    /* 0x30 */ f32 finishFallSpeed;
    /* 0x34 */ char unk34[0x18];
    /* 0x4C */ s32 rank;
} ParasolBodyWork;

void parasolPlummet_HurtUpdate(omObjData *);
void parasolPlummet_PlayerMove(omObjData *);
void parasolPlummet_PlayerInput(omObjData *);
void parasolPlummet_TiltUpdate(omObjData *);
void parasolPlummet_PlayerHitCheck(omObjData *);
void parasolPlummet_PlayerEnterExit(omObjData *);
void parasolPlummet_BumpMove(omObjData *);
void parasolPlummet_BlinkUpdate(omObjData *);
void parasolPlummet_StunStart(omObjData *);
void parasolPlummet_StunUpdate(omObjData *);

// Per-frame player update: position, rising or falling, screen limits, then the other player updates.
void parasolPlummet_PlayerUpdate(omObjData *obj) {
    Vec2f screen;
    Vec world;
    f32 startX[4] = { -450.0f, -150.0f, 150.0f, 450.0f };
    ParasolBodyWork *work = obj->data;
    f32 dx;
    f32 dy;
    s32 flags;
    s32 y;

    dx = -sindf(work->angle) * 80.0f;
    dy = cosdf(work->angle) * 80.0f;
    omSetTra(obj, work->pos.x - dx, work->pos.y - dy, work->pos.z);
    omSetRot(obj, 0.0f, 0.0f, work->angle);
    Hu3DModelPosSet(obj->model[1], work->pos.x - dx, work->pos.y - dy, work->pos.z);
    Hu3DModelRotSet(obj->model[1], 0.0f, 0.0f, work->angle);
    parasolPlummet_PlayerMove(obj);
    parasolPlummet_BumpMove(obj);
    work->speedY = 12.0f;
    if (work->flags & 0x16) {
        work->speedY = -24.0f;
    }
    if (work->flags & 0x10) {
        work->speedY += work->jumpSpeed;
        work->jumpSpeed -= 5.0f;
        if (work->jumpSpeed == 0.0f) {
            work->flags &= ~0x10;
            work->pos.x = startX[work->rank];
            parasolPlummet_ParasolClose(obj);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
        }
    }
    if ((work->flags & 0x60) == 0x40) {
        work->speedY += work->finishFallSpeed;
        work->finishFallSpeed -= 2.0f;
        work->angle = 0.0f;
    }
    work->pos.y += work->speedY;
    world.x = work->pos.x;
    world.y = work->pos.y;
    world.z = work->pos.z;
    Hu3DCam3DToScreen(0, &world, &screen);
    y = screen.y;
    if (y <= 20) {
        parasolPlummet_ParasolClose(obj);
        parasolPlummet_StunStart(obj);
    }
    if (y >= 240) {
        work->pos.y -= -24.0f;
        if (work->flags & 0x40) {
            if (((ParasolBodyWork *)parasolPlummet_VehicleObj->data)->pos.y >= work->pos.y) {
                flags = work->flags;
                flags |= 0x20;
                flags &= ~4;
                flags &= ~0x80;
                flags &= ~2;
                flags &= ~1;
                work->flags = flags;
                work->timer = 0;
                work->angle = 0.0f;
                Hu3DModelAttrChange(obj->model[1], 4, 4);
            }
        } else if (!(work->flags & 2)) {
            parasolPlummet_ParasolOpen(obj);
        }
    }
    parasolPlummet_PlayerEnterExit(obj);
    parasolPlummet_HurtUpdate(obj);
    parasolPlummet_BlinkUpdate(obj);
    parasolPlummet_PlayerInput(obj);
    parasolPlummet_PlayerHitCheck(obj);
    parasolPlummet_TiltUpdate(obj);
    parasolPlummet_StunUpdate(obj);
}

// Open the parasol.
void parasolPlummet_ParasolOpen(omObjData *obj) {
    ParasolChute28 *work = obj->data;

    if (!(work->flags & 0x20)) {
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[8]].unk02, 0, 10, 2);
        Hu3DModelAttrChange(obj->model[1], 4, 0);
        work->openF = 1;
        work->flags &= ~4;
        if ((MgFlowStateGet() & 0xFF) == 2) {
            HuAudFXPlayPlayer(0x3E1, work->playerNo);
        }
    }
}

// Close the parasol.
void parasolPlummet_ParasolClose(omObjData *obj) {
    ParasolWork5C *work = obj->data;

    if (!(work->flags & 0x20)) {
        Hu3DMotionCopy(obj->model[0], obj->motion[2]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        Hu3DMotionShiftSet(obj->model[1], HmfModelData[obj->motion[9]].unk02, 0, 10, 2);
        work->openF = 0;
        work->tilt = 0;
        work->flags = (work->flags | 4) & ~8;
    }
}

// A hazard hit: drop the parasol and spin for 30 frames.
void parasolPlummet_HurtStart(omObjData *obj) {
    ParasolWork5C *work = obj->data;

    if (!(work->flags & 0x40)) {
        work->hurtTimer = 30;
        work->flags = (work->flags & ~1) | 2;
        parasolPlummet_ParasolClose(obj);
        Hu3DMotionCopy(obj->model[0], obj->motion[4]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        CharFXPlayPlayer(0x286, work->player);
        HuAudFXPlay(0x3E6);
        omVibrate(work->player, 2, 2, 20);
    }
}

// Spin a hurt player until the time runs out.
void parasolPlummet_HurtUpdate(omObjData *obj) {
    ParasolSpin5C *work = obj->data;
    s32 flags = work->flags;

    if (!(flags & 2)) {
        return;
    }
    if (flags & 0x40) {
        return;
    }
    work->spin += 30.0f;
    if (work->spin >= 360.0f) {
        work->spin -= 360.0f;
    }
    if (--work->timer == 0) {
        work->flags = (work->flags | 1) & ~2;
        Hu3DMotionCopy(obj->model[0], obj->motion[1]);
        Hu3DMotionAttrChange(obj->model[0], 2, 2);
        work->spin = 0.0f;
    }
}

// Move left and right with the stick, staying on screen.
void parasolPlummet_PlayerMove(omObjData *obj) {
    ParasolPlayerWork *work = obj->data;
    Vec2f screen;
    Vec pos;
    s16 stick;
    f32 speed;
    s32 x;

    work->tilt = 0.0f;
    if (!(work->flags & 1)) {
        return;
    }
    if (!(work->flags & 4)) {
        if (GwPlayer[work->player].stat & 1) {
            stick = parasolPlummet_ComStickGet(obj);
        } else {
            stick = D_800CBB6E_main[GwPlayer[work->player].pad];
        }
        speed = (fabs((f32)stick) - 30.0) / 5.0;
        if (stick >= 30) {
            work->pos.x += speed;
            work->tilt = -30.0f;
            pos.x = work->pos.x;
            pos.y = work->pos.y;
            pos.z = work->pos.z;
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x;
            if (x >= 256) {
                work->pos.x -= speed;
            }
            work->flags &= ~8;
        }
        if (stick <= -30) {
            work->pos.x -= speed;
            work->tilt = 30.0f;
            pos.x = work->pos.x;
            pos.y = work->pos.y;
            pos.z = work->pos.z;
            Hu3DCam3DToScreen(0, &pos, &screen);
            x = screen.x;
            if (x <= 64) {
                work->pos.x += speed;
            }
            work->flags &= ~8;
        }
        if (abs(stick) < 30 && !(work->flags & 2)) {
            work->tilt = 0.0f;
        }
    }
}

// Open or close the parasol when A is pressed.
void parasolPlummet_PlayerInput(omObjData *obj) {
    ParasolInput5C *work = obj->data;
    s32 player;
    s32 pressed;

    if (work->flags & 1) {
        player = work->player;
        if (GwPlayer[player].stat & 1) {
            pressed = parasolPlummet_ComButtonGet(obj) & 0x8000;
        } else {
            pressed = D_800D5558_main[GwPlayer[work->player].pad];
            pressed = pressed & 0x8000;
        }
        if (pressed != 0) {
            if (work->flags & 4) {
                parasolPlummet_ParasolOpen(obj);
            } else {
                parasolPlummet_ParasolClose(obj);
            }
        }
    }
}

// Ease the player's angle toward the wanted tilt.
void parasolPlummet_TiltUpdate(omObjData *obj) {
    ParasolPlummetSpeed *work = obj->data;

    if (work->speed > work->target) {
        work->speed -= 10.0f;
    }
    if (work->speed < work->target) {
        work->speed += 10.0f;
    }
}

s16 HuParticleBurstStart(s16, f32, f32, f32);
void parasolPlummet_HurtStart(omObjData *);
void parasolPlummet_BlinkStart(omObjData *);
s16 parasolPlummet_HitCheck(omObjData *, s32);
extern u8 parasolPlummet_ItemActive[18];

// Handle bumping another player, picking up coins and touching hazards.
void parasolPlummet_PlayerHitCheck(omObjData *obj) {
    Vec2f screen;
    Vec world;
    ParasolPlayerWork *work = obj->data;
    ParasolPlayerWork *other;
    ParasolItemWork *item;
    s16 hit;
    s32 x;
    f32 dx;
    f32 dy;
    f32 offset;

    hit = parasolPlummet_HitCheck(obj, 0);
    if (work->flags & 2) {
        return;
    }
    if (work->flags & 0x100) {
        return;
    }
    if (work->flags & 0x20) {
        return;
    }
    if (work->flags & 0x80) {
        return;
    }
    if (hit == -1) {
        return;
    }
    if (hit & 0x10) {
        other = parasolPlummet_PlayerObj[hit & 0xF]->data;
        if (work->flags & 4) {
            offset = 0.0f;
            while (1) {
                dx = work->pos.x - other->pos.x + offset;
                dy = work->pos.y - other->pos.y;
                if (HuSqrtf(dx * dx + dy * dy) >= 150.0f) {
                    break;
                }
                world.x = offset + work->pos.x;
                world.y = work->pos.y;
                world.z = work->pos.z;
                Hu3DCam3DToScreen(0, &world, &screen);
                x = screen.x;
                if (dx >= 0.0f) {
                    if (x > 256) {
                        offset = other->pos.x - work->pos.x - 1.0f;
                    } else {
                        offset += 1.0f;
                    }
                } else {
                    if (x < 64) {
                        offset = other->pos.x - work->pos.x + 1.0f;
                    } else {
                        offset -= 1.0f;
                    }
                }
            }
            work->pos.x = offset + work->pos.x;
        } else if (!(other->flags & 4) && !(work->flags & 0x80)) {
            work->flags = (work->flags | 0x80) & ~1;
            work->timer = 5;
            work->push = 48.0f;
            dx = work->pos.x - other->pos.x;
            omVibrate(work->player, 10, 0, 10);
            if (dx < 0.0f) {
                work->push = -work->push;
            }
            other->flags = (other->flags | 0x80) & ~1;
            other->timer = 5;
            omVibrate(other->player, 10, 0, 10);
            other->push = -work->push;
        }
    } else {
        item = parasolPlummet_ItemObj[hit]->data;
        switch (item->kind) {
            case 1:
                HuAudFXPlay(9);
                GwPlayer[work->player].gameCoin += 1;
                Hu3DModelAttrChange(parasolPlummet_ItemObj[hit]->model[0], 4, 4);
                HuParticleBurstStart(parasolPlummet_GetEffect, item->x, item->y, 0.0f);
                parasolPlummet_ItemActive[item->slot] = 0;
                break;
            case 2:
                HuAudFXPlay(0x15);
                GwPlayer[work->player].gameCoin += 5;
                Hu3DModelAttrChange(parasolPlummet_ItemObj[hit]->model[0], 4, 4);
                HuParticleBurstStart(parasolPlummet_GetEffect, item->x, item->y, 0.0f);
                parasolPlummet_ItemActive[item->slot] = 0;
                break;
            case 3:
                parasolPlummet_HurtStart(obj);
                parasolPlummet_BlinkStart(obj);
                break;
        }
    }
}

// Ride the vehicle and jump off it at the start; stand on it and react at the end.
void parasolPlummet_PlayerEnterExit(omObjData *obj) {
    f32 startX[4] = { -260.0f, -100.0f, 100.0f, 260.0f };
    f32 endX[4] = { -210.0f, -70.0f, 70.0f, 210.0f };
    ParasolIntTbl8 unused = parasolPlummet_CharModelFile;
    ParasolPlayerWork *work = obj->data;
    ParasolVehicleWork *camera = parasolPlummet_VehicleObj->data;
    s32 voiceDir;

    if (!(work->flags & 0x20)) {
        return;
    }
    if (parasolPlummet_State == 0) {
        work->pos.x = camera->pos.x + startX[work->rank];
        work->pos.y = camera->pos.y + 300.0f;
        work->pos.z = camera->pos.z + 200.0f;
        if (fabs(work->pos.x) <= 500.0 && fabs(work->pos.z) <= 100.0) {
            work->pos.z = 0.0f;
            work->flags = (work->flags | 0x10) & ~0x20;
            work->jumpSpeed = 130.0f;
            Hu3DMotionCopy(obj->model[0], obj->motion[3]);
            Hu3DModelAttrChange(obj->model[4], 4, 0);
            Hu3DModelPosSet(obj->model[4], obj->trans.x, obj->trans.y, obj->trans.z);
        }
    } else {
        if (work->timer == 0) {
            Hu3DMotionCopy(obj->model[0], obj->motion[0]);
            Hu3DMotionAttrChange(obj->model[0], 2, 2);
        }
        if (work->timer == 120) {
            voiceDir = parasolPlummet_CharDir[GwPlayer[work->player].chr] << 16;
            if (GwPlayer[work->player].gameCoin != 0) {
                Hu3DMotionCopy(obj->model[0], obj->motion[5]);
                CharVoicePlay(voiceDir | 0x2F);
            } else {
                Hu3DMotionCopy(obj->model[0], obj->motion[6]);
            }
        }
        work->pos.x = camera->pos.x + endX[work->rank];
        work->pos.y = camera->pos.y + 300.0f;
        work->pos.z = camera->pos.z + 200.0f;
        work->timer++;
    }
}

// Computer player: stick value that heads toward the chosen item.
s32 parasolPlummet_ComStickGet(omObjData *obj) {
    s32 result = 0;
    s32 count = 0;
    f32 dist[18];
    s32 index[18];
    ParasolPlayerWork *work;
    ParasolItemWork *item;
    f32 d;
    s32 tmp;
    s32 i;
    s32 j;

    for (i = 0; i < 18; i++) {
        d = parasolPlummet_ItemDistGet(obj, i);
        if (d != -1.0f) {
            dist[count] = d;
            index[count] = i;
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count; j++) {
            if (dist[i] < dist[j]) {
                d = dist[i];
                dist[i] = dist[j];
                dist[j] = d;
                tmp = index[i];
                index[i] = index[j];
                index[j] = tmp;
            }
        }
    }
    work = obj->data;
    switch (GwPlayer[work->player].cpu_difficulty) {
        case 0:
            if (rand8() == 0) {
                return 0;
            }
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.x < item->x) {
                result = 70;
            }
            if (work->pos.x > item->x) {
                result = -70;
            }
            break;
        case 1:
            if (rand8() == 0) {
                return 0;
            }
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.x < item->x) {
                result = 70;
            }
            if (work->pos.x > item->x) {
                result = -70;
            }
            break;
        case 2:
            if (rand8() == 0) {
                return 0;
            }
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.x < item->x) {
                result = 70;
            }
            if (work->pos.x > item->x) {
                result = -70;
            }
            break;
        case 3:
            if (rand8() == 0) {
                return 0;
            }
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.x < item->x) {
                result = 70;
            }
            if (work->pos.x > item->x) {
                result = -70;
            }
            break;
    }
    return result;
}

// Computer player: press A to move up or down toward the chosen item.
u16 parasolPlummet_ComButtonGet(omObjData *obj) {
    ParasolPlayerWork *work = obj->data;
    u16 buttons = 0;
    s32 count;
    f32 dist[18];
    s32 index[18];
    ParasolItemWork *item;
    f32 d;
    s32 tmp;
    s32 i;
    s32 j;

    if (work->cpuWait > 0) {
        work->cpuWait--;
    }
    if (work->cpuWait != 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 18; i++) {
        d = parasolPlummet_ItemDistGet(obj, i);
        if (d != -1.0f) {
            dist[count] = d;
            index[count] = i;
            count++;
        }
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count; j++) {
            if (dist[i] < dist[j]) {
                d = dist[i];
                dist[i] = dist[j];
                dist[j] = d;
                tmp = index[i];
                index[i] = index[j];
                index[j] = tmp;
            }
        }
    }
    work = obj->data;
    switch (GwPlayer[work->player].cpu_difficulty) {
        case 0:
            break;
        case 1:
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.y > item->y && !(work->flags & 4)) {
                buttons = 0x8000;
            }
            if (work->pos.y < item->y && (work->flags & 4)) {
                buttons = 0x8000;
            }
            work->cpuWait = (rand8() & 0x1F) + 0x20;
            break;
        case 2:
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.y > item->y && !(work->flags & 4)) {
                buttons = 0x8000;
            }
            if (work->pos.y < item->y && (work->flags & 4)) {
                buttons = 0x8000;
            }
            work->cpuWait = (rand8() & 0xF) + 0x10;
            break;
        case 3:
            item = parasolPlummet_ItemObj[index[0]]->data;
            if (work->pos.y > item->y && !(work->flags & 4)) {
                buttons = 0x8000;
            }
            if (work->pos.y < item->y && (work->flags & 4)) {
                buttons = 0x8000;
            }
            work->cpuWait = (rand8() & 7) + 8;
            break;
    }
    return buttons;
}

extern u8 parasolPlummet_ItemActive[18];

// Distance from a player to an item, or -1 if the item is not in use.
f32 parasolPlummet_ItemDistGet(omObjData *obj, s32 index) {
    f32 dist = -1.0f;
    ParasolPlayerWork *work = obj->data;
    f32 x = work->pos.x;
    f32 y = work->pos.y;
    ParasolItemWork *item;
    f32 dx;
    f32 dy;

    if (parasolPlummet_ItemActive[index] != 0) {
        item = parasolPlummet_ItemObj[index]->data;
        dx = item->x;
        dy = item->y;
        dist = HuSqrtf((dx - x) * (dx - x) + (dy - y) * (dy - y));
    }
    return dist;
}

// Slide a bumped player sideways, slowing down.
void parasolPlummet_BumpMove(omObjData *obj) {
    ParasolPlayerWork *work = obj->data;
    Vec2f screen;
    Vec pos;
    s32 x;

    if (work->flags & 0x80) {
        work->pos.x += work->push;
        pos.x = work->pos.x;
        pos.y = work->pos.y;
        pos.z = work->pos.z;
        Hu3DCam3DToScreen(0, &pos, &screen);
        x = screen.x;
        if (x >= 256) {
            work->pos.x -= work->push;
        }
        if (x <= 64) {
            work->pos.x -= work->push;
        }
        work->timer--;
        if (work->push >= 0.0f) {
            work->push = work->push - 8.0f;
        } else {
            work->push = work->push + 8.0f;
        }
        if (work->timer == 0) {
            work->flags = (work->flags & ~0x80) | 1;
            work->push = 0.0f;
        }
    }
}

// Start the blinking time after a hit.
void parasolPlummet_BlinkStart(omObjData *obj) {
    ParasolStunWork *work = obj->data;

    work->flags |= 0x100;
    work->blinkTimer = 45;
}

// Flash the models until the blinking time is over.
void parasolPlummet_BlinkUpdate(omObjData *obj) {
    ParasolBlinkS *work = obj->data;
    s32 flags = work->flags;

    if (flags & 0x100) {
        if (flags & 0x40) {
            return;
        }
        if (--work->timer == 0) {
            parasolPlummet_BlinkEnd(obj);
        }
        if (work->timer & 1) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            Hu3DModelAttrChange(obj->model[1], 4, 4);
        } else {
            Hu3DModelAttrChange(obj->model[0], 4, 0);
            Hu3DModelAttrChange(obj->model[1], 4, 0);
        }
    }
}

// Stop blinking.
void parasolPlummet_BlinkEnd(omObjData *obj) {
    ParasolPlummetFlags *work = obj->data;

    Hu3DModelAttrChange(obj->model[0], 4, 0);
    Hu3DModelAttrChange(obj->model[1], 4, 0);
    work->flags &= ~0x100;
}

// Take control away for 10 frames.
void parasolPlummet_StunStart(omObjData *obj) {
    ParasolPlummetState *work = obj->data;
    u32 flags = work->flags;

    if (flags & 2) {
        return;
    }
    if (flags & 0x200) {
        return;
    }
    if (flags & 1) {
        work->flags = (flags | 0x200) & ~1;
        work->timer = 10;
    }
}

// Count the stun down.
void parasolPlummet_StunUpdate(omObjData *obj) {
    ParasolStunWork *data = obj->data;

    if (data->flags & 0x200) {
        if (--data->stunTimer <= 0) {
            parasolPlummet_StunEnd(obj);
        }
    }
}

// Give control back.
void parasolPlummet_StunEnd(omObjData *obj) {
    ParasolStunWork *work = obj->data;

    work->flags = (work->flags & ~0x200) | 1;
}

// Create the vehicle the players jump from.
void parasolPlummet_VehicleCreate(void) {
    omObjData *obj;
    ParasolVehicleWork *camera;

    omAddPrcObj(parasolPlummet_VehicleMove, 0x50, 0x2000, 0);
    obj = omAddObj(0x50, 1, 2, -1, parasolPlummet_VehicleUpdate);
    obj->data = HuMemAllocTag(sizeof(ParasolVehicleWork), 0x7918);
    parasolPlummet_VehicleObj = obj;
    camera = obj->data;
    obj->model[0] = ModelRead3(0xA011A, 0x6D9);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    camera->angle = 90.0f;
    camera->pos.x = sindf(camera->angle) * 3000.0f + 3000.0f;
    camera->pos.y = cosdf(camera->angle) * 2000.0f;
    camera->pos.z = cosdf(camera->angle) * 3000.0f;
    camera->flags = 1;
}

// Move the vehicle according to its flags (circle, rise, bob).
void parasolPlummet_VehicleUpdate(omObjData *obj) {
    ParasolVehicleWork *camera = obj->data;

    omSetTra(obj, camera->pos.x, camera->pos.y, camera->pos.z);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    if (camera->flags & 1) {
        camera->pos.x = sindf(camera->angle) * 3000.0f + 3000.0f;
        camera->pos.y = cosdf(camera->angle) * 1000.0f - 500.0f;
        camera->pos.z = cosdf(camera->angle) * 3000.0f;
        camera->angle += 2.5f;
        if (camera->angle >= 360.0f) {
            camera->angle -= 360.0f;
        }
    }
    if (camera->flags & 2) {
        camera->pos.y = sindf(camera->angle) * 1000.0f + -300.0f;
        camera->pos.z += 8.0f;
    }
    if (camera->flags & 4) {
        camera->pos.y = sindf(camera->angle) * 100.0f + -300.0f;
        camera->angle += 3.0f;
        if (camera->angle >= 360.0f) {
            camera->angle -= 360.0f;
        }
    }
}

typedef struct ParasolVehicleMoveWork {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s32 flags;
} ParasolVehicleMoveWork;

// Process that switches the vehicle between its movements.
void parasolPlummet_VehicleMove(void) {
    omObjData *obj = parasolPlummet_VehicleObj;
    ParasolVehicleMoveWork *cam = obj->data;
    s32 i;

    cam->flags |= 1;
    HuPrcSleep(120);
    Hu3DMotionAttrChange(obj->model[0], 4, 4);
    cam->flags &= ~1;
    while (parasolPlummet_State != 3) {
        HuPrcVSleep();
    }
    Hu3DMotionAttrChange(obj->model[0], 4, 0);
    cam->x = 0.0f;
    cam->y = -2000.0f;
    cam->z = 0.0f;
    cam->angle = 0.0f;
    cam->flags |= 2;
    cam->angle = 270.0f;
    for (i = 0; i < 90; i++) {
        cam->angle += 1.0f;
        HuPrcVSleep();
    }
    cam->flags = (cam->flags & ~2) | 4;
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Create the two background sprites that scroll forever.
void parasolPlummet_BgCreate(omObjData *obj) {
    ParasolBgWork *hud;
    s32 i;

    obj->data = HuMemAllocTag(sizeof(ParasolBgWork), 0x7918);
    parasolPlummet_BgObj = obj;
    hud = obj->data;
    hud->x[0] = 120.0f;
    hud->x[1] = 359.0f;
    hud->file = espFileLoad(0x3D0002);
    for (i = 0; i < 2; i++) {
        hud->sprite[i] = InitEspriteSlot(hud->file, 0, 1);
        espAttrSet(hud->sprite[i], 0x4008);
        espPosSet(hud->sprite[i], 160, hud->x[i]);
        espDispOn(hud->sprite[i]);
        espScaleSet(hud->sprite[i], 1.0f, 1.0f);
        espPriSet(hud->sprite[i], 0xFF);
    }
    parasolPlummet_BgSpeed = 0;
    omAddPrcObj(parasolPlummet_BgScroll, 0x50, 0x2000, 0);
    obj->func = parasolPlummet_BgUpdate;
}

// Scroll and wrap the background sprites.
void parasolPlummet_BgUpdate(omObjData *obj) {
    ParasolBgWork *hud = obj->data;
    s16 y;
    s32 i;

    for (i = 0; i < 2; i++) {
        y = hud->x[i];
        espPosSet(hud->sprite[i], 160, y);
        hud->x[i] += parasolPlummet_BgSpeed;
        if (parasolPlummet_BgSpeed < 0.0f && hud->x[i] <= -120.0f) {
            hud->x[i] += 478.0f;
        }
        if (parasolPlummet_BgSpeed > 0.0f && hud->x[i] >= 360.0f) {
            hud->x[i] -= 478.0f;
        }
    }
}

// Process that sets the background scroll speed over the game.
void parasolPlummet_BgScroll(void) {
    s32 i;

    parasolPlummet_BgSpeed = 0.0f;
    HuPrcSleep(90);
    for (i = 0; i < 11; i++) {
        parasolPlummet_BgSpeed = i * -5.0f / 10.0f;
        HuPrcVSleep();
    }
    while (parasolPlummet_State != 3) {
        HuPrcVSleep();
    }
    for (i = 0; i < 31; i++) {
        parasolPlummet_BgSpeed = (30.0f - i) * -5.0f / 30.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    parasolPlummet_BgSpeed = -2.5f;
    HuPrcSleep(50);
    parasolPlummet_BgSpeed = 0.0f;
    HuPrcSleep(30);
    for (i = 0; i < 11; i++) {
        parasolPlummet_BgSpeed = i * 5.0f / 10.0f;
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

extern s16 parasolPlummet_CloudFile;
void parasolPlummet_CloudCreate(s32);

// Process that starts a cloud now and then while falling at full speed.
void parasolPlummet_CloudSpawn(void) {
    s32 i;

    parasolPlummet_CloudFile = espFileLoad(0x210028);
    for (i = 0; i < 5; i++) {
        parasolPlummet_CloudActive[i] = 0;
        parasolPlummet_CloudSprite[i] = InitEspriteSlot(parasolPlummet_CloudFile, 0, 1);
        espAttrSet(parasolPlummet_CloudSprite[i], 0x4008);
        espDispOff(parasolPlummet_CloudSprite[i]);
        espScaleSet(parasolPlummet_CloudSprite[i], 1.0f, 1.0f);
        espPosSet(parasolPlummet_CloudSprite[i], 160, 300);
        espPriSet(parasolPlummet_CloudSprite[i], 50);
    }
    while (TRUE) {
        if ((u8)(rand8() % 50) == 0 && parasolPlummet_BgSpeed == -5.0f) {
            for (i = 0; i < 5; i++) {
                if (parasolPlummet_CloudActive[i] == 0) {
                    parasolPlummet_CloudCreate(i);
                    break;
                }
            }
        }
        HuPrcVSleep();
    }
}

void parasolPlummet_CloudUpdate(omObjData *obj);

// Start one cloud with a random position and size.
void parasolPlummet_CloudCreate(s32 slot) {
    omObjData *obj = omAddObj(10, 0, 0, -1, parasolPlummet_CloudUpdate);
    ParasolCloudWork *work = HuMemAllocTag(sizeof(ParasolCloudWork), 31000);
    s16 x;
    s16 y;

    obj->data = work;
    /* random range of width 1: the RNG call stays but the value is constant */
    work->vy = -(rand8() % 1 + 6);
    work->x = rand8() * 2 % 240 + 40;
    work->y = 280.0f;
    work->slot = slot;
    work->angle = 0.0f;
    work->baseScale = rand8() % 1 + 1;
    work->scaleAmp = ((rand8() & 1) + 1) / 10.0f;
    x = work->x;
    y = work->y;
    espPosSet(parasolPlummet_CloudSprite[work->slot], x, y);
    espDispOn(parasolPlummet_CloudSprite[slot]);
    parasolPlummet_CloudActive[slot] = 1;
}

void espPosSet(u16, s16, s16);

// Move and pulse a cloud, deleting it at the top of the screen.
void parasolPlummet_CloudUpdate(omObjData *obj) {
    ParasolCloudWork *work = obj->data;
    f32 scale;
    s16 x;
    s16 y;

    x = work->x;
    y = work->y;
    espPosSet(parasolPlummet_CloudSprite[work->slot], x, y);
    work->y = -5.0f - parasolPlummet_BgSpeed + work->vy + work->y;
    work->angle = work->angle + 10.0f;
    if (work->angle >= 360.0f) {
        work->angle -= 360.0f;
    }
    scale = sindf(work->angle) * work->scaleAmp + work->baseScale;
    espScaleSet(parasolPlummet_CloudSprite[work->slot], scale, scale);
    if (work->y <= -40.0f) {
        espDispOff(parasolPlummet_CloudSprite[work->slot]);
        parasolPlummet_CloudActive[work->slot] = 0;
        omDelObj(obj);
    }
}

// Create the six sprites along the two sides of the screen.
void parasolPlummet_SideCreate(omObjData *obj) {
    s32 kinds[3] = { 0, 1, 1 };
    s32 xs[2] = { 24, 296 };
    s32 ys[3] = { 360, 600, 840 };
    s32 files[2];
    ParasolSideWork *work;
    s32 i;
    s16 x;
    s16 y;

    work = obj->data = HuMemAllocTag(sizeof(ParasolSideWork), 0x7918);
    files[0] = espFileLoad(0x3D0005);
    files[1] = espFileLoad(0x3D0003);
    for (i = 0; i < 6; i++) {
        work->sprite[i] = InitEspriteSlot(files[kinds[i % 3]], 0, 1);
        work->x[i] = xs[i / 3];
        work->y[i] = ys[i % 3];
        x = work->x[i];
        y = work->y[i];
        espAttrSet(work->sprite[i], 0x4008);
        if (i >= 3) {
            espAttrSet(work->sprite[i], 1);
        }
        espPosSet(work->sprite[i], x, y);
        espDispOn(work->sprite[i]);
        espScaleSet(work->sprite[i], 1.0f, 1.0f);
        espPriSet(work->sprite[i], 30);
    }
    espAttrReset(work->sprite[3], 0x4000);
    parasolPlummet_SideUnused = 0;
    parasolPlummet_SideSpeed = 0.0f;
    omAddPrcObj(parasolPlummet_SideScroll, 0x50, 0x2000, 0);
    obj->func = parasolPlummet_SideUpdate;
}

// Scroll and wrap the side sprites.
void parasolPlummet_SideUpdate(omObjData *obj) {
    ParasolSideWork *bg = obj->data;
    s32 i;
    s32 x;
    s32 y;

    for (i = 0; i < 6; i++) {
        x = bg->x[i];
        y = bg->y[i];
        espPosSet(bg->sprite[i], x, y);
        bg->y[i] += parasolPlummet_SideSpeed;
        if (parasolPlummet_SideSpeed < 0.0f && bg->y[i] <= -120.0f) {
            if (i % 3 == 0) {
                espDispOff(bg->sprite[i]);
            }
            bg->y[i] += 480.0f;
        }
        if (parasolPlummet_SideSpeed > 0.0f && bg->y[i] >= 360.0f) {
            bg->y[i] -= 480.0f;
        }
    }
    if (((ParasolVehicleWork *)parasolPlummet_VehicleObj->data)->pos.z >= 0.0f) {
        espAttrSet(bg->sprite[3], 0x4000);
    }
}

// Process that sets the side scroll speed over the game.
void parasolPlummet_SideScroll(void) {
    s32 i;

    parasolPlummet_SideSpeed = 0.0f;
    HuPrcSleep(30);
    parasolPlummet_SideSpeed = -4.0f;
    HuPrcSleep(30);
    parasolPlummet_SideSpeed = 0.0f;
    HuPrcSleep(30);
    for (i = 0; i < 10; i++) {
        parasolPlummet_SideSpeed = i * -8.0f / 10.0f;
        HuPrcVSleep();
    }
    while (parasolPlummet_State != 3) {
        HuPrcVSleep();
    }
    for (i = 0; i < 31; i++) {
        parasolPlummet_SideSpeed = (30.0f - i) * -8.0f / 30.0f;
        HuPrcVSleep();
    }
    HuPrcSleep(15);
    parasolPlummet_SideSpeed = -4.0f;
    HuPrcSleep(50);
    parasolPlummet_SideSpeed = 0.0f;
    HuPrcSleep(30);
    for (i = 0; i < 11; i++) {
        parasolPlummet_SideSpeed = i * 8.0f / 10.0f;
        HuPrcVSleep();
    }
    while (TRUE) {
        HuPrcVSleep();
    }
}

// Create the throwers and start the process that brings them in.
void parasolPlummet_ThrowerInit(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        parasolPlummet_ThrowerActive[i] = 0;
        parasolPlummet_ThrowerCreate(i);
    }
    parasolPlummet_ThrowerStartY = 341.0f;
    parasolPlummet_ThrowerDelay = 6.0f;
    omAddPrcObj(parasolPlummet_ThrowerSpawn, 0x50, 0x2000, 0);
    parasolPlummet_ThrowerSide = rand8() & 1;
}

void parasolPlummet_ThrowerStart(s32);

// Process that brings in a thrower every second.
void parasolPlummet_ThrowerSpawn(void) {
    s32 i;
    s32 j;

    HuPrcSleep(270);
    for (i = 0; i < 29; i++) {
        for (j = 0; j < 5; j++) {
            if (parasolPlummet_ThrowerActive[j] == 0) {
                parasolPlummet_ThrowerStart(j);
                break;
            }
        }
        HuPrcSleep(30);
    }
    while (parasolPlummet_State != 4) {
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Put a thrower on the next side and give it its throw delay.
void parasolPlummet_ThrowerStart(s32 index) {
    omObjData *obj = parasolPlummet_ThrowerObj[index];
    ParasolThrowerWork *work = obj->data;
    Vec2f pos;
    Vec2f out;
    Vec2f unused;
    f32 x;
    f32 y;

    if (parasolPlummet_ThrowerSide != 0) {
        work->rotY = 90.0f;
        work->x = 30.0f;
    } else {
        work->rotY = 270.0f;
        work->x = 290.0f;
    }
    parasolPlummet_ThrowerSide = (parasolPlummet_ThrowerSide + 1) & 1;
    work->y = parasolPlummet_ThrowerStartY;
    parasolPlummet_ThrowerStartY -= 43.2f;
    if (parasolPlummet_ThrowerStartY <= 281.0f) {
        parasolPlummet_ThrowerStartY += 60.0f;
    }
    pos.x = work->x;
    pos.y = work->y;
    Hu3DCamScreenTo3D(0, CZoom, &pos, &out);
    x = out.x;
    y = out.y;
    work->flags |= 1;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    parasolPlummet_ThrowerActive[index] = 1;
    work->index = index;
    work->timer = parasolPlummet_ThrowerDelay;
    parasolPlummet_ThrowerDelay -= 1.0f;
    if (parasolPlummet_ThrowerDelay <= 0.0f) {
        parasolPlummet_ThrowerDelay = 5.0f;
    }
    omSetTra(obj, x, y, 0.0f);
    omSetRot(obj, 0.0f, work->rotY, 0.0f);
}

// Create one thrower object.
void parasolPlummet_ThrowerCreate(s32 index) {
    omObjData *obj;
    ParasolThrowerWork *work;

    obj = omAddObj(10, 1, 2, -1, parasolPlummet_ThrowerUpdate);
    obj->data = work = HuMemAllocTag(sizeof(ParasolThrowerWork), 0x7918);
    obj->model[0] = ModelRead3(0xA0117, 0x6DD);
    MotionRead(obj, 0, 0xA0118);
    Hu3DMotionCopy(obj->model[0], obj->motion[0]);
    Hu3DMotionAttrChange(obj->model[0], 2, 2);
    MotionRead(obj, 1, 0xA0119);
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    omSetSca(obj, 1.0f, 1.0f, 1.0f);
    parasolPlummet_ThrowerObj[index] = obj;
    work->flags = 0;
    work->index = index;
}

// Move a thrower up the screen and throw at the right point of its motion.
void parasolPlummet_ThrowerUpdate(omObjData *obj) {
    ParasolThrowerWork *work;
    Vec2f pos;
    Vec2f out;
    Vec2f unused;
    f32 x;
    f32 y;
    f32 time;

    if (parasolPlummet_State == 4) {
        omDelObj(obj);
        return;
    }
    work = obj->data;
    if (work->flags != 0) {
        pos.x = work->x;
        pos.y = work->y;
        Hu3DCamScreenTo3D(0, CZoom, &pos, &out);
        x = out.x;
        y = out.y;
        if (work->flags & 2) {
            parasolPlummet_ThrowY = y + 70.0f;
        }
        omSetTra(obj, x, y, 0.0f);
        work->y += parasolPlummet_SideSpeed;
        work->timer--;
        if (work->y <= 250.0f && !(work->flags & 2)) {
            Hu3DMotionCopy(obj->model[0], obj->motion[1]);
            Hu3DMotionTimeSet(obj->model[0], 30.0f);
            work->flags |= 2;
        }
        if (work->flags & 2) {
            time = HmfModelData[obj->model[0]].unk40;
            if (time >= 37.0f && time < 39.0f) {
                parasolPlummet_ThrowFlag |= 1;
                parasolPlummet_ThrowerNo = work->index;
            }
        }
        if (work->y <= 20.0f) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            parasolPlummet_ThrowerActive[work->index] = 0;
            work->flags = 0;
        }
    }
}

extern u8 parasolPlummet_ItemActive[18];
extern s16 parasolPlummet_ItemDeck[58];
void parasolPlummet_ItemDrop(void);
void parasolPlummet_ItemCreate(s32);

// Create the item pool and shuffle deck.
void parasolPlummet_ItemInit(void) {
    s32 i;

    for (i = 0; i < 18; i++) {
        parasolPlummet_ItemActive[i] = 0;
        parasolPlummet_ItemCreate(i);
    }
    omAddPrcObj(parasolPlummet_ItemDrop, 0x50, 0x2000, 0);
    for (i = 0; i < 58; i++) {
        if (i < 8) {
            parasolPlummet_ItemDeck[i] = 3;
        } else if (i < 53) {
            parasolPlummet_ItemDeck[i] = 1;
        } else {
            parasolPlummet_ItemDeck[i] = 2;
        }
    }
}

// Process that picks what a throw releases, up to two items at a time.
void parasolPlummet_ItemDrop(void) {
    s32 used[4];
    s32 i;
    s32 j;
    s32 done;
    s32 tries;
    s32 pick;

    while (parasolPlummet_State != 4) {
        if (parasolPlummet_ThrowFlag & 1) {
            for (i = 0; i < 2; i++) {
                done = 0;
                tries = 0;
                do {
                    pick = rand8() % 58;
                    switch (parasolPlummet_ItemDeck[pick]) {
                        case 1:
                            for (j = 0; j < 6; j++) {
                                if (parasolPlummet_ItemActive[j] == 0) {
                                    done++;
                                    parasolPlummet_ItemThrow(j);
                                    used[i] = parasolPlummet_ItemDeck[pick];
                                    parasolPlummet_ItemDeck[pick] = -1;
                                    break;
                                }
                            }
                            break;
                        case 2:
                            for (j = 0; j < i; j++) {
                                if (used[j] == 2) {
                                    break;
                                }
                            }
                            if (j == i) {
                                for (j = 6; j < 12; j++) {
                                    if (parasolPlummet_ItemActive[j] == 0) {
                                        done++;
                                        parasolPlummet_ItemThrow(j);
                                        used[i] = parasolPlummet_ItemDeck[pick];
                                        parasolPlummet_ItemDeck[pick] = -1;
                                        break;
                                    }
                                }
                            }
                            break;
                        case 3:
                            for (j = 0; j < i; j++) {
                                if (used[j] == 3) {
                                    break;
                                }
                            }
                            if (j == i) {
                                for (j = 12; j < 18; j++) {
                                    if (parasolPlummet_ItemActive[j] == 0) {
                                        done++;
                                        parasolPlummet_ItemThrow(j);
                                        used[i] = parasolPlummet_ItemDeck[pick];
                                        parasolPlummet_ItemDeck[pick] = -1;
                                        break;
                                    }
                                }
                            }
                            break;
                    }
                    tries++;
                    if (tries == 1000) {
                        done++;
                    }
                } while (done == 0);
                HuPrcSleep(3);
            }
            parasolPlummet_ThrowFlag &= ~1;
        }
        HuPrcVSleep();
    }
    omDelPrcObj(NULL);
}

// Launch an item from the throwing thrower.
void parasolPlummet_ItemThrow(s32 slot) {
    omObjData *obj = parasolPlummet_ItemObj[slot];
    ParasolItemWork *item = obj->data;
    ParasolThrowerWork *thrower;
    Vec2f pos;
    Vec2f out;
    Vec2f unused;
    f32 x;
    f32 y;

    item->flags |= 1;
    Hu3DModelAttrChange(obj->model[0], 4, 0);
    parasolPlummet_ItemActive[slot] = 1;
    item->slot = slot;
    thrower = parasolPlummet_ThrowerObj[parasolPlummet_ThrowerNo]->data;
    pos.x = thrower->x;
    pos.y = thrower->y;
    Hu3DCamScreenTo3D(0, CZoom, &pos, &out);
    x = out.x;
    y = out.y;
    if (x >= 0.0f) {
        item->x = x - 100.0f;
    } else {
        item->x = x + 100.0f;
    }
    item->y = y + 70.0f;
    item->rot = 0.0f;
    item->vx = rand8() % 5 + 5;
    item->spin = -20.0f;
    if (item->x > 0.0f) {
        item->vx = -item->vx;
        item->spin = -item->spin;
    }
    item->vy = rand8() % 3 + 45;
}

// Create one item: slots 0-5 coins, 6-11 coin bags, 12-17 hazards.
void parasolPlummet_ItemCreate(s32 slot) {
    f32 scales[3] = { 3.0f, 3.0f, 3.0f };
    u8 kinds[3] = { 1, 2, 3 };
    s32 files[3] = { 0x210026, 0x210027, 0x3D0004 };
    omObjData *obj;
    ParasolItemWork *item;
    void *data;
    s16 id;

    obj = omAddObj(11, 1, 0, -1, parasolPlummet_ItemUpdate);
    item = obj->data = HuMemAllocTag(0x28, 0x7918);
    item->kind = kinds[slot / 6];
    if (slot % 6 == 0) {
        data = DataRead(files[slot / 6]);
        id = HmfSprModelCreate(data, 0x6DD, 8);
        DataClose(data);
        parasolPlummet_ItemModel[slot / 6] = id;
    } else {
        id = HmfSprModelLink(parasolPlummet_ItemModel[slot / 6], 8);
    }
    obj->model[0] = D_800CBB60_main[id].unk00;
    omSetTra(obj, 0.0f, 0.0f, 0.0f);
    omSetRot(obj, 0.0f, 0.0f, 0.0f);
    item->scale = scales[slot / 6];
    omSetSca(obj, item->scale, item->scale, item->scale);
    parasolPlummet_ItemObj[slot] = obj;
    item->flags = 0;
}

// Move a thrown item until it leaves the screen.
void parasolPlummet_ItemUpdate(omObjData *obj) {
    ParasolItemWork *item = obj->data;
    Vec2f screen;
    Vec pos;
    s32 y;

    if (item->flags & 1) {
        if (parasolPlummet_State == 4) {
            omDelObj(obj);
            return;
        }
        omSetTra(obj, item->x, item->y, 0.0f);
        omSetRot(obj, 0.0f, 0.0f, item->rot);
        item->x += item->vx;
        item->y += item->vy;
        item->vy -= 1.0f;
        if (item->vy < -20.0f) {
            item->vy = -20.0f;
        }
        if (item->kind == 3) {
            item->rot += item->spin;
            if (item->rot >= 360.0f) {
                item->rot -= 360.0f;
            }
            if (item->rot < 0.0f) {
                item->rot += 360.0f;
            }
        }
        pos.x = item->x;
        pos.y = item->y;
        pos.z = 0.0f;
        Hu3DCam3DToScreen(0, &pos, &screen);
        y = screen.y;
        if (y >= 240) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            parasolPlummet_ItemActive[item->slot] = 0;
            item->flags &= ~1;
        }
        if (parasolPlummet_State != 1 && parasolPlummet_State != 2) {
            Hu3DModelAttrChange(obj->model[0], 4, 4);
            parasolPlummet_ItemActive[item->slot] = 0;
            item->x = -10000.0f;
            item->y = -10000.0f;
        }
    }
}

// Nearest thing touching a player: an item's slot, a player number plus 0x10, or -1.
s16 parasolPlummet_HitCheck(omObjData *obj, s32 mode) {
    f32 best = 100.0f;
    s32 found = -1;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 ofs;
    s32 i;

    if (mode == 0) {
        ParasolPlayerWork *work = obj->data;
        ofs = 0.0f;
        x = work->pos.x - ofs;
        y = work->pos.y - ofs;
        y += ofs;
    } else {
        ParasolItemWork *item = obj->data;
        x = item->x;
        y = item->y;
    }
    for (i = 0; i < 4; i++) {
        if (parasolPlummet_PlayerObj[i] != obj) {
            ParasolPlayerWork *work = parasolPlummet_PlayerObj[i]->data;
            ofs = 0.0f;
            dx = work->pos.x - ofs;
            dy = work->pos.y - ofs;
            dist = HuSqrtf((dx - x) * (dx - x) + (dy - y) * (dy - y));
            if (dist < best) {
                found = i | 0x10;
                best = dist;
            }
        }
    }
    if (mode == 0) {
        for (i = 0; i < 18; i++) {
            if (parasolPlummet_ItemActive[i] == 1 && parasolPlummet_ItemObj[i] != obj) {
                ParasolItemWork *item = parasolPlummet_ItemObj[i]->data;
                dx = item->x;
                dy = item->y;
                dist = HuSqrtf((dx - x) * (dx - x) + (dy - y) * (dy - y));
                if (dist < best && dist < 80.0f) {
                    found = i;
                    best = dist;
                }
            }
        }
    }
    return found;
}

// Create the four coin counters.
void parasolPlummet_CoinDispCreate(void) {
    s16 xs[4] = { 32, 224, 32, 224 };
    s16 ys[4] = { 24, 24, 216, 216 };
    s32 files[8] = { 8, 9, 10, 11, 12, 13, 14, 15 };
    s16 i;
    s16 j;
    s16 x;
    s16 y;
    s32 ofs;

    parasolPlummet_CoinDigitFile = espFileLoad(0x31);
    parasolPlummet_CrossFile = espFileLoad(0x21001B);
    parasolPlummet_CoinIconFile = espFileLoad(0x21001A);
    for (i = 0; i < 4; i++) {
        x = xs[i];
        y = ys[i];
        parasolPlummet_FaceFile[i] = espFileLoad(files[GwPlayer[i].chr] | 0x210000);
        parasolPlummet_FaceSprite[i] = InitEspriteSlot(parasolPlummet_FaceFile[i], 0, 1);
        espPosSet(parasolPlummet_FaceSprite[i], x, y);
        parasolPlummet_CoinIconSprite[i] = InitEspriteSlot(parasolPlummet_CoinIconFile, 0, 1);
        espPosSet(parasolPlummet_CoinIconSprite[i], x + 16, y);
        parasolPlummet_CrossSprite[i] = InitEspriteSlot(parasolPlummet_CrossFile, 0, 1);
        espPosSet(parasolPlummet_CrossSprite[i], x + 32, y);
        for (j = 0; j < 3; j++) {
            parasolPlummet_CoinDigitSprite[i * 3 + j] = InitEspriteSlot(parasolPlummet_CoinDigitFile, 0, 1);
            espPriSet(parasolPlummet_CoinDigitSprite[i * 3 + j], 10);
            espAttrSet(parasolPlummet_CoinDigitSprite[i * 3 + j], 0x1000);
            ofs = j * 12 + 32;
            espPosSet(parasolPlummet_CoinDigitSprite[i * 3 + j], x + ofs, y);
        }
    }
    omPrcSetStatBit(omAddPrcObj(parasolPlummet_CoinDispUpdate, 0, 0, 0), 0x80);
}

// Process that shows each player's game coins.
void parasolPlummet_CoinDispUpdate(void) {
    s16 xs[4] = { 32, 236, 32, 236 };
    s16 ys[4] = { 24, 24, 216, 216 };
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 div;
    s32 coins;
    s32 rest;
    s32 digit;

    while (TRUE) {
        for (i = 0; i < 4; i++) {
            x = xs[i];
            y = ys[i];
            espPosSet(parasolPlummet_FaceSprite[i], x, y);
            espPosSet(parasolPlummet_CoinIconSprite[i], x + 16, y);
            espPosSet(parasolPlummet_CrossSprite[i], x + 32, y);
            div = 100;
            coins = GwPlayer[i].gameCoin;
            rest = coins;
            for (j = 0; j < 3; j++) {
                espPosSet(parasolPlummet_CoinDigitSprite[i * 3 + j], x + (j * 12 + 32U), y);
                digit = rest / div;
                rest -= digit * div;
                espDispOn(parasolPlummet_CoinDigitSprite[i * 3 + j]);
                if (div == 100 && coins < 100) {
                    espDispOff(parasolPlummet_CoinDigitSprite[i * 3 + j]);
                }
                if (div == 10 && coins < 10) {
                    espDispOff(parasolPlummet_CoinDigitSprite[i * 3 + j]);
                }
                if (coins >= 100) {
                    espDispOff(parasolPlummet_CrossSprite[i]);
                }
                espAnimTypeSet(parasolPlummet_CoinDigitSprite[i * 3 + j], 1);
                espAnimFrameSet(parasolPlummet_CoinDigitSprite[i * 3 + j], digit, 0);
                div /= 10;
            }
        }
        HuPrcVSleep();
    }
}

// Set up the camera.
void parasolPlummet_CameraInit(f32 zoom, f32 rotX, f32 rotY, f32 rotZ, f32 x, f32 y, f32 z) {
    omCameraInit(1);
    parasolPlummet_CameraNo = omCameraViewAdd();
    ScissorSet((u8)parasolPlummet_CameraNo, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet((u8)parasolPlummet_CameraNo, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    CZoom = zoom;
    CRot.x = rotX;
    CRot.y = rotY;
    CRot.z = rotZ;
    Center.x = x;
    Center.y = y;
    Center.z = z;
    Hu3DCamSetPerspective((s16)parasolPlummet_CameraNo, 30.0f, 80.0f, 8000.0f);
}
