#include "common.h"
#include "popgunPickoff.h"
void guLookAtF(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);

void MgPhysicsInit(void);
extern u16 D_800EC280_minigame;
extern s16 popgunPickoff_ItemSprites[];
s16 popgunPickoff_SpriteDataLoad(s32 arg0);
void popgunPickoff_PlayerInit(omObjData *);

typedef struct PopgunPickoffShot {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 vx;
    /* 0x10 */ f32 vy;
    /* 0x14 */ f32 vz;
    /* 0x18 */ u8 target;
    /* 0x19 */ u8 state;
    /* 0x1A */ u8 player;
    /* 0x1B */ u8 timer;
    /* 0x1C */ u8 billboard;
    /* 0x1D */ char pad1D[3];
} PopgunPickoffShot; // sizeof 0x20
typedef struct PopgunPickoffTarget {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 angle;
    /* 0x10 */ s16 screenX;
    /* 0x12 */ s16 screenY;
    /* 0x14 */ s16 penaltySprite;
    /* 0x16 */ u8 hitsLeft;
    /* 0x17 */ u8 billboard;
    /* 0x18 */ char pad18[2];
    /* 0x1A */ u8 kind;
    /* 0x1B */ u8 state;
    /* 0x1C */ u8 timer;
    /* 0x1D */ char pad1D[3];
} PopgunPickoffTarget; // sizeof 0x20
typedef struct PopgunPickoffPlayer {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ s16 resultStep;
    /* 0x22 */ char pad22[2];
    /* 0x24 */ s32 winVoice;
    /* 0x28 */ u8 playerNo;
    /* 0x29 */ u8 chr;
    /* 0x2A */ u8 side;
    /* 0x2B */ u8 level;
    /* 0x2C */ u8 won;
    /* 0x2D */ u8 isCom;
    /* 0x2E */ u8 comState;
    /* 0x2F */ u8 crosshair;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 winAnim;
    /* 0x32 */ u8 loseAnim;
    /* 0x33 */ char pad33;
    /* 0x34 */ s16 comTarget;
} PopgunPickoffPlayer;
typedef struct PopgunPickoffPlayerObj {
    /* 0x000 */ char pad000[0x158];
    /* 0x158 */ PopgunPickoffPlayer *player;
} PopgunPickoffPlayerObj;
extern u8 popgunPickoff_ShotsFlying;
extern PopgunPickoffShot popgunPickoff_Shots[];
extern PopgunPickoffTarget popgunPickoff_Targets[];
extern s16 popgunPickoff_HitSprite;
extern s16 popgunPickoff_SpawnTimer;
extern s16 popgunPickoff_SpawnCount;
extern omObjData *D_800EC598_minigame[];
u8 popgunPickoff_PenaltyCreate(s16 x, s16 y);
u32 popgunPickoff_RandomGet(void);
f32 popgunPickoff_DistGet(Vec *a, Vec *b);
s32 popgunPickoff_BillboardCreate(s16, s32);
void popgunPickoff_BillboardFrameSet(s16 id, s32 value);
void popgunPickoff_BillboardPosSet(s16 id, f32 x, f32 y, f32 z);
void popgunPickoff_BillboardScaleSet(s16 id, f32 x, f32 y, f32 z);
void popgunPickoff_BillboardRotSet(s16 id, f32 x, f32 y, f32 z);
void popgunPickoff_BillboardAttrSet(s16 id, s32 flag);
void popgunPickoff_BillboardAttrReset(s16 id, s32 flag);
void popgunPickoff_BillboardColorSet(s16 id, s32 r, s32 g, s32 b, u16 a);

