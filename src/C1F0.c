// Sets up the 3D cameras and their drawing callbacks.

#include "common.h"
#include "game/camera.h"

extern u8 omCameraNum;
extern u8 omCameraViewNum;
extern s32 omOutViewDataSingle; // TODO: type correctly
void Hu3DGridDrawView(void *, struct HmfModel *);

typedef struct UnkC1F0 {
    char unk_00[0x18];
} UnkC1F0;

extern UnkC1F0 omOutViewData[];

// Sets up count cameras and gives the first a 45 degree field of view.
void omCameraInit(u8 count) {
    omCameraNum = count;
    Hu3DCamInit(omCameraNum);
    gCameraList[0].fov[0] = 45.0f;
    omCameraViewNum = 0;
}

// Registers the next camera's drawing callback and returns its index.
s32 omCameraViewAdd(void) {
    s32 camNo;

    camNo = omCameraViewNum;
    Hu3DCamModelHookSet(omCameraViewNum, &Hu3DGridDrawView, &omOutViewDataSingle);
    omCameraViewNum++;
    return camNo;
}

// Sets up count cameras, each with a 45 degree field of view.
void omCameraInitMulti(s32 count) {
    s32 i;

    omCameraNum = count;
    Hu3DCamInit(omCameraNum);

    for (i = 0; i < omCameraNum; i++) {
        gCameraList[i].fov[0] = 45.0f;
    }

    omCameraViewNum = 0;
}

// Registers drawing callbacks for count cameras and returns the camera count used.
s32 omCameraViewAddMulti(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        Hu3DCamModelHookSet(i, &Hu3DGridDrawView, &omOutViewData[i]);
        omCameraViewNum++;
    }

    return omCameraViewNum;
}
