// Directional lights for the 3D models: up to eight global lights, plus lights stored with a model.
// Each camera gets its own light list per frame buffer. Start with HmfLightInit, then
// HmfLightColorSet, HmfLightDirSet and HmfLightExec.

#include "game/hmflight.h"
#include "game/camera.h"
#include "game/hmfman.h"
#include "mallocblock.h"

// EXTERN

extern HuCamMtxs *Hu3DCamMtxP;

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

extern Light *Hu3DLightP;
extern s16 Hu3DHiliteLightNo;
extern HmfLightWork *Hu3DLightWork;
extern u8 Hu3DBufNo;

// Allocates the light work and sets eight gray default lights.
void HmfLightInit(void) {
    s16 i;

    if (Hu3DLightWork == NULL) {
        Hu3DLightWork = HuMemAlloc(sizeof(HmfLightWork));
    }
    for (i = 0; i < 8; i++) {
        Hu3DLightWork->params[i].stat = 0;
        Hu3DLightWork->params[i].r =
            Hu3DLightWork->params[i].g =
                Hu3DLightWork->params[i].b = 0x40;
        Hu3DLightWork->params[i].dirX =
            Hu3DLightWork->params[i].dirY = 0;
        Hu3DLightWork->params[i].dirZ = 100;
    }
    Hu3DLightWork->maxNo = 1;
    HmfHiliteLightSet(1);
}

// Does nothing.
void HmfLightClose(void) {
}

// Fills a camera's light list. Lights with stat bit 1 have their direction turned into view space.
void HmfLightExec(s16 camNo) {
    s16 i;

    Hu3DLightP = Hu3DLightWork->lights[Hu3DBufNo][camNo];
    for (i = 0; i < Hu3DLightWork->maxNo + 1; i++) {
        Light *light = &Hu3DLightP[i];

        light->l.col[0] = light->l.colc[0] = Hu3DLightWork->params[i].r;
        light->l.col[1] = light->l.colc[1] = Hu3DLightWork->params[i].g;
        light->l.col[2] = light->l.colc[2] = Hu3DLightWork->params[i].b;
        if (Hu3DLightWork->params[i].stat & 1) {
            f32 viewMtx[4][4];
            f32 x = Hu3DLightWork->params[i].dirX;
            f32 y = Hu3DLightWork->params[i].dirY;
            f32 z = Hu3DLightWork->params[i].dirZ;
            f32 viewX;
            f32 viewY;
            f32 viewZ;
            f32 len;

            guMtxL2F(viewMtx, &Hu3DCamMtxP->lookAtMtx);
            viewX = x * viewMtx[0][0] + y * viewMtx[1][0] + z * viewMtx[2][0];
            viewY = x * viewMtx[0][1] + y * viewMtx[1][1] + z * viewMtx[2][1];
            viewZ = x * viewMtx[0][2] + y * viewMtx[1][2] + z * viewMtx[2][2];
            len = viewX * viewX + viewY * viewY + viewZ * viewZ;
            len = HuSqrtf(len);
            light->l.dir[0] = (viewX / len) * 120.0f;
            light->l.dir[1] = (viewY / len) * 120.0f;
            light->l.dir[2] = (viewZ / len) * 120.0f;
        } else {
            light->l.dir[0] = Hu3DLightWork->params[i].dirX;
            light->l.dir[1] = Hu3DLightWork->params[i].dirY;
            light->l.dir[2] = Hu3DLightWork->params[i].dirZ;
        }
    }
}

// Writes the light colors into camera 0's list.
void HmfLightReset(void) {
    s16 i;

    Hu3DLightP = Hu3DLightWork->lights[Hu3DBufNo][0];
    for (i = 0; i < Hu3DLightWork->maxNo + 1; i++) {
        Hu3DLightP[i].l.col[0] = Hu3DLightP[i].l.colc[0] = Hu3DLightWork->params[i].r;
        Hu3DLightP[i].l.col[1] = Hu3DLightP[i].l.colc[1] = Hu3DLightWork->params[i].g;
        Hu3DLightP[i].l.col[2] = Hu3DLightP[i].l.colc[2] = Hu3DLightWork->params[i].b;
    }
}

// Sets the number of directional lights (7 at most).
void HmfLightMaxSet(s16 num) {
    if (num >= 8) {
        num = 7;
    }
    Hu3DLightWork->maxNo = num;
}

// Clears then sets status bits of a light.
void HmfLightStatSet(s16 lightNo, u8 clear, u8 set) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        Hu3DLightWork->params[lightNo].stat &= ~clear;
        Hu3DLightWork->params[lightNo].stat |= set;
    }
}

// Sets a light's color.
void HmfLightColorSet(s16 lightNo, u8 r, u8 g, u8 b) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        Hu3DLightWork->params[lightNo].r = r;
        Hu3DLightWork->params[lightNo].g = g;
        Hu3DLightWork->params[lightNo].b = b;
    }
}

// Sets a light's direction, scaled to length 120.
void HmfLightDirSet(s16 lightNo, f32 x, f32 y, f32 z) {
    if (Hu3DLightWork->maxNo >= lightNo) {
        f32 len = x * x + y * y + z * z;

        len = HuSqrtf(len);
        Hu3DLightWork->params[lightNo].dirX = (x / len) * 120.0f;
        Hu3DLightWork->params[lightNo].dirY = (y / len) * 120.0f;
        Hu3DLightWork->params[lightNo].dirZ = (z / len) * 120.0f;
    }
}

// The same direction and color setup for one light that belongs to a model.
void HmfLightLocalExec(HmfData_UnkD0 *modelLight) {
    Light *light = &modelLight->unk08[Hu3DBufNo];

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

        guMtxL2F(viewMtx, &Hu3DCamMtxP->lookAtMtx);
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
    Hu3DHiliteLightNo = lightNo;
}
