#include "common.h"
#include "overlays/minigame.h"
#include "eatsaPizza.h"

extern s16 D_800EBE28_minigame;
extern omObjData *D_800EC1C0_minigame[];
void MgStageObjSet(s32);
void eatsaPizza_BackCreate(omObjData *);
void eatsaPizza_PizzaCreate(omObjData *);

extern u32 eatsaPizza_RandSeed;

extern f32 eatsaPizza_FovTan;
extern f32 eatsaPizza_ViewMtx[4][4];
extern f32 eatsaPizza_ViewInvMtx[4][4];
void eatsaPizza_MtxInvert(f32 (*)[4], f32 (*)[4]);

void eatsaPizza_PlayerInit(omObjData *);

extern u8 D_800EBEB0_minigame[];
s32 omCameraViewAdd(void);
void Hu3DGridHitListInit(void *, s32);
void func_800E1804_minigame(void);
void eatsaPizza_CameraSet(omObjData *);
void eatsaPizza_GameObjsCreate(void);
void eatsaPizza_PlayersCreate(void);

extern s16 eatsaPizza_PizzaSpr[2];
extern s16 eatsaPizza_BiteSpr[2];
extern s16 eatsaPizza_PizzaGrps[3];
extern s16 eatsaPizza_CrumbUsedF[16];
extern s16 eatsaPizza_ToppingsLeft[];
extern s16 eatsaPizza_PizzaPixels[2];
void eatsaPizza_CrumbUpdate(void);

struct EatsaPizzaCrumbSrc;
s16 eatsaPizza_CrumbSpawn(u16 color, struct EatsaPizzaCrumbSrc *topping);

// Entry point: set up a top-down screen, the players and the pizza.
void eatsaPizza_OvlEntry(void) {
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
    Hu3DCamSetPerspective(0, 5.0f, 80.0f, 4000.0f);
    func_800E1804_minigame();
    eatsaPizza_CameraSet(obj);
    eatsaPizza_GameObjsCreate();
    eatsaPizza_PlayersCreate();
    Hu3DBGColorSet(0, 0, 0);
    WipeCreateIn(0xFF, 0x10);
}

// Aim the camera straight down and keep its matrices for the screen conversions.
void eatsaPizza_CameraSet(omObjData *obj) {
    HuCamera *camera;

    CZoom = 2000.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = -100.0f;
    omOutView(obj);
    camera = gCameraList;
    eatsaPizza_FovTan = sindf(camera->fov[0] / 2.0) / cosdf(camera->fov[0] / 2.0);
    guMtxL2F(eatsaPizza_ViewMtx, &camera->mtxs[0].lookAtMtx);
    guMtxL2F(eatsaPizza_ViewInvMtx, &camera->mtxs[0].lookAtMtx);
    eatsaPizza_MtxInvert(eatsaPizza_ViewInvMtx, eatsaPizza_ViewInvMtx);
}

// Multiply a vector by the rotation part of a matrix.
void eatsaPizza_VecRotate(HuMtx4F mtx, f32 x, f32 y, f32 z, Vec *out) {
    out->x = x * mtx[0][0] + y * mtx[1][0] + z * mtx[2][0];
    out->y = x * mtx[0][1] + y * mtx[1][1] + z * mtx[2][1];
    out->z = x * mtx[0][2] + y * mtx[1][2] + z * mtx[2][2];
}

// Invert a camera matrix.
void eatsaPizza_MtxInvert(HuMtx4F src, HuMtx4F dst) {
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
        eatsaPizza_VecRotate(dst, -m[3][0], -m[3][1], -m[3][2], (Vec *)dst[3]);
    }
}

void func_8007DFE0_main(void *, f32, f32, f32);
void func_8007DE20_main(void *, void *, void *);

// Screen position, from the middle, of a point in the world.
void eatsaPizza_WorldToScreen(Vec *in, Vec2f *out) {
    f32 mtx[4][4];
    f32 s;

    func_8007DFE0_main(mtx, in->x, in->y, in->z);
    func_8007DE20_main(mtx, eatsaPizza_ViewMtx, mtx);
    s = __builtin_fabs(mtx[3][2] * eatsaPizza_FovTan);
    if (s != 0.0) {
        out->x = mtx[3][0] * 160.0f / s / 1.3333334f;
        out->y = -mtx[3][1] * 120.0f / s;
    }
}

extern f32 eatsaPizza_ViewZ;
void func_8007DFE0_main(void *, f32, f32, f32);
void func_8007DE20_main(void *, void *, void *);

// World position of a point on the screen, given from the middle.
void eatsaPizza_ScreenToWorld(f32 x, f32 y, f32 z, Vec *out) {
    f32 mtx[4][4];
    f32 d;
    f32 s;

    d = z + eatsaPizza_ViewZ;
    s = __builtin_fabsf(d * eatsaPizza_FovTan);
    x = 2.0f * x * s * 1.3333334f;
    func_8007DFE0_main(mtx, x / 320.0f, -(2.0f * y * s / 240.0f), d);
    func_8007DE20_main(mtx, eatsaPizza_ViewInvMtx, mtx);
    out->x = mtx[3][0];
    out->y = mtx[3][1];
    out->z = mtx[3][2];
}

// Create the four player objects.
void eatsaPizza_PlayersCreate(void) {
    s32 i;

    MgPhysicsInit();
    D_800EC280_minigame = 0;
    for (i = 0; i < 4; i++) {
        D_800EC598_minigame[D_800EC280_minigame++] = omAddObj(2, 11, 50, -1, eatsaPizza_PlayerInit);
    }
}

