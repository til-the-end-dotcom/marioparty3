#include "common.h"
#include "crowdCover.h"
void guLookAtF(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);

void HuGfxLoadBlock4b(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void HuGfxLoadTile(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct CrowdCoverImage {
    /* 0x00 */ void *data;
    /* 0x04 */ u16 width;
    /* 0x06 */ u16 height;
    /* 0x08 */ s32 unk08;
} CrowdCoverImage;

typedef struct CrowdCoverSprite {
    /* 0x00 */ CrowdCoverImage *image;
    /* 0x04 */ void *unk04;
    /* 0x08 */ void *unk08;
    /* 0x0C */ void *palette;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 bits;
    /* 0x1A */ u16 type;
} CrowdCoverSprite;

extern s32 crowdCover_TexelShift[];
extern s16 crowdCover_TexLineMax[];
extern s16 crowdCover_TexLineExact[];
void crowdCover_BillboardTileLoad(Gfx **, CrowdCoverImage *, u8, u8, u16, u16, u16, u16, u16, u16, u16, u16, u16, s32);
void *memcpy(void *, const void *, unsigned int);

typedef struct CrowdCoverPerson {
    /* 0x00 */ s16 billboard;
    /* 0x02 */ s16 shadow;
    /* 0x04 */ s16 dir;
    /* 0x06 */ u8 animDir;
    /* 0x07 */ u8 animStep;
    /* 0x08 */ u8 state;
    /* 0x09 */ u8 timer;
    /* 0x0A */ char unk0A[2];
    /* 0x0C */ f32 animTime;
    /* 0x10 */ Vec pos;
    /* 0x1C */ f32 swayX;
    /* 0x20 */ f32 liftY;
    /* 0x24 */ char unk24[4];
    /* 0x28 */ f32 velX;
    /* 0x2C */ f32 velY;
    /* 0x30 */ f32 velZ;
    /* 0x34 */ f32 wobble; // variant 1: the model of the puff it leaves in; variant 2: bobbing angle
    /* 0x38 */ f32 leaveAngle;
    /* 0x3C */ f32 turnFrame;
    /* 0x40 */ f32 unused40;
} CrowdCoverPerson; // sizeof 0x44

extern CrowdCoverPerson crowdCover_Crowd[];
extern s16 crowdCover_CrowdCount;
extern s16 crowdCover_TimeLeft;
extern s16 crowdCover_WalkFrames[][13];
extern D_800CCF58_main_Struct *D_800CCF58_main;
u32 crowdCover_RandomGet(void);
f32 crowdCover_Atan2Deg(f32, f32);
f32 crowdCover_DistGet(Vec *, Vec *);
void crowdCover_BillboardFrameSet(s16, s16);
void crowdCover_BillboardPosSet(s16, f32, f32, f32);
void crowdCover_BillboardScaleSet(s16, f32, f32, f32);
void crowdCover_BillboardAttrSet(s16, s32);
void crowdCover_BillboardColorSet(s16, s32, s32, s32, u16);

extern u32 crowdCover_RandomSeed;

void crowdCover_CrowdInit(omObjData *);

typedef struct CrowdCoverBillboard {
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
} CrowdCoverBillboard; // sizeof 0x68
extern CrowdCoverBillboard *crowdCover_Billboard;

extern f32 crowdCover_FovTan;
extern f32 crowdCover_ViewMtx[4][4];
extern f32 crowdCover_ViewMtxInv[4][4];
void crowdCover_MtxInvert(f32 (*)[4], f32 (*)[4]);

s32 crowdCover_BillboardDLBuild(CrowdCoverBillboard *);

extern s16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];
extern u8 D_800CE20A_main;
extern s16 crowdCover_Variant;
extern s16 crowdCover_Step;
void crowdCover_StageInit(omObjData *);

extern void *D_800C9530_main[];

void MgPhysicsInit(void);
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void crowdCover_PlayerInit(omObjData *);

extern s32 crowdCover_BillboardMax;
extern void *crowdCover_DrawBuffer[];
void crowdCover_BillboardKill(s16);

extern u8 D_800EBEB0_minigame[];
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);

// Set up the managers, camera and every object.
void crowdCover_OvlEntry(void) {
    omObjData *obj;
    u8 cam;
    s32 n;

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
    crowdCover_CameraInit(obj);
    crowdCover_MainCreate();
    crowdCover_BillboardInit(0x80);
    crowdCover_PlayersCreate();
    crowdCover_CrowdCreate();
    n = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 16.0) - 1;
    while (n != 0) {
        n--;
        crowdCover_RandomGet();
    }
    Hu3DBGColorSet(0xB4, 0xB4, 0xB4);
    WipeCreateIn(0xFF, 0x10);
}

// Set up the view and keep its matrices.
void crowdCover_CameraInit(omObjData *obj) {
    HuCamera *camera;

    CZoom = 400.0f;
    CRot.x = -45.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 200.0f;
    Center.z = 0.0f;
    omOutView(obj);
    camera = gCameraList;
    crowdCover_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(crowdCover_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(crowdCover_ViewMtxInv, &camera->mtxs[0].lookAtMtx);
    crowdCover_MtxInvert(crowdCover_ViewMtxInv, crowdCover_ViewMtxInv);
}

// Rotate a vector by a matrix.
void crowdCover_MtxVecApply(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Invert a view matrix.
void crowdCover_MtxInvert(HuMtx4F src, HuMtx4F dst) {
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
        crowdCover_MtxVecApply(dst, -m[3][0], -m[3][1], -m[3][2], (Vec *)dst[3]);
    }
}

void func_8007DFE0_main(f32 mf[4][4], f32 x, f32 y, f32 z);

// Find where a point in the field appears on screen.
void crowdCover_ScreenPosGet(Vec *pos, Vec *out) {
    f32 mf[4][4];
    f32 z;

    func_8007DFE0_main(mf, pos->x, pos->y, pos->z);
    func_8007DE20_main(mf, crowdCover_ViewMtx, mf);
    z = fabs(mf[3][2] * crowdCover_FovTan);
    if (z != 0.0) {
        out->x = mf[3][0] * 160.0f / z / 1.3333333333333333;
        out->y = -mf[3][1] * 120.0f / z;
    }
    out->x = out->x + 160.0;
    out->y = out->y + 120.0;
    out->z = z;
}

extern f32 crowdCover_ViewZ;

// Find the point in the field behind a screen position.
void crowdCover_WorldPosGet(f32 x, f32 y, f32 dist, Vec *out) {
    f32 mf[4][4];
    f32 z = dist + crowdCover_ViewZ;
    f32 t = fabs(z * crowdCover_FovTan);
    f32 px;
    f32 py;
    f32 sx;

    x = x - 160.0;
    y = y - 120.0;
    px = 2.0f * x * t;
    sx = px * 1.3333333333333333 / 320.0;
    py = -((2.0f * y * t) / 240.0f);

    func_8007DFE0_main(mf, sx, py, z);
    func_8007DE20_main(mf, crowdCover_ViewMtxInv, mf);
    out->x = mf[3][0];
    out->y = mf[3][1];
    out->z = mf[3][2];
}

// Create the main object and pick the variant.
void crowdCover_MainCreate(void) {
    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    crowdCover_Variant = D_800CE20A_main;
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 1, 0, -1, crowdCover_StageInit);
    crowdCover_Step = CROWD_STEP_INIT;
}

typedef struct CrowdCoverFileTable {
    u16 v[3];
} CrowdCoverFileTable;

typedef struct CrowdCoverOrderTable {
    s16 v[6][3];
} CrowdCoverOrderTable;

typedef struct CrowdCoverPoint {
    s16 x;
    s16 y;
} CrowdCoverPoint;

extern CrowdCoverPoint crowdCover_ChoicePos[];
extern s16 crowdCover_StageSprites[];
extern s16 crowdCover_StageGroups[];
extern s16 crowdCover_Answer;
void crowdCover_Main(omObjData *);
s16 crowdCover_SpriteDataLoad(s32);
s16 crowdCover_SpriteGroupMake(s16, s16);

