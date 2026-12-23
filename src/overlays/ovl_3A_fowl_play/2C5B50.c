#include "common.h"
#include "overlays/minigame.h"
#include "fowlPlay.h"
void guLookAtF(f32 (*)[4], f32, f32, f32, f32, f32, f32, f32, f32, f32);

s16 MgPlayerStateGet(omObjData *);
f32 sindf(f32);
f32 cosdf(f32);
double fabs(double);
extern s8 D_800CBB6E_main[];
extern s8 D_800D20A1_main[];
extern u16 D_800D5558_main[4];
void fowlPlay_PlayerWorkGet(omObjData *arg0, func_800E1BA8_minigame_ObjData **arg1, s32 *arg2);

void HuGfxLoadBlock4b(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void HuGfxLoadTile(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

extern s32 fowlPlay_TexelShift[];
extern s16 fowlPlay_TexLineMax[];
extern s16 fowlPlay_TexLineExact[];
void fowlPlay_BillboardTileLoad(Gfx **, FowlPlayImage *, u8, u8, u16, u16, u16, u16, u16, u16, u16, u16, u16, s32);
void *memcpy(void *, const void *, unsigned int);

extern s32 fowlPlay_CluckWait;
extern s16 fowlPlay_Timer;
u32 fowlPlay_RandomGet(void);
f32 fowlPlay_DistanceXZ(Vec *a, Vec *b);
f32 fowlPlay_WallSlide(Vec *, f32, f32);
u8 fowlPlay_WallCrossCheck(Vec *, Vec *, f32);
void fowlPlay_WallPush(omObjData *, f32);
s32 fowlPlay_BillboardAttrGet(s16);
void fowlPlay_BillboardPosSet(s16 id, f32 x, f32 y, f32 z);
void fowlPlay_BillboardRotSet(s16 id, f32 x, f32 y, f32 z);
void fowlPlay_BillboardAttrSet(s16 id, s32 flag);
void fowlPlay_BillboardAttrReset(s16 id, s32 flag);
void fowlPlay_BillboardFrameSet(s16 id, s32 value);
void fowlPlay_BillboardColorSet(s16 id, s32 r, s32 g, s32 b, u16 a);
void fowlPlay_HookPosGet(s16, char *, s32, Vec *);
void Hu3DModelHookSet(s16, s16, char *);
void HuAudFXPanSet(s16, s16);

extern u32 fowlPlay_RandomSeed;

extern s32 fowlPlay_BillboardMax;
extern void *fowlPlay_DrawBuffer[6];
extern FowlPlayBillboard *fowlPlay_Billboard;
void fowlPlay_BillboardKill(s16);

s32 fowlPlay_BillboardDLBuild(FowlPlayBillboard *);

void fowlPlay_MainInit(omObjData *);
void MgStageObjSet(u8);
extern s16 fowlPlay_Step;

f32 fowlPlay_Atan2Deg(f32, f32);

extern s16 fowlPlay_FootprintSprite;
extern omObjData *fowlPlay_Obj[];
void fowlPlay_ChickenInit(omObjData *);
s16 fowlPlay_SpriteDataLoad(s32);

extern void *D_800C9530_main[];

void MgPlayerEffectPlay(omObjData *, u8, f32, f32, f32, s32, s32);

void MgPhysicsInit(void);
extern u16 D_800EC280_minigame;
extern omObjData *D_800EC598_minigame[];
void fowlPlay_PlayerInit(omObjData *);

extern u8 D_800EBEB0_minigame[];
extern MgFlowData fowlPlay_FlowData;
void omCameraViewAddMulti(s32);
extern s16 fowlPlay_ChickenCount;
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void fowlPlay_CamerasCreate(omObjData *);

void MgFloorSlowdownSet(omObjData *, f32);
void MgFloorGripSet(omObjData *, f32);
void MgFloorTiltScaleSet(omObjData *, f32);
void MgObjCircleInSet(omObjData *, f32, f32);
void HuSprTexScaleSet(s16 group, s16 member, f32 scaleX, f32 scaleY);
void HuSprTexMaskSet(s16 group, s16 member, u16 arg2, u16 arg3);
s16 fowlPlay_SpriteGroupMake(s16 sprite, s16 count);
void fowlPlay_MainUpdate(void);
extern s16 fowlPlay_BackSprite[2];
extern s16 fowlPlay_BackGroup[];

// Set up objects, the two views and the game.
void fowlPlay_Init(void) {
    omObjData *obj;

    Hu3DAnimInit(1);
    Hu3DGridHitListInit(D_800EBEB0_minigame, 0x40);
    omInitObjMan(0x14, 0);
    omSysObjInit();
    HmfLightColorSet(0, 0xFF, 0xFF, 0xFF);
    HmfLightColorSet(1, 0xFF, 0xFF, 0xFF);
    HmfLightDirSet(1, -56.0f, 50.0f, 56.0f);
    obj = omAddObj(0x7FDA, 0, 0, -1, omOutViewMulti);
    omSetStatBit(obj, 0xA0);
    obj->work[0] = 2;
    omCameraInit(2);
    omCameraViewAddMulti(2);
    ScissorSet(0, 0.0f, 0.0f, 160.0f, 240.0f);
    ViewportSet(0, 640.0f, 480.0f, 511.0f, 320.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(0, 45.0f, 80.0f, 8000.0f);
    ScissorSet(1, 160.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(1, 640.0f, 480.0f, 511.0f, 960.0f, 480.0f, 511.0f);
    Hu3DCamSetPerspective(1, 45.0f, 80.0f, 8000.0f);
    func_800E1804_minigame();
    fowlPlay_CamerasCreate(obj);
    fowlPlay_BillboardInit(0x80);
    fowlPlay_MainCreate();
    memset(&fowlPlay_FlowData, 0, 0x28);
    fowlPlay_FlowData.type = 4;
    MgFlowInit(&fowlPlay_FlowData);
    fowlPlay_PlayersCreate();
    fowlPlay_ChickenCount = 0;
    fowlPlay_ChickenCreate();
    Hu3DBGColorSet(0, 0, 0);
    WipeCreateIn(0xFF, 0x10);
}

typedef struct FowlPlayCamera {
    /* 0x00 */ u8 index;
    /* 0x01 */ u8 unk01;
    /* 0x04 */ f32 zoom;
    /* 0x08 */ f32 speed;
    /* 0x0C */ Vec center;
    /* 0x18 */ Vec rot;
    /* 0x24 */ omObjData *obj;
} FowlPlayCamera; // sizeof 0x28
extern f32 fowlPlay_FovTan;
extern f32 fowlPlay_ViewMtx[4][4];
extern f32 fowlPlay_ViewMtxInv[4][4];
void fowlPlay_CameraUpdate(omObjData *);
void fowlPlay_MtxInvert(f32 (*)[4], f32 (*)[4]);

// Set up the two cameras.
void fowlPlay_CamerasCreate(omObjData *obj) {
    HuCamera *camera;
    omObjData *camObj;
    FowlPlayCamera *work;
    s32 i;

    CZoom = 1000.0f;
    CRot.x = -15.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 160.0f;
    Center.z = 0.0f;
    omOutView(obj);
    camera = gCameraList;
    fowlPlay_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(fowlPlay_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(fowlPlay_ViewMtxInv, &camera->mtxs[0].lookAtMtx);
    fowlPlay_MtxInvert(fowlPlay_ViewMtxInv, fowlPlay_ViewMtxInv);
    for (i = 0; i < 2; i++) {
        camObj = omAddObj(6, 1, 0, -1, fowlPlay_CameraUpdate);
        fowlPlay_Obj[i + 1] = camObj;
        work = HuMemAllocTag(sizeof(FowlPlayCamera), 0x7918);
        camObj->data = work;
        memset(work, 0, sizeof(FowlPlayCamera));
        work->index = i;
        work->speed = 0.0f;
        work->unk01 = 2;
        work->center.x = CenterM[i].x = Center.x;
        work->center.y = CenterM[i].y = Center.y;
        work->center.z = CenterM[i].z = Center.z;
        work->rot.x = CRotM[i].x = CRot.x;
        work->rot.y = CRotM[i].y = 90.0 - i * 180.0;
        work->rot.z = CRotM[i].z = CRot.z;
        work->zoom = CZoomM[i] = CZoom;
    }
}

// Turn a camera to follow its player.
void fowlPlay_CameraUpdate(omObjData *obj) {
    s32 unused[20];
    func_800E1BA8_minigame_ObjData *data;
    s32 view;
    FowlPlayCamera *work;
    HuCamera *camera;
    f32 angle;
    f32 diff;
    u8 no;

    if (fowlPlay_Step >= 8) {
        if (obj->data != NULL) {
            HuMemFree(obj->data);
            obj->data = NULL;
        }
        return;
    }
    work = obj->data;
    if (work->obj == NULL) {
        return;
    }
    fowlPlay_PlayerWorkGet(work->obj, &data, &view);
    angle = data->unk3C;
    no = work->index;
    camera = &gCameraList[no];
    if (((FowlPlayComView *)view)->result != 0) {
        work->speed = 0.25f;
        work->rot.y = angle;
    } else if (*(f32 *)&data->unk40 >= 0.1) {
        if (work->speed < 20.0) {
            work->speed += 0.25;
        }
        work->rot.y = fowlPlay_Atan2Deg(camera->pos.x - work->obj->trans.x, camera->pos.z - work->obj->trans.z);
        work->unk01 = 5;
    } else if (--work->unk01 == 0) {
        work->speed = 0.25f;
        work->rot.y = angle + 180.0;
    }
    while (work->rot.y < 0.0) {
        work->rot.y += 360.0;
    }
    while (work->rot.y > 360.0) {
        work->rot.y -= 360.0;
    }
    CZoomM[no] = work->zoom;
    CRotM[no].x = work->rot.x;
    diff = CRotM[no].y - work->rot.y;
    while (diff < -180.0) {
        diff += 360.0;
    }
    while (diff > 180.0) {
        diff -= 360.0;
    }
    if (((FowlPlayComView *)view)->result != 0) {
        if (fabs(diff) < 5.0) {
            work->speed = 0.5f;
        } else {
            work->speed = fabs(diff) * 0.1;
        }
    } else if (*(f32 *)&data->unk40 <= 0.1) {
        if (fabs(diff) < 5.0) {
            work->speed = 0.25f;
        } else {
            work->speed = fabs(diff) * 0.05;
        }
    }
    if (diff > work->speed) {
        CRotM[no].y -= work->speed;
    } else if (diff < -work->speed) {
        CRotM[no].y += work->speed;
    } else {
        CRotM[no].y = work->rot.y;
    }
    while (CRotM[no].y < 0.0) {
        CRotM[no].y += 360.0;
    }
    while (CRotM[no].y > 360.0) {
        CRotM[no].y -= 360.0;
    }
    work->center.x = work->obj->trans.x - sindf(CRotM[no].y) * 200.0;
    work->center.z = work->obj->trans.z - cosdf(CRotM[no].y) * 200.0;
    CenterM[no].x = work->center.x;
    CenterM[no].z = work->center.z;
}

// Multiply a vector by the rotation part of a matrix.
void fowlPlay_MtxVecApply(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Invert a view matrix.
void fowlPlay_MtxInvert(HuMtx4F src, HuMtx4F dst) {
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
        fowlPlay_MtxVecApply(dst, -m[3][0], -m[3][1], -m[3][2], (Vec *)dst[3]);
    }
}

void func_8007DFE0_main(f32 mf[4][4], f32 x, f32 y, f32 z);

// Screen position of a world position.
void fowlPlay_ScreenPosGet(Vec *pos, Vec *out) {
    f32 mf[4][4];
    f32 z;

    func_8007DFE0_main(mf, pos->x, pos->y, pos->z);
    func_8007DE20_main(mf, fowlPlay_ViewMtx, mf);
    z = fabs(mf[3][2] * fowlPlay_FovTan);
    if (z != 0.0) {
        out->x = mf[3][0] * 160.0f / z / 1.3333334f;
        out->y = -mf[3][1] * 120.0f / z;
    }
    out->x = out->x + 160.0;
    out->y = out->y + 120.0;
    out->z = z;
}

extern f32 fowlPlay_ViewZ;
extern f32 fowlPlay_FovTan;
extern f32 fowlPlay_ViewMtxInv[4][4];

void func_8007DE20_main(void *, void *, void *);

// World position of a screen position at a depth.
void fowlPlay_WorldPosGet(f32 x, f32 y, f32 z, Vec *out) {
    f32 mtx[4][4];
    f32 d;
    f32 s;

    d = z + fowlPlay_ViewZ;
    s = __builtin_fabsf(d * fowlPlay_FovTan);
    x = 2.0f * x * s * 1.3333334f;
    func_8007DFE0_main(mtx, x / 320.0f, -(2.0f * y * s / 240.0f), d);
    func_8007DE20_main(mtx, fowlPlay_ViewMtxInv, mtx);
    out->x = mtx[3][0];
    out->y = mtx[3][1];
    out->z = mtx[3][2];
}

// Create the main object.
void fowlPlay_MainCreate(void) {
    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 1, 0, -1, fowlPlay_MainInit);
    fowlPlay_Step = 0;
}

// Load the background and set up the arena.
void fowlPlay_MainInit(omObjData *obj) {
    Vec path[] = {
        { -500.0f, 0.0f, -1550.0f },
        { -1050.0f, 0.0f, -1450.0f },
        { -300.0f, 0.0f, -2245.0f },
        { -1400.0f, 0.0f, -600.0f },
        { -1700.0f, 0.0f, 400.0f },
        { -1550.0f, 0.0f, 800.0f },
        { -400.0f, 0.0f, 2150.0f },
        { -1300.0f, 0.0f, 1450.0f },
        { 750.0f, 0.0f, 1650.0f },
        { 1450.0f, 0.0f, 1600.0f },
        { 450.0f, 0.0f, 2150.0f },
        { 1550.0f, 0.0f, 800.0f },
        { 2000.0f, 0.0f, 500.0f },
        { 1550.0f, 0.0f, -800.0f },
        { 400.0f, 0.0f, -2150.0f },
        { 1150.0f, 0.0f, -1200.0f },
    };
    func_800E1BA8_minigame_ObjData *data;

    data = obj->data = HuMemAllocTag(0xB4, 0x7918);
    memset(data, 0, 0xB4);
    data->unk00[3] = 1;
    data->unk00[4] = 0;
    MgFloorTiltScaleSet(obj, 20.0f);
    MgFloorSlowdownSet(obj, 0.5f);
    MgFloorGripSet(obj, 10.0f);
    MgObjCircleInSet(obj, 0.0f, 1200.0f);
    fowlPlay_BackSprite[0] = fowlPlay_SpriteDataLoad(0x5B0000);
    fowlPlay_BackGroup[0] = fowlPlay_SpriteGroupMake(fowlPlay_BackSprite[0], 2);
    HuSprPosSet(fowlPlay_BackGroup[0], 0, 0, 0);
    HuSprAttrSet(fowlPlay_BackGroup[0], 0, 0x44000);
    HuSprTexScaleSet(fowlPlay_BackGroup[0], 0, 2.0f, 1.0f);
    HuSprTexMaskSet(fowlPlay_BackGroup[0], 0, 8, 7);
    HuSprScissorSet(fowlPlay_BackGroup[0], 0, 0, 0, 159, 240);
    HuSprPosSet(fowlPlay_BackGroup[0], 1, 160, 0);
    HuSprAttrSet(fowlPlay_BackGroup[0], 1, 0x44000);
    HuSprTexScaleSet(fowlPlay_BackGroup[0], 1, 2.0f, 1.0f);
    HuSprTexMaskSet(fowlPlay_BackGroup[0], 1, 8, 7);
    HuSprScissorSet(fowlPlay_BackGroup[0], 1, 161, 0, 320, 240);
    fowlPlay_BackSprite[1] = fowlPlay_SpriteDataLoad(0x5B0004);
    fowlPlay_BackGroup[1] = fowlPlay_SpriteGroupMake(fowlPlay_BackSprite[1], 1);
    HuSprPosSet(fowlPlay_BackGroup[1], 0, 160, 120);
    HuSprAttrSet(fowlPlay_BackGroup[1], 0, 0x1000);
    obj->model[0] = ModelRead3(0x5B0005, 0x2D9);
    Hu3DModelCameraSet(obj->model[0], 3);
    obj->func = (omObjFunc)fowlPlay_MainUpdate;
}

void MgFlowStateSet(s16);
void fowlPlay_BillboardDraw();
void fowlPlay_BillboardKillAll(void);
extern s32 fowlPlay_WaitTime;
extern s32 fowlPlay_Winner;
extern s16 fowlPlay_MusicWait;
extern s16 fowlPlay_AmbientSound;
extern s16 fowlPlay_AmbientWait;
extern s16 fowlPlay_BackGroup[];

extern Vec D_800D6AE4_main[];

typedef struct FowlPlayResultView {
    /* 0x00 */ char unk00[0x22];
    /* 0x22 */ u8 chr;
    /* 0x23 */ char unk23;
    /* 0x24 */ u8 result;
} FowlPlayResultView;

// Run the start, the chase and the result.
void fowlPlay_MainUpdate(void) {
    HuSprite *spr;
    f32 x;
    s32 i;

    switch (fowlPlay_Step) {
        case 0:
            Hu3DModelCameraSet(Hu3DHookFuncCreate(0xC0, fowlPlay_BillboardDraw, 2), 3);
            GMesCreate(6);
            fowlPlay_AmbientSound = HuAudFXPlay(0x4BF);
            fowlPlay_Timer = 1800;
            fowlPlay_Step++;
            /* fallthrough */
        case 1:
            if (WipeStatGet() == 0 && ++fowlPlay_MusicWait == 1) {
                HuAudSeqPlay(0x36);
            }
            if (GMesStatGet() == 0) {
                MgFlowStateSet(2);
                fowlPlay_Step++;
                GMesCreate(0x1A, (fowlPlay_Timer + 29) / 30, 160, 32);
                HuAudFXPlay(0xE);
            }
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                if (((FowlPlayResultView *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[i]->data)->unk158)->result != 0) {
                    fowlPlay_Winner = i;
                    fowlPlay_Step = 3;
                }
            }
            fowlPlay_Timer--;
            GMesTimerValueSet((fowlPlay_Timer + 29) / 30);
            if (fowlPlay_Timer == 0) {
                fowlPlay_Step = 3;
            }
            break;
        case 3:
            GMesTimerEnd();
            GMesCreate(0x11);
            HuAudSeqFadeOut(120);
            fowlPlay_Step = 6;
            fowlPlay_WaitTime = 15;
            fowlPlay_AmbientWait = 15;
            break;
        case 6:
            if (--fowlPlay_AmbientWait == 0) {
                HuAudFXFadeOut(fowlPlay_AmbientSound, 15);
            }
            if (GMesStatGet() == 0 && --fowlPlay_WaitTime == 0) {
                for (i = 0; i < 2; i++) {
                    if (((FowlPlayResultView *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[i]->data)->unk158)->result != 0) {
                        fowlPlay_Winner = i;
                    }
                }
                if (fowlPlay_Winner != -1) {
                    GMesCreate(0x16, ((FowlPlayResultView *)((func_800E1BA8_minigame_ObjData *)D_800EC598_minigame[fowlPlay_Winner]->data)->unk158)->chr);
                    HuAudSeqPlay(0x67);
                } else {
                    GMesCreate(0x20);
                    HuAudSeqPlay(0x6C);
                }
                fowlPlay_WaitTime = 15;
                fowlPlay_Step++;
                MgFlowStateSet(4);
            }
            break;
        case 7:
            if (GMesStatGet() == 0 && --fowlPlay_WaitTime == 0) {
                fowlPlay_Step++;
            }
            break;
        case 8:
            if (fowlPlay_WaitTime != 0) {
                if (--fowlPlay_WaitTime == 0) {
                    fowlPlay_Step++;
                }
            } else {
                MgFlowStateSet(5);
                fowlPlay_WaitTime = 16;
                WipeCreateOut(0, fowlPlay_WaitTime);
                HuAudSeqFadeOut(fowlPlay_WaitTime);
                HuAudFXFadeOutAll(fowlPlay_WaitTime);
            }
            break;
        case 9:
            fowlPlay_BillboardKillAll();
            HuAudSeqStop();
            omOvlReturnEx(1);
            break;
    }
    for (i = 0; i < 2; i++) {
        spr = HuSprGet(fowlPlay_BackGroup[0], i);
        x = D_800D6AE4_main[i].x * 256.0 / 360.0 - 256.0 + i * 160;
        HuSprPosSet(fowlPlay_BackGroup[0], i, x, 0);
        spr->unk_48 = x;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        fowlPlay_Step = 8;
    }
}

typedef struct FowlPlaySegment {
    /* 0x00 */ Vec start;
    /* 0x0C */ Vec end;
} FowlPlaySegment; // sizeof 0x18
extern FowlPlaySegment fowlPlay_Wall[];
f32 fowlPlay_SegmentNearestPoint(Vec *, Vec *, Vec *, Vec *);
f32 fowlPlay_VecNormalize(Vec *);

// Keep an object a distance away from the walls.
void fowlPlay_WallPush(omObjData *obj, f32 dist) {
    Vec closest;
    Vec dir;
    s32 i;

    if (!(obj->trans.y >= 30.0)) {
        dist = dist + 20.0;
        if (obj->trans.y > 20.0) {
            dist = dist * ((30.0 - obj->trans.y) / 10.0);
        }
        for (i = 0; i < 8; i++) {
            if (fowlPlay_SegmentNearestPoint(&obj->trans, &fowlPlay_Wall[i].start, &fowlPlay_Wall[i].end, &closest) >= dist) {
                continue;
            }
            dir.x = obj->trans.x - closest.x;
            dir.y = 0.0f;
            dir.z = obj->trans.z - closest.z;
            fowlPlay_VecNormalize(&dir);
            obj->trans.x = dist * dir.x + closest.x;
            obj->trans.z = dist * dir.z + closest.z;
        }
    }
}

f32 fowlPlay_LineCrossT(Vec *, Vec *, Vec *, Vec *);

// Stop a move that goes through a wall.
u8 fowlPlay_WallCrossCheck(Vec *pos, Vec *target, f32 radius) {
    Vec hit;
    Vec unused;
    Vec out;
    Vec edge;
    Vec dir;
    f32 len;
    f32 best;
    f32 t;
    f32 d;
    f32 r;
    s32 i;
    s32 count;

    count = 0;
    dir.x = target->x - pos->x;
    dir.y = 0.0f;
    dir.z = target->z - pos->z;
    best = len = sqrtf(dir.x * dir.x + dir.z * dir.z);
    fowlPlay_Atan2Deg(dir.x, dir.z);
    radius = radius + 20.0;
    for (i = 0; i < 8; i++) {
        edge.x = fowlPlay_Wall[i].end.x - fowlPlay_Wall[i].start.x;
        edge.y = fowlPlay_Wall[i].end.y - fowlPlay_Wall[i].start.y;
        edge.z = fowlPlay_Wall[i].end.z - fowlPlay_Wall[i].start.z;
        d = edge.x * fowlPlay_Wall[i].start.z - edge.z * fowlPlay_Wall[i].start.x;
        if ((-edge.z * pos->x + edge.x * pos->z - d) * (-edge.z * target->x + edge.x * target->z - d) > 0.0f) {
            continue;
        }
        t = fowlPlay_LineCrossT(&fowlPlay_Wall[i].start, &edge, pos, &dir);
        if (t > 1.0 || t < 0.0) {
            continue;
        }
        hit.x = t * edge.x + fowlPlay_Wall[i].start.x;
        hit.y = 0.0f;
        hit.z = t * edge.z + fowlPlay_Wall[i].start.z;
        r = fowlPlay_DistanceXZ(pos, &hit);
        if (len <= r) {
            continue;
        }
        if (best <= r) {
            continue;
        }
        best = r;
        fowlPlay_SegmentNearestPoint(target, &fowlPlay_Wall[i].start, &fowlPlay_Wall[i].end, &hit);
        edge.x = target->x - hit.x;
        edge.y = 0.0f;
        edge.z = target->z - hit.z;
        fowlPlay_VecNormalize(&edge);
        out.x = hit.x - radius * edge.x;
        out.z = hit.z - radius * edge.z;
        count++;
    }
    if ((u8)count) {
        pos->x = out.x;
        pos->z = out.z;
    }
    return count;
}

// Turn a move along a wall that is in the way.
f32 fowlPlay_WallSlide(Vec *pos, f32 speed, f32 angle) {
    Vec hit;
    Vec next;
    Vec dir;
    Vec move;
    f32 best;
    f32 result;
    f32 t;
    f32 dist;
    f32 wall;
    f32 diff;
    s32 i;

    best = speed;
    result = angle;
    move.x = best * sindf(result);
    move.y = 0.0f;
    move.z = best * cosdf(result);
    for (i = 0; i < 8; i++) {
        dir.x = (fowlPlay_Wall[i].end.x - fowlPlay_Wall[i].start.x) * 1.2;
        dir.y = fowlPlay_Wall[i].end.y - fowlPlay_Wall[i].start.y;
        dir.z = (fowlPlay_Wall[i].end.z - fowlPlay_Wall[i].start.z) * 1.2;
        t = fowlPlay_LineCrossT(&fowlPlay_Wall[i].start, &dir, pos, &move);
        if (t > 1.0) {
            continue;
        }
        if (t < 0.0) {
            continue;
        }
        hit.x = t * dir.x + fowlPlay_Wall[i].start.x;
        hit.y = 0.0f;
        hit.z = t * dir.z + fowlPlay_Wall[i].start.z;
        dist = fowlPlay_DistanceXZ(pos, &hit);
        if (dist > speed) {
            continue;
        }
        if (dist > best) {
            continue;
        }
        best = dist;
        wall = fowlPlay_Atan2Deg(dir.x, dir.z);
        diff = fowlPlay_Atan2Deg(pos->x - fowlPlay_Wall[i].start.x, pos->z - fowlPlay_Wall[i].start.z) - wall;
        while (diff < -180.0) {
            diff += 360.0;
        }
        while (diff > 180.0) {
            diff -= 360.0;
        }
        if (diff > 0.0) {
            result = wall + 60.0;
        } else {
            result = wall - 60.0;
        }
        next.x = pos->x + move.x;
        next.y = 0.0f;
        next.z = pos->z + move.z;
        fowlPlay_SegmentNearestPoint(&next, &fowlPlay_Wall[i].start, &fowlPlay_Wall[i].end, &hit);
        dir.x = next.x - hit.x;
        dir.y = 0.0f;
        dir.z = next.z - hit.z;
        fowlPlay_VecNormalize(&dir);
        next.x = hit.x - dir.x * 40.0;
        next.z = hit.z - dir.z * 40.0;
    }
    pos->x = next.x;
    pos->z = next.z;
    return result;
}

// Create the two players.
void fowlPlay_PlayersCreate(void) {
    s32 i;

    MgPhysicsInit();
    MgShadowTypeSet(1);
    D_800EC280_minigame = 0;
    for (i = 0; i < 2; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 15, 50, -1, fowlPlay_PlayerInit);
    }
}

typedef struct FowlSetupIdx {
    u8 v[8];
} FowlSetupIdx;

typedef struct FowlSetupMot {
    s32 v[3][8];
} FowlSetupMot;

typedef struct FowlPlayPlayerInit {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char unk0C[0x10];
    /* 0x1C */ s32 voice;
    /* 0x20 */ u8 player;
    /* 0x21 */ u8 side;
    /* 0x22 */ s8 chr;
    /* 0x23 */ u8 level;
    /* 0x24 */ u8 result;
    /* 0x25 */ u8 isCpu;
    /* 0x26 */ u8 unused26;
} FowlPlayPlayerInit;

typedef struct FowlPlaySetupView {
    /* 0x000 */ char unk000[0x24];
    /* 0x024 */ omObjData *model;
    /* 0x028 */ char unk028[0x14];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[8];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char unk04C[4];
    /* 0x050 */ u16 flags;
    /* 0x052 */ char unk052[0x9A];
    /* 0x0EC */ s32 unkEC;
    /* 0x0F0 */ char unk0F0[0x68];
    /* 0x158 */ FowlPlayPlayerInit *work;
} FowlPlaySetupView;

extern s32 D_800A178C_main[][6];
extern u8 fowlPlay_PlayerCount;
extern Vec fowlPlay_StartPos[];
extern f32 fowlPlay_StartAngle[];
extern omObjData *fowlPlay_CameraObj[];
void fowlPlay_PlayerUpdate(omObjData *);
void MgPlayerHitFlagSet(omObjData *, s32, s32);

// Set up one player.
void fowlPlay_PlayerInit(omObjData *obj) {
    FowlSetupIdx idx = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    FowlSetupMot mot = {
        {
            { 165, 165, 165, 165, 165, 165, 165, 28 },
            { 166, 166, 166, 166, 166, 166, 166, 29 },
            { 164, 164, 164, 164, 164, 164, 164, 27 },
        },
    };
    FowlPlaySetupView *data;
    FowlPlayPlayerInit *info;
    s32 i;
    u8 player;
    s8 chr;
    u32 charData;
    u32 modelFile;

    for (i = 0; i < 4; i++) {
        player = i;
        if (fowlPlay_PlayerCount == GwPlayer[i].group) {
            break;
        }
    }
    player = i;
    chr = GwPlayer[player].chr;
    charData = D_800A178C_main[chr][0];
    modelFile = D_800A178C_main[chr][1];
    MgPlayerCreate(obj, charData, modelFile, player, 0x2D9, 0x2D9);
    data = obj->data;
    data->flags &= ~1;
    data->unkEC = 0;
    obj->trans.x = fowlPlay_StartPos[fowlPlay_PlayerCount].x;
    obj->trans.y = fowlPlay_StartPos[fowlPlay_PlayerCount].y;
    obj->trans.z = fowlPlay_StartPos[fowlPlay_PlayerCount].z;
    data->angle = fowlPlay_StartAngle[fowlPlay_PlayerCount];
    switch (charData >> 16) {
        case 6:
            data->radius *= 1.25f;
            break;
        case 4:
            data->radius *= 1.1f;
            break;
        case 5:
            data->radius *= 1.2f;
            break;
    }
    obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
    obj->trans.x = fowlPlay_StartPos[fowlPlay_PlayerCount].x;
    obj->trans.y = fowlPlay_StartPos[fowlPlay_PlayerCount].y;
    obj->trans.z = fowlPlay_StartPos[fowlPlay_PlayerCount].z;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    data->work = HuMemAllocTag(0x4C, 0x7918);
    memset(data->work, 0, 0x4C);
    info = data->work;
    info->player = player;
    info->side = fowlPlay_PlayerCount;
    info->chr = chr;
    info->isCpu = GwPlayer[player].stat & 1;
    info->level = GwPlayer[player].cpu_difficulty;
    info->voice = charData | 0x9A;
    info->result = 0;
    info->x = obj->trans.x;
    info->y = obj->trans.y;
    info->z = obj->trans.z;
    info->unused26 = 0;
    ((FowlPlaySetupView *)fowlPlay_CameraObj[fowlPlay_PlayerCount]->data)->model = obj;
    MgPlayerHitFlagSet(obj, 0, 2);
    data->flags |= 0x8200;
    obj->func = fowlPlay_PlayerUpdate;
    Hu3DModelCameraSet(obj->model[0], 3);
    Hu3DModelCameraSet(obj->model[1], 3);
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 1, HuCharDataIdGet(chr, 1), 1, 0);
    MgPlayerMotionRegisterData(obj, 2, HuCharDataIdGet(chr, 2), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x11, HuCharDataIdGet(chr, 0xE), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x20, HuCharDataIdGet(chr, 0x22), 0, 0);
    MgPlayerMotionRegisterData(obj, 6, HuCharDataIdGet(chr, 4), 1, 0x13);
    MgPlayerMotionRegisterData(obj, 0x15, HuCharDataIdGet(chr, 0x1F), 0, 0x13);
    MgPlayerMotionRegisterData(obj, 5, HuCharDataIdGet(chr, 0x99), 0, 0);
    MgPlayerMotionRegisterData(obj, 0x27, HuCharDataIdGet(chr, 0x96), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x9A), 1, 0x3C);
    switch (charData >> 16) {
        case 3:
        case 4:
        case 5:
            MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x39), 1, 0x3C);
            break;
        case 2:
        case 6:
        case 7:
        case 8:
        case 9:
            MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x3A), 1, 0x3C);
            break;
    }
    MgPlayerMotionSet(obj, 0);
    fowlPlay_PlayerCount++;
}