typedef struct PizzaSetupCursor {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 prevX;
    /* 0x10 */ f32 prevY;
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 comAngle;
    /* 0x1C */ f32 radius;
    /* 0x20 */ s16 col;
    /* 0x22 */ s16 row;
    /* 0x24 */ s16 prevCol;
    /* 0x26 */ s16 prevRow;
    /* 0x28 */ s16 turnTimer;
    /* 0x2A */ s16 pushedFrames;
    /* 0x2C */ u32 winVoice;
    /* 0x30 */ u8 player;
    /* 0x31 */ u8 dif;
    /* 0x32 */ u8 side;
    /* 0x33 */ u8 slot;
    /* 0x34 */ u8 winF;
    /* 0x35 */ u8 com;
    /* 0x36 */ u8 moveTimer;
    /* 0x37 */ u8 biteTimer;
} PizzaSetupCursor;

typedef struct PizzaMotion {
    /* 0x00 */ s16 unk00;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ char unk04[8];
} PizzaMotion; // sizeof 0xC

typedef struct PizzaSetupWork {
    /* 0x000 */ char unk00[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ char unk40[0xC];
    /* 0x04C */ f32 unk4C;
    /* 0x050 */ char unk50[2];
    /* 0x052 */ u8 unk52;
    /* 0x053 */ char unk53[4];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk58;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk5A[0x42];
    /* 0x09C */ f32 unk9C;
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ f32 unkA4;
    /* 0x0A8 */ char unkA8[4];
    /* 0x0AC */ f32 scale;    // model scale, by character model
    /* 0x0B0 */ char unkB0[4];
    /* 0x0B4 */ f32 unkB4;
    /* 0x0B8 */ char unkB8[0x14];
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ u16 unkD0;
    /* 0x0D2 */ char unkD2[0x16];
    /* 0x0E8 */ PizzaMotion *motion;
    /* 0x0EC */ char unkEC[0x6C];
    /* 0x158 */ PizzaSetupCursor *cursor;
} PizzaSetupWork; // sizeof 0x15C

typedef struct PizzaPos {
    s16 x;
    s16 y;
    s16 z;
} PizzaPos;

extern s32 D_800A178C_main[][6];
extern u8 eatsaPizza_PlayerOrder[][2];
extern u8 eatsaPizza_PlayerNo;
extern u8 eatsaPizza_SideCount[];
extern PizzaPos eatsaPizza_StartSpots[];
extern f32 eatsaPizza_StartRots[];
extern PizzaSetupCursor *eatsaPizza_Cursors[][2];
void eatsaPizza_PlayerDataAlloc(omObjData *obj, u32 file, s32 index, u16 player, u16 attr);
void eatsaPizza_PlayerUpdate(omObjData *obj);

// Place a player on their team's half of the pizza and load their motions.
void eatsaPizza_PlayerInit(omObjData *obj) {
    PizzaSetupWork *data;
    PizzaSetupCursor *c;
    u8 player;
    u8 group;
    s8 chr;
    s32 m0;
    s32 m1;

    player = eatsaPizza_PlayerOrder[eatsaPizza_PlayerNo][0];
    group = GwPlayer[player].group;
    chr = GwPlayer[player].chr;
    m0 = D_800A178C_main[chr][0];
    m1 = D_800A178C_main[chr][1];
    MgShadowTypeSet(1);
    eatsaPizza_PlayerDataAlloc(obj, m0, m1, player, 0x2D9);
    data = obj->data;
    obj->trans.x = eatsaPizza_StartSpots[group * 2 + eatsaPizza_SideCount[group]].x;
    obj->trans.y = eatsaPizza_StartSpots[group * 2 + eatsaPizza_SideCount[group]].y;
    obj->trans.z = eatsaPizza_StartSpots[group * 2 + eatsaPizza_SideCount[group]].z;
    obj->rot.x = 90.0f;
    obj->rot.z = eatsaPizza_StartRots[group * 2 + eatsaPizza_SideCount[group]];
    data->angle = obj->rot.z + 180.0;
    obj->scale.x = obj->scale.y = obj->scale.z = data->scale * 0.15;
    Hu3DModelPosSet(obj->model[0], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelPosSet(obj->model[1], obj->trans.x, obj->trans.y, obj->trans.z);
    Hu3DModelRotSet(obj->model[0], obj->rot.x, obj->rot.y, obj->rot.z);
    Hu3DModelScaleSet(obj->model[0], obj->scale.x, obj->scale.y, obj->scale.z);
    c = data->cursor;
    c->player = player;
    c->side = group;
    c->slot = eatsaPizza_SideCount[group];
    c->comAngle = c->angle = data->angle;
    c->com = GwPlayer[player].stat & 1;
    c->dif = GwPlayer[player].cpu_difficulty;
    c->winVoice = m0 | 0x4E;
    c->winF = 0;
    c->moveTimer = 0;
    c->radius = 11.0f;
    c->x = obj->trans.x;
    c->y = obj->trans.y;
    c->z = obj->trans.z;
    c->prevCol = c->prevRow = -1;
    c->turnTimer = 8;
    c->pushedFrames = 0;
    eatsaPizza_Cursors[group][eatsaPizza_SideCount[group]] = c;
    obj->model[3] = ModelRead3(3, 0x2DD);
    obj->model[4] = ModelRead3(4, 0x2DD);
    obj->model[6] = ModelRead3(5, 0x2DD);
    obj->model[5] = ModelRead3(6, 0x2DD);
    obj->model[7] = ModelRead3(8, 0x2DD);
    obj->model[8] = ModelRead3(7, 0x2DD);
    obj->func = eatsaPizza_PlayerUpdate;
    MgPlayerMotionRegisterData(obj, 0, HuCharDataIdGet(chr, 0), 1, 0);
    MgPlayerMotionRegisterData(obj, 0x10, HuCharDataIdGet(chr, 0x3E), 1, 0);
    MgPlayerMotionRegisterData(obj, 0xD, HuCharDataIdGet(chr, 0x4E), 2, 0x78);
    MgPlayerMotionRegisterData(obj, 0xE, HuCharDataIdGet(chr, 0x3A), 2, 0x3C);
    MgPlayerMotionSet(obj, 0);
    eatsaPizza_PlayerNo++;
    eatsaPizza_SideCount[group]++;
}

void MgPlayerRadiusSet(omObjData *, f32);
void MgPlayerHeightSet(omObjData *, f32);
void MgPlayerPunchReachSet(omObjData *, f32);
void MgPlayerFallSpeedSet(omObjData *, f32);

// Allocate a player's data and model.
void eatsaPizza_PlayerDataAlloc(omObjData *obj, u32 file, s32 index, u16 player, u16 attr) {
    PizzaSetupWork *work;
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        obj->model[i] = 0;
    }
    obj->data = HuMemAllocTag(sizeof(PizzaSetupWork), 31000);
    memset(obj->data, 0, sizeof(PizzaSetupWork));
    work = obj->data;
    work->motion = HuMemAllocTag(obj->mtncnt * sizeof(PizzaMotion), 31000);
    memset(work->motion, 0, obj->mtncnt * sizeof(PizzaMotion));
    work->cursor = HuMemAllocTag(sizeof(PizzaSetupCursor), 31000);
    memset(work->cursor, 0, sizeof(PizzaSetupCursor));
    obj->model[0] = ModelRead3(file | index, attr);
    for (i = 0; i < obj->mtncnt; i++) {
        obj->motion[i] = -1;
    }
    for (i = 0; i < obj->mtncnt; i++) {
        work->motion[i].unk00 = work->motion[i].unk02 = 0;
    }
    work->pad = GwPlayer[player].pad;
    work->unk52 = 0;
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

typedef struct PizzaCursor {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 prevX;
    /* 0x10 */ f32 prevY;
    /* 0x14 */ f32 angle;
    /* 0x18 */ f32 comAngle;
    /* 0x1C */ char unk1C[4];   // radius
    /* 0x20 */ s16 col;
    /* 0x22 */ s16 row;
    /* 0x24 */ s16 prevCol;
    /* 0x26 */ s16 prevRow;
    /* 0x28 */ char unk28[4];
    /* 0x2C */ u32 winVoice;
    /* 0x30 */ u8 player;
    /* 0x31 */ char unk31;
    /* 0x32 */ u8 side;
    /* 0x33 */ char unk33;
    /* 0x34 */ u8 winF;
    /* 0x35 */ u8 com;
    /* 0x36 */ u8 moveTimer;
    /* 0x37 */ u8 biteTimer;
} PizzaCursor;

typedef struct PizzaPlayerWork {
    /* 0x000 */ char unk00[0x3C];
    /* 0x03C */ f32 angle;
    /* 0x040 */ f32 speed;
    /* 0x044 */ char unk44[0x13];
    /* 0x057 */ u8 pad;
    /* 0x058 */ char unk58;
    /* 0x059 */ s8 player;
    /* 0x05A */ char unk5A[0x8E];
    /* 0x0E8 */ void *motion;
    /* 0x0EC */ char unkEC[0x6C];
    /* 0x158 */ PizzaCursor *cursor;
} PizzaPlayerWork;

extern s16 eatsaPizza_State;
s32 MgPlayerStateGet();
u32 MgStickSmooth(omObjData *, s8, s8);
void eatsaPizza_ScreenToWorld(f32, f32, f32, Vec *);
u16 eatsaPizza_CpuPlay(omObjData *);
void eatsaPizza_PlayerPush(omObjData *);
void eatsaPizza_PlayerBlock(omObjData *);
s32 eatsaPizza_PlayerBite(omObjData *);

// Per frame: move by stick or CPU, bite on A, then cheer or slump at the end.
void eatsaPizza_PlayerUpdate(omObjData *obj) {
    f32 pos[11];
    u16 btn;
    PizzaPlayerWork *w;
    PizzaCursor *c;
    f32 cur;
    u16 hit;
    u16 mode;
    s8 pad;
    s16 sx;
    s16 sy;
    u32 stick;
    f32 dist;
    f32 target;
    u16 res;

    btn = 0;
    w = obj->data;
    c = w->cursor;
    cur = w->angle;
    hit = 0;
    mode = MgPlayerStateGet();
    c->col = (s16)(c->x + 160.0f) >> 5;
    c->row = ((s16)(c->y + 120.0f) - 8) >> 5;
    if (c->col >= 5) {
        c->col -= 5;
    }
    switch (eatsaPizza_State) {
        case EATSA_PLAY:
            c = w->cursor;
            pad = w->pad;
            if (mode == 2) {
                MgPlayerMotionSet(obj, 16);
            }
            if (c->com == 0) {
                stick = MgStickSmooth(obj, D_800CBB6E_main[pad], D_800D20A1_main[pad]);
                sx = stick >> 16;
                sy = stick;
                btn = D_800D5558_main[pad];
                c->prevCol = c->col;
                c->prevRow = c->row;
            } else {
                btn = eatsaPizza_CpuPlay(obj);
                sy = 48;
                sx = 48;
            }
            c->prevX = c->x;
            c->prevY = c->y;
            if (fabs(sx) < 16.0) {
                sx = 0;
            }
            if (fabs(sy) < 16.0) {
                sy = 0;
            }
            dist = sqrtf(sx * sx + sy * sy);
            w->speed = dist / 6.0;
            if (w->speed > 16.0) {
                w->speed = 16.0f;
            }
            if (w->speed != 0.0) {
                if (mode == 2) {
                    MgPlayerMotionSet(obj, 16);
                }
                if (c->com == 0) {
                    target = atan2df(sx, -sy) + 180.0;
                } else {
                    target = c->comAngle;
                }
                if (target >= 360.0) {
                    target -= 360.0;
                }
                if (target != cur) {
                    if ((target - cur < -180.0f && target - cur < 0.0f) || (target - cur < 180.0f && target - cur > 0.0f)) {
                        cur += 20.0f;
                        if ((target - cur > -180.0f && target - cur < 0.0f) || (target - cur > 180.0f && target - cur > 0.0f)) {
                            cur = target;
                        }
                        if (cur > 360.0) {
                            cur -= 360.0;
                        }
                    } else {
                        cur -= 20.0f;
                        if ((target - cur < -180.0f && target - cur < 0.0f) || (target - cur < 180.0f && target - cur > 0.0f)) {
                            cur = target;
                        }
                        if (cur < 0.0) {
                            cur += 360.0;
                        }
                    }
                }
                w->angle = cur;
                c->angle = cur;
                obj->rot.z = cur - 180.0;
                if (HmfModelData[obj->model[0]].unk40 == 0.0) {
                    hit = 1;
                }
                c->moveTimer = 4;
                c->x -= sindf(target) * w->speed * 0.1;
                c->y -= cosdf(target) * w->speed * 0.1;
            }
            if (c->biteTimer != 0) {
                Hu3DMotionSpeedSet(obj->model[0], 1.0f);
                c->biteTimer--;
            } else {
                Hu3DMotionSpeedSet(obj->model[0], w->speed * 0.075);
            }
            break;
        case EATSA_INTRO:
        case EATSA_START:
            break;
        case EATSA_JUDGE:
        case EATSA_RESULT:
            MgPlayerMotionSet(obj, 0);
            Hu3DMotionSpeedSet(obj->model[0], 1.0f);
            c->moveTimer = 2;
            break;
        case EATSA_RESULT_END:
            if (c->moveTimer != 0) {
                if (c->winF != 0) {
                    MgPlayerMotionSet(obj, 13);
                    CharVoicePlayPanPlayer(c->winVoice, c->side * 40 + 44, c->player);
                    GwPlayer[w->player].bonusCoin += 10;
                } else {
                    MgPlayerMotionSet(obj, 14);
                }
            }
            break;
        case EATSA_FADE:
            if (w != NULL) {
                HuMemFree(w->motion);
                HuMemFree(w->cursor);
                HuMemFree(w);
                obj->data = NULL;
                obj->func = NULL;
            }
        case EATSA_EXIT:
            return;
    }
    if (btn & 0x8000) {
        res = eatsaPizza_PlayerBite(obj);
        if (res) {
            hit = res;
        }
        if (c->biteTimer == 0) {
            c->biteTimer = 16;
        }
    }
    if (hit == 1) {
        CharFXPlay(0x1F, GwPlayer[w->player].chr);
    } else if (hit == 3) {
        CharFXPlay(0x350, GwPlayer[w->player].chr);
    } else if (hit == 2) {
        CharFXPlay(0x347, GwPlayer[w->player].chr);
    }
    if (c->moveTimer != 0) {
        c->moveTimer--;
        eatsaPizza_PlayerPush(obj);
        eatsaPizza_PlayerBlock(obj);
    }
    if (c->side == 0) {
        if (c->x < -144.0f) {
            c->x = -144.0f;
        }
        if (c->x > -16.0f) {
            c->x = -16.0f;
        }
    } else {
        if (c->x < 16.0f) {
            c->x = 16.0f;
        }
        if (c->x > 144.0f) {
            c->x = 144.0f;
        }
    }
    if (c->y < -104.0f) {
        c->y = -104.0f;
    }
    if (c->y > 104.0f) {
        c->y = 104.0f;
    }
    eatsaPizza_ScreenToWorld(c->x, c->y, c->z, (Vec *)pos);
    obj->trans.x = pos[0];
    obj->trans.y = pos[1];
    MgPlayerMotionUpdate(obj);
}

extern s16 eatsaPizza_ToppingSpr[];
extern s16 eatsaPizza_CellToppings[][5][7];
u32 eatsaPizza_Rand(void);
void *eatsaPizza_SprBmpGet(s16, s16);
void eatsaPizza_PlayerDataGet(omObjData *obj, func_800E1BA8_minigame_ObjData **workOut, s32 *cursorOut);
f32 atan2df(f32 y, f32 x);
int abs(int);

// CPU: head for the nearest toppings and press A.
u16 eatsaPizza_CpuPlay(omObjData *obj) {
    PizzaSetupWork *data;
    PizzaSetupCursor *cur;
    s16 col;
    s16 row;
    s16 bestCol;
    s16 bestRow;
    u16 prevCol;
    u16 prevRow;
    u16 ret;
    u16 found;
    u16 *img;
    f32 tx;
    f32 ty;
    f32 a;
    f32 dx;
    f32 dy;
    f32 d;
    f32 best;
    f32 bx;
    f32 by;
    s16 x;
    s16 y;
    s32 t;
    s32 i;
    s32 j;
    s32 r;
    s32 m;
    s16 v;

    found = 0;
    best = 65536.0f;
    eatsaPizza_PlayerDataGet(obj, (func_800E1BA8_minigame_ObjData **)&data, (s32 *)&cur);
    // Press A now and then; higher difficulty presses more often.
    ret = ((s32)eatsaPizza_Rand() % (9 - cur->dif * 2) == 0) << 15;
    // Turn away after being pushed for a few frames.
    if (cur->pushedFrames >= 4) {
        a = cur->comAngle + 60.0 - (s32)((eatsaPizza_Rand() & 1) * 120);
        if (a > 360.0) {
            a -= 360.0;
        }
        if (a < 0.0) {
            a += 360.0;
        }
        cur->comAngle = a;
        cur->turnTimer = (eatsaPizza_Rand() & 7) + 5;
    }
    if (data->angle != cur->comAngle) {
        return ret;
    }
    if (--cur->turnTimer != 0) {
        return ret;
    }
    if (cur->side != 0) {
        tx = cur->x;
    } else {
        tx = cur->x + 160.0f;
    }
    a = data->angle + (f32)(s32)(eatsaPizza_Rand() - 0x8000) * (1.0 / 32768.0) * 20.0;
    tx = tx - (sindf(a) * 4.0);
    ty = (cur->y + 120.0f) - (cosdf(a) * 4.0);
    if (cur->prevCol == -1 || cur->prevRow == -1) {
        cur->prevCol = cur->col;
        cur->prevRow = cur->row;
    }
    col = cur->prevCol;
    row = cur->prevRow;
    // Head for the nearest topping pixel in the current cell, or else pick the closest
    // cell with toppings that the teammate has not chosen.
    if (eatsaPizza_CellToppings[cur->side][col][row] != 0) {
        // The do-while is needed to match (register allocation).
        do {
            img = eatsaPizza_SprBmpGet(eatsaPizza_ToppingSpr[cur->side], 0);
            for (j = 0; j < 32; j++) {
                t = j + 8;
                y = (row << 5) + t;
                for (i = 0; i < 32; i++) {
                    x = (col << 5) + i;
                    if (img[(u16)(x + y * 160)] & 1) {
                        dx = tx - x;
                        dy = ty - y;
                        d = sqrtf(dx * dx + dy * dy);
                        if (!(best < d)) {
                            cur->turnTimer = (eatsaPizza_Rand() & 3) + 3;
                            best = d;
                            bx = x;
                            by = y;
                        }
                    }
                }
            }
        } while (0);
    } else {
        r = eatsaPizza_Rand() & 1;
        while ((++r) < 7) {
            prevCol = eatsaPizza_Cursors[cur->side][cur->slot ^ 1]->prevCol;
            prevRow = eatsaPizza_Cursors[cur->side][cur->slot ^ 1]->prevRow;
            for (i = r; i >= -r; i--) {
                j = r - abs(i);
                for (m = 0; m < 2; m++, j = -j) {
                    x = col - i;
                    y = row - j;
                    if (x < 0 || y < 0 || x >= 5 || y >= 7 || (x == (s16)prevCol && y == (s16)prevRow)) {
                        continue;
                    }
                    dx = (tx - (x << 5)) + 16.0f;
                    dy = (ty - (y << 5)) + 24.0f;
                    d = sqrtf(dx * dx + dy * dy);
                    if (!(best < d)) {
                        v = eatsaPizza_CellToppings[cur->side][x][y];
                        if (v != 0) {
                            best = d;
                            found = v;
                            bestCol = x;
                            bestRow = y;
                        }
                    }
                }
            }
            if (found != 0) {
                break;
            }
        }
        if (found != 0) {
            cur->prevCol = bestCol;
            cur->prevRow = bestRow;
        } else {
            cur->prevCol = prevCol;
            cur->prevRow = prevRow;
        }
        bx = (bestCol << 5) + 16;
        by = (bestRow << 5) + 24;
        cur->turnTimer = (eatsaPizza_Rand() & 7) + 5;
    }
    a = atan2df(tx - bx, ty - by);
    if (a > 360.0) {
        a -= 360.0;
    }
    if (a < 0.0) {
        a += 360.0;
    }
    cur->comAngle = a;
    return ret;
}

// Push this player out of any other player they overlap.
void eatsaPizza_PlayerPush(omObjData *obj) {
    PizzaSetupWork *data;
    PizzaSetupCursor *cur;
    PizzaSetupWork *otherData;
    PizzaSetupCursor *other;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 size;
    f32 otherSize;
    s32 hits;
    s32 i;
    s32 j;

    hits = 0;
    eatsaPizza_PlayerDataGet(obj, (func_800E1BA8_minigame_ObjData **)&data, (s32 *)&cur);
    size = cur->radius;
    for (i = 0, j = 0; i < 4; i++, j++) {
        if (data->player != j) {
            eatsaPizza_PlayerDataGet(D_800EC598_minigame[i], (func_800E1BA8_minigame_ObjData **)&otherData, (s32 *)&other);
            dx = other->x - cur->x;
            dy = other->y - cur->y;
            otherSize = other->radius;
            dist = sqrtf(dx * dx + dy * dy);
            if (dist < size + otherSize) {
                if (dist != 0.0) {
                    dx /= dist;
                    dy /= dist;
                }
                dist = size + otherSize - dist;
                cur->x -= dx * dist;
                cur->y -= dy * dist;
                hits++;
            }
        }
    }
    if (hits != 0) {
        cur->pushedFrames++;
    } else {
        cur->pushedFrames = 0;
    }
}

// Stop the player moving into pizza that has not been eaten yet.
void eatsaPizza_PlayerBlock(omObjData *obj) {
    PizzaSetupWork *data;
    PizzaSetupCursor *cur;
    u8 *mask;
    f32 best;
    f32 bx;
    f32 by;
    f32 cx;
    f32 cy;
    f32 dx;
    f32 dy;
    f32 d;
    s32 hits;
    s32 ofs;
    s32 x;
    s32 y;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;
    u8 v;

    best = bx = by = 65535.0f;
    hits = 0;
    eatsaPizza_PlayerDataGet(obj, (func_800E1BA8_minigame_ObjData **)&data, (s32 *)&cur);
    mask = eatsaPizza_SprBmpGet(eatsaPizza_PizzaSpr[cur->side], 0);
    cx = cur->x + 160.0f;
    cy = cur->y + 120.0f;
    y0 = cy - 16.0f;
    if (y0 < 0) {
        y0 = 0;
    }
    y1 = cy + 16.0f;
    if (y1 > 240) {
        y1 = 240;
    }
    x0 = cx - 16.0f;
    if (x0 < 0) {
        x0 = 0;
    }
    x1 = cx + 16.0f;
    if (x1 > 320) {
        x1 = 320;
    }
    if (cur->side == 1) {
        cx -= 160.0f;
        x0 -= 160;
        x1 -= 160;
    }
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            v = mask[(y * 160 + x) >> 1];
            if ((x & 1) ? (v & 0xF0) : (v & 0xF)) {
                dx = x - cx;
                dy = y - cy;
                d = sqrtf(dx * dx + dy * dy);
                if (!(best < d)) {
                    best = d;
                    ofs = cur->side * 160 - 160;
                    bx = x + ofs;
                    by = y - 120;
                    hits++;
                }
            }
        }
    }
    if (hits != 0 && best < cur->radius) {
        dx = bx - cur->prevX;
        dy = by - cur->prevY;
        d = sqrtf(dx * dx + dy * dy);
        if (d != 0.0) {
            dx /= d;
            dy /= d;
            cur->x = bx - dx * cur->radius;
            cur->y = by - dy * cur->radius;
        }
    }
}