void HuGfxLoadBlock4b(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void HuGfxLoadTile(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct PopgunPickoffImage {
    /* 0x00 */ void *data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s32 unk08;
} PopgunPickoffImage;

typedef struct PopgunPickoffSprite {
    /* 0x00 */ PopgunPickoffImage *image;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 bits;
    /* 0x1A */ u16 type;
} PopgunPickoffSprite;

extern s32 popgunPickoff_TexelShift[];
extern s16 popgunPickoff_TexLineMax[];
extern s16 popgunPickoff_TexLineExact[];
void popgunPickoff_BillboardTileLoad(Gfx **, PopgunPickoffImage *, u8, u8, u16, u16, u16, u16, u16, u16, u16, u16, u16, s32);
void *memcpy(void *, const void *, unsigned int);

extern u32 popgunPickoff_RandomSeed;

typedef struct PopgunPickoffBillboard {
    /* 0x00 */ void *dl;
    /* 0x04 */ Vtx *vtx;
    /* 0x08 */ void *sprite;
    /* 0x0C */ char unk_0C[8];
    /* 0x14 */ s32 func;
    /* 0x18 */ u8 vtxRows;
    /* 0x19 */ char stripLines;
    /* 0x1A */ u8 mode;
    /* 0x1B */ u8 maskS;
    /* 0x1C */ u8 maskT;
    /* 0x1D */ u8 r;
    /* 0x1E */ u8 g;
    /* 0x1F */ u8 b;
    /* 0x20 */ s16 alpha;
    /* 0x22 */ u16 gfxCount;
    /* 0x24 */ s16 frame;
    /* 0x26 */ char unk_26[2];
    /* 0x28 */ s32 attr;
    /* 0x2C */ s32 time;
    /* 0x30 */ f32 speed;
    /* 0x34 */ f32 centerX;
    /* 0x38 */ f32 centerY;
    /* 0x3C */ f32 centerZ;
    /* 0x40 */ Vec pos;
    /* 0x4C */ Vec scale;
    /* 0x58 */ Vec rot;
    /* 0x64 */ char unk_64[4];
} PopgunPickoffBillboard; // sizeof 0x68
extern PopgunPickoffBillboard *popgunPickoff_Billboard;

extern f32 popgunPickoff_FovTan;
extern f32 popgunPickoff_ViewMtx[4][4];
extern f32 popgunPickoff_ViewMtxInv[4][4];
void popgunPickoff_MtxInvert(f32 (*)[4], f32 (*)[4]);

s32 popgunPickoff_BillboardDLBuild(PopgunPickoffBillboard *);

extern s16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];
extern s16 popgunPickoff_Step;
extern s16 popgunPickoff_Score[3];
void popgunPickoff_StageInit(omObjData *);

extern void *D_800C9530_main[];

extern s32 popgunPickoff_BillboardMax;
extern void *popgunPickoff_DrawBuffer[];
void popgunPickoff_BillboardKill(s16);

extern u8 D_800EBEB0_minigame[];
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void popgunPickoff_CameraInit(omObjData *);
void popgunPickoff_MainCreate(void);
void popgunPickoff_BillboardInit(u16);
void popgunPickoff_PlayersCreate(void);

void popgunPickoff_HookPosGet(s16 model, char *name, s32 arg2, Vec *out);

extern s16 popgunPickoff_AimPitch[];
extern s16 popgunPickoff_AimYaw[][3];
u16 popgunPickoff_ComInput(omObjData *obj);
s32 popgunPickoff_ShotFire(omObjData *obj, s32 index);

struct PopgunPickoffDrawCam;
void popgunPickoff_BillboardDraw(Gfx **, s32, struct PopgunPickoffDrawCam *);
extern s32 popgunPickoff_ResultWait;
extern u16 popgunPickoff_TimeLeft;
extern s32 popgunPickoff_Winner;
extern s32 popgunPickoff_ScrollFrames;
extern s16 popgunPickoff_MusicWait;

void popgunPickoff_PlayUpdate(omObjData *);
void popgunPickoff_BillboardKillAll(void);

// Set up the managers, camera and every object.
void popgunPickoff_OvlEntry(void) {
    omObjData *obj;
    u8 cam;

    Hu3DAnimInit(1);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    omInitObjMan(0x10, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    func_800E1804_minigame();
    popgunPickoff_CameraInit(obj);
    popgunPickoff_MainCreate();
    popgunPickoff_BillboardInit(0x80);
    popgunPickoff_PlayersCreate();
    Hu3DBGColorSet(0xB4, 0xB4, 0xB4);
    WipeCreateIn(0xFF, 0x10);
}

// Set up the view and keep its matrices.
void popgunPickoff_CameraInit(omObjData *obj) {
    HuCamera *camera;

    CZoom = 500.0f;
    CRot.x = 5.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 250.0f;
    Center.z = 0.0f;
    omOutView(obj);
    camera = gCameraList;
    popgunPickoff_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(popgunPickoff_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(popgunPickoff_ViewMtxInv, &camera->mtxs[0].lookAtMtx);
    popgunPickoff_MtxInvert(popgunPickoff_ViewMtxInv, popgunPickoff_ViewMtxInv);
}

// Rotate a vector by a matrix.
void popgunPickoff_MtxVecApply(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Invert a view matrix.
void popgunPickoff_MtxInvert(HuMtx4F src, HuMtx4F dst) {
    HuMtx4F m;
    f32 a;
    f32 b;
    f32 c;
    f32 det;

    Hu3DMtxCopy(m, src);
    a = m[1][1] * m[2][2] - m[1][2] * m[2][1];
    b = m[1][2] * m[2][0] - m[1][0] * m[2][2];
    c = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    det = a * m[0][0] + b * m[0][1] + c * m[0][2];
    if (det != 0.0f) {
        det = 1.0f / det;
        dst[0][0] = a * det;
        dst[1][0] = b * det;
        dst[2][0] = c * det;
        dst[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * det;
        dst[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * det;
        dst[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * det;
        dst[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * det;
        dst[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * det;
        dst[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * det;
        dst[0][3] = dst[1][3] = dst[2][3] = 0.0f;
        dst[3][3] = 1.0f;
        popgunPickoff_MtxVecApply(dst, -m[3][0], -m[3][1], -m[3][2], (Vec *)dst[3]);
    }
}

void func_8007DFE0_main(f32 mf[4][4], f32 x, f32 y, f32 z);

// Find where a point in the stall appears on screen.
void popgunPickoff_ScreenPosGet(Vec *pos, Vec *out) {
    f32 mf[4][4];
    f32 z;

    func_8007DFE0_main(mf, pos->x, pos->y, pos->z);
    func_8007DE20_main(mf, popgunPickoff_ViewMtx, mf);
    z = fabs(mf[3][2] * popgunPickoff_FovTan);
    if (z != 0.0) {
        out->x = mf[3][0] * 160.0f / z / 1.3333333333333333;
        out->y = -mf[3][1] * 120.0f / z;
    }
    out->x = out->x + 160.0;
    out->y = out->y + 120.0;
    out->z = z;
}

extern f32 popgunPickoff_ViewZ;

// Find the point in the stall behind a screen position.
void popgunPickoff_WorldPosGet(f32 x, f32 y, f32 dist, Vec *out) {
    f32 mf[4][4];
    f32 z = dist + popgunPickoff_ViewZ;
    f32 t = fabs(z * popgunPickoff_FovTan);
    f32 px;
    f32 py;
    f32 sx;

    x = x - 160.0;
    y = y - 120.0;
    px = 2.0f * x * t;
    sx = px * 1.3333333333333333 / 320.0;
    py = -((2.0f * y * t) / 240.0f);

    func_8007DFE0_main(mf, sx, py, z);
    func_8007DE20_main(mf, popgunPickoff_ViewMtxInv, mf);
    out->x = mf[3][0];
    out->y = mf[3][1];
    out->z = mf[3][2];
}

// Create the main object and clear the scores.
void popgunPickoff_MainCreate(void) {
    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 10, 0, -1, popgunPickoff_StageInit);
    popgunPickoff_Step = POPGUN_STEP_INIT;
    popgunPickoff_Score[0] = popgunPickoff_Score[1] = 0;
}

typedef struct PopgunPickoffPointTable {
    f32 v[9][2];
} PopgunPickoffPointTable;
typedef struct PopgunPickoffFileTable {
    u16 v[8];
} PopgunPickoffFileTable;
extern s16 popgunPickoff_SpriteIds[];
extern s16 popgunPickoff_TargetSprite;
extern s16 popgunPickoff_HudSprites[];
extern s16 popgunPickoff_BackGroups[];
extern s16 popgunPickoff_HudGroups[];
extern f32 popgunPickoff_FirstTargetY;
extern f32 popgunPickoff_FirstTargetZ;
void popgunPickoff_ScreenPosGet(Vec *, Vec *);
void popgunPickoff_Main(omObjData *);
s16 popgunPickoff_SpriteGroupMake(s16 sprite, s16 count);
HuSprite_Unk84_Unk00_Struct *popgunPickoff_SpriteImageGet(s16 sprite, s16 index);
void popgunPickoff_BillboardCenterSet(s16 id, f32 x, f32 y, f32 z);
void popgunPickoff_BillboardModeSet(s16 id, s32 value);

// Load the stall, the nine windows and the score display.
void popgunPickoff_StageInit(omObjData *obj) {
    PopgunPickoffPointTable windowPos = {
        {
            { 115.0f, 93.0f },
            { 160.0f, 93.0f },
            { 204.0f, 93.0f },
            { 115.0f, 128.0f },
            { 160.0f, 128.0f },
            { 204.5f, 128.0f },
            { 114.0f, 163.0f },
            { 159.5f, 163.0f },
            { 205.0f, 163.0f },
        },
    };
    PopgunPickoffFileTable faceFiles = { { 8, 9, 10, 11, 12, 13, 14, 15 } };
    Vec in;
    Vec out;
    HuSprite_Unk84_Unk00_Struct *backImage;
    PopgunPickoffTarget *tgt;
    PopgunPickoffShot *shot;
    s32 i;
    s32 modelAttr;

    popgunPickoff_SpriteIds[0] = popgunPickoff_SpriteDataLoad(0x530000);
    popgunPickoff_BackGroups[0] = popgunPickoff_SpriteGroupMake(popgunPickoff_SpriteIds[0], 1);
    HuSprPosSet(popgunPickoff_BackGroups[0], 0, 160, 120);
    HuSprAttrSet(popgunPickoff_BackGroups[0], 0, 0x4000);
    popgunPickoff_SpriteIds[1] = popgunPickoff_SpriteDataLoad(0x530001);
    backImage = popgunPickoff_SpriteImageGet(popgunPickoff_SpriteIds[1], 0);
    popgunPickoff_BackGroups[1] = popgunPickoff_BillboardCreate(popgunPickoff_SpriteIds[1], 0x1808);
    popgunPickoff_BillboardPosSet(popgunPickoff_BackGroups[1], 0.0f, -70.0f, -400.0f);
    popgunPickoff_BillboardScaleSet(popgunPickoff_BackGroups[1], 3.0f, 3.0f, 1.0f);
    popgunPickoff_BillboardCenterSet(popgunPickoff_BackGroups[1], backImage->unk04 * 0.5, backImage->unk06, 0.0f);
    popgunPickoff_BillboardModeSet(popgunPickoff_BackGroups[1], 0);
    popgunPickoff_SpriteIds[4] = popgunPickoff_SpriteDataLoad(0x530004);
    popgunPickoff_SpriteIds[5] = popgunPickoff_SpriteDataLoad(0x530005);
    for (i = 0; i < 9; i++) {
        tgt = &popgunPickoff_Targets[i];
        in.x = tgt->pos.x = (windowPos.v[i][0] - backImage->unk04 * 0.5) * 3.0;
        in.y = tgt->pos.y = (backImage->unk06 - windowPos.v[i][1]) * 3.0 + -70.0;
        in.z = tgt->pos.z = -400.0f;
        popgunPickoff_ScreenPosGet(&in, &out);
        tgt->screenX = out.x;
        tgt->screenY = out.y;
        tgt->angle = -90.0f;
        tgt->penaltySprite = -1;
        tgt->hitsLeft = 0;
        tgt->state = POPGUN_TARGET_NONE;
        tgt->billboard = popgunPickoff_BillboardCreate(popgunPickoff_TargetSprite, 0x12009808);
        popgunPickoff_BillboardCenterSet(tgt->billboard, 16.0f, 32.0f, 0.0f);
        popgunPickoff_BillboardPosSet(tgt->billboard, tgt->pos.x, tgt->pos.y - 42.0, tgt->pos.z - 10.0);
        popgunPickoff_BillboardScaleSet(tgt->billboard, 3.0f, 3.0f, 1.0f);
        popgunPickoff_BillboardRotSet(tgt->billboard, 90.0f, 0.0f, 0.0f);
        popgunPickoff_BillboardModeSet(tgt->billboard, 0);
        popgunPickoff_BillboardColorSet(tgt->billboard, 0, 0, 0, 0x100);
    }
    for (i = 0; i < 128; i++) {
        shot = &popgunPickoff_Shots[i];
        shot->state = POPGUN_SHOT_FREE;
    }
    modelAttr = 0x2D9;
    for (i = 0; i < 9; i++) {
        if (i == 0) {
            obj->model[0] = ModelRead3(0x530009, modelAttr);
            obj->trans.x = popgunPickoff_Targets[0].pos.x;
            obj->trans.y = popgunPickoff_FirstTargetY;
            obj->trans.z = popgunPickoff_FirstTargetZ + 10.0;
            obj->scale.x = obj->scale.z = 0.66f;
            obj->scale.y = 0.63f;
        } else {
            obj->model[i] = Hu3DModelLink(obj->model[0]);
            Hu3DModelPosSet(obj->model[i], popgunPickoff_Targets[i].pos.x, popgunPickoff_Targets[i].pos.y, popgunPickoff_Targets[i].pos.z + 10.0);
        }
        Hu3DModelScaleSet(obj->model[i], obj->scale.x, obj->scale.y, obj->scale.z);
        Hu3DMotionSpeedSet(obj->model[i], 0.0f);
    }
    popgunPickoff_HudSprites[0] = popgunPickoff_SpriteDataLoad(0x530007);
    popgunPickoff_HudGroups[0] = popgunPickoff_SpriteGroupMake(popgunPickoff_HudSprites[0], 2);
    HuSprAttrSet(popgunPickoff_HudGroups[0], 0, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[0], 1, 0x1000);
    HuSprColorAlphaSet(popgunPickoff_HudGroups[0], 0, 0, 0, 0, 0xC2);
    HuSprColorAlphaSet(popgunPickoff_HudGroups[0], 1, 0, 0, 0, 0xC2);
    HuSprPosSet(popgunPickoff_HudGroups[0], 0, 60, 48);
    HuSprPosSet(popgunPickoff_HudGroups[0], 1, 260, 48);
    popgunPickoff_HudSprites[5] = popgunPickoff_SpriteDataLoad(faceFiles.v[((PopgunPickoffPlayerObj *)D_800EC598_minigame[0]->data)->player->chr] | 0x210000);
    popgunPickoff_HudSprites[6] = popgunPickoff_SpriteDataLoad(faceFiles.v[((PopgunPickoffPlayerObj *)D_800EC598_minigame[1]->data)->player->chr] | 0x210000);
    popgunPickoff_HudGroups[4] = popgunPickoff_SpriteGroupMake(popgunPickoff_HudSprites[5], 2);
    HuSprResSet(popgunPickoff_HudGroups[4], 1, popgunPickoff_HudSprites[6], 0);
    HuSprAttrSet(popgunPickoff_HudGroups[4], 0, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[4], 1, 0x1000);
    HuSprPosSet(popgunPickoff_HudGroups[4], 0, 36, 48);
    HuSprPosSet(popgunPickoff_HudGroups[4], 1, 236, 48);
    popgunPickoff_HudSprites[2] = popgunPickoff_SpriteDataLoad(0x2D);
    popgunPickoff_HudSprites[3] = popgunPickoff_SpriteDataLoad(0x2F);
    popgunPickoff_HudGroups[2] = popgunPickoff_SpriteGroupMake(popgunPickoff_HudSprites[2], 6);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 0, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 1, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 2, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 3, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 4, 0x1000);
    HuSprAttrSet(popgunPickoff_HudGroups[2], 5, 0x1000);
    HuSprPosSet(popgunPickoff_HudGroups[2], 0, 80, 48);
    HuSprPosSet(popgunPickoff_HudGroups[2], 1, 67, 48);
    HuSprPosSet(popgunPickoff_HudGroups[2], 2, 53, 48);
    HuSprPosSet(popgunPickoff_HudGroups[2], 3, 280, 48);
    HuSprPosSet(popgunPickoff_HudGroups[2], 4, 267, 48);
    HuSprPosSet(popgunPickoff_HudGroups[2], 5, 253, 48);
    obj->func = popgunPickoff_Main;
}

extern s16 popgunPickoff_DigitSprites[];

// Make the -10 label shown over a window.
u8 popgunPickoff_PenaltyCreate(s16 x, s16 y) {
    s16 grp = HuSprGrpCreate(3, 2);
    u8 g = grp;

    HuSprResSet(g, 0, popgunPickoff_DigitSprites[0], 0);
    HuSprResSet(g, 1, popgunPickoff_DigitSprites[0], 0);
    HuSprResSet(g, 2, popgunPickoff_DigitSprites[1], 0);
    HuSprAttrSet(g, 0, 0x1000);
    HuSprAttrSet(g, 1, 0x1000);
    HuSprAttrSet(g, 2, 0x1000);
    HuSprAnmModeSet(g, 0, 0);
    HuSprAnmModeSet(g, 1, 0);
    HuSprAnmModeSet(g, 2, 0);
    HuSprPosSet(g, 0, x, y);
    HuSprPosSet(g, 1, 12, 0);
    HuSprPosSet(g, 2, -12, 0);
    HuSprImageSet(g, 0, 1);
    HuSprImageSet(g, 1, 0);
    HuSprImageSet(g, 2, 4);
    return grp;
}

// Start, time and finish the game.
void popgunPickoff_Main(omObjData *obj) {
    s32 i;

    switch (popgunPickoff_Step) {
        case POPGUN_STEP_INIT:
            Hu3DHookFuncCreate(0xC0, (void (*)(Gfx **, s32, s32))popgunPickoff_BillboardDraw, 2);
            GMesCreate(6);
            popgunPickoff_TimeLeft = 900;
            popgunPickoff_Step++;
        case POPGUN_STEP_START:
            if (WipeStatGet() == 0 && ++popgunPickoff_MusicWait == 1) {
                HuAudSeqPlay(0x36);
            }
            if (GMesStatGet() == 0) {
                popgunPickoff_Step++;
                GMesCreate(0x1A, (popgunPickoff_TimeLeft + 29) / 30, 0xA0, 0x20);
                HuAudFXPlay(0xE);
            }
            break;
        case POPGUN_STEP_PLAY:
            popgunPickoff_TimeLeft--;
            GMesTimerValueSet((popgunPickoff_TimeLeft + 29) / 30);
            if (popgunPickoff_TimeLeft == 0) {
                popgunPickoff_Step = POPGUN_STEP_TIME_UP;
                GMesTimerEnd();
                GMesCreate(0x11);
                HuAudSeqFadeOut(0x78);
            }
            break;
        case POPGUN_STEP_TIME_UP:
            if (popgunPickoff_ScrollFrames != 0) {
                popgunPickoff_ScrollFrames--;
                Center.y -= 2.9;
                HuSprPosSet(popgunPickoff_BackGroups[0], 0, 160, popgunPickoff_ScrollFrames + 95);
            } else if (popgunPickoff_ShotsFlying == 0) {
                if (popgunPickoff_Score[0] > popgunPickoff_Score[1]) {
                    popgunPickoff_Winner = 0;
                    ((PopgunPickoffPlayerObj *)D_800EC598_minigame[0]->data)->player->won = 1;
                    ((PopgunPickoffPlayerObj *)D_800EC598_minigame[1]->data)->player->won = 0;
                } else if (popgunPickoff_Score[0] < popgunPickoff_Score[1]) {
                    popgunPickoff_Winner = 1;
                    ((PopgunPickoffPlayerObj *)D_800EC598_minigame[0]->data)->player->won = 0;
                    ((PopgunPickoffPlayerObj *)D_800EC598_minigame[1]->data)->player->won = 1;
                } else {
                    popgunPickoff_Winner = -1;
                    ((PopgunPickoffPlayerObj *)D_800EC598_minigame[0]->data)->player->won =
                        ((PopgunPickoffPlayerObj *)D_800EC598_minigame[1]->data)->player->won = 0;
                }
                popgunPickoff_ResultWait = 15;
                popgunPickoff_Step++;
            }
            break;
        case POPGUN_STEP_RESULT:
            if (GMesStatGet() == 0 && --popgunPickoff_ResultWait == 0) {
                if (popgunPickoff_Winner == -1) {
                    GMesCreate(0x20);
                    HuAudSeqPlay(0x6C);
                } else {
                    GMesCreate(0x16, ((PopgunPickoffPlayerObj *)D_800EC598_minigame[popgunPickoff_Winner]->data)->player->chr);
                    HuAudSeqPlay(0x67);
                }
                popgunPickoff_ResultWait = 15;
                popgunPickoff_Step++;
            }
            break;
        case POPGUN_STEP_RESULT_WAIT:
            if (GMesStatGet() == 0 && --popgunPickoff_ResultWait == 0) {
                popgunPickoff_Step++;
            }
            break;
        case POPGUN_STEP_FADE:
            if (popgunPickoff_ResultWait != 0) {
                if (--popgunPickoff_ResultWait == 0) {
                    popgunPickoff_Step++;
                }
            } else {
                popgunPickoff_ResultWait = 16;
                WipeCreateOut(0, popgunPickoff_ResultWait);
                HuAudSeqFadeOut(popgunPickoff_ResultWait);
                HuAudFXFadeOutAll(popgunPickoff_ResultWait);
            }
            break;
        case POPGUN_STEP_EXIT:
            HuAudSeqStop();
            omOvlReturnEx(1);
            popgunPickoff_BillboardKillAll();
            break;
    }
    popgunPickoff_PlayUpdate(obj);
    for (i = 0; i < 2; i++) {
        HuSprAttrReset(popgunPickoff_HudGroups[2], i * 3 + 1, 0x8000);
        HuSprAttrReset(popgunPickoff_HudGroups[2], i * 3 + 2, 0x8000);
        HuSprImageSet(popgunPickoff_HudGroups[2], i * 3, (s16)(popgunPickoff_Score[i] % 10));
        HuSprImageSet(popgunPickoff_HudGroups[2], i * 3 + 1, (s16)((s16)(popgunPickoff_Score[i] / 10) % 10));
        HuSprImageSet(popgunPickoff_HudGroups[2], i * 3 + 2, (s16)(popgunPickoff_Score[i] / 100));
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        popgunPickoff_Step = POPGUN_STEP_FADE;
    }
}

// Move the pellets, work the windows and bring out new targets.
void popgunPickoff_PlayUpdate(omObjData *obj) {
    PopgunPickoffShot *shot;
    PopgunPickoffTarget *tgt;
    s32 i;
    s32 n;
    s32 k;
    s16 id;
    f32 scale;

    popgunPickoff_ShotsFlying = 0;
    for (i = 0; i < 128; i++) {
        shot = &popgunPickoff_Shots[i];
        switch (shot->state) {
            case POPGUN_SHOT_FREE:
                continue;
            case POPGUN_SHOT_FLY:
                tgt = &popgunPickoff_Targets[shot->target];
                if (popgunPickoff_DistGet(&tgt->pos, &shot->pos) <= 48.0) {
                    shot->pos.x = tgt->pos.x;
                    shot->pos.y = tgt->pos.y;
                    shot->pos.z = tgt->pos.z + 40.0;
                    shot->vx = shot->vx * 0.2 + (f32)(s32)(popgunPickoff_RandomGet() - 0x8000) * 3.0517578125e-05 * (shot->vx * 0.2);
                    shot->vy = (f32)(s32)popgunPickoff_RandomGet() * 1.52587890625e-05 * 6.0 + 15.0;
                    shot->vz = -shot->vz * 0.1 - (f32)(s32)popgunPickoff_RandomGet() * 1.52587890625e-05 * (shot->vz * 0.05);
                    shot->timer = 120;
                    shot->state++;
                    if (tgt->state == POPGUN_TARGET_UP) {
                        tgt->angle = -50.0f;
                        popgunPickoff_BillboardFrameSet(tgt->billboard, tgt->kind * 2 + 1);
                        if (tgt->kind == POPGUN_KIND_SCORE) {
                            popgunPickoff_BillboardColorSet(tgt->billboard, -1, -1, -1, 0x100);
                            if (tgt->hitsLeft != 0) {
                                tgt->hitsLeft--;
                            }
                            popgunPickoff_Score[shot->player]++;
                            id = popgunPickoff_BillboardCreate(popgunPickoff_HitSprite, 0x60001808);
                            popgunPickoff_BillboardPosSet(id, tgt->pos.x, tgt->pos.y, tgt->pos.z + 20.0f);
                            popgunPickoff_BillboardColorSet(tgt->billboard, -1, -1, -1, 0xC6);
                            popgunPickoff_BillboardScaleSet(id, 2.0f, 2.0f, 1.0f);
                            HuAudFXPlay(0x497);
                        } else {
                            if (popgunPickoff_Score[shot->player] > 10) {
                                popgunPickoff_Score[shot->player] -= 10;
                            } else {
                                popgunPickoff_Score[shot->player] = 0;
                            }
                            tgt->penaltySprite = popgunPickoff_PenaltyCreate(tgt->screenX, tgt->screenY) & 0xFF;
                            popgunPickoff_BillboardColorSet(tgt->billboard, -1, 0, 0, 0x100);
                            HuAudFXPlay(0x498);
                            omVibrate(((PopgunPickoffPlayerObj *)D_800EC598_minigame[shot->player]->data)->player->playerNo, 10, 0, 10);
                            tgt->hitsLeft = 0;
                            tgt->state++;
                        }
                    }
                }
                popgunPickoff_ShotsFlying++;
                break;
            case POPGUN_SHOT_BOUNCE:
                if (--shot->timer == 0) {
                    shot->state++;
                }
                break;
            case POPGUN_SHOT_END:
                shot->state = POPGUN_SHOT_FREE;
                popgunPickoff_BillboardKill(shot->billboard);
                shot->billboard = 0xFF;
                continue;
        }
        shot->vy += -2.0f;
        shot->pos.x += shot->vx;
        shot->pos.y += shot->vy;
        shot->pos.z += shot->vz;
        popgunPickoff_BillboardPosSet(shot->billboard, shot->pos.x, shot->pos.y, shot->pos.z);
        scale = 1.5 - shot->pos.z / -400.0f;
        popgunPickoff_BillboardScaleSet(shot->billboard, scale, scale, 1.0f);
    }
    for (i = 0; i < 9; i++) {
        tgt = &popgunPickoff_Targets[i];
        switch (tgt->state) {
            case POPGUN_TARGET_NONE:
                break;
            case POPGUN_TARGET_APPEAR:
                popgunPickoff_BillboardAttrReset(tgt->billboard, 0x8000);
                tgt->state++;
                break;
            case POPGUN_TARGET_UP:
                tgt->angle += 15.0;
                if (tgt->angle > 0.0) {
                    tgt->angle = 0.0f;
                    popgunPickoff_BillboardFrameSet(tgt->billboard, tgt->kind * 2);
                } else if (tgt->angle > -30.0) {
                    popgunPickoff_BillboardColorSet(tgt->billboard, 0, 0, 0, 0x100);
                }
                if ((--tgt->timer == 0) | (tgt->hitsLeft == 0)) {
                    tgt->state++;
                }
                break;
            case POPGUN_TARGET_FALL:
                popgunPickoff_BillboardColorSet(tgt->billboard, 0, 0, 0, 0x100);
                if (tgt->angle <= -90.0) {
                    popgunPickoff_BillboardAttrSet(tgt->billboard, 0x8000);
                } else {
                    tgt->angle -= 10.0;
                }
                if (tgt->timer-- != 0) {
                    break;
                }
                Hu3DMotionTimeSet(obj->model[i], 4.2f);
                Hu3DMotionSpeedSet(obj->model[i], -0.2f);
                tgt->timer = 9;
                tgt->state++;
            case POPGUN_TARGET_CLOSE:
                if (tgt->angle <= -90.0) {
                    popgunPickoff_BillboardAttrSet(tgt->billboard, 0x8000);
                } else {
                    tgt->angle -= 10.0;
                }
                if (--tgt->timer == 0) {
                    Hu3DMotionSpeedSet(obj->model[i], 0.0f);
                    Hu3DMotionTimeSet(obj->model[i], 0.0f);
                    tgt->state = POPGUN_TARGET_NONE;
                }
                break;
        }
        if (tgt->penaltySprite != -1) {
            if (tgt->angle > -90.0) {
                scale = 1.0 - tgt->angle * 0.005;
                HuSprScaleSet(tgt->penaltySprite, 0, scale, scale);
                HuSprScaleSet(tgt->penaltySprite, 1, scale, scale);
                HuSprScaleSet(tgt->penaltySprite, 2, scale, scale);
            } else if (tgt->angle > -180.0) {
                tgt->angle = tgt->angle - 15.0;
                scale = (tgt->angle + 180.0) * 0.005 + 1.0;
                HuSprScaleSet(tgt->penaltySprite, 0, scale, scale);
                HuSprScaleSet(tgt->penaltySprite, 1, scale, scale);
                HuSprScaleSet(tgt->penaltySprite, 2, scale, scale);
            } else {
                HuSprGrpKill(tgt->penaltySprite);
                tgt->angle = 0.0f;
                tgt->penaltySprite = -1;
            }
        }
        popgunPickoff_BillboardRotSet(tgt->billboard, tgt->angle, 0.0f, 0.0f);
    }
    // every 4 seconds, bring out targets in free windows; the first is always the scoring kind.
    // Only windows 0 to 7 are ever picked, so no new target comes out of the ninth.
    if (popgunPickoff_Step == POPGUN_STEP_PLAY) {
        if (--popgunPickoff_SpawnTimer == 0) {
            popgunPickoff_SpawnTimer = 120;
            n = ++popgunPickoff_SpawnCount / 2 + 2;
            if (n >= 9) {
                n = 9;
            }
            for (i = 0; i < n;) {
                k = (f32)(s32)popgunPickoff_RandomGet() * 1.52587890625e-05 * 8.0;
                tgt = &popgunPickoff_Targets[k];
                if (tgt->state == POPGUN_TARGET_NONE) {
                    tgt->timer = (s32)((f32)(s32)popgunPickoff_RandomGet() * 1.52587890625e-05 * 20.0) + 60;
                    tgt->hitsLeft = 10;
                    tgt->state = POPGUN_TARGET_APPEAR;
                    tgt->angle = -90.0f;
                    tgt->penaltySprite = -1;
                    if (i != 0) {
                        tgt->kind = popgunPickoff_RandomGet() & 1;
                    } else {
                        tgt->kind = POPGUN_KIND_SCORE;
                    }
                    popgunPickoff_BillboardFrameSet(tgt->billboard, tgt->kind * 2);
                    Hu3DMotionSpeedSet(obj->model[k], 1.0f);
                    i++;
                    HuAudFXPlay(0x499);
                }
            }
        }
    }
}

// Load the sprites and create the two players.
void popgunPickoff_PlayersCreate(void) {
    s32 i;

    MgPhysicsInit();
    popgunPickoff_ItemSprites[0] = popgunPickoff_SpriteDataLoad(0x530002);
    popgunPickoff_ItemSprites[1] = popgunPickoff_SpriteDataLoad(0x530003);
    popgunPickoff_ItemSprites[8] = popgunPickoff_SpriteDataLoad(0x530006);
    D_800EC280_minigame = 0;
    for (i = 0; i < 2; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 11, 50, -1, popgunPickoff_PlayerInit);
    }
}

typedef struct PopgunPickoffColorTable {
    s16 v[8][3];
} PopgunPickoffColorTable;

typedef struct PopgunPickoffByteTable {
    u8 v[8];
} PopgunPickoffByteTable;

typedef struct PopgunPickoffMotionTable {
    s32 v[3][8];
} PopgunPickoffMotionTable;

typedef struct PopgunPickoffPlayerSetup {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ f32 startAngle;
    /* 0x18 */ f32 startAngle2;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ s16 resultStep;
    /* 0x22 */ char unk22[2];
    /* 0x24 */ s32 winVoice;
    /* 0x28 */ u8 playerNo;
    /* 0x29 */ u8 chr;
    /* 0x2A */ u8 side;
    /* 0x2B */ u8 level;
    /* 0x2C */ u8 won;
    /* 0x2D */ u8 isCom;
    /* 0x2E */ u8 comState;
    /* 0x2F */ u8 crosshair;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 winAnim;
    /* 0x32 */ u8 loseAnim;
    /* 0x33 */ u8 faceAnim;
} PopgunPickoffPlayerSetup;

typedef struct PopgunPickoffSetupObj {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[0x6C];
    /* 0x0AC */ f32 scale;
    /* 0x0B0 */ char unk0B0[0xA8];
    /* 0x158 */ PopgunPickoffPlayerSetup *player;
} PopgunPickoffSetupObj;

extern s32 D_800A178C_main[][6];
extern u8 popgunPickoff_SideNo;
extern s16 popgunPickoff_PlayerPos[][3];
extern f32 popgunPickoff_PlayerAngle[];
void popgunPickoff_PlayerWorkInit(omObjData *obj, u32 dataNum, u32 dataNum2, u16 player, u16 attr);
void popgunPickoff_PlayerMain(omObjData *);
s16 popgunPickoff_SpriteGroupMake(s16 sprite, s16 count);
void Hu3DModelHookSet(s16, s16, char *);

// Load a player's character, popgun and crosshair.
void popgunPickoff_PlayerInit(omObjData *obj) {
    PopgunPickoffColorTable cursorColors = {
        {
            { 255, 0, 0 },
            { 0, 64, 255 },
            { 255, 128, 255 },
            { 0, 255, 0 },
            { 128, 0, 255 },
            { 255, 128, 128 },
            { 128, 128, 128 },
            { 255, 255, 0 },
        },
    };
    PopgunPickoffByteTable materials = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    PopgunPickoffMotionTable motionFiles = {
        {
            { 165, 165, 165, 165, 165, 165, 165, 28 },
            { 166, 166, 166, 166, 166, 166, 166, 29 },
            { 164, 164, 164, 164, 164, 164, 164, 27 },
        },
    };
    PopgunPickoffSetupObj *data;
    PopgunPickoffPlayerSetup *info;
    s32 i;
    u8 player;
    s8 chr;
    u32 chrDir;
    u32 modelFile;

    for (i = 0; i < 4; i++) {
        if (popgunPickoff_SideNo == GwPlayer[i].group) {
            break;
        }
    }
    player = i;
    chr = GwPlayer[player].chr;
    chrDir = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][2];
    MgShadowTypeSet(1);
    popgunPickoff_PlayerWorkInit(obj, chrDir, modelFile, player, 0x2C9);
    data = obj->data;
    obj->trans.x = popgunPickoff_PlayerPos[popgunPickoff_SideNo][0];
    obj->trans.y = popgunPickoff_PlayerPos[popgunPickoff_SideNo][1];
    obj->trans.z = popgunPickoff_PlayerPos[popgunPickoff_SideNo][2];
    obj->rot.y = popgunPickoff_PlayerAngle[popgunPickoff_SideNo];
    data->angle = obj->rot.y + 180.0;
    obj->scale.x = obj->scale.y = obj->scale.z = data->scale;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 5.0, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    info = data->player;
    info->playerNo = i;
    info->chr = chr;
    info->side = popgunPickoff_SideNo;
    info->startAngle2 = info->startAngle = data->angle;
    info->isCom = GwPlayer[player].stat & 1;
    info->comState = 0;
    info->level = GwPlayer[player].cpu_difficulty;
    info->winVoice = chrDir | 0x2F;
    info->won = 0;
    info->unk1C = 11.0f;
    info->x = obj->trans.x;
    info->y = obj->trans.y;
    info->z = obj->trans.z;
    info->resultStep = 0;
    info->crosshair = popgunPickoff_SpriteGroupMake(popgunPickoff_ItemSprites[0], 1);
    HuSprAttrSet(info->crosshair, 0, 0x9008);
    HuSprColorAlphaSet(info->crosshair, 0, cursorColors.v[chr][0], cursorColors.v[chr][1], cursorColors.v[chr][2], 0x100);
    info->faceAnim = HuCharTexAnimLoad(obj->model[0], 2, materials.v[chr], chrDir | motionFiles.v[2][chr]);
    info->winAnim = HuSprAnimDataLoad(chrDir | motionFiles.v[0][chr]);
    info->loseAnim = HuSprAnimDataLoad(chrDir | motionFiles.v[1][chr]);
    Hu3DModelDynamicFree(obj->model[0]);
    if (popgunPickoff_SideNo == 0) {
        obj->model[2] = ModelRead3(0x530008, 0x2C9);
    } else {
        obj->model[2] = ModelRead3(0x530008, 0x2C9);
        HuSprZRotSet(info->crosshair, 0, 45.0f);
    }
    Hu3DModelHookSet(obj->model[2], obj->model[0], "item_hook");
    Hu3DModelAttrChange(obj->model[2], 0x4000, 0x4000);
    obj->func = popgunPickoff_PlayerMain;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0x4B), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0x4C), 2, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x4D), 0, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 2, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 2, 0x78);
    MgPlayerMotionSet(obj, 0);
    popgunPickoff_SideNo++;
}

typedef struct PopgunPickoffInitMot {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char unk4[8];
} PopgunPickoffInitMot;

typedef struct PopgunPickoffInitWork {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[0xC];
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ char unk050[2];
    /* 0x052 */ u8 unk52;
    /* 0x053 */ char unk053[4];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk058[1];
    /* 0x059 */ s8 playerNo;
    /* 0x05A */ char unk05A[0x42];
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ char unk0A8[4];
    /* 0x0AC */ f32 scale;
    /* 0x0B0 */ char unk0B0[4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unk0B8[0x14];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ char unk0D2[0x16];
    /* 0x0E8 */ PopgunPickoffInitMot *unkE8;
    /* 0x0EC */ char unk0EC[0x6C];
    /* 0x158 */ void *player;
} PopgunPickoffInitWork; // size 0x15C

void MgPlayerFallSpeedSet(omObjData *, f32);
void MgPlayerRadiusSet(omObjData *, f32);
void MgPlayerHeightSet(omObjData *, f32);
void MgPlayerPunchReachSet(omObjData *, f32);
void MgModelVtxBufCopy(s16);

// Allocate and fill a player's work area.
void popgunPickoff_PlayerWorkInit(omObjData *obj, u32 dataNum, u32 dataNum2, u16 player, u16 attr) {
    PopgunPickoffInitWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(PopgunPickoffInitWork), 0x7918);
    memset(obj->data, 0, sizeof(PopgunPickoffInitWork));
    work = obj->data;
    work->unkE8 = HuMemAllocTag(obj->mtncnt * sizeof(PopgunPickoffInitMot), 0x7918);
    memset(work->unkE8, 0, obj->mtncnt * sizeof(PopgunPickoffInitMot));
    work->player = HuMemAllocTag(0x54, 0x7918);
    memset(work->player, 0, 0x54);
    obj->model[0] = ModelRead3(dataNum | dataNum2, attr);
    obj->model[1] = ModelRead2(9, attr);
    MgModelVtxBufCopy(obj->model[1]);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->unkE8[i].unk0 = work->unkE8[i].unk2 = 0;
    }
    work->pad = GwPlayer[player].pad;
    work->unk52 = 0;
    work->unkB4 = 1.0f;
    work->unkD0 = 0xFFFF;
    work->unk4C = 0.5f;
    work->unkCC = 1.0f;
    work->unkA0 = work->unk9C = work->unkA4 = 0.0f;
    work->playerNo = player;
    work->angle = atan2df(-obj->trans.x, -obj->trans.z);
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    switch (dataNum >> 16) {
        case 6:
            work->scale = 0.8f;
            break;
        case 5:
            work->scale = 0.9f;
            break;
        case 4:
        default:
            work->scale = 1.0f;
            break;
    }
}

// Aim, shoot and react to the result.
void popgunPickoff_PlayerMain(omObjData *obj) {
    PopgunPickoffByteTable materials = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    u16 button = 0;
    s32 target = 0;
    PopgunPickoffInitWork *work = obj->data;
    PopgunPickoffPlayer *player = work->player;
    s8 pad = work->pad;
    f32 rotX = obj->rot.x;
    f32 rotY = work->angle;
    s16 stickX;
    s16 stickY;
    f32 unused[4];

    MgPlayerStateGet(obj);
    switch (popgunPickoff_Step) {
        case POPGUN_STEP_INIT:
            MgPlayerMotionSet(obj, 0x26);
            break;
        case POPGUN_STEP_START:
            player->unk30 = 0xFF;
            break;
        case POPGUN_STEP_PLAY:
            if (player->isCom == 0) {
                stickX = D_800CBB6E_main[pad];
                stickY = D_800D20A1_main[pad];
                button = D_800D5558_main[pad];
                if (stickY >= 24) {
                    target = 1;
                } else if (stickY < -23) {
                    target = 7;
                } else {
                    target = 4;
                }
                if (stickX >= 24) {
                    target++;
                } else if (stickX < -23) {
                    target--;
                }
            } else {
                button = popgunPickoff_ComInput(obj);
                target = player->comTarget;
            }
            HuSprAttrReset(player->crosshair, 0, 0x8000);
            HuSprPosSet(player->crosshair, 0, popgunPickoff_Targets[target].screenX, popgunPickoff_Targets[target].screenY);
            rotX = popgunPickoff_AimPitch[target / 3];
            rotY = popgunPickoff_AimYaw[player->side][target % 3];
            break;
        case POPGUN_STEP_TIME_UP:
            HuSprAttrSet(player->crosshair, 0, 0x8000);
            MgPlayerMotionSet(obj, 0);
        case POPGUN_STEP_RESULT:
            MgPlayerMotionSet(obj, 0);
            Hu3DModelAttrChange(obj->model[2], 4, 4);
            rotX = 0.0f;
            if (player->side != 0) {
                if (rotY > -180.0) {
                    rotY = rotY - 20.0;
                } else {
                    rotY = -180.0f;
                }
            } else {
                if (rotY < 180.0) {
                    rotY = rotY + 20.0;
                } else {
                    rotY = 180.0f;
                }
            }
            break;
        case POPGUN_STEP_RESULT_WAIT:
            if (player->resultStep == 0) {
                rotY = 180.0f;
                if (player->won != 0) {
                    GwPlayer[work->playerNo].bonusCoin += 10;
                    MgPlayerMotionSet(obj, 0xD);
                    CharVoicePlayPanPlayer(player->winVoice, -1, player->side);
                    HuCharTexAnimStart(obj->model[0], 2, materials.v[player->chr], player->winAnim);
                } else {
                    MgPlayerMotionSet(obj, 0xE);
                    HuCharTexAnimStart(obj->model[0], 2, materials.v[player->chr], player->loseAnim);
                }
                player->resultStep++;
            }
            break;
        case POPGUN_STEP_FADE:
            if (work != NULL) {
                HuMemFree(work->unkE8);
                HuMemFree(work->player);
                HuMemFree(work);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case POPGUN_STEP_EXIT:
            return;
    }
    if ((button & 0x8000) && (u8)popgunPickoff_ShotFire(obj, target)) {
        HuAudFXPlayPlayer(0x496, work->playerNo);
        Hu3DMotionTimeSet(obj->model[0], 0.0f);
        MgPlayerMotionForce(obj, 0x27);
    }
    work->angle = rotY;
    obj->rot.y = rotY + 180.0;
    obj->rot.x = rotX;
    MgPlayerMotionUpdate(obj);
}

// Choose the computer's window and return its button press.
u16 popgunPickoff_ComInput(omObjData *obj) {
    s16 list[9] = { -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    u8 count = 0;
    PopgunPickoffPlayer *player = ((PopgunPickoffPlayerObj *)obj->data)->player;
    PopgunPickoffTarget *target;
    s32 button = 0;
    s32 i;

    switch (player->comState) {
        case 0:
            for (i = 0; i < 9; i++) {
                target = &popgunPickoff_Targets[i];
                if (target->state != 0) {
                    list[count] = i;
                    count++;
                }
            }
            if (count != 0) {
                player->comTarget = list[(s32)popgunPickoff_RandomGet() % count];
                player->comState++;
            }
            break;
        case 1:
            target = &popgunPickoff_Targets[player->comTarget];
            if (target->kind == POPGUN_KIND_SCORE || (s32)popgunPickoff_RandomGet() % (player->level + 2) == 0) {
                if ((s32)popgunPickoff_RandomGet() % (8 - player->level) == 0) {
                    button = 0x8000;
                }
                if (target->state != 2 && (s32)popgunPickoff_RandomGet() % (player->level + 2) != 0) {
                    player->comState = 0;
                }
            } else {
                player->comState = 0;
            }
            break;
    }
    return button;
}

// Shoot a pellet at a window; returns 0 if none is free.
s32 popgunPickoff_ShotFire(omObjData *obj, s32 window) {
    Vec pos;
    f32 unused[4][4];
    f64 delta[3];
    f64 fall = 0.0;
    PopgunPickoffPlayer *player = ((PopgunPickoffPlayerObj *)obj->data)->player;
    PopgunPickoffTarget *target = &popgunPickoff_Targets[window];
    PopgunPickoffShot *shot;
    s32 time;
    s32 i;

    for (i = 0; i < 128; i++) {
        if (popgunPickoff_Shots[i].state == POPGUN_SHOT_FREE) {
            break;
        }
    }
    if (i == 128) {
        return 0;
    }
    shot = &popgunPickoff_Shots[i];
    popgunPickoff_HookPosGet(obj->model[0], "item_hook", (s16)HmfModelData[obj->model[0]].unk40, &pos);
    shot->pos.x = pos.x;
    shot->pos.y = pos.y;
    shot->pos.z = pos.z - 20.0f;
    delta[0] = target->pos.x - shot->pos.x;
    delta[1] = target->pos.y - shot->pos.y;
    delta[2] = target->pos.z - shot->pos.z;
    time = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]) / 60.0;
    for (i = 1; i <= time; i++) {
        fall += i * -2.0f;
    }
    shot->vx = delta[0] / time;
    shot->vy = (delta[1] - fall) / time;
    shot->vz = delta[2] / time;
    shot->target = window;
    shot->player = player->side;
    shot->state = POPGUN_SHOT_FLY;
    shot->billboard = popgunPickoff_BillboardCreate(popgunPickoff_ItemSprites[1], 0x10001808);
    popgunPickoff_BillboardFrameSet(shot->billboard, player->chr);
    popgunPickoff_BillboardScaleSet(shot->billboard, 1.8f, 1.8f, 1.0f);
    return 1;
}

extern s16 popgunPickoff_SpriteSlotUsed[16];

// Show a sprite in a free slot of 16, turned to the given angle; not called.
s16 popgunPickoff_SpriteSlotAdd(s16 id, s16 x, s16 y, f32 angle) {
    s16 grp;
    s32 i;

    if (id == -1) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (popgunPickoff_SpriteSlotUsed[i] == 0) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    popgunPickoff_SpriteSlotUsed[i] = 1;
    HuSprResSet(grp, i, id, 0);
    HuSprAnmModeSet(grp, i, 2);
    HuSprPosSet(grp, i, x, y);
    HuSprZRotSet(grp, i, angle);
    HuSprAttrReset(grp, i, 0x8000);
    return i;
}

// Return a random number from 0 to 0xFFFF.
u32 popgunPickoff_RandomGet(void) {
    u32 value;

    popgunPickoff_RandomSeed = (popgunPickoff_RandomSeed * 0x41C64E6D) + 0x3039;
    value = (rand8() & 0xFF) + popgunPickoff_RandomSeed;
    popgunPickoff_RandomSeed = value;
    return value >> 0x10;
}

// Angle of a direction in degrees, from 0 to 360.
f32 popgunPickoff_Atan2Deg(f32 x, f32 y) {
    f32 range = 360.0f;
    f32 angle = atan2df(y, x) * 57.29577951308232;

    if (angle < 0.0f) {
        angle += range;
    } else if (angle >= range) {
        angle -= range;
    }
    return angle;
}

// Distance between two points.
f32 popgunPickoff_DistGet(Vec *a, Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z));
}