typedef struct FowlPlayMotion {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ char unk4[8];
} FowlPlayMotion;

typedef struct FowlPlayModelView {
    /* 0x000 */ char unk000[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk040[0xC];
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ char unk050[2];
    /* 0x052 */ u8 unused52;
    /* 0x053 */ char unk053[4];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk058[1];
    /* 0x059 */ u8 player;
    /* 0x05A */ char unk05A[0x42];
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ char unk0A8[4];
    /* 0x0AC */ f32 unkAC;
    /* 0x0B0 */ char unk0B0[4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unk0B8[0x14];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ char unk0D2[0x16];
    /* 0x0E8 */ FowlPlayMotion *motion;
    /* 0x0EC */ char unk0EC[0x70];
} FowlPlayModelView; // size 0x15C

void MgPlayerFallSpeedSet(omObjData *, f32);
void MgPlayerRadiusSet(omObjData *, f32);
void MgPlayerHeightSet(omObjData *, f32);
void MgPlayerPunchReachSet(omObjData *, f32);

// Load a player's model and work.
void fowlPlay_PlayerModelInit(omObjData *obj, u32 charDir, u32 modelFile, u16 player, u16 attr) {
    FowlPlayModelView *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(FowlPlayModelView), 0x7918);
    memset(obj->data, 0, sizeof(FowlPlayModelView));
    work = obj->data;
    work->motion = HuMemAllocTag(obj->mtncnt * sizeof(FowlPlayMotion), 0x7918);
    memset(work->motion, 0, obj->mtncnt * sizeof(FowlPlayMotion));
    obj->model[0] = ModelRead3(charDir | modelFile, attr);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motion[i].unk0 = work->motion[i].unk2 = 0;
    }
    work->pad = GwPlayer[player].pad;
    work->unused52 = 0;
    work->unkB4 = 1.0f;
    work->unkD0 = 0xFFFF;
    work->unk4C = 0.5f;
    work->unkCC = 1.0f;
    work->unkA0 = work->unk9C = work->unkA4 = 0.0f;
    work->player = player;
    work->angle = atan2df(-obj->trans.x, -obj->trans.z);
    MgPlayerRadiusSet(obj, 60.0f);
    MgPlayerHeightSet(obj, 150.0f);
    MgPlayerPunchReachSet(obj, 20.0f);
    MgPlayerFallSpeedSet(obj, 1000.0f);
    switch (charDir >> 16) {
        case 6:
            work->unkAC = 0.8f;
            break;
        case 5:
            work->unkAC = 0.9f;
            break;
        case 4:
        default:
            work->unkAC = 1.0f;
            break;
    }
}