// Eat away the pizza in front of the player and count the toppings removed.
s32 eatsaPizza_PlayerBite(omObjData *obj) {
    PizzaSetupWork *data;
    PizzaSetupCursor *cur;
    u16 color;
    u16 *img;
    u8 *mask;
    u8 *brush;
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
    s16 cx;
    s16 cy;
    s32 x;
    s32 y;
    s16 ret;
    s32 bx;
    s32 by;
    s32 stat;
    s32 p;
    s32 q;
    s16 n;
    u8 a;
    u8 b;
    u8 v;
    u8 w;

    // always 0 (stat is not used again), but the test is needed to match
    stat = obj->stat;
    ret = (stat & 1) > 1;
    eatsaPizza_PlayerDataGet(obj, (func_800E1BA8_minigame_ObjData **)&data, (s32 *)&cur);
    img = eatsaPizza_SprBmpGet(eatsaPizza_ToppingSpr[cur->side], 0);
    mask = eatsaPizza_SprBmpGet(eatsaPizza_PizzaSpr[cur->side], 0);
    brush = eatsaPizza_SprBmpGet(eatsaPizza_BiteSpr[0], 0);
    if (cur->side != 0) {
        cx = cur->x - 2.0 * sindf(data->angle);
    } else {
        cx = cur->x + 160.0 - 2.0 * sindf(data->angle);
    }
    cy = cur->y + 120.0 - 2.0 * cosdf(data->angle);
    y0 = cy - 16;
    if (y0 < 0) {
        y0 = 0;
    }
    y1 = cy + 16;
    if (y1 > 240) {
        y1 = 240;
    }
    x0 = cx - 16;
    if (x0 < 0) {
        x0 = 0;
    }
    x1 = cx + 16;
    if (x1 > 320) {
        x1 = 320;
    }
    if (x0 & 1) {
        x0++;
    }
    for (y = y0, by = 0; y < y1; y++, by++) {
        for (x = x0, bx = 0; x < x1; x++, bx++) {
            p = (y * 160 + x) >> 1;
            if (y & 1) {
                q = ((y - 1) * 160 + x) >> 1;
            } else {
                q = ((y + 1) * 160 + x) >> 1;
            }
            if (img[(p << 1) + (x & 1)] & 1) {
                v = mask[p];
                if (bx & 1) {
                    w = brush[(by * 32 + bx) >> 1];
                    b = w & 0xF;
                    a = v & 0xF;
                    if (a != 0 && (w & 0xF) != 0 && !(w & 8)) {
                        if (a >= 4) {
                            omVibrate(data->player, 5, 0, 5);
                            ret |= 0x8000;
                        }
                        v -= b;
                    }
                } else {
                    w = brush[(by * 32 + bx) >> 1];
                    b = w & 0xF0;
                    a = v & 0xF0;
                    if (a != 0 && (w & 0xF0) != 0 && !(w & 0x80)) {
                        if (a >= 0x40) {
                            omVibrate(data->player, 5, 0, 5);
                            ret |= 0x8000;
                        }
                        v -= b;
                    }
                }
                mask[p] = v;
                if (mask[p] == 0 && mask[q] == 0) {
                    ret++;
                    n = 0;
                    if (img[p * 2] & 1) {
                        n++;
                    }
                    if (img[p * 2 + 1] & 1) {
                        n++;
                    }
                    if (img[q * 2] & 1) {
                        n++;
                    }
                    if (img[q * 2 + 1] & 1) {
                        n++;
                    }
                    color = img[p * 2] &= 0xFFFE;
                    img[p * 2 + 1] &= 0xFFFE;
                    img[q * 2] &= 0xFFFE;
                    img[q * 2 + 1] &= 0xFFFE;
                    eatsaPizza_ToppingsLeft[cur->side] -= n;
                    eatsaPizza_CellToppings[cur->side][x >> 5][(y - 8) >> 5] -= n;
                }
            }
        }
    }
    if (ret != 0) {
        eatsaPizza_CrumbSpawn(color, (struct EatsaPizzaCrumbSrc *)cur);
        ret = (ret & 0x8000) ? 3 : 2;
    }
    return ret;
}

