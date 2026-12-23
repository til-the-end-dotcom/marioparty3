#include "common.h"
#include "msetup.h"

typedef struct MsCurItem {
    /* 0x0 */ s16 spr;
    /* 0x2 */ s16 on;
    /* 0x4 */ s16 off;
    /* 0x6 */ s16 state;
} MsCurItem;

typedef struct MsCurPos {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} MsCurPos;

typedef struct MsCurWork {
    /* 0x00 */ MsCurItem *items;
    /* 0x04 */ MsCurPos pos;
    /* 0x08 */ MsCurPos *tbl;
    /* 0x0C */ s16 cursor;
    /* 0x0E */ s16 cmd;
    /* 0x10 */ s16 time;
    /* 0x12 */ s16 pad;
    /* 0x14 */ s16 kind;
    /* 0x16 */ s16 num;
    /* 0x18 */ s16 result;
} MsCurWork;

typedef struct MsCurIcons {
    s16 order[4];
    s16 slot[4];
    s16 spr[4];
    s16 espr[4];
} MsCurIcons;

extern s32 msetup_CursorSprTbl[];
extern s16 msetup_CharVoiceTbl[];
extern s32 msetup_PartyCharMesTbl[];
extern s32 msetup_DuelCharMesTbl[];
extern s32 msetup_RoomCharMesTbl[];
extern s32 msetup_StoryRoomCharMesTbl[];
extern s16 msetup_PartnerSel;
s16 msetup_CursorMoveGet(MsCurPos *, u8 *, s32, s16, s16, s16);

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

typedef s16 Array2D[2][18];

void espTPLvlSet(u16, s16);
void espAttrSet(u16, s32);
void espPriSet(u16, s32);
void espScaleSet(u16, f32, f32);
void espKill(u16);
void Hu3DModelKill(s16);
void Hu3DModelRotSet(s16, f32, f32, f32);
void Hu3DModelScaleSet(s16, f32, f32, f32);
void Hu3DModelAttrChange(s16, s32, s32);
void HuSprKill(s16);
void msetup_MesSet(s32);
s32 msetup_MesWait();
void msetup_MesClear();
s32 msetup_PadTrigGet(s16, s16 *);
void msetup_ArrowsKill(void *);
omObjData *msetup_ArrowsCreate(s32, s32, s32);
void msetup_PanelPairCreate(Array2D *, s32, s32);
void msetup_PanelsDynamicFree(Array2D *, s32);
void msetup_PanelsSpin(Array2D *, s32, s32, f32, f32, f32, f32, s32);
void msetup_SummarySet(Process *, s32, s16, s16);
extern s32 msetup_SummaryProcess;
extern s32 msetup_BoardSprTbl[];
extern s32 msetup_DuelBoardSprTbl[];
extern s32 msetup_BoardMesTbl[];
extern s32 msetup_DuelBoardMesTbl[];
extern s16 msetup_Type;
extern s16 msetup_FirstPad;
extern u8 msetup_BoardNo; // board index chosen
extern s16 msetup_MesWin;
typedef struct MsetupStepData {
    char step[0x04];
    s16 result;
} MsetupStepData;

s32 _CheckFlag(s32);            /* extern */
s16 HuSprResRead(void *); /* extern */

s32 msetup_BoardSelect(MsetupStepData *stepData);

void msetup_PlayersCreate(s32, s32);

void msetup_PlayersRemove(s32, s32);

s32 HuAnimDataRead(void *);

extern s32 msetup_SummaryWork[];
void msetup_SummaryProc(void);

typedef struct MsetupSwirlInitPart {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ f32 height;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} MsetupSwirlInitPart; // size 0x30

typedef struct MsetupSwirlInitWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ MsetupSwirlInitPart *particles;
} MsetupSwirlInitWork;

void HuParticleSetup(s16, s32, s32, void (*)(s16));
void msetup_SwirlUpdate(s16);