typedef struct FowlPlayPlayer {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ Vec pos;
    /* 0x18 */ s16 buttons;
    /* 0x1A */ char pad1A[2];
    /* 0x1C */ s32 voice;
    /* 0x20 */ u8 player;
    /* 0x21 */ u8 side;
    /* 0x22 */ char pad22[2];
    /* 0x24 */ u8 result;
    /* 0x25 */ u8 isCpu;
    /* 0x26 */ u8 unused26;
    /* 0x27 */ u8 unused27;
    /* 0x28 */ char pad28[4];
    /* 0x2C */ s16 comState;
    /* 0x2E */ s16 wobbleWait;
    /* 0x30 */ s16 wobble;
    /* 0x32 */ s16 corner;
    /* 0x34 */ s16 grabDelay;
    /* 0x36 */ s16 comTime;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 caught;
    /* 0x3E */ s16 unused3E;
} FowlPlayPlayer;

typedef struct FowlPlayObjData {
    /* 0x000 */ char pad000[0x40];
    /* 0x040 */ f32 speed;
    /* 0x044 */ char pad044[4];
    /* 0x048 */ f32 radius;
    /* 0x04C */ char pad04C[0xB];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char pad058;
    /* 0x059 */ s8 player;
    /* 0x05A */ char pad05A[0xFE];
    /* 0x158 */ FowlPlayPlayer *work;
} FowlPlayObjData;

