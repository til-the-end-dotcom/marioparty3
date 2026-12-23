#include "common.h"

void HuMtxLookAtCamAxesF(Mtx *, void *, f32 *);

// Make a float matrix with HuMtxLookAtCamAxesF (params) and convert it to fixed point.
void HuMtxLookAtCam(Mtx *mtx, void *params) {
    Mtx mf;
    f32 work[10];

    HuMtxLookAtCamAxesF(&mf, params, work);
    HuMtxF2L(&mf, mtx);
}