// Turn a direction into angles about X and Y.
void popgunPickoff_DirToAngles(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = popgunPickoff_Atan2Deg(xz, -dir->y);
    *out++ = popgunPickoff_Atan2Deg(dir->z, dir->x);
    *out = 0.0f;
}

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

// Get the position of a named point on a model.
void popgunPickoff_HookPosGet(s16 model, char *name, s32 arg2, Vec *out) {
    f32 mtx[4][4];
    f32 res[4][4];
    f32 hook[4][4];
    HmfModel *m;

    Hu3DMotionObjMtxGet(model, arg2, name, hook);
    m = &HmfModelData[model];
    HuMtxTransF(mtx, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(mtx, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(mtx, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(hook, mtx, res);
    out->x = res[0][0] + res[1][0] + res[2][0] + res[3][0];
    out->y = res[0][1] + res[1][1] + res[2][1] + res[3][1];
    out->z = res[0][2] + res[1][2] + res[2][2] + res[3][2];
}

// Load a sprite from a file.
s16 popgunPickoff_SpriteDataLoad(s32 fileNum) {
    s16 sprite;
    void *data;

    data = DataRead(fileNum);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite;
}

// Make a group of copies of one sprite.
s16 popgunPickoff_SpriteGroupMake(s16 sprite, s16 count) {
    s16 group;
    s32 i;

    if (sprite == -1) {
        return -1;
    }
    group = HuSprGrpCreate(count, 0);
    if (group == -1) {
        return -1;
    }
    for (i = 0; i < count; i++) {
        HuSprResSet(group, i, sprite, 0);
    }
    return group;
}

// Get one image of a sprite.
HuSprite_Unk84_Unk00_Struct *popgunPickoff_SpriteImageGet(s16 sprite, s16 index) {
    return &HuSprResGet(sprite)->unk00[index];
}

// Allocate the billboards.
void popgunPickoff_BillboardInit(u16 count) {
    PopgunPickoffBillboard *work;
    s16 i;

    popgunPickoff_BillboardMax = count;
    popgunPickoff_Billboard = HuMemAlloc(count * sizeof(PopgunPickoffBillboard));
    for (i = 0; i < 3; i++) {
        popgunPickoff_DrawBuffer[i] = NULL;
    }
    for (i = 0; i < popgunPickoff_BillboardMax; i++) {
        work = &popgunPickoff_Billboard[i];
        work->sprite = NULL;
        work->func = 0;
        work->attr = 0;
        work->alpha = 0x100;
        work->r = work->g = work->b = 0xFF;
        work->time = 0;
        work->frame = 0;
        work->speed = 1.0f;
        work->maskT = 0;
        work->maskS = 0;
        work->centerX = work->centerY = work->centerZ = 0.0f;
        work->pos.x = work->pos.y = work->pos.z = 0.0f;
        work->scale.x = work->scale.y = work->scale.z = 1.0f;
        work->rot.x = work->rot.y = work->rot.z = 0.0f;
    }
}

// Add the commands that load one strip of texture.
void popgunPickoff_BillboardTileLoad(Gfx **gdl, PopgunPickoffImage *img, u8 fmt, u8 siz, u16 lines, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt, s32 mode) {
    Gfx *gfx = *gdl;

    switch (mode) {
        case 0:
            gDPLoadTextureTile_4b(gfx++, 0x0C000000, fmt, img->width, lines, uls, ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 1:
            HuGfxLoadBlock4b(&gfx, (void *)0x0C000000, fmt, img->width, lines, uls, ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 2:
            HuGfxLoadTile(&gfx, (void *)0x0C000000, fmt, siz, img->width, img->height, uls, ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
        case 3:
            HuGfxLoadBlock(&gfx, (void *)0x0C000000, fmt, siz, img->width, lines, uls, ult, lrs, lrt, 0, cms, cmt, masks, maskt, 0, 0);
            break;
    }
    *gdl = gfx;
}

// Build a billboard's display list.
s32 popgunPickoff_BillboardDLBuild(PopgunPickoffBillboard *work) {
    PopgunPickoffImage info;
    Gfx *gfx;
    Gfx *buf;
    Gfx *start;
    PopgunPickoffImage *img;
    s32 fmt;
    s32 siz;
    s32 mode;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 shifts;
    s32 masks;
    s32 shiftt;
    s32 maskt;

    img = ((PopgunPickoffSprite *)work->sprite)->image;
    gfx = buf = HuMemAlloc(0x1000);
    gSPSegment(gfx++, 0x0C, img->data);
    gSPSegment(gfx++, 0x0E, work->vtx);
    start = gfx;
    gDPPipeSync(gfx++);
    switch (((PopgunPickoffSprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            if (((PopgunPickoffSprite *)work->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal16(gfx++, 0, ((PopgunPickoffSprite *)work->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 0;
            break;
        case 8:
            siz = 1;
            if (((PopgunPickoffSprite *)work->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal256(gfx++, ((PopgunPickoffSprite *)work->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 0;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            mode = 2;
            break;
        case 0x20:
            siz = 3;
            fmt = 0;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            mode = 2;
            break;
        case 0x8004:
            siz = 0;
            fmt = 4;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            mode = 0;
            break;
        case 0x8008:
            siz = 1;
            fmt = 4;
            gDPSetTextureLUT(gfx++, G_TT_NONE);
            mode = 2;
            break;
    }
    w = ((img->width << siz) >> 4 << 4) >> siz;
    if (w < img->width) {
        w += 16 >> siz;
    }
    switch (fmt) {
        case 2:
            if ((0x1000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x1000 >> siz) / w;
            }
            break;
        case 4:
            if (img->height * w <= 0x1000) {
                lines = img->height;
            } else {
                lines = 0x1000 / w;
            }
            break;
        default:
            if ((0x2000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x2000 >> siz) / w;
            }
            break;
    }
    n = img->height / lines;
    rem = img->height - n * lines;
    if (img->width % (16 >> siz) == 0 && (u32)((lines * img->width) << siz) <= 0x1000 && (popgunPickoff_TexLineMax[img->width >> popgunPickoff_TexelShift[siz]] >= lines || lines == popgunPickoff_TexLineExact[img->width >> popgunPickoff_TexelShift[siz]])) {
        mode++;
    }
    if (work->attr & 0xC0000) {
        masks = work->maskS;
        shifts = (work->attr >> 18) - 1;
    } else {
        masks = 0;
        shifts = 0;
    }
    if (work->attr & 0x300000) {
        maskt = work->maskT;
        shiftt = (work->attr >> 20) - 1;
    } else {
        maskt = 0;
        shiftt = 0;
    }
    gDPPipeSync(gfx++);
    info = *img;
    info.data = (void *)0x0C000000;
    if ((((work->attr >> 31) == -1) & (n == 1)) && rem == 0) {
        popgunPickoff_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, 0, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
        gSPVertex(gfx++, 0x0E000000, 5, 0);
        gSP2Triangles(gfx++, 0, 2, 4, 0, 2, 3, 4, 0);
        gSP2Triangles(gfx++, 0, 4, 1, 0, 4, 3, 1, 0);
    } else {
        for (i = 0; i < n; i++) {
            popgunPickoff_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, i * lines, img->width - 1, (i + 1) * lines - 1, shifts, shiftt, masks, maskt, mode);
            gSPVertex(gfx++, 0x0E000000 + i * 32, 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        }
        if (rem != 0) {
            popgunPickoff_BillboardTileLoad(&gfx, &info, fmt, siz, rem, 0, i * lines, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
            gSPVertex(gfx++, 0x0E000000 + i * 32, 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        }
    }
    gSPEndDisplayList(gfx++);
    work->gfxCount = (gfx - start);
    work->dl = HuMemAlloc(work->gfxCount * 8);
    memcpy(work->dl, start, work->gfxCount * 8);
    HuMemFree(buf);
    return 1;
}

// Create a billboard for a sprite.
s32 popgunPickoff_BillboardCreate(s16 index, s32 flags) {
    PopgunPickoffBillboard *work;
    PopgunPickoffImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;
    s32 id;

    for (id = 0; id < popgunPickoff_BillboardMax; id++) {
        if (popgunPickoff_Billboard[id].sprite == NULL) {
            break;
        }
    }
    if (id == popgunPickoff_BillboardMax) {
        return -1;
    }
    work = &popgunPickoff_Billboard[id];
    work->sprite = D_800C9530_main[index];
    work->attr = flags;
    work->mode = 7;
    img = ((PopgunPickoffSprite *)work->sprite)->image;
    switch (((PopgunPickoffSprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 0;
            break;
        case 0x20:
            siz = 3;
            fmt = 0;
            break;
        case 0x8004:
            siz = 0;
            fmt = 4;
            break;
        case 0x8008:
            siz = 1;
            fmt = 4;
            break;
    }
    w = ((img->width << siz) >> 4 << 4) >> siz;
    if (w < img->width) {
        w += 16 >> siz;
    }
    switch (fmt) {
        case 2:
            if ((0x1000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x1000 >> siz) / w;
            }
            break;
        case 4:
            if (img->height * w <= 0x1000) {
                lines = img->height;
            } else {
                lines = 0x1000 / w;
            }
            break;
        default:
            if ((0x2000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x2000 >> siz) / w;
            }
            break;
    }
    n = img->height / lines;
    rem = img->height - n * lines;
    work->vtxRows = n + 2;
    work->stripLines = lines;
    work->vtx = HuMemAlloc((n + 2) * 32);
    for (i = 0; i < n + 1; i++) {
        work->vtx[i * 2].v.ob[0] = 0;
        work->vtx[i * 2 + 1].v.ob[0] = img->width;
        work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = -i * lines;
        work->vtx[i * 2].v.tc[0] = 0;
        work->vtx[i * 2 + 1].v.tc[0] = img->width << 6;
        work->vtx[i * 2].v.tc[1] = (i * lines) << 6;
        work->vtx[i * 2 + 1].v.tc[1] = (i * lines) << 6;
        for (j = 0; j < 2; j++) {
            work->vtx[i * 2 + j].v.ob[2] = 0;
            work->vtx[i * 2 + j].v.cn[0] = 0xFF;
            work->vtx[i * 2 + j].v.cn[1] = 0xFF;
            work->vtx[i * 2 + j].v.cn[2] = 0xFF;
            work->vtx[i * 2 + j].v.cn[3] = 0xFF;
        }
    }
    if (rem != 0) {
        work->vtx[i * 2].v.ob[0] = 0;
        work->vtx[i * 2 + 1].v.ob[0] = img->width;
        work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = img->height;
        work->vtx[i * 2].v.tc[0] = 0;
        work->vtx[i * 2 + 1].v.tc[0] = img->width << 6;
        work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = img->height << 6;
        for (j = 0; j < 2; j++) {
            work->vtx[i * 2 + j].v.ob[2] = 0;
            work->vtx[i * 2 + j].v.cn[0] = 0xFF;
            work->vtx[i * 2 + j].v.cn[1] = 0xFF;
            work->vtx[i * 2 + j].v.cn[2] = 0xFF;
            work->vtx[i * 2 + j].v.cn[3] = 0xFF;
        }
    } else if (n == 1) {
        work->vtx[4].v.ob[0] = img->width * 0.5;
        work->vtx[4].v.ob[1] = -img->height * 0.5;
        work->vtx[4].v.ob[2] = 0;
        work->vtx[4].v.tc[0] = img->width * 0.5 * 64.0;
        work->vtx[4].v.tc[1] = img->height * 0.5 * 64.0;
        work->vtx[4].v.cn[0] = 0xFF;
        work->vtx[4].v.cn[1] = 0xFF;
        work->vtx[4].v.cn[2] = 0xFF;
        work->vtx[4].v.cn[3] = 0xFF;
    }
    if ((s16)popgunPickoff_BillboardDLBuild(work) == 0) {
        HuMemFree(work->vtx);
        id = -1;
    }
    return (s16)id;
}

// Give a billboard another sprite and rebuild it.
void popgunPickoff_BillboardSpriteChange(s16 id, s16 index) {
    PopgunPickoffBillboard *work;
    PopgunPickoffImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;

    work = &popgunPickoff_Billboard[id];
    work->sprite = D_800C9530_main[index];
    img = ((PopgunPickoffSprite *)work->sprite)->image;
    HuMemFree(work->vtx);
    HuMemFree(work->dl);
    switch (((PopgunPickoffSprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((PopgunPickoffSprite *)work->sprite)->type == 1) ? 3 : 0;
            break;
        case 0x20:
            siz = 3;
            fmt = 0;
            break;
        case 0x8004:
            siz = 0;
            fmt = 4;
            break;
        case 0x8008:
            siz = 1;
            fmt = 4;
            break;
    }
    w = ((img->width << siz) >> 4 << 4) >> siz;
    if (w < img->width) {
        w += 16 >> siz;
    }
    switch (fmt) {
        case 2:
            if ((0x1000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x1000 >> siz) / w;
            }
            break;
        case 4:
            if (img->height * w <= 0x1000) {
                lines = img->height;
            } else {
                lines = 0x1000 / w;
            }
            break;
        default:
            if ((0x2000 >> siz) >= img->height * w) {
                lines = img->height;
            } else {
                lines = (0x2000 >> siz) / w;
            }
            break;
    }
    n = img->height / lines;
    rem = img->height - n * lines;
    work->vtxRows = n + 2;
    work->stripLines = lines;
    work->vtx = HuMemAlloc((n + 2) * 32);
    for (i = 0; i < n + 1; i++) {
        work->vtx[i * 2].v.ob[0] = 0;
        work->vtx[i * 2 + 1].v.ob[0] = img->width;
        work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = -i * lines;
        work->vtx[i * 2].v.tc[0] = 0;
        work->vtx[i * 2 + 1].v.tc[0] = img->width << 6;
        work->vtx[i * 2].v.tc[1] = (i * lines) << 6;
        work->vtx[i * 2 + 1].v.tc[1] = (i * lines) << 6;
        for (j = 0; j < 2; j++) {
            work->vtx[i * 2 + j].v.ob[2] = 0;
            work->vtx[i * 2 + j].v.cn[0] = 0xFF;
            work->vtx[i * 2 + j].v.cn[1] = 0xFF;
            work->vtx[i * 2 + j].v.cn[2] = 0xFF;
            work->vtx[i * 2 + j].v.cn[3] = 0xFF;
        }
    }
    if (rem != 0) {
        work->vtx[i * 2].v.ob[0] = 0;
        work->vtx[i * 2 + 1].v.ob[0] = img->width;
        work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = img->height;
        work->vtx[i * 2].v.tc[0] = 0;
        work->vtx[i * 2 + 1].v.tc[0] = img->width << 6;
        work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = img->height << 6;
        for (j = 0; j < 2; j++) {
            work->vtx[i * 2 + j].v.ob[2] = 0;
            work->vtx[i * 2 + j].v.cn[0] = 0xFF;
            work->vtx[i * 2 + j].v.cn[1] = 0xFF;
            work->vtx[i * 2 + j].v.cn[2] = 0xFF;
            work->vtx[i * 2 + j].v.cn[3] = 0xFF;
        }
    } else if (n == 1) {
        work->vtx[4].v.ob[0] = img->width * 0.5;
        work->vtx[4].v.ob[1] = -img->height * 0.5;
        work->vtx[4].v.ob[2] = 0;
        work->vtx[4].v.tc[0] = img->width * 0.5 * 64.0;
        work->vtx[4].v.tc[1] = img->height * 0.5 * 64.0;
        work->vtx[4].v.cn[0] = 0xFF;
        work->vtx[4].v.cn[1] = 0xFF;
        work->vtx[4].v.cn[2] = 0xFF;
        work->vtx[4].v.cn[3] = 0xFF;
    }
    popgunPickoff_BillboardDLBuild(work);
}

// Give a billboard another sprite of the same size.
void popgunPickoff_BillboardSpriteSet(s16 id, s16 index) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->sprite = D_800C9530_main[index];
        work->r = work->g = work->b = 0xFF;
        work->alpha = 0xFF;
        work->time = 0;
        work->frame = 0;
        work->speed = 1.0f;
    }
}

// Set the frame.
void popgunPickoff_BillboardFrameSet(s16 id, s32 value) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->frame = value;
        work->time = 0;
    }
}

// Set the animation speed.
void popgunPickoff_BillboardSpeedSet(s16 id, f32 value) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->speed = value;
    }
}

// Set the center point.
void popgunPickoff_BillboardCenterSet(s16 id, f32 x, f32 y, f32 z) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->attr |= 0x4000000;
        work->centerX = x;
        work->centerY = y;
        work->centerZ = z;
    }
}

// Set the depth of the center point.
void popgunPickoff_BillboardCenterZSet(s16 id, f32 value) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->centerZ = value;
    }
}

// Set the position.
void popgunPickoff_BillboardPosSet(s16 id, f32 x, f32 y, f32 z) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->pos.x = x;
        work->pos.y = y;
        work->pos.z = z;
    }
}

// Move by an amount.
void popgunPickoff_BillboardPosAdd(s16 id, f32 x, f32 y, f32 z) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->pos.x += x;
        work->pos.y += y;
        work->pos.z += z;
    }
}

// Set the scale.
void popgunPickoff_BillboardScaleSet(s16 id, f32 x, f32 y, f32 z) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->scale.x = x;
        work->scale.y = y;
        work->scale.z = z;
    }
}

// Set the rotation.
void popgunPickoff_BillboardRotSet(s16 id, f32 x, f32 y, f32 z) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->rot.x = x;
        work->rot.y = y;
        work->rot.z = z;
    }
}

// Turn attribute bits on.
void popgunPickoff_BillboardAttrSet(s16 id, s32 flag) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->attr |= flag;
    }
}

// Turn attribute bits off.
void popgunPickoff_BillboardAttrReset(s16 id, s32 flag) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->attr &= ~flag;
    }
}