// Return a player object's data and its cursor.
void eatsaPizza_PlayerDataGet(omObjData *obj, func_800E1BA8_minigame_ObjData **workOut, s32 *cursorOut) {
    func_800E1BA8_minigame_ObjData *work = obj->data;

    *workOut = work;
    *cursorOut = work->unk158;
}

// Create the background and pizza objects.
void eatsaPizza_GameObjsCreate(void) {
    D_800EBE28_minigame = 0;
    MgStageObjSet(0);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 1, 0, -1, eatsaPizza_BackCreate);
    D_800EC1C0_minigame[(u16)D_800EBE28_minigame++] = omAddObj(5, 1, 0, -1, eatsaPizza_PizzaCreate);
    eatsaPizza_State = EATSA_INTRO;
}

extern s16 eatsaPizza_BackSpr;
extern s16 eatsaPizza_BackGrp[];
s16 eatsaPizza_SprFileRead(s32 file);
s16 eatsaPizza_SprGrpMake(s16 sprite, s16 count);
void eatsaPizza_GameUpdate(omObjData *);

// Show the background picture, then run the game flow.
void eatsaPizza_BackCreate(omObjData *obj) {
    eatsaPizza_BackSpr = eatsaPizza_SprFileRead(0x2C0000);
    eatsaPizza_BackGrp[0] = eatsaPizza_SprGrpMake(eatsaPizza_BackSpr, 1);
    HuSprPosSet(eatsaPizza_BackGrp[0], 0, 0xA0, 0x78);
    HuSprAttrSet(eatsaPizza_BackGrp[0], 0, 0x4000);
    obj->func = eatsaPizza_GameUpdate;
}

