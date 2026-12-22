#include "common.h"

void HuMtxL2F(Mtx *mf, Mtx *m);
void HuMtxCatTransF(Mtx *src, Vec *scale, Mtx *dst);

// Translates a fixed-point matrix (despite the argument's name): dst = src * Translate.
void HuMtxCatTrans(Mtx *src, Vec *scale, Mtx *dst) {
    Mtx mf;

    HuMtxL2F(&mf, src);
    HuMtxCatTransF(&mf, scale, &mf);
    HuMtxF2L(&mf, dst);
}
