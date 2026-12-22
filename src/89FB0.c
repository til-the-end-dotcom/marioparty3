#include "common.h"

// Fixed-point rotation matrix that points along the direction (x, y, z) (its third row is the reverse of
// the direction) with a roll of angle around it. Leaves m unchanged if the direction is zero.
void func_800893B0_main(Mtx *m, f32 angle, f32 x, f32 y, f32 z) {
    s32 e[3][3];
    f32 s, c;
    f32 len, horizLen, invHorizLen;

    len = HuSqrtf(x * x + y * y + z * z);
    if (len == 0.0f) {
        return;
    }
    len = 1.0f / len;
    x *= len;
    z *= len;
    y *= len;
    horizLen = HuSqrtf(x * x + z * z);
    sincosdf(angle, &s, &c);
    if (horizLen != 0.0f) {
        invHorizLen = 1.0f / horizLen;
        e[0][0] = (-z * c - s * y * x) * invHorizLen * 65536.0f;
        e[0][1] = s * horizLen * 65536.0f;
        e[0][2] = (c * x - s * y * z) * invHorizLen * 65536.0f;
        e[1][0] = (z * s - c * y * x) * invHorizLen * 65536.0f;
        e[1][1] = c * horizLen * 65536.0f;
        e[1][2] = (-s * x - c * y * z) * invHorizLen * 65536.0f;
        e[2][0] = -x * 65536.0f;
        e[2][1] = -y * 65536.0f;
        e[2][2] = -z * 65536.0f;
    } else {
        e[0][0] = c * 65536.0f;
        e[0][1] = 0;
        e[0][2] = s * y * 65536.0f;
        e[1][0] = -s * 65536.0f;
        e[1][1] = 0;
        e[1][2] = c * y * 65536.0f;
        e[2][0] = 0;
        e[2][1] = -y * 65536.0f;
        e[2][2] = 0;
    }
    m->m[0][0] = (e[0][0] & 0xFFFF0000) | ((e[0][1] >> 16) & 0xFFFF);
    m->m[0][1] = (e[0][2] & 0xFFFF0000);
    m->m[0][2] = (e[1][0] & 0xFFFF0000) | ((e[1][1] >> 16) & 0xFFFF);
    m->m[0][3] = (e[1][2] & 0xFFFF0000);
    m->m[1][0] = (e[2][0] & 0xFFFF0000) | ((e[2][1] >> 16) & 0xFFFF);
    m->m[1][1] = (e[2][2] & 0xFFFF0000);
    m->m[1][2] = 0;
    m->m[1][3] = 1;
    m->m[2][0] = ((e[0][0] << 16) & 0xFFFF0000) | (e[0][1] & 0xFFFF);
    m->m[2][1] = ((e[0][2] << 16) & 0xFFFF0000);
    m->m[2][2] = ((e[1][0] << 16) & 0xFFFF0000) | (e[1][1] & 0xFFFF);
    m->m[2][3] = ((e[1][2] << 16) & 0xFFFF0000);
    m->m[3][0] = ((e[2][0] << 16) & 0xFFFF0000) | (e[2][1] & 0xFFFF);
    m->m[3][1] = ((e[2][2] << 16) & 0xFFFF0000);
    m->m[3][2] = 0;
    m->m[3][3] = 0;
}