// Load the backdrop, the hidden picture and the three answers.
void crowdCover_StageInit(omObjData *obj) {
    CrowdCoverFileTable pictureFiles = { { 4, 5, 6 } };
    CrowdCoverFileTable choiceFiles = { { 7, 8, 9 } };
    CrowdCoverOrderTable orders = { { { 0, 1, 2 }, { 0, 2, 1 }, { 1, 0, 2 }, { 1, 2, 0 }, { 2, 1, 0 }, { 2, 0, 1 } } };
    s32 pad[8];
    s32 i;
    s16 order;

    omSetStatBit(obj, 0xA0);
    crowdCover_StageSprites[0] = crowdCover_SpriteDataLoad(0x590000);
    crowdCover_StageGroups[0] = crowdCover_SpriteGroupMake(crowdCover_StageSprites[0], 1);
    HuSprPosSet(crowdCover_StageGroups[0], 0, 160, 120);
    HuSprAttrSet(crowdCover_StageGroups[0], 0, 0x4000);
    crowdCover_StageSprites[3] = crowdCover_SpriteDataLoad(0x59000A);
    crowdCover_StageGroups[4] = crowdCover_SpriteGroupMake(crowdCover_StageSprites[3], 1);
    HuSprPosSet(crowdCover_StageGroups[4], 0, 160, 198);
    HuSprAttrSet(crowdCover_StageGroups[4], 0, 0x100C);
    crowdCover_StageSprites[2] = crowdCover_SpriteDataLoad(choiceFiles.v[crowdCover_Variant] | 0x590000);
    crowdCover_StageGroups[2] = crowdCover_SpriteGroupMake(crowdCover_StageSprites[2], 3);
    order = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 6.0);
    for (i = 0; i < 3; i++) {
        HuSprPosSet(crowdCover_StageGroups[2], i, crowdCover_ChoicePos[i].x, crowdCover_ChoicePos[i].y);
        HuSprAttrSet(crowdCover_StageGroups[2], i, 0x1008);
        HuSprImageSet(crowdCover_StageGroups[2], i, orders.v[order][i]);
    }
    crowdCover_StageSprites[1] = crowdCover_SpriteDataLoad(pictureFiles.v[crowdCover_Variant] | 0x590000);
    crowdCover_StageGroups[1] = crowdCover_SpriteGroupMake(crowdCover_StageSprites[1], 1);
    HuSprPosSet(crowdCover_StageGroups[1], 0, 160, 110);
    crowdCover_Answer = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0);
    HuSprImageSet(crowdCover_StageGroups[1], 0, orders.v[order][crowdCover_Answer]);
    HuSprAttrSet(crowdCover_StageGroups[1], 0, 0x405808);
    crowdCover_StageSprites[4] = crowdCover_SpriteDataLoad(0x59000B);
    crowdCover_StageGroups[5] = crowdCover_SpriteGroupMake(crowdCover_StageSprites[4], 1);
    HuSprPosSet(crowdCover_StageGroups[5], 0, 160, 110);
    HuSprScaleSet(crowdCover_StageGroups[5], 0, 1.2f, 1.2f);
    HuSprAttrSet(crowdCover_StageGroups[5], 0, 0x940C);
    obj->func = crowdCover_Main;
}

typedef struct CrowdCoverPlayer {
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
    /* 0x2F */ u8 winAnim;
    /* 0x30 */ u8 loseAnim;
    /* 0x31 */ u8 faceAnim;
    /* 0x32 */ s16 choice; // 0 none, 1 left, 2 middle, 3 right
    /* 0x34 */ s16 comWait;
    /* 0x36 */ s16 comButton;
} CrowdCoverPlayer;

typedef struct CrowdCoverPlayerObj {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[0x118];
    /* 0x158 */ CrowdCoverPlayer *player;
} CrowdCoverPlayerObj;

typedef struct CrowdCoverShortTable {
    s16 v[3];
} CrowdCoverShortTable;

#define CROWD_PLAYER(n) (((CrowdCoverPlayerObj *)D_800EC598_minigame[n]->data)->player)

extern s16 crowdCover_PictureAlpha;
extern s16 crowdCover_MusicWait;
extern s32 crowdCover_ResultWait;
extern s32 crowdCover_Winner;
extern s32 crowdCover_WrongChoice;
extern u16 D_800D530C_main;
void crowdCover_BillboardDraw();
extern s8 HmfPauseF;
void crowdCover_BillboardKillAll(void);

// Run the game: start, wait for an answer, show who was right.
void crowdCover_Main(omObjData *obj) {
    CrowdCoverShortTable voices = { { 1208, 1209, 1210 } };

    if (HmfPauseF != 0) {
        HuSprAttrSet(crowdCover_StageGroups[1], 0, 0x8000);
        return;
    }
    HuSprAttrReset(crowdCover_StageGroups[1], 0, 0x8000);
    switch (crowdCover_Step) {
        case CROWD_STEP_INIT:
            Hu3DHookFuncCreate(0xC0, crowdCover_BillboardDraw, 2);
            crowdCover_PictureAlpha = 0;
            HuSprAlphaSet(crowdCover_StageGroups[1], 0, 0);
            GMesCreate(6);
            crowdCover_TimeLeft = 900;
            crowdCover_Step++;
            HuAudFXPlay(voices.v[crowdCover_Variant]);
            crowdCover_MusicWait = 45;
        case CROWD_STEP_START:
            if (--crowdCover_MusicWait == 0) {
                HuAudSeqPlay(0x31);
            }
            if (GMesStatGet() == 0) {
                crowdCover_Step++;
                GMesCreate(0x1A, (crowdCover_TimeLeft + 29) / 30, 160, 32);
                HuAudFXPlay(0xE);
            }
            break;
        case CROWD_STEP_PLAY:
            if (crowdCover_PictureAlpha < 0x100) {
                crowdCover_PictureAlpha += 8;
                HuSprAlphaSet(crowdCover_StageGroups[1], 0, crowdCover_PictureAlpha);
            } else {
                HuSprAlphaSet(crowdCover_StageGroups[1], 0, 0x100);
            }
            crowdCover_TimeLeft--;
            GMesTimerValueSet((crowdCover_TimeLeft + 29) / 30);
            if (crowdCover_TimeLeft == 0) {
                crowdCover_Step = CROWD_STEP_ANSWERED;
            }
            if (CROWD_PLAYER(0)->choice | CROWD_PLAYER(1)->choice) {
                crowdCover_Step = CROWD_STEP_ANSWERED;
                if (CROWD_PLAYER(0)->choice != 0 && CROWD_PLAYER(1)->choice != 0) {
                    CROWD_PLAYER(crowdCover_RandomGet() & 1)->choice = 0;
                }
            }
            break;
        case CROWD_STEP_ANSWERED:
            if (CROWD_PLAYER(0)->choice != 0) {
                if (CROWD_PLAYER(0)->choice == crowdCover_Answer + 1) {
                    crowdCover_Winner = 0;
                    CROWD_PLAYER(0)->won = 1;
                    CROWD_PLAYER(1)->won = 0;
                } else {
                    crowdCover_Winner = 1;
                    crowdCover_WrongChoice = CROWD_PLAYER(0)->choice;
                    CROWD_PLAYER(0)->won = 0;
                    CROWD_PLAYER(1)->won = 1;
                }
                crowdCover_ResultWait = 36;
            } else if (CROWD_PLAYER(1)->choice != 0) {
                if (CROWD_PLAYER(1)->choice == crowdCover_Answer + 1) {
                    crowdCover_Winner = 1;
                    CROWD_PLAYER(0)->won = 0;
                    CROWD_PLAYER(1)->won = 1;
                } else {
                    crowdCover_Winner = 0;
                    crowdCover_WrongChoice = CROWD_PLAYER(1)->choice;
                    CROWD_PLAYER(0)->won = 1;
                    CROWD_PLAYER(1)->won = 0;
                }
            } else {
                crowdCover_Winner = -1;
            }
            crowdCover_ResultWait = 15;
            GMesTimerEnd();
            GMesCreate(0x11);
            HuAudSeqFadeOut(120);
            crowdCover_Step++;
            break;
        case CROWD_STEP_REVEAL:
            if (crowdCover_PictureAlpha < 0x100) {
                crowdCover_PictureAlpha += 8;
                HuSprAlphaSet(crowdCover_StageGroups[1], 0, crowdCover_PictureAlpha);
            } else {
                HuSprAlphaSet(crowdCover_StageGroups[1], 0, 0x100);
            }
            crowdCover_TimeLeft -= 10;
            if (crowdCover_TimeLeft <= 0) {
                crowdCover_TimeLeft = 0;
                if (GMesStatGet() == 0) {
                    if (crowdCover_ResultWait == 15) {
                        HuSprAttrReset(crowdCover_StageGroups[5], 0, 0x8000);
                        if (crowdCover_WrongChoice == 0) {
                            HuAudFXPlay((crowdCover_Winner == -1) ? 0x4B6 : 0x4B5);
                            HuSprPosSet(crowdCover_StageGroups[5], 0, crowdCover_ChoicePos[crowdCover_Answer].x, crowdCover_ChoicePos[crowdCover_Answer].y);
                        } else {
                            HuAudFXPlay(0x4B6);
                            HuSprImageSet(crowdCover_StageGroups[5], 0, 1);
                            HuSprPosSet(crowdCover_StageGroups[5], 0, crowdCover_ChoicePos[crowdCover_WrongChoice - 1].x, crowdCover_ChoicePos[crowdCover_WrongChoice - 1].y);
                        }
                    }
                    if (--crowdCover_ResultWait == 0) {
                        if (crowdCover_Winner == -1) {
                            GMesCreate(0x20);
                            HuAudSeqPlay(0x6C);
                        } else {
                            GMesCreate(0x16, CROWD_PLAYER(crowdCover_Winner)->chr);
                            HuAudSeqPlay(0x67);
                        }
                        crowdCover_ResultWait = 15;
                        crowdCover_Step++;
                    }
                }
            }
            break;
        case CROWD_STEP_RESULT_WAIT:
            if (GMesStatGet() == 0) {
                if (--crowdCover_ResultWait == 0) {
                    crowdCover_Step++;
                }
            }
            break;
        case CROWD_STEP_FADE:
            if (crowdCover_ResultWait != 0) {
                if (--crowdCover_ResultWait == 0) {
                    crowdCover_Step++;
                }
            } else {
                crowdCover_ResultWait = 16;
                WipeCreateOut(0, crowdCover_ResultWait);
                HuAudSeqFadeOut(crowdCover_ResultWait);
                HuAudFXFadeOutAll(crowdCover_ResultWait);
            }
            break;
        case CROWD_STEP_EXIT:
            HuAudSeqStop();
            omOvlReturnEx(1);
            crowdCover_BillboardKillAll();
            break;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        crowdCover_ResultWait = 0;
        crowdCover_Step = CROWD_STEP_FADE;
    }
}