// Get the attribute bits.
s32 popgunPickoff_BillboardAttrGet(s16 id) {
    PopgunPickoffBillboard *entity;

    if (id != -1) {
        entity = &popgunPickoff_Billboard[id];
        return entity->attr;
    }
}

// Set how it turns to the camera.
void popgunPickoff_BillboardModeSet(s16 id, s32 value) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->mode = value;
    }
}

// Get a billboard.
PopgunPickoffBillboard *popgunPickoff_BillboardGet(s16 id) {
    if (id == -1) {
        return NULL;
    }
    return &popgunPickoff_Billboard[id];
}

// Get a billboard's vertices.
void *popgunPickoff_BillboardVtxGet(s16 id) {
    PopgunPickoffBillboard *work;

    if (id == -1) {
        return NULL;
    }
    work = &popgunPickoff_Billboard[id];
    return work->vtx;
}

// Set the size of a one strip billboard.
s32 popgunPickoff_BillboardSizeSet(s16 id, s16 x, s16 y) {
    PopgunPickoffBillboard *work;
    Vtx *vtx;

    if (id == -1) {
        return FALSE;
    }
    work = &popgunPickoff_Billboard[id];
    if (work->vtxRows != 3) {
        return FALSE;
    }
    work->attr |= 0x80000000;
    vtx = &work->vtx[4];
    vtx->v.ob[0] = x;
    vtx->v.ob[1] = -y;
    vtx->v.ob[2] = 0;
    vtx->v.tc[0] = x * 64;
    vtx->v.tc[1] = y * 64;
    return TRUE;
}

