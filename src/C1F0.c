// Sets up the 3D cameras and their drawing callbacks.

#include "common.h"
#include "game/camera.h"

extern u8 D_80097660_main;
extern u8 D_80097661_main;
extern s32 D_800CE178_main; // TODO: type correctly
void Hu3DGridDrawView(void *, struct HmfModel *);

typedef struct UnkC1F0 {
    char unk_00[0x18];
} UnkC1F0;

extern UnkC1F0 D_800D04B8_main[];

// Sets up count cameras and gives the first a 45 degree field of view.
void omCameraInit(u8 count) {
    D_80097660_main = count;
    Hu3DCamInit(D_80097660_main);
    gCameraList[0].fov[0] = 45.0f;
    D_80097661_main = 0;
}

// Registers the next camera's drawing callback and returns its index.
s32 omCameraViewAdd(void) {
    s32 camNo;

    camNo = D_80097661_main;
    Hu3DCamModelHookSet(D_80097661_main, &Hu3DGridDrawView, &D_800CE178_main);
    D_80097661_main++;
    return camNo;
}

// Sets up count cameras, each with a 45 degree field of view.
void omCameraInitMulti(s32 count) {
    s32 i;

    D_80097660_main = count;
    Hu3DCamInit(D_80097660_main);

    for (i = 0; i < D_80097660_main; i++) {
        gCameraList[i].fov[0] = 45.0f;
    }

    D_80097661_main = 0;
}

// Registers drawing callbacks for count cameras and returns the camera count used.
s32 omCameraViewAddMulti(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        Hu3DCamModelHookSet(i, &Hu3DGridDrawView, &D_800D04B8_main[i]);
        D_80097661_main++;
    }

    return D_80097661_main;
}