// Create the two players.
void crowdCover_PlayersCreate(void) {
    s32 i;

    MgPhysicsInit();
    D_800EC280_minigame = 0;
    for (i = 0; i < 2; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 11, 50, -1, crowdCover_PlayerInit);
    }
}

typedef struct CrowdCoverByteTable {
    u8 v[8];
} CrowdCoverByteTable;

typedef struct CrowdCoverMotionTable {
    s32 v[3][8];
} CrowdCoverMotionTable;

typedef struct CrowdCoverModelTable {
    s16 v[3];
} CrowdCoverModelTable;

extern s32 D_800A178C_main[][6];
extern u8 crowdCover_SideNo;
extern s16 crowdCover_PlayerPos[][3];
extern f32 crowdCover_PlayerAngle[];
void crowdCover_PlayerWorkInit(omObjData *obj, u32 dataNum, u32 dataNum2, u16 player, u16 attr);
void crowdCover_PlayerMain(omObjData *);
void Hu3DModelHookSet(s16, s16, char *);

// Load a player's character and answer signs.
void crowdCover_PlayerInit(omObjData *obj) {
    CrowdCoverByteTable materials = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    CrowdCoverMotionTable motionFiles = {
        {
            { 165, 165, 165, 165, 165, 165, 165, 28 },
            { 166, 166, 166, 166, 166, 166, 166, 29 },
            { 164, 164, 164, 164, 164, 164, 164, 27 },
        },
    };
    CrowdCoverModelTable signFiles = { { 14, 13, 12 } };
    CrowdCoverPlayerObj *data;
    s32 pad[4];
    CrowdCoverPlayer *info;
    s32 i;
    u8 player;
    s8 chr;
    u32 chrDir;
    u32 modelFile;
    s32 k;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (crowdCover_SideNo == GwPlayer[i].group) {
            break;
        }
    }
    player = i;
    chr = GwPlayer[player].chr;
    chrDir = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][2];
    MgShadowTypeSet(1);
    crowdCover_PlayerWorkInit(obj, chrDir, modelFile, player, 0x2C9);
    data = obj->data;
    obj->trans.x = crowdCover_PlayerPos[crowdCover_SideNo][0];
    obj->trans.y = crowdCover_PlayerPos[crowdCover_SideNo][1];
    obj->trans.z = crowdCover_PlayerPos[crowdCover_SideNo][2];
    data->angle = crowdCover_PlayerAngle[crowdCover_SideNo];
    obj->rot.y = obj->rot.x = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.65f;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y - 4.0, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelRotSet(obj->model[1], -50.0f, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    Hu3DModelScaleSet(obj->model[1], obj->scale.x, obj->scale.y, obj->scale.z);
    info = data->player;
    info->playerNo = i;
    info->chr = chr;
    info->side = crowdCover_SideNo;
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
    info->faceAnim = HuCharTexAnimLoad(obj->model[0], 2, materials.v[chr], chrDir | motionFiles.v[2][chr]);
    info->winAnim = HuSprAnimDataLoad(chrDir | motionFiles.v[0][chr]);
    info->loseAnim = HuSprAnimDataLoad(chrDir | motionFiles.v[1][chr]);
    Hu3DModelDynamicFree(obj->model[0]);
    k = 0x2BD;
    for (i = 0; i < 3; i++) {
        j = i + 2;
        obj->model[j] = ModelRead3(signFiles.v[i] | 0x590000, (u16)k);
        Hu3DModelHookSet(obj->model[j], obj->model[0], "item_hook");
        Hu3DModelAttrChange(obj->model[j], 0x4000, 0x4000);
    }
    Hu3DModelAttrChange(obj->model[2], 4, 0);
    obj->model[9] = ModelRead(7, 0x2DD);
    obj->func = crowdCover_PlayerMain;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x26, HuCharDataIdGet(chr, 0x66), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x67), 1, 0x3C);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 2, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 2, 0x78);
    MgPlayerMotionSet(obj, 0x26);
    crowdCover_SideNo++;
}

typedef struct CrowdCoverInitMot {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char unk4[8];
} CrowdCoverInitMot;

typedef struct CrowdCoverInitWork {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[0xC];
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ char unk050[2];
    /* 0x052 */ u8 unk52;
    /* 0x053 */ char unk053[4];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk058[1];
    /* 0x059 */ u8 playerNo;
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
    /* 0x0E8 */ CrowdCoverInitMot *unkE8;
    /* 0x0EC */ char unk0EC[0x6C];
    /* 0x158 */ void *player;
} CrowdCoverInitWork; // size 0x15C

void MgPlayerFallSpeedSet(omObjData *, f32);
void MgPlayerRadiusSet(omObjData *, f32);
void MgPlayerHeightSet(omObjData *, f32);
void MgPlayerPunchReachSet(omObjData *, f32);
void MgModelVtxBufCopy(s16);