typedef struct MsetupSummarySlots {
    /* 0x00 */ s16 cmd[2];
    /* 0x04 */ s16 mdl[8];
    /* 0x14 */ s16 spr[8];
} MsetupSummarySlots;

s16 msetup_TwoChoiceSelect(s32, s32, s32 *, s32);
extern s32 msetup_HandicapMesTbl[];

extern s32 msetup_BonusMesTbl[];

extern s32 msetup_DuelHandicapMesTbl[];

typedef struct MsetupPlayerCmd {
    /* 0x00 */ s16 player;
    /* 0x02 */ s16 cmd;
    /* 0x04 */ char unk04[0x10];
} MsetupPlayerCmd; // sizeof 0x14
extern MsetupPlayerCmd msetup_PlayerCmdTbl[];

extern s32 msetup_DuelMinigameMesTbl[];
extern s32 msetup_MinigameMesTbl[];

typedef struct MsetupSparkleWork {
    /* 0x00 */ Vec pos[4];
    /* 0x30 */ s16 spread[5];
    /* 0x3A */ s16 num;
} MsetupSparkleWork;

s32 HuWinAttrGet(s16);

typedef struct MsetupSparkleCount {
    /* 0x00 */ char unk00[0x3A];
    /* 0x3A */ s16 num;
} MsetupSparkleCount;

extern TextWindow *D_800CC69C_main;

extern s8 D_800CBB6E_main[];

// Create a model whose parts circle and rise, updated by msetup_SwirlUpdate.
s16 msetup_SwirlCreate(s32 dataNum, s32 attr) {
    s16 model = ModelRead3(dataNum, attr);
    HmfData *hmf;
    MsetupSwirlInitWork *work;
    MsetupSwirlInitPart *particle;
    f32 radius;
    f32 radiusSpeed;
    f32 angleSpeed;
    s16 i;

    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelObjAllAttrChange(model, 0x20000, 0x20000);
    Hu3DModelRemakeStatic(model);
    Hu3DModelVtxBufferCopy(model);
    Hu3DModelDynamicFree(model);
    HuParticleSetup(model, -1, 0, msetup_SwirlUpdate);
    hmf = HmfModelData[model].hmf;
    work = (MsetupSwirlInitWork *)HmfModelData[model].unkBC;
    particle = work->particles;
    work->duration = 30.0f;
    work->totalAngle = 720.0f;
    work->maxRadius = 80.0f;
    work->riseSpeed = 5.0f;
    radius = work->maxRadius / 10.0f;
    radiusSpeed = (work->maxRadius - radius) / work->duration;
    angleSpeed = work->totalAngle / work->duration;
    for (i = 0; i < hmf->unk1A; i++, particle++) {
        particle->angle = particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->radius = radius;
        particle->radiusSpeed = radiusSpeed;
        particle->angleSpeed = angleSpeed;
        particle->height = particle->xzScale = particle->yScale = 0.0f;
        particle->riseAngle = 180.0f;
    }
    return model;
}

typedef struct MsetupSwirlPart {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ s32 height;
    /* 0x0C */ char unk0C[0xC];
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} MsetupSwirlPart; // sizeof 0x30

typedef struct MsetupSwirlState {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ f32 centerX;
    /* 0x20 */ f32 centerY;
    /* 0x24 */ f32 centerZ;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ MsetupSwirlPart *parts;
} MsetupSwirlState;

// Set the size and speed values of a swirl.
void msetup_SwirlParamSet(s16 mdl, f32 duration, f32 totalAngle, f32 maxRadius, f32 riseSpeed) {
    HmfData *hmf;
    MsetupSwirlState *bc;
    MsetupSwirlPart *p;
    s16 i;
    f32 radiusSpeed;
    f32 angleSpeed;

    hmf = HmfModelData[mdl].hmf;
    bc = (MsetupSwirlState *)HmfModelData[mdl].unkBC;
    p = bc->parts;

    bc->duration = duration;
    bc->totalAngle = totalAngle;
    bc->maxRadius = maxRadius;
    bc->riseSpeed = riseSpeed;
    radiusSpeed = (maxRadius - maxRadius / 10.0f) / duration;
    angleSpeed = totalAngle / duration;
    for (i = 0; i < hmf->unk1A; i++, p++) {
        p->radiusSpeed = radiusSpeed;
        p->angleSpeed = angleSpeed;
    }
}

