#include "common.h"

void HuMtxPerspectiveParamsF(Mtx *);

// Builds a perspective matrix from a parameter block and converts it to fixed point.
void HuMtxPerspectiveParams(Mtx *mtx) {
    Mtx mf;

    HuMtxPerspectiveParamsF(&mf);
    HuMtxF2L(&mf, mtx);
}