// Allocate and fill a player's work area.
void crowdCover_PlayerWorkInit(omObjData *obj, u32 charDir, u32 modelFile, u16 player, u16 attr) {
    CrowdCoverInitWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(CrowdCoverInitWork), 0x7918);
    memset(obj->data, 0, sizeof(CrowdCoverInitWork));
    work = obj->data;
    work->unkE8 = HuMemAllocTag(obj->mtncnt * sizeof(CrowdCoverInitMot), 0x7918);
    memset(work->unkE8, 0, obj->mtncnt * sizeof(CrowdCoverInitMot));
    work->player = HuMemAllocTag(0x54, 0x7918);
    memset(work->player, 0, 0x54);
    obj->model[0] = ModelRead3(charDir | modelFile, attr);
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
    switch (charDir >> 16) {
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

typedef struct CrowdCoverWaitTable {
    s16 v[4];
} CrowdCoverWaitTable;

u16 crowdCover_ComInput(omObjData *);
void crowdCover_HookPosGet(s16 model, char *name, s16 part, Vec *out);
void CharVoicePlayPanPlayer(s32, s32, s32);
void HuMtxRotXF(f32 (*)[4], f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void MgPlayerStateGet(omObjData *);
void MgPlayerMotionUpdate(omObjData *);
void MgPlayerMotionSet(omObjData *, s32);

// Read the answer, hold up its sign and react to the result.
void crowdCover_PlayerMain(omObjData *obj) {
    CrowdCoverByteTable materials = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    CrowdCoverWaitTable comWaits = { { 450, 240, 150, 90 } };
    CrowdCoverWaitTable unused = { { 180, 150, 90, 60 } };
    CrowdCoverShortTable comButtons = { { -32768, 16384, 8192 } };
    s32 pad[3];
    Vec pos;
    CrowdCoverInitWork *work;
    CrowdCoverPlayer *info;
    f32(*mtx)[4];
    f32 rot;
    s8 padNo;
    u16 buttons;
    s32 puff;

    work = obj->data;
    info = work->player;
    padNo = work->pad;
    rot = work->angle;
    MgPlayerStateGet(obj);
    switch (crowdCover_Step) {
        case CROWD_STEP_INIT:
            if (info->isCom != 0) {
                info->comWait = comWaits.v[info->level] + (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * comWaits.v[info->level]);
                if ((s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 100.0) < (info->level + 1) * 20) {
                    // meant to be right, but A is the right-hand answer, so this is wrong for the left and right ones
                    info->comButton = comButtons.v[crowdCover_Answer];
                } else {
                    info->comButton = comButtons.v[(s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0)];
                }
            }
            break;
        case CROWD_STEP_PLAY:
            if (info->isCom == 0) {
                buttons = D_800D5558_main[padNo];
            } else {
                buttons = crowdCover_ComInput(obj);
            }
            if (buttons & 0xE000) {
                if (buttons & 0x8000) {
                    info->choice = 3;
                } else if (buttons & 0x4000) {
                    info->choice = 2;
                } else if (buttons & 0x2000) {
                    info->choice = 1;
                }
            }
            break;
        case CROWD_STEP_ANSWERED:
            if (info->choice != 0) {
                HuAudFXPlay(0x4B4);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
                Hu3DModelAttrChange(obj->model[info->choice + 1], 4, 0);
            } else {
                MgPlayerMotionSet(obj, 0);
                puff = obj->model[9];
                crowdCover_HookPosGet(obj->model[0], "item_hook", (s32)HmfModelData[obj->model[0]].unk40, &pos);
                Hu3DModelAttrChange(puff, 4, 0);
                Hu3DModelPosSet(puff, pos.x, pos.y, pos.z + 10.0);
                Hu3DModelScaleSet(puff, 0.4f, 0.4f, 0.4f);
                Hu3DMotionTimeSet(puff, 0.0f);
                Hu3DMotionSpeedSet(puff, 2.0f);
                Hu3DMotionAttrChange(puff, 1, 0);
                Hu3DModelAttrChange(obj->model[2], 4, 4);
            }
        case CROWD_STEP_REVEAL:
            if (rot > 0.0) {
                rot -= 30.0;
            } else if (info->choice != 0) {
                rot = 0.0f;
                MgPlayerMotionSet(obj, 0x27);
                if (HmfModelData[obj->model[0]].unk40 == D_800CCF58_main[HmfModelData[obj->model[0]].unk02].unk02 - 2.0) {
                    omVibrate((s8)work->playerNo, 2, 3, 10);
                }
            }
            break;
        case CROWD_STEP_RESULT_WAIT:
            if (info->resultStep == 0) {
                if (info->choice != 0) {
                    puff = obj->model[9];
                    crowdCover_HookPosGet(obj->model[0], "item_hook", (s32)HmfModelData[obj->model[0]].unk40, &pos);
                    Hu3DModelAttrChange(puff, 4, 0);
                    Hu3DModelPosSet(puff, pos.x, pos.y, pos.z + 10.0);
                    Hu3DModelScaleSet(puff, 0.4f, 0.4f, 0.4f);
                    Hu3DMotionTimeSet(puff, 0.0f);
                    Hu3DMotionSpeedSet(puff, 2.0f);
                    Hu3DMotionAttrChange(puff, 1, 0);
                    Hu3DModelAttrChange(obj->model[info->choice + 1], 4, 4);
                }
                if (info->won != 0) {
                    GwPlayer[(s8)work->playerNo].bonusCoin += 10;
                    HuCharTexAnimStart(obj->model[0], 2, materials.v[info->chr], info->winAnim);
                    MgPlayerMotionSet(obj, 0xD);
                    CharVoicePlayPanPlayer(info->winVoice, -1, info->side);
                } else {
                    HuCharTexAnimStart(obj->model[0], 2, materials.v[info->chr], info->loseAnim);
                    MgPlayerMotionSet(obj, 0xE);
                }
                info->resultStep++;
            }
            break;
        case CROWD_STEP_FADE:
            if (work != NULL) {
                HuMemFree(work->unkE8);
                HuMemFree(work->player);
                HuMemFree(work);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case CROWD_STEP_EXIT:
            return;
    }
    mtx = HmfModelData[obj->model[0]].mtx;
    guMtxIdentF(mtx);
    HuMtxRotXF(mtx, -50.0f);
    Hu3DMtxRotApply(mtx, 0.0f, rot, 0.0f);
    work->angle = rot;
    MgPlayerMotionUpdate(obj);
}

// Return the computer's button once its wait is over.
u16 crowdCover_ComInput(omObjData *obj) {
    CrowdCoverPlayer *info;
    s16 unused[9] = { -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    u16 buttons = 0;

    info = ((CrowdCoverPlayerObj *)obj->data)->player;
    if (--info->comWait == 0) {
        buttons = info->comButton;
    }
    return buttons;
}

extern s16 crowdCover_SpriteSlotUsed[16];

// Show a sprite in a free slot of 16, turned to the given angle; not called.
s16 crowdCover_SpriteSlotAdd(s16 id, s16 x, s16 y, f32 angle) {
    s16 grp;
    s32 i;

    if (id == -1) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (crowdCover_SpriteSlotUsed[i] == 0) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    crowdCover_SpriteSlotUsed[i] = 1;
    HuSprResSet(grp, i, id, 0);
    HuSprAnmModeSet(grp, i, 2);
    HuSprPosSet(grp, i, x, y);
    HuSprZRotSet(grp, i, angle);
    HuSprAttrReset(grp, i, 0x8000);
    return i;
}

// Create the crowd object.
void crowdCover_CrowdCreate(void) {
    omAddObj(3, 11, 50, -1, crowdCover_CrowdInit);
}

typedef struct CrowdCoverPlaceTable {
    Vec v[30];
} CrowdCoverPlaceTable;

typedef struct CrowdCoverCrowdFiles {
    u16 v[3];
} CrowdCoverCrowdFiles;

extern s16 crowdCover_CrowdSprite;
void crowdCover_CrowdUpdate(omObjData *);
s16 crowdCover_SpriteDataLoad(s32);
s16 crowdCover_BillboardCreate(s16 index, s32 flags);
void crowdCover_BillboardCenterSet(s16 id, f32 x, f32 y, f32 z);

// Place the 30 members of the crowd in a random order.
void crowdCover_CrowdInit(omObjData *obj) {
    CrowdCoverPlaceTable places = {
        {
            { 180.0f, 0.0f, -80.0f },
            { 170.0f, 0.0f, -160.0f },
            { 160.0f, 0.0f, -280.0f },
            { 136.0f, 0.0f, -140.0f },
            { 120.0f, 0.0f, -110.0f },
            { 120.0f, 0.0f, -180.0f },
            { 100.0f, 0.0f, -300.0f },
            { 90.0f, 0.0f, -210.0f },
            { 80.0f, 0.0f, -80.0f },
            { 80.0f, 0.0f, -260.0f },
            { 80.0f, 0.0f, -320.0f },
            { 50.0f, 0.0f, -240.0f },
            { 40.0f, 0.0f, -80.0f },
            { 10.0f, 0.0f, -320.0f },
            { 0.0f, 0.0f, -120.0f },
            { 0.0f, 0.0f, -260.0f },
            { -10.0f, 0.0f, -200.0f },
            { -40.0f, 0.0f, -320.0f },
            { -50.0f, 0.0f, -80.0f },
            { -86.0f, 0.0f, -140.0f },
            { -90.0f, 0.0f, -64.0f },
            { -80.0f, 0.0f, -220.0f },
            { -100.0f, 0.0f, -170.0f },
            { -120.0f, 0.0f, -360.0f },
            { -130.0f, 0.0f, -180.0f },
            { -136.0f, 0.0f, -240.0f },
            { -124.0f, 0.0f, -290.0f },
            { -140.0f, 0.0f, -240.0f },
            { -160.0f, 0.0f, -140.0f },
            { -190.0f, 0.0f, -100.0f },
        },
    };
    s16 order[30];
    CrowdCoverCrowdFiles crowdFiles = { { 1, 2, 3 } };
    CrowdCoverPerson *person;
    s32 i;
    s16 j;
    s16 tmp;

    crowdCover_CrowdSprite = crowdCover_SpriteDataLoad(crowdFiles.v[crowdCover_Variant] | 0x590000);
    crowdCover_CrowdCount = 30;
    obj->trans.x = obj->trans.y = obj->trans.z = 0.0f;
    obj->scale.x = obj->scale.y = obj->scale.z = 0.8f;
    for (i = 0; i < crowdCover_CrowdCount; i++) {
        order[i] = i;
    }
    for (i = crowdCover_CrowdCount; i > 0; i--) {
        j = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * i);
        tmp = order[i - 1];
        order[i - 1] = order[j];
        order[j] = tmp;
    }
    person = crowdCover_Crowd;
    for (i = 0; i < crowdCover_CrowdCount; i++, person++) {
        person->billboard = crowdCover_BillboardCreate(crowdCover_CrowdSprite, 0x401808);
        person->shadow = ModelRead2(9, 0x2C9);
        Hu3DModelColorChangeInit(person->shadow);
        Hu3DModelTPLvlSet(person->shadow, 0xFF);
        person->pos.x = places.v[order[i]].x;
        person->pos.y = places.v[order[i]].y;
        person->pos.z = places.v[order[i]].z;
        person->state = CROWD_STATE_STAND;
        person->dir = 0;
        person->timer = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 30.0) + 1;
        person->velX = person->velY = person->velZ = 0.0f;
        person->animDir = person->animStep = 0;
        person->animTime = 0.0f;
        person->wobble = (f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 360.0;
        person->leaveAngle = person->turnFrame = person->unused40 = 0.0f;
        if (crowdCover_Variant == 1) {
            person->wobble = (u16)ModelRead(0x10013, 0x2DD);
        } else if (crowdCover_Variant == 2) {
            person->turnFrame = person->dir * 4;
        }
        crowdCover_BillboardCenterSet(person->billboard, 16.0f, 32.0f, 0.0f);
        crowdCover_BillboardPosSet(person->billboard, person->pos.x, person->pos.y, person->pos.z);
        crowdCover_BillboardScaleSet(person->billboard, 2.5f, 2.5f, 1.0f);
        Hu3DModelScaleSet(person->shadow, 0.45f, 0.45f, 0.45f);
    }
    obj->func = crowdCover_CrowdUpdate;
}

// Move the crowd, keep it apart and send members away as time passes.
void crowdCover_CrowdUpdate(omObjData *obj) {
    CrowdCoverPerson *person;
    CrowdCoverPerson *other;
    f32 angle;
    s16 puff;
    s32 frame;
    s32 i;
    s32 j;

    person = crowdCover_Crowd;
    for (i = 0; i < crowdCover_CrowdCount; i++, person++) {
        person->timer--;
        switch (person->state) {
            case CROWD_STATE_DECIDE:
                person->timer = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 10.0) + 15;
                person->state = CROWD_STATE_STAND;
                person->velX = person->velZ = 0.0f;
                if (crowdCover_RandomGet() & 1) {
                    break;
                }
                person->dir = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 8.0);
                if (crowdCover_RandomGet() & 1) {
                    break;
                }
            case CROWD_STATE_SET_OFF:
                person->velX = sindf(person->dir * 45.0) * 4.0;
                person->velZ = cosdf(person->dir * 45.0) * 4.0;
                person->timer = 20;
                person->state = CROWD_STATE_WALK;
                break;
            case CROWD_STATE_STAND:
                person->animDir = person->dir & 7;
                if (person->timer == 0) {
                    person->state = CROWD_STATE_DECIDE;
                }
                break;
            case CROWD_STATE_WALK:
                person->animTime += 0.5;
                if (person->timer == 0) {
                    person->state = CROWD_STATE_DECIDE;
                }
                break;
            case CROWD_STATE_LEAVE:
                switch (crowdCover_Variant) {
                    case 0:
                        if (person->pos.x >= 0.0) {
                            person->velX = 8.0f;
                            person->dir = 2;
                            if (person->pos.x >= 500.0) {
                                person->state = CROWD_STATE_GONE;
                            }
                        } else {
                            person->velX = -8.0f;
                            person->dir = 6;
                            if (person->pos.x <= -500.0) {
                                person->state = CROWD_STATE_GONE;
                            }
                        }
                        person->animTime += 1.0;
                        break;
                    case 1:
                        person->dir = 8;
                        person->animTime += 0.5;
                        person->animStep = person->animTime;
                        crowdCover_BillboardScaleSet(person->billboard, person->animTime * 0.1 + 2.5, person->animTime * 0.1 + 2.5, 1.0f);
                        if (person->animStep >= 8) {
                            crowdCover_BillboardAttrSet(person->billboard, 0x8000);
                            Hu3DModelAttrChange(person->shadow, 4, 4);
                            puff = person->wobble;
                            HuAudFXPlay(0x4B7);
                            Hu3DModelAttrChange(puff, 4, 0);
                            Hu3DModelPosSet(puff, person->pos.x, person->pos.y + 40.0, person->pos.z);
                            Hu3DModelScaleSet(puff, obj->scale.x, obj->scale.y, obj->scale.z);
                            Hu3DMotionTimeSet(puff, 0.0f);
                            Hu3DMotionSpeedSet(puff, 1.5f);
                            Hu3DMotionAttrChange(puff, 1, 0);
                            person->state = CROWD_STATE_BURST;
                        }
                        break;
                    case 2:
                        person->dir = 0;
                        person->pos.y += 8.0;
                        person->wobble = 0.0f;
                        person->leaveAngle += 20.0;
                        if (person->leaveAngle >= 360.0) {
                            person->leaveAngle -= 360.0;
                        }
                        person->swayX = sindf(person->leaveAngle) * 6.0;
                        person->timer -= 9;
                        crowdCover_BillboardColorSet(person->billboard, 0, 0, 0, person->timer);
                        Hu3DModelTPLvlSet(person->shadow, person->timer);
                        if (person->timer == 0) {
                            person->state = CROWD_STATE_GONE;
                        }
                        break;
                }
                break;
            case CROWD_STATE_BURST:
                frame = person->wobble;
                if (HmfModelData[frame].unk40 >= D_800CCF58_main[HmfModelData[frame].unk02].unk02) {
                    Hu3DModelKill(frame);
                    person->state = CROWD_STATE_GONE;
                }
                continue;
            case CROWD_STATE_GONE:
                crowdCover_BillboardAttrSet(person->billboard, 0x8000);
                Hu3DModelAttrChange(person->shadow, 4, 4);
                continue;
        }
        person->pos.x += person->velX;
        person->pos.z += person->velZ;
        if (person->state < CROWD_STATE_LEAVE) {
            if (i >= (s16)(crowdCover_TimeLeft / 30)) {
                person->velX = person->velZ = 0.0f;
                person->state = CROWD_STATE_LEAVE;
                person->leaveAngle = person->animTime = 0.0f;
                person->timer = 250;
            }
            for (j = 0; j < crowdCover_CrowdCount; j++) {
                if (i == j) {
                    continue;
                }
                other = &crowdCover_Crowd[j];
                if (other->state >= CROWD_STATE_LEAVE) {
                    continue;
                }
                if (crowdCover_DistGet(&person->pos, &other->pos) >= 40.0) {
                    continue;
                }
                angle = crowdCover_Atan2Deg(other->pos.x - person->pos.x, other->pos.z - person->pos.z) + 180.0;
                person->state = CROWD_STATE_DECIDE;
                if (angle >= 360.0) {
                    angle -= 360.0;
                }
                person->pos.x = other->pos.x + sindf(angle) * 42.0;
                person->pos.z = other->pos.z + cosdf(angle) * 42.0;
            }
            if (person->pos.x > 200.0) {
                person->state = crowdCover_RandomGet() & 1;
                person->dir = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0) + 5;
                person->pos.x = 200.0f;
            } else if (person->pos.x < -200.0) {
                person->state = crowdCover_RandomGet() & 1;
                person->dir = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0) + 1;
                person->pos.x = -200.0f;
            }
            if (person->pos.z > -60.0) {
                person->state = crowdCover_RandomGet() & 1;
                person->dir = (s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0) + 3;
                person->pos.z = -60.0f;
            } else if (person->pos.z < -500.0) {
                person->state = crowdCover_RandomGet() & 1;
                person->dir = ((s32)((f32)(s32)crowdCover_RandomGet() * (1.0 / 65536) * 3.0) + 7) & 7;
                person->pos.z = -500.0f;
            }
        }
        person->animDir = person->dir;
        person->animStep = person->animTime;
        frame = crowdCover_WalkFrames[person->animDir][person->animStep];
        if (frame == -1) {
            person->animStep = 0;
            person->animTime = 0.0f;
            frame = crowdCover_WalkFrames[person->animDir][person->animStep];
        }
        if (crowdCover_Variant == 2) {
            person->wobble += 10.0;
            if (person->wobble >= 360.0) {
                person->wobble -= 360.0;
            }
            person->liftY = sindf(person->wobble) * 8.0 + 20.0;
            person->pos.x -= person->velX * 0.5;
            person->pos.z -= person->velZ * 0.5;
            frame = person->dir * 4;
            if (frame != (s32)person->turnFrame) {
                if ((s32)person->turnFrame < frame) {
                    if (frame - (s32)person->turnFrame < 16) {
                        person->turnFrame += 1.0;
                    } else {
                        person->turnFrame -= 1.0;
                    }
                } else if (frame < (s32)person->turnFrame) {
                    if (frame - (s32)person->turnFrame >= -15) {
                        person->turnFrame -= 1.0;
                    } else {
                        person->turnFrame += 1.0;
                    }
                }
                if (person->turnFrame >= 30.0) {
                    person->turnFrame -= 30.0;
                } else if (person->turnFrame < 0.0) {
                    person->turnFrame += 30.0;
                }
                frame = person->turnFrame;
            }
        }
        crowdCover_BillboardPosSet(person->billboard, person->pos.x + person->swayX, person->pos.y + person->liftY, person->pos.z);
        crowdCover_BillboardFrameSet(person->billboard, frame);
        Hu3DModelPosSet(person->shadow, person->pos.x, 0.0f, person->pos.z - 5.0);
    }
}

