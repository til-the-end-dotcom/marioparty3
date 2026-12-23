#include "common.h"
#include "overlays/minigame.h"
#include "tidalToss.h"

extern u32 tidalToss_RandSeed;

extern f32 tidalToss_FovTan;
extern f32 tidalToss_ViewMtx[4][4];
extern f32 tidalToss_ViewInvMtx[4][4];
void tidalToss_MtxInverse(HuMtx4F src, HuMtx4F out);

void MgFloorTiltScaleSet(omObjData *, f32);
void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgObjCircleInSet(omObjData *, f32, f32);

void MgPhysicsInit(void);
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void tidalToss_PlayerInit(omObjData *obj);

void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, s32, s32);

void func_8007DFE0_main(f32 mf[4][4], f32 x, f32 y, f32 z);
void func_8007DE20_main(f32 a[4][4], f32 b[4][4], f32 r[4][4]);

extern f32 tidalToss_ViewDist;

void MgStageObjSet(s32);
void tidalToss_MainCreate(omObjData *obj);
void tidalToss_Collision1Create(omObjData *obj);
void tidalToss_Collision2Create(omObjData *obj);
extern s16 tidalToss_State;

void Hu3DGridHitListInit(void *, s32);
extern u8 D_800EBEB0_minigame[];
s32 omCameraViewAdd(void);
void func_800E1804_minigame(void);
extern MgFlowData tidalToss_FlowData;

