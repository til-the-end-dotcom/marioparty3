#include "common.h"

// // Small vector maths helpers for the board.

f32 atan2df(f32, f32);
void HuVecNormalize3F(Vec *);
f32 acosdf(f32);
f32 HuVecDot3F(Vec *, Vec *);

// // Heading of a vector on the ground plane in degrees (0 is +z), or -1 if it has no length there.
f32 MBVecAngleGet(Vec *arg0) {
    f32 temp_f16;

    if (arg0->x != 0.0f || arg0->z != 0.0f) {
        if (arg0->x == 0.0f) {
            if (0.0f < arg0->z) {
                return 0.0f;
            }
            return 180.0f;
        }

        if (arg0->z == 0.0f) {
            if (0.0f < arg0->x) {
                return 90.0f;
            }
            return 270.0f;
        }

        temp_f16 = atan2df(arg0->z, arg0->x);

        if (arg0->z < 0.0f) {
            temp_f16 = 90.0f - temp_f16;
        } else {
            temp_f16 = 90.0f - temp_f16;
            if (temp_f16 < 0.0f) {
                temp_f16 += 360.0f;
            }
        }
        return temp_f16;
    }

    return -1.0f;
}

void MBVecNormalize(Vec *vec) {
    if ((vec->x == 0.0f) && (vec->y == 0.0f) && (vec->z == 0.0f)) {
        vec->z = 1.0f;
    }

    HuVecNormalize3F(vec);
}

void MBVecRotateX(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.y = arg0->y;
    sp10.z = arg0->z;

    arg0->y = ((cosdf(arg1) * sp10.y) - (sindf(arg1) * sp10.z));
    arg0->z = ((cosdf(arg1) * sp10.z) + (sindf(arg1) * sp10.y));
}

void MBVecRotateY(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.z = arg0->z;

    arg0->x = ((cosdf(arg1) * sp10.x) + (sindf(arg1) * sp10.z));
    arg0->z = ((cosdf(arg1) * sp10.z) - (sindf(arg1) * sp10.x));
}

void MBVecRotateZ(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;

    arg0->x = ((cosdf(arg1) * sp10.x) - (sindf(arg1) * sp10.y));
    arg0->y = ((cosdf(arg1) * sp10.y) + (sindf(arg1) * sp10.x));
}


// // Rotate a vector by an angle around an axis (the axis gets normalized).
void MBVecRotateAxis(Vec* vec, Vec* arg1, f32 angle) {
    Vec origPos;
    f32 temp_f2; //should be fs4
    f32 temp_f3; //should be fs1
    f32 temp_f4; //should be fs2
    f32 temp_f5; //should be fs3
    f32 temp_f0;
    
    // Store original vector
    origPos.x = vec->x;
    origPos.y = vec->y;
    origPos.z = vec->z;
    
    // Normalize the rotation axis
    MBVecNormalize(arg1);

    vec->x = ((arg1->x * arg1->x + (1.0f - arg1->x * arg1->x) * cosdf(angle)) * origPos.x) +
              ((arg1->x * arg1->y * (1.0f - cosdf(angle)) - sindf(angle) * arg1->z) * origPos.y) +
              ((arg1->x * arg1->z * (1.0f - cosdf(angle)) + sindf(angle) * arg1->y) * origPos.z);

    vec->y = ((arg1->x * arg1->y * (1.0f - cosdf(angle)) + sindf(angle) * arg1->z) * origPos.x) +
              ((arg1->y * arg1->y + (1.0f - arg1->y * arg1->y) * cosdf(angle)) * origPos.y) +
              ((arg1->y * arg1->z * (1.0f -  cosdf(angle)) - sindf(angle) * arg1->x) * origPos.z);
    
    vec->z = ((arg1->x * arg1->z * (1.0f - cosdf(angle)) - sindf(angle) * arg1->y) * origPos.x) +
              ((arg1->y * arg1->z * (1.0f - cosdf(angle)) + sindf(angle) * arg1->x) * origPos.y) +
              ((arg1->z * arg1->z + (1.0f - arg1->z * arg1->z) * cosdf(angle)) * origPos.z);
}

// // Angle between two vectors in degrees.
f32 MBVecAngleBetweenGet(Vec *vec_1, Vec *vec_2) {
    f32 length;
    f32 dot;

    dot = HuVecDot3F(vec_1, vec_2);
    length = HuVecGetLength3F(vec_1) * HuVecGetLength3F(vec_2);
    if (length != 0.0f) {
        return acosdf(dot / length);
    }
}