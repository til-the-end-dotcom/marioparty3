// Directional lights for the 3D models: up to eight global lights, plus lights stored with a model.
// Each camera gets its own light list per frame buffer. Start with HmfLightInit, then
// HmfLightColorSet, HmfLightDirSet and HmfLightExec.

#include "game/hmflight.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "mallocblock.h"

// EXTERN

extern HuCamMtxs *D_800D0444_main;

f32 HuSqrtf(f32);

// LOCAL

typedef struct {
    /* 0x00 */ s8 r;
    /* 0x01 */ s8 g;
    /* 0x02 */ s8 b;
    /* 0x03 */ u8 stat;
    /* 0x04 */ s8 dirX;
    /* 0x05 */ s8 dirY;
    /* 0x06 */ s8 dirZ;
} HmfLightParam; // Size 7

typedef struct {
    /* 0x00 */ s16 maxNo;
    /* 0x02 */ HmfLightParam params[8];
    /* 0x3A */ char unk3A[6];
    /* 0x40 */ Light lights[3][8][8];
} HmfLightWork; // Size 0xC40

extern Light *D_800CB8A8_main;
extern s16 D_800CC0B4_main;
extern HmfLightWork *D_800CE1D4_main;
extern u8 D_800D2008_main;

// Allocates the light work and sets eight gray default lights.
void HmfLightInit(void) {
    s16 i;

    if (D_800CE1D4_main == NULL) {
        D_800CE1D4_main = HuMemAlloc(sizeof(HmfLightWork));
    }
    for (i = 0; i < 8; i++) {
        D_800CE1D4_main->params[i].stat = 0;
        D_800CE1D4_main->params[i].r =
            D_800CE1D4_main->params[i].g =
                D_800CE1D4_main->params[i].b = 0x40;
        D_800CE1D4_main->params[i].dirX =
            D_800CE1D4_main->params[i].dirY = 0;
        D_800CE1D4_main->params[i].dirZ = 100;
    }
    D_800CE1D4_main->maxNo = 1;
    HmfHiliteLightSet(1);
}

// Does nothing.
void HmfLightClose(void) {
}

// Fills a camera's light list. Lights with stat bit 1 have their direction turned into view space.
void HmfLightExec(s16 camNo) {
    s16 i;

    D_800CB8A8_main = D_800CE1D4_main->lights[D_800D2008_main][camNo];
    for (i = 0; i < D_800CE1D4_main->maxNo + 1; i++) {
        Light *light = &D_800CB8A8_main[i];

        light->l.col[0] = light->l.colc[0] = D_800CE1D4_main->params[i].r;
        light->l.col[1] = light->l.colc[1] = D_800CE1D4_main->params[i].g;
        light->l.col[2] = light->l.colc[2] = D_800CE1D4_main->params[i].b;
        if (D_800CE1D4_main->params[i].stat & 1) {
            f32 viewMtx[4][4];
            f32 x = D_800CE1D4_main->params[i].dirX;
            f32 y = D_800CE1D4_main->params[i].dirY;
            f32 z = D_800CE1D4_main->params[i].dirZ;
            f32 viewX;
            f32 viewY;
            f32 viewZ;
            f32 len;

            guMtxL2F(viewMtx, &D_800D0444_main->lookAtMtx);
            viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
            viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
            viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
            len = viewX * viewX + viewY * viewY + viewZ * viewZ;
            len = HuSqrtf(len);
            light->l.dir[0] = (viewX / len) * 120.0f;
            light->l.dir[1] = (viewY / len) * 120.0f;
            light->l.dir[2] = (viewZ / len) * 120.0f;
        } else {
            light->l.dir[0] = D_800CE1D4_main->params[i].dirX;
            light->l.dir[1] = D_800CE1D4_main->params[i].dirY;
            light->l.dir[2] = D_800CE1D4_main->params[i].dirZ;
        }
    }
}

