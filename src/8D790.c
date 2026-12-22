#include "common.h"

void HuMtxL2F(Mtx *mf, Mtx *m);
void HuMtxCatScaleF(Mtx *src, Vec *scale, Mtx *dst);

// Apply the scale vector to a fixed-point matrix, working in float.
void HuMtxCatScale(Mtx *src, Vec *scale, Mtx *dst) {
    Mtx mf;

    HuMtxL2F(&mf, src);
    HuMtxCatScaleF(&mf, scale, &mf);
    HuMtxF2L(&mf, dst);
}