// Set up the screen, camera, stage and players.
void tidalToss_Init(void) {
    omObjData *obj;
    u8 cam;

    Hu3DAnimInit(3);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 64);
    omInitObjMan(16, 0);
    omSysObjInit();
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutView);
    omSetStatBit(obj, 0xA0);
    omCameraInit(1);
    cam = omCameraViewAdd();
    ScissorSet(cam, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(cam, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    func_800E1804_minigame();
    tidalToss_CameraInit(obj);
    tidalToss_StageCreate();
    memset(&tidalToss_FlowData, 0, 0x28);
    tidalToss_FlowData.type = 4;
    MgFlowInit(&tidalToss_FlowData);
    tidalToss_PlayerCreateAll();
}

// Set up the camera and save its matrices.
void tidalToss_CameraInit(omObjData *obj) {
    HuCamera *camera;

    CZoom = 1600.0f;
    CRot.x = -30.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 110.0f;
    Center.z = 0.0f;
    omOutView(obj);
    camera = gCameraList;
    tidalToss_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(tidalToss_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(tidalToss_ViewInvMtx, &camera->mtxs[0].lookAtMtx);
    tidalToss_MtxInverse(tidalToss_ViewInvMtx, tidalToss_ViewInvMtx);
}

// Multiply a vector by the rotation part of a matrix.
void tidalToss_VecRotate(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

void Hu3DMtxCopy(HuMtx4F dst, HuMtx4F src);

// Invert a matrix.
void tidalToss_MtxInverse(HuMtx4F src, HuMtx4F out) {
    HuMtx4F m;
    f32 c00;
    f32 c10;
    f32 c20;
    f32 det;

    Hu3DMtxCopy(m, src);
    c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
    c10 = m[1][2] * m[2][0] - m[1][0] * m[2][2];
    c20 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    det = c00 * m[0][0] + c10 * m[0][1] + c20 * m[0][2];
    if (det != 0.0f) {
        det = 1.0f / det;
        out[0][0] = c00 * det;
        out[1][0] = c10 * det;
        out[2][0] = c20 * det;
        out[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * det;
        out[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * det;
        out[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * det;
        out[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * det;
        out[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * det;
        out[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * det;
        out[0][3] = out[1][3] = out[2][3] = 0.0f;
        out[3][3] = 1.0f;
        tidalToss_VecRotate(out, -m[3][0], -m[3][1], -m[3][2], (Vec *)out[3]);
    }
}

// Screen position of a world position.
void tidalToss_ScreenPosGet(Vec *pos, Vec2f *out) {
    f32 mf[4][4];
    f32 z;

    func_8007DFE0_main(mf, pos->x, pos->y, pos->z);
    func_8007DE20_main(mf, tidalToss_ViewMtx, mf);
    z = fabs(mf[3][2] * tidalToss_FovTan);
    if (z != 0.0) {
        out->x = mf[3][0] * 160.0f / z / 1.3333334f;
        out->y = -mf[3][1] * 120.0f / z;
    }
}

// World position of a screen position at a depth.
void tidalToss_WorldPosGet(f32 x, f32 y, f32 dist, Vec *out) {
    f32 mf[4][4];
    f32 z = dist + tidalToss_ViewDist;
    f32 t = fabs(z * tidalToss_FovTan);
    f32 px = 2.0f * x * t * 1.3333334f;
    f32 sx = px / 320.0f;
    f32 py = -((2.0f * y * t) / 240.0f);

    func_8007DFE0_main(mf, sx, py, z);
    func_8007DE20_main(mf, tidalToss_ViewInvMtx, mf);
    out->x = mf[3][0];
    out->y = mf[3][1];
    out->z = mf[3][2];
}

// Create the stage, main and helper objects.
void tidalToss_StageCreate(void) {
    omObjData *obj;

    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    obj = omAddObj(5, 1, 0, -1, tidalToss_MainCreate);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    obj = omAddObj(5, 1, 0, -1, tidalToss_Collision1Create);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    obj = omAddObj(5, 1, 0, -1, tidalToss_Collision2Create);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = obj;
    tidalToss_State = 0;
}

typedef struct TidalTossSub {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ f32 prevX;
    /* 0x10 */ f32 prevY;
    /* 0x14 */ f32 prevZ;
    /* 0x18 */ f32 heldSpeed;   // speed kept while input bit 0x20 is set
    /* 0x1C */ char unk1C[8];
    /* 0x24 */ u32 voice;
    /* 0x28 */ u16 prevInput;
    /* 0x2A */ u8 knockedOut;
    /* 0x2B */ char unk2B;
    /* 0x2C */ u8 chr;
    /* 0x2D */ u8 group;        // 0 for the middle player
    /* 0x2E */ char unk2E;
    /* 0x2F */ u8 result;       // 1 in the game or winner, 0 out or loser
    /* 0x30 */ u8 isCpu;
    /* 0x31 */ char unk31[0x13];
    /* 0x44 */ s32 unk44;
    /* 0x48 */ char unk48[4];
    /* 0x4C */ f32 unk4C;       // set at random, never read
} TidalTossSub;
typedef struct TidalTossTrail {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[8];
} TidalTossTrail; // sizeof 0xC
typedef struct TidalTossPlayerWork {
    /* 0x000 */ char unk000[0x38];
    /* 0x038 */ f32 gravity;    // probably; set when a wave or the edge knocks a player
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 speed;
    /* 0x044 */ char unk044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ f32 unk04C;
    /* 0x050 */ char unk050[2];
    /* 0x052 */ u8 unk052;
    /* 0x053 */ char unk053[4];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk058;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk05A[0x42];
    /* 0x09C */ f32 unk09C;
    /* 0x0A0 */ f32 unk0A0;
    /* 0x0A4 */ f32 unk0A4;
    /* 0x0A8 */ char unk0A8[4];
    /* 0x0AC */ f32 scale;      // model scale, by character model
    /* 0x0B0 */ char unk0B0[4];
    /* 0x0B4 */ f32 unk0B4;
    /* 0x0B8 */ char unk0B8[6];
    /* 0x0BE */ u16 hitTimer;   // probably
    /* 0x0C0 */ char unk0C0[0xC];
    /* 0x0CC */ f32 unk0CC;
    /* 0x0D0 */ u16 unk0D0;
    /* 0x0D2 */ char unk0D2[0x16];
    /* 0x0E8 */ TidalTossTrail *trail;
    /* 0x0EC */ char unk0EC[0x6C];
    /* 0x158 */ TidalTossSub *unk158;
} TidalTossPlayerWork; // sizeof 0x15C

typedef struct TidalTossCloud {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ f32 posX;
    /* 0x08 */ f32 posY;
    /* 0x0C */ f32 scaleX;  // also the step of phaseX
    /* 0x10 */ f32 scaleY;  // also the step of phaseY
    /* 0x14 */ f32 phaseX;
    /* 0x18 */ f32 phaseY;
    /* 0x1C */ f32 unk1C;   // set at random, never read
    /* 0x20 */ f32 unk20;   // set at random, never read
} TidalTossCloud; // sizeof 0x24
typedef struct TidalTossWave {
    /* 0x00 */ f32 radius;
    /* 0x04 */ f32 height;
    /* 0x08 */ f32 speed;
    /* 0x0C */ f32 push;    // speed given to a player it hits
    /* 0x10 */ u8 type;     // 0 free, 1 small, 2 medium, 3 big
} TidalTossWave; // sizeof 0x14
extern TidalTossWave tidalToss_Waves[8];
typedef struct TidalTossPos2 {
    s16 x;
    s16 y;
} TidalTossPos2;
extern TidalTossPos2 tidalToss_CloudStartX[];
extern TidalTossPos2 tidalToss_CloudStartY[];
extern f32 tidalToss_CloudScale[];
extern TidalTossCloud tidalToss_Clouds[];
extern s16 tidalToss_SkySprFile;
extern s16 tidalToss_CloudSprFile;
extern s16 tidalToss_SkySprGrp[];
extern s16 tidalToss_CloudSprGrp[];
extern s16 tidalToss_WaterModel;
extern s16 tidalToss_WaterSprFile;
s16 tidalToss_SprLoad(s32 file);
s16 tidalToss_SprGrpCreate(s16 sprite, s16 count);
u32 tidalToss_Rand(void);
void tidalToss_Main(void);
void tidalToss_WaterDraw(Gfx **, s32, s32);

// Load the water, background and cloud sprites.
void tidalToss_MainCreate(omObjData *obj) {
    TidalTossWork *work = HuMemAllocTag(sizeof(TidalTossWork), 0x7918);
    TidalTossWave *wave;
    TidalTossCloud *cloud;
    s32 i;

    obj->data = work;
    memset(work, 0, sizeof(TidalTossWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjCircleInSet(obj, 0.0f, 730.0f);
    tidalToss_SkySprFile = tidalToss_SprLoad(0x2B0000);
    tidalToss_SkySprGrp[0] = tidalToss_SprGrpCreate(tidalToss_SkySprFile, 1);
    HuSprPosSet(tidalToss_SkySprGrp[0], 0, 160, 120);
    HuSprAttrSet(tidalToss_SkySprGrp[0], 0, 0x4000);
    tidalToss_WaterModel = obj->model[0] = ModelRead3(0x2B0003, 0x4002CD);
    Hu3DModelVtxBufferCopy(obj->model[0]);
    obj->model[1] = ModelRead3(0x2B0004, 0x2D9);
    obj->model[2] = Hu3DHookFuncCreate(0x80, tidalToss_WaterDraw, 2);
    tidalToss_WaterSprFile = tidalToss_SprLoad(0x2B0001);
    for (i = 0, wave = tidalToss_Waves; i < 8; i++, wave++) {
        wave->type = 0;
        wave->radius = wave->height = wave->speed = wave->push = 0.0f;
    }
    tidalToss_CloudSprFile = tidalToss_SprLoad(0x2B0002);
    tidalToss_CloudSprGrp[0] = tidalToss_SprGrpCreate(tidalToss_CloudSprFile, 3);
    for (cloud = tidalToss_Clouds, i = 0; i < 3; i++, cloud++) {
        cloud->x = cloud->posX = tidalToss_CloudStartX[i].x;
        cloud->y = cloud->posY = tidalToss_CloudStartY[i].x;
        cloud->scaleX = cloud->scaleY = tidalToss_CloudScale[i];
        cloud->phaseX = (f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 360.0;
        cloud->phaseY = (f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 360.0;
        cloud->unk1C = 2.0 * ((f32)(s32)tidalToss_Rand() * (1.0 / 65536.0)) + 2.0;
        cloud->unk20 = (f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 1.5 + 1.0;
        HuSprAttrSet(tidalToss_CloudSprGrp[0], i, 0x20005808);
        HuSprPosSet(tidalToss_CloudSprGrp[0], i, cloud->x, cloud->y);
    }
    obj->func = tidalToss_Main;
}

// Create an object that only holds size values for the shared collision code (probably).
void tidalToss_Collision1Create(omObjData *obj) {
    TidalTossWork *work = HuMemAllocTag(sizeof(TidalTossWork), 0x7918);

    obj->data = work;
    memset(work, 0, sizeof(TidalTossWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 5.0f);
    MgFloorGripSet(obj, 10.0f);
    MgObjCircleInSet(obj, 20.0f, 345.0f);
    obj->func = NULL;
}

// The same with a much larger radius (probably the outer edge of the pool).
void tidalToss_Collision2Create(omObjData *obj) {
    TidalTossWork *work = HuMemAllocTag(sizeof(TidalTossWork), 0x7918);

    obj->data = work;
    memset(work, 0, sizeof(TidalTossWork));
    work->unk03 = 1;
    work->unk04 = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.05f);
    MgFloorGripSet(obj, 20.0f);
    MgObjCircleInSet(obj, -800.0f, 1380.0f);
    obj->func = NULL;
}

extern u8 tidalToss_SoloPlayerNo;
extern s32 tidalToss_WaitTimer;
extern s16 tidalToss_FadeTime;
extern u16 tidalToss_PlayTime;
extern s32 tidalToss_WinnerNo;
extern s16 tidalToss_BgmWait;
extern void *tidalToss_WaterDl;
void MgFlowStateSet(s32);

// Run the states, the waves and the clouds.
void tidalToss_Main(void) {
    s8 names[4];
    TidalTossWave *wave;
    TidalTossCloud *cloud;
    HuSprite *spr;
    f32 scaleX;
    s32 i;
    s32 n;
    s32 total;
    s16 *sprGrp;

    switch (tidalToss_State) {
        case 0:
            Hu3DBGColorSet(0, 0, 0);
            WipeCreateIn(0xFF, 0x10);
            GMesCreate(4);
            HuAudFXPlay(0x42E);
            tidalToss_WaitTimer = 45;
            tidalToss_PlayTime = 900;
            tidalToss_State++;
            tidalToss_BgmWait = 60;
        case 1:
            if (--tidalToss_BgmWait == -1) {
                HuAudSeqPlay(0x2F);
            }
            if (--tidalToss_WaitTimer == -1) {
                HuAudFXFadeOutAll(45);
            }
            if (GMesStatGet() == 0) {
                MgFlowStateSet(2);
                tidalToss_State++;
                GMesCreate(0x1A, (tidalToss_PlayTime + 29) / 30, 0xA0, 0x20);
                HuAudFXPlay(0xE);
            }
            break;
        case 2:
            total = 0;
            for (i = 0; i < 4; i++) {
                if (i != tidalToss_SoloPlayerNo) {
                    total += ((TidalTossPlayerWork *)D_800EC598_minigame[i]->data)->unk158->result;
                }
            }
            if (total == 0) {
                tidalToss_WinnerNo = tidalToss_SoloPlayerNo;
                tidalToss_State = 3;
            }
            tidalToss_PlayTime--;
            GMesTimerValueSet((tidalToss_PlayTime + 29) / 30);
            if (tidalToss_PlayTime == 0) {
                tidalToss_State = 3;
            }
            break;
        case 3:
            if (tidalToss_WinnerNo == tidalToss_SoloPlayerNo) {
                ((TidalTossPlayerWork *)D_800EC598_minigame[tidalToss_WinnerNo]->data)->unk158->result = 1;
            } else {
                for (i = 0; i < 4; i++) {
                    if (i != tidalToss_SoloPlayerNo) {
                        ((TidalTossPlayerWork *)D_800EC598_minigame[i]->data)->unk158->result = 1;
                    }
                }
            }
            GMesTimerEnd();
            GMesCreate(0xF);
            HuAudSeqFadeOut(120);
            tidalToss_State++;
            tidalToss_WaitTimer = 15;
            break;
        case 4:
            if (GMesStatGet() == 0) {
                if (--tidalToss_WaitTimer == 0) {
                    if (tidalToss_WinnerNo == tidalToss_SoloPlayerNo) {
                        GMesCreate(0x16, ((TidalTossPlayerWork *)D_800EC598_minigame[tidalToss_WinnerNo]->data)->unk158->chr);
                        HuAudSeqPlay(0x65);
                    } else {
                        for (i = 0, n = 0; i < 4; i++) {
                            if (i != tidalToss_SoloPlayerNo) {
                                names[n] = ((TidalTossPlayerWork *)D_800EC598_minigame[i]->data)->unk158->chr;
                                n++;
                            }
                        }
                        GMesCreate(0x22, names[0], names[1], names[2]);
                        HuAudSeqPlay(0x66);
                    }
                    tidalToss_WaitTimer = 15;
                    tidalToss_State++;
                    MgFlowStateSet(4);
                }
            }
            break;
        case 5:
            if (GMesStatGet() == 0) {
                if (--tidalToss_WaitTimer == 0) {
                    tidalToss_State++;
                }
            }
            break;
        case 6:
            if (tidalToss_WaitTimer != 0) {
                if (--tidalToss_WaitTimer == 0) {
                    tidalToss_State++;
                }
            } else {
                s16 *fade;
                MgFlowStateSet(5);
                tidalToss_WaitTimer = 16;
                fade = &tidalToss_FadeTime;
                WipeCreateOut(0, *fade);
                HuAudSeqFadeOut(*fade);
                HuAudFXFadeOutAll(*fade);
            }
            break;
        case 7:
            HuMemFree(tidalToss_WaterDl);
            HuAudSeqStop();
            omOvlReturnEx(1);
            break;
    }

    for (wave = tidalToss_Waves, i = 0; i < 8; i++, wave++) {
        if (wave->type != 0) {
            wave->radius += wave->speed;
            if (wave->radius >= 900.0) {
                wave->type = 0;
                wave->radius = 0.0f;
            }
            if (wave->radius >= 160.0) {
                wave->speed = (1.15 - wave->type * 0.15) * 20.0;
            }
        }
    }

    for (cloud = tidalToss_Clouds, i = 0; i < 3; i++, cloud++) {
        cloud->posX = cloud->x + sindf(cloud->phaseX) * 8.0;
        cloud->posY = cloud->y + sindf(cloud->phaseY) * 6.0;
        cloud->phaseX += cloud->scaleX;
        if (cloud->phaseX >= 360.0) {
            cloud->phaseX -= 360.0;
        }
        cloud->phaseY += cloud->scaleY;
        if (cloud->phaseY >= 360.0) {
            cloud->phaseY -= 360.0;
        }
        sprGrp = &tidalToss_CloudSprGrp;
        spr = HuSprGet(*sprGrp, i);
        spr->unk_48 = cloud->posX;
        spr->unk_4C = cloud->posY;
        scaleX = cloud->scaleX + sindf(cloud->phaseX * 6.0) * 0.1;
        HuSprScaleSet(*sprGrp, i, scaleX, cloud->scaleY - sindf(cloud->phaseX * 6.0) * 0.1);
    }

    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        tidalToss_State = 6;
        tidalToss_WaitTimer = 0;
    }
}

typedef struct TidalFace {
    /* 0x00 */ u8 flags;
    /* 0x01 */ char unk01[3];
    /* 0x04 */ s16 vtx[4];
    /* 0x0C */ f32 u[4];
    /* 0x1C */ f32 v[4];
    /* 0x2C */ u8 nrm[4];
    /* 0x30 */ char unk30[2];
    /* 0x32 */ s16 mat;
} TidalFace; // sizeof 0x34

typedef struct TidalGrp {
    /* 0x00 */ char unk00[0x22];
    /* 0x22 */ s16 nface;
    /* 0x24 */ char unk24[0x30];
    /* 0x54 */ TidalFace *faces;
} TidalGrp;

typedef struct TidalTex {
    /* 0x00 */ char unk00[0x24];
    /* 0x24 */ u16 w;
    /* 0x26 */ u16 h;
} TidalTex;

typedef struct TidalMat {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ TidalTex *tex;
} TidalMat; // sizeof 0x10

typedef struct TidalNrm {
    /* 0x00 */ char unk00[5];
    /* 0x05 */ s8 col[3];
    /* 0x08 */ char unk08[3];
} TidalNrm; // sizeof 0xB

typedef struct TidalPos {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
} TidalPos;

typedef struct TidalHmf {
    /* 0x00 */ char unk00[0xE];
    /* 0x0E */ s16 tag;
    /* 0x10 */ char unk10[8];
    /* 0x18 */ s16 nvtx;
    /* 0x1A */ char unk1A[0x26];
    /* 0x40 */ Vtx_t *vtx;
    /* 0x44 */ Vtx_t *vtxbuf[3];
    /* 0x50 */ TidalPos *pos;
    /* 0x54 */ s8 (*col)[3];
    /* 0x58 */ char unk58[4];
    /* 0x5C */ s16 *remap;
    /* 0x60 */ TidalGrp *grp;
    /* 0x64 */ char unk64[0x20];
    /* 0x84 */ TidalMat *mats;
    /* 0x88 */ TidalNrm *nrm;
} TidalHmf;

typedef struct TidalVtx {
    /* 0x00 */ s16 ob[3];
    /* 0x06 */ s16 flag;
    /* 0x08 */ s16 tc[2];
    /* 0x0C */ s8 cn[3];
    /* 0x0F */ u8 a;
} TidalVtx; // sizeof 0x10

typedef struct TidalNode {
    /* 0x00 */ TidalFace *face;
    /* 0x04 */ f32 key;
    /* 0x08 */ struct TidalNode *prev;
    /* 0x0C */ struct TidalNode *next;
} TidalNode; // sizeof 0x10

typedef struct TidalTri {
    /* 0x00 */ s16 n;
    /* 0x02 */ s16 v[9];
} TidalTri; // sizeof 0x14

extern u8 D_800D2008_main;
extern u8 tidalToss_VtxBatchSize[];
extern s32 tidalToss_MeshReadyF;
extern s32 tidalToss_MeshStep;
extern f32 tidalToss_WaterScroll;
extern Mtx tidalToss_WaterMtx[];
extern TidalNode *tidalToss_FaceList;
extern TidalVtx *tidalToss_VtxWork;
extern s8 HmfPauseF;
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 *, f32 (*)[4], f32 (*)[4]);
HuSprite_Unk84_Unk00_Struct *tidalToss_SprImageGet(s16 sprite, s16 index);

// Build the water mesh once, then draw it with the waves.
void tidalToss_WaterDraw(Gfx **gfxp, s32 camera, s32 arg2) {
    f32 mf2[4][4];
    f32 mf[4][4];
    Vtx_t save;
    TidalTri tris[64];
    HmfModel *model;
    TidalHmf *hmf;
    TidalGrp *grp;
    TidalNode *node;
    TidalNode *p;
    TidalFace *face;
    TidalMat *mat;
    TidalPos *pos;
    TidalVtx *vtx;
    TidalTri *tri;
    TidalTossWave *wave;
    HuSprite_Unk84_Unk00_Struct *tex;
    HuSprite_Unk84_Struct *tlut;
    Vtx_t *src;
    Vtx_t *dst;
    Gfx *gfx;
    Gfx *buf;
    s8 *col;
    f64 dist;
    f64 d;
    f64 ad;
    f64 t;
    f64 c;
    f32 r;
    f32 x;
    f32 z;
    f32 min;
    s32 i;
    s32 j;
    s16 flush;
    s16 n;
    s16 su;
    s16 sv;
    s16 start;
    s16 cnt;
    s16 num;
    s16 flag;
    s16 tw;
    s16 th;
    s16 k;
    s16 vi;
    s16 nf;
    s16 maxv;
    s16 len;
    s16 lim;
    s16 lim2;

    model = &HmfModelData[tidalToss_WaterModel];
    hmf = (TidalHmf *)model->hmf;
    grp = hmf->grp;
    if (tidalToss_MeshReadyF == 0) {
        switch (tidalToss_MeshStep) {
            case 0:
                node = HuMemAlloc((grp->nface + 2) * 16);
                tidalToss_FaceList = node;
                tidalToss_VtxWork = HuMemAlloc(hmf->nvtx * 32);
                memset(tidalToss_VtxWork, 0, hmf->nvtx * 32);
                tidalToss_FaceList->key = -19980.0f;
                tidalToss_FaceList->prev = NULL;
                tidalToss_FaceList->next = &tidalToss_FaceList[grp->nface + 1];
                tidalToss_FaceList[grp->nface + 1].key = 19980.0f;
                tidalToss_FaceList[grp->nface + 1].prev = tidalToss_FaceList;
                tidalToss_FaceList[grp->nface + 1].next = NULL;
                node++;
                for (i = 0; i < grp->nface; i++, node++) {
                    face = &grp->faces[i];
                    node->face = face;
                    n = face->flags & 0x7F;
                    min = 19980.0f;
                    for (j = 0; j < n; j++) {
                        vi = face->vtx[j];
                        pos = &hmf->pos[vi];
                        if (pos->z < min) {
                            min = pos->z;
                        }
                    }
                    node->key = min;
                    p = tidalToss_FaceList;
                    p = p->next;
                    while (p->key < node->key) {
                        p = p->next;
                    }
                    p->prev->next = node;
                    node->prev = p->prev;
                    node->next = p;
                    p->prev = node;
                }
                start = 0;
                cnt = 0;
                lim = tidalToss_VtxBatchSize[((u32)model->unk18 & 0x1C00) >> 10];
                node = tidalToss_FaceList;
                for (i = 0; i < grp->nface; i++) {
                    node = node->next;
                    if (node->face == NULL) {
                        continue;
                    }
                    face = node->face;
                    n = face->flags & 0x7F;
                    if (face->flags < 3) {
                        continue;
                    }
                    if (face->mat >= 0) {
                        mat = &hmf->mats[face->mat];
                    } else {
                        mat = (TidalMat *)-1;
                    }
                    if (lim < cnt - start) {
                        start = cnt;
                    }
                    if (mat != (TidalMat *)-1) {
                        tw = mat->tex->w << 5;
                        th = mat->tex->h << 5;
                    } else {
                        tw = th = 0;
                    }
                    flag = face->flags & 0x80;
                    for (j = 0; j < n; j++) {
                        vi = face->vtx[j];
                        pos = &hmf->pos[vi];
                        if (flag) {
                            col = hmf->nrm[face->nrm[j]].col;
                        } else {
                            col = hmf->col[vi];
                        }
                        su = face->u[j] * tw;
                        sv = th * face->v[j];
                        vtx = &tidalToss_VtxWork[cnt - 1];
                        for (k = cnt - 1; k >= start; k--, vtx--) {
                            if (vtx->ob[0] == pos->x && vtx->ob[1] == pos->y && vtx->ob[2] == pos->z && vtx->cn[0] == col[0] && vtx->cn[1] == col[1] && vtx->cn[2] == col[2] && vtx->tc[0] == su && vtx->tc[1] == sv) {
                                break;
                            }
                        }
                        if (start >= k) {
                            vtx = &tidalToss_VtxWork[cnt];
                            vtx->ob[0] = pos->x;
                            vtx->ob[1] = pos->y;
                            vtx->ob[2] = pos->z;
                            vtx->cn[0] = col[0];
                            vtx->cn[1] = col[1];
                            vtx->cn[2] = col[2];
                            vtx->tc[0] = su;
                            vtx->tc[1] = sv;
                            vtx->a = 0xFF;
                            hmf->remap[vi] = cnt;
                            cnt++;
                        } else {
                            hmf->remap[vi] = k;
                        }
                    }
                }
                hmf->nvtx = cnt;
                break;
            case 1:
                HuMemFree(hmf->vtx);
                for (i = 0; i < 3; i++) {
                    HuMemFree(hmf->vtxbuf[i]);
                }
                hmf->vtx = HuMemAllocTag(hmf->nvtx * 16, hmf->tag);
                bcopy(tidalToss_VtxWork, hmf->vtx, hmf->nvtx * 16);
                for (i = 0; i < 3; i++) {
                    hmf->vtxbuf[i] = HuMemAllocTag(hmf->nvtx * 16, hmf->tag);
                    bcopy(tidalToss_VtxWork, hmf->vtxbuf[i], hmf->nvtx * 16);
                }
                HuMemFree(tidalToss_VtxWork);
                break;
            case 2:
                buf = gfx = HuMemAlloc(0x1400);
                start = 0;
                nf = 0;
                lim2 = tidalToss_VtxBatchSize[((u32)model->unk18 & 0x1C00) >> 10];
                maxv = 0;
                flush = 0;
                node = tidalToss_FaceList;
                for (i = 0; i < grp->nface; i++) {
                    node = node->next;
                    if (node->face == NULL) {
                        continue;
                    }
                    face = node->face;
                    n = face->flags & 0x7F;
                    tri = &tris[nf];
                    tri->n = n;
                    for (j = 0; j < n; j++) {
                        cnt = hmf->remap[face->vtx[j]];
                        if (cnt + 1 > maxv) {
                            maxv = cnt + 1;
                        }
                        if (lim2 < maxv - start) {
                            flush = 1;
                        }
                        tri->v[j] = cnt - start;
                    }
                    nf++;
                    if (flush != 0 || i == grp->nface - 1) {
                        num = maxv - start;
                        if (num > 32) {
                            gSPVertex(gfx++, start * 16 + 0x01000000, 32, 0);
                            gSPVertex(gfx++, (start + 32) * 16 + 0x01000000, num - 32, 32);
                        } else {
                            gSPVertex(gfx++, start * 16 + 0x01000000, num, 0);
                        }
                        for (j = 0; j < nf; j++) {
                            tri = &tris[j];
                            if (tri->n == 3) {
                                if (j + 1 < nf && tri[1].n == 3) {
                                    gSP2Triangles(gfx++, tri->v[0], tri->v[1], tri->v[2], 0, tri[1].v[0], tri[1].v[1], tri[1].v[2], 0);
                                    j++;
                                } else {
                                    gSP1Triangle(gfx++, tri->v[0], tri->v[1], tri->v[2], 0);
                                }
                            } else {
                                gSP2Triangles(gfx++, tri->v[0], tri->v[1], tri->v[3], 0, tri->v[3], tri->v[1], tri->v[2], 0);
                            }
                        }
                        flush = 0;
                        start = maxv;
                        nf = 0;
                    }
                }
                gSPEndDisplayList(gfx++);
                len = gfx - buf;
                tidalToss_WaterDl = HuMemAlloc(len * 8);
                bcopy(buf, tidalToss_WaterDl, len * 8);
                HuMemFree(buf);
                HuMemFree(tidalToss_FaceList);
                tidalToss_MeshReadyF++;
                break;
        }
        tidalToss_MeshStep++;
        return;
    }
    gfx = *gfxp;
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPPipeSync(gfx++);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode(gfx++, 0xFFFFFFFF);
    gSPSetGeometryMode(gfx++, 0x2C0405);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetBlendColor(gfx++, 0, 0, 0, 0);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    guMtxL2F(mf, (Mtx *)(camera + 0x40));
    Hu3DMtxTransApply((Mtx *)mf, model->pos.x, model->pos.y, model->pos.z);
    Hu3DMtxRotApply(mf, model->rot.x, model->rot.y, model->rot.z);
    Hu3DMtxScaleApply(mf, model->scale.x, model->scale.y, model->scale.z);
    Hu3DMtxCat(model->mtx, mf, mf2);
    guMtxF2L(mf2, &tidalToss_WaterMtx[D_800D2008_main]);
    gSPMatrix(gfx++, osVirtualToPhysical(&tidalToss_WaterMtx[D_800D2008_main]), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    tex = tidalToss_SprImageGet(tidalToss_WaterSprFile, 0);
    tlut = HuSprResGet(tidalToss_WaterSprFile);
    gDPLoadTLUT_pal16(gfx++, 0, tlut->unk0C);
    gDPSetTextureLUT(gfx++, G_TT_RGBA16);
    gDPLoadMultiBlock_4b(gfx++, tex->unk00, 0, G_TX_RENDERTILE, G_IM_FMT_CI, tex->unk04, tex->unk06, 0, G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPLoadMultiBlock_4b(gfx++, tex->unk00, 0, 1, G_IM_FMT_CI, tex->unk04, tex->unk06, 0, G_TX_WRAP | G_TX_NOMIRROR, G_TX_WRAP | G_TX_NOMIRROR, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    if (HmfPauseF == 0) {
        tidalToss_WaterScroll += 1.0;
    }
    gDPSetTileSize(gfx++, G_TX_RENDERTILE, 0, (s32)(tidalToss_WaterScroll * 1.5 + 7.25) & 0x1FF, (tex->unk04 - 1) << G_TEXTURE_IMAGE_FRAC, (tex->unk06 - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPSetTileSize(gfx++, 1, 16, (s32)tidalToss_WaterScroll & 0x1FF, (tex->unk04 - 1) << G_TEXTURE_IMAGE_FRAC, (tex->unk06 - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPSetRenderMode(gfx++, 0x0C1849D8, 0);
    gDPSetCombine(gfx++, 0x11FE04, 0x2FFD79F8);
    gDPSetPrimColor(gfx++, 0, 0, 0x80, 0x80, 0x80, 0xB0);
    src = hmf->vtx;
    dst = hmf->vtxbuf[D_800D2008_main];
    for (i = 0; i < hmf->nvtx; i++, src++, dst++) {
        dist = src->ob[0] * src->ob[0] + src->ob[2] * src->ob[2];
        dist = sqrtf(dist);
        *dst = *src;
        dst->cn[0] = (s32)((f32)src->cn[0] * 0.5);
        dst->cn[1] = (s32)((f32)src->cn[1] * 0.5);
        dst->cn[2] = (s32)((f32)src->cn[2] * 0.5);
        dst->cn[3] = 0x90;
        if (dist < 140.0) {
            continue;
        }
        if (dist > 710.0) {
            continue;
        }
        for (wave = tidalToss_Waves, j = 0; j < 8; j++, wave++) {
            if (wave->type != 0) {
                save = *dst;
                d = wave->radius - dist;
                ad = fabs(d);
                r = dist;
                if (ad >= 100.0) {
                    dst->ob[1] = src->ob[1];
                } else if (((d < 34.0) & (d >= 0.0) && dst->ob[2] > 0.0) || ((d > -34.0) & (d <= 0.0) && dst->ob[2] <= 0.0)) {
                    x = src->ob[0] / r;
                    z = src->ob[2] / r;
                    dst->ob[0] = x * wave->radius;
                    dst->ob[1] = src->ob[1] + wave->height;
                    dst->ob[2] = z * wave->radius;
                    dst->cn[0] = src->cn[0];
                    dst->cn[1] = src->cn[1];
                    dst->cn[2] = src->cn[2];
                    dst->cn[3] = 0xFF;
                } else {
                    t = 1.0 - ad / 100.0;
                    t = t * t;
                    dst->ob[1] = src->ob[1] + wave->height * t;
                    dst->cn[0] = (s32)((f32)src->cn[0] * (t * 0.5 + 0.5));
                    dst->cn[1] = (s32)((f32)src->cn[1] * (t * 0.5 + 0.5));
                    dst->cn[2] = (s32)((f32)src->cn[2] * (t * 0.5 + 0.5));
                    dst->cn[3] = (u32)(t * 112.0 + 144.0);
                }
                if (save.ob[1] > dst->ob[1]) {
                    *dst = save;
                }
            }
        }
    }
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 1, osVirtualToPhysical(hmf->vtxbuf[D_800D2008_main]));
    gSPDisplayList(gfx++, tidalToss_WaterDl);
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxp = gfx;
}

// Start a wave; its size depends on the jump height.
void tidalToss_WaveStart(f32 power) {
    TidalTossWave *wave = tidalToss_Waves;
    s32 i;

    for (i = 0; i < 8; i++, wave++) {
        if (wave->type == 0) {
            wave->radius = 0;
            if (power <= 150.0) {
                HuAudFXPlay(0x343);
                wave->type = 1;
                wave->speed = 20.0f;
                wave->height = 60.0f;
                wave->push = 16.0f;
            } else if (power <= 250.0) {
                HuAudFXPlay(0x346);
                wave->type = 2;
                wave->speed = 20.0f;
                wave->height = 120.0f;
                wave->push = 20.0f;
            } else {
                HuAudFXPlay(0x345);
                wave->type = 3;
                wave->speed = 26.0f;
                wave->height = 240.0f;
                wave->push = 30.0f;
            }
            return;
        }
    }
}

// Create the four player objects.
void tidalToss_PlayerCreateAll(void) {
    s32 i;

    MgPhysicsInit();
    D_800EC280_minigame = 0;
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 15, 50, -1, tidalToss_PlayerInit);
    }
}

typedef struct TidalTossSetupSub {
    /* 0x00 */ f32 startX;
    /* 0x04 */ f32 startY;
    /* 0x08 */ f32 startZ;
    /* 0x0C */ char unkC[0x10];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ char unk20[4];
    /* 0x24 */ s32 voice;
    /* 0x28 */ char unk28[3];
    /* 0x2B */ u8 playerNo;
    /* 0x2C */ s8 chr;
    /* 0x2D */ u8 group;
    /* 0x2E */ u8 level;
    /* 0x2F */ u8 result;
    /* 0x30 */ s8 isCpu;
    /* 0x31 */ char unk31[0x33];
} TidalTossSetupSub; // sizeof 0x64
typedef struct TidalTossSetupWork {
    /* 0x000 */ char unk000[0x38];
    /* 0x038 */ f32 unk038;
    /* 0x03C */ f32 unk3C;
    /* 0x040 */ char unk040[0x10];
    /* 0x050 */ u16 unk50;
    /* 0x052 */ char unk052[7];
    /* 0x059 */ u8 unk59;
    /* 0x05A */ char unk05A[0x52];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ char unk0B0[0x3C];
    /* 0x0EC */ s32 unkEC;
    /* 0x0F0 */ char unk0F0[0x68];
    /* 0x158 */ TidalTossSetupSub *unk158;
} TidalTossSetupWork;
extern u8 tidalToss_PlayerOrder[][2];
extern u8 tidalToss_InitNo;
extern u8 tidalToss_RingNo;
extern Vec tidalToss_StartPos[];
extern f32 tidalToss_StartRot[];
extern s32 D_800A178C_main[][6];
void MgPlayerHitFlagSet(omObjData *, s32, s32);
void MgPlayerMotionRegister(omObjData *, s32, s32, s32, s32);
void tidalToss_RingPlayerMain(omObjData *obj);
void tidalToss_SoloPlayerMain(omObjData *obj);

// Load one player's model and motions and place it.
void tidalToss_PlayerInit(omObjData *obj) {
    TidalTossSetupWork *work;
    TidalTossSetupSub *sub;
    u8 player;
    s8 chr;
    u32 mdl;
    s32 i;
    s16 attr;
    s32 m2;
    u8 n;

    player = tidalToss_PlayerOrder[tidalToss_InitNo][0];
    chr = GwPlayer[player].chr;
    mdl = D_800A178C_main[chr][0];
    m2 = D_800A178C_main[chr][1];
    attr = 0x2D9;
    MgPlayerCreate(obj, mdl, m2, player, 0x2D9, 0x2D9);
    work = obj->data;
    work->unk50 &= ~1;
    work->unkEC = 0;
    n = tidalToss_InitNo;
    obj->trans.x = tidalToss_StartPos[n].x;
    obj->trans.y = tidalToss_StartPos[n].y;
    obj->trans.z = tidalToss_StartPos[n].z;
    work->unk3C = tidalToss_StartRot[n];
    obj->scale.x = obj->scale.y = obj->scale.z = work->unkAC;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    work->unk158 = HuMemAllocTag(sizeof(TidalTossSetupSub), 0x7918);
    memset(work->unk158, 0, sizeof(TidalTossSetupSub));
    sub = work->unk158;
    sub->playerNo = player;
    sub->group = GwPlayer[tidalToss_InitNo].group;
    sub->chr = chr;
    sub->isCpu = GwPlayer[player].stat & 1;
    sub->level = GwPlayer[player].cpu_difficulty;
    sub->result = 0;
    sub->unk1C = 11.0f;
    sub->startX = obj->trans.x;
    sub->startY = obj->trans.y;
    sub->startZ = obj->trans.z;
    if (sub->group != 0) {
        n = tidalToss_RingNo;
        obj->trans.x = tidalToss_StartPos[n + 1].x;
        obj->trans.y = tidalToss_StartPos[n + 1].y;
        obj->trans.z = tidalToss_StartPos[n + 1].z;
        work->unk3C = tidalToss_StartRot[n + 1];
        MgPlayerHitFlagSet(obj, 0, 2);
        MgPlayerHitFlagSet(obj, 1, 1);
        MgPlayerHitFlagSet(obj, 2, 1);
        work->unk50 |= 0x8000;
        obj->func = tidalToss_RingPlayerMain;
        tidalToss_RingNo++;
    } else {
        obj->trans.x = tidalToss_StartPos[0].x;
        obj->trans.y = tidalToss_StartPos[0].y;
        obj->trans.z = tidalToss_StartPos[0].z;
        work->unk3C = tidalToss_StartRot[0];
        MgPlayerHitFlagSet(obj, 0, 1);
        MgPlayerHitFlagSet(obj, 1, 2);
        MgPlayerHitFlagSet(obj, 2, 1);
        obj->model[9] = ModelRead3(0x2B0005, (u16)attr);
        Hu3DModelPosSet(obj->model[9], obj->trans.x, obj->trans.y, obj->trans.z + 20.0);
        tidalToss_SoloPlayerNo = work->unk59;
        obj->func = tidalToss_SoloPlayerMain;
    }
    attr = 0x2DD;
    if (sub->group != 0) {
        for (i = 9; i < 12; i++) {
            obj->model[i] = ModelRead3(0x320003, (u16)attr);
            Hu3DMotionSpeedSet(obj->model[i], 0.5f);
            Hu3DModelScaleSet(obj->model[i], 1.0f, 1.0f, 1.0f);
        }
    }
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0x13);
    if (sub->group != 0) {
        MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
        MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 1), 1, 0);
        MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 0, 0);
        MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
        MgPlayerMotionRegisterData(obj, 9, HuCharDataIdGet(chr, 7), 1, 0x27);
        MgPlayerMotionRegisterData(obj, 0xA, HuCharDataIdGet(chr, 0x11), 1, 0x27);
        MgPlayerMotionRegister(obj, 0x21, HuCharDataIdGet(chr, 0x23), 2, 0);
        MgPlayerMotionRegisterData(obj, 0x22, HuCharDataIdGet(chr, 0x24), 2, 0);
        sub->voice = mdl | 0x2F;
        MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
        MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x78);
    } else {
        MgPlayerMotionRegisterData(obj, 8, HuCharDataIdGet(chr, 6), 1, 0x1D);
        MgPlayerMotionRegisterData(obj, 0x12, HuCharDataIdGet(chr, 0xF), 2, 0);
        switch (mdl >> 16) {
            case 2:
                sub->voice = mdl | 0x30;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x30), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x38), 1, 0x64);
                break;
            case 3:
                sub->voice = mdl | 0x30;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x30), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x38), 1, 0x64);
                break;
            case 7:
                sub->voice = mdl | 0x30;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x30), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x78);
                break;
            case 5:
                sub->voice = mdl | 0x2F;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x38), 1, 0x64);
                break;
            case 6:
                sub->voice = mdl | 0x2F;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x38), 1, 0x64);
                break;
            case 9:
                sub->voice = mdl | 0x2F;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x38), 1, 0x64);
                break;
            default:
                sub->voice = mdl | 0x2F;
                MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x2F), 1, 0x78);
                MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x36), 1, 0x78);
                break;
        }
    }
    MgPlayerMotionSet(obj, 0);
    tidalToss_InitNo++;
}

