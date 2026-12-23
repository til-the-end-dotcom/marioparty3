// Small vector helpers: comparing with a tolerance and building a view matrix.

#include "common.h"

extern f32 D_800A12A4_main;

void HuMtxLookAtCamAxesF(s32, s32, s32 *);

// True if every component of a and b differs by at most eps.
s32 HuVecEqualEps(Vec *a, Vec *b, f32 eps) {
    f32 d;

    d = a->x - b->x;
    if (-eps <= d) {
        if (d <= eps) {
            d = a->y - b->y;
            if (-eps <= d) {
                if (d <= eps) {
                    d = a->z - b->z;
                    if (-eps <= d) {
                        if (d <= eps) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}


// Same as HuVecEqualEps with the global tolerance D_800A12A4_main.
s32 HuVecEqual(Vec *a, Vec *b) {
    f32 d;

    d = a->x - b->x;
    if (-D_800A12A4_main <= d && d <= D_800A12A4_main) {
        d = a->y - b->y;
        if (-D_800A12A4_main <= d && d <= D_800A12A4_main) {
            d = a->z - b->z;
            if (-D_800A12A4_main <= d && d <= D_800A12A4_main) {
                return 1;
            }
        }
    }
    return 0;
}

// Build a look-at matrix (HuMtxLookAtCamAxesF) when the caller does not need the camera axes back.
void HuMtxLookAtCamF(s32 mtx, s32 cam) {
    s32 axes[10];

    HuMtxLookAtCamAxesF(mtx, cam, axes);
}