// Set the color and transparency.
void popgunPickoff_BillboardColorSet(s16 id, s32 r, s32 g, s32 b, u16 a) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->r = r;
        work->g = g;
        work->b = b;
        work->alpha = a;
    }
}

// Free a billboard.
void popgunPickoff_BillboardKill(s16 id) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        if (work->sprite != NULL) {
            HuMemFree(work->dl);
            HuMemFree(work->vtx);
            work->sprite = NULL;
            work->attr = 0;
            work->alpha = 0x100;
            work->r = work->g = work->b = 0xFF;
            work->time = 0;
            work->frame = 0;
            work->maskT = 0;
            work->maskS = 0;
            work->centerX = work->centerY = work->centerZ = 0.0f;
            work->pos.x = work->pos.y = work->pos.z = 0.0f;
            work->scale.x = work->scale.y = work->scale.z = 1.0f;
            work->rot.x = work->rot.y = work->rot.z = 0.0f;
            work->speed = 1.0f;
        }
    }
}

// Switch a dark blue tint.
void popgunPickoff_BillboardDarkSet(s32 id, s32 dark) {
    PopgunPickoffBillboard *work;
    s32 i;

    work = &popgunPickoff_Billboard[id];
    if (dark) {
        work->attr |= 0x10000;
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i].v.cn[0] = 0;
            work->vtx[i].v.cn[1] = 0;
            work->vtx[i].v.cn[2] = 0x80;
        }
    } else {
        work->attr &= ~0x10000;
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i].v.cn[0] = 0xFF;
            work->vtx[i].v.cn[1] = 0xFF;
            work->vtx[i].v.cn[2] = 0xFF;
            work->vtx[i].v.cn[3] = 0xFF;
        }
    }
}