// Return a random number from 0 to 0xFFFF.
u32 crowdCover_RandomGet(void) {
    u32 value;

    crowdCover_RandomSeed = (crowdCover_RandomSeed * 0x41C64E6D) + 0x3039;
    value = (rand8() & 0xFF) + crowdCover_RandomSeed;
    crowdCover_RandomSeed = value;
    return value >> 0x10;
}

// Angle of a direction in degrees, from 0 to 360.
f32 crowdCover_Atan2Deg(f32 x, f32 z) {
    f32 full = 360.0f;
    f32 angle = atan2df(x, z);

    if (angle < 0.0f) {
        angle += full;
    } else if (angle >= full) {
        angle -= full;
    }
    return angle;
}

// Distance between two points.
f32 crowdCover_DistGet(Vec *a, Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->y - b->y) * (a->y - b->y) + (a->z - b->z) * (a->z - b->z));
}

// Turn a direction into angles about X and Y.
void crowdCover_DirToAngles(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = crowdCover_Atan2Deg(xz, -dir->y);
    *out++ = crowdCover_Atan2Deg(dir->z, dir->x);
    *out = 0.0f;
}

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void Hu3DMtxCopy(f32 (*)[4], void *);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

// Get the position of a named point on a model.
void crowdCover_HookPosGet(s16 model, char *name, s16 part, Vec *out) {
    f32 xform[4][4];
    f32 world[4][4];
    f32 local[4][4];
    HmfModel *m;
    f32(*lp)[4];

    Hu3DMotionObjMtxGet(model, part, name, lp = local);
    m = &HmfModelData[model];
    Hu3DMtxCopy(xform, m->mtx);
    Hu3DMtxTransApply((Mtx *)xform, m->pos.x, m->pos.y, m->pos.z);
    Hu3DMtxRotApply(xform, m->rot.x, m->rot.y, m->rot.z);
    Hu3DMtxScaleApply(xform, m->scale.x, m->scale.y, m->scale.z);
    Hu3DMtxCat(lp, xform, world);
    out->x = world[0][0] + world[1][0] + world[2][0] + world[3][0];
    out->y = world[0][1] + world[1][1] + world[2][1] + world[3][1];
    out->z = world[0][2] + world[1][2] + world[2][2] + world[3][2];
}