// Writes the light colors into camera 0's list.
void HmfLightReset(void) {
    s16 i;

    D_800CB8A8_main = D_800CE1D4_main->lights[D_800D2008_main][0];
    for (i = 0; i < D_800CE1D4_main->maxNo + 1; i++) {
        D_800CB8A8_main[i].l.col[0] = D_800CB8A8_main[i].l.colc[0] = D_800CE1D4_main->params[i].r;
        D_800CB8A8_main[i].l.col[1] = D_800CB8A8_main[i].l.colc[1] = D_800CE1D4_main->params[i].g;
        D_800CB8A8_main[i].l.col[2] = D_800CB8A8_main[i].l.colc[2] = D_800CE1D4_main->params[i].b;
    }
}

// Sets the number of directional lights (7 at most).
void HmfLightMaxSet(s16 num) {
    if (num >= 8) {
        num = 7;
    }
    D_800CE1D4_main->maxNo = num;
}

// Clears then sets status bits of a light.
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set) {
    if (D_800CE1D4_main->maxNo >= lightNo) {
        D_800CE1D4_main->params[lightNo].stat &= ~clear;
        D_800CE1D4_main->params[lightNo].stat |= set;
    }
}

// Sets a light's color.
void HmfLightColorSet(s16 lightNo, u8 r, u8 g, u8 b) {
    if (D_800CE1D4_main->maxNo >= lightNo) {
        D_800CE1D4_main->params[lightNo].r = r;
        D_800CE1D4_main->params[lightNo].g = g;
        D_800CE1D4_main->params[lightNo].b = b;
    }
}

// Sets a light's direction, scaled to length 120.
void HmfLightDirSet(s16 lightNo, f32 x, f32 y, f32 z) {
    if (D_800CE1D4_main->maxNo >= lightNo) {
        f32 len = x * x + y * y + z * z;

        len = HuSqrtf(len);
        D_800CE1D4_main->params[lightNo].dirX = (x / len) * 120.0f;
        D_800CE1D4_main->params[lightNo].dirY = (y / len) * 120.0f;
        D_800CE1D4_main->params[lightNo].dirZ = (z / len) * 120.0f;
    }
}

// The same direction and color setup for one light that belongs to a model.
void HmfLightLocalExec(HmfData_UnkD0 *modelLight) {
    Light *light = &modelLight->unk08[D_800D2008_main];

    light->l.col[0] = light->l.colc[0] = modelLight->unk00;
    light->l.col[1] = light->l.colc[1] = modelLight->unk01;
    light->l.col[2] = light->l.colc[2] = modelLight->unk02;
    if (modelLight->unk03 & 1) {
        f32 viewMtx[4][4];
        f32 x = modelLight->unk04;
        f32 y = modelLight->unk05;
        f32 z = modelLight->unk06;
        f32 viewX;
        f32 viewY;
        f32 viewZ;
        f32 len;

        guMtxL2F(viewMtx, &D_800D0444_main->lookAtMtx);
        viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
        viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
        viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
        len = viewX * viewX + viewY * viewY + viewZ * viewZ;
        len = HuSqrtf(len);
        light->l.dir[0] = (viewX / len) * 120.0f;
        light->l.dir[1] = (viewY / len) * 120.0f;
        light->l.dir[2] = (viewZ / len) * 120.0f;
    } else {
        light->l.dir[0] = modelLight->unk04;
        light->l.dir[1] = modelLight->unk05;
        light->l.dir[2] = modelLight->unk06;
    }
}

// Copies a model's lights into the global lights starting at firstNo. Returns how many.
s16 HmfModelLightSet(s16 modelNo, s16 firstNo) {
    HmfData *hmf = HmfModelData[modelNo].hmf;
    HmfLightParam *src = hmf->unkC0;
    s16 num = hmf->unk20;
    s16 i;

    for (i = 0; i < num; i++) {
        HmfLightColorSet(firstNo + i, src[i].r, src[i].g, src[i].b);
        HmfLightDirSet(firstNo + i, src[i].dirX, src[i].dirY, src[i].dirZ);
        HmfLightStatSet(firstNo + i, 1, src[i].stat);
    }
    return num;
}

// Selects the light that model highlights are calculated from.
void HmfHiliteLightSet(s16 lightNo) {
    D_800CC0B4_main = lightNo;
}