// Mirror the picture left to right.
void popgunPickoff_BillboardFlipXSet(s32 id, s32 flip) {
    PopgunPickoffBillboard *work;
    s32 i;

    work = &popgunPickoff_Billboard[id];
    if (flip) {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = ((PopgunPickoffSprite *)work->sprite)->image->width << 6;
            work->vtx[i * 2 + 1].v.tc[0] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = 0;
            work->vtx[i * 2 + 1].v.tc[0] = ((PopgunPickoffSprite *)work->sprite)->image->width << 6;
        }
    }
}

// Flip the picture top to bottom.
void popgunPickoff_BillboardFlipYSet(s32 id, s32 vertical) {
    PopgunPickoffBillboard *work;
    s32 rem;
    s32 i;

    work = &popgunPickoff_Billboard[id];
    rem = ((PopgunPickoffSprite *)work->sprite)->image->height - (work->vtxRows - 2) * (u8)work->stripLines;
    if (vertical) {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = ((PopgunPickoffSprite *)work->sprite)->image->height - i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = ((PopgunPickoffSprite *)work->sprite)->image->height;
        }
    }
}

// Set a function to run each frame.
void popgunPickoff_BillboardFuncSet(s16 id, s32 value) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->func = value;
    }
}

// Set texture wrapping and rebuild.
void popgunPickoff_BillboardWrapSet(s16 id, u8 maskS, u8 maskT, s32 flags) {
    PopgunPickoffBillboard *work;

    if (id != -1) {
        work = &popgunPickoff_Billboard[id];
        work->maskS = maskS;
        work->maskT = maskT;
        work->attr |= flags;
        HuMemFree(work->dl);
        popgunPickoff_BillboardDLBuild(work);
    }
}