// Load both halves of the pizza and count their toppings.
void eatsaPizza_PizzaCreate(omObjData *obj) {
    s32 i;
    s32 x;
    s32 y;
    s16 group;

    for (i = 0; i < 2; i++) {
        u16 *image;
        u8 *mask;

        eatsaPizza_ToppingSpr[i] = eatsaPizza_SprFileRead((i + 1) | 0x2C0000);
        eatsaPizza_PizzaGrps[i] = eatsaPizza_SprGrpMake(eatsaPizza_ToppingSpr[i], 1);
        HuSprAttrSet(eatsaPizza_PizzaGrps[i], 0, 0x1008);
        image = eatsaPizza_SprBmpGet(eatsaPizza_ToppingSpr[i], 0);
        for (y = 0; y < 240; y++) {
            for (x = 0; x < 160; x++) {
                if (image[y * 160 + x] & 1) {
                    eatsaPizza_ToppingsLeft[i]++;
                    eatsaPizza_CellToppings[i][x >> 5][(y - 8) >> 5]++;
                }
            }
        }
        eatsaPizza_PizzaSpr[i] = eatsaPizza_SprFileRead((i + 3) | 0x2C0000);
        mask = eatsaPizza_SprBmpGet(eatsaPizza_PizzaSpr[i], 0);
        for (x = 0; x < 0x4B00; x++) {
            if ((mask[x] & 0xF) && !(mask[x] & 8)) {
                eatsaPizza_PizzaPixels[i]++;
            }
            if ((mask[x] & 0xF0) && !(mask[x] & 0x80)) {
                eatsaPizza_PizzaPixels[i]++;
            }
        }
    }
    HuSprPosSet(eatsaPizza_PizzaGrps[0], 0, 80, 120);
    HuSprPosSet(eatsaPizza_PizzaGrps[1], 0, 240, 120);
    eatsaPizza_BiteSpr[0] = eatsaPizza_SprFileRead(0x2C0005);
    eatsaPizza_BiteSpr[1] = eatsaPizza_SprFileRead(0x2C0006);
    group = eatsaPizza_PizzaGrps[2] = HuSprGrpCreate(16, 0);
    for (i = 0; i < 16; i++) {
        HuSprAttrSet(group, i, 0x9000);
        eatsaPizza_CrumbUsedF[i] = 0;
    }
    obj->func = (omObjFunc)eatsaPizza_CrumbUpdate;
}

