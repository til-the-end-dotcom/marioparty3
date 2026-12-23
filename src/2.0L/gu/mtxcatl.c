#include "common.h"


// libultra guMtxCatL.
void guMtxCatL(Mtx *m, Mtx *n, Mtx *res) {
    f32 m1[4][4], m2[4][4], m3[4][4];

    guMtxL2F(m1, m);
    guMtxL2F(m2, n);
    guMtxCatF(m1, m2, m3);
    guMtxF2L(m3, res);
}