// Switch every vertex to dark blue with no alpha, or back to white.
void popgunPickoff_BillboardShadeSet(s16 id, s32 shade) {
    PopgunPickoffBillboard *entity;
    s32 i;
    s32 blue;

    if (id != -1) {
        entity = &popgunPickoff_Billboard[id];
        if (shade) {
            shade = 0;
            blue = 0x70;
        } else {
            shade = -1;
            blue = -1;
        }
        for (i = 0; i < entity->vtxRows; i++) {
            entity->vtx[i].v.cn[0] = entity->vtx[i].v.cn[1] = entity->vtx[i].v.cn[3] = shade;
            entity->vtx[i].v.cn[2] = blue;
        }
    }
}

extern s32 popgunPickoff_BufferNo;
extern void *popgunPickoff_DrawBufferPos;
extern s32 popgunPickoff_DrawBufferSize;

// Get this frame's drawing buffer.
void popgunPickoff_BillboardBufferSwap(void) {
    PopgunPickoffBillboard *work;
    s32 i;

    popgunPickoff_BufferNo++;
    if (popgunPickoff_BufferNo >= 3) {
        popgunPickoff_BufferNo = 0;
    }
    popgunPickoff_DrawBufferSize = 0;
    for (i = 0; i < popgunPickoff_BillboardMax; i++) {
        work = &popgunPickoff_Billboard[i];
        if (work->sprite != NULL) {
            popgunPickoff_DrawBufferSize += 0x40 + (work->gfxCount * 8 + work->vtxRows * 32);
        }
    }
    if (popgunPickoff_DrawBuffer[popgunPickoff_BufferNo] != NULL) {
        HuMemFree(popgunPickoff_DrawBuffer[popgunPickoff_BufferNo]);
    }
    if (popgunPickoff_DrawBufferSize != 0) {
        popgunPickoff_DrawBuffer[popgunPickoff_BufferNo] = HuMemAlloc(popgunPickoff_DrawBufferSize);
    } else {
        popgunPickoff_DrawBuffer[popgunPickoff_BufferNo] = NULL;
    }
    popgunPickoff_DrawBufferPos = popgunPickoff_DrawBuffer[popgunPickoff_BufferNo];
}

typedef struct PopgunPickoffDrawCam {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec at;
    /* 0x28 */ Vec up;
} PopgunPickoffDrawCam; // sizeof 0x34

typedef struct PopgunPickoffSortNode {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ void *sprite;
    /* 0x0C */ struct PopgunPickoffSortNode *prev;
    /* 0x10 */ struct PopgunPickoffSortNode *next;
    /* 0x14 */ char unk14[0xC];
    /* 0x20 */ u16 alpha;
    /* 0x22 */ char unk22[6];
    /* 0x28 */ s32 attr;
    /* 0x2C */ char unk2C[0x14];
    /* 0x40 */ Vec pos;
    /* 0x4C */ char unk4C[0x18];
    /* 0x64 */ f32 depth;
} PopgunPickoffSortNode; // sizeof 0x68

extern PopgunPickoffSortNode popgunPickoff_SortList;
extern PopgunPickoffSortNode popgunPickoff_XluSortList;

void func_8007DE20_main(void *, void *, void *);

// Sort the visible billboards by depth.
void popgunPickoff_BillboardSort(PopgunPickoffDrawCam *cam, void *view) {
    PopgunPickoffSortNode tail1;
    PopgunPickoffSortNode tail2;
    u8 pad[0x400];
    f32 mtx[4][4];
    PopgunPickoffSortNode *node;
    PopgunPickoffSortNode *p;
    f32 xmin;
    f32 xmax;
    f32 zmin;
    f32 zmax;
    f64 z;
    s32 i;

    xmin = cam->at.x - 640.0;
    xmax = cam->at.x + 640.0;
    zmin = cam->at.z - 640.0;
    zmax = cam->at.z + 640.0;
    popgunPickoff_SortList.depth = 0.0f;
    popgunPickoff_XluSortList.depth = 99999.9f;
    tail1.depth = -99999.9f;
    tail2.depth = 0.0f;
    popgunPickoff_XluSortList.prev = NULL;
    popgunPickoff_SortList.prev = NULL;
    popgunPickoff_SortList.next = &tail1;
    popgunPickoff_XluSortList.next = &tail2;
    tail1.prev = &popgunPickoff_SortList;
    tail2.prev = &popgunPickoff_XluSortList;
    tail2.next = NULL;
    tail1.next = NULL;
    for (i = 0; i < popgunPickoff_BillboardMax; i++) {
        node = (PopgunPickoffSortNode *)&popgunPickoff_Billboard[i];
        if (node->sprite == NULL) {
            continue;
        }
        if (node->pos.x < xmin || xmax < node->pos.x) {
            continue;
        }
        if (node->pos.z < zmin || zmax < node->pos.z) {
            continue;
        }
        func_8007DFE0_main(mtx, node->pos.x, node->pos.y, node->pos.z);
        func_8007DE20_main(mtx, view, mtx);
        node->depth = mtx[3][2];
        z = node->depth;
        if (z > 0.0) {
            continue;
        }
        if ((node->attr & 0x1000) && node->alpha < 0x100) {
            node->depth = -z;
            p = &popgunPickoff_XluSortList;
        } else {
            p = &popgunPickoff_SortList;
        }
        for (p = p->next; p->depth > node->depth; p = p->next) {
        }
        p->prev->next = node;
        node->prev = p->prev;
        node->next = p;
        p->prev = node;
    }
    tail1.prev->next = tail2.prev->next = NULL;
}

// PopgunPickoffDrawCam is defined above popgunPickoff_BillboardSort

typedef struct PopgunPickoffDrawEntry {
    /* 0x00 */ u32 seg;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ u16 x;
    /* 0x0A */ u16 y;
} PopgunPickoffDrawEntry; // sizeof 0xC

typedef struct PopgunPickoffDrawModel {
    /* 0x00 */ PopgunPickoffDrawEntry *entries;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ u16 flags;
} PopgunPickoffDrawModel;