extern s32 eatsaPizza_WaitTimer;
extern u16 eatsaPizza_TimeLeft;
extern s32 eatsaPizza_WinSide;
extern s16 eatsaPizza_SeqTimer;
extern s32 eatsaPizza_StartToppings[];
extern u16 D_800D530C_main;

// Messages, timer and result.
void eatsaPizza_GameUpdate(omObjData *obj) {
    s32 i;

    switch (eatsaPizza_State) {
        case EATSA_INTRO:
            GMesCreate(5);
            eatsaPizza_TimeLeft = 900;
            eatsaPizza_State++;
        case EATSA_START:
            if (WipeStatGet() == 0) {
                if (++eatsaPizza_SeqTimer == 1) {
                    HuAudSeqPlay(0x36);
                }
            }
            if (GMesStatGet() == 0) {
                eatsaPizza_State++;
                GMesCreate(0x1A, (eatsaPizza_TimeLeft + 29) / 30, 160, 32);
                HuAudFXPlay(0xE);
                for (i = 0; i < 2; i++) {
                    eatsaPizza_StartToppings[i] = eatsaPizza_ToppingsLeft[i];
                }
            }
            break;
        case EATSA_PLAY:
            for (i = 0; i < 2; i++) {
                if (eatsaPizza_ToppingsLeft[i] == 0) {
                    eatsaPizza_State = EATSA_JUDGE;
                }
            }
            eatsaPizza_TimeLeft--;
            GMesTimerValueSet((eatsaPizza_TimeLeft + 29) / 30);
            if (eatsaPizza_TimeLeft == 0) {
                eatsaPizza_State = EATSA_JUDGE;
            }
            break;
        case EATSA_JUDGE:
            for (i = 0; i < 2; i++) {
                HuSprAttrSet(eatsaPizza_PizzaGrps[i], 0, 0x4000);
            }
            if (eatsaPizza_StartToppings[0] != eatsaPizza_ToppingsLeft[0] || eatsaPizza_StartToppings[1] != eatsaPizza_ToppingsLeft[1]) {
                if (eatsaPizza_ToppingsLeft[0] < eatsaPizza_ToppingsLeft[1]) {
                    eatsaPizza_Cursors[0][0]->winF = 1;
                    eatsaPizza_Cursors[0][1]->winF = 1;
                    eatsaPizza_WinSide = 0;
                } else {
                    eatsaPizza_Cursors[1][0]->winF = 1;
                    eatsaPizza_Cursors[1][1]->winF = 1;
                    eatsaPizza_WinSide = 1;
                }
            } else {
                eatsaPizza_WinSide = -1;
            }
            GMesTimerEnd();
            GMesCreate(0x10);
            HuAudSeqFadeOut(120);
            eatsaPizza_WaitTimer = 15;
            eatsaPizza_State++;
            break;
        case EATSA_RESULT:
            if (GMesStatGet() == 0) {
                if (--eatsaPizza_WaitTimer == 0) {
                    if (eatsaPizza_WinSide == -1) {
                        GMesCreate(0x20);
                        HuAudSeqPlay(0x6C);
                    } else {
                        GMesCreate(0x1E, GwPlayer[eatsaPizza_Cursors[eatsaPizza_WinSide][0]->player].chr, GwPlayer[eatsaPizza_Cursors[eatsaPizza_WinSide][1]->player].chr);
                        HuAudSeqPlay(0x66);
                    }
                    eatsaPizza_WaitTimer = 15;
                    eatsaPizza_State++;
                }
            }
            break;
        case EATSA_RESULT_END:
            if (GMesStatGet() == 0) {
                if (--eatsaPizza_WaitTimer == 0) {
                    eatsaPizza_State++;
                }
            }
            break;
        case EATSA_FADE:
            if (eatsaPizza_WaitTimer != 0) {
                if (--eatsaPizza_WaitTimer == 0) {
                    eatsaPizza_State++;
                }
            } else {
                eatsaPizza_WaitTimer = 16;
                WipeCreateOut(0, eatsaPizza_WaitTimer);
                HuAudSeqFadeOut(eatsaPizza_WaitTimer);
                HuAudFXFadeOutAll(eatsaPizza_WaitTimer);
            }
            break;
        case EATSA_EXIT:
            HuAudSeqStop();
            omOvlReturnEx(1);
            break;
    }
    if (D_800D530C_main == 1 && WipeStatGet() == 0) {
        eatsaPizza_State = EATSA_FADE;
    }
}