// Load a sprite from a file.
s16 crowdCover_SpriteDataLoad(s32 fileNum) {
    s16 sprite;
    void *data;

    data = DataRead(fileNum);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite;
}

// Make a group of copies of one sprite.
s16 crowdCover_SpriteGroupMake(s16 sprite, s16 count) {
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
HuSprite_Unk84_Unk00_Struct *crowdCover_SpriteImageGet(s16 sprite, s16 index) {
    return &HuSprResGet(sprite)->unk00[index];
}

// Allocate the billboards.
void crowdCover_BillboardInit(u16 count) {
    CrowdCoverBillboard *work;
    s16 i;

    crowdCover_BillboardMax = count;
    crowdCover_Billboard = HuMemAlloc(count * sizeof(CrowdCoverBillboard));
    for (i = 0; i < 3; i++) {
        crowdCover_DrawBuffer[i] = NULL;
    }
    for (i = 0; i < crowdCover_BillboardMax; i++) {
        work = &crowdCover_Billboard[i];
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
void crowdCover_BillboardTileLoad(Gfx **gdl, CrowdCoverImage *img, u8 fmt, u8 siz, u16 lines, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt, s32 mode) {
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
s32 crowdCover_BillboardDLBuild(CrowdCoverBillboard *billboard) {
    CrowdCoverImage info;
    Gfx *gfx;
    Gfx *buf;
    Gfx *start;
    CrowdCoverImage *img;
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

    img = ((CrowdCoverSprite *)billboard->sprite)->image;
    gfx = buf = HuMemAlloc(0x1000);
    gSPSegment(gfx++, 0x0C, img->data);
    gSPSegment(gfx++, 0x0E, billboard->vtx);
    start = gfx;
    gDPPipeSync(gfx++);
    switch (((CrowdCoverSprite *)billboard->sprite)->bits) {
        case 4:
            siz = 0;
            if (((CrowdCoverSprite *)billboard->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal16(gfx++, 0, ((CrowdCoverSprite *)billboard->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 0;
            break;
        case 8:
            siz = 1;
            if (((CrowdCoverSprite *)billboard->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal256(gfx++, ((CrowdCoverSprite *)billboard->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((CrowdCoverSprite *)billboard->sprite)->type == 1) ? 3 : 0;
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
    if (img->width % (16 >> siz) == 0 && (u32)((lines * img->width) << siz) <= 0x1000 && (crowdCover_TexLineMax[img->width >> crowdCover_TexelShift[siz]] >= lines || lines == crowdCover_TexLineExact[img->width >> crowdCover_TexelShift[siz]])) {
        mode++;
    }
    if (billboard->attr & 0xC0000) {
        masks = billboard->maskS;
        shifts = (billboard->attr >> 18) - 1;
    } else {
        masks = 0;
        shifts = 0;
    }
    if (billboard->attr & 0x300000) {
        maskt = billboard->maskT;
        shiftt = (billboard->attr >> 20) - 1;
    } else {
        maskt = 0;
        shiftt = 0;
    }
    gDPPipeSync(gfx++);
    info = *img;
    info.data = (void *)0x0C000000;
    if ((((billboard->attr >> 31) == -1) & (n == 1)) && rem == 0) {
        crowdCover_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, 0, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
        gSPVertex(gfx++, 0x0E000000, 5, 0);
        gSP2Triangles(gfx++, 0, 2, 4, 0, 2, 3, 4, 0);
        gSP2Triangles(gfx++, 0, 4, 1, 0, 4, 3, 1, 0);
    } else {
        for (i = 0; i < n; i++) {
            crowdCover_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, i * lines, img->width - 1, (i + 1) * lines - 1, shifts, shiftt, masks, maskt, mode);
            gSPVertex(gfx++, 0x0E000000 + i * 32, 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        }
        if (rem != 0) {
            crowdCover_BillboardTileLoad(&gfx, &info, fmt, siz, rem, 0, i * lines, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
            gSPVertex(gfx++, 0x0E000000 + i * 32, 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        }
    }
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    billboard->gfxCount = (gfx - start);
    billboard->dl = HuMemAlloc(billboard->gfxCount * 8);
    memcpy(billboard->dl, start, billboard->gfxCount * 8);
    HuMemFree(buf);
    return 1;
}

// Create a billboard for a sprite.
s16 crowdCover_BillboardCreate(s16 sprite, s32 flags) {
    CrowdCoverBillboard *work;
    CrowdCoverImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;
    s32 id;

    for (id = 0; id < crowdCover_BillboardMax; id++) {
        if (crowdCover_Billboard[id].sprite == NULL) {
            break;
        }
    }
    if (id == crowdCover_BillboardMax) {
        return -1;
    }
    work = &crowdCover_Billboard[id];
    work->sprite = D_800C9530_main[sprite];
    work->attr = flags;
    work->mode = 7;
    img = ((CrowdCoverSprite *)work->sprite)->image;
    switch (((CrowdCoverSprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 0;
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
    if ((s16)crowdCover_BillboardDLBuild(work) == 0) {
        HuMemFree(work->vtx);
        id = -1;
    }
    return id;
}

// Give a billboard another sprite and rebuild it.
void crowdCover_BillboardSpriteChange(s16 id, s16 sprite) {
    CrowdCoverBillboard *work;
    CrowdCoverImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;

    work = &crowdCover_Billboard[id];
    work->sprite = D_800C9530_main[sprite];
    img = ((CrowdCoverSprite *)work->sprite)->image;
    HuMemFree(work->vtx);
    HuMemFree(work->dl);
    switch (((CrowdCoverSprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((CrowdCoverSprite *)work->sprite)->type == 1) ? 3 : 0;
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
    crowdCover_BillboardDLBuild(work);
}

// Give a billboard another sprite of the same size.
void crowdCover_BillboardSpriteSet(s16 id, s16 sprite) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->sprite = D_800C9530_main[sprite];
        work->alpha = 0x100;
        work->r = work->g = work->b = 0xFF;
        work->time = 0;
        work->frame = 0;
        work->speed = 1.0f;
    }
}

// Set the frame.
void crowdCover_BillboardFrameSet(s16 id, s16 value) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->frame = value;
        work->time = 0;
    }
}

// Set the animation speed.
void crowdCover_BillboardSpeedSet(s16 id, f32 value) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->speed = value;
    }
}

// Set the center point.
void crowdCover_BillboardCenterSet(s16 id, f32 x, f32 y, f32 z) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->attr |= 0x4000000;
        work->centerX = x;
        work->centerY = y;
        work->centerZ = z;
    }
}

// Set the depth of the center point.
void crowdCover_BillboardCenterZSet(s16 id, f32 value) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->centerZ = value;
    }
}

// Set the position.
void crowdCover_BillboardPosSet(s16 id, f32 x, f32 y, f32 z) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->pos.x = x;
        work->pos.y = y;
        work->pos.z = z;
    }
}

// Move by an amount.
void crowdCover_BillboardPosAdd(s16 id, f32 x, f32 y, f32 z) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->pos.x += x;
        work->pos.y += y;
        work->pos.z += z;
    }
}

// Set the scale.
void crowdCover_BillboardScaleSet(s16 id, f32 x, f32 y, f32 z) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->scale.x = x;
        work->scale.y = y;
        work->scale.z = z;
    }
}

// Set the rotation.
void crowdCover_BillboardRotSet(s16 id, f32 x, f32 y, f32 z) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->rot.x = x;
        work->rot.y = y;
        work->rot.z = z;
    }
}

// Turn attribute bits on.
void crowdCover_BillboardAttrSet(s16 id, s32 flag) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->attr |= flag;
    }
}

