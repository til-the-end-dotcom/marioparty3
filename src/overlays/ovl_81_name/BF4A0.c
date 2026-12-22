#include "common.h"
#include "ovl_81.h"
SpaceData *MBDMasuGet(s16 spaceIdx);
UnkBoard2 *MBDArrowCreate(s32 arg0);
UnkEA790Struct *MBDArrowSelCreate(void);
void MBDArrowSelAdd(UnkEA790Struct *arg0, UnkBoard2 *arg1, u16 arg2);

UnkBoard2 *MBDArrowSelArrowGet(UnkEA790Struct *arg0, s16 arg1);

s16 MBDPadStickTiltCheck(s16 arg0, f32 arg1);
f32 MBDVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);

static void sMBDArrowSelProc(void);
static void sMBDArrowSelPadProc(void);
GW_PLAYER *MBDGetPlayerStruct(s32 playerNo);

void MBDVecDirGet(Vec *arg0, Vec *arg1, Vec *arg2);

f32 HuVecDot3F(Vec *, Vec *);


// Heading of a vector on the ground plane in degrees (0 is +z), or -1 if it has no length there.
f32 MBDVecAngleGet(Vec *arg0) {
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

// Make a vector length 1.
void MBDVecNormalize(Vec *vec) {
    if ((vec->x == 0.0f) && (vec->y == 0.0f) && (vec->z == 0.0f)) {
        vec->z = 1.0f;
    }

    HuVecNormalize3F(vec);
}

// Rotate a vector around the X axis.
void MBDVecRotateX(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.y = arg0->y;
    sp10.z = arg0->z;

    arg0->y = ((cosdf(arg1) * sp10.y) - (sindf(arg1) * sp10.z));
    arg0->z = ((cosdf(arg1) * sp10.z) + (sindf(arg1) * sp10.y));
}

// Rotate a vector around the Y axis.
void MBDVecRotateY(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.z = arg0->z;

    arg0->x = ((cosdf(arg1) * sp10.x) + (sindf(arg1) * sp10.z));
    arg0->z = ((cosdf(arg1) * sp10.z) - (sindf(arg1) * sp10.x));
}

// Rotate a vector around the Z axis.
void MBDVecRotateZ(Vec *arg0, f32 arg1) {
    Vec sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;

    arg0->x = ((cosdf(arg1) * sp10.x) - (sindf(arg1) * sp10.y));
    arg0->y = ((cosdf(arg1) * sp10.y) + (sindf(arg1) * sp10.x));
}

// Rotate a vector by an angle around an axis (the axis gets normalized).
void MBDVecRotateAxis(Vec *arg0, Vec *arg1, f32 arg2) {
    Vec origPos;
    f32 temp_f2; // should be fs4
    f32 temp_f3; // should be fs1
    f32 temp_f4; // should be fs2
    f32 temp_f5; // should be fs3
    f32 temp_f0;

    // Store original vector
    origPos.x = arg0->x;
    origPos.y = arg0->y;
    origPos.z = arg0->z;

    // Normalize the rotation axis
    MBDVecNormalize(arg1);

    arg0->x = ((arg1->x * arg1->x + (1.0f - arg1->x * arg1->x) * cosdf(arg2)) * origPos.x) +
              ((arg1->x * arg1->y * (1.0f - cosdf(arg2)) - sindf(arg2) * arg1->z) * origPos.y) +
              ((arg1->x * arg1->z * (1.0f - cosdf(arg2)) + sindf(arg2) * arg1->y) * origPos.z);

    arg0->y = ((arg1->x * arg1->y * (1.0f - cosdf(arg2)) + sindf(arg2) * arg1->z) * origPos.x) +
              ((arg1->y * arg1->y + (1.0f - arg1->y * arg1->y) * cosdf(arg2)) * origPos.y) +
              ((arg1->y * arg1->z * (1.0f - cosdf(arg2)) - sindf(arg2) * arg1->x) * origPos.z);

    arg0->z = ((arg1->x * arg1->z * (1.0f - cosdf(arg2)) - sindf(arg2) * arg1->y) * origPos.x) +
              ((arg1->y * arg1->z * (1.0f - cosdf(arg2)) + sindf(arg2) * arg1->x) * origPos.y) +
              ((arg1->z * arg1->z + (1.0f - arg1->z * arg1->z) * cosdf(arg2)) * origPos.z);
}

// Angle between two vectors in degrees.
f32 MBDVecAngleBetweenGet(Vec *a, Vec *b) {
    f32 dot = HuVecDot3F(a, b);
    f32 lengths = HuVecGetLength3F(a) * HuVecGetLength3F(b);

    if (lengths == 0.0f) {
        return 0.0f;
    }
    return acosdf(dot / lengths);
}