extern Vec D_800D6AE4_main[];
extern s16 D_800CDA7C_main[];
u8 fowlPlay_ChickenGrabCheck(omObjData *, u8);
u16 fowlPlay_ComInput(omObjData *obj);
void MgPlayerMain(omObjData *);
void Hu3DMotionOverlaySet(s16, s16, s32);

// Run one player.
void fowlPlay_PlayerUpdate(omObjData *obj) {
    FowlSetupIdx idx = { { 0, 1, 2, 3, 4, 5, 6, 7 } };
    Vec tmp;
    FowlPlayObjData *data;
    FowlPlayPlayer *work;
    FowlPlayObjData *otherData;
    FowlPlayPlayer *otherWork;
    omObjData *other;
    u16 *btn;
    u16 *base;
    u8 player;
    s32 hit;
    s32 i;
    s16 flags;
    f32 mag;
    f32 ang;
    f32 touchDist;
    f32 dist;

    data = obj->data;
    work = data->work;
    player = data->pad;
    hit = 0;
    if (fowlPlay_Step != 2) {
        D_800D20A1_main[player] = 0;
        D_800CBB6E_main[player] = 0;
        D_800D5558_main[player] = 0;
        D_800CDA7C_main[player] = 0;
    }
    switch (fowlPlay_Step) {
        case 0:
            work->unused3E = 0;
            work->caught = 0;
            work->grabDelay = 0;
            work->corner = 0;
            work->wobble = 0;
            work->wobbleWait = 0;
            work->comState = 0;
            work->comTime = 450;
            work->unused26 = 0;
            work->unused27 = 0;
            break;
        case 1:
            break;
        case 2:
            if (work->isCpu == 0) {
                ang = fowlPlay_Atan2Deg(D_800CBB6E_main[player], -D_800D20A1_main[player]) + D_800D6AE4_main[work->side].x;
                mag = sqrtf(D_800CBB6E_main[player] * D_800CBB6E_main[player] + D_800D20A1_main[player] * D_800D20A1_main[player]);
                D_800CBB6E_main[player] = mag * sindf(ang);
                D_800D20A1_main[player] = -mag * cosdf(ang);
            } else {
                D_800D20A1_main[player] = 0;
                D_800CBB6E_main[player] = 0;
                D_800D5558_main[player] = 0;
                D_800CDA7C_main[player] = 0;
                fowlPlay_ComInput(obj);
            }
            break;
        case 3:
        case 4:
        case 5:
            break;
        case 6:
            if (work->result != 0) {
                ang = fowlPlay_Atan2Deg(-obj->trans.x, -obj->trans.z);
                D_800CBB6E_main[player] = sindf(ang) * 18.0;
                D_800D20A1_main[player] = -cosdf(ang) * 18.0;
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            }
            break;
        case 7:
            work->caught = 0;
            if (work->result == 1) {
                GwPlayer[data->player].bonusCoin += 10;
                MgPlayerMotionSet(obj, 13);
                CharVoicePlayPanPlayer(work->voice, -1, work->side);
                work->result++;
            } else if (work->result == 0) {
                MgPlayerMotionSet(obj, 14);
                work->result--;
            }
            break;
        case 8:
            if (data != NULL) {
                HuMemFree(data->work);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case 9:
            return;
    }
    base = D_800D5558_main;
    btn = base + player;
    flags = MgPlayerStateGet(obj);
    work->pos.x = obj->trans.x;
    work->pos.y = obj->trans.y;
    work->pos.z = obj->trans.z;
    if (work->caught != 0) {
        *btn &= 0xBFFF;
    } else {
        HmfModelData[obj->model[0]].unk06 = 0xFF;
    }
    MgPlayerMain(obj);
    if (flags & 0x40) {
        if (HmfModelData[obj->model[0]].unk40 >= 16.0 && HmfModelData[obj->model[0]].unk40 <= 20.0) {
            hit = 1;
        }
    }
    if (fowlPlay_ChickenGrabCheck(obj, hit)) {
        work->caught = 1;
        work->result = 1;
        HuAudFXPlayPlayer(0x4C0, 2);
        HuAudFXPlayPlayer(0x4C2, 3);
        omVibrate(data->player, 10, 0, 10);
        Hu3DMotionOverlaySet(obj->model[0], obj->motion[39], 0);
    }
    for (i = 0; i < 2; i++) {
        other = D_800EC598_minigame[i];
        if (obj == other) {
            continue;
        }
        otherData = other->data;
        otherWork = otherData->work;
        if (fabs(obj->trans.y - other->trans.y) > 30.0) {
            continue;
        }
        dist = fowlPlay_DistanceXZ(&obj->trans, &other->trans);
        touchDist = data->radius + otherData->radius;
        if (touchDist < dist) {
            continue;
        }
        if (data->speed <= otherData->speed) {
            ang = fowlPlay_Atan2Deg(other->trans.x - obj->trans.x, other->trans.z - obj->trans.z);
            other->trans.x = touchDist * sindf(ang) + obj->trans.x;
            other->trans.z = touchDist * cosdf(ang) + obj->trans.z;
            if (other->trans.y < 30.0) {
                tmp.x = otherWork->pos.x;
                tmp.y = 0.0f;
                tmp.z = otherWork->pos.z;
                if (fowlPlay_WallCrossCheck(&tmp, &other->trans, otherData->radius)) {
                    other->trans.x = tmp.x;
                    other->trans.z = tmp.z;
                }
            }
        } else {
            ang = fowlPlay_Atan2Deg(obj->trans.x - other->trans.x, obj->trans.z - other->trans.z);
            obj->trans.x = touchDist * sindf(ang) + other->trans.x;
            obj->trans.z = touchDist * cosdf(ang) + other->trans.z;
            if (obj->trans.y < 30.0) {
                tmp.x = work->pos.x;
                tmp.y = 0.0f;
                tmp.z = work->pos.z;
                if (fowlPlay_WallCrossCheck(&tmp, &obj->trans, data->radius)) {
                    obj->trans.x = tmp.x;
                    obj->trans.z = tmp.z;
                }
            }
        }
    }
    dist = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    touchDist = 1200.0 - data->radius - 10.0;
    if (touchDist < dist) {
        ang = fowlPlay_Atan2Deg(obj->trans.x, obj->trans.z);
        obj->trans.x = touchDist * sindf(ang);
        obj->trans.z = touchDist * cosdf(ang);
    }
    fowlPlay_WallPush(obj, data->radius);
    work->buttons = flags;
}

// Start one of a player's effects.
void fowlPlay_PlayerEffectSpawn(omObjData *obj, f32 x, f32 y, f32 z) {
    s32 i;

    for (i = 9; i < 12; i++) {
        if (HmfModelData[obj->model[i]].unk18 & 4) {
            MgPlayerEffectPlay(obj, i, x, y, z, 0, 0);
            break;
        }
    }
}

// Computer player: make its controller input.
u16 fowlPlay_ComInput(omObjData *obj) {
    Vec corners[4] = { { 1000.0f, 0.0f, 0.0f }, { -1000.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1000.0f }, { 0.0f, 0.0f, -1000.0f } };
    Vec aim;
    func_800E1BA8_minigame_ObjData *data;
    FowlPlayComView *com;
    omObjData *chick;
    FowlPlayChicken *chickWork;
    f32 angle;
    f32 dist;
    f32 cornerDist;
    f32 slide;
    f32 diff;
    s16 pad;
    u8 press;
    u16 ret;

    press = 0;
    fowlPlay_PlayerWorkGet(obj, &data, (s32 *)&com);
    pad = data->unk57;
    MgPlayerStateGet(obj);
    chick = fowlPlay_Obj[0];
    chickWork = (FowlPlayChicken *)((func_800E1BA8_minigame_ObjData *)chick->data)->unk158;
    if (fowlPlay_Timer > 1500) {
        aim.x = chick->trans.x + sindf(chickWork->target) * 60.0;
        aim.z = chick->trans.z + cosdf(chickWork->target) * 60.0;
    } else {
        aim.x = chick->trans.x + (com->level * 0.5 + 1.0) * 20.0 * sindf(chickWork->target);
        aim.z = chick->trans.z + (com->level * 0.5 + 1.0) * 20.0 * cosdf(chickWork->target);
    }
    angle = fowlPlay_Atan2Deg(aim.x - obj->trans.x, aim.z - obj->trans.z);
    dist = fowlPlay_DistanceXZ(&obj->trans, &chick->trans);
    com->comTime--;
    switch (com->comState) {
        case 0:
            if (dist < (com->level * 5.0 + 20.0) * 20.0) {
                com->comState = 1;
            }
            if (com->corner != 0) {
                cornerDist = fowlPlay_DistanceXZ(&obj->trans, &corners[com->corner - 1]);
                angle = fowlPlay_Atan2Deg(corners[com->corner - 1].x - obj->trans.x, corners[com->corner - 1].z - obj->trans.z);
                if (cornerDist < 200.0) {
                    com->corner = 0;
                }
            } else {
                com->corner = (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 4.0) + 1;
            }
            if (com->comTime == 0) {
                com->comState = 2;
                com->comTime = com->level * 20 + (u32)((s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 40.0) + 30);
            }
            break;
        case 1:
            if (dist >= (com->level * 5.0 + 25.0) * 20.0) {
                com->comState = 0;
            }
            if (com->wobbleWait == 0) {
                com->wobbleWait = (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 60.0) + 10;
                com->wobble = (f32)(s32)(fowlPlay_RandomGet() - 0x8000) * (1.0 / 32768) * (55 - com->level * 5);
            }
            com->wobbleWait--;
            if (dist < data->unk48 + chickWork->radius + 26.0) {
                if (fowlPlay_Timer > 1260) {
                    com->grabDelay = 3;
                } else if ((s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * (6 - com->level)) == 0) {
                    press = 1;
                }
            } else if (com->grabDelay != 0) {
                if (--com->grabDelay == 0) {
                    press = 1;
                }
            }
            if (com->comTime == 0) {
                com->comState = 2;
                com->comTime = com->level * 15 + (u32)((s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 30.0) + 30);
            }
            break;
        case 2:
            com->wobble = 0;
            if (dist < data->unk48 + chickWork->radius + 20.0) {
                press = 1;
            }
            if (com->comTime == 0) {
                com->comState = 0;
                com->comTime = 135.0 - com->level * 20 + (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 60.0);
            }
            break;
    }
    angle += com->wobble;
    D_800CBB6E_main[pad] = (2.0 * com->level + 56.0) * sindf(angle);
    D_800D20A1_main[pad] = (2.0 * com->level + 56.0) * -cosdf(angle);
    if (press) {
        D_800D5558_main[pad] |= 0x4000;
    }
    aim.x = obj->trans.x;
    aim.y = 0.0f;
    aim.z = obj->trans.z;
    slide = fowlPlay_WallSlide(&aim, 120.0f, angle);
    diff = angle - data->unk3C;
    while (diff < -180.0) {
        diff += 360.0;
    }
    while (diff > 180.0) {
        diff -= 360.0;
    }
    if (slide != angle && fabs(diff) < 30.0) {
        D_800D5558_main[pad] |= 0x8000;
    }
    return ret;
}

// Get a player's two work areas.
void fowlPlay_PlayerWorkGet(omObjData *obj, func_800E1BA8_minigame_ObjData **dataOut, s32 *workOut) {
    func_800E1BA8_minigame_ObjData *data = obj->data;

    *dataOut = data;
    *workOut = data->unk158;
}

// Create the chicken object.
void fowlPlay_ChickenCreate(void) {
    s32 i;

    fowlPlay_FootprintSprite = fowlPlay_SpriteDataLoad(0x5B0003);
    for (i = 0; i < 1; i++) {
        fowlPlay_Obj[i] = omAddObj(3, 5, 5, -1, fowlPlay_ChickenInit);
    }
}

extern s16 fowlPlay_FeatherSprite;
s16 ModelRead2(s32, s32);
s16 fowlPlay_BillboardCreate(s16 index, s32 flags);
void fowlPlay_BillboardModeSet(s16 id, s32 value);
void fowlPlay_BillboardScaleSet(s16 id, f32 x, f32 y, f32 z);
void fowlPlay_BillboardSpeedSet(s16 id, f32 value);
void fowlPlay_ChickenUpdate(omObjData *obj);

// Load the chicken, its footprints and feathers.
void fowlPlay_ChickenInit(omObjData *obj) {
    func_800E1BA8_minigame_ObjData *data;
    FowlPlayChicken *w;
    FowlPlayFootprint *e;
    s32 id;
    s32 i;

    data = obj->data = HuMemAllocTag(0x15C, 0x7918);
    memset(data, 0, 0x15C);
    data->unkE8 = HuMemAllocTag(obj->mtncnt * 0xC, 0x7918);
    memset(data->unkE8, 0, obj->mtncnt * 0xC);
    data->unk52 = 0;
    data->unkD0 = 0xFFFF;
    w = HuMemAllocTag(0x2B8, 0x7918);
    data->unk158 = w;
    memset(w, 0, 0x2B8);
    w->state = 0;
    w->pushed = 0;
    w->vx = w->vy = w->vz = 0.0f;
    w->angle = w->target = (f32)(s32)(fowlPlay_RandomGet() - 0x8000) * (1.0 / 32768) * 180.0;
    w->radius = 20.0f;
    w->footprintWait = w->featherWait = 0;
    w->turnWait = 0;
    obj->model[0] = ModelRead3(0x5B0006, 0x2D9);
    obj->model[1] = ModelRead2(9, 0x2D9);
    fowlPlay_FeatherSprite = fowlPlay_SpriteDataLoad(0xB);
    for (i = 0; i < 8; i++) {
        w->feather[i] = id = fowlPlay_BillboardCreate(fowlPlay_FeatherSprite, 0x20009000);
        fowlPlay_BillboardModeSet(id, 2);
        fowlPlay_BillboardColorSet(id, -1, -0x3A, 0x69, 0xE0);
        fowlPlay_BillboardScaleSet(id, 1.2f, 1.2f, 1.2f);
        fowlPlay_BillboardSpeedSet(id, 0.5f);
    }
    Hu3DModelScaleSet(obj->model[1], 0.75f, 0.75f, 0.75f);
    MgPlayerMotionRegisterData(obj, 0, 0x5B0007, 1, 0);
    MgPlayerMotionRegisterData(obj, 1, 0x5B0008, 1, 0);
    MgPlayerMotionRegisterData(obj, 2, 0x5B0009, 1, 0);
    MgPlayerMotionSet(obj, 0);
    obj->func = fowlPlay_ChickenUpdate;
    obj->trans.x = (f32)(s32)(fowlPlay_RandomGet() - 0x8000) * (1.0 / 32768) * 40.0;
    obj->trans.z = (f32)(s32)(fowlPlay_RandomGet() - 0x8000) * (1.0 / 32768) * 40.0;
    for (i = 0; i < 32; i++) {
        w->trail[i].id = fowlPlay_BillboardCreate(fowlPlay_FootprintSprite, 0x10009000);
        fowlPlay_BillboardModeSet(w->trail[i].id, 0);
        fowlPlay_BillboardScaleSet(w->trail[i].id, 2.0f, 2.0f, 2.0f);
        w->trail[i].timer = 0;
        w->trail[i].x = w->trail[i].y = w->trail[i].z = 0.0f;
        w->trail[i].rot = 0.0f;
    }
    fowlPlay_ChickenCount++;
}

// Move the chicken.
void fowlPlay_ChickenUpdate(omObjData *obj) {
    Vec v;
    f32 unused[4];
    f32 dist[2];
    f32 ang[2];
    f32 unused2[16];
    func_800E1BA8_minigame_ObjData *data;
    FowlPlayChicken *w;
    omObjData *chaser;
    FowlPlayFootprint *footprint;
    f32 fromCenter;
    f32 angle;
    f32 d;
    f32 distSum;
    s32 i;
    s32 nearest;
    s16 se;
    s16 vol;
    u8 id;

    data = obj->data;
    w = (FowlPlayChicken *)data->unk158;
    se = 0;
    switch (fowlPlay_Step) {
        case 0:
        case 1:
            w->footprintWait = 2;
            w->turnWait = 2;
            w->featherWait = 20;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        case 8:
            if (data != NULL) {
                HuMemFree((void *)data->unk158);
                obj->data = NULL;
                obj->func = NULL;
            }
            return;
        case 9:
            return;
    }
    fromCenter = sqrtf(obj->trans.x * obj->trans.x + obj->trans.z * obj->trans.z);
    angle = fowlPlay_Atan2Deg(obj->trans.x, obj->trans.z);
    switch (w->state) {
        case 0:
            w->vx = w->vz = 0.0f;
            if (--w->turnWait == 0) {
                w->modeTime = fowlPlay_Timer * 0.2 + (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 30.0);
                w->state++;
            }
            break;
        case 1:
        case 2:
            for (i = 0; i < 2; i++) {
                chaser = D_800EC598_minigame[i];
                dist[i] = fowlPlay_DistanceXZ(&obj->trans, &chaser->trans);
                ang[i] = fowlPlay_Atan2Deg(chaser->trans.x - obj->trans.x, chaser->trans.z - obj->trans.z);
            }
            if (w->turnWait == 0) {
                if (fromCenter >= 960.0) {
                    if (dist[0] < dist[1]) {
                        nearest = 0;
                    } else {
                        nearest = 1;
                    }
                    d = angle - ang[nearest];
                    while (d < -180.0) {
                        d += 360.0;
                    }
                    while (d > 180.0) {
                        d -= 360.0;
                    }
                    if (d < 0.0) {
                        w->target = angle + 170.0;
                    } else {
                        w->target = angle - 170.0;
                    }
                    w->turnWait = 10;
                } else if (dist[0] < 200.0) {
                    if (w->state != 1) {
                        se = 0x4C1;
                        fowlPlay_CluckWait = 1;
                    }
                    w->target = ang[0] + 180.0;
                    w->state = 1;
                } else if (dist[1] < 200.0) {
                    if (w->state != 1) {
                        se = 0x4C1;
                        fowlPlay_CluckWait = 1;
                    }
                    w->target = ang[1] + 180.0;
                    w->state = 1;
                } else {
                    w->target = (ang[0] + ang[1]) * 0.5 + ((fabs(ang[0] - ang[1]) < 180.0) ? 180.0 : 0.0);
                }
                v.x = obj->trans.x;
                v.y = 0.0f;
                v.z = obj->trans.z;
                d = fowlPlay_WallSlide(&v, 200.0f, w->angle);
                if (w->angle != d) {
                    w->target = d;
                }
            } else {
                w->turnWait--;
            }
            while (w->target < -180.0) {
                w->target += 360.0;
            }
            while (w->target > 180.0) {
                w->target -= 360.0;
            }
            d = w->angle - w->target;
            while (d < -180.0) {
                d += 360.0;
            }
            while (d > 180.0) {
                d -= 360.0;
            }
            if (d > 8.0) {
                w->angle = w->angle - 8.0;
            } else if (d < -8.0) {
                w->angle = w->angle + 8.0;
            } else {
                w->angle = w->target;
            }
            while (w->angle < -180.0) {
                w->angle += 360.0;
            }
            while (w->angle > 180.0) {
                w->angle -= 360.0;
            }
            w->modeTime--;
            if (w->state == 1) {
                MgPlayerMotionSet(obj, 2);
                w->speed = 20.0f;
                w->footprintWait -= 2;
                w->featherWait--;
                if (w->modeTime == 0) {
                    w->modeTime = fowlPlay_Timer * 0.05 + (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 30.0);
                    w->state++;
                }
            } else {
                MgPlayerMotionSet(obj, 1);
                w->speed = 6.0f;
                w->footprintWait--;
                if (w->modeTime == 0) {
                    fowlPlay_CluckWait = 1;
                    se = 0x4C1;
                    w->modeTime = fowlPlay_Timer * 0.2 + (s32)((f32)(s32)fowlPlay_RandomGet() * (1.0 / 65536) * 30.0);
                    w->state--;
                }
            }
            if (--fowlPlay_CluckWait == 0) {
                if (w->state == 1) {
                    fowlPlay_CluckWait = 9;
                } else {
                    fowlPlay_CluckWait = 15;
                }
                if (dist[0] < 800.0 || dist[1] < 800.0) {
                    distSum = dist[0] + dist[1];
                    vol = dist[0] * 128.0 / distSum;
                    if (vol < 32) {
                        vol = 32;
                    }
                    if (vol > 96) {
                        vol = 96;
                    }
                    if (se == 0) {
                        se = (fowlPlay_RandomGet() & 3) + 0x4C3;
                    }
                    HuAudFXPanSet(HuAudFXPlayPlayer(se, 4), vol);
                }
            }
            break;
        case 3:
            if (--w->modeTime == 0) {
                MgPlayerMotionSet(obj, 0);
                Hu3DModelHookSet(obj->model[0], w->holder->model[0], "item_hook");
                Hu3DModelAttrChange(obj->model[0], 0x4000, 0x4000);
            }
            Hu3DModelAttrChange(obj->model[1], 4, 4);
            w->speed = 0.0f;
            if (fowlPlay_Step == 6) {
                fowlPlay_HookPosGet(w->holder->model[0], "item_hook", 0, &obj->trans);
            } else if (fowlPlay_Step == 7) {
                w->angle = fowlPlay_Atan2Deg(-obj->trans.x, -obj->trans.z);
                w->speed = 16.0f;
                w->vy = 15.0f;
                w->state++;
            }
            break;
        case 4:
            w->vy -= 2.0;
            obj->trans.y += w->vy;
            if (obj->trans.y < 0.0) {
                obj->trans.y = 0.0f;
            }
            break;
    }
    w->vx = sindf(w->angle) * w->speed;
    w->vz = cosdf(w->angle) * w->speed;
    obj->trans.x += w->vx;
    obj->trans.z += w->vz;
    if (w->pushed != 0) {
        v.x = w->prev.x;
        v.y = 0.0f;
        v.z = w->prev.z;
        if (fowlPlay_WallCrossCheck(&v, &obj->trans, w->radius)) {
            obj->trans.x = v.x;
            obj->trans.z = v.z;
        } else {
            fowlPlay_WallPush(obj, w->radius);
        }
    } else {
        fowlPlay_WallPush(obj, w->radius);
    }
    w->pushed = 0;
    if (fromCenter > 1200.0 - w->radius) {
        obj->trans.x = (1200.0 - w->radius) * (obj->trans.x / fromCenter);
        obj->trans.z = (1200.0 - w->radius) * (obj->trans.z / fromCenter);
    }
    for (i = 0; i < 4; i++) {
        id = w->feather[i];
        if ((fowlPlay_BillboardAttrGet(id) & 0x8000) && w->featherWait == 0) {
            fowlPlay_BillboardPosSet(id, obj->trans.x, obj->trans.y - 10.0, obj->trans.z);
            fowlPlay_BillboardAttrReset(id, 0x8000);
            fowlPlay_BillboardFrameSet(id, 0);
            w->featherWait = 8;
        }
    }
    for (i = 0; i < 32;) {
        footprint = (FowlPlayFootprint *)((u8 *)w + i * sizeof(FowlPlayFootprint) + 0x38);
        if (footprint->timer == 0) {
            if (w->footprintWait <= 0) {
                fowlPlay_BillboardAttrReset(footprint->id, 0x8000);
                footprint->x = obj->trans.x;
                footprint->y = 1.0f;
                footprint->z = obj->trans.z;
                footprint->rot = w->angle;
                footprint->timer = 0x80;
                i++;
                fowlPlay_BillboardPosSet(footprint->id, footprint->x, footprint->y, footprint->z);
                fowlPlay_BillboardRotSet(footprint->id, 90.0f, footprint->rot, 0.0f);
                fowlPlay_BillboardColorSet(footprint->id, 0, 0, 0, 0xFF);
                w->footprintWait = 10;
            } else {
                fowlPlay_BillboardAttrSet(w->trail[i].id, 0x8000);
                i++;
            }
        } else {
            w->trail[i].timer--;
            fowlPlay_BillboardColorSet(w->trail[i].id, 0, 0, 0, w->trail[i].timer * 2);
            i++;
        }
    }
    w->prev.x = obj->trans.x;
    w->prev.y = obj->trans.y;
    w->prev.z = obj->trans.z;
    obj->rot.y = w->angle;
    Hu3DModelPosSet(obj->model[1], obj->trans.x, 1.0f, obj->trans.z);
    MgPlayerMotionUpdate(obj);
}

// Push a player off the chicken and check for a grab.
u8 fowlPlay_ChickenGrabCheck(omObjData *obj, u8 grab) {
    omObjData *chick;
    Vec unused;
    FowlPlayChicken *w;
    func_800E1BA8_minigame_ObjData *data;
    f32 radius;
    f32 dist;
    f32 angle;

    if (obj->trans.y >= 20.0) {
        return 0;
    }
    chick = fowlPlay_Obj[0];
    w = (FowlPlayChicken *)((func_800E1BA8_minigame_ObjData *)chick->data)->unk158;
    data = obj->data;
    radius = w->radius + data->unk48;
    dist = fowlPlay_DistanceXZ(&obj->trans, &chick->trans);
    if (dist > radius + 20.0) {
        return 0;
    }
    angle = fowlPlay_Atan2Deg(obj->trans.x - chick->trans.x, obj->trans.z - chick->trans.z);
    if (dist < radius) {
        chick->trans.x = obj->trans.x - (w->radius + data->unk48) * sindf(angle);
        chick->trans.z = obj->trans.z - (w->radius + data->unk48) * cosdf(angle);
        w->pushed = 1;
    }
    if (!grab) {
        return 0;
    }
    if (w->state >= 3) {
        return 0;
    }
    angle = angle + 180.0 - data->unk3C;
    while (angle < -180.0) {
        angle += 360.0;
    }
    while (angle > 180.0) {
        angle -= 360.0;
    }
    if (fabs(angle) < 60.0) {
        w->holder = obj;
        w->state = 3;
        w->modeTime = 1;
        return 1;
    }
    return 0;
}

// Random number from 0 to 65535.
u32 fowlPlay_RandomGet(void) {
    u32 seed;

    seed = (((rand8() & 0xFF) + fowlPlay_RandomSeed) * 0x41C64E6D) + 0x3039;
    fowlPlay_RandomSeed = seed;
    return seed >> 0x10;
}

// Angle of a direction, from -180 to 180.
f32 fowlPlay_Atan2Deg(f32 y, f32 x) {
    f32 range = 360.0f;
    f32 angle = atan2df(y, x);

    if (angle < -180.0f) {
        angle += range;
    } else if (angle >= 180.0) {
        angle -= range;
    }
    return angle;
}

// Distance between two points on the ground.
f32 fowlPlay_DistanceXZ(Vec *a, Vec *b) {
    return sqrtf((a->x - b->x) * (a->x - b->x) + (a->z - b->z) * (a->z - b->z));
}

// Rotation angles of a direction.
void fowlPlay_DirToAngles(Vec *dir, f32 *out) {
    f32 xz = sqrtf(dir->x * dir->x + dir->z * dir->z);

    *out++ = fowlPlay_Atan2Deg(xz, -dir->y);
    *out++ = fowlPlay_Atan2Deg(dir->x, dir->z);
    *out = 0.0f;
}

// Make a vector length 1 and return its old length.
f32 fowlPlay_VecNormalize(Vec *v) {
    f32 len;
    f32 inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    len = sqrtf(len);

    if (len != 0.0f) {
        inv = 1.0f / len;
        v->x = inv * v->x;
        v->y = inv * v->y;
        v->z = inv * v->z;
    } else {
        v->x = v->y = v->z = 0.0f;
    }
    return len;
}

// How far along a line the point nearest to another point is.
f32 fowlPlay_LineNearestT(Vec *a, Vec *b, Vec *dir) {
    f32 len;
    f32 t;
    float dx;
    dx = b->x - a->x;
    t = dx * dir->x;
    t += (b->y - a->y) * dir->y;
    t += (b->z - a->z) * dir->z;
    len = -(((dir->x * dir->x) + (dir->y * dir->y)) + (dir->z * dir->z));
    if (len != 0.0f) {
        t /= len;
    }
    return t;
}

// Point on a segment nearest to a point, and its distance.
f32 fowlPlay_SegmentNearestPoint(Vec *point, Vec *start, Vec *end, Vec *out) {
    Vec dir;
    f32 t;

    if (fowlPlay_DistanceXZ(start, end) == 0.0f) {
        out->x = start->x;
        out->y = start->y;
        out->z = start->z;
        return fowlPlay_DistanceXZ(point, start);
    }
    dir.x = end->x - start->x;
    dir.y = end->y - start->y;
    dir.z = end->z - start->z;
    t = fowlPlay_LineNearestT(point, start, &dir);
    if (t <= 0.0) {
        out->x = start->x;
        out->y = start->y;
        out->z = start->z;
    } else if (t >= 1.0) {
        out->x = end->x;
        out->y = end->y;
        out->z = end->z;
    } else {
        out->x = t * dir.x + start->x;
        out->y = t * dir.y + start->y;
        out->z = t * dir.z + start->z;
    }
    return fowlPlay_DistanceXZ(point, out);
}

// How far along a line it crosses another line.
f32 fowlPlay_LineCrossT(Vec *posA, Vec *dirA, Vec *posB, Vec *dirB) {
    f32 none = -1.0f;
    f32 x = dirB->x < 0.0f ? -dirB->x : dirB->x;
    f32 y = dirB->y < 0.0f ? -dirB->y : dirB->y;
    f32 z = dirB->z < 0.0f ? -dirB->z : dirB->z;
    f32 det;
    f32 result;
    s32 axis;

    if (x >= y) {
        axis = x >= z ? 1 : 0x100;
    } else {
        axis = y >= z ? 0x10 : 0x100;
    }
    if (axis & 3) {
        if (dirA->x != 0.0f || dirA->z != 0.0f) {
            det = dirB->x * dirA->z - dirB->z * dirA->x;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->z * (posA->x - posB->x);
                result -= dirB->x * (posA->z - posB->z);
                result /= det;
            }
        } else {
            det = dirB->y * dirA->x - dirB->x * dirA->y;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->x * (posA->y - posB->y);
                result -= dirB->y * (posA->x - posB->x);
                result /= det;
            }
        }
    } else if (axis & 0x30) {
        if (dirA->x != 0.0f || dirA->y != 0.0f) {
            det = dirB->y * dirA->x - dirB->x * dirA->y;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->x * (posA->y - posB->y);
                result -= dirB->y * (posA->x - posB->x);
                result /= det;
            }
        } else {
            det = dirB->z * dirA->y - dirB->y * dirA->z;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->y * (posA->z - posB->z);
                result -= dirB->z * (posA->y - posB->y);
                result /= det;
            }
        }
    } else {
        if (dirA->x != 0.0f || dirA->z != 0.0f) {
            det = dirB->x * dirA->z - dirB->z * dirA->x;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->z * (posA->x - posB->x);
                result -= dirB->x * (posA->z - posB->z);
                result /= det;
            }
        } else {
            det = dirB->z * dirA->y - dirB->y * dirA->z;
            if (det == 0.0f) {
                return none;
            } else {
                result = dirB->y * (posA->z - posB->z);
                result -= dirB->z * (posA->y - posB->y);
                result /= det;
            }
        }
    }
    return result;
}