// Turn attribute bits off.
void crowdCover_BillboardAttrReset(s16 id, s32 flag) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->attr &= ~flag;
    }
}

// Get the attribute bits.
s32 crowdCover_BillboardAttrGet(s16 id) {
    CrowdCoverBillboard *entity;

    if (id != -1) {
        entity = &crowdCover_Billboard[id];
        return entity->attr;
    }
}

// Set how it turns to the camera.
void crowdCover_BillboardModeSet(s16 id, s32 value) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->mode = value;
    }
}

// Get a billboard.
CrowdCoverBillboard *crowdCover_BillboardGet(s16 id) {
    if (id == -1) {
        return NULL;
    }
    return &crowdCover_Billboard[id];
}

// Get a billboard's vertices.
void *crowdCover_BillboardVtxGet(s16 id) {
    CrowdCoverBillboard *work;

    if (id == -1) {
        return NULL;
    }
    work = &crowdCover_Billboard[id];
    return work->vtx;
}

// Set the size of a one strip billboard.
s32 crowdCover_BillboardSizeSet(s16 id, s32 x, s32 y) {
    CrowdCoverBillboard *work;
    Vtx *vtx;
    s32 s;
    s32 t;

    if (id == -1) {
        return 0;
    }
    work = &crowdCover_Billboard[id];
    if (work->vtxRows != 3) {
        return 0;
    }
    work->attr |= 0x80000000;
    vtx = &work->vtx[4];
    vtx->v.ob[0] = x;
    vtx->v.ob[1] = -y;
    vtx->v.ob[2] = 0;
    s = (s16)x << 6;
    vtx->v.tc[0] = s;
    t = (s16)y << 6;
    vtx->v.tc[1] = t;
    return 1;
}

// Set the color and transparency.
void crowdCover_BillboardColorSet(s16 id, s32 r, s32 g, s32 b, u16 a) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->r = r;
        work->g = g;
        work->b = b;
        work->alpha = a;
    }
}

// Free a billboard.
void crowdCover_BillboardKill(s16 id) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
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
void crowdCover_BillboardDarkSet(s32 id, s32 dark) {
    CrowdCoverBillboard *work;
    s32 i;

    work = &crowdCover_Billboard[id];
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
void crowdCover_BillboardFlipXSet(s32 id, s32 flip) {
    CrowdCoverBillboard *work;
    s32 i;

    work = &crowdCover_Billboard[id];
    if (flip) {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = ((CrowdCoverSprite *)work->sprite)->image->width << 6;
            work->vtx[i * 2 + 1].v.tc[0] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = 0;
            work->vtx[i * 2 + 1].v.tc[0] = ((CrowdCoverSprite *)work->sprite)->image->width << 6;
        }
    }
}

// Flip the picture top to bottom.
void crowdCover_BillboardFlipYSet(s32 id, s32 vertical) {
    CrowdCoverBillboard *work;
    s32 rem;
    s32 i;

    work = &crowdCover_Billboard[id];
    rem = ((CrowdCoverSprite *)work->sprite)->image->height - (work->vtxRows - 2) * (u8)work->stripLines;
    if (vertical) {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = ((CrowdCoverSprite *)work->sprite)->image->height - i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = ((CrowdCoverSprite *)work->sprite)->image->height;
        }
    }
}

// Set a function to run each frame.
void crowdCover_BillboardFuncSet(s16 id, s32 value) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->func = value;
    }
}

// Set texture wrapping and rebuild.
void crowdCover_BillboardWrapSet(s16 id, u8 maskS, u8 maskT, s32 flags) {
    CrowdCoverBillboard *work;

    if (id != -1) {
        work = &crowdCover_Billboard[id];
        work->maskS = maskS;
        work->maskT = maskT;
        work->attr |= flags;
        HuMemFree(work->dl);
        crowdCover_BillboardDLBuild(work);
    }
}