u32 msetup_RandMod(u32);

// Restart one finished part of a swirl at a position. Returns 0 if none is free.
s32 msetup_SwirlEmit(s16 mdl, f32 x, f32 y, f32 z) {
    HmfData *hmf;
    MsetupSwirlState *bc;
    MsetupSwirlPart *p;
    s16 i;
    f32 ang;

    hmf = HmfModelData[mdl].hmf;
    bc = (MsetupSwirlState *)HmfModelData[mdl].unkBC;
    p = bc->parts;
    bc->centerX = x;
    bc->centerY = y;
    bc->centerZ = z;
    for (i = 0; i < hmf->unk1A; i++, p++) {
        if (p->riseAngle >= 180.0f) {
            p->angle = msetup_RandMod(360);
            p->radius = bc->maxRadius / 10.0f;
            ang = msetup_RandMod(150);
            ang -= 75.0f;
            if (ang < 0.0f) {
                ang += 360.0f;
            }
            p->yScale = sindf(ang);
            p->xzScale = cosdf(ang);
            p->height = 0;
            p->riseAngle = 0.0f;
            return 1;
        }
    }
    return 0;
}

typedef struct MsetupSwirlParticle {
    /* 0x00 */ char unk00[4];
    /* 0x04 */ f32 riseAngle;
    /* 0x08 */ f32 height;
    /* 0x0C */ Vec pos;
    /* 0x18 */ f32 angle;
    /* 0x1C */ f32 radiusSpeed;
    /* 0x20 */ f32 radius;
    /* 0x24 */ f32 angleSpeed;
    /* 0x28 */ f32 yScale;
    /* 0x2C */ f32 xzScale;
} MsetupSwirlParticle; // size 0x30

typedef struct MsetupSwirlWork {
    /* 0x00 */ char unk00[2];
    /* 0x02 */ u16 frame;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ f32 duration;
    /* 0x0C */ f32 totalAngle;
    /* 0x10 */ f32 maxRadius;
    /* 0x14 */ f32 riseSpeed;
    /* 0x18 */ char unk18[4];
    /* 0x1C */ Vec center;
    /* 0x28 */ char unk28[0x30];
    /* 0x58 */ MsetupSwirlParticle *particles;
} MsetupSwirlWork;

// Move the active parts of a swirl.
void msetup_SwirlUpdate(s16 model) {
    HmfData *hmf = HmfModelData[model].hmf;
    MsetupSwirlWork *work = (MsetupSwirlWork *)HmfModelData[model].unkBC;
    MsetupSwirlParticle *particle = work->particles;
    s16 i = 0;
    s16 count = hmf->unk1A;
    f32 r;

    for (; i < count; i++, particle++) {
        if (particle->riseAngle < 180.0f) {
            particle->angle += particle->angleSpeed;
            if (particle->angle < 0.0f) {
                particle->angle += 360.0f;
            } else if (particle->angle >= 360.0f) {
                particle->angle -= 360.0f;
            }
            particle->radius += particle->radiusSpeed;
            r = particle->radius * particle->xzScale;
            particle->pos.x = r * sindf(particle->angle) + work->center.x;
            particle->pos.z = r * cosdf(particle->angle) + work->center.z;
            particle->pos.y = particle->radius * particle->yScale + work->center.y;
            particle->riseAngle += work->riseSpeed;
            if (particle->riseAngle > 180.0f) {
                particle->riseAngle = 180.0f;
            }
            particle->height = sindf(particle->riseAngle) * work->riseSpeed;
        }
    }
    work->frame++;
}
