#ifndef _LIBM_H_
#define _LIBM_H_

#include "math.h"

extern const s32 HuCosdSignTbl[12];
extern const f64 HuTrigInvTbl[100];
extern const f32 D_800A46A0[100];
extern const f32 HuSinTblF32[91];
extern const f64 HuSinTblF64[91];

extern f64 HuTrigTolerance;
extern f64 HuCosSignF64;
extern f32 HuCosSignF32;

#endif
