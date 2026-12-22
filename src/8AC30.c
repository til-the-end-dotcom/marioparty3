#include "common.h"

void HuMtxPerspectiveParamsF(Mtx *);

// Builds a perspective matrix from a parameter block and converts it to fixed point.
void HuMtxPerspectiveParams(Mtx *arg0) {
    Mtx sp10;

    HuMtxPerspectiveParamsF(&sp10);
    HuMtxF2L(&sp10, arg0);
}
