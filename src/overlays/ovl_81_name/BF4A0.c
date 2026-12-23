#include "common.h"
#include "ovl_81.h"
SpaceData *MBDMasuGet(s16 spaceIdx);
UnkBoard2 *MBDArrowCreate(s32 modelType);
UnkEA790Struct *MBDArrowSelCreate(void);
void MBDArrowSelAdd(UnkEA790Struct *sel, UnkBoard2 *arrow, u16 flags);

UnkBoard2 *MBDArrowSelArrowGet(UnkEA790Struct *sel, s16 index);

s16 MBDPadStickTiltCheck(s16 padNo, f32 min);
f32 MBDVecAngleBetweenGet(Vec *vec_1, Vec *vec_2);

static void sMBDArrowSelProc(void);
static void sMBDArrowSelPadProc(void);
GW_PLAYER *MBDGetPlayerStruct(s32 playerNo);

void MBDVecDirGet(Vec *from, Vec *to, Vec *dir);

f32 HuVecDot3F(Vec *, Vec *);


// Heading of a vector on the ground plane in degrees (0 is +z), or -1 if it has no length there.
f32 MBDVecAngleGet(Vec *vec) {
    f32 angle;

    if (vec->x != 0.0f || vec->z != 0.0f) {
        if (vec->x == 0.0f) {
            if (0.0f < vec->z) {
                return 0.0f;
            }
            return 180.0f;
        }

        if (vec->z == 0.0f) {
            if (0.0f < vec->x) {
                return 90.0f;
            }
            return 270.0f;
        }

        angle = atan2df(vec->z, vec->x);

        if (vec->z < 0.0f) {
            angle = 90.0f - angle;
        } else {
            angle = 90.0f - angle;
            if (angle < 0.0f) {
                angle += 360.0f;
            }
        }
        return angle;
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
void MBDVecRotateX(Vec *vec, f32 angle) {
    Vec old;

    old.y = vec->y;
    old.z = vec->z;

    vec->y = ((cosdf(angle) * old.y) - (sindf(angle) * old.z));
    vec->z = ((cosdf(angle) * old.z) + (sindf(angle) * old.y));
}

// Rotate a vector around the Y axis.
void MBDVecRotateY(Vec *vec, f32 angle) {
    Vec old;

    old.x = vec->x;
    old.z = vec->z;

    vec->x = ((cosdf(angle) * old.x) + (sindf(angle) * old.z));
    vec->z = ((cosdf(angle) * old.z) - (sindf(angle) * old.x));
}

// Rotate a vector around the Z axis.
void MBDVecRotateZ(Vec *vec, f32 angle) {
    Vec old;

    old.x = vec->x;
    old.y = vec->y;

    vec->x = ((cosdf(angle) * old.x) - (sindf(angle) * old.y));
    vec->y = ((cosdf(angle) * old.y) + (sindf(angle) * old.x));
}

// Rotate a vector by an angle around an axis (the axis gets normalized).
void MBDVecRotateAxis(Vec *vec, Vec *axis, f32 angle) {
    Vec origPos;
    f32 unused1; // the unused locals below were meant to hold values in the maths
    f32 unused2;
    f32 unused3;
    f32 unused4;
    f32 unused5;

    // Store original vector
    origPos.x = vec->x;
    origPos.y = vec->y;
    origPos.z = vec->z;

    // Normalize the rotation axis
    MBDVecNormalize(axis);

    vec->x = ((axis->x * axis->x + (1.0f - axis->x * axis->x) * cosdf(angle)) * origPos.x) +
              ((axis->x * axis->y * (1.0f - cosdf(angle)) - sindf(angle) * axis->z) * origPos.y) +
              ((axis->x * axis->z * (1.0f - cosdf(angle)) + sindf(angle) * axis->y) * origPos.z);

    vec->y = ((axis->x * axis->y * (1.0f - cosdf(angle)) + sindf(angle) * axis->z) * origPos.x) +
              ((axis->y * axis->y + (1.0f - axis->y * axis->y) * cosdf(angle)) * origPos.y) +
              ((axis->y * axis->z * (1.0f - cosdf(angle)) - sindf(angle) * axis->x) * origPos.z);

    vec->z = ((axis->x * axis->z * (1.0f - cosdf(angle)) - sindf(angle) * axis->y) * origPos.x) +
              ((axis->y * axis->z * (1.0f - cosdf(angle)) + sindf(angle) * axis->x) * origPos.y) +
              ((axis->z * axis->z + (1.0f - axis->z * axis->z) * cosdf(angle)) * origPos.z);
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