void Hu3DMotionObjMtxGet(s16, s16, char *, f32 (*)[4]);
void HuMtxTransF(f32 (*)[4], f32, f32, f32);
void Hu3DMtxRotApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxScaleApply(f32 (*)[4], f32, f32, f32);
void Hu3DMtxCat(f32 (*)[4], f32 (*)[4], f32 (*)[4]);

// World position of a named hook of a model.
void fowlPlay_HookPosGet(s16 model, char *name, s32 arg2, Vec *out) {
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

// Load sprite data.
s16 fowlPlay_SpriteDataLoad(s32 fileNum) {
    s16 sprite;
    void *data;

    data = DataRead(fileNum);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite;
}

// Create a sprite group that shows one sprite.
s16 fowlPlay_SpriteGroupMake(s16 sprite, s16 count) {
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
HuSprite_Unk84_Unk00_Struct *fowlPlay_SpriteImageGet(s16 sprite, s16 index) {
    return &HuSprResGet(sprite)->unk00[index];
}

// Allocate the billboards.
void fowlPlay_BillboardInit(u16 count) {
    FowlPlayBillboard *work;
    s16 i;

    fowlPlay_BillboardMax = count;
    fowlPlay_Billboard = HuMemAlloc(count * sizeof(FowlPlayBillboard));
    for (i = 0; i < 6; i++) {
        fowlPlay_DrawBuffer[i] = NULL;
    }
    for (i = 0; i < fowlPlay_BillboardMax; i++) {
        work = &fowlPlay_Billboard[i];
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
void fowlPlay_BillboardTileLoad(Gfx **gdl, FowlPlayImage *img, u8 fmt, u8 siz, u16 lines, u16 uls, u16 ult, u16 lrs, u16 lrt, u16 cms, u16 cmt, u16 masks, u16 maskt, s32 mode) {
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
s32 fowlPlay_BillboardDLBuild(FowlPlayBillboard *billboard) {
    FowlPlayImage info;
    Gfx *gfx;
    Gfx *buf;
    Gfx *start;
    FowlPlayImage *img;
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

    img = ((FowlPlaySprite *)billboard->sprite)->image;
    gfx = buf = HuMemAlloc(0x1000);
    gSPSegment(gfx++, 0x0C, img->data);
    gSPSegment(gfx++, 0x0E, billboard->vtx);
    start = gfx;
    gDPPipeSync(gfx++);
    switch (((FowlPlaySprite *)billboard->sprite)->bits) {
        case 4:
            siz = 0;
            if (((FowlPlaySprite *)billboard->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal16(gfx++, 0, ((FowlPlaySprite *)billboard->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 0;
            break;
        case 8:
            siz = 1;
            if (((FowlPlaySprite *)billboard->sprite)->type == 1) {
                fmt = 3;
                gDPSetTextureLUT(gfx++, G_TT_NONE);
            } else {
                fmt = 2;
                gDPLoadTLUT_pal256(gfx++, ((FowlPlaySprite *)billboard->sprite)->palette);
                gDPSetTextureLUT(gfx++, G_TT_RGBA16);
            }
            mode = 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((FowlPlaySprite *)billboard->sprite)->type == 1) ? 3 : 0;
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
    if (img->width % (16 >> siz) == 0 && (u32)((lines * img->width) << siz) <= 0x1000 && (fowlPlay_TexLineMax[img->width >> fowlPlay_TexelShift[siz]] >= lines || lines == fowlPlay_TexLineExact[img->width >> fowlPlay_TexelShift[siz]])) {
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
        fowlPlay_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, 0, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
        gSPVertex(gfx++, 0x0E000000, 5, 0);
        gSP2Triangles(gfx++, 0, 2, 4, 0, 2, 3, 4, 0);
        gSP2Triangles(gfx++, 0, 4, 1, 0, 4, 3, 1, 0);
    } else {
        for (i = 0; i < n; i++) {
            fowlPlay_BillboardTileLoad(&gfx, &info, fmt, siz, lines, 0, i * lines, img->width - 1, (i + 1) * lines - 1, shifts, shiftt, masks, maskt, mode);
            gSPVertex(gfx++, 0x0E000000 + i * 32, 4, 0);
            gSP2Triangles(gfx++, 0, 2, 3, 0, 0, 3, 1, 0);
        }
        if (rem != 0) {
            fowlPlay_BillboardTileLoad(&gfx, &info, fmt, siz, rem, 0, i * lines, img->width - 1, img->height - 1, shifts, shiftt, masks, maskt, mode);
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
s16 fowlPlay_BillboardCreate(s16 sprite, s32 flags) {
    FowlPlayBillboard *work;
    FowlPlayImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;
    s32 id;

    for (id = 0; id < fowlPlay_BillboardMax; id++) {
        if (fowlPlay_Billboard[id].sprite == NULL) {
            break;
        }
    }
    if (id == fowlPlay_BillboardMax) {
        return -1;
    }
    work = &fowlPlay_Billboard[id];
    work->sprite = D_800C9530_main[sprite];
    work->attr = flags;
    work->mode = 7;
    img = ((FowlPlaySprite *)work->sprite)->image;
    switch (((FowlPlaySprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 0;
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
    if ((s16)fowlPlay_BillboardDLBuild(work) == 0) {
        HuMemFree(work->vtx);
        id = -1;
    }
    return id;
}

// Give a billboard another sprite and rebuild it.
void fowlPlay_BillboardSpriteChange(s16 id, s16 sprite) {
    FowlPlayBillboard *work;
    FowlPlayImage *img;
    s32 fmt;
    s32 siz;
    s32 w;
    u32 lines;
    u32 n;
    u32 i;
    s32 rem;
    s32 j;

    work = &fowlPlay_Billboard[id];
    work->sprite = D_800C9530_main[sprite];
    img = ((FowlPlaySprite *)work->sprite)->image;
    HuMemFree(work->vtx);
    HuMemFree(work->dl);
    switch (((FowlPlaySprite *)work->sprite)->bits) {
        case 4:
            siz = 0;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 8:
            siz = 1;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 2;
            break;
        case 0x10:
            siz = 2;
            fmt = (((FowlPlaySprite *)work->sprite)->type == 1) ? 3 : 0;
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
    fowlPlay_BillboardDLBuild(work);
}

// Give a billboard another sprite of the same size.
void fowlPlay_BillboardSpriteSet(s16 id, s16 sprite) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->sprite = D_800C9530_main[sprite];
        work->alpha = 0x100;
        work->r = work->g = work->b = 0xFF;
        work->time = 0;
        work->frame = 0;
        work->speed = 1.0f;
    }
}

// Set the frame.
void fowlPlay_BillboardFrameSet(s16 id, s32 value) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->frame = value;
        work->time = 0;
    }
}

// Set the animation speed.
void fowlPlay_BillboardSpeedSet(s16 id, f32 value) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->speed = value;
    }
}

// Set the centre point.
void fowlPlay_BillboardCenterSet(s16 id, f32 x, f32 y, f32 z) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->attr |= 0x4000000;
        work->centerX = x;
        work->centerY = y;
        work->centerZ = z;
    }
}

// Set the depth of the centre point.
void fowlPlay_BillboardCenterZSet(s16 id, f32 value) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->centerZ = value;
    }
}

// Set the position.
void fowlPlay_BillboardPosSet(s16 id, f32 x, f32 y, f32 z) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->pos.x = x;
        work->pos.y = y;
        work->pos.z = z;
    }
}

// Move by an amount.
void fowlPlay_BillboardPosAdd(s16 id, f32 x, f32 y, f32 z) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->pos.x += x;
        work->pos.y += y;
        work->pos.z += z;
    }
}

// Set the scale.
void fowlPlay_BillboardScaleSet(s16 id, f32 x, f32 y, f32 z) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->scale.x = x;
        work->scale.y = y;
        work->scale.z = z;
    }
}