void MgPlayerFallSpeedSet(omObjData *obj, f32 value);
void MgPlayerRadiusSet(omObjData *obj, f32 value);
void MgPlayerHeightSet(omObjData *obj, f32 value);
void MgPlayerPunchReachSet(omObjData *obj, f32 value);

// Allocate and set up one player's work data.
void tidalToss_PlayerWorkInit(omObjData *obj, u32 file, s32 index, u16 player, u16 attr) {
    TidalTossPlayerWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(TidalTossPlayerWork), 0x7918);
    memset(obj->data, 0, sizeof(TidalTossPlayerWork));
    work = obj->data;
    work->trail = HuMemAllocTag(obj->mtncnt * sizeof(TidalTossTrail), 0x7918);
    memset(work->trail, 0, obj->mtncnt * sizeof(TidalTossTrail));
    obj->model[0] = ModelRead3(file | index, attr);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->trail[i].unk00 = work->trail[i].unk02 = 0;
    }
    work->pad = GwPlayer[player].pad;
    work->unk052 = 0;
    work->unk0B4 = 1.0f;
    work->unk0D0 = 0xFFFF;
    work->unk04C = 0.5f;
    work->unk0CC = 1.0f;
    work->unk0A0 = work->unk09C = work->unk0A4 = 0.0f;
    work->player = player;
    work->angle = atan2df(-obj->trans.x, -obj->trans.z);
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    switch (file >> 16) {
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

typedef struct TidalTossAi {
    /* 0x00 */ char unk00[0xC];
    /* 0x0C */ Vec pos;
    /* 0x18 */ char unk18[8];
    /* 0x20 */ f32 power;
    /* 0x24 */ s32 voice;
    /* 0x28 */ u16 prevInput;
    /* 0x2A */ u8 thrown;    // the pound has already made its wave
    /* 0x2B */ char unk2B[3];
    /* 0x2E */ u8 level;
    /* 0x2F */ u8 result;
    /* 0x30 */ u8 isCpu;
    /* 0x31 */ char unk31;
    /* 0x32 */ u16 state;    // computer player's step
    /* 0x34 */ u16 jumpTarget; // height at which a computer middle player pounds
    /* 0x36 */ u16 smallJumps; // small jumps left before the next high one
    /* 0x38 */ u16 unk38;    // set, never read
    /* 0x3A */ char unk3A[0xA];
    /* 0x44 */ f32 bob;
} TidalTossAi;
s32 MgPlayerStateGet(omObjData *);
void MgPlayerMain(omObjData *);
void CharVoicePlay(s32);
u16 tidalToss_ComSoloInput(omObjData *obj);

// Per-frame update of the middle player.
void tidalToss_SoloPlayerMain(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work = obj->data;
    TidalTossAi *ai = (TidalTossAi *)work->unk158;
    u8 pad = work->unk57;
    u16 input;
    f32 y;

    switch (tidalToss_State) {
        case 0:
            ai->bob = 0.0f;
            ai->smallJumps = (s32)((f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 12.0);
            ai->unk38 = 0;
            break;
        case 2:
            if (ai->isCpu != 0) {
                D_800D20A1_main[pad] = 0;
                D_800CBB6E_main[pad] = 0;
                D_800D5558_main[pad] = 0;
                D_800CDA7C_main[pad] = 0;
                tidalToss_ComSoloInput(obj);
            }
            break;
        case 3:
        case 4:
            D_800CBB6E_main[pad] = 0;
            D_800D20A1_main[pad] = -64;
            D_800D5558_main[pad] = 0;
            D_800CDA7C_main[pad] = 0;
            break;
        case 5:
            if (ai->result == 1) {
                MgPlayerMotionSet(obj, 13);
                CharVoicePlay(ai->voice);
                GwPlayer[work->unk59].bonusCoin += 10;
                ai->result++;
            } else if (ai->result == 0) {
                MgPlayerMotionSet(obj, 14);
                ai->result--;
            }
            break;
        case 7:
            return;
        case 6:
            if (work != NULL) {
                HuMemFree((void *)work->unk158);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
    }
    input = MgPlayerStateGet(obj);
    ai->pos.x = obj->trans.x;
    ai->pos.y = obj->trans.y;
    ai->pos.z = obj->trans.z;
    if (input & 0x20) {
        D_800D20A1_main[pad] = 0;
        D_800CBB6E_main[pad] = 0;
    }
    MgPlayerMain(obj);
    Hu3DModelAttrChange(obj->model[1], 4, 4);
    if (input & 0x200) {
        if ((work->unk50 & 0x80) && ai->thrown == 0) {
            tidalToss_WaveStart(ai->power);
            ai->thrown++;
        }
        if (!(ai->prevInput & 0x200)) {
            ai->power = obj->trans.y - 20.0;
            ai->thrown = 0;
        }
    } else if ((ai->prevInput & 0x20) && !(input & 0x20)) {
        tidalToss_WaveStart(100.0f);
        ai->power = 100.0f;
    }
    ai->bob += 4.0;
    if (ai->bob >= 360.0) {
        ai->bob -= 360.0;
    }
    if (ai->power > 20.0 && ai->thrown != 0) {
        y = 20.0 - ai->power * 0.075;
        ai->power *= 0.8;
    } else {
        y = 20.0 - sindf(ai->bob) * 5.0;
    }
    Hu3DModelPosSet(obj->model[9], 0.0f, y, 0.0f);
    if (!(input & 0x220)) {
        obj->trans.y = y;
    }
    obj->trans.x = obj->trans.z = 0.0f;
    ai->prevInput = input;
}

// Start the first free effect model of a player.
void tidalToss_EffectStart(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 9; i < 12; i++) {
        if (HmfModelData[obj->model[i]].unk18 & 4) {
            MgPlayerEffectPlay(obj, i, x, y, z, 0, 0);
            break;
        }
    }
}

void MgPlayerSePlay(TidalTossPlayerWork *, s32);
void MgPlayerMotionForce(omObjData *, s32);
u16 tidalToss_ComRingInput(omObjData *, f32);
s32 fmod();
f32 tidalToss_DistGet(Vec *a, Vec *b);
f32 tidalToss_AngleGet(f32 x, f32 z);

// Per-frame update of a player on the ring.
void tidalToss_RingPlayerMain(omObjData *obj) {
    TidalTossPlayerWork *work;
    TidalTossSub *sub;
    TidalTossWave *wave;
    TidalTossPlayerWork *otherWork;
    omObjData *other;
    u8 player;
    u16 btn;
    f64 dist;
    f64 r;
    f32 angle;
    f32 rot;
    s32 i;
    s16 model;

    work = obj->data;
    sub = work->unk158;
    player = work->pad;
    btn = MgPlayerStateGet(obj);
    sub->prevX = obj->trans.x;
    sub->prevY = obj->trans.y;
    sub->prevZ = obj->trans.z;
    dist = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    switch (tidalToss_State) {
        case 0:
            sub->result = 1;
            sub->knockedOut = 0;
            sub->unk44 = 0;
            sub->unk4C = (s32)((f32)(s32)tidalToss_Rand() * 1.52587890625e-05 * 10.0);
            break;
        case 1:
            break;
        case 2:
            if (sub->isCpu != 0) {
                D_800D20A1_main[player] = 0;
                D_800CBB6E_main[player] = 0;
                D_800D5558_main[player] = 0;
                D_800CDA7C_main[player] = 0;
                tidalToss_ComRingInput(obj, dist);
            }
            if (work->hitTimer == 0) {
                for (wave = tidalToss_Waves, i = 0; i < 8; i++, wave++) {
                    if (wave->type == 0) {
                        continue;
                    }
                    if (!(fabsf(wave->radius - dist) <= wave->speed * 0.75)) {
                        continue;
                    }
                    if (!(obj->trans.y < wave->height)) {
                        continue;
                    }
                    angle = tidalToss_AngleGet(obj->trans.x, obj->trans.z);
                    if (angle > 180.0) {
                        angle -= 360.0f;
                    }
                    rot = work->angle;
                    if (rot > 180.0) {
                        rot -= 360.0f;
                    }
                    if (fabs(rot - angle) < 90.0) {
                        MgPlayerMotionSet(obj, 10);
                        work->angle = angle;
                        work->speed = wave->push;
                        btn |= 0x800;
                    } else {
                        MgPlayerMotionSet(obj, 9);
                        work->angle = angle + 180.0;
                        work->speed = -wave->push;
                        btn |= 0x400;
                    }
                    work->gravity = -0.735f;
                    work->hitTimer = 94;
                    MgPlayerSePlay(work, 8);
                    switch (wave->type) {
                        case 1:
                            omVibrate(work->player, 2, 3, 10);
                            break;
                        case 2:
                            omVibrate(work->player, 10, 0, 10);
                            break;
                        case 3:
                            omVibrate(work->player, 2, 2, 20);
                            break;
                    }
                }
            }
            if (obj->trans.y <= 0.0) {
                obj->trans.x += obj->trans.x * 0.5 / dist;
                obj->trans.z += obj->trans.z * 0.5 / dist;
            }
            break;
        case 3:
            if (work->hitTimer != 0) {
                work->hitTimer = 1;
            }
        case 4:
            D_800CBB6E_main[player] = 0;
            D_800D20A1_main[player] = -48;
            D_800D5558_main[player] = 0;
            D_800CDA7C_main[player] = 0;
            break;
        case 5:
            D_800CBB6E_main[player] = 0;
            D_800D20A1_main[player] = -48;
            D_800D5558_main[player] = 0;
            D_800CDA7C_main[player] = 0;
            angle = fmod((f64)work->angle, 360.0);
            if ((angle > 8.0 && angle < 352.0) || (angle < -8.0 && angle > -352.0)) {
                break;
            }
            if (sub->result == 1) {
                if (sub->knockedOut == 0) {
                    MgPlayerMotionForce(obj, 13);
                    CharVoicePlay(sub->voice);
                }
                GwPlayer[work->player].bonusCoin += 10;
                sub->result++;
            } else if (sub->result == 0) {
                sub->result--;
            }
            break;
        case 6:
            if (work != NULL) {
                HuMemFree(work->unk158);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case 7:
            return;
    }
    D_800CBB6E_main[player] = (f32)D_800CBB6E_main[player] * 0.325;
    D_800D20A1_main[player] = (f32)D_800D20A1_main[player] * 0.325;
    MgPlayerMain(obj);
    if (dist <= 190.0) {
        obj->trans.x = obj->trans.x / dist * 190.0;
        obj->trans.z = obj->trans.z / dist * 190.0;
    }
    if ((btn & 0xC00) && sub->knockedOut == 0) {
        if (690.0 - work->radius <= dist && tidalToss_State == 2) {
            if (btn & 0x400) {
                work->speed = -24.0f;
            } else {
                work->speed = 24.0f;
            }
            MgPlayerHitFlagSet(obj, 0, 1);
            MgPlayerHitFlagSet(obj, 2, 2);
            work->gravity = -1.0289999f;
            sub->knockedOut = 1;
            sub->result = 0;
            HuAudFXPlayPlayer(0x344, work->player);
            HuAudFXPlayPlayer(sub->chr + 0x287, work->player);
        }
    } else {
        if (work->speed > 4.0) {
            work->speed = 4.0f;
        }
        if (btn & 0x20) {
            if (!(sub->prevInput & 0x20)) {
                sub->heldSpeed = work->speed;
            }
            work->speed = sub->heldSpeed;
        } else if (sub->prevInput & 0x20) {
            if (dist <= 590.0) {
                tidalToss_EffectStart(obj, obj->trans.x, 60.0f, obj->trans.z + 50.0);
            }
        }
    }
    if (sub->knockedOut != 0) {
        if (work->speed > 0.0f) {
            work->speed = 20.0f;
        } else {
            work->speed = -20.0f;
        }
    } else if (690.0 - work->radius <= dist) {
        obj->trans.x = (690.0 - work->radius) * (obj->trans.x / dist);
        obj->trans.z = (690.0 - work->radius) * (obj->trans.z / dist);
    }
    for (i = 0; i < 4; i++) {
        other = D_800EC598_minigame[i];
        if (obj == other) {
            continue;
        }
        otherWork = other->data;
        if (otherWork->unk158->group == 0) {
            continue;
        }
        if (fabs(obj->trans.y - other->trans.y) > 30.0) {
            continue;
        }
        dist = tidalToss_DistGet(&obj->trans, &other->trans);
        r = work->radius + otherWork->radius;
        if (r < dist) {
            continue;
        }
        if (work->speed <= otherWork->speed) {
            angle = tidalToss_AngleGet(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            other->trans.x = obj->trans.x + r * sindf(angle);
            other->trans.z = obj->trans.z + r * cosdf(angle);
        } else {
            angle = tidalToss_AngleGet(obj->trans.x - other->trans.x, obj->trans.z - other->trans.z);
            obj->trans.x = other->trans.x + r * sindf(angle);
            obj->trans.z = other->trans.z + r * cosdf(angle);
        }
    }
    sub->prevInput = btn;
    for (i = 9; i < 12; i++) {
        model = obj->model[i];
        if (D_800CCF58_main[HmfModelData[model].unk02].unk02 <= HmfModelData[model].unk40) {
            Hu3DModelAttrChange(model, 4, 4);
        }
    }
}

void tidalToss_PlayerPtrsGet(omObjData *obj, func_800E1BA8_minigame_ObjData **workOut, TidalTossAi **aiOut);

// Computer input for the middle player. The return value is never set and not used.
// state: 0 choose, 1 and 2 small jump, 3 to 5 high jump and pound.
u16 tidalToss_ComSoloInput(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *work;
    TidalTossAi *ai;
    s16 pad;
    s32 input;
    u16 btn;

    tidalToss_PlayerPtrsGet(obj, &work, &ai);
    pad = work->unk57;
    input = MgPlayerStateGet(obj);
    switch (ai->state) {
        case 1:
            if (ai->level == 0) {
                D_800CDA7C_main[pad] |= 0x8000;
            }
            if (!(input & 0x20)) {
                D_800D5558_main[pad] |= 0x8000;
            } else {
                ai->state++;
            }
            break;
        case 2:
            if (ai->level == 0) {
                D_800CDA7C_main[pad] |= 0x8000;
            }
            if (!(input & 0x20)) {
                ai->state = 0;
            }
            break;
        case 3:
            if (input & 2) {
                D_800D5558_main[pad] |= 0x8000;
                ai->state++;
            }
            break;
        case 4:
            D_800CDA7C_main[pad] |= 0x8000;
            if ((f32)ai->jumpTarget <= obj->trans.y - 20.0) {
                D_800D5558_main[pad] |= 0x2000;
                ai->state++;
            }
            break;
        case 5:
            if (input & 2) {
                ai->state = 0;
            }
            break;
    }
    if (ai->state == 0 && (s32)tidalToss_Rand() % (6 - ai->level) == 0) {
        ai->unk38 = 5;
        if ((s32)tidalToss_Rand() % (ai->level + 3) == 0 || ai->smallJumps == 0) {
            ai->state = 3;
            ai->jumpTarget = (s32)((f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 10.0) * 10 + 170;
            ai->smallJumps = (s32)((f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 8.0) + 8;
        } else {
            ai->state = 1;
            ai->jumpTarget = 400;
            ai->smallJumps--;
        }
    }
    return btn;
}

// Computer input for a ring player: jump when a wave gets close (higher difficulty reacts
// more often) and walk back toward the float. The return value is never set and not used.
u16 tidalToss_ComRingInput(omObjData *obj, f32 dist) {
    func_800E1BA8_minigame_ObjData *data;
    TidalTossAi *ai;
    TidalTossWave *wave;
    s32 input;
    s32 i;
    u16 btn;
    s16 pad;
    f64 diff;

    tidalToss_PlayerPtrsGet(obj, &data, &ai);
    pad = (s8)(u8)data->unk57;
    input = MgPlayerStateGet(obj);
    for (wave = tidalToss_Waves, i = 0; i < 8; i++, wave++) {
        if (wave->type == 0) {
            continue;
        }
        diff = wave->radius - dist;
        if (!(fabsf(wave->radius - dist) <= (f32)(wave->speed + (7.25 - (f32)wave->type + (f32)ai->level * 0.25) * 20.0))) {
            continue;
        }
        if (!(diff <= 0.0)) {
            continue;
        }
        if ((s32)((f32)(s32)tidalToss_Rand() * (1.0 / 65536.0) * 100.0) >= ai->level * 10 + 45) {
            continue;
        }
        D_800D5558_main[pad] |= 0x8000;
        switch (ai->level) {
            case 0:
            case 1:
                ai->state = 10;
                break;
            case 2:
                if (wave->type != 1) {
                    ai->state = 10;
                } else {
                    ai->state = 0;
                }
                break;
            case 3:
                if (wave->type == 3) {
                    ai->state = 10;
                } else {
                    ai->state = 0;
                }
                break;
        }
        break;
    }
    if (ai->state != 0) {
        ai->state--;
        D_800CDA7C_main[pad] |= 0x8000;
    }
    if (dist > 240.0 && !(input & 0x20)) {
        s32 unused[2];

        D_800CBB6E_main[pad] = (ai->level * 4.0 + 53.0) * -obj->trans.x / dist;
        D_800D20A1_main[pad] = (ai->level * 4.0 + 53.0) * obj->trans.z / dist;
    }
    return btn;
}

// Return the work pointers of a player.
void tidalToss_PlayerPtrsGet(omObjData *obj, func_800E1BA8_minigame_ObjData **workOut, TidalTossAi **aiOut) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    *workOut = work;
    *aiOut = (TidalTossAi *)work->unk158;
}

// Random number.
u32 tidalToss_Rand(void) {
    u32 temp_v0;

    tidalToss_RandSeed = (tidalToss_RandSeed * 0x41C64E6D) + 0x3039;
    temp_v0 = (rand8() & 0xFF) + tidalToss_RandSeed;
    tidalToss_RandSeed = temp_v0;
    return temp_v0 >> 0x10;
}

// Distance between two points.
f32 tidalToss_DistGet(Vec *a, Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

// Angle of a direction, 0 to 360.
f32 tidalToss_AngleGet(f32 x, f32 z) {
    f32 full = 360.0f;
    f32 angle = atan2df(x, z);

    if (angle < 0.0f) {
        angle += full;
    } else if (angle >= full) {
        angle -= full;
    }
    return angle;
}

// Load a sprite file.
s16 tidalToss_SprLoad(s32 file) {
    s16 sprite;
    void *data;

    data = DataRead(file);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite;
}

// Create a sprite group.
s16 tidalToss_SprGrpCreate(s16 sprite, s16 count) {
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

// Get an image of a sprite.
HuSprite_Unk84_Unk00_Struct *tidalToss_SprImageGet(s16 sprite, s16 index) {
    return &HuSprResGet(sprite)->unk00[index];
}