typedef struct PopgunPickoffDrawNode {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ void *vtx;
    /* 0x08 */ PopgunPickoffDrawModel *model;
    /* 0x0C */ char unk0C[4];
    /* 0x10 */ struct PopgunPickoffDrawNode *next;
    /* 0x14 */ char unk14[4];
    /* 0x18 */ u8 nvtx;
    /* 0x19 */ char unk19;
    /* 0x1A */ u8 mode;
    /* 0x1B */ char unk1B[2];
    /* 0x1D */ u8 r;
    /* 0x1E */ u8 g;
    /* 0x1F */ u8 b;
    /* 0x20 */ union {
        u16 h;
        struct {
            u8 hi;
            u8 a;
        } c;
    } alpha;
    /* 0x22 */ u16 ngfx;
    /* 0x24 */ s16 entry;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ s32 flags;
    /* 0x2C */ char unk2C[8];
    /* 0x34 */ f32 x;
    /* 0x38 */ f32 y;
    /* 0x3C */ f32 z;
    /* 0x40 */ Vec trans;
    /* 0x4C */ Vec scale;
    /* 0x58 */ Vec rot;
} PopgunPickoffDrawNode;

extern PopgunPickoffDrawNode *popgunPickoff_SortListNext;
extern PopgunPickoffDrawNode *popgunPickoff_XluSortListNext;
void popgunPickoff_DirToAngles(Vec *, f32 *);
void popgunPickoff_BillboardBufferSwap(void);
void popgunPickoff_BillboardSort(PopgunPickoffDrawCam *, void *);
Gfx *popgunPickoff_BillboardDLAdd(Gfx *, PopgunPickoffDrawNode *, void *, f32 *);
void popgunPickoff_BillboardAnimUpdate(void);
extern s8 HmfPauseF;

// Draw all billboards for one camera.
void popgunPickoff_BillboardDraw(Gfx **gfxp, s32 arg1, PopgunPickoffDrawCam *cam) {
    u8 pad0[0x80];
    u8 mtx[0x140];
    f32 dirAngles[4];
    Vec dir;
    u8 pad[0x800];
    Gfx *gfx;
    PopgunPickoffDrawNode *node;

    gfx = *gfxp;
    guLookAtF(mtx, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    dir.x = cam->pos.x - cam->at.x;
    dir.y = cam->pos.y - cam->at.y;
    dir.z = cam->pos.z - cam->at.z;
    popgunPickoff_DirToAngles(&dir, dirAngles);
    popgunPickoff_BillboardBufferSwap();
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode(gfx++, 0x060600);
    gSPSetGeometryMode(gfx++, 0x280004);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    popgunPickoff_BillboardSort(cam, mtx);
    for (node = popgunPickoff_SortListNext; node != NULL; node = node->next) {
        gfx = popgunPickoff_BillboardDLAdd(gfx, node, mtx, dirAngles);
    }
    for (node = popgunPickoff_XluSortListNext; node != NULL; node = node->next) {
        gfx = popgunPickoff_BillboardDLAdd(gfx, node, mtx, dirAngles);
    }
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxp = gfx;
    if (!HmfPauseF) {
        popgunPickoff_BillboardAnimUpdate();
    }
}

extern s16 popgunPickoff_BillboardFilter[];
extern s16 popgunPickoff_BillboardPerspective[];
extern s16 popgunPickoff_BillboardAlphaMode[];
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void HuMtxRotXF(f32 (*)[4], f32);
void Hu3DMtxRotCancel(f32 (*)[4], f32 (*)[4]);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

#define PGD_W(a, b)               \
    {                             \
        Gfx *_g = (Gfx *)(gfx++); \
        _g->words.w0 = (a);       \
        _g->words.w1 = (b);       \
    }

// Add one billboard to the display list.
Gfx *popgunPickoff_BillboardDLAdd(Gfx *gfx, PopgunPickoffDrawNode *node, void *view, f32 *dirAngles) {
    f32 scaleMtx[4][4];
    f32 m[4][4];
    f32 mf[4][4];
    f32 tmp[4][4];
    PopgunPickoffDrawEntry *entry;
    u8 *vtx;
    Mtx *mtx;
    Gfx *dl;
    u16 mflags;
    s32 cc;
    s32 rm;

    entry = &node->model->entries[node->entry];
    PGD_W(0xE7000000, 0);
    PGD_W(0xE3001201, popgunPickoff_BillboardPerspective[(node->flags >> 2) & 3]);
    PGD_W(0xE3001801, popgunPickoff_BillboardFilter[(node->flags >> 4) & 3]);
    PGD_W(0xE2001E01, popgunPickoff_BillboardAlphaMode[(node->flags >> 22) & 3]);
    if (node->flags & 0x10000) {
        PGD_W(0xD9FFFFFF, 0x20000);
    } else {
        PGD_W(0xD9FDFFFF, 0);
    }
    mflags = node->model->flags;
    rm = 0x110000;
    if (node->flags & 0x8000000) {
        rm = 0xC8004000;
    }
    if (node->flags & 0x1000) {
        if (mflags & 0x8000) {
            cc = 0x4850;
            rm = 0x100000;
            if (node->alpha.h == 0x100) {
                PGD_W(0xFCFFFE04, 0xFFFDF3F8);
            } else {
                PGD_W(0xFCFF9604, 0xFF11FFFF);
            }
        } else if (node->alpha.h == 0x100) {
            cc = 0x3038;
            if (node->flags & 0x2000000) {
                PGD_W(0xFC60FE04, 0x3FFDF3F8);
            } else {
                PGD_W(0xFC127E04, 0xFFFFF3F8);
            }
        } else {
            cc = 0x4850;
            rm = 0x100000;
            if (node->flags & 0x2000000) {
                PGD_W(0xFC609604, 0x3F11FFFF);
            } else {
                PGD_W(0xFC121604, 0xFF13FFFF);
            }
        }
    } else {
        cc = 0x2030;
        if (node->flags & 0x2000000) {
            PGD_W(0xFC6097FF, 0x3FFDFE38);
        } else {
            PGD_W(0xFC1217FF, 0xFFFFFE38);
        }
    }
    switch ((node->flags >> 10) & 3) {
        case 0:
            cc |= 0x200;
            break;
        case 2:
            cc |= 0x40;
            if ((node->flags & 0x1000) && node->alpha.h != 0x100) {
                cc |= 0x180;
            }
        case 1:
            cc |= 8;
            break;
    }
    if (node->flags & 0x2000) {
        cc |= 0xC00;
    }
    if (node->flags & 0x8000000) {
        PGD_W(0xD9FFFFFF, 0x10000);
        PGD_W(0xE200001C, cc | rm | 0xC8000000);
    } else {
        PGD_W(0xD9FEFFFF, 0);
        PGD_W(0xE200001C, cc | rm | 0x0C080000);
    }
    PGD_W(0xFA000000, (node->r << 24) | (node->g << 16) | (node->b << 8) | node->alpha.c.a);
    vtx = popgunPickoff_DrawBufferPos;
    mtx = (Mtx *)(vtx + node->nvtx * 32);
    dl = (Gfx *)(mtx + 1);
    popgunPickoff_DrawBufferPos = dl + node->ngfx;
    guMtxIdentF(mf);
    if (node->flags & 0x4000000) {
        mf[3][0] = -node->x;
        mf[3][1] = node->y;
    } else {
        mf[3][0] = -entry->x;
        mf[3][1] = entry->y;
    }
    mf[3][2] = node->z;
    Hu3DMtxCopy(m, view);
    Hu3DMtxTransApply((Mtx *)m, node->trans.x, node->trans.y, node->trans.z);
    Hu3DMtxRotApply(m, node->rot.x, node->rot.y, node->rot.z);
    Hu3DMtxScaleApply(m, node->scale.x, node->scale.y, node->scale.z);
    switch (node->mode) {
        case 1:
            HuMtxRotXF(m, dirAngles[0]);
            break;
        case 2:
            HuMtxRotYF((f32 *)m, dirAngles[1]);
            break;
        case 7:
            scaleMtx[0][0] = node->scale.x;
            scaleMtx[1][1] = node->scale.y;
            scaleMtx[2][2] = node->scale.z;
            scaleMtx[3][3] = 1.0f;
            scaleMtx[0][1] = scaleMtx[0][2] = scaleMtx[0][3] = scaleMtx[1][0] = scaleMtx[1][2] = scaleMtx[1][3] = scaleMtx[2][0] = scaleMtx[2][1] = scaleMtx[2][3] = scaleMtx[3][0] = scaleMtx[3][1] = scaleMtx[3][2] = 0.0f;
            Hu3DMtxRotCancel(m, tmp);
            Hu3DMtxCat(scaleMtx, tmp, m);
            break;
        case 4:
            break;
    }
    func_8007DE20_main(mf, m, m);
    guMtxF2L(m, mtx);
    PGD_W(0xDA380003, osVirtualToPhysical(mtx));
    PGD_W(0xDB060030, entry->seg);
    PGD_W(0xDB060038, (u32)vtx);
    memcpy(vtx, node->vtx, node->nvtx * 32);
    memcpy(dl, node->gfx, node->ngfx * 8);
    if (!(node->flags & 0x8000)) {
        PGD_W(0xDE000000, (u32)dl);
    }
    return gfx;
}

typedef struct PopgunPickoffAnimData {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ u16 frameNum;
} PopgunPickoffAnimData;

typedef struct PopgunPickoffAnimEnt {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ PopgunPickoffAnimData *anim;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ void (*func)(struct PopgunPickoffAnimEnt *);
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ s16 frame;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ s32 attr;
    /* 0x2C */ f32 time;
    /* 0x30 */ f32 speed;
    /* 0x34 */ char unk34[0x34];
} PopgunPickoffAnimEnt; // sizeof 0x68

void popgunPickoff_BillboardKill(s16);

// Advance the billboard animations.
void popgunPickoff_BillboardAnimUpdate(void) {
    PopgunPickoffAnimEnt *ent;
    PopgunPickoffAnimData *anim;
    s32 i;
    s32 num;

    for (i = 0; i < popgunPickoff_BillboardMax; i++) {
        ent = (PopgunPickoffAnimEnt *)&popgunPickoff_Billboard[i];
        if (ent->func != NULL) {
            ent->func(ent);
        }
        anim = ent->anim;
        if (anim == NULL) {
            continue;
        }
        if (ent->attr & 0x8000) {
            continue;
        }
        if (ent->attr & 0x10000000) {
            continue;
        }
        num = anim->frameNum;
        ent->time += ent->speed;
        if (ent->time >= 1.0) {
            do {
                ent->frame++;
                ent->time -= 1.0f;
                if (ent->frame >= num) {
                    if (ent->attr & 0x20000000) {
                        ent->attr |= 0x8000;
                        ent->frame--;
                        ent->time += 1.0f;
                        if (ent->attr & 0x40000000) {
                            popgunPickoff_BillboardKill(i);
                        }
                        break;
                    } else if (ent->attr & 0x40000000) {
                        ent->frame--;
                        break;
                    } else {
                        ent->frame = 0;
                    }
                }
            } while (ent->time >= 1.0);
        }
    }
}

// Free every billboard.
void popgunPickoff_BillboardKillAll(void) {
    s32 i;

    for (i = 0; i < popgunPickoff_BillboardMax; i++) {
        popgunPickoff_BillboardKill(i);
    }
    for (i = 0; i < 3; i++) {
        if (popgunPickoff_DrawBuffer[i] != NULL) {
            HuMemFree(popgunPickoff_DrawBuffer[i]);
        }
    }
    HuMemFree(popgunPickoff_Billboard);
}