// Set the rotation.
void fowlPlay_BillboardRotSet(s16 id, f32 x, f32 y, f32 z) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->rot.x = x;
        work->rot.y = y;
        work->rot.z = z;
    }
}

// Turn attribute bits on.
void fowlPlay_BillboardAttrSet(s16 id, s32 flag) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->attr |= flag;
    }
}

// Turn attribute bits off.
void fowlPlay_BillboardAttrReset(s16 id, s32 flag) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->attr &= ~flag;
    }
}

// Get the attribute bits.
s32 fowlPlay_BillboardAttrGet(s16 id) {
    FowlPlayBillboard *entity;

    if (id != -1) {
        entity = &fowlPlay_Billboard[id];
        return entity->attr;
    }
}

// Set how it turns to the camera.
void fowlPlay_BillboardModeSet(s16 id, s32 value) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->mode = value;
    }
}

// Get a billboard.
FowlPlayBillboard *fowlPlay_BillboardGet(s16 id) {
    if (id == -1) {
        return NULL;
    }
    return &fowlPlay_Billboard[id];
}

// Get a billboard's vertices.
void *fowlPlay_BillboardVtxGet(s16 id) {
    FowlPlayBillboard *work;

    if (id == -1) {
        return NULL;
    }
    work = &fowlPlay_Billboard[id];
    return work->vtx;
}

