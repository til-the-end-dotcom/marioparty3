#include "common.h"

void HuMtxPerspectiveF(Mtx *mf, f32 a, f32 b, f32 c, f32 x, f32 y, f32 z);

// Builds a fixed-point perspective matrix (the argument types here are not the real ones).
void HuMtxPerspective(Mtx *m, f32 a, f32 b, f32 c, f32 x, f32 y, f32 z) {
    Mtx mf;

    HuMtxPerspectiveF(&mf, a, b, c, x, y, z);
    HuMtxF2L(&mf, m);
}