// Switch every vertex to dark blue with no alpha, or back to white.
void crowdCover_BillboardShadeSet(s16 id, s32 shade) {
    CrowdCoverBillboard *entity;
    s32 i;
    s32 blue;

    if (id != -1) {
        entity = &crowdCover_Billboard[id];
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

extern s32 crowdCover_BufferNo;
extern void *crowdCover_DrawBufferPos;
extern s32 crowdCover_DrawBufferSize;

// Get this frame's drawing buffer.
void crowdCover_BillboardBufferSwap(void) {
    CrowdCoverBillboard *work;
    s32 i;

    crowdCover_BufferNo++;
    if (crowdCover_BufferNo >= 3) {
        crowdCover_BufferNo = 0;
    }
    crowdCover_DrawBufferSize = 0;
    for (i = 0; i < crowdCover_BillboardMax; i++) {
        work = &crowdCover_Billboard[i];
        if (work->sprite != NULL) {
            crowdCover_DrawBufferSize += 0x40 + (work->gfxCount * 8 + work->vtxRows * 32);
        }
    }
    if (crowdCover_DrawBuffer[crowdCover_BufferNo] != NULL) {
        HuMemFree(crowdCover_DrawBuffer[crowdCover_BufferNo]);
    }
    if (crowdCover_DrawBufferSize != 0) {
        crowdCover_DrawBuffer[crowdCover_BufferNo] = HuMemAlloc(crowdCover_DrawBufferSize);
    } else {
        crowdCover_DrawBuffer[crowdCover_BufferNo] = NULL;
    }
    crowdCover_DrawBufferPos = crowdCover_DrawBuffer[crowdCover_BufferNo];
}

typedef struct CrowdCoverDrawCam {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec at;
    /* 0x28 */ Vec up;
} CrowdCoverDrawCam; // sizeof 0x34

typedef struct CrowdCoverSortNode {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ void *sprite;
    /* 0x0C */ struct CrowdCoverSortNode *prev;
    /* 0x10 */ struct CrowdCoverSortNode *next;
    /* 0x14 */ char unk14[0xC];
    /* 0x20 */ u16 alpha;
    /* 0x22 */ char unk22[6];
    /* 0x28 */ s32 attr;
    /* 0x2C */ char unk2C[0x14];
    /* 0x40 */ Vec pos;
    /* 0x4C */ char unk4C[0x18];
    /* 0x64 */ f32 depth;
} CrowdCoverSortNode; // sizeof 0x68

extern CrowdCoverSortNode crowdCover_SortList;
extern CrowdCoverSortNode crowdCover_XluSortList;

void func_8007DE20_main(void *, void *, void *);

// Sort the visible billboards by depth.
void crowdCover_BillboardSort(CrowdCoverDrawCam *cam, void *view) {
    CrowdCoverSortNode tail1;
    CrowdCoverSortNode tail2;
    u8 pad[0x400];
    f32 mtx[4][4];
    CrowdCoverSortNode *node;
    CrowdCoverSortNode *p;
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
    crowdCover_SortList.depth = 0.0f;
    crowdCover_XluSortList.depth = 99999.9f;
    tail1.depth = -99999.9f;
    tail2.depth = 0.0f;
    crowdCover_XluSortList.prev = NULL;
    crowdCover_SortList.prev = NULL;
    crowdCover_SortList.next = &tail1;
    crowdCover_XluSortList.next = &tail2;
    tail1.prev = &crowdCover_SortList;
    tail2.prev = &crowdCover_XluSortList;
    tail2.next = NULL;
    tail1.next = NULL;
    for (i = 0; i < crowdCover_BillboardMax; i++) {
        node = (CrowdCoverSortNode *)&crowdCover_Billboard[i];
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
            p = &crowdCover_XluSortList;
        } else {
            p = &crowdCover_SortList;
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

// CrowdCoverDrawCam is defined above crowdCover_BillboardSort

typedef struct CrowdCoverDrawEntry {
    /* 0x00 */ u32 seg;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ u16 x;
    /* 0x0A */ u16 y;
} CrowdCoverDrawEntry; // sizeof 0xC

typedef struct CrowdCoverDrawModel {
    /* 0x00 */ CrowdCoverDrawEntry *entries;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ u16 flags;
} CrowdCoverDrawModel;

typedef struct CrowdCoverDrawNode {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ void *vtx;
    /* 0x08 */ CrowdCoverDrawModel *model;
    /* 0x0C */ char unk0C[4];
    /* 0x10 */ struct CrowdCoverDrawNode *next;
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
} CrowdCoverDrawNode;

extern CrowdCoverDrawNode *crowdCover_SortListNext;
extern CrowdCoverDrawNode *crowdCover_XluSortListNext;
void crowdCover_DirToAngles(Vec *, f32 *);
void crowdCover_BillboardBufferSwap(void);
void crowdCover_BillboardSort(CrowdCoverDrawCam *, void *);
Gfx *crowdCover_BillboardDLAdd(Gfx *, CrowdCoverDrawNode *, void *, f32 *);
void crowdCover_BillboardAnimUpdate(void);
extern s8 HmfPauseF;

// Draw all billboards for one camera.
void crowdCover_BillboardDraw(Gfx **gfxp, s32 cameraNo, CrowdCoverDrawCam *cam) {
    u8 pad0[0x80];
    u8 mtx[0x140];
    f32 camAngles[4];
    Vec dir;
    u8 pad[0x800];
    Gfx *gfx;
    CrowdCoverDrawNode *node;

    gfx = *gfxp;
    guLookAtF(mtx, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    dir.x = cam->pos.x - cam->at.x;
    dir.y = cam->pos.y - cam->at.y;
    dir.z = cam->pos.z - cam->at.z;
    crowdCover_DirToAngles(&dir, camAngles);
    crowdCover_BillboardBufferSwap();
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode(gfx++, 0x060600);
    gSPSetGeometryMode(gfx++, 0x280004);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    crowdCover_BillboardSort(cam, mtx);
    for (node = crowdCover_SortListNext; node != NULL; node = node->next) {
        gfx = crowdCover_BillboardDLAdd(gfx, node, mtx, camAngles);
    }
    for (node = crowdCover_XluSortListNext; node != NULL; node = node->next) {
        gfx = crowdCover_BillboardDLAdd(gfx, node, mtx, camAngles);
    }
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxp = gfx;
    if (!HmfPauseF) {
        crowdCover_BillboardAnimUpdate();
    }
}

extern s16 crowdCover_BillboardFilter[];
extern s16 crowdCover_BillboardPerspective[];
extern s16 crowdCover_BillboardAlphaMode[];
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
Gfx *crowdCover_BillboardDLAdd(Gfx *gfx, CrowdCoverDrawNode *node, void *view, f32 *camAngles) {
    f32 s[4][4];
    f32 m[4][4];
    f32 mf[4][4];
    f32 tmp[4][4];
    CrowdCoverDrawEntry *entry;
    u8 *vtx;
    Mtx *mtx;
    Gfx *dl;
    u16 mflags;
    s32 cc;
    s32 rm;

    entry = &node->model->entries[node->entry];
    PGD_W(0xE7000000, 0);
    PGD_W(0xE3001201, crowdCover_BillboardPerspective[(node->flags >> 2) & 3]);
    PGD_W(0xE3001801, crowdCover_BillboardFilter[(node->flags >> 4) & 3]);
    PGD_W(0xE2001E01, crowdCover_BillboardAlphaMode[(node->flags >> 22) & 3]);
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
            if (node->flags & 0x1000) {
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
    vtx = crowdCover_DrawBufferPos;
    mtx = (Mtx *)(vtx + node->nvtx * 32);
    dl = (Gfx *)(mtx + 1);
    crowdCover_DrawBufferPos = dl + node->ngfx;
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
            HuMtxRotXF(m, camAngles[0]);
            break;
        case 2:
            HuMtxRotYF((f32 *)m, camAngles[1]);
            break;
        case 7:
            s[0][0] = node->scale.x;
            s[1][1] = node->scale.y;
            s[2][2] = node->scale.z;
            s[3][3] = 1.0f;
            s[0][1] = s[0][2] = s[0][3] = s[1][0] = s[1][2] = s[1][3] = s[2][0] = s[2][1] = s[2][3] = s[3][0] = s[3][1] = s[3][2] = 0.0f;
            Hu3DMtxRotCancel(m, tmp);
            Hu3DMtxCat(s, tmp, m);
            break;
        case 4:
            break;
    }
    func_8007DE20_main(mf, m, m);
    guMtxF2L(m, mtx);
    PGD_W(0xE7000000, 0);
    PGD_W(0xDA380003, osVirtualToPhysical(mtx));
    PGD_W(0xE7000000, 0);
    PGD_W(0xDB060030, entry->seg);
    PGD_W(0xDB060038, (u32)vtx);
    PGD_W(0xE7000000, 0);
    memcpy(vtx, node->vtx, node->nvtx * 32);
    memcpy(dl, node->gfx, node->ngfx * 8);
    if (!(node->flags & 0x8000)) {
        PGD_W(0xDE000000, (u32)dl);
    }
    return gfx;
}

typedef struct CrowdCoverAnimData {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ u16 frameNum;
} CrowdCoverAnimData;

typedef struct CrowdCoverAnimEnt {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ CrowdCoverAnimData *anim;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ void (*func)(struct CrowdCoverAnimEnt *);
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ s16 frame;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ s32 attr;
    /* 0x2C */ f32 time;
    /* 0x30 */ f32 speed;
    /* 0x34 */ char unk34[0x34];
} CrowdCoverAnimEnt; // sizeof 0x68

void crowdCover_BillboardKill(s16);

// Advance the billboard animations.
void crowdCover_BillboardAnimUpdate(void) {
    CrowdCoverAnimEnt *ent;
    CrowdCoverAnimData *anim;
    s32 i;
    s32 num;

    for (i = 0; i < crowdCover_BillboardMax; i++) {
        ent = (CrowdCoverAnimEnt *)&crowdCover_Billboard[i];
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
                            crowdCover_BillboardKill(i);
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
void crowdCover_BillboardKillAll(void) {
    s32 i;

    for (i = 0; i < crowdCover_BillboardMax; i++) {
        crowdCover_BillboardKill(i);
    }
    for (i = 0; i < 3; i++) {
        if (crowdCover_DrawBuffer[i] != NULL) {
            HuMemFree(crowdCover_DrawBuffer[i]);
        }
    }
    HuMemFree(crowdCover_Billboard);
}
