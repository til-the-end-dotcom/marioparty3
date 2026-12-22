#include "common.h"

void HuMtxLookAtCamAxesF(Mtx *, void *, f32 *);

// Make a float matrix with HuMtxLookAtCamAxesF (arg1) and convert it to fixed point.
void HuMtxLookAtCam(Mtx *arg0, void *arg1) {
    Mtx sp10;
    f32 sp50[10];

    HuMtxLookAtCamAxesF(&sp10, arg1, sp50);
    HuMtxF2L(&sp10, arg0);
}
