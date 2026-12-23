#ifndef _ovl_80_EC3B0
#define _ovl_80_EC3B0

#include "common.h"
#include "game/board.h"

f32 MBVecAngleGet(Vec *vec);
void MBVecNormalize(Vec *vec);
void MBVecRotateX(Vec *vec, f32 angle);
void MBVecRotateY(Vec *vec, f32 angle);
void MBVecRotateZ(Vec *vec, f32 angle);
void MBVecRotateAxis(Vec* vec, Vec* axis, f32 angle);
f32 MBVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);

#endif //_ovl_80_EC3B0