extern s16 eatsaPizza_CrumbUsedF[];
extern s16 eatsaPizza_CrumbGrp;

// Hide each crumb burst when its animation ends.
void eatsaPizza_CrumbUpdate(void) {
    HuSprite *sprite;
    s16 group;
    s32 i;

    group = eatsaPizza_CrumbGrp;
    for (i = 0; i < 16; i++) {
        if (eatsaPizza_CrumbUsedF[i] != 0) {
            sprite = HuSprGet(group, i);
            HuSprAnmFlagsGet(group, i);
            if (sprite->unk_8A >= sprite->unk_84->unk10 - 1) {
                HuSprAttrSet(group, i, 0x8000);
                eatsaPizza_CrumbUsedF[i] = 0;
            }
        }
    }
}

extern s16 eatsaPizza_CrumbGrp;
extern s16 eatsaPizza_CrumbUsedF[16];

// Start a crumb burst in a free slot, turned to the given angle.
s16 eatsaPizza_CrumbCreate(s16 id, s16 x, s16 y, f32 angle) {
    s16 grp;
    s32 i;

    if (id == -1) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (eatsaPizza_CrumbUsedF[i] == 0) {
            break;
        }
    }
    if (i >= 16) {
        return -1;
    }
    eatsaPizza_CrumbUsedF[i] = 1;
    grp = eatsaPizza_CrumbGrp;
    HuSprResSet(grp, i, id, 0);
    HuSprAnmModeSet(grp, i, 2);
    HuSprPosSet(grp, i, x, y);
    HuSprZRotSet(grp, i, angle);
    HuSprAttrReset(grp, i, 0x8000);
    return i;
}