// Set the size of a one strip billboard.
s32 fowlPlay_BillboardSizeSet(s16 id, s16 w, s16 h) {
    FowlPlayBillboard *entity;
    Vtx *vtx;

    if (id == -1) {
        return 0;
    }
    entity = &fowlPlay_Billboard[id];
    if (entity->vtxRows != 3) {
        return 0;
    }
    entity->attr |= 0x80000000;
    vtx = entity->vtx;
    vtx[4].v.ob[0] = w;
    vtx[4].v.ob[1] = -h;
    vtx[4].v.ob[2] = 0;
    vtx[4].v.tc[0] = w * 64;
    vtx[4].v.tc[1] = h * 64;
    return 1;
}

// Set the colour and transparency.
void fowlPlay_BillboardColorSet(s16 id, s32 r, s32 g, s32 b, u16 a) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->r = r;
        work->g = g;
        work->b = b;
        work->alpha = a;
    }
}

// Free a billboard.
void fowlPlay_BillboardKill(s16 id) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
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
void fowlPlay_BillboardDarkSet(s32 id, s32 dark) {
    FowlPlayBillboard *work;
    s32 i;

    work = &fowlPlay_Billboard[id];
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
void fowlPlay_BillboardFlipXSet(s32 id, s32 flip) {
    FowlPlayBillboard *work;
    s32 i;

    work = &fowlPlay_Billboard[id];
    if (flip) {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = ((FowlPlaySprite *)work->sprite)->image->width << 6;
            work->vtx[i * 2 + 1].v.tc[0] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows; i++) {
            work->vtx[i * 2].v.tc[0] = 0;
            work->vtx[i * 2 + 1].v.tc[0] = ((FowlPlaySprite *)work->sprite)->image->width << 6;
        }
    }
}

// Flip the picture top to bottom.
void fowlPlay_BillboardFlipYSet(s32 id, s32 vertical) {
    FowlPlayBillboard *work;
    s32 rem;
    s32 i;

    work = &fowlPlay_Billboard[id];
    rem = ((FowlPlaySprite *)work->sprite)->image->height - (work->vtxRows - 2) * (u8)work->stripLines;
    if (vertical) {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = ((FowlPlaySprite *)work->sprite)->image->height - i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.tc[1] = work->vtx[i * 2 + 1].v.tc[1] = 0;
        }
    } else {
        for (i = 0; i < work->vtxRows - 1; i++) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = i * (u8)work->stripLines;
        }
        if (rem != 0) {
            work->vtx[i * 2].v.ob[1] = work->vtx[i * 2 + 1].v.ob[1] = ((FowlPlaySprite *)work->sprite)->image->height;
        }
    }
}

// Set a function to run each frame.
void fowlPlay_BillboardFuncSet(s16 id, s32 value) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->func = value;
    }
}

// Set texture wrapping and rebuild.
void fowlPlay_BillboardWrapSet(s16 id, u8 maskS, u8 maskT, s32 flags) {
    FowlPlayBillboard *work;

    if (id != -1) {
        work = &fowlPlay_Billboard[id];
        work->maskS = maskS;
        work->maskT = maskT;
        work->attr |= flags;
        HuMemFree(work->dl);
        fowlPlay_BillboardDLBuild(work);
    }
}

