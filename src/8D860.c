#include "common.h"

void func_80089980_main(Mtx *mf, Mtx *m);
void func_8008CBF0_main(Mtx *src, Vec *scale, Mtx *dst);

// Translates a fixed-point matrix (despite the argument's name): dst = src * Translate.
void func_8008CC60_main(Mtx *src, Vec *scale, Mtx *dst) {
    Mtx mf;

    func_80089980_main(&mf, src);
    func_8008CBF0_main(&mf, scale, &mf);
    func_800898F0_main(&mf, dst);
}