typedef struct EatsaPizzaCrumbSrc {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char unk08[0xC];
    /* 0x14 */ f32 angle;
} EatsaPizzaCrumbSrc; // the start of a player's cursor
extern s16 eatsaPizza_CrumbSpr;

// Crumbs at the player in the color of what was eaten.
s16 eatsaPizza_CrumbSpawn(u16 color, EatsaPizzaCrumbSrc *cursor) {
    s32 group;
    s32 member;
    s32 r;
    s32 g;
    s32 b;

    group = eatsaPizza_CrumbGrp;
    member = eatsaPizza_CrumbCreate(eatsaPizza_CrumbSpr, cursor->x + 160.0, (s32)(cursor->y + 120.0), cursor->angle);
    if (member == -1) {
        return -1;
    }
    r = (color >> 11) & 0x1F;
    g = (color >> 6) & 0x1F;
    b = (color >> 1) & 0x1F;
    HuSprColorAlphaSet(group, member, r << 3, g << 3, b << 3, 256);
    HuSprScaleSet(group, member, 0.75f, 0.75f);
    return member;
}

// Random number from 0 to 0xFFFF.
u32 eatsaPizza_Rand(void) {
    u32 value;

    eatsaPizza_RandSeed = (eatsaPizza_RandSeed * 0x41C64E6D) + 0x3039;
    value = (rand8() & 0xFF) + eatsaPizza_RandSeed;
    eatsaPizza_RandSeed = value;
    return value >> 0x10;
}

// Load a sprite from a file.
s16 eatsaPizza_SprFileRead(s32 file) {
    s16 sprite;
    void *data;

    data = DataRead(file);
    sprite = HuSprResRead(data);
    DataClose(data);
    return sprite;
}

// Make a sprite group with copies of one sprite.
s16 eatsaPizza_SprGrpMake(s16 sprite, s16 count) {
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

// Pointer to a sprite's picture data.
void *eatsaPizza_SprBmpGet(s16 sprite, s16 index) {
    HuSprite_Unk84_Unk00_Struct *entry;

    entry = &HuSprResGet(sprite)->unk00[index];
    return entry->unk00;
}