// Switch every vertex to dark blue with no alpha, or back to white.
void fowlPlay_BillboardShadeSet(s16 id, s32 shade) {
    FowlPlayBillboard *entity;
    s32 i;
    s32 blue;

    if (id != -1) {
        entity = &fowlPlay_Billboard[id];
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

extern s32 fowlPlay_BufferNo;
extern void *fowlPlay_DrawBufferPos;
extern s32 fowlPlay_DrawBufferSize;

// Get this frame's drawing buffer.
void fowlPlay_BillboardBufferSwap(void) {
    FowlPlayBillboard *work;
    s32 i;

    fowlPlay_BufferNo++;
    if (fowlPlay_BufferNo >= 6) {
        fowlPlay_BufferNo = 0;
    }
    fowlPlay_DrawBufferSize = 0;
    for (i = 0; i < fowlPlay_BillboardMax; i++) {
        work = &fowlPlay_Billboard[i];
        if (work->sprite != NULL) {
            fowlPlay_DrawBufferSize += 0x40 + (work->gfxCount * 8 + work->vtxRows * 32);
        }
    }
    if (fowlPlay_DrawBuffer[fowlPlay_BufferNo] != NULL) {
        HuMemFree(fowlPlay_DrawBuffer[fowlPlay_BufferNo]);
    }
    if (fowlPlay_DrawBufferSize != 0) {
        fowlPlay_DrawBuffer[fowlPlay_BufferNo] = HuMemAlloc(fowlPlay_DrawBufferSize);
    } else {
        fowlPlay_DrawBuffer[fowlPlay_BufferNo] = NULL;
    }
    fowlPlay_DrawBufferPos = fowlPlay_DrawBuffer[fowlPlay_BufferNo];
}

typedef struct FowlPlayDrawCam {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ Vec pos;
    /* 0x1C */ Vec at;
    /* 0x28 */ Vec up;
} FowlPlayDrawCam; // sizeof 0x34
typedef struct FowlPlaySortNode {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ void *sprite;
    /* 0x0C */ struct FowlPlaySortNode *prev;
    /* 0x10 */ struct FowlPlaySortNode *next;
    /* 0x14 */ char unk14[0xC];
    /* 0x20 */ u16 alpha;
    /* 0x22 */ char unk22[6];
    /* 0x28 */ s32 attr;
    /* 0x2C */ char unk2C[0x14];
    /* 0x40 */ Vec pos;
    /* 0x4C */ char unk4C[0x18];
    /* 0x64 */ f32 depth;
} FowlPlaySortNode; // sizeof 0x68
extern FowlPlaySortNode fowlPlay_SortList;
extern FowlPlaySortNode fowlPlay_XluSortList;

// Sort the visible billboards by depth.
void fowlPlay_BillboardSort(FowlPlayDrawCam *cam, void *view) {
    FowlPlaySortNode tail1;
    FowlPlaySortNode tail2;
    u8 pad[0x400];
    f32 mtx[4][4];
    FowlPlaySortNode *node;
    FowlPlaySortNode *p;
    f32 xmin;
    f32 xmax;
    f32 zmin;
    f32 zmax;
    f64 z;
    s32 i;

    xmin = cam->at.x - 1920.0;
    xmax = cam->at.x + 1920.0;
    zmin = cam->at.z - 1920.0;
    zmax = cam->at.z + 1920.0;
    fowlPlay_SortList.depth = 0.0f;
    fowlPlay_XluSortList.depth = 99999.9f;
    tail1.depth = -99999.9f;
    tail2.depth = 0.0f;
    fowlPlay_XluSortList.prev = NULL;
    fowlPlay_SortList.prev = NULL;
    fowlPlay_SortList.next = &tail1;
    fowlPlay_XluSortList.next = &tail2;
    tail1.prev = &fowlPlay_SortList;
    tail2.prev = &fowlPlay_XluSortList;
    tail2.next = NULL;
    tail1.next = NULL;
    for (i = 0; i < fowlPlay_BillboardMax; i++) {
        node = (FowlPlaySortNode *)&fowlPlay_Billboard[i];
        if (node->sprite == NULL || (node->attr & 0x8000)) {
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
            p = &fowlPlay_XluSortList;
        } else {
            p = &fowlPlay_SortList;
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

typedef struct FowlPlayDrawEntry {
    /* 0x00 */ u32 seg;
    /* 0x04 */ char unk04[4];
    /* 0x08 */ u16 x;
    /* 0x0A */ u16 y;
} FowlPlayDrawEntry; // sizeof 0xC

typedef struct FowlPlayDrawModel {
    /* 0x00 */ FowlPlayDrawEntry *entries;
    /* 0x04 */ char unk04[0x14];
    /* 0x18 */ u16 flags;
} FowlPlayDrawModel;

typedef struct FowlPlayDrawNode {
    /* 0x00 */ Gfx *gfx;
    /* 0x04 */ void *vtx;
    /* 0x08 */ FowlPlayDrawModel *model;
    /* 0x0C */ char unk0C[4];
    /* 0x10 */ struct FowlPlayDrawNode *next;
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
} FowlPlayDrawNode;

extern FowlPlayDrawNode *fowlPlay_SortListNext;
extern FowlPlayDrawNode *fowlPlay_XluSortListNext;
void fowlPlay_DirToAngles(Vec *dir, f32 *out);
void fowlPlay_BillboardBufferSwap(void);
void fowlPlay_BillboardSort(FowlPlayDrawCam *, void *);
Gfx *fowlPlay_BillboardDLAdd(Gfx *, FowlPlayDrawNode *, void *, f32 *);
void fowlPlay_BillboardAnimUpdate(void);
extern s8 HmfPauseF;

// Draw all billboards for one camera.
void fowlPlay_BillboardDraw(Gfx **gfxp, s32 unused, FowlPlayDrawCam *cam) {
    u8 pad0[0x80];
    u8 mtx[0x140];
    f32 dirn[4];
    Vec dir;
    u8 pad[0x840];
    Gfx *gfx;
    FowlPlayDrawNode *node;

    gfx = *gfxp;
    guLookAtF(mtx, cam->pos.x, cam->pos.y, cam->pos.z, cam->at.x, cam->at.y, cam->at.z, cam->up.x, cam->up.y, cam->up.z);
    dir.x = cam->at.x - cam->pos.x;
    dir.y = cam->at.y - cam->pos.y;
    dir.z = cam->at.z - cam->pos.z;
    fowlPlay_DirToAngles(&dir, dirn);
    fowlPlay_BillboardBufferSwap();
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetTexturePersp(gfx++, G_TP_PERSP);
    gSPTexture(gfx++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
    gSPClearGeometryMode(gfx++, 0x060600);
    gSPSetGeometryMode(gfx++, 0x280004);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    fowlPlay_BillboardSort(cam, mtx);
    for (node = fowlPlay_SortListNext; node != NULL; node = node->next) {
        gfx = fowlPlay_BillboardDLAdd(gfx, node, mtx, dirn);
    }
    for (node = fowlPlay_XluSortListNext; node != NULL; node = node->next) {
        gfx = fowlPlay_BillboardDLAdd(gfx, node, mtx, dirn);
    }
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    *gfxp = gfx;
    if (!HmfPauseF) {
        fowlPlay_BillboardAnimUpdate();
    }
}

extern s16 fowlPlay_BillboardFilter[];
extern s16 fowlPlay_BillboardPerspective[];
extern s16 fowlPlay_BillboardAlphaMode[];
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
Gfx *fowlPlay_BillboardDLAdd(Gfx *gfx, FowlPlayDrawNode *node, void *view, f32 *dirn) {
    f32 s[4][4];
    f32 m[4][4];
    f32 mf[4][4];
    f32 tmp[4][4];
    FowlPlayDrawEntry *entry;
    u8 *vtx;
    Mtx *mtx;
    Gfx *dl;
    u16 mflags;
    s32 cc;
    s32 rm;

    entry = &node->model->entries[node->entry];
    PGD_W(0xE7000000, 0);
    PGD_W(0xE3001201, fowlPlay_BillboardPerspective[(node->flags >> 2) & 3]);
    PGD_W(0xE3001801, fowlPlay_BillboardFilter[(node->flags >> 4) & 3]);
    PGD_W(0xE2001E01, fowlPlay_BillboardAlphaMode[(node->flags >> 22) & 3]);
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
    vtx = fowlPlay_DrawBufferPos;
    mtx = (Mtx *)(vtx + node->nvtx * 32);
    dl = (Gfx *)(mtx + 1);
    fowlPlay_DrawBufferPos = dl + node->ngfx;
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
    switch (node->mode) {
        case 0:
            Hu3DMtxRotApply(m, node->rot.x, node->rot.y, node->rot.z);
            Hu3DMtxScaleApply(m, node->scale.x, node->scale.y, node->scale.z);
            break;
        case 2:
            Hu3DMtxRotApply(m, node->rot.x, node->rot.y + dirn[1], node->rot.z);
            Hu3DMtxScaleApply(m, node->scale.x, node->scale.y, node->scale.z);
            break;
        case 7:
            Hu3DMtxRotApply(m, node->rot.x, node->rot.y, node->rot.z);
            Hu3DMtxScaleApply(m, node->scale.x, node->scale.y, node->scale.z);
            s[0][0] = node->scale.x;
            s[1][1] = node->scale.y;
            s[2][2] = node->scale.z;
            s[3][3] = 1.0f;
            s[0][1] = s[0][2] = s[0][3] = s[1][0] = s[1][2] = s[1][3] = s[2][0] = s[2][1] = s[2][3] = s[3][0] = s[3][1] = s[3][2] = 0.0f;
            Hu3DMtxRotCancel(m, tmp);
            Hu3DMtxCat(s, tmp, m);
            break;
        case 1:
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

typedef struct FowlPlayAnimData {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ u16 frameNum;
} FowlPlayAnimData;

typedef struct FowlPlayAnimEnt {
    /* 0x00 */ char unk00[8];
    /* 0x08 */ FowlPlayAnimData *anim;
    /* 0x0C */ char unk0C[8];
    /* 0x14 */ void (*func)(struct FowlPlayAnimEnt *);
    /* 0x18 */ char unk18[0xC];
    /* 0x24 */ s16 frame;
    /* 0x26 */ char unk26[2];
    /* 0x28 */ s32 attr;
    /* 0x2C */ f32 time;
    /* 0x30 */ f32 speed;
    /* 0x34 */ char unk34[0x34];
} FowlPlayAnimEnt; // sizeof 0x68

void fowlPlay_BillboardKill(s16);

// Advance the billboard animations.
void fowlPlay_BillboardAnimUpdate(void) {
    FowlPlayAnimEnt *ent;
    FowlPlayAnimData *anim;
    s32 i;
    s32 num;

    for (i = 0; i < fowlPlay_BillboardMax; i++) {
        ent = (FowlPlayAnimEnt *)&fowlPlay_Billboard[i];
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
                            fowlPlay_BillboardKill(i);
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
void fowlPlay_BillboardKillAll(void) {
    s32 i;

    for (i = 0; i < fowlPlay_BillboardMax; i++) {
        fowlPlay_BillboardKill(i);
    }
    for (i = 0; i < 6; i++) {
        if (fowlPlay_DrawBuffer[i] != NULL) {
            HuMemFree(fowlPlay_DrawBuffer[i]);
        }
    }
    HuMemFree(fowlPlay_Billboard);
}
